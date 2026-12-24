# 03. Spatial Geometry & Algorithms (Tiers 4 & 5)

## 1. Scope & Objectives

Tiers 4 and 5 represent the computational heart of ATC:
1. Core 3D polygonal geometry representations (`Mesh`, `Vertex`, `Face`, `Group`, `Diff`).
2. High-speed 3D Wavefront `.OBJ` parser and serializer.
3. Decoupled rigging skinweights data structure (`SkinWeights`) and abstract heightmaps.
4. Spatial search and deformation algorithms: Nearest Neighbor (`NN`), Incremental Nearest Neighbor (`INN`), and the multi-resolution `MeshTransformer`.
5. High-level geometry operators: vertex `Welder` and `RigidMorpher`.
6. 3D engine camera and environment abstraction (`Ogre`).

---

## 2. Tier 4: Spatial Foundations & Core Geometry (48 Files, ~4,900 LOC)

### 2.1 `crypto` (2 Files, 170 LOC)
- **C++ Source**: [crypto/xor.hpp](file:///p:/Libraries/atc/crypto/xor.hpp) / [xor.cpp](file:///p:/Libraries/atc/crypto/xor.cpp).
- **Functionality**: Multi-byte XOR cipher streaming with file buffers.
- **TypeScript Port**: Implemented using `Uint8Array` byte-level XOR transforms.

### 2.2 `alchemy/rigging` (`SkinWeights`) (2 Files, 80 LOC)
- **C++ Source**: [alchemy/rigging/skinweights.hpp](file:///p:/Libraries/atc/alchemy/rigging/skinweights.hpp) / [skinweights.cpp](file:///p:/Libraries/atc/alchemy/rigging/skinweights.cpp).
- **Functionality**:
  - Maps bones to vertex indices and influence weights ($0.0 \dots 1.0$).
  - Fast query methods: `getBoneWeights(boneName)`, `getVertexWeights(vertexIndex)`, `getVertexLocation(index)`.
  - Serializes to and from custom text/binary formats.
- **Cycle Resolution Note**: By porting `SkinWeights` here in Tier 4, `poser/nodes/figure.hpp` will have its required dependency ready in Tier 6 without needing to import the high-level `alchemy` procedural generator.

### 2.3 `alchemy/heightmap` (Interface & PointIndex) (4 Files, 120 LOC)
- **C++ Source**:
  - [alchemy/heightmap.hpp](file:///p:/Libraries/atc/alchemy/heightmap.hpp): Abstract `HeightMap` interface defining `getHeight(x, z)`.
  - [alchemy/point_index.hpp](file:///p:/Libraries/atc/alchemy/point_index.hpp) / `point_index.cpp`: 64-bit integer quadtree coordinate index (`xIndex`, `zIndex`, `push`, `pop`).
- **TypeScript Port**:
  - In C++, `INDEX_TYPE` was `unsigned __int64`. In TypeScript, use native `bigint`:
    ```typescript
    export class PointIndex {
      public x: bigint = 0n;
      public z: bigint = 0n;
      static average(a: PointIndex, b: PointIndex): PointIndex {
        const res = new PointIndex();
        res.x = (a.x + b.x) / 2n;
        res.z = (a.z + b.z) / 2n;
        return res;
      }
    }
    ```

### 2.4 `geometry` (Core Modules) (35 Files, ~3,850 LOC)
- **C++ Source Files**:
  - Mesh Structure:
    - [geometry/mesh/mesh.hpp](file:///p:/Libraries/atc/geometry/mesh/mesh.hpp) / [mesh.cpp](file:///p:/Libraries/atc/geometry/mesh/mesh.cpp)
    - [geometry/mesh/vertex.hpp](file:///p:/Libraries/atc/geometry/mesh/vertex.hpp) / [vertex.cpp](file:///p:/Libraries/atc/geometry/mesh/vertex.cpp)
    - [geometry/mesh/face.hpp](file:///p:/Libraries/atc/geometry/mesh/face.hpp) / [face.cpp](file:///p:/Libraries/atc/geometry/mesh/face.cpp)
    - [geometry/mesh/group.hpp](file:///p:/Libraries/atc/geometry/mesh/group.hpp) / [group.cpp](file:///p:/Libraries/atc/geometry/mesh/group.cpp)
  - Morph Targets & Diffs:
    - [geometry/diff.hpp](file:///p:/Libraries/atc/geometry/diff.hpp) / [diff.cpp](file:///p:/Libraries/atc/geometry/diff.cpp) (Sparse vertex displacement vectors for morphs)
  - Wavefront Format:
    - [geometry/file formats/wavefront.hpp](file:///p:/Libraries/atc/geometry/file%20formats/wavefront.hpp) / [wavefront.cpp](file:///p:/Libraries/atc/geometry/file%20formats/wavefront.cpp)
  - Geometric Primitives:
    - `objects.hpp`, `base_object.cpp`, `box.cpp`, `cylinder.cpp`, `sphere.cpp`, `plane.cpp`, `capsule.cpp`
- **Key Concepts & Data Structures**:
  - `Mesh`: Encapsulates vertex lists (`Vector3[]`), texture coordinates (`UV[]`), normals, polygon faces (triangles & quads), and named vertex/face groups.
  - `Diff`: Stores a map of `(vertexIndex -> deltaVector)`. Crucial for morph targets in Poser (`targetGeom`) and clothing deformation.
  - `Wavefront`: Parses and serializes `.OBJ` geometry with full support for groups (`g`), materials (`usemtl`), and texture coordinates (`vt`).
- **TypeScript Memory Optimization Strategy**:
  - Real-world 3D character meshes (e.g., Victoria 4, Cookie) contain 50,000+ vertices and 70,000+ faces.
  - Represent internal buffers cleanly with high-level accessors, while providing continuous `Float32Array` buffers for vertex positions `[x0, y0, z0, x1, y1, z1, ...]` and `Uint32Array` for face indices `[i0, i1, i2, ...]` to allow direct upload to Three.js `BufferGeometry` or WebGL.

---

## 3. Tier 5: Spatial Algorithms & 3D Bridges (21 Files, ~2,550 LOC)

### 3.1 `algorithms` (Spatial Search & Transformer) (11 Files, 1,843 LOC)
- **C++ Source Files**:
  - Nearest Neighbor: [algorithms/nn.hpp](file:///p:/Libraries/atc/algorithms/nn.hpp) / [nn.cpp](file:///p:/Libraries/atc/algorithms/nn.cpp)
  - Incremental Nearest Neighbor: [algorithms/inn.hpp](file:///p:/Libraries/atc/algorithms/inn.hpp) / [inn.cpp](file:///p:/Libraries/atc/algorithms/inn.cpp), `inn_queue_element.cpp`
  - Mesh Transformer: [algorithms/transformer.hpp](file:///p:/Libraries/atc/algorithms/transformer.hpp) / [transformer.cpp](file:///p:/Libraries/atc/algorithms/transformer.cpp), `mesh_transformer.cpp`
  - OpenCL Hardware Abstraction: [algorithms/opencl.hpp](file:///p:/Libraries/atc/algorithms/opencl.hpp) / [opencl.cpp](file:///p:/Libraries/atc/algorithms/opencl.cpp)
- **Key Algorithmic Concepts**:
  - `NearestNeighbor`: Uses the `KdTree` (Tier 2) to rapidly locate the closest vertex on a target mesh for any query point.
  - `IncrementalNearestNeighbor (INN)`: Uses a priority queue over the KD-tree to yield nearest neighbors in ascending distance order. Essential for mesh welding and proximity weighting.
  - `Transformer`: Calculates spatial deformation fields between a source figure and a target figure, transferring vertex displacements onto clothing meshes (the CrossDresser core).
  - `OpenCL`: Original C++ used OpenCL GPU kernels for parallel vertex deforms. In TypeScript, implement:
    1. A vectorized CPU fallback.
    2. Optional WebGPU / WebGL compute shader runner for extreme performance in web contexts.

### 3.2 `geometry/operators` (9 Files, 780 LOC)
- **C++ Source Files**:
  - [geometry/operators/welder.hpp](file:///p:/Libraries/atc/geometry/operators/welder.hpp) / [welder.cpp](file:///p:/Libraries/atc/geometry/operators/welder.cpp)
  - [geometry/operators/rigid_morpher.hpp](file:///p:/Libraries/atc/geometry/operators/rigid_morpher.hpp) / [rigid_morpher.cpp](file:///p:/Libraries/atc/geometry/operators/rigid_morpher.cpp)
  - `subdivision.hpp` / `subdivision.cpp`
- **Functionality**:
  - `Welder`: Merges coincident vertices within a distance tolerance ($\epsilon$) into single shared vertices while recalculating face indices and maintaining group boundaries. Uses `INN` and `Graph`.
  - `RigidMorpher`: Locks rigid geometry (such as buttons, zippers, buckles) from suffering non-linear stretching during clothing transfer.

### 3.3 `ogre` (Camera & Scene Abstraction) (6 Files, 401 LOC)
- **C++ Source Files**:
  - [ogre/free_camera.hpp](file:///p:/Libraries/atc/ogre/free_camera.hpp) / [free_camera.cpp](file:///p:/Libraries/atc/ogre/free_camera.cpp)
  - [ogre/environment.hpp](file:///p:/Libraries/atc/ogre/environment.hpp) / [ogre_environment.cpp](file:///p:/Libraries/atc/ogre/ogre_environment.cpp)
- **TypeScript Port**:
  - Decouple from native Ogre3D C++ headers.
  - Provide a clean TypeScript 3D Camera Controller (orbit, pan, zoom, pitch, yaw) compatible with Three.js camera standards.

---

## 4. Verification & Testing Checklist for Tier 4 & 5

- [ ] `Wavefront`: Load `_test/ATC Tests/Geometry/_files/` test OBJ files. Verify vertex count, normal count, face count, and group names match C++ parser output.
- [ ] `Wavefront`: Export mesh to OBJ; reload and assert geometric equivalence.
- [ ] `Diff`: Create sparse morph diff; apply to base mesh; verify target vertices match expected positions.
- [ ] `NearestNeighbor`: Query 10,000 points against a sphere mesh; verify nearest vertex indices match exact Euclidean distance minima.
- [ ] `Welder`: Execute welding on duplicated-vertex OBJ mesh; verify vertex count is reduced by exact duplicate count while face geometry remains intact.
- [ ] `XD Transformer`: Run test pipeline using `Cookie.obj` and `Vicky 4.obj` test fixtures (from `_test/ATC Test Drivers/XD Transformer/_files/`). Compare output vertex deltas against C++ test run.
