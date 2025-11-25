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

#define _FILE_H

typedef enum {
	ACTION_AB_DEMO,
	ACTION_AB_XRT_GRAPH,
	ACTION_AB_XRT_3D,
	ACTION_AB_XRT_TABLE,
	ACTION_PRINT_TABLE,
	ACTION_PRINT_GRAPH_POPUP,
	ACTION_PRINT_3D_POPUP,
	ACTION_PRINT_TABLE_POPUP
} Action;

#if defined(_FILE_C) && defined(NDEBUG)
static char sccsid_h[] = "@(#)file.h	5.2   00/03/22 KL Group Inc.";
#endif

#ifndef _FILE_C
extern MenuItem file_menu[];
extern MenuItem help_menu[];
#endif

extern void open_ascii(
#ifndef _NO_PROTO
String file, char delimiter
#endif
);

extern void openCB(
#ifndef _NO_PROTO
Widget w
#endif
);

extern void save_asciiCB(
#ifndef _NO_PROTO
Widget w
#endif
);

extern void printCB(
#ifndef _NO_PROTO
Widget w, int item, XtPointer call_data
#endif
);

extern void exitCB(
#ifndef _NO_PROTO
void
#endif
);

void help_cb(
#ifndef _NO_PROTO
Widget w, int item, XtPointer call_data
#endif
);
