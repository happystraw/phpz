--TEST--
Callable tryCallAs checks numeric ranges, passes nulls and owns returned Zend values
--EXTENSIONS--
my_php_extension
--FILE--
<?php
use function MyPHPExt\Test\invokeTyped;

foreach (['i8', 'i16', 'i32', 'i64', 'isize', 'u8', 'u16', 'u32', 'u64', 'usize'] as $type) {
    $n = $type[0] === 'i' ? -128 : 255;
    if (invokeTyped($type, static fn($value) => $value, $n) !== $n) throw new LogicException($type);
}
var_dump(invokeTyped('f32', static fn($x) => $x), invokeTyped('f32', static fn() => INF));
foreach ([['i8', -129], ['i8', 128], ['u8', 256], ['usize', -1], ['f32', PHP_FLOAT_MAX]] as [$type, $value]) {
    try {
        invokeTyped($type, static fn() => $value);
        throw new LogicException("accepted overflow in $type");
    } catch (Error $error) {
        if (!str_contains($error->getMessage(), 'ReturnValueOutOfRange')) throw $error;
    }
}
try {
    invokeTyped('overflow', static fn() => throw new LogicException('unexpected call'));
} catch (Error $error) {
    if (!str_contains($error->getMessage(), 'ArgumentOutOfRange')) throw $error;
    echo "ranges checked\n";
}

$nullable = static function (?int $n = 42, ?int $other = 1) {
    if (func_num_args() !== 2 || $other !== null) throw new LogicException('missing null');
    return $n;
};
var_dump(invokeTyped('nullable', $nullable), invokeTyped('nullable', $nullable, 0));
var_dump(invokeTyped('nullable', static fn($n, $other) => $other, 0));
var_dump(invokeTyped('strlen', 'strlen'));
$join = static fn($a, $b = '!') => $a . $b;
var_dump(invokeTyped('bytes', $join), invokeTyped('bytes', $join, 1) === "bytesa\0b");

foreach (['str', 'array', 'object'] as $type) {
    if (invokeTyped($type, static fn() => null) !== null) throw new LogicException($type);
}
var_dump(invokeTyped('str', static fn($s = null) => $s ?? str_repeat('ab', 3)));
var_dump(invokeTyped('array', static fn($a = null) => $a ?? []) === []);
$object = invokeTyped('object', static fn($o = null) => $o ?? new stdClass());
$weak = WeakReference::create($object);
unset($object);
var_dump($weak->get());

function roundTripRef(string $type, mixed $value): mixed {
    $get = static function &(...$args) use (&$value) {
        if ($args && $args[0] !== $value) throw new LogicException('incorrect argument');
        return $value;
    };
    return invokeTyped($type, $get);
}
var_dump(roundTripRef('str', str_repeat('a', 3)), roundTripRef('array', range(1, 3)) === [1, 2, 3]);
$object = roundTripRef('object', (object)['id' => 42]);
$weak = WeakReference::create($object);
var_dump($object->id);
unset($object);
var_dump($weak->get());
?>
--EXPECT--
float(1.5)
float(INF)
ranges checked
int(42)
int(0)
NULL
int(5)
string(6) "bytes!"
bool(true)
string(6) "ababab"
bool(true)
NULL
string(3) "aaa"
bool(true)
int(42)
NULL
