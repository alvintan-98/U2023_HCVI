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

#ifndef XRTGACENTER_H
#define XRTGACENTER_H

/** \file XrtGaCenter.h
 * Public header file for XrtGaCenter object.
 * \version 1.6
 * \date 00/03/21
 * \author KL Group Inc.
 *
 * <A HREF="http://www.klgroup.com">http://www.klgroup.com<A>
 */

#if defined(XRTGACENTER_C) && defined(NDEBUG)
static char sccsid_h[] = "@(#)XrtGaCenter.h	1.6   00/03/21     KL Group Inc.";
#endif

/**
 * Externally visible reference to the XrtGaCenter object class.
 */
externalref WidgetClass xmXrtGaCenterObjectClass;

/**
 * Forward reference to the XrtGaCenter object class.
 * See XrtGaCenterP.h for more details.
 */
typedef struct _XmXrtGaCenterClassRec * XmXrtGaCenterObjectClass;
/**
 * Forward reference to the XrtGaCenter object part.
 * See XrtGaCenterP.h for more details.
 */
typedef struct _XmXrtGaCenterRec      * XmXrtGaCenterObject;

#ifndef XmIsXrtGaCenter
/**
 * Macro that will return True is \c w is an XrtGaCenter object or a subclass
 * of an XrtGaCenter object.
 */
#define XmIsXrtGaCenter(w) \
		(XtIsObject(w) && XtIsSubclass(w, xmXrtGaCenterObjectClass))
#endif /* XmIsXrtGaCenter */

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
 * Standard Motif style function to create an XrtGaCenter object.
 * @param parent The parent of the XrtGaCenter object to be created
 * @param name The name to give the newly created XrtGaCenter object
 * @param arglist List of XrtArgVal resource/value pairs to provide to 
 * XrtGaCenter on creation. This can be NULL
 * @param argcount Number of elements in \c arglist
 * @return The newly created XrtGaCenter object or NULL if the object
 * could not be  created.
 */
Widget
XmCreateXrtGaCenter(
#ifndef _NO_PROTO	
	Widget parent, char *name, ArgList arglist, Cardinal argcount
#endif
);

#if defined(__cplusplus)
}
#endif

#endif /* XRTGACENTER_H */

