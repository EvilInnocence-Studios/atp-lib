import { PoserNode } from '../core/poser-node.js';
import { PoserReader } from '../core/poser-reader.js';
import {
  Cr2ValidationIssue,
  Cr2ValidationResult,
  validateMaterialBlock,
} from './cr2-validator.js';

export function validatePp2(input: PoserNode | string): Cr2ValidationResult {
  const issues: Cr2ValidationIssue[] = [];

  const addError = (code: string, message: string, path?: string) => {
    issues.push({ code, severity: 'error', message, path });
  };

  let root: PoserNode;
  if (typeof input === 'string') {
    let openBraces = 0;
    let closeBraces = 0;
    for (const rawLine of input.split(/\r?\n/)) {
      const trimmed = rawLine.trim();
      if (trimmed === '{') openBraces++;
      else if (trimmed === '}') closeBraces++;
    }
    if (openBraces !== closeBraces || openBraces === 0) {
      addError(
        'P1.2_UNBALANCED_BRACES',
        `Unbalanced braces in PP2 string: ${openBraces} opening '{' vs ${closeBraces} closing '}'.`,
        'root'
      );
    }
    root = PoserReader.parseString(input);
  } else {
    root = input;
  }

  if (!root.hasChildrenBlock || root.children.length === 0) {
    addError('P1.2_EMPTY_ROOT', 'Root PP2 node has no children block or is empty.', 'root');
    return buildResult(issues);
  }

  const firstChild = root.children[0];
  if (!firstChild || firstChild.name.trim() !== 'version') {
    addError(
      'P2.1_MISSING_VERSION',
      `First child of PP2 root must be 'version', found '${firstChild?.name ?? 'none'}'.`,
      'root/version'
    );
  } else {
    const numChild = firstChild.children.find((c) => /^number\s+\S+/.test(c.name.trim()));
    if (!firstChild.hasChildrenBlock || !numChild) {
      addError(
        'P2.1_INVALID_VERSION_NUMBER',
        `The 'version' block must contain a 'number <ver>' property.`,
        'root/version'
      );
    }
  }

  const pass1Stubs: PoserNode[] = [];
  const pass2Props: PoserNode[] = [];

  for (const c of root.children) {
    const cn = c.name.trim();
    if (cn.startsWith('figureResFile')) {
      addError(
        'P2.2_UNEXPECTED_FIGURERESFILE',
        `Standalone PP2 files should not contain CR2 'figureResFile': '${cn}'.`,
        `root/${cn}`
      );
    } else if (cn === 'figure') {
      addError(
        'P2.2_UNEXPECTED_FIGURE_BLOCK',
        `Standalone PP2 files must not contain a 'figure' block.`,
        'root/figure'
      );
    } else if (cn.startsWith('material ')) {
      addError(
        'P5.6_MATERIAL_AT_ROOT',
        `Material '${cn}' is placed at root level; PP2 materials must reside inside the Pass 2 'prop' block.`,
        `root/${cn}`
      );
    } else if (cn.startsWith('prop ')) {
      const isStub =
        c.children.some((sc) => {
          const st = sc.name.trim();
          return st.startsWith('storageOffset ') || st.startsWith('objFileGeom ');
        }) && !c.children.some((sc) => sc.name.trim() === 'channels');
      if (isStub) {
        pass1Stubs.push(c);
      } else {
        pass2Props.push(c);
      }
    }
  }

  if (pass1Stubs.length === 0) {
    addError(
      'P2.3_MISSING_PROP_STUBS',
      `Missing Pass 1 'prop' geometry stub(s) with 'storageOffset' and 'objFileGeom'.`,
      'root'
    );
  }
  if (pass2Props.length === 0) {
    addError('P2.5_MISSING_FULL_PROPS', `Missing Pass 2 full 'prop' definition(s).`, 'root');
  }

  const stubNames: string[] = [];
  for (const stub of pass1Stubs) {
    const header = stub.name.trim();
    const propId = header.replace(/^prop\s+/, '').trim();
    stubNames.push(header);
    if (/\s/.test(propId)) {
      addError(
        'P1.3_WHITESPACE_IN_PROP_NAME',
        `Prop stub '${header}' contains whitespace in internal prop id '${propId}'.`,
        `root/${header}`
      );
    }
    if (!stub.children.some((c) => c.name.trim().startsWith('objFileGeom '))) {
      addError(
        'P3.1_MISSING_OBJFILEGEOM',
        `Pass 1 prop stub '${header}' is missing 'objFileGeom'.`,
        `root/${header}`
      );
    }
  }

  const fullNames: string[] = [];
  for (const prop of pass2Props) {
    const header = prop.name.trim();
    const propId = header.replace(/^prop\s+/, '').trim();
    fullNames.push(header);
    const propPath = `root/${header}`;

    if (/\s/.test(propId)) {
      addError(
        'P1.3_WHITESPACE_IN_PROP_NAME',
        `Prop '${header}' contains whitespace in internal prop id '${propId}'.`,
        propPath
      );
    }

    const hasName = prop.children.some((c) => /^name\s+.+/.test(c.name.trim()));
    const hasOnOff = prop.children.some((c) => c.name.trim() === 'on' || c.name.trim() === 'off');
    const hasParent = prop.children.some((c) => {
      const t = c.name.trim();
      return t.startsWith('parent ') || t.startsWith('smartparent ');
    });
    if (!hasName || !hasOnOff || !hasParent) {
      addError(
        'P3.4_MISSING_PROP_HEADER_PROPS',
        `Prop '${header}' is missing required header attributes ('name', 'on'/'off', 'parent'/'smartparent').`,
        propPath
      );
    }

    const channelsNode = prop.children.find((c) => c.name.trim() === 'channels');
    if (!channelsNode || !channelsNode.hasChildrenBlock) {
      addError('P3.5_MISSING_CHANNELS', `Prop '${header}' is missing 'channels' block.`, propPath);
    } else {
      validatePropChannels(channelsNode, propId, propPath, addError);
    }

    const hasOrigin = prop.children.some((c) => c.name.trim().startsWith('origin '));
    const hasEndPoint = prop.children.some((c) => c.name.trim().startsWith('endPoint '));
    const hasOrientation = prop.children.some((c) => c.name.trim().startsWith('orientation '));
    if (!hasOrigin || !hasEndPoint || !hasOrientation) {
      addError(
        'P3.6_MISSING_SPATIAL_VECTORS',
        `Prop '${header}' is missing 'origin', 'endPoint', or 'orientation'.`,
        propPath
      );
    }

    const materials = prop.children.filter((c) => c.name.trim().startsWith('material '));
    if (materials.length === 0) {
      addError(
        'P5.6_MISSING_MATERIALS_IN_PROP',
        `Prop '${header}' contains no 'material' blocks.`,
        propPath
      );
    } else {
      for (const mat of materials) {
        validateMaterialBlock(mat, `${propPath}/${mat.name.trim()}`, addError);
      }
    }
  }

  if (
    pass1Stubs.length > 0 &&
    pass2Props.length > 0 &&
    (stubNames.length !== fullNames.length || !stubNames.every((n, i) => n === fullNames[i]))
  ) {
    addError(
      'P2.5_STUB_PROP_MISMATCH',
      `Pass 1 prop stubs (${stubNames.length}) do not match Pass 2 full props (${fullNames.length}) in count or order.`,
      'root'
    );
  }

  const docNode = root.children.find((c) => c.name.trim() === 'doc');
  if (!docNode || !docNode.hasChildrenBlock) {
    addError(
      'P2.7_MISSING_DOC_BLOCK',
      `PP2 root block must contain a 'doc { addActor <propId> }' block.`,
      'root'
    );
  } else {
    if (!docNode.children.some((c) => c.name.trim().startsWith('addActor '))) {
      addError(
        'P2.7_MISSING_DOC_ADDACTOR',
        `PP2 'doc' block must contain at least one 'addActor <propId>' directive.`,
        'root/doc'
      );
    }
    if (docNode.children.some((c) => c.name.trim() === 'addTree')) {
      addError(
        'P2.7_INVALID_DOC_ADDTREE',
        `PP2 'doc' block contains invalid directive 'addTree'.`,
        'root/doc'
      );
    }
  }

  return buildResult(issues);
}

function validatePropChannels(
  channelsNode: PoserNode,
  propId: string,
  propPath: string,
  addError: (code: string, message: string, path?: string) => void
): void {
  const chPath = `${propPath}/channels`;
  const groupsNode = channelsNode.children.find((c) => c.name.trim() === 'groups');
  if (!groupsNode || !groupsNode.hasChildrenBlock) {
    addError('P4.4_MISSING_GROUPS', `Channels in prop '${propId}' is missing 'groups' block.`, chPath);
  } else if (groupsNode.children.length === 0) {
    addError('P4.4_EMPTY_GROUPS', `The 'groups' block in prop '${propId}' is empty.`, `${chPath}/groups`);
  }

  for (const ch of channelsNode.children) {
    const chHeader = ch.name.trim();
    if (chHeader === 'groups' || chHeader.startsWith('weightMap')) continue;
    const currentPath = `${chPath}/${chHeader}`;
    const keysNode = ch.children.find((c) => c.name.trim() === 'keys');
    if (!keysNode) {
      addError('P4.1_MISSING_KEYS', `Channel '${chHeader}' in prop '${propId}' is missing 'keys' block.`, currentPath);
    } else if (!keysNode.hasChildrenBlock) {
      addError('P4.1_BARE_KEYS_NODE', `Channel '${chHeader}' in prop '${propId}' has bare 'keys' without block.`, `${currentPath}/keys`);
    }
    const hasInterp = ch.children.some((c) => /^interpStyleLocked\s+[01]$/.test(c.name.trim()));
    if (!hasInterp) {
      addError(
        'P4.1_MISSING_INTERP_STYLE_LOCKED',
        `Channel '${chHeader}' in prop '${propId}' is missing 'interpStyleLocked 0'.`,
        currentPath
      );
    }
  }
}

function buildResult(issues: Cr2ValidationIssue[]): Cr2ValidationResult {
  const errors = issues.filter((i) => i.severity === 'error');
  const warnings = issues.filter((i) => i.severity === 'warning');
  return {
    valid: errors.length === 0,
    issues,
    errors,
    warnings,
  };
}
