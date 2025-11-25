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

/*
 * XrtGear.hxx - XRT/Gear widget C++ header file
 */

#ifndef _XrtGear_hxx
#define _XrtGear_hxx

#if 0
static char     sccsid[] = "@(#)XrtGear.hxx	4.2 00/03/21     KL Group Inc.";
#endif

#include <Xm/XrtGearAll.h>

// Token pasting macro:
// NOTE: If you are using older CC compiler from Sun, then use
// -DTOKEN_PASTING_BROKEN in the Makefile

#ifdef TOKEN_PASTING_BROKEN
#	define XRTGEAR_NAME2(a,b) a/**/b
#else
#	define XRTGEAR_NAME2(a,b) a##b
#endif

// Set, Get resource for XRT Gear Classes
#define XRTGEAR_SG_RESOURCE(NAME,TYPE) 	\
  void XRTGEAR_NAME2(set,NAME) (TYPE val) { \
    XtSetArg(args[0], XRTGEAR_NAME2(XmNxrtGear,NAME), val); \
	XtSetValues(widget, args, 1); \
  } \
  TYPE XRTGEAR_NAME2(get,NAME) (TYPE* val=0) { 	\
	TYPE gval; \
    TYPE *tmpval = &gval; \
    if (val) \
		tmpval=val; \
    XtSetArg(args[0], XRTGEAR_NAME2(XmNxrtGear,NAME), tmpval); \
  	XtGetValues(widget, args, 1); \
    return (*tmpval); \
  }									

// Get resource
#define XRTGEAR_G_RESOURCE(NAME,TYPE) 	\
  TYPE XRTGEAR_NAME2(get,NAME) (TYPE* val=0) { 	\
	TYPE gval; 	\
    TYPE *tmpval = &gval; \
    if (val) \
		tmpval=val; \
    XtSetArg(args[0], XRTGEAR_NAME2(XmNxrtGear,NAME), tmpval); \
  	XtGetValues(widget, args, 1); \
    return (*tmpval); \
  }

// Define separate macro to SG XrtGearIcon ( to set value &val must be passed)
#define XRTGEAR_SG_ICON(NAME,TYPE) 	\
  void XRTGEAR_NAME2(set,NAME) (TYPE val) { \
    XtSetArg(args[0], XRTGEAR_NAME2(XmNxrtGear,NAME), &val); \
	XtSetValues(widget, args, 1); \
  } \
  TYPE XRTGEAR_NAME2(get,NAME) (TYPE* val=0) { 	\
	TYPE gval; \
    TYPE *tmpval = &gval; \
    if (val) \
		tmpval=val; \
    XtSetArg(args[0], XRTGEAR_NAME2(XmNxrtGear,NAME), tmpval); \
  	XtGetValues(widget, args, 1); \
    return (*tmpval); \
  }									

/****************************************************************/

// NOTE: If you are using older CC compiler from Sun, then use
// -DTOKEN_PASTING_BROKEN in the Makefile
#ifdef TOKEN_PASTING_BROKEN
#	define MOTIF_NAME2(a,b) a/**/b
#else
#	define MOTIF_NAME2(a,b) a##b
#endif

// Set, Get resource inherited by XRT/gear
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
 *              XrtManager			
 ****************************************************************/
class XrtManager {

protected:
  // Constructors
  XrtManager()
  {}

  // Destructor
  ~XrtManager()
  {}

public:  
/****************************************************************
 * RESOURCE MEMBER FUNCTIONS
 ****************************************************************/
// inherited from Motif XmManager
MOTIF_SG_RESOURCE(background,Background,Pixel)
MOTIF_SG_RESOURCE(borderColor,BorderColor,Pixel)
MOTIF_SG_RESOURCE(borderWidth,BorderWidth,Pixel)
MOTIF_G_RESOURCE(children,Children,Widget *)
MOTIF_SG_RESOURCE(foreground,Foreground,Pixel)
MOTIF_SG_RESOURCE(height,Height,Dimension)
MOTIF_G_RESOURCE(numChildren,NumChildren,unsigned short)
MOTIF_SG_RESOURCE(width,Width,Dimension)
MOTIF_SG_RESOURCE(x,X,Position)
MOTIF_SG_RESOURCE(y,Y,Position)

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
  Arg args[1]; 	// Needed for inline methods XRTGEAR_SG_RESOURCE and G_RESOURCE
};


/****************************************************************
 *              XrtALigner
 ****************************************************************/
class XrtAligner : public XrtManager {
public:

// Constructor
XrtAligner(Widget parent, String name, Arg *arglist, int argcount)
{
	widget = XmCreateXrtAligner(parent, name, arglist, argcount);
} 

// Destructor
  virtual ~XrtAligner() { XtDestroyWidget(widget); }
//  Widget getWidget() { return (widget); }

/****************************************************************
 * RESOURCE MEMBER FUNCTIONS
 ****************************************************************/
XRTGEAR_SG_RESOURCE(ColumnSpacing,Dimension)
XRTGEAR_SG_RESOURCE(MarginHeight,Dimension)
XRTGEAR_SG_RESOURCE(MarginWidth,Dimension)
XRTGEAR_SG_RESOURCE(Orientation,unsigned char)
XRTGEAR_SG_RESOURCE(RowSpacing,Dimension)

};


/****************************************************************
 *              XrtGLabel			
 ****************************************************************/

class XrtGLabel {
public:

// Constructor
XrtGLabel(Widget parent, String name, Arg *arglist, int argcount)
{
	widget = XmCreateXrtGLabel(parent, name, arglist, argcount);
} 

// Destructor
virtual ~XrtGLabel() { XtDestroyWidget(widget); }

Widget getWidget() { return (widget); }


/****************************************************************
 * RESOURCE MEMBER FUNCTIONS
 ****************************************************************/
MOTIF_SG_RESOURCE(background,Background,Pixel)
MOTIF_SG_RESOURCE(foreground,Foreground,Pixel)
MOTIF_SG_RESOURCE(height,Height,Dimension)
MOTIF_SG_RESOURCE(width,Width,Dimension)
MOTIF_SG_RESOURCE(marginHeight,MarginHeight,Dimension)
MOTIF_SG_RESOURCE(marginWidth,MarginWidth,Dimension)
MOTIF_SG_RESOURCE(x,X,Position)
MOTIF_SG_RESOURCE(y,Y,Position)
MOTIF_SG_RESOURCE(alignment,Alignment, unsigned char)
MOTIF_SG_RESOURCE(labelString,LabelString,XmString)
MOTIF_SG_RESOURCE(fontList,FontList,XmFontList)
MOTIF_SG_RESOURCE(shadowThickness,ShadowThickness,Dimension)

XRTGEAR_SG_RESOURCE(BorderType,XrtGearBorderType)
XRTGEAR_SG_RESOURCE(LabelPixmap,Pixmap)
XRTGEAR_SG_RESOURCE(LabelType,XrtGearType)
XRTGEAR_SG_RESOURCE(LayoutSpacing,Dimension)
XRTGEAR_SG_RESOURCE(Mask,Mask)
XRTGEAR_SG_RESOURCE(PixmapRotation,XrtGearRotation)
XRTGEAR_SG_RESOURCE(StringLayout,XrtGearStringLayout)
XRTGEAR_SG_RESOURCE(StringRotation,XrtGearRotation)

/****************************************************************
 * CONVENIENCE FUNCTIONS
 ****************************************************************/

void destroy(void)			{ XtDestroyWidget(widget); }
Display * getDisplay(void) 	{ return XtDisplay(widget); }
String getName(void)		{ return XtName(widget); }
Widget getParent(void)		{ return XtParent(widget); }
Boolean isManaged(void)		{ return XtIsManaged(widget); }
Boolean isRealized(void)	{ return XtIsRealized(widget); }
void manageChild(void)		{ XtManageChild(widget); }


protected:
	Widget widget;

	Arg args[1]; 	// Needed for inline methods XRTGEAR_SG_RESOURCE and G_RESOURCE

};


/****************************************************************
 *              XrtPushButton		
 ****************************************************************/

class XrtPushButton {
public:

// Constructor
XrtPushButton(Widget parent, String name, Arg *arglist, int argcount)
{
	widget = XmCreateXrtPushButton(parent, name, arglist, argcount);
} 

// Destructor
virtual ~XrtPushButton() { XtDestroyWidget(widget); }

Widget getWidget() { return (widget); }


/****************************************************************
 * RESOURCE MEMBER FUNCTIONS
 ****************************************************************/
MOTIF_SG_RESOURCE(background,Background,Pixel)
MOTIF_SG_RESOURCE(foreground,Foreground,Pixel)
MOTIF_SG_RESOURCE(height,Height,Dimension)
MOTIF_SG_RESOURCE(width,Width,Dimension)
MOTIF_SG_RESOURCE(x,X,Position)
MOTIF_SG_RESOURCE(y,Y,Position)
MOTIF_SG_RESOURCE(alignment,Alignment, unsigned char)
MOTIF_SG_RESOURCE(labelString,LabelString,XmString)
MOTIF_SG_RESOURCE(fontList,FontList,XmFontList)
MOTIF_SG_RESOURCE(shadowThickness,ShadowThickness,Dimension)

XRTGEAR_SG_RESOURCE(Active,Boolean)
XRTGEAR_SG_RESOURCE(ArmMask,Pixmap)
XRTGEAR_SG_RESOURCE(ArmPixmap,Pixmap)
XRTGEAR_SG_RESOURCE(LabelPixmap,Pixmap)
XRTGEAR_SG_RESOURCE(LabelType,XrtGearType)
XRTGEAR_SG_RESOURCE(LayoutSpacing,Dimension)
XRTGEAR_SG_RESOURCE(Mask,Mask)
XRTGEAR_SG_RESOURCE(PixmapRotation,XrtGearRotation)
XRTGEAR_SG_RESOURCE(StringLayout,XrtGearStringLayout)
XRTGEAR_SG_RESOURCE(StringRotation,XrtGearRotation)

// widget routines
void addCallback(String name, XtCallbackProc callback, XtPointer client_data)
{
	XtAddCallback(widget, name, callback, client_data);
}

/****************************************************************
 * CONVENIENCE FUNCTIONS
 ****************************************************************/

void destroy(void)			{ XtDestroyWidget(widget); }
Display * getDisplay(void) 	{ return XtDisplay(widget); }
String getName(void)		{ return XtName(widget); }
Widget getParent(void)		{ return XtParent(widget); }
Boolean isManaged(void)		{ return XtIsManaged(widget); }
Boolean isRealized(void)	{ return XtIsRealized(widget); }
void manageChild(void)		{ XtManageChild(widget); }

protected:
	Widget widget;

	Arg args[1]; 	// Needed for inline methods XRTGEAR_SG_RESOURCE and G_RESOURCE

};


/****************************************************************
 *              XrtTabButton			
 ****************************************************************/

class XrtTabButton {

public:
// Constructor
XrtTabButton(Widget parent, String name, Arg *arglist, int argcount)
{
	widget = XmCreateXrtTabButton(parent, name, arglist, argcount);
} 

// Destructor
virtual ~XrtTabButton() { XtDestroyWidget(widget); }

Widget getWidget() { return (widget); }


/****************************************************************
 * RESOURCE MEMBER FUNCTIONS
 ****************************************************************/
MOTIF_SG_RESOURCE(background,Background,Pixel)
MOTIF_SG_RESOURCE(foreground,Foreground,Pixel)
MOTIF_SG_RESOURCE(height,Height,Dimension)
MOTIF_SG_RESOURCE(width,Width,Dimension)
MOTIF_SG_RESOURCE(x,X,Position)
MOTIF_SG_RESOURCE(y,Y,Position)
MOTIF_SG_RESOURCE(alignment,Alignment, unsigned char)
MOTIF_SG_RESOURCE(labelString,LabelString,XmString)
MOTIF_SG_RESOURCE(fontList,FontList,XmFontList)
MOTIF_SG_RESOURCE(shadowThickness,ShadowThickness,Dimension)

XRTGEAR_SG_RESOURCE(AnchorSide,XrtGearAnchorSide)
XRTGEAR_SG_RESOURCE(CornerSize,int)
XRTGEAR_SG_RESOURCE(LabelPixmap,Pixmap)
XRTGEAR_SG_RESOURCE(LabelType,XrtGearType)
XRTGEAR_SG_RESOURCE(LayoutSpacing,Dimension)
XRTGEAR_SG_RESOURCE(Mask,Mask)
XRTGEAR_SG_RESOURCE(PixmapRotation,XrtGearRotation)
XRTGEAR_SG_RESOURCE(StringLayout,XrtGearStringLayout)
XRTGEAR_SG_RESOURCE(StringRotation,XrtGearRotation)
XRTGEAR_SG_RESOURCE(Style,XrtGearStyle)

/****************************************************************
 * CONVENIENCE FUNCTIONS
 ****************************************************************/

void destroy(void)			{ XtDestroyWidget(widget); }
Display * getDisplay(void) 	{ return XtDisplay(widget); }
String getName(void)		{ return XtName(widget); }
Widget getParent(void)		{ return XtParent(widget); }
Boolean isManaged(void)		{ return XtIsManaged(widget); }
Boolean isRealized(void)	{ return XtIsRealized(widget); }
void manageChild(void)		{ XtManageChild(widget); }

protected:
	Widget widget;

	Arg args[1]; 	// Needed for inline methods XRTGEAR_SG_RESOURCE and G_RESOURCE

};


/****************************************************************
 *              XrtTabManager
 ****************************************************************/

class XrtTabManager {

public:
// Constructor
XrtTabManager(Widget parent, String name, Arg *arglist, int argcount)
{
	widget = XmCreateXrtTabManager(parent, name, arglist, argcount);
} 

// Destructor
virtual ~XrtTabManager() { XtDestroyWidget(widget); }

Widget getWidget() { return (widget); }


/****************************************************************
 * RESOURCE MEMBER FUNCTIONS
 ****************************************************************/
MOTIF_SG_RESOURCE(background,Background,Pixel)
MOTIF_G_RESOURCE(children,Children,Widget *)
MOTIF_SG_RESOURCE(foreground,Foreground,Pixel)
MOTIF_SG_RESOURCE(height,Height,Dimension)
MOTIF_SG_RESOURCE(highlightThickness,HighlightThickness,Dimension)
MOTIF_SG_RESOURCE(marginHeight,MarginHeight,Pixel)
MOTIF_SG_RESOURCE(marginWidth,MarginWidth,Pixel)
MOTIF_G_RESOURCE(numChildren,NumChildren,unsigned short)
MOTIF_SG_RESOURCE(width,Width,Dimension)
MOTIF_SG_RESOURCE(x,X,Position)
MOTIF_SG_RESOURCE(y,Y,Position)

XRTGEAR_SG_RESOURCE(ActivePageNumber,int)
XRTGEAR_SG_RESOURCE(ActivePageWidget,Widget)
XRTGEAR_SG_RESOURCE(ActiveTabWidget,Widget)
XRTGEAR_SG_RESOURCE(ArrowDisplayPolicy,XrtGearDisplayPolicy)
XRTGEAR_SG_RESOURCE(ArrowHeight,int)
XRTGEAR_SG_RESOURCE(ArrowWidth,int)
XRTGEAR_SG_RESOURCE(CornerSize,Dimension)
XRTGEAR_SG_RESOURCE(FirstVisibleTab,int)
XRTGEAR_SG_RESOURCE(LastVisibleTab,int)
XRTGEAR_SG_RESOURCE(MarginHeight,Dimension)
XRTGEAR_SG_RESOURCE(MarginWidth,Dimension)
XRTGEAR_SG_RESOURCE(PageAttachPolicy,XrtGearPageAttachPolicy)
XRTGEAR_SG_RESOURCE(PageNumber,int)
XRTGEAR_SG_RESOURCE(PageWidget,Widget)
XRTGEAR_SG_RESOURCE(ShadowThickness,Dimension)
XRTGEAR_SG_RESOURCE(TabResize,Boolean)
XRTGEAR_SG_RESOURCE(TabRotation,XrtGearRotation)
XRTGEAR_SG_RESOURCE(TabSide,XrtGearTabSide)
XRTGEAR_SG_RESOURCE(TabSpacing,int)
XRTGEAR_SG_RESOURCE(TabStretch,Boolean)

XRTGEAR_SG_RESOURCE(PageCallback,XtCallbackList)
XRTGEAR_SG_RESOURCE(ResizeCallback,XtCallbackList)

// widget routines
void addCallback(String name, XtCallbackProc callback, XtPointer client_data)
{
	XtAddCallback(widget, name, callback, client_data);
}


/****************************************************************
 * CONVENIENCE FUNCTIONS
 ****************************************************************/

void destroy(void)			{ XtDestroyWidget(widget); }
Display * getDisplay(void) 	{ return XtDisplay(widget); }
String getName(void)		{ return XtName(widget); }
Widget getParent(void)		{ return XtParent(widget); }
Boolean isManaged(void)		{ return XtIsManaged(widget); }
Boolean isRealized(void)	{ return XtIsRealized(widget); }
void manageChild(void)		{ XtManageChild(widget); }

void makeTabVisible(int tab){ XrtGearTabManagerMakeTabVisible(widget, tab); }


protected:
	Widget widget;

	Arg args[1]; 	// Needed for inline methods XRTGEAR_SG_RESOURCE and G_RESOURCE

};


/****************************************************************
 *              XrtToggleButton			
 ****************************************************************/

class XrtToggleButton {
public:

// Constructor
XrtToggleButton(Widget parent, String name, Arg *arglist, int argcount)
{
	widget = XmCreateXrtToggleButton(parent, name, arglist, argcount);
} 

// Destructor
virtual ~XrtToggleButton() { XtDestroyWidget(widget); }

Widget getWidget() { return (widget); }


/****************************************************************
 * RESOURCE MEMBER FUNCTIONS
 ****************************************************************/
MOTIF_SG_RESOURCE(background,Background,Pixel)
MOTIF_SG_RESOURCE(foreground,Foreground,Pixel)
MOTIF_SG_RESOURCE(height,Height,Dimension)
MOTIF_SG_RESOURCE(width,Width,Dimension)
MOTIF_SG_RESOURCE(x,X,Position)
MOTIF_SG_RESOURCE(y,Y,Position)
MOTIF_SG_RESOURCE(alignment,Alignment, unsigned char)
MOTIF_SG_RESOURCE(labelString,LabelString,XmString)
MOTIF_SG_RESOURCE(fontList,FontList,XmFontList)
MOTIF_SG_RESOURCE(shadowThickness,ShadowThickness,Dimension)

XRTGEAR_SG_RESOURCE(Indicator,XrtGearIndicator)
XRTGEAR_SG_RESOURCE(IndicatorMaskList,Pixmap *)
XRTGEAR_SG_RESOURCE(IndicatorPixmapList,Pixmap *)
XRTGEAR_SG_RESOURCE(NumStates,int)
XRTGEAR_SG_RESOURCE(SelectColor,Pixel)
XRTGEAR_SG_RESOURCE(State,int)
XRTGEAR_SG_RESOURCE(UnselectColor,Pixel)

XRTGEAR_SG_RESOURCE(StateChangedCallback,XtCallbackList)

// widget routines
void addCallback(String name, XtCallbackProc callback, XtPointer client_data)
{
	XtAddCallback(widget, name, callback, client_data);
}
/****************************************************************
 * CONVENIENCE FUNCTIONS
 ****************************************************************/

void destroy(void)			{ XtDestroyWidget(widget); }
Display * getDisplay(void) 	{ return XtDisplay(widget); }
String getName(void)		{ return XtName(widget); }
Widget getParent(void)		{ return XtParent(widget); }
Boolean isManaged(void)		{ return XtIsManaged(widget); }
Boolean isRealized(void)	{ return XtIsRealized(widget); }
void manageChild(void)		{ XtManageChild(widget); }

int getState()				{ return(XrtGearToggleButtonGetState(widget));}
void setState(int state, Boolean notify)
							{ XrtGearToggleButtonSetState(widget, state, notify); }

protected:
	Widget widget;

	Arg args[1]; 	// Needed for inline methods XRTGEAR_SG_RESOURCE and G_RESOURCE

};


/****************************************************************
 *              XrtToolbar			
 ****************************************************************/

class XrtToolbar : public XrtManager{
public:

// Constructor
XrtToolbar(Widget parent, String name, Arg *arglist, int argcount)
{
	widget = XmCreateXrtToolbar(parent, name, arglist, argcount);
} 

// Destructor
virtual ~XrtToolbar() { XtDestroyWidget(widget); }


/****************************************************************
 * RESOURCE MEMBER FUNCTIONS
 ****************************************************************/
XRTGEAR_SG_RESOURCE(MarginWidth,Dimension)
XRTGEAR_SG_RESOURCE(MarginHeight,Dimension)
XRTGEAR_SG_RESOURCE(Orientation,unsigned char)

};


/****************************************************************
 *              XrtOutliner			
 ****************************************************************/

class XrtOutliner {
public:

// Constructor
XrtOutliner(Widget parent, String name, Arg *arglist, int argcount)
{
	widget = XmCreateXrtOutliner(parent, name, arglist, argcount);
} 

// Destructor
virtual ~XrtOutliner() { XtDestroyWidget(widget); }

Widget getWidget() { return (widget); }


/****************************************************************
 * RESOURCE MEMBER FUNCTIONS
 ****************************************************************/

// Resources inherited from XmManager
MOTIF_SG_RESOURCE(background,Background,Pixel)
MOTIF_G_RESOURCE(children,Children,Widget *)
MOTIF_SG_RESOURCE(editable,Editable,Boolean)
MOTIF_SG_RESOURCE(foreground,Foreground,Pixel)
MOTIF_SG_RESOURCE(height,Height,Dimension)
MOTIF_G_RESOURCE(numChildren,NumChildren,unsigned short)
MOTIF_SG_RESOURCE(width,Width,Dimension)
MOTIF_SG_RESOURCE(x,X,Position)
MOTIF_SG_RESOURCE(y,Y,Position)

// XrtOutliner resources
MOTIF_SG_RESOURCE(fontList,FontList,XmFontList)
MOTIF_SG_RESOURCE(highlightThickness,HighlightThickness,Dimension)
MOTIF_SG_RESOURCE(scrollBarPlacement,ScrollBarPlacement,unsigned char)

XRTGEAR_SG_RESOURCE(AutoSort, Boolean)
XRTGEAR_SG_RESOURCE(BorderLocation, XrtGearBorderLocation)
XRTGEAR_SG_RESOURCE(BorderType, XrtGearBorderType)
XRTGEAR_SG_RESOURCE(ColumnLabelsShow, Boolean)
XRTGEAR_SG_RESOURCE(ColumnMoveAllow, Boolean)
XRTGEAR_SG_RESOURCE(ColumnSelected, Widget)
XRTGEAR_SG_RESOURCE(Cursor, Cursor)
XRTGEAR_SG_RESOURCE(CursorResizeWidth, Cursor)
XRTGEAR_SG_RESOURCE(CursorTracking, Boolean)
XRTGEAR_SG_RESOURCE(DoubleBuffer, Boolean)
XRTGEAR_SG_RESOURCE(EditType,XrtGearEditType)
XRTGEAR_SG_RESOURCE(FolderStateMask, int)
XRTGEAR_SG_RESOURCE(HeightPreferredCount, int)
XRTGEAR_SG_RESOURCE(HeightSizingPolicy, XrtGearSizingPolicy)
XRTGEAR_SG_RESOURCE(HeightResizePolicy, XrtGearWidgetResizePolicy)
XRTGEAR_SG_RESOURCE(HighlightOnDrag,Boolean)
XRTGEAR_SG_RESOURCE(MarginHeight, Dimension)
XRTGEAR_SG_RESOURCE(MarginWidth, Dimension)
XRTGEAR_SG_RESOURCE(NodeCheckForDuplicates,Boolean)
XRTGEAR_SG_RESOURCE(NodeCompareProc, XrtGearListItemCompareProc)
XRTGEAR_SG_RESOURCE(NodeCurrent, Widget)
XRTGEAR_SG_RESOURCE(NodeHeight, Dimension)
XRTGEAR_SG_RESOURCE(NodeImportPolicy, XrtGearImportPolicy)
XRTGEAR_SG_RESOURCE(NodeIndent, int)
XRTGEAR_SG_RESOURCE(NodeIndentPolicy, XrtGearIndentPolicy)
XRTGEAR_SG_RESOURCE(NodeMovePolicy, XrtGearMovePolicy)
XRTGEAR_SG_RESOURCE(NodeSpacing, Dimension)
XRTGEAR_SG_RESOURCE(NodeStyleDefault, Widget)
XRTGEAR_SG_RESOURCE(NodeTop, Widget)
XRTGEAR_SG_RESOURCE(PSFontMapList, int)
XRTGEAR_SG_RESOURCE(Repaint, Boolean)
XRTGEAR_SG_RESOURCE(ScrollBarHoriz, Widget)
XRTGEAR_SG_RESOURCE(ScrollBarHorizDisplayPolicy,XrtGearDisplayPolicy)
XRTGEAR_SG_RESOURCE(ScrollBarVert, Widget)
XRTGEAR_SG_RESOURCE(ScrollBarVertDisplayPolicy,XrtGearDisplayPolicy)
XRTGEAR_SG_RESOURCE(SelectionPolicy, XrtGearSelectionPolicy)
XRTGEAR_SG_RESOURCE(SelectionRestrictions, XrtGearSelectionRestrictions)
XRTGEAR_SG_RESOURCE(ShadowThickness, Dimension) 
XRTGEAR_SG_RESOURCE(TextHorizClipPolicy, XrtGearTextClipPolicy)
XRTGEAR_SG_RESOURCE(WidthChar, char) 
XRTGEAR_SG_RESOURCE(TreeData, String)
XRTGEAR_SG_RESOURCE(WidthPreferredCount, int)
XRTGEAR_SG_RESOURCE(WidthSizingPolicy, XrtGearSizingPolicy)
XRTGEAR_SG_RESOURCE(WidthResizePolicy, XrtGearWidgetResizePolicy)

XRTGEAR_G_RESOURCE(ColumnList, XrtGearObject)
XRTGEAR_G_RESOURCE(ColumnOrderList, XrtGearObject)
XRTGEAR_G_RESOURCE(EditColumn,int)
XRTGEAR_G_RESOURCE(EditNode,Widget)
XRTGEAR_G_RESOURCE(Editor,Widget)
XRTGEAR_G_RESOURCE(HeightVirtual, int)
XRTGEAR_G_RESOURCE(NodeChildList, XrtGearObject)
XRTGEAR_G_RESOURCE(NodeStyleList, XrtGearObject)
XRTGEAR_G_RESOURCE(NodeVisibleList, XrtGearObject)
XRTGEAR_G_RESOURCE(SelectedNodeList, XrtGearObject)
XRTGEAR_G_RESOURCE(TextEditor,Widget)
XRTGEAR_G_RESOURCE(WidthVirtual, int)

// Resource Callback Functions
XRTGEAR_SG_RESOURCE(ActivateCallback, XtCallbackList)
XRTGEAR_SG_RESOURCE(ColumnMoveCallback, XtCallbackList)
XRTGEAR_SG_RESOURCE(ColumnSelectionCallback, XtCallbackList)
XRTGEAR_SG_RESOURCE(CursorTrackingCallback, XtCallbackList)
XRTGEAR_SG_RESOURCE(FolderStateCallback, XtCallbackList)
XRTGEAR_SG_RESOURCE(ImportCallback, XtCallbackList)
XRTGEAR_SG_RESOURCE(NodeCreateCallback, XtCallbackList)
XRTGEAR_SG_RESOURCE(NodeCurrentChangedCallback, XtCallbackList)
XRTGEAR_SG_RESOURCE(NodeEnterCellCallback,XtCallbackList)
XRTGEAR_SG_RESOURCE(NodeMoveCallback, XtCallbackList)
XRTGEAR_SG_RESOURCE(NodeValidateCallback,XtCallbackList)
XRTGEAR_SG_RESOURCE(PrintCallback, XtCallbackList)
XRTGEAR_SG_RESOURCE(ResizeCallback, XtCallbackList)
XRTGEAR_SG_RESOURCE(SelectionCallback, XtCallbackList)

// widget routines
void addCallback(String name, XtCallbackProc callback, XtPointer client_data)
{
	XtAddCallback(widget, name, callback, client_data);
}

/****************************************************************
 * CONVENIENCE FUNCTIONS
 ****************************************************************/

void destroy(void)			{ XtDestroyWidget(widget); }
Display * getDisplay(void) 	{ return XtDisplay(widget); }
String getName(void)		{ return XtName(widget); }
Widget getParent(void)		{ return XtParent(widget); }
Boolean isManaged(void)		{ return XtIsManaged(widget); }
Boolean isRealized(void)	{ return XtIsRealized(widget); }
void manageChild(void)		{ XtManageChild(widget); }

protected:
	Widget widget;

	Arg args[1]; 	// Needed for inline methods XRTGEAR_SG_RESOURCE and G_RESOURCE

};


/****************************************************************
 *              XrtNode			
 ****************************************************************/

class XrtNode {
public:

// Constructors
XrtNode() {} 

XrtNode(Widget parent, String name, Arg *arglist, int argcount)
{
	widget = XmCreateXrtNode(parent, name, arglist, argcount);
} 

// Destructor
virtual ~XrtNode() { XtDestroyWidget(widget); }

Widget getWidget() { return (widget); }


/****************************************************************
 * RESOURCE MEMBER FUNCTIONS
 ****************************************************************/
MOTIF_SG_RESOURCE(height,Height,Dimension) 
MOTIF_SG_RESOURCE(userData,UserData,XtPointer)
MOTIF_SG_RESOURCE(editable,Editable,Boolean)

XRTGEAR_SG_RESOURCE(Label,XrtGearObject) 
XRTGEAR_SG_RESOURCE(Selected,Boolean)
XRTGEAR_SG_RESOURCE(NodeStyle,Widget)

/****************************************************************
 * CONVENIENCE FUNCTIONS
 ****************************************************************/

void destroy(void)			{ XtDestroyWidget(widget); }
Display * getDisplay(void) 	{ return XtDisplay(widget); }
String getName(void)		{ return XtName(widget); }
Widget getParent(void)		{ return XtParent(widget); }

void setValuesOnTree(Arg * widget_args,  Cardinal num_args, Boolean set_on_root) {
	XrtGearNodeSetValuesOnTree(widget, widget_args, num_args, set_on_root);
}

protected:
	Widget widget;
	Arg args[1]; 	// Needed for inline methods XRTGEAR_SG_RESOURCE and G_RESOURCE
};


/****************************************************************
 *              XrtNodeFolder			
 ****************************************************************/

class XrtNodeFolder : public XrtNode {

public:

// Constructor
XrtNodeFolder(Widget parent, String name, Arg *arglist, int argcount)
{
	widget = XmCreateXrtNodeFolder(parent, name, arglist, argcount);
} 

// Destructor
virtual ~XrtNodeFolder() { XtDestroyWidget(widget); }

Widget getWidget() { return (widget); }

/****************************************************************
 * RESOURCE MEMBER FUNCTIONS
 ****************************************************************/
XRTGEAR_G_RESOURCE(NodeChildList, XrtGearObject) 
XRTGEAR_SG_RESOURCE(FolderState, XrtGearFolderState)

/****************************************************************
 * CONVENIENCE FUNCTIONS
 ****************************************************************/

void destroy(void)			{ XtDestroyWidget(widget); }
Display * getDisplay(void) 	{ return XtDisplay(widget); }
String getName(void)		{ return XtName(widget); }
Widget getParent(void)		{ return XtParent(widget); }

protected:
	Widget widget;
	Arg args[1]; 	// Needed for inline methods XRTGEAR_SG_RESOURCE and G_RESOURCE

};


/****************************************************************
 *              XrtColumn			
 ****************************************************************/

class XrtColumn {
public:

// Constructor
XrtColumn(Widget parent, String name, Arg *arglist, int argcount)
{
	widget = XmCreateXrtColumn(parent, name, arglist, argcount);
} 

// Destructor
virtual ~XrtColumn() { XtDestroyWidget(widget); }

Widget getWidget() { return (widget); }


/****************************************************************
 * RESOURCE MEMBER FUNCTIONS
 ****************************************************************/

MOTIF_SG_RESOURCE(editable,Editable,Boolean)
MOTIF_SG_RESOURCE(fontList,FontList,XmFontList)
MOTIF_SG_RESOURCE(foreground,Foreground,Pixel)
MOTIF_SG_RESOURCE(height,Height,Dimension) 
MOTIF_SG_RESOURCE(width,Width,Dimension) 
MOTIF_G_RESOURCE(x,X,Position)

XRTGEAR_SG_RESOURCE(FontListSelected, XmFontList)
XRTGEAR_SG_RESOURCE(Label, XrtGearObject)
XRTGEAR_SG_RESOURCE(LabelAlignment, unsigned char)
XRTGEAR_SG_RESOURCE(MarginLeft, Dimension) 
XRTGEAR_SG_RESOURCE(MarginRight, Dimension)  
XRTGEAR_SG_RESOURCE(NodeAlignment, unsigned char)
XRTGEAR_SG_RESOURCE(Selected, Boolean)
XRTGEAR_SG_RESOURCE(WidthResizePolicy, XrtGearColumnResizePolicy)
XRTGEAR_SG_RESOURCE(WidthSizingPolicy, XrtGearSizingPolicy) 
XRTGEAR_SG_RESOURCE(WidthMaximum, Dimension)  
XRTGEAR_SG_RESOURCE(WidthMinimum, Dimension)  
XRTGEAR_SG_RESOURCE(WidthPreferredCount, int) 

XRTGEAR_SG_RESOURCE(ResizeCallback, XtCallbackList)

// widget routines
void addCallback(String name, XtCallbackProc callback, XtPointer client_data)
{
	XtAddCallback(widget, name, callback, client_data);
}

/****************************************************************
 * CONVENIENCE FUNCTIONS
 ****************************************************************/

void destroy(void)			{ XtDestroyWidget(widget); }
Display * getDisplay(void) 	{ return XtDisplay(widget); }
String getName(void)		{ return XtName(widget); }
Widget getParent(void)		{ return XtParent(widget); }

protected:
	Widget widget;

	Arg args[1]; 	// Needed for inline methods XRTGEAR_SG_RESOURCE and G_RESOURCE

};


/****************************************************************
 *              XrtNodeStyle			
 ****************************************************************/

class XrtNodeStyle : public XrtManager{
public:

// Constructor
XrtNodeStyle(Widget parent, String name, Arg *arglist, int argcount)
{
	widget = XmCreateXrtNodeStyle(parent, name, arglist, argcount);
} 

// Destructor
virtual ~XrtNodeStyle() { XtDestroyWidget(widget); }

Widget getWidget() { return (widget); }


/****************************************************************
 * RESOURCE MEMBER FUNCTIONS
 ****************************************************************/

MOTIF_SG_RESOURCE(background,Background,Pixel)
MOTIF_SG_RESOURCE(fontList,FontList,XmFontList)
MOTIF_SG_RESOURCE(foreground,Foreground,Pixel)
MOTIF_G_RESOURCE(height,Height,Dimension)
XRTGEAR_SG_RESOURCE(BackgroundSelected,Pixel)
XRTGEAR_SG_RESOURCE(FontListSelected,XmFontList) 
XRTGEAR_SG_RESOURCE(ForegroundSelected,Pixel)
XRTGEAR_SG_ICON(IconClosed,XrtGearIcon)
XRTGEAR_SG_ICON(IconClosedSelected,XrtGearIcon)
XRTGEAR_SG_ICON(IconItem,XrtGearIcon)
XRTGEAR_SG_ICON(IconItemSelected,XrtGearIcon)
XRTGEAR_SG_ICON(IconOpen, XrtGearIcon)
XRTGEAR_SG_ICON(IconOpenSelected, XrtGearIcon)
XRTGEAR_SG_RESOURCE(LayoutSpacing, Dimension) 
XRTGEAR_SG_RESOURCE(LineColor, Pixel)
XRTGEAR_SG_RESOURCE(LineStyle, XrtGearLineStyle)
XRTGEAR_SG_RESOURCE(LineWidth, Dimension) 
XRTGEAR_SG_RESOURCE(ShortcutColor, Pixel)
XRTGEAR_SG_RESOURCE(ShortcutShow, Boolean)
XRTGEAR_SG_RESOURCE(FolderShortcutShow, Boolean)
XRTGEAR_SG_RESOURCE(ShortcutSize, Dimension) 

/****************************************************************
 * CONVENIENCE FUNCTIONS
 ****************************************************************/

void destroy(void)			{ XtDestroyWidget(widget); }
Display * getDisplay(void) 	{ return XtDisplay(widget); }
String getName(void)		{ return XtName(widget); }
Widget getParent(void)		{ return XtParent(widget); }
Boolean isManaged(void)		{ return XtIsManaged(widget); }
Boolean isRealized(void)	{ return XtIsRealized(widget); }
void manageChild(void)		{ XtManageChild(widget); }

protected:
	Widget widget;

	Arg args[1]; 	// Needed for inline methods XRTGEAR_SG_RESOURCE and G_RESOURCE

};


/****************************************************************
 *              XrtProgress			
 ****************************************************************/

class XrtProgress {
public:

// Constructor
XrtProgress(Widget parent, String name, Arg *arglist, int argcount)
{
	widget = XmCreateXrtProgress(parent, name, arglist, argcount);
} 

// Destructor
virtual ~XrtProgress() { XtDestroyWidget(widget); }

Widget getWidget() { return (widget); }


/****************************************************************
 * RESOURCE MEMBER FUNCTIONS
 ****************************************************************/

// Resources inherited from XmPrimitive
MOTIF_SG_RESOURCE(background,Background,Pixel)
MOTIF_SG_RESOURCE(foreground,Foreground,Pixel)
MOTIF_SG_RESOURCE(height,Height,Dimension)
MOTIF_SG_RESOURCE(width,Width,Dimension)
MOTIF_SG_RESOURCE(x,X,Position)
MOTIF_SG_RESOURCE(y,Y,Position)
MOTIF_SG_RESOURCE(alignment,Alignment, unsigned char)

// XrtProgress resources
MOTIF_SG_RESOURCE(marginHeight,MarginHeight,Dimension) 
MOTIF_SG_RESOURCE(marginWidth,MarginWidth,Dimension) 
MOTIF_SG_RESOURCE(maximum,Maximum,int)
MOTIF_SG_RESOURCE(minimum,Minimum,int)
MOTIF_SG_RESOURCE(recomputeSize,RecomputeSize,Boolean)
MOTIF_SG_RESOURCE(value,Value,int)
XRTGEAR_SG_ICON(Icon, XrtGearIcon)
XRTGEAR_SG_RESOURCE(LabelAlignment, XrtGearAlignment)
XRTGEAR_SG_RESOURCE(LabelFormat, char *)
XRTGEAR_SG_RESOURCE(LabelShow, Boolean)
XRTGEAR_SG_RESOURCE(ProgressTimeOut, unsigned long)
XRTGEAR_SG_RESOURCE(ProgressType, XrtGearProgressType)

// Resource Callback Functions
XRTGEAR_SG_RESOURCE(LabelFormatCallback, XtCallbackList)
XRTGEAR_SG_RESOURCE(ProgressCallback, XtCallbackList)

// widget routines
void addCallback(String name, XtCallbackProc callback, XtPointer client_data)
{
	XtAddCallback(widget, name, callback, client_data);
}

/****************************************************************
 * CONVENIENCE FUNCTIONS
 ****************************************************************/

void destroy(void)			{ XtDestroyWidget(widget); }
Display * getDisplay(void) 	{ return XtDisplay(widget); }
String getName(void)		{ return XtName(widget); }
Widget getParent(void)		{ return XtParent(widget); }
Boolean isManaged(void)		{ return XtIsManaged(widget); }
Boolean isRealized(void)	{ return XtIsRealized(widget); }
void manageChild(void)		{ XtManageChild(widget); }

protected:
	Widget widget;
	Arg args[1]; 	// Needed for inline methods XRTGEAR_SG_RESOURCE and G_RESOURCE

};


/****************************************************************
 *              XrtGearCombo			
 ****************************************************************/

class XrtGearCombo : public XrtManager{
public:

// Constructor
XrtGearCombo(Widget parent, String name, Arg *arglist, int argcount)
{
	widget = XmCreateXrtGearCombo(parent, name, arglist, argcount);
} 

// Destructor
virtual ~XrtGearCombo() { XtDestroyWidget(widget); }

/****************************************************************
 * RESOURCE MEMBER FUNCTIONS
 ****************************************************************/

XRTGEAR_SG_RESOURCE(AutoComplete,Boolean)
XRTGEAR_SG_RESOURCE(ArrowType, XrtGearArrowType)
XRTGEAR_SG_RESOURCE(Alignment, XrtGearMenuAlignment)
XRTGEAR_SG_RESOURCE(MenuCallback, XtCallbackList)
XRTGEAR_SG_RESOURCE(PickList, char **)
XRTGEAR_SG_RESOURCE(PickListIndex, int)
XRTGEAR_SG_RESOURCE(SearchPolicy, XrtGearSearchPolicy)
XRTGEAR_SG_RESOURCE(VisibleItemCount,int)

XRTGEAR_G_RESOURCE(Arrow , Widget)
XRTGEAR_G_RESOURCE(TextField, Widget)
XRTGEAR_G_RESOURCE(MenuList, Widget)

// widget routines
void addCallback(String name, XtCallbackProc callback, XtPointer client_data)
{
	XtAddCallback(widget, name, callback, client_data);
}

};


/****************************************************************
 *              XrtPanedWindow			
 ****************************************************************/

class XrtPanedWindow : public XrtManager{
public:

// Constructor
XrtPanedWindow(Widget parent, String name, Arg *arglist, int argcount)
{
	widget = XmCreateXrtPanedWindow(parent, name, arglist, argcount);
} 

// Destructor
virtual ~XrtPanedWindow() { XtDestroyWidget(widget); }

/****************************************************************
 * RESOURCE MEMBER FUNCTIONS
 ****************************************************************/

XRTGEAR_SG_RESOURCE(MarginHeight,Dimension)
XRTGEAR_SG_RESOURCE(MarginWidth,Dimension)
XRTGEAR_SG_RESOURCE(Orientation,unsigned char)
XRTGEAR_SG_RESOURCE(PaneResizeCallback,XtCallbackList)
XRTGEAR_SG_RESOURCE(RecomputeSize,Boolean)
XRTGEAR_SG_RESOURCE(SashHeight,Dimension)
XRTGEAR_SG_RESOURCE(SashIndent,Position)
XRTGEAR_SG_RESOURCE(SashShadowThickness,Dimension)
XRTGEAR_SG_RESOURCE(SashWidth,Dimension)
XRTGEAR_SG_RESOURCE(SeparatorShow,Boolean)
XRTGEAR_SG_RESOURCE(Spacing,Dimension)

// constraint resources cannot be implemented in C++ model we use

// widget routines
void addCallback(String name, XtCallbackProc callback, XtPointer client_data)
{
	XtAddCallback(widget, name, callback, client_data);
}

};


/****************************************************************
 *              XrtLWNode			
 ****************************************************************/

class XrtLWNode {
public:

// Default Constructor Required by derived classes, does nothing
XrtLWNode()
	{}

// Constructor
XrtLWNode(Widget parent, String name, XrtGearObject label) {
	widget = XrtGearNodeCreateLW(parent, name, label);
}

// Destructor
virtual ~XrtLWNode() {
	XrtGearNodeDestroy(widget);
}

Boolean isNode() {
	return XrtGearIsNode(widget);
}
Boolean getSelected() {
	return XrtGearNodeGetSelected(widget);
}
XrtGearObject getLabel() {
	return XrtGearNodeGetLabel(widget);
}
Boolean setLabel(XrtGearObject label) {
	return XrtGearNodeSetLabel(widget, label);
}
Widget getNodeStyle() {
	return XrtGearNodeGetNodeStyle(widget);
}
Boolean setNodeStyle(Widget style) {
	return XrtGearNodeSetNodeStyle(widget, style);
}
XtPointer getUserData() {
	return XrtGearNodeGetUserData(widget);
}
Boolean setUserData(XtPointer user_data) {
	return XrtGearNodeSetUserData(widget, user_data);
}
String getName() {
	return XrtGearNodeGetName(widget);
}
Widget getParent() {
	return XrtGearNodeGetParent(widget);
}
Dimension getHeight() {
	return XrtGearNodeGetHeight(widget);
}
Boolean setSelected(Boolean selected) {
	return XrtGearNodeSetSelected(widget, selected);
}
Boolean getEditable() {
   return XrtGearNodeGetEditable(widget);
}
Boolean setEditable(Boolean editable) {
   return XrtGearNodeSetEditable(widget, editable);
}

protected:
	Widget widget;

};


/****************************************************************
 *              XrtLWFolder			
 ****************************************************************/

class XrtLWFolder : public XrtLWNode{
public:

// Constructor
XrtLWFolder(Widget parent, String name, XrtGearObject label, XrtGearFolderState initial_state) {
	widget = XrtGearFolderCreateLW(parent, name, label, initial_state);
}
XrtLWFolder(Widget parent, char *buffer, Boolean full_path, XrtGearFolderState initial_state, String indent, String separator, String open_escape, String close_escape) {
	widget = XrtGearNodeCreateLWTreeFromBuffer(parent, buffer, full_path, initial_state, indent, separator, open_escape, close_escape);
}
XrtLWFolder(Widget parent, FILE *stream, Boolean full_path,XrtGearFolderState initial_state, String indent, String separator, String open_escape, String close_escape) {
	widget = XrtGearNodeCreateLWTreeFromStream(parent, stream, full_path, initial_state, indent, separator, open_escape, close_escape);
}

// Destructor
virtual ~XrtLWFolder() {}

Boolean isNodeFolder() {
   return XrtGearIsNodeFolder(widget);
}
XrtGearFolderState getFolderState() {
   return XrtGearNodeGetFolderState(widget);
}
XrtGearObject getChildren() {
   return XrtGearNodeGetChildren(widget);
}

protected:
	Widget widget;

};


/****************************************************************
 *              XrtColorEditor			
 ****************************************************************/

class XrtColorEditor {
public:

// Constructor
XrtColorEditor(Widget parent, String name, Boolean popup) {
	editor = XrtGearColorEditorCreate(parent, name, popup);
}

// Destructor
virtual ~XrtColorEditor() { XrtGearColorEditorDestroy(editor); }

Boolean isColorEditor() {
	return XrtGearIsColorEditor(editor);
}
XrtGearObject copy(String new_name) {
	return XrtGearColorEditorCopy(editor, new_name);
}
String getName() {
	return XrtGearColorEditorGetName(editor);
}
Boolean show(Position x, Position y) {
	return XrtGearColorEditorShow(editor, x, y);
}
Boolean hide() {
	return XrtGearColorEditorHide(editor);
}
Boolean isShowing() {
	return XrtGearColorEditorIsShowing(editor);
}
Widget getChild(XrtColorEditorChild child) {
	return XrtGearColorEditorGetChild(editor, child);
}
void setColorName(String color) {
	XrtGearColorEditorSetColorName(editor, color);
}
void setColorList(String *color_list) {
	XrtGearColorEditorSetColorList(editor, color_list);
}
void setRGBLabels(XmString red, XmString green, XmString blue) {
	XrtGearColorEditorSetRGBLabels(editor, red, green, blue);
}
void setRGBValues(unsigned int red, unsigned int green, unsigned int blue) {
	XrtGearColorEditorSetRGBValues(editor, red, green, blue);
}
void setHSBLabels(XmString hue, XmString saturation, XmString brightness) {
	XrtGearColorEditorSetHSBLabels(editor, hue, saturation, brightness);
}
void setHSBValues(unsigned int hue, unsigned int saturation, unsigned int brightness) {
	XrtGearColorEditorSetHSBValues(editor, hue, saturation, brightness);
}
String getColorName(Boolean match) {
	return XrtGearColorEditorGetColorName(editor, match);
}
void getRGBLabels(XmString *red, XmString *green, XmString *blue) {
	XrtGearColorEditorGetRGBLabels(editor, red, green, blue);
}
void getRGBValues(unsigned int *red, unsigned int *green, unsigned int *blue) {
	XrtGearColorEditorGetRGBValues(editor, red, green, blue);
}
void getCYMKValues(float *c, float *m, float *y, float *k) {
	XrtGearColorEditorGetCYMKValues(editor,c, m, y, k);
}
void getHSBLabels(XmString *hue, XmString *saturation, XmString *brightness) {
	XrtGearColorEditorGetHSBLabels(editor, hue, saturation, brightness);
}
void getHSBValues(unsigned int *hue, unsigned int *saturation, unsigned int *brightness) {
	XrtGearColorEditorGetHSBValues(editor,hue, saturation, brightness);
}
Boolean setEditTypes(XrtColorEditorEditTypes types) {
	return XrtGearColorEditorSetEditTypes(editor, types);
}
XrtColorEditorEditTypes getEditTypes() {
	return XrtGearColorEditorGetEditTypes(editor);
}
void addOKCallback(XtCallbackProc callback,XtPointer client_data) {
	XrtGearColorEditorAddOKCallback(editor, callback, client_data);
}
void addCancelCallback(XtCallbackProc callback,XtPointer client_data) {
	XrtGearColorEditorAddCancelCallback(editor, callback, client_data);
}
void setCloseColorProc(XrtColorEditorCloseProc proc) {
	XrtGearColorEditorSetCloseColorProc(editor, proc);
}
Pixel allocateColor(Boolean read_only) {
	return XrtGearColorEditorAllocateColor(editor, read_only);
}

protected:
	XrtGearObject editor;
};

#undef XRTGEAR_NAME2
#undef XRTGEAR_SG_RESOURCE
#undef XRTGEAR_G_RESOURCE
#undef MOTIF_NAME2
#undef MOTIF_SG_RESOURCE
#undef MOTIF_G_RESOURCE

#endif

