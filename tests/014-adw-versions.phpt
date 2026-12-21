--TEST--
Adwaita classes, constants and methods match the build headers
--EXTENSIONS--
gtk4
--FILE--
<?php
ob_start();
(new ReflectionExtension('gtk4'))->info();
$info = ob_get_clean();
if (!preg_match('/libadwaita compiled version\s*=>\s*(\d+\.\d+\.\d+)/', $info, $matches)) {
    throw new RuntimeException('Missing build version');
}
$dialogs = version_compare($matches[1], '1.5.0', '>=');
$controls = version_compare($matches[1], '1.6.0', '>=');
foreach (['Dialog', 'AboutDialog', 'AlertDialog', 'PreferencesDialog'] as $name) {
    var_dump(class_exists("Adw\\$name") === $dialogs);
}
var_dump(interface_exists(Adw\ResponseAppearance::class) === $dialogs);
var_dump(class_exists(Adw\ButtonRow::class) === $controls);
var_dump(class_exists(Adw\Spinner::class) === $controls);
var_dump(method_exists(Adw\AlertDialog::class, 'setPreferWideLayout') === $controls);
$wrap = version_compare($matches[1], '1.7.0', '>=');
var_dump(class_exists(Adw\WrapBox::class) === $wrap);
foreach ([Adw\JustifyMode::class, Adw\PackDirection::class, Adw\WrapPolicy::class] as $enum) {
    var_dump(interface_exists($enum) === $wrap);
}
var_dump(method_exists(Adw\WrapBox::class, 'removeAll') === version_compare($matches[1], '1.8.0', '>='));
?>
--EXPECT--
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
