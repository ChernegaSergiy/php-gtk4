<?php

/*
 * A preferences window that shows rows, a PHP subclass of a widget and
 * generic property access.
 *
 * Run with: php -d extension=gtk4 examples/preferences.php
 */

final class DarkModeRow extends Adw\SwitchRow
{
    public function __construct(private Adw\StyleManager $styleManager)
    {
        parent::__construct();

        $this->setTitle('Dark mode');
        $this->setSubtitle('Override the system color scheme');
        $this->setActive($styleManager->isDark());

        $this->connect('notify::active', $this->onToggled(...));
    }

    private function onToggled(): void
    {
        $this->styleManager->setColorScheme(
            $this->getActive() ? Adw\ColorScheme::FORCE_DARK : Adw\ColorScheme::FORCE_LIGHT,
        );
    }
}

$app = new Adw\Application('io.github.chernegasergiy.PhpGtk4.Preferences');

$app->connect('activate', function (Adw\Application $app): void {
    $window = new Adw\ApplicationWindow($app);
    $window->setTitle('Preferences');
    $window->setDefaultSize(560, 480);

    $name = new Adw\EntryRow();
    $name->setTitle('Your name');
    $name->setShowApplyButton(true);

    $greeting = new Adw\ActionRow();
    $greeting->setTitle('Greeting');
    $greeting->setSubtitle('Type your name above and press apply');

    $name->connect('apply', function (Adw\EntryRow $row) use ($greeting): void {
        $greeting->setSubtitle(sprintf('Hello, %s!', $row->getText() ?: 'stranger'));
    });

    $profile = new Adw\PreferencesGroup();
    $profile->setTitle('Profile');
    $profile->add($name);
    $profile->add($greeting);

    $appearance = new Adw\PreferencesGroup();
    $appearance->setTitle('Appearance');
    $appearance->add(new DarkModeRow($app->getStyleManager()));

    // Any GObject property is also reachable by name.
    $page = new Adw\PreferencesPage();
    $page->title = 'General';
    $page->add($profile);
    $page->add($appearance);

    $view = new Adw\ToolbarView();
    $view->addTopBar(new Adw\HeaderBar());
    $view->setContent($page);

    $window->setContent($view);
    $window->present();
});

exit($app->run());
