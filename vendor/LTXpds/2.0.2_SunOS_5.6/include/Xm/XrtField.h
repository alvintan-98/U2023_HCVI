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
#ifndef _XrtField_h
#define _XrtField_h

/*
 * Xrt/field widget public include file
 */
#include <Xm/Xm.h>
#include <X11/Core.h>
#include <locale.h>
#include <time.h>
#include <Xm/XrtComboBox.h>
#include <Xm/XrtSpinBox.h>
#include <Xm/XrtCalendar.h>

#if defined( XRTFIELD_C) && defined( NDEBUG)
static char	sccsid_h[] = "@(#)XrtField.h	2.7	00/03/21	KL Group Inc.";
#endif


#if defined(__STDC__) || defined(__VMS) || defined(VMS) || defined(ultrix)
#include <limits.h>
#include <float.h>
#define XRTFLD_MAXDOUBLE				DBL_MAX
#define XRTFLD_MAXLONG					LONG_MAX
#define XRTFLD_MAXINT					INT_MAX

#else

#include <values.h>
#define XRTFLD_MAXDOUBLE				MAXDOUBLE
#define XRTFLD_MAXLONG					MAXLONG
#define XRTFLD_MAXINT					MAXINT

#endif


/* 
 * Version numbers and strings, in case developers need to have any version
 * dependent code.  This scheme allows for 99 revisions, 9 point updates.
*/
#define XRTFLD_VERSION		2
#define XRTFLD_REVISION		0
#define XRTFLD_POINT		0
#define XRTFLD_RELEASE		\
					(XRTFLD_VERSION * 1000 + XRTFLD_REVISION*10 + XRTFLD_POINT)
#define XRTFLD_RELEASE_STRING	"2.0.0"

#define XmNxrtFldAllowNull "xrtFldAllowNull"
#define XmNxrtFldAutoComplete "xrtFldAutoComplete"
#define XmNxrtFldCalendar "xrtFldCalendar"
#define XmNxrtFldCalendarCallback "xrtFldCalendarCallback"
#define XmNxrtFldCase "xrtFldCase"
#define XmNxrtFldCompleteCallback "xrtFldCompleteCallback"
#define XmNxrtFldConvertCallback "xrtFldConvertCallback"
#define XmNxrtFldCounterIncrement "xrtFldCounterIncrement"
#define XmNxrtFldCreatePopups "xrtFldCreatePopups"
#define XmNxrtFldDecimalPlaces "xrtFldDecimalPlaces"
#define XmNxrtFldDefaultBackground "xrtFldDefaultBackground"
#define XmNxrtFldDefaultForeground "xrtFldDefaultForeground"
#define XmNxrtFldDefaultValue "xrtFldDefaultValue"
#define XmNxrtFldDisplayFormat "xrtFldDisplayFormat"
#define XmNxrtFldDisplayFormatString "xrtFldDisplayFormatString"
#define XmNxrtFldDisplayHorizScrollBar "xrtFldDisplayHorizScrollBar"
#define XmNxrtFldDisplayVertScrollBar "xrtFldDisplayVertScrollBar"
#define XmNxrtFldEditFormat "xrtFldEditFormat"
#define XmNxrtFldEnterCallback "xrtFldEnterCallback"
#define XmNxrtFldEnterFormatList "xrtFldEnterFormatList"
#define XmNxrtFldErrorBackground "xrtFldErrorBackground"
#define XmNxrtFldErrorCallback "xrtFldErrorCallback"
#define XmNxrtFldErrorForeground "xrtFldErrorForeground"
#define XmNxrtFldErrorString "xrtFldErrorString"
#define XmNxrtFldExitCallback "xrtFldExitCallback"
#define XmNxrtFldFieldType "xrtFldFieldType"
#define XmNxrtFldInternalValue "xrtFldInternalValue"
#define XmNxrtFldInternalValueLong "xrtFldInternalValueLong"
#define XmNxrtFldInvalidChars "xrtFldInvalidChars"
#define XmNxrtFldIsDefault "xrtFldIsDefault"
#define XmNxrtFldIsModified "xrtFldIsModified"
#define XmNxrtFldIsValid "xrtFldIsValid"
#define XmNxrtFldLastError "xrtFldLastError"
#define XmNxrtFldLeadingZero "xrtFldLeadingZero"
#define XmNxrtFldMask "xrtFldMask"
#define XmNxrtFldMaskChars "xrtFldMaskChars"
#define XmNxrtFldMatchMask "xrtFldMatchMask"
#define XmNxrtFldMatchPickList "xrtFldMatchPickList"
#define XmNxrtFldMax "xrtFldMax"
#define XmNxrtFldMaxLineLength "xrtFldMaxLineLength"
#define XmNxrtFldMaxLines "xrtFldMaxLines"
#define XmNxrtFldMenuAlignment "xrtFldMenuAlignment"
#define XmNxrtFldMenuCallback "xrtFldMenuCallback"
#define XmNxrtFldMenuList "xrtFldMenuList"
#define XmNxrtFldMilleniumThreshold "xrtFldMilleniumThreshold"
#define XmNxrtFldMin "xrtFldMin"
#define XmNxrtFldNegativeFormat "xrtFldNegativeFormat"
#define XmNxrtFldOverstrike "xrtFldOverstrike"
#define XmNxrtFldPickList "xrtFldPickList"
#define XmNxrtFldPickListIndex "xrtFldPickListIndex"
#define XmNxrtFldPromptString "xrtFldPromptString"
#define XmNxrtFldPopupType "xrtFldPopupType"
#define XmNxrtFldRange "xrtFldRange"
#define XmNxrtFldSearchPolicy "xrtFldSearchPolicy"
#define XmNxrtFldSpinCallback "xrtFldSpinCallback"
#define XmNxrtFldSpinPolicy "xrtFldSpinPolicy"
#define XmNxrtFldValidChars "xrtFldValidChars"
#define XmNxrtFldValidateCallback "xrtFldValidateCallback"
#define XmNxrtFldVisibleItemCount "xrtFldVisibleItemCount"

#define XmCXrtFldArrowDirection "XrtFldArrowDirection"
#define XmCXrtFldArrowType "XrtFldArrowType"
#define XmCXrtFldBackground "XrtFldBackground"
#define XmCXrtFldCase "XrtFldCase"
#define XmCXrtFldDateList "XrtFldDateList"
#define XmCXrtFldDecimalPlaces "XrtFldDecimalPlaces"
#define XmCXrtFldDispScrollBar "XrtFldDispScrollBar"
#define XmCXrtFldDisplayFormat "XrtFldDisplayFormat"
#define XmCXrtFldDisplayFormatString "XrtFldDisplayFormatString"
#define XmCXrtFldEnterFormatList "XrtFldEnterFormatList"
#define XmCXrtFldFieldType "XrtFldFieldType"
#define XmCXrtFldFloatList "XrtFldFloatList"
#define XmCXrtFldForeground "XrtFldForeground"
#define XmCXrtFldFormat "XrtFldFormat"
#define XmCXrtFldIntList "XrtFldIntList"
#define XmCXrtFldInvalidChars "XrtFldInvalidChars"
#define XmCXrtFldMask "XrtFldMask"
#define XmCXrtFldMatchMask "XrtFldMatchMask"
#define XmCXrtFldMenuAlignment "XrtFldMenuAlignment"
#define XmCXrtFldMessageString "XrtFldMessageString"
#define XmCXrtFldMilleniumThreshold "XrtFldMilleniumThreshold"
#define XmCXrtFldNegativeFormat "XrtFldNegativeFormat"
#define XmCXrtFldPickListIndex "XrtFldPickListIndex"
#define XmCXrtFldPopupType "XrtFldPopupType"
#define XmCXrtFldRange "XrtFldRange"
#define XmCXrtFldSearchPolicy "XrtFldSearchPolicy"
#define XmCXrtFldSpacing "XrtFldSpacing"
#define XmCXrtFldSpinPolicy "XrtFldSpinPolicy"
#define XmCXrtFldTmStruct "XrtFldTmStruct"
#define XmCXrtFldTmStructList "XrtFldTmStructList"
#define XmCXrtFldValidChars "XrtFldValidChars"
#define XmRXrtFldArrowDirection "XrtFldArrowDirection"
#define XmRXrtFldArrowType "XrtFldArrowType"
#define XmRXrtFldCase "XrtFldCase"
#define XmRXrtFldDate "XrtFldDate"
#define XmRXrtFldDateIncrement "XrtFldDateIncrement"
#define XmRXrtFldDateList "XrtFldDateList"
#define XmRXrtFldDecimalPlaces "XrtFldDecimalPlaces"
#define XmRXrtFldDispScrollBar "XrtFldDispScrollBar"
#define XmRXrtFldError "XrtFldError"
#define XmRXrtFldFieldType "XrtFldFieldType"
#define XmRXrtFldFloat "XrtFldFloat"
#define XmRXrtFldFloatList "XrtFldFloatList"
#define XmRXrtFldFormat "XrtFldFormat"
#define XmRXrtFldInt "XrtFldInt"
#define XmRXrtFldIntList "XrtFldIntList"
#define XmRXrtFldMatchMask "XrtFldMatchMask"
#define XmRXrtFldMenuAlignment "XrtFldMenuAlignment"
#define XmRXrtFldNegativeFormat "XrtFldNegativeFormat"
#define XmRXrtFldPixel "XrtFldPixel"
#define XmRXrtFldPopupType "XrtFldPopupType"
#define XmRXrtFldRange "XrtFldRange"
#define XmRXrtFldSearchPolicy "XrtFldSearchPolicy"
#define XmRXrtFldSpinPolicy "XrtFldSpinPolicy"
/*
 * Let us define all the XmRxrt... 
 * to preserve backwards compatibility.
 */
#define XmRxrtFldArrowDirection "xrtFldArrowDirection"
#define XmRxrtFldArrowType "xrtFldArrowType"
#define XmRxrtFldCase "xrtFldCase"
#define XmRxrtFldDate "xrtFldDate"
#define XmRxrtFldDateIncrement "xrtFldDateIncrement"
#define XmRxrtFldDateList "xrtFldDateList"
#define XmRxrtFldDecimalPlaces "xrtFldDecimalPlaces"
#define XmRxrtFldDispScrollBar "xrtFldDispScrollBar"
#define XmRxrtFldError "xrtFldError"
#define XmRxrtFldFieldType "xrtFldFieldType"
#define XmRxrtFldFloat "xrtFldFloat"
#define XmRxrtFldFloatList "xrtFldFloatList"
#define XmRxrtFldFormat "xrtFldFormat"
#define XmRxrtFldInt "xrtFldInt"
#define XmRxrtFldIntList "xrtFldIntList"
#define XmRxrtFldMatchMask "xrtFldMatchMask"
#define XmRxrtFldMenuAlignment "xrtFldMenuAlignment"
#define XmRxrtFldNegativeFormat "xrtFldNegativeFormat"
#define XmRxrtFldPixel "xrtFldPixel"
#define XmRxrtFldPopupType "xrtFldPopupType"
#define XmRxrtFldRange "xrtFldRange"
#define XmRxrtFldSearchPolicy "xrtFldSearchPolicy"
#define XmRxrtFldSpinPolicy "xrtFldSpinPolicy"

externalref WidgetClass xmXrtFieldWidgetClass;
typedef struct _XmXrtFldClassRec *XmXrtFieldWidgetClass;
typedef struct _XmXrtFldRec *XmXrtFieldWidget;

externalref WidgetClass xmXrtStringFieldWidgetClass;
typedef struct _XmXrtStringFieldClassRec *XmXrtStringFieldWidgetClass;
typedef struct _XmXrtStringFieldRec *XmXrtStringFieldWidget;

externalref WidgetClass xmXrtDateFieldWidgetClass;
typedef struct _XmXrtDateFieldClassRec *XmXrtDateFieldWidgetClass;
typedef struct _XmXrtDateFieldRec *XmXrtDateFieldWidget;

externalref WidgetClass xmXrtIntFieldWidgetClass;
typedef struct _XmXrtIntFieldClassRec *XmXrtIntFieldWidgetClass;
typedef struct _XmXrtIntFieldRec *XmXrtIntFieldWidget;

externalref WidgetClass xmXrtFloatFieldWidgetClass;
typedef struct _XmXrtFloatFieldClassRec *XmXrtFloatFieldWidgetClass;
typedef struct _XmXrtFloatFieldRec *XmXrtFloatFieldWidget;

externalref WidgetClass xmXrtCurrencyFieldWidgetClass;
typedef struct _XmXrtCurrencyFieldClassRec *XmXrtCurrencyFieldWidgetClass;
typedef struct _XmXrtCurrencyFieldRec *XmXrtCurrencyFieldWidget;

#define XRTFLD_NOTFOUND 		-998
#define XRTFLD_NOVALUE			-999
#define XRTFLD_NOVALUE_FLOAT	-999.0
#define XRTFLD_LOCALE			-999
#define XRTFLD_ERROR_COLOR		~0
#define XRTFLD_UNCHANGED_COLOR	(~0 - 1)

#define HOUR_TO_SEC(h)	(3600L * h)
#define MIN_TO_SEC(m)	(60L * m)
#define DAY_TO_SEC(d)	(86400L * d)
#define MONTH_TO_SEC(m)	(2592000L * m)
#define YEAR_TO_SEC(y)	(31536000L * y)

#define	XRTFLD_HIGHLIGHT_TAG "highlight"
#define XRTFLD_MENU_SHELL_NAME "menu_shell"
#define XRTFLD_MENU_LIST_NAME "picklist"
#define XRTFLD_POPUP_SHELL_NAME "popup_shell"
#define XRTFLD_DATE_POPUP_NAME "datepopup"

typedef enum {
	XRTFLD_ACTION_EXIT,
	XRTFLD_ACTION_KEYSTROKE,
	XRTFLD_ACTION_SETVALUE,
	XRTFLD_ACTION_PASTE
} XrtFldAction;
#define XrtFldAction unsigned char

typedef enum {
	XRTFLD_CASE_AS_IS,
	XRTFLD_CASE_LOWER,
	XRTFLD_CASE_UPPER
} XrtFldCase;
#define XrtFldCase unsigned char

typedef enum {
	XRTFLD_DIRECTION_NEXT,
	XRTFLD_DIRECTION_PREVIOUS
} XrtFldDirection;
#define XrtFldDirection unsigned char

typedef enum {
	XRTFLD_DISPSB_AS_NEEDED,
	XRTFLD_DISPSB_ALWAYS,
	XRTFLD_DISPSB_NEVER
} XrtFldDispScrollBar;
#define XrtFldDispScrollBar unsigned char

typedef enum {
	XRTFLD_ERROR_EXCEED_LENGTH,
	XRTFLD_ERROR_EXCEED_LINES,
	XRTFLD_ERROR_INVALID_CHAR,
	XRTFLD_ERROR_INVALID_DATATYPE,
	XRTFLD_ERROR_IS_NULL,
	XRTFLD_ERROR_NOMATCH_MASK,
	XRTFLD_ERROR_NOMATCH_PICKLIST,
	XRTFLD_ERROR_OUT_OF_RANGE,
	XRTFLD_ERROR_VALIDATECB,
	XRTFLD_ERROR_NONE
} XrtFldError;
#define XrtFldError unsigned char

typedef enum {
	XRTFLD_FIELDTYPE_CURRENCY,
	XRTFLD_FIELDTYPE_DATE,
	XRTFLD_FIELDTYPE_FLOAT,
	XRTFLD_FIELDTYPE_INT,
	XRTFLD_FIELDTYPE_NONE,
	XRTFLD_FIELDTYPE_STRING
} XrtFldFieldType;
#define XrtFldFieldType unsigned char

typedef enum {
	XRTFLD_FORMAT_BINARY,
	XRTFLD_FORMAT_CURRENCY,
	XRTFLD_FORMAT_CURRENCY_INTL,
	XRTFLD_FORMAT_DEFAULT,
	XRTFLD_FORMAT_FIXED,
	XRTFLD_FORMAT_GENERAL,
	XRTFLD_FORMAT_HEX,
	XRTFLD_FORMAT_OCTAL,
	XRTFLD_FORMAT_PERCENT,
	XRTFLD_FORMAT_SCIENTIFIC,
	XRTFLD_FORMAT_THOUSANDS
} XrtFldFormat;
#define XrtFldFormat unsigned char

typedef enum {
	XRTFLD_MATCH_ALL,
	XRTFLD_MATCH_PARTIAL_L_TO_R,
	XRTFLD_MATCH_PARTIAL_R_TO_L
} XrtFldMatchMask;
#define XrtFldMatchMask unsigned char

typedef enum {
	XRTFLD_NEG_AS_IS,
	XRTFLD_NEG_LOCALE,
	XRTFLD_NEG_PARENTHESES
} XrtFldNegFormat;
#define XrtFldNegFormat unsigned char

typedef enum {
	XRTFLD_POPUP_PICKLIST,
	XRTFLD_POPUP_CALENDAR
} XrtFldPopupType;
#define XrtFldPopupType unsigned char

typedef enum {
	XRTFLD_SEARCH_SINGLE,
	XRTFLD_SEARCH_MULTICHAR
} XrtFldSearchPolicy;
#define XrtFldSearchPolicy unsigned char

typedef enum {
	XRTFLD_SPIN_FIELD,
	XRTFLD_SPIN_SUBFIELD,
	XRTFLD_SPIN_WRAP
} XrtFldSpinPolicy;
#define XrtFldSpinPolicy unsigned char

typedef enum {
	XRTFLD_MENU_ALIGN_BEGINNING,
	XRTFLD_MENU_ALIGN_BOTH,
	XRTFLD_MENU_ALIGN_END
} XrtFldMenuAlignment;
#define XrtFldMenuAlignment unsigned char

typedef enum {
	XRTFLD_RANGE_CHAR,
	XRTFLD_RANGE_DEFAULT,
	XRTFLD_RANGE_DOUBLE,
	XRTFLD_RANGE_FLOAT,
	XRTFLD_RANGE_INT,
	XRTFLD_RANGE_LONG,
	XRTFLD_RANGE_SHORT,
	XRTFLD_RANGE_UNSIGNED_CHAR,
	XRTFLD_RANGE_UNSIGNED_INT,
	XRTFLD_RANGE_UNSIGNED_LONG,
	XRTFLD_RANGE_UNSIGNED_SHORT
} XrtFldRange;
#define XrtFldRange unsigned char

typedef enum {
	XRTFLD_ARROW_NONE = 0,
	XRTFLD_ARROW_WEDGE,
	XRTFLD_ARROW_WITH_UNDERBAR,
	XRTFLD_ARROW_CUSTOM
} XrtFldArrowType;
#define XrtFldArrowType unsigned char

/* Stay out of range of the Motif reasons */
typedef enum {
	XRTFLD_REASON_COMPLETE = 200,
	XRTFLD_REASON_CONVERT,
	XRTFLD_REASON_ENTER,
	XRTFLD_REASON_ERROR,
	XRTFLD_REASON_EXIT,
	XRTFLD_REASON_MENU_BEGIN,
	XRTFLD_REASON_MENU_END,
	XRTFLD_REASON_SPIN_BEGIN,
	XRTFLD_REASON_SPIN_END,
	XRTFLD_REASON_VALIDATE,
 	XRTFLD_REASON_CALENDAR_BEGIN,
	XRTFLD_REASON_CALENDAR_END
} XrtFldReason;
#define XrtFldReason int

typedef struct {
	int			reason;			/* Read-only */
	XEvent		*event;			/* Read-only */
	Boolean		doit;			/* Initially True */
	struct tm	*date;
} XrtFldCalendarCallbackStruct;

typedef struct {
	int reason;					/* Read-only */
	XEvent *event;				/* Read-only */
	String value;
} XrtFldCompleteCallbackStruct;

typedef struct {
	int reason;					/* Read-only */
	XEvent *event;				/* Read-only */
	XrtFldAction action;		/* Read-only */
	XmTextPosition startPos, endPos; /* Read-only */
	XmTextPosition currInsert; 	/* Read-only */
	XmTextPosition newInsert;
	XmTextBlock	text;
	String value;
} XrtFldConvertCallbackStruct;

typedef struct {
    String abbrev_month_names[12];  	/* abbreviated month names   */
    String month_names[12];         	/* full month names          */
    String abbrev_weekday_names[7];  	/* abbreviated weekday names */
    String weekday_names[7];         	/* full weekday names        */
	String time_format;   				/* time format 				 */
    String sdate_format;  				/* short date format 		 */
    String dtime_format;  				/* date/time format          */
    String am_string;                	/* AM string                 */
    String pm_string;                	/* PM string                 */
	String ldate_format;             	/* long date format */
    String abbrev_tz;                 	/* time zone abbreviation    */
} XrtFldDTconv;

typedef struct {
	int reason;					/* Read-only */
	XEvent *event;				/* Read-only */
	String value;				/* Read-only */
	XmString prompt_string;		/* Read-only */
} XrtFldEnterCallbackStruct;

typedef struct {
	int reason;					/* Read-only */
	XEvent *event;				/* Read-only */
	int text_reason;			/* Read-only */
	XrtFldAction action;		/* Read-only */
	XrtFldError error;
	Boolean is_modified;
	XmTextPosition startPos, endPos;	/* Read-only */
	XmTextPosition currInsert;	/* Read-only */
	XmTextPosition newInsert;
	XmTextBlock	text;
	XmString error_string;
	Boolean display;			/* Initially False */
	Boolean traverse;			/* Initially True */
} XrtFldErrorCallbackStruct;

typedef struct {
	int reason;					/* Read-only */
	XEvent *event;				/* Read-only */
	int text_reason;			/* Read-only */
	Boolean is_modified;
	String value;				/* Read-only */
	Boolean traverse;			/* Initially True */
} XrtFldExitCallbackStruct;

typedef struct {
	Widget *field_list;
	int num_field_list;
	Widget *invalid_list;
	int num_invalid_list;
	Widget *default_list;
	int num_default_list;
} XrtFldFieldData;

typedef struct {
	int reason;					/* Read-only */
	XEvent *event;				/* Read-only */
	int position;				/* Read-only */
	String value;
	Boolean	doit;				/* Initially True */
} XrtFldMenuCallbackStruct;

typedef struct {
	int reason;					/* Read-only */
	XEvent *event;				/* Read-only */
	XrtFldDirection	direction;	/* Read-only */
	Boolean at_boundary;		/* Read-only */
	Boolean doit;				/* Initially True */
} XrtFldSpinCallbackStruct;

typedef struct {
	int reason;					/* Read-only */
	XEvent *event;				/* Read-only */
	XrtFldAction action;		/* Read-only */
	int num_calls;				/* Read-only */
	XmTextPosition startPos, endPos;	/* Read-only */
	XmTextPosition currInsert;	/* Read-only */
	XmTextPosition newInsert;
	XmTextBlock text;
	Boolean	doit;				/* Initially True */
	String value;
} XrtFldValidateCallbackStruct;

/*
 * XrtField externs for application accessible functions
 */
#define XmIsXrtField(w) XtIsSubclass((w), xmXrtFieldWidgetClass)
#define XmIsXrtCurrencyField(w) XtIsSubclass((w),xmXrtCurrencyFieldWidgetClass)
#define XmIsXrtDateField(w) XtIsSubclass((w), xmXrtDateFieldWidgetClass)
#define XmIsXrtFloatField(w) XtIsSubclass((w), xmXrtFloatFieldWidgetClass)
#define XmIsXrtIntField(w) XtIsSubclass((w), xmXrtIntFieldWidgetClass)
#define XmIsXrtStringField(w) XtIsSubclass((w), xmXrtStringFieldWidgetClass)

#if !defined(_NO_PROTO) || defined(DEC_ULTRIX)

#if defined(__cplusplus)
extern "C" {
#endif

extern Widget XmCreateXrtStringField(Widget parent, String name, Arg *args, int nargs);
extern Widget XmCreateXrtDateField(Widget parent, String name, Arg *args, int nargs);
extern Widget XmCreateXrtCurrencyField(Widget parent, String name, Arg *args, int nargs);
extern Widget XmCreateXrtIntField(Widget parent, String name, Arg *args, int nargs);
extern Widget XmCreateXrtFloatField(Widget parent, String name, Arg *args, int nargs);

extern Boolean XrtFldCheckFields(Widget parent, XrtFldFieldData *data);
extern void XrtFldFieldDataFree(XrtFldFieldData *data);
extern void XrtFldCvtLongToTime(long value, struct tm *date);
extern Boolean XrtFldCvtTimeToLong(struct tm *date, long *value);
extern Boolean XrtFldCvtStringToDate(String input, String mask,
								 int millenium_threshold, struct tm *result);
extern Boolean XrtFldCvtStringToTime(String input, String mask,
									 struct tm *result);
extern XtArgVal XrtFldDoubleToArgVal(double);
extern Widget XrtFldGetField(Widget parent, String name, WidgetClass fld_class,
					  Arg *arglist, int argcount);
extern String XrtFldGetDisplayValue(Widget w);
extern Boolean XrtFldGetPassword(Widget w, String *string, char echo_char,
								 XrtFldConvertCallbackStruct *cbs);
extern void XrtFldSetReverseConverters(void);
extern int XrtFldMrmInitialize(void);
extern Boolean XrtFldValidateValue(Widget w);
extern Boolean XrtFldSetDefaultLocaleStruct(const struct lconv *usr_lconv,
											const XrtFldDTconv *usr_dtconv);
extern void XrtFldGetDateLocale(XrtFldDTconv *data);
extern void XrtFldGetNumericLocale(struct lconv *data);
extern void XrtFldGetCurrencyLocale(struct lconv *data);

#if defined(__cplusplus)
}
#endif

#else	/* _NO_PROTO */

extern Widget XmCreateXrtField();
extern Widget XmCreateXrtStringField();
extern Widget XmCreateXrtDateField();
extern Widget XmCreateXrtCurrencyField();
extern Widget XmCreateXrtIntField();
extern Widget XmCreateXrtFloatField();
extern XtArgVal XrtFldDoubleToArgVal();
extern Boolean	XrtFldCheckFields();
extern void XrtFldCvtLongToTime();
extern Boolean XrtFldCvtStringToDate();
extern Boolean XrtFldCvtStringToTime();
extern Boolean XrtFldCvtTimeToLong();
extern void XrtFldFieldDataFree();
extern String XrtFldGetDisplayValue();
extern void XrtFldGetDateLocale();
extern void XrtFldGetNumericLocale();
extern void XrtFldGetCurrencyLocale();
extern Boolean XrtFldSetDefaultLocaleStruct();
extern Widget XrtFldGetField();
extern Boolean XrtFldGetPassword();
extern void XrtFldSetReverseConverters();
extern int XrtFldMrmInitialize();
extern Boolean XrtFldValidateValue();

#endif	/* _NO_PROTO */

#endif /* _XrtField_h */
