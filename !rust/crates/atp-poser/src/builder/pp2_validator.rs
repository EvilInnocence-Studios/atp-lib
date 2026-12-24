use crate::builder::cr2_validator::{
    validate_material_block, Cr2IssueSeverity, Cr2ValidationIssue, Cr2ValidationResult,
};
use crate::core::{NodeId, PoserReader, PoserTree};

/// Validates a raw PP2 text string, including lexical brace balance, against Poser PP2 invariants.
pub fn validate_pp2_str(input: &str) -> Cr2ValidationResult {
    let mut issues = Vec::new();
    let mut open_braces = 0usize;
    let mut close_braces = 0usize;

    for raw_line in input.lines() {
        let trimmed = raw_line.trim();
        if trimmed == "{" {
            open_braces += 1;
        } else if trimmed == "}" {
            close_braces += 1;
        }
    }

    if open_braces != close_braces || open_braces == 0 {
        issues.push(Cr2ValidationIssue {
            code: "P1.2_UNBALANCED_BRACES".to_string(),
            severity: Cr2IssueSeverity::Error,
            message: format!(
                "Unbalanced braces in PP2 string: {open_braces} opening '{{' vs {close_braces} closing '}}'."
            ),
            path: Some("root".to_string()),
        });
    }

    let tree = PoserReader::parse_str(input);
    validate_pp2_with_issues(&tree, issues)
}

/// Validates a `PoserTree` AST against Poser PP2 prop structural, syntactic, and material invariants.
pub fn validate_pp2_tree(tree: &PoserTree) -> Cr2ValidationResult {
    validate_pp2_with_issues(tree, Vec::new())
}

fn validate_pp2_with_issues(
    tree: &PoserTree,
    mut issues: Vec<Cr2ValidationIssue>,
) -> Cr2ValidationResult {
    let add_error =
        |issues: &mut Vec<Cr2ValidationIssue>, code: &str, message: String, path: Option<&str>| {
            issues.push(Cr2ValidationIssue {
                code: code.to_string(),
                severity: Cr2IssueSeverity::Error,
                message,
                path: path.map(str::to_string),
            });
        };

    let root_id = tree.root();
    let Some(root_node) = tree.get(root_id) else {
        add_error(
            &mut issues,
            "P1.2_EMPTY_ROOT",
            "Root PP2 node is empty.".to_string(),
            Some("root"),
        );
        return build_result(issues);
    };

    if !root_node.has_children_block || root_node.children.is_empty() {
        add_error(
            &mut issues,
            "P1.2_EMPTY_ROOT",
            "Root PP2 node has no children block or is empty.".to_string(),
            Some("root"),
        );
        return build_result(issues);
    }

    let root_children = &root_node.children;

    // 1. Version block
    let first_name = tree
        .get(root_children[0])
        .map(|n| n.name.trim())
        .unwrap_or("none");
    if first_name != "version" {
        add_error(
            &mut issues,
            "P2.1_MISSING_VERSION",
            format!("First child of PP2 root must be 'version', found '{first_name}'."),
            Some("root/version"),
        );
    } else if let Some(ver_node) = tree.get(root_children[0]) {
        let has_num = ver_node.children.iter().any(|&cid| {
            tree.get(cid)
                .is_some_and(|c| c.name.trim().strip_prefix("number ").is_some_and(|r| !r.trim().is_empty()))
        });
        if !ver_node.has_children_block || !has_num {
            add_error(
                &mut issues,
                "P2.1_INVALID_VERSION_NUMBER",
                "The 'version' block must contain a 'number <ver>' property.".to_string(),
                Some("root/version"),
            );
        }
    }

    // 2. Partition props into Pass 1 stubs and Pass 2 full prop blocks
    let mut pass1_stubs = Vec::new();
    let mut pass2_props = Vec::new();

    for &cid in root_children {
        let Some(c) = tree.get(cid) else { continue };
        let cn = c.name.trim();
        if cn.starts_with("figureResFile") {
            add_error(
                &mut issues,
                "P2.2_UNEXPECTED_FIGURERESFILE",
                format!("Standalone PP2 files should not contain CR2 'figureResFile': '{cn}'."),
                Some(&format!("root/{cn}")),
            );
        } else if cn == "figure" {
            add_error(
                &mut issues,
                "P2.2_UNEXPECTED_FIGURE_BLOCK",
                "Standalone PP2 files must not contain a 'figure' block.".to_string(),
                Some("root/figure"),
            );
        } else if cn.starts_with("material ") {
            add_error(
                &mut issues,
                "P5.6_MATERIAL_AT_ROOT",
                format!("Material '{cn}' is placed at root level; PP2 materials must reside inside the Pass 2 'prop' block."),
                Some(&format!("root/{cn}")),
            );
        } else if cn.starts_with("prop ") {
            let is_stub = c.children.iter().any(|&sc| {
                tree.get(sc).is_some_and(|s| {
                    let st = s.name.trim();
                    st.starts_with("storageOffset ") || st.starts_with("objFileGeom ")
                })
            }) && !c
                .children
                .iter()
                .any(|&sc| tree.get(sc).is_some_and(|s| s.name.trim() == "channels"));
            if is_stub {
                pass1_stubs.push(cid);
            } else {
                pass2_props.push(cid);
            }
        }
    }

    if pass1_stubs.is_empty() {
        add_error(
            &mut issues,
            "P2.3_MISSING_PROP_STUBS",
            "Missing Pass 1 'prop' geometry stub(s) with 'storageOffset' and 'objFileGeom'.".to_string(),
            Some("root"),
        );
    }
    if pass2_props.is_empty() {
        add_error(
            &mut issues,
            "P2.5_MISSING_FULL_PROPS",
            "Missing Pass 2 full 'prop' definition(s).".to_string(),
            Some("root"),
        );
    }

    let mut stub_names = Vec::new();
    for &stub_id in &pass1_stubs {
        let Some(stub) = tree.get(stub_id) else { continue };
        let header = stub.name.trim();
        let prop_id = header.strip_prefix("prop").unwrap_or("").trim();
        stub_names.push(header.to_string());
        if prop_id.chars().any(char::is_whitespace) {
            add_error(
                &mut issues,
                "P1.3_WHITESPACE_IN_PROP_NAME",
                format!("Prop stub '{header}' contains whitespace in internal prop id '{prop_id}'."),
                Some(&format!("root/{header}")),
            );
        }
        let has_obj = stub.children.iter().any(|&cid| {
            tree.get(cid)
                .is_some_and(|c| c.name.trim().starts_with("objFileGeom "))
        });
        if !has_obj {
            add_error(
                &mut issues,
                "P3.1_MISSING_OBJFILEGEOM",
                format!("Pass 1 prop stub '{header}' is missing 'objFileGeom'."),
                Some(&format!("root/{header}")),
            );
        }
    }

    let mut full_names = Vec::new();
    let mut prop_ids = Vec::new();
    for &prop_node_id in &pass2_props {
        let Some(prop) = tree.get(prop_node_id) else { continue };
        let header = prop.name.trim();
        let prop_id = header.strip_prefix("prop").unwrap_or("").trim();
        full_names.push(header.to_string());
        prop_ids.push(prop_id.to_string());

        if prop_id.chars().any(char::is_whitespace) {
            add_error(
                &mut issues,
                "P1.3_WHITESPACE_IN_PROP_NAME",
                format!("Prop '{header}' contains whitespace in internal prop id '{prop_id}'."),
                Some(&format!("root/{header}")),
            );
        }

        let prop_path = format!("root/{header}");
        let has_name = prop.children.iter().any(|&cid| {
            tree.get(cid)
                .is_some_and(|c| c.name.trim().starts_with("name ") && c.name.trim().len() > 5)
        });
        let has_on_off = prop
            .children
            .iter()
            .any(|&cid| tree.get(cid).is_some_and(|c| matches!(c.name.trim(), "on" | "off")));
        let has_parent = prop.children.iter().any(|&cid| {
            tree.get(cid).is_some_and(|c| {
                let t = c.name.trim();
                t.starts_with("parent ") || t.starts_with("smartparent ")
            })
        });
        if !has_name || !has_on_off || !has_parent {
            add_error(
                &mut issues,
                "P3.4_MISSING_PROP_HEADER_PROPS",
                format!("Prop '{header}' is missing required header attributes ('name', 'on'/'off', 'parent'/'smartparent')."),
                Some(&prop_path),
            );
        }

        let channels_id = prop
            .children
            .iter()
            .copied()
            .find(|&cid| tree.get(cid).is_some_and(|c| c.name.trim() == "channels"));
        match channels_id {
            Some(ch_id) if tree.get(ch_id).is_some_and(|c| c.has_children_block) => {
                validate_prop_channels(tree, ch_id, prop_id, &prop_path, &mut issues);
            }
            _ => {
                add_error(
                    &mut issues,
                    "P3.5_MISSING_CHANNELS",
                    format!("Prop '{header}' is missing 'channels' block."),
                    Some(&prop_path),
                );
            }
        }

        let has_origin = prop
            .children
            .iter()
            .any(|&cid| tree.get(cid).is_some_and(|c| c.name.trim().starts_with("origin ")));
        let has_end_point = prop
            .children
            .iter()
            .any(|&cid| tree.get(cid).is_some_and(|c| c.name.trim().starts_with("endPoint ")));
        let has_orientation = prop
            .children
            .iter()
            .any(|&cid| tree.get(cid).is_some_and(|c| c.name.trim().starts_with("orientation ")));
        if !has_origin || !has_end_point || !has_orientation {
            add_error(
                &mut issues,
                "P3.6_MISSING_SPATIAL_VECTORS",
                format!("Prop '{header}' is missing 'origin', 'endPoint', or 'orientation'."),
                Some(&prop_path),
            );
        }

        let materials: Vec<NodeId> = prop
            .children
            .iter()
            .copied()
            .filter(|&cid| {
                tree.get(cid)
                    .is_some_and(|c| c.name.trim().starts_with("material "))
            })
            .collect();
        if materials.is_empty() {
            add_error(
                &mut issues,
                "P5.6_MISSING_MATERIALS_IN_PROP",
                format!("Prop '{header}' contains no 'material' blocks."),
                Some(&prop_path),
            );
        } else {
            for mat_id in materials {
                let mat_name = tree
                    .get(mat_id)
                    .map(|m| m.name.trim().to_string())
                    .unwrap_or_default();
                validate_material_block(tree, mat_id, &format!("{prop_path}/{mat_name}"), &mut issues);
            }
        }
    }

    if !pass1_stubs.is_empty() && !pass2_props.is_empty() && stub_names != full_names {
        add_error(
            &mut issues,
            "P2.5_STUB_PROP_MISMATCH",
            format!(
                "Pass 1 prop stubs ({}) do not match Pass 2 full props ({}) in count or order.",
                stub_names.len(),
                full_names.len()
            ),
            Some("root"),
        );
    }

    // 3. Footer doc { addActor <propId> }
    let doc_id = root_children
        .iter()
        .copied()
        .find(|&cid| tree.get(cid).is_some_and(|c| c.name.trim() == "doc"));
    match doc_id {
        Some(did) if tree.get(did).is_some_and(|d| d.has_children_block) => {
            let doc_node = tree.get(did).expect("checked");
            let has_add_actor = doc_node.children.iter().any(|&cid| {
                tree.get(cid)
                    .is_some_and(|c| c.name.trim().starts_with("addActor "))
            });
            if !has_add_actor {
                add_error(
                    &mut issues,
                    "P2.7_MISSING_DOC_ADDACTOR",
                    "PP2 'doc' block must contain at least one 'addActor <propId>' directive.".to_string(),
                    Some("root/doc"),
                );
            }
            if doc_node
                .children
                .iter()
                .any(|&cid| tree.get(cid).is_some_and(|c| c.name.trim() == "addTree"))
            {
                add_error(
                    &mut issues,
                    "P2.7_INVALID_DOC_ADDTREE",
                    "PP2 'doc' block contains invalid directive 'addTree'.".to_string(),
                    Some("root/doc"),
                );
            }
        }
        _ => {
            add_error(
                &mut issues,
                "P2.7_MISSING_DOC_BLOCK",
                "PP2 root block must contain a 'doc { addActor <propId> }' block.".to_string(),
                Some("root"),
            );
        }
    }

    build_result(issues)
}

fn validate_prop_channels(
    tree: &PoserTree,
    channels_id: NodeId,
    prop_id: &str,
    prop_path: &str,
    issues: &mut Vec<Cr2ValidationIssue>,
) {
    let ch_path = format!("{prop_path}/channels");
    let children = tree.sub_nodes(channels_id);

    let groups_node = children
        .iter()
        .copied()
        .find(|&cid| tree.get(cid).is_some_and(|c| c.name.trim() == "groups"));
    match groups_node {
        Some(gid) if tree.get(gid).is_some_and(|g| g.has_children_block) => {
            if tree.sub_node_count(gid) == 0 {
                issues.push(Cr2ValidationIssue {
                    code: "P4.4_EMPTY_GROUPS".to_string(),
                    severity: Cr2IssueSeverity::Error,
                    message: format!("The 'groups' block in prop '{prop_id}' is empty."),
                    path: Some(format!("{ch_path}/groups")),
                });
            }
        }
        _ => {
            issues.push(Cr2ValidationIssue {
                code: "P4.4_MISSING_GROUPS".to_string(),
                severity: Cr2IssueSeverity::Error,
                message: format!("Channels in prop '{prop_id}' is missing 'groups' block."),
                path: Some(ch_path.clone()),
            });
        }
    }

    for &ch_id in children {
        let Some(ch) = tree.get(ch_id) else { continue };
        let ch_header = ch.name.trim();
        if ch_header == "groups" || ch_header.starts_with("weightMap") {
            continue;
        }
        let current_path = format!("{ch_path}/{ch_header}");
        let keys_node = ch
            .children
            .iter()
            .copied()
            .find(|&cid| tree.get(cid).is_some_and(|c| c.name.trim() == "keys"));
        match keys_node {
            None => {
                issues.push(Cr2ValidationIssue {
                    code: "P4.1_MISSING_KEYS".to_string(),
                    severity: Cr2IssueSeverity::Error,
                    message: format!("Channel '{ch_header}' in prop '{prop_id}' is missing 'keys' block."),
                    path: Some(current_path.clone()),
                });
            }
            Some(kid) if tree.get(kid).is_none_or(|k| !k.has_children_block) => {
                issues.push(Cr2ValidationIssue {
                    code: "P4.1_BARE_KEYS_NODE".to_string(),
                    severity: Cr2IssueSeverity::Error,
                    message: format!("Channel '{ch_header}' in prop '{prop_id}' has bare 'keys' without block."),
                    path: Some(format!("{current_path}/keys")),
                });
            }
            _ => {}
        }

        let has_interp = ch.children.iter().any(|&cid| {
            tree.get(cid)
                .is_some_and(|c| matches!(c.name.trim(), "interpStyleLocked 0" | "interpStyleLocked 1"))
        });
        if !has_interp {
            issues.push(Cr2ValidationIssue {
                code: "P4.1_MISSING_INTERP_STYLE_LOCKED".to_string(),
                severity: Cr2IssueSeverity::Error,
                message: format!("Channel '{ch_header}' in prop '{prop_id}' is missing 'interpStyleLocked 0'."),
                path: Some(current_path),
            });
        }
    }
}

fn build_result(issues: Vec<Cr2ValidationIssue>) -> Cr2ValidationResult {
    let errors: Vec<_> = issues
        .iter()
        .filter(|i| i.severity == Cr2IssueSeverity::Error)
        .cloned()
        .collect();
    let warnings: Vec<_> = issues
        .iter()
        .filter(|i| i.severity == Cr2IssueSeverity::Warning)
        .cloned()
        .collect();
    let valid = errors.is_empty();
    Cr2ValidationResult {
        valid,
        issues,
        errors,
        warnings,
    }
}
