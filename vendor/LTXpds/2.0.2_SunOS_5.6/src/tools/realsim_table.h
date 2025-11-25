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

#define _REALSIM_H

#ifdef _REALSIM_C
#ifdef NDEBUG
static char sccsid_h[] = "@(#)realsim_table.h	1.12 00/03/22   KL Group Inc.";
#endif
#endif

#if defined(__cplusplus)
extern "C" {
#endif

#ifndef _NO_PROTO
extern void realtimeCB(Widget parent, XtPointer table);
#else
extern void realtimeCB();
#endif

#if defined(__cplusplus)
}
#endif

/*
 *  Realtime simulation for table 
 *  -----------------------------
 *
 *  Creates a dialog which uses timeouts to update the table
 *  in the specified manner at the required rate.
 *
 *  To add to 'play':
 *
 *  in play.c
 *  1. add #include "realsim_table.h"
 *  2. add  
 *     { "Realtime", "Realtime Simulation...", NULL, NULL, NULL, 0, NULL },
 *     to routine_menu
 *  3. add
 *     XtAddCallback(MtGetChild(menubar, "Realtime_button"),XmNactivateCallback,
 *                    realtimeCB, (XtPointer) xrt_widget);
 *     after the table widget has been created and managed
 *
 *  To add to 'spreadsheet':
 *  
 *  in main.c
 *  1. add #include "realsim_table.h"
 *  2. add
 *     MenuItem utils_menu[] = {
 *   { "Realtime", "Realtime Simulation...", NULL, realtimeCB, NULL, 0, NULL },
 *      NULL,
 *     };
 *  3. add
 *      { "Utils", "Utils", NULL, NULL, NULL, 0, utils_menu },
 *     to menu_items
 *  4. add shortcuts:
 *     "! Utils Menu",
 *      "Spreadsheet*.Utils_cascade.mnemonic:                U",
 *      "Spreadsheet*.Realtime_button.accelerator:             Ctrl<Key>R",
 *      "Spreadsheet*.Realtime_button.acceleratorText:         Ctrl+R",
 *
 *
*/
