use std::collections::BTreeMap;

use crate::core::{NodeId, PoserTree};
use crate::model::format_f64;

/// A sparse vertex weight entry.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct WeightEntry {
    pub vertex_index: usize,
    pub weight: f64,
}

/// Models a Poser vertex weight map node (`weightMap <mapId>`).
#[derive(Debug, Clone)]
pub struct WeightMapNode {
    pub id: NodeId,
    pub map_id: String,
    pub num_verts: usize,
    weight_map: BTreeMap<usize, f64>,
}

impl WeightMapNode {
    pub fn create(tree: &mut PoserTree, parent: NodeId, map_id: &str) -> Self {
        let clean_id = Self::normalize_map_id(map_id);
        let title = if clean_id.is_empty() {
            "weightMap".to_string()
        } else {
            format!("weightMap {clean_id}")
        };
        let id = tree.add_child(parent, &title);
        tree.set_has_children_block(id, true);
        Self {
            id,
            map_id: clean_id,
            num_verts: 0,
            weight_map: BTreeMap::new(),
        }
    }

    /// Normalizes bulge and joint weight map identifiers (e.g., `bulge_RightArm_zrot` -> `bulge_rArm_zrot`).
    pub fn normalize_map_id(id: &str) -> String {
        let trimmed = id.trim();
        let clean = if trimmed.len() >= 10 && trimmed[..10].eq_ignore_ascii_case("weightMap ") {
            trimmed[10..].trim()
        } else if trimmed.eq_ignore_ascii_case("weightMap") {
            ""
        } else {
            trimmed
        };

        let mut out = clean.to_string();
        if out.to_ascii_lowercase().starts_with("bulge") {
            out = replace_ci_with_trailing_ws(&out, "right", "r");
            out = replace_ci_with_trailing_ws(&out, "left", "l");
        }
        out
    }

    pub fn set_map_id(&mut self, tree: &mut PoserTree, id: &str) -> &mut Self {
        self.map_id = Self::normalize_map_id(id);
        tree.set_name(self.id, format!("weightMap {}", self.map_id));
        self
    }

    pub fn set_num_verts(&mut self, count: usize) -> &mut Self {
        self.num_verts = count;
        self
    }

    pub fn set_weight(&mut self, vertex_index: usize, weight: f64) -> &mut Self {
        if weight > 0.0 {
            self.weight_map.insert(vertex_index, weight);
        } else {
            self.weight_map.remove(&vertex_index);
        }
        self
    }

    pub fn get_weight(&self, vertex_index: usize) -> f64 {
        self.weight_map.get(&vertex_index).copied().unwrap_or(0.0)
    }

    pub fn get_weights(&self) -> &BTreeMap<usize, f64> {
        &self.weight_map
    }

    pub fn get_non_zero_weights(&self) -> Vec<WeightEntry> {
        self.weight_map
            .iter()
            .map(|(&vertex_index, &weight)| WeightEntry {
                vertex_index,
                weight,
            })
            .collect()
    }

    pub fn clear_weights(&mut self) -> &mut Self {
        self.weight_map.clear();
        self
    }

    pub fn sync_to_nodes(&self, tree: &mut PoserTree) {
        tree.clear_children(self.id);
        tree.set_has_children_block(self.id, true);
        tree.add_property(self.id, &format!("numbVerts {}", self.num_verts));

        for entry in self.get_non_zero_weights() {
            tree.add_property(
                self.id,
                &format!("v {} {}", entry.vertex_index, format_f64(entry.weight, 6)),
            );
        }
    }

    pub fn sync_from_nodes(&mut self, tree: &PoserTree) {
        self.weight_map.clear();
        for &child_id in tree.sub_nodes(self.id) {
            let Some(child) = tree.get(child_id) else {
                continue;
            };
            let parts: Vec<&str> = child.name.split_whitespace().collect();
            if parts.first() == Some(&"numbVerts") && parts.len() >= 2 {
                self.num_verts = parts[1].parse::<usize>().unwrap_or(0);
            } else if parts.first() == Some(&"v") && parts.len() >= 3
                && let (Ok(idx), Ok(w)) = (parts[1].parse::<usize>(), parts[2].parse::<f64>()) {
                    self.weight_map.insert(idx, w);
                }
        }
    }
}

fn replace_ci_with_trailing_ws(input: &str, needle: &str, replacement: &str) -> String {
    let lower = input.to_ascii_lowercase();
    if let Some(pos) = lower.find(needle) {
        let mut end = pos + needle.len();
        let bytes = input.as_bytes();
        while end < bytes.len() && bytes[end].is_ascii_whitespace() {
            end += 1;
        }
        format!("{}{replacement}{}", &input[..pos], &input[end..])
    } else {
        input.to_string()
    }
}
