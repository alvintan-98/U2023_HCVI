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

#ifndef __XRT_PP_DIALOG_H
#define __XRT_PP_DIALOG_H

#if defined(XRT_PP_DIALOG) && defined(NDEBUG)
static char	sccsid_h[] = "@(#)dialog.h	4.2	00/03/21	KL Group Inc.";
#endif

typedef struct {
    String      name;
    String      label;
    void        (*callback)();
    XtPointer   data;
    Boolean     set;
} XrtButtonItem;

typedef struct {
	String		ok_label;
	String		cancel_label;		/* NULL = "Cancel" */
	String		help_label;			/* NULL = "Help" */
	String		dir_mask;
	void		(*ok_callback)();
	XtPointer	ok_data;
	void		(*cancel_callback)();
	XtPointer	cancel_data;
	void		(*help_callback)();
	XtPointer	help_data;
} XrtFileSelectionData;

#ifndef _NO_PROTO
typedef Widget (*WorkAreaFunc)(Widget, Widget, char *, Boolean);
#else
typedef Widget (*WorkAreaFunc)();
#endif

#define TIGHTNESS	20

#ifndef _NO_PROTO

extern String	xrt_pp_create_name(String, String);
extern int		xrt_pp_find_children(Widget, Widget **, Boolean, Boolean);
extern Widget	xrt_pp_get_child(Widget, String);
extern Widget	xrt_pp_get_form_parent(Widget);
extern Widget	xrt_pp_get_shell_parent(Widget);
extern void		xrt_pp_error_message(Widget, char *);
extern void		xrt_pp_query_user(Widget, char *, XrtButtonItem *);
extern void		xrt_pp_display_font_selector(Widget, XrtInventory *,
											 XrtFileSelectionData *data);
extern void		xrt_pp_display_file_selector(Widget, String, XrtInventory *,
											 XrtFileSelectionData *);
extern void 	xrt_pp_appd_cb(Widget, XtPointer,
							   XmPushButtonCallbackStruct *);
extern void		xrt_pp_notify_appd(XrtInventory *);
extern String	xrt_pp_get_label(int);
extern String	xrt_pp_get_font(int);

#else

extern String	xrt_pp_create_name();
extern int		xrt_pp_find_children();
extern Widget	xrt_pp_get_child();
extern Widget	xrt_pp_get_form_parent();
extern Widget	xrt_pp_get_shell_parent();
extern void		xrt_pp_error_message();
extern void		xrt_pp_query_user();
extern void		xrt_pp_display_font_selector();
extern void		xrt_pp_display_file_selector();
extern void		xrt_pp_appd_cb();
extern void		xrt_pp_notify_appd();
extern String	xrt_pp_get_label();
extern String	xrt_pp_get_font();

#endif

extern Pixel		XrtPPBgPixel;
extern Pixel		XrtPPUnHighlightPixel;
extern Pixel		XrtPPWhitePixel;
extern Pixel		XrtPPBlackPixel;

extern XmFontList	XrtPPSelectFont;
extern XmFontList	XrtPPUnselectFont;

#endif /* __XRT_PP_DIALOG_H */
