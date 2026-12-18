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

	ce = php_gtk4_register_enum("Gtk\\ContentFit");
	GTK4_CONST(ce, "FILL", GTK_CONTENT_FIT_FILL);
	GTK4_CONST(ce, "CONTAIN", GTK_CONTENT_FIT_CONTAIN);
	GTK4_CONST(ce, "COVER", GTK_CONTENT_FIT_COVER);
	GTK4_CONST(ce, "SCALE_DOWN", GTK_CONTENT_FIT_SCALE_DOWN);

	ce = php_gtk4_register_enum("Gtk\\PackType");
	GTK4_CONST(ce, "START", GTK_PACK_START);
	GTK4_CONST(ce, "END", GTK_PACK_END);

	ce = php_gtk4_register_enum("Gtk\\SpinButtonUpdatePolicy");
	GTK4_CONST(ce, "ALWAYS", GTK_UPDATE_ALWAYS);
	GTK4_CONST(ce, "IF_VALID", GTK_UPDATE_IF_VALID);

	ce = php_gtk4_register_enum("Gtk\\BaselinePosition");
	GTK4_CONST(ce, "TOP", GTK_BASELINE_POSITION_TOP);
	GTK4_CONST(ce, "CENTER", GTK_BASELINE_POSITION_CENTER);
	GTK4_CONST(ce, "BOTTOM", GTK_BASELINE_POSITION_BOTTOM);

	ce = php_gtk4_register_enum("Gtk\\PositionType");
	GTK4_CONST(ce, "LEFT", GTK_POS_LEFT);
	GTK4_CONST(ce, "RIGHT", GTK_POS_RIGHT);
	GTK4_CONST(ce, "TOP", GTK_POS_TOP);
	GTK4_CONST(ce, "BOTTOM", GTK_POS_BOTTOM);

	ce = php_gtk4_register_enum("Gtk\\ArrowType");
	GTK4_CONST(ce, "UP", GTK_ARROW_UP);
	GTK4_CONST(ce, "DOWN", GTK_ARROW_DOWN);
	GTK4_CONST(ce, "LEFT", GTK_ARROW_LEFT);
	GTK4_CONST(ce, "RIGHT", GTK_ARROW_RIGHT);
	GTK4_CONST(ce, "NONE", GTK_ARROW_NONE);

	ce = php_gtk4_register_enum("Gtk\\License");
	GTK4_CONST(ce, "UNKNOWN", GTK_LICENSE_UNKNOWN);
	GTK4_CONST(ce, "CUSTOM", GTK_LICENSE_CUSTOM);
	GTK4_CONST(ce, "GPL_2_0", GTK_LICENSE_GPL_2_0);
	GTK4_CONST(ce, "GPL_3_0", GTK_LICENSE_GPL_3_0);
	GTK4_CONST(ce, "LGPL_2_1", GTK_LICENSE_LGPL_2_1);
	GTK4_CONST(ce, "LGPL_3_0", GTK_LICENSE_LGPL_3_0);
	GTK4_CONST(ce, "BSD", GTK_LICENSE_BSD);
	GTK4_CONST(ce, "MIT_X11", GTK_LICENSE_MIT_X11);
	GTK4_CONST(ce, "ARTISTIC", GTK_LICENSE_ARTISTIC);
	GTK4_CONST(ce, "GPL_2_0_ONLY", GTK_LICENSE_GPL_2_0_ONLY);
	GTK4_CONST(ce, "GPL_3_0_ONLY", GTK_LICENSE_GPL_3_0_ONLY);
	GTK4_CONST(ce, "LGPL_2_1_ONLY", GTK_LICENSE_LGPL_2_1_ONLY);
	GTK4_CONST(ce, "LGPL_3_0_ONLY", GTK_LICENSE_LGPL_3_0_ONLY);
	GTK4_CONST(ce, "AGPL_3_0", GTK_LICENSE_AGPL_3_0);
	GTK4_CONST(ce, "AGPL_3_0_ONLY", GTK_LICENSE_AGPL_3_0_ONLY);
	GTK4_CONST(ce, "BSD_3", GTK_LICENSE_BSD_3);
	GTK4_CONST(ce, "APACHE_2_0", GTK_LICENSE_APACHE_2_0);
	GTK4_CONST(ce, "MPL_2_0", GTK_LICENSE_MPL_2_0);
	GTK4_CONST(ce, "ZERO_BSD", GTK_LICENSE_0BSD);

	ce = php_gtk4_register_enum("Pango\\EllipsizeMode");
	GTK4_CONST(ce, "NONE", PANGO_ELLIPSIZE_NONE);
	GTK4_CONST(ce, "START", PANGO_ELLIPSIZE_START);
	GTK4_CONST(ce, "MIDDLE", PANGO_ELLIPSIZE_MIDDLE);
	GTK4_CONST(ce, "END", PANGO_ELLIPSIZE_END);
}
