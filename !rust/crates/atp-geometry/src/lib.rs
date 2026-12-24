pub mod error;
pub mod math;
pub mod mesh;
pub mod wavefront;

pub use error::GeometryError;
pub use math::{Rotation3, Vector2, Vector3};
pub use wavefront::{
    FaceVertex, MeshFace, NormalMode, WavefrontMaterialDef, WavefrontMesh, WavefrontMtlWriter,
    WavefrontMtlWriterOptions, WavefrontReader, WavefrontWriter, WavefrontWriterOptions,
};

/// Formats a floating-point number with the given decimal precision, normalizing `-0.0` to `0.0`.
pub(crate) fn format_f64(value: f64, precision: usize) -> String {
    let normalized = if value == 0.0 { 0.0 } else { value };
    let formatted = format!("{normalized:.precision$}");
    // Guard against small negative values like -1e-9 rounding to "-0.000000"
    if formatted.starts_with('-') && formatted[1..].bytes().all(|b| b == b'0' || b == b'.') {
        formatted[1..].to_string()
    } else {
        formatted
    }
}
