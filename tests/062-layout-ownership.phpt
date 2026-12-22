--TEST--
Layout ownership, invalid names and detached layouts
--EXTENSIONS--
gtk4
--SKIPIF--
<?php
if (!class_exists(Adw\MultiLayoutView::class)) die('skip requires libadwaita 1.6');
if (!Adw\init()) die('skip no display available');
?>
--FILE--
<?php
Adw\init();
$view = new Adw\MultiLayoutView();
$other = new Adw\MultiLayoutView();
$a = new Adw\Layout(new Gtk\Label('A'));
$b = new Adw\Layout(new Gtk\Label('B'));
$a->setName('first');
$b->setName('first');
$view->addLayout($a);
function invalid(callable $call): void {
    try {
        $call();
    } catch (ValueError) {
        echo "invalid\n";
    }
}
invalid(fn() => $view->addLayout($a));
invalid(fn() => $view->addLayout($b));
invalid(fn() => $other->addLayout($a));
invalid(fn() => $other->removeLayout($a));
invalid(fn() => $other->setLayout($a));
invalid(fn() => $view->setLayoutName('unknown'));
invalid(fn() => $view->setChild('recursive', $view));
$view->setChild('left', $child = new Gtk\Label('Shared'));
invalid(fn() => $view->setChild('right', $child));
$view->setChild('left', new Gtk\Label('Replacement'));
$view->setChild('right', $child);
var_dump($view->getChild('right') === $child);
$b->setName(null);
$view->addLayout($b);
$b->setName('second');
$b->setName(null);
var_dump($b->getName());
$b->setName('second');
invalid(fn() => $b->setName('first'));
$weak = WeakReference::create($b);
unset($b);
gc_collect_cycles();
var_dump($weak->get() !== null && $weak->get() === $view->getLayoutByName('second'));
$view->removeLayout($weak->get());
gc_collect_cycles();
var_dump($weak->get());
unset($view);
gc_collect_cycles();
invalid(fn() => $a->setName('detached'));
invalid(fn() => $a->set('name', 'detached'));
$other->addLayout($a);
$a->setName('reused');
var_dump($other->getLayoutName());
?>
--EXPECT--
invalid
invalid
invalid
invalid
invalid
invalid
invalid
invalid
bool(true)
NULL
invalid
bool(true)
NULL
invalid
invalid
string(6) "reused"
