--TEST--
GObject properties can be read and written by name
--EXTENSIONS--
gtk4
--FILE--
<?php
$toast = new Adw\Toast('First');
var_dump($toast->getTypeName());
var_dump($toast->get('title'));

$toast->set('title', 'Second');
var_dump($toast->getTitle());

$toast->button_label = 'Undo';
var_dump($toast->get('button-label'));
var_dump(isset($toast->timeout), isset($toast->missing));

$toast->timeout = '7';
var_dump($toast->timeout);

$generic = new G\Object();
var_dump($generic->getTypeName());

foreach ([
    fn () => $toast->get('missing'),
    fn () => $toast->set('timeout', []),
    fn () => $toast->missing,
] as $call) {
    try {
        $call();
    } catch (Throwable $e) {
        echo get_class($e), ': ', $e->getMessage(), "\n";
    }
}

try {
    $toast->set('button-label', new stdClass());
} catch (Throwable $e) {
    echo get_class($e), ': ', $e->getMessage(), "\n";
}
?>
--EXPECT--
string(8) "AdwToast"
string(5) "First"
string(6) "Second"
string(4) "Undo"
bool(true)
bool(false)
int(7)
string(7) "GObject"
Error: Undefined property AdwToast::$missing
TypeError: Cannot convert array to GType guint
Error: Undefined property AdwToast::$missing
Error: Object of class stdClass could not be converted to string
