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
// This file contains the spreadsheet widget code for styles, boundary and size
// calculations, and boundary manipulation.  Part of class  _SpreadsheetRec
// declared in spreadsheetP.hxx.
//
#include <stdio.h>
#include "spreadsheetP.hxx"

// Style flags and display modes for built-in styles
static unsigned int BuiltInStyleFlags[SH_N_BUILTIN_STYLES] = {
    0,                          // SH_STY_PLAIN
    SH_TRACK_SELECTION | SH_HEADING_SHADOWS |
       SH_ROW_HEADING_BEHAVIOR | SH_READ_ONLY |
       SH_NO_SELECT,                            // SH_STY_ROW_HEADING,
    SH_TRACK_SELECTION | SH_HEADING_SHADOWS |
       SH_COL_HEADING_BEHAVIOR | SH_READ_ONLY |
       SH_NO_SELECT,                            // SH_STY_COL_HEADING,
    SH_READ_ONLY,                               // SH_STY_READ_ONLY
    0,                                          // SH_STY_BOLD
    SH_BLANK_GRAPHICS,                      // SH_STY_GRAPHIC
    SH_BLANK_GRAPHICS,                      // SH_STY_MIXED
    0,                                          // SH_STY_TOGGLE_BUTTON
    0,                                          // SH_STY_COMBO_BOX
    0,                                          // SH_STY_SPIN_BOX
    0                                           // SH_STY_TA_TEXT_BOX
};
static shDisplayMode BuiltInStyleDisplayModes[SH_N_BUILTIN_STYLES] = {
    SH_TEXT_MODE,       // SH_STY_PLAIN
    SH_TEXT_MODE,       // SH_STY_ROW_HEADING,
    SH_TEXT_MODE,       // SH_STY_COL_HEADING,
    SH_TEXT_MODE,           // SH_STY_READ_ONLY
    SH_TEXT_MODE,       // SH_STY_BOLD
    SH_GRAPHICS_MODE,       // SH_STY_GRAPHIC
    SH_MIXED_MODE,      // SH_STY_MIXED
    SH_TOGGLE_BUTTON_MODE,  // SH_STY_TOGGLE_BUTTON
    SH_COMBO_BOX_MODE,      // SH_STY_COMBO_BOX
    SH_SPIN_BOX_MODE,       // SH_STY_SPIN_BOX
    SH_TA_TEXT_BOX_MODE     // SH_STY_TA_TEXT_BOX
};

// Shorthand for all style memory ownership flags
const int OWNERSHIP_FLAGS = SH_OWNS_PS_FONT | SH_OWNS_PS_FOREGROUND |
        SH_OWNS_PS_BACKGROUND | SH_OWNS_CHOICE_LIST;

// PostScript commands for setting colors
const char *PS_WHITE = "1 setgray";
const char *PS_BLACK = "0 setgray";

inline int max(int a, int b) { return a >= b ? a : b; }
inline int min(int a, int b) { return a <= b ? a : b; }

//
// Initialize the row and column boundary arrays, which hold (unscrolled)
// pixel offsets of the cell dividing lines.  This partitions the spreadsheet
// into cells
//
void _SpreadsheetRec::initRowColBoundaries()
{
    if (m_io == NULL)
    return;

    if (m_rowBoundaries != NULL)
    delete [] m_rowBoundaries;
    if (m_colBoundaries != NULL)
    delete [] m_colBoundaries;

    // Initialize row boundaries
    int y = primitive.highlight_thickness + primitive.shadow_thickness;
    m_rowBoundaries = new int[m_io->nRows];
    m_rowBoundaries[0] = y;
    for (int row = 0; row < m_io->nRows; row++) {
        y += defaultRowHeight(row);
    m_rowBoundaries[row] = y;
    }

    // Initialize column boundaries
    int x = primitive.highlight_thickness + primitive.shadow_thickness;
    m_colBoundaries = new int[m_io->nCols];
    m_colBoundaries[0] = x;
    for (int col = 0; col < m_io->nCols; col++) {
        x += defaultColWidth(col);
    m_colBoundaries[col] = x;
    }
}

//
// Calculate the default width for a column as specified by the interface
// class.  This is a combination of all of the factors affecting column
// width: whether minimum widths or a minimum width has been specified,
// whether they're specified in pixels or characters, and whether there are
// headings which exceed that width and stretch the column
//
int _SpreadsheetRec::defaultColWidth(int col)
{
    if (m_io == NULL ||  m_io->colMinWidths == NULL)
    return 10;

    // For column 0 (automatic headings) measure each row's heading and
    // make everything fit in addition to paying attention to minimum width.
    int separatorWidth = m_io->colSeparators == NULL ? 1 :
        m_io->colSeparators[col] ? getSeparatorWidth() : 1;
    int borderPixels = 2*getMarginWidth() + 2*m_highlightWidth + separatorWidth;
    XFontStruct *headingFont = m_zoomedOut ? m_tinyZoomFont : m_headingFont;
    XFontStruct *boldHeadingFont = m_zoomedOut ? m_tinyZoomFont :
        m_boldHeadingFont;
    if (col == 0) {
    if (m_io->rowHeadingType == SH_NO_HEADING)
        return -1;
    int maxWidth = m_io->colMinWidths[0] < 0 ? - m_io->colMinWidths[0] :
            m_io->colMinWidths[col] * max(headingFont->max_bounds.width,
        boldHeadingFont->max_bounds.width);
    for (int row = 0; row < m_io->nRows; row++) {
        char *text = getCellText(row, 0, False);
        int textLen = strlen(text);
        maxWidth = max(max(maxWidth, XTextWidth(headingFont, text, textLen)),
            XTextWidth(boldHeadingFont, text, textLen));

        delete [] text;
    }
    return maxWidth + borderPixels;
    }

    // For all the other columns, look what the interface class has specified
    // a negative value in colMinWidths means use it in units of pixels
    int minWidth = m_io->colMinWidths[col] < 0 ? - m_io->colMinWidths[col] :
        m_io->colMinWidths[col] * m_fontStruct->max_bounds.width;
    if (m_io->colHeadingType == SH_NO_HEADING)
    return minWidth + borderPixels;
    char *text = getCellText(0, col, False);
    int textLen = strlen(text);
    int retVal =  max(max(minWidth, XTextWidth(headingFont, text, textLen)),
        XTextWidth(boldHeadingFont, text, textLen)) + borderPixels;
    delete [] text;
    return retVal;
}

//
// Calculate the default height for a row as specified by the interface
// class.  This is a combination of all of the factors affecting row
// height: whether row heights have been specified,
// whether they're in pixels or in characters, and if in characters,
// whether it's a heading row or a content row.
//
int _SpreadsheetRec::defaultRowHeight(int row)
{
    if (m_io == NULL || m_io->reqRowHeights == NULL)
    return 50;
    if (row == 0 && m_io->colHeadingType == SH_NO_HEADING)
    return -1;

    int separatorWidth = m_io->rowSeparators == NULL ? 1 :
        m_io->rowSeparators[row] ? getSeparatorWidth() : 1;
    int borderPixels = 2*getMarginWidth() + 2*m_highlightWidth + separatorWidth;
    if (m_io->reqRowHeights[row] < 0)   // negative height value means inPixels
    return -m_io->reqRowHeights[row] + borderPixels;

    // Height is in characters.  For row 0 use heading font
    XFontStruct *fs = m_zoomedOut ? m_tinyZoomFont :
        (row == 0 ? m_headingFont : m_fontStruct);
    return m_io->reqRowHeights[row] * (fs->ascent + fs->descent) + borderPixels;
}

//
// Find the cell corresponding to window coordinates (x, y).  Returns false
// if point is outside of any cell.
//
int _SpreadsheetRec::xyToCell(int x, int y, int *row, int *col)
{
    int decorWid = primitive.highlight_thickness + primitive.shadow_thickness;
    if (x <= decorWid || x >= core.width - decorWid ||
        y <= decorWid || y >= core.height - decorWid)
    return False;

    // Find the row corresponding to y
    int r;
    for (r = 0; r < m_io->nRows; r++) {
    int boundary = m_rowBoundaries[r];
    if (r >= m_io->scrollRow()) {
        boundary -= m_vScrollOffset;
        if (boundary <= m_rowBoundaries[m_io->scrollRow() - 1])
        continue;
    }
    if (boundary <= decorWid)
        continue;
    if (y <= boundary) {
        *row = r;
        break;
    }
    }
    if (r >= m_io->nRows)
    return False;

    // Find the column corresponding to x
    int c;
    for (c = 0; c < m_io->nCols; c++) {
    int boundary = m_colBoundaries[c];
    if (c >= m_io->scrollCol()) {
        boundary -= m_hScrollOffset;
        if (boundary <= m_colBoundaries[m_io->scrollCol() - 1])
        continue;
    }
    if (boundary <= decorWid)
        continue;
    if (x <= boundary) {
        *col = c;
        break;
    }
    }
    if (c >= m_io->nCols)
    return False;

    // If another cell is covering the clicked cell, return that one instead
    int overRow, overCol, toRow, toCol;
    if (m_io->checkOverlap(*row , *col, &toRow, &toCol, &overRow, &overCol)) {
        *row = overRow;
		*col = overCol;
    }
    return True;
}


//
// Return the closest cursor location to x,y is in the entry cell.  posType
// should be one of CURSOR_POS or CHARACTER_POS to indicate whether the caller
// is interested in the character the user is pointing to, or the (between
// characters) cursor position.
//
int _SpreadsheetRec::xyToTextPos(int x, int /*y*/, positionType posType)
{
    // Find the screen location cell text
    char *string;
    XFontStruct *fs;
    int textStart;
    if (!getCellTextData(m_entryRow, m_entryCol, &string, &fs, &textStart))
    return 0;

    // Step through character positions from the beginning of the string
    // to find the character position corresponding to the x coordinate
    int xStep = textStart;
    char *c = string;
    for ( ; *c != '\0'; c++) {
//      int charWidth = fs->per_char[*c].width; // why doesn't this work?
    char ch[2];
    ch[0] = *c;
    ch[1] = '\0';
    int charWidth = XTextWidth(fs, ch, 1);
        if (x < xStep + (posType == CURSOR_POS ? charWidth/2 : charWidth)) {
        delete [] string;
            return c - string;
        }
        xStep += charWidth;
    }
    int strLen = c - string;

    // If the x position was beyond the end of the line, return the position
    // of the end of the line
    delete [] string;
    return strLen;
}

//
// Find the boundaries of a displayed cell in window coordinates.  If the cell
// is not visible, returns False, but still fills in the locations where the
// cell would be if it were visible.  Both the theoretical boundaries (left, top,
// right, bottom), and clipping boundaries that must be applied for drawing in
// the cell (leftClip, topClip, rightClip, bottomClip), are returned.  Right
// and bottom return the pixel of the gridline, or if there's a separator, the
// first pixel of the separator (as opposed to the boundaries arrays, which
// point to the last pixel of the separator).
//
Boolean _SpreadsheetRec::locateCell(int row, int col, int *left, int *top,
        int *right, int *bottom, int *leftClip, int *topClip, int *rightClip,
        int *bottomClip, int *sepWidth, int *sepHeight)
{
    // Check overlapping cell list and possibly either extend cell boundaries
    // or declare the cell invisible by virtue of being overlapped
    if (row < 0 || row >= m_io->nRows || col < 0 || col >= m_io->nCols)
        return False;
    int toRow, toCol;
    if (m_io->checkOverlap(row, col, &toRow, &toCol))
    return False;

    Boolean vScrolling = row >= m_io->scrollRow();
    Boolean hScrolling = col >= m_io->scrollCol();
    int vScrollOffset = vScrolling ? m_vScrollOffset : 0;
    int hScrollOffset = hScrolling ? m_hScrollOffset : 0;
    int decorWid = primitive.highlight_thickness + primitive.shadow_thickness;
    *top = row==0 ? decorWid : m_rowBoundaries[row-1] - vScrollOffset + 1;
    *left = col==0 ? decorWid : m_colBoundaries[col-1] - hScrollOffset + 1;
    int rowSep = m_io->rowSeparators == NULL ? 0 :
        (m_io->rowSeparators[toRow] ? getSeparatorWidth() - 1 : 0);
    *bottom = max(*top, m_rowBoundaries[toRow] - vScrollOffset - rowSep);
    if (sepHeight != NULL)
        *sepHeight = m_io->rowSeparators == NULL ? 0 :
        (m_io->rowSeparators[toRow] ? getSeparatorWidth() : 0);
    int colSep = m_io->colSeparators == NULL ? 0 :
        (m_io->colSeparators[toCol] ? getSeparatorWidth() - 1 : 0);
    *right = max(*left, m_colBoundaries[toCol] - hScrollOffset - colSep);
    if (sepWidth != NULL)
        *sepWidth = m_io->colSeparators == NULL ? 0 :
            (m_io->colSeparators[toCol] ? getSeparatorWidth() : 0);
    *topClip = vScrolling ? (m_io->scrollRow() == 0 ? 0 :
        m_rowBoundaries[m_io->scrollRow()-1]) + 1 : 0;
    *leftClip = hScrolling ? (m_io->scrollCol() == 0 ? 0 :
        m_colBoundaries[m_io->scrollCol()-1]) + 1 : 0;
    *rightClip = core.width - decorWid;
    *bottomClip = core.height - decorWid;
    if (*right <= *left || *bottom <= *top || *bottom < *topClip ||
        *right < *leftClip || *top > *bottomClip || *left > *rightClip)
    return False;
    return True;
}

//
// Return text string and associated information for calculating window
// positions within the text.  Returns False if the cell text is not currently
// visible. Returned values are each optional and can be specified as NULL.
// If string is returned, it MUST BE FREED with delete.
//
Boolean _SpreadsheetRec::getCellTextData(int row, int col, char **string,
    XFontStruct **font, int *startX, int *endX,
    int *textRLeft, int *textRTop, int *textRRight, int *textRBottom,
    int *leftClip, int *topClip, int *rightClip, int *bottomClip)
{
    // Find the screen location of the cell
    int left, top, right, bottom, tClip, lClip, rClip, bClip;
    if (!locateCell(row, col, &left, &top, &right, &bottom,
        &lClip, &tClip, &rClip, &bClip))
    return False;
    int cellMargin = m_highlightWidth + getMarginWidth();

    // Get the string that's currently drawn in the cell
    char *str = getCellText(row, col, False);
    if (string != NULL)
    *string = str;

    // Get the style (font and justification) in which it is drawn, and in the
    // case of SH_MIXED_MODE, the location of the text entry area.  Change the
    // font to bold if this is a tracked heading and the row/column of the
    // selection or entry cell matches.
    SHStyleData style;
    getStyle(row, col, &style);
    XFontStruct *fs = style.font;
    if (style.flags & SH_TRACK_SELECTION && fs == m_headingFont &&
        inRowOrColOfSel(row, col))
    fs = m_boldHeadingFont;
    if (font != NULL)
    *font = fs;

    // Figure out the position of the string in the cell
    int stringLen = strlen(str);
    int textLeft = left + cellMargin;
    int textTop = top + cellMargin;
    int textRight = right - cellMargin;
    int textBottom = bottom - cellMargin;
    if (style.displayMode == SH_MIXED_MODE ||
        style.displayMode == SH_COMBO_BOX_MODE ||
        style.displayMode == SH_SPIN_BOX_MODE ||
        style.displayMode == SH_TA_TEXT_BOX_MODE ||
        (style.displayMode == SH_GRAPHICS_MODE && doListMode())) {
    textLeft = style.textLeft < 0 ? textRight + style.textLeft :
        textLeft + style.textLeft;
    textTop = style.textTop < 0 ? textBottom + style.textTop :
        textTop + style.textTop;
    textRight = style.textRight <= 0 ? textRight + style.textRight :
        left + cellMargin + style.textRight;
    textBottom = style.textBottom <= 0 ? textBottom + style.textBottom :
        top + cellMargin + style.textBottom;
    }
    int textLen = XTextWidth(fs, str, stringLen);
    int textStart = textLeft;
    if (style.textJustify == SH_RIGHT_JUSTIFY)
    textStart = textRight - textLen;
    else if (style.textJustify == SH_CENTER_JUSTIFY)
    textStart = textLeft + (textRight - textLeft) / 2 - textLen / 2;
    if (row == m_entryRow && col == m_entryCol && m_entryPos >= 0)
    textStart -= m_entryScrollOffset;
    int textEnd = textStart + textLen;
    if (startX != NULL)
    *startX = textStart;
    if (endX != NULL)
    *endX = textEnd;
    if (leftClip != NULL)
    *leftClip = lClip;
    if (topClip != NULL)
    *topClip = lClip;
    if (rightClip != NULL)
    *rightClip = rClip;
    if (bottomClip != NULL)
    *bottomClip = rClip;
    if (textRLeft != NULL)
    *textRLeft = textLeft;
    if (textRTop != NULL)
    *textRTop = textTop;
    if (textRRight != NULL)
    *textRRight = textRight;
    if (textRBottom != NULL)
    *textRBottom = textBottom;
    if (string == NULL)
        delete [] str;
    return True;
}

//
// clipMinVis and clipMaxVis find the first (and last) row or column of the
// spreadsheet which is visible in a given dimension subject to both pixel and
// cell constraints.  rowCol selects the dimension (ROW or COL).  scrollRegion
// selects the scrolling or non-scrolling (SCROLLING, FIXED) region of the
// spreadsheet, pixLimit imposes a geometric limit in addition to the
// visible limits of the widget.  cellLimit.imposes an additional limit
// on the row or column.
//
int _SpreadsheetRec::clipMinVis(int rowCol, int scrollRegion, int pixLimit,
        int cellLimit)
{
    // Get boundary array and limits appropriate to either a row or a column
    int *boundaryArray, nEntries, scrollOffset, startCell, endCell, startPix;
    int fixed = scrollRegion == FIXED;
    int decorWid = primitive.highlight_thickness + primitive.shadow_thickness;
    if (rowCol == ROW) {
        boundaryArray = m_rowBoundaries;
    nEntries = m_io->nRows;
    scrollOffset = fixed ? 0 : m_vScrollOffset;
    startCell = fixed ? 0 : m_io->scrollRow();
    endCell = fixed ? m_io->scrollRow() : nEntries;
    startPix = max(fixed || m_io->scrollRow() == 0 ? 0 :
        boundaryArray[m_io->scrollRow()-1] + 1, decorWid);
    } else { // COL
    boundaryArray = m_colBoundaries;
    nEntries = m_io->nCols;
    scrollOffset = fixed ? 0 : m_hScrollOffset;
    startCell = fixed ? 0 : m_io->scrollCol();
    endCell = fixed ? m_io->scrollCol() : nEntries;
    startPix = max(fixed || m_io->scrollCol() == 0 ? 0 :
        boundaryArray[m_io->scrollCol()-1] + 1, decorWid);
    }

    // Iterate through boundary array looking for the first cell which
    // passes both minimum cell and minimum pixel limits
    int pixClip = max(pixLimit, startPix);
    for(int i=max(startCell, cellLimit); i<endCell; i++)
    if (boundaryArray[i] - scrollOffset >= pixClip)
        return i;
    return INT_MAX;
}
int _SpreadsheetRec::clipMaxVis(int rowCol, int scrollRegion, int pixLimit,
        int cellLimit)
{
    // Get boundary array and limits appropriate to either a row or a column
    int *boundaryArray, nEntries, scrollOffset, /*startCell,*/ endCell, endPix;
    int fixed = scrollRegion == FIXED;
    int decorWid = primitive.highlight_thickness + primitive.shadow_thickness;
    if (rowCol == ROW) {
        boundaryArray = m_rowBoundaries;
    nEntries = m_io->nRows;
    scrollOffset = fixed ? 0 : m_vScrollOffset;
    //startCell = fixed ? 0 : m_io->scrollRow();
    endCell = fixed ? m_io->scrollRow()-1 : nEntries-1;
    endPix = min(fixed ? boundaryArray[m_io->scrollRow()-1] :
        boundaryArray[nEntries-1], core.height - decorWid);
    } else { // COL
    boundaryArray = m_colBoundaries;
    nEntries = m_io->nCols;
    scrollOffset = fixed ? 0 : m_hScrollOffset;
    //startCell = fixed ? 0 : m_io->scrollCol();
    endCell = fixed ? m_io->scrollCol()-1 : nEntries-1;
    endPix = min(fixed ? boundaryArray[m_io->scrollCol()-1] :
        boundaryArray[nEntries-1], core.width - decorWid);
    }

    // Iterate from the end of the boundary array looking for the first cell
    // within the cell limits which begins before the maximum pixel limits
    endCell = min(endCell, cellLimit);
    endPix = min(endPix, pixLimit);
//    printf("startCell %d, endCell %d, endPix %d\n", startCell, endCell, endPix);
    for(int i=endCell; i>=0; i--)
    if ((i == 0 ? 0 : boundaryArray[i-1]) - scrollOffset <= endPix)
        return i;
    return -1;
}

//
// Return true if a given row/col is currently hidden (rows are hidden by
// setting them to zero width).
//
Boolean _SpreadsheetRec::hiddenRow(int row)
{
    // provide a fast way of checking if there are ANY hidden rows.
    // returns on the first one found SPR 95700 02-11-2005 MEM
    if (row == INT_MAX)
    {
        for (int rr = 1; rr < m_io->nRows; rr++)
        {
            if (m_rowBoundaries[rr] == m_rowBoundaries[rr-1])
            {
                return True; // found one!
            }
        }
        return False; // there ain't none hidden!
    }

    return m_rowBoundaries[row] == (row == 0 ? 0 : m_rowBoundaries[row-1]);
}
Boolean _SpreadsheetRec::hiddenCol(int col)
{
    // provide a fast way of checking if there are ANY hidden columns.
    // returns on the first one found SPR 95700 02-11-2005 MEM
    if (col == INT_MAX)
    {
        for (int cc = 1; cc < m_io->nCols; cc++)
        {
            if (m_colBoundaries[cc] == m_colBoundaries[cc-1])
            {
                return True; // found one!
            }
        }
        return False; // there ain't none hidden!
    }
    return m_colBoundaries[col] == (col == 0 ? 0 : m_colBoundaries[col-1]);
}

//
// Return the left col boundary of a cell (before scrolling is applied), which
// is the first pixel of the cell contents.
//
int _SpreadsheetRec::leftOfCol(int col)
{
    return col == 0 ? primitive.highlight_thickness +
        primitive.shadow_thickness : m_colBoundaries[col-1] + 1;
}

//
// Return the top row boundary of a cell (before scrolling is applied), which
// is the first pixel of the cell contents.
//
int _SpreadsheetRec::topOfRow(int row)
{
    return row == 0 ? primitive.highlight_thickness +
        primitive.shadow_thickness : m_rowBoundaries[row-1] + 1;
}

//
// Return the scroll offset value (for m_vScrollOffset) required to put
// a given row at the top of the scrolling portion of the spreadsheet
//
int _SpreadsheetRec::rowToScrollOffset(int row)
{
    if (row <= m_io->scrollRow())
    return 0;
    if (row >= m_io->nRows)
    row = m_io->nRows-1;
    return m_rowBoundaries[row-1] - m_rowBoundaries[m_io->scrollRow()-1];
}

//
// Return the scroll offset value (for m_hScrollOffset) required to put
// a given column at the left of the scrolling portion of the spreadsheet
//
int _SpreadsheetRec::colToScrollOffset(int col)
{
    if (col <= m_io->scrollCol())
    return 0;
    if (col >= m_io->nCols)
    col = m_io->nCols-1;
    return m_colBoundaries[col-1] - m_colBoundaries[m_io->scrollCol()-1];
}

//
// Convert a scroll offset value to the spreadsheet row that would be placed at
// the top of the scrolling portion of the spreadsheet given that offset.  If
// the offset does not match an exact row boundary, the index of the first
// complete row is returned, and remainder (if non-null) is set to the pixel
// distance from the top of the spreadsheet that the given offset will place
// the top of the row. Returns an out of bounds row (m_io->nRows) if the offset
// is beyond the end of the last row of the spreadsheet.
//
int _SpreadsheetRec::scrollOffsetToRow(int offset, int *remainder)
{
    int row = m_io->scrollRow();
    for (; row < m_io->nRows; row++) {
    int rowOffset = rowToScrollOffset(row);
    if (rowOffset >= offset) {
        if (remainder != NULL)
        *remainder = rowOffset - offset;
        return row;
    }
    }
    if (remainder != NULL)
    *remainder = offset - m_rowBoundaries[m_io->scrollRow()-1];
    return m_io->nRows;
}

//
// Convert a scroll offset value to the spreadsheet column that would be placed
// at the left of the scrolling portion of the spreadsheet given that offset.
// If the offset does not match an exact column boundary, the index of the
// first complete column is returned, and remainder (if non-null) is set to the
// pixel distance from the top of the spreadsheet that the given offset will
// place the left of the column. Returns an out of bounds column (m_io->nCols)
// if the offset is beyond the end of the last column of the spreadsheet.
//
int _SpreadsheetRec::scrollOffsetToCol(int offset, int *remainder)
{
    int col = m_io->scrollCol();
    for (; col < m_io->nCols; col++) {
    int colOffset = colToScrollOffset(col);
    if (colOffset >= offset) {
        if (remainder != NULL)
        *remainder = colOffset - offset;
        return col;
    }
    }
    if (remainder != NULL)
    *remainder = offset - m_colBoundaries[m_io->scrollCol()-1];
    return m_io->nCols;
}

//
// Returns true if pointer position x,y is within a boundary pick region. If
// the function returns true, one of boundaryRow or boundaryCol will be set to
// the row or column whose right (bottom) boundary should be adjusted. Note
// that this must correspond exactly to the algorithm in updateCursorWindows
// (draw.cxx), or users will be driven insane.
//
Boolean _SpreadsheetRec::inBoundaryDragRegion(int x, int y, int *boundaryRow,
    int *boundaryCol)
{
    // Vertical boundary drag regions
    if (m_io->allowRowResize) {
    int boundaryDragCol = m_io->scrollCol() - 1;
    int headingWidth = 0;
    while (headingWidth < primitive.highlight_thickness +
        primitive.shadow_thickness + 2*BOUNDARY_PICK_DIST)
        headingWidth = m_colBoundaries[boundaryDragCol++];
    if (x > 0 && x < headingWidth) {
        for (int row = 0; row < m_io->nRows; row++) {
        if (hiddenRow(row))
            continue;
        int boundary = m_rowBoundaries[row];
        if (row >= m_io->scrollRow()) {
            boundary -= m_vScrollOffset;
            if (boundary <= m_rowBoundaries[m_io->scrollRow() - 1])
            continue;
        }
        if (boundary > y + BOUNDARY_PICK_DIST)
            break;
        if (boundary >= y - BOUNDARY_PICK_DIST) {
            *boundaryRow = row;
            *boundaryCol = -1;
            return True;
        }
        }
    }
    }

    // Horizontal boundary drag regions
    if (m_io->allowColResize) {
    int boundaryDragRow = m_io->scrollRow() - 1;
    int headingHeight = 0;
    while (headingHeight < primitive.highlight_thickness +
        primitive.shadow_thickness + 2*BOUNDARY_PICK_DIST)
            headingHeight = m_rowBoundaries[boundaryDragRow++];
    if (y > 0 && y < headingHeight) {
        for (int col = 0; col < m_io->nCols; col++) {
        if (hiddenCol(col))
            continue;
        int boundary = m_colBoundaries[col];
        if (col >= m_io->scrollCol()) {
            boundary -= m_hScrollOffset;
            if (boundary <= m_colBoundaries[m_io->scrollCol() - 1])
            continue;
        }
        if (boundary > x + BOUNDARY_PICK_DIST)
            break;
        if (boundary >= x - BOUNDARY_PICK_DIST) {
            *boundaryRow = -1;
            *boundaryCol = col;
            return True;
        }
        }
    }
    }
    return False;
}

//
// Get just the flags of the style for a given cell.  (If efficiency ever
// matters, this can save time by not composing all of the members of the
// style data structure).
//
unsigned int _SpreadsheetRec::getStyleFlags(int row, int col)
{
    SHStyleData style;
    getStyle(row, col, &style);
    return style.flags;
}

//
// Call the user-suplied routine for returning the style of a cell, and
// fill in styleData with the result of resolving the base style and changes
// specified by the user in the FetchCellStyle routine.  styleData will be
// completely overwritten.
//
void _SpreadsheetRec::getStyle(int row, int col, SHStyleData *styleData)
{
    // If styleData owns any memory (users could re-use style records such
    // that we'd get one with owned memory), free it first
    styleData->freeStrings();

    // Get the style information from the user, unless it's row 0 or
    // col 0, in which case generate one.
    SHStyleData userStyleData;
    if (row == 0 && col == 0) {
    userStyleData.baseStyle = SH_STY_COL_HEADING;
    userStyleData.unsetFlags(SH_COL_HEADING_BEHAVIOR);
    } else if (row == 0) {
    userStyleData.baseStyle = SH_STY_COL_HEADING;
    userStyleData.changeTextJustify(SH_CENTER_JUSTIFY);
    } else if (col == 0) {
    userStyleData.baseStyle = SH_STY_ROW_HEADING;
    if (m_io->rowHeadingType == SH_NUMBERED)
        userStyleData.changeTextJustify(SH_RIGHT_JUSTIFY);
    } else {
    // Get a base style from the style region data
    userStyleData.baseStyle = m_io->styleFromRegions(row, col);
    // Fill out the fields in the style structure so the FetchCellStyle may
    // use them.  This style data is then thrown away and computed again by
    // a later call to composeStyleData.  The change data remains blanked
    // with the base style set above.  FetchCellStyle must set change flags
    // to make alterations.  FetchCellStyle may also attach allocated
    // memory, which will get freed when userStyleData is destroyed.
    composeStyleData(&userStyleData, &userStyleData);
    m_io->FetchCellStyle(row-1, col-1, &userStyleData);
    }

    // Put all the style data together (possibly recursively)
    composeStyleData(styleData, &userStyleData);

    // If FetchCellStyle added owned memory to the style, transfer ownership
    // to the returned style
    styleData->flags |= userStyleData.flags & OWNERSHIP_FLAGS;
    userStyleData.flags &= ~OWNERSHIP_FLAGS;

    // If the cell is a combo-box or spin box, the text location needs to be
    // adjusted based on the row and column size
    if (styleData->displayMode == SH_COMBO_BOX_MODE)
        styleData->textRight = - comboBoxIconWidth(row, col);
    else if (styleData->displayMode == SH_SPIN_BOX_MODE)
        styleData->textRight = - spinBoxIconWidth(row, col);
}

//
// Fill in all of the fields of a style data record from a base style and
// (possibly multiple levels of) updates described in styleDataIn.
// styleDataOut is assumed to own no memory, and is given no ownership of
// memory.
//
void _SpreadsheetRec::composeStyleData(SHStyleData *styleDataOut,
    SHStyleData *styleDataIn)
{
    // If the base style is bad print an error and change it to SH_STY_PLAIN
    int baseStyle = styleDataIn->baseStyle;
    if (baseStyle < 0 || baseStyle >= SH_START_PREDEF + SH_N_BUILTIN_STYLES ||
        baseStyle >= m_io->nStyles && baseStyle < SH_START_PREDEF) {
    fprintf(stderr, "Invalid base style: %d\n", baseStyle);
    baseStyle = SH_STY_PLAIN;
    }

    //
    // Fill in initial data from the base style(s), which can be either a built
    // in style or a user style.  If this is a user style, call this routine
    // again recursively to fill in initial data from the user style.
    //
    if (baseStyle < SH_START_PREDEF) {

    // Fill out fields according to a user defined style by calling
    // ourselves recursively with styleDataIn as the base style
    composeStyleData(styleDataOut, &m_io->styleData[baseStyle]);

    } else {

    // Fill out fields according to a built-in base style
    styleDataOut->fieldChangeFlags = 0;
    styleDataOut->flagsToSet = 0;
    styleDataOut->flagsToClear = 0;
    styleDataOut->flags = BuiltInStyleFlags[baseStyle-SH_START_PREDEF];
    styleDataOut->displayMode =
        BuiltInStyleDisplayModes[baseStyle-SH_START_PREDEF];
    styleDataOut->textJustify = SH_LEFT_JUSTIFY;
    styleDataOut->textVertAlign = SH_BOTTOM_ALIGN;
    Boolean isHeading = baseStyle == SH_STY_ROW_HEADING ||
        baseStyle == SH_STY_COL_HEADING;
    styleDataOut->font = baseStyle == SH_STY_BOLD ? m_boldFontStruct :
        (isHeading ? m_headingFont : m_fontStruct);
    styleDataOut->psFont = baseStyle == SH_STY_BOLD ? m_psBoldFont :
        (isHeading ? m_psHeadingFont : m_psPlainFont);
    styleDataOut->background = isHeading ? m_headingBGPixel : m_background;
    styleDataOut->psBackground = isHeading ? m_psHeadingBGColor :
        (char *)PS_WHITE;
    styleDataOut->foreground = baseStyle == SH_STY_TOGGLE_BUTTON ?
        m_controlFGPixel :
        (isHeading ? m_headingFGPixel : primitive.foreground);

    styleDataOut->controlColor = m_controlPixel;
    styleDataOut->psForeground = (char *)PS_BLACK;
    styleDataOut->borderMarkColor = m_borderMarkPixel;
    styleDataOut->marker1Color = m_marker1Pixel;
    styleDataOut->marker2Color = m_marker2Pixel;
    styleDataOut->marker3Color = m_marker3Pixel;
    styleDataOut->topShadowColor = isHeading ? m_headTopShadPixel :
        m_controlTopShadPixel;
    styleDataOut->bottomShadowColor = isHeading ? m_headBottomShadPixel :
        m_controlBottomShadPixel;
    styleDataOut->stringLimit = INT_MAX;
    styleDataOut->nChoices = 0;
    styleDataOut->choiceList = NULL;
    styleDataOut->textLeft = 0;
    styleDataOut->textTop = 0;
    styleDataOut->textRight = 0;
    styleDataOut->textBottom = 0;
    styleDataOut->marker1_corners = SH_MK1_BOTRIGHT;
    styleDataOut->marker2_display = SH_MK2_UNDERLINE;
    styleDataOut->marker3_display = 0;
    }
    styleDataOut->baseStyle = baseStyle;

    // Update changed fields requested in styleDataIn
    unsigned int fieldChangeFlags = styleDataIn->fieldChangeFlags;
    if (fieldChangeFlags & SH_CHANGE_DISPLAY_MODE)
    styleDataOut->displayMode = styleDataIn->displayMode;
    if (fieldChangeFlags & SH_CHANGE_FONT)
    styleDataOut->font = styleDataIn->font;
    if (fieldChangeFlags & SH_CHANGE_PS_FONT)
    styleDataOut->psFont = styleDataIn->psFont;
    if (fieldChangeFlags & SH_CHANGE_FOREGROUND)
    styleDataOut->foreground = styleDataIn->foreground;
    if (fieldChangeFlags & SH_CHANGE_BACKGROUND)
    styleDataOut->background = styleDataIn->background;
    if (fieldChangeFlags & SH_CHANGE_CONTROL_COLOR)
    styleDataOut->controlColor = styleDataIn->controlColor;
    if (fieldChangeFlags & SH_CHANGE_PS_BACKGROUND)
    styleDataOut->psBackground = styleDataIn->psBackground == NULL ?
        (char *)PS_WHITE : styleDataIn->psBackground;
    if (fieldChangeFlags & SH_CHANGE_PS_FOREGROUND)
    styleDataOut->psForeground = styleDataIn->psForeground == NULL ?
        (char *)PS_BLACK : styleDataIn->psForeground;
    if (fieldChangeFlags & SH_CHANGE_BORDER_MARK_COLOR)
    styleDataOut->borderMarkColor = styleDataIn->borderMarkColor;
    if (fieldChangeFlags & SH_CHANGE_MARKER_1_COLOR)
    styleDataOut->marker1Color = styleDataIn->marker1Color;
    if (fieldChangeFlags & SH_CHANGE_MARKER_2_COLOR)
    styleDataOut->marker2Color = styleDataIn->marker2Color;
    if (fieldChangeFlags & SH_CHANGE_MARKER_3_COLOR)
    styleDataOut->marker3Color = styleDataIn->marker3Color;
    if (fieldChangeFlags & SH_CHANGE_TOP_SHADOW_COLOR)
    styleDataOut->topShadowColor = styleDataIn->topShadowColor;
    if (fieldChangeFlags & SH_CHANGE_BOTTOM_SHADOW_COLOR)
    styleDataOut->bottomShadowColor = styleDataIn->bottomShadowColor;
    if (fieldChangeFlags & SH_CHANGE_TEXT_JUSTIFY)
    styleDataOut->textJustify = styleDataIn->textJustify;
    if (fieldChangeFlags & SH_CHANGE_TEXT_VERT_ALIGN)
    styleDataOut->textVertAlign = styleDataIn->textVertAlign;
    if (fieldChangeFlags & SH_CHANGE_STRING_LIMIT)
    styleDataOut->stringLimit = styleDataIn->stringLimit;
    if (fieldChangeFlags & SH_CHANGE_CHOICE_LIST) {
    styleDataOut->choiceList = styleDataIn->choiceList;
    styleDataOut->nChoices = styleDataIn->nChoices;
    }
    if (fieldChangeFlags & SH_CHANGE_TEXT_LOCATION) {
    styleDataOut->textLeft = styleDataIn->textLeft;
    styleDataOut->textTop = styleDataIn->textTop;
    styleDataOut->textRight = styleDataIn->textRight;
    styleDataOut->textBottom = styleDataIn->textBottom;
    }
    if (fieldChangeFlags & SH_CHANGE_MARKER1_CORNER )
    styleDataOut->marker1_corners  = styleDataIn->marker1_corners;
    if (fieldChangeFlags & SH_CHANGE_MARKER2_DRAW )
    styleDataOut->marker2_display = styleDataIn->marker2_display;
    if (fieldChangeFlags & SH_CHANGE_MARKER3_DRAW )
    styleDataOut->marker3_display = styleDataIn->marker3_display;

    // For 50% zoom, override all font choices with the tiny zoom font
    if (m_zoomedOut)
    styleDataOut->font = m_tinyZoomFont;

    // Remove unset flags
    styleDataOut->flags &= ~styleDataIn->flagsToClear;

    // Add newly set flags
    styleDataOut->flags |= styleDataIn->flagsToSet;

    // Never propagate ownership flags
    styleDataOut->flags &= ~OWNERSHIP_FLAGS;
}

//
// Show hidden rows between and adjacent to the range fromRow - toRow
// (inclusive of toRow).
//
void _SpreadsheetRec::showRows(int fromRow, int toRow, Boolean suppressRedraw)
{
    fromRow = max(1, fromRow);
    toRow = min(m_io->nRows - 1, toRow);
    int delta = 0;
    int row = fromRow;
    for (; row <= toRow; row++) {
    if (m_rowBoundaries[row] ==  m_rowBoundaries[row-1] - delta) {
        m_rowBoundaries[row] += delta + defaultRowHeight(row);
        delta += defaultRowHeight(row);
    } else
        m_rowBoundaries[row] += delta;
    }
    for (; row < m_io->nRows; row++)
    m_rowBoundaries[row] += delta;
    updateVScrollBarParams();
    m_io->VScrolledEvent();// 117259 2007-11-09 MEM
    updateCursorWindows();
    if (!suppressRedraw)
        drawCells(fromRow, 0, INT_MAX, INT_MAX);
}

//
// Show hidden Columns between and adjacent to the range fromRow - toRow
// (inclusive of toRow).
//
void _SpreadsheetRec::showCols(int fromCol, int toCol, Boolean suppressRedraw)
{
    fromCol = max(1, fromCol);
    toCol = min(m_io->nCols - 1, toCol);
    int delta = 0;
    int col = fromCol;
    for (; col <= toCol; col++) {
    if (m_colBoundaries[col] ==  m_colBoundaries[col-1] - delta) {
        m_colBoundaries[col] += delta + defaultColWidth(col);
        delta += defaultColWidth(col);
    } else
        m_colBoundaries[col] += delta;
    }
    for (; col < m_io->nCols; col++)
    m_colBoundaries[col] += delta;
    updateHScrollBarParams();
    m_io->HScrolledEvent();// 117259 2007-11-09 MEM
    updateCursorWindows();
    if (!suppressRedraw)
        drawCells(0, fromCol, INT_MAX, INT_MAX);
}

//
// Hide rows fromRow thru toRow (inclusive of toRow)
//
void _SpreadsheetRec::hideRows(int fromRow, int toRow, Boolean suppressRedraw)
{
    fromRow = max(1, fromRow);
    toRow = min(m_io->nRows - 1, toRow);
    int delta = m_rowBoundaries[toRow] - m_rowBoundaries[fromRow-1];
    int row = fromRow;
    for (; row <= toRow; row++)
    m_rowBoundaries[row] = m_rowBoundaries[fromRow-1];
    for (; row < m_io->nRows; row++)
    m_rowBoundaries[row] -= delta;
    updateVScrollBarParams();
    m_io->VScrolledEvent();// 117259 2007-11-09 MEM
    updateCursorWindows();
    if (!suppressRedraw)
        drawCells(fromRow, 0, INT_MAX, INT_MAX);
}

//
// Hide columns fromCol thru toCol (inclusive of toCol)
//
void _SpreadsheetRec::hideCols(int fromCol, int toCol, Boolean suppressRedraw)
{
    fromCol = max(1, fromCol);
    toCol = min(m_io->nCols - 1, toCol);
    int delta = m_colBoundaries[toCol] - m_colBoundaries[fromCol-1];
    int col = fromCol;
    for (; col <= toCol; col++)
    m_colBoundaries[col] = m_colBoundaries[fromCol-1];
    for (; col < m_io->nCols; col++)
    m_colBoundaries[col] -= delta;
    updateHScrollBarParams();
    m_io->HScrolledEvent();
    updateCursorWindows();
    if (!suppressRedraw)
        drawCells(0, fromCol, INT_MAX, INT_MAX);
}

//
// Hide selected rows or columns.  Note that the selection must explicitly be
// a row or column selection (a plain one would be ambiguous as to whether the
// user meant row or column).
//
void _SpreadsheetRec::hideSelected()
{
    if (m_io == NULL || m_selTop == -1)
    return;

    if (m_selBottom == INT_MAX)             // Column selection
    hideCols(m_selLeft, m_selRight);
    else if (m_selRight == INT_MAX)         // Row selection
    hideRows(m_selTop, m_selBottom);
}

//
// Show selected hidden rows or columns, and those adjacent to selected
// rows or columns.
//
void _SpreadsheetRec::showHidden()
{
    if (m_io == NULL || m_selTop == -1)
    return;

    // Extend selection to touch hidden columns on either side
    if (m_selBottom == INT_MAX) { // Column selection
    int left = m_selLeft;
    while (left > 1 && hiddenCol(left - 1))
        left--;
    int right = m_selRight;
    while (right < m_io->nCols - 1 && hiddenCol(right + 1))
        right++;
    showCols(left, right);
    } else if (m_selRight == INT_MAX) { // Row selection
    int top = m_selTop;
    while (top > 1 && hiddenRow(top - 1))
        top--;
    int bottom = m_selBottom;
    while (bottom < m_io->nRows - 1 && hiddenRow(bottom + 1))
        bottom++;
    showRows(top, bottom);
    }
}

//
// Return to normal full-sized spreadsheet display
//
void _SpreadsheetRec::zoomIn()
{
    // zooming twice would be a disaster
    if (!m_zoomedOut)
    return;

    // Save the pixel-calibrated scroll positions in row/col number + offset
    // form for recalculating scroll position, later
    int topRowOffset;
    int topRow = scrollOffsetToRow(m_vScrollOffset, &topRowOffset);
    int leftColOffset;
    int leftCol = scrollOffsetToCol(m_hScrollOffset, &leftColOffset);

    // Scale each row height up by around 50%.  Cells are scaled in
    // height by the difference in font height between the plain font (content
    // cells) or heading font (heading cells) and the tiny zoom font, and any
    // remaining interior area is scaled by exactly 50%
    int decorWid = primitive.highlight_thickness + primitive.shadow_thickness;
    int cellMargin = m_highlightWidth + m_marginWidth;
    int tinyCellMargin = m_highlightWidth;
    int y = decorWid;
    int tinyFontHeight = m_tinyZoomFont->ascent + m_tinyZoomFont->descent;
    int headingFontHeight = m_headingFont->ascent + m_headingFont->descent;
    int *newRowBoundaries = new int[m_io->nRows];
    if (m_rowBoundaries[0] > decorWid) {
    int stdHeight = 2*tinyCellMargin + tinyFontHeight + 1;
    int newStdHeight = 2*cellMargin + headingFontHeight + 1;
    if (m_io->rowSeparators != NULL && m_io->rowSeparators[0])
        newStdHeight += m_separatorWidth - 1;
    int actualHeight = m_rowBoundaries[0] - decorWid;
    if (actualHeight < stdHeight)
        y += actualHeight * 2;
    else if (actualHeight == stdHeight)
        y += newStdHeight;
    else
        y += newStdHeight + (actualHeight - stdHeight) * 2;
    }
    newRowBoundaries[0] = y;
    int plainFontHeight = m_fontStruct->ascent + m_fontStruct->descent;
    for (int row = 1; row < m_io->nRows; row++) {
    int stdHeight = 2*tinyCellMargin + tinyFontHeight + 1;
    int newStdHeight = 2*cellMargin + plainFontHeight + 1;
    if (m_io->rowSeparators != NULL && m_io->rowSeparators[row])
        newStdHeight += m_separatorWidth - 1;
    int actualHeight = m_rowBoundaries[row] - m_rowBoundaries[row-1];
    if (actualHeight < stdHeight)
        y += actualHeight * 2;
    else if (actualHeight == stdHeight)
        y += newStdHeight;
    else
        y += newStdHeight + (actualHeight - stdHeight) * 2;
    newRowBoundaries[row] = y;
    }
    delete [] m_rowBoundaries;
    m_rowBoundaries = newRowBoundaries;

    // Scale each column width up by 50% (font widths are much farther off
    // from a 50% match, and people don't care nearly as much about losing
    // a few characters as losing part of a line, so we just scale by 50%
    // regardless of the font.
    int *newColBoundaries = new int[m_io->nCols];
    int x = decorWid;
    if (m_colBoundaries[0] > decorWid)
    x += (m_colBoundaries[0] - decorWid) * 2;
    newColBoundaries[0] = x;
    for (int col = 1; col < m_io->nCols; col++) {
    x += (m_colBoundaries[col] - m_colBoundaries[col-1]) * 2;
    newColBoundaries[col] = x;
    }
    delete [] m_colBoundaries;
    m_colBoundaries = newColBoundaries;

    // Scale the scroll positions
    m_vScrollOffset = rowToScrollOffset(topRow) - topRowOffset * 2;
    m_hScrollOffset = colToScrollOffset(leftCol) - leftColOffset * 2;

    m_zoomedOut = False;
    drawCells();
    updateHScrollBarParams();
    m_io->HScrolledEvent();// 117259 2007-11-09 MEM
    updateVScrollBarParams();
    m_io->VScrolledEvent();// 117259 2007-11-09 MEM
}

//
// Zoom out, view the spreadsheet in miniature 50% size
//
void _SpreadsheetRec::zoomOut()
{
    // zooming twice would be a disaster
    if (m_zoomedOut)
    return;

    // Save the pixel-calibrated scroll positions in row/col number + offset
    // form for recalculating scroll position, later
    int topRowOffset;
    int topRow = scrollOffsetToRow(m_vScrollOffset, &topRowOffset);
    int leftColOffset;
    int leftCol = scrollOffsetToCol(m_hScrollOffset, &leftColOffset);

    // Scale the spreadsheet height down by around 50%.  Cells are scaled in
    // height by the difference in font height between the plain font (content
    // cells) or heading font (heading cells) and the tiny zoom font, and any
    // remaining interior area is scaled by exactly 50%
    int decorWid = primitive.highlight_thickness + primitive.shadow_thickness;
    int cellMargin = m_highlightWidth + m_marginWidth;
    int tinyCellMargin = m_highlightWidth;
    int y = decorWid;
    int tinyFontHeight = m_tinyZoomFont->ascent + m_tinyZoomFont->descent;
    int headingFontHeight = m_headingFont->ascent + m_headingFont->descent;
    int *newRowBoundaries = new int[m_io->nRows];
    if (m_rowBoundaries[0] > decorWid) {
    int stdHeight = 2*cellMargin + headingFontHeight + 1;
    if (m_io->rowSeparators != NULL && m_io->rowSeparators[0])
        stdHeight += m_separatorWidth - 1;
    int newStdHeight = 2*tinyCellMargin + tinyFontHeight + 1;
    int actualHeight = m_rowBoundaries[0] - decorWid;
    if (actualHeight < stdHeight)
        y += actualHeight / 2;
    else if (actualHeight == stdHeight)
        y += newStdHeight;
    else
        y += newStdHeight + (actualHeight - stdHeight) / 2;
    }
    newRowBoundaries[0] = y;
    int plainFontHeight = m_fontStruct->ascent + m_fontStruct->descent;
    for (int row = 1; row < m_io->nRows; row++) {
    int stdHeight = 2*cellMargin + plainFontHeight + 1;
    if (m_io->rowSeparators != NULL && m_io->rowSeparators[row])
        stdHeight += m_separatorWidth - 1;
    int newStdHeight = 2*tinyCellMargin + tinyFontHeight + 1;
    int actualHeight = m_rowBoundaries[row] - m_rowBoundaries[row-1];
    if (actualHeight < stdHeight)
        y += actualHeight / 2;
    else if (actualHeight == stdHeight)
        y += newStdHeight;
    else
        y += newStdHeight + (actualHeight - stdHeight) / 2;
    newRowBoundaries[row] = y;
    }
    delete [] m_rowBoundaries;
    m_rowBoundaries = newRowBoundaries;

    // Scale each column width down by 50% (font widths are much farther off
    // from a 50% match, and people don't care nearly as much about losing
    // a few characters as losing part of a line, so we just scale by 50%
    // regardless of the font.
    int *newColBoundaries = new int[m_io->nCols];
    int x = decorWid;
    if (m_colBoundaries[0] > decorWid)
    x += (m_colBoundaries[0] - decorWid) / 2;
    newColBoundaries[0] = x;
    for (int col = 1; col < m_io->nCols; col++) {
    x += (m_colBoundaries[col] - m_colBoundaries[col-1]) / 2;
    newColBoundaries[col] = x;
    }
    delete [] m_colBoundaries;
    m_colBoundaries = newColBoundaries;

    // Scale the scroll positions
    m_vScrollOffset = rowToScrollOffset(topRow) - topRowOffset / 2;
    m_hScrollOffset = colToScrollOffset(leftCol) - leftColOffset / 2;

    m_zoomedOut = True;
    drawCells();
}

SHStyleData::SHStyleData(int base, int set, int clear)
  :
  baseStyle(base),
  fieldChangeFlags(0),
  flagsToSet(set),
  flagsToClear(clear),
  flags(0),
  displayMode(SH_TEXT_MODE),
  textJustify(SH_LEFT_JUSTIFY),
  textVertAlign(SH_BOTTOM_ALIGN),
  font(0),
  background(0),
  foreground(0),
  controlColor(0),
  borderMarkColor(0),
  marker1Color(0),
  marker2Color(0),
  marker3Color(0),
  topShadowColor(0),
  bottomShadowColor(0),
  psFont(0),
  psForeground(0),
  psBackground(0),
  choiceList(0),
  nChoices(0),
  stringLimit(0),
  textLeft(0),
  textTop(0),
  textRight(0),
  textBottom(0),
  marker1_corners(0),
  marker2_display(SH_MK2_BOX),
  marker3_display(0)
{
  baseStyle = base;
  fieldChangeFlags = 0;
  flagsToSet = set;
  flagsToClear = clear;
  flags = 0;
}
SHStyleData::SHStyleData(const SHStyleData *from)
{
  flags = 0;
  copyFrom(from);
}
SHStyleData::~SHStyleData()
{
    freeStrings();
}

void SHStyleData::freeStrings()
{
    if (flags & SH_OWNS_PS_FONT)
    delete [] psFont;
    if (flags & SH_OWNS_PS_FOREGROUND)
    delete [] psForeground;
    if (flags & SH_OWNS_PS_BACKGROUND)
    delete [] psBackground;
    if (flags & SH_OWNS_CHOICE_LIST) {
    for (int i = 0; i < nChoices; i++)
        delete [] choiceList[i];
    delete [] choiceList;
    }
}

//
// Copy a style record, either copying all strings.  The string contents of
// the style can either be owned, or refer back to the originating style. The
// only valid use for strings not owned by the style(copyStrings=False) is the
// internal style fetching and composition routines.  User created styles
// should always own their strings.
//
void SHStyleData::copyFrom(const SHStyleData *from, Boolean copyStrings)
{
    freeStrings();
    memcpy(this, from, sizeof(SHStyleData));
    flags &= ~OWNERSHIP_FLAGS;
    if (copyStrings) {
    if (fieldChangeFlags & SH_CHANGE_PS_FONT) {
        psFont = SHStrDup(from->psFont);
        flags |= SH_OWNS_PS_FONT;
    }
    if (fieldChangeFlags & SH_CHANGE_PS_FOREGROUND) {
        psForeground = SHStrDup(from->psForeground);
        flags |= SH_OWNS_PS_FOREGROUND;
    }
    if (fieldChangeFlags & SH_CHANGE_PS_BACKGROUND) {
        psBackground = SHStrDup(from->psBackground);
        flags |= SH_OWNS_PS_BACKGROUND;
    }
    if (fieldChangeFlags & SH_CHANGE_CHOICE_LIST) {
        flags |= SH_OWNS_CHOICE_LIST;
        choiceList = new char *[from->nChoices];
        for (int i = 0; i < from->nChoices; i++)
        choiceList[i] = SHStrDup(from->choiceList[i]);
    }
    }
}

void SHStyleData::changeBaseStyle(int style)
{
    baseStyle = style;
}
void SHStyleData::setFlags(unsigned int newFlags)
{
    flagsToSet |= newFlags;
}
void SHStyleData::unsetFlags(unsigned int removeFlags)
{
    flagsToClear |= removeFlags;
}

//
// Convenience functions for changing style attributes, sets both data and
// fieldChange flag to apply the field to the base style.  Fields which can
// contain allocated memory have optional "copy" parameter, which allows
// the style to point to either static data, or manage a copy of the data.
//
void SHStyleData::changeFont(XFontStruct *newFont)
{
    fieldChangeFlags |= SH_CHANGE_FONT; font = newFont;
}
void SHStyleData::changeTextJustify(shJustifyType newJustify)
{
    fieldChangeFlags |= SH_CHANGE_TEXT_JUSTIFY;
    textJustify = newJustify;
}
void SHStyleData::changeTextVertAlign(shAlignType newAlign)
{
    fieldChangeFlags |= SH_CHANGE_TEXT_VERT_ALIGN;
    textVertAlign = newAlign;
}
void SHStyleData::changeDisplayMode(shDisplayMode newMode)
{
    fieldChangeFlags |= SH_CHANGE_DISPLAY_MODE;
    displayMode = newMode;
}
void SHStyleData::changeBackground(Pixel newColor)
{
    fieldChangeFlags |= SH_CHANGE_BACKGROUND; background = newColor;
}
void SHStyleData::changeForeground(Pixel newColor)
{
    fieldChangeFlags |= SH_CHANGE_FOREGROUND;
    foreground = newColor;
}
void SHStyleData::changeControlColor(Pixel newColor)
{
    fieldChangeFlags |= SH_CHANGE_CONTROL_COLOR;
    controlColor = newColor;
}
void SHStyleData::changeBorderMarkColor(Pixel newColor)
{
    fieldChangeFlags |= SH_CHANGE_BORDER_MARK_COLOR;
    borderMarkColor = newColor;
}
void SHStyleData::changeMarker1Color(Pixel newColor)
{
    fieldChangeFlags |= SH_CHANGE_MARKER_1_COLOR;
    marker1Color = newColor;
}
void SHStyleData::changeMarker2Color(Pixel newColor)
{
    fieldChangeFlags |= SH_CHANGE_MARKER_2_COLOR;
    marker2Color = newColor;
}
void SHStyleData::changeMarker1Corners ( int value )
{
    fieldChangeFlags |= SH_CHANGE_MARKER1_CORNER;
    marker1_corners = value;
}
void SHStyleData::changeMarker2Display ( shMarker2Display value )
{
    fieldChangeFlags |= SH_CHANGE_MARKER2_DRAW;
    marker2_display = value;
}

void SHStyleData::changeTopShadowColor(Pixel newColor)
{
    fieldChangeFlags |= SH_CHANGE_TOP_SHADOW_COLOR;
    topShadowColor = newColor;
}
void SHStyleData::changeBottomShadowColor(Pixel newColor)
{
    fieldChangeFlags |= SH_CHANGE_BOTTOM_SHADOW_COLOR;
    bottomShadowColor = newColor;
}

void SHStyleData::changeChoiceList(const char **choices, int length,
    Boolean copy)
{
    fieldChangeFlags |= SH_CHANGE_CHOICE_LIST;
    if (flags & SH_OWNS_CHOICE_LIST) {
    for (int i = 0; i < nChoices; i++)
        delete [] choiceList[i];
    delete choiceList;
    }
    if (copy) {
    flags |= SH_OWNS_CHOICE_LIST;
    choiceList = new char *[length];
    for (int i = 0; i < length; i++)
        choiceList[i] = SHStrDup(choices[i]);
    } else {
    flags &= ~SH_OWNS_CHOICE_LIST;
    choiceList = (char **)choices;
    }
    nChoices = length;
}
void SHStyleData::changeTextLocation(int left, int top, int right, int bottom)
{
    fieldChangeFlags |= SH_CHANGE_TEXT_LOCATION;
    textLeft = left; textTop = top; textRight = right; textBottom = bottom;
}
