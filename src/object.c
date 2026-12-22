/*
 * php-gtk4: GTK 4 and libadwaita bindings for PHP
 *
 * Copyright (c) 2026 Serhii Cherneha
 * Licensed under the CSSM-ULv2. See LICENSE for details.
 *
 * G\Object: the base class that wraps a GObject, plus the registry that maps
 * GTypes to PHP classes and back.
 */

#include "../php_gtk4.h"
#include "arginfo.h"

zend_class_entry *gtk4_object_ce;

static zend_object_handlers gtk4_object_handlers;

/* GType -> zend_class_entry*, filled while classes are registered. */
static HashTable gtype_classes;
/* zend_class_entry* -> GType, for constructors of PHP subclasses. */
static HashTable class_gtypes;
/* GObject qdata that points back at the live PHP wrapper. */
static GQuark wrapper_quark;

/*
 * Keeps one PHP wrapper per GObject for as long as the GObject lives.
 *
 * A wrapper cannot simply own a plain reference to its GObject and be owned
 * by it in return, because the two would keep each other alive forever. The
 * wrapper owns a toggle reference instead. GLib calls this function when that
 * becomes the only reference left to the GObject (is_last_ref) and again when
 * something else takes a reference (GTK adding the widget to a parent, for
 * example):
 *
 *  - while anything else refers to the GObject, the GObject holds the wrapper
 *    through an extra PHP reference, so the wrapper, its subclass and its PHP
 *    state survive without a PHP variable pointing at it;
 *  - once only the wrapper refers to the GObject, that extra reference is
 *    dropped and the wrapper is freed together with its last PHP reference.
 */
static void php_gtk4_toggle_notify(gpointer data, GObject *gobj, gboolean is_last_ref)
{
	php_gtk4_object *intern = data;

	if (is_last_ref) {
		if (intern->held) {
			intern->held = false;
			OBJ_RELEASE(&intern->std);
		}
	} else if (!intern->held) {
		intern->held = true;
		GC_ADDREF(&intern->std);
	}
}

/*
 * Binds intern to gobj and takes over one reference to gobj that the caller
 * owns, replacing it with the toggle reference. The wrapper starts out held;
 * if the dropped reference was the last other one, the notification fires
 * right here and releases the hold again.
 */
static void php_gtk4_object_attach(php_gtk4_object *intern, GObject *gobj)
{
	intern->gobj = gobj;
	g_object_set_qdata(gobj, wrapper_quark, intern);

	intern->held = true;
	GC_ADDREF(&intern->std);
	g_object_add_toggle_ref(gobj, php_gtk4_toggle_notify, intern);
	g_object_unref(gobj);
}

static zend_object *php_gtk4_object_create(zend_class_entry *ce)
{
	php_gtk4_object *intern = zend_object_alloc(sizeof(php_gtk4_object), ce);

	intern->gobj = NULL;
	intern->held = false;
	zend_object_std_init(&intern->std, ce);
	object_properties_init(&intern->std, ce);
	intern->std.handlers = &gtk4_object_handlers;

	return &intern->std;
}

static void php_gtk4_object_free(zend_object *object)
{
	php_gtk4_object *intern = php_gtk4_object_from_obj(object);

	if (intern->gobj) {
		GObject *gobj = intern->gobj;

		intern->gobj = NULL;
		if (g_object_get_qdata(gobj, wrapper_quark) == intern) {
			g_object_set_qdata(gobj, wrapper_quark, NULL);
		}
		/* Also drops the reference to gobj that the toggle reference stands for. */
		g_object_remove_toggle_ref(gobj, php_gtk4_toggle_notify, intern);
	}

	zend_object_std_dtor(object);
}

zend_class_entry *php_gtk4_register_class(const char *name, zend_class_entry *parent,
	GType gtype, const zend_function_entry *methods)
{
	zend_class_entry ce, *registered;

	INIT_CLASS_ENTRY_EX(ce, name, strlen(name), methods);
	registered = zend_register_internal_class_ex(&ce, parent);
	registered->create_object = php_gtk4_object_create;
#if PHP_VERSION_ID >= 80300
	registered->default_object_handlers = &gtk4_object_handlers;
#endif

	zend_hash_index_update_ptr(&gtype_classes, (zend_ulong) gtype, registered);
	zend_hash_index_update_ptr(&class_gtypes, (zend_ulong) (uintptr_t) registered,
		(void *) (uintptr_t) gtype);

	return registered;
}

/* Returns the PHP class registered for gtype or its nearest ancestor. */
zend_class_entry *php_gtk4_class_for_gtype(GType gtype)
{
	for (; gtype; gtype = g_type_parent(gtype)) {
		zend_class_entry *ce = zend_hash_index_find_ptr(&gtype_classes, (zend_ulong) gtype);
		if (ce) {
			return ce;
		}
	}
	return gtk4_object_ce;
}

/* Returns the GType that instances of ce (or a PHP subclass of it) wrap. */
GType php_gtk4_gtype_for_class(zend_class_entry *ce)
{
	for (; ce; ce = ce->parent) {
		void *gtype = zend_hash_index_find_ptr(&class_gtypes, (zend_ulong) (uintptr_t) ce);
		if (gtype) {
			return (GType) (uintptr_t) gtype;
		}
	}
	return G_TYPE_OBJECT;
}

GObject *php_gtk4_fetch(zval *zv)
{
	php_gtk4_object *intern = Z_GTK4_OBJ_P(zv);

	if (UNEXPECTED(!intern->gobj)) {
		zend_throw_error(NULL, "%s object is not initialized, call parent::__construct() first",
			ZSTR_VAL(Z_OBJCE_P(zv)->name));
		return NULL;
	}
	return intern->gobj;
}

/*
 * Makes intern the wrapper of a freshly created gobj. Widgets start with a
 * floating reference that we sink; windows are already owned by GTK, so
 * ref_sink adds our own reference; plain objects hand their initial reference
 * to us. Either way we end up owning one reference, which attach() converts.
 */
static void php_gtk4_object_adopt(php_gtk4_object *intern, GObject *gobj)
{
	if (G_IS_INITIALLY_UNOWNED(gobj)) {
		g_object_ref_sink(gobj);
	}
	php_gtk4_object_attach(intern, gobj);
}

static bool php_gtk4_check_constructible(zval *object, GType *gtype)
{
	if (Z_GTK4_OBJ_P(object)->gobj) {
		zend_throw_error(NULL, "%s object is already initialized", ZSTR_VAL(Z_OBJCE_P(object)->name));
		return false;
	}

	*gtype = php_gtk4_gtype_for_class(Z_OBJCE_P(object));
	if (G_TYPE_IS_ABSTRACT(*gtype)) {
		zend_throw_error(NULL, "Cannot instantiate abstract GType %s", g_type_name(*gtype));
		return false;
	}
	return true;
}

/*
 * Creates the GObject for a constructor call, passing a NULL-terminated list
 * of property names and values to g_object_new().
 */
bool php_gtk4_construct(zval *object, const char *first_property_name, ...)
{
	GType gtype;
	GObject *gobj;
	va_list args;

	if (!php_gtk4_check_constructible(object, &gtype)) {
		return false;
	}

	va_start(args, first_property_name);
	gobj = g_object_new_valist(gtype, first_property_name, args);
	va_end(args);

	php_gtk4_object_adopt(Z_GTK4_OBJ_P(object), gobj);
	return true;
}

/* Returns the wrapper of gobj in zv, creating one when none is alive. */
void php_gtk4_object_wrap(zval *zv, GObject *gobj)
{
	php_gtk4_object *intern;

	if (!gobj) {
		ZVAL_NULL(zv);
		return;
	}

	intern = g_object_get_qdata(gobj, wrapper_quark);
	if (intern) {
		GC_ADDREF(&intern->std);
		ZVAL_OBJ(zv, &intern->std);
		return;
	}

	object_init_ex(zv, php_gtk4_class_for_gtype(G_OBJECT_TYPE(gobj)));
	php_gtk4_object_attach(Z_GTK4_OBJ_P(zv), g_object_ref(gobj));
}

static GParamSpec *php_gtk4_find_property(GObject *gobj, const char *name)
{
	GParamSpec *pspec = g_object_class_find_property(G_OBJECT_GET_CLASS(gobj), name);

	if (!pspec) {
		zend_throw_error(NULL, "Undefined property %s::$%s", G_OBJECT_TYPE_NAME(gobj), name);
	}
	return pspec;
}

bool php_gtk4_get_property(GObject *gobj, const char *name, zval *return_value)
{
	GValue value = G_VALUE_INIT;
	GParamSpec *pspec = php_gtk4_find_property(gobj, name);

	if (!pspec) {
		return false;
	}
	if (!(pspec->flags & G_PARAM_READABLE)) {
		zend_throw_error(NULL, "Property %s::$%s is not readable", G_OBJECT_TYPE_NAME(gobj), pspec->name);
		return false;
	}

	g_value_init(&value, pspec->value_type);
	g_object_get_property(gobj, pspec->name, &value);
	php_gtk4_gvalue_to_zval(&value, return_value);
	g_value_unset(&value);
	return true;
}

bool php_gtk4_set_property(GObject *gobj, const char *name, zval *zv)
{
	GValue value = G_VALUE_INIT;
	GParamSpec *pspec = php_gtk4_find_property(gobj, name);
	bool ok;

	if (!pspec) {
		return false;
	}
	if (!(pspec->flags & G_PARAM_WRITABLE) || (pspec->flags & G_PARAM_CONSTRUCT_ONLY)) {
		zend_throw_error(NULL, "Property %s::$%s is not writable", G_OBJECT_TYPE_NAME(gobj), pspec->name);
		return false;
	}

	g_value_init(&value, pspec->value_type);
	ok = php_gtk4_zval_to_gvalue(zv, &value);
#if ADW_CHECK_VERSION(1, 6, 0)
	if (ok && ADW_IS_LAYOUT(gobj) && strcmp(pspec->name, "name") == 0) {
		ok = php_gtk4_layout_name_valid(ADW_LAYOUT(gobj), g_value_get_string(&value));
	}
#endif
#if ADW_CHECK_VERSION(1, 5, 0)
	/* Clearing a non-null default makes libadwaita hash a NULL response ID. */
	if (ok && ADW_IS_ALERT_DIALOG(gobj) && strcmp(pspec->name, "default-response") == 0
			&& !g_value_get_string(&value) && adw_alert_dialog_get_default_response(ADW_ALERT_DIALOG(gobj))) {
		zend_value_error("Cannot safely clear an existing default response in libadwaita");
		ok = false;
	}
#endif
	if (ok) {
		g_object_set_property(gobj, pspec->name, &value);
	}
	g_value_unset(&value);
	return ok;
}

/* Creates a gtype instance with construct properties taken from a PHP array. */
static GObject *php_gtk4_new_with_properties(GType gtype, HashTable *properties)
{
	GObjectClass *klass = g_type_class_ref(gtype);
	uint32_t count = properties ? zend_hash_num_elements(properties) : 0;
	const char **names = NULL;
	GValue *values = NULL;
	GObject *gobj = NULL;
	zend_string *key;
	zval *entry;
	uint32_t n = 0, i;

	if (count) {
		names = ecalloc(count, sizeof(char *));
		values = ecalloc(count, sizeof(GValue));

		ZEND_HASH_FOREACH_STR_KEY_VAL(properties, key, entry) {
			GParamSpec *pspec;

			if (!key) {
				zend_argument_value_error(1, "must be an array with property names as keys");
				goto cleanup;
			}
			pspec = g_object_class_find_property(klass, ZSTR_VAL(key));
			if (!pspec) {
				zend_throw_error(NULL, "Undefined property %s::$%s", g_type_name(gtype), ZSTR_VAL(key));
				goto cleanup;
			}
			if (!(pspec->flags & G_PARAM_WRITABLE)) {
				zend_throw_error(NULL, "Property %s::$%s is not writable", g_type_name(gtype), pspec->name);
				goto cleanup;
			}

			g_value_init(&values[n], pspec->value_type);
			names[n] = pspec->name;
			n++;
			if (!php_gtk4_zval_to_gvalue(entry, &values[n - 1])) {
				goto cleanup;
			}
		} ZEND_HASH_FOREACH_END();
	}

	gobj = g_object_new_with_properties(gtype, n, names, values);

cleanup:
	for (i = 0; i < n; i++) {
		g_value_unset(&values[i]);
	}
	if (names) {
		efree(names);
		efree(values);
	}
	g_type_class_unref(klass);
	return gobj;
}

PHP_METHOD(G_Object, __construct)
{
	HashTable *properties = NULL;
	GType gtype;
	GObject *gobj;

	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_ARRAY_HT(properties)
	ZEND_PARSE_PARAMETERS_END();

	if (!php_gtk4_check_constructible(ZEND_THIS, &gtype)) {
		RETURN_THROWS();
	}

	gobj = php_gtk4_new_with_properties(gtype, properties);
	if (!gobj) {
		RETURN_THROWS();
	}
	php_gtk4_object_adopt(Z_GTK4_OBJ_P(ZEND_THIS), gobj);
}

static void php_gtk4_connect(INTERNAL_FUNCTION_PARAMETERS, bool after)
{
	zend_string *signal;
	zend_fcall_info fci;
	zend_fcall_info_cache fcc;
	zval *args = NULL;
	uint32_t argc = 0;
	guint signal_id;
	GQuark detail;
	GClosure *closure;

	ZEND_PARSE_PARAMETERS_START(2, -1)
		Z_PARAM_STR(signal)
		Z_PARAM_FUNC(fci, fcc)
		Z_PARAM_VARIADIC('*', args, argc)
	ZEND_PARSE_PARAMETERS_END();

	GTK4_FETCH(GObject, self);

	if (!g_signal_parse_name(ZSTR_VAL(signal), G_OBJECT_TYPE(self), &signal_id, &detail, TRUE)) {
		zend_argument_value_error(1, "must be a signal of %s, \"%s\" given",
			G_OBJECT_TYPE_NAME(self), ZSTR_VAL(signal));
		RETURN_THROWS();
	}

	/* Earlier releases emit &new_value (double **) instead of new_value (double *). */
	if (ADW_IS_SPIN_ROW(self) && signal_id == g_signal_lookup("input", ADW_TYPE_SPIN_ROW)) {
		guint minor = adw_get_minor_version(), micro = adw_get_micro_version();
		if ((minor == 4 && micro < 6) || (minor == 5 && micro < 2)) {
			zend_throw_error(NULL, "SpinRow::input requires libadwaita 1.4.6 or 1.5.2 and later");
			RETURN_THROWS();
		}
	}

	closure = php_gtk4_closure_new(&fci.function_name, args, argc);
	RETURN_LONG((zend_long) g_signal_connect_closure_by_id(self, signal_id, detail, closure, after));
}

PHP_METHOD(G_Object, connect)
{
	php_gtk4_connect(INTERNAL_FUNCTION_PARAM_PASSTHRU, false);
}

PHP_METHOD(G_Object, connectAfter)
{
	php_gtk4_connect(INTERNAL_FUNCTION_PARAM_PASSTHRU, true);
}

PHP_METHOD(G_Object, disconnect)
{
	zend_long handler_id;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(handler_id)
	ZEND_PARSE_PARAMETERS_END();

	GTK4_FETCH(GObject, self);

	if (handler_id <= 0 || !g_signal_handler_is_connected(self, (gulong) handler_id)) {
		zend_argument_value_error(1, "must be a connected handler ID");
		RETURN_THROWS();
	}
	g_signal_handler_disconnect(self, (gulong) handler_id);
}

PHP_METHOD(G_Object, emit)
{
	zend_string *signal;
	zval *args = NULL;
	uint32_t argc = 0, initialized = 0, i;
	guint signal_id;
	GQuark detail;
	GSignalQuery query;
	GValue *params;

	ZEND_PARSE_PARAMETERS_START(1, -1)
		Z_PARAM_STR(signal)
		Z_PARAM_VARIADIC('*', args, argc)
	ZEND_PARSE_PARAMETERS_END();

	GTK4_FETCH(GObject, self);

	if (!g_signal_parse_name(ZSTR_VAL(signal), G_OBJECT_TYPE(self), &signal_id, &detail, TRUE)) {
		zend_argument_value_error(1, "must be a signal of %s, \"%s\" given",
			G_OBJECT_TYPE_NAME(self), ZSTR_VAL(signal));
		RETURN_THROWS();
	}

	g_signal_query(signal_id, &query);
	if (argc != query.n_params) {
		zend_argument_count_error("Signal %s::%s expects %u argument(s), %u given",
			G_OBJECT_TYPE_NAME(self), query.signal_name, query.n_params, argc);
		RETURN_THROWS();
	}

	/* params[0] is the instance, followed by the signal parameters. */
	params = ecalloc(argc + 1, sizeof(GValue));
	g_value_init(&params[0], G_OBJECT_TYPE(self));
	g_value_set_object(&params[0], self);
	initialized = 1;

	for (i = 0; i < argc; i++) {
		g_value_init(&params[i + 1], query.param_types[i] & ~G_SIGNAL_TYPE_STATIC_SCOPE);
		initialized++;
		if (!php_gtk4_zval_to_gvalue(&args[i], &params[i + 1])) {
			goto cleanup;
		}
	}

	if (query.return_type == G_TYPE_NONE) {
		g_signal_emitv(params, signal_id, detail, NULL);
	} else {
		GValue result = G_VALUE_INIT;

		g_value_init(&result, query.return_type & ~G_SIGNAL_TYPE_STATIC_SCOPE);
		g_signal_emitv(params, signal_id, detail, &result);
		if (!EG(exception)) {
			php_gtk4_gvalue_to_zval(&result, return_value);
		}
		g_value_unset(&result);
	}

cleanup:
	for (i = 0; i < initialized; i++) {
		g_value_unset(&params[i]);
	}
	efree(params);
}

PHP_METHOD(G_Object, get)
{
	zend_string *name;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();

	GTK4_FETCH(GObject, self);

	if (!php_gtk4_get_property(self, ZSTR_VAL(name), return_value)) {
		RETURN_THROWS();
	}
}

PHP_METHOD(G_Object, set)
{
	zend_string *name;
	zval *value;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(name)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();

	GTK4_FETCH(GObject, self);

	if (!php_gtk4_set_property(self, ZSTR_VAL(name), value)) {
		RETURN_THROWS();
	}
}

PHP_METHOD(G_Object, __isset)
{
	zend_string *name;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();

	GTK4_FETCH(GObject, self);

	RETURN_BOOL(g_object_class_find_property(G_OBJECT_GET_CLASS(self), ZSTR_VAL(name)) != NULL);
}

PHP_METHOD(G_Object, getTypeName)
{
	ZEND_PARSE_PARAMETERS_NONE();

	GTK4_FETCH(GObject, self);

	RETURN_STRING(G_OBJECT_TYPE_NAME(self));
}

ZEND_BEGIN_ARG_INFO_EX(arginfo_g_object___construct, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, properties, IS_ARRAY, 0, "[]")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_g_object_connect, 0, 2, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, signal, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, callback, IS_CALLABLE, 0)
	ZEND_ARG_VARIADIC_TYPE_INFO(0, args, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_g_object_disconnect, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, handlerId, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_g_object_emit, 0, 1, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(0, signal, IS_STRING, 0)
	ZEND_ARG_VARIADIC_TYPE_INFO(0, args, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_g_object_get, 0, 1, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_g_object_set, 0, 2, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_g_object___isset, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
ZEND_END_ARG_INFO()

static const zend_function_entry g_object_methods[] = {
	PHP_ME(G_Object, __construct, arginfo_g_object___construct, ZEND_ACC_PUBLIC)
	PHP_ME(G_Object, connect, arginfo_g_object_connect, ZEND_ACC_PUBLIC)
	PHP_ME(G_Object, connectAfter, arginfo_g_object_connect, ZEND_ACC_PUBLIC)
	PHP_ME(G_Object, disconnect, arginfo_g_object_disconnect, ZEND_ACC_PUBLIC)
	PHP_ME(G_Object, emit, arginfo_g_object_emit, ZEND_ACC_PUBLIC)
	PHP_ME(G_Object, get, arginfo_g_object_get, ZEND_ACC_PUBLIC)
	PHP_ME(G_Object, set, arginfo_g_object_set, ZEND_ACC_PUBLIC)
	PHP_MALIAS(G_Object, __get, get, arginfo_g_object_get, ZEND_ACC_PUBLIC)
	PHP_MALIAS(G_Object, __set, set, arginfo_g_object_set, ZEND_ACC_PUBLIC)
	PHP_ME(G_Object, __isset, arginfo_g_object___isset, ZEND_ACC_PUBLIC)
	PHP_ME(G_Object, getTypeName, arginfo_gtk4_get_string, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

void php_gtk4_object_minit(void)
{
	zend_hash_init(&gtype_classes, 64, NULL, NULL, 1);
	zend_hash_init(&class_gtypes, 64, NULL, NULL, 1);
	wrapper_quark = g_quark_from_static_string("php-gtk4-wrapper");

	memcpy(&gtk4_object_handlers, zend_get_std_object_handlers(), sizeof(zend_object_handlers));
	gtk4_object_handlers.offset = XtOffsetOf(php_gtk4_object, std);
	gtk4_object_handlers.free_obj = php_gtk4_object_free;
	gtk4_object_handlers.clone_obj = NULL;

	gtk4_object_ce = php_gtk4_register_class("G\\Object", NULL, G_TYPE_OBJECT, g_object_methods);
}

void php_gtk4_object_mshutdown(void)
{
	zend_hash_destroy(&gtype_classes);
	zend_hash_destroy(&class_gtypes);
}
