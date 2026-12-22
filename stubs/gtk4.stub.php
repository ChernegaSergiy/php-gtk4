<?php

/**
 * IDE stubs for the gtk4 extension. This file is never loaded by PHP; it
 * mirrors the API implemented in C so editors can offer completion.
 */

namespace G {
    // Internal class names that PHP cannot declare directly are represented by aliases.
    class_alias(ObjectStub::class, 'G\\Object');

    class ObjectStub
    {
        /** @param array<string, mixed> $properties Construct properties by name. */
        public function __construct(array $properties = []) {}

        /** @return int Handler ID for disconnect(). */
        public function connect(string $signal, callable $callback, mixed ...$args): int {}

        public function connectAfter(string $signal, callable $callback, mixed ...$args): int {}

        public function disconnect(int $handlerId): void {}

        /** Emits a signal synchronously and returns its return value. */
        public function emit(string $signal, mixed ...$args): mixed {}

        public function get(string $name): mixed {}

        public function set(string $name, mixed $value): void {}

        public function __get(string $name): mixed {}

        public function __set(string $name, mixed $value): void {}

        public function __isset(string $name): bool {}

        public function getTypeName(): string {}
    }
}

namespace Gio {
    final class AsyncResult extends \G\Object
    {
        private function __construct() {}
    }

    interface ApplicationFlags
    {
        public const DEFAULT_FLAGS = 0;
        public const IS_SERVICE = 1;
        public const IS_LAUNCHER = 2;
        public const HANDLES_OPEN = 4;
        public const HANDLES_COMMAND_LINE = 8;
        public const SEND_ENVIRONMENT = 16;
        public const NON_UNIQUE = 32;
    }

    class Application extends \G\Object
    {
        public function __construct(?string $applicationId = null, int $flags = ApplicationFlags::DEFAULT_FLAGS) {}

        /** @param list<string>|null $argv */
        public function run(?array $argv = null): int {}

        public function quit(): void {}

        public function hold(): void {}

        public function release(): void {}

        public function getApplicationId(): ?string {}
    }
}

namespace Gtk {
    function init(): bool {}

    function version(): string {}

    interface StyleProviderPriority
    {
        public const FALLBACK = 1;
        public const THEME = 200;
        public const SETTINGS = 400;
        public const APPLICATION = 600;
        public const USER = 800;
    }

    interface Overflow
    {
        public const VISIBLE = 0;
        public const HIDDEN = 1;
    }

    final class FileDialog extends \G\Object
    {
        public function getTitle(): ?string {}
        public function setTitle(string $value): void {}
        public function getModal(): bool {}
        public function setModal(bool $value): void {}
        public function getAcceptLabel(): ?string {}
        public function setAcceptLabel(?string $value): void {}
        public function getInitialName(): ?string {}
        public function setInitialName(?string $value): void {}
        public function getInitialFolder(): ?string {}
        public function setInitialFolder(?string $value): void {}
        public function getInitialFile(): ?string {}
        public function setInitialFile(?string $value): void {}
        /** @param callable(self, \Gio\AsyncResult): void $callback */
        public function selectFolder(?Window $parent, callable $callback): void {}
        public function selectFolderFinish(\Gio\AsyncResult $result): ?string {}
        public function cancel(): void {}
        /** @param callable(self, \Gio\AsyncResult): void $callback */
        public function open(?Window $parent, callable $callback): void {}
        public function openFinish(\Gio\AsyncResult $result): ?string {}
        /** @param callable(self, \Gio\AsyncResult): void $callback */
        public function save(?Window $parent, callable $callback): void {}
        public function saveFinish(\Gio\AsyncResult $result): ?string {}
        /** @param callable(self, \Gio\AsyncResult): void $callback */
        public function openMultiple(?Window $parent, callable $callback): void {}
        /** @return list<string>|null */
        public function openMultipleFinish(\Gio\AsyncResult $result): ?array {}
        /** @param callable(self, \Gio\AsyncResult): void $callback */
        public function selectMultipleFolders(?Window $parent, callable $callback): void {}
        public function selectMultipleFoldersFinish(\Gio\AsyncResult $result): ?array {}
    }

    final class CssProvider extends \G\Object
    {
        public function loadFromString(string $css): void {}
        public function loadFromPath(string $path): void {}
        public function loadFromResource(string $path): void {}
        public function toString(): string {}
        public function addToDisplay(int $priority = StyleProviderPriority::APPLICATION): void {}
        public function removeFromDisplay(): void {}
    }

    interface Orientation
    {
        public const HORIZONTAL = 0;
        public const VERTICAL = 1;
    }

    interface Align
    {
        public const FILL = 0;
        public const START = 1;
        public const END = 2;
        public const CENTER = 3;
    }

    interface SelectionMode
    {
        public const NONE = 0;
        public const SINGLE = 1;
        public const BROWSE = 2;
        public const MULTIPLE = 3;
    }

    interface PolicyType
    {
        public const ALWAYS = 0;
        public const AUTOMATIC = 1;
        public const NEVER = 2;
        public const EXTERNAL = 3;
    }

    interface Justification
    {
        public const LEFT = 0;
        public const RIGHT = 1;
        public const CENTER = 2;
        public const FILL = 3;
    }

    class Application extends \Gio\Application
    {
        public function getActiveWindow(): ?Window {}
    }

    abstract class LayoutManager extends \G\Object
    {
        public function getWidget(): ?Widget {}
        public function layoutChanged(): void {}
    }

    class Widget extends \G\Object
    {
        public function getLayoutManager(): ?LayoutManager {}
        public function setLayoutManager(?LayoutManager $manager): void {}
        public function show(): void {}
        public function hide(): void {}
        public function setVisible(bool $value): void {}
        public function getVisible(): bool {}
        public function setSensitive(bool $value): void {}
        public function getSensitive(): bool {}
        public function addCssClass(string $cssClass): void {}
        public function removeCssClass(string $cssClass): void {}
        public function hasCssClass(string $cssClass): bool {}
        public function setHexpand(bool $value): void {}
        public function setVexpand(bool $value): void {}
        /** @param Align::* $value */
        public function setHalign(int $value): void {}
        /** @param Align::* $value */
        public function setValign(int $value): void {}
        public function setMarginTop(int $value): void {}
        public function setMarginBottom(int $value): void {}
        public function setMarginStart(int $value): void {}
        public function setMarginEnd(int $value): void {}
        public function setSizeRequest(int $width, int $height): void {}
        public function setTooltipText(?string $value): void {}
        public function grabFocus(): bool {}
        public function activate(): bool {}
        public function getParent(): ?Widget {}
        public function getFirstChild(): ?Widget {}
        public function getNextSibling(): ?Widget {}
    }

    class Window extends Widget
    {
        public function setTitle(?string $value): void {}
        public function getTitle(): ?string {}
        public function setDefaultSize(int $width, int $height): void {}
        public function setChild(?Widget $widget): void {}
        public function present(): void {}
        public function close(): void {}
        public function destroy(): void {}
        public function maximize(): void {}
        public function fullscreen(): void {}
        public function setModal(bool $value): void {}
        public function setResizable(bool $value): void {}
        public function setTransientFor(?Window $parent): void {}
        public function setApplication(?Application $application): void {}
    }

    class ApplicationWindow extends Window
    {
        public function __construct(Application $application) {}
    }

    class Box extends Widget
    {
        /** @param Orientation::* $orientation */
        public function __construct(int $orientation = Orientation::HORIZONTAL, int $spacing = 0) {}
        public function append(Widget $widget): void {}
        public function prepend(Widget $widget): void {}
        public function remove(Widget $widget): void {}
        public function setSpacing(int $value): void {}
        public function getSpacing(): int {}
        public function setHomogeneous(bool $value): void {}
        /** @param Orientation::* $value */
        public function setOrientation(int $value): void {}
    }

    class ScrolledWindow extends Widget
    {
        public function setChild(?Widget $widget): void {}
        /**
         * @param PolicyType::* $hscrollbarPolicy
         * @param PolicyType::* $vscrollbarPolicy
         */
        public function setPolicy(int $hscrollbarPolicy, int $vscrollbarPolicy): void {}
        public function setPropagateNaturalHeight(bool $value): void {}
    }

    class ListBox extends Widget
    {
        public function append(Widget $widget): void {}
        public function prepend(Widget $widget): void {}
        public function remove(Widget $widget): void {}
        /** @param SelectionMode::* $value */
        public function setSelectionMode(int $value): void {}
        public function selectRow(?ListBoxRow $row): void {}
        public function getSelectedRow(): ?ListBoxRow {}
    }

    class ListBoxRow extends Widget
    {
        public function setChild(?Widget $widget): void {}
        public function setActivatable(bool $value): void {}
        public function getIndex(): int {}
    }

    class Button extends Widget
    {
        public function __construct(?string $label = null) {}
        public function setLabel(string $value): void {}
        public function getLabel(): ?string {}
        public function setIconName(string $value): void {}
        public function setChild(?Widget $widget): void {}
        public function setHasFrame(bool $value): void {}
    }

    class Label extends Widget
    {
        public function __construct(?string $text = null) {}
        public function setText(string $value): void {}
        public function getText(): string {}
        public function setMarkup(string $value): void {}
        public function setWrap(bool $value): void {}
        public function setSelectable(bool $value): void {}
        public function setXalign(float $value): void {}
        /** @param Justification::* $value */
        public function setJustify(int $value): void {}
    }

    class Entry extends Widget
    {
        public function getText(): string {}
        public function setText(string $value): void {}
        public function setPlaceholderText(?string $value): void {}
        public function setVisibility(bool $value): void {}
    }

    class_alias(SwitchStub::class, 'Gtk\\Switch');

    class SwitchStub extends Widget
    {
        public function setActive(bool $value): void {}
        public function getActive(): bool {}
    }

    class CheckButton extends Widget
    {
        public function __construct(?string $label = null) {}
        public function setActive(bool $value): void {}
        public function getActive(): bool {}
        public function setLabel(?string $value): void {}
    }

    class Image extends Widget
    {
        public function __construct(?string $iconName = null) {}
        public function setFromIconName(string $value): void {}
        public function setPixelSize(int $value): void {}
    }

    class CenterBox extends Widget
    {
        public function setStartWidget(?Widget $widget): void {}
        public function setCenterWidget(?Widget $widget): void {}
        public function setEndWidget(?Widget $widget): void {}
        public function getStartWidget(): ?Widget {}
        public function getCenterWidget(): ?Widget {}
        public function getEndWidget(): ?Widget {}
        public function getBaselinePosition(): int {}
        public function setBaselinePosition(int $value): void {}
    }

    class Grid extends Widget
    {
        public function remove(Widget $widget): void {}
        public function setRowSpacing(int $value): void {}
        public function setColumnSpacing(int $value): void {}
        public function setColumnHomogeneous(bool $value): void {}
        public function setRowHomogeneous(bool $value): void {}
        public function attach(Widget $widget, int $column, int $row, int $width = 1, int $height = 1): void {}
        public function getBaselineRow(): int {}
        public function setBaselineRow(int $value): void {}
        public function getColumnHomogeneous(): bool {}
        public function getRowHomogeneous(): bool {}
        public function getRowSpacing(): int {}
        public function getColumnSpacing(): int {}
        public function insertColumn(int $value): void {}
        public function insertRow(int $value): void {}
        public function removeColumn(int $value): void {}
        public function removeRow(int $value): void {}
        public function getChildAt(int $column, int $row): ?Widget {}
    }

    class FlowBox extends Widget
    {
        public function append(Widget $widget): void {}
        public function prepend(Widget $widget): void {}
        public function remove(Widget $widget): void {}
        public function setHomogeneous(bool $value): void {}
        public function setRowSpacing(int $value): void {}
        public function setColumnSpacing(int $value): void {}
        public function setMinChildrenPerLine(int $value): void {}
        public function setMaxChildrenPerLine(int $value): void {}
        public function setSelectionMode(int $value): void {}
        public function getActivateOnSingleClick(): bool {}
        public function setActivateOnSingleClick(bool $value): void {}
        public function getColumnSpacing(): int {}
        public function getRowSpacing(): int {}
        public function getHomogeneous(): bool {}
        public function getMaxChildrenPerLine(): int {}
        public function getMinChildrenPerLine(): int {}
        public function getSelectionMode(): int {}
        public function selectAll(): void {}
        public function unselectAll(): void {}
        public function getChildAtIndex(int $index): ?FlowBoxChild {}
        public function selectChild(FlowBoxChild $child): void {}
        public function unselectChild(FlowBoxChild $child): void {}
        public function getSelectedChildren(): array {}
    }

    class Separator extends Widget
    {
    }

    class Picture extends Widget
    {
        public function setFilename(?string $value): void {}
        public function setCanShrink(bool $value): void {}
        public function getCanShrink(): bool {}
        public function setContentFit(int $value): void {}
        public function getContentFit(): int {}
        public function setAlternativeText(?string $value): void {}
        public function getAlternativeText(): ?string {}
        public function setResource(?string $value): void {}
    }

    class Adjustment extends \G\Object
    {
        public function getValue(): float {}
        public function setValue(float $value): void {}
        public function getLower(): float {}
        public function getUpper(): float {}
        public function setLower(float $value): void {}
        public function setUpper(float $value): void {}
        public function setStepIncrement(float $value): void {}
        public function getStepIncrement(): float {}
        public function setPageIncrement(float $value): void {}
        public function getPageIncrement(): float {}
        public function getPageSize(): float {}
        public function setPageSize(float $value): void {}
        public function getMinimumIncrement(): float {}
        public function configure(float $value, float $lower, float $upper, float $stepIncrement, float $pageIncrement, float $pageSize): void {}
    }

    class Scale extends Widget
    {
        public function setDrawValue(bool $value): void {}
        public function getDrawValue(): bool {}
        public function setDigits(int $value): void {}
        public function getDigits(): int {}
        public function setAdjustment(Adjustment $value): void {}
        public function getAdjustment(): Adjustment {}
        public function setValue(float $value): void {}
        public function getValue(): float {}
        public function getValuePos(): int {}
        public function setValuePos(int $value): void {}
        public function getHasOrigin(): bool {}
        public function setHasOrigin(bool $value): void {}
        public function clearMarks(): void {}
    }

    class ProgressBar extends Widget
    {
        public function setFraction(float $value): void {}
        public function getFraction(): float {}
        public function setShowText(bool $value): void {}
        public function setText(?string $value): void {}
        public function pulse(): void {}
        public function getShowText(): bool {}
        public function getText(): ?string {}
        public function getPulseStep(): float {}
        public function setPulseStep(float $value): void {}
        public function getInverted(): bool {}
        public function setInverted(bool $value): void {}
        public function getEllipsize(): int {}
        public function setEllipsize(int $value): void {}
    }

    class SearchEntry extends Widget
    {
        public function getText(): string {}
        public function setText(string $value): void {}
        public function setSearchDelay(int $value): void {}
        public function getSearchDelay(): int {}
        public function getKeyCaptureWidget(): ?Widget {}
        public function setKeyCaptureWidget(?Widget $widget): void {}
        public function getPlaceholderText(): ?string {}
        public function setPlaceholderText(?string $value): void {}
    }

    class ToggleButton extends Button
    {
        public function getActive(): bool {}
        public function setActive(bool $value): void {}
        public function setGroup(?ToggleButton $group): void {}
    }

    class Popover extends Widget
    {
        public function setChild(?Widget $widget): void {}
        public function getChild(): ?Widget {}
        public function popup(): void {}
        public function popdown(): void {}
        public function setAutohide(bool $value): void {}
        public function getAutohide(): bool {}
        public function getCascadePopdown(): bool {}
        public function setCascadePopdown(bool $value): void {}
        public function getHasArrow(): bool {}
        public function setHasArrow(bool $value): void {}
        public function getMnemonicsVisible(): bool {}
        public function setMnemonicsVisible(bool $value): void {}
        public function getPosition(): int {}
        public function setPosition(int $value): void {}
        public function present(): void {}
        public function setDefaultWidget(?Widget $widget): void {}
    }

    class MenuButton extends Widget
    {
        public function setIconName(string $value): void {}
        public function setLabel(string $value): void {}
        public function popup(): void {}
        public function popdown(): void {}
        public function setPopover(?Popover $value): void {}
        public function getActive(): bool {}
        public function setActive(bool $value): void {}
        public function getAlwaysShowArrow(): bool {}
        public function setAlwaysShowArrow(bool $value): void {}
        public function getChild(): ?Widget {}
        public function setChild(?Widget $widget): void {}
        public function getDirection(): int {}
        public function getHasFrame(): bool {}
        public function setHasFrame(bool $value): void {}
        public function getIconName(): ?string {}
        public function getLabel(): ?string {}
        public function getPrimary(): bool {}
        public function setPrimary(bool $value): void {}
        public function getUseUnderline(): bool {}
        public function setUseUnderline(bool $value): void {}
        public function getPopover(): ?Popover {}
    }

    class FlowBoxChild extends Widget
    {
        public function getChild(): ?Widget {}
        public function setChild(?Widget $widget): void {}
        public function getIndex(): int {}
        public function isSelected(): bool {}
        public function changed(): void {}
    }

    interface ContentFit
    {
        public const FILL = 0;
        public const CONTAIN = 1;
        public const COVER = 2;
        public const SCALE_DOWN = 3;
    }

    interface PackType
    {
        public const START = 0;
        public const END = 1;
    }

    interface SpinButtonUpdatePolicy
    {
        public const ALWAYS = 0;
        public const IF_VALID = 1;
    }

    interface BaselinePosition
    {
        public const TOP = 0;
        public const CENTER = 1;
        public const BOTTOM = 2;
    }

    interface PositionType
    {
        public const LEFT = 0;
        public const RIGHT = 1;
        public const TOP = 2;
        public const BOTTOM = 3;
    }

    interface StringFilterMatchMode
    {
        public const EXACT = 0;
        public const SUBSTRING = 1;
        public const PREFIX = 2;
    }

    interface TextDirection
    {
        public const NONE = 0;
        public const LTR = 1;
        public const RTL = 2;
    }

    interface ArrowType
    {
        public const UP = 0;
        public const DOWN = 1;
        public const LEFT = 2;
        public const RIGHT = 3;
        public const NONE = 4;
    }

    interface License
    {
        public const UNKNOWN = 0;
        public const CUSTOM = 1;
        public const GPL_2_0 = 2;
        public const GPL_3_0 = 3;
        public const LGPL_2_1 = 4;
        public const LGPL_3_0 = 5;
        public const BSD = 6;
        public const MIT_X11 = 7;
        public const ARTISTIC = 8;
        public const GPL_2_0_ONLY = 9;
        public const GPL_3_0_ONLY = 10;
        public const LGPL_2_1_ONLY = 11;
        public const LGPL_3_0_ONLY = 12;
        public const AGPL_3_0 = 13;
        public const AGPL_3_0_ONLY = 14;
        public const BSD_3 = 15;
        public const APACHE_2_0 = 16;
        public const MPL_2_0 = 17;
        public const ZERO_BSD = 18;
    }
}

namespace Pango {

    interface EllipsizeMode
    {
        public const NONE = 0;
        public const START = 1;
        public const MIDDLE = 2;
        public const END = 3;
    }
}

namespace Adw {
    function init(): bool {}

    function version(): string {}

    interface ColorScheme
    {
        public const DEFAULT = 0;
        public const FORCE_LIGHT = 1;
        public const PREFER_LIGHT = 2;
        public const PREFER_DARK = 3;
        public const FORCE_DARK = 4;
    }

    interface ToolbarStyle
    {
        public const FLAT = 0;
        public const RAISED = 1;
        public const RAISED_BORDER = 2;
    }

    class Application extends \Gtk\Application
    {
        public function getStyleManager(): StyleManager {}
    }

    final class BreakpointCondition implements \Stringable
    {
        private function __construct() {}
        public static function parse(string $expression): BreakpointCondition {}
        public static function length(int $type, float $value, int $unit): BreakpointCondition {}
        public static function ratio(int $type, int $width, int $height): BreakpointCondition {}
        public function andWith(BreakpointCondition $other): BreakpointCondition {}
        public function orWith(BreakpointCondition $other): BreakpointCondition {}
        public function __toString(): string {}
    }

    class Breakpoint extends \G\Object
    {
        public function __construct(string|BreakpointCondition $condition) {}
        public function addSetter(\G\ObjectStub $target, string $property, mixed $value): void {}
        public function getCondition(): ?string {}
        public function getConditionObject(): ?BreakpointCondition {}
        public function setCondition(string|BreakpointCondition $value): void {}
    }

    class Window extends \Gtk\Window
    {
        public function addBreakpoint(Breakpoint $breakpoint): void {}
        public function setContent(?\Gtk\Widget $widget): void {}
        public function getCurrentBreakpoint(): ?Breakpoint {}
    }

    class ApplicationWindow extends \Gtk\ApplicationWindow
    {
        public function addBreakpoint(Breakpoint $breakpoint): void {}
        public function setContent(?\Gtk\Widget $widget): void {}
        public function getCurrentBreakpoint(): ?Breakpoint {}
    }

    class HeaderBar extends \Gtk\Widget
    {
        public function packStart(\Gtk\Widget $widget): void {}
        public function packEnd(\Gtk\Widget $widget): void {}
        public function setTitleWidget(?\Gtk\Widget $widget): void {}
        public function setShowEndTitleButtons(bool $value): void {}
    }

    class ToolbarView extends \Gtk\Widget
    {
        public function addTopBar(\Gtk\Widget $widget): void {}
        public function addBottomBar(\Gtk\Widget $widget): void {}
        public function setContent(?\Gtk\Widget $widget): void {}
        /** @param ToolbarStyle::* $value */
        public function setTopBarStyle(int $value): void {}
    }

    class StatusPage extends \Gtk\Widget
    {
        public function setTitle(string $value): void {}
        public function setDescription(?string $value): void {}
        public function setIconName(?string $value): void {}
        public function setChild(?\Gtk\Widget $widget): void {}
    }

    class Clamp extends \Gtk\Widget
    {
        public function setChild(?\Gtk\Widget $widget): void {}
        public function setMaximumSize(int $value): void {}
    }

    class Toast extends \G\Object
    {
        public function __construct(string $title) {}
        public function setTitle(string $value): void {}
        public function getTitle(): string {}
        public function setTimeout(int $value): void {}
        public function setButtonLabel(?string $value): void {}
        public function dismiss(): void {}
    }

    class ToastOverlay extends \Gtk\Widget
    {
        public function setChild(?\Gtk\Widget $widget): void {}
        public function addToast(Toast $toast): void {}
    }

    class PreferencesPage extends \Gtk\Widget
    {
        public function add(PreferencesGroup $group): void {}
        public function setTitle(string $value): void {}
        public function setIconName(?string $value): void {}
    }

    class PreferencesGroup extends \Gtk\Widget
    {
        public function add(\Gtk\Widget $widget): void {}
        public function remove(\Gtk\Widget $widget): void {}
        public function setTitle(string $value): void {}
        public function setDescription(?string $value): void {}
        public function setHeaderSuffix(?\Gtk\Widget $widget): void {}
    }

    class PreferencesRow extends \Gtk\ListBoxRow
    {
        public function setTitle(string $value): void {}
        public function getTitle(): string {}
    }

    class ActionRow extends PreferencesRow
    {
        public function setSubtitle(?string $value): void {}
        public function addPrefix(\Gtk\Widget $widget): void {}
        public function addSuffix(\Gtk\Widget $widget): void {}
        public function setActivatableWidget(?\Gtk\Widget $widget): void {}
    }

    class SwitchRow extends ActionRow
    {
        public function setActive(bool $value): void {}
        public function getActive(): bool {}
    }

    class EntryRow extends PreferencesRow
    {
        public function getText(): string {}
        public function setText(string $value): void {}
        public function setShowApplyButton(bool $value): void {}
    }

    class StyleManager extends \G\Object
    {
        private function __construct() {}
        public static function getDefault(): StyleManager {}
        /** @param ColorScheme::* $value */
        public function setColorScheme(int $value): void {}
        public function getColorScheme(): int {}
        public function isDark(): bool {}
    }

    class NavigationPage extends \Gtk\Widget
    {
        public function setChild(?\Gtk\Widget $widget): void {}
        public function getChild(): ?\Gtk\Widget {}
        public function setTitle(string $value): void {}
        public function getTitle(): string {}
        public function setTag(?string $value): void {}
        public function getTag(): ?string {}
        public function setCanPop(bool $value): void {}
        public function getCanPop(): bool {}
    }

    interface Swipeable
    {
        public function getDistance(): float;
        public function getProgress(): float;
        public function getCancelProgress(): float;
        /** @return list<float> */
        public function getSnapPoints(): array;
        /**
         * @param NavigationDirection::* $direction
         * @return array{x:int, y:int, width:int, height:int}
         */
        public function getSwipeArea(int $direction, bool $isDrag): array;
    }

    class NavigationView extends \Gtk\Widget implements Swipeable
    {
        public function getDistance(): float {}
        public function getProgress(): float {}
        public function getCancelProgress(): float {}
        /** @return list<float> */
        public function getSnapPoints(): array {}
        /** @return array{x:int, y:int, width:int, height:int} */
        public function getSwipeArea(int $direction, bool $isDrag): array {}
        public function add(NavigationPage $value): void {}
        public function remove(NavigationPage $value): void {}
        public function push(NavigationPage $value): void {}
        public function pushByTag(string $value): void {}
        public function pop(): bool {}
        public function getVisiblePage(): ?NavigationPage {}
        public function setAnimateTransitions(bool $value): void {}
        public function getAnimateTransitions(): bool {}
        public function getPopOnEscape(): bool {}
        public function setPopOnEscape(bool $value): void {}
        public function findPage(string $tag): ?NavigationPage {}
        public function getPreviousPage(NavigationPage $page): ?NavigationPage {}
        public function popToPage(NavigationPage $page): bool {}
        public function popToTag(string $tag): bool {}
        /** @return list<NavigationPage> */
        public function getNavigationStack(): array {}
        /** @param list<NavigationPage> $pages */
        public function replace(array $pages): void {}
        /** @param list<string> $tags */
        public function replaceWithTags(array $tags): void {}
    }

    class NavigationSplitView extends \Gtk\Widget
    {
        public function setSidebar(?NavigationPage $value): void {}
        public function setContent(?NavigationPage $value): void {}
        public function setCollapsed(bool $value): void {}
        public function getCollapsed(): bool {}
        public function setShowContent(bool $value): void {}
        public function getShowContent(): bool {}
        public function getSidebar(): ?NavigationPage {}
        public function getContent(): ?NavigationPage {}
        public function getSidebarWidthUnit(): int {}
        public function setSidebarWidthUnit(int $value): void {}
        public function getMinSidebarWidth(): float {}
        public function setMinSidebarWidth(float $value): void {}
        public function getMaxSidebarWidth(): float {}
        public function setMaxSidebarWidth(float $value): void {}
        public function getSidebarWidthFraction(): float {}
        public function setSidebarWidthFraction(float $value): void {}
    }

    class OverlaySplitView extends \Gtk\Widget implements Swipeable
    {
        public function getDistance(): float {}
        public function getProgress(): float {}
        public function getCancelProgress(): float {}
        /** @return list<float> */
        public function getSnapPoints(): array {}
        /** @return array{x:int, y:int, width:int, height:int} */
        public function getSwipeArea(int $direction, bool $isDrag): array {}
        public function setSidebar(?\Gtk\Widget $widget): void {}
        public function setContent(?\Gtk\Widget $widget): void {}
        public function setCollapsed(bool $value): void {}
        public function getCollapsed(): bool {}
        public function setShowSidebar(bool $value): void {}
        public function getShowSidebar(): bool {}
        public function setPinSidebar(bool $value): void {}
        public function getSidebar(): ?\Gtk\Widget {}
        public function getContent(): ?\Gtk\Widget {}
        public function getPinSidebar(): bool {}
        public function getSidebarPosition(): int {}
        public function getEnableShowGesture(): bool {}
        public function setEnableShowGesture(bool $value): void {}
        public function getEnableHideGesture(): bool {}
        public function setEnableHideGesture(bool $value): void {}
        public function getSidebarWidthUnit(): int {}
        public function setSidebarWidthUnit(int $value): void {}
        public function getMinSidebarWidth(): float {}
        public function setMinSidebarWidth(float $value): void {}
        public function getMaxSidebarWidth(): float {}
        public function setMaxSidebarWidth(float $value): void {}
        public function getSidebarWidthFraction(): float {}
        public function setSidebarWidthFraction(float $value): void {}
        public function setSidebarPosition(int $value): void {}
    }

    class ViewStack extends \Gtk\Widget
    {
        public function remove(\Gtk\Widget $widget): void {}
        public function setVisibleChild(\Gtk\Widget $widget): void {}
        public function getVisibleChild(): ?\Gtk\Widget {}
        public function setVisibleChildName(string $value): void {}
        public function getVisibleChildName(): ?string {}
        public function add(\Gtk\Widget $widget): ?ViewStackPage {}
        public function addNamed(\Gtk\Widget $widget, ?string $name): ?ViewStackPage {}
        public function addTitled(\Gtk\Widget $widget, ?string $name, string $title): ?ViewStackPage {}
        public function addTitledWithIcon(\Gtk\Widget $widget, ?string $name, string $title, string $iconName): ?ViewStackPage {}
        public function getPage(\Gtk\Widget $widget): ?ViewStackPage {}
        public function getChildByName(string $name): ?\Gtk\Widget {}
        public function getHhomogeneous(): bool {}
        public function setHhomogeneous(bool $value): void {}
        public function getVhomogeneous(): bool {}
        public function setVhomogeneous(bool $value): void {}
        /** @return list<ViewStackPage> */
        public function getPages(): array {}
        public function getPagesModel(): ViewStackPages {}
    }

    class ViewSwitcher extends \Gtk\Widget
    {
        public function setStack(?ViewStack $value): void {}
        public function getStack(): ?ViewStack {}
        public function getPolicy(): int {}
        public function setPolicy(int $value): void {}
    }

    class ViewSwitcherBar extends \Gtk\Widget
    {
        public function setStack(?ViewStack $value): void {}
        public function getStack(): ?ViewStack {}
        public function setReveal(bool $value): void {}
        public function getReveal(): bool {}
    }

    /** @since libadwaita 1.5 */
    class Dialog extends \Gtk\Widget
    {
        public function addBreakpoint(Breakpoint $breakpoint): void {}
        public function setChild(?\Gtk\Widget $widget): void {}
        public function getChild(): ?\Gtk\Widget {}
        public function setTitle(string $value): void {}
        public function getTitle(): string {}
        public function setCanClose(bool $value): void {}
        public function getCanClose(): bool {}
        public function present(?\Gtk\Widget $widget): void {}
        public function close(): bool {}
        public function forceClose(): void {}
        public function getContentWidth(): int {}
        public function getContentHeight(): int {}
        public function getFollowsContentSize(): bool {}
        public function setFollowsContentSize(bool $value): void {}
        public function getPresentationMode(): int {}
        public function getFocus(): ?\Gtk\Widget {}
        public function setFocus(?\Gtk\Widget $widget): void {}
        public function getDefaultWidget(): ?\Gtk\Widget {}
        public function setDefaultWidget(?\Gtk\Widget $widget): void {}
        public function setContentWidth(int $value): void {}
        public function setContentHeight(int $value): void {}
        public function setPresentationMode(int $value): void {}
        public function getCurrentBreakpoint(): ?Breakpoint {}
    }

    /** @since libadwaita 1.5 */
    interface ResponseAppearance
    {
        public const DEFAULT = 0;
        public const SUGGESTED = 1;
        public const DESTRUCTIVE = 2;
    }

    /** @since libadwaita 1.5 */
    class AlertDialog extends Dialog
    {
        public function setHeading(string $value): void {}
        public function getHeading(): string {}
        public function setBody(string $value): void {}
        public function getBody(): string {}
        public function setDefaultResponse(?string $value): void {}
        public function setCloseResponse(string $value): void {}
        public function setExtraChild(?\Gtk\Widget $widget): void {}
        public function addResponse(string $id, string $label): void {}
        public function setResponseAppearance(string $id, int $appearance): void {}
        public function setResponseEnabled(string $id, bool $enabled): void {}
        public function getHeadingUseMarkup(): bool {}
        public function setHeadingUseMarkup(bool $value): void {}
        public function getBodyUseMarkup(): bool {}
        public function setBodyUseMarkup(bool $value): void {}
        public function getExtraChild(): ?\Gtk\Widget {}
        public function getDefaultResponse(): ?string {}
        public function getCloseResponse(): string {}
        public function hasResponse(string $id): bool {}
        public function getResponseLabel(string $id): string {}
        public function getResponseEnabled(string $id): bool {}
        public function getResponseAppearance(string $id): int {}
        public function removeResponse(string $id): void {}
        public function setResponseLabel(string $id, string $label): void {}
        /** @since libadwaita 1.6 */
        public function getPreferWideLayout(): bool {}
        /** @since libadwaita 1.6 */
        public function setPreferWideLayout(bool $value): void {}
        public function addResponses(array $responses): void {}
        public function formatBody(string $format, mixed ...$values): void {}
        public function formatHeading(string $format, mixed ...$values): void {}
        public function formatBodyMarkup(string $format, mixed ...$values): void {}
        public function formatHeadingMarkup(string $format, mixed ...$values): void {}
        public function choose(?\Gtk\Widget $parent, callable $callback): void {}
        public function chooseFinish(\Gio\AsyncResult $result): string {}
    }

    /** @since libadwaita 1.5 */
    class PreferencesDialog extends Dialog
    {
        public function add(PreferencesPage $value): void {}
        public function remove(PreferencesPage $value): void {}
        public function setVisiblePage(PreferencesPage $value): void {}
        public function getVisiblePage(): ?PreferencesPage {}
        public function setSearchEnabled(bool $value): void {}
        public function getSearchEnabled(): bool {}
        public function pushSubpage(NavigationPage $value): void {}
        public function popSubpage(): bool {}
        public function getVisiblePageName(): ?string {}
        public function setVisiblePageName(string $value): void {}
        public function addToast(Toast $value): void {}
    }

    /** @since libadwaita 1.5 */
    class AboutDialog extends Dialog
    {
        public function setApplicationName(string $value): void {}
        public function setApplicationIcon(string $value): void {}
        public function setDeveloperName(string $value): void {}
        public function setVersion(string $value): void {}
        public function setComments(string $value): void {}
        public function setWebsite(string $value): void {}
        public function setIssueUrl(string $value): void {}
        public function setCopyright(string $value): void {}
        public function setLicense(string $value): void {}
        public function getApplicationName(): string {}
        public function getApplicationIcon(): string {}
        public function getDeveloperName(): string {}
        public function getVersion(): string {}
        public function getComments(): string {}
        public function getWebsite(): string {}
        public function getIssueUrl(): string {}
        public function getCopyright(): string {}
        public function getLicense(): string {}
        public function getReleaseNotesVersion(): string {}
        public function setReleaseNotesVersion(string $value): void {}
        public function getReleaseNotes(): string {}
        public function setReleaseNotes(string $value): void {}
        public function getSupportUrl(): string {}
        public function setSupportUrl(string $value): void {}
        public function getDebugInfo(): string {}
        public function setDebugInfo(string $value): void {}
        public function getDebugInfoFilename(): string {}
        public function setDebugInfoFilename(string $value): void {}
        public function getTranslatorCredits(): string {}
        public function setTranslatorCredits(string $value): void {}
        public function getLicenseType(): int {}
        public function setLicenseType(int $value): void {}
        public function addLink(string $title, string $url): void {}
        public function getDevelopers(): array {}
        public function setDevelopers(array $people): void {}
        public function getDesigners(): array {}
        public function setDesigners(array $people): void {}
        public function getArtists(): array {}
        public function setArtists(array $people): void {}
        public function getDocumenters(): array {}
        public function setDocumenters(array $people): void {}
        public function addCreditSection(?string $name, array $people): void {}
        public function addAcknowledgementSection(?string $name, array $people): void {}
        public function addLegalSection(string $title, ?string $copyright, int $licenseType, ?string $license): void {}
    }

    class PasswordEntryRow extends EntryRow
    {
    }

    class ExpanderRow extends PreferencesRow
    {
        public function addRow(\Gtk\Widget $widget): void {}
        public function remove(\Gtk\Widget $widget): void {}
        public function addPrefix(\Gtk\Widget $widget): void {}
        public function addSuffix(\Gtk\Widget $widget): void {}
        public function setSubtitle(?string $value): void {}
        public function setExpanded(bool $value): void {}
        public function getExpanded(): bool {}
        public function setEnableExpansion(bool $value): void {}
        public function setShowEnableSwitch(bool $value): void {}
        public function getSubtitle(): ?string {}
        public function getEnableExpansion(): bool {}
        public function getShowEnableSwitch(): bool {}
        public function getTitleLines(): int {}
        public function getSubtitleLines(): int {}
        public function setTitleLines(int $value): void {}
        public function setSubtitleLines(int $value): void {}
    }

    /** @since libadwaita 1.6 */
    class ButtonRow extends PreferencesRow
    {
        public function setStartIconName(?string $value): void {}
        public function setEndIconName(?string $value): void {}
        public function getStartIconName(): ?string {}
        public function getEndIconName(): ?string {}
    }

    class SpinRow extends ActionRow
    {
        public function setStepIncrement(float $step): void {}
        public function setNumeric(bool $value): void {}
        public function setWrap(bool $value): void {}
        public function update(): void {}
        public function getValue(): float {}
        public function setRange(float $min, float $max): void {}
        public function getDigits(): int {}
        public function getNumeric(): bool {}
        public function getWrap(): bool {}
        public function getSnapToTicks(): bool {}
        public function setSnapToTicks(bool $value): void {}
        public function getUpdatePolicy(): int {}
        public function setDigits(int $value): void {}
        public function setClimbRate(float $value): void {}
        public function setValue(float $value): void {}
        public function setUpdatePolicy(int $value): void {}
        public function getClimbRate(): float {}
        public function getStepIncrement(): float {}
        public function getAdjustment(): \Gtk\Adjustment {}
        public function setAdjustment(?\Gtk\Adjustment $value): void {}
        public function configure(?\Gtk\Adjustment $adjustment, float $climbRate, int $digits): void {}
    }

    class ComboRow extends ActionRow
    {
        public function setItems(array $items): void {}
        public function getSelectedItem(): ?string {}
        public function setSelected(int $value): void {}
        public function getSelected(): int {}
        public function setUseSubtitle(bool $value): void {}
        public function getUseSubtitle(): bool {}
        public function setEnableSearch(bool $value): void {}
        public function getEnableSearch(): bool {}
        public function setSearchMatchMode(int $value): void {}
        public function getSearchMatchMode(): int {}
    }

    class SplitButton extends \Gtk\Widget
    {
        public function setPopover(?\Gtk\Popover $value): void {}
        public function getPopover(): ?\Gtk\Popover {}
        public function popup(): void {}
        public function popdown(): void {}
        public function setLabel(string $value): void {}
        public function getLabel(): ?string {}
        public function setIconName(string $value): void {}
        public function getIconName(): ?string {}
        public function setUseUnderline(bool $value): void {}
        public function getUseUnderline(): bool {}
        public function setChild(?\Gtk\Widget $widget): void {}
        public function getChild(): ?\Gtk\Widget {}
        public function setCanShrink(bool $value): void {}
        public function getCanShrink(): bool {}
        public function setDropdownTooltip(string $value): void {}
        public function getDropdownTooltip(): string {}
        public function setDirection(int $value): void {}
        public function getDirection(): int {}
    }

    class Toggle extends \G\Object
    {
        public function setName(?string $value): void {}
        public function getName(): ?string {}
        public function setLabel(?string $value): void {}
        public function getLabel(): ?string {}
        public function setIconName(?string $value): void {}
        public function getIconName(): ?string {}
        public function setUseUnderline(bool $value): void {}
        public function getUseUnderline(): bool {}
        public function setTooltip(string $value): void {}
        public function getTooltip(): string {}
        public function setDescription(string $value): void {}
        public function getDescription(): string {}
        public function setChild(?\Gtk\Widget $widget): void {}
        public function getChild(): ?\Gtk\Widget {}
        public function setEnabled(bool $value): void {}
        public function getEnabled(): bool {}
        public function getIndex(): int {}
    }

    class ToggleGroup extends \Gtk\Widget
    {
        public function add(Toggle $toggle): void {}
        public function remove(Toggle $toggle): void {}
        public function removeAll(): void {}
        public function getToggle(int $index): ?Toggle {}
        public function getToggleByName(string $name): ?Toggle {}
        public function getToggles(): array {}
        public function getNToggles(): int {}
        public function setActive(int $value): void {}
        public function getActive(): int {}
        public function setActiveName(?string $value): void {}
        public function getActiveName(): ?string {}
        public function setHomogeneous(bool $value): void {}
        public function getHomogeneous(): bool {}
        public function setCanShrink(bool $value): void {}
        public function getCanShrink(): bool {}
    }

    class InlineViewSwitcher extends \Gtk\Widget
    {
        public function setStack(?ViewStack $value): void {}
        public function getStack(): ?ViewStack {}
        public function setDisplayMode(int $value): void {}
        public function getDisplayMode(): int {}
        public function setHomogeneous(bool $value): void {}
        public function getHomogeneous(): bool {}
        public function setCanShrink(bool $value): void {}
        public function getCanShrink(): bool {}
    }

    class Bin extends \Gtk\Widget
    {
        public function setChild(?\Gtk\Widget $widget): void {}
        public function getChild(): ?\Gtk\Widget {}
    }

    class BreakpointBin extends \Gtk\Widget
    {
        public function addBreakpoint(Breakpoint $breakpoint): void {}
        /** @since libadwaita 1.5 */
        public function removeBreakpoint(Breakpoint $breakpoint): void {}
        public function getCurrentBreakpoint(): ?Breakpoint {}
        public function setChild(?\Gtk\Widget $widget): void {}
        public function getChild(): ?\Gtk\Widget {}
    }

    /** @since libadwaita 1.6 */
    class Layout extends \G\Object
    {
        public function __construct(\Gtk\Widget $content) {}
        public function getContent(): \Gtk\Widget {}
        public function getName(): ?string {}
        public function setName(?string $value): void {}
    }

    /** @since libadwaita 1.6 */
    class LayoutSlot extends \Gtk\Widget
    {
        public function __construct(string $id) {}
        public function getSlotId(): string {}
    }

    /** @since libadwaita 1.6 */
    class MultiLayoutView extends \Gtk\Widget
    {
        public function addLayout(Layout $layout): void {}
        public function removeLayout(Layout $layout): void {}
        public function setLayout(Layout $layout): void {}
        public function getLayout(): ?Layout {}
        public function getLayoutName(): ?string {}
        public function setLayoutName(string $value): void {}
        public function getLayoutByName(string $name): ?Layout {}
        public function getChild(string $id): ?\Gtk\Widget {}
        public function setChild(string $id, \Gtk\Widget $child): void {}
    }

    /** @since libadwaita 1.6 */
    class BottomSheet extends \Gtk\Widget implements Swipeable
    {
        public function getDistance(): float {}
        public function getProgress(): float {}
        public function getCancelProgress(): float {}
        /** @return list<float> */
        public function getSnapPoints(): array {}
        /** @return array{x:int, y:int, width:int, height:int} */
        public function getSwipeArea(int $direction, bool $isDrag): array {}
        public function setAlign(float $value): void {}
        public function getAlign(): float {}
        public function setContent(?\Gtk\Widget $widget): void {}
        public function getContent(): ?\Gtk\Widget {}
        public function setSheet(?\Gtk\Widget $widget): void {}
        public function getSheet(): ?\Gtk\Widget {}
        public function setBottomBar(?\Gtk\Widget $widget): void {}
        public function getBottomBar(): ?\Gtk\Widget {}
        public function setOpen(bool $value): void {}
        public function getOpen(): bool {}
        public function setFullWidth(bool $value): void {}
        public function getFullWidth(): bool {}
        public function setShowDragHandle(bool $value): void {}
        public function getShowDragHandle(): bool {}
        public function setModal(bool $value): void {}
        public function getModal(): bool {}
        public function setCanOpen(bool $value): void {}
        public function getCanOpen(): bool {}
        public function setCanClose(bool $value): void {}
        public function getCanClose(): bool {}
        public function getSheetHeight(): int {}
        public function getBottomBarHeight(): int {}
        public function setRevealBottomBar(bool $value): void {}
        public function getRevealBottomBar(): bool {}
    }

    class ClampLayout extends \Gtk\LayoutManager
    {
        public function setMaximumSize(int $value): void {}
        public function getMaximumSize(): int {}
        public function setTighteningThreshold(int $value): void {}
        public function getTighteningThreshold(): int {}
        public function setUnit(int $value): void {}
        public function getUnit(): int {}
    }

    class ClampScrollable extends \Gtk\Widget
    {
        public function setMaximumSize(int $value): void {}
        public function getMaximumSize(): int {}
        public function setTighteningThreshold(int $value): void {}
        public function getTighteningThreshold(): int {}
        public function setUnit(int $value): void {}
        public function getUnit(): int {}
        public function setChild(?\Gtk\Widget $widget): void {}
        public function getChild(): ?\Gtk\Widget {}
    }

    /** @since libadwaita 1.7 */
    class WrapLayout extends \Gtk\LayoutManager
    {
        public function setChildSpacing(int $value): void {}
        public function getChildSpacing(): int {}
        public function setLineSpacing(int $value): void {}
        public function getLineSpacing(): int {}
        public function setNaturalLineLength(int $value): void {}
        public function getNaturalLineLength(): int {}
        public function setPackDirection(int $value): void {}
        public function getPackDirection(): int {}
        public function setJustify(int $value): void {}
        public function getJustify(): int {}
        public function setWrapPolicy(int $value): void {}
        public function getWrapPolicy(): int {}
        public function setChildSpacingUnit(int $value): void {}
        public function getChildSpacingUnit(): int {}
        public function setLineSpacingUnit(int $value): void {}
        public function getLineSpacingUnit(): int {}
        public function setNaturalLineLengthUnit(int $value): void {}
        public function getNaturalLineLengthUnit(): int {}
        public function setAlign(float $value): void {}
        public function getAlign(): float {}
        public function setJustifyLastLine(bool $value): void {}
        public function getJustifyLastLine(): bool {}
        public function setLineHomogeneous(bool $value): void {}
        public function getLineHomogeneous(): bool {}
        public function setWrapReverse(bool $value): void {}
        public function getWrapReverse(): bool {}
    }

    /** @since libadwaita 1.8 */
    class ShortcutLabel extends \Gtk\Widget
    {
        public function __construct(string $accelerator) {}
        public function setAccelerator(string $value): void {}
        public function getAccelerator(): string {}
        public function setDisabledText(string $value): void {}
        public function getDisabledText(): string {}
    }

    /** @since libadwaita 1.8 */
    class ShortcutsItem extends \G\Object
    {
        public function __construct(string $title, string $accelerator) {}
        public static function fromAction(string $title, string $actionName): ShortcutsItem {}
        /** @param \Gtk\TextDirection::* $value */
        public function setDirection(int $value): void {}
        public function getDirection(): int {}
        public function setTitle(string $value): void {}
        public function getTitle(): string {}
        public function setSubtitle(string $value): void {}
        public function getSubtitle(): string {}
        public function setAccelerator(string $value): void {}
        public function getAccelerator(): string {}
        public function setActionName(string $value): void {}
        public function getActionName(): string {}
    }

    /** @since libadwaita 1.8 */
    class ShortcutsSection extends \G\Object
    {
        public function __construct(?string $title = null) {}
        public function add(ShortcutsItem $item): void {}
        public function setTitle(?string $value): void {}
        public function getTitle(): ?string {}
    }

    /** @since libadwaita 1.8 */
    class ShortcutsDialog extends Dialog
    {
        public function add(ShortcutsSection $section): void {}
    }

    /** @since libadwaita 1.9 */
    class SidebarItem extends \G\Object
    {
        public function getSection(): ?SidebarSection {}
        public function __construct(string $title) {}
        public function setIconPaintable(?\G\ObjectStub $paintable): void {}
        public function getIconPaintable(): ?\G\ObjectStub {}
        public function setUseUnderline(bool $value): void {}
        public function getUseUnderline(): bool {}
        public function setVisible(bool $value): void {}
        public function getVisible(): bool {}
        public function setEnabled(bool $value): void {}
        public function getEnabled(): bool {}
        public function setDragMotionActivate(bool $value): void {}
        public function getDragMotionActivate(): bool {}
        public function setSuffix(?\Gtk\Widget $widget): void {}
        public function getSuffix(): ?\Gtk\Widget {}
        public function getIndex(): int {}
        public function getSectionIndex(): int {}
        public function setTitle(?string $value): void {}
        public function getTitle(): ?string {}
        public function setSubtitle(?string $value): void {}
        public function getSubtitle(): ?string {}
        public function setIconName(?string $value): void {}
        public function getIconName(): ?string {}
        public function setTooltip(?string $value): void {}
        public function getTooltip(): ?string {}
    }

    /** @since libadwaita 1.9 */
    class SidebarSection extends \G\Object
    {
        public function getSidebar(): ?Sidebar {}
        public function append(SidebarItem $item): void {}
        public function prepend(SidebarItem $item): void {}
        public function insert(SidebarItem $item, int $position): void {}
        public function remove(SidebarItem $item): void {}
        public function removeAll(): void {}
        public function getItem(int $index): ?SidebarItem {}
        /** @return list<SidebarItem> */
        public function getItems(): array {}
        public function setTitle(?string $value): void {}
        public function getTitle(): ?string {}
    }

    /** @since libadwaita 1.9 */
    class Sidebar extends \Gtk\Widget
    {
        public function append(SidebarSection $section): void {}
        public function prepend(SidebarSection $section): void {}
        public function insert(SidebarSection $section, int $position): void {}
        public function remove(SidebarSection $section): void {}
        public function removeAll(): void {}
        public function getSection(int $index): ?SidebarSection {}
        /** @return list<SidebarSection> */
        public function getSections(): array {}
        public function getItem(int $index): ?SidebarItem {}
        /** @return list<SidebarItem> */
        public function getItems(): array {}
        public function setDropPreload(bool $value): void {}
        public function getDropPreload(): bool {}
        public function setPlaceholder(?\Gtk\Widget $widget): void {}
        public function getPlaceholder(): ?\Gtk\Widget {}
        public function getMode(): int {}
        public function setMode(int $value): void {}
        public function setSelected(int $value): void {}
        public function getSelected(): int {}
        public function getSelectedItem(): ?SidebarItem {}
    }

    /** @since libadwaita 1.9 */
    class ViewSwitcherSidebar extends \Gtk\Widget
    {
        public function setPlaceholder(?\Gtk\Widget $widget): void {}
        public function getPlaceholder(): ?\Gtk\Widget {}
        public function getMode(): int {}
        public function setMode(int $value): void {}
        public function setStack(?ViewStack $stack): void {}
        public function getStack(): ?ViewStack {}
    }

    final class TabPage extends \G\Object
    {
        private function __construct() {}
        public function getChild(): \Gtk\Widget {}
        public function getParent(): ?TabPage {}
        public function getSelected(): bool {}
        public function getPinned(): bool {}
        public function getTitle(): string {}
        public function setTitle(string $value): void {}
        public function getTooltip(): string {}
        public function setTooltip(?string $value): void {}
        public function getLoading(): bool {}
        public function setLoading(bool $value): void {}
        public function getIndicatorTooltip(): string {}
        public function setIndicatorTooltip(?string $value): void {}
        public function getIndicatorActivatable(): bool {}
        public function setIndicatorActivatable(bool $value): void {}
        public function getNeedsAttention(): bool {}
        public function setNeedsAttention(bool $value): void {}
        public function getKeyword(): ?string {}
        public function setKeyword(?string $value): void {}
        public function getLiveThumbnail(): bool {}
        public function setLiveThumbnail(bool $value): void {}
        public function invalidateThumbnail(): void {}
    }

    class TabView extends \Gtk\Widget
    {
        public function append(\Gtk\Widget $child): TabPage {}
        public function prepend(\Gtk\Widget $child): TabPage {}
        public function appendPinned(\Gtk\Widget $child): TabPage {}
        public function prependPinned(\Gtk\Widget $child): TabPage {}
        public function insert(\Gtk\Widget $child, int $position): TabPage {}
        public function insertPinned(\Gtk\Widget $child, int $position): TabPage {}
        public function getPage(\Gtk\Widget $child): ?TabPage {}
        public function getNthPage(int $position): ?TabPage {}
        public function setPagePinned(TabPage $page, bool $pinned): void {}
        public function reorderPage(TabPage $page, int $position): bool {}
        public function getPagePosition(TabPage $page): int {}
        public function setSelectedPage(TabPage $page): void {}
        public function closePage(TabPage $page): void {}
        public function closeOtherPages(TabPage $page): void {}
        public function closePagesBefore(TabPage $page): void {}
        public function closePagesAfter(TabPage $page): void {}
        public function reorderBackward(TabPage $page): bool {}
        public function reorderForward(TabPage $page): bool {}
        public function reorderFirst(TabPage $page): bool {}
        public function reorderLast(TabPage $page): bool {}
        public function getNPages(): int {}
        public function getNPinnedPages(): int {}
        public function getIsTransferringPage(): bool {}
        public function getSelectedPage(): ?TabPage {}
        public function selectPreviousPage(): bool {}
        public function selectNextPage(): bool {}
        public function setShortcuts(int $shortcuts): void {}
        public function addShortcuts(int $shortcuts): void {}
        public function removeShortcuts(int $shortcuts): void {}
        public function getShortcuts(): int {}
        public function invalidateThumbnails(): void {}
    }

    class TabBar extends \Gtk\Widget
    {
        public function getView(): ?TabView {}
        public function setView(?TabView $view): void {}
        public function getAutohide(): bool {}
        public function setAutohide(bool $value): void {}
        public function getTabsRevealed(): bool {}
        public function getExpandTabs(): bool {}
        public function setExpandTabs(bool $value): void {}
        public function getInverted(): bool {}
        public function setInverted(bool $value): void {}
        public function getIsOverflowing(): bool {}
        public function getStartActionWidget(): ?\Gtk\Widget {}
        public function setStartActionWidget(?\Gtk\Widget $widget): void {}
        public function getEndActionWidget(): ?\Gtk\Widget {}
        public function setEndActionWidget(?\Gtk\Widget $widget): void {}
    }

    class TabButton extends \Gtk\Widget
    {
        public function getView(): ?TabView {}
        public function setView(?TabView $view): void {}
    }

    class TabOverview extends \Gtk\Widget
    {
        public function getView(): ?TabView {}
        public function setView(?TabView $view): void {}
        public function getChild(): ?\Gtk\Widget {}
        public function setChild(?\Gtk\Widget $widget): void {}
        public function getOpen(): bool {}
        public function setOpen(bool $value): void {}
        public function getInverted(): bool {}
        public function setInverted(bool $value): void {}
        public function getEnableSearch(): bool {}
        public function setEnableSearch(bool $value): void {}
        public function getSearchActive(): bool {}
        public function getEnableNewTab(): bool {}
        public function setEnableNewTab(bool $value): void {}
        public function getShowStartTitleButtons(): bool {}
        public function setShowStartTitleButtons(bool $value): void {}
        public function getShowEndTitleButtons(): bool {}
        public function setShowEndTitleButtons(bool $value): void {}
    }

    class Carousel extends \Gtk\Widget implements Swipeable
    {
        public function getDistance(): float {}
        public function getProgress(): float {}
        public function getCancelProgress(): float {}
        /** @return list<float> */
        public function getSnapPoints(): array {}
        /** @return array{x:int, y:int, width:int, height:int} */
        public function getSwipeArea(int $direction, bool $isDrag): array {}
        public function getNthPage(int $index): ?\Gtk\Widget {}
        public function getPosition(): float {}
        public function setSpacing(int $value): void {}
        public function setRevealDuration(int $value): void {}
        public function append(\Gtk\Widget $widget): void {}
        public function prepend(\Gtk\Widget $widget): void {}
        public function insert(\Gtk\Widget $widget, int $position): void {}
        public function reorder(\Gtk\Widget $widget, int $position): void {}
        public function remove(\Gtk\Widget $widget): void {}
        public function scrollTo(\Gtk\Widget $widget, bool $animate = true): void {}
        public function setInteractive(bool $value): void {}
        public function getInteractive(): bool {}
        public function setAllowMouseDrag(bool $value): void {}
        public function getAllowMouseDrag(): bool {}
        public function setAllowScrollWheel(bool $value): void {}
        public function getAllowScrollWheel(): bool {}
        public function setAllowLongSwipes(bool $value): void {}
        public function getAllowLongSwipes(): bool {}
        public function getSpacing(): int {}
        public function getRevealDuration(): int {}
        public function getNPages(): int {}
    }

    class CarouselIndicatorDots extends \Gtk\Widget
    {
        public function setCarousel(?Carousel $carousel): void {}
        public function getCarousel(): ?Carousel {}
    }

    class CarouselIndicatorLines extends \Gtk\Widget
    {
        public function setCarousel(?Carousel $carousel): void {}
        public function getCarousel(): ?Carousel {}
    }

    class SwipeTracker extends \G\Object
    {
        /** @param \Gtk\Widget&Swipeable $swipeable */
        public function __construct(Swipeable $swipeable) {}
        public function getSwipeable(): Swipeable {}
        public function shiftPosition(float $value): void {}
        public function setEnabled(bool $value): void {}
        public function getEnabled(): bool {}
        public function setReversed(bool $value): void {}
        public function getReversed(): bool {}
        public function setAllowMouseDrag(bool $value): void {}
        public function getAllowMouseDrag(): bool {}
        public function setAllowLongSwipes(bool $value): void {}
        public function getAllowLongSwipes(): bool {}
        public function setLowerOvershoot(bool $value): void {}
        public function getLowerOvershoot(): bool {}
        public function setUpperOvershoot(bool $value): void {}
        public function getUpperOvershoot(): bool {}
        /** @since libadwaita 1.5 */
        public function setAllowWindowHandle(bool $value): void {}
        /** @since libadwaita 1.5 */
        public function getAllowWindowHandle(): bool {}
    }

    class Avatar extends \Gtk\Widget
    {
        public function setText(?string $value): void {}
        public function getText(): ?string {}
        public function setIconName(?string $value): void {}
        public function getIconName(): ?string {}
        public function setShowInitials(bool $value): void {}
        public function getShowInitials(): bool {}
        public function setSize(int $value): void {}
        public function getSize(): int {}
        public function setCustomImage(?\G\ObjectStub $image): void {}
        public function getCustomImage(): ?\G\ObjectStub {}
    }

    class ButtonContent extends \Gtk\Widget
    {
        public function setLabel(string $value): void {}
        public function getLabel(): string {}
        public function setIconName(string $value): void {}
        public function getIconName(): string {}
        public function setUseUnderline(bool $value): void {}
        public function getUseUnderline(): bool {}
        public function setCanShrink(bool $value): void {}
        public function getCanShrink(): bool {}
    }

    /** @since libadwaita 1.7 */
    class WrapBox extends \Gtk\Widget
    {
        public function setChildSpacing(int $value): void {}
        public function getChildSpacing(): int {}
        public function setLineSpacing(int $value): void {}
        public function getLineSpacing(): int {}
        public function setNaturalLineLength(int $value): void {}
        public function getNaturalLineLength(): int {}
        public function setPackDirection(int $value): void {}
        public function getPackDirection(): int {}
        public function setJustify(int $value): void {}
        public function getJustify(): int {}
        public function setWrapPolicy(int $value): void {}
        public function getWrapPolicy(): int {}
        public function setChildSpacingUnit(int $value): void {}
        public function getChildSpacingUnit(): int {}
        public function setLineSpacingUnit(int $value): void {}
        public function getLineSpacingUnit(): int {}
        public function setNaturalLineLengthUnit(int $value): void {}
        public function getNaturalLineLengthUnit(): int {}
        public function setJustifyLastLine(bool $value): void {}
        public function getJustifyLastLine(): bool {}
        public function setLineHomogeneous(bool $value): void {}
        public function getLineHomogeneous(): bool {}
        public function setWrapReverse(bool $value): void {}
        public function getWrapReverse(): bool {}
        public function setAlign(float $value): void {}
        public function getAlign(): float {}
        public function append(\Gtk\Widget $widget): void {}
        public function prepend(\Gtk\Widget $widget): void {}
        public function remove(\Gtk\Widget $widget): void {}
        public function insertChildAfter(\Gtk\Widget $child, ?\Gtk\Widget $sibling): void {}
        public function reorderChildAfter(\Gtk\Widget $child, ?\Gtk\Widget $sibling): void {}
        /** @since libadwaita 1.8 */
        public function removeAll(): void {}
    }

    class WindowTitle extends \Gtk\Widget
    {
        public function setTitle(string $value): void {}
        public function getTitle(): string {}
        public function setSubtitle(string $value): void {}
        public function getSubtitle(): string {}
    }

    class Banner extends \Gtk\Widget
    {
        public function setTitle(string $value): void {}
        public function getTitle(): string {}
        public function setButtonLabel(?string $value): void {}
        public function getButtonLabel(): ?string {}
        public function setRevealed(bool $value): void {}
        public function getRevealed(): bool {}
        public function setUseMarkup(bool $value): void {}
        public function getUseMarkup(): bool {}
    }

    /** @since libadwaita 1.6 */
    class Spinner extends \Gtk\Widget
    {
    }

    final class ViewStackPages extends \G\Object
    {
        private function __construct() {}
        public function getNItems(): int {}
        public function getItem(int $index): ?ViewStackPage {}
        public function getSelectedPage(): ?ViewStackPage {}
        public function setSelectedPage(ViewStackPage $page): void {}
    }

    class ViewStackPage extends \G\Object
    {
        private function __construct() {}
        public function getChild(): ?\Gtk\Widget {}
        public function getName(): ?string {}
        public function setName(?string $value): void {}
        public function getTitle(): ?string {}
        public function setTitle(?string $value): void {}
        public function getIconName(): ?string {}
        public function setIconName(?string $value): void {}
        public function getNeedsAttention(): bool {}
        public function setNeedsAttention(bool $value): void {}
        public function getUseUnderline(): bool {}
        public function setUseUnderline(bool $value): void {}
        public function getBadgeNumber(): int {}
        public function getVisible(): bool {}
        public function setVisible(bool $value): void {}
        public function setBadgeNumber(int $value): void {}
    }

    interface TabViewShortcuts
    {
        public const NONE = 0;
        public const CONTROL_TAB = 1;
        public const CONTROL_SHIFT_TAB = 2;
        public const CONTROL_PAGE_UP = 4;
        public const CONTROL_PAGE_DOWN = 8;
        public const CONTROL_HOME = 16;
        public const CONTROL_END = 32;
        public const CONTROL_SHIFT_PAGE_UP = 64;
        public const CONTROL_SHIFT_PAGE_DOWN = 128;
        public const CONTROL_SHIFT_HOME = 256;
        public const CONTROL_SHIFT_END = 512;
        public const ALT_DIGITS = 1024;
        public const ALT_ZERO = 2048;
        public const ALL_SHORTCUTS = 4095;
    }

    interface NavigationDirection
    {
        public const BACK = 0;
        public const FORWARD = 1;
    }

    /** @since libadwaita 1.9 */
    interface SidebarMode
    {
        public const SIDEBAR = 0;
        public const PAGE = 1;
    }

    interface ViewSwitcherPolicy
    {
        public const NARROW = 0;
        public const WIDE = 1;
    }

    /** @since libadwaita 1.7 */
    interface InlineViewSwitcherDisplayMode
    {
        public const LABELS = 0;
        public const ICONS = 1;
        public const BOTH = 2;
    }

    /** @since libadwaita 1.7 */
    interface JustifyMode
    {
        public const NONE = 0;
        public const FILL = 1;
        public const SPREAD = 2;
    }

    /** @since libadwaita 1.7 */
    interface PackDirection
    {
        public const START_TO_END = 0;
        public const END_TO_START = 1;
    }

    /** @since libadwaita 1.7 */
    interface WrapPolicy
    {
        public const MINIMUM = 0;
        public const NATURAL = 1;
    }

    interface BreakpointConditionLengthType
    {
        public const MIN_WIDTH = 0;
        public const MAX_WIDTH = 1;
        public const MIN_HEIGHT = 2;
        public const MAX_HEIGHT = 3;
    }

    interface BreakpointConditionRatioType
    {
        public const MIN_ASPECT_RATIO = 0;
        public const MAX_ASPECT_RATIO = 1;
    }

    interface LengthUnit
    {
        public const PX = 0;
        public const PT = 1;
        public const SP = 2;
    }

    /** @since libadwaita 1.5 */
    interface DialogPresentationMode
    {
        public const AUTO = 0;
        public const FLOATING = 1;
        public const BOTTOM_SHEET = 2;
    }
}
