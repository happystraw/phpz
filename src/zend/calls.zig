const std = @import("std");

const argument = @import("../argument.zig");
const Variadic = argument.Variadic;
const allocator = @import("../heap.zig").php_allocator;
const exception = @import("../exception.zig");
const stub = @import("../stub.zig");
const c = @import("../root.zig").c;
const Zval = @import("../zval.zig").Zval;
const Stream = @import("../stream.zig").Stream;
const Callable = @import("callable.zig").Callable;
const Function = @import("function.zig").Function;
const Object = @import("object.zig").Object;
const String = @import("string.zig").String;
const Reference = @import("reference.zig").Reference;
const ClassEntry = @import("class_entry.zig").ClassEntry;
const bailout = @import("bailout.zig");

pub const PackError = bailout.Error || Zval.Error || error{ ArgumentOutOfRange, OutOfMemory };
pub const DecodeError = Zval.Error || error{ ReturnValueOutOfRange, OutOfMemory };

pub const CallArgs = struct {
    values: Function.Params,

    fn isBuffer(comptime T: type) bool {
        if (T == Function.Params) return true;
        if (@typeInfo(T) != .pointer) return false;
        const pointer = @typeInfo(T).pointer;
        return pointer.size == .one and !pointer.attrs.@"const" and @typeInfo(pointer.child) == .array and
            @typeInfo(pointer.child).array.child == c.zval;
    }

    pub fn Buffer(comptime Args: type) type {
        if (isBuffer(Args)) return [0]c.zval;
        const info = @typeInfo(Args);
        if (!(info == .@"struct" and info.@"struct".is_tuple))
            @compileError("expected a tuple of zvals or a mutable []c.zval");
        return [info.@"struct".field_types.len]c.zval;
    }

    pub inline fn init(args: anytype, buffer: *Buffer(@TypeOf(args))) CallArgs {
        if (comptime isBuffer(@TypeOf(args))) return .{ .values = args };
        @setEvalBranchQuota(comptime stub.declarationQuota(args.len));
        inline for (args, 0..) |arg, i| buffer[i] = arg;
        return .{ .values = buffer };
    }

    pub inline fn ptr(self: CallArgs) ?[*]c.zval {
        return if (self.values.len == 0) null else self.values.ptr;
    }
};

// The returned Variadic borrows the packed values until deinit.
fn PackedArgs(comptime Args: type) type {
    const info = @typeInfo(Args);
    if (!(info == .@"struct" and info.@"struct".is_tuple))
        @compileError("expected a tuple of positional arguments, e.g. .{} or .{42, true}");
    const fields = info.@"struct".field_types;
    const variadic = fields.len > 0 and fields[fields.len - 1] == Variadic;
    const n = fields.len - @intFromBool(variadic);
    const can_join = variadic and n != 0;

    // Each argument keeps its index. Only temporary strings take up space.
    const Strings = blk: {
        @setEvalBranchQuota(stub.declarationQuota(n));
        var types: [n]type = @splat(void);
        for (fields[0..n], 0..) |T, i| {
            if (T == Variadic) @compileError("phpz.Variadic must be the last argument");
            const Base = argument.typeInfo(T).base;
            if (isBytes(Base) or (argument.mixedKinds(Base) != null and @hasField(Base, "string")))
                types[i] = ?*String;
        }
        break :blk @Tuple(&types);
    };

    return struct {
        fixed: [n]c.zval = undefined,
        strings: Strings = std.mem.zeroes(Strings),
        joined: if (can_join) ?[]c.zval else void = if (can_join) null else {},

        const Self = @This();

        fn pack(self: *Self, args: Args) PackError!Variadic {
            @setEvalBranchQuota(comptime stub.declarationQuota(n));
            const tail = if (variadic) args[n] else Variadic.init(&.{}, null, 0);
            if (tail.positional.len > std.math.maxInt(u32) - n) return error.ArgumentOutOfRange;
            if (n == 0) return tail;

            // Zend expects one contiguous slice of positional arguments.
            var values: []c.zval = &self.fixed;
            if (can_join and tail.positional.len != 0) {
                values = try allocator.alloc(c.zval, n + tail.positional.len);
                self.joined = values;
                @memcpy(values[n..], tail.positional);
            }

            var len: usize = 0;
            inline for (0..n) |i| {
                values[i] = try packArgument(args[i], &self.strings[i]);
                if (!Zval.raw.is(&values[i], .undef)) len = i + 1;
            }
            // Trim trailing omissions only. Zend fills holes before later arguments.
            if (tail.positional.len == 0) values = values[0..len];
            return .init(values, tail.named, 0);
        }

        fn deinit(self: *const Self) void {
            if (can_join) if (self.joined) |all| allocator.free(all);
            inline for (self.strings) |str| {
                if (@TypeOf(str) == void) continue;
                if (str) |s| s.release();
            }
        }
    };
}

pub fn construct(ce: *ClassEntry, args: anytype) (PackError || exception.Error)!*Object {
    var input: PackedArgs(@TypeOf(args)) = .{};
    defer input.deinit();
    const params = try input.pack(args);
    return Object.tryNew(ce, params.positional, params.named);
}

/// Use the same conversions for Callable.tryCall and the three Function.tryCall*
/// variants. The receiver and scope precede the normal Zend call parameters.
pub fn invoke(comptime call: anytype, bound: anytype, comptime T: type, args: anytype) !T {
    var input: PackedArgs(@TypeOf(args)) = .{};
    defer input.deinit();
    const params = try input.pack(args);
    if (T == void) return @call(.auto, call, bound ++ .{ null, params.positional, params.named });

    var result = Zval.raw.undef;
    @call(.auto, call, bound ++ .{ &result, params.positional, params.named }) catch |err| {
        if (err != error.ZendBailout) try releaseResult(&result);
        return err;
    };
    // A destructor exception takes precedence over a conversion error.
    const converted = readResult(T, &result, .owned);
    try releaseResult(&result);
    return converted;
}

fn requireKind(comptime T: type) Zval.Kind {
    if (Zval.Kind.fromType(T)) |kind| return kind;
    @compileError("typed PHP call: unsupported type " ++ @typeName(T));
}

fn isByteSlice(comptime T: type) bool {
    return T == []u8 or T == []const u8 or T == [:0]u8 or T == [:0]const u8;
}

fn isBytes(comptime T: type) bool {
    if (@typeInfo(T) != .pointer) return false;
    const ptr = @typeInfo(T).pointer;
    if (ptr.size == .slice) return isByteSlice(T);
    return ptr.size == .one and @typeInfo(ptr.child) == .array and @typeInfo(ptr.child).array.child == u8;
}

fn packArgument(arg: anytype, owned: anytype) PackError!c.zval {
    const T = @TypeOf(arg);
    if (T == @TypeOf(null)) return Zval.raw.undef;
    if (@typeInfo(T) == .enum_literal and arg == .null) return Zval.raw.nil;
    const info = comptime argument.typeInfo(T);
    const present = if (info.optional) arg orelse return Zval.raw.undef else arg;
    if (@typeInfo(@TypeOf(present)) == .optional)
        @compileError("typed PHP call: use ?phpz.Nullable(T) for an optional nullable argument");
    if (info.nullable) {
        if (comptime info.base == *Reference or info.base == *Zval or argument.mixedKinds(info.base) != null)
            @compileError("typed PHP call: use *zend.Reference, *Zval or Mixed directly, without Nullable");
        return packValue(present.asOptional() orelse return Zval.raw.nil, owned);
    }
    return packValue(present, owned);
}

fn packValue(arg: anytype, owned: anytype) PackError!c.zval {
    const T = @TypeOf(arg);
    if (T == *Zval) {
        if (arg.is(.undef)) return error.TypeMismatch;
        return arg.ptr().*;
    }
    if (T == *Callable) {
        if (arg.fci.size == 0) return error.TypeMismatch;
        return arg.fci.function_name;
    }
    if (T == *Stream) {
        // Like the wrapper arguments below, this slot borrows the resource.
        var slot = Zval.raw.undef;
        arg.toZval(Zval.from(&slot));
        return slot;
    }
    if (comptime argument.mixedKinds(T) != null) {
        switch (arg) {
            inline else => |v| return if (@TypeOf(v) == void) Zval.raw.nil else packValue(v, owned),
        }
    }
    if (comptime isBytes(T)) {
        const str = try bailout.run(String.init, .{ arg, false });
        owned.* = str;
        return Zval.raw.init(.str, str);
    }
    const kind = comptime switch (T) {
        comptime_int => .int,
        comptime_float => .float,
        else => requireKind(T),
    };
    if (kind == .int) {
        const n = std.math.cast(c.zend_long, arg) orelse return error.ArgumentOutOfRange;
        return Zval.raw.init(.int, n);
    }
    return Zval.raw.init(kind, arg);
}

/// Decode a result. Only owned values may transfer their payload to the caller.
pub fn readResult(comptime T: type, result: *c.zval, comptime ownership: enum { owned, borrowed }) DecodeError!T {
    const info = comptime argument.typeInfo(T);
    const Base = info.base;
    if (Base == *Reference and (info.optional or info.nullable))
        @compileError("typed PHP call: a by-reference result must be *zend.Reference");
    const value = if (Base != *Reference and Zval.raw.is(result, .reference)) Zval.raw.asUnchecked(result, .reference).val() else result;
    if ((info.optional or info.nullable) and Zval.raw.is(value, .null)) {
        // PHP always supplies a result. For ?Nullable(T), keep the outer optional present.
        return if (info.nullable) .null else null;
    }
    const converted = try decode(Base, value, ownership == .owned and result == value);
    return if (info.nullable) .{ .value = converted } else converted;
}

fn decode(comptime T: type, value: *c.zval, move: bool) DecodeError!T {
    if (T == *Zval) {
        const copy = try allocator.create(c.zval);
        if (move) {
            Zval.raw.copyValue(copy, value);
            Zval.raw.set(value, .undef, {});
        } else Zval.raw.copy(copy, value);
        return Zval.from(copy);
    }
    if (comptime isByteSlice(T)) {
        const bytes = try Zval.raw.as(value, .string);
        if (T == [:0]u8 or T == [:0]const u8) return try allocator.dupeSentinel(u8, bytes, 0);
        return try allocator.dupe(u8, bytes);
    }
    if (comptime argument.mixedKinds(T)) |kinds| {
        inline for (kinds) |tag| {
            const k = comptime tag.toZvalKind();
            if (Zval.raw.is(value, k)) {
                const v = if (k == .null) {} else try decode(Zval.Type(k), value, move);
                return @unionInit(T, @tagName(tag), v);
            }
        }
        return error.TypeMismatch;
    }
    const kind = comptime requireKind(T);
    const decoded = try Zval.raw.as(value, kind);
    return switch (kind) {
        .int => std.math.cast(T, decoded) orelse return error.ReturnValueOutOfRange,
        .float => blk: {
            if (T == f32 and std.math.isFinite(decoded) and @abs(decoded) > std.math.floatMax(f32))
                return error.ReturnValueOutOfRange;
            break :blk @as(T, @floatCast(decoded));
        },
        .str, .array, .object, .resource, .reference => blk: {
            // Only direct, owned results can be moved out of their zval.
            if (move) Zval.raw.set(value, .undef, {}) else Zval.raw.tryAddref(value);
            break :blk decoded;
        },
        .bool => decoded,
        else => unreachable,
    };
}

// Only for owned results. Arguments passed into a handler remain borrowed.
pub fn release(value: anytype) (exception.Error || bailout.Error)!void {
    const T = @TypeOf(value);
    if (@typeInfo(T) == .optional) {
        if (value) |present| try release(present);
    } else if (argument.NullablePayloadType(T) != null) {
        if (value.asOptional()) |present| try release(present);
    } else if (comptime argument.mixedKinds(T) != null) {
        switch (value) {
            inline else => |v| try release(v),
        }
    } else if (T == *Zval) {
        defer allocator.destroy(value.ptr());
        try releaseResult(value.ptr());
    } else if (comptime isByteSlice(T)) {
        allocator.free(value);
    } else if (comptime Zval.Kind.fromType(T)) |kind| {
        switch (kind) {
            .str, .array, .object, .resource, .reference => {
                var slot = Zval.raw.init(kind, value);
                try releaseResult(&slot);
            },
            else => {},
        }
    }
}

fn releaseResult(result: *c.zval) (exception.Error || bailout.Error)!void {
    // A mismatched result or a reference can run a PHP destructor. Its
    // exception or bailout takes precedence over a type mismatch.
    if (!Zval.raw.isRefcounted(result)) return;
    try bailout.run(Zval.release, .{Zval.from(result)});
    try exception.check();
}
