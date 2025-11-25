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

#ifndef _ToolbarP_h
#define _ToolbarP_h

#include <Xm/RepType.h>
#include "XrtManagerP.h"
#include "XrtToolbar.h"

#if defined(TOOLBAR_C) && defined(NDEBUG) 
static char	sccsid_hp[] = "@(#)XrtToolbarP.h	4.2 00/03/21    KL Group Inc.";
#endif

typedef struct toolbar_widget_list {
	Widget	w;
	struct toolbar_widget_list		*next;
} ToolbarWidgetList;

#define GetToolbarImpl(w)		(&(XmField(w, xrtgear_toolbar_offsets, \
								   XmXrtToolbar, toolbar, XrtToolbarImpl)))
#define XrtToolbar_Core_Part(w,field,type) \
          XmField(w,xrtgear_toolbar_offsets,Core,field,type)
#define XmXrtToolbarIndex	(XmXrtManagerIndex + 1)
extern XmOffsetPtr			xrtgear_toolbar_offsets;
extern XmOffsetPtr			xrtgear_toolbar_cnstrnt_offsets;
typedef struct xrt_toolbar_impl XrtToolbarImpl;

struct xrt_toolbar_impl {
	Dimension		margin_width;
	Dimension		margin_height;
	unsigned char	orientation;

	Dimension		pref_toolbar_width;
	Dimension		pref_toolbar_height;
	ToolbarWidgetList	*child_order;
};

typedef struct _XmXrtToolbarClassRec {
	CoreClassPart			core_class;
	CompositeClassPart		composite_class;
	ConstraintClassPart		constraint_class;
	XmManagerClassPart		manager_class;
	XmXrtManagerClassPart	geometry_class;
} XmXrtToolbarClassRec;

externalref XmXrtToolbarClassRec xmXrtToolbarClassRec;

typedef struct _XmXrtToolbarPart {
	XrtToolbarImpl		toolbar;
} XmXrtToolbarPart;

typedef struct _XmXrtToolbarRec {
	CorePart			core;
	CompositePart		composite;
	ConstraintPart		constraint;
	XmManagerPart		manager;
	XmXrtManagerPart	geometry;
	XmXrtToolbarPart	toolbar_part;
} XmXrtToolbarRec;

typedef struct _XmXrtToolbarConstraintPart {
	Dimension		left_space;
	Dimension		right_space;
	Dimension		top_space;
	Dimension		bottom_space;
	int				position;
} XmXrtToolbarConstraintPart, *XmXrtToolbarConstraintPartPtr;

typedef struct _XmXrtToolbarConstraintRec {
	XmManagerConstraintPart		manager;
	XmXrtManagerConstraintPart	geometry;
	XmXrtToolbarConstraintPart	toolbar;
} XmXrtToolbarConstraintRec, *XmXrtToolbarConstraint;

/* Instance field access macros */

#define MarginWidth(w) (GetToolbarImpl(w)->margin_width)
#define MarginHeight(w) (GetToolbarImpl(w)->margin_height)
#define Orientation(w) (GetToolbarImpl(w)->orientation)

#define PrefToolbarHeight(w) (GetToolbarImpl(w)->pref_toolbar_height)
#define PrefToolbarWidth(w) (GetToolbarImpl(w)->pref_toolbar_width)
#define ToolbarChildrenOrder(w) (GetToolbarImpl(w)->child_order)

/* Constraint field access macros */

#define XrtToolbarConstraint(w, variable, type) XmConstraintField(w, \
    xrtgear_toolbar_cnstrnt_offsets, XmXrtToolbar, variable, type)

#define LeftSpace(w) (XrtToolbarConstraint(w, left_space, Dimension))
#define RightSpace(w) (XrtToolbarConstraint(w, right_space, Dimension))
#define TopSpace(w) (XrtToolbarConstraint(w, top_space, Dimension))
#define BottomSpace(w) (XrtToolbarConstraint(w, bottom_space, Dimension))
#define ToolbarPosition(w) (XrtToolbarConstraint(w, position, int))

/* Class field access macros */

/*#define AlignmentId (xmXrtToolbaToolbarec.toolbar_class.alignment_id)*/

#endif /* _ToolbarP_h */
