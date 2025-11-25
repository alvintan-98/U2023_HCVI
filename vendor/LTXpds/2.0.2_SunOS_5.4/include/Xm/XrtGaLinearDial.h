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

#ifndef XRTGALINEARDIAL_H
#define XRTGALINEARDIAL_H

/** \file XrtGaLinearDial.h
 * Public implementatuion header for Linear Dial widget.
 * \version 1.3
 * \date 00/03/21
 * \author KL Group Inc.
 *
 * <A HREF="http://www.klgroup.com">http://www.klgroup.com<A>
 */

#if defined(XRTGALINEARDIAL_C) && defined(NDEBUG)
static char	sccsid_h[] = "@(#)XrtGaLinearDial.h	1.3       00/03/21     KL Group Inc.";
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
externalref WidgetClass xmXrtGaLinearDialWidgetClass;

/**
 * Forward reference to the Linear Dial widget class.
 * See XrtGaLinearDialP.h for more details.
 */
typedef struct _XmXrtGaLinearDialClassRec *XmXrtGaLinearDialWidgetClass;
/**
 * Forward reference to the Linear Dial widget part.
 * See XrtGaLinearDialP.h for more details.
 */
typedef struct _XmXrtGaLinearDialRec *XmXrtGaLinearDialWidget;

/**
 * Macro that will return True is \c w is an XrtGaLinearDial widget or a subclass
 * of an XrtGaLinearDial widget.
 * \sa XmIsXrtGaLinearDial
 */
#define IsXrtGaLinearDial(w) XtIsSubclass(((Widget)w), xmXrtGaLinearDialWidgetClass)
/**
 * Macro that will return True is \c w is an XrtGaLinearDial widget or a subclass
 * of an XrtGaLinearDial widget.
 * \sa IsXrtGaLinearDial
 */
#define XmIsXrtGaLinearDial(w) IsXrtGaLinearDial(w)


/*
 * Here are the public API functions for this widget. They must be _fully_
 * documented.
 */
#if defined(__cplusplus)
extern "C" {
#endif

/**
 * Standard Motif style function to create an XrtGaLinearDial widget.
 * @param parent The parent of the XrtGaLinearDial widget to be created
 * @param name The name to give the newly created XrtGaLinearDial widget
 * @param arglist List of XrtArgVal resource/value pairs to provide to
 *        XrtGaLinearDial on creation. This can be NULL.
 * @param argcount Number of elements in \c arglist
 * @return The newly created XrtGaLinearDial widget or NULL if the
 *         widget could not be created.
 */
extern Widget XmCreateXrtGaLinearDial(
#ifndef _NO_PROTO
		Widget parent, char *name, Arg *arglist, Cardinal argcount
#endif
);

#if defined(__cplusplus)
}
#endif

#endif /* XRTGALINEARDIAL_H */

