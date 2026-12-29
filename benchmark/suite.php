<?php

declare(strict_types=1);

function makePoint(int $value): BenchPoint
{
    $point = new BenchPoint();
    $point->write($value);
    return $point;
}

function updatePoint(BenchPoint $point): int
{
    $point->write(42);
    return $point->read();
}

function invalidSize(): bool
{
    try {
        bench_build(-1);
    } catch (ValueError) {
        return true;
    }
    return false;
}

function pipeline(string $record): int
{
    $length = 0;
    foreach (bench_split($record) as $field) {
        $length += bench_length(bench_upper($field));
    }
    return $length;
}

// Only the selected worker builds its input. Large expected results are check-only.
final readonly class BenchmarkCase
{
    public function __construct(
        public string $description,
        public string $expression,
        private mixed $expected,
        private ?Closure $setup = null,
        public bool $strict = true,
    ) {}

    public function input(): mixed
    {
        return $this->setup === null ? null : ($this->setup)();
    }

    public function expected(): mixed
    {
        return $this->expected instanceof Closure ? ($this->expected)() : $this->expected;
    }
}

function integerMap(int $size): array
{
    $map = [];
    for ($i = 1; $i <= $size; $i++) {
        $map["key-$i"] = $i;
    }
    return $map;
}

/** @return array<string, BenchmarkCase> */
function benchmarkCases(): array
{
    $cases = [
        'call' => new BenchmarkCase('Call an empty internal function', 'bench_call()', null),
        'method/empty' => new BenchmarkCase(
            'Call an empty method on a reused instance', '$input->noop()', null,
            static fn () => new BenchPoint(),
        ),
        'method/update' => new BenchmarkCase(
            'Write and read a typed property through methods', 'updatePoint($input)', 42,
            static fn () => new BenchPoint(),
        ),
        'callback/factory' => new BenchmarkCase(
            'Resolve a named callback, create, populate, return and read a point',
            'bench_invoke("makePoint", 42)->read()', 42,
        ),
        'error/value' => new BenchmarkCase(
            'Reject an invalid list size and catch ValueError', 'invalidSize()', true,
        ),
        'callback' => new BenchmarkCase(
            'Resolve and invoke a pre-created PHP closure', 'bench_invoke($input, 41)', 42,
            static fn () => static fn (int $n): int => $n + 1,
        ),
        'method' => new BenchmarkCase(
            'Read a typed PHP property through an internal method', '$input->read()', 42,
            static function (): BenchPoint {
                $point = new BenchPoint();
                $point->value = 42;
                return $point;
            },
        ),
        'args/omitted' => new BenchmarkCase(
            'Parse four arguments with the fifth omitted', 'bench_args(7, "abc", 0.25, true)', 116,
        ),
        'args/null' => new BenchmarkCase(
            'Parse five arguments with an explicit null', 'bench_args(7, "abc", 0.25, true, null)', 116,
        ),
        'args/int' => new BenchmarkCase(
            'Parse five arguments with an optional integer', 'bench_args(7, "abc", 0.25, true, 91)', 111,
        ),
        'args/weak' => new BenchmarkCase(
            'Coerce numeric strings to the two integer arguments',
            'bench_args("7", "abc", 0.25, true, "91")', 111, strict: false,
        ),
        'args/variadic' => new BenchmarkCase(
            'Count integers in eight mixed positional arguments',
            'bench_count_ints(1, "2", null, 4, true, 6.0, 7, false)', 3,
        ),
    ];

    foreach ([16, 1024] as $size) {
        $total = intdiv($size * ($size + 1), 2);
        $cases["sum/packed/$size"] = new BenchmarkCase(
            "Sum $size integers in a packed list", 'bench_sum($input)', $total,
            static fn () => range(1, $size),
        );
        $cases["sum/map/$size"] = new BenchmarkCase(
            "Sum $size values in a string-keyed map", 'bench_sum($input)', $total,
            static fn () => integerMap($size),
        );
        $cases["build/$size"] = new BenchmarkCase(
            "Build and release a packed list of $size integers", 'bench_build($input)',
            static fn () => range(0, $size - 1), static fn () => $size,
        );
    }

    $cases['sum/holes/1024'] = new BenchmarkCase(
        'Sum 768 integers after removing every fourth slot', 'bench_sum($input)', 393216,
        static function (): array {
            $values = range(1, 1024);
            for ($i = 3; $i < 1024; $i += 4) {
                unset($values[$i]);
            }
            return $values;
        },
    );
    // Keep a second owner alive so the engine cannot unwrap the references.
    $cases['sum/refs/1024'] = new BenchmarkCase(
        'Sum 1,024 references to integers', 'bench_sum($input[0])', 524800,
        static function (): array {
            $source = range(1, 1024);
            $refs = [];
            foreach ($source as $index => $value) {
                $refs[] =& $source[$index];
            }
            return [$refs, $source];
        },
    );
    $cases['sum/mixed/1024'] = new BenchmarkCase(
        'Sum integers and references among 1,024 mixed values', 'bench_sum($input[0])', 256 * 257,
        static function (): array {
            $source = range(1, 256);
            $mixed = [];
            foreach ($source as $index => $value) {
                $mixed[] = $value;
                $mixed[] = (string) $value;
                $mixed[] = (float) $value;
                $mixed[] =& $source[$index];
            }
            return [$mixed, $source];
        },
    );

    $lookup = 'bench_lookup($input[0], $input[1])';
    $cases['lookup/hit'] = new BenchmarkCase(
        'Find a string key in a 1,024-entry map', $lookup, 512,
        static fn () => [integerMap(1024), 'key-512'],
    );
    $cases['lookup/miss'] = new BenchmarkCase(
        'Look up a missing string key in a 1,024-entry map', $lookup, null,
        static fn () => [integerMap(1024), 'missing-key'],
    );
    $cases['lookup/numeric'] = new BenchmarkCase(
        'Resolve a numeric string as a packed array index', $lookup, 512,
        static fn () => [range(1, 1024), '511'],
    );
    $list = static fn () => range(1, 1024);
    $cases['array/identity'] = new BenchmarkCase(
        'Return a shared 1,024-element list unchanged', 'bench_identity($input)', $list, $list,
    );
    $cases['array/cow'] = new BenchmarkCase(
        'Separate a shared 1,024-element list and replace index 0', 'bench_cow($input, -1)',
        static fn () => [-1, ...range(2, 1024)], $list,
    );

    $cases['string/length'] = new BenchmarkCase(
        'Read the byte length of a 64-byte string', 'bench_length($input)', 64,
        static fn () => str_repeat('a', 64),
    );
    foreach (['16' => 16, '4k' => 4096] as $label => $size) {
        $cases["string/upper/$label"] = new BenchmarkCase(
            "Uppercase $size ASCII bytes and release the result", 'bench_upper($input)',
            static fn () => str_repeat('ABCDEFGH', $size / 8),
            static fn () => str_repeat('abcdefgh', $size / 8),
        );
    }
    $cases['string/join'] = new BenchmarkCase(
        'Join a binary prefix and a 256-byte payload into an owned string',
        'bench_join("id\\0", $input)', static fn () => "id\0" . str_repeat('x', 256),
        static fn () => str_repeat('x', 256),
    );
    $record = static fn () => implode(',', array_fill(0, 64, 'field'));
    $cases['string/split/64'] = new BenchmarkCase(
        'Split the pipeline record into 64 fields', 'bench_split($input)',
        static fn () => array_fill(0, 64, 'field'), $record,
    );
    $cases['pipeline'] = new BenchmarkCase(
        'Split 64 fields, uppercase each and sum their lengths', 'pipeline($input)', 320, $record,
    );

    return $cases;
}
