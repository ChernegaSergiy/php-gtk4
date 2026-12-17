/*
 * php-gtk4: GTK 4 and libadwaita bindings for PHP
 *
 * Copyright (c) 2026 Serhii Cherneha
 * Licensed under the MIT License. See LICENSE for details.
 *
 * Gtk\Application, Gtk\Window and Gtk\ApplicationWindow.
 */

#include "../php_gtk4.h"
#include "arginfo.h"

zend_class_entry *gtk4_application_ce;
zend_class_entry *gtk4_window_ce;
zend_class_entry *gtk4_application_window_ce;

/* Gtk\Application */

GTK4_METHOD_GET_OBJECT(Gtk_Application, getActiveWindow, GtkApplication, gtk_application_get_active_window)

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_gtk_application_get_active_window, 0, 0, Gtk\\Window, 1)
ZEND_END_ARG_INFO()

static const zend_function_entry gtk_application_methods[] = {
	PHP_ME(Gtk_Application, getActiveWindow, arginfo_gtk_application_get_active_window, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Gtk\Window */

PHP_METHOD(Gtk_Window, setDefaultSize)
{
	zend_long width, height;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(width)
		Z_PARAM_LONG(height)
	ZEND_PARSE_PARAMETERS_END();

	GTK4_FETCH(GtkWindow, self);
	gtk_window_set_default_size(self, (int) width, (int) height);
}

GTK4_METHOD_SET_NULLABLE_STRING(Gtk_Window, setTitle, GtkWindow, gtk_window_set_title)
GTK4_METHOD_GET_NULLABLE_STRING(Gtk_Window, getTitle, GtkWindow, gtk_window_get_title)
GTK4_METHOD_SET_NULLABLE_WIDGET(Gtk_Window, setChild, GtkWindow, gtk_window_set_child)
GTK4_METHOD_VOID(Gtk_Window, present, GtkWindow, gtk_window_present)
GTK4_METHOD_VOID(Gtk_Window, close, GtkWindow, gtk_window_close)
GTK4_METHOD_VOID(Gtk_Window, destroy, GtkWindow, gtk_window_destroy)
GTK4_METHOD_VOID(Gtk_Window, maximize, GtkWindow, gtk_window_maximize)
GTK4_METHOD_VOID(Gtk_Window, fullscreen, GtkWindow, gtk_window_fullscreen)
GTK4_METHOD_SET_BOOL(Gtk_Window, setModal, GtkWindow, gtk_window_set_modal)
GTK4_METHOD_SET_BOOL(Gtk_Window, setResizable, GtkWindow, gtk_window_set_resizable)
GTK4_METHOD_SET_NULLABLE_OBJECT(Gtk_Window, setTransientFor, GtkWindow, gtk_window_set_transient_for,
	gtk4_window_ce, GtkWindow)
GTK4_METHOD_SET_NULLABLE_OBJECT(Gtk_Window, setApplication, GtkWindow, gtk_window_set_application,
	gtk4_application_ce, GtkApplication)

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gtk_window_set_transient_for, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, parent, Gtk\\Window, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gtk_window_set_application, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, application, Gtk\\Application, 1)
ZEND_END_ARG_INFO()

static const zend_function_entry gtk_window_methods[] = {
	PHP_ME(Gtk_Window, setTitle, arginfo_gtk4_set_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Window, getTitle, arginfo_gtk4_get_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Window, setDefaultSize, arginfo_gtk4_set_size, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Window, setChild, arginfo_gtk4_set_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Window, present, arginfo_gtk4_void, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Window, close, arginfo_gtk4_void, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Window, destroy, arginfo_gtk4_void, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Window, maximize, arginfo_gtk4_void, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Window, fullscreen, arginfo_gtk4_void, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Window, setModal, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Window, setResizable, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Window, setTransientFor, arginfo_gtk_window_set_transient_for, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Window, setApplication, arginfo_gtk_window_set_application, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Gtk\ApplicationWindow */

PHP_METHOD(Gtk_ApplicationWindow, __construct)
{
	zval *zapplication;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(zapplication, gtk4_application_ce)
	ZEND_PARSE_PARAMETERS_END();

	GTK4_FETCH_ARG(GtkApplication, application, zapplication);
	php_gtk4_construct(ZEND_THIS, "application", application, NULL);
}

ZEND_BEGIN_ARG_INFO_EX(arginfo_gtk_application_window___construct, 0, 0, 1)
	ZEND_ARG_OBJ_INFO(0, application, Gtk\\Application, 0)
ZEND_END_ARG_INFO()

static const zend_function_entry gtk_application_window_methods[] = {
	PHP_ME(Gtk_ApplicationWindow, __construct, arginfo_gtk_application_window___construct, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

void php_gtk4_window_minit(void)
{
	gtk4_application_ce = php_gtk4_register_class("Gtk\\Application", gtk4_gio_application_ce,
		GTK_TYPE_APPLICATION, gtk_application_methods);
	gtk4_window_ce = php_gtk4_register_class("Gtk\\Window", gtk4_widget_ce,
		GTK_TYPE_WINDOW, gtk_window_methods);
	gtk4_application_window_ce = php_gtk4_register_class("Gtk\\ApplicationWindow", gtk4_window_ce,
		GTK_TYPE_APPLICATION_WINDOW, gtk_application_window_methods);
}
