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

#ifndef _XrtProgressP_h
#define _XrtProgressP_h

/* Unix specific */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#ifdef __VMS
#include <time.h>
#endif

/* Motif and Xt spcecific. */
#include <X11/IntrinsicP.h>
#include <X11/CoreP.h>
#include <X11/CompositeP.h>
#include <X11/ConstrainP.h>
#include <Xm/XmStrDefs.h>
#include <Xm/RepType.h>
#include <Xm/ManagerP.h>  /* Superclass header file */
#include <Xm/ScrollBarP.h> 
#include <Xm/DrawingAP.h>
#include <Xm/ScrolledW.h>
#include "object.h"
/* These are project specific */
#include "draw.h"
#include "canon.h"
#include "util.h"
#include "XrtProgress.h"

#ifndef SRC
#   include "crypt.h"
#endif

/* preferred height of the bar area of the widget (if it's not an icon) */
#define PREFERRED_BAR_HEIGHT 20
/* Preferred width of a discrete bar chunk */
#define PREFERRED_DISCRETE_BAR_WIDTH 14
/* Preferred width of a bar */
#define PREFERRED_BAR_WIDTH 160

#ifndef __STDC__
#define const
#endif

#ifdef _XrtProgress_c_
#ifdef NDEBUG
static char	sccsid_progressPh[] = "@(#)XrtProgressP.h	4.2 00/03/21    KL Group Inc.";
#endif
#endif

/*
 * Constant for part index and the offset record pointer definition.
 */
#define XmXrtProgressIndex (XmPrimitiveIndex + 1)
extern XmOffsetPtr xrtgear_clip_offsets;

/*
 * No new fields for the Progress widget class record
 */
typedef struct {
  XtPointer extension;
} XrtProgressClassPart;

/*
 * Full class record declaration
 */
typedef struct _XmXrtProgressClassRec {
	CoreClassPart core_class;
	XmPrimitiveClassPart primitive_class;
	XrtProgressClassPart progress_class;
} XmXrtProgressClassRec;
externalref XmXrtProgressClassRec xmXrtProgressClassRec;

/*
 *	The Progress Widget instance record  
 */
typedef struct _XmXrtProgressPart {
	/* Progress resources */
	Pixel				bar_color;
	int					bar_count;
	Dimension           bar_spacing;
	Boolean				double_buffer;
	XmFontList          fontlist;
	XrtGearIcon         icon;
	XmString            label;
	XrtGearAlignment    label_alignment;
	String              label_format;
	XtCallbackList      label_format_callback;
	Boolean             label_show;
	Dimension           margin_height;
	Dimension           margin_width;
    int                 maximum;
    int                 minimum;
	XtCallbackList      progress_callback;
    unsigned long       progress_timeout;
	XrtGearProgressType progress_type;
	Boolean				recompute_size;
	int                 value;
    double              value_percent;
#ifndef SRC
	KEY_VARIABLE;
	LOCK_VARIABLE;
#endif

	/*
	 * Progress private data
	 */
	Widget w; /* Back pointer to Widget */
	Boolean clear_exposed_area;
	int mask;
	Window window; /* copy of the widget window; this is used in
					  conjunction with the render pixmap */
	Pixmap render_buffer; /* pixmap used in double buffering */
	GC foreground_gc;
	GC background_gc;
	GC bar_gc;

	XtIntervalId progress_interval_id;
	XtIntervalId callback_interval_id;
	XtIntervalId redisplay_interval_id;
	time_t		 start_time;
	
	XrtGearObject str_obj;
	Dimension label_width;
	Dimension label_height;

	/*
	 * Layout information
	 */
	Dimension icon_width;
	Dimension icon_height;
	int bar_width;
	int bar_height;
	XrtGearObject location_list;

	Dimension preferred_height;
	Dimension preferred_width;
} XmXrtProgressPart;

/*
 * Full instance record declaration
 */
typedef struct _XmXrtProgressRec {
  CorePart		     core;
  XmPrimitivePart    primitive;
  XmXrtProgressPart  progress;
} XmXrtProgressRec;

/* Macro to access the core class values */
#define progressCore_Part(w,name,type) \
XmField(w,xrtgear_progress_offsets,Core,name,type)
#define ProgressCore_Part(w,name,type) progressCorePart(w,name,type)

/* Macros to access the primitive part values */
#undef Prim_Part
#define Prim_Part(w,name,type) \
XmField(w,xrtgear_progress_offsets,Primitive,name,type)
#define ProgressPrim_Part(w,name,type) Prim_Part(w,name,type)

/* Macros to access macros the resource values */
#define Progress_Part(w,name,type) \
(XmField(w,xrtgear_progress_offsets,XmXrtProgress,name,type))
#define ProgressPart(w) ((XmXrtProgressPart *)&Progress_Part(w,bar_color,int))

#define  Progress_ChangeMask(w) \
Progress_Part(w,mask,unsigned int)

#endif /* _XrtProgressP_h */
/* DON'T ADD ANYTHING AFTER THIS #endif */
