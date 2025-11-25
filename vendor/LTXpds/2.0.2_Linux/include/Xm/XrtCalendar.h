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

#ifndef _XrtCalendar_h
#define _XrtCalendar_h

#if defined(XRTCALENDAR_C) && defined( NDEBUG)
static char	sccsid_h[] = "@(#)XrtCalendar.h	2.3	00/03/21	KL Group Inc.";
#endif

/*
 * XrtCalendar widget public include file
 */

#define XmNxrtCalendarCreateMonth "xrtCalendarCreateMonth"
#define XmNxrtCalendarCreateTime "xrtCalendarCreateTime"
#define XmNxrtCalendarCreateYear "xrtCalendarCreateYear"
#define XmNxrtCalendarModifyCallback "xrtCalendarModifyCallback"
#define XmNxrtCalendarEnabled "xrtCalendarEnabled"
#define XmNxrtCalendarCellMargin "xrtCalendarCellMargin"
#define XmNxrtCalendarCellHighlightColor "xrtCalendarCellHighlightColor"
#define XmNxrtCalendarCellHighlightThickness "xrtCalendarCellHighlightThickness"
#define XmNxrtCalendarFirstDayOfWeek "xrtCalendarFirstDayOfWeek"
#define XmNxrtCalendarHeaderNumChars "xrtCalendarHeaderNumChars"
#define XmNxrtCalendarHeaderBackground "xrtCalendarHeaderBackground"
#define XmNxrtCalendarHeaderFontList "xrtCalendarHeaderFontList"
#define XmNxrtCalendarHeaderForeground "xrtCalendarHeaderForeground"
#define XmNxrtCalendarMarginBottom "xrtCalendarMarginBottom"
#define XmNxrtCalendarMarginLeft "xrtCalendarMarginLeft"
#define XmNxrtCalendarMarginRight "xrtCalendarMarginRight"
#define XmNxrtCalendarMarginTop "xrtCalendarMarginTop"
#define XmNxrtCalendarMaxRollDate "xrtCalendarMaxRollDate"
#define XmNxrtCalendarMinRollDate "xrtCalendarMinRollDate"
#define XmNxrtCalendarSpecialDayBackground "xrtCalendarSpecialDayBackground"
#define XmNxrtCalendarSpecialDayForeground "xrtCalendarSpecialDayForeground"
#define XmNxrtCalendarSpecialDays "xrtCalendarSpecialDays"
#define XmNxrtCalendarSelectedBackground "xrtCalendarSelectedBackground"
#define XmNxrtCalendarSelectedForeground "xrtCalendarSelectedForeground"
#define XmNxrtCalendarFullWeekdayNames "xrtCalendarFullWeekdayNames"
#define XmNxrtCalendarValue "xrtCalendarValue"
#define XmNxrtCalendarValueLong "xrtCalendarValueLong"

#define XmCXrtCalendarHeaderNumChars "XrtCalendarHeaderNumChars"
#define XmCXrtCalendarFirstDayOfWeek "XrtCalendarFirstDayOfWeek"
#define XmCXrtCalendarSpecialDays "XrtCalendarSpecialDays"

#define XmRxrtCalendarSpecialDays "xrtCalendarSpecialDays"
#define XmRXrtCalendarSpecialDays "xrtCalendarSpecialDays"

/* Class record constants */
externalref WidgetClass xmXrtCalendarWidgetClass;
typedef struct _XmXrtCalendarClassRec *XmXrtCalendarWidgetClass;
typedef struct _XmXrtCalendarRec *XmXrtCalendarWidget;

#define XRTCALENDAR_ALL -1  /* It must be outside day month or year range */

/* Stay out of range of the Motif reasons */
typedef enum {
	XRTFLD_REASON_CALENDAR_MONTH = 250,
	XRTFLD_REASON_CALENDAR_YEAR,
	XRTFLD_REASON_CALENDAR_TIME,
	XRTFLD_REASON_CALENDAR_DAYGRID,
	XRTFLD_REASON_CALENDAR_DAYGRID_BEGIN = XRTFLD_REASON_CALENDAR_DAYGRID,
	XRTFLD_REASON_CALENDAR_DAYGRID_END,
	XRTFLD_REASON_CALENDAR_SETVALUES
} XrtCalendarReason;
#define XrtCalendarReason int

typedef struct {
	int reason;					/* Read-only */
	XEvent *event;				/* Read-only */
	struct tm *date;			/* New selected value */
	Boolean doit;				/* Initially True */
} XrtCalendarModifyCallbackStruct;

typedef enum {
	XRTCALENDAR_SPECIAL_DAY_BY_DATE = 0,
	XRTCALENDAR_SPECIAL_DAY_BY_DAY_OF_WEEK
} XrtCalendarSpecialDayType;
#define XrtCalendarSpecialDayType unsigned char

typedef struct {
	XrtCalendarSpecialDayType type;
	int day;			/* 1, ... 31*/
	int day_of_week;	/* 0 == Sun && 6 == Sat */
	int week;			/* 1,  based */
	int month;			/* 0 == Jan and 11 == Dec */
	int year;			/* Full year. 1999 not 98 */
} XrtCalendarSpecialDay;


#define XmIsXrtCalendar(w) XtIsSubclass((w), xmXrtCalendarWidgetClass)

#ifndef _NO_PROTO

#if defined(__cplusplus)
extern "C" {
#endif

extern Widget XmCreateXrtCalendar(Widget parent, String name, Arg *args, int nargs);
extern XrtCalendarSpecialDay ** XrtCalendarDupSpecialDays(XrtCalendarSpecialDay **);
extern Boolean XrtCalendarFreeSpecialDays(XrtCalendarSpecialDay **);
extern Boolean XrtCalendarAddSpecialDay(Widget, XrtCalendarSpecialDay *);
extern Boolean XrtCalendarDeleteSpecialDay(Widget, XrtCalendarSpecialDay *);


#if defined(__cplusplus)
}
#endif

#else	/* _NO_PROTO */
extern Widget XmCreateXrtCalendar();
extern XrtCalendarSpecialDay ** XrtCalendarDupSpecialDays();
extern Boolean XrtCalendarFreeSpecialDays();
extern Boolean XrtCalendarAddSpecialDay();
extern Boolean XrtCalendarDeleteSpecialDay();

#endif	/* _NO_PROTO */
#endif	/* _XrtCalendar_h */
