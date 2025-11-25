/******************************************************************************
*
* Copyright (c) 2000, KL GROUP INC.  All Rights Reserved.
* http://www.klgroup.com
*
* This file is provided for demonstration and educational uses only.
* Permission to use, copy, modify and distribute this file for
* any purpose and without fee is hereby granted, provided that the
* above copyright notice and this permission notice appear in all
* copies, and that the name of KL Group not be used in advertising
* or publicity pertaining to this material without the specific,
* prior written permission of an authorized representative of
* KL Group.
*
* KL GROUP MAKES NO REPRESENTATIONS OR WARRANTIES ABOUT THE SUITABILITY
* OF THE SOFTWARE, EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED
* TO THE IMPLIED WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR
* PURPOSE, OR NON-INFRINGEMENT. KL GROUP SHALL NOT BE LIABLE FOR ANY
* DAMAGES SUFFERED BY USERS AS A RESULT OF USING, MODIFYING OR
* DISTRIBUTING THIS SOFTWARE OR ITS DERIVATIVES.
*
******************************************************************************/

/*
 * XrtField.hxx - XRT/Field widget C++ header file
 */
#ifndef _XrtField_hxx
#define _XrtField_hxx

#include <Xm/XrtField.h>

#ifdef XRTFIELD_CXX
static char	sccsid[] = "@(#)XrtField.hxx	2.2 00/03/21     KL Group Inc.";
#endif

// Token pasting macro:
// NOTE: If you are using older CC compiler from Sun, then use
// -DTOKEN_PASTING_BROKEN in the Makefile

#ifdef TOKEN_PASTING_BROKEN
#	define XRTFLD_NAME2(a,b) a/**/b
#else
#	define XRTFLD_NAME2(a,b) a##b
#endif

// Set, Get resource for XRT Field Classes
#define XRTFLD_SG_RESOURCE(NAME,TYPE) 	\
  void XRTFLD_NAME2(set,NAME) (TYPE val) { \
    XtSetArg(args[0], XRTFLD_NAME2(XmNxrtFld,NAME), val); \
	XtSetValues(widget, args, 1); \
  } \
  TYPE XRTFLD_NAME2(get,NAME) (TYPE* val=0) { 	\
	TYPE gval; \
    TYPE *tmpval = &gval; \
    if (val) \
		tmpval=val; \
    XtSetArg(args[0], XRTFLD_NAME2(XmNxrtFld,NAME), tmpval); \
  	XtGetValues(widget, args, 1); \
    return (*tmpval); \
  }									

// Set, Get resource for XRT Field resources of type double
#define XRTFLD_SG_DBL_RESOURCE(NAME) 	\
  void XRTFLD_NAME2(set,NAME) (double val) { \
    XtSetArg(args[0], XRTFLD_NAME2(XmNxrtFld,NAME), XrtFldDoubleToArgVal((double)val)); \
	XtSetValues(widget, args, 1); \
  } \
  double XRTFLD_NAME2(get,NAME) (double* val=0) { 	\
	double gval; \
    double *tmpval = &gval; \
    if (val) \
		tmpval=val; \
    XtSetArg(args[0], XRTFLD_NAME2(XmNxrtFld,NAME), tmpval); \
  	XtGetValues(widget, args, 1); \
    return (*tmpval); \
  }

// Get resource
#define XRTFLD_G_RESOURCE(NAME,TYPE) 	\
  TYPE XRTFLD_NAME2(get,NAME) (TYPE* val=0) { 	\
	TYPE gval; 	\
    TYPE *tmpval = &gval; \
    if (val) \
		tmpval=val; \
    XtSetArg(args[0], XRTFLD_NAME2(XmNxrtFld,NAME), tmpval); \
  	XtGetValues(widget, args, 1); \
    return (*tmpval); \
  }

// Set, Get resource for XRT SpinBox and ComboBox Classes
#define XRT_SG_RESOURCE(NAME,TYPE) 	\
  void XRTFLD_NAME2(set,NAME) (TYPE val) { \
    XtSetArg(args[0], XRTFLD_NAME2(XmNxrt,NAME), val); \
	XtSetValues(widget, args, 1); \
  } \
  TYPE XRTFLD_NAME2(get,NAME) (TYPE* val=0) { 	\
	TYPE gval; \
    TYPE *tmpval = &gval; \
    if (val) \
		tmpval=val; \
    XtSetArg(args[0], XRTFLD_NAME2(XmNxrt,NAME), tmpval); \
  	XtGetValues(widget, args, 1); \
    return (*tmpval); \
  }									

// Get resource
#define XRT_G_RESOURCE(NAME,TYPE) 	\
  TYPE XRTFLD_NAME2(get,NAME) (TYPE* val=0) { 	\
	TYPE gval; 	\
    TYPE *tmpval = &gval; \
    if (val) \
		tmpval=val; \
    XtSetArg(args[0], XRTFLD_NAME2(XmNxrt,NAME), tmpval); \
  	XtGetValues(widget, args, 1); \
    return (*tmpval); \
  }

class XrtComboBox {
public:

// Constructor
XrtComboBox(Widget parent, String name, Arg *arglist, int argcount)
{
	widget = XmCreateXrtComboBox(parent, name, arglist, argcount);
} 

// Destructor
virtual ~XrtComboBox() { XtDestroyWidget(widget); }

Widget getWidget() { return (widget); }

// XrtComboBox Resource 
XRT_G_RESOURCE(ComboArrow,Widget)
XRT_SG_RESOURCE(ComboArrowType,XrtFldArrowType)
XRT_G_RESOURCE(ComboField,Widget)
XRT_SG_RESOURCE(ComboSpacing,short)

// widget routines
void addCallback(String name, XtCallbackProc callback, XtPointer client_data)
{
	XtAddCallback(widget, name, callback, client_data);
}

void destroy(void)			{ XtDestroyWidget(widget); }
Display * getDisplay(void) 	{ return XtDisplay(widget); }
String getName(void)		{ return XtName(widget); }
Widget getParent(void)		{ return XtParent(widget); }
Boolean isManaged(void)		{ return XtIsManaged(widget); }
Boolean isRealized(void)	{ return XtIsRealized(widget); }
void manageChild(void)		{ XtManageChild(widget); }


protected:
	Widget widget;

	Arg args[1]; 	// Needed for inline methods XRTFLD_SG_RESOURCE and G_RESOURCE
};

class XrtSpinBox {
public:

// Constructor
XrtSpinBox(Widget parent, String name, Arg *arglist, int argcount)
{
	widget = XmCreateXrtSpinBox(parent, name, arglist, argcount);
} 

// Destructor
virtual ~XrtSpinBox() { XtDestroyWidget(widget); }

Widget getWidget() { return (widget); }

// RESOURCES
// XRT/SpinBox Resource 
XRT_G_RESOURCE(SpinArrowLayout,XrtSpinArrowLayout)
XRT_SG_RESOURCE(SpinArrowType,XrtFldArrowType)
XRT_G_RESOURCE(SpinDecrArrow,Widget)
XRT_G_RESOURCE(SpinField,Widget)
XRT_G_RESOURCE(SpinIncrArrow,Widget)
XRT_SG_RESOURCE(SpinSpacing,short)
XRT_SG_RESOURCE(SpinType,XrtSpinType)


// widget routines
void addCallback(String name, XtCallbackProc callback, XtPointer client_data)
{
	XtAddCallback(widget, name, callback, client_data);
}

void destroy(void)			{ XtDestroyWidget(widget); }
Display * getDisplay(void) 	{ return XtDisplay(widget); }
String getName(void)		{ return XtName(widget); }
Widget getParent(void)		{ return XtParent(widget); }
Boolean isManaged(void)		{ return XtIsManaged(widget); }
Boolean isRealized(void)	{ return XtIsRealized(widget); }
void manageChild(void)		{ XtManageChild(widget); }

protected:
	Widget widget;

	Arg args[1]; 	// Needed for inline methods XRTFLD_SG_RESOURCE and G_RESOURCE
};

class XrtField {
public:

// Constructor
XrtField() {} 

// Destructor
virtual ~XrtField() { XtDestroyWidget(widget); }

Widget getWidget() { return (widget); }

// XrtField Resources
XRTFLD_SG_RESOURCE(AllowNull,Boolean)
XRTFLD_SG_RESOURCE(Case,XrtFldCase)
XRTFLD_SG_RESOURCE(CompleteCallback,XtCallbackList)
XRTFLD_SG_RESOURCE(ConvertCallback,XtCallbackList)
XRTFLD_SG_RESOURCE(DefaultBackground,Pixel)
XRTFLD_SG_RESOURCE(DefaultForeground,Pixel)
XRTFLD_SG_RESOURCE(DisplayFormat,XrtFldFormat)
XRTFLD_SG_RESOURCE(DisplayHorizScrollBar,XrtFldDispScrollBar)
XRTFLD_SG_RESOURCE(DisplayVertScrollBar,XrtFldDispScrollBar)
XRTFLD_SG_RESOURCE(EditFormat,XrtFldFormat)
XRTFLD_SG_RESOURCE(EnterCallback,XtCallbackList)
XRTFLD_SG_RESOURCE(ErrorBackground,Pixel)
XRTFLD_SG_RESOURCE(ErrorCallback,XtCallbackList)
XRTFLD_SG_RESOURCE(ErrorForeground,Pixel)
XRTFLD_SG_RESOURCE(ErrorString,XmString)
XRTFLD_SG_RESOURCE(ExitCallback,XtCallbackList)
XRTFLD_SG_RESOURCE(InvalidChars,String)
XRTFLD_G_RESOURCE(IsDefault,Boolean)
XRTFLD_G_RESOURCE(IsModified,Boolean)
XRTFLD_G_RESOURCE(IsValid,Boolean)
XRTFLD_G_RESOURCE(LastError,XrtFldError)
XRTFLD_SG_RESOURCE(Mask,String)
XRTFLD_SG_RESOURCE(MaskChars,String)
XRTFLD_SG_RESOURCE(MatchMask,XrtFldMatchMask)
XRTFLD_SG_RESOURCE(MatchPickList,Boolean)
XRTFLD_SG_RESOURCE(MaxLineLength,int)
XRTFLD_SG_RESOURCE(MaxLines,int)
XRTFLD_SG_RESOURCE(MenuAlignment,XrtFldMenuAlignment)
XRTFLD_SG_RESOURCE(MenuCallback,XtCallbackList)
XRTFLD_SG_RESOURCE(Overstrike,Boolean)
XRTFLD_SG_RESOURCE(PickListIndex, int)
XRTFLD_SG_RESOURCE(PromptString,XmString)
XRTFLD_SG_RESOURCE(Range,XrtFldRange)
XRTFLD_SG_RESOURCE(SearchPolicy,XrtFldSearchPolicy)
XRTFLD_SG_RESOURCE(SpinCallback, XtCallbackList)
XRTFLD_SG_RESOURCE(ValidateCallback,XtCallbackList)
XRTFLD_SG_RESOURCE(ValidChars,String)
XRTFLD_SG_RESOURCE(VisibleItemCount,int)

XRTFLD_SG_RESOURCE(AutoComplete,Boolean)
XRTFLD_SG_RESOURCE(CreatePopups,Boolean)
XRTFLD_SG_RESOURCE(PopupType,XrtFldPopupType)

// widget routines
void addCallback(String name, XtCallbackProc callback, XtPointer client_data)
{
	XtAddCallback(widget, name, callback, client_data);
}

void destroy(void)			{ XtDestroyWidget(widget); }
Display * getDisplay(void) 	{ return XtDisplay(widget); }
String getName(void)		{ return XtName(widget); }
Widget getParent(void)		{ return XtParent(widget); }
Boolean isManaged(void)		{ return XtIsManaged(widget); }
Boolean isRealized(void)	{ return XtIsRealized(widget); }
void manageChild(void)		{ XtManageChild(widget); }

// Procedures
String getDisplayValue()
{
	return (XrtFldGetDisplayValue(widget));
}

protected:
	Widget widget;

	Arg args[1]; 	// Needed for inline methods XRTFLD_SG_RESOURCE and G_RESOURCE
};

// Declare XrtString drived from XrtField Class
class XrtString : public XrtField {
public:

// Constructor
XrtString(Widget parent, String name, Arg *arglist, int argcount)
{
	widget = XmCreateXrtStringField(parent, name, arglist, argcount);
}

// Destructor
~XrtString() {}

// RESOURCES
// XrtStringField Resources
XRTFLD_SG_RESOURCE(DefaultValue,String)
XRTFLD_SG_RESOURCE(InternalValue,String)
XRTFLD_SG_RESOURCE(Max,String)
XRTFLD_SG_RESOURCE(Min,String)
XRTFLD_SG_RESOURCE(PickList,String*)
};

class XrtDate : public XrtField {
public:

// Constructor
XrtDate(Widget parent, String name, Arg *arglist, int argcount)
{
	widget = XmCreateXrtDateField(parent, name, arglist, argcount);
}

// Destructor
~XrtDate() {}

// XrtDateField Resources
//XRTFLD_SG_RESOURCE(CounterIncrement,struct tm*)
XRTFLD_SG_RESOURCE(DefaultValue,struct tm*)
XRTFLD_SG_RESOURCE(DisplayFormatString, String)
XRTFLD_SG_RESOURCE(EnterFormatList, String*)
XRTFLD_SG_RESOURCE(InternalValue,struct tm*)
XRTFLD_SG_RESOURCE(InternalValueLong,long)
XRTFLD_SG_RESOURCE(Max,struct tm*)
XRTFLD_SG_RESOURCE(MilleniumThreshold,int)
XRTFLD_SG_RESOURCE(Min,struct tm*)
XRTFLD_SG_RESOURCE(PickList,struct tm**)

XRTFLD_SG_RESOURCE(Calendar,Widget)
XRTFLD_SG_RESOURCE(CalendarCallback,XtCallbackList)
XRTFLD_SG_RESOURCE(SpinPolicy,XrtFldSpinPolicy)
};

// Declare XrtFloat drived from XrtField Class
class XrtFloat : public XrtField {
public:

// Constructor
XrtFloat(Widget parent, String name, Arg *arglist, int argcount)
{
	widget = XmCreateXrtFloatField(parent, name, arglist, argcount);
}

// Psedo Constructor (will be solid by derived class )
XrtFloat() {}


// Destructor
virtual ~XrtFloat() {}

// XrtFloatField Resources
XRTFLD_SG_DBL_RESOURCE(CounterIncrement)
XRTFLD_SG_RESOURCE(DecimalPlaces,int)
XRTFLD_SG_DBL_RESOURCE(DefaultValue)
XRTFLD_SG_RESOURCE(DisplayFormat, XrtFldFormat)
XRTFLD_SG_RESOURCE(DisplayFormatString, String)
XRTFLD_SG_RESOURCE(EditFormat, XrtFldFormat)
XRTFLD_SG_DBL_RESOURCE(InternalValue)
XRTFLD_SG_RESOURCE(LeadingZero, Boolean)
XRTFLD_SG_DBL_RESOURCE(Max)
XRTFLD_SG_DBL_RESOURCE(Min)
XRTFLD_SG_RESOURCE(NegativeFormat, XrtFldNegFormat)
XRTFLD_SG_RESOURCE(PickList,double*)
XRTFLD_SG_RESOURCE(Range,XrtFldRange)

};

// Declare XrtCurrency drived from XrtFloat Class
class XrtCurrency : public XrtFloat {
public:

// Constructor
XrtCurrency(Widget parent, String name, Arg *arglist, int argcount):XrtFloat()
{
	widget = XmCreateXrtCurrencyField(parent, name, arglist, argcount);
}

// Destructor
~XrtCurrency() {}

// RESOURCES
// all XRT/Currency Resources derived from XRT/Float
XRTFLD_SG_RESOURCE(DisplayFormat, XrtFldFormat)
XRTFLD_SG_RESOURCE(EditFormat, XrtFldFormat)
XRTFLD_SG_RESOURCE(NegativeFormat, XrtFldNegFormat)

};


// Declare XrtInt drived from XrtField Class
class XrtInt : public XrtField {
public:

// Constructor
XrtInt(Widget parent, String name, Arg *arglist, int argcount)
{
	widget = XmCreateXrtIntField(parent, name, arglist, argcount);
}

// Destructor
~XrtInt() {}

// RESOURCES
// XRT/Int Resource
XRTFLD_SG_RESOURCE(CounterIncrement,long)
XRTFLD_SG_RESOURCE(DefaultValue,long)
XRTFLD_SG_RESOURCE(DisplayFormat, XrtFldFormat)
XRTFLD_SG_RESOURCE(DisplayFormatString, String)
XRTFLD_SG_RESOURCE(EditFormat, XrtFldFormat)
XRTFLD_SG_RESOURCE(InternalValue,long)
XRTFLD_SG_RESOURCE(Max,long)
XRTFLD_SG_RESOURCE(Min,long)
XRTFLD_SG_RESOURCE(NegativeFormat, XrtFldNegFormat)
XRTFLD_SG_RESOURCE(PickList,long*)
XRTFLD_SG_RESOURCE(Range,XrtFldRange)

};


class XrtCalendar {
public:

// Constructor
XrtCalendar(Widget parent, String name, Arg *arglist, int argcount)
{
	widget = XmCreateXrtCalendar(parent, name, arglist, argcount);
} 

// Destructor
virtual ~XrtCalendar() { XtDestroyWidget(widget); }

Widget getWidget() { return (widget); }

// XrtCalendar Resource 
XRT_SG_RESOURCE(CalendarCellMargin,Dimension)
XRT_SG_RESOURCE(CalendarCellHighlightColor,Pixel)
XRT_SG_RESOURCE(CalendarCellHighlightThickness,Dimension)

// Following resources can only be specified "on create".
// Use constructor for XrtCalendar to specify these resources in arglist
// XRT_SG_RESOURCE(CalendarCreateMonth,Boolean) 
// XRT_SG_RESOURCE(CalendarCreateTime,Boolean)
// XRT_SG_RESOURCE(CalendarCreateYear,Boolean)
// XRT_SG_RESOURCE(CalendarEnabled,Boolean)

XRT_SG_RESOURCE(CalendarFirstDayOfWeek,int)
XRT_SG_RESOURCE(CalendarFullWeekdayNames,Boolean)
XRT_SG_RESOURCE(CalendarHeaderNumChars,int)
XRT_SG_RESOURCE(CalendarHeaderBackground,Pixel)
XRT_SG_RESOURCE(CalendarHeaderFontList,XmFontList)
XRT_SG_RESOURCE(CalendarHeaderForeground,Pixel)
XRT_SG_RESOURCE(CalendarMarginBottom,Dimension)
XRT_SG_RESOURCE(CalendarMarginLeft,Dimension)
XRT_SG_RESOURCE(CalendarMarginRight,Dimension)
XRT_SG_RESOURCE(CalendarMarginTop,Dimension)
XRT_SG_RESOURCE(CalendarMaxRollDate,struct tm *)
XRT_SG_RESOURCE(CalendarMinRollDate,struct tm *)
XRT_SG_RESOURCE(CalendarModifyCallback,XtCallbackList)
XRT_SG_RESOURCE(CalendarSpecialDayBackground,Pixel)
XRT_SG_RESOURCE(CalendarSpecialDayForeground,Pixel)
XRT_SG_RESOURCE(CalendarSpecialDays,XrtCalendarSpecialDay **)
XRT_SG_RESOURCE(CalendarSelectedBackground,Pixel)
XRT_SG_RESOURCE(CalendarSelectedForeground,Pixel)
XRT_SG_RESOURCE(CalendarValue,struct tm *)
XRT_SG_RESOURCE(CalendarValueLong,long)

// widget routines
void addCallback(String name, XtCallbackProc callback, XtPointer client_data)
{
	XtAddCallback(widget, name, callback, client_data);
}

void destroy(void)			{ XtDestroyWidget(widget); }
Display * getDisplay(void) 	{ return XtDisplay(widget); }
String getName(void)		{ return XtName(widget); }
Widget getParent(void)		{ return XtParent(widget); }
Boolean isManaged(void)		{ return XtIsManaged(widget); }
Boolean isRealized(void)	{ return XtIsRealized(widget); }
void manageChild(void)		{ XtManageChild(widget); }

// static methods for XrtCalendarSpecialDay
static XrtCalendarSpecialDay ** dupSpecialDays(XrtCalendarSpecialDay ** sday) {
	return XrtCalendarDupSpecialDays(sday);
}
static Boolean freeSpecialDays(XrtCalendarSpecialDay ** sday) {
	return XrtCalendarFreeSpecialDays(sday);
}

// instance methods to manipulate special day resource
Boolean addSpecialDay(XrtCalendarSpecialDay *sday) {
	return XrtCalendarAddSpecialDay(widget, sday);
}
Boolean deleteSpecialDay(XrtCalendarSpecialDay *sday) {
	return XrtCalendarDeleteSpecialDay(widget, sday);
}


protected:
	Widget widget;

	Arg args[1]; 	// Needed for inline methods XRTFLD_SG_RESOURCE and G_RESOURCE
};

#undef XRTFLD_NAME2
#undef XRTFLD_SG_RESOURCE
#undef XRTFLD_SG_DBL_RESOURCE
#undef XRTFLD_G_RESOURCE
#undef XRT_SG_RESOURCE
#undef XRT_G_RESOURCE

#endif












