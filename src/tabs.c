/*
 * php-gtk4: GTK 4 and libadwaita bindings for PHP
 *
 * Copyright (c) 2026 Serhii Cherneha
 * Licensed under the CSSM-ULv2. See LICENSE for details.
 *
 * libadwaita tab views, pages and controls.
 */

#include "../php_gtk4.h"
#include "arginfo.h"

static zend_class_entry *tab_view_ce, *tab_page_ce;

ZEND_BEGIN_ARG_INFO_EX(arginfo_tab_private, 0, 0, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_TabPage, __construct)
{
	zend_throw_error(NULL, "Create pages through Adw\\TabView");
}

/* Adw\TabPage */

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_tab_page_get_child, 0, 0, Gtk\\Widget, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_tab_page_get_parent, 0, 0, Adw\\TabPage, 1)
ZEND_END_ARG_INFO()

GTK4_METHOD_GET_OBJECT(Adw_TabPage, getChild, AdwTabPage, adw_tab_page_get_child)
GTK4_METHOD_GET_OBJECT(Adw_TabPage, getParent, AdwTabPage, adw_tab_page_get_parent)
GTK4_METHOD_GET_BOOL(Adw_TabPage, getSelected, AdwTabPage, adw_tab_page_get_selected)
GTK4_METHOD_GET_BOOL(Adw_TabPage, getPinned, AdwTabPage, adw_tab_page_get_pinned)
GTK4_METHOD_GET_STRING(Adw_TabPage, getTitle, AdwTabPage, adw_tab_page_get_title)
GTK4_METHOD_SET_STRING(Adw_TabPage, setTitle, AdwTabPage, adw_tab_page_set_title)
GTK4_METHOD_GET_STRING(Adw_TabPage, getTooltip, AdwTabPage, adw_tab_page_get_tooltip)
GTK4_METHOD_SET_NULLABLE_STRING(Adw_TabPage, setTooltip, AdwTabPage, adw_tab_page_set_tooltip)
GTK4_METHOD_GET_BOOL(Adw_TabPage, getLoading, AdwTabPage, adw_tab_page_get_loading)
GTK4_METHOD_SET_BOOL(Adw_TabPage, setLoading, AdwTabPage, adw_tab_page_set_loading)
GTK4_METHOD_GET_STRING(Adw_TabPage, getIndicatorTooltip, AdwTabPage, adw_tab_page_get_indicator_tooltip)

static void tab_page_set_indicator_tooltip(AdwTabPage *page, const char *tooltip)
{
	/* Unlike the main tooltip setter, libadwaita requires a non-null string here. */
	adw_tab_page_set_indicator_tooltip(page, tooltip ? tooltip : "");
}

GTK4_METHOD_SET_NULLABLE_STRING(Adw_TabPage, setIndicatorTooltip, AdwTabPage, tab_page_set_indicator_tooltip)
GTK4_METHOD_GET_BOOL(Adw_TabPage, getIndicatorActivatable, AdwTabPage, adw_tab_page_get_indicator_activatable)
GTK4_METHOD_SET_BOOL(Adw_TabPage, setIndicatorActivatable, AdwTabPage, adw_tab_page_set_indicator_activatable)
GTK4_METHOD_GET_BOOL(Adw_TabPage, getNeedsAttention, AdwTabPage, adw_tab_page_get_needs_attention)
GTK4_METHOD_SET_BOOL(Adw_TabPage, setNeedsAttention, AdwTabPage, adw_tab_page_set_needs_attention)
GTK4_METHOD_GET_NULLABLE_STRING(Adw_TabPage, getKeyword, AdwTabPage, adw_tab_page_get_keyword)
GTK4_METHOD_SET_NULLABLE_STRING(Adw_TabPage, setKeyword, AdwTabPage, adw_tab_page_set_keyword)
GTK4_METHOD_GET_BOOL(Adw_TabPage, getLiveThumbnail, AdwTabPage, adw_tab_page_get_live_thumbnail)
GTK4_METHOD_SET_BOOL(Adw_TabPage, setLiveThumbnail, AdwTabPage, adw_tab_page_set_live_thumbnail)
GTK4_METHOD_VOID(Adw_TabPage, invalidateThumbnail, AdwTabPage, adw_tab_page_invalidate_thumbnail)

static const zend_function_entry adw_tab_page_methods[] = {
	PHP_ME(Adw_TabPage, __construct, arginfo_tab_private, ZEND_ACC_PRIVATE)
	PHP_ME(Adw_TabPage, getChild, arginfo_tab_page_get_child, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabPage, getParent, arginfo_tab_page_get_parent, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabPage, getSelected, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabPage, getPinned, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabPage, getTitle, arginfo_gtk4_get_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabPage, setTitle, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabPage, getTooltip, arginfo_gtk4_get_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabPage, setTooltip, arginfo_gtk4_set_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabPage, getLoading, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabPage, setLoading, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabPage, getIndicatorTooltip, arginfo_gtk4_get_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabPage, setIndicatorTooltip, arginfo_gtk4_set_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabPage, getIndicatorActivatable, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabPage, setIndicatorActivatable, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabPage, getNeedsAttention, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabPage, setNeedsAttention, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabPage, getKeyword, arginfo_gtk4_get_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabPage, setKeyword, arginfo_gtk4_set_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabPage, getLiveThumbnail, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabPage, setLiveThumbnail, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabPage, invalidateThumbnail, arginfo_gtk4_void, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Adw\TabView */

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_tab_view_append, 0, 1, Adw\\TabPage, 0)
	ZEND_ARG_OBJ_INFO(0, child, Gtk\\Widget, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_tab_view_insert, 0, 2, Adw\\TabPage, 0)
	ZEND_ARG_OBJ_INFO(0, child, Gtk\\Widget, 0)
	ZEND_ARG_TYPE_INFO(0, position, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_tab_view_get_page, 0, 1, Adw\\TabPage, 1)
	ZEND_ARG_OBJ_INFO(0, child, Gtk\\Widget, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_tab_view_get_nth_page, 0, 1, Adw\\TabPage, 1)
	ZEND_ARG_TYPE_INFO(0, position, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_tab_view_set_page_pinned, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, page, Adw\\TabPage, 0)
	ZEND_ARG_TYPE_INFO(0, pinned, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_tab_view_reorder_page, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, page, Adw\\TabPage, 0)
	ZEND_ARG_TYPE_INFO(0, position, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_tab_view_get_page_position, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, page, Adw\\TabPage, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_tab_view_set_selected_page, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, page, Adw\\TabPage, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_tab_view_reorder_backward, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, page, Adw\\TabPage, 0)
ZEND_END_ARG_INFO()

typedef enum { TAB_APPEND, TAB_PREPEND, TAB_INSERT } tab_insert_mode;

static bool tab_child_valid(GtkWidget *owner, GtkWidget *child)
{
	if (child == owner || gtk_widget_get_parent(child) ||
			gtk_widget_is_ancestor(owner, child) || GTK_IS_ROOT(child)) {
		zend_argument_value_error(1, "must be an unparented child widget");
		return false;
	}
	return true;
}

static void tab_view_add(INTERNAL_FUNCTION_PARAMETERS, bool pinned, tab_insert_mode mode)
{
	zval *value;
	zend_long position = 0;
	if (mode == TAB_INSERT) {
		ZEND_PARSE_PARAMETERS_START(2, 2)
			Z_PARAM_OBJECT_OF_CLASS(value, gtk4_widget_ce)
			Z_PARAM_LONG(position)
		ZEND_PARSE_PARAMETERS_END();
	} else {
		ZEND_PARSE_PARAMETERS_START(1, 1)
			Z_PARAM_OBJECT_OF_CLASS(value, gtk4_widget_ce)
		ZEND_PARSE_PARAMETERS_END();
	}
	GTK4_FETCH(AdwTabView, self);
	GTK4_FETCH_ARG(GtkWidget, child, value);
	if (!tab_child_valid(GTK_WIDGET(self), child)) {
		RETURN_THROWS();
	}
	int boundary = adw_tab_view_get_n_pinned_pages(self);
	int first = pinned ? 0 : boundary;
	int end = pinned ? boundary : adw_tab_view_get_n_pages(self);
	if (mode != TAB_INSERT) {
		position = mode == TAB_PREPEND ? first : end;
	} else if (position < first || position > end) {
		zend_argument_value_error(2, "must be between %d and %d", first, end);
		RETURN_THROWS();
	}
	AdwTabPage *page = pinned ? adw_tab_view_insert_pinned(self, child, position)
	                          : adw_tab_view_insert(self, child, position);
	php_gtk4_object_wrap(return_value, G_OBJECT(page));
}

PHP_METHOD(Adw_TabView, append)        { tab_view_add(INTERNAL_FUNCTION_PARAM_PASSTHRU, false, TAB_APPEND); }
PHP_METHOD(Adw_TabView, prepend)       { tab_view_add(INTERNAL_FUNCTION_PARAM_PASSTHRU, false, TAB_PREPEND); }
PHP_METHOD(Adw_TabView, appendPinned)  { tab_view_add(INTERNAL_FUNCTION_PARAM_PASSTHRU, true, TAB_APPEND); }
PHP_METHOD(Adw_TabView, prependPinned) { tab_view_add(INTERNAL_FUNCTION_PARAM_PASSTHRU, true, TAB_PREPEND); }
PHP_METHOD(Adw_TabView, insert)        { tab_view_add(INTERNAL_FUNCTION_PARAM_PASSTHRU, false, TAB_INSERT); }
PHP_METHOD(Adw_TabView, insertPinned)  { tab_view_add(INTERNAL_FUNCTION_PARAM_PASSTHRU, true, TAB_INSERT); }

PHP_METHOD(Adw_TabView, getNthPage)
{
	zend_long position;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(position)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwTabView, self);
	if (position < 0 || position >= adw_tab_view_get_n_pages(self)) {
		RETURN_NULL();
	}
	php_gtk4_object_wrap(return_value, G_OBJECT(adw_tab_view_get_nth_page(self, position)));
}

/* Native page operations require membership even when the page is still alive. */
static AdwTabPage *tab_find_child(AdwTabView *view, GtkWidget *child)
{
	int n = adw_tab_view_get_n_pages(view);
	for (int i = 0; i < n; i++) {
		AdwTabPage *page = adw_tab_view_get_nth_page(view, i);
		if (adw_tab_page_get_child(page) == child) {
			return page;
		}
	}
	return NULL;
}

PHP_METHOD(Adw_TabView, getPage)
{
	zval *value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(value, gtk4_widget_ce)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwTabView, self);
	GTK4_FETCH_ARG(GtkWidget, child, value);
	php_gtk4_object_wrap(return_value, G_OBJECT(tab_find_child(self, child)));
}

#define TAB_FETCH_PAGE() \
	GTK4_FETCH(AdwTabView, self); \
	GTK4_FETCH_ARG(AdwTabPage, page, value); \
	if (tab_find_child(self, adw_tab_page_get_child(page)) != page) { \
		zend_argument_value_error(1, "must belong to this tab view"); \
		RETURN_THROWS(); \
	}

#define TAB_PAGE_METHOD(name, action) \
	PHP_METHOD(Adw_TabView, name) \
	{ \
		zval *value; \
		ZEND_PARSE_PARAMETERS_START(1, 1) \
			Z_PARAM_OBJECT_OF_CLASS(value, tab_page_ce) \
		ZEND_PARSE_PARAMETERS_END(); \
		TAB_FETCH_PAGE(); \
		action; \
	}

TAB_PAGE_METHOD(getPagePosition, RETURN_LONG(adw_tab_view_get_page_position(self, page)))
TAB_PAGE_METHOD(setSelectedPage, adw_tab_view_set_selected_page(self, page))
TAB_PAGE_METHOD(closePage, adw_tab_view_close_page(self, page))
TAB_PAGE_METHOD(closeOtherPages, adw_tab_view_close_other_pages(self, page))
TAB_PAGE_METHOD(closePagesBefore, adw_tab_view_close_pages_before(self, page))
TAB_PAGE_METHOD(closePagesAfter, adw_tab_view_close_pages_after(self, page))
TAB_PAGE_METHOD(reorderBackward, RETURN_BOOL(adw_tab_view_reorder_backward(self, page)))
TAB_PAGE_METHOD(reorderForward, RETURN_BOOL(adw_tab_view_reorder_forward(self, page)))
TAB_PAGE_METHOD(reorderFirst, RETURN_BOOL(adw_tab_view_reorder_first(self, page)))
TAB_PAGE_METHOD(reorderLast, RETURN_BOOL(adw_tab_view_reorder_last(self, page)))

PHP_METHOD(Adw_TabView, setPagePinned)
{
	zval *value;
	bool pinned;
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(value, tab_page_ce)
		Z_PARAM_BOOL(pinned)
	ZEND_PARSE_PARAMETERS_END();
	TAB_FETCH_PAGE();
	adw_tab_view_set_page_pinned(self, page, pinned);
}

PHP_METHOD(Adw_TabView, reorderPage)
{
	zval *value;
	zend_long position;
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(value, tab_page_ce)
		Z_PARAM_LONG(position)
	ZEND_PARSE_PARAMETERS_END();
	TAB_FETCH_PAGE();
	if (position < 0 || position >= adw_tab_view_get_n_pages(self) ||
			(position < adw_tab_view_get_n_pinned_pages(self)) != adw_tab_page_get_pinned(page)) {
		zend_argument_value_error(2, "must be a valid position in the same pinned or unpinned group");
		RETURN_THROWS();
	}
	RETURN_BOOL(adw_tab_view_reorder_page(self, page, position));
}

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_tab_view_shortcuts, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, shortcuts, IS_LONG, 0)
ZEND_END_ARG_INFO()

static void tab_view_change_shortcuts(INTERNAL_FUNCTION_PARAMETERS, int operation)
{
	zend_long shortcuts;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(shortcuts)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwTabView, self);
	if (shortcuts < 0 || (shortcuts & ~ADW_TAB_VIEW_SHORTCUT_ALL_SHORTCUTS)) {
		zend_argument_value_error(1, "contains unsupported shortcut flags");
		RETURN_THROWS();
	}
	if (operation == 0) adw_tab_view_set_shortcuts(self, shortcuts);
	else if (operation == 1) adw_tab_view_add_shortcuts(self, shortcuts);
	else adw_tab_view_remove_shortcuts(self, shortcuts);
}

PHP_METHOD(Adw_TabView, setShortcuts) { tab_view_change_shortcuts(INTERNAL_FUNCTION_PARAM_PASSTHRU, 0); }
PHP_METHOD(Adw_TabView, addShortcuts) { tab_view_change_shortcuts(INTERNAL_FUNCTION_PARAM_PASSTHRU, 1); }
PHP_METHOD(Adw_TabView, removeShortcuts) { tab_view_change_shortcuts(INTERNAL_FUNCTION_PARAM_PASSTHRU, 2); }
GTK4_METHOD_GET_LONG(Adw_TabView, getShortcuts, AdwTabView, adw_tab_view_get_shortcuts)

GTK4_METHOD_GET_LONG(Adw_TabView, getNPages, AdwTabView, adw_tab_view_get_n_pages)
GTK4_METHOD_GET_LONG(Adw_TabView, getNPinnedPages, AdwTabView, adw_tab_view_get_n_pinned_pages)
GTK4_METHOD_GET_BOOL(Adw_TabView, getIsTransferringPage, AdwTabView, adw_tab_view_get_is_transferring_page)
GTK4_METHOD_GET_OBJECT(Adw_TabView, getSelectedPage, AdwTabView, adw_tab_view_get_selected_page)
GTK4_METHOD_GET_BOOL(Adw_TabView, selectPreviousPage, AdwTabView, adw_tab_view_select_previous_page)
GTK4_METHOD_GET_BOOL(Adw_TabView, selectNextPage, AdwTabView, adw_tab_view_select_next_page)
GTK4_METHOD_VOID(Adw_TabView, invalidateThumbnails, AdwTabView, adw_tab_view_invalidate_thumbnails)

static const zend_function_entry adw_tab_view_methods[] = {
	PHP_ME(Adw_TabView, append, arginfo_tab_view_append, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabView, prepend, arginfo_tab_view_append, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabView, appendPinned, arginfo_tab_view_append, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabView, prependPinned, arginfo_tab_view_append, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabView, insert, arginfo_tab_view_insert, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabView, insertPinned, arginfo_tab_view_insert, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabView, getPage, arginfo_tab_view_get_page, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabView, getNthPage, arginfo_tab_view_get_nth_page, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabView, setPagePinned, arginfo_tab_view_set_page_pinned, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabView, reorderPage, arginfo_tab_view_reorder_page, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabView, getPagePosition, arginfo_tab_view_get_page_position, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabView, setSelectedPage, arginfo_tab_view_set_selected_page, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabView, closePage, arginfo_tab_view_set_selected_page, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabView, closeOtherPages, arginfo_tab_view_set_selected_page, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabView, closePagesBefore, arginfo_tab_view_set_selected_page, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabView, closePagesAfter, arginfo_tab_view_set_selected_page, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabView, reorderBackward, arginfo_tab_view_reorder_backward, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabView, reorderForward, arginfo_tab_view_reorder_backward, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabView, reorderFirst, arginfo_tab_view_reorder_backward, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabView, reorderLast, arginfo_tab_view_reorder_backward, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabView, getNPages, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabView, getNPinnedPages, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabView, getIsTransferringPage, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabView, getSelectedPage, arginfo_tab_page_get_parent, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabView, selectPreviousPage, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabView, selectNextPage, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabView, setShortcuts, arginfo_tab_view_shortcuts, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabView, addShortcuts, arginfo_tab_view_shortcuts, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabView, removeShortcuts, arginfo_tab_view_shortcuts, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabView, getShortcuts, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabView, invalidateThumbnails, arginfo_gtk4_void, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

#define TAB_WIDGET_SETTER(cls, method, type, getter, setter) \
	PHP_METHOD(cls, method) \
	{ \
		zval *value; \
		ZEND_PARSE_PARAMETERS_START(1, 1) \
			Z_PARAM_OBJECT_OF_CLASS_OR_NULL(value, gtk4_widget_ce) \
		ZEND_PARSE_PARAMETERS_END(); \
		GTK4_FETCH(type, self); \
		GtkWidget *child = NULL; \
		if (value) { \
			GTK4_FETCH_ARG(GtkWidget, widget, value); \
			if (widget == getter(self)) { \
				return; \
			} \
			if (!tab_child_valid(GTK_WIDGET(self), widget)) { \
				RETURN_THROWS(); \
			} \
			child = widget; \
		} \
		setter(self, child); \
	}

/* Adw\TabBar */

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_tab_bar_get_view, 0, 0, Adw\\TabView, 1)
ZEND_END_ARG_INFO()

GTK4_METHOD_GET_OBJECT(Adw_TabBar, getView, AdwTabBar, adw_tab_bar_get_view)
ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_tab_bar_set_view, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, view, Adw\\TabView, 1)
ZEND_END_ARG_INFO()

GTK4_METHOD_SET_NULLABLE_OBJECT(Adw_TabBar, setView, AdwTabBar, adw_tab_bar_set_view, tab_view_ce, AdwTabView)
GTK4_METHOD_GET_BOOL(Adw_TabBar, getAutohide, AdwTabBar, adw_tab_bar_get_autohide)
GTK4_METHOD_SET_BOOL(Adw_TabBar, setAutohide, AdwTabBar, adw_tab_bar_set_autohide)
GTK4_METHOD_GET_BOOL(Adw_TabBar, getTabsRevealed, AdwTabBar, adw_tab_bar_get_tabs_revealed)
GTK4_METHOD_GET_BOOL(Adw_TabBar, getExpandTabs, AdwTabBar, adw_tab_bar_get_expand_tabs)
GTK4_METHOD_SET_BOOL(Adw_TabBar, setExpandTabs, AdwTabBar, adw_tab_bar_set_expand_tabs)
GTK4_METHOD_GET_BOOL(Adw_TabBar, getInverted, AdwTabBar, adw_tab_bar_get_inverted)
GTK4_METHOD_SET_BOOL(Adw_TabBar, setInverted, AdwTabBar, adw_tab_bar_set_inverted)
GTK4_METHOD_GET_BOOL(Adw_TabBar, getIsOverflowing, AdwTabBar, adw_tab_bar_get_is_overflowing)
GTK4_METHOD_GET_OBJECT(Adw_TabBar, getStartActionWidget, AdwTabBar, adw_tab_bar_get_start_action_widget)
TAB_WIDGET_SETTER(Adw_TabBar, setStartActionWidget, AdwTabBar,
	adw_tab_bar_get_start_action_widget, adw_tab_bar_set_start_action_widget)
GTK4_METHOD_GET_OBJECT(Adw_TabBar, getEndActionWidget, AdwTabBar, adw_tab_bar_get_end_action_widget)
TAB_WIDGET_SETTER(Adw_TabBar, setEndActionWidget, AdwTabBar,
	adw_tab_bar_get_end_action_widget, adw_tab_bar_set_end_action_widget)

static const zend_function_entry adw_tab_bar_methods[] = {
	PHP_ME(Adw_TabBar, getView, arginfo_tab_bar_get_view, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabBar, setView, arginfo_tab_bar_set_view, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabBar, getAutohide, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabBar, setAutohide, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabBar, getTabsRevealed, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabBar, getExpandTabs, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabBar, setExpandTabs, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabBar, getInverted, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabBar, setInverted, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabBar, getIsOverflowing, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabBar, getStartActionWidget, arginfo_gtk4_get_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabBar, setStartActionWidget, arginfo_gtk4_set_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabBar, getEndActionWidget, arginfo_gtk4_get_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabBar, setEndActionWidget, arginfo_gtk4_set_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Adw\TabButton */

GTK4_METHOD_GET_OBJECT(Adw_TabButton, getView, AdwTabButton, adw_tab_button_get_view)
GTK4_METHOD_SET_NULLABLE_OBJECT(Adw_TabButton, setView, AdwTabButton, adw_tab_button_set_view, tab_view_ce, AdwTabView)

static const zend_function_entry adw_tab_button_methods[] = {
	PHP_ME(Adw_TabButton, getView, arginfo_tab_bar_get_view, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabButton, setView, arginfo_tab_bar_set_view, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Adw\TabOverview */

GTK4_METHOD_GET_OBJECT(Adw_TabOverview, getView, AdwTabOverview, adw_tab_overview_get_view)
GTK4_METHOD_SET_NULLABLE_OBJECT(Adw_TabOverview, setView, AdwTabOverview, adw_tab_overview_set_view, tab_view_ce, AdwTabView)
GTK4_METHOD_GET_OBJECT(Adw_TabOverview, getChild, AdwTabOverview, adw_tab_overview_get_child)
TAB_WIDGET_SETTER(Adw_TabOverview, setChild, AdwTabOverview,
	adw_tab_overview_get_child, adw_tab_overview_set_child)
GTK4_METHOD_GET_BOOL(Adw_TabOverview, getOpen, AdwTabOverview, adw_tab_overview_get_open)
PHP_METHOD(Adw_TabOverview, setOpen)
{
	bool open;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_BOOL(open)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwTabOverview, self);
	if (open && (!adw_tab_overview_get_view(self) || !adw_tab_overview_get_child(self))) {
		zend_throw_error(NULL, "Set a view and child before opening the tab overview");
		RETURN_THROWS();
	}
	adw_tab_overview_set_open(self, open);
}

GTK4_METHOD_GET_BOOL(Adw_TabOverview, getInverted, AdwTabOverview, adw_tab_overview_get_inverted)
GTK4_METHOD_SET_BOOL(Adw_TabOverview, setInverted, AdwTabOverview, adw_tab_overview_set_inverted)
GTK4_METHOD_GET_BOOL(Adw_TabOverview, getEnableSearch, AdwTabOverview, adw_tab_overview_get_enable_search)
GTK4_METHOD_SET_BOOL(Adw_TabOverview, setEnableSearch, AdwTabOverview, adw_tab_overview_set_enable_search)
GTK4_METHOD_GET_BOOL(Adw_TabOverview, getSearchActive, AdwTabOverview, adw_tab_overview_get_search_active)
GTK4_METHOD_GET_BOOL(Adw_TabOverview, getEnableNewTab, AdwTabOverview, adw_tab_overview_get_enable_new_tab)
GTK4_METHOD_SET_BOOL(Adw_TabOverview, setEnableNewTab, AdwTabOverview, adw_tab_overview_set_enable_new_tab)
GTK4_METHOD_GET_BOOL(Adw_TabOverview, getShowStartTitleButtons, AdwTabOverview, adw_tab_overview_get_show_start_title_buttons)
GTK4_METHOD_SET_BOOL(Adw_TabOverview, setShowStartTitleButtons, AdwTabOverview, adw_tab_overview_set_show_start_title_buttons)
GTK4_METHOD_GET_BOOL(Adw_TabOverview, getShowEndTitleButtons, AdwTabOverview, adw_tab_overview_get_show_end_title_buttons)
GTK4_METHOD_SET_BOOL(Adw_TabOverview, setShowEndTitleButtons, AdwTabOverview, adw_tab_overview_set_show_end_title_buttons)

static const zend_function_entry adw_tab_overview_methods[] = {
	PHP_ME(Adw_TabOverview, getView, arginfo_tab_bar_get_view, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabOverview, setView, arginfo_tab_bar_set_view, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabOverview, getChild, arginfo_gtk4_get_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabOverview, setChild, arginfo_gtk4_set_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabOverview, getOpen, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabOverview, setOpen, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabOverview, getInverted, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabOverview, setInverted, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabOverview, getEnableSearch, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabOverview, setEnableSearch, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabOverview, getSearchActive, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabOverview, getEnableNewTab, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabOverview, setEnableNewTab, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabOverview, getShowStartTitleButtons, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabOverview, setShowStartTitleButtons, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabOverview, getShowEndTitleButtons, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_TabOverview, setShowEndTitleButtons, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

void php_gtk4_tabs_minit(void)
{
	tab_page_ce = php_gtk4_register_class("Adw\\TabPage", gtk4_object_ce,
		ADW_TYPE_TAB_PAGE, adw_tab_page_methods);
	tab_view_ce = php_gtk4_register_class("Adw\\TabView", gtk4_widget_ce,
		ADW_TYPE_TAB_VIEW, adw_tab_view_methods);
	php_gtk4_register_class("Adw\\TabBar", gtk4_widget_ce,
		ADW_TYPE_TAB_BAR, adw_tab_bar_methods);
	php_gtk4_register_class("Adw\\TabButton", gtk4_widget_ce,
		ADW_TYPE_TAB_BUTTON, adw_tab_button_methods);
	php_gtk4_register_class("Adw\\TabOverview", gtk4_widget_ce,
		ADW_TYPE_TAB_OVERVIEW, adw_tab_overview_methods);
	tab_page_ce->ce_flags |= ZEND_ACC_FINAL;
}
