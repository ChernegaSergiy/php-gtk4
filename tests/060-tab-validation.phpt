--TEST--
Tab controls reject widget cycles, duplicate parents and detached pages
--EXTENSIONS--
gtk4
--SKIPIF--
<?php
if (!Adw\init()) die('skip no display available');
?>
--FILE--
<?php
Adw\init();
$overview = new Adw\TabOverview();
try {
    $overview->setOpen(true);
} catch (Error $error) {
    echo $error->getMessage(), "\n";
}
$view = new Adw\TabView();
$bar = new Adw\TabBar();
$overview->setChild($view);
$overview->setChild($view);
$old = $view->append($label = new Gtk\Label('old'));
$view->closePage($old);
foreach ([
    fn() => $view->append($overview),
    fn() => $bar->setStartActionWidget($view),
    fn() => $overview->setChild($overview),
    fn() => $view->setPagePinned($old, true),
] as $invalid) {
    try {
        $invalid();
    } catch (ValueError) {
        echo "invalid\n";
    }
}
var_dump($overview->getChild() === $view, $bar->getStartActionWidget());
?>
--EXPECT--
Set a view and child before opening the tab overview
invalid
invalid
invalid
invalid
bool(true)
NULL
