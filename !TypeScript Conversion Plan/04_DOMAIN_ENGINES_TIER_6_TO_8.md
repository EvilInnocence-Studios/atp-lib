# 04. Domain Engines (Tiers 6, 7 & 8)

## 1. Scope & Objectives

Tiers 6, 7, and 8 contain the high-level application engines that make ATC unique:
1. **The Poser Object Model & CR2/PP2 Engine**: Full hierarchical parser, bone trees, actors, figures, morph channels (`targetGeom`), joint constraints, and clothing transfer.
2. **CrossDresser Automation Pipeline**: Automated clothing fitting across distinct character topologies.
3. **SPH Fluid Simulation Engine**: Smoothed Particle Hydrodynamics physics solver.
4. **Alchemy L-Systems & Procedural Landscape Generator**: Grammars, production rules, Poser prop/bone synthesizers, and adaptive terrain heightmaps.
5. **Graphics & AWE Virtual Machine**: Stack-based procedural bytecode VM, Perlin noise synthesis, and 2D UV texture flattening.
6. **Platform Integration Bridges**: Qt UI logger adapters, Win32 shell context menus, and Kinect skeleton tracking.

---

## 2. Tier 6: Poser Engine, Rigging & Simulation (83 Files, ~10,270 LOC)

### 2.1 `poser` (58 Files, 9,027 LOC) — Largest Codebase Component
- **C++ Source Files**:
  - Format Parsers: [poser/cr2.hpp](file:///p:/Libraries/atc/poser/cr2.hpp) / [cr2.cpp](file:///p:/Libraries/atc/poser/cr2.cpp)
  - Core Hierarchical Tree: [poser/node.hpp](file:///p:/Libraries/atc/poser/node.hpp) / [node.cpp](file:///p:/Libraries/atc/poser/node.cpp)
  - Specialized AST Nodes:
    - [poser/nodes/root.hpp](file:///p:/Libraries/atc/poser/nodes/root.hpp) / `root.cpp`
    - [poser/nodes/actor.hpp](file:///p:/Libraries/atc/poser/nodes/actor.hpp) / `actor.cpp` (Individual body parts / bones)
    - [poser/nodes/figure.hpp](file:///p:/Libraries/atc/poser/nodes/figure.hpp) / `figure.cpp` (Skeleton tree, bone links, skinweights)
    - [poser/nodes/channels.hpp](file:///p:/Libraries/atc/poser/nodes/channels.hpp) / `channels.cpp` (Rotate, translate, scale, morph dials)
    - [poser/nodes/targetgeom.hpp](file:///p:/Libraries/atc/poser/nodes/targetgeom.hpp) / `targetgeom.cpp` (Morph targets: sparse vertex deltas)
    - [poser/nodes/geomcustom.hpp](file:///p:/Libraries/atc/poser/nodes/geomcustom.hpp) / `geomcustom.cpp` (Embedded OBJ geometry blocks)
    - [poser/nodes/joint.hpp](file:///p:/Libraries/atc/poser/nodes/joint.hpp) / `joint.cpp` (Joint limits, twists, centers, orientations)
    - `prop.hpp`/`.cpp`, `groups.hpp`/`.cpp`, `material.hpp`/`.cpp`, `vector.hpp`/`.cpp`
  - CrossDresser Poser Integration:
    - `crossdresser/figure_info.hpp`/`.cpp`, `figure_list.hpp`/`.cpp`, `figure_selector.hpp`/`.cpp`, `morpher.hpp`/`.cpp`, `regrouper.hpp`/`.cpp`
  - Utilities: [poser/poser_utility.hpp](file:///p:/Libraries/atc/poser/poser_utility.hpp) / `poser_utility.cpp`
- **Architecture & Porting Strategy**:
  - **Lexer/Parser**: Poser files (`.cr2`, `.pp2`, `.pz3`) use a proprietary brace-delimited format with nested blocks and unquoted strings.
  - Implement a fast tokenizer and recursive AST parser in TypeScript:
    ```typescript
    export class PoserNode {
      public name: string;
      public type: string;
      public children: PoserNode[] = [];
      public properties: Map<string, string | number | boolean> = new Map();
      public parent: PoserNode | null = null;
      
      findChild(type: string, name?: string): PoserNode | null;
      findChildren(type: string): PoserNode[];
      save(writer: TextWriter, depth: number = 0): void;
    }
    ```
  - `FigureNode`: Uses `SkinWeights` (Tier 4) to maintain bone weighting and welding links across body actors.
  - `TargetGeomNode`: Uses `Geometry::Diff` (Tier 4) to manipulate morph dials and delta vertices.

### 2.2 `crossdresser` (2 Files, 132 LOC)
- **C++ Source**: [crossdresser/figure.hpp](file:///p:/Libraries/atc/crossdresser/figure.hpp) / [figure.cpp](file:///p:/Libraries/atc/crossdresser/figure.cpp).
- **Functionality**: Ties together `MeshTransformer`, `Poser::FigureNode`, and `Welder` to transfer clothing items from source figures (e.g. Vicky 4) to target figures.

### 2.3 `physics` (SPH Fluid Simulation) (6 Files, 401 LOC)
- **C++ Source**:
  - [physics/point_mass.hpp](file:///p:/Libraries/atc/physics/point_mass.hpp) / [point_mass.cpp](file:///p:/Libraries/atc/physics/point_mass.cpp)
  - [physics/sph.hpp](file:///p:/Libraries/atc/physics/sph.hpp) / [sph.cpp](file:///p:/Libraries/atc/physics/sph.cpp)
  - [physics/fluid.hpp](file:///p:/Libraries/atc/physics/fluid.hpp) / [fluid.cpp](file:///p:/Libraries/atc/physics/fluid.cpp)
- **Functionality**: Smoothed Particle Hydrodynamics (SPH) fluid simulation. Computes density, pressure, viscosity, and surface tension over particle neighbor lists using the `NearestNeighbor` KD-tree search (Tier 5).
- **TypeScript Port**: Use continuous `Float32Array` buffers for particle positions and velocities to maintain 60 FPS in web/node runs.

### 2.4 `qt` (UI & Logger Adapters) (17 Files, 711 LOC)
- **C++ Source Files**:
  - `logger.hpp`, `signal_logger.hpp`/`.cpp`, `splash_logger.hpp`/`.cpp`, `status_bar_logger.hpp`/`.cpp`, `text_edit_logger.hpp`/`.cpp`
  - `simple_thread.hpp`/`.cpp`, `gradient.hpp`/`.cpp`, `ogre/widget.hpp`, `ogre/ogre_widget.cpp`
- **TypeScript Port**:
  - In C++, these classes bound ATC logging to Qt GUI widgets.
  - In TypeScript, implement an `ObservableLogSink` emitting events (`on('log', (msg, level) => ...)`), which can bind cleanly to web UI elements, terminal dashboards, or Electron windows.

---

## 3. Tier 7: Procedural Generation Systems (82 Files, ~6,500 LOC)

### 3.1 `alchemy` (Procedural L-Systems & Terrain)
- **C++ Source Files**:
  - Core L-Systems:
    - [alchemy/lsystem/abstract_node.hpp](file:///p:/Libraries/atc/alchemy/lsystem/abstract_node.hpp), `atom.hpp`, `environment.hpp`, `property.hpp`, `registry.hpp`, `rule.hpp`
  - Procedural Generators:
    - Poser Prop Generator: `lsystem/generator/lsys_gen_poser_prop.cpp`, `poser_prop.hpp`
    - Poser Bone Generator: `lsystem/generator/lsys_gen_poser_bone.cpp`, `poser_bone.hpp`
    - Landscape Generator: `lsystem/generator/geometry/lsys_gen_landscape.cpp`
  - Finalizers, Processors & Initializers:
    - `lsystem/finalizer/lsys_fin_poser_prop.cpp`, `lsys_branch_init.cpp`, etc.
  - Terrain & Landscapes:
    - [alchemy/adaptive_landscape.hpp](file:///p:/Libraries/atc/alchemy/adaptive_landscape.hpp)/`.cpp`, `infinite_landscape.hpp`/`.cpp`, `lisp_heightmap.hpp`/`.cpp`, `alchemy_heightmap.cpp`
- **Key Concepts**:
  - **L-System (Lindenmayer System)**: Context-free and context-sensitive string rewriting grammar used for procedural vegetation, trees, fractal architecture, and Poser skeletal props.
  - **Adaptive Landscape**: Quadtree-based Level of Detail (LOD) terrain mesh generator sampling from procedural heightmaps.
- **TypeScript Port Design**:
  - Fully ported to TypeScript classes maintaining exact rule-matching semantics.
  - Lisp heightmap queries delegate to the `LispEnvironment` (Tier 2).

---

## 4. Tier 8: Graphics Synthesis & Hardware Platforms (56 Files, ~5,450 LOC)

### 4.1 `graphics` (41 Files, 4,498 LOC)
- **C++ Source Files**:
  - Procedural AWE Virtual Machine:
    - `procedural/awe/vm.hpp`/`.cpp`, `function.hpp`/`.cpp`, `value.hpp`/`.cpp`, `heightmap.hpp`, `adaptive_heightmap.hpp`/`.cpp`, `awe_heightmap.cpp`
  - Procedural Noise:
    - `procedural/perlin_noise.hpp`/`.cpp`, `procedural/composite_noise.hpp`/`.cpp`
  - 2D UV Texture Flattening:
    - [graphics/2d/flatter.hpp](file:///p:/Libraries/atc/graphics/2d/flatter.hpp) / `flatter.cpp`
- **Functionality**:
  - `AWE Virtual Machine`: Custom stack machine and bytecode interpreter for synthesizing procedural textures, displacement maps, and 3D terrain heights on the fly.
  - `PerlinNoise`: Coherent multi-octave 2D/3D gradient noise.
  - `Flatter`: Conformal geometric mapping that unwraps 3D surface meshes onto 2D UV texture planes.

### 4.2 `windows` (15 Files, 957 LOC)
- **C++ Source Files**:
  - Shell Integration: [windows/context_menu/base.hpp](file:///p:/Libraries/atc/windows/context_menu/base.hpp)/`.cpp`, `command.hpp`/`.cpp`, `sub_menu.hpp`/`.cpp`
  - Kinect Sensor: [windows/kinect/sensor.hpp](file:///p:/Libraries/atc/windows/kinect/sensor.hpp)/`.cpp`, `skeleton.hpp`/`.cpp`
- **TypeScript Port**:
  - Define clear platform abstraction interfaces (`IShellContextMenu`, `IKinectSensor`).
  - Provide mock implementations for browser/test environments.
  - For Node.js/Electron on Windows, provide optional native bindings via `koffi` or WebHID/WebUSB in modern browsers.

---

## 5. Verification & Testing Checklist for Tier 6, 7 & 8

- [ ] `Poser Parser`: Parse `_test/ATC Tests/Poser/_files/source.cr2` (3.3 MB). Verify that the entire AST parses without error and matches expected actor/figure hierarchy.
- [ ] `Poser Round-Trip`: Serialize AST back to `.cr2`. Compare generated syntax against `target.cr2` and `target2.cr2`.
- [ ] `Fluid Sim`: Run 50 frames of SPH simulation with 1,000 particles; verify mass conservation and non-diverging particle velocities.
- [ ] `L-System`: Execute procedural tree grammar rule for 4 iterations; verify generated branch node count.
- [ ] `AWE VM`: Execute procedural heightmap bytecode program; verify generated heights match C++ reference values.
- [ ] `PerlinNoise`: Sample noise over a $256 \times 256$ grid; verify outputs are strictly bounded in $[-1.0, 1.0]$.
