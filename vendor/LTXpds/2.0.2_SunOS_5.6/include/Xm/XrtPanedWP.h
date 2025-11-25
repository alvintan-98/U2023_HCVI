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

#ifndef _XrtPanedWP_h
#define _XrtPanedWP_h

#if defined(NDEBUG)
static char	sccsid_h_paned_w[] = "@(#)XrtPanedWP.h	4.3	00/03/21	KL Group Inc.";
#endif

#include "XrtManagerP.h"
#include "XrtPanedW.h"
#ifndef SRC
#	include "crypt.h"
#endif


/* Offsets for XmPartOffset and XmField macros */
extern XmOffsetPtr          xrtgear_pane_offsets;
extern XmOffsetPtr          xrtgear_pane_const_offsets;


/* Our class index */
#define XmXrtPanedWindowIndex	(XmXrtManagerIndex + 1)


/*----------------------------------------------------------------------------
 * XmField macros to access the impl structure and fields
 * from superclass instances
 */
#define GetPanedWImpl(w) (&(XmField(w,xrtgear_pane_offsets,XmXrtPanedWindow,panedw,XrtPanedWindowImpl)))
#define GetManField(W, NAME, TYPE) XmField(W, xrtgear_pane_offsets, XmManager, NAME, TYPE)
#define GearOrientation(w) (GetPanedWImpl(w)->orientation)
#define GearRecomputeSize(w) (GetPanedWImpl(w)->recompute_size)
#define SeparatorList(w) (GetPanedWImpl(w)->separator_list)
#define PaneList(w) (GetPanedWImpl(w)->pane_list)
#define SashList(w) (GetPanedWImpl(w)->sash_list)
#define GearGC(w) (GetPanedWImpl(w)->line_gc)
#define GearResizeCallback(w) (GetPanedWImpl(w)->resize_callback)
#define SeparatorShow(w) (GetPanedWImpl(w)->separator_show)
#define GearSpacing(w) (GetPanedWImpl(w)->spacing)
#define GearMarginWidth(w) (GetPanedWImpl(w)->margin_width)
#define GearMarginHeight(w) (GetPanedWImpl(w)->margin_height)
#define GearSashWidth(w) (GetPanedWImpl(w)->sash_width)
#define GearSashHeight(w) (GetPanedWImpl(w)->sash_height)
#define GearSashIndent(w) (GetPanedWImpl(w)->sash_indent)
#define GearSashShadowThickness(w) (GetPanedWImpl(w)->sash_shadow_thickness)
#define GearIncrement(w) (GetPanedWImpl(w)->increment)
#define GearFirstPane(w) (GetPanedWImpl(w)->first_pane)
#define GearLastPane(w) (GetPanedWImpl(w)->last_pane)
#define GearStartPos(w) (GetPanedWImpl(w)->start_pos)
#define GearCallResizeBegin(w) (GetPanedWImpl(w)->call_resize_begin)
	
/*----------------------------------------------------------------------------
 * Our impl structure
 */
typedef struct xrtpanew_impl {
	/* Public Resources */
		
/*  Data Type				Variable Name			Resource Name				*/
	Dimension 				margin_height;			/* XmNxrtGearMarginHeight */
	Dimension 				margin_width;			/* XmNxrtGearMarginWidth */
	unsigned char 			orientation;			/* XmNxrtGearOrientation */
	XtCallbackList 			resize_callback;		/* XmNxrtGearPaneResizeCallback */
	Boolean 				recompute_size;			/* XmNxrtGearRecomputeSize */
	Dimension				sash_height;			/* XmNxrtGearSashHeight */
	Position				sash_indent;			/* XmNxrtGearSashIndent */
	Dimension				sash_shadow_thickness;	/* XmNxrtGearSashShadowThickness */
	Dimension				sash_width;				/* XmNxrtGearSashWidth */
	Boolean					separator_show;			/* XmNxrtGearSeparatorShow */
	Dimension				spacing;				/* XmNxrtGearSpacing */
		
	/* Private Variables */
	XrtGearObject			pane_list;		/* List of pane children */
	XrtGearObject			sash_list;		/* List of sash children */
	XrtGearObject			separator_list;	/* List of separator children */
	GC						line_gc;		/* Used for drawing the resize lines */
	Boolean					changing_private_child;
	Boolean					managing_private_child;
	
	int						increment;		/* Used for keyboard resizing */
	int						last_pane;		/* Keep track of first/last widget being resized */
	int						first_pane;
	int						start_pos;		/* Starting position for mouse resizing */
	Boolean					call_resize_begin;
#ifndef SRC
	KEY_VARIABLE;
	LOCK_VARIABLE;
#endif
} XrtPanedWindowImpl;


/*----------------------------------------------------------------------------
 * Our class record
 */
typedef struct {
    XtPointer			extension;
} XmXrtPanedWindowClassPart;


/*----------------------------------------------------------------------------
 * Full class record declaration
 */
typedef struct _XmXrtPanedWindowClassRec {
    CoreClassPart				core_class;
    CompositeClassPart			composite_class;
    ConstraintClassPart			constraint_class;
    XmManagerClassPart			manager_class;
    XmXrtManagerClassPart		geometry_class;
    XmXrtPanedWindowClassPart	panedw_class;
} XmXrtPanedWindowClassRec;


externalref XmXrtPanedWindowClassRec xmXrtPanedWindowClassRec;


/*----------------------------------------------------------------------------
 *	The PanedWindow instance record
 */
typedef struct _XmXrtPanedWindowPart {
	XrtPanedWindowImpl		panedw;
} XmXrtPanedWindowPart;


/*----------------------------------------------------------------------------
 * Macros to access constraint record
 */
#define GetPaneConstraint(w, variable, type) XmConstraintField(w, xrtgear_pane_const_offsets, XmXrtPanedWindow, variable, type)
#define GearAllowResize(w) GetPaneConstraint(w, allow_resize, Boolean)
#define GearMaximum(w) GetPaneConstraint(w, maximum, Dimension)
#define GearMinimum(w) GetPaneConstraint(w, minimum, Dimension)
#define GearPosition(w) GetPaneConstraint(w, position, int)
#define GearSkipAdjust(w) GetPaneConstraint(w, skip_adjust, Boolean)
#define GearIsPane(w) GetPaneConstraint(w, is_pane, Boolean)
#define GearOldPosition(w) GetPaneConstraint(w, old_position, short)
#define GearDX(w) GetPaneConstraint(w, dx, Position)
#define GearDY(w) GetPaneConstraint(w, dy, Position)
#define GearDWidth(w) GetPaneConstraint(w, dwidth, short)
#define GearDHeight(w) GetPaneConstraint(w, dheight, short)

/*----------------------------------------------------------------------------
 * PanedWindow contraint record
 */
typedef struct _XmXrtPanedWindowConstraintPart {
		/* Public Resources */
		
/*  Data Type				Variable Name			Resource Name				*/
	Boolean					allow_resize;			/* XmNxrtGearAllowResize */
	Dimension				maximum;				/* XmNxrtGearMaximum */
	Dimension				minimum;				/* XmNxrtGearMinimum */
	int						position;				/* XmNxrtGearPositionIndex */
	Boolean					skip_adjust;			/* XmNxrtGearSkipAdjust */
	
	/* Private Variables */
	Boolean					is_pane;		/* Is this a window or sash/separator */
	short					old_position;	/* Used for resizing */
	Position				dx;				/* Next 4 are for keeping track of */
	Position				dy;				/* potential changes in width/height */
	short					dwidth;			/* due to resizing */
	short					dheight;
} XmXrtPanedWindowConstraintPart;


/*----------------------------------------------------------------------------
 * Full instance record declaration
 */
typedef struct _XmXrtPanedWindowRec {
    CorePart				core;
    CompositePart			composite;
    ConstraintPart			constraint;
    XmManagerPart			manager;
    XmXrtManagerPart		geometry;
    XmXrtPanedWindowPart	panedw;
} XmXrtPanedWindowRec;

/*----------------------------------------------------------------------------
 * Full constraint record declaration
 */
typedef struct _XmXrtPanedWindowConstraintRec {
	XmManagerConstraintPart			manager;
    XmXrtPanedWindowConstraintPart	panedw;
} XmXrtPanedWindowConstraintRec, *XmXrtPanedWindowConstraintPtr;


/*----------------------------------------------------------------------------
 * Private functions exported by this module
 */

#endif /* _XrtPanedWP_h : Don't add anything after this endif */
