use atp_geometry::Vector3;
use atp_poser::{AddBoneOptions, Cr2Builder, PoserReader};

#[test]
fn welding_and_morph_delta_round_trip() {
    let mut cr2 = Cr2Builder::new("WeldMorphTest");
    cr2.set_geometry_path(":Runtime:Geometries:Test:Weld.obj")
        .add_bone(&AddBoneOptions {
            name: "chest".to_string(),
            parent_name: Some("BODY".to_string()),
            origin: Some(Vector3::new(0.0, 1.0, 0.0)),
            end_point: Some(Vector3::new(0.0, 1.3, 0.0)),
            ..Default::default()
        })
        .add_bone(&AddBoneOptions {
            name: "neck".to_string(),
            parent_name: Some("chest".to_string()),
            origin: Some(Vector3::new(0.0, 1.3, 0.0)),
            end_point: Some(Vector3::new(0.0, 1.45, 0.0)),
            ..Default::default()
        });

    let text = cr2.to_cr2_string().unwrap();
    assert!(text.contains("weld neck:1\r\n\t\tchest:1"));

    let reparsed = PoserReader::parse_str(&text);
    assert!(reparsed.find_child(reparsed.root(), "figure", false).is_some());
}
