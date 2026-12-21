--TEST--
Swipeable provides snap points, progress and gesture bounds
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
$c->append(new Gtk\Label('One'));
$c->append(new Gtk\Label('Two'));
foreach ([$c, new Adw\NavigationView(), new Adw\OverlaySplitView()] as $widget) {
    var_dump($widget instanceof Adw\Swipeable);
}
var_dump(count($c->getSnapPoints()), $c->getProgress(), $c->getCancelProgress());
$area = $c->getSwipeArea(Adw\NavigationDirection::FORWARD, true);
// The carousel has not been allocated any space yet.
var_dump($area === ['x' => 0, 'y' => 0, 'width' => 0, 'height' => 0]);
try {
    $c->getSwipeArea(-1, false);
} catch (ValueError) {
    echo "invalid direction\n";
}
?>
--EXPECT--
bool(true)
bool(true)
bool(true)
int(2)
float(0)
float(0)
bool(true)
invalid direction
