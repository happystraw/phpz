<?php

declare(strict_types=1);

use Random\Engine\Mt19937;
use Random\Randomizer;

// Keys are extension suffixes in workers and saved JSON. CLI names use the labels.
const IMPLEMENTATIONS = ['c' => 'C', 'zig' => 'PHPZ', 'phpx' => 'PHPX', 'rust' => 'ext-php-rs'];
const PAIRS = [
    'PHPZ/C' => ['zig', 'c'], 'PHPX/C' => ['phpx', 'c'], 'PHPZ/PHPX' => ['zig', 'phpx'],
    'ext-php-rs/C' => ['rust', 'c'], 'PHPZ/ext-php-rs' => ['zig', 'rust'], 'PHPX/ext-php-rs' => ['phpx', 'rust'],
];
const DEFAULT_THRESHOLD = 1.0;
const BOOTSTRAP_SAMPLES = 5000;

function selectedImplementations(array $options, ?array $available = null): array
{
    $known = array_change_key_case(array_flip(IMPLEMENTATIONS), CASE_LOWER);
    $available ??= array_keys(IMPLEMENTATIONS);
    $requested = $available;
    if (array_key_exists('compare', $options)) {
        if (!is_string($options['compare'])) {
            throw new InvalidArgumentException('Supply --compare once, e.g. --compare=c,phpz');
        }
        $requested = [];
        foreach (explode(',', strtolower($options['compare'])) as $name) {
            $key = $known[trim($name)] ?? throw new InvalidArgumentException('Use --compare with c, phpz, phpx or ext-php-rs');
            if (!in_array($key, $available, true)) {
                throw new InvalidArgumentException('Report does not contain ' . IMPLEMENTATIONS[$key]);
            }
            $requested[] = $key;
        }
    }
    $keys = array_values(array_intersect(array_keys(IMPLEMENTATIONS), $requested));
    if (count($keys) < 2 || count($keys) !== count($requested)) {
        throw new InvalidArgumentException('Select two to four distinct implementations, e.g. --compare=c,phpz');
    }
    return $keys;
}

function selectedPairs(array $keys): array
{
    return array_filter(PAIRS, static fn (array $pair): bool => !array_diff($pair, $keys));
}

function executionOrders(array $keys): array
{
    if (count($keys) === 2) {
        return [$keys, array_reverse($keys)];
    }
    if (count($keys) === 4) {
        // Williams design: each position and each directed adjacent pair occurs once.
        [$a, $b, $c, $d] = $keys;
        return [[$a, $b, $d, $c], [$b, $c, $a, $d], [$c, $d, $b, $a], [$d, $a, $c, $b]];
    }
    [$a, $b, $c] = $keys;
    return [[$a, $b, $c], [$a, $c, $b], [$b, $a, $c], [$b, $c, $a], [$c, $a, $b], [$c, $b, $a]];
}

// Derive streams by stable names, never by position in the suite or by prior draws.
function caseSeed(int $seed, string $case): int
{
    return crc32("$seed:case:$case");
}

function caseRandomizer(int $caseSeed, string $stream): Randomizer
{
    return new Randomizer(new Mt19937(crc32("$caseSeed:$stream")));
}

function timingOrders(array $orders, int $rounds, int $caseSeed): array
{
    $balanced = array_merge(...array_fill(0, intdiv($rounds, count($orders)), $orders));
    return caseRandomizer($caseSeed, 'order')->shuffleArray($balanced);
}

function thresholdOption(array $options, string $name, float $default): float
{
    if (!array_key_exists($name, $options)) {
        return $default;
    }
    $value = $options[$name];
    if (!is_string($value) || !is_numeric($value) || !is_finite((float) $value) || $value < 0 || $value > 100) {
        throw new InvalidArgumentException("--$name must be a percentage between 0 and 100 (e.g. --$name=2.5)");
    }
    return (float) $value;
}

function median(array $values): float
{
    sort($values, SORT_NUMERIC);
    $middle = intdiv(count($values), 2);
    return count($values) % 2 ? $values[$middle] : ($values[$middle - 1] + $values[$middle]) / 2;
}

function verdict(float $estimate, float $low, float $high, float $threshold): string
{
    // Compare ratios before converting to percentages so both endpoints count as close.
    $lower = (100 - $threshold) / 100;
    $upper = (100 + $threshold) / 100;
    return match (true) {
        $estimate >= $lower && $estimate <= $upper => 'close',
        $estimate < $lower && $high < 1 => 'faster',
        $estimate > $upper && $low > 1 => 'slower',
        default => 'inconclusive',
    };
}

function outlierCount(array $values): int
{
    sort($values, SORT_NUMERIC);
    $half = intdiv(count($values), 2);
    $q1 = median(array_slice($values, 0, $half));
    $q3 = median(array_slice($values, -$half));
    $margin = 1.5 * ($q3 - $q1);
    return count(array_filter($values, static fn ($x) => $x < $q1 - $margin || $x > $q3 + $margin));
}

function memoryStats(array $samples): array
{
    $stats = ['samples' => $samples];
    foreach (['zend_peak_delta_bytes', 'peak_rss_kib'] as $metric) {
        $values = array_column($samples, $metric);
        $stats[$metric] = in_array(null, $values, true) ? null : median($values);
    }
    return $stats;
}

function timeStats(array $times): array
{
    $mean = array_sum($times) / count($times);
    $squares = array_map(static fn ($x) => ($x - $mean) ** 2, $times);
    return [
        'median' => median($times), 'mean' => $mean,
        'stddev' => sqrt(array_sum($squares) / (count($times) - 1)),
        'min' => min($times), 'max' => max($times),
        'outliers' => outlierCount($times),
    ];
}

function roundRatios(array $rounds, string $numerator, string $denominator): array
{
    return array_map(
        static fn (array $round): float => $round['elapsed_ns'][$numerator] / $round['elapsed_ns'][$denominator],
        $rounds,
    );
}

function resampleMedian(array $ratios, Randomizer $random): float
{
    $count = count($ratios);
    $sample = [];
    for ($j = 0; $j < $count; $j++) {
        $sample[] = $ratios[$random->getInt(0, $count - 1)];
    }
    return median($sample);
}

function comparison(array $ratios, float $threshold, Randomizer $random, ?array $baseline = null): array
{
    // Each ratio represents one whole round. Different sessions have no shared round order.
    $estimate = median($ratios);
    if ($baseline !== null) {
        $estimate /= median($baseline);
    }
    $resamples = [];
    for ($i = 0; $i < BOOTSTRAP_SAMPLES; $i++) {
        $resamples[] = resampleMedian($ratios, $random) / ($baseline === null ? 1 : resampleMedian($baseline, $random));
    }
    sort($resamples, SORT_NUMERIC);
    $tail = intdiv(BOOTSTRAP_SAMPLES, 40);
    $low = $resamples[$tail];
    $high = $resamples[BOOTSTRAP_SAMPLES - 1 - $tail];
    return describeRatio($estimate, $low, $high, $threshold);
}

function describeRatio(float $estimate, float $low, float $high, float $threshold): array
{
    return [
        'median' => $estimate, 'ci95' => [$low, $high],
        'delta_pct' => ($estimate - 1) * 100,
        'ci95_half_width_pp' => ($high - $low) * 50,
        'verdict' => verdict($estimate, $low, $high, $threshold),
    ];
}

function pairedRatio(array $ratios, float $threshold, Randomizer $random, ?array $saved = null): array
{
    if ($saved === null) {
        $result = comparison($ratios, $threshold, $random);
    } else {
        // Reuse the original bootstrap bounds, including when replaying only a subset.
        $ci = $saved['ci95'] ?? [];
        if (!is_numeric($ci[0] ?? null) || !is_numeric($ci[1] ?? null) || $ci[0] <= 0 || $ci[1] < $ci[0]) {
            throw new InvalidArgumentException('Invalid saved confidence interval');
        }
        $result = describeRatio(median($ratios), (float) $ci[0], (float) $ci[1], $threshold);
    }
    $mad = round(median(array_map(static fn ($x) => abs($x - $result['median']), $ratios)) * 100, 10);
    $outliers = outlierCount($ratios);
    // Avoid noise at the 1 and 3 pp quality cutoffs after subtracting binary floats.
    $width = round($result['ci95_half_width_pp'], 10);
    // Report outliers separately. A few extreme ratios need not make the median imprecise.
    $quality = match (true) {
        $width > 3 || $mad > 5 => 'warning',
        $width > 1 || $mad > 2 => 'fair',
        default => 'good',
    };
    return $result + [
        'mad_pp' => $mad, 'outliers' => $outliers, 'outlier_pct' => 100 * $outliers / count($ratios),
        'quality' => $quality,
    ];
}

function analyzeCase(array $samples, float $threshold, int $caseSeed, array $keys): array
{
    $rounds = $samples['rounds'];
    $iterations = $samples['iterations'];
    $stats = [];
    foreach ($keys as $implementation) {
        $stats[$implementation] = timeStats(array_map(
            static fn (array $round): float => $round['elapsed_ns'][$implementation] / $iterations,
            $rounds,
        ));
    }
    $ratios = [];
    foreach (selectedPairs($keys) as $label => [$numerator, $denominator]) {
        $paired = roundRatios($rounds, $numerator, $denominator);
        $random = caseRandomizer($caseSeed, "bootstrap:$label");
        $ratios[$label] = pairedRatio($paired, $threshold, $random, $samples['ratios'][$label] ?? null);
    }
    return [
        'iterations' => $iterations,
        'median_ns_per_op' => array_map(static fn ($stat) => $stat['median'], $stats),
        'time_stats_ns_per_op' => $stats,
        'ratios' => $ratios,
        'rounds' => $rounds,
    ];
}
