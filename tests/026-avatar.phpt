--TEST--
Adwaita avatars support initials, fallback icons and custom images
--EXTENSIONS--
gtk4
--SKIPIF--
<?php if (!Adw\init()) die('skip no display available'); ?>
--FILE--
<?php
Adw\init();
$avatar = new Adw\Avatar(['size' => 32]);
$avatar->setText('Леся Українка');
$avatar->setShowInitials(true);
$avatar->setIconName('avatar-default-symbolic');
var_dump($avatar->getSize(), $avatar->getText() === 'Леся Українка', $avatar->getShowInitials());
var_dump($avatar->getIconName());
$avatar->setText(null);
$avatar->setIconName(null);
$avatar->setSize(48);
var_dump($avatar->getSize(), $avatar->getIconName());
$avatar->setCustomImage(null);
var_dump($avatar->getCustomImage());
try {
    $avatar->setCustomImage(new Gtk\Label('Invalid'));
} catch (TypeError $e) {
    echo "Not paintable\n";
}
try {
    $avatar->setSize(-2);
} catch (ValueError $e) {
    echo "Invalid size\n";
}
?>
--EXPECT--
int(32)
bool(true)
bool(true)
string(23) "avatar-default-symbolic"
int(48)
NULL
NULL
Not paintable
Invalid size
