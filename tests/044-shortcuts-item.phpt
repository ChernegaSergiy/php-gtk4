--TEST--
Adwaita shortcuts items support accelerators, actions and text direction
--EXTENSIONS--
gtk4
--SKIPIF--
<?php
if (!class_exists(Adw\ShortcutsItem::class)) die('skip requires libadwaita 1.8');
if (!Adw\init()) die('skip no display available');
?>
--FILE--
<?php
Adw\init();
$item = new Adw\ShortcutsItem('Help', 'F1');
var_dump($item->getTitle(), $item->getAccelerator());
$item->setTitle('Search');
$item->setSubtitle('Find a song');
$item->setAccelerator('<Control>f');
$item->setDirection(Gtk\TextDirection::RTL);
var_dump($item->getTitle(), $item->getSubtitle(), $item->getAccelerator());
foreach ([-1, Gtk\TextDirection::RTL + 1, PHP_INT_MAX] as $invalid) {
    try {
        $item->setDirection($invalid);
    } catch (ValueError $e) {
        echo "invalid direction\n";
    }
}
var_dump($item->getDirection() === Gtk\TextDirection::RTL);
$action = Adw\ShortcutsItem::fromAction('Open', 'app.open');
var_dump($action->getTitle(), $action->getActionName());
$action->setActionName('win.open');
var_dump($action->getActionName());
?>
--EXPECT--
string(4) "Help"
string(2) "F1"
string(6) "Search"
string(11) "Find a song"
string(10) "<Control>f"
invalid direction
invalid direction
invalid direction
bool(true)
string(4) "Open"
string(8) "app.open"
string(8) "win.open"
