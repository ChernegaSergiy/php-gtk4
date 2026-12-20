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

static const zend_function_entry gtk_file_dialog_methods[] = {
	PHP_ME(Gtk_FileDialog, getTitle, arginfo_gtk4_get_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FileDialog, setTitle, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FileDialog, getModal, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FileDialog, setModal, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FileDialog, getAcceptLabel, arginfo_gtk4_get_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FileDialog, setAcceptLabel, arginfo_gtk4_set_nullable_string, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

void php_gtk4_file_dialog_minit(void)
{
	zend_class_entry *ce = php_gtk4_register_class("Gtk\\FileDialog", gtk4_object_ce,
		GTK_TYPE_FILE_DIALOG, gtk_file_dialog_methods);
	ce->ce_flags |= ZEND_ACC_FINAL;
}
