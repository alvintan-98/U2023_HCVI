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
static char sccsid_h[] = "@(#)polar.h	4.2 00/03/22 KL Group Inc.";
#endif

/*
 * Defines
 */

#ifndef M_PI
#define M_PI            3.14159265358979323846
#endif

#define NUMPOINTS 360
#define NUMSETS 11 

/*
 * Globals
 */
extern XtAppContext	    app_context;
extern Widget           my_graph;
extern XrtDataHandle    polar_data;
extern float 			x[NUMPOINTS];
extern float 			y[NUMPOINTS];
extern XtIntervalId		timer;
extern int 				sweep_point;
extern int 				sweep_set;
extern float			factor;
