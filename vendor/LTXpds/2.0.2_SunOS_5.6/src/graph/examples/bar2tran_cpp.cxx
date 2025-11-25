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

#include <X11/Intrinsic.h>
#include <X11/StringDefs.h>
#include <Xm/Xm.h>
#include <Xm/XrtGraph.hxx>

#ifdef NDEBUG
static char sccsid[] = "@(#)bar2tran_cpp.cxx	4.13	00/03/22	KL Group Inc.";
#endif

int
main(int argc, char *argv[])
{
	XtAppContext  app_context;
	Widget		  toplevel;
	XrtGraph	 *graph;

	static char *header_strings[] = { "Michelle's Microchips", NULL, };
	static char *footer_strings[] = { "1963 Quarterly Results", NULL, };
	static char *set_labels[]	  = { "Expenses", "Revenue", NULL, };
	static char *point_labels[]   = { "Q1", "Q2", "Q3", "Q4", NULL, };

	/* Allocate and load the data */
#ifdef __VMS
	XrtGraphData		my_data("XRTHOME:[SRC.GRAPH.DATA]MM63.DAT");
#else
	XrtGraphData		my_data("../data/mm63.dat");
#endif

	/* Initialize Intrinsics */
	toplevel = XtVaAppInitialize(&app_context, "Bar2tran", NULL, 0,
#if XtSpecificationRelease < 5
								 (Cardinal *) &argc, argv, NULL, NULL);
#else
								 &argc, argv, NULL, NULL);
#endif

	// use XrtGraphData method
	XrtGraphData trans_data = XrtGraphData ( my_data.transpose() );

	/* Create graph */
	graph = new XrtGraph(toplevel, "mygraph", NULL, 0);
	graph->setType(XRT_TYPE_BAR);
	graph->setData(trans_data.getDataHandle());
	graph->setXAnnotationMethod (XRT_ANNO_POINT_LABELS);
	graph->setHeaderStrings(header_strings);
	graph->setFooterStrings(footer_strings);
	graph->setSetLabels(point_labels);
	graph->setPointLabels(set_labels);

	graph->manageChild();
	XtRealizeWidget(toplevel);
	XtAppMainLoop(app_context);

	/* Some C++ compilers (namely QNX) need a return value */
	return(0);
}
