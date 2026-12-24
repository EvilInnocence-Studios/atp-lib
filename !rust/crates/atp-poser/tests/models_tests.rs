use std::collections::BTreeMap;

use atp_geometry::Vector3;
use atp_poser::{
    ActorNode, ChannelsNode, FigureNode, GeomCustomNode, GroupsNode, JointChannelType, JointNode,
    JointNodeOptions, MaterialNode, PoserTree, PoserWriter, PropNode, RootNode, SpatialWeight,
    TargetGeomNode, VectorNode, WeightMap, WeightMapNode,
};

#[test]
fn vector_geomcustom_and_targetgeom_nodes() {
    let mut tree = PoserTree::new();
    let root = tree.root();

    let vec_node = VectorNode::create(&mut tree, root, "origin", Vector3::new(1.0, 2.0, 3.0));
    assert_eq!(vec_node.get_vector(&tree), Vector3::new(1.0, 2.0, 3.0));
    vec_node.set_vector(&mut tree, "origin", Vector3::new(4.0, 5.0, 6.0));
    assert_eq!(vec_node.get_vector(&tree), Vector3::new(4.0, 5.0, 6.0));

    let gc = GeomCustomNode::create(&mut tree, root, ":Runtime:Geometries:Test.obj");
    assert_eq!(gc.get_obj_path(&tree), ":Runtime:Geometries:Test.obj");

    let mut tg = TargetGeomNode::create(&mut tree, root, "Smile");
    let mut deltas = BTreeMap::new();
    deltas.insert(0, Vector3::new(0.1, 0.2, 0.3));
    deltas.insert(5, Vector3::new(-0.1, 0.0, 0.5));
    tg.set_deltas(&mut tree, &deltas, Some(100));
    assert_eq!(tg.get_numb_deltas(&tree), 100);
    assert_eq!(tg.deltas.len(), 2);
}

#[test]
fn material_node_maps_and_shader_tree() {
    let mut tree = PoserTree::new();
    let root = tree.root();
    let mut mat = MaterialNode::create(&mut tree, root, "HairMat");

    mat.set_diffuse_color(&mut tree, 0.8, 0.4, 0.2, 1.0)
        .set_texture_map(&mut tree, ":Runtime:Textures:hair.png")
        .set_transparency_map(&mut tree, ":Runtime:Textures:trans.png", 1.0, 0.0, 0.6)
        .set_bump_map(&mut tree, ":Runtime:Textures:bump.png", 0.5)
        .set_specular_map(&mut tree, ":Runtime:Textures:spec.png");

    assert_eq!(
        mat.get_texture_map(&tree).as_deref(),
        Some(":Runtime:Textures:hair.png")
    );
    assert_eq!(
        mat.get_transparency_map(&tree).as_deref(),
        Some(":Runtime:Textures:trans.png")
    );
    assert_eq!(
        mat.get_bump_map(&tree).as_deref(),
        Some(":Runtime:Textures:bump.png")
    );
    assert_eq!(
        mat.get_specular_map(&tree).as_deref(),
        Some(":Runtime:Textures:spec.png")
    );

    let out = PoserWriter::write_to_string(&tree).unwrap();
    assert!(out.contains("shaderTree"));
    assert!(out.contains(r#"node "poser" "PoserSurface""#));
    assert!(out.contains(r#"node "image_map" "Specular_Map""#));
}

#[test]
fn groups_and_weightmap_nodes() {
    let mut tree = PoserTree::new();
    let root = tree.root();
    let mut groups = GroupsNode::create(&mut tree, root, "groups");
    {
        let sub = groups.group_mut(&mut tree, "Transform", true).unwrap();
        sub.parameter(&mut tree, "xrot", true);
        sub.parameter(&mut tree, "yrot", true);
    }
    assert!(groups.has_group("Transform"));
    assert_eq!(groups.get_group_names(), &["Transform"]);

    let mut wm_node = WeightMapNode::create(&mut tree, root, "bulge_RightArm_zrot");
    assert_eq!(wm_node.map_id, "bulge_rArm_zrot");
    wm_node.set_num_verts(10).set_weight(2, 0.75).set_weight(5, 0.25);
    wm_node.sync_to_nodes(&mut tree);

    let mut wm_parsed = WeightMapNode::create(&mut tree, root, "bulge_rArm_zrot");
    wm_parsed.id = wm_node.id;
    wm_parsed.sync_from_nodes(&tree);
    assert_eq!(wm_parsed.num_verts, 10);
    assert_eq!(wm_parsed.get_weight(2), 0.75);

    let mut spatial = WeightMap::new(vec![
        SpatialWeight {
            point: Vector3::new(0.0, 0.0, 0.0),
            weight: 1.0,
        },
        SpatialWeight {
            point: Vector3::new(10.0, 0.0, 0.0),
            weight: 0.0,
        },
    ]);
    assert_eq!(spatial.get_weight(&Vector3::new(0.0, 0.0, 0.0)), 1.0);
    let mid = spatial.get_weight(&Vector3::new(5.0, 0.0, 0.0));
    assert!((mid - 0.5).abs() < 1e-6);
    spatial.clear();
    assert!(spatial.is_empty());
}

#[test]
fn joint_channels_prop_actor_figure_and_root() {
    let mut root = RootNode::new();
    root.set_version("4.01")
        .set_geometry_path(":Runtime:Geometries:Test:Fig.obj");
    let head_idx = root.add_actor("head");
    let neck_idx = root.add_actor("neck");
    let _ = (head_idx, neck_idx);
    root.link_bone_hierarchy("head", "neck");
    root.add_material("Skin");
    root.add_prop("Hat");

    let text = PoserWriter::write_to_string(&root.tree).unwrap();
    assert!(text.contains("actor BODY:1"));
    assert!(text.contains("actor head:1"));
    assert!(text.contains("actor neck:1"));
    assert!(text.contains("prop Hat"));
    assert!(text.contains("material Skin"));
    assert!(text.contains("setGeomHandlerOffset 0 0 0"));

    // Verify JointNode, PropNode, FigureNode, ChannelsNode, ActorNode APIs directly
    let mut tree = PoserTree::new();
    let r = tree.root();
    let jn = JointNode::create(
        &mut tree,
        r,
        JointChannelType::RotateX,
        "xrot",
        0.0,
        -90.0,
        90.0,
        &JointNodeOptions::default(),
    );
    jn.set_init_value(&mut tree, 15.0);
    jn.set_limits(&mut tree, -45.0, 45.0, Some(true));
    jn.add_erc(&mut tree, "head:1", "Curl", 0.5, "Figure");

    let prop = PropNode::create(&mut tree, r, "Sword");
    prop.set_obj_path(&mut tree, ":Runtime:Geometries:Props:Sword.obj");
    assert_eq!(
        prop.geom_custom.as_ref().unwrap().get_obj_path(&tree),
        ":Runtime:Geometries:Props:Sword.obj"
    );

    let fig = FigureNode::create(&mut tree, r, "TestFig", 1);
    fig.add_child_node(&mut tree, "head", "BODY");
    assert_eq!(fig.get_children_links(&tree).len(), 1);

    let ch = ChannelsNode::create(&mut tree, r);
    assert!(ch.get_rotation_order(&tree).is_none());

    let actor = ActorNode::create(&mut tree, r, "hair 1", 1);
    assert_eq!(actor.actor_name, "hair_1");
}
