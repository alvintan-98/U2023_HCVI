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

#ifndef __XRT_PP_CREATE_H
#define __XRT_PP_CREATE_H

#if defined(XRT_PP_CREATE) && defined(NDEBUG)
static char	sccsid_h[] = "@(#)create.h	4.5	00/05/03		KL Group Inc.";
#endif

extern char *xrt_pp_string_labels[];

#ifndef _NO_PROTO
extern Widget	xrt_pp_create_label(Widget, char *, char *, Boolean);
extern Widget	xrt_pp_create_form(Widget, char *);
extern Widget	xrt_pp_create_ds_controls(XrtInventory *, Widget);
extern Widget	xrt_pp_create_ta_controls(XrtInventory *, Widget);
extern Widget	xrt_pp_create_appd_workarea(Widget, Widget, char *, Boolean);

extern void		xrt_pp_create_about_page(XrtInventory *, Widget);
extern void		xrt_pp_create_axis_general_page(XrtInventory *, DataStyle *,
												Widget);
extern void		xrt_pp_create_axis_anno_page(XrtInventory *, Widget);
extern void		xrt_pp_create_axis_scale_page(XrtInventory *, Widget);
extern void		xrt_pp_create_axis_title_page(XrtInventory *, Widget);
extern void		xrt_pp_create_bar_general_page(XrtInventory *, Widget);
extern void		xrt_pp_create_border_page(XrtInventory *, Border *, Widget);
extern void		xrt_pp_create_bubble_general_page(XrtInventory *, Widget);
extern void		xrt_pp_create_candle_general_page(XrtInventory *, Widget);
extern void		xrt_pp_create_chartarea_general_page(XrtInventory *, Widget);
extern void		xrt_pp_create_chart_groups_general_page(XrtInventory *,
														Widget);
extern void		xrt_pp_create_data_page(XrtInventory *, Widget);
extern void		xrt_pp_create_fill_style_page(XrtInventory *, DataStyle *,
											  DataStyleList *, Widget);
extern void		xrt_pp_create_font_page(XrtInventory *, XrtFontStruct *,
										Widget);
extern void		xrt_pp_create_grid_general_page(XrtInventory *, Widget);
extern void		xrt_pp_create_hilo_general_page(XrtInventory *, Widget);
extern void		xrt_pp_create_image_page(XrtInventory *, XrtImageStruct *,
										 Title *, Widget);
extern void		xrt_pp_create_interior_page(XrtInventory *, Interior *,
											Widget);
extern void		xrt_pp_create_legend_general_page(XrtInventory *, Widget);
extern void		xrt_pp_create_line_style_page(XrtInventory *, DataStyle *,
											  DataStyleList *, Widget, Boolean);
extern void		xrt_pp_create_location_page(XrtInventory *, Location *,
											Widget, Boolean);
extern void		xrt_pp_create_markers_general_page(XrtInventory *, Widget);
extern void		xrt_pp_create_markers_attach_page(XrtInventory *, Widget);
extern void		xrt_pp_create_pie_general_page(XrtInventory *, Widget);
extern void		xrt_pp_create_pie_label_page(XrtInventory *, Widget);
extern void		xrt_pp_create_plotarea_general_page(XrtInventory *, Widget);
extern void		xrt_pp_create_polar_general_page(XrtInventory *, Widget);
extern void		xrt_pp_create_strings_page(XrtInventory *, StringList *,
										   Widget, Boolean);
extern void		xrt_pp_create_symbol_style_page(XrtInventory *,
												DataStyleList *,
												Widget);
extern void		xrt_pp_create_textarea_location_page(XrtInventory *, Widget);
extern void		xrt_pp_create_textarea_general_page(XrtInventory *, Widget);
extern void		xrt_pp_create_time_labels_page(XrtInventory *, Widget);
extern void		xrt_pp_create_title_general_page(XrtInventory *, Widget);
extern void		xrt_pp_create_value_labels_page(XrtInventory *, Widget);
extern void		xrt_pp_create_values_page(XrtInventory *, Widget);
extern void		xrt_pp_create_view3d_page(XrtInventory *, Widget);
extern void		xrt_pp_create_widget_general_page(XrtInventory *, Widget);
#else
extern Widget	xrt_pp_create_label();
extern Widget	xrt_pp_create_form();
extern Widget	xrt_pp_create_ds_controls();
extern Widget	xrt_pp_create_ta_controls();
extern Widget	xrt_pp_create_appd_workarea();

extern void		xrt_pp_create_about_page();
extern void		xrt_pp_create_axis_general_page();
extern void		xrt_pp_create_axis_anno_page();
extern void		xrt_pp_create_axis_scale_page();
extern void		xrt_pp_create_axis_title_page();
extern void		xrt_pp_create_bar_general_page();
extern void		xrt_pp_create_border_page();
extern void		xrt_pp_create_bubble_general_page();
extern void		xrt_pp_create_candle_general_page();
extern void		xrt_pp_create_chartarea_general_page();
extern void		xrt_pp_create_chart_groups_general_page();
extern void		xrt_pp_create_data_page();
extern void		xrt_pp_create_fill_style_page();
extern void		xrt_pp_create_font_page();
extern void		xrt_pp_create_grid_general_page();
extern void		xrt_pp_create_hilo_general_page();
extern void		xrt_pp_create_image_page();
extern void		xrt_pp_create_interior_page();
extern void		xrt_pp_create_legend_general_page();
extern void		xrt_pp_create_line_style_page();
extern void		xrt_pp_create_location_page();
extern void		xrt_pp_create_markers_general_page();
extern void		xrt_pp_create_markers_attach_page();
extern void		xrt_pp_create_pie_general_page();
extern void		xrt_pp_create_pie_label_page();
extern void		xrt_pp_create_plotarea_general_page();
extern void		xrt_pp_create_polar_general_page();
extern void		xrt_pp_create_strings_page();
extern void		xrt_pp_create_symbol_style_page();
extern void		xrt_pp_create_textarea_general_page();
extern void		xrt_pp_create_time_labels_general_page();
extern void		xrt_pp_create_title_location_page();
extern void		xrt_pp_create_title_general_page();
extern void		xrt_pp_create_value_labels_page();
extern void		xrt_pp_create_values_page();
extern void		xrt_pp_create_view3d_page();
extern void		xrt_pp_create_widget_general_page();
#endif

#endif /* __XRT_PP_CREATE_H */
