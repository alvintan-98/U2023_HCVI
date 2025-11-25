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
#ifndef _STRING_SPECIFIC_H
#define _STRING_SPECIFIC_H

#if defined(NDEBUG) && defined(_STRING_SPECIFIC_C)
static char sccsid_h[] = "@(#)string_specific.h	2.8 00/05/19 KL Group Inc.";
#endif

#include <Xm/Xm.h>


typedef struct{
  Widget valid_chars;
  Widget invalid_chars;
  Widget fld_mask;
  Widget fld_match_mask;
  Widget max_line_len;
} SpecificStringWidgetsStruct;

#ifndef _NO_PROTO
void     SetupStringPage(Widget form);

void  	 SetStringMainWidgetResource(char *resourceToSet, XtArgVal value);
XtArgVal GetStringMainWidgetResource(char *resourceToSet);
Widget   GetStringMainWidget(void);

void ToggleStringEnterCB();
void ToggleStringExitCB();
void ToggleStringValidateCB();
void ToggleStringErrorCB();
void ToggleStringConversionCB();
void ToggleStringCompletionCB();

void UpdateStringFormatBox();
void UpdateStringValidationBox();
void UpdateStringValidityBox();

void SaveStringPage(String fname, Widget w);
Boolean GetStringVerbosity();

#else
void     SetupStringPage();

void  	 SetStringMainWidgetResource();
XtArgVal GetStringMainWidgetResource();
Widget   GetStringMainWidget();

void ToggleStringEnterCB();
void ToggleStringExitCB();
void ToggleStringValidateCB();
void ToggleStringErrorCB();
void ToggleStringConversionCB();
void ToggleStringCompletionCB();

void UpdateStringFormatBox();
void UpdateStringValidationBox();
void UpdateStringValidityBox();

void SaveStringPage();
Boolean GetStringVerbosity();

#endif /*NO PROTO*/

#endif /*_STRING_SPECIFIC_C*/
