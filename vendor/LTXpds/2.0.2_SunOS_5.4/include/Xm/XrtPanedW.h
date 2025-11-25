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

#ifndef _XrtPanedW_h
#define _XrtPanedW_h

#if defined(NDEBUG) && defined(_XrtPanedW_c)
static char	sccsid_h_paned[] = "@(#)XrtPanedW.h	4.2	00/03/21	KL Group Inc.";
#endif

/*
 * XrtPanedWindow widget public include file
 */
#include <Xm/XrtManager.h>
#include "XrtGear.h"

/* Class record constants */
externalref WidgetClass xmXrtPanedWindowWidgetClass;
typedef struct _XmXrtPanedWindowClassRec *XmXrtPanedWindowWidgetClass;
typedef struct _XmXrtPanedWindowRec *XmXrtPanedWindowWidget;

/*
 * Public functions
 */
#define XmIsXrtPanedWindow(w) XtIsSubclass((w), xmXrtPanedWindowWidgetClass)

#if defined(__cplusplus)
extern "C" {
#endif

extern Widget XmCreateXrtPanedWindow(
#ifndef _NO_PROTO
		Widget parent, String name,  Arg *arglist, int nargs
#endif
);

extern XrtGearObject XrtPanedWindowGetPaneList(
#ifndef _NO_PROTO
	Widget w
#endif
);

#if defined(__cplusplus)
}
#endif

/*
 * Public data and structures
 */

typedef struct {
	XrtGearReason reason; 	/* read-only */
	XEvent *event;			/* read-only */
	Widget child;			/* read-only */
	int position;			/* read-only */
	Dimension width;
	Dimension height;
	Boolean doit;
} XrtGearPaneResizeCallbackStruct;

#endif	/* _XrtPanedW_h */
