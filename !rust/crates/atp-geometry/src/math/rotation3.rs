/// 3D Euler rotation angles in degrees `(xrot, yrot, zrot)`.
#[derive(Debug, Clone, Copy, PartialEq, Default)]
pub struct Rotation3 {
    pub xrot: f64,
    pub yrot: f64,
    pub zrot: f64,
}

impl Rotation3 {
    pub fn new(xrot: f64, yrot: f64, zrot: f64) -> Self {
        Self { xrot, yrot, zrot }
    }

    pub fn set(&mut self, xrot: f64, yrot: f64, zrot: f64) -> &mut Self {
        self.xrot = xrot;
        self.yrot = yrot;
        self.zrot = zrot;
        self
    }

    pub fn copy_from(&mut self, other: &Rotation3) -> &mut Self {
        self.xrot = other.xrot;
        self.yrot = other.yrot;
        self.zrot = other.zrot;
        self
    }

    pub fn to_array(&self) -> [f64; 3] {
        [self.xrot, self.yrot, self.zrot]
    }
}
