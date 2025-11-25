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

/** \file XrtOutliner.h
 * XRT/gear outliner public header file..
 * \version 4.3
 * \date 00/03/21
 * \author KL Group Inc.
 *
 * This file lists the public structures and function prototypes for the
 * XRT/gear outliner widget. This file is also included in XrtGearAll.h.
 *
 * <A HREF="http://www.klgroup.com">http://www.klgroup.com<A>
 */

#ifndef _XrtOutliner_h
#define _XrtOutliner_h

#include <Xm/Xm.h>
#include <stdio.h>
#include <stdlib.h>

#if defined(__STDC__) || defined(__VMS) || defined(VMS)
#include <limits.h>
#ifndef MAXINT
#define MAXINT		INT_MAX
#endif
#else
#include <values.h>
#endif

#ifndef XRTGEARSRC
#include <Xm/XrtGear.h>
#else
#include "XrtGear.h"
#endif
#ifdef OUTLINER_C
tatic char	sccsid_h[] = "@(#)XrtOutliner.h	4.3 00/03/21    KL Group Inc.";
#endif
#ifdef INTERNAL
#include <clip.h>
#endif

/**
 * Externally visible definition of the XRT/gear outliner WidgetClass.
 */
externalref WidgetClass xmXrtOutlinerWidgetClass;

typedef struct _XmXrtOutlinerClassRec *XmXrtOutlinerWidgetClass;
typedef struct _XmXrtOutlinerRec *XmXrtOutlinerWidget;

/**
 * Returns True if \c w is an XRT/gear outliner widget or a
 * subclass of an XRT/gear outliner widget.
 * \param w The widget to examine
 * \sa XmIsXrtXrtOutliner()
 */
#define IsXrtOutliner(w) \
		(XtIsWidget(w) && XtIsSubclass((w), xmXrtOutlinerWidgetClass))
		
/**
 * Returns True if \c w is an XRT/gear outliner widget or a
 * subclass of an XRT/gear outliner widget.
 * \sa IsXrtOuliner()
 */		
#define XmIsXrtOutliner(w) IsXrtOutliner(w)

#if defined(__cplusplus)
extern "C" {
#endif

/**
 * Returns the node of which an XEvent occured.
 * \param w The outliner widget containing the node in which the position is located.
 * \param event The detected XEvent.
 * \param location The returned position of the event, relative to the node over
 *        which it occured. If \c location is NULL, no event location is returned.
 *        \c location can have any of the following values:
 * \arg \c XRTGEAR_LOCATION_ON_LABEL Event is over the node.
 * \arg \c XRTGEAR_LOCATION_ON_SHORTCUT Event is on the node's shortcut button.
 * \arg \c XRTGEAR_LOCATION_ON_LABEL Event is on a column label.
 * \arg \c XRTGEAR_LOCATION_NOWHERE Event is not within any node's sphere of
 *      influence.
 * \return The node over which the event occured or NULL if the event did
 *         not occur over a node.
 */
extern Widget XrtGearOutlinerNodeFromXEvent(
#ifndef _NO_PROTO
        Widget w, XEvent *event, XrtGearLocation *location
#endif
);

/**
 * Returns the node corrsponding to an XY position (relative to the
 * root window).
 * \param w The outliner widget containing the node in which the position is located.
 * \param root_x The X-coordinate of the XY position.
 * \param root_y The Y-coordinate of the XY position.
 * \param location The returned position, relative to the node over
 *        which it occured. If \c location is NULL, no location is returned.
 *        \c location can have any of the following values:
 * \arg \c XRTGEAR_LOCATION_ON_LABEL Position is over the node.
 * \arg \c XRTGEAR_LOCATION_ON_SHORTCUT Position is on the node's shortcut button.
 * \arg \c XRTGEAR_LOCATION_ON_LABEL Position is on a column label.
 * \arg \c XRTGEAR_LOCATION_NOWHERE Position is not within any node's sphere of
 *      influence.
 * \return The node over which the event occured or NULL if the event did
 *         not occur over a node.
 */
extern Widget XrtGearOutlinerNodeFromXY(
#ifndef _NO_PROTO
        Widget w, int root_x, int root_y, XrtGearLocation *location
#endif
);

/**
 * Structure passed to the XmNxrtGearColumnMoveCallback routines.
 */
typedef struct {
	XrtGearReason reason;
	XEvent *event;
	Widget column;
	Widget target_sibling;
	Boolean doit;
} XrtGearColumnMoveCallbackStruct;

/**
 * Structure passed to the XmNxrtGearColumnSelectionCallback routines.
 */
typedef struct {
	XrtGearReason reason;
	XEvent *event;
	Widget old_column;
	Widget new_column;
	Boolean doit;
} XrtGearColumnSelectionCallbackStruct;

/**
 * Structure passed to XmNxrtGearCursorTrackingCallback.
 */
typedef struct {
	XrtGearReason reason;
	XEvent *event;
	Widget object;
	Cursor old_cursor;
	Cursor new_cursor;
} XrtGearCursorTrackingCallbackStruct;

/**
 * Structure passed to XmNxrtGearActivateCallback.
 */
typedef struct {
	XrtGearReason reason;
	XEvent *event;
	Widget container;
	Widget node;
	int click_count;
} XrtGearNodeActivateCallbackStruct;

/**
 * Structure passed to XmNxrtGearNodeCreateCallback.
 */
typedef struct {
	XrtGearReason reason;
	XEvent 		  *event;
	Widget 		  source_node;
	XrtGearObject label;
	Widget 		  node_style;
    XtPointer	  user_data;
	Widget 		  new_node;
} XrtGearNodeCreateCallbackStruct;

/**
 * Structure passed to XmNxrtGearNodeCurrentChangedCallback.
 */
typedef struct {
	XrtGearReason reason;
	XEvent *event;
	Widget container;
	Widget previous_node;
	Widget new_node;
	Boolean doit;
} XrtGearNodeCurrentChangedCallbackStruct;

/**
 * Structure passed to XmNxrtGearFolderStateCallback.
 */
typedef struct {
	XrtGearReason reason;
	XEvent *event;
	Widget container;
	Widget node;
	XrtGearFolderState new_state;
	XrtGearFolderState old_state;
	Boolean doit;
} XrtGearNodeFolderStateCallbackStruct;

/**
 * Structure passed to XmNxrtGearNodeMoveCallback.
 */
typedef struct {
	XrtGearReason reason;
	XEvent *event;
	unsigned char operation; /**< XmDROP_MOVE or XmDROP_COPY */
	Widget node;
	Widget old_parent;
	Widget new_parent;
	Widget new_next;
	Boolean doit;
} XrtGearNodeMoveCallbackStruct;

/**
 * Structure passed to XmNxrtGearImportCallback.
 */
typedef struct {
	XrtGearReason	reason;
	XEvent 		  	*event;
	String		   	target;
	String		  	data;
	unsigned long	data_length;
	Widget			node;
	Boolean			doit;
} XrtGearOutlinerImportCallbackStruct;

/**
 * Structure passed to XmNxrtGearPrintCallback.
 */
typedef struct {
	int	reason;	
	XEvent *event;
	int current_page;
	int total_pages;
	int across_pages;
	int down_pages;
	int	page_number;			/**< read/write */
	String header, footer;		/**< read/write */
	FILE *fp;					/**< read/write */
	Boolean	write_file_header; 	/**< True if first page */
	Boolean	write_file_trailer;	/**< True if last page */
	Boolean	doit;				/**< Initially True */
} XrtGearPrintCallbackStruct;

/**
 * Structure passed to XmNxrtGearSelectionCallback.
 */
typedef struct {
	XrtGearReason reason;
	XEvent *event;
	Widget container;
	Widget node;
	XrtGearObject selected_node_list;
	Boolean doit;
} XrtGearSelectCallbackStruct;

/**
 * Structure passed to XmNxrtGearNodeValidateCallback.
 */
typedef struct {
	XrtGearReason	reason;
	XEvent			*event;
	Widget			node;
	XrtGearObject	old_label;
	int				column;
	String			value;		/**< read/write */
	Boolean 		doit;		/**< Initaially True */
	Boolean			bell;		/**< Initaially True */
} XrtGearNodeValidateCallbackStruct;

/**
 * Structure passed to XmNxrtGearNodeEnterCellCallback.
 */
typedef struct {
	XrtGearReason	reason;
	XEvent			*event;
	Widget			previous_node;
	int				previous_column;
	Widget 			editor;
	Widget			new_node; 	/**< read/write */
	int				new_column;	/**< read/write */
	Boolean 		doit;		/**< Initaially True */
} XrtGearNodeEnterCellCallbackStruct;

#if defined(_NO_PROTO) && !(defined(__pyrsoft))
extern int XrtGearOutlinerVaDrawPS();
#else
extern int XrtGearOutlinerVaDrawPS(Widget widget, FILE *fp, ...);
#endif

#if defined(_NO_PROTO) && !(defined(__pyrsoft) || defined(DEC_ULTRIX))

extern Widget XmCreateXrtOutliner();
extern int XrtGearOutlinerDrawPS();
extern Boolean XrtGearOutlinerMoveColumns();
extern Widget XrtGearOutlinerGetClipWidget();
extern Boolean XrtGearOutlinerCommitEdit();
extern Boolean XrtGearOutlinerCancelEdit();
extern Boolean XrtGearOutlinerTraverseToCell();
#else

extern Widget XmCreateXrtOutliner(Widget parent, String name,
								  Arg *arglist, int nargs);
extern int XrtGearOutlinerDrawPS(Widget widget, FILE *fp,
								 XrtGearPSarg *args, int num_args);
extern Boolean XrtGearOutlinerMoveColumns(Widget outliner,
						   int destination, int source, int num_to_move);

/**
 * Return the clip widget used by the outliner.
 * This function will return the clip widget used by the outliner to
 * draw the nodes, folders, labels, shortcuts, and connecting lines.
 * This widget reveives events from the user and is the one whose
 * translations must be overridden when you are attempting to change
 * the behaviour of the outliner widget.
 * \param outliner The outliner widget whose clip widget is to be
 *                 returned.
 * \return The clip widget beloning to \c outliner or NULL if \c outliner
 *         in not a valid XRT outliner widget.
 */
extern Widget XrtGearOutlinerGetClipWidget(Widget outliner);
extern Boolean XrtGearOutlinerCommitEdit(Widget outliner, Boolean unmap);
extern Boolean XrtGearOutlinerCancelEdit(Widget outliner);
extern Boolean XrtGearOutlinerTraverseToCell(Widget outliner, Widget node,
											 int column);
#endif

#if defined(__cplusplus)
}
#endif


#endif /* _XrtOutliner_h */
