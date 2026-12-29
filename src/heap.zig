const std = @import("std");
const Allocator = std.mem.Allocator;
const Alignment = std.mem.Alignment;

const c = @import("root.zig").c;
const zend = @import("zend.zig");

/// Allocate request memory using PHP's emalloc and its native OOM policy;
/// use php_allocator when a Zig OutOfMemory error is required.
pub inline fn emalloc(size: usize) ?*anyopaque {
    return emallocAt(size, @returnAddress());
}

/// Resize request memory, preserving its contents. A null pointer allocates.
/// Uses PHP's native OOM policy. Prefer php_allocator for fallible resizing.
pub inline fn erealloc(memory: ?*anyopaque, size: usize) ?*anyopaque {
    return ereallocAt(memory, size, @returnAddress());
}

/// Free request memory allocated by PHP's memory manager.
pub inline fn efree(memory: *anyopaque) void {
    efreeAt(memory, @returnAddress());
}

fn emallocAt(size: usize, address: usize) ?*anyopaque {
    if (comptime c.ZEND_DEBUG == 1) {
        const src = DebugSourceLocation.resolve(address);
        return c._emalloc(size, src.file.ptr, @intCast(src.line), null, 0);
    }
    return c.emalloc(size);
}

fn ereallocAt(memory: ?*anyopaque, size: usize, address: usize) ?*anyopaque {
    if (comptime c.ZEND_DEBUG == 1) {
        const src = DebugSourceLocation.resolve(address);
        return c._erealloc(memory, size, src.file.ptr, @intCast(src.line), null, 0);
    }
    return c.erealloc(memory, size);
}

fn femallocAt(size: usize, address: usize) ?*anyopaque {
    if (comptime @hasDecl(c, "_femalloc")) {
        if (comptime c.ZEND_DEBUG == 1) {
            const src = DebugSourceLocation.resolve(address);
            return c._femalloc(size, src.file.ptr, @intCast(src.line), null, 0);
        }
        return c._femalloc(size);
    }
    return zend.bailout.run(emallocAt, .{ size, address }) catch null;
}

fn fereallocAt(memory: ?*anyopaque, size: usize, address: usize) ?*anyopaque {
    if (comptime @hasDecl(c, "_ferealloc")) {
        if (comptime c.ZEND_DEBUG == 1) {
            const src = DebugSourceLocation.resolve(address);
            return c._ferealloc(memory, size, src.file.ptr, @intCast(src.line), null, 0);
        }
        return c._ferealloc(memory, size);
    }
    return zend.bailout.run(ereallocAt, .{ memory, size, address }) catch null;
}

fn efreeAt(memory: *anyopaque, address: usize) void {
    if (comptime c.ZEND_DEBUG == 1) {
        const src = DebugSourceLocation.resolve(address);
        c._efree(memory, src.file.ptr, @intCast(src.line), null, 0);
    } else {
        c.efree(memory);
    }
}

/// A wrapper around the PHP Memory Manager API which supports the full `Allocator` interface.
/// Alignments above PHP's `ZEND_MM_ALIGNMENT` are served by over-allocating.
///
/// This allocator delegates all memory operations to PHP's internal memory manager (`emalloc`,
/// `erealloc`, `efree`), ensuring that allocations are tracked and managed within the PHP
/// request lifecycle.
///
/// In debug mode (ZEND_DEBUG=1), the allocator resolves the caller's return address to a
/// multi-frame source location trace using DWARF debug info, so PHP's leak reports point to
/// the actual allocation site rather than this file.
///
/// Uses PHP's fallible allocation API when available, or catches the immediate
/// Zend bailout on older PHP versions. Both report failure through Zig's allocator
/// `null` path, surfaced as `error.OutOfMemory` by `std.mem.Allocator`.
/// PHP has queued or raised a fatal error by then, so propagate OutOfMemory instead
/// of recovering; phpz handlers deliver the fatal error after Zig cleanup runs.
///
/// Memory is request-scoped: never keep it past request shutdown or hand it to
/// threads that PHP does not manage.
pub const php_allocator: Allocator = .{
    .ptr = undefined,
    .vtable = &php_allocator_impl.vtable,
};

const php_allocator_impl = struct {
    comptime {
        if (!@hasDecl(c, "emalloc")) {
            @compileError("Missing emalloc declaration. Please '#include \"Zend/zend_API.h\"'");
        }
    }

    const vtable: Allocator.VTable = .{
        .alloc = alloc,
        .resize = resize,
        .remap = remap,
        .free = free,
    };

    const mm_alignment: Alignment = .fromByteUnits(c.ZEND_MM_ALIGNMENT);

    inline fn isOverAligned(alignment: Alignment) bool {
        return alignment.compare(.gt, mm_alignment);
    }

    fn alloc(context: *anyopaque, len: usize, alignment: Alignment, return_address: usize) ?[*]u8 {
        _ = context;
        if (!isOverAligned(alignment)) {
            return @ptrCast(femallocAt(len, return_address));
        }
        // The base pointer is stored in the word just below the aligned address.
        const size = std.math.add(usize, len, alignment.toByteUnits()) catch return null;
        const base: usize = @intFromPtr(femallocAt(size, return_address) orelse return null);
        const aligned = alignment.forward(base + @sizeOf(usize));
        @as(*usize, @ptrFromInt(aligned - @sizeOf(usize))).* = base;
        return @ptrFromInt(aligned);
    }

    fn resize(context: *anyopaque, memory: []u8, alignment: Alignment, new_len: usize, return_address: usize) bool {
        _ = context;
        _ = alignment;
        _ = return_address;
        return new_len <= memory.len;
    }

    fn remap(context: *anyopaque, memory: []u8, alignment: Alignment, new_len: usize, return_address: usize) ?[*]u8 {
        _ = context;
        if (isOverAligned(alignment)) return null;
        return @ptrCast(fereallocAt(memory.ptr, new_len, return_address));
    }

    fn free(context: *anyopaque, memory: []u8, alignment: Alignment, return_address: usize) void {
        _ = context;
        const base: *anyopaque = if (isOverAligned(alignment))
            @ptrFromInt(@as(*const usize, @ptrFromInt(@intFromPtr(memory.ptr) - @sizeOf(usize))).*)
        else
            memory.ptr;
        efreeAt(base, return_address);
    }

    test {
        std.testing.refAllDecls(@This());
    }
};

/// Resolves return addresses to `file:line:column` traces via DWARF debug info.
/// When ZEND_DEBUG != 1, this is `void` and all related code is eliminated at
/// compile time.
///
/// Each frame in the trace is labeled `#N: file:line:column` and separated by
/// newlines. The `line` field carries the first non-stdlib frame's line number,
/// which PHP displays as `(NN)` in leak reports.
const DebugSourceLocation = if (c.ZEND_DEBUG == 1) struct {
    /// Null-terminated trace string, persisted in `storage` arena.
    file: [:0]const u8,
    /// Line number of the first non-stdlib frame (shown as `(NN)` by PHP).
    line: u64,

    /// Sent back when stack capture or DWARF resolution fails.
    const unknown: DebugSourceLocation = .{ .file = "", .line = 0 };

    /// How many stack frames to unwind (configurable via `Phpz.Options`).
    const max_trace_depth = @import("phpz_options").debug_leak_trace_frames;
    /// Stack buffer size for building the formatted trace string.
    const max_trace_buf_len = 2048;

    /// Persistent storage for trace strings. PHP stores the filename pointer
    /// in allocation headers, so it must outlive the allocation.
    var storage: std.heap.ArenaAllocator = .init(std.heap.page_allocator);

    /// Cache: return address → trace. Avoids repeated DWARF resolution
    /// for allocations from the same call site (e.g. inside loops).
    var cache: std.array_hash_map.Auto(usize, DebugSourceLocation) = .empty;

    /// Guards storage, cache and DWARF state, which ZTS request threads share.
    var mutex: std.Io.Mutex = .init;

    /// Captures a stack trace starting from `return_address`. Results are
    /// cached by return address to avoid repeated DWARF resolution.
    fn resolve(return_address: usize) DebugSourceLocation {
        const io = std.Options.debug_io;
        mutex.lockUncancelable(io);
        defer mutex.unlock(io);
        if (cache.get(return_address)) |cached| return cached;
        var addr_buf: [max_trace_depth]usize = undefined;
        const st = std.debug.captureCurrentStackTrace(.{ .first_address = return_address }, &addr_buf);
        if (st.return_addresses.len == 0) return .unknown;

        var buf: [max_trace_buf_len]u8 = undefined;
        var pos: usize = 0;
        const line = writeTrace(&buf, &pos, st.return_addresses);
        if (pos == 0) return .unknown;

        const persisted = storage.allocator().dupeSentinel(u8, buf[0..pos], 0) catch return .unknown;
        const result: DebugSourceLocation = .{ .file = persisted, .line = line };
        cache.put(storage.allocator(), return_address, result) catch {};
        return result;
    }

    /// Resolves each address to a `Symbol` via DWARF and writes formatted
    /// frames into `buf`. Returns the line number of the first non-stdlib
    /// frame (0 if none resolved).
    fn writeTrace(buf: *[max_trace_buf_len]u8, pos: *usize, addresses: []const usize) u64 {
        const di = std.debug.getSelfDebugInfo() catch return 0;
        const io = std.Options.debug_io;

        var first_file: []const u8 = "";
        var first_line: u64 = 0;

        const allocator = std.debug.getDebugInfoAllocator();

        var arena = std.heap.ArenaAllocator.init(allocator);
        defer arena.deinit();

        for (addresses, 0..) |addr, i| {
            defer _ = arena.reset(.retain_capacity);

            var symbols = std.ArrayList(std.debug.Symbol).initCapacity(allocator, 1) catch break;
            defer symbols.deinit(allocator);

            di.getSymbols(io, allocator, arena.allocator(), addr, false, &symbols) catch continue;
            if (symbols.items.len == 0) continue;

            if (symbols.items[0].source_location) |sl| {
                if (first_line == 0 and !isStdLibPath(sl.file_name)) {
                    first_line = sl.line;
                    first_file = allocator.dupe(u8, std.Io.Dir.path.basename(sl.file_name)) catch "";
                }
                const written = std.mem.print(buf[pos.*..], "#{d}: {s}:{d}:{d}\n", .{ i, sl.file_name, sl.line, sl.column }) catch break;
                pos.* += written.len;
            } else {
                const written = std.mem.print(buf[pos.*..], "#{d}: 0x{x}\n", .{ i, addr }) catch break;
                pos.* += written.len;
            }
        }
        if (first_file.len != 0) {
            defer allocator.free(first_file);
            const written = std.mem.print(buf[pos.*..], "> {s}", .{first_file}) catch return first_line;
            pos.* += written.len;
        }
        return first_line;
    }

    /// Returns true if `path` is inside the Zig standard library directory.
    /// Checks for `lib/std/` as consecutive path components (Unix: `/lib/std/`,
    /// Windows: `\lib\std\`).
    fn isStdLibPath(path: []const u8) bool {
        return std.mem.find(u8, path, "/lib/std/") != null or
            std.mem.find(u8, path, "\\lib\\std\\") != null;
    }

    test {
        _ = &resolve;
        _ = &writeTrace;
        _ = &isStdLibPath;
    }
} else void;
