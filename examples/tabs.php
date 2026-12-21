<?php

// Run with php -d extension=gtk4 examples/tabs.php (libadwaita 1.4+).
$app = new Adw\Application('io.github.chernegasergiy.PhpGtk4.Tabs');
$app->connect('activate', function (Adw\Application $app): void {
    $window = new Adw\ApplicationWindow($app);
    $window->setDefaultSize(720, 460);
    $window->setTitle('Notebook');

    $view = new Adw\TabView();
    $bar = new Adw\TabBar();
    $bar->setView($view);
    $overview = new Adw\TabOverview();
    $overview->setView($view);
    $button = new Adw\TabButton();
    $button->setView($view);
    $button->set('action-name', 'overview.open');

    $home = $view->appendPinned(new Gtk\Label('Use New tab to open another page.'));
    $home->setTitle('Home');
    $add = new Gtk\Button('New tab');
    $add->connect('clicked', static function () use ($view): void {
        static $number = 0;
        $title = 'Note ' . ++$number;
        $page = $view->append(new Gtk\Label($title));
        $page->setTitle($title);
        $view->setSelectedPage($page);
    });

    $header = new Adw\HeaderBar();
    $header->packStart($add);
    $header->packEnd($button);
    $toolbar = new Adw\ToolbarView();
    $toolbar->addTopBar($header);
    $toolbar->addTopBar($bar);
    $toolbar->setContent($view);
    $overview->setChild($toolbar);
    $window->setContent($overview);
    $window->present();
});

exit($app->run());
