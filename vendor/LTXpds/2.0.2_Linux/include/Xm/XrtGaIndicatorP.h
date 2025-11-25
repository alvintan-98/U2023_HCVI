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

#ifndef XRTGAINDICATORP_H
#define XRTGAINDICATORP_H

/** \file XrtGaIndicatorP.h
 * Private header for the XrtGaIndicator object,.
 * \version 1.17
 * \date 00/03/21
 * \author KL Group Inc.
 *
 * <A HREF="http://www.klgroup.com">http://www.klgroup.com<A>
 */

#if defined(NDEBUG) && defined(XRTGAINDICATOR_C)
static char	sccsid_p_h[] = "@(#)XrtGaIndicatorP.h	1.17	00/03/21	KL Group Inc.";
#endif

/* Any necessary Motif X or Xt headers. */
#include <X11/IntrinsicP.h>
#include <X11/ObjectP.h>

/*
 * Include public header file for this object
 */
#include "XrtGaIndicator.h"

/*
 * Include header for defining the impl structure
 */
#include "impl.h"

typedef enum {
	INDICATOR_DIRECTION_LEFT,
	INDICATOR_DIRECTION_RIGHT,
	INDICATOR_DIRECTION_TOP,
	INDICATOR_DIRECTION_BOTTOM
} IndicatorDirection;
#define IndicatorDirection unsigned char

/**
 * Class part for the XrtGaIndicator object. Should not add anything here,
 */
typedef struct {
   caddr_t extension;
} XmXrtGaIndicatorClassPart;

/**
 * Class record for XrtGaIndicator object. Include ours and all superclasses class
 * parts.
 * \sa XmXrtGaIndicatorClassPart
 */
typedef struct _XmXrtGaIndicatorClassRec {
    ObjectClassPart             		object_class;
    XmXrtGaIndicatorClassPart        	indicator_class;
} XmXrtGaIndicatorClassRec;

externalref XmXrtGaIndicatorClassRec xmXrtGaIndicatorClassRec;

/**
 *	The XrtGaIndicator instance record.
 */
typedef struct {
	XrtGaWidgetType     		 widget_type;   /**< Type of object */
    XrtGaDrawStruct     		*draw_struct;   /**< Ptr to XrtGaDrawStruct */
	XrtGaFunctionStruct			*functions;     /**< Ptr to XrtGaFunctionStruct */
	XrtGaMethodStruct			 methods;       /**< XrtGaMethodStruct. */
	XrtGaValueListenerStruct	 value_listeners;

	/*
	 *-------------------------------------------------------------------------
	 *	Resources
	 *-------------------------------------------------------------------------
	 */
	Pixel					background;             /**< #XmNbackground */
	Dimension				width;			        /**< #XmNwidth */
	Boolean					debug;			        /**< #XmNxrtGaDebug */
	XrtGaDrawFunc			draw_func;		        /**< #XmNxrtGaDrawFunc */
	double					inner_extent;	        /**< #XmNxrtGaInnerExtent */
	XrtGaImage				image;			        /**< #XmNxrtGaImage */
	Boolean					image_rotate;			/**< #XmNxrtGaImageRotate */
	XrtGaObject				linear_scale;	        /**< #XmNxrtGaLinearScale */
	XrtGaInteractionType	interaction_type;       /**< #XmNxrtGaInteractionType */
	XrtGaIndicatorType		indicator_type;	        /**< #XmNxrtGaIndicatorType */
	Boolean					is_showing;				/**< #XmNxrtGaIsShowing */
	double					outer_extent;	        /**< #XmNxrtGaOuterExtent */
	double					value;			        /**< #XmNxrtGaValue */
	XtCallbackList			value_changed_callback; /**< #XmNxrtGaValueChangedCallback */

	/* Private variables */
	XrtGaObject			object;				/**< Back pointer to object. */
	XrtGaList			listeners;			/**< List of objects interested in
												 getting value updates */
	Dimension 			length;         	/**< calc. length */
	Position			x;              	/**< calc. x */
	Position			y;              	/**< calc. y */
	unsigned char		orientation;		/**< scale's #XmNxrtGaOrientation */
	Boolean				flip;				/**< If True, means that
												 inner_extent > outer_extent,
												 indicator should look like
												 "mirror" image of original */
	XrtGaImage			output_image;		/**< Pixmap to rotate into. */
	IndicatorDirection	direction;			/**< Left, right, top, bottom */
	Boolean				direction_changed;	/**< Has direction changed? */
	XEvent			   *event;				/**< Event for value changed CB */
} XrtGaIndicatorImpl;

/**
 * The part for our XrtGaIndicator object.
 */
typedef struct {
	XrtGaIndicatorImpl			impl;
} XmXrtGaIndicatorPart;

/**
 * Record of our part and all superclass parts.
 * \sa XmXrtGaIndicatorPart
 */
typedef struct _XmXrtGaIndicatorRec {
    ObjectPart  	            	object;
	XmXrtGaIndicatorPart			indicator;
} XmXrtGaIndicatorRec;

/** \internal
 * Macro to return the impl structure given an XrtGaIndicator object.
 * \sa XrtGaIndicatorImpl
 */
#define XrtGetIndicatorImpl(w)	&((XmXrtGaIndicatorRec *) (w))->indicator.impl

typedef Widget XrtGaIndicatorObject;

/*
 * Prototypes for global (non-public) functions exported by this object
 */
extern void xrtga_handleIndicatorUserAction(Widget w, XEvent *event, String *params,
											Cardinal *nparams, XtPointer data);

#endif  /* OBJECT_TEMPLATEP_H */

