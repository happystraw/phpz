# Custom SAPI

[custom-sapi](src/main.zig) embeds PHP, executes files or `-r` code and
registers the built-in function `custom_sapi_greeting(): string`.

## SAPI lifecycle

[main.zig](src/main.zig) starts PHP, runs one request and shuts PHP down.
`custom_sapi.withRequest` manages the indented calls. The last three calls run via `defer`.

```text
phpz API                                   PHP runtime               Extensions
phpz.tsrm.startup()
zend.signal.startup()
Sapi.init(...)                          -> sapi_startup()
custom_sapi.startup(&addon_module)      -> php_module_startup()   -> MINIT
custom_sapi.withRequest(&backend, ..., execute, .{source})
  |-- Sapi.setContext(backend)          -> SG(server_context) = backend
  |-- sapi.request.startup()            -> php_request_startup()  -> RINIT
  |-- execute(source)
  |     |-- phpz.tryEval(...)           -> zend_eval_stringl()
  |     or
  |     '-- phpz.tryExecuteScript(file) -> php_execute_script()
  |
  |     During execution and request shutdown
  |     Backend.write <- ub_write <- PHP output
  |
  |-- sapi.request.shutdown()           -> php_request_shutdown() -> RSHUTDOWN
  '-- Sapi.setContext(null)             -> SG(server_context) = NULL
custom_sapi.shutdown()                  -> php_module_shutdown()  -> MSHUTDOWN
custom_sapi.deinit()                    -> sapi_shutdown()
phpz.tsrm.shutdown()
```

PHP invokes registered extension hooks. `custom_sapi_app` defines none.

`ub_write` uses the backend bound to `SG(server_context)`. Read `backend.output`
after `custom_sapi.withRequest` returns to include output from shutdown functions.

## Build

Match PHP embed headers and libraries by architecture, libc, thread safety
(NTS/ZTS) and debug configuration. The default linkage is static (`libphp.a`
on Unix, `php8embed.lib` on Windows).

### Static PHP with SPC v3

Run from the SPC checkout.

```sh
php bin/spc build:php bcmath --build-embed
php bin/spc spc-config bcmath --with-packages=php --libs-only-deps
```

Add `--enable-zts` for ZTS. Use an MSVC developer shell on Windows.
For Alpine Docker builds, export `buildroot` and use `bin/spc-alpine-docker`.

### Host executable

Run from `examples/custom_sapi`. Pass each dependency from `spc-config` via
`-Dlink-lib=NAME` or `-Dlink-framework=NAME`.

```sh
zig build install run-tests \
  -Dphp-include-dir=/path/to/php/include/php \
  -Dphp-lib-dir=/path/to/php/lib
./zig-out/bin/custom-sapi hello.php
./zig-out/bin/custom-sapi -r 'echo custom_sapi_greeting(), PHP_EOL;'
```

| Option | Purpose |
| --- | --- |
| `-Dshared=true` | Link shared PHP. On Unix, configure PHP with `--enable-embed=shared`. On Windows, place matching DLLs beside the executable. |
| `-Dtarget=...` | Match the PHP target, e.g. `x86_64-linux-musl` or `x86_64-windows-msvc`. |
| `-Dwindows-zts=true`, `-Dwindows-debug=true` | Match the Windows PHP build. |
| `-Dlibc-file=...` | Set libc and SDK paths. |
| `-Dforce-undefined-symbol=NAME` | Retain a static library symbol. Repeat as needed. |

SPC static builds on Windows use the PHP source tree as `php-include-dir`.
See the [CI script](../../.github/scripts/test-sapi.sh) for platform linker flags.

## Request result

- `result.failure` records a callback error, `error.PhpException` or `error.ZendBailout`.
  PHP still reports pending exceptions when the callback returns another error.
- `result.exit_status` is the PHP exit code after request shutdown.
- `result.succeeded()` requires `failure == null` and `exit_status == .ok`.
  Check `backend.output_error` separately, including after shutdown writes.

A Zend bailout can bypass `defer` in the callback and skip `deactivate`.
Keep mandatory cleanup in the host. If request startup or shutdown fails,
stop all workers and keep the backend and borrowed strings alive through PHP teardown.

## Script execution

| Input | API | PHP behavior |
| --- | --- | --- |
| `-r` code without `<?php` | `phpz.tryEval` | Leaves exceptions and exit signals pending for `withRequest`. |
| File | `phpz.tryExecuteScript` | Reports exceptions internally. Even `exit(0)` can return `error.ScriptExecutionFailed`. |

[execute](src/main.zig) checks both the exit status and `CG(unclean_shutdown)`
before accepting a script failure as `exit(0)`. It releases the primary
`zend.FileHandle` before request shutdown.

## Tests

`zig build run-tests` runs both suites.

- [run.php](tests/run.php) requires `php` on `PATH` and checks stdout, stderr and exit status.
- [requests.zig](tests/requests.zig) checks metadata, sequential requests, rejection of nested requests, ZTS isolation, error propagation and startup failure.

After editing [custom_sapi.stub.php](custom_sapi.stub.php), run
`zig build gen-stub`, update the Zig bindings and rebuild.
