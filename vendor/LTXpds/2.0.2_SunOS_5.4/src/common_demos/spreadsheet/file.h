/******************************************************************************
*
* Copyright (c) 1998, KL GROUP INC.  All Rights Reserved.
* http://www.klg.com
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

#if defined(_FILE_C) && defined(NDEBUG)
static char sccsid_h[] = "@(#)file.h	3.8	00/03/22	KL Group Inc.";
#else
extern MenuItem file_menu[];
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

extern void save_sylkCB(
#ifndef _NO_PROTO
Widget w
#endif
);

extern void printCB(
#ifndef _NO_PROTO
Widget w
#endif
);

extern void exitCB(
#ifndef _NO_PROTO
void
#endif
);

