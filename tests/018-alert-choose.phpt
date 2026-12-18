--TEST--
AlertDialog delivers a single-use async result bound to the originating dialog
--EXTENSIONS--
gtk4
--SKIPIF--
<?php
if (!class_exists(Adw\AlertDialog::class)) die('skip requires libadwaita 1.5');
if (!Adw\init()) die('skip no display available');
?>
--FILE--
<?php
$app = new Adw\Application(null, Gio\ApplicationFlags::NON_UNIQUE);
$app->connect('activate', function ($app) {
    $window = new Adw\ApplicationWindow($app);
    $window->setDefaultSize(500, 400);
    $window->present();
    $dialog = new Adw\AlertDialog();
    $dialog->addResponses(['ok' => 'OK', 'cancel' => 'Cancel']);
    $dialog->choose($window, function (Adw\AlertDialog $source, Gio\AsyncResult $result) use ($app, $dialog) {
        var_dump($source === $dialog);
        try {
            (new Adw\AlertDialog())->chooseFinish($result);
        } catch (ValueError $e) {
            echo "wrong dialog\n";
        }
        echo $source->chooseFinish($result), "\n";
        try {
            $source->chooseFinish($result);
        } catch (ValueError $e) {
            echo "already consumed\n";
        }
        $app->quit();
    });
    try {
        $dialog->choose(null, fn() => null);
    } catch (Error $e) {
        echo "already pending\n";
    }
    $dialog->emit('response', 'ok');
});
$app->run();
?>
--EXPECT--
already pending
bool(true)
wrong dialog
ok
already consumed
