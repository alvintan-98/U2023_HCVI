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
#ifndef _XrtSpinBox_h
#define _XrtSpinBox_h

#if defined( XRTSPINBOX_C) && defined( NDEBUG)
static char	sccsid_h[] = "@(#)XrtSpinBox.h	2.2	00/03/21	KL Group Inc.";
#endif

/*
 * XrtSpinBox widget public include file
 */
#include <Xm/XrtField.h>

#define XmNxrtSpinArrowLayout "xrtSpinArrowLayout"
#define XmNxrtSpinArrowOrientation "xrtSpinArrowOrientation"
#define XmNxrtSpinArrowType "xrtSpinArrowType"
#define XmNxrtSpinDecrArrow "xrtSpinDecrArrow"
#define XmNxrtSpinDecrArrowClass "xrtSpinDecrArrowClass"
#define XmNxrtSpinField "xrtSpinField"
#define XmNxrtSpinFieldClass "xrtSpinFieldClass"
#define XmNxrtSpinFieldName "xrtSpinFieldName"
#define XmNxrtSpinFieldType "xrtSpinFieldType"
#define XmNxrtSpinIncrArrow "xrtSpinIncrArrow"
#define XmNxrtSpinIncrArrowClass "xrtSpinIncrArrowClass"
#define XmNxrtSpinSpacing "xrtSpinSpacing"
#define XmNxrtSpinType "xrtSpinType"

#define XmCXrtSpinArrowLayout "XrtSpinArrowLayout"
#define XmCXrtSpinArrowOrientation "XrtSpinArrowOrientation"
#define XmCXrtSpinType "XrtSpinType"

#define XmRxrtSpinArrowLayout "xrtSpinArrowLayout"
#define XmRxrtSpinType "xrtSpinType"

/* Class record constants */
externalref WidgetClass xmXrtSpinBoxWidgetClass;
typedef struct _XmXrtSpinBoxClassRec *XmXrtSpinBoxWidgetClass;
typedef struct _XmXrtSpinBoxRec *XmXrtSpinBoxWidget;

typedef enum {
	XRTSPIN_ARROWS_BEGINNING,
	XRTSPIN_ARROWS_END,
	XRTSPIN_ARROWS_SPLIT
} XrtSpinArrowLayout;
#define XrtSpinArrowLayout unsigned char

typedef enum {
	XRTSPIN_TYPE_COUNTER,
	XRTSPIN_TYPE_PICKLIST
} XrtSpinType;
#define XrtSpinType unsigned char

#define XmIsXrtSpinBox(w) XtIsSubclass((w), xmXrtSpinBoxWidgetClass)

#ifndef _NO_PROTO

#if defined(__cplusplus)
extern "C" {
#endif

extern Widget XmCreateXrtSpinBox(Widget parent, String name, Arg *args, int nargs);
#if defined(__cplusplus)
}
#endif

#else	/* _NO_PROTO */
extern Widget XmCreateXrtSpinBox();

#endif	/* _NO_PROTO */

#endif	/* _XrtSpinBox_h */
