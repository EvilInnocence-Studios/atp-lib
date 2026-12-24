use std::collections::{HashMap, HashSet};

use crate::core::{NodeId, PoserReader, PoserTree};

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum Cr2IssueSeverity {
    Error,
    Warning,
}

#[derive(Debug, Clone, PartialEq, Eq)]
pub struct Cr2ValidationIssue {
    pub code: String,
    pub severity: Cr2IssueSeverity,
    pub message: String,
    pub path: Option<String>,
}

#[derive(Debug, Clone, PartialEq, Eq)]
pub struct Cr2ValidationResult {
    pub valid: bool,
    pub issues: Vec<Cr2ValidationIssue>,
    pub errors: Vec<Cr2ValidationIssue>,
    pub warnings: Vec<Cr2ValidationIssue>,
}

const PROHIBITED_ACTOR_PROPS: &[&str] = &["hasGeom", "rotateOrder", "sphere"];
const PROHIBITED_CHANNEL_TYPES: &[&str] = &[
    "scale scaleX",
    "scale scaleY",
    "scale scaleZ",
    "scale xScale",
    "scale yScale",
    "scale zScale",
];

/// Validates a raw CR2 text string, including lexical brace balance, against Poser CR2 invariants.
pub fn validate_cr2_str(input: &str) -> Cr2ValidationResult {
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
            code: "C1.2_UNBALANCED_BRACES".to_string(),
            severity: Cr2IssueSeverity::Error,
            message: format!(
                "Unbalanced braces in CR2 string: {open_braces} opening '{{' vs {close_braces} closing '}}'."
            ),
            path: Some("root".to_string()),
        });
    }

    let tree = PoserReader::parse_str(input);
    validate_cr2_with_issues(&tree, issues)
}

/// Validates a `PoserTree` AST against Poser CR2 structural, syntactic, and rigging invariants.
pub fn validate_cr2_tree(tree: &PoserTree) -> Cr2ValidationResult {
    validate_cr2_with_issues(tree, Vec::new())
}

fn validate_cr2_with_issues(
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
    let add_warning =
        |issues: &mut Vec<Cr2ValidationIssue>, code: &str, message: String, path: Option<&str>| {
            issues.push(Cr2ValidationIssue {
                code: code.to_string(),
                severity: Cr2IssueSeverity::Warning,
                message,
                path: path.map(str::to_string),
            });
        };

    let root_id = tree.root();
    let Some(root_node) = tree.get(root_id) else {
        add_error(
            &mut issues,
            "C1.2_EMPTY_ROOT",
            "Root CR2 node has no children block or is empty.".to_string(),
            Some("root"),
        );
        return build_result(issues);
    };

    if !root_node.has_children_block || root_node.children.is_empty() {
        add_error(
            &mut issues,
            "C1.2_EMPTY_ROOT",
            "Root CR2 node has no children block or is empty.".to_string(),
            Some("root"),
        );
        return build_result(issues);
    }

    let root_children = &root_node.children;

    // 1. Check version block (first child)
    let first_child_id = root_children[0];
    let first_name = tree
        .get(first_child_id)
        .map(|n| n.name.trim())
        .unwrap_or("none");
    if first_name != "version" {
        add_error(
            &mut issues,
            "C2.1_MISSING_VERSION",
            format!("First child of root must be 'version', found '{first_name}'."),
            Some("root/version"),
        );
    } else if let Some(ver_node) = tree.get(first_child_id) {
        let has_num = ver_node.children.iter().any(|&cid| {
            tree.get(cid).is_some_and(|c| {
                let t = c.name.trim();
                t.starts_with("number ") && !t["number".len()..].trim().is_empty()
            })
        });
        if !ver_node.has_children_block || !has_num {
            add_error(
                &mut issues,
                "C2.1_INVALID_VERSION_NUMBER",
                "The 'version' block must contain a 'number <ver>' property.".to_string(),
                Some("root/version"),
            );
        }
    }

    // 2. Analyze Root-Level Two-Pass Structure (figureResFile & actors)
    let mut fig_res_indices = Vec::new();
    for (i, &cid) in root_children.iter().enumerate() {
        let Some(c) = tree.get(cid) else { continue };
        let child_name = c.name.trim();
        if let Some(rest) = child_name.strip_prefix("figureResFile") {
            fig_res_indices.push(i);
            let arg = rest.trim();
            if !arg.starts_with('"') || !arg.ends_with('"') {
                add_error(
                    &mut issues,
                    "C1.4_UNQUOTED_RUNTIME_PATH",
                    format!("figureResFile path must be enclosed in double quotes: '{child_name}'."),
                    Some(&format!("root/{child_name}")),
                );
            }
        } else if let Some(rest) = child_name.strip_prefix("morphBinaryFile") {
            let arg = rest.trim();
            if !arg.starts_with('"') || !arg.ends_with('"') {
                add_error(
                    &mut issues,
                    "C1.4_UNQUOTED_RUNTIME_PATH",
                    format!("morphBinaryFile path must be enclosed in double quotes: '{child_name}'."),
                    Some(&format!("root/{child_name}")),
                );
            }
        }
    }

    if fig_res_indices.len() < 2 {
        add_error(
            &mut issues,
            "C2.2_MISSING_TWO_PASS_FIGURERESFILE",
            format!(
                "Valid Poser CR2 files require two 'figureResFile' declarations at root level (Pass 1 before actor stubs, Pass 2 before full actors); found {}.",
                fig_res_indices.len()
            ),
            Some("root"),
        );
    } else {
        let pass1_res = tree
            .get(root_children[fig_res_indices[0]])
            .map(|n| n.name.trim())
            .unwrap_or("");
        let pass2_res = tree
            .get(root_children[fig_res_indices[1]])
            .map(|n| n.name.trim())
            .unwrap_or("");
        if pass1_res != pass2_res {
            add_error(
                &mut issues,
                "C2.4_MISMATCHED_FIGURERESFILE",
                format!("Pass 1 '{pass1_res}' does not match Pass 2 '{pass2_res}'."),
                Some("root"),
            );
        }
    }

    // Partition actors into Pass 1 (stubs) and Pass 2 (full definitions)
    let mut pass1_actors = Vec::new();
    let mut pass2_actors = Vec::new();
    let second_fig_res_idx = if fig_res_indices.len() >= 2 {
        Some(fig_res_indices[1])
    } else {
        None
    };

    for (i, &cid) in root_children.iter().enumerate() {
        let Some(c) = tree.get(cid) else { continue };
        if c.name.trim().starts_with("actor ") {
            if second_fig_res_idx.is_some_and(|s| i < s) {
                pass1_actors.push(cid);
            } else {
                pass2_actors.push(cid);
            }
        }
    }

    if pass1_actors.is_empty() {
        add_error(
            &mut issues,
            "C2.3_MISSING_ACTOR_STUBS",
            "Missing Pass 1 actor geometry stubs before second figureResFile declaration.".to_string(),
            Some("root"),
        );
    }
    if pass2_actors.is_empty() {
        add_error(
            &mut issues,
            "C2.5_MISSING_FULL_ACTORS",
            "Missing Pass 2 full actor definitions.".to_string(),
            Some("root"),
        );
    }

    let mut file_numbers = HashSet::new();
    let mut stub_names = Vec::new();
    let mut actors_with_geometry = HashSet::new();

    for &stub_id in &pass1_actors {
        let Some(stub) = tree.get(stub_id) else {
            continue;
        };
        let stub_trimmed = stub.name.trim();
        let (bone_name, file_num) = extract_actor_id(stub_trimmed);
        let stub_ref = stub_trimmed
            .strip_prefix("actor")
            .unwrap_or(stub_trimmed)
            .trim()
            .to_string();
        stub_names.push(stub_trimmed.to_string());

        if stub.children.iter().any(|&cid| {
            tree.get(cid)
                .is_some_and(|c| c.name.trim().starts_with("geomHandlerGeom "))
        }) {
            actors_with_geometry.insert(stub_ref);
        }

        if bone_name.chars().any(char::is_whitespace) {
            add_error(
                &mut issues,
                "C1.3_WHITESPACE_IN_ACTOR_NAME",
                format!(
                    "Actor stub '{stub_trimmed}' contains whitespace in its internal bone name '{bone_name}'; internal Poser actor and group names must not contain spaces."
                ),
                Some(&format!("root/{stub_trimmed}")),
            );
        }
        if let Some(fn_str) = file_num {
            file_numbers.insert(fn_str.to_string());
        } else {
            add_error(
                &mut issues,
                "C1.3_MISSING_ACTOR_SUFFIX",
                format!("Actor stub '{}' is missing ':<fileNumber>' suffix.", stub.name),
                Some(&format!("root/{}", stub.name)),
            );
        }

        for &cid in &stub.children {
            let Some(child) = tree.get(cid) else { continue };
            let cn = child.name.trim();
            if !cn.starts_with("storageOffset ") && !cn.starts_with("geomHandlerGeom ") {
                add_error(
                    &mut issues,
                    "C3.1_INVALID_STUB_CONTENT",
                    format!(
                        "Pass 1 actor stub '{}' contains non-stub property '{cn}' (only 'storageOffset' and 'geomHandlerGeom' allowed).",
                        stub.name
                    ),
                    Some(&format!("root/{}/{cn}", stub.name)),
                );
            } else if cn.starts_with("geomHandlerGeom ") {
                let parts: Vec<&str> = cn.split_whitespace().collect();
                if parts.len() > 3 {
                    add_error(
                        &mut issues,
                        "C1.3_WHITESPACE_IN_ACTOR_NAME",
                        format!(
                            "'{cn}' in stub '{stub_trimmed}' contains whitespace in its geometry group name; Wavefront OBJ group names must be single tokens."
                        ),
                        Some(&format!("root/{stub_trimmed}/{cn}")),
                    );
                }
            }
        }
    }

    // Pre-collect Pass 2 Full Actors map
    let mut full_actor_names = Vec::new();
    let mut full_actor_map: HashMap<String, NodeId> = HashMap::new();
    for &actor_id in &pass2_actors {
        let Some(actor) = tree.get(actor_id) else {
            continue;
        };
        let full_header = actor.name.trim().to_string();
        let ref_name = full_header
            .strip_prefix("actor")
            .unwrap_or(&full_header)
            .trim()
            .to_string();
        full_actor_names.push(full_header);
        full_actor_map.insert(ref_name, actor_id);
    }

    // Validate Pass 2 Full Actors
    for &actor_id in &pass2_actors {
        let Some(actor) = tree.get(actor_id) else {
            continue;
        };
        let full_header = actor.name.trim();
        let (bone_name, file_num) = extract_actor_id(full_header);

        if bone_name.chars().any(char::is_whitespace) {
            add_error(
                &mut issues,
                "C1.3_WHITESPACE_IN_ACTOR_NAME",
                format!(
                    "Actor '{full_header}' contains whitespace in its internal bone name '{bone_name}'; internal Poser actor names must not contain spaces."
                ),
                Some(&format!("root/{full_header}")),
            );
        }
        if let Some(fn_str) = file_num {
            file_numbers.insert(fn_str.to_string());
        } else {
            add_error(
                &mut issues,
                "C1.3_MISSING_ACTOR_SUFFIX",
                format!("Actor '{}' is missing ':<fileNumber>' suffix.", actor.name),
                Some(&format!("root/{}", actor.name)),
            );
        }

        let actor_path = format!("root/{full_header}");

        for &cid in &actor.children {
            let Some(child) = tree.get(cid) else { continue };
            let cn = child.name.trim();
            let prop_key = cn.split_whitespace().next().unwrap_or("");
            if prop_key == "geomCustom" {
                add_error(
                    &mut issues,
                    "C3.3_GEOMCUSTOM_IN_FIGURE_ACTOR",
                    format!(
                        "Actor '{full_header}' contains 'geomCustom'; figure actors backed by figureResFile must use Pass 1 'geomHandlerGeom' stubs instead."
                    ),
                    Some(&format!("{actor_path}/geomCustom")),
                );
            }
            if prop_key == "storageOffset" || prop_key == "geomHandlerGeom" {
                add_error(
                    &mut issues,
                    "C3.3_STUB_PROPS_IN_FULL_ACTOR",
                    format!("Pass 2 full actor '{full_header}' contains Pass 1 stub directive '{prop_key}'."),
                    Some(&format!("{actor_path}/{prop_key}")),
                );
            }
            if PROHIBITED_ACTOR_PROPS.contains(&prop_key) {
                add_error(
                    &mut issues,
                    "C3.7_PROHIBITED_ACTOR_PROPERTY",
                    format!("Actor '{full_header}' contains invalid CR2 actor property '{prop_key}'."),
                    Some(&format!("{actor_path}/{prop_key}")),
                );
            }
        }

        let has_name = actor.children.iter().any(|&cid| {
            tree.get(cid)
                .is_some_and(|c| c.name.trim().starts_with("name ") && c.name.trim().len() > 5)
        });
        let has_on_off = actor
            .children
            .iter()
            .any(|&cid| tree.get(cid).is_some_and(|c| matches!(c.name.trim(), "on" | "off")));
        let has_bend = actor
            .children
            .iter()
            .any(|&cid| tree.get(cid).is_some_and(|c| matches!(c.name.trim(), "bend 0" | "bend 1")));
        let parent_node = actor.children.iter().copied().find(|&cid| {
            tree.get(cid).is_some_and(|c| {
                let t = c.name.trim();
                t.starts_with("parent ") && !t["parent".len()..].trim().is_empty()
            })
        });
        let channels_node = actor
            .children
            .iter()
            .copied()
            .find(|&cid| tree.get(cid).is_some_and(|c| c.name.trim() == "channels"));
        let has_end_point = actor
            .children
            .iter()
            .any(|&cid| tree.get(cid).is_some_and(|c| c.name.trim().starts_with("endPoint ")));
        let has_origin = actor
            .children
            .iter()
            .any(|&cid| tree.get(cid).is_some_and(|c| c.name.trim().starts_with("origin ")));
        let has_orientation = actor
            .children
            .iter()
            .any(|&cid| tree.get(cid).is_some_and(|c| c.name.trim().starts_with("orientation ")));

        if !has_name || !has_on_off || !has_bend {
            add_error(
                &mut issues,
                "C3.4_MISSING_ACTOR_HEADER_PROPS",
                format!("Actor '{full_header}' is missing required header attributes ('name', 'on'/'off', 'bend')."),
                Some(&actor_path),
            );
        }

        let resolved_parent_val = if let Some(pid) = parent_node {
            let p_val = tree
                .get(pid)
                .map(|n| n.name.trim()["parent".len()..].trim().to_string())
                .unwrap_or_default();
            if bone_name == "BODY" {
                if p_val != "UNIVERSE" {
                    add_error(
                        &mut issues,
                        "C3.4_INVALID_BODY_PARENT",
                        format!("Root actor '{full_header}' must have 'parent UNIVERSE', found 'parent {p_val}'."),
                        Some(&format!("{actor_path}/parent")),
                    );
                }
            } else if p_val.starts_with("NONE") {
                add_error(
                    &mut issues,
                    "C3.4_INVALID_PARENT_NONE",
                    format!("Actor '{full_header}' has invalid parent '{p_val}'."),
                    Some(&format!("{actor_path}/parent")),
                );
            }
            p_val
        } else {
            add_error(
                &mut issues,
                "C3.4_MISSING_PARENT",
                format!("Actor '{full_header}' is missing 'parent' declaration."),
                Some(&actor_path),
            );
            String::new()
        };

        if !has_end_point || !has_origin || !has_orientation {
            add_error(
                &mut issues,
                "C3.6_MISSING_SPATIAL_VECTORS",
                format!("Actor '{full_header}' is missing 'endPoint', 'origin', or 'orientation'."),
                Some(&actor_path),
            );
        }

        let has_display_mode = actor
            .children
            .iter()
            .any(|&cid| tree.get(cid).is_some_and(|c| c.name.trim().starts_with("displayMode ")));
        let has_smooth_polys = actor
            .children
            .iter()
            .any(|&cid| tree.get(cid).is_some_and(|c| c.name.trim().starts_with("smoothPolys ")));
        if !has_display_mode || !has_smooth_polys {
            add_error(
                &mut issues,
                "C3.6_MISSING_ACTOR_FOOTER_PROPS",
                format!(
                    "Actor '{full_header}' is missing required post-channel rendering attributes (e.g. 'displayMode', 'smoothPolys')."
                ),
                Some(&actor_path),
            );
        }

        let ref_name = full_header
            .strip_prefix("actor")
            .unwrap_or(full_header)
            .trim();
        let has_geom_stub = actors_with_geometry.contains(ref_name);

        match channels_node {
            Some(ch_id) if tree.get(ch_id).is_some_and(|c| c.has_children_block) => {
                validate_actor_channels(
                    tree,
                    ch_id,
                    bone_name,
                    &resolved_parent_val,
                    has_geom_stub,
                    &full_actor_map,
                    &actor_path,
                    &mut issues,
                );
            }
            _ => {
                add_error(
                    &mut issues,
                    "C3.5_MISSING_CHANNELS",
                    format!("Actor '{full_header}' is missing 'channels' block."),
                    Some(&actor_path),
                );
            }
        }
    }

    if !pass1_actors.is_empty() && !pass2_actors.is_empty() && stub_names != full_actor_names {
        add_error(
            &mut issues,
            "C2.5_STUB_ACTOR_MISMATCH",
            format!(
                "Pass 1 actor stubs ({}) do not match Pass 2 full actors ({}) in count or order.",
                stub_names.len(),
                full_actor_names.len()
            ),
            Some("root"),
        );
    }

    if file_numbers.len() > 1 {
        let joined: Vec<String> = file_numbers.into_iter().collect();
        add_error(
            &mut issues,
            "C1.3_INCONSISTENT_FILE_NUMBERS",
            format!(
                "Multiple inconsistent actor file numbers found: {}.",
                joined.join(", ")
            ),
            Some("root"),
        );
    }

    // 3. Check root-level misplaced materials or invalid doc block
    for &cid in root_children {
        let Some(child) = tree.get(cid) else { continue };
        let cn = child.name.trim();
        if cn.starts_with("material ") {
            add_error(
                &mut issues,
                "C5.6_MATERIAL_AT_ROOT",
                format!(
                    "Material '{cn}' is placed at the root level; in CR2 files, all materials must be inside the 'figure' block."
                ),
                Some(&format!("root/{cn}")),
            );
        }
        if cn == "doc" {
            let has_add_tree = child
                .children
                .iter()
                .any(|&sc| tree.get(sc).is_some_and(|n| n.name.trim() == "addTree"));
            if has_add_tree {
                add_error(
                    &mut issues,
                    "C2.7_INVALID_DOC_ADDTREE",
                    "Root 'doc' block contains invalid directive 'addTree'.".to_string(),
                    Some("root/doc"),
                );
            }
        }
    }

    // 4. Validate Figure Block
    let figure_node = root_children
        .iter()
        .copied()
        .find(|&cid| tree.get(cid).is_some_and(|c| c.name.trim() == "figure"));
    match figure_node {
        Some(fig_id) if tree.get(fig_id).is_some_and(|f| f.has_children_block) => {
            validate_figure_block(tree, fig_id, &full_actor_map, &mut issues);
        }
        _ => {
            add_error(
                &mut issues,
                "C2.6_MISSING_FIGURE",
                "CR2 file is missing the 'figure' block.".to_string(),
                Some("root"),
            );
        }
    }

    // 5. Check Footer (setGeomHandlerOffset)
    let last_name = root_children
        .last()
        .and_then(|&id| tree.get(id))
        .map(|n| n.name.trim())
        .unwrap_or("none");
    if !last_name.starts_with("setGeomHandlerOffset") {
        add_error(
            &mut issues,
            "C2.7_MISSING_GEOM_HANDLER_OFFSET",
            format!("CR2 root block should end with 'setGeomHandlerOffset 0 <y> 0', found '{last_name}'."),
            Some("root"),
        );
    }

    let _ = add_warning;
    build_result(issues)
}

fn extract_actor_id(header: &str) -> (&str, Option<&str>) {
    let raw = header
        .trim()
        .strip_prefix("actor")
        .unwrap_or(header)
        .trim();
    if let Some((bone_name, file_num)) = raw.rsplit_once(':') {
        (bone_name, Some(file_num))
    } else {
        (raw, None)
    }
}

#[allow(clippy::too_many_arguments)]
fn validate_actor_channels(
    tree: &PoserTree,
    channels_id: NodeId,
    bone_name: &str,
    parent_val: &str,
    has_geom_stub: bool,
    full_actor_map: &HashMap<String, NodeId>,
    actor_path: &str,
    issues: &mut Vec<Cr2ValidationIssue>,
) {
    let ch_path = format!("{actor_path}/channels");
    let children = tree.sub_nodes(channels_id);

    let groups_node = children
        .iter()
        .copied()
        .find(|&cid| tree.get(cid).is_some_and(|c| c.name.trim() == "groups"));
    match groups_node {
        Some(gid) if tree.get(gid).is_some_and(|g| g.has_children_block) => {
            if tree.sub_node_count(gid) == 0 {
                issues.push(Cr2ValidationIssue {
                    code: "C4.4_EMPTY_GROUPS".to_string(),
                    severity: Cr2IssueSeverity::Error,
                    message: format!(
                        "The 'groups' block in '{bone_name}' is empty (missing 'groupNode Transform' / 'Other')."
                    ),
                    path: Some(format!("{ch_path}/groups")),
                });
            }
        }
        _ => {
            issues.push(Cr2ValidationIssue {
                code: "C4.4_MISSING_GROUPS".to_string(),
                severity: Cr2IssueSeverity::Error,
                message: format!("Channels in '{bone_name}' is missing 'groups' block."),
                path: Some(ch_path.clone()),
            });
        }
    }

    let mut first_offset_a: Option<usize> = None;
    let mut first_rotate: Option<usize> = None;
    let mut last_rotate: Option<usize> = None;
    let mut first_offset_b: Option<usize> = None;
    let mut has_joint_or_twist = false;

    for (i, &ch_id) in children.iter().enumerate() {
        let Some(ch) = tree.get(ch_id) else { continue };
        let ch_header = ch.name.trim();
        if ch_header == "groups" || ch_header.starts_with("weightMap") {
            continue;
        }
        let current_path = format!("{ch_path}/{ch_header}");

        if PROHIBITED_CHANNEL_TYPES
            .iter()
            .any(|bad| ch_header == *bad || ch_header.starts_with(&format!("{bad} ")))
        {
            issues.push(Cr2ValidationIssue {
                code: "C4.2_INVALID_SCALE_CHANNEL_TYPE".to_string(),
                severity: Cr2IssueSeverity::Error,
                message: format!(
                    "Channel '{ch_header}' in '{bone_name}' uses invalid per-axis scale syntax; must be 'scaleX xScale', 'scaleY yScale', 'scaleZ zScale' (or 'propagatingScale*')."
                ),
                path: Some(current_path.clone()),
            });
        }

        let ch_type = ch_header.split_whitespace().next().unwrap_or("");
        let is_offset_a = matches!(ch_type, "xOffsetA" | "yOffsetA" | "zOffsetA");
        let is_offset_b = matches!(ch_type, "xOffsetB" | "yOffsetB" | "zOffsetB");
        let is_offset = is_offset_a || is_offset_b;

        if is_offset_a {
            if first_offset_a.is_none() {
                first_offset_a = Some(i);
            }
        } else if matches!(ch_type, "rotateX" | "rotateY" | "rotateZ") {
            if first_rotate.is_none() {
                first_rotate = Some(i);
            }
            last_rotate = Some(i);
        } else if is_offset_b {
            if first_offset_b.is_none() {
                first_offset_b = Some(i);
            }
        } else if ch_type.starts_with("joint")
            || ch_type.starts_with("twist")
            || ch_type.starts_with("smoothScale")
        {
            has_joint_or_twist = true;

            let other_actor_node = ch.children.iter().copied().find(|&cid| {
                tree.get(cid)
                    .is_some_and(|c| c.name.trim().starts_with("otherActor "))
            });
            let is_flipped = ch
                .children
                .iter()
                .any(|&cid| tree.get(cid).is_some_and(|c| c.name.trim() == "flipped"));

            if let Some(oa_id) = other_actor_node {
                let oa_ref = tree
                    .get(oa_id)
                    .map(|n| n.name.trim()["otherActor".len()..].trim())
                    .unwrap_or("");
                if oa_ref == "BODY" || oa_ref.starts_with("BODY:") {
                    issues.push(Cr2ValidationIssue {
                        code: "C4.8_DEFORMER_REFERENCES_BODY".to_string(),
                        severity: Cr2IssueSeverity::Error,
                        message: format!(
                            "Deformer channel '{ch_header}' in '{bone_name}' has 'otherActor {oa_ref}'; 'BODY' has no geometry and must never be referenced by joint deformers."
                        ),
                        path: Some(format!("{current_path}/otherActor")),
                    });
                } else if !full_actor_map.is_empty()
                    && !full_actor_map.contains_key(oa_ref)
                    && (!is_flipped || has_geom_stub)
                {
                    issues.push(Cr2ValidationIssue {
                        code: "C4.8_UNKNOWN_OTHER_ACTOR".to_string(),
                        severity: Cr2IssueSeverity::Error,
                        message: format!(
                            "Deformer channel '{ch_header}' in '{bone_name}' references non-existent actor 'otherActor {oa_ref}'."
                        ),
                        path: Some(format!("{current_path}/otherActor")),
                    });
                }
            }

            if ch_type.starts_with("twist") {
                let start_node = ch.children.iter().copied().find(|&cid| {
                    tree.get(cid)
                        .is_some_and(|c| c.name.trim().starts_with("startPt "))
                });
                let end_node = ch.children.iter().copied().find(|&cid| {
                    tree.get(cid)
                        .is_some_and(|c| c.name.trim().starts_with("endPt "))
                });
                let start_count = start_node
                    .and_then(|id| tree.get(id))
                    .map(|n| n.name.split_whitespace().count())
                    .unwrap_or(0);
                let end_count = end_node
                    .and_then(|id| tree.get(id))
                    .map(|n| n.name.split_whitespace().count())
                    .unwrap_or(0);
                if start_count != 2 || end_count != 2 {
                    issues.push(Cr2ValidationIssue {
                        code: "C4.9_INVALID_TWIST_ENDPOINTS".to_string(),
                        severity: Cr2IssueSeverity::Error,
                        message: format!(
                            "Twist channel '{ch_header}' in '{bone_name}' must specify 1D scalar 'startPt <float>' and 'endPt <float>'."
                        ),
                        path: Some(current_path.clone()),
                    });
                }
            } else if ch_type.starts_with("smoothScale") {
                let has_zones = ch.children.iter().any(|&cid| {
                    tree.get(cid)
                        .is_some_and(|c| c.name.trim().starts_with("smoothZones "))
                });
                let has_invalid = ch.children.iter().any(|&cid| {
                    tree.get(cid).is_some_and(|c| {
                        let k = c.name.split_whitespace().next().unwrap_or("");
                        matches!(k, "center" | "startPt" | "endPt" | "matrixActor")
                    })
                });
                if !has_zones || has_invalid {
                    issues.push(Cr2ValidationIssue {
                        code: "C4.10_INVALID_SMOOTHSCALE_PROPS".to_string(),
                        severity: Cr2IssueSeverity::Error,
                        message: format!(
                            "SmoothScale channel '{ch_header}' in '{bone_name}' must declare 'smoothZones' and must not contain 'center', 'startPt', 'endPt', or 'matrixActor'."
                        ),
                        path: Some(current_path.clone()),
                    });
                }
            } else if ch_type.starts_with("joint") {
                let has_angles = ch.children.iter().any(|&cid| {
                    tree.get(cid)
                        .is_some_and(|c| c.name.trim().starts_with("angles "))
                });
                if !has_angles {
                    issues.push(Cr2ValidationIssue {
                        code: "C4.11_INVALID_JOINT_PARAMS".to_string(),
                        severity: Cr2IssueSeverity::Error,
                        message: format!(
                            "Joint channel '{ch_header}' in '{bone_name}' is missing required 'angles' declaration."
                        ),
                        path: Some(current_path.clone()),
                    });
                }
            }
        }

        // Validate keys block
        let keys_idx_opt = ch
            .children
            .iter()
            .position(|&cid| tree.get(cid).is_some_and(|c| c.name.trim() == "keys"));
        match keys_idx_opt {
            None => {
                issues.push(Cr2ValidationIssue {
                    code: "C4.1_MISSING_KEYS".to_string(),
                    severity: Cr2IssueSeverity::Error,
                    message: format!("Channel '{ch_header}' in '{bone_name}' is missing 'keys' block."),
                    path: Some(current_path.clone()),
                });
            }
            Some(k_pos) => {
                let keys_id = ch.children[k_pos];
                let keys_node = tree.get(keys_id);
                if keys_node.is_none_or(|k| !k.has_children_block) {
                    issues.push(Cr2ValidationIssue {
                        code: "C4.1_BARE_KEYS_NODE".to_string(),
                        severity: Cr2IssueSeverity::Error,
                        message: format!(
                            "Channel '{ch_header}' in '{bone_name}' has a bare 'keys' line without '{{ static ... k 0 ... }}' block."
                        ),
                        path: Some(format!("{current_path}/keys")),
                    });
                } else if is_offset
                    && let Some(kn) = keys_node {
                        let is_static_one = kn.children.iter().any(|&cid| {
                            tree.get(cid).is_some_and(|c| {
                                let parts: Vec<&str> = c.name.split_whitespace().collect();
                                parts.len() == 2 && parts[0] == "static" && parts[1] == "1"
                            })
                        });
                        let k_node = kn.children.iter().copied().find(|&cid| {
                            tree.get(cid)
                                .is_some_and(|c| c.name.trim().starts_with("k "))
                        });
                        if is_static_one
                            && let Some(kid) = k_node
                                && let Some(k_str) = tree.get(kid).map(|n| n.name.trim()) {
                                    let parts: Vec<&str> = k_str.split_whitespace().collect();
                                    let k_val = parts
                                        .get(2)
                                        .and_then(|s| s.parse::<f64>().ok())
                                        .unwrap_or(0.0);
                                    if k_val != 0.0 {
                                        issues.push(Cr2ValidationIssue {
                                            code: "C4.6_NONZERO_STATIC_OFFSET_KEY".to_string(),
                                            severity: Cr2IssueSeverity::Error,
                                            message: format!(
                                                "Static offset channel '{ch_header}' in '{bone_name}' has non-zero keyframe '{k_str}'; static offset channels must use 'k 0 0' while 'initValue' and 'staticValue' hold the offset."
                                            ),
                                            path: Some(format!("{current_path}/keys")),
                                        });
                                    }
                                }
                    }
            }
        }

        let has_interp = ch.children.iter().any(|&cid| {
            tree.get(cid).is_some_and(|c| {
                matches!(c.name.trim(), "interpStyleLocked 0" | "interpStyleLocked 1")
            })
        });
        if !has_interp {
            issues.push(Cr2ValidationIssue {
                code: "C4.1_MISSING_INTERP_STYLE_LOCKED".to_string(),
                severity: Cr2IssueSeverity::Error,
                message: format!("Channel '{ch_header}' in '{bone_name}' is missing 'interpStyleLocked 0'."),
                path: Some(current_path.clone()),
            });
        }

        if let Some(op_idx) = ch.children.iter().position(|&cid| {
            tree.get(cid)
                .is_some_and(|c| c.name.trim() == "valueOpDeltaAdd")
        }) {
            if let Some(keys_idx) = keys_idx_opt
                && op_idx < keys_idx {
                    issues.push(Cr2ValidationIssue {
                        code: "C4.3_ERC_BEFORE_KEYS".to_string(),
                        severity: Cr2IssueSeverity::Error,
                        message: format!(
                            "In channel '{ch_header}' of '{bone_name}', 'valueOpDeltaAdd' must appear after 'keys' and 'interpStyleLocked'."
                        ),
                        path: Some(current_path.clone()),
                    });
                }
            let op_id = ch.children[op_idx];
            let first_arg = tree
                .get(op_id)
                .and_then(|op| {
                    if !op.children.is_empty() {
                        tree.get(op.children[0]).map(|c| c.name.trim())
                    } else {
                        ch.children
                            .get(op_idx + 1)
                            .and_then(|&nid| tree.get(nid))
                            .map(|c| c.name.trim())
                    }
                })
                .unwrap_or("");
            if first_arg == "_SELF_" {
                issues.push(Cr2ValidationIssue {
                    code: "C4.3_ERC_SELF_SYNTAX".to_string(),
                    severity: Cr2IssueSeverity::Warning,
                    message: format!(
                        "Channel '{ch_header}' in '{bone_name}' uses '_SELF_' in valueOpDeltaAdd instead of 'Figure'."
                    ),
                    path: Some(current_path),
                });
            }
        }
    }

    if let (Some(fr), Some(lr)) = (first_rotate, last_rotate) {
        match (first_offset_a, first_offset_b) {
            (Some(oa), Some(ob)) => {
                if oa > fr || ob < lr {
                    issues.push(Cr2ValidationIssue {
                        code: "C4.6_INVALID_OFFSET_ORDER".to_string(),
                        severity: Cr2IssueSeverity::Error,
                        message: format!(
                            "In actor '{bone_name}', '*OffsetA' channels must precede rotation channels and '*OffsetB' channels must follow rotation channels."
                        ),
                        path: Some(ch_path.clone()),
                    });
                }
            }
            _ => {
                issues.push(Cr2ValidationIssue {
                    code: "C4.6_MISSING_OFFSET_CHANNELS".to_string(),
                    severity: Cr2IssueSeverity::Error,
                    message: format!(
                        "Actor '{bone_name}' has rotation channels but is missing '*OffsetA' and/or '*OffsetB' joint origin offset channels."
                    ),
                    path: Some(ch_path.clone()),
                });
            }
        }
    }

    let parent_is_body_or_universe = parent_val.is_empty()
        || parent_val == "UNIVERSE"
        || parent_val == "BODY"
        || parent_val.starts_with("BODY:")
        || parent_val.starts_with("NONE");
    if bone_name != "BODY" && !parent_is_body_or_universe && !has_joint_or_twist {
        issues.push(Cr2ValidationIssue {
            code: "C4.8_MISSING_JOINT_DEFORMERS".to_string(),
            severity: Cr2IssueSeverity::Error,
            message: format!(
                "Bone actor '{bone_name}' (parent '{parent_val}') is missing Poser joint deformation channels ('jointX/Y/Z', 'twistX/Y/Z', 'smoothScaleX/Y/Z')."
            ),
            path: Some(ch_path),
        });
    }
}

fn validate_figure_block(
    tree: &PoserTree,
    figure_id: NodeId,
    full_actor_map: &HashMap<String, NodeId>,
    issues: &mut Vec<Cr2ValidationIssue>,
) {
    let fig_path = "root/figure";
    let children = tree.sub_nodes(figure_id);

    let has_name = children.iter().any(|&cid| {
        tree.get(cid)
            .is_some_and(|c| c.name.trim().starts_with("name ") && c.name.trim().len() > 5)
    });
    let has_root = children.iter().any(|&cid| {
        tree.get(cid)
            .is_some_and(|c| c.name.trim().starts_with("root ") && c.name.trim().len() > 5)
    });
    let has_default_pick = children.iter().any(|&cid| {
        tree.get(cid)
            .is_some_and(|c| c.name.trim().starts_with("defaultPick ") && c.name.trim().len() > 12)
    });
    let has_allows_bending = children.iter().any(|&cid| {
        tree.get(cid)
            .is_some_and(|c| matches!(c.name.trim(), "allowsBending 0" | "allowsBending 1"))
    });

    if !has_name || !has_root {
        issues.push(Cr2ValidationIssue {
            code: "C5.1_MISSING_FIGURE_ROOT".to_string(),
            severity: Cr2IssueSeverity::Error,
            message: "The 'figure' block must declare 'name' and 'root BODY:<id>'.".to_string(),
            path: Some(fig_path.to_string()),
        });
    }
    if !has_default_pick || !has_allows_bending {
        issues.push(Cr2ValidationIssue {
            code: "C5.3_MISSING_FIGURE_FLAGS".to_string(),
            severity: Cr2IssueSeverity::Error,
            message: "The 'figure' block is missing required directives ('defaultPick', 'allowsBending').".to_string(),
            path: Some(fig_path.to_string()),
        });
    }

    let mut valid_add_child_count = 0usize;
    let mut valid_weld_count = 0usize;
    let mut i = 0;

    while i < children.len() {
        let line = tree.get(children[i]).map(|c| c.name.trim()).unwrap_or("");

        if line.starts_with("addChildNodes ")
            || (line.split_whitespace().count() >= 3
                && line.split_whitespace().nth(1) == Some("addChild"))
        {
            issues.push(Cr2ValidationIssue {
                code: "C5.2_INVALID_ADDCHILD_SYNTAX".to_string(),
                severity: Cr2IssueSeverity::Error,
                message: format!(
                    "Invalid single-line hierarchy syntax '{line}' in 'figure'; Poser requires two-line 'addChild <child>\\n\\t<parent>'."
                ),
                path: Some(format!("{fig_path}/{line}")),
            });
        } else if let Some(rest) = line.strip_prefix("addChild ") {
            let child_ref = rest.trim();
            let next_line = children
                .get(i + 1)
                .and_then(|&cid| tree.get(cid))
                .map(|c| c.name.trim())
                .unwrap_or("");
            if next_line.is_empty()
                || next_line.starts_with("addChild")
                || next_line.starts_with("defaultPick")
                || next_line.starts_with("weld")
            {
                issues.push(Cr2ValidationIssue {
                    code: "C5.2_MISSING_ADDCHILD_PARENT_LINE".to_string(),
                    severity: Cr2IssueSeverity::Error,
                    message: format!(
                        "'addChild {child_ref}' in 'figure' is missing its following '<parentBone>:<id>' line."
                    ),
                    path: Some(format!("{fig_path}/{line}")),
                });
            } else {
                valid_add_child_count += 1;
                if !full_actor_map.is_empty() && !full_actor_map.contains_key(child_ref) {
                    issues.push(Cr2ValidationIssue {
                        code: "C5.2_UNKNOWN_CHILD_ACTOR".to_string(),
                        severity: Cr2IssueSeverity::Warning,
                        message: format!("'addChild' references unknown actor '{child_ref}'."),
                        path: Some(fig_path.to_string()),
                    });
                }
                if !full_actor_map.is_empty() && !full_actor_map.contains_key(next_line) {
                    issues.push(Cr2ValidationIssue {
                        code: "C5.2_UNKNOWN_PARENT_ACTOR".to_string(),
                        severity: Cr2IssueSeverity::Warning,
                        message: format!("'addChild' parent line references unknown actor '{next_line}'."),
                        path: Some(fig_path.to_string()),
                    });
                }
                i += 1;
            }
        }

        if line.starts_with("weldNodes ") {
            issues.push(Cr2ValidationIssue {
                code: "C5.4_INVALID_WELD_SYNTAX".to_string(),
                severity: Cr2IssueSeverity::Error,
                message: format!(
                    "Invalid 'weldNodes' syntax '{line}' in 'figure'; Poser requires two-line 'weld <child>\\n\\t<parent>'."
                ),
                path: Some(format!("{fig_path}/{line}")),
            });
        } else if line.starts_with("weld ") {
            let next_line = children
                .get(i + 1)
                .and_then(|&cid| tree.get(cid))
                .map(|c| c.name.trim())
                .unwrap_or("");
            if next_line.is_empty()
                || next_line.starts_with("weld")
                || next_line.starts_with("allowsBending")
                || next_line.starts_with("material ")
                || !next_line.contains(':')
            {
                issues.push(Cr2ValidationIssue {
                    code: "C5.4_MISSING_WELD_PARENT_LINE".to_string(),
                    severity: Cr2IssueSeverity::Error,
                    message: format!(
                        "'{line}' in 'figure' is missing its following '<parentBone>:<id>' line."
                    ),
                    path: Some(format!("{fig_path}/{line}")),
                });
            } else {
                valid_weld_count += 1;
                i += 1;
            }
        }

        if line.starts_with("figureResFile") || line.starts_with("runLoop") {
            issues.push(Cr2ValidationIssue {
                code: "C5.5_PROHIBITED_FIGURE_DIRECTIVE".to_string(),
                severity: Cr2IssueSeverity::Error,
                message: format!("Directive '{line}' is not valid inside the 'figure' block."),
                path: Some(format!("{fig_path}/{line}")),
            });
        }

        i += 1;
    }

    if full_actor_map.len() > 1 && valid_add_child_count == 0 {
        issues.push(Cr2ValidationIssue {
            code: "C5.2_NO_VALID_ADDCHILD".to_string(),
            severity: Cr2IssueSeverity::Error,
            message: "The 'figure' block contains no valid two-line 'addChild' hierarchy links."
                .to_string(),
            path: Some(fig_path.to_string()),
        });
    }
    if full_actor_map.len() > 2 && valid_weld_count == 0 {
        issues.push(Cr2ValidationIssue {
            code: "C5.4_MISSING_WELDS".to_string(),
            severity: Cr2IssueSeverity::Error,
            message: "The 'figure' block contains no 'weld' statements.".to_string(),
            path: Some(fig_path.to_string()),
        });
    }

    let materials: Vec<NodeId> = children
        .iter()
        .copied()
        .filter(|&cid| {
            tree.get(cid)
                .is_some_and(|c| c.name.trim().starts_with("material "))
        })
        .collect();
    if materials.is_empty() {
        issues.push(Cr2ValidationIssue {
            code: "C5.6_MISSING_MATERIALS_IN_FIGURE".to_string(),
            severity: Cr2IssueSeverity::Error,
            message: "The 'figure' block contains no 'material' blocks (all CR2 materials must reside inside 'figure').".to_string(),
            path: Some(fig_path.to_string()),
        });
    } else {
        for mat_id in materials {
            let mat_name = tree
                .get(mat_id)
                .map(|m| m.name.trim().to_string())
                .unwrap_or_default();
            validate_material_block(tree, mat_id, &format!("{fig_path}/{mat_name}"), issues);
        }
    }
}

pub(crate) fn validate_material_block(
    tree: &PoserTree,
    mat_id: NodeId,
    mat_path: &str,
    issues: &mut Vec<Cr2ValidationIssue>,
) {
    let Some(mat_node) = tree.get(mat_id) else {
        return;
    };
    let mat_name = mat_node.name.trim();

    for &cid in &mat_node.children {
        let Some(child) = tree.get(cid) else { continue };
        let line = child.name.trim();

        if line.starts_with("nsExponent ") {
            issues.push(Cr2ValidationIssue {
                code: "C6.1_LOWERCASE_NSEXPONENT".to_string(),
                severity: Cr2IssueSeverity::Error,
                message: format!("Material '{mat_name}' uses lowercase 'nsExponent'; Poser requires 'NsExponent'."),
                path: Some(format!("{mat_path}/nsExponent")),
            });
        }
        if line.starts_with("specularMap ") {
            issues.push(Cr2ValidationIssue {
                code: "C6.2_INVALID_SPECULARMAP_KEYWORD".to_string(),
                severity: Cr2IssueSeverity::Error,
                message: format!(
                    "Material '{mat_name}' uses non-existent Poser legacy keyword 'specularMap' (use 'shaderTree' nodeInput 'Highlight_Color')."
                ),
                path: Some(format!("{mat_path}/specularMap")),
            });
        }
        if line.starts_with("textureMap ")
            || line.starts_with("bumpMap ")
            || line.starts_with("transparencyMap ")
            || line.starts_with("reflectionMap ")
        {
            let map_keyword = line.split_whitespace().next().unwrap_or("");
            let rest = line[map_keyword.len()..].trim();
            if rest != "NO_MAP" {
                if !rest.starts_with('"') {
                    issues.push(Cr2ValidationIssue {
                        code: "C1.4_UNQUOTED_MAP_PATH".to_string(),
                        severity: Cr2IssueSeverity::Error,
                        message: format!(
                            "Map '{map_keyword}' in '{mat_name}' must be quoted or 'NO_MAP': '{line}'."
                        ),
                        path: Some(format!("{mat_path}/{map_keyword}")),
                    });
                }
                if let Some(after_open) = rest.strip_prefix('"')
                    && let Some(close_idx) = after_open.find('"') {
                        let after_quote = after_open[close_idx + 1..].trim();
                        if !after_quote.is_empty() {
                            issues.push(Cr2ValidationIssue {
                                code: "C6.2_INLINE_MAP_FLAGS".to_string(),
                                severity: Cr2IssueSeverity::Error,
                                message: format!(
                                    "Map '{map_keyword}' in '{mat_name}' places '{after_quote}' inline on the same line; Poser requires '0 0' on the following line."
                                ),
                                path: Some(format!("{mat_path}/{map_keyword}")),
                            });
                        }
                    }
            }
        }
        if line == "shaderTree" {
            let first_shader = child
                .children
                .first()
                .and_then(|&id| tree.get(id))
                .map(|n| n.name.trim())
                .unwrap_or("");
            if first_shader != r#"node "poser" "PoserSurface""# {
                let found_label = if first_shader.is_empty() {
                    "empty"
                } else {
                    first_shader
                };
                issues.push(Cr2ValidationIssue {
                    code: "C6.3_INVALID_SHADERTREE".to_string(),
                    severity: Cr2IssueSeverity::Error,
                    message: format!(
                        "Material '{mat_name}' has a 'shaderTree' missing root 'node \"poser\" \"PoserSurface\"' as its first child (found '{found_label}')."
                    ),
                    path: Some(format!("{mat_path}/shaderTree")),
                });
            }
            for &s_id in &child.children {
                let Some(s_node) = tree.get(s_id) else {
                    continue;
                };
                let s_name = s_node.name.trim();
                if !s_name.starts_with("node ") {
                    continue;
                }
                for &inp_id in &s_node.children {
                    let Some(inp) = tree.get(inp_id) else {
                        continue;
                    };
                    let inp_name = inp.name.trim();
                    if !inp_name.starts_with("nodeInput ") {
                        continue;
                    }
                    let has_parm_r = inp.children.iter().any(|&id| {
                        tree.get(id)
                            .is_some_and(|c| c.name.trim().starts_with("parmR "))
                    });
                    let has_parm_g = inp.children.iter().any(|&id| {
                        tree.get(id)
                            .is_some_and(|c| c.name.trim().starts_with("parmG "))
                    });
                    let has_parm_b = inp.children.iter().any(|&id| {
                        tree.get(id)
                            .is_some_and(|c| c.name.trim().starts_with("parmB "))
                    });
                    let has_node = inp.children.iter().any(|&id| {
                        tree.get(id)
                            .is_some_and(|c| c.name.trim().starts_with("node "))
                    });
                    let has_file = inp.children.iter().any(|&id| {
                        tree.get(id)
                            .is_some_and(|c| c.name.trim().starts_with("file "))
                    });
                    if !has_parm_r || !has_parm_g || !has_parm_b || !has_node || !has_file {
                        issues.push(Cr2ValidationIssue {
                            code: "C6.3_INVALID_SHADERTREE".to_string(),
                            severity: Cr2IssueSeverity::Error,
                            message: format!(
                                "Shader '{inp_name}' in '{s_name}' of '{mat_name}' is missing required Poser shader parameters ('parmR', 'parmG', 'parmB', 'node', 'file')."
                            ),
                            path: Some(format!("{mat_path}/shaderTree/{s_name}/{inp_name}")),
                        });
                    }
                }
            }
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
