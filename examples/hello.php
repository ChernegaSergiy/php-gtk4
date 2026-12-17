<?php

/*
 * A libadwaita window with a header bar, a status page and a button that
 * shows a toast.
 *
 * Run with: php -d extension=gtk4 examples/hello.php
 */

$app = new Adw\Application('io.github.chernegasergiy.PhpGtk4.Hello');

$app->connect('activate', function (Adw\Application $app): void {
    $window = new Adw\ApplicationWindow($app);
    $window->setTitle('Hello from PHP');
    $window->setDefaultSize(480, 480);

    $clicks = 0;

    $button = new Gtk\Button('Say hello');
    $button->addCssClass('suggested-action');
    $button->addCssClass('pill');
    $button->setHalign(Gtk\Align::CENTER);

    $page = new Adw\StatusPage();
    $page->setIconName('face-smile-symbolic');
    $page->setTitle('Hello, GTK 4!');
    $page->setDescription('This window is built with PHP and libadwaita.');
    $page->setChild($button);

    $overlay = new Adw\ToastOverlay();
    $overlay->setChild($page);

    $button->connect('clicked', function (Gtk\Button $button) use ($overlay, &$clicks): void {
        $clicks++;
        $overlay->addToast(new Adw\Toast("Hello #{$clicks}"));
    });

    $view = new Adw\ToolbarView();
    $view->addTopBar(new Adw\HeaderBar());
    $view->setContent($overlay);

    $window->setContent($view);
    $window->present();
});

exit($app->run());
