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

#ifndef _XrtPushB_h
#define _XrtPushB_h

/*
 * Xrt/label widget public include file
 */
#include <Xm/Xm.h>
#ifndef XRTGEARSRC
#include <Xm/XrtGear.h>
#else
#include <XrtGear.h>
#endif

#ifdef XRTPUSHB_BUTTON_C
static char	sccsid_h[] = "@(#)XrtPushB.h	4.2 00/03/21    KL Group Inc.";
#endif

/* Class record constants */
externalref WidgetClass xmXrtPushButtonWidgetClass;

typedef struct _XmXrtPushBClassRec *XmXrtPushButtonWidgetClass;
typedef struct _XmXrtPushBRec *XmXrtPushButtonWidget;

#define XRTGEAR_PUSHB_LAYOUT_SPACING_DEFAULT 2

/*
 * XrtPushButton externs for application accessible functions
 */
#define IsXrtPushButton(w) XtIsSubclass(((Widget)w), xmXrtPushButtonWidgetClass)
#define XmIsXrtPushButton(w) IsXrtPushButton(w)

#if defined(__cplusplus)
extern "C" {
#endif

extern Widget XmCreateXrtPushButton(
#ifndef _NO_PROTO
		Widget parent, String name, Arg *arglist, int nargs
#endif
);

#if defined(__cplusplus)
}
#endif

#endif /* _XrtPush_h */






