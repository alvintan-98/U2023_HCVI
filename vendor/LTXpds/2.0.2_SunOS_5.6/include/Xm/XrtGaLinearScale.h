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

#ifndef XRTGALINEARSCALE_H
#define XRTGALINEARSCALE_H

/** \file XrtGaLinearScale.h
 * Public header file for the linear scale obejct.
 * \version 1.5
 * \date 00/03/21
 * \author KL Group Inc.
 *
 * <A HREF="http://www.klgroup.com">http://www.klgroup.com<A>
 */

#if defined(XRTGALINEARSCALE_C) && defined(NDEBUG)
static char	sccsid_h[] = "@(#)XrtGaLinearScale.h	1.5	00/03/21	KL Group Inc.";
#endif

/**
 * Externally visible reference to the XrtGaLinearScale object class.
 */
externalref WidgetClass xmXrtGaLinearScaleObjectClass;

/**
 * Forward reference to the XrtGaLinearScale object class.
 * See XrtGaLinearScaleP.h for more details.
 */
typedef struct _XmXrtGaLinearScaleClassRec * XmXrtGaLinearScaleObjectClass;
/**
 * Forward reference to the XrtGaLinearScale object part.
 * See XrtGaLinearScaleP.h for more details.
 */
typedef struct _XmXrtGaLinearScaleRec      * XmXrtGaLinearScaleObject;

#ifndef XmIsXrtGaLinearScale
/**
 * Macro that will return True is \c w is an XrtGaLinearScale object or a subclass
 * of an XrtGaLinearScale object.
 */
#define XmIsXrtGaLinearScale(w) \
		(XtIsObject(w) && XtIsSubclass(w, xmXrtGaLinearScaleObjectClass))
#endif /* XmIsXrtGaLinearScale */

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
 * Standard Motif style function to create an XrtGaLinearScale object.
 * @param parent The parent of the XrtGaLinearScale object to be created
 * @param name The name to give the newly created XrtGaLinearScale object
 * @param arglist List of XrtArgVal resource/value pairs to provide to XrtGaLinearScale
 *                on creation. This can be NULL
 * @param argcount Number of elements in \c arglist
 * @return The newly created XrtGaLinearScale object or NULL if the object could not be
 *         created.
 */
Widget
XmCreateXrtGaLinearScale(
#ifndef _NO_PROTO	
	Widget parent, char *name, ArgList arglist, Cardinal argcount
#endif
);

#if defined(__cplusplus)
}
#endif

#endif /* XRTGALINEARSCALE_H */

