use std::fs::File;
use std::io::{BufRead, BufReader};
use std::path::Path;

use crate::error::GeometryError;
use crate::wavefront::mesh::{FaceVertex, WavefrontMesh};

/// Streaming Wavefront `.obj` reader.
pub struct WavefrontReader;

impl WavefrontReader {
    /// Parses OBJ content from a string slice into a `WavefrontMesh`.
    pub fn parse_str(content: &str, vertices_only: bool) -> WavefrontMesh {
        let reader = BufReader::new(content.as_bytes());
        // BufReader over &[u8] never fails I/O, so unwrap_or_default is safe,
        // or we can delegate to a fallible helper.
        Self::from_buf_read(reader, vertices_only).unwrap_or_default()
    }

    /// Parses OBJ content from any `BufRead` source.
    pub fn from_buf_read<R: BufRead>(
        mut reader: R,
        vertices_only: bool,
    ) -> Result<WavefrontMesh, GeometryError> {
        let mut mesh = WavefrontMesh::new();
        let mut cur_group = String::from("default");
        let mut cur_material = String::from("default");
        let mut line_buf = String::new();

        loop {
            line_buf.clear();
            let bytes_read = reader.read_line(&mut line_buf)?;
            if bytes_read == 0 {
                break;
            }

            let line = line_buf.trim();
            if line.is_empty() || line.starts_with('#') {
                continue;
            }

            let mut tokens = line.split_whitespace();
            let Some(cmd) = tokens.next() else {
                continue;
            };

            match cmd.to_ascii_lowercase().as_str() {
                "v" => {
                    if let (Some(x), Some(y), Some(z)) = (
                        tokens.next().and_then(|s| s.parse::<f64>().ok()),
                        tokens.next().and_then(|s| s.parse::<f64>().ok()),
                        tokens.next().and_then(|s| s.parse::<f64>().ok()),
                    ) {
                        mesh.add_vertex(x, y, z);
                    }
                }
                "vt" if !vertices_only => {
                    if let (Some(u), Some(v)) = (
                        tokens.next().and_then(|s| s.parse::<f64>().ok()),
                        tokens.next().and_then(|s| s.parse::<f64>().ok()),
                    ) {
                        mesh.add_uv(u, v);
                    }
                }
                "vn" if !vertices_only => {
                    if let (Some(x), Some(y), Some(z)) = (
                        tokens.next().and_then(|s| s.parse::<f64>().ok()),
                        tokens.next().and_then(|s| s.parse::<f64>().ok()),
                        tokens.next().and_then(|s| s.parse::<f64>().ok()),
                    ) {
                        mesh.add_normal(x, y, z);
                    }
                }
                "g" => {
                    if let Some(group) = tokens.next() {
                        cur_group = group.to_string();
                    }
                }
                "usemtl" => {
                    if let Some(mat) = tokens.next() {
                        cur_material = mat.to_string();
                    }
                }
                "f" if !vertices_only => {
                    let mut face_vertices = Vec::new();
                    for part in tokens {
                        let sub: Vec<&str> = part.split('/').collect();
                        let Some(v_raw) = sub.first().and_then(|s| s.parse::<isize>().ok()) else {
                            continue;
                        };
                        let Some(v_index) = resolve_obj_index(v_raw, mesh.vertices.len()) else {
                            continue;
                        };

                        let t_index = sub
                            .get(1)
                            .filter(|s| !s.is_empty())
                            .and_then(|s| s.parse::<isize>().ok())
                            .and_then(|raw| resolve_obj_index(raw, mesh.uvs.len()));

                        let n_index = sub
                            .get(2)
                            .filter(|s| !s.is_empty())
                            .and_then(|s| s.parse::<isize>().ok())
                            .and_then(|raw| resolve_obj_index(raw, mesh.normals.len()));

                        face_vertices.push(FaceVertex {
                            v_index,
                            t_index,
                            n_index,
                        });
                    }

                    if face_vertices.len() >= 3 {
                        mesh.add_face(face_vertices, &cur_group, &cur_material);
                    }
                }
                _ => {}
            }
        }

        Ok(mesh)
    }

    /// Loads and parses an OBJ file from disk.
    pub fn load_from_file<P: AsRef<Path>>(
        file_path: P,
        vertices_only: bool,
    ) -> Result<WavefrontMesh, GeometryError> {
        let file = File::open(file_path)?;
        let reader = BufReader::with_capacity(64 * 1024, file);
        Self::from_buf_read(reader, vertices_only)
    }
}

fn resolve_obj_index(raw: isize, len: usize) -> Option<usize> {
    if raw < 0 {
        let idx = len as isize + raw;
        if idx >= 0 {
            Some(idx as usize)
        } else {
            None
        }
    } else if raw > 0 {
        Some((raw - 1) as usize)
    } else {
        None
    }
}
