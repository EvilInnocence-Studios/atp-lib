use atp_geometry::Vector3;

use crate::core::{NodeId, PoserTree};
use crate::model::format_f64;

/// Typed handle to a Poser vector property node (`origin`, `endPoint`, `orientation`).
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub struct VectorNode {
    pub id: NodeId,
}

impl VectorNode {
    pub fn create(
        tree: &mut PoserTree,
        parent: NodeId,
        directive: &str,
        vector: Vector3,
    ) -> Self {
        let line = format!(
            "{directive} {} {} {}",
            format_f64(vector.x, 6),
            format_f64(vector.y, 6),
            format_f64(vector.z, 6)
        );
        let id = tree.add_property(parent, &line);
        Self { id }
    }

    pub fn set_vector(&self, tree: &mut PoserTree, directive: &str, vector: Vector3) {
        let line = format!(
            "{directive} {} {} {}",
            format_f64(vector.x, 6),
            format_f64(vector.y, 6),
            format_f64(vector.z, 6)
        );
        tree.set_name(self.id, line);
    }

    pub fn get_vector(&self, tree: &PoserTree) -> Vector3 {
        let Some(node) = tree.get(self.id) else {
            return Vector3::default();
        };
        let parts: Vec<&str> = node.name.split_whitespace().collect();
        if parts.len() >= 4 {
            Vector3::new(
                parts[1].parse::<f64>().unwrap_or(0.0),
                parts[2].parse::<f64>().unwrap_or(0.0),
                parts[3].parse::<f64>().unwrap_or(0.0),
            )
        } else {
            Vector3::default()
        }
    }
}
