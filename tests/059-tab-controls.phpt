--TEST--
TabBar, TabButton and TabOverview share a view and detach from it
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
$bar = new Adw\TabBar();
$button = new Adw\TabButton();
$overview = new Adw\TabOverview();
foreach ([$bar, $button, $overview] as $control) {
    $control->setView($view);
    var_dump($control->getView() === $view);
}
$bar->setAutohide(false);
$bar->setExpandTabs(false);
$bar->setEndActionWidget($button);
var_dump($bar->getAutohide(), $bar->getExpandTabs(), $bar->getEndActionWidget() === $button);
$bar->setEndActionWidget(null);
var_dump($bar->getEndActionWidget());
$overview->setChild($view);
$overview->setEnableSearch(false);
$overview->setEnableNewTab(true);
var_dump($overview->getChild() === $view, $overview->getEnableSearch(), $overview->getEnableNewTab());
$overview->setChild(null);
var_dump($overview->getChild());
foreach ([$bar, $button, $overview] as $control) {
    $control->setView(null);
    var_dump($control->getView());
}
?>
--EXPECT--
bool(true)
bool(true)
bool(true)
bool(false)
bool(false)
bool(true)
NULL
bool(true)
bool(false)
bool(true)
NULL
NULL
NULL
NULL
