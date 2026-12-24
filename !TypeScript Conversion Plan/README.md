# ATC C++ to TypeScript Conversion Master Plan

## Executive Summary

This document outlines the architectural analysis and phased conversion plan for migrating the **ATC (Advanced Technology Core)** C++ codebase to modern **TypeScript**.

ATC is a specialized, high-performance computational library comprising **419 files** and approximately **39,450 lines of code** across **28 functional modules**. Its core domains encompass 3D computational geometry, mesh deformation, spatial indexing, procedural generation (L-systems, heightmaps, AWE virtual machine), physics simulations (SPH fluid), and character rigging/file formats (notably Poser CR2/PP2/PZ3 hierarchies and CrossDresser clothing transfer pipelines).

The conversion strategy is strictly **bottom-up (dependency-ordered)**: all foundational mathematical, string, container, and abstract types are converted and unit-tested before dependent spatial engines, algorithms, and high-level procedural generators are touched.

> [!IMPORTANT]
> **Minimal Plan for Electron CR2 & Wavefront OBJ Exporters**:  
> If you are building an Electron app specifically to **generate and export Poser CR2 and Wavefront OBJ files** (e.g. hair or prop figures), ~93% of the codebase is unneeded. See the focused, minimal plan:  
> 👉 **[MINIMAL_CR2_ELECTRON_EXPORT_PLAN.md](file:///p:/Libraries/atc/!TypeScript%20Conversion%20Plan/MINIMAL_CR2_ELECTRON_EXPORT_PLAN.md)** (cuts scope from ~39,450 LOC to ~2,570 LOC across 5 modular packages).

---

## Codebase Metrics at a Glance

| Metric | Value |
| :--- | :--- |
| **Total Source & Header Files** | 419 files (183 headers, 236 source files) |
| **Total Lines of Code (LOC)** | ~39,450 LOC |
| **Primary Functional Modules** | 28 modules |
| **Target Language / Runtime** | TypeScript 5.x / Node.js 20+ & Modern Evergreen Browsers |
| **Recommended Test Framework** | Vitest (drop-in replacement for CxxTest suites) |
| **Core Third-Party Dependencies** | Boost (archive, serialization, thread, filesystem), STL, Qt, OpenCL, Win32 API |

---

## High-Level Architecture & Domain Groupings

ATC's 28 modules naturally divide into five distinct architectural domains:

```mermaid
flowchart TD
    subgraph Domain5 ["Domain 5: Platform & UI Bridges"]
        QT["qt (Qt4/5 UI & Loggers)"]
        WIN["windows (Win32 Context Menu & Kinect NUI)"]
        OGRE["ogre (Ogre3D Camera & Scene Bridge)"]
    end

    subgraph Domain4 ["Domain 4: High-Level Procedural & Character Engines"]
        POSER["poser (CR2/PP2 Hierarchy & Rigging)"]
        ALCH["alchemy (L-Systems & Landscapes)"]
        GRAPHICS["graphics (AWE VM & Procedural Noise)"]
        XD["crossdresser (Clothing Transfer)"]
        PHYS["physics (SPH Fluid & Point Mass)"]
    end

    subgraph Domain3 ["Domain 3: Spatial Geometry & Algorithms"]
        GEOM["geometry (Mesh, Wavefront OBJ, Operators)"]
        ALGO["algorithms (KD-Tree NN, INN, Transformer)"]
        DS["data structures (KD-Tree, Octree, Graph)"]
    end

    subgraph Domain2 ["Domain 2: Systems, I/O & Languages"]
        FILE["file (DirInfo, FileInfo, TextFile, VFS)"]
        LISP["lisp (S-Expression Parser & AST)"]
        NET["network (Socket Client/Server)"]
        CRYPTO["crypto (XOR Cipher)"]
        LOG["logging (Composite, Console, File Loggers)"]
    end

    subgraph Domain1 ["Domain 1: Core Foundations & Math"]
        UTIL["utility (Types & Helpers)"]
        STR["string (Utilities, MD5, Filenames)"]
        MATH["math (Vector, Matrix, Spline, Stats)"]
        CONT["containers (FileList, BucketMap, Trie, Queue)"]
        CONC["concurrency (Status & Async Workers)"]
        AI["ai (Neural Net & Neurons)"]
        EVO["evolution (Genetic Base & Selection)"]
        ABS["abstract (Savable & Serializable)"]
        PROF["profiling (Timer & Profiler)"]
        INPUT["input (CLI Options Parser)"]
    end

    Domain1 --> Domain2
    Domain2 --> Domain3
    Domain3 --> Domain4
    Domain4 --> Domain5
```

---

## Dependency-Ordered Conversion Roadmap

To eliminate circular dependencies and ensure that every TypeScript module can be built and fully verified with unit tests as soon as it is written, the migration is split into **9 sequential tiers (Tier 0 through Tier 8)**:

| Tier | Focus | Modules Included | Files | LOC |
| :---: | :--- | :--- | :---: | :---: |
| **Tier 0** | **Pure Leaf Foundations** | `utility`, `string` (core), `evolution` | 15 | ~1,080 |
| **Tier 1** | **Mathematical & Core Utilities** | `abstract`, `math`, `containers`, `ai`, `concurrency`, `input`, `profiling` | 53 | ~5,280 |
| **Tier 2** | **Spatial Structures, Lisp & Logging** | `data structures`, `lisp`, `logging` | 29 | ~1,560 |
| **Tier 3** | **I/O, Networking & Text Templates** | `file`, `network`, `string/template` | 18 | ~1,600 |
| **Tier 4** | **Spatial Foundations & Geometry Core** | `crypto`, `geometry` (core mesh/OBJ), `alchemy/rigging` (skinweights), `alchemy/heightmap` (interface) | 48 | ~4,900 |
| **Tier 5** | **Spatial Algorithms & 3D Engine Bridges** | `algorithms` (NN, INN, Transformer), `geometry/operators` (Welder, Morpher), `ogre` (camera) | 21 | ~2,550 |
| **Tier 6** | **Poser Object Model & Physics** | `poser` (CR2/PP2 parser & nodes), `crossdresser`, `physics` (SPH fluid), `qt` (UI adapters) | 83 | ~10,270 |
| **Tier 7** | **Procedural Generation Systems** | `alchemy` (L-systems engine, grammar rules, generators, landscape) | 82 | ~6,500 |
| **Tier 8** | **Graphics Synthesis & Native Platforms** | `graphics` (AWE VM, 2D flatter, procedural noise), `windows` (Win32 context menu, Kinect) | 56 | ~5,450 |
| **Total** | | **All 28 Modules** | **405** | **~39,190** |

*(Note: Test suites in `_test` [16 files, 463 LOC] are ported incrementally alongside their corresponding tiers).*

---

## Detailed Plan Documents

Detailed specifications, module-by-module breakdown tables, file manifests, and implementation instructions are organized across the following documents in this directory:

1. **[00_DEPENDENCY_GRAPH_AND_TIERS.md](file:///p:/Libraries/atc/!TypeScript%20Conversion%20Plan/00_DEPENDENCY_GRAPH_AND_TIERS.md)**  
   *Complete topological dependency analysis, cycle breaking strategies, internal/external include matrices, and full conversion sequence.*

2. **[01_CORE_FOUNDATIONS_TIER_0_TO_1.md](file:///p:/Libraries/atc/!TypeScript%20Conversion%20Plan/01_CORE_FOUNDATIONS_TIER_0_TO_1.md)**  
   *Detailed conversion plan for Tiers 0 & 1 (`utility`, `string`, `evolution`, `abstract`, `math`, `containers`, `ai`, `concurrency`, `input`, `profiling`).*

3. **[02_SYSTEMS_AND_IO_TIER_2_TO_3.md](file:///p:/Libraries/atc/!TypeScript%20Conversion%20Plan/02_SYSTEMS_AND_IO_TIER_2_TO_3.md)**  
   *Detailed conversion plan for Tiers 2 & 3 (`data structures`, `lisp`, `logging`, `file`, `network`, `string/template`).*

4. **[03_SPATIAL_AND_ALGORITHMS_TIER_4_TO_5.md](file:///p:/Libraries/atc/!TypeScript%20Conversion%20Plan/03_SPATIAL_AND_ALGORITHMS_TIER_4_TO_5.md)**  
   *Detailed conversion plan for Tiers 4 & 5 (`crypto`, `geometry` core, `alchemy/rigging`, `algorithms`, `geometry/operators`, `ogre` bridge).*

5. **[04_DOMAIN_ENGINES_TIER_6_TO_8.md](file:///p:/Libraries/atc/!TypeScript%20Conversion%20Plan/04_DOMAIN_ENGINES_TIER_6_TO_8.md)**  
   *Detailed conversion plan for Tiers 6, 7 & 8 (`poser`, `crossdresser`, `physics`, `qt`, `alchemy`, `graphics`, `windows`).*

6. **[05_TYPE_MAPPING_AND_MIGRATION_GUIDE.md](file:///p:/Libraries/atc/!TypeScript%20Conversion%20Plan/05_TYPE_MAPPING_AND_MIGRATION_GUIDE.md)**  
   *C++ to TypeScript technical bridge: pointers vs references, memory layout, TypedArrays (`Float32Array`), operator overloading alternatives, generics, Boost serialization replacement, and BigInt.*

7. **[06_TESTING_AND_VERIFICATION_STRATEGY.md](file:///p:/Libraries/atc/!TypeScript%20Conversion%20Plan/06_TESTING_AND_VERIFICATION_STRATEGY.md)**  
   *Test porting from CxxTest to Vitest, parity verification with existing test assets (`source.cr2`, `Cookie.obj`, `Vicky 4.obj`), and automated CI benchmarking.*

8. **[07_REDUNDANT_CLASSES_AND_LIBRARY_REPLACEMENTS.md](file:///p:/Libraries/atc/!TypeScript%20Conversion%20Plan/07_REDUNDANT_CLASSES_AND_LIBRARY_REPLACEMENTS.md)**  
   *Identification of core C++ classes that can be skipped and replaced by native TypeScript primitives (`String`, `path`, `fs`, `Promise`, `crypto`) or established NPM packages (`three`, `fast-xml-parser`, `simplex-noise`), reducing the codebase by ~9,500 LOC.*

9. **[MINIMAL_CR2_ELECTRON_EXPORT_PLAN.md](file:///p:/Libraries/atc/!TypeScript%20Conversion%20Plan/MINIMAL_CR2_ELECTRON_EXPORT_PLAN.md)**  
   *Targeted, minimal implementation plan for Electron applications, cleanly decoupling generic 3D Wavefront OBJ geometry (`@geometry/*`) from Poser-specific CR2 rigging (`@poser/*`) across 5 modular packages with zero legacy bloat (93.5% LOC reduction).*

10. **[CONVERSION_STATUS_TRACKER.md](file:///p:/Libraries/atc/!TypeScript%20Conversion%20Plan/CONVERSION_STATUS_TRACKER.md)**  
    *Complete, file-by-file tracking document covering all 419 files across all 28 modules with LOC counts, conversion strategies, target TypeScript mappings, and progress checkboxes.*

---

## Recommended TypeScript Project Structure & Tooling

To ensure optimal modularity and tree-shaking, the ported TypeScript codebase should be organized either as an NPM scoped package or as an Nx / pnpm monorepo:

### Recommended Project Layout
```text
atc-ts/
├── package.json
├── tsconfig.json
├── tsconfig.base.json
├── vitest.config.ts
├── src/
│   ├── core/                  # Tier 0 & 1: utility, string, math, containers, concurrency
│   │   ├── utility/
│   │   ├── string/
│   │   ├── math/
│   │   └── containers/
│   ├── systems/               # Tier 2 & 3: logging, lisp, data-structures, file, network
│   │   ├── data-structures/
│   │   ├── lisp/
│   │   ├── logging/
│   │   └── file/
│   ├── geometry/              # Tier 4 & 5: mesh, wavefront, diff, operators
│   │   ├── mesh/
│   │   ├── wavefront/
│   │   └── operators/
│   ├── algorithms/            # Tier 5: spatial search, transformer
│   │   ├── kd-tree/
│   │   ├── nearest-neighbor/
│   │   └── transformer/
│   ├── poser/                 # Tier 6: CR2/PP2 parser, node hierarchy, morphs
│   │   ├── nodes/
│   │   ├── parser/
│   │   └── crossdresser/
│   ├── alchemy/               # Tier 7: L-systems, procedural landscape
│   │   ├── lsystem/
│   │   └── landscape/
│   ├── graphics/              # Tier 8: AWE procedural VM, noise
│   │   └── procedural/
│   └── platform/              # Tier 8: platform abstractions & shims
│       ├── windows/
│       └── qt/
└── test/
    ├── fixtures/              # Reused binary test files (CR2, OBJ, etc.)
    └── unit/                  # Vitest test suites corresponding to each module
```

### Essential Tooling Dependencies
- **Runtime**: Node.js 20+ / Modern Browsers
- **Compiler**: `typescript` ^5.4 (`"target": "ES2022"`, `"moduleResolution": "Bundler"`)
- **Testing**: `vitest` ^1.5 (lightning-fast, native TS execution, compatible with Jest APIs)
- **Math & Binary Helpers**: Native `Float32Array`, `Float64Array`, `Uint32Array`, `DataView`
- **Benchmarking**: `tinybench` or `mitata` for validating math/geometry transformation speed
