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

#ifndef XRTGAFRAMEP_H
#define XRTGAFRAMEP_H

/** \file XrtGaFrameP.h
 * Private header for the XrtGaFrame object,.
 * \version 1.12
 * \date 00/03/21
 * \author KL Group Inc.
 *
 * <A HREF="http://www.klgroup.com">http://www.klgroup.com<A>
 */

#if defined(NDEBUG) && defined(XRTGAFRAME_C)
static char	sccsid_p_h[] = "@(#)XrtGaFrameP.h	1.12	00/03/21	KL Group Inc.";
#endif

/* Any necessary Motif X or Xt headers. */
#include <X11/IntrinsicP.h>
#include <X11/ObjectP.h>

/*
 * Include public header file for this object
 */
#include "XrtGaFrame.h"

/*
 * Include header for defining the impl structure
 */
#include "impl.h"

/**
 * Class part for the XrtGaFrame object. Should not add anything here,
 */
typedef struct {
   caddr_t extension;
} XmXrtGaFrameClassPart;

/**
 * Class record for XrtGaFrame object. Include ours and all superclasses class
 * parts.
 * \sa XmXrtGaFrameClassPart
 */
typedef struct _XmXrtGaFrameClassRec {
    ObjectClassPart             	object_class;
    XmXrtGaFrameClassPart        	frame_class;
} XmXrtGaFrameClassRec;

externalref XmXrtGaFrameClassRec xmXrtGaFrameClassRec;

/**
 *	The XrtGaFrame instance record.
 */
typedef struct {
    XrtGaWidgetType     		 widget_type;   /**< Type of object */
    XrtGaDrawStruct     		*draw_struct;   /**< Ptr to XrtGaDrawStruct */
	XrtGaFunctionStruct 		*functions;     /**< Ptr to XrtGaFunctionStruct */
	XrtGaMethodStruct 			 methods;       /**< XrtGaMethodStruct. */
	XrtGaValueListenerStruct	 value_listeners;

	/*
	 *-------------------------------------------------------------------------
	 *	Resources
	 *-------------------------------------------------------------------------
	 */
	Pixel				background;		    /**< #XmNbackground */
	int					bottom_margin;	    /**< #XmNxrtGaBottomMargin */
	Boolean				debug;			    /**< #XmNxrtGaDebug */
	XrtGaImage			image;			    /**< #XmNxrtGaImage */
	XrtGaImageLayout	image_layout;	    /**< #XmNxrtGaImageLayout */
	Boolean				is_showing;			/**< #XmNxrtGaIsShowing */
	int					left_margin;	    /**< #XmNxrtGaLeftMargin */
	int					right_margin;	    /**< #XmNxrtGaRightMargin */
	XrtGaShape	 		shape;		    	/**< #XmNxrtGaShape */
	int					top_margin;		    /**< #XmNxrtGaTopMargin */

    /* Private variables */
	XrtGaObject		object;
} XrtGaFrameImpl;

/**
 * The part for our XrtGaFrame object.
 */
typedef struct {
	XrtGaFrameImpl			impl;
} XmXrtGaFramePart;

/**
 * Record of our part and all superclass parts.
 * \sa XmXrtGaFramePart
 */
typedef struct _XmXrtGaFrameRec {
    ObjectPart  	            object;
	XmXrtGaFramePart			frame;
} XmXrtGaFrameRec;

/** \internal
 * Macro to return the impl structure given an XrtGaFrame object.
 * \sa XrtGaFrameImpl
 */
#define XrtGetFrameImpl(w)	&((XmXrtGaFrameRec *) (w))->frame.impl

typedef Widget XrtGaFrameObject;

/*
 * Prototypes for global (non-public) functions exported by this object
 */

#endif  /* XRTGAFRAMEP_H */

