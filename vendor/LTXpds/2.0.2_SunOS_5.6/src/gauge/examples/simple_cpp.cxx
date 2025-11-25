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

#ifdef NDEBUG
static char	sccsid[] = "@(#)simple_cpp.cxx	1.11 00/03/22 KL Group Inc.";
#endif

#define _SIMPLE_C

#ifdef __VMS
#include <starlet.h>
#include <lib$routines.h>
#include <ssdef.h>
#include <lnmdef.h>
#include <descrip.h>
#endif
#include <math.h>
#include <stdlib.h>
#include <ctype.h>
#include <Xm/XmP.h>
#include <Xm/Form.h>
#include <Xm/RowColumn.h>
#include <Xm/Text.h>
#include <Xm/PushB.h>
#include <Xm/ToggleB.h>

#include <Xm/XrtGauge.hxx>

#include "motif_tools.h"
#include "mtgauge.h"

#define XMSTRING(s)	XmStringCreateSimple(s)

static String fallback_resources[] = {
	"*.fontList: -*-helvetica-bold-r-normal-*-14-140-75-75-*-*-*-*",
    "*.imageicon.xrtGaOnImage:  $XRTHOME/src/icons/smile32.xpm",
    "*.imageicon.xrtGaOffImage: $XRTHOME/src/icons/sad32.xpm",
    "*.counterwidget.fontList: -*-times-medium-r-normal--24-140-*-*-*-*-*-*",
    NULL
};


Widget toplevel;
static Widget lgauge_window, cgauge_window, ldial_window, cdial_window;
static Widget lednum_window, ledicon_window, counter_window, percent_window;

XtAppContext app_context;
static XtIntervalId counterId = 0;

XrtGaLinearScale    *percentlscale;
XrtGaCircularScale  *percentcscale;


static void
#ifndef _NO_PROTO
toggleCB(Widget w, XtPointer client_data, XmToggleButtonCallbackStruct *cbs)
#else
toggleCB(w, client_data, cbs)
Widget w;
XtPointer client_data;
XmToggleButtonCallbackStruct *cbs;
#endif
{
    XrtGaPercent *percent = (XrtGaPercent *) client_data;

    if (cbs->set) {
        if (strcmp(XtName(w), "cscale_toggle") == 0) {
            percent->setScale(percentcscale->getWidget());
        }
        else if (strcmp(XtName(w), "lscale_toggle") == 0) {
            percent->setScale(percentlscale->getWidget());
        }
    }
}

static void
#ifndef _NO_PROTO
countCB(XtPointer client_data, XtIntervalId* id)
#else
countCB(client_data, id)
XtPointer client_data;
XtIntervalId* id;
#endif
{
    XrtGaCounter *counter = (XrtGaCounter *) client_data;    
    static double cur_value = 0.0;

    cur_value += 0.01;
    counter->setValue(cur_value);

    counterId = XtAppAddTimeOut(app_context, 20, countCB, client_data);
}

static void
#ifndef _NO_PROTO
startCB(Widget w, XtPointer client_data, XtPointer call_data)
#else
startCB(w, client_data, call_data)
Widget w;
XtPointer call_data, client_data;
#endif
{
    counterId = XtAppAddTimeOut(app_context, 20, countCB, client_data);

}

static void
#ifndef _NO_PROTO
stopCB(Widget w, XtPointer client_data, XtPointer call_data)
#else
stopCB(w, client_data, call_data)
Widget w;
XtPointer call_data, client_data;
#endif
{
    XrtGaCounter *counter = (XrtGaCounter *) client_data;

     XtRemoveTimeOut(counterId);
}


static void
#ifndef _NO_PROTO
plusCB(Widget w, XtPointer client_data, XtPointer call_data)
#else
plusCB(w, client_data, call_data)
Widget w;
XtPointer call_data, client_data;
#endif
{
    XrtGaLEDNumerical *lednum = (XrtGaLEDNumerical *) client_data;
    double cur_value;

    lednum->getValue(&cur_value);

    cur_value = cur_value + 100.25;

    if (cur_value > 10000) {
        cur_value = 10000;
    }

    lednum->setValue(cur_value);
}

static void
#ifndef _NO_PROTO
minusCB(Widget w, XtPointer client_data, XtPointer call_data)
#else
minusCB(w, client_data, call_data)
Widget w;
XtPointer call_data, client_data;
#endif
{
    XrtGaLEDNumerical *lednum = (XrtGaLEDNumerical *) client_data;
    double cur_value;

    lednum->getValue(&cur_value);

    cur_value = cur_value - 100.25;

    if (cur_value < -10000) {
        cur_value = -10000;
    }

    lednum->setValue(cur_value);
}


static void
#ifndef _NO_PROTO
selectCB(Widget w, XtPointer client_data, XtPointer call_data)
#else
selectCB(w, client_data, call_data)
Widget w;
XtPointer call_data, client_data;
#endif
{
	static Widget current_gauge = NULL;
    String name = (String) client_data;

	if (current_gauge)

		XtUnmanageChild(current_gauge);
	    current_gauge = XtNameToWidget(toplevel, name);
    
    if (current_gauge) {
        XtManageChild(current_gauge);
    }
    else {
        printf("Current page is NULL\n");
    }
}

static void
#ifndef _NO_PROTO
CreatePercentItem(Widget parent, double item_value, String color)
#else
CreatePercentItem(parent, item_value, color)
    Widget parent;
    double item_value;
    String color;
#endif
{
    XrtGaItem   *percentitem;
    XrtGaText   *percenttext;

    percentitem = new XrtGaItem(parent, "percentitem", NULL, 0);
    percentitem->setValue(item_value);
    percentitem->setLabelExtent(0.5);       
    percentitem->setBackground(MtCvtStringToPixel(percentitem->getWidget(),color));

    percenttext = new XrtGaText(parent, "percenttext", NULL, 0);
    percenttext->setString("%g");
    percenttext->setBorder(XRTGA_BORDER_NONE);
    percenttext->setAlignment(XRTGA_ALIGNMENT_CENTER);
    percenttext->setValueObject(percentitem->getWidget());
    percenttext->setAllowWidgetPositioning(True);
    percenttext->setForeground(MtCvtStringToPixel(percenttext->getWidget(),"black"));
}



static XrtGaLinearScale *
#ifndef _NO_PROTO
CreateLGScale(Widget parent, Dimension width, Dimension height, 
              Position xpos, Position ypos, XrtGaDirection direction, double maxval)
#else
CreateLGScale(parent, width, height, xpos, ypos, direction, maxval)
    Widget parent;
    Dimension width, height;
    Position xpos, ypos;
    XrtGaDirection direction;
    double maxval;
#endif
{
    XrtGaLinearScale    *lgscale;

    lgscale = new XrtGaLinearScale(parent, "lgscale", NULL, 0);
    lgscale->setWidth(width);
    lgscale->setHeight(height);
    lgscale->setX(xpos);
    lgscale->setY(ypos);
    lgscale->setOrientation(XmVERTICAL);
    lgscale->setDirection(direction);
    lgscale->setMax(maxval);

    return (lgscale);
}

static void
#ifndef _NO_PROTO
CreateLGRange(Widget parent, Widget scale, String color)
#else
CreateLGRange(parent, scale, color)
    Widget parent;
    Widget  scale;
    String  color;
#endif
{
    XrtGaRange    *lgrange;

    lgrange = new XrtGaRange(parent, "lgrange", NULL, 0);
    lgrange->setScale(scale);
    lgrange->setBackground(MtCvtStringToPixel(lgrange->getWidget(), color));
    lgrange->setInnerExtent(0.0);
    lgrange->setOuterExtent(1.0);

}

static void
#ifndef _NO_PROTO
CreateLGIndicator(Widget parent, Widget scale, double inner, double outer, 
                  XrtGaIndicatorType ind_type)
#else
CreateLGIndicator(parent, scale, inner, outer, ind_type)
    Widget  parent;
    Widget  scale;
    double  inner, outer;
    XrtGaIndicatorType ind_type;
#endif
{
    XrtGaIndicator    *lgindicator;

    lgindicator = new XrtGaIndicator(parent, "lgindicator", NULL, 0);
    lgindicator->setLinearScale(scale);
    lgindicator->setIndicatorType(ind_type);
    lgindicator->setInteractionType(XRTGA_INTERACTION_TYPE_SNAP_TO_MOUSE);
    lgindicator->setInnerExtent(inner);
    lgindicator->setOuterExtent(outer);
    lgindicator->setWidth(7);
    lgindicator->setValue(0.0);
    lgindicator->setBackground(MtCvtStringToPixel(lgindicator->getWidget(),"green"));

}

static void
#ifndef _NO_PROTO
CreateLGTicks(Widget parent, Widget scale, 
              double labelext, double inner, double outer1, double outer2,
              double stopval, double incr1, double incr2)
#else
CreateLGTicks(parent, scale, labelext, inner, outer1, outer2, stopval, incr1, incr2)
    Widget  parent;
    Widget  scale;
    double  labelext, inner, outer1, outer2;
    double  stopval, incr1, incr2;
#endif
{
    XrtGaTick    *lgtick1, *lgtick2;

    lgtick1 = new XrtGaTick(parent, "lgtick1", NULL, 0);
    lgtick1->setScale(scale);
    lgtick1->setWidth(2);
    lgtick1->setAutomatic(False);
    lgtick1->setStartValue(0.0);
    lgtick1->setStopValue(stopval);
    lgtick1->setIncrementValue(incr1);
    lgtick1->setInnerExtent(inner);
    lgtick1->setOuterExtent(outer1);
    lgtick1->setBackground(MtCvtStringToPixel(lgtick1->getWidget(),"navyblue"));

    lgtick2 = new XrtGaTick(parent, "lgtick2", NULL, 0);
    lgtick2->setScale(scale);
    lgtick2->setWidth(2);
    lgtick2->setDrawLabels(True);
    lgtick2->setAutomatic(False);
    lgtick2->setPrecision(0);
    lgtick2->setStartValue(0.0);
    lgtick2->setStopValue(stopval);
    lgtick2->setIncrementValue(incr2);
    lgtick2->setLabelExtent(labelext);
    lgtick2->setInnerExtent(inner);
    lgtick2->setOuterExtent(outer2);
    lgtick2->setBackground(MtCvtStringToPixel(lgtick2->getWidget(),"red"));

}

static Widget
#ifndef _NO_PROTO
CreateLGauge(Widget parent)
#else
CreateLGauge(parent)
Widget parent;
#endif
{

	Widget lg_form;

    XrtGaLinearGauge    *lgwidget;
    XrtGaLinearScale    *lgscale1, *lgscale2, *lgscale3;
    
    int i;
    Arg args[10];

	lg_form = XtVaCreateWidget("LGaugeWindow",
			xmFormWidgetClass, 		    parent,
            XmNtopAttachment,           XmATTACH_FORM,
            XmNtopOffset,               25,
            XmNbottomAttachment,        XmATTACH_FORM,
            XmNrightAttachment,         XmATTACH_FORM,
            XmNleftAttachment,          XmATTACH_FORM,
			NULL);
    
    /* creating Linear Gauge */
    i = 0;
    XtSetArg(args[i], XmNwidth, 400); i++;
    XtSetArg(args[i], XmNheight, 300); i++;

    lgwidget = new XrtGaLinearGauge(lg_form, "lgwidget", args, i);
    lgwidget->setBackground(MtCvtStringToPixel(lgwidget->getWidget(),"wheat"));

    /* createing Linear Scale */
    lgscale1 = CreateLGScale(lgwidget->getWidget(), 
                             25, 250, 200, 25, XRTGA_DIRECTION_FORWARD, 100.0); 
    lgscale2 = CreateLGScale(lgwidget->getWidget(), 
                             10, 100, 180, 25, XRTGA_DIRECTION_BACKWARD, 10.0); 
    lgscale3 = CreateLGScale(lgwidget->getWidget(), 
                             10, 100, 180, 175, XRTGA_DIRECTION_BACKWARD, 10.0); 

    /* creating Range */
    CreateLGRange(lgwidget->getWidget(), lgscale1->getWidget(), "orange");
    CreateLGRange(lgwidget->getWidget(), lgscale2->getWidget(), "blue");
    CreateLGRange(lgwidget->getWidget(), lgscale3->getWidget(), "purple");

    /* create Indicator */
    CreateLGIndicator(lgwidget->getWidget(), lgscale1->getWidget(), 
                      1.0, 2.5, XRTGA_INDICATOR_TYPE_RECTANGLE);  
    CreateLGIndicator(lgwidget->getWidget(), lgscale2->getWidget(), 
                      -3.0, 0.0, XRTGA_INDICATOR_TYPE_TRIANGLE);
    CreateLGIndicator(lgwidget->getWidget(), lgscale3->getWidget(), 
                      -3.0, 0.0, XRTGA_INDICATOR_TYPE_CIRCLE);

    /* create Ticks */
    CreateLGTicks(lgwidget->getWidget(), lgscale1->getWidget(), 
                  3.0, 1.2, 2.0, 2.5, 100, 4.0, 20.0);
    CreateLGTicks(lgwidget->getWidget(), lgscale2->getWidget(), 
                  -3.5, -0.5, -1.5, -3.0, 10, 1.0, 5.0);
    CreateLGTicks(lgwidget->getWidget(), lgscale3->getWidget(), 
                  -3.5, -0.5, -1.5, -3.0, 10, 1.0, 5.0);

    lgwidget->manageChild();

	return (lg_form);

}


static Widget
#ifndef _NO_PROTO
CreateCGauge(Widget parent)
#else
CreateCGauge(parent)
Widget parent;
#endif
{
	
	Widget cg_form;

    XrtGaCircularGauge  *cgwidget;
    XrtGaFrame          *cgframe;
    XrtGaCircularScale  *cgscale;
    XrtGaRange          *cgrange;
    XrtGaCenter         *cgcenter;
    XrtGaNeedle         *cgneedle1, *cgneedle2, *cgneedle3;
    XrtGaTick           *cgtick1, *cgtick2;
    
    int i;
    Arg args[10];

	cg_form = XtVaCreateWidget("CGaugeWindow",
			xmFormWidgetClass, 		    parent,
            XmNtopAttachment,           XmATTACH_FORM,
            XmNtopOffset,               25,
            XmNbottomAttachment,        XmATTACH_FORM,
            XmNrightAttachment,         XmATTACH_FORM,
            XmNleftAttachment,          XmATTACH_FORM,
			NULL);

    /* creating Circular Gauge */
    i = 0;
    XtSetArg(args[i], XmNwidth, 400); i++;
    XtSetArg(args[i], XmNheight, 300); i++;

    cgwidget = new XrtGaCircularGauge(cg_form, "cgwidget", args, i);
    cgwidget->setBackground(MtCvtStringToPixel(cgwidget->getWidget(),"wheat"));

    /* create Frame */
    cgframe = new XrtGaFrame(cgwidget->getWidget(), "cgframe", NULL, 0);
    cgframe->setShape(XRTGA_SHAPE_RECTANGLE);
    cgframe->setBottomMargin(25);
    cgframe->setTopMargin(25);
    cgframe->setLeftMargin(25);
    cgframe->setRightMargin(25);
    cgframe->setBackground(MtCvtStringToPixel(cgframe->getWidget(),"lightgoldenrodyellow"));

    /* create Circular Scale */
    cgscale = new XrtGaCircularScale(cgwidget->getWidget(), "cgscale", NULL, 0);
    cgscale->setStartAngle(0.0);
    cgscale->setStopAngle(360.0);
    cgscale->setMax(360.0);
    cgscale->setRadiusSize(100);

    /* create Range */
    cgrange = new XrtGaRange(cgwidget->getWidget(), "cgrange", NULL, 0);
    cgrange->setScale(cgscale->getWidget());
    cgrange->setInnerExtent(0.9);
    cgrange->setOuterExtent(1.0);
    cgrange->setBackground(MtCvtStringToPixel(cgrange->getWidget(),"orange"));

    /* create Center */
    cgcenter = new XrtGaCenter(cgwidget->getWidget(), "cgcenter", NULL, 0);
    cgcenter->setCircularScale(cgscale->getWidget());
    cgcenter->setRadius(0.1);
    cgcenter->setBackground(MtCvtStringToPixel(cgcenter->getWidget(),"green"));

    /* create Needle */
    cgneedle1 = new XrtGaNeedle(cgwidget->getWidget(), "cgneedle1", NULL, 0);
    cgneedle1->setCircularScale(cgscale->getWidget());
    cgneedle1->setInteractionType(XRTGA_INTERACTION_TYPE_SNAP_TO_MOUSE);
    cgneedle1->setWidth(7);
    cgneedle1->setBackground(MtCvtStringToPixel(cgneedle1->getWidget(),"blue"));

    cgneedle2 = new XrtGaNeedle(cgwidget->getWidget(), "cgneedle2", NULL, 0);
    cgneedle2->setCircularScale(cgscale->getWidget());
    cgneedle2->setInteractionType(XRTGA_INTERACTION_TYPE_SNAP_TO_MOUSE);
    cgneedle2->setWidth(10);
    cgneedle2->setNeedleType(XRTGA_NEEDLE_TYPE_TRIANGLE);
    cgneedle2->setValue(100.0);
    cgneedle2->setBackground(MtCvtStringToPixel(cgneedle2->getWidget(),"HotPink"));

    cgneedle3 = new XrtGaNeedle(cgwidget->getWidget(), "cgneedle3", NULL, 0);
    cgneedle3->setCircularScale(cgscale->getWidget());
    cgneedle3->setInteractionType(XRTGA_INTERACTION_TYPE_SNAP_TO_MOUSE);
    cgneedle3->setWidth(10);
    cgneedle3->setLength(0.9);
    cgneedle3->setNeedleType(XRTGA_NEEDLE_TYPE_ARROW);
    cgneedle3->setValue(200.0);
    cgneedle3->setBackground(MtCvtStringToPixel(cgneedle3->getWidget(),"DarkGreen"));

    /* create Ticks */
    cgtick1 = new XrtGaTick(cgwidget->getWidget(), "cgtick1", NULL, 0);
    cgtick1->setScale(cgscale->getWidget());
    cgtick1->setWidth(2);
    cgtick1->setAutomatic(False);
    cgtick1->setPrecision(0);
    cgtick1->setIncrementValue(5.0);
    cgtick1->setStartValue(0.0);
    cgtick1->setStopValue(359.0);
    cgtick1->setInnerExtent(0.8);
    cgtick1->setOuterExtent(0.9);
    cgtick1->setBackground(MtCvtStringToPixel(cgtick1->getWidget(),"RoyalBlue"));

    cgtick2 = new XrtGaTick(cgwidget->getWidget(), "cgtick2", NULL, 0);
    cgtick2->setScale(cgscale->getWidget());
    cgtick2->setWidth(2);
    cgtick2->setAutomatic(False);
    cgtick2->setPrecision(0);
    cgtick2->setIncrementValue(30.0);
    cgtick2->setStartValue(0.0);
    cgtick2->setStopValue(359.0);
    cgtick2->setDrawLabels(True); 
    cgtick2->setLabelExtent(1.10);
    cgtick2->setInnerExtent(0.7);
    cgtick2->setOuterExtent(1.0);
    cgtick2->setBackground(MtCvtStringToPixel(cgtick2->getWidget(),"red"));
    
    cgwidget->manageChild();

	return (cg_form);

}


static Widget
#ifndef _NO_PROTO
CreateLDial(Widget parent)
#else
CreateLDial(parent)
Widget parent;
#endif
{
	
	Widget ld_form;

    XrtGaLinearDial     *ldwidget, *ldwidget2;
    XrtGaLinearScale    *ldscale;             
    XrtGaIndicator      *ldindicator;
    XrtGaTick           *ldtick1, *ldtick2;

    int i;
    Arg args[10];

	ld_form = XtVaCreateWidget("LDialWindow",
			xmFormWidgetClass, 		    parent,
            XmNtopAttachment,           XmATTACH_FORM,
            XmNtopOffset,               25,
            XmNbottomAttachment,        XmATTACH_FORM,
            XmNrightAttachment,         XmATTACH_FORM,
            XmNleftAttachment,          XmATTACH_FORM,
			NULL);

    /* creating Linear Dial */
    i = 0;
    XtSetArg(args[i], XmNwidth, 400); i++;
    XtSetArg(args[i], XmNheight, 300); i++;

    ldwidget = new XrtGaLinearDial(ld_form, "ldwidget", args, i);
    ldwidget->setShape(XRTGA_SHAPE_RECTANGLE);
    ldwidget->setOnColor(MtCvtStringToPixel(ldwidget->getWidget(),"RoyalBlue"));
    ldwidget->setOffColor(MtCvtStringToPixel(ldwidget->getWidget(),"white"));
    ldwidget->setBackground(MtCvtStringToPixel(ldwidget->getWidget(),"wheat"));

    /* create Linear Scale */
    ldscale = new XrtGaLinearScale(ldwidget->getWidget(), "ldscale", NULL, 0);
    ldscale->setOrientation(XmVERTICAL);
    ldscale->setDirection(XRTGA_DIRECTION_FORWARD);
    ldscale->setMax(100.0);
    ldscale->setX(80);
    ldscale->setY(50);
    ldscale->setWidth(50);
    ldscale->setHeight(200);
    ldscale->setBackground(MtCvtStringToPixel(ldscale->getWidget(),"pink"));

    /* create Indicator */
    ldindicator = new XrtGaIndicator(ldwidget->getWidget(), "ldindicator", NULL, 0);
    ldindicator->setLinearScale(ldscale->getWidget());
    ldindicator->setWidth(10);
    ldindicator->setValue(10.0);
    ldindicator->setIndicatorType(XRTGA_INDICATOR_TYPE_TRIANGLE);
    ldindicator->setInteractionType(XRTGA_INTERACTION_TYPE_SNAP_TO_MOUSE);
    ldindicator->setInnerExtent(-0.6);
    ldindicator->setOuterExtent(0.0);
    ldindicator->setBackground(MtCvtStringToPixel(ldindicator->getWidget(),"royalblue"));

    /* create Ticks */
    ldtick1 = new XrtGaTick(ldwidget->getWidget(), "ldtick1", NULL, 0);
    ldtick1->setScale(ldscale->getWidget());
    ldtick1->setWidth(2);
    ldtick1->setAutomatic(False);
    ldtick1->setStartValue(0.0);
    ldtick1->setStopValue(100.0);
    ldtick1->setIncrementValue(5.0);
    ldtick1->setInnerExtent(0.0);
    ldtick1->setOuterExtent(0.5);
    ldtick1->setBackground(MtCvtStringToPixel(ldtick1->getWidget(),"navyblue"));

    ldtick2 = new XrtGaTick(ldwidget->getWidget(), "ldtick2", NULL, 0);
    ldtick2->setScale(ldscale->getWidget());
    ldtick2->setWidth(2);
    ldtick2->setDrawLabels(True);
    ldtick2->setAutomatic(False);
    ldtick2->setStartValue(0.0);
    ldtick2->setStopValue(100.0);
    ldtick2->setIncrementValue(20.0);
    ldtick2->setLabelExtent(1.3);
    ldtick2->setInnerExtent(0.0);
    ldtick2->setOuterExtent(0.75);
    ldtick2->setBackground(MtCvtStringToPixel(ldtick1->getWidget(),"navyblue"));

    ldwidget->manageChild();
	
    return (ld_form);

}


static Widget
#ifndef _NO_PROTO
CreateCDial(Widget parent)
#else
CreateCDial(parent)
Widget parent;
#endif
{
	XmString			 string;
    XrtGaCircularDial   *cdwidget;
    XrtGaCircularScale  *cdscale;
    XrtGaRange          *cdrange;
    XrtGaSwitch         *cdswitch;
    XrtGaMarker         *cdmarker;
    XrtGaState          *cdstate[5];
    XrtGaCounter        *counterwidget;
    Widget               cd_form, start_button, stop_button;

    int i, j;
    Arg args[10];

    String cdlabel[] = {"state1", "state2", "state3", "state4", "state5", NULL};

	cd_form = XtVaCreateWidget("CDialWindow",
			xmFormWidgetClass, 		    parent,
            XmNtopAttachment,           XmATTACH_FORM,
            XmNtopOffset,               25,
            XmNbottomAttachment,        XmATTACH_FORM,
            XmNrightAttachment,         XmATTACH_FORM,
            XmNleftAttachment,          XmATTACH_FORM,
			NULL);

    /* creating Circular Dial */
    i = 0;
    XtSetArg(args[i], XmNwidth, 400); i++;
    XtSetArg(args[i], XmNheight, 280); i++;
    

    cdwidget = new XrtGaCircularDial(cd_form, "cdwidget", args, i);
    cdwidget->setHighlightSelectedState(True);
    cdwidget->setHighlightColor(MtCvtStringToPixel(cdwidget->getWidget(),"red"));
    cdwidget->setBackground(MtCvtStringToPixel(cdwidget->getWidget(),"white"));

    /* create Circular Scale */
    cdscale = new XrtGaCircularScale(cdwidget->getWidget(), "cdscale", NULL, 0);
    cdscale->setStartAngle(0.0);
    cdscale->setStopAngle(360.0);
    cdscale->setMax(360.0);
    cdscale->setRadiusSize(80);
    cdscale->setBackground(MtCvtStringToPixel(cdscale->getWidget(),"pink"));

    /* create Range */
    cdrange = new XrtGaRange(cdwidget->getWidget(), "cdrange", NULL, 0);
    cdrange->setScale(cdscale->getWidget());
    cdrange->setInnerExtent(0.9);
    cdrange->setOuterExtent(1.0);
    cdrange->setBackground(MtCvtStringToPixel(cdrange->getWidget(),"darkgreen"));

    /* create Switch */
    cdswitch = new XrtGaSwitch(cdwidget->getWidget(), "cdswitch", NULL, 0);
    cdswitch->setCircularScale(cdscale->getWidget());
    cdswitch->setContinuous(False);
    cdswitch->setSwitchType(XRTGA_SWITCH_TYPE_POINTER);
    cdswitch->setInteractionType(XRTGA_INTERACTION_TYPE_SNAP_TO_MOUSE);
    cdswitch->setValue(0.0);
    cdswitch->setBackground(MtCvtStringToPixel(cdswitch->getWidget(),"darkslateblue"));

    /* create States */
    for (j = 0; j < 5; j++) {

        cdstate[j] = new XrtGaState(cdwidget->getWidget(), "cdstate", NULL, 0);
        cdstate[j]->setCircularScale(cdscale->getWidget());
        cdstate[j]->setText(cdlabel[j]);

    }

    /* creating Counter/Odometer */
    i = 0;
    XtSetArg(args[i], XmNwidth, 250); i++;
    XtSetArg(args[i], XmNheight, 35); i++;
    XtSetArg(args[i], XmNshadowThickness, 10); i++;
    XtSetArg(args[i], XmNx, 70); i++;
    XtSetArg(args[i], XmNy, 235); i++;


    counterwidget = new XrtGaCounter(cdwidget->getWidget(), "counterobject", args, i);
    counterwidget->setBackground(MtCvtStringToPixel(counterwidget->getWidget(),"grey50"));
    counterwidget->setDigitBackgroundColor(MtCvtStringToPixel(counterwidget->getWidget(),"grey90"));
    counterwidget->setDigitForegroundColor(MtCvtStringToPixel(counterwidget->getWidget(),"RoyalBlue"));
    counterwidget->setDecimalPlaces(2);
    counterwidget->setNumDigits(7);
    counterwidget->setValue(0.0);

	string = XMSTRING("Start"); 
	start_button =
		XtVaCreateManagedWidget("start_button",
								xmPushButtonWidgetClass, cd_form,
								XmNlabelString,			 string,
								XmNtopAttachment,		 XmATTACH_WIDGET,
								XmNtopWidget,            cdwidget->getWidget(),
								XmNleftAttachment,		 XmATTACH_FORM,
								NULL);
	XmStringFree(string);

    XtAddCallback(start_button, XmNactivateCallback, 
                  (XtCallbackProc)startCB, (XtPointer)counterwidget);

	string = XMSTRING("Stop");
	stop_button =
		XtVaCreateManagedWidget("stop_button",
								xmPushButtonWidgetClass, cd_form,
								XmNlabelString,			 string,
								XmNtopAttachment,		 XmATTACH_WIDGET,
								XmNtopWidget,            cdwidget->getWidget(),
								XmNrightAttachment,		 XmATTACH_FORM,
								NULL);
	XmStringFree(string);

    XtAddCallback(stop_button, XmNactivateCallback, 
                  (XtCallbackProc)stopCB, (XtPointer)counterwidget);

    cdwidget->manageChild();

	return (cd_form);


}


static Widget
#ifndef _NO_PROTO
CreateLEDNum(Widget parent)
#else
CreateLEDNum(parent)
Widget parent;
#endif
{
	
	Widget nled_form;
    Widget plus_arrow, minus_arrow;

    XrtGaLEDNumerical   *nledwidget1, *nledwidget2;

    int i;
    Arg args[10];

	nled_form = XtVaCreateWidget("LEDNumWindow",
			xmFormWidgetClass, 			parent,
            XmNtopAttachment,           XmATTACH_FORM,
            XmNtopOffset,               25,
            XmNbottomAttachment,        XmATTACH_FORM,
            XmNrightAttachment,         XmATTACH_FORM,
            XmNleftAttachment,          XmATTACH_FORM,
			NULL);

    /* creating Numerical LED -- text */
    i = 0;
    XtSetArg(args[i], XmNwidth, 400); i++;
    XtSetArg(args[i], XmNheight, 120); i++;
    XtSetArg(args[i], XmNtopAttachment, XmATTACH_FORM); i++;
    XtSetArg(args[i], XmNrightAttachment, XmATTACH_FORM); i++;
    XtSetArg(args[i], XmNleftAttachment, XmATTACH_FORM); i++;

    nledwidget1 = new XrtGaLEDNumerical(nled_form, "nledwidget1", args, i);
    nledwidget1->setText("LED Num");
    nledwidget1->setSegmentWidth(5);
    nledwidget1->setSpacingHorizontal(5);
    nledwidget1->setSpacingVertical(25);
    nledwidget1->setValueType(XRTGA_VALUE_TYPE_ALPHANUMERIC);    
    nledwidget1->setNumDigits(7);
    nledwidget1->setBackground(MtCvtStringToPixel(nledwidget1->getWidget(),"black"));
    nledwidget1->setOnColor(MtCvtStringToPixel(nledwidget1->getWidget(),"green"));

    
    /* creating Numerical LED -- number */
    i = 0;
    XtSetArg(args[i], XmNwidth, 400); i++;
    XtSetArg(args[i], XmNheight, 120); i++;
    XtSetArg(args[i], XmNtopAttachment, XmATTACH_WIDGET); i++;
    XtSetArg(args[i], XmNtopWidget, nledwidget1->getWidget()); i++;
    XtSetArg(args[i], XmNrightAttachment, XmATTACH_FORM); i++;
    XtSetArg(args[i], XmNleftAttachment, XmATTACH_FORM); i++;

    nledwidget2 = new XrtGaLEDNumerical(nled_form, "nledwidget2", args, i);
    nledwidget2->setValue(0.0);
    nledwidget2->setSegmentWidth(5);
    nledwidget2->setSpacingHorizontal(5);
    nledwidget2->setSpacingVertical(25);
    nledwidget2->setLeadingZeros(False);
    nledwidget2->setLeadingOne(False);
    nledwidget2->setLeadingPlusMinus(True);
    nledwidget2->setNumDigits(7);
    nledwidget2->setFixedDecimal(True);
    nledwidget2->setDecimalPlaces(2);
    nledwidget2->setDecimalSize(5);
    nledwidget2->setBackground(MtCvtStringToPixel(nledwidget2->getWidget(),"black"));
    nledwidget2->setOnColor(MtCvtStringToPixel(nledwidget2->getWidget(),"green"));

    nledwidget1->manageChild();
    nledwidget2->manageChild();

    plus_arrow = (Widget) MtCreateArrowButton(nled_form, ARROW_UP);
    minus_arrow = (Widget) MtCreateArrowButton(nled_form, ARROW_DOWN);

    XtVaSetValues(plus_arrow,
                  XmNwidth,             100,
                  XmNtopAttachment,     XmATTACH_WIDGET,
                  XmNtopWidget,         nledwidget2->getWidget(),
                  XmNtopOffset,         25,
                  XmNbottomAttachment,  XmATTACH_FORM,
                  XmNbottomOffset,      25,
                  XmNleftAttachment,    XmATTACH_FORM,
                  NULL);

    XtVaSetValues(minus_arrow,
                  XmNwidth,             100,
                  XmNtopAttachment,     XmATTACH_WIDGET,
                  XmNtopOffset,         25,
                  XmNtopWidget,         nledwidget2->getWidget(),
                  XmNbottomAttachment,  XmATTACH_FORM,
                  XmNbottomOffset,      25,
                  XmNrightAttachment,   XmATTACH_FORM,
                  NULL);

    XtAddCallback(plus_arrow, XmNactivateCallback, 
                  (XtCallbackProc)plusCB, (XtPointer)nledwidget2);

    XtAddCallback(minus_arrow, XmNactivateCallback, 
                  (XtCallbackProc)minusCB, (XtPointer)nledwidget2);

	return (nled_form);


}


static Widget
#ifndef _NO_PROTO
CreateLEDIcon(Widget parent)
#else
CreateLEDIcon(parent)
Widget parent;
#endif
{
	
	Widget          icled_form;

    XrtGaLEDIcon    *icledwidget1, *icledwidget2, *icledwidget3;
    XrtGaIcon       *icledicon, *imageicon;

    int i, j;
    Arg args[10];

	icled_form = XtVaCreateWidget("LEDIconWindow",
			xmFormWidgetClass,			parent,
            XmNtopAttachment,           XmATTACH_FORM,
            XmNtopOffset,               25,
            XmNbottomAttachment,        XmATTACH_FORM,
            XmNrightAttachment,         XmATTACH_FORM,
            XmNleftAttachment,          XmATTACH_FORM,
			NULL);
	
    /* creating Numerical Icon -- rectangle */
    i = 0;
    XtSetArg(args[i], XmNwidth, 400); i++;
    XtSetArg(args[i], XmNheight, 80); i++;
    XtSetArg(args[i], XmNtopAttachment, XmATTACH_FORM); i++;
    XtSetArg(args[i], XmNrightAttachment, XmATTACH_FORM); i++;
    XtSetArg(args[i], XmNleftAttachment, XmATTACH_FORM); i++;

    icledwidget1 = new XrtGaLEDIcon(icled_form, "icledwidget1", args, i);
    icledwidget1->setBackground(MtCvtStringToPixel(icledwidget1->getWidget(),"wheat"));
    icledwidget1->setLEDValue(4);

    /* creating Icon */
    for (j = 0; j < 6; j++) {
        icledicon = new XrtGaIcon(icledwidget1->getWidget(), "icledicon", NULL, 0);
        icledicon->setOnColor(MtCvtStringToPixel(icledicon->getWidget(),"red"));
        icledicon->setOffColor(MtCvtStringToPixel(icledicon->getWidget(),"white"));

    }

    /* creating Numerical Icon -- circle */
    i = 0;
    XtSetArg(args[i], XmNwidth, 400); i++;
    XtSetArg(args[i], XmNheight, 80); i++;
    XtSetArg(args[i], XmNtopAttachment, XmATTACH_WIDGET); i++;
    XtSetArg(args[i], XmNtopWidget, icledwidget1->getWidget()); i++;
    XtSetArg(args[i], XmNtopOffset, 15); i++;
    XtSetArg(args[i], XmNrightAttachment, XmATTACH_FORM); i++;
    XtSetArg(args[i], XmNleftAttachment, XmATTACH_FORM); i++;

    icledwidget2 = new XrtGaLEDIcon(icled_form, "icledwidget2", args, i);
    icledwidget2->setBackground(MtCvtStringToPixel(icledwidget2->getWidget(),"wheat"));
    icledwidget2->setLEDValue(4);

    /* creating Icon */
    for (j = 0; j < 6; j++) {
        icledicon = new XrtGaIcon(icledwidget2->getWidget(), "icledicon", NULL, 0);
        icledicon->setShape(XRTGA_SHAPE_CIRCLE);
        icledicon->setOnColor(MtCvtStringToPixel(icledicon->getWidget(),"green"));
        icledicon->setOffColor(MtCvtStringToPixel(icledicon->getWidget(),"yellow"));

    }

    /* creating Numerical Icon -- image */
    i = 0;
    XtSetArg(args[i], XmNwidth, 400); i++;
    XtSetArg(args[i], XmNheight, 80); i++;
    XtSetArg(args[i], XmNtopAttachment, XmATTACH_WIDGET); i++;
    XtSetArg(args[i], XmNtopWidget, icledwidget2->getWidget()); i++;
    XtSetArg(args[i], XmNtopOffset, 15); i++;
    XtSetArg(args[i], XmNrightAttachment, XmATTACH_FORM); i++;
    XtSetArg(args[i], XmNleftAttachment, XmATTACH_FORM); i++;

    icledwidget3 = new XrtGaLEDIcon(icled_form, "icledwidget", args, i);
    icledwidget3->setBackground(MtCvtStringToPixel(icledwidget3->getWidget(),"wheat"));
    icledwidget3->setLEDValue(4);

    for (j = 0; j < 6; j++) {
        imageicon = new XrtGaIcon(icledwidget3->getWidget(), "imageicon", NULL, 0);
        imageicon->setShape(XRTGA_SHAPE_IMAGE);
    }

    icledwidget1->manageChild();
    icledwidget2->manageChild();
    icledwidget3->manageChild();

	return (icled_form);
}


static Widget
#ifndef _NO_PROTO
CreatePercent(Widget parent)
#else
CreatePercent(parent)
Widget parent;
#endif
{
    Widget               percent_form, toggle_rc;
    Widget               cscale_toggle, lscale_toggle;
	XmString			 string;
    XrtGaPercent        *percentwidget;
    XrtGaItem           *percentitem1, *percentitem2, *percentitem3;

    int i, j;
    Arg args[10];

	percent_form = XtVaCreateWidget("PercentWindow",
			xmFormWidgetClass,			parent,
			XmNtopAttachment,			XmATTACH_FORM,
            XmNtopOffset,               25,
			XmNbottomAttachment,		XmATTACH_FORM,
			XmNleftAttachment,			XmATTACH_FORM,
			XmNrightAttachment,			XmATTACH_FORM,
			NULL);
	
    /* creating Percemt Widget */
    i = 0;
    XtSetArg(args[i], XmNwidth, 400); i++;
    XtSetArg(args[i], XmNheight, 250); i++;

    percentwidget = new XrtGaPercent(percent_form, "percentwidget", args, i);
    percentwidget->setBackground(MtCvtStringToPixel(percentwidget->getWidget(),
													"wheat"));
    percentwidget->setDoubleBuffer(False);

    /* create Linear Scale */
    percentlscale = new XrtGaLinearScale(percentwidget->getWidget(),
										 "percentlscale", NULL, 0);
    percentlscale->setX(50);
    percentlscale->setY(15);
    percentlscale->setWidth(300);
    percentlscale->setHeight(200);
    percentlscale->setMin(10.0);
    percentlscale->setMax(110.0);

    /* create Circular Scale */
    percentcscale = new XrtGaCircularScale(percentwidget->getWidget(),
										   "percentcscale", NULL, 0);
    percentcscale->setMin(10.0);
    percentcscale->setMax(110.0);
	percentcscale->setRadiusSize(100);

    /* Set Scale */
    percentwidget->setScale(percentlscale->getWidget());

    /* create Items */
    CreatePercentItem(percentwidget->getWidget(), 15.0, "red");
    CreatePercentItem(percentwidget->getWidget(), 20.0, "orange");
    CreatePercentItem(percentwidget->getWidget(), 25.0, "yellow");
    CreatePercentItem(percentwidget->getWidget(), 35.0, "green");
    CreatePercentItem(percentwidget->getWidget(), 40.0, "blue");

    percentwidget->manageChild();

    toggle_rc = XmCreateRadioBox(percent_form, "toggle_rc", NULL, 0);
    XtVaSetValues(toggle_rc,
                  XmNtopAttachment,     XmATTACH_WIDGET,
                  XmNtopOffset,         10,
                  XmNtopWidget,         percentwidget->getWidget(),
                  XmNleftAttachment,	XmATTACH_FORM,
                  NULL);

	string = XMSTRING("Circular Scale");
    cscale_toggle =
		XtVaCreateManagedWidget("cscale_toggle",
								xmToggleButtonWidgetClass,  toggle_rc,
								XmNlabelString,				string,
								NULL);
	XmStringFree(string);

    XtAddCallback(cscale_toggle, XmNvalueChangedCallback, 
                  (XtCallbackProc)toggleCB, (XtPointer)percentwidget);

	string = XMSTRING("Linear Scale");
    lscale_toggle =
		XtVaCreateManagedWidget("lscale_toggle",
								xmToggleButtonWidgetClass,  toggle_rc,
								XmNlabelString,				string,
								XmNset,     				True,
								NULL);
	XmStringFree(string);

    XtAddCallback(lscale_toggle, XmNvalueChangedCallback, 
                  (XtCallbackProc)toggleCB, (XtPointer)percentwidget);

    XtManageChild(toggle_rc);

	return (percent_form);
}


/*
 * Build radio box
 */
Widget
#ifndef _NO_PROTO
createSelectionButtons(Widget parent)
#else
createSelectionButtons(parent)
Widget 		parent;
#endif
{
    XmString string;
    int     i;
    Widget menu_rc;
    Widget  form1, form2;
    Widget  button[7];
    static  char *button_labels[7] = 
        { 
            "LinearGauge", 
            "CircularGauge", 
            "LinearDial",
            "CircularDial", 
            "Numerical LED",
            "Icon LED",
            "Percent"
        };

    static  char *gauge_name[7] = 
        { 
            "*LGaugeWindow", 
            "*CGaugeWindow", 
            "*LDialWindow",
            "*CDialWindow", 
            "*LEDNumWindow",
            "*LEDIconWindow",
            "*PercentWindow"
        };

    menu_rc = XtVaCreateManagedWidget("menu_rc",
                xmRowColumnWidgetClass, 	parent,
                XmNtopAttachment,			XmATTACH_FORM,
                XmNleftAttachment,			XmATTACH_FORM,
                XmNleftOffset,              25,
                XmNrightAttachment,			XmATTACH_FORM,
                XmNorientation,				XmVERTICAL,
                NULL);

	form1 = XtVaCreateManagedWidget("row_column1",
				xmFormWidgetClass, 	menu_rc,
				NULL);

	form2 = XtVaCreateManagedWidget("row_column2",
				xmFormWidgetClass, 	menu_rc,
				NULL);

	for (i = 0; i < 4; i++) {

		string = XMSTRING(button_labels[i]);
        button[i] = XtVaCreateManagedWidget("selection button",
                            xmPushButtonWidgetClass,	form1,
				            XmNlabelString, 	string,
                            XmNwidth,           120,
                            NULL);

        if (i > 0) {
            XtVaSetValues(button[i],
                          XmNleftAttachment,    XmATTACH_WIDGET,
                          XmNleftWidget,        button[i-1],
                          NULL);
        }

		XmStringFree(string);
        XtAddCallback(button[i], XmNactivateCallback,
                      (XtCallbackProc)selectCB, (XtPointer) gauge_name[i]);
	}

    for (i = 4; i < 7; i++) {

        string = XMSTRING(button_labels[i]);
        button[i] = XtVaCreateManagedWidget("selection button",
                            xmPushButtonWidgetClass,	form2,
                            XmNlabelString, 	string,
                            XmNwidth,           120,
                            NULL);
    
        if (i > 4) {
            XtVaSetValues(button[i],
                          XmNleftAttachment,    XmATTACH_WIDGET,
                          XmNleftWidget,        button[i-1],
                          NULL);
        }

        XmStringFree(string);
        XtAddCallback(button[i], XmNactivateCallback,
                      (XtCallbackProc)selectCB, (XtPointer) gauge_name[i]);
    }

	return (menu_rc);
}



static Widget
#ifndef _NO_PROTO
CreateWidgets(Widget parent)
#else
CreateWidgets(parent)
Widget parent;
#endif
{

    Widget main_form;
	Widget form, selection_menu;


	form = XtVaCreateManagedWidget("form",
			xmFormWidgetClass, 		parent,
			NULL);
    
    selection_menu = createSelectionButtons(form);

    main_form = XtVaCreateManagedWidget("main_form",
                                        xmFormWidgetClass,      form,
                                        XmNbottomAttachment,    XmATTACH_FORM,
                        		  		XmNtopAttachment,		XmATTACH_WIDGET,
                                        XmNtopWidget,           selection_menu,
                        				XmNleftAttachment,		XmATTACH_FORM,
                                        XmNleftOffset,          75,
                        				XmNrightAttachment,		XmATTACH_FORM,
                                        XmNrightOffset,         75,
                                        NULL);

	lgauge_window = CreateLGauge(main_form);
	cgauge_window = CreateCGauge(main_form);
	ldial_window = CreateLDial(main_form);
	cdial_window = CreateCDial(main_form);
	lednum_window = CreateLEDNum(main_form);
	ledicon_window = CreateLEDIcon(main_form);
	percent_window = CreatePercent(main_form);

	return (form);
}


int
#ifndef _NO_PROTO
main(int argc, char *argv[])
#else
main(argc, argv)
int argc;
char *argv[];
#endif
{

	/* Initialize Intrinsics */
    toplevel = XtAppInitialize(&app_context, "Sampler", NULL, 0,
							   &argc, argv, fallback_resources, NULL, 0);


	XtVaSetValues(toplevel,
				  XmNwidth,		550,
				  XmNheight,	450,
				  NULL);                                            

    CreateWidgets(toplevel);

    selectCB(lgauge_window, "*LGaugeWindow", NULL);

    XtRealizeWidget(toplevel);
    XtAppMainLoop(app_context);

	return(0);
}


