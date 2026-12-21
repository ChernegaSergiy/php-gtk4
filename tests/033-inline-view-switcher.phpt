--TEST--
Adwaita inline view switchers attach and detach stacks and validate display modes
--EXTENSIONS--
gtk4
--SKIPIF--
<?php
if (!class_exists(Adw\InlineViewSwitcher::class)) die('skip requires libadwaita 1.7');
if (!Adw\init()) die('skip no display available');
?>
--FILE--
<?php
Adw\init();
$switcher = new Adw\InlineViewSwitcher();
$stack = new Adw\ViewStack();
$stack->addTitled(new Gtk\Label('Content'), 'page', 'Page');
$switcher->setStack($stack);
$switcher->setCanShrink(true);
$switcher->setHomogeneous(true);
$switcher->setDisplayMode(Adw\InlineViewSwitcherDisplayMode::LABELS);
var_dump($switcher->getStack() === $stack, $switcher->getCanShrink(), $switcher->getHomogeneous());
try {
    $switcher->setDisplayMode(-1);
} catch (ValueError $e) {
    echo "invalid mode\n";
}
var_dump($switcher->getDisplayMode() === Adw\InlineViewSwitcherDisplayMode::LABELS);
$switcher->setStack(null);
var_dump($switcher->getStack());
?>
--EXPECT--
bool(true)
bool(true)
bool(true)
invalid mode
bool(true)
NULL
