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
#ifndef _XrtComboBox_h
#define _XrtComboBox_h

#if defined(XRTCOMBOBOX_C) && defined( NDEBUG)
static char	sccsid_h[] = "@(#)XrtComboBox.h	2.2	00/03/21	KL Group Inc.";
#endif

/*
 * XrtComboBox widget public include file
 */
#include <Xm/XrtField.h>

#define XmNxrtComboArrow "xrtComboArrow"
#define XmNxrtComboArrowClass "xrtComboArrowClass"
#define XmNxrtComboArrowType "xrtComboArrowType"
#define XmNxrtComboField "xrtComboField"
#define XmNxrtComboFieldClass "xrtComboFieldClass"
#define XmNxrtComboFieldType "xrtComboFieldType"
#define XmNxrtComboSpacing "xrtComboSpacing"

/* Class record constants */
externalref WidgetClass xmXrtComboBoxWidgetClass;
typedef struct _XmXrtComboBoxClassRec *XmXrtComboBoxWidgetClass;
typedef struct _XmXrtComboBoxRec *XmXrtComboBoxWidget;

#define XmIsXrtComboBox(w) XtIsSubclass((w), xmXrtComboBoxWidgetClass)

#ifndef _NO_PROTO

#if defined(__cplusplus)
extern "C" {
#endif

extern Widget XmCreateXrtComboBox(Widget parent, String name, Arg *args, int nargs);
#if defined(__cplusplus)
}
#endif

#else	/* _NO_PROTO */
extern Widget XmCreateXrtComboBox();

#endif	/* _NO_PROTO */
#endif	/* _XrtComboBox_h */
