--TEST--
TabPage retains its child and metadata until detached from TabView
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
$page = $view->append($child = new Gtk\Label('A'));
var_dump($page->getKeyword());
$page->setTitle('Notes');
$page->setTooltip('First tab');
$page->setKeyword('draft');
$page->setLoading(true);
var_dump($page->getTitle(), $page->getTooltip(), $page->getKeyword(), $page->getLoading());
var_dump($page->getChild() === $child, $page->getParent());
$page->setKeyword(null);
$page->setTooltip(null);
$page->setIndicatorTooltip('Busy');
var_dump($page->getIndicatorTooltip());
$page->setIndicatorTooltip(null);
var_dump($page->getKeyword(), $page->getTooltip(), $page->getIndicatorTooltip());
$weak = WeakReference::create($page);
unset($page);
gc_collect_cycles();
var_dump($weak->get() === $view->getPage($child), $weak->get()->getTitle());
$view->closePage($weak->get());
gc_collect_cycles();
var_dump($view->getNPages(), $view->getPage($child), $weak->get());
try {
    new Adw\TabPage();
} catch (Error) {
    echo "private constructor\n";
}
?>
--EXPECT--
NULL
string(5) "Notes"
string(9) "First tab"
string(5) "draft"
bool(true)
bool(true)
NULL
string(4) "Busy"
NULL
string(0) ""
string(0) ""
bool(true)
string(5) "Notes"
int(0)
NULL
NULL
private constructor
