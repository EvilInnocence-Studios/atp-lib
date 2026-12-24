use std::collections::HashMap;

use atp_geometry::Vector3;

use crate::core::{NodeId, PoserTree};
use crate::model::format_f64;
use crate::model::prop_node::PropNode;

const DEFAULT_PROP_GEOMETRY_PATH: &str = ":Runtime:Geometries:default.obj";

/// Root PP2 prop document owning the `PoserTree` arena and two-pass prop layout:
/// `version` -> Pass 1 `prop` stubs (`storageOffset` + `objFileGeom`) -> Pass 2 full `prop` blocks -> `doc { addActor ... }`.
#[derive(Debug, Clone)]
pub struct Pp2RootNode {
    pub tree: PoserTree,
    pub version_id: NodeId,
    pub doc_id: NodeId,
    geometry_path: String,
    storage_offsets: HashMap<String, Vector3>,
    pass1_stubs: HashMap<String, NodeId>,
    pass2_props: Vec<PropNode>,
}

impl Default for Pp2RootNode {
    fn default() -> Self {
        Self::new()
    }
}

impl Pp2RootNode {
    pub fn new() -> Self {
        let mut tree = PoserTree::new();
        let root_id = tree.root();

        let version_id = tree.add_child(root_id, "version");
        tree.set_has_children_block(version_id, true);
        tree.add_property(version_id, "number 9");

        let doc_id = tree.add_child(root_id, "doc");
        tree.set_has_children_block(doc_id, true);

        let mut root = Self {
            tree,
            version_id,
            doc_id,
            geometry_path: DEFAULT_PROP_GEOMETRY_PATH.to_string(),
            storage_offsets: HashMap::new(),
            pass1_stubs: HashMap::new(),
            pass2_props: Vec::new(),
        };
        root.rebuild_children_order();
        root
    }

    pub fn set_version(&mut self, version_string: &str) -> &mut Self {
        if let Some(num_id) = self.tree.find_child(self.version_id, "number", false) {
            self.tree
                .set_name(num_id, format!("number {version_string}"));
        }
        self
    }

    pub fn set_geometry_path(&mut self, relative_runtime_path: &str) -> &mut Self {
        let clean = relative_runtime_path
            .strip_prefix('"')
            .and_then(|s| s.strip_suffix('"'))
            .unwrap_or(relative_runtime_path);
        self.geometry_path = if clean.is_empty() {
            DEFAULT_PROP_GEOMETRY_PATH.to_string()
        } else {
            clean.to_string()
        };

        let prop_ids: Vec<String> = self
            .pass2_props
            .iter()
            .map(|p| p.prop_id.clone())
            .collect();
        for prop_id in prop_ids {
            self.sync_prop_stub(&prop_id);
        }
        self
    }

    pub fn get_geometry_path(&self) -> &str {
        &self.geometry_path
    }

    pub fn set_storage_offset(&mut self, prop_name: &str, offset: Vector3) {
        let clean_id = PropNode::sanitize_prop_id(prop_name);
        self.storage_offsets.insert(clean_id.clone(), offset);
        self.sync_prop_stub(&clean_id);
    }

    pub fn add_prop(&mut self, prop_name: &str) -> usize {
        let clean_id = PropNode::sanitize_prop_id(prop_name);
        if let Some(idx) = self.prop_index(&clean_id) {
            return idx;
        }

        let root_id = self.tree.root();
        let stub_id = self.tree.add_child(root_id, &format!("prop {clean_id}"));
        self.tree.set_has_children_block(stub_id, true);
        self.pass1_stubs.insert(clean_id.clone(), stub_id);

        let prop = PropNode::create_full_pp2(&mut self.tree, root_id, prop_name);
        self.pass2_props.push(prop);
        let idx = self.pass2_props.len() - 1;

        self.sync_prop_stub(&clean_id);
        self.sync_doc_block();
        self.rebuild_children_order();
        idx
    }

    pub fn prop_index(&self, prop_name: &str) -> Option<usize> {
        let clean_id = PropNode::sanitize_prop_id(prop_name);
        self.pass2_props
            .iter()
            .position(|p| p.prop_id == prop_name || p.prop_id == clean_id)
    }

    pub fn get_prop(&self, prop_name: &str) -> Option<&PropNode> {
        self.prop_index(prop_name).map(|i| &self.pass2_props[i])
    }

    pub fn get_prop_mut(&mut self, prop_name: &str) -> Option<&mut PropNode> {
        self.prop_index(prop_name)
            .map(|i| &mut self.pass2_props[i])
    }

    pub fn get_props(&self) -> &[PropNode] {
        &self.pass2_props
    }

    fn sync_prop_stub(&mut self, prop_id: &str) {
        let Some(&stub_id) = self.pass1_stubs.get(prop_id) else {
            return;
        };
        let offset = self
            .storage_offsets
            .get(prop_id)
            .copied()
            .unwrap_or_default();

        self.tree.clear_children(stub_id);
        self.tree.set_has_children_block(stub_id, true);
        self.tree.add_property(
            stub_id,
            &format!(
                "storageOffset {} {} {}",
                format_f64(offset.x, 6),
                format_f64(offset.y, 6),
                format_f64(offset.z, 6)
            ),
        );
        self.tree
            .add_property(stub_id, &format!("objFileGeom 0 0 {}", self.geometry_path));
    }

    fn sync_doc_block(&mut self) {
        self.tree.clear_children(self.doc_id);
        self.tree.set_has_children_block(self.doc_id, true);
        for prop in &self.pass2_props {
            self.tree
                .add_property(self.doc_id, &format!("addActor {}", prop.prop_id));
        }
    }

    fn rebuild_children_order(&mut self) {
        let mut ordered = vec![self.version_id];
        for prop in &self.pass2_props {
            if let Some(&stub_id) = self.pass1_stubs.get(&prop.prop_id) {
                ordered.push(stub_id);
            }
        }
        for prop in &self.pass2_props {
            ordered.push(prop.id);
        }
        ordered.push(self.doc_id);

        let root_id = self.tree.root();
        if let Some(root_node) = self.tree.get_mut(root_id) {
            root_node.children = ordered;
        }
    }
}
