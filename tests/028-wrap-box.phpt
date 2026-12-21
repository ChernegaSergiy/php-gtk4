--TEST--
Adwaita wrapping boxes preserve child order and validate layout options
--EXTENSIONS--
gtk4
--SKIPIF--
<?php
if (!class_exists(Adw\WrapBox::class)) die('skip requires libadwaita 1.7');
if (!Adw\init()) die('skip no display available');
?>
--FILE--
<?php
Adw\init();
$box = new Adw\WrapBox();
foreach ([
    'ChildSpacing' => 6,
    'LineSpacing' => 8,
    'ChildSpacingUnit' => Adw\LengthUnit::PT,
    'LineSpacingUnit' => Adw\LengthUnit::SP,
    'NaturalLineLengthUnit' => Adw\LengthUnit::PX,
    'NaturalLineLength' => 320,
    'PackDirection' => Adw\PackDirection::END_TO_START,
    'Justify' => Adw\JustifyMode::SPREAD,
    'JustifyLastLine' => true,
    'LineHomogeneous' => true,
    'WrapReverse' => true,
    'WrapPolicy' => Adw\WrapPolicy::NATURAL,
    'Align' => 0.5,
] as $name => $value) {
    $box->{"set$name"}($value);
    if ($box->{"get$name"}() !== $value) {
        throw new RuntimeException($name);
    }
}
$box->append($last = new Gtk\Label('C'));
$box->prepend($first = new Gtk\Label('A'));
$box->insertChildAfter($middle = new Gtk\Label('B'), $first);
var_dump($box->getFirstChild() === $first, $first->getNextSibling() === $middle, $middle->getNextSibling() === $last);
$box->reorderChildAfter($last, null);
var_dump($box->getFirstChild() === $last);
$box->remove($middle);
var_dump($middle->getParent());
foreach ([
    fn () => $box->insertChildAfter($middle, $middle),
    fn () => $box->append($first),
    fn () => $box->remove($middle),
    fn () => $box->reorderChildAfter($middle, $first),
    fn () => $box->setChildSpacing(-1),
    fn () => $box->setNaturalLineLength(-2),
    fn () => $box->setJustify(99),
    fn () => $box->setAlign(NAN),
] as $invalid) {
    try {
        $invalid();
        throw new RuntimeException('Expected ValueError');
    } catch (ValueError $error) {
    }
}
if (method_exists($box, 'removeAll')) {
    $box->removeAll();
    var_dump($box->getFirstChild() === null);
} else {
    var_dump($box->getFirstChild() === $last);
}
?>
--EXPECT--
bool(true)
bool(true)
bool(true)
bool(true)
NULL
bool(true)
