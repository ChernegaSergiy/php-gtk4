/*
 * php-gtk4: GTK 4 and libadwaita bindings for PHP
 *
 * Copyright (c) 2026 Serhii Cherneha
 * Licensed under the CSSM-ULv2. See LICENSE for details.
 */

#ifndef PHP_GTK4_H
#define PHP_GTK4_H

#ifdef HAVE_CONFIG_H
# include "config.h"
#endif

#include "php.h"
#include "zend_exceptions.h"
#include "zend_interfaces.h"

#include <gtk/gtk.h>
#include <adwaita.h>

extern zend_module_entry gtk4_module_entry;
#define phpext_gtk4_ptr &gtk4_module_entry

#define PHP_GTK4_VERSION "0.3.0"

#if defined(ZTS) && defined(COMPILE_DL_GTK4)
ZEND_TSRMLS_CACHE_EXTERN()
#endif

ZEND_BEGIN_MODULE_GLOBALS(gtk4)
	/* Live signal closures, released before the object store goes away. */
	HashTable closures;
	/* Application whose main loop is running, quit when a callback throws. */
	GApplication *running_app;
ZEND_END_MODULE_GLOBALS(gtk4)

ZEND_EXTERN_MODULE_GLOBALS(gtk4)
#define GTK4_G(v) ZEND_MODULE_GLOBALS_ACCESSOR(gtk4, v)

/*
 * A PHP object that wraps one GObject instance. The wrapper owns a toggle
 * reference to the GObject, and `held` tells whether the GObject currently
 * keeps the wrapper alive in return (see php_gtk4_toggle_notify()).
 */
typedef struct _php_gtk4_object {
	GObject *gobj;
	bool held;
	zend_object std;
} php_gtk4_object;

static inline php_gtk4_object *php_gtk4_object_from_obj(zend_object *obj)
{
	return (php_gtk4_object *) ((char *) obj - XtOffsetOf(php_gtk4_object, std));
}

#define Z_GTK4_OBJ_P(zv) php_gtk4_object_from_obj(Z_OBJ_P(zv))

/* Class entries shared between source files. */
extern zend_class_entry *gtk4_object_ce;
extern zend_class_entry *gtk4_gio_application_ce;
extern zend_class_entry *gtk4_async_result_ce;
extern zend_class_entry *gtk4_application_ce;
extern zend_class_entry *gtk4_widget_ce;
extern zend_class_entry *gtk4_layout_manager_ce;
extern zend_class_entry *gtk_adjustment_ce;
extern zend_class_entry *gtk4_window_ce;
extern zend_class_entry *gtk4_application_window_ce;
extern zend_class_entry *gtk4_list_box_row_ce;
extern zend_class_entry *gtk4_popover_ce;

/* object.c */
zend_class_entry *php_gtk4_register_class(const char *name, zend_class_entry *parent,
	GType gtype, const zend_function_entry *methods);
zend_class_entry *php_gtk4_class_for_gtype(GType gtype);
GType php_gtk4_gtype_for_class(zend_class_entry *ce);
GObject *php_gtk4_fetch(zval *zv);
bool php_gtk4_construct(zval *object, const char *first_property_name, ...);
void php_gtk4_object_wrap(zval *zv, GObject *gobj);
bool php_gtk4_get_property(GObject *gobj, const char *name, zval *return_value);
bool php_gtk4_set_property(GObject *gobj, const char *name, zval *value);

/* value.c */
bool php_gtk4_zval_to_gvalue(zval *zv, GValue *value);
void php_gtk4_gvalue_to_zval(const GValue *value, zval *zv);

/* controls.c */
const char *php_gtk4_editable_get_text(GtkWidget *widget);
void php_gtk4_editable_set_text(GtkWidget *widget, const char *text);

/* closure.c */
GClosure *php_gtk4_closure_new(zval *callback, zval *args, uint32_t argc);
void php_gtk4_closures_rinit(void);
void php_gtk4_closures_rshutdown(void);

/* Registration of classes, called from MINIT in this order. */
void php_gtk4_object_minit(void);
void php_gtk4_object_mshutdown(void);
void php_gtk4_enums_minit(void);
void php_gtk4_gio_minit(void);
void php_gtk4_widget_minit(void);
void php_gtk4_window_minit(void);
void php_gtk4_containers_minit(void);
void php_gtk4_controls_minit(void);
void php_gtk4_css_minit(void);
void php_gtk4_file_dialog_minit(void);
void php_gtk4_adw_minit(void);
void php_gtk4_multi_layout_minit(void);
#if ADW_CHECK_VERSION(1, 6, 0)
bool php_gtk4_layout_name_valid(AdwLayout *layout, const char *name);
#endif
void php_gtk4_tabs_minit(void);

#define GTK4_CONST(ce, name, value) \
	zend_declare_class_constant_long((ce), (name), sizeof(name) - 1, (zend_long) (value))

/*
 * Fetches the GObject behind $this as `ctype *var`, or returns from the
 * method with an Error when the constructor was never called.
 */
#define GTK4_FETCH(ctype, var) \
	ctype *var = (ctype *) php_gtk4_fetch(ZEND_THIS); \
	if (UNEXPECTED(!var)) { \
		RETURN_THROWS(); \
	}

#define GTK4_FETCH_ARG(ctype, var, zv) \
	ctype *var = (ctype *) php_gtk4_fetch(zv); \
	if (UNEXPECTED(!var)) { \
		RETURN_THROWS(); \
	}

/*
 * Method bodies for the common getter and setter shapes. Each one binds a
 * PHP method to a C function that takes the instance as its first argument.
 */
#define GTK4_METHOD_VOID(cls, name, ctype, fn) \
	PHP_METHOD(cls, name) \
	{ \
		ZEND_PARSE_PARAMETERS_NONE(); \
		GTK4_FETCH(ctype, self); \
		fn(self); \
	}

#define GTK4_METHOD_GET_BOOL(cls, name, ctype, fn) \
	PHP_METHOD(cls, name) \
	{ \
		ZEND_PARSE_PARAMETERS_NONE(); \
		GTK4_FETCH(ctype, self); \
		RETURN_BOOL(fn(self)); \
	}

#define GTK4_METHOD_SET_BOOL(cls, name, ctype, fn) \
	PHP_METHOD(cls, name) \
	{ \
		bool value; \
		ZEND_PARSE_PARAMETERS_START(1, 1) \
			Z_PARAM_BOOL(value) \
		ZEND_PARSE_PARAMETERS_END(); \
		GTK4_FETCH(ctype, self); \
		fn(self, value); \
	}

#define GTK4_METHOD_GET_LONG(cls, name, ctype, fn) \
	PHP_METHOD(cls, name) \
	{ \
		ZEND_PARSE_PARAMETERS_NONE(); \
		GTK4_FETCH(ctype, self); \
		RETURN_LONG((zend_long) fn(self)); \
	}

#define GTK4_METHOD_SET_LONG(cls, name, ctype, fn) \
	PHP_METHOD(cls, name) \
	{ \
		zend_long value; \
		ZEND_PARSE_PARAMETERS_START(1, 1) \
			Z_PARAM_LONG(value) \
		ZEND_PARSE_PARAMETERS_END(); \
		GTK4_FETCH(ctype, self); \
		fn(self, (int) value); \
	}

#define GTK4_METHOD_GET_DOUBLE(cls, name, ctype, fn) \
	PHP_METHOD(cls, name) \
	{ \
		ZEND_PARSE_PARAMETERS_NONE(); \
		GTK4_FETCH(ctype, self); \
		RETURN_DOUBLE(fn(self)); \
	}

#define GTK4_METHOD_SET_DOUBLE(cls, name, ctype, fn) \
	PHP_METHOD(cls, name) \
	{ \
		double value; \
		ZEND_PARSE_PARAMETERS_START(1, 1) \
			Z_PARAM_DOUBLE(value) \
		ZEND_PARSE_PARAMETERS_END(); \
		GTK4_FETCH(ctype, self); \
		fn(self, value); \
	}

#define GTK4_METHOD_GET_STRING(cls, name, ctype, fn) \
	PHP_METHOD(cls, name) \
	{ \
		ZEND_PARSE_PARAMETERS_NONE(); \
		GTK4_FETCH(ctype, self); \
		const char *result = fn(self); \
		RETURN_STRING(result ? result : ""); \
	}

#define GTK4_METHOD_GET_NULLABLE_STRING(cls, name, ctype, fn) \
	PHP_METHOD(cls, name) \
	{ \
		ZEND_PARSE_PARAMETERS_NONE(); \
		GTK4_FETCH(ctype, self); \
		const char *result = fn(self); \
		if (result) { \
			RETURN_STRING(result); \
		} \
		RETURN_NULL(); \
	}

#define GTK4_METHOD_SET_STRING(cls, name, ctype, fn) \
	PHP_METHOD(cls, name) \
	{ \
		zend_string *value; \
		ZEND_PARSE_PARAMETERS_START(1, 1) \
			Z_PARAM_STR(value) \
		ZEND_PARSE_PARAMETERS_END(); \
		GTK4_FETCH(ctype, self); \
		fn(self, ZSTR_VAL(value)); \
	}

#define GTK4_METHOD_SET_NULLABLE_STRING(cls, name, ctype, fn) \
	PHP_METHOD(cls, name) \
	{ \
		zend_string *value; \
		ZEND_PARSE_PARAMETERS_START(1, 1) \
			Z_PARAM_STR_OR_NULL(value) \
		ZEND_PARSE_PARAMETERS_END(); \
		GTK4_FETCH(ctype, self); \
		fn(self, value ? ZSTR_VAL(value) : NULL); \
	}

#define GTK4_METHOD_GET_OBJECT(cls, name, ctype, fn) \
	PHP_METHOD(cls, name) \
	{ \
		ZEND_PARSE_PARAMETERS_NONE(); \
		GTK4_FETCH(ctype, self); \
		php_gtk4_object_wrap(return_value, (GObject *) fn(self)); \
	}

#define GTK4_METHOD_SET_OBJECT(cls, name, ctype, fn, arg_ce, arg_ctype) \
	PHP_METHOD(cls, name) \
	{ \
		zval *zarg; \
		ZEND_PARSE_PARAMETERS_START(1, 1) \
			Z_PARAM_OBJECT_OF_CLASS(zarg, arg_ce) \
		ZEND_PARSE_PARAMETERS_END(); \
		GTK4_FETCH(ctype, self); \
		GTK4_FETCH_ARG(arg_ctype, arg, zarg); \
		fn(self, arg); \
	}

#define GTK4_METHOD_SET_NULLABLE_OBJECT(cls, name, ctype, fn, arg_ce, arg_ctype) \
	PHP_METHOD(cls, name) \
	{ \
		zval *zarg; \
		arg_ctype *arg = NULL; \
		ZEND_PARSE_PARAMETERS_START(1, 1) \
			Z_PARAM_OBJECT_OF_CLASS_OR_NULL(zarg, arg_ce) \
		ZEND_PARSE_PARAMETERS_END(); \
		GTK4_FETCH(ctype, self); \
		if (zarg) { \
			arg = (arg_ctype *) php_gtk4_fetch(zarg); \
			if (UNEXPECTED(!arg)) { \
				RETURN_THROWS(); \
			} \
		} \
		fn(self, arg); \
	}

#define GTK4_METHOD_SET_WIDGET(cls, name, ctype, fn) \
	GTK4_METHOD_SET_OBJECT(cls, name, ctype, fn, gtk4_widget_ce, GtkWidget)

#define GTK4_METHOD_SET_NULLABLE_WIDGET(cls, name, ctype, fn) \
	GTK4_METHOD_SET_NULLABLE_OBJECT(cls, name, ctype, fn, gtk4_widget_ce, GtkWidget)

#endif /* PHP_GTK4_H */
