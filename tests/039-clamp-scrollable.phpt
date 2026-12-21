--TEST--
Adwaita scrollable clamps retain a scrollable child and validate sizing
--EXTENSIONS--
gtk4
--SKIPIF--
<?php
if (!Adw\init()) die('skip no display available');
?>
--FILE--
<?php
Adw\init();
$clamp = new Adw\ClampScrollable();
$window = new Gtk\ScrolledWindow();
$window->setChild(new Gtk\Label('Scrollable'));
$viewport = $window->get('child');
$window->setChild(null);
$clamp->setChild($viewport);
$window->setChild($clamp);
$clamp->setMaximumSize(500);
$clamp->setTighteningThreshold(250);
$clamp->setUnit(Adw\LengthUnit::PT);
var_dump($clamp->getChild() === $viewport, $clamp->getMaximumSize(), $clamp->getTighteningThreshold());
var_dump($clamp->getUnit() === Adw\LengthUnit::PT);
try {
    $clamp->setUnit(99);
} catch (ValueError $e) {
    echo "invalid unit\n";
}
$clamp->setChild(null);
var_dump($clamp->getChild());
?>
--EXPECT--
bool(true)
int(500)
int(250)
bool(true)
invalid unit
NULL
