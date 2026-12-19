--TEST--
Gtk CSS providers replace styles and stay alive while attached to the display
--EXTENSIONS--
gtk4
--SKIPIF--
<?php if (!Gtk\init()) die('skip no display available'); ?>
--FILE--
<?php
Gtk\init();
$provider = new Gtk\CssProvider();
$provider->loadFromString('.cover { border-radius: 5.5%; }');
var_dump(str_contains($provider->toString(), '.cover'));
$image = new Gtk\Image();
$image->overflow = Gtk\Overflow::HIDDEN;
var_dump($image->overflow === Gtk\Overflow::HIDDEN);

$file = tempnam(sys_get_temp_dir(), 'gtk-css-');
try {
    file_put_contents($file, '.badge { padding: 4px; }');
    $provider->loadFromPath($file);
} finally {
    unlink($file);
}
$css = $provider->toString();
var_dump(str_contains($css, '.badge'), str_contains($css, '.cover'));
foreach ([
    fn() => $provider->loadFromString("label {}\0button {}"),
    fn() => $provider->loadFromPath($file),
    fn() => $provider->loadFromResource("/test\0.css"),
    fn() => $provider->addToDisplay(-1),
] as $invalid) {
    try {
        $invalid();
    } catch (ValueError $e) {
        echo "rejected\n";
    }
}
unset($invalid);
var_dump($provider->toString() === $css);
$provider->addToDisplay(Gtk\StyleProviderPriority::APPLICATION);
$provider->removeFromDisplay();
$provider->addToDisplay();
$weak = WeakReference::create($provider);
unset($provider);
var_dump($weak->get() instanceof Gtk\CssProvider);
$weak->get()->removeFromDisplay();
var_dump($weak->get());
?>
--EXPECT--
bool(true)
bool(true)
bool(true)
bool(false)
rejected
rejected
rejected
rejected
bool(true)
bool(true)
NULL
