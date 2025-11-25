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

#ifndef XRTGAICONP_H
#define XRTGAICONP_H

/** \file XrtGaIconP.h
 * Private header for the XrtGaIcon object,.
 * \version 1.13
 * \date 00/03/21
 * \author KL Group Inc.
 *
 * <A HREF="http://www.klgroup.com">http://www.klgroup.com<A>
 */

#if defined(NDEBUG) && defined(XRTGAICON_C)
static char sccsid_p_h[] = "@(#)XrtGaIconP.h	1.13   00/03/21     KL Group Inc.";
#endif

/* Any necessary Motif X or Xt headers. */
#include <X11/IntrinsicP.h>
#include <X11/ObjectP.h>

/*
 * Include public header file for this object
 */
#include "XrtGaIcon.h"

/*
 * Include header for defining the impl structure
 */
#include "impl.h"

/**
 * Class part for the XrtGaIcon object. Should not add anything here,
 */
typedef struct {
   caddr_t extension;
} XmXrtGaIconClassPart;

/**
 * Class record for XrtGaIcon object. Include ours and all superclasses class
 * parts.
 * \sa XmXrtGaIconClassPart
 */
typedef struct {
    ObjectClassPart             	object_class;
    XmXrtGaIconClassPart        	icon_class;
} XmXrtGaIconClassRec;

externalref XmXrtGaIconClassRec xmXrtGaIconClassRec;

/**
 *	The XrtGaIcon instance record.
 */
typedef struct {
    XrtGaWidgetType     widget_type;           	/**< Type of object */
    XrtGaDrawStruct     *draw_struct;           /**< Pointer to XrtGaDrawStruct */
	XrtGaFunctionStruct *functions;           	/**< Pointer to XrtGaFunctionStruct */
	XrtGaMethodStruct 	methods;           		/**< XrtGaMethodStruct. */
	XrtGaValueListenerStruct value_listeners;

	/*
	 *-------------------------------------------------------------------------
	 *	Resources
	 *-------------------------------------------------------------------------
	 */
	Pixel			background;	/**< #XmNbackground */
	Boolean			debug;		/**< #XmNxrtGaDebug */
	Pixel			off_color;	/**< #XmNxrtGaOffColor */
	Pixel			on_color;	/**< #XmNxrtGaOnColor */
	XrtGaImage		off_image;	/**< #XmNxrtGaOffImage */
	XrtGaImage		on_image;	/**< #XmNxrtGaOnImage */
	XrtGaShape		shape;		/**< #XmNxrtGaShape */

    /*
	 *-------------------------------------------------------------------------
	 *	Private Variables
	 *-------------------------------------------------------------------------
	 */
	Object			object;		/**< Back pointer to object */
	Position		x;			/**< X position of the icon */
	Position		y;          /**< Y position of the icon */
	Dimension		width;      /**< Width of the icon, as set by our parent */
	Dimension		height;     /**< Height of the icon, as set by our parent */
	Dimension		preferred_width;      /**< Width of the icon that we prefer*/
	Dimension		preferred_height;     /**< Height of the icon that we prefer*/
} XrtGaIconImpl;

/**
 * The part for our XrtGaIcon object.
 */
typedef struct {
	XrtGaIconImpl			impl;
} XmXrtGaIconPart;

/**
 * Record of our part and all superclass parts.
 * \sa XmXrtGaIconPart
 */
typedef struct _XmXrtGaIconRec {
    ObjectPart  	            object;
	XmXrtGaIconPart				icon;
} XmXrtGaIconRec;

/** \internal
 * Macro to return the impl structure given an XrtGaIcon object.
 * \sa XrtGaIconImpl
 */
#define XrtGetIconImpl(w)	&((XmXrtGaIconRec *) (w))->icon.impl

typedef Widget XrtGaIconObject;

/*
 * Prototypes for global (non-public) functions exported by this object
 */

#endif  /* XRTGAICONP_H */

