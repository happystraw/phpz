--TEST--
imports.function checks typed argument tuples beyond eight parameters and propagates errors
--EXTENSIONS--
my_php_extension
--FILE--
<?php
namespace MyPHPExt\ImportTest {
    function transform($text, $optional) {
        if (func_num_args() !== 2 || $optional !== null) throw new \LogicException('null argument');
        return match ($text) {
            'null' => null,
            'wrong' => false,
            'throw' => throw new \RuntimeException('original exception'),
            default => "[$text]",
        };
    }
}
namespace {
    use function MyPHPExt\Test\invokeImported;

    function phpz_defaults(?int $n = 42, int $m = 9): string {
        return func_num_args() . '/' . ($n ?? 'null') . '/' . $m;
    }
    foreach (['omitted', 'explicit-null', 'provided', 'skip-first'] as $op) {
        echo invokeImported($op), "\n";
    }
    function phpz_increment(int &$n): void { $n++; }
    var_dump(invokeImported('reference'));
    var_dump(invokeImported('strlen', "a\0b"));
    var_dump(invokeImported('strtoupper', 'hello'));
    var_dump(invokeImported('transform', 'null'));
    foreach ([['later', '', 'FunctionNotFound'], ['transform', 'wrong', 'TypeMismatch']] as [$op, $arg, $error]) {
        try {
            invokeImported($op, $arg);
            throw new LogicException("missing $error");
        } catch (Error $e) {
            if (!str_contains($e->getMessage(), $error)) throw $e;
            echo $error, "\n";
        }
    }
    if (!function_exists('phpz_defined_later')) {
        function phpz_defined_later() { return 42; }
    }
    var_dump(invokeImported('later'));
    try {
        invokeImported('transform', 'throw');
    } catch (RuntimeException $e) {
        echo $e->getMessage(), "\n";
    }
    var_dump(invokeImported('transform', 'again'));

    function phpz_many(...$args) {
        if ($args !== [-1, 300, 0.5, true, 'zig', null, 42, 'ZIG', 255]) throw new LogicException('argument order');
        return count($args);
    }
    var_dump(invokeImported('many', 'zig'));
    function phpz_discard() {
        return new class {
            public function __destruct() { echo "discarded\n"; }
        };
    }
    var_dump(invokeImported('discard'));
}
?>
--EXPECT--
0/42/9
1/null/9
1/0/9
2/42/7
int(42)
int(3)
string(5) "HELLO"
NULL
FunctionNotFound
TypeMismatch
int(42)
original exception
string(7) "[again]"
int(9)
discarded
NULL
