const std = @import("std");
const phpz = @import("phpz");
const expect = std.testing.expect;
const expectError = std.testing.expectError;
const expectEqualStrings = std.testing.expectEqualStrings;

const Backend = struct {
    output: std.ArrayList(u8) = .empty,
    starts: usize = 0,
    stops: usize = 0,
    fail_startup: bool = false,
    fail_write: bool = false,
    log_count: usize = 0,

    fn write(self: *Backend, bytes: []const u8) !void {
        if (self.fail_write) return error.OutputFailed;
        try self.output.appendSlice(std.heap.page_allocator, bytes);
    }

    fn activate(self: *Backend) !void {
        self.starts += 1;
        if (self.fail_startup) return error.Rejected;
    }

    fn deactivate(self: *Backend) !void {
        self.stops += 1;
    }

    fn log(self: *Backend, _: []const u8, _: i32) void {
        self.log_count += 1;
    }
};

const Sapi = phpz.sapi.Sapi(Backend, .{
    .name = "request_tests",
    .ub_write = Backend.write,
    .activate = Backend.activate,
    .deactivate = Backend.deactivate,
    .log_message = Backend.log,
});

fn empty() void {}

fn worker(host: *const Sapi, ok: *bool) void {
    phpz.tsrm.initThread();
    defer phpz.tsrm.freeThread();
    var backend: Backend = .{};
    defer backend.output.deinit(std.heap.page_allocator);
    const result = host.withRequest(&backend, .{}, second, .{}) catch return;
    ok.* = result.succeeded() and Sapi.context() == null and std.mem.eql(u8, backend.output.items, "0");
}

fn first(host: *const Sapi, backend: *Backend) !void {
    const info = phpz.globals.sapi().requestInfo();
    try expectEqualStrings("GET", info.method().?);
    try expectEqualStrings("/first", info.requestUri().?);
    try expectEqualStrings("/index.php", info.pathTranslated().?);
    try expectEqualStrings("text/plain", info.contentType().?);
    try expect(info.contentLength() == 4);
    var nested: Backend = .{};
    try expectError(error.RequestAlreadyActive, host.withRequest(&nested, .{}, empty, .{}));
    if (phpz.c.USING_ZTS != 0) {
        var ok = false;
        const thread = try std.Thread.spawn(.{}, worker, .{ host, &ok });
        thread.join();
        try expect(ok);
    }
    try expect(Sapi.context() == backend and nested.starts == 0);
    try expectEqualStrings("/first", info.requestUri().?);
    try phpz.tryEval(
        \\http_response_code(404);
        \\echo $_GET['key'];
        \\register_shutdown_function(static function () { echo '|shutdown'; });
        \\exit(7);
    , null, "first");
}

fn second() !void {
    try expect(phpz.globals.sapi().headers().status() == .ok);
    try phpz.tryEval("echo count($_GET);", null, "second");
}

fn fail() !void {
    try phpz.tryEval("register_shutdown_function(static function () { echo '|cleanup'; });", null, "cleanup");
    return error.HostFailure;
}

fn throwException() !void {
    try phpz.tryEval("throw new Exception('test');", null, "throw");
}

fn mapException(code: []const u8) !void {
    phpz.tryEval(code, null, "map") catch |err| switch (err) {
        error.PhpException, error.UnwindExit => return error.HostFailure,
        else => return err,
    };
}

fn writeOnShutdown() !void {
    try phpz.tryEval("register_shutdown_function(static function () { echo 'shutdown'; });", null, "shutdown");
}

fn raise() void {
    phpz.zend.bailout.raise();
}

fn checkCleared() !void {
    try expect(Sapi.context() == null);
    const info = phpz.globals.sapi().requestInfo();
    try expect(info.method() == null and info.requestUri() == null and info.pathTranslated() == null);
    try expect(info.queryString() == null and info.contentType() == null and info.contentLength() == 0);
}

pub fn main() !void {
    var backend: Backend = .{};
    defer backend.output.deinit(std.heap.page_allocator);
    var other: Backend = .{};
    defer other.output.deinit(std.heap.page_allocator);
    try phpz.tsrm.startup();
    defer phpz.tsrm.shutdown();
    phpz.zend.signal.startup();
    var host = Sapi.init(.{ .ini_ignore = true, .ini_entries = "display_errors=0\nlog_errors=1\n" });
    defer host.deinit();
    try host.startup(null);
    defer host.shutdown();

    const initial = try host.withRequest(&backend, .{
        .method = "GET",
        .request_uri = "/first",
        .path_translated = "/index.php",
        .query_string = "key=body",
        .content_type = "text/plain",
        .content_length = 4,
    }, first, .{ &host, &backend });
    try expect(initial.failure == null and @backingInt(initial.exit_status) == 7);
    try expectEqualStrings("body|shutdown", backend.output.items);
    try checkCleared();
    try expect((try host.withRequest(&backend, .{}, second, .{})).succeeded());
    try expectEqualStrings("body|shutdown0", backend.output.items);

    try expect((try host.withRequest(&other, .{}, second, .{})).succeeded());
    try expectEqualStrings("0", other.output.items);
    try expect(other.starts == 1 and other.stops == 1);
    try checkCleared();

    const mapped = try host.withRequest(&other, .{}, mapException, .{"throw new Exception('test');"});
    try expect(mapped.failure.? == error.HostFailure);
    try expect(mapped.exit_status != .ok and other.log_count != 0);
    try checkCleared();

    const exited = try host.withRequest(&other, .{}, mapException, .{"exit(4);"});
    try expect(exited.failure.? == error.HostFailure and @backingInt(exited.exit_status) == 4);
    try checkCleared();

    other.fail_write = true;
    const logs = other.log_count;
    const output = try host.withRequest(&other, .{}, writeOnShutdown, .{});
    try expect(output.succeeded() and other.log_count > logs);
    try expectEqualStrings("0", other.output.items);
    try checkCleared();

    const failed = try host.withRequest(&backend, .{}, fail, .{});
    try expect(failed.failure.? == error.HostFailure and !failed.succeeded());
    try expectEqualStrings("body|shutdown0|cleanup", backend.output.items);
    try checkCleared();
    const thrown = try host.withRequest(&backend, .{}, throwException, .{});
    try expect(thrown.failure.? == error.PhpException);
    try checkCleared();
    const bailed = try host.withRequest(&backend, .{}, raise, .{});
    try expect(bailed.failure.? == error.ZendBailout);
    try checkCleared();
    try expect((try host.withRequest(&backend, .{}, empty, .{})).succeeded());
    try expect(backend.starts == 6 and backend.stops == 6);

    // Startup failure must be the last case. The host tears down PHP without retrying.
    backend.fail_startup = true;
    try expectError(error.RequestStartupFailed, host.withRequest(&backend, .{ .method = "GET" }, empty, .{}));
    try checkCleared();
    try expect(backend.starts == 7 and backend.stops == 6);
}
