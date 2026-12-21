--TEST--
Carousel indicators follow and release their carousel
--EXTENSIONS--
gtk4
--SKIPIF--
<?php
if (!Adw\init()) die('skip no display available');
?>
--FILE--
<?php
Adw\init();
$a = new Adw\Carousel();
$b = new Adw\Carousel();
foreach ([new Adw\CarouselIndicatorDots(), new Adw\CarouselIndicatorLines()] as $indicator) {
    var_dump($indicator->getCarousel());
    $indicator->setCarousel($a);
    var_dump($indicator->getCarousel() === $a);
    $indicator->setCarousel($b);
    var_dump($indicator->getCarousel() === $b);
    $indicator->setCarousel(null);
    var_dump($indicator->getCarousel());
}
?>
--EXPECT--
NULL
bool(true)
bool(true)
NULL
NULL
bool(true)
bool(true)
NULL
