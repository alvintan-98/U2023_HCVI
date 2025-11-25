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

/** \file XrtOutlinerP.h
 * Private implmentation of the XrtOutliner widget.
 * \version 4.4
 * \date 00/03/21
 * \author KL Group Inc.
 *
 * <A HREF="http://www.klgroup.com">http://www.klgroup.com<A>
 */

#ifndef _XrtOutlinerP_h
#define _XrtOutlinerP_h

/* Unix specific */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#ifdef __VMS
#include <time.h>
#endif

/* Motif and Xt spcecific. */
#include <X11/IntrinsicP.h>
#include <X11/CoreP.h>
#include <X11/CompositeP.h>
#include <X11/ConstrainP.h>
#include <Xm/XmStrDefs.h>
#include <Xm/RepType.h>
#include <Xm/ManagerP.h>  /* Superclass header file */
#include <Xm/ScrollBarP.h>
#include <Xm/DrawingAP.h>
#include <Xm/PushBP.h>
#include <Xm/PushBG.h>
#include <Xm/ScrolledW.h>

/* These are project specific */
#ifndef SRC
#	include "crypt.h"
#endif
#include "draw.h"
#include "canon.h"
#include "util.h"
#include "XrtList.h"
#include "XrtNode.h"
#include "XrtNodeI.h"
#include "XrtNodeFolder.h"
#include "XrtNodeFolderI.h"
#include "XrtColumn.h"
#include "node.h"
#include "XrtOutliner.h"
#include "clip.h"
#ifndef SRC
#   include "crypt.h"
#endif

/* PostScript structs */
#include "ps_structs.h"

#ifndef GMode
#define GMode(g) ((g)->request_mode)
#endif
#ifndef IsX
#define IsX(g) (GMode (g) & CWX)
#endif
#ifndef IsY
#define IsY(g) (GMode (g) & CWY)
#endif
#ifndef IsWidth
#define IsWidth(g) (GMode (g) & CWWidth)
#endif
#ifndef IsHeight
#define IsHeight(g)         (GMode (g) & CWHeight)
#endif
#ifndef IsBorder
#define IsBorder(g)         (GMode (g) & CWBorderWidth)
#endif
#ifndef IsQueryOnly
#define IsQueryOnly(g)			(GMode (g) & XtCWQueryOnly)
#endif

#ifndef __STDC__
#define const
#endif

#ifdef XRTOUTLINER_C
#ifdef NDEBUG
static char	sccsid_ph[] = "@(#)XrtOutlinerP.h	4.4	00/03/21	KL Group Inc.";
#endif
#endif

/*
 * Constant for the tab button part index and the offset record
 * pointer definition.
 */
#define XmXrtOutlinerIndex (XmManagerIndex + 1)
extern XmOffsetPtr xrtgear_outliner_offsets;
extern XmOffsetPtr xrtgear_outl_constraint_offsets;


/**
 * No new fields for the Outliner widget class record.
 */
typedef struct {
	XtPointer extension;
} XrtOutlinerClassPart;

/**
 * Full class record declaration.
 */
typedef struct _XmXrtOutlinerClassRec {
	CoreClassPart core_class;
	CompositeClassPart composite_class;
	ConstraintClassPart  constraint_class;
	XmManagerClassPart  manager_class;
	XrtOutlinerClassPart outliner_class;
} XmXrtOutlinerClassRec;
externalref XmXrtOutlinerClassRec xmXrtOutlinerClassRec;

/* Define a union for all the important Outliner's widget
 * children, so they can be addressed as structure members
 * or array member.
 */

typedef struct _outl_children {
    Widget scroll_bar_vert;
    Widget scroll_bar_horiz;
    Widget clip_nodes;
	Widget text_editor;
} outlChildren;
#define OUTL_MANAGED_SET_SIZE (sizeof(outlChildren)/sizeof(Widget))
typedef union _outl_managed_set {
    outlChildren w;
    Widget widgets[OUTL_MANAGED_SET_SIZE];
} outlManagedSet;

/**
 * Define a private record where to store the infomation
 * related to the children widgets.
 */
typedef struct _outl_widget_data {
  Widget w;
  XRectangle rect;
} outlWidgetData;

/**
 * Since we will have to address an array of those widget
 * we are building an index to access each array element.
 */
typedef enum {
	SCROLL_BAR_VERT_INDEX,
	SCROLL_BAR_HORIZ_INDEX,
	TEXT_EDITOR_INDEX,
	CLIP_NODES_INDEX
} outlWidgetDataIndex;
#define INTERNAL_WIDGET_NUM (CLIP_NODES_INDEX + 1)


/*
 * Define a union for the XRectangles associated with
 * the Outliner's children managed set.
 */
typedef struct _outl_children_rectangles {
    XRectangle scroll_bar_vert;
    XRectangle scroll_bar_horiz;
	XRectangle clip_nodes;
	XRectangle text_editor;
} outlChildrenRectangles;

typedef union _outl_rectangles {
    outlChildrenRectangles child_rect;
    XRectangle rectangles[OUTL_MANAGED_SET_SIZE];
} outlRectangles;

typedef enum {
    NONE = 0,
	DEFAULT_CURSOR,
    HORIZ_CURSOR
} CursorType;

typedef enum {
	DIRECTION_NONE,
	DIRECTION_UP,
	DIRECTION_DOWN
} Direction;


typedef struct {
	Boolean     initialized;
	XrtGearIcon source;
	XrtGearIcon valid;
	XrtGearIcon invalid;
	XrtGearIcon node;
	XrtGearIcon selection;
	XrtGearIcon sub_tree;
	XrtGearIcon column;
} DragIcons;

typedef enum {
	IE_INVALID,
	IE_NODE,
	IE_SELECTION,
	IE_COLUMN,
	IE_TEXT
} IEType;

/**
 * Info used when exporting nodes from the outliner.
 */
typedef struct {
	IEType        type;      /**< node, selection, or columns */
	XrtGearObject target_list;
	XrtGearObject atom_list;
	XrtGearObject converter_list;
	Widget		  source_object;
	Boolean       dragging;  /**< Are we currently dragging something? */
	Widget        drag_widget;    /**< drag widget id */
	Window        drop_window;/**< Window of drop zone */
	unsigned char drag_operation; /**< are we doing a MOVE or COPY? */
	DragIcons	  icons;   /**< pixmaps used by various states and */
							 /**< operations */
	unsigned int  icon_width;
	unsigned int  icon_height;
	XrtGearObject processed_list;
	/* the following widget id's are stored here for speed */
	Widget        state_icon; /**< i.e. valid or invalid drop site */
	Widget        source_icon;/**< i.e. icon showing rows, columns, or range */
	XtPointer    *transfer_data; /**< data we have allocated for transfer */
} ExportInfo;

/**
 * Info needed when importing into the outliner.
 */
typedef struct {
	IEType        type;    		  /**< node, nodes or columns */
	XrtGearObject target_list;
	XrtGearObject atom_list;
	XrtGearObject converter_list;
	Widget		  target_object;  /**< Object we are dropping onto */
	XrtGearObject processed_list;
	unsigned char drop_site_status;
	unsigned char drop_operation;      /**< are we doing a MOVE or COPY? */
	Boolean       dropping;       /**< flag indicates if dropping is */
								  /**< currently occuring in the widget */
} ImportInfo;

/**
 * In order to speed up traversing through a large list of children,
 * the last position will be stored, so it can be searched from instead
 * of starting from scratch.
 */
typedef struct {
	Boolean			valid;
	XrtGearObject	list;
	Widget			item;
	int				position;
} XrtGearNodeCache;

/**
 *	The Outliner Instance Record.
 */
typedef struct _XmXrtOutlinerPart {
	/* Outliner public resources */
	XtCallbackList 				activate_callback;  /**< This should be always
													   first. */
	Boolean						initialized;
	unsigned char 				scrollbar_placement;
	Boolean 					auto_sort;
    XrtGearBorderLocation 		border_location;
    XrtGearBorderType 			border_type;
	char 						char_width_char;
	Boolean 					column_labels_show;
    XrtGearObject 				column_list;
	Boolean						column_move_allow;
	XtCallbackList				column_move_callback;
    XrtGearObject 				column_order_list;
	Widget 						column_selected;
	XtCallbackList 				column_selection_callback;
	Boolean						current_edit;
	Widget 						current_node;
	Cursor 						cursor;
	Cursor 						cursor_resize_width;
	Boolean 					cursor_tracking;
	XtCallbackList				cursor_tracking_callback;
	Boolean 					double_buffer;
	int							edit_column;
	XtCallbackList				enter_cell_callback;
	int							previous_edit_column;
	Widget						previous_edit_node;
	Widget						edit_node;
	XrtGearEditType				edit_type;
	Boolean						editable;
	Widget						editor;
	int 						folder_state_mask;
	XtCallbackList 				state_callback;
	XmFontList 					fontlist;
    int 						height_preferred_count;
	XrtGearSizingPolicy 		height_sizing_policy;
	XrtGearWidgetResizePolicy 	height_resize_policy;
	int		   				    height_virtual;
	Dimension 					highlight_thickness;
	Dimension 					margin_height;
	Dimension 					margin_width;
	Boolean						node_check_for_duplicates;
	XrtGearObject 				node_child_list;
	XrtGearNodeCache			node_cache;
	XrtGearListItemCompareProc 	compare_proc;
	XtCallbackList 				node_create_callback;
	XtCallbackList 				node_current_changed_callback;
	Dimension 					node_height;
    XrtGearSizingPolicy 		node_height_sizing_policy;
	XtCallbackList				import_callback;
	XrtGearImportPolicy			node_import_policy;
	int 						node_indent;
	XtCallbackList 				node_move_callback;
	XrtGearMovePolicy	 		node_move_policy;
	Dimension 					node_spacing;
	Widget						node_style_default;
	XrtGearObject 				node_style_list;
	Widget 						node_top;
	XrtGearObject 				node_visible_list;
	XrtGearPSFontMap *			ps_font_map_list;
	XtCallbackList				print_callback;
	Boolean 					repaint;
	XtCallbackList 				resize_callback;
	Widget 						scroll_bar_horiz;
	XrtGearDisplayPolicy 		scroll_bar_horiz_display_policy;
	Dimension 					scroll_bar_horiz_spacing;
	Widget 						scroll_bar_vert;
	XrtGearDisplayPolicy 		scroll_bar_vert_display_policy;
	Dimension 					scroll_bar_vert_spacing;
	XtCallbackList 				selection_callback;
	XrtGearObject 				selected_node_list;
	Widget 						text_editor;
    String						tree_data;
	XrtGearSelectionPolicy 		gear_selection_policy;
	XrtGearSelectionRestrictions selection_restrictions;
	Dimension 					shadow_thickness;
	XrtGearTextClipPolicy 		text_horiz_clip_policy;
	XtCallbackList 				validate_callback;
	int 						width_preferred_count;
	XrtGearSizingPolicy 		width_sizing_policy;
	XrtGearWidgetResizePolicy 	width_resize_policy;
	int							width_virtual;
    Boolean                     highlight_on_drag;
#ifndef SRC
	KEY_VARIABLE;
	LOCK_VARIABLE;
#endif
	/* Outliner private data */
	Widget 						w; /**< back pointer to outliner widget */
	Display						*display; 	/**< outliner's display */
	int							depth;		/**< outliner's color depth */
	Screen 						*screen;	/**< outliner's screen */
	Window						window; 	/**< outliner's window */
	Pixmap						render_buffer;
	                                 /**< pixmap used in double buffering */

    Widget 						anchor_node;
    unsigned 					int mask;
    Cardinal 					node_index;
	int 						num_nc_nodes; /**< number of non collapsed
												 children nodes */
	GC							border_gc;
    /*
	 * The child widget information like the widget  and its
	 * geometry are set inside the data structure.
	 */
    Widget 						clip_nodes_widget;
    XRectangle					column_labels_rect;
    outlWidgetData 				widget_data[INTERNAL_WIDGET_NUM];
	Window						editor_window;

	Dimension					minimum_height;
	Dimension					minimum_width;
	Dimension					preferred_height;
	Dimension					preferred_width;
	Dimension					scroll_bar_vert_width;
	Dimension					scroll_bar_horiz_height;
	Dimension					column_labels_height;
	Boolean						clear_exposed_area;

	/* resources for highlighting and unhighlighting */
	Boolean						is_current_node_same;
	Widget 						current_node_old;
	Widget						current_node_above;
	XrtGearObject				node_range_list;


	/*
	 * import export structures
	 */
	ImportInfo					import_info;
	ExportInfo					export_info;

	/* cursor info */
	Cursor 						current_cursor;
 	Widget						cursor_object;							
	XrtGearReason				track_reason;

	/* column resizing information */
	Widget 						resize_column; /**< column being resized */
	int							resize_position;
	Dimension					resize_current_width;
	GC 							resize_line_gc;	

    /*
	 * The default character width and height are derived from
     * resource char_width_char.
     */
    Dimension 					char_width;   	 /**< pixel width for CHAR width
													calculations*/
	Dimension 					fontlist_height; /* *<maximum height of the
													XmNfontList used as pixel
													height for CHAR height
													calculations  */
	/*
	 * Hint variables used for laying out widgets
	 */
	Boolean						is_scrolling;
	/**< if is_scrolling is set to true then we know that we can use the
	   current direction to figure out the new top_offset */
	Direction					current_direction; /**< last direction in which
													  the list was moved */
	Boolean						use_current_offsets;
	/**< this tells the widget to use the current offsets (nxt two vars)
	   rather than recaclulating.  Basically this is set internally */
	Position  					current_alignment; /**< Whether to align the
													  bottommost or topmost
													  visible node to the edge
													  of the viewing area */
	XrtGearObject 				new_list; /**< new precalculated visible list to
											 use */
	int							top_offset; /**< from the begining of
											   the list to the visible
											   window */
	int							old_top_offset;
	int							left_offset;
	int							old_left_offset;

	/*
	 * PostScript Rendering information pointers
	 */
	Boolean						do_screen; /**< True when rendering to X */
	PsDisplay					*ps_display; /**< PostScript rendering
												info structure */
	XrtGearObject				timeout_list; /**< list of timeouts that
												 have been added toi
												 the widget, so that
												 we can make sure that
												 they are all gone
												 when it comes time to
												 destory the widget */	
	Widget						default_column; /**< id of default
												   column that we
												   created when the
												   widget was realized
												   without any
												   columns.  We destroy
												   this if someone
												   later creates a
												   column */
	Boolean						default_column_pending_delete;
	/**< button 1 click information */
	int click_count;
	Time click_time;
	XrtGearLocation click_location;
	/* layout flags */
	Boolean doing_layout;
	Boolean configuring_node_area;
	Boolean redo_layout;

	/**< background gc of the outliner */
	GC background_gc;
} XmXrtOutlinerPart;

/**
 * Full instance record declaration.
 */
typedef struct _XmXrtOutlinerRec {
	CorePart		core;
	CompositePart  composite;
	ConstraintPart constraint;
	XmManagerPart  manager;
	XmXrtOutlinerPart outliner_part;
} XmXrtOutlinerRec;

/** Define the constraint part structure. */
typedef struct {
	/* Constraint resources. */
    int position;
    int type;
	/* Constraint private resources. */
    Boolean initiator;
} XmXrtOutlinerConstraintPart;

/** Define the full constraint record. */
typedef struct _xrtOutlinerConstraintRec {
	XmManagerConstraintPart manager;
	XmXrtOutlinerConstraintPart outliner;
} XmXrtOutlinerConstraintRec, *XmXrtOutlinerConstraintPtr;

#define CallSuperClassInsertChildProc(w) \
    (*(((CompositeWidgetClass)XtSuperclass(w))->composite_class.insert_child))\
	 (w)
#define CallSuperClassDeleteChildProc(w) \
    (*(((CompositeWidgetClass)XtSuperclass(w))->composite_class.delete_child))\
	 (w)

/* Macros to access the resource values */
#undef Core_Part
#define Core_Part(w,name,type) \
          XmField(w,xrtgear_outliner_offsets,Core,name,type)
#undef Comp_Part
#define Comp_Part(w,name,type) \
          XmField(w,xrtgear_outliner_offsets,Composite,name,type)
#define Comp_Children(w) Comp_Part(w,children,WidgetList)
#define Comp_NumChildren(w) Comp_Part(w,num_children,Cardinal)
#define OutlConst_Part(w,name,type) XmConstraintField\
		(w,xrtgear_outl_constraint_offsets,XmXrtOutliner,name,type)

#define Outl_ManPart(w,name,type) \
          XmField(w,xrtgear_outliner_offsets,XmManager,name,type)

#define Outl_Part(w,name,type) \
          (XmField(w,xrtgear_outliner_offsets,XmXrtOutliner,name,type))
/* Do not modify this part because this code in automatically
 * generated. */
#define  OutlinerPart(w) \
      ((XmXrtOutlinerPart *)&Outl_Part(w,activate_callback,XtCallbackList))

#if 0
#define OutlPrivate_ScrollBarVert(ow)  \
       ((Widget )(OutlinerPart(ow)->widget_data[SCROLL_BAR_VERT_INDEX].w))
#else
#define OutlPrivate_ScrollBarVert(ow) \
       Outl_Part(ow,widget_data[SCROLL_BAR_VERT_INDEX].w,Widget)
#endif
#define OutlPrivate_ScrollBarHoriz(ow) \
       Outl_Part(ow,widget_data[SCROLL_BAR_HORIZ_INDEX].w,Widget)
#define OutlPrivate_ClipNodes(ow) \
       Outl_Part(ow,widget_data[CLIP_NODES_INDEX].w,Widget)
#define OutlPrivate_ScrollBarVertRectangle(ow) \
       Outl_Part(ow,widget_data[CLIP_NODE_INDEX].w,Widget)
#define OutlPrivate_TextEditor(ow) \
       Outl_Part(ow,widget_data[TEXT_EDITOR_INDEX].w,Widget)	
#define OutlConst_Initiator(ow)  OutlConst_Part(ow,initiator,Boolean)

extern Dimension xrtgear_outl_getNodeHeight(XmXrtOutlinerPart *outl,
											Widget node);
extern XrtGearObject xrtgear_outl_calcPageFromCurr(XmXrtOutlinerPart *outl);
extern void xrtgear_outl_layoutColumns(Widget outliner, int offset);

/**
 * Internal Definitions and Enum's.
 */
typedef enum {
  XRTGEAR_NODE_TYPE_NONE,
  XRTGEAR_NODE_TYPE_LABEL,
  XRTGEAR_NODE_TYPE_NODE
} xrtgearNodeType;


/**
 * We create quarks for the possible parameters that can be passed to
 * the action routines.  Since many of the strings are reused, we only
 * do it globally.
 */
typedef enum {
	cInvalidParam = 0,
	cBottomOfPage,
	cBottomOfTree,
	cCancel,
	cColumn,
	cCurrent,
    cCurrentExtend,
	cNext,
	cNextPage,
	cNextParent,
	cNode,
	cParentNode,
	cPointer,
	cPrevious,
	cPreviousPage,
	cShortCut,
	cTopOfPage,
	cTopOfTree,
	cStart,
	cEnd,
	cForward,
	cBackward,
	cReset,
	cLocal,
	cTree,
	cExtend,
	cAdd,
	cSelection,
	cCopy,
	cMove,
	cTrue,
	cFalse
} actionCanon;

#define GET_ACTION(INDEX) (actionCanon) xrtgear_CanonStringToCanon(\
						xrtgear_outl_actionCanonNames,\
						xrtgear_outl_nActionCanonNames, params[INDEX])
#ifndef XRTOUTLINER_C
extern XrtCanonStringRec xrtgear_outl_canonNames[];
extern int xrtgear_outl_nCanonNames;
extern XrtCanonStringRec xrtgear_outl_actionCanonNames[];
extern int xrtgear_outl_nActionCanonNames;
extern XtTranslations xrtgear_nodeTransParsed;
extern XtTranslations xrtgear_singleAutoTransParsed;
extern XtTranslations xrtgear_singleTransParsed;
extern XtTranslations xrtgear_rangeTransParsed;
extern XtTranslations xrtgear_multipleTransParsed;
extern XtTranslations xrtgear_multipleAutoTransParsed;
extern XtTranslations xrtgear_selectNoneTransParsed;
extern XtTranslations xrtgear_columnLabelTransParsed;
#endif

/*
 * Prototypes for internal routines
 */

extern void xrtgear_outl_makeNodeVisible(Widget outliner, Widget node);
extern Widget xrtgear_outl_getOutliner(Widget node);
extern Widget xrtgear_outl_nodeFromXEvent(Widget outliner, Widget w,
					  XEvent *event, XrtGearLocation *location);
extern Widget xrtgear_outl_nodeFromRootXY(XmXrtOutlinerPart *outl,
							Position root_x, Position root_y,
							XrtGearLocation *location);
extern Widget xrtgear_outl_nodeFromXY(XmXrtOutlinerPart *outl, Widget w,
						Position x, Position y,
						XrtGearLocation *location);
extern void xrtgear_outl_traverseToNode(Widget outliner, Widget node);
extern Boolean xrtgear_outl_isNodeVisible(Widget outliner, Widget node);
extern void xrtgear_outl_changeFolderState(Widget outliner, Widget node,
										  XrtGearFolderState state);
extern void xrtgear_outl_GetBackgroundDefault( Widget w, int offset, XrmValue *val);
extern void xrtgear_outl_GetForegroundDefault( Widget w, int offset, XrmValue
									  *val);
extern XrtGearObject  xrtgearGetNodeChildList( Widget w);
extern Widget xrtgear_outl_getDefaultNodeStyle(Widget outliner);

extern void xrtgear_outl_NodeHeight( Widget w, int offset, XrmValue *value);
extern void xrtgear_outl_NodeSpacingDefault( Widget w, int offset,
											 XrmValue *value);
extern Dimension xrtgear_outl_GetHighlightThickness( Widget w);
extern Boolean xrtgear_outl_GetDefaultFont( Widget w, XFontStruct **fs);
extern Pixel xrtgear_outl_GetForeground( Widget w);
extern Pixel xrtgear_outl_GetBackground( Widget w);
extern XmFontList xrtgear_outl_GetFontList( Widget w);
extern GC xrtgear_outl_GetBackgroundGC( Widget w);
extern XrtGearTextClipPolicy xrtgear_outl_getClipPolicy( Widget w);
extern int xrtgear_outl_numNonCollapsedNodesInTree(Widget outliner,
		   Widget root, unsigned long *height_sum);
extern XmXrtOutlinerPart *xrtgear_outl_getOutlinerPart(Widget w);
extern XrtGearNodeCache *xrtgear_outl_getNodeCache(Widget w);
extern void xrtgear_outl_relayoutNodeStuff(XmXrtOutlinerPart *outl,
										   Boolean reconfigure);
extern XrtGearObject xrtgear_outl_getColumnList(Widget wid);
extern Dimension xrtgear_outl_getShadowThickness(Widget w);
extern int xrtgear_outl_setScrollBarSliderSize(Widget scrollbar,
											   Dimension slider_size);
extern Widget xrtgear_outl_getNodeStyle(Widget w, Widget node);
extern XmVisibility xrtgear_outl_getVisibility(Widget outliner, Widget node);
extern void xrtgear_outl_check_vert_scrollbar(XmXrtOutlinerPart *outlPart);
extern void xrtgear_outl_recalcHorizScrollbar(XmXrtOutlinerPart *outlPart);
extern Widget xrtgear_outl_getFirst(XrtGearObject list);
extern Widget xrtgear_outl_getLast(XrtGearObject list);

#define RECALC_OFFSET -1
extern void xrtgear_outl_recalcVerticalScrollbar(XmXrtOutlinerPart *outlPart,
												 int new_offset);

extern Boolean xrtgear_outl_checkColumnForRepaint(Widget outliner,
												  Widget column);
extern void xrtgear_outl_Redisplay(Widget w, XEvent *event, Region region);

extern void xrtgear_outl_repaintNode(XmXrtOutlinerPart *outl, Widget node);
extern void xrtgear_outl_RepaintVisibleNodes(XmXrtOutlinerPart *outl);
extern Widget xrtgear_outl_borderFromXEvent(Widget outliner, XEvent *event,
                    XrtGearReason *reason, XrtGearColumnResizePolicy *policy);
extern void xrtgear_set_cursortracking_handler(XmXrtOutlinerPart *outl,
																Widget widget);
extern XrtGearObject xrtgear_calcPageFromTopOffset(XmXrtOutlinerPart *outl,
						  int *top_offset, Position *alignment_offset);
extern XrtGearObject xrtgear_calcPageAfter(XmXrtOutlinerPart *outl,
						  Widget topnode, Position *alignment_offset);
extern XrtGearObject xrtgear_calcPageBefore(XmXrtOutlinerPart *outl,
			     Widget bottomnode, Position *alignment_offset);
extern void xrtgear_initColumnsLayout(Widget w);							
extern void xrtgear_calculateVirtualHeight(Widget outliner);
extern void xrtgear_doChangeState(Widget outliner, XEvent *event, Widget node,
			  XrtGearFolderState new_state);
extern void xrtgear_TrackCursorAction(Widget w, XtPointer data, XEvent *event,
                         Boolean *dispatch);
extern void xrtgear_outl_layoutChildren(XmXrtOutlinerPart *outl);
extern void xrtgear_outl_calcMinSize(XmXrtOutlinerPart *outl);
extern void xrtgear_outl_calcPrefSize(XmXrtOutlinerPart *outl,
				 Dimension *preferred_width, Dimension *preferred_height);
extern void xrtgear_outl_addScrollCBs(Widget scrollbar, XtCallbackProc proc,
						XtPointer client_data);
extern void xrtgear_outl_scrollVertCB(Widget w, XtPointer client_data,
					 XmScrollBarCallbackStruct *cbs);
extern void xrtgear_outl_scrollHorizCB(Widget w, XtPointer client_data,
					 XmScrollBarCallbackStruct *cbs);
extern void xrtgear_outl_travToNode(Widget outliner, XEvent *event,
									Widget node, XrtGearObject new_list,
									Position new_alignment);
extern void xrtgear_outl_nodeChildChanged(XrtGearObject list,
						  XrtGearListChangedCallbackStruct *cbs);
extern void xrtgear_outl_checkVertSB(XmXrtOutlinerPart *outl,
											 int max, int size);
extern void xrtgear_outl_checkHorizSB(XmXrtOutlinerPart
									  *outl, int max, int size);
extern void xrtgear_actionResizeColumn(Widget w, XEvent *event, String *params,
									   Cardinal *nparams);
extern void xrtgear_outl_Realize(Widget tw, XtValueMask *valueMask,
					 XSetWindowAttributes *attributes);
extern Boolean xrtgear_outl_SetValues(Widget cur, Widget req, Widget new,
							   ArgList args, Cardinal num_args);
extern void xrtgear_outl_Initialize(Widget, Widget, ArgList, Cardinal *);
void xrtgear_outl_clearAllNodes(XmXrtOutlinerPart *outl, XEvent *event);

#endif /* _XrtOutlinerP_h */
/* DON'T ADD ANYTHING AFTER THIS #endif */
