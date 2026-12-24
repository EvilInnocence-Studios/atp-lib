use std::collections::BTreeMap;

use atp_geometry::Vector3;

use crate::core::{NodeId, PoserTree};
use crate::model::format_f64;

/// Models a Poser `targetGeom <morphName>` morph target dial node.
#[derive(Debug, Clone)]
pub struct TargetGeomNode {
    pub id: NodeId,
    pub morph_name: String,
    pub keys_id: NodeId,
    deltas_id: NodeId,
    indexes_id: NodeId,
    numb_deltas_id: NodeId,
    pub deltas: BTreeMap<usize, Vector3>,
}

impl TargetGeomNode {
    pub fn create(tree: &mut PoserTree, parent: NodeId, morph_name: &str) -> Self {
        let id = tree.add_child(parent, &format!("targetGeom {morph_name}"));
        tree.set_has_children_block(id, true);

        tree.add_property(id, &format!("name {morph_name}"));
        tree.add_property(id, "initValue 0");
        tree.add_property(id, "hidden 0");
        tree.add_property(id, "forceLimits 1");
        tree.add_property(id, "min -10000");
        tree.add_property(id, "max 10000");
        tree.add_property(id, "trackingScale 0.01");

        let keys_id = tree.add_child(id, "keys");
        tree.set_has_children_block(keys_id, true);
        tree.add_property(keys_id, "static  0");
        tree.add_property(keys_id, "k  0  0");

        tree.add_property(id, "interpStyleLocked 0");
        let indexes_id = tree.add_property(id, "indexes 0");
        let numb_deltas_id = tree.add_property(id, "numbDeltas 0");

        let deltas_id = tree.add_child(id, "deltas");
        tree.set_has_children_block(deltas_id, true);

        tree.add_property(id, "blendType 0");

        Self {
            id,
            morph_name: morph_name.to_string(),
            keys_id,
            deltas_id,
            indexes_id,
            numb_deltas_id,
            deltas: BTreeMap::new(),
        }
    }

    pub fn add_delta(
        &mut self,
        tree: &mut PoserTree,
        vertex_index: usize,
        dx: f64,
        dy: f64,
        dz: f64,
    ) -> &mut Self {
        self.deltas.insert(vertex_index, Vector3::new(dx, dy, dz));

        let delta_line = format!(
            "d {vertex_index} {} {} {}",
            format_f64(dx, 6),
            format_f64(dy, 6),
            format_f64(dz, 6)
        );
        tree.add_property(self.deltas_id, &delta_line);

        let count = self.deltas.len();
        tree.set_name(self.indexes_id, format!("indexes {count}"));
        let current_numb = self.get_numb_deltas(tree);
        if current_numb == 0 || count > current_numb {
            tree.set_name(self.numb_deltas_id, format!("numbDeltas {count}"));
        }

        self
    }

    pub fn set_numb_deltas(&mut self, tree: &mut PoserTree, total_vertices: usize) -> &mut Self {
        tree.set_name(self.numb_deltas_id, format!("numbDeltas {total_vertices}"));
        self
    }

    pub fn get_numb_deltas(&self, tree: &PoserTree) -> usize {
        tree.get(self.numb_deltas_id)
            .and_then(|n| n.name.split_whitespace().nth(1))
            .and_then(|s| s.parse::<usize>().ok())
            .unwrap_or(0)
    }

    pub fn set_deltas(
        &mut self,
        tree: &mut PoserTree,
        deltas: &BTreeMap<usize, Vector3>,
        total_vertices: Option<usize>,
    ) -> &mut Self {
        tree.clear_children(self.deltas_id);
        tree.set_has_children_block(self.deltas_id, true);
        self.deltas.clear();

        for (&idx, &v) in deltas {
            self.add_delta(tree, idx, v.x, v.y, v.z);
        }
        if let Some(total) = total_vertices {
            self.set_numb_deltas(tree, total);
        }
        self
    }
}
