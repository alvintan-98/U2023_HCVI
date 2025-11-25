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
#ifndef _FLOAT_SPECIFIC_H
#define _FLOAT_SPECIFIC_H

#ifdef _FLOAT_SPECIFIC_C
static char sccsid_h[] = "@(#)float_specific.h	2.8 00/05/01 KL Group Inc.";
#endif

#include <Xm/Xm.h>

typedef struct{
  Widget edit_format;
  Widget display_format;
  Widget num_decimal_places;
  Widget leading_zero;
}SpecificFloatWidgetsStruct;

#ifndef _NO_PROTO
void SetupFloatPage(Widget form);

void SetFloatMainWidgetStringValue(char *resourceToSet, XtArgVal value);
XtArgVal GetFloatMainWidgetResource(char *resourceToSet, int num_bytes);
void     SetFloatMainWidgetResource(char *resourceToSet,
									XtArgVal value,
									int num_bytes);

void ToggleFloatEnterCB();
void ToggleFloatExitCB();
void ToggleFloatValidateCB();
void ToggleFloatErrorCB();
void ToggleFloatConversionCB();
void ToggleFloatCompletionCB();

void UpdateFloatFormatBox();
void UpdateFloatValidationBox();

void SaveFloatPage(String fname, Widget w);
Boolean GetFloatVerbosity();

#else

void SetupFloatPage();

void SetFloatMainWidgetStringValue();
XtArgVal GetFloatMainWidgetResource();
void     SetFloatMainWidgetResource();

void ToggleFloatEnterCB();
void ToggleFloatExitCB();
void ToggleFloatValidateCB();
void ToggleFloatErrorCB();
void ToggleFloatConversionCB();
void ToggleFloatCompletionCB();

void UpdateFloatFormatBox();
void UpdateFloatValidationBox();

void SaveFloatPage();
Boolean GetFloatVerbosity();

#endif /*NO PROTO*/

#endif /*_FLOAT_SPECIFIC_H*/
