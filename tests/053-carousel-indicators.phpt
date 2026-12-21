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
foreach ([new Adw\CarouselIndicatorDots(), new Adw\CarouselIndicatorLines()] as $indicator) {
    var_dump($indicator->getCarousel());
    $a = new Adw\Carousel();
    $weak = WeakReference::create($a);
    $indicator->setCarousel($a);
    var_dump($indicator->getCarousel() === $a);
    unset($a);
    gc_collect_cycles();
    var_dump($weak->get() !== null);
    $b = new Adw\Carousel();
    $indicator->setCarousel($b);
    gc_collect_cycles();
    var_dump($weak->get());
    var_dump($indicator->getCarousel() === $b);
    $weak = WeakReference::create($b);
    unset($b);
    gc_collect_cycles();
    var_dump($weak->get() !== null);
    $indicator->setCarousel(null);
    gc_collect_cycles();
    var_dump($weak->get());
    var_dump($indicator->getCarousel());
}
?>
--EXPECT--
NULL
bool(true)
bool(true)
NULL
bool(true)
bool(true)
NULL
NULL
NULL
bool(true)
bool(true)
NULL
bool(true)
bool(true)
NULL
NULL
