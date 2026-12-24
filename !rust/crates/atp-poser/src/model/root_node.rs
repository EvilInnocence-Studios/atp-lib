use std::collections::HashMap;

use crate::core::{NodeId, PoserTree};
use crate::model::actor_node::ActorNode;
use crate::model::figure_node::FigureNode;
use crate::model::prop_node::PropNode;

const DEFAULT_GEOMETRY_PATH: &str = ":Runtime:Geometries:default.obj";

/// Root CR2/PP2 document owning the `PoserTree` arena and two-pass actor/figure layout.
#[derive(Debug, Clone)]
pub struct RootNode {
    pub tree: PoserTree,
    pub version_id: NodeId,
    pub pass1_res_id: NodeId,
    pub pass2_res_id: NodeId,
    pub figure: Option<FigureNode>,
    pub footer_id: NodeId,
    pub file_number: usize,
    geometry_path: String,
    pass1_stubs: HashMap<String, NodeId>,
    pass2_actors: Vec<ActorNode>,
    props: Vec<PropNode>,
}

impl Default for RootNode {
    fn default() -> Self {
        Self::new()
    }
}

impl RootNode {
    pub fn new() -> Self {
        let mut tree = PoserTree::new();
        let root_id = tree.root();

        let version_id = tree.add_child(root_id, "version");
        tree.set_has_children_block(version_id, true);
        tree.add_property(version_id, "number 4.01");

        let pass1_res_id = tree.add_property(
            root_id,
            &format!(r#"figureResFile "{DEFAULT_GEOMETRY_PATH}""#),
        );
        let pass2_res_id = tree.add_property(
            root_id,
            &format!(r#"figureResFile "{DEFAULT_GEOMETRY_PATH}""#),
        );
        let footer_id = tree.add_property(root_id, "setGeomHandlerOffset 0 0 0");

        let mut root = Self {
            tree,
            version_id,
            pass1_res_id,
            pass2_res_id,
            figure: None,
            footer_id,
            file_number: 1,
            geometry_path: String::new(),
            pass1_stubs: HashMap::new(),
            pass2_actors: Vec::new(),
            props: Vec::new(),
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
        self.geometry_path = clean.to_string();

        let path_for_res = if clean.is_empty() {
            DEFAULT_GEOMETRY_PATH
        } else {
            clean
        };
        let quoted = format!(r#"figureResFile "{path_for_res}""#);
        self.tree.set_name(self.pass1_res_id, quoted.clone());
        self.tree.set_name(self.pass2_res_id, quoted);

        for actor in &mut self.pass2_actors {
            actor.set_obj_path(clean);
        }
        for prop in &self.props {
            prop.set_obj_path(&mut self.tree, clean);
        }
        self
    }

    pub fn get_geometry_path(&self) -> &str {
        &self.geometry_path
    }

    fn ensure_body_actor(&mut self) -> usize {
        if let Some(idx) = self.actor_index("BODY") {
            return idx;
        }
        self.internal_create_actor("BODY")
    }

    fn internal_create_actor(&mut self, actor_name: &str) -> usize {
        let base = actor_name.split(':').next().unwrap_or(actor_name);
        let clean_actor_name = ActorNode::sanitize_actor_name(base);
        if let Some(idx) = self.actor_index(&clean_actor_name) {
            return idx;
        }

        let root_id = self.tree.root();
        let stub_id = self.tree.add_child(
            root_id,
            &format!("actor {clean_actor_name}:{}", self.file_number),
        );
        self.tree.set_has_children_block(stub_id, true);
        self.pass1_stubs.insert(clean_actor_name, stub_id);

        let mut actor = ActorNode::create(&mut self.tree, root_id, actor_name, self.file_number);
        if !self.geometry_path.is_empty() {
            actor.set_obj_path(&self.geometry_path);
        }
        self.pass2_actors.push(actor);
        let idx = self.pass2_actors.len() - 1;

        self.sync_actor_stub_by_idx(idx);
        self.rebuild_children_order();
        idx
    }

    pub fn sync_actor_stub(&mut self, actor_name: &str) {
        if let Some(idx) = self.actor_index(actor_name) {
            self.sync_actor_stub_by_idx(idx);
        }
    }

    fn sync_actor_stub_by_idx(&mut self, idx: usize) {
        let actor = &self.pass2_actors[idx];
        let Some(&stub_id) = self.pass1_stubs.get(&actor.actor_name) else {
            return;
        };

        let is_body = actor.actor_name == "BODY";
        let has_geom = actor.get_has_geom();
        if is_body || has_geom == Some(0) {
            self.tree.clear_children(stub_id);
            self.tree.set_has_children_block(stub_id, true);
            return;
        }

        let (handler_type, handler_actor) = match actor.get_geom_handler() {
            Some(h) => (h.handler_type, h.actor_name.clone()),
            None => (13, actor.actor_name.clone()),
        };

        self.tree.clear_children(stub_id);
        self.tree.set_has_children_block(stub_id, true);
        self.tree.add_property(stub_id, "storageOffset 0 0 0");
        self.tree.add_property(
            stub_id,
            &format!("geomHandlerGeom {handler_type} {handler_actor}"),
        );
    }

    pub fn add_actor(&mut self, actor_name: &str) -> usize {
        let base = actor_name.split(':').next().unwrap_or(actor_name);
        let clean_actor_name = ActorNode::sanitize_actor_name(base);
        if clean_actor_name != "BODY" {
            self.ensure_body_actor();
        }
        let idx = self.internal_create_actor(actor_name);

        let fig_name = self
            .figure
            .as_ref()
            .map(|f| f.figure_name.clone())
            .unwrap_or_else(|| "Figure".to_string());
        self.create_figure(&fig_name);

        if clean_actor_name != "BODY"
            && let Some(fig) = &self.figure {
                let target_ref = format!("{clean_actor_name}:{}", self.file_number);
                let has_link = fig
                    .get_children_links(&self.tree)
                    .iter()
                    .any(|l| l.child == target_ref);
                if !has_link {
                    fig.add_child_node(&mut self.tree, &clean_actor_name, "BODY");
                }
            }

        idx
    }

    pub fn link_bone_hierarchy(&mut self, child_name: &str, parent_name: &str) {
        let clean_child_base =
            ActorNode::sanitize_actor_name(child_name.split(':').next().unwrap_or(child_name));
        let Some(child_idx) = self.actor_index(&clean_child_base) else {
            return;
        };
        if clean_child_base == "BODY" {
            return;
        }

        let clean_parent_base =
            ActorNode::sanitize_actor_name(parent_name.split(':').next().unwrap_or(parent_name));
        let parent_full = if clean_parent_base == "UNIVERSE" {
            "UNIVERSE".to_string()
        } else {
            format!("{clean_parent_base}:{}", self.file_number)
        };

        self.pass2_actors[child_idx].set_parent_actor(&mut self.tree, &parent_full);
        self.pass2_actors[child_idx].create_default_channels(&mut self.tree);

        let fig_name = self
            .figure
            .as_ref()
            .map(|f| f.figure_name.clone())
            .unwrap_or_else(|| "Figure".to_string());
        self.create_figure(&fig_name);

        let child_full = format!("{clean_child_base}:{}", self.file_number);
        if let Some(fig) = &self.figure {
            let add_child_prefix = format!("addChild {child_full}");
            if let Some(fig_node) = self.tree.get_mut(fig.id)
                && let Some(pos) = fig_node.children.iter().position(|&cid| {
                    // checked in second pass below
                    let _ = cid;
                    false
                }) {
                    let _ = pos;
                }
            let pos = self.tree.sub_nodes(fig.id).iter().position(|&cid| {
                self.tree
                    .get(cid)
                    .is_some_and(|n| n.name.trim() == add_child_prefix)
            });
            if let Some(i) = pos
                && let Some(fig_node) = self.tree.get_mut(fig.id) {
                    let end = (i + 2).min(fig_node.children.len());
                    fig_node.children.drain(i..end);
                }
            fig.add_child_node(&mut self.tree, &child_full, &parent_full);

            if clean_parent_base != "BODY" && clean_parent_base != "UNIVERSE" {
                fig.add_weld_node(&mut self.tree, &child_full, &parent_full);
            }
        }

        if clean_parent_base != "BODY" && clean_parent_base != "UNIVERSE" {
            let child_origin = self.pass2_actors[child_idx].get_origin(&self.tree);
            let child_end = self.pass2_actors[child_idx].get_end_point(&self.tree);
            let child_rot = self.pass2_actors[child_idx].get_rotate_order(&self.tree);
            let file_number = self.file_number;
            if let Some(parent_idx) = self.actor_index(&clean_parent_base) {
                let parent_actor_name = self.pass2_actors[parent_idx].actor_name.clone();
                self.pass2_actors[parent_idx]
                    .channels
                    .create_channels_for_child(
                        &mut self.tree,
                        &parent_actor_name,
                        &clean_child_base,
                        child_origin,
                        child_end,
                        file_number,
                        child_rot.as_deref(),
                    );
            }
        }
    }

    pub fn actor_index(&self, actor_name: &str) -> Option<usize> {
        let clean =
            ActorNode::sanitize_actor_name(actor_name.split(':').next().unwrap_or(actor_name));
        self.pass2_actors
            .iter()
            .position(|a| a.actor_name == actor_name || a.actor_name == clean)
    }

    pub fn get_actor(&self, actor_name: &str) -> Option<&ActorNode> {
        self.actor_index(actor_name).map(|i| &self.pass2_actors[i])
    }

    pub fn get_actor_mut(&mut self, actor_name: &str) -> Option<&mut ActorNode> {
        self.actor_index(actor_name)
            .map(|i| &mut self.pass2_actors[i])
    }

    pub fn get_actors(&self) -> &[ActorNode] {
        &self.pass2_actors
    }

    pub fn create_figure(&mut self, figure_name: &str) -> &mut FigureNode {
        if self.figure.is_none() {
            self.ensure_body_actor();
            let root_id = self.tree.root();
            let fig = FigureNode::create(&mut self.tree, root_id, figure_name, self.file_number);
            self.figure = Some(fig);
            self.rebuild_children_order();
        }
        self.figure.as_mut().expect("figure initialized")
    }

    pub fn add_prop(&mut self, prop_name: &str) -> usize {
        let root_id = self.tree.root();
        let prop = PropNode::create(&mut self.tree, root_id, prop_name);
        if !self.geometry_path.is_empty() {
            prop.set_obj_path(&mut self.tree, &self.geometry_path);
        }
        self.props.push(prop);
        self.rebuild_children_order();
        self.props.len() - 1
    }

    pub fn get_props(&self) -> &[PropNode] {
        &self.props
    }

    pub fn add_material(&mut self, material_name: &str) -> usize {
        let fig_name = self
            .figure
            .as_ref()
            .map(|f| f.figure_name.clone())
            .unwrap_or_else(|| "Figure".to_string());
        self.create_figure(&fig_name);
        let fig = self.figure.as_mut().expect("figure initialized");
        fig.add_material(&mut self.tree, material_name)
    }

    fn rebuild_children_order(&mut self) {
        let mut ordered = vec![self.version_id];

        if !self.pass2_actors.is_empty() || self.figure.is_some() {
            ordered.push(self.pass1_res_id);
            for actor in &self.pass2_actors {
                if let Some(&stub_id) = self.pass1_stubs.get(&actor.actor_name) {
                    ordered.push(stub_id);
                }
            }
            ordered.push(self.pass2_res_id);
            for actor in &self.pass2_actors {
                ordered.push(actor.id);
            }
        }

        for prop in &self.props {
            ordered.push(prop.id);
        }

        if let Some(fig) = &self.figure {
            ordered.push(fig.id);
        }

        ordered.push(self.footer_id);

        let root_id = self.tree.root();
        if let Some(root_node) = self.tree.get_mut(root_id) {
            root_node.children = ordered;
        }
    }
}
