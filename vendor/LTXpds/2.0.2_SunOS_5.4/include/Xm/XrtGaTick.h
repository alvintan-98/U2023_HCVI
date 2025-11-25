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

#ifndef XRTGATICK_H
#define XRTGATICK_H

/** \file XrtGaTick.h
 * Public header file for XrtGaTick object.
 * \version 1.8
 * \date 00/03/21
 * \author KL Group Inc.
 *
 * <A HREF="http://www.klgroup.com">http://www.klgroup.com<A>
 */

#if defined(XRTGATICK_C) && defined(NDEBUG)
static char	sccsid_h[] = "@(#)XrtGaTick.h	1.8	00/03/21	KL Group Inc.";
#endif

/**
 * Externally visible reference to the XrtGaTick object class.
 */
externalref WidgetClass xmXrtGaTickObjectClass;

/**
 * Forward reference to the XrtGaTick object class.
 * See XrtGaTickP.h for more details.
 */
typedef struct _XmXrtGaTickClassRec * XmXrtGaTickObjectClass;
/**
 * Forward reference to the XrtGaTick object part.
 * See XrtGaTickP.h for more details.
 */
typedef struct _XmXrtGaTickRec      * XmXrtGaTickObject;

#ifndef XmIsXrtGaTick
/**
 * Macro that will return True is \c w is an XrtGaTick object or a subclass
 * of an XrtGaTick object.
 */
#define XmIsXrtGaTick(w) \
		(XtIsObject(w) && XtIsSubclass(w, xmXrtGaTickObjectClass))
#endif /* XmIsXrtGaTick */

/*		
 * Include the global library header. It has all the resources definitions and
 * structure definitions.
 */
#ifndef XRTGD_H
#include "XrtGauge.h"
#endif

		
/*		
 * Here are the public API functions for this object. They must be _fully_
 * documented.
 */
#if defined(__cplusplus)
extern "C" {
#endif

/**
 * Standard Motif style function to create an XrtGaTick object.
 * @param parent The parent of the XrtGaTick object to be created
 * @param name The name to give the newly created XrtGaTick object
 * @param arglist List of XrtArgVal resource/value pairs to provide to XrtGaTick
 *                on creation. This can be NULL
 * @param argcount Number of elements in \c arglist
 * @return The newly created XrtGaTick object or NULL if the object could not be
 *         created.
 */
Widget
XmCreateXrtGaTick(
#ifndef _NO_PROTO	
	Widget parent, char *name, ArgList arglist, Cardinal argcount
#endif
);

#if defined(__cplusplus)
}
#endif

#endif /* XRTGATICK_H */

