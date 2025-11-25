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

#ifndef XRTGATEXT_H
#define XRTGATEXT_H



/** \file XrtGaText.h
 * Public header file for XrtGaText object.
 * \version 1.10
 * \date 00/03/21
 * \author KL Group Inc.
 *
 * <A HREF="http://www.klgroup.com">http://www.klgroup.com<A>
 */

#if defined(XRTGATEXT_C) && defined(NDEBUG)
static char sccsid_h[] = "@(#)XrtGaText.h	1.10   00/03/21     KL Group Inc.";
#endif

/**
 * Externally visible reference to the XrtGaText object class.
 */
externalref WidgetClass xmXrtGaTextObjectClass;

/**
 * Forward reference to the XrtGaText object class.
 * See XrtGaTextP.h for more details.
 */
typedef struct _XmXrtGaTextClassRec * XmXrtGaTextObjectClass;
/**
 * Forward reference to the XrtGaText object part.
 * See XrtGaTextP.h for more details.
 */
typedef struct _XmXrtGaTextRec      * XmXrtGaTextObject;

#ifndef XmIsXrtGaText
/**
 * Macro that will return True is \c w is an XrtGaText object or a subclass
 * of an XrtGaText object.
 */
#define XmIsXrtGaText(w) \
		(XtIsObject(w) && XtIsSubclass(w, xmXrtGaTextObjectClass))
#endif /* XmIsXrtGaText */

/*		
 * Include the global library header. It has all the resources definitions and
 * structure definitions.
 */
#ifndef XRTGAUGE_H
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
 * Standard Motif style function to create an XrtGaText object.
 * @param parent The parent of the XrtGaText object to be created
 * @param name The name to give the newly created XrtGaText object
 * @param arglist List of XrtArgVal resource/value pairs to provide to XrtGaText
 *                on creation. This can be NULL
 * @param argcount Number of elements in \c arglist
 * @return The newly created XrtGaText object or NULL if the object could not be
 *         created.
 */
Widget
XmCreateXrtGaText(
#ifndef _NO_PROTO	
	Widget parent, char *name, ArgList arglist, Cardinal argcount
#endif
);

#if defined(__cplusplus)
}
#endif

#endif /* XRTGATEXT_H */

