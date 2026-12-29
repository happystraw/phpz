const c = @import("c.zig").c;

/// Write bytes, including embedded NULs, through PHP's output buffers.
/// Returns the input byte count accepted by PHP, before output filters.
/// Requires an active request. Output handlers may run PHP code and leave
/// exceptions pending. Bailouts propagate to the caller's boundary.
/// Available in the next release.
pub fn write(bytes: []const u8) usize {
    return c.php_output_write(bytes.ptr, bytes.len);
}
