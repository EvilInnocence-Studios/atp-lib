use std::collections::HashMap;
use std::fs::File;
use std::io::{BufWriter, Write};
use std::path::Path;

use crate::error::GeometryError;
use crate::format_f64;
use crate::wavefront::mesh::{MeshFace, WavefrontMesh};

/// Options for Wavefront `.obj` serialization.
#[derive(Debug, Clone, PartialEq, Eq)]
pub struct WavefrontWriterOptions {
    pub header_comment: String,
    pub precision: usize,
    pub mtllib: Option<String>,
}

impl Default for WavefrontWriterOptions {
    fn default() -> Self {
        Self {
            header_comment: "Wavefront OBJ export".to_string(),
            precision: 6,
            mtllib: None,
        }
    }
}

/// Streaming Wavefront `.obj` writer.
pub struct WavefrontWriter;

impl WavefrontWriter {
    /// Writes mesh contents to any `std::io::Write` sink using CRLF line breaks.
    pub fn write_to_writer<W: Write>(
        mesh: &WavefrontMesh,
        writer: &mut W,
        options: &WavefrontWriterOptions,
    ) -> Result<(), GeometryError> {
        let prec = options.precision;

        write!(writer, "# {}\r\n", options.header_comment)?;
        if let Some(mtllib) = &options.mtllib {
            write!(writer, "mtllib {mtllib}\r\n")?;
        }

        // 1. Export Vertices (v)
        for v in &mesh.vertices {
            write!(
                writer,
                "v {} {} {}\r\n",
                format_f64(v.x, prec),
                format_f64(v.y, prec),
                format_f64(v.z, prec)
            )?;
        }

        // 2. Export Texture Coordinates (vt)
        for vt in &mesh.uvs {
            write!(
                writer,
                "vt {} {}\r\n",
                format_f64(vt.u, prec),
                format_f64(vt.v, prec)
            )?;
        }

        // 3. Export Normals (vn)
        for vn in &mesh.normals {
            write!(
                writer,
                "vn {} {} {}\r\n",
                format_f64(vn.x, prec),
                format_f64(vn.y, prec),
                format_f64(vn.z, prec)
            )?;
        }

        // 4. Group Faces preserving insertion order: Group -> Material -> Face[]
        type MaterialGroup<'a> = (String, Vec<&'a MeshFace>);
        type GeometryGroup<'a> = (String, Vec<MaterialGroup<'a>>);
        let mut group_order: Vec<GeometryGroup<'_>> = Vec::new();
        let mut group_indices: HashMap<String, usize> = HashMap::new();
        let mut mat_indices: Vec<HashMap<String, usize>> = Vec::new();

        for face in &mesh.faces {
            let g = if face.group.is_empty() {
                "default".to_string()
            } else {
                WavefrontMesh::sanitize_group_name(&face.group)
            };
            let m = if face.material.trim().is_empty() {
                "default".to_string()
            } else {
                WavefrontMesh::sanitize_group_name(&face.material)
            };

            let g_idx = if let Some(&idx) = group_indices.get(&g) {
                idx
            } else {
                let idx = group_order.len();
                group_indices.insert(g.clone(), idx);
                group_order.push((g, Vec::new()));
                mat_indices.push(HashMap::new());
                idx
            };

            let m_idx = if let Some(&idx) = mat_indices[g_idx].get(&m) {
                idx
            } else {
                let idx = group_order[g_idx].1.len();
                mat_indices[g_idx].insert(m.clone(), idx);
                group_order[g_idx].1.push((m, Vec::new()));
                idx
            };

            group_order[g_idx].1[m_idx].1.push(face);
        }

        // 5. Write grouped faces
        for (group_name, mat_list) in &group_order {
            write!(writer, "g {group_name}\r\n")?;

            for (mat_name, faces) in mat_list {
                if mat_name != "default" {
                    write!(writer, "usemtl {mat_name}\r\n")?;
                }

                for face in faces {
                    writer.write_all(b"f")?;
                    for fv in &face.vertices {
                        let v_idx = fv.v_index + 1;
                        match (fv.t_index, fv.n_index) {
                            (Some(t), Some(n)) => write!(writer, " {v_idx}/{}/{}", t + 1, n + 1)?,
                            (Some(t), None) => write!(writer, " {v_idx}/{}", t + 1)?,
                            (None, Some(n)) => write!(writer, " {v_idx}//{}", n + 1)?,
                            (None, None) => write!(writer, " {v_idx}")?,
                        }
                    }
                    writer.write_all(b"\r\n")?;
                }
            }
        }

        Ok(())
    }

    /// Serializes a mesh directly to a formatted OBJ string.
    pub fn write_to_string(
        mesh: &WavefrontMesh,
        options: &WavefrontWriterOptions,
    ) -> Result<String, GeometryError> {
        let mut buf = Vec::new();
        Self::write_to_writer(mesh, &mut buf, options)?;
        String::from_utf8(buf).map_err(|e| GeometryError::Parse(e.to_string()))
    }

    /// Streams a mesh directly to a file on disk using a 64KB buffered writer.
    pub fn export_to_file<P: AsRef<Path>>(
        mesh: &WavefrontMesh,
        file_path: P,
        options: &WavefrontWriterOptions,
    ) -> Result<(), GeometryError> {
        let file = File::create(file_path)?;
        let mut writer = BufWriter::with_capacity(64 * 1024, file);
        Self::write_to_writer(mesh, &mut writer, options)?;
        writer.flush()?;
        Ok(())
    }
}
