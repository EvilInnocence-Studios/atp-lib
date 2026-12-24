use crate::core::{NodeId, PoserTree};
use crate::model::format_f64;

/// Typed handle to a Poser `material <materialName>` block.
#[derive(Debug, Clone)]
pub struct MaterialNode {
    pub id: NodeId,
    pub material_name: String,
    specular_map_path: Option<String>,
}

impl MaterialNode {
    pub fn create(tree: &mut PoserTree, parent: NodeId, material_name: &str) -> Self {
        let id = tree.add_child(parent, &format!("material {material_name}"));
        tree.set_has_children_block(id, true);

        tree.add_property(id, "KdColor 1 1 1 1");
        tree.add_property(id, "KaColor 0 0 0 1");
        tree.add_property(id, "KsColor 0 0 0 1");
        tree.add_property(id, "TextureColor 1 1 1 1");
        tree.add_property(id, "NsExponent 50");
        tree.add_property(id, "tMin 0");
        tree.add_property(id, "tMax 0");
        tree.add_property(id, "tExpo 0.6");
        tree.add_property(id, "bumpStrength 1");
        tree.add_property(id, "ksIgnoreTexture 0");
        tree.add_property(id, "reflectThruLights 1");
        tree.add_property(id, "reflectThruKd 0");
        tree.add_property(id, "textureMap NO_MAP");
        tree.add_property(id, "bumpMap NO_MAP");
        tree.add_property(id, "reflectionMap NO_MAP");
        tree.add_property(id, "transparencyMap NO_MAP");
        tree.add_property(id, "ReflectionColor 1 1 1 1");
        tree.add_property(id, "reflectionStrength 1");

        Self {
            id,
            material_name: material_name.to_string(),
            specular_map_path: None,
        }
    }

    pub fn from_existing(id: NodeId, material_name: impl Into<String>) -> Self {
        Self {
            id,
            material_name: material_name.into(),
            specular_map_path: None,
        }
    }

    pub fn set_texture_map(&mut self, tree: &mut PoserTree, texture_path: &str) -> &mut Self {
        self.set_map_property(tree, "textureMap", texture_path);
        if self.has_shader_tree(tree) {
            self.rebuild_shader_tree(tree);
        }
        self
    }

    pub fn set_colors(
        &mut self,
        tree: &mut PoserTree,
        kd: Option<[f64; 3]>,
        ka: Option<[f64; 3]>,
        ks: Option<[f64; 3]>,
    ) -> &mut Self {
        if let Some(c) = kd {
            let line = format!(
                "KdColor {} {} {} 1",
                format_f64(c[0], 6),
                format_f64(c[1], 6),
                format_f64(c[2], 6)
            );
            self.set_or_add_property(tree, "KdColor", &line);
        }
        if let Some(c) = ka {
            let line = format!(
                "KaColor {} {} {} 1",
                format_f64(c[0], 6),
                format_f64(c[1], 6),
                format_f64(c[2], 6)
            );
            self.set_or_add_property(tree, "KaColor", &line);
        }
        if let Some(c) = ks {
            let line = format!(
                "KsColor {} {} {} 1",
                format_f64(c[0], 6),
                format_f64(c[1], 6),
                format_f64(c[2], 6)
            );
            self.set_or_add_property(tree, "KsColor", &line);
        }
        if self.has_shader_tree(tree) {
            self.rebuild_shader_tree(tree);
        }
        self
    }

    pub fn set_diffuse_color(
        &mut self,
        tree: &mut PoserTree,
        r: f64,
        g: f64,
        b: f64,
        a: f64,
    ) -> &mut Self {
        let line = format!(
            "KdColor {} {} {} {}",
            format_f64(r, 4),
            format_f64(g, 4),
            format_f64(b, 4),
            format_f64(a, 4)
        );
        self.set_or_add_property(tree, "KdColor", &line);
        if self.has_shader_tree(tree) {
            self.rebuild_shader_tree(tree);
        }
        self
    }

    pub fn set_transparency_map(
        &mut self,
        tree: &mut PoserTree,
        texture_path: &str,
        t_min: f64,
        t_max: f64,
        t_expo: f64,
    ) -> &mut Self {
        self.set_or_add_property(tree, "tMin", &format!("tMin {t_min}"));
        self.set_or_add_property(tree, "tMax", &format!("tMax {t_max}"));
        self.set_or_add_property(tree, "tExpo", &format!("tExpo {t_expo}"));
        self.set_map_property(tree, "transparencyMap", texture_path);
        if self.has_shader_tree(tree) {
            self.rebuild_shader_tree(tree);
        }
        self
    }

    pub fn set_bump_map(
        &mut self,
        tree: &mut PoserTree,
        texture_path: &str,
        bump_strength: f64,
    ) -> &mut Self {
        self.set_or_add_property(tree, "bumpStrength", &format!("bumpStrength {bump_strength}"));
        self.set_map_property(tree, "bumpMap", texture_path);
        if self.has_shader_tree(tree) {
            self.rebuild_shader_tree(tree);
        }
        self
    }

    pub fn set_specular_map(&mut self, tree: &mut PoserTree, texture_path: &str) -> &mut Self {
        let clean = texture_path
            .strip_prefix('"')
            .and_then(|s| s.strip_suffix('"'))
            .unwrap_or(texture_path);
        self.specular_map_path = if !clean.is_empty() && clean != "NO_MAP" {
            Some(clean.to_string())
        } else {
            None
        };
        self.rebuild_shader_tree(tree);
        self
    }

    pub fn set_ns_exponent(&self, tree: &mut PoserTree, ns_exponent: f64) {
        self.set_or_add_property(tree, "NsExponent", &format!("NsExponent {ns_exponent}"));
    }

    pub fn get_texture_map(&self, tree: &PoserTree) -> Option<String> {
        self.extract_map_path(tree, "textureMap")
    }

    pub fn get_transparency_map(&self, tree: &PoserTree) -> Option<String> {
        self.extract_map_path(tree, "transparencyMap")
    }

    pub fn get_bump_map(&self, tree: &PoserTree) -> Option<String> {
        self.extract_map_path(tree, "bumpMap")
    }

    pub fn get_specular_map(&self, tree: &PoserTree) -> Option<String> {
        if let Some(p) = &self.specular_map_path {
            return Some(p.clone());
        }
        if let Some(shader_tree_id) = tree.find_child(self.id, "shaderTree", false)
            && let Some(spec_node) = tree
                .sub_nodes(shader_tree_id)
                .iter()
                .copied()
                .find(|&cid| tree.get(cid).is_some_and(|n| n.name == r#"node "image_map" "Specular_Map""#))
                && let Some(img_source) = tree
                    .sub_nodes(spec_node)
                    .iter()
                    .copied()
                    .find(|&cid| tree.get(cid).is_some_and(|n| n.name == r#"nodeInput "Image_Source""#))
                    && let Some(file_prop) = tree.find_child(img_source, "file", false)
                        && let Some(n) = tree.get(file_prop) {
                            let rest = n.name.strip_prefix("file").unwrap_or("").trim();
                            let unquoted = rest
                                .strip_prefix('"')
                                .and_then(|s| s.strip_suffix('"'))
                                .unwrap_or(rest);
                            return Some(unquoted.to_string());
                        }
        self.extract_map_path(tree, "specularMap")
    }

    pub fn get_diffuse_color(&self, tree: &PoserTree) -> Option<[f64; 4]> {
        self.extract_color(tree, "KdColor")
    }

    fn has_shader_tree(&self, tree: &PoserTree) -> bool {
        self.specular_map_path.is_some()
            || tree
                .sub_nodes(self.id)
                .iter()
                .any(|&cid| tree.get(cid).is_some_and(|n| n.name == "shaderTree"))
    }

    fn rebuild_shader_tree(&self, tree: &mut PoserTree) {
        let shader_tree_id = tree
            .sub_nodes(self.id)
            .iter()
            .copied()
            .find(|&cid| tree.get(cid).is_some_and(|n| n.name == "shaderTree"))
            .unwrap_or_else(|| {
                let id = tree.add_child(self.id, "shaderTree");
                tree.set_has_children_block(id, true);
                id
            });

        let kd = self.get_diffuse_color(tree).unwrap_or([1.0, 1.0, 1.0, 1.0]);
        let ka = self.extract_color(tree, "KaColor").unwrap_or([0.0, 0.0, 0.0, 1.0]);
        let ks = self.extract_color(tree, "KsColor").unwrap_or([0.0, 0.0, 0.0, 1.0]);
        let t_min = self.extract_scalar(tree, "tMin").unwrap_or(0.0);
        let t_max = self.extract_scalar(tree, "tMax").unwrap_or(0.0);
        let t_expo = self.extract_scalar(tree, "tExpo").unwrap_or(0.6);
        let bump_strength = self.extract_scalar(tree, "bumpStrength").unwrap_or(1.0);

        let diffuse_map = self.get_texture_map(tree);
        let spec_map = self.specular_map_path.clone();
        let trans_map = self.get_transparency_map(tree);
        let bump_map = self.get_bump_map(tree);

        let has_spec = spec_map.is_some() || ks[0] > 0.0 || ks[1] > 0.0 || ks[2] > 0.0;

        tree.clear_children(shader_tree_id);
        tree.set_has_children_block(shader_tree_id, true);

        let surface_id = tree.add_child(shader_tree_id, r#"node "poser" "PoserSurface""#);
        tree.set_has_children_block(surface_id, true);
        tree.add_property(surface_id, r#"name "PoserSurface""#);
        tree.add_property(surface_id, "pos 10 10");
        tree.add_property(surface_id, "showPreview 1");

        let add_node_input = |tree: &mut PoserTree,
                              parent: NodeId,
                              input_id: &str,
                              display_name: &str,
                              value_str: &str,
                              node_ref: &str,
                              file_str: &str| {
            let inp = tree.add_child(parent, &format!(r#"nodeInput "{input_id}""#));
            tree.set_has_children_block(inp, true);
            tree.add_property(inp, &format!(r#"name "{display_name}""#));
            tree.add_property(inp, &format!("value {value_str}"));
            tree.add_property(inp, "parmR NO_PARM");
            tree.add_property(inp, "parmG NO_PARM");
            tree.add_property(inp, "parmB NO_PARM");
            tree.add_property(inp, &format!("node {node_ref}"));
            tree.add_property(inp, &format!("file {file_str}"));
        };

        add_node_input(
            tree,
            surface_id,
            "Diffuse_Color",
            "Diffuse_Color",
            &format!("{} {} {}", kd[0], kd[1], kd[2]),
            if diffuse_map.is_some() { r#""Diffuse_Map""# } else { "NO_NODE" },
            r#""NO_MAP""#,
        );
        add_node_input(tree, surface_id, "Diffuse_Value", "Diffuse_Value", "1 0 10", "NO_NODE", r#""NO_MAP""#);
        add_node_input(
            tree,
            surface_id,
            "Highlight_Color",
            "Specular_Color",
            &format!("{} {} {}", ks[0], ks[1], ks[2]),
            if spec_map.is_some() { r#""Specular_Map""# } else { "NO_NODE" },
            r#""NO_MAP""#,
        );
        add_node_input(
            tree,
            surface_id,
            "Highlight_Value",
            "Specular_Value",
            if has_spec { "1 0 10" } else { "0 0 10" },
            "NO_NODE",
            r#""NO_MAP""#,
        );
        add_node_input(
            tree,
            surface_id,
            "Roughness",
            "Highlight_Size",
            if has_spec { "0.1 0 10" } else { "0 0 10" },
            "NO_NODE",
            r#""NO_MAP""#,
        );
        add_node_input(
            tree,
            surface_id,
            "Ambient_Color",
            "Ambient_Color",
            &format!("{} {} {}", ka[0], ka[1], ka[2]),
            "NO_NODE",
            r#""NO_MAP""#,
        );
        add_node_input(tree, surface_id, "Ambient_Value", "Ambient_Value", "0 0 10", "NO_NODE", r#""NO_MAP""#);
        add_node_input(
            tree,
            surface_id,
            "Transparency_Max",
            "Transparency",
            &format!("{t_max} 0 1"),
            if trans_map.is_some() { r#""Transparency_Map""# } else { "NO_NODE" },
            r#""NO_MAP""#,
        );
        add_node_input(
            tree,
            surface_id,
            "Transparency_Min",
            "Transparency_Edge",
            &format!("{t_min} 0 1"),
            if trans_map.is_some() { r#""Transparency_Map""# } else { "NO_NODE" },
            r#""NO_MAP""#,
        );
        add_node_input(
            tree,
            surface_id,
            "Transparency_Falloff",
            "Transparency_Falloff",
            &format!("{t_expo} 0 100"),
            "NO_NODE",
            r#""NO_MAP""#,
        );
        add_node_input(tree, surface_id, "Translucence_Color", "Translucence_Color", "0 0 0", "NO_NODE", r#""NO_MAP""#);
        add_node_input(tree, surface_id, "Translucence_Value", "Translucence_Value", "0 0 10", "NO_NODE", r#""NO_MAP""#);
        add_node_input(tree, surface_id, "Reflection_Color", "Reflection_Color", "1 1 1", "NO_NODE", r#""NO_MAP""#);
        add_node_input(tree, surface_id, "Reflection_Value", "Reflection_Value", "1 0 10", "NO_NODE", r#""NO_MAP""#);
        add_node_input(tree, surface_id, "Refraction_Color", "Refraction_Color", "1 1 1", "NO_NODE", r#""NO_MAP""#);
        add_node_input(tree, surface_id, "Refraction_Value", "Refraction_Value", "1 0 10", "NO_NODE", r#""NO_MAP""#);
        add_node_input(
            tree,
            surface_id,
            "Bump",
            "Bump",
            &format!("{bump_strength} -10 10"),
            if bump_map.is_some() { r#""Bump_Map""# } else { "NO_NODE" },
            r#""NO_MAP""#,
        );
        add_node_input(tree, surface_id, "Displacement", "Displacement", "1 -10 10", "NO_NODE", r#""NO_MAP""#);
        add_node_input(tree, surface_id, "AlternateDiffuse", "Alternate_Diffuse", "1 1 1", "NO_NODE", r#""NO_MAP""#);
        add_node_input(tree, surface_id, "AlternateSpecular", "Alternate_Specular", "1 1 1", "NO_NODE", r#""NO_MAP""#);
        add_node_input(tree, surface_id, "ReflectionLiteMult", "Reflection_Lite_Mult", "1 0 1", "NO_NODE", r#""NO_MAP""#);
        add_node_input(tree, surface_id, "ReflectionKdMult", "Reflection_Kd_Mult", "0 0 1", "NO_NODE", r#""NO_MAP""#);
        add_node_input(tree, surface_id, "Gradient_Bump", "Gradient_Bump", "1 -1 1", "NO_NODE", r#""NO_MAP""#);
        add_node_input(tree, surface_id, "ShadowCatchOnly", "Shadow_Catch_Only", "0 0 1", "NO_NODE", r#""""#);
        add_node_input(tree, surface_id, "ToonID", "ToonID", "38 0 32768", "NO_NODE", r#""""#);
        add_node_input(tree, surface_id, "Normals_Forward", "Normals_Forward", "0 0 1", "NO_NODE", r#""""#);

        let build_image_map = |tree: &mut PoserTree, node_id: &str, file_path: &str, pos_x: i32, pos_y: i32| {
            let img_id = tree.add_child(shader_tree_id, &format!(r#"node "image_map" "{node_id}""#));
            tree.set_has_children_block(img_id, true);
            tree.add_property(img_id, &format!(r#"name "{node_id}""#));
            tree.add_property(img_id, &format!("pos {pos_x} {pos_y}"));

            add_node_input(tree, img_id, "Image_Source", "Image_Source", "0 0 0", "NO_NODE", &format!(r#""{file_path}""#));
            add_node_input(tree, img_id, "Auto_Fit", "Auto_Fit", "0 0 0", "NO_NODE", r#""""#);
            add_node_input(tree, img_id, "U_Scale", "U_Scale", "1 -1 1", "NO_NODE", r#""NO_MAP""#);
            add_node_input(tree, img_id, "V_Scale", "V_Scale", "1 -1 1", "NO_NODE", r#""NO_MAP""#);
            add_node_input(tree, img_id, "U_Offset", "U_Offset", "0 0 1", "NO_NODE", r#""NO_MAP""#);
            add_node_input(tree, img_id, "V_Offset", "V_Offset", "0 0 1", "NO_NODE", r#""NO_MAP""#);
            add_node_input(tree, img_id, "Texture_Coords", "Texture_Coords", "1 0 0", "NO_NODE", r#""NO_MAP""#);
            add_node_input(tree, img_id, "Image_Mapped", "Image_Mapped", "4 0 0", "NO_NODE", r#""NO_MAP""#);
            add_node_input(tree, img_id, "Background", "Background", "1 1 1", "NO_NODE", r#""NO_MAP""#);
            add_node_input(tree, img_id, "Global_Coordinates", "Global_Coordinates", "0 0 1", "NO_NODE", r#""NO_MAP""#);
            add_node_input(tree, img_id, "Mirror_U", "Mirror_U", "0 0 0", "NO_NODE", r#""NO_MAP""#);
            add_node_input(tree, img_id, "Mirror_V", "Mirror_V", "0 0 0", "NO_NODE", r#""NO_MAP""#);
            add_node_input(tree, img_id, "Texture_Strength", "Texture_Strength", "1 0 1", "NO_NODE", r#""NO_MAP""#);
            add_node_input(tree, img_id, "Filtering", "Filtering", "3 0 0", "NO_NODE", r#""""#);
        };

        if let Some(p) = &diffuse_map {
            build_image_map(tree, "Diffuse_Map", p, 200, 10);
        }
        if let Some(p) = &spec_map {
            build_image_map(tree, "Specular_Map", p, 200, 120);
        }
        if let Some(p) = &trans_map {
            build_image_map(tree, "Transparency_Map", p, 200, 230);
        }
        if let Some(p) = &bump_map {
            build_image_map(tree, "Bump_Map", p, 200, 340);
        }
    }

    fn extract_color(&self, tree: &PoserTree, prefix: &str) -> Option<[f64; 4]> {
        let lower = format!("{} ", prefix.to_ascii_lowercase());
        let cid = tree
            .sub_nodes(self.id)
            .iter()
            .copied()
            .find(|&id| tree.get(id).is_some_and(|n| n.name.to_ascii_lowercase().starts_with(&lower)))?;
        let parts: Vec<&str> = tree.get(cid)?.name.split_whitespace().collect();
        if parts.len() >= 5 {
            Some([
                parts[1].parse().ok()?,
                parts[2].parse().ok()?,
                parts[3].parse().ok()?,
                parts[4].parse().ok()?,
            ])
        } else {
            None
        }
    }

    fn extract_scalar(&self, tree: &PoserTree, prefix: &str) -> Option<f64> {
        let lower = format!("{} ", prefix.to_ascii_lowercase());
        let cid = tree
            .sub_nodes(self.id)
            .iter()
            .copied()
            .find(|&id| tree.get(id).is_some_and(|n| n.name.to_ascii_lowercase().starts_with(&lower)))?;
        let parts: Vec<&str> = tree.get(cid)?.name.split_whitespace().collect();
        parts.get(1)?.parse().ok()
    }

    fn set_map_property(&self, tree: &mut PoserTree, prefix: &str, texture_path: &str) {
        if texture_path.is_empty() || texture_path == "NO_MAP" {
            let prop_id = self.set_or_add_property(tree, prefix, &format!("{prefix} NO_MAP"));
            tree.clear_children(prop_id);
            return;
        }
        let formatted = if texture_path.starts_with('"') {
            texture_path.to_string()
        } else {
            format!(r#""{texture_path}""#)
        };
        let prop_id = self.set_or_add_property(tree, prefix, &format!("{prefix} {formatted}"));
        tree.clear_children(prop_id);
        tree.add_property(prop_id, "0 0");
        tree.set_has_children_block(prop_id, false);
    }

    fn extract_map_path(&self, tree: &PoserTree, prefix: &str) -> Option<String> {
        let cid = tree
            .sub_nodes(self.id)
            .iter()
            .copied()
            .find(|&id| tree.get(id).is_some_and(|n| n.name.starts_with(prefix)))?;
        let rest = tree.get(cid)?.name[prefix.len()..].trim();
        if rest.is_empty() || rest == "NO_MAP" {
            return None;
        }
        if let Some(after_open) = rest.strip_prefix('"') {
            return after_open.find('"').map(|end| after_open[..end].to_string());
        }
        rest.split_whitespace().next().map(str::to_string)
    }

    fn set_or_add_property(&self, tree: &mut PoserTree, prefix: &str, line: &str) -> NodeId {
        let lower = prefix.to_ascii_lowercase();
        let existing = tree.sub_nodes(self.id).iter().copied().find(|&id| {
            tree.get(id).is_some_and(|n| {
                let c_lower = n.name.to_ascii_lowercase();
                c_lower == lower || c_lower.starts_with(&format!("{lower} "))
            })
        });
        if let Some(id) = existing {
            tree.set_name(id, line);
            id
        } else {
            tree.add_property(self.id, line)
        }
    }
}
