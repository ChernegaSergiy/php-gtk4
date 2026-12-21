--TEST--
Adwaita breakpoint bins manage children and retain breakpoints
--EXTENSIONS--
gtk4
--SKIPIF--
<?php
if (!Adw\init()) die('skip no display available');
?>
--FILE--
<?php
Adw\init();
$bin = new Adw\BreakpointBin();
$label = new Gtk\Label('Wide');
$bin->setChild($label);
$point = new Adw\Breakpoint('max-width: 500px');
$point->addSetter($label, 'label', 'Narrow');
$bin->addBreakpoint($point);
var_dump($bin->getChild() === $label, $bin->getCurrentBreakpoint());
if (method_exists($bin, 'removeBreakpoint')) {
    $bin->removeBreakpoint($point);
    $bin->addBreakpoint($point);
}
unset($bin);
var_dump($point->getCondition());
?>
--EXPECT--
bool(true)
NULL
string(16) "max-width: 500px"
