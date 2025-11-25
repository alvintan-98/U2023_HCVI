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
#ifndef _INT_SPECIFIC_H
#define _INT_SPECIFIC_H

#if defined(NDEBUG) && defined(_INT_SPECIFIC_C)
static char sccsid_h[] = "@(#)int_specific.h	2.10 00/05/19 KL Group Inc.";
#endif

#include <Xm/Xm.h>


typedef struct{
  Widget edit_format;
  Widget display_format;
} SpecificIntWidgetsStruct;

#ifndef _NO_PROTO

void     SetIntMainWidgetStringValue(char *resourceToSet, XtArgVal value);
void     SetIntMainWidgetResource(char *resourceToSet, XtArgVal value);
XtArgVal GetIntMainWidgetResource(char *resourceToSet);
Widget   GetIntMainWidget(void);
void     SetupIntPage(Widget form);

void ToggleIntEnterCB();
void ToggleIntExitCB();
void ToggleIntValidateCB();
void ToggleIntErrorCB();
void ToggleIntConversionCB();
void ToggleIntCompletionCB();

void UpdateIntFormatBox();
void UpdateIntValidationBox();

void SaveIntPage(String fname, Widget w);

Boolean GetIntVerbosity();
#else
void     SetIntMainWidgetStringValue();
void     SetIntMainWidgetResource();
XtArgVal GetIntMainWidgetResource();
Widget   GetIntMainWidget();
void     SetupIntPage();

void ToggleIntEnterCB();
void ToggleIntExitCB();
void ToggleIntValidateCB();
void ToggleIntErrorCB();
void ToggleIntConversionCB();
void ToggleIntCompletionCB();

void UpdateIntFormatBox();
void UpdateIntValidationBox();

void SaveIntPage();

Boolean GetIntVerbosity();

#endif /*NO PROTO*/

#endif /*_INT_SPECIFIC_STUFF_H*/
