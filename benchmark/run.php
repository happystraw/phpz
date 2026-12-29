#!/usr/bin/env php
<?php

declare(strict_types=1);

require __DIR__ . '/suite.php';
require __DIR__ . '/statistics.php';
require __DIR__ . '/report.php';

const MEMORY_WARMUP = 100;

function worker(array $args): void
{
    [$implementation, $case, $count] = $args;
    $module = 'bench_' . $implementation;
    if (!extension_loaded($module)) {
        throw new RuntimeException("$module did not load");
    }
    $cases = benchmarkCases();
    if ($case === '--check') {
        foreach ($cases as $name => $definition) {
            $input = $definition->input();
            $strict = (int) $definition->strict;
            $actual = eval("declare(strict_types=$strict); return $definition->expression;");
            if ($actual !== $definition->expected()) {
                throw new RuntimeException("$name returned an unexpected result");
            }
        }
        echo json_encode(array_keys($cases), JSON_THROW_ON_ERROR);
        return;
    }

    $definition = $cases[$case];
    $strict = (int) $definition->strict;
    $input = $definition->input();
    // Expressions are fixed in suite.php. Each iteration uses a direct call.
    $loop = eval('declare(strict_types=' . $strict . '); return static function (int $iterations, mixed $input): void {
        for ($i = 0; $i < $iterations; $i++) { ' . $definition->expression . '; }
    };');
    if ($count === 'soak') {
        $batch = integerOption(['batch' => $args[3] ?? null], 'batch', 10_000, 1, 10_000_000);
        soak($loop, $input, $batch);
        return;
    }
    if ($count === 'memory') {
        $loop(MEMORY_WARMUP, $input);
        memory_reset_peak_usage();
        $before = memory_get_usage(false);
        $loop(1, $input);
        $peak = $before > 0 ? memory_get_peak_usage(false) - $before : null;
        // ru_maxrss can include the driver's RSS at fork. VmHWM starts at exec.
        $rss = processMemoryKiB('VmHWM');
        echo json_encode(['zend_peak_delta_bytes' => $peak, 'peak_rss_kib' => $rss], JSON_THROW_ON_ERROR);
        return;
    }

    $iterations = (int) $count;
    $loop(max(100, intdiv($iterations, 5)), $input);

    $start = hrtime(true);
    $loop($iterations, $input);
    echo json_encode(['elapsed_ns' => hrtime(true) - $start], JSON_THROW_ON_ERROR);
}

function processMemoryKiB(string $field): ?int
{
    $status = @file_get_contents('/proc/self/status');
    return $status !== false && preg_match("/^$field:\\s+(\\d+)\\s+kB$/m", $status, $matches)
        ? (int) $matches[1] : null;
}

function soak(Closure $loop, mixed $input, int $batch): void
{
    // Allocate the sample storage before measuring retained memory.
    $times = array_fill(0, 1000, 0);
    $usage = array_fill(0, 11, 0);
    $rss = array_fill(0, 11, null);
    $loop($batch, $input);
    $rss[0] = processMemoryKiB('VmRSS');
    $usage[0] = memory_get_usage() ?: null;
    for ($i = 0; $i < 1000; ++$i) {
        $start = hrtime(true);
        $loop($batch, $input);
        $times[$i] = hrtime(true) - $start;
        if (($i + 1) % 100 === 0) {
            $index = intdiv($i + 1, 100);
            $rss[$index] = processMemoryKiB('VmRSS');
            $usage[$index] = memory_get_usage() ?: null;
        }
    }
    sort($times, SORT_NUMERIC);
    echo json_encode([
        'batch_size' => $batch,
        'batches' => count($times),
        'batch_mean_ns_per_op' => [
            'p50' => $times[499] / $batch,
            'p95' => $times[949] / $batch,
            'p99' => $times[989] / $batch,
        ],
        'zend_used_bytes_every_100_batches' => $usage,
        'rss_kib_every_100_batches' => $rss,
    ], JSON_THROW_ON_ERROR), PHP_EOL;
}

function sample(string $directory, string $implementation, string $case, int|string $iterations): array
{
    $command = [
        PHP_BINARY, '-n', '-d', 'opcache.enable_cli=0', '-d', 'opcache.jit=disable',
        '-d', 'display_errors=stderr', '-d', 'log_errors=0',
        '-d', "extension=$directory/bench_$implementation.so",
        __FILE__, '--worker', $implementation, $case, (string) $iterations,
    ];
    $process = proc_open($command, [1 => ['pipe', 'w'], 2 => ['redirect', 1]], $pipes);
    if (!is_resource($process)) {
        throw new RuntimeException('Cannot start the benchmark PHP process');
    }

    // Stream stderr into stdout so the worker cannot fill two pipes.
    // Workers emit only a single JSON record or an error.
    $output = stream_get_contents($pipes[1]);
    fclose($pipes[1]);
    if (proc_close($process) !== 0) {
        throw new RuntimeException("$implementation $case failed: " . trim($output));
    }
    try {
        return json_decode($output, true, flags: JSON_THROW_ON_ERROR);
    } catch (JsonException $error) {
        throw new RuntimeException("$implementation $case produced invalid output: " . trim($output), previous: $error);
    }
}

function measureMemory(string $directory, string $case, array $orders): array
{
    $samples = [];
    foreach ($orders as $order) {
        foreach ($order as $key) {
            $samples[$key][] = sample($directory, $key, $case, 'memory');
        }
    }
    return array_map('memoryStats', $samples);
}

function measure(string $directory, string $case, int $targetNs, array $orders): array
{
    $iterations = 1000;
    do {
        $fastest = PHP_INT_MAX;
        foreach ($orders[0] as $implementation) {
            $elapsed = sample($directory, $implementation, $case, $iterations)['elapsed_ns'];
            $fastest = min($fastest, $elapsed);
        }
        if ($fastest >= $targetNs) {
            break;
        }
        $iterations *= max(2, min(16, (int) ceil($targetNs / max(1, $fastest))));
    } while ($iterations <= 100_000_000);
    if ($fastest < $targetNs) {
        throw new RuntimeException("Could not calibrate $case");
    }

    $rounds = [];
    foreach ($orders as $order) {
        $elapsed = [];
        foreach ($order as $implementation) {
            $elapsed[$implementation] = sample($directory, $implementation, $case, $iterations)['elapsed_ns'];
        }
        $rounds[] = ['order' => $order, 'elapsed_ns' => $elapsed];
    }

    return ['iterations' => $iterations, 'rounds' => $rounds];
}

function integerOption(array $options, string $name, int $default, int $min, int $max): int
{
    $value = filter_var($options[$name] ?? $default, FILTER_VALIDATE_INT, [
        'options' => ['min_range' => $min, 'max_range' => $max],
    ]);
    if ($value === false) {
        throw new InvalidArgumentException("--$name must be an integer between $min and $max");
    }
    return $value;
}

function selectCases(array $cases, array $options): array
{
    if (isset($options['filter'])) {
        $filter = $options['filter'];
        if (!is_string($filter)) {
            throw new InvalidArgumentException('--filter must be supplied once');
        }
        $cases = array_filter($cases, static fn (string $case): bool => str_contains($case, $filter));
    }
    if ($cases === []) {
        throw new InvalidArgumentException('No cases matched --filter');
    }
    sort($cases, SORT_NATURAL);
    return $cases;
}

function run(): void
{
    $options = getopt('', [
        'rounds:', 'seed:', 'target-ms:', 'filter:', 'json:', 'check', 'help', 'list',
        'threshold:', 'details', 'report:', 'baseline:', 'regression-threshold:', 'compare:',
    ], $rest);
    if (isset($options['help'])) {
        $default = DEFAULT_THRESHOLD;
        echo <<<HELP
Usage: benchmark/run.sh [--rounds=36] [--target-ms=50] [--seed=1] [--filter=substring] [--json=FILE] [--check]
  --check                   Verify all expected results without timing
  --list                    List cases and comparisons without building
  --compare=c,phpz,phpx     Select two or three implementations (also applies to --list and --report)
  --threshold=$default             Paired delta threshold in percent (0 to 100, decimals allowed)
  --details                 Show timing and comparison tables per case
  --report=FILE             Re-evaluate a saved report without building or timing
  --baseline=FILE           Compare the primary ratio against a previous JSON report
  --regression-threshold=N  Override --threshold for the baseline comparison only
HELP;
        echo PHP_EOL;
        return;
    }
    if ($rest !== count($_SERVER['argv']) || count($options) !== $rest - 1) {
        throw new InvalidArgumentException('Use a supported option once, with --name=value for options that take a value');
    }
    if (isset($options['list'])) {
        if (!in_array('--list', $_SERVER['argv'], true)) {
            throw new InvalidArgumentException('--list takes no value. Use --filter=substring to select cases');
        }
        if (array_diff(array_keys($options), ['list', 'filter', 'compare'])) {
            throw new InvalidArgumentException('--list supports --filter and --compare');
        }
        $catalog = benchmarkCases();
        printCatalog(selectCases(array_keys($catalog), $options), $catalog, selectedPairs(selectedImplementations($options)));
        return;
    }
    if (isset($options['report'])) {
        if (array_intersect(['rounds', 'target-ms', 'seed', 'check'], array_keys($options))) {
            throw new InvalidArgumentException('--report cannot be combined with sampling options or --check');
        }
        $saved = loadReport($options['report']);
    }
    $keys = selectedImplementations($options, $saved['metadata']['implementations'] ?? null);
    $pairs = selectedPairs($keys);
    $primary = array_key_first($pairs);
    [$numerator, $denominator] = $pairs[$primary];
    $threshold = thresholdOption($options, 'threshold', DEFAULT_THRESHOLD);
    $regressionThreshold = thresholdOption($options, 'regression-threshold', $threshold);
    if (isset($options['regression-threshold']) && !isset($options['baseline'])) {
        throw new InvalidArgumentException('--regression-threshold requires --baseline');
    }
    $path = $options['json'] ?? (isset($saved) ? null : __DIR__ . '/results/latest.json');
    if ($path !== null && (!is_string($path) || $path === '')) {
        throw new InvalidArgumentException('--json must be supplied once with a file path');
    }
    if (isset($options['baseline'])) {
        $baseline = loadReport($options['baseline']);
    }
    foreach (['report', 'baseline'] as $source) {
        if (isset($options[$source]) && $path !== null && is_file($path)) {
            $input = stat($options[$source]);
            $output = stat($path);
            if ($input && $input['dev'] === $output['dev'] && $input['ino'] === $output['ino']) {
                throw new InvalidArgumentException("Choose a different --json path to preserve --$source");
            }
        }
    }
    if (isset($saved)) {
        $metadata = $saved['metadata'];
        $cases = array_keys($saved['results']);
    } else {
        $roundCount = integerOption($options, 'rounds', 36, 6, 600);
        $targetMs = integerOption($options, 'target-ms', 50, 1, 1000);
        $seed = integerOption($options, 'seed', 1, 0, 2147483647);
        $orders = executionOrders($keys);
        if ($roundCount % count($orders) !== 0) {
            throw new InvalidArgumentException('--rounds must be divisible by ' . count($orders));
        }

        $cases = array_keys(benchmarkCases());
        if (getenv('BENCH_BUILD_PLAN') === '1') {
            // Validate the same options before run.sh looks up tools or downloads PHPX.
            selectCases($cases, $options);
            echo implode(',', $keys);
            return;
        }
        $directory = getenv('BENCH_MODULES');
        if ($directory === false) {
            throw new RuntimeException('Start the benchmark with benchmark/run.sh');
        }
        foreach ($keys as $implementation) {
            if (sample($directory, $implementation, '--check', 1) !== $cases) {
                throw new RuntimeException("Unexpected case list from $implementation");
            }
            fwrite(STDERR, IMPLEMENTATIONS[$implementation] . " passed all " . count($cases) . " result checks\n");
        }
        if (isset($options['check'])) {
            return;
        }

        $metadata = buildMetadata($directory, $roundCount, $targetMs, $seed);
    }

    $cases = selectCases($cases, $options);
    $metadata = selectMetadata($metadata, $keys);
    $metadata['threshold_pct'] = $threshold;
    $report = ['metadata' => $metadata];
    if (isset($baseline)) {
        $missing = checkBaseline($baseline, $cases, $metadata, $pairs[$primary]);
        if ($missing) {
            fwrite(STDERR, "No baseline for " . implode(', ', $missing) . ". Skipping these comparisons.\n");
        }
        $report['baseline'] = [
            'pair' => $primary, 'missing_cases' => $missing,
            'metadata' => selectMetadata($baseline['metadata'], $pairs[$primary]), 'threshold_pct' => $regressionThreshold,
            'sha256' => hash_file('sha256', $options['baseline']),
        ];
    }

    if (!isset($saved)) {
        echo PHP_EOL;
    }
    $details = isset($options['details']);
    printHeader($metadata, $primary, count($cases), $details);
    foreach ($cases as $case) {
        $caseSeed = caseSeed($metadata['seed'], $case);
        if (isset($saved)) {
            $samples = selectedSamples($saved, $case, $keys);
        } else {
            $schedule = timingOrders($orders, $roundCount, $caseSeed);
            $samples = measure($directory, $case, $targetMs * 1_000_000, $schedule);
        }
        $result = analyzeCase($samples, $threshold, $caseSeed, $keys);
        // Legacy reports used a shared stream. Never assign them a fictitious seed.
        if (!isset($saved) || isset($samples['case_seed'])) {
            $result['case_seed'] = $samples['case_seed'] ?? $caseSeed;
        }
        if (isset($samples['memory'])) {
            $result['memory'] = $samples['memory'];
        }
        $report['results'][$case] = $result;
        printResult($case, $result, $details);
    }
    if (!$details) {
        echo PHP_EOL;
    }
    $ratios = array_column($report['results'], 'ratios');
    foreach (array_keys($pairs) as $label) {
        $counts = summarize(array_column($ratios, $label));
        $report['summary'][$label] = $counts;
        printSummary($label, $counts);
    }

    // Keep baseline resampling independent of the order used for timing.
    if (isset($baseline)) {
        printf("\n$primary relative to baseline %.12s | 95%% CI | %s threshold\n",
            $baseline['metadata']['commit'] ?? 'unknown', thresholdLabel($regressionThreshold));
        foreach ($report['results'] as $case => $result) {
            if (in_array($case, $missing, true)) {
                continue;
            }
            $change = comparison(
                roundRatios($result['rounds'], $numerator, $denominator),
                $regressionThreshold,
                caseRandomizer(caseSeed($metadata['seed'], $case), "baseline:$primary"),
                roundRatios($baseline['results'][$case]['rounds'], $numerator, $denominator),
            );
            $report['baseline']['changes'][$case] = $change;
            printf("  %-16s    %s\n", $case, comparisonColumn($change));
        }
        $report['baseline']['summary'] = summarize($report['baseline']['changes']);
        printSummary('vs baseline', $report['baseline']['summary']);
    }

    // Keep memory probes out of all timing workers, including calibration.
    if (!isset($saved)) {
        // Keep six probes per implementation for both two-way and three-way comparisons.
        $memoryOrders = array_merge(...array_fill(0, intdiv(6, count($orders)), $orders));
        $report['metadata']['memory_samples'] = count($memoryOrders);
        $report['metadata']['memory_warmup'] = MEMORY_WARMUP;
        foreach ($cases as $case) {
            $report['results'][$case]['memory'] = measureMemory($directory, $case, $memoryOrders);
        }
    }
    printMemory($report);
    if ($path === null) {
        return;
    }
    writeReport($path, $report);
}

function writeReport(string $path, array $report): void
{
    $reportDirectory = dirname($path);
    if (!is_dir($reportDirectory) && !mkdir($reportDirectory, 0777, true) && !is_dir($reportDirectory)) {
        throw new RuntimeException("Cannot create $reportDirectory");
    }
    if (file_put_contents($path, json_encode($report, JSON_PRETTY_PRINT | JSON_THROW_ON_ERROR) . "\n") === false) {
        throw new RuntimeException("Cannot write $path");
    }
    echo "Raw samples written to $path\n";
}

function buildMetadata(string $directory, int $roundCount, int $targetMs, int $seed): array
{
    $metadata = json_decode(file_get_contents($directory . '/build.json'), true, flags: JSON_THROW_ON_ERROR);
    $cpuInfo = @file_get_contents('/proc/cpuinfo') ?: '';
    preg_match('/^model name\s*:\s*(.+)$/m', $cpuInfo, $cpuModel);
    preg_match('/^MemTotal:\s+(\d+) kB/m', @file_get_contents('/proc/meminfo') ?: '', $ram);
    return $metadata + [
        'php' => PHP_VERSION, 'zts' => (bool) PHP_ZTS, 'debug' => (bool) PHP_DEBUG,
        'opcache_cli' => (bool) ini_get('opcache.enable_cli'), 'jit' => ini_get('opcache.jit') ?: 'off',
        'system' => php_uname(), 'date' => gmdate(DATE_ATOM),
        'cpu' => $cpuModel[1] ?? null, 'cpu_core' => getenv('BENCH_CPU'),
        'logical_cpus' => preg_match_all('/^processor\s*:/m', $cpuInfo) ?: null,
        'ram_kib' => isset($ram[1]) ? (int) $ram[1] : null,
        'rounds' => $roundCount, 'target_ms' => $targetMs, 'seed' => $seed,
        'bootstrap_samples' => BOOTSTRAP_SAMPLES,
    ];
}

try {
    if (($_SERVER['argv'][1] ?? null) === '--worker') {
        worker(array_slice($_SERVER['argv'], 2));
    } else {
        run();
    }
} catch (Throwable $error) {
    fwrite(STDERR, $error->getMessage() . "\n");
    exit(1);
}
