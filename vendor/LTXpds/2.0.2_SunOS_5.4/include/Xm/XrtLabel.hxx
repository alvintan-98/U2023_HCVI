/*
 * Copyright (c) 2000, KL GROUP INC.  
 * ALL RIGHTS RESERVED 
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
 * KL GROUP MAKES NO REPRESENTATIONS AND EXTENDS NO WARRANTIES, EX-
 * PRESS OR IMPLIED, WITH RESPECT TO THE SOFTWARE, INCLUDING, BUT
 * NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND
 * FITNESS FOR ANY PARTICULAR PURPOSE, AND THE WARRANTY AGAINST IN-
 * FRINGEMENT OF PATENTS OR OTHER INTELLECTUAL PROPERTY RIGHTS.  THE
 * SOFTWARE IS PROVIDED "AS IS", AND IN NO EVENT SHALL KL GROUP OR
 * ANY OF ITS AFFILIATES BE LIABLE FOR ANY DAMAGES, INCLUDING ANY
 * LOST PROFITS OR OTHER INCIDENTAL OR CONSEQUENTIAL DAMAGES 
 * RELATING TO THE USE OF THIS SOFTWARE.
 */

/*
 * XrtLabel.hxx - XRT/label widget C++ header file
 */
#ifndef _XrtLabel_hxx
#define _XrtLabel_hxx

#include <Xm/XrtLabel.h>

#ifdef XRTLABEL_CXX
static char	sccsid_h[] = "@(#)XrtLabel.hxx	1.1	94/09/22	KL Group Inc.";
#endif

// Token pasting macros
#if defined(sun) && !defined(SOLARIS)
#	define NAME2(a,b) a/**/b
#else
#	define NAME2(a,b) a##b
#endif

// Set, Get XmNxrtLbl resource
#define SG_RESOURCE(NAME,TYPE) 	\
  void NAME2(set,NAME) (TYPE val) { \
    XtSetArg(args[0], NAME2(XmNxrtLbl,NAME), val); \
	XtSetValues(widget, args, 1); \
  } \
  TYPE NAME2(get,NAME) (TYPE* val=0) { 	\
	TYPE gval; \
    TYPE *tmpval = &gval; \
    if (val) \
		tmpval=val; \
    XtSetArg(args[0], NAME2(XmNxrtLbl,NAME), tmpval); \
  	XtGetValues(widget, args, 1); \
    return (*tmpval); \
  }									

// Set, Get XmN resource
#define SG_XMRESOURCE(NAME,TYPE) 	\
  void NAME2(set,NAME) (TYPE val) { \
    XtSetArg(args[0], NAME2(XmN,NAME), val); \
	XtSetValues(widget, args, 1); \
  } \
  TYPE NAME2(get,NAME) (TYPE* val=0) { 	\
	TYPE gval; \
    TYPE *tmpval = &gval; \
    if (val) \
		tmpval=val; \
    XtSetArg(args[0], NAME2(XmN,NAME), tmpval); \
  	XtGetValues(widget, args, 1); \
    return (*tmpval); \
  }									

// Get resource
#define G_RESOURCE(NAME,TYPE) 	\
  TYPE NAME2(get,NAME) (TYPE* val=0) { 	\
	TYPE gval; 	\
    TYPE *tmpval = &gval; \
    if (val) \
		tmpval=val; \
    XtSetArg(args[0], NAME2(XmNxrtLbl,NAME), tmpval); \
  	XtGetValues(widget, args, 1); \
    return (*tmpval); \
  }									

class XrtLabel {
public:

// Constructor
XrtLabel(Widget parent, char *name, Arg *arglist, int nargs) 
{
	widget = XmCreateXrtLabel(parent, name, arglist, nargs);
}

// Destructor
~XrtLabel() { XtDestroyWidget(widget); }

Widget getWidget() { return (widget); }

// RESOURCES
SG_RESOURCE(BackgroundString,String)
SG_RESOURCE(BorderType,XrtLblBorderType)
SG_RESOURCE(ForegroundString,String)
SG_RESOURCE(Rotation,XrtLblRotation)
SG_XMRESOURCE(alignment,unsigned char)
SG_XMRESOURCE(fontList,XmFontList)
SG_XMRESOURCE(labelPixmap,Pixmap)
SG_XMRESOURCE(labelString,XmString)
SG_XMRESOURCE(labelType,unsigned char)
SG_XMRESOURCE(marginHeight,Dimension)
SG_XMRESOURCE(marginWidth,Dimension)
SG_XMRESOURCE(recomputeSize,Boolean)
SG_XMRESOURCE(shadowThickness,Dimension)
SG_XMRESOURCE(stringDirection,unsigned char)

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

protected:
	Widget widget;

private:
	Arg args[1]; 	// Needed for inline methods SG_RESOURCE and G_RESOURCE
};

#endif

#undef NAME2
#undef SG_RESOURCE
#undef SG_XMRESOURCE
#undef G_RESOURCE
