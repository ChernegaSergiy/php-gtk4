--TEST--
Adwaita wrap layouts expose spacing, alignment and wrapping policies
--EXTENSIONS--
gtk4
--SKIPIF--
<?php
if (!class_exists(Adw\WrapLayout::class)) die('skip requires libadwaita 1.7');
if (!Adw\init()) die('skip no display available');
?>
--FILE--
<?php
Adw\init();
$layout = new Adw\WrapLayout();
$layout->setChildSpacing(4);
$layout->setLineSpacing(6);
$layout->setJustify(Adw\JustifyMode::SPREAD);
$layout->setWrapPolicy(Adw\WrapPolicy::NATURAL);
$layout->setAlign(0.5);
$layout->setWrapReverse(true);
var_dump($layout->getChildSpacing(), $layout->getLineSpacing(), $layout->getAlign());
var_dump($layout->getJustify() === Adw\JustifyMode::SPREAD, $layout->getWrapPolicy() === Adw\WrapPolicy::NATURAL, $layout->getWrapReverse());
foreach (['setAlign' => NAN, 'setLineSpacing' => -1, 'setNaturalLineLength' => -2, 'setWrapPolicy' => 99] as $setter => $value) {
    try {
        $layout->$setter($value);
    } catch (ValueError $e) {
        echo "invalid\n";
    }
}
?>
--EXPECT--
int(4)
int(6)
float(0.5)
bool(true)
bool(true)
bool(true)
invalid
invalid
invalid
invalid
