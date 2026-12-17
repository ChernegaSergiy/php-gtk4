--TEST--
Applications run their main loop and rethrow exceptions from handlers
--EXTENSIONS--
gtk4
--SKIPIF--
<?php if (!Adw\init()) die('skip no display available'); ?>
--FILE--
<?php
$app = new Adw\Application('io.github.chernegasergiy.PhpGtk4.Test', Gio\ApplicationFlags::NON_UNIQUE);
var_dump($app->getApplicationId());

$app->connect('startup', fn () => print("startup\n"));
$app->connect('activate', function (Adw\Application $activated) use ($app) {
    var_dump($activated === $app);

    $window = new Adw\ApplicationWindow($activated);
    $window->setTitle('Test');
    $window->setContent(new Gtk\Label('Hi'));
    $window->present();

    var_dump($activated->getActiveWindow() === $window);
    var_dump($activated->getStyleManager() instanceof Adw\StyleManager);

    $activated->quit();
});
$app->connect('shutdown', fn () => print("shutdown\n"));

var_dump($app->run());

$failing = new Gtk\Application(null, Gio\ApplicationFlags::NON_UNIQUE);
$failing->connect('activate', function () {
    throw new LogicException('stopped from activate');
});
try {
    $failing->run(['test']);
    echo "not reached\n";
} catch (LogicException $e) {
    echo "caught: ", $e->getMessage(), "\n";
}

try {
    new Gtk\Application('not a valid id');
} catch (ValueError $e) {
    echo $e->getMessage(), "\n";
}
?>
--EXPECT--
string(37) "io.github.chernegasergiy.PhpGtk4.Test"
startup
bool(true)
bool(true)
bool(true)
shutdown
int(0)
caught: stopped from activate
Gio\Application::__construct(): Argument #1 ($applicationId) must be a valid application ID, "not a valid id" given
