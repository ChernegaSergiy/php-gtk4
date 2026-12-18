--TEST--
Adwaita navigation, section switchers and preferences
--EXTENSIONS--
gtk4
--SKIPIF--
<?php if (!Adw\init()) die('skip no display available'); ?>
--FILE--
<?php
Adw\init();
$view = new Adw\NavigationView();
$view->setAnimateTransitions(false);
$home = new Adw\NavigationPage(['title' => 'Home']);
$details = new Adw\NavigationPage(['title' => 'Details', 'tag' => 'details']);
$view->add($home);
$view->add($details);
$view->pushByTag('details');
var_dump($view->getVisiblePage() === $details, $view->pop(), $view->getVisiblePage() === $home);

$split = new Adw\NavigationSplitView();
$split->setSidebar(new Adw\NavigationPage(['title' => 'Menu']));
$split->setCollapsed(true);
$overlay = new Adw\OverlaySplitView();
$overlay->setSidebar(new Adw\WindowTitle(['title' => 'Sidebar']));
$overlay->setShowSidebar(false);
var_dump($split->getCollapsed(), $overlay->getShowSidebar());

$stack = new Adw\ViewStack();
$banner = new Adw\Banner(['title' => 'Offline']);
$stack->addTitled($view, 'main', 'Main');
$stack->addTitled($banner, 'status', 'Status');
$stack->setVisibleChildName('status');
var_dump($stack->getVisibleChild() === $banner);
foreach ([new Adw\ViewSwitcher(), new Adw\ViewSwitcherBar()] as $switcher) {
    $switcher->setStack($stack);
    var_dump($switcher->getStack() === $stack);
}

$row = new Adw\ExpanderRow();
$password = new Adw\PasswordEntryRow();
$password->setText('test');
$row->addRow($password);
$spin = new Adw\SpinRow();
$spin->setRange(0, 10);
$spin->setStepIncrement(0.5);
$spin->setDigits(1);
$spin->setValue(2.5);
$row->addRow($spin);
var_dump($password->getText(), $spin->getValue());
?>
--EXPECT--
bool(true)
bool(true)
bool(true)
bool(true)
bool(false)
bool(true)
bool(true)
bool(true)
string(4) "test"
float(2.5)
