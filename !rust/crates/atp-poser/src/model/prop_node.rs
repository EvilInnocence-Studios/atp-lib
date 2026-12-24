use atp_geometry::Vector3;

use crate::core::{NodeId, PoserTree};
use crate::model::channels_node::ChannelsNode;
use crate::model::geomcustom_node::GeomCustomNode;
use crate::model::material_node::MaterialNode;
use crate::model::vector_node::VectorNode;

/// Typed handle to a Poser `prop <propName>` block.
///
/// Supports both CR2-embedded props (`PropNode::create`) and standalone PP2 Pass 2
/// props (`PropNode::create_full_pp2`).
#[derive(Debug, Clone)]
pub struct PropNode {
    pub id: NodeId,
    pub prop_name: String,
    pub prop_id: String,
    pub geom_custom: Option<GeomCustomNode>,
    pub channels: ChannelsNode,
    pub origin_node: Option<VectorNode>,
    pub end_point_node: Option<VectorNode>,
    pub orientation_node: Option<VectorNode>,
    materials: Vec<MaterialNode>,
}

impl PropNode {
    pub fn sanitize_prop_id(name: &str) -> String {
        let trimmed = name.trim();
        if let Some((base, suffix)) = trimmed.rsplit_once(':') {
            let clean_base = base.split_whitespace().collect::<Vec<_>>().join("_");
            format!("{clean_base}:{}", suffix.trim())
        } else {
            let clean = trimmed.split_whitespace().collect::<Vec<_>>().join("_");
            if clean.is_empty() {
                "prop".to_string()
            } else {
                clean
            }
        }
    }

    /// Creates a CR2-embedded `prop <propName>` block with `geomCustom` and `channels`.
    pub fn create(tree: &mut PoserTree, parent: NodeId, prop_name: &str) -> Self {
        let id = tree.add_child(parent, &format!("prop {prop_name}"));
        tree.set_has_children_block(id, true);

        let geom_custom = GeomCustomNode::create(tree, id, "");
        let channels = ChannelsNode::create(tree, id);

        Self {
            id,
            prop_name: prop_name.to_string(),
            prop_id: Self::sanitize_prop_id(prop_name),
            geom_custom: Some(geom_custom),
            channels,
            origin_node: None,
            end_point_node: None,
            orientation_node: None,
            materials: Vec::new(),
        }
    }

    /// Creates a standalone Pass 2 PP2 `prop <prop_id>` block matching Poser `.pp2` conventions.
    pub fn create_full_pp2(tree: &mut PoserTree, parent: NodeId, prop_name: &str) -> Self {
        let display_name = prop_name.trim();
        let prop_id = Self::sanitize_prop_id(display_name);
        let id = tree.add_child(parent, &format!("prop {prop_id}"));
        tree.set_has_children_block(id, true);

        tree.add_property(id, &format!("name {display_name}"));
        tree.add_property(id, "on");
        tree.add_property(id, "bend 1");
        tree.add_property(id, "animatableOrigin 0");
        tree.add_property(id, "dynamicsLock 1");
        tree.add_property(id, "hidden 0");
        tree.add_property(id, "addToMenu 1");
        tree.add_property(id, "castsShadow 1");
        tree.add_property(id, "includeInDepthCue 1");
        tree.add_property(id, "useZBuffer 1");
        tree.add_property(id, "parent UNIVERSE");
        tree.add_property(id, "creaseAngle 80");

        let mut channels = ChannelsNode::create(tree, id);
        channels.create_prop_channels(tree, Vector3::new(0.0, 0.0, 0.0));

        let end_point_node = VectorNode::create(tree, id, "endPoint", Vector3::new(0.0, 1.0, 0.0));
        let origin_node = VectorNode::create(tree, id, "origin", Vector3::new(0.0, 0.0, 0.0));
        let orientation_node =
            VectorNode::create(tree, id, "orientation", Vector3::new(0.0, 0.0, 0.0));

        tree.add_property(id, "displayOrigin 0");
        tree.add_property(id, "displayMode USEPARENT");
        tree.add_property(id, "customMaterial 1");

        let preview_mat = MaterialNode::create(tree, id, "Preview");

        tree.add_property(id, "locked 0");
        tree.add_property(id, "backfaceCull 0");
        tree.add_property(id, "visibleInReflections 1");
        tree.add_property(id, "visibleInRender 1");
        tree.add_property(id, "visibleInCamera 1");
        tree.add_property(id, "visibleInIDL 1");
        tree.add_property(id, "displacementBounds 0");
        tree.add_property(id, "shadingRate 0.2");
        tree.add_property(id, "smoothPolys 0");

        Self {
            id,
            prop_name: display_name.to_string(),
            prop_id,
            geom_custom: None,
            channels,
            origin_node: Some(origin_node),
            end_point_node: Some(end_point_node),
            orientation_node: Some(orientation_node),
            materials: vec![preview_mat],
        }
    }

    pub fn set_obj_path(&self, tree: &mut PoserTree, obj_relative_path: &str) {
        if let Some(gc) = &self.geom_custom {
            gc.set_obj_path(tree, obj_relative_path);
        }
    }

    pub fn set_origin(&self, tree: &mut PoserTree, v: Vector3) {
        if let Some(node) = &self.origin_node {
            node.set_vector(tree, "origin", v);
            let end = self.get_end_point(tree);
            self.channels.sync_origin_and_end_point(tree, v, end);
        }
    }

    pub fn get_origin(&self, tree: &PoserTree) -> Vector3 {
        self.origin_node
            .map(|n| n.get_vector(tree))
            .unwrap_or_default()
    }

    pub fn set_end_point(&self, tree: &mut PoserTree, v: Vector3) {
        if let Some(node) = &self.end_point_node {
            node.set_vector(tree, "endPoint", v);
            let orig = self.get_origin(tree);
            self.channels.sync_origin_and_end_point(tree, orig, v);
        }
    }

    pub fn get_end_point(&self, tree: &PoserTree) -> Vector3 {
        self.end_point_node
            .map(|n| n.get_vector(tree))
            .unwrap_or_else(|| Vector3::new(0.0, 1.0, 0.0))
    }

    pub fn set_orientation(&self, tree: &mut PoserTree, v: Vector3) {
        if let Some(node) = &self.orientation_node {
            node.set_vector(tree, "orientation", v);
        }
    }

    pub fn get_orientation(&self, tree: &PoserTree) -> Vector3 {
        self.orientation_node
            .map(|n| n.get_vector(tree))
            .unwrap_or_default()
    }

    pub fn set_parent_prop(&self, tree: &mut PoserTree, parent_ref: &str) {
        self.set_parent_directive(tree, "parent", parent_ref);
    }

    pub fn set_smart_parent(&self, tree: &mut PoserTree, actor_ref: &str) {
        self.set_parent_directive(tree, "smartparent", actor_ref);
    }

    fn set_parent_directive(&self, tree: &mut PoserTree, keyword: &str, target: &str) {
        let line = format!("{keyword} {}", target.trim());
        let existing = tree.sub_nodes(self.id).iter().copied().find(|&cid| {
            tree.get(cid).is_some_and(|n| {
                n.name.starts_with("parent ") || n.name.starts_with("smartparent ")
            })
        });
        if let Some(cid) = existing {
            tree.set_name(cid, line);
        } else {
            tree.add_property(self.id, &line);
        }
    }

    pub fn add_material(&mut self, tree: &mut PoserTree, material_name: &str) -> usize {
        if let Some(idx) = self
            .materials
            .iter()
            .position(|m| m.material_name == material_name)
        {
            return idx;
        }
        let mat = MaterialNode::create(tree, self.id, material_name);
        let insert_pos = tree.sub_nodes(self.id).iter().position(|&cid| {
            tree.get(cid)
                .is_some_and(|n| n.name.starts_with("locked "))
        });
        if let Some(pos) = insert_pos
            && let Some(p_node) = tree.get_mut(self.id)
        {
            let last = p_node.children.pop().expect("material just added");
            p_node.children.insert(pos, last);
        }
        self.materials.push(mat);
        self.materials.len() - 1
    }

    pub fn get_material(&self, material_name: &str) -> Option<&MaterialNode> {
        self.materials
            .iter()
            .find(|m| m.material_name == material_name)
    }

    pub fn get_material_mut(&mut self, material_name: &str) -> Option<&mut MaterialNode> {
        self.materials
            .iter_mut()
            .find(|m| m.material_name == material_name)
    }

    pub fn get_materials(&self) -> &[MaterialNode] {
        &self.materials
    }
}
