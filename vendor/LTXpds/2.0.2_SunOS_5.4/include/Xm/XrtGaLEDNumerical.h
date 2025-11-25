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

#ifndef XRTGALEDNUMERICAL_H
#define XRTGALEDNUMERICAL_H

/** \file XrtGaLEDNumerical.h
 * Public implementatuion header for LED Numerical widget.
 * \version 1.4
 * \date 00/03/21
 * \author KL Group Inc.
 *
 * <A HREF="http://www.klgroup.com">http://www.klgroup.com<A>
 */

#if defined(XRTGALEDNUMERICAL_C) && defined(NDEBUG)
static char	sccsid_h[] = "@(#)XrtGaLEDNumerical.h	1.4       00/03/21     KL Group Inc.";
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
externalref WidgetClass xmXrtGaLEDNumericalWidgetClass;

/**
 * Forward reference to the LED Numerical widget class.
 * See XrtGaLEDNumericalP.h for more details.
 */
typedef struct _XmXrtGaLEDNumericalClassRec *XmXrtGaLEDNumericalWidgetClass;
/**
 * Forward reference to the LED Numerical widget part.
 * See XrtGaLEDNumericalP.h for more details.
 */
typedef struct _XmXrtGaLEDNumericalRec *XmXrtGaLEDNumericalWidget;

/**
 * Macro that will return True is \c w is an XrtGaLEDNumerical widget or a subclass
 * of an XrtGaLEDNumerical widget.
 * \sa XmIsXrtGaLEDNumerical
 */
#define IsXrtGaLEDNumerical(w) XtIsSubclass(((Widget)w), xmXrtGaLEDNumericalWidgetClass)
/**
 * Macro that will return True is \c w is an XrtGaLEDNumerical widget
 * or a subclass of an XrtGaLEDNumerical widget.
 * \sa IsXrtGaLEDNumerical
 */
#define XmIsXrtGaLEDNumerical(w) IsXrtGaLEDNumerical(w)


/*
 * Here are the public API functions for this widget. They must be _fully_
 * documented.
 */
#if defined(__cplusplus)
extern "C" {
#endif

/**
 * Standard Motif style function to create an XrtGaLEDNumerical widget.
 * @param parent The parent of the XrtGaLEDNumerical widget to be created
 * @param name The name to give the newly created XrtGaLEDNumerical widget
 * @param arglist List of XrtArgVal resource/value pairs to provide to
 *        XrtGaLEDNumerical on creation. This can be NULL.
 * @param argcount Number of elements in \c arglist
 * @return The newly created XrtGaLEDNumerical widget or NULL if the
 *         widget could not be created.
 */
extern Widget XmCreateXrtGaLEDNumerical(
#ifndef _NO_PROTO
		Widget parent, char *name, Arg *arglist, Cardinal argcount
#endif
);

#if defined(__cplusplus)
}
#endif

#endif /* XRTGALEDNUMERICAL_H */
