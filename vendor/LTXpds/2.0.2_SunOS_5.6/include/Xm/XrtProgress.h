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

#ifndef _XrtProgress_h_
#define _XrtProgress_h_

#ifndef XRTGEARSRC
#include <Xm/XrtGear.h>
#else
#include "XrtGear.h"
#endif

#ifdef _XrtProgress_c_
#ifdef NDEBUG
static char	sccsid_h[] = "@(#)XrtProgress.h	4.2 00/03/21    KL Group Inc.";
#endif
#endif

/* Class record constants */
externalref WidgetClass xmXrtProgressWidgetClass;

typedef struct _XmXrtProgressClassRec *XmXrtProgressWidgetClass;
typedef struct _XmXrtProgressRec *XmXrtProgressWidget;



#define IsXrtProgress(w) XtIsSubclass((w), xmXrtProgressWidgetClass)
#define XmIsXrtProgress(w) IsXrtProgress(w)

typedef struct {
	XrtGearReason  reason;
	XEvent        *event;
	int	           maximum;
	int            minimum;
	double         value_percent;
	/* The following members can be Read/Write */
	XmString       label;
	int            value;
	Boolean        continue_progression;
} XrtGearProgressCallbackStruct;

typedef enum {
	XRTGEAR_PROGRESS_BAR,
	XRTGEAR_PROGRESS_DISCRETE_BAR,
	XRTGEAR_PROGRESS_ICON,
	XRTGEAR_PROGRESS_STACKING_ICONS
} XrtGearProgressType;
#define XrtGearProgressType unsigned char

#if defined(__cplusplus)
extern "C" {
#endif

extern Widget XmCreateXrtProgress(
#ifndef _NO_PROTO 
		Widget parent, String name,  Arg *arglist, int nargs
#endif
);

extern time_t XrtGearProgressCalcTimeElapsed(
#ifndef _NO_PROTO
    Widget progress
#endif
);

extern Widget XmCreateXrtProgressShellSimple(
#ifndef _NO_PROTO
    Widget parent, char *title, Arg *arglist, int nargs
#endif
);

extern time_t XrtGearProgressCalcTimeToCompletion(
#ifndef _NO_PROTO
    Widget progress
#endif
);

extern time_t XrtGearProgressCalcTimeTotal(
#ifndef _NO_PROTO
    Widget progress
#endif
);

#if defined(__cplusplus)
}
#endif

#endif
