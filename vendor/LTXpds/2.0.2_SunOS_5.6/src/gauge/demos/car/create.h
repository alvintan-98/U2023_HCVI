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
#define _CREATE_H

#ifdef _CREATE_C
static char sccsid_h[] = "@(#)create.h	1.3 00/03/22       KL Group Inc.";
#endif
     
XtAppContext app_context;

#ifndef _NO_PROTO
void CreateTachometer(Widget parent);
#else
void CreateTachometer();
#endif

#ifndef _NO_PROTO
void CreateGearBox(Widget parent);
#else
void CreateGearBox();
#endif

#ifndef _NO_PROTO
void CreateSpeedometer(Widget parent);
#else
void CreateSpeedometer();
#endif

#ifndef _NO_PROTO
void CreateLEDSpeedometer(Widget parent);
#else
void CreateLEDSpeedometer();
#endif

#ifndef _NO_PROTO
void CreateOilTemp_BatteryScale(Widget parent);
#else
void CreateOilTemp_BatteryScale();
#endif

#ifndef _NO_PROTO
void CreateOil_GasDial(Widget parent);
#else
void CreateOil_GasDial();
#endif

#ifndef _NO_PROTO
void CreateLightDial(Widget parent);
#else
void CreateLightDial();
#endif

#ifndef _NO_PROTO
void CreateSignals(Widget parent);
#else
void CreateSignals();
#endif


