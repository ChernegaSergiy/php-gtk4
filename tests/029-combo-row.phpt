--TEST--
Adwaita combo rows validate string choices and selection
--EXTENSIONS--
gtk4
--SKIPIF--
<?php
if (!Adw\init()) die('skip no display available');
?>
--FILE--
<?php
Adw\init();
$row = new Adw\ComboRow();
$row->setItems(['One', 'Два']);
$row->setSelected(1);
$row->setUseSubtitle(true);
$row->setEnableSearch(true);
var_dump($row->getSelected(), $row->getUseSubtitle(), $row->getEnableSearch());
if (method_exists($row, 'setSearchMatchMode')) {
    $row->setSearchMatchMode(Gtk\StringFilterMatchMode::PREFIX);
    if ($row->getSearchMatchMode() !== Gtk\StringFilterMatchMode::PREFIX) echo "wrong mode\n";
}
foreach ([-1, 2, PHP_INT_MAX] as $index) {
    try {
        $row->setSelected($index);
    } catch (ValueError $e) {
        echo "invalid index\n";
    }
}
try {
    $row->setItems(['New', "bad\0value"]);
} catch (ValueError $e) {
    echo $row->getSelectedItem(), "\n";
}
$row->setItems([]);
var_dump($row->getSelectedItem());
?>
--EXPECT--
int(1)
bool(true)
bool(true)
invalid index
invalid index
invalid index
Два
NULL
