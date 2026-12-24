use atp_geometry::{Rotation3, Vector2, Vector3};

#[test]
fn vector2_operations() {
    let mut v = Vector2::new(1.5, 2.5);
    assert_eq!(v.x(), 1.5);
    assert_eq!(v.y(), 2.5);
    v.set_x(3.0);
    v.set_y(4.0);
    assert_eq!(v.to_array(), [3.0, 4.0]);

    let added = v.add(&Vector2::new(1.0, 2.0));
    assert_eq!(added, Vector2::new(4.0, 6.0));
    assert_eq!(added.scale(0.5), Vector2::new(2.0, 3.0));
    assert!(added.equals(&Vector2::new(4.0000001, 5.9999999), 1e-6));

    let mut copy = Vector2::default();
    copy.copy_from(&added);
    assert_eq!(copy, added);
    copy.set(0.0, 0.0);
    assert_eq!(copy, Vector2::default());
}

#[test]
fn vector3_operations() {
    let a = Vector3::new(1.0, 2.0, 3.0);
    let b = Vector3::new(4.0, 5.0, 6.0);

    assert_eq!(a.add(&b), Vector3::new(5.0, 7.0, 9.0));
    assert_eq!(b.subtract(&a), Vector3::new(3.0, 3.0, 3.0));
    assert_eq!(a.multiply_scalar(2.0), Vector3::new(2.0, 4.0, 6.0));
    assert_eq!(a.divide_scalar(2.0), Vector3::new(0.5, 1.0, 1.5));
    assert_eq!(a.dot(&b), 32.0);
    assert_eq!(
        Vector3::new(1.0, 0.0, 0.0).cross(&Vector3::new(0.0, 1.0, 0.0)),
        Vector3::new(0.0, 0.0, 1.0)
    );

    let mut m = a;
    m.add_in_place(&b);
    assert_eq!(m, Vector3::new(5.0, 7.0, 9.0));
    m.subtract_in_place(&b);
    assert_eq!(m, a);
    m.multiply_scalar_in_place(3.0);
    assert_eq!(m, Vector3::new(3.0, 6.0, 9.0));

    let unit = Vector3::new(0.0, 3.0, 4.0).normalize();
    assert!((unit.length() - 1.0).abs() < 1e-12);
    assert_eq!(Vector3::default().normalize(), Vector3::default());

    let mut n = Vector3::new(0.0, 3.0, 4.0);
    n.normalize_in_place();
    assert!((n.length() - 1.0).abs() < 1e-12);

    assert!((a.distance_to(&b) - 27.0_f64.sqrt()).abs() < 1e-12);
    assert_eq!(Vector3::from_array(&[7.0, 8.0, 9.0]), Vector3::new(7.0, 8.0, 9.0));
}

#[test]
fn rotation3_operations() {
    let mut r = Rotation3::new(10.0, 20.0, 30.0);
    assert_eq!(r.to_array(), [10.0, 20.0, 30.0]);
    r.set(1.0, 2.0, 3.0);
    assert_eq!(r.to_array(), [1.0, 2.0, 3.0]);

    let mut r2 = Rotation3::default();
    r2.copy_from(&r);
    assert_eq!(r2, r);
}
