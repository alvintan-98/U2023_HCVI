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

#ifndef _XrtToggleB_h
#define _XrtToggleB_h

/*
 * Xrt/label widget public include file
 */
#include <Xm/Xm.h>
#ifndef XRTGEARSRC
#include <Xm/XrtGear.h>
#else
#include <XrtGear.h>
#endif
#ifdef XRTTOGGLEB_BUTTON_C
static char	sccsid_h[] = "@(#)XrtToggleB.h	4.2 00/03/21    KL Group Inc.";
#endif

/* Class record constants */
externalref WidgetClass xmXrtToggleButtonWidgetClass;

typedef struct _XmXrtToggleBClassRec *XmXrtToggleButtonWidgetClass;
typedef struct _XmXrtToggleBRec *XmXrtToggleButtonWidget;

/* List for XmNxrtGearIndicator */
typedef enum {
	XRTGEAR_INDICATOR_NONE,
	XRTGEAR_INDICATOR_FILL,
    XRTGEAR_INDICATOR_CHECK,
    XRTGEAR_INDICATOR_CHECK_BOX,
    XRTGEAR_INDICATOR_CIRCLE,
    XRTGEAR_INDICATOR_CIRCLE_BOX,
    XRTGEAR_INDICATOR_CROSS,
    XRTGEAR_INDICATOR_CROSS_BOX,
    XRTGEAR_INDICATOR_PIXMAP
} XrtGearIndicator;
#define XrtGearIndicator unsigned char

typedef struct {
    int reason;    /* XRTGEAR_REASON_STATE_CHANGED */
    XEvent *event; /* points to event structure that triggered callback */
    int state;     /* new state of the toggle button */
} XrtGearStateChangedCallbackStruct;

/*
 * XrtToggleButton externs for application accessible functions
 */
#define IsXrtToggleButton(w) XtIsSubclass(((Widget)w), xmXrtToggleButtonWidgetClass)
#define XmIsXrtToggleButton(w) IsXrtToggleButton(w)

#if defined(__cplusplus)
extern "C" {
#endif

/* Toggle Button convenience functions */
extern int XrtGearToggleButtonGetState(
#ifndef _NO_PROTO
			Widget widget
#endif
);
extern void XrtGearToggleButtonSetState(
#ifndef _NO_PROTO
			Widget widget, int State, Boolean notify
#endif
);

extern Widget XmCreateXrtToggleButton(
#ifndef _NO_PROTO
			Widget parent, String name, Arg *arglist, int nargs
#endif
);

#if defined(__cplusplus)
}
#endif

#endif /* _XrtToggleB_h */
