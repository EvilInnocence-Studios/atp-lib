import { describe, it, expect } from 'vitest';
import * as path from 'node:path';
import * as fs from 'node:fs/promises';
import * as os from 'node:os';
import { Vector3, WavefrontMesh } from 'atp-geometry';
import {
  PoserReader,
  PoserWriter,
  Pp2Builder,
  PoserAssetPipeline,
  validatePp2,
} from '../src/index.js';

describe('Poser PP2 Prop Support', () => {
  it('should parse, validate, and round-trip Candy Vending Machine.pp2', async () => {
    const pp2Path = path.resolve(__dirname, '../../../../!testFixtures/poser/Candy Vending Machine.pp2');
    const content = await fs.readFile(pp2Path, 'utf-8');

    const resStr = validatePp2(content);
    expect(resStr.errors).toEqual([]);
    expect(resStr.valid).toBe(true);

    const ast1 = PoserReader.parseString(content);
    const resNode = validatePp2(ast1);
    expect(resNode.errors).toEqual([]);
    expect(resNode.valid).toBe(true);

    const out1 = PoserWriter.writeToString(ast1);
    const ast2 = PoserReader.parseString(out1);
    const out2 = PoserWriter.writeToString(ast2);
    expect(out1).toBe(out2);
  });

  it('should build, validate, and export paired OBJ + PP2 via Pp2Builder and PoserAssetPipeline', async () => {
    const mesh = new WavefrontMesh();
    const v0 = mesh.addVertex(0, 0, 0);
    const v1 = mesh.addVertex(1, 0, 0);
    const v2 = mesh.addVertex(0, 1, 0);
    mesh.addFace([{ vIndex: v0 }, { vIndex: v1 }, { vIndex: v2 }], 'candy_vend', 'CaseMat');

    const pp2 = new Pp2Builder('Candy Vending Machine')
      .setVersion('9')
      .setOrigin([0, 0, 0])
      .setEndPoint([0, 0.336213, 0])
      .setStorageOffset([0, 0.3487, 0]);
    pp2.addMaterial('CaseMat', [0.62, 0, 0.1]);

    const deltas = new Map<number, Vector3>([[0, new Vector3(0, 0.05, 0)]]);
    pp2.addMorphDelta('Candy Vending Machine', 'OpenDoor', deltas);

    pp2.addProp({
      name: 'CoinSlot',
      parentName: 'Candy_Vending_Machine',
      origin: [0.1, 0.2, 0.1],
    });

    const tempDir = path.join(os.tmpdir(), 'atp_ts_pp2_pipeline_test');
    await fs.rm(tempDir, { recursive: true, force: true });

    const result = await PoserAssetPipeline.exportPropPair(mesh, pp2, {
      runtimeDir: tempDir,
      propName: 'CandyVending',
      geometrySubfolder: 'Appliances',
      propsSubfolder: 'Appliances',
    });

    expect(result.objRelativePoserPath).toBe(':Runtime:Geometries:Appliances:CandyVending.obj');
    const pp2Text = await fs.readFile(result.pp2AbsolutePath, 'utf-8');
    expect(pp2Text).toContain('objFileGeom 0 0 :Runtime:Geometries:Appliances:CandyVending.obj');
    expect(pp2Text).toContain('customMaterial 1');
    expect(pp2Text).toContain('addActor Candy_Vending_Machine');
    expect(pp2Text).toContain('addActor CoinSlot');

    const validation = pp2.validate();
    expect(validation.errors).toEqual([]);
    expect(validation.valid).toBe(true);

    await fs.rm(tempDir, { recursive: true, force: true });
  });

  it('should catch invalid PP2 structure in validatePp2', () => {
    const badPp2 = [
      '{',
      '\tversion',
      '\t{',
      '\t\tnumber 9',
      '\t}',
      '\tfigureResFile ":Runtime:Geometries:bad.obj"',
      '\tmaterial MatAtRoot',
      '\t{',
      '\t\tKdColor 1 1 1 1',
      '\t}',
      '\tfigure',
      '\t{',
      '\t}',
      '}',
    ].join('\r\n');

    const res = validatePp2(badPp2);
    expect(res.valid).toBe(false);
    const codes = new Set(res.errors.map((e) => e.code));
    expect(codes.has('P2.2_UNEXPECTED_FIGURERESFILE')).toBe(true);
    expect(codes.has('P2.2_UNEXPECTED_FIGURE_BLOCK')).toBe(true);
    expect(codes.has('P5.6_MATERIAL_AT_ROOT')).toBe(true);
    expect(codes.has('P2.3_MISSING_PROP_STUBS')).toBe(true);
    expect(codes.has('P2.5_MISSING_FULL_PROPS')).toBe(true);
    expect(codes.has('P2.7_MISSING_DOC_BLOCK')).toBe(true);
  });
});
