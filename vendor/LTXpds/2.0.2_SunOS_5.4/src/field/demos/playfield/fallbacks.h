/******************************************************************************
*
* Copyright (c) 2000, KL GROUP INC.  All Rights Reserved.
* http://www.klgroup.com
*
* This file is provided for demonstration and educational uses only.
* Permission to use, copy, modify and distribute this file for
* any purpose and without fee is hereby granted, provided that the
* above copyright notice and this permission notice appear in all
* copies, and that the name of KL Group not be used in advertising
* or publicity pertaining to this material without the specific,
* prior written permission of an authorized representative of
* KL Group.
*
* KL GROUP MAKES NO REPRESENTATIONS OR WARRANTIES ABOUT THE SUITABILITY
* OF THE SOFTWARE, EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED
* TO THE IMPLIED WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR
* PURPOSE, OR NON-INFRINGEMENT. KL GROUP SHALL NOT BE LIABLE FOR ANY
* DAMAGES SUFFERED BY USERS AS A RESULT OF USING, MODIFYING OR
* DISTRIBUTING THIS SOFTWARE OR ITS DERIVATIVES.
*
******************************************************************************/
#define _FALLBACKS_H

#if defined(NDEBUG) && defined(_MAIN_C)
static char sccsid_h[] = "@(#)fallbacks.h	2.11 00/05/19 KL Group Inc.";
#endif

static char *fallback_resources[] = {
	"PlayField.title: Play Field Demo",
	"PlayField.allowShellResize: False",
    "PlayField.*.*background:                             #95AECC",
    "PlayField.*.menubar.*background:                     #DBAFA7",
    "PlayField.*.rowColList.*background:                  #DBAFA7",
    "PlayField.*.rowColList.*.toggle_int.labelString:     Integer",
    "PlayField.*.rowColList.*.toggle_string.labelString:  String",
    "PlayField.*.rowColList.*.toggle_float.labelString:   Float",
    "PlayField.*.rowColList.*.toggle_currency.labelString:Currency",
    "PlayField.*.rowColList.*.toggle_date.labelString:    Date",

    "PlayField.*.int_common_res_box_frame.bottomShadowColor:     NavyBlue",
    "PlayField.*.int_common_res_box_frame.topShadowColor:        NavyBlue",
    "PlayField.*.int_specific_res_box_frame.bottomShadowColor:     NavyBlue",
    "PlayField.*.int_specific_res_box_frame.topShadowColor:        NavyBlue",
    "PlayField.*.int_callbacks_box_frame.bottomShadowColor:        NavyBlue",
    "PlayField.*.int_callbacks_box_frame.topShadowColor:        NavyBlue",
    "PlayField.*.int_callback_info_frame.bottomShadowColor:        NavyBlue",
    "PlayField.*.int_callback_info_frame.topShadowColor:        NavyBlue",

    "PlayField.*.string_common_res_box_frame.bottomShadowColor:     NavyBlue",
    "PlayField.*.string_common_res_box_frame.topShadowColor:        NavyBlue",
    "PlayField.*.string_specific_res_box_frame.bottomShadowColor:     NavyBlue",
    "PlayField.*.string_specific_res_box_frame.topShadowColor:        NavyBlue",
    "PlayField.*.string_callbacks_box_frame.bottomShadowColor:        NavyBlue",
    "PlayField.*.string_callbacks_box_frame.topShadowColor:        NavyBlue",
    "PlayField.*.string_callback_info_frame.bottomShadowColor:        NavyBlue",
    "PlayField.*.string_callback_info_frame.topShadowColor:        NavyBlue",

    "PlayField.*.float_common_res_box_frame.bottomShadowColor:     NavyBlue",
    "PlayField.*.float_common_res_box_frame.topShadowColor:        NavyBlue",
    "PlayField.*.float_specific_res_box_frame.bottomShadowColor:     NavyBlue",
    "PlayField.*.float_specific_res_box_frame.topShadowColor:        NavyBlue",
    "PlayField.*.float_callbacks_box_frame.bottomShadowColor:        NavyBlue",
    "PlayField.*.float_callbacks_box_frame.topShadowColor:        NavyBlue",
    "PlayField.*.float_callback_info_frame.bottomShadowColor:        NavyBlue",
    "PlayField.*.float_callback_info_frame.topShadowColor:        NavyBlue",

    "PlayField.*.currency_common_res_box_frame.bottomShadowColor:     NavyBlue",
    "PlayField.*.currency_common_res_box_frame.topShadowColor:        NavyBlue",
    "PlayField.*.currency_specific_res_box_frame.bottomShadowColor:   NavyBlue",
    "PlayField.*.currency_specific_res_box_frame.topShadowColor:      NavyBlue",
    "PlayField.*.currency_callbacks_box_frame.bottomShadowColor:      NavyBlue",
    "PlayField.*.currency_callbacks_box_frame.topShadowColor:        NavyBlue",
    "PlayField.*.currency_callback_info_frame.bottomShadowColor:     NavyBlue",
    "PlayField.*.currency_callback_info_frame.topShadowColor:        NavyBlue",

    "PlayField.*.date_common_res_box_frame.bottomShadowColor:     NavyBlue",
    "PlayField.*.date_common_res_box_frame.topShadowColor:        NavyBlue",
    "PlayField.*.date_specific_res_box_frame.bottomShadowColor:     NavyBlue",
    "PlayField.*.date_specific_res_box_frame.topShadowColor:        NavyBlue",
    "PlayField.*.date_callbacks_box_frame.bottomShadowColor:      NavyBlue",
    "PlayField.*.date_callbacks_box_frame.topShadowColor:        NavyBlue",
    "PlayField.*.date_callback_info_frame.bottomShadowColor:     NavyBlue",
    "PlayField.*.date_callback_info_frame.topShadowColor:        NavyBlue",

    /* Integer Page settings */
    "PlayField.*.int_label_widget_form.labelString:    Integer Widget:",
	/* Colour Box */
    "PlayField.*.int_colour_bg_label.labelString:      Background:",
    "PlayField.*.int_colour_fg_label.labelString:      Foreground:",
    "PlayField.*.int_colour_err_bg_label.labelString:  Error Background:",
    "PlayField.*.int_colour_err_fg_label.labelString:  Error Foreground:",
	/* Validation Box */
    "PlayField.*.int_validation_min_label.labelString: Min. Value:",
    "PlayField.*.int_validation_max_label.labelString: Max. Value:",
    "PlayField.*.int_validation_def_label.labelString: Default Value:",
    "PlayField.*.int_validation_allow_null_field.labelString: Allow Null",
	/*Values Box*/
	"PlayField.*.int_values_value_label.labelString: Value:",
	"PlayField.*.int_internal_value_label.labelString: Internal Value:",
	"PlayField.*.int_default_value_label.labelString : Default Value:",	

    /* Formats Box */
    "PlayField.*.int_format_edit_label.labelString:    Edit Format:",
    "PlayField.*.int_format_display_label.labelString: Display Format:",
	/* Toggle */
    "PlayField.*.int_enter.labelString: Enter",
    "PlayField.*.int_exit.labelString: Exit",
    "PlayField.*.int_validate.labelString: Validate",
    "PlayField.*.int_error.labelString: Error",
    "PlayField.*.int_complete.labelString: Complete",
    "PlayField.*.int_convert.labelString: Convert",

    "PlayField.*.int_callback_toggle_btn.labelString: Verbose Output",
	
    /* String Page settings */
    "PlayField.*.string_label_widget_form.labelString:    String Widget:",
	/* Colour Box */
    "PlayField.*.string_colour_bg_label.labelString:      Background:",
    "PlayField.*.string_colour_fg_label.labelString:      Foreground:",
    "PlayField.*.string_colour_err_bg_label.labelString:  Error Background:",
    "PlayField.*.string_colour_err_fg_label.labelString:  Error Foreground:",
	/* Validation Box */
    "PlayField.*.string_validation_min_label.labelString: Min. Value:",
    "PlayField.*.string_validation_max_label.labelString: Max. Value:",
    "PlayField.*.string_validation_def_label.labelString: Default Value:",
    "PlayField.*.string_validation_allow_null_field.labelString: Allow Null",
	/*Values Box*/
	"PlayField.*.string_values_value_label.labelString: Value:",
	"PlayField.*.string_internal_value_label.labelString: Internal Value:",
	"PlayField.*.string_default_value_label.labelString : Default Value:",	
    /* Specific Widgets */
	/* Format */
    "PlayField.*.string_format_fld_mask_label.labelString: Mask:",
    "PlayField.*.string_format_fld_match_mask_label.labelString: Match Mask:",
	/* Validity Box */
    "PlayField.*.string_validity_valid_label.labelString: Valid Chars:",
    "PlayField.*.string_validity_invalid_label.labelString: Invalid Chars:",
    "PlayField.*.string_validity_maxlen_label.labelString: Max. Length:",
	/* Toggle */
    "PlayField.*.string_enter.labelString: Enter",
    "PlayField.*.string_exit.labelString: Exit",
    "PlayField.*.string_validate.labelString: Validate",
    "PlayField.*.string_error.labelString: Error",
    "PlayField.*.string_complete.labelString: Complete",
    "PlayField.*.string_convert.labelString: Convert",

    "PlayField.*.string_callback_toggle_btn.labelString: Verbose Output",

    /* Float Page settings */
    "PlayField.*.float_label_widget_form.labelString:    Float Widget:",
	/* Colour Box */
    "PlayField.*.float_colour_bg_label.labelString:      Background:",
    "PlayField.*.float_colour_fg_label.labelString:      Foreground:",
    "PlayField.*.float_colour_err_bg_label.labelString:  Error Background:",
    "PlayField.*.float_colour_err_fg_label.labelString:  Error Foreground:",
	/* Validation Box */
    "PlayField.*.float_validation_min_label.labelString: Min. Value:",
    "PlayField.*.float_validation_max_label.labelString: Max. Value:",
    "PlayField.*.float_validation_def_label.labelString: Default Value:",
    "PlayField.*.float_validation_allow_null_field.labelString: Allow Null",
	/*Values Box*/
	"PlayField.*.float_values_value_label.labelString: Value:",
	"PlayField.*.float_internal_value_label.labelString: Internal Value:",
	"PlayField.*.float_default_value_label.labelString : Default Value:",	
	/*Specific Widgets*/
	/* Format */
    "PlayField.*.float_format_edit_label.labelString:   Edit Format:",
    "PlayField.*.float_format_display_label.labelString:   Display Format:",
    "PlayField.*.float_format_num_decimal_places_label.labelString:   Number of Decimal Places:",
    "PlayField.*.float_format_leading_zero_field.labelString:   Leading Zero",

	/* Toggle */
    "PlayField.*.float_enter.labelString: Enter",
    "PlayField.*.float_exit.labelString: Exit",
    "PlayField.*.float_validate.labelString: Validate",
    "PlayField.*.float_error.labelString: Error",
    "PlayField.*.float_complete.labelString: Complete",
    "PlayField.*.float_convert.labelString: Convert",

    "PlayField.*.float_callback_toggle_btn.labelString: Verbose Output",

    /* Currency Page settings */
    "PlayField.*.currency_label_widget_form.labelString:    Currency Widget:",
	/* Colour Box */
    "PlayField.*.currency_colour_bg_label.labelString:      Background:",
    "PlayField.*.currency_colour_fg_label.labelString:      Foreground:",
    "PlayField.*.currency_colour_err_bg_label.labelString:  Error Background:",
    "PlayField.*.currency_colour_err_fg_label.labelString:  Error Foreground:",
	/* Validation Box */
    "PlayField.*.currency_validation_min_label.labelString: Min. Value:",
    "PlayField.*.currency_validation_max_label.labelString: Max. Value:",
    "PlayField.*.currency_validation_def_label.labelString: Default Value:",
    "PlayField.*.currency_validation_allow_null_field.labelString: Allow Null",

	/*Values Box*/
	"PlayField.*.currency_values_value_label.labelString: Value:",
	"PlayField.*.currency_internal_value_label.labelString: Internal Value:",
	"PlayField.*.currency_default_value_label.labelString : Default Value:",	
	/* Toggle */
    "PlayField.*.currency_enter.labelString: Enter",
    "PlayField.*.currency_exit.labelString: Exit",
    "PlayField.*.currency_validate.labelString: Validate",
    "PlayField.*.currency_error.labelString: Error",
    "PlayField.*.currency_complete.labelString: Complete",
    "PlayField.*.currency_convert.labelString: Convert",

    "PlayField.*.currency_callback_toggle_btn.labelString: Verbose Output",

    /* Specific Widgets */
	/* Format */
    "PlayField.*.currency_format_edit_label.labelString:   Edit Format:",
    "PlayField.*.currency_format_display_label.labelString:   Display Format:",
    "PlayField.*.currency_format_num_decimal_places_label.labelString:   Number of Decimal Places:",
    "PlayField.*.currency_format_leading_zero_field.labelString:   Leading Zero",
	


    /* Date Page settings */
    "PlayField.*.date_label_widget_form.labelString:    Date Widget:",
	/* Colour Box */
    "PlayField.*.date_colour_bg_label.labelString:      Background:",
    "PlayField.*.date_colour_fg_label.labelString:      Foreground:",
    "PlayField.*.date_colour_err_bg_label.labelString:  Error Background:",
    "PlayField.*.date_colour_err_fg_label.labelString:  Error Foreground:",
	/* Validation Box */
    "PlayField.*.date_validation_min_label.labelString: Min. Date:",
    "PlayField.*.date_validation_max_label.labelString: Max. Date:",
    "PlayField.*.date_validation_def_label.labelString: Default Date:",
    "PlayField.*.date_validation_allow_null_field.labelString: Allow Null",
	/*Values Box*/
	"PlayField.*.date_values_value_label.labelString: Value:",
	"PlayField.*.date_internal_value_label.labelString: Internal Value:",
	"PlayField.*.date_default_value_label.labelString : Default Value:",	
    /* Specific Widgets */
	/* Format */
    "PlayField.*.date_display_format_string_label.labelString:   Display Format:",
    "PlayField.*.date_enter_format_list_label.labelString:   Enter Format:",
    "PlayField.*.date_remove_button.labelString:   Remove",
    "PlayField.*.date_millenium_threshold_label.labelString:   Millenium Threshold:",

    "PlayField.*.button_up.labelString:   Up",
    "PlayField.*.button_down.labelString: Down",
	/* Toggle */
    "PlayField.*.date_enter.labelString: Enter",
    "PlayField.*.date_exit.labelString: Exit",
    "PlayField.*.date_validate.labelString: Validate",
    "PlayField.*.date_error.labelString: Error",
    "PlayField.*.date_complete.labelString: Complete",
    "PlayField.*.date_convert.labelString: Convert",

    "PlayField.*.date_callback_toggle_btn.labelString: Verbose Output",


	NULL
};

