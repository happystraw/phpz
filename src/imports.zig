const calls = @import("zend/calls.zig");

/// Releases owned results, including copied slices, *Zval storage and Mixed payloads.
pub const release = calls.release;
