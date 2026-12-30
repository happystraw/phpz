const std = @import("std");
const stub = @import("../stub.zig");
const c = @import("../root.zig").c;
const Function = @import("function.zig").Function;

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
