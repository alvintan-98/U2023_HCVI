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


#ifndef _XrtCalendarP_h
#define _XrtCalendarP_h

#include "XrtFldManagerP.h"
#include "XrtCalendar.h"

#if defined(XRTCALENDAR_C) && defined( NDEBUG)
static char	sccsid_h_calendarp[] = "@(#)XrtCalendarP.h	2.3	00/03/21	KL Group Inc.";
#endif

/*
 * Offset macros for Calendar part instance in XrtCalendar.c
 */
#define GetCalendarImpl(w)	(&(XmField(w, xrtcalendar_offsets, \
								   XmXrtCalendar, calendar, XrtCalendarImpl)))
#define XmXrtCalendarIndex	(XmXrtFldManagerIndex + 1)
extern XmOffsetPtr 			xrtcalendar_offsets;


typedef struct xrtcalendar_impl XrtCalendarImpl;

struct xrtcalendar_impl {
    Widget 			widget;

    /* resources */
	XmFontList			font_list;
	Dimension			cell_margin;
	Pixel				cell_highlight_color;
	Dimension			cell_highlight_thickness;
	Boolean				create_month;
	Boolean				create_time;
	Boolean				create_year;
	Boolean				enabled;
	int					first_day_of_week;
	int					num_header_chars;
	Pixel				header_background;
	XmFontList			header_font_list;
	Pixel				header_foreground;
	Dimension			margin_bottom;
	Dimension			margin_left;
	Dimension			margin_right;
	Dimension			margin_top;
	struct tm *			max_roll_date;
	struct tm *			min_roll_date;
	XtCallbackList		modify_callback;
	Pixel				special_day_background;
	Pixel				special_day_foreground;
	XrtCalendarSpecialDay **	special_days;
	Pixel				selected_background;
	Pixel				selected_foreground;
	Boolean				full_weekday_names;
	struct tm *			value;
	long				value_long;

	/* private */
	Widget				daygrid;
	Widget				month_field;
	Widget				time_field;
	Widget				year_field;

    XtWidgetGeometry    daygridGeo;		/* geometry of day grid */
    XtWidgetGeometry    monthGeo;
    XtWidgetGeometry    timeGeo;
    XtWidgetGeometry    yearGeo;

	/* GC's */
	GC					cell_fg_gc;
	GC					cell_bg_gc;
	GC					header_fg_gc;
	GC					header_bg_gc;
	GC					highlight_gc;
	GC					special_fg_gc;
	GC					special_bg_gc;
	GC					selected_fg_gc;
	GC					selected_bg_gc;
	Pixel				bg;
	Pixel				fg; 	
	Dimension			cell_size;
	int					startx;
	int					starty;
	int					start_row;
	int					start_col;
	int					end_row;
	int					end_col;
	int					selected_row;
	int					selected_col;
	int					selected_day;
	Boolean				daygrid_has_focus;
	char **				weekdays;
	char **				months;	   /* List of locale specific month
									  names. It's used by month_field*/

#ifndef SRC
	unsigned int		key;
	unsigned int		lock;
#endif

};

typedef struct {
    XtPointer			extension;
} XmXrtCalendarClassPart;

/*
 * Full class record declaration
 */
typedef struct _XmXrtCalendarClassRec {
    CoreClassPart			core_class;
    CompositeClassPart		composite_class;
    ConstraintClassPart		constraint_class;
    XmManagerClassPart		manager_class;
    XmXrtFldManagerClassPart	geometry_class;
    XmXrtCalendarClassPart	calendar_class;
} XmXrtCalendarClassRec;

externalref XmXrtCalendarClassRec xmXrtCalendarClassRec;

/*  
 *	The Calendar instance record  
 */
typedef struct _XmXrtCalendarPart {
	XrtCalendarImpl		calendar;
} XmXrtCalendarPart;

/*
 * Full instance record declaration
 */
typedef struct _XmXrtCalendarRec {
    CorePart			core;
    CompositePart		composite;
    ConstraintPart		constraint;
    XmManagerPart		manager;
    XmXrtFldManagerPart	geometry;
    XmXrtCalendarPart	calendar;
} XmXrtCalendarRec;


#undef Core_Part
#define Core_Part(w,name,type) \
          XmField(w,xrtcalendar_offsets,Core,name,type)
#undef Comp_Part
#define Comp_Part(w,name,type) \
          XmField(w,xrtcalendar_offsets,Composite,name,type)
#define CalendarConst_Part(w,name,type) XmConstraintField\
		(w,xrtcalendar_constraint_offsets,XmXrtCalendar,name,type)

#define Calendar_ManPart(w,name,type) \
          XmField(w,xrtcalendar_offsets,XmXrtFldManager,name,type)

#define Calendar_Part(w,name,type) \
          (XmField(w,xrtcalendar_offsets,XmXrtCalendar,name,type))
/* Do not modify this part because this code in automatically 
 * generated. */
#define  CalendarPart(w) \
      ((XmXrtCalendarPart *)&Calendar_Part(w,activate_callback,XtCallbackList))


#endif /* _XrtCalendarP_h */


