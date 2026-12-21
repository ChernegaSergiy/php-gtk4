--TEST--
Layout managers cannot be shared between widgets
--EXTENSIONS--
gtk4
--SKIPIF--
<?php
if (!Adw\init()) die('skip no display available');
?>
--FILE--
<?php
Adw\init();
$bin = new Adw\Bin();
$other = new Adw\Bin();
$layout = $bin->getLayoutManager();
var_dump($layout instanceof Gtk\LayoutManager, $layout->getWidget() === $bin);
$bin->setLayoutManager($layout);
try {
    $other->setLayoutManager($layout);
} catch (ValueError $e) {
    echo "already attached\n";
}
$bin->setLayoutManager(null);
var_dump($layout->getWidget());
$other->setLayoutManager($layout);
$layout->layoutChanged();
var_dump($other->getLayoutManager() === $layout);
?>
--EXPECT--
bool(true)
bool(true)
already attached
NULL
bool(true)
