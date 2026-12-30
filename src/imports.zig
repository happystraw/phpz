//! Bind PHP symbols by name. Only names and Zig types survive between requests.
//! Parameters follow exported signatures: ?T allows omission, Nullable(T)
//! allows explicit PHP null, and ?Nullable(T) supports both. Results accept
//! PHP null as Zig null for ?T or .null for Nullable(T) and ?Nullable(T).
const std = @import("std");

const argument = @import("argument.zig");
const c = @import("c.zig").c;
const exception = @import("exception.zig");
const globals = @import("globals.zig");
const stub = @import("stub.zig");
const zend = @import("zend.zig");
const calls = @import("zend/calls.zig");
const Zval = @import("zval.zig").Zval;

const LookupError = exception.Error || zend.bailout.Error || error{CallFailed};
const CallError = LookupError || calls.PackError || calls.DecodeError;
const ClassError = LookupError || error{ClassNotFound};
const ConstantError = LookupError || calls.DecodeError || error{ConstantNotFound};
const MethodError = ClassError || CallError || error{
    MethodNotFound,
    MethodNotPublic,
    AbstractMethod,
    MethodKindMismatch,
};

/// Releases owned results, including copied slices, *Zval storage and Mixed payloads.
pub const release = calls.release;

/// Declare a PHP function. The generated function takes one typed tuple.
pub fn function(comptime name: []const u8, comptime Signature: type) @TypeOf(Binding(.function, void, name, Signature).call) {
    return Binding(.function, void, name, Signature).call;
}

/// A class name bound at compile time. Resolve its entry in each active request.
pub fn Class(comptime name: []const u8) type {
    const qualified = qualifiedName(name);
    if (std.mem.findScalar(u8, qualified, ':') != null) @compileError("imports.Class: expected a class name");
    const key = lowerName(qualified);
    return struct {
        fn linkedEntry() ?*zend.ClassEntry {
            const ce = globals.executor().classes().findPtr(zend.ClassEntry, &key) orelse return null;
            return if (ce.flags() & c.ZEND_ACC_LINKED != 0) ce else null;
        }

        /// Autoload if needed. The class entry is borrowed from the current request.
        pub fn entry() ClassError!*zend.ClassEntry {
            try checkActiveRequest();
            if (linkedEntry()) |ce| {
                try exception.check();
                return ce;
            }
            return try zend.bailout.run(zend.ClassEntry.lookup, .{ qualified, true }) orelse error.ClassNotFound;
        }

        /// Run the constructor with positional arguments. Release the returned object.
        pub fn new(args: anytype) (ClassError || calls.PackError || error{MethodNotPublic})!*zend.Object {
            const ce = try entry();
            if (ce.constructor()) |ctor| {
                if (ctor.ptr().common.fn_flags & c.ZEND_ACC_PUBLIC == 0) return error.MethodNotPublic;
            }
            return calls.construct(ce, args);
        }

        /// Bind a public method. For .object, pass the borrowed receiver before the argument tuple.
        pub fn method(
            comptime kind: enum { static, object },
            comptime member: []const u8,
            comptime Signature: type,
        ) @TypeOf(Binding(if (kind == .static) .static_method else .instance_method, @This(), member, Signature).call) {
            return Binding(if (kind == .static) .static_method else .instance_method, @This(), member, Signature).call;
        }

        /// Bind a public class constant, including an inherited constant or enum case.
        pub fn constant(comptime member: []const u8, comptime T: type) fn () ConstantError!T {
            const full_name = qualifiedName(qualified ++ "::" ++ member);
            return struct {
                fn get() ConstantError!T {
                    try checkActiveRequest();
                    // Zend may allocate a request-local class constant table on first access.
                    const value = try zend.bailout.run(lookup, .{}) orelse return error.ConstantNotFound;
                    return calls.readResult(T, value.ptr(), .borrowed);
                }

                fn lookup() exception.Error!?*Zval {
                    if (findLoadedConstant(member)) |value| {
                        try exception.check();
                        return value;
                    }
                    return zend.Constant.get(full_name, null, true);
                }
            }.get;
        }

        fn findLoadedConstant(member: []const u8) ?*Zval {
            if (comptime std.mem.eql(u8, &key, "self") or
                std.mem.eql(u8, &key, "parent") or
                std.mem.eql(u8, &key, "static")) return null;
            // Leave autoloading and unevaluated expressions to Zend.
            const ce = linkedEntry() orelse return null;
            if (ce.isTrait()) return null;
            const item = ce.findConstant(member) orelse return null;
            if (!item.isPublic() or item.flags() & c.ZEND_ACC_DEPRECATED != 0) return null;
            const value = &item.ptr().value;
            if (Zval.raw.getType(value) == c.IS_CONSTANT_AST) return null;
            return .from(value);
        }
    };
}

fn Binding(
    comptime role: zend.Function.Role,
    comptime Declared: type,
    comptime name: []const u8,
    comptime Signature: type,
) type {
    if (role != .function and std.mem.findScalar(u8, name, '\\') != null) @compileError("imports.Class.method: expected a method name");
    const T = ResultType(Signature);
    const Args = std.meta.ArgsTuple(Signature);
    const key = lowerName(if (role == .function) qualifiedName(name) else name);
    return struct {
        const call = switch (role) {
            .function => callFunction,
            .static_method => callStatic,
            .instance_method => callObject,
        };

        fn callFunction(args: Args) (CallError || error{FunctionNotFound})!T {
            try checkActiveRequest();
            const target = zend.Function.find(&key) orelse return error.FunctionNotFound;
            return calls.invoke(zend.Function.tryCall, .{target}, T, args);
        }

        fn callStatic(args: Args) MethodError!T {
            const ce = try Declared.entry();
            const target = try resolve(ce);
            return calls.invoke(zend.Function.tryCallStatic, .{ target, ce }, T, args);
        }

        fn callObject(obj: *zend.Object, args: Args) (MethodError || error{InvalidReceiver})!T {
            if (!obj.instanceof(try Declared.entry())) return error.InvalidReceiver;
            const target = try resolve(obj.class());
            return calls.invoke(zend.Function.tryCallMethod, .{ target, obj }, T, args);
        }

        fn resolve(ce: *zend.ClassEntry) MethodError!*zend.Function {
            // Known-function calls bypass Zend's normal callable checks.
            const target = ce.findMethod(&key) orelse return error.MethodNotFound;
            const flags = target.ptr().common.fn_flags;
            if (flags & c.ZEND_ACC_PUBLIC == 0) return error.MethodNotPublic;
            if (flags & c.ZEND_ACC_ABSTRACT != 0) return error.AbstractMethod;
            if (target.role() != role) return error.MethodKindMismatch;
            return target;
        }
    };
}

/// Import a global or namespaced constant. Invoke the returned getter with
/// no arguments. Wrapper results own one reference, just like function results.
pub fn constant(comptime name: []const u8, comptime T: type) fn () ConstantError!T {
    const key = qualifiedName(name);
    if (std.mem.find(u8, key, "::") != null)
        @compileError("imports.constant: use imports.Class(\"Foo\").constant(\"BAR\", T) for class constants and enum cases");
    return struct {
        fn get() ConstantError!T {
            try checkActiveRequest();
            if (comptime constantTableKey(key)) |table_key| {
                if (zend.Constant.find(table_key)) |item| {
                    try exception.check();
                    return calls.readResult(T, &item.ptr().value, .borrowed);
                }
            }
            const value = try zend.bailout.run(zend.Constant.get, .{ key, null, true }) orelse return error.ConstantNotFound;
            return calls.readResult(T, value.ptr(), .borrowed);
        }
    }.get;
}

fn checkActiveRequest() error{CallFailed}!void {
    if (!globals.executor().ptr().active) return error.CallFailed;
}

fn ResultType(comptime Signature: type) type {
    const info = @typeInfo(Signature);
    if (info != .@"fn" or info.@"fn".is_generic or info.@"fn".attrs.varargs)
        @compileError("imports: expected a fixed function signature, e.g. fn ([]const u8) usize");
    const params = info.@"fn".param_types;
    @setEvalBranchQuota(stub.declarationQuota(params.len));
    var optional = false;
    for (params, 0..) |param, i| {
        if (param == argument.Variadic) {
            if (i != params.len - 1) @compileError("imports: phpz.Variadic must be the last parameter");
            continue;
        }
        const slot = argument.typeInfo(param.?);
        if (optional and !slot.optional)
            @compileError("imports: all required parameters must precede optional parameters");
        if (@typeInfo(slot.base) == .pointer and @typeInfo(slot.base).pointer.size == .slice and
            slot.base != []const u8 and slot.base != [:0]const u8)
            @compileError("imports: use []const u8 or [:0]const u8 for a string parameter");
        optional = slot.optional;
    }
    const T = info.@"fn".return_type.?;
    if (@typeInfo(T) == .error_union)
        @compileError("imports: declare the result without an error union; the binding adds it");
    return T;
}

fn qualifiedName(comptime name: []const u8) []const u8 {
    @setEvalBranchQuota(stub.declarationQuota(name.len));
    const key = if (std.mem.startsWith(u8, name, "\\")) name[1..] else name;
    if (key.len == 0 or std.mem.findScalar(u8, key, 0) != null) @compileError("imports: invalid PHP name");
    return key;
}

fn constantTableKey(comptime name: []const u8) ?[]const u8 {
    @setEvalBranchQuota(stub.declarationQuota(name.len));
    if (name[0] == '\\' or std.mem.findScalar(u8, name, ':') != null) return null;
    // Zend lowercases only the namespace, preserving the constant's spelling.
    const sep = std.mem.findScalarLast(u8, name, '\\') orelse return name;
    return lowerName(name[0..sep]) ++ name[sep..];
}

fn lowerName(comptime name: []const u8) [name.len]u8 {
    @setEvalBranchQuota(stub.declarationQuota(name.len));
    if (name.len == 0) @compileError("imports: empty function or method name");
    var buf: [name.len]u8 = undefined;
    for (name, 0..) |ch, i| {
        if (ch == 0 or ch == ':') @compileError("imports: invalid function or method name");
        buf[i] = std.ascii.toLower(ch);
    }
    return buf;
}

test "import error sets follow the operation" {
    comptime {
        const Item = Class("Item");
        const get = Item.constant("VALUE", i64);
        const make = Item.method(.static, "make", fn () void);
        const read = Item.method(.object, "read", fn () void);
        const GetError = LookupError || calls.DecodeError || error{ConstantNotFound};
        const NewError = ClassError || calls.PackError || error{MethodNotPublic};
        std.debug.assert(@TypeOf(get()) == GetError!i64);
        std.debug.assert(@TypeOf(Item.new(.{})) == NewError!*zend.Object);
        std.debug.assert(@TypeOf(make(.{})) == MethodError!void);
        std.debug.assert(@TypeOf(read(undefined, .{})) == (MethodError || error{InvalidReceiver})!void);
    }
}
