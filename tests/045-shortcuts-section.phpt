--TEST--
Adwaita shortcut sections retain their items and allow an optional title
--EXTENSIONS--
gtk4
--SKIPIF--
<?php
if (!class_exists(Adw\ShortcutsSection::class)) die('skip requires libadwaita 1.8');
if (!Adw\init()) die('skip no display available');
?>
--FILE--
<?php
Adw\init();
$section = new Adw\ShortcutsSection();
var_dump($section->getTitle());
$section->setTitle('Playback');
var_dump($section->getTitle());
$section->setTitle(null);
var_dump($section->getTitle());
$item = new Adw\ShortcutsItem('Play', 'space');
$ref = WeakReference::create($item);
$section->add($item);
unset($item);
var_dump($ref->get()->getTitle());
unset($section);
var_dump($ref->get());
?>
--EXPECT--
NULL
string(8) "Playback"
NULL
string(4) "Play"
NULL
