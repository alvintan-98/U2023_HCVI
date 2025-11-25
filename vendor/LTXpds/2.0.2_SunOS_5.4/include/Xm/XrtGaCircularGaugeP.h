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

#ifndef XRTGACIRCULARGAUGEP_H
#define XRTGACIRCULARGAUGEP_H

/** \file XrtGaCircularGaugeP.h
 * Private header for the Circular Gauge widget.
 * \version 1.28
 * \date 00/03/21
 * \author KL Group Inc.
 *
 * <A HREF="http://www.klgroup.com">http://www.klgroup.com<A>
 */

#if defined(XRTGACIRCULARGAUGE_C) && defined(NDEBUG)
static char	sccsid_p_h[] = "@(#)XrtGaCircularGaugeP.h	1.28       00/03/21     KL Group Inc.";
#endif

#include <X11/IntrinsicP.h>
#include <X11/CoreP.h>

/* Private header of Superclass */
#include <Xm/PrimitiveP.h>

/* Our public header */
#include "XrtGaCircularGauge.h"

/*
 * Include header for defining the impl structure
 */
#include "impl.h"

/**
 * Constant for the geniric widget part index and the offset record
 * pointer definition.
 */
#define XmXrtGaCircularGaugeIndex	(XmPrimitiveIndex + 1)
extern XmOffsetPtr					xrtga_circular_gauge_offsets;

/**
 * New fields for the XrtGaCircularGauge widget class record.
 */
typedef struct {
	XtPointer	extension;
} XrtGaCircularGaugeClassPart;

/**
 * Full class record declaration.
 */
typedef struct {
    CoreClassPart 					core_class;
    XmPrimitiveClassPart 			primitive_class;
    XrtGaCircularGaugeClassPart		circular_gauge_class;
} XmXrtGaCircularGaugeClassRec;

externalref XmXrtGaCircularGaugeClassRec xmXrtGaCircularGaugeClassRec;

/**
 *	The XrtGaCircularGauge instance record.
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
    Dimension           shadow_thickness;   	/**< #XmNshadowThickness */
    XrtGaBorder         border;                 /**< #XmNxrtGaBorder */
    XrtGaList			center_list;            /**< #XmNxrtGaCenterList */
    XrtGaList			circular_scale_list;    /**< #XmNxrtGaCircularScaleList */
    XrtGaList			counter_list;           /**< #XmNxrtGaCounterList */
    Boolean             debug;                  /**< #XmNxrtGaDebug */
	XtCallbackList		expose_callback;		/**< #XmNxrtGaExposeCallback */
    XrtGaObject         frame;                  /**< #XmNxrtGaFrame */
    XrtGaImage          image;                  /**< #XmNxrtGaImage */
    XrtGaImageLayout    image_layout;           /**< #XmNxrtGaImageLayout */
	XtCallbackList		interaction_callback;   /**< #XmNxrtGaInteractionCallback */
	XtCallbackList		map_callback;   		/**< #XmNxrtGaMapCallback */
    XrtGaList			needle_list;            /**< #XmNxrtGaNeedleList */
    XrtGaList			range_list;             /**< #XmNxrtGaRangeList */
    XrtGaList			render_list;            /**< #XmNxrtGaRenderList */
    Boolean             repaint;                /**< #XmNxrtGaRepaint */
	XtCallbackList		resize_callback;		/**< #XmNxrtGaResizeCallback */
    XrtGaList			text_list;              /**< #XmNxrtGaTextList */
    XrtGaList			tick_list;              /**< #XmNxrtGaTickList */
    Boolean             use_render_list;        /**< #XmNxrtGaUseRenderList */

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
	XtPointer			interaction_data;	/**< Private resource for user interaction. */
    XrtGaList           frame_list;		/**< \internal List of all frames
										   created */
	Boolean				in_vchanged_cb;	/** In ValueChangedCB ? */
} XrtGaCircularGaugeImpl;

/**
 * The part for our Circular Gauge widget.
 */
typedef struct {
    XrtGaCircularGaugeImpl          impl;
} XmXrtGaCircularGaugePart;

/**
 * Full instance record declaration.
 */
typedef struct {
    CorePart					core;
    XmPrimitivePart				primitive;
    XmXrtGaCircularGaugePart	circular_gauge;
} XmXrtGaCircularGaugeRec;

/** \internal
 * Macro to return the impl structure given an XrtGaCircularGauge widget.
 * \sa XrtGaCircularGaugeImpl
 */
#define XrtGetCircularGaugeImpl(w) \
	(&(XmField(w, xrtga_circular_gauge_offsets, XmXrtGaCircularGauge, \
			   impl, XrtGaCircularGaugeImpl)))

/*
 * Prototypes for global (non-public) functions exported by this object
 */

#endif /* XRTGACIRCULARGAUGEP_H */
/* DO NOT INSERT ANYTHING AFTER THIS LINE. */

