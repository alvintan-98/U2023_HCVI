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

#ifndef _XmXrtColumn_h_
#define _XmXrtColumn_h_

#ifdef _XrtColumn_c
#ifdef NDEBUG
static char	sccsid_h[] = "@(#)XrtColumn.h	4.2 00/03/21    KL Group Inc.";
#endif
#endif

externalref WidgetClass xmXrtColumnObjectClass;

#ifndef _XmXrtColumnP_h_
typedef struct _XmXrtColumnClassRec * XmXrtColumnObjectClass;
typedef struct _XmXrtColumnRec      * XmXrtColumnObject;
#endif

#ifndef XmIsXrtColumn
#define XmIsXrtColumn(w) \
		(XtIsObject(w) && XtIsSubclass(w, xmXrtColumnObjectClass))
#endif /* XtIsXrtColumn */

#if defined(__cplusplus)
extern "C" {
#endif

extern Widget XmCreateXrtColumn(
#ifndef _NO_PROTO
    Widget parent, char *name, ArgList arglist, Cardinal argcount
#endif
);

extern Widget XrtGearColumnFromXEvent(
#ifndef _NO_PROTO
        Widget outliner, XEvent *event
#endif
);
 
extern Widget XrtGearColumnFromXY(
#ifndef _NO_PROTO
        Widget outliner, int root_x, int root_y
#endif
);

#if defined(__cplusplus)
}
#endif

typedef enum {
	XRTGEAR_COLUMN_RESIZE_ALL,
	XRTGEAR_COLUMN_RESIZE_LABELS_ONLY,
	XRTGEAR_COLUMN_RESIZE_NONE
} XrtGearColumnResizePolicy;
#define XrtGearColumnResizePolicy unsigned char


#endif /* _XmXrtColumn_h_ */
