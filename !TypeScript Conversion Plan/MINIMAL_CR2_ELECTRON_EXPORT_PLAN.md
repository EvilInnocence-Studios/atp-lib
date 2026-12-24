# Minimal Conversion Plan: Poser CR2 & Wavefront OBJ Generation and Export in Electron

## 1. Executive Summary & Architectural Scope

This plan defines a **laser-focused, minimal TypeScript conversion** of the ATC codebase tailored specifically for an **Electron application that generates and exports both Wavefront OBJ 3D geometry files and Poser CR2 character/rigging files** (such as hair figures, rigged props, clothing, or custom figure extensions).

### Separation of Concerns: General-Purpose 3D vs. Poser Rigging
Wavefront OBJ is an industry-standard, vendor-neutral 3D geometry format used universally across Blender, Three.js, Maya, 3ds Max, WebGL, and game engines. It is **not exclusive to Poser**.

Therefore, the libraries are strictly divided into two distinct, independently deployed npm packages:
1. **Generic 3D Geometry Package (`@atp/geometry`)**: Completely format-agnostic, standalone 3D math and Wavefront OBJ parsing/exporting. Has **zero dependencies on Poser** and can be reused across any 3D web, desktop, or graphics application.
2. **Poser Character & Rigging Package (`@atp/poser`)**: Dedicated to Poser's proprietary brace-delimited AST syntax, skeleton hierarchy, joint orientation spheres, rotation/scale channels, morph dials, and weightmaps. It depends on `@atp/geometry` to bind mesh groups to rigging actors.


### Scope Reduction
The full ATC C++ codebase comprises ~39,450 lines of code across 28 modules. For generating and exporting OBJ and CR2 files, **over 93% of the legacy codebase is completely unneeded**.
- **Full ATC Codebase**: ~39,450 LOC
- **Minimal OBJ & CR2 Export Scope**: **~2,570 LOC** across ~16 TypeScript files (**93.5% reduction in code**).
- **Runtime Dependencies**: **Zero** external native dependencies (runs 100% on native Node.js / Electron `node:fs` and `node:path` APIs).

---

## 2. Excluded Components (Strictly Out of Scope)

The following components from ATC are **100% excluded** from this conversion:

```text
❌ EXCLUDED MODULES (Not needed for OBJ & CR2 generation/export):
  ├── physics/             (SPH fluid simulation, point mass)
  ├── alchemy/             (L-system grammars, terrain heightmaps, procedural landscape)
  ├── graphics/            (AWE virtual machine, 2D flatter, procedural noise)
  ├── algorithms/          (MeshTransformer, KD-tree search, NN, INN, OpenCL)
  ├── crossdresser/        (CrossDresser figure transfer pipeline)
  ├── poser/crossdresser/  (22 clothing transfer files: universal_clothing, xd_transformer, regrouper)
  ├── geometry/operators/  (Welder, RigidMorpher, Subdivision)
  ├── lisp/                (S-expression parser and evaluator)
  ├── ai/ & evolution/     (Neural networks, genetic algorithms)
  ├── network/ & crypto/   (Boost.Asio sockets, XOR ciphers)
  ├── input/ & profiling/  (Boost.ProgramOptions, Boost.PosixTime)
  ├── qt/, windows/, vc/   (Desktop Qt GUI, Kinect NUI, Win32 shell, CLR)
  └── containers/          (XML parser, bucket map, trie, cancellable priority queue)
```

---

## 3. Logical Library Architecture

The codebase is partitioned into **two independent domains** consisting of **5 modular libraries**:

```mermaid
flowchart TD
    subgraph ElectronApp ["Electron Application (e.g. poser-hair-maker)"]
        UI["UI / Renderer Process"]
        MAIN["Main Process / Exporter"]
    end

    subgraph Generic3D ["Domain 1: Generic 3D & Geometry (Vendor-Agnostic)"]
        MATH["@geometry/math\nVector3, Vector2, Rotation3\n(~170 LOC)"]
        OBJ["@geometry/wavefront-obj\nWavefrontMesh, Streaming OBJ Writer & Reader\n(~450 LOC)"]
        MATH --> OBJ
    end

    subgraph PoserDomain ["Domain 2: Poser Rigging & File Format (Poser-Specific)"]
        CORE["@poser/core-ast\nPoserNode, Streaming PoserWriter, Tokenizer\n(~510 LOC)"]
        MODEL["@poser/character-model\nRootNode, FigureNode, ActorNode, Channels, Joint, Morphs\n(~1,100 LOC)"]
        BUILDER["@poser/builder\nCr2Builder, Unified PoserAssetPipeline\n(~350 LOC)"]
        
        CORE --> MODEL
        MODEL --> BUILDER
    end

    MATH --> CORE
    OBJ --> BUILDER
    BUILDER --> MAIN
    MAIN --> UI
```

### Dependency Decoupling Rules:
1. **`@geometry/*` packages NEVER import from `@poser/*`**: The 3D math and OBJ packages are 100% agnostic of Poser syntax, CR2 files, runtime directories, and bone hierarchies.
2. **`@poser/builder` acts as the bridge**: The Poser pipeline imports `@geometry/wavefront-obj` to associate generic polygon groups (`g <groupName>`) with Poser actor bones (`actor <groupName>:1`).

---

## 4. Logical Library Specifications & File Manifest

### Domain 1: Generic 3D & Geometry (Vendor-Agnostic)

#### Library 1: `@geometry/math` (Minimal Spatial Primitives)
- **Purpose**: General-purpose 3D vector and Euler rotation primitives.
- **Why Standalone**: Zero external dependencies. Fast, lightweight, and allocation-friendly in Electron loops.
- **Files**:
  - `vector3.ts`: 3D coordinates `(x, y, z)` with basic operations (`add`, `scale`, `dot`, `cross`, `length`, `normalize`) (~80 LOC).
  - `vector2.ts`: 2D coordinates `(u, v)` for texture coordinates (`vt`) (~40 LOC).
  - `rotation3.ts`: 3D Euler angles in degrees `(xrot, yrot, zrot)` (~50 LOC).
- **Estimated Total**: **~170 LOC**.

#### Library 2: `@geometry/wavefront-obj` (Standard Wavefront OBJ Engine)
- **C++ Reference**:
  - [geometry/file formats/wavefront.hpp](file:///p:/Libraries/atc/geometry/file%20formats/wavefront.hpp)
  - [geometry/file formats/wavefront.cpp](file:///p:/Libraries/atc/geometry/file%20formats/wavefront.cpp)
  - [geometry/mesh/mesh.hpp](file:///p:/Libraries/atc/geometry/mesh/mesh.hpp), `vertex.hpp`, `face.hpp`, `group.hpp`
- **Purpose**: Universal, standards-compliant Wavefront `.obj` reader, writer, and in-memory polygon mesh representation.
- **Features**:
  - Supports all standard OBJ directives: vertices (`v`), texture coordinates (`vt`), normals (`vn`), polygon faces (`f`), named groups (`g`), objects (`o`), materials (`usemtl`), material libraries (`mtllib`), and smoothing groups (`s`).
  - **High-Performance Streaming**: `WavefrontWriter` streams directly to disk using `NodeJS.WritableStream`, avoiding memory bottlenecks when exporting large meshes.
  - **Group & Material Indexing**: Optimally batches faces by group and material to minimize state changes in 3D viewports (Poser, Three.js, Blender).
  - **1-Based Indexing**: Strictly enforces standard 1-based indexing (`f v/vt/vn`).
- **Files**:
  - `wavefront-mesh.ts`: In-memory mesh data model (`vertices`, `uvs`, `normals`, `faces`, `groups`, `materials`) (~150 LOC).
  - `wavefront-writer.ts`: Streaming OBJ exporter (~140 LOC).
  - `wavefront-reader.ts`: Fast tokenizer to parse arbitrary OBJ files (~160 LOC).
- **Estimated Total**: **~450 LOC**.

---

### Domain 2: Poser Character & Rigging (Poser-Specific)

#### Library 3: `@poser/core-ast` (Poser Syntax & AST Engine)
- **C++ Reference**: [poser/node.hpp](file:///p:/Libraries/atc/poser/node.hpp), [poser/node.cpp](file:///p:/Libraries/atc/poser/node.cpp), [poser/node_list.hpp](file:///p:/Libraries/atc/poser/node_list.hpp).
- **Purpose**: Models Poser's proprietary brace-delimited AST syntax and provides streaming serialization.
- **Key Capabilities**:
  - Recursive AST tree (`PoserNode`) supporting named blocks, properties, and child nodes.
  - Streaming `PoserWriter` enforcing Poser formatting: tab indentation (`\t`), curly braces `{ ... }`, standard float precision (6 decimals), and CRLF (`\r\n`) line endings.
  - `PoserPathResolver`: Normalizes Poser runtime geometry paths (`:Runtime:Geometries:Hair:MyHair.obj`).
- **Files**:
  - `poser-node.ts`: Base AST node tree (~180 LOC).
  - `poser-writer.ts`: Streaming text serializer (~120 LOC).
  - `poser-reader.ts`: Fast tokenizer for loading template figures (~150 LOC).
  - `path-resolver.ts`: Poser Runtime path normalization (~60 LOC).
- **Estimated Total**: **~510 LOC**.

#### Library 4: `@poser/character-model` (Poser Rigging Objects)
- **C++ Reference**:
  - [poser/nodes/root.hpp](file:///p:/Libraries/atc/poser/nodes/root.hpp)/`.cpp`, [poser/nodes/figure.hpp](file:///p:/Libraries/atc/poser/nodes/figure.hpp)/`.cpp`
  - [poser/nodes/actor.hpp](file:///p:/Libraries/atc/poser/nodes/actor.hpp)/`.cpp`, [poser/nodes/channels.hpp](file:///p:/Libraries/atc/poser/nodes/channels.hpp)/`.cpp`
  - [poser/nodes/joint.hpp](file:///p:/Libraries/atc/poser/nodes/joint.hpp)/`.cpp`, [poser/nodes/targetgeom.hpp](file:///p:/Libraries/atc/poser/nodes/targetgeom.hpp)/`.cpp`
  - [poser/nodes/geomcustom.hpp](file:///p:/Libraries/atc/poser/nodes/geomcustom.hpp)/`.cpp`, [poser/nodes/material.hpp](file:///p:/Libraries/atc/poser/nodes/material.hpp)/`.cpp`
  - [poser/nodes/prop.hpp](file:///p:/Libraries/atc/poser/nodes/prop.hpp)/`.cpp`
- **Purpose**: Strongly-typed nodes representing every section of a CR2 character file.
- **Key Capabilities**:
  - `RootNode`: Coordinates header version (`version 4.01`), geometry link (`objFileGeom`), figure block, and actors.
  - `FigureNode`: Skeleton tree, bone hierarchy (`addChildNodes`), weld definitions (`weldNodes`).
  - `ActorNode`: Bone element definition (`origin`, `endPoint`, `orientation`, `storageOffset`).
  - `ChannelsNode`: Standard dials (`rotateX`, `rotateY`, `rotateZ`, `translateX`, `translateY`, `translateZ`, `scale`).
  - `JointNode`: Joint limits, twist/bend orientation, and rotational spheres.
  - `TargetGeomNode`: Morph target dials, formatting sparse vertex deltas: `d <vertexIndex> <dx> <dy> <dz>`.
  - `GeomCustomNode`: External OBJ geometry declaration (`objFileGeom 0 0 :Runtime:Geometries:...`).
  - `MaterialNode`: Material assignment (colors, diffuse, specular, ambient).
- **Estimated Total**: **~1,100 LOC**.

#### Library 5: `@poser/builder` (Unified Asset Pipeline & Electron Exporter)
- **Purpose**: Fluent builder API tailored for Electron apps to construct and write paired `.obj` and `.cr2` files in a unified, error-free workflow.
- **Key Capabilities**:
  - `Cr2Builder`: Fluent API to build figures, declare bones, configure dials, and add morph deltas.
  - `PoserAssetPipeline`: Coordinates the export of both assets:
    1. Validates that bone names declared in `Cr2Builder` match the polygon groups `g <groupName>` in `WavefrontMesh`.
    2. Writes the `.obj` file using `@geometry/wavefront-obj`.
  - `PoserWriter.exportNodeStream`: Streams output directly to disk via `node:fs` `createWriteStream`.
- **Files**:
  - `cr2-builder.ts`: Figure assembly API (~190 LOC).
  - `asset-pipeline.ts`: Paired OBJ + CR2 export coordinator (~100 LOC).
- **Estimated Total**: **~290 LOC**.

---

## 5. Summary Metrics: Full Codebase vs. Minimal Port

| Metric | Full ATC C++ Codebase | Minimal OBJ & CR2 Export Plan | Reduction |
| :--- | :---: | :---: | :---: |
| **Architectural Domains** | 28 coupled modules | **2 clean domains (`@geometry/*` & `@poser/*`)** | **Decoupled** |
| **Source Files** | 419 files | **~16 TypeScript files** | **-96%** |
| **Lines of Code (LOC)** | ~39,450 LOC | **~2,570 LOC** | **-93.5%** |
| **Runtime Dependencies** | Boost, Qt, OpenCL, Win32, STL | **0 (Pure Node.js / Electron APIs)** | **100% Native** |
| **Portability** | Legacy Windows C++ | **Standard TypeScript / Node / Electron** | Universal |

---

## 6. Concrete Implementation Architecture

### 6.1 Generic Wavefront OBJ Engine (`@geometry/wavefront-obj`)

Notice that this mesh implementation has **zero knowledge of Poser**—it simply manages standard 3D vertices, texture coordinates, normals, groups, and materials:

```typescript
import { Vector3, Vector2 } from '@geometry/math';
import * as fs from 'node:fs';

export interface FaceVertex {
  vIndex: number;  // 0-based in memory, exported as 1-based
  tIndex?: number; // 0-based
  nIndex?: number; // 0-based
}

export interface MeshFace {
  vertices: FaceVertex[];
  group: string;     // Generic 3D group name (e.g. 'hairRoot', 'head', 'Cube')
  material: string;  // Generic material name (e.g. 'HairStrands', 'DefaultMaterial')
}

export class WavefrontMesh {
  public vertices: Vector3[] = [];
  public uvs: Vector2[] = [];
  public normals: Vector3[] = [];
  public faces: MeshFace[] = [];

  addVertex(x: number, y: number, z: number): number {
    this.vertices.push(new Vector3(x, y, z));
    return this.vertices.length - 1;
  }

  addUV(u: number, v: number): number {
    this.uvs.push(new Vector2(u, v));
    return this.uvs.length - 1;
  }

  addNormal(x: number, y: number, z: number): number {
    this.normals.push(new Vector3(x, y, z));
    return this.normals.length - 1;
  }

  addFace(face: MeshFace): void {
    this.faces.push(face);
  }

  /**
   * Universal Wavefront OBJ streaming exporter.
   * Groups faces by 'g <group>' then 'usemtl <material>'.
   */
  async exportToFile(filePath: string, headerComment: string = 'Exported Wavefront OBJ'): Promise<void> {
    const stream = fs.createWriteStream(filePath, { encoding: 'utf-8' });

    // 1. Write Header & Vertices
    stream.write(`# ${headerComment}\r\n`);
    for (const v of this.vertices) {
      stream.write(`v ${v.x.toFixed(6)} ${v.y.toFixed(6)} ${v.z.toFixed(6)}\r\n`);
    }

    // 2. Write Texture Coordinates
    for (const vt of this.uvs) {
      stream.write(`vt ${vt.u.toFixed(6)} ${vt.v.toFixed(6)}\r\n`);
    }

    // 3. Write Normals
    for (const vn of this.normals) {
      stream.write(`vn ${vn.x.toFixed(6)} ${vn.y.toFixed(6)} ${vn.z.toFixed(6)}\r\n`);
    }

    // 4. Index faces by Group -> Material
    const groupMatMap = new Map<string, Map<string, MeshFace[]>>();
    for (const face of this.faces) {
      if (!groupMatMap.has(face.group)) groupMatMap.set(face.group, new Map());
      const matMap = groupMatMap.get(face.group)!;
      if (!matMap.has(face.material)) matMap.set(face.material, []);
      matMap.get(face.material)!.push(face);
    }

    // 5. Write Faces Grouped
    for (const [groupName, matMap] of groupMatMap.entries()) {
      stream.write(`g ${groupName}\r\n`);
      for (const [matName, faces] of matMap.entries()) {
        stream.write(`usemtl ${matName}\r\n`);
        for (const f of faces) {
          const faceTokens = f.vertices.map(fv => {
            const v = fv.vIndex + 1;
            const vt = fv.tIndex !== undefined ? fv.tIndex + 1 : '';
            const vn = fv.nIndex !== undefined ? fv.nIndex + 1 : '';
            if (vn !== '') return `${v}/${vt}/${vn}`;
            if (vt !== '') return `${v}/${vt}`;
            return `${v}`;
          });
          stream.write(`f ${faceTokens.join(' ')}\r\n`);
        }
      }
    }

    return new Promise((resolve, reject) => {
      stream.on('finish', resolve);
      stream.on('error', reject);
      stream.end();
    });
  }
}
```

---

### 6.2 The Unified Asset Pipeline Example (`@poser/builder`)

Here is how your Electron application builds a hair figure with both `.obj` geometry and `.cr2` rigging in a few clean, strongly-typed lines:

```typescript
// Generic 3D Geometry (Vendor-Agnostic)
import { WavefrontMesh } from '@geometry/wavefront-obj';

// Poser Rigging & Assembly (Poser-Specific)
import { Cr2Builder } from '@poser/builder';
import * as path from 'node:path';

async function generateHairAsset(runtimeDir: string, figureName: string) {
  // 1. Build the Generic 3D Hair Geometry
  const mesh = new WavefrontMesh();

  // Add 3D vertices (v) and UVs (vt)
  const v0 = mesh.addVertex(0.00, 1.80,  0.00);
  const v1 = mesh.addVertex(0.05, 1.85,  0.00);
  const v2 = mesh.addVertex(0.05, 1.95, -0.05);
  const uv0 = mesh.addUV(0.0, 0.0);
  const uv1 = mesh.addUV(1.0, 0.0);
  const uv2 = mesh.addUV(0.5, 1.0);

  // Group polygon faces under 'hairRoot'
  mesh.addFace({
    group: 'hairRoot',
    material: 'HairStrands',
    vertices: [
      { vIndex: v0, tIndex: uv0 },
      { vIndex: v1, tIndex: uv1 },
      { vIndex: v2, tIndex: uv2 }
    ]
  });

  // Relative Poser Runtime paths
  const relativeObjPath = `:Runtime:Geometries:Hair:${figureName}.obj`;
  const absoluteObjPath = path.join(runtimeDir, 'Runtime', 'Geometries', 'Hair', `${figureName}.obj`);
  const absoluteCr2Path = path.join(runtimeDir, 'Runtime', 'Libraries', 'Character', 'Hair', `${figureName}.cr2`);

  // 2. Export the Generic Wavefront OBJ file (compatible with Blender, Three.js, Poser, etc.)
  await mesh.exportToFile(absoluteObjPath, `Geometry for ${figureName}`);

  // 3. Assemble and Export the Poser CR2 rigging file (links to the OBJ groups)
  const cr2 = new Cr2Builder(figureName)
    .setGeometryPath(relativeObjPath)
    .addBone({
      name: 'hairRoot',
      parentName: 'head',
      origin: [0, 1.80, 0],
      endPoint: [0.05, 1.95, -0.05]
    });

  await cr2.exportToDisk(absoluteCr2Path);

  console.log(`Successfully generated and exported:`);
  console.log(`  OBJ: ${absoluteObjPath}`);
  console.log(`  CR2: ${absoluteCr2Path}`);
}
```

---

## 7. Phased Implementation Roadmap

Since this plan only covers **~2,570 lines of code**, implementation proceeds across 4 rapid milestones:

```text
========================================================================================
MILESTONE 1: Generic 3D Geometry Engine (@geometry/math & @geometry/wavefront-obj) (~620 LOC)
  ├── 1.1 Vector3 & Vector2 primitives (~120 LOC)
  ├── 1.2 WavefrontMesh memory model (~150 LOC)
  ├── 1.3 Streaming WavefrontWriter with standard group 'g' & material 'usemtl' (~140 LOC)
  ├── 1.4 WavefrontReader for loading external OBJ meshes (~160 LOC)
  └── 1.5 Vitest tests verifying exact .obj export parity against sample OBJs
========================================================================================
MILESTONE 2: Poser AST & Serializer (@poser/core-ast) (~510 LOC)
  ├── 2.1 PoserNode hierarchical tree (~180 LOC)
  ├── 2.2 Streaming PoserWriter (tabs, braces, float precision, CRLF) (~120 LOC)
  ├── 2.3 PoserReader tokenizer (~150 LOC)
  └── 2.4 PoserPathResolver for :Runtime: paths (~60 LOC)
========================================================================================
MILESTONE 3: Poser Character Model (@poser/character-model) (~1,100 LOC)
  ├── 3.1 RootNode (document version & geometry link) (~250 LOC)
  ├── 3.2 FigureNode (bone links & welds) (~150 LOC)
  ├── 3.3 ActorNode (bone geometry & storageOffset) (~200 LOC)
  ├── 3.4 ChannelsNode & JointNode (rotation dials & constraints) (~300 LOC)
  ├── 3.5 TargetGeomNode (morph deltas: d index dx dy dz) (~100 LOC)
  └── 3.6 GeomCustomNode & MaterialNode (~100 LOC)
========================================================================================
MILESTONE 4: Unified Asset Pipeline & Verification (@poser/builder) (~290 LOC)
  ├── 4.1 Cr2Builder fluent API (~190 LOC)
  ├── 4.2 PoserAssetPipeline coordinating paired OBJ + CR2 export (~100 LOC)
  ├── 4.3 End-to-end integration test generating paired .obj + .cr2
  └── 4.4 Validation in Poser / DAZ Studio / Blender
========================================================================================
```

### Direct Recommendation
This separation gives your Electron application two distinct, highly valuable capabilities:
1. **A clean, generic 3D Wavefront OBJ engine** (`@geometry/wavefront-obj`) that can load, generate, and export OBJ geometry anywhere in your app (including sending geometry directly to WebGL / Three.js viewports or saving to Blender).
2. **A dedicated Poser rigging suite** (`@poser/*`) that consumes the geometry and generates valid Poser CR2 rigging files without polluting the geometry engine with Poser-specific dependencies.
