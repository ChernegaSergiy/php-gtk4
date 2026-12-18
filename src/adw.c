/*
 * php-gtk4: GTK 4 and libadwaita bindings for PHP
 *
 * Copyright (c) 2026 Serhii Cherneha
 * Licensed under the CSSM-ULv2. See LICENSE for details.
 *
 * libadwaita classes in the Adw namespace.
 */

#include "../php_gtk4.h"
#include "arginfo.h"

static zend_class_entry *adw_entry_row_ce;
static zend_class_entry *adw_toast_ce;
static zend_class_entry *adw_preferences_page_ce;
static zend_class_entry *adw_preferences_group_ce;

/* Adw\Application */

GTK4_METHOD_GET_OBJECT(Adw_Application, getStyleManager, AdwApplication, adw_application_get_style_manager)

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_adw_get_style_manager, 0, 0, Adw\\StyleManager, 0)
ZEND_END_ARG_INFO()

static const zend_function_entry adw_application_methods[] = {
	PHP_ME(Adw_Application, getStyleManager, arginfo_adw_get_style_manager, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Adw\Window and Adw\ApplicationWindow */

GTK4_METHOD_SET_NULLABLE_WIDGET(Adw_Window, setContent, AdwWindow, adw_window_set_content)

static const zend_function_entry adw_window_methods[] = {
	PHP_ME(Adw_Window, setContent, arginfo_gtk4_set_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

GTK4_METHOD_SET_NULLABLE_WIDGET(Adw_ApplicationWindow, setContent, AdwApplicationWindow,
	adw_application_window_set_content)

static const zend_function_entry adw_application_window_methods[] = {
	PHP_ME(Adw_ApplicationWindow, setContent, arginfo_gtk4_set_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Adw\HeaderBar */

GTK4_METHOD_SET_WIDGET(Adw_HeaderBar, packStart, AdwHeaderBar, adw_header_bar_pack_start)
GTK4_METHOD_SET_WIDGET(Adw_HeaderBar, packEnd, AdwHeaderBar, adw_header_bar_pack_end)
GTK4_METHOD_SET_NULLABLE_WIDGET(Adw_HeaderBar, setTitleWidget, AdwHeaderBar, adw_header_bar_set_title_widget)
GTK4_METHOD_SET_BOOL(Adw_HeaderBar, setShowEndTitleButtons, AdwHeaderBar,
	adw_header_bar_set_show_end_title_buttons)

static const zend_function_entry adw_header_bar_methods[] = {
	PHP_ME(Adw_HeaderBar, packStart, arginfo_gtk4_set_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_HeaderBar, packEnd, arginfo_gtk4_set_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_HeaderBar, setTitleWidget, arginfo_gtk4_set_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_HeaderBar, setShowEndTitleButtons, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Adw\ToolbarView */

GTK4_METHOD_SET_WIDGET(Adw_ToolbarView, addTopBar, AdwToolbarView, adw_toolbar_view_add_top_bar)
GTK4_METHOD_SET_WIDGET(Adw_ToolbarView, addBottomBar, AdwToolbarView, adw_toolbar_view_add_bottom_bar)
GTK4_METHOD_SET_NULLABLE_WIDGET(Adw_ToolbarView, setContent, AdwToolbarView, adw_toolbar_view_set_content)
GTK4_METHOD_SET_LONG(Adw_ToolbarView, setTopBarStyle, AdwToolbarView, adw_toolbar_view_set_top_bar_style)

static const zend_function_entry adw_toolbar_view_methods[] = {
	PHP_ME(Adw_ToolbarView, addTopBar, arginfo_gtk4_set_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ToolbarView, addBottomBar, arginfo_gtk4_set_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ToolbarView, setContent, arginfo_gtk4_set_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ToolbarView, setTopBarStyle, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Adw\StatusPage */

GTK4_METHOD_SET_STRING(Adw_StatusPage, setTitle, AdwStatusPage, adw_status_page_set_title)
GTK4_METHOD_SET_NULLABLE_STRING(Adw_StatusPage, setDescription, AdwStatusPage, adw_status_page_set_description)
GTK4_METHOD_SET_NULLABLE_STRING(Adw_StatusPage, setIconName, AdwStatusPage, adw_status_page_set_icon_name)
GTK4_METHOD_SET_NULLABLE_WIDGET(Adw_StatusPage, setChild, AdwStatusPage, adw_status_page_set_child)

static const zend_function_entry adw_status_page_methods[] = {
	PHP_ME(Adw_StatusPage, setTitle, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_StatusPage, setDescription, arginfo_gtk4_set_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_StatusPage, setIconName, arginfo_gtk4_set_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_StatusPage, setChild, arginfo_gtk4_set_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Adw\Clamp */

GTK4_METHOD_SET_NULLABLE_WIDGET(Adw_Clamp, setChild, AdwClamp, adw_clamp_set_child)
GTK4_METHOD_SET_LONG(Adw_Clamp, setMaximumSize, AdwClamp, adw_clamp_set_maximum_size)

static const zend_function_entry adw_clamp_methods[] = {
	PHP_ME(Adw_Clamp, setChild, arginfo_gtk4_set_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Clamp, setMaximumSize, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Adw\Toast */

PHP_METHOD(Adw_Toast, __construct)
{
	zend_string *title;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(title)
	ZEND_PARSE_PARAMETERS_END();

	php_gtk4_construct(ZEND_THIS, "title", ZSTR_VAL(title), NULL);
}

GTK4_METHOD_SET_STRING(Adw_Toast, setTitle, AdwToast, adw_toast_set_title)
GTK4_METHOD_GET_STRING(Adw_Toast, getTitle, AdwToast, adw_toast_get_title)
GTK4_METHOD_SET_LONG(Adw_Toast, setTimeout, AdwToast, adw_toast_set_timeout)
GTK4_METHOD_SET_NULLABLE_STRING(Adw_Toast, setButtonLabel, AdwToast, adw_toast_set_button_label)
GTK4_METHOD_VOID(Adw_Toast, dismiss, AdwToast, adw_toast_dismiss)

ZEND_BEGIN_ARG_INFO_EX(arginfo_adw_toast___construct, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, title, IS_STRING, 0)
ZEND_END_ARG_INFO()

static const zend_function_entry adw_toast_methods[] = {
	PHP_ME(Adw_Toast, __construct, arginfo_adw_toast___construct, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Toast, setTitle, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Toast, getTitle, arginfo_gtk4_get_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Toast, setTimeout, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Toast, setButtonLabel, arginfo_gtk4_set_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Toast, dismiss, arginfo_gtk4_void, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Adw\ToastOverlay */

/* The overlay takes ownership of the toast, and the PHP wrapper keeps its own. */
static void php_gtk4_toast_overlay_add_toast(AdwToastOverlay *overlay, AdwToast *toast)
{
	adw_toast_overlay_add_toast(overlay, g_object_ref(toast));
}

GTK4_METHOD_SET_NULLABLE_WIDGET(Adw_ToastOverlay, setChild, AdwToastOverlay, adw_toast_overlay_set_child)
GTK4_METHOD_SET_OBJECT(Adw_ToastOverlay, addToast, AdwToastOverlay, php_gtk4_toast_overlay_add_toast,
	adw_toast_ce, AdwToast)

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_toast_overlay_add_toast, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, toast, Adw\\Toast, 0)
ZEND_END_ARG_INFO()

static const zend_function_entry adw_toast_overlay_methods[] = {
	PHP_ME(Adw_ToastOverlay, setChild, arginfo_gtk4_set_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ToastOverlay, addToast, arginfo_adw_toast_overlay_add_toast, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Adw\PreferencesPage */

GTK4_METHOD_SET_OBJECT(Adw_PreferencesPage, add, AdwPreferencesPage, adw_preferences_page_add,
	adw_preferences_group_ce, AdwPreferencesGroup)
GTK4_METHOD_SET_STRING(Adw_PreferencesPage, setTitle, AdwPreferencesPage, adw_preferences_page_set_title)
GTK4_METHOD_SET_NULLABLE_STRING(Adw_PreferencesPage, setIconName, AdwPreferencesPage,
	adw_preferences_page_set_icon_name)

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_preferences_page_add, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, group, Adw\\PreferencesGroup, 0)
ZEND_END_ARG_INFO()

static const zend_function_entry adw_preferences_page_methods[] = {
	PHP_ME(Adw_PreferencesPage, add, arginfo_adw_preferences_page_add, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_PreferencesPage, setTitle, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_PreferencesPage, setIconName, arginfo_gtk4_set_nullable_string, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Adw\PreferencesGroup */

GTK4_METHOD_SET_WIDGET(Adw_PreferencesGroup, add, AdwPreferencesGroup, adw_preferences_group_add)
GTK4_METHOD_SET_WIDGET(Adw_PreferencesGroup, remove, AdwPreferencesGroup, adw_preferences_group_remove)
GTK4_METHOD_SET_STRING(Adw_PreferencesGroup, setTitle, AdwPreferencesGroup, adw_preferences_group_set_title)
GTK4_METHOD_SET_NULLABLE_STRING(Adw_PreferencesGroup, setDescription, AdwPreferencesGroup,
	adw_preferences_group_set_description)
GTK4_METHOD_SET_NULLABLE_WIDGET(Adw_PreferencesGroup, setHeaderSuffix, AdwPreferencesGroup,
	adw_preferences_group_set_header_suffix)

static const zend_function_entry adw_preferences_group_methods[] = {
	PHP_ME(Adw_PreferencesGroup, add, arginfo_gtk4_set_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_PreferencesGroup, remove, arginfo_gtk4_set_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_PreferencesGroup, setTitle, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_PreferencesGroup, setDescription, arginfo_gtk4_set_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_PreferencesGroup, setHeaderSuffix, arginfo_gtk4_set_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Adw\PreferencesRow */

GTK4_METHOD_SET_STRING(Adw_PreferencesRow, setTitle, AdwPreferencesRow, adw_preferences_row_set_title)
GTK4_METHOD_GET_STRING(Adw_PreferencesRow, getTitle, AdwPreferencesRow, adw_preferences_row_get_title)

static const zend_function_entry adw_preferences_row_methods[] = {
	PHP_ME(Adw_PreferencesRow, setTitle, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_PreferencesRow, getTitle, arginfo_gtk4_get_string, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Adw\ActionRow */

GTK4_METHOD_SET_NULLABLE_STRING(Adw_ActionRow, setSubtitle, AdwActionRow, adw_action_row_set_subtitle)
GTK4_METHOD_SET_WIDGET(Adw_ActionRow, addPrefix, AdwActionRow, adw_action_row_add_prefix)
GTK4_METHOD_SET_WIDGET(Adw_ActionRow, addSuffix, AdwActionRow, adw_action_row_add_suffix)
GTK4_METHOD_SET_NULLABLE_WIDGET(Adw_ActionRow, setActivatableWidget, AdwActionRow,
	adw_action_row_set_activatable_widget)

static const zend_function_entry adw_action_row_methods[] = {
	PHP_ME(Adw_ActionRow, setSubtitle, arginfo_gtk4_set_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ActionRow, addPrefix, arginfo_gtk4_set_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ActionRow, addSuffix, arginfo_gtk4_set_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ActionRow, setActivatableWidget, arginfo_gtk4_set_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Adw\SwitchRow */

GTK4_METHOD_SET_BOOL(Adw_SwitchRow, setActive, AdwSwitchRow, adw_switch_row_set_active)
GTK4_METHOD_GET_BOOL(Adw_SwitchRow, getActive, AdwSwitchRow, adw_switch_row_get_active)

static const zend_function_entry adw_switch_row_methods[] = {
	PHP_ME(Adw_SwitchRow, setActive, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SwitchRow, getActive, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Adw\EntryRow */

GTK4_METHOD_GET_STRING(Adw_EntryRow, getText, GtkWidget, php_gtk4_editable_get_text)
GTK4_METHOD_SET_STRING(Adw_EntryRow, setText, GtkWidget, php_gtk4_editable_set_text)
GTK4_METHOD_SET_BOOL(Adw_EntryRow, setShowApplyButton, AdwEntryRow, adw_entry_row_set_show_apply_button)

static const zend_function_entry adw_entry_row_methods[] = {
	PHP_ME(Adw_EntryRow, getText, arginfo_gtk4_get_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_EntryRow, setText, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_EntryRow, setShowApplyButton, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Adw\StyleManager */

PHP_METHOD(Adw_StyleManager, __construct)
{
	ZEND_PARSE_PARAMETERS_NONE();
	zend_throw_error(NULL, "Use Adw\\StyleManager::getDefault() instead");
}

PHP_METHOD(Adw_StyleManager, getDefault)
{
	ZEND_PARSE_PARAMETERS_NONE();
	php_gtk4_object_wrap(return_value, G_OBJECT(adw_style_manager_get_default()));
}

GTK4_METHOD_SET_LONG(Adw_StyleManager, setColorScheme, AdwStyleManager, adw_style_manager_set_color_scheme)
GTK4_METHOD_GET_LONG(Adw_StyleManager, getColorScheme, AdwStyleManager, adw_style_manager_get_color_scheme)
GTK4_METHOD_GET_BOOL(Adw_StyleManager, isDark, AdwStyleManager, adw_style_manager_get_dark)

ZEND_BEGIN_ARG_INFO_EX(arginfo_adw_style_manager___construct, 0, 0, 0)
ZEND_END_ARG_INFO()

static const zend_function_entry adw_style_manager_methods[] = {
	PHP_ME(Adw_StyleManager, __construct, arginfo_adw_style_manager___construct, ZEND_ACC_PRIVATE)
	PHP_ME(Adw_StyleManager, getDefault, arginfo_adw_get_style_manager, ZEND_ACC_PUBLIC | ZEND_ACC_STATIC)
	PHP_ME(Adw_StyleManager, setColorScheme, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_StyleManager, getColorScheme, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_StyleManager, isDark, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Adw\NavigationPage */

static zend_class_entry *adw_navigation_page_ce;

GTK4_METHOD_SET_NULLABLE_WIDGET(Adw_NavigationPage, setChild, AdwNavigationPage, adw_navigation_page_set_child)
GTK4_METHOD_GET_OBJECT(Adw_NavigationPage, getChild, AdwNavigationPage, adw_navigation_page_get_child)
GTK4_METHOD_SET_STRING(Adw_NavigationPage, setTitle, AdwNavigationPage, adw_navigation_page_set_title)
GTK4_METHOD_GET_STRING(Adw_NavigationPage, getTitle, AdwNavigationPage, adw_navigation_page_get_title)
GTK4_METHOD_SET_NULLABLE_STRING(Adw_NavigationPage, setTag, AdwNavigationPage, adw_navigation_page_set_tag)
GTK4_METHOD_GET_NULLABLE_STRING(Adw_NavigationPage, getTag, AdwNavigationPage, adw_navigation_page_get_tag)
GTK4_METHOD_SET_BOOL(Adw_NavigationPage, setCanPop, AdwNavigationPage, adw_navigation_page_set_can_pop)
GTK4_METHOD_GET_BOOL(Adw_NavigationPage, getCanPop, AdwNavigationPage, adw_navigation_page_get_can_pop)

static const zend_function_entry adw_navigation_page_methods[] = {
	PHP_ME(Adw_NavigationPage, setChild, arginfo_gtk4_set_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_NavigationPage, getChild, arginfo_gtk4_get_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_NavigationPage, setTitle, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_NavigationPage, getTitle, arginfo_gtk4_get_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_NavigationPage, setTag, arginfo_gtk4_set_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_NavigationPage, getTag, arginfo_gtk4_get_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_NavigationPage, setCanPop, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_NavigationPage, getCanPop, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Adw\NavigationView */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_navigation_view_add, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, value, Adw\\NavigationPage, 0)
ZEND_END_ARG_INFO()
GTK4_METHOD_SET_OBJECT(Adw_NavigationView, add, AdwNavigationView, adw_navigation_view_add, adw_navigation_page_ce, AdwNavigationPage)
ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_navigation_view_remove, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, value, Adw\\NavigationPage, 0)
ZEND_END_ARG_INFO()
GTK4_METHOD_SET_OBJECT(Adw_NavigationView, remove, AdwNavigationView, adw_navigation_view_remove, adw_navigation_page_ce, AdwNavigationPage)
ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_navigation_view_push, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, value, Adw\\NavigationPage, 0)
ZEND_END_ARG_INFO()
GTK4_METHOD_SET_OBJECT(Adw_NavigationView, push, AdwNavigationView, adw_navigation_view_push, adw_navigation_page_ce, AdwNavigationPage)
GTK4_METHOD_SET_STRING(Adw_NavigationView, pushByTag, AdwNavigationView, adw_navigation_view_push_by_tag)
GTK4_METHOD_GET_BOOL(Adw_NavigationView, pop, AdwNavigationView, adw_navigation_view_pop)
ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_adw_navigation_view_get_visible_page, 0, 0, Adw\\NavigationPage, 1)
ZEND_END_ARG_INFO()
GTK4_METHOD_GET_OBJECT(Adw_NavigationView, getVisiblePage, AdwNavigationView, adw_navigation_view_get_visible_page)
GTK4_METHOD_SET_BOOL(Adw_NavigationView, setAnimateTransitions, AdwNavigationView, adw_navigation_view_set_animate_transitions)

GTK4_METHOD_GET_BOOL(Adw_NavigationView, getAnimateTransitions, AdwNavigationView, adw_navigation_view_get_animate_transitions)
GTK4_METHOD_GET_BOOL(Adw_NavigationView, getPopOnEscape, AdwNavigationView, adw_navigation_view_get_pop_on_escape)
GTK4_METHOD_SET_BOOL(Adw_NavigationView, setPopOnEscape, AdwNavigationView, adw_navigation_view_set_pop_on_escape)

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_adw_navigation_view_find_page, 0, 1, Adw\\NavigationPage, 1)
	ZEND_ARG_TYPE_INFO(0, tag, IS_STRING, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_NavigationView, findPage)
{
	zend_string *tag;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(tag)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwNavigationView, self);
	php_gtk4_object_wrap(return_value, G_OBJECT(adw_navigation_view_find_page(self, ZSTR_VAL(tag))));
}


ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_adw_navigation_view_get_previous_page, 0, 1, Adw\\NavigationPage, 1)
	ZEND_ARG_OBJ_INFO(0, page, Adw\\NavigationPage, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_NavigationView, getPreviousPage)
{
	zval *zpage;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(zpage, adw_navigation_page_ce)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwNavigationView, self);
	GTK4_FETCH_ARG(AdwNavigationPage, page, zpage);
	php_gtk4_object_wrap(return_value, G_OBJECT(adw_navigation_view_get_previous_page(self, page)));
}


ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_navigation_view_pop_to_page, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, page, Adw\\NavigationPage, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_NavigationView, popToPage)
{
	zval *zpage;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(zpage, adw_navigation_page_ce)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwNavigationView, self);
	GTK4_FETCH_ARG(AdwNavigationPage, page, zpage);
	RETURN_BOOL(adw_navigation_view_pop_to_page(self, page));
}


ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_navigation_view_pop_to_tag, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, tag, IS_STRING, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_NavigationView, popToTag)
{
	zend_string *tag;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(tag)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwNavigationView, self);
	RETURN_BOOL(adw_navigation_view_pop_to_tag(self, ZSTR_VAL(tag)));
}


ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_navigation_view_get_navigation_stack, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_NavigationView, getNavigationStack)
{
	ZEND_PARSE_PARAMETERS_NONE();
	GTK4_FETCH(AdwNavigationView, self);
	GListModel *model = adw_navigation_view_get_navigation_stack(self);
	guint count = g_list_model_get_n_items(model);
	array_init_size(return_value, count);
	for (guint i = 0; i < count; i++) {
		GObject *page = g_list_model_get_item(model, i);
		zval item;
		php_gtk4_object_wrap(&item, page);
		add_next_index_zval(return_value, &item);
		g_object_unref(page);
	}
	g_object_unref(model);
}


static void php_adw_replace_stack(INTERNAL_FUNCTION_PARAMETERS, bool by_tag)
{
	HashTable *pages;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ARRAY_HT(pages)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwNavigationView, self);
	uint32_t count = zend_hash_num_elements(pages);
	if (count > G_MAXINT) {
		zend_argument_value_error(1, "contains too many pages");
		RETURN_THROWS();
	}
	AdwNavigationPage **list = safe_emalloc(count, sizeof(*list), 0);
	GHashTable *seen = g_hash_table_new(g_direct_hash, g_direct_equal);
	zval *item;
	int i = 0;
	ZEND_HASH_FOREACH_VAL(pages, item) {
		ZVAL_DEREF(item);
		AdwNavigationPage *page;
		if (by_tag) {
			if (Z_TYPE_P(item) != IS_STRING) {
				zend_argument_type_error(1, "must contain only strings");
				goto cleanup;
			}
			page = adw_navigation_view_find_page(self, Z_STRVAL_P(item));
			if (!page) {
				zend_argument_value_error(1, "contains an unknown page tag");
				goto cleanup;
			}
		} else {
			if (Z_TYPE_P(item) != IS_OBJECT || !instanceof_function(Z_OBJCE_P(item), adw_navigation_page_ce)) {
				zend_argument_type_error(1, "must contain only Adw\\NavigationPage objects");
				goto cleanup;
			}
			page = (AdwNavigationPage *) php_gtk4_fetch(item);
			if (!page) {
				goto cleanup;
			}
		}
		GtkWidget *parent = gtk_widget_get_parent(GTK_WIDGET(page));
		if ((parent && parent != GTK_WIDGET(self)) || !g_hash_table_add(seen, page)) {
			zend_argument_value_error(1, "contains a duplicate page or a page from another view");
			goto cleanup;
		}
		list[i++] = page;
	} ZEND_HASH_FOREACH_END();
	adw_navigation_view_replace(self, list, i);
cleanup:
	g_hash_table_unref(seen);
	efree(list);
}

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_navigation_view_replace, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, pages, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_NavigationView, replace)
{
	php_adw_replace_stack(INTERNAL_FUNCTION_PARAM_PASSTHRU, false);
}

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_navigation_view_replace_with_tags, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, tags, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_NavigationView, replaceWithTags)
{
	php_adw_replace_stack(INTERNAL_FUNCTION_PARAM_PASSTHRU, true);
}

static const zend_function_entry adw_navigation_view_methods[] = {
	PHP_ME(Adw_NavigationView, replaceWithTags, arginfo_adw_navigation_view_replace_with_tags, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_NavigationView, replace, arginfo_adw_navigation_view_replace, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_NavigationView, getNavigationStack, arginfo_adw_navigation_view_get_navigation_stack, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_NavigationView, popToTag, arginfo_adw_navigation_view_pop_to_tag, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_NavigationView, popToPage, arginfo_adw_navigation_view_pop_to_page, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_NavigationView, getPreviousPage, arginfo_adw_navigation_view_get_previous_page, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_NavigationView, findPage, arginfo_adw_navigation_view_find_page, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_NavigationView, getAnimateTransitions, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_NavigationView, getPopOnEscape, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_NavigationView, setPopOnEscape, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_NavigationView, add, arginfo_adw_navigation_view_add, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_NavigationView, remove, arginfo_adw_navigation_view_remove, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_NavigationView, push, arginfo_adw_navigation_view_push, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_NavigationView, pushByTag, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_NavigationView, pop, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_NavigationView, getVisiblePage, arginfo_adw_navigation_view_get_visible_page, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_NavigationView, setAnimateTransitions, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Adw\NavigationSplitView */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_navigation_split_view_set_sidebar, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, value, Adw\\NavigationPage, 1)
ZEND_END_ARG_INFO()
GTK4_METHOD_SET_NULLABLE_OBJECT(Adw_NavigationSplitView, setSidebar, AdwNavigationSplitView, adw_navigation_split_view_set_sidebar, adw_navigation_page_ce, AdwNavigationPage)
ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_navigation_split_view_set_content, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, value, Adw\\NavigationPage, 1)
ZEND_END_ARG_INFO()
GTK4_METHOD_SET_NULLABLE_OBJECT(Adw_NavigationSplitView, setContent, AdwNavigationSplitView, adw_navigation_split_view_set_content, adw_navigation_page_ce, AdwNavigationPage)
GTK4_METHOD_SET_BOOL(Adw_NavigationSplitView, setCollapsed, AdwNavigationSplitView, adw_navigation_split_view_set_collapsed)
GTK4_METHOD_GET_BOOL(Adw_NavigationSplitView, getCollapsed, AdwNavigationSplitView, adw_navigation_split_view_get_collapsed)
GTK4_METHOD_SET_BOOL(Adw_NavigationSplitView, setShowContent, AdwNavigationSplitView, adw_navigation_split_view_set_show_content)
GTK4_METHOD_GET_BOOL(Adw_NavigationSplitView, getShowContent, AdwNavigationSplitView, adw_navigation_split_view_get_show_content)

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_adw_navigation_split_view_get_sidebar, 0, 0, Adw\\NavigationPage, 1)
ZEND_END_ARG_INFO()
GTK4_METHOD_GET_OBJECT(Adw_NavigationSplitView, getSidebar, AdwNavigationSplitView, adw_navigation_split_view_get_sidebar)
ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_adw_navigation_split_view_get_content, 0, 0, Adw\\NavigationPage, 1)
ZEND_END_ARG_INFO()
GTK4_METHOD_GET_OBJECT(Adw_NavigationSplitView, getContent, AdwNavigationSplitView, adw_navigation_split_view_get_content)
GTK4_METHOD_GET_LONG(Adw_NavigationSplitView, getSidebarWidthUnit, AdwNavigationSplitView, adw_navigation_split_view_get_sidebar_width_unit)

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_navigation_split_view_set_sidebar_width_unit, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_LONG, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_NavigationSplitView, setSidebarWidthUnit)
{
	zend_long value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(value)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwNavigationSplitView, self);
	if (value < ADW_LENGTH_UNIT_PX || value > ADW_LENGTH_UNIT_SP) {
		zend_argument_value_error(1, "is outside the allowed range");
		RETURN_THROWS();
	}
	adw_navigation_split_view_set_sidebar_width_unit(self, value);
}


ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_navigation_split_view_get_min_sidebar_width, 0, 0, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_NavigationSplitView, getMinSidebarWidth)
{
	ZEND_PARSE_PARAMETERS_NONE();
	GTK4_FETCH(AdwNavigationSplitView, self);
	RETURN_DOUBLE(adw_navigation_split_view_get_min_sidebar_width(self));
}


ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_navigation_split_view_set_min_sidebar_width, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_NavigationSplitView, setMinSidebarWidth)
{
	double value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_DOUBLE(value)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwNavigationSplitView, self);
	if (!zend_finite(value) || value < 0) {
		zend_argument_value_error(1, "is outside the allowed range");
		RETURN_THROWS();
	}
	adw_navigation_split_view_set_min_sidebar_width(self, value);
}


ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_navigation_split_view_get_max_sidebar_width, 0, 0, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_NavigationSplitView, getMaxSidebarWidth)
{
	ZEND_PARSE_PARAMETERS_NONE();
	GTK4_FETCH(AdwNavigationSplitView, self);
	RETURN_DOUBLE(adw_navigation_split_view_get_max_sidebar_width(self));
}


ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_navigation_split_view_set_max_sidebar_width, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_NavigationSplitView, setMaxSidebarWidth)
{
	double value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_DOUBLE(value)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwNavigationSplitView, self);
	if (!zend_finite(value) || value < 0) {
		zend_argument_value_error(1, "is outside the allowed range");
		RETURN_THROWS();
	}
	adw_navigation_split_view_set_max_sidebar_width(self, value);
}


ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_navigation_split_view_get_sidebar_width_fraction, 0, 0, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_NavigationSplitView, getSidebarWidthFraction)
{
	ZEND_PARSE_PARAMETERS_NONE();
	GTK4_FETCH(AdwNavigationSplitView, self);
	RETURN_DOUBLE(adw_navigation_split_view_get_sidebar_width_fraction(self));
}


ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_navigation_split_view_set_sidebar_width_fraction, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_NavigationSplitView, setSidebarWidthFraction)
{
	double value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_DOUBLE(value)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwNavigationSplitView, self);
	if (!zend_finite(value) || value < 0 || value > 1) {
		zend_argument_value_error(1, "is outside the allowed range");
		RETURN_THROWS();
	}
	adw_navigation_split_view_set_sidebar_width_fraction(self, value);
}


static const zend_function_entry adw_navigation_split_view_methods[] = {
	PHP_ME(Adw_NavigationSplitView, setSidebarWidthFraction, arginfo_adw_navigation_split_view_set_sidebar_width_fraction, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_NavigationSplitView, getSidebarWidthFraction, arginfo_adw_navigation_split_view_get_sidebar_width_fraction, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_NavigationSplitView, setMaxSidebarWidth, arginfo_adw_navigation_split_view_set_max_sidebar_width, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_NavigationSplitView, getMaxSidebarWidth, arginfo_adw_navigation_split_view_get_max_sidebar_width, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_NavigationSplitView, setMinSidebarWidth, arginfo_adw_navigation_split_view_set_min_sidebar_width, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_NavigationSplitView, getMinSidebarWidth, arginfo_adw_navigation_split_view_get_min_sidebar_width, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_NavigationSplitView, setSidebarWidthUnit, arginfo_adw_navigation_split_view_set_sidebar_width_unit, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_NavigationSplitView, getSidebar, arginfo_adw_navigation_split_view_get_sidebar, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_NavigationSplitView, getContent, arginfo_adw_navigation_split_view_get_content, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_NavigationSplitView, getSidebarWidthUnit, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_NavigationSplitView, setSidebar, arginfo_adw_navigation_split_view_set_sidebar, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_NavigationSplitView, setContent, arginfo_adw_navigation_split_view_set_content, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_NavigationSplitView, setCollapsed, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_NavigationSplitView, getCollapsed, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_NavigationSplitView, setShowContent, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_NavigationSplitView, getShowContent, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Adw\OverlaySplitView */

GTK4_METHOD_SET_NULLABLE_WIDGET(Adw_OverlaySplitView, setSidebar, AdwOverlaySplitView, adw_overlay_split_view_set_sidebar)
GTK4_METHOD_SET_NULLABLE_WIDGET(Adw_OverlaySplitView, setContent, AdwOverlaySplitView, adw_overlay_split_view_set_content)
GTK4_METHOD_SET_BOOL(Adw_OverlaySplitView, setCollapsed, AdwOverlaySplitView, adw_overlay_split_view_set_collapsed)
GTK4_METHOD_GET_BOOL(Adw_OverlaySplitView, getCollapsed, AdwOverlaySplitView, adw_overlay_split_view_get_collapsed)
GTK4_METHOD_SET_BOOL(Adw_OverlaySplitView, setShowSidebar, AdwOverlaySplitView, adw_overlay_split_view_set_show_sidebar)
GTK4_METHOD_GET_BOOL(Adw_OverlaySplitView, getShowSidebar, AdwOverlaySplitView, adw_overlay_split_view_get_show_sidebar)
GTK4_METHOD_SET_BOOL(Adw_OverlaySplitView, setPinSidebar, AdwOverlaySplitView, adw_overlay_split_view_set_pin_sidebar)

GTK4_METHOD_GET_OBJECT(Adw_OverlaySplitView, getSidebar, AdwOverlaySplitView, adw_overlay_split_view_get_sidebar)
GTK4_METHOD_GET_OBJECT(Adw_OverlaySplitView, getContent, AdwOverlaySplitView, adw_overlay_split_view_get_content)
GTK4_METHOD_GET_BOOL(Adw_OverlaySplitView, getPinSidebar, AdwOverlaySplitView, adw_overlay_split_view_get_pin_sidebar)
GTK4_METHOD_GET_LONG(Adw_OverlaySplitView, getSidebarPosition, AdwOverlaySplitView, adw_overlay_split_view_get_sidebar_position)
GTK4_METHOD_GET_BOOL(Adw_OverlaySplitView, getEnableShowGesture, AdwOverlaySplitView, adw_overlay_split_view_get_enable_show_gesture)
GTK4_METHOD_SET_BOOL(Adw_OverlaySplitView, setEnableShowGesture, AdwOverlaySplitView, adw_overlay_split_view_set_enable_show_gesture)
GTK4_METHOD_GET_BOOL(Adw_OverlaySplitView, getEnableHideGesture, AdwOverlaySplitView, adw_overlay_split_view_get_enable_hide_gesture)
GTK4_METHOD_SET_BOOL(Adw_OverlaySplitView, setEnableHideGesture, AdwOverlaySplitView, adw_overlay_split_view_set_enable_hide_gesture)
GTK4_METHOD_GET_LONG(Adw_OverlaySplitView, getSidebarWidthUnit, AdwOverlaySplitView, adw_overlay_split_view_get_sidebar_width_unit)

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_overlay_split_view_set_sidebar_width_unit, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_LONG, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_OverlaySplitView, setSidebarWidthUnit)
{
	zend_long value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(value)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwOverlaySplitView, self);
	if (value < ADW_LENGTH_UNIT_PX || value > ADW_LENGTH_UNIT_SP) {
		zend_argument_value_error(1, "is outside the allowed range");
		RETURN_THROWS();
	}
	adw_overlay_split_view_set_sidebar_width_unit(self, value);
}


ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_overlay_split_view_get_min_sidebar_width, 0, 0, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_OverlaySplitView, getMinSidebarWidth)
{
	ZEND_PARSE_PARAMETERS_NONE();
	GTK4_FETCH(AdwOverlaySplitView, self);
	RETURN_DOUBLE(adw_overlay_split_view_get_min_sidebar_width(self));
}


ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_overlay_split_view_set_min_sidebar_width, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_OverlaySplitView, setMinSidebarWidth)
{
	double value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_DOUBLE(value)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwOverlaySplitView, self);
	if (!zend_finite(value) || value < 0) {
		zend_argument_value_error(1, "is outside the allowed range");
		RETURN_THROWS();
	}
	adw_overlay_split_view_set_min_sidebar_width(self, value);
}


ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_overlay_split_view_get_max_sidebar_width, 0, 0, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_OverlaySplitView, getMaxSidebarWidth)
{
	ZEND_PARSE_PARAMETERS_NONE();
	GTK4_FETCH(AdwOverlaySplitView, self);
	RETURN_DOUBLE(adw_overlay_split_view_get_max_sidebar_width(self));
}


ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_overlay_split_view_set_max_sidebar_width, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_OverlaySplitView, setMaxSidebarWidth)
{
	double value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_DOUBLE(value)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwOverlaySplitView, self);
	if (!zend_finite(value) || value < 0) {
		zend_argument_value_error(1, "is outside the allowed range");
		RETURN_THROWS();
	}
	adw_overlay_split_view_set_max_sidebar_width(self, value);
}


ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_overlay_split_view_get_sidebar_width_fraction, 0, 0, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_OverlaySplitView, getSidebarWidthFraction)
{
	ZEND_PARSE_PARAMETERS_NONE();
	GTK4_FETCH(AdwOverlaySplitView, self);
	RETURN_DOUBLE(adw_overlay_split_view_get_sidebar_width_fraction(self));
}


ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_overlay_split_view_set_sidebar_width_fraction, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_OverlaySplitView, setSidebarWidthFraction)
{
	double value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_DOUBLE(value)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwOverlaySplitView, self);
	if (!zend_finite(value) || value < 0 || value > 1) {
		zend_argument_value_error(1, "is outside the allowed range");
		RETURN_THROWS();
	}
	adw_overlay_split_view_set_sidebar_width_fraction(self, value);
}


ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_overlay_split_view_set_sidebar_position, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_LONG, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_OverlaySplitView, setSidebarPosition)
{
	zend_long value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(value)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwOverlaySplitView, self);
	if (value != GTK_PACK_START && value != GTK_PACK_END) {
		zend_argument_value_error(1, "is outside the allowed range");
		RETURN_THROWS();
	}
	adw_overlay_split_view_set_sidebar_position(self, value);
}


static const zend_function_entry adw_overlay_split_view_methods[] = {
	PHP_ME(Adw_OverlaySplitView, setSidebarPosition, arginfo_adw_overlay_split_view_set_sidebar_position, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_OverlaySplitView, setSidebarWidthFraction, arginfo_adw_overlay_split_view_set_sidebar_width_fraction, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_OverlaySplitView, getSidebarWidthFraction, arginfo_adw_overlay_split_view_get_sidebar_width_fraction, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_OverlaySplitView, setMaxSidebarWidth, arginfo_adw_overlay_split_view_set_max_sidebar_width, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_OverlaySplitView, getMaxSidebarWidth, arginfo_adw_overlay_split_view_get_max_sidebar_width, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_OverlaySplitView, setMinSidebarWidth, arginfo_adw_overlay_split_view_set_min_sidebar_width, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_OverlaySplitView, getMinSidebarWidth, arginfo_adw_overlay_split_view_get_min_sidebar_width, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_OverlaySplitView, setSidebarWidthUnit, arginfo_adw_overlay_split_view_set_sidebar_width_unit, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_OverlaySplitView, getSidebar, arginfo_gtk4_get_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_OverlaySplitView, getContent, arginfo_gtk4_get_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_OverlaySplitView, getPinSidebar, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_OverlaySplitView, getSidebarPosition, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_OverlaySplitView, getEnableShowGesture, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_OverlaySplitView, setEnableShowGesture, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_OverlaySplitView, getEnableHideGesture, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_OverlaySplitView, setEnableHideGesture, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_OverlaySplitView, getSidebarWidthUnit, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_OverlaySplitView, setSidebar, arginfo_gtk4_set_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_OverlaySplitView, setContent, arginfo_gtk4_set_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_OverlaySplitView, setCollapsed, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_OverlaySplitView, getCollapsed, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_OverlaySplitView, setShowSidebar, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_OverlaySplitView, getShowSidebar, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_OverlaySplitView, setPinSidebar, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Adw\ViewStack */

static zend_class_entry *adw_view_stack_ce;

GTK4_METHOD_SET_WIDGET(Adw_ViewStack, remove, AdwViewStack, adw_view_stack_remove)
GTK4_METHOD_SET_WIDGET(Adw_ViewStack, setVisibleChild, AdwViewStack, adw_view_stack_set_visible_child)
GTK4_METHOD_GET_OBJECT(Adw_ViewStack, getVisibleChild, AdwViewStack, adw_view_stack_get_visible_child)
GTK4_METHOD_SET_STRING(Adw_ViewStack, setVisibleChildName, AdwViewStack, adw_view_stack_set_visible_child_name)
GTK4_METHOD_GET_NULLABLE_STRING(Adw_ViewStack, getVisibleChildName, AdwViewStack, adw_view_stack_get_visible_child_name)

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_adw_view_stack_add, 0, 1, Adw\\ViewStackPage, 1)
	ZEND_ARG_OBJ_INFO(0, widget, Gtk\\Widget, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_ViewStack, add)
{
	zval *zwidget;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(zwidget, gtk4_widget_ce)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwViewStack, self);
	GTK4_FETCH_ARG(GtkWidget, widget, zwidget);
	php_gtk4_object_wrap(return_value, G_OBJECT(adw_view_stack_add(self, widget)));
}


ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_adw_view_stack_add_named, 0, 2, Adw\\ViewStackPage, 1)
	ZEND_ARG_OBJ_INFO(0, widget, Gtk\\Widget, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 1)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_ViewStack, addNamed)
{
	zval *zwidget;
	zend_string *name;
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(zwidget, gtk4_widget_ce)
		Z_PARAM_STR_OR_NULL(name)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwViewStack, self);
	GTK4_FETCH_ARG(GtkWidget, widget, zwidget);
	php_gtk4_object_wrap(return_value, G_OBJECT(adw_view_stack_add_named(self, widget, name ? ZSTR_VAL(name) : NULL)));
}


ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_adw_view_stack_add_titled, 0, 3, Adw\\ViewStackPage, 1)
	ZEND_ARG_OBJ_INFO(0, widget, Gtk\\Widget, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, title, IS_STRING, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_ViewStack, addTitled)
{
	zval *zwidget;
	zend_string *name;
	zend_string *title;
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(zwidget, gtk4_widget_ce)
		Z_PARAM_STR_OR_NULL(name)
		Z_PARAM_STR(title)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwViewStack, self);
	GTK4_FETCH_ARG(GtkWidget, widget, zwidget);
	php_gtk4_object_wrap(return_value, G_OBJECT(adw_view_stack_add_titled(self, widget, name ? ZSTR_VAL(name) : NULL, ZSTR_VAL(title))));
}


ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_adw_view_stack_add_titled_with_icon, 0, 4, Adw\\ViewStackPage, 1)
	ZEND_ARG_OBJ_INFO(0, widget, Gtk\\Widget, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, title, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, iconName, IS_STRING, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_ViewStack, addTitledWithIcon)
{
	zval *zwidget;
	zend_string *name;
	zend_string *title;
	zend_string *iconName;
	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(zwidget, gtk4_widget_ce)
		Z_PARAM_STR_OR_NULL(name)
		Z_PARAM_STR(title)
		Z_PARAM_STR(iconName)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwViewStack, self);
	GTK4_FETCH_ARG(GtkWidget, widget, zwidget);
	php_gtk4_object_wrap(return_value, G_OBJECT(adw_view_stack_add_titled_with_icon(self, widget, name ? ZSTR_VAL(name) : NULL, ZSTR_VAL(title), ZSTR_VAL(iconName))));
}


ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_adw_view_stack_get_page, 0, 1, Adw\\ViewStackPage, 1)
	ZEND_ARG_OBJ_INFO(0, widget, Gtk\\Widget, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_ViewStack, getPage)
{
	zval *zwidget;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(zwidget, gtk4_widget_ce)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwViewStack, self);
	GTK4_FETCH_ARG(GtkWidget, widget, zwidget);
	php_gtk4_object_wrap(return_value, G_OBJECT(adw_view_stack_get_page(self, widget)));
}


ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_adw_view_stack_get_child_by_name, 0, 1, Gtk\\Widget, 1)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_ViewStack, getChildByName)
{
	zend_string *name;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwViewStack, self);
	php_gtk4_object_wrap(return_value, G_OBJECT(adw_view_stack_get_child_by_name(self, ZSTR_VAL(name))));
}


GTK4_METHOD_GET_BOOL(Adw_ViewStack, getHhomogeneous, AdwViewStack, adw_view_stack_get_hhomogeneous)
GTK4_METHOD_SET_BOOL(Adw_ViewStack, setHhomogeneous, AdwViewStack, adw_view_stack_set_hhomogeneous)
GTK4_METHOD_GET_BOOL(Adw_ViewStack, getVhomogeneous, AdwViewStack, adw_view_stack_get_vhomogeneous)
GTK4_METHOD_SET_BOOL(Adw_ViewStack, setVhomogeneous, AdwViewStack, adw_view_stack_set_vhomogeneous)

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_view_stack_get_pages, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_ViewStack, getPages)
{
	ZEND_PARSE_PARAMETERS_NONE();
	GTK4_FETCH(AdwViewStack, self);
	GtkSelectionModel *pages = adw_view_stack_get_pages(self);
	guint count = g_list_model_get_n_items(G_LIST_MODEL(pages));
	array_init_size(return_value, count);
	for (guint i = 0; i < count; i++) {
		GObject *page = g_list_model_get_item(G_LIST_MODEL(pages), i);
		zval item;
		php_gtk4_object_wrap(&item, page);
		add_next_index_zval(return_value, &item);
		g_object_unref(page);
	}
	g_object_unref(pages);
}


static const zend_function_entry adw_view_stack_methods[] = {
	PHP_ME(Adw_ViewStack, getPages, arginfo_adw_view_stack_get_pages, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ViewStack, getHhomogeneous, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ViewStack, setHhomogeneous, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ViewStack, getVhomogeneous, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ViewStack, setVhomogeneous, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ViewStack, getChildByName, arginfo_adw_view_stack_get_child_by_name, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ViewStack, getPage, arginfo_adw_view_stack_get_page, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ViewStack, addTitledWithIcon, arginfo_adw_view_stack_add_titled_with_icon, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ViewStack, addTitled, arginfo_adw_view_stack_add_titled, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ViewStack, addNamed, arginfo_adw_view_stack_add_named, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ViewStack, add, arginfo_adw_view_stack_add, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ViewStack, remove, arginfo_gtk4_set_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ViewStack, setVisibleChild, arginfo_gtk4_set_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ViewStack, getVisibleChild, arginfo_gtk4_get_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ViewStack, setVisibleChildName, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ViewStack, getVisibleChildName, arginfo_gtk4_get_nullable_string, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Adw\ViewSwitcher */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_view_switcher_set_stack, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, value, Adw\\ViewStack, 1)
ZEND_END_ARG_INFO()
GTK4_METHOD_SET_NULLABLE_OBJECT(Adw_ViewSwitcher, setStack, AdwViewSwitcher, adw_view_switcher_set_stack, adw_view_stack_ce, AdwViewStack)
ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_adw_view_switcher_get_stack, 0, 0, Adw\\ViewStack, 1)
ZEND_END_ARG_INFO()
GTK4_METHOD_GET_OBJECT(Adw_ViewSwitcher, getStack, AdwViewSwitcher, adw_view_switcher_get_stack)

GTK4_METHOD_GET_LONG(Adw_ViewSwitcher, getPolicy, AdwViewSwitcher, adw_view_switcher_get_policy)

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_view_switcher_set_policy, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_LONG, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_ViewSwitcher, setPolicy)
{
	zend_long value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(value)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwViewSwitcher, self);
	if (value < ADW_VIEW_SWITCHER_POLICY_NARROW || value > ADW_VIEW_SWITCHER_POLICY_WIDE) {
		zend_argument_value_error(1, "is outside the allowed range");
		RETURN_THROWS();
	}
	adw_view_switcher_set_policy(self, value);
}


static const zend_function_entry adw_view_switcher_methods[] = {
	PHP_ME(Adw_ViewSwitcher, setPolicy, arginfo_adw_view_switcher_set_policy, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ViewSwitcher, getPolicy, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ViewSwitcher, setStack, arginfo_adw_view_switcher_set_stack, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ViewSwitcher, getStack, arginfo_adw_view_switcher_get_stack, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Adw\ViewSwitcherBar */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_view_switcher_bar_set_stack, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, value, Adw\\ViewStack, 1)
ZEND_END_ARG_INFO()
GTK4_METHOD_SET_NULLABLE_OBJECT(Adw_ViewSwitcherBar, setStack, AdwViewSwitcherBar, adw_view_switcher_bar_set_stack, adw_view_stack_ce, AdwViewStack)
ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_adw_view_switcher_bar_get_stack, 0, 0, Adw\\ViewStack, 1)
ZEND_END_ARG_INFO()
GTK4_METHOD_GET_OBJECT(Adw_ViewSwitcherBar, getStack, AdwViewSwitcherBar, adw_view_switcher_bar_get_stack)
GTK4_METHOD_SET_BOOL(Adw_ViewSwitcherBar, setReveal, AdwViewSwitcherBar, adw_view_switcher_bar_set_reveal)
GTK4_METHOD_GET_BOOL(Adw_ViewSwitcherBar, getReveal, AdwViewSwitcherBar, adw_view_switcher_bar_get_reveal)

static const zend_function_entry adw_view_switcher_bar_methods[] = {
	PHP_ME(Adw_ViewSwitcherBar, setStack, arginfo_adw_view_switcher_bar_set_stack, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ViewSwitcherBar, getStack, arginfo_adw_view_switcher_bar_get_stack, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ViewSwitcherBar, setReveal, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ViewSwitcherBar, getReveal, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

#if ADW_CHECK_VERSION(1, 5, 0)
/* Adw\Dialog */

static zend_class_entry *adw_dialog_ce;

GTK4_METHOD_SET_NULLABLE_WIDGET(Adw_Dialog, setChild, AdwDialog, adw_dialog_set_child)
GTK4_METHOD_GET_OBJECT(Adw_Dialog, getChild, AdwDialog, adw_dialog_get_child)
GTK4_METHOD_SET_STRING(Adw_Dialog, setTitle, AdwDialog, adw_dialog_set_title)
GTK4_METHOD_GET_STRING(Adw_Dialog, getTitle, AdwDialog, adw_dialog_get_title)
GTK4_METHOD_SET_BOOL(Adw_Dialog, setCanClose, AdwDialog, adw_dialog_set_can_close)
GTK4_METHOD_GET_BOOL(Adw_Dialog, getCanClose, AdwDialog, adw_dialog_get_can_close)
GTK4_METHOD_SET_NULLABLE_WIDGET(Adw_Dialog, present, AdwDialog, adw_dialog_present)
GTK4_METHOD_GET_BOOL(Adw_Dialog, close, AdwDialog, adw_dialog_close)
GTK4_METHOD_VOID(Adw_Dialog, forceClose, AdwDialog, adw_dialog_force_close)

GTK4_METHOD_GET_LONG(Adw_Dialog, getContentWidth, AdwDialog, adw_dialog_get_content_width)
GTK4_METHOD_GET_LONG(Adw_Dialog, getContentHeight, AdwDialog, adw_dialog_get_content_height)
GTK4_METHOD_GET_BOOL(Adw_Dialog, getFollowsContentSize, AdwDialog, adw_dialog_get_follows_content_size)
GTK4_METHOD_SET_BOOL(Adw_Dialog, setFollowsContentSize, AdwDialog, adw_dialog_set_follows_content_size)
GTK4_METHOD_GET_LONG(Adw_Dialog, getPresentationMode, AdwDialog, adw_dialog_get_presentation_mode)
GTK4_METHOD_GET_OBJECT(Adw_Dialog, getFocus, AdwDialog, adw_dialog_get_focus)
GTK4_METHOD_SET_NULLABLE_WIDGET(Adw_Dialog, setFocus, AdwDialog, adw_dialog_set_focus)
GTK4_METHOD_GET_OBJECT(Adw_Dialog, getDefaultWidget, AdwDialog, adw_dialog_get_default_widget)
GTK4_METHOD_SET_NULLABLE_WIDGET(Adw_Dialog, setDefaultWidget, AdwDialog, adw_dialog_set_default_widget)

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_dialog_set_content_width, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_LONG, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_Dialog, setContentWidth)
{
	zend_long value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(value)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwDialog, self);
	if (value < -1 || value > G_MAXINT) {
		zend_argument_value_error(1, "is outside the allowed range");
		RETURN_THROWS();
	}
	adw_dialog_set_content_width(self, value);
}


ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_dialog_set_content_height, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_LONG, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_Dialog, setContentHeight)
{
	zend_long value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(value)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwDialog, self);
	if (value < -1 || value > G_MAXINT) {
		zend_argument_value_error(1, "is outside the allowed range");
		RETURN_THROWS();
	}
	adw_dialog_set_content_height(self, value);
}


ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_dialog_set_presentation_mode, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_LONG, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_Dialog, setPresentationMode)
{
	zend_long value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(value)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwDialog, self);
	if (value < ADW_DIALOG_AUTO || value > ADW_DIALOG_BOTTOM_SHEET) {
		zend_argument_value_error(1, "is outside the allowed range");
		RETURN_THROWS();
	}
	adw_dialog_set_presentation_mode(self, value);
}


static const zend_function_entry adw_dialog_methods[] = {
	PHP_ME(Adw_Dialog, setPresentationMode, arginfo_adw_dialog_set_presentation_mode, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Dialog, setContentHeight, arginfo_adw_dialog_set_content_height, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Dialog, setContentWidth, arginfo_adw_dialog_set_content_width, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Dialog, getContentWidth, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Dialog, getContentHeight, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Dialog, getFollowsContentSize, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Dialog, setFollowsContentSize, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Dialog, getPresentationMode, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Dialog, getFocus, arginfo_gtk4_get_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Dialog, setFocus, arginfo_gtk4_set_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Dialog, getDefaultWidget, arginfo_gtk4_get_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Dialog, setDefaultWidget, arginfo_gtk4_set_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Dialog, setChild, arginfo_gtk4_set_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Dialog, getChild, arginfo_gtk4_get_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Dialog, setTitle, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Dialog, getTitle, arginfo_gtk4_get_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Dialog, setCanClose, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Dialog, getCanClose, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Dialog, present, arginfo_gtk4_set_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Dialog, close, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Dialog, forceClose, arginfo_gtk4_void, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
#endif

#if ADW_CHECK_VERSION(1, 5, 0)
/* Adw\AlertDialog */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_alert_dialog_add_response, 0, 2, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, id, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, label, IS_STRING, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_AlertDialog, addResponse)
{
	zend_string *id;
	zend_string *label;
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(id)
		Z_PARAM_STR(label)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwAlertDialog, self);
	if (adw_alert_dialog_has_response(self, ZSTR_VAL(id))) {
		zend_argument_value_error(1, "must identify a new response");
		RETURN_THROWS();
	}
	adw_alert_dialog_add_response(self, ZSTR_VAL(id), ZSTR_VAL(label));
}

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_alert_dialog_set_response_appearance, 0, 2, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, id, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, appearance, IS_LONG, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_AlertDialog, setResponseAppearance)
{
	zend_string *id;
	zend_long appearance;
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(id)
		Z_PARAM_LONG(appearance)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwAlertDialog, self);
	if (!adw_alert_dialog_has_response(self, ZSTR_VAL(id))) {
		zend_argument_value_error(1, "must identify an existing response");
		RETURN_THROWS();
	}
	if (appearance < ADW_RESPONSE_DEFAULT || appearance > ADW_RESPONSE_DESTRUCTIVE) {
		zend_argument_value_error(2, "must be a ResponseAppearance constant");
		RETURN_THROWS();
	}
	adw_alert_dialog_set_response_appearance(self, ZSTR_VAL(id), appearance);
}

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_alert_dialog_set_response_enabled, 0, 2, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, id, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, enabled, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_AlertDialog, setResponseEnabled)
{
	zend_string *id;
	bool enabled;
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(id)
		Z_PARAM_BOOL(enabled)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwAlertDialog, self);
	if (!adw_alert_dialog_has_response(self, ZSTR_VAL(id))) {
		zend_argument_value_error(1, "must identify an existing response");
		RETURN_THROWS();
	}
	adw_alert_dialog_set_response_enabled(self, ZSTR_VAL(id), enabled);
}

GTK4_METHOD_SET_STRING(Adw_AlertDialog, setHeading, AdwAlertDialog, adw_alert_dialog_set_heading)
GTK4_METHOD_GET_STRING(Adw_AlertDialog, getHeading, AdwAlertDialog, adw_alert_dialog_get_heading)
GTK4_METHOD_SET_STRING(Adw_AlertDialog, setBody, AdwAlertDialog, adw_alert_dialog_set_body)
GTK4_METHOD_GET_STRING(Adw_AlertDialog, getBody, AdwAlertDialog, adw_alert_dialog_get_body)
GTK4_METHOD_SET_NULLABLE_STRING(Adw_AlertDialog, setDefaultResponse, AdwAlertDialog, adw_alert_dialog_set_default_response)
GTK4_METHOD_SET_STRING(Adw_AlertDialog, setCloseResponse, AdwAlertDialog, adw_alert_dialog_set_close_response)
GTK4_METHOD_SET_NULLABLE_WIDGET(Adw_AlertDialog, setExtraChild, AdwAlertDialog, adw_alert_dialog_set_extra_child)

GTK4_METHOD_GET_BOOL(Adw_AlertDialog, getHeadingUseMarkup, AdwAlertDialog, adw_alert_dialog_get_heading_use_markup)
GTK4_METHOD_SET_BOOL(Adw_AlertDialog, setHeadingUseMarkup, AdwAlertDialog, adw_alert_dialog_set_heading_use_markup)
GTK4_METHOD_GET_BOOL(Adw_AlertDialog, getBodyUseMarkup, AdwAlertDialog, adw_alert_dialog_get_body_use_markup)
GTK4_METHOD_SET_BOOL(Adw_AlertDialog, setBodyUseMarkup, AdwAlertDialog, adw_alert_dialog_set_body_use_markup)
GTK4_METHOD_GET_OBJECT(Adw_AlertDialog, getExtraChild, AdwAlertDialog, adw_alert_dialog_get_extra_child)
GTK4_METHOD_GET_NULLABLE_STRING(Adw_AlertDialog, getDefaultResponse, AdwAlertDialog, adw_alert_dialog_get_default_response)
GTK4_METHOD_GET_STRING(Adw_AlertDialog, getCloseResponse, AdwAlertDialog, adw_alert_dialog_get_close_response)

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_alert_dialog_has_response, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, id, IS_STRING, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_AlertDialog, hasResponse)
{
	zend_string *id;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(id)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwAlertDialog, self);
	RETURN_BOOL(adw_alert_dialog_has_response(self, ZSTR_VAL(id)));
}


ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_alert_dialog_get_response_label, 0, 1, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, id, IS_STRING, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_AlertDialog, getResponseLabel)
{
	zend_string *id;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(id)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwAlertDialog, self);
	if (!adw_alert_dialog_has_response(self, ZSTR_VAL(id))) {
		zend_argument_value_error(1, "must identify an existing response");
		RETURN_THROWS();
	}
	RETURN_STRING(adw_alert_dialog_get_response_label(self, ZSTR_VAL(id)));
}


ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_alert_dialog_get_response_enabled, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, id, IS_STRING, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_AlertDialog, getResponseEnabled)
{
	zend_string *id;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(id)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwAlertDialog, self);
	if (!adw_alert_dialog_has_response(self, ZSTR_VAL(id))) {
		zend_argument_value_error(1, "must identify an existing response");
		RETURN_THROWS();
	}
	RETURN_BOOL(adw_alert_dialog_get_response_enabled(self, ZSTR_VAL(id)));
}


ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_alert_dialog_get_response_appearance, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, id, IS_STRING, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_AlertDialog, getResponseAppearance)
{
	zend_string *id;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(id)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwAlertDialog, self);
	if (!adw_alert_dialog_has_response(self, ZSTR_VAL(id))) {
		zend_argument_value_error(1, "must identify an existing response");
		RETURN_THROWS();
	}
	RETURN_LONG(adw_alert_dialog_get_response_appearance(self, ZSTR_VAL(id)));
}


ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_alert_dialog_remove_response, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, id, IS_STRING, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_AlertDialog, removeResponse)
{
	zend_string *id;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(id)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwAlertDialog, self);
	if (!adw_alert_dialog_has_response(self, ZSTR_VAL(id))) {
		zend_argument_value_error(1, "must identify an existing response");
		RETURN_THROWS();
	}
	adw_alert_dialog_remove_response(self, ZSTR_VAL(id));
}


ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_alert_dialog_set_response_label, 0, 2, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, id, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, label, IS_STRING, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_AlertDialog, setResponseLabel)
{
	zend_string *id;
	zend_string *label;
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(id)
		Z_PARAM_STR(label)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwAlertDialog, self);
	if (!adw_alert_dialog_has_response(self, ZSTR_VAL(id))) {
		zend_argument_value_error(1, "must identify an existing response");
		RETURN_THROWS();
	}
	adw_alert_dialog_set_response_label(self, ZSTR_VAL(id), ZSTR_VAL(label));
}


#if ADW_CHECK_VERSION(1, 6, 0)
GTK4_METHOD_GET_BOOL(Adw_AlertDialog, getPreferWideLayout, AdwAlertDialog, adw_alert_dialog_get_prefer_wide_layout)
GTK4_METHOD_SET_BOOL(Adw_AlertDialog, setPreferWideLayout, AdwAlertDialog, adw_alert_dialog_set_prefer_wide_layout)
#endif

static const zend_function_entry adw_alert_dialog_methods[] = {
#if ADW_CHECK_VERSION(1, 6, 0)
	PHP_ME(Adw_AlertDialog, getPreferWideLayout, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AlertDialog, setPreferWideLayout, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
#endif
	PHP_ME(Adw_AlertDialog, setResponseLabel, arginfo_adw_alert_dialog_set_response_label, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AlertDialog, removeResponse, arginfo_adw_alert_dialog_remove_response, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AlertDialog, getResponseAppearance, arginfo_adw_alert_dialog_get_response_appearance, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AlertDialog, getResponseEnabled, arginfo_adw_alert_dialog_get_response_enabled, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AlertDialog, getResponseLabel, arginfo_adw_alert_dialog_get_response_label, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AlertDialog, hasResponse, arginfo_adw_alert_dialog_has_response, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AlertDialog, getHeadingUseMarkup, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AlertDialog, setHeadingUseMarkup, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AlertDialog, getBodyUseMarkup, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AlertDialog, setBodyUseMarkup, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AlertDialog, getExtraChild, arginfo_gtk4_get_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AlertDialog, getDefaultResponse, arginfo_gtk4_get_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AlertDialog, getCloseResponse, arginfo_gtk4_get_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AlertDialog, setHeading, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AlertDialog, getHeading, arginfo_gtk4_get_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AlertDialog, setBody, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AlertDialog, getBody, arginfo_gtk4_get_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AlertDialog, setDefaultResponse, arginfo_gtk4_set_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AlertDialog, setCloseResponse, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AlertDialog, setExtraChild, arginfo_gtk4_set_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AlertDialog, addResponse, arginfo_adw_alert_dialog_add_response, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AlertDialog, setResponseAppearance, arginfo_adw_alert_dialog_set_response_appearance, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AlertDialog, setResponseEnabled, arginfo_adw_alert_dialog_set_response_enabled, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
#endif

#if ADW_CHECK_VERSION(1, 5, 0)
/* Adw\PreferencesDialog */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_preferences_dialog_add, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, value, Adw\\PreferencesPage, 0)
ZEND_END_ARG_INFO()
GTK4_METHOD_SET_OBJECT(Adw_PreferencesDialog, add, AdwPreferencesDialog, adw_preferences_dialog_add, adw_preferences_page_ce, AdwPreferencesPage)
ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_preferences_dialog_remove, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, value, Adw\\PreferencesPage, 0)
ZEND_END_ARG_INFO()
GTK4_METHOD_SET_OBJECT(Adw_PreferencesDialog, remove, AdwPreferencesDialog, adw_preferences_dialog_remove, adw_preferences_page_ce, AdwPreferencesPage)
ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_preferences_dialog_set_visible_page, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, value, Adw\\PreferencesPage, 0)
ZEND_END_ARG_INFO()
GTK4_METHOD_SET_OBJECT(Adw_PreferencesDialog, setVisiblePage, AdwPreferencesDialog, adw_preferences_dialog_set_visible_page, adw_preferences_page_ce, AdwPreferencesPage)
ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_adw_preferences_dialog_get_visible_page, 0, 0, Adw\\PreferencesPage, 1)
ZEND_END_ARG_INFO()
GTK4_METHOD_GET_OBJECT(Adw_PreferencesDialog, getVisiblePage, AdwPreferencesDialog, adw_preferences_dialog_get_visible_page)
GTK4_METHOD_SET_BOOL(Adw_PreferencesDialog, setSearchEnabled, AdwPreferencesDialog, adw_preferences_dialog_set_search_enabled)
GTK4_METHOD_GET_BOOL(Adw_PreferencesDialog, getSearchEnabled, AdwPreferencesDialog, adw_preferences_dialog_get_search_enabled)
ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_preferences_dialog_push_subpage, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, value, Adw\\NavigationPage, 0)
ZEND_END_ARG_INFO()
GTK4_METHOD_SET_OBJECT(Adw_PreferencesDialog, pushSubpage, AdwPreferencesDialog, adw_preferences_dialog_push_subpage, adw_navigation_page_ce, AdwNavigationPage)
GTK4_METHOD_GET_BOOL(Adw_PreferencesDialog, popSubpage, AdwPreferencesDialog, adw_preferences_dialog_pop_subpage)

GTK4_METHOD_GET_NULLABLE_STRING(Adw_PreferencesDialog, getVisiblePageName, AdwPreferencesDialog, adw_preferences_dialog_get_visible_page_name)
GTK4_METHOD_SET_STRING(Adw_PreferencesDialog, setVisiblePageName, AdwPreferencesDialog, adw_preferences_dialog_set_visible_page_name)
ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_preferences_dialog_add_toast, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, value, Adw\\Toast, 0)
ZEND_END_ARG_INFO()
PHP_METHOD(Adw_PreferencesDialog, addToast)
{
	zval *value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(value, adw_toast_ce)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwPreferencesDialog, self);
	GTK4_FETCH_ARG(AdwToast, toast, value);
	adw_preferences_dialog_add_toast(self, g_object_ref(toast));
}

static const zend_function_entry adw_preferences_dialog_methods[] = {
	PHP_ME(Adw_PreferencesDialog, getVisiblePageName, arginfo_gtk4_get_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_PreferencesDialog, setVisiblePageName, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_PreferencesDialog, addToast, arginfo_adw_preferences_dialog_add_toast, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_PreferencesDialog, add, arginfo_adw_preferences_dialog_add, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_PreferencesDialog, remove, arginfo_adw_preferences_dialog_remove, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_PreferencesDialog, setVisiblePage, arginfo_adw_preferences_dialog_set_visible_page, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_PreferencesDialog, getVisiblePage, arginfo_adw_preferences_dialog_get_visible_page, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_PreferencesDialog, setSearchEnabled, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_PreferencesDialog, getSearchEnabled, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_PreferencesDialog, pushSubpage, arginfo_adw_preferences_dialog_push_subpage, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_PreferencesDialog, popSubpage, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
#endif

#if ADW_CHECK_VERSION(1, 5, 0)
/* Adw\AboutDialog */

GTK4_METHOD_SET_STRING(Adw_AboutDialog, setApplicationName, AdwAboutDialog, adw_about_dialog_set_application_name)
GTK4_METHOD_SET_STRING(Adw_AboutDialog, setApplicationIcon, AdwAboutDialog, adw_about_dialog_set_application_icon)
GTK4_METHOD_SET_STRING(Adw_AboutDialog, setDeveloperName, AdwAboutDialog, adw_about_dialog_set_developer_name)
GTK4_METHOD_SET_STRING(Adw_AboutDialog, setVersion, AdwAboutDialog, adw_about_dialog_set_version)
GTK4_METHOD_SET_STRING(Adw_AboutDialog, setComments, AdwAboutDialog, adw_about_dialog_set_comments)
GTK4_METHOD_SET_STRING(Adw_AboutDialog, setWebsite, AdwAboutDialog, adw_about_dialog_set_website)
GTK4_METHOD_SET_STRING(Adw_AboutDialog, setIssueUrl, AdwAboutDialog, adw_about_dialog_set_issue_url)
GTK4_METHOD_SET_STRING(Adw_AboutDialog, setCopyright, AdwAboutDialog, adw_about_dialog_set_copyright)
GTK4_METHOD_SET_STRING(Adw_AboutDialog, setLicense, AdwAboutDialog, adw_about_dialog_set_license)

GTK4_METHOD_GET_STRING(Adw_AboutDialog, getApplicationName, AdwAboutDialog, adw_about_dialog_get_application_name)
GTK4_METHOD_GET_STRING(Adw_AboutDialog, getApplicationIcon, AdwAboutDialog, adw_about_dialog_get_application_icon)
GTK4_METHOD_GET_STRING(Adw_AboutDialog, getDeveloperName, AdwAboutDialog, adw_about_dialog_get_developer_name)
GTK4_METHOD_GET_STRING(Adw_AboutDialog, getVersion, AdwAboutDialog, adw_about_dialog_get_version)
GTK4_METHOD_GET_STRING(Adw_AboutDialog, getComments, AdwAboutDialog, adw_about_dialog_get_comments)
GTK4_METHOD_GET_STRING(Adw_AboutDialog, getWebsite, AdwAboutDialog, adw_about_dialog_get_website)
GTK4_METHOD_GET_STRING(Adw_AboutDialog, getIssueUrl, AdwAboutDialog, adw_about_dialog_get_issue_url)
GTK4_METHOD_GET_STRING(Adw_AboutDialog, getCopyright, AdwAboutDialog, adw_about_dialog_get_copyright)
GTK4_METHOD_GET_STRING(Adw_AboutDialog, getLicense, AdwAboutDialog, adw_about_dialog_get_license)
GTK4_METHOD_GET_STRING(Adw_AboutDialog, getReleaseNotesVersion, AdwAboutDialog, adw_about_dialog_get_release_notes_version)
GTK4_METHOD_SET_STRING(Adw_AboutDialog, setReleaseNotesVersion, AdwAboutDialog, adw_about_dialog_set_release_notes_version)
GTK4_METHOD_GET_STRING(Adw_AboutDialog, getReleaseNotes, AdwAboutDialog, adw_about_dialog_get_release_notes)
GTK4_METHOD_SET_STRING(Adw_AboutDialog, setReleaseNotes, AdwAboutDialog, adw_about_dialog_set_release_notes)
GTK4_METHOD_GET_STRING(Adw_AboutDialog, getSupportUrl, AdwAboutDialog, adw_about_dialog_get_support_url)
GTK4_METHOD_SET_STRING(Adw_AboutDialog, setSupportUrl, AdwAboutDialog, adw_about_dialog_set_support_url)
GTK4_METHOD_GET_STRING(Adw_AboutDialog, getDebugInfo, AdwAboutDialog, adw_about_dialog_get_debug_info)
GTK4_METHOD_SET_STRING(Adw_AboutDialog, setDebugInfo, AdwAboutDialog, adw_about_dialog_set_debug_info)
GTK4_METHOD_GET_STRING(Adw_AboutDialog, getDebugInfoFilename, AdwAboutDialog, adw_about_dialog_get_debug_info_filename)
GTK4_METHOD_SET_STRING(Adw_AboutDialog, setDebugInfoFilename, AdwAboutDialog, adw_about_dialog_set_debug_info_filename)
GTK4_METHOD_GET_STRING(Adw_AboutDialog, getTranslatorCredits, AdwAboutDialog, adw_about_dialog_get_translator_credits)
GTK4_METHOD_SET_STRING(Adw_AboutDialog, setTranslatorCredits, AdwAboutDialog, adw_about_dialog_set_translator_credits)
GTK4_METHOD_GET_LONG(Adw_AboutDialog, getLicenseType, AdwAboutDialog, adw_about_dialog_get_license_type)

static bool php_adw_valid_license(zend_long value)
{
	return value >= GTK_LICENSE_UNKNOWN && value <= GTK_LICENSE_0BSD;
}

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_about_dialog_set_license_type, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_LONG, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_AboutDialog, setLicenseType)
{
	zend_long value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(value)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwAboutDialog, self);
	if (!php_adw_valid_license(value)) {
		zend_argument_value_error(1, "is outside the allowed range");
		RETURN_THROWS();
	}
	adw_about_dialog_set_license_type(self, value);
}


ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_about_dialog_add_link, 0, 2, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, title, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, url, IS_STRING, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_AboutDialog, addLink)
{
	zend_string *title;
	zend_string *url;
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(title)
		Z_PARAM_STR(url)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwAboutDialog, self);
	adw_about_dialog_add_link(self, ZSTR_VAL(title), ZSTR_VAL(url));
}


ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_about_dialog_get_developers, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_AboutDialog, getDevelopers)
{
	ZEND_PARSE_PARAMETERS_NONE();
	GTK4_FETCH(AdwAboutDialog, self);
	php_gtk4_get_property(G_OBJECT(self), "developers", return_value);
}


ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_about_dialog_set_developers, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, people, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_AboutDialog, setDevelopers)
{
	HashTable *people;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ARRAY_HT(people)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwAboutDialog, self);
	zval value;
	ZVAL_ARR(&value, people);
	php_gtk4_set_property(G_OBJECT(self), "developers", &value);
}


ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_about_dialog_get_designers, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_AboutDialog, getDesigners)
{
	ZEND_PARSE_PARAMETERS_NONE();
	GTK4_FETCH(AdwAboutDialog, self);
	php_gtk4_get_property(G_OBJECT(self), "designers", return_value);
}


ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_about_dialog_set_designers, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, people, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_AboutDialog, setDesigners)
{
	HashTable *people;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ARRAY_HT(people)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwAboutDialog, self);
	zval value;
	ZVAL_ARR(&value, people);
	php_gtk4_set_property(G_OBJECT(self), "designers", &value);
}


ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_about_dialog_get_artists, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_AboutDialog, getArtists)
{
	ZEND_PARSE_PARAMETERS_NONE();
	GTK4_FETCH(AdwAboutDialog, self);
	php_gtk4_get_property(G_OBJECT(self), "artists", return_value);
}


ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_about_dialog_set_artists, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, people, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_AboutDialog, setArtists)
{
	HashTable *people;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ARRAY_HT(people)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwAboutDialog, self);
	zval value;
	ZVAL_ARR(&value, people);
	php_gtk4_set_property(G_OBJECT(self), "artists", &value);
}


ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_about_dialog_get_documenters, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_AboutDialog, getDocumenters)
{
	ZEND_PARSE_PARAMETERS_NONE();
	GTK4_FETCH(AdwAboutDialog, self);
	php_gtk4_get_property(G_OBJECT(self), "documenters", return_value);
}


ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_about_dialog_set_documenters, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, people, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_AboutDialog, setDocumenters)
{
	HashTable *people;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ARRAY_HT(people)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwAboutDialog, self);
	zval value;
	ZVAL_ARR(&value, people);
	php_gtk4_set_property(G_OBJECT(self), "documenters", &value);
}


ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_about_dialog_add_credit_section, 0, 2, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, people, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_AboutDialog, addCreditSection)
{
	zend_string *name;
	HashTable *people;
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR_OR_NULL(name)
		Z_PARAM_ARRAY_HT(people)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwAboutDialog, self);
	GValue strings = G_VALUE_INIT;
	zval value;
	ZVAL_ARR(&value, people);
	g_value_init(&strings, G_TYPE_STRV);
	if (php_gtk4_zval_to_gvalue(&value, &strings)) {
		adw_about_dialog_add_credit_section(self, name ? ZSTR_VAL(name) : NULL, g_value_get_boxed(&strings));
	}
	g_value_unset(&strings);
}


ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_about_dialog_add_acknowledgement_section, 0, 2, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, people, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_AboutDialog, addAcknowledgementSection)
{
	zend_string *name;
	HashTable *people;
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR_OR_NULL(name)
		Z_PARAM_ARRAY_HT(people)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwAboutDialog, self);
	GValue strings = G_VALUE_INIT;
	zval value;
	ZVAL_ARR(&value, people);
	g_value_init(&strings, G_TYPE_STRV);
	if (php_gtk4_zval_to_gvalue(&value, &strings)) {
		adw_about_dialog_add_acknowledgement_section(self, name ? ZSTR_VAL(name) : NULL, g_value_get_boxed(&strings));
	}
	g_value_unset(&strings);
}


ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_about_dialog_add_legal_section, 0, 4, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, title, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, copyright, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, licenseType, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, license, IS_STRING, 1)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_AboutDialog, addLegalSection)
{
	zend_string *title;
	zend_string *copyright;
	zend_long licenseType;
	zend_string *license;
	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_STR(title)
		Z_PARAM_STR_OR_NULL(copyright)
		Z_PARAM_LONG(licenseType)
		Z_PARAM_STR_OR_NULL(license)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwAboutDialog, self);
	if (!php_adw_valid_license(licenseType)) {
		zend_argument_value_error(3, "must be a valid GtkLicense");
		RETURN_THROWS();
	}
	adw_about_dialog_add_legal_section(self, ZSTR_VAL(title), copyright ? ZSTR_VAL(copyright) : NULL,
		licenseType, license ? ZSTR_VAL(license) : NULL);
}


static const zend_function_entry adw_about_dialog_methods[] = {
	PHP_ME(Adw_AboutDialog, addLegalSection, arginfo_adw_about_dialog_add_legal_section, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AboutDialog, addAcknowledgementSection, arginfo_adw_about_dialog_add_acknowledgement_section, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AboutDialog, addCreditSection, arginfo_adw_about_dialog_add_credit_section, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AboutDialog, setDocumenters, arginfo_adw_about_dialog_set_documenters, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AboutDialog, getDocumenters, arginfo_adw_about_dialog_get_documenters, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AboutDialog, setArtists, arginfo_adw_about_dialog_set_artists, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AboutDialog, getArtists, arginfo_adw_about_dialog_get_artists, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AboutDialog, setDesigners, arginfo_adw_about_dialog_set_designers, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AboutDialog, getDesigners, arginfo_adw_about_dialog_get_designers, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AboutDialog, setDevelopers, arginfo_adw_about_dialog_set_developers, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AboutDialog, getDevelopers, arginfo_adw_about_dialog_get_developers, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AboutDialog, addLink, arginfo_adw_about_dialog_add_link, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AboutDialog, setLicenseType, arginfo_adw_about_dialog_set_license_type, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AboutDialog, getApplicationName, arginfo_gtk4_get_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AboutDialog, getApplicationIcon, arginfo_gtk4_get_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AboutDialog, getDeveloperName, arginfo_gtk4_get_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AboutDialog, getVersion, arginfo_gtk4_get_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AboutDialog, getComments, arginfo_gtk4_get_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AboutDialog, getWebsite, arginfo_gtk4_get_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AboutDialog, getIssueUrl, arginfo_gtk4_get_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AboutDialog, getCopyright, arginfo_gtk4_get_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AboutDialog, getLicense, arginfo_gtk4_get_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AboutDialog, getReleaseNotesVersion, arginfo_gtk4_get_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AboutDialog, setReleaseNotesVersion, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AboutDialog, getReleaseNotes, arginfo_gtk4_get_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AboutDialog, setReleaseNotes, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AboutDialog, getSupportUrl, arginfo_gtk4_get_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AboutDialog, setSupportUrl, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AboutDialog, getDebugInfo, arginfo_gtk4_get_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AboutDialog, setDebugInfo, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AboutDialog, getDebugInfoFilename, arginfo_gtk4_get_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AboutDialog, setDebugInfoFilename, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AboutDialog, getTranslatorCredits, arginfo_gtk4_get_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AboutDialog, setTranslatorCredits, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AboutDialog, getLicenseType, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AboutDialog, setApplicationName, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AboutDialog, setApplicationIcon, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AboutDialog, setDeveloperName, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AboutDialog, setVersion, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AboutDialog, setComments, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AboutDialog, setWebsite, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AboutDialog, setIssueUrl, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AboutDialog, setCopyright, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AboutDialog, setLicense, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
#endif

/* Adw\PasswordEntryRow */


/* Adw\ExpanderRow */

GTK4_METHOD_SET_WIDGET(Adw_ExpanderRow, addRow, AdwExpanderRow, adw_expander_row_add_row)
GTK4_METHOD_SET_WIDGET(Adw_ExpanderRow, remove, AdwExpanderRow, adw_expander_row_remove)
GTK4_METHOD_SET_WIDGET(Adw_ExpanderRow, addPrefix, AdwExpanderRow, adw_expander_row_add_prefix)
GTK4_METHOD_SET_WIDGET(Adw_ExpanderRow, addSuffix, AdwExpanderRow, adw_expander_row_add_suffix)
GTK4_METHOD_SET_NULLABLE_STRING(Adw_ExpanderRow, setSubtitle, AdwExpanderRow, adw_expander_row_set_subtitle)
GTK4_METHOD_SET_BOOL(Adw_ExpanderRow, setExpanded, AdwExpanderRow, adw_expander_row_set_expanded)
GTK4_METHOD_GET_BOOL(Adw_ExpanderRow, getExpanded, AdwExpanderRow, adw_expander_row_get_expanded)
GTK4_METHOD_SET_BOOL(Adw_ExpanderRow, setEnableExpansion, AdwExpanderRow, adw_expander_row_set_enable_expansion)
GTK4_METHOD_SET_BOOL(Adw_ExpanderRow, setShowEnableSwitch, AdwExpanderRow, adw_expander_row_set_show_enable_switch)

GTK4_METHOD_GET_NULLABLE_STRING(Adw_ExpanderRow, getSubtitle, AdwExpanderRow, adw_expander_row_get_subtitle)
GTK4_METHOD_GET_BOOL(Adw_ExpanderRow, getEnableExpansion, AdwExpanderRow, adw_expander_row_get_enable_expansion)
GTK4_METHOD_GET_BOOL(Adw_ExpanderRow, getShowEnableSwitch, AdwExpanderRow, adw_expander_row_get_show_enable_switch)
GTK4_METHOD_GET_LONG(Adw_ExpanderRow, getTitleLines, AdwExpanderRow, adw_expander_row_get_title_lines)
GTK4_METHOD_GET_LONG(Adw_ExpanderRow, getSubtitleLines, AdwExpanderRow, adw_expander_row_get_subtitle_lines)

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_expander_row_set_title_lines, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_LONG, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_ExpanderRow, setTitleLines)
{
	zend_long value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(value)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwExpanderRow, self);
	if (value < 0 || value > G_MAXINT) {
		zend_argument_value_error(1, "is outside the allowed range");
		RETURN_THROWS();
	}
	adw_expander_row_set_title_lines(self, value);
}


ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_expander_row_set_subtitle_lines, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_LONG, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_ExpanderRow, setSubtitleLines)
{
	zend_long value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(value)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwExpanderRow, self);
	if (value < 0 || value > G_MAXINT) {
		zend_argument_value_error(1, "is outside the allowed range");
		RETURN_THROWS();
	}
	adw_expander_row_set_subtitle_lines(self, value);
}


static const zend_function_entry adw_expander_row_methods[] = {
	PHP_ME(Adw_ExpanderRow, setSubtitleLines, arginfo_adw_expander_row_set_subtitle_lines, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ExpanderRow, setTitleLines, arginfo_adw_expander_row_set_title_lines, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ExpanderRow, getSubtitle, arginfo_gtk4_get_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ExpanderRow, getEnableExpansion, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ExpanderRow, getShowEnableSwitch, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ExpanderRow, getTitleLines, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ExpanderRow, getSubtitleLines, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ExpanderRow, addRow, arginfo_gtk4_set_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ExpanderRow, remove, arginfo_gtk4_set_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ExpanderRow, addPrefix, arginfo_gtk4_set_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ExpanderRow, addSuffix, arginfo_gtk4_set_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ExpanderRow, setSubtitle, arginfo_gtk4_set_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ExpanderRow, setExpanded, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ExpanderRow, getExpanded, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ExpanderRow, setEnableExpansion, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ExpanderRow, setShowEnableSwitch, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

#if ADW_CHECK_VERSION(1, 6, 0)
/* Adw\ButtonRow */

GTK4_METHOD_SET_NULLABLE_STRING(Adw_ButtonRow, setStartIconName, AdwButtonRow, adw_button_row_set_start_icon_name)
GTK4_METHOD_SET_NULLABLE_STRING(Adw_ButtonRow, setEndIconName, AdwButtonRow, adw_button_row_set_end_icon_name)
GTK4_METHOD_GET_NULLABLE_STRING(Adw_ButtonRow, getStartIconName, AdwButtonRow, adw_button_row_get_start_icon_name)
GTK4_METHOD_GET_NULLABLE_STRING(Adw_ButtonRow, getEndIconName, AdwButtonRow, adw_button_row_get_end_icon_name)

static const zend_function_entry adw_button_row_methods[] = {
	PHP_ME(Adw_ButtonRow, setStartIconName, arginfo_gtk4_set_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ButtonRow, setEndIconName, arginfo_gtk4_set_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ButtonRow, getStartIconName, arginfo_gtk4_get_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ButtonRow, getEndIconName, arginfo_gtk4_get_nullable_string, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
#endif

/* Adw\SpinRow */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_spin_row_get_value, 0, 0, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_SpinRow, getValue)
{
	ZEND_PARSE_PARAMETERS_NONE();
	GTK4_FETCH(AdwSpinRow, self);
	RETURN_DOUBLE(adw_spin_row_get_value(self));
}

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_spin_row_set_range, 0, 2, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, min, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, max, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_SpinRow, setRange)
{
	double min, max;
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_DOUBLE(min)
		Z_PARAM_DOUBLE(max)
	ZEND_PARSE_PARAMETERS_END();
	if (!zend_finite(min)) {
		zend_argument_value_error(1, "must be finite");
		RETURN_THROWS();
	}
	if (!zend_finite(max) || min > max) {
		zend_argument_value_error(2, "must be greater than or equal to $min");
		RETURN_THROWS();
	}
	GTK4_FETCH(AdwSpinRow, self);
	adw_spin_row_set_range(self, min, max);
}

GTK4_METHOD_SET_BOOL(Adw_SpinRow, setNumeric, AdwSpinRow, adw_spin_row_set_numeric)
GTK4_METHOD_SET_BOOL(Adw_SpinRow, setWrap, AdwSpinRow, adw_spin_row_set_wrap)
GTK4_METHOD_VOID(Adw_SpinRow, update, AdwSpinRow, adw_spin_row_update)

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_spin_row_set_step_increment, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, step, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_SpinRow, setStepIncrement)
{
	double step;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_DOUBLE(step)
	ZEND_PARSE_PARAMETERS_END();
	if (!zend_finite(step) || step <= 0) {
		zend_argument_value_error(1, "must be positive");
		RETURN_THROWS();
	}
	GTK4_FETCH(AdwSpinRow, self);
	gtk_adjustment_set_step_increment(adw_spin_row_get_adjustment(self), step);
}

GTK4_METHOD_GET_LONG(Adw_SpinRow, getDigits, AdwSpinRow, adw_spin_row_get_digits)
GTK4_METHOD_GET_BOOL(Adw_SpinRow, getNumeric, AdwSpinRow, adw_spin_row_get_numeric)
GTK4_METHOD_GET_BOOL(Adw_SpinRow, getWrap, AdwSpinRow, adw_spin_row_get_wrap)
GTK4_METHOD_GET_BOOL(Adw_SpinRow, getSnapToTicks, AdwSpinRow, adw_spin_row_get_snap_to_ticks)
GTK4_METHOD_SET_BOOL(Adw_SpinRow, setSnapToTicks, AdwSpinRow, adw_spin_row_set_snap_to_ticks)
GTK4_METHOD_GET_LONG(Adw_SpinRow, getUpdatePolicy, AdwSpinRow, adw_spin_row_get_update_policy)

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_spin_row_set_digits, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_LONG, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_SpinRow, setDigits)
{
	zend_long value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(value)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwSpinRow, self);
	if (value < 0 || value > 20) {
		zend_argument_value_error(1, "is outside the allowed range");
		RETURN_THROWS();
	}
	adw_spin_row_set_digits(self, value);
}


ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_spin_row_set_climb_rate, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_SpinRow, setClimbRate)
{
	double value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_DOUBLE(value)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwSpinRow, self);
	if (!zend_finite(value) || value < 0) {
		zend_argument_value_error(1, "is outside the allowed range");
		RETURN_THROWS();
	}
	adw_spin_row_set_climb_rate(self, value);
}


ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_spin_row_set_value, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_SpinRow, setValue)
{
	double value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_DOUBLE(value)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwSpinRow, self);
	if (!zend_finite(value)) {
		zend_argument_value_error(1, "is outside the allowed range");
		RETURN_THROWS();
	}
	adw_spin_row_set_value(self, value);
}


ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_spin_row_set_update_policy, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_LONG, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_SpinRow, setUpdatePolicy)
{
	zend_long value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(value)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwSpinRow, self);
	if (value != GTK_UPDATE_ALWAYS && value != GTK_UPDATE_IF_VALID) {
		zend_argument_value_error(1, "is outside the allowed range");
		RETURN_THROWS();
	}
	adw_spin_row_set_update_policy(self, value);
}


ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_spin_row_get_climb_rate, 0, 0, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_SpinRow, getClimbRate)
{
	ZEND_PARSE_PARAMETERS_NONE();
	GTK4_FETCH(AdwSpinRow, self);
	RETURN_DOUBLE(adw_spin_row_get_climb_rate(self));
}


ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_spin_row_get_step_increment, 0, 0, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_SpinRow, getStepIncrement)
{
	ZEND_PARSE_PARAMETERS_NONE();
	GTK4_FETCH(AdwSpinRow, self);
	RETURN_DOUBLE(gtk_adjustment_get_step_increment(adw_spin_row_get_adjustment(self)));
}


static const zend_function_entry adw_spin_row_methods[] = {
	PHP_ME(Adw_SpinRow, getStepIncrement, arginfo_adw_spin_row_get_step_increment, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SpinRow, getClimbRate, arginfo_adw_spin_row_get_climb_rate, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SpinRow, setUpdatePolicy, arginfo_adw_spin_row_set_update_policy, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SpinRow, setValue, arginfo_adw_spin_row_set_value, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SpinRow, setClimbRate, arginfo_adw_spin_row_set_climb_rate, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SpinRow, setDigits, arginfo_adw_spin_row_set_digits, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SpinRow, getDigits, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SpinRow, getNumeric, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SpinRow, getWrap, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SpinRow, getSnapToTicks, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SpinRow, setSnapToTicks, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SpinRow, getUpdatePolicy, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SpinRow, setStepIncrement, arginfo_adw_spin_row_set_step_increment, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SpinRow, setNumeric, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SpinRow, setWrap, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SpinRow, update, arginfo_gtk4_void, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SpinRow, getValue, arginfo_adw_spin_row_get_value, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SpinRow, setRange, arginfo_adw_spin_row_set_range, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Adw\WindowTitle */

GTK4_METHOD_SET_STRING(Adw_WindowTitle, setTitle, AdwWindowTitle, adw_window_title_set_title)
GTK4_METHOD_GET_STRING(Adw_WindowTitle, getTitle, AdwWindowTitle, adw_window_title_get_title)
GTK4_METHOD_SET_STRING(Adw_WindowTitle, setSubtitle, AdwWindowTitle, adw_window_title_set_subtitle)
GTK4_METHOD_GET_STRING(Adw_WindowTitle, getSubtitle, AdwWindowTitle, adw_window_title_get_subtitle)

static const zend_function_entry adw_window_title_methods[] = {
	PHP_ME(Adw_WindowTitle, setTitle, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WindowTitle, getTitle, arginfo_gtk4_get_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WindowTitle, setSubtitle, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WindowTitle, getSubtitle, arginfo_gtk4_get_string, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Adw\Banner */

GTK4_METHOD_SET_STRING(Adw_Banner, setTitle, AdwBanner, adw_banner_set_title)
GTK4_METHOD_GET_STRING(Adw_Banner, getTitle, AdwBanner, adw_banner_get_title)
GTK4_METHOD_SET_NULLABLE_STRING(Adw_Banner, setButtonLabel, AdwBanner, adw_banner_set_button_label)
GTK4_METHOD_GET_NULLABLE_STRING(Adw_Banner, getButtonLabel, AdwBanner, adw_banner_get_button_label)
GTK4_METHOD_SET_BOOL(Adw_Banner, setRevealed, AdwBanner, adw_banner_set_revealed)
GTK4_METHOD_GET_BOOL(Adw_Banner, getRevealed, AdwBanner, adw_banner_get_revealed)
GTK4_METHOD_SET_BOOL(Adw_Banner, setUseMarkup, AdwBanner, adw_banner_set_use_markup)

GTK4_METHOD_GET_BOOL(Adw_Banner, getUseMarkup, AdwBanner, adw_banner_get_use_markup)

static const zend_function_entry adw_banner_methods[] = {
	PHP_ME(Adw_Banner, getUseMarkup, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Banner, setTitle, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Banner, getTitle, arginfo_gtk4_get_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Banner, setButtonLabel, arginfo_gtk4_set_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Banner, getButtonLabel, arginfo_gtk4_get_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Banner, setRevealed, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Banner, getRevealed, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Banner, setUseMarkup, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

#if ADW_CHECK_VERSION(1, 6, 0)
/* Adw\Spinner */

#endif

/* Adw\ViewStackPage */

GTK4_METHOD_GET_OBJECT(Adw_ViewStackPage, getChild, AdwViewStackPage, adw_view_stack_page_get_child)
GTK4_METHOD_GET_NULLABLE_STRING(Adw_ViewStackPage, getName, AdwViewStackPage, adw_view_stack_page_get_name)
GTK4_METHOD_SET_NULLABLE_STRING(Adw_ViewStackPage, setName, AdwViewStackPage, adw_view_stack_page_set_name)
GTK4_METHOD_GET_NULLABLE_STRING(Adw_ViewStackPage, getTitle, AdwViewStackPage, adw_view_stack_page_get_title)
GTK4_METHOD_SET_NULLABLE_STRING(Adw_ViewStackPage, setTitle, AdwViewStackPage, adw_view_stack_page_set_title)
GTK4_METHOD_GET_NULLABLE_STRING(Adw_ViewStackPage, getIconName, AdwViewStackPage, adw_view_stack_page_get_icon_name)
GTK4_METHOD_SET_NULLABLE_STRING(Adw_ViewStackPage, setIconName, AdwViewStackPage, adw_view_stack_page_set_icon_name)
GTK4_METHOD_GET_BOOL(Adw_ViewStackPage, getNeedsAttention, AdwViewStackPage, adw_view_stack_page_get_needs_attention)
GTK4_METHOD_SET_BOOL(Adw_ViewStackPage, setNeedsAttention, AdwViewStackPage, adw_view_stack_page_set_needs_attention)
GTK4_METHOD_GET_BOOL(Adw_ViewStackPage, getUseUnderline, AdwViewStackPage, adw_view_stack_page_get_use_underline)
GTK4_METHOD_SET_BOOL(Adw_ViewStackPage, setUseUnderline, AdwViewStackPage, adw_view_stack_page_set_use_underline)
GTK4_METHOD_GET_LONG(Adw_ViewStackPage, getBadgeNumber, AdwViewStackPage, adw_view_stack_page_get_badge_number)
GTK4_METHOD_GET_BOOL(Adw_ViewStackPage, getVisible, AdwViewStackPage, adw_view_stack_page_get_visible)
GTK4_METHOD_SET_BOOL(Adw_ViewStackPage, setVisible, AdwViewStackPage, adw_view_stack_page_set_visible)

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_view_stack_page_set_badge_number, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_LONG, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_ViewStackPage, setBadgeNumber)
{
	zend_long value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(value)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwViewStackPage, self);
	if (value < 0 || (zend_ulong) value > G_MAXUINT) {
		zend_argument_value_error(1, "must fit an unsigned 32-bit integer");
		RETURN_THROWS();
	}
	adw_view_stack_page_set_badge_number(self, value);
}


PHP_METHOD(Adw_ViewStackPage, __construct)
{
	zend_throw_error(NULL, "Create pages through ViewStack::add()");
}

static const zend_function_entry adw_view_stack_page_methods[] = {
	PHP_ME(Adw_ViewStackPage, __construct, arginfo_adw_style_manager___construct, ZEND_ACC_PRIVATE)
	PHP_ME(Adw_ViewStackPage, setBadgeNumber, arginfo_adw_view_stack_page_set_badge_number, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ViewStackPage, getChild, arginfo_gtk4_get_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ViewStackPage, getName, arginfo_gtk4_get_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ViewStackPage, setName, arginfo_gtk4_set_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ViewStackPage, getTitle, arginfo_gtk4_get_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ViewStackPage, setTitle, arginfo_gtk4_set_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ViewStackPage, getIconName, arginfo_gtk4_get_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ViewStackPage, setIconName, arginfo_gtk4_set_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ViewStackPage, getNeedsAttention, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ViewStackPage, setNeedsAttention, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ViewStackPage, getUseUnderline, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ViewStackPage, setUseUnderline, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ViewStackPage, getBadgeNumber, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ViewStackPage, getVisible, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ViewStackPage, setVisible, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

void php_gtk4_adw_minit(void)
{
	zend_class_entry *preferences_row_ce, *action_row_ce;

	php_gtk4_register_class("Adw\\Application", gtk4_application_ce,
		ADW_TYPE_APPLICATION, adw_application_methods);
	php_gtk4_register_class("Adw\\Window", gtk4_window_ce, ADW_TYPE_WINDOW, adw_window_methods);
	php_gtk4_register_class("Adw\\ApplicationWindow", gtk4_application_window_ce,
		ADW_TYPE_APPLICATION_WINDOW, adw_application_window_methods);

	php_gtk4_register_class("Adw\\HeaderBar", gtk4_widget_ce, ADW_TYPE_HEADER_BAR, adw_header_bar_methods);
	php_gtk4_register_class("Adw\\ToolbarView", gtk4_widget_ce,
		ADW_TYPE_TOOLBAR_VIEW, adw_toolbar_view_methods);
	php_gtk4_register_class("Adw\\StatusPage", gtk4_widget_ce, ADW_TYPE_STATUS_PAGE, adw_status_page_methods);
	php_gtk4_register_class("Adw\\Clamp", gtk4_widget_ce, ADW_TYPE_CLAMP, adw_clamp_methods);

	adw_toast_ce = php_gtk4_register_class("Adw\\Toast", gtk4_object_ce, ADW_TYPE_TOAST, adw_toast_methods);
	php_gtk4_register_class("Adw\\ToastOverlay", gtk4_widget_ce,
		ADW_TYPE_TOAST_OVERLAY, adw_toast_overlay_methods);

	adw_preferences_page_ce = php_gtk4_register_class("Adw\\PreferencesPage", gtk4_widget_ce,
		ADW_TYPE_PREFERENCES_PAGE, adw_preferences_page_methods);
	adw_preferences_group_ce = php_gtk4_register_class("Adw\\PreferencesGroup", gtk4_widget_ce,
		ADW_TYPE_PREFERENCES_GROUP, adw_preferences_group_methods);
	preferences_row_ce = php_gtk4_register_class("Adw\\PreferencesRow", gtk4_list_box_row_ce,
		ADW_TYPE_PREFERENCES_ROW, adw_preferences_row_methods);
	action_row_ce = php_gtk4_register_class("Adw\\ActionRow", preferences_row_ce,
		ADW_TYPE_ACTION_ROW, adw_action_row_methods);
	php_gtk4_register_class("Adw\\SwitchRow", action_row_ce, ADW_TYPE_SWITCH_ROW, adw_switch_row_methods);
	adw_entry_row_ce = php_gtk4_register_class("Adw\\EntryRow", preferences_row_ce, ADW_TYPE_ENTRY_ROW, adw_entry_row_methods);

	php_gtk4_register_class("Adw\\StyleManager", gtk4_object_ce,
		ADW_TYPE_STYLE_MANAGER, adw_style_manager_methods);

	adw_navigation_page_ce = php_gtk4_register_class("Adw\\NavigationPage", gtk4_widget_ce,
		ADW_TYPE_NAVIGATION_PAGE, adw_navigation_page_methods);

	php_gtk4_register_class("Adw\\NavigationView", gtk4_widget_ce,
		ADW_TYPE_NAVIGATION_VIEW, adw_navigation_view_methods);

	php_gtk4_register_class("Adw\\NavigationSplitView", gtk4_widget_ce,
		ADW_TYPE_NAVIGATION_SPLIT_VIEW, adw_navigation_split_view_methods);

	php_gtk4_register_class("Adw\\OverlaySplitView", gtk4_widget_ce,
		ADW_TYPE_OVERLAY_SPLIT_VIEW, adw_overlay_split_view_methods);

	adw_view_stack_ce = php_gtk4_register_class("Adw\\ViewStack", gtk4_widget_ce,
		ADW_TYPE_VIEW_STACK, adw_view_stack_methods);

	php_gtk4_register_class("Adw\\ViewSwitcher", gtk4_widget_ce,
		ADW_TYPE_VIEW_SWITCHER, adw_view_switcher_methods);

	php_gtk4_register_class("Adw\\ViewSwitcherBar", gtk4_widget_ce,
		ADW_TYPE_VIEW_SWITCHER_BAR, adw_view_switcher_bar_methods);

#if ADW_CHECK_VERSION(1, 5, 0)
	adw_dialog_ce = php_gtk4_register_class("Adw\\Dialog", gtk4_widget_ce,
		ADW_TYPE_DIALOG, adw_dialog_methods);
#endif

#if ADW_CHECK_VERSION(1, 5, 0)
	php_gtk4_register_class("Adw\\AlertDialog", adw_dialog_ce,
		ADW_TYPE_ALERT_DIALOG, adw_alert_dialog_methods);
#endif

#if ADW_CHECK_VERSION(1, 5, 0)
	php_gtk4_register_class("Adw\\PreferencesDialog", adw_dialog_ce,
		ADW_TYPE_PREFERENCES_DIALOG, adw_preferences_dialog_methods);
#endif

#if ADW_CHECK_VERSION(1, 5, 0)
	php_gtk4_register_class("Adw\\AboutDialog", adw_dialog_ce,
		ADW_TYPE_ABOUT_DIALOG, adw_about_dialog_methods);
#endif

	php_gtk4_register_class("Adw\\PasswordEntryRow", adw_entry_row_ce,
		ADW_TYPE_PASSWORD_ENTRY_ROW, NULL);

	php_gtk4_register_class("Adw\\ExpanderRow", preferences_row_ce,
		ADW_TYPE_EXPANDER_ROW, adw_expander_row_methods);

#if ADW_CHECK_VERSION(1, 6, 0)
	php_gtk4_register_class("Adw\\ButtonRow", preferences_row_ce,
		ADW_TYPE_BUTTON_ROW, adw_button_row_methods);
#endif

	php_gtk4_register_class("Adw\\SpinRow", action_row_ce,
		ADW_TYPE_SPIN_ROW, adw_spin_row_methods);

	php_gtk4_register_class("Adw\\WindowTitle", gtk4_widget_ce,
		ADW_TYPE_WINDOW_TITLE, adw_window_title_methods);

	php_gtk4_register_class("Adw\\Banner", gtk4_widget_ce,
		ADW_TYPE_BANNER, adw_banner_methods);

#if ADW_CHECK_VERSION(1, 6, 0)
	php_gtk4_register_class("Adw\\Spinner", gtk4_widget_ce,
		ADW_TYPE_SPINNER, NULL);
#endif

	php_gtk4_register_class("Adw\\ViewStackPage", gtk4_object_ce,
		ADW_TYPE_VIEW_STACK_PAGE, adw_view_stack_page_methods);
}
