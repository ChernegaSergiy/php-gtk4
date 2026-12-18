--TEST--
ViewStack page identity, metadata and split view geometry
--EXTENSIONS--
gtk4
--SKIPIF--
<?php
if (!Adw\init()) die('skip no display available');
?>
--FILE--
<?php
Adw\init();
$stack = new Adw\ViewStack();
$child = new Gtk\Label('Content');
$page = $stack->addTitledWithIcon($child, 'main', 'Home', 'go-home-symbolic');
$page->setBadgeNumber(3);
var_dump($page instanceof Adw\ViewStackPage, $page === $stack->getPage($child));
var_dump($stack->getPages() === [$page], $page->getChild() === $stack->getChildByName('main'));
var_dump($page->getBadgeNumber(), $page->getIconName());
$other = $stack->addTitled(new Gtk\Label('Other'), null, 'Other');
var_dump($other->getTitle());
$switcher = new Adw\ViewSwitcher();
$switcher->setPolicy(Adw\ViewSwitcherPolicy::WIDE);
var_dump($switcher->getPolicy() === Adw\ViewSwitcherPolicy::WIDE);
foreach ([new Adw\NavigationSplitView(), new Adw\OverlaySplitView()] as $split) {
    $split->setSidebarWidthUnit(Adw\LengthUnit::PX);
    $split->setSidebarWidthFraction(0.4);
    var_dump($split->getSidebarWidthFraction());
}
$weak = WeakReference::create($page);
unset($page);
var_dump($weak->get() === $stack->getPage($child));
$stack->remove($child);
unset($stack);
gc_collect_cycles();
var_dump($weak->get());
?>
--EXPECT--
bool(true)
bool(true)
bool(true)
bool(true)
int(3)
string(16) "go-home-symbolic"
string(5) "Other"
bool(true)
float(0.4)
float(0.4)
bool(true)
NULL
