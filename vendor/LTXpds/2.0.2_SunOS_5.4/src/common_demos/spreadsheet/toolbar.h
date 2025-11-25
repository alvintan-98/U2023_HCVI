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

#ifndef _TOOLBAR_H
#define _TOOLBAR_H

#if defined(_TOOLBAR_C) && defined(NDEBUG)
static char toolbar_sccsid_h[] = "@(#)toolbar.h	3.7 00/03/22 KL Group Inc.";
#endif

Widget createToolbar(
#ifndef _NO_PROTO
		Widget parent
#endif
);

#endif /* _TOOLBAR_H */
