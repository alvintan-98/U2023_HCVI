/****************************************************************************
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
#ifndef _VALUES_BOX_H
#define _VALUES_BOX_H

#if defined(NDEBUG) && defined(_VALUES_BOX_C)
static char sccsid_h[] = "@(#)values_box.h	1.3 00/05/19 KL Group Inc.";
#endif

#include <Xm/Xm.h>

#ifndef _NO_PROTO

Widget
CreateIntValuesBox(String lead_name, 
				   Widget parent,
				   Widget *value_field, 
				   Widget *internal_value_field,
				   Widget *def_values_field);

Widget
CreateStringValuesBox(String lead_name, 
				   	  Widget parent,
				      Widget *value_field, 
				      Widget *internal_value_field,
				      Widget *def_values_field);


Widget
CreateCurrencyValuesBox(String lead_name, 
				   	    Widget parent,
				        Widget *value_field, 
				        Widget *internal_value_field,
				        Widget *def_values_field);

Widget
CreateFloatValuesBox(String lead_name, 
			   	     Widget parent,
			         Widget *value_field, 
			         Widget *internal_value_field,
			         Widget *def_values_field);

Widget
CreateDateValuesBox(String lead_name, 
			   	    Widget parent,
			        Widget *value_field, 
			        Widget *internal_value_field,
			        Widget *def_values_field,
					Widget *millenium_threshold);

#else

Widget CreateIntValuesBox();
Widget CreateStringValuesBox();
Widget CreateCurrencyVaulesBox();
Widget CreateFloatValuesBox();
Widget CreateDateValuesBox();

#endif /* NO PROTO*/

#endif /*_VALUES_BOX_H*/
