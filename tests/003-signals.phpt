--TEST--
PHP callables handle signals and receive the emitter, parameters and extra arguments
--EXTENSIONS--
gtk4
--FILE--
<?php
$toast = new Adw\Toast('Start');

$id = $toast->connect('notify::title', function (Adw\Toast $emitter, $pspec, string $tag) use ($toast) {
    var_dump($emitter === $toast);
    echo "$tag: ", $emitter->getTitle(), "\n";
}, 'title changed');

$toast->connect('notify::timeout', function (Adw\Toast $emitter) {
    echo "timeout: ", $emitter->timeout, "\n";
});

$toast->connectAfter('notify::title', fn () => print("after\n"));

$toast->setTitle('Next');
$toast->setTimeout(3);

$toast->disconnect($id);
$toast->setTitle('Silent');

try {
    $toast->disconnect($id);
} catch (ValueError $e) {
    echo $e->getMessage(), "\n";
}

try {
    $toast->connect('no-such-signal', fn () => null);
} catch (ValueError $e) {
    echo $e->getMessage(), "\n";
}

$toast->connect('notify::title', function () {
    throw new RuntimeException('from handler');
});
try {
    $toast->setTitle('Boom');
} catch (RuntimeException $e) {
    echo "caught: ", $e->getMessage(), "\n";
}
?>
--EXPECT--
bool(true)
title changed: Next
after
timeout: 3
after
G\Object::disconnect(): Argument #1 ($handlerId) must be a connected handler ID
G\Object::connect(): Argument #1 ($signal) must be a signal of AdwToast, "no-such-signal" given
caught: from handler
