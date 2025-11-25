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

#ifndef XRTGALINEARDIALP_H
#define XRTGALINEARDIALP_H

/** \file XrtGaLinearDialP.h
 * Private header for the Linear Dial widget.
 * \version 1.27
 * \date 00/03/21
 * \author KL Group Inc.
 *
 * <A HREF="http://www.klgroup.com">http://www.klgroup.com<A>
 */

#if defined(XRTGALINEARDIAL_C) && defined(NDEBUG)
static char	sccsid_p_h[] = "@(#)XrtGaLinearDialP.h	1.27       00/03/21     KL Group Inc.";
#endif

/* Private header of Superclass */
#include <Xm/PrimitiveP.h>

/* Our public header */
#include "XrtGaLinearDial.h"

/*
 * Include header for defining the impl structure
 */
#include "impl.h"

/**
 * Constant for the geniric widget part index and the offset record
 * pointer definition.
 */
#define XmXrtGaLinearDialIndex		(XmPrimitiveIndex + 1)
extern XmOffsetPtr					xrtga_linear_dial_offsets;

/**
 * New fields for the XrtGaLinearDial widget class record.
 */
typedef struct {
	XtPointer	extension;
} XrtGaLinearDialClassPart;

/**
 * Full class record declaration.
 */
typedef struct {
    CoreClassPart 				core_class;
    XmPrimitiveClassPart 		primitive_class;
    XrtGaLinearDialClassPart	linear_dial_class;
} XmXrtGaLinearDialClassRec;

externalref XmXrtGaLinearDialClassRec xmXrtGaLinearDialClassRec;

/**
 *	The XrtGaLinearDial instance record.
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
    XrtGaBackground     background;         	/**< #XmNbackground */
    Pixel               foreground;         	/**< #XmNforeground */
    Dimension           shadow_thickness;   	/**< #XmNshadowThickness */
    XrtGaBorder         border;             	/**< #XmNxrtGaBorder */
    Boolean             debug;              	/**< #XmNxrtGaDebug */
	XtCallbackList		expose_callback;		/**< #XmNxrtGaExposeCallback */
    XrtGaObject         frame;                  /**< #XmNxrtGaFrame */
    XrtGaObject         linear_scale;       	/**< #XmNxrtGaLinearScale */
    XrtGaImage          image;              	/**< #XmNxrtGaImage */
    XrtGaImageLayout    image_layout;       	/**< #XmNxrtGaImageLayout */
    XrtGaObject         indicator;          	/**< #XmNxrtGaIndicator */
	XtCallbackList		interaction_callback;	/**< #XmNxrtGaInteractionCallback */
	XtCallbackList		map_callback;   		/**< #XmNxrtGaMapCallback */
    Pixel               on_color;           	/**< #XmNxrtGaOnColor */
    XrtGaImage          on_image;           	/**< #XmNxrtGaOnImage */
    Pixel               off_color;          	/**< #XmNxrtGaOffColor */
    XrtGaImage          off_image;          	/**< #XmNxrtGaOffImage */
    XrtGaShape		    shape;         			/**< #XmNxrtGaShape */
    XrtGaList			render_list;            /**< #XmNxrtGaRenderList */
    Boolean             repaint;            	/**< #XmNxrtGaRepaint */
	XtCallbackList		resize_callback;		/**< #XmNxrtGaResizeCallback */
    XrtGaList           text_list;          	/**< #XmNxrtGaTextList */
    XrtGaList           tick_list;          	/**< #XmNxrtGaTickList */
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
	XrtGaList			listeners;		/**< List of objects interested in
										   getting value updates */

	XtPointer			interaction_data;	/**< Private resource for
											   user interaction. */
	Boolean				default_indicator;	/**< Default indicator being used? */
    XrtGaList           frame_list;			/**< \internal List of all frames
											   created */
    XrtGaList           indicator_list;		/**< \internal List of all
											   indicators created */
    XrtGaList           linear_scale_list;	/**< \internal List of all
											   linear scales created */
	Boolean				in_vchanged_cb;	/** In ValueChangedCB ? */
} XrtGaLinearDialImpl;

/**
 * The part for our Linear Dial widget.
 */
typedef struct {
    XrtGaLinearDialImpl		impl;
} XmXrtGaLinearDialPart;

/**
 * Full instance record declaration.
 */
typedef struct {
    CorePart				core;
    XmPrimitivePart			primitive;
    XmXrtGaLinearDialPart	linear_dial;
} XmXrtGaLinearDialRec;

/** \internal
 * Macro to return the impl structure given an XrtGaLinearDial widget.
 * \sa XrtGaLinearDialImpl
 */
#define XrtGetLinearDialImpl(w) \
	(&(XmField(w, xrtga_linear_dial_offsets, XmXrtGaLinearDial, \
			   impl, XrtGaLinearDialImpl)))

/*
 * Prototypes for global (non-public) functions exported by this object
 */

#endif /* XRTGALINEARDIALP_H */
/* DO NOT INSERT ANYTHING AFTER THIS LINE. */

