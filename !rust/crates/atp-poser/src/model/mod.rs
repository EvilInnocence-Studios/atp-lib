pub mod actor_node;
pub mod channels_node;
pub mod figure_node;
pub mod geomcustom_node;
pub mod groups_node;
pub mod joint_node;
pub mod material_node;
pub mod pp2_root_node;
pub mod prop_node;
pub mod root_node;
pub mod targetgeom_node;
pub mod vector_node;
pub mod weightmap;
pub mod weightmap_node;

pub use actor_node::{ActorNode, GeomHandlerMetadata, SphereFalloff};
pub use channels_node::{ChannelsNode, CreateDefaultChannelsOptions};
pub use figure_node::{BoneLink, FigureNode};
pub use geomcustom_node::GeomCustomNode;
pub use groups_node::GroupsNode;
pub use joint_node::{JointChannelType, JointNode, JointNodeOptions};
pub use material_node::MaterialNode;
pub use pp2_root_node::Pp2RootNode;
pub use prop_node::PropNode;
pub use root_node::RootNode;
pub use targetgeom_node::TargetGeomNode;
pub use vector_node::VectorNode;
pub use weightmap::{SpatialWeight, WeightMap};
pub use weightmap_node::{WeightEntry, WeightMapNode};

/// Formats a floating-point number with the given decimal precision, normalizing `-0.0` to `0.0`.
pub(crate) fn format_f64(value: f64, precision: usize) -> String {
    let normalized = if value == 0.0 { 0.0 } else { value };
    let formatted = format!("{normalized:.precision$}");
    if formatted.starts_with('-') && formatted[1..].bytes().all(|b| b == b'0' || b == b'.') {
        formatted[1..].to_string()
    } else {
        formatted
    }
}
