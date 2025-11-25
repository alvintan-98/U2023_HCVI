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

#ifndef _misc_h
#define _misc_h

#define XMSTRING(s)		XmStringCreateLtoR(s, XmFONTLIST_DEFAULT_TAG)
#define STREQ(s1, s2)	(s1 && s2 && strcmp(s1, s2) == 0)

#if defined(_MISC_C) && defined(NDEBUG)
static char sccsid_h[] = "@(#)misc.h	3.7	00/03/22	KL Group Inc.";
#else
extern Widget table, toplevel;
extern ButtonItem cellrange_buttons[];
#endif 

#ifndef _NO_PROTO

String getTime(void);
Boolean GetSelectedRange(int position, XrtTblRange *range);
void    set_watch(Boolean set, Widget w);
Boolean CvtStringToColumn(String string, int *value);
Boolean CvtStringToRow(String string, int *value);
void    checkIsCurrencyCB(Widget table, XtPointer call_data,
						XrtTblValidateCellCallbackStruct *cbs);

#else

String getTime();
Boolean GetSelectedRange();
void    set_watch();
Boolean CvtStringToColumn();
Boolean CvtStringToRow();
void    checkIsCurrencyCB();

#endif

#define ROW			1
#define COLUMN		2
#define TABLE		1
#define SELECTED	2
#define NONE		0
#define DATE		-1
#define SUM			1
#define SUMCOLUMN	999

#define TYPE_CURRENCY	(XRTTBL_TYPE_LAST + 1)

#endif	/* _misc_h */
