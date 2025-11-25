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

#ifndef _XrtSpinBoxP_h
#define _XrtSpinBoxP_h

/* DAM
#include <Xm/RowColumnP.h>
*/
#include "XrtFldManagerP.h"
#include "XrtSpinBox.h"
#include "arrow.h"

#ifdef XRTSPIN_C
static char	sccsid_h_spinp[] = "@(#)XrtSpinBoxP.h	2.2	00/03/21	KL Group Inc.";
#endif

/*
 * Offset macros for Spin part instance in XrtSpin.c
 */
#define GetSpinImpl(w)	(&(XmField(w, xrtspin_offsets, \
								   XmXrtSpinBox, spin, XrtSpinImpl)))
#define XmXrtSpinBoxIndex	(XmXrtFldManagerIndex + 1)
extern XmOffsetPtr 			xrtspin_offsets;

typedef struct xrtspin_impl XrtSpinImpl;

struct xrtspin_impl {
    /* resources */
	XrtSpinArrowLayout	arrow_layout;
	unsigned char		arrow_orientation;
	Dimension			spacing;
	XrtFldArrowType		arrow_type;
	String 				field_name;
	XrtFldFieldType		field_type;
	XrtSpinType			type;
	Widget				dummy;		/* read-only */

	/* private */
	Widget		 		incr_arrow;
	Widget		 		decr_arrow;
	Widget		 		field;
	Widget				widget;		/* back pointer to Widget */
	GC					incr_gc;
	GC					decr_gc;
	Pixmap				incr_arrow_pixmap;
	Pixmap				decr_arrow_pixmap;
	Pixel				saved_incr_fg;
	Pixel				saved_incr_bg;
	Pixel				saved_decr_fg;
	Pixel				saved_decr_bg;
	unsigned char		incr_direction;
	unsigned char		decr_direction;
	Dimension			total_field_width;
	Dimension			total_field_border;
	Dimension			max_field_height;
	Dimension			max_field_border;
	Dimension			max_field_margin_h;
	Dimension			max_field_highlight;
	Dimension			min_field_width;
};

typedef struct {
    XtPointer			extension;
} XmXrtSpinBoxClassPart;

/*
 * Full class record declaration
 */
typedef struct _XmXrtSpinBoxClassRec {
    CoreClassPart			core_class;
    CompositeClassPart		composite_class;
    ConstraintClassPart		constraint_class;
    XmManagerClassPart		manager_class;
    XmXrtFldManagerClassPart		geometry_class;
    XmXrtSpinBoxClassPart	spin_class;
} XmXrtSpinBoxClassRec;

externalref XmXrtSpinBoxClassRec xmXrtSpinBoxClassRec;

/*  
 *	The SpinBox instance record  
 */
typedef struct _XmXrtSpinBoxPart {
	XrtSpinImpl		spin;
} XmXrtSpinBoxPart;

/*
 * Full instance record declaration
 */
typedef struct _XmXrtSpinBoxRec {
    CorePart			core;
    CompositePart		composite;
    ConstraintPart		constraint;
    XmManagerPart		manager;
    XmXrtFldManagerPart		geometry;
    XmXrtSpinBoxPart	spin;
} XmXrtSpinBoxRec;

#endif /* _XrtSpinBoxP_h */
