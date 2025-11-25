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
#ifndef _PAGE_H
#define _PAGE_H

#ifdef _PAGE_C
static char sccsid_h[] = "@(#)page.h	2.9 00/04/25 KL Group Inc.";
#endif

#include <Xm/Xm.h>
#include "int_specific.h"
#include "string_specific.h"
#include "float_specific.h"
#include "currency_specific.h"
#include "date_specific.h"


/* Setup Function definition.  Takes a form widget.
 * This function will create all the children widgets of
 * the form widget for a specific page.
 */
#ifndef _NO_PROTO
typedef void (*SetupFunction)(Widget);
#else
typedef void (*SetupFunction)();
#endif

typedef struct{
  Widget val_min;
  Widget val_max;
  Widget val_def_value;
  Widget val_allow_null;
}ValidationWidgetsStruct;

typedef struct{
  Widget value;
  Widget internal_value;
  Widget default_value;
  Widget millenium_threshold;
}ValuesWidgetStruct;

typedef union{
  SpecificIntWidgetsStruct    specific_int;
  SpecificStringWidgetsStruct specific_string;
  SpecificDateWidgetsStruct   specific_date;
  SpecificFloatWidgetsStruct  specific_float;
  SpecificCurrencyWidgetsStruct specific_currency;
}SpecificWidgetsUnion;

typedef struct{
  ValidationWidgetsStruct val_widgets;
  ValuesWidgetStruct	  values_widgets;
  SpecificWidgetsUnion    specific_widgets;
  Widget                  callback_info_field;
  Widget                  verbose_cb_toggle;
}AllWidgetsStruct;

typedef struct{
  /* Form which holds the commonResForm, specificResForm,
   * commonActionsForm, and callbacksForm
   */
  Widget         widgets_and_resources_form;
  SetupFunction  setup_function;
}PageType;


typedef enum{
  FLD_INVALID = -1,
  FLD_INT = 0,  /* MUST start at 0 because we use these values to
				 * index the pageList array */
  FLD_STRING,
  FLD_FLOAT,
  FLD_CURRENCY,
  FLD_DATE
}FIELD_TYPE;


#ifndef _NO_PROTO

/* Create the unmanaged pageList[fld_type].widgets_and_resources_form
 * page.
 * Return the widget that we created
 */
Widget   CreateUnmanagedPage(WidgetClass widgetClass, Widget parent,
							 FIELD_TYPE fld_type);

/* We pass in the toplevel shell because we do some funky stuff
 * to resize the window.  If we didn't pass it in then we
 * would have lots of flickering as we switch pages because
 * we unmanage the page and then manage another page
 */
void     SwitchPageTo(FIELD_TYPE fld_type, Widget toplevel);

void     SetMainTypeWidgetResource(FIELD_TYPE type,
								   char *resourceToSet, XtArgVal value,
								   int num_bytes);
void     SetMainWidgetResource(char *resourceToSet, XtArgVal value,
							   int num_bytes);
XtArgVal GetMainWidgetResource(char *resourceToGet, int num_bytes);

FIELD_TYPE GetCurrentPage(void);

void ToggleEnterCB();
void ToggleExitCB();
void ToggleValidateCB();
void ToggleErrorCB();
void ToggleConversionCB();
void ToggleCompletionCB();

void UpdateAllPages();
void UpdatePage(FIELD_TYPE fld_type);
void UpdateIntPage();
void UpdateStringPage();
void UpdateFloatPage();
void UpdateCurrencyPage();
void UpdateDatePage();

void SavePage(String fname, Widget w);

Boolean GetVerbosity();
#else

Widget   CreateUnmanagedPage();

void     SwitchPageTo();

void     SetMainTypeWidgetResource();
void     SetMainWidgetResource();
XtArgVal GetMainWidgetResource();

FIELD_TYPE GetCurrentPage();

void ToggleEnterCB();
void ToggleExitCB();
void ToggleValidateCB();
void ToggleErrorCB();
void ToggleConversionCB();
void ToggleCompletionCB();

void UpdateAllPages();
void UpdatePage();
void UpdateIntPage();
void UpdateStringPage();
void UpdateFloatPage();
void UpdateCurrencyPage();
void UpdateDatePage();

void SavePage();
Boolean GetVerbosity();

#endif /*NO PROTO*/

#endif /*_PAGE_H*/
