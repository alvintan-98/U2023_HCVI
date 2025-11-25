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

#ifndef _XrtTabMP_h
#define _XrtTabMP_h
#include <X11/IntrinsicP.h>
#include <X11/CoreP.h>
#include <X11/CompositeP.h>
#include <X11/ConstrainP.h>

#include <Xm/XmP.h>
#include <Xm/ManagerP.h>
#include <Xm/PushB.h>
#include <Xm/Frame.h>
#include "XrtTabBP.h"

#include "XrtTabM.h"

#ifndef GMode
#define GMode(g) ((g)->request_mode)
#endif
#ifndef IsX
#define IsX(g) (GMode (g) & CWX)
#endif
#ifndef IsY
#define IsY(g) (GMode (g) & CWY)
#endif
#ifndef IsWidth
#define IsWidth(g) (GMode (g) & CWWidth)
#endif
#ifndef IsHeight
#define IsHeight(g)         (GMode (g) & CWHeight)
#endif
#ifndef IsBorder
#define IsBorder(g)         (GMode (g) & CWBorderWidth)
#endif
#ifndef IsQueryOnly
#define IsQueryOnly(g)			(GMode (g) & XtCWQueryOnly)
#endif

#ifndef __STDC__
#define const
#endif

#if defined(XRTTAB_MANAGER_C) && defined(NDEBUG)
static char	sccsid_h_tab_manager[] = "@(#)XrtTabMP.h	4.2 00/03/21    KL Group Inc.";
#endif

/*
 * Constant for the tab button part index and the offset record
 * pointer definition.
 */
#define XmXrtTabManagerIndex (XmManagerIndex + 1)
extern XmOffsetPtr xrtgear_tabm_offsets;
extern XmOffsetPtr xrtgear_tabm_constraint_offsets;


/*
 * No new fields for the TabManager widget class record
 */
typedef struct {
	XtPointer extension;
} XrtTabManagerClassPart;

/*
 * Full class record declaration
 */
typedef struct _XmXrtTabMClassRec {
	CoreClassPart core_class;
	CompositeClassPart composite_class;
	ConstraintClassPart  constraint_class;
	XmManagerClassPart  manager_class;
	XrtTabManagerClassPart tab_manager_class;
} XmXrtTabManagerClassRec;
externalref XmXrtTabManagerClassRec xmXrtTabManagerClassRec;

/* Internal data structure.
 */
typedef struct _xrt_widget_pair_rec {
	Widget tab;
	Boolean visible_tab;
	Boolean obscured_tab;
	Boolean mapped_tab;
	XRectangle TabRect;
	XRectangle TabStretchedRect;
	Widget page;
	XRectangle PageRect;
	Dimension page_border_width;
} xrtWidgetPairRec;
/*  
 *	The Tab Button instance record  
 */
typedef struct _XmXrtTabManagerPart {
	/* Public resources */
	int active_page_number; /* XmNxrtGearActivePageNumber */
	Widget active_page_widget; /* XmNxrtGearActivePageWiget */
	Widget active_tab_widget; /* XmNxrtGearActiveTabWidget */
	Dimension arrow_height; /* XmNxrtGearArrowHeight */
	Dimension arrow_width; /* XmNxrtGearArrowWidth */
	XrtGearDisplayPolicy arrow_display_policy; /*ArrowDisplayPolicy */
	Dimension corner_size; /* XmNxrtGearCornerPercent */
	XrtGearPageAttachPolicy  page_attach_policy;/* ..PageAttachPolicy */
	XrtGearRotation tab_rotation; /* XmNxrtGearTabRotation */
	int first_tab; /* XmNxrtGearFirstTab */
	Dimension highlight_thickness; /* XmNhighlightThickness */
	int last_tab; /* XmNxrtGearLastTab */
	Dimension margin_height; /* XmNxrtGearMarginHeight */
	Dimension margin_width; /* XmNxrtGearaMarginWidth */
	Dimension shadow_thickness; /* XmNshadowThickness */
	Boolean tab_resize; /* XmNxrtGearResize */
	XrtGearTabSide tab_side; /* XmNxrtGearTabSide */
	int tab_spacing; /* XmNxrtGearTabSpacing */
	Boolean tab_stretch; /* XmNxrtGearTabStretch */
	XtCallbackList page_callback; /* XmNxrtGearPageCallback */
	XtCallbackList resize_callback; /* XmNxrtGearResizeCallback */
	Dimension tab_offset; /* Experimental resource */
	Boolean debug; /* XmNxrtGearDebug */
#ifndef SRC
	KEY_VARIABLE;
	LOCK_VARIABLE;
#endif

	/* Duplicated resource storate. */
	int user_set_first_tab; /* XmNxrtGearFirstTab */
	int user_set_last_tab; /* XmNxrtGearLastTab */
	/* TabManager private data */
	/* Arrow data. */
	Widget right_arrow;
	Widget left_arrow;
	XRectangle RightArrowRect;
	XRectangle LeftArrowRect;
	Dimension calc_arrow_width;
	Dimension calc_arrow_height;
	Pixmap left_arrow_pixmap;
	Pixmap right_arrow_pixmap;
	unsigned char left_arrow_direction;
	unsigned char right_arrow_direction;
	GC gc;
	GC normal_gc;
	GC insensitive_gc;
	Pixel current_bg;
	Pixel current_fg;
	Pixmap arow_pixmap;
	Pixmap arrow_mask;
	
	/* Geometry stuff */
	unsigned int mask;
	XRectangle TabAreaRect;
	XRectangle PageRect;
	XRectangle BlankPageRect;
	XRectangle PreferredRect;
	XRectangle DrawingRect;
	XRectangle TabExtentRect;
	xrtWidgetPairRec *pairs;
	XrtGearPageCallbackStruct cb;
	XRectangle CurrentSelectionRect;
	Widget current_widget;
	Dimension tab_padding;
	Dimension max_page_border_width;
	Dimension max_page_width;
	Cardinal max_page_width_count;
	Dimension max_page_height;
	Cardinal max_page_height_count;
	Dimension min_page_width;
	Cardinal min_page_width_count;
	Dimension min_page_height;
	Cardinal min_page_height_count;
	Cardinal num_tabs;
	Cardinal num_pages;
	int last_page;
	Pixel background;
	Pixel top_shadow_color;
	Pixel bottom_shadow_color;
	Widget blank_page_widget;
	Boolean arm_cb_active;
	Boolean do_tab_configure;
	Boolean do_page_configure;
	Boolean tab_raised;
	Boolean resize_flag;
	Boolean changing_tab_appearance;
	Widget tab_widget;
	int tab_index;
	int tab_layout;
	int widget_position;
	int displayed_first_tab;
	int displayed_last_tab;
	XtIntervalId page_callback_id;
	XtIntervalId redisplay_id;
} XmXrtTabManagerPart;

/*
 * Full instance record declaration
 */
typedef struct _XmXrtTabMRec {
	CorePart		core;
	CompositePart  composite;
	ConstraintPart constraint;
	XmManagerPart  manager;
	XmXrtTabManagerPart tab_manager_part;
} XmXrtTabMRec;

/* Define the Tconstraint part structure. */
typedef struct {
	/* Constraint resources. */
	XrtGearAllowResize allow_resize; /* XmNxrtGearAllowResize */
	XrtGearChildType child_type; /* XmNxrtGearChildType */
	int page_number; /* XmNxrtGearPageNumber */
	XrtGearPagePosition page_position; /* XmNxrtGearPagePosition */
	Widget page_widget; /* XmNxrtGearPageWidet */
	int widget_position; /* XmNxrtGearWidgetPosition */
	/* Constraint private resources. */
	XRectangle initial_geo;
	Dimension delta_width;
	Dimension delta_height;
	Pixel top_shadow_color;
	Pixel bottom_shadow_color;
	Pixel background;
	Boolean first_layout;
	Boolean initiator;
	Boolean raised;
} XmXrtTabManagerConstraintPart;

/* Define the full constraint record. */
typedef struct _xrtTabManagerConstraintRec {
	XmManagerConstraintPart manager;
	XmXrtTabManagerConstraintPart tab_manager;
} XmXrtTabManagerConstraintRec, *XmXrtTabManagerConstraintPtr;



/* Some useful macros. */
#ifndef Max
#define Max(a,b) (((a)>(b))?(a):(b))
#endif
#ifndef Min
#define Min(a,b) (((a)<(b))?(a):(b))
#endif
#define CallSuperClassInsertChildProc(w) \
    (*(((CompositeWidgetClass)XtSuperclass(w))->composite_class.insert_child))\
	 (w)
#define CallSuperClassDeleteChildProc(w) \
    (*(((CompositeWidgetClass)XtSuperclass(w))->composite_class.delete_child))\
	 (w)

/* Macros to access the resource values */
#define TabM_CorePart(w,name,type) \
          XmField(w,xrtgear_tabm_offsets,Core,name,type)
#define TabM_CompPart(w,name,type) \
          XmField(w,xrtgear_tabm_offsets,Composite,name,type)
#define TabM_Children(w) TabM_CompPart(w,children,WidgetList)
#define TabM_NumChildren(w) TabM_CompPart(w,num_children,Cardinal)
#define TabM_ManagerPart(w,name,type) \
          XmField(w,xrtgear_tabm_offsets,XmManager,name,type)
#define TabM_Part(w,name,type) \
          (XmField(w,xrtgear_tabm_offsets,XmXrtTabManager,name,type))
#define TabM_ActivePageNumber(w) \
          TabM_Part(w,active_page_number,int)
#define TabM_ArrowDisplayPolicy(w) \
          TabM_Part(w,arrow_display_policy,XrtGearDisplayPolicy)
#define TabM_ArrowWidth(w) \
          TabM_Part(w,arrow_width,Dimension)
#define TabM_ArrowHeight(w) \
          TabM_Part(w,arrow_height,Dimension)
#define TabM_ActivePageWidget(w) \
          TabM_Part(w,active_page_widget,Widget)
#define TabM_ActiveTabWidget(w) \
          TabM_Part(w,active_tab_widget,Widget)
#define TabM_TabRotation(w) \
          TabM_Part(w,tab_rotation,XrtGearRotation)
#define TabM_CornerSize(w) \
          TabM_Part(w,corner_size,Dimension)
#define TabM_PageAttachPolicy(w) \
          TabM_Part(w,page_attach_policy,XrtGearPageAttachPolicy)
#define TabM_FirstTab(w) \
          TabM_Part(w,first_tab,int)
#define TabM_HighlightThickness(w) \
          TabM_Part(w,highlight_thickness,Dimension)
#define TabM_LastTab(w) \
          TabM_Part(w,last_tab,int)
#define TabM_TabResize(w) \
          TabM_Part(w,tab_resize,Boolean)
#define TabM_TabSide(w) \
          TabM_Part(w,tab_side,unsigned char)
#define TabM_TabSpacing(w) \
          TabM_Part(w,tab_spacing,int)
#define TabM_TabStretch(w) \
          TabM_Part(w,tab_stretch,Boolean)
#define TabM_PageCallback(w) \
          TabM_Part(w,page_callback,XtCallbackList)
#define TabMP_ChangeMask(w) \
          TabM_Part(w,mask,unsigned int)
#define TabM_MarginHeight(w) \
          TabM_Part(w,margin_height,Dimension)
#define TabM_MarginWidth(w) \
          TabM_Part(w,margin_width,Dimension)
#define TabM_ShadowThickness(w) \
          TabM_Part(w,shadow_thickness,Dimension)
#define TabM_RightArrow(w) \
          TabM_Part(w,right_arrow,Widget)          
#define TabM_LeftArrow(w) \
          TabM_Part(w,left_arrow,Widget)          
#define TabM_TopArrow(w) TabM_RightArrow(w)
#define TabM_BottomArrow(w) TabM_LeftArrow(w)
#define TabM_RightArrowRect(w) \
          TabM_Part(w,RightArrowRect,XRectangle)
#define TabM_LeftArrowRect(w) \
          TabM_Part(w,LeftArrowRect,XRectangle)
#define TabM_TopArrowRect(w) TabM_LeftArrorRect(w)
#define TabM_BottomArrowRect(w) TabM_RigthArrowRect(w)
#define  TabMPart(w) \
      ((XmXrtTabManagerPart *)&TabM_Part(w,active_page_number,XtCallbackList))

          

#undef Const_Part
#define Const_Part(w,name,type) XmConstraintField\
		(w,xrtgear_tabm_constraint_offsets,XmXrtTabManager,name,type)

#define TabMConst_ChildType(w)  Const_Part(w,child_type,unsigned char)
#define TabMConst_WidgetPosition(w)  Const_Part(w,widget_position,int)
#define TabMConst_AllowResize(w)  Const_Part(w,allow_resize,Boolean)
#define TabMConst_PagePosition(w)  Const_Part(w,page_position,unsigned char)
#define TabMConst_PageNumber(w)  Const_Part(w,page_number,int)
#define TabMConst_Raised(w)  Const_Part(w,raised,Boolean)
#define TabMConst_PageWidget(w)  Const_Part(w,page_widget,Widget)	
#define TabMConst_DeltaWidth(w)  Const_Part(w,delta_width,Dimension)	
#define TabMConst_DeltaHeight(w)  Const_Part(w,delta_height,Dimension)	
#define TabMConst_InitialWidth(w) \
	Const_Part(w,initial_geo.width,unsigned short)
#define TabMConst_InitialHeight(w) \
	Const_Part(w,initial_geo.height,unsigned short)
#define TabMConst_FirstLayout(w)  Const_Part(w,first_layout,Boolean)
#define TabMConst_Initiator(w)  Const_Part(w,initiator,Boolean)

#endif /* _XrtTabMP_h */
/* DON'T ADD ANYTHING AFTER THIS #endif */

