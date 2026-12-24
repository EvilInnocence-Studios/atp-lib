use std::fs;
use std::path::{Path, PathBuf};

use atp_geometry::{WavefrontMesh, WavefrontWriter, WavefrontWriterOptions};

use crate::builder::cr2_builder::Cr2Builder;
use crate::builder::pp2_builder::Pp2Builder;
use crate::error::PoserError;

/// Options for exporting paired Wavefront `.obj` and Poser `.cr2` files.
#[derive(Debug, Clone)]
pub struct ExportPairOptions {
    pub runtime_dir: PathBuf,
    pub figure_name: String,
    pub geometry_subfolder: Option<String>,
    pub character_subfolder: Option<String>,
}

/// Output paths produced by `PoserAssetPipeline::export_asset_pair`.
#[derive(Debug, Clone, PartialEq, Eq)]
pub struct ExportPairResult {
    pub obj_absolute_path: PathBuf,
    pub cr2_absolute_path: PathBuf,
    pub obj_relative_poser_path: String,
}

/// Options for exporting paired Wavefront `.obj` and Poser `.pp2` prop files.
#[derive(Debug, Clone)]
pub struct ExportPropOptions {
    pub runtime_dir: PathBuf,
    pub prop_name: String,
    pub geometry_subfolder: Option<String>,
    pub props_subfolder: Option<String>,
}

/// Output paths produced by `PoserAssetPipeline::export_prop_pair`.
#[derive(Debug, Clone, PartialEq, Eq)]
pub struct ExportPropResult {
    pub obj_absolute_path: PathBuf,
    pub pp2_absolute_path: PathBuf,
    pub obj_relative_poser_path: String,
}

/// Unified pipeline for exporting paired `.obj` geometry and `.cr2` / `.pp2` files.
pub struct PoserAssetPipeline;

impl PoserAssetPipeline {
    pub fn export_asset_pair(
        mesh: &WavefrontMesh,
        cr2: &mut Cr2Builder,
        options: &ExportPairOptions,
    ) -> Result<ExportPairResult, PoserError> {
        let geom_folder = options
            .geometry_subfolder
            .as_deref()
            .unwrap_or(&options.figure_name);
        let char_folder = options
            .character_subfolder
            .as_deref()
            .unwrap_or(&options.figure_name);

        let relative_obj_path =
            format!(":Runtime:Geometries:{geom_folder}:{}.obj", options.figure_name);
        let absolute_obj_path = Path::new(&options.runtime_dir)
            .join("Runtime")
            .join("Geometries")
            .join(geom_folder)
            .join(format!("{}.obj", options.figure_name));
        let absolute_cr2_path = Path::new(&options.runtime_dir)
            .join("Runtime")
            .join("Libraries")
            .join("Character")
            .join(char_folder)
            .join(format!("{}.cr2", options.figure_name));

        if let Some(parent) = absolute_obj_path.parent() {
            fs::create_dir_all(parent)?;
        }
        if let Some(parent) = absolute_cr2_path.parent() {
            fs::create_dir_all(parent)?;
        }

        WavefrontWriter::export_to_file(
            mesh,
            &absolute_obj_path,
            &WavefrontWriterOptions {
                header_comment: format!("Geometry for {}", options.figure_name),
                ..Default::default()
            },
        )?;

        cr2.set_geometry_path(&relative_obj_path);
        cr2.export_to_disk(&absolute_cr2_path)?;

        Ok(ExportPairResult {
            obj_absolute_path: absolute_obj_path,
            cr2_absolute_path: absolute_cr2_path,
            obj_relative_poser_path: relative_obj_path,
        })
    }

    pub fn export_prop_pair(
        mesh: &WavefrontMesh,
        pp2: &mut Pp2Builder,
        options: &ExportPropOptions,
    ) -> Result<ExportPropResult, PoserError> {
        let geom_folder = options
            .geometry_subfolder
            .as_deref()
            .unwrap_or(&options.prop_name);
        let props_folder = options
            .props_subfolder
            .as_deref()
            .unwrap_or(&options.prop_name);

        let relative_obj_path =
            format!(":Runtime:Geometries:{geom_folder}:{}.obj", options.prop_name);
        let absolute_obj_path = Path::new(&options.runtime_dir)
            .join("Runtime")
            .join("Geometries")
            .join(geom_folder)
            .join(format!("{}.obj", options.prop_name));
        let absolute_pp2_path = Path::new(&options.runtime_dir)
            .join("Runtime")
            .join("Libraries")
            .join("Props")
            .join(props_folder)
            .join(format!("{}.pp2", options.prop_name));

        if let Some(parent) = absolute_obj_path.parent() {
            fs::create_dir_all(parent)?;
        }
        if let Some(parent) = absolute_pp2_path.parent() {
            fs::create_dir_all(parent)?;
        }

        WavefrontWriter::export_to_file(
            mesh,
            &absolute_obj_path,
            &WavefrontWriterOptions {
                header_comment: format!("Geometry for {}", options.prop_name),
                ..Default::default()
            },
        )?;

        pp2.set_geometry_path(&relative_obj_path);
        pp2.export_to_disk(&absolute_pp2_path)?;

        Ok(ExportPropResult {
            obj_absolute_path: absolute_obj_path,
            pp2_absolute_path: absolute_pp2_path,
            obj_relative_poser_path: relative_obj_path,
        })
    }
}
