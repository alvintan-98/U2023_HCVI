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

#if defined(UTIL) && defined(NDEBUG)
static char sccsid_h[] = "@(#)util.h	5.3	00/03/22 KL Group Inc.";
#endif

#if NO_LONGER_NEEDED
typedef struct {
	char		*label;
	WidgetClass	*wclass;
	void		(*callback)();
	XtPointer	client_data;
} MenuItem;
extern Widget	build_pulldown_menu();
#endif

#ifndef _NO_PROTO
extern char *	unique_name(void);
extern void		align(Widget column);
#else
extern char *	unique_name();
extern void		align();
#endif
