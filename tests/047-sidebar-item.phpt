--TEST--
Adwaita sidebar items support optional labels, icons and suffixes
--EXTENSIONS--
gtk4
--SKIPIF--
<?php
if (!class_exists(Adw\SidebarItem::class)) die('skip requires libadwaita 1.9');
if (!Adw\init()) die('skip no display available');
?>
--FILE--
<?php
Adw\init();
$item = new Adw\SidebarItem('_Library');
$item->setUseUnderline(true);
$item->setSubtitle('Albums');
$item->setTooltip('Browse');
$item->setIconName('folder-music-symbolic');
$item->setEnabled(false);
$item->setVisible(false);
$item->setDragMotionActivate(true);
var_dump($item->getTitle(), $item->getUseUnderline(), $item->getSubtitle(), $item->getTooltip());
var_dump($item->getIconName(), $item->getEnabled(), $item->getVisible(), $item->getDragMotionActivate());
$suffix = new Gtk\Label('3');
$item->setSuffix($suffix);
var_dump($item->getSuffix() === $suffix);
$item->setSuffix(null);
$item->setSubtitle(null);
var_dump($item->getSuffix(), $item->getSubtitle());
try {
    $item->setIconPaintable($suffix);
} catch (TypeError $e) {
    echo "invalid icon\n";
}
$path = tempnam(sys_get_temp_dir(), 'sidebar-');
try {
    file_put_contents($path, base64_decode('iVBORw0KGgoAAAANSUhEUgAAAAEAAAABCAQAAAC1HAwCAAAAC0lEQVR42mNk+A8AAQUBAScY42YAAAAASUVORK5CYII='));
    $picture = new Gtk\Picture();
    $picture->setFilename($path);
    $icon = $picture->paintable;
    $item->setIconPaintable($icon);
    var_dump($icon !== null && $item->getIconPaintable() === $icon);
    $item->setIconPaintable(null);
    var_dump($item->getIconPaintable());
} finally {
    unlink($path);
}
?>
--EXPECT--
string(8) "_Library"
bool(true)
string(6) "Albums"
string(6) "Browse"
string(21) "folder-music-symbolic"
bool(false)
bool(false)
bool(true)
bool(true)
NULL
NULL
invalid icon
bool(true)
NULL
