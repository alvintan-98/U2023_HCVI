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

#ifndef _CALLBACKS_H
#define _CALLBACKS_H

#if defined(NDEBUG) && defined(_CALLBACKS_C)
static char sccsid_h[] = "@(#)callbacks.h	2.10 00/05/19 KL Group Inc.";
#endif


#include <Xm/Xm.h>
#include "page.h"

#ifndef _NO_PROTO
void CreateCallbackInfo(String lead_name, Widget parent,
				   Widget *cb_info_field, Widget *toggle_btn);
Boolean CreateFile(String fname);
void    WriteFile(String write_string);
void    CloseFile(void);

void display_enterCB(Widget *cb_info, XrtFldEnterCallbackStruct *cbs);
void display_exitCB(Widget *cb_info,  XrtFldExitCallbackStruct  *cbs);
void display_validateCB(Widget *cb_info, XrtFldValidateCallbackStruct *cbs); 
void display_errorCB(Widget *cb_info, XrtFldErrorCallbackStruct *cbs);
void display_conversionCB(Widget *cb_info, XrtFldConvertCallbackStruct 
						  *cbs);
void display_completionCB(Widget *cb_info,
						  XrtFldCompleteCallbackStruct *cbs);


void CreateDateCallbackToggle(String lead_name,
							  Widget parent,
							  Widget *toggle_enter,
							  Widget *toggle_exit,
							  Widget *toggle_validate,
							  Widget *toggle_error,
							  Widget *toggle_complete,
							  Widget *toggle_convert);

void CreateIntCallbackToggle(String lead_name,
							 Widget parent,
							 Widget *toggle_enter,
							 Widget *toggle_exit,
							 Widget *toggle_validate,
							 Widget *toggle_error,
							 Widget *toggle_complete,
							 Widget *toggle_convert);

void CreateStringCallbackToggle(String lead_name,
								Widget parent,
								Widget *toggle_enter,
								Widget *toggle_exit,
								Widget *toggle_validate,
								Widget *toggle_error,
								Widget *toggle_complete,
								Widget *toggle_convert);

void CreateCurrencyCallbackToggle(String lead_name,
								  Widget parent,
								  Widget *toggle_enter,
								  Widget *toggle_exit,
								  Widget *toggle_validate,
								  Widget *toggle_error,
								  Widget *toggle_complete,
								  Widget *toggle_convert);

void CreateFloatCallbackToggle(String lead_name,
							   Widget parent,
							   Widget *toggle_enter,
							   Widget *toggle_exit,
							   Widget *toggle_validate,
							   Widget *toggle_error,
							   Widget *toggle_complete,
							   Widget *toggle_convert);
#else

void  CreateCallbackInfo();
Boolean CreateFile();
void    WriteFile();
void    CloseFile();

void display_enterCB();
void display_exitCB();
void display_validateCB(); 
void display_errorCB();
void display_conversionCB();
void display_completionCB();

void CreateDateCallbackToggle();
void CreateIntCallbackToggle();
void CreateStringCallbackToggle();
void CreateCurrencyCallbackToggle();
void CreateFloatCallbackToggle();
#endif /*NO PROTO */

#endif /* _CALLBACKS_H*/
