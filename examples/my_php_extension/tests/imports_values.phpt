--TEST--
Typed imports preserve references, forward variadic arguments and release owned results
--EXTENSIONS--
my_php_extension
--FILE--
<?php
namespace ImportTest {
    class Item { public const ITEMS = ['original']; }
}
namespace {
    use function MyPHPExt\Test\{invokeImported, invokeTyped, createResource, readResource, resourceDestructions};

    $number = 40;
    function &phpz_ref() { global $number; return $number; }
    invokeImported('reference-result');
    var_dump($number);

    function phpz_choose($value) {
        return match ($value) {
            'null' => null,
            'int' => 42,
            'invalid' => false,
            default => str_repeat($value, 2),
        };
    }
    var_dump(invokeImported('mixed', 'null'), invokeImported('mixed', 'int'));
    var_dump(invokeImported('mixed', "a\0b") === "a\0ba\0b");
    try {
        invokeImported('mixed', 'invalid');
    } catch (Error $e) {
        if (!str_contains($e->getMessage(), 'TypeMismatch')) throw $e;
        echo "rejected bool\n";
    }

    function phpz_collect(...$values) { return $values; }
    $forward = invokeImported('forward');
    $object = new stdClass();
    foreach ([false, true] as $prefixed) {
        $prefix = $prefixed ? ['first'] : [];
        if ($forward($prefixed) !== $prefix) throw new LogicException('empty tail');
        if ($forward($prefixed, named: $object) !== [...$prefix, 'named' => $object]) {
            throw new LogicException('named tail');
        }
        $args = [0, "a\0b", 'x' => null, 'y' => $object];
        if ($forward($prefixed, ...$args) !== [...$prefix, ...$args]) throw new LogicException('mixed tail');
    }
    echo "variadic forwarding ok\n";

    $values = invokeImported('constant-zval');
    $values[] = 'copy';
    var_dump(invokeImported('constant-zval') === ['original']);
    $owned = invokeTyped('zval', static fn() => new stdClass());
    $weak = WeakReference::create($owned);
    unset($owned);
    var_dump($weak->get());
    class ThrowsOnRelease {
        public function __destruct() { throw new RuntimeException('release failed'); }
    }
    try {
        invokeTyped('release', static fn() => new ThrowsOnRelease());
    } catch (RuntimeException $e) {
        echo $e->getMessage(), "\n";
    }

    $before = resourceDestructions();
    $resource = invokeTyped('resource', static fn($input = null) => $input ?? createResource(73, false));
    var_dump(readResource($resource, false));
    unset($resource);
    var_dump(resourceDestructions() - $before);
}
?>
--EXPECT--
int(42)
NULL
int(42)
bool(true)
rejected bool
variadic forwarding ok
bool(true)
NULL
release failed
int(73)
int(1)
