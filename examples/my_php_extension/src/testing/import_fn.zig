const std = @import("std");
const phpz = @import("phpz");
const String = phpz.zend.String;
const Object = phpz.zend.Object;
const imports = phpz.imports;
const Nullable = phpz.Nullable;

// Bound signatures below abbreviate each operation's error set as !T.
const strlen = imports.function("strlen", fn ([]const u8) usize); // fn (struct { []const u8 }) !usize
const strtoupper = imports.function("strtoupper", fn ([]const u8) *String); // fn (struct { []const u8 }) !*String
// fn (struct { []const u8, Nullable(i64) }) !Nullable(*String)
const transform = imports.function("\\MyPHPExt\\ImportTest\\Transform", fn ([]const u8, Nullable(i64)) Nullable(*String));
// fn (struct { ?Nullable(i64), ?i64 }) !*String
const defaults = imports.function("phpz_defaults", fn (?Nullable(i64), ?i64) *String);
const later = imports.function("phpz_defined_later", fn () i64); // fn (@TypeOf(.{})) !i64
const discard = imports.function("phpz_discard", fn () void); // fn (@TypeOf(.{})) !void
const arg_types = [_]type{ i8, u16, f32, bool, []const u8, Nullable(i64), i32, *String, u8 };
// fn (@Tuple(&arg_types)) !i64
const many = imports.function("phpz_many", @Fn(&arg_types, &@splat(.{}), i64, .{}));

const Item = imports.Class("\\ImportTest\\Item");
// fn (struct { ?[]const u8 }) !Nullable(*Object)
const make = Item.method(.static, "MaKe", fn (?[]const u8) Nullable(*Object));
// fn (*Object, struct { ?[]const u8 }) !*String
const label = imports.Class("ImportTest\\Label").method(.object, "label", fn (?[]const u8) *String);
const versionId = imports.constant("PHP_VERSION_ID", i64); // fn () !i64
const title = Item.constant("TITLE", *String); // fn () !*String
const items = Item.constant("ITEMS", Nullable(*phpz.zend.Array)); // fn () !Nullable(*phpz.zend.Array)
const state = imports.Class("ImportTest\\State").constant("Ready", *Object); // fn () !*Object

fn checkCore() !void {
    const Exception = imports.Class("\\eXcEpTiOn");
    const getCode = Exception.method(.object, "GETCODE", fn () i64); // fn (*Object, @TypeOf(.{})) !i64
    const length = imports.function("\\STRLEN", fn ([]const u8) usize);
    const ex = try Exception.new(.{ "test", 42 });
    defer ex.release();
    try std.testing.expectEqual(42, try getCode(ex, .{}));
    try std.testing.expectEqual(3, try length(.{"a\x00b"}));
    try std.testing.expectEqual(try versionId(), try imports.constant("\\PHP_VERSION_ID", i64)());
}

fn checkDate() !void {
    // fn (struct { []const u8, i64 }) !*String
    const gmdate = imports.function("gmdate", fn ([]const u8, i64) *String);
    const Date = imports.Class("DateTimeImmutable");
    // fn (struct { []const u8, []const u8 }) !*Object
    const create = Date.method(.static, "createFromFormat", fn ([]const u8, []const u8) *Object);
    // fn (*Object, struct { []const u8 }) !*String
    const format = Date.method(.object, "format", fn ([]const u8) *String);
    const date = try create(.{ "U", "0" });
    defer date.release();
    const atom = try imports.constant("DATE_ATOM", *String)();
    defer atom.release();
    const pattern = try Date.constant("ATOM", *String)();
    defer pattern.release();
    try std.testing.expectEqualStrings(atom.slice(), pattern.slice());
    const expected = try gmdate(.{ atom.slice(), 0 });
    defer expected.release();
    const actual = try format(date, .{pattern.slice()});
    defer actual.release();
    try std.testing.expectEqualStrings(expected.slice(), actual.slice());
}

fn checkExtension() !void {
    const Counter = imports.Class("\\myphpext\\COUNTER");
    const increment = Counter.method(.object, "Increment", fn (i64) i64);
    const counter = try Counter.new(.{40});
    defer counter.release();
    try std.testing.expectEqual(42, try increment(counter, .{2}));
    try std.testing.expectEqual(0, try imports.Class("MyPHPExt\\User").constant("MIN_AGE", i64)());
    try std.testing.expectError(error.ConstantNotFound, imports.constant("myphpext\\version", i64)());
}

// The PHP fixtures use the same short names in two different namespaces.
fn checkPhpSymbols(comptime prefix: []const u8, expected: i64) !void {
    const probe = imports.function(prefix ++ "PHPZ_probe", fn () i64);
    const Probe = imports.Class(prefix ++ "phpZprobe");
    const id = Probe.method(.static, "ID", fn () i64);
    const value = Probe.method(.object, "VALUE", fn () i64);
    const obj = try Probe.new(.{});
    defer obj.release();
    try std.testing.expectEqual(expected, try probe(.{}));
    try std.testing.expectEqual(expected, try imports.constant(prefix ++ "PHPZ_PROBE", i64)());
    try std.testing.expectEqual(expected, try Probe.constant("ID", i64)());
    try std.testing.expectEqual(expected, try id(.{}));
    try std.testing.expectEqual(expected, try value(obj, .{}));
    try std.testing.expectError(error.ConstantNotFound, imports.constant(prefix ++ "phpz_probe", i64)());
    try std.testing.expectError(error.ConstantNotFound, Probe.constant("id", i64)());
}

fn checkNamespaces() !void {
    try checkPhpSymbols("", 1);
    try checkPhpSymbols("\\", 1);
    try checkPhpSymbols("ImportTest\\Nested\\", 2);
    try checkPhpSymbols("\\IMPORTTEST\\nested\\", 2);
    try std.testing.expectError(error.FunctionNotFound, imports.function("Missing\\strlen", fn ([]const u8) usize)(.{"x"}));
    try std.testing.expectError(error.ClassNotFound, imports.Class("Missing\\stdClass").entry());
    try std.testing.expectError(error.ConstantNotFound, imports.constant("Missing\\PHP_VERSION_ID", i64)());
}

fn checkSpellings() !void {
    // PHP keeps separate tables for functions, classes and constants.
    inline for (.{
        .{ "readValue2", 3 },
        .{ "\\HTTP_CLIENT_V2", 4 },
        .{ "ImportTest\\Nested\\_cache_key2", 5 },
        .{ "\\importtest\\NESTED\\XmlParser", 6 },
        .{ "工具\\版本V2", 7 },
    }) |case| {
        const name, const expected = case;
        const get = imports.function(name, fn () i64);
        const id = imports.Class(name).constant("Value2", i64);
        try std.testing.expectEqual(expected, try get(.{}));
        try std.testing.expectEqual(expected, try id());
        try std.testing.expectEqual(expected, try imports.constant(name, i64)());
    }
    try std.testing.expectEqual(30, try imports.constant("ReadValue2", i64)());
    try std.testing.expectEqual(31, try imports.Class("readvalue2").constant("VALUE2", i64)());
    try std.testing.expectEqual(32, try imports.constant("config:rate-limit.v2", i64)());
}

fn forward(prefixed: bool, rest: phpz.Variadic) !*phpz.zend.Array {
    if (prefixed) {
        // fn (struct { []const u8, phpz.Variadic }) !*phpz.zend.Array
        const collect = imports.function("phpz_collect", fn ([]const u8, phpz.Variadic) *phpz.zend.Array);
        return collect(.{ "first", rest });
    }
    // fn (struct { phpz.Variadic }) !*phpz.zend.Array
    const collect = imports.function("phpz_collect", fn (phpz.Variadic) *phpz.zend.Array);
    return collect(.{rest});
}

/// PHP: MyPHPExt\Test\invokeImported(string $operation, string $input = ""): mixed
pub fn invokeImported(ctx: phpz.Ctx, operation: []const u8, input: ?[]const u8) !void {
    const bytes = input orelse "";
    if (std.mem.eql(u8, operation, "core")) return checkCore();
    if (std.mem.eql(u8, operation, "date")) return checkDate();
    if (std.mem.eql(u8, operation, "extension")) return checkExtension();
    if (std.mem.eql(u8, operation, "namespaces")) return checkNamespaces();
    if (std.mem.eql(u8, operation, "spellings")) return checkSpellings();
    if (std.mem.eql(u8, operation, "late-constant")) return ctx.ret(.int, try imports.constant("ImportTest\\LATE", i64)());
    if (std.mem.eql(u8, operation, "lazy-constant")) return ctx.ret(.int, try imports.Class("ImportTest\\Lazy").constant("ID", i64)());
    if (std.mem.eql(u8, operation, "alias")) return ctx.ret(.string, (try imports.Class("ImportTest\\Alias").entry()).name());
    if (std.mem.eql(u8, operation, "forward")) return phpz.closure.createFromFn(forward, ctx.retval);
    if (std.mem.eql(u8, operation, "greet")) {
        // fn (struct { []const u8 }) ![:0]const u8
        const greet = imports.function("\\GrEeT", fn ([]const u8) [:0]const u8);
        const text = try greet(.{bytes});
        ctx.ret(.string, text);
        return imports.release(text);
    }
    if (std.mem.eql(u8, operation, "ext-version")) {
        const version = try imports.constant("\\mYpHpExT\\VERSION", []const u8)();
        ctx.ret(.string, version);
        return imports.release(version);
    }
    if (std.mem.eql(u8, operation, "constant-zval")) {
        const values = try Item.constant("ITEMS", *phpz.Zval)();
        ctx.ret(.mixed, values.ptr());
        return imports.release(values);
    }
    if (std.mem.eql(u8, operation, "reference-result")) {
        // fn (@TypeOf(.{})) !*phpz.zend.Reference
        const get = imports.function("phpz_ref", fn () *phpz.zend.Reference);
        // fn (struct { *phpz.zend.Reference, i64 }) !void
        const increment = imports.function("\\myphpext\\INCREMENT", fn (*phpz.zend.Reference, i64) void);
        const ref = try get(.{});
        defer ref.release();
        return increment(.{ ref, 2 });
    }
    if (std.mem.eql(u8, operation, "mixed")) {
        const Value = phpz.Mixed(&.{ .null, .int, .string });
        const choose = imports.function("phpz_choose", fn (Value) Value); // fn (struct { Value }) !Value
        const result = try choose(.{.{ .string = bytes }});
        switch (result) {
            .null => ctx.ret(.null, {}),
            .int => |n| ctx.ret(.int, n),
            .string => |s| ctx.ret(.string, s),
        }
        return imports.release(result);
    }
    if (std.mem.eql(u8, operation, "strlen")) return ctx.ret(.int, @intCast(try strlen(.{bytes})));
    if (std.mem.eql(u8, operation, "strtoupper")) return ctx.ret(.str, try strtoupper(.{bytes}));
    if (std.mem.eql(u8, operation, "transform")) {
        const text = (try transform(.{ bytes, .null })).asOptional() orelse return ctx.ret(.null, {});
        return ctx.ret(.str, text);
    }
    if (std.mem.eql(u8, operation, "omitted")) return ctx.ret(.str, try defaults(.{ null, null }));
    if (std.mem.eql(u8, operation, "explicit-null")) return ctx.ret(.str, try defaults(.{ .null, null }));
    if (std.mem.eql(u8, operation, "provided")) return ctx.ret(.str, try defaults(.{ .{ .value = 0 }, null }));
    if (std.mem.eql(u8, operation, "skip-first")) return ctx.ret(.str, try defaults(.{ null, 7 }));
    if (std.mem.eql(u8, operation, "reference")) {
        const increment = imports.function("phpz_increment", fn (*phpz.zend.Reference) void);
        const ref = phpz.zend.Reference.init(.int, 41);
        defer ref.release();
        try increment(.{ref});
        return ctx.ret(.int, try phpz.Zval.raw.as(ref.val(), .int));
    }
    if (std.mem.eql(u8, operation, "later")) return ctx.ret(.int, try later(.{}));
    if (std.mem.eql(u8, operation, "discard")) return discard(.{});
    if (std.mem.eql(u8, operation, "many")) {
        const upper = try strtoupper(.{bytes});
        defer upper.release();
        return ctx.ret(.int, try many(.{ -1, 300, 0.5, true, bytes, .null, 42, upper, 255 }));
    }
    if (std.mem.eql(u8, operation, "entry")) return ctx.ret(.string, (try Item.entry()).name());
    if (std.mem.eql(u8, operation, "new")) return ctx.ret(.object, try Item.new(.{input}));
    if (std.mem.eql(u8, operation, "label")) {
        const item = (try make(.{input})).asOptional() orelse return ctx.ret(.null, {});
        defer item.release();
        return ctx.ret(.str, try label(item, .{null}));
    }
    if (std.mem.eql(u8, operation, "wrong-receiver")) {
        const obj = try imports.Class("stdClass").new(.{});
        defer obj.release();
        return ctx.ret(.str, try label(obj, .{"!"}));
    }
    if (std.mem.eql(u8, operation, "version")) return ctx.ret(.int, try versionId());
    if (std.mem.eql(u8, operation, "get-title")) return ctx.ret(.str, try title());
    if (std.mem.eql(u8, operation, "items")) {
        const values = (try items()).asOptional() orelse return ctx.ret(.null, {});
        return ctx.ret(.array, values);
    }
    if (std.mem.eql(u8, operation, "state")) return ctx.ret(.object, try state());
    if (std.mem.eql(u8, operation, "nullable")) {
        const get = imports.constant("\\ImportTest\\MAYBE", ?i64);
        const number = try get() orelse return ctx.ret(.null, {});
        return ctx.ret(.int, number);
    }
    if (std.mem.eql(u8, operation, "constant-type")) return ctx.ret(.int, try Item.constant("TITLE", i64)());
    if (std.mem.eql(u8, operation, "constant-range")) return ctx.ret(.int, try imports.constant("PHP_VERSION_ID", u8)());
    if (std.mem.eql(u8, operation, "no-class")) _ = try imports.Class("ImportTest\\Missing").entry();
    if (std.mem.eql(u8, operation, "private-ctor")) return ctx.ret(.object, try imports.Class("ImportTest\\Hidden").new(.{}));
    if (std.mem.eql(u8, operation, "abstract")) return imports.Class("ImportTest\\Base").method(.static, "pending", fn () void)(.{});
    if (std.mem.eql(u8, operation, "wrong-kind")) return Item.method(.static, "label", fn () void)(.{});
    if (std.mem.eql(u8, operation, "static-on-object")) {
        const obj = try Item.new(.{bytes});
        defer obj.release();
        return Item.method(.object, "make", fn () void)(obj, .{});
    }
    inline for (.{ "privateMethod", "protectedMethod", "missingMethod" }) |name| {
        if (std.mem.eql(u8, operation, name)) return Item.method(.static, name, fn () void)(.{});
    }
    inline for (.{ "PRIVATE_VALUE", "MISSING_VALUE", "title" }) |name| {
        if (std.mem.eql(u8, operation, name)) return ctx.ret(.int, try Item.constant(name, i64)());
    }
    return error.UnknownImport;
}
