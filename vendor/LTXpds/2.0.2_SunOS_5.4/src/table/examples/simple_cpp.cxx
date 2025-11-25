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
#include <time.h>
#include <Xm/XrtTable.hxx>

static char	sccsid_h[] = "@(#)simple_cpp.cxx	5.2	00/03/22	KL Group Inc.";

/*
 * Print the cell's color, and set its value to the current time
 */
static void
enterCB(Widget w, XtPointer object, XrtTblEnterCellCallbackStruct *cbs)
{
	XrtTable *table = (XrtTable *) object;
	char string[20];
	time_t tp;

	(void) time(&tp);
	(void) strftime((char *)string, sizeof(string), "%X", localtime(&tp));
	table->setContext(cbs->row, cbs->column);
	printf("name: %s,  color: %s\n",
		   table->getName(), table->getBackgroundContext());
	table->setCellValueContext((XmString)string);
}
	
int
main(int argc, char *argv[])
{
    Widget toplevel;
	XrtTable *table;
	XrtTblCellValues *values;
	XrtTblXmStringList labels;
	static String label_list[] =
		{ "Name", "Address", "Phone Number", "Position", "Salary" };
	FILE *fp;

	/* Open data file */
	if (!(fp = fopen("simple.dat", "r"))) {
		perror("simple.dat");
		exit(0);
	}

	/* Initialize Intrinsics */
    toplevel = XtInitialize(argv[0], "Simple", NULL, 0, &argc, argv);
    table = new XrtTable(toplevel, "table", NULL, 0);

	/* Read data values, and load into table */
	values = XrtTblReadAscii(toplevel, fp, ',');
	labels.length = 5;
	labels.list = (XmString *)label_list;
#if XmVersion >= 2000
	table->setXmStringSetMode(XRTTBL_SET_STRING);
#endif
	table->setNumRows(7);
	table->setNumColumns(5);
	table->setCellValues(values);
	table->setColumnLabels(&labels);
	table->setBackgroundContext("LightGoldenrodYellow");
	table->setForegroundContext("red");

	// Register table instance as call data
	table->addCallback(XmNxrtTblEnterCellCallback,
					   (XtCallbackProc) enterCB, (XtPointer) table);

	XrtTblDestroyCellValues(values);
	fclose(fp);

	table->manageChild();
    XtRealizeWidget(toplevel);
    XtMainLoop();

	/* Some (namely QNX) C++ compilers require this */
	return(0);
}
