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

#ifndef XRTGANEEDLEP_H
#define XRTGANEEDLEP_H

/** \file XrtGaNeedleP.h
 * Private header for the XrtGaNeedle object,.
 * \version 1.22
 * \date 00/03/21
 * \author KL Group Inc.
 *
 * <A HREF="http://www.klgroup.com">http://www.klgroup.com<A>
 */

#if defined(NDEBUG) && defined(XRTGANEEDLE_C)
static char sccsid_p_h[] = "@(#)XrtGaNeedleP.h	1.22   00/03/21     KL Group Inc.";
#endif

/* Any necessary Motif X or Xt headers. */
#include <X11/IntrinsicP.h>
#include <X11/ObjectP.h>

/*
 * Include public header file for this object
 */
#include "XrtGaNeedle.h"

/*
 * Include header for defining the impl structure
 */
#include "impl.h"

/**
 * Class part for the XrtGaNeedle object. Should not add anything here,
 */
typedef struct {
   caddr_t extension;
} XmXrtGaNeedleClassPart;

/**
 * Class record for XrtGaNeedle object. Include ours and all superclasses class
 * parts.
 * \sa XmXrtGaNeedleClassPart
 */
typedef struct {
    ObjectClassPart             	object_class;
    XmXrtGaNeedleClassPart        	needle_class;
} XmXrtGaNeedleClassRec;

externalref XmXrtGaNeedleClassRec xmXrtGaNeedleClassRec;

/**
 *	The XrtGaNeedle instance record.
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
	Pixel					background;			/**< #XmNbackground */
	Dimension				width;				/**< #XmNwidth */
	XrtGaObject				circular_scale;		/**< #XmNxrtGaCircularScale */
	Boolean					debug;				/**< #XmNxrtGaDebug */
	XrtGaDrawFunc			draw_func;			/**< #XmNxrtGaDrawFunc */
	XrtGaInteractionType	interaction_type;	/**< #XmNxrtGaInteractionType */
	Boolean					is_showing;			/**< #XmNxrtGaIsShowing */
	double					length;				/**< #XmNxrtGaLength */
	XrtGaNeedleType			needle_type;		/**< #XmNxrtGaNeedleType */
	double					value;				/**< #XmNxrtGaValue */
	XtCallbackList			value_changed_callback; /**< #XmNxrtGaValueChangedCallback */
	
    /* Private variables */
	XrtGaObject		object;				/**< Back pointer to object. */
	Position		x_origin;			/**< X position of the needle. */
	Position		y_origin;			/**< Y position of the needle. */
	Dimension		draw_length;		/**< Compute drawing length */
	double			angle; 				/**< Calculated angle */
	XEvent		   *event;				/**< Event for value changed CB */
	XrtGaList		listeners;			/**< List of objects interested in
										     getting value updates */
} XrtGaNeedleImpl;

/**
 * The part for our XrtGaNeedle object.
 */
typedef struct {
	XrtGaNeedleImpl			impl;
} XmXrtGaNeedlePart;

/**
 * Record of our part and all superclass parts.
 * \sa XmXrtGaNeedlePart
 */
typedef struct _XmXrtGaNeedleRec {
    ObjectPart  	            object;
	XmXrtGaNeedlePart			needle;
} XmXrtGaNeedleRec;

/** \internal
 * Macro to return the imple structure given an XrtGaNeedle object.
 * \sa XrtGaNeedleImpl
 */
#define XrtGetNeedleImpl(w)	&((XmXrtGaNeedleRec *) (w))->needle.impl

typedef Widget XrtGaNeedleObject;

/*
 * Prototypes for global (non-public) functions exported by this object
 */

extern void xrtga_handleNeedleUserAction(
#ifndef _NO_PROTO
		Widget w, XEvent *event, String *params,
		Cardinal *nparams, XtPointer data
#endif
);

#endif  /* XRTGANEEDLEP_H */

