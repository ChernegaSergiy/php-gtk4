--TEST--
Adwaita split buttons keep popovers independent of primary content
--EXTENSIONS--
gtk4
--SKIPIF--
<?php
if (!Adw\init()) die('skip no display available');
?>
--FILE--
<?php
Adw\init();
$button = new Adw\SplitButton();
$popover = new Gtk\Popover();
$button->setPopover($popover);
$button->setLabel('_Open');
$button->setUseUnderline(true);
$button->setCanShrink(true);
$button->setDropdownTooltip('Recent files');
$button->setDirection(Gtk\ArrowType::UP);
var_dump($button->getLabel(), $button->getUseUnderline(), $button->getCanShrink());
var_dump($button->getDropdownTooltip(), $button->getDirection() === Gtk\ArrowType::UP);
$button->setIconName('document-open-symbolic');
var_dump($button->getIconName());
$child = new Gtk\Label('Open');
$button->setChild($child);
var_dump($button->getChild() === $child, $button->getPopover() === $popover);
$button->setPopover(null);
var_dump($button->getPopover());
try {
    $button->setDirection(PHP_INT_MAX);
} catch (ValueError $e) {
    echo "invalid direction\n";
}
?>
--EXPECT--
string(5) "_Open"
bool(true)
bool(true)
string(12) "Recent files"
bool(true)
string(22) "document-open-symbolic"
bool(true)
bool(true)
NULL
invalid direction
