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

#ifndef XRTGALINEARSCALEP_H
#define XRTGALINEARSCALEP_H

/** \file XrtGaLinearScaleP.h
 * Private header for the XrtGaLinearScale obejct.
 * \version 1.21
 * \date 00/03/21
 * \author KL Group Inc.
 *
 * <A HREF="http://www.klgroup.com">http://www.klgroup.com<A>
 */

#if defined(NDEBUG) && defined(XRTGALINERSCALE_C)
static char	sccsid_p_h[] = "@(#)XrtGaLinearScaleP.h	1.21	00/03/21	KL Group Inc.";
#endif

/* Any necessary Motif X or Xt headers. */
#include <X11/IntrinsicP.h>
#include <X11/ObjectP.h>

/*
 * Include public header file for this object
 */
#include "XrtGaLinearScale.h"

/*
 * Include header for defining the impl structure
 */
#include "impl.h"

/**
 * Class part for the XrtGaLinearScale object. Should not add anything here,
 */
typedef struct {
   caddr_t extension;
} XmXrtGaLinearScaleClassPart;

/**
 * Class record for XrtGaLinearScale object. Include ours and all superclasses class
 * parts.
 * \sa XmXrtGaLinearScaleClassPart
 */
typedef struct {
    ObjectClassPart             	object_class;
    XmXrtGaLinearScaleClassPart     linearscale_class;
} XmXrtGaLinearScaleClassRec;

externalref XmXrtGaLinearScaleClassRec xmXrtGaLinearScaleClassRec;

/**
 *	The XrtGaLinearScale instance record.
 */
typedef struct {
    XrtGaWidgetType        	 widget_type;  /**< Type of object */
    XrtGaDrawStruct        	*draw_struct;  /**< Ptr to #XrtGaDrawStruct */
	XrtGaFunctionStruct    	*functions;    /**< Ptr to #XrtGaFunctionStruct */
	XrtGaMethodStruct 	   	 methods;      /**< #XrtGaMethodStruct. */
	XrtGaValueListenerStruct value_listeners;

	/*
	 *-------------------------------------------------------------------------
	 *	Resources
	 *-------------------------------------------------------------------------
	 */
	Pixel				background;				/**< #XmNxrtbackground */
	Boolean				allow_transform;		/**< #XmNxrtGaAllowTransform */
	Dimension			width;					/**< #XmNwidth */
	Dimension 			height;         		/**< #XmNheight */
	Position			x;              		/**< #XmNx */
	Position			y;              		/**< #XmNy */
	Boolean				debug;					/**< #XmNxrtGaDebug */
	XrtGaDirection		direction;				/**< #XmNxrtGaDirection */
	double				max;					/**< #XmNxrtGaMax */
	double				min;            		/**< #XmNxrtGaMin */
	unsigned char		orientation;			/**< #XmNxrtGaOrientation */
	XtCallbackList		transform_callback; 	/**< #XmNxrtGaTransformCallback */

    /*
	 *-------------------------------------------------------------------------
	 *	Private Variables
	 *-------------------------------------------------------------------------
	 */
	Boolean				width_use_default;		/**< Calculate value for
												   width? */
	Boolean				height_use_default;     /**< Calculate value for
												   height? */
	Boolean				x_use_default;          /**< Calculate value for x? */
	Boolean				y_use_default;          /**< Calculate value for y? */
	XrtGaObject			object;                 /**< Back pointer to object */
} XrtGaLinearScaleImpl;

/**
 * The part for our XrtGaLinearScale  object.
 */
typedef struct {
	XrtGaLinearScaleImpl			impl;
} XmXrtGaLinearScalePart;

/**
 * Record of our part and all superclass parts.
 * \sa XmXrtGaLinearScalePart
 */
typedef struct _XmXrtGaLinearScaleRec {
    ObjectPart  	            object;
	XmXrtGaLinearScalePart		linearscale;
} XmXrtGaLinearScaleRec;

/** \internal
 * Macro to return the impl structure given an XrtGaLinearScale object.
 * \sa XrtGaLinearScaleImpl
 */
#define XrtGetLinearScaleImpl(w)	&((XmXrtGaLinearScaleRec *) (w))->linearscale.impl

typedef Widget XrtGaLinearScaleObject;

/*
 * Prototypes for global (non-public) functions exported by this object
 */
extern void xrtga_handleLinearScaleZoom(
#ifndef _NO_PROTO
		Widget w, XEvent *event, String *params,
		Cardinal *nparams, XtPointer data
#endif
);

extern void xrtga_handleLinearScaleTranslate(
#ifndef _NO_PROTO
		Widget w, XEvent *event, String *params,
		Cardinal *nparams, XtPointer data
#endif
);

extern void xrtga_handleLinearScaleMap(
#ifndef _NO_PROTO
	Widget w, XEvent *event, String *params, Cardinal *nparams
#endif
);

extern Boolean
xrtga_linearScaleMap(
#ifndef _NO_PROTO
	XrtGaObject scale_object, XrtGaMapResult *map
#endif
);

extern Boolean
xrtga_linearScaleUnmap(
#ifndef _NO_PROTO
	XrtGaObject scale_object, XrtGaMapResult *map
#endif
);

#endif  /* XRTGALINEARSCALEP_H */

