use std::collections::HashSet;

use crate::math::{Vector2, Vector3};

/// A vertex reference within a polygon face.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub struct FaceVertex {
    /// 0-based vertex index in the mesh.
    pub v_index: usize,
    /// Optional 0-based texture (UV) index in the mesh.
    pub t_index: Option<usize>,
    /// Optional 0-based normal index in the mesh.
    pub n_index: Option<usize>,
}

impl FaceVertex {
    pub fn new(v_index: usize) -> Self {
        Self {
            v_index,
            t_index: None,
            n_index: None,
        }
    }

    pub fn with_uv(v_index: usize, t_index: usize) -> Self {
        Self {
            v_index,
            t_index: Some(t_index),
            n_index: None,
        }
    }

    pub fn with_uv_normal(v_index: usize, t_index: usize, n_index: usize) -> Self {
        Self {
            v_index,
            t_index: Some(t_index),
            n_index: Some(n_index),
        }
    }
}

/// A polygon face belonging to a named group and material.
#[derive(Debug, Clone, PartialEq)]
pub struct MeshFace {
    pub vertices: Vec<FaceVertex>,
    pub group: String,
    pub material: String,
}

/// A vertex belonging to a specific group along with its global mesh index.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct GroupVertex {
    pub global_index: usize,
    pub vertex: Vector3,
}

/// Normal calculation mode.
#[derive(Debug, Clone, Copy, PartialEq, Eq, Default)]
pub enum NormalMode {
    #[default]
    Smooth,
    Faceted,
}

/// In-memory Wavefront OBJ polygon mesh representation.
#[derive(Debug, Clone, PartialEq, Default)]
pub struct WavefrontMesh {
    pub vertices: Vec<Vector3>,
    pub uvs: Vec<Vector2>,
    pub normals: Vec<Vector3>,
    pub faces: Vec<MeshFace>,
}

impl WavefrontMesh {
    pub fn new() -> Self {
        Self::default()
    }

    pub fn add_vertex(&mut self, x: f64, y: f64, z: f64) -> usize {
        self.vertices.push(Vector3::new(x, y, z));
        self.vertices.len() - 1
    }

    pub fn add_vertex_vec(&mut self, v: Vector3) -> usize {
        self.vertices.push(v);
        self.vertices.len() - 1
    }

    pub fn add_uv(&mut self, u: f64, v: f64) -> usize {
        self.uvs.push(Vector2::new(u, v));
        self.uvs.len() - 1
    }

    pub fn add_uv_vec(&mut self, uv: Vector2) -> usize {
        self.uvs.push(uv);
        self.uvs.len() - 1
    }

    pub fn add_normal(&mut self, x: f64, y: f64, z: f64) -> usize {
        self.normals.push(Vector3::new(x, y, z));
        self.normals.len() - 1
    }

    pub fn add_normal_vec(&mut self, n: Vector3) -> usize {
        self.normals.push(n);
        self.normals.len() - 1
    }

    pub fn sanitize_group_name(name: &str) -> String {
        let trimmed = name.trim();
        if trimmed.is_empty() {
            return "default".to_string();
        }
        let replaced: String = trimmed
            .split_whitespace()
            .collect::<Vec<_>>()
            .join("_");
        if replaced.is_empty() {
            "default".to_string()
        } else {
            replaced
        }
    }

    pub fn add_face(
        &mut self,
        vertices: Vec<FaceVertex>,
        group: &str,
        material: &str,
    ) -> usize {
        let sanitized_group = if group.is_empty() {
            String::new()
        } else {
            Self::sanitize_group_name(group)
        };
        self.faces.push(MeshFace {
            vertices,
            group: sanitized_group,
            material: material.to_string(),
        });
        self.faces.len() - 1
    }

    pub fn get_groups(&self) -> Vec<String> {
        let mut seen = HashSet::new();
        let mut groups = Vec::new();
        for f in &self.faces {
            if seen.insert(f.group.clone()) {
                groups.push(f.group.clone());
            }
        }
        groups
    }

    pub fn get_materials(&self) -> Vec<String> {
        let mut seen = HashSet::new();
        let mut materials = Vec::new();
        for f in &self.faces {
            if seen.insert(f.material.clone()) {
                materials.push(f.material.clone());
            }
        }
        materials
    }

    pub fn get_faces_by_group(&self, group_name: &str) -> Vec<&MeshFace> {
        let clean = Self::sanitize_group_name(group_name);
        self.faces
            .iter()
            .filter(|f| f.group == group_name || f.group == clean)
            .collect()
    }

    /// Returns all unique vertices belonging to a specific group with their global mesh indices.
    pub fn get_group_vertices(&self, group_name: &str) -> Vec<GroupVertex> {
        let group_faces = self.get_faces_by_group(group_name);
        let mut seen_indices = HashSet::new();
        let mut result = Vec::new();

        for face in group_faces {
            for fv in &face.vertices {
                if fv.v_index < self.vertices.length_or_len() && seen_indices.insert(fv.v_index) {
                    result.push(GroupVertex {
                        global_index: fv.v_index,
                        vertex: self.vertices[fv.v_index],
                    });
                }
            }
        }
        result
    }

    /// Returns the 0-based local index of a vertex within a specific group, or `None` if absent.
    pub fn get_group_vertex_index(&self, group_name: &str, global_index: usize) -> Option<usize> {
        let group_verts = self.get_group_vertices(group_name);
        group_verts
            .iter()
            .position(|gv| gv.global_index == global_index)
    }

    /// Maps a local group vertex index back to the global mesh vertex index.
    pub fn get_true_vertex_index(&self, group_name: &str, local_group_index: usize) -> Option<usize> {
        let group_verts = self.get_group_vertices(group_name);
        group_verts
            .get(local_group_index)
            .map(|gv| gv.global_index)
    }

    /// Generates normals for all faces in the mesh.
    pub fn calculate_normals(&mut self, mode: NormalMode) {
        if self.vertices.is_empty() || self.faces.is_empty() {
            return;
        }

        match mode {
            NormalMode::Faceted => {
                self.normals.clear();
                for face_idx in 0..self.faces.len() {
                    if self.faces[face_idx].vertices.len() < 3 {
                        continue;
                    }
                    let i0 = self.faces[face_idx].vertices[0].v_index;
                    let i1 = self.faces[face_idx].vertices[1].v_index;
                    let i2 = self.faces[face_idx].vertices[2].v_index;
                    let (Some(p0), Some(p1), Some(p2)) = (
                        self.vertices.get(i0),
                        self.vertices.get(i1),
                        self.vertices.get(i2),
                    ) else {
                        continue;
                    };

                    let edge1 = p1.subtract(p0);
                    let edge2 = p2.subtract(p0);
                    let normal = edge1.cross(&edge2).normalize();
                    let normal_idx = self.add_normal_vec(normal);

                    for fv in &mut self.faces[face_idx].vertices {
                        fv.n_index = Some(normal_idx);
                    }
                }
            }
            NormalMode::Smooth => {
                let mut vertex_normals = vec![Vector3::default(); self.vertices.len()];

                for face in &self.faces {
                    if face.vertices.len() < 3 {
                        continue;
                    }
                    let (Some(p0), Some(p1), Some(p2)) = (
                        self.vertices.get(face.vertices[0].v_index),
                        self.vertices.get(face.vertices[1].v_index),
                        self.vertices.get(face.vertices[2].v_index),
                    ) else {
                        continue;
                    };

                    let edge1 = p1.subtract(p0);
                    let edge2 = p2.subtract(p0);
                    let face_normal = edge1.cross(&edge2);

                    for fv in &face.vertices {
                        if let Some(vn) = vertex_normals.get_mut(fv.v_index) {
                            vn.add_in_place(&face_normal);
                        }
                    }
                }

                self.normals = vertex_normals
                    .into_iter()
                    .map(|n| {
                        let len = n.length();
                        if len > 1e-6 {
                            n.scale(1.0 / len)
                        } else {
                            Vector3::new(0.0, 1.0, 0.0)
                        }
                    })
                    .collect();

                for face in &mut self.faces {
                    for fv in &mut face.vertices {
                        fv.n_index = Some(fv.v_index);
                    }
                }
            }
        }
    }

    pub fn clear(&mut self) {
        self.vertices.clear();
        self.uvs.clear();
        self.normals.clear();
        self.faces.clear();
    }
}

trait VecLenHelper {
    fn length_or_len(&self) -> usize;
}

impl<T> VecLenHelper for Vec<T> {
    fn length_or_len(&self) -> usize {
        self.len()
    }
}
