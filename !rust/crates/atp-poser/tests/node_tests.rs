use std::path::PathBuf;

use atp_poser::{PoserReader, PoserTree, PoserWriter};

fn poser_fixture(name: &str) -> PathBuf {
    PathBuf::from(env!("CARGO_MANIFEST_DIR"))
        .join("../../../!testFixtures/poser")
        .join(name)
}

#[test]
fn parse_and_serialize_round_trip_snippet() {
    let snippet = "{\r\n\tversion\r\n\t{\r\n\t\tnumber 4.01\r\n\t}\r\n\tactor head:1\r\n\t{\r\n\t\tstorageOffset 0 1.5 0\r\n\t}\r\n}\r\n";
    let parsed = PoserReader::parse_str(snippet);
    let root = parsed.root();
    assert_eq!(parsed.sub_node_count(root), 2);

    let ver = parsed.find_child(root, "version", false).unwrap();
    assert_eq!(
        parsed.get(parsed.sub_nodes(ver)[0]).unwrap().name,
        "number 4.01"
    );

    let re_serialized = PoserWriter::write_to_string(&parsed).unwrap();
    assert_eq!(re_serialized, snippet);
}

#[test]
fn parse_real_3mb_source_cr2_and_round_trip() {
    let fixture = poser_fixture("source.cr2");
    let tree1: PoserTree = PoserReader::load_from_file(&fixture).expect("source.cr2 should load");
    let root = tree1.root();
    assert!(tree1.sub_node_count(root) > 0);
    assert!(tree1.find_child(root, "version", false).is_some());
    assert!(tree1.find_children(root, "actor", false).len() > 10);
    assert!(tree1.find_child(root, "figure", false).is_some());

    let out1 = PoserWriter::write_to_string(&tree1).expect("write 1 should succeed");
    let tree2 = PoserReader::parse_str(&out1);
    let out2 = PoserWriter::write_to_string(&tree2).expect("write 2 should succeed");
    assert_eq!(out1, out2);
}
