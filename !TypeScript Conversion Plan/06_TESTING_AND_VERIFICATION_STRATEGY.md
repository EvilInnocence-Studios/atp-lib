# 06. Testing, Verification & Parity Strategy

## 1. Overview

A code conversion of this scale cannot rely on visual inspection or compile-time checks alone. To ensure that the TypeScript port of ATC is completely bug-free and mathematically identical to the original C++ library, we employ a strict **three-tiered verification strategy**:

1. **Unit Testing**: Translating existing CxxTest suites into modern Vitest test suites.
2. **End-to-End Parity Verification**: Running converted algorithms against identical binary and text assets (`source.cr2`, `Cookie.obj`, `Vicky 4.obj`) and verifying that the outputs match the original C++ outputs within floating-point tolerance ($\epsilon \le 10^{-5}$).
3. **Performance Benchmarking**: Ensuring that JavaScript/TypeScript spatial searches and mesh deformation pipelines perform within acceptable limits of the native C++ code.

---

## 2. Test Framework: Vitest

ATC will use **Vitest** as the primary test runner:
- **Zero Config TypeScript**: Executes `.ts` test files directly without slow transpilation steps.
- **Fast In-Memory Execution**: Executes unit test suites in milliseconds using Worker threads.
- **Jest-Compatible Matchers**: Familiar `expect()`, `describe()`, and `it()` APIs.
- **Native Benchmarking**: Built-in benchmark suite (`vitest bench`) for measuring performance regressions.

### Mapping CxxTest Assertions to Vitest

| CxxTest Macro | Vitest Equivalent | Example |
| :--- | :--- | :--- |
| `TS_ASSERT(cond)` | `expect(cond).toBe(true)` | `expect(node.isValid()).toBe(true);` |
| `TS_ASSERT_EQUALS(a, b)` | `expect(a).toBe(b)` or `toEqual` | `expect(mesh.vertexCount).toBe(452);` |
| `TS_ASSERT_DELTA(a, b, d)`| `expect(a).toBeCloseTo(b, digits)` | `expect(v.length()).toBeCloseTo(1.0, 5);` |
| `TS_ASSERT_DIFFERS(a, b)` | `expect(a).not.toBe(b)` | `expect(id).not.toBe(0);` |
| `TS_ASSERT_THROWS_NOTHING(f)` | `expect(() => f()).not.toThrow()` | `expect(() => node.load(file)).not.toThrow();` |
| `TS_ASSERT_THROWS(f, type)` | `expect(() => f()).toThrow(type)` | `expect(() => parse(bad)).toThrow(ParseException);` |

---

## 3. Porting Existing ATC Test Suites

The repository contains concrete CxxTest test suites in `_test/ATC Tests`:

### 3.1 Poser Node Test Suite
- **C++ Reference**: [_test/ATC Tests/Poser/Node.h](file:///p:/Libraries/atc/_test/ATC%20Tests/Poser/Node.h)
- **Ported Vitest Suite (`test/unit/poser/node.test.ts`)**:
  ```typescript
  import { describe, it, expect } from 'vitest';
  import { PoserNode } from '@/poser/node';
  import { NodeFileSystem } from '@/file/node_file_system';
  import path from 'node:path';

  describe('Poser Node Loading and Saving Parity', () => {
    const fs = new NodeFileSystem();
    const fixturesDir = path.resolve(__dirname, '../../fixtures/poser');
    const sourceFile = path.join(fixturesDir, 'source.cr2');
    const targetFile = path.join(fixturesDir, 'output_target.cr2');
    const target2File = path.join(fixturesDir, 'output_target2.cr2');

    it('should parse 3.3MB CR2 file without error', async () => {
      const node = new PoserNode();
      await expect(node.loadFromFile(sourceFile, fs)).resolves.not.toThrow();
      
      // Verify root properties
      expect(node.name).toBe('FIGURE_ROOT');
      expect(node.findChildren('actor').length).toBeGreaterThan(0);
    });

    it('should achieve serialization idempotency (round-trip save/load)', async () => {
      const node1 = new PoserNode();
      await node1.loadFromFile(sourceFile, fs);
      await node1.saveToFile(targetFile, fs);

      const node2 = new PoserNode();
      await node2.loadFromFile(targetFile, fs);
      await node2.saveToFile(target2File, fs);

      const content1 = await fs.readText(targetFile);
      const content2 = await fs.readText(target2File);
      expect(content1).toBe(content2);
    });
  });
  ```

### 3.2 Geometry Wavefront OBJ Test Suite
- **C++ Reference**: `_test/ATC Tests/Geometry/Wavefront.h`
- **Ported Vitest Suite (`test/unit/geometry/wavefront.test.ts`)**:
  ```typescript
  import { describe, it, expect } from 'vitest';
  import { WavefrontLoader } from '@/geometry/wavefront';
  import path from 'node:path';

  describe('Wavefront OBJ Parser Parity', () => {
    it('should correctly parse vertices, normals, and polygon groups', async () => {
      const objPath = path.resolve(__dirname, '../../fixtures/geometry/test_cube.obj');
      const mesh = await WavefrontLoader.load(objPath);

      expect(mesh.vertices.length).toBe(8);
      expect(mesh.faces.length).toBe(6);
      expect(mesh.groups.has('default')).toBe(true);
    });
  });
  ```

### 3.3 Incremental Nearest Neighbor (INN) Test Suite
- **C++ Reference**: `_test/ATC Tests/Algorithms/INN.h`
- **Ported Vitest Suite (`test/unit/algorithms/inn.test.ts`)**:
  ```typescript
  import { describe, it, expect } from 'vitest';
  import { IncrementalNearestNeighbor } from '@/algorithms/inn';
  import { Vector3 } from '@/math/vector';

  describe('Incremental Nearest Neighbor Algorithm', () => {
    it('should return points in strictly ascending distance order', () => {
      const points = [
        new Vector3(0, 0, 0),
        new Vector3(10, 0, 0),
        new Vector3(2, 0, 0),
        new Vector3(5, 0, 0),
      ];

      const inn = new IncrementalNearestNeighbor(points);
      const query = new Vector3(1, 0, 0);

      const first = inn.next(query);
      const second = inn.next(query);
      const third = inn.next(query);

      expect(first.index).toBe(0); // dist = 1
      expect(second.index).toBe(2); // dist = 1
      expect(third.index).toBe(3); // dist = 4
    });
  });
  ```

---

## 4. End-to-End Parity Verification with Test Drivers

The codebase includes full integration pipelines:
- [_test/ATC Test Drivers/XD Transformer/XD Transformer.cpp](file:///p:/Libraries/atc/_test/ATC%20Test%20Drivers/XD%20Transformer/XD%20Transformer.cpp)
- [_test/ATC Test Drivers/Poser File Loading and Saving/Poser File Loading and Saving.cpp](file:///p:/Libraries/atc/_test/ATC%20Test%20Drivers/Poser%20File%20Loading%20and%20Saving/Poser%20File%20Loading%20and%20Saving.cpp)

### Golden Master Testing Workflow:
1. **Generate Golden Outputs**: Execute the existing C++ drivers using the assets in `_files/`:
   - `source.cr2` $\to$ `target.cr2`
   - `Vicky 4.obj` + `Cookie.obj` + `V4 Heartsong - Source.obj` $\to$ `Cookie Heartsong - Converted.obj`
2. **Execute TypeScript Port**: Run the converted TypeScript pipeline on the same source assets.
3. **Automated Comparator**: Compare the TypeScript output against the C++ Golden Master:
   - For text files (`.cr2`): Normalizing whitespace and asserting token parity.
   - For geometric meshes (`.obj`): Comparing vertex coordinates with $\Delta \le 10^{-4}$ tolerance.

---

## 5. Performance Benchmarking & Thresholds

Because 3D mesh transformation is computationally demanding, we establish automated benchmark suites using `vitest bench`:

```typescript
import { bench, describe } from 'vitest';
import { KDTree } from '@/data-structures/kd-tree';
import { Vector3 } from '@/math/vector';

describe('KD-Tree Spatial Query Benchmarks', () => {
  const points = Array.from({ length: 50000 }, () => 
    new Vector3(Math.random() * 100, Math.random() * 100, Math.random() * 100)
  );
  const tree = new KDTree(points);
  const query = new Vector3(50, 50, 50);

  bench('50k Point Nearest Neighbor Query', () => {
    tree.findNearest(query);
  }, { time: 1000 });
});
```

### Performance Targets:
- **Vector Operations**: $\ge 10,000,000$ operations / sec (using static/in-place methods).
- **KD-Tree 50k Search**: $\le 0.05$ ms per single nearest-neighbor query.
- **Wavefront OBJ Parser**: $\ge 50,000$ vertices / sec.
- **Poser 3.3MB CR2 Parser**: $\le 450$ ms total parse time.

---

## 6. Continuous Integration & Quality Gates

Every Tier branch must pass the following automated quality checks before progression to the next Tier:
1. `tsc --noEmit`: 100% type-clean compile with `"strict": true`. Zero `any` types permitted.
2. `vitest run`: 100% test pass rate across all ported unit tests.
3. Code Coverage: $\ge 85\%$ line coverage on mathematical and algorithmic modules.
4. Parity Verification: All golden master comparison tests pass within defined tolerances.
