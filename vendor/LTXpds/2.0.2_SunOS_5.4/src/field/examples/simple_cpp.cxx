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
#ifdef _AIX
extern "C" {
#include <time.h>
#include <stdio.h>
}
#else
#include <time.h>
#include <stdio.h>
#endif
#include <Xm/Xm.h>
#include <Xm/LabelG.h>
#include <Xm/BulletinB.h>
#include <Xm/Text.h>
#include <Xm/XrtField.hxx>

#ifdef XRTFIELD_CXX
static char	sccsid[] = "@(#)simple_cpp.cxx	2.4 00/03/22     KL Group Inc.";
#endif

#define Max(x, y)        (((x) > (y)) ? (x) : (y))

#ifdef _AIX
#undef NULL
#define NULL 0
#endif

static String text_labels[] = {
    "String:","Date:","Float:","Currency:","Int:","ComboBox:", "SpinBox:",
};

static String fallbacks[] = {
	"*.ComboDate.*.xrtFldMatchPickList: false",
	"*.ComboDate.*.xrtFldPickList: now,1980,1850-jan-01 12:00,today,1955-mar-10 00,1988-jun-01,2001-02-27 15:00",
	"*.SpinString.*.xrtFldPickList: Aries,Taurus,Gemini,Cancer,Leo,Virgo,Libra,Scorpio,Sagittarius,Capricorn,Aquarius,Pisces",
	NULL,
};

static String dateEnterFormatList[] = {
	"W MMM DD YYYY",
	NULL,
};
	

static void
validateCB(Widget,  XtPointer object, XrtFldValidateCallbackStruct *)
{
	XrtField *field = (XrtField*) object; 
	String display_value = field->getDisplayValue();

	printf("XRT/Field %s Field = \"%s\"\n", field->getName(),
		   display_value != NULL ? display_value : "");
}

static void
alignWidgets(Widget parent)
{
	int i, num_child;
	Dimension widest;
	Position y;
	Widget *child;
	XtWidgetGeometry geom;

	XtVaGetValues(parent,
				  XmNchildren,		&child,
				  XmNnumChildren,	&num_child,
				  NULL);

	/* Determine widest label */
	for (widest=i=0; i < num_child; i+=2) {
		XtQueryGeometry(child[i], NULL, &geom);
		widest = Max(widest, geom.width);
	}

	/* Align labels with fields */
	for (y=i=0; i < num_child; i+=2) {
		XtQueryGeometry(child[i+1], NULL, &geom);
		XtVaSetValues(child[i],
					  XmNx,			5,
					  XmNy,			y,
					  XmNwidth,		widest,
					  XmNheight,	geom.height,
					  NULL);
		XtVaSetValues(child[i+1],
					  XmNx,			widest + 20,
					  XmNy,			y,
					  NULL);
		y += geom.height + 20;
	}
}

int
main(int argc, char* argv[])
{
	Widget toplevel, bulletin;
    XtAppContext app;
	XrtDate *date_obj;

	toplevel = XtAppInitialize(&app, "", NULL, 0,
#if XtSpecificationRelease < 5
							   (Cardinal *)&argc,
#else
							   &argc,
#endif
							   argv, fallbacks, NULL, 0);

	bulletin = XtVaCreateManagedWidget("bulletinboard",
        xmBulletinBoardWidgetClass,	toplevel,
        NULL);


	XtVaCreateManagedWidget(text_labels[0],
							xmLabelGadgetClass,	bulletin,
							XmNalignment, 		XmALIGNMENT_BEGINNING,
							NULL);
	
	XrtString *string_obj;
	
	string_obj = new XrtString(bulletin, "String", NULL, 0);

	string_obj->manageChild();

	string_obj->setDefaultValue("(416) 999-9999");
	string_obj->setMask("(@@@) @@@-@@@@");

	// Register Validate call back function
	string_obj->addCallback(XmNxrtFldValidateCallback,
							(XtCallbackProc) validateCB,
							(XtPointer) string_obj);

	XtVaCreateManagedWidget(text_labels[1],
							xmLabelGadgetClass, bulletin,
							XmNalignment, 		XmALIGNMENT_BEGINNING,
							NULL);

	date_obj = new XrtDate(bulletin, "Date", NULL, 0);

	date_obj->manageChild();

	time_t timet;
	time(&timet);
	struct tm *tm_str = localtime(&timet);
	date_obj->setDefaultValue(tm_str);
	date_obj->setDisplayFormatString("W MMM DD YYYY");
	date_obj->setEnterFormatList(dateEnterFormatList);

	// Register Validate call back function
	date_obj->addCallback(XmNxrtFldValidateCallback,
						  (XtCallbackProc) validateCB,
						  (XtPointer) date_obj);
	

	XrtFloat *float_obj;
	XtVaCreateManagedWidget(text_labels[2],
							xmLabelGadgetClass,	bulletin,
							XmNalignment, 		XmALIGNMENT_BEGINNING,
							NULL);

	float_obj = new XrtFloat(bulletin, "Float", NULL, 0);

	float_obj->manageChild();

	float_obj->setDefaultValue(1.23);
	float_obj->setDisplayFormat(XRTFLD_FORMAT_PERCENT);

	// Register Validate call back function
	float_obj->addCallback(XmNxrtFldValidateCallback,
						   (XtCallbackProc) validateCB,
						   (XtPointer) float_obj);

	XrtCurrency *currency_obj;
	XtVaCreateManagedWidget(text_labels[3],
							xmLabelGadgetClass,	bulletin,
							XmNalignment, 		XmALIGNMENT_BEGINNING,
							NULL);


	currency_obj = new XrtCurrency(bulletin, "Currency", NULL, 0);

	currency_obj->setDefaultValue(1.23);
	currency_obj->setDisplayFormat(XRTFLD_FORMAT_CURRENCY);
	currency_obj->manageChild();

	// Register Validate call back function
	currency_obj->addCallback(XmNxrtFldValidateCallback,
							  (XtCallbackProc) validateCB,
							  (XtPointer) currency_obj);

	XrtInt *int_obj;
	XtVaCreateManagedWidget(text_labels[4],
							xmLabelGadgetClass,	bulletin,
							XmNalignment, 		XmALIGNMENT_BEGINNING,
							NULL);

	int_obj = new XrtInt(bulletin, "Integer", NULL, 0);

	int_obj->setDefaultValue(1023213);
	int_obj->setDisplayFormat(XRTFLD_FORMAT_HEX);
	int_obj->manageChild();

	// Register Validate call back function
	int_obj->addCallback(XmNxrtFldValidateCallback,
						 (XtCallbackProc) validateCB,
						 (XtPointer) int_obj);

	// ComboBox Object
	XrtComboBox *comboBox_obj;
	XrtDate *comboBox_date_obj;
	
	XtVaCreateManagedWidget(text_labels[5],
							xmLabelGadgetClass,	bulletin,
							XmNalignment, 		XmALIGNMENT_BEGINNING,
							NULL);
	Arg al[10];
	int ac;

	ac=0;
	XtSetArg(al[ac], XmNxrtComboFieldType, XRTFLD_FIELDTYPE_NONE);
	ac++;
	
	comboBox_obj = new XrtComboBox(bulletin, "ComboBox", al, ac);
	comboBox_obj->manageChild();
	
	comboBox_date_obj = new XrtDate(comboBox_obj->getWidget(),
									"ComboDate", NULL, 0);
	comboBox_date_obj->manageChild();
	

	// SpinBox Object
	XrtSpinBox *spinBox_obj;
	XrtString *spinBox_string_obj;
	XtVaCreateManagedWidget(text_labels[6],
							xmLabelGadgetClass, bulletin,
							XmNalignment, 		XmALIGNMENT_BEGINNING,
							NULL);
	ac=0;
	XtSetArg(al[ac], XmNxrtSpinFieldType, XRTFLD_FIELDTYPE_NONE); ac++;
	
	spinBox_obj = new XrtSpinBox(bulletin, "SpinBox", al, ac);
	spinBox_obj->manageChild();

	spinBox_string_obj = new XrtString(spinBox_obj->getWidget(),
									   "SpinString",NULL,0);
	spinBox_string_obj->manageChild();

	XtManageChild(bulletin);
	alignWidgets(bulletin);
	
    XtRealizeWidget(toplevel);
    XtAppMainLoop(app);

	return 0;
	
}










