--TEST--
A widget keeps its PHP wrapper, subclass and state for as long as GTK keeps the widget
--EXTENSIONS--
gtk4
--SKIPIF--
<?php if (!Adw\init()) die('skip no display available'); ?>
--FILE--
<?php
Adw\init();

final class Tracked extends Gtk\Label
{
    public ?string $note = null;

    public function __construct(public readonly string $tag)
    {
        parent::__construct($tag);
    }

    public function __destruct()
    {
        echo "destruct {$this->tag}\n";
    }
}

$box = new Gtk\Box();

// Nothing in PHP refers to the label and no handler captures it.
$box->append(new Tracked('first'));
$first = $box->getFirstChild();
$first->note = 'kept';
$id = spl_object_id($first);
unset($first);

echo "fetch again\n";
$again = $box->getFirstChild();
var_dump($again instanceof Tracked, $again->tag, $again->note, spl_object_id($again) === $id);
var_dump($box->getFirstChild() === $again);

// Once GTK lets go of the widget, the wrapper is released with the last PHP reference.
echo "remove first\n";
$box->remove($again);
echo "unset first\n";
unset($again);

// A wrapper that only GTK refers to is released as soon as the widget is removed.
$box->append(new Tracked('second'));
echo "remove second\n";
$box->remove($box->getFirstChild());
var_dump($box->getFirstChild());

// A widget that is still in a tree at shutdown is released with it.
$box->append(new Tracked('last'));
echo "end of script\n";
?>
--EXPECT--
fetch again
bool(true)
string(5) "first"
string(4) "kept"
bool(true)
bool(true)
remove first
unset first
destruct first
remove second
destruct second
NULL
end of script
destruct last
