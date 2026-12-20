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
	/* GTK can store an initial file as separate folder and name properties. */
	GFile *child = NULL;
	if (!folder && !file) {
		GFile *parent = gtk_file_dialog_get_initial_folder(self);
		const char *name = gtk_file_dialog_get_initial_name(self);
		if (parent && name && *name) {
			child = g_file_get_child(parent, name);
			file = child;
		}
	}
	char *path = file ? g_file_get_path(file) : NULL;
	g_clear_object(&child);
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

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_dialog_begin, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, parent, Gtk\\Window, 1)
	ZEND_ARG_TYPE_INFO(0, callback, IS_CALLABLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_dialog_single, 0, 1, IS_STRING, 1)
	ZEND_ARG_OBJ_INFO(0, result, Gio\\AsyncResult, 0)
ZEND_END_ARG_INFO()

typedef void (*dialog_begin_fn)(GtkFileDialog *, GtkWindow *, GCancellable *, GAsyncReadyCallback, gpointer);
typedef GFile *(*dialog_single_fn)(GtkFileDialog *, GAsyncResult *, GError **);

typedef struct {
	dialog_begin_fn operation;
	GClosure *callback;
} php_gtk4_dialog_request;

static void php_gtk4_dialog_ready(GObject *source, GAsyncResult *result, gpointer data)
{
	php_gtk4_dialog_request *request = data;
	GValue args[2] = { G_VALUE_INIT, G_VALUE_INIT };
	g_object_set_data(source, "php-gtk4-dialog-pending", NULL);
	g_object_set_data(G_OBJECT(result), "php-gtk4-dialog-operation", request->operation);
	g_value_init(&args[0], GTK_TYPE_FILE_DIALOG);
	g_value_set_object(&args[0], source);
	g_value_init(&args[1], G_TYPE_TASK);
	g_value_set_object(&args[1], result);
	g_closure_invoke(request->callback, NULL, 2, args, NULL);
	g_value_unset(&args[1]);
	g_value_unset(&args[0]);
	g_closure_unref(request->callback);
	g_free(request);
}

static void php_gtk4_dialog_begin(INTERNAL_FUNCTION_PARAMETERS, dialog_begin_fn operation)
{
	zval *parent;
	zend_fcall_info fci;
	zend_fcall_info_cache fcc;
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(parent, gtk4_window_ce)
		Z_PARAM_FUNC(fci, fcc)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(GtkFileDialog, self);
	GtkWindow *window = parent ? (GtkWindow *) php_gtk4_fetch(parent) : NULL;
	if (parent && !window) {
		RETURN_THROWS();
	}
	if (g_object_get_data(G_OBJECT(self), "php-gtk4-dialog-pending")) {
		zend_throw_error(NULL, "This file dialog already has a pending operation");
		RETURN_THROWS();
	}
	php_gtk4_dialog_request *request = g_new(php_gtk4_dialog_request, 1);
	request->operation = operation;
	request->callback = php_gtk4_closure_new(&fci.function_name, NULL, 0);
	g_closure_ref(request->callback);
	g_closure_sink(request->callback);
	GCancellable *cancel = g_cancellable_new();
	g_object_set_data_full(G_OBJECT(self), "php-gtk4-dialog-pending", cancel, g_object_unref);
	operation(self, window, cancel, php_gtk4_dialog_ready, request);
}

static gboolean php_gtk4_dialog_cancel_idle(gpointer data)
{
	g_cancellable_cancel(G_CANCELLABLE(data));
	return G_SOURCE_REMOVE;
}

PHP_METHOD(Gtk_FileDialog, cancel)
{
	ZEND_PARSE_PARAMETERS_NONE();
	GTK4_FETCH(GtkFileDialog, self);
	GCancellable *cancel = g_object_get_data(G_OBJECT(self), "php-gtk4-dialog-pending");
	if (cancel) {
		/* Let GTK finish exporting the parent window handle before cancellation. */
		g_idle_add_full(G_PRIORITY_DEFAULT_IDLE, php_gtk4_dialog_cancel_idle,
			g_object_ref(cancel), g_object_unref);
	}
}

static bool php_gtk4_dialog_result(GtkFileDialog *self, GAsyncResult *result, dialog_begin_fn operation)
{
	if (!g_task_is_valid(result, self)
			|| g_object_get_data(G_OBJECT(result), "php-gtk4-dialog-operation") != operation) {
		zend_argument_value_error(1, "must be an unused result from the matching operation on this dialog");
		return false;
	}
	g_object_set_data(G_OBJECT(result), "php-gtk4-dialog-operation", NULL);
	return true;
}

static void php_gtk4_dialog_error(GError *error)
{
	if (!g_error_matches(error, GTK_DIALOG_ERROR, GTK_DIALOG_ERROR_DISMISSED)
			&& !g_error_matches(error, GTK_DIALOG_ERROR, GTK_DIALOG_ERROR_CANCELLED)
			&& !g_error_matches(error, G_IO_ERROR, G_IO_ERROR_CANCELLED)) {
		zend_throw_exception(zend_ce_exception, error ? error->message : "File selection failed", 0);
	}
	g_clear_error(&error);
}

static char *php_gtk4_dialog_path(GFile *file)
{
	char *path = g_file_get_path(file);
	g_object_unref(file);
	if (!path) {
		zend_throw_exception(zend_ce_exception, "The selection has no local path", 0);
	}
	return path;
}

static void php_gtk4_dialog_single(INTERNAL_FUNCTION_PARAMETERS, dialog_begin_fn operation, dialog_single_fn finish)
{
	zval *value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(value, gtk4_async_result_ce)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(GtkFileDialog, self);
	GTK4_FETCH_ARG(GAsyncResult, result, value);
	if (!php_gtk4_dialog_result(self, result, operation)) {
		RETURN_THROWS();
	}
	GError *error = NULL;
	GFile *file = finish(self, result, &error);
	if (!file) {
		php_gtk4_dialog_error(error);
		return;
	}
	char *path = php_gtk4_dialog_path(file);
	if (path) {
		RETVAL_STRING(path);
		g_free(path);
	}
}

PHP_METHOD(Gtk_FileDialog, selectFolder)
{
	php_gtk4_dialog_begin(INTERNAL_FUNCTION_PARAM_PASSTHRU, gtk_file_dialog_select_folder);
}

PHP_METHOD(Gtk_FileDialog, selectFolderFinish)
{
	php_gtk4_dialog_single(INTERNAL_FUNCTION_PARAM_PASSTHRU, gtk_file_dialog_select_folder, gtk_file_dialog_select_folder_finish);
}

PHP_METHOD(Gtk_FileDialog, open)
{
	php_gtk4_dialog_begin(INTERNAL_FUNCTION_PARAM_PASSTHRU, gtk_file_dialog_open);
}

PHP_METHOD(Gtk_FileDialog, openFinish)
{
	php_gtk4_dialog_single(INTERNAL_FUNCTION_PARAM_PASSTHRU, gtk_file_dialog_open, gtk_file_dialog_open_finish);
}

PHP_METHOD(Gtk_FileDialog, save)
{
	php_gtk4_dialog_begin(INTERNAL_FUNCTION_PARAM_PASSTHRU, gtk_file_dialog_save);
}

PHP_METHOD(Gtk_FileDialog, saveFinish)
{
	php_gtk4_dialog_single(INTERNAL_FUNCTION_PARAM_PASSTHRU, gtk_file_dialog_save, gtk_file_dialog_save_finish);
}

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_dialog_many, 0, 1, IS_ARRAY, 1)
	ZEND_ARG_OBJ_INFO(0, result, Gio\\AsyncResult, 0)
ZEND_END_ARG_INFO()

typedef GListModel *(*dialog_many_fn)(GtkFileDialog *, GAsyncResult *, GError **);

static void php_gtk4_dialog_many(INTERNAL_FUNCTION_PARAMETERS, dialog_begin_fn operation, dialog_many_fn finish)
{
	zval *value;
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(value, gtk4_async_result_ce)
	ZEND_PARSE_PARAMETERS_END();
	GTK4_FETCH(GtkFileDialog, self);
	GTK4_FETCH_ARG(GAsyncResult, result, value);
	if (!php_gtk4_dialog_result(self, result, operation)) {
		RETURN_THROWS();
	}
	GError *error = NULL;
	GListModel *files = finish(self, result, &error);
	if (!files) {
		php_gtk4_dialog_error(error);
		return;
	}
	guint count = g_list_model_get_n_items(files);
	array_init_size(return_value, count);
	for (guint i = 0; i < count; i++) {
		char *path = php_gtk4_dialog_path(g_list_model_get_item(files, i));
		if (!path) {
			break;
		}
		add_next_index_string(return_value, path);
		g_free(path);
	}
	g_object_unref(files);
}

PHP_METHOD(Gtk_FileDialog, openMultiple)
{
	php_gtk4_dialog_begin(INTERNAL_FUNCTION_PARAM_PASSTHRU, gtk_file_dialog_open_multiple);
}

PHP_METHOD(Gtk_FileDialog, openMultipleFinish)
{
	php_gtk4_dialog_many(INTERNAL_FUNCTION_PARAM_PASSTHRU, gtk_file_dialog_open_multiple, gtk_file_dialog_open_multiple_finish);
}

PHP_METHOD(Gtk_FileDialog, selectMultipleFolders)
{
	php_gtk4_dialog_begin(INTERNAL_FUNCTION_PARAM_PASSTHRU, gtk_file_dialog_select_multiple_folders);
}

PHP_METHOD(Gtk_FileDialog, selectMultipleFoldersFinish)
{
	php_gtk4_dialog_many(INTERNAL_FUNCTION_PARAM_PASSTHRU, gtk_file_dialog_select_multiple_folders, gtk_file_dialog_select_multiple_folders_finish);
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
	PHP_ME(Gtk_FileDialog, selectFolder, arginfo_dialog_begin, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FileDialog, selectFolderFinish, arginfo_dialog_single, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FileDialog, cancel, arginfo_gtk4_void, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FileDialog, open, arginfo_dialog_begin, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FileDialog, openFinish, arginfo_dialog_single, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FileDialog, save, arginfo_dialog_begin, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FileDialog, saveFinish, arginfo_dialog_single, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FileDialog, openMultiple, arginfo_dialog_begin, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FileDialog, openMultipleFinish, arginfo_dialog_many, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FileDialog, selectMultipleFolders, arginfo_dialog_begin, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_FileDialog, selectMultipleFoldersFinish, arginfo_dialog_many, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

void php_gtk4_file_dialog_minit(void)
{
	zend_class_entry *ce = php_gtk4_register_class("Gtk\\FileDialog", gtk4_object_ce,
		GTK_TYPE_FILE_DIALOG, gtk_file_dialog_methods);
	ce->ce_flags |= ZEND_ACC_FINAL;
}
