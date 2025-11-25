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

#ifndef __XRT_PP_TABLE_H
#define __XRT_PP_TABLE_H

#if defined(XRT_PP_TABLE_C) && defined(NDEBUG)
static char	sccsid_h[] = "@(#)table.h	4.2	00/03/21	KL Group Inc.";
#endif

#define XRT_PP_DATA_NSETS	0
#define XRT_PP_DATA_NPOINTS	1
#define XRT_PP_DATA_FIRST	2
#define XRT_PP_DATA_LAST	3

#ifndef _NO_PROTO
extern int 				xrt_pp_count_valuelabels(XrtValueLabel **);
extern void				xrt_pp_table_add_cb(Widget, XtPointer,
											XmPushButtonCallbackStruct *);
extern void				xrt_pp_table_delete_cb(Widget, XtPointer,
											   XmPushButtonCallbackStruct *);
extern void				xrt_pp_table_accept_cb(Widget, XtPointer,
											   XmPushButtonCallbackStruct *);
extern void				xrt_pp_update_valuelabels_table(XrtInventory *, Widget);
extern Widget			xrt_pp_create_valuelabels_table(XrtInventory *, Widget);
extern void				xrt_pp_update_data_controls(XrtInventory *, Widget,
													char *, Boolean);
extern void				xrt_pp_update_data_table(XrtInventory *, Widget);
extern Widget			xrt_pp_create_data_table(XrtInventory *, Widget);
#else
extern int				xrt_pp_count_valuelabels();
extern void				xrt_pp_table_add_cb();
extern void				xrt_pp_table_delete_cb();
extern void				xrt_pp_table_accept_cb();
extern void				xrt_pp_update_valuelabels_table();
extern Widget			xrt_pp_create_valuelabels_table();
extern void				xrt_pp_update_data_controls();
extern void				xrt_pp_update_data_table();
extern Widget			xrt_pp_create_data_table();
#endif

#endif /* __XRT_PP_TABLE_H */
