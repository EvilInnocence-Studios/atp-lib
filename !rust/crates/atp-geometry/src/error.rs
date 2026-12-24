use std::fmt;
use std::io;

/// Errors returned by `atp-geometry` operations.
#[derive(Debug)]
pub enum GeometryError {
    Io(io::Error),
    Parse(String),
}

impl fmt::Display for GeometryError {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        match self {
            GeometryError::Io(err) => write!(f, "I/O error: {err}"),
            GeometryError::Parse(msg) => write!(f, "Parse error: {msg}"),
        }
    }
}

impl std::error::Error for GeometryError {
    fn source(&self) -> Option<&(dyn std::error::Error + 'static)> {
        match self {
            GeometryError::Io(err) => Some(err),
            GeometryError::Parse(_) => None,
        }
    }
}

impl From<io::Error> for GeometryError {
    fn from(err: io::Error) -> Self {
        GeometryError::Io(err)
    }
}
