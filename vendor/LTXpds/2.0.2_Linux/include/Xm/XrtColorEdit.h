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

#ifndef _XrtColorEditor_h
#define _XrtColorEditor_h

#ifdef _XrtColorEditor_c	
#ifdef NDEBUG
static char sccsid_h[] = "@(#)XrtColorEdit.h	4.2	00/03/21	KL Group Inc.";
#endif
#endif

/*
 * Public data and typedef's
 */
typedef enum {
	XRTGEAR_COLOR_EDITOR_TEXT_TOGGLE = 10,
	XRTGEAR_COLOR_EDITOR_RGB_TOGGLE,
	XRTGEAR_COLOR_EDITOR_HSB_TOGGLE,
	XRTGEAR_COLOR_EDITOR_TOP_WIDGET,
	XRTGEAR_COLOR_EDITOR_COLOR_COMBO,
	XRTGEAR_COLOR_EDITOR_COLOR_LABEL,
	XRTGEAR_COLOR_EDITOR_COLOR_TEXT,
	XRTGEAR_COLOR_EDITOR_COLOR_PREVIEW,
	XRTGEAR_COLOR_EDITOR_OK_BUTTON,
	XRTGEAR_COLOR_EDITOR_CANCEL_BUTTON
} XrtColorEditorChild;
#define XrtColorEditorFirstChild XRTGEAR_COLOR_EDITOR_TEXT_TOGGLE
#define XrtColorEditorLastChild XRTGEAR_COLOR_EDITOR_CANCEL_BUTTON
#define XrtColorEditorChild unsigned char

typedef enum {
	XRTGEAR_COLOR_EDITOR_BYNAME = 1,
	XRTGEAR_COLOR_EDITOR_BYRGB  = 2,
	XRTGEAR_COLOR_EDITOR_BYHSB  = 4,
	XRTGEAR_COLOR_EDITOR_ALL    = 7
} XrtColorEditorEditTypes;
#define XrtColorEditorEditTypes unsigned char

typedef unsigned long (*XrtColorEditorCloseProc)(
#ifndef _NO_PROTO
	Display     *display,
	int          screen,
	Colormap     colormap,
	XColor      *color
#endif
);

/*
 * Public function prototypes
 */
#if defined(__cplusplus)
extern "C" {
#endif

extern Boolean XrtGearIsColorEditor(
#ifndef _NO_PROTO
    XrtGearObject editor
#endif
);

extern void XrtGearColorEditorDestroy(
#ifndef _NO_PROTO
    XrtGearObject editor
#endif
);

#if !defined(DEC_ULTRIX)

extern XrtGearObject XrtGearColorEditorCreate(
#ifndef _NO_PROTO
    Widget parent, String name, Boolean popup
#endif
);

extern Boolean XrtGearColorEditorShow(
#ifndef _NO_PROTO
    XrtGearObject editor, Position x, Position y
#endif
);

extern Widget XrtGearColorEditorGetChild(
#ifndef _NO_PROTO
    XrtGearObject editor, XrtColorEditorChild child
#endif
);

extern String XrtGearColorEditorGetColorName(
#ifndef _NO_PROTO
    XrtGearObject editor, Boolean match
#endif
);

extern Boolean XrtGearColorEditorSetEditTypes(
#ifndef _NO_PROTO
	XrtGearObject editor, XrtColorEditorEditTypes types
#endif
);

extern Pixel XrtGearColorEditorAllocateColor(
#ifndef _NO_PROTO
	XrtGearObject editor, Boolean read_only
#endif
);											

#endif /* !defined(DEC_ULTRIX) */

extern XrtGearObject XrtGearColorEditorCopy(
#ifndef _NO_PROTO
    XrtGearObject editor, String new_name
#endif
);

extern String XrtGearColorEditorGetName(
#ifndef _NO_PROTO
    XrtGearObject editor
#endif
);

extern Boolean XrtGearColorEditorHide(
#ifndef _NO_PROTO
    XrtGearObject editor
#endif
);

extern Boolean XrtGearColorEditorIsShowing(
#ifndef _NO_PROTO
    XrtGearObject editor
#endif
);

extern void XrtGearColorEditorSetColorName(
#ifndef _NO_PROTO
    XrtGearObject editor, String color
#endif
);

extern void XrtGearColorEditorSetColorList(
#ifndef _NO_PROTO
    XrtGearObject editor, String *color_list
#endif
);

extern void XrtGearColorEditorSetRGBLabels(
#ifndef _NO_PROTO
    XrtGearObject editor,
	XmString red, XmString green, XmString blue
#endif
);

extern void XrtGearColorEditorSetRGBValues(
#ifndef _NO_PROTO
    XrtGearObject editor,
	unsigned int red, unsigned int green, unsigned int blue
#endif
);

extern void XrtGearColorEditorSetHSBLabels(
#ifndef _NO_PROTO
    XrtGearObject editor,
	XmString hue, XmString saturation, XmString brightness
#endif
);

extern void XrtGearColorEditorSetHSBValues(
#ifndef _NO_PROTO
    XrtGearObject editor,
	unsigned int hue, unsigned int saturation, unsigned int brightness
#endif
);

extern void XrtGearColorEditorGetRGBLabels(
#ifndef _NO_PROTO
    XrtGearObject editor,
	XmString *red, XmString *green, XmString *blue
#endif
);

extern void XrtGearColorEditorGetRGBValues(
#ifndef _NO_PROTO
    XrtGearObject editor,
	unsigned int *red, unsigned int *green, unsigned int *blue
#endif
);

extern void XrtGearColorEditorGetCYMKValues(
#ifndef _NO_PROTO
    XrtGearObject editor,
	float *c, float *m, float *y, float *k
#endif
);
										
extern void XrtGearColorEditorGetHSBLabels(
#ifndef _NO_PROTO
    XrtGearObject editor,
	XmString *hue, XmString *saturation, XmString *brightness
#endif
);

extern void XrtGearColorEditorGetHSBValues(
#ifndef _NO_PROTO
    XrtGearObject editor,
	unsigned int *hue, unsigned int *saturation, unsigned int *brightness
#endif
);

extern XrtColorEditorEditTypes XrtGearColorEditorGetEditTypes(
#ifndef _NO_PROTO
	XrtGearObject editor
#endif
);

extern void XrtGearColorEditorAddOKCallback(
#ifndef _NO_PROTO
	XrtGearObject editor, XtCallbackProc callback,
	XtPointer client_data
#endif
);										

extern void XrtGearColorEditorAddCancelCallback(
#ifndef _NO_PROTO
	XrtGearObject editor, XtCallbackProc callback,
	XtPointer client_data
#endif
);

extern void XrtGearColorEditorSetCloseColorProc(
#ifndef _NO_PROTO
	XrtGearObject editor, XrtColorEditorCloseProc proc
#endif
);

#if defined(__cplusplus)
}
#endif

#endif /* _XrtColorEdit_h , don't add anything after this #endif */
