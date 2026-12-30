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

Against C, PHPZ was faster in 10 workloads and slower in 10. The other 5 showed
no clear difference. PHPZ was faster than both PHPX and ext-php-rs in all 25
workloads.

[Benchmark source at `a131585`](https://github.com/happystraw/phpz/commit/a131585da31e9055fde1c4899c97bc1298c24432)

The tests ran on an Intel Core i5-10600 (logical CPU 4), Linux x86-64, PHP 8.5.14 NTS,
GCC 16.2.1, Zig 0.17.0, PHPX v2.9.8, rustc 1.101.0 and ext-php-rs v0.17.4.
OPcache and JIT were disabled.

```sh
BENCH_CPU=4 benchmark/run.sh --rounds=36 --target-ms=50 --seed=7 --threshold=1
```

Each of the four execution orders occurred nine times per workload.
Times are medians in ns/op. The last three columns show the median of the
paired time ratios and the 95% bootstrap confidence interval. A dash means
the median ratio falls within [0.99, 1.01] or the interval includes 1.
Verdicts use unrounded values.

⚡ PHPZ faster · — No clear difference · ⏳ PHPZ slower

| Workload | C | PHPZ (Zig) | PHPX (C++) | ext-php-rs (Rust) | PHPZ / C (95% CI) | PHPZ / PHPX (95% CI) | PHPZ / ext-php-rs (95% CI) |
|---|---:|---:|---:|---:|---:|---:|---:|
| `args/int` | 16.21 | 15.71 | 100.74 | 56.96 | 0.973 [0.961, 0.994] ⚡ | 0.157 [0.154, 0.160] ⚡ | 0.276 [0.272, 0.280] ⚡ |
| `args/null` | 15.17 | 15.37 | 104.52 | 65.34 | 1.018 [1.006, 1.031] ⏳ | 0.147 [0.145, 0.151] ⚡ | 0.238 [0.234, 0.240] ⚡ |
| `args/omitted` | 14.13 | 14.52 | 91.11 | 49.02 | 1.019 [1.00043, 1.040] ⏳ | 0.161 [0.158, 0.165] ⚡ | 0.299 [0.293, 0.303] ⚡ |
| `array/cow` | 945.68 | 951.78 | 1052.93 | 1029.70 | 1.002 [0.993, 1.013] — | 0.902 [0.891, 0.911] ⚡ | 0.917 [0.904, 0.936] ⚡ |
| `array/identity` | 9.16 | 9.03 | 27.34 | 26.38 | 0.997 [0.985, 1.003] — | 0.336 [0.330, 0.340] ⚡ | 0.342 [0.337, 0.349] ⚡ |
| `build/16` | 36.56 | 35.41 | 223.12 | 256.82 | 0.960 [0.951, 0.989] ⚡ | 0.159 [0.157, 0.161] ⚡ | 0.139 [0.137, 0.141] ⚡ |
| `build/1024` | 809.78 | 822.33 | 10929.08 | 13699.36 | 1.011 [1.003, 1.023] ⏳ | 0.0754 [0.0746, 0.0760] ⚡ | 0.0597 [0.0591, 0.0606] ⚡ |
| `call` | 5.37 | 5.67 | 10.95 | 17.30 | 1.052 [1.038, 1.061] ⏳ | 0.518 [0.512, 0.525] ⚡ | 0.325 [0.324, 0.327] ⚡ |
| `callback` | 47.35 | 46.99 | 108.68 | 151.37 | 0.994 [0.985, 1.009] — | 0.433 [0.430, 0.438] ⚡ | 0.313 [0.307, 0.315] ⚡ |
| `lookup/hit` | 19.86 | 20.01 | 72.88 | 61.32 | 1.011 [0.998, 1.023] — | 0.275 [0.273, 0.279] ⚡ | 0.327 [0.324, 0.331] ⚡ |
| `lookup/miss` | 16.46 | 17.18 | 68.53 | 57.16 | 1.041 [1.029, 1.056] ⏳ | 0.252 [0.248, 0.253] ⚡ | 0.301 [0.297, 0.304] ⚡ |
| `lookup/numeric` | 21.56 | 22.58 | 76.84 | 59.86 | 1.049 [1.042, 1.057] ⏳ | 0.294 [0.291, 0.296] ⚡ | 0.376 [0.372, 0.382] ⚡ |
| `method` | 31.81 | 32.81 | 50.70 | 147.02 | 1.039 [1.021, 1.051] ⏳ | 0.647 [0.632, 0.659] ⚡ | 0.227 [0.220, 0.230] ⚡ |
| `pipeline` | 3133.18 | 3171.85 | 7422.70 | 8140.83 | 1.015 [1.001, 1.036] ⏳ | 0.430 [0.422, 0.435] ⚡ | 0.389 [0.386, 0.394] ⚡ |
| `string/length` | 8.07 | 8.50 | 36.45 | 27.98 | 1.042 [1.029, 1.055] ⏳ | 0.235 [0.229, 0.239] ⚡ | 0.304 [0.298, 0.309] ⚡ |
| `string/split/64` | 857.16 | 847.42 | 914.60 | 1651.09 | 0.996 [0.974, 1.027] — | 0.933 [0.913, 0.947] ⚡ | 0.516 [0.505, 0.522] ⚡ |
| `string/upper/4k` | 205.97 | 108.72 | 243.83 | 210.85 | 0.525 [0.517, 0.541] ⚡ | 0.447 [0.437, 0.451] ⚡ | 0.515 [0.508, 0.524] ⚡ |
| `string/upper/16` | 19.94 | 20.45 | 51.28 | 56.21 | 1.018 [1.01005, 1.028] ⏳ | 0.401 [0.392, 0.404] ⚡ | 0.365 [0.362, 0.370] ⚡ |
| `sum/holes/1024` | 601.71 | 388.82 | 2220.48 | 16522.84 | 0.636 [0.628, 0.653] ⚡ | 0.174 [0.173, 0.177] ⚡ | 0.0232 [0.0230, 0.0242] ⚡ |
| `sum/map/16` | 15.31 | 14.13 | 78.36 | 612.91 | 0.924 [0.914, 0.935] ⚡ | 0.181 [0.179, 0.184] ⚡ | 0.0229 [0.0228, 0.0234] ⚡ |
| `sum/map/1024` | 489.19 | 322.21 | 2714.94 | 36305.01 | 0.656 [0.653, 0.664] ⚡ | 0.118 [0.116, 0.120] ⚡ | 0.0089 [0.0088, 0.0090] ⚡ |
| `sum/mixed/1024` | 899.41 | 435.86 | 2822.25 | 25957.88 | 0.482 [0.479, 0.489] ⚡ | 0.154 [0.153, 0.156] ⚡ | 0.0168 [0.0167, 0.0169] ⚡ |
| `sum/packed/16` | 14.94 | 14.23 | 76.35 | 361.53 | 0.948 [0.942, 0.953] ⚡ | 0.186 [0.185, 0.187] ⚡ | 0.0393 [0.0391, 0.0396] ⚡ |
| `sum/packed/1024` | 480.02 | 371.09 | 2673.92 | 21246.20 | 0.775 [0.768, 0.783] ⚡ | 0.139 [0.138, 0.140] ⚡ | 0.0176 [0.0174, 0.0177] ⚡ |
| `sum/refs/1024` | 955.40 | 803.06 | 3095.99 | 23758.37 | 0.842 [0.839, 0.847] ⚡ | 0.259 [0.257, 0.260] ⚡ | 0.0337 [0.0333, 0.0341] ⚡ |
