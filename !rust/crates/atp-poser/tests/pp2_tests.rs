use std::collections::{BTreeMap, HashSet};
use std::fs;
use std::path::PathBuf;

use atp_geometry::{FaceVertex, Vector3, WavefrontMesh};
use atp_poser::{
    validate_pp2_str, validate_pp2_tree, AddPropOptions, ExportPropOptions, PoserAssetPipeline,
    PoserReader, PoserWriter, Pp2Builder,
};

fn poser_fixture(name: &str) -> PathBuf {
    PathBuf::from(env!("CARGO_MANIFEST_DIR"))
        .join("../../../!testFixtures/poser")
        .join(name)
}

#[test]
fn parse_and_validate_candy_vending_machine_pp2() {
    let content = fs::read_to_string(poser_fixture("Candy Vending Machine.pp2"))
        .expect("Candy Vending Machine.pp2 should read");

    let res_str = validate_pp2_str(&content);
    assert!(res_str.errors.is_empty(), "errors: {:?}", res_str.errors);
    assert!(res_str.valid);

    let tree1 = PoserReader::parse_str(&content);
    let res_tree = validate_pp2_tree(&tree1);
    assert!(res_tree.errors.is_empty(), "errors: {:?}", res_tree.errors);
    assert!(res_tree.valid);

    // Round-trip serialization idempotency
    let out1 = PoserWriter::write_to_string(&tree1).unwrap();
    let tree2 = PoserReader::parse_str(&out1);
    let out2 = PoserWriter::write_to_string(&tree2).unwrap();
    assert_eq!(out1, out2);
}

#[test]
fn pp2_builder_and_asset_pipeline_export() {
    let mut mesh = WavefrontMesh::new();
    let v0 = mesh.add_vertex(0.0, 0.0, 0.0);
    let v1 = mesh.add_vertex(1.0, 0.0, 0.0);
    let v2 = mesh.add_vertex(0.0, 1.0, 0.0);
    mesh.add_face(
        vec![FaceVertex::new(v0), FaceVertex::new(v1), FaceVertex::new(v2)],
        "candy_vend",
        "CaseMat",
    );

    let mut pp2 = Pp2Builder::new("Candy Vending Machine");
    pp2.set_version("9")
        .set_origin(Vector3::new(0.0, 0.0, 0.0))
        .set_end_point(Vector3::new(0.0, 0.336213, 0.0))
        .set_storage_offset(Vector3::new(0.0, 0.3487, 0.0))
        .add_material("CaseMat", Some([0.62, 0.0, 0.1]));

    let mut deltas = BTreeMap::new();
    deltas.insert(0, Vector3::new(0.0, 0.05, 0.0));
    pp2.add_morph_delta("Candy Vending Machine", "OpenDoor", &deltas)
        .unwrap();

    // Child prop attached to primary prop
    pp2.add_prop(&AddPropOptions {
        name: "CoinSlot".to_string(),
        parent_name: Some("Candy_Vending_Machine".to_string()),
        origin: Some(Vector3::new(0.1, 0.2, 0.1)),
        ..Default::default()
    });

    let temp_dir = std::env::temp_dir().join("atp_rust_pp2_pipeline_test");
    let _ = fs::remove_dir_all(&temp_dir);

    let result = PoserAssetPipeline::export_prop_pair(
        &mesh,
        &mut pp2,
        &ExportPropOptions {
            runtime_dir: temp_dir.clone(),
            prop_name: "CandyVending".to_string(),
            geometry_subfolder: Some("Appliances".to_string()),
            props_subfolder: Some("Appliances".to_string()),
        },
    )
    .expect("export_prop_pair should succeed");

    assert!(result.obj_absolute_path.exists());
    assert!(result.pp2_absolute_path.exists());
    assert_eq!(
        result.obj_relative_poser_path,
        ":Runtime:Geometries:Appliances:CandyVending.obj"
    );

    let pp2_text = fs::read_to_string(&result.pp2_absolute_path).unwrap();
    assert!(pp2_text.contains("objFileGeom 0 0 :Runtime:Geometries:Appliances:CandyVending.obj"));
    assert!(pp2_text.contains("customMaterial 1"));
    assert!(pp2_text.contains("addActor Candy_Vending_Machine"));
    assert!(pp2_text.contains("addActor CoinSlot"));

    let validation = pp2.validate();
    assert!(validation.valid, "errors: {:?}", validation.errors);

    let _ = fs::remove_dir_all(&temp_dir);
}

#[test]
fn pp2_validator_catches_invalid_pp2_structure() {
    let bad_pp2 = "{\r\n\tversion\r\n\t{\r\n\t\tnumber 9\r\n\t}\r\n\tfigureResFile \":Runtime:Geometries:bad.obj\"\r\n\tmaterial MatAtRoot\r\n\t{\r\n\t\tKdColor 1 1 1 1\r\n\t}\r\n\tfigure\r\n\t{\r\n\t}\r\n}\r\n";
    let res = validate_pp2_str(bad_pp2);
    assert!(!res.valid);
    let codes: HashSet<&str> = res.errors.iter().map(|e| e.code.as_str()).collect();
    assert!(codes.contains("P2.2_UNEXPECTED_FIGURERESFILE"));
    assert!(codes.contains("P2.2_UNEXPECTED_FIGURE_BLOCK"));
    assert!(codes.contains("P5.6_MATERIAL_AT_ROOT"));
    assert!(codes.contains("P2.3_MISSING_PROP_STUBS"));
    assert!(codes.contains("P2.5_MISSING_FULL_PROPS"));
    assert!(codes.contains("P2.7_MISSING_DOC_BLOCK"));
}
