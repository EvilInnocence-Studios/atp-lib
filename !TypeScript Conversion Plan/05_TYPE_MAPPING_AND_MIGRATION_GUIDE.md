# 05. C++ to TypeScript Type Mapping & Migration Guide

## 1. Overview

Migrating a 40,000-line C++ codebase to TypeScript requires translating foundational language idioms. C++ and TypeScript manage memory, types, and execution differently:
- **C++**: Manual/RAII memory management, value vs. reference semantics, stack allocation, templates, compile-time operator overloading, multiple inheritance, and 32/64-bit integer distinctions.
- **TypeScript**: Automatic garbage collection, reference semantics for all objects, single-thread event loop, structural typing with runtime type erasure, and native TypedArrays.

This guide provides concrete rules, patterns, and code examples for translating C++ idioms in ATC into idiomatic, high-performance TypeScript.

---

## 2. Fundamental Type Mappings

| C++ Type | TypeScript Type | Implementation Notes |
| :--- | :--- | :--- |
| `bool` | `boolean` | Direct 1:1 mapping. |
| `int`, `long`, `short`, `unsigned int` | `number` | JS `number` is a 64-bit double capable of safe integers up to $2^{53}-1$ (`Number.MAX_SAFE_INTEGER`). |
| `unsigned __int64`, `uint64_t` | `bigint` | Used in `PointIndex`. Use native `100n` literals and `BigInt(val)`. |
| `float`, `double` | `number` | In vertex buffers, wrap with `Float32Array` or `Float64Array`. |
| `std::string` | `string` | Native UTF-16 JS string. For raw ASCII bytes, use `Uint8Array`. |
| `char*`, `const char*` | `string` or `Uint8Array` | Buffer decoding via `TextDecoder('utf-8')`. |
| `std::vector<T>` | `T[]` or `Array<T>` | For numeric arrays, use TypedArrays (`Float32Array`, `Uint32Array`). |
| `std::map<K, V>` | `Map<K, V>` | Supports arbitrary object/primitive keys. |
| `std::set<T>` | `Set<T>` | Unique collection of values. |
| `std::pair<A, B>` | `[A, B]` (Tuple) | Tuple syntax with full destructuring support: `const [a, b] = pair;`. |
| `std::shared_ptr<T>` | `T` (Garbage Collected) | Native JS object reference. |
| `std::weak_ptr<T>` | `WeakRef<T>` or manual link | `WeakRef` allows GC without circular retention. |
| `std::auto_ptr<T>`, `std::unique_ptr<T>` | `T` | Regular object reference; handle destruction via explicit `.dispose()` if needed. |

---

## 3. Value Semantics vs. Reference Semantics

In C++, objects can be allocated on the stack and passed by value:
```cpp
// C++
ATC::Math::Vector v1(1.0f, 2.0f, 3.0f);
ATC::Math::Vector v2 = v1; // Copies values of x, y, z
v2.x = 10.0f;              // v1.x remains 1.0f
```

In JavaScript/TypeScript, all objects are passed by reference:
```typescript
// TypeScript Caveat
const v1 = new Vector3(1.0, 2.0, 3.0);
const v2 = v1;             // Both point to the exact same object in heap!
v2.x = 10.0;               // Mutates v1.x!
```

### Conversion Rule: Explicit Cloning & Mutating vs. Pure Methods
For mathematical and geometric objects (`Vector`, `Matrix`, `BoundingBox`):
1. Provide an explicit `.clone()` method to produce independent copies:
   ```typescript
   clone(): Vector3 {
     return new Vector3(this.x, this.y, this.z);
   }
   ```
2. Provide a `.copyFrom(other)` method to overwrite existing instances without allocating new memory:
   ```typescript
   copyFrom(other: Vector3): this {
     this.x = other.x;
     this.y = other.y;
     this.z = other.z;
     return this;
   }
   ```

---

## 4. Operator Overloading Alternatives

C++ relies heavily on overloaded operators (`+`, `-`, `*`, `[]`, `<<`):
```cpp
// C++
ATC::Math::Vector v3 = v1 + v2 * 0.5f;
std::string val = myTemplate["USER_NAME"];
```

JavaScript does not support operator overloading. Use the standard mathematical method pattern:

### Pattern A: Method Chaining (Pure / Immutable)
```typescript
const v3 = v1.add(v2.multiplyScalar(0.5));
```

### Pattern B: Static Fast-Path (Allocation-Free)
For loops executing millions of iterations (e.g. 50,000 mesh vertices):
```typescript
export class Vector3 {
  static add(a: Vector3, b: Vector3, out: Vector3): Vector3 {
    out.x = a.x + b.x;
    out.y = a.y + b.y;
    out.z = a.z + b.z;
    return out;
  }
}
```

### Pattern C: Index Operator `[]`
Convert `operator[](std::string key)` to standard `.get(key)` / `.set(key, val)`:
```typescript
myTemplate.set("USER_NAME", "Alice");
const val = myTemplate.get("USER_NAME");
```

---

## 5. Templates vs. TypeScript Generics

C++ templates instantiate new machine code per type at compile time. TypeScript generics enforce types at compile time and erase them at runtime:

### C++ Template:
```cpp
template<class T>
class KDTree {
  void insert(T item);
};
```

### TypeScript Generic:
```typescript
export class KDTree<T> {
  insert(item: T): void { ... }
}
```

### Handling Custom Comparators
In C++, functors with `operator()` are passed as template arguments. In TypeScript, pass comparator functions or lambdas:
```typescript
export type Comparator<T> = (a: T, b: T) => number;

export class PriorityQueue<T> {
  constructor(private compare: Comparator<T>) {}
}
```

---

## 6. Multiple Inheritance to Interfaces & Composition

C++ supports multiple class inheritance. TypeScript only allows single class inheritance:
```cpp
// C++: Multiple Inheritance
class FigureNode : public Node, public ISavable, public ISerializable { ... };
```

### TypeScript Pattern: Single Superclass + Multiple Interface Contracts
```typescript
export class FigureNode extends Node implements ISavable, ISerializable {
  // Implement Node methods via inheritance
  // Implement ISavable contracts explicitly
  async saveToFile(path: string): Promise<void> { ... }
  async loadFromFile(path: string): Promise<void> { ... }
  
  // Implement ISerializable contracts explicitly
  serialize(): Uint8Array { ... }
  unserialize(data: Uint8Array): void { ... }
}
```

---

## 7. High-Performance 3D Memory: TypedArrays

ATC processes large 3D character meshes (Victoria 4, Cookie) containing 50,000+ vertices and 100,000+ polygons. Allocating separate TypeScript object instances for each vertex creates huge GC overhead.

### Dual-Representation Strategy:
1. **High-Level Model (`Mesh`)**: Exposes rich objects (`Vertex`, `Face`, `Group`) for manipulation, rigging, and inspection.
2. **Buffer View (`BufferGeometry`)**: Exposes continuous typed arrays for fast serialization, math transforms, and WebGL rendering:
   ```typescript
   export class VertexBuffer {
     public readonly data: Float32Array; // [x0, y0, z0, x1, y1, z1, ...]
     
     constructor(vertexCount: number) {
       this.data = new Float32Array(vertexCount * 3);
     }
     
     getX(index: number): number { return this.data[index * 3]; }
     getY(index: number): number { return this.data[index * 3 + 1]; }
     getZ(index: number): number { return this.data[index * 3 + 2]; }
     
     set(index: number, x: number, y: number, z: number): void {
       const offset = index * 3;
       this.data[offset] = x;
       this.data[offset + 1] = y;
       this.data[offset + 2] = z;
     }
   }
   ```

---

## 8. Boost.Serialization to Structured Binary & JSON

C++ ATC uses Boost archive macros:
```cpp
template<class Archive>
void serialize(Archive & ar, const unsigned int version) {
  ar & children;
  ar & parent;
  ar & weldNodes;
}
```

### TypeScript Replacements:
1. **JSON Serialization**: For human-readable, schema-flexible data (Poser node definitions, options, logs).
2. **Binary DataView / ArrayBuffer**: For compact vertex caches (`.dat` files) using exact byte layouts:
   ```typescript
   export class BinaryWriter {
     private buffer: ArrayBuffer;
     private view: DataView;
     private offset: number = 0;
     
     writeFloat32(val: number): void {
       this.view.setFloat32(this.offset, val, true /* littleEndian */);
       this.offset += 4;
     }
     writeInt32(val: number): void {
       this.view.setInt32(this.offset, val, true);
       this.offset += 4;
     }
     getBuffer(): Uint8Array {
       return new Uint8Array(this.buffer, 0, this.offset);
     }
   }
   ```

---

## 9. Error Handling & Exception Translation

C++ throws arbitrary types (`throw "Error"`, `throw MyCustomException()`).

### TypeScript Rule:
Always inherit from standard `Error`:
```typescript
export class ATCError extends Error {
  constructor(message: string) {
    super(message);
    this.name = this.constructor.name;
    Error.captureStackTrace?.(this, this.constructor);
  }
}

export class WavefrontParseException extends ATCError {
  constructor(message: string, public lineNumber: number) {
    super(`Wavefront parse error at line ${lineNumber}: ${message}`);
  }
}
```
