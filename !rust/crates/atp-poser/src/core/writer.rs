use std::fs::File;
use std::io::{BufWriter, Write};
use std::path::Path;

use crate::core::poser_tree::{NodeId, PoserTree};
use crate::error::PoserError;

/// Synchronous serializer for `PoserTree` ASTs using tab indentation and CRLF line breaks.
pub struct PoserWriter;

impl PoserWriter {
    /// Recursively writes a `PoserTree` starting from `node_id` to any `std::io::Write` sink.
    pub fn write_node_to_writer<W: Write>(
        tree: &PoserTree,
        node_id: NodeId,
        writer: &mut W,
        tab_count: usize,
    ) -> Result<(), PoserError> {
        let Some(node) = tree.get(node_id) else {
            return Ok(());
        };

        let tabs = "\t".repeat(tab_count);
        if !node.name.is_empty() {
            write!(writer, "{tabs}{}\r\n", node.name)?;
        }

        if node.has_children_block {
            write!(writer, "{tabs}{{\r\n")?;
            for &child_id in &node.children {
                Self::write_node_to_writer(tree, child_id, writer, tab_count + 1)?;
            }
            write!(writer, "{tabs}}}\r\n")?;
        } else if !node.children.is_empty() {
            for &child_id in &node.children {
                Self::write_node_to_writer(tree, child_id, writer, tab_count + 1)?;
            }
        }

        Ok(())
    }

    /// Serializes a `PoserTree` from its root node into a formatted string.
    pub fn write_to_string(tree: &PoserTree) -> Result<String, PoserError> {
        let mut buf = Vec::new();
        Self::write_node_to_writer(tree, tree.root(), &mut buf, 0)?;
        String::from_utf8(buf).map_err(|e| PoserError::Parse(e.to_string()))
    }

    /// Streams a `PoserTree` directly to disk using a 64KB buffered writer.
    pub fn export_node_stream<P: AsRef<Path>>(
        tree: &PoserTree,
        target_file_path: P,
    ) -> Result<(), PoserError> {
        let file = File::create(target_file_path)?;
        let mut writer = BufWriter::with_capacity(64 * 1024, file);
        Self::write_node_to_writer(tree, tree.root(), &mut writer, 0)?;
        writer.flush()?;
        Ok(())
    }

    /// Alias for `export_node_stream`.
    pub fn export_to_file<P: AsRef<Path>>(
        tree: &PoserTree,
        file_path: P,
    ) -> Result<(), PoserError> {
        Self::export_node_stream(tree, file_path)
    }
}
