/*
 * php-gtk4: GTK 4 and libadwaita bindings for PHP
 *
 * Copyright (c) 2026 Serhii Cherneha
 * Licensed under the MIT License. See LICENSE for details.
 *
 * Container widgets: Gtk\Box, Gtk\ScrolledWindow, Gtk\ListBox, Gtk\ListBoxRow.
 */

#include "../php_gtk4.h"
#include "arginfo.h"

zend_class_entry *gtk4_list_box_row_ce;

/* Gtk\Box */

PHP_METHOD(Gtk_Box, __construct)
{
	zend_long orientation = GTK_ORIENTATION_HORIZONTAL, spacing = 0;

	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(orientation)
		Z_PARAM_LONG(spacing)
	ZEND_PARSE_PARAMETERS_END();

	php_gtk4_construct(ZEND_THIS,
		"orientation", (gint) orientation,
		"spacing", (gint) spacing,
		NULL);
}

static void php_gtk4_box_set_orientation(GtkBox *box, int orientation)
{
	gtk_orientable_set_orientation(GTK_ORIENTABLE(box), (GtkOrientation) orientation);
}

GTK4_METHOD_SET_WIDGET(Gtk_Box, append, GtkBox, gtk_box_append)
GTK4_METHOD_SET_WIDGET(Gtk_Box, prepend, GtkBox, gtk_box_prepend)
GTK4_METHOD_SET_WIDGET(Gtk_Box, remove, GtkBox, gtk_box_remove)
GTK4_METHOD_SET_LONG(Gtk_Box, setSpacing, GtkBox, gtk_box_set_spacing)
GTK4_METHOD_GET_LONG(Gtk_Box, getSpacing, GtkBox, gtk_box_get_spacing)
GTK4_METHOD_SET_BOOL(Gtk_Box, setHomogeneous, GtkBox, gtk_box_set_homogeneous)
GTK4_METHOD_SET_LONG(Gtk_Box, setOrientation, GtkBox, php_gtk4_box_set_orientation)

ZEND_BEGIN_ARG_INFO_EX(arginfo_gtk_box___construct, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, orientation, IS_LONG, 0, "Gtk\\Orientation::HORIZONTAL")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, spacing, IS_LONG, 0, "0")
ZEND_END_ARG_INFO()

static const zend_function_entry gtk_box_methods[] = {
	PHP_ME(Gtk_Box, __construct, arginfo_gtk_box___construct, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Box, append, arginfo_gtk4_set_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Box, prepend, arginfo_gtk4_set_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Box, remove, arginfo_gtk4_set_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Box, setSpacing, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Box, getSpacing, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Box, setHomogeneous, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Box, setOrientation, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Gtk\ScrolledWindow */

PHP_METHOD(Gtk_ScrolledWindow, setPolicy)
{
	zend_long hscrollbar, vscrollbar;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(hscrollbar)
		Z_PARAM_LONG(vscrollbar)
	ZEND_PARSE_PARAMETERS_END();

	GTK4_FETCH(GtkScrolledWindow, self);
	gtk_scrolled_window_set_policy(self, (GtkPolicyType) hscrollbar, (GtkPolicyType) vscrollbar);
}

GTK4_METHOD_SET_NULLABLE_WIDGET(Gtk_ScrolledWindow, setChild, GtkScrolledWindow, gtk_scrolled_window_set_child)
GTK4_METHOD_SET_BOOL(Gtk_ScrolledWindow, setPropagateNaturalHeight, GtkScrolledWindow,
	gtk_scrolled_window_set_propagate_natural_height)

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gtk_scrolled_window_set_policy, 0, 2, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, hscrollbarPolicy, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, vscrollbarPolicy, IS_LONG, 0)
ZEND_END_ARG_INFO()

static const zend_function_entry gtk_scrolled_window_methods[] = {
	PHP_ME(Gtk_ScrolledWindow, setChild, arginfo_gtk4_set_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_ScrolledWindow, setPolicy, arginfo_gtk_scrolled_window_set_policy, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_ScrolledWindow, setPropagateNaturalHeight, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Gtk\ListBox */

GTK4_METHOD_SET_WIDGET(Gtk_ListBox, append, GtkListBox, gtk_list_box_append)
GTK4_METHOD_SET_WIDGET(Gtk_ListBox, prepend, GtkListBox, gtk_list_box_prepend)
GTK4_METHOD_SET_WIDGET(Gtk_ListBox, remove, GtkListBox, gtk_list_box_remove)
GTK4_METHOD_SET_LONG(Gtk_ListBox, setSelectionMode, GtkListBox, gtk_list_box_set_selection_mode)
GTK4_METHOD_GET_OBJECT(Gtk_ListBox, getSelectedRow, GtkListBox, gtk_list_box_get_selected_row)

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_gtk_list_box_get_selected_row, 0, 0, Gtk\\ListBoxRow, 1)
ZEND_END_ARG_INFO()

static const zend_function_entry gtk_list_box_methods[] = {
	PHP_ME(Gtk_ListBox, append, arginfo_gtk4_set_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_ListBox, prepend, arginfo_gtk4_set_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_ListBox, remove, arginfo_gtk4_set_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_ListBox, setSelectionMode, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_ListBox, getSelectedRow, arginfo_gtk_list_box_get_selected_row, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Gtk\ListBoxRow */

GTK4_METHOD_SET_NULLABLE_WIDGET(Gtk_ListBoxRow, setChild, GtkListBoxRow, gtk_list_box_row_set_child)
GTK4_METHOD_SET_BOOL(Gtk_ListBoxRow, setActivatable, GtkListBoxRow, gtk_list_box_row_set_activatable)
GTK4_METHOD_GET_LONG(Gtk_ListBoxRow, getIndex, GtkListBoxRow, gtk_list_box_row_get_index)

static const zend_function_entry gtk_list_box_row_methods[] = {
	PHP_ME(Gtk_ListBoxRow, setChild, arginfo_gtk4_set_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_ListBoxRow, setActivatable, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_ListBoxRow, getIndex, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

void php_gtk4_containers_minit(void)
{
	php_gtk4_register_class("Gtk\\Box", gtk4_widget_ce, GTK_TYPE_BOX, gtk_box_methods);
	php_gtk4_register_class("Gtk\\ScrolledWindow", gtk4_widget_ce,
		GTK_TYPE_SCROLLED_WINDOW, gtk_scrolled_window_methods);
	php_gtk4_register_class("Gtk\\ListBox", gtk4_widget_ce, GTK_TYPE_LIST_BOX, gtk_list_box_methods);
	gtk4_list_box_row_ce = php_gtk4_register_class("Gtk\\ListBoxRow", gtk4_widget_ce,
		GTK_TYPE_LIST_BOX_ROW, gtk_list_box_row_methods);
}
