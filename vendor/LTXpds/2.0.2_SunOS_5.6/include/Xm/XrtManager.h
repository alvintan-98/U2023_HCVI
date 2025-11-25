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

#ifndef _XrtManager_h
#define _XrtManager_h

#include <Xm/Xm.h>

#if defined(XRTMANAGER_C) && defined(NDEBUG)
static char	manager_sccsid_h[] = "@(#)XrtManager.h	4.2 00/03/21    KL Group Inc.";
#endif

#ifdef __cplusplus
extern "C" {
#endif

#ifndef XmIsXrtManager
#define XmIsXrtManager(w) XtIsSubclass(w, xmXrtManagerWidgetClass)
#endif

externalref WidgetClass xmXrtManagerWidgetClass;

typedef struct _XmXrtManagerClassRec *XmXrtManagerWidgetClass;
typedef struct _XmXrtManagerRec *XmXrtManagerWidget;
extern void XrtGearManagerPreferredGeometry(
#ifndef _NO_PROTO
		Widget, Dimension*, Dimension*
#endif
);
extern void XrtGearManagerSetGeometry(
#ifndef _NO_PROTO
		Widget, Position x, Position y, Dimension width, Dimension height
#endif
);

/* Inheritance macros */

typedef void (*XrtManagerSizeProc)(
#ifndef _NO_PROTO
								   Widget, Dimension*, Dimension*
#endif
);

#define XrtManagerInheritConstraintInitializePosthook ((XtInitProc) _XtInherit)
#define XrtManagerInheritConstraintSetValuesPosthook ((XtSetValuesFunc) _XtInherit)
#define XrtManagerInheritSize ((XrtManagerSizeProc) _XtInherit)
/*
#define XrtManagerInheritBitGravity ((int) _XtInherit)
*/
#define XrtManagerInheritBitGravity -1

/* Constraint field access macros */

/*
#define XrtManagerConstraint(w) ((XmXrtManagerConstraint)(w->core.constraints)
#define XrtManagerReserved(w) (XrtManagerConstraint(w)->geometry.reserved)
*/

/* Class method macros  - used by subclass to envelop XrtManager methods */

#define XmXrtManagerRedisplay(w, ev, rg) \
		(*xmXrtManagerWidgetClass->core_class.expose)(w, ev, rg)
#define XmXrtManagerChangeManaged(w) \
	(*xmXrtManagerWidgetClass->composite_class.change_managed)(w)
#define XmXrtManagerRealize(w, m, a) \
		(*xmXrtManagerWidgetClass->core_class.realize(w, m, a)

/* Class field access macros */

#define BitGravity(w) (XrtManagerClass(w)->geometry_class.bit_gravity)

/* XrtManager hook method support macros */

#define XrtManagerClass(w) ((XmXrtManagerWidgetClass)XtClass(w))
#define XrtManagerClassPart(w) (XrtManagerClass(w)->geometry_class)

#define XrtManagerConstraintInitialize(wc, rw, nw, a, na) \
    if (wc == XtClass(XtParent(nw))) \
	(*XrtManagerClassPart(XtParent(nw)).constraint_initialize_posthook)(rw, nw, a, na)

#define XrtManagerConstraintSetValues(wc, ow, rw, nw, a, na) \
    (wc == XtClass(XtParent(nw)) ? \
	(*XrtManagerClassPart(XtParent(nw)).constraint_set_values_posthook)(ow, rw, nw, a, na) \
	: False)

#ifdef __cplusplus
}
#endif

#endif /* _XrtManager_h */

