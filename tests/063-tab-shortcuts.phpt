--TEST--
TabViewShortcuts configures and validates keyboard shortcuts
--EXTENSIONS--
gtk4
--SKIPIF--
<?php
if (!Adw\init()) die('skip no display available');
?>
--FILE--
<?php
Adw\init();
$view = new Adw\TabView();
$view->setShortcuts(Adw\TabViewShortcuts::ALL_SHORTCUTS);
$view->removeShortcuts(Adw\TabViewShortcuts::ALT_ZERO);
$view->addShortcuts(Adw\TabViewShortcuts::ALT_ZERO);
$view->setShortcuts(Adw\TabViewShortcuts::NONE);
foreach ([-1, 4096] as $flags) {
    try {
        $view->addShortcuts($flags);
    } catch (ValueError) {
        echo "invalid\n";
    }
}
var_dump(Adw\TabViewShortcuts::ALL_SHORTCUTS);
?>
--EXPECT--
invalid
invalid
int(4095)
