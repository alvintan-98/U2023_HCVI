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
#ifndef _TOGGLE_BTNS_H
#define _TOGGLE_BTNS_H

#if defined(NDEBUG) && defined(_TOGGLE_BTNS_C)
static char sccsid_h[] = "@(#)toggleBtns.h	2.5 00/05/19 KL Group Inc.";
#endif


#include <Xm/Xm.h>

#ifndef _NO_PROTO
void toggleIntCB(Widget w,      XtPointer client_data, XtPointer call_data);
void toggleStringCB(Widget w,   XtPointer client_data, XtPointer call_data);
void toggleFloatCB(Widget w,    XtPointer client_data, XtPointer call_data);
void toggleCurrencyCB(Widget w, XtPointer client_data, XtPointer call_data);
void toggleDateCB(Widget w,     XtPointer client_data, XtPointer call_data);
#else
void toggleIntCB();
void toggleStringCB();
void toggleFloatCB();
void toggleCurrencyCB();
void toggleDateCB();
#endif /* NO PROTO */

#endif /*_TOGGLE_BTNS_H*/
