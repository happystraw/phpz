const std = @import("std");

pub const Phpz = @import("./build/Phpz.zig");

const BuildOptions = struct {
    php_include_dir: []const u8,
    php_lib_dir: ?[]const u8,
    libc_file: ?[]const u8,
    windows_zts: bool,
    windows_debug: bool,
    target: std.Build.ResolvedTarget,
    optimize: std.lang.Optimize,

    fn getLibCFilePath(self: BuildOptions, b: *std.Build) ?std.Build.LazyPath {
        return if (self.libc_file) |libc_file| b.graph.cwdRelativePath(libc_file) else null;
    }
};

pub fn build(b: *std.Build) void {
    const config = Phpz.Config{
        .root = b.path(""),
        .translate_c = b.dependency("translate_c", .{}),
        .arginfo_checker = addHostTool(b, "check-arginfo", "tools/check_arginfo.zig"),
        .windows_patcher = addHostTool(b, "windows-patcher", "tools/windows_patcher.zig"),
    };
    if (!b.package.isRoot()) {
        b.addNamedLazyPath("translate_c", config.translate_c.path(""));
        b.installArtifact(config.arginfo_checker);
        b.installArtifact(config.windows_patcher);
        return;
    }

    const options = BuildOptions{
        .php_include_dir = b.option([]const u8, "php-include-dir", "PHP include directory (main/, Zend/, TSRM/, ext/)") orelse "/usr/include/php",
        .php_lib_dir = b.option([]const u8, "php-lib-dir", "PHP library search directory (Windows: PHP SDK libraries)"),
        .windows_zts = b.option(bool, "windows-zts", "Windows only: link against the thread-safe PHP library") orelse false,
        .windows_debug = b.option(bool, "windows-debug", "Windows only: build against a debug PHP SDK") orelse false,
        .libc_file = b.option([]const u8, "libc-file", "Libc paths file for C translation and extension compilation"),
        .target = b.standardTargetOptions(.{}),
        .optimize = b.standardOptimizeOption(.{}),
    };

    const mod = createPhpzModule(b, config, options);

    b.setDefaultStep(addCheckStep(b, mod, options));
    addGenerateDocsStep(b, mod, options);
    addTestExamplesStep(b, options);
    addTestStep(b, mod, options);
}

fn addHostTool(b: *std.Build, name: []const u8, source: []const u8) *std.Build.Step.Compile {
    return b.addExecutable(.{
        .name = name,
        .root_module = b.createModule(.{
            .root_source_file = b.path(source),
            .target = b.graph.host,
            .optimize = .fast,
        }),
    });
}

fn createPhpzModule(b: *std.Build, config: Phpz.Config, options: BuildOptions) *std.Build.Module {
    return Phpz.initInner(b, config, .{
        .translator = .{
            .c_source_file = b.path("build/phpz.h"),
            .target = options.target,
            .optimize = options.optimize,
        },
        .libc_file = options.getLibCFilePath(b),
        .php_include_dir = b.graph.cwdRelativePath(options.php_include_dir),
        .php_lib_dir = if (options.php_lib_dir) |d| b.graph.cwdRelativePath(d) else null,
        .windows_zts = options.windows_zts,
        .windows_debug = options.windows_debug,
    }).mod;
}

fn addCheckStep(b: *std.Build, mod: *std.Build.Module, options: BuildOptions) *std.Build.Step {
    const lib_check = b.addLibrary(.{
        .name = "phpz",
        .root_module = mod,
    });
    lib_check.setLibCFile(options.getLibCFilePath(b));
    const check = b.step("check", "Check that phpz builds correctly");
    check.dependOn(&lib_check.step);
    return check;
}

fn addGenerateDocsStep(b: *std.Build, mod: *std.Build.Module, options: BuildOptions) void {
    const site_step = b.step("docs", "Build the Zine site with the Zig library API reference");

    // Generate docs for main library (src/root.zig)
    const doc_obj = b.addObject(.{
        .name = "phpz",
        .root_module = mod,
    });
    doc_obj.setLibCFile(options.getLibCFilePath(b));

    const site = b.addSystemCommand(&.{ "zine", "release", "--force" });
    site.setCwd(b.path("docs"));
    for ([_][]const u8{ "index.html", "main.js", "main.wasm", "sources.tar" }) |file| {
        site.addArg(b.fmt("--build-asset=api/{s}", .{file}));
        site.addFileArg(doc_obj.getEmittedDocs().path(b, file));
        site.addArg(b.fmt("--install-always=phpz/api/{s}", .{file}));
    }
    site_step.dependOn(&site.step);
}

fn addTestStep(b: *std.Build, mod: *std.Build.Module, options: BuildOptions) void {
    const test_lib = b.addTest(.{
        .root_module = mod,
    });
    test_lib.setLibCFile(options.getLibCFilePath(b));
    // PHP/Zend symbols are supplied by the PHP host, so these library tests
    // only check compilation. Runtime assertions belong in the example PHPTs.
    const step = b.step("test", "Compile library tests and run standalone tool tests");
    step.dependOn(&test_lib.step);

    for ([_][]const u8{
        "tools/check_arginfo.zig",
        "tools/windows_patcher.zig",
    }) |path| {
        const tool_tests = b.addTest(.{
            .name = b.fmt("{s}-tests", .{std.Io.Dir.path.stem(path)}),
            .root_module = b.createModule(.{
                .root_source_file = b.path(path),
                .target = b.graph.host,
                .optimize = options.optimize,
            }),
        });
        step.dependOn(&b.addRunArtifact(tool_tests).step);
    }
}

fn addTestExamplesStep(b: *std.Build, options: BuildOptions) void {
    const step = b.step("test-examples", "Run example tests for phpz");
    const examples = [_][]const u8{
        "skeleton",
        "my_php_extension",
    };
    inline for (examples) |test_example| {
        const test_cmd = b.addSystemCommand(&[_][]const u8{ "zig", "build", "run-tests" });
        test_cmd.addArg(b.fmt("-Dphp-include-dir={s}", .{options.php_include_dir}));
        test_cmd.addArg(b.fmt("-Doptimize={s}", .{@tagName(options.optimize)}));
        if (options.libc_file) |libc_file| {
            const absolute_path = std.Io.Dir.path.resolveAlloc(b.allocator, &.{libc_file}) catch @panic("OOM");
            test_cmd.addArg(b.fmt("-Dlibc-file={s}", .{absolute_path}));
        }
        if (!options.target.query.isNativeTriple()) {
            test_cmd.addArg(b.fmt("-Dtarget={f}", .{std.fmt.alt(&options.target.query, .printZigTriple)}));
        }
        if (options.target.result.os.tag == .windows) {
            if (options.php_lib_dir) |lib_dir| {
                test_cmd.addArg(b.fmt("-Dphp-lib-dir={s}", .{lib_dir}));
            }
            test_cmd.addArg(b.fmt("-Dwindows-zts={}", .{options.windows_zts}));
            test_cmd.addArg(b.fmt("-Dwindows-debug={}", .{options.windows_debug}));
        }
        test_cmd.setCwd(b.path("examples").join(b.allocator, test_example) catch unreachable);
        step.dependOn(&test_cmd.step);
    }
}
