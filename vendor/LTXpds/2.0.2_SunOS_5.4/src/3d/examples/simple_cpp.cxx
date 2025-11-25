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
#include <string.h>
#include <Xm/Form.h>
#include <Xm/RowColumn.h>
#include <Xm/ToggleB.h>
#include <Xm/Separator.h>
#include <Xm/Xrt3d.hxx>

#ifdef NDEBUG
static char sccsid[] = "@(#)simple_cpp.cxx	3.3	00/03/22	KL Group Inc.";
#endif

static Xrt3d		*graph;
static Widget		show_mesh, show_shade, show_contour, show_zone;
static Xrt3dDataC	*grid;

static Xrt3dDataC *
CalculateGrid()
{
	int			i, j;
	int			numx = 20, numy = 20;
	double		x, y;

	Xrt3dDataC	*data = new Xrt3dDataC(numx, numy, XRT3D_HUGE_VAL, 
									   8.0/(numx-1), 8.0/(numy-1),
									   -3.0, -3.0);

	if (!data) {
		return(NULL);
	}

	for (i = 0; i < numx; i++) {
		x = data->getXOrig() + i*data->getXStep();
		for (j = 0; j < numy; j++) {
			y = data->getYOrig() + j*data->getYStep();
			data->setValue(i, j, 3*x*y - x*x*x - y*y*y);
		}
	}

	return(data);
}

static void
DrawGraph(Widget, XtPointer, XtPointer)
{
	Boolean		mesh, shade;
	Boolean		contour, zone;

	XtVaGetValues(show_mesh, 	XmNset, &mesh, 	NULL);
	XtVaGetValues(show_shade,	XmNset, &shade,	NULL);
	XtVaGetValues(show_contour,	XmNset, &contour,NULL);
	XtVaGetValues(show_zone, 	XmNset, &zone,	NULL);	

	graph->setRepaint(False);
	graph->setDrawMesh(mesh);
	graph->setDrawShaded(shade);
	graph->setDrawContours(contour);
	graph->setDrawZones(zone);
	graph->setRepaint(True);
}

static void 
CreateToggle(Widget *toggle, Widget parent, char *name, Boolean on)
{
	*toggle = XtVaCreateManagedWidget(name,
			xmToggleButtonWidgetClass,	parent,
			XmNset,						on,
			NULL);
	XtAddCallback(*toggle, 
			XmNvalueChangedCallback, DrawGraph, NULL);
}

static void
CreateWidgets(Widget parent)
{
	int			i;
	Widget		form, options, sep;
	Arg			args[10];

	form = XtVaCreateManagedWidget("form",
			xmFormWidgetClass, 		parent,
			XmNwidth,				750,
			XmNheight,				750,
			NULL);

	options = XtVaCreateManagedWidget("options",
			xmRowColumnWidgetClass, form,
			XmNorientation,			XmHORIZONTAL,
			NULL);

	/** Toggle button options */

	CreateToggle(&show_mesh,	options, "DrawMesh   ", 	TRUE);
	CreateToggle(&show_shade,	options, "DrawShaded   ", 	TRUE);
	CreateToggle(&show_contour,	options, "DrawContours   ",	TRUE);
	CreateToggle(&show_zone,	options, "DrawZones   ", 	TRUE);

	sep = XtVaCreateManagedWidget("separator",
			xmSeparatorWidgetClass,	form,
			XmNtopAttachment,		XmATTACH_WIDGET,
			XmNtopWidget,			options,
			XmNleftAttachment,		XmATTACH_FORM,
			XmNrightAttachment,		XmATTACH_FORM,
			NULL);

	i = 0;
	XtSetArg(args[i], XmNtopAttachment, XmATTACH_WIDGET); i++;
	XtSetArg(args[i], XmNtopWidget, sep); i++;
	XtSetArg(args[i], XmNrightAttachment, XmATTACH_FORM); i++;
	XtSetArg(args[i], XmNleftAttachment, XmATTACH_FORM); i++;
	XtSetArg(args[i], XmNbottomAttachment, XmATTACH_FORM); i++;
	graph = new Xrt3d(form, "graph", args, i);
	grid = CalculateGrid();
	graph->setSurfaceData(grid->getData());
	graph->setXAxisTitle("X Axis");
	graph->setYAxisTitle("Y Axis");
	graph->setZAxisTitle("Z Axis");
	graph->setDrawMesh(True);
	graph->setDrawShaded(True);
	graph->setDrawContours(True);
	graph->setDrawZones(True);
	graph->setHeaderBorder(XRT3D_BORDER_PLAIN);

	graph->manageChild();
}

int
main(int argc, char **argv)
{
	Widget			top;
	XtAppContext	app;

	top = XtVaAppInitialize(&app, "Simple", NULL, 0,
#if XtSpecificationRelease < 5
						(Cardinal *) &argc,
#else
						&argc,
#endif
						argv, NULL, NULL);
	CreateWidgets(top);
	XtRealizeWidget(top);
	XtAppMainLoop(app);

	return 0;
}
