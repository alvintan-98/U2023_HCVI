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

#ifndef _Snap_h
#define _Snap_h

#include <stdio.h>              /* needed for FILE below */
#include <Xm/Xm.h>
#include <X11/Core.h>
#ifndef XRTGEARSRC
#include <Xm/XrtGear.h>
#else
#include <XrtGear.h>
#endif

#ifdef SNAP_C
static char sccsid_h[] = "@(#)XrtSnap.h	4.2 00/03/21    KL Group Inc.";
#endif

#if defined(__cplusplus)
extern "C" {
#endif

/* XrtGearSnapDrawPixmap() arguments and values */
typedef enum {
    XRTGEAR_SNAP_ALL = 1,
    XRTGEAR_SNAP_AS_IS,
    XRTGEAR_SNAP_AUTO,
    XRTGEAR_SNAP_BEST,
    XRTGEAR_SNAP_CM,
    XRTGEAR_SNAP_COLOR,
    XRTGEAR_SNAP_INCHES,
    XRTGEAR_SNAP_LANDSCAPE,
    XRTGEAR_SNAP_MARGIN_BOTTOM,
    XRTGEAR_SNAP_MARGIN_LEFT,
    XRTGEAR_SNAP_MARGIN_RIGHT,
    XRTGEAR_SNAP_MARGIN_TOP,
    XRTGEAR_SNAP_MONO,
    XRTGEAR_SNAP_NONE,
    XRTGEAR_SNAP_ORIENTATION,
    XRTGEAR_SNAP_PAPERSIZE_HEIGHT,
    XRTGEAR_SNAP_PAPERSIZE_WIDTH,
    XRTGEAR_SNAP_PORTRAIT,
    XRTGEAR_SNAP_SCALE,
    XRTGEAR_SNAP_SHOWPAGE,
    XRTGEAR_SNAP_UNITS,
    XRTGEAR_SNAP_NUM_COPIES
} XrtGearSnapDrawArg;


#define XRTGEAR_SNAP_FIT_TO_PAGE         0.0
#define XRTGEAR_SNAP_FIT_TO_PAGE_WIDTH  -1.0
#define XRTGEAR_SNAP_FIT_TO_PAGE_HEIGHT -2.0

typedef struct {
    XrtGearSnapDrawArg name;
    XtArgVal value;
} XrtGearSnapArg;

#define XrtGearSnapSetArg(arg, n, v) \
    ((void)( (arg).name = (n), (arg).value = (XtArgVal)(v) ))

#ifndef Max
#   define Max(x, y)    (((x) > (y)) ? (x) : (y))
#   define Min(x, y)    (((x) < (y)) ? (x) : (y))
#endif

#define XrtGearDepth(w)     ((w)->core.depth)

#define XRTGEAR_SNAP_MAXINT                2147483647
#define XRTGEAR_SNAP_NOVALUE              -999
#define XRTGEAR_SNAP_NOTFOUND             -999

extern Pixmap XrtGearSnapGetWidgetPixmap(
#ifndef _NO_PROTO
	Widget w
#endif
);

extern XImage *XrtGearSnapGetWidgetImage(
#ifndef _NO_PROTO
	Widget w
#endif
);

extern Boolean XrtGearSnapSaveImage(
#ifndef _NO_PROTO
Widget w, XtPointer funcs, String filename, String msg
#endif
);

extern Boolean
#if (!defined(_NO_PROTO) && __STDC__ && !defined(UNPROTOIZE)) || defined(__pyrsoft) || defined(DEC_ULTRIX)
XrtGearSnapVaPrintPixmap(Widget w, Pixmap pixmap, FILE *fp, ...);
#else
XrtGearSnapVaPrintPixmap();
#endif

extern Boolean XrtGearSnapPrintPixmap(
#ifndef _NO_PROTO
	Widget w, Pixmap pixmap, FILE *fp,
	XrtGearSnapArg *args, int num_args
#endif
);

#if defined(__cplusplus)
}
#endif

#endif
