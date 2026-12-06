--TEST--
Embedded PHP declarations are available before the request script runs
--EXTENSIONS--
my_php_extension
--FILE--
<?php
use MyPHPExt\Embedded\Greeting;
use function MyPHPExt\Embedded\greeting;

echo greeting('PHP'), "\n";
echo Greeting::message('Zig'), "\n";
echo (new ReflectionClass(Greeting::class))->getFileName(), "\n";
?>
--EXPECT--
Hello, PHP!
Hello, Zig!
my_php_extension/bootstrap.php
