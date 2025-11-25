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

#include <stdio.h>
#include <stdlib.h>
#include <X11/Intrinsic.h>
#include <Xm/Xm.h>
#include <Xm/XrtGearAll.h>
#include <Xm/XrtGear.hxx>
#include "motif_tools.h"
#include "mtgear.h"
#include "smile32.xpm"
#include "sad32.xpm"


/*static char	sccsid[] = "@(#)simple_cpp.cxx	4.2	00/03/22	KL Group Inc.";*/

int
main(int argc, char *argv[])
{
    Widget toplevel;
	XrtTabManager *tabmgr;

	XrtTabButton *tabb1;
	XrtTabButton *tabb2;
	XrtTabButton *tabb3;

	XrtPushButton *page1;
	
	XrtPushButton *pushb1;
	XrtPushButton *pushb2;
	XrtPushButton *pushb3;
	XrtPushButton *pushb4;
	XrtPushButton *pushb5;

	XrtAligner *alnr;
	XrtToolbar *tbar;
	XrtToggleButton *toggleb;

	XrtGLabel  *lbl1;
	XrtGLabel  *lbl2;
	XrtGLabel  *lbl3;

	Pixmap smile_pixmap;
	Pixmap smile_mask;
	Pixmap arm_pixmap;
	Pixmap arm_mask;

	/* Initialize Intrinsics */
    toplevel = XtInitialize(argv[0], "Simple", NULL, 0, &argc, argv);
    tabmgr = new XrtTabManager(toplevel, "tabmgr", NULL, 0);
	tabmgr->setCornerSize(10);
	tabmgr->setTabRotation(XRTGEAR_ROTATE_90);
	tabmgr->setTabSide(XRTGEAR_SIDE_RIGHT);
	tabmgr->setTabSpacing(4);
	tabmgr->setTabStretch(True);
	tabmgr->setHighlightThickness(2);
	tabmgr->setShadowThickness(2);
	tabmgr->setBackground(MtCvtStringToPixel(tabmgr->getWidget(),"salmon"));
		
    tabb1  = new XrtTabButton( tabmgr->getWidget(), "Tab1", NULL, 0);
    tabb2  = new XrtTabButton( tabmgr->getWidget(), "Tab2", NULL, 0);
    tabb3  = new XrtTabButton( tabmgr->getWidget(), "Tab3", NULL, 0);

	tabb1->setLabelString(MtCreateXmString("Tab 1"));
	tabb1->setStringRotation(XRTGEAR_ROTATE_270);
	tabb2->setLabelString(MtCreateXmString("Tab 2"));
	tabb2->setStringRotation(XRTGEAR_ROTATE_270);
	tabb3->setLabelString(MtCreateXmString("Tab 3"));
	tabb3->setStringRotation(XRTGEAR_ROTATE_270);
	
	MtCreatePixmapFromXpmData(tabmgr->getWidget(),smile32_xpm,&smile_pixmap,&smile_mask);
	MtCreatePixmapFromXpmData(tabmgr->getWidget(),sad32_xpm,&arm_pixmap,&arm_mask);

	page1  = new XrtPushButton( tabmgr->getWidget(), "page1", NULL, 0);
	page1->setArmMask(arm_mask);
	page1->setArmPixmap(arm_pixmap);
	page1->setMask(smile_mask);
	page1->setLabelPixmap(smile_pixmap);
	page1->setLabelType(XRTGEAR_TYPE_STRING_PIXMAP);
	page1->setLayoutSpacing(10);
	page1->setLabelString(XmStringCreateLtoR("Smile !", XmFONTLIST_DEFAULT_TAG));
	
	alnr  = new XrtAligner( tabmgr->getWidget(), "alnr", NULL, 0);
	alnr->setColumnSpacing(10);
	alnr->setMarginHeight(5);
	alnr->setMarginWidth(5);
	alnr->setOrientation(XmVERTICAL);
	alnr->setRowSpacing(10);
	
	lbl1	= new XrtGLabel(alnr->getWidget(), "lbl1", NULL, 0);
	pushb1	= new XrtPushButton(alnr->getWidget(), "pushb1", NULL, 0);
    lbl2 	= new XrtGLabel(alnr->getWidget(), "lbl2", NULL, 0);
    pushb2	= new XrtPushButton(alnr->getWidget(), "pushb2", NULL, 0);
    lbl3	= new XrtGLabel(alnr->getWidget(), "lbl3", NULL, 0);

	toggleb	= new XrtToggleButton(alnr->getWidget(), "toggleb", NULL, 0);
	toggleb->setSelectColor  (MtCvtStringToPixel(toggleb->getWidget(), "red"));
	toggleb->setUnselectColor(MtCvtStringToPixel(toggleb->getWidget(),"green"));
	toggleb->setIndicator(XRTGEAR_INDICATOR_CROSS_BOX);
	toggleb->setState(XRTGEAR_STATE_OFF);

	tbar	= new XrtToolbar(tabmgr->getWidget(), "tbar1", NULL, 0);
	tbar->setMarginWidth(80);
	tbar->setMarginHeight(80);
	tbar->setOrientation(XmVERTICAL);
	
	pushb3	= new XrtPushButton(tbar->getWidget(), "pushb3", NULL, 0);
	pushb4	= new XrtPushButton(tbar->getWidget(), "pushb4", NULL, 0);
	pushb5	= new XrtPushButton(tbar->getWidget(), "pushb5", NULL, 0);

	tabb1->manageChild();
	tabb2->manageChild();
	tabb3->manageChild();
	
	page1->manageChild();

	alnr->manageChild();
	lbl1->manageChild();
	lbl2->manageChild();
	lbl3->manageChild();
	pushb1->manageChild();
	pushb2->manageChild();
	toggleb->manageChild();

	tbar->manageChild();
	pushb3->manageChild();
	pushb4->manageChild();
	pushb5->manageChild();

	tabmgr->manageChild();
	
    XtRealizeWidget(toplevel);
    XtMainLoop();

	/* Some (namely QNX) C++ compilers require this */
	return(0);
}
