use std::collections::HashMap;

use crate::core::{NodeId, PoserTree};

/// Models Poser parameter and dial organization groups (`groupNode` / `parmNode`).
#[derive(Debug, Clone)]
pub struct GroupsNode {
    pub id: NodeId,
    groups: HashMap<String, GroupsNode>,
    group_order: Vec<String>,
    parameters: HashMap<String, NodeId>,
    param_order: Vec<String>,
}

impl GroupsNode {
    pub fn create(tree: &mut PoserTree, parent: NodeId, name: &str) -> Self {
        let id = tree.add_child(parent, name);
        tree.set_has_children_block(id, true);
        Self {
            id,
            groups: HashMap::new(),
            group_order: Vec::new(),
            parameters: HashMap::new(),
            param_order: Vec::new(),
        }
    }

    pub fn from_existing(id: NodeId) -> Self {
        Self {
            id,
            groups: HashMap::new(),
            group_order: Vec::new(),
            parameters: HashMap::new(),
            param_order: Vec::new(),
        }
    }

    pub fn group_mut(
        &mut self,
        tree: &mut PoserTree,
        name: &str,
        create_if_missing: bool,
    ) -> Option<&mut GroupsNode> {
        if self.groups.contains_key(name) {
            return self.groups.get_mut(name);
        }
        if create_if_missing && !name.is_empty() {
            let sub = GroupsNode::create(tree, self.id, &format!("groupNode {name}"));
            tree.add_property(sub.id, "collapsed 1");
            self.group_order.push(name.to_string());
            self.groups.insert(name.to_string(), sub);
            return self.groups.get_mut(name);
        }
        None
    }

    pub fn group(&self, name: &str) -> Option<&GroupsNode> {
        self.groups.get(name)
    }

    pub fn parameter(
        &mut self,
        tree: &mut PoserTree,
        param_name: &str,
        create_if_missing: bool,
    ) -> Option<NodeId> {
        if let Some(&id) = self.parameters.get(param_name) {
            return Some(id);
        }
        if create_if_missing {
            let parm_id = tree.add_property(self.id, &format!("parmNode {param_name}"));
            self.param_order.push(param_name.to_string());
            self.parameters.insert(param_name.to_string(), parm_id);
            return Some(parm_id);
        }
        None
    }

    pub fn has_group(&self, name: &str) -> bool {
        self.groups.contains_key(name)
    }

    pub fn has_parameter(&self, name: &str) -> bool {
        self.parameters.contains_key(name)
    }

    pub fn get_group_names(&self) -> &[String] {
        &self.group_order
    }

    pub fn get_parameter_names(&self) -> &[String] {
        &self.param_order
    }

    pub fn sync_from_children(&mut self, tree: &PoserTree) {
        self.groups.clear();
        self.group_order.clear();
        self.parameters.clear();
        self.param_order.clear();

        let children = tree.sub_nodes(self.id).to_vec();
        for child_id in children {
            let Some(child) = tree.get(child_id) else {
                continue;
            };
            let name = child.name.trim();
            if let Some(rest) = name.strip_prefix("groupNode ") {
                let group_name = rest.trim().to_string();
                let mut sub = GroupsNode::from_existing(child_id);
                sub.sync_from_children(tree);
                self.group_order.push(group_name.clone());
                self.groups.insert(group_name, sub);
            } else if let Some(rest) = name.strip_prefix("parmNode ") {
                let parm_name = rest.trim().to_string();
                self.param_order.push(parm_name.clone());
                self.parameters.insert(parm_name, child_id);
            }
        }
    }
}
