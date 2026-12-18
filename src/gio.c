/*
 * php-gtk4: GTK 4 and libadwaita bindings for PHP
 *
 * Copyright (c) 2026 Serhii Cherneha
 * Licensed under the CSSM-ULv2. See LICENSE for details.
 *
 * Gio\Application, the base of Gtk\Application and Adw\Application.
 */

#include "../php_gtk4.h"
#include "arginfo.h"

zend_class_entry *gtk4_gio_application_ce;

PHP_METHOD(Gio_Application, __construct)
{
	zend_string *application_id = NULL;
	zend_long flags = 0;

	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(application_id)
		Z_PARAM_LONG(flags)
	ZEND_PARSE_PARAMETERS_END();

	if (application_id && !g_application_id_is_valid(ZSTR_VAL(application_id))) {
		zend_argument_value_error(1, "must be a valid application ID, \"%s\" given",
			ZSTR_VAL(application_id));
		RETURN_THROWS();
	}

	php_gtk4_construct(ZEND_THIS,
		"application-id", application_id ? ZSTR_VAL(application_id) : NULL,
		"flags", (guint) flags,
		NULL);
}

PHP_METHOD(Gio_Application, run)
{
	HashTable *argv_ht = NULL;
	GApplication *previous;
	char **argv = NULL;
	int argc = 0, status;
	zval *entry;

	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_ARRAY_HT_OR_NULL(argv_ht)
	ZEND_PARSE_PARAMETERS_END();

	GTK4_FETCH(GApplication, self);

	if (argv_ht) {
		argv = ecalloc(zend_hash_num_elements(argv_ht) + 1, sizeof(char *));
		ZEND_HASH_FOREACH_VAL(argv_ht, entry) {
			zend_string *str = zval_try_get_string(entry);
			if (!str) {
				goto cleanup;
			}
			argv[argc++] = estrndup(ZSTR_VAL(str), ZSTR_LEN(str));
			zend_string_release(str);
		} ZEND_HASH_FOREACH_END();
	}

	previous = GTK4_G(running_app);
	GTK4_G(running_app) = self;
	g_object_ref(self);

	status = g_application_run(self, argc, argv);

	GTK4_G(running_app) = previous;
	g_object_unref(self);

	if (!EG(exception)) {
		RETVAL_LONG(status);
	}

cleanup:
	if (argv) {
		int i;
		for (i = 0; i < argc; i++) {
			efree(argv[i]);
		}
		efree(argv);
	}
}

GTK4_METHOD_VOID(Gio_Application, quit, GApplication, g_application_quit)
GTK4_METHOD_VOID(Gio_Application, hold, GApplication, g_application_hold)
GTK4_METHOD_VOID(Gio_Application, release, GApplication, g_application_release)
GTK4_METHOD_GET_NULLABLE_STRING(Gio_Application, getApplicationId, GApplication, g_application_get_application_id)

ZEND_BEGIN_ARG_INFO_EX(arginfo_gio_application___construct, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, applicationId, IS_STRING, 1, "null")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, flags, IS_LONG, 0, "Gio\\ApplicationFlags::DEFAULT_FLAGS")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gio_application_run, 0, 0, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, argv, IS_ARRAY, 1, "null")
ZEND_END_ARG_INFO()

static const zend_function_entry gio_application_methods[] = {
	PHP_ME(Gio_Application, __construct, arginfo_gio_application___construct, ZEND_ACC_PUBLIC)
	PHP_ME(Gio_Application, run, arginfo_gio_application_run, ZEND_ACC_PUBLIC)
	PHP_ME(Gio_Application, quit, arginfo_gtk4_void, ZEND_ACC_PUBLIC)
	PHP_ME(Gio_Application, hold, arginfo_gtk4_void, ZEND_ACC_PUBLIC)
	PHP_ME(Gio_Application, release, arginfo_gtk4_void, ZEND_ACC_PUBLIC)
	PHP_ME(Gio_Application, getApplicationId, arginfo_gtk4_get_nullable_string, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

zend_class_entry *gtk4_async_result_ce;

ZEND_BEGIN_ARG_INFO_EX(arginfo_gio_async_result_construct, 0, 0, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Gio_AsyncResult, __construct)
{
	zend_throw_error(NULL, "Async results are supplied by completion callbacks");
}

static const zend_function_entry gio_async_result_methods[] = {
	PHP_ME(Gio_AsyncResult, __construct, arginfo_gio_async_result_construct, ZEND_ACC_PRIVATE)
	PHP_FE_END
};

void php_gtk4_gio_minit(void)
{
	gtk4_async_result_ce = php_gtk4_register_class("Gio\\AsyncResult", gtk4_object_ce,
		G_TYPE_TASK, gio_async_result_methods);
	gtk4_async_result_ce->ce_flags |= ZEND_ACC_FINAL;
	gtk4_gio_application_ce = php_gtk4_register_class("Gio\\Application", gtk4_object_ce,
		G_TYPE_APPLICATION, gio_application_methods);
}
