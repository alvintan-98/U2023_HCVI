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

#ifndef XRTGACIRCULARDIAL_H
#define XRTGACIRCULARDIAL_H

/** \file XrtGaCircularDial.h
 * Public implementatuion header for Circular Dial widget.
 * \version 1.4
 * \date 00/03/21
 * \author KL Group Inc.
 *
 * <A HREF="http://www.klgroup.com">http://www.klgroup.com<A>
 */

#if defined(XRTGACIRCULARDIAL_C) && !defined(XRTGACOUNTER_H) && !defined(XRTGAFRAME_H) && !defined(XRTGAMARKER_H) && !defined(XRTGASTATE_H) && !defined(XRTGASWITCH_H) && defined(NDEBUG)
static char	sccsid_h[] = "@(#)XrtGaCircularDial.h	1.4       00/03/21     KL Group Inc.";
#endif

#include <Xm/Xm.h>

/*
 * Include the global library header. It has all the resources definitions and
 * structure definitions.
 */
#ifndef XRTGAUGE_H
#include "XrtGauge.h"
#endif

/** Class record constant. */
externalref WidgetClass xmXrtGaCircularDialWidgetClass;

/**
 * Forward reference to the Circular Dial widget class.
 * See XrtGaCircularDialP.h for more details.
 */
typedef struct _XmXrtGaCircularDialClassRec *XmXrtGaCircularDialWidgetClass;
/**
 * Forward reference to the Circular Dial widget part.
 * See XrtGaCircularDialP.h for more details.
 */
typedef struct _XmXrtGaCircularDialRec *XmXrtGaCircularDialWidget;

/**
 * Macro that will return True is \c w is an XrtGaCircularDial widget
 * or a subclass of an XrtGaCircularDial widget.
 * \sa XmIsXrtGaCircularDial
 */
#define IsXrtGaCircularDial(w) XtIsSubclass(((Widget)w), xmXrtGaCircularDialWidgetClass)
/**
 * Macro that will return True is \c w is an XrtGaCircularDial widget
 * or a subclass of an XrtGaCircularDial widget.
 * \sa IsXrtGaCircularDial
 */
#define XmIsXrtGaCircularDial(w) IsXrtGaCircularDial(w)


/*
 * Here are the public API functions for this widget. They must be _fully_
 * documented.
 */
#if defined(__cplusplus)
extern "C" {
#endif

/**
 * Standard Motif style function to create an XrtGaCircularDial widget.
 * @param parent The parent of the XrtGaCircularDial widget to be created
 * @param name The name to give the newly created XrtGaCircularDial widget
 * @param arglist List of XrtArgVal resource/value pairs to provide to
 *        XrtGaCircularDial on creation. This can be NULL
 * @param argcount Number of elements in \c arglist
 * @return The newly created XrtGaCircularDial widget or NULL if the
 *         widget could not be created.
 */
extern Widget XmCreateXrtGaCircularDial(
#ifndef _NO_PROTO
		Widget parent, char *name, Arg *arglist, Cardinal argcount
#endif
);

#if defined(__cplusplus)
}
#endif

#endif /* XRTGACIRCULARDIAL_H */

