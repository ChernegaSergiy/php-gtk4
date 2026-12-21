--TEST--
Carousel manages page order, scrolling and interactive settings
--EXTENSIONS--
gtk4
--SKIPIF--
<?php
if (!Adw\init()) die('skip no display available');
?>
--FILE--
<?php
Adw\init();
$c = new Adw\Carousel();
$c->setRevealDuration(0);
$c->append($b = new Gtk\Label('B'));
$c->prepend($a = new Gtk\Label('A'));
$c->insert($middle = new Gtk\Label('Middle'), 1);
var_dump($c->getNPages(), $c->getNthPage(1) === $middle, $c->getNthPage(3));
$c->reorder($middle, 0);
var_dump($c->getNthPage(0) === $middle);
$c->scrollTo($b, false);
var_dump(is_float($c->getPosition()));
$c->remove($a);
var_dump($c->getNPages(), $a->getParent());
$c->setSpacing(12);
$c->setInteractive(false);
$c->setAllowMouseDrag(false);
$c->setAllowScrollWheel(false);
$c->setAllowLongSwipes(true);
var_dump($c->getSpacing(), $c->getInteractive(), $c->getAllowMouseDrag(), $c->getAllowScrollWheel(), $c->getAllowLongSwipes());
foreach ([fn() => $c->append($b), fn() => $c->scrollTo($a), fn() => $c->setSpacing(-1)] as $invalid) {
    try {
        $invalid();
    } catch (ValueError) {
        echo "invalid\n";
    }
}
?>
--EXPECT--
int(3)
bool(true)
NULL
bool(true)
bool(true)
int(2)
NULL
int(12)
bool(false)
bool(false)
bool(false)
bool(true)
invalid
invalid
invalid
