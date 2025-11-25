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

#ifndef XRTGACOUNTERP_H
#define XRTGACOUNTERP_H

/** \file XrtGaCounterP.h
 * Private header for the XrtGaCounter object,.
 * \version 1.23
 * \date 00/03/21
 * \author KL Group Inc.
 *
 * <A HREF="http://www.klgroup.com">http://www.klgroup.com<A>
 */

#if defined(NDEBUG) && defined(XRTGACOUNTER_C)
static char sccsid_p_h[] = "@(#)XrtGaCounterP.h	1.23   00/03/21     KL Group Inc.";
#endif

/* Any necessary Motif X or Xt headers. */
#include <X11/IntrinsicP.h>
#include <X11/ObjectP.h>

/*
 * Include public header file for this object
 */
#include "XrtGaCounter.h"

/*
 * Include header for defining the impl structure
 */
#include "impl.h"

/**
 * Class part for the XrtGaCounter object. Should not add anything here,
 */
typedef struct {
   caddr_t extension;
} XmXrtGaCounterClassPart;

/**
 * Class record for XrtGaCounter object. Include ours and all superclasses class
 * parts.
 * \sa XmXrtGaCounterClassPart
 */
typedef struct {
    ObjectClassPart             	object_class;
    XmXrtGaCounterClassPart        	counter_class;
} XmXrtGaCounterClassRec;

externalref XmXrtGaCounterClassRec xmXrtGaCounterClassRec;

/**
 *	The XrtGaCounter instance record.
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

	XmFontList			font_list;				/**< #XmNfontList */
	Dimension			height;					/**< #XmNheight */
	Dimension			width;					/**< #XmNwidth */
	Position			x;						/**< #XmNx */
	Position			y;						/**< #XmNy */
    XrtGaBackground     background;             /**< #XmNbackground */
    XrtGaBorder         border;                 /**< #XmNxrtGaBorder */
	Dimension			border_width;			/**< #XmNxrtGaBorderWidth */
    Boolean             debug;                  /**< #XmNxrtGaDebug */
    int                 decimal_places;         /**< #XmNxrtGaDecimalPlaces */
    Pixel               digit_background_color; /**< #XmNxrtGaDigitBackgroundColor */
    Pixel               digit_foreground_color; /**< #XmNxrtGaDigitForegroundColor */
    XrtGaImage          image;                  /**< #XmNxrtGaImage */
    XrtGaImageLayout    image_layout;           /**< #XmNxrtGaImageLayout */
	Boolean				is_showing;				/**< #XmNxrtGaIsShowing */
    int                 num_digits;             /**< #XmNxrtGaNumDigits */
	XrtGaAlignment		reset_alignment;		/**< #XmNxrtGaResetAlignment */
	Pixel				reset_background_color;	/**< #XmNxrtGaResetBackgroundColor */
	Dimension			reset_height;			/**< #XmNxrtGaResetHeight */
    XrtGaImage          reset_image;			/**< #XmNxrtGaResetImage */
	Dimension			reset_offset;			/**< #XmNxrtGaResetOffset */
	XrtGaShape			reset_shape;			/**< #XmNxrtGaResetShape */
    Boolean             reset_show;             /**< #XmNxrtGaResetShow */
	Dimension			reset_width;			/**< #XmNxrtGaResetWidth */
    Dimension           spacing_horizontal;     /**< #XmNxrtGaSpacingHorizontal */
    Dimension           spacing_vertical;       /**< #XmNxrtGaSpacingVertical */
    int                 transition_rate;        /**< #XmNxrtGaTransitionRate */
    int                 transition_steps;       /**< #XmNxrtGaTransitionSteps */
    Boolean             use_transition;         /**< #XmNxrtGaUseTransition */
    double              value;                  /**< #XmNxrtGaValue */
    XtCallbackList      value_changed_callback; /**< #XmNxrtGaValueChangedCallback */

	/*
	 *-------------------------------------------------------------------------
	 *	Private data
	 *-------------------------------------------------------------------------
	 */

	Pixel				foreground; /* used only to calc border colors */
	Dimension			cell_width;
	Dimension			cell_height;
	Position			digit_offset_x;	/** \internal */
	Position			digit_offset_y;
	Position			first_cell_x;	/** left position of first
											drawn cell */
	Position			cell_y;			/** top position of cell */
	XRectangle			reset_rect;
	XRectangle			clip;
	char			   *str_value;

	/* transition mode parameters */
    int                 transition_steps_i; /**< internal value of
	   #XmNxrtGaTransitionSteps (fixed to be = 1 in case original is <= 0)*/
	XtIntervalId		timer_id;
	Boolean				do_transition;
	Boolean				value_changed_in_transition;  /**< \internal 
			set to True in set_arg_list() if value changes during
			transition. Will postpone handle_value() and Repaint()
			after current transition is completed */
											 
	int					transition_step;   /**< \internal next trans. step 
										(range: 1 - transition_steps */
	double				transition_offset; /**< value of one transiton step*/
	int				   	transition_pos;	/**< \internal transition
										   starts at this position */
	Boolean				forward_transition;

	XrtGaList			listeners;		/**< List of objects interested in 
										   getting value updates */
	XrtGaObject			object;			/**< Reference to object */
	XrtGaCallbackStruct	cb_struct;		/**< \internal Structure used for
										   Expose & Resize CBs */
	XEvent			   *event;			/**< Event for value changed CB */
} XrtGaCounterImpl;

/**
 * The part for our XrtGaCounter object.
 */
typedef struct {
	XrtGaCounterImpl			impl;
} XmXrtGaCounterPart;

/**
 * Record of our part and all superclass parts.
 * \sa XmXrtGaCounterPart
 */
typedef struct _XmXrtGaCounterRec {
    ObjectPart  	            object;
	XmXrtGaCounterPart			counter;
} XmXrtGaCounterRec;

/** \internal
 * Macro to return the impl structure given an XrtGaCounter object.
 * \sa XrtGaCounterImpl
 */
#define XrtGetCounterImpl(w)	&((XmXrtGaCounterRec *) (w))->counter.impl

typedef Widget XrtGaCounterObject;

/*
 * Prototypes for global (non-public) functions exported by this object
 */

#endif  /* XRTGACOUNTERP_H */

