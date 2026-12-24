# ATC Codebase TypeScript Conversion Status Tracker

This document tracks the conversion status of every file and module in the ATC repository. Developers and automated agents should update this tracker as migration tasks progress.

## Status Legend

| Icon | Status | Description |
| :---: | :--- | :--- |
| `[ ]` | **Pending** | Awaiting conversion to TypeScript. |
| `[/]` | **In Progress** | Currently being converted and tested. |
| `[x]` | **Completed** | Converted, type-checked, and unit-tested in Vitest. |
| `[-]` | **Built-in Replacement** | Replaced by native JS/TS features (`String`, `path`, `fs`, `Promise`, `Map`). |
| `[~]` | **NPM Replacement** | Replaced by standard NPM package (`three`, `fast-xml-parser`, `simplex-noise`). |
| `[X]` | **Omitted / Obsolete** | Legacy platform-specific code omitted (Win32 COM, Kinect SDK, Qt, CLR). |

## Overall Progress Dashboard

- **Total Source Files**: 419
- **Total Lines of Code**: 39,448 LOC
- **Completed**: `50 / 419` files (11%) - *Deployed as @atp/geometry & @atp/poser with 100% code coverage across 66 unit tests*
- **Test Coverage**:
  - `@atp/geometry`: **100% Statements, 100% Branches, 100% Functions, 100% Lines** (20 tests)
  - `@atp/poser`: **100% Statements, 100% Branches, 100% Functions, 100% Lines** (46 tests)
- **Pending Custom Port**: `~160` files
- **Replaced / Skipped**: `~220` files (Built-in JS / NPM packages)
- **Omitted / Obsolete**: `~39` files (Qt, Win32, VC++ CLR)

---

## Core Umbrella & Macros

### Module `_root` (11 files, 129 LOC)

| Status | C++ Source File | LOC | Strategy | Target TypeScript Mapping |
| :---: | :--- | :---: | :--- | :--- |
| [-] Native TS | [algorithms.hpp](file:///p:/Libraries/atc/algorithms.hpp) | 5 | Replaced by package barrel exports (index.ts) | `None needed` |
| [-] Built-in | [atc.hpp](file:///p:/Libraries/atc/atc.hpp) | 11 | Global TS types/constants | `None needed` |
| [-] Native TS | [concurrency.hpp](file:///p:/Libraries/atc/concurrency.hpp) | 7 | Replaced by package barrel exports (index.ts) | `None needed` |
| [-] Native TS | [containers.hpp](file:///p:/Libraries/atc/containers.hpp) | 13 | Replaced by package barrel exports (index.ts) | `None needed` |
| [-] Native TS | [file.hpp](file:///p:/Libraries/atc/file.hpp) | 9 | Replaced by package barrel exports (index.ts) | `None needed` |
| [-] Native TS | [geometry.hpp](file:///p:/Libraries/atc/geometry.hpp) | 5 | Replaced by package barrel exports (index.ts) | `None needed` |
| [-] Native TS | [logging.hpp](file:///p:/Libraries/atc/logging.hpp) | 27 | Replaced by package barrel exports (index.ts) | `None needed` |
| [-] Native TS | [math.hpp](file:///p:/Libraries/atc/math.hpp) | 18 | Replaced by package barrel exports (index.ts) | `None needed` |
| [-] Native TS | [poser.hpp](file:///p:/Libraries/atc/poser.hpp) | 12 | Replaced by package barrel exports (index.ts) | `None needed` |
| [-] Native TS | [string.hpp](file:///p:/Libraries/atc/string.hpp) | 9 | Replaced by package barrel exports (index.ts) | `None needed` |
| [-] Native TS | [windows.hpp](file:///p:/Libraries/atc/windows.hpp) | 13 | Replaced by package barrel exports (index.ts) | `None needed` |

---

## Test Suites & Verification

### Module `_test` (16 files, 463 LOC)

| Status | C++ Source File | LOC | Strategy | Target TypeScript Mapping |
| :---: | :--- | :---: | :--- | :--- |
| [x] Completed | [Poser File Loading and Saving.cpp](file:///p:/Libraries/atc/_test/ATC Test Drivers/Poser File Loading and Saving/Poser File Loading and Saving.cpp) | 24 | Port to Vitest suite | `packages/poser/test/node.test.ts` |
| [ ] Pending | [targetver.h](file:///p:/Libraries/atc/_test/ATC Test Drivers/Poser File Loading and Saving/targetver.h) | 13 | Port to Vitest suite | `test/unit/targetver.test.ts` |
| [ ] Pending | [XD Transformer.cpp](file:///p:/Libraries/atc/_test/ATC Test Drivers/XD Transformer/XD Transformer.cpp) | 83 | Port to Vitest suite | `test/unit/xd transformer.test.ts` |
| [ ] Pending | [targetver.h](file:///p:/Libraries/atc/_test/ATC Test Drivers/XD Transformer/targetver.h) | 13 | Port to Vitest suite | `test/unit/targetver.test.ts` |
| [ ] Pending | [INN.cpp](file:///p:/Libraries/atc/_test/ATC Tests/Algorithms/INN.cpp) | 25 | Port to Vitest suite | `test/unit/inn.test.ts` |
| [ ] Pending | [INN.h](file:///p:/Libraries/atc/_test/ATC Tests/Algorithms/INN.h) | 57 | Port to Vitest suite | `test/unit/inn.test.ts` |
| [ ] Pending | [Main.cpp](file:///p:/Libraries/atc/_test/ATC Tests/Algorithms/Main.cpp) | 29 | Port to Vitest suite | `test/unit/main.test.ts` |
| [ ] Pending | [Main.h](file:///p:/Libraries/atc/_test/ATC Tests/Algorithms/Main.h) | 11 | Port to Vitest suite | `test/unit/main.test.ts` |
| [ ] Pending | [Main.cpp](file:///p:/Libraries/atc/_test/ATC Tests/Geometry/Main.cpp) | 29 | Port to Vitest suite | `test/unit/main.test.ts` |
| [ ] Pending | [Main.h](file:///p:/Libraries/atc/_test/ATC Tests/Geometry/Main.h) | 11 | Port to Vitest suite | `test/unit/main.test.ts` |
| [x] Completed | [Wavefront.cpp](file:///p:/Libraries/atc/_test/ATC Tests/Geometry/Wavefront.cpp) | 31 | Port to Vitest suite | `packages/geometry/test/wavefront.test.ts` |
| [x] Completed | [Wavefront.h](file:///p:/Libraries/atc/_test/ATC Tests/Geometry/Wavefront.h) | 46 | Port to Vitest suite | `packages/geometry/test/wavefront.test.ts` |
| [ ] Pending | [Main.cpp](file:///p:/Libraries/atc/_test/ATC Tests/Poser/Main.cpp) | 29 | Port to Vitest suite | `test/unit/main.test.ts` |
| [ ] Pending | [Main.h](file:///p:/Libraries/atc/_test/ATC Tests/Poser/Main.h) | 11 | Port to Vitest suite | `test/unit/main.test.ts` |
| [x] Completed | [Node.cpp](file:///p:/Libraries/atc/_test/ATC Tests/Poser/Node.cpp) | 26 | Port to Vitest suite | `packages/poser/test/node.test.ts` |
| [x] Completed | [Node.h](file:///p:/Libraries/atc/_test/ATC Tests/Poser/Node.h) | 25 | Port to Vitest suite | `packages/poser/test/node.test.ts` |

---

## Tier 0: Pure Leaf Foundations

### Module `evolution` (2 files, 78 LOC)

| Status | C++ Source File | LOC | Strategy | Target TypeScript Mapping |
| :---: | :--- | :---: | :--- | :--- |
| [ ] Pending | [algorithm_base.hpp](file:///p:/Libraries/atc/evolution/algorithm_base.hpp) | 43 | Custom TypeScript Port | `evolution/algorithm_base.ts` |
| [ ] Pending | [single_tournament.hpp](file:///p:/Libraries/atc/evolution/single_tournament.hpp) | 35 | Custom TypeScript Port | `evolution/single_tournament.ts` |

### Module `string` (11 files, 957 LOC)

| Status | C++ Source File | LOC | Strategy | Target TypeScript Mapping |
| :---: | :--- | :---: | :--- | :--- |
| [-] Built-in | [file_name .cpp](file:///p:/Libraries/atc/string/file_name .cpp) | 35 | Node.js node:path | `import path from "node:path"` |
| [-] Built-in | [file_name.hpp](file:///p:/Libraries/atc/string/file_name.hpp) | 28 | Node.js node:path | `import path from "node:path"` |
| [~] NPM | [md5.cpp](file:///p:/Libraries/atc/string/md5.cpp) | 387 | spark-md5 or node:crypto | `import crypto from "node:crypto"` |
| [~] NPM | [md5.hpp](file:///p:/Libraries/atc/string/md5.hpp) | 100 | spark-md5 or node:crypto | `import crypto from "node:crypto"` |
| [-] Built-in | [string_utility.cpp](file:///p:/Libraries/atc/string/string_utility.cpp) | 136 | Native String.prototype & RegExp | `Native String` |
| [-] Built-in | [template.cpp](file:///p:/Libraries/atc/string/template.cpp) | 44 | ES6 Template Strings / simple regex | `Native String` |
| [-] Built-in | [template.hpp](file:///p:/Libraries/atc/string/template.hpp) | 34 | ES6 Template Strings / simple regex | `Native String` |
| [-] Built-in | [utility.cpp](file:///p:/Libraries/atc/string/utility.cpp) | 97 | Native String.prototype & RegExp | `Native String` |
| [-] Built-in | [utility.hpp](file:///p:/Libraries/atc/string/utility.hpp) | 52 | Native String.prototype & RegExp | `Native String` |
| [-] Built-in | [validation.cpp](file:///p:/Libraries/atc/string/validation.cpp) | 20 | Native String.prototype & RegExp | `Native String` |
| [-] Built-in | [validation.hpp](file:///p:/Libraries/atc/string/validation.hpp) | 24 | Native String.prototype & RegExp | `Native String` |

### Module `utility` (1 files, 44 LOC)

| Status | C++ Source File | LOC | Strategy | Target TypeScript Mapping |
| :---: | :--- | :---: | :--- | :--- |
| [-] Built-in | [typedefs.hpp](file:///p:/Libraries/atc/utility/typedefs.hpp) | 44 | Native TypeScript tuples [A, B] & object literals | `core/types.ts` |

---

## Tier 1: Mathematical & System Foundations

### Module `abstract` (4 files, 94 LOC)

| Status | C++ Source File | LOC | Strategy | Target TypeScript Mapping |
| :---: | :--- | :---: | :--- | :--- |
| [ ] Pending | [savable.cpp](file:///p:/Libraries/atc/abstract/savable.cpp) | 23 | TypeScript interface contracts (ISavable, ISerializable) | `core/interfaces.ts` |
| [ ] Pending | [savable.hpp](file:///p:/Libraries/atc/abstract/savable.hpp) | 24 | TypeScript interface contracts (ISavable, ISerializable) | `core/interfaces.ts` |
| [ ] Pending | [serializable.cpp](file:///p:/Libraries/atc/abstract/serializable.cpp) | 23 | TypeScript interface contracts (ISavable, ISerializable) | `core/interfaces.ts` |
| [ ] Pending | [serializable.hpp](file:///p:/Libraries/atc/abstract/serializable.hpp) | 24 | TypeScript interface contracts (ISavable, ISerializable) | `core/interfaces.ts` |

### Module `ai` (8 files, 340 LOC)

| Status | C++ Source File | LOC | Strategy | Target TypeScript Mapping |
| :---: | :--- | :---: | :--- | :--- |
| [ ] Pending | [neural_net.cpp](file:///p:/Libraries/atc/ai/neural_net.cpp) | 85 | Custom TypeScript Port | `ai/neural_net.ts` |
| [ ] Pending | [neural_net.hpp](file:///p:/Libraries/atc/ai/neural_net.hpp) | 42 | Custom TypeScript Port | `ai/neural_net.ts` |
| [ ] Pending | [neuron.cpp](file:///p:/Libraries/atc/ai/neuron.cpp) | 52 | Custom TypeScript Port | `ai/neuron.ts` |
| [ ] Pending | [neuron.hpp](file:///p:/Libraries/atc/ai/neuron.hpp) | 43 | Custom TypeScript Port | `ai/neuron.ts` |
| [ ] Pending | [accumulator.cpp](file:///p:/Libraries/atc/ai/neurons/accumulator.cpp) | 32 | Custom TypeScript Port | `ai/accumulator.ts` |
| [ ] Pending | [accumulator.hpp](file:///p:/Libraries/atc/ai/neurons/accumulator.hpp) | 29 | Custom TypeScript Port | `ai/accumulator.ts` |
| [ ] Pending | [weighted.cpp](file:///p:/Libraries/atc/ai/neurons/weighted.cpp) | 23 | Custom TypeScript Port | `ai/weighted.ts` |
| [ ] Pending | [weighted.hpp](file:///p:/Libraries/atc/ai/neurons/weighted.hpp) | 34 | Custom TypeScript Port | `ai/weighted.ts` |

### Module `concurrency` (4 files, 243 LOC)

| Status | C++ Source File | LOC | Strategy | Target TypeScript Mapping |
| :---: | :--- | :---: | :--- | :--- |
| [-] Built-in | [status.cpp](file:///p:/Libraries/atc/concurrency/status.cpp) | 102 | Native Promise, async/await, EventTarget | `Native runtime` |
| [-] Built-in | [status.hpp](file:///p:/Libraries/atc/concurrency/status.hpp) | 56 | Native Promise, async/await, EventTarget | `Native runtime` |
| [-] Built-in | [thread.cpp](file:///p:/Libraries/atc/concurrency/thread.cpp) | 49 | Native Promise, async/await, EventTarget | `Native runtime` |
| [-] Built-in | [thread.hpp](file:///p:/Libraries/atc/concurrency/thread.hpp) | 36 | Native Promise, async/await, EventTarget | `Native runtime` |

### Module `containers` (8 files, 1,849 LOC)

| Status | C++ Source File | LOC | Strategy | Target TypeScript Mapping |
| :---: | :--- | :---: | :--- | :--- |
| [-] Built-in | [bucket_map.cpp](file:///p:/Libraries/atc/containers/bucket_map.cpp) | 3 | Native Map<K, V[]> | `Native Map` |
| [-] Built-in | [bucket_map.hpp](file:///p:/Libraries/atc/containers/bucket_map.hpp) | 55 | Native Map<K, V[]> | `Native Map` |
| [~] NPM | [cancellable_priority_queue.hpp](file:///p:/Libraries/atc/containers/cancellable_priority_queue.hpp) | 136 | @datastructures-js/priority-queue | `@datastructures-js/priority-queue` |
| [-] Built-in | [file_list.cpp](file:///p:/Libraries/atc/containers/file_list.cpp) | 62 | Native Map<string, string[]> / Object.groupBy | `Native Map` |
| [-] Built-in | [file_list.hpp](file:///p:/Libraries/atc/containers/file_list.hpp) | 32 | Native Map<string, string[]> / Object.groupBy | `Native Map` |
| [~] NPM | [trie.hpp](file:///p:/Libraries/atc/containers/trie.hpp) | 1442 | trie-prefix-tree or simple Map | `trie-prefix-tree` |
| [~] NPM | [xml_node.cpp](file:///p:/Libraries/atc/containers/xml_node.cpp) | 71 | fast-xml-parser or DOMParser | `fast-xml-parser` |
| [~] NPM | [xml_node.hpp](file:///p:/Libraries/atc/containers/xml_node.hpp) | 48 | fast-xml-parser or DOMParser | `fast-xml-parser` |

### Module `input` (4 files, 148 LOC)

| Status | C++ Source File | LOC | Strategy | Target TypeScript Mapping |
| :---: | :--- | :---: | :--- | :--- |
| [-] Built-in | [input_options.cpp](file:///p:/Libraries/atc/input/input_options.cpp) | 44 | Node util.parseArgs() or commander | `cli/args.ts` |
| [-] Built-in | [input_utility.cpp](file:///p:/Libraries/atc/input/input_utility.cpp) | 16 | Node util.parseArgs() or commander | `cli/args.ts` |
| [-] Built-in | [options.hpp](file:///p:/Libraries/atc/input/options.hpp) | 74 | Node util.parseArgs() or commander | `cli/args.ts` |
| [-] Built-in | [utility.hpp](file:///p:/Libraries/atc/input/utility.hpp) | 14 | Node util.parseArgs() or commander | `cli/args.ts` |

### Module `math` (20 files, 2,477 LOC)

| Status | C++ Source File | LOC | Strategy | Target TypeScript Mapping |
| :---: | :--- | :---: | :--- | :--- |
| [ ] Pending | [affine_transform.cpp](file:///p:/Libraries/atc/math/affine_transform.cpp) | 227 | Custom TS Vector3/Matrix4 or THREE.Vector3 | `math/vector.ts` |
| [ ] Pending | [affine_transform.hpp](file:///p:/Libraries/atc/math/affine_transform.hpp) | 49 | Custom TS Vector3/Matrix4 or THREE.Vector3 | `math/vector.ts` |
| [ ] Pending | [coordinate_system.cpp](file:///p:/Libraries/atc/math/coordinate_system.cpp) | 103 | Custom TS Vector3/Matrix4 or THREE.Vector3 | `math/vector.ts` |
| [ ] Pending | [coordinate_system.hpp](file:///p:/Libraries/atc/math/coordinate_system.hpp) | 41 | Custom TS Vector3/Matrix4 or THREE.Vector3 | `math/vector.ts` |
| [~] NPM | [fraction.cpp](file:///p:/Libraries/atc/math/fraction.cpp) | 208 | fraction.js or simple number | `fraction.js` |
| [~] NPM | [fraction.hpp](file:///p:/Libraries/atc/math/fraction.hpp) | 65 | fraction.js or simple number | `fraction.js` |
| [ ] Pending | [gradient.hpp](file:///p:/Libraries/atc/math/gradient.hpp) | 48 | Custom TS Vector3/Matrix4 or THREE.Vector3 | `math/vector.ts` |
| [ ] Pending | [math_spline.cpp](file:///p:/Libraries/atc/math/math_spline.cpp) | 86 | Custom TS Vector3/Matrix4 or THREE.Vector3 | `math/vector.ts` |
| [ ] Pending | [math_utility.cpp](file:///p:/Libraries/atc/math/math_utility.cpp) | 45 | Custom TS Vector3/Matrix4 or THREE.Vector3 | `math/vector.ts` |
| [ ] Pending | [matrix.cpp](file:///p:/Libraries/atc/math/matrix.cpp) | 434 | Custom TS Vector3/Matrix4 or THREE.Vector3 | `math/vector.ts` |
| [ ] Pending | [matrix.hpp](file:///p:/Libraries/atc/math/matrix.hpp) | 83 | Custom TS Vector3/Matrix4 or THREE.Vector3 | `math/vector.ts` |
| [ ] Pending | [polynomial.hpp](file:///p:/Libraries/atc/math/polynomial.hpp) | 117 | Custom TS Vector3/Matrix4 or THREE.Vector3 | `math/vector.ts` |
| [ ] Pending | [spline.hpp](file:///p:/Libraries/atc/math/spline.hpp) | 206 | Custom TS Vector3/Matrix4 or THREE.Vector3 | `math/vector.ts` |
| [ ] Pending | [discrete_arbitrary.hpp](file:///p:/Libraries/atc/math/statistics/discrete_arbitrary.hpp) | 106 | Custom TS distribution sampling | `math/statistics.ts` |
| [ ] Pending | [discrete_uniform.hpp](file:///p:/Libraries/atc/math/statistics/discrete_uniform.hpp) | 64 | Custom TS distribution sampling | `math/statistics.ts` |
| [ ] Pending | [distribution.hpp](file:///p:/Libraries/atc/math/statistics/distribution.hpp) | 25 | Custom TS distribution sampling | `math/statistics.ts` |
| [ ] Pending | [utility.hpp](file:///p:/Libraries/atc/math/utility.hpp) | 18 | Custom TS Vector3/Matrix4 or THREE.Vector3 | `math/vector.ts` |
| [ ] Pending | [vector.cpp](file:///p:/Libraries/atc/math/vector.cpp) | 311 | Custom TS Vector3/Matrix4 or THREE.Vector3 | `math/vector.ts` |
| [ ] Pending | [vector.hpp](file:///p:/Libraries/atc/math/vector.hpp) | 170 | Custom TS Vector3/Matrix4 or THREE.Vector3 | `math/vector.ts` |
| [ ] Pending | [wd.hpp](file:///p:/Libraries/atc/math/wd.hpp) | 71 | Custom TS Vector3/Matrix4 or THREE.Vector3 | `math/vector.ts` |

### Module `profiling` (2 files, 139 LOC)

| Status | C++ Source File | LOC | Strategy | Target TypeScript Mapping |
| :---: | :--- | :---: | :--- | :--- |
| [-] Built-in | [timer.cpp](file:///p:/Libraries/atc/profiling/timer.cpp) | 91 | Native performance.now() & console.time() | `Native runtime` |
| [-] Built-in | [timer.hpp](file:///p:/Libraries/atc/profiling/timer.hpp) | 48 | Native performance.now() & console.time() | `Native runtime` |

---

## Tier 2: Spatial Structures, Lisp & Logging

### Module `data structures` (6 files, 619 LOC)

| Status | C++ Source File | LOC | Strategy | Target TypeScript Mapping |
| :---: | :--- | :---: | :--- | :--- |
| [~] NPM | [graph.cpp](file:///p:/Libraries/atc/data structures/graph.cpp) | 131 | graphology or simple Adjacency Map | `data-structures/graph.ts` |
| [~] NPM | [graph.hpp](file:///p:/Libraries/atc/data structures/graph.hpp) | 49 | graphology or simple Adjacency Map | `data-structures/graph.ts` |
| [ ] Pending | [kd_tree.cpp](file:///p:/Libraries/atc/data structures/kd_tree.cpp) | 171 | Custom TS KD-Tree or kd-tree-javascript | `data-structures/kd-tree.ts` |
| [ ] Pending | [kd_tree.hpp](file:///p:/Libraries/atc/data structures/kd_tree.hpp) | 113 | Custom TS KD-Tree or kd-tree-javascript | `data-structures/kd-tree.ts` |
| [ ] Pending | [octree.cpp](file:///p:/Libraries/atc/data structures/octree.cpp) | 76 | Generic Octree<T extends IPoint3D> | `data-structures/octree.ts` |
| [ ] Pending | [octree.hpp](file:///p:/Libraries/atc/data structures/octree.hpp) | 79 | Generic Octree<T extends IPoint3D> | `data-structures/octree.ts` |

### Module `lisp` (11 files, 493 LOC)

| Status | C++ Source File | LOC | Strategy | Target TypeScript Mapping |
| :---: | :--- | :---: | :--- | :--- |
| [ ] Pending | [atom.cpp](file:///p:/Libraries/atc/lisp/atom.cpp) | 94 | Custom TypeScript Port | `lisp/atom.ts` |
| [ ] Pending | [atom.hpp](file:///p:/Libraries/atc/lisp/atom.hpp) | 48 | Custom TypeScript Port | `lisp/atom.ts` |
| [ ] Pending | [env.cpp](file:///p:/Libraries/atc/lisp/env.cpp) | 49 | Custom TypeScript Port | `lisp/env.ts` |
| [ ] Pending | [env.hpp](file:///p:/Libraries/atc/lisp/env.hpp) | 33 | Custom TypeScript Port | `lisp/env.ts` |
| [ ] Pending | [lisp.hpp](file:///p:/Libraries/atc/lisp/lisp.hpp) | 8 | Custom TypeScript Port | `lisp/lisp.ts` |
| [ ] Pending | [lisp_list.cpp](file:///p:/Libraries/atc/lisp/lisp_list.cpp) | 81 | Custom TypeScript Port | `lisp/lisp_list.ts` |
| [ ] Pending | [lisp_node.cpp](file:///p:/Libraries/atc/lisp/lisp_node.cpp) | 15 | Custom TypeScript Port | `lisp/lisp_node.ts` |
| [ ] Pending | [lisp_parser.cpp](file:///p:/Libraries/atc/lisp/lisp_parser.cpp) | 86 | Custom TypeScript Port | `lisp/lisp_parser.ts` |
| [ ] Pending | [list.hpp](file:///p:/Libraries/atc/lisp/list.hpp) | 35 | Custom TypeScript Port | `lisp/list.ts` |
| [ ] Pending | [node.hpp](file:///p:/Libraries/atc/lisp/node.hpp) | 23 | Custom TypeScript Port | `lisp/node.ts` |
| [ ] Pending | [parser.hpp](file:///p:/Libraries/atc/lisp/parser.hpp) | 21 | Custom TypeScript Port | `lisp/parser.ts` |

### Module `logging` (11 files, 423 LOC)

| Status | C++ Source File | LOC | Strategy | Target TypeScript Mapping |
| :---: | :--- | :---: | :--- | :--- |
| [-] Built-in | [composite_logger.cpp](file:///p:/Libraries/atc/logging/composite_logger.cpp) | 47 | Native console + lightweight 20-line interface | `core/logger.ts` |
| [-] Built-in | [composite_logger.hpp](file:///p:/Libraries/atc/logging/composite_logger.hpp) | 30 | Native console + lightweight 20-line interface | `core/logger.ts` |
| [-] Built-in | [console_logger.cpp](file:///p:/Libraries/atc/logging/console_logger.cpp) | 20 | Native console + lightweight 20-line interface | `core/logger.ts` |
| [-] Built-in | [console_logger.hpp](file:///p:/Libraries/atc/logging/console_logger.hpp) | 26 | Native console + lightweight 20-line interface | `core/logger.ts` |
| [-] Built-in | [file_logger.cpp](file:///p:/Libraries/atc/logging/file_logger.cpp) | 22 | Native console + lightweight 20-line interface | `core/logger.ts` |
| [-] Built-in | [file_logger.hpp](file:///p:/Libraries/atc/logging/file_logger.hpp) | 30 | Native console + lightweight 20-line interface | `core/logger.ts` |
| [-] Built-in | [logger.cpp](file:///p:/Libraries/atc/logging/logger.cpp) | 114 | Native console + lightweight 20-line interface | `core/logger.ts` |
| [-] Built-in | [logger.hpp](file:///p:/Libraries/atc/logging/logger.hpp) | 45 | Native console + lightweight 20-line interface | `core/logger.ts` |
| [-] Built-in | [logging.cpp](file:///p:/Libraries/atc/logging/logging.cpp) | 33 | Native console + lightweight 20-line interface | `core/logger.ts` |
| [-] Built-in | [null_logger.cpp](file:///p:/Libraries/atc/logging/null_logger.cpp) | 32 | Native console + lightweight 20-line interface | `core/logger.ts` |
| [-] Built-in | [null_logger.hpp](file:///p:/Libraries/atc/logging/null_logger.hpp) | 24 | Native console + lightweight 20-line interface | `core/logger.ts` |

---

## Tier 3: I/O, Networking & Templating

### Module `file` (10 files, 1,363 LOC)

| Status | C++ Source File | LOC | Strategy | Target TypeScript Mapping |
| :---: | :--- | :---: | :--- | :--- |
| [-] Built-in | [auto_updater.cpp](file:///p:/Libraries/atc/file/auto_updater.cpp) | 281 | Native fetch() | `Native fetch` |
| [-] Built-in | [auto_updater.hpp](file:///p:/Libraries/atc/file/auto_updater.hpp) | 66 | Native fetch() | `Native fetch` |
| [-] Built-in | [dir_info.cpp](file:///p:/Libraries/atc/file/dir_info.cpp) | 228 | Node.js node:fs/promises & path | `Native fs` |
| [-] Built-in | [dir_info.hpp](file:///p:/Libraries/atc/file/dir_info.hpp) | 94 | Node.js node:fs/promises & path | `Native fs` |
| [-] Built-in | [file_info.cpp](file:///p:/Libraries/atc/file/file_info.cpp) | 63 | Node.js node:fs/promises & path | `Native fs` |
| [-] Built-in | [file_info.hpp](file:///p:/Libraries/atc/file/file_info.hpp) | 74 | Node.js node:fs/promises & path | `Native fs` |
| [-] Built-in | [file_utility.cpp](file:///p:/Libraries/atc/file/file_utility.cpp) | 275 | Node.js node:fs/promises & path | `Native fs` |
| [-] Built-in | [text_file.cpp](file:///p:/Libraries/atc/file/text_file.cpp) | 172 | fs.readFile() / split(\r?\n) | `Native fs` |
| [-] Built-in | [text_file.hpp](file:///p:/Libraries/atc/file/text_file.hpp) | 49 | fs.readFile() / split(\r?\n) | `Native fs` |
| [-] Built-in | [utility.hpp](file:///p:/Libraries/atc/file/utility.hpp) | 61 | Node.js node:fs/promises & path | `Native fs` |

### Module `network` (6 files, 213 LOC)

| Status | C++ Source File | LOC | Strategy | Target TypeScript Mapping |
| :---: | :--- | :---: | :--- | :--- |
| [-] Built-in | [client.cpp](file:///p:/Libraries/atc/network/client.cpp) | 57 | Native node:net or ws (WebSockets) | `Native net/ws` |
| [-] Built-in | [client.hpp](file:///p:/Libraries/atc/network/client.hpp) | 24 | Native node:net or ws (WebSockets) | `Native net/ws` |
| [-] Built-in | [handler.cpp](file:///p:/Libraries/atc/network/handler.cpp) | 16 | Native node:net or ws (WebSockets) | `Native net/ws` |
| [-] Built-in | [handler.hpp](file:///p:/Libraries/atc/network/handler.hpp) | 25 | Native node:net or ws (WebSockets) | `Native net/ws` |
| [-] Built-in | [server.cpp](file:///p:/Libraries/atc/network/server.cpp) | 60 | Native node:net or ws (WebSockets) | `Native net/ws` |
| [-] Built-in | [server.hpp](file:///p:/Libraries/atc/network/server.hpp) | 31 | Native node:net or ws (WebSockets) | `Native net/ws` |

---

## Tier 4: Spatial Foundations & Core Geometry

### Module `crypto` (2 files, 170 LOC)

| Status | C++ Source File | LOC | Strategy | Target TypeScript Mapping |
| :---: | :--- | :---: | :--- | :--- |
| [ ] Pending | [xor.cpp](file:///p:/Libraries/atc/crypto/xor.cpp) | 132 | Custom TypeScript Port | `crypto/xor.ts` |
| [ ] Pending | [xor.hpp](file:///p:/Libraries/atc/crypto/xor.hpp) | 38 | Custom TypeScript Port | `crypto/xor.ts` |

### Module `geometry` (43 files, 4,625 LOC)

| Status | C++ Source File | LOC | Strategy | Target TypeScript Mapping |
| :---: | :--- | :---: | :--- | :--- |
| [ ] Pending | [diff.cpp](file:///p:/Libraries/atc/geometry/diff.cpp) | 59 | Custom TS Morph Diff map | `geometry/diff.ts` |
| [ ] Pending | [diff.hpp](file:///p:/Libraries/atc/geometry/diff.hpp) | 48 | Custom TS Morph Diff map | `geometry/diff.ts` |
| [x] Completed | [wavefront.cpp](file:///p:/Libraries/atc/geometry/file formats/wavefront.cpp) | 313 | Custom streaming OBJ reader/writer | `@atp/geometry (wavefront/wavefront-writer.ts & reader.ts)` |
| [x] Completed | [wavefront.hpp](file:///p:/Libraries/atc/geometry/file formats/wavefront.hpp) | 48 | Custom streaming OBJ reader/writer | `@atp/geometry (wavefront/wavefront-mesh.ts)` |
| [x] Completed | [face.cpp](file:///p:/Libraries/atc/geometry/mesh/face.cpp) | 122 | Custom TS Mesh / Vertex / Face representation | `@atp/geometry (wavefront/wavefront-mesh.ts)` |
| [x] Completed | [face.hpp](file:///p:/Libraries/atc/geometry/mesh/face.hpp) | 81 | Custom TS Mesh / Vertex / Face representation | `@atp/geometry (wavefront/wavefront-mesh.ts)` |
| [x] Completed | [group.cpp](file:///p:/Libraries/atc/geometry/mesh/group.cpp) | 61 | Custom TS Mesh / Vertex / Face representation | `@atp/geometry (wavefront/wavefront-mesh.ts)` |
| [x] Completed | [group.hpp](file:///p:/Libraries/atc/geometry/mesh/group.hpp) | 60 | Custom TS Mesh / Vertex / Face representation | `@atp/geometry (wavefront/wavefront-mesh.ts)` |
| [x] Completed | [mesh.cpp](file:///p:/Libraries/atc/geometry/mesh/mesh.cpp) | 715 | Custom TS Mesh / Vertex / Face representation | `@atp/geometry (wavefront/wavefront-mesh.ts & mesh/index.ts)` |
| [x] Completed | [mesh.hpp](file:///p:/Libraries/atc/geometry/mesh/mesh.hpp) | 185 | Custom TS Mesh / Vertex / Face representation | `@atp/geometry (wavefront/wavefront-mesh.ts & mesh/index.ts)` |
| [x] Completed | [vertex.cpp](file:///p:/Libraries/atc/geometry/mesh/vertex.cpp) | 86 | Custom TS Mesh / Vertex / Face representation | `@atp/geometry (math/vector3.ts & mesh/index.ts)` |
| [x] Completed | [vertex.hpp](file:///p:/Libraries/atc/geometry/mesh/vertex.hpp) | 56 | Custom TS Mesh / Vertex / Face representation | `@atp/geometry (math/vector3.ts & mesh/index.ts)` |
| [ ] Pending | [objects.hpp](file:///p:/Libraries/atc/geometry/objects.hpp) | 6 | Custom TS Mesh / Vertex / Face representation | `geometry/mesh.ts` |
| [ ] Pending | [base_object.cpp](file:///p:/Libraries/atc/geometry/objects/base_object.cpp) | 20 | Custom TS Mesh / Vertex / Face representation | `geometry/mesh.ts` |
| [ ] Pending | [box.cpp](file:///p:/Libraries/atc/geometry/objects/box.cpp) | 29 | Custom TS Mesh / Vertex / Face representation | `geometry/mesh.ts` |
| [ ] Pending | [box.hpp](file:///p:/Libraries/atc/geometry/objects/box.hpp) | 33 | Custom TS Mesh / Vertex / Face representation | `geometry/mesh.ts` |
| [ ] Pending | [cylinder.cpp](file:///p:/Libraries/atc/geometry/objects/cylinder.cpp) | 236 | Custom TS Mesh / Vertex / Face representation | `geometry/mesh.ts` |
| [ ] Pending | [cylinder.hpp](file:///p:/Libraries/atc/geometry/objects/cylinder.hpp) | 62 | Custom TS Mesh / Vertex / Face representation | `geometry/mesh.ts` |
| [ ] Pending | [grid.cpp](file:///p:/Libraries/atc/geometry/objects/grid.cpp) | 146 | Custom TS Mesh / Vertex / Face representation | `geometry/mesh.ts` |
| [ ] Pending | [grid.hpp](file:///p:/Libraries/atc/geometry/objects/grid.hpp) | 70 | Custom TS Mesh / Vertex / Face representation | `geometry/mesh.ts` |
| [ ] Pending | [heightmap.cpp](file:///p:/Libraries/atc/geometry/objects/heightmap.cpp) | 57 | Custom TS Mesh / Vertex / Face representation | `geometry/mesh.ts` |
| [ ] Pending | [heightmap.hpp](file:///p:/Libraries/atc/geometry/objects/heightmap.hpp) | 38 | Custom TS Mesh / Vertex / Face representation | `geometry/mesh.ts` |
| [ ] Pending | [object.hpp](file:///p:/Libraries/atc/geometry/objects/object.hpp) | 26 | Custom TS Mesh / Vertex / Face representation | `geometry/mesh.ts` |
| [ ] Pending | [plane.cpp](file:///p:/Libraries/atc/geometry/objects/plane.cpp) | 122 | Custom TS Mesh / Vertex / Face representation | `geometry/mesh.ts` |
| [ ] Pending | [plane.hpp](file:///p:/Libraries/atc/geometry/objects/plane.hpp) | 46 | Custom TS Mesh / Vertex / Face representation | `geometry/mesh.ts` |
| [ ] Pending | [sphere.cpp](file:///p:/Libraries/atc/geometry/objects/sphere.cpp) | 133 | Custom TS Mesh / Vertex / Face representation | `geometry/mesh.ts` |
| [ ] Pending | [sphere.hpp](file:///p:/Libraries/atc/geometry/objects/sphere.hpp) | 41 | Custom TS Mesh / Vertex / Face representation | `geometry/mesh.ts` |
| [ ] Pending | [spline.cpp](file:///p:/Libraries/atc/geometry/objects/spline.cpp) | 224 | Custom TS Mesh / Vertex / Face representation | `geometry/mesh.ts` |
| [ ] Pending | [spline.hpp](file:///p:/Libraries/atc/geometry/objects/spline.hpp) | 89 | Custom TS Mesh / Vertex / Face representation | `geometry/mesh.ts` |
| [ ] Pending | [operators.hpp](file:///p:/Libraries/atc/geometry/operators.hpp) | 5 | Custom TS Welder / RigidMorpher | `geometry/operators/operators.ts` |
| [ ] Pending | [coordinate_transformer.cpp](file:///p:/Libraries/atc/geometry/operators/coordinate_transformer.cpp) | 83 | Custom TS Welder / RigidMorpher | `geometry/operators/coordinate_transformer.ts` |
| [ ] Pending | [coordinate_transformer.hpp](file:///p:/Libraries/atc/geometry/operators/coordinate_transformer.hpp) | 29 | Custom TS Welder / RigidMorpher | `geometry/operators/coordinate_transformer.ts` |
| [ ] Pending | [ffd.cpp](file:///p:/Libraries/atc/geometry/operators/ffd.cpp) | 264 | Custom TS Welder / RigidMorpher | `geometry/operators/ffd.ts` |
| [ ] Pending | [ffd.hpp](file:///p:/Libraries/atc/geometry/operators/ffd.hpp) | 132 | Custom TS Welder / RigidMorpher | `geometry/operators/ffd.ts` |
| [ ] Pending | [ffd_block.cpp](file:///p:/Libraries/atc/geometry/operators/ffd_block.cpp) | 121 | Custom TS Welder / RigidMorpher | `geometry/operators/ffd_block.ts` |
| [ ] Pending | [relaxer.cpp](file:///p:/Libraries/atc/geometry/operators/relaxer.cpp) | 198 | Custom TS Welder / RigidMorpher | `geometry/operators/relaxer.ts` |
| [ ] Pending | [relaxer.hpp](file:///p:/Libraries/atc/geometry/operators/relaxer.hpp) | 68 | Custom TS Welder / RigidMorpher | `geometry/operators/relaxer.ts` |
| [ ] Pending | [rigid_morpher.cpp](file:///p:/Libraries/atc/geometry/operators/rigid_morpher.cpp) | 237 | Custom TS Welder / RigidMorpher | `geometry/operators/rigid_morpher.ts` |
| [ ] Pending | [rigid_morpher.hpp](file:///p:/Libraries/atc/geometry/operators/rigid_morpher.hpp) | 57 | Custom TS Welder / RigidMorpher | `geometry/operators/rigid_morpher.ts` |
| [ ] Pending | [transformer.cpp](file:///p:/Libraries/atc/geometry/operators/transformer.cpp) | 37 | Custom TS Welder / RigidMorpher | `geometry/operators/transformer.ts` |
| [ ] Pending | [transformer.hpp](file:///p:/Libraries/atc/geometry/operators/transformer.hpp) | 25 | Custom TS Welder / RigidMorpher | `geometry/operators/transformer.ts` |
| [ ] Pending | [welder.cpp](file:///p:/Libraries/atc/geometry/operators/welder.cpp) | 128 | Custom TS Welder / RigidMorpher | `geometry/operators/welder.ts` |
| [ ] Pending | [welder.hpp](file:///p:/Libraries/atc/geometry/operators/welder.hpp) | 29 | Custom TS Welder / RigidMorpher | `geometry/operators/welder.ts` |

---

## Tier 5: Spatial Algorithms & 3D Bridges

### Module `algorithms` (10 files, 1,838 LOC)

| Status | C++ Source File | LOC | Strategy | Target TypeScript Mapping |
| :---: | :--- | :---: | :--- | :--- |
| [ ] Pending | [inn.cpp](file:///p:/Libraries/atc/algorithms/inn.cpp) | 90 | Custom TypeScript Port | `algorithms/inn.ts` |
| [ ] Pending | [inn.hpp](file:///p:/Libraries/atc/algorithms/inn.hpp) | 70 | Custom TypeScript Port | `algorithms/inn.ts` |
| [ ] Pending | [inn_queue_element.cpp](file:///p:/Libraries/atc/algorithms/inn_queue_element.cpp) | 49 | Custom TypeScript Port | `algorithms/inn_queue_element.ts` |
| [ ] Pending | [mesh_transformer.cpp](file:///p:/Libraries/atc/algorithms/mesh_transformer.cpp) | 554 | Custom TypeScript Port | `algorithms/mesh_transformer.ts` |
| [ ] Pending | [nn.cpp](file:///p:/Libraries/atc/algorithms/nn.cpp) | 193 | Custom TypeScript Port | `algorithms/nn.ts` |
| [ ] Pending | [nn.hpp](file:///p:/Libraries/atc/algorithms/nn.hpp) | 39 | Custom TypeScript Port | `algorithms/nn.ts` |
| [ ] Pending | [opencl.cpp](file:///p:/Libraries/atc/algorithms/opencl.cpp) | 220 | Custom TypeScript Port | `algorithms/opencl.ts` |
| [ ] Pending | [opencl.hpp](file:///p:/Libraries/atc/algorithms/opencl.hpp) | 66 | Custom TypeScript Port | `algorithms/opencl.ts` |
| [ ] Pending | [transformer.cpp](file:///p:/Libraries/atc/algorithms/transformer.cpp) | 420 | Custom TypeScript Port | `algorithms/transformer.ts` |
| [ ] Pending | [transformer.hpp](file:///p:/Libraries/atc/algorithms/transformer.hpp) | 137 | Custom TypeScript Port | `algorithms/transformer.ts` |

### Module `ogre` (6 files, 401 LOC)

| Status | C++ Source File | LOC | Strategy | Target TypeScript Mapping |
| :---: | :--- | :---: | :--- | :--- |
| [ ] Pending | [environment.hpp](file:///p:/Libraries/atc/ogre/environment.hpp) | 33 | Custom TypeScript Port | `ogre/environment.ts` |
| [ ] Pending | [free_camera.cpp](file:///p:/Libraries/atc/ogre/free_camera.cpp) | 126 | Custom TypeScript Port | `ogre/free_camera.ts` |
| [ ] Pending | [free_camera.hpp](file:///p:/Libraries/atc/ogre/free_camera.hpp) | 62 | Custom TypeScript Port | `ogre/free_camera.ts` |
| [ ] Pending | [ogre_environment.cpp](file:///p:/Libraries/atc/ogre/ogre_environment.cpp) | 87 | Custom TypeScript Port | `ogre/ogre_environment.ts` |
| [ ] Pending | [ogre_utility.cpp](file:///p:/Libraries/atc/ogre/ogre_utility.cpp) | 75 | Custom TypeScript Port | `ogre/ogre_utility.ts` |
| [ ] Pending | [utility.hpp](file:///p:/Libraries/atc/ogre/utility.hpp) | 18 | Custom TypeScript Port | `ogre/utility.ts` |

---

## Tier 6: Poser Engine, Rigging & Simulation

### Module `crossdresser` (2 files, 132 LOC)

| Status | C++ Source File | LOC | Strategy | Target TypeScript Mapping |
| :---: | :--- | :---: | :--- | :--- |
| [ ] Pending | [figure.cpp](file:///p:/Libraries/atc/crossdresser/figure.cpp) | 84 | Custom TypeScript Port | `crossdresser/figure.ts` |
| [ ] Pending | [figure.hpp](file:///p:/Libraries/atc/crossdresser/figure.hpp) | 48 | Custom TypeScript Port | `crossdresser/figure.ts` |

### Module `physics` (6 files, 401 LOC)

| Status | C++ Source File | LOC | Strategy | Target TypeScript Mapping |
| :---: | :--- | :---: | :--- | :--- |
| [ ] Pending | [fluid.cpp](file:///p:/Libraries/atc/physics/fluid.cpp) | 191 | Custom TypeScript Port | `physics/fluid.ts` |
| [ ] Pending | [fluid.hpp](file:///p:/Libraries/atc/physics/fluid.hpp) | 48 | Custom TypeScript Port | `physics/fluid.ts` |
| [ ] Pending | [point_mass.cpp](file:///p:/Libraries/atc/physics/point_mass.cpp) | 53 | Custom TypeScript Port | `physics/point_mass.ts` |
| [ ] Pending | [point_mass.hpp](file:///p:/Libraries/atc/physics/point_mass.hpp) | 36 | Custom TypeScript Port | `physics/point_mass.ts` |
| [ ] Pending | [sph.cpp](file:///p:/Libraries/atc/physics/sph.cpp) | 44 | Custom TypeScript Port | `physics/sph.ts` |
| [ ] Pending | [sph.hpp](file:///p:/Libraries/atc/physics/sph.hpp) | 29 | Custom TypeScript Port | `physics/sph.ts` |

### Module `poser` (57 files, 9,015 LOC)

| Status | C++ Source File | LOC | Strategy | Target TypeScript Mapping |
| :---: | :--- | :---: | :--- | :--- |
| [x] Completed | [cr2.cpp](file:///p:/Libraries/atc/poser/cr2.cpp) | 77 | Custom TS Poser Rigging Nodes | `@atp/poser (builder/cr2-builder.ts)` |
| [x] Completed | [cr2.hpp](file:///p:/Libraries/atc/poser/cr2.hpp) | 51 | Custom TS Poser Rigging Nodes | `@atp/poser (builder/cr2-builder.ts)` |
| [ ] Pending | [figure_info.cpp](file:///p:/Libraries/atc/poser/crossdresser/figure_info.cpp) | 221 | Custom TS Clothing Morpher & Transformer | `poser/crossdresser/figure_info.ts` |
| [ ] Pending | [figure_info.hpp](file:///p:/Libraries/atc/poser/crossdresser/figure_info.hpp) | 132 | Custom TS Clothing Morpher & Transformer | `poser/crossdresser/figure_info.ts` |
| [ ] Pending | [figure_list.cpp](file:///p:/Libraries/atc/poser/crossdresser/figure_list.cpp) | 142 | Custom TS Clothing Morpher & Transformer | `poser/crossdresser/figure_list.ts` |
| [ ] Pending | [figure_list.hpp](file:///p:/Libraries/atc/poser/crossdresser/figure_list.hpp) | 45 | Custom TS Clothing Morpher & Transformer | `poser/crossdresser/figure_list.ts` |
| [ ] Pending | [figure_selector.cpp](file:///p:/Libraries/atc/poser/crossdresser/figure_selector.cpp) | 126 | Custom TS Clothing Morpher & Transformer | `poser/crossdresser/figure_selector.ts` |
| [ ] Pending | [figure_selector.hpp](file:///p:/Libraries/atc/poser/crossdresser/figure_selector.hpp) | 46 | Custom TS Clothing Morpher & Transformer | `poser/crossdresser/figure_selector.ts` |
| [ ] Pending | [morph.cpp](file:///p:/Libraries/atc/poser/crossdresser/morph.cpp) | 514 | Custom TS Clothing Morpher & Transformer | `poser/crossdresser/morph.ts` |
| [ ] Pending | [morph.hpp](file:///p:/Libraries/atc/poser/crossdresser/morph.hpp) | 161 | Custom TS Clothing Morpher & Transformer | `poser/crossdresser/morph.ts` |
| [ ] Pending | [morpher.cpp](file:///p:/Libraries/atc/poser/crossdresser/morpher.cpp) | 330 | Custom TS Clothing Morpher & Transformer | `poser/crossdresser/morpher.ts` |
| [ ] Pending | [morpher.hpp](file:///p:/Libraries/atc/poser/crossdresser/morpher.hpp) | 97 | Custom TS Clothing Morpher & Transformer | `poser/crossdresser/morpher.ts` |
| [ ] Pending | [regrouper.cpp](file:///p:/Libraries/atc/poser/crossdresser/regrouper.cpp) | 75 | Custom TS Clothing Morpher & Transformer | `poser/crossdresser/regrouper.ts` |
| [ ] Pending | [regrouper.hpp](file:///p:/Libraries/atc/poser/crossdresser/regrouper.hpp) | 49 | Custom TS Clothing Morpher & Transformer | `poser/crossdresser/regrouper.ts` |
| [ ] Pending | [transformer.hpp](file:///p:/Libraries/atc/poser/crossdresser/transformer.hpp) | 150 | Custom TS Clothing Morpher & Transformer | `poser/crossdresser/transformer.ts` |
| [ ] Pending | [universal_clothing.cpp](file:///p:/Libraries/atc/poser/crossdresser/universal_clothing.cpp) | 313 | Custom TS Clothing Morpher & Transformer | `poser/crossdresser/universal_clothing.ts` |
| [ ] Pending | [universal_clothing.hpp](file:///p:/Libraries/atc/poser/crossdresser/universal_clothing.hpp) | 77 | Custom TS Clothing Morpher & Transformer | `poser/crossdresser/universal_clothing.ts` |
| [ ] Pending | [utility.hpp](file:///p:/Libraries/atc/poser/crossdresser/utility.hpp) | 41 | Custom TS Clothing Morpher & Transformer | `poser/crossdresser/utility.ts` |
| [ ] Pending | [xd3_regrouper.cpp](file:///p:/Libraries/atc/poser/crossdresser/xd3_regrouper.cpp) | 329 | Custom TS Clothing Morpher & Transformer | `poser/crossdresser/xd3_regrouper.ts` |
| [ ] Pending | [xd3_regrouper.hpp](file:///p:/Libraries/atc/poser/crossdresser/xd3_regrouper.hpp) | 64 | Custom TS Clothing Morpher & Transformer | `poser/crossdresser/xd3_regrouper.ts` |
| [ ] Pending | [xd4_regrouper.cpp](file:///p:/Libraries/atc/poser/crossdresser/xd4_regrouper.cpp) | 237 | Custom TS Clothing Morpher & Transformer | `poser/crossdresser/xd4_regrouper.ts` |
| [ ] Pending | [xd4_regrouper.hpp](file:///p:/Libraries/atc/poser/crossdresser/xd4_regrouper.hpp) | 59 | Custom TS Clothing Morpher & Transformer | `poser/crossdresser/xd4_regrouper.ts` |
| [ ] Pending | [xd_transformer.cpp](file:///p:/Libraries/atc/poser/crossdresser/xd_transformer.cpp) | 758 | Custom TS Clothing Morpher & Transformer | `poser/crossdresser/xd_transformer.ts` |
| [ ] Pending | [xd_utility.cpp](file:///p:/Libraries/atc/poser/crossdresser/xd_utility.cpp) | 141 | Custom TS Clothing Morpher & Transformer | `poser/crossdresser/xd_utility.ts` |
| [x] Completed | [node.cpp](file:///p:/Libraries/atc/poser/node.cpp) | 152 | Custom TS Poser AST Node & Serializer | `@atp/poser (core/poser-node.ts & poser-writer.ts)` |
| [x] Completed | [node.hpp](file:///p:/Libraries/atc/poser/node.hpp) | 80 | Custom TS Poser AST Node & Serializer | `@atp/poser (core/poser-node.ts)` |
| [x] Completed | [node_list.cpp](file:///p:/Libraries/atc/poser/node_list.cpp) | 225 | Custom TS Poser AST Node & Serializer | `@atp/poser (core/node-list.ts)` |
| [x] Completed | [node_list.hpp](file:///p:/Libraries/atc/poser/node_list.hpp) | 52 | Custom TS Poser AST Node & Serializer | `@atp/poser (core/node-list.ts)` |
| [x] Completed | [actor.cpp](file:///p:/Libraries/atc/poser/nodes/actor.cpp) | 218 | Custom TS Poser AST Node & Serializer | `@atp/poser (model/actor-node.ts)` |
| [x] Completed | [actor.hpp](file:///p:/Libraries/atc/poser/nodes/actor.hpp) | 69 | Custom TS Poser AST Node & Serializer | `@atp/poser (model/actor-node.ts)` |
| [x] Completed | [channels.cpp](file:///p:/Libraries/atc/poser/nodes/channels.cpp) | 402 | Custom TS Poser AST Node & Serializer | `@atp/poser (model/channels-node.ts)` |
| [x] Completed | [channels.hpp](file:///p:/Libraries/atc/poser/nodes/channels.hpp) | 63 | Custom TS Poser AST Node & Serializer | `@atp/poser (model/channels-node.ts)` |
| [x] Completed | [figure.cpp](file:///p:/Libraries/atc/poser/nodes/figure.cpp) | 186 | Custom TS Poser AST Node & Serializer | `@atp/poser (model/figure-node.ts)` |
| [x] Completed | [figure.hpp](file:///p:/Libraries/atc/poser/nodes/figure.hpp) | 70 | Custom TS Poser AST Node & Serializer | `@atp/poser (model/figure-node.ts)` |
| [x] Completed | [geomcustom.cpp](file:///p:/Libraries/atc/poser/nodes/geomcustom.cpp) | 26 | Custom TS Poser AST Node & Serializer | `@atp/poser (model/geomcustom-node.ts)` |
| [x] Completed | [geomcustom.hpp](file:///p:/Libraries/atc/poser/nodes/geomcustom.hpp) | 24 | Custom TS Poser AST Node & Serializer | `@atp/poser (model/geomcustom-node.ts)` |
| [x] Completed | [groups.cpp](file:///p:/Libraries/atc/poser/nodes/groups.cpp) | 86 | Custom TS Poser AST Node & Serializer | `@atp/poser (model/groups-node.ts)` |
| [x] Completed | [groups.hpp](file:///p:/Libraries/atc/poser/nodes/groups.hpp) | 37 | Custom TS Poser AST Node & Serializer | `@atp/poser (model/groups-node.ts)` |
| [x] Completed | [joint.cpp](file:///p:/Libraries/atc/poser/nodes/joint.cpp) | 262 | Custom TS Poser AST Node & Serializer | `@atp/poser (model/joint-node.ts)` |
| [x] Completed | [joint.hpp](file:///p:/Libraries/atc/poser/nodes/joint.hpp) | 71 | Custom TS Poser AST Node & Serializer | `@atp/poser (model/joint-node.ts)` |
| [x] Completed | [material.cpp](file:///p:/Libraries/atc/poser/nodes/material.cpp) | 122 | Custom TS Poser AST Node & Serializer | `@atp/poser (model/material-node.ts)` |
| [x] Completed | [material.hpp](file:///p:/Libraries/atc/poser/nodes/material.hpp) | 58 | Custom TS Poser AST Node & Serializer | `@atp/poser (model/material-node.ts)` |
| [x] Completed | [prop.cpp](file:///p:/Libraries/atc/poser/nodes/prop.cpp) | 103 | Custom TS Poser AST Node & Serializer | `@atp/poser (model/prop-node.ts)` |
| [x] Completed | [prop.hpp](file:///p:/Libraries/atc/poser/nodes/prop.hpp) | 54 | Custom TS Poser AST Node & Serializer | `@atp/poser (model/prop-node.ts)` |
| [x] Completed | [root.cpp](file:///p:/Libraries/atc/poser/nodes/root.cpp) | 834 | Custom TS Poser AST Node & Serializer | `@atp/poser (model/root-node.ts)` |
| [x] Completed | [root.hpp](file:///p:/Libraries/atc/poser/nodes/root.hpp) | 124 | Custom TS Poser AST Node & Serializer | `@atp/poser (model/root-node.ts)` |
| [x] Completed | [targetgeom.cpp](file:///p:/Libraries/atc/poser/nodes/targetgeom.cpp) | 58 | Custom TS Poser AST Node & Serializer | `@atp/poser (model/targetgeom-node.ts)` |
| [x] Completed | [targetgeom.hpp](file:///p:/Libraries/atc/poser/nodes/targetgeom.hpp) | 43 | Custom TS Poser AST Node & Serializer | `@atp/poser (model/targetgeom-node.ts)` |
| [x] Completed | [vector.hpp](file:///p:/Libraries/atc/poser/nodes/vector.hpp) | 40 | Custom TS Poser AST Node & Serializer | `@atp/poser (model/vector-node.ts)` |
| [x] Completed | [vector_node.cpp](file:///p:/Libraries/atc/poser/nodes/vector_node.cpp) | 78 | Custom TS Poser AST Node & Serializer | `@atp/poser (model/vector-node.ts)` |
| [x] Completed | [weightmap.hpp](file:///p:/Libraries/atc/poser/nodes/weightmap.hpp) | 43 | Custom TS Poser AST Node & Serializer | `@atp/poser (model/weightmap-node.ts)` |
| [x] Completed | [weightmap_node.cpp](file:///p:/Libraries/atc/poser/nodes/weightmap_node.cpp) | 149 | Custom TS Poser AST Node & Serializer | `@atp/poser (model/weightmap-node.ts)` |
| [x] Completed | [poser_node.cpp](file:///p:/Libraries/atc/poser/poser_node.cpp) | 416 | Custom TS Poser AST Node & Serializer | `@atp/poser (core/poser-node.ts & poser-writer.ts)` |
| [x] Completed | [poser_utility.cpp](file:///p:/Libraries/atc/poser/poser_utility.cpp) | 397 | Custom TS Poser Rigging Nodes | `@atp/poser (core/path-resolver.ts)` |
| [x] Completed | [poser_utility.hpp](file:///p:/Libraries/atc/poser/poser_utility.hpp) | 77 | Custom TS Poser Rigging Nodes | `@atp/poser (core/path-resolver.ts)` |
| [x] Completed | [weightmap.cpp](file:///p:/Libraries/atc/poser/weightmap.cpp) | 110 | Custom TS Poser Rigging Nodes | `@atp/poser (model/weightmap.ts)` |
| [x] Completed | [weightmap.hpp](file:///p:/Libraries/atc/poser/weightmap.hpp) | 51 | Custom TS Poser Rigging Nodes | `@atp/poser (model/weightmap.ts)` |

### Module `qt` (17 files, 711 LOC)

| Status | C++ Source File | LOC | Strategy | Target TypeScript Mapping |
| :---: | :--- | :---: | :--- | :--- |
| [X] Obsolete | [gradient.cpp](file:///p:/Libraries/atc/qt/gradient.cpp) | 43 | Omitted (Desktop Qt GUI widgets & dialogs) | `Web UI / Event Emitter` |
| [X] Obsolete | [gradient.hpp](file:///p:/Libraries/atc/qt/gradient.hpp) | 25 | Omitted (Desktop Qt GUI widgets & dialogs) | `Web UI / Event Emitter` |
| [X] Obsolete | [logger.hpp](file:///p:/Libraries/atc/qt/logger.hpp) | 3 | Omitted (Desktop Qt GUI widgets & dialogs) | `Web UI / Event Emitter` |
| [X] Obsolete | [free_camera_controller.cpp](file:///p:/Libraries/atc/qt/ogre/free_camera_controller.cpp) | 154 | Omitted (Desktop Qt GUI widgets & dialogs) | `Web UI / Event Emitter` |
| [X] Obsolete | [free_camera_controller.hpp](file:///p:/Libraries/atc/qt/ogre/free_camera_controller.hpp) | 49 | Omitted (Desktop Qt GUI widgets & dialogs) | `Web UI / Event Emitter` |
| [X] Obsolete | [ogre_widget.cpp](file:///p:/Libraries/atc/qt/ogre/ogre_widget.cpp) | 81 | Omitted (Desktop Qt GUI widgets & dialogs) | `Web UI / Event Emitter` |
| [X] Obsolete | [widget.hpp](file:///p:/Libraries/atc/qt/ogre/widget.hpp) | 45 | Omitted (Desktop Qt GUI widgets & dialogs) | `Web UI / Event Emitter` |
| [X] Obsolete | [signal_logger.cpp](file:///p:/Libraries/atc/qt/signal_logger.cpp) | 21 | Omitted (Desktop Qt GUI widgets & dialogs) | `Web UI / Event Emitter` |
| [X] Obsolete | [signal_logger.hpp](file:///p:/Libraries/atc/qt/signal_logger.hpp) | 31 | Omitted (Desktop Qt GUI widgets & dialogs) | `Web UI / Event Emitter` |
| [X] Obsolete | [simple_thread.cpp](file:///p:/Libraries/atc/qt/simple_thread.cpp) | 34 | Omitted (Desktop Qt GUI widgets & dialogs) | `Web UI / Event Emitter` |
| [X] Obsolete | [simple_thread.hpp](file:///p:/Libraries/atc/qt/simple_thread.hpp) | 32 | Omitted (Desktop Qt GUI widgets & dialogs) | `Web UI / Event Emitter` |
| [X] Obsolete | [splash_logger.cpp](file:///p:/Libraries/atc/qt/splash_logger.cpp) | 39 | Omitted (Desktop Qt GUI widgets & dialogs) | `Web UI / Event Emitter` |
| [X] Obsolete | [splash_logger.hpp](file:///p:/Libraries/atc/qt/splash_logger.hpp) | 37 | Omitted (Desktop Qt GUI widgets & dialogs) | `Web UI / Event Emitter` |
| [X] Obsolete | [status_bar_logger.cpp](file:///p:/Libraries/atc/qt/status_bar_logger.cpp) | 27 | Omitted (Desktop Qt GUI widgets & dialogs) | `Web UI / Event Emitter` |
| [X] Obsolete | [status_bar_logger.hpp](file:///p:/Libraries/atc/qt/status_bar_logger.hpp) | 31 | Omitted (Desktop Qt GUI widgets & dialogs) | `Web UI / Event Emitter` |
| [X] Obsolete | [text_edit_logger.cpp](file:///p:/Libraries/atc/qt/text_edit_logger.cpp) | 28 | Omitted (Desktop Qt GUI widgets & dialogs) | `Web UI / Event Emitter` |
| [X] Obsolete | [text_edit_logger.hpp](file:///p:/Libraries/atc/qt/text_edit_logger.hpp) | 31 | Omitted (Desktop Qt GUI widgets & dialogs) | `Web UI / Event Emitter` |

---

## Tier 7: Procedural Generation Systems

### Module `alchemy` (84 files, 6,596 LOC)

| Status | C++ Source File | LOC | Strategy | Target TypeScript Mapping |
| :---: | :--- | :---: | :--- | :--- |
| [ ] Pending | [adaptive_landscape.cpp](file:///p:/Libraries/atc/alchemy/adaptive_landscape.cpp) | 403 | Custom TypeScript Port | `alchemy/adaptive_landscape.ts` |
| [ ] Pending | [adaptive_landscape.hpp](file:///p:/Libraries/atc/alchemy/adaptive_landscape.hpp) | 164 | Custom TypeScript Port | `alchemy/adaptive_landscape.ts` |
| [ ] Pending | [adaptive_landscape_comparators.cpp](file:///p:/Libraries/atc/alchemy/adaptive_landscape_comparators.cpp) | 17 | Custom TypeScript Port | `alchemy/adaptive_landscape_comparators.ts` |
| [ ] Pending | [adaptive_landscape_node.cpp](file:///p:/Libraries/atc/alchemy/adaptive_landscape_node.cpp) | 240 | Custom TypeScript Port | `alchemy/adaptive_landscape_node.ts` |
| [ ] Pending | [alchemy_heightmap.cpp](file:///p:/Libraries/atc/alchemy/alchemy_heightmap.cpp) | 0 | Custom TypeScript Port | `alchemy/alchemy_heightmap.ts` |
| [ ] Pending | [heightmap.hpp](file:///p:/Libraries/atc/alchemy/heightmap.hpp) | 28 | Custom TypeScript Port | `alchemy/heightmap.ts` |
| [ ] Pending | [infinite_landscape.cpp](file:///p:/Libraries/atc/alchemy/infinite_landscape.cpp) | 211 | Custom TypeScript Port | `alchemy/infinite_landscape.ts` |
| [ ] Pending | [infinite_landscape.hpp](file:///p:/Libraries/atc/alchemy/infinite_landscape.hpp) | 91 | Custom TypeScript Port | `alchemy/infinite_landscape.ts` |
| [ ] Pending | [lisp_heightmap.cpp](file:///p:/Libraries/atc/alchemy/lisp_heightmap.cpp) | 50 | Custom TypeScript Port | `alchemy/lisp_heightmap.ts` |
| [ ] Pending | [lisp_heightmap.hpp](file:///p:/Libraries/atc/alchemy/lisp_heightmap.hpp) | 28 | Custom TypeScript Port | `alchemy/lisp_heightmap.ts` |
| [ ] Pending | [abstract_node.hpp](file:///p:/Libraries/atc/alchemy/lsystem/abstract_node.hpp) | 76 | Custom TypeScript Port | `alchemy/abstract_node.ts` |
| [ ] Pending | [atom.hpp](file:///p:/Libraries/atc/alchemy/lsystem/atom.hpp) | 37 | Custom TypeScript Port | `alchemy/atom.ts` |
| [ ] Pending | [environment.hpp](file:///p:/Libraries/atc/alchemy/lsystem/environment.hpp) | 101 | Custom TypeScript Port | `alchemy/environment.ts` |
| [ ] Pending | [finalizer.hpp](file:///p:/Libraries/atc/alchemy/lsystem/finalizer.hpp) | 33 | Custom TypeScript Port | `alchemy/finalizer.ts` |
| [ ] Pending | [lsys_fin_poser_prop.cpp](file:///p:/Libraries/atc/alchemy/lsystem/finalizer/lsys_fin_poser_prop.cpp) | 59 | Custom TypeScript Port | `alchemy/lsys_fin_poser_prop.ts` |
| [ ] Pending | [lsys_fin_wavefront.cpp](file:///p:/Libraries/atc/alchemy/lsystem/finalizer/lsys_fin_wavefront.cpp) | 49 | Custom TypeScript Port | `alchemy/lsys_fin_wavefront.ts` |
| [ ] Pending | [poser_prop.hpp](file:///p:/Libraries/atc/alchemy/lsystem/finalizer/poser_prop.hpp) | 29 | Custom TypeScript Port | `alchemy/poser_prop.ts` |
| [ ] Pending | [wavefront.hpp](file:///p:/Libraries/atc/alchemy/lsystem/finalizer/wavefront.hpp) | 29 | Custom TypeScript Port | `alchemy/wavefront.ts` |
| [ ] Pending | [generator.hpp](file:///p:/Libraries/atc/alchemy/lsystem/generator.hpp) | 33 | Custom TypeScript Port | `alchemy/generator.ts` |
| [ ] Pending | [geometry.hpp](file:///p:/Libraries/atc/alchemy/lsystem/generator/geometry.hpp) | 82 | Custom TypeScript Port | `alchemy/geometry.ts` |
| [ ] Pending | [landscape.hpp](file:///p:/Libraries/atc/alchemy/lsystem/generator/geometry/landscape.hpp) | 34 | Custom TypeScript Port | `alchemy/landscape.ts` |
| [ ] Pending | [leaf.hpp](file:///p:/Libraries/atc/alchemy/lsystem/generator/geometry/leaf.hpp) | 34 | Custom TypeScript Port | `alchemy/leaf.ts` |
| [ ] Pending | [lsys_gen_landscape.cpp](file:///p:/Libraries/atc/alchemy/lsystem/generator/geometry/lsys_gen_landscape.cpp) | 61 | Custom TypeScript Port | `alchemy/lsys_gen_landscape.ts` |
| [ ] Pending | [lsys_gen_leaf.cpp](file:///p:/Libraries/atc/alchemy/lsystem/generator/geometry/lsys_gen_leaf.cpp) | 60 | Custom TypeScript Port | `alchemy/lsys_gen_leaf.ts` |
| [ ] Pending | [lsys_gen_plane.cpp](file:///p:/Libraries/atc/alchemy/lsystem/generator/geometry/lsys_gen_plane.cpp) | 50 | Custom TypeScript Port | `alchemy/lsys_gen_plane.ts` |
| [ ] Pending | [lsys_gen_sphere.cpp](file:///p:/Libraries/atc/alchemy/lsystem/generator/geometry/lsys_gen_sphere.cpp) | 42 | Custom TypeScript Port | `alchemy/lsys_gen_sphere.ts` |
| [ ] Pending | [lsys_gen_spline.cpp](file:///p:/Libraries/atc/alchemy/lsystem/generator/geometry/lsys_gen_spline.cpp) | 58 | Custom TypeScript Port | `alchemy/lsys_gen_spline.ts` |
| [ ] Pending | [plane.hpp](file:///p:/Libraries/atc/alchemy/lsystem/generator/geometry/plane.hpp) | 34 | Custom TypeScript Port | `alchemy/plane.ts` |
| [ ] Pending | [sphere.hpp](file:///p:/Libraries/atc/alchemy/lsystem/generator/geometry/sphere.hpp) | 34 | Custom TypeScript Port | `alchemy/sphere.ts` |
| [ ] Pending | [spline.hpp](file:///p:/Libraries/atc/alchemy/lsystem/generator/geometry/spline.hpp) | 34 | Custom TypeScript Port | `alchemy/spline.ts` |
| [ ] Pending | [lsys_gen_geom.cpp](file:///p:/Libraries/atc/alchemy/lsystem/generator/lsys_gen_geom.cpp) | 156 | Custom TypeScript Port | `alchemy/lsys_gen_geom.ts` |
| [ ] Pending | [lsys_gen_poser_bone.cpp](file:///p:/Libraries/atc/alchemy/lsystem/generator/lsys_gen_poser_bone.cpp) | 41 | Custom TypeScript Port | `alchemy/lsys_gen_poser_bone.ts` |
| [ ] Pending | [lsys_gen_poser_prop.cpp](file:///p:/Libraries/atc/alchemy/lsystem/generator/lsys_gen_poser_prop.cpp) | 142 | Custom TypeScript Port | `alchemy/lsys_gen_poser_prop.ts` |
| [ ] Pending | [poser_bone.hpp](file:///p:/Libraries/atc/alchemy/lsystem/generator/poser_bone.hpp) | 36 | Custom TypeScript Port | `alchemy/poser_bone.ts` |
| [ ] Pending | [poser_prop.hpp](file:///p:/Libraries/atc/alchemy/lsystem/generator/poser_prop.hpp) | 49 | Custom TypeScript Port | `alchemy/poser_prop.ts` |
| [ ] Pending | [initializer.hpp](file:///p:/Libraries/atc/alchemy/lsystem/initializer.hpp) | 33 | Custom TypeScript Port | `alchemy/initializer.ts` |
| [ ] Pending | [branch.hpp](file:///p:/Libraries/atc/alchemy/lsystem/initializer/branch.hpp) | 30 | Custom TypeScript Port | `alchemy/branch.ts` |
| [ ] Pending | [lsys_branch_init.cpp](file:///p:/Libraries/atc/alchemy/lsystem/initializer/lsys_branch_init.cpp) | 91 | Custom TypeScript Port | `alchemy/lsys_branch_init.ts` |
| [ ] Pending | [lsys_random_init.cpp](file:///p:/Libraries/atc/alchemy/lsystem/initializer/lsys_random_init.cpp) | 73 | Custom TypeScript Port | `alchemy/lsys_random_init.ts` |
| [ ] Pending | [randomize.hpp](file:///p:/Libraries/atc/alchemy/lsystem/initializer/randomize.hpp) | 30 | Custom TypeScript Port | `alchemy/randomize.ts` |
| [ ] Pending | [lsys_system.cpp](file:///p:/Libraries/atc/alchemy/lsystem/lsys_system.cpp) | 22 | Custom TypeScript Port | `alchemy/lsys_system.ts` |
| [ ] Pending | [lsystem.cpp](file:///p:/Libraries/atc/alchemy/lsystem/lsystem.cpp) | 171 | Custom TypeScript Port | `alchemy/lsystem.ts` |
| [ ] Pending | [lsystem.hpp](file:///p:/Libraries/atc/alchemy/lsystem/lsystem.hpp) | 57 | Custom TypeScript Port | `alchemy/lsystem.ts` |
| [ ] Pending | [lsystem_abstract_node.cpp](file:///p:/Libraries/atc/alchemy/lsystem/lsystem_abstract_node.cpp) | 280 | Custom TypeScript Port | `alchemy/lsystem_abstract_node.ts` |
| [ ] Pending | [lsystem_atom.cpp](file:///p:/Libraries/atc/alchemy/lsystem/lsystem_atom.cpp) | 44 | Custom TypeScript Port | `alchemy/lsystem_atom.ts` |
| [ ] Pending | [lsystem_environment.cpp](file:///p:/Libraries/atc/alchemy/lsystem/lsystem_environment.cpp) | 253 | Custom TypeScript Port | `alchemy/lsystem_environment.ts` |
| [ ] Pending | [lsystem_finalizer.cpp](file:///p:/Libraries/atc/alchemy/lsystem/lsystem_finalizer.cpp) | 21 | Custom TypeScript Port | `alchemy/lsystem_finalizer.ts` |
| [ ] Pending | [lsystem_generator.cpp](file:///p:/Libraries/atc/alchemy/lsystem/lsystem_generator.cpp) | 21 | Custom TypeScript Port | `alchemy/lsystem_generator.ts` |
| [ ] Pending | [lsystem_initializer.cpp](file:///p:/Libraries/atc/alchemy/lsystem/lsystem_initializer.cpp) | 21 | Custom TypeScript Port | `alchemy/lsystem_initializer.ts` |
| [ ] Pending | [lsystem_node.cpp](file:///p:/Libraries/atc/alchemy/lsystem/lsystem_node.cpp) | 57 | Custom TypeScript Port | `alchemy/lsystem_node.ts` |
| [ ] Pending | [lsystem_processor.cpp](file:///p:/Libraries/atc/alchemy/lsystem/lsystem_processor.cpp) | 21 | Custom TypeScript Port | `alchemy/lsystem_processor.ts` |
| [ ] Pending | [lsystem_property.cpp](file:///p:/Libraries/atc/alchemy/lsystem/lsystem_property.cpp) | 451 | Custom TypeScript Port | `alchemy/lsystem_property.ts` |
| [ ] Pending | [lsystem_registry.cpp](file:///p:/Libraries/atc/alchemy/lsystem/lsystem_registry.cpp) | 128 | Custom TypeScript Port | `alchemy/lsystem_registry.ts` |
| [ ] Pending | [node.hpp](file:///p:/Libraries/atc/alchemy/lsystem/node.hpp) | 45 | Custom TypeScript Port | `alchemy/node.ts` |
| [ ] Pending | [processor.hpp](file:///p:/Libraries/atc/alchemy/lsystem/processor.hpp) | 34 | Custom TypeScript Port | `alchemy/processor.ts` |
| [ ] Pending | [array.hpp](file:///p:/Libraries/atc/alchemy/lsystem/processor/array.hpp) | 41 | Custom TypeScript Port | `alchemy/array.ts` |
| [ ] Pending | [box.hpp](file:///p:/Libraries/atc/alchemy/lsystem/processor/box.hpp) | 51 | Custom TypeScript Port | `alchemy/box.ts` |
| [ ] Pending | [branch.hpp](file:///p:/Libraries/atc/alchemy/lsystem/processor/branch.hpp) | 35 | Custom TypeScript Port | `alchemy/branch.ts` |
| [ ] Pending | [compound.hpp](file:///p:/Libraries/atc/alchemy/lsystem/processor/compound.hpp) | 33 | Custom TypeScript Port | `alchemy/compound.ts` |
| [ ] Pending | [grid.hpp](file:///p:/Libraries/atc/alchemy/lsystem/processor/grid.hpp) | 34 | Custom TypeScript Port | `alchemy/grid.ts` |
| [ ] Pending | [leaf.hpp](file:///p:/Libraries/atc/alchemy/lsystem/processor/leaf.hpp) | 32 | Custom TypeScript Port | `alchemy/leaf.ts` |
| [ ] Pending | [lsys_array_processor.cpp](file:///p:/Libraries/atc/alchemy/lsystem/processor/lsys_array_processor.cpp) | 143 | Custom TypeScript Port | `alchemy/lsys_array_processor.ts` |
| [ ] Pending | [lsys_box_processor.cpp](file:///p:/Libraries/atc/alchemy/lsystem/processor/lsys_box_processor.cpp) | 101 | Custom TypeScript Port | `alchemy/lsys_box_processor.ts` |
| [ ] Pending | [lsys_branch_processor.cpp](file:///p:/Libraries/atc/alchemy/lsystem/processor/lsys_branch_processor.cpp) | 219 | Custom TypeScript Port | `alchemy/lsys_branch_processor.ts` |
| [ ] Pending | [lsys_compound_processor.cpp](file:///p:/Libraries/atc/alchemy/lsystem/processor/lsys_compound_processor.cpp) | 42 | Custom TypeScript Port | `alchemy/lsys_compound_processor.ts` |
| [ ] Pending | [lsys_grid_processor.cpp](file:///p:/Libraries/atc/alchemy/lsystem/processor/lsys_grid_processor.cpp) | 69 | Custom TypeScript Port | `alchemy/lsys_grid_processor.ts` |
| [ ] Pending | [lsys_leaf_processor.cpp](file:///p:/Libraries/atc/alchemy/lsystem/processor/lsys_leaf_processor.cpp) | 102 | Custom TypeScript Port | `alchemy/lsys_leaf_processor.ts` |
| [ ] Pending | [lsys_rosette_processor.cpp](file:///p:/Libraries/atc/alchemy/lsystem/processor/lsys_rosette_processor.cpp) | 121 | Custom TypeScript Port | `alchemy/lsys_rosette_processor.ts` |
| [ ] Pending | [lsys_scatter_processor.cpp](file:///p:/Libraries/atc/alchemy/lsystem/processor/lsys_scatter_processor.cpp) | 60 | Custom TypeScript Port | `alchemy/lsys_scatter_processor.ts` |
| [ ] Pending | [rosette.hpp](file:///p:/Libraries/atc/alchemy/lsystem/processor/rosette.hpp) | 34 | Custom TypeScript Port | `alchemy/rosette.ts` |
| [ ] Pending | [scatter.hpp](file:///p:/Libraries/atc/alchemy/lsystem/processor/scatter.hpp) | 34 | Custom TypeScript Port | `alchemy/scatter.ts` |
| [ ] Pending | [property.hpp](file:///p:/Libraries/atc/alchemy/lsystem/property.hpp) | 144 | Custom TypeScript Port | `alchemy/property.ts` |
| [ ] Pending | [registry.hpp](file:///p:/Libraries/atc/alchemy/lsystem/registry.hpp) | 54 | Custom TypeScript Port | `alchemy/registry.ts` |
| [ ] Pending | [system.hpp](file:///p:/Libraries/atc/alchemy/lsystem/system.hpp) | 30 | Custom TypeScript Port | `alchemy/system.ts` |
| [ ] Pending | [point_index.cpp](file:///p:/Libraries/atc/alchemy/point_index.cpp) | 71 | Custom TypeScript Port | `alchemy/point_index.ts` |
| [ ] Pending | [point_index.hpp](file:///p:/Libraries/atc/alchemy/point_index.hpp) | 39 | Custom TypeScript Port | `alchemy/point_index.ts` |
| [ ] Pending | [raw_heightmap.cpp](file:///p:/Libraries/atc/alchemy/raw_heightmap.cpp) | 78 | Custom TypeScript Port | `alchemy/raw_heightmap.ts` |
| [ ] Pending | [raw_heightmap.hpp](file:///p:/Libraries/atc/alchemy/raw_heightmap.hpp) | 39 | Custom TypeScript Port | `alchemy/raw_heightmap.ts` |
| [ ] Pending | [bone.cpp](file:///p:/Libraries/atc/alchemy/rigging/bone.cpp) | 175 | Custom TypeScript Port | `alchemy/bone.ts` |
| [ ] Pending | [bone.hpp](file:///p:/Libraries/atc/alchemy/rigging/bone.hpp) | 73 | Custom TypeScript Port | `alchemy/bone.ts` |
| [ ] Pending | [skeleton.cpp](file:///p:/Libraries/atc/alchemy/rigging/skeleton.cpp) | 52 | Custom TypeScript Port | `alchemy/skeleton.ts` |
| [ ] Pending | [skeleton.hpp](file:///p:/Libraries/atc/alchemy/rigging/skeleton.hpp) | 35 | Custom TypeScript Port | `alchemy/skeleton.ts` |
| [ ] Pending | [skinweights.cpp](file:///p:/Libraries/atc/alchemy/rigging/skinweights.cpp) | 96 | Custom TypeScript Port | `alchemy/skinweights.ts` |
| [ ] Pending | [skinweights.hpp](file:///p:/Libraries/atc/alchemy/rigging/skinweights.hpp) | 51 | Custom TypeScript Port | `alchemy/skinweights.ts` |

---

## Tier 8: Graphics Synthesis & Hardware Platforms

### Module `graphics` (41 files, 4,498 LOC)

| Status | C++ Source File | LOC | Strategy | Target TypeScript Mapping |
| :---: | :--- | :---: | :--- | :--- |
| [ ] Pending | [flatter.cpp](file:///p:/Libraries/atc/graphics/2d/flatter.cpp) | 310 | Custom TypeScript Port | `graphics/flatter.ts` |
| [ ] Pending | [flatter.hpp](file:///p:/Libraries/atc/graphics/2d/flatter.hpp) | 89 | Custom TypeScript Port | `graphics/flatter.ts` |
| [ ] Pending | [3d.hpp](file:///p:/Libraries/atc/graphics/3d.hpp) | 16 | Custom TypeScript Port | `graphics/3d.ts` |
| [ ] Pending | [procedural.hpp](file:///p:/Libraries/atc/graphics/procedural.hpp) | 10 | Custom TypeScript Port | `graphics/procedural.ts` |
| [ ] Pending | [adaptive_heightmap.cpp](file:///p:/Libraries/atc/graphics/procedural/awe/adaptive_heightmap.cpp) | 367 | Custom TypeScript Port | `graphics/adaptive_heightmap.ts` |
| [ ] Pending | [adaptive_heightmap.hpp](file:///p:/Libraries/atc/graphics/procedural/awe/adaptive_heightmap.hpp) | 121 | Custom TypeScript Port | `graphics/adaptive_heightmap.ts` |
| [ ] Pending | [awe.hpp](file:///p:/Libraries/atc/graphics/procedural/awe/awe.hpp) | 13 | Custom TypeScript Port | `graphics/awe.ts` |
| [ ] Pending | [awe_heightmap.cpp](file:///p:/Libraries/atc/graphics/procedural/awe/awe_heightmap.cpp) | 114 | Custom TypeScript Port | `graphics/awe_heightmap.ts` |
| [ ] Pending | [function.cpp](file:///p:/Libraries/atc/graphics/procedural/awe/function.cpp) | 357 | Custom TypeScript Port | `graphics/function.ts` |
| [ ] Pending | [function.hpp](file:///p:/Libraries/atc/graphics/procedural/awe/function.hpp) | 92 | Custom TypeScript Port | `graphics/function.ts` |
| [ ] Pending | [heightmap.hpp](file:///p:/Libraries/atc/graphics/procedural/awe/heightmap.hpp) | 45 | Custom TypeScript Port | `graphics/heightmap.ts` |
| [ ] Pending | [value.cpp](file:///p:/Libraries/atc/graphics/procedural/awe/value.cpp) | 123 | Custom TypeScript Port | `graphics/value.ts` |
| [ ] Pending | [value.hpp](file:///p:/Libraries/atc/graphics/procedural/awe/value.hpp) | 49 | Custom TypeScript Port | `graphics/value.ts` |
| [ ] Pending | [vm.cpp](file:///p:/Libraries/atc/graphics/procedural/awe/vm.cpp) | 176 | Custom TypeScript Port | `graphics/vm.ts` |
| [ ] Pending | [vm.hpp](file:///p:/Libraries/atc/graphics/procedural/awe/vm.hpp) | 58 | Custom TypeScript Port | `graphics/vm.ts` |
| [ ] Pending | [composite.cpp](file:///p:/Libraries/atc/graphics/procedural/composite.cpp) | 47 | Custom TypeScript Port | `graphics/composite.ts` |
| [ ] Pending | [composite.hpp](file:///p:/Libraries/atc/graphics/procedural/composite.hpp) | 34 | Custom TypeScript Port | `graphics/composite.ts` |
| [ ] Pending | [composite_noise.hpp](file:///p:/Libraries/atc/graphics/procedural/composite_noise.hpp) | 42 | Custom TypeScript Port | `graphics/composite_noise.ts` |
| [ ] Pending | [dust.hpp](file:///p:/Libraries/atc/graphics/procedural/dust.hpp) | 7 | Custom TypeScript Port | `graphics/dust.ts` |
| [ ] Pending | [func3d.hpp](file:///p:/Libraries/atc/graphics/procedural/func3d.hpp) | 19 | Custom TypeScript Port | `graphics/func3d.ts` |
| [ ] Pending | [l_system.cpp](file:///p:/Libraries/atc/graphics/procedural/l_system.cpp) | 28 | Custom TypeScript Port | `graphics/l_system.ts` |
| [ ] Pending | [l_system.hpp](file:///p:/Libraries/atc/graphics/procedural/l_system.hpp) | 379 | Custom TypeScript Port | `graphics/l_system.ts` |
| [ ] Pending | [condition.cpp](file:///p:/Libraries/atc/graphics/procedural/l_systems/condition.cpp) | 65 | Custom TypeScript Port | `graphics/condition.ts` |
| [ ] Pending | [equation.cpp](file:///p:/Libraries/atc/graphics/procedural/l_systems/equation.cpp) | 118 | Custom TypeScript Port | `graphics/equation.ts` |
| [ ] Pending | [expression.cpp](file:///p:/Libraries/atc/graphics/procedural/l_systems/expression.cpp) | 24 | Custom TypeScript Port | `graphics/expression.ts` |
| [ ] Pending | [functions.cpp](file:///p:/Libraries/atc/graphics/procedural/l_systems/functions.cpp) | 80 | Custom TypeScript Port | `graphics/functions.ts` |
| [ ] Pending | [geometry.cpp](file:///p:/Libraries/atc/graphics/procedural/l_systems/geometry.cpp) | 161 | Custom TypeScript Port | `graphics/geometry.ts` |
| [ ] Pending | [l_system_equation.cpp](file:///p:/Libraries/atc/graphics/procedural/l_systems/l_system_equation.cpp) | 118 | Custom TypeScript Port | `graphics/l_system_equation.ts` |
| [ ] Pending | [l_system_functions.cpp](file:///p:/Libraries/atc/graphics/procedural/l_systems/l_system_functions.cpp) | 79 | Custom TypeScript Port | `graphics/l_system_functions.ts` |
| [ ] Pending | [l_system_geometry.cpp](file:///p:/Libraries/atc/graphics/procedural/l_systems/l_system_geometry.cpp) | 160 | Custom TypeScript Port | `graphics/l_system_geometry.ts` |
| [ ] Pending | [l_system_node.cpp](file:///p:/Libraries/atc/graphics/procedural/l_systems/l_system_node.cpp) | 142 | Custom TypeScript Port | `graphics/l_system_node.ts` |
| [ ] Pending | [l_system_object.cpp](file:///p:/Libraries/atc/graphics/procedural/l_systems/l_system_object.cpp) | 89 | Custom TypeScript Port | `graphics/l_system_object.ts` |
| [ ] Pending | [node.cpp](file:///p:/Libraries/atc/graphics/procedural/l_systems/node.cpp) | 143 | Custom TypeScript Port | `graphics/node.ts` |
| [ ] Pending | [node_creator.cpp](file:///p:/Libraries/atc/graphics/procedural/l_systems/node_creator.cpp) | 179 | Custom TypeScript Port | `graphics/node_creator.ts` |
| [ ] Pending | [object.cpp](file:///p:/Libraries/atc/graphics/procedural/l_systems/object.cpp) | 90 | Custom TypeScript Port | `graphics/object.ts` |
| [ ] Pending | [parser.hpp](file:///p:/Libraries/atc/graphics/procedural/l_systems/parser.hpp) | 160 | Custom TypeScript Port | `graphics/parser.ts` |
| [ ] Pending | [property.cpp](file:///p:/Libraries/atc/graphics/procedural/l_systems/property.cpp) | 24 | Custom TypeScript Port | `graphics/property.ts` |
| [ ] Pending | [rule_list.cpp](file:///p:/Libraries/atc/graphics/procedural/l_systems/rule_list.cpp) | 115 | Custom TypeScript Port | `graphics/rule_list.ts` |
| [ ] Pending | [transform_rule.cpp](file:///p:/Libraries/atc/graphics/procedural/l_systems/transform_rule.cpp) | 63 | Custom TypeScript Port | `graphics/transform_rule.ts` |
| [ ] Pending | [perlin_noise.cpp](file:///p:/Libraries/atc/graphics/procedural/perlin_noise.cpp) | 130 | Custom TypeScript Port | `graphics/perlin_noise.ts` |
| [ ] Pending | [perlin_noise.hpp](file:///p:/Libraries/atc/graphics/procedural/perlin_noise.hpp) | 62 | Custom TypeScript Port | `graphics/perlin_noise.ts` |

### Module `vc` (2 files, 45 LOC)

| Status | C++ Source File | LOC | Strategy | Target TypeScript Mapping |
| :---: | :--- | :---: | :--- | :--- |
| [X] Obsolete | [string.cpp](file:///p:/Libraries/atc/vc/string.cpp) | 27 | Omitted (C++/CLI Microsoft runtime interop) | `None` |
| [X] Obsolete | [string.hpp](file:///p:/Libraries/atc/vc/string.hpp) | 18 | Omitted (C++/CLI Microsoft runtime interop) | `None` |

### Module `windows` (14 files, 944 LOC)

| Status | C++ Source File | LOC | Strategy | Target TypeScript Mapping |
| :---: | :--- | :---: | :--- | :--- |
| [X] Obsolete | [context_menu.hpp](file:///p:/Libraries/atc/windows/context_menu.hpp) | 8 | Omitted (Win32 COM context menu & Kinect SDK) | `None (or native addon)` |
| [X] Obsolete | [base.cpp](file:///p:/Libraries/atc/windows/context_menu/base.cpp) | 105 | Omitted (Win32 COM context menu & Kinect SDK) | `None (or native addon)` |
| [X] Obsolete | [base.hpp](file:///p:/Libraries/atc/windows/context_menu/base.hpp) | 56 | Omitted (Win32 COM context menu & Kinect SDK) | `None (or native addon)` |
| [X] Obsolete | [command.cpp](file:///p:/Libraries/atc/windows/context_menu/command.cpp) | 81 | Omitted (Win32 COM context menu & Kinect SDK) | `None (or native addon)` |
| [X] Obsolete | [command.hpp](file:///p:/Libraries/atc/windows/context_menu/command.hpp) | 54 | Omitted (Win32 COM context menu & Kinect SDK) | `None (or native addon)` |
| [X] Obsolete | [stdafx.h](file:///p:/Libraries/atc/windows/context_menu/stdafx.h) | 46 | Omitted (Win32 COM context menu & Kinect SDK) | `None (or native addon)` |
| [X] Obsolete | [sub_menu.cpp](file:///p:/Libraries/atc/windows/context_menu/sub_menu.cpp) | 74 | Omitted (Win32 COM context menu & Kinect SDK) | `None (or native addon)` |
| [X] Obsolete | [sub_menu.hpp](file:///p:/Libraries/atc/windows/context_menu/sub_menu.hpp) | 44 | Omitted (Win32 COM context menu & Kinect SDK) | `None (or native addon)` |
| [X] Obsolete | [kinect.cpp](file:///p:/Libraries/atc/windows/kinect.cpp) | 38 | Omitted (Win32 COM context menu & Kinect SDK) | `None (or native addon)` |
| [X] Obsolete | [kinect.hpp](file:///p:/Libraries/atc/windows/kinect.hpp) | 19 | Omitted (Win32 COM context menu & Kinect SDK) | `None (or native addon)` |
| [X] Obsolete | [sensor.cpp](file:///p:/Libraries/atc/windows/kinect/sensor.cpp) | 151 | Omitted (Win32 COM context menu & Kinect SDK) | `None (or native addon)` |
| [X] Obsolete | [sensor.hpp](file:///p:/Libraries/atc/windows/kinect/sensor.hpp) | 54 | Omitted (Win32 COM context menu & Kinect SDK) | `None (or native addon)` |
| [X] Obsolete | [skeleton.cpp](file:///p:/Libraries/atc/windows/kinect/skeleton.cpp) | 145 | Omitted (Win32 COM context menu & Kinect SDK) | `None (or native addon)` |
| [X] Obsolete | [skeleton.hpp](file:///p:/Libraries/atc/windows/kinect/skeleton.hpp) | 69 | Omitted (Win32 COM context menu & Kinect SDK) | `None (or native addon)` |

---