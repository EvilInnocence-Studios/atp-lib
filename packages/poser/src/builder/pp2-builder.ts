import { Vector3 } from 'atp-geometry';
import { Pp2RootNode } from '../model/pp2-root-node.js';
import { PropNode } from '../model/prop-node.js';
import { MaterialNode } from '../model/material-node.js';
import { PoserWriter } from '../core/poser-writer.js';
import { Cr2ValidationResult } from './cr2-validator.js';
import { validatePp2 } from './pp2-validator.js';

export interface AddPropOptions {
  name: string;
  parentName?: string;
  smartParent?: string;
  origin?: Vector3 | [number, number, number];
  endPoint?: Vector3 | [number, number, number];
  orientation?: Vector3 | [number, number, number];
  storageOffset?: Vector3 | [number, number, number];
}

export class Pp2Builder {
  public root: Pp2RootNode;
  private primaryPropId: string;

  constructor(propName: string = 'Prop') {
    this.root = new Pp2RootNode();
    const prop = this.root.addProp(propName);
    this.primaryPropId = prop.propId;
  }

  setVersion(version: string): this {
    this.root.setVersion(version);
    return this;
  }

  setGeometryPath(relativeRuntimePath: string): this {
    this.root.setGeometryPath(relativeRuntimePath);
    return this;
  }

  addProp(options: AddPropOptions): PropNode {
    const prop = this.root.addProp(options.name);

    if (options.origin) {
      const orig = Array.isArray(options.origin)
        ? Vector3.fromArray(options.origin)
        : options.origin;
      prop.setOrigin(orig);
    }

    if (options.endPoint) {
      const end = Array.isArray(options.endPoint)
        ? Vector3.fromArray(options.endPoint)
        : options.endPoint;
      prop.setEndPoint(end);
    }

    if (options.orientation) {
      const orient = Array.isArray(options.orientation)
        ? Vector3.fromArray(options.orientation)
        : options.orientation;
      prop.setOrientation(orient);
    }

    if (options.parentName) {
      prop.setParentProp(options.parentName);
    }

    if (options.smartParent) {
      prop.setSmartParent(options.smartParent);
    }

    if (options.storageOffset) {
      const offset = Array.isArray(options.storageOffset)
        ? Vector3.fromArray(options.storageOffset)
        : options.storageOffset;
      this.root.setStorageOffset(options.name, offset);
    }

    return prop;
  }

  setOrigin(origin: Vector3 | [number, number, number]): this {
    const prop = this.root.getProp(this.primaryPropId);
    if (prop) {
      prop.setOrigin(Array.isArray(origin) ? Vector3.fromArray(origin) : origin);
    }
    return this;
  }

  setEndPoint(endPoint: Vector3 | [number, number, number]): this {
    const prop = this.root.getProp(this.primaryPropId);
    if (prop) {
      prop.setEndPoint(Array.isArray(endPoint) ? Vector3.fromArray(endPoint) : endPoint);
    }
    return this;
  }

  setOrientation(orientation: Vector3 | [number, number, number]): this {
    const prop = this.root.getProp(this.primaryPropId);
    if (prop) {
      prop.setOrientation(Array.isArray(orientation) ? Vector3.fromArray(orientation) : orientation);
    }
    return this;
  }

  setStorageOffset(offset: Vector3 | [number, number, number]): this {
    this.root.setStorageOffset(
      this.primaryPropId,
      Array.isArray(offset) ? Vector3.fromArray(offset) : offset
    );
    return this;
  }

  addMaterial(materialName: string, diffuseColor?: [number, number, number]): MaterialNode {
    const prop = this.root.getProp(this.primaryPropId);
    if (!prop) {
      throw new Error(`Primary prop '${this.primaryPropId}' not found in PP2 document`);
    }
    const mat = prop.addMaterial(materialName);
    if (diffuseColor) {
      mat.setDiffuseColor(diffuseColor[0], diffuseColor[1], diffuseColor[2]);
    }
    return mat;
  }

  addMorphDelta(
    propName: string,
    morphName: string,
    deltas: Map<number, Vector3>
  ): this {
    const prop = this.root.getProp(propName);
    if (!prop) {
      throw new Error(`Prop '${propName}' not found in PP2 document`);
    }
    const morph = prop.channels.addMorph(morphName);
    morph.setDeltas(deltas);
    return this;
  }

  validate(): Cr2ValidationResult {
    return validatePp2(this.root);
  }

  toString(): string {
    return PoserWriter.writeToString(this.root);
  }

  async exportToDisk(outputPath: string): Promise<void> {
    await PoserWriter.exportToFile(this.root, outputPath);
  }
}
