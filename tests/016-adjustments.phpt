--TEST--
SpinRow shares adjustments with Scale and validates configuration before mutation
--EXTENSIONS--
gtk4
--SKIPIF--
<?php if (!Adw\init()) die('skip no display available'); ?>
--FILE--
<?php
Adw\init();
$adjustment = new Gtk\Adjustment();
$adjustment->configure(2, 0, 10, 0.5, 1, 0);
$row = new Adw\SpinRow();
$row->configure($adjustment, 0.25, 1);
$scale = new Gtk\Scale(['adjustment' => $adjustment]);
$scale->setValue(3.5);
$configuration = static fn() => [
    $row->getAdjustment(), $row->getClimbRate(), $row->getDigits(), $row->getValue(),
];
$expected = [$adjustment, 0.25, 1, 3.5];
var_dump($configuration() === $expected);
foreach ([[-1, 1], [NAN, 2], [1, 21]] as [$rate, $digits]) {
    try {
        $row->configure(null, $rate, $digits);
    } catch (ValueError $e) {
        var_dump($configuration() === $expected);
    }
}
$row->setAdjustment(null);
var_dump($row->getAdjustment() !== $adjustment);
$bp = new Adw\Breakpoint('max-width: 600px');
$bp->setCondition('min-width: 400px');
var_dump(str_contains($bp->getCondition(), '400'));
$window = new Adw\Window();
var_dump($window->getCurrentBreakpoint());
$window->destroy();
?>
--EXPECT--
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
NULL
