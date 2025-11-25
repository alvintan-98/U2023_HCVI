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

#if 0
static char     sccsid[] = "@(#)complex_cpp.cxx	4.2 00/03/22     KL Group Inc.";
#endif

#include <stdio.h>
#include <stdlib.h>
#include <X11/Intrinsic.h>
#include <Xm/Xm.h>
#include <Xm/MwmUtil.h>
#include <X11/Shell.h>
#include <Xm/MenuShell.h>
#include <Xm/BulletinB.h>
#include <Xm/Frame.h>
#include <Xm/Text.h>
#include <Xm/ScrolledW.h>
#include <Xm/TextF.h>

#include <Xm/XrtGear.hxx>
#include <Xm/XrtGearAll.h>
#include "xpm.h"
#include "motif_tools.h"
#include "mtgear.h"

#include "kl.xpm"
#include "racecar.xpm"
#include "smile32.xpm"
#include "sad32.xpm"
#include "green16.xpm"
#include "reload16.xpm"
#include "checks16.xpm"

// XRT/gear icons
#include "xrtAligner.xpm"
#include "xrtColumn.xpm"
#include "xrtGearCombo.xpm"
#include "xrtGLabel.xpm"
#include "xrtNodeStyle.xpm"
#include "xrtOutliner.xpm"
#include "xrtProgress.xpm"
#include "xrtPushB.xpm"
#include "xrtTabB.xpm"
#include "xrtTabM.xpm"
#include "xrtToggleB.xpm"
#include "xrtToolbar.xpm"

String pickList_zodiac[] = {
	"Aries","Taurus","Gemini","Cancer","Leo","Virgo","Libra",
	"Scorpio","Sagittarius","Capricorn","Aquarius","Pisces",
	NULL
};

String pickList_xrt[] = {
  "XRT/gear", "XRT/3d", "XRT/graph", "XRT/table", "XRT/field",
  NULL
};


// XrtOutliner data
static char treeData[] = "\
AT&G Super PC\n\
\tMonitor\n\
\t\tTube,1,400.00,3274-28\n\
\t\tPower Supply,1,15.00,6234-8\n\
\t\tElectronic Components,4,27.00,232-9\n\
\tMain Unit\n\
\t\t2G Hard Disk Drive,1,300,2143213-3\n\
\t\t3.5 Floppy Drive,1,80.00,12323-89\n\
\t\t100W Power Supply,1,50.00,238743-3\n\
\t\tPCI Motherboard,1,80.00,324324-2\n\
\t\tCPU P5+,1,543.00,8769-673\n\
\t\tVideo Components\n\
\t\t\tAGI Video Blunder,1,177.00,7623-545\n\
\t\t\t2M RAM,2,76.00,213244-5\n\
\t\tSound Smasher 64,1,167.00,232454-1\n\
\tKeyboard\n\
\t\tKeys,101,.20,87324-8\n\
\t\tHousing,1,2.00,78234-3\n\
\t\tCircuit Board,1,6.00,3247-77\n\
\tAudio Speakers,2,14.00,87699-3\n\
\tMouse\n\
\t\tHousing,1,2.00,78546-4\n\
\t\tRollers,3,.22,435454-9\n\
\t\tBall,1,2.44,7657-890";

static void setIndicatorList(XrtToggleButton *toggle)
{
#include "rotateNone.xpm"
#include "rotate270.xpm"
#include "rotate090.xpm"
#include "rotate180.xpm"

	Pixmap rotation_pixmaps[5], rotation_masks[5];
	/* build the pixmaps */
	MtCreatePixmapFromXpmData(toggle->getWidget(), rotateNone_xpm, &rotation_pixmaps[0],
			  &rotation_masks[0]);
	MtCreatePixmapFromXpmData(toggle->getWidget(), rotate270_xpm, &rotation_pixmaps[1],
			  &rotation_masks[1]);
	MtCreatePixmapFromXpmData(toggle->getWidget(), rotate180_xpm, &rotation_pixmaps[2],
			  &rotation_masks[2]);
	MtCreatePixmapFromXpmData(toggle->getWidget(), rotate090_xpm, &rotation_pixmaps[3],
			  &rotation_masks[3]);
	rotation_pixmaps[4] = rotation_masks[4] = 0;

	toggle->setIndicatorPixmapList( rotation_pixmaps );
	toggle->setIndicatorMaskList( rotation_masks );

}

/* XrtProgress CBs */

static XtIntervalId interval_id = 0;

static void 
work_proc(XtPointer client_data, XtIntervalId *timer)
{
	Widget progress = (Widget) client_data;
	int value, maximum;

	XtVaGetValues(progress,
				  XmNvalue, &value,
				  XmNmaximum, &maximum,
				  NULL);

	if (value + 1 <= maximum) {
		XtVaSetValues(progress,
					  XmNvalue, value + 1,
					  NULL);

		interval_id = XtAppAddTimeOut(XtWidgetToApplicationContext(progress),
									  (unsigned long) 20, (XtTimerCallbackProc) work_proc,
									  (XtPointer) progress);
	}
	else {
		interval_id = 0;
	}
}

static void
startCB(Widget w, XtPointer client_data, XtPointer call_data)
{
    Widget progress = (Widget) client_data;
	
	if (interval_id != 0) {
		XtRemoveTimeOut(interval_id);
	}

	interval_id = XtAppAddTimeOut(XtWidgetToApplicationContext(w),
								  (unsigned long) 20, (XtTimerCallbackProc) work_proc,
								  (XtPointer) progress);

}

static void
stopCB(Widget w, XtPointer client_data, XrtProgress *progress)
{
	if (interval_id != 0) {
		XtRemoveTimeOut(interval_id);
		interval_id = 0;
	}
}

static void
resetCB(Widget w, XtPointer client_data, XtPointer call_data)
{
    Widget progress = (Widget) client_data;
  
	XtVaSetValues(progress,
				  XmNvalue, 0,
				  NULL);
}


int
main(int argc, char **argv)
{
	Widget toplevel, text1, text2, scrolledWindow, scrolledText1,
	  frame1, XrtToolbar_page, frame2;

	XrtTabManager	 	*tabm;
	XrtTabButton 		*tabb1;
	XrtTabButton 		*tabb2;
	XrtTabButton 		*tabb3;
	XrtTabButton 		*tabb4;
	XrtTabButton 		*tabb5;
	XrtTabButton 		*tabb6;
	XrtTabButton 		*tabb9;
	XrtTabButton		*tabb7;
	XrtTabButton		*tabb8;
	XrtAligner	 		*XrtAligner_page;
	XrtGLabel	  		*label1;
	XrtGearCombo		*combo1;
	XrtGLabel			*label2;
	XrtGLabel			*label3;
	XrtGLabel			*label4;
	XrtGLabel			*label5;
	XrtGLabel			*label6;
	XrtToolbar			*XrtGearCombo_page;
	XrtGLabel			*label7;
	XrtAligner			*aligner4;
	XrtGLabel			*label8;
	XrtGearCombo		*combo2;
	XrtGLabel			*label19;
	XrtGearCombo		*combo3;
	XrtGLabel			*label9;
	XrtGearCombo		*combo4;
	XrtToolbar			*XrtGLabel_page;
	XrtGLabel			*label10;
	XrtGLabel			*label11;
	XrtGLabel			*label13;
	XrtGLabel			*label12;
	XrtOutliner			*XrtOutliner_page;
	XrtColumn			*column1;
	XrtColumn			*column2;
	XrtColumn			*column3;
	XrtColumn			*column4;
	XrtToolbar			*XrtProgress_page;
	XrtGLabel			*label14;
	XrtToolbar			*toolbar1;
	XrtPushButton	 	*start;
	XrtPushButton	 	*stop;
	XrtPushButton	 	*reset;
	XrtProgress			*progress;
	XrtPushButton	 	*XrtPushB_page;
	XrtTabManager	 	*XrtTabM_page;
	XrtTabButton		*red;
	XrtTabButton		*green;
	XrtTabButton		*blue;
	XrtGLabel			*red_label;
	XrtGLabel			*green_label;
	XrtGLabel			*blue_label;
	XrtToolbar			*XrtToggleB_page;
	XrtGLabel			*label15;
	XrtAligner			*aligner5;
	XrtGLabel			*label16;
	XrtToggleButton		*toggle1;
	XrtGLabel			*label17;
	XrtToggleButton		*toggle2;
	XrtGLabel			*label18;
	XrtToggleButton		*toggle3;
	XrtToolbar			*toolbar3;
	XrtPushButton	 	*pushb1;
	XrtPushButton	 	*pushb2;
	XrtPushButton	 	*pushb3;
	XrtToolbar			*toolbar4;
	XrtPushButton	 	*pushb6;
	XrtPushButton	 	*pushb4;
	XrtPushButton	 	*pushb5;
	XrtToolbar			*toolbar5;
	XrtPushButton	 	*pushb7;
	XrtPushButton	 	*pushb8;
	XrtPushButton	 	*pushb9;
	XrtPushButton	 	*pushb10;
	XrtPushButton	 	*pushb11;
	XrtPushButton	 	*pushb12;

	Pixmap
	  kl, kl_mask,
	  racecar, racecar_mask,
	  smile32, smile32_mask,
	  sad32, sad32_mask,
	  green16, green16_mask,
	  reload16, reload16_mask,
	  checks16, checks16_mask,
	  xrtAligner, xrtAligner_mask,
	  xrtColumn, xrtColumn_mask,
	  xrtGearCombo, xrtGearCombo_mask,
	  xrtGLabel, xrtGLabel_mask,
	  xrtNodeStyle, xrtNodeStyle_mask,
	  xrtOutliner, xrtOutliner_mask,
	  xrtProgress, xrtProgress_mask,
	  xrtPushB, xrtPushB_mask,
	  xrtTabB, xrtTabB_mask,
	  xrtTabM, xrtTabM_mask,
	  xrtToggleB, xrtToggleB_mask,
	  xrtToolbar, xrtToolbar_mask;

	/* Initialize Intrinsics */
    toplevel = XtInitialize(argv[0], "Gear", NULL, 0, &argc, argv);

	/* Creation of pixmaps */
	MtCreatePixmapFromXpmData(toplevel,kl_xpm, &kl, &kl_mask);
	MtCreatePixmapFromXpmData(toplevel,racecar_xpm, &racecar, &racecar_mask);
	MtCreatePixmapFromXpmData(toplevel,smile32_xpm, &smile32, &smile32_mask);
	MtCreatePixmapFromXpmData(toplevel,sad32_xpm, &sad32, &sad32_mask);
	MtCreatePixmapFromXpmData(toplevel,green16_xpm, &green16, &green16_mask);
	MtCreatePixmapFromXpmData(toplevel,reload16_xpm, &reload16, &reload16_mask);
	MtCreatePixmapFromXpmData(toplevel,checks16_xpm, &checks16, &checks16_mask);
	MtCreatePixmapFromXpmData(toplevel,xrtAligner_xpm, &xrtAligner, &xrtAligner_mask);
	MtCreatePixmapFromXpmData(toplevel,xrtColumn_xpm, &xrtColumn, &xrtColumn_mask);
	MtCreatePixmapFromXpmData(toplevel,xrtGearCombo_xpm, &xrtGearCombo, &xrtGearCombo_mask);
	MtCreatePixmapFromXpmData(toplevel,xrtGLabel_xpm, &xrtGLabel, &xrtGLabel_mask);
	MtCreatePixmapFromXpmData(toplevel,xrtNodeStyle_xpm, &xrtNodeStyle, &xrtNodeStyle_mask);
	MtCreatePixmapFromXpmData(toplevel,xrtOutliner_xpm, &xrtOutliner, &xrtOutliner_mask);
	MtCreatePixmapFromXpmData(toplevel,xrtProgress_xpm, &xrtProgress, &xrtProgress_mask);
	MtCreatePixmapFromXpmData(toplevel,xrtPushB_xpm, &xrtPushB, &xrtPushB_mask);
	MtCreatePixmapFromXpmData(toplevel,xrtTabB_xpm, &xrtTabB, &xrtTabB_mask);
	MtCreatePixmapFromXpmData(toplevel,xrtTabM_xpm, &xrtTabM, &xrtTabM_mask);
	MtCreatePixmapFromXpmData(toplevel,xrtToggleB_xpm, &xrtToggleB, &xrtToggleB_mask);
	MtCreatePixmapFromXpmData(toplevel,xrtToolbar_xpm, &xrtToolbar, &xrtToolbar_mask);

	/* Creation of tabm */
	tabm = new XrtTabManager( toplevel, "tabm", NULL, 0);
	tabm->setX( 440 );
	tabm->setY( 410 );
	tabm->setTabSide( XRTGEAR_SIDE_LEFT );

	/* Creation of tabb1 */
	tabb1 = new XrtTabButton( tabm->getWidget(), "tabb1", NULL, 0 );
	tabb1->setLabelPixmap( xrtAligner );
	tabb1->setLabelType( XRTGEAR_TYPE_STRING_PIXMAP );
	tabb1->setMask( xrtAligner_mask );
	tabb1->setLabelString( XmStringCreateSimple("Aligner") );
	tabb1->setAlignment( XRTGEAR_ALIGN_BEGINNING );

	/* Creation of tabb2 */
	tabb2 = new XrtTabButton( tabm->getWidget(), "tabb2", NULL, 0 );
	tabb2->setLabelString( XmStringCreateSimple("Combo") );
	tabb2->setLabelPixmap( xrtGearCombo );
	tabb2->setLabelType( XRTGEAR_TYPE_STRING_PIXMAP );
	tabb2->setMask( xrtGearCombo_mask );
	tabb2->setAlignment( XRTGEAR_ALIGN_BEGINNING );

	/* Creation of tabb3 */
	tabb3 = new XrtTabButton( tabm->getWidget(), "tabb3", NULL, 0 );
	tabb3->setLabelString( XmStringCreateSimple("Label") );
	tabb3->setMask( xrtGLabel_mask );
	tabb3->setLabelType( XRTGEAR_TYPE_STRING_PIXMAP );
	tabb3->setAlignment( XRTGEAR_ALIGN_BEGINNING );
	tabb3->setLabelPixmap( xrtGLabel );

	/* Creation of tabb4 */
	tabb4 = new XrtTabButton( tabm->getWidget(), "tabb4", NULL, 0 );
	tabb4->setLabelString( XmStringCreateSimple("Outliner") );
	tabb4->setMask( xrtOutliner_mask );
	tabb4->setLabelType( XRTGEAR_TYPE_STRING_PIXMAP );
	tabb4->setAlignment( XRTGEAR_ALIGN_BEGINNING );
	tabb4->setLabelPixmap( xrtOutliner );

	/* Creation of tabb5 */
	tabb5 = new XrtTabButton( tabm->getWidget(), "tabb5", NULL, 0 );
	tabb5->setLabelString( XmStringCreateSimple("Progress") );
	tabb5->setMask( xrtProgress_mask );
	tabb5->setLabelType( XRTGEAR_TYPE_STRING_PIXMAP );
	tabb5->setLabelPixmap( xrtProgress );
	tabb5->setAlignment( XRTGEAR_ALIGN_BEGINNING );

	/* Creation of tabb6 */
	tabb6 = new XrtTabButton( tabm->getWidget(), "tabb6", NULL, 0 );
	tabb6->setLabelString( XmStringCreateSimple("Push B.") );
	tabb6->setMask( xrtPushB_mask );
	tabb6->setLabelType( XRTGEAR_TYPE_STRING_PIXMAP );
	tabb6->setLabelPixmap( xrtPushB );
	tabb6->setAlignment( XRTGEAR_ALIGN_BEGINNING );

	/* Creation of tabb9 */
	tabb9 = new XrtTabButton( tabm->getWidget(), "tabb9", NULL, 0 );
	tabb9->setLabelString( XmStringCreateSimple("Tab M.") );
	tabb9->setMask( xrtTabM_mask );
	tabb9->setLabelPixmap( xrtTabM );
	tabb9->setLabelType( XRTGEAR_TYPE_STRING_PIXMAP );
	tabb9->setAlignment( XRTGEAR_ALIGN_BEGINNING );

	/* Creation of tabb7 */
	tabb7 = new XrtTabButton( tabm->getWidget(), "tabb7", NULL, 0 );
	tabb7->setLabelString( XmStringCreateSimple("Toggle B.") );
	tabb7->setMask( xrtToggleB_mask );
	tabb7->setLabelType( XRTGEAR_TYPE_STRING_PIXMAP );
	tabb7->setLabelPixmap( xrtToggleB );
	tabb7->setAlignment( XRTGEAR_ALIGN_BEGINNING );

	/* Creation of tabb8 */
	tabb8 = new XrtTabButton( tabm->getWidget(), "tabb8", NULL, 0 );
	tabb8->setLabelString( XmStringCreateSimple("Toolbar") );
	tabb8->setMask( xrtToolbar_mask );
	tabb8->setLabelType( XRTGEAR_TYPE_STRING_PIXMAP );
	tabb8->setAlignment( XRTGEAR_ALIGN_BEGINNING );
	tabb8->setLabelPixmap( xrtToolbar );


	/* Creation of XrtAligner_page */
	XrtAligner_page = new XrtAligner( tabm->getWidget(), "XrtAligner_page", NULL, 0 );
	XrtAligner_page->setMarginHeight( 70 );
	XrtAligner_page->setMarginWidth( 70 );
	
	/* Creation of label1 */
	label1 = new XrtGLabel( XrtAligner_page->getWidget(), "label1", NULL, 0 );
	label1->setLabelString( XmStringCreateSimple("Package:") );

	/* Creation of combo1 */
	combo1 = new XrtGearCombo( XrtAligner_page->getWidget(), "combo1", NULL, 0 );
	combo1->setPickList( pickList_xrt );
	combo1->setWidth( 130 );

	/* Creation of label2 */
	label2 = new XrtGLabel( XrtAligner_page->getWidget(), "label2", NULL, 0 );
	label2->setLabelString( XmStringCreateSimple("Widget Name:") );

	/* Creation of textField1 */
	text1 = XtVaCreateManagedWidget( "text1",
			xmTextFieldWidgetClass,
			XrtAligner_page->getWidget(),
			XmNwidth, 100,
			XmNvalue, "XrtAligner",
			NULL );

	/* Creation of label3 */
	label3 = new XrtGLabel( XrtAligner_page->getWidget(), "label3", NULL, 0 );
	label3->setLabelString( XmStringCreateSimple("Superclass:") );

	/* Creation of textField1 */
	text2 = XtVaCreateManagedWidget( "text2",
			xmTextFieldWidgetClass,
			XrtAligner_page->getWidget(),
			XmNwidth, 100,
			XmNvalue, "XrtManager",
			NULL );

	/* Creation of label4 */
	label4 = new XrtGLabel( XrtAligner_page->getWidget(), "label4", NULL, 0 );
	label4->setLabelString( XmStringCreateSimple("LabelPixmap:") );

	/* Creation of label5 */
	label5 = new XrtGLabel( XrtAligner_page->getWidget(), "label5", NULL, 0 );
	label5->setLabelType( XRTGEAR_TYPE_PIXMAP );
	label5->setMask( xrtAligner_mask );
	label5->setLabelPixmap( xrtAligner );

	/* Creation of label6 */
	label6 = new XrtGLabel( XrtAligner_page->getWidget(), "label6", NULL, 0 );
	label6->setLabelString( XmStringCreateSimple("Comments:") );
	label6->setAlignment( XRTGEAR_ALIGN_BEGINNING );
	
	/* Creation of scrolledWindow */
	scrolledWindow = XtVaCreateManagedWidget( "scrolledWindow",
						xmScrolledWindowWidgetClass,
						XrtAligner_page->getWidget(),
						NULL);

	/* Creation of scrolledText1 */
	scrolledText1 = XtVaCreateManagedWidget( "scrolledText1",
			xmTextWidgetClass,
			scrolledWindow,
			XmNcolumns, 30,
			XmNrows, 5,
			XmNeditMode, XmMULTI_LINE_EDIT ,
			NULL );

	/* Creation of XrtGearCombo_page */
	XrtGearCombo_page = new XrtToolbar( tabm->getWidget(), "XrtGearCombo_page", NULL, 0 );
	XrtGearCombo_page->setOrientation( XmVERTICAL );
	XrtGearCombo_page->setMarginHeight( 30 );
	XrtGearCombo_page->setMarginWidth( 30 );

	/* Creation of label7 */
	label7 = new XrtGLabel( XrtGearCombo_page->getWidget(), "label7", NULL, 0 );
	label7->setLabelString( XmStringCreateSimple("XRT/gear Enhanced Combo Box") );
	label7->setLabelPixmap( xrtGearCombo );
	label7->setMask( xrtGearCombo_mask );
	label7->setBorderType( XRTGEAR_BORDER_SHADOW );
	label7->setLabelType( XRTGEAR_TYPE_STRING_PIXMAP );

	/* Creation of aligner4 */
	aligner4 = new XrtAligner( XrtGearCombo_page->getWidget(), "aligner4", NULL, 0 );
	aligner4->setMarginHeight( 20 );

	/* Creation of label8 */
	label8 = new XrtGLabel( aligner4->getWidget(), "label8", NULL, 0 );
	label8->setLabelString( XmStringCreateSimple("Single Search Combo:") );

	/* Creation of combo2 */
	combo2 = new XrtGearCombo( aligner4->getWidget(), "combo2", NULL, 0 );
	combo2->setPickList( pickList_zodiac );

	/* Creation of label19 */
	label19 = new XrtGLabel( aligner4->getWidget(), "label19", NULL, 0 );
	label19->setLabelString( XmStringCreateSimple("Multi Search Combo:") );

	/* Creation of combo3 */
	combo3 = new XrtGearCombo( aligner4->getWidget(), "combo3", NULL, 0 );
	combo3->setPickList( pickList_zodiac );
	combo3->setSearchPolicy( XRTGEAR_SEARCH_MULTICHAR );

	/* Creation of label9 */
	label9 = new XrtGLabel( aligner4->getWidget(), "label9", NULL, 0 );
	label9->setLabelString( XmStringCreateSimple("Windows 3.1 Style:") );

	/* Creation of combo4 */
	combo4 = new XrtGearCombo( aligner4->getWidget(), "combo4", NULL, 0 );
	combo4->setArrowType( XRTGEAR_ARROW_WITH_UNDERBAR );
	combo4->setPickList( pickList_zodiac );
	combo4->setAlignment(  XRTGEAR_MENU_ALIGN_BOTH );

	/* Creation of XrtGLabel_page */
	XrtGLabel_page = new XrtToolbar( tabm->getWidget(), "XrtGLabel_page", NULL, 0 );
	XrtGLabel_page->setOrientation( XmVERTICAL );
	XrtGLabel_page->setMarginHeight( 30 );
	XrtGLabel_page->setMarginWidth( 30 );

	/* Creation of label10 */
	label10 = new XrtGLabel( XrtGLabel_page->getWidget(), "label10", NULL, 0);
	label10->setLabelString( XmStringCreateSimple("The Leader in GUI Components") );
	label10->setLabelPixmap( kl );
	label10->setLabelType( XRTGEAR_TYPE_STRING_PIXMAP );
	label10->setMask( kl_mask );
	label10->setStringLayout( XRTGEAR_STRING_BOTTOM );
	label10->setBorderType( XRTGEAR_BORDER_SHADOW );
	label10->setShadowThickness( 10 );
	label10->setWidth( 264 );
	
//  constraint resource cannot be set in C++ way, std Motif call is used instead	
//	label10->setBottomSpace( 20 );
	XtVaSetValues(label10->getWidget(),
				  XmNxrtGearBottomSpace, 20,
				  NULL);
	label10->setFontList(MtCvtFontStringToFontList(label10->getWidget(),
	    "-*-helvetica-bold-r-normal--14-100-100-100-p-82-iso8859-1",
		XmFONT_IS_FONT));

	/* Creation of label11 */
	label11 = new XrtGLabel( XrtGLabel_page->getWidget(), "label11", NULL, 0 );
	label11->setLabelString( XmStringCreateSimple("Happy Face") );
	label11->setLabelPixmap( smile32 );
	label11->setLabelType( XRTGEAR_TYPE_STRING_PIXMAP );
	label11->setMask( smile32_mask );
	label11->setShadowThickness( 2 );
	label11->setStringLayout(  XRTGEAR_STRING_LEFT );
	label11->setBorderType(  XRTGEAR_BORDER_ETCHED_OUT );
	label11->setMarginHeight( 10 );
	label11->setMarginWidth( 10 );
	
//  constraint resource cannot be set in C++ way, std Motif call is used instead	
//	label11->setBottomSpace( 10 );
	XtVaSetValues(label11->getWidget(),
				  XmNxrtGearBottomSpace, 10,
				  NULL);
	
	/* Creation of label13 */
	label13 = new XrtGLabel( XrtGLabel_page->getWidget(), "label13", NULL, 0 );
	label13->setLabelString( XmStringCreateSimple("XRT/gear Label") );
	label13->setLabelPixmap( xrtGLabel );
	label13->setLabelType( XRTGEAR_TYPE_STRING_PIXMAP );
	label13->setMask( xrtGLabel_mask );
	label13->setBorderType( XRTGEAR_BORDER_BEVEL );
	label13->setLayoutSpacing( 4 );
	label13->setPixmapRotation( XRTGEAR_ROTATE_90 );
	label13->setMarginWidth( 5 );
	label13->setMarginHeight( 5 );
	label13->setHeight( 68 );
	label13->setFontList( MtCvtFontStringToFontList(label13->getWidget(),
		"-*-courier-bold-r-normal--14-100-100-100-m-90-iso8859-1",
		XmFONT_IS_FONT));

//  constraint resource cannot be set in C++ way, std Motif call is used instead	
//	label13->setBottomSpace( 20 );
	XtVaSetValues(label13->getWidget(),
				  XmNxrtGearBottomSpace, 20,
				  NULL);
	

	/* Creation of label12 */
	label12 = new XrtGLabel( XrtGLabel_page->getWidget(), "label12", NULL, 0 );
	label12->setLabelString( XmStringCreateSimple("This is my car") );
	label12->setLabelPixmap( racecar );
	label12->setLabelType( XRTGEAR_TYPE_STRING_PIXMAP );
	label12->setMask( racecar_mask );
	label12->setBorderType( XRTGEAR_BORDER_IN );
	label12->setStringLayout( XRTGEAR_STRING_BOTTOM );
	label12->setShadowThickness( 10 );
	label12->setWidth( 193 );
	label12->setFontList(MtCvtFontStringToFontList(label12->getWidget(),
		"-*-new century schoolbook-medium-i-normal--14-100-100-100-p-81-iso8859-1",
		XmFONT_IS_FONT));

	/* Creation of XrtOutliner_page */
	XrtOutliner_page = new XrtOutliner( tabm->getWidget(), "XrtOutliner_page", NULL, 0 );
	XrtOutliner_page->setColumnLabelsShow( True );
	XrtOutliner_page->setBorderType( XRTGEAR_BORDER_BEVEL );
	XrtOutliner_page->setHeightResizePolicy( XRTGEAR_WIDGET_RESIZE_FIXED );
	XrtOutliner_page->setWidthResizePolicy( XRTGEAR_WIDGET_RESIZE_FIXED );
	XrtGearNodeCreateTreeFromBuffer( XrtOutliner_page->getWidget(), treeData, False,
									 XRTGEAR_FOLDERSTATE_OPEN_ALL, NULL, ",", NULL, NULL);

	/* Creation of column1 */
	column1 = new XrtColumn( XrtOutliner_page->getWidget(), "column1", NULL, 0 );
	column1->setLabelAlignment( XRTGEAR_ALIGN_BEGINNING );
	column1->setWidthPreferredCount( 25 );
	column1->setWidthSizingPolicy( XRTGEAR_SIZE_CHAR );
	column1->setLabel( XrtGearStringCreateCharString("Item"));

	/* Creation of column2 */
	column2 = new XrtColumn( XrtOutliner_page->getWidget(), "column2", NULL, 0 );
	column2->setLabel( XrtGearStringCreateCharString("Quantity") );
	column2->setNodeAlignment( XRTGEAR_ALIGN_CENTER );
	column2->setWidthSizingPolicy( XRTGEAR_SIZE_LABEL_VARIABLE );

	/* Creation of column3 */
	column3 = new XrtColumn( XrtOutliner_page->getWidget(), "column3", NULL, 0 );
	column3->setLabel( XrtGearStringCreateCharString("Cost (US$)") );
	column3->setNodeAlignment( XRTGEAR_ALIGN_END );
	column3->setWidthPreferredCount( 75 );
	column3->setWidthSizingPolicy( XRTGEAR_SIZE_PIXEL );

	/* Creation of column4 */
	column4 = new XrtColumn( XrtOutliner_page->getWidget(), "column4", NULL, 0 );
	column4->setLabelAlignment( XRTGEAR_ALIGN_BEGINNING );
	column4->setLabel( XrtGearStringCreateCharString("Part Number") );

	/* Creation of XrtProgress_page */
	XrtProgress_page = new XrtToolbar( tabm->getWidget(), "XrtProgress_page", NULL, 0 );
	XrtProgress_page->setOrientation( XmVERTICAL);
	XrtProgress_page->setMarginHeight( 30 );
	XrtProgress_page->setMarginWidth( 30 );

	/* Creation of label14 */
	label14 = new XrtGLabel( XrtProgress_page->getWidget(), "label14", NULL, 0 );
	label14->setLabelString( XmStringCreateSimple("XRT/gear Progress Widget") );
	label14->setLabelPixmap( xrtProgress );
	label14->setMask( xrtProgress_mask );
	label14->setBorderType( XRTGEAR_BORDER_SHADOW );
	label14->setLabelType( XRTGEAR_TYPE_STRING_PIXMAP );

//  constraint resource cannot be set in C++ way, std Motif call is used instead	
//	label14->setBottomSpace( 20 );
	XtVaSetValues(label14->getWidget(),
				  XmNxrtGearBottomSpace, 20,
				  NULL);
	
	/* Creation of toolbar1 */
	toolbar1 = new XrtToolbar( XrtProgress_page->getWidget(), "toolbar1", NULL, 0 );

	/* Creation of frame1 */
	frame1 = XtVaCreateManagedWidget( "frame1",
									  xmFrameWidgetClass,
									  XrtProgress_page->getWidget(),
									  XmNshadowThickness, 5,
									  NULL );

	/* Creation of progress */
	progress = new XrtProgress( frame1, "progress", NULL, 0 );
	//	progress->setWidth( 240 );
	//	progress->setHeight( 24 );
	progress->setProgressType( XRTGEAR_PROGRESS_BAR );

	/* Creation of start */
	start = new XrtPushButton( toolbar1->getWidget(), "start", NULL, 0 );
	start->setLabelType( XRTGEAR_TYPE_STRING_PIXMAP );
	start->setLabelString( XmStringCreateSimple("Start") );
	start->setLabelPixmap( green16 );
	start->setMask( green16_mask );
	start->addCallback(XmNactivateCallback,
					   (XtCallbackProc) startCB,
					   (XtPointer) progress->getWidget());

	/* Creation of stop */
	stop = new XrtPushButton( toolbar1->getWidget(), "stop", NULL, 0 );
	stop->setLabelType( XRTGEAR_TYPE_STRING_PIXMAP );
	stop->setLabelString( XmStringCreateSimple("Stop") );
	stop->setLabelPixmap( checks16 );
	stop->setMask( checks16_mask );
	stop->addCallback(XmNactivateCallback,
					   (XtCallbackProc) stopCB,
					   (XtPointer) progress->getWidget());


	/* Creation of reset */
	reset = new XrtPushButton( toolbar1->getWidget(), "reset", NULL, 0 );
	reset->setLabelType( XRTGEAR_TYPE_STRING_PIXMAP );
	reset->setLabelString( XmStringCreateSimple("Reset") );
	reset->setLabelPixmap( reload16 );
	reset->setMask( reload16_mask );
	reset->addCallback(XmNactivateCallback,
					   (XtCallbackProc) resetCB,
					   (XtPointer) progress->getWidget());

	/* Creation of XrtPushB_page */
	XrtPushB_page = new XrtPushButton( tabm->getWidget(), "XrtPushB_page", NULL, 0 );
	XrtPushB_page->setLabelString( XmStringCreateSimple("Smile !") );
	XrtPushB_page->setLabelPixmap( smile32 );
	XrtPushB_page->setLabelType( XRTGEAR_TYPE_STRING_PIXMAP );
	XrtPushB_page->setMask( smile32_mask );
	XrtPushB_page->setLayoutSpacing( 20 );
	XrtPushB_page->setFontList(MtCvtFontStringToFontList(XrtPushB_page->getWidget(),
		"-*-helvetica-medium-r-normal--18-180-75-75-p-98-iso8859-1",
		XmFONT_IS_FONT));
	XrtPushB_page->setArmMask( sad32_mask );
	XrtPushB_page->setArmPixmap( sad32 );
	XrtPushB_page->setShadowThickness( 5 );
	XrtPushB_page->setStringLayout( XRTGEAR_STRING_BOTTOM );

	/* Creation of XrtTabM_page */
	XrtTabM_page = new XrtTabManager( tabm->getWidget(), "XrtTabM_page", NULL, 0 );
	XrtTabM_page->setTabSide( XRTGEAR_SIDE_BOTTOM );
	XrtTabM_page->setTabStretch( True);

	/* Creation of red */
	red = new XrtTabButton( XrtTabM_page->getWidget(), "red", NULL, 0 );
	red->setBackground( MtCvtStringToPixel(red->getWidget(),"red"));
	red->setLabelString( XmStringCreateSimple("Red") );
	red->setStyle( XRTGEAR_STYLE_CHAMFERED );

	/* Creation of green */
	green = new XrtTabButton( XrtTabM_page->getWidget(), "green", NULL, 0 );
	green->setBackground( MtCvtStringToPixel(green->getWidget(),"green"));
	green->setLabelString( XmStringCreateSimple("Green") );
	green->setStyle( XRTGEAR_STYLE_CHAMFERED );

	/* Creation of blue */
	blue = new XrtTabButton( XrtTabM_page->getWidget(), "blue", NULL, 0 );
	blue->setBackground( MtCvtStringToPixel(blue->getWidget(),"blue"));
	blue->setLabelString( XmStringCreateSimple("Blue") );
	blue->setStyle( XRTGEAR_STYLE_CHAMFERED );

	/* Creation of red_label */
	red_label = new XrtGLabel( XrtTabM_page->getWidget(), "red_label", NULL, 0 );
	red_label->setBackground( MtCvtStringToPixel(red_label->getWidget(), "red"));
	red_label->setLabelString( XmStringCreateSimple("") );

	/* Creation of green_label */
	green_label = new XrtGLabel( XrtTabM_page->getWidget(), "green_label", NULL, 0 );
	green_label->setLabelString( XmStringCreateSimple("") );
	green_label->setBackground( MtCvtStringToPixel(green_label->getWidget(), "green"));

	/* Creation of blue_label */
	blue_label = new XrtGLabel( XrtTabM_page->getWidget(), "blue_label", NULL, 0 );
	blue_label->setLabelString( XmStringCreateSimple("") );
	blue_label->setBackground( MtCvtStringToPixel(blue_label->getWidget(), "blue" ));

	/* Creation of XrtToggleB_page */
	XrtToggleB_page = new XrtToolbar( tabm->getWidget(), "XrtToggleB_page", NULL, 0 );
	XrtToggleB_page->setOrientation( XmVERTICAL);
	XrtToggleB_page->setMarginHeight( 30 );
	XrtToggleB_page->setMarginWidth( 30 );

	/* Creation of label15 */
	label15 = new XrtGLabel( XrtToggleB_page->getWidget(), "label15", NULL, 0 );
	label15->setLabelString( XmStringCreateSimple("XRT/gear Enhanced Toggle Button") );
	label15->setLabelPixmap( xrtToggleB );
	label15->setMask( xrtToggleB_mask );
	label15->setBorderType( XRTGEAR_BORDER_SHADOW );
	label15->setLabelType( XRTGEAR_TYPE_STRING_PIXMAP );

	/* Creation of aligner5 */
	aligner5 = new XrtAligner( XrtToggleB_page->getWidget(), "aligner5", NULL, 0 );
	aligner5->setMarginHeight( 20 );
	aligner5->setColumnSpacing( 20 );

	/* Creation of label16 */
	label16 = new XrtGLabel( aligner5->getWidget(), "label16", NULL, 0 );
	label16->setLabelString( XmStringCreateSimple("Select/Unselect Color:") );

	/* Creation of toggle1 */
	toggle1 = new XrtToggleButton( aligner5->getWidget(), "toggle1", NULL, 0 );
	toggle1->setLabelString( XmStringCreateSimple("Indicator") );
	toggle1->setSelectColor( MtCvtStringToPixel(toggle1->getWidget(),"red"));
	toggle1->setUnselectColor( MtCvtStringToPixel(toggle1->getWidget(),"green"));
	toggle1->setShadowThickness( 2 );

	/* Creation of label17 */
	label17 = new XrtGLabel( aligner5->getWidget(), "label17", NULL, 0 );
	label17->setLabelString( XmStringCreateSimple("Check Box:") );

	/* Creation of toggle2 */
	toggle2 = new XrtToggleButton( aligner5->getWidget(), "toggle2", NULL, 0 );
	toggle2->setLabelString( XmStringCreateSimple("Accepted") );
	toggle2->setShadowThickness( 2 );
	toggle2->setIndicator( XRTGEAR_INDICATOR_CHECK );

	/* Creation of label18 */
	label18 = new XrtGLabel( aligner5->getWidget(), "label18", NULL, 0 );
	label18->setLabelString( XmStringCreateSimple("Multiple States:") );

	/* Creation of toggle3 */
	toggle3 = new XrtToggleButton( aligner5->getWidget(), "toggle3", NULL, 0 );
	toggle3->setLabelString( XmStringCreateSimple("Rotation") );
	toggle3->setIndicator( XRTGEAR_INDICATOR_PIXMAP );
	toggle3->setShadowThickness( 2 );
	toggle3->setNumStates( 4 );
	setIndicatorList( toggle3 );


	/* Creation of XrtToolbar_page */
	XrtToolbar_page = XtVaCreateManagedWidget( "XrtToolbar_page",
			xmBulletinBoardWidgetClass,
			tabm->getWidget(),
			XmNresizePolicy, XmRESIZE_NONE,
			XmNwidth, 400,
			XmNheight, 400,
			NULL );

	/* Creation of toolbar3 */
	toolbar3 = new XrtToolbar( XrtToolbar_page, "toolbar3", NULL, 0 );
	toolbar3->setX( 120 );
	toolbar3->setY( 150 );
	toolbar3->setOrientation( XmVERTICAL );
	toolbar3->setBorderColor( MtCvtStringToPixel(toolbar3->getWidget(),"white"));
	toolbar3->setBorderWidth( 2 );

	/* Creation of pushb1 */
	pushb1 = new XrtPushButton( toolbar3->getWidget(), "pushb1", NULL, 0 );
	pushb1->setLabelPixmap( xrtAligner );
	pushb1->setLabelType( XRTGEAR_TYPE_PIXMAP );
	pushb1->setMask( xrtAligner_mask );

	/* Creation of pushb2 */
	pushb2 = new XrtPushButton( toolbar3->getWidget(), "pushb2", NULL, 0 );
	pushb2->setLabelPixmap( xrtTabM );
	pushb2->setLabelType( XRTGEAR_TYPE_PIXMAP );
	pushb2->setMask( xrtTabM_mask );

	/* Creation of pushb3 */
	pushb3 = new XrtPushButton( toolbar3->getWidget(), "pushb3", NULL, 0 );
	pushb3->setLabelPixmap( xrtToolbar );
	pushb3->setLabelType( XRTGEAR_TYPE_PIXMAP );
	pushb3->setMask( xrtToolbar_mask );

	/* Creation of toolbar4 */
	toolbar4 = new XrtToolbar( XrtToolbar_page, "toolbar4", NULL, 0 );
	toolbar4->setX( 280 );
	toolbar4->setY( 130 );
	toolbar4->setOrientation( XmVERTICAL );
	toolbar4->setBorderWidth( 3 );

	/* Creation of pushb6 */
	pushb6 = new XrtPushButton( toolbar4->getWidget(), "pushb6", NULL, 0 );
	pushb6->setLabelPixmap( xrtOutliner );
	pushb6->setLabelType( XRTGEAR_TYPE_PIXMAP );
	pushb6->setMask( xrtOutliner_mask );

	/* Creation of pushb4 */
	pushb4 = new XrtPushButton( toolbar4->getWidget(), "pushb4", NULL, 0 );
	pushb4->setLabelPixmap( xrtColumn );
	pushb4->setLabelType( XRTGEAR_TYPE_PIXMAP );
	pushb4->setMask( xrtColumn_mask );

	/* Creation of pushb5 */
	pushb5 = new XrtPushButton( toolbar4->getWidget(), "pushb5", NULL, 0 );
	pushb5->setLabelPixmap( xrtNodeStyle );
	pushb5->setLabelType( XRTGEAR_TYPE_PIXMAP );
	pushb5->setMask( xrtNodeStyle_mask );

	/* Creation of frame2 */
	frame2 = XtVaCreateManagedWidget( "frame2",
			xmFrameWidgetClass,
			XrtToolbar_page,
			XmNx, 80,
			XmNy, 40,
			XmNshadowThickness, 5,
			NULL );

	/* Creation of toolbar5 */
	toolbar5 = new XrtToolbar( frame2, "toolbar5", NULL, 0 );

	/* Creation of pushb7 */
	pushb7 = new XrtPushButton( toolbar5->getWidget(), "pushb7", NULL, 0 );
	pushb7->setLabelPixmap( xrtGLabel );
	pushb7->setLabelType( XRTGEAR_TYPE_PIXMAP );
	pushb7->setMask( xrtGLabel_mask );

	/* Creation of pushb8 */
	pushb8 = new XrtPushButton( toolbar5->getWidget(), "pushb8", NULL, 0 );
	pushb8->setLabelPixmap( xrtTabB );
	pushb8->setLabelType( XRTGEAR_TYPE_PIXMAP );
	pushb8->setMask( xrtTabB_mask );

	/* Creation of pushb9 */
	pushb9 = new XrtPushButton( toolbar5->getWidget(), "pushb9", NULL, 0 );
	pushb9->setLabelPixmap( xrtPushB );
	pushb9->setLabelType( XRTGEAR_TYPE_PIXMAP );
	pushb9->setMask( xrtPushB_mask );

	/* Creation of pushb10 */
	pushb10 = new XrtPushButton( toolbar5->getWidget(), "pushb10", NULL, 0 );
	pushb10->setLabelPixmap( xrtGearCombo );
	pushb10->setLabelType( XRTGEAR_TYPE_PIXMAP );
	pushb10->setMask( xrtGearCombo_mask );

	/* Creation of pushb11 */
	pushb11 = new XrtPushButton( toolbar5->getWidget(), "pushb11", NULL, 0 );
	pushb11->setLabelPixmap( xrtProgress );
	pushb11->setLabelType( XRTGEAR_TYPE_PIXMAP );
	pushb11->setMask( xrtProgress_mask );

	/* Creation of pushb12 */
	pushb12 = new XrtPushButton( toolbar5->getWidget(), "pushb12", NULL, 0 );
	pushb12->setLabelPixmap( xrtToggleB );
	pushb12->setLabelType( XRTGEAR_TYPE_PIXMAP );
	pushb12->setMask( xrtToggleB_mask );

	tabb1			-> manageChild();
	tabb2			-> manageChild();
	tabb3			-> manageChild();
	tabb4			-> manageChild();
	tabb5			-> manageChild();
	tabb6			-> manageChild();
	tabb9			-> manageChild();
	tabb7			-> manageChild();
	tabb8			-> manageChild();
	label1			-> manageChild();
	combo1			-> manageChild();
	label2			-> manageChild();
	label3			-> manageChild();
	label4			-> manageChild();
	label5			-> manageChild();
	label6			-> manageChild();
	label7			-> manageChild();
	label8			-> manageChild();
	combo2			-> manageChild();
	label9			-> manageChild();
	combo3			-> manageChild();
	label19			-> manageChild();
	combo4			-> manageChild();
	label10			-> manageChild();
	label11			-> manageChild();
	label13			-> manageChild();
	label12			-> manageChild();
	label14			-> manageChild();
	start			-> manageChild();
	stop			-> manageChild();
	reset			-> manageChild();
	progress		-> manageChild();
	red				-> manageChild();
	green			-> manageChild();
	blue			-> manageChild();
	red_label		-> manageChild();
	green_label		-> manageChild();
	blue_label		-> manageChild();
	label15			-> manageChild();
	label16			-> manageChild();
	toggle1			-> manageChild();
	label17			-> manageChild();
	toggle2			-> manageChild();
	label18			-> manageChild();
	toggle3			-> manageChild();
	pushb1			-> manageChild();
	pushb2			-> manageChild();
	pushb3			-> manageChild();
	pushb6			-> manageChild();
	pushb4			-> manageChild();
	pushb5			-> manageChild();
	pushb7			-> manageChild();
	pushb8			-> manageChild();
	pushb9			-> manageChild();
	pushb10			-> manageChild();
	pushb11			-> manageChild();
	pushb12			-> manageChild();
	aligner4			-> manageChild();
	aligner5			-> manageChild();
	toolbar1			-> manageChild();
	toolbar3			-> manageChild();
	toolbar4			-> manageChild();
	toolbar5			-> manageChild();
	XrtAligner_page		-> manageChild();
	XrtGearCombo_page	-> manageChild();
	XrtGLabel_page		-> manageChild();
	XrtOutliner_page	-> manageChild();
	XrtPushB_page		-> manageChild();
	XrtProgress_page	-> manageChild();
	XrtTabM_page		-> manageChild();
	XrtToggleB_page		-> manageChild();
	tabm				-> manageChild();

    XtRealizeWidget(toplevel);
    XtMainLoop();

	/* Some (namely QNX) C++ compilers require this */
	return(0);
}



