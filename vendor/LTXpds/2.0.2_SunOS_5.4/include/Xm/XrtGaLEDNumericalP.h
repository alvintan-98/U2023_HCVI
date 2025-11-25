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

#ifndef XRTGALEDNUMERICALP_H
#define XRTGALEDNUMERICALP_H

/** \file XrtGaLEDNumericalP.h
 * Private header for the LED Numerical widget.
 * \version 1.23
 * \date 99/10/29
 * \author KL Group Inc.
 *
 * <A HREF="http://www.klgroup.com">http://www.klgroup.com<A>
 */

#if defined(XRTGALEDNUMERICAL_C) && defined(NDEBUG)
static char	sccsid_p_h[] = "@(#)XrtGaLEDNumericalP.h	1.23       99/10/29     KL Group Inc.";
#endif

/* Private header of Superclass */
#include <Xm/PrimitiveP.h>

/* Our public header */
#include "XrtGaLEDNumerical.h"

/*
 * Include header for defining the impl structure
 */
#include "impl.h"

/**
 * Constant for the geniric widget part index and the offset record
 * pointer definition.
 */
#define XmXrtGaLEDNumericalIndex	(XmPrimitiveIndex + 1)
extern XmOffsetPtr					xrtga_led_numerical_offsets;

/**
 * New fields for the XrtGaLEDNumerical widget class record.
 */
typedef struct {
	XtPointer	extension;
} XrtGaLEDNumericalClassPart;

/**
 * Full class record declaration.
 */
typedef struct {
    CoreClassPart 				core_class;
    XmPrimitiveClassPart 		primitive_class;
    XrtGaLEDNumericalClassPart	led_numerical_class;
} XmXrtGaLEDNumericalClassRec;

externalref XmXrtGaLEDNumericalClassRec xmXrtGaLEDNumericalClassRec;

/**
 *	The XrtGaLEDNumerical instance record.
 */
typedef struct {
    XrtGaWidgetType     		widget_type;  /**< Type of object */
    XrtGaDrawStruct     		draw_struct;  /**< Ptr to XrtGaDrawStruct */
	XrtGaFunctionStruct			functions;    /**< Ptr to XrtGaFunctionStruct */
	XrtGaValueListenerStruct	value_listeners;
	XrtGaList					object_list;  /**< List of all child objects */

	/*
	 *-------------------------------------------------------------------------
	 *	Resources
	 *-------------------------------------------------------------------------
	 */
    XrtGaBackground     background;             /**< #XmNbackground */
    Dimension           shadow_thickness;       /**< #XmNshadowThickness */
    XrtGaBorder         border;                 /**< #XmNxrtGaBorder */
    Boolean             debug;                  /**< #XmNxrtGaDebug */
	int					color_mix_percentage;	/**< #XmNxrtGaColorMmixPercentage */
    int                 decimal_places;         /**< #XmNxrtGaDecimalPlaces */
    Position            decimal_position;       /**< #XmNxrtGaDecimalPosition */
    Dimension           decimal_size;           /**< #XmNxrtGaDecimalSize */
	XtCallbackList		expose_callback;		/**< #XmNxrtGaExposeCallback */
    Boolean             fixed_decimal;          /**< #XmNxrtGaFixedDecimal */
    Boolean             leading_one;            /**< #XmNxrtGaLeadingOne */
    Boolean             leading_plus_minus;     /**< #XmNxrtGaLeadingPlusMinus */
    Boolean             leading_zeros;          /**< #XmNxrtGaLeadingZeros */
    int                 num_digits;             /**< #XmNxrtGaNumDigits */
    XrtGaImage          image;                  /**< #XmNxrtGaImage */
    XrtGaImageLayout    image_layout;           /**< #XmNxrtGaImageLayout */
    Pixel               on_color;               /**< #XmNxrtGaOnColor */
    Pixel               off_color;              /**< #XmNxrtGaOffColor */
    Boolean             repaint;                /**< #XmNxrtGaRepaint */
	XtCallbackList		resize_callback;		/**< #XmNxrtGaResizeCallback */
    Dimension           segment_spacing;        /**< #XmNxrtGaSegmentSpacing */
    Dimension           segment_width;          /**< #XmNxrtGaSegmentWidth */
	Position			slope_offset;			/**< #XmNxrtGaSlopeOffset */
    Dimension           spacing_horizontal;     /**< #XmNxrtGaSpacingHorizontal */
    Dimension           spacing_vertical;       /**< #XmNxrtGaSpacingVertical */
    String              text;                   /**< #XmNxrtGaText */
    double              value;                  /**< #XmNxrtGaValue */
    XtCallbackList      value_changed_callback; /**< #XmNxrtGaValueChangedCallback */
    XrtGaValueType      value_type;             /**< #XmNxrtGaValueType */

	/*
	 *-------------------------------------------------------------------------
	 *	Private data
	 *-------------------------------------------------------------------------
	 */

	char				leading_plus_minus_char;
	Boolean				draw_leading_one;
	String				internal_value;
	Position			first_drawn_digit_x;
	Position			first_digit_x;
	Position			leading_plus_minus_x;
	Position			leading_one_x;
	XRectangle			box;
	Dimension			digit_width;
	Dimension			digit_height;
    Dimension           segment_spacing_i;	/**< \internal
											   XmNxrtGaSegmentSpacing */ 
	Position			*decimal_pos;		/**<  positions of decimals*/
	Position			*comma_pos;			/**<  comma positions*/
	Position			*colon_pos;			/**<  positions of colons*/
	Boolean				off_color_set;		/**< did user set the
											   value of off_color */
	int					changed;			/**< \internal Widget change
											   indicator */
	Boolean				painted;			/**< \internal Widget ever been
											   drawn? */
	Boolean				resized;			/**< \internal Widget resized? */
	Widget				widget;				/**< \internal Backpointer to
												   widget */
	XrtGaCallbackStruct	cb_struct;			/**< \internal Structure used
											   for Expose & Resize CBs */
	XrtGaList			listeners;			/**< List of objects interested
											   in getting value updates */
	XEvent         		*event;				/**< Event for valuechangedCB */
	Boolean				in_vchanged_cb;		/** In ValueChangedCB ? */
} XrtGaLEDNumericalImpl;

/**
 * The part for our LED Numerical widget.
 */
typedef struct {
    XrtGaLEDNumericalImpl		impl;
} XmXrtGaLEDNumericalPart;

/**
 * Full instance record declaration.
 */
typedef struct {
    CorePart					core;
    XmPrimitivePart				primitive;
    XmXrtGaLEDNumericalPart		led_numerical;
} XmXrtGaLEDNumericalRec;

/** \internal
 * Macro to return the impl structure given an XrtGaLEDNumerical widget.
 * \sa XrtGaLEDNumericalImpl
 */
#define XrtGetLEDNumericalImpl(w) \
	(&(XmField(w, xrtga_led_numerical_offsets, XmXrtGaLEDNumerical, \
			   impl, XrtGaLEDNumericalImpl)))

/*
 * Prototypes for global (non-public) functions exported by this object
 */

#endif /* XRTGALEDNUMERICALP_H */
/* DO NOT INSERT ANYTHING AFTER THIS LINE. */

