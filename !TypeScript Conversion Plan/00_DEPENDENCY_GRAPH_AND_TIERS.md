# 00. Dependency Graph & Topological Conversion Tiers

## 1. Overview & Topological Ordering Principles

When migrating a large C++ library to TypeScript, converting modules in an arbitrary or top-down order leads to incomplete types, placeholder "any" types, cascading refactors, and blocked testing.

The conversion of ATC must follow a strict **topological ordering**:
$$\text{Module } B \text{ is converted before Module } A \iff A \text{ depends on } B$$

By resolving all lower-level dependencies first:
1. Every converted class will have 100% concrete, fully typed dependencies without temporary mocks or `any` casts.
2. Full unit test suites can be executed immediately upon completion of each module.
3. Edge cases and algorithmic discrepancies (e.g. floating-point rounding, coordinate transformations) are caught at the lowest level before they propagate into high-level procedural systems.

---

## 2. Global Module Dependency Matrix

The table below lists all 28 modules in ATC, their size, their internal ATC dependencies, external C++ library dependencies, and their computed conversion tier:

| Module | Files | Lines | Internal Dependencies | External C++ Dependencies | Conversion Tier |
| :--- | :---: | :---: | :--- | :--- | :---: |
| **`utility`** | 1 | 44 | *(None)* | `<utility>` | **Tier 0** |
| **`string` (core)** | 10 | 933 | `atc.hpp` (macros) | STL `<vector>`, `<string>`, `<iostream>`, `<sstream>` | **Tier 0** |
| **`evolution`** | 2 | 78 | *(None)* | STL `<vector>`, `<algorithm>` | **Tier 0** |
| **`abstract`** | 4 | 94 | `string` | STL `<iostream>`, `<fstream>` | **Tier 1** |
| **`math`** | 21 | 2,495 | `string`, `atc.hpp` | STL `<vector>`, `<cmath>`, `boost::serialization` | **Tier 1** |
| **`containers`** | 9 | 1,862 | `string`, `atc.hpp` | STL `<vector>`, `<map>`, `<queue>`, `<stack>`, `boost` | **Tier 1** |
| **`ai`** | 8 | 340 | `string`, `atc.hpp` | STL `<vector>`, `<map>`, `<set>`, `<cassert>` | **Tier 1** |
| **`concurrency`**| 5 | 250 | `string` | `boost::thread`, `omp.h` | **Tier 1** |
| **`input`** | 4 | 148 | `string` | `boost::program_options`, STL `<iostream>` | **Tier 1** |
| **`profiling`** | 2 | 139 | `string`, `atc.hpp` | `boost::posix_time`, STL `<iostream>` | **Tier 1** |
| **`data structures`**| 6 | 619 | `math`, `utility` | `boost::shared_ptr`, STL `<vector>`, `<queue>` | **Tier 2** |
| **`lisp`** | 11 | 493 | `string`, `math` | STL `<vector>`, `<map>`, `<queue>`, `boost` | **Tier 2** |
| **`logging`** | 12 | 450 | `string`, `concurrency` | STL `<memory>`, `<iostream>`, `<fstream>`, `omp.h` | **Tier 2** |
| **`file`** | 11 | 1,372 | `string`, `math`, `concurrency`, `logging` | `boost::filesystem`, `boost::serialization`, `io.h` | **Tier 3** |
| **`string/template`**| 2 | 33 | `file` (loads `TextFile`) | STL `<map>`, `<string>` | **Tier 3** |
| **`network`** | 6 | 213 | `string`, `concurrency`, `logging` | `boost::asio` | **Tier 3** |
| **`crypto`** | 2 | 170 | `file`, `math`, `string` | `boost::dynamic_bitset` | **Tier 4** |
| **`alchemy/rigging`**| 2 | 80 | `math`, `string` (isolated) | STL `<map>`, `<vector>`, `<string>` | **Tier 4** |
| **`alchemy/heightmap`**| 4 | 120 | `math` (interface & `point_index`) | STL `<limits>`, `<cstdint>` | **Tier 4** |
| **`geometry` (core)**| 35 | 3,850 | `math`, `string`, `file`, `logging`, `concurrency` | `boost::archive`, STL `<vector>`, `<map>`, `<fstream>`| **Tier 4** |
| **`algorithms`** | 11 | 1,843 | `geometry` (core), `data structures`, `math` | OpenCL, STL `<queue>`, `<vector>`, `boost` | **Tier 5** |
| **`geometry/operators`**| 9 | 780 | `algorithms`, `geometry` (core) | STL `<map>`, `<vector>`, `boost` | **Tier 5** |
| **`ogre`** | 6 | 401 | `geometry`, `math`, `file`, `string` | Ogre3D engine camera & environment | **Tier 5** |
| **`poser`** | 58 | 9,027 | `geometry`, `alchemy/rigging`, `algorithms`, `file` | `boost::archive`, `boost::filesystem`, STL | **Tier 6** |
| **`crossdresser`**| 2 | 132 | `geometry`, `algorithms`, `poser` | STL `<string>`, `<map>` | **Tier 6** |
| **`physics`** | 6 | 401 | `math`, `algorithms`, `concurrency` | STL `<vector>`, `boost` | **Tier 6** |
| **`qt`** | 17 | 711 | `logging`, `file`, `ogre`, `string` | QtGui, QWidget, QThread, QSplashScreen | **Tier 6** |
| **`alchemy` (L-sys)**| 78 | 6,396 | `poser`, `geometry`, `algorithms`, `lisp`, `file` | STL `<map>`, `<vector>`, `boost` | **Tier 7** |
| **`graphics`** | 41 | 4,498 | `alchemy`, `geometry`, `lisp`, `math` | STL `<vector>`, `<map>`, `boost` | **Tier 8** |
| **`windows`** | 15 | 957 | `alchemy`, `containers`, `concurrency`, `math` | Win32 Shell API, MS Kinect `NuiApi.h` | **Tier 8** |

---

## 3. Dissecting & Resolving Codebase Cycles

In the original C++ codebase, `#include` statements created 5 apparent cycles between directories. In TypeScript, circular imports cause runtime `undefined` bindings and bundling errors. Our code audit identified the exact boundary files and provides clean architectural resolutions:

### Cycle 1: `string` $\leftrightarrow$ `file`
- **Cause**: [string/template.hpp](file:///p:/Libraries/atc/string/template.hpp) includes [file/text_file.hpp](file:///p:/Libraries/atc/file/text_file.hpp), but [file/text_file.cpp](file:///p:/Libraries/atc/file/text_file.cpp) and [file/dir_info.cpp](file:///p:/Libraries/atc/file/dir_info.cpp) include [string/utility.hpp](file:///p:/Libraries/atc/string/utility.hpp).
- **Resolution**:
  - The core of `string` (`string_utility`, `file_name`, `md5`, `validation`) has **0 internal dependencies** and is converted in **Tier 0**.
  - `string/template` is a high-level template renderer. It is detached and converted in **Tier 3** alongside `file`, where it consumes `TextFile`.

### Cycle 2: `alchemy` $\leftrightarrow$ `poser`
- **Cause**: [poser/nodes/figure.hpp](file:///p:/Libraries/atc/poser/nodes/figure.hpp) includes [alchemy/rigging/skinweights.hpp](file:///p:/Libraries/atc/alchemy/rigging/skinweights.hpp), whereas [alchemy/lsystem/generator/lsys_gen_poser_prop.cpp](file:///p:/Libraries/atc/alchemy/lsystem/generator/lsys_gen_poser_prop.cpp) includes `atc/poser.hpp`.
- **Resolution**:
  - `alchemy/rigging/skinweights.hpp` is an independent, low-level data structure mapping bone names to vertex weights. It only depends on `ATC::Math::Vector` and STL maps.
  - Convert `alchemy/rigging` early in **Tier 4** (or relocate to a common rigging namespace).
  - The main `alchemy/lsystem` generator depends on `poser` and converts cleanly in **Tier 7**.

### Cycle 3: `alchemy` $\leftrightarrow$ `graphics`
- **Cause**: [graphics/procedural/awe/heightmap.hpp](file:///p:/Libraries/atc/graphics/procedural/awe/heightmap.hpp) includes [alchemy/heightmap.hpp](file:///p:/Libraries/atc/alchemy/heightmap.hpp), while [alchemy/lisp_heightmap.hpp](file:///p:/Libraries/atc/alchemy/lisp_heightmap.hpp) includes `atc/graphics/procedural/awe/vm.hpp`.
- **Resolution**:
  - `alchemy/heightmap.hpp` and `point_index.hpp` define an abstract heightmap interface (`getHeight(x, z)`). It has no dependency on procedural graphics.
  - Abstract heightmap interfaces are placed in **Tier 4**.
  - `graphics` (AWE virtual machine) is placed in **Tier 8**, after `alchemy`'s heightmap base is fully defined.

### Cycle 4: `geometry` $\leftrightarrow$ `algorithms`
- **Cause**: [geometry/operators/welder.cpp](file:///p:/Libraries/atc/geometry/operators/welder.cpp) uses `ATC::Algorithms::IncrementalNearestNeighbor`, but [algorithms/transformer.cpp](file:///p:/Libraries/atc/algorithms/transformer.cpp) uses `ATC::Geometry::Mesh`.
- **Resolution**:
  - Split `geometry` into **Core Geometry** (`mesh/*`, `vertex`, `face`, `group`, `diff`, `file formats/wavefront`) and **Advanced Operators** (`operators/welder`, `operators/rigid_morpher`).
  - **Tier 4**: Convert Core Geometry (zero dependency on `algorithms`).
  - **Tier 5 (Early)**: Convert `algorithms` (KD-Tree search, NN, INN, Transformer) using Core Geometry.
  - **Tier 5 (Late)**: Convert Advanced Geometry Operators (`Welder`, `RigidMorpher`) using `algorithms`.

### Cycle 5: `data structures` $\leftrightarrow$ `physics`
- **Cause**: [data structures/octree.hpp](file:///p:/Libraries/atc/data%20structures/octree.hpp) hardcodes `ATC::Physics::PointMass`. Meanwhile, [physics/fluid.cpp](file:///p:/Libraries/atc/physics/fluid.cpp) includes `algorithms/nn.hpp`.
- **Resolution**:
  - In TypeScript, rewrite `Octree` as a generic spatial partition container:
    ```typescript
    export interface Point3D { x: number; y: number; z: number; }
    export class Octree<T extends Point3D> { ... }
    ```
  - This completely decouples `Octree` from `physics`, placing `data structures` cleanly in **Tier 2**.

---

## 4. External Dependencies & TypeScript Equivalents

| C++ Library / Header | Usage in ATC | Modern TypeScript Replacement Strategy |
| :--- | :--- | :--- |
| **`boost::archive` / `boost::serialization`** | Binary mesh/point caching (`.dat`, `.cr2` cache) | Structured binary buffers using `ArrayBuffer` / `DataView` or typed JSON schema serialization. |
| **`boost::thread` / `<omp.h>`** | Multi-threaded mesh deformation & background tasks | Modern `async`/`await` event loop for I/O; Node.js `worker_threads` or Web Workers for CPU-bound spatial tasks. |
| **`boost::filesystem` / `<io.h>` / `<direct.h>`**| Directory scanning, path manipulation | Node.js standard `fs/promises` and `path` modules with an `IFileSystem` interface for browser virtual FS. |
| **`boost::asio`** | TCP sockets, networking | Node.js `net` / `tls` or standard WebSockets (`ws`). |
| **`std::vector` / `std::map` / `std::set`** | Arrays and key-value lookups | Native `Array<T>`, `Float32Array` (for 3D vectors), `Map<K, V>`, and `Set<T>`. |
| **`OpenCL` (`opencl.cpp`)** | GPU-accelerated mesh deformation | WebGL / WebGPU compute shaders, with optimized CPU fallback using TypedArrays. |
| **`CxxTest` (`_test`)** | Unit test runner | **Vitest**: native TypeScript support, fast in-memory execution, identical assertion semantics (`expect().toThrow()`). |
| **`Qt4/5` (`QtGui`, `QWidget`)** | UI widgets, progress bars, loggers | Decoupled UI layer: EventEmitter / Observable pattern, modern HTML5 Canvas, or framework UI components. |
| **`Ogre3D` (`ogre/free_camera`)** | 3D camera & scene management | Three.js / Babylon.js camera abstractions or a minimal math camera controller. |
| **Win32 Shell & Kinect SDK** | Context menus, Kinect skeleton | Isolated behind adapter interfaces; optional Node native addon (`koffi`/`node-ffi-napi`) or mock sensors. |

> [!TIP]
> **Extensive Redundant Class Analysis**:  
> For a detailed module-by-module breakdown of custom C++ classes that can be **completely skipped** in favor of native TypeScript primitives (`String.prototype`, `path`, `fs`, `Promise`, `crypto`, `performance.now()`) or standard NPM libraries (`three`, `fast-xml-parser`, `simplex-noise`), see **[07_REDUNDANT_CLASSES_AND_LIBRARY_REPLACEMENTS.md](file:///p:/Libraries/atc/!TypeScript%20Conversion%20Plan/07_REDUNDANT_CLASSES_AND_LIBRARY_REPLACEMENTS.md)**. Skipping these classes reduces the porting burden by **~9,500 LOC (~25%)**.

---

## 5. Topological Execution Roadmap

```text
========================================================================================
TIER 0: PURE FOUNDATIONS (15 files, ~1,080 LOC)
  ├── utility/typedefs.hpp
  ├── string/ (string_utility, file_name, validation, md5)
  └── evolution/ (algorithm_base, single_tournament)
========================================================================================
TIER 1: MATHEMATICAL & SYSTEM FOUNDATIONS (53 files, ~5,280 LOC)
  ├── abstract/ (savable, serializable)
  ├── math/ (vector, matrix, affine_transform, coordinate_system, spline, stats)
  ├── containers/ (file_list, bucket_map, trie, cancellable_priority_queue, xml_node)
  ├── ai/ (neuron, neural_net, accumulator, weighted)
  ├── concurrency/ (status, worker/promise pool)
  ├── input/ (options, utility)
  └── profiling/ (timer, profiler)
========================================================================================
TIER 2: SPATIAL STRUCTURES, LISP & LOGGING (29 files, ~1,560 LOC)
  ├── data structures/ (generic kd_tree, generic octree, graph)
  ├── lisp/ (lexer, parser, atom, list, node, env)
  └── logging/ (composite, console, file, null logger)
========================================================================================
TIER 3: I/O, NETWORKING & TEMPLATING (18 files, ~1,600 LOC)
  ├── file/ (dir_info, file_info, text_file, file_utility, auto_updater)
  ├── string/template (text_file template processor)
  └── network/ (socket client, server, message handler)
========================================================================================
TIER 4: SPATIAL FOUNDATIONS & CORE GEOMETRY (48 files, ~4,900 LOC)
  ├── crypto/ (xor cipher)
  ├── alchemy/rigging/ (skinweights data structure)
  ├── alchemy/heightmap (abstract heightmap & point_index)
  └── geometry/ (mesh, vertex, face, group, diff, wavefront obj, 3D box/cylinder/sphere)
========================================================================================
TIER 5: SPATIAL ALGORITHMS & 3D BRIDGES (21 files, ~2,550 LOC)
  ├── algorithms/ (kd-tree search, nn, inn, mesh transformer, opencl fallback)
  ├── geometry/operators/ (welder, rigid_morpher)
  └── ogre/ (camera controller, scene bridge)
========================================================================================
TIER 6: POSER ENGINE, RIGGING & SIMULATION (83 files, ~10,270 LOC)
  ├── poser/ (cr2/pp2 parser, node tree, root, actor, figure, channels, targetgeom morphs)
  ├── crossdresser/ (figure info, clothing transfer morpher)
  ├── physics/ (point mass, SPH particles, fluid)
  └── qt/ (UI adapters, Qt loggers)
========================================================================================
TIER 7: PROCEDURAL GENERATION (82 files, ~6,500 LOC)
  └── alchemy/ (L-systems engine, grammar rules, property, environment, generators, landscape)
========================================================================================
TIER 8: GRAPHICS SYNTHESIS & HARDWARE PLATFORMS (56 files, ~5,450 LOC)
  ├── graphics/ (procedural AWE VM, 2D flatter, procedural noise)
  └── windows/ (win32 context menu, kinect sensor & skeleton)
========================================================================================
```
