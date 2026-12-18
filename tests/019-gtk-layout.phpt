--TEST--
Grid coordinates and FlowBox selection preserve child identity
--EXTENSIONS--
gtk4
--SKIPIF--
<?php if (!Adw\init()) die('skip no display available'); ?>
--FILE--
<?php
Adw\init();
$grid = new Gtk\Grid();
$grid->attach($label = new Gtk\Label('Album'), 1, 0);
$grid->insertColumn(0);
var_dump($grid->getChildAt(1, 0), $grid->getChildAt(2, 0) === $label);
$flow = new Gtk\FlowBox();
$flow->setSelectionMode(Gtk\SelectionMode::MULTIPLE);
$flow->append($title = new Gtk\Label('Track'));
$flow->append(new Gtk\Label('Artist'));
$first = $flow->getChildAtIndex(0);
var_dump($first->getChild() === $title, $first->getIndex());
$flow->selectChild($first);
var_dump($first->isSelected(), $flow->getSelectedChildren() === [$first]);
$flow->selectAll();
var_dump(count($flow->getSelectedChildren()));
$flow->unselectAll();
var_dump($first->isSelected());
?>
--EXPECT--
NULL
bool(true)
bool(true)
int(0)
bool(true)
bool(true)
int(2)
bool(false)
