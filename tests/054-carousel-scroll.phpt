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
// A standalone window lets the application expire if page-changed never arrives.
$app->set('inactivity-timeout', 3000);
$window = new Adw\Window();
$reached = false;
$app->connect('activate', function ($app) use ($window, &$reached) {
    $app->hold();
    $carousel = new Adw\Carousel();
    $carousel->append(new Gtk\Label('A'));
    $carousel->append($second = new Gtk\Label('B'));
    $window->setContent($carousel);
    $carousel->connect('page-changed', function ($carousel, $index) use ($app, &$reached) {
        if ($index === 1) {
            $reached = true;
            var_dump($carousel->getPosition(), $carousel->getProgress(), $carousel->getCancelProgress());
            $app->quit();
        }
    });
    $window->present();
    $carousel->scrollTo($second, false);
    $app->release();
});
$app->run();
$window->destroy();
if (!$reached) echo "Timed out waiting for page-changed(1)\n";
?>
--EXPECT--
float(1)
float(1)
float(1)
