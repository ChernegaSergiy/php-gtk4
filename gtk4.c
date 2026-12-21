/*
 * php-gtk4: GTK 4 and libadwaita bindings for PHP
 *
 * Copyright (c) 2026 Serhii Cherneha
 * Licensed under the CSSM-ULv2. See LICENSE for details.
 *
 * Module entry, lifecycle hooks and namespaced functions.
 */

#include "php_gtk4.h"
#include "ext/standard/info.h"

#if defined(COMPILE_DL_GTK4) && !defined(PHP_WIN32)
# include <dlfcn.h>
#endif

ZEND_DECLARE_MODULE_GLOBALS(gtk4)

/*
 * GLib starts worker threads (such as the GDBus one) that outlive the
 * request. If PHP unloaded this module at shutdown, it would take GTK and
 * GLib with it while those threads still run, and they would crash. Pin the
 * module, and with it the libraries it links, for the life of the process.
 */
static void php_gtk4_pin_module(void)
{
#if defined(COMPILE_DL_GTK4) && !defined(PHP_WIN32)
	Dl_info info;

	if (dladdr((void *) &gtk4_module_entry, &info) && info.dli_fname) {
		dlopen(info.dli_fname, RTLD_NOW | RTLD_NOLOAD | RTLD_NODELETE);
	}
#endif
}

PHP_FUNCTION(gtk4_gtk_init)
{
	ZEND_PARSE_PARAMETERS_NONE();
	RETURN_BOOL(gtk_init_check());
}

PHP_FUNCTION(gtk4_adw_init)
{
	ZEND_PARSE_PARAMETERS_NONE();

	/* adw_init() aborts when there is no display, so probe GTK first. */
	if (!gtk_init_check()) {
		RETURN_FALSE;
	}
	adw_init();
	RETURN_TRUE;
}

PHP_FUNCTION(gtk4_gtk_version)
{
	ZEND_PARSE_PARAMETERS_NONE();
	RETURN_STR(zend_strpprintf(0, "%u.%u.%u",
		gtk_get_major_version(), gtk_get_minor_version(), gtk_get_micro_version()));
}

PHP_FUNCTION(gtk4_adw_version)
{
	ZEND_PARSE_PARAMETERS_NONE();
	RETURN_STR(zend_strpprintf(0, "%u.%u.%u",
		adw_get_major_version(), adw_get_minor_version(), adw_get_micro_version()));
}

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gtk4_init, 0, 0, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gtk4_version, 0, 0, IS_STRING, 0)
ZEND_END_ARG_INFO()

static const zend_function_entry gtk4_functions[] = {
	ZEND_NS_NAMED_FE("Gtk", init, ZEND_FN(gtk4_gtk_init), arginfo_gtk4_init)
	ZEND_NS_NAMED_FE("Gtk", version, ZEND_FN(gtk4_gtk_version), arginfo_gtk4_version)
	ZEND_NS_NAMED_FE("Adw", init, ZEND_FN(gtk4_adw_init), arginfo_gtk4_init)
	ZEND_NS_NAMED_FE("Adw", version, ZEND_FN(gtk4_adw_version), arginfo_gtk4_version)
	PHP_FE_END
};

static PHP_GINIT_FUNCTION(gtk4)
{
#if defined(COMPILE_DL_GTK4) && defined(ZTS)
	ZEND_TSRMLS_CACHE_UPDATE();
#endif
	memset(gtk4_globals, 0, sizeof(*gtk4_globals));
}

PHP_MINIT_FUNCTION(gtk4)
{
	php_gtk4_pin_module();
	php_gtk4_object_minit();
	php_gtk4_enums_minit();
	php_gtk4_gio_minit();
	php_gtk4_widget_minit();
	php_gtk4_window_minit();
	php_gtk4_containers_minit();
	php_gtk4_controls_minit();
	php_gtk4_css_minit();
	php_gtk4_file_dialog_minit();
	php_gtk4_adw_minit();
	php_gtk4_multi_layout_minit();
	php_gtk4_tabs_minit();

	return SUCCESS;
}

PHP_MSHUTDOWN_FUNCTION(gtk4)
{
	php_gtk4_object_mshutdown();
	return SUCCESS;
}

PHP_RINIT_FUNCTION(gtk4)
{
#if defined(COMPILE_DL_GTK4) && defined(ZTS)
	ZEND_TSRMLS_CACHE_UPDATE();
#endif
	GTK4_G(running_app) = NULL;
	php_gtk4_closures_rinit();
	return SUCCESS;
}

PHP_RSHUTDOWN_FUNCTION(gtk4)
{
	php_gtk4_closures_rshutdown();
	return SUCCESS;
}

PHP_MINFO_FUNCTION(gtk4)
{
	char compiled[32], runtime[32];

	php_info_print_table_start();
	php_info_print_table_row(2, "GTK 4 and libadwaita support", "enabled");
	php_info_print_table_row(2, "Extension version", PHP_GTK4_VERSION);

	snprintf(compiled, sizeof(compiled), "%d.%d.%d", GTK_MAJOR_VERSION, GTK_MINOR_VERSION, GTK_MICRO_VERSION);
	snprintf(runtime, sizeof(runtime), "%u.%u.%u",
		gtk_get_major_version(), gtk_get_minor_version(), gtk_get_micro_version());
	php_info_print_table_row(2, "GTK compiled version", compiled);
	php_info_print_table_row(2, "GTK runtime version", runtime);

	snprintf(compiled, sizeof(compiled), "%d.%d.%d", ADW_MAJOR_VERSION, ADW_MINOR_VERSION, ADW_MICRO_VERSION);
	snprintf(runtime, sizeof(runtime), "%u.%u.%u",
		adw_get_major_version(), adw_get_minor_version(), adw_get_micro_version());
	php_info_print_table_row(2, "libadwaita compiled version", compiled);
	php_info_print_table_row(2, "libadwaita runtime version", runtime);
	php_info_print_table_end();
}

zend_module_entry gtk4_module_entry = {
	STANDARD_MODULE_HEADER,
	"gtk4",
	gtk4_functions,
	PHP_MINIT(gtk4),
	PHP_MSHUTDOWN(gtk4),
	PHP_RINIT(gtk4),
	PHP_RSHUTDOWN(gtk4),
	PHP_MINFO(gtk4),
	PHP_GTK4_VERSION,
	PHP_MODULE_GLOBALS(gtk4),
	PHP_GINIT(gtk4),
	NULL,
	NULL,
	STANDARD_MODULE_PROPERTIES_EX
};

#ifdef COMPILE_DL_GTK4
# ifdef ZTS
ZEND_TSRMLS_CACHE_DEFINE()
# endif
ZEND_GET_MODULE(gtk4)
#endif
