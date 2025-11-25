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

#ifndef _about_gauge_h
#define _about_gauge_h

#ifdef ABOUT_GAUGE_C
#ifdef NDEBUG
static char sccsid_h[] = "@(#)about_gauge.h	1.3     00/03/22     KL Group Inc.";
#endif
#endif

#if defined(__cplusplus)
extern "C" {
#endif

#ifdef _NO_PROTO
extern Widget MtGaugeCreateAboutPage();
#else
extern Widget MtGaugeCreateAboutPage(Widget parent, String title, XtPointer data);
#endif

#ifdef _NO_PROTO
extern void	MtShowGaugeAboutDialog();
#else
extern void	MtShowGaugeAboutDialog(Widget parent, String msg[]);
#endif

#if defined(__cplusplus)
}
#endif

#endif	/* _about_gauge_h */
