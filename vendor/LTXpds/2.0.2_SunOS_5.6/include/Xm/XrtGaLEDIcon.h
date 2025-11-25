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

#ifndef XRTGALEDICON_H
#define XRTGALEDICON_H

/** \file XrtGaLEDIcon.h
 * Public implementatuion header for LED Icon widget.
 * \version 1.2
 * \date 00/03/21
 * \author KL Group Inc.
 *
 * <A HREF="http://www.klgroup.com">http://www.klgroup.com<A>
 */

#if defined(XRTGALEDICON_C) && defined(NDEBUG)
static char	sccsid_h[] = "@(#)XrtGaLEDIcon.h	1.2       00/03/21     KL Group Inc.";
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
externalref WidgetClass xmXrtGaLEDIconWidgetClass;

/**
 * Forward reference to the LED Icon widget class.
 * See XrtGaLEDIconP.h for more details.
 */
typedef struct _XmXrtGaLEDIconClassRec *XmXrtGaLEDIconWidgetClass;
/**
 * Forward reference to the LED Icon widget part.
 * See XrtGaLEDIconP.h for more details.
 */
typedef struct _XmXrtGaLEDIconRec *XmXrtGaLEDIconWidget;

/**
 * Macro that will return True is \c w is an XrtGaLEDIcon widget or a subclass
 * of an XrtGaLEDIcon widget.
 * \sa XmIsXrtGaLEDIcon
 */
#define IsXrtGaLEDIcon(w) XtIsSubclass(((Widget)w), xmXrtGaLEDIconWidgetClass)
/**
 * Macro that will return True is \c w is an XrtGaLEDIcon widget or a subclass
 * of an XrtGaLEDIcon widget.
 * \sa IsXrtGaLEDIcon
 */
#define XmIsXrtGaLEDIcon(w) IsXrtGaLEDIcon(w)


/*
 * Here are the public API functions for this widget. They must be _fully_
 * documented.
 */
#if defined(__cplusplus)
extern "C" {
#endif

/**
 * Standard Motif style function to create an XrtGaLEDIcon widget.
 * @param parent The parent of the XrtGaLEDIcon widget to be created
 * @param name The name to give the newly created XrtGaLEDIcon widget
 * @param arglist List of XrtArgVal resource/value pairs to provide to XrtGaLEDIcon
 *                on creation. This can be NULL
 * @param argcount Number of elements in \c arglist
 * @return The newly created XrtGaLEDIcon widget or NULL if the widget could not be
 *         created.
 */
extern Widget XmCreateXrtGaLEDIcon(
#ifndef _NO_PROTO
		Widget parent, char *name, Arg *arglist, Cardinal argcount
#endif
);

#if defined(__cplusplus)
}
#endif

#endif /* XRTGALEDICON_H */

