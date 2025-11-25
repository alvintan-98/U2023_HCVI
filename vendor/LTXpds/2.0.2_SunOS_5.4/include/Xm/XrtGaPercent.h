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

#ifndef XRTGAPERCENT_H
#define XRTGAPERCENT_H

/** \file XrtGaPercent.h
 * Public implementatuion header for Percent widget.
 * \version 1.2
 * \date 00/03/21
 * \author KL Group Inc.
 *
 * <A HREF="http://www.klgroup.com">http://www.klgroup.com<A>
 */

#if defined(XRTGAPERCENT_C) && defined(NDEBUG)
static char	sccsid_h[] = "@(#)XrtGaPercent.h	1.2       00/03/21     KL Group Inc.";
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
externalref WidgetClass xmXrtGaPercentWidgetClass;

/**
 * Forward reference to the Percent widget class.
 * See XrtGaPercentP.h for more details.
 */
typedef struct _XmXrtGaPercentClassRec *XmXrtGaPercentWidgetClass;
/**
 * Forward reference to the Percent widget part.
 * See XrtGaPercentP.h for more details.
 */
typedef struct _XmXrtGaPercentRec *XmXrtGaPercentWidget;

/**
 * Macro that will return True is \c w is an XrtGaPercent widget or a subclass
 * of an XrtGaPercent widget.
 * \sa XmIsXrtGaPercent
 */
#define IsXrtGaPercent(w) XtIsSubclass(((Widget)w), xmXrtGaPercentWidgetClass)
/**
 * Macro that will return True is \c w is an XrtGaPercent widget or a subclass
 * of an XrtGaPercent widget.
 * \sa IsXrtGaPercent
 */
#define XmIsXrtGaPercent(w) IsXrtGaPercent(w)


/*
 * Here are the public API functions for this widget. They must be _fully_
 * documented.
 */
#if defined(__cplusplus)
extern "C" {
#endif

/**
 * Standard Motif style function to create an XrtGaPercent widget.
 * @param parent The parent of the XrtGaPercent widget to be created
 * @param name The name to give the newly created XrtGaPercent widget
 * @param arglist List of XrtArgVal resource/value pairs to provide to XrtGaPercent
 *                on creation. This can be NULL
 * @param argcount Number of elements in \c arglist
 * @return The newly created XrtGaPercent widget or NULL if the widget could not be
 *         created.
 */
extern Widget XmCreateXrtGaPercent(
#ifndef _NO_PROTO
		Widget parent, char *name, Arg *arglist, Cardinal argcount
#endif
);

#if defined(__cplusplus)
}
#endif

#endif /* XRTGAPERCENT_H */

