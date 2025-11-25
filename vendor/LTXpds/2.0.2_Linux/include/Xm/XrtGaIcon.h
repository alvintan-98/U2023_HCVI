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

#ifndef XRTGAICON_H
#define XRTGAICON_H



/** \file XrtGaIcon.h
 * Public header file for XrtGaIcon object.
 * \version 1.4
 * \date 00/03/21
 * \author KL Group Inc.
 *
 * <A HREF="http://www.klgroup.com">http://www.klgroup.com<A>
 */

#if defined(XRTGAICON_C) && defined(NDEBUG)
static char sccsid_h[] = "@(#)XrtGaIcon.h	1.4   00/03/21     KL Group Inc.";
#endif

/**
 * Externally visible reference to the XrtGaIcon object class.
 */
externalref WidgetClass xmXrtGaIconObjectClass;

/**
 * Forward reference to the XrtGaIcon object class.
 * See XrtGaIconP.h for more details.
 */
typedef struct _XmXrtGaIconClassRec * XmXrtGaIconObjectClass;
/**
 * Forward reference to the XrtGaIcon object part.
 * See XrtGaIconP.h for more details.
 */
typedef struct _XmXrtGaIconRec      * XmXrtGaIconObject;

#ifndef XmIsXrtGaIcon
/**
 * Macro that will return True is \c w is an XrtGaIcon object or a subclass
 * of an XrtGaIcon object.
 */
#define XmIsXrtGaIcon(w) \
		(XtIsObject(w) && XtIsSubclass(w, xmXrtGaIconObjectClass))
#endif /* XmIsXrtGaIcon */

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
 * Standard Motif style function to create an XrtGaIcon object.
 * @param parent The parent of the XrtGaIcon object to be created
 * @param name The name to give the newly created XrtGaIcon object
 * @param arglist List of XrtArgVal resource/value pairs to provide 
 * to XrtGaIcon on creation. This can be NULL.
 * @param argcount Number of elements in \c arglist
 * @return The newly created XrtGaIcon object or NULL if the object
 * could not be created.
 */
Widget
XmCreateXrtGaIcon(
#ifndef _NO_PROTO	
	Widget parent, char *name, ArgList arglist, Cardinal argcount
#endif
);

#if defined(__cplusplus)
}
#endif

#endif /* XRTGAICON_H */

