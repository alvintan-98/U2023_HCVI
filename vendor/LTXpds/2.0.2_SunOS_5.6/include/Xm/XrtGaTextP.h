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

#ifndef  XRTGATEXTP_H
#define XRTGATEXTP_H



/** \file XrtGaTextP.h
 * Private header for the XrtGaText object,.
 * \version 1.25
 * \date 00/03/21
 * \author KL Group Inc.
 *
 * <A HREF="http://www.klgroup.com">http://www.klgroup.com<A>
 */

#if defined(NDEBUG) && defined(XRTGATEXT_C)
static char sccsid_p_h[] = "@(#)XrtGaTextP.h	1.25   00/03/21     KL Group Inc.";
#endif

/* Any necessary Motif X or Xt headers. */
#include <X11/IntrinsicP.h>
#include <X11/ObjectP.h>

/*
 * Include public header file for this object
 */
#include "XrtGaText.h"

/*
 * Include header for defining the impl structure
 */
#include "impl.h"

/**
 * Class part for the XrtGaText object. Should not add anything here,
 */
typedef struct {
   caddr_t extension;
} XmXrtGaTextClassPart;

/**
 * Class record for XrtGaText object. Include ours and all superclasses class
 * parts.
 * \sa XmXrtGaTextClassPart
 */
typedef struct {
    ObjectClassPart             	object_class;
    XmXrtGaTextClassPart        	text_class;
} XmXrtGaTextClassRec;

externalref XmXrtGaTextClassRec xmXrtGaTextClassRec;

/**
 *	The XrtGaText instance record.
 */
typedef struct {
    XrtGaWidgetType     		 widget_type; /**< Type of object */
    XrtGaDrawStruct     		*draw_struct; /**< Ptr to XrtGaDrawStruct */
	XrtGaFunctionStruct 		*functions;   /**< Ptr to XrtGaFunctionStruct */
	XrtGaMethodStruct 			 methods;     /**< XrtGaMethodStruct. */
	XrtGaValueListenerStruct	 value_listeners;

	/*
	 *-------------------------------------------------------------------------
	 *	Resources
	 *-------------------------------------------------------------------------
	 */
	XmFontList				font_list;			/**< #XmNfontList */
	Pixel					foreground;			/**< #XmNforeground */
	Dimension				height;				/**< #XmNheight */
	Dimension				width;				/**< #XmNwidth */
	Position				x;					/**< #XmNx */
	Position				y;					/**< #XmNy */
	XrtGaAlignment			alignment;			/**< #XmNxrtGaAlignment */
	Boolean					allow_widget_positioning;/**< #XmNxrtGaAllowWidgetPositioning */
	XrtGaBorder				border;				/**< #XmNxrtGaBorder */
	Dimension				border_width;		/**< #XmNxrtGaBorderWidth */
	Boolean					debug;				/**< #XmNxrtGaDebug */
	Boolean					is_showing;			/**< #XmNxrtGaIsShowing */
	char *					string;				/**< #XmNxrtGaStrings */
	XmString				xm_string;			/**< #XmNxrtGaXmString */
	XrtGaStringMode			string_mode;		/**< #XmNxrtGaStringMode */
	XrtGaObject				value_object;		/**< #XmNxrtGaValueObject */

	XrtGaBackground			background;			/**< background.pixel
												   holds the value for
												   #XmNbackground */
	Boolean					background_is_set;  /**< Has the background
												   been set? */
	XrtGaImageStruct		image;				/**< image.image holds
												   the value for
												   #XmNxrtGaImage */ 

    /* Private variables */
	XrtGaObject				object;				/**< Reference to object */
	char *					value_string;		/**< Formated value
												   from value object */
	XtPointer				read_only;			/**< Use for readonly
												   resources */
} XrtGaTextImpl;

/**
 * The part for our XrtGaText object.
 */
typedef struct {
	XrtGaTextImpl			impl;
} XmXrtGaTextPart;

/**
 * Record of our part and all superclass parts.
 * \sa XmXrtGaTextPart
 */
typedef struct _XmXrtGaTextRec {
    ObjectPart		object;
	XmXrtGaTextPart	text;
} XmXrtGaTextRec;

/** \internal
 * Macro to return the impl structure given an XrtGaText object.
 * \sa XrtGaTextImpl
 */
#define XrtGetTextImpl(w)	&((XmXrtGaTextRec *) (w))->text.impl

typedef Widget XrtGaTextObject;

/*
 * Prototypes for global (non-public) functions exported by this object
 */

void xrtga_valueObjectChanged(
#ifndef _NO_PROTO
		XrtGaObject object, XrtGaObject listener
#endif
);

#endif  /* XRTGATEXTP_H */

