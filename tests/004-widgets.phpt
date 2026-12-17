--TEST--
Widgets build a tree and keep one PHP wrapper per GObject
--EXTENSIONS--
gtk4
--SKIPIF--
<?php if (!Adw\init()) die('skip no display available'); ?>
--FILE--
<?php
var_dump(Adw\init());

$box = new Gtk\Box(Gtk\Orientation::VERTICAL, 6);
$label = new Gtk\Label('Hello');
$button = new Gtk\Button('Press');
$entry = new Gtk\Entry();

$box->append($label);
$box->append($button);
$box->prepend($entry);

var_dump($label->getParent() === $box);
var_dump($box->getSpacing(), $box->orientation);
var_dump($label->getText(), $button->getLabel());

$entry->setText('typed');
var_dump($entry->getText());

$button->addCssClass('suggested-action');
var_dump($button->hasCssClass('suggested-action'));

$button->setSensitive(false);
var_dump($button->getSensitive());
$button->setSensitive(true);

$clicked = 0;
$button->connect('clicked', function (Gtk\Button $b) use (&$clicked) {
    $clicked++;
    $b->setLabel("Pressed $clicked");
});
var_dump($button->activate(), $button->activate());
var_dump($clicked, $button->getLabel());

// Adwaita rows are list box rows, so GTK does not wrap them in another row.
$row = new Adw\SwitchRow();
$list = new Gtk\ListBox();
$list->append($row);
var_dump(get_class($row->getParent()));
$row->setActive(true);
var_dump($row->getActive(), $row->getIndex());

$window = new Gtk\Window(['title' => 'From properties', 'default_width' => 320]);
var_dump($window->getTitle(), $window->default_width);
$window->setChild($box);
var_dump($box->getParent() === $window);
$window->destroy();

$manager = Adw\StyleManager::getDefault();
var_dump($manager === Adw\StyleManager::getDefault());
try {
    new Adw\StyleManager();
} catch (Error $e) {
    echo $e->getMessage(), "\n";
}

try {
    new Gtk\Widget();
} catch (Error $e) {
    echo $e->getMessage(), "\n";
}
?>
--EXPECT--
bool(true)
bool(true)
int(6)
int(1)
string(5) "Hello"
string(5) "Press"
string(5) "typed"
bool(true)
bool(false)
bool(true)
bool(true)
int(2)
string(9) "Pressed 2"
string(11) "Gtk\ListBox"
bool(true)
int(0)
string(15) "From properties"
int(320)
bool(true)
bool(true)
Call to private Adw\StyleManager::__construct() from global scope
Cannot instantiate abstract GType GtkWidget
