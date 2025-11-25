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

#ifndef _XrtToggleBP_h
#define _XrtToggleBP_h

#include <stdio.h>
#include <Xm/Xm.h>
#include <Xm/XmP.h>
#include <Xm/LabelP.h>
#include <Xm/RowColumnP.h>
#include <X11/ShellP.h>

#ifndef SRC
#	include "crypt.h"
#endif
#include <Xm/ToggleBP.h>
#include "XrtToggleB.h"

/* int form of XPoint */
typedef struct 
{
	int x, y;
} Point;

extern XRectangle *xrtgear_CvtXRect(XRectangle *rect);

#ifndef __STDC__
#define const
#endif

#ifdef XRTTOGGLE_BUTTON_C
static char	sccsid_h_toggle_button[] = "@(#)XrtToggleBP.h	4.2 00/03/21    KL Group Inc.";
#endif

/*				  
 * Constant for the toggle button part index and the offset record
 * pointer definition.
 */
#define XmXrtToggleButtonIndex (XmToggleButtonIndex + 1)

/*
 * New fields for the ToggleButton widget class record
 */
typedef struct {
	XtWidgetProc border_highlight;
	XtWidgetProc border_unhighlight;
	XtPointer extension;
} XrtToggleButtonClassPart;

/*
 * Full class record declaration
 */
typedef struct _XmXrtTogBClassRec {
    CoreClassPart core_class;
    XmPrimitiveClassPart primitive_class;
    XmLabelClassPart  label_class;
    XmToggleButtonClassPart togglebutton_class;
    XrtToggleButtonClassPart toggle_button_class;
} XmXrtToggleButtonClassRec;

externalref XmXrtToggleButtonClassRec xmXrtToggleButtonClassRec;

/*  
 *	The Toggle Button instance record  
 */
typedef struct _XmXrtToggleButtonPart {
/* resources */
	XrtGearIndicator indicator; /* XmNxrtGearIndicator        */
	int state;                 /* XmNxrtGearstate            */
    int num_states;            /* XmNxrtGearNumStates        */
    XtCallbackList state_callback; /* XmNxrtGearStateChangedCallback */
    XrtGearIndicatorPixmapList indicator_pixmap;/*XmNxrtGearIndicatorPixmapList*/
    XrtGearIndicatorMaskList indicator_mask;/* XmNxrtGearIndicatorMaskList */
	Pixel select_color;        /* XmNxrtGearSelectColor      */
	Pixel unselect_color;      /* XmNxrtGearUnselectColor    */
/* PushButton private resource */
	Boolean initialized;
#ifndef SRC
	KEY_VARIABLE;
	LOCK_VARIABLE;
#endif
/* ToggleButton private data */
	XRectangle TextRect;
	XRectangle IndicatorRect;
	XRectangle PixmapRect;
	XRectangle PreferedRect;
    XRectangle TextPixmapRect;
    XRectangle DrawingRect;
    GC *pixmap_gc;
	GC text_gc;
    GC indicator_set_gc;
    GC indicator_unset_gc;
    GC indicator_indeterminate_gc;
    int num_pixmaps;
    int num_masks;
    Boolean isInitial;
    Dimension indicator_shadow;
	unsigned int depth;
	Boolean in_menu;
	Boolean begin_called;
} XmXrtToggleButtonPart;

/*
 * Full instance record declaration
 */
typedef struct _XmXrtToggleBRec {
    CorePart		core;
    XmPrimitivePart	primitive;
    XmLabelPart     label;
    XmToggleButtonPart    togglebutton;
    XmXrtToggleButtonPart   toggle_button_part;
} XmXrtToggleBRec;

/* private resource */
#define XmNisInitial "isInitial"
#define XmCIsInitial "IsInitial"
#define XmNxrtGearToggleBInitialized "xrtGearInitialized"
#define XmCXrtGearToggleBInitialized "XrtGearInitialized"

/* Define for change flags. */
#define APPEARANCE_CHANGE (1<<0)
#define GEOMETRY_CHANGE (1<<1)

/* Some handy macros. 
 */
#define INDICATOR_SHADOW_PERCENT 0.20
#define POINT_PERCENTAGE 0.30
#define NUM_POINTS 6
#define NUM_CHECKPOINTS 5
#define CHECKMARK_PERCENTAGE1 0.25
#define CHECKMARK_PERCENTAGE2 0.35
#define CHECKMARK_PERCENTAGE3 0.50
#define SENTINAL_VALUE 0

/* Macros to access the resource values */
#define Toggle_CorePart(w,field,type) \
    XmField(w,xrtgear_togb_offsets,Core,field,type)
#define Toggle_PrimPart(w,name,type) \
    XmField(w,xrtgear_togb_offsets,XmPrimitive,name,type)
#define Toggle_LabPart(w,name,type) \
    XmField(w,xrtgear_togb_offsets,XmLabel,name,type)
#define Toggle_RowPart(w,name,type) \
	XmField(w,xrtgear_togb_offsets,XmRowColumn,name,type)
#define Toggle_Part(w,name,type) \
    XmField(w,xrtgear_togb_offsets,XmToggleButton,name,type)
#define TogglePart(w,name,type) \
    XmField(w,xrtgear_togb_offsets,XmXrtToggleButton,name,type)
#define TogglePartPtr(w) \
    (&(TogglePart(w,indicator,XmXrtToggleButtonPart)))
#define ToggleIndicator(w) \
    XmField( w, xrtgear_togb_offsets,XmXrtToggleButton,indicator,XrtGearIndicator)
#define ToggleIndicatorPixmapList(w) \
    XmField( w, xrtgear_togb_offsets,XmXrtToggleButton,indicator_pixmap,XrtGearIndicatorPixmapList)
#define ToggleIndicatorMaskList(w) \
    XmField( w, xrtgear_togb_offsets,XmXrtToggleButton,indicator_mask,XrtGearIndicatorMaskList)
#define ToggleState(w) \
    XmField(w,xrtgear_togb_offsets,XmXrtToggleButton,state,int)
#define ToggleSet(w) \
    XmField(w,xrtgear_togb_offsets,XmToggleButton,set,Boolean)
#define ToggleNumStates(w) \
    XmField(w,xrtgear_togb_offsets,XmXrtToggleButton,num_states,int)
#define ToggleStateCallback(w) \
    XmField(w,xrtgear_togb_offsets,XmXrtToggleButton,state_callback, XtCallbackList)
#define ToggleSelectColor(w) \
    XmField(w,xrtgear_togb_offsets,XmXrtToggleButton,select_color,Pixel)
#define ToggleUnselectColor(w) \
    XmField(w,xrtgear_togb_offsets,XmXrtToggleButton,unselect_color,Pixel)
#define Lab_Resource(w,name,type) \
          XmField(w,xrtgear_togb_offsets,XmLabelWidget,name,type)

#endif /* _ToggleBP_h */
/* DO NOT INSERT ANYTHING AFTER THIS LINE. */


