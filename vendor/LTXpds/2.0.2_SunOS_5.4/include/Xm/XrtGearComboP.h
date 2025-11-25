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

#ifndef _XrtGearComboP_h
#define _XrtGearComboP_h
#include <stdio.h>
#include <Xm/RepType.h>
#include <Xm/TextFP.h>
#include "XrtManagerP.h"
#include "XrtGearCombo.h"
#include "../field/arrow.h"
#include "util.h"


#if defined(NDEBUG)
static char	sccsid_h_gear_combo[] = "@(#)XrtGearComboP.h	4.2	00/03/21	KL Group Inc.";
#endif
extern XmOffsetPtr          xrtgear_combo_offsets;
#define GetComboImpl(w) \
(&(XmField(w,xrtgear_combo_offsets,XmXrtGearCombo,combo,\
		   XrtGearComboImpl)))
#define CompositeImpl(w,name,type) \
XmField(w,xrtgear_combo_offsets,Composite,name,type)
#define CompositeChildren(w) \
CompositeImpl(w,children,WidgetList)
#define CompositeNumChildren(w) \
CompositeImpl(w,num_children,Cardinal)
#define ComboManagerPart(w,name,type) \
XmField(w,xrtgear_combo_offsets,XmManager,name,type)
#define ComboStringDirection(w) \
ComboManagerPart(w,string_direction,XmStringDirection)
#define ComboForeground(w) \
ComboManagerPart(w,foreground,XmStringDirection)
#define GetGearComboImpl(w) GetComboImpl(w)
#define XmXrtGearComboIndex	(XmXrtManagerIndex + 1)

/*
 * This are common marcos.
 */
#ifndef XmNxrtBaseline
#define XmNxrtBaseline "xrtBaseline"
#endif
#define XRTGEAR_ARROW_CLASS xmDrawnButtonWidgetClass
/*
 * The instance part is common to combo field
 * and gear implementation.
 */
typedef struct xrtcombo_impl {

    /* resources */
    Widget              arrow;  /* xxxArrow (C)  */
    WidgetClass         combo_arrow_class; /* xxxArrowClass (G)*/
	Widget              field; /* xxxComboField (G)*/
    WidgetClass			combo_field_class; /* xxxComboFieldClass (C) */
	Dimension			spacing; /* xxxArrowSpacing (CSG) */
	unsigned char 		arrow_type; /* xxxArrowType (CSG) */
	Widget				dummy;		/* ??? */
    int                 pick_list_index; /* xxxPickListIndex (CSG) */
    String 				*pick_list; /* xxxPickList (CSG) */
    XtCallbackList	    menu_callback; /*  */
    XrtGearMenuAlignment	menu_alignment;
    XrtGearSearchPolicy	search_policy;  /* xxxSearchPolicy (CSG) */
    Widget              menu_list; /* xxxGearMenuList. */
	int                 debug; /*xxxGearDebug. */
    int 				visible_item_count; /* xxxGearVisibleItemCount (CSG)*/
	Boolean				auto_complete; /* xxxGearAutoComplete */
	/* XmTextField resources. */
	String              value;
	wchar_t             *wc_value;
	Dimension           margin_height;
	Dimension           margin_width;
	XmTextPosition      cursor_position;
	short               columns;
	int                 max_length;
	int                 blink_rate;
	XmFontList          font_list;
	XtPointer           selection_array;
	int                 selection_array_count;
	Boolean             resize_width;
	Boolean             pending_delete;
	Boolean             editable;
	Boolean             cursor_position_visible;
	Boolean             verify_bell;
	int                 threshold;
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

    XtWidgetGeometry    fieldGeo;
    XtWidgetGeometry    arrowGeo;
    Boolean             search_highlight;
    Boolean             menu_displayed;
	XmTextPosition		text_reset_position;
} XrtComboImpl, XrtGearComboImpl;

typedef struct {
    XtPointer			extension;
} XmXrtGearComboClassPart;

/*
 * Full class record declaration
 */
typedef struct _XmXrtGearComboClassRec {
    CoreClassPart			core_class;
    CompositeClassPart		composite_class;
    ConstraintClassPart		constraint_class;
    XmManagerClassPart		manager_class;
    XmXrtManagerClassPart	geometry_class;
    XmXrtGearComboClassPart	combo_class;
} XmXrtGearComboClassRec;

externalref XmXrtGearComboClassRec xmXrtGearComboClassRec;

/*
 *	The ComboBox instance record
 */
typedef struct _XmXrtGearComboPart {
	XrtComboImpl		combo;
} XmXrtGearComboPart, XmXrtComboBoxPart;

/*
 * Full instance record declaration
 */
typedef struct _XmXrtGearComboRec {
    CorePart			core;
    CompositePart		composite;
    ConstraintPart		constraint;
    XmManagerPart		manager;
    XmXrtManagerPart	geometry;
    XmXrtGearComboPart	combo;
} XmXrtGearComboRec;

#ifdef XRTGEAR_RELEASE
XrtComboImpl *xrtgear_getComboImpl( Widget w);
#endif /* XRTGEAR_RELEASE */

#endif /* _XrtGearComboP_h */
