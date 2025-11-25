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

#ifndef _XrtFldManagerP_h
#define _XrtFldManagerP_h

#include <Xm/XmP.h>
#include <Xm/ManagerP.h>
#include "XrtFldManager.h"

#if defined(NDEBUG) && defined(XRTMANAGER_C)
static char	sccsid_hp[] = "@(#)XrtFldManagerP.h	2.2 00/03/21 KL Group Inc.";
#endif


#define GetManagerImpl(w)		(&(XmField(w, xrtfld_manager_offsets, \
								   XmXrtFldManager, manager, XrtFldManagerImpl)))
extern XmOffsetPtr			xrtfld_manager_offsets;
typedef struct xrt_manager_impl XrtFldManagerImpl;

#define XmXrtFldManagerIndex		(XmManagerIndex + 1)

typedef struct {
	int					bit_gravity;
	XrtFldManagerSizeProc	size;
	XtInitProc			constraint_initialize_posthook;
	XtSetValuesFunc		constraint_set_values_posthook;
	XtPointer			extension;
} XmXrtFldManagerClassPart;

typedef struct _XmXrtFldManagerClassRec {
	CoreClassPart			core_class;
	CompositeClassPart		composite_class;
	ConstraintClassPart		constraint_class;
	XmManagerClassPart		manager_class;
	XmXrtFldManagerClassPart	geometry_class;
} XmXrtFldManagerClassRec;

externalref XmXrtFldManagerClassRec xmXrtFldManagerClassRec;

struct xrt_manager_impl {
	Dimension		pref_width;
	Dimension		pref_height;
	Boolean			compute_width;
	Boolean			compute_height;
	Boolean			reconfigure;
	Boolean			constraint_reconfigure;
	Widget			instigator;
};

typedef struct _XmXrtFldManagerPart {
	XrtFldManagerImpl		manager;
} XmXrtFldManagerPart;

typedef struct _XmXrtFldManagerRec {
	CorePart			core;
	CompositePart		composite;
	ConstraintPart		constraint;
	XmManagerPart		manager;
	XmXrtFldManagerPart	geometry_part;
} XmXrtFldManagerRec;

typedef struct _XmXrtFldManagerConstraintPart {
	XtPointer		reserved;
} XmXrtFldManagerConstraintPart, *XmXrtFldManagerConstraintPartPtr;

typedef struct _XmXrtFldManagerConstraintRec {
	XmManagerConstraintPart	manager;
	XmXrtFldManagerConstraintPart geometry;
} XmXrtFldManagerConstraintRec, *XmXrtFldManagerConstraint;

#define XrtFldManager_Core_Part(w,field,type) \
          XmField(w,xrtfld_manager_offsets,Core,field,type)
#define XrtFldManager_Comp_Part(w,field,type) \
		  XmField(w,xrtfld_manager_offsets,Composite,field,type)
#define XrtFldManager_Constraint_Part(w,field,type) \
		  XmField(w,xrtfld_manager_offsets,Constraint,field,type)


/* Instance field access macros */

#define PrefWidth(w) (GetManagerImpl(w)->pref_width)
#define PrefHeight(w) (GetManagerImpl(w)->pref_height)
#define ComputeWidth(w) (GetManagerImpl(w)->compute_width)
#define ComputeHeight(w) (GetManagerImpl(w)->compute_height)
#define Reconfigure(w) (GetManagerImpl(w)->reconfigure)
#define ConstraintReconfigure(w) (GetManagerImpl(w)->constraint_reconfigure)
#define Instigator(w) (GetManagerImpl(w)->instigator)

#define Children(w) XrtFldManager_Comp_Part(w, children, WidgetList)
#define NumChildren(w) XrtFldManager_Comp_Part(w, num_children, Cardinal)

/* Useful Resize/Size macros */

/* Do the subtraction (a-b), but honor the specified minimum result (d) */
#define XrtFldManagerSubtract(a, b, d) ((a) > ((b)+(d)) ? (a)-(b) : d)

#ifndef Max
#define Max(x, y)   (((x) > (y)) ? (x) : (y))
#endif

#ifndef Min
#define Min(x, y)   (((x) < (y)) ? (x) : (y))
#endif

#endif /* _XrtFldManagerP_h */
