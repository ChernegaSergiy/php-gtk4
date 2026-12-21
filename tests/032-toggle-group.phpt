--TEST--
Adwaita toggle groups preserve identity and validate membership
--EXTENSIONS--
gtk4
--SKIPIF--
<?php
if (!class_exists(Adw\ToggleGroup::class)) die('skip requires libadwaita 1.7');
if (!Adw\init()) die('skip no display available');
?>
--FILE--
<?php
Adw\init();
$group = new Adw\ToggleGroup();
$a = new Adw\Toggle(['name' => 'albums', 'label' => 'Albums']);
$b = new Adw\Toggle(['name' => 'artists', 'label' => 'Artists']);
$group->add($a);
$group->add($b);
$group->setActive(1);
var_dump($group->getActiveName(), $b->getIndex(), $group->getNToggles());
$group->setActiveName('albums');
var_dump($group->getActive(), $group->getToggle(0) === $a, $group->getToggleByName('artists') === $b);
var_dump($group->getToggles() === [$a, $b], $group->getToggle(PHP_INT_MAX));
$other = new Adw\ToggleGroup();
foreach ([
    fn () => $other->add($b),
    fn () => $other->remove($a),
    fn () => $group->add(new Adw\Toggle(['name' => 'albums'])),
    fn () => $group->setActive(PHP_INT_MAX),
] as $action) {
    try {
        $action();
    } catch (ValueError $e) {
        echo "invalid\n";
    }
}
$group->remove($a);
$other->add($a);
$group->removeAll();
var_dump($group->getToggles(), $other->getToggle(0) === $a, $b->getName());
?>
--EXPECT--
string(7) "artists"
int(1)
int(2)
int(0)
bool(true)
bool(true)
bool(true)
NULL
invalid
invalid
invalid
invalid
array(0) {
}
bool(true)
string(7) "artists"
