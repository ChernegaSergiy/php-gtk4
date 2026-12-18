/*
 * php-gtk4: GTK 4 and libadwaita bindings for PHP
 *
 * Copyright (c) 2026 Serhii Cherneha
 * Licensed under the CSSM-ULv2. See LICENSE for details.
 *
 * Basic controls: Gtk\Button, Gtk\Label, Gtk\Entry, Gtk\Switch,
 * Gtk\CheckButton and Gtk\Image.
 */

#include "../php_gtk4.h"
#include "arginfo.h"

/*
 * Constructor taking one optional string that becomes the named property,
 * such as new Gtk\Label('Hello'). Without it the property keeps its default,
 * so a button does not get an empty label child.
 */
#define GTK4_STRING_CONSTRUCTOR(cls, property) \
	PHP_METHOD(cls, __construct) \
	{ \
		zend_string *value = NULL; \
		ZEND_PARSE_PARAMETERS_START(0, 1) \
			Z_PARAM_OPTIONAL \
			Z_PARAM_STR_OR_NULL(value) \
		ZEND_PARSE_PARAMETERS_END(); \
		if (value) { \
			php_gtk4_construct(ZEND_THIS, property, ZSTR_VAL(value), NULL); \
		} else { \
			php_gtk4_construct(ZEND_THIS, NULL); \
		} \
	}

/* GtkEditable is an interface, so these adapt it to the instance types. */
const char *php_gtk4_editable_get_text(GtkWidget *widget)
{
	return gtk_editable_get_text(GTK_EDITABLE(widget));
}

void php_gtk4_editable_set_text(GtkWidget *widget, const char *text)
{
	gtk_editable_set_text(GTK_EDITABLE(widget), text);
}

/* Gtk\Button */

GTK4_STRING_CONSTRUCTOR(Gtk_Button, "label")
GTK4_METHOD_SET_STRING(Gtk_Button, setLabel, GtkButton, gtk_button_set_label)
GTK4_METHOD_GET_NULLABLE_STRING(Gtk_Button, getLabel, GtkButton, gtk_button_get_label)
GTK4_METHOD_SET_STRING(Gtk_Button, setIconName, GtkButton, gtk_button_set_icon_name)
GTK4_METHOD_SET_NULLABLE_WIDGET(Gtk_Button, setChild, GtkButton, gtk_button_set_child)
GTK4_METHOD_SET_BOOL(Gtk_Button, setHasFrame, GtkButton, gtk_button_set_has_frame)

ZEND_BEGIN_ARG_INFO_EX(arginfo_gtk_button___construct, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, label, IS_STRING, 1, "null")
ZEND_END_ARG_INFO()

static const zend_function_entry gtk_button_methods[] = {
	PHP_ME(Gtk_Button, __construct, arginfo_gtk_button___construct, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Button, setLabel, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Button, getLabel, arginfo_gtk4_get_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Button, setIconName, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Button, setChild, arginfo_gtk4_set_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Button, setHasFrame, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Gtk\Label */

GTK4_STRING_CONSTRUCTOR(Gtk_Label, "label")
GTK4_METHOD_SET_STRING(Gtk_Label, setText, GtkLabel, gtk_label_set_text)
GTK4_METHOD_GET_STRING(Gtk_Label, getText, GtkLabel, gtk_label_get_text)
GTK4_METHOD_SET_STRING(Gtk_Label, setMarkup, GtkLabel, gtk_label_set_markup)
GTK4_METHOD_SET_BOOL(Gtk_Label, setWrap, GtkLabel, gtk_label_set_wrap)
GTK4_METHOD_SET_BOOL(Gtk_Label, setSelectable, GtkLabel, gtk_label_set_selectable)
GTK4_METHOD_SET_DOUBLE(Gtk_Label, setXalign, GtkLabel, gtk_label_set_xalign)
GTK4_METHOD_SET_LONG(Gtk_Label, setJustify, GtkLabel, gtk_label_set_justify)

ZEND_BEGIN_ARG_INFO_EX(arginfo_gtk_label___construct, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, text, IS_STRING, 1, "null")
ZEND_END_ARG_INFO()

static const zend_function_entry gtk_label_methods[] = {
	PHP_ME(Gtk_Label, __construct, arginfo_gtk_label___construct, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Label, setText, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Label, getText, arginfo_gtk4_get_string, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Label, setMarkup, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Label, setWrap, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Label, setSelectable, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Label, setXalign, arginfo_gtk4_set_double, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Label, setJustify, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Gtk\Entry */

GTK4_METHOD_GET_STRING(Gtk_Entry, getText, GtkWidget, php_gtk4_editable_get_text)
GTK4_METHOD_SET_STRING(Gtk_Entry, setText, GtkWidget, php_gtk4_editable_set_text)
GTK4_METHOD_SET_NULLABLE_STRING(Gtk_Entry, setPlaceholderText, GtkEntry, gtk_entry_set_placeholder_text)
GTK4_METHOD_SET_BOOL(Gtk_Entry, setVisibility, GtkEntry, gtk_entry_set_visibility)

static const zend_function_entry gtk_entry_methods[] = {
	PHP_ME(Gtk_Entry, getText, arginfo_gtk4_get_string, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Entry, setText, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Entry, setPlaceholderText, arginfo_gtk4_set_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Entry, setVisibility, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Gtk\Switch */

GTK4_METHOD_SET_BOOL(Gtk_Switch, setActive, GtkSwitch, gtk_switch_set_active)
GTK4_METHOD_GET_BOOL(Gtk_Switch, getActive, GtkSwitch, gtk_switch_get_active)

static const zend_function_entry gtk_switch_methods[] = {
	PHP_ME(Gtk_Switch, setActive, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Switch, getActive, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Gtk\CheckButton */

GTK4_STRING_CONSTRUCTOR(Gtk_CheckButton, "label")
GTK4_METHOD_SET_BOOL(Gtk_CheckButton, setActive, GtkCheckButton, gtk_check_button_set_active)
GTK4_METHOD_GET_BOOL(Gtk_CheckButton, getActive, GtkCheckButton, gtk_check_button_get_active)
GTK4_METHOD_SET_NULLABLE_STRING(Gtk_CheckButton, setLabel, GtkCheckButton, gtk_check_button_set_label)

static const zend_function_entry gtk_check_button_methods[] = {
	PHP_ME(Gtk_CheckButton, __construct, arginfo_gtk_button___construct, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_CheckButton, setActive, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_CheckButton, getActive, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_CheckButton, setLabel, arginfo_gtk4_set_nullable_string, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Gtk\Image */

GTK4_STRING_CONSTRUCTOR(Gtk_Image, "icon-name")
GTK4_METHOD_SET_STRING(Gtk_Image, setFromIconName, GtkImage, gtk_image_set_from_icon_name)
GTK4_METHOD_SET_LONG(Gtk_Image, setPixelSize, GtkImage, gtk_image_set_pixel_size)

ZEND_BEGIN_ARG_INFO_EX(arginfo_gtk_image___construct, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, iconName, IS_STRING, 1, "null")
ZEND_END_ARG_INFO()

static const zend_function_entry gtk_image_methods[] = {
	PHP_ME(Gtk_Image, __construct, arginfo_gtk_image___construct, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Image, setFromIconName, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Image, setPixelSize, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Gtk\Picture */

GTK4_METHOD_SET_NULLABLE_STRING(Gtk_Picture, setFilename, GtkPicture, gtk_picture_set_filename)
GTK4_METHOD_SET_BOOL(Gtk_Picture, setCanShrink, GtkPicture, gtk_picture_set_can_shrink)
GTK4_METHOD_GET_BOOL(Gtk_Picture, getCanShrink, GtkPicture, gtk_picture_get_can_shrink)
GTK4_METHOD_SET_LONG(Gtk_Picture, setContentFit, GtkPicture, gtk_picture_set_content_fit)
GTK4_METHOD_GET_LONG(Gtk_Picture, getContentFit, GtkPicture, gtk_picture_get_content_fit)
GTK4_METHOD_SET_NULLABLE_STRING(Gtk_Picture, setAlternativeText, GtkPicture, gtk_picture_set_alternative_text)

static const zend_function_entry gtk_picture_methods[] = {
	PHP_ME(Gtk_Picture, setFilename, arginfo_gtk4_set_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Picture, setCanShrink, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Picture, getCanShrink, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Picture, setContentFit, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Picture, getContentFit, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Picture, setAlternativeText, arginfo_gtk4_set_nullable_string, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

void php_gtk4_controls_minit(void)
{
	php_gtk4_register_class("Gtk\\Button", gtk4_widget_ce, GTK_TYPE_BUTTON, gtk_button_methods);
	php_gtk4_register_class("Gtk\\Label", gtk4_widget_ce, GTK_TYPE_LABEL, gtk_label_methods);
	php_gtk4_register_class("Gtk\\Entry", gtk4_widget_ce, GTK_TYPE_ENTRY, gtk_entry_methods);
	php_gtk4_register_class("Gtk\\Switch", gtk4_widget_ce, GTK_TYPE_SWITCH, gtk_switch_methods);
	php_gtk4_register_class("Gtk\\CheckButton", gtk4_widget_ce,
		GTK_TYPE_CHECK_BUTTON, gtk_check_button_methods);
	php_gtk4_register_class("Gtk\\Image", gtk4_widget_ce, GTK_TYPE_IMAGE, gtk_image_methods);
	php_gtk4_register_class("Gtk\\Picture", gtk4_widget_ce,
		GTK_TYPE_PICTURE, gtk_picture_methods);
}
