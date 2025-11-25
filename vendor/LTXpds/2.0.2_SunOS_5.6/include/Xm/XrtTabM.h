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

#ifndef _XrtTabM_h
#define _XrtTabM_h

/*
 * Xrt/label widget public include file
 */
#include <Xm/Xm.h>

#if defined(__STDC__) || defined(__VMS) || defined(VMS)
#include <limits.h>
#ifndef MAXINT
#define MAXINT		INT_MAX
#endif
#else
#include <values.h>
#endif

#ifndef XRTGEARSRC
#include <Xm/XrtGear.h>
#else
#include <XrtGear.h>
#endif
#ifdef TAB_MANAGER_C
static char	sccsid_h[] = "@(#)XrtTabM.h	4.2 00/03/21    KL Group Inc.";
#endif

/* Class record constants */
externalref WidgetClass xmXrtTabManagerWidgetClass;

typedef struct _XmXrtTabMClassRec *XmXrtTabManagerWidgetClass;
typedef struct _XmXrtTabMRec *XmXrtTabManagerWidget;

/* Action for XmNxrtGearPageCallback. */
typedef enum {
	XRTGEAR_ACTION_TAB,
	XRTGEAR_ACTION_SCROLL_INCR,
	XRTGEAR_ACTION_SCROLL_DECR,
	XRTGEAR_ACTION_SET_VALUES,
	XRTGEAR_ACTION_OTHERS	
} XrtGearAction;

/* Enum for constraint resource  XmNxrtGearChildType. */
typedef enum {
	XRTGEAR_CHILD_TYPE_PAGE,
	XRTGEAR_CHILD_TYPE_TAB,
	XRTGEAR_CHILD_TYPE_INTERNAL
} XrtGearChildType;
#define XrtGearChildType unsigned char

/* Enum for resource XmNxrtGearTabSide. */
typedef enum {
	XRTGEAR_SIDE_LEFT,
	XRTGEAR_SIDE_RIGHT,
	XRTGEAR_SIDE_TOP,
	XRTGEAR_SIDE_BOTTOM
}
XrtGearTabSide;
#define XrtGearTabSide unsigned char

/* Enum for contraint resource XmNxrtGearAllowResize. */
typedef enum {
	XRTGEAR_RESIZE_NONE,
	XRTGEAR_RESIZE_HORIZONTAL,
	XRTGEAR_RESIZE_VERTICAL,
	XRTGEAR_RESIZE_ALL
} 
XrtGearAllowResize;
#define XrtGearAllowResize unsigned char

/* Enum for XmNxrtGearPagePosition contraint resource. */
typedef enum {
	XRTGEAR_POSITION_TOP_LEFT,
	XRTGEAR_POSITION_TOP_RIGHT,
	XRTGEAR_POSITION_TOP_CENTER,
	XRTGEAR_POSITION_MIDDLE_LEFT,
	XRTGEAR_POSITION_MIDDLE_RIGHT,
	XRTGEAR_POSITION_MIDDLE_CENTER,
	XRTGEAR_POSITION_BOTTOM_LEFT,
	XRTGEAR_POSITION_BOTTOM_RIGHT,
	XRTGEAR_POSITION_BOTTOM_CENTER
}
XrtGearPagePosition;
#define XrtGearPagePosition unsigned char
/* Structure associated with XmNxrtGearPageCallback. */
typedef struct {
	int reason;
	XEvent *event;
	XrtGearAction action;
	int prev_page_number;
	Widget prev_page_widget;
	Widget prev_tab;
	Widget tab;
	int page_number;
	Widget page_widget;
	Boolean doit;
} XrtGearPageCallbackStruct;

#define XRTGEAR_OVERLAP_AS_NEEDED 0x1fff
#define XRTGEAR_UNSPECIFIED_PAGE_NUMBER MAXINT
#define XRTGEAR_UNSPECIFIED_LAST_TAB MAXINT
#define XRTGEAR_UNSPECIFIED_FIRST_TAB MAXINT
#define XRTGEAR_UNSPECIFIED_ACTIVE_PAGE_NUMBER -10
#define XRTGEAR_UNSPECIFIED_PAGE_POSITION -1
#define XRTGEAR_PAGE_NO_VALUE -1

/*
 * TabManager externs for application accessible functions
 */
#define IsXrtTabManager(w) XtIsSubclass((w), xmXrtTabManagerWidgetClass)
#define XmIsXrtTabManager(w) IsXrtTabManager(w)

#if defined(__cplusplus)
extern "C" {
#endif
extern Widget XmCreateXrtTabManager(
#ifndef _NO_PROTO 
		Widget parent, String name,  Arg *arglist, int nargs
#endif
);
extern Boolean XrtGearTabManagerMakeTabVisible(
#ifndef _NO_PROTO 
		Widget w, int tab_num
#endif
);

extern Boolean XrtGearTabManagerMakeTabVisible( 
#ifndef _NO_PROTO
		Widget w, int tab_num
#endif
);

#if defined(__cplusplus)
}
#endif

#endif /* _XrtTabM_h */
