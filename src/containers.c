/*
 * php-gtk4: GTK 4 and libadwaita bindings for PHP
 *
 * Copyright (c) 2026 Serhii Cherneha
 * Licensed under the CSSM-ULv2. See LICENSE for details.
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

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gtk_list_box_select_row, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, row, Gtk\\ListBoxRow, 1)
ZEND_END_ARG_INFO()

GTK4_METHOD_SET_NULLABLE_OBJECT(Gtk_ListBox, selectRow, GtkListBox, gtk_list_box_select_row,
	gtk4_list_box_row_ce, GtkListBoxRow)

static const zend_function_entry gtk_list_box_methods[] = {
	PHP_ME(Gtk_ListBox, selectRow, arginfo_gtk_list_box_select_row, ZEND_ACC_PUBLIC)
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

/* Gtk\CenterBox */

GTK4_METHOD_SET_NULLABLE_WIDGET(Gtk_CenterBox, setStartWidget, GtkCenterBox, gtk_center_box_set_start_widget)
GTK4_METHOD_SET_NULLABLE_WIDGET(Gtk_CenterBox, setCenterWidget, GtkCenterBox, gtk_center_box_set_center_widget)
GTK4_METHOD_SET_NULLABLE_WIDGET(Gtk_CenterBox, setEndWidget, GtkCenterBox, gtk_center_box_set_end_widget)
GTK4_METHOD_GET_OBJECT(Gtk_CenterBox, getStartWidget, GtkCenterBox, gtk_center_box_get_start_widget)
GTK4_METHOD_GET_OBJECT(Gtk_CenterBox, getCenterWidget, GtkCenterBox, gtk_center_box_get_center_widget)
GTK4_METHOD_GET_OBJECT(Gtk_CenterBox, getEndWidget, GtkCenterBox, gtk_center_box_get_end_widget)

GTK4_METHOD_GET_LONG(Gtk_CenterBox, getBaselinePosition, GtkCenterBox, gtk_center_box_get_baseline_position)
GTK4_METHOD_SET_LONG(Gtk_CenterBox, setBaselinePosition, GtkCenterBox, gtk_center_box_set_baseline_position)

static const zend_function_entry gtk_center_box_methods[] = {
	PHP_ME(Gtk_CenterBox, getBaselinePosition, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_CenterBox, setBaselinePosition, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_CenterBox, setStartWidget, arginfo_gtk4_set_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_CenterBox, setCenterWidget, arginfo_gtk4_set_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_CenterBox, setEndWidget, arginfo_gtk4_set_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_CenterBox, getStartWidget, arginfo_gtk4_get_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_CenterBox, getCenterWidget, arginfo_gtk4_get_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_CenterBox, getEndWidget, arginfo_gtk4_get_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Gtk\Grid */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gtk_grid_attach, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, widget, Gtk\\Widget, 0)
	ZEND_ARG_TYPE_INFO(0, column, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, row, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, width, IS_LONG, 0, "1")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, height, IS_LONG, 0, "1")
ZEND_END_ARG_INFO()

PHP_METHOD(Gtk_Grid, attach)
{
	zval *widget;
	zend_long column, row, width = 1, height = 1;
	ZEND_PARSE_PARAMETERS_START(3, 5)
		Z_PARAM_OBJECT_OF_CLASS(widget, gtk4_widget_ce)
		Z_PARAM_LONG(column)
		Z_PARAM_LONG(row)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(width)
		Z_PARAM_LONG(height)
	ZEND_PARSE_PARAMETERS_END();
	if (width < 1 || height < 1 || width > G_MAXINT || height > G_MAXINT ||
		column < G_MININT || column > G_MAXINT - width || row < G_MININT || row > G_MAXINT - height) {
		zend_value_error("Invalid grid coordinates or span");
		RETURN_THROWS();
	}
	GTK4_FETCH(GtkGrid, self);
	GTK4_FETCH_ARG(GtkWidget, child, widget);
	gtk_grid_attach(self, child, column, row, width, height);
}

GTK4_METHOD_SET_WIDGET(Gtk_Grid, remove, GtkGrid, gtk_grid_remove)
GTK4_METHOD_SET_LONG(Gtk_Grid, setRowSpacing, GtkGrid, gtk_grid_set_row_spacing)
GTK4_METHOD_SET_LONG(Gtk_Grid, setColumnSpacing, GtkGrid, gtk_grid_set_column_spacing)
GTK4_METHOD_SET_BOOL(Gtk_Grid, setColumnHomogeneous, GtkGrid, gtk_grid_set_column_homogeneous)
GTK4_METHOD_SET_BOOL(Gtk_Grid, setRowHomogeneous, GtkGrid, gtk_grid_set_row_homogeneous)

GTK4_METHOD_GET_LONG(Gtk_Grid, getBaselineRow, GtkGrid, gtk_grid_get_baseline_row)
GTK4_METHOD_SET_LONG(Gtk_Grid, setBaselineRow, GtkGrid, gtk_grid_set_baseline_row)
GTK4_METHOD_GET_BOOL(Gtk_Grid, getColumnHomogeneous, GtkGrid, gtk_grid_get_column_homogeneous)
GTK4_METHOD_GET_BOOL(Gtk_Grid, getRowHomogeneous, GtkGrid, gtk_grid_get_row_homogeneous)
GTK4_METHOD_GET_LONG(Gtk_Grid, getRowSpacing, GtkGrid, gtk_grid_get_row_spacing)
GTK4_METHOD_GET_LONG(Gtk_Grid, getColumnSpacing, GtkGrid, gtk_grid_get_column_spacing)
GTK4_METHOD_SET_LONG(Gtk_Grid, insertColumn, GtkGrid, gtk_grid_insert_column)
GTK4_METHOD_SET_LONG(Gtk_Grid, insertRow, GtkGrid, gtk_grid_insert_row)
GTK4_METHOD_SET_LONG(Gtk_Grid, removeColumn, GtkGrid, gtk_grid_remove_column)
GTK4_METHOD_SET_LONG(Gtk_Grid, removeRow, GtkGrid, gtk_grid_remove_row)

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_grid_at, 0, 2, Gtk\\Widget, 1)
	ZEND_ARG_TYPE_INFO(0, column, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, row, IS_LONG, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Gtk_Grid, getChildAt)
{
	zend_long column, row;
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(column)
		Z_PARAM_LONG(row)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(GtkGrid, self);
	if (column < G_MININT || column > G_MAXINT || row < G_MININT || row > G_MAXINT) {
		zend_value_error("Invalid grid coordinates");
		RETURN_THROWS();
	}
	php_gtk4_object_wrap(return_value, (GObject *) gtk_grid_get_child_at(self, (int) column, (int) row));
}

static const zend_function_entry gtk_grid_methods[] = {
	PHP_ME(Gtk_Grid, getChildAt, arginfo_grid_at, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Grid, getBaselineRow, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Grid, setBaselineRow, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Grid, getColumnHomogeneous, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Grid, getRowHomogeneous, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Grid, getRowSpacing, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Grid, getColumnSpacing, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Grid, insertColumn, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Grid, insertRow, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Grid, removeColumn, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Grid, removeRow, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Grid, remove, arginfo_gtk4_set_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Grid, setRowSpacing, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Grid, setColumnSpacing, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Grid, setColumnHomogeneous, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Grid, setRowHomogeneous, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Grid, attach, arginfo_gtk_grid_attach, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Gtk\FlowBox */

GTK4_METHOD_SET_WIDGET(Gtk_FlowBox, append, GtkFlowBox, gtk_flow_box_append)
GTK4_METHOD_SET_WIDGET(Gtk_FlowBox, prepend, GtkFlowBox, gtk_flow_box_prepend)
GTK4_METHOD_SET_WIDGET(Gtk_FlowBox, remove, GtkFlowBox, gtk_flow_box_remove)
GTK4_METHOD_SET_BOOL(Gtk_FlowBox, setHomogeneous, GtkFlowBox, gtk_flow_box_set_homogeneous)
GTK4_METHOD_SET_LONG(Gtk_FlowBox, setRowSpacing, GtkFlowBox, gtk_flow_box_set_row_spacing)
GTK4_METHOD_SET_LONG(Gtk_FlowBox, setColumnSpacing, GtkFlowBox, gtk_flow_box_set_column_spacing)
GTK4_METHOD_SET_LONG(Gtk_FlowBox, setMinChildrenPerLine, GtkFlowBox, gtk_flow_box_set_min_children_per_line)
GTK4_METHOD_SET_LONG(Gtk_FlowBox, setMaxChildrenPerLine, GtkFlowBox, gtk_flow_box_set_max_children_per_line)
GTK4_METHOD_SET_LONG(Gtk_FlowBox, setSelectionMode, GtkFlowBox, gtk_flow_box_set_selection_mode)

GTK4_METHOD_GET_BOOL(Gtk_FlowBox, getActivateOnSingleClick, GtkFlowBox, gtk_flow_box_get_activate_on_single_click)
GTK4_METHOD_SET_BOOL(Gtk_FlowBox, setActivateOnSingleClick, GtkFlowBox, gtk_flow_box_set_activate_on_single_click)
GTK4_METHOD_GET_LONG(Gtk_FlowBox, getColumnSpacing, GtkFlowBox, gtk_flow_box_get_column_spacing)
GTK4_METHOD_GET_LONG(Gtk_FlowBox, getRowSpacing, GtkFlowBox, gtk_flow_box_get_row_spacing)
GTK4_METHOD_GET_BOOL(Gtk_FlowBox, getHomogeneous, GtkFlowBox, gtk_flow_box_get_homogeneous)
GTK4_METHOD_GET_LONG(Gtk_FlowBox, getMaxChildrenPerLine, GtkFlowBox, gtk_flow_box_get_max_children_per_line)
GTK4_METHOD_GET_LONG(Gtk_FlowBox, getMinChildrenPerLine, GtkFlowBox, gtk_flow_box_get_min_children_per_line)
GTK4_METHOD_GET_LONG(Gtk_FlowBox, getSelectionMode, GtkFlowBox, gtk_flow_box_get_selection_mode)
GTK4_METHOD_VOID(Gtk_FlowBox, selectAll, GtkFlowBox, gtk_flow_box_select_all)
GTK4_METHOD_VOID(Gtk_FlowBox, unselectAll, GtkFlowBox, gtk_flow_box_unselect_all)

static zend_class_entry *gtk_flow_box_child_ce;

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_flow_at, 0, 1, Gtk\\FlowBoxChild, 1)
	ZEND_ARG_TYPE_INFO(0, index, IS_LONG, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Gtk_FlowBox, getChildAtIndex)
{
	zend_long index;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(index)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(GtkFlowBox, self);
	if (index < G_MININT || index > G_MAXINT) {
		zend_value_error("Invalid child index");
		RETURN_THROWS();
	}
	php_gtk4_object_wrap(return_value, (GObject *) gtk_flow_box_get_child_at_index(self, (int) index));
}

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_flow_select, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, child, Gtk\\FlowBoxChild, 0)
ZEND_END_ARG_INFO()

GTK4_METHOD_SET_OBJECT(Gtk_FlowBox, selectChild, GtkFlowBox, gtk_flow_box_select_child,
	gtk_flow_box_child_ce, GtkFlowBoxChild)
GTK4_METHOD_SET_OBJECT(Gtk_FlowBox, unselectChild, GtkFlowBox, gtk_flow_box_unselect_child,
	gtk_flow_box_child_ce, GtkFlowBoxChild)

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_flow_selected, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Gtk_FlowBox, getSelectedChildren)
{
	ZEND_PARSE_PARAMETERS_NONE();
	GTK4_FETCH(GtkFlowBox, self);
	GList *children = gtk_flow_box_get_selected_children(self);
	array_init(return_value);
	for (GList *item = children; item; item = item->next) {
		zval child;
		php_gtk4_object_wrap(&child, G_OBJECT(item->data));
		add_next_index_zval(return_value, &child);
	}
	g_list_free(children);
}

static const zend_function_entry gtk_flow_box_methods[] = {
	PHP_ME(Gtk_FlowBox, getChildAtIndex, arginfo_flow_at, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FlowBox, selectChild, arginfo_flow_select, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FlowBox, unselectChild, arginfo_flow_select, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FlowBox, getSelectedChildren, arginfo_flow_selected, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FlowBox, getActivateOnSingleClick, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FlowBox, setActivateOnSingleClick, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FlowBox, getColumnSpacing, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FlowBox, getRowSpacing, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FlowBox, getHomogeneous, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FlowBox, getMaxChildrenPerLine, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FlowBox, getMinChildrenPerLine, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FlowBox, getSelectionMode, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FlowBox, selectAll, arginfo_gtk4_void, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FlowBox, unselectAll, arginfo_gtk4_void, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FlowBox, append, arginfo_gtk4_set_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FlowBox, prepend, arginfo_gtk4_set_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FlowBox, remove, arginfo_gtk4_set_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FlowBox, setHomogeneous, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FlowBox, setRowSpacing, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FlowBox, setColumnSpacing, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FlowBox, setMinChildrenPerLine, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FlowBox, setMaxChildrenPerLine, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FlowBox, setSelectionMode, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Gtk\Separator */


/* Gtk\FlowBoxChild */

GTK4_METHOD_GET_OBJECT(Gtk_FlowBoxChild, getChild, GtkFlowBoxChild, gtk_flow_box_child_get_child)
GTK4_METHOD_SET_NULLABLE_WIDGET(Gtk_FlowBoxChild, setChild, GtkFlowBoxChild, gtk_flow_box_child_set_child)
GTK4_METHOD_GET_LONG(Gtk_FlowBoxChild, getIndex, GtkFlowBoxChild, gtk_flow_box_child_get_index)
GTK4_METHOD_GET_BOOL(Gtk_FlowBoxChild, isSelected, GtkFlowBoxChild, gtk_flow_box_child_is_selected)
GTK4_METHOD_VOID(Gtk_FlowBoxChild, changed, GtkFlowBoxChild, gtk_flow_box_child_changed)

static const zend_function_entry gtk_flow_box_child_methods[] = {
	PHP_ME(Gtk_FlowBoxChild, getChild, arginfo_gtk4_get_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FlowBoxChild, setChild, arginfo_gtk4_set_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FlowBoxChild, getIndex, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FlowBoxChild, isSelected, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FlowBoxChild, changed, arginfo_gtk4_void, ZEND_ACC_PUBLIC)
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
	php_gtk4_register_class("Gtk\\CenterBox", gtk4_widget_ce,
		GTK_TYPE_CENTER_BOX, gtk_center_box_methods);
	php_gtk4_register_class("Gtk\\Grid", gtk4_widget_ce,
		GTK_TYPE_GRID, gtk_grid_methods);
	php_gtk4_register_class("Gtk\\FlowBox", gtk4_widget_ce,
		GTK_TYPE_FLOW_BOX, gtk_flow_box_methods);
	php_gtk4_register_class("Gtk\\Separator", gtk4_widget_ce,
		GTK_TYPE_SEPARATOR, NULL);
	gtk_flow_box_child_ce = php_gtk4_register_class("Gtk\\FlowBoxChild", gtk4_widget_ce,
		GTK_TYPE_FLOW_BOX_CHILD, gtk_flow_box_child_methods);
}
