const std = @import("std");
const target = @import("builtin").target;

pub const fn_cc: std.lang.CallingConvention = if (target.os.tag == .windows and target.abi == .msvc)
    switch (target.cpu.arch) {
        .x86_64 => .{ .x86_64_vectorcall = .{} },
        .x86 => .{ .x86_vectorcall = .{} },
        else => .c,
    }
else
    .c;

pub const use_dll_import = target.os.tag == .windows and target.abi == .msvc and @import("phpz_options").shared;
