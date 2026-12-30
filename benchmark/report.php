<?php

declare(strict_types=1);

function useColor(): bool
{
    static $enabled = null;
    return $enabled ??= stream_isatty(STDOUT) && (string) getenv('NO_COLOR') === '' && getenv('TERM') !== 'dumb';
}

function colored(string $text, int|string $color): string
{
    return useColor() ? "\033[{$color}m{$text}\033[0m" : $text;
}

function implementationName(string $key): string
{
    return $key === 'rust' ? 'ext-php-rs (Rust)' : IMPLEMENTATIONS[$key];
}

// Pad text before adding ANSI escapes so color never changes column widths.
function implementationLabel(string $key, string $format): string
{
    // C gray-blue, Zig orange, C++ blue and Rust red.
    $term = (string) getenv('TERM');
    [$c, $zig, $cpp, $rust] = match (true) {
        in_array(getenv('COLORTERM'), ['truecolor', '24bit'], true), str_ends_with($term, '-direct')
            => ['38;2;169;186;205', '38;2;247;164;29', '38;2;101;154;210', '38;2;222;100;69'],
        str_contains($term, '256color') => ['38;5;146', '38;5;214', '38;5;68', '38;5;167'],
        default => [37, 93, 94, 91],
    };
    $colors = ['c' => $c, 'zig' => $zig, 'phpx' => $cpp, 'rust' => $rust];
    return colored(sprintf($format, implementationName($key)), $colors[$key]);
}

function implementationWidth(string $key): int
{
    return max(8, strlen(implementationName($key)));
}

function implementationHeaders(array $keys, string $gap = '   '): string
{
    return implode($gap, array_map(
        static fn ($key) => implementationLabel($key, '%' . implementationWidth($key) . 's'), $keys,
    ));
}

function printCatalog(array $cases, array $catalog, array $pairs): void
{
    printf("Benchmark cases (%d)\n", count($cases));
    foreach ($cases as $case) {
        printf("  %-16s  %s\n", $case, $catalog[$case]->description);
    }
    printf("\nComparisons (%d)   A ratio below 1 means the first implementation is faster\n", count($pairs));
    foreach ($pairs as $label => [$left, $right]) {
        printf("  %-16s  %s time divided by %s time\n", $label, IMPLEMENTATIONS[$left], IMPLEMENTATIONS[$right]);
    }
}

function thresholdLabel(float $threshold): string
{
    return (useColor() ? '±' : '+/-') . "$threshold%";
}

function printSettings(array $settings, array $environment): void
{
    $width = min(90, max(40, (int) (getenv('COLUMNS') ?: 90)));
    $valueWidth = $width - 18; // 11 label columns, four spaces and three borders.
    [$bar, $dash, $top, $middle, $bottom] = useColor()
        ? ['│', '─', ['┌', '┬', '┐'], ['├', '┼', '┤'], ['└', '┴', '┘']]
        : ['|', '-', ['+', '+', '+'], ['+', '+', '+'], ['+', '+', '+']];
    $rule = static function (array $ends) use ($dash, $valueWidth): void {
        echo $ends[0], str_repeat($dash, 13), $ends[1], str_repeat($dash, $valueWidth + 2), $ends[2], PHP_EOL;
    };
    foreach ([$settings, $environment] as $index => $rows) {
        $rule($index === 0 ? $top : $middle);
        foreach ($rows as $label => $value) {
            $heading = $label === array_key_first($rows);
            foreach (explode("\n", wordwrap($value, $valueWidth, "\n", true)) as $i => $line) {
                $key = sprintf('%-11s', $i ? '' : $label);
                $length = function_exists('mb_strwidth') ? mb_strwidth($line) : preg_match_all('/./u', $line);
                printf("%s %s %s %s %s\n", $bar, colored($key, $heading ? 1 : 2), $bar,
                    $line . str_repeat(' ', max(0, $valueWidth - $length)), $bar);
            }
        }
    }
    $rule($bottom);
    echo PHP_EOL;
}

function environmentRows(array $metadata): array
{
    $revision = substr($metadata['commit'] ?? 'unknown', 0, 12) . (!empty($metadata['dirty']) ? ' (dirty)' : '');
    $date = str_replace(['T', '+00:00'], [' ', ' UTC'], $metadata['date'] ?? '');
    // php_uname() also contains the hostname and kernel build string.
    $system = preg_replace('/^Linux \S+ (\S+) .* (\S+)$/', 'Linux $1 $2', $metadata['system'] ?? 'n/a');
    if (isset($metadata['logical_cpus'])) {
        $system .= "   {$metadata['logical_cpus']} logical CPUs";
    }
    if (isset($metadata['ram_kib'])) {
        $system .= sprintf('   %.1f GiB RAM', $metadata['ram_kib'] / 1048576);
    }
    $cpu = $metadata['cpu'] ?? 'n/a';
    if (isset($metadata['cpu_core'])) {
        $cpu .= "   pinned to CPU {$metadata['cpu_core']}";
    }
    $php = $metadata['php'] ?? 'n/a';
    if (isset($metadata['zts'], $metadata['debug'])) {
        $php .= ($metadata['zts'] ? ' ZTS' : ' NTS') . ($metadata['debug'] ? ' debug' : ' release');
    }
    if (isset($metadata['opcache_cli'], $metadata['jit'])) {
        $php .= '   OPcache ' . ($metadata['opcache_cli'] ? 'on' : 'off');
        $php .= '   JIT ' . ($metadata['jit'] === 'disable' ? 'off' : $metadata['jit']);
    }
    $rows = ['Environment' => trim("$revision   $date"), 'System' => $system, 'CPU' => $cpu, 'PHP' => $php];
    foreach ($metadata['implementations'] as $key) {
        $rows[IMPLEMENTATIONS[$key]] = trim(match ($key) {
            'c' => ($metadata['cc'] ?? 'n/a') . '  ' . ($metadata['native_flags'] ?? ''),
            'zig' => 'Zig ' . ($metadata['zig'] ?? 'n/a') . '  ' . ($metadata['zig_flags'] ?? ''),
            'rust' => ($metadata['ext_php_rs_version'] ?? 'n/a') . '  '
                . ($metadata['rustc'] ?? 'n/a') . '  ' . ($metadata['rust_flags'] ?? ''),
            'phpx' => ($metadata['phpx_version'] ?? 'n/a') . '  ' . ($metadata['cxx'] ?? '')
                . '  ' . ($metadata['native_flags'] ?? ''),
        });
    }
    return $rows;
}

function printHeader(array $metadata, string $primary, int $caseCount, bool $details): void
{
    $band = thresholdLabel($metadata['threshold_pct']);
    $bootstrap = isset($metadata['bootstrap_samples'])
        ? number_format($metadata['bootstrap_samples']) . ' bootstrap resamples' : 'Saved interval';
    $settings = [
        'Benchmark' => $primary . '   ' . $caseCount . ($caseCount === 1 ? ' case' : ' cases'),
        'Sampling' => sprintf('%d rounds   %d ms target   seed %d',
            $metadata['rounds'], $metadata['target_ms'], $metadata['seed']),
        'Timing' => 'Median ns/op   paired delta   negative means faster',
        '95% CI' => $bootstrap,
        'Verdict' => "Delta within $band = close. Otherwise use the 95% CI.\n"
            . 'Below 0 = faster   Above 0 = slower   Includes 0 = inconclusive',
    ];
    printSettings($settings, environmentRows($metadata));
    if ($details) {
        echo colored('Benchmark details', 1), '   ', colored('Delta and 95% CI in %   |   CI/2 and MAD in pp', 2), "\n\n";
        return;
    }
    printf("  %s   %s   %s    %s\n", colored(sprintf('%-16s', 'Benchmark'), 1),
        implementationHeaders($metadata['implementations']), colored(sprintf('%10s', 'Outliers'), 93),
        colored(str_pad('95% CI (%)', 18, ' ', STR_PAD_BOTH) . '    Delta', 1));
}

function intervalColumn(array $ratio, int $width = 7): string
{
    [$low, $high] = $ratio['ci95'];
    return sprintf('[%+*.2f, %+*.2f]', $width, ($low - 1) * 100, $width, ($high - 1) * 100);
}

function verdictStyle(string $verdict): array
{
    return match ($verdict) {
        'faster' => [useColor() ? '⚡' : 'F ', 92],
        'slower' => [useColor() ? '💩' : 'S ', 91],
        'close' => [useColor() ? '≈ ' : '= ', 2],
        'inconclusive' => ['? ', 33],
    };
}

function comparisonColumn(array $ratio): string
{
    [$marker, $color] = verdictStyle($ratio['verdict']);
    $delta = sprintf('%s %+7.2f%%', $marker, $ratio['delta_pct']);
    return intervalColumn($ratio) . '    ' . colored($delta, $color);
}

function outlierColumn(array $ratio): string
{
    $text = sprintf('%3d %6s', $ratio['outliers'], sprintf('(%.0f%%)', $ratio['outlier_pct']));
    return $ratio['outlier_pct'] >= 10 ? colored($text, 33) : $text;
}

function printResult(string $case, array $result, bool $details): void
{
    if (!$details) {
        $ratio = reset($result['ratios']);
        $times = [];
        foreach ($result['median_ns_per_op'] as $key => $ns) {
            $times[] = sprintf('%*.2f', implementationWidth($key), $ns);
        }
        printf("  %-16s   %s   %s    %s\n", $case, implode('   ', $times),
            outlierColumn($ratio), comparisonColumn($ratio));
        return;
    }

    printf("%s   %s\n", colored($case, 1), colored(number_format($result['iterations']) . ' iterations/round', 2));
    $rounds = count($result['rounds']);
    $nameWidth = max(12, ...array_map('implementationWidth', array_keys($result['time_stats_ns_per_op'])));
    echo colored(sprintf("  %-{$nameWidth}s %10s %10s %9s %10s %10s %9s", 'Time (ns/op)', 'Median', 'Mean',
        'Std dev', 'Min', 'Max', 'Outliers'), 2), PHP_EOL;
    foreach ($result['time_stats_ns_per_op'] as $key => $stats) {
        printf("  %s %10.2f %10.2f %9.2f %10.2f %10.2f %9s\n", implementationLabel($key, "%-{$nameWidth}s"),
            $stats['median'], $stats['mean'], $stats['stddev'], $stats['min'], $stats['max'],
            $stats['outliers'] . '/' . $rounds);
    }
    echo PHP_EOL;
    $pairWidth = max(9, ...array_map('strlen', array_keys($result['ratios'])));
    $wideColumns = 100 + $pairWidth - 9;
    $narrow = (int) (getenv('COLUMNS') ?: $wideColumns) < $wideColumns;
    $header = sprintf("  %-{$pairWidth}s  %9s  %20s  %-12s", 'Pair', 'Delta', '95% CI', 'Verdict');
    $qualityHeader = sprintf("%6s  %6s  %13s  %s", 'CI/2', 'MAD', 'Outliers', 'Quality');
    echo colored($header . ($narrow ? '' : '  ' . $qualityHeader), 2), PHP_EOL;
    $qualityRows = [];
    foreach ($result['ratios'] as $label => $pair) {
        [, $color] = verdictStyle($pair['verdict']);
        $qualityRows[$label] = sprintf("%6.2f  %6.2f  %13s  %s",
            $pair['ci95_half_width_pp'], $pair['mad_pp'],
            sprintf('%d/%d (%.1f%%)', $pair['outliers'], $rounds, $pair['outlier_pct']),
            $pair['quality'] === 'warning' ? colored('warning', 33) : $pair['quality']);
        printf("  %-{$pairWidth}s  %s  %20s  %s%s\n", $label, colored(sprintf('%+8.2f%%', $pair['delta_pct']), $color),
            intervalColumn($pair, 8), colored(sprintf('%-12s', $pair['verdict']), $color),
            $narrow ? '' : '  ' . $qualityRows[$label]);
    }
    if ($narrow) {
        echo PHP_EOL, colored(sprintf("  %-{$pairWidth}s  %s", 'Pair', $qualityHeader), 2), PHP_EOL;
        foreach ($qualityRows as $label => $row) {
            printf("  %-{$pairWidth}s  %s\n", $label, $row);
        }
    }
    echo PHP_EOL;
}

function summarize(array $comparisons): array
{
    $counts = ['faster' => 0, 'close' => 0, 'inconclusive' => 0, 'slower' => 0];
    foreach ($comparisons as $comparison) {
        $counts[$comparison['verdict']]++;
    }
    return $counts;
}

function printSummary(string $label, array $counts): void
{
    $parts = [];
    foreach ($counts as $verdict => $count) {
        [$marker] = verdictStyle($verdict);
        $parts[] = sprintf('%s%2d %s', useColor() ? $marker : '', $count, $verdict);
    }
    printf("  %-15s %s\n", $label, implode('   ', $parts));
}

function printMemory(array $report): void
{
    $count = $report['metadata']['memory_samples'] ?? 0;
    if (!$count) {
        echo "\nMemory was not measured in this report.\n";
        return;
    }
    printf("\n%s %s\n\n", colored('Memory', 1), colored("(median of $count fresh processes per case and implementation)", 2));
    $keys = $report['metadata']['implementations'];
    $width = array_sum(array_map('implementationWidth', $keys)) + 2 * (count($keys) - 1);
    printf("  %-16s  %s   %s\n", '', colored(str_pad('Zend peak diff (B)', $width, ' ', STR_PAD_BOTH), 1),
        colored(str_pad('Peak RSS (MiB)', $width, ' ', STR_PAD_BOTH), 1));
    $columns = implementationHeaders($keys, '  ');
    printf("  %s  %s   %s\n", colored(sprintf('%-16s', 'Benchmark'), 1), $columns, $columns);
    foreach ($report['results'] as $case => $result) {
        $zend = $rss = [];
        foreach ($keys as $key) {
            $stats = $result['memory'][$key];
            $bytes = $stats['zend_peak_delta_bytes'];
            $kib = $stats['peak_rss_kib'];
            $column = implementationWidth($key);
            $zend[] = sprintf('%*s', $column, $bytes ?? 'n/a');
            $rss[] = sprintf('%*s', $column, $kib === null ? 'n/a' : sprintf('%.2f', $kib / 1024));
        }
        printf("  %-16s  %s   %s\n", $case, implode('  ', $zend), implode('  ', $rss));
    }
}

function loadReport(string $path): array
{
    if (!is_file($path) || !is_readable($path)) {
        throw new InvalidArgumentException("Cannot read report: $path");
    }
    $report = json_decode(file_get_contents($path), true, flags: JSON_THROW_ON_ERROR);
    if (!is_array($report['metadata'] ?? null) || !is_array($report['results'] ?? null)) {
        throw new InvalidArgumentException('Invalid benchmark report');
    }
    foreach (['rounds', 'target_ms', 'seed'] as $key) {
        if (!is_int($report['metadata'][$key] ?? null)) {
            throw new InvalidArgumentException("Invalid report metadata: $key");
        }
    }
    return $report;
}

function selectMetadata(array $metadata, array $keys): array
{
    $metadata['implementations'] = $keys;
    if (isset($metadata['module_sha256'])) {
        $metadata['module_sha256'] = array_intersect_key($metadata['module_sha256'], array_flip($keys));
    }
    if (!in_array('zig', $keys, true)) {
        unset($metadata['zig'], $metadata['zig_flags']);
    }
    if (!in_array('phpx', $keys, true)) {
        unset($metadata['cxx'], $metadata['phpx_library_sha256'], $metadata['phpx_version'], $metadata['phpx_commit']);
    }
    if (!in_array('rust', $keys, true)) {
        unset($metadata['rustc'], $metadata['rust_flags'], $metadata['ext_php_rs_version']);
    }
    return $metadata;
}

function selectedSamples(array $report, string $case, array $keys): array
{
    checkSamples($report, $case, $keys);
    $samples = $report['results'][$case];
    foreach (selectedPairs($keys) as $label => $_) {
        if (!isset($samples['ratios'][$label]['ci95'])) {
            throw new InvalidArgumentException("Missing interval for $case ($label)");
        }
    }
    $selected = array_flip($keys);
    foreach ($samples['rounds'] as $i => $round) {
        $samples['rounds'][$i]['elapsed_ns'] = array_intersect_key($round['elapsed_ns'], $selected);
        if (isset($round['order'])) {
            $samples['rounds'][$i]['order'] = array_values(array_intersect($round['order'], $keys));
        }
    }
    if (isset($samples['memory'])) {
        $samples['memory'] = array_intersect_key($samples['memory'], $selected);
    }
    if (!empty($report['metadata']['memory_samples'])) {
        foreach ($keys as $key) {
            $memory = $samples['memory'][$key] ?? null;
            if (!is_array($memory) || !array_key_exists('zend_peak_delta_bytes', $memory)
                || !array_key_exists('peak_rss_kib', $memory)) {
                throw new InvalidArgumentException("Missing memory data for $case ($key)");
            }
        }
    }
    return $samples;
}

function checkBaseline(array $report, array $cases, array $metadata, array $pair): array
{
    $baseline = selectMetadata($report['metadata'], $pair);
    $current = selectMetadata($metadata, $pair);
    $fields = ['cpu', 'cpu_core', 'php', 'zts', 'debug', 'cc', 'cxx', 'zig', 'native_flags', 'zig_flags',
        'phpx_commit', 'rustc', 'rust_flags', 'ext_php_rs_version'];
    foreach ($fields as $key) {
        if (($baseline[$key] ?? null) !== ($current[$key] ?? null)) {
            fwrite(STDERR, "Warning: baseline differs on $key. Interpret session changes with care.\n");
        }
    }
    $missing = [];
    foreach ($cases as $case) {
        if (!array_key_exists($case, $report['results'])) {
            $missing[] = $case;
            continue;
        }
        checkSamples($report, $case, $pair);
    }
    if (count($missing) === count($cases)) {
        throw new InvalidArgumentException('No selected cases in the baseline');
    }
    return $missing;
}

function checkSamples(array $report, string $case, array $keys): void
{
    $samples = $report['results'][$case] ?? throw new InvalidArgumentException("Missing workload: $case");
    if (!is_int($samples['iterations'] ?? null) || $samples['iterations'] <= 0) {
        throw new InvalidArgumentException("Invalid iteration count for $case");
    }
    $rounds = $samples['rounds'] ?? null;
    if (!is_array($rounds) || count($rounds) < 2 || count($rounds) !== $report['metadata']['rounds']) {
        throw new InvalidArgumentException("Missing rounds for $case");
    }
    foreach ($rounds as $round) {
        foreach ($keys as $key) {
            $ns = $round['elapsed_ns'][$key] ?? null;
            if (!is_int($ns) || $ns <= 0) {
                throw new InvalidArgumentException("Invalid sample for $case ($key)");
            }
        }
    }
}
