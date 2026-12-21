--TEST--
SwipeTracker preserves the target and validates gesture settings
--EXTENSIONS--
gtk4
--SKIPIF--
<?php
if (!Adw\init()) die('skip no display available');
?>
--FILE--
<?php
Adw\init();
$target = new Adw\Carousel();
$tracker = new Adw\SwipeTracker($target);
var_dump($tracker->getSwipeable() === $target);
unset($target);
var_dump($tracker->getSwipeable() instanceof Adw\Carousel);
$tracker->setEnabled(false);
$tracker->setReversed(true);
$tracker->setAllowMouseDrag(true);
$tracker->setAllowLongSwipes(true);
$tracker->setLowerOvershoot(true);
$tracker->setUpperOvershoot(false);
var_dump($tracker->getEnabled(), $tracker->getReversed(), $tracker->getAllowMouseDrag(),
    $tracker->getAllowLongSwipes(), $tracker->getLowerOvershoot(), $tracker->getUpperOvershoot());
if (method_exists($tracker, 'setAllowWindowHandle')) {
    $tracker->setAllowWindowHandle(true);
    if (!$tracker->getAllowWindowHandle()) echo "window handle failed\n";
}
$tracker->shiftPosition(0.5);
try {
    $tracker->shiftPosition(INF);
} catch (ValueError) {
    echo "invalid shift\n";
}
try {
    new Adw\SwipeTracker(new Gtk\Label('Wrong target'));
} catch (TypeError) {
    echo "invalid target\n";
}
?>
--EXPECT--
bool(true)
bool(true)
bool(false)
bool(true)
bool(true)
bool(true)
bool(true)
bool(false)
invalid shift
invalid target
