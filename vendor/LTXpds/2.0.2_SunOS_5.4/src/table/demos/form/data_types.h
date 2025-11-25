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

#define _DATA_TYPES_H

#if defined(_DATA_TYPES_C) && defined(NDEBUG)
static char sccsid_h[] = "@(#)data_types.h	5.3	00/03/22	KL Group Inc.";
#endif

#define TYPE_PIXMAP	XRTTBL_TYPE_LAST + 1
#define TYPE_PREFIX	XRTTBL_TYPE_LAST + 2
#define TYPE_SEX	XRTTBL_TYPE_LAST + 3
#define TYPE_SIGN   XRTTBL_TYPE_LAST + 4

#define PREFIX_MR	"Mr."
#define PREFIX_MRS	"Mrs."
#define PREFIX_MS	"Ms."
#define PREFIX_MISS "Miss"
#define PREFIX_DR   "Dr."

#define SEX_FEMALE  "Female"
#define SEX_MALE	"Male"
#define SEX_ANDROGYNOUS "Androgenous"

#define SIGN_ARIES			"Aries"
#define SIGN_TAURUS			"Taurus"
#define SIGN_GEMINI			"Gemini"
#define SIGN_CANCER			"Cancer"
#define SIGN_LEO			"Leo"
#define SIGN_VIRGO			"Virgo"
#define SIGN_LIBRA			"Libra"
#define SIGN_SCORPIO		"Scorpio"
#define SIGN_SAGITTARIUS	"Sagittarius"
#define SIGN_CAPRICORN		"Capricorn"
#define SIGN_AQUARIUS		"Aquarius"
#define SIGN_PISCES			"Pisces"

#ifndef _NO_PROTO
void loadPixmap(Widget w, XtPointer call_data,
				XrtTblValidateCellCallbackStruct *cbs);
void checkIsPrefix(Widget w, XtPointer call_data,
				   XrtTblValidateCellCallbackStruct *cbs);
void checkIsSex(Widget w, XtPointer call_data,
				XrtTblValidateCellCallbackStruct *cbs);
void checkIsSign(Widget w, XtPointer call_data,
				XrtTblValidateCellCallbackStruct *cbs);
void data_type_popup_menuCB(Widget table, XtPointer data,
					   XtPointer cbs);
#else
void loadPixmap();
void checkIsPrefix();
void checkIsSex();
void checkIsSign();
void data_type_popup_menuCB();
#endif

#ifndef _DATA_TYPES_C

extern XrtTblDataTypeRoutine datatypes[];

#endif

