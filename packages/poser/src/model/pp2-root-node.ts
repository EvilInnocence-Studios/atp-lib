import { Vector3 } from 'atp-geometry';
import { PoserNode } from '../core/poser-node.js';
import { PropNode } from './prop-node.js';

const DEFAULT_PROP_GEOMETRY_PATH = ':Runtime:Geometries:default.obj';

export class Pp2RootNode extends PoserNode {
  public versionNode: PoserNode;
  public docNode: PoserNode;

  private geometryPath: string = DEFAULT_PROP_GEOMETRY_PATH;
  private storageOffsets: Map<string, Vector3> = new Map();
  private pass1Stubs: Map<string, PoserNode> = new Map();
  private pass2Props: PropNode[] = [];

  constructor() {
    super(null, '');
    this.hasChildrenBlock = true;

    this.versionNode = new PoserNode(this, 'version');
    this.versionNode.hasChildrenBlock = true;
    const numNode = new PoserNode(this.versionNode, 'number 9');
    numNode.hasChildrenBlock = false;
    this.versionNode.children.push(numNode);

    this.docNode = new PoserNode(this, 'doc');
    this.docNode.hasChildrenBlock = true;

    this.rebuildChildrenOrder();
  }

  setVersion(versionString: string): this {
    const numNode = this.versionNode.children.find((c) => c.name.startsWith('number'));
    if (numNode) {
      numNode.name = `number ${versionString}`;
    }
    return this;
  }

  setGeometryPath(relativeRuntimePath: string): this {
    const clean =
      relativeRuntimePath.startsWith('"') && relativeRuntimePath.endsWith('"')
        ? relativeRuntimePath.slice(1, -1)
        : relativeRuntimePath;
    this.geometryPath = clean || DEFAULT_PROP_GEOMETRY_PATH;

    for (const prop of this.pass2Props) {
      this.syncPropStub(prop.propId);
    }
    return this;
  }

  getGeometryPath(): string {
    return this.geometryPath;
  }

  setStorageOffset(propName: string, offset: Vector3): this {
    const cleanId = PropNode.sanitizePropId(propName);
    this.storageOffsets.set(cleanId, offset.clone());
    this.syncPropStub(cleanId);
    return this;
  }

  addProp(propName: string): PropNode {
    const cleanId = PropNode.sanitizePropId(propName);
    const existing = this.getProp(cleanId);
    if (existing) {
      return existing;
    }

    const stub = new PoserNode(this, `prop ${cleanId}`);
    stub.hasChildrenBlock = true;
    this.pass1Stubs.set(cleanId, stub);

    const prop = PropNode.createFullPp2(this, propName);
    this.pass2Props.push(prop);

    this.syncPropStub(cleanId);
    this.syncDocBlock();
    this.rebuildChildrenOrder();
    return prop;
  }

  getProp(propName: string): PropNode | undefined {
    const cleanId = PropNode.sanitizePropId(propName);
    return this.pass2Props.find((p) => p.propId === propName || p.propId === cleanId);
  }

  getProps(): PropNode[] {
    return [...this.pass2Props];
  }

  private syncPropStub(propId: string): void {
    const stub = this.pass1Stubs.get(propId);
    if (!stub) return;

    const offset = this.storageOffsets.get(propId) ?? new Vector3(0, 0, 0);
    const offsetNode = new PoserNode(
      stub,
      `storageOffset ${offset.x.toFixed(6)} ${offset.y.toFixed(6)} ${offset.z.toFixed(6)}`
    );
    offsetNode.hasChildrenBlock = false;

    const geomNode = new PoserNode(stub, `objFileGeom 0 0 ${this.geometryPath}`);
    geomNode.hasChildrenBlock = false;

    stub.children = [offsetNode, geomNode];
  }

  private syncDocBlock(): void {
    this.docNode.children = this.pass2Props.map((prop) => {
      const n = new PoserNode(this.docNode, `addActor ${prop.propId}`);
      n.hasChildrenBlock = false;
      return n;
    });
  }

  private rebuildChildrenOrder(): void {
    const ordered: PoserNode[] = [this.versionNode];
    for (const prop of this.pass2Props) {
      const stub = this.pass1Stubs.get(prop.propId);
      if (stub) {
        ordered.push(stub);
      }
    }
    for (const prop of this.pass2Props) {
      ordered.push(prop);
    }
    ordered.push(this.docNode);
    this.children = ordered;
  }
}
