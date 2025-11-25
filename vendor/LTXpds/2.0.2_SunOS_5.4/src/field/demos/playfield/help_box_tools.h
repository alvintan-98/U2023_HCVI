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
#ifndef _HELP_BOX_TOOLS_H
#define _HELP_BOX_TOOLS_H

#if defined(NDEBUG) && defined(_HELP_BOX_TOOLS_C)
static char sccsid_h[] = "@(#)help_box_tools.h	2.7 00/05/19 KL Group Inc.";
#endif

#include <Xm/Xm.h>

#define EMPTY_HELP                        (XtPointer)0
#define SWITCH_TO_HELP                    (XtPointer)1

#define BACKGROUND_HELP                   (XtPointer)2
#define FOREGROUND_HELP                   (XtPointer)3
#define ERROR_BACKGROUND_HELP             (XtPointer)4
#define ERROR_FOREGROUND_HELP             (XtPointer)5

#define MIN_VALUE_HELP                    (XtPointer)6
#define MAX_VALUE_HELP                    (XtPointer)7
#define DEF_VALUE_HELP                    (XtPointer)8

#define ERROR_STRING_HELP                 (XtPointer)9

#define INT_EDIT_FORMAT_HELP              (XtPointer)10
#define INT_DISPLAY_FORMAT_HELP           (XtPointer)11

#define STRING_MASK_HELP                  (XtPointer)12
#define STRING_MATCH_MASK_HELP            (XtPointer)13  
#define STRING_VALID_CHARS_HELP           (XtPointer)14
#define STRING_INVALID_CHARS_HELP         (XtPointer)15
#define STRING_MAXLEN_HELP                (XtPointer)16

#define FLOAT_EDIT_FORMAT_HELP            (XtPointer)17
#define FLOAT_DISPLAY_FORMAT_HELP         (XtPointer)18
#define FLOAT_NUM_DECIMAL_PLACES_HELP     (XtPointer)19

#define CURRENCY_EDIT_FORMAT_HELP         (XtPointer)17    /*same as float*/
#define CURRENCY_DISPLAY_FORMAT_HELP      (XtPointer)18    /*same as float*/
#define CURRENCY_NUM_DECIMAL_PLACES_HELP  (XtPointer)20

#define DATE_ENTER_FORMAT_LIST_HELP       (XtPointer)21
#define DATE_DISPLAY_FORMAT_STRING_HELP   (XtPointer)22
#define DATE_MILLENIUM_THRESHOLD_HELP     (XtPointer)23

#define VALUES_HELP						  (XtPointer)24
#define INTERNAL_VALUES_HELP			  (XtPointer)25

#ifndef _NO_PROTO
void CreateHelpBox(Widget parent, Widget *help_frame);

void ClearHelpLabel();
void SetHelp(XtPointer help_value); 

void HelpEnterCB(Widget w, XtPointer client_data, XtPointer call_data);

#else
void CreateHelpBox();

void ClearHelpLabel();
void SetHelp(); 

void HelpEnterCB();
#endif /*NO PROTO*/

#endif /*_HELP_BOX_TOOLS_H*/
