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

#ifndef _XrtLabel_h
#define _XrtLabel_h

/** \file XrtLabel.h
 * XRT/table's label widget public include file.
 * \version 5.3
 * \date 00/03/21
 * \author KL Group Inc.
 *
 * This header is the only public file required when a user is creating
 * an application that uses the XRT/table label. It contains all the resource
 * definitions and <B>should</b> contain all public structure definitions.
 *
 * This widget can \e only be created as a child of an XRT/table widget.
 *
 * Copyright (c) 2000, KL GROUP INC.  All Rights Reserved.
 * <A HREF="http://www.klgroup.com">http://www.klgroup.com<A>
 *
 */
#include <Xm/Xm.h>
#include <X11/Core.h>
#include <Xm/Label.h>

#ifdef XRTLABEL_C
#ifdef NDEBUG
static char	sccsid_h[] = "@(#)XrtLabel.h	5.3	 00/03/21	KL Group Inc.";
#endif
#endif

/*
 * XRT/table label specific resources.
 */
#define XmNxrtLblBackgroundString "xrtLblBackgroundString"
#define XmNxrtLblBorderType "xrtLblBorderType"
#define XmNxrtLblForegroundString "xrtLblForegroundString"
#define XmNxrtLblRotation "xrtLblRotation"

#define XmCxrtLblBorderType "XrtLblBorderType"
#define XmCxrtLblRotation "XrtLblRotation"

#define XmRxrtLblBorderType "xrtLblBorderType"
#define XmRxrtLblPixmap "xrtLblPixmap"
#define XmRxrtLblRotation "xrtLblRotation"

/**
 * extern reference to the XRT/table label class structure
 */						
externalref WidgetClass xtXrtLabelWidgetClass;
/**
 * Motif'ized version of the name of the XRT/table label widget class
 */
#define xmXrtLabelWidgetClass xtXrtLabelWidgetClass

/*! \internal */
typedef struct _XtXrtLblClassRec *XtXrtLabelWidgetClass;
/*! \internal */
typedef struct _XtXrtLblRec *XtXrtLabelWidget;

/**
 * List of possible label border types.
 */
typedef enum {
	XRTLBL_BORDER_NONE,
	XRTLBL_BORDER_ETCHED_IN,
	XRTLBL_BORDER_ETCHED_OUT,
	XRTLBL_BORDER_IN,
	XRTLBL_BORDER_OUT,
	XRTLBL_BORDER_PLAIN,
	XRTLBL_BORDER_BEZEL,
	XRTLBL_BORDER_SHADOW
} XrtLblBorderType;
#define XrtLblBorderType unsigned char

/**
 * List of possible label rotations.
 */
typedef enum {
	XRTLBL_ROTATE_NONE,
	XRTLBL_ROTATE_90,
	XRTLBL_ROTATE_270
} XrtLblRotation;
#define XrtLblRotation unsigned char

/**
 * Returns True is w is an XRT/table label widget or a subclass of an
 * XRT/table label widget.
 * \param w The widget to examine
 * \sa XtIsXrtLabel
 */
#define IsXrtLabel(w) XtIsSubclass((w), xtXrtLabelWidgetClass)
/**
 * Returns True is w is an XRT/table label widget or a subclass of an
 * XRT/table label widget.
 * \param w The widget to examine
 * \sa IsXrtLabel
 */
#define XtIsXrtLabel(w) XtIsSubclass((w), xtXrtLabelWidgetClass)


#ifdef _NO_PROTO
extern Widget 	XmCreateXrtLabel();
extern int 		XrtLblMrmInitialize();
extern String 	XrtLblCvtPixelToString();
extern void 	XrtLblRepaint();
extern void 	XrtLblGetColors();

#else /* _NO_PROTO */

#if defined(__cplusplus)
extern "C" {
#endif

/**
 * Standard Motif style function to create an XRT/table label.
 * @param parent The parent of the XRT/table label widget to be created. This
 *               \e must be an XRT/table widget.
 * @param name The name to give the newly created XRT/table label widget
 * @param arglist List of XrtArgVal resource/value pairs to provide to label
 *                on creation. This can be NULL
 * @param nargs Number of elements in \c arglist
 * @return The newly created XRT/table label widget or NULL if the label could
 *         not be created.
 */
extern Widget 	XmCreateXrtLabel(Widget parent, String name, Arg *arglist, int nargs);
/*! \internal */
extern int 		XrtLblMrmInitialize(void);
/**
 * Converts the provided pixel value to a string.
 * The string returned is in the format "\#RRGGBB" if the pixel could be
 * converted or NULL if it could not.
 * @param w Any widget in the application
 * @param pixel The Pixel to be converted
 * @return The string equivalent of the Pixel provided, in the format "\#RRGGBB"
 *
 * The returned String should be freed after it is no longer needed.
 */
extern String 	XrtLblCvtPixelToString(Widget w, Pixel pixel);
/*! \internal */
extern void 	XrtLblRepaint(Widget w, void *driver);
/*! \internal */
extern void 	XrtLblGetColors(Widget w, Pixel **colors);

#if defined(__cplusplus)
}
#endif

#endif /* _NO_PROTO */

#endif /* _XrtLabel_h */
