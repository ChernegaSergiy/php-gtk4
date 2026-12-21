--TEST--
Adwaita bins replace and detach their child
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
$child = new Gtk\Label('First');
$bin->setChild($child);
var_dump($bin->getChild() === $child);
$bin->setChild(new Gtk\Label('Second'));
var_dump($child->getParent(), $bin->getChild()->getText());
$bin->setChild(null);
var_dump($bin->getChild());
?>
--EXPECT--
bool(true)
NULL
string(6) "Second"
NULL
