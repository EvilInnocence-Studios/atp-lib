use std::ops::{Add, Mul};

/// 2D texture / UV coordinate `(u, v)`.
#[derive(Debug, Clone, Copy, PartialEq, Default)]
pub struct Vector2 {
    pub u: f64,
    pub v: f64,
}

impl Vector2 {
    pub fn new(u: f64, v: f64) -> Self {
        Self { u, v }
    }

    pub fn x(&self) -> f64 {
        self.u
    }

    pub fn set_x(&mut self, val: f64) {
        self.u = val;
    }

    pub fn y(&self) -> f64 {
        self.v
    }

    pub fn set_y(&mut self, val: f64) {
        self.v = val;
    }

    pub fn set(&mut self, u: f64, v: f64) -> &mut Self {
        self.u = u;
        self.v = v;
        self
    }

    pub fn copy_from(&mut self, other: &Vector2) -> &mut Self {
        self.u = other.u;
        self.v = other.v;
        self
    }

    pub fn add(&self, other: &Vector2) -> Vector2 {
        Vector2::new(self.u + other.u, self.v + other.v)
    }

    pub fn scale(&self, factor: f64) -> Vector2 {
        Vector2::new(self.u * factor, self.v * factor)
    }

    pub fn equals(&self, other: &Vector2, epsilon: f64) -> bool {
        (self.u - other.u).abs() <= epsilon && (self.v - other.v).abs() <= epsilon
    }

    pub fn to_array(&self) -> [f64; 2] {
        [self.u, self.v]
    }
}

impl Add for Vector2 {
    type Output = Vector2;

    fn add(self, rhs: Vector2) -> Vector2 {
        Vector2::new(self.u + rhs.u, self.v + rhs.v)
    }
}

impl Mul<f64> for Vector2 {
    type Output = Vector2;

    fn mul(self, rhs: f64) -> Vector2 {
        Vector2::new(self.u * rhs, self.v * rhs)
    }
}
