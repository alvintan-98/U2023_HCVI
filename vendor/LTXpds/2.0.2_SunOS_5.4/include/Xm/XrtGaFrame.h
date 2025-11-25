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

#ifndef XRTGAFRAME_H
#define XRTGAFRAME_H

/** \file XrtGaFrame.h
 * Public header file for XrtGaFrame object.
 * \version 1.2
 * \date 00/03/21
 * \author KL Group Inc.
 *
 * <A HREF="http://www.klgroup.com">http://www.klgroup.com<A>
 */

#if defined(XRTGAFRAME_C) && defined(NDEBUG)
static char	sccsid_h[] = "@(#)XrtGaFrame.h	1.2	00/03/21	KL Group Inc.";
#endif

/**
 * Externally visible reference to the XrtGaFrame object class.
 */
externalref WidgetClass xmXrtGaFrameObjectClass;

/**
 * Forward reference to the XrtGaFrame object class.
 * See XrtGaFrameP.h for more details.
 */
typedef struct _XmXrtGaFrameClassRec * XmXrtGaFrameObjectClass;
/**
 * Forward reference to the XrtGaFrame object part.
 * See XrtGaFrameP.h for more details.
 */
typedef struct _XmXrtGaFrameRec      * XmXrtGaFrameObject;

#ifndef XmIsXrtGaFrame
/**
 * Macro that will return True is \c w is an XrtGaFrame object or a subclass
 * of an XrtGaFrame object.
 */
#define XmIsXrtGaFrame(w) \
		(XtIsObject(w) && XtIsSubclass(w, xmXrtGaFrameObjectClass))
#endif /* XmIsXrtGaFrame */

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
 * Standard Motif style function to create an XrtGaFrame object.
 * @param parent The parent of the XrtGaFrame object to be created
 * @param name The name to give the newly created XrtGaFrame object
 * @param arglist List of XrtArgVal resource/value pairs to provide to XrtGaFrame
 *                on creation. This can be NULL
 * @param argcount Number of elements in \c arglist
 * @return The newly created XrtGaFrame object or NULL if the object could not be
 *         created.
 */
Widget
XmCreateXrtGaFrame(
#ifndef _NO_PROTO	
	Widget parent, char *name, ArgList arglist, Cardinal argcount
#endif
);

#if defined(__cplusplus)
}
#endif

#endif /* XRTGAFRAME_H */

