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
#define _CAR_H

#ifdef _CAR_C
static char sccsid_h[] = "@(#)car.h	1.4 00/03/22       KL Group Inc.";
#endif
     
#ifndef _NO_PROTO
static void output_xwd(Widget w, XtPointer client_data, XtPointer call_data);
#else
static void output_xwd();
#endif

#ifndef _NO_PROTO
static void print_jpeg(Widget w, XtPointer client_data, XtPointer call_data);
#else
static void print_jpeg();
#endif

#ifndef _NO_PROTO
static void print_png(Widget w, XtPointer client_data, XtPointer call_data);
#else
static void print_png();
#endif

char *fallback_resources[] = {
    "*.menubar*background: DarkSlateGrey",
	"*.menubar*foreground: white",
	"*.fontList: -*-helvetica-medium-r-normal-*-14-140-75-75-*-*-*-*",
	"*.XmLabel.fontList: -*-helvetica-bold-r-normal-*-14-140-75-75-*-*-*-*",

#ifdef __VMS
    "*.left_icon.xrtGaOffImage: XRTHOME:[SRC.ICONS]LEFT.XPM",
    "*.right_icon.xrtGaOffImage: XRTHOME:[SRC.ICONS]RIGHT.XPM",
    "*.left_icon.xrtGaOnImage: XRTHOME:[SRC.ICONS]LEFT2.XPM",
    "*.right_icon.xrtGaOnImage: XRTHOME:[SRC.ICONS]RIGHT2.XPM",
    "*.gearP_icon.xrtGaOffImage: XRTHOME:[SRC.ICONS]GEAR_P.XPM",
    "*.gearP_icon.xrtGaOnImage: XRTHOME:[SRC.ICONS]GEAR_P2.XPM",
    "*.gearR_icon.xrtGaOffImage: XRTHOME:[SRC.ICONS]GEAR_R.XPM",
    "*.gearR_icon.xrtGaOnImage: XRTHOME:[SRC.ICONS]GEAR_R2.XPM",
    "*.gearN_icon.xrtGaOffImage: XRTHOME:[SRC.ICONS]GEAR_N.XPM",
    "*.gearN_icon.xrtGaOnImage: XRTHOME:[SRC.ICONS]GEAR_N2.XPM",
    "*.gearD_icon.xrtGaOffImage: XRTHOME:[SRC.ICONS]GEAR_D.XPM",
    "*.gearD_icon.xrtGaOnImage: XRTHOME:[SRC.ICONS]GEAR_D2.XPM",
    "*.gear2_icon.xrtGaOffImage: XRTHOME:[SRC.ICONS]GEAR_2.XPM",
    "*.gear2_icon.xrtGaOnImage: XRTHOME:[SRC.ICONS]GEAR_22.XPM",
    "*.gear1_icon.xrtGaOffImage: XRTHOME:[SRC.ICONS]GEAR_1.XPM",
    "*.gear1_icon.xrtGaOnImage: XRTHOME:[SRC.ICONS]GEAR_12.XPM",
#else
	"car*.left_icon.xrtGaOffImage: $XRTHOME/src/icons/left.xpm",
	"car*.right_icon.xrtGaOffImage: $XRTHOME/src/icons/right.xpm",
	"car*.left_icon.xrtGaOnImage: $XRTHOME/src/icons/left2.xpm",
	"car*.right_icon.xrtGaOnImage: $XRTHOME/src/icons/right2.xpm",
	"car*.gearP_icon.xrtGaOffImage: $XRTHOME/src/icons/gear_P.xpm",
	"car*.gearP_icon.xrtGaOnImage: $XRTHOME/src/icons/gear_P2.xpm",
	"car*.gearR_icon.xrtGaOffImage: $XRTHOME/src/icons/gear_R.xpm",
	"car*.gearR_icon.xrtGaOnImage: $XRTHOME/src/icons/gear_R2.xpm",
	"car*.gearN_icon.xrtGaOffImage: $XRTHOME/src/icons/gear_N.xpm",
	"car*.gearN_icon.xrtGaOnImage: $XRTHOME/src/icons/gear_N2.xpm",
	"car*.gearD_icon.xrtGaOffImage: $XRTHOME/src/icons/gear_D.xpm",
	"car*.gearD_icon.xrtGaOnImage: $XRTHOME/src/icons/gear_D2.xpm",
	"car*.gear2_icon.xrtGaOffImage: $XRTHOME/src/icons/gear_2.xpm",
	"car*.gear2_icon.xrtGaOnImage: $XRTHOME/src/icons/gear_22.xpm",
	"car*.gear1_icon.xrtGaOffImage: $XRTHOME/src/icons/gear_1.xpm",
	"car*.gear1_icon.xrtGaOnImage: $XRTHOME/src/icons/gear_12.xpm",
#endif
	NULL
};

static String about_msg[] = {
"The car demo demonstrates how a car panel can be formed with XRT/gauge wigets.",
"The following widgets are used in this demo:",
"",
"Circular Gauge",
"CircularDial",
"Linear Dial",
"LEDIcon",
"LEDNumerical",
"",
"The panel consists of a light switch, signal lights, a tachometer, ",
"a speedometer with odometer, an LED speedometer, oil temperature and",
"battery scales, gas and oil measurement, and of course, the gears.",
"",
"",
"@B@SOURCE CODE & MORE INFO@P@",
#ifdef __VMS
"Source code for this demo is located in @I@XRTHOME:[SRC.GAUGE.DEMOS.CAR]@P@.",
#else
"Source code for this demo is located in @I@$XRTHOME/src/gauge/demos/car@P@.",
#endif
"",
"For more information or a @B@free 30-day evaluation@P@ of XRT/gauge,",
"contact your local XRT reseller or:",
"",
"       KL Group Inc.",
"       260 King Street East",
"       Toronto, Ontario",
"       Canada  M5A 4L5",
"       (800) 663-4723 or (416) 594-1026",
"       Fax: (416) 594-1919     Email: direct@klgroup.com",
"       http://www.klgroup.com",      
	NULL,
};

static MenuItem print_menu[] = {
    { "Print Jpeg", "Print Jpeg", NULL, (XtCallbackProc) print_jpeg, NULL},
    { "Print Png", "Print Png", NULL, (XtCallbackProc) print_png, NULL},
    { "Output XWD", "Output XWD", NULL, (XtCallbackProc) output_xwd, NULL},
    { NULL }
};

static MenuItem file_menu[] = {
    { "Print ...", "Print ...", NULL, NULL, NULL, 0, print_menu},
	{ "Exit", "Exit", NULL, (XtCallbackProc) exit, NULL },
    { NULL }
};

static MenuItem help_menu[] = {
	{ "About_Nim...", "About Car...", NULL,
		  (XtCallbackProc) MtShowGaugeAboutDialog, (XtPointer) about_msg },
    { "About XRT/gauge...", "About XRT/gauge...", NULL,
		  (XtCallbackProc) MtShowGaugeAboutDialog, NULL },
    { NULL }
};

static MenuItem menu_items[] = {
	{ "File", "File", NULL, NULL, NULL, 0, file_menu },
	{ "Help", "Help", NULL, NULL, NULL, 0, help_menu },
	{ NULL }
};










