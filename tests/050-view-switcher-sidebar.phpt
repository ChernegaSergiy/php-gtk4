--TEST--
ViewSwitcherSidebar binds and releases its stack and placeholder
--EXTENSIONS--
gtk4
--SKIPIF--
<?php
if (!class_exists(Adw\ViewSwitcherSidebar::class)) die('skip requires libadwaita 1.9');
if (!Adw\init()) die('skip no display available');
?>
--FILE--
<?php
Adw\init();
$bar = new Adw\ViewSwitcherSidebar();
$bar->setStack($stack = new Adw\ViewStack());
$bar->setPlaceholder($label = new Gtk\Label('Empty'));
$bar->setMode(Adw\SidebarMode::PAGE);
var_dump($bar->getStack() === $stack, $bar->getPlaceholder() === $label, $bar->getMode());
try {
    $bar->setMode(99);
} catch (ValueError) {
    echo "invalid mode\n";
}
$bar->setStack(null);
$bar->setPlaceholder(null);
var_dump($bar->getStack(), $bar->getPlaceholder());
?>
--EXPECT--
bool(true)
bool(true)
int(1)
invalid mode
NULL
NULL
