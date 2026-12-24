use std::collections::HashSet;

use crate::core::poser_tree::{NodeId, PoserTree};

/// Fluent collection wrapper over `NodeId` handles in a `PoserTree`,
/// mirroring ATC's `ATC::Poser::NodeList`.
#[derive(Debug, Clone, Default, PartialEq, Eq)]
pub struct NodeList {
    nodes: Vec<NodeId>,
    seen: HashSet<NodeId>,
}

impl NodeList {
    pub fn new() -> Self {
        Self::default()
    }

    pub fn from_nodes<I: IntoIterator<Item = NodeId>>(iter: I) -> Self {
        let mut list = Self::new();
        for id in iter {
            list.add(id);
        }
        list
    }

    pub fn len(&self) -> usize {
        self.nodes.len()
    }

    pub fn is_empty(&self) -> bool {
        self.nodes.is_empty()
    }

    pub fn as_slice(&self) -> &[NodeId] {
        &self.nodes
    }

    pub fn first(&self) -> Option<NodeId> {
        self.nodes.first().copied()
    }

    pub fn add(&mut self, id: NodeId) -> &mut Self {
        if self.seen.insert(id) {
            self.nodes.push(id);
        }
        self
    }

    pub fn clear(&mut self) -> &mut Self {
        self.nodes.clear();
        self.seen.clear();
        self
    }

    pub fn clear_sub_nodes(&mut self, tree: &mut PoserTree) -> &mut Self {
        for &id in &self.nodes {
            tree.clear_children(id);
        }
        self
    }

    pub fn remove(&mut self, tree: &mut PoserTree) {
        for &id in &self.nodes {
            if let Some(parent) = tree.get(id).and_then(|n| n.parent) {
                tree.remove_child(parent, id);
            }
        }
        self.clear();
    }

    pub fn delete_sub_node_by_index(&mut self, tree: &mut PoserTree, index: usize) -> &mut Self {
        for &id in &self.nodes {
            tree.delete_sub_node_by_index(id, index);
        }
        self
    }

    pub fn delete_sub_node_by_name(&mut self, tree: &mut PoserTree, name: &str) -> &mut Self {
        for &id in &self.nodes {
            tree.delete_sub_node_by_name(id, name);
        }
        self
    }

    pub fn add_sub_node(&self, tree: &mut PoserTree, name: &str) -> NodeList {
        let mut result = NodeList::new();
        for &id in &self.nodes {
            let created = tree.add_child(id, name);
            result.add(created);
        }
        result
    }

    pub fn sub_node_by_index(&self, tree: &PoserTree, index: usize) -> NodeList {
        let mut result = NodeList::new();
        for &id in &self.nodes {
            if let Some(child) = tree.sub_node_by_index(id, index) {
                result.add(child);
            }
        }
        result
    }

    pub fn sub_node_by_name(&self, tree: &PoserTree, name: &str) -> NodeList {
        let mut result = NodeList::new();
        for &id in &self.nodes {
            if let Some(child) = tree.sub_node_by_name(id, name) {
                result.add(child);
            }
        }
        result
    }

    pub fn sub_nodes(&self, tree: &PoserTree) -> NodeList {
        let mut result = NodeList::new();
        for &id in &self.nodes {
            for &child in tree.sub_nodes(id) {
                result.add(child);
            }
        }
        result
    }

    pub fn find(&self, tree: &PoserTree, name: &str, recursive: bool) -> Option<NodeId> {
        for &id in &self.nodes {
            if let Some(found) = tree.find_child(id, name, recursive) {
                return Some(found);
            }
        }
        None
    }

    pub fn find_all(&self, tree: &PoserTree, name: &str, recursive: bool) -> NodeList {
        let mut result = NodeList::new();
        for &id in &self.nodes {
            for m in tree.find_children(id, name, recursive) {
                result.add(m);
            }
        }
        result
    }
}
