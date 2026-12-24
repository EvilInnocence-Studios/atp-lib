# 02. Systems, I/O & Languages (Tiers 2 & 3)

## 1. Scope & Objectives

Tiers 2 and 3 build on the foundational mathematical, string, and container primitives to establish:
1. Spatial data structures (KD-Tree, Octree, Graph) required for high-speed spatial searches.
2. A full Lisp S-Expression parser and runtime evaluation engine used across procedural rule generation.
3. A centralized, pluggable logging infrastructure.
4. An environment-agnostic Virtual File System (VFS) abstraction (`TextFile`, `DirInfo`, `FileInfo`) capable of running transparently in both Node.js (native `fs`) and Browser environments (in-memory or IndexedDB).
5. Asynchronous network socket abstraction and text template interpolation.

---

## 2. Tier 2: Spatial Structures, Lisp & Logging (29 Files, ~1,560 LOC)

### 2.1 `data structures` (6 Files, 619 LOC)
- **C++ Source Files**:
  - [data structures/kd_tree.hpp](file:///p:/Libraries/atc/data%20structures/kd_tree.hpp) / [kd_tree.cpp](file:///p:/Libraries/atc/data%20structures/kd_tree.cpp)
  - [data structures/graph.hpp](file:///p:/Libraries/atc/data%20structures/graph.hpp) / [graph.cpp](file:///p:/Libraries/atc/data%20structures/graph.cpp)
  - [data structures/octree.hpp](file:///p:/Libraries/atc/data%20structures/octree.hpp) / [octree.cpp](file:///p:/Libraries/atc/data%20structures/octree.cpp)
- **Key Algorithmic Concepts**:
  - `KdTree`: $K$-dimensional space partitioning tree for nearest neighbor searches. ATC uses this to query 3D points ($K=3$) for vertex welding and morph transferring.
  - `Graph`: General-purpose adjacency graph with nodes, directed/undirected edges, and connectivity analysis.
  - `Octree`: Recursive 8-child bounding cube partitioning.
- **TypeScript Port Design & Cycle Decoupling**:
  - In C++, `octree.hpp` directly included `atc/physics/point_mass.hpp`. In TypeScript, make `Octree` generic over any 3D coordinate:
    ```typescript
    export interface IPoint3D {
      x: number;
      y: number;
      z: number;
    }
    
    export class Octree<T extends IPoint3D> {
      private children: Octree<T>[] = [];
      private items: T[] = [];
      constructor(public bounds: BoundingBox, public maxDepth: number = 8) {}
      insert(item: T): boolean;
      queryRange(range: BoundingBox): T[];
    }
    ```
  - `KdTree`: Optimize build step with median splitting and iterative/stack-based nearest point search to prevent call stack overflow on deep trees.

### 2.2 `lisp` (11 Files, 493 LOC)
- **C++ Source Files**:
  - AST & Atoms: [lisp/atom.hpp](file:///p:/Libraries/atc/lisp/atom.hpp)/`.cpp`, [lisp/list.hpp](file:///p:/Libraries/atc/lisp/list.hpp)/`.cpp`, [lisp/node.hpp](file:///p:/Libraries/atc/lisp/node.hpp)/`.cpp`
  - Runtime: [lisp/env.hpp](file:///p:/Libraries/atc/lisp/env.hpp)/`.cpp`, [lisp/parser.hpp](file:///p:/Libraries/atc/lisp/parser.hpp)/`.cpp`, [lisp/lisp.hpp](file:///p:/Libraries/atc/lisp/lisp.hpp)
- **Functionality**:
  - Complete S-Expression tokenizer, parser, and tree evaluator.
  - Supports symbols, numbers, strings, nested lists, variable scoping environments (`Environment`), and built-in Lisp primitives.
  - Used heavily in `alchemy` and `graphics/procedural` for scripting procedural generation rules.
- **TypeScript Port Design**:
  - TypeScript's discriminated unions make AST modeling exceptionally clean and type-safe:
    ```typescript
    export type LispValue =
      | { type: 'atom'; value: string | number }
      | { type: 'list'; items: LispValue[] };

    export class LispEnvironment {
      constructor(private parent: LispEnvironment | null = null) {}
      private bindings = new Map<string, LispValue>();
      
      resolve(name: string): LispValue | undefined;
      define(name: string, value: LispValue): void;
    }
    ```

### 2.3 `logging` (12 Files, 450 LOC)
- **C++ Source Files**:
  - [logging.hpp](file:///p:/Libraries/atc/logging.hpp), [logger.hpp](file:///p:/Libraries/atc/logging/logger.hpp)/`.cpp`
  - [composite_logger.hpp](file:///p:/Libraries/atc/logging/composite_logger.hpp)/`.cpp`, [console_logger.hpp](file:///p:/Libraries/atc/logging/console_logger.hpp)/`.cpp`
  - [file_logger.hpp](file:///p:/Libraries/atc/logging/file_logger.hpp)/`.cpp`, [null_logger.hpp](file:///p:/Libraries/atc/logging/null_logger.hpp)/`.cpp`
- **Functionality**:
  - Log level hierarchy: `LOG_DEBUG`, `LOG_INFO`, `LOG_WARNING`, `LOG_ERROR`, `LOG_CRITICAL`.
  - Composite logger allowing simultaneous dispatch to console, file, and custom UI sinks (such as Qt status bars or HTML elements).
- **TypeScript Port Design**:
  ```typescript
  export enum LogLevel { DEBUG = 0, INFO = 1, WARNING = 2, ERROR = 3, CRITICAL = 4 }
  export interface ILogger {
    log(message: string, level: LogLevel): void;
  }
  export class CompositeLogger implements ILogger {
    private loggers: ILogger[] = [];
    addLogger(logger: ILogger): void { this.loggers.push(logger); }
    log(msg: string, level: LogLevel): void {
      for (const logger of this.loggers) logger.log(msg, level);
    }
  }
  ```

---

## 3. Tier 3: I/O, Networking & Templating (18 Files, ~1,600 LOC)

### 3.1 `file` (11 Files, 1,372 LOC) — Cross-Platform VFS
- **C++ Source Files**:
  - [file/text_file.hpp](file:///p:/Libraries/atc/file/text_file.hpp) / [text_file.cpp](file:///p:/Libraries/atc/file/text_file.cpp)
  - [file/dir_info.hpp](file:///p:/Libraries/atc/file/dir_info.hpp) / [dir_info.cpp](file:///p:/Libraries/atc/file/dir_info.cpp)
  - [file/file_info.hpp](file:///p:/Libraries/atc/file/file_info.hpp) / [file_info.cpp](file:///p:/Libraries/atc/file/file_info.cpp)
  - [file/file_utility.cpp](file:///p:/Libraries/atc/file/file_utility.cpp) / [utility.hpp](file:///p:/Libraries/atc/file/utility.hpp)
  - [file/auto_updater.hpp](file:///p:/Libraries/atc/file/auto_updater.hpp) / [auto_updater.cpp](file:///p:/Libraries/atc/file/auto_updater.cpp)
- **Key Concepts**:
  - `TextFile`: Reading and writing text with line-by-line buffers, position markers, encoding normalization, and CRLF/LF abstraction.
  - `DirInfo`: Recursive directory enumeration, wildcard filter matching (`*.obj`, `*.cr2`), subfolder recursion.
  - `FileInfo`: File size, last modified timestamps, file existence tests.
- **TypeScript Port Design**:
  - To ensure that ATC can run both in Node.js tools and in modern web browser engines (e.g., Poser Web Tools), implement an abstract FileSystem layer (`IFileSystem`):
    ```typescript
    export interface IFileSystem {
      readFile(path: string): Promise<Uint8Array>;
      readText(path: string): Promise<string>;
      writeFile(path: string, data: Uint8Array | string): Promise<void>;
      exists(path: string): Promise<boolean>;
      listDir(path: string): Promise<string[]>;
    }
    ```
  - Provide a default `NodeFileSystem` using `node:fs/promises` and an `InMemoryFileSystem` for browsers and unit tests.
  - `TextFile` wraps `IFileSystem` with streaming/line-reading methods (`readLine()`, `writeLine()`, `isEOF()`).

### 3.2 `string/template` (2 Files, 33 LOC)
- **C++ Source**: [string/template.hpp](file:///p:/Libraries/atc/string/template.hpp) / [template.cpp](file:///p:/Libraries/atc/string/template.cpp).
- **Functionality**:
  - Reads a template file using `TextFile` and performs dictionary key replacements: `template["KEY"] = "value"`.
- **TypeScript Port Design**:
  - Implemented as `StringTemplate`:
    ```typescript
    export class StringTemplate {
      private rawText: string;
      private replacements = new Map<string, string>();
      
      static async fromFile(path: string, fs: IFileSystem): Promise<StringTemplate>;
      set(key: string, val: string): this;
      render(): string;
    }
    ```

### 3.3 `network` (6 Files, 213 LOC)
- **C++ Source Files**:
  - [network/client.hpp](file:///p:/Libraries/atc/network/client.hpp)/`.cpp`, [network/server.hpp](file:///p:/Libraries/atc/network/server.hpp)/`.cpp`, [network/handler.hpp](file:///p:/Libraries/atc/network/handler.hpp)/`.cpp`
- **Functionality**:
  - Boost.Asio TCP socket server, client connection, and asynchronous payload dispatching.
- **TypeScript Port Design**:
  - In Node.js: Map directly to native `node:net` (TCP) or `node:http`/`ws` (WebSockets).
  - Browser fallback: Standard WebSocket client.

---

## 4. Verification & Testing Checklist for Tier 2 & 3

- [ ] `KdTree`: Insert 1,000 3D points; verify nearest neighbor returns correct point with zero false positives.
- [ ] `Graph`: Add vertices and weighted edges; verify shortest path or connectivity.
- [ ] `LispParser`: Parse complex nested S-expressions `(+ (* 2 3) (sqrt 16))` and evaluate correctly in `LispEnvironment`.
- [ ] `TextFile`: Read multi-line text file with mixed CRLF/LF line endings; verify exact round-trip fidelity.
- [ ] `DirInfo`: Enumerate directory with wildcard pattern (`*.hpp`); verify matching counts.
- [ ] `StringTemplate`: Substitute tokens and verify rendered output matches target.
