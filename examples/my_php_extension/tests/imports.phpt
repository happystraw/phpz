--TEST--
imports resolves classes, public methods and constants in the active PHP request
--EXTENSIONS--
my_php_extension
--FILE--
<?php
namespace ImportTest;
use function MyPHPExt\Test\invokeImported;

const MAYBE = null;
enum State { case Ready; }
interface Label {
    public function label(string $suffix): string;
}
abstract class Base implements Label {
    public const TITLE = 'imported title';
    public const ITEMS = ['a', 'b'];
    abstract public static function pending(): void;
    public static function make(string $text = 'default'): ?static {
        if ($text === 'null') return null;
        if ($text === 'factory') throw new \RuntimeException('factory failed');
        return new static($text);
    }
    public function label(string $suffix): string { return 'base'; }
}
class Hidden {
    private function __construct() {}
}
spl_autoload_register(static function (string $name) {
    if ($name !== Item::class) return;
    echo "autoload $name\n";
    final class Item extends Base {
        private const PRIVATE_VALUE = 7;
        public function __construct(public string $text = 'ctor') {
            if ($text === 'constructor') throw new \RuntimeException('constructor failed');
        }
        public function label(string $suffix = '!'): string {
            if ($this->text === 'method') throw new \RuntimeException('method failed');
            return $this->text . $suffix;
        }
        public static function pending(): void {}
        private static function privateMethod(): void {}
        protected static function protectedMethod(): void {}
        public static function __callStatic($name, $args) { throw new \LogicException('magic fallback'); }
    }
});
var_dump(invokeImported('entry') === Item::class);
$item = invokeImported('new', "a\0b");
var_dump($item instanceof Item && $item->text === "a\0b");
var_dump(invokeImported('new')->text, invokeImported('label'));
var_dump(invokeImported('label', 'child'), invokeImported('label', 'null'));
var_dump(invokeImported('version') === PHP_VERSION_ID);
var_dump(invokeImported('nullable'));
for ($i = 0; $i < 3; $i++) {
    $title = invokeImported('get-title');
    $items = invokeImported('items');
    if ($title !== Base::TITLE || $items !== ['a', 'b']) throw new \LogicException('damaged constant');
    $items[] = 'c';
    if (invokeImported('state') !== State::Ready) throw new \LogicException('damaged enum');
    unset($title, $items);
}
echo "constants intact\n";

foreach (['constructor', 'factory', 'method'] as $stage) {
    try {
        invokeImported($stage === 'constructor' ? 'new' : 'label', $stage);
    } catch (\RuntimeException $e) {
        echo $e->getMessage(), "\n";
    }
}
$loader = static function (string $name) { throw new \RuntimeException("cannot load $name"); };
spl_autoload_register($loader);
try {
    invokeImported('no-class');
} catch (\RuntimeException $e) {
    echo $e->getMessage(), "\n";
}
spl_autoload_unregister($loader);

foreach ([
    'no-class' => 'ClassNotFound',
    'private-ctor' => 'MethodNotPublic',
    'privateMethod' => 'MethodNotPublic',
    'protectedMethod' => 'MethodNotPublic',
    'missingMethod' => 'MethodNotFound',
    'wrong-receiver' => 'InvalidReceiver',
    'abstract' => 'AbstractMethod',
    'wrong-kind' => 'MethodKindMismatch',
    'static-on-object' => 'MethodKindMismatch',
    'PRIVATE_VALUE' => 'ConstantNotFound',
    'MISSING_VALUE' => 'ConstantNotFound',
    'title' => 'ConstantNotFound',
    'constant-type' => 'TypeMismatch',
    'constant-range' => 'ReturnValueOutOfRange',
] as $op => $expected) {
    try {
        invokeImported($op);
        throw new \LogicException("accepted $op");
    } catch (\Error $e) {
        if (!str_contains($e->getMessage(), $expected)) throw $e;
    }
}
echo "errors checked\n";
var_dump(invokeImported('label', 'again'));
?>
--EXPECT--
autoload ImportTest\Item
bool(true)
bool(true)
string(4) "ctor"
string(8) "default!"
string(6) "child!"
NULL
bool(true)
NULL
constants intact
constructor failed
factory failed
method failed
cannot load ImportTest\Missing
errors checked
string(6) "again!"
