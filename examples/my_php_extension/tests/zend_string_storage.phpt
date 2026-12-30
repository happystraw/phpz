--TEST--
Zend string allocation, copy-on-write, ASCII case conversion, terminators, hash and refcounts
--EXTENSIONS--
my_php_extension
--FILE--
<?php
MyPHPExt\Test\checkZendStrings();
echo "Zend string storage passed\n";
?>
--EXPECT--
Zend string storage passed
