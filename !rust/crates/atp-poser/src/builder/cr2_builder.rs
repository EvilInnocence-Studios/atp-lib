use std::collections::BTreeMap;
use std::path::Path;

use atp_geometry::Vector3;

use crate::builder::cr2_validator::{validate_cr2_tree, Cr2ValidationResult};
use crate::core::{NodeId, PoserWriter};
use crate::error::PoserError;
use crate::model::root_node::RootNode;
use crate::model::actor_node::SphereFalloff;

/// Options for adding a bone to `Cr2Builder`.
#[derive(Debug, Clone, Default)]
pub struct AddBoneOptions {
    pub name: String,
    pub parent_name: Option<String>,
    pub origin: Option<Vector3>,
    pub end_point: Option<Vector3>,
    pub orientation: Option<Vector3>,
    pub create_default_channels: Option<bool>,
    pub rotate_order: Option<String>,
    pub has_geom: Option<u8>,
    pub geom_handler: Option<usize>,
    pub sphere_falloff: Option<SphereFalloff>,
}

/// Fluent builder for constructing Poser `.cr2` character figures.
#[derive(Debug, Clone)]
pub struct Cr2Builder {
    pub root: RootNode,
}

impl Default for Cr2Builder {
    fn default() -> Self {
        Self::new("Figure")
    }
}

impl Cr2Builder {
    pub fn new(figure_name: &str) -> Self {
        let mut root = RootNode::new();
        root.create_figure(figure_name);
        Self { root }
    }

    pub fn set_version(&mut self, version: &str) -> &mut Self {
        self.root.set_version(version);
        self
    }

    pub fn set_geometry_path(&mut self, relative_runtime_path: &str) -> &mut Self {
        self.root.set_geometry_path(relative_runtime_path);
        self
    }

    pub fn add_bone(&mut self, options: &AddBoneOptions) -> &mut Self {
        let actor_idx = self.root.add_actor(&options.name);

        let actor_handle = self.root.get_actors()[actor_idx].clone();
        if let Some(orig) = options.origin {
            actor_handle.set_origin(&mut self.root.tree, orig);
        }
        if let Some(end) = options.end_point {
            actor_handle.set_end_point(&mut self.root.tree, end);
        }
        if let Some(orient) = options.orientation {
            actor_handle.set_orientation(&mut self.root.tree, orient);
        }
        if let Some(order) = &options.rotate_order {
            let mut actor = self.root.get_actors()[actor_idx].clone();
            actor.set_rotate_order(&mut self.root.tree, order);
            if let Some(slot) = self.root.get_actor_mut(&options.name) {
                *slot = actor;
            }
        }
        if let Some(hg) = options.has_geom {
            if let Some(slot) = self.root.get_actor_mut(&options.name) {
                slot.set_has_geom(hg);
            }
            self.root.sync_actor_stub(&options.name);
        }
        if let Some(gh) = options.geom_handler {
            if let Some(slot) = self.root.get_actor_mut(&options.name) {
                slot.set_geom_handler(gh, None);
            }
            self.root.sync_actor_stub(&options.name);
        }

        if let Some(parent_name) = &options.parent_name {
            self.root.link_bone_hierarchy(&options.name, parent_name);
        } else if options.name != "BODY" {
            self.root.link_bone_hierarchy(&options.name, "BODY");
        }

        if options.create_default_channels == Some(false) {
            if let Some(actor) = self.root.get_actor_mut(&options.name) {
                let ch_id = actor.channels.id;
                actor.channels.groups_node = None;
                self.root.tree.clear_children(ch_id);
                self.root.tree.set_has_children_block(ch_id, true);
            }
        } else {
            let mut actor = self.root.get_actor(&options.name).cloned();
            if let Some(ref mut a) = actor {
                a.create_default_channels(&mut self.root.tree);
                if let Some(slot) = self.root.get_actor_mut(&options.name) {
                    *slot = a.clone();
                }
            }
        }

        if let Some(sf) = options.sphere_falloff {
            let mut actor = self.root.get_actor(&options.name).cloned();
            if let Some(ref mut a) = actor {
                a.set_sphere_falloff(&mut self.root.tree, sf.center, sf.inner_radius, sf.outer_radius);
                if let Some(slot) = self.root.get_actor_mut(&options.name) {
                    *slot = a.clone();
                }
            }
        }

        self
    }

    pub fn add_morph_delta(
        &mut self,
        actor_name: &str,
        morph_name: &str,
        deltas: &BTreeMap<usize, Vector3>,
    ) -> Result<&mut Self, PoserError> {
        let mut actor = self
            .root
            .get_actor(actor_name)
            .cloned()
            .ok_or_else(|| PoserError::Validation(format!("Actor '{actor_name}' not found in CR2 document")))?;
        let morph_idx = actor.channels.add_morph(&mut self.root.tree, morph_name);
        if let Some(morph) = actor.channels.get_morph_mut(morph_name) {
            morph.set_deltas(&mut self.root.tree, deltas, None);
        } else {
            let _ = morph_idx;
        }
        if let Some(slot) = self.root.get_actor_mut(actor_name) {
            *slot = actor;
        }
        Ok(self)
    }

    pub fn add_material(
        &mut self,
        material_name: &str,
        diffuse_color: Option<[f64; 3]>,
    ) -> &mut Self {
        self.root.add_material(material_name);
        if let Some([r, g, b]) = diffuse_color
            && let Some(fig) = &mut self.root.figure {
                let mut mat_opt = fig.get_material(material_name).cloned();
                if let Some(ref mut mat) = mat_opt {
                    mat.set_diffuse_color(&mut self.root.tree, r, g, b, 1.0);
                    if let Some(slot) = fig.get_material_mut(material_name) {
                        *slot = mat.clone();
                    }
                }
            }
        self
    }

    pub fn add_weight_map(
        &mut self,
        actor_name: &str,
        map_id: &str,
        weights: &[(usize, f64)],
        num_verts: Option<usize>,
    ) -> Result<&mut Self, PoserError> {
        let mut actor = self
            .root
            .get_actor(actor_name)
            .cloned()
            .ok_or_else(|| PoserError::Validation(format!("Actor '{actor_name}' not found in CR2 document")))?;
        actor.add_weight_map(&mut self.root.tree, map_id, num_verts);
        if let Some(wm) = actor.get_weight_map_mut(map_id) {
            for &(idx, w) in weights {
                wm.set_weight(idx, w);
            }
            wm.sync_to_nodes(&mut self.root.tree);
        }
        if let Some(slot) = self.root.get_actor_mut(actor_name) {
            *slot = actor;
        }
        Ok(self)
    }

    pub fn add_dial_group(
        &mut self,
        actor_name: &str,
        group_name: &str,
        param_names: &[&str],
    ) -> Result<&mut Self, PoserError> {
        let mut actor = self
            .root
            .get_actor(actor_name)
            .cloned()
            .ok_or_else(|| PoserError::Validation(format!("Actor '{actor_name}' not found in CR2 document")))?;
        actor.channels.add_group(&mut self.root.tree, group_name);
        for &p in param_names {
            actor
                .channels
                .add_param_to_group(&mut self.root.tree, group_name, p);
        }
        if let Some(slot) = self.root.get_actor_mut(actor_name) {
            *slot = actor;
        }
        Ok(self)
    }

    pub fn add_master_dial(
        &mut self,
        actor_name: &str,
        dial_id: &str,
        display_name: &str,
        min: f64,
        max: f64,
        tracking_scale: f64,
    ) -> Result<NodeId, PoserError> {
        let mut actor = self
            .root
            .get_actor(actor_name)
            .cloned()
            .ok_or_else(|| PoserError::Validation(format!("Actor '{actor_name}' not found in CR2 document")))?;
        let id = actor.channels.add_master_dial(
            &mut self.root.tree,
            dial_id,
            display_name,
            min,
            max,
            tracking_scale,
        );
        if let Some(slot) = self.root.get_actor_mut(actor_name) {
            *slot = actor;
        }
        Ok(id)
    }

    pub fn add_slave_link(
        &mut self,
        actor_name: &str,
        channel_name: &str,
        master_actor: &str,
        master_dial_name: &str,
        delta_scale: f64,
    ) -> Result<&mut Self, PoserError> {
        let actor = self
            .root
            .get_actor(actor_name)
            .cloned()
            .ok_or_else(|| PoserError::Validation(format!("Actor '{actor_name}' not found in CR2 document")))?;
        actor.channels.add_slave_link(
            &mut self.root.tree,
            channel_name,
            master_actor,
            master_dial_name,
            delta_scale,
        );
        Ok(self)
    }

    pub fn validate(&self) -> Cr2ValidationResult {
        validate_cr2_tree(&self.root.tree)
    }

    pub fn to_cr2_string(&self) -> Result<String, PoserError> {
        PoserWriter::write_to_string(&self.root.tree)
    }

    pub fn export_to_disk<P: AsRef<Path>>(&self, output_path: P) -> Result<(), PoserError> {
        PoserWriter::export_to_file(&self.root.tree, output_path)
    }
}
