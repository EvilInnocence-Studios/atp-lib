use std::collections::HashSet;
use std::fs;
use std::path::PathBuf;

use atp_geometry::Vector3;
use atp_poser::{validate_cr2_str, validate_cr2_tree, AddBoneOptions, Cr2Builder, PoserReader, SphereFalloff};

fn poser_fixture(name: &str) -> PathBuf {
    PathBuf::from(env!("CARGO_MANIFEST_DIR"))
        .join("../../../!testFixtures/poser")
        .join(name)
}

#[test]
fn validate_known_good_cookie_shirt_cr2() {
    let content = fs::read_to_string(poser_fixture("Cookie Shirt.cr2")).unwrap();
    let res_str = validate_cr2_str(&content);
    assert!(res_str.errors.is_empty(), "errors: {:?}", res_str.errors);
    assert!(res_str.valid);

    let tree = PoserReader::parse_str(&content);
    let res_tree = validate_cr2_tree(&tree);
    assert!(res_tree.errors.is_empty());
    assert!(res_tree.valid);
}

#[test]
fn validate_known_good_source_cr2() {
    let tree = PoserReader::load_from_file(poser_fixture("source.cr2")).unwrap();
    let res = validate_cr2_tree(&tree);
    assert!(res.errors.is_empty(), "errors: {:?}", res.errors);
    assert!(res.valid);
}

#[test]
fn detect_violations_in_known_bad_my_hairstyle_cr2() {
    let content = fs::read_to_string(poser_fixture("my_hairstyle.cr2")).unwrap();
    let res = validate_cr2_str(&content);
    assert!(!res.valid);

    let codes: HashSet<&str> = res.errors.iter().map(|e| e.code.as_str()).collect();
    for expected in [
        "C1.4_UNQUOTED_RUNTIME_PATH",
        "C2.2_MISSING_TWO_PASS_FIGURERESFILE",
        "C2.3_MISSING_ACTOR_STUBS",
        "C3.3_GEOMCUSTOM_IN_FIGURE_ACTOR",
        "C3.3_STUB_PROPS_IN_FULL_ACTOR",
        "C3.7_PROHIBITED_ACTOR_PROPERTY",
        "C3.4_MISSING_ACTOR_HEADER_PROPS",
        "C3.4_INVALID_BODY_PARENT",
        "C3.6_MISSING_ACTOR_FOOTER_PROPS",
        "C4.4_EMPTY_GROUPS",
        "C4.2_INVALID_SCALE_CHANNEL_TYPE",
        "C4.1_BARE_KEYS_NODE",
        "C4.1_MISSING_INTERP_STYLE_LOCKED",
        "C4.6_MISSING_OFFSET_CHANNELS",
        "C4.8_MISSING_JOINT_DEFORMERS",
        "C5.2_INVALID_ADDCHILD_SYNTAX",
        "C5.4_MISSING_WELDS",
        "C5.5_PROHIBITED_FIGURE_DIRECTIVE",
        "C5.6_MATERIAL_AT_ROOT",
        "C5.6_MISSING_MATERIALS_IN_FIGURE",
        "C2.7_INVALID_DOC_ADDTREE",
        "C2.7_MISSING_GEOM_HANDLER_OFFSET",
    ] {
        assert!(codes.contains(expected), "missing expected code {expected}");
    }

    let warn_codes: HashSet<&str> = res.warnings.iter().map(|w| w.code.as_str()).collect();
    assert!(warn_codes.contains("C4.3_ERC_SELF_SYNTAX"));
}

#[test]
fn detect_crash_defects_in_test_ponytail_cr2() {
    let content = fs::read_to_string(poser_fixture("Test_Ponytail_10_31.cr2")).unwrap();
    let res = validate_cr2_str(&content);
    assert!(!res.valid);

    let codes: HashSet<&str> = res.errors.iter().map(|e| e.code.as_str()).collect();
    assert!(codes.contains("C1.3_WHITESPACE_IN_ACTOR_NAME"));
    assert!(codes.contains("C4.8_UNKNOWN_OTHER_ACTOR"));
}

#[test]
fn cr2_builder_produces_valid_multi_bone_figure() {
    let mut builder = Cr2Builder::new("Ponytail");
    builder
        .set_version("4.01")
        .set_geometry_path(":Runtime:Geometries:Hair:Ponytail.obj")
        .add_bone(&AddBoneOptions {
            name: "head".to_string(),
            parent_name: Some("BODY".to_string()),
            origin: Some(Vector3::new(0.0, 1.5, 0.0)),
            end_point: Some(Vector3::new(0.0, 1.7, 0.0)),
            has_geom: Some(1),
            ..Default::default()
        })
        .add_bone(&AddBoneOptions {
            name: "Ponytail 1_1".to_string(),
            parent_name: Some("head".to_string()),
            origin: Some(Vector3::new(0.0, 1.65, -0.08)),
            end_point: Some(Vector3::new(0.0, 1.50, -0.10)),
            sphere_falloff: Some(SphereFalloff {
                center: Vector3::new(0.0, 1.65, -0.08),
                inner_radius: 0.03,
                outer_radius: 0.06,
            }),
            ..Default::default()
        })
        .add_bone(&AddBoneOptions {
            name: "Ponytail 1_2".to_string(),
            parent_name: Some("Ponytail 1_1".to_string()),
            origin: Some(Vector3::new(0.0, 1.50, -0.10)),
            end_point: Some(Vector3::new(0.0, 1.35, -0.11)),
            sphere_falloff: Some(SphereFalloff {
                center: Vector3::new(0.0, 1.50, -0.10),
                inner_radius: 0.03,
                outer_radius: 0.06,
            }),
            ..Default::default()
        });

    builder
        .add_master_dial("head", "Ponytail_Curl", "Curl (Ponytail)", -100.0, 100.0, 0.02)
        .unwrap();
    builder
        .add_slave_link("Ponytail 1_1", "xrot", "head:1", "Ponytail_Curl", 0.85)
        .unwrap();
    builder
        .add_slave_link("Ponytail 1_2", "xrot", "head:1", "Ponytail_Curl", 1.0)
        .unwrap();

    let cr2_text = builder.to_cr2_string().unwrap();
    let res = validate_cr2_str(&cr2_text);
    assert!(res.errors.is_empty(), "errors: {:?}", res.errors);
    assert!(res.valid);
}
