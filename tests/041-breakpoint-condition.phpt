--TEST--
Adwaita breakpoint conditions compose without consuming their operands
--EXTENSIONS--
gtk4
--SKIPIF--
<?php
if (!Adw\init()) die('skip no display available');
?>
--FILE--
<?php
Adw\init();
use Adw\BreakpointCondition as Condition;
$width = Condition::length(Adw\BreakpointConditionLengthType::MAX_WIDTH, 320, Adw\LengthUnit::PX);
$ratio = Condition::ratio(Adw\BreakpointConditionRatioType::MIN_ASPECT_RATIO, 16, 9);
$point = new Adw\Breakpoint($width->andWith($ratio));
$copy = $point->getConditionObject();
$point->setCondition($width->orWith($ratio));
echo $copy, "\n", $point->getCondition(), "\n";
$point->setCondition('min-height: 200px');
echo $point->getConditionObject(), "\n";
$point->setCondition(Condition::parse('max-height: 400px'));
foreach ([
    fn () => Condition::length(99, 10, 0),
    fn () => Condition::length(0, INF, 0),
    fn () => Condition::length(0, 10, -1),
    fn () => Condition::ratio(2, 1, 1),
    fn () => Condition::ratio(0, 1, 0),
    fn () => $point->setCondition("min-width: 123px\0extra"),
] as $invalid) {
    try {
        $invalid();
    } catch (ValueError $e) {
        echo "invalid\n";
    }
}
echo $point->getCondition(), "\n";
unset($point, $width, $ratio);
echo $copy, "\n";
?>
--EXPECT--
max-width: 320px and min-aspect-ratio: 16/9
max-width: 320px or min-aspect-ratio: 16/9
min-height: 200px
invalid
invalid
invalid
invalid
invalid
invalid
max-height: 400px
max-width: 320px and min-aspect-ratio: 16/9
