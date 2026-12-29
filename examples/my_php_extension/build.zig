const std = @import("std");

const Phpz = @import("phpz").Phpz;

const package = @import("build.zig.zon");
const extension_name = @tagName(package.name);
const extension_version = package.version;

pub fn build(b: *std.Build) void {
    const target = b.standardTargetOptions(.{});
    const optimize = b.standardOptimizeOption(.{});

    // PHP build options.
    const shared = b.option(bool, "shared", "Build a shared PHP extension instead of a built-in extension") orelse true;
    const static_tsrmls_cache = b.option(bool, "static-tsrmls-cache", "Use static TSRM caches for ZTS builds") orelse true;
    const tsrmls_cache_tcb_fast_path = b.option(bool, "tsrmls-cache-tcb-fast-path", "Enable direct TCB access to PHP's TSRM cache on supported Linux ZTS builds") orelse false;
    const debug_leak_trace_frames = b.option(usize, "debug-leak-trace-frames", "Maximum stack frames in PHP debug memory leak reports") orelse 3;
    const lto = b.option(bool, "lto", "Enable link time optimization for the extension");
    const php_include_dir = b.option([]const u8, "php-include-dir", "PHP include directory (main/, Zend/, TSRM/, ext/)") orelse "/usr/include/php";
    const php_lib_dir = b.option([]const u8, "php-lib-dir", "Windows only: required PHP SDK library directory containing php8*.lib");
    const windows_zts = b.option(bool, "windows-zts", "Windows only: link against the thread-safe PHP library") orelse false;
    const windows_debug = b.option(bool, "windows-debug", "Windows only: build against a debug PHP SDK") orelse false;
    const libc_file = b.option([]const u8, "libc-file", "Libc paths file for C translation and extension compilation");

    // Initialize phpz and translate PHP headers.
    const phpz_dep = b.dependency("phpz", .{});
    const phpz = Phpz.init(b, phpz_dep, .{
        .translator = .{
            .c_source_file = b.path("my_php_extension.h"),
            .target = target,
            .optimize = optimize,
        },
        .libc_file = if (libc_file) |file| b.graph.cwdRelativePath(file) else null,
        .php_include_dir = b.graph.cwdRelativePath(php_include_dir),
        .php_lib_dir = if (php_lib_dir) |lib_dir| b.graph.cwdRelativePath(lib_dir) else null,
        .windows_zts = windows_zts,
        .windows_debug = windows_debug,
        .shared = shared,
        .static_tsrmls_cache = static_tsrmls_cache,
        .tsrmls_cache_tcb_fast_path = tsrmls_cache_tcb_fast_path,
        .debug_leak_trace_frames = debug_leak_trace_frames,
        .lto = lto,
    });

    // Build the PHP extension library.
    const extension = phpz.addExtension(b, .{
        .name = extension_name,
        .root_module = b.createModule(.{
            .root_source_file = b.path("src/root.zig"),
            .target = target,
            .optimize = optimize,
        }),
    });

    // Pass extension metadata to Zig source.
    const extension_info = b.addOptions();
    extension_info.addOption([:0]const u8, "name", extension_name);
    extension_info.addOption([:0]const u8, "version", extension_version);
    extension_info.addOption(bool, "shared", shared);
    extension.root_module.addOptions("extension_info", extension_info);

    if (shared) {
        // Copy the extension to modules/.
        const extension_file = std.Build.Step.UpdateSourceFiles.create(b);
        var extension_filename: []const u8 = extension_name ++ ".so";
        if (target.result.os.tag == .windows) {
            extension_filename = "php_" ++ extension_name ++ ".dll";
            extension_file.addCopyFileToSource(extension.getEmittedImplib(), "modules/php_" ++ extension_name ++ ".lib");
        }
        extension_file.addCopyFileToSource(extension.getEmittedBin(), b.fmt("modules/{s}", .{extension_filename}));
        b.getInstallStep().dependOn(&extension_file.step);

        // Add PHPT test step.
        const run_tests_step = b.step("run-tests", "Run PHPT tests");
        const test_phpt_cmd = addRunPhpTool(b, phpz_dep.path("tools/php/run-tests.php"), "run-tests.php");
        test_phpt_cmd.addArgs(&.{
            "-q",
            "--show-diff",
            "-d",
            b.fmt("extension=modules/{s}", .{extension_filename}),
        });
        test_phpt_cmd.step.dependOn(b.getInstallStep());
        run_tests_step.dependOn(&test_phpt_cmd.step);
    } else {
        b.installArtifact(extension);
    }

    // Regenerate arginfo only when explicitly requested.
    const gen_stub_step = b.step("gen-stub", "Regenerate arginfo from the PHP stub");
    const gen_stub_cmd = addRunPhpTool(b, phpz_dep.path("tools/php/gen_stub.php"), "build/gen_stub.php");
    gen_stub_cmd.addArg(extension_name ++ ".stub.php");
    gen_stub_step.dependOn(&gen_stub_cmd.step);
}

// Update the project-local tool from the bundle before running it.
fn addRunPhpTool(b: *std.Build, source: std.Build.LazyPath, destination: []const u8) *std.Build.Step.Run {
    const copy = std.Build.Step.UpdateSourceFiles.create(b);
    copy.addCopyFileToSource(source, destination);

    const run = b.addSystemCommand(&.{ "php", destination });
    run.setCwd(b.path("."));
    run.has_side_effects = true;
    run.step.dependOn(&copy.step);
    return run;
}
