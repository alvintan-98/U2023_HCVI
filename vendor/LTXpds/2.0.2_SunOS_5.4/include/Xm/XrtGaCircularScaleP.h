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

#ifndef XRTCIRCULARSCALEP_H
#define XRTCIRCULARSCALEP_H

/** \file XrtGaCircularScaleP.h
 * Private header for the XrtGaCircularScale object,.
 * \version 1.22
 * \date 00/03/21
 * \author KL Group Inc.
 *
 * <A HREF="http://www.klgroup.com">http://www.klgroup.com<A>
 */

#if defined(NDEBUG) && defined(CIRCULAR_SCALE_C)
static char sccsid_p_h[] = "@(#)XrtGaCircularScaleP.h	1.22   00/03/21     KL Group Inc.";
#endif

/* Any necessary Motif X or Xt headers. */
#include <X11/IntrinsicP.h>
#include <X11/ObjectP.h>

/*
 * Include public header file for this object
 */
#include "XrtGaCircularScale.h"

/*
 * Include header for defining the impl structure
 */
#include "impl.h"

/**
 * Class part for the XrtGaCircularScale object. Should not add anything here,
 */
typedef struct {
   caddr_t extension;
} XmXrtGaCircularScaleClassPart;

/**
 * Class record for XrtGaCircularScale object. Include ours and all superclasses class
 * parts.
 * \sa XmXrtGaCircularScaleClassPart
 */
typedef struct {
    ObjectClassPart             	object_class;
    XmXrtGaCircularScaleClassPart	circular_scale_class;
} XmXrtGaCircularScaleClassRec;

externalref XmXrtGaCircularScaleClassRec xmXrtGaCircularScaleClassRec;

/**
 *	The XrtGaCircularScale instance record.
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
	Pixel			background;			/**< #XmNbackground */
	Boolean			allow_transform;	/**< #XmNxrtGaAllowTransform */
	Boolean			debug;				/**< #XmNxrtGaDebug */
	XrtGaDirection	direction;			/**< #XmNxrtGaDirection */
	double			max;				/**< #XmNxrtGaMax */
	double			min;				/**< #XmNxrtGaMin */
	Dimension		radius_size;		/**< #XmNxrtGaRadius */
	double			start_angle;		/**< #XmNxrtGaStartAngle */
	double			stop_angle;			/**< #XmNxrtGaStopAngle */
	XtCallbackList	transform_callback; /**< #XmNxrtGaTransformCallback */
	Position		x_origin;			/**< #XmNxrtGaXOrigin */
	Position		y_origin;			/**< #XmNxrtGaYOrigin */

	/*
	 *-------------------------------------------------------------------------
	 *	Resources
	 *-------------------------------------------------------------------------
	 */
	XrtGaObject		object;				/**< Back pointer to object. */
	double			start_angle_i;		/**< Internal value for start angle */
	double			stop_angle_i;		/**< Internal value for stop angle */
} XrtGaCircularScaleImpl;

/**
 * The part for our XrtGaCircularScale object.
 */
typedef struct {
	XrtGaCircularScaleImpl	impl;
} XmXrtGaCircularScalePart;

/**
 * Record of our part and all superclass parts.
 * \sa XmXrtGaCircularScalePart
 */
typedef struct _XmXrtGaCircularScaleRec {
    ObjectPart				object;
	XmXrtGaCircularScalePart	circular_scale;
} XmXrtGaCircularScaleRec;

/** \internal
 * Macro to return the imple structure given an XrtGaCircularScale object.
 * \sa XrtGaCircularScaleImpl
 */
#define XrtGetCircularScaleImpl(w)	&((XmXrtGaCircularScaleRec *) (w))->circular_scale.impl

typedef Widget XrtGaCircularScaleObject;

/*
 * Prototypes for global (non-public) functions exported by this object
 */

extern void xrtga_handleCircularScaleZoom(Widget w, XEvent *event,
										  String *params, Cardinal *nparams,
										  XtPointer data);
extern void xrtga_handleCircularScaleTranslate(Widget w, XEvent *event,
											   String *params,
											   Cardinal *nparams,
											   XtPointer data);
extern void xrtga_handleCircularScaleMap(Widget w, XEvent *event,
										 String *params, Cardinal *nparams);
extern Boolean xrtga_withinScaleBounds(XrtGaObject scale_object, Position x,
									   Position y, double *size,
									   double *distance);

extern Boolean xrtga_circularScaleMap(XrtGaObject scale_object,
									  XrtGaMapResult *map);

extern Boolean xrtga_circularScaleUnmap(XrtGaObject scale_object,
										XrtGaMapResult *map);

#endif  /* CIRCULAR_SCALEP_H */
