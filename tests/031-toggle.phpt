--TEST--
Adwaita toggles expose labels, child widgets and accessibility settings
--EXTENSIONS--
gtk4
--SKIPIF--
<?php
if (!class_exists(Adw\Toggle::class)) die('skip requires libadwaita 1.7');
if (!Adw\init()) die('skip no display available');
?>
--FILE--
<?php
Adw\init();
$toggle = new Adw\Toggle();
$toggle->setName('albums');
$toggle->setLabel('_Albums');
$toggle->setIconName('media-optical-symbolic');
$toggle->setUseUnderline(true);
$toggle->setEnabled(false);
$toggle->setTooltip('Browse albums');
var_dump($toggle->getName(), $toggle->getLabel(), $toggle->getIconName());
var_dump($toggle->getUseUnderline(), $toggle->getEnabled(), $toggle->getTooltip());
if (method_exists($toggle, 'setDescription')) {
    $toggle->setDescription('All albums');
    if ($toggle->getDescription() !== 'All albums') echo "wrong description\n";
}
$child = new Gtk\Label('Albums');
$toggle->setChild($child);
var_dump($toggle->getChild() === $child);
$toggle->setChild(null);
$toggle->setName(null);
var_dump($toggle->getChild(), $toggle->getName());
?>
--EXPECT--
string(6) "albums"
string(7) "_Albums"
string(22) "media-optical-symbolic"
bool(true)
bool(false)
string(13) "Browse albums"
bool(true)
NULL
NULL
