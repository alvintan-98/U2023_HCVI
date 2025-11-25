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

#ifndef _XrtComboBoxP_h
#define _XrtComboBoxP_h

/* DAM 
#include <Xm/RowColumnP.h>
*/
#include "XrtFldManagerP.h"
#include "XrtComboBox.h"
#include "arrow.h"

#ifdef XRTCOMBO_C
static char	sccsid_h_combop[] = "@(#)XrtComboBoxP.h	2.2	00/03/21	KL Group Inc.";
#endif

/*
 * Offset macros for Combo part instance in XrtCombo.c
 */
#define GetComboImpl(w)	(&(XmField(w, xrtcombo_offsets, \
								   XmXrtComboBox, combo, XrtComboImpl)))
#define XmXrtComboBoxIndex	(XmXrtFldManagerIndex + 1)
extern XmOffsetPtr 			xrtcombo_offsets;


typedef struct xrtcombo_impl XrtComboImpl;

struct xrtcombo_impl {
    Widget widget;
    /* resources */
    Widget 				arrow; /* XmNxrtComboArrow */
	WidgetClass         combo_arrow_class; /* XmNxrtComboArrowClass */
	XrtFldArrowType		arrow_type; /* XmNxrtComboArrowType */
	Widget 				field; /* XmNxrtComboField */
    WidgetClass	        combo_field_class; /* XmNxrtComboFieldClass */
	XrtFldFieldType		field_type; /* XmNxrtComboFieldType */
	Dimension			spacing; /* xmNxrtComboSpacing */

	/* private */
    Widget              popup_shell;
	GC					gc;
	GC					normal_gc;
	GC 					insensitive_gc;
	Pixel				current_bg;
	Pixel				current_fg;
	Pixmap				arrow_pixmap;
	Pixmap				arrow_mask;
    String				search_string;	
    int 				visible_item_count;
    XtWidgetGeometry    fieldGeo;
    XtWidgetGeometry    arrowGeo;
    Boolean             search_highlight;
    Boolean             menu_displayed;
    XtOrderProc         insert_position;
};

typedef struct {
    XtPointer			extension;
} XmXrtComboBoxClassPart;

/*
 * Full class record declaration
 */
typedef struct _XmXrtComboBoxClassRec {
    CoreClassPart			core_class;
    CompositeClassPart		composite_class;
    ConstraintClassPart		constraint_class;
    XmManagerClassPart		manager_class;
    XmXrtFldManagerClassPart	geometry_class;
    XmXrtComboBoxClassPart	combo_class;
} XmXrtComboBoxClassRec;

externalref XmXrtComboBoxClassRec xmXrtComboBoxClassRec;

/*  
 *	The ComboBox instance record  
 */
typedef struct _XmXrtComboBoxPart {
	XrtComboImpl		combo;
} XmXrtComboBoxPart;

/*
 * Full instance record declaration
 */
typedef struct _XmXrtComboBoxRec {
    CorePart			core;
    CompositePart		composite;
    ConstraintPart		constraint;
    XmManagerPart		manager;
    XmXrtFldManagerPart	geometry;
    XmXrtComboBoxPart	combo;
} XmXrtComboBoxRec;
#if !defined(XmNxrtBaseline)
#define XmNxrtBaseline "xrtBaseline"
#endif
#define XRTFLD_ARROW_CLASS xmArrowButtonWidgetClass
#endif /* _XrtComboBoxP_h */
