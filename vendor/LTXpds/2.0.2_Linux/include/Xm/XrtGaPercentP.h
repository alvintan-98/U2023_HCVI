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

#ifndef XRTGAPERCENTP_H
#define XRTGAPERCENTP_H

/** \file widget_templateP.h
 * Private header for the Percent widget.
 * \version 1.23
 * \date 00/03/21
 * \author KL Group Inc.
 *
 * <A HREF="http://www.klgroup.com">http://www.klgroup.com<A>
 */

#if defined(XRTGAPERCENT_C) && defined(NDEBUG)
static char	sccsid_p_h[] = "@(#)XrtGaPercentP.h	1.23       00/03/21     KL Group Inc.";
#endif

/* Private header of Superclass */
#include <Xm/PrimitiveP.h>

/* Our public header */
#include "XrtGaPercent.h"

/*
 * Include header for defining the impl structure
 */
#include "impl.h"

/**
 * Constant for the geniric widget part index and the offset record
 * pointer definition.
 */
#define XmXrtGaPercentIndex 	(XmPrimitiveIndex + 1)
extern XmOffsetPtr				xrtga_percent_offsets;

/**
 * New fields for the XrtGaPercent widget class record.
 */
typedef struct {
	XtPointer extension;
} XrtGaPercentClassPart;

/**
 * Full class record declaration.
 */
typedef struct {
    CoreClassPart 			core_class;
    XmPrimitiveClassPart 	primitive_class;
    XrtGaPercentClassPart 	percent_class;
} XmXrtGaPercentClassRec;

externalref XmXrtGaPercentClassRec xmXrtGaPercentClassRec;

/**
 *	The XrtGaPercent instance record.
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
    XrtGaBackground         background;         /**< #XmNbackground */
    Dimension               shadow_thickness;   /**< #XmNshadowThickness */
    XrtGaBorder             border;             /**< #XmNxrtGaBorder */
    XrtGaCalcMode           calc_mode;          /**< #XmNxrtGaCalcMode */
    Boolean                 debug;              /**< #XmNxrtGaDebug */
	XtCallbackList			expose_callback;	/**< #XmNxrtGaExposeCallback */
    XrtGaObject         	frame;              /**< #XmNxrtGaFrame */
    XrtGaImage              image;              /**< #XmNxrtGaImage */
    XrtGaImageLayout        image_layout;       /**< #XmNxrtGaImageLayout */
    XrtGaList               item_list;          /**< #XmNxrtGaItemList */
	XtCallbackList			map_callback;   	/**< #XmNxrtGaMapCallback */
    XrtGaList				render_list;        /**< #XmNxrtGaRenderList */
    Boolean                 repaint;            /**< #XmNxrtGaRepaint */
	XtCallbackList			resize_callback;	/**< #XmNxrtGaResizeCallback */
	XrtGaObject				scale;			    /**< #XmNxrtGaScale */
    XrtGaList               text_list;          /**< #XmNxrtGaTextList */
    Boolean             	use_render_list;    /**< #XmNxrtGaUseRenderList */

	/*
	 *-------------------------------------------------------------------------
	 *	Private data
	 *-------------------------------------------------------------------------
	 */

	int					changed;	/**< \internal Widget change indicator */
	Boolean				painted;	/**< \internal Widget ever been drawn? */
	Boolean				resized;	/**< \internal Widget resized? */
	Widget				widget;		/**< \internal Backpointer to widget */
    XrtGaList           frame_list; /**< \internal List of all frames
									   created */
    XrtGaList           scale_list; /**< \internal List of all circular or
									   linear scales created */
	XrtGaCallbackStruct	cb_struct;	/**< \internal Structure used for
										   Expose & Resize CBs */
	XtPointer			read_only;	/**< \internal Used for readonly
									   resources */

	XrtGaObject			left_over;			/**< The left over item */
	Boolean				is_left_over_item;	/**< Creating left_over item? */
	Boolean				in_vchanged_cb;		/** In ValueChangedCB ? */
} XrtGaPercentImpl;

/**
 * The part for our Percent widget.
 */
typedef struct {
    XrtGaPercentImpl          impl;
} XmXrtGaPercentPart;

/**
 * Full instance record declaration.
 */
typedef struct {
    CorePart				core;
    XmPrimitivePart			primitive;
    XmXrtGaPercentPart      percent;
} XmXrtGaPercentRec;

/** \internal
 * Macro to return the impl structure given an XrtGaPercent widget.
 * \sa XrtGaPercentImpl
 */
#define XrtGetPercentImpl(w) \
	(&(XmField(w, xrtga_percent_offsets, XmXrtGaPercent, impl, XrtGaPercentImpl)))

/*
 * Prototypes for global (non-public) functions exported by this object
 */

#endif /* XRTGAPERCENTP_H */
/* DO NOT INSERT ANYTHING AFTER THIS LINE. */

