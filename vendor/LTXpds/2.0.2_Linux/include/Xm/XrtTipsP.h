/*******************************************************************************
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

/**
 * \file XrtTipsP.h
 * Widget Tips private header.
 */

#ifndef _XrtTipsP_h
#define _XrtTipsP_h

#if defined(XRTTIPS_C) && defined(NDEBUG)
static char     sccsid_h_tipsp[] = "@(#)XrtTipsP.h	4.6 00/03/21    KL Group Inc.";
#endif

#include <Xm/XrtPDSList.h>

/** Widget attribute structure for tips */
typedef struct {
	/* These items can are settable by the user and have resources */
	unsigned char		xrtGearAlignment;
	XrtGearBorderType	xrtGearTipsBorderType;
    XmFontList  		xrtGearFontList;
    XmString    		xrtGearText;
    Pixel       		xrtGearForeground;
    Pixel       		xrtGearBackground;
	int					xrtGearDelay;
	XtCallbackList		xrtGearDisplayCallback;
    int	        		xrtGearGroup;
    Dimension	   		xrtGearShadowThickness;

	/* These items are used only internally in this api */
	int					xrtGearNumberDisplayCallbacks;	/**< Doesn't include the
														 final NULL record */
	Boolean				xrtGearEnabled;
	Widget				xrtGearShell;
	Boolean				xrtGearShellFocus;
} XrtGearAttrs;

/**
 * Used to track the widgets waiting to be realized so we can created windows
 * and start watching events on them
 */
typedef struct {
	Widget		widget; /**< Widget that is waiting */
	Boolean		enable; /**< Are we to enable or disabale the widget */
} XrtGearTipsEnableData;

/** Structure for tips information cached per screen per display */
typedef struct {
	Window   hintwin;               /**< hint window for widget tips */
	Boolean  hintwin_created;       /**< flag True = hintwin has been created */
	Position hintwin_x, hintwin_y;
	Dimension hintwin_width, hintwin_height;
	GC       dgc;                   /**< the gc of the hint window */
	Pixmap   stipple50;             /**< stippled pixmap for drop shadow */
	int      current_group;         /**< group attribute of last widget
                                         for which tips were displayed */
	Widget   current_parent;        /**< parent of last widget for which
                                         tips were displayed */
	Widget   current_self;          /* last widget for which */
                                    /* tips were displayed */
	Widget   in_widget;             /**< current widget for which tips are
										displayed.  If tips are taken down
										but the pointer remains in the widget
										this variable retains its values until
										the pointer exits the widget.
										When the tips are manually raised by
										a user, this is NULL so that the tips
										aren't taken down until either the user
										takes it down or new tips have to go up */
	Widget   manual_widget;         /**< widget specified when tips are brounght*/
                                    /**< up manually */
	Widget   timer_widget;
	XmString manual_text;
	XtIntervalId up_timer;          /**< id for current timer */
	Boolean  hints_up;              /**< True if hint window is up */
	Display  *hints_display;        /**< current display of the hint window */
	XEvent   *hints_event;          /**< Event that generated the latest timer */
	XEvent   *cached_hints_event;
	Boolean  inProgress;            /**< used in track_tips_events() */
    XtIntervalId wait_to_realize;   /**< set in tips enabled before widget realized */
    XrtPDSList waiting_data;
} XrtGearTipsCachedInfo;

/** Structure for cache */
typedef struct xrtgear_tips_cache{
	Display *display;
	Screen *screen;
	XrtGearTipsCachedInfo *info;
	struct xrtgear_tips_cache *next;
} XrtGearTipsCache;

#endif
