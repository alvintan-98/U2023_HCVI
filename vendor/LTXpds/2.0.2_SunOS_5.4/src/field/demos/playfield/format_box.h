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
#ifndef _FORMAT_BOX_H
#define _FORMAT_BOX_H

#if defined(NDEBUG) && defined(_FORMAT_BOX_C)
static char sccsid_h[] = "@(#)format_box.h	2.10 00/05/19 KL Group Inc.";
#endif

#include <Xm/Xm.h>
#include "page.h"

extern String int_format_picklist[];
extern String string_format_picklist[];
extern String float_format_picklist[];
extern String currency_format_picklist[];


#ifndef _NO_PROTO

Widget CreateIntFormatBox(String lead_name, Widget parent,
						  Widget *edit_format, Widget *display_format);

Widget CreateFloatFormatBox(String lead_name, Widget parent,
							Widget *edit_format,
							Widget *display_format,
							Widget *num_decimal_places,
							Widget *leading_zero);
Widget CreateCurrencyFormatBox(String lead_name, Widget parent,
							   Widget *edit_format,
							   Widget *display_format,
							   Widget *num_decimal_places,
							   Widget *leading_zero);

Widget CreateDateFormatBox(String lead_name, Widget parent,
						   Widget *display_format_string,
						   Widget *enter_format_list);

void   UpdateFormatEnterList(Widget list);

#else

Widget CreateIntFormatBox();
Widget CreateFloatFormatBox();
Widget CreateCurrencyFormatBox();
Widget CreateDateFormatBox();			

void   UpdateFormatEnterList();

#endif

#endif /* _FORMAT_BOX_H */
