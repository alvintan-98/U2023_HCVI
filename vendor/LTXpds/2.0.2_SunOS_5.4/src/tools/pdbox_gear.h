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

#ifndef pdbox_gear_h
#define pdbox_gear_h

#ifdef PDBOX_GEAR
#ifdef NDEBUG
static char sccsid_h[] = "@(#)pdbox_gear.h	1.11 00/03/22 KL Group Inc.";
#endif
#endif

#if defined(__cplusplus)
extern "C" {
#endif

extern void
#ifndef _NO_PROTO
MtShowOutlinerPrintDialog(Widget widget_to_print, char * default_printer,
						  char * default_file);
#else
MtShowOutlinerPrintDialog();
#endif

#if defined(__cplusplus)
}
#endif

#endif /* pdbox_gear_h */
