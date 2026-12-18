--TEST--
AlertDialog validates response maps and escapes markup arguments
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
var_dump($dialog->getCurrentBreakpoint());
$dialog->addResponses(['cancel' => 'Cancel', 42 => 'Save']);
echo $dialog->getResponseLabel('42'), "\n";
foreach ([['first' => 'A', 'cancel' => 'Again'], ['first' => 'A', 'bad' => null]] as $map) {
    try {
        $dialog->addResponses($map);
    } catch (ValueError|TypeError $e) {
        var_dump($dialog->hasResponse('first'));
    }
}
$dialog->formatHeadingMarkup('<b>%s</b>', 'A & B');
$dialog->formatBodyMarkup('<i>%s</i> %d%%', '<x>', 20);
echo $dialog->getHeading(), "\n", $dialog->getBody(), "\n";
$dialog->formatHeading('%s', '<Title>');
$dialog->formatBody('%02d files', 3);
echo $dialog->getHeading(), "\n", $dialog->getBody(), "\n";
var_dump($dialog->getHeadingUseMarkup(), $dialog->getBodyUseMarkup());
try {
    $dialog->formatBodyMarkup('<b>%s', 'oops');
} catch (ValueError $e) {
    echo $dialog->getBody(), "\n";
}
?>
--EXPECT--
NULL
Save
bool(false)
bool(false)
<b>A &amp; B</b>
<i>&lt;x&gt;</i> 20%
<Title>
03 files
bool(false)
bool(false)
03 files
