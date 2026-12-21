--TEST--
Adwaita shortcut labels display accelerators and disabled text
--EXTENSIONS--
gtk4
--SKIPIF--
<?php
if (!class_exists(Adw\ShortcutLabel::class)) die('skip requires libadwaita 1.8');
if (!Adw\init()) die('skip no display available');
?>
--FILE--
<?php
Adw\init();
$label = new Adw\ShortcutLabel('<Control>o');
var_dump($label instanceof Gtk\Widget, $label->getAccelerator());
$label->setDisabledText('Unassigned');
$label->setAccelerator('');
var_dump($label->getDisabledText(), $label->getAccelerator());
$label->setAccelerator('F1');
var_dump($label->getAccelerator());
try {
    new Adw\ShortcutLabel("F1\0F2");
} catch (ValueError $e) {
    echo "invalid accelerator\n";
}
?>
--EXPECT--
bool(true)
string(10) "<Control>o"
string(10) "Unassigned"
string(0) ""
string(2) "F1"
invalid accelerator
