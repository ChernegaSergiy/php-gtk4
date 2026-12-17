--TEST--
PHP classes can extend widgets and must call the parent constructor
--EXTENSIONS--
gtk4
--SKIPIF--
<?php if (!Adw\init()) die('skip no display available'); ?>
--FILE--
<?php
Adw\init();

final class Counter extends Gtk\Button
{
    public int $count = 0;

    public function __construct(public readonly string $name)
    {
        parent::__construct('0');
        $this->connect('clicked', $this->increment(...));
    }

    private function increment(): void
    {
        $this->setLabel((string) ++$this->count);
    }
}

final class Broken extends Gtk\Label
{
    public function __construct()
    {
    }
}

$counter = new Counter('first');
$counter->emit('clicked');
$counter->emit('clicked');
var_dump($counter->count, $counter->getLabel(), $counter->getTypeName());

$box = new Gtk\Box();
$box->append($counter);
unset($counter);

// The handler keeps the wrapper alive, so GTK hands back the same object.
$again = $box->getFirstChild();
var_dump($again instanceof Counter, $again->count, $again->name);
var_dump($again->getNextSibling());

$label = new Gtk\Label('x');

$broken = new Broken();
try {
    $broken->setText('nope');
} catch (Error $e) {
    echo $e->getMessage(), "\n";
}

try {
    $label->__construct('again');
} catch (Error $e) {
    echo $e->getMessage(), "\n";
}

try {
    clone $label;
} catch (Error $e) {
    echo $e->getMessage(), "\n";
}
?>
--EXPECT--
int(2)
string(1) "2"
string(9) "GtkButton"
bool(true)
int(2)
string(5) "first"
NULL
Broken object is not initialized, call parent::__construct() first
Gtk\Label object is already initialized
Trying to clone an uncloneable object of class Gtk\Label
