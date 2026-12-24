use std::fmt;
use std::io;

use atp_geometry::GeometryError;

/// Errors returned by `atp-poser` operations.
#[derive(Debug)]
pub enum PoserError {
    Io(io::Error),
    Geometry(GeometryError),
    Parse(String),
    Validation(String),
}

impl fmt::Display for PoserError {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        match self {
            PoserError::Io(err) => write!(f, "I/O error: {err}"),
            PoserError::Geometry(err) => write!(f, "Geometry error: {err}"),
            PoserError::Parse(msg) => write!(f, "Parse error: {msg}"),
            PoserError::Validation(msg) => write!(f, "Validation error: {msg}"),
        }
    }
}

impl std::error::Error for PoserError {
    fn source(&self) -> Option<&(dyn std::error::Error + 'static)> {
        match self {
            PoserError::Io(err) => Some(err),
            PoserError::Geometry(err) => Some(err),
            PoserError::Parse(_) | PoserError::Validation(_) => None,
        }
    }
}

impl From<io::Error> for PoserError {
    fn from(err: io::Error) -> Self {
        PoserError::Io(err)
    }
}

impl From<GeometryError> for PoserError {
    fn from(err: GeometryError) -> Self {
        PoserError::Geometry(err)
    }
}
