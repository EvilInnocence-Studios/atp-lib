use std::path::PathBuf;

use atp_geometry::{
    FaceVertex, NormalMode, Vector3, WavefrontMaterialDef, WavefrontMesh, WavefrontMtlWriter,
    WavefrontMtlWriterOptions, WavefrontReader, WavefrontWriter, WavefrontWriterOptions,
};

fn geometry_fixture(name: &str) -> PathBuf {
    PathBuf::from(env!("CARGO_MANIFEST_DIR"))
        .join("../../../!testFixtures/geometry")
        .join(name)
}

#[test]
fn mesh_construction_and_group_queries() {
    let mut mesh = WavefrontMesh::new();
    let v0 = mesh.add_vertex(0.0, 0.0, 0.0);
    let v1 = mesh.add_vertex(1.0, 0.0, 0.0);
    let v2 = mesh.add_vertex(0.0, 1.0, 0.0);
    let uv0 = mesh.add_uv(0.0, 0.0);
    let uv1 = mesh.add_uv(1.0, 0.0);
    let uv2 = mesh.add_uv(0.0, 1.0);

    mesh.add_face(
        vec![
            FaceVertex::with_uv(v0, uv0),
            FaceVertex::with_uv(v1, uv1),
            FaceVertex::with_uv(v2, uv2),
        ],
        "hair root",
        "HairMaterial",
    );

    assert_eq!(mesh.get_groups(), vec!["hair_root"]);
    assert_eq!(mesh.get_materials(), vec!["HairMaterial"]);
    assert_eq!(mesh.get_group_vertices("hair root").len(), 3);
    assert_eq!(mesh.get_group_vertex_index("hair_root", v1), Some(1));
    assert_eq!(mesh.get_true_vertex_index("hair_root", 2), Some(v2));
}

#[test]
fn calculate_normals_smooth_and_faceted() {
    let mut mesh = WavefrontMesh::new();
    let v0 = mesh.add_vertex(0.0, 0.0, 0.0);
    let v1 = mesh.add_vertex(1.0, 0.0, 0.0);
    let v2 = mesh.add_vertex(0.0, 1.0, 0.0);
    mesh.add_face(
        vec![FaceVertex::new(v0), FaceVertex::new(v1), FaceVertex::new(v2)],
        "tri",
        "default",
    );

    mesh.calculate_normals(NormalMode::Faceted);
    assert_eq!(mesh.normals.len(), 1);
    assert!(mesh.normals[0].equals(&Vector3::new(0.0, 0.0, 1.0), 1e-6));

    mesh.calculate_normals(NormalMode::Smooth);
    assert_eq!(mesh.normals.len(), 3);
    for n in &mesh.normals {
        assert!(n.equals(&Vector3::new(0.0, 0.0, 1.0), 1e-6));
    }
}

#[test]
fn wavefront_round_trip_and_negative_indices() {
    let obj_src = "\
# test\n\
v 0 0 0\n\
v 1 0 0\n\
v 0 1 0\n\
vt 0 0\n\
vt 1 0\n\
vt 0 1\n\
g hairRoot\n\
usemtl HairMat\n\
f -3/-3 -2/-2 -1/-1\n";

    let mesh = WavefrontReader::parse_str(obj_src, false);
    assert_eq!(mesh.vertices.len(), 3);
    assert_eq!(mesh.uvs.len(), 3);
    assert_eq!(mesh.faces.len(), 1);
    assert_eq!(mesh.faces[0].vertices[0].v_index, 0);
    assert_eq!(mesh.faces[0].vertices[2].t_index, Some(2));

    let written = WavefrontWriter::write_to_string(
        &mesh,
        &WavefrontWriterOptions {
            header_comment: "RoundTrip".to_string(),
            precision: 6,
            mtllib: Some("test.mtl".to_string()),
        },
    )
    .expect("write_to_string should succeed");

    assert!(written.contains("# RoundTrip\r\n"));
    assert!(written.contains("mtllib test.mtl\r\n"));
    assert!(written.contains("g hairRoot\r\n"));
    assert!(written.contains("usemtl HairMat\r\n"));
    assert!(written.contains("f 1/1 2/2 3/3\r\n"));

    let verts_only = WavefrontReader::parse_str(obj_src, true);
    assert_eq!(verts_only.vertices.len(), 3);
    assert!(verts_only.faces.is_empty());
}

#[test]
fn load_real_sphere_obj_fixture() {
    let fixture = geometry_fixture("sphere.obj");
    let mesh = WavefrontReader::load_from_file(&fixture, false).expect("sphere.obj should load");
    assert!(mesh.vertices.len() > 100);
    assert!(mesh.faces.len() > 100);
}

#[test]
fn mtl_writer_formatting() {
    let mat = WavefrontMaterialDef {
        diffuse_map: Some("hair_diffuse.png".to_string()),
        ..WavefrontMaterialDef::new("Hair_Material")
    };
    let output = WavefrontMtlWriter::write_to_string(&[mat], &WavefrontMtlWriterOptions::default())
        .expect("MTL write should succeed");

    assert!(output.contains("# Wavefront MTL Material Library\r\n"));
    assert!(output.contains("newmtl Hair_Material\r\n"));
    assert!(output.contains("Ka 0.2000 0.2000 0.2000\r\n"));
    assert!(output.contains("Kd 0.7200 0.4800 0.3200\r\n"));
    assert!(output.contains("Ks 0.4500 0.4500 0.4500\r\n"));
    assert!(output.contains("Ns 45.0000\r\n"));
    assert!(output.contains("illum 2\r\n"));
    assert!(output.contains("d 1.0000\r\n"));
    assert!(output.contains("map_Kd hair_diffuse.png\r\n"));
}
