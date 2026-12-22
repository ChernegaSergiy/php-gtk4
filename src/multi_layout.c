/*
 * php-gtk4: GTK 4 and libadwaita bindings for PHP
 *
 * Copyright (c) 2026 Serhii Cherneha
 * Licensed under the CSSM-ULv2. See LICENSE for details.
 *
 * Adaptive layouts and shared child widgets.
 */

#include "../php_gtk4.h"
#include "arginfo.h"

#if ADW_CHECK_VERSION(1, 6, 0)
static zend_class_entry *layout_ce;

/* Layout has no public view getter. Its native view pointer can outlive
 * membership, so check a weak reference before renaming or switching. */
static void free_weak_ref(gpointer data)
{
	g_weak_ref_clear(data);
	g_free(data);
}

static void remember_owner(GObject *object, const char *key, GObject *owner)
{
	GWeakRef *ref = g_new0(GWeakRef, 1);
	g_weak_ref_init(ref, owner);
	g_object_set_data_full(object, key, ref, free_weak_ref);
}

static GWeakRef *layout_owner(AdwLayout *layout)
{
	return g_object_get_data(G_OBJECT(layout), "php-gtk4-layout-owner");
}

bool php_gtk4_layout_name_valid(AdwLayout *layout, const char *name)
{
	GWeakRef *owner = layout_owner(layout);
	if (!owner) {
		return true;
	}
	g_autoptr(AdwMultiLayoutView) view = g_weak_ref_get(owner);
	if (!view) {
		zend_value_error("A previously attached layout needs a live view to be renamed");
		return false;
	}
	AdwLayout *other = name ? adw_multi_layout_view_get_layout_by_name(view, name) : NULL;
	if (other && other != layout) {
		zend_value_error("Layout name is already in use");
		return false;
	}
	return true;
}

ZEND_BEGIN_ARG_INFO_EX(arginfo_layout_construct, 0, 0, 1)
	ZEND_ARG_OBJ_INFO(0, content, Gtk\\Widget, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_layout_content, 0, 0, Gtk\\Widget, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_Layout, __construct)
{
	zval *value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(value, gtk4_widget_ce)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH_ARG(GtkWidget, content, value);
	if (gtk_widget_get_parent(content) || GTK_IS_ROOT(content)) {
		zend_argument_value_error(1, "must be an unparented child widget");
		RETURN_THROWS();
	}
	php_gtk4_construct(ZEND_THIS, "content", content, NULL);
}

PHP_METHOD(Adw_Layout, setName)
{
	zend_string *name = NULL;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_PATH_STR_OR_NULL(name)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwLayout, self);
	if (!php_gtk4_layout_name_valid(self, name ? ZSTR_VAL(name) : NULL)) {
		RETURN_THROWS();
	}
	adw_layout_set_name(self, name ? ZSTR_VAL(name) : NULL);
}

GTK4_METHOD_GET_OBJECT(Adw_Layout, getContent, AdwLayout, adw_layout_get_content)
GTK4_METHOD_GET_NULLABLE_STRING(Adw_Layout, getName, AdwLayout, adw_layout_get_name)

static const zend_function_entry layout_methods[] = {
	PHP_ME(Adw_Layout, __construct, arginfo_layout_construct, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Layout, getContent, arginfo_layout_content, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Layout, getName, arginfo_gtk4_get_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_Layout, setName, arginfo_gtk4_set_nullable_string, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

ZEND_BEGIN_ARG_INFO_EX(arginfo_slot_construct, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, id, IS_STRING, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Adw_LayoutSlot, __construct)
{
	zend_string *id;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_PATH_STR(id)
	ZEND_PARSE_PARAMETERS_END();
	php_gtk4_construct(ZEND_THIS, "id", ZSTR_VAL(id), NULL);
}

GTK4_METHOD_GET_STRING(Adw_LayoutSlot, getSlotId, AdwLayoutSlot, adw_layout_slot_get_slot_id)

static const zend_function_entry slot_methods[] = {
	PHP_ME(Adw_LayoutSlot, __construct, arginfo_slot_construct, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_LayoutSlot, getSlotId, arginfo_gtk4_get_string, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_multi_layout, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, layout, Adw\\Layout, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_multi_current, 0, 0, Adw\\Layout, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_multi_find, 0, 1, Adw\\Layout, 1)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_multi_child, 0, 1, Gtk\\Widget, 1)
	ZEND_ARG_TYPE_INFO(0, id, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_multi_set_child, 0, 2, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, id, IS_STRING, 0)
	ZEND_ARG_OBJ_INFO(0, child, Gtk\\Widget, 0)
ZEND_END_ARG_INFO()

static bool valid_child(AdwMultiLayoutView *view, GtkWidget *child, int arg)
{
	if (child == GTK_WIDGET(view) || GTK_IS_ROOT(child) || gtk_widget_get_parent(child) ||
			gtk_widget_is_ancestor(GTK_WIDGET(view), child)) {
		zend_argument_value_error(arg, "must provide an unparented widget that does not contain the view");
		return false;
	}
	return true;
}

typedef enum { LAYOUT_ADD, LAYOUT_REMOVE, LAYOUT_SELECT } layout_action;

static void change_layout(INTERNAL_FUNCTION_PARAMETERS, layout_action action)
{
	zval *value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(value, layout_ce)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwMultiLayoutView, self);
	GTK4_FETCH_ARG(AdwLayout, layout, value);
	GWeakRef *owner = layout_owner(layout);
	g_autoptr(AdwMultiLayoutView) view = owner ? g_weak_ref_get(owner) : NULL;
	if (action == LAYOUT_ADD) {
		const char *name = adw_layout_get_name(layout);
		if (view || (name && adw_multi_layout_view_get_layout_by_name(self, name))) {
			zend_argument_value_error(1, "must be unattached and have a unique name if named");
			RETURN_THROWS();
		}
		if (!valid_child(self, adw_layout_get_content(layout), 1)) {
			RETURN_THROWS();
		}
		remember_owner(G_OBJECT(layout), "php-gtk4-layout-owner", G_OBJECT(self));
		/* add_layout takes ownership of one reference. */
		adw_multi_layout_view_add_layout(self, g_object_ref(layout));
	} else if (view != self) {
		zend_argument_value_error(1, "must belong to this view");
		RETURN_THROWS();
	} else if (action == LAYOUT_REMOVE) {
		g_weak_ref_set(owner, NULL);
		adw_multi_layout_view_remove_layout(self, layout);
	} else {
		adw_multi_layout_view_set_layout(self, layout);
	}
}

PHP_METHOD(Adw_MultiLayoutView, addLayout)    { change_layout(INTERNAL_FUNCTION_PARAM_PASSTHRU, LAYOUT_ADD); }
PHP_METHOD(Adw_MultiLayoutView, removeLayout) { change_layout(INTERNAL_FUNCTION_PARAM_PASSTHRU, LAYOUT_REMOVE); }
PHP_METHOD(Adw_MultiLayoutView, setLayout)    { change_layout(INTERNAL_FUNCTION_PARAM_PASSTHRU, LAYOUT_SELECT); }

GTK4_METHOD_GET_OBJECT(Adw_MultiLayoutView, getLayout, AdwMultiLayoutView, adw_multi_layout_view_get_layout)
GTK4_METHOD_GET_NULLABLE_STRING(Adw_MultiLayoutView, getLayoutName, AdwMultiLayoutView, adw_multi_layout_view_get_layout_name)

PHP_METHOD(Adw_MultiLayoutView, getLayoutByName)
{
	zend_string *name;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_PATH_STR(name)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwMultiLayoutView, self);
	php_gtk4_object_wrap(return_value, G_OBJECT(adw_multi_layout_view_get_layout_by_name(self, ZSTR_VAL(name))));
}

PHP_METHOD(Adw_MultiLayoutView, setLayoutName)
{
	zend_string *name;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_PATH_STR(name)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwMultiLayoutView, self);
	AdwLayout *layout = adw_multi_layout_view_get_layout_by_name(self, ZSTR_VAL(name));
	if (!layout) {
		zend_argument_value_error(1, "must name a layout in this view");
		RETURN_THROWS();
	}
	adw_multi_layout_view_set_layout(self, layout);
}

PHP_METHOD(Adw_MultiLayoutView, getChild)
{
	zend_string *id;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_PATH_STR(id)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwMultiLayoutView, self);
	php_gtk4_object_wrap(return_value, G_OBJECT(adw_multi_layout_view_get_child(self, ZSTR_VAL(id))));
}

PHP_METHOD(Adw_MultiLayoutView, setChild)
{
	zend_string *id;
	zval *value;
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_PATH_STR(id)
		Z_PARAM_OBJECT_OF_CLASS(value, gtk4_widget_ce)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(AdwMultiLayoutView, self);
	GTK4_FETCH_ARG(GtkWidget, child, value);
	GtkWidget *previous = adw_multi_layout_view_get_child(self, ZSTR_VAL(id));
	if (previous == child) {
		return;
	}
	if (!valid_child(self, child, 2)) {
		RETURN_THROWS();
	}
	/* Unrooted slots have no GTK parent yet. */
	GWeakRef *ref = g_object_get_data(G_OBJECT(child), "php-gtk4-slot-owner");
	g_autoptr(GObject) owner = ref ? g_weak_ref_get(ref) : NULL;
	if (owner) {
		zend_argument_value_error(2, "is already assigned to a slot");
		RETURN_THROWS();
	}
	if (previous) {
		g_object_set_data(G_OBJECT(previous), "php-gtk4-slot-owner", NULL);
	}
	remember_owner(G_OBJECT(child), "php-gtk4-slot-owner", G_OBJECT(self));
	adw_multi_layout_view_set_child(self, ZSTR_VAL(id), child);
}

static const zend_function_entry multi_layout_methods[] = {
	PHP_ME(Adw_MultiLayoutView, addLayout, arginfo_multi_layout, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_MultiLayoutView, removeLayout, arginfo_multi_layout, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_MultiLayoutView, setLayout, arginfo_multi_layout, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_MultiLayoutView, getLayout, arginfo_multi_current, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_MultiLayoutView, getLayoutName, arginfo_gtk4_get_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_MultiLayoutView, setLayoutName, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_MultiLayoutView, getLayoutByName, arginfo_multi_find, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_MultiLayoutView, getChild, arginfo_multi_child, ZEND_ACC_PUBLIC)
	PHP_ME(Adw_MultiLayoutView, setChild, arginfo_multi_set_child, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
#endif

void php_gtk4_multi_layout_minit(void)
{
#if ADW_CHECK_VERSION(1, 6, 0)
	layout_ce = php_gtk4_register_class("Adw\\Layout", gtk4_object_ce, ADW_TYPE_LAYOUT, layout_methods);
	php_gtk4_register_class("Adw\\LayoutSlot", gtk4_widget_ce, ADW_TYPE_LAYOUT_SLOT, slot_methods);
	php_gtk4_register_class("Adw\\MultiLayoutView", gtk4_widget_ce, ADW_TYPE_MULTI_LAYOUT_VIEW, multi_layout_methods);
#endif
}
