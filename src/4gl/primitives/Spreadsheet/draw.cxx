////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2001 by LTX,                 //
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
//    spreadsheet.cxx for the details.  -- Mark
//
// This file contains the screen drawing code for the spreadsheet widget.
// Part of class  _SpreadsheetRec declared in spreadsheetP.hxx.
//
#include <stdio.h>
#include <stdlib.h>
#include <Xm/Xm.h>
#include <Xm/DrawP.h>
#include <Xm/TextP.h>
#include "spreadsheetP.hxx"
#include  <X11/cursorfont.h>

static void drawThickRectangle(Display *display, GC gc, Window window,
	int thickness, int left, int top, int width, int height);
static void drawDashedLine(Display *display, Window window, GC gc,
	int x1, int y1, int x2, int y2);
inline int max(int a, int b) { return a >= b ? a : b; }
inline int min(int a, int b) { return a <= b ? a : b; }

// Bitmaps and masks for cursors - now inlined 4-2-02 VG

//include "cellSelect.bm"
#define cellSelect_width 16
#define cellSelect_height 16
#define cellSelect_x_hot 7
#define cellSelect_y_hot 7
// c++0x and higher do not allow narrowing conversion (from int to char) in {}
// cast to char explicitly instead
static char cellSelect_bits[] = {
   char(0x00), char(0x00), char(0xe0), char(0x03), char(0x20), char(0x06), char(0x20), char(0x06), char(0x20), char(0x06), char(0x3e), char(0x3e),
   char(0x02), char(0x60), char(0x02), char(0x60), char(0x02), char(0x60), char(0x3e), char(0x7e), char(0x3c), char(0x7e), char(0x20), char(0x06),
   char(0x20), char(0x06), char(0xe0), char(0x07), char(0xc0), char(0x07), char(0x00), char(0x00)};

//include "cellSelectMask.bm"
#define cellSelectMask_width 16
#define cellSelectMask_height 16
static char cellSelectMask_bits[] = {
   char(0xe0), char(0x01), char(0xf0), char(0x03), char(0xf0), char(0x07), char(0xf0), char(0x07), char(0xfe), char(0x1f), char(0xff), char(0x3f),
   char(0xff), char(0x7f), char(0xff), char(0x7f), char(0xff), char(0x7f), char(0xfe), char(0x7f), char(0xfc), char(0x7f), char(0xf0), char(0x07),
   char(0xf0), char(0x07), char(0xe0), char(0x07), char(0xc0), char(0x07), char(0x00), char(0x00)};

//include "hDivide.bm"
#define hDivide_width 16
#define hDivide_height 16
#define hDivide_x_hot 7
#define hDivide_y_hot 7
static char hDivide_bits[] = {
   char(0x00), char(0x00), char(0x80), char(0x01), char(0x80), char(0x01), char(0x80), char(0x01), char(0x88), char(0x11), char(0x8c), char(0x31),
   char(0x86), char(0x61), char(0xbf), char(0xfd), char(0xbf), char(0xfd), char(0x86), char(0x61), char(0x8c), char(0x31), char(0x88), char(0x11),
   char(0x80), char(0x01), char(0x80), char(0x01), char(0x80), char(0x01), char(0x00), char(0x00)};

//include "hDivideMask.bm"
#define hDivideMask_width 16
#define hDivideMask_height 16
static char hDivideMask_bits[] = {
   char(0x80), char(0x01), char(0xc0), char(0x03), char(0xc0), char(0x03), char(0xc8), char(0x13), char(0xcc), char(0x33), char(0xce), char(0x73),
   char(0xff), char(0xff), char(0xff), char(0xff), char(0xff), char(0xff), char(0xff), char(0xff), char(0xce), char(0x73), char(0xcc), char(0x33),
   char(0xc8), char(0x13), char(0xc0), char(0x03), char(0xc0), char(0x03), char(0x80), char(0x01)};

//include "vDivide.bm"
#define vDivide_width 16
#define vDivide_height 16
#define vDivide_x_hot 7
#define vDivide_y_hot 7
static char vDivide_bits[] = {
   char(0x80), char(0x01), char(0xc0), char(0x03), char(0xe0), char(0x07), char(0xb0), char(0x0d), char(0x80), char(0x01), char(0x80), char(0x01),
   char(0x00), char(0x00), char(0xfe), char(0x7f), char(0xfe), char(0x7f), char(0x00), char(0x00), char(0x80), char(0x01), char(0x80), char(0x01),
   char(0xb0), char(0x0d), char(0xe0), char(0x07), char(0xc0), char(0x03), char(0x80), char(0x01)};

//include "vDivideMask.bm"
#define vDivideMask_width 16
#define vDivideMask_height 16
static char vDivideMask_bits[] = {
   char(0xc0), char(0x03), char(0xe0), char(0x07), char(0xf0), char(0x0f), char(0xf8), char(0x1f), char(0xc0), char(0x03), char(0xc0), char(0x03),
   char(0xfe), char(0x7f), char(0xff), char(0xff), char(0xff), char(0xff), char(0xfe), char(0x7f), char(0xc0), char(0x03), char(0xc0), char(0x03),
   char(0xf8), char(0x1f), char(0xf0), char(0x0f), char(0xe0), char(0x07), char(0xc0), char(0x03)};

//include "rowDrag.bm"
#define rowDrag_width 16
#define rowDrag_height 16
#define rowDrag_x_hot 7
#define rowDrag_y_hot 7
static char rowDrag_bits[] = {
   char(0x80), char(0x01), char(0xc0), char(0x03), char(0xa0), char(0x05), char(0x80), char(0x01), char(0x80), char(0x01), char(0x00), char(0x00),
   char(0xfe), char(0x7f), char(0x22), char(0x44), char(0x22), char(0x44), char(0xfe), char(0x7f), char(0x00), char(0x00), char(0x80), char(0x01),
   char(0x80), char(0x01), char(0xa0), char(0x05), char(0xc0), char(0x03), char(0x80), char(0x01)};

//include "rowDragMask.bm"
#define rowDragMask_width 16
#define rowDragMask_height 16
static char rowDragMask_bits[] = {
   char(0xc0), char(0x01), char(0xe0), char(0x03), char(0xe0), char(0x07), char(0xc0), char(0x01), char(0xc0), char(0x01), char(0xff), char(0x3f),
   char(0xff), char(0x7f), char(0x33), char(0x66), char(0xff), char(0x7f), char(0xfe), char(0x7f), char(0x80), char(0x00), char(0xc0), char(0x01),
   char(0xc0), char(0x05), char(0xe0), char(0x07), char(0xc0), char(0x03), char(0x80), char(0x01)};

//include "colDrag.bm"
#define colDrag_width 16
#define colDrag_height 16
#define colDrag_x_hot 7
#define colDrag_y_hot 7
static char colDrag_bits[] = {
   char(0x00), char(0x00), char(0xc0), char(0x03), char(0x40), char(0x02), char(0x40), char(0x02), char(0x40), char(0x02), char(0xc4), char(0x23),
   char(0x42), char(0x42), char(0x5f), char(0xfa), char(0x5f), char(0xfa), char(0x42), char(0x42), char(0xc4), char(0x23), char(0x40), char(0x02),
   char(0x40), char(0x02), char(0x40), char(0x02), char(0xc0), char(0x03), char(0x00), char(0x00)};

//include "colDragMask.bm"
#define colDragMask_width 16
#define colDragMask_height 16
static char colDragMask_bits[] = {
   char(0x80), char(0x07), char(0xc0), char(0x07), char(0xc0), char(0x06), char(0xc0), char(0x06), char(0xc0), char(0x07), char(0xc4), char(0x67),
   char(0xde), char(0xfe), char(0xff), char(0xfe), char(0xdf), char(0xfe), char(0xc6), char(0x67), char(0xcc), char(0x27), char(0xc0), char(0x06),
   char(0xc0), char(0x06), char(0xc0), char(0x07), char(0xc0), char(0x03), char(0x00), char(0x00)};

//include "ibeam.bm"
#define ibeam_width 16
#define ibeam_height 16
#define ibeam_x_hot 7
#define ibeam_y_hot 7
static char ibeam_bits[] = {
   char(0x00), char(0x00), char(0xe0), char(0x03), char(0x80), char(0x00), char(0x80), char(0x00), char(0x80), char(0x00), char(0x80), char(0x00),
   char(0x80), char(0x00), char(0x80), char(0x00), char(0x80), char(0x00), char(0x80), char(0x00), char(0x80), char(0x00), char(0x80), char(0x00),
   char(0x80), char(0x00), char(0x80), char(0x00), char(0xe0), char(0x03), char(0x00), char(0x00)};

//include "ibeamMask.bm"
#define ibeamMask_width 16
#define ibeamMask_height 16
#define ibeamMask_x_hot 7
#define ibeamMask_y_hot 7
static char ibeamMask_bits[] = {
   char(0xe0), char(0x03), char(0xf0), char(0x07), char(0xe0), char(0x03), char(0xc0), char(0x01), char(0xc0), char(0x01), char(0xc0), char(0x01),
   char(0xc0), char(0x01), char(0xc0), char(0x01), char(0xc0), char(0x01), char(0xc0), char(0x01), char(0xc0), char(0x01), char(0xc0), char(0x01),
   char(0xc0), char(0x01), char(0xe0), char(0x03), char(0xf0), char(0x07), char(0xe0), char(0x03)};

//include "arrow.bm"
#define arrow_width 16
#define arrow_height 16
#define arrow_x_hot 1
#define arrow_y_hot 1
static char arrow_bits[] = {
   char(0x00), char(0x00), char(0x02), char(0x00), char(0x06), char(0x00), char(0x0e), char(0x00), char(0x1e), char(0x00), char(0x3e), char(0x00),
   char(0x7e), char(0x00), char(0xfe), char(0x00), char(0xfe), char(0x01), char(0x7e), char(0x00), char(0x3e), char(0x00), char(0x72), char(0x00),
   char(0x60), char(0x00), char(0xe0), char(0x00), char(0x40), char(0x00), char(0x00), char(0x00)};

//include "arrowMask.bm"
#define arrowMask_width 16
#define arrowMask_height 16
static char arrowMask_bits[] = {
   char(0x03), char(0x00), char(0x07), char(0x00), char(0x0f), char(0x00), char(0x1f), char(0x00), char(0x3f), char(0x00), char(0x7f), char(0x00),
   char(0xff), char(0x00), char(0xff), char(0x01), char(0xff), char(0x03), char(0xff), char(0x01), char(0x7f), char(0x00), char(0xff), char(0x00),
   char(0xf3), char(0x00), char(0xe0), char(0x01), char(0xe0), char(0x00), char(0x40), char(0x00)};

    
//
// Draw the Motif shadows in the shadow area of the widget.
//
void  _SpreadsheetRec::drawShadows()
{
    if (primitive.shadow_thickness > 0) {
    	_XmDrawShadows(XtDisplay(this), XtWindow(this),
		primitive.bottom_shadow_GC, primitive.top_shadow_GC,
		primitive.highlight_thickness, primitive.highlight_thickness,
                core.width - 2 * primitive.highlight_thickness,
                core.height - 2 * primitive.highlight_thickness,
		primitive.shadow_thickness, 0);
    }
}

//
// Draw Motif highlight
//
void  _SpreadsheetRec::drawHighlight()
{
    if (primitive.highlighted) {
	_XmDrawSimpleHighlight(XtDisplay(this), XtWindow(this),
		primitive.highlight_GC, 0, 0, core.width,
		core.height, primitive.highlight_thickness);
    } else {
	_XmClearBorder(XtDisplay(this), XtWindow(this), 0, 0, core.width,
		core.height, primitive.highlight_thickness);
    }
}

//
// while implementing a dialog w/ a sheet for a report view list,
// 
void _SpreadsheetRec::enableListMode(Boolean value)  
{
  m_listMode = value; 
}
Boolean _SpreadsheetRec::doListMode()
{
  return m_listMode;
}

void _SpreadsheetRec::drawListCell(int row, int col, int fromChar, int toChar)
{
  // Don't draw if interface is not specified, window isn't realized, or
   // there's no data to draw
   if (XtWindow(this) == 0 || m_io == NULL || !doListMode())
     return;

   // Find the screen location and clipping boundaries of the cell
    int left, top, right, bottom, topClip, leftClip, rightClip, bottomClip;
    int sepWidth, sepHeight;
    if (!locateCell(row, col, &left, &top, &right, &bottom, &leftClip, &topClip,
      &rightClip, &bottomClip, &sepWidth, &sepHeight))
  return;

    // If the cell is hidden, it will have 0 width or 0 height
    if (left == right || top == bottom)
  return;

    // Get the style in which to draw
    SHStyleData style;
    getStyle(row, col, &style);
    Pixel bgColor = style.background;

    // Get the string to display, and its position in the cell
    char *string = NULL;
    XFontStruct *fs = NULL;
    int textStart, textEnd, textLeft, textRight, textTop, textBottom;
    getCellTextData(row, col, &string, &fs, &textStart, &textEnd,
	    &textLeft, &textTop, &textRight, &textBottom);

    // Set clipping to whole cell, modulo clipping at the edge of the window
    // and at the scroll boundaries
    XRectangle clipRect;
    clipRect.x = max(left, leftClip);
    clipRect.y = max(top, topClip);

    clipRect.width = min(right + max(sepWidth, 1), rightClip) - clipRect.x;
    clipRect.height = min(bottom + max(sepHeight, 1), bottomClip) - clipRect.y;
    Display *display = XtDisplay(this);
    XSetClipRectangles(display, m_gc, 0, 0, &clipRect, 1, Unsorted);
    XSetClipRectangles(display, m_gc1, 0, 0, &clipRect, 1, Unsorted);
    
    Window window = XtWindow(this);

    // Draw cell selection outline and margin area of cell (if selection
    // outline is not turned on, just increase thickness of margin)
    int width = right - left;
    int height = bottom - top;
    if (fromChar == -1) {
      if(style.flags & SH_HEADING_SHADOWS) {
        XSetForeground(display, m_gc, style.topShadowColor);
        XSetForeground(display, m_gc1, style.bottomShadowColor);
  
        _XmDrawShadows(display, window, m_gc, m_gc1, left, top,
                       right - left, bottom - top, m_highlightWidth, 0);
        XSetForeground(display, m_gc, bgColor);
        drawThickRectangle(display, m_gc, window, getMarginWidth(),
                           left + m_highlightWidth, top + m_highlightWidth, width -
                           2*getMarginWidth() - 1, height - 2*getMarginWidth() - 1);
      }
      else {
        XSetForeground(display, m_gc, bgColor);
        drawThickRectangle(display, m_gc, window, m_highlightWidth +
                           getMarginWidth(), left, top, width-1, height-1);
      }
    }
    int cellMargin = m_highlightWidth + getMarginWidth();
    // If this is graphics cell, let the interface class draw it
    if (style.displayMode == SH_GRAPHICS_MODE ||
        style.displayMode == SH_MIXED_MODE) {
      if (fromChar == -1) {
  	    int minX = max(left + cellMargin, leftClip);
  	    int minY = max(top + cellMargin, topClip);
  	    int maxX = min(right - cellMargin + 1, rightClip);
  	    int maxY = min(bottom - cellMargin + 1, bottomClip);
  	    if (style.displayMode == SH_MIXED_MODE)
          clipAroundRect(display, m_gc, minX, minY, maxX, maxY,textLeft, textTop, textRight, textBottom);
	    else
        clip(display, m_gc, minX, minY, maxX, maxY);

  	    if (style.flags & SH_BLANK_GRAPHICS) {
          XSetForeground(display, m_gc, bgColor);
      		XFillRectangle(display, window, m_gc, clipRect.x, clipRect.y,
                         clipRect.width, clipRect.height);
  	    }
      }
  	}

    // Set font, forground, and clipping at the edges of the cell (these
    // are constant both for selected and unselected parts of the string
    clip(display, m_gc, max(textLeft, leftClip), max(textTop, topClip),
	    min(textRight, rightClip),  min(textBottom, bottomClip));
    XSetFont(display, m_gc, fs->fid);
    XSetForeground(display, m_gc, style.foreground);
    
    // Positioning the text vertically within the text rectangle
    int textTopExtent, textBottomExtent;
    int textHeight = fs->ascent + fs->descent;
    if (style.textVertAlign == SH_CENTER_ALIGN) {
	textTopExtent = textTop + (textBottom - textTop - textHeight) / 2;
	textBottomExtent = textTopExtent + textHeight;
    } else if (style.textVertAlign == SH_TOP_ALIGN) {
	textTopExtent = textTop;
	textBottomExtent = textTop + textHeight;
    } else { // SH_BOTTOM_ALIGN
    	textTopExtent = textBottom - textHeight;
	textBottomExtent = textBottom;
    }
    int baseline = textBottomExtent - fs->descent;
    
    // Draw the string (in three parts, if necessary, since the selected part
    // has to be drawn in the selection color)
    int s1Start = fromChar == -1 ? 0 : fromChar;
    int s2Start, s3Start;
    int stringLen = strlen(string);

    s2Start = s3Start = s1Start;
    int s3End = min(toChar, stringLen);
    if(s1Start  < s2Start) {
      XSetBackground(display, m_gc, bgColor);
      XDrawImageString(display, window, m_gc, textStart + XTextWidth(fs,
                                                                     string, s1Start), baseline, string+s1Start, s2Start-s1Start);
    }
    if(s2Start < s3Start) {
      XSetBackground(display, m_gc, m_selectPixel);
      XDrawImageString(display, window, m_gc, textStart + XTextWidth(fs,
                                                                     string, s2Start), baseline, string+s2Start, s3Start-s2Start);
    }
    if(s3Start < s3End) {
      XSetBackground(display, m_gc, bgColor);
      XDrawImageString(display, window, m_gc, textStart + XTextWidth(fs,
                                                                     string, s3Start), baseline, string+s3Start, s3End-s3Start);
    }

    // Fill the areas around the text with blank space
    XSetForeground(display, m_gc, bgColor);
    if(fromChar == -1 && textTop < textTopExtent) // above
      XFillRectangle(display, window, m_gc, textLeft, textTop,
                     textRight - textLeft, textTopExtent - textTop);
    if(textEnd < textRight && s3End == stringLen) // after
      XFillRectangle(display, window, m_gc, textEnd, textTopExtent,
                     textRight - textEnd, textBottomExtent - textTopExtent);
    if(textLeft < textStart && s1Start == 0) // before
      XFillRectangle(display, window, m_gc, textLeft, textTopExtent,
                     textStart - textLeft, textBottomExtent - textTopExtent);
    if(fromChar == -1 && textBottomExtent < textBottom)
      XFillRectangle(display, window, m_gc, textLeft, textBottomExtent,
                     textRight - textLeft, textBottom - textBottomExtent);

    delete [] string;
}

//
// Draw the complete contents of a cell including highlighting and
// bottom and left separating grid lines.  fromChar and toChar are
// optional and restrict drawing to the text content of the cell
// and the characters between fromCell and ToCell (not inclusive of
// toCell).  fromCell must either be -1 (draw whole cell), or a valid
// character position withing the cell's string.  toCel may be set
// to a position beyond the end of the string to mean "draw to end".
// 
void _SpreadsheetRec::drawCell(int row, int col, int fromChar, int toChar)
{
    // Don't draw if interface is not specified, window isn't realized, or
    // there's no data to draw
    if (XtWindow(this) == 0 || m_io == NULL)
    	return;

    // added to be of minimal impact to existing sheets
    if(doListMode())
    {
	    m_io->DrawCell(row-1, col-1);

  //    drawListCell(row, col, fromChar, toChar);
      return;
    }

    // Find the screen location and clipping boundaries of the cell
    int left, top, right, bottom, topClip, leftClip, rightClip, bottomClip;
    int sepWidth, sepHeight;
    if (!locateCell(row, col, &left, &top, &right, &bottom, &leftClip, &topClip,
	    &rightClip, &bottomClip, &sepWidth, &sepHeight))
	return;
    
    // If the cell is hidden, it will have 0 width or 0 height
    if (left == right || top == bottom)
	return;
    
//    printf("cell %d,%d in bounds, left %d, top %d, right %d, bottom %d\n",
//	  row, col, left, top, right, bottom);
    
    // Get the style in which to draw
    SHStyleData style;
    getStyle(row, col, &style);
    Pixel bgColor = isSelected(row, col, &style) ? m_selectPixel :
	    style.background;
   
    // Set clipping to whole cell, modulo clipping at the edge of the window
    // and at the scroll boundaries
    XRectangle clipRect;
    clipRect.x = max(left, leftClip);
    clipRect.y = max(top, topClip);

    clipRect.width = min(right + max(sepWidth, 1), rightClip) - clipRect.x;
    clipRect.height = min(bottom + max(sepHeight, 1), bottomClip) - clipRect.y;
    Display *display = XtDisplay(this);
    XSetClipRectangles(display, m_gc, 0, 0, &clipRect, 1, Unsorted);
    XSetClipRectangles(display, m_gc1, 0, 0, &clipRect, 1, Unsorted);
    
    // Draw the right and bottom grid lines
    Window window = XtWindow(this);
    if (fromChar == -1) {
	if (row == m_dragMoveTargetRow || col == m_dragMoveTargetCol)
	    XSetBackground(display, m_gc, WhitePixelOfScreen(
		    DefaultScreenOfDisplay(display)));
	Pixel bottomFG = sepHeight > 0 ? m_separatorPixel : m_gridPixel;
	Pixel rightFG = sepWidth > 0 ? m_separatorPixel : m_gridPixel;
	if (row == m_dragMoveTargetRow)
	    bottomFG = BlackPixelOfScreen(DefaultScreenOfDisplay(display));
	else if (col == m_dragMoveTargetCol)
	    rightFG = BlackPixelOfScreen(DefaultScreenOfDisplay(display));
	else if (isEntryCell(row, col) &&
	    	(primitive.highlighted || m_highlightUnfocused))
	    bottomFG = rightFG = m_entryHighlightPixel;
	XSetForeground(display, m_gc, bottomFG);
	if (row == m_dragMoveTargetRow)
	    drawDashedLine(display, window, m_gc, left, bottom, right, bottom);
	else
	    XDrawLine(display, window, m_gc, left, bottom, right, bottom);
	if (bottomFG != rightFG)
	    XSetForeground(display, m_gc, rightFG);
	if (col == m_dragMoveTargetCol)
	    drawDashedLine(display, window, m_gc, right, top, right, bottom);
	else
	    XDrawLine(display, window, m_gc, right, top, right, bottom);
	if (sepHeight > 0) {
	    XSetForeground(display, m_gc, m_separatorPixel);
	    XFillRectangle(display, window, m_gc, left, bottom + 1,
		    right + max(sepWidth, 1) - left, getSeparatorWidth() - 1);
	}
	if (sepWidth > 0) {
	    XSetForeground(display, m_gc, m_separatorPixel);
	    XFillRectangle(display, window, m_gc, right + 1, top,
		    getSeparatorWidth() - 1, max(sepHeight, 1) - top);
	}
    }
    
    // Draw cell selection outline and margin area of cell (if selection
    // outline is not turned on, just increase thickness of margin)
    int width = right - left;
    int height = bottom - top;
    if (fromChar == -1) {
	if (style.flags & SH_HEADING_SHADOWS) {
	    XSetForeground(display, m_gc, style.topShadowColor);
	    XSetForeground(display, m_gc1, style.bottomShadowColor);
	    Boolean invertShadows;
	    if (style.flags & SH_TRACK_SELECTION &&
	    	    inRowOrColOfSel(row, col, &invertShadows)) {
		if (invertShadows)
		    _XmDrawShadows(display, window, m_gc1, m_gc, left, top,
			    right - left, bottom - top,
			    m_highlightWidth + getMarginWidth(), 0);
		else
		    _XmDrawShadows(display, window, m_gc, m_gc1, left, top,
			    right - left, bottom - top,
			    m_highlightWidth + getMarginWidth(), 0);
	    } else {
		_XmDrawShadows(display, window, m_gc, m_gc1, left, top,
			right - left, bottom - top, m_highlightWidth, 0);
		XSetForeground(display, m_gc, bgColor);
		drawThickRectangle(display, m_gc, window, getMarginWidth(),
			left + m_highlightWidth, top + m_highlightWidth, width -
			2*getMarginWidth() - 1, height - 2*getMarginWidth() - 1);
	    }
    	} else if (isEntryCell(row, col)) {
	    XSetForeground(display, m_gc, primitive.highlighted ||
		    m_highlightUnfocused ? m_entryHighlightPixel : m_gridPixel);
	    drawThickRectangle(display, m_gc, window, m_highlightWidth,
		    left, top, width-1, height-1);
	    XSetForeground(display, m_gc, bgColor);
	    drawThickRectangle(display, m_gc, window, getMarginWidth(),
		    left + m_highlightWidth, top + m_highlightWidth,
		    width - 2*m_highlightWidth - 1,
		    height - 2*m_highlightWidth - 1);
	} else if (style.flags & SH_BORDER_MARK) {
	    XSetForeground(display, m_gc, style.borderMarkColor);
	    drawThickRectangle(display, m_gc, window, m_highlightWidth,
		    left, top, width-1, height-1);
	    XSetForeground(display, m_gc, bgColor);
	    drawThickRectangle(display, m_gc, window, getMarginWidth(),
		    left + m_highlightWidth, top + m_highlightWidth,
		    width - 2*m_highlightWidth - 1,
		    height - 2*m_highlightWidth - 1);
	} else {
	    XSetForeground(display, m_gc, bgColor);
	    drawThickRectangle(display, m_gc, window, m_highlightWidth +
		    getMarginWidth(), left, top, width-1, height-1);
	}
    }

    // Draw Markers (... over already drawn border areas, unfortunately)
    // yes drawn on the borders, unfortunately. It gets worse before it gets better.
    int cellMargin = m_highlightWidth + getMarginWidth();
    if (style.flags & SH_MARKER_1) {
      XSetForeground(display, m_gc, style.marker1Color);
      XPoint points[3];
      if ( style.marker1_corners & SH_MK1_BOTRIGHT )
	{
	  points[0].x = right - 2*cellMargin - 2; points[0].y = bottom + 1;
	  points[1].x = right + 1; points[1].y = bottom - 2*cellMargin - 2;
	  points[2].x = right + 1; points[2].y = bottom + 1;
	  XFillPolygon(display, window, m_gc, points, 3, Convex, CoordModeOrigin);
	}
      if ( style.marker1_corners & SH_MK1_TOPRIGHT ) 
	{
  	  points[0].x = right - 2*cellMargin; points[0].y = top;
    	  points[1].x = right + 1; points[1].y = top + 2*cellMargin + 1;
  	  points[2].x = right + 1; points[2].y = top;
  	  XFillPolygon(display, window, m_gc, points, 3, Convex, CoordModeOrigin);
	}
      if ( style.marker1_corners & SH_MK1_BOTLEFT ) 
	{
 	  points[0].x = left + 2*cellMargin + 1; points[0].y = bottom;
 	  points[1].x = left; points[1].y = bottom - 2*cellMargin - 1;
 	  points[2].x = left; points[2].y = bottom;
 	  XFillPolygon(display, window, m_gc, points, 3, Convex, CoordModeOrigin);
	}
      if ( style.marker1_corners & SH_MK1_TOPLEFT ) 
	{
 	  points[0].x = left + 2*cellMargin; points[0].y = top;
 	  points[1].x = left; points[1].y = top + 2*cellMargin;
 	  points[2].x = left; points[2].y = top;
 	  XFillPolygon(display, window, m_gc, points, 3, Convex, CoordModeOrigin);
	}
    }
    if (style.flags & SH_MARKER_2) {
      XSetForeground(display, m_gc, style.marker2Color);
      switch ( style.marker2_display )
	{
	case SH_MK2_UNDERLINE :
	  XDrawLine(display, window, m_gc, 
		    left + cellMargin - 1, bottom - cellMargin,
		    right - cellMargin, bottom - cellMargin );
	  break;
	case SH_MK2_LCHBAR :
	  XDrawLine(display, window, m_gc, 
		    left + cellMargin - 1, top + cellMargin,
		    left + cellMargin - 1, bottom - cellMargin );
	  break;
	case SH_MK2_RCHBAR :
	  XDrawLine(display, window, m_gc, 
		    right - cellMargin, top + cellMargin,
		    right - cellMargin, bottom - cellMargin );
	  break;
	case SH_MK2_HBRACE :	  
	  XSetForeground(display, m_gc, style.marker2Color);
	  
	  XDrawLine(display, window, m_gc, 
		    left + cellMargin - 1, top + cellMargin -1,
		    right - cellMargin, top + cellMargin-1 );
	  XDrawLine(display, window, m_gc, 
		    left + cellMargin - 1, top + cellMargin-1,
		    left + cellMargin - 1, top + cellMargin*3 );
	  XDrawLine(display, window, m_gc, 
		    right - cellMargin, top + cellMargin-1,
		    right - cellMargin, top + cellMargin*3 );
	  XDrawLine(display, window, m_gc, 
		    left + cellMargin - 1, bottom - cellMargin,
		    right - cellMargin, bottom - cellMargin );
	  XDrawLine(display, window, m_gc, 
		    left + cellMargin - 1, bottom - cellMargin,
		    left + cellMargin - 1, bottom - cellMargin *3 );
	  XDrawLine(display, window, m_gc, 
		    right - cellMargin, bottom - cellMargin,
		    right - cellMargin, bottom - cellMargin*3 );
	  break;
	case SH_MK2_VBRACE :
	  XSetForeground(display, m_gc, style.marker2Color);
	  XDrawLine(display, window, m_gc, 
		    right - cellMargin, top + cellMargin,
		    right - cellMargin, bottom - cellMargin );
	  XDrawLine(display, window, m_gc,
		    right - cellMargin,   top + cellMargin - 1,
		    right - cellMargin*4, top + cellMargin - 1);
	  XDrawLine(display, window, m_gc,
		    right - cellMargin,   bottom - cellMargin,
		    right - cellMargin*4, bottom - cellMargin);
	  
	  XDrawLine(display, window, m_gc, 
		    left + cellMargin - 1, top + cellMargin,
		    left + cellMargin - 1, bottom - cellMargin );
	  XDrawLine(display, window, m_gc,
		    left + cellMargin - 1,   top + cellMargin - 1,
		    left + cellMargin*4, top + cellMargin - 1);
	  XDrawLine(display, window, m_gc,
		    left + cellMargin -1,   bottom - cellMargin,
		    left + cellMargin*4, bottom - cellMargin);
	  break;
	case SH_MK2_BOX :
	  XDrawLine(display, window, m_gc, 
		    left + cellMargin - 1, top + cellMargin -1,
		    right - cellMargin, top + cellMargin-1 );
	  XDrawLine(display, window, m_gc, 
		    left + cellMargin - 1, bottom - cellMargin,
		    right - cellMargin, bottom - cellMargin );
	  XDrawLine(display, window, m_gc, 
		    left + cellMargin - 1, top + cellMargin,
		    left + cellMargin - 1, bottom - cellMargin );
	  XDrawLine(display, window, m_gc, 
		    right - cellMargin, top + cellMargin,
		    right - cellMargin, bottom - cellMargin );
	  break;
	}
    }

    if (style.flags & SH_MARKER_3)  // excel like borders 9-14-05 VG
      {
	XSetForeground(display, m_gc, style.marker3Color);
	if ( style.marker3_display & SH_MK3_BOTTOM )
	  {
	    XDrawLine(display, window, m_gc, left, bottom - 1, right, bottom - 1 );
	    XDrawLine(display, window, m_gc, left, bottom - 2, right, bottom - 2 );
	  }
	if ( style.marker3_display & SH_MK3_TOP )
	  {
	    XDrawLine(display, window, m_gc, left, top, right, top );
	    XDrawLine(display, window, m_gc, left, top + 1, right, top + 1 );
	  }
	if ( style.marker3_display & SH_MK3_LEFT)
	  {
	    XDrawLine(display, window, m_gc, left, top, left, bottom - 1 );
	    XDrawLine(display, window, m_gc, left+1, top, left+1, bottom - 1  );
	  }
	if ( style.marker3_display & SH_MK3_RIGHT )
	  {
	    XDrawLine(display, window, m_gc, right, top, right, bottom - 1 );
	    XDrawLine(display, window, m_gc, right-1, top,  right-1,  bottom - 1  );
	  }
    }
    
    // If this is a built-in widget, draw it.  If it's a toggle button cell,
    // that's all we need to do
    if (style.displayMode == SH_TOGGLE_BUTTON_MODE) {
	drawToggleButton(row, col);
	return;
    } else if (style.displayMode == SH_COMBO_BOX_MODE && fromChar == -1)
	drawComboBoxIcon(row, col);
    else if (style.displayMode == SH_SPIN_BOX_MODE && fromChar == -1)
	drawSpinBoxIcon(row, col);
    
    // Get the string to display, and its position in the cell
    char *string = NULL;
    XFontStruct *fs = NULL;
    int textStart, textEnd, textLeft, textRight, textTop, textBottom;
    getCellTextData(row, col, &string, &fs, &textStart, &textEnd,
	    &textLeft, &textTop, &textRight, &textBottom);
    
    // If this is graphics cell, let the interface class draw it
    if (style.displayMode == SH_GRAPHICS_MODE ||
	    style.displayMode == SH_MIXED_MODE) {
	if (fromChar == -1) {

	    int minX = max(left + cellMargin, leftClip);
	    int minY = max(top + cellMargin, topClip);
	    int maxX = min(right - cellMargin + 1, rightClip);
	    int maxY = min(bottom - cellMargin + 1, bottomClip);
	    if (style.displayMode == SH_MIXED_MODE)
		clipAroundRect(display, m_gc, minX, minY, maxX, maxY,
			textLeft, textTop, textRight, textBottom);
	    else
	      clip(display, m_gc, minX, minY, maxX, maxY);


	    if (style.flags & SH_BLANK_GRAPHICS) {
		XSetForeground(display, m_gc, bgColor);
    		XFillRectangle(display, window, m_gc, clipRect.x, clipRect.y,
			clipRect.width, clipRect.height);
	    }

#ifdef MIXEDPIXMAPS

	    if ( style.mixedPixmapIndex >= 0 && style.mixedPixmapIndex < MAX_MIXED_PIXMAPS ) 
	    {  // MCP 1-6-05 VG
	      unsigned int pwidth = 16;
	      unsigned int pheight = 16;
	      Window ignore = 0L;
	      int x = 0, y = 0;
	      unsigned int border = 0, depth = 0;
	      
 	      if ( MixedPixmap[style.mixedPixmapIndex] != NULL )
		// XGetGeometry returns a status of 0 on failure
		if ( XGetGeometry( display,
				    MixedPixmap[style.mixedPixmapIndex],
				    &ignore, &x, &y, &pwidth, &pheight, &border, &depth ) != 0 )
		  {
		    XCopyArea( display, MixedPixmap[style.mixedPixmapIndex], window, m_gc,
			       0, 0, pwidth, pheight, minX, minY ); // left, top );  // do icon
		  }	      
	    }
#endif
	    
	    m_io->DrawCell(row-1, col-1);
	}
	if (style.displayMode == SH_GRAPHICS_MODE) {
	    delete [] string;
	    return;
	}
    }
    
    // Set font, forground, and clipping at the edges of the cell (these
    // are constant both for selected and unselected parts of the string
    clip(display, m_gc, max(textLeft, leftClip), max(textTop, topClip),
	    min(textRight, rightClip),  min(textBottom, bottomClip));
    XSetFont(display, m_gc, fs->fid);
    XSetForeground(display, m_gc, style.foreground);
    
    // Positioning the text vertically within the text rectangle
    int textTopExtent, textBottomExtent;
    int textHeight = fs->ascent + fs->descent;
    if (style.textVertAlign == SH_CENTER_ALIGN) {
	textTopExtent = textTop + (textBottom - textTop - textHeight) / 2;
	textBottomExtent = textTopExtent + textHeight;
    } else if (style.textVertAlign == SH_TOP_ALIGN) {
	textTopExtent = textTop;
	textBottomExtent = textTop + textHeight;
    } else { // SH_BOTTOM_ALIGN
    	textTopExtent = textBottom - textHeight;
	textBottomExtent = textBottom;
    }
    int baseline = textBottomExtent - fs->descent;
    
    // Draw the string (in three parts, if necessary, since the selected part
    // has to be drawn in the selection color)
    int s1Start = fromChar == -1 ? 0 : fromChar;
    int s2Start, s3Start;
    int stringLen = strlen(string);
    if (isEntryCell(row, col) && m_entryPos != -1 && m_entrySelStart != -1) {
	s2Start = min(m_entrySelStart, toChar);
	s3Start = min(m_entrySelEnd, toChar);
    } else
	s2Start = s3Start = s1Start;
    int s3End = min(toChar, stringLen);
    if (s1Start  < s2Start) {
	XSetBackground(display, m_gc, bgColor);
	XDrawImageString(display, window, m_gc, textStart + XTextWidth(fs,
		string, s1Start), baseline, string+s1Start, s2Start-s1Start);
    }
    if (s2Start < s3Start) {
	XSetBackground(display, m_gc, m_selectPixel);
	XDrawImageString(display, window, m_gc, textStart + XTextWidth(fs,
		string, s2Start), baseline, string+s2Start, s3Start-s2Start);
    }
    if (s3Start < s3End) {
	XSetBackground(display, m_gc, bgColor);
 	XDrawImageString(display, window, m_gc, textStart + XTextWidth(fs,
		string, s3Start), baseline, string+s3Start, s3End-s3Start);
    }

    // Fill the areas around the text with blank space
    XSetForeground(display, m_gc, bgColor);
    if (fromChar == -1 && textTop < textTopExtent) // above
	XFillRectangle(display, window, m_gc, textLeft, textTop,
		textRight - textLeft, textTopExtent - textTop);
    if (textEnd < textRight && s3End == stringLen) // after
    	XFillRectangle(display, window, m_gc, textEnd, textTopExtent,
		textRight - textEnd, textBottomExtent - textTopExtent);
    if (textLeft < textStart && s1Start == 0) // before
    	XFillRectangle(display, window, m_gc, textLeft, textTopExtent,
		textStart - textLeft, textBottomExtent - textTopExtent);
    if (fromChar == -1 && textBottomExtent < textBottom)
	XFillRectangle(display, window, m_gc, textLeft, textBottomExtent,
		textRight - textLeft, textBottom - textBottomExtent);

    // Add the insert cursor
    if (isEntryCell(row, col) && m_entryPos != -1 && m_cursorOn &&
	    (fromChar == -1 || m_entryPos >= fromChar && m_entryPos <= toChar))
	drawCursor(textStart + XTextWidth(fs, string, m_entryPos), textTopExtent, fs);

    delete [] string;
}

//
// Draw cursor with top center at (x, y), assumes clipping is set properly
// in m_gc
//
void _SpreadsheetRec::drawCursor(int x, int y, XFontStruct *font)
{
    int charHeight = font->ascent + font->descent;
    int left = x-2, right = x+2, bot = y+charHeight-1;
    XSegment segs[3];
    segs[0].x1 = left; segs[0].y1 = y; segs[0].x2 = right; segs[0].y2=y;
    segs[1].x1 = x; segs[1].y1 = y; segs[1].x2 = x; segs[1].y2 = bot;
    segs[2].x1 = left; segs[2].y1 = bot; segs[2].x2 = right; segs[2].y2=bot;
    XSetForeground(XtDisplay(this), m_gc, m_cursorFGPixel);
    XDrawSegments(XtDisplay(this), XtWindow(this), m_gc, segs, 3);
}	

//
// Draw a rectangular group of cells.  rightCol and bottomRow are inclusive
// (i.e. the cell at (rightCol, bottomRow) is drawn), and cells which overlap
// the rectangular group are also checked for and drawn.
//
// Note that this is a low-level routine used by drawCells which does not take
// in to account visibility.  In nearly all cases, drawCells with default
// rectangular limits is preferable for drawing a group of cells, because it
// will not leave drawCell to individually calculate visibility for
// huge numbers of obviously invisible cells.
//
void _SpreadsheetRec::drawCellRange(int topRow,
	int leftCol, int bottomRow, int rightCol)
{
    // Loop over cells in the rectangle and draw them.  Along the top row and
    // the left column, check for cells overlapping from outside the region
    // (they only overlap right and down), and issue additional drawing calls
    // for those cells which begin directly above or to the left of the cell
    // being drawn (the "directly above or to the right" rule avoids requesting
    // multiple draws for the same cell).  The top left corner is a special
    // case, because the overdrawing cell may begin both above and to the left.
    // Drawing requests for overlapped cells are still made, but drawCell also
    // checks for overlaps and will not actually draw them.
    int overRow, overCol, toRow, toCol;
    if (m_io->checkOverlap(topRow, leftCol, &toRow, &toCol, &overRow, &overCol))
    {
	if (overRow != topRow && overCol != leftCol)
    	    drawCell(overRow, overCol);
    }
    for (int row = topRow; row <= bottomRow; row++) {
	for (int col = leftCol; col <= rightCol; col++) {
    	    if (row == topRow)
		if (m_io->checkOverlap(row, col, &toRow, &toCol, &overRow,
			&overCol))
		    if (overRow < topRow && overCol == col)
			drawCell(overRow, overCol);
	    if (col == leftCol)
		if (m_io->checkOverlap(row, col, &toRow, &toCol, &overRow,
			&overCol))
		    if (overCol < leftCol && overRow == row)
			drawCell(overRow, overCol);
	    drawCell(row, col);
	}
    }
}

//
// Draw spreadsheet cells subject to visibility and geometric constraints This
// is the main entry point for drawing in the spredsheet widget. It does
// visibility calculations and calls drawCell to draw only those cells which
// are both visible and within the optional additional cell and pixel rectangle
// constraints.  topRow, leftCol, bottomRow, and rightCol are the row/column
// constraints, and default to 0, 0, INT_MAX, INT_MAX (draw all rows and
// columns) respectively.  rightCol and bottomRow are inclusive (are drawn)
// rectX, rectY, rectWidth, and rectHeight default to 0, 0, INT_MAX, INT_MAX
// (draw regardless of window location) respectively.
// 
// Implementation note: The spreadsheet is divided into four zones depending on
// whether that part of the sheet scrolls or not. For example, given a sheet
// with one non-scrolling heading row and one non-scrolling heading column, the
// spreadsheet will have one single fixed non scrolling cell, one row of cells
// which scroll horizontally only, one column which scrolls vertically only,
// and one which scrolls both horizontally and vertically.
//
void _SpreadsheetRec::drawCells(int topRow, int leftCol, int bottomRow,
	int rightCol, int rectX, int rectY, int rectWidth, int rectHeight)
{
    // Don't draw if widget isn't realized or if interface hasn't been specified
    if (XtWindow(this) == 0 || m_io == NULL)
    	return;

    if(m_taTextBoxData != NULL)
        if(!m_taTextBoxData->hideList)
            popDownTATextBoxList(False);     
    
    // Draw the (heading or heading-like) non-scrolling cells at the top left
    // of the widget
    if (m_io->scrollRow() > 0 && m_io->scrollCol() > 0 &&
	    topRow < m_io->scrollRow() && leftCol < m_io->scrollCol()) {
	drawCellRange(clipMinVis(ROW, FIXED, rectY, topRow),
	    	clipMinVis(COL, FIXED, rectX, leftCol),
		clipMaxVis(ROW, FIXED, rectY + rectHeight, bottomRow),
		clipMaxVis(COL, FIXED, rectX + rectWidth, rightCol));
    }
    
    // Draw the (heading or heading-like) cells which scroll horizontally only
    // along the top of the widget
    if (m_io->scrollRow() > 0 && topRow < m_io->scrollRow()) {
	drawCellRange(clipMinVis(ROW, FIXED, rectY, topRow),
	    	clipMinVis(COL, SCROLLING, rectX, leftCol),
		clipMaxVis(ROW, FIXED, rectY + rectHeight, bottomRow),
		clipMaxVis(COL, SCROLLING, rectX + rectWidth, rightCol));
    }
    
    // Draw the (heading or heading-like) cells which scroll vertically only
    // along the left side of the widget
    if (m_io->scrollRow() > 0 && leftCol < m_io->scrollCol()) {
	drawCellRange(clipMinVis(ROW, SCROLLING, rectY, topRow),
	    	clipMinVis(COL, FIXED, rectX, leftCol),
		clipMaxVis(ROW, SCROLLING, rectY + rectHeight, bottomRow),
		clipMaxVis(COL, FIXED, rectX + rectWidth, rightCol));
    }
    
    // Draw the fully scrolling part of the spreadsheet
    drawCellRange(clipMinVis(ROW, SCROLLING, rectY, topRow),
	    clipMinVis(COL, SCROLLING, rectX, leftCol),
	    clipMaxVis(ROW, SCROLLING, rectY + rectHeight, bottomRow),
	    clipMaxVis(COL, SCROLLING, rectX + rectWidth, rightCol));
    
    // If there are still blank areas beyond the grid, clear them.
    int contentBottom = m_rowBoundaries[m_io->nRows-1] - m_vScrollOffset + 1;
    int contentRight = m_colBoundaries[m_io->nCols-1] - m_hScrollOffset + 1;
    int decorWid = primitive.highlight_thickness + primitive.shadow_thickness;
    int minX = max(decorWid, rectX);
    int minY = max(decorWid, rectY);
    int maxX = min(core.width - decorWid, rectX + rectWidth);
    int maxY = min(core.height - decorWid, rectY + rectHeight);
    if (contentBottom < maxY && minX < maxX)
    	XClearArea(XtDisplay(this), XtWindow(this), minX, contentBottom,
		maxX - minX, maxY - contentBottom, False);
    if (contentRight < maxX && minY < contentBottom)
	XClearArea(XtDisplay(this), XtWindow(this), contentRight, minY,
		maxX - contentRight, min(maxY, contentBottom) - minY, False);

}	  

//
// Scroll vertically using XCopyArea if possible, rather than
// redrawing whole display
//
void _SpreadsheetRec::scrollVertically(int newVOffset,
	Boolean updateScrollBar)
{
    // Don't scroll if not necessary, limit travel to allowable range
    if (m_io == NULL || newVOffset == m_vScrollOffset)
	return;
    int decorWid = primitive.highlight_thickness + primitive.shadow_thickness;
    int scrollLimit = m_rowBoundaries[m_io->nRows-1] - core.height + 2*decorWid;
    newVOffset = max(0, min(scrollLimit, newVOffset));
    	
    // Set the new scroll offset in the widget, but first use it to calculate
    // the distance and direction to move the scrolled part of the display
    int scrollDist = m_vScrollOffset - newVOffset;
    m_vScrollOffset = newVOffset;
    
    // Is any part of the display recoverable?  For that to be true, the
    // window must be totally unobscured so XCopyArea can use it
    if (m_visibility != VisibilityUnobscured) {
    	drawCells();
    	updateCursorWindows();
    	if (updateScrollBar)
    	    updateVScrollBarParams();
        m_io->VScrolledEvent();// 117259 2007-11-09 MEM
	return;
    }
    
    // Find the boundaries of the vertically scrolling region of the window
    int top = topOfRow(m_io->scrollRow());
    int left = decorWid;
    int bottom = min(core.height - decorWid, m_rowBoundaries[m_io->nRows-1]);
    int right = min(core.width - decorWid, m_colBoundaries[m_io->nCols-1]);
    int width = right - left;
    int height = bottom - top;
    
    // Are we scrolling away everything that's currently displayed?
    if (abs(scrollDist) >= height) {
    	drawCells();
    	updateCursorWindows();
    	if (updateScrollBar)
    	    updateVScrollBarParams();
        m_io->VScrolledEvent();// 117259 2007-11-09 MEM
    	return;
    }
	    
    // Scroll the salvagable part of the display using XCopyArea
    int srcY = top + (scrollDist >= 0 ? 0 : -scrollDist);
    int dstY = top + (scrollDist >= 0 ? scrollDist : 0);
    int moveHeight = height - abs(scrollDist);
    XRectangle clipRect;
    clipRect.x = left;
    clipRect.y = top;
    clipRect.width = width + 1;
    clipRect.height = height + 1;
    XSetClipRectangles(XtDisplay(this), m_gc, 0, 0, &clipRect, 1, Unsorted);
//    printf("salvaging %d pixels from %d, moving to %d, scrollDist %d\n",
//	    moveHeight, srcY, dstY, scrollDist);
    XCopyArea(XtDisplay(this), XtWindow(this), XtWindow(this),
    	    m_gc, left, srcY, width, moveHeight, left, dstY);

    // Redraw the un-recoverable parts
    m_vScrollOffset = newVOffset;
    if (scrollDist > 0)
    	drawCells(0, 0, INT_MAX, INT_MAX, left, top, width, scrollDist);
    else if (scrollDist < 0)
    	drawCells(0, 0, INT_MAX, INT_MAX, left, bottom + scrollDist,
	    	width, -scrollDist);
    
    // Recalculate cursor change regions
    updateCursorWindows();
    if (updateScrollBar)
	updateVScrollBarParams();
    m_io->VScrolledEvent();// 117259 2007-11-09 MEM
}

//
// Scroll horizontally using XCopyArea if possible, rather than
// redrawing whole display
//
void _SpreadsheetRec::scrollHorizontally(int newHOffset,
	Boolean updateScrollBar)
{
    // Don't scroll if not necessary, limit travel to allowable range
    if (m_io == NULL || newHOffset == m_hScrollOffset)
	return;
    int decorWid = primitive.highlight_thickness + primitive.shadow_thickness;
    int scrollLimit = m_colBoundaries[m_io->nCols-1] - core.width + 2*decorWid;
    newHOffset = max(0, min(scrollLimit, newHOffset));
     
    // Set the new scroll offset in the widget, but first use it to calculate
    // the distance and direction to move the scrolled part of the display
    int scrollDist = m_hScrollOffset - newHOffset;
    m_hScrollOffset = newHOffset;
    
    // Is any part of the display recoverable?  For that to be true, the
    // window must be totally unobscured so XCopyArea can use it
    if (m_visibility != VisibilityUnobscured) {
    	drawCells();
    	updateCursorWindows();
    	if (updateScrollBar)
    	    updateHScrollBarParams();
        m_io->HScrolledEvent();// 117259 2007-11-09 MEM
    	return;
    }
    
    // Find the boundaries of the scrolling region of the window
    int top = decorWid;
    int left = leftOfCol(m_io->scrollCol());
    int bottom = min(core.height - decorWid, m_rowBoundaries[m_io->nRows-1]);
    int right = min(core.width - decorWid, m_colBoundaries[m_io->nCols-1]);
    int width = right - left;
    int height = bottom - top;
    
    // Are we scrolling away everything that's currently displayed?
    if (abs(scrollDist) >= width) {
    	drawCells();
    	updateCursorWindows();
    	if (updateScrollBar)
    	    updateHScrollBarParams();
        m_io->HScrolledEvent();// 117259 2007-11-09 MEM
	return;
    }
	    
    // Scroll the salvagable part of the display using XCopyArea
    int srcX = left + (scrollDist >= 0 ? 0 : -scrollDist);
    int dstX = left + (scrollDist >= 0 ? scrollDist : 0);
    int moveWidth = width - abs(scrollDist);
    XRectangle clipRect;
    clipRect.x = left;
    clipRect.y = top;
    clipRect.width = width + 1;
    clipRect.height = height + 1;
    XSetClipRectangles(XtDisplay(this), m_gc, 0, 0, &clipRect, 1, Unsorted);
    XCopyArea(XtDisplay(this), XtWindow(this), XtWindow(this),
    	    m_gc, srcX, top, moveWidth, height, dstX, top);

    // Redraw the un-recoverable parts
    if (scrollDist > 0)
    	drawCells(0, 0, INT_MAX, INT_MAX, left, top, scrollDist, height);
    else if (scrollDist < 0)
    	drawCells(0, 0, INT_MAX, INT_MAX, right + scrollDist, top,
	    	-scrollDist, height);
    
    // Recalculate cursor change regions
    if (updateScrollBar)
        updateHScrollBarParams();
    m_io->HScrolledEvent();// 117259 2007-11-09 MEM
    updateCursorWindows();
}

static Cursor createCursor(Display *display, char *bits, char *maskBits,
	int width, int height, int xHot, int yHot)
{
    Pixmap pixmap = XCreateBitmapFromData(display,
	    DefaultRootWindow(display), bits, width, height);
    Pixmap maskPixmap = XCreateBitmapFromData(display,
	    DefaultRootWindow(display), maskBits, width, height);
    XColor xcolors[2];
    xcolors[0].pixel = BlackPixelOfScreen(DefaultScreenOfDisplay(display));
    xcolors[1].pixel = WhitePixelOfScreen(DefaultScreenOfDisplay(display));
    XQueryColors(display, DefaultColormapOfScreen(
	    DefaultScreenOfDisplay(display)), xcolors, 2);
    Cursor cursor = XCreatePixmapCursor(display, pixmap, maskPixmap,
	    &xcolors[0], &xcolors[1], xHot, yHot);
    XFreePixmap(display, pixmap);
    XFreePixmap(display, maskPixmap);
    return cursor;
}

//
// Update the cursor change regions for the widget.
//
// The spreadsheet defines pointer cursors to mark boundary drag locations, and
// to distinguish cell vs entry modes.  X gives you a choice of changing
// cursors via motion feedback, or by attaching a cursor per window, neither
// of which works very well for defining 40 separate areas where the cursor
// must change.  Here we use the one-window per region method, creating
// in some cases forty or fifty windows.  Surprisingly, this is not at all
// slow, and does not seem to bloat server memory.  The way I've done it, here,
// expects to own all subwindows of the widget.  If there is any future need
// for some other type of subwindow, it can be rewritten to pay better
// attention to the windows it's mowing down.
//
// This routine is also called in place of pointer grabs during drag operations.
// If m_dragState indicates dragging in progress, the entire widget gets the
// cursor type being used for the drag.  The problem with pointer grabs is the
// possibility of a display lock up if something goes wrong with the program
// during the grab.
//
void _SpreadsheetRec::updateCursorWindows()
{
    Display *display = XtDisplay(this);
    Window window = XtWindow(this);
    if (window == 0 || m_io == NULL)
    	return;
    
    // 110848 10-26-2006 MEM don't do the cursor update if the widget is too small
    // otherwise, we get flooded w/ non-fatal x errors which then kills the dashboard
    // which then hangs the tool which then frustrates the user.
    int tmpDecorWid = primitive.highlight_thickness + primitive.shadow_thickness;
    short tmpWidth = (short)core.width;
    short tmpHeight = (short)core.height;

    if(tmpWidth <= 2*tmpDecorWid || tmpHeight <= 2*tmpDecorWid)
    {
        return;
    }

  //  fprintf(stderr, "_SpreadsheetRec::updateCursorWindows tmpWidth(%hd vs %u) \n", tmpWidth, tmpWidth);
 //   fprintf(stderr, "_SpreadsheetRec::updateCursorWindows tmpHeight(%hd vs %u) \n", tmpHeight, tmpHeight);
    
    // Out with the old (there'd better not be OTHER sub windows!)
    XDestroySubwindows(display, window);
    
    // Create the cursors, if not yet created
// moved cursors into _SpreadsheetRec 3-12-03 VG
//     static Cursor cellSelectCursor=0, vDivideCursor=0, hDivideCursor=0;
//     static Cursor ibeamCursor=0, arrowCursor=0, rowDragCursor=0, colDragCursor=0;
//     static Cursor busyCursor=0; // added 2-20-03 VG  
    if (!cellSelectCursor) {
	cellSelectCursor = createCursor(display, cellSelect_bits,
		cellSelectMask_bits, cellSelect_width, cellSelect_height,
		cellSelect_x_hot, cellSelect_y_hot);
	vDivideCursor = createCursor(display, vDivide_bits,
		vDivideMask_bits, vDivide_width, vDivide_height,
		vDivide_x_hot, vDivide_y_hot);
	hDivideCursor = createCursor(display, hDivide_bits,
		hDivideMask_bits, hDivide_width, hDivide_height,
		hDivide_x_hot, hDivide_y_hot);
	rowDragCursor = createCursor(display, rowDrag_bits,
		rowDragMask_bits, rowDrag_width, rowDrag_height,
		rowDrag_x_hot, rowDrag_y_hot);
	colDragCursor = createCursor(display, colDrag_bits,
		colDragMask_bits, colDrag_width, colDrag_height,
		colDrag_x_hot, colDrag_y_hot);
	ibeamCursor = createCursor(display, ibeam_bits,
		ibeamMask_bits, ibeam_width, ibeam_height,
		ibeam_x_hot, ibeam_y_hot);
	arrowCursor = createCursor(display, arrow_bits,
		arrowMask_bits, arrow_width, arrow_height,
		arrow_x_hot, arrow_y_hot);
	busyCursor= XCreateFontCursor( display, XC_watch ); 	// added 2-20-03 VG 
    }
    
    // Default cursor for whole widget minus shadows and highlights.
    // During drags, cover everything with the cursor being used for the drag
    int decorWid = primitive.highlight_thickness + primitive.shadow_thickness;
    XSetWindowAttributes attributes;
    Window cursorWin = XCreateWindow(display, window,
	    decorWid, decorWid, core.width - 2 * decorWid,
	    core.height - 2 * decorWid, 0, 0, InputOnly, NULL, 0, &attributes);
    XMapWindow(display, cursorWin);
    if (m_dragState == H_BOUNDARY_DRAG) {
	XDefineCursor(display, cursorWin, hDivideCursor);
	return;
    } else if (m_dragState == V_BOUNDARY_DRAG) {
	XDefineCursor(display, cursorWin, vDivideCursor);
	return;
    } else if (m_dragState == ROW_MOVE_DRAG) {
	XDefineCursor(display, cursorWin, rowDragCursor);
	return;
    } else if (m_dragState == COL_MOVE_DRAG) {
	XDefineCursor(display, cursorWin, colDragCursor);
	return;
    } else if (m_dragState == TEXT_DRAG) {
	XDefineCursor(display, cursorWin, ibeamCursor);
	return;
    } else if (m_dragState == CELL_DRAG || m_dragState == ROW_SEL_DRAG ||
	    m_dragState == COL_SEL_DRAG) {
	XDefineCursor(display, cursorWin, cellSelectCursor);
	return;
    }
    else if (m_dragState == SHEET_BUSY ) //  added 2-20-03 VG 
    {
	XDefineCursor(display, cursorWin, busyCursor);
	return;
    }
    
    XDefineCursor(display, cursorWin, cellSelectCursor);
    
    // Typein region
    if (m_entryRow != -1 && m_entryPos != CELL_SELECT) {
	int left, top, right, bottom, leftClip, topClip, rightClip, bottomClip;
	if (getCellTextData(m_entryRow, m_entryCol, NULL, NULL, NULL, NULL,
		&left, &top, &right, &bottom, &leftClip, &topClip, &rightClip,
		&bottomClip)) {
	    cursorWin = XCreateWindow(display, window,
		    max(left, leftClip), max(top, topClip),
		    min(right, rightClip) - max(left, leftClip),
		    min(bottom, bottomClip) - max(top, topClip), 0, 0,
		    InputOnly, NULL, 0, &attributes);
	    XMapWindow(display, cursorWin);
    	    XDefineCursor(display, cursorWin,
		    m_entryPos == GRAPHICS_ENTRY ? arrowCursor : ibeamCursor);
	}
    }
    
    // Vertical boundary drag regions
    if (m_io->allowRowResize) {
	int boundaryDragCol = m_io->scrollCol() - 1;
	int headingWidth = 0;
	while (headingWidth < primitive.highlight_thickness +
		primitive.shadow_thickness + 2*BOUNDARY_PICK_DIST)
        {
            int colIndex = boundaryDragCol++;
            if (colIndex < m_io->nCols)
                headingWidth = m_colBoundaries[colIndex];
            else 
                break;
        }
	for (int row = 0; row < m_io->nRows; row++) {
	    if (hiddenRow(row))
		continue;
	    int boundary = m_rowBoundaries[row];
	    if (row >= m_io->scrollRow()) {
		boundary -= m_vScrollOffset;
		if (boundary <= m_rowBoundaries[m_io->scrollRow() - 1])
		    continue;
	    }
	    if (boundary <= decorWid)
		continue;
	    if (boundary >= core.height - decorWid)
		break;
	    cursorWin = XCreateWindow(display, window,
		    decorWid, boundary - BOUNDARY_PICK_DIST, headingWidth,
		    2 * BOUNDARY_PICK_DIST + 1, 0, 0, InputOnly, NULL, 0,
		    &attributes);
	    XMapWindow(display, cursorWin);
    	    XDefineCursor(display, cursorWin, vDivideCursor);
	}
    }
    
    // Horizontal boundary drag regions
    if (m_io->allowColResize) {
	int boundaryDragRow = m_io->scrollRow() - 1;
	int headingHeight = 0;
	while (headingHeight < primitive.highlight_thickness +
		primitive.shadow_thickness + 2*BOUNDARY_PICK_DIST)
    	    headingHeight = m_rowBoundaries[boundaryDragRow++];
	for (int col = 0; col < m_io->nCols; col++) {
	    if (hiddenCol(col))
		continue;
	    int boundary = m_colBoundaries[col];
	    if (col >= m_io->scrollCol()) {
		boundary -= m_hScrollOffset;
		if (boundary <= m_colBoundaries[m_io->scrollCol() - 1])
		    continue;
	    }
	    if (boundary <= decorWid)
		continue;
	    if (boundary >= core.width - decorWid)
		break;
	    cursorWin = XCreateWindow(display, window,
		    boundary - BOUNDARY_PICK_DIST, decorWid,
		    2 * BOUNDARY_PICK_DIST + 1, headingHeight, 0, 0, InputOnly,
		    NULL, 0, &attributes);
	    XMapWindow(display, cursorWin);
    	    XDefineCursor(display, cursorWin, hDivideCursor);
	}
    }
}

//
// Turn display of the cursor on and off
//
void _SpreadsheetRec::blankCursor()
{
   if (m_cursorOn) {
	m_cursorOn = False;
	drawCursorLocation();
    }
}
void _SpreadsheetRec::unblankCursor()
{
    if (!m_cursorOn) {
    	m_cursorOn = True;
    	drawCursorLocation();
    }
}

//
// Draw the characters adjacent to the cursor (and the cursor itself,
// indirectly, if the cursorOn is true).
//
void _SpreadsheetRec::drawCursorLocation()
{
    if (m_entryRow != -1)
    	drawCell(m_entryRow, m_entryCol, max(0, m_entryPos-1), m_entryPos+1);
}

//
// Return true if the cell row, col is selected
//
Boolean _SpreadsheetRec::isSelected(int row, int col, SHStyleData *style)
{
    return row >= m_selTop && row <= m_selBottom && col >= m_selLeft &&
	    col <= m_selRight && !(style->flags & SH_NO_SELECT);
}

//
// Return true if a given cell is in the same row or column as the current
// selection, or of the entry cell (when tracked headings are bolded)
//
Boolean _SpreadsheetRec::inRowOrColOfSel(int row, int col,
	Boolean *invertShadows)
{
    if ((col >= m_selLeft && col <= m_selRight) && m_selRight != INT_MAX) {
	if (invertShadows != NULL)
	    *invertShadows = m_selBottom == INT_MAX;
	return True;
    }
    if ((row >= m_selTop && row <= m_selBottom) && m_selBottom != INT_MAX) {
	if (invertShadows != NULL)
	    *invertShadows = m_selRight == INT_MAX;
	return True;
    }
    if (invertShadows != NULL)
	*invertShadows = False;
    return col == m_entryCol || row == m_entryRow;
}

//
// Return true if the cell row, col is the cell where text will be entered
// if the user types.
//
Boolean _SpreadsheetRec::isEntryCell(int row, int col)
{
    return row == m_entryRow && col==m_entryCol;
}

//
// Call XDrawRectangle to draw a thick rectangle INSIDE (and inclusive of) the
// coordinates left, top, left+width, top+height.  XDrawRectangle otherwise
// centers its lines on the coordinates, which requires understanding which
// way the rounding goes when the thickness is an even number.
//
static void drawThickRectangle(Display *display, GC gc, Window window,
	int thickness, int left, int top, int width, int height)
{
    if (thickness == 0)
	return;
    
    // Set the line width temporarily to the requested thickness
    XSetLineAttributes(display, gc, thickness, LineSolid, CapButt, JoinMiter);
    
    XDrawRectangle(display, window, gc, left + thickness/2, top + thickness/2,
	    width - thickness + 1, height - thickness + 1);
    
    // Reset the line width to its default value of 0
    XSetLineAttributes(display, gc, 0, LineSolid, CapButt, JoinMiter);
}

//
// Draw a dashed line
//
static void drawDashedLine(Display *display, Window window, GC gc,
	int x1, int y1, int x2, int y2)
{
    // Set the line style temporarily to the requested thickness
    XSetLineAttributes(display, gc, 0, LineDoubleDash, CapButt, JoinMiter);
    
    // Draw the line
    XDrawLine(display, window, gc, x1, y1, x2, y2);
    
    // Reset the line style to its default value
    XSetLineAttributes(display, gc, 0, LineSolid, CapButt, JoinMiter);
}

//
// Shorthand call for XSetClipRectangles with a single rectangle
//
void _SpreadsheetRec::clip(Display *display, GC gc, int minX, int minY,
    	int maxX, int maxY)
{
    XRectangle clipRect;
    clipRect.x = minX;
    clipRect.y = minY;
    clipRect.width = max(0, maxX - minX);
    clipRect.height = max(0, maxY - minY);
    XSetClipRectangles(display, gc, 0, 0, &clipRect, 1, Unsorted);
}

//
// Set clipping to a rectangle (minX, minY, maxX, maxY) with a rectangular hole
// (holeMinX, int holeMinY, holeMaxX, holeMaxY) clipped out of it. Clipping is
// set optimally, regardless of how the hole intersects the edges of the clip
// rectangle.  For example, this routine is used to make sure the text area for
// SH_MIXED_MODE is clipped off from drawing by users or by our own background
// clearing call.  The most common case for it is a graphical icon on one side
// and text on the other for which the result is a single clip rectangle
// containing the graphics part of the cell.
//
void _SpreadsheetRec::clipAroundRect(Display *display, GC gc, int minX,
    	int minY, int maxX, int maxY, int holeMinX, int holeMinY, int holeMaxX,
	int holeMaxY)
{
    XRectangle clipRects[4];
    int nRects = 0;
    if (minY < holeMinY) {
	clipRects[nRects].x = minX;
	clipRects[nRects].y = minY;
	clipRects[nRects].width = maxX - minX;
	clipRects[nRects].height = min(maxY, holeMinY) - minY;
	nRects++;
    }
    int holeTopY = max(minY, holeMinY);
    int holeBottomY = min(holeMaxY, maxY);
    if (minX < holeMinX) {
	clipRects[nRects].x = minX;
	clipRects[nRects].y = holeTopY;
	clipRects[nRects].width = min(maxX, holeMinX) - minX;
	clipRects[nRects].height = holeBottomY - holeTopY;
	nRects++;
    }
    if (holeMaxX < maxX) {
	clipRects[nRects].x = holeMaxX;
	clipRects[nRects].y = holeTopY;
	clipRects[nRects].width = maxX - holeMaxX;
	clipRects[nRects].height = holeBottomY - holeTopY;
	nRects++;
    }
    if (holeBottomY < maxY) {
	clipRects[nRects].x = minX;
	clipRects[nRects].y = holeBottomY;
	clipRects[nRects].width = maxX - minX;
	clipRects[nRects].height = maxY - holeBottomY;
	nRects++;
    }
    // Note, we've complied with the strict requirements of XYBanded, but X
    // doesn't seem to like anything but "Unsorted"
    XSetClipRectangles(display, gc, 0, 0, clipRects, nRects, Unsorted);
}

//
// Determine if a cell string represents an "on" value for the built-in toggle
// button style.
//
Boolean _SpreadsheetRec::toggleOnString(const char *string)
{
    return !strcasecmp(string, "on") || !strcasecmp(string, "yes")
		|| !strcasecmp(string, "true");
}
