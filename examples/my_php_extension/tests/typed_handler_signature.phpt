--TEST--
Typed Zig handler parameters and returns use expectArgs and Zval.set semantics
--EXTENSIONS--
my_php_extension
--FILE--
<?php
use function MyPHPExt\Test\makeFnClosure;

function checkTyped(mixed $actual, mixed $expected): void {
    if ($actual !== $expected) {
        throw new Exception(var_export([$actual, $expected], true));
    }
}

$narrow = makeFnClosure('narrow');
checkTyped($narrow(255), 255);
checkTyped(makeFnClosure('with_context')(41), 42);

// While Zend reports the lossy second argument, the first slot is already converted.
$sum = makeFnClosure('sum');
$text = implode('', ['4', '1']);
$alias = &$text;
$seen = null;
set_error_handler(static function () use (&$seen): bool {
    $seen = debug_backtrace(0, 2)[1]['args'];
    return true;
}, E_DEPRECATED);
checkTyped($sum($alias, 1.5), 42);
restore_error_handler();
checkTyped($seen, [41, 1.5]);
checkTyped($text, '41');

// Re-enter the handler before abandoning the outer call with an exception.
set_error_handler(static function () use ($sum, $alias): never {
    checkTyped($sum($alias, 1), 42);
    throw new RuntimeException('conversion interrupted');
}, E_DEPRECATED);
try {
    $sum($alias, '1.5');
    throw new Exception('deprecation handler did not run');
} catch (RuntimeException $error) {
    checkTyped($error->getMessage(), 'conversion interrupted');
} finally {
    restore_error_handler();
}
checkTyped($text, '41');
checkTyped($sum(str_repeat('2', 2), str_repeat('1', 2)), 33);

foreach ([256, -1] as $invalid) {
    try { $narrow($invalid); throw new Exception('range accepted'); }
    catch (ValueError $error) {}
}
checkTyped($narrow('2'), 2);
try { $narrow('two'); throw new Exception('non-numeric string accepted'); }
catch (TypeError $error) {}
try { $narrow(1, 2); throw new Exception('extra argument accepted'); }
catch (ArgumentCountError $error) {}

$nullable = makeFnClosure('nullable_string');
checkTyped($nullable(), 'omitted');
checkTyped($nullable(null), 'null');
checkTyped($nullable('hello'), 'hello');
$callable = makeFnClosure('optional_callable');
checkTyped($callable(), 'omitted');
checkTyped($callable(null), 'null');
$called = false;
checkTyped($callable(function () use (&$called): void { $called = true; }), 'called');
checkTyped($called, true);
checkTyped(makeFnClosure('echo_bytes')("a\0b"), "a\0b");
$cstr = makeFnClosure('echo_cstr');
foreach (['', "a\0b"] as $text) {
    checkTyped($cstr($text), $text);
}

$mixed = makeFnClosure('mixed');
foreach ([null, 42, 1.5, true, "a\0b"] as $value) {
    checkTyped($mixed($value), $value);
}
checkTyped($mixed([]), []);
try { $mixed(); throw new Exception('missing mixed argument accepted'); }
catch (ArgumentCountError $error) {}
$optionalMixed = makeFnClosure('optional_mixed');
checkTyped($optionalMixed(), 'omitted');
checkTyped($optionalMixed(null), 'null');
checkTyped($optionalMixed(42), 'int');
checkTyped($optionalMixed('hello'), 'string');
foreach ([true, 1.5, []] as $invalid) {
    try { $optionalMixed($invalid); throw new Exception('mixed type accepted'); }
    catch (TypeError $error) {}
}
$mixedArray = [random_int(1, 1000)];
$expected = $mixedArray[0];
$copy = $mixed($mixedArray);
unset($mixedArray);
checkTyped($copy, [$expected]);
$mixedObject = new stdClass();
$weak = WeakReference::create($mixedObject);
$copy = $mixed($mixedObject);
unset($mixedObject);
checkTyped($weak->get(), $copy);
unset($copy);
checkTyped($weak->get(), null);
$mixedResource = fopen('php://memory', 'w+');
$copy = $mixed($mixedResource);
unset($mixedResource);
checkTyped(fwrite($copy, 'live'), 4);
rewind($copy);
checkTyped(stream_get_contents($copy), 'live');
fclose($copy);

checkTyped(makeFnClosure('owned_string')(), 'owned');
$source = 'borrowed';
$copy = makeFnClosure('borrowed_string')($source);
unset($source);
checkTyped($copy, 'borrowed');
checkTyped(makeFnClosure('array_length')([1, 2]), 2);
checkTyped(makeFnClosure('new_array')(), []);
checkTyped(makeFnClosure('shared_array')([]), []);
$sharedSource = ['answer' => 42];
$shared = makeFnClosure('shared_array')($sharedSource);
unset($sharedSource);
checkTyped($shared, ['answer' => 42]);
$array = ['answer' => 42];
$copy = makeFnClosure('copy_mixed')($array);
unset($array);
checkTyped($copy, ['answer' => 42]);

$maybe = makeFnClosure('maybe');
checkTyped($maybe(true), 42);
checkTyped($maybe(false), null);
checkTyped($maybe('0'), null);
checkTyped($maybe(implode('', ['0', '0'])), 42);

$narrowFloat = makeFnClosure('narrow_float');
checkTyped($narrowFloat(1.5), 1.5);
$decimal = implode('', ['1', '.5']);
$decimalRef = &$decimal;
checkTyped($narrowFloat($decimalRef), 1.5);
checkTyped($decimal, '1.5');
try { $narrowFloat(PHP_FLOAT_MAX); throw new Exception('f32 overflow accepted'); }
catch (ValueError $error) {}
try { makeFnClosure('too_large')(); throw new Exception('u64 overflow accepted'); }
catch (Error $error) {
    checkTyped(str_contains($error->getMessage(), 'ReturnValueOutOfRange'), true);
}

echo "typed handler signatures: passed\n";
?>
--EXPECT--
typed handler signatures: passed
