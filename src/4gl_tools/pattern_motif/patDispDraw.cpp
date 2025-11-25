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
//
// Written by Mark Edel
//
//    This module follows programming conventions which I would prefer were
//    kept intact (at least as long as I am maintaining it).  Please see
//    main.c for the details.  -- Mark
//
// This file contains the drawing and measuring routines used by the
// pattern display widget.
//

#include <stdio.h>
#include "pt.hxx"
#include "patDispP.hxx"
#include "util.hxx"
#include "patDispDraw.hxx"

/** @def HIDDEN_MARKER_SIZE, Size in pixels of small square symbol which marks hidden signals */
const int HIDDEN_MARKER_SIZE = 6;

/** The widget has two different notions of a "field", and these arrays
    translate between the two.  The widget is divided horizontally into
    display fields, which map to the data fields they display, but data
    fields also include items which are not displayed in horizontal fields
    (full-width comments, and (signal)headers). */
const int PDToHField[N_PAT_PD_FIELDS+2] =
  {
    HF_INDEX,   ///< index
    HF_LABEL,   ///< label
    HF_NONE,    ///< none for undisplayed header reference
    HF_WFREF,   ///< wfref
    HF_MICRO,   ///< uinst
    HF_DSP,     ///< dspref
    HF_SYNC,    ///< syncref
    HF_COMMENT, ///< vector comment
    HF_NONE,    ///< undisplayed comment before
    HF_NONE,    ///< undisplayed comment after
    HF_VECTOR,  ///< vector area
    HF_ALL,     ///< all fields
    HF_NONE     ///< undisplayed no fields
  };

const int HToPDField[N_PAT_HORIZ_FIELDS+2] =
  {
    PDFV_INDEX,
    PDFV_LABEL,
    PDFV_VECTOR,
    PDFV_WFREF,
    PDFV_MICRO,
    PDFV_DSP,
    PDFV_SYNC,
    PDFV_COMMENT,
    PDFV_ALL_FIELDS,
    PDFV_NO_FIELD
  };

enum drawingStyles
  {
    PLAIN_STYLE,
    OVERSTRIKE_CURSOR_STYLE,
    SELECTION_STYLE,
    INDEX_STYLE,
    FAIL_STYLE,
    FAIL_SELECTION_STYLE,
    FAIL_INDEX_STYLE,
    TRACKER_INDEX_STYLE
  };

static Pixel StylesBGs[8];
static XFontStruct *StylesFonts[8];

// local function definitions
static void drawVector(PatDispWidget w, int vectorNum, int prev_shid,
        int shid, int next_shid, int yOffset, int lineOffset, int rectX,
        int rectY, int rectWidth, int rectHeight, int fromChar, int toChar,
        int inField, int bottomY);
static void drawVectorField(PatDispWidget w, int vectorNum, int shid, int field,
	int yOffset, int lineOffset, int topMargin, int bottomY, int rectX,
	int rectY, int rectWidth, int rectHeight, int fromChar, int toChar);
static void drawStringInVectorField(PatDispWidget w, char *string,
	int vectorNum, int field, int yOffset, int topMargin, int bottomMargin,
	int minX, int maxX, int fromPos, int toPos, int lineStartPos,
	int lineEndPos, HeaderData *hdr, int scanPin=-1);
static void drawStyledString(PatDispWidget w, int vector, int field,
    	char *string, int fromPos, int toPos, int x, int y, HeaderData *hdr,
        int scanPin=-1, void *wfTable=NULL); //EVO_WFTable *wfTable
static void drawStyledFill(PatDispWidget w, int vector, int field, char *string,
	int lineEndPos, int fromPos, int x, int y, int fillTo, HeaderData *hdr);
static int styleOfPos(PatDispWidget w, HeaderData *hdr, int vector, int field,
	int pos, int underCursor=False, int hasScanTracker=False);
static Pixel colorOfPos(PatDispWidget w, char aliasChar, HeaderData *hdr,
        int vector, int field, int pos, void *wfTable, int scanPin=-1); // EVO_WFTable *wfTable
static void drawInlineHeader(PatDispWidget w, int vectorNum, int yOffset,
	int lineOffset, int rectX, int rectY, int rectWidth, int rectHeight,
	int fromChar, int toChar);
static void drawHeader(PatDispWidget w, HeaderHandle headerID, int yOffset,
	int lineOffset, int rectX, int rectY, int rectWidth, int rectHeight,
	int fromChar, int toChar, int forceHeight, int drawTitles);
static int vectorFieldsHeight(PatDispWidget w, int vector, int lineOffset,
	int asTopField, int prev_shid = -1, int shid =-1, int next_shid = -1);
static int preCommentHeight(PatDispWidget w, int vectorNum, int lineOffset,
	int asTopField);
static int commentHeight(PatDispWidget w, int vectorNum, int lineOffset,
	int asTopField);
static int inlineHeaderHeight(PatDispWidget w, int vectorNum, int lineOffset,
	int asTopField);
static void drawComment(PatDispWidget w, int vector, int field,
	int yOffset, int lineOffset, int rectX, int rectY, int rectWidth,
	int rectHeight, int fromChar, int toChar);
static void drawCommentLine(PatDispWidget w, int vector, int field,
	char *string, int yOffset, int minX, int maxX, int lineStart,
	int lineEnd, int fromChar, int toChar);
static void drawCursor(PatDispWidget w, int x, int y, int leftClip, int topClip,
	int rightClip, int bottomClip);
static int vectorHeight(PatDispWidget w, int vector, int lineOffset,
	int asTopVector);
static int pixelHeightBetween(PatDispWidget w, int fromVector, int fromLine,
	int toVector, int toLine, int fromAsTopField, int toAsTopField);
static void setUpGC(PatDispWidget w, Pixel foreground, int clipX, int clipY,
	int clipWidth, int clipHeight);
static void setClip(PatDispWidget w, int clipX, int clipY, int clipWidth,
	int clipHeight);
static int forwardNLines(const char *string, int fromPos, int nLines,
	int toCol);
static int countLinesUntil(const char *string, int endPos);
static inline int overstrike(PatDispWidget w, int field);
static int startOfLine(const char *string, int pos);
void UpdateStatus (const char* string ); //86643 5/12/2004 VG
void AlertStatus (const char* string ); //86643 5/12/2004 VG



/** PDInitStyles()
    Set up Colors and fonts for text drawing styles
    @param w is the pattern widget
*/
void PDInitStyles(PatDispWidget w)
{
  TR_DEBUG1(PATTERN_TOOL, BIT_16, 0, "PDInitStyles(%X) ", w);
    StylesBGs[PLAIN_STYLE] = w->core.background_pixel;
    StylesBGs[OVERSTRIKE_CURSOR_STYLE] = w->patDisp.cursorFGPixel;
    StylesBGs[SELECTION_STYLE] = w->patDisp.selectBGPixel;
    StylesBGs[INDEX_STYLE] = w->patDisp.headerBGPixel;
    StylesBGs[FAIL_STYLE] = w->core.background_pixel;
    StylesBGs[FAIL_SELECTION_STYLE] = w->patDisp.selectBGPixel;
    StylesBGs[FAIL_INDEX_STYLE] = w->patDisp.headerBGPixel;
    StylesBGs[TRACKER_INDEX_STYLE] = w->patDisp.headerBGPixel;
    StylesFonts[PLAIN_STYLE] = w->patDisp.fontStruct;
    StylesFonts[OVERSTRIKE_CURSOR_STYLE] = w->patDisp.fontStruct;
    StylesFonts[SELECTION_STYLE] = w->patDisp.fontStruct;
    StylesFonts[INDEX_STYLE] = w->patDisp.fontStruct;
    StylesFonts[FAIL_STYLE] = w->patDisp.boldFontStruct;
    StylesFonts[FAIL_SELECTION_STYLE] = w->patDisp.boldFontStruct;
    StylesFonts[FAIL_INDEX_STYLE] = w->patDisp.boldFontStruct;
    StylesFonts[TRACKER_INDEX_STYLE] = w->patDisp.boldFontStruct;
}

/** PDDrawScrolledData() Redraw data scrolled vertically by nLines.
    Uses XCopyArea rather than redrawing whole display if possible
    @param w is the pattern widget
    @param oldTopVector previous top vector number
    @param oldTopLine previous top line number
*/
void PDDrawScrolledData(PatDispWidget w, int oldTopVector, int oldTopLine)
{
     // Is any part of the display recoverable?  For that to be true, the
    // window must be totally unobscured for XCopyArea to work, and there
    // must be data worth copying (first do a rough count of vectors to
    // decide whether it's worth counting lines and pixels).

    int ascent = 0, descent = 0;
    int min_width = 0, max_width = 0, fontHeight = 0;
    GetTextExtents( w->patDisp.fontStruct, &ascent, &descent,
                   &min_width, &max_width, &fontHeight);

    int topVector = w->patDisp.topVector;

    if (w->patDisp.visibility != VisibilityUnobscured
    	|| ((w->core.height - w->patDisp.topHeaderHeight) / fontHeight) / 2 < abs(oldTopVector - topVector))
      {
	TR_DEBUG3(PATTERN_TOOL, BIT_16, 0, "PDDrawScrolledData (%X,%d,%d) failed1, just redraw",
		  w, oldTopVector, oldTopLine);
	PDDrawData(w); // failed these tests, just redraw BIT_16
    	return;
      }

    // Find the number of pixels by which to offset the current display
    int topLine = w->patDisp.topVectorLine;
    int yOffset = 0;

    TR_DEBUG4(PATTERN_TOOL, BIT_16, 0, "PDDrawScrolledData (%X,%d,%d) topLine=%d",
	      w, oldTopVector, oldTopLine, topLine );

    if ( oldTopVector < topVector
	 || oldTopVector == topVector && oldTopLine <= topLine)
      {
	yOffset = - pixelHeightBetween(w, oldTopVector, oldTopLine,
				       topVector, topLine, True, False) -
	  pixelHeightBetween(w, topVector, topLine, topVector, topLine, False, True);
      }
    else
      {
	yOffset = pixelHeightBetween(w, topVector, topLine,
				     oldTopVector, oldTopLine, True, False) +
	  pixelHeightBetween(w, oldTopVector, oldTopLine, oldTopVector,
			     oldTopLine, False, True);
      }

    TR_DEBUG4(PATTERN_TOOL, BIT_16, 0, "PDDrawScrolledData (%X,%d,%d) salvaging, yOffset=%d",
	      w, oldTopVector, oldTopLine, yOffset);

    if (abs(yOffset) >= w->core.height - w->patDisp.topHeaderHeight)
      {
	TR_DEBUG3(PATTERN_TOOL, BIT_16, 0, "PDDrawScrolledData (%X,%d,%d) failed2, just redraw",
		  w, oldTopVector, oldTopLine);
	PDDrawData(w); // failed these tests, just redraw
    	return;
      }

    // If the window is not obscured, paint most of the window using XCopyArea
    // from existing displayed graphics, by moving to the proper location
    int srcY = w->patDisp.topHeaderHeight + (yOffset >= 0 ? 0 : -yOffset);
    int dstY = w->patDisp.topHeaderHeight + (yOffset >= 0 ? yOffset : 0);
    int height = w->core.height - w->patDisp.topHeaderHeight - abs(yOffset);
    setClip(w, 0, 0, w->core.width, w->core.height);
    XCopyArea(XtDisplay((Widget)w), XtWindow((Widget)w), XtWindow((Widget)w),
	      w->patDisp.gc, 0, srcY, w->core.width, height, 0, dstY);

   TR_DEBUG6(PATTERN_TOOL, BIT_16, 0, "PDDrawScrolledData() copy region = %d,%d(%d) %dx%d,  yOffset=%d",
	     0, srcY, dstY, w->core.width, height,    yOffset );


#if 0
    /// HELP TESTCODE
    /// draw a box for the afflicted area, set the color, draw a rect
    Display *display = XtDisplay((Widget)w);
    Window window = XtWindow((Widget)w);
    GC gc = w->patDisp.gc;
    XSetForeground(display, gc, w->patDisp.failColor );
    XSetFunction(display, gc, GXandReverse );
    XFillRectangle(display, window, gc, 0, dstY, w->core.width, height );
    XSetFunction(display, gc, GXcopy );
    /// HELP TESTCODE
#endif

      // the code above that calculates the copyarea is not correct, and as
      // far as I can tell, has not been for awhile.
      // if you(I) dont do a full redraw, the screen gets jumbled because of
      // bad yOffset values. pixelHeightBetween(and/or vectorHeight) is suspect.
      // As displayed by the testcode above.
      PDDrawData(w); //149542 just redarw.
      return;

    // redraw the un-recoverable parts
    if (yOffset > 0)
      {
	PDDrawData(w, 0, w->patDisp.topHeaderHeight, w->core.width,
		   yOffset + w->patDisp.marginHeight);
	TR_DEBUG7(PATTERN_TOOL, BIT_16, 0, "PDDrawScrolledData (%X,%d,%d) drawdat %d,%d,%d,%d",
		  w, oldTopVector, oldTopLine,
		  0, w->patDisp.topHeaderHeight, w->core.width,
		  yOffset + w->patDisp.marginHeight );
      }
    else if (yOffset < 0)
      {
  	PDDrawData(w, 0, w->core.height + yOffset, w->core.width, -yOffset);

	TR_DEBUG7(PATTERN_TOOL, BIT_16, 0, "PDDrawScrolledData (%X,%d,%d) drawcore %d,%d,%d,%d",
		  w, oldTopVector, oldTopLine,
		  0, w->core.height + yOffset, w->core.width, -yOffset  );
      }

}


/** PDDrawData() Draws pattern data while applying several different
    types of limits:
    Geometric: rectX, rectY, rectWidth, rectHeight
    Vector: fromVector, toVector

    Character within field: inField, fromChar, toChar

    limits are NOT inclusive of the last pixel, vector, or character.
    inField is a data field, not a horizontal field, and should always
    be passed as PDFV_ALL_FIELDS to draw all fields.
 */
void PDDrawData(PatDispWidget w,  // pattern editor widget
		int rectX,        // Geometric x limit
		int rectY,        // Geometric y limit
		int rectWidth,    // Geometric w limit
		int rectHeight,   // Geometric h limit
		int fromVector,   // vector number min limit
		int toVector,     // vector number max limit
		int inField,      // Character within field
		int fromChar,     // char number min limit
		int toChar)       // char number max limit
{
  TR_DEBUG10(PATTERN_TOOL, BIT_16, 0, "PDDrawData (%X, rect %d,%d,%d,%d, vec %d,%d, field %d,%d,%d) ",
	    w, rectX, rectY, rectWidth,
	    rectHeight, fromVector, toVector,
	     inField,fromChar, toChar );
    // Don't draw if widget isn't realized
    if (XtWindow(w) == 0)
    	return;

    if ( w->patDisp.data->GetVirtualDraw() == 0 ) return;  // 152653 fix crashes from redraws when objects arent complete

    //
    // Loop over vectors starting from top.  Begin incrementing y when
    // all the lines of topVector lines are satisfied.  Begin drawing when
    // y + the height of the object is within the clipping range (rectY to
    // rectY + rectHeight), and within the requested vector range (fromVector
    // to toVector).
    //
    int yy = w->patDisp.topHeaderHeight;
    int lineOffset = w->patDisp.topVectorLine;
    int vv = w->patDisp.topVector;
    TR_DEBUG12(PATTERN_TOOL, BIT_18, 0,
	       "PDDrawData() drawing: Rect %d,%d, %dx%d, fromV %d, toV %d, "
	       "inField %d, fromChar %d, toChar %d, yy=%d, lo=%d, topvec=%d",
	       rectX, rectY, rectWidth, rectHeight,
	       fromVector, toVector,
	       inField, fromChar, toChar, yy, lineOffset,vv  );

    // InitPatternDecompile for performance speedup.
    // Need to get cursorHeader now for use later while in PatternDecompile mode.

    TR_DEBUG3(PATTERN_TOOL, BIT_16, 0,
	      "PDDrawData() topVector=%d, numvec=%d, cursorvec=%d",
	      vv, w->patDisp.data->NVectors(), w->patDisp.cursorVector );

    if (w->patDisp.data->NVectors() > 0)
      {
	w->patDisp.cursorHeader = w->patDisp.data->GetSignalHeaderID(w->patDisp.cursorVector);
	if ( w->patDisp.cursorHeader < 0 )
	  {
 	    TR_DEBUG3(PATTERN_TOOL, BIT_28, 0,
		      "PDDrawData() drawing0 vector[%d],cursorVector(%d) shid (%d) vector not mapped",
		      vv, w->patDisp.cursorVector, w->patDisp.cursorHeader );
	    return;  // VG UDig
	  }

	// enable caching of the pattern decompile data only if the whole buffer
	// is being decompiled. ToVector will be set to INT_MAX in that case.
	// legacy code went here ...

	int prev_shid = -1;
	if (vv > 0)
	  {
	    prev_shid = (int) w->patDisp.data->GetSignalHeaderID(vv-1); // LTXun23274
	    if ( prev_shid < 0 )  // the tool hasnt mapped these vectors yet, bounce out and let it catch up
	      {
		TR_DEBUG2(PATTERN_TOOL, BIT_28, 0,
			  "PDDrawData() drawing1 vector[%d], prev_shid(%d)  vector not mapped",
			  vv, prev_shid  );
		return;
	      }
	  }
	int shid = -1;
	int next_shid = (int)w->patDisp.data->GetSignalHeaderID(vv);

	if ( next_shid < 0 )
	  {   // the tool hasnt mapped these vectors yet, bounce out and let it catch up
	    TR_DEBUG4(PATTERN_TOOL, BIT_28, 0,
		      "PDDrawData() drawing2 vector[%d], sh=%d/%d/%d vector not mapped",
		      vv, prev_shid, shid, next_shid );
 	    return;
	  }

	for (vv=w->patDisp.topVector; vv < toVector && vv<w->patDisp.data->NVectors(); vv++)
	  {
	    TR_DEBUG3(PATTERN_TOOL, BIT_28, 0, "PDDrawData() PROCESS DRAWING VECTOR[%d] ending at [%d | %d]",
		      vv, toVector, w->patDisp.data->NVectors());

 	    prev_shid = shid;
	    shid = next_shid;
	    if (vv+1 < w->patDisp.data->NVectors())
	      {
		next_shid = (int)w->patDisp.data->GetSignalHeaderID(vv+1);

         	if ( next_shid < 0 )  // the tool hasnt mapped these vectors yet, bounce out and let it catch up
	        {
	              TR_DEBUG4(PATTERN_TOOL, BIT_28, 0,
		      "PDDrawData() drawing3 vector[%d], sh=%d/%d/%d vector not mapped",
		      vv, prev_shid, shid, next_shid );
 	             return;
	         }
	      }

	      TR_DEBUG4(PATTERN_TOOL, BIT_16, 0,
			"PDDrawData() drawing vector[%d], sh=%d/%d/%d ",
			vv, prev_shid,shid,next_shid );

	    // Draw pre-vector comment if one exists
	    int lines = w->patDisp.data->NPreCommentLinesInVector(vv);
	    int height = 0;
	    if (lineOffset >= lines)
	      lineOffset -= lines;
	    else {
 	      height = preCommentHeight(w, vv, lineOffset, True);
	      TR_DEBUG3(PATTERN_TOOL, BIT_18, 0,
			"PDDrawData() drawing vector[%d], %d precomments height=%d ",
			vv, lines,  height );

	      if (height != 0 && yy + height >= rectY && vv >= fromVector &&
		  (inField == PDFV_ALL_FIELDS || inField == PDFV_COMMENT_BEFORE))
		drawComment(w, vv, PDFV_COMMENT_BEFORE, yy, lineOffset, rectX,
			    rectY, rectWidth, rectHeight, fromChar, toChar);

	      yy += height;
	      lineOffset = 0;
	    }
	    // TR_DEBUG3(PATTERN_TOOL, BIT_30, 0, "PDDrawData()4 yy=%d, livv=%d", yy,vv );

 	    // Draw inline header if headers change in data
	    lines = w->patDisp.data->NHeaderLinesInVector(vv, w->patDisp.inlineHeaders, prev_shid, shid);
	    if (lineOffset >= lines)
	      lineOffset -= lines;
	    else
	      {
		height = inlineHeaderHeight(w, vv, lineOffset, True);
		if (height != 0 && yy + height >= rectY && vv >= fromVector &&
		    (inField == PDFV_ALL_FIELDS || inField == PDFV_HEADER))
		  drawInlineHeader(w, vv, yy, lineOffset, rectX, rectY, rectWidth,
				   rectHeight, inField == PDFV_HEADER ? fromChar : 0,
				   inField == PDFV_HEADER ? toChar : INT_MAX);
		yy += height;
		lineOffset = 0;

		yy++; //VG UDIG add a pixel so the next vector does not overwrite the bottom line
	      }

	    TR_DEBUG4(PATTERN_TOOL, BIT_18, 0, "PDDrawData() drawing vector[%d], shid %d, previd %d, nextid %d",
		      vv, shid, prev_shid, next_shid );

	    // Draw vector fields
	    lines = w->patDisp.data->NVectorLinesInVector(vv, w->patDisp.scanWrapMargin, NULL, NULL, shid);
	    if (lineOffset >= lines)
	      lineOffset -= lines;
	    else
	      {
		height = vectorFieldsHeight(w, vv, lineOffset, yy == w->patDisp.topHeaderHeight,
					    prev_shid, shid, next_shid);
		if (height != 0
		    && yy + height >= rectY
		    && vv >= fromVector
		    && (inField != PDFV_HEADER && inField != PDFV_COMMENT_BEFORE && inField != PDFV_COMMENT_AFTER))
		  drawVector(w, vv, prev_shid, shid, next_shid, yy, lineOffset,
			     rectX, rectY, rectWidth, rectHeight,
			     fromChar, toChar, PDToHField[inField], yy + height);
		yy += height;
		lineOffset = 0;
	      }

	    // Draw comment after
	    lines = w->patDisp.data->NPostCommentLinesInVector(vv);
	    if (lineOffset >= lines)
	      lineOffset -= lines;
	    else {
	      height = commentHeight(w, vv, lineOffset, True);
	      if (height != 0 && yy + height >= rectY && vv >= fromVector&&
		  (inField == PDFV_ALL_FIELDS || inField == PDFV_COMMENT_AFTER))
		drawComment(w, vv, PDFV_COMMENT_AFTER, yy, lineOffset, rectX,
			    rectY, rectWidth, rectHeight, fromChar, toChar);
	      yy += height;
	      lineOffset = 0;
	    }
	    // Drawing is complete when requested y exceeds max allowed
	    if (yy >= rectY + rectHeight || yy >= w->core.height)
	      break;
	  }

	// disable caching of the pattern decompile data only if the whole buffer
	// is being decompiled. ToVector will be set to INT_MAX in that case.
	// removed legacy code

	w->patDisp.cursorHeader = -1;
      }

    // If there's still blank area left at the bottom of the widget, clear it.
    if ( vv < toVector && yy < rectY + rectHeight && yy < w->core.height)
      {
	XClearArea(XtDisplay((Widget)w), XtWindow((Widget)w), Max(0, rectX),
		   yy, Min(rectX+rectWidth, w->core.width),
		   Min(w->core.height, rectY + rectHeight), False);

	TR_DEBUG6(PATTERN_TOOL, BIT_18, 0, "PDDrawData() clearing %X,%X, %d,%d %dx%d",
		  XtDisplay((Widget)w),
		  XtWindow((Widget)w),
		  Max(0, rectX),
		  yy,
		  Min(rectX+rectWidth, w->core.width),
		  Min(w->core.height, rectY + rectHeight) );
      }

    // This call is necessary after drawing vector data, before returning
    // control to the user
    w->patDisp.data->VectorOperationsComplete();
}


/** preCommentHeight() Calculates the height in pixels needed to
    draw the pre-vector comments on vector "vectorNum". */
static int preCommentHeight(PatDispWidget w, int vectorNum, int lineOffset,
	int asTopField)
{
  TR_DEBUG4(PATTERN_TOOL, BIT_16, 0, "preCommentHeight(%X,%d,%d,%d) ",
	    w, vectorNum, lineOffset, asTopField );

    int nLines = w->patDisp.data->NPreCommentLinesInVector(vectorNum) - lineOffset;
    if (nLines <= 0)
	return 0;
    int ascent = 0, descent = 0;
    int min_width = 0, max_width = 0, theight = 0;
    GetTextExtents( w->patDisp.fontStruct, &ascent, &descent,
                    &min_width, &max_width, &theight);

    return nLines * (theight) + w->patDisp.marginHeight + 1 +
	    (asTopField || lineOffset == 0 ? w->patDisp.marginHeight : 0);
}


/** commentHeight() Calculates the height in pixels needed to draw
    the post-vector comments on vector "vectorNum". */
static int commentHeight(PatDispWidget w, int vectorNum, int lineOffset,
			 int asTopField)
{
  TR_DEBUG4(PATTERN_TOOL, BIT_16, 0, "commentHeight (%X,%d,%d,%d) ",
	    w, vectorNum, lineOffset, asTopField );
    int nLines = w->patDisp.data->NPostCommentLinesInVector(vectorNum) -
	    lineOffset;
    if (nLines <= 0)
	return 0;

    int ascent = 0, descent = 0;
    int min_width = 0, max_width = 0, theight = 0;
    GetTextExtents( w->patDisp.fontStruct, &ascent, &descent,
                    &min_width, &max_width, &theight);

    return nLines * (theight) + w->patDisp.marginHeight + 1 +
	    (asTopField || lineOffset == 0 ? w->patDisp.marginHeight : 0);
}


/* drawComment() Draws a full width comment at yOffset */
static void drawComment(PatDispWidget w, int vector, int field,
	int yOffset, int lineOffset, int rectX, int rectY, int rectWidth,
	int rectHeight, int fromChar, int toChar)
{
  TR_DEBUG11(PATTERN_TOOL, BIT_16, 0, "drawComment (%X,%d,%d,%d, %d,%d,%d,%d, %d,%d,%d) ",
	     w, vector, field,
	     yOffset, lineOffset, rectX, rectY, rectWidth,
	     rectHeight, fromChar, toChar );

     // Clear blank space of top margin
    Display *display = XtDisplay((Widget)w);
    Window window = XtWindow((Widget)w);
    int marginHeight = w->patDisp.marginHeight;
    setUpGC(w, w->primitive.foreground, rectX, rectY, rectWidth, rectHeight);
    int y = yOffset;
    XClearArea(display, window, 0, y, w->core.width, marginHeight, False);
    y += marginHeight;
    if (y > rectY + rectHeight)
	return;

    // Get the string to draw
    char *string = w->patDisp.data->GetFieldString(vector, field);

    TR_DEBUG3(PATTERN_TOOL, BIT_16, 0, "drawComment() vec=%d, field=%d `%s`",
	      vector, field, string?string:"(NULL)" );

    // Draw comment lines one by one
    int ascent = 0, descent = 0;
    int min_width = 0, max_width = 0, charHeight = 0;
    GetTextExtents( w->patDisp.fontStruct, &ascent, &descent,
                    &min_width, &max_width, &charHeight );

    char *lineStart = string;
    char *lineEnd = string;
    while (True) {
	char endChar = *lineEnd;
	if (endChar == '\n' || endChar == '\0') {
	    if (lineOffset-- <= 0) {
		drawCommentLine(w, vector, field, string, y, rectX,
			rectX + rectWidth, lineStart - string,
			lineEnd - string, fromChar, toChar);
		y += charHeight;
	    }
	    lineStart = lineEnd+1;
	    if (endChar == '\0' || *lineStart == '\0' || y > rectY + rectHeight)
		break;
	}
	lineEnd++;
    }
    delete [] string;

    // If just drawing at character level, don't draw separators
    if (fromChar != 0 || toChar != INT_MAX)
	return;

    // Clear blank space of left and bottom margins and draw bottom line
    setUpGC(w, w->primitive.foreground, rectX, rectY, rectWidth, rectHeight);
    if (y <= rectY + rectHeight)
    	XClearArea(display, window, 0, y, w->core.width,
		Min(y + marginHeight, rectY + rectHeight) - y, False);
    y += marginHeight;
    XDrawLine(display, window, w->patDisp.gc, 0, y, w->core.width, y);
}


/** drawCommentLine() Draws one line of a full-width comment from
    "string" beginning at "lineStart" and ending at "lineEnd" */
static void drawCommentLine(PatDispWidget w, int vector, int field,
	char *string, int yOffset, int minX, int maxX, int lineStart,
	int lineEnd, int fromChar, int toChar)
{
  TR_DEBUG11(PATTERN_TOOL, BIT_16, 0,
	     "drawCommentLine (%X,%d,%d, `%s`, %d,%d,%d,%d, %d,%d,%d)",
	     w, vector, field,
	     string?string:"NULL",
	     yOffset, minX, maxX, lineStart,
	     lineEnd, fromChar, toChar );

    int ascent = 0, descent = 0;
    int char_min_Width = 0, char_max_Width = 0, charHeight = 0;
    GetTextExtents( w->patDisp.fontStruct, &ascent, &descent,
                    &char_min_Width, &char_max_Width, &charHeight);

    int marginWidth = w->patDisp.marginWidth;
    int length = lineEnd - lineStart;
    if (fromChar > lineEnd || toChar <= lineStart)
	return;
    int startDraw = Max(lineStart, fromChar);
    int endDraw = Min(toChar, lineEnd);
    int leftClip = Max(marginWidth, minX);
    int rightClip = Min(w->core.width - marginWidth, maxX);
    setUpGC(w, w->primitive.foreground, leftClip, yOffset, rightClip-leftClip,
    	    charHeight);
    int x = marginWidth + (startDraw - lineStart) * char_min_Width;
    int y = yOffset + ascent;
    drawStyledString(w, vector, field, string, startDraw, endDraw, x, y, NULL);

    // fill in undrawn area after string to edge of widget
    int textEnd = x + char_max_Width * (endDraw-startDraw);
    int fillTo = Min(w->core.width, maxX);
    if (textEnd < fillTo && toChar >= lineEnd) {
	drawStyledFill(w, vector, field, string, lineEnd, endDraw, textEnd,
		yOffset, fillTo, NULL);
	XClearArea(XtDisplay((Widget)w), XtWindow((Widget)w),
		w->core.width-marginWidth, yOffset, fillTo, charHeight, False);
    }

    // clear left margin if range includes it
    if (fromChar-lineStart <= 0)
	XClearArea(XtDisplay((Widget)w), XtWindow((Widget)w), 0, yOffset,
		w->patDisp.marginWidth, charHeight, False);

    // draw the cursor if it appears in this line
    if (w->patDisp.cursorOn && w->patDisp.cursorVector == vector &&
	    w->patDisp.cursorField == field && !w->patDisp.overstrike &&
	    w->patDisp.cursorPos >= startDraw &&
	    w->patDisp.cursorPos <= endDraw)
	drawCursor(w, marginWidth + (w->patDisp.cursorPos-lineStart) *
		char_min_Width, yOffset, Max(0, minX), yOffset,
		Min(w->core.width, maxX), yOffset+charHeight);
}


/** vectorFieldsHeight() Returns height in drawn pixels of the
    horizontal fields part of a vector, taking in to account
    possible separator margins */
static int vectorFieldsHeight(PatDispWidget w, int vector, int lineOffset,
	int asTopField, int prev_shid, int shid, int next_shid)
{
  TR_DEBUG7(PATTERN_TOOL, BIT_16, 0, "vectorFieldsHeight (%X,%d,%d,  %d,%d,%d,%d ) ",
	    w, vector, lineOffset,
	    asTopField, prev_shid, shid, next_shid );
    // Serial-scan "vectors" may be more than one line high, and are always
    // drawn with a separator
    int ascent = 0, descent = 0;
    int char_min_Width = 0, char_max_Width = 0, charHeight = 0;
    GetTextExtents( w->patDisp.fontStruct, &ascent, &descent,
                    &char_min_Width, &char_max_Width, &charHeight);

    int lineHeight = charHeight;
    if (w->patDisp.data->IsScanVector(vector, shid)) {
	int nSignals = 0, chainLengths[MAX_SCAN_PINS];
	int nLines = w->patDisp.data->NVectorLinesInVector(vector,
		w->patDisp.scanWrapMargin, &nSignals, chainLengths);

  TR_DEBUG10(PATTERN_TOOL, BIT_19, 0, "vectorFieldsHeight (%X,%d,%d, %d, %d,[%d],%d ) SCAN  swm=%d,sig=%d,cl=%d ",
	    w, vector, lineOffset, asTopField, prev_shid, shid, next_shid, w->patDisp.scanWrapMargin, nSignals, chainLengths );

	int nPinSeparators = 0;
	int line = 0;
	for (int s=0; s<nSignals && s<MAX_SCAN_PINS; s++) {
	    line += Max(1, (chainLengths[s]-1) / w->patDisp.scanWrapMargin + 1);
	    if (lineOffset < line) {
		nPinSeparators = nSignals - s - 1;
		break;
	    }
	}
	return (nLines - lineOffset) * lineHeight +
		(2 + nPinSeparators) * w->patDisp.marginHeight + 1;
    }

    // Start with line height
    int height = lineHeight * (1 - lineOffset);

    // Add in possible margin before vector
    if (asTopField || vector == 0 ||
	    w->patDisp.data->VectorHasPreComment(vector) ||
	    w->patDisp.data->VectorHasPostComment(vector-1) ||
	    w->patDisp.data->VectorChangesHeader(vector, prev_shid, shid))
	height += w->patDisp.marginHeight;

    // Add in possible margin after vector
    if (vector >= w->patDisp.data->NVectors()-1 ||
	    w->patDisp.data->VectorHasPostComment(vector) ||
	    w->patDisp.data->VectorHasPreComment(vector+1) ||
	    w->patDisp.data->VectorChangesHeader(vector+1, shid, next_shid))
	height += w->patDisp.marginHeight + 1;

    return height;
}


/** drawVector() Draws all the horizontal fields of a vector, subject
    to geometric and character constraints.  Normally, vectors are a
    single line, but serial scan data may extend across multiple lines. */
static void drawVector(PatDispWidget w, int vectorNum,
		       int prev_shid, int shid, int next_shid,
		       int yOffset, int lineOffset,
		       int rectX, int rectY, int rectWidth, int rectHeight,
		       int fromChar, int toChar, int inField, int bottomY)
{
  TR_DEBUG6(PATTERN_TOOL, BIT_17, 0, "drawVector (%X,%d, shids %d < %d < %d ... %s ) ",
	    w, vectorNum, prev_shid, shid, next_shid, (inField == HF_ALL)? "All": "some" );

     // Figure out whether to draw top and bottom margins around vector
//    fprintf(stderr, "drawing vector %d\n", vectorNum);
    PatternData *patData = w->patDisp.data;
    int vpg = patData->NVectorsPerGroup(); //LTXun25850 2/25/03 VG
    int isScanVector = patData->IsScanVector(vectorNum, shid);
    int topMargin = isScanVector || vectorNum == 0 ||
	    yOffset == w->patDisp.topHeaderHeight ||
	    patData->VectorHasPreComment(vectorNum) ||
	    patData->VectorHasPostComment(vectorNum-1) ||
	    patData->VectorChangesHeader(vectorNum, prev_shid, shid) ?
	    w->patDisp.marginHeight : 0;
    int hasBottomLine = vectorNum >= patData->NVectors()-1 ||
	    patData->VectorHasPostComment(vectorNum) ||
	    patData->VectorChangesHeader(vectorNum+1, shid, next_shid) ||
	    patData->VectorHasPreComment(vectorNum+1) || isScanVector
            || ((vectorNum % vpg ) && (vectorNum % vpg == vpg-1)); // add multistate line LTXun25850 VG
    int bodyBottom = bottomY - (hasBottomLine ? 1 : 0);

    // draw the requested field(s) with margin padding as calculated above
    if (inField == HF_ALL)
	for (int i=0; i<N_PAT_HORIZ_FIELDS; i++)
	    drawVectorField(w, vectorNum, shid, i, yOffset, lineOffset, topMargin,
		    bodyBottom, rectX, rectY, rectWidth, rectHeight, 0,
		    INT_MAX);
    else if (inField != HF_NONE)
	drawVectorField(w, vectorNum, shid, inField, yOffset, lineOffset, topMargin,
		bodyBottom, rectX, rectY, rectWidth, rectHeight, fromChar,
	    	toChar);

    // Draw horizontal separator line under vector
    if (inField == HF_ALL && hasBottomLine) {
	setUpGC(w, w->primitive.foreground, 0, bodyBottom, w->core.width, 1);
	XDrawLine(XtDisplay((Widget)w), XtWindow((Widget)w), w->patDisp.gc, 0,
		bodyBottom, w->core.width, bodyBottom);
    }
}


/** drawVectorField() Draws one field out of a vector with both
   geometric and per-character limits on how much to draw.  Note
   that field is horizontal field, not data field */
static void drawVectorField(PatDispWidget w,  // widget
			    int vectorNum,    // actual vector number
			    int shid,         // signal header id
			    int field,        // which field (column)
			    int yOffset,
			    int lineOffset,
			    int topMargin,
			    int bottomY,
			    int rectX,
			    int rectY,
			    int rectWidth,
			    int rectHeight,
			    int fromChar,
			    int toChar)
{
  TR_DEBUG4(PATTERN_TOOL, BIT_16, 0, "drawVectorField (%X,%d, shid=%d, field=%d, ... )",
	    w, vectorNum, shid, field );
    if (PDHiddenField(w, field))
	return;

    // Decide whether to draw  the field, based on horizontal geometric limits
    int minX = rectX;
    int maxX = rectX + rectWidth;
    int minY = rectY;
    int maxY = rectY + rectHeight;
    int leftX = (field == 0 ? 0 : w->patDisp.fieldBoundaries[field-1]+1);
    int rightX = w->patDisp.fieldBoundaries[field];
    if (rightX < minX || leftX > maxX) // a tool has got to know its limitations
	return;

    // Get the text to draw
    char *string = NULL;
    if (field == HF_INDEX) {  // get (generate) index string
	string = new char[50];
	sprintf(string, "%d", vectorNum /*+w->patDisp.data->GetLoadAddress()*/);
    } else if (lineOffset > 0 && field != HF_VECTOR) {  // start a non-vector string
	string = new char[1];
	string[0] = '\0';
    } else
      string = w->patDisp.data->GetFieldString( vectorNum, HToPDField[field]); // get everything else

    if ( field == HF_COMMENT ) // udig strip off end newline character
      {
        int nn=0, len = strlen(string);
	for ( nn=0; nn<len; nn++ ) if ( string[nn] == '\n' ) string[nn] = '\0';
      }

    // Header data (hdr) is needed for drawing vector data and scan index fields
    HeaderData *hdr = NULL;
    int isScanData = FALSE;

    // moved outside of the if block below...
    HeaderHandle headerid (shid);
    if (headerid == NULL_HEADER_HANDLE ) // was if (headerid.Valid() == FALSE)
      headerid = w->patDisp.data->GetSignalHeaderID(vectorNum);
    hdr = w->patDisp.data->GetHeaderData(headerid);

    if (field == HF_VECTOR || field == HF_INDEX) // do something "special" for scan data
      {
// 	HeaderHandle headerid (shid);
//  	if (headerid == NULL_HEADER_HANDLE ) // was if (headerid.Valid() == FALSE)
// 	  headerid = w->patDisp.data->GetSignalHeaderID(vectorNum);
// 	hdr = w->patDisp.data->GetHeaderData(headerid);

	if (hdr) // VG -- we only need to check for the 2 fields.
	  isScanData = hdr->IsScanHeader();
       }

    // When drawing the vector-alias field, apply signal hiding and translate
    // character positions which take in to account the hidden data
    int fromVisChar = 0, toVisChar = 0;
    if (field == HF_VECTOR && !isScanData && hdr )
      {
	hdr->HideVectorChars(string);
	fromVisChar = hdr->DataColToVisCol(fromChar);
	toVisChar = hdr->DataColToVisCol(toChar);
      }
    else
      {
	fromVisChar = fromChar;
	toVisChar = toChar;
      }

    // Draw the field, or in the scan case, draw each line of the field
    // separately
    int ascent = 0, descent = 0;
    int char_min_Width = 0, char_max_Width = 0, charHeight = 0;
    GetTextExtents( w->patDisp.fontStruct, &ascent, &descent,
                    &char_min_Width, &char_max_Width, &charHeight );

    if (field == HF_VECTOR && hdr && isScanData )  /// draw scan vector strings =================
      {
	int y = yOffset;
	int lineStartPos = 0;
	int startsPin = TRUE;
	int signal = 0;
    	int pin = hdr->SignalToPin(signal);

	TR_DEBUG5(PATTERN_TOOL, BIT_16, 0,
		   "drawVectorField (%X,v=%d,s=%d) pin=%d, signal=%d ",
		   w, vectorNum, shid, pin, signal );

	for (int line=0; ; line++)
	  {
	    TR_DEBUG7(PATTERN_TOOL, BIT_16, 0,
		      "drawVectorField (%X,v=%d,s=%d) LINE[%d] pin=%d, signal=%d line %d, srtpos=%d",
		      w, vectorNum, shid, line, pin, signal, lineStartPos );

	    int lineEndPos = lineStartPos;
	    const char *c =&string[lineStartPos];
	    for ( ; *c != '\0'; c++)
	      {
		lineEndPos++;
		if (lineEndPos - lineStartPos >= w->patDisp.scanWrapMargin )
		  break;
		if (*c == ';')
		  break;
	      }

	    if (lineEndPos==lineStartPos && line!=0 || lineStartPos>=toChar)
	      break;

	    if (line >= lineOffset)
	      {
		int lineTopMargin = line==lineOffset ? topMargin :
		  (startsPin ? w->patDisp.marginHeight : 0);
		int lineBottomMargin = *c=='\0' || *c==';' && *(c+1)=='\0' ?
		  w->patDisp.marginHeight : 0;
		int height = lineTopMargin + charHeight + lineBottomMargin;
		if (lineEndPos >= fromChar && y + height > minY)
		  {

		    TR_DEBUG10(PATTERN_TOOL, BIT_16, 0,
		      "drawVectorField (%X,v=%d,s=%d) s=%d, swm=%d, %d..%d (%d) line[%d] = `%s` ",
			      w, vectorNum, shid,
			      //  fromVisChar, toVisChar, (toVisChar-fromVisChar), line, string );
			       signal, w->patDisp.scanWrapMargin,
			      lineStartPos, lineEndPos, (lineEndPos - lineStartPos), line, string );


		    drawStringInVectorField(w, string, vectorNum, field, y,
					    lineTopMargin, lineBottomMargin, minX, maxX,
					    fromVisChar, toVisChar, lineStartPos, lineEndPos,
					    hdr, pin);
		  }
		y += height;
		if (*c == '\0')
		  break;
		if (y >= w->core.height || y >= maxY)
		  break;
	      }
	    startsPin = *c == ';';
	    if (startsPin)
	      {
		signal++;
		if (signal < hdr->NSignalsInHeader())
		  pin = hdr->SignalToPin(signal);

		TR_DEBUG5(PATTERN_TOOL, BIT_16, 0,
			  "drawVectorField (%X,v=%d,s=%d) got startsPin, pin=%d, signal=%d ",
			  w, vectorNum, shid, pin, signal );
	      }
	    lineStartPos = lineEndPos;
	  }
      }
    else if (field == HF_INDEX && isScanData)  ///  draw scan index strings ================
      {
	int nSignals = 0, chainLengths[MAX_SCAN_PINS];
	w->patDisp.data->ParseScanData(vectorNum, &nSignals, chainLengths);


	int nn=0;
	for (nn=0; nn<nSignals; nn++)
	  {
	    TR_DEBUG2(PATTERN_TOOL, BIT_16, 0,
		      "drawVectorField() ParseScanData()  chainLengths[%d]=%d",
		      nn, chainLengths[nn] );
	  }


	int y = yOffset;
	int signal = 0;
	int posInSignal = 0;
	int nChars = 0;
	for (int line=0; ; line++)
	  {
	    TR_DEBUG9(PATTERN_TOOL, BIT_16, 0,
		      "drawVectorField (%X,v=%d,s=%d,f=%d) INDEX line[%d] = %d.%d chainLengths[%d]=%d",
		      w, vectorNum, shid, field,
		      line, vectorNum, posInSignal+1,
		      signal, chainLengths[signal] );

	    sprintf(string, "%d.%d", vectorNum, posInSignal+1);
	    int lineLen = Min(w->patDisp.scanWrapMargin,
			      chainLengths[signal] - posInSignal);
	    if (line >= lineOffset)
	      {
		int lineTopMargin = line==lineOffset ? topMargin :
		  (posInSignal == 0 ? w->patDisp.marginHeight : 0);
		int isLastLine = signal == nSignals-1 &&
		  posInSignal + lineLen >= chainLengths[signal];
		int lineBottomMargin = isLastLine ? w->patDisp.marginHeight : 0;
		int height = lineTopMargin + charHeight + lineBottomMargin;
		if (y + height > minY)
		  {
		    drawStringInVectorField(w, string, vectorNum, field, y,
					    lineTopMargin, lineBottomMargin, minX, maxX,
					    fromVisChar, toVisChar, 0, strlen(EV_NS(string)),// 81770 01-20-2004 MEM
					    hdr, w->patDisp.cursorPos >= nChars+posInSignal &&
					    w->patDisp.cursorPos < nChars+posInSignal+lineLen);
		  }
		y += height;
		if (y >= w->core.height || y >= maxY)
		  break;
	      }
	    posInSignal += lineLen;
	    if (posInSignal >= chainLengths[signal])
	      {
		nChars += chainLengths[signal];
		signal++;
		if (signal >= nSignals)
		  break;
		posInSignal = 0;
	      }
	  }
      } else // defer to downstream
	drawStringInVectorField(w, string, vectorNum, field, yOffset, topMargin,
		bottomY - yOffset - charHeight - topMargin, minX, maxX,
		fromVisChar, toVisChar, 0, strlen(EV_NS(string)), hdr);// 81770 01-20-2004 MEM
    delete [] string;
}

/** drawStringInVectorField() Draws a single line of string, surrounding
    fill, and right-side field separator for a field at yOffset, spanning
    the horizontal position implied by the fieldBoundaries array, with
    horizontal geometric (minX, maxX), and per-character (fromPos, toPos)
    limits on how much to draw.  Top and bottom margins may be padded by
    specifying non-zero values for topMargin and bottomMargin. */
static void drawStringInVectorField(PatDispWidget w, char *string,
	int vectorNum, int field, int yOffset, int topMargin, int bottomMargin,
	int minX, int maxX, int fromPos, int toPos, int lineStartPos,
	int lineEndPos, HeaderData *hdr, int scanPin)
{
  TR_DEBUG5(PATTERN_TOOL, BIT_16, 0, "drawStringInVectorField  (%X,`%s`, %d,%d ... hdr %X )",
	    w, string?string:"NULL", vectorNum, field, hdr );

    // Callers are allowed to pass a bottom margin reflecting the entire
    // height of a serial-scan "vector", which can run in to the thousands
    // of lines, and thus tens of thousands of pixels, which can exceed X's
    // 16 bit coordinate system.
    bottomMargin = Min(bottomMargin, w->core.height);

    // Decide where to start drawing the string
    int hScrollPos = lineStartPos + w->patDisp.hScrollPos[field];
    int stringStartOffset = field == HF_INDEX ? 0 :
	    Min(Max(hScrollPos, fromPos, lineStartPos), lineEndPos);
    int drawLength = Max(0, Min(toPos, lineEndPos) - stringStartOffset);

    // draw the string
    int ascent = 0, descent = 0;
    int char_min_Width = 0, char_max_Width = 0, charHeight = 0;
    GetTextExtents( w->patDisp.fontStruct, &ascent, &descent,
                    &char_min_Width, &char_max_Width, &charHeight);

    int marginWidth = w->patDisp.marginWidth;
    int leftX = (field == 0 ? 0 : w->patDisp.fieldBoundaries[field-1]+1);
    int rightX = w->patDisp.fieldBoundaries[field];
    int textY = yOffset + topMargin;
    int x = field == HF_INDEX ?
	    rightX - marginWidth - (lineEndPos - hScrollPos) * char_min_Width :
	    leftX + marginWidth + (stringStartOffset - hScrollPos) * char_min_Width;
    int leftClip = Max(leftX+marginWidth, minX);
    setClip(w, leftClip, textY,
	    Min(rightX-marginWidth, maxX) - leftClip, charHeight);
    drawStyledString(w, vectorNum, HToPDField[field], string, stringStartOffset,
    	    stringStartOffset+drawLength, x, textY + ascent, hdr, scanPin);

    // Reset background color after drawing strings to leave gc in known state
    Display *display = XtDisplay((Widget)w);
    GC gc = w->patDisp.gc;
    XSetBackground(display, gc, w->core.background_pixel);

    // fill in undrawn area after string to edge of field with the appropriate
    // colors
    if (toPos >= lineEndPos) {
    	int rectLeft = Max(leftX + marginWidth,
		Min(x + char_max_Width * drawLength, rightX-marginWidth));
	drawStyledFill(w, vectorNum, HToPDField[field], string, lineEndPos,
		stringStartOffset + drawLength, rectLeft, textY,
		Min(rightX-marginWidth, maxX), hdr);
    }

    // expand clipping range to cover margin areas
    leftClip = Max(leftX, minX);
    setUpGC(w, w->primitive.foreground, leftClip, yOffset,
	    Min(rightX+1, maxX) - leftClip, topMargin+charHeight+bottomMargin);

    // draw field separator if range touches end of field
    Window window = XtWindow((Widget)w);
    if (toPos >= lineEndPos && rightX <= maxX && field != N_PAT_HORIZ_FIELDS-1)
	XDrawLine(display, window, gc, rightX, yOffset, rightX,
		yOffset + topMargin + charHeight + bottomMargin);

    // Set the color for clearing margin areas
    XSetForeground(display, gc, field == HF_INDEX ? w->patDisp.headerBGPixel :
	    w->core.background_pixel);

    // clear top margin area
    if (topMargin > 0)
    	XFillRectangle(display, window, gc, leftX, yOffset, rightX-leftX,
		topMargin);

    // clear left margin if range includes it
    if (fromPos <= hScrollPos && toPos >= hScrollPos)
	XFillRectangle(display, window, gc, leftX, textY, field == HF_INDEX ?
		Max(Min(rightX-leftX, marginWidth), x-leftX) :
		Min(rightX-leftX, marginWidth), charHeight);

    // clear right margin if range includes it
    int fieldWidthInChars = (rightX - leftX - 2*marginWidth) / char_min_Width;
    if (toPos - hScrollPos >= fieldWidthInChars)
	XFillRectangle(display, window, gc, rightX-marginWidth,
		textY, marginWidth, charHeight);

    // clear bottom margin area
    if (bottomMargin > 0)
	XFillRectangle(display, window, gc, leftX, textY+charHeight,
		rightX-leftX, bottomMargin);

    // draw the cursor if it appears in this field
    if (w->patDisp.cursorOn && w->patDisp.cursorVector == vectorNum &&
	    w->patDisp.cursorField == HToPDField[field] &&
	    !overstrike(w, HToPDField[field])) {
	int visCursor = hdr==NULL || field!=HF_VECTOR ? w->patDisp.cursorPos :
		hdr->DataColToVisCol(w->patDisp.cursorPos);
	if (visCursor >= fromPos && visCursor <= toPos &&
		!(hdr != NULL && hdr->IsScanHeader() && (visCursor > lineEndPos
		  || visCursor == lineEndPos && string[lineEndPos] != '\0'))) {
	    int leftClipinner = Max(leftX, minX);
	    int xx = leftX + marginWidth + (visCursor - hScrollPos) * char_min_Width;
	    drawCursor(w, xx, textY, leftClipinner, textY, Min(rightX, maxX),
		    textY + charHeight);
	}
    }
}

/** drawStyledString()  Draw a text string from a particular vector and field in
    the style(s) assigned to it via styleOfPos.  String should be the (vis)
    contents of the whole field (not just the part to be drawn).  The parameter
    "hdr" is for efficiency in translating field positions for vector fields.
    Instead of re-fetching the vector's  header and looking up the supplementary
    data, it should be passed in here by the calling routine, which must have
    already used it to translate the vector string.  wfTable may be passed as NULL
    and will be calculated by the routine.  scanPin is used only in drawing serial
    scan vectors and index field numbers and passes either the pin number for coloring
    alias characters, or True/False for bolding index trackers. */
static void drawStyledString(PatDispWidget w, int vector, int field,
    	char *string, int fromPos, int toPos, int x, int y, HeaderData *hdr,
        int scanPin, void *wfTable)  //EVO_WFTable *wfTable
{
  TR_DEBUG5(PATTERN_TOOL, BIT_16, 0, "drawStyledString(%X,%s, %d,%d ... hdr %X ) ",
	    w, string? string:"NULL", vector, field, hdr  );

    if (fromPos >= toPos)
	return;

    // Find the point of the next style or color change
    int pos = fromPos;
    int styleStartPos = fromPos;
    Pixel color = 0;
    int style = 0;
    if (field == PDFV_VECTOR && hdr ) // move the hdr check here
      {
	if (wfTable == NULL)
	  {
// 	    char *wfRef = w->patDisp.data->GetFieldString(vector, PDFV_WFREF);
// 	    delete [] wfRef;
	  }
	int dataCol = hdr->VisColToDataCol(pos);
	color = colorOfPos(w, string[pos], hdr, vector, field, dataCol,
			   wfTable, scanPin);
	style = styleOfPos(w, hdr, vector, field, dataCol, False, scanPin);
	dataCol = hdr->VisColToDataCol(++pos);
	while (pos < toPos && style ==
	       styleOfPos(w, hdr, vector, field, dataCol, False, scanPin) &&
	       color == colorOfPos(w, string[pos], hdr, vector, field, dataCol,
				   wfTable, scanPin))
	  dataCol = hdr->VisColToDataCol(++pos);
      }
    else // do all other fields generically
      {
	color = colorOfPos(w, string[pos], hdr, vector, field, pos, wfTable, scanPin);
	style = styleOfPos(w, hdr, vector, field, pos++, False, scanPin);
	while (style==styleOfPos(w, hdr, vector, field, pos, False, scanPin) && pos < toPos &&
	       color == colorOfPos(w, string[pos], hdr, vector, field, pos,
				   wfTable, scanPin))
	  pos++;
      }

    // Draw the string up to the style or color change in the style's color
    // and font scheme
    XGCValues gcValues;
    gcValues.font = StylesFonts[style]->fid;
    gcValues.foreground = style == OVERSTRIKE_CURSOR_STYLE ?
	    w->core.background_pixel : color;
    gcValues.background = StylesBGs[style];
    XChangeGC(XtDisplay((Widget)w), w->patDisp.gc,
    	    GCFont | GCForeground | GCBackground, &gcValues);
    XDrawImageString(XtDisplay((Widget)w), XtWindow((Widget)w), w->patDisp.gc,
	    x, y, &string[fromPos], pos - fromPos);

    int ascent = 0, descent = 0;
    int char_min_Width = 0, char_max_Width = 0, charHeight = 0;
    GetTextExtents( w->patDisp.fontStruct, &ascent, &descent,
                    &char_min_Width, &char_max_Width, &charHeight);

    // Recursively draw remainder of string
    drawStyledString(w, vector, field, string, pos, toPos,
	    x + char_max_Width * (pos - fromPos),
	    y, hdr, scanPin, wfTable);
}

/** drawStyledFill() Fills in space beyond the end of a style-drawn
    text string with appropriate colors representing cursors, selections,
    etc.  The parameter "hdr" is for efficiency in translating field
    positions for vector fields. Instead of re-fetching the vector's
    header and looking up the supplementary data, it should be passed
    in here by the calling routine, which must have already used it to
    translate the vector string. */
static void drawStyledFill(PatDispWidget w, int vector, int field, char *string,
	int lineEndPos, int fromPos, int x, int y, int fillTo, HeaderData *hdr)
{
  TR_DEBUG5(PATTERN_TOOL, BIT_16, 0, "drawStyledFill(%X,%s, %d,%d ... hdr %X ) ",
	    w, string? string:"NULL", vector, field,  hdr );

    if (x >= fillTo)
	return;

    // if ( hdr == NULL ) return; // no drawing without header

    // Find the point of the next style or color change.  Non-comment fields
    // can have rectangular selections, so every position in those fields is
    // checked for a style change.  Comment fields and wrapped serial- scan
    // vector fields can have an overstrike cursor in the first character,
    // but the remainder is always uniform, and the style must be taken from
    // the line ending style sans cursor.
    int ascent = 0, descent = 0;
    int char_min_Width = 0, char_max_Width = 0, charHeight = 0;

    GetTextExtents( w->patDisp.fontStruct, &ascent, &descent,
                    &char_min_Width, &char_max_Width, &charHeight);

    int style = 0, nextPos = 0, endX = 0;
    if (field == PDFV_COMMENT_BEFORE || field == PDFV_COMMENT_AFTER) {
	int noCursorStyle = styleOfPos(w, hdr, vector, field, lineEndPos, True);
	if (fromPos == lineEndPos) {
	    style = styleOfPos(w, hdr, vector, field, lineEndPos, False);
	    endX = style == noCursorStyle ? fillTo : x + char_max_Width;
	} else {
	    style = noCursorStyle;
	    endX = fillTo;
	}
	nextPos = fromPos + 1;
    } else if (field == PDFV_VECTOR && hdr && hdr->IsScanHeader()) {
	int noCursorStyle = styleOfPos(w, hdr, vector, field, lineEndPos, True);
	if (fromPos == lineEndPos && string[fromPos] == '\0') {
	    style = styleOfPos(w, hdr, vector, field, lineEndPos, False);
	    endX = style == noCursorStyle ? fillTo : x + char_max_Width;
	} else {
	    style = noCursorStyle;
	    endX = fillTo;
	}
	nextPos = fromPos + 1;
    } else {
    	endX = x + char_max_Width;
	nextPos = fromPos;
	if (field == PDFV_VECTOR && hdr) {
	    style = styleOfPos(w, hdr, vector, field,
		    hdr->VisColToDataCol(nextPos++));
	    while (endX < fillTo && styleOfPos(w, hdr, vector, field,
		    hdr->VisColToDataCol(nextPos)) == style) {
		nextPos++;
		endX += char_max_Width;
	    }
	} else {
	    style = styleOfPos(w, hdr, vector, field, nextPos++);
	    while (styleOfPos(w, hdr, vector, field, nextPos) == style &&
		    endX < fillTo) {
		nextPos++;
		endX += char_max_Width;
	    }
	}
    }

    // Draw the fill up to the style change.
    Display *display = XtDisplay((Widget)w);
    Window window = XtWindow((Widget)w);
    GC gc = w->patDisp.gc;


    // For prohibited fields, draw the
    // fill with a fill line down the center
    if (w->patDisp.data->IsSynthVector(vector) &&
	    (field == PDFV_MICRO || field == PDFV_LABEL
	     || field == PDFV_WFREF || field == PDFV_DSP || field == PDFV_SYNC || field == PDFV_COMMENT    //xn demo

	)) {
// 	int lineY = y + charHeight/2;
//  	XSetForeground(display, gc, StylesBGs[style]);
//  	XFillRectangle(display, window, gc, x, y, endX - x, lineY - y);
//  	XFillRectangle(display, window, gc,
//  		x, lineY+1, endX - x, y + charHeight - lineY - 1);
// 	XSetForeground(display, gc, w->patDisp.prohibColor);
// 	char dashList[2] = {1, 3};
// 	XSetDashes(display, gc, 0, dashList, 2);
//     	XSetLineAttributes(display, gc, 0, LineDoubleDash, CapButt, JoinMiter);
// 	XDrawLine(display, window, gc,
//     	    	x, lineY, endX, lineY);
// 	XSetLineAttributes(display, gc, 0, LineSolid, CapButt, JoinMiter);

        // draw something more in line with the design document. 11-5-02 VG
        XSetForeground(display, gc, StylesBGs[TRACKER_INDEX_STYLE] );
	XFillRectangle(display, window, gc, x, y, endX - x, charHeight );
    } else {
	XSetForeground(display, gc, StylesBGs[style]);
	XFillRectangle(display, window, gc,
		x, y, endX - x, charHeight);
    }

    // barnicle for small editors UDIG
    if ( w->patDisp.data->GetSERowView() > 0 )
      {
 	int got = w->patDisp.data->GetSERowView(vector);
 	if ( ( got == SE_ONLYVEC && field != PDFV_VECTOR  )  // = all fields except vector are disabled
	     || ( got == SE_LABVEC && !( field == PDFV_VECTOR || field == PDFV_LABEL) )  // = all fields except vector and label are disabled
	     || ( got ==  SE_ONLYLAB && field != PDFV_LABEL ) ) // = all fields except label are disabled
	  {
 	    XSetForeground(display, gc, StylesBGs[TRACKER_INDEX_STYLE] );
	    XFillRectangle(display, window, gc, x, y, endX - x, charHeight );
 	  }
	else {
	  XSetForeground(display, gc, StylesBGs[style]);
	  XFillRectangle(display, window, gc, x, y, endX - x, charHeight);
	}
      }

    // Recursively draw remainder of fill
    drawStyledFill(w, vector, field, string, lineEndPos, nextPos, endX,
	    y, fillTo, hdr);
}

/** styleOfPos() Returns the index into style data arrays, specifying font
    and background color information for drawing a given character position
    (foreground color is determined separately in colorOfPos below).  Note
    that this must be kept efficient, it is called for every character drawn.
  @warn styleOfPos() must be kept efficient, it is called for every char drawn.

  HELPHELPHELP This depends on PatternData::IsFailVector(), and this
    functionality is changing. It will need to be fixed once the
    per-editted-vector-validate processing is implemented.

*/
static int styleOfPos(PatDispWidget w, HeaderData *hdr, int vector, int field,
	int pos, int underCursor, int hasScanTracker)
{
  TR_DEBUG5(PATTERN_TOOL, BIT_16, 0, "drawStyledFill(%X,%d, %d,%d ... hdr %X ) ",
	    w, pos, vector, field, hdr );

  //  if ( hdr == NULL ) return PLAIN_STYLE; // no drawing without header

  if ( w->patDisp.data->GetSERowView() > 0 )  // small editor stuff UDIG
     {
 	int got = w->patDisp.data->GetSERowView(vector);
 	if ( ( got == SE_ONLYVEC && field != PDFV_VECTOR  )  // = all fields except vector are disabled
	     || ( got == SE_LABVEC && !( field == PDFV_VECTOR || field == PDFV_LABEL) )  // = all fields except vector and label are disabled
	     || ( got ==  SE_ONLYLAB && field != PDFV_LABEL ) ) // = all fields except label are disabled
	  return INDEX_STYLE; //TRACKER_INDEX_STYLE;
     }

    if (w->patDisp.cursorVector == vector && w->patDisp.cursorField == field &&
	    w->patDisp.cursorPos == pos && w->patDisp.cursorOn &&
	    overstrike(w, field) && !underCursor)
	return OVERSTRIKE_CURSOR_STYLE;
    int inSelection = w->patDisp.data->InSelection(vector, field, pos);

#if 0 // UDIG
    if (field == PDFV_VECTOR && hdr && pos >= hdr->NDataColumns())
	return inSelection ? FAIL_SELECTION_STYLE : FAIL_STYLE;
#endif

    char *failMap = NULL, *eventMap = NULL, *dspmap= NULL;
    int badWFRef = 0, badMicro = 0, badLabel = 0, fromVec = 0;
    w->patDisp.data->IsFailVector(vector, &failMap, &badWFRef,
                                  &badMicro, &badLabel, &eventMap, &dspmap, &fromVec);

    if (hdr && field == PDFV_INDEX) {
      return (vector != w->patDisp.cursorVector
	      || w->patDisp.indexTrackerBlanked
	      || w->patDisp.cursorField == PDFV_COMMENT_BEFORE
	      || w->patDisp.cursorField == PDFV_COMMENT_AFTER
	      || hdr->IsScanHeader() && !hasScanTracker) ? INDEX_STYLE : TRACKER_INDEX_STYLE;
    }

    //tasatrya, SPR155990, 2015/08/17
    if (failMap != NULL && pos >= strlen(failMap))
    {
        return inSelection ? FAIL_SELECTION_STYLE : FAIL_STYLE;
    }

    if (field==PDFV_WFREF && badWFRef
	|| field==PDFV_MICRO && badMicro
	|| field==PDFV_LABEL && badLabel
	|| field==PDFV_VECTOR && ( failMap != NULL && failMap[pos] != ' ')
	||  field==PDFV_SYNC && (eventMap != NULL && eventMap[pos] != ' ')
	||  field==PDFV_DSP && (dspmap != NULL && dspmap[pos] != ' '))
      return inSelection ? FAIL_SELECTION_STYLE : FAIL_STYLE;
    return inSelection ? SELECTION_STYLE : PLAIN_STYLE;
}

/** colorOfPos() Returns the foreground color to use to draw a particular
    character position.  Note that this must be kept efficient, it is
    called for every character drawn.

 @warn colorOfPos() must be kept efficient, it is called for every char drawn.

  HELPHELPHELP This depends on PatternData::IsFailVector(), and this
    functionality is changing. It will need to be fixed once the
    per-editted-vector-validate processing is implemented.

 */
static Pixel colorOfPos(PatDispWidget w, char aliasChar, HeaderData *hdr,
       int vector, int field, int pos, void *wfTable, int scanPin) // EVO_WFTable *wfTable
{
   // if ( hdr == NULL ) return w->patDisp.failColor; // no drawing without header

#if 0 // UDIG
    if (hdr && field == PDFV_VECTOR && pos >= hdr->NDataColumns())
	return w->patDisp.failColor;
#endif

    char *failMap = NULL, *eventMap = NULL, *dspmap = NULL;
    int badWFRef = 0, badMicro = 0, badLabel = 0, fromVec = 0;
    w->patDisp.data->IsFailVector(vector, &failMap, &badWFRef,
				  &badMicro, &badLabel, &eventMap, &dspmap, &fromVec );

    if (  field==PDFV_WFREF && badWFRef
	  || field==PDFV_MICRO && badMicro
	  || field==PDFV_LABEL && badLabel
	  || field==PDFV_VECTOR && fromVec // 153038 empty vector
	  || field==PDFV_VECTOR && (failMap!= NULL && failMap[pos] != ' ' )
	  || field==PDFV_SYNC && (eventMap!= NULL && eventMap[pos] != ' ')
	  || field==PDFV_DSP && (dspmap!= NULL && dspmap[pos] != ' ')
	  )
 	return w->patDisp.failColor;

    if ( hdr && field == PDFV_VECTOR)
	return w->patDisp.cellColors[AliasColor(
		scanPin != -1 ? scanPin : hdr->DataColumnToPin(pos),
		aliasChar, wfTable)];

    return BlackPixelOfScreen(XtScreen((Widget)w));
}

/** drawCursor() Draws cursor with top left at (x, y) */
static void drawCursor(PatDispWidget w, int x, int y,
		       int leftClip, int topClip,
		       int rightClip, int bottomClip)
{
    int ascent = 0, descent = 0;
    int char_min_Width = 0, char_max_Width = 0, charHeight = 0;

    GetTextExtents( w->patDisp.fontStruct, &ascent, &descent,
                    &char_min_Width, &char_max_Width, &charHeight);

    int left = x-3, right = x+3, bot = y+charHeight-1;
    XSegment segs[3];
    segs[0].x1 = left; segs[0].y1 = y; segs[0].x2 = right; segs[0].y2=y;
    segs[1].x1 = x; segs[1].y1 = y; segs[1].x2 = x; segs[1].y2 = bot;
    segs[2].x1 = left; segs[2].y1 = bot; segs[2].x2 = right; segs[2].y2=bot;
    setUpGC(w, w->patDisp.cursorFGPixel, leftClip, topClip,
	    rightClip - leftClip, bottomClip - topClip);
    XDrawSegments(XtDisplay((Widget)w), XtWindow((Widget)w),
	    w->patDisp.gc, segs, 3);
    XSetForeground(XtDisplay((Widget)w), w->patDisp.gc,
	    w->primitive.foreground);
}

/** inlineHeaderHeight() Calculates the height in pixels of an inline
    header drawn before vector "vectorNum". */
static int inlineHeaderHeight(PatDispWidget w, int vectorNum, int lineOffset,
	int asTopField)
{
    if (vectorNum == 0 || !w->patDisp.inlineHeaders)
	return 0;
    HeaderHandle headerID = w->patDisp.data->GetSignalHeaderID(vectorNum);
    if (headerID == w->patDisp.data->GetSignalHeaderID(vectorNum-1))
	return 0;

    int ascent = 0, descent = 0;
    int char_min_Width = 0, char_max_Width = 0, charHeight = 0;

    GetTextExtents( w->patDisp.hdrSignalFont, &ascent, &descent,
                    &char_min_Width, &char_max_Width, &charHeight);

    int nLines = w->patDisp.data->HeaderHeight(headerID) - lineOffset; // 116590 AE 12-13-07
    int marginHeight = w->patDisp.marginHeight;

    // EVO_SignalHeader *tmpHdr = headerID.GetHeader(); // 81338 01-13-04 MEM
    // if (tmpHdr && headerID.GetHeader()->ContainsScanPins())
    HeaderData *hdr = w->patDisp.data->GetHeaderData(headerID);
    if ( hdr && hdr->IsScanHeader() )
      {
	TR_DEBUG8(PATTERN_TOOL, BIT_19, 0, "inlineHeaderHeight (%X,%d,%d,%d) ln=%d,marg=%d,ch=%d ==scan %d",
		  w, vectorNum, lineOffset, asTopField,
		  nLines, marginHeight, charHeight,
		  (nLines * (charHeight + marginHeight) + marginHeight + 1 ) );

	return nLines * (charHeight + marginHeight) + marginHeight + 1;
      }

    TR_DEBUG9(PATTERN_TOOL, BIT_19, 0,"inlineHeaderHeight (%X,%d,lno=%d,astop=%d) hdr=%d, ln=%d, marg=%d,ch=%d == size %d",
	      w, vectorNum, lineOffset, asTopField,  headerID,
	      nLines, marginHeight, charHeight,
	      (nLines * charHeight + marginHeight + 1 + (asTopField || lineOffset == 0 ? marginHeight : 0)) );

    return nLines * charHeight + marginHeight + 1 +
	    (asTopField || lineOffset == 0 ? marginHeight : 0);
}

/** drawInlineHeader() Draws the header for vector "vectorNum" beginning
    at "yOffset", beginning at line "lineOffset", and respecting remaining
    geometric and character drawing limits. */
static void drawInlineHeader(PatDispWidget w, int vectorNum, int yOffset,
	int lineOffset, int rectX, int rectY, int rectWidth, int rectHeight,
	int fromChar, int toChar)
{
    if (vectorNum == 0 || !w->patDisp.inlineHeaders)
	return;
    HeaderHandle headerID = w->patDisp.data->GetSignalHeaderID(vectorNum);
    if (headerID == w->patDisp.data->GetSignalHeaderID(vectorNum-1))
	return;
    // always draw the titles so that background/micro labels will be displayed
    int ihHeight = inlineHeaderHeight(w, vectorNum, 0, False); // 116590 AE 12-14-07
    TR_DEBUG11(PATTERN_TOOL, BIT_17, 0,"drawInlineHeader(%X, vec=%d,%d,%d, %d,%d,%d,%d, %d,%d ) inlineHeaderHeight==%d",
	      w, vectorNum, yOffset, lineOffset,
	      rectX, rectY, rectWidth, rectHeight,
	      fromChar, toChar,
	      ihHeight );

    drawHeader(w, headerID, yOffset, lineOffset, rectX, rectY,
	    rectWidth, rectHeight, fromChar, toChar, ihHeight, True);
}

/** drawHeader() Draws a signal header (both top header and inline) at
    yOffset. forceHeight extends the height of the header up for drawing
    top headers which can accomodate any header in the pattern without
    forcing scrolling of the text below.
    fromChar and toChar (if specified) will be used to limit redraw to a
    specific signal name (for bolding and unbolding for column tracking)
 */
static void drawHeader(PatDispWidget w, HeaderHandle headerID, int yOffset,
	int lineOffset, int rectX, int rectY, int rectWidth, int rectHeight,
	int fromChar, int toChar, int forceHeight, int drawTitles)
{
    TR_DEBUG12(PATTERN_TOOL, BIT_17, 0, "drawHeader(%X, shid %d,y=%d,lno=%d, %d,%d,%d,%d, chars=%d,%d, force=%d, titls=%d) entry\n",
	     w, headerID,
	     yOffset,lineOffset,
	     rectX, rectY, rectWidth, rectHeight,
	     fromChar, toChar,
	     forceHeight, drawTitles);

    Display *display = XtDisplay((Widget)w);
    Window window = XtWindow((Widget)w);
    GC gc = w->patDisp.gc;
    PatternData *patData = w->patDisp.data;
    int marginWidth = w->patDisp.marginWidth;
    int marginHeight = w->patDisp.marginHeight;

    int hdrSignalascent = 0, hdrSignaldescent = 0; // get signal font stats
    int hdrSignalchar_min_Width = 0, hdrSignalchar_max_Width = 0, hdrSignalcharHeight = 0;
    GetTextExtents( w->patDisp.hdrSignalFont, &hdrSignalascent, &hdrSignaldescent,
                    &hdrSignalchar_min_Width, &hdrSignalchar_max_Width, &hdrSignalcharHeight);

    int fsascent = 0, fsdescent = 0;  // some vector? font stats
    int fschar_min_Width = 0, fschar_max_Width = 0, fscharHeight = 0;
    GetTextExtents( w->patDisp.fontStruct, &fsascent, &fsdescent, &fschar_min_Width,
                    &fschar_max_Width, &fscharHeight );

    int hdrTitleascent = 0, hdrTitledescent = 0; // get title font stats
    int hdrTitlechar_min_Width = 0, hdrTitlechar_max_Width = 0, hdrTitlecharHeight = 0;
    GetTextExtents( w->patDisp.hdrTitleFont, &hdrTitleascent, &hdrTitledescent,
                    &hdrTitlechar_min_Width, &hdrTitlechar_max_Width, &hdrTitlecharHeight);

    int vectorTextSpacing = fschar_max_Width;
    HeaderData *hdr = patData->GetHeaderData(headerID); // get local SH surrogate
    TR_DEBUG8(PATTERN_TOOL, BIT_17, 0, "drawHeader(%X, shid=%d) hdr=%X h=%d %s forceHeight=%d, dsp=%d, sync=%d",
	      w, headerID, hdr, patData->HeaderHeight(headerID),
	      ( patData->HeaderHeight(headerID) > 0) ?"loaded":"not loaded", forceHeight,
	      hdr?hdr->NDspRefNames():-1, hdr?hdr->NSyncRefNames():-1 );

    // How high is the header to draw
    int bottomY = 0;
    int headerRows = 0;
    if (forceHeight >= 0) // 116590 AE 12-20-07 - safer than "forceHeight != -1"
      {
	bottomY = yOffset + forceHeight;
	if ( lineOffset > 0 ) //149542 val enhancement to draw partial inline headers correctly
	  { // set the bottomy to the remaining height of header rows - lineOffset in pixels
	    headerRows = (patData->HeaderHeight(headerID) - lineOffset);  // calc num of remaining lines
	    int heightpix = headerRows * hdrSignalcharHeight;  // height in pixels
	    heightpix += marginHeight*2;     // add room for margin
	    heightpix += 1;     // add room for a 1 pixel line
	    bottomY = yOffset + heightpix;  // make it so
	    }
	}
    else if ( patData->HeaderHeight(headerID) > 0 )
      {
	headerRows = patData->HeaderHeight(headerID) - lineOffset; // 116590 AE 12-13-07  //EVOSH
	if ( hdr->IsScanHeader())
	  bottomY = yOffset + marginHeight + headerRows * ( hdrSignalcharHeight + marginHeight);
	else
	    bottomY = yOffset + (headerRows * hdrSignalcharHeight) + 2*marginHeight;
	TR_DEBUG8(PATTERN_TOOL, BIT_17, 0, "drawHeader(%X, shid=%d) hdr=%X %s headerRows=%d, bottomY=%d, dsp=%d, sync=%d",
		  w, headerID, hdr,
		  hdr->IsScanHeader()?"SCAN":"notscan",
		  headerRows, bottomY,
		  hdr->NDspRefNames(), hdr->NSyncRefNames());
      }
    else
	bottomY = hdrTitlecharHeight + 2*marginHeight;

    /// Draw (some) field titles -- why is this text embedded in this function? VG
      // dont we have these somewhere else, plus, (different) dsp and sync strings
      // are encoded below!
    static const char *fieldTitles[N_PAT_HORIZ_FIELDS] =
      {
	"Index",
	"Label",
	"Vector",
	"Waveform",
	"Microinstruction",
	"Pin References", // 151709 change to consistent name. & 155684 DSP -> PIN
	"Sync References", // 151709 change to consistent name.
	"Comment"
      };

    static const char *fieldBackground = {"Background"};
    XSetForeground(display, gc, w->primitive.foreground);
   // XFontStruct *labelFS = w->patDisp.hdrTitleFont;
    int labelCharHeight = hdrTitlecharHeight;
    if (drawTitles && toChar == INT_MAX) {
	XSetBackground(display, gc, w->patDisp.headerBGPixel);
	XSetFont(display, gc, w->patDisp.hdrTitleFont->fid);
	for (int i=0; i<N_PAT_HORIZ_FIELDS; i++) {
	    if (PDHiddenField(w, i) || i == HF_VECTOR)
		continue;
	    if (PDHiddenField(w, i) || i == HF_DSP )  // we have some DSP Ref Names to display
		continue;
	    int fieldLeft = (i == 0 ? 0 : w->patDisp.fieldBoundaries[i-1] + 1) +
	    	    marginWidth;
	    int fieldRight = w->patDisp.fieldBoundaries[i] - marginWidth;
	    if (fieldLeft > rectX + rectWidth || fieldRight < rectX)
		continue;
	    int clipY = Max(yOffset, rectY);
	    setClip(w, Max(rectX, fieldLeft), clipY,
		    Max(0,Min(fieldRight, rectY + rectWidth) - fieldLeft),
		    Max(0, Min(rectY + rectHeight, bottomY) - clipY));
	    const char* fTitle = NULL;
	    if ( i == HF_MICRO &&hdr && hdr->IsScanHeader())   //HD
		fTitle = fieldBackground;
	    else
		fTitle = fieldTitles[i];

	    TR_DEBUG5(PATTERN_TOOL, BIT_17, 0, "drawHeader(%X, shid %d) hdr= %X, label[%d] = %s",
		      w, headerID, hdr, i, fTitle );

	    XDrawImageString(display, window, gc, fieldLeft, bottomY -
		    hdrTitledescent - w->patDisp.marginHeight,
		    fTitle, strlen(EV_NS(fTitle)));// 81770 01-20-2004 MEM
	}
    }

    // Draw separators and bottom line
    if (toChar == INT_MAX) {
	setClip(w, rectX, rectY, rectWidth, rectHeight);
	for (int f=0; f<N_PAT_HORIZ_FIELDS-1; f++) {
	    if (!PDHiddenField(w, f)) {
		int x = w->patDisp.fieldBoundaries[f];
		XDrawLine(display, window, gc, x, yOffset, x, bottomY);
	    }
	}
 	XDrawLine(display, window, gc, 0, bottomY, w->core.width, bottomY);
    }

    // Fill margin areas with background color
    if (toChar == INT_MAX) {
	for (int f=0; f<N_PAT_HORIZ_FIELDS; f++) {
	    if (!PDHiddenField(w, f)) {
		XSetForeground(display, gc, w->patDisp.headerBGPixel);
		int leftSide = f==0 ? 0 : w->patDisp.fieldBoundaries[f-1] + 1;
		int rightSide = w->patDisp.fieldBoundaries[f];
		if (f == HF_VECTOR) {
		    XFillRectangle(display, window, gc, leftSide, yOffset,
			    rightSide - leftSide, marginHeight);
	    	    XFillRectangle(display, window, gc, leftSide, bottomY -
			    marginHeight, rightSide - leftSide, marginHeight);
	    	    XFillRectangle(display, window, gc, leftSide,
			    yOffset + marginHeight, marginWidth,
			    bottomY - yOffset - 2*marginHeight);
		    XFillRectangle(display, window, gc, rightSide - marginWidth,
			    yOffset + marginHeight, marginWidth,
			    bottomY - yOffset - 2*marginHeight);
		} else if (drawTitles) {
		    int textTop = bottomY - marginHeight - labelCharHeight;
		    XFillRectangle(display, window, gc, leftSide, yOffset,
			    rightSide - leftSide, textTop - yOffset);
	    	    XFillRectangle(display, window, gc, leftSide, bottomY -
			    marginHeight, rightSide - leftSide, marginHeight);
	    	    XFillRectangle(display, window, gc, leftSide, textTop,
			    marginWidth, labelCharHeight);
		    const char* fTitle = NULL;
		    if ( f == HF_MICRO && hdr && hdr->IsScanHeader()) // HD
			fTitle = fieldBackground;
		    else
			fTitle = fieldTitles[f];
		    int textEnd = Min(rightSide-marginWidth,
			    leftSide+marginWidth + XTextWidth(w->patDisp.hdrTitleFont,
			    fTitle, strlen(EV_NS(fTitle))));// 81770 01-20-2004 MEM
		    XFillRectangle(display, window, gc, textEnd,
			    textTop, rightSide - textEnd, labelCharHeight);
		} else
		  XFillRectangle(display, window, gc, leftSide, yOffset,
				 rightSide - leftSide, bottomY - yOffset);
	    }
	}
    }

    // Code is devoted to drawing DSP data header
    if(!PDHiddenField(w, HF_DSP))
    {
        int eventLeft = w->patDisp.fieldBoundaries[HF_DSP-1] + marginWidth + 1;
        int eventRight = w->patDisp.fieldBoundaries[HF_DSP] - marginWidth;
        int eventWidth = eventRight - eventLeft;
        if(eventWidth > 0 ) // avoid ugly ui happenings.
        {
            // set the clipping rectangle just so that we don't have any hidden behavior
            setClip(w, rectX, rectY, rectWidth, rectHeight);
	    if( hdr == NULL || hdr->NDspRefNames() <= 0 )
	      {
                // erase the previous title
                XSetForeground(display, gc, w->patDisp.headerBGPixel);
                XFillRectangle(display, window, gc, eventLeft, yOffset + marginHeight,
                               eventWidth, bottomY - yOffset - 2*marginHeight);
                // redraw the title
                const char *etitle = "Pin References"; // 151709 change to consistent name. & 155684 DSP -> PIN
                int etitleStrLen = strlen(EV_NS(etitle));
                int etitlePixelLen = XTextWidth(w->patDisp.hdrTitleFont, etitle,etitleStrLen);
                setUpGC(w, w->primitive.foreground, eventLeft, yOffset + marginHeight,
                        eventWidth, bottomY - yOffset - 2*marginHeight);
                XSetFont(display, gc, w->patDisp.hdrTitleFont->fid);
                XDrawString(display, window, gc,eventLeft + 2,bottomY - marginHeight - hdrTitledescent, etitle, etitleStrLen);
                XSetForeground(display, gc, w->patDisp.headerBGPixel); // fiX0r downstream
		TR_DEBUG4(PATTERN_TOOL, BIT_17, 0, "drawHeader(%X, shid %d) hdr=%X, DSP title = %s",
			  w, headerID, hdr, etitle );
            }
	    else if( hdr ) // have hdr and some names to display
            {
                // erase the previous title
                XSetForeground(display, gc, w->patDisp.headerBGPixel);
                XFillRectangle(display, window, gc, eventLeft, yOffset + marginHeight,
                               eventWidth, bottomY - yOffset - 2*marginHeight);

                // we have valid TriggerRefs now... draw them...
                // int group_quanta = 5; // header name grouping - not ready for this yet...
                int lvrefs = hdr->NDspRefNames(); // num of Dsps
                int eScrollPos = w->patDisp.hScrollPos[HF_DSP]; // where we are scrolled to
                int eclipY = Max(yOffset, rectY);
                int eclipX = Max(eventLeft, rectX);
                setUpGC(w, w->primitive.foreground, eclipX, eclipY,
                        Max(0, Min(eventRight, rectX + rectWidth) - eclipX),
                        Max(0, Min(bottomY, rectY + rectHeight) - eclipY));

                XSetBackground(display, gc, w->patDisp.headerBGPixel);

                // sort of a hidden thing. DSPControls can be 2 characters in the case of INIT.
                // //removed b/c they got rid of init in this field.
                //int echarWidth = hdrSignalchar_max_Width*DSP_CONTROL_WIDTH;
                int echarWidth = hdrSignalchar_max_Width;
                int cursorSyncIndex = -1;
                if(patData->NVectors() != 0 && w->patDisp.cursorField == PDFV_DSP ) {
                    cursorSyncIndex = w->patDisp.cursorPos;
                    // now, normalize the cursor position based upon the width of # of DSP characters per ref
                    //cursorSyncIndex = cursorSyncIndex/DSP_CONTROL_WIDTH; removed b/c they got rid of init in this field.
                }

                int nn=0, enameLength = 0;
                const char *ename = NULL;
                char charStr[2];
                charStr[1] = '\0';

                // NOTE : yes, we are limited in the number of characters that are displayed to the
                // largest in the signal header at this time... sue Mark Edel HAHAHAHAHA
                for( nn=eScrollPos; nn<lvrefs; nn++)
                {
                    if( nn >= 0 )
                    {
                        XSetFont(display, gc, cursorSyncIndex == nn ?
                                 w->patDisp.hdrSignalBoldFont->fid :
                                 w->patDisp.hdrSignalFont->fid);

			enameLength = 0;
                        ename = hdr->GetDspRefName (nn);
			if (ename != NULL)
			  enameLength = strlen(EV_NS(ename));
			TR_DEBUG5(PATTERN_TOOL, BIT_17, 0, "drawHeader(%X, shid %d) hdr=%X, DSP[%d] = %s",
				  w, headerID, hdr, nn, ename?ename:"NULL" );
                        for(int ii=0; ii<enameLength; ii++)
                        {
                            charStr[0] = ename[ii];
                            XDrawImageString(display, window, gc,
                                             eventLeft + ((echarWidth+vectorTextSpacing/2) * (nn-eScrollPos) ),
                                             bottomY - marginHeight - (enameLength-1-ii) *
                                             hdrSignalcharHeight - hdrSignaldescent, charStr, 1);
                        }
                    }
                }
                XSetFont(display, gc, w->patDisp.fontStruct->fid);
                XSetBackground(display, gc, w->core.background_pixel);
            }
        }
     }

    // Code is devoted to drawing Event data header  MSC
    if(!PDHiddenField(w, HF_SYNC))
    {
        int eventLeft = w->patDisp.fieldBoundaries[HF_SYNC-1] + marginWidth + 1;
        int eventRight = w->patDisp.fieldBoundaries[HF_SYNC] - marginWidth;
        int eventWidth = eventRight - eventLeft;
        if( eventWidth > 0 ) // avoid ugly ui happenings.
        {
            // reset the clipping rectangle in case we messed w/ it in the sync field
            setClip(w, rectX, rectY, rectWidth, rectHeight);
	    if( hdr == NULL || hdr->NSyncRefNames() <= 0 )
            {
                // erase the previous title
                XSetForeground(display, gc, w->patDisp.headerBGPixel);
                XFillRectangle(display, window, gc, eventLeft, yOffset + marginHeight,
                               eventWidth, bottomY - yOffset - 2*marginHeight);
                // redraw the title
                const char *etitle = "Sync References"; // 151709 change to consistent name.
                int etitleStrLen = strlen(EV_NS(etitle));
                int etitlePixelLen = XTextWidth(w->patDisp.hdrTitleFont, etitle,
                                                etitleStrLen);
                setUpGC(w, w->primitive.foreground, eventLeft, yOffset + marginHeight,
                        eventWidth, bottomY - yOffset - 2*marginHeight);
                XSetFont(display, gc, w->patDisp.hdrTitleFont->fid);
                XDrawString(display, window, gc,
                            eventLeft + 2,
                            bottomY - marginHeight - hdrTitledescent, etitle, etitleStrLen);
                XSetForeground(display, gc, w->patDisp.headerBGPixel); // fiX0r downstream
		TR_DEBUG5(PATTERN_TOOL, BIT_16, 0, "drawHeader(%X, shid=%d) hdr=%X, sync title = %s, %d syncs",
			  w, headerID, hdr, etitle, hdr? hdr->NSyncRefNames():-1 );
            }
            else if( hdr )
            {
                // erase the previous title
                XSetForeground(display, gc, w->patDisp.headerBGPixel);
                XFillRectangle(display, window, gc, eventLeft, yOffset + marginHeight,
                               eventWidth, bottomY - yOffset - 2*marginHeight);

                // we have valid sync refs/trigger refs now... draw them...
                // int group_quanta = 5; // header name grouping - not ready for this yet...
                int lvrefs = hdr->NSyncRefNames(); // num of TRefs
                int eScrollPos = w->patDisp.hScrollPos[HF_SYNC]; // where we are scrolled to

                int eclipY = Max(yOffset, rectY);
                int eclipX = Max(eventLeft, rectX);
                setUpGC(w, w->primitive.foreground, eclipX, eclipY,
                        Max(0, Min(eventRight, rectX + rectWidth) - eclipX),
                        Max(0, Min(bottomY, rectY + rectHeight) - eclipY));

                XSetBackground(display, gc, w->patDisp.headerBGPixel);

                //////////////////////////////////////////////////////////////////////////////
                //                                                                          //
                //           determine which (if any) sync ref column has the cursor        //
                //                                                                          //
                //////////////////////////////////////////////////////////////////////////////

                int cursorSyncIndex = -1;
                if(patData->NVectors() != 0 && w->patDisp.cursorField == PDFV_SYNC ) {
                    cursorSyncIndex = w->patDisp.cursorPos;
                }

                // sbadalya 152403 02-18-2015
                int xStep = hdrSignalchar_max_Width;
                int xShift = 0;
                if(fschar_max_Width > hdrSignalchar_max_Width)
                {
                    xStep = fschar_max_Width;
                    xShift = (fschar_max_Width - hdrSignalchar_max_Width) / 2;
                }

                int nn=0, enameLength = 0;
                const char *ename = NULL;
                char charStr[2];
                charStr[1] = '\0';
                // NOTE : yes, we are limited in the number of characters that are displayed to the
                // largest in the signal header at this time... sue Mark Edel HAHAHAHAHA
                for( nn=eScrollPos; nn<lvrefs; nn++)
                {
                    if( nn >= 0 )
                    {
                        XSetFont(display, gc, cursorSyncIndex == nn ?
                                 w->patDisp.hdrSignalBoldFont->fid :
                                 w->patDisp.hdrSignalFont->fid);
                        ename = hdr->GetSyncRefName(nn);
                        enameLength = strlen(EV_NS(ename));
			TR_DEBUG5(PATTERN_TOOL, BIT_16, 0, "drawHeader(%X, shid %d) hdr= %X, sync[%d] = %s",
				  w, headerID, hdr,  nn, ename?ename:"NULL" );
                        for(int ii=0; ii<enameLength; ii++)
			  {
                            charStr[0] = ename[ii];
                            XDrawImageString(display, window, gc,
                                             eventLeft + xStep * (nn-eScrollPos) + xShift, // sbadalya 152403 02-18-2015
                                             bottomY - marginHeight - (enameLength-1-ii) *
                                             hdrSignalcharHeight - hdrSignaldescent, charStr, 1);
                        }
                    }
                }
                XSetFont(display, gc, w->patDisp.fontStruct->fid);
                XSetBackground(display, gc, w->core.background_pixel);
            }
        }
    }

    // From here down, code is devoted to drawing vector data header
    if (PDHiddenField(w, HF_VECTOR))
	return;

    // If  header is not specified or invalid, draw simple text header
    int fieldLeft = w->patDisp.fieldBoundaries[HF_VECTOR-1] + marginWidth + 1;
    int fieldRight = w->patDisp.fieldBoundaries[HF_VECTOR] - marginWidth;
    int fieldWidth = fieldRight - fieldLeft;
    int hdrValid = patData->ValidateHeader(headerID);
    TR_DEBUG4(PATTERN_TOOL, BIT_16, 0, "drawHeader(%X, shid=%d) HF_VECTOR hdr= %X, hdrvalid=%s",
	      w, headerID, hdr, hdrValid?"T":"F" );
    if (!hdrValid) {
 	XSetForeground(display, gc, w->patDisp.headerBGPixel);
	if (fieldWidth <= 0)
	    return;
	setUpGC(w, w->patDisp.headerBGPixel, fieldLeft, yOffset + marginHeight,
		fieldWidth, bottomY - yOffset - 2*marginHeight);
	XFillRectangle(display, window, gc, fieldLeft, yOffset + marginHeight,
		fieldWidth, bottomY - yOffset - 2*marginHeight);
	const char *title =(((int) headerID == NULL_HEADER_HANDLE ) ?
		"No Header Specified" : "Invalid Header");
	int titleStrLen = strlen(EV_NS(title));// 81770 01-20-2004 MEM
	int titlePixelLen = XTextWidth(w->patDisp.hdrSignalFont, title,
		titleStrLen);
	setUpGC(w, w->primitive.foreground, fieldLeft, yOffset + marginHeight,
		fieldWidth, bottomY - yOffset - 2*marginHeight);
    	XSetFont(display, gc, w->patDisp.hdrSignalFont->fid);
	XDrawString(display, window, gc,
		fieldLeft + Max(0, (fieldWidth - titlePixelLen) / 2),
		bottomY - marginHeight - hdrSignaldescent, title, titleStrLen);
	return;
    }

 if (hdr == NULL) return; // stop crashing with no heaader VG UDIG

    // If this is a header for serial-scan data, draw scan-style header
    Selection *sel = patData->GetSelection();
    int charWidth = hdrSignalchar_max_Width;
    TR_DEBUG4(PATTERN_TOOL, BIT_16, 0, "drawHeader(%X, shid %d) hdr= %X, HF_VECTOR isscan=%s",
	      w, headerID, hdr, hdr->IsScanHeader()?"T":"F"  );
    if ( hdr->IsScanHeader()) {                                                //HD
        int nSignals = hdr->NSignalsInHeader();                                         //HD
	int cursorSignal = -1;
	int cursorIndex = 0;
	int cursorHeader = (w->patDisp.cursorHeader == -1) ?
	  (int)patData->GetSignalHeaderID(w->patDisp.cursorVector) : //LTXun23274, 1-31-03 VG
	  w->patDisp.cursorHeader;
	if (w->patDisp.cursorField == PDFV_VECTOR &&
		cursorHeader == (int) headerID)
	    patData->ScanPosToSignalOffset(w->patDisp.cursorVector,
		    w->patDisp.cursorPos, &cursorSignal, &cursorIndex);
	cursorIndex += 1;  // Draw as one-based, rather than zero-based
	setUpGC(w, w->primitive.foreground, fieldLeft, yOffset + marginHeight,
		fieldWidth, bottomY - yOffset - 2*marginHeight);
	int fillTop = yOffset + marginHeight;
	int startSignal = 0;
	int endSignal = nSignals;
	if (nSignals > MAX_SCAN_HEADER_HEIGHT) {
	    startSignal = cursorSignal != -1 ? cursorSignal : 0;
	    endSignal = startSignal + 1;
	}
	for (int s=startSignal; s<endSignal; s++) {
	  const char *name = hdr->SignalName(s);                                       //HD
	    char *title = new char[strlen(EV_NS(name)) + 40];// 81770 01-20-2004 MEM
	    if (nSignals > MAX_SCAN_HEADER_HEIGHT) {
		if (s == cursorSignal)
		    sprintf(title, "SCAN (%d pins): %s [%d]", nSignals,
			    name, cursorIndex);
		else
		    sprintf(title, "SCAN (%d pins, not shown)", nSignals);
	    } else {
		if (s == cursorSignal)
	    	    sprintf(title, "SCAN: %s [%d]", name, cursorIndex);
		else
		    sprintf(title, "SCAN: %s", name);
	    }
    	    XSetFont(display, gc, s == cursorSignal ?
		    w->patDisp.hdrSignalBoldFont->fid :
		    w->patDisp.hdrSignalFont->fid);
	    int titleLen = strlen(EV_NS(title));// 81770 01-20-2004 MEM
	    XSetBackground(display, gc, sel->SignalSelected(headerID, s) ?
		    w->patDisp.selectBGPixel : w->patDisp.headerBGPixel);
	    int textTop = bottomY - (hdrSignalcharHeight+marginHeight) * (endSignal-s);
	    XDrawImageString(display, window, gc, fieldLeft,
		    textTop + hdrSignalascent, title, titleLen);
	    delete [] title;
	    int textRight = fieldLeft + titleLen * charWidth;
	    if (fillTop < textTop) {
		XSetForeground(display, gc, w->patDisp.headerBGPixel);
		XFillRectangle(display, window, gc, fieldLeft, fillTop,
			fieldRight - fieldLeft, textTop - fillTop);
	    }
	    fillTop = textTop + hdrSignalcharHeight;
	    if (textRight < fieldRight) {
    		XSetForeground(display, gc, sel->SignalSelected(headerID, s) ?
			w->patDisp.selectBGPixel : w->patDisp.headerBGPixel);
    		XFillRectangle(display, window, gc, textRight, textTop,
			fieldRight - textRight, hdrSignalcharHeight);
	    }
	    XSetForeground(display, gc, w->primitive.foreground);
	}
	return;
    }

 if (hdr == NULL) return; // stop the insanty... or crashing, VG UDIG

    // Draw signal names
    int fromVisChar = hdr->DataColToVisCol(fromChar);                            //HD
    int toVisChar = toChar==INT_MAX ? INT_MAX : hdr->DataColToVisCol(toChar);    //HD
    int clipY = Max(yOffset, rectY);
    int clipX = Max(fieldLeft, rectX);
    setUpGC(w, w->primitive.foreground, clipX, clipY,
	    Max(0, Min(fieldRight, rectX + rectWidth) - clipX),
	    Max(0, Min(bottomY, rectY + rectHeight) - clipY));
    int nSignals = hdr->NSignalsInHeader();                                      //HD
    int column = 0;
    int hScrollPos = w->patDisp.hScrollPos[HF_VECTOR];
    int cursorSignal = -1;
    int cursorSignalIndex = -1;
    int cursorHeader = (w->patDisp.cursorHeader == -1) ?
      (int)patData->GetSignalHeaderID(w->patDisp.cursorVector) :  //LTXun23274, 1-31-03 VG
      w->patDisp.cursorHeader;

    if (patData->NVectors() != 0 && w->patDisp.cursorField == PDFV_VECTOR &&
	    cursorHeader == (int) headerID) {
	int endSignal = 0;
	hdr->DataColumnsToSignals(w->patDisp.cursorPos,                           //HD
		w->patDisp.cursorPos+1, &cursorSignal, &endSignal);
	cursorSignalIndex = w->patDisp.cursorPos -
	  hdr->SignalToDataColumn(cursorSignal);                                  //HD
    }
    int s=0;

    for ( s=0; s<nSignals; s++) {
      int nColumns = hdr->NVisColumnsInSignal(s);                                 //HD
      column += hdr->SignalDisplaysSeparator(s) ? 1 : 0;                          //HD

	if (column + nColumns >= hScrollPos && nColumns != 0 &&
		column + nColumns >= fromVisChar && column < toVisChar) {
		XSetBackground(display, gc, sel->SignalSelected(headerID, s) ?
		    w->patDisp.selectBGPixel : w->patDisp.headerBGPixel);

		int nNamesInSignal = 1; // base assumption, signal is not a bus
		if ( hdr->SignalIsBus(s) && hdr->SignalRadix(s) == 1) // SignalRadix() now returns 1, 2 or 16
			nNamesInSignal = hdr->BusSignalPins(s); //150906 draw individual pin names for bus in ascii mode else draw bus name for hex and binary

		for (int n=0; n<nNamesInSignal; n++) {
			int nameWidth = nColumns / nNamesInSignal;
			if ( !w->patDisp.hdrTrackerBlanked && s == cursorSignal
				 && (nNamesInSignal == 1 || n == (cursorSignalIndex / hdr->SignalRatio(s)) )) // 150906 handle ratios
				XSetFont(display, gc, w->patDisp.hdrSignalBoldFont->fid);   //assign header tracker font
			else
				XSetFont(display, gc, w->patDisp.hdrSignalFont->fid);

			const char *name = EV_NS( nNamesInSignal == 1 ? hdr->SignalName(s) :
						  hdr->BusSignalName(s, n) );  // 150906 get a good name or else.

			int nameLength = 0;
			if (name) nameLength = strlen(name);// 81770 01-20-2004 MEM
			int centerX = fieldLeft + vectorTextSpacing *
				(column-hScrollPos) + nameWidth*vectorTextSpacing/2;
			char charStr[2];
			charStr[1] = '\0';
			for (int i=0; i<nameLength; i++) {
				charStr[0] = name[i];
				XDrawImageString(display, window, gc, centerX - charWidth/2,
					bottomY - marginHeight - (nameLength-1-i) *
					hdrSignalcharHeight - hdrSignaldescent, charStr, 1);
			}
			column += nameWidth;
	    }
	} else
	    column += nColumns;
     }
    XSetFont(display, gc, w->patDisp.fontStruct->fid);
    XSetBackground(display, gc, w->core.background_pixel);

    // Per-character drawing of signal headers is limited to re-drawing
    // signal names for header tracking, no need to draw fills in this case
    if (toChar != INT_MAX)
	return;

    // Draw hidden signal markers and fill around signal names
    int fillFrom = fieldLeft;
    int fillTop = yOffset + marginHeight;
    int fillBottom = bottomY - marginHeight;
    column = 0;
    for (s=0; s<nSignals; s++) {
	int selected = sel->SignalSelected(headerID, s);
	int nColumns = hdr->NVisColumnsInSignal(s);                //HD
	int hidden = nColumns == 0;                                   //HD
	if (hdr->SignalDisplaysSeparator(s)) {                     //HD
	    if (hdr->NVisColumnsInSignal(s-1)==0 || s==nSignals-1 && hidden){
		int hiddenSelected = sel->SignalSelected(headerID,
			s==nSignals-1 && hidden ? s : s-1);
		int centerX = fieldLeft + vectorTextSpacing *
			(column-hScrollPos) + vectorTextSpacing/2;
		int markerLeft = centerX - HIDDEN_MARKER_SIZE/2;
		int markerRight = markerLeft + HIDDEN_MARKER_SIZE;
		if (column + 1 >= hScrollPos) {
		    XSetForeground(display, gc, w->primitive.foreground);
    	    	    int markerTop = bottomY - marginHeight - HIDDEN_MARKER_SIZE;
		    XFillRectangle(display, window, gc, markerLeft, markerTop,
				HIDDEN_MARKER_SIZE, HIDDEN_MARKER_SIZE);
		    XSetForeground(display, gc, hiddenSelected ?
			   w->patDisp.selectBGPixel : w->patDisp.headerBGPixel);
		    if (fillFrom < markerLeft)
			XFillRectangle(display, window, gc, fillFrom, fillTop,
			    	markerLeft - fillFrom, fillBottom - fillTop);
		    if (fillTop < markerTop)
			XFillRectangle(display, window, gc, markerLeft, fillTop,
				markerRight - markerLeft, markerTop - fillTop);
		    int fillTo = fieldLeft +
			    vectorTextSpacing * (column + 1 - hScrollPos);
		    if (fillFrom < fillTo && (hiddenSelected && !selected ||
			    !hiddenSelected && selected)) {
			XFillRectangle(display, window, gc, markerRight,fillTop,
				fillTo - markerRight, fillBottom - fillTop);
			fillFrom = fillTo;
		    } else
			fillFrom = Max(fillFrom, markerRight);
		} else
	    	    fillFrom = Max(fillFrom, markerRight);
	    } else {
		if (selected) {
		    int fillTo = fieldLeft +
			    vectorTextSpacing * (column + 1 - hScrollPos);
		    if (fillFrom < fillTo) {
			XSetForeground(display, gc, w->patDisp.headerBGPixel);
			XFillRectangle(display, window, gc, fillFrom, fillTop,
				    fillTo - fillFrom, fillBottom - fillTop);
			fillFrom = fillTo;
		    }
		}
	    }
	    column++;
	}
	if (hidden)
		column += nColumns;
	else {
		int nNamesInSignal = 1; // base assumption, signal is not a bus
		if ( hdr->SignalIsBus(s) && hdr->SignalRadix(s) == 1) //SignalRadix() now returns 1, 2 or 16
			nNamesInSignal = hdr->BusSignalPins(s); // 150906 draw individual pin names for bus in ascii mode

		for (int n=0; n<nNamesInSignal; n++) {
		int nameWidth = nColumns / nNamesInSignal;
		int centerX = fieldLeft + vectorTextSpacing *
			(column-hScrollPos) + nameWidth*vectorTextSpacing/2;
		int textLeft = centerX - charWidth/2;
		int textRight = textLeft + charWidth;
		if (column + nameWidth >= hScrollPos) {
		    XSetForeground(display, gc, selected ?
			   w->patDisp.selectBGPixel : w->patDisp.headerBGPixel);
		    if (fillFrom < textLeft)
			XFillRectangle(display, window, gc, fillFrom, fillTop,
				    textLeft - fillFrom, fillBottom - fillTop);
		    const char *name = nNamesInSignal == 1 ?
		      hdr->SignalName(s) : hdr->BusSignalName(s, n);     //HD
		    int nameLength = strlen(EV_NS(name));// 81770 01-20-2004 MEM
    	    	    int textTop = bottomY - marginHeight -
			    nameLength*hdrSignalcharHeight;
		    if (fillTop < textTop)
			XFillRectangle(display, window, gc, textLeft, fillTop,
				    textRight - textLeft, textTop - fillTop);
		    int nextHidden = n==nNamesInSignal-1 && s+1 != nSignals &&
		      hdr->NVisColumnsInSignal(s+1) == 0;                  //HD
		    int nextHasSep = nextHidden || n==nNamesInSignal-1 &&
			    s+1 != nSignals &&
		            hdr->SignalDisplaysSeparator(s+1);             //HD
		    int nextSelected = nextHasSep && !nextHidden ? False :
			    sel->SignalSelected(headerID, s+1);
		    int fillTo = fieldLeft +
			    vectorTextSpacing * (column+nameWidth-hScrollPos);
		    if (fillFrom < fillTo && (selected && !nextSelected ||
			    !selected && nextSelected)) {
			XFillRectangle(display, window, gc, textRight, fillTop,
				fillTo - textRight, fillBottom - fillTop);
			fillFrom = fillTo;
		    } else
			fillFrom = Max(fillFrom, textRight);
		} else
	    	    fillFrom = Max(fillFrom, textRight);
		column += nameWidth;
	    }
	}
    }
    if (fillFrom < fieldRight) {
	XSetForeground(display, gc, w->patDisp.headerBGPixel);
	XFillRectangle(display, window, gc, fillFrom, fillTop,
		fieldRight - fillFrom, fillBottom - fillTop);
    }
}

int PDUpdateTopHeaderHeight(PatDispWidget w, int redisplayOnChange,
	int requestedHeight);


/** PDDrawTopHeader() Redisplays the header at the top of the window.
    If fromChar and toChar are specified, redraws only the signal
    names within the column range.
    @warning [PORT] References HeaderHandle */
void PDDrawTopHeader(PatDispWidget w, int rectX, int rectY, int rectWidth,
	int rectHeight, int fromChar, int toChar)
{
    // Don't draw if widget isn't realized
    if (XtWindow(w) == 0)
    	return;

    if ( w->patDisp.data->GetVirtualDraw() == 0 ) return;  // 152653 fix crashes from redraws when objects arent complete

    // Decide what header to draw

    HeaderHandle headerID = -1;
    if (w->patDisp.data->NVectors() == 0)
    	headerID = w->patDisp.data->GetDefaultSignalHeaderID();
    else
	headerID = w->patDisp.data->GetSignalHeaderID(w->patDisp.topVector);

    TR_DEBUG9(PATTERN_TOOL, BIT_17, 0, "PDDrawTopHeader(%X, %d,%d,%d,%d, %d,%d) shid=%d, thheight=%d",
	      w,
	      rectX, rectY, rectWidth, rectHeight,
	      fromChar, toChar,
	      headerID, w->patDisp.topHeaderHeight-1 );

    if ( headerID != NULL_HEADER_HANDLE ) //UDIG fix annoying "No Header Specified" message
      {                                   // from looking at vector that are not yet mapped.
	PDUpdateTopHeaderHeight( w, True, -1 ); // have to kick it now because of sequencing... VG UDIG

	// Draw the contents of the header
	drawHeader(w, headerID, 0, 0, rectX, rectY, rectWidth, rectHeight,
		   fromChar, toChar, w->patDisp.topHeaderHeight-1, True);
      }
}

/* vectorHeight() Returns the combined height in pixels of all of the
   fields in a vector. The height is subtly different if the vector is
   positioned at the top, because an extra margin-height */
static int vectorHeight(PatDispWidget w, int vector, int lineOffset,
	int asTopVector)
{
  int hdr1 = -1;
  int hdr2 = w->patDisp.data->GetSignalHeaderID( vector );
  int hdr3 = -1;
  if ( vector > 0 )
    hdr1 = w->patDisp.data->GetSignalHeaderID( vector-1 );
  if ( vector < w->patDisp.data->NVectors()-1 )
    hdr3 = w->patDisp.data->GetSignalHeaderID( vector+1 ); // 149542 added headerids to get to the bottom of scan patterns.

	if (lineOffset == 0) {
	int pcHeight = preCommentHeight(w, vector, 0, False);
	int ihHeight = inlineHeaderHeight(w, vector, 0, False);

	return  pcHeight
	  + ihHeight
	  + vectorFieldsHeight(w, vector, 0, asTopVector && pcHeight==0 && ihHeight==0, hdr1,hdr2,hdr3 )
	  + commentHeight(w, vector, 0, False);
    }

    int lines = w->patDisp.data->NPreCommentLinesInVector(vector);
    if (lineOffset >= lines)
	lineOffset -= lines;
    else {
	int pcHeight = preCommentHeight(w, vector, lineOffset, asTopVector);
	int ihHeight = inlineHeaderHeight(w, vector, 0,
		asTopVector && pcHeight==0);
	return  pcHeight + ihHeight + vectorFieldsHeight(w, vector, 0,
		asTopVector && pcHeight==0 && ihHeight==0,hdr1,hdr2,hdr3 ) +
		commentHeight(w, vector, 0, False);

    }

    lines = w->patDisp.data->NHeaderLinesInVector(vector,
		w->patDisp.inlineHeaders);
    if (lineOffset >= lines)
	lineOffset -= lines;
    else
      return inlineHeaderHeight(w, vector, lineOffset, asTopVector);


    lines = w->patDisp.data->NVectorLinesInVector(vector,
		w->patDisp.scanWrapMargin);
    if (lineOffset >= lines)
	lineOffset -= lines;
    else
	return vectorFieldsHeight(w, vector, lineOffset, asTopVector,hdr1,hdr2,hdr3 ) +
		commentHeight(w, vector, 0, False);

    return commentHeight(w, vector, lineOffset, asTopVector);
}

/** PDVectorXToPos() Translates an X coordinate (column) into a field and
    character position. If constrainToField is not passed as PDFV_ALL_FIELDS,
    the position is calculated relative to that field, rather than the field
    which the position is actually within.

    The parameter posType specifies how to interpret the position:
    CURSOR_POS  means translate the coordinates to the nearest cursor position,
    and CHARACTER_POS means return the position of the character closest to
    (x, y). UNCONSTRAINED_CURSOR_POS means don't limit the position to the end
    of the string, but instead return the hypothetical char. position within
    the field. */
void PDVectorXToPos(PatDispWidget w, int vector, int column,
	int posType, int constrainToField, int *pos, int *field)
{
    int f = 0;
    if (constrainToField == PDFV_ALL_FIELDS) {
	for (f=1; f<N_PAT_HORIZ_FIELDS; f++)
	    if (w->patDisp.fieldBoundaries[f] > column)
		break;
	if (f == N_PAT_HORIZ_FIELDS)
	    f = N_PAT_HORIZ_FIELDS-1;
    } else
	f = PDToHField[constrainToField];
    if (field != NULL)
	*field = HToPDField[f];

    int ascent = 0, descent = 0;
    int char_min_Width = 0, char_max_Width = 0, theight = 0;
    GetTextExtents( w->patDisp.fontStruct, &ascent, &descent,
                    &char_min_Width, &char_max_Width, &theight);

    int left = w->patDisp.fieldBoundaries[f-1] + w->patDisp.marginWidth;
    int cursorBias = overstrike(w, HToPDField[f]) || posType & CHARACTER_POS ?
	    0 : char_min_Width/2;
    *pos = Max(0, (column + cursorBias - left) / char_min_Width +
	    w->patDisp.hScrollPos[f]);
    if (f == HF_VECTOR) {
    	HeaderHandle hdrID = w->patDisp.data->GetSignalHeaderID(vector);
    	HeaderData *hdr = w->patDisp.data->GetHeaderData(hdrID);
	if ( hdr )
	*pos = hdr->VisColToDataCol(*pos);
	else *pos = 0; // added
    }

    if (!(posType & UNCONSTRAINED))
	*pos = Min(*pos, w->patDisp.data->FieldLength(vector, HToPDField[f]));
}

/** PDXYToPos() Translate window coordinates to the nearest (insert cursor
    or character cell) text position, or header column.  In the case of a
    header, *field returns PDFV_HEADER, vector returns the vector on which
    the inline header is displayed (or to which the top header refers) and
    *pos returns the header column or -1 if the click is not in a signal column.
    The function may also return PDFV_NO_FIELD for the field if the position
    is beyond the end of all data.

    The parameter posType specifies how to interpret the position: CURSOR_POS
    means translate the coordinates to the nearest cursor position, and
    CHARACTER_POS means return the position of the character closest to (x, y).
    UNCONSTRAINED_CURSOR_POS means don't limit the position to the end of the
    string, but instead return the hypothetical char. position within the field. */
void PDXYToPos(PatDispWidget w, int xPos, int yPos, int posType,
    	int *vector, int *field, int *pos)
{
    // an out of range yPos would make the algorithm run away
    int nVectors = w->patDisp.data->NVectors();
    if (yPos >= w->core.height) {
	*vector = nVectors-1;
	*field = PDFV_NO_FIELD;
	*pos = 0;
	return;
    }
    if (yPos < w->patDisp.topHeaderHeight) {
	*vector = w->patDisp.topVector;
	*field = PDFV_HEADER;
	if (nVectors == 0)
	    *pos = 0;
	else
    	    PDVectorXToPos(w, w->patDisp.topVector, xPos,
		    UNCONSTRAINED_CHARACTER_POS, PDFV_VECTOR, pos);
	return;
    }

    // Find the vector (v) which contains the position and the y position (y)
    // where it begins
    int topHeaderHeight = w->patDisp.topHeaderHeight;
    int y = topHeaderHeight;
    int topVector = w->patDisp.topVector;
    int lineOffset = w->patDisp.topVectorLine;
    int v = 0;
    for (v=topVector; v < nVectors; v++) {
	int height = vectorHeight(w, v, lineOffset, v==topVector);
	if (y + height > yPos)
	    break;
	y += height;
	lineOffset = 0;
    }
    *vector = v;
    if (v >= nVectors) {    	// yPos is beyond the end of all data
	*field = PDFV_NO_FIELD;
	*pos = 0;
	return;
    }

    // Check comment before vector
    int marginWidth = w->patDisp.marginWidth;
    int marginHeight = w->patDisp.marginHeight;

    int ascent = 0, descent = 0;
    int char_min_Width = 0, char_max_Width = 0, charHeight = 0;
    GetTextExtents(w->patDisp.fontStruct, &ascent, &descent,
                   &char_min_Width, &char_max_Width, &charHeight);

    int cursorBias = overstrike(w, PDFV_COMMENT_BEFORE) ||
	    posType & CHARACTER_POS ? 0 : char_min_Width/2;
    int height = preCommentHeight(w, v, lineOffset, y==topHeaderHeight);
    int lines = w->patDisp.data->NPreCommentLinesInVector(v);
    if (lineOffset >= lines)
	lineOffset -= lines;
    else if (y + height > yPos) {
	*field = PDFV_COMMENT_BEFORE;
	char *string = w->patDisp.data->GetPreCommentString(v);
	*pos = forwardNLines(string, 0, lineOffset +
		Max(0, (yPos - y - marginHeight) / charHeight),
		(xPos+cursorBias-marginWidth) / char_min_Width);
	delete [] string;
	return;
    } else {
	lineOffset = 0;
    	y += height;
    }

    // Check inline header
    height = inlineHeaderHeight(w, v, lineOffset, y==topHeaderHeight);
    lines = w->patDisp.data->NHeaderLinesInVector(v, w->patDisp.inlineHeaders);
    if (lineOffset >= lines)
	lineOffset -= lines;
    else if (y + height > yPos) {
	*field = PDFV_HEADER;
    	PDVectorXToPos(w, v, xPos, UNCONSTRAINED_CHARACTER_POS, PDFV_VECTOR,pos);
	return;
    } else {
	lineOffset = 0;
    	y += height;
    }

    int hdr1 = -1;
    int hdr2 = w->patDisp.data->GetSignalHeaderID( v );
    int hdr3 = -1;
    if ( v > 0 )
      hdr1 = w->patDisp.data->GetSignalHeaderID( v-1 );
    if ( v < w->patDisp.data->NVectors()-1 )
      hdr3 = w->patDisp.data->GetSignalHeaderID( v+1 ); // 149542 added headerids to get to the bottom of scan patterns.

    // Check vector fields
	height = vectorFieldsHeight(w, v, lineOffset, y==topHeaderHeight,   hdr1,hdr2,hdr3 );
    int nSignals = 0, chainLengths[MAX_SCAN_PINS];
    lines = w->patDisp.data->NVectorLinesInVector(v, w->patDisp.scanWrapMargin,
	    &nSignals, chainLengths);
    if (lineOffset >= lines)
	lineOffset -= lines;
    else if (y + height > yPos) {
	PDVectorXToPos(w, v, xPos, posType, PDFV_ALL_FIELDS, pos, field);
	if (*field == PDFV_VECTOR && nSignals != 0) {  // Serial-scan data
	    int nChars = 0;
	    int line = 0;
	    y += marginHeight;
	    for (int s=0; s<nSignals; s++) {
		int chainLines = Max(1,
			(chainLengths[s]-1) / w->patDisp.scanWrapMargin + 1);
		if (lineOffset >= chainLines)
		    lineOffset -= chainLines;
		else {
		    int chainHeight = marginHeight +
			    (chainLines - lineOffset) * charHeight;
		    if (y + chainHeight > yPos) {
			*pos = Min(*pos, w->patDisp.scanWrapMargin-1);
			*pos += nChars + w->patDisp.scanWrapMargin *
				(lineOffset + Max(0, yPos - y) / charHeight);
			*pos = Min(*pos, nChars + chainLengths[s]-1);
			break;
		    } else
			y += chainHeight;
		    lineOffset = 0;
		}
		nChars += chainLengths[s];
	    }
	}
	return;
    } else {
	lineOffset = 0;
    	y += height;
    }

    // Check comment after
    height = commentHeight(w, v, lineOffset, y==topHeaderHeight);
    if (y + height > yPos) {
	*field = PDFV_COMMENT_AFTER;
	char *string = w->patDisp.data->GetPostCommentString(v);
	*pos = forwardNLines(string, 0, lineOffset +
		Max(0, (yPos - y - marginHeight) / charHeight),
		(xPos+cursorBias-marginWidth) / char_min_Width);
	delete [] string;
	return;
    }

    // If this statement is reached, things aren't working right
    //INTERNAL_ERR("Height mismatch in PDXYToPos, yPos %d, y %d\n",yPos,y+height);
    // Yo MarkE, they cant do anything about this... why show it at all?

}

/** PDLineToPos() translates a vector+line+column position into a
    vector+field+character */
int PDLineToPos(PatDispWidget w, int vector, int line, int column, int *field)
{
    // Check if line is in header, if so return PDFV_HEADER, if not
    // subtract header lines from "lines"
    int headerLines = w->patDisp.data->NHeaderLinesInVector(vector,
		w->patDisp.inlineHeaders);
    if (line >= headerLines) {
	line -= headerLines;
    } else {
	*field = PDFV_HEADER;
	return line;
    }

    // If line is in comment before vector, count lines within the field,
    // if not, just subtract lines in the pre-comment field from "lines"

    int ascent = 0, descent = 0;
    int char_min_Width = 0, char_max_Width = 0, charHeight = 0;
    GetTextExtents(w->patDisp.fontStruct, &ascent, &descent,
                   &char_min_Width, &char_max_Width, &charHeight);

    int marginWidth = w->patDisp.marginWidth;
    char *string = NULL;
    int pos = 0;
    int preCommentLines = w->patDisp.data->NPreCommentLinesInVector(vector);
    if (line >= preCommentLines) {
	line -= preCommentLines;
    } else {
	*field = PDFV_COMMENT_BEFORE;
    	string = w->patDisp.data->GetPreCommentString(vector);
	pos = forwardNLines(string, 0, line, (column-marginWidth) / char_min_Width);
	delete [] string;
	return pos;
    }

    // If line is in vector field, find which horizontal field "column"
    // implies, and return a position in that field
    int nSignals = 0, chainLengths[MAX_SCAN_PINS];
    int vectorLines = w->patDisp.data->NVectorLinesInVector(vector,
	    w->patDisp.scanWrapMargin, &nSignals, chainLengths);
    if (line >= vectorLines) {
	line -= vectorLines;
    } else {
	PDVectorXToPos(w, vector, column, CURSOR_POS, PDFV_ALL_FIELDS,
		&pos, field);
	// Only the vector field of scan data has anything beyond line 0
	if (line > 0) {
	    PDVectorXToPos(w, vector, column, CURSOR_POS, PDFV_VECTOR,
		    &pos, field);
	    pos = Max(w->patDisp.hScrollPos[HF_VECTOR],
		    Min(pos, w->patDisp.hScrollPos[HF_VECTOR] +
		    (w->patDisp.fieldBoundaries[HF_VECTOR] - 2*marginWidth -
		    w->patDisp.fieldBoundaries[HF_VECTOR-1]) / char_min_Width - 1));
	}
	if (*field == PDFV_VECTOR) {
    	    HeaderData *hdr = w->patDisp.data->GetHeaderData(
		    w->patDisp.data->GetSignalHeaderID(vector));

	    if (hdr==NULL) return 0; // dont draw without header

	    if ( hdr->IsScanHeader()) {
		int sigStart = 0;
		int s=0;
		for ( s=0; s<nSignals && s<MAX_SCAN_PINS; s++) {
		    int chainLines = Max(1,
			    (chainLengths[s]-1)/w->patDisp.scanWrapMargin + 1);
		    if (line < chainLines)
			break;
		    sigStart += chainLengths[s];
		    line -= chainLines;
		}
		pos = Min(pos, w->patDisp.scanWrapMargin-1);
		pos += sigStart + line * w->patDisp.scanWrapMargin;
		if (s < nSignals && s<MAX_SCAN_PINS)
		    return Min(pos, sigStart + chainLengths[s]-1);
		return pos;
	    }
	}
	return pos;
    }

    // Line must be in full width comment after vector, count lines down and
    // columns across to the corresponding string position
    *field = PDFV_COMMENT_AFTER;
    string = w->patDisp.data->GetPostCommentString(vector);
    if (string[0] == '\0') {
	AlertStatus ( "Bad line count" ); // INTERNAL_ERR("Bad line count");
	*field = PDFV_VECTOR;
	return 0;
    }
    pos = forwardNLines(string, 0, line, (column - marginWidth) / char_min_Width);
    delete [] string;
    return pos;
}

/** PDPosToLine() translates a vector+field+character position into a
    vector+lineNumber+column (column in this case, being pixel-x position) */
int PDPosToLine(PatDispWidget w, int vector, int field, int pos,
	int *column)
{
    int ascent = 0, descent = 0;
    int char_min_Width = 0, char_max_Width = 0, theight = 0;
    GetTextExtents(w->patDisp.fontStruct, &ascent, &descent,
                   &char_min_Width, &char_max_Width, &theight);

    int marginWidth = w->patDisp.marginWidth;
    int lines = 0;
    int headerLines = w->patDisp.data->NHeaderLinesInVector(vector,
		w->patDisp.inlineHeaders);
    if (headerLines > 0) {
	if (field == PDFV_HEADER) {
	    *column = 0;
	    return 0;
	} else
	    lines += headerLines;
    }
    char *string = NULL;
    int preCommentLines = w->patDisp.data->NPreCommentLinesInVector(vector);
    if (preCommentLines > 0) {
	if (field == PDFV_COMMENT_BEFORE) {
    	    string = w->patDisp.data->GetPreCommentString(vector);
	    lines += countLinesUntil(string, pos);
	    *column = marginWidth + (pos-startOfLine(string, pos)) * char_min_Width;
	    delete [] string;
	    return lines;
	} else
	    lines += preCommentLines;
    }
    int nSignals = 0, chainLengths[MAX_SCAN_PINS];
    int vectorLines = w->patDisp.data->NVectorLinesInVector(vector,
	    w->patDisp.scanWrapMargin, &nSignals, chainLengths);
    if (field == PDFV_VECTOR) {
	int left = w->patDisp.fieldBoundaries[PDToHField[field]-1];
    	HeaderData *hdr = w->patDisp.data->GetHeaderData(
		w->patDisp.data->GetSignalHeaderID(vector));

	if (hdr==NULL) return 0; // dont draw without header

	if ( hdr->IsScanHeader()) {
	    int line = 0;
	    int sigStart = 0;
	    for (int s=0; s<nSignals && s<MAX_SCAN_PINS; s++) {
		if (pos < sigStart + chainLengths[s])
		    break;
		sigStart += chainLengths[s];
		line += Max(1,
			(chainLengths[s]-1)/w->patDisp.scanWrapMargin + 1);
	    }
	    *column = left + marginWidth + char_min_Width *
		    (((pos - sigStart) % w->patDisp.scanWrapMargin) -
		    w->patDisp.hScrollPos[PDToHField[field]]);
	    return lines + line + (pos - sigStart) / w->patDisp.scanWrapMargin;
	}
	*column = left + marginWidth + char_min_Width * (hdr->DataColToVisCol(pos) -
		w->patDisp.hScrollPos[PDToHField[field]]);
	return lines;
    } else if (field != PDFV_COMMENT_AFTER) {
	int left = w->patDisp.fieldBoundaries[PDToHField[field]-1];
        *column = left + marginWidth +
	    	char_min_Width * (pos - w->patDisp.hScrollPos[PDToHField[field]]);
        return lines;
    } else
	lines += vectorLines;
    string = w->patDisp.data->GetPostCommentString(vector);
    lines += countLinesUntil(string, pos);
    *column = marginWidth + (pos - startOfLine(string, pos)) * char_min_Width;
    delete [] string;
    return lines;
}

/** PDFitLineAtBottom() Finds the top vector and line which place a
    particular line in the last fully-visible line of the widget */
void PDFitLineAtBottom(PatDispWidget w, int vector, int line,
	int *topVector, int *topLine)
{
    // Add vector heights from the last vector back until one exceeds
    // available space.  Begin with a height deficit of the part of the
    // bottom vector which should be below the bottom of the widget
    int maxHeight = w->core.height - w->patDisp.topHeaderHeight;
    int height = - vectorHeight(w, vector, line + 1, False);
    int heightBelowTopVector = 0;
    int v = 0;
    for ( v=vector; v>=0; v--) {
	heightBelowTopVector = height;
	height += vectorHeight(w, v, 0, False);
	if (height >= maxHeight || v == 0)
	    break;
    }

    // Find the maximum allowable height for the top vector from the maximum
    // allowable height for the window content
    maxHeight -= heightBelowTopVector;

    // Find the line offset into the first vector necessary to make
    // everything fit into the display area available
    *topVector = v;
    int ascent = 0, descent = 0;
    int char_min_Width = 0, char_max_Width = 0, minLineSpacing = 0;
    GetTextExtents(w->patDisp.fontStruct, &ascent, &descent,
                   &char_min_Width, &char_max_Width, &minLineSpacing);

    int nLinesInTopVector = w->patDisp.data->NLinesInVector(v,
	    w->patDisp.inlineHeaders, w->patDisp.scanWrapMargin);
    int startLineOffset = Max(0, nLinesInTopVector - maxHeight/minLineSpacing);
    for (int i=startLineOffset; i < nLinesInTopVector; i++) {
	if (vectorHeight(w, v, i, True) < maxHeight) {
	    *topLine = i;
	    *topVector = v;
  TR_DEBUG5(PATTERN_TOOL, BIT_19, 0, "PDFitLineAtBottom1 (%X, %d,%d,  %d,%d) ",
	    w, vector, line, *topVector, *topLine);
	    return;
	}
    }

    // If the last vector didn't fit, use the next one in it's entirety
    *topLine = 0;
    *topVector = Max(0, v+1);
  TR_DEBUG5(PATTERN_TOOL, BIT_19, 0, "PDFitLineAtBottom2 (%X, %d,%d,  %d,%d) ",
	    w, vector, line, *topVector, *topLine);
}

/** PDHiddenField() If a horizontal field's width is set to 0, it is
    considered to be  hidden from view.  Hidden fields should not be
    drawn into, and their horizontal dividers should no longer be
    individually, draggable, though their field boundaries continue
    to track with the visible fields, so that adjacent fields will
    read them properly. */
int PDHiddenField(PatDispWidget w, int field)
{
    if (field == 0)
	return w->patDisp.fieldBoundaries[0] == 0;
    return w->patDisp.fieldBoundaries[field-1] ==
	    w->patDisp.fieldBoundaries[field];
}

/** pixelHeightBetween() Measure the distance in pixels between
    two vector + line positions.  If <toVector, toLine> comes first,
    return a negative height. */
static int pixelHeightBetween(PatDispWidget w, int topVector, int topLine,
	int bottomVector, int bottomLine, int topIsTopField, int botIsTopField)
{
    int yOffset = 0;
    if (topVector == bottomVector)
    	yOffset = vectorHeight(w, topVector, topLine, topIsTopField) -
	        vectorHeight(w, bottomVector, bottomLine, botIsTopField);
    else {
	yOffset = vectorHeight(w, topVector, topLine, topIsTopField);
	for (int v=topVector+1; v < bottomVector; v++)
	    yOffset += vectorHeight(w, v, 0, False);
	yOffset += bottomLine == 0 ? 0 :
		vectorHeight(w, bottomVector, 0, False) -
		vectorHeight(w, bottomVector, bottomLine, botIsTopField);
    }
    return yOffset;
}

/** setUpGC() The GC convention in this widget is to leave the GC in a
    standard state, except for foreground color and clipping, which
    should never be assumed. Use this routine to set both. */
static void setUpGC(PatDispWidget w, Pixel foreground, int clipX, int clipY,
	int clipWidth, int clipHeight)
{
    XSetForeground(XtDisplay((Widget)w), w->patDisp.gc, foreground);
    setClip(w, clipX, clipY, clipWidth, clipHeight);
}

/** setClip() Set rectangular clipping in a GC */
static void setClip(PatDispWidget w, int clipX, int clipY, int clipWidth,
	int clipHeight)
{
    XRectangle clipRect;
    clipRect.x = clipX;
    clipRect.y = clipY;
    clipRect.width = Max(0, Min(w->core.width, clipWidth));
    clipRect.height = Max(0, Min(w->core.height, clipHeight));
    XSetClipRectangles(XtDisplay((Widget)w), w->patDisp.gc, 0, 0, &clipRect,
	    1, Unsorted);
}

/** forwardNLines() Finds the position in a string which is nLines forward
    of fromPos and toCol characters from the start of the line.  A line
    count of zero only returns a correct result when fromPos is at a line
    start (it will not search backward from fromPos to find the real line start). */
static int forwardNLines(const char *string, int fromPos, int nLines, int toCol)
{
    const char *c = &string[fromPos];
    for (; *c != '\0' && nLines > 0; c++) {
	if (*c == '\n') {
	    nLines--;
	}
    }
    for (; *c != '\0' && *c != '\n'; c++)
	if (toCol-- <= 0)
	    break;
    return c-string;
}

/** countLinesUntil() Counts the number of newlines in a null terminated
    string from the beginning up to but not including endPos */
static int countLinesUntil(const char *string, int endPos)
{
    int lines = 0;
    const char *c=string;
    for (int i=0; *c !='\0' && i < endPos; c++, i++)
	if (*c == '\n')
	    lines++;
    return lines;
}

/** overstrike() Returns the overstrike setting for a given field
    (overstrike is set independently for vector fields vs. all other
    fields). */
static inline int overstrike(PatDispWidget w, int field)
{
  if (field == PDFV_VECTOR)
    return w->patDisp.vecOverstrike;
  else if (field == PDFV_SYNC || field == PDFV_DSP )
    return w->patDisp.vecOverstrike;

  return w->patDisp.overstrike;
}

/** startOfLine() Finds the beginning of a line (the next character
    after the first newline back from "pos", or the beginning of the
    string if no newlines are found). */
static int startOfLine(const char *string, int pos)
{
    for (int i=pos-1; i>=0; i--)
	if (string[i] == '\n')
	    return i + 1;
    return 0;
}

