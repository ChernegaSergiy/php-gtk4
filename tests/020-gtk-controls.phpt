--TEST--
Playback controls, grouped toggles, search and popover state
--EXTENSIONS--
gtk4
--SKIPIF--
<?php if (!Adw\init()) die('skip no display available'); ?>
--FILE--
<?php
Adw\init();
$progress = new Gtk\ProgressBar();
$progress->setPulseStep(0.125);
$progress->setEllipsize(Pango\EllipsizeMode::END);
var_dump($progress->getPulseStep(), $progress->getEllipsize() === Pango\EllipsizeMode::END);
$scale = new Gtk\Scale();
$scale->setValuePos(Gtk\PositionType::TOP);
var_dump($scale->getValuePos() === Gtk\PositionType::TOP);
$search = new Gtk\SearchEntry();
$search->setPlaceholderText('Artists');
var_dump($search->getPlaceholderText());
$a = new Gtk\ToggleButton();
$b = new Gtk\ToggleButton();
$b->setGroup($a);
$a->setActive(true);
$b->setActive(true);
var_dump($a->getActive());
$b->setGroup(null);
$button = new Gtk\MenuButton();
$button->setPopover($menu = new Gtk\Popover());
$menu->setHasArrow(false);
var_dump($button->getPopover() === $menu, $menu->getHasArrow());
?>
--EXPECT--
float(0.125)
bool(true)
bool(true)
string(7) "Artists"
bool(false)
bool(true)
bool(false)
