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

#ifndef XRTGACIRCULARGAUGE_H
#define XRTGACIRCULARGAUGE_H

/** \file XrtGaCircularGauge.h
 * Public implementatuion header for Circular Gauge widget.
 * \version 1.3
 * \date 00/03/21
 * \author KL Group Inc.
 *
 * <A HREF="http://www.klgroup.com">http://www.klgroup.com<A>
 */

#if defined(XRTGACIRCULARGAUGE_C) && defined(NDEBUG)
static char	sccsid_h[] = "@(#)XrtGaCircularGauge.h	1.3       00/03/21     KL Group Inc.";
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
externalref WidgetClass xmXrtGaCircularGaugeWidgetClass;

/**
 * Forward reference to the Circular Gauge widget class.
 * See XrtGaCircularGaugeP.h for more details.
 */
typedef struct _XmXrtGaCircularGaugeClassRec *XmXrtGaCircularGaugeWidgetClass;
/**
 * Forward reference to the Circular Gauge widget part.
 * See XrtGaCircularGaugeP.h for more details.
 */
typedef struct _XmXrtGaCircularGaugeRec *XmXrtGaCircularGaugeWidget;

/**
 * Macro that will return True is \c w is an XrtGaCircularGauge widget or a subclass
 * of an XrtGaCircularGauge widget.
 * \sa XmIsXrtGaCircularGauge
 */
#define IsXrtGaCircularGauge(w) XtIsSubclass(((Widget)w), xmXrtGaCircularGaugeWidgetClass)
/**
 * Macro that will return True is \c w is an XrtGaCircularGauge widget or a subclass
 * of an XrtGaCircularGauge widget.
 * \sa IsXrtGaCircularGauge
 */
#define XmIsXrtGaCircularGauge(w) IsXrtGaCircularGauge(w)


/*
 * Here are the public API functions for this widget. They must be _fully_
 * documented.
 */
#if defined(__cplusplus)
extern "C" {
#endif

/**
 * Standard Motif style function to create an XrtGaCircularGauge widget.
 * @param parent The parent of the XrtGaCircularGauge widget to be created
 * @param name The name to give the newly created XrtGaCircularGauge widget
 * @param arglist List of XrtArgVal resource/value pairs to provide to XrtGaCircularGauge
 *                on creation. This can be NULL
 * @param argcount Number of elements in \c arglist
 * @return The newly created XrtGaCircularGauge widget or NULL if the widget could not be
 *         created.
 */
extern Widget XmCreateXrtGaCircularGauge(
#ifndef _NO_PROTO
		Widget parent, char *name, Arg *arglist, Cardinal argcount
#endif
);

#if defined(__cplusplus)
}
#endif

#endif /* XRTGACIRCULARGAUGE_H */

