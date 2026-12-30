--TEST--
Callable tryCallAs passes scalar arguments, checks results strictly and releases temporary values
--EXTENSIONS--
my_php_extension
--FILE--
<?php
use function MyPHPExt\Test\{invokeArguments, invokeTyped};

$twice = static fn(int $n) => $n * 2;
var_dump(invokeTyped('int', $twice, -21) === invokeArguments('callable', $twice, [-21], null, true));
var_dump(invokeTyped('int', static fn($n) => $n, PHP_INT_MAX) === PHP_INT_MAX);
var_dump(invokeTyped('float', static function (...$args) {
    if ($args !== [42, 0.5, true]) throw new LogicException('argument types');
    return $args[0] + $args[1];
}));
var_dump(invokeTyped('bool', static fn() => false));
var_dump(invokeTyped('int', static fn() => 0));
var_dump(invokeTyped('void', static fn() => 123));

$number = 17;
$byRef = static function &() use (&$number) { return $number; };
var_dump(invokeTyped('int', $byRef), $number);

foreach ([['int', false], ['bool', 0], ['float', 1], ['int', 1.0], ['int', '42'], ['bool', null], ['int', []]] as [$type, $result]) {
    try {
        invokeTyped($type, static fn() => $result);
        throw new LogicException('accepted wrong return type');
    } catch (Error $error) {
        if (!str_contains($error->getMessage(), 'TypeMismatch')) throw $error;
    }
}
echo "strict types\n";

$recursive = static function (int $n) use (&$recursive): int {
    if ($n < 0) throw new RuntimeException('callback failed');
    return $n === 0 ? 0 : invokeTyped('int', $recursive, $n - 1) + 1;
};
try {
    invokeTyped('int', $recursive, -1);
} catch (RuntimeException $e) {
    echo $e->getMessage(), "\n";
}
var_dump(invokeTyped('int', $recursive, 3));

class Temporary {
    public static int $released = 0;
    public function __destruct() {
        self::$released++;
        throw new RuntimeException('destructor failed');
    }
}
foreach (['int', 'void'] as $type) {
    try {
        invokeTyped($type, static fn() => new Temporary);
    } catch (RuntimeException $e) {
        echo $e->getMessage(), "\n";
    }
}
var_dump(Temporary::$released);
?>
--EXPECT--
bool(true)
bool(true)
float(42.5)
bool(false)
int(0)
NULL
int(17)
int(17)
strict types
callback failed
int(3)
destructor failed
destructor failed
int(2)
