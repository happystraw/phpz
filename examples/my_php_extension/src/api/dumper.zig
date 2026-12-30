const phpz = @import("phpz");

/// PHP: MyPHPExt\Dumper::dump(mixed ...$values): void
pub fn dump(args: phpz.Variadic) !void {
    try args.check(.positional_only);
    for (args.positional) |*zv| {
        try dumpValue(.from(zv), 0);
    }
}

// Stop rendering if a PHP output handler throws.
fn write(bytes: []const u8) phpz.exception.Error!void {
    _ = phpz.output.write(bytes);
    try phpz.exception.check();
}

fn print(fmt: [:0]const u8, args: anytype) phpz.exception.Error!void {
    _ = phpz.printf(fmt, args);
    try phpz.exception.check();
}

fn dumpValue(input: *phpz.Zval, depth: usize) phpz.exception.Error!void {
    // A write can invoke a PHP handler that replaces the value being printed.
    var owned: phpz.c.zval = undefined;
    phpz.Zval.raw.copy(&owned, input.ptr());
    const value = phpz.Zval.from(&owned);
    const result = renderValue(value, depth);
    // Releasing the last reference can run a PHP destructor.
    value.release();
    try phpz.exception.check();
    return result;
}

fn renderValue(value: *phpz.Zval, depth: usize) phpz.exception.Error!void {
    try indent(depth);
    switch (value.kind()) {
        .null => try write("NULL\n"),
        .bool => try write(if (value.asUnchecked(.bool)) "bool(true)\n" else "bool(false)\n"),
        .int => try print("int(%ld)\n", .{value.asUnchecked(.int)}),
        .float => try print("float(%f)\n", .{value.asUnchecked(.float)}),
        .string => {
            const text = value.asUnchecked(.string);
            try print("string(%zu) \"", .{text.len});
            try write(text);
            try write("\"\n");
        },
        .array => {
            const array = value.asUnchecked(.array);
            try print("array(%zu) {\n", .{array.len()});

            var iterator = array.fastIterator();
            while (iterator.next()) |entry| {
                try indent(depth + 1);
                switch (entry.key) {
                    .int => |index| try print("[%ld] =>\n", .{index}),
                    .str => |key| {
                        try write("[\"");
                        try write(key.slice());
                        try write("\"] =>\n");
                    },
                }
                try dumpValue(.from(entry.value), depth + 1);
            }

            try indent(depth);
            try write("}\n");
        },
        .reference => {
            try write("&");
            try dumpValue(.from(value.asUnchecked(.reference).val()), 0);
        },
        .resource => try print("resource(%d)\n", .{value.asUnchecked(.resource).handle()}),
        .object => {
            const object = value.asUnchecked(.object);
            if (object.isEnum()) return dumpEnum(object);

            const properties = try object.properties();
            // Keep the iterated table alive if a handler modifies the object.
            if (properties) |props| props.addref();
            defer if (properties) |props| props.release();

            try write("class ");
            try write(object.class().name());
            try print("#%u (%zu) {\n", .{
                object.handle(),
                if (properties) |props| props.len() else 0,
            });

            if (properties) |props| {
                var iterator = props.fastIterator();
                while (iterator.next()) |entry| {
                    try indent(depth + 1);
                    switch (entry.key) {
                        .int => |index| try print("[%ld]", .{index}),
                        .str => |name| try printPropertyVisibility(name),
                    }
                    try write(" =>\n");

                    const property = phpz.Zval.from(entry.value);
                    const raw = if (property.is(.indirect))
                        property.asUnchecked(.indirect)
                    else
                        entry.value;
                    try dumpValue(.from(raw), depth + 1);
                }
            }

            try indent(depth);
            try write("}\n");
        },
        else => try print("<unhandled %s>\n", .{@tagName(value.kind()).ptr}),
    }
}

fn dumpEnum(object: *phpz.zend.Object) phpz.exception.Error!void {
    try write("enum ");
    try write(object.class().name());
    try write(" { ");
    try write(object.enumCaseName());
    switch (object.enumBackingType()) {
        .int => {
            const backing = phpz.Zval.raw.asUnchecked(object.enumCaseValue().?, .int);
            try print(" = %ld", .{backing});
        },
        .string => {
            try write(" = \"");
            try write(phpz.Zval.raw.asUnchecked(object.enumCaseValue().?, .string));
            try write("\"");
        },
        else => {},
    }
    try write(" }\n");
}

fn indent(depth: usize) phpz.exception.Error!void {
    for (0..depth) |_| try write("  ");
}

fn printPropertyVisibility(key: *phpz.zend.String) phpz.exception.Error!void {
    const property = phpz.zend.property_name.unmangle(key) orelse {
        try write("public $");
        return write(key.slice());
    };
    try write(switch (property.scope) {
        .public => "public $",
        .protected => "protected $",
        .private => "private $",
    });
    try write(property.name);
}

pub const Class = phpz.ClassDecl("MyPHPExt\\Dumper", .{
    .methods = .{ .dump = dump },
});
