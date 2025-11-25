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

#ifndef __XRT_PP_TABM_H
#define __XRT_PP_TABM_H

#if defined(XRT_PP_TABM) && defined(NDEBUG)
static char	sccsid_h[] = "@(#)tabm.h	4.3	00/04/25		KL Group Inc.";
#endif

typedef struct tag_XrtTabMgrEntry {
	char						*label;
	XrtPropPageType				type_parent;
	XrtPropPageType				type;
	struct tag_XrtTabMgrEntry	*tabmgr_tbl;
} XrtTabMgrEntry;

#ifndef _NO_PROTO
extern void		xrt_pp_ds_add_cb(Widget, XtPointer,
								 XmPushButtonCallbackStruct *);
extern void		xrt_pp_ds_delete_cb(Widget, XtPointer,
									XmPushButtonCallbackStruct *);
extern void		xrt_pp_ta_add_cb(Widget, XtPointer,
								 XmPushButtonCallbackStruct *);
extern void		xrt_pp_ta_delete_cb(Widget, XtPointer,
									XmPushButtonCallbackStruct *);
extern Widget	xrt_pp_create_outliner(Widget, XrtTabMgrEntry *,
									   XrtInventory *, char **, Boolean);
extern void		xrt_pp_update_outliner(Widget, XrtInventory *, XrtPropPageType);
extern void		xrt_pp_reset_outliners(XrtInventory *);
extern void		xrt_pp_update_current_page(Widget);
extern Widget	xrt_pp_create_property_page(Widget, Widget, char *, Boolean);
extern void		xrt_pp_update_property_page(Widget, Widget, Boolean,
											char *, Boolean);
#else
extern void		xrt_pp_ds_add_cb();
extern void		xrt_pp_ds_delete_cb();
extern void		xrt_pp_ta_add_cb();
extern void		xrt_pp_ta_delete_cb();
extern Widget	xrt_pp_create_outliner();
extern void		xrt_pp_update_outliner();
extern void		xrt_pp_reset_outliners();
extern void		xrt_pp_update_current_page();
extern Widget	xrt_pp_create_property_page();
extern void		xrt_pp_update_property_page();
#endif

#endif /* __XRT_PP_TABM_H */
