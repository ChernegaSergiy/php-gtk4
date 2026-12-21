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
var_dump($switcher->getStack() === $stack, $switcher->getCanShrink(), $switcher->getHomogeneous());
foreach ([
    Adw\InlineViewSwitcherDisplayMode::LABELS,
    Adw\InlineViewSwitcherDisplayMode::ICONS,
    Adw\InlineViewSwitcherDisplayMode::BOTH,
] as $mode) {
    $switcher->setDisplayMode($mode);
    var_dump($switcher->getDisplayMode() === $mode);
}
foreach ([-1, Adw\InlineViewSwitcherDisplayMode::BOTH + 1] as $invalid) {
    try {
        $switcher->setDisplayMode($invalid);
    } catch (ValueError $e) {
        echo "invalid mode\n";
    }
    var_dump($switcher->getDisplayMode() === Adw\InlineViewSwitcherDisplayMode::BOTH);
}
$switcher->setStack(null);
var_dump($switcher->getStack());
?>
--EXPECT--
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
invalid mode
bool(true)
invalid mode
bool(true)
NULL
