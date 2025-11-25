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

#ifndef XRTGAMARKERP_H
#define XRTGAMARKERP_H

/** \file XrtGaMarkerP.h
 * Private header for the XrtGaMarker object,.
 * \version 1.16
 * \date 00/03/21
 * \author KL Group Inc.
 *
 * <A HREF="http://www.klgroup.com">http://www.klgroup.com<A>
 */

#if defined(NDEBUG) && defined(XRTGAMARKER_C)
static char sccsid_p_h[] = "@(#)XrtGaMarkerP.h	1.16   00/03/21     KL Group Inc.";
#endif

/* Any necessary Motif X or Xt headers. */
#include <X11/IntrinsicP.h>
#include <X11/ObjectP.h>

/*
 * Include public header file for this object
 */
#include "XrtGaMarker.h"

/*
 * Include header for defining the impl structure
 */
#include "impl.h"

/**
 * Class part for the XrtGaMarker object. Should not add anything here,
 */
typedef struct {
   caddr_t extension;
} XmXrtGaMarkerClassPart;

/**
 * Class record for XrtGaMarker object. Include ours and all superclasses class
 * parts.
 * \sa XmXrtGaMarkerClassPart
 */
typedef struct {
    ObjectClassPart             	object_class;
    XmXrtGaMarkerClassPart        	marker_class;
} XmXrtGaMarkerClassRec;

externalref XmXrtGaMarkerClassRec xmXrtGaMarkerClassRec;

/**
 *	The XrtGaMarker instance record.
 */
typedef struct {
    XrtGaWidgetType     		 widget_type;   /**< Type of object */
    XrtGaDrawStruct     		*draw_struct;   /**< Ptr to XrtGaDrawStruct */
	XrtGaFunctionStruct			*functions;     /**< Ptr to XrtGaFunctionStruct */
	XrtGaMethodStruct 			 methods;       /**< XrtGaMethodStruct. */
	XrtGaValueListenerStruct	 value_listeners;

	/*
	 *-------------------------------------------------------------------------
	 *	Resources
	 *-------------------------------------------------------------------------
	 */
	Pixel				background;			/**< #XmNbackground */
	Dimension			width;				/**< #XmNwidth */
	XrtGaObject			circular_scale;		/**< #XmNxrtGaCircularScale */
	Boolean				debug;				/**< #XmNxrtGaDebug */
	XrtGaDrawFunc		draw_func;			/**< #XmNxrtGaDrawFunc */
	XrtGaImage			image;				/**< #XmNxrtGaImage */
	Boolean				image_rotate;		/**< #XmNxrtGaImageRotate */
	XrtGaMarkerType		marker_type;		/**< #XmNxrtGaMarkerType */
	double				inner_radius;		/**< #XmNxrtGaInnerRadius */
	Boolean				is_showing;			/**< #XmNxrtGaIsShowing */
	double				outer_radius;		/**< #XmNxrtGaOuterRadius */

    /* Private variables */
	XrtGaObject		object;				/**< Back pointer to object. */
	Position		x;					/**< position of x origin  */
	Position		y;					/**< position of y origin */
	Dimension		offset;				/**< Calculated position of  the marker
										   in pixels related to radius */
	Dimension		length;				/**< Computed length in pixels */
	double			adjusted_angle;		/**< copy of angle for switch */

	XrtGaImage		output_image;		/**< Pixmap to rotate into. */


} XrtGaMarkerImpl;

/**
 * The part for our XrtGaMarker object.
 */
typedef struct {
	XrtGaMarkerImpl			impl;
} XmXrtGaMarkerPart;

/**
 * Record of our part and all superclass parts.
 * \sa XmXrtGaMarkerPart
 */
typedef struct _XmXrtGaMarkerRec {
    ObjectPart  	            object;
	XmXrtGaMarkerPart			marker;
} XmXrtGaMarkerRec;

/** \internal
 * Macro to return the impl structure given an XrtGaMarker object.
 * \sa XrtGaMarkerImpl
 */
#define XrtGetMarkerImpl(w)	&((XmXrtGaMarkerRec *) (w))->marker.impl

typedef Widget XrtGaMarkerObject;

/*
 * Prototypes for global (non-public) functions exported by this object
 */

#endif  /* XRTGAMARKERP_H */

