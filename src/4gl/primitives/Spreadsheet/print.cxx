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
// This file contains the PostScript generation code for the spreadsheet widget.
// Part of class  _SpreadsheetRec declared in spreadsheetP.hxx.
//
#include <stdio.h>
#include "spreadsheetP.hxx"

// Assumed screen resolution in pixels per inch.  It is not necessarily
// desirable to make this an exact match for common screens.  Given that
// printer resolution is generally higher than screen resolution, people
// usually prefer somewhat more compact output.
const int SCREEN_H_DPI = 100;
const int SCREEN_V_DPI = 100;

// To fit postscript fonts acurately into the space occupied by X fonts,
// we can test the height using the font's bounding box, but to test the
// width for a proportional font, we need a representitive string to compare
// how the X font spaces it vs. how the PS font spaces it.  This is obviously
// inexact, but better than leaving it to chance and having our carefully
// spaced titles clipped off because the PS font is too big.
const char *PS_FONT_CAL_STRING =
	"ABCDEFGHIJKLMNOPQRSTUVWXYZ abcdefghijklmnopqrstuvwxyz_0123456789-";

// Width for drawing gridlines (this seems to look good at 300 and 400 dpi,
// certainly at > 400 dpi).
const double GRID_LINE_WIDTH = .33;

static void appendQuotedPSString(Buffer *outBuf, const char *string);
inline int max(int a, int b) { return a >= b ? a : b; }
inline int min(int a, int b) { return a <= b ? a : b; }
//
// Assumes the output has been appropriately paginated and the rectangle of
// cells, left, top, right, bottom are one page worth.  Generate a Postscript
// page with those cells.
//
void _SpreadsheetRec::createPagePS(Buffer *outBuf, int fromRow, int fromCol,
	int toRow, int toCol, double pageHeight, double pageMargin,
	Boolean landscape)
{
    // Scale coordinates to imitate screen coordinates
    outBuf->AppendF("gsave\n");
    outBuf->AppendF("%g %g scale\n", (double)72 / SCREEN_H_DPI,
	    (double)-72 / SCREEN_V_DPI);
    if (landscape)
    	outBuf->AppendF("270 rotate\n");
    else
        outBuf->AppendF("%g %g translate\n", 0., -pageHeight * SCREEN_V_DPI);
    int decorWid = primitive.highlight_thickness + primitive.shadow_thickness;
    int xOffset = (int)(pageMargin * SCREEN_H_DPI) - leftOfCol(fromCol);
    int yOffset = (int)(pageMargin * SCREEN_V_DPI) - topOfRow(fromRow);
    
    // Clip to edge of cells to be drawn, so parts of overlap cells which
    // protrude will be clipped off
    int top = topOfRow(fromRow) + yOffset;
    int left = leftOfCol(fromCol) + xOffset;
    int right = m_colBoundaries[toCol] + xOffset;
    int bottom = m_rowBoundaries[toRow] + yOffset;
    outBuf->AppendF("newpath\n");
    outBuf->AppendF("%g %g moveto\n", left-1.5, top-1.5);
    outBuf->AppendF("%d %g lineto\n", right, top-1.5);
    outBuf->AppendF("%d %d lineto\n", right, bottom);
    outBuf->AppendF("%g %d lineto\n", left-1.5, bottom);
    outBuf->AppendF("%g %g lineto\n", left-1.5, top-1.5);
    outBuf->AppendF("closepath\n");
    outBuf->AppendF("clip\n");
    
    // Draw the cells on the page, including any which overlap on to it from
    // outside of the requested rectangle (see notes in drawCellRange for
    // an explanation of how this works).
    for (int col = fromCol; col <= toCol; col++) {
   	for (int row = fromRow; row <= toRow; row ++) {
	    int overRow, overCol, ovToRow, ovToCol;
    	    if (row == fromRow)
		if (m_io->checkOverlap(row, col, &ovToRow, &ovToCol, &overRow,
			&overCol) && overRow < fromRow && overCol == col)
		    createCellPS(outBuf, overRow, overCol, leftOfCol(overCol) +
			    xOffset, topOfRow(overRow) + yOffset);
	    if (col == fromCol)
		if (m_io->checkOverlap(row, col, &ovToRow, &ovToCol, &overRow,
			&overCol) && overCol < fromCol && overRow == row)
		    createCellPS(outBuf, overRow, overCol, leftOfCol(overCol) +
			    xOffset, topOfRow(overRow) + yOffset);
    	    createCellPS(outBuf, row, col, leftOfCol(col) + xOffset,
		    topOfRow(row) + yOffset);
	}
    }
    outBuf->Append("showpage\n");
    outBuf->Append("grestore\n");
}

//
// Create postscript code for printing a cell, including grid lines (left and
// top, too).
// 
void _SpreadsheetRec::createCellPS(Buffer *outBuf, int row, int col, int left,
    	int top)
{
    // In X's coordinate space, coordinates point to pixel centers.  In PS,
    // they point between (or more correctly, ignorant of) pixels.  We've
    // scaled the PS coordinate system to approximately match the screen, with
    // integer coordinates CENTERED on the corresponding X pixels.  Pixel
    // centered coordinates make line drawing behave similarly (almost
    // identically for a line thickness of 1 unit) to X, but with many
    // troublesome details.
    //
    // This routine hardly resembles its screen equivalent (drawCell) because
    // the two routines have very different goals.  drawCell cares about
    // minimizing overdrawing to eliminate flashing.  createCellPS can not use
    // the same methods because precise adjacency is difficult to acheive in a
    // floating point coordinate system. createCellPSdraws draws bottom to top
    // and generally uses overpainting instead of clipping.  Its goal is to
    // generate output that looks good at resolutions of 300 dpi and greater.
    // Drawing bottom to top and intentionally overlapping adjacent edges
    // allows it to draw without worrying about what will happen at the pixel
    // level.
    
    // Don't print if interface is not specified
    if (m_io == NULL)
    	return;
    
    // Check overlapping cell list and possibly either extend cell boundaries
    // or declare the cell invisible by virtue of being overlapped
    int toRow, toCol;
    if (m_io->checkOverlap(row, col, &toRow, &toCol))
	return;
    
    // Find the screen location of the cell, and adjust it to the print location
    int leftBound = leftOfCol(col);
    int topBound = topOfRow(row);
    int gridBottom = m_rowBoundaries[toRow];
    Boolean hasRowSep = m_io->rowSeparators != NULL &&
	    m_io->rowSeparators[toRow];
    int bottom = max(topBound, gridBottom -
	    (hasRowSep ? getSeparatorWidth() - 1 : 0));
    int gridRight = m_colBoundaries[toCol];
    Boolean hasColSep = m_io->colSeparators != NULL &&
	    m_io->colSeparators[toCol];
    int right = max(leftBound, gridRight -
	    (hasColSep ? getSeparatorWidth() - 1 : 0));
    int xOffset = left - leftBound;
    int yOffset = top - topBound;
    right += xOffset;
    gridRight += xOffset;
    bottom += yOffset;
    gridBottom += yOffset;
    
    // If the cell is hidden don't draw it
    if (left == right || top == bottom)
	return;
        
    // Get the style in which to draw
    SHStyleData style;
    getStyle(row, col, &style);
    
    // Paint the background, if requested.
    if (strcmp(style.psBackground, "1 setgray")) {
	outBuf->AppendF("%s\n", style.psBackground);
	outBuf->AppendF("%d %d %d %d fr\n", left-1, top-1, right - (left-1),
		bottom - (top-1));
    }
    
    // Draw the grid lines as a box, overdrawing the grid lines from the
    // cells above and to the left.  Grid lines are drawn fine (rather
    // than light as they are on the screen), to take advantage of better
    // printer resolution.  Separators are drawn as double lines, rather than
    // full dark as they are on the screen (which would be too dark on paper). 
    outBuf->AppendF("%d %d %d %d gr\n", left-1, top-1, right - (left-1),
		gridBottom - (top-1));
    if (hasColSep)
	outBuf->AppendF("%d %d %d gvl\n", right, top-1, gridBottom - (top-1));
    if (hasRowSep)
	outBuf->AppendF("%d %d %d ghl\n", left-1, bottom, gridRight - (left-1));

    // Get the string to display, and its position in the cell
    char *string = getCellText(row, col, False);
    
    // If this is a toggle button cell, draw either a check or nothing, and
    // return.  The check is sized based on the size of the plain font
    if (style.displayMode == SH_TOGGLE_BUTTON_MODE) {
	if (toggleOnString(string)) {
	    outBuf->AppendF("%s\n", style.psForeground);
	    outBuf->AppendF("%d %d %d drawcheck\n",
		    style.font->ascent + style.font->descent,
		    (left+right)/2, (top+bottom)/2);
	}
	delete [] string;
	return;
    }
    
    // If this is a graphics cell, the interface class will draw it
    int cellMargin = m_highlightWidth + getMarginWidth();
    if (style.displayMode == SH_GRAPHICS_MODE ||
	    style.displayMode == SH_MIXED_MODE) {
	char *cellPS = m_io->PrintCell(row-1, col-1, right - left -
		2*cellMargin, bottom - top - 2*cellMargin);
	if (cellPS != NULL) {
	    outBuf->AppendF("gsave\n");
	    outBuf->AppendF("%d %d translate\n", left + cellMargin,
		    top + cellMargin);
	    outBuf->Append(cellPS);
	    delete [] cellPS;
	    outBuf->Append("\ngrestore\n");
	}
	if (style.displayMode == SH_GRAPHICS_MODE) {
	    delete [] string;
	    return;
	}
    }
	
    // Figure out the position of the text part of the cell
    int stringLen = strlen(string);
    int textLeft = left + cellMargin;
    int textTop = top + cellMargin;
    int textRight = right - 1 - cellMargin;
    int textBottom = bottom - 1 - cellMargin;
    if (style.displayMode == SH_MIXED_MODE) {
	textLeft = style.textLeft < 0 ? textRight + style.textLeft :
		textLeft + style.textLeft;
	textTop = style.textTop < 0 ? textBottom + style.textTop :
		textTop + style.textTop;
	textRight = style.textRight <= 0 ? textRight + style.textRight :
		left + cellMargin + style.textRight;
	textBottom = style.textBottom <= 0 ? textBottom + style.textBottom :
		top + cellMargin + style.textBottom;
    }
    
    // If this is a mixed graphics and text cell, clear the text area
    // with the background color (easier than trying to clip it).
    if (style.displayMode == SH_MIXED_MODE) {
    	outBuf->AppendF("%s\n", style.psBackground);
	outBuf->AppendF("%d %d %d %d fr\n", textLeft, textTop,
		textRight - textLeft, textBottom - textTop);
    }
    
    // Draw the text
    createTextPS(outBuf, string, style.psForeground, style.psFont, style.font,
	    textLeft, textTop, textRight - textLeft, textBottom - textTop,
	    style.textVertAlign, style.textJustify);
    delete [] string;
}

//
// Create postscript code to draw text in a font which matches X font
// 
void _SpreadsheetRec::createTextPS(Buffer *outBuf, const char *string,
	const char *psColor, const char *psFontName, XFontStruct *matchXFont,
	int x, int y, int width, int height, shAlignType vAlign,
	shJustifyType justify)
{
    if (string[0] == '\0')
	return;
    
    int textHeight = matchXFont->ascent + matchXFont->descent;
    int textBottom = y + (vAlign == SH_TOP_ALIGN ? textHeight : 
	    (vAlign == SH_CENTER_ALIGN ? (height-textHeight)/2 + textHeight :
	    height));
    
    // Set the foreground color for drawing the text
    outBuf->AppendF("%s\n", psColor);
    
    // Scale and set font, set clipping, justify and show string
    // ljt/rjt/cjt args:  text x y width height texty fontname size testwidth
    appendQuotedPSString(outBuf, string);
    outBuf->AppendF(" %d %d %d %d %d /%s %d %d %s\n", x, y, width, height,
	    textBottom, psFontName, textHeight, XTextWidth(matchXFont,
	    PS_FONT_CAL_STRING, strlen(PS_FONT_CAL_STRING)),
	    justify == SH_RIGHT_JUSTIFY ? "rjt" :
	    (justify == SH_CENTER_JUSTIFY ? "cjt" : "ljt"));
}

//
// Append string to buffer as a parenthesis quoted PostScript string.
// Parens and backslashes are quoted with backslash.
//
static void appendQuotedPSString(Buffer *outBuf, const char *string)
{
    outBuf->Append("(");
    for (const char *c = string; *c != '\0'; c++) {
	if (*c == '\\' || *c == '(' || *c == ')')
	    outBuf->Append("\\");
	static char str[2] = {'x', '\0'};
	str[0] = *c;
	outBuf->Append(str);
    }
    outBuf->Append(")");
}
