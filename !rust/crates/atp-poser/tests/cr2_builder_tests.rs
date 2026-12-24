use std::collections::BTreeMap;
use std::fs;
use std::path::PathBuf;

use atp_geometry::{FaceVertex, Vector3, WavefrontMesh};
use atp_poser::{AddBoneOptions, Cr2Builder, ExportPairOptions, PoserAssetPipeline, SphereFalloff};

#[test]
fn cr2_builder_and_asset_pipeline_export() {
    let mut mesh = WavefrontMesh::new();
    let v0 = mesh.add_vertex(0.0, 0.0, 0.0);
    let v1 = mesh.add_vertex(1.0, 0.0, 0.0);
    let v2 = mesh.add_vertex(0.0, 1.0, 0.0);
    mesh.add_face(
        vec![FaceVertex::new(v0), FaceVertex::new(v1), FaceVertex::new(v2)],
        "hairRoot",
        "HairMaterial",
    );

    let mut cr2 = Cr2Builder::new("MyHair");
    cr2.set_version("4.01")
        .add_bone(&AddBoneOptions {
            name: "hairRoot".to_string(),
            parent_name: Some("BODY".to_string()),
            origin: Some(Vector3::new(0.0, 1.75, 0.0)),
            end_point: Some(Vector3::new(0.0, 1.85, 0.0)),
            rotate_order: Some("zyx".to_string()),
            sphere_falloff: Some(SphereFalloff {
                center: Vector3::new(0.0, 1.75, 0.0),
                inner_radius: 0.015,
                outer_radius: 0.03,
            }),
            ..Default::default()
        })
        .add_material("HairMaterial", Some([0.6, 0.3, 0.1]));

    let mut deltas = BTreeMap::new();
    deltas.insert(0, Vector3::new(0.0, 0.1, 0.0));
    cr2.add_morph_delta("hairRoot", "Longer", &deltas).unwrap();
    cr2.add_weight_map("hairRoot", "bulge_hairRoot_xrot", &[(0, 1.0)], Some(3))
        .unwrap();
    cr2.add_dial_group("hairRoot", "Style", &["Longer"]).unwrap();

    let temp_dir: PathBuf = std::env::temp_dir().join("atp_rust_pipeline_test");
    let _ = fs::remove_dir_all(&temp_dir);

    let result = PoserAssetPipeline::export_asset_pair(
        &mesh,
        &mut cr2,
        &ExportPairOptions {
            runtime_dir: temp_dir.clone(),
            figure_name: "MyHair".to_string(),
            geometry_subfolder: Some("Hair".to_string()),
            character_subfolder: Some("Hair".to_string()),
        },
    )
    .expect("export_asset_pair should succeed");

    assert!(result.obj_absolute_path.exists());
    assert!(result.cr2_absolute_path.exists());
    assert_eq!(
        result.obj_relative_poser_path,
        ":Runtime:Geometries:Hair:MyHair.obj"
    );

    let validation = cr2.validate();
    assert!(validation.valid, "errors: {:?}", validation.errors);

    let _ = fs::remove_dir_all(&temp_dir);
}
