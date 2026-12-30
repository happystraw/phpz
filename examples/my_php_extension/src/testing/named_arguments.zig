const std = @import("std");
const phpz = @import("phpz");
const Zval = phpz.Zval;

/// PHP: checkedNamedArguments(int $name, int $age = 2, mixed ...$args): array
pub fn checkedNamedArguments(ctx: phpz.Ctx) !void {
    const args = try ctx.call.expectArgs(&.{
        .{ .int = .{} },
        .{ .int = .{ .optional = true } },
        .{ .variadic = .{} },
    }, {});
    try args[2].check(.named_only);
    const result = Zval.Array.empty(ctx.retval.ptr());
    result.set(.int, "name", args[0]);
    result.set(.int, "age", args[1] orelse 2);
    try collect(args[2], result);
}

/// PHP: collectArguments(int $name = 1, int $age = 2, mixed ...$args): array
pub fn collectArguments(ctx: phpz.Ctx, name: ?i64, age: ?i64, rest: phpz.Variadic) !void {
    const result = Zval.Array.empty(ctx.retval.ptr());
    result.set(.int, "name", name orelse 1);
    result.set(.int, "age", age orelse 2);
    try collect(rest, result);
}

/// Used by a generic closure and a registered by-reference variadic function.
pub fn collectAll(ctx: phpz.Ctx, rest: phpz.Variadic) !void {
    try collect(rest, Zval.Array.empty(ctx.retval.ptr()));
}

fn collect(rest: phpz.Variadic, result: *Zval.Array) !void {
    var it = rest.iterator();
    while (it.next()) |entry| {
        const value = try entry.expect(.{ .mixed = .{} }, {});
        var copy = Zval.raw.undef;
        Zval.raw.copy(&copy, value.ptr());
        errdefer Zval.raw.release(&copy);
        if (entry.name()) |name| result.set(.mixed, name, &copy) else try result.append(.mixed, &copy);
    }
}

pub fn parsedSum(ctx: phpz.Ctx) !i64 {
    var left: phpz.c.zend_long = 0;
    var right: phpz.c.zend_long = 0;
    try ctx.call.parseArgs("ll", .{ &left, &right });
    return left +| right;
}

pub fn parsedVariadicCount(ctx: phpz.Ctx) !u32 {
    var args: ?*phpz.c.zval = null;
    var count: u32 = 0;
    try ctx.call.parseArgs("*", .{ &args, &count });
    return count;
}

/// PHP: MyPHPExt\Test\invokeTyped(string $type, callable $target, int $value = 42): mixed
pub fn invokeTyped(ctx: phpz.Ctx, kind: []const u8, target: *phpz.zend.Callable, value: ?i64) !void {
    if (std.mem.eql(u8, kind, "int")) return ctx.ret(.int, try target.tryCallAs(i64, .{value orelse 42}));
    if (std.mem.eql(u8, kind, "float")) return ctx.ret(.float, try target.tryCallAs(f64, .{ 42, 0.5, true }));
    if (std.mem.eql(u8, kind, "bool")) return ctx.ret(.bool, try target.tryCallAs(bool, .{}));
    if (std.mem.eql(u8, kind, "void")) return target.tryCallAs(void, .{});
    if (std.mem.eql(u8, kind, "zval")) {
        const result = try target.tryCallAs(*Zval, .{});
        ctx.ret(.mixed, result.ptr());
        return phpz.imports.release(result);
    }
    if (std.mem.eql(u8, kind, "release")) return phpz.imports.release(try target.tryCallAs(*Zval, .{}));
    inline for (.{ i8, i16, i32, i64, isize, u8, u16, u32, u64, usize }) |Int| {
        if (std.mem.eql(u8, kind, @typeName(Int))) {
            const input = std.math.cast(Int, value orelse 42) orelse return error.InvalidTestInput;
            return ctx.ret(.int, @intCast(try target.tryCallAs(Int, .{input})));
        }
    }
    if (std.mem.eql(u8, kind, "f32")) return ctx.ret(.float, try target.tryCallAs(f32, .{@as(f32, 1.5)}));
    if (std.mem.eql(u8, kind, "overflow")) return target.tryCallAs(void, .{ "temporary", @as(u64, std.math.maxInt(u64)) });
    if (std.mem.eql(u8, kind, "nullable")) {
        const result = try target.tryCallAs(?phpz.Nullable(i64), .{ value, .null }) orelse return error.MissingResult;
        return switch (result) {
            .null => ctx.ret(.null, {}),
            .value => |n| ctx.ret(.int, n),
        };
    }
    if (std.mem.eql(u8, kind, "strlen")) return ctx.ret(.int, @intCast(try target.tryCallAs(usize, .{"hello"})));
    if (std.mem.eql(u8, kind, "bytes")) {
        const bytes: ?[]const u8 = if (value == null) null else "a\x00b";
        return ctx.ret(.str, try target.tryCallAs(*phpz.zend.String, .{ kind, bytes }));
    }
    inline for (.{ .str, .array, .object, .resource }) |tag| {
        if (std.mem.eql(u8, kind, @tagName(tag))) {
            const T = Zval.Type(tag);
            const first = try target.tryCallAs(?T, .{}) orelse return ctx.ret(.null, {});
            defer first.release();
            const result = try target.tryCallAs(phpz.Nullable(T), .{first});
            const second = result.asOptional() orelse return ctx.ret(.null, {});
            return ctx.ret(tag, second);
        }
    }
    return error.UnknownCallbackType;
}

/// Exercise named-argument call wrappers with zero or one positional argument.
pub fn invokeArguments(ctx: phpz.Ctx, mode: []const u8, callback: *phpz.zend.Callable, positional: *phpz.zend.Array, named: phpz.Nullable(*phpz.zend.Array), guarded: bool) !void {
    const named_params = named.asOptional();
    switch (positional.len()) {
        0 => try invoke(ctx, mode, callback, .{}, named_params, guarded),
        1 => try invoke(ctx, mode, callback, .{(positional.findIndex(0) orelse return error.InvalidPositionalArguments).*}, named_params, guarded),
        else => return error.TooManyTestArguments,
    }
}

fn invoke(ctx: phpz.Ctx, mode: []const u8, callback: *phpz.zend.Callable, params: anytype, named_params: ?*phpz.zend.Array, guarded: bool) !void {
    if (std.mem.startsWith(u8, mode, "cache")) {
        var cache = try callback.retainCache();
        defer cache.deinit();
        if (std.mem.eql(u8, mode, "cache-cleanup")) {
            defer std.debug.print("Zig cleanup\n", .{});
            const result = if (guarded) cache.tryCall(null, params, named_params) else cache.call(null, params, named_params);
            result catch |err| {
                std.debug.print("Zig error: {s}\n", .{@errorName(err)});
                return err;
            };
            std.debug.print("Zig returned\n", .{});
        } else if (std.mem.eql(u8, mode, "cache-discard")) {
            if (guarded) try cache.tryCall(null, params, named_params) else try cache.call(null, params, named_params);
        } else {
            if (guarded) try cache.tryCall(ctx.retval.ptr(), params, named_params) else try cache.call(ctx.retval.ptr(), params, named_params);
        }
        return;
    }
    const exclusive_cleanup = std.mem.eql(u8, mode, "callable-exclusive-cleanup");
    if (exclusive_cleanup or std.mem.eql(u8, mode, "callable-cleanup")) {
        // Native output also works after bailout has cleared the PHP execute frame.
        defer std.debug.print("Zig cleanup\n", .{});
        const result = if (exclusive_cleanup)
            callback.tryCallAssumeExclusive(null, params, named_params)
        else if (guarded)
            callback.tryCall(null, params, named_params)
        else
            callback.call(null, params, named_params);
        if (exclusive_cleanup) {
            try std.testing.expect(callback.fci.retval == null);
            try std.testing.expect(callback.fci.params == null);
            try std.testing.expectEqual(@as(u32, 0), callback.fci.param_count);
            try std.testing.expect(callback.fci.named_params == null);
        }
        result catch |err| {
            std.debug.print("Zig error: {s}\n", .{@errorName(err)});
            return err;
        };
        std.debug.print("Zig returned\n", .{});
        return;
    }
    if (std.mem.eql(u8, mode, "callable-discard")) {
        if (guarded) {
            try callback.tryCall(null, params, named_params);
            try callback.tryCall(null, params, null);
            try callback.tryCall(ctx.retval.ptr(), params, named_params);
            try callback.tryCall(null, params, null);
        } else {
            try callback.call(null, params, named_params);
            try callback.call(null, params, null);
            try callback.call(ctx.retval.ptr(), params, named_params);
            try callback.call(null, params, null);
        }
        return;
    }
    if (std.mem.eql(u8, mode, "callable")) {
        if (guarded) try callback.tryCall(ctx.retval.ptr(), params, named_params) else try callback.call(ctx.retval.ptr(), params, named_params);
        return;
    }
    const function = phpz.zend.Function.from(callback.fcc.function_handler orelse return error.FunctionNotFound);
    if (std.mem.eql(u8, mode, "function")) {
        if (guarded) try function.tryCall(ctx.retval.ptr(), params, named_params) else try function.call(ctx.retval.ptr(), params, named_params);
    } else if (std.mem.eql(u8, mode, "static")) {
        const scope = phpz.ClassEntry.from(callback.fcc.called_scope orelse return error.ClassNotFound);
        if (guarded) try function.tryCallStatic(scope, ctx.retval.ptr(), params, named_params) else try function.callStatic(scope, ctx.retval.ptr(), params, named_params);
    } else if (std.mem.eql(u8, mode, "class-static")) {
        const scope = phpz.ClassEntry.from(callback.fcc.called_scope orelse return error.ClassNotFound);
        if (guarded) try scope.tryCallStatic(function.name(), ctx.retval.ptr(), params, named_params) else try scope.callStatic(function.name(), ctx.retval.ptr(), params, named_params);
    } else {
        const object = phpz.zend.Object.from(callback.fcc.object orelse return error.ObjectNotFound);
        if (std.mem.eql(u8, mode, "method")) {
            if (guarded) try function.tryCallMethod(object, ctx.retval.ptr(), params, named_params) else try function.callMethod(object, ctx.retval.ptr(), params, named_params);
        } else if (std.mem.eql(u8, mode, "object")) {
            if (guarded) try object.tryCall(function.name(), ctx.retval.ptr(), params, named_params) else try object.call(function.name(), ctx.retval.ptr(), params, named_params);
        } else return error.UnknownCallMode;
    }
}
