/*
 * php-gtk4: GTK 4 and libadwaita bindings for PHP
 *
 * Copyright (c) 2026 Serhii Cherneha
 * Licensed under the CSSM-ULv2. See LICENSE for details.
 *
 * Gtk\CssProvider and display-wide stylesheet registration.
 */

#include "../php_gtk4.h"
#include "arginfo.h"

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_css_string, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, css, IS_STRING, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Gtk_CssProvider, loadFromString)
{
	zend_string *css;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_PATH_STR(css)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(GtkCssProvider, self);
#if GTK_CHECK_VERSION(4, 12, 0)
	gtk_css_provider_load_from_string(self, ZSTR_VAL(css));
#else
	gtk_css_provider_load_from_data(self, ZSTR_VAL(css), ZSTR_LEN(css));
#endif
}

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_css_path, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, path, IS_STRING, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Gtk_CssProvider, loadFromPath)
{
	zend_string *path;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_PATH_STR(path)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(GtkCssProvider, self);
	/* GTK resets the provider before reading. Check the file first, then keep
	 * the path-based loader so relative imports and URLs retain their base. */
	gchar *contents;
	if (php_check_open_basedir(ZSTR_VAL(path))
			|| !g_file_test(ZSTR_VAL(path), G_FILE_TEST_IS_REGULAR)
			|| !g_file_get_contents(ZSTR_VAL(path), &contents, NULL, NULL)) {
		zend_argument_value_error(1, "must point to a readable CSS file");
		RETURN_THROWS();
	}
	g_free(contents);
	gtk_css_provider_load_from_path(self, ZSTR_VAL(path));
}

PHP_METHOD(Gtk_CssProvider, loadFromResource)
{
	zend_string *path;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_PATH_STR(path)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(GtkCssProvider, self);
	gtk_css_provider_load_from_resource(self, ZSTR_VAL(path));
}

PHP_METHOD(Gtk_CssProvider, toString)
{
	ZEND_PARSE_PARAMETERS_NONE();
	GTK4_FETCH(GtkCssProvider, self);
	char *css = gtk_css_provider_to_string(self);
	RETVAL_STRING(css);
	g_free(css);
}

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_css_add, 0, 0, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, priority, IS_LONG, 0, "600")
ZEND_END_ARG_INFO()

PHP_METHOD(Gtk_CssProvider, addToDisplay)
{
	zend_long priority = GTK_STYLE_PROVIDER_PRIORITY_APPLICATION;
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(priority)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(GtkCssProvider, self);
	if (priority < 0 || (zend_ulong) priority > G_MAXUINT) {
		zend_argument_value_error(1, "must fit in an unsigned GTK priority");
		RETURN_THROWS();
	}
	GdkDisplay *display = gdk_display_get_default();
	if (!display) {
		zend_throw_error(NULL, "No default GDK display available");
		RETURN_THROWS();
	}
	gtk_style_context_add_provider_for_display(display, GTK_STYLE_PROVIDER(self), (guint) priority);
}

PHP_METHOD(Gtk_CssProvider, removeFromDisplay)
{
	ZEND_PARSE_PARAMETERS_NONE();
	GTK4_FETCH(GtkCssProvider, self);
	GdkDisplay *display = gdk_display_get_default();
	if (!display) {
		zend_throw_error(NULL, "No default GDK display available");
		RETURN_THROWS();
	}
	gtk_style_context_remove_provider_for_display(display, GTK_STYLE_PROVIDER(self));
}

static const zend_function_entry gtk_css_provider_methods[] = {
	PHP_ME(Gtk_CssProvider, loadFromString, arginfo_css_string, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_CssProvider, loadFromPath, arginfo_css_path, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_CssProvider, loadFromResource, arginfo_css_path, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_CssProvider, toString, arginfo_gtk4_get_string, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_CssProvider, addToDisplay, arginfo_css_add, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_CssProvider, removeFromDisplay, arginfo_gtk4_void, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

void php_gtk4_css_minit(void)
{
	zend_class_entry *ce = php_gtk4_register_class("Gtk\\CssProvider", gtk4_object_ce,
		GTK_TYPE_CSS_PROVIDER, gtk_css_provider_methods);
	ce->ce_flags |= ZEND_ACC_FINAL;
}
