# PHP extension benchmarks

Four native PHP extensions serve the same API. C uses Zend directly. PHPX
uses the public Swoole PHPX wrappers. PHPZ uses phpz bindings, typed handlers,
and the public array and object helpers. The [ext-php-rs](https://github.com/extphprs/ext-php-rs)
implementation uses the crate's function and class macros and Zend types.

The primary goal is to detect performance regressions in PHPZ relative to the
Zend C baseline. Track the PHPZ/C time ratio for each workload across revisions
on the same machine and PHP build. A ratio above 1 means PHPZ took longer than C
in that run. An increase from the recorded baseline ratio is the signal to
investigate for a regression. PHPX and ext-php-rs provide additional extension API comparisons.

## Run

Use `--list` to show the case names, operations and comparison ratios. It only
requires PHP CLI and skips downloads, builds, timing and report writes.
The optional `--filter` matches a substring of the case name, just as in a run.

```sh
benchmark/run.sh --list
benchmark/run.sh --list --filter=lookup/ --compare=c,phpz
```

Use `--compare` to select two to four implementations from `c`, `phpz`, `phpx`
and `ext-php-rs`. All four run by default. Selection applies
to listing, builds, correctness checks, timing, memory, JSON, replay and
baseline comparisons.

The summary and details show every selected pair in this order. The first
available pair is the primary ratio, regardless of the order of CLI names.

| Priority | Ratio | Select just this pair |
|---|---|---|
| 1 | PHPZ/C | `--compare=c,phpz` |
| 2 | PHPX/C | `--compare=c,phpx` |
| 3 | PHPZ/PHPX | `--compare=phpz,phpx` |
| 4 | ext-php-rs/C | `--compare=c,ext-php-rs` |
| 5 | PHPZ/ext-php-rs | `--compare=phpz,ext-php-rs` |
| 6 | PHPX/ext-php-rs | `--compare=phpx,ext-php-rs` |

Use Linux x86_64 with a 64-bit release build of PHP 8.4 or 8.5, matching
headers and `php-config`, a C compiler and util-linux. PHPZ needs Zig.
PHPX needs C++17, CMake, GMP and MPFR development packages, and curl.
The first PHPX build downloads and verifies Swoole PHPX v2.9.8.
ext-php-rs needs stable Rust with Cargo, Clang and libclang development files.
Cargo uses the committed lockfile for ext-php-rs 0.17.4 and its dependencies.
Only selected extensions need their toolchains. Use `--compare=c,phpz,phpx`
to run the previous three-way suite without ext-php-rs.

```sh
benchmark/run.sh --check
benchmark/run.sh --compare=phpz,ext-php-rs --filter=call --details
benchmark/run.sh --compare=c,phpz --filter=lookup/ --details
benchmark/run.sh --filter=sum/ --json=/tmp/array-bench.json
benchmark/run.sh --report=/tmp/array-bench.json --compare=phpz,phpx --details
benchmark/run.sh --baseline=/tmp/array-bench.json --filter=sum/ --json=/tmp/next.json
```

Builds stay under `benchmark/.build/`. Set `PHP` and `PHP_CONFIG` together to
select another installation. Set `BENCH_CPU` to select a CPU from the current
affinity mask. The default is the first allowed CPU.

Use `--rounds=8 --target-ms=2` for a four-way smoke run. The default is 36 rounds
with a 50 ms calibration target for the fastest selected implementation.
Choose 6 to 600 rounds in multiples of 2 for two implementations, 6 for
three or 4 for four. The shortest four-way run takes 8 rounds.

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
The quality metrics appear below the verdicts on narrow terminals. The
side-by-side layout needs 100 columns, or up to 106 with ext-php-rs.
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

After timing, each workload runs in fresh PHP processes, balanced across
the selected orders. Each implementation gets eight probes in a four-way run
and six in a two- or three-way run. Each worker warms up with 100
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

### Saved reports and regressions

`--report=FILE` reads a JSON report without rebuilding or timing. It reuses
the saved intervals and recomputes verdicts at the current threshold (default 1%). Use
`--filter` and `--compare` to select a subset of the recorded cases and
implementations. `--json=NEW_FILE` saves that subset, including the original
paired samples and memory readings. The JSON keys are `c`, `zig` (PHPZ), `phpx` and `rust` (ext-php-rs).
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
| ext-php-rs | Cargo `--release --locked` with `-C target-cpu=native` and `lto = "off"` |

LTO is off for the default comparison. The JSON report includes the compiler
versions and optimization flags.

## Workloads

The original 18 case names remain stable for saved reports. Seven additional
cases isolate operations previously covered only as part of a larger workload.

| Case | What the measurement includes |
|---|---|
| `call` | Empty internal call and PHP loop overhead. Use as a reference for short calls. |
| `callback` | Resolve and invoke a pre-created closure once. PHPZ uses `Callable.callAssumeExclusive()`. |
| `method` | Dispatch a method on an existing object and read a typed PHP property. Object construction and native backing fields are outside this test. |
| `args/omitted`, `args/null`, `args/int` | Parse four required arguments and vary the fifth. Omission and null yield the same checksum through different call shapes. |
| `array/identity` | Return the shared 1,024-element input array unchanged and release the return value. |
| `array/cow` | Copy the same list, replace index 0 and release the result. C, PHPZ and ext-php-rs explicitly duplicate it. PHPX separates it on write. |
| `build/16`, `build/1024` | Construct and release a packed list. C and PHPZ use packed builders. PHPX and ext-php-rs append to pre-sized arrays. |
| `lookup/hit`, `lookup/miss` | Repeatedly look up a fixed, present or absent string key in a 1,024-entry map. |
| `lookup/numeric` | Resolve the string `"511"` to integer index 511 in a packed list. This also changes array layout relative to a string-keyed map. |
| `sum/packed/*`, `sum/map/*` | Sum 16 or 1,024 integer values in packed lists or string-keyed maps. PHPZ uses `Array.eachValue()`. In ext-php-rs 0.17.4, `ZendHashTable::values()` iterates over key-value pairs and discards each key. |
| `sum/holes/1024` | Traverse 768 remaining values after removing every fourth entry from 1,024. Compare per traversal, since element counts differ. |
| `sum/refs/1024` | Sum the same 1,024 integers as the packed case through live references. |
| `sum/mixed/1024` | Sum 256 integers and 256 references while skipping 512 strings and floats. The reference fixtures keep a second owner alive. |
| `string/length`, `string/upper/16`, `string/upper/4k` | Read a 64-byte string length, or uppercase and release a 16-byte or 4 KiB ASCII string. PHPZ uses `toUpperFast()`. |
| `string/split/64` | Split the pipeline's comma-separated record and release the array. |
| `pipeline` | Split, loop in PHP, uppercase 64 fields and sum their lengths. Use the string cases to investigate changes in this end-to-end result. |

Treat each row as one workload. Comparing different rows by subtracting their
medians can confound input layout, call overhead and allocation costs. The suite
compares the same public behavior for each implementation. PHPZ-only options
such as the TSRM cache fast path would need a separate build comparison.

## Measurement

C, PHPX and PHPZ share one PHP stub. ext-php-rs generates argument types from
the Rust signatures. All four share one suite of correctness checks and
one direct-call driver. Every sample starts a new PHP CLI process with
one extension and OPcache and JIT disabled. Each worker prepares just its
selected input. Fixture setup and warmup run
before the monotonic timer starts. Reported time includes the PHP loop and
all calls and return-value handling inside it.

Each round uses one iteration count across the selected implementations.
For two or three implementations every permutation occurs equally often.
For four, a balanced Latin square uses four orders. Each implementation
occupies every position once per block and immediately precedes every
other implementation once. The driver shuffles the combined orders before
timing. Each case derives its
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

## Benchmark results

These historical results predate ext-php-rs support. To select the same three
extensions, use `--compare=c,phpz,phpx`.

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
