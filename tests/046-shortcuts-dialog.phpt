--TEST--
Adwaita shortcuts dialogs retain sections and reject other object types
--EXTENSIONS--
gtk4
--SKIPIF--
<?php
if (!class_exists(Adw\ShortcutsDialog::class)) die('skip requires libadwaita 1.8');
if (!Adw\init()) die('skip no display available');
?>
--FILE--
<?php
Adw\init();
$dialog = new Adw\ShortcutsDialog();
$dialogRef = WeakReference::create($dialog);
var_dump($dialog instanceof Adw\Dialog);
$section = new Adw\ShortcutsSection('Playback');
$section->add(new Adw\ShortcutsItem('Play', 'space'));
$ref = WeakReference::create($section);
$dialog->add($section);
unset($section);
var_dump($ref->get()->getTitle());
try {
    $dialog->add(new Adw\ShortcutsItem('Help', 'F1'));
} catch (TypeError $e) {
    echo "expected section\n";
}
// libadwaita may retain the section beyond the dialog's lifetime.
unset($dialog);
var_dump($dialogRef->get());
?>
--EXPECT--
bool(true)
string(8) "Playback"
expected section
NULL
