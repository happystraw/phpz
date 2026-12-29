--TEST--
PHP output preserves binary strings and returns the number of bytes before filtering
--EXTENSIONS--
my_php_extension
--FILE--
<?php
use function MyPHPExt\Test\writeOutput;

foreach (["", "hello", "\0ab", "A\0B", "\xff\xfe", str_repeat("a\0b", 16384)] as $bytes) {
    ob_start();
    $written = writeOutput($bytes);
    $actual = ob_get_clean();
    if ($written !== strlen($bytes) || $actual !== $bytes) {
        throw new RuntimeException("Output mismatch for " . strlen($bytes) . " bytes");
    }
}

ob_start();
ob_start(static fn(string $bytes) => bin2hex($bytes));
$written = writeOutput("A\0B");
ob_end_flush();
$encoded = ob_get_clean();
var_dump($written, $encoded);
?>
--EXPECT--
int(3)
string(6) "410042"
