use std::fs::File;
use std::io::{BufWriter, Write};
use std::path::Path;

use crate::error::GeometryError;
use crate::format_f64;

/// Definition of a Wavefront `.mtl` material.
#[derive(Debug, Clone, PartialEq)]
pub struct WavefrontMaterialDef {
    pub name: String,
    pub kd_color: Option<[f64; 3]>,
    pub ka_color: Option<[f64; 3]>,
    pub ks_color: Option<[f64; 3]>,
    pub ns_exponent: Option<f64>,
    pub illum: Option<u32>,
    pub dissolve: Option<f64>,
    pub diffuse_map: Option<String>,
    pub transparency_map: Option<String>,
    pub bump_map: Option<String>,
    pub specular_map: Option<String>,
}

impl WavefrontMaterialDef {
    pub fn new(name: impl Into<String>) -> Self {
        Self {
            name: name.into(),
            kd_color: None,
            ka_color: None,
            ks_color: None,
            ns_exponent: None,
            illum: None,
            dissolve: None,
            diffuse_map: None,
            transparency_map: None,
            bump_map: None,
            specular_map: None,
        }
    }
}

/// Options for Wavefront `.mtl` serialization.
#[derive(Debug, Clone, PartialEq, Eq)]
pub struct WavefrontMtlWriterOptions {
    pub header_comment: Option<String>,
    pub precision: usize,
}

impl Default for WavefrontMtlWriterOptions {
    fn default() -> Self {
        Self {
            header_comment: Some("Wavefront MTL Material Library".to_string()),
            precision: 4,
        }
    }
}

/// Streaming Wavefront `.mtl` material library writer.
pub struct WavefrontMtlWriter;

impl WavefrontMtlWriter {
    /// Writes materials to any `std::io::Write` sink using CRLF line breaks.
    pub fn write_to_writer<W: Write>(
        materials: &[WavefrontMaterialDef],
        writer: &mut W,
        options: &WavefrontMtlWriterOptions,
    ) -> Result<(), GeometryError> {
        let prec = options.precision;

        if let Some(header) = &options.header_comment
            && !header.is_empty()
        {
            write!(writer, "# {header}\r\n")?;
        }

        for mat in materials {
            write!(writer, "newmtl {}\r\n", mat.name)?;

            let ka = mat.ka_color.unwrap_or([0.2, 0.2, 0.2]);
            write!(
                writer,
                "Ka {} {} {}\r\n",
                format_f64(ka[0], prec),
                format_f64(ka[1], prec),
                format_f64(ka[2], prec)
            )?;

            let kd = mat.kd_color.unwrap_or([0.72, 0.48, 0.32]);
            write!(
                writer,
                "Kd {} {} {}\r\n",
                format_f64(kd[0], prec),
                format_f64(kd[1], prec),
                format_f64(kd[2], prec)
            )?;

            let ks = mat.ks_color.unwrap_or([0.45, 0.45, 0.45]);
            write!(
                writer,
                "Ks {} {} {}\r\n",
                format_f64(ks[0], prec),
                format_f64(ks[1], prec),
                format_f64(ks[2], prec)
            )?;

            let ns = mat.ns_exponent.unwrap_or(45.0);
            write!(writer, "Ns {}\r\n", format_f64(ns, prec))?;

            let illum = mat.illum.unwrap_or(2);
            write!(writer, "illum {illum}\r\n")?;

            let d = mat.dissolve.unwrap_or(1.0);
            write!(writer, "d {}\r\n", format_f64(d, prec))?;

            if let Some(map_kd) = &mat.diffuse_map {
                write!(writer, "map_Kd {map_kd}\r\n")?;
            }
            if let Some(map_d) = &mat.transparency_map {
                write!(writer, "map_d {map_d}\r\n")?;
            }
            if let Some(map_bump) = &mat.bump_map {
                write!(writer, "map_Bump {map_bump}\r\n")?;
            }
            if let Some(map_ks) = &mat.specular_map {
                write!(writer, "map_Ks {map_ks}\r\n")?;
            }
        }

        Ok(())
    }

    /// Serializes materials to a formatted MTL string with CRLF line breaks.
    pub fn write_to_string(
        materials: &[WavefrontMaterialDef],
        options: &WavefrontMtlWriterOptions,
    ) -> Result<String, GeometryError> {
        let mut buf = Vec::new();
        Self::write_to_writer(materials, &mut buf, options)?;
        String::from_utf8(buf).map_err(|e| GeometryError::Parse(e.to_string()))
    }

    /// Writes material definitions to a file on disk using a 64KB buffered writer.
    pub fn export_to_file<P: AsRef<Path>>(
        materials: &[WavefrontMaterialDef],
        file_path: P,
        options: &WavefrontMtlWriterOptions,
    ) -> Result<(), GeometryError> {
        let file = File::create(file_path)?;
        let mut writer = BufWriter::with_capacity(64 * 1024, file);
        Self::write_to_writer(materials, &mut writer, options)?;
        writer.flush()?;
        Ok(())
    }
}
