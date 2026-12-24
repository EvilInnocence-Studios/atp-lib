use crate::core::{NodeId, PoserTree};

/// Typed handle to a `geomCustom` block node.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub struct GeomCustomNode {
    pub id: NodeId,
}

impl GeomCustomNode {
    pub fn create(tree: &mut PoserTree, parent: NodeId, obj_relative_path: &str) -> Self {
        let id = tree.add_child(parent, "geomCustom");
        tree.set_has_children_block(id, true);
        let node = Self { id };
        if !obj_relative_path.is_empty() {
            node.set_obj_path(tree, obj_relative_path);
        }
        node
    }

    pub fn set_obj_path(&self, tree: &mut PoserTree, obj_relative_path: &str) {
        let line = format!("objFileGeom 0 0 {obj_relative_path}");
        if let Some(existing) = tree.find_child(self.id, "objFileGeom", false) {
            tree.set_name(existing, line);
        } else {
            tree.add_property(self.id, &line);
        }
    }

    pub fn get_obj_path(&self, tree: &PoserTree) -> String {
        if let Some(existing) = tree.find_child(self.id, "objFileGeom", false)
            && let Some(node) = tree.get(existing) {
                let parts: Vec<&str> = node.name.split_whitespace().collect();
                if parts.len() > 3 {
                    return parts[3..].join(" ");
                }
            }
        String::new()
    }
}
