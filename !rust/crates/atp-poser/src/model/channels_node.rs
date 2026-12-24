use std::collections::HashMap;

use atp_geometry::Vector3;

use crate::core::{NodeId, PoserTree};
use crate::model::format_f64;
use crate::model::groups_node::GroupsNode;
use crate::model::joint_node::{JointChannelType, JointNode, JointNodeOptions};
use crate::model::targetgeom_node::TargetGeomNode;

/// Options for `ChannelsNode::create_default_channels`.
#[derive(Debug, Clone, Default)]
pub struct CreateDefaultChannelsOptions {
    pub is_body: bool,
    pub actor_name: String,
    pub file_number: usize,
    pub origin: Vector3,
    pub end_point: Vector3,
    pub parent_actor_full: String,
    pub rotate_order: Option<String>,
}

/// Typed handle to a Poser `channels` block inside an `ActorNode` or `PropNode`.
#[derive(Debug, Clone)]
pub struct ChannelsNode {
    pub id: NodeId,
    pub groups_node: Option<GroupsNode>,
    morphs: Vec<TargetGeomNode>,
}

impl ChannelsNode {
    pub fn create(tree: &mut PoserTree, parent: NodeId) -> Self {
        let id = tree.add_child(parent, "channels");
        tree.set_has_children_block(id, true);
        Self {
            id,
            groups_node: None,
            morphs: Vec::new(),
        }
    }

    /// Determines the 3 rotation axes `[twist, joint1, joint2]` from an explicit `rotateOrder`
    /// string (e.g. `"zyx"`) or from the dominant axis of `end_point - origin`.
    pub fn resolve_axes(
        origin: Vector3,
        end_point: Vector3,
        rotate_order: Option<&str>,
    ) -> [char; 3] {
        if let Some(order) = rotate_order {
            let lower = order.trim().to_ascii_lowercase();
            let bytes = lower.as_bytes();
            if bytes.len() == 3
                && bytes.iter().all(|b| matches!(b, b'x' | b'y' | b'z'))
                && bytes[0] != bytes[1]
                && bytes[1] != bytes[2]
                && bytes[0] != bytes[2]
            {
                return [bytes[0] as char, bytes[1] as char, bytes[2] as char];
            }
        }

        let dx = (end_point.x - origin.x).abs();
        let dy = (end_point.y - origin.y).abs();
        let dz = (end_point.z - origin.z).abs();

        if dx > dy && dx > dz {
            ['x', 'y', 'z']
        } else if dz > dx && dz > dy {
            ['z', 'x', 'y']
        } else {
            ['y', 'z', 'x']
        }
    }

    pub fn create_default_channels(
        &mut self,
        tree: &mut PoserTree,
        options: &CreateDefaultChannelsOptions,
    ) {
        let file_number = if options.file_number == 0 {
            1
        } else {
            options.file_number
        };
        let is_body = options.is_body || options.actor_name == "BODY";
        let origin = options.origin;
        let end_point = options.end_point;
        let parent_actor_full = if options.parent_actor_full.is_empty()
            || options.parent_actor_full == "UNIVERSE"
            || options.parent_actor_full.starts_with("NONE")
        {
            format!("BODY:{file_number}")
        } else {
            sanitize_actor_ref(&options.parent_actor_full, file_number)
        };

        // Preserve existing morphs, master dials, and parent-side child deformers
        let existing_children = tree.sub_nodes(self.id).to_vec();
        let mut preserved_morphs = Vec::new();
        let mut preserved_master_dials = Vec::new();
        let mut preserved_child_deformers = Vec::new();

        for &cid in &existing_children {
            let Some(c) = tree.get(cid) else {
                continue;
            };
            if c.name.starts_with("targetGeom ") {
                preserved_morphs.push(cid);
            } else if c.name.starts_with("valueParm ") {
                preserved_master_dials.push(cid);
            } else {
                let parts: Vec<&str> = c.name.split_whitespace().collect();
                if parts.len() >= 2 {
                    let ch_type = parts[0];
                    if ch_type.starts_with("twist")
                        || ch_type.starts_with("joint")
                        || ch_type.starts_with("smoothScale")
                    {
                        let has_flipped = c
                            .children
                            .iter()
                            .any(|&sc| tree.get(sc).is_some_and(|sn| sn.name.trim() == "flipped"));
                        if has_flipped {
                            preserved_child_deformers.push(cid);
                        }
                    }
                }
            }
        }

        let groups_id = self.get_or_create_groups(tree);
        if let Some(ch_node) = tree.get_mut(self.id) {
            ch_node.children.clear();
            ch_node.children.push(groups_id);
            ch_node.has_children_block = true;
        }

        let [axis1, axis2, axis3] = if is_body {
            ['y', 'z', 'x']
        } else {
            Self::resolve_axes(origin, end_point, options.rotate_order.as_deref())
        };

        for p in [
            "scale",
            "xScale",
            "yScale",
            "zScale",
            &format!("{axis1}rot"),
            &format!("{axis2}rot"),
            &format!("{axis3}rot"),
            "xtran",
            "ytran",
            "ztran",
        ] {
            self.add_param_to_group(tree, "Transform", p);
        }
        for p in ["zOffset", "yOffset", "xOffset"] {
            self.add_param_to_group(tree, "Other", p);
        }

        if let Some(ch_node) = tree.get_mut(self.id) {
            ch_node.children.extend(preserved_child_deformers);
            ch_node.children.extend(preserved_morphs);
            ch_node.children.extend(preserved_master_dials);
        }

        // 1. OffsetA channels (+origin)
        for (ch_type, ch_name, val) in [
            (JointChannelType::ZOffsetA, "zOffset", origin.z),
            (JointChannelType::YOffsetA, "yOffset", origin.y),
            (JointChannelType::XOffsetA, "xOffset", origin.x),
        ] {
            JointNode::create(
                tree,
                self.id,
                ch_type,
                ch_name,
                val,
                -100000.0,
                100000.0,
                &JointNodeOptions {
                    display_name: Some(ch_name.to_string()),
                    init_value: Some(val),
                    hidden: Some(true),
                    force_limits: Some(false),
                    min: Some(-100000.0),
                    max: Some(100000.0),
                    tracking_scale: Some(0.004),
                    static_key: Some(true),
                    key_value: Some(0.0),
                    static_value: Some(val),
                    tracking_scale_mult: None,
                },
            );
        }

        // 2. Scale channels
        let scale_min = if is_body { 0.1 } else { 0.001 };
        let scale_defs = if is_body {
            [
                (JointChannelType::PropagatingScale, "scale", "Scale"),
                (JointChannelType::PropagatingScaleX, "xScale", "xScale"),
                (JointChannelType::PropagatingScaleY, "yScale", "yScale"),
                (JointChannelType::PropagatingScaleZ, "zScale", "zScale"),
            ]
        } else {
            [
                (JointChannelType::Scale, "scale", "Scale"),
                (JointChannelType::ScaleX, "xScale", "xScale"),
                (JointChannelType::ScaleY, "yScale", "yScale"),
                (JointChannelType::ScaleZ, "zScale", "zScale"),
            ]
        };
        for (ch_type, ch_name, disp) in scale_defs {
            JointNode::create(
                tree,
                self.id,
                ch_type,
                ch_name,
                1.0,
                scale_min,
                100000.0,
                &JointNodeOptions {
                    display_name: Some(disp.to_string()),
                    init_value: Some(1.0),
                    hidden: Some(false),
                    force_limits: Some(false),
                    min: Some(scale_min),
                    max: Some(100000.0),
                    tracking_scale: Some(0.004),
                    static_key: Some(false),
                    key_value: Some(1.0),
                    static_value: None,
                    tracking_scale_mult: None,
                },
            );
        }

        // 3. Self joint deformation channels
        let parent_base = parent_actor_full
            .split(':')
            .next()
            .unwrap_or(&parent_actor_full);
        let has_deformable_parent =
            !is_body && parent_base != "BODY" && parent_base != "UNIVERSE";
        if has_deformable_parent {
            let a1 = axis1.to_ascii_uppercase();
            self.build_joint_channel(
                tree,
                axis2,
                &format!("joint{axis2}"),
                &parent_actor_full,
                origin,
                false,
            );
            self.build_joint_channel(
                tree,
                axis3,
                &format!("joint{axis3}"),
                &parent_actor_full,
                origin,
                false,
            );
            self.build_twist_channel(
                tree,
                axis1,
                &format!("twist{axis1}"),
                &parent_actor_full,
                origin,
                end_point,
                false,
            );
            self.build_smooth_scale_channel(
                tree,
                axis1,
                &format!("{parent_base}_smoo{a1}"),
                &parent_actor_full,
                origin,
                end_point,
                false,
            );
        }

        // 4. Rotation channels
        for ax in [axis1, axis2, axis3] {
            let rot_type = match ax {
                'x' => JointChannelType::RotateX,
                'y' => JointChannelType::RotateY,
                _ => JointChannelType::RotateZ,
            };
            let rot_name = format!("{ax}rot");
            let disp_name = if is_body {
                match ax {
                    'x' => "xRotate",
                    'y' => "yRotate",
                    _ => "zRotate",
                }
            } else {
                rot_name.as_str()
            };
            JointNode::create(
                tree,
                self.id,
                rot_type,
                &rot_name,
                0.0,
                -100000.0,
                100000.0,
                &JointNodeOptions {
                    display_name: Some(disp_name.to_string()),
                    init_value: Some(0.0),
                    hidden: Some(false),
                    force_limits: Some(false),
                    min: Some(-100000.0),
                    max: Some(100000.0),
                    tracking_scale: Some(1.0),
                    static_key: Some(false),
                    key_value: Some(0.0),
                    static_value: None,
                    tracking_scale_mult: None,
                },
            );
        }

        // 5. OffsetB channels (-origin)
        for (ch_type, ch_name, val) in [
            (JointChannelType::XOffsetB, "xTranB", -origin.x),
            (JointChannelType::YOffsetB, "yTranB", -origin.y),
            (JointChannelType::ZOffsetB, "zTranB", -origin.z),
        ] {
            JointNode::create(
                tree,
                self.id,
                ch_type,
                ch_name,
                val,
                -100000.0,
                100000.0,
                &JointNodeOptions {
                    display_name: Some(ch_name.to_string()),
                    init_value: Some(val),
                    hidden: Some(true),
                    force_limits: Some(false),
                    min: Some(-100000.0),
                    max: Some(100000.0),
                    tracking_scale: Some(0.004),
                    static_key: Some(true),
                    key_value: Some(0.0),
                    static_value: Some(val),
                    tracking_scale_mult: None,
                },
            );
        }

        // 6. Translation channels
        let tran_hidden = !is_body;
        for (ch_type, ch_name, disp) in [
            (JointChannelType::TranslateX, "xtran", if is_body { "xTran" } else { "xtran" }),
            (JointChannelType::TranslateY, "ytran", if is_body { "yTran" } else { "ytran" }),
            (JointChannelType::TranslateZ, "ztran", if is_body { "zTran" } else { "ztran" }),
        ] {
            JointNode::create(
                tree,
                self.id,
                ch_type,
                ch_name,
                0.0,
                -100000.0,
                100000.0,
                &JointNodeOptions {
                    display_name: Some(disp.to_string()),
                    init_value: Some(0.0),
                    hidden: Some(tran_hidden),
                    force_limits: Some(false),
                    min: Some(-100000.0),
                    max: Some(100000.0),
                    tracking_scale: Some(0.001),
                    static_key: Some(false),
                    key_value: Some(0.0),
                    static_value: None,
                    tracking_scale_mult: Some(1.0),
                },
            );
        }
    }

    /// Populates standard Poser PP2 prop channels (`OriginX/Y/Z`, `propagatingScale*`,
    /// `yRotate/xRotate/zRotate`, `xTran/yTran/zTran`, `xOffB/yOffB/zOffB`).
    pub fn create_prop_channels(&mut self, tree: &mut PoserTree, origin: Vector3) {
        let existing_children = tree.sub_nodes(self.id).to_vec();
        let mut preserved_morphs = Vec::new();
        let mut preserved_master_dials = Vec::new();
        for &cid in &existing_children {
            let Some(c) = tree.get(cid) else { continue };
            if c.name.starts_with("targetGeom ") {
                preserved_morphs.push(cid);
            } else if c.name.starts_with("valueParm ") {
                preserved_master_dials.push(cid);
            }
        }

        let groups_id = self.get_or_create_groups(tree);
        if let Some(ch_node) = tree.get_mut(self.id) {
            ch_node.children.clear();
            ch_node.children.push(groups_id);
            ch_node.has_children_block = true;
        }

        for p in [
            "Scale", "xScale", "yScale", "zScale", "yRotate", "xRotate", "zRotate", "xTran",
            "yTran", "zTran",
        ] {
            self.add_param_to_group(tree, "Transform", p);
        }
        for p in ["OriginX", "OriginY", "OriginZ"] {
            self.add_param_to_group(tree, "Other", p);
        }

        if let Some(ch_node) = tree.get_mut(self.id) {
            ch_node.children.extend(preserved_morphs);
            ch_node.children.extend(preserved_master_dials);
        }

        for (ch_type, ch_name, disp, val) in [
            (JointChannelType::XOffsetA, "OriginX", "originX", origin.x),
            (JointChannelType::YOffsetA, "OriginY", "originY", origin.y),
            (JointChannelType::ZOffsetA, "OriginZ", "originZ", origin.z),
        ] {
            JointNode::create(
                tree,
                self.id,
                ch_type,
                ch_name,
                val,
                -100000.0,
                100000.0,
                &JointNodeOptions {
                    display_name: Some(disp.to_string()),
                    init_value: Some(val),
                    hidden: Some(true),
                    force_limits: Some(false),
                    min: Some(-100000.0),
                    max: Some(100000.0),
                    tracking_scale: Some(0.004),
                    static_key: Some(true),
                    key_value: Some(0.0),
                    static_value: Some(val),
                    tracking_scale_mult: None,
                },
            );
        }

        for (ch_type, ch_name, disp) in [
            (JointChannelType::PropagatingScale, "Scale", "scale"),
            (JointChannelType::PropagatingScaleX, "xScale", "xScale"),
            (JointChannelType::PropagatingScaleY, "yScale", "yScale"),
            (JointChannelType::PropagatingScaleZ, "zScale", "zScale"),
        ] {
            JointNode::create(
                tree,
                self.id,
                ch_type,
                ch_name,
                1.0,
                0.001,
                100000.0,
                &JointNodeOptions {
                    display_name: Some(disp.to_string()),
                    init_value: Some(1.0),
                    hidden: Some(false),
                    force_limits: Some(false),
                    min: Some(0.001),
                    max: Some(100000.0),
                    tracking_scale: Some(0.004),
                    static_key: Some(false),
                    key_value: Some(1.0),
                    static_value: None,
                    tracking_scale_mult: None,
                },
            );
        }

        for (ch_type, ch_name, disp) in [
            (JointChannelType::RotateY, "yRotate", "yrot"),
            (JointChannelType::RotateX, "xRotate", "xrot"),
            (JointChannelType::RotateZ, "zRotate", "zrot"),
        ] {
            JointNode::create(
                tree,
                self.id,
                ch_type,
                ch_name,
                0.0,
                -100000.0,
                100000.0,
                &JointNodeOptions {
                    display_name: Some(disp.to_string()),
                    init_value: Some(0.0),
                    hidden: Some(false),
                    force_limits: Some(false),
                    min: Some(-100000.0),
                    max: Some(100000.0),
                    tracking_scale: Some(1.0),
                    static_key: Some(false),
                    key_value: Some(0.0),
                    static_value: None,
                    tracking_scale_mult: None,
                },
            );
        }

        for (ch_type, ch_name, disp) in [
            (JointChannelType::TranslateX, "xTran", "xtran"),
            (JointChannelType::TranslateY, "yTran", "ytran"),
            (JointChannelType::TranslateZ, "zTran", "ztran"),
        ] {
            JointNode::create(
                tree,
                self.id,
                ch_type,
                ch_name,
                0.0,
                -100000.0,
                100000.0,
                &JointNodeOptions {
                    display_name: Some(disp.to_string()),
                    init_value: Some(0.0),
                    hidden: Some(false),
                    force_limits: Some(false),
                    min: Some(-100000.0),
                    max: Some(100000.0),
                    tracking_scale: Some(0.001),
                    static_key: Some(false),
                    key_value: Some(0.0),
                    static_value: None,
                    tracking_scale_mult: Some(1.0),
                },
            );
        }

        for (ch_type, ch_name, val) in [
            (JointChannelType::XOffsetB, "xOffB", -origin.x),
            (JointChannelType::YOffsetB, "yOffB", -origin.y),
            (JointChannelType::ZOffsetB, "zOffB", -origin.z),
        ] {
            JointNode::create(
                tree,
                self.id,
                ch_type,
                ch_name,
                val,
                -100000.0,
                100000.0,
                &JointNodeOptions {
                    display_name: Some(ch_name.to_string()),
                    init_value: Some(val),
                    hidden: Some(true),
                    force_limits: Some(false),
                    min: Some(-100000.0),
                    max: Some(100000.0),
                    tracking_scale: Some(0.004),
                    static_key: Some(true),
                    key_value: Some(0.0),
                    static_value: Some(val),
                    tracking_scale_mult: None,
                },
            );
        }
    }

    #[allow(clippy::too_many_arguments)]
    pub fn create_channels_for_child(
        &self,
        tree: &mut PoserTree,
        parent_actor_name: &str,
        child_bone_name: &str,
        child_origin: Vector3,
        child_end_point: Vector3,
        file_number: usize,
        child_rotate_order: Option<&str>,
    ) {
        if parent_actor_name == "BODY" {
            return;
        }

        let child_base = child_bone_name
            .split(':')
            .next()
            .unwrap_or(child_bone_name)
            .split_whitespace()
            .collect::<Vec<_>>()
            .join("_");
        let child_full = if let Some((_, suffix)) = child_bone_name.split_once(':') {
            format!("{child_base}:{}", suffix.trim())
        } else {
            format!("{child_base}:{file_number}")
        };

        let existing_prefix = format!(" {child_base}_twist");
        if tree.sub_nodes(self.id).iter().any(|&cid| {
            tree.get(cid)
                .is_some_and(|n| n.name.contains(&existing_prefix))
        }) {
            return;
        }

        let [axis1, axis2, axis3] =
            Self::resolve_axes(child_origin, child_end_point, child_rotate_order);
        let a1 = axis1.to_ascii_uppercase();

        let d1 = self.build_twist_channel(
            tree,
            axis1,
            &format!("{child_base}_twist{axis1}"),
            &child_full,
            child_origin,
            child_end_point,
            true,
        );
        let d2 = self.build_joint_channel(
            tree,
            axis2,
            &format!("{child_base}_joint{axis2}"),
            &child_full,
            child_origin,
            true,
        );
        let d3 = self.build_joint_channel(
            tree,
            axis3,
            &format!("{child_base}_joint{axis3}"),
            &child_full,
            child_origin,
            true,
        );
        let d4 = self.build_smooth_scale_channel(
            tree,
            axis1,
            &format!("{child_base}_smoo{a1}"),
            &child_full,
            child_origin,
            child_end_point,
            true,
        );

        let z_pos = tree.sub_nodes(self.id).iter().position(|&cid| {
            tree.get(cid)
                .is_some_and(|n| n.name.starts_with("zOffsetA "))
        });
        if let Some(pos) = z_pos
            && let Some(ch) = tree.get_mut(self.id) {
                let len = ch.children.len();
                ch.children.truncate(len - 4);
                ch.children.splice(pos..pos, [d1.id, d2.id, d3.id, d4.id]);
            }
    }

    fn build_joint_channel(
        &self,
        tree: &mut PoserTree,
        axis: char,
        channel_name: &str,
        other_actor_full: &str,
        origin: Vector3,
        is_parent_side: bool,
    ) -> JointNode {
        let ch_type = match axis {
            'x' => JointChannelType::JointX,
            'y' => JointChannelType::JointY,
            _ => JointChannelType::JointZ,
        };
        let jn = JointNode::create(
            tree,
            self.id,
            ch_type,
            channel_name,
            0.0,
            -100000.0,
            100000.0,
            &JointNodeOptions {
                display_name: Some(channel_name.to_string()),
                init_value: Some(0.0),
                hidden: Some(true),
                force_limits: Some(false),
                min: Some(-100000.0),
                max: Some(100000.0),
                tracking_scale: Some(1.0),
                static_key: Some(false),
                key_value: Some(0.0),
                static_value: None,
                tracking_scale_mult: None,
            },
        );
        jn.add_property_node(tree, "algorithm 0");
        jn.add_property_node(tree, "angles -45 -135 -225 45");
        jn.add_property_node(tree, &format!("otherActor {other_actor_full}"));
        jn.add_property_node(tree, "matrixActor NULL");
        jn.add_property_node(
            tree,
            &format!(
                "center {} {} {}",
                format_f64(origin.x, 6),
                format_f64(origin.y, 6),
                format_f64(origin.z, 6)
            ),
        );
        jn.add_property_node(tree, "algorithm 0");
        if is_parent_side {
            jn.add_property_node(tree, "flipped");
            jn.add_property_node(tree, &format!("primaryParm joint{axis}"));
        }
        jn.add_property_node(tree, "doBulge 0");
        jn.add_property_node(tree, "posBulgeLeft 0");
        jn.add_property_node(tree, "posBulgeRight 0");
        jn.add_property_node(tree, "negBulgeLeft 0");
        jn.add_property_node(tree, "negBulgeRight 0");
        jn.add_property_node(tree, "jointMult 1");
        jn.add_property_node(tree, "calcWeights");
        jn
    }

    #[allow(clippy::too_many_arguments)]
    fn build_twist_channel(
        &self,
        tree: &mut PoserTree,
        axis: char,
        channel_name: &str,
        other_actor_full: &str,
        origin: Vector3,
        end_point: Vector3,
        is_parent_side: bool,
    ) -> JointNode {
        let ch_type = match axis {
            'x' => JointChannelType::TwistX,
            'y' => JointChannelType::TwistY,
            _ => JointChannelType::TwistZ,
        };
        let jn = JointNode::create(
            tree,
            self.id,
            ch_type,
            channel_name,
            0.0,
            -100000.0,
            100000.0,
            &JointNodeOptions {
                display_name: Some(channel_name.to_string()),
                init_value: Some(0.0),
                hidden: Some(true),
                force_limits: Some(false),
                min: Some(-100000.0),
                max: Some(100000.0),
                tracking_scale: Some(1.0),
                static_key: Some(false),
                key_value: Some(0.0),
                static_value: None,
                tracking_scale_mult: None,
            },
        );
        let (start_scalar, end_scalar) = match axis {
            'x' => (origin.x, end_point.x),
            'y' => (origin.y, end_point.y),
            _ => (origin.z, end_point.z),
        };
        jn.add_property_node(tree, "algorithm 0");
        jn.add_property_node(tree, &format!("otherActor {other_actor_full}"));
        jn.add_property_node(tree, "matrixActor NULL");
        jn.add_property_node(
            tree,
            &format!(
                "center {} {} {}",
                format_f64(origin.x, 6),
                format_f64(origin.y, 6),
                format_f64(origin.z, 6)
            ),
        );
        jn.add_property_node(tree, "algorithm 0");
        jn.add_property_node(tree, &format!("startPt {}", format_f64(start_scalar, 6)));
        jn.add_property_node(tree, &format!("endPt {}", format_f64(end_scalar, 6)));
        if is_parent_side {
            jn.add_property_node(tree, "flipped");
            jn.add_property_node(tree, &format!("primaryParm twist{axis}"));
        }
        jn.add_property_node(tree, "calcWeights");
        jn
    }

    #[allow(clippy::too_many_arguments)]
    fn build_smooth_scale_channel(
        &self,
        tree: &mut PoserTree,
        axis: char,
        channel_name: &str,
        other_actor_full: &str,
        origin: Vector3,
        end_point: Vector3,
        is_parent_side: bool,
    ) -> JointNode {
        let ch_type = match axis {
            'x' => JointChannelType::SmoothScaleX,
            'y' => JointChannelType::SmoothScaleY,
            _ => JointChannelType::SmoothScaleZ,
        };
        let jn = JointNode::create(
            tree,
            self.id,
            ch_type,
            channel_name,
            0.0,
            -100000.0,
            100000.0,
            &JointNodeOptions {
                display_name: Some(channel_name.to_string()),
                init_value: Some(0.0),
                hidden: Some(true),
                force_limits: Some(false),
                min: Some(-100000.0),
                max: Some(100000.0),
                tracking_scale: Some(1.0),
                static_key: Some(false),
                key_value: Some(0.0),
                static_value: None,
                tracking_scale_mult: None,
            },
        );
        let delta = match axis {
            'x' => end_point.x - origin.x,
            'y' => end_point.y - origin.y,
            _ => end_point.z - origin.z,
        };
        let zones = if delta >= 0.0 {
            "0 0.1 99 100"
        } else {
            "-100 -99 -0.1 0"
        };
        jn.add_property_node(tree, &format!("smoothZones {zones}"));
        jn.add_property_node(tree, &format!("otherActor {other_actor_full}"));
        if is_parent_side {
            jn.add_property_node(tree, "flipped");
        }
        jn.add_property_node(tree, "calcWeights");
        jn
    }

    pub fn sync_origin_and_end_point(
        &self,
        tree: &mut PoserTree,
        origin: Vector3,
        end_point: Vector3,
    ) {
        let update_offset = |tree: &mut PoserTree, prefix: &str, val: f64| {
            let Some(ch_id) = tree.sub_nodes(self.id).iter().copied().find(|&cid| {
                tree.get(cid).is_some_and(|n| n.name.starts_with(prefix))
            }) else {
                return;
            };
            if let Some(init_id) = tree.find_child(ch_id, "initValue", false) {
                tree.set_name(init_id, format!("initValue {val}"));
            }
            if let Some(sv_id) = tree.find_child(ch_id, "staticValue", false) {
                tree.set_name(sv_id, format!("staticValue {val}"));
            }
            if let Some(keys_id) = tree.find_child(ch_id, "keys", false)
                && let Some(k_id) = tree.sub_nodes(keys_id).iter().copied().find(|&cid| {
                    tree.get(cid).is_some_and(|n| n.name.trim().starts_with("k "))
                }) {
                    tree.set_name(k_id, "k  0  0");
                }
        };

        update_offset(tree, "zOffsetA ", origin.z);
        update_offset(tree, "yOffsetA ", origin.y);
        update_offset(tree, "xOffsetA ", origin.x);
        update_offset(tree, "xOffsetB ", -origin.x);
        update_offset(tree, "yOffsetB ", -origin.y);
        update_offset(tree, "zOffsetB ", -origin.z);

        let children = tree.sub_nodes(self.id).to_vec();
        for ch_id in children {
            let Some(ch) = tree.get(ch_id) else {
                continue;
            };
            let ch_type = ch
                .name
                .split_whitespace()
                .next()
                .unwrap_or("")
                .to_string();
            let is_deformer = ch_type.starts_with("joint")
                || ch_type.starts_with("twist")
                || ch_type.starts_with("smoothScale");
            if !is_deformer {
                continue;
            }
            let is_flipped = ch
                .children
                .iter()
                .any(|&sc| tree.get(sc).is_some_and(|sn| sn.name.trim() == "flipped"));
            if is_flipped {
                continue;
            }

            if let Some(center_id) = tree.find_child(ch_id, "center", false) {
                tree.set_name(
                    center_id,
                    format!(
                        "center {} {} {}",
                        format_f64(origin.x, 6),
                        format_f64(origin.y, 6),
                        format_f64(origin.z, 6)
                    ),
                );
            }

            if ch_type.starts_with("twist") {
                let axis = ch_type.chars().last().unwrap_or('y').to_ascii_lowercase();
                let (s, e) = match axis {
                    'x' => (origin.x, end_point.x),
                    'y' => (origin.y, end_point.y),
                    _ => (origin.z, end_point.z),
                };
                if let Some(start_id) = tree.find_child(ch_id, "startPt", false) {
                    tree.set_name(start_id, format!("startPt {}", format_f64(s, 6)));
                }
                if let Some(end_id) = tree.find_child(ch_id, "endPt", false) {
                    tree.set_name(end_id, format!("endPt {}", format_f64(e, 6)));
                }
            } else if ch_type.starts_with("smoothScale") {
                let axis = ch_type.chars().last().unwrap_or('y').to_ascii_lowercase();
                let delta = match axis {
                    'x' => end_point.x - origin.x,
                    'y' => end_point.y - origin.y,
                    _ => end_point.z - origin.z,
                };
                let zones = if delta >= 0.0 {
                    "0 0.1 99 100"
                } else {
                    "-100 -99 -0.1 0"
                };
                if let Some(zones_id) = tree.find_child(ch_id, "smoothZones", false) {
                    tree.set_name(zones_id, format!("smoothZones {zones}"));
                }
            }
        }
    }

    pub fn set_rotation_order(&self, tree: &mut PoserTree, order: &str) {
        let clean = order.trim().to_ascii_lowercase();
        let bytes = clean.as_bytes();
        if bytes.len() != 3 || !bytes.iter().all(|b| matches!(b, b'x' | b'y' | b'z')) {
            return;
        }

        let mut rot_indices = Vec::new();
        let mut rot_map = HashMap::new();
        for (i, &cid) in tree.sub_nodes(self.id).iter().enumerate() {
            if let Some(ch) = tree.get(cid) {
                if ch.name.starts_with("rotateX ") {
                    rot_indices.push(i);
                    rot_map.insert('x', cid);
                } else if ch.name.starts_with("rotateY ") {
                    rot_indices.push(i);
                    rot_map.insert('y', cid);
                } else if ch.name.starts_with("rotateZ ") {
                    rot_indices.push(i);
                    rot_map.insert('z', cid);
                }
            }
        }

        if rot_indices.len() == 3 && rot_map.len() == 3
            && let Some(ch_node) = tree.get_mut(self.id) {
                for (j, b) in bytes.iter().enumerate() {
                    if let Some(&cid) = rot_map.get(&(*b as char)) {
                        ch_node.children[rot_indices[j]] = cid;
                    }
                }
            }
    }

    pub fn get_rotation_order(&self, tree: &PoserTree) -> Option<String> {
        let mut axes = String::new();
        for &cid in tree.sub_nodes(self.id) {
            if let Some(ch) = tree.get(cid) {
                if ch.name.starts_with("rotateX ") {
                    axes.push('x');
                } else if ch.name.starts_with("rotateY ") {
                    axes.push('y');
                } else if ch.name.starts_with("rotateZ ") {
                    axes.push('z');
                }
            }
        }
        if axes.len() == 3 {
            Some(axes)
        } else {
            None
        }
    }

    pub fn add_morph(&mut self, tree: &mut PoserTree, morph_name: &str) -> usize {
        if let Some(idx) = self
            .morphs
            .iter()
            .position(|m| m.morph_name == morph_name)
        {
            return idx;
        }

        let morph = TargetGeomNode::create(tree, self.id, morph_name);
        if self.groups_node.is_some() {
            self.add_param_to_group(tree, "Morph", morph_name);
        }

        let z_pos = tree.sub_nodes(self.id).iter().position(|&cid| {
            tree.get(cid)
                .is_some_and(|n| n.name.starts_with("zOffsetA "))
        });
        if let Some(pos) = z_pos
            && let Some(ch) = tree.get_mut(self.id) {
                let last = ch.children.pop().expect("morph was just pushed");
                ch.children.insert(pos, last);
            }

        self.morphs.push(morph);
        self.morphs.len() - 1
    }

    pub fn get_morphs(&self) -> &[TargetGeomNode] {
        &self.morphs
    }

    pub fn get_morph_mut(&mut self, morph_name: &str) -> Option<&mut TargetGeomNode> {
        self.morphs.iter_mut().find(|m| m.morph_name == morph_name)
    }

    pub fn get_or_create_groups(&mut self, tree: &mut PoserTree) -> NodeId {
        if let Some(g) = &self.groups_node {
            return g.id;
        }
        if let Some(existing_id) = tree.sub_nodes(self.id).iter().copied().find(|&cid| {
            tree.get(cid).is_some_and(|n| n.name.starts_with("groups"))
        }) {
            let mut g = GroupsNode::from_existing(existing_id);
            g.sync_from_children(tree);
            self.groups_node = Some(g);
            return existing_id;
        }

        let g = GroupsNode::create(tree, self.id, "groups");
        let g_id = g.id;
        if let Some(ch) = tree.get_mut(self.id) {
            let last = ch.children.pop().expect("groups just pushed");
            ch.children.insert(0, last);
        }
        self.groups_node = Some(g);
        g_id
    }

    pub fn add_group(&mut self, tree: &mut PoserTree, group_name: &str) {
        self.get_or_create_groups(tree);
        if let Some(groups) = &mut self.groups_node {
            groups.group_mut(tree, group_name, true);
        }
    }

    pub fn add_param_to_group(
        &mut self,
        tree: &mut PoserTree,
        group_name: &str,
        param_name: &str,
    ) -> Option<NodeId> {
        self.get_or_create_groups(tree);
        if let Some(groups) = &mut self.groups_node
            && let Some(grp) = groups.group_mut(tree, group_name, true) {
                return grp.parameter(tree, param_name, true);
            }
        None
    }

    pub fn add_master_dial(
        &mut self,
        tree: &mut PoserTree,
        dial_id: &str,
        display_name: &str,
        min: f64,
        max: f64,
        tracking_scale: f64,
    ) -> NodeId {
        let target_name = format!("valueParm {dial_id}");
        if let Some(existing) = tree.sub_nodes(self.id).iter().copied().find(|&cid| {
            tree.get(cid).is_some_and(|n| n.name == target_name)
        }) {
            return existing;
        }

        if self.groups_node.is_some() {
            self.add_param_to_group(tree, "Other", dial_id);
        }

        let dial_id_node = tree.add_child(self.id, &target_name);
        tree.set_has_children_block(dial_id_node, true);
        tree.add_property(dial_id_node, &format!("name {display_name}"));
        tree.add_property(dial_id_node, "initValue 0");
        tree.add_property(dial_id_node, "hidden 0");
        tree.add_property(dial_id_node, "forceLimits 0");
        tree.add_property(dial_id_node, &format!("min {min}"));
        tree.add_property(dial_id_node, &format!("max {max}"));
        tree.add_property(dial_id_node, &format!("trackingScale {tracking_scale}"));

        let keys_id = tree.add_child(dial_id_node, "keys");
        tree.set_has_children_block(keys_id, true);
        tree.add_property(keys_id, "static 0");
        tree.add_property(keys_id, "k 0 0");

        tree.add_property(dial_id_node, "interpStyleLocked 0");

        let z_pos = tree.sub_nodes(self.id).iter().position(|&cid| {
            tree.get(cid)
                .is_some_and(|n| n.name.starts_with("zOffsetA "))
        });
        if let Some(pos) = z_pos
            && let Some(ch) = tree.get_mut(self.id) {
                let last = ch.children.pop().expect("dial just pushed");
                ch.children.insert(pos, last);
            }

        dial_id_node
    }

    pub fn add_slave_link(
        &self,
        tree: &mut PoserTree,
        channel_name: &str,
        master_actor: &str,
        master_dial_name: &str,
        delta_scale: f64,
    ) {
        let ch_id = tree
            .sub_nodes(self.id)
            .iter()
            .copied()
            .find(|&cid| {
                tree.get(cid).is_some_and(|n| {
                    n.name == format!("rotateX {channel_name}")
                        || n.name == format!("rotateY {channel_name}")
                        || n.name == format!("rotateZ {channel_name}")
                        || n.name.ends_with(&format!(" {channel_name}"))
                })
            })
            .unwrap_or_else(|| {
                let ch_type = match channel_name {
                    "xrot" => JointChannelType::RotateX,
                    "yrot" => JointChannelType::RotateY,
                    _ => JointChannelType::RotateZ,
                };
                JointNode::create(
                    tree,
                    self.id,
                    ch_type,
                    channel_name,
                    0.0,
                    -180.0,
                    180.0,
                    &JointNodeOptions::default(),
                )
                .id
            });

        let clean = master_actor.trim();
        let actor_str = if clean == "_SELF_" || clean == "Figure" {
            clean.to_string()
        } else if let Some((b, s)) = clean.split_once(':') {
            let base = b.split_whitespace().collect::<Vec<_>>().join("_");
            format!("{base}:{}", s.trim())
        } else {
            let base = clean.split_whitespace().collect::<Vec<_>>().join("_");
            format!("{base}:1")
        };

        let op_id = tree.add_child(ch_id, "valueOpDeltaAdd");
        tree.set_has_children_block(op_id, false);
        tree.add_property(op_id, "Figure");
        tree.add_property(op_id, &actor_str);
        tree.add_property(op_id, master_dial_name);
        tree.set_has_children_block(op_id, false);

        tree.add_property(ch_id, &format!("deltaAddDelta {}", format_f64(delta_scale, 6)));
    }

    pub fn get_master_dials(&self, tree: &PoserTree) -> Vec<NodeId> {
        tree.sub_nodes(self.id)
            .iter()
            .copied()
            .filter(|&cid| {
                tree.get(cid)
                    .is_some_and(|n| n.name.starts_with("valueParm "))
            })
            .collect()
    }

    pub fn get_master_dial(&self, tree: &PoserTree, dial_id: &str) -> Option<NodeId> {
        let target = format!("valueParm {dial_id}");
        tree.sub_nodes(self.id)
            .iter()
            .copied()
            .find(|&cid| tree.get(cid).is_some_and(|n| n.name == target))
    }
}

fn sanitize_actor_ref(ref_str: &str, file_number: usize) -> String {
    let trimmed = ref_str.trim();
    if let Some((base, suffix)) = trimmed.rsplit_once(':') {
        let clean_base = base.split_whitespace().collect::<Vec<_>>().join("_");
        format!("{clean_base}:{}", suffix.trim())
    } else {
        let clean_base = trimmed.split_whitespace().collect::<Vec<_>>().join("_");
        format!("{clean_base}:{file_number}")
    }
}
