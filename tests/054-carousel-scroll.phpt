--TEST--
Carousel reaches the requested page in a running application
--EXTENSIONS--
gtk4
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
            var_dump($carousel->getPosition());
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
