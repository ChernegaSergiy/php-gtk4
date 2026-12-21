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

/* Adw\BreakpointCondition is a boxed value, not a GObject. */

typedef struct {
	AdwBreakpointCondition *value;
	zend_object std;
} php_adw_condition;

static zend_class_entry *adw_condition_ce;
static zend_object_handlers adw_condition_handlers;

static inline php_adw_condition *adw_condition_from(zend_object *object)
{
	return (php_adw_condition *) ((char *) object - XtOffsetOf(php_adw_condition, std));
}

static zend_object *adw_condition_create(zend_class_entry *ce)
{
	php_adw_condition *condition = zend_object_alloc(sizeof(*condition), ce);
	condition->value = NULL;
	zend_object_std_init(&condition->std, ce);
	object_properties_init(&condition->std, ce);
	condition->std.handlers = &adw_condition_handlers;
	return &condition->std;
}

static void adw_condition_free(zend_object *object)
{
	php_adw_condition *condition = adw_condition_from(object);
	if (condition->value) {
		adw_breakpoint_condition_free(condition->value);
	}
	zend_object_std_dtor(object);
}

static void adw_condition_wrap(zval *result, AdwBreakpointCondition *value)
{
	if (!value) {
		zend_value_error("Invalid breakpoint condition");
		return;
	}
	object_init_ex(result, adw_condition_ce);
	adw_condition_from(Z_OBJ_P(result))->value = value;
}

ZEND_BEGIN_ARG_INFO_EX(arginfo_condition_construct, 0, 0, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_BreakpointCondition, __construct)
{
	zend_throw_error(NULL, "Use BreakpointCondition::parse(), length() or ratio()");
}

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_condition_parse, 0, 1, Adw\\BreakpointCondition, 0)
	ZEND_ARG_TYPE_INFO(0, expression, IS_STRING, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_BreakpointCondition, parse)
{
	zend_string *expression;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_PATH_STR(expression)
	ZEND_PARSE_PARAMETERS_END();
	adw_condition_wrap(return_value, adw_breakpoint_condition_parse(ZSTR_VAL(expression)));
}

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_condition_length, 0, 3, Adw\\BreakpointCondition, 0)
	ZEND_ARG_TYPE_INFO(0, type, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, unit, IS_LONG, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_BreakpointCondition, length)
{
	zend_long type, unit;
	double value;
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_LONG(type)
		Z_PARAM_DOUBLE(value)
		Z_PARAM_LONG(unit)
	ZEND_PARSE_PARAMETERS_END();
	if (type < ADW_BREAKPOINT_CONDITION_MIN_WIDTH || type > ADW_BREAKPOINT_CONDITION_MAX_HEIGHT) {
		zend_argument_value_error(1, "must be a valid breakpoint length type");
		RETURN_THROWS();
	}
	if (!zend_finite(value) || value < 0) {
		zend_argument_value_error(2, "must be finite and non-negative");
		RETURN_THROWS();
	}
	if (unit < ADW_LENGTH_UNIT_PX || unit > ADW_LENGTH_UNIT_SP) {
		zend_argument_value_error(3, "must be a valid length unit");
		RETURN_THROWS();
	}
	adw_condition_wrap(return_value, adw_breakpoint_condition_new_length(type, value, unit));
}

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_condition_ratio, 0, 3, Adw\\BreakpointCondition, 0)
	ZEND_ARG_TYPE_INFO(0, type, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, width, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, height, IS_LONG, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_BreakpointCondition, ratio)
{
	zend_long type, width, height;
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_LONG(type)
		Z_PARAM_LONG(width)
		Z_PARAM_LONG(height)
	ZEND_PARSE_PARAMETERS_END();
	if (type < ADW_BREAKPOINT_CONDITION_MIN_ASPECT_RATIO || type > ADW_BREAKPOINT_CONDITION_MAX_ASPECT_RATIO) {
		zend_argument_value_error(1, "must be a valid breakpoint ratio type");
		RETURN_THROWS();
	}
	if (width < 1 || width > G_MAXINT || height < 1 || height > G_MAXINT) {
		zend_value_error("Width and height must be positive integers within the GTK int range");
		RETURN_THROWS();
	}
	adw_condition_wrap(return_value, adw_breakpoint_condition_new_ratio(type, (int) width, (int) height));
}

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_condition_combine, 0, 1, Adw\\BreakpointCondition, 0)
	ZEND_ARG_OBJ_INFO(0, other, Adw\\BreakpointCondition, 0)
ZEND_END_ARG_INFO()

static void adw_condition_combine(INTERNAL_FUNCTION_PARAMETERS, bool conjunction)
{
	zval *other;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(other, adw_condition_ce)
	ZEND_PARSE_PARAMETERS_END();
	/* Both native constructors take ownership of their operands. */
	AdwBreakpointCondition *a = adw_breakpoint_condition_copy(adw_condition_from(Z_OBJ_P(ZEND_THIS))->value);
	AdwBreakpointCondition *b = adw_breakpoint_condition_copy(adw_condition_from(Z_OBJ_P(other))->value);
	adw_condition_wrap(return_value, conjunction
		? adw_breakpoint_condition_new_and(a, b) : adw_breakpoint_condition_new_or(a, b));
}

PHP_METHOD(Adw_BreakpointCondition, andWith)
{
	adw_condition_combine(INTERNAL_FUNCTION_PARAM_PASSTHRU, true);
}

PHP_METHOD(Adw_BreakpointCondition, orWith)
{
	adw_condition_combine(INTERNAL_FUNCTION_PARAM_PASSTHRU, false);
}

PHP_METHOD(Adw_BreakpointCondition, __toString)
{
	ZEND_PARSE_PARAMETERS_NONE();
	char *text = adw_breakpoint_condition_to_string(adw_condition_from(Z_OBJ_P(ZEND_THIS))->value);
	RETVAL_STRING(text);
	g_free(text);
}

static const zend_function_entry adw_condition_methods[] = {
	PHP_ME(Adw_BreakpointCondition, __construct, arginfo_condition_construct, ZEND_ACC_PRIVATE)
	PHP_ME(Adw_BreakpointCondition, parse, arginfo_condition_parse, ZEND_ACC_PUBLIC | ZEND_ACC_STATIC)
	PHP_ME(Adw_BreakpointCondition, length, arginfo_condition_length, ZEND_ACC_PUBLIC | ZEND_ACC_STATIC)
	PHP_ME(Adw_BreakpointCondition, ratio, arginfo_condition_ratio, ZEND_ACC_PUBLIC | ZEND_ACC_STATIC)
	PHP_ME(Adw_BreakpointCondition, andWith, arginfo_condition_combine, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_BreakpointCondition, orWith, arginfo_condition_combine, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_BreakpointCondition, __toString, arginfo_gtk4_get_string, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Adw\Breakpoint */

static zend_class_entry *adw_breakpoint_ce;

static AdwBreakpointCondition *adw_condition_argument(zval *value)
{
	if (Z_TYPE_P(value) == IS_OBJECT && Z_OBJCE_P(value) == adw_condition_ce) {
		return adw_breakpoint_condition_copy(adw_condition_from(Z_OBJ_P(value))->value);
	}
	if (Z_TYPE_P(value) != IS_STRING) {
		zend_argument_type_error(1, "must be of type Adw\\BreakpointCondition|string");
		return NULL;
	}
	AdwBreakpointCondition *parsed = memchr(Z_STRVAL_P(value), 0, Z_STRLEN_P(value)) ? NULL
		: adw_breakpoint_condition_parse(Z_STRVAL_P(value));
	if (!parsed) {
		zend_argument_value_error(1, "must be a valid breakpoint condition");
	}
	return parsed;
}

ZEND_BEGIN_ARG_INFO_EX(arginfo_adw_breakpoint_construct, 0, 0, 1)
	ZEND_ARG_OBJ_TYPE_MASK(0, condition, Adw\\BreakpointCondition, MAY_BE_STRING, NULL)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_Breakpoint, __construct)
{
	zval *condition;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(condition)
	ZEND_PARSE_PARAMETERS_END();

	AdwBreakpointCondition *parsed = adw_condition_argument(condition);
	if (!parsed) {
		RETURN_THROWS();
	}
	php_gtk4_construct(ZEND_THIS, "condition", parsed, NULL);
	adw_breakpoint_condition_free(parsed);
}

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_breakpoint_setter, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, target, G\\Object, 0)
	ZEND_ARG_TYPE_INFO(0, property, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_MIXED, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_Breakpoint, addSetter)
{
	zval *target, *value;
	zend_string *property;
	GValue converted = G_VALUE_INIT;
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(target, gtk4_object_ce)
		Z_PARAM_STR(property)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwBreakpoint, self);
	GTK4_FETCH_ARG(GObject, object, target);
	GParamSpec *spec = g_object_class_find_property(G_OBJECT_GET_CLASS(object), ZSTR_VAL(property));
	if (!spec || !(spec->flags & G_PARAM_READABLE) || !(spec->flags & G_PARAM_WRITABLE)
		|| (spec->flags & G_PARAM_CONSTRUCT_ONLY)) {
		zend_argument_value_error(2, "must name a readable and writable property");
		RETURN_THROWS();
	}
	g_value_init(&converted, spec->value_type);
	if (php_gtk4_zval_to_gvalue(value, &converted)) {
		if (g_param_value_validate(spec, &converted)) {
			zend_argument_value_error(3, "is outside the property range");
		} else {
			adw_breakpoint_add_setter(self, object, spec->name, &converted);
		}
	}
	g_value_unset(&converted);
}

PHP_METHOD(Adw_Breakpoint, getCondition)
{
	ZEND_PARSE_PARAMETERS_NONE();
	GTK4_FETCH(AdwBreakpoint, self);
	AdwBreakpointCondition *condition = adw_breakpoint_get_condition(self);
	if (!condition) {
		RETURN_NULL();
	}
	char *text = adw_breakpoint_condition_to_string(condition);
	RETVAL_STRING(text);
	g_free(text);
}

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_breakpoint_condition_object, 0, 0, Adw\\BreakpointCondition, 1)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_Breakpoint, getConditionObject)
{
	ZEND_PARSE_PARAMETERS_NONE();
	GTK4_FETCH(AdwBreakpoint, self);
	AdwBreakpointCondition *condition = adw_breakpoint_get_condition(self);
	if (!condition) {
		RETURN_NULL();
	}
	adw_condition_wrap(return_value, adw_breakpoint_condition_copy(condition));
}

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_breakpoint_set_condition, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_TYPE_MASK(0, value, Adw\\BreakpointCondition, MAY_BE_STRING, NULL)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_Breakpoint, setCondition)
{
	zval *value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwBreakpoint, self);
	AdwBreakpointCondition *parsed = adw_condition_argument(value);
	if (!parsed) {
		RETURN_THROWS();
	}
	adw_breakpoint_set_condition(self, parsed);
	adw_breakpoint_condition_free(parsed);
}

static const zend_function_entry adw_breakpoint_methods[] = {
	PHP_ME(Adw_Breakpoint, getCondition, arginfo_gtk4_get_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Breakpoint, getConditionObject, arginfo_breakpoint_condition_object, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Breakpoint, setCondition, arginfo_breakpoint_set_condition, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Breakpoint, __construct, arginfo_adw_breakpoint_construct, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Breakpoint, addSetter, arginfo_adw_breakpoint_setter, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_add_breakpoint, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, breakpoint, Adw\\Breakpoint, 0)
ZEND_END_ARG_INFO()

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

PHP_METHOD(Adw_Window, addBreakpoint)
{
	zval *value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(value, adw_breakpoint_ce)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwWindow, self);
	GTK4_FETCH_ARG(AdwBreakpoint, breakpoint, value);
	adw_window_add_breakpoint(self, g_object_ref(breakpoint));
}

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_adw_current_breakpoint, 0, 0, Adw\\Breakpoint, 1)
ZEND_END_ARG_INFO()

GTK4_METHOD_GET_OBJECT(Adw_Window, getCurrentBreakpoint, AdwWindow, adw_window_get_current_breakpoint)

static const zend_function_entry adw_window_methods[] = {
	PHP_ME(Adw_Window, getCurrentBreakpoint, arginfo_adw_current_breakpoint, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Window, addBreakpoint, arginfo_adw_add_breakpoint, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Window, setContent, arginfo_gtk4_set_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

GTK4_METHOD_SET_NULLABLE_WIDGET(Adw_ApplicationWindow, setContent, AdwApplicationWindow,
	adw_application_window_set_content)

PHP_METHOD(Adw_ApplicationWindow, addBreakpoint)
{
	zval *value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(value, adw_breakpoint_ce)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwApplicationWindow, self);
	GTK4_FETCH_ARG(AdwBreakpoint, breakpoint, value);
	adw_application_window_add_breakpoint(self, g_object_ref(breakpoint));
}

GTK4_METHOD_GET_OBJECT(Adw_ApplicationWindow, getCurrentBreakpoint, AdwApplicationWindow, adw_application_window_get_current_breakpoint)

static const zend_function_entry adw_application_window_methods[] = {
	PHP_ME(Adw_ApplicationWindow, getCurrentBreakpoint, arginfo_adw_current_breakpoint, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ApplicationWindow, addBreakpoint, arginfo_adw_add_breakpoint, ZEND_ACC_PUBLIC)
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

/* Consume the owned model reference and retain the item wrappers in the array. */
static void php_adw_model_snapshot(zval *return_value, GListModel *model)
{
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

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_get_double, 0, 0, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

#define ADW_GET_DOUBLE(cls, name, fn) \
	PHP_METHOD(Adw_##cls, name) \
	{ \
		ZEND_PARSE_PARAMETERS_NONE(); \
		GTK4_FETCH(Adw##cls, self); \
		RETURN_DOUBLE(fn(self)); \
	}

#define ADW_SET_NUMBER(cls, name, fn, type, parse, invalid) \
	PHP_METHOD(Adw_##cls, name) \
	{ \
		type value; \
		ZEND_PARSE_PARAMETERS_START(1, 1) \
			parse(value) \
		ZEND_PARSE_PARAMETERS_END(); \
		GTK4_FETCH(Adw##cls, self); \
		if (invalid) { \
			zend_argument_value_error(1, "is outside the allowed range"); \
			RETURN_THROWS(); \
		} \
		fn(self, value); \
	}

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
	php_adw_model_snapshot(return_value, adw_navigation_view_get_navigation_stack(self));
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

static zend_class_entry *adw_swipeable_ce;

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_snap_points, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_swipe_area, 0, 2, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, direction, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, isDrag, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ADW_GET_DOUBLE(Swipeable, getDistance, adw_swipeable_get_distance)
ADW_GET_DOUBLE(Swipeable, getProgress, adw_swipeable_get_progress)
ADW_GET_DOUBLE(Swipeable, getCancelProgress, adw_swipeable_get_cancel_progress)

PHP_METHOD(Adw_Swipeable, getSnapPoints)
{
	ZEND_PARSE_PARAMETERS_NONE();
	GTK4_FETCH(AdwSwipeable, self);
	int count = 0;
	double *points = adw_swipeable_get_snap_points(self, &count);
	array_init(return_value);
	for (int i = 0; i < count; i++) {
		add_next_index_double(return_value, points[i]);
	}
	g_free(points);
}

PHP_METHOD(Adw_Swipeable, getSwipeArea)
{
	zend_long direction;
	bool drag;
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(direction)
		Z_PARAM_BOOL(drag)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwSwipeable, self);
	if (direction != ADW_NAVIGATION_DIRECTION_BACK && direction != ADW_NAVIGATION_DIRECTION_FORWARD) {
		zend_argument_value_error(1, "must be a valid navigation direction");
		RETURN_THROWS();
	}
	GdkRectangle rect = {0};
	adw_swipeable_get_swipe_area(self, (AdwNavigationDirection) direction, drag, &rect);
	array_init(return_value);
	add_assoc_long(return_value, "x", rect.x);
	add_assoc_long(return_value, "y", rect.y);
	add_assoc_long(return_value, "width", rect.width);
	add_assoc_long(return_value, "height", rect.height);
}

static const zend_function_entry adw_swipeable_methods[] = {
	PHP_ABSTRACT_ME(Adw_Swipeable, getDistance, arginfo_adw_get_double)
	PHP_ABSTRACT_ME(Adw_Swipeable, getProgress, arginfo_adw_get_double)
	PHP_ABSTRACT_ME(Adw_Swipeable, getCancelProgress, arginfo_adw_get_double)
	PHP_ABSTRACT_ME(Adw_Swipeable, getSnapPoints, arginfo_snap_points)
	PHP_ABSTRACT_ME(Adw_Swipeable, getSwipeArea, arginfo_swipe_area)
	PHP_FE_END
};

#define ADW_SWIPEABLE_METHODS \
	PHP_ME(Adw_Swipeable, getDistance, arginfo_adw_get_double, ZEND_ACC_PUBLIC) \
	PHP_ME(Adw_Swipeable, getProgress, arginfo_adw_get_double, ZEND_ACC_PUBLIC) \
	PHP_ME(Adw_Swipeable, getCancelProgress, arginfo_adw_get_double, ZEND_ACC_PUBLIC) \
	PHP_ME(Adw_Swipeable, getSnapPoints, arginfo_snap_points, ZEND_ACC_PUBLIC) \
	PHP_ME(Adw_Swipeable, getSwipeArea, arginfo_swipe_area, ZEND_ACC_PUBLIC)

static const zend_function_entry adw_navigation_view_methods[] = {
	ADW_SWIPEABLE_METHODS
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

ADW_SET_NUMBER(NavigationSplitView, setSidebarWidthUnit, adw_navigation_split_view_set_sidebar_width_unit,
	zend_long, Z_PARAM_LONG, value < ADW_LENGTH_UNIT_PX || value > ADW_LENGTH_UNIT_SP)

ADW_GET_DOUBLE(NavigationSplitView, getMinSidebarWidth, adw_navigation_split_view_get_min_sidebar_width)

ADW_SET_NUMBER(NavigationSplitView, setMinSidebarWidth, adw_navigation_split_view_set_min_sidebar_width,
	double, Z_PARAM_DOUBLE, !zend_finite(value) || value < 0)

ADW_GET_DOUBLE(NavigationSplitView, getMaxSidebarWidth, adw_navigation_split_view_get_max_sidebar_width)

ADW_SET_NUMBER(NavigationSplitView, setMaxSidebarWidth, adw_navigation_split_view_set_max_sidebar_width,
	double, Z_PARAM_DOUBLE, !zend_finite(value) || value < 0)

ADW_GET_DOUBLE(NavigationSplitView, getSidebarWidthFraction, adw_navigation_split_view_get_sidebar_width_fraction)

ADW_SET_NUMBER(NavigationSplitView, setSidebarWidthFraction, adw_navigation_split_view_set_sidebar_width_fraction,
	double, Z_PARAM_DOUBLE, !zend_finite(value) || value < 0 || value > 1)

static const zend_function_entry adw_navigation_split_view_methods[] = {
	PHP_ME(Adw_NavigationSplitView, setSidebarWidthFraction, arginfo_gtk4_set_double, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_NavigationSplitView, getSidebarWidthFraction, arginfo_adw_get_double, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_NavigationSplitView, setMaxSidebarWidth, arginfo_gtk4_set_double, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_NavigationSplitView, getMaxSidebarWidth, arginfo_adw_get_double, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_NavigationSplitView, setMinSidebarWidth, arginfo_gtk4_set_double, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_NavigationSplitView, getMinSidebarWidth, arginfo_adw_get_double, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_NavigationSplitView, setSidebarWidthUnit, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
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

ADW_SET_NUMBER(OverlaySplitView, setSidebarWidthUnit, adw_overlay_split_view_set_sidebar_width_unit,
	zend_long, Z_PARAM_LONG, value < ADW_LENGTH_UNIT_PX || value > ADW_LENGTH_UNIT_SP)

ADW_GET_DOUBLE(OverlaySplitView, getMinSidebarWidth, adw_overlay_split_view_get_min_sidebar_width)

ADW_SET_NUMBER(OverlaySplitView, setMinSidebarWidth, adw_overlay_split_view_set_min_sidebar_width,
	double, Z_PARAM_DOUBLE, !zend_finite(value) || value < 0)

ADW_GET_DOUBLE(OverlaySplitView, getMaxSidebarWidth, adw_overlay_split_view_get_max_sidebar_width)

ADW_SET_NUMBER(OverlaySplitView, setMaxSidebarWidth, adw_overlay_split_view_set_max_sidebar_width,
	double, Z_PARAM_DOUBLE, !zend_finite(value) || value < 0)

ADW_GET_DOUBLE(OverlaySplitView, getSidebarWidthFraction, adw_overlay_split_view_get_sidebar_width_fraction)

ADW_SET_NUMBER(OverlaySplitView, setSidebarWidthFraction, adw_overlay_split_view_set_sidebar_width_fraction,
	double, Z_PARAM_DOUBLE, !zend_finite(value) || value < 0 || value > 1)

ADW_SET_NUMBER(OverlaySplitView, setSidebarPosition, adw_overlay_split_view_set_sidebar_position,
	zend_long, Z_PARAM_LONG, value != GTK_PACK_START && value != GTK_PACK_END)

static const zend_function_entry adw_overlay_split_view_methods[] = {
	ADW_SWIPEABLE_METHODS
	PHP_ME(Adw_OverlaySplitView, setSidebarPosition, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_OverlaySplitView, setSidebarWidthFraction, arginfo_gtk4_set_double, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_OverlaySplitView, getSidebarWidthFraction, arginfo_adw_get_double, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_OverlaySplitView, setMaxSidebarWidth, arginfo_gtk4_set_double, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_OverlaySplitView, getMaxSidebarWidth, arginfo_adw_get_double, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_OverlaySplitView, setMinSidebarWidth, arginfo_gtk4_set_double, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_OverlaySplitView, getMinSidebarWidth, arginfo_adw_get_double, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_OverlaySplitView, setSidebarWidthUnit, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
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

static zend_class_entry *adw_view_stack_ce, *adw_view_stack_page_ce;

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

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_model_snapshot, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_ViewStack, getPages)
{
	ZEND_PARSE_PARAMETERS_NONE();
	GTK4_FETCH(AdwViewStack, self);
	php_adw_model_snapshot(return_value, G_LIST_MODEL(adw_view_stack_get_pages(self)));
}

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_adw_pages_model, 0, 0, Adw\\ViewStackPages, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_ViewStack, getPagesModel)
{
	ZEND_PARSE_PARAMETERS_NONE();
	GTK4_FETCH(AdwViewStack, self);
	GtkSelectionModel *model = adw_view_stack_get_pages(self);
	php_gtk4_object_wrap(return_value, G_OBJECT(model));
	/* The native pages model only borrows its stack. */
	zend_update_property(Z_OBJCE_P(return_value), Z_OBJ_P(return_value), ZEND_STRL("stack"), ZEND_THIS);
	g_object_unref(model);
}

/* Adw\ViewStackPages */

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_adw_pages_item, 0, 1, Adw\\ViewStackPage, 1)
	ZEND_ARG_TYPE_INFO(0, index, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_adw_pages_selected, 0, 0, Adw\\ViewStackPage, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_pages_select, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, page, Adw\\ViewStackPage, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_ViewStackPages, __construct)
{
	zend_throw_error(NULL, "Use ViewStack::getPagesModel()");
}

PHP_METHOD(Adw_ViewStackPages, getNItems)
{
	ZEND_PARSE_PARAMETERS_NONE();
	GTK4_FETCH(AdwViewStackPages, self);
	RETURN_LONG(g_list_model_get_n_items(G_LIST_MODEL(self)));
}

PHP_METHOD(Adw_ViewStackPages, getItem)
{
	zend_long index;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(index)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwViewStackPages, self);
	if (index < 0 || index >= g_list_model_get_n_items(G_LIST_MODEL(self))) {
		RETURN_NULL();
	}
	GObject *item = g_list_model_get_item(G_LIST_MODEL(self), (guint) index);
	php_gtk4_object_wrap(return_value, item);
	g_object_unref(item);
}

GTK4_METHOD_GET_OBJECT(Adw_ViewStackPages, getSelectedPage, AdwViewStackPages, adw_view_stack_pages_get_selected_page)

PHP_METHOD(Adw_ViewStackPages, setSelectedPage)
{
	zval *value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(value, adw_view_stack_page_ce)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwViewStackPages, self);
	GTK4_FETCH_ARG(AdwViewStackPage, page, value);
	GListModel *model = G_LIST_MODEL(self);
	guint count = g_list_model_get_n_items(model);
	for (guint i = 0; i < count; i++) {
		g_autoptr(AdwViewStackPage) candidate = g_list_model_get_item(model, i);
		if (candidate == page) {
			adw_view_stack_pages_set_selected_page(self, page);
			return;
		}
	}
	zend_argument_value_error(1, "must belong to this stack");
	RETURN_THROWS();
}

static const zend_function_entry adw_view_stack_pages_methods[] = {
	PHP_ME(Adw_ViewStackPages, __construct, arginfo_adw_style_manager___construct, ZEND_ACC_PRIVATE)
	PHP_ME(Adw_ViewStackPages, getNItems, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ViewStackPages, getItem, arginfo_adw_pages_item, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ViewStackPages, getSelectedPage, arginfo_adw_pages_selected, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ViewStackPages, setSelectedPage, arginfo_adw_pages_select, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

static const zend_function_entry adw_view_stack_methods[] = {
	PHP_ME(Adw_ViewStack, getPagesModel, arginfo_adw_pages_model, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ViewStack, getPages, arginfo_adw_model_snapshot, ZEND_ACC_PUBLIC)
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

ADW_SET_NUMBER(ViewSwitcher, setPolicy, adw_view_switcher_set_policy,
	zend_long, Z_PARAM_LONG, value < ADW_VIEW_SWITCHER_POLICY_NARROW || value > ADW_VIEW_SWITCHER_POLICY_WIDE)

static const zend_function_entry adw_view_switcher_methods[] = {
	PHP_ME(Adw_ViewSwitcher, setPolicy, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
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

ADW_SET_NUMBER(Dialog, setContentWidth, adw_dialog_set_content_width,
	zend_long, Z_PARAM_LONG, value < -1 || value > G_MAXINT)

ADW_SET_NUMBER(Dialog, setContentHeight, adw_dialog_set_content_height,
	zend_long, Z_PARAM_LONG, value < -1 || value > G_MAXINT)

ADW_SET_NUMBER(Dialog, setPresentationMode, adw_dialog_set_presentation_mode,
	zend_long, Z_PARAM_LONG, value < ADW_DIALOG_AUTO || value > ADW_DIALOG_BOTTOM_SHEET)

PHP_METHOD(Adw_Dialog, addBreakpoint)
{
	zval *value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(value, adw_breakpoint_ce)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwDialog, self);
	GTK4_FETCH_ARG(AdwBreakpoint, breakpoint, value);
	adw_dialog_add_breakpoint(self, g_object_ref(breakpoint));
}

GTK4_METHOD_GET_OBJECT(Adw_Dialog, getCurrentBreakpoint, AdwDialog, adw_dialog_get_current_breakpoint)

static const zend_function_entry adw_dialog_methods[] = {
	PHP_ME(Adw_Dialog, getCurrentBreakpoint, arginfo_adw_current_breakpoint, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Dialog, addBreakpoint, arginfo_adw_add_breakpoint, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Dialog, setPresentationMode, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Dialog, setContentHeight, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Dialog, setContentWidth, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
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

/* Zend path string parsers reject embedded NULs before libadwaita sees the strings. */
PHP_METHOD(Adw_AlertDialog, addResponse)
{
	zend_string *id;
	zend_string *label;
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_PATH_STR(id)
		Z_PARAM_PATH_STR(label)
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
		Z_PARAM_PATH_STR(id)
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
		Z_PARAM_PATH_STR(id)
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
PHP_METHOD(Adw_AlertDialog, setDefaultResponse)
{
	zend_string *id;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_PATH_STR_OR_NULL(id)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwAlertDialog, self);
	if (id) {
		adw_alert_dialog_set_default_response(self, ZSTR_VAL(id));
		return;
	}
	zval value;
	ZVAL_NULL(&value);
	if (!php_gtk4_set_property(G_OBJECT(self), "default-response", &value)) {
		RETURN_THROWS();
	}
}

PHP_METHOD(Adw_AlertDialog, setCloseResponse)
{
	zend_string *id;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_PATH_STR(id)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwAlertDialog, self);
	adw_alert_dialog_set_close_response(self, ZSTR_VAL(id));
}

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
		Z_PARAM_PATH_STR(id)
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
		Z_PARAM_PATH_STR(id)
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
		Z_PARAM_PATH_STR(id)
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
		Z_PARAM_PATH_STR(id)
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
		Z_PARAM_PATH_STR(id)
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
		Z_PARAM_PATH_STR(id)
		Z_PARAM_PATH_STR(label)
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

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_alert_responses, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, responses, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_AlertDialog, addResponses)
{
	HashTable *responses;
	zend_string *key;
	zend_ulong index;
	zval *label;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ARRAY_HT(responses)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwAlertDialog, self);

	/* Validate all entries before modifying the dialog. PHP also converts numeric keys to integers. */
	ZEND_HASH_FOREACH_KEY_VAL(responses, index, key, label) {
		ZVAL_DEREF(label);
		if (Z_TYPE_P(label) != IS_STRING || Z_STRLEN_P(label) != strlen(Z_STRVAL_P(label))) {
			zend_argument_type_error(1, "must contain string labels without NUL bytes");
			RETURN_THROWS();
		}
		zend_string *id = key ? key : zend_long_to_str((zend_long) index);
		bool invalid = ZSTR_LEN(id) != strlen(ZSTR_VAL(id))
			|| adw_alert_dialog_has_response(self, ZSTR_VAL(id));
		if (!key) {
			zend_string_release(id);
		}
		if (invalid) {
			zend_argument_value_error(1, "contains a duplicate response ID or a NUL byte");
			RETURN_THROWS();
		}
	} ZEND_HASH_FOREACH_END();

	ZEND_HASH_FOREACH_KEY_VAL(responses, index, key, label) {
		ZVAL_DEREF(label);
		zend_string *id = key ? key : zend_long_to_str((zend_long) index);
		adw_alert_dialog_add_response(self, ZSTR_VAL(id), Z_STRVAL_P(label));
		if (!key) {
			zend_string_release(id);
		}
	} ZEND_HASH_FOREACH_END();
}

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_alert_format, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, format, IS_STRING, 0)
	ZEND_ARG_VARIADIC_TYPE_INFO(0, values, IS_MIXED, 0)
ZEND_END_ARG_INFO()

/* PHP owns the format string and its variadic types. Never pass them to C varargs. */
static void php_adw_alert_format(INTERNAL_FUNCTION_PARAMETERS, bool heading, bool markup)
{
	zend_string *format;
	zval *args, function, result;
	int count;
	ZEND_PARSE_PARAMETERS_START(1, -1)
		Z_PARAM_STR(format)
		Z_PARAM_VARIADIC('*', args, count)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwAlertDialog, self);

	zval *params = safe_emalloc(count + 1, sizeof(zval), 0);
	ZVAL_STR_COPY(&params[0], format);
	int used = 1;
	ZVAL_UNDEF(&result);
	for (int i = 0; i < count; i++) {
		zval *arg = &args[i];
		ZVAL_DEREF(arg);
		if (markup && (Z_TYPE_P(arg) == IS_STRING || Z_TYPE_P(arg) == IS_OBJECT)) {
			zend_string *str = zval_try_get_string(arg);
			if (!str) {
				goto cleanup;
			}
			char *escaped = g_markup_escape_text(ZSTR_VAL(str), ZSTR_LEN(str));
			zend_string_release(str);
			ZVAL_STRING(&params[used], escaped);
			g_free(escaped);
		} else {
			ZVAL_COPY(&params[used], arg);
		}
		used++;
	}
	ZVAL_STRING(&function, "sprintf");
	call_user_function(NULL, NULL, &function, &result, used, params);
	zval_ptr_dtor(&function);
	if (!EG(exception) && Z_TYPE(result) == IS_STRING) {
		const char *text = Z_STRVAL(result);
		if (!g_utf8_validate(text, Z_STRLEN(result), NULL) ||
			(markup && !pango_parse_markup(text, -1, 0, NULL, NULL, NULL, NULL))) {
			zend_value_error("Invalid UTF-8 or Pango markup in formatted text");
			goto cleanup;
		}
		g_object_freeze_notify(G_OBJECT(self));
		if (heading) {
			adw_alert_dialog_set_heading_use_markup(self, markup);
			adw_alert_dialog_set_heading(self, text);
		} else {
			adw_alert_dialog_set_body_use_markup(self, markup);
			adw_alert_dialog_set_body(self, text);
		}
		g_object_thaw_notify(G_OBJECT(self));
	} else if (!EG(exception)) {
		zend_throw_error(NULL, "Could not format dialog text with sprintf()");
	}
cleanup:
	zval_ptr_dtor(&result);
	for (int i = 0; i < used; i++) {
		zval_ptr_dtor(&params[i]);
	}
	efree(params);
}

PHP_METHOD(Adw_AlertDialog, formatBody)
{
	php_adw_alert_format(INTERNAL_FUNCTION_PARAM_PASSTHRU, false, false);
}

PHP_METHOD(Adw_AlertDialog, formatHeading)
{
	php_adw_alert_format(INTERNAL_FUNCTION_PARAM_PASSTHRU, true, false);
}

PHP_METHOD(Adw_AlertDialog, formatBodyMarkup)
{
	php_adw_alert_format(INTERNAL_FUNCTION_PARAM_PASSTHRU, false, true);
}

PHP_METHOD(Adw_AlertDialog, formatHeadingMarkup)
{
	php_adw_alert_format(INTERNAL_FUNCTION_PARAM_PASSTHRU, true, true);
}

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_alert_choose, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, parent, Gtk\\Widget, 1)
	ZEND_ARG_TYPE_INFO(0, callback, IS_CALLABLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_alert_choose_finish, 0, 1, IS_STRING, 0)
	ZEND_ARG_OBJ_INFO(0, result, Gio\\AsyncResult, 0)
ZEND_END_ARG_INFO()

/* Reuse the signal marshaller so request shutdown also releases pending PHP callbacks. */
static void php_adw_choice_ready(GObject *source, GAsyncResult *result, gpointer data)
{
	GClosure *closure = data;
	GValue args[2] = { G_VALUE_INIT, G_VALUE_INIT };
	g_object_set_data(source, "php-gtk4-choice-pending", NULL);
	g_value_init(&args[0], ADW_TYPE_ALERT_DIALOG);
	g_value_set_object(&args[0], source);
	g_value_init(&args[1], G_TYPE_TASK);
	g_value_set_object(&args[1], result);
	g_closure_invoke(closure, NULL, 2, args, NULL);
	g_value_unset(&args[1]);
	g_value_unset(&args[0]);
	g_closure_unref(closure);
}

PHP_METHOD(Adw_AlertDialog, choose)
{
	zval *parent;
	zend_fcall_info fci;
	zend_fcall_info_cache fcc;
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(parent, gtk4_widget_ce)
		Z_PARAM_FUNC(fci, fcc)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwAlertDialog, self);
	GtkWidget *widget = parent ? (GtkWidget *) php_gtk4_fetch(parent) : NULL;
	if (parent && !widget) {
		RETURN_THROWS();
	}
	if (g_object_get_data(G_OBJECT(self), "php-gtk4-choice-pending")) {
		zend_throw_error(NULL, "This dialog already has a pending choice");
		RETURN_THROWS();
	}
	GClosure *closure = php_gtk4_closure_new(&fci.function_name, NULL, 0);
	g_closure_ref(closure);
	g_closure_sink(closure);
	g_object_set_data(G_OBJECT(self), "php-gtk4-choice-pending", GINT_TO_POINTER(1));
	adw_alert_dialog_choose(self, widget, NULL, php_adw_choice_ready, closure);
}

PHP_METHOD(Adw_AlertDialog, chooseFinish)
{
	zval *value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(value, gtk4_async_result_ce)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwAlertDialog, self);
	GTK4_FETCH_ARG(GAsyncResult, result, value);
	if (!g_task_is_valid(result, self) || !g_async_result_is_tagged(result, adw_alert_dialog_choose)
		|| g_object_get_data(G_OBJECT(result), "php-gtk4-choice-consumed")) {
		zend_argument_value_error(1, "must be an unused result from this dialog");
		RETURN_THROWS();
	}
	g_object_set_data(G_OBJECT(result), "php-gtk4-choice-consumed", GINT_TO_POINTER(1));
	const char *response = adw_alert_dialog_choose_finish(self, result);
	if (!response) {
		zend_throw_error(NULL, "No response was returned");
		RETURN_THROWS();
	}
	RETURN_STRING(response);
}

static const zend_function_entry adw_alert_dialog_methods[] = {
	PHP_ME(Adw_AlertDialog, choose, arginfo_adw_alert_choose, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AlertDialog, chooseFinish, arginfo_adw_alert_choose_finish, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AlertDialog, addResponses, arginfo_adw_alert_responses, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AlertDialog, formatBody, arginfo_adw_alert_format, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AlertDialog, formatHeading, arginfo_adw_alert_format, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AlertDialog, formatBodyMarkup, arginfo_adw_alert_format, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_AlertDialog, formatHeadingMarkup, arginfo_adw_alert_format, ZEND_ACC_PUBLIC)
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

ADW_SET_NUMBER(AboutDialog, setLicenseType, adw_about_dialog_set_license_type,
	zend_long, Z_PARAM_LONG, !php_adw_valid_license(value))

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
	PHP_ME(Adw_AboutDialog, setLicenseType, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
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

ADW_SET_NUMBER(ExpanderRow, setTitleLines, adw_expander_row_set_title_lines,
	zend_long, Z_PARAM_LONG, value < 0 || value > G_MAXINT)

ADW_SET_NUMBER(ExpanderRow, setSubtitleLines, adw_expander_row_set_subtitle_lines,
	zend_long, Z_PARAM_LONG, value < 0 || value > G_MAXINT)

static const zend_function_entry adw_expander_row_methods[] = {
	PHP_ME(Adw_ExpanderRow, setSubtitleLines, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ExpanderRow, setTitleLines, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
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

ADW_GET_DOUBLE(SpinRow, getValue, adw_spin_row_get_value)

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

ADW_SET_NUMBER(SpinRow, setDigits, adw_spin_row_set_digits,
	zend_long, Z_PARAM_LONG, value < 0 || value > 20)

ADW_SET_NUMBER(SpinRow, setClimbRate, adw_spin_row_set_climb_rate,
	double, Z_PARAM_DOUBLE, !zend_finite(value) || value < 0)

ADW_SET_NUMBER(SpinRow, setValue, adw_spin_row_set_value,
	double, Z_PARAM_DOUBLE, !zend_finite(value))

ADW_SET_NUMBER(SpinRow, setUpdatePolicy, adw_spin_row_set_update_policy,
	zend_long, Z_PARAM_LONG, value != GTK_UPDATE_ALWAYS && value != GTK_UPDATE_IF_VALID)

ADW_GET_DOUBLE(SpinRow, getClimbRate, adw_spin_row_get_climb_rate)

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_spin_row_get_step_increment, 0, 0, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_SpinRow, getStepIncrement)
{
	ZEND_PARSE_PARAMETERS_NONE();
	GTK4_FETCH(AdwSpinRow, self);
	RETURN_DOUBLE(gtk_adjustment_get_step_increment(adw_spin_row_get_adjustment(self)));
}

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_adw_spin_adjustment, 0, 0, Gtk\\Adjustment, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_spin_set_adjustment, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, value, Gtk\\Adjustment, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_adw_spin_configure, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, adjustment, Gtk\\Adjustment, 1)
	ZEND_ARG_TYPE_INFO(0, climbRate, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, digits, IS_LONG, 0)
ZEND_END_ARG_INFO()

GTK4_METHOD_GET_OBJECT(Adw_SpinRow, getAdjustment, AdwSpinRow, adw_spin_row_get_adjustment)
GTK4_METHOD_SET_NULLABLE_OBJECT(Adw_SpinRow, setAdjustment, AdwSpinRow,
	adw_spin_row_set_adjustment, gtk_adjustment_ce, GtkAdjustment)

PHP_METHOD(Adw_SpinRow, configure)
{
	zval *value;
	double rate;
	zend_long digits;
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(value, gtk_adjustment_ce)
		Z_PARAM_DOUBLE(rate)
		Z_PARAM_LONG(digits)
	ZEND_PARSE_PARAMETERS_END();
	if (!zend_finite(rate) || rate < 0) {
		zend_argument_value_error(2, "must be finite and non-negative");
		RETURN_THROWS();
	}
	if (digits < 0 || digits > 20) {
		zend_argument_value_error(3, "must be between 0 and 20");
		RETURN_THROWS();
	}
	GTK4_FETCH(AdwSpinRow, self);
	GtkAdjustment *adjustment = value ? (GtkAdjustment *) php_gtk4_fetch(value) : NULL;
	if (value && !adjustment) {
		RETURN_THROWS();
	}
	adw_spin_row_configure(self, adjustment, rate, digits);
}

static const zend_function_entry adw_spin_row_methods[] = {
	PHP_ME(Adw_SpinRow, getAdjustment, arginfo_adw_spin_adjustment, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SpinRow, setAdjustment, arginfo_adw_spin_set_adjustment, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SpinRow, configure, arginfo_adw_spin_configure, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SpinRow, getStepIncrement, arginfo_adw_spin_row_get_step_increment, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SpinRow, getClimbRate, arginfo_adw_get_double, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SpinRow, setUpdatePolicy, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SpinRow, setValue, arginfo_gtk4_set_double, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SpinRow, setClimbRate, arginfo_gtk4_set_double, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SpinRow, setDigits, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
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
	PHP_ME(Adw_SpinRow, getValue, arginfo_adw_get_double, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SpinRow, setRange, arginfo_adw_spin_row_set_range, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Adw\ComboRow */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_combo_items, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, items, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_ComboRow, setItems)
{
	HashTable *items;
	zval *item;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ARRAY_HT(items)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwComboRow, self);
	GtkStringList *list = gtk_string_list_new(NULL);
	ZEND_HASH_FOREACH_VAL(items, item) {
		ZVAL_DEREF(item);
		if (Z_TYPE_P(item) != IS_STRING || !g_utf8_validate(Z_STRVAL_P(item), Z_STRLEN_P(item), NULL)) {
			g_object_unref(list);
			zend_argument_value_error(1, "must contain only valid UTF-8 strings without null bytes");
			RETURN_THROWS();
		}
		gtk_string_list_append(list, Z_STRVAL_P(item));
	} ZEND_HASH_FOREACH_END();
	adw_combo_row_set_model(self, G_LIST_MODEL(list));
	g_object_unref(list);
}

PHP_METHOD(Adw_ComboRow, getSelectedItem)
{
	ZEND_PARSE_PARAMETERS_NONE();
	GTK4_FETCH(AdwComboRow, self);
	GObject *item = adw_combo_row_get_selected_item(self);
	if (!GTK_IS_STRING_OBJECT(item)) {
		RETURN_NULL();
	}
	RETURN_STRING(gtk_string_object_get_string(GTK_STRING_OBJECT(item)));
}

PHP_METHOD(Adw_ComboRow, setSelected)
{
	zend_long value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(value)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwComboRow, self);
	GListModel *model = adw_combo_row_get_model(self);
	if (!model || value < 0 || value >= g_list_model_get_n_items(model)) {
		zend_argument_value_error(1, "must refer to an existing item");
		RETURN_THROWS();
	}
	adw_combo_row_set_selected(self, (guint) value);
}

#if ADW_CHECK_VERSION(1, 6, 0)
PHP_METHOD(Adw_ComboRow, setSearchMatchMode)
{
	zend_long value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(value)
	ZEND_PARSE_PARAMETERS_END();
	if (value < GTK_STRING_FILTER_MATCH_MODE_EXACT || value > GTK_STRING_FILTER_MATCH_MODE_PREFIX) {
		zend_argument_value_error(1, "must be a valid string filter match mode");
		RETURN_THROWS();
	}
	GTK4_FETCH(AdwComboRow, self);
	adw_combo_row_set_search_match_mode(self, (GtkStringFilterMatchMode) value);
}
#endif

GTK4_METHOD_GET_LONG(Adw_ComboRow, getSelected, AdwComboRow, adw_combo_row_get_selected)
GTK4_METHOD_SET_BOOL(Adw_ComboRow, setUseSubtitle, AdwComboRow, adw_combo_row_set_use_subtitle)
GTK4_METHOD_GET_BOOL(Adw_ComboRow, getUseSubtitle, AdwComboRow, adw_combo_row_get_use_subtitle)
GTK4_METHOD_SET_BOOL(Adw_ComboRow, setEnableSearch, AdwComboRow, adw_combo_row_set_enable_search)
GTK4_METHOD_GET_BOOL(Adw_ComboRow, getEnableSearch, AdwComboRow, adw_combo_row_get_enable_search)
#if ADW_CHECK_VERSION(1, 6, 0)
GTK4_METHOD_GET_LONG(Adw_ComboRow, getSearchMatchMode, AdwComboRow, adw_combo_row_get_search_match_mode)
#endif

static const zend_function_entry adw_combo_row_methods[] = {
	PHP_ME(Adw_ComboRow, setItems, arginfo_combo_items, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ComboRow, getSelectedItem, arginfo_gtk4_get_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ComboRow, setSelected, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ComboRow, getSelected, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ComboRow, setUseSubtitle, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ComboRow, getUseSubtitle, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ComboRow, setEnableSearch, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ComboRow, getEnableSearch, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
#if ADW_CHECK_VERSION(1, 6, 0)
	PHP_ME(Adw_ComboRow, setSearchMatchMode, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
#endif
#if ADW_CHECK_VERSION(1, 6, 0)
	PHP_ME(Adw_ComboRow, getSearchMatchMode, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
#endif
	PHP_FE_END
};

/* Adw\SplitButton */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_split_set_popover, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, value, Gtk\\Popover, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_split_get_popover, 0, 0, Gtk\\Popover, 1)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_SplitButton, setDirection)
{
	zend_long value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(value)
	ZEND_PARSE_PARAMETERS_END();
	if (value < GTK_ARROW_UP || value > GTK_ARROW_NONE) {
		zend_argument_value_error(1, "must be a valid Gtk arrow type");
		RETURN_THROWS();
	}
	GTK4_FETCH(AdwSplitButton, self);
	adw_split_button_set_direction(self, (GtkArrowType) value);
}

GTK4_METHOD_SET_NULLABLE_OBJECT(Adw_SplitButton, setPopover, AdwSplitButton, adw_split_button_set_popover,
	gtk4_popover_ce, GtkPopover)
GTK4_METHOD_GET_OBJECT(Adw_SplitButton, getPopover, AdwSplitButton, adw_split_button_get_popover)
GTK4_METHOD_VOID(Adw_SplitButton, popup, AdwSplitButton, adw_split_button_popup)
GTK4_METHOD_VOID(Adw_SplitButton, popdown, AdwSplitButton, adw_split_button_popdown)
GTK4_METHOD_SET_STRING(Adw_SplitButton, setLabel, AdwSplitButton, adw_split_button_set_label)
GTK4_METHOD_GET_NULLABLE_STRING(Adw_SplitButton, getLabel, AdwSplitButton, adw_split_button_get_label)
GTK4_METHOD_SET_STRING(Adw_SplitButton, setIconName, AdwSplitButton, adw_split_button_set_icon_name)
GTK4_METHOD_GET_NULLABLE_STRING(Adw_SplitButton, getIconName, AdwSplitButton, adw_split_button_get_icon_name)
GTK4_METHOD_SET_BOOL(Adw_SplitButton, setUseUnderline, AdwSplitButton, adw_split_button_set_use_underline)
GTK4_METHOD_GET_BOOL(Adw_SplitButton, getUseUnderline, AdwSplitButton, adw_split_button_get_use_underline)
GTK4_METHOD_SET_NULLABLE_WIDGET(Adw_SplitButton, setChild, AdwSplitButton, adw_split_button_set_child)
GTK4_METHOD_GET_OBJECT(Adw_SplitButton, getChild, AdwSplitButton, adw_split_button_get_child)
GTK4_METHOD_SET_BOOL(Adw_SplitButton, setCanShrink, AdwSplitButton, adw_split_button_set_can_shrink)
GTK4_METHOD_GET_BOOL(Adw_SplitButton, getCanShrink, AdwSplitButton, adw_split_button_get_can_shrink)
GTK4_METHOD_SET_STRING(Adw_SplitButton, setDropdownTooltip, AdwSplitButton, adw_split_button_set_dropdown_tooltip)
GTK4_METHOD_GET_STRING(Adw_SplitButton, getDropdownTooltip, AdwSplitButton, adw_split_button_get_dropdown_tooltip)
GTK4_METHOD_GET_LONG(Adw_SplitButton, getDirection, AdwSplitButton, adw_split_button_get_direction)

static const zend_function_entry adw_split_button_methods[] = {
	PHP_ME(Adw_SplitButton, setPopover, arginfo_split_set_popover, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SplitButton, getPopover, arginfo_split_get_popover, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SplitButton, popup, arginfo_gtk4_void, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SplitButton, popdown, arginfo_gtk4_void, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SplitButton, setLabel, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SplitButton, getLabel, arginfo_gtk4_get_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SplitButton, setIconName, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SplitButton, getIconName, arginfo_gtk4_get_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SplitButton, setUseUnderline, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SplitButton, getUseUnderline, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SplitButton, setChild, arginfo_gtk4_set_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SplitButton, getChild, arginfo_gtk4_get_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SplitButton, setCanShrink, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SplitButton, getCanShrink, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SplitButton, setDropdownTooltip, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SplitButton, getDropdownTooltip, arginfo_gtk4_get_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SplitButton, setDirection, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SplitButton, getDirection, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

#if ADW_CHECK_VERSION(1, 7, 0)
/* Adw\Toggle */

GTK4_METHOD_SET_NULLABLE_STRING(Adw_Toggle, setName, AdwToggle, adw_toggle_set_name)
GTK4_METHOD_GET_NULLABLE_STRING(Adw_Toggle, getName, AdwToggle, adw_toggle_get_name)
GTK4_METHOD_SET_NULLABLE_STRING(Adw_Toggle, setLabel, AdwToggle, adw_toggle_set_label)
GTK4_METHOD_GET_NULLABLE_STRING(Adw_Toggle, getLabel, AdwToggle, adw_toggle_get_label)
GTK4_METHOD_SET_NULLABLE_STRING(Adw_Toggle, setIconName, AdwToggle, adw_toggle_set_icon_name)
GTK4_METHOD_GET_NULLABLE_STRING(Adw_Toggle, getIconName, AdwToggle, adw_toggle_get_icon_name)
GTK4_METHOD_SET_BOOL(Adw_Toggle, setUseUnderline, AdwToggle, adw_toggle_set_use_underline)
GTK4_METHOD_GET_BOOL(Adw_Toggle, getUseUnderline, AdwToggle, adw_toggle_get_use_underline)
GTK4_METHOD_SET_STRING(Adw_Toggle, setTooltip, AdwToggle, adw_toggle_set_tooltip)
GTK4_METHOD_GET_STRING(Adw_Toggle, getTooltip, AdwToggle, adw_toggle_get_tooltip)
#if ADW_CHECK_VERSION(1, 9, 0)
GTK4_METHOD_SET_STRING(Adw_Toggle, setDescription, AdwToggle, adw_toggle_set_description)
GTK4_METHOD_GET_STRING(Adw_Toggle, getDescription, AdwToggle, adw_toggle_get_description)
#endif
GTK4_METHOD_SET_NULLABLE_WIDGET(Adw_Toggle, setChild, AdwToggle, adw_toggle_set_child)
GTK4_METHOD_GET_OBJECT(Adw_Toggle, getChild, AdwToggle, adw_toggle_get_child)
GTK4_METHOD_SET_BOOL(Adw_Toggle, setEnabled, AdwToggle, adw_toggle_set_enabled)
GTK4_METHOD_GET_BOOL(Adw_Toggle, getEnabled, AdwToggle, adw_toggle_get_enabled)
GTK4_METHOD_GET_LONG(Adw_Toggle, getIndex, AdwToggle, adw_toggle_get_index)

static const zend_function_entry adw_toggle_methods[] = {
	PHP_ME(Adw_Toggle, setName, arginfo_gtk4_set_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Toggle, getName, arginfo_gtk4_get_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Toggle, setLabel, arginfo_gtk4_set_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Toggle, getLabel, arginfo_gtk4_get_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Toggle, setIconName, arginfo_gtk4_set_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Toggle, getIconName, arginfo_gtk4_get_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Toggle, setUseUnderline, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Toggle, getUseUnderline, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Toggle, setTooltip, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Toggle, getTooltip, arginfo_gtk4_get_string, ZEND_ACC_PUBLIC)
#if ADW_CHECK_VERSION(1, 9, 0)
	PHP_ME(Adw_Toggle, setDescription, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
#endif
#if ADW_CHECK_VERSION(1, 9, 0)
	PHP_ME(Adw_Toggle, getDescription, arginfo_gtk4_get_string, ZEND_ACC_PUBLIC)
#endif
	PHP_ME(Adw_Toggle, setChild, arginfo_gtk4_set_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Toggle, getChild, arginfo_gtk4_get_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Toggle, setEnabled, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Toggle, getEnabled, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Toggle, getIndex, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
#endif

#if ADW_CHECK_VERSION(1, 7, 0)
/* Adw\ToggleGroup */

static zend_class_entry *adw_toggle_ce;

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_group_toggle, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, toggle, Adw\\Toggle, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_group_index, 0, 1, Adw\\Toggle, 1)
	ZEND_ARG_TYPE_INFO(0, index, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_group_name, 0, 1, Adw\\Toggle, 1)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_group_toggles, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_ToggleGroup, add)
{
	zval *value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(value, adw_toggle_ce)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwToggleGroup, self);
	GTK4_FETCH_ARG(AdwToggle, toggle, value);
	const char *name = adw_toggle_get_name(toggle);
	if (adw_toggle_get_index(toggle) != GTK_INVALID_LIST_POSITION) {
		zend_argument_value_error(1, "already belongs to a group");
		RETURN_THROWS();
	}
	if (name && adw_toggle_group_get_toggle_by_name(self, name)) {
		zend_argument_value_error(1, "must have a unique name in this group");
		RETURN_THROWS();
	}
	/* The group takes ownership of one reference. */
	adw_toggle_group_add(self, g_object_ref(toggle));
}

PHP_METHOD(Adw_ToggleGroup, remove)
{
	zval *value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(value, adw_toggle_ce)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwToggleGroup, self);
	GTK4_FETCH_ARG(AdwToggle, toggle, value);
	guint index = adw_toggle_get_index(toggle);
	if (index >= adw_toggle_group_get_n_toggles(self) || adw_toggle_group_get_toggle(self, index) != toggle) {
		zend_argument_value_error(1, "must belong to this group");
		RETURN_THROWS();
	}
	adw_toggle_group_remove(self, toggle);
}

GTK4_METHOD_VOID(Adw_ToggleGroup, removeAll, AdwToggleGroup, adw_toggle_group_remove_all)

PHP_METHOD(Adw_ToggleGroup, getToggle)
{
	zend_long index;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(index)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwToggleGroup, self);
	if (index < 0 || index >= adw_toggle_group_get_n_toggles(self)) {
		RETURN_NULL();
	}
	php_gtk4_object_wrap(return_value, G_OBJECT(adw_toggle_group_get_toggle(self, (guint) index)));
}

PHP_METHOD(Adw_ToggleGroup, getToggleByName)
{
	zend_string *name;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_PATH_STR(name)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwToggleGroup, self);
	php_gtk4_object_wrap(return_value, G_OBJECT(adw_toggle_group_get_toggle_by_name(self, ZSTR_VAL(name))));
}

PHP_METHOD(Adw_ToggleGroup, getToggles)
{
	ZEND_PARSE_PARAMETERS_NONE();
	GTK4_FETCH(AdwToggleGroup, self);
	guint count = adw_toggle_group_get_n_toggles(self);
	array_init_size(return_value, count);
	for (guint i = 0; i < count; i++) {
		zval item;
		php_gtk4_object_wrap(&item, G_OBJECT(adw_toggle_group_get_toggle(self, i)));
		add_next_index_zval(return_value, &item);
	}
}

PHP_METHOD(Adw_ToggleGroup, setActive)
{
	zend_long value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(value)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwToggleGroup, self);
	if (value < 0 || value >= adw_toggle_group_get_n_toggles(self)) {
		zend_argument_value_error(1, "must refer to an existing toggle");
		RETURN_THROWS();
	}
	adw_toggle_group_set_active(self, (guint) value);
}

GTK4_METHOD_GET_LONG(Adw_ToggleGroup, getNToggles, AdwToggleGroup, adw_toggle_group_get_n_toggles)
GTK4_METHOD_GET_LONG(Adw_ToggleGroup, getActive, AdwToggleGroup, adw_toggle_group_get_active)
GTK4_METHOD_SET_NULLABLE_STRING(Adw_ToggleGroup, setActiveName, AdwToggleGroup, adw_toggle_group_set_active_name)
GTK4_METHOD_GET_NULLABLE_STRING(Adw_ToggleGroup, getActiveName, AdwToggleGroup, adw_toggle_group_get_active_name)
GTK4_METHOD_SET_BOOL(Adw_ToggleGroup, setHomogeneous, AdwToggleGroup, adw_toggle_group_set_homogeneous)
GTK4_METHOD_GET_BOOL(Adw_ToggleGroup, getHomogeneous, AdwToggleGroup, adw_toggle_group_get_homogeneous)
GTK4_METHOD_SET_BOOL(Adw_ToggleGroup, setCanShrink, AdwToggleGroup, adw_toggle_group_set_can_shrink)
GTK4_METHOD_GET_BOOL(Adw_ToggleGroup, getCanShrink, AdwToggleGroup, adw_toggle_group_get_can_shrink)

static const zend_function_entry adw_toggle_group_methods[] = {
	PHP_ME(Adw_ToggleGroup, add, arginfo_group_toggle, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ToggleGroup, remove, arginfo_group_toggle, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ToggleGroup, removeAll, arginfo_gtk4_void, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ToggleGroup, getToggle, arginfo_group_index, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ToggleGroup, getToggleByName, arginfo_group_name, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ToggleGroup, getToggles, arginfo_group_toggles, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ToggleGroup, getNToggles, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ToggleGroup, setActive, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ToggleGroup, getActive, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ToggleGroup, setActiveName, arginfo_gtk4_set_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ToggleGroup, getActiveName, arginfo_gtk4_get_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ToggleGroup, setHomogeneous, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ToggleGroup, getHomogeneous, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ToggleGroup, setCanShrink, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ToggleGroup, getCanShrink, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
#endif

#if ADW_CHECK_VERSION(1, 7, 0)
/* Adw\InlineViewSwitcher */

GTK4_METHOD_SET_NULLABLE_OBJECT(Adw_InlineViewSwitcher, setStack, AdwInlineViewSwitcher,
	adw_inline_view_switcher_set_stack, adw_view_stack_ce, AdwViewStack)
GTK4_METHOD_GET_OBJECT(Adw_InlineViewSwitcher, getStack, AdwInlineViewSwitcher, adw_inline_view_switcher_get_stack)

PHP_METHOD(Adw_InlineViewSwitcher, setDisplayMode)
{
	zend_long value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(value)
	ZEND_PARSE_PARAMETERS_END();
	if (value < ADW_INLINE_VIEW_SWITCHER_LABELS || value > ADW_INLINE_VIEW_SWITCHER_BOTH) {
		zend_argument_value_error(1, "must be a valid inline view switcher display mode");
		RETURN_THROWS();
	}
	GTK4_FETCH(AdwInlineViewSwitcher, self);
	adw_inline_view_switcher_set_display_mode(self, (AdwInlineViewSwitcherDisplayMode) value);
}

GTK4_METHOD_GET_LONG(Adw_InlineViewSwitcher, getDisplayMode, AdwInlineViewSwitcher, adw_inline_view_switcher_get_display_mode)
GTK4_METHOD_SET_BOOL(Adw_InlineViewSwitcher, setHomogeneous, AdwInlineViewSwitcher, adw_inline_view_switcher_set_homogeneous)
GTK4_METHOD_GET_BOOL(Adw_InlineViewSwitcher, getHomogeneous, AdwInlineViewSwitcher, adw_inline_view_switcher_get_homogeneous)
GTK4_METHOD_SET_BOOL(Adw_InlineViewSwitcher, setCanShrink, AdwInlineViewSwitcher, adw_inline_view_switcher_set_can_shrink)
GTK4_METHOD_GET_BOOL(Adw_InlineViewSwitcher, getCanShrink, AdwInlineViewSwitcher, adw_inline_view_switcher_get_can_shrink)

static const zend_function_entry adw_inline_view_switcher_methods[] = {
	PHP_ME(Adw_InlineViewSwitcher, setStack, arginfo_adw_view_switcher_set_stack, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_InlineViewSwitcher, getStack, arginfo_adw_view_switcher_get_stack, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_InlineViewSwitcher, setDisplayMode, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_InlineViewSwitcher, getDisplayMode, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_InlineViewSwitcher, setHomogeneous, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_InlineViewSwitcher, getHomogeneous, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_InlineViewSwitcher, setCanShrink, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_InlineViewSwitcher, getCanShrink, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
#endif

/* Adw\Bin */

GTK4_METHOD_SET_NULLABLE_WIDGET(Adw_Bin, setChild, AdwBin, adw_bin_set_child)
GTK4_METHOD_GET_OBJECT(Adw_Bin, getChild, AdwBin, adw_bin_get_child)

static const zend_function_entry adw_bin_methods[] = {
	PHP_ME(Adw_Bin, setChild, arginfo_gtk4_set_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Bin, getChild, arginfo_gtk4_get_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Adw\BreakpointBin */

PHP_METHOD(Adw_BreakpointBin, addBreakpoint)
{
	zval *value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(value, adw_breakpoint_ce)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwBreakpointBin, self);
	GTK4_FETCH_ARG(AdwBreakpoint, breakpoint, value);
	adw_breakpoint_bin_add_breakpoint(self, g_object_ref(breakpoint));
}

#if ADW_CHECK_VERSION(1, 5, 0)
GTK4_METHOD_SET_OBJECT(Adw_BreakpointBin, removeBreakpoint, AdwBreakpointBin,
	adw_breakpoint_bin_remove_breakpoint, adw_breakpoint_ce, AdwBreakpoint)
#endif
GTK4_METHOD_GET_OBJECT(Adw_BreakpointBin, getCurrentBreakpoint, AdwBreakpointBin,
	adw_breakpoint_bin_get_current_breakpoint)
GTK4_METHOD_SET_NULLABLE_WIDGET(Adw_BreakpointBin, setChild, AdwBreakpointBin, adw_breakpoint_bin_set_child)
GTK4_METHOD_GET_OBJECT(Adw_BreakpointBin, getChild, AdwBreakpointBin, adw_breakpoint_bin_get_child)

static const zend_function_entry adw_breakpoint_bin_methods[] = {
	PHP_ME(Adw_BreakpointBin, addBreakpoint, arginfo_adw_add_breakpoint, ZEND_ACC_PUBLIC)
#if ADW_CHECK_VERSION(1, 5, 0)
	PHP_ME(Adw_BreakpointBin, removeBreakpoint, arginfo_adw_add_breakpoint, ZEND_ACC_PUBLIC)
#endif
	PHP_ME(Adw_BreakpointBin, getCurrentBreakpoint, arginfo_adw_current_breakpoint, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_BreakpointBin, setChild, arginfo_gtk4_set_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_BreakpointBin, getChild, arginfo_gtk4_get_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

#if ADW_CHECK_VERSION(1, 6, 0)
/* Adw\BottomSheet */

PHP_METHOD(Adw_BottomSheet, setAlign)
{
	double value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_DOUBLE(value)
	ZEND_PARSE_PARAMETERS_END();
	if (!(value >= 0.0 && value <= 1.0)) {
		zend_argument_value_error(1, "must be between 0 and 1");
		RETURN_THROWS();
	}
	GTK4_FETCH(AdwBottomSheet, self);
	adw_bottom_sheet_set_align(self, (float) value);
}

GTK4_METHOD_GET_DOUBLE(Adw_BottomSheet, getAlign, AdwBottomSheet, adw_bottom_sheet_get_align)
GTK4_METHOD_SET_NULLABLE_WIDGET(Adw_BottomSheet, setContent, AdwBottomSheet, adw_bottom_sheet_set_content)
GTK4_METHOD_GET_OBJECT(Adw_BottomSheet, getContent, AdwBottomSheet, adw_bottom_sheet_get_content)
GTK4_METHOD_SET_NULLABLE_WIDGET(Adw_BottomSheet, setSheet, AdwBottomSheet, adw_bottom_sheet_set_sheet)
GTK4_METHOD_GET_OBJECT(Adw_BottomSheet, getSheet, AdwBottomSheet, adw_bottom_sheet_get_sheet)
GTK4_METHOD_SET_NULLABLE_WIDGET(Adw_BottomSheet, setBottomBar, AdwBottomSheet, adw_bottom_sheet_set_bottom_bar)
GTK4_METHOD_GET_OBJECT(Adw_BottomSheet, getBottomBar, AdwBottomSheet, adw_bottom_sheet_get_bottom_bar)
GTK4_METHOD_SET_BOOL(Adw_BottomSheet, setOpen, AdwBottomSheet, adw_bottom_sheet_set_open)
GTK4_METHOD_GET_BOOL(Adw_BottomSheet, getOpen, AdwBottomSheet, adw_bottom_sheet_get_open)
GTK4_METHOD_SET_BOOL(Adw_BottomSheet, setFullWidth, AdwBottomSheet, adw_bottom_sheet_set_full_width)
GTK4_METHOD_GET_BOOL(Adw_BottomSheet, getFullWidth, AdwBottomSheet, adw_bottom_sheet_get_full_width)
GTK4_METHOD_SET_BOOL(Adw_BottomSheet, setShowDragHandle, AdwBottomSheet, adw_bottom_sheet_set_show_drag_handle)
GTK4_METHOD_GET_BOOL(Adw_BottomSheet, getShowDragHandle, AdwBottomSheet, adw_bottom_sheet_get_show_drag_handle)
GTK4_METHOD_SET_BOOL(Adw_BottomSheet, setModal, AdwBottomSheet, adw_bottom_sheet_set_modal)
GTK4_METHOD_GET_BOOL(Adw_BottomSheet, getModal, AdwBottomSheet, adw_bottom_sheet_get_modal)
GTK4_METHOD_SET_BOOL(Adw_BottomSheet, setCanOpen, AdwBottomSheet, adw_bottom_sheet_set_can_open)
GTK4_METHOD_GET_BOOL(Adw_BottomSheet, getCanOpen, AdwBottomSheet, adw_bottom_sheet_get_can_open)
GTK4_METHOD_SET_BOOL(Adw_BottomSheet, setCanClose, AdwBottomSheet, adw_bottom_sheet_set_can_close)
GTK4_METHOD_GET_BOOL(Adw_BottomSheet, getCanClose, AdwBottomSheet, adw_bottom_sheet_get_can_close)
GTK4_METHOD_GET_LONG(Adw_BottomSheet, getSheetHeight, AdwBottomSheet, adw_bottom_sheet_get_sheet_height)
GTK4_METHOD_GET_LONG(Adw_BottomSheet, getBottomBarHeight, AdwBottomSheet, adw_bottom_sheet_get_bottom_bar_height)
#if ADW_CHECK_VERSION(1, 7, 0)
GTK4_METHOD_SET_BOOL(Adw_BottomSheet, setRevealBottomBar, AdwBottomSheet, adw_bottom_sheet_set_reveal_bottom_bar)
GTK4_METHOD_GET_BOOL(Adw_BottomSheet, getRevealBottomBar, AdwBottomSheet, adw_bottom_sheet_get_reveal_bottom_bar)
#endif

static const zend_function_entry adw_bottom_sheet_methods[] = {
	ADW_SWIPEABLE_METHODS
	PHP_ME(Adw_BottomSheet, setAlign, arginfo_gtk4_set_double, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_BottomSheet, getAlign, arginfo_gtk4_get_double, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_BottomSheet, setContent, arginfo_gtk4_set_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_BottomSheet, getContent, arginfo_gtk4_get_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_BottomSheet, setSheet, arginfo_gtk4_set_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_BottomSheet, getSheet, arginfo_gtk4_get_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_BottomSheet, setBottomBar, arginfo_gtk4_set_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_BottomSheet, getBottomBar, arginfo_gtk4_get_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_BottomSheet, setOpen, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_BottomSheet, getOpen, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_BottomSheet, setFullWidth, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_BottomSheet, getFullWidth, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_BottomSheet, setShowDragHandle, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_BottomSheet, getShowDragHandle, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_BottomSheet, setModal, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_BottomSheet, getModal, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_BottomSheet, setCanOpen, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_BottomSheet, getCanOpen, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_BottomSheet, setCanClose, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_BottomSheet, getCanClose, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_BottomSheet, getSheetHeight, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_BottomSheet, getBottomBarHeight, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
#if ADW_CHECK_VERSION(1, 7, 0)
	PHP_ME(Adw_BottomSheet, setRevealBottomBar, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
#endif
#if ADW_CHECK_VERSION(1, 7, 0)
	PHP_ME(Adw_BottomSheet, getRevealBottomBar, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
#endif
	PHP_FE_END
};
#endif

/* Adw\ClampLayout */

#define ADW_LAYOUT_INT(Class, prefix, Name, prop, min_value, max_value) \
	PHP_METHOD(Adw_##Class, set##Name) \
	{ \
		zend_long value; \
		ZEND_PARSE_PARAMETERS_START(1, 1) \
			Z_PARAM_LONG(value) \
		ZEND_PARSE_PARAMETERS_END(); \
		if (value < (min_value) || value > (max_value)) { \
			zend_argument_value_error(1, "is outside the supported range for " #prop); \
			RETURN_THROWS(); \
		} \
		GTK4_FETCH(Adw##Class, self); \
		adw_##prefix##_set_##prop(self, (int) value); \
	} \
	GTK4_METHOD_GET_LONG(Adw_##Class, get##Name, Adw##Class, adw_##prefix##_get_##prop)

ADW_LAYOUT_INT(ClampLayout, clamp_layout, MaximumSize, maximum_size, 0, G_MAXINT)
ADW_LAYOUT_INT(ClampLayout, clamp_layout, TighteningThreshold, tightening_threshold, 0, G_MAXINT)
ADW_LAYOUT_INT(ClampLayout, clamp_layout, Unit, unit, ADW_LENGTH_UNIT_PX, ADW_LENGTH_UNIT_SP)


static const zend_function_entry adw_clamp_layout_methods[] = {
	PHP_ME(Adw_ClampLayout, setMaximumSize, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ClampLayout, getMaximumSize, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ClampLayout, setTighteningThreshold, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ClampLayout, getTighteningThreshold, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ClampLayout, setUnit, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ClampLayout, getUnit, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Adw\ClampScrollable */

ADW_LAYOUT_INT(ClampScrollable, clamp_scrollable, MaximumSize, maximum_size, 0, G_MAXINT)
ADW_LAYOUT_INT(ClampScrollable, clamp_scrollable, TighteningThreshold, tightening_threshold, 0, G_MAXINT)
ADW_LAYOUT_INT(ClampScrollable, clamp_scrollable, Unit, unit, ADW_LENGTH_UNIT_PX, ADW_LENGTH_UNIT_SP)

GTK4_METHOD_SET_NULLABLE_WIDGET(Adw_ClampScrollable, setChild, AdwClampScrollable, adw_clamp_scrollable_set_child)
GTK4_METHOD_GET_OBJECT(Adw_ClampScrollable, getChild, AdwClampScrollable, adw_clamp_scrollable_get_child)

static const zend_function_entry adw_clamp_scrollable_methods[] = {
	PHP_ME(Adw_ClampScrollable, setMaximumSize, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ClampScrollable, getMaximumSize, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ClampScrollable, setTighteningThreshold, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ClampScrollable, getTighteningThreshold, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ClampScrollable, setUnit, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ClampScrollable, getUnit, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ClampScrollable, setChild, arginfo_gtk4_set_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ClampScrollable, getChild, arginfo_gtk4_get_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

#if ADW_CHECK_VERSION(1, 7, 0)
/* Adw\WrapLayout */

#define ADW_WRAP_INTS(Class, prefix) \
	ADW_LAYOUT_INT(Class, prefix, ChildSpacing, child_spacing, 0, G_MAXINT) \
	ADW_LAYOUT_INT(Class, prefix, LineSpacing, line_spacing, 0, G_MAXINT) \
	ADW_LAYOUT_INT(Class, prefix, NaturalLineLength, natural_line_length, -1, G_MAXINT) \
	ADW_LAYOUT_INT(Class, prefix, PackDirection, pack_direction, ADW_PACK_START_TO_END, ADW_PACK_END_TO_START) \
	ADW_LAYOUT_INT(Class, prefix, Justify, justify, ADW_JUSTIFY_NONE, ADW_JUSTIFY_SPREAD) \
	ADW_LAYOUT_INT(Class, prefix, WrapPolicy, wrap_policy, ADW_WRAP_MINIMUM, ADW_WRAP_NATURAL) \
	ADW_LAYOUT_INT(Class, prefix, ChildSpacingUnit, child_spacing_unit, ADW_LENGTH_UNIT_PX, ADW_LENGTH_UNIT_SP) \
	ADW_LAYOUT_INT(Class, prefix, LineSpacingUnit, line_spacing_unit, ADW_LENGTH_UNIT_PX, ADW_LENGTH_UNIT_SP) \
	ADW_LAYOUT_INT(Class, prefix, NaturalLineLengthUnit, natural_line_length_unit, ADW_LENGTH_UNIT_PX, ADW_LENGTH_UNIT_SP)

ADW_WRAP_INTS(WrapLayout, wrap_layout)

PHP_METHOD(Adw_WrapLayout, setAlign)
{
	double value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_DOUBLE(value)
	ZEND_PARSE_PARAMETERS_END();
	if (!(value >= 0.0 && value <= 1.0)) {
		zend_argument_value_error(1, "must be between 0 and 1");
		RETURN_THROWS();
	}
	GTK4_FETCH(AdwWrapLayout, self);
	adw_wrap_layout_set_align(self, (float) value);
}

GTK4_METHOD_GET_DOUBLE(Adw_WrapLayout, getAlign, AdwWrapLayout, adw_wrap_layout_get_align)
GTK4_METHOD_SET_BOOL(Adw_WrapLayout, setJustifyLastLine, AdwWrapLayout, adw_wrap_layout_set_justify_last_line)
GTK4_METHOD_GET_BOOL(Adw_WrapLayout, getJustifyLastLine, AdwWrapLayout, adw_wrap_layout_get_justify_last_line)
GTK4_METHOD_SET_BOOL(Adw_WrapLayout, setLineHomogeneous, AdwWrapLayout, adw_wrap_layout_set_line_homogeneous)
GTK4_METHOD_GET_BOOL(Adw_WrapLayout, getLineHomogeneous, AdwWrapLayout, adw_wrap_layout_get_line_homogeneous)
GTK4_METHOD_SET_BOOL(Adw_WrapLayout, setWrapReverse, AdwWrapLayout, adw_wrap_layout_set_wrap_reverse)
GTK4_METHOD_GET_BOOL(Adw_WrapLayout, getWrapReverse, AdwWrapLayout, adw_wrap_layout_get_wrap_reverse)

static const zend_function_entry adw_wrap_layout_methods[] = {
	PHP_ME(Adw_WrapLayout, setChildSpacing, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapLayout, getChildSpacing, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapLayout, setLineSpacing, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapLayout, getLineSpacing, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapLayout, setNaturalLineLength, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapLayout, getNaturalLineLength, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapLayout, setPackDirection, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapLayout, getPackDirection, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapLayout, setJustify, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapLayout, getJustify, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapLayout, setWrapPolicy, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapLayout, getWrapPolicy, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapLayout, setChildSpacingUnit, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapLayout, getChildSpacingUnit, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapLayout, setLineSpacingUnit, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapLayout, getLineSpacingUnit, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapLayout, setNaturalLineLengthUnit, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapLayout, getNaturalLineLengthUnit, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapLayout, setAlign, arginfo_gtk4_set_double, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapLayout, getAlign, arginfo_gtk4_get_double, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapLayout, setJustifyLastLine, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapLayout, getJustifyLastLine, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapLayout, setLineHomogeneous, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapLayout, getLineHomogeneous, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapLayout, setWrapReverse, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapLayout, getWrapReverse, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
#endif

#if ADW_CHECK_VERSION(1, 8, 0)
/* Adw\ShortcutLabel */

ZEND_BEGIN_ARG_INFO_EX(arginfo_shortcut_label_construct, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, accelerator, IS_STRING, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_ShortcutLabel, __construct)
{
	zend_string *accelerator;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_PATH_STR(accelerator)
	ZEND_PARSE_PARAMETERS_END();
	php_gtk4_construct(ZEND_THIS, "accelerator", ZSTR_VAL(accelerator), NULL);
}

GTK4_METHOD_SET_STRING(Adw_ShortcutLabel, setAccelerator, AdwShortcutLabel, adw_shortcut_label_set_accelerator)
GTK4_METHOD_GET_STRING(Adw_ShortcutLabel, getAccelerator, AdwShortcutLabel, adw_shortcut_label_get_accelerator)
GTK4_METHOD_SET_STRING(Adw_ShortcutLabel, setDisabledText, AdwShortcutLabel, adw_shortcut_label_set_disabled_text)
GTK4_METHOD_GET_STRING(Adw_ShortcutLabel, getDisabledText, AdwShortcutLabel, adw_shortcut_label_get_disabled_text)

static const zend_function_entry adw_shortcut_label_methods[] = {
	PHP_ME(Adw_ShortcutLabel, __construct, arginfo_shortcut_label_construct, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ShortcutLabel, setAccelerator, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ShortcutLabel, getAccelerator, arginfo_gtk4_get_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ShortcutLabel, setDisabledText, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ShortcutLabel, getDisabledText, arginfo_gtk4_get_string, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
#endif

#if ADW_CHECK_VERSION(1, 8, 0)
/* Adw\ShortcutsItem */

static zend_class_entry *adw_shortcuts_item_ce;

ZEND_BEGIN_ARG_INFO_EX(arginfo_shortcuts_item_construct, 0, 0, 2)
	ZEND_ARG_TYPE_INFO(0, title, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, accelerator, IS_STRING, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_ShortcutsItem, __construct)
{
	zend_string *title, *accelerator;
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_PATH_STR(title)
		Z_PARAM_PATH_STR(accelerator)
	ZEND_PARSE_PARAMETERS_END();
	php_gtk4_construct(ZEND_THIS, "title", ZSTR_VAL(title), "accelerator", ZSTR_VAL(accelerator), NULL);
}

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_shortcuts_item_from_action, 0, 2, Adw\\ShortcutsItem, 0)
	ZEND_ARG_TYPE_INFO(0, title, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, actionName, IS_STRING, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_ShortcutsItem, fromAction)
{
	zend_string *title, *action;
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_PATH_STR(title)
		Z_PARAM_PATH_STR(action)
	ZEND_PARSE_PARAMETERS_END();
	AdwShortcutsItem *item = adw_shortcuts_item_new_from_action(ZSTR_VAL(title), ZSTR_VAL(action));
	php_gtk4_object_wrap(return_value, G_OBJECT(item));
	g_object_unref(item);
}

PHP_METHOD(Adw_ShortcutsItem, setDirection)
{
	zend_long value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(value)
	ZEND_PARSE_PARAMETERS_END();
	if (value < GTK_TEXT_DIR_NONE || value > GTK_TEXT_DIR_RTL) {
		zend_argument_value_error(1, "must be a valid Gtk text direction");
		RETURN_THROWS();
	}
	GTK4_FETCH(AdwShortcutsItem, self);
	adw_shortcuts_item_set_direction(self, (GtkTextDirection) value);
}

GTK4_METHOD_GET_LONG(Adw_ShortcutsItem, getDirection, AdwShortcutsItem, adw_shortcuts_item_get_direction)
GTK4_METHOD_SET_STRING(Adw_ShortcutsItem, setTitle, AdwShortcutsItem, adw_shortcuts_item_set_title)
GTK4_METHOD_GET_STRING(Adw_ShortcutsItem, getTitle, AdwShortcutsItem, adw_shortcuts_item_get_title)
GTK4_METHOD_SET_STRING(Adw_ShortcutsItem, setSubtitle, AdwShortcutsItem, adw_shortcuts_item_set_subtitle)
GTK4_METHOD_GET_STRING(Adw_ShortcutsItem, getSubtitle, AdwShortcutsItem, adw_shortcuts_item_get_subtitle)
GTK4_METHOD_SET_STRING(Adw_ShortcutsItem, setAccelerator, AdwShortcutsItem, adw_shortcuts_item_set_accelerator)
GTK4_METHOD_GET_STRING(Adw_ShortcutsItem, getAccelerator, AdwShortcutsItem, adw_shortcuts_item_get_accelerator)
GTK4_METHOD_SET_STRING(Adw_ShortcutsItem, setActionName, AdwShortcutsItem, adw_shortcuts_item_set_action_name)
GTK4_METHOD_GET_STRING(Adw_ShortcutsItem, getActionName, AdwShortcutsItem, adw_shortcuts_item_get_action_name)

static const zend_function_entry adw_shortcuts_item_methods[] = {
	PHP_ME(Adw_ShortcutsItem, __construct, arginfo_shortcuts_item_construct, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ShortcutsItem, fromAction, arginfo_shortcuts_item_from_action, ZEND_ACC_PUBLIC | ZEND_ACC_STATIC)
	PHP_ME(Adw_ShortcutsItem, setDirection, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ShortcutsItem, getDirection, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ShortcutsItem, setTitle, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ShortcutsItem, getTitle, arginfo_gtk4_get_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ShortcutsItem, setSubtitle, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ShortcutsItem, getSubtitle, arginfo_gtk4_get_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ShortcutsItem, setAccelerator, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ShortcutsItem, getAccelerator, arginfo_gtk4_get_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ShortcutsItem, setActionName, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ShortcutsItem, getActionName, arginfo_gtk4_get_string, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
#endif

#if ADW_CHECK_VERSION(1, 8, 0)
/* Adw\ShortcutsSection */

static zend_class_entry *adw_shortcuts_section_ce;

ZEND_BEGIN_ARG_INFO_EX(arginfo_shortcuts_section_construct, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, title, IS_STRING, 1, "null")
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_ShortcutsSection, __construct)
{
	zend_string *title = NULL;
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_PATH_STR_OR_NULL(title)
	ZEND_PARSE_PARAMETERS_END();
	php_gtk4_construct(ZEND_THIS, "title", title ? ZSTR_VAL(title) : NULL, NULL);
}

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_shortcuts_section_add, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, item, Adw\\ShortcutsItem, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_ShortcutsSection, add)
{
	zval *value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(value, adw_shortcuts_item_ce)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwShortcutsSection, self);
	GTK4_FETCH_ARG(AdwShortcutsItem, item, value);
	adw_shortcuts_section_add(self, g_object_ref(item));
}

GTK4_METHOD_SET_NULLABLE_STRING(Adw_ShortcutsSection, setTitle, AdwShortcutsSection, adw_shortcuts_section_set_title)
GTK4_METHOD_GET_NULLABLE_STRING(Adw_ShortcutsSection, getTitle, AdwShortcutsSection, adw_shortcuts_section_get_title)

static const zend_function_entry adw_shortcuts_section_methods[] = {
	PHP_ME(Adw_ShortcutsSection, __construct, arginfo_shortcuts_section_construct, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ShortcutsSection, add, arginfo_shortcuts_section_add, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ShortcutsSection, setTitle, arginfo_gtk4_set_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ShortcutsSection, getTitle, arginfo_gtk4_get_nullable_string, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
#endif

#if ADW_CHECK_VERSION(1, 8, 0)
/* Adw\ShortcutsDialog */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_shortcuts_dialog_add, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, section, Adw\\ShortcutsSection, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_ShortcutsDialog, add)
{
	zval *value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(value, adw_shortcuts_section_ce)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwShortcutsDialog, self);
	GTK4_FETCH_ARG(AdwShortcutsSection, section, value);
	adw_shortcuts_dialog_add(self, g_object_ref(section));
}

static const zend_function_entry adw_shortcuts_dialog_methods[] = {
	PHP_ME(Adw_ShortcutsDialog, add, arginfo_shortcuts_dialog_add, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
#endif

#if ADW_CHECK_VERSION(1, 9, 0)
/* Adw\SidebarItem */

static zend_class_entry *adw_sidebar_item_ce;

ZEND_BEGIN_ARG_INFO_EX(arginfo_sidebar_item_construct, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, title, IS_STRING, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_SidebarItem, __construct)
{
	zend_string *title;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_PATH_STR(title)
	ZEND_PARSE_PARAMETERS_END();
	php_gtk4_construct(ZEND_THIS, "title", ZSTR_VAL(title), NULL);
}

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_sidebar_item_set_paintable, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, paintable, G\\Object, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_sidebar_item_get_paintable, 0, 0, G\\Object, 1)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_SidebarItem, setIconPaintable)
{
	zval *value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(value, gtk4_object_ce)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwSidebarItem, self);
	if (!value) {
		adw_sidebar_item_set_icon_paintable(self, NULL);
		return;
	}
	GTK4_FETCH_ARG(GObject, paintable, value);
	if (!GDK_IS_PAINTABLE(paintable)) {
		zend_argument_type_error(1, "must implement GdkPaintable");
		RETURN_THROWS();
	}
	adw_sidebar_item_set_icon_paintable(self, GDK_PAINTABLE(paintable));
}

GTK4_METHOD_GET_OBJECT(Adw_SidebarItem, getIconPaintable, AdwSidebarItem, adw_sidebar_item_get_icon_paintable)
GTK4_METHOD_SET_BOOL(Adw_SidebarItem, setUseUnderline, AdwSidebarItem, adw_sidebar_item_set_use_underline)
GTK4_METHOD_GET_BOOL(Adw_SidebarItem, getUseUnderline, AdwSidebarItem, adw_sidebar_item_get_use_underline)
GTK4_METHOD_SET_BOOL(Adw_SidebarItem, setVisible, AdwSidebarItem, adw_sidebar_item_set_visible)
GTK4_METHOD_GET_BOOL(Adw_SidebarItem, getVisible, AdwSidebarItem, adw_sidebar_item_get_visible)
GTK4_METHOD_SET_BOOL(Adw_SidebarItem, setEnabled, AdwSidebarItem, adw_sidebar_item_set_enabled)
GTK4_METHOD_GET_BOOL(Adw_SidebarItem, getEnabled, AdwSidebarItem, adw_sidebar_item_get_enabled)
GTK4_METHOD_SET_BOOL(Adw_SidebarItem, setDragMotionActivate, AdwSidebarItem, adw_sidebar_item_set_drag_motion_activate)
GTK4_METHOD_GET_BOOL(Adw_SidebarItem, getDragMotionActivate, AdwSidebarItem, adw_sidebar_item_get_drag_motion_activate)
GTK4_METHOD_SET_NULLABLE_WIDGET(Adw_SidebarItem, setSuffix, AdwSidebarItem, adw_sidebar_item_set_suffix)
GTK4_METHOD_GET_OBJECT(Adw_SidebarItem, getSuffix, AdwSidebarItem, adw_sidebar_item_get_suffix)
GTK4_METHOD_GET_LONG(Adw_SidebarItem, getIndex, AdwSidebarItem, adw_sidebar_item_get_index)
GTK4_METHOD_GET_LONG(Adw_SidebarItem, getSectionIndex, AdwSidebarItem, adw_sidebar_item_get_section_index)
GTK4_METHOD_SET_NULLABLE_STRING(Adw_SidebarItem, setTitle, AdwSidebarItem, adw_sidebar_item_set_title)
GTK4_METHOD_GET_NULLABLE_STRING(Adw_SidebarItem, getTitle, AdwSidebarItem, adw_sidebar_item_get_title)
GTK4_METHOD_SET_NULLABLE_STRING(Adw_SidebarItem, setSubtitle, AdwSidebarItem, adw_sidebar_item_set_subtitle)
GTK4_METHOD_GET_NULLABLE_STRING(Adw_SidebarItem, getSubtitle, AdwSidebarItem, adw_sidebar_item_get_subtitle)
GTK4_METHOD_SET_NULLABLE_STRING(Adw_SidebarItem, setIconName, AdwSidebarItem, adw_sidebar_item_set_icon_name)
GTK4_METHOD_GET_NULLABLE_STRING(Adw_SidebarItem, getIconName, AdwSidebarItem, adw_sidebar_item_get_icon_name)
GTK4_METHOD_SET_NULLABLE_STRING(Adw_SidebarItem, setTooltip, AdwSidebarItem, adw_sidebar_item_set_tooltip)
GTK4_METHOD_GET_NULLABLE_STRING(Adw_SidebarItem, getTooltip, AdwSidebarItem, adw_sidebar_item_get_tooltip)

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_sidebar_item_get_section, 0, 0, Adw\\SidebarSection, 1)
ZEND_END_ARG_INFO()

GTK4_METHOD_GET_OBJECT(Adw_SidebarItem, getSection, AdwSidebarItem, adw_sidebar_item_get_section)

static const zend_function_entry adw_sidebar_item_methods[] = {
	PHP_ME(Adw_SidebarItem, getSection, arginfo_sidebar_item_get_section, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SidebarItem, __construct, arginfo_sidebar_item_construct, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SidebarItem, setIconPaintable, arginfo_sidebar_item_set_paintable, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SidebarItem, getIconPaintable, arginfo_sidebar_item_get_paintable, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SidebarItem, setUseUnderline, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SidebarItem, getUseUnderline, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SidebarItem, setVisible, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SidebarItem, getVisible, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SidebarItem, setEnabled, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SidebarItem, getEnabled, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SidebarItem, setDragMotionActivate, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SidebarItem, getDragMotionActivate, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SidebarItem, setSuffix, arginfo_gtk4_set_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SidebarItem, getSuffix, arginfo_gtk4_get_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SidebarItem, getIndex, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SidebarItem, getSectionIndex, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SidebarItem, setTitle, arginfo_gtk4_set_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SidebarItem, getTitle, arginfo_gtk4_get_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SidebarItem, setSubtitle, arginfo_gtk4_set_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SidebarItem, getSubtitle, arginfo_gtk4_get_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SidebarItem, setIconName, arginfo_gtk4_set_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SidebarItem, getIconName, arginfo_gtk4_get_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SidebarItem, setTooltip, arginfo_gtk4_set_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SidebarItem, getTooltip, arginfo_gtk4_get_nullable_string, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
#endif

#if ADW_CHECK_VERSION(1, 9, 0)
/* Adw\SidebarSection */

static zend_class_entry *adw_sidebar_section_ce;

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_sidebar_section_child, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, item, Adw\\SidebarItem, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_sidebar_section_insert, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, item, Adw\\SidebarItem, 0)
	ZEND_ARG_TYPE_INFO(0, position, IS_LONG, 0)
ZEND_END_ARG_INFO()

static void php_adw_sidebar_section_insert(INTERNAL_FUNCTION_PARAMETERS, int argc, zend_long position)
{
	zval *value;
	ZEND_PARSE_PARAMETERS_START(argc, argc)
		Z_PARAM_OBJECT_OF_CLASS(value, adw_sidebar_item_ce)
		if (argc == 2) {
			Z_PARAM_LONG(position)
		}
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwSidebarSection, self);
	GTK4_FETCH_ARG(AdwSidebarItem, item, value);
	if (adw_sidebar_item_get_section(item)) {
		zend_argument_value_error(1, "already belongs to a section");
		RETURN_THROWS();
	}
	if (position < -1 || position > G_MAXINT) {
		zend_argument_value_error(2, "must be between -1 and G_MAXINT");
		RETURN_THROWS();
	}
	adw_sidebar_section_insert(self, g_object_ref(item), (int) position);
}

PHP_METHOD(Adw_SidebarSection, append)
{
	php_adw_sidebar_section_insert(INTERNAL_FUNCTION_PARAM_PASSTHRU, 1, -1);
}

PHP_METHOD(Adw_SidebarSection, prepend)
{
	php_adw_sidebar_section_insert(INTERNAL_FUNCTION_PARAM_PASSTHRU, 1, 0);
}

PHP_METHOD(Adw_SidebarSection, insert)
{
	php_adw_sidebar_section_insert(INTERNAL_FUNCTION_PARAM_PASSTHRU, 2, 0);
}

PHP_METHOD(Adw_SidebarSection, remove)
{
	zval *value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(value, adw_sidebar_item_ce)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwSidebarSection, self);
	GTK4_FETCH_ARG(AdwSidebarItem, item, value);
	if (adw_sidebar_item_get_section(item) != self) {
		zend_argument_value_error(1, "does not belong to this section");
		RETURN_THROWS();
	}
	adw_sidebar_section_remove(self, item);
}

GTK4_METHOD_VOID(Adw_SidebarSection, removeAll, AdwSidebarSection, adw_sidebar_section_remove_all)

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_sidebar_get_item, 0, 1, Adw\\SidebarItem, 1)
	ZEND_ARG_TYPE_INFO(0, index, IS_LONG, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_SidebarSection, getItem)
{
	zend_long index;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(index)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwSidebarSection, self);
	if (index < 0 || index > G_MAXUINT) {
		RETURN_NULL();
	}
	php_gtk4_object_wrap(return_value, G_OBJECT(adw_sidebar_section_get_item(self, (guint) index)));
}

PHP_METHOD(Adw_SidebarSection, getItems)
{
	ZEND_PARSE_PARAMETERS_NONE();
	GTK4_FETCH(AdwSidebarSection, self);
	php_adw_model_snapshot(return_value, G_LIST_MODEL(adw_sidebar_section_get_items(self)));
}

GTK4_METHOD_SET_NULLABLE_STRING(Adw_SidebarSection, setTitle, AdwSidebarSection, adw_sidebar_section_set_title)
GTK4_METHOD_GET_NULLABLE_STRING(Adw_SidebarSection, getTitle, AdwSidebarSection, adw_sidebar_section_get_title)

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_sidebar_section_get_sidebar, 0, 0, Adw\\Sidebar, 1)
ZEND_END_ARG_INFO()

GTK4_METHOD_GET_OBJECT(Adw_SidebarSection, getSidebar, AdwSidebarSection, adw_sidebar_section_get_sidebar)

static const zend_function_entry adw_sidebar_section_methods[] = {
	PHP_ME(Adw_SidebarSection, getSidebar, arginfo_sidebar_section_get_sidebar, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SidebarSection, append, arginfo_sidebar_section_child, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SidebarSection, prepend, arginfo_sidebar_section_child, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SidebarSection, insert, arginfo_sidebar_section_insert, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SidebarSection, remove, arginfo_sidebar_section_child, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SidebarSection, removeAll, arginfo_gtk4_void, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SidebarSection, getItem, arginfo_sidebar_get_item, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SidebarSection, getItems, arginfo_adw_model_snapshot, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SidebarSection, setTitle, arginfo_gtk4_set_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SidebarSection, getTitle, arginfo_gtk4_get_nullable_string, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
#endif

#if ADW_CHECK_VERSION(1, 9, 0)
/* Adw\Sidebar */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_sidebar_child, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, section, Adw\\SidebarSection, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_sidebar_insert, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, section, Adw\\SidebarSection, 0)
	ZEND_ARG_TYPE_INFO(0, position, IS_LONG, 0)
ZEND_END_ARG_INFO()

static void php_adw_sidebar_insert(INTERNAL_FUNCTION_PARAMETERS, int argc, zend_long position)
{
	zval *value;
	ZEND_PARSE_PARAMETERS_START(argc, argc)
		Z_PARAM_OBJECT_OF_CLASS(value, adw_sidebar_section_ce)
		if (argc == 2) {
			Z_PARAM_LONG(position)
		}
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwSidebar, self);
	GTK4_FETCH_ARG(AdwSidebarSection, section, value);
	if (adw_sidebar_section_get_sidebar(section)) {
		zend_argument_value_error(1, "already belongs to a sidebar");
		RETURN_THROWS();
	}
	if (position < -1 || position > G_MAXINT) {
		zend_argument_value_error(2, "must be between -1 and G_MAXINT");
		RETURN_THROWS();
	}
	adw_sidebar_insert(self, g_object_ref(section), (int) position);
}

PHP_METHOD(Adw_Sidebar, append)
{
	php_adw_sidebar_insert(INTERNAL_FUNCTION_PARAM_PASSTHRU, 1, -1);
}

PHP_METHOD(Adw_Sidebar, prepend)
{
	php_adw_sidebar_insert(INTERNAL_FUNCTION_PARAM_PASSTHRU, 1, 0);
}

PHP_METHOD(Adw_Sidebar, insert)
{
	php_adw_sidebar_insert(INTERNAL_FUNCTION_PARAM_PASSTHRU, 2, 0);
}

PHP_METHOD(Adw_Sidebar, remove)
{
	zval *value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(value, adw_sidebar_section_ce)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwSidebar, self);
	GTK4_FETCH_ARG(AdwSidebarSection, section, value);
	if (adw_sidebar_section_get_sidebar(section) != self) {
		zend_argument_value_error(1, "does not belong to this sidebar");
		RETURN_THROWS();
	}
	adw_sidebar_remove(self, section);
}

GTK4_METHOD_VOID(Adw_Sidebar, removeAll, AdwSidebar, adw_sidebar_remove_all)

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_sidebar_get_section, 0, 1, Adw\\SidebarSection, 1)
	ZEND_ARG_TYPE_INFO(0, index, IS_LONG, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_Sidebar, getSection)
{
	zend_long index;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(index)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwSidebar, self);
	if (index < 0 || index > G_MAXUINT) {
		RETURN_NULL();
	}
	php_gtk4_object_wrap(return_value, G_OBJECT(adw_sidebar_get_section(self, (guint) index)));
}

PHP_METHOD(Adw_Sidebar, getSections)
{
	ZEND_PARSE_PARAMETERS_NONE();
	GTK4_FETCH(AdwSidebar, self);
	php_adw_model_snapshot(return_value, G_LIST_MODEL(adw_sidebar_get_sections(self)));
}

PHP_METHOD(Adw_Sidebar, getItem)
{
	zend_long index;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(index)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwSidebar, self);
	if (index < 0 || index > G_MAXUINT) {
		RETURN_NULL();
	}
	php_gtk4_object_wrap(return_value, G_OBJECT(adw_sidebar_get_item(self, (guint) index)));
}

PHP_METHOD(Adw_Sidebar, getItems)
{
	ZEND_PARSE_PARAMETERS_NONE();
	GTK4_FETCH(AdwSidebar, self);
	php_adw_model_snapshot(return_value, G_LIST_MODEL(adw_sidebar_get_items(self)));
}

GTK4_METHOD_SET_BOOL(Adw_Sidebar, setDropPreload, AdwSidebar, adw_sidebar_set_drop_preload)
GTK4_METHOD_GET_BOOL(Adw_Sidebar, getDropPreload, AdwSidebar, adw_sidebar_get_drop_preload)
GTK4_METHOD_SET_NULLABLE_WIDGET(Adw_Sidebar, setPlaceholder, AdwSidebar, adw_sidebar_set_placeholder)
GTK4_METHOD_GET_OBJECT(Adw_Sidebar, getPlaceholder, AdwSidebar, adw_sidebar_get_placeholder)
GTK4_METHOD_GET_LONG(Adw_Sidebar, getMode, AdwSidebar, adw_sidebar_get_mode)

PHP_METHOD(Adw_Sidebar, setMode)
{
	zend_long value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(value)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwSidebar, self);
	if (value != ADW_SIDEBAR_MODE_SIDEBAR && value != ADW_SIDEBAR_MODE_PAGE) {
		zend_argument_value_error(1, "must be a valid sidebar mode");
		RETURN_THROWS();
	}
	adw_sidebar_set_mode(self, (AdwSidebarMode) value);
}

PHP_METHOD(Adw_Sidebar, setSelected)
{
	zend_long value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(value)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwSidebar, self);
	if (value < -1 || (value >= 0 && ((zend_ulong) value >= G_MAXUINT || !adw_sidebar_get_item(self, (guint) value)))) {
		zend_argument_value_error(1, "must be an item index or -1");
		RETURN_THROWS();
	}
	adw_sidebar_set_selected(self, value == -1 ? GTK_INVALID_LIST_POSITION : (guint) value);
}

PHP_METHOD(Adw_Sidebar, getSelected)
{
	ZEND_PARSE_PARAMETERS_NONE();
	GTK4_FETCH(AdwSidebar, self);
	guint index = adw_sidebar_get_selected(self);
	RETURN_LONG(index == GTK_INVALID_LIST_POSITION ? -1 : (zend_long) index);
}

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_sidebar_selected_item, 0, 0, Adw\\SidebarItem, 1)
ZEND_END_ARG_INFO()

GTK4_METHOD_GET_OBJECT(Adw_Sidebar, getSelectedItem, AdwSidebar, adw_sidebar_get_selected_item)

static const zend_function_entry adw_sidebar_methods[] = {
	PHP_ME(Adw_Sidebar, append, arginfo_sidebar_child, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Sidebar, prepend, arginfo_sidebar_child, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Sidebar, insert, arginfo_sidebar_insert, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Sidebar, remove, arginfo_sidebar_child, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Sidebar, removeAll, arginfo_gtk4_void, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Sidebar, getSection, arginfo_sidebar_get_section, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Sidebar, getSections, arginfo_adw_model_snapshot, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Sidebar, getItem, arginfo_sidebar_get_item, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Sidebar, getItems, arginfo_adw_model_snapshot, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Sidebar, setDropPreload, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Sidebar, getDropPreload, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Sidebar, setPlaceholder, arginfo_gtk4_set_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Sidebar, getPlaceholder, arginfo_gtk4_get_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Sidebar, getMode, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Sidebar, setMode, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Sidebar, setSelected, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Sidebar, getSelected, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Sidebar, getSelectedItem, arginfo_sidebar_selected_item, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
#endif

#if ADW_CHECK_VERSION(1, 9, 0)
/* Adw\ViewSwitcherSidebar */

GTK4_METHOD_SET_NULLABLE_WIDGET(Adw_ViewSwitcherSidebar, setPlaceholder, AdwViewSwitcherSidebar, adw_view_switcher_sidebar_set_placeholder)
GTK4_METHOD_GET_OBJECT(Adw_ViewSwitcherSidebar, getPlaceholder, AdwViewSwitcherSidebar, adw_view_switcher_sidebar_get_placeholder)
GTK4_METHOD_GET_LONG(Adw_ViewSwitcherSidebar, getMode, AdwViewSwitcherSidebar, adw_view_switcher_sidebar_get_mode)

PHP_METHOD(Adw_ViewSwitcherSidebar, setMode)
{
	zend_long value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(value)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwViewSwitcherSidebar, self);
	if (value != ADW_SIDEBAR_MODE_SIDEBAR && value != ADW_SIDEBAR_MODE_PAGE) {
		zend_argument_value_error(1, "must be a valid sidebar mode");
		RETURN_THROWS();
	}
	adw_view_switcher_sidebar_set_mode(self, (AdwSidebarMode) value);
}

GTK4_METHOD_SET_NULLABLE_OBJECT(Adw_ViewSwitcherSidebar, setStack, AdwViewSwitcherSidebar,
	adw_view_switcher_sidebar_set_stack, adw_view_stack_ce, AdwViewStack)
GTK4_METHOD_GET_OBJECT(Adw_ViewSwitcherSidebar, getStack, AdwViewSwitcherSidebar, adw_view_switcher_sidebar_get_stack)

static const zend_function_entry adw_view_switcher_sidebar_methods[] = {
	PHP_ME(Adw_ViewSwitcherSidebar, setPlaceholder, arginfo_gtk4_set_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ViewSwitcherSidebar, getPlaceholder, arginfo_gtk4_get_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ViewSwitcherSidebar, getMode, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ViewSwitcherSidebar, setMode, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ViewSwitcherSidebar, setStack, arginfo_adw_view_switcher_set_stack, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ViewSwitcherSidebar, getStack, arginfo_adw_view_switcher_get_stack, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
#endif

/* Adw\Carousel */

static zend_class_entry *adw_carousel_ce;

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_carousel_insert, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, widget, Gtk\\Widget, 0)
	ZEND_ARG_TYPE_INFO(0, position, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_carousel_scroll, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, widget, Gtk\\Widget, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, animate, _IS_BOOL, 0, "true")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_carousel_page, 0, 1, Gtk\\Widget, 1)
	ZEND_ARG_TYPE_INFO(0, index, IS_LONG, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_Carousel, getNthPage)
{
	zend_long index;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(index)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwCarousel, self);
	if (index < 0 || (zend_ulong) index >= adw_carousel_get_n_pages(self)) {
		RETURN_NULL();
	}
	php_gtk4_object_wrap(return_value, G_OBJECT(adw_carousel_get_nth_page(self, (guint) index)));
}

ADW_GET_DOUBLE(Carousel, getPosition, adw_carousel_get_position)
ADW_SET_NUMBER(Carousel, setSpacing, adw_carousel_set_spacing, zend_long, Z_PARAM_LONG,
	value < 0 || (zend_ulong) value > G_MAXUINT)
ADW_SET_NUMBER(Carousel, setRevealDuration, adw_carousel_set_reveal_duration, zend_long, Z_PARAM_LONG,
	value < 0 || (zend_ulong) value > G_MAXUINT)

static gboolean php_adw_carousel_can_add(AdwCarousel *self, GtkWidget *widget)
{
	if (gtk_widget_get_parent(widget) || GTK_WIDGET(self) == widget ||
		gtk_widget_is_ancestor(GTK_WIDGET(self), widget) || GTK_IS_WINDOW(widget)) {
		zend_argument_value_error(1, "must be an unparented page");
		return FALSE;
	}
	return TRUE;
}

PHP_METHOD(Adw_Carousel, append)
{
	zval *value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(value, gtk4_widget_ce)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwCarousel, self);
	GTK4_FETCH_ARG(GtkWidget, widget, value);
	if (!php_adw_carousel_can_add(self, widget)) {
		RETURN_THROWS();
	}
	adw_carousel_append(self, widget);
}

PHP_METHOD(Adw_Carousel, prepend)
{
	zval *value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(value, gtk4_widget_ce)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwCarousel, self);
	GTK4_FETCH_ARG(GtkWidget, widget, value);
	if (!php_adw_carousel_can_add(self, widget)) {
		RETURN_THROWS();
	}
	adw_carousel_prepend(self, widget);
}

PHP_METHOD(Adw_Carousel, insert)
{
	zval *value;
	zend_long position;
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(value, gtk4_widget_ce)
		Z_PARAM_LONG(position)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwCarousel, self);
	GTK4_FETCH_ARG(GtkWidget, widget, value);
	if (!php_adw_carousel_can_add(self, widget)) {
		RETURN_THROWS();
	}
	if (position < -1 || position > G_MAXINT) {
		zend_argument_value_error(2, "must be between -1 and G_MAXINT");
		RETURN_THROWS();
	}
	adw_carousel_insert(self, widget, (int) position);
}

PHP_METHOD(Adw_Carousel, reorder)
{
	zval *value;
	zend_long position;
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(value, gtk4_widget_ce)
		Z_PARAM_LONG(position)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwCarousel, self);
	GTK4_FETCH_ARG(GtkWidget, widget, value);
	if (gtk_widget_get_parent(widget) != GTK_WIDGET(self)) {
		zend_argument_value_error(1, "must belong to this carousel");
		RETURN_THROWS();
	}
	if (position < -1 || position > G_MAXINT) {
		zend_argument_value_error(2, "must be between -1 and G_MAXINT");
		RETURN_THROWS();
	}
	adw_carousel_reorder(self, widget, (int) position);
}

PHP_METHOD(Adw_Carousel, remove)
{
	zval *value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(value, gtk4_widget_ce)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwCarousel, self);
	GTK4_FETCH_ARG(GtkWidget, widget, value);
	if (gtk_widget_get_parent(widget) != GTK_WIDGET(self)) {
		zend_argument_value_error(1, "must belong to this carousel");
		RETURN_THROWS();
	}
	adw_carousel_remove(self, widget);
}

PHP_METHOD(Adw_Carousel, scrollTo)
{
	zval *value;
	bool animate = true;
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_OBJECT_OF_CLASS(value, gtk4_widget_ce)
		Z_PARAM_OPTIONAL
		Z_PARAM_BOOL(animate)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwCarousel, self);
	GTK4_FETCH_ARG(GtkWidget, widget, value);
	if (gtk_widget_get_parent(widget) != GTK_WIDGET(self)) {
		zend_argument_value_error(1, "must belong to this carousel");
		RETURN_THROWS();
	}
	adw_carousel_scroll_to(self, widget, animate);
}

GTK4_METHOD_SET_BOOL(Adw_Carousel, setInteractive, AdwCarousel, adw_carousel_set_interactive)
GTK4_METHOD_GET_BOOL(Adw_Carousel, getInteractive, AdwCarousel, adw_carousel_get_interactive)
GTK4_METHOD_SET_BOOL(Adw_Carousel, setAllowMouseDrag, AdwCarousel, adw_carousel_set_allow_mouse_drag)
GTK4_METHOD_GET_BOOL(Adw_Carousel, getAllowMouseDrag, AdwCarousel, adw_carousel_get_allow_mouse_drag)
GTK4_METHOD_SET_BOOL(Adw_Carousel, setAllowScrollWheel, AdwCarousel, adw_carousel_set_allow_scroll_wheel)
GTK4_METHOD_GET_BOOL(Adw_Carousel, getAllowScrollWheel, AdwCarousel, adw_carousel_get_allow_scroll_wheel)
GTK4_METHOD_SET_BOOL(Adw_Carousel, setAllowLongSwipes, AdwCarousel, adw_carousel_set_allow_long_swipes)
GTK4_METHOD_GET_BOOL(Adw_Carousel, getAllowLongSwipes, AdwCarousel, adw_carousel_get_allow_long_swipes)
GTK4_METHOD_GET_LONG(Adw_Carousel, getSpacing, AdwCarousel, adw_carousel_get_spacing)
GTK4_METHOD_GET_LONG(Adw_Carousel, getRevealDuration, AdwCarousel, adw_carousel_get_reveal_duration)
GTK4_METHOD_GET_LONG(Adw_Carousel, getNPages, AdwCarousel, adw_carousel_get_n_pages)

static const zend_function_entry adw_carousel_methods[] = {
	ADW_SWIPEABLE_METHODS
	PHP_ME(Adw_Carousel, getNthPage, arginfo_carousel_page, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Carousel, getPosition, arginfo_adw_get_double, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Carousel, setSpacing, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Carousel, setRevealDuration, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Carousel, append, arginfo_gtk4_set_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Carousel, prepend, arginfo_gtk4_set_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Carousel, insert, arginfo_carousel_insert, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Carousel, reorder, arginfo_carousel_insert, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Carousel, remove, arginfo_gtk4_set_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Carousel, scrollTo, arginfo_carousel_scroll, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Carousel, setInteractive, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Carousel, getInteractive, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Carousel, setAllowMouseDrag, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Carousel, getAllowMouseDrag, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Carousel, setAllowScrollWheel, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Carousel, getAllowScrollWheel, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Carousel, setAllowLongSwipes, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Carousel, getAllowLongSwipes, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Carousel, getSpacing, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Carousel, getRevealDuration, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Carousel, getNPages, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Adw\CarouselIndicatorDots */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_indicator_set_carousel, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, carousel, Adw\\Carousel, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_indicator_get_carousel, 0, 0, Adw\\Carousel, 1)
ZEND_END_ARG_INFO()

GTK4_METHOD_SET_NULLABLE_OBJECT(Adw_CarouselIndicatorDots, setCarousel, AdwCarouselIndicatorDots,
	adw_carousel_indicator_dots_set_carousel, adw_carousel_ce, AdwCarousel)
GTK4_METHOD_GET_OBJECT(Adw_CarouselIndicatorDots, getCarousel, AdwCarouselIndicatorDots,
	adw_carousel_indicator_dots_get_carousel)

static const zend_function_entry adw_carousel_indicator_dots_methods[] = {
	PHP_ME(Adw_CarouselIndicatorDots, setCarousel, arginfo_indicator_set_carousel, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_CarouselIndicatorDots, getCarousel, arginfo_indicator_get_carousel, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Adw\CarouselIndicatorLines */

GTK4_METHOD_SET_NULLABLE_OBJECT(Adw_CarouselIndicatorLines, setCarousel, AdwCarouselIndicatorLines,
	adw_carousel_indicator_lines_set_carousel, adw_carousel_ce, AdwCarousel)
GTK4_METHOD_GET_OBJECT(Adw_CarouselIndicatorLines, getCarousel, AdwCarouselIndicatorLines,
	adw_carousel_indicator_lines_get_carousel)

static const zend_function_entry adw_carousel_indicator_lines_methods[] = {
	PHP_ME(Adw_CarouselIndicatorLines, setCarousel, arginfo_indicator_set_carousel, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_CarouselIndicatorLines, getCarousel, arginfo_indicator_get_carousel, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Adw\SwipeTracker */

static zend_class_entry *adw_swipe_tracker_ce;

ZEND_BEGIN_ARG_INFO_EX(arginfo_tracker_construct, 0, 0, 1)
	ZEND_ARG_OBJ_INFO(0, swipeable, Adw\\Swipeable, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_tracker_widget, 0, 0, Adw\\Swipeable, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_SwipeTracker, __construct)
{
	zval *value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(value, adw_swipeable_ce)
	ZEND_PARSE_PARAMETERS_END();
	/* Userland implementations need not wrap a native widget. */
	if (!instanceof_function(Z_OBJCE_P(value), gtk4_widget_ce)) {
		zend_argument_type_error(1, "must be a native swipeable widget");
		RETURN_THROWS();
	}
	GTK4_FETCH_ARG(GtkWidget, widget, value);
	if (!ADW_IS_SWIPEABLE(widget)) {
		zend_argument_type_error(1, "must implement AdwSwipeable natively");
		RETURN_THROWS();
	}
	if (php_gtk4_construct(ZEND_THIS, "swipeable", widget, NULL)) {
		zend_update_property(adw_swipe_tracker_ce, Z_OBJ_P(ZEND_THIS), ZEND_STRL("target"), value);
	}
}

GTK4_METHOD_GET_OBJECT(Adw_SwipeTracker, getSwipeable, AdwSwipeTracker, adw_swipe_tracker_get_swipeable)
ADW_SET_NUMBER(SwipeTracker, shiftPosition, adw_swipe_tracker_shift_position, double, Z_PARAM_DOUBLE, !zend_finite(value))
GTK4_METHOD_SET_BOOL(Adw_SwipeTracker, setEnabled, AdwSwipeTracker, adw_swipe_tracker_set_enabled)
GTK4_METHOD_GET_BOOL(Adw_SwipeTracker, getEnabled, AdwSwipeTracker, adw_swipe_tracker_get_enabled)
GTK4_METHOD_SET_BOOL(Adw_SwipeTracker, setReversed, AdwSwipeTracker, adw_swipe_tracker_set_reversed)
GTK4_METHOD_GET_BOOL(Adw_SwipeTracker, getReversed, AdwSwipeTracker, adw_swipe_tracker_get_reversed)
GTK4_METHOD_SET_BOOL(Adw_SwipeTracker, setAllowMouseDrag, AdwSwipeTracker, adw_swipe_tracker_set_allow_mouse_drag)
GTK4_METHOD_GET_BOOL(Adw_SwipeTracker, getAllowMouseDrag, AdwSwipeTracker, adw_swipe_tracker_get_allow_mouse_drag)
GTK4_METHOD_SET_BOOL(Adw_SwipeTracker, setAllowLongSwipes, AdwSwipeTracker, adw_swipe_tracker_set_allow_long_swipes)
GTK4_METHOD_GET_BOOL(Adw_SwipeTracker, getAllowLongSwipes, AdwSwipeTracker, adw_swipe_tracker_get_allow_long_swipes)
GTK4_METHOD_SET_BOOL(Adw_SwipeTracker, setLowerOvershoot, AdwSwipeTracker, adw_swipe_tracker_set_lower_overshoot)
GTK4_METHOD_GET_BOOL(Adw_SwipeTracker, getLowerOvershoot, AdwSwipeTracker, adw_swipe_tracker_get_lower_overshoot)
GTK4_METHOD_SET_BOOL(Adw_SwipeTracker, setUpperOvershoot, AdwSwipeTracker, adw_swipe_tracker_set_upper_overshoot)
GTK4_METHOD_GET_BOOL(Adw_SwipeTracker, getUpperOvershoot, AdwSwipeTracker, adw_swipe_tracker_get_upper_overshoot)
#if ADW_CHECK_VERSION(1, 5, 0)
GTK4_METHOD_SET_BOOL(Adw_SwipeTracker, setAllowWindowHandle, AdwSwipeTracker, adw_swipe_tracker_set_allow_window_handle)
GTK4_METHOD_GET_BOOL(Adw_SwipeTracker, getAllowWindowHandle, AdwSwipeTracker, adw_swipe_tracker_get_allow_window_handle)
#endif

static const zend_function_entry adw_swipe_tracker_methods[] = {
	PHP_ME(Adw_SwipeTracker, __construct, arginfo_tracker_construct, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SwipeTracker, getSwipeable, arginfo_tracker_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SwipeTracker, shiftPosition, arginfo_gtk4_set_double, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SwipeTracker, setEnabled, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SwipeTracker, getEnabled, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SwipeTracker, setReversed, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SwipeTracker, getReversed, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SwipeTracker, setAllowMouseDrag, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SwipeTracker, getAllowMouseDrag, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SwipeTracker, setAllowLongSwipes, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SwipeTracker, getAllowLongSwipes, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SwipeTracker, setLowerOvershoot, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SwipeTracker, getLowerOvershoot, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SwipeTracker, setUpperOvershoot, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SwipeTracker, getUpperOvershoot, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
#if ADW_CHECK_VERSION(1, 5, 0)
	PHP_ME(Adw_SwipeTracker, setAllowWindowHandle, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_SwipeTracker, getAllowWindowHandle, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
#endif
	PHP_FE_END
};

/* Adw\Avatar */

GTK4_METHOD_SET_NULLABLE_STRING(Adw_Avatar, setText, AdwAvatar, adw_avatar_set_text)
GTK4_METHOD_GET_NULLABLE_STRING(Adw_Avatar, getText, AdwAvatar, adw_avatar_get_text)
GTK4_METHOD_SET_NULLABLE_STRING(Adw_Avatar, setIconName, AdwAvatar, adw_avatar_set_icon_name)
GTK4_METHOD_GET_NULLABLE_STRING(Adw_Avatar, getIconName, AdwAvatar, adw_avatar_get_icon_name)
GTK4_METHOD_SET_BOOL(Adw_Avatar, setShowInitials, AdwAvatar, adw_avatar_set_show_initials)
GTK4_METHOD_GET_BOOL(Adw_Avatar, getShowInitials, AdwAvatar, adw_avatar_get_show_initials)
PHP_METHOD(Adw_Avatar, setSize)
{
	zend_long value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(value)
	ZEND_PARSE_PARAMETERS_END();
	if (value < -1 || value > G_MAXINT) {
		zend_argument_value_error(1, "is outside the supported range for size");
		RETURN_THROWS();
	}
	GTK4_FETCH(AdwAvatar, self);
	adw_avatar_set_size(self, (int) value);
}

GTK4_METHOD_GET_LONG(Adw_Avatar, getSize, AdwAvatar, adw_avatar_get_size)

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_avatar_set_image, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, image, G\\Object, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_avatar_get_image, 0, 0, G\\Object, 1)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_Avatar, setCustomImage)
{
	zval *image;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(image, gtk4_object_ce)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwAvatar, self);
	if (!image) {
		adw_avatar_set_custom_image(self, NULL);
		return;
	}

	GTK4_FETCH_ARG(GObject, object, image);
	if (!GDK_IS_PAINTABLE(object)) {
		zend_argument_type_error(1, "must implement GdkPaintable");
		RETURN_THROWS();
	}
	adw_avatar_set_custom_image(self, GDK_PAINTABLE(object));
}

GTK4_METHOD_GET_OBJECT(Adw_Avatar, getCustomImage, AdwAvatar, adw_avatar_get_custom_image)

static const zend_function_entry adw_avatar_methods[] = {
	PHP_ME(Adw_Avatar, setText, arginfo_gtk4_set_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Avatar, getText, arginfo_gtk4_get_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Avatar, setIconName, arginfo_gtk4_set_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Avatar, getIconName, arginfo_gtk4_get_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Avatar, setShowInitials, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Avatar, getShowInitials, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Avatar, setSize, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Avatar, getSize, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Avatar, setCustomImage, arginfo_avatar_set_image, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Avatar, getCustomImage, arginfo_avatar_get_image, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Adw\ButtonContent */

GTK4_METHOD_SET_STRING(Adw_ButtonContent, setLabel, AdwButtonContent, adw_button_content_set_label)
GTK4_METHOD_GET_STRING(Adw_ButtonContent, getLabel, AdwButtonContent, adw_button_content_get_label)
GTK4_METHOD_SET_STRING(Adw_ButtonContent, setIconName, AdwButtonContent, adw_button_content_set_icon_name)
GTK4_METHOD_GET_STRING(Adw_ButtonContent, getIconName, AdwButtonContent, adw_button_content_get_icon_name)
GTK4_METHOD_SET_BOOL(Adw_ButtonContent, setUseUnderline, AdwButtonContent, adw_button_content_set_use_underline)
GTK4_METHOD_GET_BOOL(Adw_ButtonContent, getUseUnderline, AdwButtonContent, adw_button_content_get_use_underline)
GTK4_METHOD_SET_BOOL(Adw_ButtonContent, setCanShrink, AdwButtonContent, adw_button_content_set_can_shrink)
GTK4_METHOD_GET_BOOL(Adw_ButtonContent, getCanShrink, AdwButtonContent, adw_button_content_get_can_shrink)

static const zend_function_entry adw_button_content_methods[] = {
	PHP_ME(Adw_ButtonContent, setLabel, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ButtonContent, getLabel, arginfo_gtk4_get_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ButtonContent, setIconName, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ButtonContent, getIconName, arginfo_gtk4_get_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ButtonContent, setUseUnderline, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ButtonContent, getUseUnderline, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ButtonContent, setCanShrink, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_ButtonContent, getCanShrink, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

#if ADW_CHECK_VERSION(1, 7, 0)
/* Adw\WrapBox */

ADW_WRAP_INTS(WrapBox, wrap_box)
#undef ADW_WRAP_INTS
#undef ADW_LAYOUT_INT

GTK4_METHOD_SET_BOOL(Adw_WrapBox, setJustifyLastLine, AdwWrapBox, adw_wrap_box_set_justify_last_line)
GTK4_METHOD_GET_BOOL(Adw_WrapBox, getJustifyLastLine, AdwWrapBox, adw_wrap_box_get_justify_last_line)
GTK4_METHOD_SET_BOOL(Adw_WrapBox, setLineHomogeneous, AdwWrapBox, adw_wrap_box_set_line_homogeneous)
GTK4_METHOD_GET_BOOL(Adw_WrapBox, getLineHomogeneous, AdwWrapBox, adw_wrap_box_get_line_homogeneous)
GTK4_METHOD_SET_BOOL(Adw_WrapBox, setWrapReverse, AdwWrapBox, adw_wrap_box_set_wrap_reverse)
GTK4_METHOD_GET_BOOL(Adw_WrapBox, getWrapReverse, AdwWrapBox, adw_wrap_box_get_wrap_reverse)

PHP_METHOD(Adw_WrapBox, setAlign)
{
	double value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_DOUBLE(value)
	ZEND_PARSE_PARAMETERS_END();
	if (!(value >= 0.0 && value <= 1.0)) {
		zend_argument_value_error(1, "must be between 0 and 1");
		RETURN_THROWS();
	}
	GTK4_FETCH(AdwWrapBox, self);
	adw_wrap_box_set_align(self, (float) value);
}

GTK4_METHOD_GET_DOUBLE(Adw_WrapBox, getAlign, AdwWrapBox, adw_wrap_box_get_align)

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_wrap_box_after, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, child, Gtk\\Widget, 0)
	ZEND_ARG_OBJ_INFO(0, sibling, Gtk\\Widget, 1)
ZEND_END_ARG_INFO()

static bool php_gtk4_wrap_box_check_child(AdwWrapBox *self, GtkWidget *child, bool existing)
{
	if (existing) {
		if (gtk_widget_get_parent(child) != GTK_WIDGET(self)) {
			zend_argument_value_error(1, "must be a child of this box");
			return false;
		}
	} else if (gtk_widget_get_parent(child) || child == GTK_WIDGET(self) ||
		gtk_widget_is_ancestor(GTK_WIDGET(self), child)) {
		zend_argument_value_error(1, "must be an unparented widget outside this box");
		return false;
	}
	return true;
}

static void php_gtk4_wrap_box_place(INTERNAL_FUNCTION_PARAMETERS, bool reorder)
{
	zval *zchild, *zsibling;
	GtkWidget *sibling = NULL;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(zchild, gtk4_widget_ce)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(zsibling, gtk4_widget_ce)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwWrapBox, self);
	GTK4_FETCH_ARG(GtkWidget, child, zchild);
	if (zsibling) {
		GTK4_FETCH_ARG(GtkWidget, widget, zsibling);
		if (widget == child || gtk_widget_get_parent(widget) != GTK_WIDGET(self)) {
			zend_argument_value_error(2, "must be another child of this box or null");
			RETURN_THROWS();
		}
		sibling = widget;
	}
	if (!php_gtk4_wrap_box_check_child(self, child, reorder)) {
		RETURN_THROWS();
	}
	if (reorder) {
		adw_wrap_box_reorder_child_after(self, child, sibling);
	} else {
		adw_wrap_box_insert_child_after(self, child, sibling);
	}
}

PHP_METHOD(Adw_WrapBox, insertChildAfter)
{
	php_gtk4_wrap_box_place(INTERNAL_FUNCTION_PARAM_PASSTHRU, false);
}

PHP_METHOD(Adw_WrapBox, reorderChildAfter)
{
	php_gtk4_wrap_box_place(INTERNAL_FUNCTION_PARAM_PASSTHRU, true);
}

static void php_gtk4_wrap_box_child(INTERNAL_FUNCTION_PARAMETERS, void (*action)(AdwWrapBox *, GtkWidget *))
{
	zval *zchild;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(zchild, gtk4_widget_ce)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwWrapBox, self);
	GTK4_FETCH_ARG(GtkWidget, child, zchild);
	if (!php_gtk4_wrap_box_check_child(self, child, action == adw_wrap_box_remove)) {
		RETURN_THROWS();
	}
	action(self, child);
}

PHP_METHOD(Adw_WrapBox, append)
{
	php_gtk4_wrap_box_child(INTERNAL_FUNCTION_PARAM_PASSTHRU, adw_wrap_box_append);
}

PHP_METHOD(Adw_WrapBox, prepend)
{
	php_gtk4_wrap_box_child(INTERNAL_FUNCTION_PARAM_PASSTHRU, adw_wrap_box_prepend);
}

PHP_METHOD(Adw_WrapBox, remove)
{
	php_gtk4_wrap_box_child(INTERNAL_FUNCTION_PARAM_PASSTHRU, adw_wrap_box_remove);
}

#if ADW_CHECK_VERSION(1, 8, 0)
GTK4_METHOD_VOID(Adw_WrapBox, removeAll, AdwWrapBox, adw_wrap_box_remove_all)
#endif

static const zend_function_entry adw_wrap_box_methods[] = {
	PHP_ME(Adw_WrapBox, setChildSpacing, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapBox, getChildSpacing, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapBox, setLineSpacing, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapBox, getLineSpacing, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapBox, setNaturalLineLength, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapBox, getNaturalLineLength, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapBox, setPackDirection, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapBox, getPackDirection, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapBox, setJustify, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapBox, getJustify, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapBox, setWrapPolicy, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapBox, getWrapPolicy, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapBox, setChildSpacingUnit, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapBox, getChildSpacingUnit, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapBox, setLineSpacingUnit, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapBox, getLineSpacingUnit, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapBox, setNaturalLineLengthUnit, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapBox, getNaturalLineLengthUnit, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapBox, setJustifyLastLine, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapBox, getJustifyLastLine, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapBox, setLineHomogeneous, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapBox, getLineHomogeneous, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapBox, setWrapReverse, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapBox, getWrapReverse, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapBox, setAlign, arginfo_gtk4_set_double, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapBox, getAlign, arginfo_gtk4_get_double, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapBox, append, arginfo_gtk4_set_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapBox, prepend, arginfo_gtk4_set_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapBox, remove, arginfo_gtk4_set_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapBox, insertChildAfter, arginfo_wrap_box_after, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_WrapBox, reorderChildAfter, arginfo_wrap_box_after, ZEND_ACC_PUBLIC)
#if ADW_CHECK_VERSION(1, 8, 0)
	PHP_ME(Adw_WrapBox, removeAll, arginfo_gtk4_void, ZEND_ACC_PUBLIC)
#endif
	PHP_FE_END
};
#endif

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

	zend_class_entry swipeable, *widget_ce;
	INIT_NS_CLASS_ENTRY(swipeable, "Adw", "Swipeable", adw_swipeable_methods);
	adw_swipeable_ce = zend_register_internal_interface(&swipeable);

	zend_class_entry condition;
	INIT_NS_CLASS_ENTRY(condition, "Adw", "BreakpointCondition", adw_condition_methods);
	adw_condition_ce = zend_register_internal_class(&condition);
	adw_condition_ce->ce_flags |= ZEND_ACC_FINAL | ZEND_ACC_NOT_SERIALIZABLE;
	adw_condition_ce->create_object = adw_condition_create;
	memcpy(&adw_condition_handlers, zend_get_std_object_handlers(), sizeof(adw_condition_handlers));
	adw_condition_handlers.offset = XtOffsetOf(php_adw_condition, std);
	adw_condition_handlers.free_obj = adw_condition_free;
	adw_condition_handlers.clone_obj = NULL;
	adw_condition_handlers.compare = zend_objects_not_comparable;

	adw_breakpoint_ce = php_gtk4_register_class("Adw\\Breakpoint", gtk4_object_ce,
		ADW_TYPE_BREAKPOINT, adw_breakpoint_methods);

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

	widget_ce = php_gtk4_register_class("Adw\\NavigationView", gtk4_widget_ce,
		ADW_TYPE_NAVIGATION_VIEW, adw_navigation_view_methods);
	zend_class_implements(widget_ce, 1, adw_swipeable_ce);

	php_gtk4_register_class("Adw\\NavigationSplitView", gtk4_widget_ce,
		ADW_TYPE_NAVIGATION_SPLIT_VIEW, adw_navigation_split_view_methods);

	widget_ce = php_gtk4_register_class("Adw\\OverlaySplitView", gtk4_widget_ce,
		ADW_TYPE_OVERLAY_SPLIT_VIEW, adw_overlay_split_view_methods);
	zend_class_implements(widget_ce, 1, adw_swipeable_ce);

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

	php_gtk4_register_class("Adw\\ComboRow", action_row_ce,
		ADW_TYPE_COMBO_ROW, adw_combo_row_methods);

	php_gtk4_register_class("Adw\\SplitButton", gtk4_widget_ce,
		ADW_TYPE_SPLIT_BUTTON, adw_split_button_methods);

#if ADW_CHECK_VERSION(1, 7, 0)
	adw_toggle_ce = php_gtk4_register_class("Adw\\Toggle", gtk4_object_ce,
		ADW_TYPE_TOGGLE, adw_toggle_methods);
#endif

#if ADW_CHECK_VERSION(1, 7, 0)
	php_gtk4_register_class("Adw\\ToggleGroup", gtk4_widget_ce,
		ADW_TYPE_TOGGLE_GROUP, adw_toggle_group_methods);
#endif

#if ADW_CHECK_VERSION(1, 7, 0)
	php_gtk4_register_class("Adw\\InlineViewSwitcher", gtk4_widget_ce,
		ADW_TYPE_INLINE_VIEW_SWITCHER, adw_inline_view_switcher_methods);
#endif

	php_gtk4_register_class("Adw\\Bin", gtk4_widget_ce,
		ADW_TYPE_BIN, adw_bin_methods);

	php_gtk4_register_class("Adw\\BreakpointBin", gtk4_widget_ce,
		ADW_TYPE_BREAKPOINT_BIN, adw_breakpoint_bin_methods);

#if ADW_CHECK_VERSION(1, 6, 0)
	widget_ce = php_gtk4_register_class("Adw\\BottomSheet", gtk4_widget_ce,
		ADW_TYPE_BOTTOM_SHEET, adw_bottom_sheet_methods);
	zend_class_implements(widget_ce, 1, adw_swipeable_ce);
#endif

	php_gtk4_register_class("Adw\\ClampLayout", gtk4_layout_manager_ce,
		ADW_TYPE_CLAMP_LAYOUT, adw_clamp_layout_methods);

	php_gtk4_register_class("Adw\\ClampScrollable", gtk4_widget_ce,
		ADW_TYPE_CLAMP_SCROLLABLE, adw_clamp_scrollable_methods);

#if ADW_CHECK_VERSION(1, 7, 0)
	php_gtk4_register_class("Adw\\WrapLayout", gtk4_layout_manager_ce,
		ADW_TYPE_WRAP_LAYOUT, adw_wrap_layout_methods);
#endif

#if ADW_CHECK_VERSION(1, 8, 0)
	php_gtk4_register_class("Adw\\ShortcutLabel", gtk4_widget_ce,
		ADW_TYPE_SHORTCUT_LABEL, adw_shortcut_label_methods);
#endif

#if ADW_CHECK_VERSION(1, 8, 0)
	adw_shortcuts_item_ce = php_gtk4_register_class("Adw\\ShortcutsItem", gtk4_object_ce,
		ADW_TYPE_SHORTCUTS_ITEM, adw_shortcuts_item_methods);
#endif

#if ADW_CHECK_VERSION(1, 8, 0)
	adw_shortcuts_section_ce = php_gtk4_register_class("Adw\\ShortcutsSection", gtk4_object_ce,
		ADW_TYPE_SHORTCUTS_SECTION, adw_shortcuts_section_methods);
#endif

#if ADW_CHECK_VERSION(1, 8, 0)
	php_gtk4_register_class("Adw\\ShortcutsDialog", adw_dialog_ce,
		ADW_TYPE_SHORTCUTS_DIALOG, adw_shortcuts_dialog_methods);
#endif

#if ADW_CHECK_VERSION(1, 9, 0)
	adw_sidebar_item_ce = php_gtk4_register_class("Adw\\SidebarItem", gtk4_object_ce,
		ADW_TYPE_SIDEBAR_ITEM, adw_sidebar_item_methods);
#endif

#if ADW_CHECK_VERSION(1, 9, 0)
	adw_sidebar_section_ce = php_gtk4_register_class("Adw\\SidebarSection", gtk4_object_ce,
		ADW_TYPE_SIDEBAR_SECTION, adw_sidebar_section_methods);
#endif

#if ADW_CHECK_VERSION(1, 9, 0)
	php_gtk4_register_class("Adw\\Sidebar", gtk4_widget_ce,
		ADW_TYPE_SIDEBAR, adw_sidebar_methods);
#endif

#if ADW_CHECK_VERSION(1, 9, 0)
	php_gtk4_register_class("Adw\\ViewSwitcherSidebar", gtk4_widget_ce,
		ADW_TYPE_VIEW_SWITCHER_SIDEBAR, adw_view_switcher_sidebar_methods);
#endif

	adw_carousel_ce = php_gtk4_register_class("Adw\\Carousel", gtk4_widget_ce,
		ADW_TYPE_CAROUSEL, adw_carousel_methods);
	zend_class_implements(adw_carousel_ce, 1, adw_swipeable_ce);

	php_gtk4_register_class("Adw\\CarouselIndicatorDots", gtk4_widget_ce,
		ADW_TYPE_CAROUSEL_INDICATOR_DOTS, adw_carousel_indicator_dots_methods);

	php_gtk4_register_class("Adw\\CarouselIndicatorLines", gtk4_widget_ce,
		ADW_TYPE_CAROUSEL_INDICATOR_LINES, adw_carousel_indicator_lines_methods);

	adw_swipe_tracker_ce = php_gtk4_register_class("Adw\\SwipeTracker", gtk4_object_ce,
		ADW_TYPE_SWIPE_TRACKER, adw_swipe_tracker_methods);
	zend_declare_property_null(adw_swipe_tracker_ce, ZEND_STRL("target"), ZEND_ACC_PRIVATE);

	php_gtk4_register_class("Adw\\Avatar", gtk4_widget_ce,
		ADW_TYPE_AVATAR, adw_avatar_methods);

	php_gtk4_register_class("Adw\\ButtonContent", gtk4_widget_ce,
		ADW_TYPE_BUTTON_CONTENT, adw_button_content_methods);

#if ADW_CHECK_VERSION(1, 7, 0)
	php_gtk4_register_class("Adw\\WrapBox", gtk4_widget_ce,
		ADW_TYPE_WRAP_BOX, adw_wrap_box_methods);
#endif

	php_gtk4_register_class("Adw\\WindowTitle", gtk4_widget_ce,
		ADW_TYPE_WINDOW_TITLE, adw_window_title_methods);

	php_gtk4_register_class("Adw\\Banner", gtk4_widget_ce,
		ADW_TYPE_BANNER, adw_banner_methods);

#if ADW_CHECK_VERSION(1, 6, 0)
	php_gtk4_register_class("Adw\\Spinner", gtk4_widget_ce,
		ADW_TYPE_SPINNER, NULL);
#endif

	zend_class_entry *pages_ce = php_gtk4_register_class("Adw\\ViewStackPages", gtk4_object_ce,
		ADW_TYPE_VIEW_STACK_PAGES, adw_view_stack_pages_methods);
	pages_ce->ce_flags |= ZEND_ACC_FINAL;
	zend_declare_property_null(pages_ce, ZEND_STRL("stack"), ZEND_ACC_PRIVATE);
	adw_view_stack_page_ce = php_gtk4_register_class("Adw\\ViewStackPage", gtk4_object_ce,
		ADW_TYPE_VIEW_STACK_PAGE, adw_view_stack_page_methods);
}
