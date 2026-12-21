/*
 * php-gtk4: GTK 4 and libadwaita bindings for PHP
 *
 * Copyright (c) 2026 Serhii Cherneha
 * Licensed under the CSSM-ULv2. See LICENSE for details.
 *
 * Gtk\Widget, the base class of every widget.
 */

#include "../php_gtk4.h"
#include "arginfo.h"

zend_class_entry *gtk4_widget_ce;
zend_class_entry *gtk4_layout_manager_ce;

GTK4_METHOD_GET_OBJECT(Gtk_LayoutManager, getWidget, GtkLayoutManager, gtk_layout_manager_get_widget)
GTK4_METHOD_VOID(Gtk_LayoutManager, layoutChanged, GtkLayoutManager, gtk_layout_manager_layout_changed)

static const zend_function_entry gtk_layout_manager_methods[] = {
	PHP_ME(Gtk_LayoutManager, getWidget, arginfo_gtk4_get_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_LayoutManager, layoutChanged, arginfo_gtk4_void, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_widget_get_layout, 0, 0, Gtk\\LayoutManager, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_widget_set_layout, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, manager, Gtk\\LayoutManager, 1)
ZEND_END_ARG_INFO()

GTK4_METHOD_GET_OBJECT(Gtk_Widget, getLayoutManager, GtkWidget, gtk_widget_get_layout_manager)

PHP_METHOD(Gtk_Widget, setLayoutManager)
{
	zval *value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(value, gtk4_layout_manager_ce)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(GtkWidget, self);
	if (!value) {
		gtk_widget_set_layout_manager(self, NULL);
		return;
	}
	GTK4_FETCH_ARG(GtkLayoutManager, manager, value);
	if (gtk_widget_get_layout_manager(self) == manager) {
		return;
	}
	if (gtk_layout_manager_get_widget(manager)) {
		zend_argument_value_error(1, "already belongs to another widget");
		RETURN_THROWS();
	}
	gtk_widget_set_layout_manager(self, g_object_ref(manager));
}

PHP_METHOD(Gtk_Widget, show)
{
	ZEND_PARSE_PARAMETERS_NONE();
	GTK4_FETCH(GtkWidget, self);
	gtk_widget_set_visible(self, TRUE);
}

PHP_METHOD(Gtk_Widget, hide)
{
	ZEND_PARSE_PARAMETERS_NONE();
	GTK4_FETCH(GtkWidget, self);
	gtk_widget_set_visible(self, FALSE);
}

PHP_METHOD(Gtk_Widget, hasCssClass)
{
	zend_string *css_class;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(css_class)
	ZEND_PARSE_PARAMETERS_END();

	GTK4_FETCH(GtkWidget, self);
	RETURN_BOOL(gtk_widget_has_css_class(self, ZSTR_VAL(css_class)));
}

PHP_METHOD(Gtk_Widget, setSizeRequest)
{
	zend_long width, height;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(width)
		Z_PARAM_LONG(height)
	ZEND_PARSE_PARAMETERS_END();

	GTK4_FETCH(GtkWidget, self);
	gtk_widget_set_size_request(self, (int) width, (int) height);
}

GTK4_METHOD_SET_BOOL(Gtk_Widget, setVisible, GtkWidget, gtk_widget_set_visible)
GTK4_METHOD_GET_BOOL(Gtk_Widget, getVisible, GtkWidget, gtk_widget_get_visible)
GTK4_METHOD_SET_BOOL(Gtk_Widget, setSensitive, GtkWidget, gtk_widget_set_sensitive)
GTK4_METHOD_GET_BOOL(Gtk_Widget, getSensitive, GtkWidget, gtk_widget_get_sensitive)
GTK4_METHOD_SET_STRING(Gtk_Widget, addCssClass, GtkWidget, gtk_widget_add_css_class)
GTK4_METHOD_SET_STRING(Gtk_Widget, removeCssClass, GtkWidget, gtk_widget_remove_css_class)
GTK4_METHOD_SET_BOOL(Gtk_Widget, setHexpand, GtkWidget, gtk_widget_set_hexpand)
GTK4_METHOD_SET_BOOL(Gtk_Widget, setVexpand, GtkWidget, gtk_widget_set_vexpand)
GTK4_METHOD_SET_LONG(Gtk_Widget, setHalign, GtkWidget, gtk_widget_set_halign)
GTK4_METHOD_SET_LONG(Gtk_Widget, setValign, GtkWidget, gtk_widget_set_valign)
GTK4_METHOD_SET_LONG(Gtk_Widget, setMarginTop, GtkWidget, gtk_widget_set_margin_top)
GTK4_METHOD_SET_LONG(Gtk_Widget, setMarginBottom, GtkWidget, gtk_widget_set_margin_bottom)
GTK4_METHOD_SET_LONG(Gtk_Widget, setMarginStart, GtkWidget, gtk_widget_set_margin_start)
GTK4_METHOD_SET_LONG(Gtk_Widget, setMarginEnd, GtkWidget, gtk_widget_set_margin_end)
GTK4_METHOD_SET_NULLABLE_STRING(Gtk_Widget, setTooltipText, GtkWidget, gtk_widget_set_tooltip_text)
GTK4_METHOD_GET_BOOL(Gtk_Widget, grabFocus, GtkWidget, gtk_widget_grab_focus)
GTK4_METHOD_GET_BOOL(Gtk_Widget, activate, GtkWidget, gtk_widget_activate)
GTK4_METHOD_GET_OBJECT(Gtk_Widget, getParent, GtkWidget, gtk_widget_get_parent)
GTK4_METHOD_GET_OBJECT(Gtk_Widget, getFirstChild, GtkWidget, gtk_widget_get_first_child)
GTK4_METHOD_GET_OBJECT(Gtk_Widget, getNextSibling, GtkWidget, gtk_widget_get_next_sibling)

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gtk_widget_css_class, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, cssClass, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gtk_widget_has_css_class, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, cssClass, IS_STRING, 0)
ZEND_END_ARG_INFO()

static const zend_function_entry gtk_widget_methods[] = {
	PHP_ME(Gtk_Widget, getLayoutManager, arginfo_widget_get_layout, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Widget, setLayoutManager, arginfo_widget_set_layout, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Widget, show, arginfo_gtk4_void, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Widget, hide, arginfo_gtk4_void, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Widget, setVisible, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Widget, getVisible, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Widget, setSensitive, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Widget, getSensitive, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Widget, addCssClass, arginfo_gtk_widget_css_class, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Widget, removeCssClass, arginfo_gtk_widget_css_class, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Widget, hasCssClass, arginfo_gtk_widget_has_css_class, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Widget, setHexpand, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Widget, setVexpand, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Widget, setHalign, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Widget, setValign, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Widget, setMarginTop, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Widget, setMarginBottom, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Widget, setMarginStart, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Widget, setMarginEnd, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Widget, setSizeRequest, arginfo_gtk4_set_size, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Widget, setTooltipText, arginfo_gtk4_set_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Widget, grabFocus, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Widget, activate, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Widget, getParent, arginfo_gtk4_get_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Widget, getFirstChild, arginfo_gtk4_get_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Widget, getNextSibling, arginfo_gtk4_get_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

void php_gtk4_widget_minit(void)
{
	gtk4_layout_manager_ce = php_gtk4_register_class("Gtk\\LayoutManager", gtk4_object_ce,
		GTK_TYPE_LAYOUT_MANAGER, gtk_layout_manager_methods);
	gtk4_widget_ce = php_gtk4_register_class("Gtk\\Widget", gtk4_object_ce,
		GTK_TYPE_WIDGET, gtk_widget_methods);
}
