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

#ifndef _VIEW_H
#define _VIEW_H

#if defined(_VIEW_C) && defined(NDEBUG)
static char	sccsid_h[] = "@(#)view.h	5.3	00/03/22	KL Group Inc.";
#endif


#define ICON_LIBRARY "library"
#define ICON_BROWSER "browser"

#define CACHE_PIXMAPS "CachePixmaps"

#define NUM_COLUMNS  5
#define LABEL_COLUMN 0
#define TEXT_COLUMN  2
#define COLUMN_WIDTH 64

#ifdef __VMS
#	define DIR_FORMAT  "XRTHOME:[icons.%s.%s]"
#else /* UNIX */
#	define DIR_FORMAT "$XRTHOME/icons/%s/%s"
#endif


extern Widget createView(
#ifndef _NO_PROTO
	Widget parent, Widget *container
#endif
);

extern void infoCB(
#ifndef _NO_PROTO
    Widget w, XtPointer client_data, XtPointer call_data
#endif
);

extern void loadViewCB(
#ifndef _NO_PROTO
    Widget w, XtPointer client_data, XtPointer call_data
#endif
);

extern void freePixmaps(
#ifndef _NO_PROTO
    Widget table
#endif
);


#endif /* _VIEW_H */
