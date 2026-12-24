import { Vector3 } from 'atp-geometry';
import { PoserNode } from '../core/poser-node.js';
import { GeomCustomNode } from './geomcustom-node.js';
import { ChannelsNode } from './channels-node.js';
import { VectorNode } from './vector-node.js';
import { MaterialNode } from './material-node.js';

export type PropNodeMode = 'embedded' | 'pp2';

export class PropNode extends PoserNode {
  public propId: string;
  public geomCustom: GeomCustomNode;
  public channels: ChannelsNode;
  public originNode: VectorNode | null = null;
  public endPointNode: VectorNode | null = null;
  public orientationNode: VectorNode | null = null;

  static sanitizePropId(name: string): string {
    const trimmed = name.trim();
    const colonIdx = trimmed.lastIndexOf(':');
    if (colonIdx !== -1) {
      const base = trimmed.slice(0, colonIdx).trim().replace(/\s+/g, '_');
      const suffix = trimmed.slice(colonIdx + 1).trim();
      return `${base}:${suffix}`;
    }
    return trimmed.replace(/\s+/g, '_') || 'prop';
  }

  constructor(
    parent: PoserNode | null = null,
    public propName: string = 'Prop',
    mode: PropNodeMode = 'embedded'
  ) {
    const displayName = propName.trim();
    const cleanId = PropNode.sanitizePropId(displayName);
    super(parent, mode === 'pp2' ? `prop ${cleanId}` : `prop ${propName}`);
    this.propId = cleanId;
    this.hasChildrenBlock = true;

    if (mode === 'embedded') {
      this.geomCustom = new GeomCustomNode(this);
      this.children.push(this.geomCustom);

      this.channels = new ChannelsNode(this);
      this.children.push(this.channels);
      return;
    }

    // Standalone PP2 Pass 2 prop layout
    this.geomCustom = new GeomCustomNode(null);

    const addProp = (text: string): PoserNode => {
      const node = new PoserNode(this, text);
      node.hasChildrenBlock = false;
      this.children.push(node);
      return node;
    };

    addProp(`name ${displayName}`);
    addProp('on');
    addProp('bend 1');
    addProp('animatableOrigin 0');
    addProp('dynamicsLock 1');
    addProp('hidden 0');
    addProp('addToMenu 1');
    addProp('castsShadow 1');
    addProp('includeInDepthCue 1');
    addProp('useZBuffer 1');
    addProp('parent UNIVERSE');
    addProp('creaseAngle 80');

    this.channels = new ChannelsNode(this);
    this.channels.createPropChannels(new Vector3(0, 0, 0));
    this.children.push(this.channels);

    this.endPointNode = new VectorNode(this, 'endPoint', new Vector3(0, 1, 0));
    this.children.push(this.endPointNode);

    this.originNode = new VectorNode(this, 'origin', new Vector3(0, 0, 0));
    this.children.push(this.originNode);

    this.orientationNode = new VectorNode(this, 'orientation', new Vector3(0, 0, 0));
    this.children.push(this.orientationNode);

    addProp('displayOrigin 0');
    addProp('displayMode USEPARENT');
    addProp('customMaterial 1');

    const previewMat = new MaterialNode(this, 'Preview');
    this.children.push(previewMat);

    addProp('locked 0');
    addProp('backfaceCull 0');
    addProp('visibleInReflections 1');
    addProp('visibleInRender 1');
    addProp('visibleInCamera 1');
    addProp('visibleInIDL 1');
    addProp('displacementBounds 0');
    addProp('shadingRate 0.2');
    addProp('smoothPolys 0');
  }

  static createFullPp2(parent: PoserNode | null = null, propName: string = 'Prop'): PropNode {
    return new PropNode(parent, propName, 'pp2');
  }

  setObjPath(objRelativePath: string): this {
    this.geomCustom.setObjPath(objRelativePath);
    return this;
  }

  setOrigin(v: Vector3): this {
    if (this.originNode) {
      this.originNode.setVector('origin', v);
      this.channels.syncOriginAndEndPoint(v, this.getEndPoint());
    }
    return this;
  }

  getOrigin(): Vector3 {
    return this.originNode ? this.originNode.getVector() : new Vector3(0, 0, 0);
  }

  setEndPoint(v: Vector3): this {
    if (this.endPointNode) {
      this.endPointNode.setVector('endPoint', v);
      this.channels.syncOriginAndEndPoint(this.getOrigin(), v);
    }
    return this;
  }

  getEndPoint(): Vector3 {
    return this.endPointNode ? this.endPointNode.getVector() : new Vector3(0, 1, 0);
  }

  setOrientation(v: Vector3): this {
    if (this.orientationNode) {
      this.orientationNode.setVector('orientation', v);
    }
    return this;
  }

  getOrientation(): Vector3 {
    return this.orientationNode ? this.orientationNode.getVector() : new Vector3(0, 0, 0);
  }

  setParentProp(parentRef: string): this {
    return this.setParentDirective('parent', parentRef);
  }

  setSmartParent(actorRef: string): this {
    return this.setParentDirective('smartparent', actorRef);
  }

  private setParentDirective(keyword: 'parent' | 'smartparent', target: string): this {
    const line = `${keyword} ${target.trim()}`;
    const existing = this.children.find(
      (c) => c.name.startsWith('parent ') || c.name.startsWith('smartparent ')
    );
    if (existing) {
      existing.name = line;
    } else {
      const node = new PoserNode(this, line);
      node.hasChildrenBlock = false;
      this.children.push(node);
    }
    return this;
  }

  addMaterial(materialName: string): MaterialNode {
    const existing = this.getMaterial(materialName);
    if (existing) {
      return existing;
    }
    const mat = new MaterialNode(this, materialName);
    const lockedIdx = this.children.findIndex((c) => c.name.startsWith('locked '));
    if (lockedIdx !== -1) {
      this.children.splice(lockedIdx, 0, mat);
    } else {
      this.children.push(mat);
    }
    return mat;
  }

  getMaterial(materialName: string): MaterialNode | undefined {
    return this.getMaterials().find(
      (m) => m.materialName === materialName || m.name === `material ${materialName}`
    );
  }

  getMaterials(): MaterialNode[] {
    return this.children.filter((c) => c instanceof MaterialNode) as MaterialNode[];
  }
}
