--TEST--
AlertDialog rejects embedded NULs before looking up or changing responses
--EXTENSIONS--
gtk4
--SKIPIF--
<?php
if (!class_exists(Adw\AlertDialog::class)) die('skip requires libadwaita 1.5');
if (!Adw\init()) die('skip no display available');
?>
--FILE--
<?php
Adw\init();
$dialog = new Adw\AlertDialog();
$dialog->addResponse('ok', 'OK');
$dialog->setDefaultResponse('ok');
$dialog->setDefaultResponse(null);
$dialog->setCloseResponse('cancel');
$id = "ok\0other";
foreach ([
    ['addResponse', "new\0id", 'New'],
    ['addResponse', 'new', "New\0label"],
    ['addResponse', 'ok', "Duplicate\0label"],
    ['hasResponse', $id],
    ['getResponseLabel', $id],
    ['getResponseEnabled', $id],
    ['getResponseAppearance', $id],
    ['setResponseLabel', $id, 'Changed'],
    ['setResponseLabel', 'ok', "Changed\0label"],
    ['setResponseEnabled', $id, false],
    ['setResponseAppearance', $id, Adw\ResponseAppearance::DESTRUCTIVE],
    ['setDefaultResponse', $id],
    ['setCloseResponse', $id],
    ['removeResponse', $id],
] as $call) {
    $method = array_shift($call);
    try {
        $dialog->$method(...$call);
        echo "Accepted $method\n";
    } catch (ValueError $error) {
        if ($method === 'addResponse' && $call[0] === 'ok') {
            var_dump(str_contains($error->getMessage(), '#2'));
        }
    }
}
var_dump($dialog->hasResponse('new'), $dialog->getResponseLabel('ok'),
    $dialog->getResponseEnabled('ok'), $dialog->getResponseAppearance('ok'),
    $dialog->getDefaultResponse(), $dialog->getCloseResponse());
?>
--EXPECT--
bool(true)
bool(false)
string(2) "OK"
bool(true)
int(0)
NULL
string(6) "cancel"
