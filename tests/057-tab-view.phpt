--TEST--
TabView keeps pinned tabs first and validates membership and positions
--EXTENSIONS--
gtk4
--SKIPIF--
<?php
if (!Adw\init()) die('skip no display available');
?>
--FILE--
<?php
Adw\init();
$view = new Adw\TabView();
var_dump($view->getSelectedPage(), $view->getNthPage(-1));
$a = $view->append($child = new Gtk\Label('A'));
$b = $view->prepend(new Gtk\Label('B'));
$p = $view->appendPinned(new Gtk\Label('P'));
$c = $view->insert(new Gtk\Label('C'), 2);
$q = $view->insertPinned(new Gtk\Label('Q'), 0);
var_dump($view->getNPages(), $view->getNPinnedPages(), $view->getNthPage(5));
var_dump($view->getPage($child) === $a, $view->getNthPage(0) === $q, $view->getPagePosition($c));
$view->setSelectedPage($b);
var_dump($b->getSelected(), $view->selectNextPage(), $view->getSelectedPage() === $c);
var_dump($view->selectPreviousPage(), $view->getSelectedPage() === $b);
var_dump($view->reorderPage($a, 2), $view->getNthPage(2) === $a);
$view->setPagePinned($a, true);
var_dump($a->getPinned(), $view->getNPinnedPages());
$other = new Adw\TabView();
var_dump($other->getPage($child));
foreach ([
    fn() => $view->append($child),
    fn() => $view->prepend($view),
    fn() => $view->insert(new Gtk\Label('Bad'), 0),
    fn() => $view->insertPinned(new Gtk\Label('Bad'), 4),
    fn() => $view->reorderPage($p, 3),
    fn() => $view->reorderPage($c, PHP_INT_MAX),
    fn() => $other->setSelectedPage($a),
    fn() => $other->closePage($b),
] as $invalid) {
    try {
        $invalid();
    } catch (ValueError) {
        echo "invalid\n";
    }
}
?>
--EXPECT--
NULL
NULL
int(5)
int(2)
NULL
bool(true)
bool(true)
int(3)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
int(3)
NULL
invalid
invalid
invalid
invalid
invalid
invalid
invalid
invalid
