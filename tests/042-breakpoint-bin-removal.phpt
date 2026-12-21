--TEST--
Removed breakpoints no longer take precedence in an Adwaita breakpoint bin
--EXTENSIONS--
gtk4
--SKIPIF--
<?php
if (!method_exists(Adw\BreakpointBin::class, 'removeBreakpoint')) die('skip requires libadwaita 1.5');
if (!Adw\init()) die('skip no display available');
?>
--FILE--
<?php
Adw\init();
$bin = new Adw\BreakpointBin();
$bin->setSizeRequest(160, 80);
$label = new Gtk\Label('Wide');
$bin->setChild($label);

// Both conditions match. The last one added would win if removal did nothing.
$kept = new Adw\Breakpoint('max-width: 800px');
$kept->addSetter($label, 'label', 'Compact');
$removed = new Adw\Breakpoint('max-width: 600px');
$removed->addSetter($label, 'label', 'Narrow');
$bin->addBreakpoint($kept);
$bin->addBreakpoint($removed);
$bin->removeBreakpoint($removed);

$window = new Adw\Window();
$window->setContent($bin);
$window->setDefaultSize(400, 200);
$app = new Adw\Application(null, Gio\ApplicationFlags::NON_UNIQUE);
$app->connect('activate', function ($app) use ($window, $bin, $kept, $label) {
    $window->setApplication($app);
    $bin->connect('notify::current-breakpoint', function ($bin) use ($app, $kept, $label) {
        var_dump($bin->getCurrentBreakpoint() === $kept, $label->getText());
        $app->quit();
    });
    $window->present();
});
$app->run();
$window->destroy();
?>
--EXPECT--
bool(true)
string(7) "Compact"
