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

#ifndef  XRTGAITEMP_H
#define XRTGAITEMP_H

/** \file XrtGaItemP.h
 * Private header for the XrtGaItem object,.
 * \version 1.14
 * \date 00/03/21
 * \author KL Group Inc.
 *
 * <A HREF="http://www.klgroup.com">http://www.klgroup.com<A>
 */

#if defined(NDEBUG) && defined(XRTGAITEM_C)
static char	sccsid_p_h[] = "@(#)XrtGaItemP.h	1.14       00/03/21     KL Group Inc.";
#endif

/* Any necessary Motif X or Xt headers. */
#include <X11/IntrinsicP.h>
#include <X11/ObjectP.h>

/*
 * Include public header file for this object
 */
#include "XrtGaItem.h"

/*
 * Include header for defining the impl structure
 */
#include "impl.h"

/**
 * Class part for the XrtGaItem object. Should not add anything here,
 */
typedef struct {
   caddr_t extension;
} XmXrtGaItemClassPart;

/**
 * Class record for XrtGaItem object. Include ours and all superclasses class
 * parts.
 * \sa XmXrtGaItemClassPart
 */
typedef struct _XmXrtGaItemClassRec {
    ObjectClassPart             	object_class;
    XmXrtGaItemClassPart        	item_class;
} XmXrtGaItemClassRec;

externalref XmXrtGaItemClassRec xmXrtGaItemClassRec;

/**
 *	The XrtGaItem instance record.
 */
typedef struct {
    XrtGaWidgetType     		 widget_type; /**< Type of object */
    XrtGaDrawStruct     		*draw_struct; /**< Ptr to XrtGaDrawStruct */
	XrtGaFunctionStruct			*functions;   /**< Ptr to XrtGaFunctionStruct */
	XrtGaMethodStruct 			 methods;     /**< XrtGaMethodStruct. */
	XrtGaValueListenerStruct	 value_listeners;

	/*
	 *-------------------------------------------------------------------------
	 *	Resources
	 *-------------------------------------------------------------------------
	 */
    Pixel           background;             /**< #XmNbackground */
    Boolean         debug;                  /**< #XmNxrtGaDebug */
    XrtGaImage      image;                  /**< #XmNxrtGaImage */
    Boolean         is_showing;             /**< #XmNxrtGaIsShowing */
    double          label_extent;           /**< #XmNxrtGaLabelExtent */
    double          value;                  /**< #XmNxrtGaValue */
    XtCallbackList  value_changed_callback; /**< #XmNxrtGaValueChangedCallback */
    /* Private variables */
	XrtGaObject		object;				/**< Back pointer to object */
	Position		x;					/**< x position of item */
	Position		y;					/**< y position of item */
	Dimension		width;				/**< width of item */
	Dimension		height;				/**< height of item */
	double			percent;			/**< value as percent */
	double			start_value;		/**< start value of this item */
	double			stop_value;			/**< stop value of this item */
	Boolean			left_over;			/**< Am I the left over item? */
	XrtGaList		listeners;			/**< List of objects interested in
										   getting value updates */
	XEvent         *event;				/**< Event for value changed CB */
} XrtGaItemImpl;

/**
 * The part for our XrtGaItem object.
 */
typedef struct {
	XrtGaItemImpl			impl;
} XmXrtGaItemPart;

/**
 * Record of our part and all superclass parts.
 * \sa XmXrtGaItemPart
 */
typedef struct _XmXrtGaItemRec {
    ObjectPart  	            object;
	XmXrtGaItemPart			item;
} XmXrtGaItemRec;

/** \internal
 * Macro to return the impl structure given an XrtGaItem object.
 * \sa XrtGaItemImpl
 */
#define XrtGetItemImpl(w)	&((XmXrtGaItemRec *) (w))->item.impl

typedef Widget XrtGaItemObject;

/*
 * Prototypes for global (non-public) functions exported by this object
 */

/* Position a text area based on its corresponding item object position */
void
xrtga_positionItemText(
#ifndef _NO_PROTO
	XrtGaObject item_object, XrtGaObject text_object
#endif
);


#endif  /* XRTGAITEMP_H */

