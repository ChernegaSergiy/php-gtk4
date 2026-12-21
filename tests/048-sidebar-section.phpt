--TEST--
Sidebar sections preserve item order and reject invalid membership
--EXTENSIONS--
gtk4
--SKIPIF--
<?php
if (!class_exists(Adw\SidebarSection::class)) die('skip requires libadwaita 1.9');
if (!Adw\init()) die('skip no display available');
?>
--FILE--
<?php
Adw\init();
$section = new Adw\SidebarSection();
$section->setTitle('Music');
$a = new Adw\SidebarItem('Songs');
$b = new Adw\SidebarItem('Artists');
$c = new Adw\SidebarItem('Albums');
$section->append($c);
$section->prepend($a);
$section->insert($b, 1);
var_dump($section->getTitle(), $section->getItems() === [$a, $b, $c]);
var_dump($b->getSection() === $section, $b->getSectionIndex(), $section->getItem(1) === $b);
var_dump($section->getItem(-1), $section->getItem(PHP_INT_MAX));
$other = new Adw\SidebarSection();
foreach ([
    fn () => $other->append($b),
    fn () => $other->remove($b),
    fn () => $other->insert(new Adw\SidebarItem('Bad'), -2),
] as $invalid) {
    try {
        $invalid();
    } catch (ValueError $e) {
        echo "invalid\n";
    }
}
$section->remove($b);
$other->insert($b, -1);
var_dump($other->getItems() === [$b]);
$section->removeAll();
var_dump($section->getItems(), $a->getSection());
?>
--EXPECT--
string(5) "Music"
bool(true)
bool(true)
int(1)
bool(true)
NULL
NULL
invalid
invalid
invalid
bool(true)
array(0) {
}
NULL
