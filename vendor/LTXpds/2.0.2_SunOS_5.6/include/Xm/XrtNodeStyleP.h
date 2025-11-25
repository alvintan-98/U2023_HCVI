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

#ifndef  _XmXrtNodeStyleP_h
#define _XmXrtNodeStyleP_h

#include <X11/IntrinsicP.h>
#include <X11/ObjectP.h>
#include "XrtGearString.h"

#ifdef NDEBUG
static char nodestylep_sccsid_h[] = "@(#)XrtNodeStyleP.h	2.16 98/07/02    KL Group Inc.";
#endif

typedef struct _XmXrtNodeStyleClassPart
{
   caddr_t extension;
} XmXrtNodeStyleClassPart;

typedef struct _XmXrtNodeStyleClassRec {
    ObjectClassPart             object_class;
    XmXrtNodeStyleClassPart     style_class;
} XmXrtNodeStyleClassRec;

externalref XmXrtNodeStyleClassRec xmXrtNodeStyleClassRec;

/*
 *	The XrtNodeStyle instance record
*/

typedef struct _XrtNodeStyleImpl {
    /* Resources */
	Pixel		background_selected;/* XmNxrtGearBackgroundSelected */
	XrtGearIcon	closed;			/* XmNxrtGearIconClosed */
	XrtGearIcon	closed_selected;/* XmNxrtGearIconClosedSelected */
	XmFontList	fontlist;		/* XmNfontList */
	XmFontList	fontlist_selected;/* XmNxrtGearFontListSelected */
	Pixel		foreground;		/* XmNforeground */
    Pixel       background;     /* XmNbackground */
	Pixel		foreground_selected;/* XmNxrtGearForegroundSelected */
	Dimension	height;			/* XmNheight */
	XrtGearIcon	item;			/* XmNxrtGearIconItem */
	XrtGearIcon	item_selected; 	/* XmNxrtGearIconItemSelected */
	Pixel		line_color;		/* XmNxrtGearLineColor */
	XrtGearLineStyle line_style; /* XmNxrtGearLineStyle */
	Dimension	line_width;		/* XmNxrtGearLineWidth */
	XrtGearIcon	open;			/* XmNxrtGearIconOpen */
	XrtGearIcon	open_selected;	/* XmNxrtGearIconOpenSelected */
	Dimension	layout_spacing;	/* XmNxrtGearLayoutSpacing */
	Pixel	 	shortcut_color;	/* XmNxrtGearShortcutColor */
	Boolean 	shortcut_show;	/* XmNxrtGearShortcutShow */
	Boolean 	folder_shortcut_show;	/* XmNxrtGearFolderShortcutShow */
	Dimension   shortcut_size; 	/* XmNxrtGearShortcutSize */

	/* private resources */
    GC background_gc;
    GC foreground_gc;
    GC foreground_selected_gc;
    GC background_selected_gc;
	GC line_gc;
	GC shortcut_gc;
} XrtNodeStyleImpl;

typedef struct _XmXrtNodeStylePart
{
	XrtNodeStyleImpl			impl;
} XmXrtNodeStylePart;

typedef struct _XmXrtNodeStyleRec
{
    ObjectPart              object;
	XmXrtNodeStylePart		style;
} XmXrtNodeStyleRec;

#define XrtNodeStyle_IMPL(w)	&((XmXrtNodeStyleRec *) (w))->style.impl

typedef Widget XrtNodeStyleObject;

extern Boolean xrtgear_style_addToParent(Widget parent, Widget child);
extern Boolean xrtgear_style_removeFromParent(Widget child);

#endif  /* _XmXrtNodeStyle_h */

