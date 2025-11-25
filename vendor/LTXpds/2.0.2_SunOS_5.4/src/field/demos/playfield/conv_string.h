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

#ifndef _CONV_STRING_H
#define _CONV_STRING_H

#if defined(NDEBUG) && defined(_CONV_STRING_C)
static char sccsid_h[] = "@(#)conv_string.h	2.5 00/05/19 KL Group Inc.";
#endif

#include <Xm/Xm.h>
#include <Xm/XrtField.h>

#ifndef _NO_PROTO
String ConvertXrtFldAction(XrtFldAction action);
#else
String ConvertXrtFldAction();
#endif /*NO PROTO*/

#ifndef _NO_PROTO
String ConvertXrtFldError(XrtFldError error);
#else
String ConvertXrtFldError();
#endif /*NO PROTO*/

#ifndef _NO_PROTO
String ConvertXrtFldReason(XrtFldReason reason);
#else
String ConvertXrtFldReason();
#endif /*NO PROTO*/

#ifndef _NO_PROTO
String ConvertXrtFldTextReason(int text_reason);
#else
String ConvertXrtFldTextReason();
#endif /*NO PROTO*/

#ifndef _NO_PROTO
String ConvertBoolean(Boolean bool);
#else
String ConvertBoolean();
#endif /*NO PROTO*/

#endif /* _CONV_STRING_H */
