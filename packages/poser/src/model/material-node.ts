import { PoserNode } from '../core/poser-node.js';

export class MaterialNode extends PoserNode {
  private specularMapPath: string | null = null;

  constructor(
    parent: PoserNode | null = null,
    public materialName: string = 'Preview'
  ) {
    super(parent, `material ${materialName}`);
    this.hasChildrenBlock = true;

    this.addPropertyNode('KdColor 1 1 1 1');
    this.addPropertyNode('KaColor 0 0 0 1');
    this.addPropertyNode('KsColor 0 0 0 1');
    this.addPropertyNode('TextureColor 1 1 1 1');
    this.addPropertyNode('NsExponent 50');
    this.addPropertyNode('tMin 0');
    this.addPropertyNode('tMax 0');
    this.addPropertyNode('tExpo 0.6');
    this.addPropertyNode('bumpStrength 1');
    this.addPropertyNode('ksIgnoreTexture 0');
    this.addPropertyNode('reflectThruLights 1');
    this.addPropertyNode('reflectThruKd 0');
    this.addPropertyNode('textureMap NO_MAP');
    this.addPropertyNode('bumpMap NO_MAP');
    this.addPropertyNode('reflectionMap NO_MAP');
    this.addPropertyNode('transparencyMap NO_MAP');
    this.addPropertyNode('ReflectionColor 1 1 1 1');
    this.addPropertyNode('reflectionStrength 1');
  }

  setTextureMap(texturePath: string): this {
    this.setMapProperty('textureMap', texturePath);
    if (this.hasShaderTree()) {
      this.rebuildShaderTree();
    }
    return this;
  }

  setColors(
    kd?: [number, number, number],
    ka?: [number, number, number],
    ks?: [number, number, number]
  ): this {
    if (kd) {
      const line = `KdColor ${kd[0].toFixed(6)} ${kd[1].toFixed(6)} ${kd[2].toFixed(6)} 1`;
      this.setOrAddProperty('KdColor', line);
    }
    if (ka) {
      const line = `KaColor ${ka[0].toFixed(6)} ${ka[1].toFixed(6)} ${ka[2].toFixed(6)} 1`;
      this.setOrAddProperty('KaColor', line);
    }
    if (ks) {
      const line = `KsColor ${ks[0].toFixed(6)} ${ks[1].toFixed(6)} ${ks[2].toFixed(6)} 1`;
      this.setOrAddProperty('KsColor', line);
    }
    if (this.hasShaderTree()) {
      this.rebuildShaderTree();
    }
    return this;
  }

  setDiffuseColor(r: number, g: number, b: number, a: number = 1): this {
    const line = `KdColor ${r.toFixed(4)} ${g.toFixed(4)} ${b.toFixed(4)} ${a.toFixed(4)}`;
    this.setOrAddProperty('KdColor', line);
    if (this.hasShaderTree()) {
      this.rebuildShaderTree();
    }
    return this;
  }

  setTransparencyMap(
    texturePath: string,
    tMin: number = 1,
    tMax: number = 0,
    tExpo: number = 0.6
  ): this {
    this.setOrAddProperty('tMin', `tMin ${tMin}`);
    this.setOrAddProperty('tMax', `tMax ${tMax}`);
    this.setOrAddProperty('tExpo', `tExpo ${tExpo}`);
    this.setMapProperty('transparencyMap', texturePath);
    if (this.hasShaderTree()) {
      this.rebuildShaderTree();
    }
    return this;
  }

  setBumpMap(texturePath: string, bumpStrength: number = 1): this {
    this.setOrAddProperty('bumpStrength', `bumpStrength ${bumpStrength}`);
    this.setMapProperty('bumpMap', texturePath);
    if (this.hasShaderTree()) {
      this.rebuildShaderTree();
    }
    return this;
  }

  setSpecularMap(texturePath: string): this {
    const clean =
      texturePath.startsWith('"') && texturePath.endsWith('"')
        ? texturePath.slice(1, -1)
        : texturePath;
    this.specularMapPath = clean && clean !== 'NO_MAP' ? clean : null;
    this.rebuildShaderTree();
    return this;
  }

  private hasShaderTree(): boolean {
    return (
      Boolean(this.specularMapPath) ||
      Boolean(this.children?.some((c) => c.name === 'shaderTree'))
    );
  }

  private rebuildShaderTree(): void {
    let shaderTree = this.children?.find((c) => c.name === 'shaderTree');
    if (!shaderTree) {
      shaderTree = new PoserNode(this, 'shaderTree');
      shaderTree.hasChildrenBlock = true;
      this.children.push(shaderTree);
    }

    const kd = this.getDiffuseColor() ?? [1, 1, 1, 1];
    const ka = this.extractColor('KaColor') ?? [0, 0, 0, 1];
    const ks = this.extractColor('KsColor') ?? [0, 0, 0, 1];
    const tMin = this.extractScalar('tMin') ?? 0;
    const tMax = this.extractScalar('tMax') ?? 0;
    const tExpo = this.extractScalar('tExpo') ?? 0.6;
    const bumpStrength = this.extractScalar('bumpStrength') ?? 1;

    const diffuseMap = this.getTextureMap();
    const specMap = this.specularMapPath;
    const transMap = this.getTransparencyMap();
    const bumpMap = this.getBumpMap();

    const hasSpec = Boolean(specMap || (ks[0] > 0 || ks[1] > 0 || ks[2] > 0));

    shaderTree.children = [];

    // 1. Build root PoserSurface node
    const surfaceNode = new PoserNode(shaderTree, 'node "poser" "PoserSurface"');
    surfaceNode.hasChildrenBlock = true;

    const addSimpleProp = (parent: PoserNode, text: string) => {
      const p = new PoserNode(parent, text);
      p.hasChildrenBlock = false;
      parent.children.push(p);
    };

    addSimpleProp(surfaceNode, 'name "PoserSurface"');
    addSimpleProp(surfaceNode, 'pos 10 10');
    addSimpleProp(surfaceNode, 'showPreview 1');

    const addNodeInput = (
      parent: PoserNode,
      inputId: string,
      displayName: string,
      valueStr: string,
      nodeRef: string = 'NO_NODE',
      fileStr: string = '"NO_MAP"'
    ) => {
      const inp = new PoserNode(parent, `nodeInput "${inputId}"`);
      inp.hasChildrenBlock = true;
      addSimpleProp(inp, `name "${displayName}"`);
      addSimpleProp(inp, `value ${valueStr}`);
      addSimpleProp(inp, 'parmR NO_PARM');
      addSimpleProp(inp, 'parmG NO_PARM');
      addSimpleProp(inp, 'parmB NO_PARM');
      addSimpleProp(inp, `node ${nodeRef}`);
      addSimpleProp(inp, `file ${fileStr}`);
      parent.children.push(inp);
    };

    addNodeInput(
      surfaceNode,
      'Diffuse_Color',
      'Diffuse_Color',
      `${kd[0]} ${kd[1]} ${kd[2]}`,
      diffuseMap ? '"Diffuse_Map"' : 'NO_NODE'
    );
    addNodeInput(surfaceNode, 'Diffuse_Value', 'Diffuse_Value', '1 0 10');
    addNodeInput(
      surfaceNode,
      'Highlight_Color',
      'Specular_Color',
      `${ks[0]} ${ks[1]} ${ks[2]}`,
      specMap ? '"Specular_Map"' : 'NO_NODE'
    );
    addNodeInput(
      surfaceNode,
      'Highlight_Value',
      'Specular_Value',
      hasSpec ? '1 0 10' : '0 0 10'
    );
    addNodeInput(surfaceNode, 'Roughness', 'Highlight_Size', hasSpec ? '0.1 0 10' : '0 0 10');
    addNodeInput(
      surfaceNode,
      'Ambient_Color',
      'Ambient_Color',
      `${ka[0]} ${ka[1]} ${ka[2]}`
    );
    addNodeInput(surfaceNode, 'Ambient_Value', 'Ambient_Value', '0 0 10');
    addNodeInput(
      surfaceNode,
      'Transparency_Max',
      'Transparency',
      `${tMax} 0 1`,
      transMap ? '"Transparency_Map"' : 'NO_NODE'
    );
    addNodeInput(
      surfaceNode,
      'Transparency_Min',
      'Transparency_Edge',
      `${tMin} 0 1`,
      transMap ? '"Transparency_Map"' : 'NO_NODE'
    );
    addNodeInput(
      surfaceNode,
      'Transparency_Falloff',
      'Transparency_Falloff',
      `${tExpo} 0 100`
    );
    addNodeInput(surfaceNode, 'Translucence_Color', 'Translucence_Color', '0 0 0');
    addNodeInput(surfaceNode, 'Translucence_Value', 'Translucence_Value', '0 0 10');
    addNodeInput(surfaceNode, 'Reflection_Color', 'Reflection_Color', '1 1 1');
    addNodeInput(surfaceNode, 'Reflection_Value', 'Reflection_Value', '1 0 10');
    addNodeInput(surfaceNode, 'Refraction_Color', 'Refraction_Color', '1 1 1');
    addNodeInput(surfaceNode, 'Refraction_Value', 'Refraction_Value', '1 0 10');
    addNodeInput(
      surfaceNode,
      'Bump',
      'Bump',
      `${bumpStrength} -10 10`,
      bumpMap ? '"Bump_Map"' : 'NO_NODE'
    );
    addNodeInput(surfaceNode, 'Displacement', 'Displacement', '1 -10 10');
    addNodeInput(surfaceNode, 'AlternateDiffuse', 'Alternate_Diffuse', '1 1 1');
    addNodeInput(surfaceNode, 'AlternateSpecular', 'Alternate_Specular', '1 1 1');
    addNodeInput(surfaceNode, 'ReflectionLiteMult', 'Reflection_Lite_Mult', '1 0 1');
    addNodeInput(surfaceNode, 'ReflectionKdMult', 'Reflection_Kd_Mult', '0 0 1');
    addNodeInput(surfaceNode, 'Gradient_Bump', 'Gradient_Bump', '1 -1 1');
    addNodeInput(surfaceNode, 'ShadowCatchOnly', 'Shadow_Catch_Only', '0 0 1', 'NO_NODE', '""');
    addNodeInput(surfaceNode, 'ToonID', 'ToonID', '38 0 32768', 'NO_NODE', '""');
    addNodeInput(surfaceNode, 'Normals_Forward', 'Normals_Forward', '0 0 1', 'NO_NODE', '""');

    shaderTree.children.push(surfaceNode);

    // 2. Helper to build a complete Poser image_map shader node
    const buildImageMapNode = (nodeId: string, filePath: string, posX: number, posY: number) => {
      const imgNode = new PoserNode(shaderTree!, `node "image_map" "${nodeId}"`);
      imgNode.hasChildrenBlock = true;
      addSimpleProp(imgNode, `name "${nodeId}"`);
      addSimpleProp(imgNode, `pos ${posX} ${posY}`);

      addNodeInput(imgNode, 'Image_Source', 'Image_Source', '0 0 0', 'NO_NODE', `"${filePath}"`);
      addNodeInput(imgNode, 'Auto_Fit', 'Auto_Fit', '0 0 0', 'NO_NODE', '""');
      addNodeInput(imgNode, 'U_Scale', 'U_Scale', '1 -1 1');
      addNodeInput(imgNode, 'V_Scale', 'V_Scale', '1 -1 1');
      addNodeInput(imgNode, 'U_Offset', 'U_Offset', '0 0 1');
      addNodeInput(imgNode, 'V_Offset', 'V_Offset', '0 0 1');
      addNodeInput(imgNode, 'Texture_Coords', 'Texture_Coords', '1 0 0');
      addNodeInput(imgNode, 'Image_Mapped', 'Image_Mapped', '4 0 0');
      addNodeInput(imgNode, 'Background', 'Background', '1 1 1');
      addNodeInput(imgNode, 'Global_Coordinates', 'Global_Coordinates', '0 0 1');
      addNodeInput(imgNode, 'Mirror_U', 'Mirror_U', '0 0 0');
      addNodeInput(imgNode, 'Mirror_V', 'Mirror_V', '0 0 0');
      addNodeInput(imgNode, 'Texture_Strength', 'Texture_Strength', '1 0 1');
      addNodeInput(imgNode, 'Filtering', 'Filtering', '3 0 0', 'NO_NODE', '""');

      shaderTree!.children.push(imgNode);
    };

    if (diffuseMap) {
      buildImageMapNode('Diffuse_Map', diffuseMap, 200, 10);
    }
    if (specMap) {
      buildImageMapNode('Specular_Map', specMap, 200, 120);
    }
    if (transMap) {
      buildImageMapNode('Transparency_Map', transMap, 200, 230);
    }
    if (bumpMap) {
      buildImageMapNode('Bump_Map', bumpMap, 200, 340);
    }
  }

  private extractColor(prefix: string): [number, number, number, number] | null {
    const lower = prefix.toLowerCase();
    const node = this.children?.find((c) => c.name.toLowerCase().startsWith(lower + ' '));
    if (node) {
      const parts = node.name.split(/\s+/);
      if (parts.length >= 5) {
        return [
          parseFloat(parts[1]),
          parseFloat(parts[2]),
          parseFloat(parts[3]),
          parseFloat(parts[4]),
        ];
      }
    }
    return null;
  }

  private extractScalar(prefix: string): number | null {
    const lower = prefix.toLowerCase();
    const node = this.children?.find((c) => c.name.toLowerCase().startsWith(lower + ' '));
    if (node) {
      const parts = node.name.split(/\s+/);
      if (parts.length >= 2) {
        const val = parseFloat(parts[1]);
        return Number.isNaN(val) ? null : val;
      }
    }
    return null;
  }

  setNsExponent(nsExponent: number = 45): this {
    this.setOrAddProperty('NsExponent', `NsExponent ${nsExponent}`);
    return this;
  }

  getTextureMap(): string | null {
    return this.extractMapPath('textureMap');
  }

  getTransparencyMap(): string | null {
    return this.extractMapPath('transparencyMap');
  }

  getBumpMap(): string | null {
    return this.extractMapPath('bumpMap');
  }

  getSpecularMap(): string | null {
    if (this.specularMapPath) {
      return this.specularMapPath;
    }
    const shaderTree = this.children?.find((c) => c.name === 'shaderTree');
    if (shaderTree) {
      const specNode = shaderTree.children.find(
        (c) => c.name === 'node "image_map" "Specular_Map"'
      );
      const imgSource = specNode?.children.find(
        (c) => c.name === 'nodeInput "Image_Source"'
      );
      const fileProp = imgSource?.children.find((c) => c.name.startsWith('file '));
      if (fileProp) {
        const rest = fileProp.name.slice('file'.length).trim();
        if (rest.startsWith('"') && rest.endsWith('"')) {
          return rest.slice(1, -1);
        }
        return rest;
      }
    }
    return this.extractMapPath('specularMap');
  }

  private setMapProperty(prefix: string, texturePath: string): void {
    if (!texturePath || texturePath === 'NO_MAP') {
      const node = this.setOrAddProperty(prefix, `${prefix} NO_MAP`);
      node.children = [];
      return;
    }
    const formatted = texturePath.startsWith('"') ? texturePath : `"${texturePath}"`;
    const node = this.setOrAddProperty(prefix, `${prefix} ${formatted}`);
    node.hasChildrenBlock = false;
    const flagsNode = new PoserNode(node, '0 0');
    flagsNode.hasChildrenBlock = false;
    node.children = [flagsNode];
  }

  private extractMapPath(prefix: string): string | null {
    const node = this.children?.find((c) => c.name.startsWith(prefix));
    if (!node) return null;
    const rest = node.name.slice(prefix.length).trim();
    if (!rest || rest === 'NO_MAP') return null;
    if (rest.startsWith('"')) {
      const closingIdx = rest.indexOf('"', 1);
      return closingIdx !== -1 ? rest.slice(1, closingIdx) : null;
    }
    return rest.split(/\s+/)[0];
  }

  getDiffuseColor(): [number, number, number, number] | null {
    const node = this.children?.find((c) => c.name.toLowerCase().startsWith('kdcolor'));
    if (node) {
      const parts = node.name.split(/\s+/);
      if (parts.length >= 5) {
        return [
          parseFloat(parts[1]),
          parseFloat(parts[2]),
          parseFloat(parts[3]),
          parseFloat(parts[4]),
        ];
      }
    }
    return null;
  }

  private setOrAddProperty(prefix: string, line: string): PoserNode {
    const lower = prefix.toLowerCase();
    const existing = this.children.find((c) => {
      const cLower = c.name.toLowerCase();
      return cLower === lower || cLower.startsWith(lower + ' ');
    });
    if (existing) {
      existing.name = line;
      return existing;
    }
    return this.addPropertyNode(line);
  }

  public addPropertyNode(text: string): PoserNode {
    const node = new PoserNode(this, text);
    node.hasChildrenBlock = false;
    this.children.push(node);
    return node;
  }
}

