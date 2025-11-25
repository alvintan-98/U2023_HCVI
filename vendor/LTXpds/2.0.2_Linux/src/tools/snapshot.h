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

#ifndef _SNAPSHOT_H
#define _SNAPSHOT_H

#ifdef _SNAPSHOT_C
#ifdef NDEBUG
static char	sccsid_h[] = "@(#)snapshot.h	1.11	00/03/22	KL Group Inc.";
#endif
#endif

#if defined(__cplusplus)
extern "C" {
#endif

extern Widget MtGearCreatePrintPixmapPage(
#ifndef _NO_PROTO
	Widget parent, String title, Pixmap pixmap
#endif
);

extern Widget MtGearCreatePrintWidgetPage(
#ifndef _NO_PROTO
	Widget parent, String title, Widget widget
#endif
);

void
MtGearShowPrintPixmapDialog(
#ifndef _NO_PROTO
	Widget parent, Pixmap pixmap, String title
#endif
);

#if defined(__cplusplus)
}
#endif

#endif /* _SNAPSHOT_H */
