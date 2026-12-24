use std::path::PathBuf;

/// Resolves Poser `:Runtime:...` colon-separated paths and OS filesystem paths.
pub struct PoserPathResolver;

impl PoserPathResolver {
    /// Checks if a path contains a Poser `Runtime` folder.
    pub fn in_runtime(file_path: &str) -> bool {
        let normalized = file_path.replace('\\', "/");
        let lower = normalized.to_ascii_lowercase();
        lower.contains("/runtime/")
            || lower.contains(":runtime:")
            || lower.contains(":runtime/")
            || lower.contains("/runtime:")
            || lower.starts_with(":runtime:")
    }

    /// Extracts the root path leading up to (and including) the `Runtime` folder.
    pub fn get_runtime_root(file_path: &str) -> String {
        let normalized = file_path.replace('\\', "/");
        let lower = normalized.to_ascii_lowercase();
        if let Some(idx) = lower.find("/runtime") {
            normalized[..idx + 8].to_string()
        } else {
            String::new()
        }
    }

    /// Converts an absolute path to a Poser colon-separated relative path:
    /// e.g. `"C:/Poser/Runtime/Geometries/Hair/MyHair.obj"` -> `":Runtime:Geometries:Hair:MyHair.obj"`.
    pub fn to_poser_relative_path(full_path: &str) -> String {
        let normalized = full_path.replace('\\', "/");
        let lower = normalized.to_ascii_lowercase();
        if let Some(idx) = lower.find("/runtime") {
            let sub = &normalized[idx + 1..];
            format!(":{}", sub.replace('/', ":"))
        } else {
            normalized
        }
    }

    /// Converts a Poser colon-separated relative path to an absolute path on disk.
    pub fn to_disk_path(poser_relative_path: &str, runtime_root: &str) -> PathBuf {
        let clean = poser_relative_path
            .strip_prefix(':')
            .unwrap_or(poser_relative_path);
        let mut path = PathBuf::from(runtime_root);
        for part in clean.split(':') {
            if !part.is_empty() {
                path.push(part);
            }
        }
        path
    }
}
