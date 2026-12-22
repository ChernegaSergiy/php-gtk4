[![Stand With Ukraine](https://raw.githubusercontent.com/vshymanskyy/StandWithUkraine/main/banner-direct-single.svg)](https://stand-with-ukraine.pp.ua)

# php-gtk4

[![Latest Stable Version](https://img.shields.io/packagist/v/chernegasergiy/php-gtk4.svg?label=Packagist&logo=packagist)](https://packagist.org/packages/chernegasergiy/php-gtk4)
[![Total Downloads](https://img.shields.io/packagist/dt/chernegasergiy/php-gtk4.svg?label=Downloads&logo=packagist)](https://packagist.org/packages/chernegasergiy/php-gtk4)
[![License](https://img.shields.io/packagist/l/chernegasergiy/php-gtk4.svg?label=Licence&logo=open-source-initiative)](https://packagist.org/packages/chernegasergiy/php-gtk4)
[![CI](https://github.com/ChernegaSergiy/php-gtk4/actions/workflows/ci.yml/badge.svg)](https://github.com/ChernegaSergiy/php-gtk4/actions/workflows/ci.yml)

Native PHP extension for building desktop applications with [GTK 4](https://gtk.org) and [libadwaita](https://gnome.pages.gitlab.gnome.org/libadwaita/).

The extension is written in C on top of the Zend API, so it needs no FFI and works with a stock `php` binary.

> [!WARNING]
> This project is in early development. The API may change between releases.

## Requirements

- PHP 8.1 or newer, with development headers (`phpize`, `php-config`)
- GTK 4.10 or newer
- libadwaita 1.4 or newer
- A C compiler and `pkg-config`

On Debian and Ubuntu:

```sh
sudo apt install php-dev libgtk-4-dev libadwaita-1-dev pkg-config build-essential
```

On Fedora:

```sh
sudo dnf install php-devel gtk4-devel libadwaita-devel pkgconf-pkg-config gcc make
```

## Installing with PIE

With [PIE](https://github.com/php/pie) and the system libraries above:

```sh
pie install chernegasergiy/php-gtk4
```

## Building from source

```sh
phpize
./configure --with-gtk4
make
sudo make install
```

Then enable the extension in your `php.ini`:

```ini
extension=gtk4
```

Check that it loads:

```sh
php -m | grep gtk4
```

## Usage

```php
<?php

$app = new Adw\Application('com.example.Hello');

$app->connect('activate', function (Adw\Application $app): void {
    $button = new Gtk\Button('Click me');
    $button->setHalign(Gtk\Align::CENTER);
    $button->setValign(Gtk\Align::CENTER);
    $button->connect('clicked', fn (Gtk\Button $b) => $b->setLabel('Clicked!'));

    $view = new Adw\ToolbarView();
    $view->addTopBar(new Adw\HeaderBar());
    $view->setContent($button);

    $window = new Adw\ApplicationWindow($app);
    $window->setTitle('Hello');
    $window->setDefaultSize(400, 300);
    $window->setContent($view);
    $window->present();
});

exit($app->run());
```

More complete programs live in [`examples/`](examples):

- [`hello.php`](examples/hello.php): status page, button and toasts
- [`preferences.php`](examples/preferences.php): preference rows, a PHP subclass of a widget and dark mode switching
- [Navigation](examples/navigation.php) opens tagged pages and returns to the overview.
- [Tabs](examples/tabs.php) opens numbered tabs next to a pinned home page and shows a searchable overview.
- [Dialogs](examples/dialogs.php) resets a numeric preference after confirmation (libadwaita 1.5+).

![hello.php: a libadwaita window with a status page and a button](docs/screenshots/hello.png)
![preferences.php: preference rows and a dark mode switch](docs/screenshots/preferences.png)

### File dialogs

Use `Gtk\FileDialog` to select local files and folders without blocking the GTK event loop. Pass the parent window or `null` and a callback. Each callback receives the originating dialog and a single-use `Gio\AsyncResult`.

```php
$dialog = new Gtk\FileDialog();
$dialog->setTitle('Choose a music folder');
$dialog->setAcceptLabel('Add');
$dialog->selectFolder($window, function (Gtk\FileDialog $source, Gio\AsyncResult $result) {
    $folder = $source->selectFolderFinish($result);
    if ($folder !== null) {
        echo $folder, PHP_EOL;
    }
});
```

| Operation | Finish method | Result on success |
| --- | --- | --- |
| `open()` | `openFinish()` | File path |
| `save()` | `saveFinish()` | Destination path |
| `selectFolder()` | `selectFolderFinish()` | Folder path |
| `openMultiple()` | `openMultipleFinish()` | Array of file paths |
| `selectMultipleFolders()` | `selectMultipleFoldersFinish()` | Array of folder paths |

Set a starting location with `setInitialFolder()` or `setInitialFile()`. Use `setInitialName()` to suggest a filename when saving. The application writes the selected file itself.

Only one request can be active per dialog. Dismissing the picker or calling `cancel()` returns `null` through the matching finish method. Other failures, including selections without a local path, raise an exception.

### Application styles

Install a `Gtk\CssProvider` once during application startup, after GTK opens the default display. The provider applies to all widgets on that display, so use a CSS class to select the intended widgets.

```php
$app->connect('startup', function () {
    $provider = new Gtk\CssProvider();
    $provider->loadFromString('.album-cover { border-radius: 5.5%; }');
    $provider->addToDisplay();
});

$app->connect('activate', function ($app) {
    $cover = new Gtk\Image();
    $cover->addCssClass('album-cover');
    $cover->overflow = Gtk\Overflow::HIDDEN;
    // Set the image file and add the cover to your window.
});
```

Use `loadFromPath(__DIR__.'/style.css')` for a local stylesheet or `loadFromResource()` for a registered GResource path. Each load replaces the previous rules. `toString()` returns GTK's serialized CSS. Only load trusted stylesheets, since GTK can resolve imports and URLs.

The default priority is `Gtk\StyleProviderPriority::APPLICATION`. GTK keeps the provider alive while attached. Keep a PHP reference if you need to reload it or call `removeFromDisplay()` later.

### Signals

`connect()` accepts any signal the object has, including detailed ones such as `notify::title`. The handler receives the emitting object first, then the signal parameters, then any extra arguments given to `connect()`. Its return value becomes the signal's return value, so returning `true` from a `close-request` handler keeps the window open.

```php
$id = $window->connect('close-request', fn () => !confirmClose());
$window->disconnect($id);
```

`emit()` emits a signal synchronously and returns what the handlers returned:

```php
$button->emit('clicked');
$keepOpen = $window->emit('close-request');
```

An exception thrown inside a handler stops the main loop and is rethrown from `Application::run()`.

### Properties

Every GObject property is available by name, with either dashes or underscores:

```php
$label = new Gtk\Label('Hi');
$label->set('use-markup', true);
$label->label = '<b>Bold</b>';
echo $label->get('label');

$window = new Gtk\Window(['title' => 'Built from properties', 'default_width' => 640]);
```

### Subclassing

PHP classes can extend any widget. Call `parent::__construct()` before using the object:

```php
final class Counter extends Gtk\Button
{
    private int $count = 0;

    public function __construct()
    {
        parent::__construct('0');
        $this->connect('clicked', fn () => $this->setLabel((string) ++$this->count));
    }
}
```

Every GObject has exactly one PHP object. As long as GTK keeps a widget alive, its PHP object stays alive too, so a widget fetched again later (for example through `getParent()`) comes back as the same object, with its subclass and PHP state intact, even if no PHP variable refers to it. Once nothing but PHP refers to a widget, for example after it was removed from its parent, the object is freed with its last PHP reference.

### Supported classes

| Namespace | Classes |
| --- | --- |
| `G` | `Object` |
| `Gio` | `Application`, `ApplicationFlags`, `AsyncResult` |
| `Gtk` | `FileDialog`, `CssProvider`, `Application`, `Widget`, `LayoutManager`, `Window`, `ApplicationWindow`, `Box`, `ScrolledWindow`, `ListBox`, `ListBoxRow`, `Button`, `Label`, `Entry`, `Switch`, `CheckButton`, `Image`, `Picture`, `CenterBox`, `FlowBox`, `FlowBoxChild`, `Grid`, `Separator`, `Scale`, `Adjustment`, `ProgressBar`, `SearchEntry`, `ToggleButton`, `MenuButton`, `Popover` |
| `Gtk` enums | `StyleProviderPriority`, `Overflow`, `Orientation`, `Align`, `SelectionMode`, `PolicyType`, `Justification`, `ContentFit`, `PackType`, `SpinButtonUpdatePolicy`, `BaselinePosition`, `PositionType`, `ArrowType`, `TextDirection`, `License` |
| `Pango` | `EllipsizeMode` |
| `Adw` | `Application`, `Window`, `ApplicationWindow`, `HeaderBar`, `ToolbarView`, `StatusPage`, `Clamp`, `Toast`, `ToastOverlay`, `PreferencesPage`, `PreferencesGroup`, `PreferencesRow`, `ActionRow`, `SwitchRow`, `EntryRow`, `StyleManager` |
| `Adw` enums | `ColorScheme`, `ToolbarStyle` |

Functions: `Gtk\init()`, `Gtk\version()`, `Adw\init()`, `Adw\version()`. Applications initialize GTK themselves, so `init()` is only needed to create widgets without an application, for example in tests.

### Additional Adwaita widgets by build version

| Minimum libadwaita headers | Available in the `Adw` namespace |
| --- | --- |
| 1.4 | `Bin`, `BreakpointBin`, `BreakpointCondition`, `BreakpointConditionLengthType`, `BreakpointConditionRatioType`, `ClampLayout`, `ClampScrollable` |
| 1.4 | `NavigationPage`, `NavigationView`, `NavigationSplitView`, `OverlaySplitView`, `ViewStack`, `ViewStackPage`, `ViewStackPages`, `ViewSwitcher`, `ViewSwitcherBar`, `ViewSwitcherPolicy`, `LengthUnit`, `Breakpoint` |
| 1.4 | `TabView`, `TabPage`, `TabBar`, `TabButton`, `TabOverview` |
| 1.4 | `Carousel`, `CarouselIndicatorDots`, `CarouselIndicatorLines`, `Swipeable`, `SwipeTracker`, `NavigationDirection` |
| 1.4 | `ComboRow`, `SplitButton`, `Avatar`, `ButtonContent`, `PasswordEntryRow`, `SpinRow`, `ExpanderRow`, `WindowTitle`, `Banner` |
| 1.5 | `Dialog`, `AlertDialog`, `ResponseAppearance` (constants), `DialogPresentationMode`, `AboutDialog`, `PreferencesDialog` |
| 1.6 | `Layout`, `LayoutSlot`, `MultiLayoutView` |
| 1.6 | `BottomSheet`, `ButtonRow`, `Spinner` |
| 1.7 | `Toggle`, `ToggleGroup`, `InlineViewSwitcher`, `InlineViewSwitcherDisplayMode` |
| 1.7 | `WrapBox`, `WrapLayout`, `JustifyMode`, `PackDirection`, `WrapPolicy` |
| 1.8 | `ShortcutLabel`, `ShortcutsItem`, `ShortcutsSection`, `ShortcutsDialog` |
| 1.9 | `Sidebar`, `SidebarItem`, `SidebarSection`, `SidebarMode`, `ViewSwitcherSidebar` |

The extension registers classes according to the headers used at build time. Check `class_exists(Adw\AlertDialog::class)` before using an optional class. Both split views expose `setCollapsed()` so the application can choose when to collapse the sidebar.

Inside an application's activation handler, create a navigation stack and open a second page from a button.

```php
$view = new Adw\NavigationView();
$open = new Gtk\Button('Details');
$back = new Gtk\Button('Back');
$view->add(new Adw\NavigationPage(['title' => 'Home', 'child' => $open]));
$view->add(new Adw\NavigationPage(['title' => 'Details', 'tag' => 'details', 'child' => $back]));
$open->connect('clicked', fn () => $view->pushByTag('details'));
$back->connect('clicked', fn () => $view->pop());
$window->setContent($view);
```

### Avatars

Use `Adw\Avatar` to display initials or a fallback icon. A custom image supplied through `setCustomImage()` takes priority. Pass `null` to restore the fallback.

```php
$avatar = new Adw\Avatar(['size' => 48]);
$avatar->setText('Lesia Ukrainka');
$avatar->setShowInitials(true);
$avatar->setIconName('avatar-default-symbolic');
```

### Selection controls

Use `Adw\ComboRow` for a searchable list of strings. Calling `setItems()` replaces the list. Selection indices start at zero, and `getSelectedItem()` returns the selected string or `null` for an empty list.

```php
$row = new Adw\ComboRow();
$row->setTitle('Audio output');
$row->setItems(['Speakers', 'Headphones']);
$row->setEnableSearch(true);
$row->setUseSubtitle(true);
$row->setSelected(1);
```

With libadwaita 1.6 or later, use `setSearchMatchMode(Gtk\StringFilterMatchMode::PREFIX)` to match the beginning of each item. An `Adw\SplitButton` combines a primary `clicked` action with a separate dropdown configured through `setPopover()`.

With libadwaita 1.7 or later, use `Adw\ToggleGroup` for mutually exclusive choices. Each named toggle must have a unique name within its group. Use `getToggles()` for an ordered array of the current toggles. Toggle descriptions for screen readers require libadwaita 1.9.

```php
$group = new Adw\ToggleGroup();
$group->add(new Adw\Toggle(['name' => 'grid', 'label' => 'Grid']));
$group->add(new Adw\Toggle(['name' => 'list', 'label' => 'List']));
$group->setActiveName('grid');
```

To switch between pages of an existing `Adw\ViewStack`, pass it to `Adw\InlineViewSwitcher::setStack()`. Choose `LABELS`, `ICONS` or `BOTH` from `Adw\InlineViewSwitcherDisplayMode` with `setDisplayMode()`.

### Button content

Use `Adw\ButtonContent` as the child of a button to combine an icon with a label. Enable underlines to use the character after `_` as a mnemonic.

```php
$content = new Adw\ButtonContent();
$content->setIconName('document-open-symbolic');
$content->setLabel('_Open');
$content->setUseUnderline(true);
$content->setCanShrink(true);

$button = new Gtk\Button();
$button->setChild($content);
```

### Wrapping rows

With libadwaita 1.7 or later, `Adw\WrapBox` moves children to another line as space runs out. This example centers each line and falls back to a vertical box on older builds.

```php
if (class_exists(Adw\WrapBox::class)) {
    $box = new Adw\WrapBox();
    $box->setChildSpacing(8);
    $box->setLineSpacing(6);
    $box->setAlign(0.5);
    $box->setWrapPolicy(Adw\WrapPolicy::NATURAL);
} else {
    $box = new Gtk\Box(Gtk\Orientation::VERTICAL, 6);
}

foreach (['Albums', 'Artists', 'Songs'] as $label) {
    $box->append(new Gtk\Button($label));
}
```

Pass `null` as the sibling to `insertChildAfter()` or `reorderChildAfter()` to place a child first. The `removeAll()` method requires libadwaita 1.8 or later.

### Keyboard shortcuts

With libadwaita 1.8 or later, use `Adw\ShortcutLabel` to display an accelerator beside its action in an existing `Gtk\Box` named `$box`. The application still handles the key presses.

```php
if (class_exists(Adw\ShortcutLabel::class)) {
    $row = new Gtk\Box(Gtk\Orientation::HORIZONTAL, 8);
    $row->append(new Gtk\Label('Open'));
    $label = new Adw\ShortcutLabel('<Control>o');
    $label->setDisabledText('Unassigned');
    $row->append($label);
    $box->append($row);
}
```

To group shortcuts by task, present an `Adw\ShortcutsDialog` from the application window.

```php
if (class_exists(Adw\ShortcutsDialog::class)) {
    $section = new Adw\ShortcutsSection('Files');
    $section->add(new Adw\ShortcutsItem('Open', '<Control>o'));
    $section->add(Adw\ShortcutsItem::fromAction('Save', 'win.save'));

    $dialog = new Adw\ShortcutsDialog();
    $dialog->add($section);
    $dialog->present($window);
}
```

Use `fromAction()` when the application already defines an accelerator for a named action. To show a shortcut only for a particular text direction, pass `Gtk\TextDirection::LTR` or `Gtk\TextDirection::RTL` to the item's `setDirection()` method.

### Adaptive layouts

Use `Adw\Bin` for a single child or `Adw\BreakpointBin` to adapt the child to the space available inside a larger window. Set a minimum size on the bin. Each breakpoint accepts a string or an `Adw\BreakpointCondition`.

```php
$bin = new Adw\BreakpointBin();
$bin->setSizeRequest(160, 48);
$label = new Gtk\Label('Music library');
$bin->setChild($label);

$narrow = Adw\BreakpointCondition::length(
    Adw\BreakpointConditionLengthType::MAX_WIDTH, 320, Adw\LengthUnit::PX
);
$short = Adw\BreakpointCondition::parse('max-height: 80px');
$compact = new Adw\Breakpoint($narrow->orWith($short));
$compact->addSetter($label, 'label', 'Music');
$bin->addBreakpoint($compact);
```

Use `ratio()` with a `BreakpointConditionRatioType`, width and height to match an aspect ratio. Both `andWith()` and `orWith()` preserve their operands. Call `getCondition()` for the expression or `getConditionObject()` for a reusable copy. Removing a breakpoint with `BreakpointBin::removeBreakpoint()` requires libadwaita 1.5.

A widget can use `Adw\ClampLayout` to limit child size or `Adw\WrapLayout` to wrap children onto new lines. Attach a manager with `setLayoutManager()` and detach it with `setLayoutManager(null)` before moving it to another widget. For scrollable content, place an `Adw\ClampScrollable` between the scrolled window and its scrollable child.

With libadwaita 1.6 or later, use `Adw\BottomSheet` to present a panel over the main content. The bottom bar can open the sheet even when the panel is closed. The `setRevealBottomBar()` and `getRevealBottomBar()` methods require 1.7.

```php
if (class_exists(Adw\BottomSheet::class)) {
    $view = new Adw\BottomSheet();
    $view->setContent(new Gtk\Label('Library'));
    $view->setSheet(new Gtk\Label('Playback controls'));
    $bar = new Gtk\Button('Now playing');
    $bar->connect('clicked', fn () => $view->setOpen(true));
    $view->setBottomBar($bar);
}
```

### Responsive controls

Set the minimum window size before attaching a breakpoint. Properties are restored when its condition stops matching.

```php
$window->setSizeRequest(360, 320);
$small = new Adw\Breakpoint('max-width: 760px');
$small->addSetter($split, 'collapsed', true);
$window->addBreakpoint($small);

$range = new Gtk\Adjustment(['upper' => 100, 'step-increment' => 1]);
$scale = new Gtk\Scale(['adjustment' => $range]);
$scale->setDrawValue(false);
$scale->connect('value-changed', fn ($slider) => print($slider->getValue()));
```

Use `getCurrentBreakpoint()` on the window or dialog to inspect the active breakpoint. It returns `null` when none matches. To synchronize a numeric entry with the slider, pass the same adjustment to `$row->configure($range, 0.0, 0)` on an `Adw\SpinRow`.

For selectable tiles, `Gtk\FlowBox::getChildAtIndex()` returns a `Gtk\FlowBoxChild` or `null`. Call `getChild()` on the wrapper to access the original widget. `getSelectedChildren()` returns a snapshot of selected wrappers.

### Asynchronous alerts

With libadwaita 1.5 or newer, call `choose()` inside the application loop. Read the result once on the dialog that issued it. This PHP signature takes a parent and a callback and has no cancellable parameter.

```php
$alert = new Adw\AlertDialog();
$alert->formatHeading('Remove track?');
$alert->formatBodyMarkup('Remove <b>%s</b> from the queue?', $trackTitle);
$alert->addResponses(['cancel' => 'Cancel', 'remove' => 'Remove']);
$alert->setCloseResponse('cancel');
$alert->setResponseAppearance('remove', Adw\ResponseAppearance::DESTRUCTIVE);
$alert->choose($window, function (Adw\AlertDialog $dialog, Gio\AsyncResult $result) {
    if ($dialog->chooseFinish($result) === 'remove') {
        echo "Removal confirmed\n";
    }
});
```

Clearing an existing default response with `setDefaultResponse(null)` or a direct property write throws `ValueError` because libadwaita can crash on that transition. Calling it when no default is set is safe.

Response keys are IDs. Integer keys become decimal strings. The formatting methods use PHP `sprintf` syntax. Keep markup templates trusted and pass user text through `%s` so the markup variants escape it.

### Working with pages

`NavigationView::getNavigationStack()` returns an array of page objects ordered from the root to the visible page. `ViewStack::getPages()` returns a similar snapshot of all sections. Later changes to either stack leave the array unchanged. The objects keep their PHP identity.

Use `replace([$home, $details])` or `replaceWithTags(['home', 'details'])` to change the navigation path. Tag replacement requires registered pages. The binding checks the entire array before replacing the path. Duplicate pages and unknown tags throw `ValueError`.

```php
$stack = new Adw\ViewStack();
$inbox = $stack->addTitledWithIcon(new Gtk\Label('Messages'), 'inbox', 'Inbox', 'mail-unread-symbolic');
$inbox->setBadgeNumber(3);
$switcher = new Adw\ViewSwitcher();
$switcher->setStack($stack);
```

Use `getPagesModel()` to follow changes to the stack. The model keeps the stack alive. Call `getItem($index)` to look up a page or `setSelectedPage($page)` to display it.

### Switching layouts

With libadwaita 1.6 or later, use `Adw\MultiLayoutView` to move the same widgets
between layouts. Give each shared widget a slot with the same ID in each layout.

```php
$view = new Adw\MultiLayoutView();
foreach (['wide' => Gtk\Orientation::HORIZONTAL, 'narrow' => Gtk\Orientation::VERTICAL] as $name => $orientation) {
    $box = new Gtk\Box($orientation, 12);
    $box->append(new Adw\LayoutSlot('editor'));
    $box->append(new Adw\LayoutSlot('save'));
    $layout = new Adw\Layout($box);
    $layout->setName($name);
    $view->addLayout($layout);
}

$view->setChild('editor', new Gtk\Entry());
$view->setChild('save', new Gtk\Button('Save'));
$window->setContent($view);
$view->setLayoutName('narrow');
```

The first layout becomes active automatically. Switching layouts preserves the
entry text. Names must be unique within a view. To reuse a removed layout, add it
to a view before renaming it.

### Tabs

Use an `Adw\TabView` for the page content and an `Adw\TabBar` for the tab strip.
Each insertion returns an `Adw\TabPage` that holds the title and other metadata.

```php
$view = new Adw\TabView();
$bar = new Adw\TabBar();
$bar->setView($view);

$home = $view->appendPinned(new Gtk\Label('Welcome'));
$home->setTitle('Home');
$notes = $view->append(new Gtk\Label('Notes'));
$notes->setTitle('Notes');
$view->setSelectedPage($notes);

$toolbar = new Adw\ToolbarView();
$toolbar->addTopBar($bar);
$toolbar->setContent($view);
$window->setContent($toolbar);
```

Positions start at zero and include pinned pages. Use `insertPinned()` for the
pinned section and `insert()` for the remaining pages. Change sections with
`setPagePinned()` before reordering. Both `getPage($child)` and
`getNthPage($position)` return `null` when no page matches.

Pass `null` to `setTooltip()` or `setIndicatorTooltip()` to clear a tooltip.
Both getters return an empty string after clearing. An unset search keyword
is preserved as `null` by `getKeyword()`.

The [tabs example](examples/tabs.php) connects an `Adw\TabButton` and an
`Adw\TabOverview` to the same view. The button opens the overview using
the `overview.open` action.

Configure built-in keyboard navigation with `Adw\TabViewShortcuts` using
`setShortcuts()`, `addShortcuts()` and `removeShortcuts()`. These methods accept
bit flags, which can be combined from constants such as `ALL_SHORTCUTS` and
`ALT_ZERO`:

```php
$view->setShortcuts(Adw\TabViewShortcuts::ALL_SHORTCUTS);
$view->removeShortcuts(Adw\TabViewShortcuts::ALT_ZERO);
```

### Carousels

Use `Adw\Carousel` to move between pages with a swipe. Attach a dot or line indicator to show the current position.

```php
$carousel = new Adw\Carousel();
$carousel->append(new Gtk\Label('Welcome'));
$details = new Gtk\Label('Details');
$carousel->append($details);

$dots = new Adw\CarouselIndicatorDots();
$dots->setCarousel($carousel);

$next = new Gtk\Button('Next');
$next->connect('clicked', static fn() => $carousel->scrollTo($details));

$box = new Gtk\Box(Gtk\Orientation::VERTICAL, 12);
$box->append($carousel);
$box->append($dots);
$box->append($next);
```

Page indices start at zero. Use `getPosition()` for fractional progress during a transition and the `page-changed` signal for the final page index. To display lines, replace `CarouselIndicatorDots` with `CarouselIndicatorLines`.

`Carousel`, `NavigationView`, `OverlaySplitView` and `BottomSheet` implement `Adw\Swipeable`. Use `getSnapPoints()` to inspect the available stops and `getSwipeArea(Adw\NavigationDirection::FORWARD, true)` to query the drag area.

The carousel handles gestures automatically. For custom gesture handling, pass a native swipeable widget to `Adw\SwipeTracker`. Its `setAllowWindowHandle()` and `getAllowWindowHandle()` methods require libadwaita 1.5 or later.

### Sidebars

With libadwaita 1.9 or later, use `Adw\ViewSwitcherSidebar` to build navigation from the titles and icons in a view stack.

```php
$sidebar = new Adw\ViewSwitcherSidebar();
$sidebar->setStack($stack);
```

For custom sections, add items to an `Adw\SidebarSection` and attach it to an `Adw\Sidebar`. Selection uses a zero-based index across all sections. Pass `-1` to clear it.

```php
$library = new Adw\SidebarSection();
$library->setTitle('Library');
$library->append(new Adw\SidebarItem('Albums'));
$library->append(new Adw\SidebarItem('Artists'));

$sidebar = new Adw\Sidebar();
$sidebar->append($library);
$sidebar->setSelected(0);
```

### Numeric input

Use `SpinRow::setRange()`, `setStepIncrement()` and `setDigits()` to configure number entry. To parse custom text, accept the second parameter by reference and return 1 on success, 0 for the default parser or −1 to reject the input.

```php
$row->connect('input', function (Adw\SpinRow $row, float &$value): int {
    if ($row->text !== 'half') {
        return 0;
    }
    $value = 0.5;
    return 1;
});
```

The upstream input signal passes an invalid output pointer in libadwaita 1.4.0–1.4.5 and 1.5.0–1.5.1. Connecting that signal throws `Error` on those runtime versions. Other SpinRow methods remain available.

## Testing

Tests that create widgets need a display. On a headless machine, run them under Xvfb and a private D-Bus session:

```sh
make
GSK_RENDERER=cairo GTK_A11Y=none LIBGL_ALWAYS_SOFTWARE=1 \
  xvfb-run -a dbus-run-session -- \
  make test NO_INTERACTION=1 TESTS="--show-diff tests"
```

Tests that need a display are skipped when none is available.

## Contributing

Contributions are welcome and appreciated! Here's how you can contribute:

1. Fork the project
2. Create your feature branch (`git checkout -b feature/AmazingFeature`)
3. Commit your changes (`git commit -m 'Add some AmazingFeature'`)
4. Push to the branch (`git push origin feature/AmazingFeature`)
5. Open a Pull Request

Please make sure to update tests as appropriate and adhere to the existing coding style.

## License

This library is licensed under the CSSM Unlimited License v2.0 (CSSM-ULv2). See the [LICENSE](LICENSE) file for details.
