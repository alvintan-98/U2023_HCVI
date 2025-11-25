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

#ifndef _validate_h
#define _validate_h

#ifdef VALIDATE_C
#ifdef NDEBUG
static char sccsid_h[] = "@(#)validate.h	4.14	00/03/22	KL Group Inc.";
#endif
#endif

#if defined(__cplusplus)
extern "C" {
#endif

#ifdef _NO_PROTO
extern Boolean MtCheckIsBoolean();
extern Boolean MtCheckIsCurrency();
extern Boolean MtCheckIsEmpty();
extern Boolean MtCheckIsFloat();
extern Boolean MtCheckIsInt();
extern void MtCvtStringToUpperCB();
extern Boolean MtCheckIsStockPrice();
extern void MtCvtFloatToStockPrice();
#else
extern Boolean MtCheckIsBoolean(String string, Boolean *value);
extern Boolean MtCheckIsCurrency(String string, String pos_format,
								 String neg_format, String str_value,
								 float *value);
extern Boolean MtCheckIsEmpty(String string);
extern Boolean MtCheckIsFloat(String string, float *value);
extern Boolean MtCheckIsInt(String string, int *value);
extern void MtCvtStringToUpperCB(Widget w, XtPointer data, XtPointer cbs);
extern Boolean MtCheckIsStockPrice(String string, Boolean plus,
								   String str_value, float *value);
extern void MtCvtFloatToStockPrice(float value, Boolean plus, String string);
#endif

#if defined(__cplusplus)
}
#endif

#endif
