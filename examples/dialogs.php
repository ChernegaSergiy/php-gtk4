<?php

// Run with php -d extension=gtk4 examples/dialogs.php (libadwaita 1.5+).
if (!class_exists(Adw\AlertDialog::class)) {
    fwrite(STDERR, "Build gtk4 with libadwaita 1.5 or later to run this example.\n");
    exit(1);
}

$app = new Adw\Application('io.github.chernegasergiy.PhpGtk4.Dialogs');
$app->connect('activate', function (Adw\Application $app): void {
    $window = new Adw\ApplicationWindow($app);
    $window->setDefaultSize(480, 300);
    $toolbar = new Adw\ToolbarView();
    $header = new Adw\HeaderBar();
    $header->setTitleWidget(new Adw\WindowTitle(['title' => 'Reading', 'subtitle' => 'Text size']));
    $toolbar->addTopBar($header);

    $group = new Adw\PreferencesGroup();
    $size = new Adw\SpinRow(['title' => 'Font size']);
    $size->setRange(8, 36);
    $size->setStepIncrement(1);
    $size->setValue(14);
    $group->add($size);
    $reset = new Gtk\Button('Reset size');
    $reset->connect('clicked', function () use ($window, $size): void {
        $dialog = new Adw\AlertDialog(['heading' => 'Reset font size?', 'body' => 'Restore the default of 14 points.']);
        $dialog->addResponse('cancel', 'Cancel');
        $dialog->addResponse('reset', 'Reset');
        $dialog->setCloseResponse('cancel');
        $dialog->setResponseAppearance('reset', Adw\ResponseAppearance::DESTRUCTIVE);
        $dialog->connect('response', function (Adw\AlertDialog $dialog, string $id) use ($size): void {
            if ($id === 'reset') {
                $size->setValue(14);
            }
        });
        $dialog->present($window);
    });
    $group->add($reset);
    $page = new Adw\PreferencesPage();
    $page->add($group);
    $toolbar->setContent($page);
    $window->setContent($toolbar);
    $window->present();
});

exit($app->run());
