<?php

// Run with php -d extension=gtk4 examples/navigation.php (libadwaita 1.4+).
$app = new Adw\Application('io.github.chernegasergiy.PhpGtk4.Navigation');
$app->connect('activate', function (Adw\Application $app): void {
    $window = new Adw\ApplicationWindow($app);
    $window->setDefaultSize(520, 360);
    $view = new Adw\NavigationView();

    foreach (['home' => 'Overview', 'details' => 'Details'] as $tag => $title) {
        $page = new Adw\NavigationPage(['title' => $title, 'tag' => $tag]);
        $toolbar = new Adw\ToolbarView();
        $toolbar->addTopBar(new Adw\HeaderBar());
        $status = new Adw\StatusPage(['title' => $title]);
        if ($tag === 'home') {
            $button = new Gtk\Button('Show details');
            $button->connect('clicked', fn () => $view->pushByTag('details'));
        } else {
            $button = new Gtk\Button('Back to overview');
            $button->connect('clicked', fn () => $view->popToTag('home'));
        }
        $status->setChild($button);
        $toolbar->setContent($status);
        $page->setChild($toolbar);
        $view->add($page);
    }

    $window->setContent($view);
    $window->present();
});

exit($app->run());
