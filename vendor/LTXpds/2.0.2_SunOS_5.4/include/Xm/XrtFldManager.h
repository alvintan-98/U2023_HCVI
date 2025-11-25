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

#ifndef _XrtFldManager_h
#define _XrtFldManager_h

#include <Xm/Xm.h>

#if defined(NDEBUG)
#ifdef XRTMANAGER_C
static char	sccsid_h[] = "@(#)XrtFldManager.h	2.2 00/03/21 KL Group Inc.";
#endif
#endif

#ifdef __cplusplus
extern "C" {
#endif

#ifndef XmIsXrtFldManager
#define XmIsXrtFldManager(w) XtIsSubclass(w, xmXrtFldManagerWidgetClass)
#endif

externalref WidgetClass xmXrtFldManagerWidgetClass;

typedef struct _XmXrtFldManagerClassRec *XmXrtFldManagerWidgetClass;
typedef struct _XmXrtFldManagerRec *XmXrtFldManagerWidget;
extern void XrtFldManagerPreferredGeometry(
#ifndef _NO_PROTO
		Widget, Dimension*, Dimension*
#endif
);
extern void XrtFldManagerSetGeometry(
#ifndef _NO_PROTO
		Widget, Position x, Position y, Dimension width, Dimension height
#endif
);

/* Inheritance macros */

typedef void (*XrtFldManagerSizeProc)(
#ifndef _NO_PROTO
								   Widget, Dimension*, Dimension*
#endif
);

#define XrtFldManagerInheritConstraintInitializePosthook ((XtInitProc) _XtInherit)
#define XrtFldManagerInheritConstraintSetValuesPosthook ((XtSetValuesFunc) _XtInherit)
#define XrtFldManagerInheritSize ((XrtFldManagerSizeProc) _XtInherit)
/*
#define XrtFldManagerInheritBitGravity ((int) _XtInherit)
*/
#define XrtFldManagerInheritBitGravity -1

/* Constraint field access macros */

/*
#define XrtFldManagerConstraint(w) ((XmXrtFldManagerConstraint)(w->core.constraints)
#define XrtFldManagerReserved(w) (XrtFldManagerConstraint(w)->geometry.reserved)
*/

/* Class method macros  - used by subclass to envelop XrtFldManager methods */

#define XmXrtFldManagerRedisplay(w, ev, rg) \
		(*xmXrtFldManagerWidgetClass->core_class.expose)(w, ev, rg)
#define XmXrtFldManagerChangeManaged(w) \
	(*xmXrtFldManagerWidgetClass->composite_class.change_managed)(w)
#define XmXrtFldManagerRealize(w, m, a) \
		(*xmXrtFldManagerWidgetClass->core_class.realize(w, m, a)

/* Class field access macros */

#define BitGravity(w) (XrtFldManagerClass(w)->geometry_class.bit_gravity)

/* XrtFldManager hook method support macros */

#define XrtFldManagerClass(w) ((XmXrtFldManagerWidgetClass)XtClass(w))
#define XrtFldManagerClassPart(w) (XrtFldManagerClass(w)->geometry_class)

#define XrtFldManagerConstraintInitialize(wc, rw, nw, a, na) \
    if (wc == XtClass(XtParent(nw))) \
	(*XrtFldManagerClassPart(XtParent(nw)).constraint_initialize_posthook)(rw, nw, a, na)

#define XrtFldManagerConstraintSetValues(wc, ow, rw, nw, a, na) \
    (wc == XtClass(XtParent(nw)) ? \
	(*XrtFldManagerClassPart(XtParent(nw)).constraint_set_values_posthook)(ow, rw, nw, a, na) \
	: False)

#ifdef __cplusplus
}
#endif

#endif /* _XrtFldManager_h */

