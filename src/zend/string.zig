const std = @import("std");
const phpz = @import("../root.zig");
const c = phpz.c;
const globals = phpz.globals;
const assert = std.safety.assert;

pub const String = opaque {
    /// Create an empty string.
    ///
    /// Ownership: borrowed interned singleton.
    pub inline fn empty() *String {
        return @ptrCast(globals.global(.value, *c.zend_string, "zend_empty_string"));
    }

    /// Create a single character string.
    ///
    /// Ownership: borrowed interned singleton.
    pub inline fn char(ch: u8) *String {
        const index: usize = ch;
        return @ptrCast(globals.global(.ptr, [256]*c.zend_string, "zend_one_char_string")[index]);
    }

    /// Create a string from a byte slice.
    ///
    /// Ownership: caller owns one logical reference; call `release()` when done.
    /// Empty and one-byte strings may be interned, but `release()` is still valid.
    pub fn init(str: []const u8, persistent: bool) *String {
        if (str.len == 0) return empty();
        if (str.len == 1) return char(str[0]);
        return @ptrCast(c.zend_string_init(str.ptr, str.len, persistent));
    }

    /// Allocate owned storage with uninitialized bytes and a trailing NUL.
    /// Fill the bytes before use; release() when done.
    pub inline fn alloc(length: usize, persistent: bool) *String {
        const result: *c.zend_string = c.zend_string_alloc(length, persistent);
        result.val()[length] = 0;
        return .from(result);
    }

    /// Create a string from an existing zend_string pointer.
    ///
    /// Ownership: borrowed wrapper; no refcount change. Use `copy()`/`addref()`
    /// if the wrapper must outlive the original owner.
    pub inline fn from(zstr: *c.zend_string) *String {
        return @ptrCast(zstr);
    }

    /// Get the underlying zend_string pointer.
    ///
    /// Ownership: borrowed raw pointer.
    pub inline fn ptr(self: *String) *c.zend_string {
        return @ptrCast(@alignCast(self));
    }

    /// Release one owned string reference.
    pub fn release(self: *String) void {
        c.zend_string_release(self.ptr());
    }

    /// Get string length
    pub inline fn len(self: *String) usize {
        return self.ptr().len;
    }

    /// Get C string pointer (null-terminated).
    ///
    /// Ownership: borrowed raw pointer.
    pub inline fn cstr(self: *String) [*:0]const u8 {
        return @ptrCast(self.ptr().val());
    }

    /// Get string as a null-terminated slice.
    ///
    /// Ownership: borrowed view into this string.
    pub fn slice(self: *String) [:0]const u8 {
        return self.cstr()[0..self.len() :0];
    }

    /// Borrow writable bytes; requires an exclusively owned, non-interned string.
    /// Clears the hash and UTF-8 flag. Preserve the trailing NUL; finish writing
    /// before hashing, sharing or resizing. Use separate() for shared strings.
    pub fn mutableSlice(self: *String) [:0]u8 {
        assert(!self.isInterned() and self.refcount() == 1);
        c.zend_string_forget_hash_val(self.ptr());
        return self.ptr().val()[0..self.len() :0];
    }

    /// Check if string is empty
    pub inline fn isEmpty(self: *String) bool {
        return self.len() == 0;
    }

    /// Copy the string (increment refcount).
    ///
    /// Ownership: caller owns the returned reference; call `release()` when done.
    pub fn copy(self: *String) *String {
        return .from(c.zend_string_copy(self.ptr()));
    }

    /// Copy the bytes, or reuse an interned string. Source is borrowed;
    /// caller owns the result, which may still be interned and read-only.
    pub fn dupe(self: *String, persistent: bool) *String {
        return .from(c.zend_string_dup(self.ptr(), persistent));
    }

    /// Consume one reference and return writable storage with its hash cleared.
    /// Copies interned/shared strings; reuses unique strings. Replace the old
    /// pointer with the result. For non-interned inputs, persistent must match.
    pub fn separate(self: *String, persistent: bool) *String {
        self.assertAllocation(persistent);
        return .from(c.zend_string_separate(self.ptr(), persistent));
    }

    /// Grow to length, leaving added bytes uninitialized and setting a trailing NUL.
    /// Consumes one reference; replace the old pointer with the result.
    /// Allocation rules follow separate(); length must be >= the current length.
    pub fn extend(self: *String, length: usize, persistent: bool) *String {
        self.assertAllocation(persistent);
        assert(length >= self.len());
        const result: *c.zend_string = c.zend_string_extend(self.ptr(), length, persistent);
        result.val()[length] = 0;
        return .from(result);
    }

    /// Shrink to length and set a trailing NUL. Consumes one reference;
    /// replace the old pointer with the result. Allocation rules follow separate();
    /// length must be <= the current length.
    pub fn truncate(self: *String, length: usize, persistent: bool) *String {
        self.assertAllocation(persistent);
        assert(length <= self.len());
        const result: *c.zend_string = c.zend_string_truncate(self.ptr(), length, persistent);
        result.val()[length] = 0;
        return .from(result);
    }

    fn assertAllocation(self: *String, persistent: bool) void {
        assert(self.isInterned() or ((c.GC_FLAGS(self.ptr()) & c.IS_STR_PERSISTENT) != 0) == persistent);
    }

    /// Concatenate two strings.
    ///
    /// Ownership: caller owns the returned string; call `release()` when done.
    pub fn concat(s1: []const u8, s2: []const u8) *String {
        return .from(c.zend_string_concat2(s1.ptr, s1.len, s2.ptr, s2.len));
    }

    /// Concatenate three strings.
    ///
    /// Ownership: caller owns the returned string; call `release()` when done.
    pub fn concat3(s1: []const u8, s2: []const u8, s3: []const u8) *String {
        return .from(c.zend_string_concat3(
            s1.ptr,
            s1.len,
            s2.ptr,
            s2.len,
            s3.ptr,
            s3.len,
        ));
    }

    /// Convert to lowercase.
    ///
    /// Ownership: caller owns the returned string; call `release()` when done.
    pub fn toLower(self: *String) *String {
        return .from(c.zend_string_tolower_ex(self.ptr(), false));
    }

    /// Convert to uppercase.
    ///
    /// Ownership: caller owns the returned string; call `release()` when done.
    pub fn toUpper(self: *String) *String {
        return .from(c.zend_string_toupper_ex(self.ptr(), false));
    }

    /// Lowercase ASCII letters using SIMD on supported targets. Other bytes are unchanged.
    /// Ownership: caller owns one reference, possibly to the original string.
    pub fn toLowerFast(self: *String) *String {
        return self.convertCaseFast(.lower);
    }

    /// Uppercase ASCII letters using SIMD on supported targets. Other bytes are unchanged.
    /// Ownership: caller owns one reference, possibly to the original string.
    pub fn toUpperFast(self: *String) *String {
        return self.convertCaseFast(.upper);
    }

    const Case = enum { lower, upper };
    // Use at most 32 bytes per block even on targets with wider vectors.
    const case_width = @min(std.simd.suggestVectorLength(u8) orelse 1, 32);
    const CaseBlock = @Vector(case_width, u8);

    inline fn caseMatches(block: CaseBlock, comptime mode: Case) @Vector(case_width, bool) {
        const first: CaseBlock = @splat(if (mode == .upper) 'a' else 'A');
        return block -% first < @as(CaseBlock, @splat(26));
    }

    inline fn convertBlock(block: CaseBlock, comptime mode: Case) CaseBlock {
        return block ^ @select(u8, caseMatches(block, mode), @as(CaseBlock, @splat(0x20)), @as(CaseBlock, @splat(0)));
    }

    inline fn convertCaseFast(self: *String, comptime mode: Case) *String {
        if (case_width < 16 or self.len() < case_width) {
            return if (mode == .upper) self.toUpper() else self.toLower();
        }

        return self.convertCaseSimd(mode);
    }

    fn convertCaseSimd(self: *String, comptime mode: Case) *String {
        // Wait for a match before allocating. The last full block can overlap
        // the preceding one because the source is immutable and separate.
        const input = self.slice();
        const last = input.len - case_width;
        var i: usize = 0;
        while (!@reduce(.Or, caseMatches(input[i..][0..case_width].*, mode))) {
            if (i == last) return self.copy();
            i = @min(i + case_width, last);
        }

        const result = String.alloc(input.len, false);
        const output = result.mutableSlice();
        if (i != 0) @memcpy(output[0..i], input[0..i]);
        while (i < last) : (i += case_width) {
            output[i..][0..case_width].* = convertBlock(input[i..][0..case_width].*, mode);
        }
        output[last..][0..case_width].* = convertBlock(input[last..][0..case_width].*, mode);
        return result;
    }

    /// Compare string to a string literal
    pub fn equals(self: *String, other: []const u8) bool {
        return c.zend_string_equals_cstr(self.ptr(), other.ptr, other.len);
    }

    /// Compare string to another string
    pub fn equalsString(self: *String, other: *String) bool {
        return c.zend_string_equals(self.ptr(), other.ptr());
    }

    /// Get the cached string hash, calculating it only when absent.
    pub fn hash(self: *String) u64 {
        return c.zend_string_hash_val(self.ptr());
    }

    /// Check if string starts with a prefix
    pub fn startsWith(self: *String, prefix: []const u8) bool {
        return c.zend_string_starts_with_cstr(self.ptr(), prefix.ptr, prefix.len);
    }

    /// Check if string starts with another string
    pub fn startsWithString(self: *String, prefix: *String) bool {
        return c.zend_string_starts_with(self.ptr(), prefix.ptr());
    }

    /// Get the logical refcount (one for interned strings).
    pub inline fn refcount(self: *String) u32 {
        return c.zend_string_refcount(self.ptr());
    }

    /// Increment refcount.
    ///
    /// Ownership: caller owns the added reference and must release/delref it.
    pub fn addref(self: *String) void {
        _ = c.zend_string_addref(self.ptr());
    }

    /// Decrement refcount without freeing; a no-op for interned strings.
    pub fn delref(self: *String) void {
        _ = c.zend_string_delref(self.ptr());
    }

    /// Check if string is interned
    pub inline fn isInterned(self: *String) bool {
        const result = c.ZSTR_IS_INTERNED(self.ptr());
        return if (@TypeOf(result) == bool) result else result != 0;
    }
};

test {
    std.testing.refAllDecls(String);
}
