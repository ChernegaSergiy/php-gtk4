--TEST--
Native layout, media controls and responsive window setters
--EXTENSIONS--
gtk4
--SKIPIF--
<?php if (!Adw\init()) die('skip no display available'); ?>
--FILE--
<?php
Adw\init();
$adjustment = new Gtk\Adjustment(['upper' => 100, 'step-increment' => 1]);
$scale = new Gtk\Scale();
$scale->setAdjustment($adjustment);
$scale->setDrawValue(false);
$scale->setValue(48.5);
var_dump($scale->getAdjustment() === $adjustment, $adjustment->getValue());
$progress = new Gtk\ProgressBar();
$progress->setFraction(0.4);
var_dump($progress->getFraction());
$toggle = new Gtk\ToggleButton();
$toggle->setActive(true);
var_dump($toggle->getActive());
$entry = new Gtk\SearchEntry();
$entry->setText('needle');
var_dump($entry->getText());
$grid = new Gtk\Grid();
$grid->attach($scale, 0, 0, 2);
try {
    $grid->attach($progress, 0, 1, 0);
} catch (ValueError $error) {
    echo "invalid span\n";
}
$center = new Gtk\CenterBox();
$center->setCenterWidget($grid);
$popup = new Gtk\Popover();
$popup->setChild(new Gtk\Separator());
$menu = new Gtk\MenuButton();
$menu->setPopover($popup);
$center->setEndWidget($menu);
var_dump($center->getCenterWidget() === $grid, $menu->popover === $popup);
$flow = new Gtk\FlowBox();
$flow->append(new Gtk\Picture());
$list = new Gtk\ListBox();
$row = new Gtk\ListBoxRow();
$list->append($row);
$list->selectRow($row);
var_dump($list->getSelectedRow() === $row);
$window = new Adw\Window();
$window->setSizeRequest(300, 200);
$window->setContent($center);
$bp = new Adw\Breakpoint('max-width: 500px');
$bp->addSetter($menu, 'visible', false);
try {
    $bp->addSetter($menu, 'missing', true);
} catch (ValueError $error) {
    echo "invalid property\n";
}
$window->addBreakpoint($bp);
$app = new Adw\Application(null, Gio\ApplicationFlags::NON_UNIQUE);
$app->connect('activate', function ($app) use ($window, $menu, $bp) {
    $window->setApplication($app);
    $window->setDefaultSize(400, 300);
    $window->connect('notify::current-breakpoint', function ($window) use ($app, $menu, $bp) {
        var_dump($window->getCurrentBreakpoint() === $bp, $menu->getVisible());
        if ($window->getCurrentBreakpoint()) {
            $window->setDefaultSize(750, 300);
        } else {
            $app->quit();
        }
    });
    $window->present();
});
$app->run();
$window->destroy();
?>
--EXPECT--
bool(true)
float(48.5)
float(0.4)
bool(true)
string(6) "needle"
invalid span
bool(true)
bool(true)
bool(true)
invalid property
bool(true)
bool(false)
bool(false)
bool(true)
