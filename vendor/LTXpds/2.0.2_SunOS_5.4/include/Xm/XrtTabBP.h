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

#ifndef _XrtTabBP_h
#define _XrtTabBP_h

#include <stdio.h>
#include <Xm/Xm.h>
#include <Xm/XmP.h>
#include <Xm/LabelP.h>
#include <Xm/PushBP.h>
#include "XrtTabB.h"

#ifndef SRC
#include "crypt.h"
#endif

/* int form of XPoint */
typedef struct 
{
	int x, y;
} Point;

extern XRectangle *xrtgear_CvtXRect(XRectangle *rect);

#ifndef __STDC__
#define const
#endif

#ifdef XRTTAB_BUTTON_C
static char	sccsid_h_tab_button[] = "@(#)XrtTabBP.h	4.2 00/03/21    KL Group Inc.";
#endif

/*
 * Constant for the tab button part index and the offset record
 * pointer definition.
 */
#define XmXrtTabButtonIndex (XmPushButtonIndex + 1)

typedef int (*XrtGearGetTabStateProc)( Widget w);
/*
 * New fields for the TabButton widget class record
 */
typedef struct {
	XrtGearGetTabStateProc tab_state;
	/*
	XtWidgetProc border_highlight;
	XtWidgetProc border_unhighlight;
    */
	XtPointer extension;
} XrtTabButtonClassPart;

/*
 * Full class record declaration
 */
typedef struct _XmXrtTabBClassRec {
    CoreClassPart core_class;
    XmPrimitiveClassPart primitive_class;
    XmLabelClassPart  label_class;
    XmPushButtonClassPart pushbutton_class;
    XrtTabButtonClassPart tab_button_class;
} XmXrtTabButtonClassRec;
externalref XmXrtTabButtonClassRec xmXrtTabButtonClassRec;

/*  
 *	The Tab Button instance record  
 */
typedef struct _XmXrtTabButtonPart {
/* resources */
	Pixmap pixmap; /* XmNxrtGearLabelPixmap */
    Pixmap clip_mask; /* XmNxrtGearMask */
	int corner_percent; /* XmNxrtGearCornerPercent */
	Dimension corner_size; /* XmNxrtGearCornerSize */
	XrtGearType label_type;	/* XmNxrtTabLabelType */
	XrtGearAnchorSide anchor_side;	/* XmNxrtTabJoinSide */
	XrtGearRotation pixmap_rotation; /* XmNxrtTabPixmapRotation */
	XrtGearRotation string_rotation; /* XmNxrtTabStringRotation */
	XrtGearStyle tab_style; 	/* XmNxrtTabStyle */
	Dimension layout_spacing; /* XmNxrtTabLayoutSpacing */
	XrtGearStringLayout string_layout; /* XmNxrtTabStringLayout */
#ifndef SRC
	KEY_VARIABLE;
	LOCK_VARIABLE;
#endif
/* PushButton private resource */
	Boolean initialized;
/* TabButton private data */
	XRectangle TextRect;
	XRectangle PixmapRect;
	XRectangle TextUpRect;
	XRectangle PixmapUpRect;
	XRectangle PreferedRect;
	XRectangle TextPixmapRect;
	XRectangle ShapeRect;
	XRectangle DrawingRect;
	XRectangle TextDrawingRect;
	XRectangle PixmapDrawingRect;
	Pixmap display_pixmap;
	GC text_gc;
    GC mask_gc;
	unsigned int mask;
	Dimension border;
	Dimension calculated_corner_size;
	Dimension set_height;
	Dimension set_width;
	unsigned int depth;
	Boolean debug;
	Boolean shaped;
} XmXrtTabButtonPart;

/*
 * Full instance record declaration
 */
typedef struct _XmXrtTabBRec {
    CorePart		core;
    XmPrimitivePart	primitive;
    XmLabelPart         label;
    XmPushButtonPart    pushbutton;
    XmXrtTabButtonPart 	tab_button_part;

} XmXrtTabBRec;

/* private resource */
#define XmNxrtGearTabBInitialized "xrtGearInitialized"
#define XmCXrtGearTabBInitialized "XrtGearInitialized"

#ifndef IS_VALID_PIXMAP
#define IS_VALID_PIXMAP(p) ( p != XmUNSPECIFIED_PIXMAP && p != 0)
#endif
/* Macros to access the resource values */
#define Tab_CorePart(w,field,type) \
          XmField(w,xrtgear_tabb_offsets,Core,field,type)
#define Tab_PrimPart(w,name,type) \
          XmField(w,xrtgear_tabb_offsets,XmPrimitive,name,type)
#define Tab_LabPart(w,name,type) \
          XmField(w,xrtgear_tabb_offsets,XmLabel,name,type)
#define Tab_PushPart(w,name,type) \
          XmField(w,xrtgear_tabb_offsets,XmPushButton,name,type)
#define Tab_Mask(w) \
          XmField( w, xrtgear_tabb_offsets,XmXrtTabButton,clip_mask,Pixmap)
#define Tab_Part(w,name,type) \
          XmField(w,xrtgear_tabb_offsets,XmXrtTabButton,name,type)
#define Tab_PartPtr(w) \
          (&(Tab_Part(w,pixmap,XmXrtTabButtonPart)))
#define Tab_Pixmap(w) \
          (IS_VALID_PIXMAP(Tab_Part(w,pixmap,Pixmap))? \
          Tab_Part(w,pixmap,Pixmap) : Tab_LabPart(w,pixmap,Pixmap))
#define Tab_LabelType(w) \
          XmField( w, xrtgear_tabb_offsets,XmXrtTabButton,label_type,XrtGearType)
#define Tab_JoinSide(w) \
          XmField( w,xrtgear_tabb_offsets,XmXrtTabButton,anchor_side,XrtGearAnchorSide)
#define Tab_AnchorSide(w) \
          XmField( w,xrtgear_tabb_offsets,XmXrtTabButton,anchor_side,XrtGearAnchorSide)
#define Tab_PixmapRotation(w) \
          XmField(w,xrtgear_tabb_offsets,XmXrtTabButton,pixmap_rotation,XrtGearRotation)
#define Tab_StringRotation(w) \
          XmField(w,xrtgear_tabb_offsets,XmXrtTabButton,string_rotation,XrtGearRotation)
#define Tab_Style(w) \
          XmField(w,xrtgear_tabb_offsets,XmXrtTabButton,tab_style,XrtGearStyle)
#define Tab_LayoutSpacing(w) \
          XmField(w,xrtgear_tabb_offsets,XmXrtTabButton,layout_spacing,Dimension)
#define Tab_StringLayout(w) \
          XmField(w,xrtgear_tabb_offsets,XmXrtTabButton,string_layout,XrtGearStringLayout)
#define Tab_CornerPercent(w) \
          XmField(w,xrtgear_tabb_offsets,XmXrtTabButton,corner_percent,int)
#define Tab_CornerSize(w) \
          XmField(w,xrtgear_tabb_offsets,XmXrtTabButton,corner_size,Dimension)
#define Lab_Resource(w,name,type) \
          XmField(w,xrtgear_tabb_offsets,XmLabelWidget,name,type)

#define  TabBPart(w) \
      ((XmXrtTabButtonPart *)&Tab_Part(w,pixmap,XtCallbackList))

#endif /* _TabBP_h */
/* DO NOT INSERT ANYTHING AFTER THIS LINE. */

