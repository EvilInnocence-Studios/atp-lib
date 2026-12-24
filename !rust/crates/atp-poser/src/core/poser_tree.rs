/// Opaque handle to a node inside a `PoserTree` arena.
#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
pub struct NodeId(pub usize);

/// Data stored for each node in a `PoserTree` arena.
#[derive(Debug, Clone, PartialEq, Eq)]
pub struct PoserNodeData {
    pub name: String,
    pub parent: Option<NodeId>,
    pub children: Vec<NodeId>,
    pub has_children_block: bool,
    pub(crate) removed: bool,
}

impl PoserNodeData {
    pub fn new(parent: Option<NodeId>, name: impl Into<String>, has_children_block: bool) -> Self {
        Self {
            name: name.into(),
            parent,
            children: Vec::new(),
            has_children_block,
            removed: false,
        }
    }
}

/// Arena-backed Poser AST tree.
#[derive(Debug, Clone, PartialEq, Eq)]
pub struct PoserTree {
    nodes: Vec<PoserNodeData>,
    root: NodeId,
}

impl Default for PoserTree {
    fn default() -> Self {
        Self::new()
    }
}

impl PoserTree {
    /// Creates a new `PoserTree` with an empty root node (`has_children_block = true`).
    pub fn new() -> Self {
        let root_data = PoserNodeData::new(None, "", true);
        Self {
            nodes: vec![root_data],
            root: NodeId(0),
        }
    }

    pub fn root(&self) -> NodeId {
        self.root
    }

    pub fn get(&self, id: NodeId) -> Option<&PoserNodeData> {
        self.nodes.get(id.0).filter(|n| !n.removed)
    }

    pub fn get_mut(&mut self, id: NodeId) -> Option<&mut PoserNodeData> {
        self.nodes.get_mut(id.0).filter(|n| !n.removed)
    }

    pub fn depth(&self, id: NodeId) -> usize {
        let mut d = 0;
        let mut curr = self.get(id).and_then(|n| n.parent);
        while let Some(p) = curr {
            d += 1;
            curr = self.get(p).and_then(|n| n.parent);
        }
        d
    }

    pub fn root_of(&self, id: NodeId) -> NodeId {
        let mut curr = id;
        while let Some(parent) = self.get(curr).and_then(|n| n.parent) {
            curr = parent;
        }
        curr
    }

    fn alloc_node(
        &mut self,
        parent: Option<NodeId>,
        name: impl Into<String>,
        has_children_block: bool,
    ) -> NodeId {
        let id = NodeId(self.nodes.len());
        self.nodes
            .push(PoserNodeData::new(parent, name, has_children_block));
        id
    }

    pub fn add_child(&mut self, parent: NodeId, name: &str) -> NodeId {
        let child_id = self.alloc_node(Some(parent), name, false);
        if let Some(p) = self.get_mut(parent) {
            p.children.push(child_id);
            p.has_children_block = true;
        }
        child_id
    }

    pub fn add_child_if_not_exists(&mut self, parent: NodeId, name: &str) -> NodeId {
        if let Some(existing) = self.find_child(parent, name, false) {
            return existing;
        }
        self.add_child(parent, name)
    }

    pub fn add_property(&mut self, parent: NodeId, property_line: &str) -> NodeId {
        let prop_id = self.alloc_node(Some(parent), property_line, false);
        if let Some(p) = self.get_mut(parent) {
            p.children.push(prop_id);
            p.has_children_block = true;
        }
        prop_id
    }

    pub fn set_has_children_block(&mut self, id: NodeId, value: bool) {
        if let Some(n) = self.get_mut(id) {
            n.has_children_block = value;
        }
    }

    pub fn set_name(&mut self, id: NodeId, name: impl Into<String>) {
        if let Some(n) = self.get_mut(id) {
            n.name = name.into();
        }
    }

    pub(crate) fn matches_name(node_name: &str, target: &str) -> bool {
        if node_name == target {
            return true;
        }
        if let Some(rest) = node_name.strip_prefix(target) {
            return rest.starts_with(' ') || rest.starts_with('\t');
        }
        false
    }

    pub fn find_child(&self, parent: NodeId, name: &str, recursive: bool) -> Option<NodeId> {
        let children = self.get(parent)?.children.clone();
        for child_id in children {
            if let Some(child) = self.get(child_id) {
                if Self::matches_name(&child.name, name) {
                    return Some(child_id);
                }
                if recursive
                    && let Some(found) = self.find_child(child_id, name, true) {
                        return Some(found);
                    }
            }
        }
        None
    }

    pub fn find_children(&self, parent: NodeId, name: &str, recursive: bool) -> Vec<NodeId> {
        let mut results = Vec::new();
        let Some(p) = self.get(parent) else {
            return results;
        };
        let children = p.children.clone();
        for child_id in children {
            if let Some(child) = self.get(child_id) {
                if Self::matches_name(&child.name, name) {
                    results.push(child_id);
                }
                if recursive {
                    results.extend(self.find_children(child_id, name, true));
                }
            }
        }
        results
    }

    pub fn remove_child(&mut self, parent: NodeId, child: NodeId) -> bool {
        let Some(p) = self.get_mut(parent) else {
            return false;
        };
        let Some(pos) = p.children.iter().position(|&c| c == child) else {
            return false;
        };
        p.children.remove(pos);
        if p.children.is_empty() {
            p.has_children_block = false;
        }
        if let Some(c) = self.nodes.get_mut(child.0) {
            c.parent = None;
            c.removed = true;
        }
        true
    }

    pub fn sub_nodes(&self, id: NodeId) -> &[NodeId] {
        self.get(id).map(|n| n.children.as_slice()).unwrap_or(&[])
    }

    pub fn sub_node_count(&self, id: NodeId) -> usize {
        self.get(id).map(|n| n.children.len()).unwrap_or(0)
    }

    pub fn sub_node_by_index(&self, id: NodeId, index: usize) -> Option<NodeId> {
        self.get(id).and_then(|n| n.children.get(index).copied())
    }

    pub fn sub_node_by_name(&self, id: NodeId, name: &str) -> Option<NodeId> {
        self.find_child(id, name, false)
    }

    pub fn delete_sub_node_by_index(&mut self, parent: NodeId, index: usize) -> Option<NodeId> {
        let child_id = self.sub_node_by_index(parent, index)?;
        if self.remove_child(parent, child_id) {
            Some(child_id)
        } else {
            None
        }
    }

    pub fn delete_sub_node_by_name(&mut self, parent: NodeId, name: &str) -> Option<NodeId> {
        let found = self.find_child(parent, name, false)?;
        if self.remove_child(parent, found) {
            Some(found)
        } else {
            None
        }
    }

    /// Traverses a hierarchical path separated by `/` or `:` (e.g., `"figure/channels/rotateY"`).
    pub fn find_path(&self, start: NodeId, path_str: &str) -> Option<NodeId> {
        let mut current = start;
        for part in path_str
            .split(['/', ':'])
            .map(str::trim)
            .filter(|p| !p.is_empty())
        {
            current = self.find_child(current, part, false)?;
        }
        Some(current)
    }

    pub fn clear_children(&mut self, id: NodeId) {
        let child_ids = if let Some(n) = self.get_mut(id) {
            let old = std::mem::take(&mut n.children);
            n.has_children_block = false;
            old
        } else {
            return;
        };
        for cid in child_ids {
            if let Some(c) = self.nodes.get_mut(cid.0) {
                c.parent = None;
                c.removed = true;
            }
        }
    }

    pub fn clear(&mut self) {
        self.nodes.clear();
        self.nodes.push(PoserNodeData::new(None, "", true));
        self.root = NodeId(0);
    }
}
