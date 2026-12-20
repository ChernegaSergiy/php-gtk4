/*
 * php-gtk4: GTK 4 and libadwaita bindings for PHP
 *
 * Copyright (c) 2026 Serhii Cherneha
 * Licensed under the CSSM-ULv2. See LICENSE for details.
 *
 */

#include "../php_gtk4.h"
#include "arginfo.h"

static const zend_function_entry gtk_file_dialog_methods[] = {
	PHP_FE_END
};

void php_gtk4_file_dialog_minit(void)
{
	zend_class_entry *ce = php_gtk4_register_class("Gtk\\FileDialog", gtk4_object_ce,
		GTK_TYPE_FILE_DIALOG, gtk_file_dialog_methods);
	ce->ce_flags |= ZEND_ACC_FINAL;
}
