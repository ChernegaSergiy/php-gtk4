--TEST--
MultiLayoutView moves shared widgets between named layout slots
--EXTENSIONS--
gtk4
--SKIPIF--
<?php
if (!class_exists(Adw\MultiLayoutView::class)) die('skip requires libadwaita 1.6');
if (!Adw\init()) die('skip no display available');
?>
--FILE--
<?php
Adw\init();
$view = new Adw\MultiLayoutView();
var_dump($view->getLayout(), $view->getLayoutName(), $view->getChild('missing'));
$a = new Adw\Layout($first = new Adw\LayoutSlot('editor'));
$b = new Adw\Layout($second = new Adw\LayoutSlot('editor'));
var_dump($a->getName(), $a->getContent() === $first, $first->getSlotId());
$a->setName('wide');
$b->setName('narrow');
$view->addLayout($a);
$view->addLayout($b);
$view->setChild('editor', $label = new Gtk\Label('Draft'));
$window = new Gtk\Window();
$window->setChild($view);
var_dump($view->getLayout() === $a, $label->getParent() === $first);
$label->setText('Edited');
$view->setLayoutName('narrow');
var_dump($view->getLayoutByName('narrow') === $b, $label->getParent() === $second);
var_dump($view->getChild('editor') === $label, $label->getText());
$view->setLayout($a);
var_dump($view->getLayoutName(), $label->getParent() === $first);
$view->setChild('editor', $replacement = new Gtk\Label('Next'));
var_dump($label->getParent(), $replacement->getParent() === $first);
$view->removeLayout($a);
var_dump($view->getLayout() === $b, $view->getLayoutByName('wide'));
$view->removeLayout($b);
var_dump($view->getLayout(), $replacement->getParent());
$window->destroy();
?>
--EXPECT--
NULL
NULL
NULL
NULL
bool(true)
string(6) "editor"
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
string(6) "Edited"
string(4) "wide"
bool(true)
NULL
bool(true)
bool(true)
NULL
NULL
NULL
