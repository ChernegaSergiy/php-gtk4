/*
 * php-gtk4: GTK 4 and libadwaita bindings for PHP
 *
 * Copyright (c) 2026 Serhii Cherneha
 * Licensed under the CSSM-ULv2. See LICENSE for details.
 *
 */

#include "../php_gtk4.h"
#include "arginfo.h"

GTK4_METHOD_GET_NULLABLE_STRING(Gtk_FileDialog, getTitle, GtkFileDialog, gtk_file_dialog_get_title)
GTK4_METHOD_SET_STRING(Gtk_FileDialog, setTitle, GtkFileDialog, gtk_file_dialog_set_title)
GTK4_METHOD_GET_BOOL(Gtk_FileDialog, getModal, GtkFileDialog, gtk_file_dialog_get_modal)
GTK4_METHOD_SET_BOOL(Gtk_FileDialog, setModal, GtkFileDialog, gtk_file_dialog_set_modal)
GTK4_METHOD_GET_NULLABLE_STRING(Gtk_FileDialog, getAcceptLabel, GtkFileDialog, gtk_file_dialog_get_accept_label)
GTK4_METHOD_SET_NULLABLE_STRING(Gtk_FileDialog, setAcceptLabel, GtkFileDialog, gtk_file_dialog_set_accept_label)

GTK4_METHOD_GET_NULLABLE_STRING(Gtk_FileDialog, getInitialName, GtkFileDialog, gtk_file_dialog_get_initial_name)
GTK4_METHOD_SET_NULLABLE_STRING(Gtk_FileDialog, setInitialName, GtkFileDialog, gtk_file_dialog_set_initial_name)

static void php_gtk4_initial_path(INTERNAL_FUNCTION_PARAMETERS, gboolean folder, gboolean write)
{
	zend_string *value = NULL;
	ZEND_PARSE_PARAMETERS_START(write, write)
		if (write) {
			Z_PARAM_PATH_STR_OR_NULL(value)
		}
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(GtkFileDialog, self);
	if (write) {
		GFile *file = value ? g_file_new_for_path(ZSTR_VAL(value)) : NULL;
		if (folder) {
			gtk_file_dialog_set_initial_folder(self, file);
		} else {
			gtk_file_dialog_set_initial_file(self, file);
		}
		g_clear_object(&file);
		return;
	}
	GFile *file = folder ? gtk_file_dialog_get_initial_folder(self) : gtk_file_dialog_get_initial_file(self);
	char *path = file ? g_file_get_path(file) : NULL;
	if (path) {
		RETVAL_STRING(path);
		g_free(path);
	}
}

PHP_METHOD(Gtk_FileDialog, getInitialFolder)
{
	php_gtk4_initial_path(INTERNAL_FUNCTION_PARAM_PASSTHRU, TRUE, FALSE);
}

PHP_METHOD(Gtk_FileDialog, setInitialFolder)
{
	php_gtk4_initial_path(INTERNAL_FUNCTION_PARAM_PASSTHRU, TRUE, TRUE);
}

PHP_METHOD(Gtk_FileDialog, getInitialFile)
{
	php_gtk4_initial_path(INTERNAL_FUNCTION_PARAM_PASSTHRU, FALSE, FALSE);
}

PHP_METHOD(Gtk_FileDialog, setInitialFile)
{
	php_gtk4_initial_path(INTERNAL_FUNCTION_PARAM_PASSTHRU, FALSE, TRUE);
}

static const zend_function_entry gtk_file_dialog_methods[] = {
	PHP_ME(Gtk_FileDialog, getTitle, arginfo_gtk4_get_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FileDialog, setTitle, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FileDialog, getModal, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FileDialog, setModal, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FileDialog, getAcceptLabel, arginfo_gtk4_get_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FileDialog, setAcceptLabel, arginfo_gtk4_set_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FileDialog, getInitialName, arginfo_gtk4_get_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FileDialog, setInitialName, arginfo_gtk4_set_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FileDialog, getInitialFolder, arginfo_gtk4_get_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FileDialog, setInitialFolder, arginfo_gtk4_set_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FileDialog, getInitialFile, arginfo_gtk4_get_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FileDialog, setInitialFile, arginfo_gtk4_set_nullable_string, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

void php_gtk4_file_dialog_minit(void)
{
	zend_class_entry *ce = php_gtk4_register_class("Gtk\\FileDialog", gtk4_object_ce,
		GTK_TYPE_FILE_DIALOG, gtk_file_dialog_methods);
	ce->ce_flags |= ZEND_ACC_FINAL;
}
