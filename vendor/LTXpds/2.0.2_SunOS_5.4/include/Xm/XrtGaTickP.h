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

#ifndef XRTGATICKP_H
#define XRTGATICKP_H

/** \file XrtGaTickP.h
 * Private header for the XrtGaTick object.
 * \version 1.18
 * \date 00/03/21
 * \author KL Group Inc.
 *
 * <A HREF="http://www.klgroup.com">http://www.klgroup.com<A>
 */

#if defined(NDEBUG) && defined(XRTGATICK_C)
static char	sccsid_p[] = "@(#)XrtGaTickP.h	1.18 00/03/21 KL Group Inc.";
#endif

/* Any necessary Motif X or Xt headers. */
#include <X11/IntrinsicP.h>
#include <X11/ObjectP.h>

/*
 * Include public header file for this object
 */
#include "XrtGaTick.h"

/*
 * Include header for defining the impl structure
 */
#include "impl.h"

/**
 * Class part for the XrtGaTick object. Should not add anything here,
 */
typedef struct {
   caddr_t extension;
} XmXrtGaTickClassPart;

/**
 * Class record for XrtGaTick object. Include ours and all superclasses class
 * parts.
 * \sa XmXrtGaTickClassPart
 */
typedef struct {
    ObjectClassPart             	object_class;
    XmXrtGaTickClassPart        	tick_class;
} XmXrtGaTickClassRec;

externalref XmXrtGaTickClassRec xmXrtGaTickClassRec;

/**
 *	The XrtGaTick instance record.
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
    /* Resources */
	Pixel			background;		        /**< #XmNbackground */
	XmFontList		font_list;		        /**< #XmNfontList */
	Dimension		width;			        /**< #XmNwidth */
	Boolean			automatic;		        /**< #XmNxrtGaAutomatic */
	Boolean			debug;			        /**< #XmNxrtGaDebug */
	Boolean			draw_labels;	        /**< #XmNxrtGaDrawLabels */
	double			increment_value;        /**< #XmNxrtGaIncrementValue */
	double			inner_extent;	        /**< #XmNxrtGaInnerExtent */
	Boolean			is_showing;				/**< #XmNxrtGaIsShowing */
	double			label_extent;	        /**< #XmNxrtGaLabelExtent */
	char *			(*label_func)();		/**< #XmNxrtGaLabelFunc */
	double			offset;			        /**< #XmNxrtGaOffset */
	double			outer_extent;	        /**< #XmNxrtGaOuterExtent */
	int				precision;		        /**< #XmNxrtGaPrecision */
	Boolean			precision_use_default;  /**< #XmNxrtGaPrecisionUseDefault */
	XrtGaObject		scale;			        /**< #XmNxrtGaScale */
	double			start_value;	        /**< #XmNxrtGaStartValue */
	double			stop_value;		        /**< #XmNxrtGaStopValue */
	XrtGaTickType   tick_type;		        /**< #XmNxrtGaTickType */

	/*
	 *-------------------------------------------------------------------------
	 *	Private Variables
	 *-------------------------------------------------------------------------
	 */

	XrtGaObject		object;				/**< Back pointer to object. */
} XrtGaTickImpl;

/**
 * The part for our XrtGaTick object.
 */
typedef struct {
	XrtGaTickImpl			impl;
} XmXrtGaTickPart;

/**
 * Record of our part and all superclass parts.
 * \sa XmXrtGaTickPart
 */
typedef struct _XmXrtGaTickRec {
    ObjectPart  	            object;
	XmXrtGaTickPart				tick;
} XmXrtGaTickRec;

/** \internal
 * Macro to return the impl structure given an XrtGaTick object.
 * \sa XrtGaTickImpl
 */
#define XrtGetTickImpl(w)	&((XmXrtGaTickRec *) (w))->tick.impl

typedef Widget XrtGaTickObject;

/*
 * Prototypes for global (non-public) functions exported by this object
 */

#endif  /* XRTGATICKP_H */

