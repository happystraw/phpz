--TEST--
MyPHPExt\Dumper renders representative PHP values
--FILE--
<?php

MyPHPExt\Dumper::dump(
    1,
    "hello",
    true,
    null,
    ["name" => "phpz", "nested" => [2, false]],
    new MyPHPExt\Counter(),
    new MyPHPEXT\User(1, 'admin'),
    MyPHPExt\Role::Admin,
);

enum BinaryValue: string {
    case Example = "A\0B";
}

$object = new class {};
$properties = (object) ["x\0y" => "A\0B"];
ob_start();
MyPHPExt\Dumper::dump(["p\0q" => "A\0B"], BinaryValue::Example, $object, $properties);
$actual = ob_get_clean();
$expected = "array(1) {\n  [\"p\0q\"] =>\n  string(3) \"A\0B\"\n}\n"
    . "enum BinaryValue { Example = \"A\0B\" }\n"
    . "class " . get_class($object) . "#" . spl_object_id($object) . " (0) {\n}\n"
    . "class stdClass#" . spl_object_id($properties) . " (1) {\n  public \$x\0y =>\n  string(3) \"A\0B\"\n}\n";
if ($actual !== $expected) {
    echo "Unexpected dump: ", bin2hex($actual), "\n";
}

$object = (object) ['value' => str_repeat("A\0B", 20)];
ob_start();
ob_start(static function ($chunk) use ($object) {
    if (str_contains($chunk, 'string(')) $object->value = 'changed';
    return $chunk;
}, 1);
MyPHPExt\Dumper::dump($object);
ob_end_flush();
var_dump(str_contains(ob_get_clean(), str_repeat("A\0B", 20)), $object->value);

ob_start();
ob_start(static function () { throw new LogicException('output stopped'); }, 1);
try {
    MyPHPExt\Dumper::dump("A\0B", "unreachable");
} catch (LogicException $e) {
    $message = $e->getMessage();
}
ob_end_flush();
$partial = ob_get_clean();
var_dump($message, str_contains($partial, 'unreachable'));

// Releasing the temporary copy must stop rendering if the destructor throws.
class DumpChild {
    public function __destruct() { throw new LogicException('destructor stopped'); }
}
$parent = new class { public $child; };
$parent->child = new DumpChild();
ob_start();
ob_start(static function ($chunk) use ($parent) {
    if (str_contains($chunk, DumpChild::class)) $parent->child = null;
    return '';
}, 1);
try {
    MyPHPExt\Dumper::dump($parent);
} catch (LogicException $e) {
    $destructorMessage = $e->getMessage();
}
ob_end_flush();
var_dump($destructorMessage, ob_get_clean());
?>
--EXPECTF--
int(1)
string(5) "hello"
bool(true)
NULL
array(2) {
  ["name"] =>
  string(4) "phpz"
  ["nested"] =>
  array(2) {
    [0] =>
    int(2)
    [1] =>
    bool(false)
  }
}
class MyPHPExt\Counter#%d (0) {
}
class MyPHPExt\User#%d (5) {
  protected $id =>
  int(1)
  public $name =>
  string(5) "admin"
  public $age =>
  NULL
  public $role =>
  enum MyPHPExt\Role { User = "user" }
  public $status =>
  enum MyPHPExt\Status { Active = 1 }
}
enum MyPHPExt\Role { Admin = "admin" }
bool(true)
string(7) "changed"
string(14) "output stopped"
bool(false)
string(18) "destructor stopped"
string(0) ""
