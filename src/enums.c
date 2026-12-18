/*
 * php-gtk4: GTK 4 and libadwaita bindings for PHP
 *
 * Copyright (c) 2026 Serhii Cherneha
 * Licensed under the CSSM-ULv2. See LICENSE for details.
 *
 * GLib, GTK and libadwaita enumerations, exposed as interface constants such
 * as Gtk\Orientation::VERTICAL. Interfaces keep them from being instantiated.
 */

#include "../php_gtk4.h"

static zend_class_entry *php_gtk4_register_enum(const char *name)
{
	zend_class_entry ce;

	INIT_CLASS_ENTRY_EX(ce, name, strlen(name), NULL);
	return zend_register_internal_interface(&ce);
}

void php_gtk4_enums_minit(void)
{
	zend_class_entry *ce;

	ce = php_gtk4_register_enum("Gio\\ApplicationFlags");
	GTK4_CONST(ce, "DEFAULT_FLAGS", 0);
	GTK4_CONST(ce, "IS_SERVICE", G_APPLICATION_IS_SERVICE);
	GTK4_CONST(ce, "IS_LAUNCHER", G_APPLICATION_IS_LAUNCHER);
	GTK4_CONST(ce, "HANDLES_OPEN", G_APPLICATION_HANDLES_OPEN);
	GTK4_CONST(ce, "HANDLES_COMMAND_LINE", G_APPLICATION_HANDLES_COMMAND_LINE);
	GTK4_CONST(ce, "SEND_ENVIRONMENT", G_APPLICATION_SEND_ENVIRONMENT);
	GTK4_CONST(ce, "NON_UNIQUE", G_APPLICATION_NON_UNIQUE);

	ce = php_gtk4_register_enum("Gtk\\Orientation");
	GTK4_CONST(ce, "HORIZONTAL", GTK_ORIENTATION_HORIZONTAL);
	GTK4_CONST(ce, "VERTICAL", GTK_ORIENTATION_VERTICAL);

	ce = php_gtk4_register_enum("Gtk\\Align");
	GTK4_CONST(ce, "FILL", GTK_ALIGN_FILL);
	GTK4_CONST(ce, "START", GTK_ALIGN_START);
	GTK4_CONST(ce, "END", GTK_ALIGN_END);
	GTK4_CONST(ce, "CENTER", GTK_ALIGN_CENTER);

	ce = php_gtk4_register_enum("Gtk\\SelectionMode");
	GTK4_CONST(ce, "NONE", GTK_SELECTION_NONE);
	GTK4_CONST(ce, "SINGLE", GTK_SELECTION_SINGLE);
	GTK4_CONST(ce, "BROWSE", GTK_SELECTION_BROWSE);
	GTK4_CONST(ce, "MULTIPLE", GTK_SELECTION_MULTIPLE);

	ce = php_gtk4_register_enum("Gtk\\PolicyType");
	GTK4_CONST(ce, "ALWAYS", GTK_POLICY_ALWAYS);
	GTK4_CONST(ce, "AUTOMATIC", GTK_POLICY_AUTOMATIC);
	GTK4_CONST(ce, "NEVER", GTK_POLICY_NEVER);
	GTK4_CONST(ce, "EXTERNAL", GTK_POLICY_EXTERNAL);

	ce = php_gtk4_register_enum("Gtk\\Justification");
	GTK4_CONST(ce, "LEFT", GTK_JUSTIFY_LEFT);
	GTK4_CONST(ce, "RIGHT", GTK_JUSTIFY_RIGHT);
	GTK4_CONST(ce, "CENTER", GTK_JUSTIFY_CENTER);
	GTK4_CONST(ce, "FILL", GTK_JUSTIFY_FILL);

	ce = php_gtk4_register_enum("Adw\\ColorScheme");
	GTK4_CONST(ce, "DEFAULT", ADW_COLOR_SCHEME_DEFAULT);
	GTK4_CONST(ce, "FORCE_LIGHT", ADW_COLOR_SCHEME_FORCE_LIGHT);
	GTK4_CONST(ce, "PREFER_LIGHT", ADW_COLOR_SCHEME_PREFER_LIGHT);
	GTK4_CONST(ce, "PREFER_DARK", ADW_COLOR_SCHEME_PREFER_DARK);
	GTK4_CONST(ce, "FORCE_DARK", ADW_COLOR_SCHEME_FORCE_DARK);

	ce = php_gtk4_register_enum("Adw\\ToolbarStyle");
	GTK4_CONST(ce, "FLAT", ADW_TOOLBAR_FLAT);
	GTK4_CONST(ce, "RAISED", ADW_TOOLBAR_RAISED);
	GTK4_CONST(ce, "RAISED_BORDER", ADW_TOOLBAR_RAISED_BORDER);

#if ADW_CHECK_VERSION(1, 5, 0)
	ce = php_gtk4_register_enum("Adw\\ResponseAppearance");
	GTK4_CONST(ce, "DEFAULT", ADW_RESPONSE_DEFAULT);
	GTK4_CONST(ce, "SUGGESTED", ADW_RESPONSE_SUGGESTED);
	GTK4_CONST(ce, "DESTRUCTIVE", ADW_RESPONSE_DESTRUCTIVE);
#endif

	ce = php_gtk4_register_enum("Adw\\ViewSwitcherPolicy");
	GTK4_CONST(ce, "NARROW", ADW_VIEW_SWITCHER_POLICY_NARROW);
	GTK4_CONST(ce, "WIDE", ADW_VIEW_SWITCHER_POLICY_WIDE);

	ce = php_gtk4_register_enum("Adw\\LengthUnit");
	GTK4_CONST(ce, "PX", ADW_LENGTH_UNIT_PX);
	GTK4_CONST(ce, "PT", ADW_LENGTH_UNIT_PT);
	GTK4_CONST(ce, "SP", ADW_LENGTH_UNIT_SP);

#if ADW_CHECK_VERSION(1, 5, 0)
	ce = php_gtk4_register_enum("Adw\\DialogPresentationMode");
	GTK4_CONST(ce, "AUTO", ADW_DIALOG_AUTO);
	GTK4_CONST(ce, "FLOATING", ADW_DIALOG_FLOATING);
	GTK4_CONST(ce, "BOTTOM_SHEET", ADW_DIALOG_BOTTOM_SHEET);
#endif
}
