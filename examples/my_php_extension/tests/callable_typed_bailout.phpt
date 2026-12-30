--TEST--
Callable tryCallAs catches a bailout while releasing a mismatched return value
--EXTENSIONS--
my_php_extension
--INI--
display_errors=0
log_errors=0
--FILE--
<?php
use function MyPHPExt\Test\checkExceptionBoundary;
class FatalResult {
    public function __destruct() {
        echo "PHP destructor\n";
        trigger_error('destructor fatal', E_USER_ERROR);
    }
}
register_shutdown_function(static function () { echo "PHP shutdown\n"; });
checkExceptionBoundary('tryCallAs', static fn() => new FatalResult);
echo "unexpected PHP continuation\n";
?>
--EXPECT--
PHP destructor
Zig error: ZendBailout; pending=false
Zig cleanup
PHP shutdown
