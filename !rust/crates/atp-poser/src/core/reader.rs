use std::fs;
use std::path::Path;

use crate::core::poser_tree::{NodeId, PoserTree};
use crate::error::PoserError;

/// Synchronous parser for Poser brace-delimited files (`.cr2`, `.pp2`, `.pz3`).
pub struct PoserReader;

impl PoserReader {
    /// Parses Poser brace-delimited content into a `PoserTree` arena.
    pub fn parse_str(content: &str) -> PoserTree {
        let mut tree = PoserTree::new();
        let root = tree.root();
        let lines: Vec<&str> = content.lines().collect();
        let mut idx = 0;

        fn parse_block(tree: &mut PoserTree, parent: NodeId, lines: &[&str], idx: &mut usize) {
            while *idx < lines.len() {
                let line = lines[*idx].trim();
                *idx += 1;
                if line.is_empty() {
                    continue;
                }

                if line == "{" {
                    if let Some(&last_child) = tree.sub_nodes(parent).last() {
                        tree.set_has_children_block(last_child, true);
                        parse_block(tree, last_child, lines, idx);
                    } else {
                        parse_block(tree, parent, lines, idx);
                    }
                } else if line == "}" {
                    return;
                } else {
                    tree.add_child(parent, line);
                }
            }
        }

        parse_block(&mut tree, root, &lines, &mut idx);
        tree
    }

    /// Loads and parses a Poser file (`.cr2`, `.pp2`, `.pz3`) from disk.
    pub fn load_from_file<P: AsRef<Path>>(file_path: P) -> Result<PoserTree, PoserError> {
        let content = fs::read_to_string(file_path)?;
        Ok(Self::parse_str(&content))
    }
}
