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

#ifndef  XRTGASWITCHP_H
#define XRTGASWITCHP_H

/** \file XrtGaSwitchP.h
 * Private header for the XrtGaSwitch object,.
 * \version 1.25
 * \date 00/03/21
 * \author KL Group Inc.
 *
 * <A HREF="http://www.klgroup.com">http://www.klgroup.com<A>
 */

#if defined(NDEBUG) && defined(XRTGASWITCH_C)
static char sccsid_p_h[] = "@(#)XrtGaSwitchP.h	1.25   00/03/21     KL Group Inc.";
#endif

/* Any necessary Motif X or Xt headers. */
#include <X11/IntrinsicP.h>
#include <X11/ObjectP.h>

/*
 * Include public header file for this object
 */
#include "XrtGaSwitch.h"

/*
 * Include header for defining the impl structure
 */
#include "impl.h"

/**
 * Class part for the XrtGaSwitch object. Should not add anything here,
 */
typedef struct {
   caddr_t extension;
} XmXrtGaSwitchClassPart;

/**
 * Class record for XrtGaSwitch object. Include ours and all superclasses class
 * parts.
 * \sa XmXrtGaSwitchClassPart
 */
typedef struct {
    ObjectClassPart             	object_class;
    XmXrtGaSwitchClassPart        	switch_class;
} XmXrtGaSwitchClassRec;

externalref XmXrtGaSwitchClassRec xmXrtGaSwitchClassRec;

/**
 *	The XrtGaSwitch instance record.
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
	Pixel					background;				/**< #XmNbackground */
	XrtGaObject 			circular_scale;			/**< #XmNxrtGaCircularScale */
	Boolean 				continuous;				/**< #XmNxrtGaContinuous */
	Boolean					debug;					/**< #XmNxrtGaDebug */
	XrtGaDrawFunc 			draw_func;				/**< #XmNxrtGaDrawFunc */
	XrtGaImage 				image;					/**< #XmNxrtGaImage */
	Boolean					image_rotate;			/**< #XmNxrtGaImageRotate */
	double 					increment_value;		/**< #XmNxrtGaIncrementValue */
	XrtGaInteractionType	interaction_type;		/**< #XmNxrtGaInteractionType */
	Boolean					is_showing;				/**< #XmNxrtGaIsShowing */
	Boolean 				multiple_turn_enabled;	/**< #XmNxrtGaMultipleTurnEnabled */
	double 					multiple_turn_value;	/**< #XmNxrtGaMultipleTurnValue */
	double 					radius;					/**< #XmNxrtGaRadius */
	double 					value;					/**< #XmNxrtGaValue */
	XtCallbackList			value_changed_callback;	/**< #XmNxrtGaValueChangedCallback */
	XrtGaSwitchType			switch_type;			/**< #XmNxrtGaSwitchType */

    /*
	 *-------------------------------------------------------------------------
	 *	Private Variables
	 *-------------------------------------------------------------------------
	 */
	Dimension		width;			/**< Internal width. */
	Dimension		height;			/**< Internal height. */
	Position		x;              /**< Internal X position. */
	Position		y;              /**< Internal Y position. */
	XrtGaObject		object;			/**< Back pointer to object. */
	double			adjusted_angle; /**< Angle normalized to 0 -> 360 degrees. */
	Dimension		radius_size;	/**< Our computed radius. */
	XrtGaList		listeners;		/**< List of objects interested in
										   getting value updates */
	XEvent         *event;			/**< Event for value changed CB */
	XrtGaImage		output_image;	/**< Pixmap to rotate into. */
	Boolean			is_multi_turn;	/**< Multi-turn criteria ok? */
} XrtGaSwitchImpl;

/**
 * The part for our XrtGaSwitch object.
 */
typedef struct {
	XrtGaSwitchImpl			impl;
} XmXrtGaSwitchPart;

/**
 * Record of our part and all superclass parts.
 * \sa XmXrtGaSwitchPart
 */
typedef struct _XmXrtGaSwitchRec {
    ObjectPart  	            object;
	XmXrtGaSwitchPart			_switch;
} XmXrtGaSwitchRec;

/** \internal
 * Macro to return the impl structure given an XrtGaSwitch object.
 * \sa XrtGaSwitchImpl
 */
#define XrtGetSwitchImpl(w)	&((XmXrtGaSwitchRec *) (w))->_switch.impl

typedef Widget XrtGaSwitchObject;

/*
 * Prototypes for global (non-public) functions exported by this object
 */
extern void xrtga_handleSwitchUserAction(
#ifndef _NO_PROTO
		Widget w, XEvent *event, String *params,
		Cardinal *nparams, XtPointer data
#endif
);

#endif  /* XRTGASWITCHP_H */

