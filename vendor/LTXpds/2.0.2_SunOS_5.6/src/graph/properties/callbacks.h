/******************************************************************************
*
* Copyright (c) 2000, KL GROUP INC.  All Rights Reserved.
* http://www.klgroup.com
*
* This software is the confidential and proprietary information of KL
* Group, Inc. ("Confidential Information").  You shall not disclose such
* Confidential Information and shall use it only in accordance with the
* terms of the license agreement you entered into with KL Group.
*
* KL GROUP MAKES NO REPRESENTATIONS OR WARRANTIES ABOUT THE SUITABILITY
* OF THE SOFTWARE, EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED
* TO THE IMPLIED WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR
* PURPOSE, OR NON-INFRINGEMENT. KL GROUP SHALL NOT BE LIABLE FOR ANY
* DAMAGES SUFFERED BY LICENSEE AS A RESULT OF USING, MODIFYING OR
* DISTRIBUTING THIS SOFTWARE OR ITS DERIVATIVES.
*
******************************************************************************/

#ifndef __XRT_PP_CALLBACKS_H
#define __XRT_PP_CALLBACKS_H

#if defined(XRT_PP_CALLBACKS) && defined(NDEBUG)
static char	sccsid_h[] = "@(#)callbacks.h	4.4	00/05/02		KL Group Inc.";
#endif

#ifndef _NO_PROTO
extern void				xrt_pp_assign_property(XrtInventory *, XrtProperty);
extern XrtInventory *	xrt_pp_get_inventory(Widget, char *);
extern XrtTextHandle	xrt_pp_get_text_handle(Widget, int);

extern void	xrt_pp_font_selection_cb(Widget, XtPointer,
									 XmPushButtonCallbackStruct *cs);
extern void	xrt_pp_derived_coord_value_cb(Widget, XtPointer,
										  XrtFldExitCallbackStruct *);
extern void	xrt_pp_derived_coord_use_default_cb(Widget, XtPointer,
												XrtGearStateChangedCallbackStruct *);
extern void	xrt_pp_derived_int_value_cb(Widget, XtPointer,
										XrtFldExitCallbackStruct *);
extern void	xrt_pp_derived_int_use_default_cb(Widget, XtPointer,
											  XrtGearStateChangedCallbackStruct *);
extern void	xrt_pp_derived_double_value_cb(Widget, XtPointer,
										   XrtFldExitCallbackStruct *);
extern void	xrt_pp_derived_double_use_default_cb(Widget, XtPointer,
												 XrtGearStateChangedCallbackStruct *);
extern void	xrt_pp_derived_string_value_cb(Widget, XtPointer,
										   XrtFldExitCallbackStruct *);
extern void	xrt_pp_derived_string_use_default_cb(Widget, XtPointer,
												 XrtGearStateChangedCallbackStruct *);
extern void	xrt_pp_simple_toggle_cb(Widget, XtPointer,
									XrtGearStateChangedCallbackStruct *);
extern void	xrt_pp_sets_points_toggle_cb(Widget, XtPointer,
										 XrtGearStateChangedCallbackStruct *);
extern void	xrt_pp_appd_toggle_cb(Widget, XtPointer,
								  XrtGearStateChangedCallbackStruct *);
extern void	xrt_pp_simple_int_field_cb(Widget, XtPointer,
									   XrtFldExitCallbackStruct *);
extern void	xrt_pp_ds_width_int_field_cb(Widget, XtPointer,
										 XrtFldExitCallbackStruct *);
extern void	xrt_pp_ds_psize_int_field_cb(Widget, XtPointer,
										 XrtFldExitCallbackStruct *);
extern void xrt_pp_tick_length_int_field_cb(Widget, XtPointer,
											XrtFldExitCallbackStruct *);
extern void	xrt_pp_simple_float_field_cb(Widget, XtPointer,
										 XrtFldExitCallbackStruct *);
extern void	xrt_pp_simple_date_field_cb(Widget, XtPointer,
										XrtFldExitCallbackStruct *);
extern void	xrt_pp_simple_string_field_cb(Widget, XtPointer,
										  XrtFldExitCallbackStruct *);
extern void	xrt_pp_labels_string_field_cb(Widget, XtPointer,
										  XrtFldExitCallbackStruct *);
extern void	xrt_pp_color_string_field_cb(Widget, XtPointer,
										 XrtFldExitCallbackStruct *);
extern void	xrt_pp_ds_color_string_field_cb(Widget, XtPointer,
											XrtFldExitCallbackStruct *);
extern void	xrt_pp_ds_pcolor_string_field_cb(Widget, XtPointer,
											 XrtFldExitCallbackStruct *);
extern void	xrt_pp_color_combo_box_cb(Widget, XtPointer,
									  XrtFldMenuCallbackStruct *);
extern void	xrt_pp_ds_color_combo_box_cb(Widget, XtPointer,
										 XrtFldMenuCallbackStruct *);
extern void	xrt_pp_ds_pcolor_combo_box_cb(Widget, XtPointer,
										  XrtFldMenuCallbackStruct *);
extern void	xrt_pp_counter_cursets_cb(Widget, XtPointer,
									  XrtFldSpinCallbackStruct *);
extern void	xrt_pp_data_int_field_cb(Widget, XtPointer,
									  XrtFldExitCallbackStruct *);
extern void	xrt_pp_data_null_cb(Widget, XtPointer,
								XmPushButtonCallbackStruct *);
extern void xrt_pp_data_new_cb(Widget, XtPointer,
								XmPushButtonCallbackStruct *);

extern void	xrt_pp_adjust_cb(Widget, XtPointer, XrtFldMenuCallbackStruct *);
extern void	xrt_pp_align_cb(Widget, XtPointer, XrtFldMenuCallbackStruct *);
extern void	xrt_pp_attach_dataset_cb(Widget, XtPointer, XrtFldMenuCallbackStruct *);
extern void	xrt_pp_anchor_cb(Widget, XtPointer, XrtFldMenuCallbackStruct *);
extern void	xrt_pp_angle_cb(Widget, XtPointer, XrtFldMenuCallbackStruct *);
extern void	xrt_pp_anno_method_cb(Widget, XtPointer,
								  XrtFldMenuCallbackStruct *);
extern void	xrt_pp_anno_placement_cb(Widget, XtPointer,
									 XrtFldMenuCallbackStruct *);
extern void xrt_pp_display_cb(Widget , XtPointer, XrtFldMenuCallbackStruct *);
extern void	xrt_pp_fpat_cb(Widget, XtPointer, XrtFldMenuCallbackStruct *);
extern void	xrt_pp_lpat_cb(Widget, XtPointer, XrtFldMenuCallbackStruct *);
extern void	xrt_pp_marker_method_cb(Widget, XtPointer,
									XrtFldMenuCallbackStruct *);
extern void	xrt_pp_num_method_cb(Widget, XtPointer,
								 XrtFldMenuCallbackStruct *);
extern void	xrt_pp_order_cb(Widget, XtPointer, XrtFldMenuCallbackStruct *);
extern void	xrt_pp_origin_placement_cb(Widget, XtPointer,
									   XrtFldMenuCallbackStruct *);
extern void	xrt_pp_point_cb(Widget, XtPointer, XrtFldMenuCallbackStruct *);
extern void	xrt_pp_rotate_cb(Widget, XtPointer, XrtFldMenuCallbackStruct *);
extern void	xrt_pp_shading_cb(Widget, XtPointer, XrtFldMenuCallbackStruct *);
extern void	xrt_pp_threshold_cb(Widget, XtPointer, XrtFldMenuCallbackStruct *);
extern void	xrt_pp_time_unit_cb(Widget, XtPointer, XrtFldMenuCallbackStruct *);
extern void	xrt_pp_text_attach_cb(Widget, XtPointer, XrtFldMenuCallbackStruct *);
extern void	xrt_pp_type_cb(Widget, XtPointer, XrtFldMenuCallbackStruct *);
extern void	xrt_pp_border_style_cb(Widget, XtPointer,
								   XrtFldMenuCallbackStruct *);
extern void	xrt_pp_border_width_cb(Widget, XtPointer,
								   XrtFldExitCallbackStruct *);
extern void xrt_pp_bubble_method_cb(Widget, XtPointer,
									XrtFldMenuCallbackStruct *);
extern void xrt_pp_image_layout_cb(Widget, XtPointer,
									XrtFldMenuCallbackStruct *);
extern void xrt_pp_clear_image_cb(Widget, XtPointer, 
									XmPushButtonCallbackStruct *);
			
#else
extern void				xrt_pp_assign_property();
extern XrtInventory *	xrt_pp_get_inventory();
extern XrtTextHandle	xrt_pp_get_text_handle();

extern void	xrt_pp_font_selection_cb();
extern void	xrt_pp_derived_coord_value_cb();
extern void	xrt_pp_derived_coord_use_default_cb();
extern void	xrt_pp_derived_int_value_cb();
extern void	xrt_pp_derived_int_use_default_cb();
extern void	xrt_pp_derived_double_value_cb();
extern void	xrt_pp_derived_double_use_default_cb();
extern void	xrt_pp_derived_string_value_cb();
extern void	xrt_pp_derived_string_use_default_cb();
extern void	xrt_pp_simple_toggle_cb();
extern void	xrt_pp_sets_points_toggle_cb();
extern void	xrt_pp_appd_toggle_cb();
extern void	xrt_pp_simple_int_field_cb();
extern void	xrt_pp_ds_width_int_field_cb();
extern void	xrt_pp_ds_psize_int_field_cb();
extern void xrt_pp_tick_length_int_field_cb();
extern void	xrt_pp_simple_float_field_cb();
extern void	xrt_pp_simple_date_field_cb();
extern void	xrt_pp_simple_string_field_cb();
extern void	xrt_pp_labels_string_field_cb();
extern void	xrt_pp_color_string_field_cb();
extern void	xrt_pp_ds_color_string_field_cb();
extern void	xrt_pp_ds_pcolor_string_field_cb();
extern void	xrt_pp_color_combo_box_cb();
extern void	xrt_pp_ds_color_combo_box_cb();
extern void	xrt_pp_ds_pcolor_combo_box_cb();
extern void	xrt_pp_counter_cursets_cb();
extern void	xrt_pp_data_int_field_cb();
extern void	xrt_pp_data_null_cb();
extern void xrt_pp_data_new_cb();

extern void	xrt_pp_adjust_cb();
extern void	xrt_pp_align_cb();
extern void	xrt_pp_attach_dataset_cb();
extern void	xrt_pp_anchor_cb();
extern void	xrt_pp_angle_cb();
extern void	xrt_pp_anno_method_cb();
extern void	xrt_pp_anno_placement_cb();
extern void xrt_pp_display_cb();
extern void	xrt_pp_fpat_cb();
extern void	xrt_pp_lpat_cb();
extern void	xrt_pp_marker_method_cb();
extern void	xrt_pp_num_method_cb();
extern void	xrt_pp_order_cb();
extern void	xrt_pp_origin_placement_cb();
extern void	xrt_pp_point_cb();
extern void	xrt_pp_rotate_cb();
extern void	xrt_pp_shading_cb();
extern void	xrt_pp_text_attach_cb();
extern void	xrt_pp_threshold_cb();
extern void	xrt_pp_time_unit_cb();
extern void	xrt_pp_type_cb();
extern void	xrt_pp_border_style_cb();
extern void	xrt_pp_border_width_cb();
extern void xrt_pp_bubble_method_cb();
extern void xrt_pp_image_layout_cb();
extern void xrt_pp_clear_image_cb();
#endif

#endif /* __XRT_PP_CALLBACKS_H */
