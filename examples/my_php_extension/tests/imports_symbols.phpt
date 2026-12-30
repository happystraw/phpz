--TEST--
Imports distinguish Core, extension and user symbols with global and qualified names
--EXTENSIONS--
my_php_extension
--FILE--
<?php
namespace {
    const PHPZ_PROBE = 1;
    function phpz_probe(): int { return 1; }
    class PhpzProbe {
        public const ID = 1;
        public static function id(): int { return static::ID; }
        public function value(): int { return static::ID; }
    }

    function readValue2() { return 3; }
    class ReadValue2 { public const Value2 = 3, VALUE2 = 31; }
    const readValue2 = 3, ReadValue2 = 30;
    function http_client_v2() { return 4; }
    class HTTP_CLIENT_V2 { public const Value2 = 4; }
    const HTTP_CLIENT_V2 = 4;
    define('config:rate-limit.v2', 32);
}
namespace ImportTest\Nested {
    define(__NAMESPACE__ . '\PHPZ_PROBE', 2);
    function phpz_probe(): int { return 2; }
    class PhpzProbe extends \PhpzProbe {
        public const ID = 2;
    }

    function _cache_key2() { return 5; }
    class _Cache_Key2 { public const Value2 = 5; }
    const _cache_key2 = 5;
    function XmlParser() { return 6; }
    class XMLParser { public const Value2 = 6; }
    const XmlParser = 6;
}
namespace 工具 {
    function 版本v2() { return 7; }
    class 版本V2 { public const Value2 = 7; }
    const 版本V2 = 7;
}
namespace ImportTest {
    use function MyPHPExt\Test\invokeImported;

    foreach (['core', 'date', 'extension', 'namespaces', 'spellings'] as $group) {
        invokeImported($group);
        echo "$group ok\n";
    }
    var_dump(invokeImported('greet', "a\0b") === \greet("a\0b"));
    var_dump(invokeImported('ext-version') === \MyPHPExt\VERSION);

    foreach (['late-constant' => 'ConstantNotFound', 'alias' => 'ClassNotFound'] as $op => $expected) {
        try {
            invokeImported($op);
            throw new \LogicException("accepted missing $op");
        } catch (\Error $e) {
            if (!str_contains($e->getMessage(), $expected)) throw $e;
        }
    }
    class_alias(Nested\PhpzProbe::class, Alias::class);
    var_dump(invokeImported('alias') === Nested\PhpzProbe::class);

    $loads = 0;
    spl_autoload_register(static function (string $name) use (&$loads) {
        if ($name !== Lazy::class) throw new \LogicException("unexpected autoload $name");
        if (++$loads === 1) throw new \RuntimeException('retry autoload');
        class Lazy { public const ID = LATE + 1; }
    });
    try {
        invokeImported('lazy-constant');
    } catch (\RuntimeException $e) {
        echo $e->getMessage(), "\n";
    }
    define(__NAMESPACE__ . '\LATE', 41);
    var_dump(invokeImported('late-constant'));
    var_dump(invokeImported('lazy-constant'), invokeImported('lazy-constant'), $loads);
}
?>
--EXPECT--
core ok
date ok
extension ok
namespaces ok
spellings ok
bool(true)
bool(true)
bool(true)
retry autoload
int(41)
int(42)
int(42)
int(2)
