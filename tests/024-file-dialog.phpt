--TEST--
FileDialog preserves labels, modality and initial paths
--EXTENSIONS--
gtk4
--FILE--
<?php
$dialog = new Gtk\FileDialog();
$dialog->setTitle('Music');
$dialog->setModal(false);
$dialog->setAcceptLabel('Choose');
var_dump($dialog->getTitle(), $dialog->getModal(), $dialog->getAcceptLabel());
$dialog->setInitialFile(__FILE__);
var_dump($dialog->getInitialFile() === __FILE__);
var_dump($dialog->getInitialFolder() === __DIR__);
var_dump($dialog->getInitialName() === basename(__FILE__));
$dialog->setInitialFolder(sys_get_temp_dir());
$dialog->setInitialName('song.mp3');
var_dump($dialog->getInitialFolder() === sys_get_temp_dir(), $dialog->getInitialName());
$dialog->setAcceptLabel(null);
var_dump($dialog->getAcceptLabel());
$dialog->cancel();
?>
--EXPECT--
string(5) "Music"
bool(false)
string(6) "Choose"
bool(true)
bool(true)
bool(true)
bool(true)
string(8) "song.mp3"
NULL
