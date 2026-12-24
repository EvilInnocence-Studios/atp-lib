use std::collections::BTreeMap;
use std::path::Path;

use atp_geometry::Vector3;

use crate::builder::cr2_validator::Cr2ValidationResult;
use crate::builder::pp2_validator::validate_pp2_tree;
use crate::core::PoserWriter;
use crate::error::PoserError;
use crate::model::pp2_root_node::Pp2RootNode;

/// Options for adding a prop to `Pp2Builder`.
#[derive(Debug, Clone, Default)]
pub struct AddPropOptions {
    pub name: String,
    pub parent_name: Option<String>,
    pub smart_parent: Option<String>,
    pub origin: Option<Vector3>,
    pub end_point: Option<Vector3>,
    pub orientation: Option<Vector3>,
    pub storage_offset: Option<Vector3>,
}

/// Fluent builder for constructing standalone Poser `.pp2` prop files.
#[derive(Debug, Clone)]
pub struct Pp2Builder {
    pub root: Pp2RootNode,
    primary_prop_id: String,
}

impl Default for Pp2Builder {
    fn default() -> Self {
        Self::new("Prop")
    }
}

impl Pp2Builder {
    pub fn new(prop_name: &str) -> Self {
        let mut root = Pp2RootNode::new();
        let idx = root.add_prop(prop_name);
        let primary_prop_id = root.get_props()[idx].prop_id.clone();
        Self {
            root,
            primary_prop_id,
        }
    }

    pub fn set_version(&mut self, version: &str) -> &mut Self {
        self.root.set_version(version);
        self
    }

    pub fn set_geometry_path(&mut self, relative_runtime_path: &str) -> &mut Self {
        self.root.set_geometry_path(relative_runtime_path);
        self
    }

    pub fn add_prop(&mut self, options: &AddPropOptions) -> &mut Self {
        let idx = self.root.add_prop(&options.name);
        let prop_handle = self.root.get_props()[idx].clone();

        if let Some(orig) = options.origin {
            prop_handle.set_origin(&mut self.root.tree, orig);
        }
        if let Some(end) = options.end_point {
            prop_handle.set_end_point(&mut self.root.tree, end);
        }
        if let Some(orient) = options.orientation {
            prop_handle.set_orientation(&mut self.root.tree, orient);
        }
        if let Some(parent) = &options.parent_name {
            prop_handle.set_parent_prop(&mut self.root.tree, parent);
        }
        if let Some(smart) = &options.smart_parent {
            prop_handle.set_smart_parent(&mut self.root.tree, smart);
        }
        if let Some(offset) = options.storage_offset {
            self.root.set_storage_offset(&options.name, offset);
        }
        self
    }

    pub fn set_origin(&mut self, origin: Vector3) -> &mut Self {
        if let Some(prop) = self.root.get_prop(&self.primary_prop_id).cloned() {
            prop.set_origin(&mut self.root.tree, origin);
        }
        self
    }

    pub fn set_end_point(&mut self, end_point: Vector3) -> &mut Self {
        if let Some(prop) = self.root.get_prop(&self.primary_prop_id).cloned() {
            prop.set_end_point(&mut self.root.tree, end_point);
        }
        self
    }

    pub fn set_orientation(&mut self, orientation: Vector3) -> &mut Self {
        if let Some(prop) = self.root.get_prop(&self.primary_prop_id).cloned() {
            prop.set_orientation(&mut self.root.tree, orientation);
        }
        self
    }

    pub fn set_storage_offset(&mut self, offset: Vector3) -> &mut Self {
        let id = self.primary_prop_id.clone();
        self.root.set_storage_offset(&id, offset);
        self
    }

    pub fn add_material(
        &mut self,
        material_name: &str,
        diffuse_color: Option<[f64; 3]>,
    ) -> &mut Self {
        let id = self.primary_prop_id.clone();
        if let Some(mut prop) = self.root.get_prop(&id).cloned() {
            prop.add_material(&mut self.root.tree, material_name);
            if let Some([r, g, b]) = diffuse_color
                && let Some(mut mat) = prop.get_material(material_name).cloned()
            {
                mat.set_diffuse_color(&mut self.root.tree, r, g, b, 1.0);
                if let Some(slot) = prop.get_material_mut(material_name) {
                    *slot = mat;
                }
            }
            if let Some(slot) = self.root.get_prop_mut(&id) {
                *slot = prop;
            }
        }
        self
    }

    pub fn add_morph_delta(
        &mut self,
        prop_name: &str,
        morph_name: &str,
        deltas: &BTreeMap<usize, Vector3>,
    ) -> Result<&mut Self, PoserError> {
        let mut prop = self
            .root
            .get_prop(prop_name)
            .cloned()
            .ok_or_else(|| PoserError::Validation(format!("Prop '{prop_name}' not found in PP2 document")))?;
        prop.channels.add_morph(&mut self.root.tree, morph_name);
        if let Some(morph) = prop.channels.get_morph_mut(morph_name) {
            morph.set_deltas(&mut self.root.tree, deltas, None);
        }
        if let Some(slot) = self.root.get_prop_mut(prop_name) {
            *slot = prop;
        }
        Ok(self)
    }

    pub fn validate(&self) -> Cr2ValidationResult {
        validate_pp2_tree(&self.root.tree)
    }

    pub fn to_pp2_string(&self) -> Result<String, PoserError> {
        PoserWriter::write_to_string(&self.root.tree)
    }

    pub fn export_to_disk<P: AsRef<Path>>(&self, output_path: P) -> Result<(), PoserError> {
        PoserWriter::export_to_file(&self.root.tree, output_path)
    }
}
