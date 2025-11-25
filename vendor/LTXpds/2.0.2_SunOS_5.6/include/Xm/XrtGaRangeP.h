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

#ifndef XRTGARANGEP_H
#define XRTGARANGEP_H

/** \file XrtGaRangeP.h
 * Private header for the XrtGaRange object,.
 * \version 1.20
 * \date 00/03/21
 * \author KL Group Inc.
 *
 * <A HREF="http://www.klgroup.com">http://www.klgroup.com<A>
 */

#if defined(NDEBUG) && defined(XRTGARANGE_C)
static char	sccsid_p_h[] = "@(#)XrtGaRangeP.h	1.20	00/03/21	KL Group Inc.";
#endif

/* Any necessary Motif X or Xt headers. */
#include <X11/IntrinsicP.h>
#include <X11/ObjectP.h>

/*
 * Include public header file for this object
 */
#include "XrtGaRange.h"

/*
 * Include header for defining the impl structure
 */
#include "impl.h"

/**
 * Class part for the XrtGaRange object. Should not add anything here,
 */
typedef struct {
   caddr_t extension;
} XmXrtGaRangeClassPart;

/**
 * Class record for XrtGaRange object. Include ours and all superclasses class
 * parts.
 * \sa XmXrtGaRangeClassPart
 */
typedef struct {
    ObjectClassPart             	object_class;
    XmXrtGaRangeClassPart        	range_class;
} XmXrtGaRangeClassRec;

externalref XmXrtGaRangeClassRec xmXrtGaRangeClassRec;

/**
 *	The XrtGaRange instance record.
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
    Pixel				background;	        /**< #XmNbackground */
	Boolean				debug;			    /**< #XmNxrtGaDebug */
	XrtGaImage			image;			    /**< #XmNxrtGaImage */
	XrtGaImageLayout	image_layout;	    /**< #XmNxrtGaImageLayout */
	double				inner_extent;	    /**< #XmNxrtGaInnerExtent */
	Boolean				is_showing;			/**< #XmNxrtGaIsShowing */
	double				offset;			    /**< #XmNxrtGaOffset */
	double				outer_extent;	    /**< #XmNxrtGaOuterExtent */
	XrtGaShape	 		shape;		    	/**< #XmNxrtGaShape */
	XrtGaObject			scale;			    /**< #XmNxrtGaScale */
	double				start_value;	    /**< #XmNxrtGaStartValue */
	double				stop_value;		    /**< #XmNxrtGaStopValue */

	/*
	 *-------------------------------------------------------------------------
	 *	Private Variables
	 *-------------------------------------------------------------------------
	 */
	Boolean			start_use_default;	/**< Use the set or calculated start value? */
	Boolean			stop_use_default;   /**< Use the set or calculated stop value? */
	XrtGaObject		object;				/**< Back pointer to object. */
	Dimension		width;				/**< Width */
	Dimension		height;             /**< Height */
	Position		x;                  /**< X (upper-left) */
	Position		y;                  /**< Y (upper-left) */
} XrtGaRangeImpl;

/**
 * The part for our XrtGaRange object.
 */
typedef struct {
	XrtGaRangeImpl			impl;
} XmXrtGaRangePart;

/**
 * Record of our part and all superclass parts.
 * \sa XmXrtGaRangePart
 */
typedef struct _XmXrtGaRangeRec {
    ObjectPart  	            object;
	XmXrtGaRangePart			range;
} XmXrtGaRangeRec;

/** \internal
 * Macro to return the impl structure given an XrtGaRange object.
 * \sa XrtGaRangeImpl
 */
#define XrtGetRangeImpl(w)	&((XmXrtGaRangeRec *) (w))->range.impl

typedef Widget XrtGaRangeObject;

/*
 * Prototypes for global (non-public) functions exported by this object
 */

#endif  /* XRTGARANGEP_H */

