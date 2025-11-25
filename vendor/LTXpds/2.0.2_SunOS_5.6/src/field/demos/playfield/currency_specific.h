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
#ifndef _CURRENCY_SPECIFIC_H
#define _CURRENCY_SPECIFIC_H

#ifdef _CURRENCY_SPECIFIC_C
static char sccsid_h[] = "@(#)currency_specific.h	2.8 00/05/01 KL Group Inc.";
#endif

#include <Xm/Xm.h>

typedef struct{
  Widget edit_format;
  Widget display_format;
  Widget num_decimal_places;
  Widget leading_zero;
}SpecificCurrencyWidgetsStruct;


#ifndef _NO_PROTO
void SetupCurrencyPage(Widget form);

XtArgVal GetCurrencyMainWidgetResource(char *resourceToSet, int num_bytes);
void     SetCurrencyMainWidgetResource(char *resourceToSet,
									   XtArgVal value,
									   int num_bytes);

void ToggleCurrencyEnterCB();
void ToggleCurrencyExitCB();
void ToggleCurrencyValidateCB();
void ToggleCurrencyErrorCB();
void ToggleCurrencyConversionCB();
void ToggleCurrencyCompletionCB();

void UpdateCurrencyFormatBox();
void UpdateCurrencyValidationBox();

void SaveCurrencyPage(String fname, Widget w);
Boolean GetCurrencyVerbosity();

#else
void SetupCurrencyPage();

void SetCurrencyMainWidgetStringValue();
XtArgVal GetCurrencyMainWidgetResource();
void     SetCurrencyMainWidgetResource();

void ToggleCurrencyEnterCB();
void ToggleCurrencyExitCB();
void ToggleCurrencyValidateCB();
void ToggleCurrencyErrorCB();
void ToggleCurrencyConversionCB();
void ToggleCurrencyCompletionCB();

void UpdateCurrencyFormatBox();
void UpdateCurrencyValidationBox();

void SaveCurrencyPage();
Boolean GetCurrencyVerbosity();
#endif /*NO PROTO*/


#endif /*_CURRENCY_SPECIFIC_H*/
