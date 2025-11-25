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

#ifndef  XRTGASTATEP_H
#define XRTGASTATEP_H

/** \file XrtGaStateP.h
 * Private header for the XrtGaState object,.
 * \version 1.24
 * \date 00/03/21
 * \author KL Group Inc.
 *
 * <A HREF="http://www.klgroup.com">http://www.klgroup.com<A>
 */

#if defined(NDEBUG) && defined(XRTGASTATE_C)
static char	sccsid_p_h[] = "@(#)XrtGaStateP.h	1.24       00/03/21     KL Group Inc.";
#endif

/* Any necessary Motif X or Xt headers. */
#include <X11/IntrinsicP.h>
#include <X11/ObjectP.h>

/*
 * Include public header file for this object
 */
#include "XrtGaState.h"

/*
 * Include header for defining the impl structure
 */
#include "impl.h"

/**
 * Class part for the XrtGaState object. Should not add anything here,
 */
typedef struct {
   caddr_t extension;
} XmXrtGaStateClassPart;

/**
 * Class record for XrtGaState object. Include ours and all superclasses class
 * parts.
 * \sa XmXrtGaStateClassPart
 */
typedef struct _XmXrtGaStateClassRec {
    ObjectClassPart             	object_class;
    XmXrtGaStateClassPart        	state_class;
} XmXrtGaStateClassRec;

externalref XmXrtGaStateClassRec xmXrtGaStateClassRec;

/**
 *	The XrtGaState instance record.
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
    XmFontList          font_list;                      /**< #XmNfontList */
    Pixel               foreground;                     /**< #XmNforeground */
    XrtGaAlignment      alignment;                      /**< #XmNxrtGaAlignment */
    Boolean             alignment_use_default;          /**< #XmNxrtGaAlignmentUseDefault */
    double              angle;                          /**< #XmNxrtGaAngle */
    Boolean             angle_use_default;              /**< #XmNxrtGaAngleUseDefault */
	XrtGaObject			circular_scale;					/**< #XmNxrtGaCircularScale */
    Boolean             debug;                          /**< #XmNxrtGaDebug */
	Boolean				is_showing;						/**< #XmNxrtGaIsShowing */
    Boolean             line_display;                   /**< #XmNxrtGaLineDisplay */
    double              line_inner_radius;              /**< #XmNxrtGaLineOuterRadius */
    Boolean             line_inner_radius_use_default;  /**< #XmNxrtGaLineOuterRadiusUseDefault */
    double              line_outer_radius;              /**< #XmNxrtGaLineOuterRadius */
    Boolean             line_outer_radius_use_default;  /**< #XmNxrtGaLineOuterRadiusUseDefault */
    XrtGaLinePattern    line_pattern;                   /**< #XmNxrtGaLinePattern */
    int                 line_thickness;                 /**< #XmNxrtGaLineThickness */
    Boolean             offset_use_default;             /**< #XmNxrtGaOffsetUseDefault */
    Position            offset_x;                       /**< #XmNxrtGaOffsetX */
    Position            offset_y;                       /**< #XmNxrtGaOffsetY */
    String              text;                           /**< #XmNxrtGaText */

	/*
	 *-------------------------------------------------------------------------
	 *	Private Variables
	 *-------------------------------------------------------------------------
	 */
	XrtGaObject			object;			/**< Back pointer to object */
	Position			x;				/**< X position of state */
	Position			y;              /**< Y position of state */
	Position			y_adjust;		/**< Y Text Pos adjustment */
	Position			x_origin; 		/**< X position of scale center */
	Position			y_origin;       /**< Y position of scale center */
	Dimension			width;		    /**< Width of text */
	Dimension			height;			/**< Height of text */
	double				adjusted_angle; /**< Normalized angle (0 -> 360 degrees) */
} XrtGaStateImpl;

/**
 * The part for our XrtGaState object.
 */
typedef struct {
	XrtGaStateImpl			impl;
} XmXrtGaStatePart;

/**
 * Record of our part and all superclass parts.
 * \sa XmXrtGaStatePart
 */
typedef struct _XmXrtGaStateRec {
    ObjectPart  	            object;
	XmXrtGaStatePart			state;
} XmXrtGaStateRec;

/** \internal
 * Macro to return the impl structure given an XrtGaState object.
 * \sa XrtGaStateImpl
 */
#define XrtGetStateImpl(w)	&((XmXrtGaStateRec *) (w))->state.impl

typedef Widget XrtGaStateObject;

/*
 * Prototypes for global (non-public) functions exported by this object
 */

/* Called to adjust state labels so they do not overlap */
extern Boolean
xrtga_avoidStateCollisions(
	XrtGaList state_list
);

/* Routine to compare two states based on adjusted_angle. */
extern int
xrtga_stateCompareProc(
	XtPointer item1, XtPointer item2
);

/* Find the closest state to the given position */
double
xrtga_getClosestState(
	XrtGaList state_list, Position x, Position y, int *state
);

/* Find the closest state based on angle and return its value */
double
xrtga_getStateValueFromAngle(
	XrtGaList state_list, double angle,
	double start_angle, double stop_angle,
	XrtGaDirection direction, Boolean full_circle
);

#endif  /* XRTGASTATEP_H */

