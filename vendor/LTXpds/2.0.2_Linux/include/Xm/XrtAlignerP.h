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

#ifndef _AlignerP_h
#define _AlignerP_h

#include <Xm/RepType.h>
#include "XrtManagerP.h"
#include "XrtAligner.h"

#ifdef ALIGNER_C
#ifdef NDEBUG
static char	sccsid_hp[] = "@(#)XrtAlignerP.h	4.2 00/03/21    KL Group Inc.";
#endif
#endif

typedef struct aligner_widget_list {
    Widget  w;
    struct aligner_widget_list      *next;
} AlignerWidgetList;

#define GetAlignerImpl(w)		(&(XmField(w, xrtgear_aligner_offsets, \
								   XmXrtAligner, aligner, XrtAlignerImpl)))
#define XrtAligner_Core_Part(w,field,type) \
          XmField(w,xrtgear_aligner_offsets,Core,field,type)

#define XmXrtAlignerIndex	(XmXrtManagerIndex + 1)
extern XmOffsetPtr			xrtgear_aligner_offsets;
extern XmOffsetPtr			xrtgear_aligner_cnstrnt_offsets;
typedef struct xrt_aligner_impl XrtAlignerImpl;

struct xrt_aligner_impl {
	Dimension		margin_width;
	Dimension		margin_height;
	Dimension		column_spacing;
	Dimension		row_spacing;
	unsigned char	orientation;

	Dimension		maximum_aligner_width;
	Dimension		true_minimum_height;
	Dimension		minimum_useful_height;
	Dimension		total_stretch_pref_height;
	Dimension		no_mans_land_space;
	Dimension		no_mans_land_stretch_pref;
	AlignerWidgetList	*child_order;
};

typedef struct {
	XmRepTypeId		alignment_id;
	XtPointer		extension;
} XmXrtAlignerClassPart;

typedef struct _XmXrtAlignerClassRec {
	CoreClassPart			core_class;
	CompositeClassPart		composite_class;
	ConstraintClassPart		constraint_class;
	XmManagerClassPart		manager_class;
	XmXrtManagerClassPart	geometry_class;
	XmXrtAlignerClassPart	aligner_class;
} XmXrtAlignerClassRec;

externalref XmXrtAlignerClassRec xmXrtAlignerClassRec;

typedef struct _XmXrtAlignerPart {
	XrtAlignerImpl		aligner;
} XmXrtAlignerPart;

typedef struct _XmXrtAlignerRec {
	CorePart			core;
	CompositePart		composite;
	ConstraintPart		constraint;
	XmManagerPart		manager;
	XmXrtManagerPart	geometry;
	XmXrtAlignerPart	aligner_part;
} XmXrtAlignerRec;

typedef struct _XmXrtAlignerConstraintPart {
	Boolean			align_baseline;
	XrtGearAlignerAlignment		alignment;
	Boolean			resize_width;
	Boolean			resize_height;
	int				position;

	Dimension		real_width;
	Dimension		real_height;
} XmXrtAlignerConstraintPart, *XmXrtAlignerConstraintPartPtr;

typedef struct _XmXrtAlignerConstraintRec {
	XmManagerConstraintPart		manager;
	XmXrtManagerConstraintPart	geometry;
	XmXrtAlignerConstraintPart	aligner;
} XmXrtAlignerConstraintRec, *XmXrtAlignerConstraint;


/* Instance field access macros */

#define MarginWidth(w) (GetAlignerImpl(w)->margin_width)
#define MarginHeight(w) (GetAlignerImpl(w)->margin_height)
#define ColumnSpacing(w) (GetAlignerImpl(w)->column_spacing)
#define RowSpacing(w) (GetAlignerImpl(w)->row_spacing)
#define Orientation(w) (GetAlignerImpl(w)->orientation)

#define MaximumAlignerMinorDim(w) (GetAlignerImpl(w)->maximum_aligner_width)
#define TrueMinimumMajorDim(w) (GetAlignerImpl(w)->true_minimum_height)
#define MinimumUsefulMajorDim(w) (GetAlignerImpl(w)->minimum_useful_height)
#define TotalStretchPrefMajorDim(w) \
						(GetAlignerImpl(w)->total_stretch_pref_height)
#define NoMansLandSpace(w) \
						(GetAlignerImpl(w)->no_mans_land_space)
#define NoMansLandStretchPref(w) \
						(GetAlignerImpl(w)->no_mans_land_stretch_pref)
#define AlignerChildrenOrder(w) (GetAlignerImpl(w)->child_order)

#define MajorDim(w, orient) (orient == XmHORIZONTAL ? XtHeight(w) : XtWidth(w))
#define MinorDim(w, orient) (orient == XmHORIZONTAL ? XtWidth(w) : XtHeight(w))

/* Constraint field access macros */

#define XrtAlignerConstraint(w, variable, type) XmConstraintField(w, \
	xrtgear_aligner_cnstrnt_offsets, XmXrtAligner, variable, type)

#define Alignment(w) \
		(XrtAlignerConstraint(w, alignment, XrtGearAlignerAlignment))
#define AlignBaseline(w) (XrtAlignerConstraint(w, align_baseline, Boolean))
#define ResizeWidth(w) (XrtAlignerConstraint(w, resize_width, Boolean))
#define ResizeHeight(w) (XrtAlignerConstraint(w, resize_height, Boolean))
#define AlignerPosition(w) (XrtAlignerConstraint(w, position, int))

#define ResizeMajorDim(w, orient) \
			(orient == XmHORIZONTAL ? ResizeHeight(w) : ResizeWidth(w))
#define ResizeMinorDim(w, orient) \
			(orient == XmHORIZONTAL ? ResizeWidth(w) : ResizeHeight(w))

/* Class field access macros */

#define AlignmentId (xmXrtAlignerClassRec.aligner_class.alignment_id)

#endif /* _AlignerP_h */
