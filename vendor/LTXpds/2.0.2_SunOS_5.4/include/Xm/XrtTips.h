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

#ifndef _XrtTips_h
#define _XrtTips_h

#ifndef XRTGEARSRC
#include <Xm/XrtGear.h>
#else
#include <XrtGear.h>
#endif

#if defined(XRTTIPS_C) && defined(NDEBUG)
static char     sccsid_h[] = "@(#)XrtTips.h	4.2 00/03/21    KL Group Inc.";
#endif

#if defined(__cplusplus)
extern "C" {
#endif

extern void XrtGearTipsEnable(
#ifndef _NO_PROTO
	Widget shell, Boolean enable
#endif
);

extern Boolean XrtGearTipsGetWidgetList(
#ifndef _NO_PROTO
    Widget shell, Boolean enabled_only,
    Widget **list, int *num_widgets
#endif
);


extern void XrtGearTipsVaGetValues(
#ifndef _NO_PROTO
	Widget w, ...
#endif
);

extern void XrtGearTipsGetValues(
#ifndef _NO_PROTO
	Widget w, ArgList args, Cardinal num_args
#endif
);

extern void XrtGearTipsVaSetValues(
#ifndef _NO_PROTO
	Widget w, ...
#endif
);

extern void XrtGearTipsSetValues(
#ifndef _NO_PROTO
	Widget w, ArgList args, Cardinal num_args
#endif
);

extern void XrtGearTipsAddCallbacks(
#ifndef _NO_PROTO
	Widget w, char *callback_name, XtCallbackList callbacks
#endif
);

extern void XrtGearTipsAddCallback(
#ifndef _NO_PROTO
	Widget w, char *callback_name, XtCallbackProc proc, XtPointer tag
#endif
);

extern void XrtGearTipsRemoveCallbacks(
#ifndef _NO_PROTO
	Widget w, char *callback_name, XtCallbackList callbacks
#endif
);

extern void XrtGearTipsRemoveCallback(
#ifndef _NO_PROTO
	Widget w, char *callback_name, XtCallbackProc proc, XtPointer tag
#endif
);

extern void XrtGearTipsRemoveAllCallbacks(
#ifndef _NO_PROTO
	Widget w, char *callback_name
#endif
);

extern void XrtGearTipsDisplayHelp(
#ifndef _NO_PROTO
	Widget w, Boolean position_root, Position x, Position y, XmString text
#endif
);

extern void XrtGearTipsRemoveHelp(
#ifndef _NO_PROTO
	void
#endif
);

extern Widget XrtGearTipsTrackingEvent(
#ifndef _NO_PROTO
	Widget shell, Cursor cursor, Boolean confine_to, XEvent *event_return
#endif
);

extern void XrtGearTipsActionDisplay(
#ifndef _NO_PROTO
	Widget w, XEvent *event
#endif
);

extern void XrtGearTipsActionRemove(
#ifndef _NO_PROTO
	Widget w, XEvent *event
#endif
);

typedef struct {
	int			reason;
	XEvent		*event;
	Widget		widget;
	Boolean		doit;
	XmString	text;
} XrtGearDisplayCallbackStruct;

#define XRTGEAR_PARENT -1
#define XRTGEAR_SELF -2

#if defined(__cplusplus)
}
#endif

#endif
