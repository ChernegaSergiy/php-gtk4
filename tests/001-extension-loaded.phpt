--TEST--
Extension loads and exposes its classes, constants and functions
--EXTENSIONS--
gtk4
--FILE--
<?php
var_dump(extension_loaded('gtk4'));
var_dump((bool) preg_match('/^4\.\d+\.\d+$/', Gtk\version()));
var_dump((bool) preg_match('/^1\.\d+\.\d+$/', Adw\version()));

var_dump(is_subclass_of(Adw\ApplicationWindow::class, Gtk\Window::class));
var_dump(is_subclass_of(Adw\Application::class, Gio\Application::class));
var_dump(is_subclass_of(Adw\SwitchRow::class, Gtk\ListBoxRow::class));
var_dump(is_subclass_of(Adw\Toast::class, Gtk\Widget::class));

var_dump(Gtk\Orientation::VERTICAL, Gtk\Align::CENTER, Gio\ApplicationFlags::NON_UNIQUE);
var_dump(Adw\ColorScheme::FORCE_DARK);

try {
    new Gtk\Orientation();
} catch (Error $e) {
    echo $e->getMessage(), "\n";
}
?>
--EXPECT--
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(false)
int(1)
int(3)
int(32)
int(4)
Cannot instantiate interface Gtk\Orientation
