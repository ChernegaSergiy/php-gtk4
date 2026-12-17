/*
 * php-gtk4: GTK 4 and libadwaita bindings for PHP
 *
 * Copyright (c) 2026 Serhii Cherneha
 * Licensed under the MIT License. See LICENSE for details.
 *
 * Conversion between PHP values and GValue, used by properties and signals.
 */

#include "../php_gtk4.h"

static bool php_gtk4_zval_to_strv(zval *zv, GValue *value)
{
	zval *entry;
	gchar **strv;
	uint32_t i = 0;

	if (Z_TYPE_P(zv) == IS_NULL) {
		g_value_set_boxed(value, NULL);
		return true;
	}
	if (Z_TYPE_P(zv) != IS_ARRAY) {
		zend_type_error("Expected array of strings for GType %s, got %s",
			g_type_name(G_VALUE_TYPE(value)), zend_zval_type_name(zv));
		return false;
	}

	strv = g_new0(gchar *, zend_hash_num_elements(Z_ARRVAL_P(zv)) + 1);
	ZEND_HASH_FOREACH_VAL(Z_ARRVAL_P(zv), entry) {
		zend_string *str = zval_try_get_string(entry);
		if (!str) {
			g_strfreev(strv);
			return false;
		}
		strv[i++] = g_strndup(ZSTR_VAL(str), ZSTR_LEN(str));
		zend_string_release(str);
	} ZEND_HASH_FOREACH_END();

	g_value_take_boxed(value, strv);
	return true;
}

static bool php_gtk4_zval_to_gobject(zval *zv, GValue *value)
{
	GType type = G_VALUE_TYPE(value);
	GObject *gobj;

	if (Z_TYPE_P(zv) == IS_NULL) {
		g_value_set_object(value, NULL);
		return true;
	}
	if (Z_TYPE_P(zv) != IS_OBJECT || !instanceof_function(Z_OBJCE_P(zv), gtk4_object_ce)) {
		zend_type_error("Expected instance of G\\Object for GType %s, got %s",
			g_type_name(type), zend_zval_type_name(zv));
		return false;
	}

	gobj = php_gtk4_fetch(zv);
	if (!gobj) {
		return false;
	}
	if (!G_TYPE_CHECK_INSTANCE_TYPE(gobj, type)) {
		zend_type_error("Expected instance of GType %s, got %s",
			g_type_name(type), G_OBJECT_TYPE_NAME(gobj));
		return false;
	}

	g_value_set_object(value, gobj);
	return true;
}

/*
 * Stores zv in value, which the caller has initialized with the target type.
 * Throws and returns false when the PHP value does not fit that type.
 */
bool php_gtk4_zval_to_gvalue(zval *zv, GValue *value)
{
	GType type = G_VALUE_TYPE(value);

	ZVAL_DEREF(zv);

	if (type == G_TYPE_STRV) {
		return php_gtk4_zval_to_strv(zv, value);
	}

	/* Only object types take objects (strings take Stringable), none take arrays. */
	if (Z_TYPE_P(zv) == IS_ARRAY
		|| (Z_TYPE_P(zv) == IS_OBJECT
			&& G_TYPE_FUNDAMENTAL(type) != G_TYPE_OBJECT
			&& G_TYPE_FUNDAMENTAL(type) != G_TYPE_INTERFACE
			&& G_TYPE_FUNDAMENTAL(type) != G_TYPE_STRING)) {
		zend_type_error("Cannot convert %s to GType %s", zend_zval_type_name(zv), g_type_name(type));
		return false;
	}

	switch (G_TYPE_FUNDAMENTAL(type)) {
		case G_TYPE_BOOLEAN:
			g_value_set_boolean(value, zend_is_true(zv));
			return true;
		case G_TYPE_CHAR:
			g_value_set_schar(value, (gint8) zval_get_long(zv));
			return true;
		case G_TYPE_UCHAR:
			g_value_set_uchar(value, (guchar) zval_get_long(zv));
			return true;
		case G_TYPE_INT:
			g_value_set_int(value, (gint) zval_get_long(zv));
			return true;
		case G_TYPE_UINT:
			g_value_set_uint(value, (guint) zval_get_long(zv));
			return true;
		case G_TYPE_LONG:
			g_value_set_long(value, (glong) zval_get_long(zv));
			return true;
		case G_TYPE_ULONG:
			g_value_set_ulong(value, (gulong) zval_get_long(zv));
			return true;
		case G_TYPE_INT64:
			g_value_set_int64(value, (gint64) zval_get_long(zv));
			return true;
		case G_TYPE_UINT64:
			g_value_set_uint64(value, (guint64) zval_get_long(zv));
			return true;
		case G_TYPE_FLOAT:
			g_value_set_float(value, (gfloat) zval_get_double(zv));
			return true;
		case G_TYPE_DOUBLE:
			g_value_set_double(value, zval_get_double(zv));
			return true;
		case G_TYPE_ENUM:
			g_value_set_enum(value, (gint) zval_get_long(zv));
			return true;
		case G_TYPE_FLAGS:
			g_value_set_flags(value, (guint) zval_get_long(zv));
			return true;
		case G_TYPE_STRING:
			if (Z_TYPE_P(zv) == IS_NULL) {
				g_value_set_string(value, NULL);
			} else {
				zend_string *str = zval_try_get_string(zv);
				if (!str) {
					return false;
				}
				g_value_set_string(value, ZSTR_VAL(str));
				zend_string_release(str);
			}
			return true;
		case G_TYPE_OBJECT:
		case G_TYPE_INTERFACE:
			return php_gtk4_zval_to_gobject(zv, value);
		default:
			zend_type_error("Cannot convert %s to GType %s",
				zend_zval_type_name(zv), g_type_name(type));
			return false;
	}
}

/* Converts value to a PHP value. Types without a PHP equivalent become null. */
void php_gtk4_gvalue_to_zval(const GValue *value, zval *zv)
{
	GType type = G_VALUE_TYPE(value);

	if (type == G_TYPE_STRV) {
		gchar **strv = g_value_get_boxed(value);
		array_init(zv);
		for (; strv && *strv; strv++) {
			add_next_index_string(zv, *strv);
		}
		return;
	}

	switch (G_TYPE_FUNDAMENTAL(type)) {
		case G_TYPE_BOOLEAN:
			ZVAL_BOOL(zv, g_value_get_boolean(value));
			return;
		case G_TYPE_CHAR:
			ZVAL_LONG(zv, g_value_get_schar(value));
			return;
		case G_TYPE_UCHAR:
			ZVAL_LONG(zv, g_value_get_uchar(value));
			return;
		case G_TYPE_INT:
			ZVAL_LONG(zv, g_value_get_int(value));
			return;
		case G_TYPE_UINT:
			ZVAL_LONG(zv, (zend_long) g_value_get_uint(value));
			return;
		case G_TYPE_LONG:
			ZVAL_LONG(zv, g_value_get_long(value));
			return;
		case G_TYPE_ULONG:
			ZVAL_LONG(zv, (zend_long) g_value_get_ulong(value));
			return;
		case G_TYPE_INT64:
			ZVAL_LONG(zv, (zend_long) g_value_get_int64(value));
			return;
		case G_TYPE_UINT64:
			ZVAL_LONG(zv, (zend_long) g_value_get_uint64(value));
			return;
		case G_TYPE_FLOAT:
			ZVAL_DOUBLE(zv, g_value_get_float(value));
			return;
		case G_TYPE_DOUBLE:
			ZVAL_DOUBLE(zv, g_value_get_double(value));
			return;
		case G_TYPE_ENUM:
			ZVAL_LONG(zv, g_value_get_enum(value));
			return;
		case G_TYPE_FLAGS:
			ZVAL_LONG(zv, (zend_long) g_value_get_flags(value));
			return;
		case G_TYPE_STRING: {
			const gchar *str = g_value_get_string(value);
			if (str) {
				ZVAL_STRING(zv, str);
			} else {
				ZVAL_NULL(zv);
			}
			return;
		}
		case G_TYPE_OBJECT:
		case G_TYPE_INTERFACE: {
			gpointer instance = g_value_peek_pointer(value);
			if (instance && G_IS_OBJECT(instance)) {
				php_gtk4_object_wrap(zv, G_OBJECT(instance));
			} else {
				ZVAL_NULL(zv);
			}
			return;
		}
		default:
			ZVAL_NULL(zv);
			return;
	}
}
