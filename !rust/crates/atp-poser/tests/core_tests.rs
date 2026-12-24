use atp_poser::{NodeList, PoserPathResolver, PoserTree, PoserWriter};

#[test]
fn poser_tree_depth_and_hierarchy() {
    let mut tree = PoserTree::new();
    let root = tree.root();
    assert_eq!(tree.depth(root), 0);

    let level1 = tree.add_child(root, "level1");
    assert_eq!(tree.depth(level1), 1);

    let level2 = tree.add_child(level1, "level2");
    assert_eq!(tree.depth(level2), 2);
    assert_eq!(tree.root_of(level2), root);
}

#[test]
fn poser_tree_add_if_not_exists_and_delete() {
    let mut tree = PoserTree::new();
    let root = tree.root();
    let c0 = tree.add_child(root, "actor head:1");
    let dup = tree.add_child_if_not_exists(root, "actor head:1");
    assert_eq!(dup, c0);

    let c1 = tree.add_child(root, "c1");
    assert_eq!(tree.sub_node_count(root), 2);
    assert_eq!(tree.sub_node_by_index(root, 1), Some(c1));
    assert_eq!(tree.sub_node_by_index(root, 10), None);
    assert_eq!(tree.delete_sub_node_by_name(root, "nonexistent"), None);

    assert_eq!(tree.delete_sub_node_by_index(root, 0), Some(c0));
    assert_eq!(tree.sub_node_count(root), 1);
    assert_eq!(tree.delete_sub_node_by_index(root, 0), Some(c1));
    assert_eq!(tree.sub_node_count(root), 0);
    assert!(!tree.get(root).unwrap().has_children_block);
}

#[test]
fn poser_tree_find_path() {
    let mut tree = PoserTree::new();
    let root = tree.root();
    let fig = tree.add_child(root, "figure");
    let ch = tree.add_child(fig, "channels");
    let rot = tree.add_child(ch, "rotateY yrot");

    assert_eq!(tree.find_path(root, "figure/channels/rotateY"), Some(rot));
    assert_eq!(tree.find_path(root, "figure:channels:rotateY"), Some(rot));
    assert_eq!(tree.find_path(root, "figure/missing/rotateY"), None);
}

#[test]
fn node_list_operations_and_remove() {
    let mut tree = PoserTree::new();
    let root = tree.root();
    let a1 = tree.add_child(root, "actor a1:1");
    let a2 = tree.add_child(root, "actor a2:1");

    let mut list = NodeList::from_nodes([a1, a2, a1]);
    assert_eq!(list.len(), 2);
    assert_eq!(list.first(), Some(a1));

    let sub = list.add_sub_node(&mut tree, "channels");
    assert_eq!(sub.len(), 2);
    assert!(list.find(&tree, "channels", false).is_some());
    assert_eq!(list.find_all(&tree, "channels", false).len(), 2);

    list.remove(&mut tree);
    assert!(list.is_empty());
    assert_eq!(tree.sub_node_count(root), 0);
}

#[test]
fn path_resolver_and_writer() {
    let win_path = r"P:\Poser\Runtime\Geometries\Hair\MyHair.obj";
    assert!(PoserPathResolver::in_runtime(win_path));
    assert_eq!(
        PoserPathResolver::to_poser_relative_path(win_path),
        ":Runtime:Geometries:Hair:MyHair.obj"
    );
    let disk = PoserPathResolver::to_disk_path(":Runtime:Geometries:Hair:MyHair.obj", "P:/Poser");
    assert_eq!(
        disk.to_string_lossy().replace('\\', "/"),
        "P:/Poser/Runtime/Geometries/Hair/MyHair.obj"
    );

    let mut tree = PoserTree::new();
    let v = tree.add_child(tree.root(), "version");
    tree.add_property(v, "number 4.01");
    let out = PoserWriter::write_to_string(&tree).unwrap();
    assert!(out.contains("{\r\n\tversion\r\n\t{\r\n\t\tnumber 4.01\r\n\t}\r\n}\r\n"));
}
