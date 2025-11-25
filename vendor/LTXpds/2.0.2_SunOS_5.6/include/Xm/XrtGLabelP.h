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

#ifndef _XrtGLabelBP_h
#define _XrtGLabelBP_h

#include <stdio.h>
#include <Xm/Xm.h>
#include <Xm/XmP.h>
#include <Xm/LabelP.h>

#ifndef SRC
#	include "crypt.h"
#endif
#include "XrtGLabel.h"

/* int form of XPoint */
typedef struct 
{
	int x, y;
} Point;

extern XRectangle *xrtgear_CvtXRect(XRectangle *rect);

#ifndef __STDC__
#define const
#endif

#ifdef XRTGLABEL_BUTTON_C
static char	sccsid_h_glabel_button[] = "@(#)XrtGLabelP.h	4.2 00/03/21    KL Group Inc.";
#endif

/*
 * Constant for the glabel part index and the offset record
 * pointer definition.
 */
#define XmXrtGLabelIndex (XmLabelIndex + 1)

/*
 * New fields for the GLabel widget class record
 */
typedef struct {
	XtWidgetProc border_highlight;
	XtWidgetProc border_unhighlight;
	XtPointer extension;
} XrtGLabelClassPart;

/*
 * Full class record declaration
 */
typedef struct _XmXrtLblClassRec {
    CoreClassPart core_class;
    XmPrimitiveClassPart primitive_class;
    XmLabelClassPart  label_class;
    XrtGLabelClassPart glabel_class;
} XmXrtGLabelClassRec;

externalref XmXrtGLabelClassRec xmXrtGLabelClassRec;

/*  
 *	The Label instance record  
 */
typedef struct _XmXrtGLabelPart {
/* resources */
	Pixmap pixmap;					   /* XmNxrtGearLabelPixmap */
    XrtGearBorderType border_type;     /* XmNxrtGearBorderType */
	XrtGearType label_type;			   /* XmNxrtGearLabelType */
    Pixmap mask;                       /* XmNxrtGearMask */
	XrtGearRotation pixmap_rotation;   /* XmNxrtGearPixmapRotation */
	XrtGearRotation string_rotation;   /* XmNxrtGearStringRotation */
	Dimension layout_spacing; 		   /* XmNxrtGearLayoutSpacing */
	XrtGearStringLayout string_layout; /* XmNxrtGearStringLayout */
/* private resources */
	Boolean initialized;
#ifndef SRC
	KEY_VARIABLE;
	LOCK_VARIABLE;
#endif
/* Label private data */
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
    GC border_gc;
    GC mask_gc;
	Dimension set_height;
	Dimension set_width;
	unsigned int depth;
} XmXrtGLabelPart;

/*
 * Full instance record declaration
 */
typedef struct _XmXrtGLabelRec {
    CorePart		core;
    XmPrimitivePart	primitive;
    XmLabelPart         label;
    XmXrtGLabelPart 	glabel_part;

} XmXrtGLabelRec;

/* private resource */
#define XmNxrtGearGLabelInitialized "xrtGearInitialized"
#define XmCXrtGearGLabelInitialized "XrtGearInitialized"

/* Define for change flags. */
#define APPEARANCE_CHANGE (1<<0)
#define GEOMETRY_CHANGE (1<<1)

#ifndef IS_VALID_PIXMAP
#define IS_VALID_PIXMAP(p) ( p != XmUNSPECIFIED_PIXMAP && p != 0)
#endif

/* Macros to access the resource values */
#define Lab_CorePart(w,field,type) \
      XmField(w,xrtgear_glabel_offsets,Core,field,type)
#define Lab_PrimPart(w,name,type) \
      XmField(w,xrtgear_glabel_offsets,XmPrimitive,name,type)
#define Lab_Part(w,name,type) \
      XmField(w,xrtgear_glabel_offsets,XmLabel,name,type)
#define LabPart(w,name,type) \
      XmField(w,xrtgear_glabel_offsets,XmXrtGLabel,name,type)
#define LabPartPtr(w) \
      (&(LabPart(w,pixmap,XmXrtGLabelPart)))
#define LabPixmap(w) \
      (IS_VALID_PIXMAP(LabPart(w,pixmap,Pixmap))? \
      LabPart(w,pixmap,Pixmap) : Lab_Part(w,pixmap,Pixmap))
#define LabBorderType(w) \
      XmField(w, xrtgear_glabel_offsets,XmXrtGLabel,border_type,XrtGearBorderType)
#define LabLabelType(w) \
      XmField( w, xrtgear_glabel_offsets,XmXrtGLabel,label_type,XrtGearType)
#define LabMask(w) \
      XmField( w, xrtgear_glabel_offsets,XmXrtGLabel, mask, Pixmap)
#define LabPixmapRotation(w) \
      XmField(w,xrtgear_glabel_offsets,XmXrtGLabel,pixmap_rotation,XrtGearRotation)
#define LabStringRotation(w) \
      XmField(w,xrtgear_glabel_offsets,XmXrtGLabel,string_rotation,XrtGearRotation)
#define LabLayoutSpacing(w) \
      XmField(w,xrtgear_glabel_offsets,XmXrtGLabel,layout_spacing,Dimension)
#define LabStringLayout(w) \
      XmField(w,xrtgear_glabel_offsets,XmXrtGLabel,string_layout,XrtGearStringLayout)
#define Lab_Resource(w,name,type) \
      XmField(w,xrtgear_glabel_offsets,XmLabelWidget,name,type)
#endif /* _GLabelBP_h */
/* DO NOT INSERT ANYTHING AFTER THIS LINE. */

