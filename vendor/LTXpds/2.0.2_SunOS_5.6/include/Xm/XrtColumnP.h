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

#ifndef  _XmXrtColumnP_h_
#define _XmXrtColumnP_h_

#include <X11/IntrinsicP.h>
#include <X11/ObjectP.h>
#include "XrtGearString.h"
#include "XrtColumn.h"
#include "XrtColumnI.h"

#ifdef NDEBUG
static char columnp_sccsid_h[] = "@(#)XrtColumnP.h	4.2	00/03/21	KL Group Inc.";
#endif

typedef struct _XmXrtColumnClassPart
{
   caddr_t extension;
} XmXrtColumnClassPart;

typedef struct _XmXrtColumnClassRec {
    ObjectClassPart          object_class;
    XmXrtColumnClassPart     column_class;
} XmXrtColumnClassRec;

externalref XmXrtColumnClassRec xmXrtColumnClassRec;

/*
 *	The XrtColumn instance record
*/

typedef struct _XrtColumnImpl {
    /* Resources */
	XmFontList			fontlist;		 /* XmNfontList */
	XmFontList			fontlist_selected; /* XmNxrtGearFontListSelected */
	Pixel				foreground;		 /* XmNforeground */
    Pixel				background;		 /* XmNbackground */
	Boolean				editable;	 	 /* XmNeditable */
	Dimension			height;			 /* XmNheight */
	XrtGearObject 		label;			 /* XmNxrtGearObject */
	XrtGearAlignment   	label_alignment; /* XmNxrtGearLabelAlignment */
	Dimension			margin_left; 	 /* XmNxrtGearMarginLeft */
	Dimension			margin_right;	 /* XmNxrtGearMarginRight */
	XrtGearAlignment 	node_alignment;  /* XmNxrtGearNodeAlignment */
	XtCallbackList		resize_callback; /* XmNxrtGearResizeCallback */
	Boolean				selected;		 /* XmNxrtGearSelected */
	Dimension   		width;			 /* XmNwidth */
	Dimension			width_maximum;   /* XmNxrtGearWidthMaximum */
	Dimension			width_minimum;   /* XmNxrtGearWidthMinimum */
	XrtGearSizingPolicy width_policy;	 /* XmNxrtGearWidthSizingPolicy */
	int			 		width_preferred; /* XmNxrtGearWidthPreferedCount */
	XrtGearColumnResizePolicy
	                    width_resize;    /* XmNxrtGearWidthResizePolicy */
	Position			x; 				 /* XmNx */
	/* private resources */
	XrtGearObject		widest_node_list;
	Dimension			widest_node_width;
	Dimension		   	label_width;
	RepaintMask			repaint_mask;
    GC           		foreground_gc;
    GC                  background_gc;
	Widget				w;				/* back pointer to column widget */
} XrtColumnImpl;

typedef struct _XmXrtColumnPart
{
	XrtColumnImpl			impl;
} XmXrtColumnPart;

typedef struct _XmXrtColumnRec
{
    ObjectPart          object;
	XmXrtColumnPart		column;
} XmXrtColumnRec;

#define XrtColumn_IMPL(w)	&((XmXrtColumnRec *) (w))->column.impl

typedef Widget XrtColumnObject;

extern Boolean xrtgear_column_addToParent(Widget parent, Widget child);
extern Boolean xrtgear_column_removeFromParent(Widget child);

#endif  /* _XmXrtColumn_h_ */

