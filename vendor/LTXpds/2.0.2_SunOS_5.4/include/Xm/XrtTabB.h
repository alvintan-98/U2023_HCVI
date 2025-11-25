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

#ifndef _XrtTabB_h
#define _XrtTabB_h

/*
 * Xrt/label widget public include file
 */
#include <Xm/Xm.h>
#ifndef XRTGEARSRC
#include <Xm/XrtGear.h>
#else
#include <XrtGear.h>
#endif

#ifdef XRTTAB_BUTTON_C
static char	sccsid_h[] = "@(#)XrtTabB.h	4.2 00/03/21    KL Group Inc.";
#endif


/* Class record constants */
externalref WidgetClass xmXrtTabButtonWidgetClass;


typedef struct _XmXrtTabBClassRec *XmXrtTabButtonWidgetClass;
typedef struct _XmXrtTabBRec *XmXrtTabButtonWidget;

/* List for XrtAnchorGearSide */
#ifndef XrtGearAnchorSide
typedef enum {
	XRTGEAR_ANCHOR_SIDE_LEFT,
	XRTGEAR_ANCHOR_SIDE_RIGHT,
	XRTGEAR_ANCHOR_SIDE_TOP,
	XRTGEAR_ANCHOR_SIDE_BOTTOM
} XrtGearAnchorSide;
#define XrtGearAnchorSide unsigned char
#endif


/* List for XmNxrtGearStyle */
#ifndef XrtGearStyle
typedef enum {
	XRTGEAR_STYLE_ROUNDED,
	XRTGEAR_STYLE_SQUARE,
	XRTGEAR_STYLE_SLANTED,
	XRTGEAR_STYLE_CHAMFERED
} XrtGearStyle;
#define XrtGearStyle unsigned char
#endif

#define XRTGEAR_LAYOUT_SPACING_DEFAULT 2



/*
 * XrtLabel externs for application accessible functions
 */
#define IsXrtTabButton(w) XtIsSubclass(((Widget)w), xmXrtTabButtonWidgetClass)
#define XmIsXrtTabButton(w) IsXrtTabButton(w)

#if defined(__cplusplus)
extern "C" {
#endif

extern Widget XmCreateXrtTabButton(
#ifndef _NO_PROTO
Widget parent, String name, Arg *arglist, int nargs
#endif
);

#if defined(__cplusplus)
}
#endif

#endif /* _XrtTabB_h */













