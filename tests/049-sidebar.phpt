--TEST--
Sidebar selection spans ordered sections
--EXTENSIONS--
gtk4
--SKIPIF--
<?php
if (!class_exists(Adw\Sidebar::class)) die('skip requires libadwaita 1.9');
if (!Adw\init()) die('skip no display available');
?>
--FILE--
<?php
Adw\init();
$bar = new Adw\Sidebar();
$a = new Adw\SidebarSection();
$b = new Adw\SidebarSection();
$a->append($first = new Adw\SidebarItem('First'));
$b->append($second = new Adw\SidebarItem('Second'));
$bar->append($b);
$bar->insert($a, 0);
$bar->setMode(Adw\SidebarMode::PAGE);
var_dump($bar->getMode(), $a->getSidebar() === $bar, $bar->getSections() === [$a, $b]);
var_dump($bar->getItems() === [$first, $second], $bar->getSection(1) === $b);
$bar->setSelected(1);
var_dump($bar->getSelected(), $bar->getSelectedItem() === $second);
$bar->setSelected(-1);
var_dump($bar->getSelectedItem(), $bar->getSelected());
$bar->remove($a);
var_dump($a->getSidebar(), $bar->getItem(0) === $second);
$bar->removeAll();
var_dump(count($bar->getItems()));
?>
--EXPECT--
int(1)
bool(true)
bool(true)
bool(true)
bool(true)
int(1)
bool(true)
NULL
int(-1)
NULL
bool(true)
int(0)
