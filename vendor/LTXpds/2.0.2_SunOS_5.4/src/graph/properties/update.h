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

#ifndef __XRT_PP_UPDATE_H
#define __XRT_PP_UPDATE_H

#if defined(XRT_PP_UPDATE) && defined(NDEBUG)
static char	sccsid_h[] = "@(#)update.h	4.5	00/05/03		KL Group Inc.";
#endif

#ifndef _NO_PROTO
extern void	xrt_pp_update_property(XrtInventory *, XrtProperty);
extern void	xrt_pp_update_pushbutton(Widget, char *, Boolean);
extern void xrt_pp_update_combo_box(Widget, char *, int, XrtKeyString *,
									Boolean);
extern void	xrt_pp_update_int_field(Widget, char *, int, Boolean);
extern void	xrt_pp_update_float_field(Widget, char *, double, Boolean);
extern void	xrt_pp_update_string_field(Widget, char *, char *, Boolean);
extern void xrt_pp_update_ds_controls(XrtInventory *, Widget);
extern void xrt_pp_update_ta_controls(XrtInventory *, Widget);
extern void xrt_pp_update_appd_dialog(XrtInventory *, Widget);
extern void xrt_pp_update_counter(Widget, char *, int, int, int, Boolean);
extern void	xrt_pp_update_rgb_string_field(XrtInventory *, XrtColorStruct *,
										   Widget, Boolean, Boolean);
extern void	xrt_pp_update_color_combobox(XrtInventory *, XrtColorStruct *,
										 Widget, Boolean, Boolean);
extern void	xrt_pp_update_color_indicator_label(XrtColorStruct *, Widget,
												Boolean, Boolean);
extern void	xrt_pp_update_color_frame(XrtInventory *, XrtColorStruct *,
									  Widget, Boolean);
extern void	xrt_pp_update_toggle(Widget, char *, int, Boolean);
extern void	xrt_pp_update_derived_coord(XrtInventory *, Widget,
										DerivedCoord *, Boolean);
extern void	xrt_pp_update_derived_int(XrtInventory *, Widget,
									  DerivedInt *, Boolean);
extern void	xrt_pp_update_derived_double(XrtInventory *, Widget,
										 DerivedDouble *, Boolean);
extern void	xrt_pp_update_derived_string(XrtInventory *, Widget,
										 DerivedString *, Boolean);

extern void	xrt_pp_update_about_page(XrtInventory *, Widget);
extern void	xrt_pp_update_axis_general_page(XrtInventory *, DataStyle *,
											Widget);
extern void	xrt_pp_update_axis_anno_page(XrtInventory *, Widget);
extern void	xrt_pp_update_axis_scale_page(XrtInventory *, Widget);
extern void	xrt_pp_update_axis_title_page(XrtInventory *, Widget);
extern void	xrt_pp_update_bar_general_page(XrtInventory *, Widget);
extern void	xrt_pp_update_border_page(XrtInventory *, Border *, Widget);
extern void xrt_pp_update_bubble_general_page(XrtInventory *, Widget);
extern void	xrt_pp_update_candle_general_page(XrtInventory *, Widget);
extern void	xrt_pp_update_chartarea_general_page(XrtInventory *, Widget);
extern void	xrt_pp_update_chart_groups_general_page(XrtInventory *, Widget);
extern void xrt_pp_update_data_page(XrtInventory *, Widget);
extern void	xrt_pp_update_fill_style_page(XrtInventory *, DataStyle *,
										  DataStyleList *, Widget);
extern void	xrt_pp_update_font_page(XrtInventory *, XrtFontStruct *, Widget);
extern void	xrt_pp_update_grid_general_page(XrtInventory *, Widget);
extern void	xrt_pp_update_interior_page(XrtInventory *, Interior *, Widget);
extern void	xrt_pp_update_hilo_general_page(XrtInventory *, Widget);
extern void xrt_pp_update_image_page(XrtInventory *, XrtImageStruct *,
									 Title *, Widget);
extern void	xrt_pp_update_legend_general_page(XrtInventory *, Widget);
extern void	xrt_pp_update_line_style_page(XrtInventory *, DataStyle *,
										  DataStyleList *, Widget, Boolean);
extern void	xrt_pp_update_location_page(XrtInventory *, Location *,
										Widget, Boolean);
extern void	xrt_pp_update_markers_general_page(XrtInventory *, Widget);
extern void	xrt_pp_update_markers_attach_page(XrtInventory *, Widget);
extern void	xrt_pp_update_pie_general_page(XrtInventory *, Widget);
extern void	xrt_pp_update_pie_label_page(XrtInventory *, Widget);
extern void	xrt_pp_update_plotarea_general_page(XrtInventory *, Widget);
extern void	xrt_pp_update_polar_general_page(XrtInventory *, Widget);
extern void	xrt_pp_update_symbol_style_page(XrtInventory *, DataStyleList *,
											Widget);
extern void	xrt_pp_update_strings_page(XrtInventory *, StringList *,
									   Widget, Boolean);
extern void	xrt_pp_update_time_labels_page(XrtInventory *, Widget);
extern void	xrt_pp_update_textarea_location_page(XrtInventory *, Widget);
extern void	xrt_pp_update_textarea_general_page(XrtInventory *, Widget);
extern void	xrt_pp_update_title_general_page(XrtInventory *, Widget);
extern void	xrt_pp_update_value_labels_page(XrtInventory *, Widget);
extern void	xrt_pp_update_values_page(XrtInventory *, Widget);
extern void	xrt_pp_update_view3d_page(XrtInventory *, Widget);
extern void	xrt_pp_update_widget_general_page(XrtInventory *, Widget);
#else
extern void	xrt_pp_update_property();
extern void	xrt_pp_update_pushbutton();
extern void xrt_pp_update_combo_box();
extern void	xrt_pp_update_int_field();
extern void	xrt_pp_update_float_field();
extern void	xrt_pp_update_string_field();
extern void	xrt_pp_update_rgb_string_field();
extern void xrt_pp_update_ds_controls();
extern void xrt_pp_update_ta_controls();
extern void xrt_pp_update_appd_dialog();
extern void xrt_pp_update_counter();
extern void	xrt_pp_update_color_combobox();
extern void	xrt_pp_update_color_indicator_label();
extern void	xrt_pp_update_color_frame();
extern void	xrt_pp_update_toggle();
extern void	xrt_pp_update_derived_coord();
extern void	xrt_pp_update_derived_int();
extern void	xrt_pp_update_derived_double();
extern void	xrt_pp_update_derived_string();

extern void	xrt_pp_update_about_page();
extern void	xrt_pp_update_axis_general_page();
extern void	xrt_pp_update_axis_anno_page();
extern void	xrt_pp_update_axis_scale_page();
extern void	xrt_pp_update_axis_title_page();
extern void	xrt_pp_update_bar_general_page();
extern void	xrt_pp_update_border_page();
extern void xrt_pp_update_bubble_general_page();
extern void	xrt_pp_update_candle_general_page();
extern void	xrt_pp_update_chartarea_general_page();
extern void	xrt_pp_update_chart_groups_general_page();
extern void xrt_pp_update_data_page();
extern void	xrt_pp_update_fill_style_page();
extern void	xrt_pp_update_font_page();
extern void	xrt_pp_update_grid_general_page();
extern void	xrt_pp_update_hilo_general_page();
extern void xrt_pp_update_image_page();
extern void	xrt_pp_update_interior_page();
extern void	xrt_pp_update_legend_general_page();
extern void	xrt_pp_update_line_style_page();
extern void	xrt_pp_update_location_page();
extern void	xrt_pp_update_markers_general_page();
extern void	xrt_pp_update_markers_attach_page();
extern void	xrt_pp_update_pie_general_page();
extern void	xrt_pp_update_pie_label_page();
extern void	xrt_pp_update_plotarea_general_page();
extern void	xrt_pp_update_polar_general_page();
extern void	xrt_pp_update_strings_page();
extern void	xrt_pp_update_symbol_style_page();
extern void	xrt_pp_update_time_labels_page();
extern void	xrt_pp_update_textarea_location_page();
extern void	xrt_pp_update_textarea_general_page();
extern void	xrt_pp_update_title_general_page();
extern void	xrt_pp_update_value_labels_page();
extern void	xrt_pp_update_values_page();
extern void	xrt_pp_update_view3d_page();
extern void	xrt_pp_update_widget_general_page();
#endif

#endif /* __XRT_PP_UPDATE_H */
