--TEST--
Adwaita bottom sheets expose independent content, bar and sheet widgets
--EXTENSIONS--
gtk4
--SKIPIF--
<?php
if (!class_exists(Adw\BottomSheet::class)) die('skip requires libadwaita 1.6');
if (!Adw\init()) die('skip no display available');
?>
--FILE--
<?php
Adw\init();
$view = new Adw\BottomSheet();
foreach (['Content', 'Sheet', 'BottomBar'] as $slot) {
    $widget = new Gtk\Label($slot);
    $view->{'set' . $slot}($widget);
    var_dump($view->{'get' . $slot}() === $widget);
}
$view->setOpen(true);
$view->setAlign(0.25);
$view->setModal(false);
$view->setFullWidth(true);
var_dump($view->getOpen(), $view->getAlign(), $view->getModal(), $view->getFullWidth());
foreach ([NAN, -0.1, 1.1] as $value) {
    try {
        $view->setAlign($value);
    } catch (ValueError $e) {
        echo "invalid\n";
    }
}
$view->setOpen(false);
$view->setBottomBar(null);
var_dump($view->getBottomBar());
?>
--EXPECT--
bool(true)
bool(true)
bool(true)
bool(true)
float(0.25)
bool(false)
bool(true)
invalid
invalid
invalid
NULL
