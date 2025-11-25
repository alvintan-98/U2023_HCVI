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

#ifdef HILOW
#ifdef NDEBUG
static char sccsid_h[] = "@(#)hilow.h	4.13   00/03/22 KL Group Inc.";
#endif
#endif

#define NUMSETS			4
#define	NUMDAYS			61
#define MAX_POINTS		6
#define IBM_COLOR		"#491fbf"
#define SUN_COLOR		"Medium Spring Green"
#define VOLUME_COLOR	"Medium Orchid"

extern XtAppContext	app_context;
extern Widget		hilow_xrt;
extern Widget		menubar;
extern Widget		message_text;

extern	Boolean		show_ibm;
extern	Boolean		show_sun;
extern	Boolean		show_open_tick;
extern	Boolean		show_close_tick;
extern	Boolean		show_mark;
extern	Boolean		show_volume;

extern XrtDataStyle	ibm_dstyle;
extern XrtDataStyle	ibm_up_dstyle;
extern XrtDataStyle	ibm_down_dstyle;
extern XrtDataStyle	sun_dstyle;
extern XrtDataStyle	sun_up_dstyle;
extern XrtDataStyle	sun_down_dstyle;
extern XrtDataStyle	volume_dstyle;

extern char header_text[50];
extern char *header_strings[2];

#ifndef _NO_PROTO
extern char *unique_name(void);
#else
extern char *unique_name();
#endif
