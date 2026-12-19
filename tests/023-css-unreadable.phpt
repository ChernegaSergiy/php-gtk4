--TEST--
CssProvider rejects unreadable stylesheets without clearing existing rules
--EXTENSIONS--
gtk4
--SKIPIF--
<?php
$file = tempnam(sys_get_temp_dir(), 'gtk-css-');
chmod($file, 0000);
$readable = is_readable($file);
unlink($file);
if ($readable) die('skip this user can read files with mode 0000');
?>
--FILE--
<?php
$provider = new Gtk\CssProvider();
$provider->loadFromString('.original { padding: 4px; }');
$original = $provider->toString();
$file = tempnam(sys_get_temp_dir(), 'gtk-css-');
try {
    file_put_contents($file, '.replacement { padding: 2px; }');
    chmod($file, 0000);
    try {
        $provider->loadFromPath($file);
    } catch (ValueError $e) {
        echo "rejected\n";
    }
    var_dump($provider->toString() === $original);
} finally {
    unlink($file);
}
?>
--EXPECT--
rejected
bool(true)
