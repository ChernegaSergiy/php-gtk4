--TEST--
SpinRow passes the parsed value back to GTK and rejects invalid ranges
--EXTENSIONS--
gtk4
--SKIPIF--
<?php
if (!Adw\init()) die('skip no display available');
?>
--FILE--
<?php
Adw\init();
$spin = new Adw\SpinRow();
$spin->setRange(0, 20);
$spin->setDigits(1);
$spin->setStepIncrement(0.5);
$spin->connect('input', function (Adw\SpinRow $row, float &$value): int {
    $value = 4.5;
    return 1;
});
$spin->update();
var_dump($spin->getValue(), $spin->getStepIncrement());
foreach ([fn() => $spin->setDigits(-1), fn() => $spin->setDigits(21),
          fn() => $spin->setRange(NAN, 2), fn() => $spin->setRange(5, 2),
          fn() => $spin->setStepIncrement(INF), fn() => $spin->setValue(NAN)] as $invalid) {
    try {
        $invalid();
    } catch (ValueError $e) {
        echo "rejected\n";
    }
}
?>
--EXPECT--
float(4.5)
float(0.5)
rejected
rejected
rejected
rejected
rejected
rejected
