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
#ifndef _XrtGearCombo_h
#define _XrtGearCombo_h

#ifdef XRTGEARCOMBOBOX_C
static char	sccsid_h[] = "@(#)XrtGearCombo.h	4.2	00/03/21	KL Group Inc.";
#endif

/*
 * XrtComboBox widget public include file
 */
#include <Xm/XrtManager.h>
#include "XrtGear.h"

/* Class record constants */
externalref WidgetClass xmXrtGearComboWidgetClass;
typedef struct _XmXrtGearComboClassRec *XmXrtGearComboWidgetClass;
typedef struct _XmXrtGearComboRec *XmXrtGearComboWidget;


/*
 * NB: GearMenuAlignment and GearArrowType
 * Resources and enumerations moved to XrtGear.h
 */

/*
 * Data structure associated with XmNxrtGearMenuCallback.
 */
typedef struct {
    int reason;                 /* Read-only */
    XEvent *event;              /* Read-only */
    int position;               /* Read-only */
    String value;
    Boolean doit;               /* Initially True */
} XrtGearMenuCallbackStruct;



#define XmIsXrtGearCombo(w) XtIsSubclass((w), xmXrtGearComboWidgetClass)

#if defined(__cplusplus)
extern "C" {
#endif

extern Widget XmCreateXrtGearCombo(
#ifndef _NO_PROTO
		Widget parent, String name,  Arg *arglist, int nargs
#endif
);

#if defined(__cplusplus)
}
#endif

#endif	/* _XrtGearCombo_h */






