--TEST--
ViewStackPages tracks page changes and retains its stack
--EXTENSIONS--
gtk4
--SKIPIF--
<?php
if (!Adw\init()) die('skip no display available');
?>
--FILE--
<?php
Adw\init();
$stack = new Adw\ViewStack();
$model = $stack->getPagesModel();
$snapshot = $stack->getPages();
$a = $stack->add(new Gtk\Label('A'));
$b = $stack->add($child = new Gtk\Label('B'));
var_dump(count($snapshot), $model->getNItems(), $model->getItem(1) === $b, $model->getItem(-1));
$model->setSelectedPage($b);
var_dump($stack->getVisibleChild() === $child);
$stack->remove($child);
try {
    $model->setSelectedPage($b);
} catch (ValueError) {
    echo "removed page\n";
}
$model->setSelectedPage($a);
unset($stack);
var_dump($model->getNItems(), $model->getSelectedPage() === $a);
?>
--EXPECT--
int(0)
int(2)
bool(true)
NULL
bool(true)
removed page
int(1)
bool(true)
