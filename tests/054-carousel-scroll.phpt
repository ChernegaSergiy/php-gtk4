--TEST--
Carousel emits page-changed for page 1 and updates swipe progress
--EXTENSIONS--
gtk4
--ENV--
TEST_TIMEOUT=10
--SKIPIF--
<?php
if (!Adw\init()) die('skip no display available');
?>
--FILE--
<?php
Adw\init();
$app = new Adw\Application(null, Gio\ApplicationFlags::NON_UNIQUE);
$app->connect('activate', function ($app) {
    $window = new Adw\ApplicationWindow($app);
    $carousel = new Adw\Carousel();
    $carousel->append(new Gtk\Label('A'));
    $carousel->append($second = new Gtk\Label('B'));
    $window->setContent($carousel);
    $carousel->connect('page-changed', function ($carousel, $index) use ($app) {
        if ($index === 1) {
            var_dump($carousel->getPosition(), $carousel->getProgress(), $carousel->getCancelProgress());
            $app->quit();
        }
    });
    $window->present();
    $carousel->scrollTo($second, false);
});
$app->run();
?>
--EXPECT--
float(1)
float(1)
float(1)
