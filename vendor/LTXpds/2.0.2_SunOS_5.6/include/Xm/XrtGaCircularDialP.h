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

#ifndef XRTGACIRCULARDIALP_H
#define XRTGACIRCULARDIALP_H

/** \file XrtGaCircularDialP.h
 * Private header for the Circular Dial widget.
 * \version 1.25
 * \date 00/03/21
 * \author KL Group Inc.
 *
 * <A HREF="http://www.klgroup.com">http://www.klgroup.com<A>
 */

#if defined(WIDGET_TEMPLATE_C) && defined(NDEBUG)
static char	sccsid_p_h[] = "@(#)XrtGaCircularDialP.h	1.25       00/03/21     KL Group Inc.";
#endif

/* Private header of Superclass */
#include <Xm/PrimitiveP.h>

/* Our public header */
#include "XrtGaCircularDial.h"

/*
 * Include header for defining the impl structure
 */
#include "impl.h"

/**
 * Constant for the geniric widget part index and the offset record
 * pointer definition.
 */
#define XmXrtGaCircularDialIndex	(XmPrimitiveIndex + 1)
extern XmOffsetPtr					xrtga_circular_dial_offsets;

/**
 * New fields for the XrtGaCircularDial widget class record.
 */
typedef struct {
	XtPointer	extension;
} XrtGaCircularDialClassPart;

/**
 * Full class record declaration.
 */
typedef struct {
    CoreClassPart 			    core_class;
    XmPrimitiveClassPart 	    primitive_class;
    XrtGaCircularDialClassPart  circular_dial_class;
} XmXrtGaCircularDialClassRec;

externalref XmXrtGaCircularDialClassRec xmXrtGaCircularDialClassRec;

/**
 *	The XrtGaCircularDial instance record.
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
    XrtGaBackground     background;                 /**< #XmNbackground */
    Pixel               foreground;                 /**< #XmNforeground */
    Dimension           shadow_thickness;           /**< #XmNshadowThickness */
    XrtGaBorder         border;                     /**< #XmNxrtGaBorder */
    XrtGaObject         circular_scale;             /**< #XmNxrtGaCircularScale */
    XrtGaList			counter_list;				/**< #XmNxrtGaCounterList */
    Boolean             debug;                      /**< #XmNxrtGaDebug */
	XtCallbackList		expose_callback;			/**< #XmNxrtGaExposeCallback */
    XrtGaObject         frame;                      /**< #XmNxrtGaFrame */
    Pixel               highlight_color;            /**< #XmNxrtGaHighlightColor */
    Boolean             highlight_selected_state;   /**< #XmNxrtGaHighlightSelectedState */
    XrtGaImage          image;                      /**< #XmNxrtGaImage */
    XrtGaImageLayout    image_layout;               /**< #XmNxrtGaImageLayout */
	XtCallbackList		interaction_callback;   	/**< #XmNxrtGaInteractionCallback */
    double              line_inner_radius;          /**< #XmNxrtGaLineInnerRadius */
    double              line_outer_radius;          /**< #XmNxrtGaLineOuterRadius */
	XtCallbackList		map_callback;   			/**< #XmNxrtGaMapCallback */
    XrtGaObject         marker;                     /**< #XmNxrtGaMarker */
    double              offset_distance;            /**< #XmNxrtGaOffsetDistance */
    XrtGaOffsetType     offset_type;                /**< #XmNxrtGaOffsetType */
    XrtGaList			range_list;                 /**< #XmNxrtGaRangeList */
    XrtGaList			render_list;            	/**< #XmNxrtGaRenderList */
    Boolean             repaint;                    /**< #XmNxrtGaRepaint */
	XtCallbackList		resize_callback;			/**< #XmNxrtGaResizeCallback */
    XrtGaList 	        state_list;                 /**< #XmNxrtGaStateList */
    XrtGaObject         ga_switch;                  /**< #XmNxrtGaSwitch */
    XrtGaList			text_list;                  /**< #XmNxrtGaTextList */
    XrtGaList			tick_list;                  /**< #XmNxrtGaTickList */
    Boolean             use_render_list;        	/**< #XmNxrtGaUseRenderList */

	/*
	 *-------------------------------------------------------------------------
	 *	Private data
	 *-------------------------------------------------------------------------
	 */

	int					changed;		/**< \internal Widget change indicator*/
	Boolean				painted;		/**< \internal Widget ever been drawn?*/
	Boolean				resized;		/**< \internal Widget resized? */
	Widget				widget;			/**< \internal Backpointer to widget */
	XrtGaCallbackStruct	cb_struct;		/**< \internal Structure used for
										   Expose & Resize CBs */
	XtPointer			read_only;		/**< \internal Used for readonly
										   resources */
	XtPointer			interaction_data;	/**< Private resource for
											   user interaction. */
    XrtGaList           circular_scale_list; /**< \internal List of all
												circular scales created */
    XrtGaList           frame_list;		/**< \internal List of all frames
										   created */
    XrtGaList           marker_list;	/**< \internal List of all markers
										   created */
    XrtGaList           ga_switch_list;	/**< \internal List of all switches
										   created */
	Boolean				in_vchanged_cb;	/** In ValueChangedCB ? */
} XrtGaCircularDialImpl;

/**
 * The part for our Circular Dial widget.
 */
typedef struct {
    XrtGaCircularDialImpl   	impl;
} XmXrtGaCircularDialPart;

/**
 * Full instance record declaration.
 */
typedef struct {
    CorePart					core;
    XmPrimitivePart				primitive;
    XmXrtGaCircularDialPart		circular_dial;
} XmXrtGaCircularDialRec;

/** \internal
 * Macro to return the impl structure given an XrtGaCircularDial widget.
 * \sa XrtGaCircularDialImpl
 */
#define XrtGetCircularDialImpl(w) \
	(&(XmField(w, xrtga_circular_dial_offsets, XmXrtGaCircularDial, \
			   impl, XrtGaCircularDialImpl)))

/*
 * Prototypes for global (non-public) functions exported by this object
 */

#endif /* XRTGACIRCULARDIALP_H */
/* DO NOT INSERT ANYTHING AFTER THIS LINE. */

