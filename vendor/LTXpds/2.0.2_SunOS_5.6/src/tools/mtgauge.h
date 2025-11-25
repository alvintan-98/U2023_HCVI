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

#ifndef _MT_GAUGE_H
#define _MT_GAUGE_H

#ifdef _MT_GAUGE_C
#ifdef NDEBUG
static char		sccsid_h[]= "@(#)mtgauge.h	1.14 00/03/22      KL Group Inc.";
#endif
#endif /* _MT_GAUGE_C */

#define	COLOR_RES(res, color)	XtVaTypedArg, res, XmRString, \
								color, strlen(color) + 1
#define DVAL(value)				XrtGaDoubleToArgVal(value)

#ifdef _NO_PROTO
extern void    MtResetCircularGaugeOrigin();
extern void    MtPrintCircularGaugeOrigin();
extern void    MtResetCircularDialOrigin();
extern void    MtPrintCircularDialOrigin();
extern Boolean MtSetNeedleValues();
extern Boolean MtSetIndicatorValues();
extern Boolean MtSetTickValues();
extern Boolean MtSetCenterValues();
extern Boolean MtSetRangeValues();
extern Boolean MtSetCScaleValues();
extern Boolean MtSetSwitchValues();
extern Boolean MtSetLScaleValues();
extern Boolean MtSetTextValues();
extern Boolean MtCenterText();
extern Widget MtCreateTextArea();
extern Widget MtCreateCgauge();
extern Widget MtCreateCgauge2();
extern Widget MtCreateCDdial();
extern Widget MtCreateLgauge();
extern Widget MtCreateLgauge2();

#else
extern void    MtResetCircularGaugeOrigin(Widget cgauge, Position xposition, Position yposition);
extern void    MtPrintCircularGaugeOrigin(Widget cgauge);
extern void    MtResetCircularDialOrigin(Widget cdial, Position xposition, Position yposition);
extern void    MtPrintCircularDialOrigin(Widget cdial);
extern Boolean MtSetNeedleValues(Widget parent, int num, Arg args[10], int n);
extern Boolean MtSetIndicatorValues(Widget parent, int num, Arg args[10], int n);
extern Boolean MtSetTickValues(Widget parent, int num, Arg args[10], int n);
extern Boolean MtSetCenterValues(Widget parent, int num, Arg args[10], int n);
extern Boolean MtSetRangeValues(Widget parent, int num, Arg args[10], int n);
extern Boolean MtSetCScaleValues(Widget parent, int num, Arg args[10], int n);
extern Boolean MtSetSwitchValues(Widget parent, int num, Arg args[10], int n);
extern Boolean MtSetLScaleValues(Widget parent, int num, Arg args[10], int n);
extern Boolean MtSetTextValues(Widget parent, int num, Arg args[10], int n);
extern Boolean MtCenterText(Widget parent, Widget text_area);
extern Widget MtCreateTextArea(Widget parent, String name, String	title);
extern Widget MtCreateCgauge(Widget parent, String name, double min, double max,
							 double increment1, double increment2);
extern Widget MtCreateCgauge2(Widget parent, String name, double min, double max,
							  double increment1, double increment2);
extern Widget MtCreateCDdial(Widget parent, String name, int num_states, char **statelist);
extern Widget MtCreateLgauge(Widget parent, String name, double min, double max,
							 double increment1, double increment2);
extern Widget MtCreateLgauge2(Widget parent, String name, double min, double max,
							  double increment1, double increment2);

#endif

#endif /* _MT_GAUGE_H */

