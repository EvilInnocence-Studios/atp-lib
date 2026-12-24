use atp_geometry::Vector3;

/// A 3D point paired with a scalar influence weight.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct SpatialWeight {
    pub point: Vector3,
    pub weight: f64,
}

/// Spatial weight map with Inverse Distance Weighting (IDW) interpolation.
#[derive(Debug, Clone, PartialEq)]
pub struct WeightMap {
    weights: Vec<SpatialWeight>,
    pub num_influence_points: usize,
    pub max_distance: f64,
    pub min_distance: f64,
}

impl Default for WeightMap {
    fn default() -> Self {
        Self::new(Vec::new())
    }
}

impl WeightMap {
    pub fn new(weights: Vec<SpatialWeight>) -> Self {
        Self {
            weights,
            num_influence_points: 20,
            max_distance: 1000.0,
            min_distance: 0.0001,
        }
    }

    pub fn len(&self) -> usize {
        self.weights.len()
    }

    pub fn is_empty(&self) -> bool {
        self.weights.is_empty()
    }

    pub fn add_weight(&mut self, point: Vector3, weight: f64) {
        self.weights.push(SpatialWeight { point, weight });
    }

    pub fn reset(&mut self, weights: Vec<SpatialWeight>) {
        self.weights = weights;
    }

    pub fn clear(&mut self) {
        self.weights.clear();
    }

    /// Computes the interpolated weight at `query_point` using IDW over the closest influence points.
    pub fn get_weight(&self, query_point: &Vector3) -> f64 {
        if self.weights.is_empty() {
            return 0.0;
        }

        let mut distances: Vec<(f64, f64)> = Vec::new();
        for w in &self.weights {
            let dist = query_point.distance_to(&w.point);
            if dist < self.min_distance {
                return w.weight;
            }
            if dist <= self.max_distance {
                distances.push((w.weight, dist));
            }
        }

        if distances.is_empty() {
            let mut closest_dist = f64::INFINITY;
            let mut closest_weight = 0.0;
            for w in &self.weights {
                let d = query_point.distance_to(&w.point);
                if d < closest_dist {
                    closest_dist = d;
                    closest_weight = w.weight;
                }
            }
            return closest_weight;
        }

        distances.sort_by(|a, b| a.1.total_cmp(&b.1));
        let k = self.num_influence_points.min(distances.len());

        let mut weight_sum = 0.0;
        let mut inv_dist_sum = 0.0;

        for &(w, dist) in &distances[..k] {
            let inv_dist = 1.0 / (dist * dist);
            weight_sum += w * inv_dist;
            inv_dist_sum += inv_dist;
        }

        if inv_dist_sum > 0.0 {
            weight_sum / inv_dist_sum
        } else {
            0.0
        }
    }
}
