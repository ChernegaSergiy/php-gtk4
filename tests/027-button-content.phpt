--TEST--
Adwaita button content combines an icon, mnemonic and shrinkable label
--EXTENSIONS--
gtk4
--SKIPIF--
<?php if (!Adw\init()) die('skip no display available'); ?>
--FILE--
<?php
Adw\init();
$content = new Adw\ButtonContent();
$content->setLabel('_Open');
$content->setIconName('document-open-symbolic');
$content->setUseUnderline(true);
$content->setCanShrink(true);
$button = new Gtk\Button();
$button->setChild($content);
var_dump($button->getFirstChild() === $content);
var_dump($content->getLabel(), $content->getIconName());
var_dump($content->getUseUnderline(), $content->getCanShrink());
$content->setLabel('Open');
$content->setUseUnderline(false);
$content->setCanShrink(false);
var_dump($content->getLabel(), $content->getUseUnderline(), $content->getCanShrink());
?>
--EXPECT--
bool(true)
string(5) "_Open"
string(22) "document-open-symbolic"
bool(true)
bool(true)
string(4) "Open"
bool(false)
bool(false)
