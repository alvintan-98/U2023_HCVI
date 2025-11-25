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
#ifndef _FORM_LAYOUT_H
#define _FORM_LAYOUT_H

#if defined(NDEBUG) && defined(_FORM_LAYOUT_C)
static char sccsid_h[] = "@(#)form_layout.h	2.5 00/05/19 KL Group Inc.";
#endif


#ifndef _NO_PROTO
void CreateFormLayout(String lead_name,
					  Widget form,
					  Widget *widget_form,
					  Widget *resource_form,
					  Widget *common_res_container,
					  Widget *specific_res_container,
					  Widget *callbacks_container,
					  Widget *callback_info_container);
#else
void CreateFormLayout();
#endif /*NO PROTO*/

#endif /*_FORM_LAYOUT_H*/
