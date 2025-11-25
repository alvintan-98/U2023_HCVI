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
#ifndef _DATE_SPECIFIC_H
#define _DATE_SPECIFIC_H

#if defined(NDEBUG) && defined(_DATE_SPECIFIC_C)
static char sccsid_h[] = "@(#)date_specific.h	2.9 00/05/19 KL Group Inc.";
#endif

#include <Xm/Xm.h>

typedef struct{
  Widget display_format_string;
  Widget enter_format_list;
  Widget millenium_threshold;
} SpecificDateWidgetsStruct;

#ifndef _NO_PROTO
void     SetupDatePage(Widget form);

void     SetDateMainWidgetStringValue(char *resourceToSet, XtArgVal value);
void  	 SetDateMainWidgetResource(char *resourceToSet, XtArgVal value);
XtArgVal GetDateMainWidgetResource(char *resourceToSet);
Widget   GetDateMainWidget(void);

void ToggleDateEnterCB();
void ToggleDateExitCB();
void ToggleDateValidateCB();
void ToggleDateErrorCB();
void ToggleDateConversionCB();
void ToggleDateCompletionCB();

void UpdateDateFormatBox();
void UpdateDateValidationBox();

void SaveDatePage(String fname, Widget w);
Boolean GetDateVerbosity();

#else

void     SetupDatePage();

void     SetDateMainWidgetStringValue();
void  	 SetDateMainWidgetResource();
XtArgVal GetDateMainWidgetResource();
Widget   GetDateMainWidget();

void ToggleDateEnterCB();
void ToggleDateExitCB();
void ToggleDateValidateCB();
void ToggleDateErrorCB();
void ToggleDateConversionCB();
void ToggleDateCompletionCB();

void UpdateDateFormatBox();
void UpdateDateValidationBox();

void SaveDatePage();
Boolean GetDateVerbosity();
#endif /*NO PROTO*/

#endif /*_DATE_SPECIFIC_C*/
