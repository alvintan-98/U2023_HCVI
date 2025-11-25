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
 * XrtGauge.hxx - XRT/gauge widget C++ header file
 */
#ifndef _XrtGauge_hxx
#define _XrtGauge_hxx

#include <Xm/XrtGaugeAll.h>

#ifdef XRTGAUGE_CXX
static char	sccsid[] = "@(#)XrtGauge.hxx	1.12 00/03/21     KL Group Inc.";
#endif

/**
 * Type of function registered with the #XmNxrtGaDrawFunc resource or widgets
 * and objects.
 */
#ifdef _NO_PROTO
typedef void (*XrtGaDrawFunc) ();
#else
typedef void (*XrtGaDrawFunc) (XrtGaObject object, XtPointer user_data);
#endif

// Token pasting macro:
// NOTE: If you are using older CC compiler from Sun, then use
// -DTOKEN_PASTING_BROKEN in the Makefile

#ifdef TOKEN_PASTING_BROKEN
#	define XRTGA_NAME2(a,b) a/**/b
#else
#	define XRTGA_NAME2(a,b) a##b
#endif


// Set, Get resource for XRT Gauge Classes
#define XRTGA_SG_RESOURCE(NAME,TYPE)  \
  void XRTGA_NAME2(set,NAME) (TYPE val) { \
    XtSetArg(args[0], XRTGA_NAME2(XmNxrtGa,NAME), val); \
    XtSetValues(widget, args, 1); \
  } \
  TYPE XRTGA_NAME2(get,NAME) (TYPE* val=0) { 	\
    TYPE gval; \
    TYPE *tmpval = &gval; \
    if (val) \
        tmpval=val; \
    XtSetArg(args[0], XRTGA_NAME2(XmNxrtGa,NAME), tmpval); \
  	XtGetValues(widget, args, 1); \
    return (*tmpval); \
  }
  
// Set resource of type double
#define XRTGA_S_DOUBLE_RESOURCE(NAME)  \
  void XRTGA_NAME2(set,NAME) (double val) { \
    XtSetArg(args[0], XRTGA_NAME2(XmNxrtGa,NAME), XrtGaDoubleToArgVal(val)); \
    XtSetValues(widget, args, 1); \
  } 


// Get resource
#define XRTGA_G_RESOURCE(NAME,TYPE) 	\
  TYPE XRTGA_NAME2(get,NAME) (TYPE* val=0) { 	\
	TYPE gval; 	\
    TYPE *tmpval = &gval; \
    if (val) \
		tmpval=val; \
    XtSetArg(args[0], XRTGA_NAME2(XmNxrtGa,NAME), tmpval); \
  	XtGetValues(widget, args, 1); \
    return (*tmpval); \
  }

// Set, Get resource of type double 
#define XRTGA_SG_DOUBLE_RESOURCE(NAME) \
	XRTGA_S_DOUBLE_RESOURCE(NAME)	\
	XRTGA_G_RESOURCE(NAME, double)


/******************************************************************/

// NOTE: If you are using older CC compiler from Sun, then use
// -DTOKEN_PASTING_BROKEN in the Makefile
#ifdef TOKEN_PASTING_BROKEN
#	define MOTIF_NAME2(a,b) a/**/b
#else
#	define MOTIF_NAME2(a,b) a##b
#endif

// Set, Get resource inherited by XRT/gauge
#define MOTIF_SG_RESOURCE(name,Name,TYPE) 	\
  void MOTIF_NAME2(set,Name) (TYPE val) { \
    XtSetArg(args[0], MOTIF_NAME2(XmN,name), val); \
	XtSetValues(widget, args, 1); \
  } \
  TYPE MOTIF_NAME2(get,Name) (TYPE* val=0) { 	\
	TYPE gval; \
    TYPE *tmpval = &gval; \
    if (val) \
		tmpval=val; \
    XtSetArg(args[0], MOTIF_NAME2(XmN,name), tmpval); \
  	XtGetValues(widget, args, 1); \
    return (*tmpval); \
  }									

// Get resource
#define MOTIF_G_RESOURCE(name,Name,TYPE) 	\
  TYPE MOTIF_NAME2(get,Name) (TYPE* val=0) { 	\
	TYPE gval; 	\
    TYPE *tmpval = &gval; \
    if (val) \
		tmpval=val; \
    XtSetArg(args[0], MOTIF_NAME2(XmN,name), tmpval); \
  	XtGetValues(widget, args, 1); \
    return (*tmpval); \
  }


/****************************************************************
 *              XrtGaCircularDial			
 ****************************************************************/
class XrtGaCircularDial {

public:

// Constructors
XrtGaCircularDial(Widget parent, String name, Arg *arglist, int argcount)
{
	widget = XmCreateXrtGaCircularDial(parent, name, arglist, argcount);
} 

// Destructor
virtual ~XrtGaCircularDial() { XtDestroyWidget(widget); }

/****************************************************************
 * RESOURCE MEMBER FUNCTIONS
 ****************************************************************/
MOTIF_SG_RESOURCE(background,Background,Pixel)
MOTIF_SG_RESOURCE(foreground,Foreground,Pixel)
XRTGA_SG_RESOURCE(Border,XrtGaBorder)
XRTGA_SG_RESOURCE(CircularScale,XrtGaObject)
XRTGA_G_RESOURCE(CounterList,XrtGaList)
XRTGA_SG_RESOURCE(Debug,Boolean)
XRTGA_SG_RESOURCE(DoubleBuffer,Boolean)
XRTGA_SG_RESOURCE(Frame,XrtGaObject)
XRTGA_SG_RESOURCE(HighlightColor,Pixel)
XRTGA_SG_RESOURCE(HighlightSelectedState,Boolean)
XRTGA_SG_RESOURCE(Image,XrtGaImage)
XRTGA_SG_RESOURCE(ImageLayout,XrtGaImageLayout)
XRTGA_SG_DOUBLE_RESOURCE(LineInnerRadius)
XRTGA_SG_DOUBLE_RESOURCE(LineOuterRadius)
XRTGA_SG_DOUBLE_RESOURCE(OffsetDistance)
XRTGA_SG_RESOURCE(OffsetType,XrtGaOffsetType)
XRTGA_SG_RESOURCE(Marker,XrtGaObject)
XRTGA_G_RESOURCE(RangeList,XrtGaList)
XRTGA_G_RESOURCE(RenderList,XrtGaList)
XRTGA_SG_RESOURCE(Repaint,Boolean)
XRTGA_G_RESOURCE(StateList,XrtGaList)
XRTGA_SG_RESOURCE(Switch,XrtGaObject)
XRTGA_G_RESOURCE(TextList,XrtGaList)
XRTGA_G_RESOURCE(TickList,XrtGaList)
XRTGA_SG_RESOURCE(UseRenderList,Boolean)

// Resource Callback Functions
XRTGA_SG_RESOURCE(ExposeCallback,XtCallbackList)
XRTGA_SG_RESOURCE(InteractionCallback,XtCallbackList)
XRTGA_SG_RESOURCE(MapCallback,XtCallbackList)

XRTGA_SG_RESOURCE(ResizeCallback,XtCallbackList)

// widget routines
void addCallback(String name, XtCallbackProc callback, XtPointer client_data)
{
	XtAddCallback(widget, name, callback, client_data);
}

/****************************************************************
 * CONVENIENCE FUNCTIONS
 ****************************************************************/

Widget getWidget() 			{ return (widget); }
void destroy(void)			{ XtDestroyWidget(widget); }
Display * getDisplay(void) 	{ return XtDisplay(widget); }
String getName(void)		{ return XtName(widget); }
Widget getParent(void)		{ return XtParent(widget); }
Boolean isManaged(void)		{ return XtIsManaged(widget); }
Boolean isRealized(void)	{ return XtIsRealized(widget); }
void manageChild(void)		{ XtManageChild(widget); }

protected:
  Widget widget;
  Arg args[1]; 	// Needed for inline methods XRTGA_SG_RESOURCE and G_RESOURCE
};


/****************************************************************
 *              XrtGaCircularGauge			
 ****************************************************************/
class XrtGaCircularGauge {

public:

// Constructors
XrtGaCircularGauge(Widget parent, String name, Arg *arglist, int argcount)
{
	widget = XmCreateXrtGaCircularGauge(parent, name, arglist, argcount);
} 

// Destructor
virtual ~XrtGaCircularGauge() { XtDestroyWidget(widget); }

/****************************************************************
 * RESOURCE MEMBER FUNCTIONS
 ****************************************************************/
MOTIF_SG_RESOURCE(background,Background,Pixel)
MOTIF_SG_RESOURCE(foreground,Foreground,Pixel)
XRTGA_SG_RESOURCE(Border,XrtGaBorder)
XRTGA_G_RESOURCE(CenterList,XrtGaList)
XRTGA_G_RESOURCE(CircularScaleList,XrtGaList)
XRTGA_G_RESOURCE(CounterList,XrtGaList)
XRTGA_SG_RESOURCE(Debug,Boolean)
XRTGA_SG_RESOURCE(DoubleBuffer,Boolean)
XRTGA_SG_RESOURCE(Frame,XrtGaObject)
XRTGA_SG_RESOURCE(Image,XrtGaImage)
XRTGA_SG_RESOURCE(ImageLayout,XrtGaImageLayout)
XRTGA_G_RESOURCE(NeedleList,XrtGaList)
XRTGA_G_RESOURCE(RangeList,XrtGaList)
XRTGA_G_RESOURCE(RenderList,XrtGaList)
XRTGA_SG_RESOURCE(Repaint,Boolean)
XRTGA_G_RESOURCE(TextList,XrtGaList)
XRTGA_G_RESOURCE(TickList,XrtGaList)
XRTGA_SG_RESOURCE(UseRenderList,Boolean)   

// Resource Callback Functions
XRTGA_SG_RESOURCE(ExposeCallback,XtCallbackList)
XRTGA_SG_RESOURCE(InteractionCallback,XtCallbackList)
XRTGA_SG_RESOURCE(MapCallback,XtCallbackList)
XRTGA_SG_RESOURCE(ResizeCallback,XtCallbackList)

// widget routines
void addCallback(String name, XtCallbackProc callback, XtPointer client_data)
{
	XtAddCallback(widget, name, callback, client_data);
}


/****************************************************************
 * CONVENIENCE FUNCTIONS
 ****************************************************************/

Widget getWidget() 			{ return (widget); }
void destroy(void)			{ XtDestroyWidget(widget); }
Display * getDisplay(void) 	{ return XtDisplay(widget); }
String getName(void)		{ return XtName(widget); }
Widget getParent(void)		{ return XtParent(widget); }
Boolean isManaged(void)		{ return XtIsManaged(widget); }
Boolean isRealized(void)	{ return XtIsRealized(widget); }
void manageChild(void)		{ XtManageChild(widget); }

protected:
  Widget widget;
  Arg args[1]; 	// Needed for inline methods XRTGA_SG_RESOURCE and G_RESOURCE
};


/****************************************************************
 *              XrtGaLinearDial			
 ****************************************************************/
class XrtGaLinearDial {

public:

// Constructors
XrtGaLinearDial(Widget parent, String name, Arg *arglist, int argcount)
{
	widget = XmCreateXrtGaLinearDial(parent, name, arglist, argcount);
} 

// Destructor
virtual ~XrtGaLinearDial() { XtDestroyWidget(widget); }

/****************************************************************
 * RESOURCE MEMBER FUNCTIONS
 ****************************************************************/
MOTIF_SG_RESOURCE(background,Background,Pixel)
MOTIF_SG_RESOURCE(foreground,Foreground,Pixel)
XRTGA_SG_RESOURCE(Border,XrtGaBorder)
XRTGA_SG_RESOURCE(Debug,Boolean)
XRTGA_SG_RESOURCE(DoubleBuffer,Boolean)
XRTGA_SG_RESOURCE(DrawFunc,XrtGaDrawFunc)
XRTGA_SG_RESOURCE(Frame,XrtGaObject)
XRTGA_SG_RESOURCE(LinearScale,XrtGaObject)
XRTGA_SG_RESOURCE(Image,XrtGaImage)
XRTGA_SG_RESOURCE(ImageLayout,XrtGaImageLayout)
XRTGA_SG_RESOURCE(Indicator,XrtGaObject)
XRTGA_SG_RESOURCE(OnColor,Pixel)
XRTGA_SG_RESOURCE(OnImage,XrtGaImage)
XRTGA_SG_RESOURCE(OffColor,Pixel)
XRTGA_SG_RESOURCE(OffImage,XrtGaImage)
XRTGA_SG_RESOURCE(Shape,XrtGaShape)
XRTGA_G_RESOURCE(RenderList,XrtGaList)
XRTGA_SG_RESOURCE(Repaint,Boolean)
XRTGA_G_RESOURCE(TextList,XrtGaObject)
XRTGA_G_RESOURCE(TickList,XrtGaObject)
XRTGA_SG_RESOURCE(UseRenderList,Boolean)

// Resource Callback Functions
XRTGA_SG_RESOURCE(ExposeCallback,XtCallbackList)
XRTGA_SG_RESOURCE(InteractionCallback,XtCallbackList)
XRTGA_SG_RESOURCE(MapCallback,XtCallbackList)
XRTGA_SG_RESOURCE(ResizeCallback,XtCallbackList)

// widget routines
void addCallback(String name, XtCallbackProc callback, XtPointer client_data)
{
	XtAddCallback(widget, name, callback, client_data);
}

/****************************************************************
 * CONVENIENCE FUNCTIONS
 ****************************************************************/

Widget getWidget() 			{ return (widget); }
void destroy(void)			{ XtDestroyWidget(widget); }
Display * getDisplay(void) 	{ return XtDisplay(widget); }
String getName(void)		{ return XtName(widget); }
Widget getParent(void)		{ return XtParent(widget); }
Boolean isManaged(void)		{ return XtIsManaged(widget); }
Boolean isRealized(void)	{ return XtIsRealized(widget); }
void manageChild(void)		{ XtManageChild(widget); }

protected:
  Widget widget;
  Arg args[1]; 	// Needed for inline methods XRTGA_SG_RESOURCE and G_RESOURCE
};


/****************************************************************
 *              XrtGaLinearGauge			
 ****************************************************************/
class XrtGaLinearGauge {

public:

// Constructors
XrtGaLinearGauge(Widget parent, String name, Arg *arglist, int argcount)
{
	widget = XmCreateXrtGaLinearGauge(parent, name, arglist, argcount);
} 

// Destructor
virtual ~XrtGaLinearGauge() { XtDestroyWidget(widget); }

/****************************************************************
 * RESOURCE MEMBER FUNCTIONS
 ****************************************************************/
MOTIF_SG_RESOURCE(background,Background,Pixel)
MOTIF_SG_RESOURCE(foreground,Foreground,Pixel)
XRTGA_SG_RESOURCE(Border,XrtGaBorder)
XRTGA_SG_RESOURCE(Debug,Boolean)
XRTGA_SG_RESOURCE(DoubleBuffer,Boolean)
XRTGA_SG_RESOURCE(Frame,XrtGaObject)
XRTGA_G_RESOURCE(LinearScaleList,XrtGaList)
XRTGA_SG_RESOURCE(Image,XrtGaImage)
XRTGA_SG_RESOURCE(ImageLayout,XrtGaImageLayout)
XRTGA_G_RESOURCE(IndicatorList,XrtGaList)
XRTGA_G_RESOURCE(RangeList,XrtGaList)
XRTGA_G_RESOURCE(RenderList,XrtGaList)
XRTGA_SG_RESOURCE(Repaint,Boolean)
XRTGA_G_RESOURCE(TextList,XrtGaList)
XRTGA_G_RESOURCE(TickList,XrtGaList)
XRTGA_SG_RESOURCE(UseRenderList,Boolean)

// Resource Callback Functions
XRTGA_SG_RESOURCE(ExposeCallback,XtCallbackList)
XRTGA_SG_RESOURCE(InteractionCallback,XtCallbackList)
XRTGA_SG_RESOURCE(MapCallback,XtCallbackList)
XRTGA_SG_RESOURCE(ResizeCallback,XtCallbackList)

// widget routines
void addCallback(String name, XtCallbackProc callback, XtPointer client_data)
{
	XtAddCallback(widget, name, callback, client_data);
}

/****************************************************************
 * CONVENIENCE FUNCTIONS
 ****************************************************************/

Widget getWidget() 			{ return (widget); }
void destroy(void)			{ XtDestroyWidget(widget); }
Display * getDisplay(void) 	{ return XtDisplay(widget); }
String getName(void)		{ return XtName(widget); }
Widget getParent(void)		{ return XtParent(widget); }
Boolean isManaged(void)		{ return XtIsManaged(widget); }
Boolean isRealized(void)	{ return XtIsRealized(widget); }
void manageChild(void)		{ XtManageChild(widget); }

protected:
  Widget widget;
  Arg args[1]; 	// Needed for inline methods XRTGA_SG_RESOURCE and G_RESOURCE
};


/****************************************************************
 *              XrtGaLEDNumerical			
 ****************************************************************/
class XrtGaLEDNumerical {

public:

// Constructors
XrtGaLEDNumerical(Widget parent, String name, Arg *arglist, int argcount)
{
	widget = XmCreateXrtGaLEDNumerical(parent, name, arglist, argcount);
} 

// Destructor
virtual ~XrtGaLEDNumerical() { XtDestroyWidget(widget); }

/****************************************************************
 * RESOURCE MEMBER FUNCTIONS
 ****************************************************************/

MOTIF_SG_RESOURCE(background,Background,Pixel)
XRTGA_SG_RESOURCE(Border,XrtGaBorder)
XRTGA_SG_RESOURCE(ColorMixPercentage,int)
XRTGA_SG_RESOURCE(Debug,Boolean)
XRTGA_SG_RESOURCE(DecimalPlaces,int)
XRTGA_SG_RESOURCE(DecimalPosition,Position)
XRTGA_SG_RESOURCE(DecimalSize,Dimension)
XRTGA_SG_RESOURCE(DoubleBuffer,Boolean)
XRTGA_SG_RESOURCE(FixedDecimal,Boolean)
XRTGA_SG_RESOURCE(LeadingOne,Boolean)
XRTGA_SG_RESOURCE(LeadingPlusMinus,Boolean)
XRTGA_SG_RESOURCE(LeadingZeros,Boolean)
XRTGA_SG_RESOURCE(NumDigits,int)
XRTGA_SG_RESOURCE(Image,XrtGaImage)
XRTGA_SG_RESOURCE(ImageLayout,XrtGaImageLayout)
XRTGA_SG_RESOURCE(OnColor,Pixel)
XRTGA_SG_RESOURCE(OffColor,Pixel)
XRTGA_SG_RESOURCE(Repaint,Boolean)
XRTGA_SG_RESOURCE(SegmentSpacing,Dimension)
XRTGA_SG_RESOURCE(SegmentWidth,Dimension)
XRTGA_SG_RESOURCE(SlopeOffset,Position)
XRTGA_SG_RESOURCE(SpacingHorizontal,Dimension)
XRTGA_SG_RESOURCE(SpacingVertical,Dimension)
XRTGA_SG_RESOURCE(Text,char *)
XRTGA_SG_DOUBLE_RESOURCE(Value)
XRTGA_SG_RESOURCE(ValueType,XrtGaValueType)

// Resource Callback Functions
XRTGA_SG_RESOURCE(ExposeCallback,XtCallbackList)
XRTGA_SG_RESOURCE(ResizeCallback,XtCallbackList)
XRTGA_SG_RESOURCE(ValueChangedCallback,XtCallbackList)

// widget routines
void addCallback(String name, XtCallbackProc callback, XtPointer client_data)
{
	XtAddCallback(widget, name, callback, client_data);
}

/****************************************************************
 * CONVENIENCE FUNCTIONS
 ****************************************************************/

Widget getWidget() 			{ return (widget); }
void destroy(void)			{ XtDestroyWidget(widget); }
Display * getDisplay(void) 	{ return XtDisplay(widget); }
String getName(void)		{ return XtName(widget); }
Widget getParent(void)		{ return XtParent(widget); }
Boolean isManaged(void)		{ return XtIsManaged(widget); }
Boolean isRealized(void)	{ return XtIsRealized(widget); }
void manageChild(void)		{ XtManageChild(widget); }

protected:
  Widget widget;
  Arg args[1]; 	// Needed for inline methods XRTGA_SG_RESOURCE and G_RESOURCE
};


/****************************************************************
 *              XrtGaLEDIcon			
 ****************************************************************/
class XrtGaLEDIcon {

public:

// Constructors
XrtGaLEDIcon(Widget parent, String name, Arg *arglist, int argcount)
{
	widget = XmCreateXrtGaLEDIcon(parent, name, arglist, argcount);
} 

// Destructor
virtual ~XrtGaLEDIcon() { XtDestroyWidget(widget); }

/****************************************************************
 * RESOURCE MEMBER FUNCTIONS
 ****************************************************************/
MOTIF_SG_RESOURCE(background,Background,Pixel)
MOTIF_SG_RESOURCE(foreground,Foreground,Pixel)
MOTIF_SG_RESOURCE(shadowThickness,ShadowThickness,Dimension)
XRTGA_SG_RESOURCE(Border,XrtGaBorder)
XRTGA_SG_RESOURCE(Debug,Boolean)
XRTGA_SG_RESOURCE(DecayRate,int)
XRTGA_SG_RESOURCE(DisplayMode,XrtGaDisplayMode)
XRTGA_SG_RESOURCE(Direction,XrtGaDirection)
XRTGA_SG_RESOURCE(DoubleBuffer,Boolean)
XRTGA_SG_RESOURCE(IconHeight,Dimension)
XRTGA_G_RESOURCE(IconList,XrtGaList)
XRTGA_SG_RESOURCE(IconSpacing,Dimension)
XRTGA_SG_RESOURCE(IconWidth,Dimension)
XRTGA_SG_RESOURCE(Image,XrtGaImage)
XRTGA_SG_RESOURCE(ImageLayout,XrtGaImageLayout)
XRTGA_SG_RESOURCE(InteractionType,XrtGaInteractionType)
XRTGA_SG_RESOURCE(LEDStartValue,int)
XRTGA_SG_RESOURCE(LEDValue,int)
XRTGA_SG_RESOURCE(MaxIcon,Boolean)
XRTGA_SG_RESOURCE(Orientation,unsigned char)
XRTGA_SG_RESOURCE(Repaint,Boolean)
XRTGA_SG_RESOURCE(SizingPolicy,XrtGaSizingPolicy)
XRTGA_SG_RESOURCE(SpacingHorizontal,Dimension)
XRTGA_SG_RESOURCE(SpacingVertical,Dimension)
XRTGA_SG_RESOURCE(XOrigin,Position)
XRTGA_SG_RESOURCE(YOrigin,Position)

// Resource Callback Functions
XRTGA_SG_RESOURCE(ExposeCallback,XtCallbackList)
XRTGA_SG_RESOURCE(ResizeCallback,XtCallbackList)
XRTGA_SG_RESOURCE(ValueChangedCallback,XtCallbackList)
XRTGA_SG_RESOURCE(InteractionCallback,XtCallbackList) 

// widget routines
void addCallback(String name, XtCallbackProc callback, XtPointer client_data)
{
	XtAddCallback(widget, name, callback, client_data);
}

/****************************************************************
 * CONVENIENCE FUNCTIONS
 ****************************************************************/

Widget getWidget() 			{ return (widget); }
void destroy(void)			{ XtDestroyWidget(widget); }
Display * getDisplay(void) 	{ return XtDisplay(widget); }
String getName(void)		{ return XtName(widget); }
Widget getParent(void)		{ return XtParent(widget); }
Boolean isManaged(void)		{ return XtIsManaged(widget); }
Boolean isRealized(void)	{ return XtIsRealized(widget); }
void manageChild(void)		{ XtManageChild(widget); }

protected:
  Widget widget;
  Arg args[1]; 	// Needed for inline methods XRTGA_SG_RESOURCE and G_RESOURCE
};



/****************************************************************
 *              XrtGaPercent			
 ****************************************************************/
class XrtGaPercent {

public:

// Constructors
XrtGaPercent(Widget parent, String name, Arg *arglist, int argcount)
{
	widget = XmCreateXrtGaPercent(parent, name, arglist, argcount);
} 

// Destructor
virtual ~XrtGaPercent() { XtDestroyWidget(widget); }

/****************************************************************
 * RESOURCE MEMBER FUNCTIONS
 ****************************************************************/

MOTIF_SG_RESOURCE(background,Background,Pixel)
XRTGA_SG_RESOURCE(Border,XrtGaBorder)
XRTGA_SG_RESOURCE(Debug,Boolean)
XRTGA_SG_RESOURCE(DoubleBuffer,Boolean)
XRTGA_SG_RESOURCE(Frame,XrtGaObject)
XRTGA_SG_RESOURCE(Image,XrtGaImage)
XRTGA_SG_RESOURCE(ImageLayout,XrtGaImageLayout)
XRTGA_G_RESOURCE(ItemList,XrtGaList)
XRTGA_G_RESOURCE(RenderList, XrtGaList)
XRTGA_SG_RESOURCE(CalcMode,XrtGaCalcMode)
XRTGA_SG_RESOURCE(Repaint,Boolean)
XRTGA_SG_RESOURCE(Scale,XrtGaObject)
XRTGA_G_RESOURCE(TextList,XrtGaList)
XRTGA_SG_RESOURCE(UseRenderList, Boolean)

// Resource Callback Functions
XRTGA_SG_RESOURCE(ExposeCallback,XtCallbackList)
XRTGA_SG_RESOURCE(MapCallback,XtCallbackList)
XRTGA_SG_RESOURCE(ResizeCallback,XtCallbackList)

// widget routines
void addCallback(String name, XtCallbackProc callback, XtPointer client_data)
{
	XtAddCallback(widget, name, callback, client_data);
}


/****************************************************************
 * CONVENIENCE FUNCTIONS
 ****************************************************************/

Widget getWidget() { return (widget); }
void destroy(void)			{ XtDestroyWidget(widget); }
Display * getDisplay(void) 	{ return XtDisplay(widget); }
String getName(void)		{ return XtName(widget); }
Widget getParent(void)		{ return XtParent(widget); }
Boolean isManaged(void)		{ return XtIsManaged(widget); }
Boolean isRealized(void)	{ return XtIsRealized(widget); }
void manageChild(void)		{ XtManageChild(widget); }

protected:
  Widget widget;
  Arg args[1]; 	// Needed for inline methods XRTGA_SG_RESOURCE and G_RESOURCE
};


/****************************************************************
 *              XrtGaCenter			
 ****************************************************************/
class XrtGaCenter {

public:

// Constructors
XrtGaCenter(Widget parent, String name, Arg *arglist, int argcount)
{
	widget = XmCreateXrtGaCenter(parent, name, arglist, argcount);
} 

// Destructor
virtual ~XrtGaCenter() { XtDestroyWidget(widget); }

/****************************************************************
 * RESOURCE MEMBER FUNCTIONS
 ****************************************************************/

MOTIF_SG_RESOURCE(background,Background,Pixel)
XRTGA_SG_RESOURCE(CircularScale,XrtGaObject)
XRTGA_SG_RESOURCE(Debug,Boolean)
XRTGA_SG_RESOURCE(Image,XrtGaImage)
XRTGA_SG_RESOURCE(IsShowing,Boolean)
XRTGA_SG_DOUBLE_RESOURCE(Radius)

/****************************************************************
 * CONVENIENCE FUNCTIONS
 ****************************************************************/

Widget getWidget() 			{ return (widget); }
void destroy(void)			{ XtDestroyWidget(widget); }
Display * getDisplay(void) 	{ return XtDisplay(widget); }
String getName(void)		{ return XtName(widget); }
Widget getParent(void)		{ return XtParent(widget); }
Boolean isManaged(void)		{ return XtIsManaged(widget); }
Boolean isRealized(void)	{ return XtIsRealized(widget); }
void manageChild(void)		{ XtManageChild(widget); }

protected:
  Widget widget;
  Arg args[1]; 	// Needed for inline methods XRTGA_SG_RESOURCE and G_RESOURCE
};


/****************************************************************
 *              XrtGaCircularScale			
 ****************************************************************/
class XrtGaCircularScale {

public:

// Constructors
XrtGaCircularScale(Widget parent, String name, Arg *arglist, int argcount)
{
	widget = XmCreateXrtGaCircularScale(parent, name, arglist, argcount);
} 

// Destructor
virtual ~XrtGaCircularScale() { XtDestroyWidget(widget); }

/****************************************************************
 * RESOURCE MEMBER FUNCTIONS
 ****************************************************************/

MOTIF_SG_RESOURCE(background,Background,Pixel)
XRTGA_SG_RESOURCE(AllowTransform,Boolean)
XRTGA_SG_RESOURCE(Debug,Boolean)
XRTGA_SG_RESOURCE(Direction,XrtGaDirection)
XRTGA_SG_DOUBLE_RESOURCE(Max)
XRTGA_SG_DOUBLE_RESOURCE(Min)
XRTGA_SG_RESOURCE(RadiusSize,Dimension)
XRTGA_SG_DOUBLE_RESOURCE(StartAngle)
XRTGA_SG_DOUBLE_RESOURCE(StopAngle)
XRTGA_SG_RESOURCE(XOrigin,Position)
XRTGA_SG_RESOURCE(YOrigin,Position)

// Resource Callback Functions
XRTGA_SG_RESOURCE(TransformCallback,XtCallbackList)

// widget routines
void addCallback(String name, XtCallbackProc callback, XtPointer client_data)
{
	XtAddCallback(widget, name, callback, client_data);
}

/****************************************************************
 * CONVENIENCE FUNCTIONS
 ****************************************************************/

Widget getWidget() 			{ return (widget); }
void destroy(void)			{ XtDestroyWidget(widget); }
Display * getDisplay(void) 	{ return XtDisplay(widget); }
String getName(void)		{ return XtName(widget); }
Widget getParent(void)		{ return XtParent(widget); }
Boolean isManaged(void)		{ return XtIsManaged(widget); }
Boolean isRealized(void)	{ return XtIsRealized(widget); }
void manageChild(void)		{ XtManageChild(widget); }

protected:
  Widget widget;
  Arg args[1]; 	// Needed for inline methods XRTGA_SG_RESOURCE and G_RESOURCE
};


/****************************************************************
 *              XrtGaCounter			
 ****************************************************************/
class XrtGaCounter {

public:

// Constructors
XrtGaCounter(Widget parent, String name, Arg *arglist, int argcount)
{
	widget = XmCreateXrtGaCounter(parent, name, arglist, argcount);
} 

// Destructor
virtual ~XrtGaCounter() { XtDestroyWidget(widget); }

/****************************************************************
 * RESOURCE MEMBER FUNCTIONS
 ****************************************************************/

MOTIF_SG_RESOURCE(background,Background,Pixel)
MOTIF_SG_RESOURCE(fontList,Fontlist,XmFontList)
XRTGA_SG_RESOURCE(Border,XrtGaBorder)
XRTGA_SG_RESOURCE(BorderWidth,Dimension)
XRTGA_SG_RESOURCE(Debug,Boolean)
XRTGA_SG_RESOURCE(DecimalPlaces,int)
XRTGA_SG_RESOURCE(DigitBackgroundColor,Pixel)
XRTGA_SG_RESOURCE(DigitForegroundColor,Pixel)
XRTGA_SG_RESOURCE(Image,XrtGaImage)
XRTGA_SG_RESOURCE(ImageLayout,XrtGaImageLayout)
XRTGA_SG_RESOURCE(IsShowing,Boolean)
XRTGA_SG_RESOURCE(NumDigits,int)
XRTGA_SG_RESOURCE(ResetAlignment,XrtGaAlignment)
XRTGA_SG_RESOURCE(ResetBackgroundColor,Pixel)
XRTGA_SG_RESOURCE(ResetHeight,Dimension)
XRTGA_SG_RESOURCE(ResetImage,XrtGaImage)
XRTGA_SG_RESOURCE(ResetOffset,Dimension)
XRTGA_SG_RESOURCE(ResetShape,XrtGaShape)
XRTGA_SG_RESOURCE(ResetShow,Boolean)
XRTGA_SG_RESOURCE(ResetWidth,Dimension)
XRTGA_SG_RESOURCE(SpacingHorizontal,Dimension)
XRTGA_SG_RESOURCE(SpacingVertical,Dimension)
XRTGA_SG_RESOURCE(TransitionRate,int)
XRTGA_SG_RESOURCE(TransitionSteps,int)
XRTGA_SG_RESOURCE(UseTransition,Boolean)
XRTGA_SG_DOUBLE_RESOURCE(Value)

// Resource Callback Functions
XRTGA_SG_RESOURCE(ExposeCallback,XtCallbackList)
XRTGA_SG_RESOURCE(ValueChangedCallback,XtCallbackList)

// widget routines
void addCallback(String name, XtCallbackProc callback, XtPointer client_data)
{
	XtAddCallback(widget, name, callback, client_data); 
}

/****************************************************************
 * CONVENIENCE FUNCTIONS
 ****************************************************************/

Widget getWidget() 			{ return (widget); }
void destroy(void)			{ XtDestroyWidget(widget); }
Display * getDisplay(void) 	{ return XtDisplay(widget); }
String getName(void)		{ return XtName(widget); }
Widget getParent(void)		{ return XtParent(widget); }
Boolean isManaged(void)		{ return XtIsManaged(widget); }
Boolean isRealized(void)	{ return XtIsRealized(widget); }
void manageChild(void)		{ XtManageChild(widget); }

protected:
  Widget widget;
  Arg args[1]; 	// Needed for inline methods XRTGA_SG_RESOURCE and G_RESOURCE
};

/****************************************************************
 *              XrtGaFrame			
 ****************************************************************/
class XrtGaFrame {

public:

// Constructors
XrtGaFrame(Widget parent, String name, Arg *arglist, int argcount)
{
	widget = XmCreateXrtGaFrame(parent, name, arglist, argcount);
} 

// Destructor
virtual ~XrtGaFrame() { XtDestroyWidget(widget); }

/****************************************************************
 * RESOURCE MEMBER FUNCTIONS
 ****************************************************************/

MOTIF_SG_RESOURCE(background,Background,Pixel)
XRTGA_SG_RESOURCE(BottomMargin,int)
XRTGA_SG_RESOURCE(Debug,Boolean)
XRTGA_SG_RESOURCE(Image,XrtGaImage)
XRTGA_SG_RESOURCE(ImageLayout,XrtGaImageLayout)
XRTGA_SG_RESOURCE(Shape,XrtGaShape)
XRTGA_SG_RESOURCE(IsShowing,Boolean)
XRTGA_SG_RESOURCE(LeftMargin,int)
XRTGA_SG_RESOURCE(RightMargin,int)
XRTGA_SG_RESOURCE(TopMargin,int)

/****************************************************************
 * CONVENIENCE FUNCTIONS
 ****************************************************************/

Widget getWidget() 			{ return (widget); }
void destroy(void)			{ XtDestroyWidget(widget); }
Display * getDisplay(void) 	{ return XtDisplay(widget); }
String getName(void)		{ return XtName(widget); }
Widget getParent(void)		{ return XtParent(widget); }
Boolean isManaged(void)		{ return XtIsManaged(widget); }
Boolean isRealized(void)	{ return XtIsRealized(widget); }
void manageChild(void)		{ XtManageChild(widget); }

protected:
  Widget widget;
  Arg args[1]; 	// Needed for inline methods XRTGA_SG_RESOURCE and G_RESOURCE
};


/****************************************************************
 *              XrtGaIcon			
 ****************************************************************/
class XrtGaIcon {

public:

// Constructors
XrtGaIcon(Widget parent, String name, Arg *arglist, int argcount)
{
	widget = XmCreateXrtGaIcon(parent, name, arglist, argcount);
} 

// Destructor
virtual ~XrtGaIcon() { XtDestroyWidget(widget); }

/****************************************************************
 * RESOURCE MEMBER FUNCTIONS
 ****************************************************************/

MOTIF_SG_RESOURCE(background,Background,Pixel)
XRTGA_SG_RESOURCE(Debug,Boolean)
XRTGA_SG_RESOURCE(OffColor,Pixel)
XRTGA_SG_RESOURCE(OnColor,Pixel)
XRTGA_SG_RESOURCE(OffImage,XrtGaImage)
XRTGA_SG_RESOURCE(OnImage,XrtGaImage)
XRTGA_SG_RESOURCE(Shape,XrtGaShape)

/****************************************************************
 * CONVENIENCE FUNCTIONS
 ****************************************************************/

Widget getWidget() 			{ return (widget); }
void destroy(void)			{ XtDestroyWidget(widget); }
Display * getDisplay(void) 	{ return XtDisplay(widget); }
String getName(void)		{ return XtName(widget); }
Widget getParent(void)		{ return XtParent(widget); }
Boolean isManaged(void)		{ return XtIsManaged(widget); }
Boolean isRealized(void)	{ return XtIsRealized(widget); }
void manageChild(void)		{ XtManageChild(widget); }

protected:
  Widget widget;
  Arg args[1]; 	// Needed for inline methods XRTGA_SG_RESOURCE and G_RESOURCE
};


/****************************************************************
 *              XrtGaIndicator			
 ****************************************************************/
class XrtGaIndicator {

public:

// Constructors
XrtGaIndicator(Widget parent, String name, Arg *arglist, int argcount)
{
	widget = XmCreateXrtGaIndicator(parent, name, arglist, argcount);
} 

// Destructor
virtual ~XrtGaIndicator() { XtDestroyWidget(widget); }

/****************************************************************
 * RESOURCE MEMBER FUNCTIONS
 ****************************************************************/

MOTIF_SG_RESOURCE(background,Background,Pixel)
MOTIF_SG_RESOURCE(width,Width,Dimension)
XRTGA_SG_RESOURCE(Debug,Boolean)
XRTGA_SG_RESOURCE(DrawFunc,XrtGaDrawFunc)
XRTGA_SG_DOUBLE_RESOURCE(InnerExtent)
XRTGA_SG_RESOURCE(Image,XrtGaImage)
XRTGA_SG_RESOURCE(ImageRotate,Boolean)
XRTGA_SG_RESOURCE(LinearScale,XrtGaObject)
XRTGA_SG_RESOURCE(InteractionType,XrtGaInteractionType)
XRTGA_SG_RESOURCE(IndicatorType,XrtGaIndicatorType)
XRTGA_SG_RESOURCE(IsShowing,Boolean)
XRTGA_SG_DOUBLE_RESOURCE(OuterExtent)
XRTGA_SG_DOUBLE_RESOURCE(Value)

// Resource Callback Functions
XRTGA_SG_RESOURCE(ValueChangedCallback,XtCallbackList)

// widget routines
void addCallback(String name, XtCallbackProc callback, XtPointer client_data)
{
	XtAddCallback(widget, name, callback, client_data);
}

/****************************************************************
 * CONVENIENCE FUNCTIONS
 ****************************************************************/

Widget getWidget() 			{ return (widget); }
void destroy(void)			{ XtDestroyWidget(widget); }
Display * getDisplay(void) 	{ return XtDisplay(widget); }
String getName(void)		{ return XtName(widget); }
Widget getParent(void)		{ return XtParent(widget); }
Boolean isManaged(void)		{ return XtIsManaged(widget); }
Boolean isRealized(void)	{ return XtIsRealized(widget); }
void manageChild(void)		{ XtManageChild(widget); }

protected:
  Widget widget;
  Arg args[1]; 	// Needed for inline methods XRTGA_SG_RESOURCE and G_RESOURCE
};


/****************************************************************
 *              XrtGaItem			
 ****************************************************************/
class XrtGaItem {

public:

// Constructors
XrtGaItem(Widget parent, String name, Arg *arglist, int argcount)
{
	widget = XmCreateXrtGaItem(parent, name, arglist, argcount);
} 

// Destructor
virtual ~XrtGaItem() { XtDestroyWidget(widget); }

/****************************************************************
 * RESOURCE MEMBER FUNCTIONS
 ****************************************************************/

MOTIF_SG_RESOURCE(background,Background,Pixel)
MOTIF_SG_RESOURCE(foreground,Foreground,Pixel)
XRTGA_SG_RESOURCE(Debug,Boolean)
XRTGA_SG_RESOURCE(Image,XrtGaImage)
XRTGA_SG_RESOURCE(IsShowing,Boolean)
XRTGA_SG_DOUBLE_RESOURCE(LabelExtent)
XRTGA_SG_DOUBLE_RESOURCE(Radius)
XRTGA_SG_DOUBLE_RESOURCE(Value)

// Resource Callback Functions
XRTGA_SG_RESOURCE(ValueChangedCallback,XtCallbackList)

// widget routines
void addCallback(String name, XtCallbackProc callback, XtPointer client_data)
{
	XtAddCallback(widget, name, callback, client_data);
}

/****************************************************************
 * CONVENIENCE FUNCTIONS
 ****************************************************************/

Widget getWidget() 			{ return (widget); }
void destroy(void)			{ XtDestroyWidget(widget); }
Display * getDisplay(void) 	{ return XtDisplay(widget); }
String getName(void)		{ return XtName(widget); }
Widget getParent(void)		{ return XtParent(widget); }
Boolean isManaged(void)		{ return XtIsManaged(widget); }
Boolean isRealized(void)	{ return XtIsRealized(widget); }
void manageChild(void)		{ XtManageChild(widget); }

protected:
  Widget widget;
  Arg args[1]; 	// Needed for inline methods XRTGA_SG_RESOURCE and G_RESOURCE
};


/****************************************************************
 *              XrtGaLinearScale			
 ****************************************************************/
class XrtGaLinearScale {

public:

// Constructors
XrtGaLinearScale(Widget parent, String name, Arg *arglist, int argcount)
{
	widget = XmCreateXrtGaLinearScale(parent, name, arglist, argcount);
} 

// Destructor
virtual ~XrtGaLinearScale() { XtDestroyWidget(widget); }

/****************************************************************
 * RESOURCE MEMBER FUNCTIONS
 ****************************************************************/

MOTIF_SG_RESOURCE(background,Background,Pixel)
MOTIF_SG_RESOURCE(height,Height,Dimension)
MOTIF_SG_RESOURCE(width,Width,Dimension)
MOTIF_SG_RESOURCE(x,X,Position)
MOTIF_SG_RESOURCE(y,Y,Position)
XRTGA_SG_RESOURCE(AllowTransform,Boolean)
XRTGA_SG_RESOURCE(Debug,Boolean)
XRTGA_SG_RESOURCE(Direction,XrtGaDirection)
XRTGA_SG_DOUBLE_RESOURCE(Max)
XRTGA_SG_DOUBLE_RESOURCE(Min)
XRTGA_SG_RESOURCE(Orientation,unsigned char)

// Resource Callback Functions
XRTGA_SG_RESOURCE(TransformCallback,XtCallbackList)

// widget routines
void addCallback(String name, XtCallbackProc callback, XtPointer client_data)
{
	XtAddCallback(widget, name, callback, client_data);
}

/****************************************************************
 * CONVENIENCE FUNCTIONS
 ****************************************************************/

Widget getWidget() 			{ return (widget); }
void destroy(void)			{ XtDestroyWidget(widget); }
Display * getDisplay(void) 	{ return XtDisplay(widget); }
String getName(void)		{ return XtName(widget); }
Widget getParent(void)		{ return XtParent(widget); }
Boolean isManaged(void)		{ return XtIsManaged(widget); }
Boolean isRealized(void)	{ return XtIsRealized(widget); }
void manageChild(void)		{ XtManageChild(widget); }

protected:
  Widget widget;
  Arg args[1]; 	// Needed for inline methods XRTGA_SG_RESOURCE and G_RESOURCE
};


/****************************************************************
 *              XrtGaMarker			
 ****************************************************************/
class XrtGaMarker {

public:

// Constructors
XrtGaMarker(Widget parent, String name, Arg *arglist, int argcount)
{
	widget = XmCreateXrtGaMarker(parent, name, arglist, argcount);
} 

// Destructor
virtual ~XrtGaMarker() { XtDestroyWidget(widget); }

/****************************************************************
 * RESOURCE MEMBER FUNCTIONS
 ****************************************************************/

MOTIF_SG_RESOURCE(background,Background,Pixel)
MOTIF_SG_RESOURCE(width,Width,Dimension)
XRTGA_SG_RESOURCE(CircularScale,XrtGaObject)
XRTGA_SG_RESOURCE(Debug,Boolean)
XRTGA_SG_RESOURCE(DrawFunc,XrtGaDrawFunc)
XRTGA_SG_RESOURCE(Image,XrtGaImage)
XRTGA_SG_RESOURCE(ImageRotate,Boolean)
XRTGA_SG_RESOURCE(IsShowing,Boolean)
XRTGA_SG_RESOURCE(MarkerType,XrtGaMarkerType)
XRTGA_SG_DOUBLE_RESOURCE(InnerRadius)
XRTGA_SG_DOUBLE_RESOURCE(OuterRadius)

/****************************************************************
 * CONVENIENCE FUNCTIONS
 ****************************************************************/

Widget getWidget() 			{ return (widget); }
void destroy(void)			{ XtDestroyWidget(widget); }
Display * getDisplay(void) 	{ return XtDisplay(widget); }
String getName(void)		{ return XtName(widget); }
Widget getParent(void)		{ return XtParent(widget); }
Boolean isManaged(void)		{ return XtIsManaged(widget); }
Boolean isRealized(void)	{ return XtIsRealized(widget); }
void manageChild(void)		{ XtManageChild(widget); }

protected:
  Widget widget;
  Arg args[1]; 	// Needed for inline methods XRTGA_SG_RESOURCE and G_RESOURCE
};


/****************************************************************
 *              XrtGaNeedle			
 ****************************************************************/
class XrtGaNeedle {

public:

// Constructors
XrtGaNeedle(Widget parent, String name, Arg *arglist, int argcount)
{
	widget = XmCreateXrtGaNeedle(parent, name, arglist, argcount);
} 

// Destructor
virtual ~XrtGaNeedle() { XtDestroyWidget(widget); }

/****************************************************************
 * RESOURCE MEMBER FUNCTIONS
 ****************************************************************/

MOTIF_SG_RESOURCE(background,Background,Pixel)
MOTIF_SG_RESOURCE(width,Width,Dimension)
XRTGA_SG_RESOURCE(CircularScale,XrtGaObject)
XRTGA_SG_RESOURCE(Debug,Boolean)
XRTGA_SG_RESOURCE(DrawFunc,XrtGaDrawFunc)
XRTGA_SG_RESOURCE(InteractionType,XrtGaInteractionType)
XRTGA_SG_RESOURCE(IsShowing,Boolean)
XRTGA_SG_DOUBLE_RESOURCE(Length)
XRTGA_SG_RESOURCE(NeedleType,XrtGaNeedleType)
XRTGA_SG_DOUBLE_RESOURCE(Value)

// Resource Callback Functions
XRTGA_SG_RESOURCE(ValueChangedCallback,XtCallbackList)

// widget routines
void addCallback(String name, XtCallbackProc callback, XtPointer client_data)
{
	XtAddCallback(widget, name, callback, client_data);
}

/****************************************************************
 * CONVENIENCE FUNCTIONS
 ****************************************************************/

Widget getWidget() 			{ return (widget); }
void destroy(void)			{ XtDestroyWidget(widget); }
Display * getDisplay(void) 	{ return XtDisplay(widget); }
String getName(void)		{ return XtName(widget); }
Widget getParent(void)		{ return XtParent(widget); }
Boolean isManaged(void)		{ return XtIsManaged(widget); }
Boolean isRealized(void)	{ return XtIsRealized(widget); }
void manageChild(void)		{ XtManageChild(widget); }

protected:
  Widget widget;
  Arg args[1]; 	// Needed for inline methods XRTGA_SG_RESOURCE and G_RESOURCE
};


/****************************************************************
 *              XrtGaRange			
 ****************************************************************/
class XrtGaRange {

public:

// Constructors
XrtGaRange(Widget parent, String name, Arg *arglist, int argcount)
{
	widget = XmCreateXrtGaRange(parent, name, arglist, argcount);
} 

// Destructor
virtual ~XrtGaRange() { XtDestroyWidget(widget); }

/****************************************************************
 * RESOURCE MEMBER FUNCTIONS
 ****************************************************************/

MOTIF_SG_RESOURCE(background,Background,Pixel)
MOTIF_SG_RESOURCE(foreground,Foreground,Pixel)
XRTGA_SG_RESOURCE(Debug,Boolean)
XRTGA_SG_RESOURCE(Image,XrtGaImage)
XRTGA_SG_RESOURCE(ImageLayout,XrtGaImageLayout)
XRTGA_SG_DOUBLE_RESOURCE(InnerExtent)
XRTGA_SG_RESOURCE(IsShowing,Boolean)
XRTGA_SG_DOUBLE_RESOURCE(Offset)
XRTGA_SG_DOUBLE_RESOURCE(OuterExtent)
XRTGA_SG_RESOURCE(Scale,XrtGaObject)
XRTGA_SG_RESOURCE(Shape,XrtGaShape)
XRTGA_SG_DOUBLE_RESOURCE(StartValue)
XRTGA_SG_DOUBLE_RESOURCE(StopValue)

/****************************************************************
 * CONVENIENCE FUNCTIONS
 ****************************************************************/

Widget getWidget() 			{ return (widget); }
void destroy(void)			{ XtDestroyWidget(widget); }
Display * getDisplay(void) 	{ return XtDisplay(widget); }
String getName(void)		{ return XtName(widget); }
Widget getParent(void)		{ return XtParent(widget); }
Boolean isManaged(void)		{ return XtIsManaged(widget); }
Boolean isRealized(void)	{ return XtIsRealized(widget); }
void manageChild(void)		{ XtManageChild(widget); }

protected:
  Widget widget;
  Arg args[1]; 	// Needed for inline methods XRTGA_SG_RESOURCE and G_RESOURCE
};


/****************************************************************
 *              XrtGaState			
 ****************************************************************/
class XrtGaState {

public:

// Constructors
XrtGaState(Widget parent, String name, Arg *arglist, int argcount)
{
	widget = XmCreateXrtGaState(parent, name, arglist, argcount);
} 

// Destructor
virtual ~XrtGaState() { XtDestroyWidget(widget); }

/****************************************************************
 * RESOURCE MEMBER FUNCTIONS
 ****************************************************************/

MOTIF_SG_RESOURCE(fontList,Fontlist,XmFontList)
MOTIF_SG_RESOURCE(foreground,Foreground,Pixel)
XRTGA_SG_RESOURCE(Alignment,XrtGaAlignment)
XRTGA_SG_RESOURCE(AlignmentUseDefault,Boolean)
XRTGA_SG_DOUBLE_RESOURCE(Angle)
XRTGA_SG_RESOURCE(AngleUseDefault,Boolean)
XRTGA_SG_RESOURCE(CircularScale,XrtGaObject)
XRTGA_SG_RESOURCE(Debug,Boolean)
XRTGA_SG_RESOURCE(IsShowing,Boolean)
XRTGA_SG_RESOURCE(LineDisplay,Boolean)
XRTGA_SG_DOUBLE_RESOURCE(LineInnerRadius)
XRTGA_SG_RESOURCE(LineInnerRadiusUseDefault,Boolean)
XRTGA_SG_DOUBLE_RESOURCE(LineOuterRadius)
XRTGA_SG_RESOURCE(LineOuterRadiusUseDefault,Boolean)
XRTGA_SG_RESOURCE(LinePattern,XrtGaLinePattern)
XRTGA_SG_RESOURCE(LineThickness,int)
XRTGA_SG_RESOURCE(OffsetUseDefault,Boolean)
XRTGA_SG_RESOURCE(OffsetX,Position)
XRTGA_SG_RESOURCE(OffsetY,Position)
XRTGA_SG_RESOURCE(Text,char *)

/****************************************************************
 * CONVENIENCE FUNCTIONS
 ****************************************************************/

Widget getWidget() 			{ return (widget); }
void destroy(void)			{ XtDestroyWidget(widget); }
Display * getDisplay(void) 	{ return XtDisplay(widget); }
String getName(void)		{ return XtName(widget); }
Widget getParent(void)		{ return XtParent(widget); }
Boolean isManaged(void)		{ return XtIsManaged(widget); }
Boolean isRealized(void)	{ return XtIsRealized(widget); }
void manageChild(void)		{ XtManageChild(widget); }

protected:
  Widget widget;
  Arg args[1]; 	// Needed for inline methods XRTGA_SG_RESOURCE and G_RESOURCE
};

/****************************************************************
 *              XrtGaSwitch			
 ****************************************************************/
class XrtGaSwitch {

public:

// Constructors
XrtGaSwitch(Widget parent, String name, Arg *arglist, int argcount)
{
	widget = XmCreateXrtGaSwitch(parent, name, arglist, argcount);
} 

// Destructor
virtual ~XrtGaSwitch() { XtDestroyWidget(widget); }

/****************************************************************
 * RESOURCE MEMBER FUNCTIONS
 ****************************************************************/

MOTIF_SG_RESOURCE(background,Background,Pixel)
XRTGA_SG_RESOURCE(CircularScale,XrtGaObject)
XRTGA_SG_RESOURCE(Continuous,Boolean)
XRTGA_SG_RESOURCE(Debug,Boolean)
XRTGA_SG_RESOURCE(DrawFunc,XrtGaDrawFunc)
XRTGA_SG_RESOURCE(Image,XrtGaImage)
XRTGA_SG_RESOURCE(ImageRotate,Boolean)
XRTGA_SG_DOUBLE_RESOURCE(IncrementValue)
XRTGA_SG_RESOURCE(InteractionType,XrtGaInteractionType)
XRTGA_SG_RESOURCE(IsShowing,Boolean)
XRTGA_SG_RESOURCE(MultipleTurnEnabled,Boolean)
XRTGA_SG_DOUBLE_RESOURCE(MultipleTurnValue)
XRTGA_SG_DOUBLE_RESOURCE(Radius)
XRTGA_SG_DOUBLE_RESOURCE(Value)
XRTGA_SG_RESOURCE(SwitchType,XrtGaSwitchType)

// Resource Callback Functions
XRTGA_SG_RESOURCE(ValueChangedCallback,XtCallbackList)

// widget routines
void addCallback(String name, XtCallbackProc callback, XtPointer client_data)
{
	XtAddCallback(widget, name, callback, client_data);
}

/****************************************************************
 * CONVENIENCE FUNCTIONS
 ****************************************************************/

Widget getWidget() 			{ return (widget); }
void destroy(void)			{ XtDestroyWidget(widget); }
Display * getDisplay(void) 	{ return XtDisplay(widget); }
String getName(void)		{ return XtName(widget); }
Widget getParent(void)		{ return XtParent(widget); }
Boolean isManaged(void)		{ return XtIsManaged(widget); }
Boolean isRealized(void)	{ return XtIsRealized(widget); }
void manageChild(void)		{ XtManageChild(widget); }

protected:
  Widget widget;
  Arg args[1]; 	// Needed for inline methods XRTGA_SG_RESOURCE and G_RESOURCE
};



/****************************************************************
 *              XrtGaText			
 ****************************************************************/
class XrtGaText {

public:

// Constructors
XrtGaText(Widget parent, String name, Arg *arglist, int argcount)
{
	widget = XmCreateXrtGaText(parent, name, arglist, argcount);
} 

// Destructor
virtual ~XrtGaText() { XtDestroyWidget(widget); }

/****************************************************************
 * RESOURCE MEMBER FUNCTIONS
 ****************************************************************/

MOTIF_SG_RESOURCE(background,Background,Pixel)
MOTIF_SG_RESOURCE(fontList,Fontlist,XmFontList)
MOTIF_SG_RESOURCE(foreground,Foreground,Pixel)
MOTIF_G_RESOURCE(height,Height,Dimension)
MOTIF_G_RESOURCE(width,Width,Dimension)
MOTIF_SG_RESOURCE(x,X,Position)
MOTIF_SG_RESOURCE(y,Y,Position)
XRTGA_SG_RESOURCE(Alignment,XrtGaAlignment)
XRTGA_SG_RESOURCE(AllowWidgetPositioning,Boolean)
XRTGA_SG_RESOURCE(Border,XrtGaBorder)
XRTGA_SG_RESOURCE(BorderWidth,Dimension)
XRTGA_SG_RESOURCE(Debug,Boolean)
XRTGA_SG_RESOURCE(Image,XrtGaImage)
XRTGA_SG_RESOURCE(ImageLayout,XrtGaImageLayout)
XRTGA_SG_RESOURCE(ImageMinimumSize,Boolean)
XRTGA_SG_RESOURCE(IsShowing,Boolean)
XRTGA_SG_RESOURCE(String,char *)
XRTGA_SG_RESOURCE(XmString,XmString)
XRTGA_SG_RESOURCE(StringMode,XrtGaStringMode)
XRTGA_SG_RESOURCE(ValueObject,XrtGaObject)

/****************************************************************
 * CONVENIENCE FUNCTIONS
 ****************************************************************/

Widget getWidget() 			{ return (widget); }
void destroy(void)			{ XtDestroyWidget(widget); }
Display * getDisplay(void) 	{ return XtDisplay(widget); }
String getName(void)		{ return XtName(widget); }
Widget getParent(void)		{ return XtParent(widget); }
Boolean isManaged(void)		{ return XtIsManaged(widget); }
Boolean isRealized(void)	{ return XtIsRealized(widget); }
void manageChild(void)		{ XtManageChild(widget); }

protected:
  Widget widget;
  Arg args[1]; 	// Needed for inline methods XRTGA_SG_RESOURCE and G_RESOURCE
};


/****************************************************************
 *              XrtGaTick			
 ****************************************************************/
class XrtGaTick {

public:

// Constructors
XrtGaTick(Widget parent, String name, Arg *arglist, int argcount)
{
	widget = XmCreateXrtGaTick(parent, name, arglist, argcount);
} 

// Destructor
virtual ~XrtGaTick() { XtDestroyWidget(widget); }

/****************************************************************
 * RESOURCE MEMBER FUNCTIONS
 ****************************************************************/

MOTIF_SG_RESOURCE(background,Background,Pixel)
MOTIF_SG_RESOURCE(fontList,Fontlist,XmFontList)
MOTIF_SG_RESOURCE(width,Width,Dimension)
XRTGA_SG_RESOURCE(Automatic,Boolean)
XRTGA_SG_RESOURCE(Debug,Boolean)
XRTGA_SG_RESOURCE(DrawLabels,Boolean)
XRTGA_SG_DOUBLE_RESOURCE(IncrementValue)
XRTGA_SG_DOUBLE_RESOURCE(InnerExtent)
XRTGA_SG_RESOURCE(IsShowing,Boolean)
XRTGA_SG_DOUBLE_RESOURCE(LabelExtent)
XRTGA_SG_RESOURCE(LabelFunc,char *)
XRTGA_SG_DOUBLE_RESOURCE(Offset)
XRTGA_SG_DOUBLE_RESOURCE(OuterExtent)
XRTGA_SG_RESOURCE(Precision,int)
XRTGA_SG_RESOURCE(PrecisionUseDefault,Boolean)
XRTGA_SG_RESOURCE(Scale,XrtGaObject)
XRTGA_SG_DOUBLE_RESOURCE(StartValue)
XRTGA_SG_DOUBLE_RESOURCE(StopValue)
XRTGA_SG_RESOURCE(TickType,XrtGaTickType)

/****************************************************************
 * CONVENIENCE FUNCTIONS
 ****************************************************************/

Widget getWidget() 			{ return (widget); }
void destroy(void)			{ XtDestroyWidget(widget); }
Display * getDisplay(void) 	{ return XtDisplay(widget); }
String getName(void)		{ return XtName(widget); }
Widget getParent(void)		{ return XtParent(widget); }
Boolean isManaged(void)		{ return XtIsManaged(widget); }
Boolean isRealized(void)	{ return XtIsRealized(widget); }
void manageChild(void)		{ XtManageChild(widget); }

protected:
  Widget widget;
  Arg args[1]; 	// Needed for inline methods XRTGA_SG_RESOURCE and G_RESOURCE
};


#undef XRTGA_NAME2
#undef XRTGA_SG_RESOURCE
#undef XRTGA_G_RESOURCE
#undef MOTIF_NAME2
#undef MOTIF_SG_RESOURCE
#undef MOTIF_G_RESOURCE

#endif




