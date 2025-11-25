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

#ifndef XRTGALEDICONP_H
#define XRTGALEDICONP_H

/** \file XrtGaLEDIconP.h
 * Private header for the LED Icon widget.
 * \version 1.21
 * \date 00/03/21
 * \author KL Group Inc.
 *
 * <A HREF="http://www.klgroup.com">http://www.klgroup.com<A>
 */

#if defined(XRTGALEDICON_C) && defined(NDEBUG)
static char	sccsid_p_h[] = "@(#)XrtGaLEDIconP.h	1.21       00/03/21     KL Group Inc.";
#endif

/* Private header of Superclass */
#include <Xm/PrimitiveP.h>

/* Our public header */
#include "XrtGaLEDIcon.h"

/*
 * Include header for defining the impl structure
 */
#include "impl.h"

/**
 * Constant for the geniric widget part index and the offset record
 * pointer definition.
 */
#define XmXrtGaLEDIconIndex		(XmPrimitiveIndex + 1)
extern XmOffsetPtr				xrtga_led_icon_offsets;

/**
 * New fields for the XrtGaLEDIcon widget class record.
 */
typedef struct {
	XtPointer extension;
} XrtGaLEDIconClassPart;

/**
 * Full class record declaration.
 */
typedef struct {
    CoreClassPart 			core_class;
    XmPrimitiveClassPart 	primitive_class;
    XrtGaLEDIconClassPart 	led_icon_class;
} XmXrtGaLEDIconClassRec;

externalref XmXrtGaLEDIconClassRec xmXrtGaLEDIconClassRec;

/**
 *	The XrtGaLEDIcon instance record.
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
    Pixel               foreground;             /**< #XmNforeground */
    Dimension           shadow_thickness;       /**< #XmNshadowThickness */
    XrtGaBorder         border;                 /**< #XmNxrtGaBorder */
    Boolean             debug;                  /**< #XmNxrtGaDebug */
    int                 decay_rate;             /**< #XmNxrtGaDecayRate */
    XrtGaDisplayMode    display_mode;           /**< #XmNxrtGaDisplayMode */
    XrtGaDirection      direction;              /**< #XmNxrtGaDirection */
	XtCallbackList		expose_callback;		/**< #XmNxrtGaExposeCallback */
    Dimension           icon_height;            /**< #XmNxrtGaIconHeight */
    XrtGaList           icon_list;              /**< #XmNxrtGaIconList */
    Dimension           icon_spacing;           /**< #XmNxrtGaIconSpacing */
    Dimension           icon_width;             /**< #XmNxrtGaIconWidth */
    XrtGaImage          image;                  /**< #XmNxrtGaImage */
    XrtGaImageLayout    image_layout;           /**< #XmNxrtGaImageLayout */
	XtCallbackList		interaction_callback;	/**< #XmNxrtGaInteractionCallback */
	XrtGaInteractionType	interaction_type;	/**< #XmNxrtGaInteractionType */
    int                 led_start_value;        /**< #XmNxrtGaLEDStartValue */
    int                 led_value;              /**< #XmNxrtGaLEDValue */
    Boolean             max_icon;               /**< #XmNxrtGaMaxIcon */
    unsigned char       orientation;            /**< #XmNxrtGaOrientation */
    Boolean             repaint;                /**< #XmNxrtGaRepaint */
	XtCallbackList		resize_callback;		/**< #XmNxrtGaResizeCallback */
    XrtGaSizingPolicy   sizing_policy;          /**< #XmNxrtGaSizingPolicy */
    Dimension           spacing_horizontal;     /**< #XmNxrtGaSpacingHorizontal */
    Dimension           spacing_vertical;       /**< #XmNxrtGaSpacingVertical */
    XtCallbackList      value_changed_callback; /**< #XmNxrtGaValueChangedCallback */
	Position			x_origin;				/**< #XmNxrtGaXOrigin */
	Position			y_origin;				/**< #XmNxrtGaYOrigin */

	/*
	 *-------------------------------------------------------------------------
	 *	Private data
	 *-------------------------------------------------------------------------
	 */

	int					changed;		/**< \internal Widget change indicator */
	Boolean				painted;		/**< \internal Widget ever been drawn? */
	Boolean				resized;		/**< \internal Widget resized? */
	Widget				widget;			/**< \internal Backpointer to widget */
	XrtGaCallbackStruct	cb_struct;		/**< \internal Structure used for
										   Expose & Resize CBs */
	XtPointer			read_only;		/**< \internal Used for readonly
										   resources */
	XrtGaList			listeners;		/**< List of objects interested in
										   getting value updates */
	Position			led_x;
	Position			led_y;

	XEvent         		*event;				/**< Event for value changed CB */
	XtIntervalId		timer_id;
    int                 max_led_value;
    Dimension           icon_height_i;
    Dimension           icon_width_i;
	XtPointer			interaction_data;	/**< Private resource for
											   user interaction. */
	XRectangle			box;
	Boolean				in_vchanged_cb;		/** In ValueChangedCB ? */
} XrtGaLEDIconImpl;

/**
 * The part for our led_icon widget.
 */
typedef struct {
    XrtGaLEDIconImpl          impl;
} XmXrtGaLEDIconPart;

/**
 * Full instance record declaration.
 */
typedef struct {
    CorePart				core;
    XmPrimitivePart			primitive;
    XmXrtGaLEDIconPart        led_icon;
} XmXrtGaLEDIconRec;

/** \internal
 * Macro to return the impl structure given an XrtGaLEDIcon widget.
 * \sa XrtGaLEDIconImpl
 */
#define XrtGetLEDIconImpl(w) \
	(&(XmField(w, xrtga_led_icon_offsets, XmXrtGaLEDIcon, impl, XrtGaLEDIconImpl)))

/*
 * Prototypes for global (non-public) functions exported by this object
 */

extern void xrtga_handleLEDIconUserAction(
#ifndef _NO_PROTO
		Widget w, XEvent *event, String *params,
		Cardinal *nparams, XtPointer data
#endif
);

#endif /* XRTGALEDICONP_H */
/* DO NOT INSERT ANYTHING AFTER THIS LINE. */

