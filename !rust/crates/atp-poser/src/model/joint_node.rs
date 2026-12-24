use crate::core::{NodeId, PoserTree};
use crate::model::format_f64;

/// Supported Poser joint / transform / deformer channel types.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum JointChannelType {
    Scale,
    ScaleX,
    ScaleY,
    ScaleZ,
    PropagatingScale,
    PropagatingScaleX,
    PropagatingScaleY,
    PropagatingScaleZ,
    RotateX,
    RotateY,
    RotateZ,
    TranslateX,
    TranslateY,
    TranslateZ,
    XOffsetA,
    YOffsetA,
    ZOffsetA,
    XOffsetB,
    YOffsetB,
    ZOffsetB,
    JointX,
    JointY,
    JointZ,
    TwistX,
    TwistY,
    TwistZ,
    SmoothScaleX,
    SmoothScaleY,
    SmoothScaleZ,
    TaperX,
    TaperY,
    TaperZ,
    ValueParm,
}

impl JointChannelType {
    pub fn as_str(&self) -> &'static str {
        match self {
            Self::Scale => "scale",
            Self::ScaleX => "scaleX",
            Self::ScaleY => "scaleY",
            Self::ScaleZ => "scaleZ",
            Self::PropagatingScale => "propagatingScale",
            Self::PropagatingScaleX => "propagatingScaleX",
            Self::PropagatingScaleY => "propagatingScaleY",
            Self::PropagatingScaleZ => "propagatingScaleZ",
            Self::RotateX => "rotateX",
            Self::RotateY => "rotateY",
            Self::RotateZ => "rotateZ",
            Self::TranslateX => "translateX",
            Self::TranslateY => "translateY",
            Self::TranslateZ => "translateZ",
            Self::XOffsetA => "xOffsetA",
            Self::YOffsetA => "yOffsetA",
            Self::ZOffsetA => "zOffsetA",
            Self::XOffsetB => "xOffsetB",
            Self::YOffsetB => "yOffsetB",
            Self::ZOffsetB => "zOffsetB",
            Self::JointX => "jointX",
            Self::JointY => "jointY",
            Self::JointZ => "jointZ",
            Self::TwistX => "twistX",
            Self::TwistY => "twistY",
            Self::TwistZ => "twistZ",
            Self::SmoothScaleX => "smoothScaleX",
            Self::SmoothScaleY => "smoothScaleY",
            Self::SmoothScaleZ => "smoothScaleZ",
            Self::TaperX => "taperX",
            Self::TaperY => "taperY",
            Self::TaperZ => "taperZ",
            Self::ValueParm => "valueParm",
        }
    }
}

/// Configuration options for creating a `JointNode`.
#[derive(Debug, Clone, Default)]
pub struct JointNodeOptions {
    pub display_name: Option<String>,
    pub init_value: Option<f64>,
    pub hidden: Option<bool>,
    pub force_limits: Option<bool>,
    pub min: Option<f64>,
    pub max: Option<f64>,
    pub tracking_scale: Option<f64>,
    pub static_key: Option<bool>,
    pub key_value: Option<f64>,
    pub static_value: Option<f64>,
    pub tracking_scale_mult: Option<f64>,
}

/// Typed handle to a Poser joint/channel block inside a `PoserTree`.
#[derive(Debug, Clone)]
pub struct JointNode {
    pub id: NodeId,
    pub keys_id: NodeId,
    pub channel_type: JointChannelType,
    pub channel_name: String,
}

impl JointNode {
    #[allow(clippy::too_many_arguments)]
    pub fn create(
        tree: &mut PoserTree,
        parent: NodeId,
        channel_type: JointChannelType,
        channel_name: &str,
        init_value: f64,
        min: f64,
        max: f64,
        options: &JointNodeOptions,
    ) -> Self {
        let id = tree.add_child(parent, &format!("{} {channel_name}", channel_type.as_str()));
        tree.set_has_children_block(id, true);

        let init_val = options.init_value.unwrap_or(init_value);
        let resolved_min = options.min.unwrap_or(min);
        let resolved_max = options.max.unwrap_or(max);
        let display_name = options
            .display_name
            .as_deref()
            .unwrap_or(channel_name);
        let hidden = usize::from(options.hidden.unwrap_or(false));
        let force_limits = usize::from(options.force_limits.unwrap_or(false));
        let tracking_scale = options.tracking_scale.unwrap_or(1.0);
        let static_key = usize::from(options.static_key.unwrap_or(false));

        tree.add_property(id, &format!("name {display_name}"));
        tree.add_property(id, &format!("initValue {init_val}"));
        tree.add_property(id, &format!("hidden {hidden}"));
        tree.add_property(id, &format!("forceLimits {force_limits}"));
        tree.add_property(id, &format!("min {resolved_min}"));
        tree.add_property(id, &format!("max {resolved_max}"));
        tree.add_property(id, &format!("trackingScale {tracking_scale}"));

        let keys_id = tree.add_child(id, "keys");
        tree.set_has_children_block(keys_id, true);
        tree.add_property(keys_id, &format!("static  {static_key}"));

        let k_val = options
            .key_value
            .unwrap_or(if static_key == 1 { 0.0 } else { init_val });
        tree.add_property(keys_id, &format!("k  0  {k_val}"));

        tree.add_property(id, "interpStyleLocked 0");

        if let Some(sv) = options.static_value {
            tree.add_property(id, &format!("staticValue {sv}"));
        }
        if let Some(tsm) = options.tracking_scale_mult {
            tree.add_property(id, &format!("trackingScaleMult {}", format_f64(tsm, 6)));
        }

        Self {
            id,
            keys_id,
            channel_type,
            channel_name: channel_name.to_string(),
        }
    }

    pub fn from_existing(
        tree: &PoserTree,
        id: NodeId,
        channel_type: JointChannelType,
        channel_name: impl Into<String>,
    ) -> Self {
        let keys_id = tree.find_child(id, "keys", false).unwrap_or(id);
        Self {
            id,
            keys_id,
            channel_type,
            channel_name: channel_name.into(),
        }
    }

    pub fn set_display_name(&self, tree: &mut PoserTree, display_name: &str) {
        self.set_or_add_property(tree, "name", &format!("name {display_name}"));
    }

    pub fn set_init_value(&self, tree: &mut PoserTree, val: f64) {
        self.set_or_add_property(tree, "initValue", &format!("initValue {val}"));

        let is_static = tree
            .sub_nodes(self.keys_id)
            .iter()
            .filter_map(|&cid| tree.get(cid))
            .find(|n| n.name.trim().starts_with("static"))
            .is_some_and(|n| n.name.trim().ends_with('1'));

        if !is_static
            && let Some(k_id) = tree
                .sub_nodes(self.keys_id)
                .iter()
                .copied()
                .find(|&cid| tree.get(cid).is_some_and(|n| n.name.trim().starts_with("k ")))
            {
                tree.set_name(k_id, format!("k  0  {val}"));
            }

        if let Some(sv_id) = tree
            .sub_nodes(self.id)
            .iter()
            .copied()
            .find(|&cid| tree.get(cid).is_some_and(|n| n.name.trim().starts_with("staticValue")))
        {
            tree.set_name(sv_id, format!("staticValue {val}"));
        }
    }

    pub fn set_hidden(&self, tree: &mut PoserTree, hidden: bool) {
        let h = usize::from(hidden);
        self.set_or_add_property(tree, "hidden", &format!("hidden {h}"));
    }

    pub fn set_limits(&self, tree: &mut PoserTree, min: f64, max: f64, force_limits: Option<bool>) {
        self.set_or_add_property(tree, "min", &format!("min {min}"));
        self.set_or_add_property(tree, "max", &format!("max {max}"));
        if let Some(fl) = force_limits {
            let f = usize::from(fl);
            self.set_or_add_property(tree, "forceLimits", &format!("forceLimits {f}"));
        }
    }

    pub fn set_tracking_scale(&self, tree: &mut PoserTree, scale: f64) {
        self.set_or_add_property(tree, "trackingScale", &format!("trackingScale {scale}"));
    }

    pub fn add_erc(
        &self,
        tree: &mut PoserTree,
        master_actor: &str,
        master_dial_name: &str,
        delta_scale: f64,
        figure_name: &str,
    ) {
        let clean = master_actor.trim();
        let actor_str = if clean == "BODY" || clean == "_SELF_" || clean == "Figure" {
            clean.to_string()
        } else if let Some((base, suffix)) = clean.split_once(':') {
            let b = base.split_whitespace().collect::<Vec<_>>().join("_");
            format!("{b}:{}", suffix.trim())
        } else {
            let b = clean.split_whitespace().collect::<Vec<_>>().join("_");
            format!("{b}:1")
        };

        let op_id = tree.add_child(self.id, "valueOpDeltaAdd");
        tree.set_has_children_block(op_id, false);
        tree.add_property(op_id, figure_name);
        tree.add_property(op_id, &actor_str);
        tree.add_property(op_id, master_dial_name);
        // `add_property` sets parent's `has_children_block = true`; Poser `valueOpDeltaAdd`
        // uses indented lines without `{ }` braces.
        tree.set_has_children_block(op_id, false);

        tree.add_property(self.id, &format!("deltaAddDelta {}", format_f64(delta_scale, 6)));
    }

    pub fn add_property_node(&self, tree: &mut PoserTree, text: &str) -> NodeId {
        tree.add_property(self.id, text)
    }

    fn set_or_add_property(&self, tree: &mut PoserTree, prefix: &str, line: &str) {
        if let Some(existing) = tree.find_child(self.id, prefix, false) {
            tree.set_name(existing, line);
        } else {
            tree.add_property(self.id, line);
        }
    }
}
