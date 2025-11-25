////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1998 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
#ifndef PATDISPP_H
#define PATDISPP_H

#include <X11/Intrinsic.h>

#include <X11/IntrinsicP.h>

#include <Xm/XmP.h>

#include <Xm/PrimitiveP.h>


#include "patData.hxx"
#include "patDisp.hxx"

// Tuning parameters for scroll bar algorithm.  SB_LOOKAROUND_DIST is how
// much line-counting it can do around the displayed position.  A minimum
// of 100 lines to avoid the possibility of of missing the landing at
// either end.  BASE_REALITY_INDEX is how much to weight the estimated
// absolute line number (which is jittery and can be quite inacurate when
// large scan vectors or comments are involved), versus the scroll-bar
// relative line number, which may be globally inacurate.
const int SB_LOOKAROUND_DIST = 400;
const int BASE_REALITY_INDEX = 8;

// Size of vector line-height cache (should be just slightly larger than
// SB_LOOKAROUND_DIST)
const int LH_CACHE_SIZE = SB_LOOKAROUND_DIST + 10;

typedef struct _PatDispClassPart{
    int ignore;
} PatDispClassPart;

typedef struct _PatDispClassRec{
    CoreClassPart  core_class;
    XmPrimitiveClassPart primitive_class;
    PatDispClassPart  patDisp_class;
} PatDispClassRec;

enum dragStates {NOT_CLICKED, DRAGGING_FIELD_BOUNDARY, DRAGGING_HEADER_BOUNDARY,
	PRIMARY_CLICKED, PRIMARY_DRAG, PRIMARY_RECT_DRAG, HEADER_CLICKED,
	HEADER_DRAG, DRAG_CANCELED};
	
enum multiClickStates {NO_CLICKS, ONE_CLICK, TWO_CLICKS, THREE_CLICKS};

// extern PatDispClassRec nPatDispClassRec;

typedef struct _PatDispPart {
    // resources
    PatternData *data;
    Pixel selectFGPixel, selectBGPixel, highlightFGPixel, highlightBGPixel;
    Pixel cursorFGPixel, headerBGPixel, failColor, prohibColor;
    Pixel cellColors[10];
    XFontStruct *fontStruct;
    XFontStruct *boldFontStruct;
    XFontStruct *hdrTitleFont;
    XFontStruct *hdrSignalFont;
    XFontStruct *hdrSignalBoldFont;
    Boolean readOnly;
    Boolean overstrike;
    Boolean vecOverstrike;
    Boolean constrainToHdr;
    Boolean inlineHeaders;
    Boolean moveVertical;
    int rows, columns[N_PAT_HORIZ_FIELDS];
    int marginWidth, marginHeight;
    int scanWrapMargin;
    int cursorBlinkRate;
    Widget vScrollBar, hScrollBars[N_PAT_HORIZ_FIELDS];
    Widget headerBGMenuPane, vectorBGMenuPane;
    XtCallbackList focusInCB;
    XtCallbackList focusOutCB;
    // private state
    GC gc;
    unsigned char lineHeightCache[LH_CACHE_SIZE];
    int fieldBoundaries[N_PAT_HORIZ_FIELDS];
    int hScrollPos[N_PAT_HORIZ_FIELDS];
    int topHeaderHeight;    	    	// Pixel offset to top content position
    int topVector;  	    	    	// Scroll position of top displayed vec.
    int topVectorLine;	    	    	// Scroll pos withing top vector
    int lastTopVector;	    	    	// Maximum scroll position of the widget
    int lastTopVectorLine;
    int estLineNum;	    	    	// Most recent guess as to the line #
    	    	    	    	    	// of the current top line of the widget
    int lhCacheValid;	    	    	// Cached vector-height results for
    int lhCacheStart;	    	    	//  scroll-bar calculations
    int lhCacheEnd;
    int lineCountCacheValid;  	    	// Cached estimate of the total number
    int cachedLineCount;  	    	//  of lines in the pattern for scroll
    	    	    	    	    	//  bar algorithm
    int cursorVector;	    	    	// Cursor position
    int cursorField;
    int cursorPos;
    int cursorOn;   	    	    	// Cursor blanking
    int hdrTrackerBlanked;  	    	// Tracker blanking
    int indexTrackerBlanked;
    int cursorPreferredCol;	    	// Column for vert. cursor movement
    int menuPostVector;     	    	// Last vector/header for which a menu
    	    	    	    	    	// was posted
    Time lastBtnDown;			// Timestamp of last button down event
    					// for multi-click recognition
    int multiClickState;		// How many clicks in this multi-click
    					// sequence so far
    int mouseX, mouseY;			// Last known mouse position in drag
    					// operation (for autoscroll)
    int fixTopHdrHeight;    	    	// True if user has dragged header
    	    	    	    	    	// boundary (stop tracking size changes)
    int dragState;  	    	    	// Marker for drag in progress
    int btnDownX;   	    	    	// Original button press starting drag
    int btnDownY;
    int dragField;
    int dragOrigHeaderHeight;
    int dragOrigFieldBoundaries[N_PAT_HORIZ_FIELDS];
    int anchorVector;	    		// Anchor positions for drag operations
    int anchorField; 
    int anchorPos;
    int rectAnchor;
    XtIntervalId autoScrollProcID;	// id of timer proc for cursor blink
    XtIntervalId cursorBlinkProcID;	// id of timer proc for cursor blink
    int visibility;			// Window visibility (see XVisibility
    					// event)
    int cursorHeader;                   // Header ID of cursorVector
    int lastFieldCopied; // 120262 05-22-2008 AE - for consistency when pasting

} PatDispPart;

typedef struct _PatDispRec {
   CorePart        core;
   XmPrimitivePart primitive;
   PatDispPart     patDisp;
} PatDispRec;

void PDCountNLines(PatDispWidget w, int nLines, int fromVector,
	int fromLine, int *toVector, int *toLine, int *actualLines = NULL);
void PDCountBackwardNLines(PatDispWidget w, int nLines, int fromVector,
	int fromLine, int *toVector, int *toLine, int *actualLines = NULL);
void PDAdjustFieldBoundary(PatDispWidget w, int field, int newBoundary);
int PDUpdateTopHeaderHeight(PatDispWidget w, int redisplayOnChange,
	int requestedHeight=-1);

#endif
