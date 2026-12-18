--TEST--
Navigation stack snapshots, replacement and validation
--EXTENSIONS--
gtk4
--SKIPIF--
<?php
if (!Adw\init()) die('skip no display available');
?>
--FILE--
<?php
Adw\init();
$view = new Adw\NavigationView();
$view->setAnimateTransitions(false);
$home = new Adw\NavigationPage(['title' => 'Home', 'tag' => 'home']);
$next = new Adw\NavigationPage(['title' => 'Next', 'tag' => 'next']);
$view->add($home);
$view->add($next);
$view->replaceWithTags(['home', 'next']);
$snapshot = $view->getNavigationStack();
var_dump($view->findPage('next') === $next, $view->findPage('missing'));
var_dump($view->getPreviousPage($next) === $home, $view->popToTag('home'));
var_dump($snapshot === [$home, $next], $view->getNavigationStack() === [$home]);
$view->replace([$home, $next]);
var_dump($view->popToPage($home));
foreach ([fn() => $view->replace([$home, $home]), fn() => $view->replaceWithTags(['missing']),
          fn() => $view->replace([$home, 1]), fn() => $view->replaceWithTags([false])] as $invalid) {
    try {
        $invalid();
    } catch (ValueError|TypeError $e) {
        echo get_class($e), "\n";
    }
}
var_dump($view->getNavigationStack() === [$home]);
$view->replace([]);
var_dump($view->getNavigationStack(), $view->getVisiblePage());
?>
--EXPECT--
bool(true)
NULL
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
ValueError
ValueError
TypeError
TypeError
bool(true)
array(0) {
}
NULL
