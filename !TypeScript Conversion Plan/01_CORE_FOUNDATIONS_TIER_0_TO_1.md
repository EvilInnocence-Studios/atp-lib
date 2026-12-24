# 01. Core Foundations (Tiers 0 & 1)

## 1. Scope & Objectives

Tiers 0 and 1 establish the bedrock of the entire TypeScript port. They have **zero internal dependencies** on spatial engines, file formats, or procedural generators. Once these modules are ported and verified:
- Mathematical primitives (`Vector`, `Matrix`, `AffineTransform`) can be used with full type safety across all geometric and algorithmic modules.
- String, container, and utility functions eliminate all redundant helper code.
- Core serialization and status contracts (`ISerializable`, `ISavable`, `IStatusMonitor`) are firmly locked down.

---

## 2. Tier 0: Pure Leaf Modules (15 Files, ~1,080 LOC)

### 2.1 `utility`
- **C++ Source**: [utility/typedefs.hpp](file:///p:/Libraries/atc/utility/typedefs.hpp) (44 lines).
- **Functionality**: Basic type aliases, pair hashing templates (`std::pair`), and indexed wrappers.
- **TypeScript Port Design**:
  - Export common TypeScript generic interfaces and utility types:
    ```typescript
    export type Pair<A, B> = [A, B];
    export interface Indexed<T> {
      index: number;
      value: T;
    }
    export type Nullable<T> = T | null;
    ```

### 2.2 `string` (Core Modules)
- **C++ Source**:
  - [string/utility.hpp](file:///p:/Libraries/atc/string/utility.hpp) / [utility.cpp](file:///p:/Libraries/atc/string/utility.cpp)
  - [string/file_name.hpp](file:///p:/Libraries/atc/string/file_name.hpp) / [file_name .cpp](file:///p:/Libraries/atc/string/file_name%20.cpp)
  - [string/validation.hpp](file:///p:/Libraries/atc/string/validation.hpp) / [validation.cpp](file:///p:/Libraries/atc/string/validation.cpp)
  - [string/md5.hpp](file:///p:/Libraries/atc/string/md5.hpp) / [md5.cpp](file:///p:/Libraries/atc/string/md5.cpp)
- **Functionality**:
  - `String::Utility`: Trim, split, case conversion, string formatting, search & replace, regex match.
  - `FileName`: Extract directory, base name, extension, path normalization (supporting both `/` and `\`).
  - `Validation`: IsNumeric, IsAlpha, IsAlphaNumeric, sanitized identifier checks.
  - `MD5`: Cryptographic checksum calculation.
- **TypeScript Port Design**:
  - Native JS strings already provide many string utilities (`trim`, `split`, `replace`). The `StringUtility` namespace will provide standardized POSIX/Windows path handling, padding, and tokenizing.
  - `FileName` class:
    ```typescript
    export class FileName {
      constructor(public rawPath: string) {}
      get directory(): string;
      get baseName(): string;
      get extension(): string;
      get nameWithoutExtension(): string;
      normalize(): string;
    }
    ```
  - `MD5`: Use native Node.js `node:crypto` (`createHash('md5')`) or standard web-compatible `crypto.subtle` / lightweight zero-dependency JS MD5 implementation for universal portability.
  - *(Note: [string/template.hpp](file:///p:/Libraries/atc/string/template.hpp) is deferred to Tier 3 because it depends on `TextFile`).*

### 2.3 `evolution`
- **C++ Source**:
  - [evolution/algorithm_base.hpp](file:///p:/Libraries/atc/evolution/algorithm_base.hpp) (35 lines)
  - [evolution/single_tournament.hpp](file:///p:/Libraries/atc/evolution/single_tournament.hpp) (43 lines)
- **Functionality**: Generic genetic algorithm framework: `Genome`, `Breeder`, `Comparator`, `SingleTournament` selection.
- **TypeScript Port Design**:
  - Full TypeScript generic classes:
    ```typescript
    export interface Genome<T> {
      fitness: number;
      data: T;
    }
    export abstract class EvolutionAlgorithm<T> {
      abstract step(): void;
      abstract getBest(): Genome<T>;
    }
    export class SingleTournament<T> extends EvolutionAlgorithm<T> { ... }
    ```

---

## 3. Tier 1: Mathematical & Core Utilities (53 Files, ~5,280 LOC)

### 3.1 `abstract`
- **C++ Source**: [abstract/savable.hpp](file:///p:/Libraries/atc/abstract/savable.hpp), [abstract/savable.cpp](file:///p:/Libraries/atc/abstract/savable.cpp), [abstract/serializable.hpp](file:///p:/Libraries/atc/abstract/serializable.hpp), [abstract/serializable.cpp](file:///p:/Libraries/atc/abstract/serializable.cpp) (94 lines).
- **Functionality**: Base interfaces for persistence and state archiving.
- **TypeScript Port Design**:
  - In TypeScript, prefer explicit contracts:
    ```typescript
    export interface ISavable {
      saveToFile(filePath: string): Promise<void>;
      loadFromFile(filePath: string): Promise<void>;
    }
    export interface ISerializable<T = unknown> {
      serialize(): Uint8Array | string;
      unserialize(data: Uint8Array | string): void;
    }
    ```

### 3.2 `math` (21 Files, 2,495 LOC) — Critical Foundation
- **C++ Source Files**:
  - Vector & Matrix: [math/vector.hpp](file:///p:/Libraries/atc/math/vector.hpp)/`.cpp`, [math/matrix.hpp](file:///p:/Libraries/atc/math/matrix.hpp)/`.cpp`
  - Spatial Transforms: [math/affine_transform.hpp](file:///p:/Libraries/atc/math/affine_transform.hpp)/`.cpp`, [math/coordinate_system.hpp](file:///p:/Libraries/atc/math/coordinate_system.hpp)/`.cpp`
  - Interpolation & Curves: [math/spline.hpp](file:///p:/Libraries/atc/math/spline.hpp), [math/math_spline.cpp](file:///p:/Libraries/atc/math/math_spline.cpp), [math/polynomial.hpp](file:///p:/Libraries/atc/math/polynomial.hpp), [math/gradient.hpp](file:///p:/Libraries/atc/math/gradient.hpp), [math/fraction.hpp](file:///p:/Libraries/atc/math/fraction.hpp)/`.cpp`
  - Statistics: `distribution.hpp`, `discrete_uniform.hpp`, `discrete_arbitrary.hpp`
  - Utility: `utility.hpp`, `math_utility.cpp`, `wd.hpp` (weighted direction)
- **Key Algorithmic Concepts**:
  - `Vector`: 3D and 4D float vectors with operators (`+`, `-`, `*`, `/`), dot product, cross product, normalize, distance, angle calculation, and PointList collections.
  - `Matrix`: $3 \times 3$ and $4 \times 4$ transformation matrices, determinants, matrix inversions, Euler/quaternion conversions.
  - `AffineTransform`: Scale, translation, shear, and rotation composites.
  - `Spline`: Natural cubic spline interpolation for keyframes and procedural curve smoothing.
- **TypeScript Port Design & High-Performance Strategy**:
  - In C++, vectors are stack-allocated value types. In JavaScript, naive object creation (`new Vector(x, y, z)`) inside tight vertex-processing loops causes massive garbage collection pressure.
  - **Dual API Design**:
    1. **Object API**: Clean and expressive for high-level operations (`v1.add(v2)`, `v.dot(w)`).
    2. **In-place / TypedArray Fast Path**: Essential for mesh operations over 50,000+ vertices:
       ```typescript
       export class Vector3 {
         constructor(public x: number = 0, public y: number = 0, public z: number = 0) {}
         
         // In-place operations to avoid GC allocations
         addInPlace(other: Vector3): this {
           this.x += other.x; this.y += other.y; this.z += other.z;
           return this;
         }
         
         static cross(a: Vector3, b: Vector3, out: Vector3 = new Vector3()): Vector3 {
           out.x = a.y * b.z - a.z * b.y;
           out.y = a.z * b.x - a.x * b.z;
           out.z = a.x * b.y - a.y * b.x;
           return out;
         }
       }
       ```
    3. `PointList`: Implemented backed by a continuous `Float32Array` buffer for high throughput when serializing or feeding WebGL/Three.js buffers.

### 3.3 `containers` (9 Files, 1,862 LOC)
- **C++ Source Files**:
  - [containers/file_list.hpp](file:///p:/Libraries/atc/containers/file_list.hpp)/`.cpp`: Fast wildcard/regex-matched file and path indexing.
  - [containers/bucket_map.hpp](file:///p:/Libraries/atc/containers/bucket_map.hpp)/`.cpp`: Multi-value associative map with bucket-indexed iteration.
  - [containers/trie.hpp](file:///p:/Libraries/atc/containers/trie.hpp): Prefix search tree for string symbols and identifiers.
  - [containers/cancellable_priority_queue.hpp](file:///p:/Libraries/atc/containers/cancellable_priority_queue.hpp): Priority queue supporting entry cancellation and reprioritization.
  - [containers/xml_node.hpp](file:///p:/Libraries/atc/containers/xml_node.hpp)/`.cpp`: Lightweight recursive XML DOM parser and serializer.
- **TypeScript Port Design**:
  - `BucketMap<K, V>`: Implemented as `Map<K, V[]>` or `Map<K, Set<V>>` with helper methods for bucket operations.
  - `CancellablePriorityQueue<T>`: Implemented using a binary min/max heap backed by an index map for $O(\log n)$ updates and cancellations.
  - `XmlNode`: Lightweight AST representation with attribute and child query selectors.

### 3.4 `ai` (8 Files, 340 LOC)
- **C++ Source Files**:
  - `neural_net.hpp`/`.cpp`, `neuron.hpp`/`.cpp`
  - `neurons/accumulator.hpp`/`.cpp`, `neurons/weighted.hpp`/`.cpp`
- **Functionality**: Modular neural network engine with customizable activation functions, synapses, weighted input accumulators, and forward propagation.
- **TypeScript Port Design**:
  - Clean object-oriented model with `Neuron` base class and `NeuralNet` container.

### 3.5 `concurrency` (5 Files, 250 LOC)
- **C++ Source Files**: [concurrency/status.hpp](file:///p:/Libraries/atc/concurrency/status.hpp)/`.cpp`, [concurrency/thread.hpp](file:///p:/Libraries/atc/concurrency/thread.hpp)/`.cpp`.
- **Functionality**: Thread wrapper, thread pool synchronization, and progress status monitoring (`ATC::Concurrency::Status`).
- **TypeScript Port Design**:
  - C++ threading models do not translate directly to JavaScript's event loop.
  - `StatusMonitor`: Convert into an `EventEmitter` or Observable pattern reporting progress percentages, cancel requests, and status messages:
    ```typescript
    export class StatusMonitor {
      public progress: number = 0; // 0.0 to 1.0
      public message: string = '';
      public isCancelled: boolean = false;
      
      cancel(): void { this.isCancelled = true; }
      update(progress: number, message?: string): void { ... }
    }
    ```
  - `Thread`: Wrap long-running batch operations in asynchronous chunks (`Promise`, `setTimeout(..., 0)` or worker pools) allowing responsive cancellation.

### 3.6 `input` & `profiling`
- **`input`**: [input/options.hpp](file:///p:/Libraries/atc/input/options.hpp), [input_options.cpp](file:///p:/Libraries/atc/input/input_options.cpp) (148 lines). CLI flag & options parser. Port to a clean TS argument parser class.
- **`profiling`**: [profiling/timer.hpp](file:///p:/Libraries/atc/profiling/timer.hpp), [timer.cpp](file:///p:/Libraries/atc/profiling/timer.cpp) (139 lines). High-precision microsecond timer. Port using `performance.now()`.

---

## 4. Verification & Testing Checklist for Tier 0 & 1

Before starting Tier 2, all of the following tests must pass in Vitest:
- [ ] `StringUtility`: Tokenization, trimming, padding, case folding.
- [ ] `FileName`: Path extraction on Windows (`C:\foo\bar.txt`) and POSIX (`/foo/bar.txt`).
- [ ] `MD5`: Parity verification against known test hashes.
- [ ] `Vector3`: Addition, cross product, dot product, normalization, angle calculations.
- [ ] `Matrix4`: Matrix multiplication, translation, rotation, and matrix inversion with known identity outputs.
- [ ] `Spline`: Interpolation at midpoint matches C++ test output to within $10^{-5}$ tolerance.
- [ ] `CancellablePriorityQueue`: Insertion, priority extraction, and cancellation.
- [ ] `SingleTournament`: Evolutionary selection convergence on simple fitness function.
