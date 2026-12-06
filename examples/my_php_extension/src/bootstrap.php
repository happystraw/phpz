<?php
declare(strict_types=1);

namespace MyPHPExt\Embedded;

final class Greeting
{
    public static function message(string $name): string
    {
        return \greet($name);
    }
}

function greeting(string $name): string
{
    return Greeting::message($name);
}
