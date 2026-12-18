/*
 * php-gtk4: GTK 4 and libadwaita bindings for PHP
 *
 * Copyright (c) 2026 Serhii Cherneha
 * Licensed under the CSSM-ULv2. See LICENSE for details.
 *
 * GClosure that calls a PHP callable, so any signal can have a PHP handler.
 */

#include "../php_gtk4.h"

typedef struct _php_gtk4_closure {
	GClosure closure;
	zval callback;
	/* Extra arguments passed after the signal parameters, or IS_UNDEF. */
	zval args;
} php_gtk4_closure;

/*
 * Drops the PHP values held by the closure. Releasing them can free PHP
 * objects and finalize other closures, so the fields are cleared first.
 */
static void php_gtk4_closure_release(php_gtk4_closure *pc)
{
	zval callback, args;

	ZVAL_COPY_VALUE(&callback, &pc->callback);
	ZVAL_COPY_VALUE(&args, &pc->args);
	ZVAL_UNDEF(&pc->callback);
	ZVAL_UNDEF(&pc->args);

	zval_ptr_dtor(&callback);
	zval_ptr_dtor(&args);
}

static void php_gtk4_closure_finalize(gpointer data, GClosure *closure)
{
	php_gtk4_closure *pc = (php_gtk4_closure *) closure;

	if (Z_TYPE(pc->callback) != IS_UNDEF) {
		zend_hash_index_del(&GTK4_G(closures), (zend_ulong) (uintptr_t) closure);
		php_gtk4_closure_release(pc);
	}
}

static void php_gtk4_closure_marshal(GClosure *closure, GValue *return_value,
	guint n_param_values, const GValue *param_values,
	gpointer invocation_hint, gpointer marshal_data)
{
	php_gtk4_closure *pc = (php_gtk4_closure *) closure;
	uint32_t extra, argc, i;
	zval *argv, *entry, retval;

	/* Released at request shutdown, or a previous handler threw. */
	if (Z_TYPE(pc->callback) == IS_UNDEF || EG(exception)) {
		return;
	}

	extra = Z_TYPE(pc->args) == IS_ARRAY ? zend_hash_num_elements(Z_ARRVAL(pc->args)) : 0;
	argc = n_param_values + extra;
	argv = safe_emalloc(argc ? argc : 1, sizeof(zval), 0);

	for (i = 0; i < n_param_values; i++) {
		php_gtk4_gvalue_to_zval(&param_values[i], &argv[i]);
	}
	/* AdwSpinRow::input has a double* output parameter. Never expose the pointer to PHP. */
	double *input = NULL;
	GSignalInvocationHint *hint = invocation_hint;
	if (hint && n_param_values == 2 && G_VALUE_HOLDS_POINTER(&param_values[1])
		&& G_VALUE_HOLDS(&param_values[0], ADW_TYPE_SPIN_ROW)
		&& hint->signal_id == g_signal_lookup("input", ADW_TYPE_SPIN_ROW)) {
		input = g_value_get_pointer(&param_values[1]);
		ZVAL_DOUBLE(&argv[1], 0.0);
		ZVAL_MAKE_REF(&argv[1]);
	}
	if (extra) {
		ZEND_HASH_FOREACH_VAL(Z_ARRVAL(pc->args), entry) {
			ZVAL_COPY(&argv[i], entry);
			i++;
		} ZEND_HASH_FOREACH_END();
	}

	ZVAL_UNDEF(&retval);
	if (call_user_function(NULL, NULL, &pc->callback, &retval, argc, argv) == SUCCESS
		&& !EG(exception)
		&& return_value && G_VALUE_TYPE(return_value) != G_TYPE_INVALID
		&& Z_TYPE(retval) != IS_UNDEF) {
		if (php_gtk4_zval_to_gvalue(&retval, return_value) && input && g_value_get_int(return_value) == TRUE) {
			zval *number = Z_REFVAL(argv[1]);
			if ((Z_TYPE_P(number) != IS_LONG && Z_TYPE_P(number) != IS_DOUBLE)
				|| !zend_finite(zval_get_double(number))) {
				g_value_set_int(return_value, GTK_INPUT_ERROR);
				zend_type_error("SpinRow input must produce a finite number");
			} else {
				*input = zval_get_double(number);
			}
		}
	}

	zval_ptr_dtor(&retval);
	for (i = 0; i < argc; i++) {
		zval_ptr_dtor(&argv[i]);
	}
	efree(argv);

	/* Stop the main loop so the exception surfaces from Application::run(). */
	if (EG(exception) && GTK4_G(running_app)) {
		g_application_quit(GTK4_G(running_app));
	}
}

GClosure *php_gtk4_closure_new(zval *callback, zval *args, uint32_t argc)
{
	GClosure *closure = g_closure_new_simple(sizeof(php_gtk4_closure), NULL);
	php_gtk4_closure *pc = (php_gtk4_closure *) closure;
	uint32_t i;

	ZVAL_COPY(&pc->callback, callback);
	if (argc) {
		array_init_size(&pc->args, argc);
		for (i = 0; i < argc; i++) {
			Z_TRY_ADDREF(args[i]);
			add_next_index_zval(&pc->args, &args[i]);
		}
	} else {
		ZVAL_UNDEF(&pc->args);
	}

	g_closure_set_marshal(closure, php_gtk4_closure_marshal);
	g_closure_add_finalize_notifier(closure, NULL, php_gtk4_closure_finalize);
	zend_hash_index_add_ptr(&GTK4_G(closures), (zend_ulong) (uintptr_t) closure, closure);

	return closure;
}

void php_gtk4_closures_rinit(void)
{
	zend_hash_init(&GTK4_G(closures), 16, NULL, NULL, 0);
}

/*
 * GObjects can outlive the request, and their closures would then touch
 * freed PHP values. Release every callback while the executor still runs.
 */
void php_gtk4_closures_rshutdown(void)
{
	while (zend_hash_num_elements(&GTK4_G(closures)) > 0) {
		php_gtk4_closure *pc = NULL;
		zend_ulong key = 0;

		ZEND_HASH_FOREACH_NUM_KEY_PTR(&GTK4_G(closures), key, pc) {
			break;
		} ZEND_HASH_FOREACH_END();

		zend_hash_index_del(&GTK4_G(closures), key);
		php_gtk4_closure_release(pc);
	}
	zend_hash_destroy(&GTK4_G(closures));
}
