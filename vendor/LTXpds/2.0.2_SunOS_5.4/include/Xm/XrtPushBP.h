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

#ifndef _XrtPushBP_h
#define _XrtPushBP_h

#include <stdio.h>
#include <Xm/Xm.h>
#include <Xm/XmP.h>
#include <Xm/LabelP.h>
#include <Xm/PushBP.h>

#ifndef SRC
#	include "crypt.h"
#endif
#include "XrtPushB.h"

/* int form of XPoint */
typedef struct 
{
	int x, y;
} Point;

extern XRectangle *xrtgear_CvtXRect(XRectangle *rect);

#ifndef __STDC__
#define const
#endif

#ifdef XRTPUSH_BUTTON_C
static char	sccsid_h_push_button[] = "@(#)XrtPushBP.h	4.2 00/03/21    KL Group Inc.";
#endif

/*
 * Constant for the pushb button part index and the offset record
 * pointer definition.
 */
#define XmXrtPushButtonIndex (XmPushButtonIndex + 1)

/*
 * New fields for the PushButton widget class record
 */
typedef struct {
	XtWidgetProc border_highlight;
	XtWidgetProc border_unhighlight;
	XtPointer extension;
} XrtPushButtonClassPart;

/*
 * Full class record declaration
 */
typedef struct _XmXrtPushBClassRec {
    CoreClassPart core_class;
    XmPrimitiveClassPart primitive_class;
    XmLabelClassPart  label_class;
    XmPushButtonClassPart pushbutton_class;
    XrtPushButtonClassPart push_button_class;
} XmXrtPushButtonClassRec;

externalref XmXrtPushButtonClassRec xmXrtPushButtonClassRec;

/*  
 *	The Push Button instance record  
 */
typedef struct _XmXrtPushButtonPart {
/* resources */
	Pixmap pixmap;					   /* XmNxrtGearLabelPixmap */
    Pixmap arm_pixmap;                 /* XmNxrtGearArmPixmap */
	XrtGearType label_type;			   /* XmNxrtGearLabelType */
    Pixmap mask;            		   /* XmNxrtGearMask */
    Pixmap arm_mask;            	   /* XmNxrtGearArmMask */
	XrtGearRotation pixmap_rotation;   /* XmNxrtGearPixmapRotation */
	XrtGearRotation string_rotation;   /* XmNxrtGearStringRotation */
	Dimension layout_spacing; 		   /* XmNxrtGearLayoutSpacing */
	XrtGearStringLayout string_layout; /* XmNxrtGearStringLayout */
	Boolean active;					   /* XmNxrtGearActive */	
/* PushButton private resource */
	Boolean initialized;
    Pixmap unarm_pixmap;
#ifndef SRC
	KEY_VARIABLE;
	LOCK_VARIABLE;
#endif
/* PushButton private data */
	XRectangle TextRect;
	XRectangle PixmapRect;
	XRectangle TextUpRect;
	XRectangle PixmapUpRect;
	XRectangle PreferedRect;
    XRectangle TextPixmapRect;
    XRectangle DrawingRect;
    unsigned int geometry_mask;
	Pixmap display_pixmap;
	GC text_gc;
    GC mask_gc;
    GC arm_mask_gc;
	GC background_menu_gc;
	Boolean is_menu_gc;
	Dimension set_height;
	Dimension set_width;
	unsigned int depth;
} XmXrtPushButtonPart;

/*
 * Full instance record declaration
 */
typedef struct _XmXrtPushBRec {
    CorePart		core;
    XmPrimitivePart	primitive;
    XmLabelPart         label;
    XmPushButtonPart    pushbutton;
    XmXrtPushButtonPart 	push_button_part;

} XmXrtPushBRec;

/* private resource */
#define XmNxrtGearUnarmPixmap      "xrtGearUnarmPixmap"
#define XmCXrtGearUnarmPixmap      "XrtGearUnarmPixmap"
#define XmNxrtGearPushBInitialized "xrtGearInitialized"
#define XmCXrtGearPushBInitialized "XrtGearInitialized"

/* Define for change flags. */
#define APPEARANCE_CHANGE (1<<0)
#define GEOMETRY_CHANGE (1<<1)

#ifndef IS_VALID_PIXMAP
#define IS_VALID_PIXMAP(p) ( p != XmUNSPECIFIED_PIXMAP && p != 0)
#endif

/* Macros to access the resource values */
#define Push_CorePart(w,field,type) \
      XmField(w,xrtgear_pushb_offsets,Core,field,type)
#define Push_PrimPart(w,name,type) \
      XmField(w,xrtgear_pushb_offsets,XmPrimitive,name,type)
#define Push_LabPart(w,name,type) \
      XmField(w,xrtgear_pushb_offsets,XmLabel,name,type)
#define Push_Part(w,name,type) \
      XmField(w,xrtgear_pushb_offsets,XmPushButton,name,type)
#define PushPart(w,name,type) \
      XmField(w,xrtgear_pushb_offsets,XmXrtPushButton,name,type)
#define PushPartPtr(w) \
      (&(PushPart(w,pixmap,XmXrtPushButtonPart)))
#define PushPixmap(w) \
      (IS_VALID_PIXMAP(PushPart(w,pixmap,Pixmap))? \
      PushPart(w,pixmap,Pixmap) : Push_LabPart(w,pixmap,Pixmap))
#define SetPushPixmap(w) \
      (IS_VALID_PIXMAP(PushPart(w,pixmap,Pixmap))? \
      &PushPart(w,pixmap,Pixmap) : &Push_LabPart(w,pixmap,Pixmap))
#define PushArmPixmap(w) \
      (IS_VALID_PIXMAP(PushPart(w,arm_pixmap,Pixmap))? \
      PushPart(w,arm_pixmap,Pixmap) : Push_Part(w,arm_pixmap,Pixmap))
#define PushLabelType(w) \
      XmField( w, xrtgear_pushb_offsets,XmXrtPushButton,label_type,XrtGearType)
#define PushMask(w) \
      XmField(w,xrtgear_pushb_offsets,XmXrtPushButton,mask,Pixmap)
#define PushArmMask(w) \
      XmField(w,xrtgear_pushb_offsets,XmXrtPushButton,arm_mask,Pixmap)
#define PushPixmapRotation(w) \
      XmField(w,xrtgear_pushb_offsets,XmXrtPushButton,pixmap_rotation,XrtGearRotation)
#define PushStringRotation(w) \
      XmField(w,xrtgear_pushb_offsets,XmXrtPushButton,string_rotation,XrtGearRotation)
#define PushLayoutSpacing(w) \
      XmField(w,xrtgear_pushb_offsets,XmXrtPushButton,layout_spacing,Dimension)
#define PushStringLayout(w) \
      XmField(w,xrtgear_pushb_offsets,XmXrtPushButton,string_layout,XrtGearStringLayout)
#define Lab_Resource(w,name,type) \
      XmField(w,xrtgear_pushb_offsets,XmLabelWidget,name,type)

#endif /* _PushBP_h */
/* DO NOT INSERT ANYTHING AFTER THIS LINE. */

