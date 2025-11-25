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
#ifndef _VALIDATION_BOX_H
#define _VALIDATION_BOX_H

#if defined(NDEBUG) && defined(_VALIDATION_BOX_C)
static char sccsid_h[] = "@(#)validation_box.h	2.5 00/05/19 KL Group Inc.";
#endif

#include <Xm/Xm.h>

#ifndef _NO_PROTO

Widget
CreateIntValidationBox(String lead_name,
					   Widget parent,
					   Widget *min_field,
					   Widget *max_field,
					   Widget *def_value_field,
					   Widget *allow_null_field);
Widget
CreateStringValidationBox(String lead_name,
						  Widget parent,
						  Widget *min_field,
						  Widget *max_field,
						  Widget *def_value_field,
						  Widget *allow_null_field,
						  Widget *mask,
						  Widget *match_mask);
Widget
CreateCurrencyValidationBox(String lead_name,
							Widget parent,
							Widget *min_field,
							Widget *max_field,
							Widget *def_value_field,
							Widget *allow_null_field);

Widget
CreateFloatValidationBox(String lead_name,
						 Widget parent,
						 Widget *min_field,
						 Widget *max_field,
						 Widget *def_value_field,
						 Widget *allow_null_field);
						
Widget
CreateDateValidationBox(String lead_name,
						Widget parent,
						Widget *min_field,
						Widget *max_field,
						Widget *def_value_field,
						Widget *allow_null_field);

#else

Widget CreateIntValidationBox();
Widget CreateStringValidationBox();
Widget CreateCurrencyValidationBox();
Widget CreateFloatValidationBox();						
Widget CreateDateValidationBox();

#endif /*NO PROTO*/


#endif /*_VALIDATION_BOX_H*/
