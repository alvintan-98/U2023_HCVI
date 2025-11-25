/******************************************************************************
*
* Copyright (c) 2000, KL GROUP INC.  All Rights Reserved.
* http://www.klgroup.com
*
* This software is the confidential and proprietary information of KL
* Group, Inc. ("Confidential Information").  You shall not disclose such
* Confidential Information and shall use it only in accordance with the
* terms of the license agreement you entered into with KL Group.
*
* KL GROUP MAKES NO REPRESENTATIONS OR WARRANTIES ABOUT THE SUITABILITY
* OF THE SOFTWARE, EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED
* TO THE IMPLIED WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR
* PURPOSE, OR NON-INFRINGEMENT. KL GROUP SHALL NOT BE LIABLE FOR ANY
* DAMAGES SUFFERED BY LICENSEE AS A RESULT OF USING, MODIFYING OR
* DISTRIBUTING THIS SOFTWARE OR ITS DERIVATIVES.
*
******************************************************************************/

#ifndef _XrtGearString_h_
#define _XrtGearString_h_

#include <Xm/XrtGear.h>

#if defined(NDEBUG) && defined(_XrtGearString_c_)
static char	sccsid_h[] = "@(#)XrtGearString.h	4.2	00/03/21	KL Group Inc.";
#endif

#ifndef _XrtGearString_c_
extern XrtGearObjectClass XrtGearCharStringObjectClass;
extern XrtGearObjectClass XrtGearXmStringObjectClass;
extern XrtGearObjectClass XrtGearIconStringObjectClass;
#endif

/* 
 * Prototypes
 */

#if defined(__cplusplus)
extern "C" {
#endif

extern int XrtGearStringCompare(
#ifndef _NO_PROTO
    XrtGearObject string1_object, XrtGearObject string2_object
#endif
);

extern XrtGearObject XrtGearStringCopy(
#ifndef _NO_PROTO
	XrtGearObject string_object
#endif
);

extern XrtGearObject XrtGearStringCreate(
#ifndef _NO_PROTO
    XrtGearObjectClass object_class, XtPointer value
#endif
);

extern XrtGearObject XrtGearStringCreateCharString(
#ifndef _NO_PROTO
    String char_string
#endif
);

extern XrtGearObject XrtGearStringCreateXmString(
#ifndef _NO_PROTO
    XmString xm_string
#endif
);

extern XrtGearObject XrtGearStringCreateIconString(
#ifndef _NO_PROTO
   	XrtGearIcon *icon_string
#endif
);

extern void XrtGearStringDestroy(
#ifndef _NO_PROTO
    XrtGearObject string_object
#endif
);

extern XtPointer XrtGearStringGetValue(
#ifndef _NO_PROTO
    XrtGearObject string_object
#endif
);

extern Boolean XrtGearStringIsCharString(
#ifndef _NO_PROTO
    XrtGearObject string_object
#endif
);

extern Boolean XrtGearStringIsXmString(
#ifndef _NO_PROTO
    XrtGearObject string_object
#endif
);

extern Boolean XrtGearStringIsIconString(
#ifndef _NO_PROTO
    XrtGearObject string_object
#endif
);

extern void XrtGearStringSetValue(
#ifndef _NO_PROTO
    XrtGearObject str_obj, XtPointer value
#endif
);

#if defined(__cplusplus)
}
#endif

#endif /* _XrtGearString_h_ */
