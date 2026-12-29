# PHP extension benchmarks

Three native PHP extensions serve the same API. C uses Zend directly. PHPX
uses the public Swoole PHPX wrappers. PHPZ uses phpz bindings, typed handlers,
and the public array and object helpers.

The primary goal is to detect performance regressions in PHPZ relative to the
Zend C baseline. Track the PHPZ/C time ratio for each workload across revisions
on the same machine and PHP build. A ratio above 1 means PHPZ took longer than C
in that run. An increase from the recorded baseline ratio is the signal to
investigate for a regression. PHPX provides a second extension API comparison.

## Run

Use `--list` to show the case names, operations and comparison ratios. It only
requires PHP CLI and skips downloads, builds, timing and report writes.
The optional `--filter` matches a substring of the case name, just as in a run.

```sh
benchmark/run.sh --list
benchmark/run.sh --list --filter=lookup/ --compare=c,phpz
```

Choose two or three implementations with `--compare`. It accepts `c`, `phpz`
and `phpx` in any order. It applies to listing, builds, correctness checks,
timing, memory, JSON, replay and baseline comparisons. The order of names
does not change the direction of a ratio.

| Selection | Primary ratio | Other ratios in the summary and details |
|---|---|---|
| All three (default) | PHPZ/C | PHPX/C and PHPZ/PHPX |
| `--compare=c,phpz` | PHPZ/C | |
| `--compare=c,phpx` | PHPX/C | |
| `--compare=phpz,phpx` | PHPZ/PHPX | |

Use Linux x86_64 with a 64-bit release build of PHP 8.4 or 8.5, matching
headers and `php-config`, a C compiler and util-linux. PHPZ needs Zig.
PHPX needs C++17, CMake, GMP and MPFR development packages, and curl.
The first PHPX build downloads and verifies Swoole PHPX v2.9.8.
`--compare=c,phpz` skips that download and the C++ build.

```sh
benchmark/run.sh --check
benchmark/run.sh --compare=c,phpz --filter=lookup/ --details
benchmark/run.sh --filter=sum/ --json=/tmp/array-bench.json
benchmark/run.sh --report=/tmp/array-bench.json --compare=phpz,phpx --details
benchmark/run.sh --baseline=/tmp/array-bench.json --filter=sum/ --json=/tmp/next.json
```

Builds stay under `benchmark/.build/`. Set `PHP` and `PHP_CONFIG` together to
select another installation. Set `BENCH_CPU` to select a CPU from the current
affinity mask. The default is the first allowed CPU.

Use `--rounds=6 --target-ms=2` for a smoke run. The default is 36 rounds
with a 50 ms calibration target for the fastest selected implementation.
Choose 6 to 600 rounds, a multiple of two for a pair or six for all three.

### Reading the results

After the result checks, a table lists the primary pair, selected case count,
sampling settings and verdict rules. The environment section shows the recorded
revision, UTC start time, OS, CPU and affinity, RAM, PHP settings and selected
builds. `--report` uses the saved machine information and leaves out optional
fields missing from older reports. The case count and threshold reflect the
current selection.

The default table shows median ns/op. Delta is the median of the
**within-round time ratios** for the primary pair minus one, expressed as
a percentage. A negative delta favors the first implementation in the ratio.

The default threshold is **±1%**. The median determines whether the difference
is large enough to flag. Outside the band, the 95% bootstrap interval must
also confirm the direction. Comparisons use unrounded ratios. Set
`--threshold=N` to a percentage from 0 to 100, including decimals like 2.5.

| Verdict | At the default threshold |
|---|---|
| ⚡ faster | Delta is below −1% and the entire interval is below 0%. |
| ≈ close | Delta is between −1% and +1%, including the endpoints. |
| ? inconclusive | Delta is outside the band and the interval includes 0%. |
| 💩 slower | Delta is above +1% and the entire interval is above 0%. |

A close verdict describes the estimate alone. Check the interval for precision.
For example, a delta of −2% with an interval of [−3%, −0.5%] is faster.
The same delta with an interval of [−4%, +0.1%] is inconclusive.

The summary counts verdicts separately for each selected pair.
The first implementation in each pair is the one being evaluated. Verdicts
are informational. A slow result alone does not cause a nonzero exit.
With `--details`, each case has a timing table (median, mean, sample standard
deviation, minimum, maximum and outliers) and a table of paired comparisons.
Below 100 terminal columns the quality metrics appear below the verdicts.
Set `COLUMNS=80` to request that layout when redirecting output.
Set `NO_COLOR=1` for plain text with ASCII borders and verdict markers
(`F` faster, `=` close, `?` inconclusive, `S` slower). Any nonempty
`NO_COLOR` value, `TERM=dumb` or redirected stdout selects this format.

### Measurement quality

The marker before Delta shows the primary verdict. Outliers gives the count
and percentage of paired ratios outside the Tukey fences. The terminal
highlights this column in yellow when at least 10% of rounds are outliers.
The check uses the unrounded percentage.

`--details` and JSON include a separate quality label for each comparison.
It takes the worse of the two ratings below. The outlier count affects
neither the quality label nor the verdict directly.

| Metric | Good | Fair | Warning |
|---|---:|---:|---:|
| 95% interval half-width (pp) | ≤ 1 | > 1 to 3 | > 3 |
| Median absolute deviation (pp) | ≤ 2 | > 2 to 5 | > 5 |

One percentage point (pp) is 0.01 in ratio units. MAD is the median absolute
distance from the median ratio. Tukey fences use the medians of the lower
and upper halves (excluding an odd middle value). Samples outside 1.5
interquartile ranges below Q1 or above Q3 count as outliers. All samples
remain in the analysis. Inspect warnings and repeat noisy runs before
drawing conclusions.

### Memory

After all timing rounds, each workload runs in six fresh PHP processes per
implementation, balanced across all selected orders. Each worker warms up with 100
operations, resets the Zend peak and runs one more operation using the same
loop and fixtures. The separate memory table shows the median of each metric.

- **Zend peak delta** is the peak Zend-managed usage during that operation
  minus the usage just before it, in bytes. It includes temporary results
  and excludes native allocations outside the Zend memory manager. A zero
  means no observed increase above the starting usage.
- **Process peak RSS** is the Linux process high-water mark through that call,
  including PHP startup, extension loading, fixtures and warmup. The report
  stores `VmHWM` from `/proc/self/status` in KiB and displays MiB. Treat it as a process-level
  observation. It cannot isolate the memory cost of a single extension call.

Unavailable counters display as `n/a`. Neither metric affects timing verdicts.
JSON stores the memory samples and medians under each case's `memory` key.
Replay only uses saved memory data and skips this table for older reports.

### Optional sustained runs and allocation profiling

After a successful build and check, run a single worker on the same CPU
and PHP binary. From the repository root, repeat with `impl=c` for the reference.

```sh
BENCH_CPU=4 benchmark/run.sh --compare=c,phpz --check
impl=zig
taskset -c 4 php -n -d extension="$PWD/benchmark/.build/modules/bench_$impl.so" \
    benchmark/run.php --worker "$impl" callback/factory soak 10000
```

The worker warms up for one batch and times 1,000 more in one request.
The last argument sets operations per batch (default 10,000). Choose a batch
long enough to amortize two clock reads. The nearest-rank p50, p95 and p99
describe **batch averages** in ns/op. Individual slow calls can be hidden.
Zend usage and current RSS are sampled after warmup and every 100 batches,
outside timing. Look for sustained growth after initial page faults. RSS
includes native memory and allocator slack. Neither series counts allocations.

For allocation counts, replace `soak 10000` with a numeric iteration count
and run the PHP command under Valgrind separately from timing. Compare
1,000 and 2,000 iterations of `pipeline`. Including the 20% warmup this adds
1,200 operations. Divide the difference in heap allocation counts by 1,200.
With Zend MM enabled, Valgrind sees system allocations including any arena
growth. With `USE_ZEND_ALLOC=0`, it also sees individual PHP allocations
under a different allocator. Use Callgrind call counts for `_emalloc*` and
`_erealloc*` with Zend MM enabled to identify the actual allocation sites.
Inlined calls may be absent. Keep these diagnostics separate from paired results.

### Saved reports and regressions

`--report=FILE` reads a JSON report without rebuilding or timing. It reuses
the saved intervals and recomputes verdicts at the current threshold (default 1%). Use
`--filter` and `--compare` to select a subset of the recorded cases and
implementations. `--json=NEW_FILE` saves that subset, including the original
paired samples and memory readings. The JSON key for PHPZ is `zig`.
The verdict values are `faster`, `close`, `inconclusive` and `slower`.

`--baseline=FILE` divides the current median ratio by the baseline median
ratio for the primary pair. Each bootstrap draw resamples whole rounds
independently within each session. The baseline must contain both members
of the pair. Cases missing from an older baseline still run. They appear in
`baseline.missing_cases` and are excluded from the regression summary. A
baseline with no shared cases or incomplete samples for a shared case fails.

Use the same CPU, PHP build and compiler settings. Check individual timings
if the denominator implementation changed. The same verdict rules apply to the
change in the primary ratio. The regression threshold defaults to `--threshold`
and can be set separately with `--regression-threshold`.

```sh
benchmark/run.sh --report=/tmp/next.json --baseline=/tmp/array-bench.json --regression-threshold=3
```

## Compiler optimizations

The default suite compares release builds targeting the host x86-64 CPU.

| Implementation | Build settings |
|---|---|
| C | `-O3 -DNDEBUG -march=native` |
| PHPX | CMake `Release` for `libphpx.so`. The library and the benchmark extension both use `-O3 -DNDEBUG -march=native` |
| PHPZ | Zig `-Doptimize=ReleaseFast -Dcpu=native` |

LTO is off for the default comparison. The JSON report includes the compiler
versions and optimization flags.

## Workloads

The 25 cases in the published results retain their names and expressions.
Adding handlers can change code layout and timings even for unchanged loops.
For runtime comparisons, build both revisions with the same benchmark sources.

| Case | What the measurement includes |
|---|---|
| `call` | Empty internal call and PHP loop overhead. Use as a reference for short calls. |
| `callback` | Resolve and invoke a pre-created closure once. PHPZ uses `Callable.callAssumeExclusive()`. |
| `callback/factory` | Resolve a function name, call PHP, create a standard internal object, write its property, return the object through the extension, read and release it. Both callback cases resolve on each call. |
| `method` | Dispatch a method on an existing object and read a typed PHP property. Object construction and native backing fields are outside this test. |
| `method/empty`, `method/update` | Dispatch an empty method, or call a PHP helper that writes and reads a typed property through two methods on a reused instance. |
| `error/value` | Call a PHP helper that requests a negative list size and catches the resulting ValueError. Checks the exception class, not message text. |
| `args/omitted`, `args/null`, `args/int` | Parse four required arguments and vary the fifth. Omission and null yield the same checksum through different call shapes. |
| `args/weak` | Repeat the five-argument checksum with two numeric strings and weak typing. All other expressions use strict typing. |
| `args/variadic` | Count integers in eight mixed positional arguments without building a PHP array. |
| `string/join` | Copy two borrowed strings, including an embedded NUL, into a new string and release it. |
| `array/identity` | Return the shared 1,024-element input array unchanged and release the return value. |
| `array/cow` | Copy the same list, replace index 0 and release the result. C and PHPZ explicitly duplicate it. PHPX separates it on write. |
| `build/16`, `build/1024` | Construct and release a packed list. C and PHPZ use packed builders. PHPX appends to a pre-sized array. |
| `lookup/hit`, `lookup/miss` | Repeatedly look up a fixed, present or absent string key in a 1,024-entry map. |
| `lookup/numeric` | Resolve the string `"511"` to integer index 511 in a packed list. This also changes array layout relative to a string-keyed map. |
| `sum/packed/*`, `sum/map/*` | Sum 16 or 1,024 integer values in packed lists or string-keyed maps. Keys are never read. |
| `sum/holes/1024` | Traverse 768 remaining values after removing every fourth entry from 1,024. Compare per traversal, since element counts differ. |
| `sum/refs/1024` | Sum the same 1,024 integers as the packed case through live references. |
| `sum/mixed/1024` | Sum 256 integers and 256 references while skipping 512 strings and floats. The reference fixtures keep a second owner alive. |
| `string/length`, `string/upper/16`, `string/upper/4k` | Read a 64-byte string length, or uppercase and release a 16-byte or 4 KiB string. |
| `string/split/64` | Split the pipeline's comma-separated record and release the array. |
| `pipeline` | Split, loop in PHP, uppercase 64 fields and sum their lengths. Use the string cases to investigate changes in this end-to-end result. |

Treat each row as one workload. Comparing different rows by subtracting their
medians can confound input layout, call overhead and allocation costs. The suite
compares the same public behavior for each implementation. PHPZ-only options
such as the TSRM cache fast path would need a separate build comparison.
The checks cover the listed inputs. PHPX uses explicit scalar conversions
and can accept numeric strings even from a strict caller. Use C and PHPZ
to investigate strict type rejection.

## Measurement

The three extensions share one PHP stub, one suite of correctness checks,
and one direct-call driver. Every sample starts a new PHP CLI process with
one extension and OPcache and JIT disabled. Each worker prepares just its
selected input. Fixture setup and warmup run
before the monotonic timer starts. Reported time includes the PHP loop and
all calls and return-value handling inside it.

Each round uses one iteration count across the selected implementations.
The two or six possible orders occur equally often. Each case derives its
`case_seed` from `--seed` (default 1) and its name. The order shuffle, each
pair's bootstrap and each baseline comparison have separate random streams.
Filtering or adding another case leaves the schedule for an existing case
unchanged when the implementation set and round count stay the same. Changing
the set changes the possible orders. A fixed seed reproduces the sampling
decisions. Actual timings still depend on the machine and system load.

The 95% intervals use 5,000 bootstrap resamples of whole rounds. Repeat
sessions before interpreting small differences. `benchmark/results/latest.json`
stores the order, timings, iterations, seeds, ratios, intervals, module hashes,
build metadata, quality metrics and optional baseline comparisons.

## Result checks

`benchmark/run.sh --check` builds the selected extensions and checks every
case against the expected value and type in `suite.php` without running the
timing or memory loops. The same check runs before each live benchmark.
`--filter` limits measurements only.

To regenerate the shared PHP arginfo after changing `zig/bench_zig.stub.php`, run
`php tools/php/gen_stub.php benchmark/zig/bench_zig.stub.php` from the repository root.

## Benchmark results (original 25 workloads)

PHPZ was faster than C in 11 of 25 workloads and slower in 6. The other 8 showed no clear difference.

Tested on 2026-12-29 with phpz [`47823b5`](https://github.com/happystraw/phpz/commit/47823b564bb6c18fe8266439d34101240151c0cf)
on an Intel Core i5-10600 (logical CPU 4), Linux x86-64, PHP 8.5.14 NTS,
GCC 16.2.1, Zig 0.17.0 and PHPX v2.9.8 with the release settings above.
OPcache and JIT were disabled.

Each workload ran for 36 rounds with seed 7 and a 50 ms calibration target.
Each of the six execution orders occurred six times. Times are medians in ns/op.
A dash means the median paired ratio falls within [0.99, 1.01] or the 95%
bootstrap confidence interval includes 1. The CLI and JSON report distinguish
`close` from `inconclusive`.

⚡ Faster · — No clear difference · ⏳ Slower

| Workload | C | PHPZ (Zig) | PHPX (C++) | PHPZ / C (95% CI) | PHPZ vs C |
|---|---:|---:|---:|---:|:---:|
| `args/int` | 15.63 | 15.24 | 95.24 | 0.972 [0.964, 0.983] | ⚡ |
| `args/null` | 14.17 | 14.10 | 95.45 | 1.002 [0.974, 1.026] | — |
| `args/omitted` | 13.36 | 13.26 | 84.11 | 0.982 [0.969, 0.996] | ⚡ |
| `array/cow` | 904.58 | 910.62 | 1001.77 | 1.004 [0.988, 1.012] | — |
| `array/identity` | 8.66 | 8.97 | 25.29 | 1.038 [1.028, 1.065] | ⏳ |
| `build/16` | 35.34 | 35.01 | 209.17 | 0.984 [0.959, 1.022] | — |
| `build/1024` | 760.49 | 765.43 | 10269.61 | 1.006 [0.998, 1.016] | — |
| `call` | 5.13 | 5.42 | 10.54 | 1.065 [1.051, 1.073] | ⏳ |
| `callback` | 45.94 | 44.88 | 106.35 | 0.977 [0.966, 0.984] | ⚡ |
| `lookup/hit` | 19.58 | 19.75 | 71.69 | 1.012 [0.988, 1.027] | — |
| `lookup/miss` | 15.87 | 16.49 | 67.27 | 1.033 [1.022, 1.051] | ⏳ |
| `lookup/numeric` | 20.72 | 22.10 | 73.89 | 1.051 [1.036, 1.078] | ⏳ |
| `method` | 30.40 | 31.13 | 49.00 | 1.015 [1.004, 1.048] | ⏳ |
| `pipeline` | 2977.00 | 2986.35 | 6981.74 | 1.005 [0.985, 1.014] | — |
| `string/length` | 7.82 | 8.11 | 34.45 | 1.036 [1.023, 1.050] | ⏳ |
| `string/split/64` | 796.12 | 785.80 | 856.90 | 0.9903 [0.978, 1.025] | — |
| `string/upper/4k` | 192.46 | 191.45 | 229.78 | 0.987 [0.978, 0.998] | ⚡ |
| `string/upper/16` | 19.21 | 18.97 | 48.84 | 0.988 [0.974, 1.009] | — |
| `sum/holes/1024` | 587.27 | 286.99 | 2143.18 | 0.487 [0.484, 0.491] | ⚡ |
| `sum/map/16` | 14.34 | 12.68 | 74.83 | 0.870 [0.865, 0.882] | ⚡ |
| `sum/map/1024` | 495.38 | 309.24 | 2669.99 | 0.660 [0.628, 0.666] | ⚡ |
| `sum/mixed/1024` | 905.20 | 374.71 | 2797.33 | 0.415 [0.410, 0.422] | ⚡ |
| `sum/packed/16` | 15.10 | 13.48 | 77.52 | 0.895 [0.887, 0.904] | ⚡ |
| `sum/packed/1024` | 461.37 | 273.25 | 2572.87 | 0.594 [0.588, 0.597] | ⚡ |
| `sum/refs/1024` | 917.99 | 761.59 | 2963.17 | 0.834 [0.820, 0.838] | ⚡ |
