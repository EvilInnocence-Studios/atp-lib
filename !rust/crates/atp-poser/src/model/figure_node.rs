use crate::core::{NodeId, PoserTree};
use crate::model::material_node::MaterialNode;

/// A parent-child or weld link inside a `figure` block.
#[derive(Debug, Clone, PartialEq, Eq)]
pub struct BoneLink {
    pub child: String,
    pub parent: String,
}

/// Typed handle to a Poser `figure` block.
#[derive(Debug, Clone)]
pub struct FigureNode {
    pub id: NodeId,
    pub figure_name: String,
    pub file_number: usize,
    materials: Vec<MaterialNode>,
}

impl FigureNode {
    pub fn create(
        tree: &mut PoserTree,
        parent: NodeId,
        figure_name: &str,
        file_number: usize,
    ) -> Self {
        let id = tree.add_child(parent, "figure");
        tree.set_has_children_block(id, true);

        tree.add_property(id, &format!("name {figure_name}"));
        tree.add_property(id, &format!("root BODY:{file_number}"));
        tree.add_property(id, &format!("defaultPick BODY:{file_number}"));
        tree.add_property(id, "displayOn 1");
        tree.add_property(id, "allowsBending 1");
        tree.add_property(id, "figureType 1318");
        tree.add_property(id, "origFigureType 1318");
        tree.add_property(id, "canonType 8");
        tree.add_property(id, "conforming 0");

        let preview_mat = MaterialNode::create(tree, id, "Preview");

        tree.add_property(id, "displayMode USEPARENT");
        tree.add_property(id, "locked 0");

        Self {
            id,
            figure_name: figure_name.to_string(),
            file_number,
            materials: vec![preview_mat],
        }
    }

    fn sanitize_ref(&self, bone_ref: &str) -> String {
        let trimmed = bone_ref.trim();
        if let Some((base, suffix)) = trimmed.rsplit_once(':') {
            let clean_base = base.split_whitespace().collect::<Vec<_>>().join("_");
            format!("{clean_base}:{}", suffix.trim())
        } else {
            let clean_base = trimmed.split_whitespace().collect::<Vec<_>>().join("_");
            format!("{clean_base}:{}", self.file_number)
        }
    }

    pub fn add_child_node(&self, tree: &mut PoserTree, child_bone: &str, parent_bone: &str) {
        let child_name = self.sanitize_ref(child_bone);
        let parent_name = self.sanitize_ref(parent_bone);

        if self
            .get_children_links(tree)
            .iter()
            .any(|l| l.child == child_name && l.parent == parent_name)
        {
            return;
        }

        let add_child_id = tree.add_property(self.id, &format!("addChild {child_name}"));
        let parent_id = tree.add_property(self.id, &parent_name);

        if let Some(fig) = tree.get_mut(self.id) {
            // Remove newly appended two items and insert before `defaultPick ` if present
            let len = fig.children.len();
            fig.children.truncate(len - 2);
            if let Some(pos) = fig.children.iter().position(|&cid| {
                // We can't borrow `tree` immutably while `fig` is mutably borrowed; handled below
                let _ = cid;
                false
            }) {
                let _ = pos;
            }
            fig.children.push(add_child_id);
            fig.children.push(parent_id);
        }

        // Reorder before `defaultPick ` if present
        let insert_pos = tree.sub_nodes(self.id).iter().position(|&cid| {
            tree.get(cid)
                .is_some_and(|n| n.name.starts_with("defaultPick "))
        });
        if let Some(pos) = insert_pos
            && let Some(fig) = tree.get_mut(self.id) {
                let len = fig.children.len();
                let a = fig.children.remove(len - 2);
                let b = fig.children.remove(len - 2);
                fig.children.insert(pos, a);
                fig.children.insert(pos + 1, b);
            }
    }

    pub fn add_weld_node(&self, tree: &mut PoserTree, child_bone: &str, parent_bone: &str) {
        let child_name = self.sanitize_ref(child_bone);
        let parent_name = self.sanitize_ref(parent_bone);

        if self
            .get_weld_links(tree)
            .iter()
            .any(|l| l.child == child_name && l.parent == parent_name)
        {
            return;
        }

        let weld_id = tree.add_property(self.id, &format!("weld {child_name}"));
        let parent_id = tree.add_property(self.id, &parent_name);

        let insert_pos = tree.sub_nodes(self.id).iter().position(|&cid| {
            tree.get(cid)
                .is_some_and(|n| n.name.starts_with("allowsBending "))
        });
        if let Some(pos) = insert_pos
            && let Some(fig) = tree.get_mut(self.id) {
                let len = fig.children.len();
                let _ = (weld_id, parent_id);
                let a = fig.children.remove(len - 2);
                let b = fig.children.remove(len - 2);
                fig.children.insert(pos, a);
                fig.children.insert(pos + 1, b);
            }
    }

    pub fn add_material(&mut self, tree: &mut PoserTree, material_name: &str) -> usize {
        if let Some(idx) = self
            .materials
            .iter()
            .position(|m| m.material_name == material_name)
        {
            return idx;
        }

        let mat = MaterialNode::create(tree, self.id, material_name);
        let insert_pos = tree.sub_nodes(self.id).iter().position(|&cid| {
            tree.get(cid)
                .is_some_and(|n| n.name.starts_with("displayMode "))
        });
        if let Some(pos) = insert_pos
            && let Some(fig) = tree.get_mut(self.id) {
                let last = fig.children.pop().expect("just added");
                fig.children.insert(pos, last);
            }
        self.materials.push(mat);
        self.materials.len() - 1
    }

    pub fn get_material(&self, material_name: &str) -> Option<&MaterialNode> {
        self.materials
            .iter()
            .find(|m| m.material_name == material_name)
    }

    pub fn get_material_mut(&mut self, material_name: &str) -> Option<&mut MaterialNode> {
        self.materials
            .iter_mut()
            .find(|m| m.material_name == material_name)
    }

    pub fn get_materials(&self) -> &[MaterialNode] {
        &self.materials
    }

    pub fn get_children_links(&self, tree: &PoserTree) -> Vec<BoneLink> {
        let mut links = Vec::new();
        let children = tree.sub_nodes(self.id);
        let mut i = 0;
        while i < children.len() {
            if let Some(node) = tree.get(children[i]) {
                let line = node.name.trim();
                if line.starts_with("addChildNodes ") {
                    let parts: Vec<&str> = line.split_whitespace().collect();
                    if parts.len() >= 3 {
                        links.push(BoneLink {
                            child: parts[1].to_string(),
                            parent: parts[2].to_string(),
                        });
                    }
                } else if let Some(rest) = line.strip_prefix("addChild ") {
                    let child_ref = rest.trim().to_string();
                    let next_line = children
                        .get(i + 1)
                        .and_then(|&nid| tree.get(nid))
                        .map(|n| n.name.trim())
                        .unwrap_or("");
                    if !next_line.is_empty() && next_line.contains(':') {
                        links.push(BoneLink {
                            child: child_ref,
                            parent: next_line.to_string(),
                        });
                        i += 1;
                    }
                }
            }
            i += 1;
        }
        links
    }

    pub fn get_weld_links(&self, tree: &PoserTree) -> Vec<BoneLink> {
        let mut links = Vec::new();
        let children = tree.sub_nodes(self.id);
        let mut i = 0;
        while i < children.len() {
            if let Some(node) = tree.get(children[i]) {
                let line = node.name.trim();
                if line.starts_with("weldNodes ") {
                    let parts: Vec<&str> = line.split_whitespace().collect();
                    if parts.len() >= 3 {
                        links.push(BoneLink {
                            child: parts[1].to_string(),
                            parent: parts[2].to_string(),
                        });
                    }
                } else if let Some(rest) = line.strip_prefix("weld ") {
                    let child_ref = rest.trim().to_string();
                    let next_line = children
                        .get(i + 1)
                        .and_then(|&nid| tree.get(nid))
                        .map(|n| n.name.trim())
                        .unwrap_or("");
                    if !next_line.is_empty() && next_line.contains(':') {
                        links.push(BoneLink {
                            child: child_ref,
                            parent: next_line.to_string(),
                        });
                        i += 1;
                    }
                }
            }
            i += 1;
        }
        links
    }
}
