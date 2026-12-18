--TEST--
Adwaita dialogs and version-dependent controls
--EXTENSIONS--
gtk4
--SKIPIF--
<?php
if (!class_exists(Adw\Dialog::class)) die('skip requires libadwaita 1.5');
if (!Adw\init()) die('skip no display available');
?>
--FILE--
<?php
Adw\init();
$alert = new Adw\AlertDialog();
$alert->setHeading('Delete?');
$alert->addResponse('delete', 'Delete');
$alert->setResponseAppearance('delete', Adw\ResponseAppearance::DESTRUCTIVE);
$alert->setResponseEnabled('delete', false);
var_dump($alert->getHeading(), $alert instanceof Adw\Dialog);
$about = new Adw\AboutDialog();
$about->setApplicationName('Test');
var_dump($about->application_name);
$prefs = new Adw\PreferencesDialog();
$page = new Adw\PreferencesPage(['title' => 'General']);
$prefs->add($page);
var_dump($prefs->getVisiblePage() === $page);
if (class_exists(Adw\ButtonRow::class)) {
    $button = new Adw\ButtonRow();
    $button->setStartIconName('edit-delete-symbolic');
    $dialog = new Adw\Dialog();
    $spinner = new Adw\Spinner();
    $dialog->setChild($spinner);
    if ($dialog->getChild() !== $spinner || $button->getStartIconName() !== 'edit-delete-symbolic') {
        echo "Unexpected control state\n";
    }
}
?>
--EXPECT--
string(7) "Delete?"
bool(true)
string(4) "Test"
bool(true)
