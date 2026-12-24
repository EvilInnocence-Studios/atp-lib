use atp_geometry::Vector3;

use crate::core::{NodeId, PoserTree};
use crate::model::channels_node::{ChannelsNode, CreateDefaultChannelsOptions};
use crate::model::format_f64;
use crate::model::vector_node::VectorNode;
use crate::model::weightmap_node::WeightMapNode;

/// Geometry handler metadata stored for Pass 1 actor stubs.
#[derive(Debug, Clone, PartialEq, Eq)]
pub struct GeomHandlerMetadata {
    pub handler_type: usize,
    pub actor_name: String,
}

/// Spherical falloff parameters applied to joint deformer channels.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct SphereFalloff {
    pub center: Vector3,
    pub inner_radius: f64,
    pub outer_radius: f64,
}

/// Typed handle to a Poser `actor <name>:<fileNumber>` block in a `PoserTree`.
#[derive(Debug, Clone)]
pub struct ActorNode {
    pub id: NodeId,
    pub actor_name: String,
    pub file_number: usize,
    pub channels: ChannelsNode,
    pub origin_node: VectorNode,
    pub end_point_node: VectorNode,
    pub orientation_node: VectorNode,
    rotate_order_metadata: Option<String>,
    geom_handler_metadata: Option<GeomHandlerMetadata>,
    has_geom_metadata: Option<u8>,
    sphere_falloff_metadata: Option<SphereFalloff>,
    weight_maps: Vec<WeightMapNode>,
    obj_path: String,
}

impl ActorNode {
    pub fn sanitize_actor_name(name: &str) -> String {
        let trimmed = name.trim();
        if let Some((base, suffix)) = trimmed.rsplit_once(':') {
            let clean_base = base.split_whitespace().collect::<Vec<_>>().join("_");
            format!("{clean_base}:{}", suffix.trim())
        } else {
            trimmed.split_whitespace().collect::<Vec<_>>().join("_")
        }
    }

    pub fn create(
        tree: &mut PoserTree,
        parent: NodeId,
        actor_name: &str,
        file_number: usize,
    ) -> Self {
        let display_name = actor_name.trim();
        let base_part = display_name.split(':').next().unwrap_or(display_name);
        let clean_actor_name = Self::sanitize_actor_name(base_part);
        let id = tree.add_child(parent, &format!("actor {clean_actor_name}:{file_number}"));
        tree.set_has_children_block(id, true);

        let is_body = clean_actor_name == "BODY";
        let has_geom_metadata = Some(if is_body { 0 } else { 1 });
        let geom_handler_metadata = if is_body {
            None
        } else {
            Some(GeomHandlerMetadata {
                handler_type: 13,
                actor_name: clean_actor_name.clone(),
            })
        };

        tree.add_property(id, &format!("name {display_name}"));
        tree.add_property(id, if is_body { "off" } else { "on" });
        tree.add_property(id, "bend 1");
        tree.add_property(id, &format!("dynamicsLock {}", usize::from(is_body)));
        tree.add_property(id, "hidden 0");
        tree.add_property(id, "addToMenu 1");
        tree.add_property(id, "castsShadow 1");
        tree.add_property(id, "includeInDepthCue 1");
        tree.add_property(id, "useZBuffer 1");
        tree.add_property(
            id,
            &format!(
                "parent {}",
                if is_body {
                    "UNIVERSE".to_string()
                } else {
                    format!("BODY:{file_number}")
                }
            ),
        );
        tree.add_property(id, "creaseAngle 80");

        let mut channels = ChannelsNode::create(tree, id);
        let end_point_node = VectorNode::create(tree, id, "endPoint", Vector3::new(0.0, 1.0, 0.0));
        let origin_node = VectorNode::create(tree, id, "origin", Vector3::new(0.0, 0.0, 0.0));
        let orientation_node =
            VectorNode::create(tree, id, "orientation", Vector3::new(0.0, 0.0, 0.0));

        tree.add_property(id, "displayOrigin 0");
        tree.add_property(id, "displayMode USEPARENT");
        tree.add_property(id, "customMaterial 0");
        tree.add_property(id, "locked 0");
        tree.add_property(id, "backfaceCull 0");
        tree.add_property(id, "visibleInReflections 1");
        tree.add_property(id, "visibleInRender 1");
        tree.add_property(id, "displacementBounds 0");
        tree.add_property(id, "shadingRate 0.2");
        tree.add_property(id, "smoothPolys 1");

        channels.create_default_channels(
            tree,
            &CreateDefaultChannelsOptions {
                is_body,
                actor_name: clean_actor_name.clone(),
                file_number,
                origin: Vector3::new(0.0, 0.0, 0.0),
                end_point: Vector3::new(0.0, 1.0, 0.0),
                parent_actor_full: if is_body {
                    "UNIVERSE".to_string()
                } else {
                    format!("BODY:{file_number}")
                },
                rotate_order: None,
            },
        );

        Self {
            id,
            actor_name: clean_actor_name,
            file_number,
            channels,
            origin_node,
            end_point_node,
            orientation_node,
            rotate_order_metadata: None,
            geom_handler_metadata,
            has_geom_metadata,
            sphere_falloff_metadata: None,
            weight_maps: Vec::new(),
            obj_path: String::new(),
        }
    }

    pub fn set_origin(&self, tree: &mut PoserTree, v: Vector3) {
        self.origin_node.set_vector(tree, "origin", v);
        let end = self.get_end_point(tree);
        self.channels.sync_origin_and_end_point(tree, v, end);
    }

    pub fn get_origin(&self, tree: &PoserTree) -> Vector3 {
        self.origin_node.get_vector(tree)
    }

    pub fn set_end_point(&self, tree: &mut PoserTree, v: Vector3) {
        self.end_point_node.set_vector(tree, "endPoint", v);
        let orig = self.get_origin(tree);
        self.channels.sync_origin_and_end_point(tree, orig, v);
    }

    pub fn get_end_point(&self, tree: &PoserTree) -> Vector3 {
        self.end_point_node.get_vector(tree)
    }

    pub fn set_orientation(&self, tree: &mut PoserTree, v: Vector3) {
        self.orientation_node.set_vector(tree, "orientation", v);
    }

    pub fn get_orientation(&self, tree: &PoserTree) -> Vector3 {
        self.orientation_node.get_vector(tree)
    }

    pub fn set_obj_path(&mut self, obj_relative_path: &str) {
        self.obj_path = obj_relative_path.to_string();
    }

    pub fn get_obj_path(&self) -> &str {
        &self.obj_path
    }

    pub fn create_default_channels(&mut self, tree: &mut PoserTree) {
        let origin = self.get_origin(tree);
        let end_point = self.get_end_point(tree);
        let parent_actor_full = self
            .get_parent_actor(tree)
            .unwrap_or_else(|| format!("BODY:{}", self.file_number));
        self.channels.create_default_channels(
            tree,
            &CreateDefaultChannelsOptions {
                is_body: self.actor_name == "BODY",
                actor_name: self.actor_name.clone(),
                file_number: self.file_number,
                origin,
                end_point,
                parent_actor_full,
                rotate_order: self.rotate_order_metadata.clone(),
            },
        );
        if self.sphere_falloff_metadata.is_some() {
            self.apply_sphere_falloff_to_joints(tree);
        }
    }

    pub fn add_weight_map(
        &mut self,
        tree: &mut PoserTree,
        map_id: &str,
        num_verts: Option<usize>,
    ) -> usize {
        let clean_id = WeightMapNode::normalize_map_id(map_id);
        if let Some(idx) = self.weight_maps.iter().position(|wm| wm.map_id == clean_id) {
            if let Some(nv) = num_verts {
                self.weight_maps[idx].set_num_verts(nv);
            }
            return idx;
        }

        let mut wm = WeightMapNode::create(tree, self.id, map_id);
        if let Some(nv) = num_verts {
            wm.set_num_verts(nv);
        }
        self.weight_maps.push(wm);
        self.weight_maps.len() - 1
    }

    pub fn get_weight_map(&self, map_id: &str) -> Option<&WeightMapNode> {
        let clean_id = WeightMapNode::normalize_map_id(map_id);
        self.weight_maps.iter().find(|wm| wm.map_id == clean_id)
    }

    pub fn get_weight_map_mut(&mut self, map_id: &str) -> Option<&mut WeightMapNode> {
        let clean_id = WeightMapNode::normalize_map_id(map_id);
        self.weight_maps.iter_mut().find(|wm| wm.map_id == clean_id)
    }

    pub fn get_weight_maps(&self) -> &[WeightMapNode] {
        &self.weight_maps
    }

    pub fn set_rotate_order(&mut self, tree: &mut PoserTree, order: &str) {
        self.rotate_order_metadata = Some(order.to_string());
        self.channels.set_rotation_order(tree, order);
    }

    pub fn get_rotate_order(&self, tree: &PoserTree) -> Option<String> {
        if let Some(order) = &self.rotate_order_metadata {
            return Some(order.clone());
        }
        if let Some(id) = tree.find_child(self.id, "rotateOrder", false)
            && let Some(n) = tree.get(id) {
                return n.name.split_whitespace().nth(1).map(str::to_string);
            }
        self.channels.get_rotation_order(tree)
    }

    pub fn set_geom_handler(&mut self, handler_type: usize, actor_name: Option<&str>) {
        let target = Self::sanitize_actor_name(actor_name.unwrap_or(&self.actor_name));
        self.geom_handler_metadata = Some(GeomHandlerMetadata {
            handler_type,
            actor_name: target,
        });
        if self.has_geom_metadata.is_none() {
            self.has_geom_metadata = Some(1);
        }
    }

    pub fn get_geom_handler(&self) -> Option<&GeomHandlerMetadata> {
        self.geom_handler_metadata.as_ref()
    }

    pub fn set_has_geom(&mut self, has_geom: u8) {
        self.has_geom_metadata = Some(has_geom);
        if has_geom == 1 && self.geom_handler_metadata.is_none() {
            self.geom_handler_metadata = Some(GeomHandlerMetadata {
                handler_type: 13,
                actor_name: self.actor_name.clone(),
            });
        }
    }

    pub fn get_has_geom(&self) -> Option<u8> {
        self.has_geom_metadata
    }

    pub fn set_parent_actor(&mut self, tree: &mut PoserTree, parent_actor_name: &str) {
        let mut normalized = Self::sanitize_actor_name(parent_actor_name);
        if normalized == "NONE" || normalized.starts_with("NONE:") {
            normalized = if self.actor_name == "BODY" {
                "UNIVERSE".to_string()
            } else {
                format!("BODY:{}", self.file_number)
            };
        } else if self.actor_name == "BODY" {
            normalized = "UNIVERSE".to_string();
        }

        let target = if normalized.contains(':') || normalized == "UNIVERSE" {
            normalized
        } else {
            format!("{normalized}:{}", self.file_number)
        };
        let text = format!("parent {target}");

        if let Some(existing) = tree.sub_nodes(self.id).iter().copied().find(|&cid| {
            tree.get(cid)
                .is_some_and(|n| n.name == "parent" || n.name.starts_with("parent "))
        }) {
            tree.set_name(existing, text);
        } else {
            let p_id = tree.add_property(self.id, &text);
            let crease_pos = tree.sub_nodes(self.id).iter().position(|&cid| {
                tree.get(cid)
                    .is_some_and(|n| n.name.starts_with("creaseAngle"))
            });
            if let Some(pos) = crease_pos
                && let Some(a) = tree.get_mut(self.id) {
                    let last = a.children.pop().unwrap_or(p_id);
                    a.children.insert(pos, last);
                }
        }

        if !tree.sub_nodes(self.channels.id).is_empty() {
            self.create_default_channels(tree);
        }
    }

    pub fn get_parent_actor(&self, tree: &PoserTree) -> Option<String> {
        let cid = tree.sub_nodes(self.id).iter().copied().find(|&id| {
            tree.get(id)
                .is_some_and(|n| n.name == "parent" || n.name.starts_with("parent "))
        })?;
        let val = tree.get(cid)?.name.trim()["parent".len()..].trim();
        if val.is_empty() {
            None
        } else {
            Some(val.to_string())
        }
    }

    pub fn set_sphere_falloff(
        &mut self,
        tree: &mut PoserTree,
        center: Vector3,
        inner_radius: f64,
        outer_radius: f64,
    ) {
        self.sphere_falloff_metadata = Some(SphereFalloff {
            center,
            inner_radius,
            outer_radius,
        });
        self.apply_sphere_falloff_to_joints(tree);
    }

    fn apply_sphere_falloff_to_joints(&self, tree: &mut PoserTree) {
        let Some(falloff) = self.sphere_falloff_metadata else {
            return;
        };
        let inner_scale = if falloff.inner_radius > 0.0 {
            falloff.inner_radius
        } else {
            0.01
        };
        let outer_scale = if falloff.outer_radius > 0.0 {
            falloff.outer_radius
        } else {
            0.02
        };

        let ch_children = tree.sub_nodes(self.channels.id).to_vec();
        for ch_id in ch_children {
            let is_joint = tree
                .get(ch_id)
                .is_some_and(|n| n.name.starts_with("joint"));
            if !is_joint {
                continue;
            }

            let sphere_mats_id = tree
                .sub_nodes(ch_id)
                .iter()
                .copied()
                .find(|&cid| {
                    tree.get(cid)
                        .is_some_and(|n| n.name.starts_with("sphereMatsRaw"))
                })
                .unwrap_or_else(|| {
                    let sm_id = tree.add_property(ch_id, "sphereMatsRaw");
                    let calc_pos = tree.sub_nodes(ch_id).iter().position(|&cid| {
                        tree.get(cid).is_some_and(|n| n.name == "calcWeights")
                    });
                    if let Some(pos) = calc_pos
                        && let Some(ch) = tree.get_mut(ch_id) {
                            let last = ch.children.pop().unwrap_or(sm_id);
                            ch.children.insert(pos, last);
                        }
                    sm_id
                });

            tree.clear_children(sphere_mats_id);
            let inner_s = format_f64(inner_scale, 6);
            let outer_s = format_f64(outer_scale, 6);
            let cx = format_f64(falloff.center.x, 6);
            let cy = format_f64(falloff.center.y, 6);
            let cz = format_f64(falloff.center.z, 6);

            tree.add_property(sphere_mats_id, &format!("{inner_s} 0 0 0"));
            tree.add_property(sphere_mats_id, &format!("0 {inner_s} 0 0"));
            tree.add_property(sphere_mats_id, &format!("0 0 {inner_s} 0"));
            tree.add_property(sphere_mats_id, &format!("{cx} {cy} {cz} 1"));

            tree.add_property(sphere_mats_id, &format!("{outer_s} 0 0 0"));
            tree.add_property(sphere_mats_id, &format!("0 {outer_s} 0 0"));
            tree.add_property(sphere_mats_id, &format!("0 0 {outer_s} 0"));
            tree.add_property(sphere_mats_id, &format!("{cx} {cy} {cz} 1"));
            tree.set_has_children_block(sphere_mats_id, false);
        }
    }

    pub fn get_sphere_falloff(&self, tree: &PoserTree) -> Option<SphereFalloff> {
        if let Some(meta) = self.sphere_falloff_metadata {
            return Some(meta);
        }
        let sphere_id = tree.sub_nodes(self.id).iter().copied().find(|&cid| {
            tree.get(cid)
                .is_some_and(|n| n.name == "sphere" || n.name.starts_with("sphere "))
        })?;
        let center_id = tree.find_child(sphere_id, "center", false)?;
        let inner_id = tree.find_child(sphere_id, "innerRad", false)?;
        let outer_id = tree.find_child(sphere_id, "outerRad", false)?;

        let c_parts: Vec<&str> = tree.get(center_id)?.name.split_whitespace().collect();
        let center = Vector3::new(
            c_parts.get(1)?.parse().ok()?,
            c_parts.get(2)?.parse().ok()?,
            c_parts.get(3)?.parse().ok()?,
        );
        let inner_radius = tree
            .get(inner_id)?
            .name
            .split_whitespace()
            .nth(1)?
            .parse()
            .ok()?;
        let outer_radius = tree
            .get(outer_id)?
            .name
            .split_whitespace()
            .nth(1)?
            .parse()
            .ok()?;

        Some(SphereFalloff {
            center,
            inner_radius,
            outer_radius,
        })
    }
}
