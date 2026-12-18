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

GTK4_METHOD_GET_NULLABLE_STRING(Gtk_Picture, getAlternativeText, GtkPicture, gtk_picture_get_alternative_text)
GTK4_METHOD_SET_NULLABLE_STRING(Gtk_Picture, setResource, GtkPicture, gtk_picture_set_resource)

static const zend_function_entry gtk_picture_methods[] = {
	PHP_ME(Gtk_Picture, getAlternativeText, arginfo_gtk4_get_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Picture, setResource, arginfo_gtk4_set_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Picture, setFilename, arginfo_gtk4_set_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Picture, setCanShrink, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Picture, getCanShrink, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Picture, setContentFit, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Picture, getContentFit, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Picture, setAlternativeText, arginfo_gtk4_set_nullable_string, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

zend_class_entry *gtk_adjustment_ce;

/* Gtk\Adjustment */

GTK4_METHOD_GET_DOUBLE(Gtk_Adjustment, getValue, GtkAdjustment, gtk_adjustment_get_value)
GTK4_METHOD_SET_DOUBLE(Gtk_Adjustment, setValue, GtkAdjustment, gtk_adjustment_set_value)
GTK4_METHOD_GET_DOUBLE(Gtk_Adjustment, getLower, GtkAdjustment, gtk_adjustment_get_lower)
GTK4_METHOD_GET_DOUBLE(Gtk_Adjustment, getUpper, GtkAdjustment, gtk_adjustment_get_upper)
GTK4_METHOD_SET_DOUBLE(Gtk_Adjustment, setLower, GtkAdjustment, gtk_adjustment_set_lower)
GTK4_METHOD_SET_DOUBLE(Gtk_Adjustment, setUpper, GtkAdjustment, gtk_adjustment_set_upper)
GTK4_METHOD_SET_DOUBLE(Gtk_Adjustment, setStepIncrement, GtkAdjustment, gtk_adjustment_set_step_increment)
GTK4_METHOD_GET_DOUBLE(Gtk_Adjustment, getStepIncrement, GtkAdjustment, gtk_adjustment_get_step_increment)
GTK4_METHOD_SET_DOUBLE(Gtk_Adjustment, setPageIncrement, GtkAdjustment, gtk_adjustment_set_page_increment)
GTK4_METHOD_GET_DOUBLE(Gtk_Adjustment, getPageIncrement, GtkAdjustment, gtk_adjustment_get_page_increment)

GTK4_METHOD_GET_DOUBLE(Gtk_Adjustment, getPageSize, GtkAdjustment, gtk_adjustment_get_page_size)
GTK4_METHOD_SET_DOUBLE(Gtk_Adjustment, setPageSize, GtkAdjustment, gtk_adjustment_set_page_size)
GTK4_METHOD_GET_DOUBLE(Gtk_Adjustment, getMinimumIncrement, GtkAdjustment, gtk_adjustment_get_minimum_increment)

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gtk_adjustment_configure, 0, 6, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, lower, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, upper, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, stepIncrement, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, pageIncrement, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, pageSize, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

PHP_METHOD(Gtk_Adjustment, configure)
{
	double value, lower, upper, step, page, size;
	ZEND_PARSE_PARAMETERS_START(6, 6)
		Z_PARAM_DOUBLE(value)
		Z_PARAM_DOUBLE(lower)
		Z_PARAM_DOUBLE(upper)
		Z_PARAM_DOUBLE(step)
		Z_PARAM_DOUBLE(page)
		Z_PARAM_DOUBLE(size)
	ZEND_PARSE_PARAMETERS_END();
	if (!zend_finite(value) || !zend_finite(lower) || !zend_finite(upper) || !zend_finite(step)
		|| !zend_finite(page) || !zend_finite(size) || lower > upper || size < 0 || size > upper - lower) {
		zend_value_error("Invalid adjustment range or non-finite value");
		RETURN_THROWS();
	}
	GTK4_FETCH(GtkAdjustment, self);
	gtk_adjustment_configure(self, value, lower, upper, step, page, size);
}

static const zend_function_entry gtk_adjustment_methods[] = {
	PHP_ME(Gtk_Adjustment, getPageSize, arginfo_gtk4_get_double, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Adjustment, setPageSize, arginfo_gtk4_set_double, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Adjustment, getMinimumIncrement, arginfo_gtk4_get_double, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Adjustment, configure, arginfo_gtk_adjustment_configure, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Adjustment, getValue, arginfo_gtk4_get_double, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Adjustment, setValue, arginfo_gtk4_set_double, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Adjustment, getLower, arginfo_gtk4_get_double, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Adjustment, getUpper, arginfo_gtk4_get_double, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Adjustment, setLower, arginfo_gtk4_set_double, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Adjustment, setUpper, arginfo_gtk4_set_double, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Adjustment, setStepIncrement, arginfo_gtk4_set_double, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Adjustment, getStepIncrement, arginfo_gtk4_get_double, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Adjustment, setPageIncrement, arginfo_gtk4_set_double, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Adjustment, getPageIncrement, arginfo_gtk4_get_double, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Gtk\Scale */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gtk_scale_set_adjustment, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, value, Gtk\\Adjustment, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_gtk_scale_get_adjustment, 0, 0, Gtk\\Adjustment, 0)
ZEND_END_ARG_INFO()

GTK4_METHOD_GET_OBJECT(Gtk_Scale, getAdjustment, GtkRange, gtk_range_get_adjustment)
GTK4_METHOD_SET_OBJECT(Gtk_Scale, setAdjustment, GtkRange, gtk_range_set_adjustment, gtk_adjustment_ce, GtkAdjustment)
GTK4_METHOD_GET_DOUBLE(Gtk_Scale, getValue, GtkRange, gtk_range_get_value)
GTK4_METHOD_SET_DOUBLE(Gtk_Scale, setValue, GtkRange, gtk_range_set_value)

GTK4_METHOD_SET_BOOL(Gtk_Scale, setDrawValue, GtkScale, gtk_scale_set_draw_value)
GTK4_METHOD_GET_BOOL(Gtk_Scale, getDrawValue, GtkScale, gtk_scale_get_draw_value)
GTK4_METHOD_SET_LONG(Gtk_Scale, setDigits, GtkScale, gtk_scale_set_digits)
GTK4_METHOD_GET_LONG(Gtk_Scale, getDigits, GtkScale, gtk_scale_get_digits)

GTK4_METHOD_GET_LONG(Gtk_Scale, getValuePos, GtkScale, gtk_scale_get_value_pos)
GTK4_METHOD_SET_LONG(Gtk_Scale, setValuePos, GtkScale, gtk_scale_set_value_pos)
GTK4_METHOD_GET_BOOL(Gtk_Scale, getHasOrigin, GtkScale, gtk_scale_get_has_origin)
GTK4_METHOD_SET_BOOL(Gtk_Scale, setHasOrigin, GtkScale, gtk_scale_set_has_origin)
GTK4_METHOD_VOID(Gtk_Scale, clearMarks, GtkScale, gtk_scale_clear_marks)

static const zend_function_entry gtk_scale_methods[] = {
	PHP_ME(Gtk_Scale, getValuePos, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Scale, setValuePos, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Scale, getHasOrigin, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Scale, setHasOrigin, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Scale, clearMarks, arginfo_gtk4_void, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Scale, setDrawValue, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Scale, getDrawValue, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Scale, setDigits, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Scale, getDigits, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Scale, setAdjustment, arginfo_gtk_scale_set_adjustment, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Scale, getAdjustment, arginfo_gtk_scale_get_adjustment, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Scale, setValue, arginfo_gtk4_set_double, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Scale, getValue, arginfo_gtk4_get_double, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Gtk\ProgressBar */

GTK4_METHOD_SET_DOUBLE(Gtk_ProgressBar, setFraction, GtkProgressBar, gtk_progress_bar_set_fraction)
GTK4_METHOD_GET_DOUBLE(Gtk_ProgressBar, getFraction, GtkProgressBar, gtk_progress_bar_get_fraction)
GTK4_METHOD_SET_BOOL(Gtk_ProgressBar, setShowText, GtkProgressBar, gtk_progress_bar_set_show_text)
GTK4_METHOD_SET_NULLABLE_STRING(Gtk_ProgressBar, setText, GtkProgressBar, gtk_progress_bar_set_text)
GTK4_METHOD_VOID(Gtk_ProgressBar, pulse, GtkProgressBar, gtk_progress_bar_pulse)

GTK4_METHOD_GET_BOOL(Gtk_ProgressBar, getShowText, GtkProgressBar, gtk_progress_bar_get_show_text)
GTK4_METHOD_GET_NULLABLE_STRING(Gtk_ProgressBar, getText, GtkProgressBar, gtk_progress_bar_get_text)
GTK4_METHOD_GET_DOUBLE(Gtk_ProgressBar, getPulseStep, GtkProgressBar, gtk_progress_bar_get_pulse_step)
GTK4_METHOD_SET_DOUBLE(Gtk_ProgressBar, setPulseStep, GtkProgressBar, gtk_progress_bar_set_pulse_step)
GTK4_METHOD_GET_BOOL(Gtk_ProgressBar, getInverted, GtkProgressBar, gtk_progress_bar_get_inverted)
GTK4_METHOD_SET_BOOL(Gtk_ProgressBar, setInverted, GtkProgressBar, gtk_progress_bar_set_inverted)
GTK4_METHOD_GET_LONG(Gtk_ProgressBar, getEllipsize, GtkProgressBar, gtk_progress_bar_get_ellipsize)
GTK4_METHOD_SET_LONG(Gtk_ProgressBar, setEllipsize, GtkProgressBar, gtk_progress_bar_set_ellipsize)

static const zend_function_entry gtk_progress_bar_methods[] = {
	PHP_ME(Gtk_ProgressBar, getShowText, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_ProgressBar, getText, arginfo_gtk4_get_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_ProgressBar, getPulseStep, arginfo_gtk4_get_double, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_ProgressBar, setPulseStep, arginfo_gtk4_set_double, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_ProgressBar, getInverted, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_ProgressBar, setInverted, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_ProgressBar, getEllipsize, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_ProgressBar, setEllipsize, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_ProgressBar, setFraction, arginfo_gtk4_set_double, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_ProgressBar, getFraction, arginfo_gtk4_get_double, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_ProgressBar, setShowText, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_ProgressBar, setText, arginfo_gtk4_set_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_ProgressBar, pulse, arginfo_gtk4_void, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Gtk\SearchEntry */

GTK4_METHOD_GET_STRING(Gtk_SearchEntry, getText, GtkWidget, php_gtk4_editable_get_text)
GTK4_METHOD_SET_STRING(Gtk_SearchEntry, setText, GtkWidget, php_gtk4_editable_set_text)
GTK4_METHOD_SET_LONG(Gtk_SearchEntry, setSearchDelay, GtkSearchEntry, gtk_search_entry_set_search_delay)
GTK4_METHOD_GET_LONG(Gtk_SearchEntry, getSearchDelay, GtkSearchEntry, gtk_search_entry_get_search_delay)

GTK4_METHOD_GET_OBJECT(Gtk_SearchEntry, getKeyCaptureWidget, GtkSearchEntry, gtk_search_entry_get_key_capture_widget)
GTK4_METHOD_SET_NULLABLE_WIDGET(Gtk_SearchEntry, setKeyCaptureWidget, GtkSearchEntry, gtk_search_entry_set_key_capture_widget)
GTK4_METHOD_GET_NULLABLE_STRING(Gtk_SearchEntry, getPlaceholderText, GtkSearchEntry, gtk_search_entry_get_placeholder_text)
GTK4_METHOD_SET_NULLABLE_STRING(Gtk_SearchEntry, setPlaceholderText, GtkSearchEntry, gtk_search_entry_set_placeholder_text)

static const zend_function_entry gtk_search_entry_methods[] = {
	PHP_ME(Gtk_SearchEntry, getKeyCaptureWidget, arginfo_gtk4_get_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_SearchEntry, setKeyCaptureWidget, arginfo_gtk4_set_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_SearchEntry, getPlaceholderText, arginfo_gtk4_get_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_SearchEntry, setPlaceholderText, arginfo_gtk4_set_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_SearchEntry, getText, arginfo_gtk4_get_string, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_SearchEntry, setText, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_SearchEntry, setSearchDelay, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_SearchEntry, getSearchDelay, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Gtk\ToggleButton */

GTK4_METHOD_GET_BOOL(Gtk_ToggleButton, getActive, GtkToggleButton, gtk_toggle_button_get_active)
GTK4_METHOD_SET_BOOL(Gtk_ToggleButton, setActive, GtkToggleButton, gtk_toggle_button_set_active)

static zend_class_entry *gtk_toggle_button_ce;

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gtk_toggle_button_set_group, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, group, Gtk\\ToggleButton, 1)
ZEND_END_ARG_INFO()

GTK4_METHOD_SET_NULLABLE_OBJECT(Gtk_ToggleButton, setGroup, GtkToggleButton,
	gtk_toggle_button_set_group, gtk_toggle_button_ce, GtkToggleButton)

static const zend_function_entry gtk_toggle_button_methods[] = {
	PHP_ME(Gtk_ToggleButton, setGroup, arginfo_gtk_toggle_button_set_group, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_ToggleButton, getActive, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_ToggleButton, setActive, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

static zend_class_entry *gtk_popover_ce;

/* Gtk\Popover */

GTK4_METHOD_SET_NULLABLE_WIDGET(Gtk_Popover, setChild, GtkPopover, gtk_popover_set_child)
GTK4_METHOD_GET_OBJECT(Gtk_Popover, getChild, GtkPopover, gtk_popover_get_child)
GTK4_METHOD_VOID(Gtk_Popover, popup, GtkPopover, gtk_popover_popup)
GTK4_METHOD_VOID(Gtk_Popover, popdown, GtkPopover, gtk_popover_popdown)
GTK4_METHOD_SET_BOOL(Gtk_Popover, setAutohide, GtkPopover, gtk_popover_set_autohide)

GTK4_METHOD_GET_BOOL(Gtk_Popover, getAutohide, GtkPopover, gtk_popover_get_autohide)
GTK4_METHOD_GET_BOOL(Gtk_Popover, getCascadePopdown, GtkPopover, gtk_popover_get_cascade_popdown)
GTK4_METHOD_SET_BOOL(Gtk_Popover, setCascadePopdown, GtkPopover, gtk_popover_set_cascade_popdown)
GTK4_METHOD_GET_BOOL(Gtk_Popover, getHasArrow, GtkPopover, gtk_popover_get_has_arrow)
GTK4_METHOD_SET_BOOL(Gtk_Popover, setHasArrow, GtkPopover, gtk_popover_set_has_arrow)
GTK4_METHOD_GET_BOOL(Gtk_Popover, getMnemonicsVisible, GtkPopover, gtk_popover_get_mnemonics_visible)
GTK4_METHOD_SET_BOOL(Gtk_Popover, setMnemonicsVisible, GtkPopover, gtk_popover_set_mnemonics_visible)
GTK4_METHOD_GET_LONG(Gtk_Popover, getPosition, GtkPopover, gtk_popover_get_position)
GTK4_METHOD_SET_LONG(Gtk_Popover, setPosition, GtkPopover, gtk_popover_set_position)
GTK4_METHOD_VOID(Gtk_Popover, present, GtkPopover, gtk_popover_present)
GTK4_METHOD_SET_NULLABLE_WIDGET(Gtk_Popover, setDefaultWidget, GtkPopover, gtk_popover_set_default_widget)

static const zend_function_entry gtk_popover_methods[] = {
	PHP_ME(Gtk_Popover, getAutohide, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Popover, getCascadePopdown, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Popover, setCascadePopdown, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Popover, getHasArrow, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Popover, setHasArrow, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Popover, getMnemonicsVisible, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Popover, setMnemonicsVisible, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Popover, getPosition, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Popover, setPosition, arginfo_gtk4_set_long, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Popover, present, arginfo_gtk4_void, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Popover, setDefaultWidget, arginfo_gtk4_set_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Popover, setChild, arginfo_gtk4_set_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Popover, getChild, arginfo_gtk4_get_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Popover, popup, arginfo_gtk4_void, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Popover, popdown, arginfo_gtk4_void, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_Popover, setAutohide, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

/* Gtk\MenuButton */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_gtk_menu_button_set_popover, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, value, Gtk\\Popover, 1)
ZEND_END_ARG_INFO()

GTK4_METHOD_SET_NULLABLE_OBJECT(Gtk_MenuButton, setPopover, GtkMenuButton, gtk_menu_button_set_popover,
	gtk_popover_ce, GtkWidget)

GTK4_METHOD_SET_STRING(Gtk_MenuButton, setIconName, GtkMenuButton, gtk_menu_button_set_icon_name)
GTK4_METHOD_SET_STRING(Gtk_MenuButton, setLabel, GtkMenuButton, gtk_menu_button_set_label)
GTK4_METHOD_VOID(Gtk_MenuButton, popup, GtkMenuButton, gtk_menu_button_popup)
GTK4_METHOD_VOID(Gtk_MenuButton, popdown, GtkMenuButton, gtk_menu_button_popdown)

GTK4_METHOD_GET_BOOL(Gtk_MenuButton, getActive, GtkMenuButton, gtk_menu_button_get_active)
GTK4_METHOD_SET_BOOL(Gtk_MenuButton, setActive, GtkMenuButton, gtk_menu_button_set_active)
GTK4_METHOD_GET_BOOL(Gtk_MenuButton, getAlwaysShowArrow, GtkMenuButton, gtk_menu_button_get_always_show_arrow)
GTK4_METHOD_SET_BOOL(Gtk_MenuButton, setAlwaysShowArrow, GtkMenuButton, gtk_menu_button_set_always_show_arrow)
GTK4_METHOD_GET_OBJECT(Gtk_MenuButton, getChild, GtkMenuButton, gtk_menu_button_get_child)
GTK4_METHOD_SET_NULLABLE_WIDGET(Gtk_MenuButton, setChild, GtkMenuButton, gtk_menu_button_set_child)
GTK4_METHOD_GET_LONG(Gtk_MenuButton, getDirection, GtkMenuButton, gtk_menu_button_get_direction)
GTK4_METHOD_GET_BOOL(Gtk_MenuButton, getHasFrame, GtkMenuButton, gtk_menu_button_get_has_frame)
GTK4_METHOD_SET_BOOL(Gtk_MenuButton, setHasFrame, GtkMenuButton, gtk_menu_button_set_has_frame)
GTK4_METHOD_GET_NULLABLE_STRING(Gtk_MenuButton, getIconName, GtkMenuButton, gtk_menu_button_get_icon_name)
GTK4_METHOD_GET_NULLABLE_STRING(Gtk_MenuButton, getLabel, GtkMenuButton, gtk_menu_button_get_label)
GTK4_METHOD_GET_BOOL(Gtk_MenuButton, getPrimary, GtkMenuButton, gtk_menu_button_get_primary)
GTK4_METHOD_SET_BOOL(Gtk_MenuButton, setPrimary, GtkMenuButton, gtk_menu_button_set_primary)
GTK4_METHOD_GET_BOOL(Gtk_MenuButton, getUseUnderline, GtkMenuButton, gtk_menu_button_get_use_underline)
GTK4_METHOD_SET_BOOL(Gtk_MenuButton, setUseUnderline, GtkMenuButton, gtk_menu_button_set_use_underline)

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_gtk_menu_button_get_popover, 0, 0, Gtk\\Popover, 1)
ZEND_END_ARG_INFO()

GTK4_METHOD_GET_OBJECT(Gtk_MenuButton, getPopover, GtkMenuButton, gtk_menu_button_get_popover)

static const zend_function_entry gtk_menu_button_methods[] = {
	PHP_ME(Gtk_MenuButton, getPopover, arginfo_gtk_menu_button_get_popover, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_MenuButton, getActive, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_MenuButton, setActive, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_MenuButton, getAlwaysShowArrow, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_MenuButton, setAlwaysShowArrow, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_MenuButton, getChild, arginfo_gtk4_get_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_MenuButton, setChild, arginfo_gtk4_set_nullable_widget, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_MenuButton, getDirection, arginfo_gtk4_get_long, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_MenuButton, getHasFrame, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_MenuButton, setHasFrame, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_MenuButton, getIconName, arginfo_gtk4_get_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_MenuButton, getLabel, arginfo_gtk4_get_nullable_string, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_MenuButton, getPrimary, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_MenuButton, setPrimary, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_MenuButton, getUseUnderline, arginfo_gtk4_get_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_MenuButton, setUseUnderline, arginfo_gtk4_set_bool, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_MenuButton, setIconName, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_MenuButton, setLabel, arginfo_gtk4_set_string, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_MenuButton, popup, arginfo_gtk4_void, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_MenuButton, popdown, arginfo_gtk4_void, ZEND_ACC_PUBLIC)
	PHP_ME(Gtk_MenuButton, setPopover, arginfo_gtk_menu_button_set_popover, ZEND_ACC_PUBLIC)
	PHP_FE_END
};

void php_gtk4_controls_minit(void)
{
	zend_class_entry *button_ce = php_gtk4_register_class("Gtk\\Button", gtk4_widget_ce, GTK_TYPE_BUTTON, gtk_button_methods);
	php_gtk4_register_class("Gtk\\Label", gtk4_widget_ce, GTK_TYPE_LABEL, gtk_label_methods);
	php_gtk4_register_class("Gtk\\Entry", gtk4_widget_ce, GTK_TYPE_ENTRY, gtk_entry_methods);
	php_gtk4_register_class("Gtk\\Switch", gtk4_widget_ce, GTK_TYPE_SWITCH, gtk_switch_methods);
	php_gtk4_register_class("Gtk\\CheckButton", gtk4_widget_ce,
		GTK_TYPE_CHECK_BUTTON, gtk_check_button_methods);
	php_gtk4_register_class("Gtk\\Image", gtk4_widget_ce, GTK_TYPE_IMAGE, gtk_image_methods);
	php_gtk4_register_class("Gtk\\Picture", gtk4_widget_ce,
		GTK_TYPE_PICTURE, gtk_picture_methods);
	gtk_adjustment_ce = php_gtk4_register_class("Gtk\\Adjustment", gtk4_object_ce,
		GTK_TYPE_ADJUSTMENT, gtk_adjustment_methods);
	php_gtk4_register_class("Gtk\\Scale", gtk4_widget_ce,
		GTK_TYPE_SCALE, gtk_scale_methods);
	php_gtk4_register_class("Gtk\\ProgressBar", gtk4_widget_ce,
		GTK_TYPE_PROGRESS_BAR, gtk_progress_bar_methods);
	php_gtk4_register_class("Gtk\\SearchEntry", gtk4_widget_ce,
		GTK_TYPE_SEARCH_ENTRY, gtk_search_entry_methods);
	gtk_toggle_button_ce = php_gtk4_register_class("Gtk\\ToggleButton", button_ce,
		GTK_TYPE_TOGGLE_BUTTON, gtk_toggle_button_methods);
	gtk_popover_ce = php_gtk4_register_class("Gtk\\Popover", gtk4_widget_ce,
		GTK_TYPE_POPOVER, gtk_popover_methods);
	php_gtk4_register_class("Gtk\\MenuButton", gtk4_widget_ce,
		GTK_TYPE_MENU_BUTTON, gtk_menu_button_methods);
}
