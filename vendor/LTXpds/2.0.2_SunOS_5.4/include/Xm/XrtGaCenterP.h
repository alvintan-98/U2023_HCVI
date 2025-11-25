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

#ifndef XRTGACENTERP_H
#define XRTGACENTERP_H

/** \file XrtGaCenterP.h
 * Private header for the XrtGaCenter object,.
 * \version 1.14
 * \date 00/03/21
 * \author KL Group Inc.
 *
 * <A HREF="http://www.klgroup.com">http://www.klgroup.com<A>
 */

#if defined(NDEBUG) && defined(XRTGACENTER_C)
static char sccsid_p_h[] = "@(#)XrtGaCenterP.h	1.14   00/03/21     KL Group Inc.";
#endif

/* Any necessary Motif X or Xt headers. */
#include <X11/IntrinsicP.h>
#include <X11/ObjectP.h>

/*
 * Include public header file for this object
 */
#include "XrtGaCenter.h"

/*
 * Include header for defining the impl structure
 */
#include "impl.h"

/**
 * Class part for the XrtGaCenter object. Should not add anything here,
 */
typedef struct {
   caddr_t extension;
} XmXrtGaCenterClassPart;

/**
 * Class record for XrtGaCenter object. Include ours and all superclasses class
 * parts.
 * \sa XmXrtGaCenterClassPart
 */
typedef struct {
    ObjectClassPart             	object_class;
    XmXrtGaCenterClassPart        	center_class;
} XmXrtGaCenterClassRec;

externalref XmXrtGaCenterClassRec xmXrtGaCenterClassRec;

/**
 *	The XrtGaCenter instance record.
 */
typedef struct {
    XrtGaWidgetType     		widget_type;   /**< Type of object */
    XrtGaDrawStruct     		*draw_struct;  /**< Ptr to XrtGaDrawStruct */
	XrtGaFunctionStruct			*functions;    /**< Ptr to XrtGaFunctionStruct */
	XrtGaMethodStruct 			methods;       /**< XrtGaMethodStruct. */
	XrtGaValueListenerStruct	value_listeners;

	/*
	 *-------------------------------------------------------------------------
	 *	Resources
	 *-------------------------------------------------------------------------
	 */
	Pixel			background;			/**< #XmNbackground */
	XrtGaObject		circular_scale;		/**< #XmNxrtGaCircularScale */
	Boolean			debug;				/**< #XmNxrtGaDebug */
	XrtGaImage		image;				/**< #XmNxrtGaImage */
	Boolean			is_showing;			/**< #XmNxrtGaIsShowing */
	double			radius;				/**< #XmNxrtGaRadius */
	
    /* Private variables */
	Object			object;				/**< Back pointer to object. */
	Position		x_origin;			/**< X position of the center. */
	Position		y_origin;			/**< Y position of the center. */
	Dimension		draw_radius;		/**< Compute drawing radius */
} XrtGaCenterImpl;

/**
 * The part for our XrtGaCenter object.
 */
typedef struct {
	XrtGaCenterImpl			impl;
} XmXrtGaCenterPart;

/**
 * Record of our part and all superclass parts.
 * \sa XmXrtGaCenterPart
 */
typedef struct _XmXrtGaCenterRec {
    ObjectPart  	            object;
	XmXrtGaCenterPart			center;
} XmXrtGaCenterRec;

/** \internal
 * Macro to return the impl structure given an XrtGaCenter object.
 * \sa XrtGaCenterImpl
 */
#define XrtGetCenterImpl(w)	&((XmXrtGaCenterRec *) (w))->center.impl

typedef Widget XrtGaCenterObject;

/*
 * Prototypes for global (non-public) functions exported by this object
 */

#endif  /* XRTGACENTERP_H */

