--TEST--
Adwaita clamp layouts validate sizes and length units
--EXTENSIONS--
gtk4
--SKIPIF--
<?php
if (!Adw\init()) die('skip no display available');
?>
--FILE--
<?php
Adw\init();
$layout = new Adw\ClampLayout();
$layout->setMaximumSize(640);
$layout->setTighteningThreshold(300);
$layout->setUnit(Adw\LengthUnit::SP);
var_dump($layout->getMaximumSize(), $layout->getTighteningThreshold(), $layout->getUnit() === Adw\LengthUnit::SP);
foreach ([
    ['setMaximumSize', -1],
    ['setTighteningThreshold', -1],
    ['setUnit', -1],
    ['setUnit', Adw\LengthUnit::SP + 1],
] as [$setter, $value]) {
    try {
        $layout->$setter($value);
    } catch (ValueError $e) {
        echo "invalid\n";
    }
}
var_dump($layout->getMaximumSize(), $layout->getTighteningThreshold(), $layout->getUnit() === Adw\LengthUnit::SP);
?>
--EXPECT--
int(640)
int(300)
bool(true)
invalid
invalid
invalid
invalid
int(640)
int(300)
bool(true)
