const std = @import("std");

const c = @import("root.zig").c;
const zend = @import("zend.zig");
const exception = @import("exception.zig");

/// Zval is a wrapper around PHP's zval (Zend Value) structure, providing
/// type-safe access to PHP values from Zig code.
///
/// A zval can hold any PHP value: integers, floats, strings, booleans, arrays,
/// objects, resources, references, or null/undefined.
///
/// ## Basic Usage
///
/// Reading values from PHP:
/// ```zig
/// fn readValue(ctx: Ctx) !void {
///     var input: i64 = undefined;
///     try ctx.call.parseArgs("l", .{&input});
///
///     // Return a value to PHP
///     ctx.retval.set(.int, input * 2);
/// }
/// ```
///
/// Type checking and conversion:
/// ```zig
/// fn processValue(zval: *Zval) void {
///     if (zval.is(.int)) {
///         const num = zval.asUnchecked(.int);
///         // Process integer...
///     } else if (zval.is(.string)) {
///         const str = zval.asUnchecked(.string);
///         // Process string...
///     }
/// }
/// ```
pub const Zval = opaque {
    pub const Array = @import("zval/array.zig").Array;
    pub const Object = @import("zval/object.zig").Object;

    /// Errors that can occur during zval operations
    pub const Error = error{
        /// Type mismatch when attempting type conversion
        TypeMismatch,
    };

    /// PHP value kinds and their Zig representations.
    pub const Kind = enum {
        /// Undefined value (uninitialized variable)
        undef,
        /// PHP null value
        null,
        /// PHP integer (zend_long; platform-dependent width)
        int,
        /// PHP float (double precision)
        float,
        /// PHP string as a binary-safe byte slice.
        string,
        /// Zend string wrapper. `is(.str)` matches strings; `kind()` returns `.string`.
        str,
        /// PHP boolean (true or false)
        bool,
        /// PHP array (ordered hashmap)
        array,
        /// PHP object instance
        object,
        /// PHP resource (external resource handle)
        resource,
        /// PHP reference (indirect zval pointer)
        reference,
        /// IS_INDIRECT (internal, object property placeholder)
        indirect,
        /// IS_PTR (internal, pointer storage)
        ptr,

        /// Mixed type, fallback to raw zval access (use with caution)
        mixed,

        pub fn fromType(comptime T: type) ?Kind {
            inline for (.{ i8, i16, i32, i64, isize, u8, u16, u32, u64, usize }) |Int| {
                if (T == Int) return .int;
            }
            if (T == f32 or T == f64) return .float;
            inline for (.{ .bool, .str, .array, .object, .resource, .reference }) |tag| {
                if (T == Zval.Type(tag)) return tag;
            }
            return null;
        }

        pub inline fn cstr(self: Kind) [*:0]const u8 {
            return if (self == .str) "string" else @tagName(self).ptr;
        }
    };

    /// Get the corresponding Zig type for a PHP value kind.
    ///
    /// This function maps PHP types to their Zig equivalents for type-safe access.
    ///
    /// Type Mappings:
    ///   - undef, null -> void (no value)
    ///   - int -> i64 (PHP zend_long values widened as needed)
    ///   - float -> f64 (PHP floats are double precision)
    ///   - str -> *zend.String (borrowed wrapper when reading)
    ///   - string -> []const u8 (byte slice)
    ///   - bool -> bool
    ///   - array -> *zend.Array (PHP array structure)
    ///   - object -> *zend.Object (PHP object structure)
    ///   - resource -> *zend.Resource (resource handle)
    ///   - reference -> *zend.Reference (reference structure)
    ///   - mixed -> *c.zval (raw zval pointer)
    ///
    /// Example:
    /// ```zig
    /// const IntType = Zval.Type(.int); // i64
    /// const StrType = Zval.Type(.str); // *zend.String
    /// const StringType = Zval.Type(.string); // []const u8
    /// ```
    pub fn Type(comptime zk: Kind) type {
        return switch (zk) {
            .undef, .null => void,
            .int => i64,
            .float => f64,
            .str => *zend.String,
            .string => []const u8,
            .bool => bool,
            .array => *zend.Array,
            .object => *zend.Object,
            .resource => *zend.Resource,
            .reference => *zend.Reference,
            .indirect => *c.zval,
            .ptr => ?*anyopaque,
            .mixed => *c.zval,
        };
    }

    /// Create a Zval wrapper from a raw zval pointer.
    ///
    /// This is typically used internally by the function/method wrapper,
    /// but can be used to wrap existing zval pointers.
    ///
    /// Parameters:
    ///   - zv: Raw zval pointer
    ///
    /// Returns:
    ///   A Zval wrapper
    ///
    /// Ownership: borrowed wrapper; no refcount change. Use `addref()` if the
    /// wrapper must outlive the original owner.
    pub inline fn from(zv: *c.zval) *Zval {
        return @ptrCast(zv);
    }

    /// Get the underlying zval pointer.
    ///
    /// Ownership: borrowed raw pointer.
    pub inline fn ptr(self: *Zval) *c.zval {
        return @ptrCast(@alignCast(self));
    }

    /// View this zval as an array zval after checking its type.
    pub fn array(self: *Zval) Array.FromError!*Array {
        return Array.from(self.ptr());
    }

    /// View this zval as an object zval after checking its type.
    pub fn object(self: *Zval) Object.FromError!*Object {
        return Object.from(self.ptr());
    }

    /// Get the PHP runtime type (Kind) of this zval.
    /// Strings always report `.string`, including values written with `.str`.
    ///
    /// Returns:
    ///   The PHP value kind
    ///
    /// Example:
    /// ```zig
    /// const k = zval.kind();
    /// if (k == .int) {
    ///     // It's an integer
    /// }
    /// ```
    pub fn kind(self: *Zval) Kind {
        return raw.kind(self.ptr());
    }

    /// Get the PHP type name as a borrowed null-terminated string.
    pub inline fn getTypeName(self: *Zval) [*:0]const u8 {
        return raw.getTypeName(self.ptr());
    }

    /// Get the diagnostic value name as a borrowed null-terminated string.
    /// Booleans report "true" or "false" when supported; otherwise falls back to getTypeName().
    pub inline fn getValueName(self: *Zval) [*:0]const u8 {
        return raw.getValueName(self.ptr());
    }

    /// Check if this zval is of a specific type.
    ///
    /// This is the preferred way to check zval types before conversion.
    /// `.string` and `.str` both match PHP strings; prefer `.string` for type checks.
    ///
    /// Parameters:
    ///   - zk: The kind to check against
    ///
    /// Returns:
    ///   true if the zval is of the specified kind
    ///
    /// Example:
    /// ```zig
    /// if (zval.is(.int)) {
    ///     const num = zval.asUnchecked(.int);
    ///     // Safe to use num as i64
    /// }
    ///
    /// if (zval.is(.string)) {
    ///     const str = zval.asUnchecked(.string);
    ///     // Safe to use str as []const u8
    /// }
    /// ```
    pub fn is(self: *Zval, comptime zk: Kind) bool {
        return raw.is(self.ptr(), zk);
    }

    /// Convert this zval to a Zig value with type checking.
    ///
    /// This function performs runtime type checking and returns an error if
    /// the zval is not of the expected type.
    ///
    /// Parameters:
    ///   - zt: The kind to convert to
    ///
    /// Returns:
    ///   The converted value, or Error.TypeMismatch if types don't match
    ///
    /// Ownership: scalar values are copied. Returned slices/wrappers/pointers
    /// are borrowed from the zval; addref/copy before storing beyond `self`.
    ///
    /// Example:
    /// ```zig
    /// // Safe conversion with error handling
    /// const num = zval.as(.int) catch |err| {
    ///     std.debug.print("Expected integer, got {s}\n", .{zval.kind()});
    ///     return err;
    /// };
    /// ```
    pub fn as(self: *Zval, comptime zk: Kind) Error!Type(zk) {
        return raw.as(self.ptr(), zk);
    }

    pub const CastError = exception.Error;
    pub const ConvertError = CastError;

    /// Result type for a non-mutating PHP cast.
    pub fn CastType(comptime zk: Kind) type {
        return switch (zk) {
            .int, .float, .bool, .str, .array, .object => Type(zk),
            else => @compileError("PHP casts do not support target ." ++ @tagName(zk)),
        };
    }

    /// Return a PHP cast result without replacing this zval's value.
    /// Supports .int, .float, .bool, .str, .array, and .object. The caller owns
    /// returned strings/arrays/objects and must release() or transfer ownership.
    /// Payloads may be shared, as with PHP casts; this is not a deep copy.
    /// Requires an initialized PHP value (or a reference to one), not an internal value.
    /// Returns PhpException or UnwindExit if a PHP exception is pending after conversion.
    pub fn cast(self: *Zval, comptime zk: Kind) CastError!CastType(zk) {
        return raw.cast(self.ptr(), zk);
    }

    /// Convert in place using PHP's explicit conversion rules, then return the value.
    /// Supports .int, .float, .bool, .str, .string, .array, and .object.
    /// .str returns a Zend wrapper; .string returns a slice of the converted string.
    /// References are unwrapped; other owners of the reference keep their value.
    /// Returned slices/pointers are borrowed from this zval until it changes or is released.
    /// Requires an initialized PHP value (or a reference to one), not an internal value.
    /// Returns PhpException or UnwindExit if a PHP exception is pending after conversion.
    /// On failure, the zval may already have changed.
    pub fn convert(self: *Zval, comptime zk: Kind) ConvertError!Type(zk) {
        return raw.convert(self.ptr(), zk);
    }

    /// Convert this zval to a Zig value without type checking.
    ///
    /// **WARNING**: This function does NOT check the type. Using it with the wrong
    /// type will cause undefined behavior. Always use is() to check the type first,
    /// or use as() for automatic type checking.
    ///
    /// Parameters:
    ///   - zk: The kind to convert to
    ///
    /// Returns:
    ///   The converted value (undefined behavior if type is wrong)
    ///
    /// Ownership: scalar values are copied. Returned slices/wrappers/pointers
    /// are borrowed from the zval; addref/copy before storing beyond `self`.
    ///
    /// Example:
    /// ```zig
    /// // SAFE: Type checked first
    /// if (zval.is(.int)) {
    ///     const num = zval.asUnchecked(.int); // Safe because we checked
    /// }
    ///
    /// // UNSAFE: No type check
    /// const num = zval.asUnchecked(.int); // Undefined behavior if not an int!
    /// ```
    pub fn asUnchecked(self: *Zval, comptime zk: Kind) Type(zk) {
        return raw.asUnchecked(self.ptr(), zk);
    }

    /// Convert this zval to a Zig value, or return a default value on type mismatch.
    ///
    /// This is a convenience function that combines as() with a fallback default value.
    ///
    /// Parameters:
    ///   - zk: The kind to convert to
    ///   - default: The default value to return if type doesn't match
    ///
    /// Returns:
    ///   The converted value, or the default value if type doesn't match
    ///
    /// Example:
    /// ```zig
    /// // Get integer, or use 0 if not an integer
    /// const num = zval.asOrDefault(.int, 0);
    ///
    /// // Get string, or use empty string if not a string
    /// const str = zval.asOrDefault(.string, "");
    /// ```
    pub fn asOrDefault(self: *Zval, comptime zk: Kind, default: Type(zk)) Type(zk) {
        return self.as(zk) catch default;
    }

    /// Set this zval to a specific value.
    ///
    /// This function sets the zval's type and value. It handles the PHP type tagging
    /// and value storage automatically.
    ///
    /// Parameters:
    ///   - zk: The kind of value to set
    ///   - val: The value to store
    ///
    /// Example:
    /// ```zig
    /// fn myFunction(ctx: Ctx) !void {
    ///     // Return an integer
    ///     ctx.retval.set(.int, 42);
    ///
    ///     // Return a string
    ///     ctx.retval.set(.string, "Hello, PHP!");
    ///
    ///     // Return a boolean
    ///     ctx.retval.set(.bool, true);
    ///
    ///     // Return null
    ///     ctx.retval.set(.null, {});
    ///
    ///     // Return a float
    ///     ctx.retval.set(.float, 3.14);
    /// }
    /// ```
    ///
    /// Special cases:
    ///   - For .string: The bytes are copied into a PHP string
    ///   - For .str: Transfer one owned Zend string reference without copying
    ///   - For .undef and .null: The val parameter should be {} (void value)
    ///   - For .array, .object, .resource, .reference: Pass the appropriate wrapper pointer
    ///
    /// Ownership: this zval owns the value after `set`. For refcounted wrapper
    /// inputs (`.str`, `.array`, `.object`, `.resource`, `.reference`), the pointer is
    /// stored without addref; addref first if the input is borrowed and remains
    /// independently owned elsewhere. Destroy any previous zval contents before
    /// overwriting them.
    /// `.mixed` copies the dereferenced input and adds a reference when needed;
    /// it does not consume or clear the source zval.
    pub fn set(self: *Zval, comptime zk: Kind, val: Type(zk)) void {
        raw.set(self.ptr(), zk, val);
    }

    /// Wrap this value in a PHP reference in place. Existing references are unchanged.
    pub inline fn makeRef(self: *Zval) void {
        raw.makeRef(self.ptr());
    }

    /// Increment the refcount of this zval's refcounted payload.
    /// Requires a refcounted value; preserves PHP reference wrappers.
    ///
    /// Ownership: caller owns the added reference and must call `release()` when done.
    pub inline fn addref(self: *Zval) void {
        raw.addref(self.ptr());
    }

    /// Increment the refcount only when this zval contains a refcounted value.
    ///
    /// Ownership: caller owns the added reference and must call `release()` when done.
    pub inline fn tryAddref(self: *Zval) void {
        raw.tryAddref(self.ptr());
    }

    /// Decrement the refcount of a refcounted value without destroying it.
    /// Requires a refcounted value; use release() for cleanup.
    pub inline fn delref(self: *Zval) void {
        raw.delref(self.ptr());
    }

    /// Decrement the refcount only when this zval contains a refcounted value.
    /// Does not destroy the payload when the count reaches zero; use release() for cleanup.
    pub inline fn tryDelref(self: *Zval) void {
        raw.tryDelref(self.ptr());
    }

    /// Release one owned zval value.
    /// Accepts any initialized value, including .undef; does not clear the zval.
    pub inline fn release(self: *Zval) void {
        raw.release(self.ptr());
    }

    /// Whether this zval holds a refcounted payload.
    pub inline fn isRefcounted(self: *Zval) bool {
        return raw.isRefcounted(self.ptr());
    }

    /// Get the payload's refcount. Requires a refcounted value or an array.
    pub inline fn refcount(self: *Zval) u32 {
        return raw.refcount(self.ptr());
    }

    /// Operations on raw `*c.zval` pointers, without the `*Zval` wrapper.
    ///
    /// Useful when `zend_parse_parameters` gives you a `*c.zval` directly
    /// and you don't want to wrap it first.
    ///
    /// Example:
    /// ```zig
    /// var raw: *c.zval = undefined;
    /// try ctx.call.parseArgs("z", .{&raw});
    ///
    /// if (Zval.raw.is(raw, .int)) {
    ///     const n = Zval.raw.asUnchecked(raw, .int);
    /// }
    /// Zval.raw.set(raw, .null, {});
    /// ```
    pub const raw = struct {
        pub const undef: c.zval = init(.undef, {});
        pub const nil: c.zval = init(.null, {});

        /// Initialize a raw zval value.
        ///
        /// Ownership: caller owns the returned zval contents and must call
        /// `release()` when the value is refcounted and not transferred.
        pub fn init(comptime zk: Kind, val: Type(zk)) c.zval {
            var z: c.zval = undefined;
            raw.set(&z, zk, val);
            return z;
        }

        /// Get the PHP type ID of a raw zval.
        ///
        /// Returns the internal PHP type constant (IS_LONG, IS_STRING, etc.).
        /// Use kind() or is() for type checking in most cases instead.
        ///
        /// Parameters:
        ///   - zv: Raw zval pointer
        ///
        /// Returns:
        ///   The PHP type ID (u8)
        pub fn getType(zv: *c.zval) u8 {
            return c.zval_get_type(zv);
        }

        /// Get the PHP type name of a raw zval as a C string.
        ///
        /// Ownership: borrowed static/runtime string pointer.
        ///
        /// Returns a human-readable type name like "int", "string", "array", etc.
        /// Useful for error messages.
        ///
        /// Parameters:
        ///   - zv: Raw zval pointer
        ///
        /// Returns:
        ///   Null-terminated string with the type name
        ///
        /// Example:
        /// ```zig
        /// const type_name = Zval.raw.getTypeName(zv);
        /// std.debug.print("Got type: {s}\n", .{type_name});
        /// ```
        pub fn getTypeName(zv: *c.zval) [*:0]const u8 {
            return c.zend_zval_type_name(zv);
        }

        /// Raw-pointer equivalent of `Zval.getValueName`; dereferences PHP references.
        /// Ownership: borrowed static/runtime string pointer; do not release it.
        pub fn getValueName(zv: *c.zval) [*:0]const u8 {
            if (comptime @hasDecl(c, "zend_zval_value_name")) return c.zend_zval_value_name(zv);
            return raw.getTypeName(zv);
        }

        /// Raw-pointer equivalent of `Zval.kind`; strings always report `.string`.
        pub fn kind(zv: *c.zval) Kind {
            return switch (getType(zv)) {
                c.IS_UNDEF => .undef,
                c.IS_NULL => .null,
                c.IS_LONG => .int,
                c.IS_DOUBLE => .float,
                c.IS_STRING => .string,
                c.IS_TRUE, c.IS_FALSE => .bool,
                c.IS_ARRAY => .array,
                c.IS_OBJECT => .object,
                c.IS_RESOURCE => .resource,
                c.IS_REFERENCE => .reference,
                c.IS_INDIRECT => .indirect,
                c.IS_PTR => .ptr,
                else => .mixed,
            };
        }

        /// Raw-pointer equivalent of `Zval.is`; `.string` and `.str` match PHP strings.
        pub fn is(zv: *c.zval, comptime zk: Kind) bool {
            const t = getType(zv);
            return switch (zk) {
                .undef => t == c.IS_UNDEF,
                .null => t == c.IS_NULL,
                .int => t == c.IS_LONG,
                .float => t == c.IS_DOUBLE,
                .bool => t == c.IS_TRUE or t == c.IS_FALSE,
                .string, .str => t == c.IS_STRING,
                .array => t == c.IS_ARRAY,
                .object => t == c.IS_OBJECT,
                .resource => t == c.IS_RESOURCE,
                .reference => t == c.IS_REFERENCE,
                .indirect => t == c.IS_INDIRECT,
                .ptr => t == c.IS_PTR,
                .mixed => t != c.IS_UNDEF,
            };
        }

        /// Convert a raw zval to a Zig value with type checking.
        ///
        /// Ownership: scalar values are copied. Returned slices/wrappers/pointers
        /// are borrowed from `zv`; addref/copy before storing beyond `zv`.
        pub fn as(zv: *c.zval, comptime zk: Kind) Error!Type(zk) {
            if (!raw.is(zv, zk)) return Error.TypeMismatch;
            return raw.asUnchecked(zv, zk);
        }

        /// Raw-pointer equivalent of `Zval.cast`, with the same ownership and errors.
        pub fn cast(zv: *c.zval, comptime zk: Kind) CastError!CastType(zk) {
            const result: CastType(zk) = switch (zk) {
                .int => c.zval_get_long(zv),
                .float => c.zval_get_double(zv),
                .bool => blk: {
                    const result = c.zend_is_true(zv);
                    break :blk if (@TypeOf(result) == bool) result else result != 0;
                },
                .str => zend.String.from(c.zval_get_string(zv)),
                .array, .object => {
                    var value = raw.undef;
                    raw.copyDeref(&value, zv);
                    errdefer raw.release(&value);
                    return raw.convert(&value, zk);
                },
                else => unreachable,
            };
            if (exception.pending()) |err| {
                if (zk == .str) result.release();
                return exception.pending() orelse err;
            }
            return result;
        }

        /// Raw-pointer equivalent of `Zval.convert`, with the same ownership and errors.
        pub fn convert(zv: *c.zval, comptime zk: Kind) ConvertError!Type(zk) {
            const converter = comptime switch (zk) {
                .int => c.convert_to_long,
                .float => c.convert_to_double,
                .bool => c.convert_to_boolean,
                .str, .string => c._convert_to_string,
                .array => c.convert_to_array,
                .object => c.convert_to_object,
                else => @compileError("PHP casts do not support target ." ++ @tagName(zk)),
            };
            converter(zv);
            try exception.check();
            return raw.asUnchecked(zv, zk);
        }

        /// Convert a raw zval to a Zig value without type checking.
        ///
        /// Ownership: scalar values are copied. Returned slices/wrappers/pointers
        /// are borrowed from `zv`; addref/copy before storing beyond `zv`.
        pub fn asUnchecked(zv: *c.zval, comptime zk: Kind) Type(zk) {
            return switch (zk) {
                .undef, .null => @compileError(std.fmt.comptimePrint(
                    "'{s}' has no value to convert - use 'Zval.is/Zval.raw.is(.{s})' to check the type instead",
                    .{ @tagName(zk), @tagName(zk) },
                )),
                .int => zv.value.lval,
                .float => zv.value.dval,
                .str => zend.String.from(zv.value.str),
                .string => blk: {
                    const zend_str = zv.value.str;
                    break :blk zend_str.*.val()[0..zend_str.*.len];
                },
                .bool => getType(zv) == c.IS_TRUE,
                .array => zend.Array.from(zv.value.arr),
                .object => zend.Object.from(zv.value.obj),
                .resource => zend.Resource.from(zv.value.res),
                .reference => zend.Reference.from(zv.value.ref),
                .indirect => zv.value.zv,
                .ptr => zv.value.ptr,
                .mixed => zv,
            };
        }

        /// Set a raw zval to the specified type and value.
        ///
        /// Ownership: `zv` owns the value after `set`. For refcounted wrapper
        /// inputs (`.str`, `.array`, `.object`, `.resource`, `.reference`), the pointer is
        /// stored without addref; addref first if the input is borrowed and remains
        /// independently owned elsewhere. Destroy any previous zval contents before
        /// overwriting them.
        /// `.mixed` copies the dereferenced input and adds a reference when needed;
        /// it does not consume or clear the source zval.
        pub fn set(zv: *c.zval, comptime zk: Kind, val: Type(zk)) void {
            switch (zk) {
                .undef => {
                    zv.u1.type_info = c.IS_UNDEF;
                },
                .null => {
                    zv.u1.type_info = c.IS_NULL;
                },
                .int => {
                    zv.value.lval = @intCast(val);
                    zv.u1.type_info = c.IS_LONG;
                },
                .float => {
                    zv.value.dval = @floatCast(val);
                    zv.u1.type_info = c.IS_DOUBLE;
                },
                .string => raw.set(zv, .str, zend.String.init(val, false)),
                .str => {
                    zv.value.str = val.ptr();
                    zv.u1.type_info = if (val.isInterned()) c.IS_INTERNED_STRING_EX else c.IS_STRING_EX;
                },
                .bool => {
                    zv.u1.type_info = if (val) c.IS_TRUE else c.IS_FALSE;
                },
                .array => {
                    zv.value.arr = val.ptr();
                    zv.u1.type_info = if (val.isImmutable()) c.IS_ARRAY else c.IS_ARRAY_EX;
                },
                .object => {
                    zv.value.obj = val.ptr();
                    zv.u1.type_info = c.IS_OBJECT_EX;
                },
                .resource => {
                    zv.value.res = val.ptr();
                    zv.u1.type_info = c.IS_RESOURCE_EX;
                },
                .reference => {
                    zv.value.ref = val.ptr();
                    zv.u1.type_info = c.IS_REFERENCE_EX;
                },
                .mixed => raw.setZval(zv, val, true, false),
                .indirect => @compileError("IS_INDIRECT is an internal type, cannot be set directly"),
                .ptr => @compileError("IS_PTR is an internal type, cannot be set directly"),
            }
        }

        /// Copy value and type using `ZVAL_COPY_VALUE`, preserving references.
        /// Does not addref, clear the source, or copy its extra (`u2`) metadata.
        /// Does not release the destination's previous value. The caller manages
        /// ownership; this operation alone does not create another owned reference.
        pub const copyValue = c.phpz_zval_copy_value;

        /// Copy using `ZVAL_COPY`, preserving references and adding a refcount
        /// when needed. The destination owns the copied value and must release it.
        /// Does not release the destination's previous value or clear the source.
        pub const copy = c.phpz_zval_copy;

        /// Copy using `ZVAL_COPY_DEREF`, dereferencing the source before copying
        /// and adding a refcount when needed. The destination owns the copied value.
        /// Does not release the destination's previous value or change the source.
        pub const copyDeref = c.phpz_zval_copy_deref;

        /// Wrap the value in a PHP reference using ZVAL_MAKE_REF.
        /// Existing references are unchanged; a new container starts with refcount 1.
        pub const makeRef = c.phpz_zval_make_ref;

        /// Set one zval from another using PHP's `ZVAL_ZVAL`.
        ///
        /// Ownership: controlled by the `copy` and `dtor_src` flags. `copy=true`
        /// addrefs the source payload; `dtor_src=true` destroys the source zval.
        pub const setZval = c.phpz_zval_zval;
        /// Increment the refcount of a raw zval's refcounted payload.
        /// Corresponds to Z_ADDREF_P; requires a refcounted value and preserves references.
        ///
        /// Ownership: caller owns the added reference and must call `release()` when done.
        pub inline fn addref(z: *c.zval) void {
            _ = c.zval_addref_p(z);
        }
        /// Decrement a refcount without destroying the payload, like Z_DELREF_P.
        /// Requires a refcounted value; use release() for cleanup.
        pub inline fn delref(z: *c.zval) void {
            _ = c.zval_delref_p(z);
        }
        /// Release one owned raw zval value using PHP's `zval_ptr_dtor`.
        /// Accepts any initialized value, including .undef; does not clear the zval.
        pub const release = c.zval_ptr_dtor;
        /// Inline equivalent of `release()` for hot paths, including Zend's GC checks.
        pub const releaseInline = c.i_zval_ptr_dtor;
        /// Whether the payload uses reference counting, like Z_REFCOUNTED_P.
        pub inline fn isRefcounted(z: *const c.zval) bool {
            return z.u1.v.type_flags != 0;
        }
        /// Get the payload's refcount. Requires a refcounted value or an array;
        /// immutable arrays have no refcounted flag but a valid header, as in
        /// Zend's zval_refcount_p().
        pub inline fn refcount(z: *c.zval) u32 {
            std.safety.assert(raw.isRefcounted(z) or raw.is(z, .array));
            return c.zval_refcount_p(z);
        }
        /// Increment the refcount only when the zval is refcounted, like Z_TRY_ADDREF_P.
        ///
        /// Ownership: caller owns the added reference and must call `release()` when done.
        pub inline fn tryAddref(z: *c.zval) void {
            if (raw.isRefcounted(z)) raw.addref(z);
        }
        /// Decrement a refcount only when the zval is refcounted, like Z_TRY_DELREF_P.
        /// Does not destroy the payload when the count reaches zero; use release() for cleanup.
        pub inline fn tryDelref(z: *c.zval) void {
            if (raw.isRefcounted(z)) raw.delref(z);
        }
    };
};

test {
    std.testing.refAllDecls(Zval);
    std.testing.refAllDecls(Zval.raw);
}
