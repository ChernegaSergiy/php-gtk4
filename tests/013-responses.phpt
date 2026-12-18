--TEST--
Alert response metadata, signals and about dialog credits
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
$alert->addResponse('save', 'Save');
$alert->setResponseAppearance('save', Adw\ResponseAppearance::SUGGESTED);
$alert->setResponseLabel('save', 'Save now');
var_dump($alert->getResponseLabel('save'), $alert->getResponseAppearance('save'));
$alert->connect('response', function ($dialog, $id) { echo "$id\n"; });
$alert->emit('response', 'save');
foreach ([fn() => $alert->setResponseAppearance('save', 99), fn() => $alert->addResponse('save', 'Copy'),
          fn() => $alert->setContentWidth(-2), fn() => $alert->getResponseLabel('bad')] as $invalid) {
    try {
        $invalid();
    } catch (ValueError $e) {
        echo "rejected\n";
    }
}
$alert->removeResponse('save');
var_dump($alert->hasResponse('save'));
$about = new Adw\AboutDialog();
$about->setDevelopers(['Ada', 'Grace']);
$about->addCreditSection('Documentation', ['Lin']);
var_dump($about->getDevelopers() === ['Ada', 'Grace']);
?>
--EXPECT--
string(8) "Save now"
int(1)
save
rejected
rejected
rejected
rejected
bool(false)
bool(true)
