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
// This file contains a C++ class which defines the interface to the
// spreadsheet widget.  A standard widget interface would have been
// cumbersome, mostly because of the number and complexity of its callbacks.
// Xt callbacks are limited to one single argument, so they often require
// tedious argument packaging.  Using a C++ class allows callbacks to be
// specified as C++ virtual functions, with nice normal argument lists.
//
#include <stdio.h>
#include <X11/Intrinsic.h>
#include "spreadsheetP.hxx"
#include <Xm/CutPaste.h>

static char **copyStringList(const char **list, int length);
static void freeStringList(char **list, int length);
inline int max(int a, int b) { return a >= b ? a : b; }
inline int min(int a, int b) { return a <= b ? a : b; }

// Increment and decrement integer values which may be pegged to INT_MAX,
// preventing overflow on increment, and maintaining the peg on decrement.
inline void incrLimited(int &var, int by) { var += min(by, INT_MAX - var); }
inline void decrLimited(int &var, int by) { if (var != INT_MAX) var -= by; }

SpreadsheetInterface::SpreadsheetInterface()
{
    nRows = 1;
    nCols = 1;
    widget = NULL;
    colHeadings = NULL;
    colHeadingType = SH_NO_HEADING;
    colHeadingStart = 0;
    rowHeadings = NULL;
    rowHeadingType = SH_NO_HEADING;
    rowHeadingStart = 0;
    colMinWidths = new int [1];
    colMinWidths[0] = DEFAULT_COL_0_WIDTH;
    reqRowHeights = new int [1];
    reqRowHeights[0] = 1;
    maxVisRow = -1;
    maxVisCol = -1;
    minVisRow = -1;
    minVisCol = -1;
    showNextRowMax = False;
    showNextColMax = False;
    showNextRowMin = False;
    showNextColMin = False;
    predictedRowSize = 1;
    predictedColSize = DEFAULT_COLUMN_WIDTH;
    startScrollCol = 1;
    startScrollRow = 1;
    nStyles = 0;
    styleData = NULL;
    nStyleRegions = 0;
    styleRegions = NULL;
    // nOverlaps = 0;
    overlaps = new overlap_array; // 3-7-03 VG
    allowRowResize = True;
    allowColResize = True;
    dragMoveMinRow = INT_MAX;
    dragMoveMinCol = INT_MAX;
    rowSeparators = NULL;
    colSeparators = NULL;
    psPrologString = NULL;
    seek_row = 0;  // seek current locus
    seek_col = 0;  // seek  current locus
    seek_pos = 0;  // seek  current locus
    seek_top = 0; // seek  limit range top
    seek_bottom = INT_MAX; // seek  limit range bottom
    seek_left = 0; // seek  limit range left side
    seek_right = INT_MAX; // seek  limit range right side

    pasteHandler = NULL;
#ifndef NO_UNDO
    undoList = NULL;
    undoRowDragOk = True;
    undoColDragOk = True;
#endif

    lastMouseRow = SH_NOT_IN_CELL;
    lastMouseCol = SH_NOT_IN_CELL;
}

SpreadsheetInterface::~SpreadsheetInterface()
{
    if (colHeadings != NULL)
	freeStringList(colHeadings, nCols-1);
    if (rowHeadings != NULL)
    	freeStringList(rowHeadings, nRows-1);
    if (colMinWidths != NULL)
	delete [] colMinWidths;
    if (reqRowHeights != NULL)
	delete [] reqRowHeights;
    if (styleData != NULL)
    	delete [] styleData;
    if (styleRegions != NULL)
	delete [] styleRegions;
    if (overlaps != NULL)
	delete overlaps;
    if (rowSeparators != NULL)
	delete [] rowSeparators;
    if (colSeparators != NULL)
	delete [] colSeparators;
    if (psPrologString != NULL)
	delete [] psPrologString;
}

// caches the last BG menu mouse click local. set to SH_NOT_IN_CELL to indicate not set
void SpreadsheetInterface::SetBGMouseCoords(int row, int col)
{
    lastMouseRow = row;
    lastMouseCol = col;
}

// return the cached last  BG menu mouse click local. May be SH_NOT_IN_CELL if not set
void SpreadsheetInterface::GetBGMouseCoords(int& row, int& col)
{
    row = lastMouseRow;
    col = lastMouseCol;
}
//
// Callback functions for subclasses.  Either do nothing, or warn that
// nothing is being done and the subclass should be doing something.
//
Boolean SpreadsheetInterface::StoreCellText(int, int, const char *, Boolean, SHUndoEvent*)
{
    fprintf(stderr, "Spreadsheet interface has no StoreCellText method\n");
    return False;
}
char *SpreadsheetInterface::FetchCellText(int, int, Boolean, Boolean)
{
    fprintf(stderr, "Spreadsheet interface has no FetchCellText method\n");
    return NULL;
}
void SpreadsheetInterface::DrawCell(int, int)
{
    // No action.  SH_MIXED_MODE can be used just to position text, so a
    // spreadsheet with graphics but no drawing routine is reasonable.
}
char *SpreadsheetInterface::PrintCell(int, int, int, int)
{
    return NULL; // Leave cell undrawn on printout
}
void SpreadsheetInterface::FetchCellStyle(int, int, SHStyleData *)
{
    // No action, doing nothing accepts the style as-is.
}
Boolean SpreadsheetInterface::FetchCellOverlap(int, int, int&, int&, int&, int&)
{
    return False;   // No action if subclass doesn't define this
}
void SpreadsheetInterface::GenerateChoices(int, int, SHStyleData *)
{
    // No action, doing nothing accepts the style choice list as-is.
}
Boolean SpreadsheetInterface::MouseEvent(int, int, XEvent *)
{
    return False;   // No action if subclass doesn't define this
}
Boolean SpreadsheetInterface::KeyEvent(int, int, const char *, XEvent *)
{
    return False;   // No action if subclass doesn't define this
}
void SpreadsheetInterface::ProcessInsertRows(int, int)
{
    // No action if subclass doesn't define this
}
void SpreadsheetInterface::ProcessDeleteRows(int, int)
{
    // No action if subclass doesn't define this
}
void SpreadsheetInterface::ProcessInsertCols(int, int)
{
    // No action if subclass doesn't define this
}
void SpreadsheetInterface::ProcessDeleteCols(int, int)
{
    // No action if subclass doesn't define this
}
shDragResult SpreadsheetInterface::ProcessRowDrag(int, int, int)
{
    return SH_DRAG_TYPICAL;   // No action if subclass doesn't define this
}
shDragResult SpreadsheetInterface::ProcessColDrag(int, int, int)
{
    return SH_DRAG_TYPICAL;   // No action if subclass doesn't define this
}
void SpreadsheetInterface::CompleteEntry(int, int)
{
    // No action if subclass doesn't define this
}
void SpreadsheetInterface::SelectionChange()
{
    // No action if subclass doesn't define this
}
void SpreadsheetInterface::EntryCellChange(int, int)
{
    // No action if subclass doesn't define this
}
void SpreadsheetInterface::PostBGMenu(int, int, XEvent *)
{
    // No action if subclass doesn't define this
}

// SPR 112323 02-21-2007 MEM ask the derived sheet if this is ok
Boolean SpreadsheetInterface::CanEntryCellChange(int, int)
{
	return True;
}

void SpreadsheetInterface::CtrlMouseLEvent(int, int, XEvent *)
{
    // No action if subclass doesn't define this
}

//
// helper function to draw the text in a graphics cell. I specifically
// added this because I've implmented a list dialog using the sheet and
// need to get selections. I'm putting it here in case we have other
// need.
void SpreadsheetInterface::DrawListText(int row, int col)
{
  if (widget != NULL)
    widget->drawListCell(row+1, col+1);
}

//
// Set or (hard) reset the dimensions of the spreadsheet.  All column and
// row sizes are reset regardless of user changes.  To preserve user changes,
// use insert and delete row/column functions.
//
void SpreadsheetInterface::SetDimensions(int rows, int cols,
	Boolean suppressRedraw)
{
    nRows = rows + 1;	    // + 1 is room for headings
    nCols = cols + 1;

    // Row and column size preferences and separator locations all become
    // obsolete (probably overlaps and style regions, too, but that's the
    // user's problem).  Here we just clear the ones that would cause
    // badd memory references (salvaging might make sense, but the user
    // should be using use delete and insert if he cares)
    delete [] colMinWidths;
    delete [] reqRowHeights;
     if (overlaps)
       overlaps->Zap(); //  3-7-03 VG
    colMinWidths = new int [nCols];
    reqRowHeights = new int [nRows];
    for (int col = 0; col < nCols; col++)
	colMinWidths[col] = col==0 ? DEFAULT_COL_0_WIDTH : DEFAULT_COLUMN_WIDTH;
    for (int row = 0; row < nRows; row++)
	reqRowHeights[row] = 1;
    if (rowSeparators != NULL)
	delete [] rowSeparators;
    rowSeparators = NULL;
    if (colSeparators != NULL)
	delete [] colSeparators;
    colSeparators = NULL;
    if (rowHeadings != NULL)
	freeStringList(rowHeadings, nRows-1);
    rowHeadings = NULL;
    if (colHeadings != NULL)
	freeStringList(colHeadings, nCols-1);
    colHeadings = NULL;
    if (widget != NULL) {
	widget->initRowColBoundaries();
	widget->updateVScrollBarParams();
    VScrolledEvent();
	widget->updateHScrollBarParams();
    HScrolledEvent();
	widget->updateCursorWindows();
	if (!suppressRedraw)
	    widget->drawCells();
    }
}

//
// Provide an array of titles to be used as headings for the corresponding
// rows   of the spreadsheet.  The array is expected to match the current row
// dimension  of the spreadsheet.  Heading columns created in this way are not
// counted in the spreadsheet size.
//
void SpreadsheetInterface::SetRowHeadings(const char **RowHeadings,
	Boolean suppressRedraw)
{
    int *origColWidths = preserveColWidths();
    if (rowHeadings != NULL)
	freeStringList(rowHeadings, nRows-1);
    rowHeadingType = SH_HEADING_STRING_LIST;
    rowHeadings = copyStringList(RowHeadings, nRows-1);
    int changedFromCol = updateDefaultColWidths(origColWidths, suppressRedraw);
    if (widget != NULL && !suppressRedraw && changedFromCol != 0)
	widget->drawCells(1, 0, INT_MAX, 0);
}

//
// Create automatic row titles down the left side of the spreadsheet.
//
void SpreadsheetInterface::SetRowHeading(shHeadings type, int startAtRow,
	Boolean suppressRedraw)
{
    int *origColWidths = preserveColWidths();
    if (rowHeadings != NULL)
	freeStringList(rowHeadings, nRows-1);
    rowHeadings = NULL;
    rowHeadingType = type;
    rowHeadingStart = startAtRow;
    int changedFromCol = updateDefaultColWidths(origColWidths, suppressRedraw);
    if (widget != NULL && !suppressRedraw && changedFromCol != 0)
	widget->drawCells(1, 0, INT_MAX, 0);
}

//
// Provide an array of titles to be used as headings for the corresponding
// columns of the spreadsheet.  The array is expected to match the current row
// dimension of the spreadsheet.  Heading rows created in this way are not
// counted in the spreadsheet size.
//
void SpreadsheetInterface::SetColHeadings(const char **ColHeadings,
	Boolean suppressRedraw)
{
    int *origColWidths = preserveColWidths();
    if (colHeadings != NULL)
	freeStringList(colHeadings, nCols-1);
    colHeadingType = SH_HEADING_STRING_LIST;
    colHeadings = copyStringList(ColHeadings, nCols-1);
    int changedFromCol = updateDefaultColWidths(origColWidths, suppressRedraw);
    if (widget != NULL && !suppressRedraw &&
	    (changedFromCol == -1 || changedFromCol > 1))
	widget->drawCells(0, 1, 0, INT_MAX);
}

//
// Create automatic column titles on the top of the spreadsheet.
//
void SpreadsheetInterface::SetColHeading(shHeadings type, int startAtCol,
	Boolean suppressRedraw)
{
    int *origColWidths = preserveColWidths();
    if (colHeadings != NULL)
	freeStringList(colHeadings, nCols-1);
    colHeadings = NULL;
    colHeadingType = type;
    colHeadingStart = startAtCol;
    int changedFromCol = updateDefaultColWidths(origColWidths, suppressRedraw);
    if (widget != NULL && !suppressRedraw && (changedFromCol == -1 ||
	    changedFromCol > 1))
	widget->drawCells(0, 1, 0, INT_MAX);
}

//
// Sets the columns in the spreadsheet between from col and including toCol to
// the maximum of minWidth or the width of any titles set with SetColHeading or
// SetColHeadings.  When invoked on a spreadsheet which is already displayed,
// will resize all columns which have not been manually resized by the user.
//
// inPixels controls whether minWidth is interpreted in character widths
// (default), or in pixels.
//
void SpreadsheetInterface::SetColMinWidth(int minWidth, Boolean inPixels,
	int fromCol, int toCol, Boolean suppressRedraw, Boolean overrideUser)
{
    fromCol = max(-1, fromCol);
    toCol = min(nCols-2, toCol);
    int *origColWidths = preserveColWidths(overrideUser, fromCol, toCol);
    for (int col = fromCol+1; col <= toCol+1; col++)
	colMinWidths[col] = minWidth * (inPixels ? -1 : 1);
    updateDefaultColWidths(origColWidths, suppressRedraw);
}

//
// Sets the columns in the spreadsheet between from col and including toCol to
// the maximum of the corresponding entry in the array minWidths, or the width
// of any titles set with SetColHeading or SetColHeadings.  The array, minWidths
// should be sized corresponding to the interval between fromCol and toCol (or
// the number of columns in the spreadsheet if toCol is larger).  When invoked
// on a spreadsheet which is already displayed, will resize all columns which
// have not been manually resized by the user, or all specified columns if
// overrideUser is set to true..
//
// inPixels controls whether minWidth is interpreted in character widths
// (default), or in pixels.
//
void SpreadsheetInterface::SetColMinWidths(const int *minWidths,
    	Boolean inPixels, int fromCol, int toCol, Boolean suppressRedraw,
	Boolean overrideUser)
{
    fromCol = max(-1, fromCol);
    toCol = min(nCols-2, toCol);
    int *origColWidths = preserveColWidths(overrideUser, fromCol, toCol);
    for (int col = fromCol+1; col <= toCol+1; col++)
	colMinWidths[col] = minWidths[col-fromCol-1] * (inPixels ? -1 : 1);
    updateDefaultColWidths(origColWidths, suppressRedraw);
}

//
// Sets the height of all rows from fromRow thru toRow to height. When invoked
// on a spreadsheet which is already displayed, will resize all columns which
// have not been manually resized by the user, or all specified rows if
// overrideUser is set to true.
//
// inPixels controls whether height is interpreted in character heights
// (default), or in pixels.
//
// suppressRedraw can optionally be specified as true to stop the call from
// triggering a full redraw of the spreadsheet, so that it may be combined with
// other operations which also trigger redraws, without excessive drawing.
//
void SpreadsheetInterface::SetRowHeight(int height, Boolean inPixels,
	int fromRow, int toRow, Boolean suppressRedraw, Boolean overrideUser)
{
    fromRow = max(-1, fromRow);
    toRow = min(nRows-2, toRow);
    int *origRowHeights = preserveRowHeights(overrideUser, fromRow, toRow);
    for (int row = fromRow+1; row <= toRow+1; row++)
	reqRowHeights[row] = height * (inPixels ? -1 : 1);
    updateDefaultRowHeights(origRowHeights, suppressRedraw);
}

//
// Sets the heights of each row in the spreadsheet from fromRow thru toRow to
// the corresponding entry in the array, heights.  The array, heights, should be
// sized corresponding to the interval between fromRow and toRow (or the number
// of rows in the spreadsheet if toRow is larger).  When invoked on a
// spreadsheet which is already displayed, will resize all rows which have not
// been manually resized by the user, or all specified rows if overrideUser is
// set to true.
//
// inPixels controls whether the entries in heights are interpreted in character
// heights (default), or in pixels.
//
void SpreadsheetInterface::SetRowHeights(int *heights, Boolean inPixels,
	int fromRow, int toRow, Boolean suppressRedraw, Boolean overrideUser)
{
    fromRow = max(-1, fromRow);
    toRow = min(nRows-2, toRow);
    int *origRowHeights = preserveRowHeights(overrideUser, fromRow, toRow);
    for (int row = fromRow+1; row <= toRow+1; row++)
	reqRowHeights[row] = heights[row-fromRow-1] * (inPixels ? -1 : 1);
    updateDefaultRowHeights(origRowHeights, suppressRedraw);
}
//
// Set the row/col where scrolling starts
//
void SpreadsheetInterface::SetScrollRow(int row)
{
    startScrollRow = max(1, row + 1);
}
void SpreadsheetInterface::SetScrollCol(int col)
{
    startScrollCol = max(1, col + 1);
}

//
// Specify collections of options (fonts and colors, etc.) which can be applied
// to cells to control their appearance.  See USING for a complete description
//
void SpreadsheetInterface::SetStyles(SHStyleData *StyleData, int NStyles,
	Boolean suppressRedraw)
{
    // Copy in the callers style data, including all of the strings, whether
    // the caller thinks they're static or not.
    if (styleData != NULL)
	delete [] styleData;
    nStyles = NStyles;
    styleData = new SHStyleData[NStyles];
    for (int i = 0; i < nStyles; i++)
	styleData[i] = StyleData[i];
    if (widget != NULL && !suppressRedraw)
	widget->drawCells();
}


//
// Place column separators (extra thick, differently colored, grid lines)
// before columns of the spreadsheet.  colList should be an integer array
// containing the index of each column to receive a separator, and nColsInList
// the number of elements in the array.
//
void SpreadsheetInterface::SetColSeparators(const int *colList, int nColsInList,
	Boolean suppressRedraw)
{
    int *origColWidths = preserveColWidths();
    if (colSeparators != NULL)
	delete [] colSeparators;
    colSeparators = NULL;
    if (colList != NULL && nColsInList != 0) {
	colSeparators = new Boolean[nCols];
	for (int col = 0; col < nCols; col++)
	    colSeparators[col] = 0;
	for (int i = 0; i < nColsInList; i++) {
	    int listCol = colList[i];
	    if (listCol < 0 || listCol >= nCols-1) {
		fprintf(stderr, "Spreadsheet: SetColSeparators, col out of "
			"range %d\n", listCol);
		continue;
	    }
	    colSeparators[listCol] = True;
	}
    }
    updateDefaultColWidths(origColWidths, suppressRedraw);
}

//
// Enable or disable rearrangement of rows by dragging on headings (bound to
// the middle mouse button by default).  The first row at which dragging
// is allowed can be restricted by specifying fromRow.  Setting fromRow to -1
// disables row dragging.
//
// The return value of the ProcessRowDrag callback determines if the
// spreadsheet widget does the dragging itself by moving (fetching and setting)
// all of the cells in the rows between the source and destination positions,
// or just does the interactive part, and leaves the implementation to the
// callback.
//
void SpreadsheetInterface::EnableRowDragging(int fromRow)
{
    if (fromRow < 0)
	dragMoveMinRow = INT_MAX;
    else
    	dragMoveMinRow = fromRow+1;
}


//
// Redraw all cells in the rectangle defined by fromRow, fromCol, toRow, toCol,
// inclusive of toRow and toCol.
//
void SpreadsheetInterface::RedrawCells(int fromRow, int fromCol, int toRow,
	int toCol)
{
    if (widget != NULL)
	widget->drawCells(fromRow+1, fromCol+1, toRow+1, toCol+1);
}

//
// Redraw a single cell
//
void SpreadsheetInterface::RedrawCell(int row, int col)
{
    if (widget != NULL)
	widget->drawCell(row+1, col+1);
}

//
// Redraw the entire spreadsheet
//
void SpreadsheetInterface::RedrawAll()
{
    if (widget != NULL)
	widget->drawCells();
}

//
// Return the user graphics GC, setting the clipping for cell (row, col).
// Clipping can be suppressed (for hardcopy pixmap generation or for drawing
// over cell borders) by setting unclipped to true.  (requires widget)
//
GC SpreadsheetInterface::GetGC(int row, int col, Boolean unclipped)
{
    if (widget == NULL)
	return 0;
    SHStyleData style;
    widget->getStyle(row+1, col+1, &style);
    XGCValues values;
    values.font = style.font->fid;
    values.background = style.background;
    values.foreground = style.foreground;
    XChangeGC(XtDisplay(widget), widget->m_userGC, GCFont | GCBackground |
	    GCForeground, &values);

    int tClip=0, lClip=0, rClip=0, bClip=0;
    GetCellClipping(row, col, lClip, tClip, rClip, bClip);

    if (unclipped) {
      if (style.displayMode == SH_GRAPHICS_MODE  // add handling 2-19-03 VG
	  || style.displayMode == SH_MIXED_MODE )
	{
	  _SpreadsheetRec::clip(XtDisplay(widget), widget->m_userGC,
				max( lClip-3, widget->m_colBoundaries[0]+widget->m_highlightWidth ),
				max( tClip-3, widget->m_rowBoundaries[0]+widget->m_highlightWidth ),
				rClip+2,
				bClip+2);
	}
      else _SpreadsheetRec::clip(XtDisplay(widget), widget->m_userGC, 0, 0,
				      USHRT_MAX, USHRT_MAX);
      return widget->m_userGC;
    }

    if (style.displayMode == SH_MIXED_MODE) {
	int textLeft, textTop, textRight, textBottom;
	widget->getCellTextData(row+1, col+1, NULL, NULL, NULL, NULL,
		&textLeft, &textTop, &textRight, &textBottom);
	_SpreadsheetRec::clipAroundRect(XtDisplay(widget), widget->m_userGC,
		lClip, tClip, rClip, bClip, textLeft, textTop, textRight,
		textBottom);
    } else
	_SpreadsheetRec::clip(XtDisplay(widget), widget->m_userGC,
		lClip, tClip, rClip, bClip);
    return widget->m_userGC;
}

//
// Determine the window location for a given cell.  Returns false if the
// cell is not visible.  (requires widget)
//
Boolean SpreadsheetInterface::GetCellLocation(int row, int col, int &left,
	int &top, int &right, int &bottom)
{
    if (widget == NULL)
	return False;
    int l, t, r, b, tClip, lClip, rClip, bClip;
    int cellMargin = widget->m_highlightWidth + widget->getMarginWidth();
    Boolean isVisible = widget->locateCell(row+1, col+1, &l, &t, &r, &b,
	    &lClip, &tClip, &rClip, &bClip);
    top = t + cellMargin;
    left = l + cellMargin;
    right = r - cellMargin - 1;
    bottom = b - cellMargin - 1;
    return isVisible;
}

//
// Fills in the array rowHeights with the current row heights (in pixels) from
// the widget (can not be used until the widget is created).  rowHeights must
// ve an integer array large enough to hold NRows() elements, or if fromRow
// and toRow are specified, toRow - fromRow + 1 elements.
//
void SpreadsheetInterface::GetRowHeights(int *rowHeights, int fromRow,
	int toRow)
{
    if (widget == NULL)
	return;
    fromRow = max(0, fromRow);
    toRow = min(nRows-2, toRow);
    for (int row = fromRow+1; row <= toRow+1; row++)
	rowHeights[row-fromRow-1] = widget->m_rowBoundaries[row] -
		widget->topOfRow(row) - 2 * (widget->m_highlightWidth +
		widget->getMarginWidth()) - (rowSeparators == NULL ? 0 :
	    	(rowSeparators[row] ? widget->getSeparatorWidth()-1 : 0));;
}

//
// Fills in the array colWidths with the current column widths (in pixels) from
// the widget (can not be used until the widget is created).  colWidths must
// ve an integer array large enough to hold NCols() elements, or if fromCol
// and toCol are specified, toCol - fromCol + 1 elements.
//
void SpreadsheetInterface::GetColWidths(int *colWidths, int fromCol,
	int toCol)
{
    if (widget == NULL)
	return;
    fromCol = max(0, fromCol);
    toCol = min(nCols-2, toCol);
    for (int col = fromCol+1; col <= toCol+1; col++)
	colWidths[col-fromCol-1] = widget->m_colBoundaries[col] -
		widget->leftOfCol(col) - 2 * (widget->m_highlightWidth +
		widget->getMarginWidth()) - (colSeparators == NULL ? 0 :
	    	(colSeparators[col] ? widget->getSeparatorWidth()-1 : 0));
}

//
// In row and col, return the cell pointed to by window coordinate (x, y).
// Returns false if the point is outside of any cell.
//
Boolean SpreadsheetInterface::XYToCell(int x, int y, int &row, int &col)
{
    if (widget == NULL)
	return False;
    if (!widget->xyToCell(x, y, &row, &col))
	return False;
    row--;
    col--;
    return True;
}

//
// Determine the clipping boundaries for a given cell.  Returns false if the
// cell is not visible.  (requires widget)
//
Boolean SpreadsheetInterface::GetCellClipping(int row, int col, int &leftClip,
	int &topClip, int &rightClip, int &bottomClip)
{
    if (widget == NULL)
	return False;
    int left, top, right, bottom, tClip, lClip, rClip, bClip;
    Boolean isVisible = widget->locateCell(row+1, col+1, &left, &top, &right,
	    &bottom, &lClip, &tClip, &rClip, &bClip);
    int cellMargin = widget->m_highlightWidth + widget->getMarginWidth();
    topClip = max(top + cellMargin, tClip);
    leftClip = max(left + cellMargin, lClip);
    rightClip = min(right - cellMargin, rClip);
    bottomClip = min(bottom - cellMargin, bClip);
    return isVisible;
}

//
// Get the fully completed style set for a cell, containing the fonts and
// colors used for drawing.  (requires widget)
//
void SpreadsheetInterface::GetCellStyleData(int row, int col,
	SHStyleData *style)
{
    if (widget != NULL)
	widget->getStyle(row+1, col+1, style);
}

//
// Change the data underlying the spreadsheet.  Calling this, as opposed to
// modifying the underlying data and requesting a redraw, allows the operation
// to be stored as a user action for undo, and writes over any pending buffer
// entry by the user.  undoType can be passed as -1 to prevent the change from
// being recorded as a user change, or as a non-zero undo groupID to record the
// operation as part of a group.  Returns false if StoreCellText returned
// false, indicating that the caller should abort any multi-cell operation in
// progress.
//
Boolean SpreadsheetInterface::SetCellText(int row, int col, const char *text,
	int undoType, const char *undoLabel, Boolean suppressRedraw)
{
    // If there's no widget, yet, this operation can still work, just without
    // redraw or undo.
    if (widget == NULL)
	return StoreCellText(row, col, text, True);

    // If this is the entry cell and something's in the buffer, discard it.
    if (widget->isEntryCell(row+1, col+1) && widget->m_entryPos != CELL_SELECT)
	widget->m_entryPos = CELL_SELECT;

    // Set the data and record it for undo
    Boolean retVal = widget->setCellText(row+1, col+1, text, True,
	    SH_EXTERNAL_OP, undoType, undoLabel);

    // Redraw if requested
    if (!suppressRedraw)
	widget->drawCell(row+1, col+1);
    return retVal;
}

// Update the text widget regardless to the entry cell status. It first blanks the
// text widget and then makes the text widget match the current entry cell.
void SpreadsheetInterface::UpdateEntryTextWidget()
{
    if (widget == NULL) {
        return;
    }
    widget->updateEntryTextWidget();
}

//
// Get the current contents of a given cell.  Same as calling your own
// FetchCellText routine, unless the requested cell is the entry cell, and
// it contains uncommitted text, in which case the entered but uncommitted
// text is returned.
//
char *SpreadsheetInterface::GetCellText(int row, int col)
{
    if (widget == NULL)
	return FetchCellText(row, col, False, True);
    return widget->getCellText(row+1, col+1, True, True);
}


shStoreOpType SpreadsheetInterface::StoreOpType()
{
    return widget == NULL ? SH_EXTERNAL_OP : widget->m_storeOpType;
}
//
// Select a rectangular region of cells.  (requires widget)
//
void SpreadsheetInterface::SelectCells(int fromRow, int fromCol, int toRow,
	int toCol)
{
    if (widget == NULL)
	return;
    widget->selectCells(fromRow+1, fromCol+1, toRow+1, toCol+1);
}

//
// Unselect any current selection, text or cells.  (requires widget)
//
void SpreadsheetInterface::Unselect()
{
    if (widget == NULL)
	return;
    widget->unselect();
}

//
// If the spreadsheet has selected cells, return a function value of true,
// with the rectangular boundaries of the selection in fromRow, fromCol,
// toRow, and toCol (inclusive of toRow and toCol).  Note that included in
// the rectangle may be cells with style flag SH_NO_SELECT, which are
// excluded from actual selection operations.
//
Boolean SpreadsheetInterface::SelectedCells(int &fromRow, int &fromCol,
	int &toRow, int &toCol)
{
    if (widget == NULL || widget->m_selTop == -1)
	return False;
    int top = widget->m_selTop, left = widget->m_selLeft;
    int bottom = widget->m_selBottom, right = widget->m_selRight;
    widget->constrainSelRect(top, left, bottom, right);
    fromRow = top - 1;
    fromCol = left - 1;
    toRow = bottom - 1;
    toCol = right - 1;
    return True;
}

//
// If the widget has selected cells or text, return one of: SH_ROW_SELECTION,
// SH_COL_SELECTION, SH_CELL_SELECTION, or SH_TEXT_SELECTION. If there is no
// selection, return SH_NO_SELECTION (which is 0 == false).
//
int SpreadsheetInterface::HasSelection()
{
    if (widget == NULL)
	return SH_NO_SELECTION;
    if (widget->m_selTop != -1) {
	if (widget->m_selRight == INT_MAX)
	    return SH_ROW_SELECTION;
	if (widget->m_selBottom == INT_MAX)
	    return SH_COL_SELECTION;
	return SH_CELL_SELECTION;
    } else if (widget->m_entrySelStart != -1)
	return SH_TEXT_SELECTION;
    return SH_NO_SELECTION;
}

//
// Select complete rows of the spreadsheet between fromRow and toRow (inclusive
// of toRow).
//
void SpreadsheetInterface::SelectRows(int fromRow, int toRow)
{
    if (widget == NULL)
	return;
    widget->selectRows(fromRow + 1, toRow + 1);
}

//
// Select complete columns of the spreadsheet between fromRow and toRow
// (inclusive of toCol).
//
void SpreadsheetInterface::SelectCols(int fromCol, int toCol)
{
    if (widget == NULL)
	return;
    widget->selectCols(fromCol + 1, toCol + 1);
}

//
// If the spreadsheet currently has a cell highlighted for entry, returns true
// and sets row and col to the position of the entry cell in the spreadsheet.
//
Boolean SpreadsheetInterface::EntryCell(int &row, int &col)
{
    if (widget == NULL || widget->m_entryRow == -1)
	return False;
    row = widget->m_entryRow - 1;
    col = widget->m_entryCol - 1;
    return True;
}

//
// Complete any text entry in progress and change the cell highlighted for
// text entry to (row, col), making the newly selected cell visible by
// scrolling it in to view if necessary.  Does not enter text-entry mode.
// Returns true if the entry cell was successfully changed.  Read-only cells
// may not be highlighted for entry. (requires widget)
//
Boolean SpreadsheetInterface::ChangeEntryCell(int row, int col)
{
    if (widget == NULL)
	return False;
    return widget->changeEntryCell(row+1, col+1, False, NULL, NULL);
}

//
// Get the text in the text entry buffer, not yet comitted via StoreCellText.
// Returns NULL if there's no cell currently highlighted for text entry.  If
// a non-null string is returned from this call, it must be freed by the caller.
//
char *SpreadsheetInterface::GetEntryCellText(int fromChar, int toChar)
{
    if (widget == NULL || widget->m_entryRow == -1)
	return NULL;
    char *string = widget->getCellText(widget->m_entryRow, widget->m_entryCol,
	    False, True);
    if (fromChar == -1 || toChar == -1)
	return string;
    int strLen = strlen(string);
    string[min(strLen, max(0, toChar))] = '\0';
    char *retStr = SHStrDup(&string[min(strLen, max(0, fromChar))]);
    delete [] string;
    return retStr;
}

//
// Copy the selected cells or text to the X clipboard
//
void SpreadsheetInterface::CopyToClipboard()
{
    if (widget == NULL)
	return;
    widget->copyToClipboard();
}

//
// Copy the selected cells or text to the X clipboard and delete it from
// the spreadsheet
//
void SpreadsheetInterface::CutToClipboard()
{
    if (widget == NULL)
	return;
    widget->cutToClipboard();
}

//
// Insert the contents of the X clipboard at the cursor (text entry mode)
// or overlay it over cells (cell selection mode) or replace the
// current selection (cells or text).
//
void SpreadsheetInterface::PasteFromClipboard()
{
    if (widget == NULL)
	return;

    if (pasteHandler) pasteHandler->PasteFromClipboard();
    else widget->pasteFromClipboard();
}
// returns the number of row and columns from
// the current paste buffer. It returns True on success,
// returns False if there is an error, the paste buffer
// is empty or it does not contain rows and columns.
Boolean SpreadsheetInterface::ClipboardStats ( int *rows, int *cols )
{
  *rows = 0;
  *cols = 0;

  // Fetch clipboard contents
  unsigned long length, retLength, num_rows = 0, num_cols = 1; // num_cols should starts at 1
  if ( XmClipboardInquireLength(XtDisplay(GetWidget()), XtWindow(GetWidget()), (char *)"STRING",
                &length) != ClipboardSuccess || length == 0 )
    return False; // nutin to paste

  long id = 0;
  char *string = new char[length+1];
  if ( XmClipboardRetrieve(XtDisplay(GetWidget()), XtWindow(GetWidget()), (char *)"STRING", string,
               length, &retLength, &id) != ClipboardSuccess || retLength == 0 )
    {
      delete [] string;
      return False; // still nutin
    }
  string[retLength] = '\0';

  // simp checking, count rows, cols
  for (id=0; id<retLength; id++ )
    {
      if ( string[id] == '\n' ) ++num_rows;
      if ( string[id] == '\t' && num_rows == 0 ) ++num_cols;
    }

  if ( num_rows == 0 ) num_rows = 1; // fake it for a single row with no end `\n`
  *rows = num_rows;
  *cols = num_cols;

  delete [] string;

  return True;
}

// returns 2d array of strings that comprise the
// current paste buffer. Returns NULL if there is an
// error, there are no rows or columns, or the
// paste buffer is empty.
char ** SpreadsheetInterface::DecomposeClipboard(int *rows, int *cols)
{
  *rows = 0;
  *cols = 0;

  // Fetch clipboard contents
  unsigned long length, retLength, num_rows = 0, num_cols = 0;
  if ( XmClipboardInquireLength(XtDisplay(GetWidget()), XtWindow(GetWidget()), (char *)"STRING",
                &length) != ClipboardSuccess || length == 0 )
    return NULL; // nutin to paste

  long id = 0;
  char *string = new char[length+1];
  if ( XmClipboardRetrieve(XtDisplay(GetWidget()), XtWindow(GetWidget()), (char *)"STRING", string,
               length, &retLength, &id) != ClipboardSuccess || retLength == 0 )
    {
      delete [] string;
      return NULL; // still nutin
    }
  string[retLength] = '\0';

  // simp checking, count rows, cols
  for (id=0; id<retLength; id++ )
    {
      if ( string[id] == '\n' ) num_rows++;
      if ( string[id] == '\t' ) num_cols++;
    }

  // not a table, return nothing
  if ( num_rows == 0 && num_cols == 0 )
    {
      delete [] string;
      return NULL;
    }

  if ( num_rows == 0 ) num_rows = 1; // fake it for a single row with no end `\n`
  *rows = num_rows;
  *cols = num_cols/num_rows;

  char *str_d1 = NULL;
  char **decompose = new char *[(*cols+1) * *rows]; // make array of pointers

  for ( id=0; id<((*cols+1) * *rows); id++)
    decompose[id] = NULL;

  id = 0;
  char* l;
  str_d1 = strtok_r ( string, "\t\n", &l); // unwrap the offending clipboard
  while (str_d1 && id<((*cols+1) * *rows))
    {
      decompose[id] = SHStrDup(str_d1);
      id++;
      str_d1 = strtok_r (NULL, "\t\n", &l);
    }

  delete [] string;
  return decompose;
}

// virtual, can do at least some checking of current
// paste buffer for wanted consistancy. 8-23-04 VG
Boolean SpreadsheetInterface::CanPasteClipboard()
{
  int rows = 0, cols = 0;
  if ( ClipboardStats ( &rows, &cols ) )
    {
      if ( cols == NCols()-1 ) // are the number of columns the same?
    {
      return True;
    }
    }
  return False;
}

// virtual, will paste (assumed) rows from the clipboard into the spreadsheet, with
// full undo support.
// the order_array is to declare the sequencing order of the row cells insertion into the
// columns. Some sheets have order specific requirements for inserting cells ( e.g. the
// 1st is the object, the rest of the row is the attributes of that object. Also
// columns that are RO or dont need to be/cant be programmed can be specified.
// So, in the order array, -1 means dont program, and 0-n is the column order in the row.
// or the default condition is passing in a NULL which will just do 0-n inclusive.
Boolean SpreadsheetInterface::PasteRowsFromClipboard( int *order_array ) // custom app row paste
{
  if (widget == NULL)
    return False;

  int row = 0, select_row = -1, select_col = -1;
  int nn = HasSelection();
  if ( nn == SH_NO_SELECTION ) // only works if a entry cell selects the insert row
    {
      EntryCell ( select_row, select_col );
    }
  else return False;


  if ( select_row == -1 ) return False; // nothing to do

  int rows = 0, cols = 0, nrow = 0, ncol = 0, maxnum = 0;
  int *col_order = NULL;
  const char *cell_string = NULL;

  // now overlay the clipboard text
  char **cells = DecomposeClipboard( &rows, &cols );
  if ( cells )
    {
      maxnum = rows * (cols+1);
      col_order = new int[cols+1];
      for ( nn=0; nn<cols+1; nn++) col_order[nn] = -1;

      if ( order_array ) // refactor order array - need to check its len too.
    {
      for ( nn=0; nn<cols+1; nn++)
        if (order_array[nn] > -1 )
          col_order[ order_array[nn] ] = nn;
    }
      else
    {
      for ( nn=0; nn<cols+1; nn++)
        col_order[nn] = nn;
    }

      int groupid = 0/*, opID = 0*/;
#ifndef NO_UNDO
      if ( undoList)
    groupid = undoList->GetUndoGroupID();
#endif
      InsertRows( rows, select_row, True, groupid, "Paste Rows", True ); // jam in the row
      nrow = 0;
      ncol = 0;

      // If this is a multi-cell operation, generate a unique ID number for it
      // so users StoreCellText routines can know the group each call is part of
      if (widget->M_nextMultiCellID == INT_MAX)
    widget->M_nextMultiCellID = 1;
      /*opID =*/ widget->M_nextMultiCellID++;

      for ( nrow=0; nrow<rows; nrow++ ) // do by rows...
    {
      for ( ncol=0; ncol<cols+1; ncol++ ) // insert cols, use col_order array
        {
          if (col_order[ncol] != -1 )
        {
          // calc index of string to retrieve, formula = row*colwidth+col
          cell_string = cells[( nrow * (cols+1)) + col_order[ncol] ];
          if ( cell_string == NULL ) cell_string = "";
     SetCellText(nrow + select_row, col_order[ncol], cell_string, groupid, "", True );
//        widget->setCellText( nrow + select_row, col_order[ncol],
//                     cell_string,
//                     True, SH_CELL_ENTRY,
//                     groupid, "", opID);
        }
        }
    }

      for ( nn = 0; nn<maxnum; nn++ ) // remove old memory
    {
      delete cells[nn];
      cells[nn] = NULL;
    }
      delete [] cells;
      delete [] col_order;
      return True;
    }
  return False;
}

// virtual, will overlay (assumed) rows from the clipboard into
// the spreadsheet, with full undo support. With the order array
// the sequence of column cell pastes can be given.
Boolean SpreadsheetInterface::OverlayRowsFromClipboard( int *  )
{
  return False;
}


//
// Scroll the widget to put a given column at the left of the scrolling part
// of the spreadsheet (as set with SetScrollCol).  Scrolling can also be done
// in terms of a pixel offset from the unscrolled state.  (requires widget)
//
void SpreadsheetInterface::ScrollHorizontally(int scrollTo, Boolean inPixels)
{
   if (widget == NULL)
	return;
   widget->scrollHorizontally(inPixels ? scrollTo :
	   widget->colToScrollOffset(scrollTo+1));
}

//
// Scroll the widget to put a given row at the top of the scrolling part
// of the spreadsheet (as set with SetScrollRow).  Scrolling can also be done
// in terms of a pixel offset from the unscrolled state.  (requires widget)
//
void SpreadsheetInterface::ScrollVertically(int scrollTo, Boolean inPixels)
{
   if (widget == NULL)
	return;
   widget->scrollVertically(inPixels ? scrollTo :
	   widget->rowToScrollOffset(scrollTo+1));
}

//
// If the spreadsheet is in text-entry mode, complete the entry in progress,
// ensuring that the data structure(s) are fully up to date with whatever is
// displayed by the spreadsheet.
//
void SpreadsheetInterface::CompleteCurrentEntry()
{
    if (widget == NULL)
	return;
    widget->completeCellEntry();
}

//
// Add nInserted new rows at position atRow in the spreadsheet.  This has
// the same effect as a SetDimensions call, except that it maintains all
// the settings for existing rows (row heights, hidden rows, style regions,
// overlaps, and separators), and optionally creates an undo record for
// undoing the operation.  For automatic undo to work, you must provide
// ProcessInsertRows and ProcessDeleteRows methods for InsertRows and its
// counterpart undo/redo operations to call.
//
// If you provide a ProcessInsertRows method, InsertRows will call it to
// expand your data structure as requested.
//
// If you do not provide a ProcessInsertRows method, InsertRows will only
// do the spreadsheet part of the insertion process, and subsequent to this
// call (prior is ok, too), your Fetch and Store routines must reflect the
// new row and column assignments.
//
#ifndef NO_UNDO
void SpreadsheetInterface::InsertRows(int nInserted, int atRow,
        Boolean modifyData, int undoType, const char  *undoLabel,
    Boolean suppressRedraw)
#else
void SpreadsheetInterface::InsertRows(int nInserted, int atRow,
        Boolean modifyData, int, const char *,
    Boolean suppressRedraw)
#endif
{
    // Change atRow to widget's row/col coordinate system
    atRow++;

    // Reallocate row size dependent arrays (requested row heights, separators,
    // and row headings) and shuffle their contents to track the change
    int *newReqRowHeights = new int [nRows + nInserted];
    Boolean *newRowSeparators = NULL;
    if (rowSeparators != NULL)
    	newRowSeparators = new Boolean [nRows + nInserted];
    char **newRowHeadings = NULL;
    if (rowHeadings != NULL)
	newRowHeadings = new char *[nRows + nInserted - 1];
    int row;
    for (row = 0; row < atRow; row++) {
	newReqRowHeights[row] = reqRowHeights[row];
	if (rowSeparators != NULL)
	    newRowSeparators[row] = rowSeparators[row];
	if (rowHeadings != NULL && row != 0)
	    newRowHeadings[row-1] = rowHeadings[row-1];
    }
    for (; row < atRow+nInserted; row++) {
	newReqRowHeights[row] = 1;
	if (rowSeparators != NULL)
	    newRowSeparators[row] = False;
	if (rowHeadings != NULL)
	    newRowHeadings[row-1] = SHStrDup("");
    }
    for (; row < nRows+nInserted; row++) {
	newReqRowHeights[row] = reqRowHeights[row-nInserted];
	if (rowSeparators != NULL)
	    newRowSeparators[row] = rowSeparators[row-nInserted];
	if (rowHeadings != NULL)
	    newRowHeadings[row-1] = rowHeadings[row-nInserted-1];
    }
    delete [] reqRowHeights;
    reqRowHeights = newReqRowHeights;
    if (rowSeparators != NULL)
	delete [] rowSeparators;
    rowSeparators = newRowSeparators;
    if (rowHeadings != NULL)
	delete [] rowHeadings;
    rowHeadings = newRowHeadings;

    // Style regions, overlaps, are not size dependent, but need to be updated
    int i=0;
    for (i = 0; i < nStyleRegions; i++) {
	    incrLimited(styleRegions[i].topRow, nInserted);
	if (styleRegions[i].bottomRow >= atRow)
	    incrLimited(styleRegions[i].bottomRow, nInserted);
    }

    SHOverlapCell *xol = NULL;
    int nol = NumOverlaps();
    for (i = 0; i < nol; i++)
      {
	xol = Overlap( i ); // retrieve by array index
	if ( xol ) // is it there?
	  {
	    if (xol->row >= atRow) // do compare
	      {
		incrLimited(xol->row, nInserted); // adjust if necessary.
		incrLimited(xol->toRow, nInserted);
	      }
	  }
      }

    nRows += nInserted;

    // Update the widget's rowBoundaries array, entry cell, and selection
    if (widget == NULL)
	return;
    int *newRowBoundaries = new int[nRows];
    for (row = 0; row < atRow; row++)
	newRowBoundaries[row] = widget->m_rowBoundaries[row];
    int y = newRowBoundaries[atRow-1];
    for (; row < atRow + nInserted; row++) {
	y += widget->defaultRowHeight(row);
	newRowBoundaries[row] = y;
    }
    int delta = y - newRowBoundaries[atRow-1];
    for (; row < nRows; row++)
	newRowBoundaries[row] =
		widget->m_rowBoundaries[row-nInserted] + delta;
    delete [] widget->m_rowBoundaries;
    widget->m_rowBoundaries = newRowBoundaries;
    if (widget->m_entryRow >= atRow)
	widget->m_entryRow += nInserted;
    if (widget->m_selTop >= atRow)
	widget->m_selTop += nInserted;
    if (widget->m_selBottom >= atRow)
	widget->m_selBottom += nInserted;
    widget->updateVScrollBarParams();
    VScrolledEvent();// 117259 2007-11-09 MEM
    widget->updateCursorWindows();

    // Call users (optional) procedure for expanding the data being displayed
    if (modifyData)
    	ProcessInsertRows(nInserted, atRow-1);

#ifndef NO_UNDO
    // Record for undo
    if (modifyData && undoList != NULL && undoType != -1)
	undoList->AddOp(new rowInsertUndoOp(widget, atRow, atRow+nInserted-1,
		undoType, undoLabel));
#endif

    // Redraw if requested
    if (!suppressRedraw)
	widget->drawCells(atRow, 0, INT_MAX, INT_MAX);
}

//
// Delete nDeleted rows beginning at position fromRow from the spreadsheet.
// This has the same effect as a SetDimensions call, except that it maintains
// all the settings for existing columns (column widths, hidden columns, style
// regions, overlaps, and separators), and optionally creates an undo record
// for undoing the operation.  For automatic undo to work, you must provide
// ProcessDeleteRows and ProcessInsertRows methods for DeleteRows and its
// counterpart undo/redo operations to call.
//
// If you provide a ProcessDeleteRows method, DeleteRows will call it to
// contract your data structure as requested.
//
// If you do not provide a ProcessDeleteRows method, DeleteRows will only do
// the spreadsheet part of the deletion process, and subsequent to this call
// (prior is ok, too), your Fetch and Store routines must reflect the new row
// and column assignments.
//
#ifndef NO_UNDO
void SpreadsheetInterface::DeleteRows(int nDeleted, int fromRow,
        Boolean modifyData, int undoType, const char  *undoLabel,
    Boolean suppressRedraw)
#else
void SpreadsheetInterface::DeleteRows(int nDeleted, int fromRow,
        Boolean modifyData, int, const char *,
    Boolean suppressRedraw)
#endif
{
    if (fromRow + nDeleted > nRows)
	return;

    // Change fromRow to widget's row/col coordinate system
    fromRow++;

#ifndef NO_UNDO
    // Record deleted content for undo
    char *deletedData = NULL;
    if (widget != NULL && modifyData && undoList != NULL && undoType != -1)
	deletedData = widget->makeTabDelimTable(fromRow, 1, fromRow+nDeleted-1,
		nCols);
#endif

    // Reallocate row size dependent arrays (requested row heights & separators)
    // and shuffle their contents to track the change
    int *newReqRowHeights = new int [nRows + nDeleted];
    Boolean *newRowSeparators = NULL;
    if (rowSeparators != NULL)
    	newRowSeparators = new Boolean [nRows + nDeleted];
    int row;
    for (row = 0; row < fromRow; row++) {
	newReqRowHeights[row] = reqRowHeights[row];
	if (rowSeparators != NULL)
	    newRowSeparators[row] = rowSeparators[row];
    }
    for (; row < nRows-nDeleted; row++) {
	newReqRowHeights[row] = reqRowHeights[row+nDeleted];
	if (rowSeparators != NULL)
	    newRowSeparators[row] = rowSeparators[row+nDeleted];
    }
    if (rowSeparators != NULL)
	delete [] rowSeparators;
    rowSeparators = newRowSeparators;
    delete [] reqRowHeights;
    reqRowHeights = newReqRowHeights;
    if (rowHeadings != NULL) {
	for (row = fromRow-1; row < fromRow+nDeleted-1; row++)
	    delete [] rowHeadings[row];
	for (row = fromRow-1; row < nRows-nDeleted-1; row++)
	    rowHeadings[row] = rowHeadings[row+nDeleted];
    }

    // Style regions, overlaps, are not size dependent, but need to be updated
    // Regions which begin within the deletion are not properly handled, but
    // I'm doubtful the code would get used if I put it in.
    int i;
    for (i = 0; i < nStyleRegions; i++) {
	if (styleRegions[i].topRow > fromRow)
	    decrLimited(styleRegions[i].topRow, nDeleted);
	if (styleRegions[i].bottomRow >= fromRow)
	    decrLimited(styleRegions[i].bottomRow, nDeleted);
    }
    SHOverlapCell *xol = NULL;
    int nol = NumOverlaps();
    for (i = 0; i < nol; i++)
      {
	xol = Overlap( i ); // retrieve by array index
	if ( xol ) // is it there?
	  {
	    if ( xol->row >= fromRow)
	      {
		decrLimited(xol->row, nDeleted);
		decrLimited(xol->toRow, nDeleted);
	      }
	  }
      }
    nRows -= nDeleted;

    // Update the widget's rowBoundaries array, entry cell, and selection
    if (widget == NULL)
	return;
    int *newRowBoundaries = new int[nRows];
    for (row = 0; row < fromRow; row++)
	newRowBoundaries[row] = widget->m_rowBoundaries[row];
    int delta = widget->m_rowBoundaries[fromRow+nDeleted-1] -
	    widget->m_rowBoundaries[fromRow-1];
    for (; row < nRows; row++)
	newRowBoundaries[row] =
		widget->m_rowBoundaries[row+nDeleted] - delta;
    delete [] widget->m_rowBoundaries;
    widget->m_rowBoundaries = newRowBoundaries;
    if (widget->m_entryRow >= fromRow &&
	    widget->m_entryRow < fromRow + nDeleted) {
	int oldRow = widget->m_entryRow, oldCol = widget->m_entryCol;
	widget->m_entryRow = -1;
	widget->m_entryCol = -1;
	widget->m_entryPos = -1;
	if (!suppressRedraw)
	    widget->redisplayTrackedHeadings(oldRow, oldCol, oldRow, oldCol,
		    -1, -1, -1, -1);
    } else if (widget->m_entryRow >= fromRow)
	widget->m_entryRow -= nDeleted;
    if (widget->m_selTop >= fromRow &&
	    widget->m_selTop < fromRow + nDeleted)
	widget->unselect(True);
    else if (widget->m_selTop >= fromRow)
	widget->m_selTop -= nDeleted;
    if (widget->m_selBottom >= fromRow &&
	    widget->m_selBottom < fromRow + nDeleted)
	widget->unselect(True);
    else if (widget->m_selBottom >= fromRow)
	widget->m_selBottom -= nDeleted;
    widget->updateVScrollBarParams();
    VScrolledEvent();// 117259 2007-11-09 MEM
    widget->updateCursorWindows();

    // Call users (optional) procedure for contracting the data being displayed
    if (modifyData)
    	ProcessDeleteRows(nDeleted, fromRow-1);

#ifndef NO_UNDO
    // Record for undo (note: rowDeleteUndoOp takes ownership of deletedData)
    // Note that if undoType is 0, we assign a groupID to it, anyhow.  This is
    // done because the undo Apply method does both insertion and data
    // storage, generating multiple records on the redo list for this single
    // one on the undo list.
    if (modifyData && undoList != NULL && undoType != -1) {
	undoList->AddOp(new rowDeleteUndoOp(widget, fromRow, nDeleted,
		deletedData, undoType==0?UndoList::GetUndoGroupID():undoType,
		undoLabel));
    }
#endif

    // Redraw if requested.
    if (!suppressRedraw)
	widget->drawCells(fromRow, 0, INT_MAX, INT_MAX);
}

//
// Add nInserted new columns at position atCol in the spreadsheet.  This has
// the same effect as a SetDimensions call, except that it maintains all the
// settings for existing columns (column widths, hidden columns, style regions,
// overlaps, and separators), and optionally creates an undo record for undoing
// the operation.  For automatic undo to work, you must provide
// ProcessInsertCols and ProcessDeleteCols methods for InsertCols and its
// counterpart undo/redo operations to call.
//
// If you provide a ProcessInsertCols method, InsertCols will call it to expand
// your data structure as requested.
//
// If you do not provide a ProcessInsertCols method, InsertCols will only do
// the spreadsheet part of the insertion process, and subsequent to this call
// (prior is ok, too), your Fetch and Store routines must reflect the new row
// and column assignments.
//
#ifndef NO_UNDO
void SpreadsheetInterface::InsertCols(int nInserted, int atCol,
        Boolean modifyData, int undoType, const char  *undoLabel,
    Boolean suppressRedraw)
#else
void SpreadsheetInterface::InsertCols(int nInserted, int atCol,
        Boolean modifyData, int, const char *,
    Boolean suppressRedraw)
#endif
{
    // Change atCol to widget's row/col coordinate system
    atCol++;

    // Reallocate col size dependent arrays (requested col widths, separators,
    // and headings) and shuffle their contents to track the change
    int *newColMinWidths = new int [nCols + nInserted];
    Boolean *newColSeparators = NULL;
    if (colSeparators != NULL)
    	newColSeparators = new Boolean [nCols + nInserted];
    char **newColHeadings = NULL;
    if (colHeadings != NULL)
	newColHeadings = new char *[nCols + nInserted - 1];
    int col;
    for (col = 0; col < atCol; col++) {
	newColMinWidths[col] = colMinWidths[col];
	if (colSeparators != NULL)
	    newColSeparators[col] = colSeparators[col];
	if (colHeadings != NULL && col != 0)
	    newColHeadings[col-1] = colHeadings[col-1];
    }
    for (; col < atCol+nInserted; col++) {
	newColMinWidths[col] = DEFAULT_COLUMN_WIDTH;
	if (colSeparators != NULL)
	    newColSeparators[col] = False;
	if (colHeadings != NULL)
	    newColHeadings[col-1] = SHStrDup("");
    }
    for (; col < nCols+nInserted; col++) {
	newColMinWidths[col] = colMinWidths[col-nInserted];
	if (colSeparators != NULL)
	    newColSeparators[col] = colSeparators[col-nInserted];
	if (colHeadings != NULL)
	    newColHeadings[col-1] = colHeadings[col-nInserted-1];
    }
    delete [] colMinWidths;
    colMinWidths = newColMinWidths;
    if (colSeparators != NULL)
	delete [] colSeparators;
    colSeparators = newColSeparators;
    if (colHeadings != NULL)
	delete [] colHeadings;
    colHeadings = newColHeadings;

    // Style regions, overlaps, are not size dependent, but need to be updated
    int i;
    for (i = 0; i < nStyleRegions; i++) {
	if (styleRegions[i].leftCol > atCol)
	    incrLimited(styleRegions[i].leftCol, nInserted);
	if (styleRegions[i].rightCol >= atCol)
	    incrLimited(styleRegions[i].rightCol, nInserted);
    }
    SHOverlapCell *xol = NULL;
    int nol = NumOverlaps();
    for (i = 0; i < nol; i++)
      {
	xol = Overlap( i ); // retrieve by array index
	if ( xol ) // is it there?
	  {
	    if (xol->col >= atCol)
	      {
		incrLimited(xol->col, nInserted);
		incrLimited(xol->toCol, nInserted);
	      }
	  }

      }
    nCols += nInserted;

    // Update the widget's colBoundaries array, and entry cell and selection
    if (widget == NULL)
	return;
    int *newColBoundaries = new int[nCols];
    for (col = 0; col < atCol; col++)
	newColBoundaries[col] = widget->m_colBoundaries[col];
    int y = newColBoundaries[atCol-1];
    for (; col < atCol + nInserted; col++) {
	y += widget->defaultColWidth(col);
	newColBoundaries[col] = y;
    }
    int delta = y - newColBoundaries[atCol-1];
    for (; col < nCols; col++)
	newColBoundaries[col] =
		widget->m_colBoundaries[col-nInserted] + delta;
    delete [] widget->m_colBoundaries;
    widget->m_colBoundaries = newColBoundaries;
    if (widget->m_entryCol >= atCol)
	widget->m_entryCol += nInserted;
    if (widget->m_selLeft >= atCol)
	widget->m_selLeft += nInserted;
    if (widget->m_selRight >= atCol)
	widget->m_selRight += nInserted;
    widget->updateHScrollBarParams();
    HScrolledEvent();// 117259 2007-11-09 MEM
    widget->updateCursorWindows();

    // Call users (optional) procedure for expanding the data being displayed
    if (modifyData)
    	ProcessInsertCols(nInserted, atCol-1);

#ifndef NO_UNDO
    // Record for undo
    if (modifyData && undoList != NULL && undoType != -1)
	undoList->AddOp(new colInsertUndoOp(widget, atCol, atCol+nInserted-1,
		undoType, undoLabel));
#endif

    // Redraw if requested.
    if (!suppressRedraw)
	widget->drawCells(0, atCol, INT_MAX, INT_MAX);
}

//
// Delete nDeleted columns beginning at position fromCol from the spreadsheet.
// This has the same effect as a SetDimensions call, except that it maintains
// all the settings for existing columns (column widths, hidden columns, style
// regions, overlaps, and separators), and optionally creates an undo record
// for undoing the operation.  For automatic undo to work, you must provide
// ProcessDeleteCols and ProcessInsertCols methods for InsertCols and its
// counterpart undo/redo operations to call.
//
// If you provide a ProcessDeleteCols method, DeleteCols will call it to
// contract your data structure as requested.
//
// If you do not provide a ProcessDeleteCols method, DeleteCols will only do
// the spreadsheet part of the deletion process, and subsequent to this call
// (prior is ok, too), your Fetch and Store routines must reflect the new row
// and column assignments.
//
#ifndef NO_UNDO
void SpreadsheetInterface::DeleteCols(int nDeleted, int fromCol,
        Boolean modifyData, int undoType, const char  *undoLabel,
    Boolean suppressRedraw)
#else
void SpreadsheetInterface::DeleteCols(int nDeleted, int fromCol,
        Boolean modifyData, int, const char *,
    Boolean suppressRedraw)
#endif
{
    if (fromCol + nDeleted > nCols)
	return;

    // Change fromCol to widget's row/col coordinate system
    fromCol++;

#ifndef NO_UNDO
    // Record deleted content for undo
    char *deletedData = NULL;
    if (widget != NULL && modifyData && undoList != NULL && undoType != -1)
	deletedData = widget->makeTabDelimTable(1, fromCol, nRows,
		fromCol+nDeleted-1);
#endif

    // Reallocate col size dependent arrays (requested col widths & separators)
    // and shuffle their contents to track the change
    int *newColMinWidths = new int [nCols - nDeleted];
    Boolean *newColSeparators = NULL;
    if (colSeparators != NULL)
    	newColSeparators = new Boolean [nCols - nDeleted];
    int col;
    for (col = 0; col < fromCol; col++) {
	newColMinWidths[col] = colMinWidths[col];
	if (colSeparators != NULL)
	    newColSeparators[col] = colSeparators[col];
    }
    for (; col < nCols-nDeleted; col++) {
	newColMinWidths[col] = colMinWidths[col+nDeleted];
	if (colSeparators != NULL)
	    newColSeparators[col] = colSeparators[col+nDeleted];
    }
    if (colSeparators != NULL)
	delete [] colSeparators;
    colSeparators = newColSeparators;
    delete [] colMinWidths;
    colMinWidths = newColMinWidths;
    if (colHeadings != NULL) {
	for (col = fromCol-1; col < fromCol+nDeleted-1; col++)
	    delete [] colHeadings[col];
	for (col = fromCol-1; col < nCols-nDeleted-1; col++)
	    colHeadings[col] = colHeadings[col+nDeleted];
    }

    // Style regions, overlaps, are not size dependent, but need to be updated
    // Regions which begin within the deletion are not properly handled, but
    // I'm doubtful the code would get used if I put it in.
    int i;
    for (i = 0; i < nStyleRegions; i++) {
	if (styleRegions[i].leftCol > fromCol)
	    decrLimited(styleRegions[i].leftCol, nDeleted);
	if (styleRegions[i].rightCol >= fromCol)
	    decrLimited(styleRegions[i].rightCol, nDeleted);
    }
    SHOverlapCell *xol = NULL;
    int nol = NumOverlaps();
    for (i = 0; i < nol; i++)
      {
	xol = Overlap( i ); // retrieve by array index
	if ( xol ) // is it there?
	  {
	    if (xol->col >= fromCol)
	      {
		decrLimited(xol->col, nDeleted);
		decrLimited(xol->toCol, nDeleted);
	      }
	  }
      }

    nCols -= nDeleted;

    // Update the widget's colBoundaries array, entry cell and selection
    if (widget == NULL)
	return;
    int *newColBoundaries = new int[nCols];
    for (col = 0; col < fromCol; col++)
	newColBoundaries[col] = widget->m_colBoundaries[col];
    int delta = widget->m_colBoundaries[fromCol+nDeleted-1] -
	    widget->m_colBoundaries[fromCol-1];
    for (; col < nCols; col++)
	newColBoundaries[col] =
		widget->m_colBoundaries[col+nDeleted] - delta;
    delete [] widget->m_colBoundaries;
    widget->m_colBoundaries = newColBoundaries;
    if (widget->m_entryCol >= fromCol &&
	    widget->m_entryCol < fromCol + nDeleted) {
	int oldRow = widget->m_entryRow, oldCol = widget->m_entryCol;
	widget->m_entryRow = -1;
	widget->m_entryCol = -1;
	widget->m_entryPos = -1;
	if (!suppressRedraw)
	    widget->redisplayTrackedHeadings(oldRow, oldCol, oldRow, oldCol,
		    -1, -1, -1, -1);
    } else if (widget->m_entryCol >= fromCol)
	widget->m_entryCol -= nDeleted;
    if (widget->m_selLeft >= fromCol &&
	    widget->m_selLeft < fromCol + nDeleted)
	widget->unselect(True);
    else if (widget->m_selLeft >= fromCol)
	widget->m_selLeft -= nDeleted;
    if (widget->m_selRight >= fromCol &&
	    widget->m_selRight < fromCol + nDeleted)
	widget->unselect(True);
    else if (widget->m_selRight >= fromCol)
	widget->m_selRight -= nDeleted;
    widget->updateHScrollBarParams();
    HScrolledEvent();// 117259 2007-11-09 MEM
    widget->updateCursorWindows();

    // Call users (optional) procedure for contracting the data being displayed
    if (modifyData)
    	ProcessDeleteCols(nDeleted, fromCol-1);

#ifndef NO_UNDO
    // Record for undo (note: colDeleteUndoOp takes ownership of deletedData)
    // Note that if undoType is 0, we assign a groupID to it, anyhow.  This is
    // done because the undo Apply method does both insertion and data
    // storage, generating multiple records on the redo list for this single
    // one on the undo list.
    if (modifyData && undoList != NULL && undoType != -1) {
	undoList->AddOp(new colDeleteUndoOp(widget, fromCol, nDeleted,
		deletedData, undoType==0?UndoList::GetUndoGroupID():undoType,
		undoLabel));
    }
#endif

    // Redraw if requested.
    if (!suppressRedraw)
	widget->drawCells(0, fromCol, INT_MAX, INT_MAX);
}


//
// Show hidden rows between and adjacent to the range fromRow - toRow
// (inclusive of toRow).
//
void SpreadsheetInterface::ShowRows(int fromRow, int toRow,
	Boolean suppressRedraw)
{
    if (widget == NULL)
	return;
    widget->showRows(fromRow+1, toRow+1, suppressRedraw);
}

//
// Show hidden Columns between and adjacent to the range fromRow - toRow
// (inclusive of toRow).
//
void SpreadsheetInterface::ShowCols(int fromCol, int toCol,
	Boolean suppressRedraw)
{
    if (widget == NULL)
	return;
    widget->showCols(fromCol+1, toCol+1, suppressRedraw);
}

//
// Expose all hidden rows and columns
//
void SpreadsheetInterface::ShowAllHidden(Boolean suppressRedraw)
{
    if (widget == NULL)
	return;

    // For minimal redrawing, figure out whether there actually are hidden
    // rows and/or columns.  If one or the other, ShowRows and ShowCols will
    // limit redrawing to just the modified part.  If both are modified,
    // suppress redraw and draw the whole spreadsheet if requested.
    Boolean hiddenRows = False, hiddenCols = False;
    for (int r = 0; r < NRows(); r++)
	if (IsRowHidden(r))
	    hiddenRows = True;
    for (int c = 0; c < NCols(); c++)
	if (IsColHidden(c))
	    hiddenCols = True;
    if (hiddenRows && hiddenCols) {
	ShowRows(0, NRows(), True);
	ShowCols(0, NCols(), True);
	if (!suppressRedraw)
	    RedrawAll();
    } else if (hiddenRows)
	ShowRows(0, NRows(), suppressRedraw);
    else if (hiddenCols)
	ShowCols(0, NCols(), suppressRedraw);
}


//
// Hide columns fromCol thru toCol (inclusive of toCol)
//
void SpreadsheetInterface::HideCols(int fromCol, int toCol,
	Boolean suppressRedraw)
{
    if (widget == NULL)
	return;
    widget->hideCols(fromCol+1, toCol+1, suppressRedraw);
}

//
// Return true if a row or column is currently hidden.
//
Boolean SpreadsheetInterface::IsRowHidden(int row)
{
    if (widget == NULL)
	return False;

    // add ability to check all rows by sending in INT_MAX
    // SPR 95700 2/18/2005 MEM
    int internal_row = row == INT_MAX ? INT_MAX : row + 1;
    return widget->hiddenRow(internal_row);
}
Boolean SpreadsheetInterface::IsColHidden(int col)
{
    if (widget == NULL)
	return False;
    // add ability to check all columns by sending in INT_MAX
    // SPR 95700 2/18/2005 MEM
    int internal_col = col == INT_MAX ? INT_MAX : col + 1;
    return widget->hiddenCol(internal_col);
}


//
// Currently the spreadsheet has only two zoom levels, 50% and 100%.  ZoomIn
// restores the 100% (normal size) zoom state.
//
void SpreadsheetInterface::ZoomIn()
{
    if (widget == NULL)
	return;
    widget->zoomIn();
}

//
// Currently the spreadsheet has only two zoom levels, 50% and 100%.  ZoomOut
// enters the 50% zoom state.
//
void SpreadsheetInterface::ZoomOut()
{
    if (widget == NULL)
	return;
    widget->zoomOut();
}

//
// Returns True if the spreadsheet widget is currently displaying using a
// zoomed out view.
//
Boolean SpreadsheetInterface::IsZoomedOut()
{
    if (widget == NULL)
	return False;
    return widget->m_zoomedOut;
}


//
// Returns true if the cell is obscured by an overlapping cell.  If the cell
// overlaps other cells, returns the extents in toRow and toCol.  Can
// optionally return the row and column of the cell overlapping one which
// is obscured.  Fills in toRow, toCol, obscuringRow, and obscuring col
// regardless of whether cell is involved with overlapping.
//
Boolean SpreadsheetInterface::checkOverlap(int row, int col,
	int *toRow, int *toCol, int *obscuringRow, int *obscuringCol)
{
    // Fill in the return values for the usual case of no overlaps
    *toRow = row;
    *toCol = col;
    if (obscuringRow != NULL)
	*obscuringRow = row;
    if (obscuringCol != NULL)
	*obscuringCol = col;

    // Consult the user callback proc, if there is one.
    int toR = row-1;
    int toC = col-1;
    int obscR, obscC;
    if (FetchCellOverlap(row-1, col-1, toR, toC, obscR, obscC)) {
	if (obscuringRow != NULL)
	    *obscuringRow = obscR + 1;
	if (obscuringCol != NULL)
	    *obscuringCol = obscC + 1;
	return True;
    }
    if (toR != row-1 || toC != col-1) {
	*toRow = min(nRows-2, toR) + 1;
	*toCol = min(nCols-2, toC) + 1;
	return False;
    }

    // Scan the overlap list for a match
    SHOverlapCell *xol = NULL;
    int nol = NumOverlaps();
    for (int i = 0; i < nol; i++)
      {
	xol = Overlap( i ); // retrieve by array index
	if ( xol )
	  {
	    if (xol->row == row && xol->col == col)
	      {
		*toRow = xol->toRow;
		*toCol = xol->toCol;
		return False;
	      }
	    if (row >= xol->row && row <= xol->toRow
		&& col >= xol->col && col <= xol->toCol)
	      {
		if (obscuringRow != NULL)
		  *obscuringRow = xol->row;
		if (obscuringCol != NULL)
		  *obscuringCol = xol->col;
		return True;
	      }
	  }
      }
    return False;
}

//
// Return true if cell (row, col) is within SHStyleRegion, region.
//
inline Boolean inStyleRegion(int row, int col, SHStyleRegion *region)
{
    return col >= region->leftCol && col <= region->rightCol &&
	    row >= region->topRow && row <= region->bottomRow;
}

//
// lookup a cell in the style region map and return the associated style
//
int SpreadsheetInterface::styleFromRegions(int row, int col)
{
    for (int i = 0; i < nStyleRegions; i++)
	if (inStyleRegion(row, col, &styleRegions[i]))
	    return styleRegions[i].style;
    return SH_STY_PLAIN;
}

//
// Allocates and returns a record of column spacing from the widget's
// colBoundaries array for later use by updateDefaultColWidths.  The returned
// list must either be passed to updateDefaultColBoundaries (which frees it),
// or be explicitly freed by the caller (if non-null).  overrideUser forces
// the cols between user col numbers fromCol and toCol to be treated as if
// they are at the default setting (modified) by updateDefaulColWidths.
//
int *SpreadsheetInterface::preserveColWidths(Boolean overrideUser,
	int fromCol, int toCol)
{
    if (widget == NULL)
	return NULL;
    int *colWidths = new int[nCols];
    for (int col = 0; col < nCols; col++) {
	int width = widget->m_colBoundaries[col] -
		(col == 0 ? 0 : widget->m_colBoundaries[col-1]);
	if (width == widget->defaultColWidth(col) ||
		overrideUser && col >= fromCol+1 && col <= toCol+1)
	    colWidths[col] = width;
	else
	    colWidths[col] = -1;
    }
    return colWidths;
}

//
// Works in conjunction with preserveColWidths to properly dynamically
// update a live spreadsheet widget for a change in any of the factors
// affecting default column width.  Will only change boundaries which are
// still at their default widths.  Those specifically set by the spreadsheet
// user will be left alone.  Makes appropriate redraw requests for changed
// areas, unless suppressRedraw is true, in which case nothing is drawn.
// If widths were changed, return the index of the first column changed (and
// therefore the column where drawing began if suppressRedraw is False), or
// -1 if nothing changed.
//
// REMEMBER: This frees origColBoundaries.
//
int SpreadsheetInterface::updateDefaultColWidths(int *origColWidths,
    	Boolean suppressRedraw)
{
    if (widget == NULL || origColWidths == NULL)
	return -1;
    int changedFromCol = -1;

    for (int col = 0; col < nCols; col++) {
	if (origColWidths[col] != -1) {
	    int newWidth = widget->defaultColWidth(col);
	    if (newWidth != origColWidths[col]) {
		if (changedFromCol == -1)
		    changedFromCol = col;
		int delta = newWidth - origColWidths[col];
		for (int i = col; i < nCols; i++)
		    widget->m_colBoundaries[i] += delta;
	    }
	}
    }

    widget->updateCursorWindows();
    widget->updateHScrollBarParams();
    HScrolledEvent();// 117259 2007-11-09 MEM
    if (!suppressRedraw && changedFromCol != -1)
	widget->drawCells(0, changedFromCol, nRows, nCols);
    delete [] origColWidths;
    return changedFromCol;
}

//
// Allocates and returns a record of row spacing from the widget's
// rowBoundaries array for later use by updateDefaultRowHeights.  The returned
// list must either be passed to updateDefaultRowBoundaries (which frees it),
// or be explicitly freed by the caller (if non-null).  overrideUser forces
// the rows between user row numbers fromRow and toRow to be treated as if
// they are at the default setting (modified) by updateDefaultRowHeights.
//
int *SpreadsheetInterface::preserveRowHeights(Boolean overrideUser,
	int fromRow, int toRow)
{
    if (widget == NULL)
	return NULL;
    int *rowHeights = new int[nRows];
    for (int row = 0; row < nRows; row++) {
	int height = widget->m_rowBoundaries[row] -
		(row == 0 ? 0 : widget->m_rowBoundaries[row-1]);
	if (height == widget->defaultRowHeight(row) ||
		overrideUser && row >= fromRow+1 && row <= toRow+1)
	    rowHeights[row] = height;
	else
	    rowHeights[row] = -1;
    }
    return rowHeights;
}

//
// Works in conjunction with preserveRowHeights to properly dynamically
// update a live spreadsheet widget for a change in any of the factors
// affecting default rowumn height.  Will only change boundaries which are
// still at their default heights.  Those specifically set by the spreadsheet
// user will be left alone.  Makes appropriate redraw requests for changed
// areas, unless suppressRedraw is true, in which case nothing is drawn.
// NOTE: This frees origRowHeights.
//
void SpreadsheetInterface::updateDefaultRowHeights(int *origRowHeights,
    	Boolean suppressRedraw)
{
    if (widget == NULL || origRowHeights == NULL)
	return;
    int changedFromRow = -1;

    for (int row = 0; row < nRows; row++) {
	if (origRowHeights[row] != -1) {
	    int newHeight = widget->defaultRowHeight(row);
	    if (newHeight != origRowHeights[row]) {
		if (changedFromRow == -1)
		    changedFromRow = row;
		int delta = newHeight - origRowHeights[row];
		for (int i = row; i < nRows; i++)
		    widget->m_rowBoundaries[i] += delta;
	    }
	}
    }

    widget->updateCursorWindows();
    widget->updateVScrollBarParams();
    VScrolledEvent();// 117259 2007-11-09 MEM
    if (!suppressRedraw && changedFromRow != -1)
	widget->drawCells(changedFromRow, 0, nRows, nRows);
    delete [] origRowHeights;
}

#ifndef NO_UNDO
//
// Undo row/col insert/delete operations
//
undoApplyResult rowInsertUndoOp::Apply(UndoList*)
{
    if ( CustomPreApply() > 0 ) // custom undo, app support 8-18-04 VG
    return UNDO_ABORT;

    // Delete the rows, DeleteRows will record the operation for redo
    widget->m_io->DeleteRows(thruRow-fromRow+1, fromRow-1, True, 0, NULL);
    XmProcessTraversal((Widget)widget, XmTRAVERSE_CURRENT);
    CustomPostApply();
    return UNDO_SUCCESS;
}
undoApplyResult colInsertUndoOp::Apply(UndoList*)
{
    if ( CustomPreApply() > 0 ) // custom undo, app support 8-18-04 VG
    return UNDO_ABORT;

    // Delete the rows, DeleteRows will record the operation for redo
    widget->m_io->DeleteCols(thruCol-fromCol+1, fromCol-1, True, 0, NULL);
    XmProcessTraversal((Widget)widget, XmTRAVERSE_CURRENT);

    CustomPostApply();
    return UNDO_SUCCESS;
}
undoApplyResult rowDeleteUndoOp::Apply(UndoList*)
{
    if ( CustomPreApply() > 0 ) // custom undo, app support 8-18-04 VG
    return UNDO_ABORT;

    // Reinsert the removed rows, InsertRows will record the operation for redo
    widget->m_io->InsertRows(nRows, atRow-1, True, 0, NULL);
    widget->storeTabDelimTable(deletedData, atRow, 1, atRow + nRows - 1,
	    widget->m_io->NCols(), True, 0, NULL);
    XmProcessTraversal((Widget)widget, XmTRAVERSE_CURRENT);
    CustomPostApply();
    return UNDO_SUCCESS;
}
undoApplyResult colDeleteUndoOp::Apply(UndoList*)
{
    if ( CustomPreApply() > 0 ) // custom undo, app support 8-18-04 VG
    return UNDO_ABORT;

    // Reinsert the removed cols, InsertCols will record the operation for redo
    widget->m_io->InsertCols(nCols, atCol-1, True, 0, NULL);
    widget->storeTabDelimTable(deletedData, 1, atCol, widget->m_io->NRows(),
	    atCol + nCols - 1, True, 0, NULL);
    XmProcessTraversal((Widget)widget, XmTRAVERSE_CURRENT);
    CustomPostApply();
    return UNDO_SUCCESS;
}

void rowInsertUndoOp::CustomCtor() // called at the end of the constructor 8-18-04 VG
{
  if ( widget && widget->m_io ) widget->m_io->CustomUndoCtor ( this );
}

int rowInsertUndoOp::CustomPreApply() // called at the beginning of Apply
{
  if ( widget && widget->m_io ) return widget->m_io->CustomUndoPreApply ( this );
  return 0;
}

void rowInsertUndoOp::CustomPostApply() // called at the end of (successful) Apply
{
  if ( widget && widget->m_io ) widget->m_io->CustomUndoPostApply ( this );
}

void colInsertUndoOp::CustomCtor() // called at the end of the constructor 8-18-04 VG
{
  if ( widget && widget->m_io ) widget->m_io->CustomUndoCtor ( this );
}

int colInsertUndoOp::CustomPreApply() // called at the beginning of Apply
{
  if ( widget && widget->m_io ) return widget->m_io->CustomUndoPreApply ( this );
  return 0;
}

void colInsertUndoOp::CustomPostApply() // called at the end of (successful) Apply
{
  if ( widget && widget->m_io ) widget->m_io->CustomUndoPostApply ( this );
}

void rowDeleteUndoOp::CustomCtor() // called at the end of the constructor 8-18-04 VG
{
  if ( widget && widget->m_io ) widget->m_io->CustomUndoCtor ( this );
}

int rowDeleteUndoOp::CustomPreApply() // called at the beginning of Apply
{
  if ( widget && widget->m_io ) return widget->m_io->CustomUndoPreApply ( this );
  return 0;
}

void rowDeleteUndoOp::CustomPostApply() // called at the end of (successful) Apply
{
  if ( widget && widget->m_io ) widget->m_io->CustomUndoPostApply ( this );
}

void colDeleteUndoOp::CustomCtor() // called at the end of the constructor 8-18-04 VG
{
  if ( widget && widget->m_io ) widget->m_io->CustomUndoCtor ( this );
}

int colDeleteUndoOp::CustomPreApply() // called at the beginning of Apply
{
  if ( widget && widget->m_io ) return widget->m_io->CustomUndoPreApply ( this );
  return 0;
}

void colDeleteUndoOp::CustomPostApply() // called at the end of (successful) Apply
{
  if ( widget && widget->m_io ) widget->m_io->CustomUndoPostApply ( this );
}

void rowInsertUndoOp::DebugDump () // 8-18-04 VG
{
  fprintf ( stderr, "rowInsertUndoOp 0x%tX, ", (uintptr_t)this ); // 32_to_64_porting
  fprintf ( stderr, "id=%d, ", GetGroupID()  );
  fprintf ( stderr, "ty=%d, ", GetTypeTag() );
  fprintf ( stderr, "lb=%s, ", GetLabel() ? GetLabel()  : "NULL" );
  fprintf ( stderr, "r=%d to %d\n", fromRow, thruRow );
}

void colInsertUndoOp::DebugDump () // 8-18-04 VG
{
  fprintf ( stderr, "colInsertUndoOp 0x%tX, ", (uintptr_t)this ); // 32_to_64_porting
  fprintf ( stderr, "id=%d, ", GetGroupID()  );
  fprintf ( stderr, "ty=%d, ", GetTypeTag() );
  fprintf ( stderr, "lb=%s, ", GetLabel() ? GetLabel()  : "NULL" );
  fprintf ( stderr, "c=%d to %d\n", fromCol, thruCol );
}

void rowDeleteUndoOp::DebugDump () // 8-18-04 VG
{
  fprintf ( stderr, "rowDeleteUndoOp 0x%tX, ", (uintptr_t)this ); // 32_to_64_porting
  fprintf ( stderr, "id=%d, ", GetGroupID()  );
  fprintf ( stderr, "ty=%d, ", GetTypeTag() );
  fprintf ( stderr, "lb=%s, ", GetLabel() ? GetLabel()  : "NULL" );
  fprintf ( stderr, "tx=%s, ", deletedData?deletedData :"");
  fprintf ( stderr, "r=%d, n=%d\n", atRow, nRows  );
}

void colDeleteUndoOp::DebugDump () // 8-18-04 VG
{
  fprintf ( stderr, "colDeleteUndoOp 0x%tX, ", (uintptr_t)this ); // 32_to_64_porting
  fprintf ( stderr, "id=%d, ", GetGroupID()  );
  fprintf ( stderr, "ty=%d, ", GetTypeTag () );
  fprintf ( stderr, "lb=%s, ", GetLabel() ? GetLabel() : "NULL" );
  fprintf ( stderr, "tx=%s, ", deletedData?deletedData :"");
  fprintf ( stderr, "c=%d, n=%d\n", atCol, nCols );
}

#endif

//
// Copy an array of string pointers and any strings it points to (may contain
// NULLs)
//
static char **copyStringList(const char **list, int length)
{
    if (list == NULL)
	return NULL;
    char **newList = new char *[length];
    for (int i = 0; i < length; i++) {
	newList[i] = new char [strlen(list[i])+1];
	strcpy(newList[i], list[i]);
    }
    return newList;
}

//
// Free all of the (non-NULL) strings in array of strings, list.
//
static void freeStringList(char **list, int length)
{
    for (int i = 0; i < length; i++)
	delete [] list[i];
    delete [] list;
}



// allows the spreadsheet to inform other interested parties that a scrolling
// event has occurred. By default, the sheet does nothing. These calls are
// placed after the updateVScrollBarParams and updateHScrollBarParams as
// appropriate. 117259 2007-11-09 MEM
void SpreadsheetInterface::VScrolledEvent()
{
    // by default, does nothing
}
// allows the spreadsheet to inform other interested parties that a scrolling
// event has occurred. By default, the sheet does nothing. These calls are
// placed after the updateVScrollBarParams and updateHScrollBarParams as
// appropriate. 117259 2007-11-09 MEM
void SpreadsheetInterface::HScrolledEvent()
{
    // by default, does nothing
}

// allows the spreadsheet to inform other interested parties that a resize
// event has occurred. By default, the sheet does nothing. This call is made
// at the end of resize. 124564 2009-05-13 MEM
void SpreadsheetInterface::ResizeEvent(bool )
{
    // by default, does nothing
}

void SpreadsheetInterface::ResetSeekPosition ()
{
  seek_row=0;    // seed current locus
  seek_col=0;    // seed current locus
  seek_pos=0;    // seed current locus
  seek_top=0;     // limit range top
  seek_bottom = INT_MAX; // limit range bottom
  seek_left=0;    // limit range left side
  seek_right= INT_MAX;   // limit range right side
}

void SpreadsheetInterface::GetSeekPosition (int *irow, int *icol, int *ipos )
{
  *irow = seek_row;
  *icol = seek_col;
  *ipos = seek_pos;
}

// this method depends on the current search to set the location
// of the from string. It will check this and return 1 if it is
// unable to do this action. Otherwise it will return 0 on success
// NOTE: Tool must check that viewing is Expression mode and should
// also not allow replace in read only cells.
int SpreadsheetInterface::ReplaceCellSubstring ( int row, int col, int position, char *from_str, char* to_str  )
{
  int fslen = 0, tslen = 0, clen = 0;
  if ( from_str == NULL ) return 1; // duh, where's the from string
  if ( position == SEARCH_CELL_END ) return 1;
  fslen = strlen (from_str);
  if (to_str) tslen =strlen (to_str); // its possible to send in a NULL for the to string.
  char *cell_string = FetchCellText( row, col, False, False ); // get the cell string - ignore v/e mode for now...
  if ( cell_string ) // has one, continue
    {
      clen = strlen ( cell_string );

      /// make sure the expect substring is in the target string - the user may
      // have already replaced the str does it matter if were case sensitive or not ???
      if ( strncasecmp( &cell_string[position], from_str, fslen ) != 0 ) return 1;

      char *new_value = NULL; // make a new string
      int nn = 0, nlen = clen + tslen + 1;
      new_value = new char[nlen];   // make a new string composition
      for ( nn=0; nn<nlen; nn++ ) new_value[nn] = '\0'; // clear!

      for ( nn=0; nn< position; nn++ ) // copy
	new_value[nn] = cell_string [nn];
      strcat ( new_value, to_str ); // append replace str
      for ( nn=position; nn<clen; nn++ ) // append remaining old text
	new_value[nn+tslen] = cell_string[nn+fslen];

      StoreCellText( row, col, (const char *)new_value, False );  // send it back to the sheet
      RedrawCell ( row, col ); // make it visible (maybe)
      // this has the side effect that it recalls StoreCellText() ... mega-ow.
      // if ( reselect_str ) // reselect it if desired
      //   SelectText (position, position+tslen );
      delete [] new_value;
      new_value = NULL;
      return 0;
    }
  return 1;
}

// find where we are, and where we should go next...
// eeek.
int SpreadsheetInterface::NextSeekPosition ( int *irow, int *icol, int *ipos, int dir )
{
  // the 'pos' value is a little triki, because we dont know how
  // long the string in the cell is here ( though we could look it
  // up I suppose, burn some more time ). When do we like overflow
  // into the next cell ? Assign it MAX_INT to seek_pos when were
  // done scanning ++ and 0 when were scanning -- ?

  if ( !dir ) // going downwards
    {
      if ( seek_pos == SEARCH_CELL_END ) // go to the next cell
	{
	  seek_pos = SEARCH_CELL_BEGIN; // next!
	  seek_col++; // inc col count
	  if ( seek_col > seek_right ) // hit the right wall
	    {
	      seek_col = seek_left; // make it the left wall
	      seek_row++; // and inc the row count
	      if ( seek_row > seek_bottom ) // weve reached bottom
		{
		  *irow = seek_row;
		  *icol = seek_col;
		  *ipos = seek_pos;
		  return 0; // start to dig. were done
		}
	    }
	}
      else  // go to the next pos in the current cell.
      {
           seek_pos++;
      }

      *irow = seek_row;
      *icol = seek_col;
      *ipos = seek_pos;
      return 1; // we can keep on working.
    }
  else // up, up and away.
    {

      if ( seek_pos == SEARCH_CELL_BEGIN ) // go to the next cell
	{
	  seek_pos = SEARCH_CELL_END; // next!
	  seek_col--; // inc col count
	  if ( seek_col < seek_left ) // hit the left wall
	    {
	      seek_col = seek_right; // make it the left wall
	      seek_row--; // and inc the row count
	      if ( seek_row < seek_top ) // weve reached topside
		{
		  *irow = seek_row;
		  *icol = seek_col;
		  *ipos = seek_pos;
		  return 0; // were done
		}
	    }
	}
      else  // go to the prev pos in the current cell.
      {
      	   seek_pos--;
      }

      *irow = seek_row;
      *icol = seek_col;
      *ipos = seek_pos;
      return 1; // keep on working.
    }
    // you never get here .. one of the if/elses will return
}
#ifndef NO_UNDO

rowInsertUndoOp::rowInsertUndoOp(_SpreadsheetRec *w, int from, int thru, int group, const char *undoLabel)
{
   SetTypeTag(UNDO_TAG_ROWINS);
   widget=w;
   fromRow=from;
   thruRow=thru;
   SetLabel(undoLabel);
   SetGroupID(group);
   CustomCtor();
}

colInsertUndoOp::colInsertUndoOp(_SpreadsheetRec *w, int from, int thru, int group, const char *undoLabel)
{
   SetTypeTag(UNDO_TAG_COLINS);
   widget=w;
   fromCol=from;
   thruCol=thru;
   SetLabel(undoLabel);
   SetGroupID(group);
   CustomCtor();
}

rowDeleteUndoOp::rowDeleteUndoOp(_SpreadsheetRec *w, int at, int n, char *data, int group, const char *undoLabel)
{
   SetTypeTag(UNDO_TAG_ROWDEL);
   widget=w;
   atRow=at;
   nRows=n;
   deletedData=data;
   SetLabel(undoLabel);
   SetGroupID(group);
   CustomCtor();
}

colDeleteUndoOp::colDeleteUndoOp(_SpreadsheetRec *w, int at, int n, char *data, int group, const char *undoLabel)
{
   SetTypeTag(UNDO_TAG_COLDEL);
   widget=w;
   atCol=at;
   nCols=n;
   deletedData=data;
   SetLabel(undoLabel);
   SetGroupID(group);
   CustomCtor();
}

#endif

// this is the work-in-progress string finder for the spreadsheet.
// it will work on most sheets, but it virtual, so if you have
// special requirements, you will have the ability to handle them.
// LTXun24511 11-14-02 VG
int SpreadsheetInterface::FindString ( char *search_string, int csen, int dir, Boolean useValue )
{
  if ( search_string == NULL ) return False;
  int ival = False;
  int row = 0, col = 0, pos = 0, slen = 0, clen = 0;
  int search_result = False;
  char *cell_string = NULL;

  seek_top = 0; // set up default seek range to be the entire sheet.
  seek_bottom = NRows();
  seek_left=0;
  seek_right = NCols();

  slen = strlen ( search_string );
  if ( slen == 0 ) return False;

  while ( NextSeekPosition ( &row, &col, &pos, dir ) != 0 )
    {
      cell_string = FetchCellText( row, col, useValue, False ); // get the cell string - ignore v/e mode for now...
      if ( cell_string ) // has one, continue
	{
	  clen = strlen ( cell_string );
	  if ( !dir ) // go thataway >
	    {
	      if ( clen >= slen && clen > 0 && pos < clen ) // we can compare it
		{
		  if ( !csen ) search_result = strncasecmp(&cell_string[pos], search_string, slen );
		  else search_result = strncmp( &cell_string[pos], search_string, slen ); // 3-21-95 VG
		  if ( search_result == 0 ) // fish on!
		    {
		      if ( ChangeEntryCell ( row, col ) ) // move the entry cell to where the match is
			{
			  // SelectText ( pos, pos+slen ); ** HEY!! this fires off the store cell text **
			  seek_row=row;    // current locus
			  seek_col=col;    // current locus
			  seek_pos=pos;    // current locus
			}
		      else // were in the same cell, ChangeEntryCell does not re-change itself.
			{
			  // if ( seek_row==row && col==seek_col ) SelectText ( pos, pos+slen );
			}

		      // replace all function can be coded here
		      delete [] cell_string;
              cell_string = NULL;
		      return True; // we've matched therefor we be.
		    }
		}
	      else seek_pos = SEARCH_CELL_END; // did you signal?
	    }
	  else // rev search, make 7 up yours.
	    {
	      if ( pos == SEARCH_CELL_END )  { pos = clen; seek_pos = clen; }
	      if ( clen >= slen && clen > 0 && pos >= 0 ) // we can compare it
		{
		  if ( !csen ) search_result = strncasecmp(&cell_string[pos], search_string, slen );
		  else search_result = strncmp( &cell_string[pos], search_string, slen ); // 3-21-95 VG
		  if ( search_result == 0 ) // matched
		    {
		      if ( ChangeEntryCell ( row, col ) )
			{
			  // SelectText ( pos, pos+slen);
			  seek_row=row;    // current locus
			  seek_col=col;    // current locus
			  seek_pos=pos;    // current locus
			}
		      else
			{
			  // if ( seek_row==row && col==seek_col ) SelectText ( pos, pos+slen );
			}
                // clean up before we return
              delete [] cell_string;
              cell_string = NULL;
              return True;
		    }
		}
	      else seek_pos = 0; // did you signal?
	    }
	}
      else // null or empty string, tag it and keep lookin
	{
	  if (!dir) seek_pos = SEARCH_CELL_END;
	  else seek_pos = 0; // did you signal?
	}
      // clean up before we try again
      if (cell_string) {
          delete [] cell_string;
          cell_string = NULL;
      }
    }

  return False; // it doesnt exist
}

void SpreadsheetInterface::SheetBusy ( int value ) // added 2-20-03 VG
{
  if (widget == NULL)
    return;
  widget->sheet_busy ( value );
}

int SpreadsheetInterface::IsSheetBusy ()  // added 2-20-03 VG
{
  if (widget == NULL)
    return False;
  return ( widget->is_sheet_busy() );
}

void overlap_array::dealloc_node ( int at_index )
{
  if ( get_index ( at_index ) != NULL )
    {
      SHOverlapCell * temp = ( SHOverlapCell *)get_index ( at_index );
      delete temp;
      temp = NULL;
      clear_index ( at_index );
    }
}

overlap_array::overlap_array (): pointer_base (), handle_gen (1)
{
  set_grow_size ( 15 ); // sets grow_by sizing
}

overlap_array::~overlap_array()
{
  for ( int i=0; i<void_ptr_length; i++ )
    dealloc_node(i);
}

void overlap_array::Zap()
{
  for ( int i=0; i<void_ptr_length; i++ )
    dealloc_node(i);
  calculate_internals();
}

SHOverlapCell* overlap_array::overlap( int nn )  // by index
{
  if  ( nn >= 0 && nn < void_ptr_length )
    {
      return (( SHOverlapCell*)void_ptr[nn] );
    }
  return ( ( SHOverlapCell*)NULL );
}

SHOverlapCell* overlap_array::get_overlap( int xhandle ) // by handle
{
  SHOverlapCell *sample = NULL;
  for ( int nn=0; nn<void_ptr_length; nn++ )
    {
      sample = (SHOverlapCell *)void_ptr[nn];
      if ( sample )
	{
	  if ( sample->handle == xhandle )
	    return ( sample );
	}
    }
  return ( ( SHOverlapCell*)NULL);
}

SHOverlapCell* overlap_array::get_overlap( int tlr, int tlc, int brr, int brc ) // by area
{
  SHOverlapCell *sample = NULL;
  for ( int nn=0; nn<void_ptr_length; nn++ )
    {
      sample = (SHOverlapCell *)void_ptr[nn];
      if ( sample )
	{
	  if ( sample->row == tlr
	       && sample->col == tlc
	       && sample->toRow == brr
	       && sample->toCol == brc )
	    return ( sample );
	}
    }
  return ( ( SHOverlapCell*)NULL);
}

int overlap_array::get_overlap_handle( int tlr, int tlc, int brr, int brc ) // by area
{
  SHOverlapCell *sample = NULL;
  for ( int nn=0; nn<void_ptr_length; nn++ )
    {
      sample = (SHOverlapCell *)void_ptr[nn];
      if ( sample )
	{
	  if ( sample->row == tlr
	       && sample->col == tlc
	       && sample->toRow == brr
	       && sample->toCol == brc )
	    return ( sample->handle );
	}
    }
  return ( -1 );
}

// Copy in the user's data, offsetting by one (because internal row/col
// numbers take in to account heading rows/cols), and taking care not to
// mess up if the user has specified a value of INT_MAX, which we don't
// want to increment because it will become -1.

void overlap_array::DebugDump() const
{
  SHOverlapCell *temp = NULL;
  fprintf ( stderr, "overlap_array::DebugDump(), void_ptr = 0x%tX\n", (uintptr_t)void_ptr ); // 32_to_64_porting
  fprintf ( stderr, "void_ptr_length = %d, last_used = %d\n",
	    void_ptr_length, get_last() );
  fprintf ( stderr, "number_valid = %d, grow_by = %d\n",
	    get_non_null(), grow_by );
  fprintf ( stderr, "pointer array : \n" );
  for ( int i=0; i<void_ptr_length; i++ )
    {
      fprintf ( stderr, "\tvoid_ptr[%3d] = 0x%tX ", i, (uintptr_t)void_ptr[i] ); // 32_to_64_porting
      if ( void_ptr[i] )
	{
	  temp = (SHOverlapCell *)void_ptr[i];
	  fprintf ( stderr, " = OverlapCell[%d] %d,%d,%d,%d\n",
		    temp->handle,
		    temp->row, temp->col,
		    temp->toRow, temp->toCol );
	}
      else
	fprintf ( stderr, "\n" );
    }
  fprintf ( stderr, "\n" );
}

// drawing API extension 2009-05-05 MEM
// True we are going to make this a list
void SpreadsheetInterface::EnableListMode(Boolean value)
{
  if (widget == NULL)
return;
  widget->enableListMode (value);
}


// overlap API additions 3-7-03 VG
int SpreadsheetInterface::NumOverlaps()  // how many are programmed
{
  if ( overlaps )
    {
      return overlaps->get_last()+1;
    }
  else return 0;
}


SHOverlapCell* SpreadsheetInterface::Overlap( int num ) // retrieve by array index
{
  if ( overlaps )
    return ( overlaps->overlap(num) );
  else return NULL;
}


//
// for app spreadsheets that do not require these services.
// The default state is enabled. 4-18-03 VG
//
void SpreadsheetInterface::EnableCutPaste(int value)
{
    if (widget == NULL)
	return;
    widget->enableCutPaste (value);
}
//
// for app spreadsheets that do require this service.
// The default state is disabled. 2-17-04 MEM
//
void SpreadsheetInterface::EnableMultiRowPaste(int value)
{
    if (widget == NULL)
    return;
    widget->enableMultiRowCCP(value);
}

#ifndef NO_UNDO

// For custom and embedded undo classes. this method is
// called at the end of the undo constructor 8-18-04 VG
void SpreadsheetInterface::CustomUndoCtor ( UndoOperation *opx )
{
  if (opx) // tag this undo op as one of ours, so we can recontext later.
    {
      opx->SetContextInfo1 (GetContext1() );
      opx->SetContextInfo2 ( GetContext2() );
    }
}

// automagically seek, focus the spreadsheet in the app, and is used
// by the custom and embedded undo classes. return 0 for success.  8-17-04 VG
int SpreadsheetInterface::CustomUndoPreApply(UndoOperation *) // called at the beginning of undo Apply
{
  return 0;
}

// called at the end of successful undo Apply
void SpreadsheetInterface::CustomUndoPostApply(UndoOperation *)
{
}

// values for encoding spreadsheetInferface identity into embedded undo  8-17-04 VG
int SpreadsheetInterface::GetContext1() { return 0; }
int SpreadsheetInterface::GetContext2() { return 0; }
char SpreadsheetInterface::GetContext3() { return 0; }
char SpreadsheetInterface::GetContext4() { return 0; }

#endif

SHUndoEvent::SHUndoEvent( int groupId, shStoreOpType  opType, const char *label )
: m_GroupId(groupId),
  m_OpType(opType),
  m_Label (NULL),
  m_Done (False )
{
    if (label) {
        m_Label = (char*)label;
        if (label != LABEL_WITH_CONTENT ) {
            m_Label = SHStrDup(label);
        }
    }
}
SHUndoEvent::~SHUndoEvent()
{
    if (m_Label && m_Label != LABEL_WITH_CONTENT) {
        delete [] m_Label;
    }
}

/** virtual CanAutoAddRow
 * allows the concrete spreadsheet to say whether or not it can automatically
 * add a row. Default says no
 */
Boolean SpreadsheetInterface::CanAutoAddRow(int , int )
{
    return False;
}
/** CanAutoAddCol
 * allows the concrete spreadsheet to say whether or not it can automatically
 * add a column. Default says no
 */
Boolean SpreadsheetInterface::CanAutoAddCol(int , int )
{
    return False;
}

/** virtual CanPasteCell
 * allows a spreadsheet to decide on a cell by cell basis if the cell can be
 * pasted to.
 * Note that we are not facilitating the error checking that the object does.
 * Therefore, the interface does not pass down the string to check as the
 * UI should not be in the object error checking business.
 * Default checks that the cell exists
 * */
Boolean SpreadsheetInterface::CanPasteCell(int row, int col)
{
    // in other words the cell has to exist
    return  (row < NRows() && col < NCols());
}


/** virtual releaseCells
 * helper function to iterate through the cells char* array
 * and release the allocated memory
 */
void  SHPasteHandler::releaseCells(char ** cells, int num_cells)
{
    if (cells)
    {
        for ( int nn = 0; nn<num_cells; nn++ ) // remove old memory
        {
            if (cells[nn]) delete [] cells[nn];
            cells[nn] = NULL;
        }
        delete [] cells;
    }
}

/**virtual GetClipboardStats
 * given a string deliminated by \t and \n, determine how many rows and
 * columns the string represents.
 */
void  SHPasteHandler::GetClipboardStats(const char *string, int stringLength, int *rows, int *cols)
{
   *rows = 0;
   *cols = 0;

    signed int id = 0;
    if (string && stringLength)
    {
        int num_cols = 0;
        int num_rows = 0;

        // simp checking, count rows, cols
        for (id=0; id<stringLength; id++ )
        {
           if ( string[id] == '\n' )
           {
              num_rows++;
              num_cols++; // b/c the last column will not have the ending '\t', increment
                          // our column count always. MEM
           }
           else if ( string[id] == '\t' ) num_cols++;
        }

        // b/c the last row will not have the ending '\n' increment our row count always
        // this will also take care of case of a single row MEM
        if (num_rows == 0 || string[stringLength-1] != '\n') num_rows++;

        // b/c the last column will not have the ending '\t' increment our column count
        // always. This will also take care of the case of a single column  MEM
        if (num_cols == 0
               || (string[stringLength-1] != '\n' && string[stringLength-1] != '\t'))
        {
          num_cols++;
        }

        // pass out our row count
        *rows = num_rows;

        // b/c we want the number of columns, NOT the number of '\t's, convert the
        // column count into the number of columns. For example, say we have a 2x3
        // region. num_columns would equal 6 and num_rows would equal 3, so *cols now
        // equals 2 MEM
        *cols = num_cols/num_rows;
    }
}

/**virtual ClipboardStats
 * reads the contents of the clipboard and calls GetClipboardStats
 * to determine the number of rows and columns. It returns the number
 * of row and columns from the current paste buffer and True on success,
 * It returns False if there is an error, the paste buffer is empty or
 * it does not contain rows and columns. Note that a single cell is 1 row
 * and 1 column
 */
Boolean SHPasteHandler::ClipboardStats ( int *rows, int *cols )
{
   if (m_sheet == NULL)
      return False;

  *rows = 0;
  *cols = 0;

  // Fetch clipboard contents
  unsigned long length, retLength, num_rows = 0, num_cols = 0;
  if ( XmClipboardInquireLength(XtDisplay(m_sheet->GetWidget()), XtWindow(m_sheet->GetWidget()), (char *)"STRING",
                &length) != ClipboardSuccess || length == 0 )
    return False; // nutin to paste

  long id = 0;
  char *string = new char[length+1];
  if ( XmClipboardRetrieve(XtDisplay(m_sheet->GetWidget()), XtWindow(m_sheet->GetWidget()), (char *)"STRING", string,
               length, &retLength, &id) != ClipboardSuccess || retLength == 0 )
    {
      delete [] string;
      return False; // still nutin
    }
  string[retLength] = '\0';

  //use the common count function
  GetClipboardStats(string, retLength, rows, cols);

  delete [] string;
  return True;
}

/** IsToken
 * iterates through the tokens to see if any match the given character. Returns True if found.
 * otherwise, False.
 */
Boolean IsToken(char c, const char * tokens)
{
    while (tokens && *tokens)
    {
        // if a token is found
        if (c == *tokens)
        {
            return True;
        }
        tokens++;
    }
    return False;
}
/** SHStrTok
 * Not reentrant. Breaks up the given string when a token is found.
 * First time you call it, send in your string. There after, send it
 * NULL as the new string. This function changes the string's contents
 * Its a very badddd function.
 */
const char * SHStrTok(char * new_string, const char * tokens)
{
    static char * mine_now = NULL;
    if (tokens == NULL) return NULL;

    if (new_string)
    {
        mine_now = new_string;
    }

    const char * strPtr = NULL;
    // now check if we're done with this string
    if (mine_now && *mine_now != '\0')
    {
        // pt to the beginning
        strPtr = mine_now;
        while (mine_now && *mine_now)
        {
            if (IsToken(*mine_now, tokens))
            {
                *mine_now = '\0';
                mine_now++;
                break;
            }

            mine_now++;
        }
    }
    return strPtr;
}

/**virtual DecomposeClipboard
 * returns 2d array of strings that comprises the current paste buffer.
 * Returns NULL if there is an error, there are no rows or columns, or the
 * paste buffer is empty. The calling function should call releaseCells
 * to properly dispose of the allocated memory.
 */
char ** SHPasteHandler::DecomposeClipboard(int *rows, int *cols)
{
  if (m_sheet == NULL)
      return NULL;

  *rows = 0;
  *cols = 0;

  // Fetch clipboard contents
  unsigned long length, retLength, num_rows = 0, num_cols = 0;
  if ( XmClipboardInquireLength(XtDisplay(m_sheet->GetWidget()), XtWindow(m_sheet->GetWidget()), (char *)"STRING",
                &length) != ClipboardSuccess || length == 0 )
    return NULL; // nutin to paste

  long id = 0;
  char *string = new char[length+1];
  if ( XmClipboardRetrieve(XtDisplay(m_sheet->GetWidget()), XtWindow(m_sheet->GetWidget()), (char *)"STRING", string,
               length, &retLength, &id) != ClipboardSuccess || retLength == 0 )
    {
      delete [] string;
      return NULL; // still nutin
    }
  string[retLength] = '\0';

  //use the common count function
  GetClipboardStats(string, retLength, rows, cols);
  int num_cells = *rows * *cols;

  char **decompose = NULL;

  if (num_cells)
  {
     decompose = new char *[num_cells]; // make array of pointers
     memset(decompose, 0, sizeof(char*)*num_cells);

     id = 0;
     const char * str_d1 = SHStrTok ( string, "\t\n"); // unwrap the offending clipboard
                                          // returns "" for an empty
                                          // returns NULL when given string is empty
     while (str_d1 && id<num_cells)
     {
        decompose[id] = SHStrDup(str_d1);
        id++;
        str_d1 = SHStrTok (NULL, "\t\n");
     }
  }
  delete [] string;
  return decompose;
}


/** virtual SelectedPasteBoundaries
 * simply does nothing. This means that the paste area is left to
 * the selected area. In some cases, we may wish to expand this.
 */
void SHPasteHandler::SelectedPasteBoundaries(int /*nrows*/, int /*ncols*/,
                                                int& /*fromRow*/, int& /*fromCol*/,
                                                int& /*toRow*/, int& /*toCol*/)
{
}


/** virtual, EntryPasteBoundaries
 * simply expands the paste area to that required to paste the entire
 * contents of the clipboard. This allows a table paste into a single
 * cell to automatically expand the spreadsheet dimensions. However,
 * not all spreadsheets want this behavior
 */
void SHPasteHandler::EntryPasteBoundaries(int nrows, int ncols,
                                                int& fromRow, int& fromCol,
                                                int& toRow, int& toCol)
{
    // b/c we want the boundaries to be only the rows and cols that get data,
    // we have to switch from nrows/ncols counts to indices.
    if (nrows > 0) nrows--;
    if (ncols > 0) ncols--;

     // map to the top left corner of the spreadsheet
     toRow = fromRow+nrows;
     toCol = fromCol+ncols;
}

/** virtual GetPasteBoundaries
 * encapsulates the logic to determine on a spreadsheet by spreadsheet
 * basis what to do about auto expansion on a paste. This call is used
 * by the PasteFromClipboard and can be used by the CanPasteClipboard
 * to determine where to paste
 * */
Boolean SHPasteHandler::GetPasteBoundaries(int nrows, int ncols,
                                                int& fromRow, int& fromCol,
                                                int& toRow, int& toCol)
{
    Boolean somethingSelected = False;
    if (m_sheet == NULL)
        return somethingSelected;

   // map our clipboard decomposed cells to the spreadsheet's index. Note that we don't
   // yet know that the rows and columns actually exist.
   if ( m_sheet->SelectedCells( fromRow, fromCol, toRow, toCol ) )
   {
      SelectedPasteBoundaries(nrows, ncols, fromRow, fromCol, toRow, toCol);
      somethingSelected = True;
   }
   // since there is no selection, try the EntryCell
   else if (m_sheet->EntryCell(fromRow, fromCol))
   {
     EntryPasteBoundaries(nrows, ncols, fromRow, fromCol, toRow, toCol);
     somethingSelected = True;
   }
   return somethingSelected;
}

/** virtual PasteFromClipboard
 * this function provides improved access to several decision points in the
 * paste from clipboard behavior. Although this function is virtual, there are
 * so many access points available that the concrete spreadsheet is not expected
 * to have to define its own AutoPasteFromClipboard.
 * 1. The function uses the DecomposeClipboard access point to  by determining the shape
 * of the clipboard's contents and decomposes it into a table.
 * 2. Given this shape, it calls the GetPasteBoundaries determines the mapping of
 * the paste boundary onto the spreadsheet. Since some concrete spreadsheets allow auto
 * row addition and some do not, the GetPasteBoundaries access point allows the developer
 * to define the mapping behavior - to grow or not to grow
 * 3a. Loop through each row in the decomposed table. If row doesn't exist, then use the
 * CanAutoAddRow access point to see if the concrete spreadsheet allows adding rows. If
 * allowed, then create the row in the spreadsheet. SetCellText will not work unless the
 * cell exists. If auto row add not allowed, then the paste is finished.
 * 3b. Loop through each column in the decomposed table. If column doesn't exist, then use
 * the CanAutoAddCol access point to see the concrete spreadsheet allows adding rows. If
 * allowed, then create the column in the spreadsheet. SetCellText will not work unless the
 * cell exists. If auto column is not allowed, then this column is finished move to the
 * next row.
 * 3c. Use the CanPasteCell access point to see if the concrete spreadsheet will allow
 * that specific cell to be pasted to, if not, then ignore the cell data and move on to
 * the next cell.
 * 4. Select the cells that were pasted.
 * 5. Release temporary storage.
 */
void SHPasteHandler::PasteFromClipboard( ) // custom app paste
{
  if (m_sheet == NULL)
    return;
  SpreadsheetWidget  widget = (SpreadsheetWidget )m_sheet->GetWidget();
  if (widget == NULL)
    return;

  // boundaries
  int fromRow = -1, fromCol = -1, toRow = -1, toCol = -1;

  // counts
  int nrows = 0, ncols = 0, numcells = 0;
  int max_existing_row = m_sheet->NRows();
  int max_existing_col = m_sheet->NCols();

  // break the clipboard data into rows & columns
  char **cells = DecomposeClipboard( &nrows, &ncols );
  numcells  = ncols * nrows;

  if (!GetPasteBoundaries( nrows, ncols, fromRow, fromCol,
                           toRow, toCol))
  {
    releaseCells(cells, numcells);
    return; // we have to know where to put this sucker.
  }

  if ( cells )
  {
      int groupid = 0/*, opID = 0*/;
#ifndef NO_UNDO
      if ( m_sheet->undoList)
        groupid = m_sheet->undoList->GetUndoGroupID();
#endif
     // If this is a multi-cell operation, generate a unique ID number for it
     // so users StoreCellText routines can know the group each call is part of
     if (widget->M_nextMultiCellID == INT_MAX) widget->M_nextMultiCellID = 1;
     /*opID =*/ widget->M_nextMultiCellID++;

     for ( int irow=0, rr=fromRow;
            irow<nrows  && rr <= max_existing_row; // allow for rr == max_existing_row in case we're allowed to add
            irow++, rr=fromRow+irow ) // do by rows...
     {
        // adjust the rows as necessary
        if (rr > m_sheet->NRows()-1)
        {
           if (m_sheet->CanAutoAddRow(rr, fromCol))
           {
              // create the row so that the spreadsheet SetCellText will
              // call this new row
              m_sheet->InsertRows( m_sheet->NRows()-1, 1, True, groupid, "Paste Row", True ); // jam in the row
           }
           else
           {
              // otherwise we're finished
              break;
           }
        }
        for ( int icol=0, cc=fromCol;
                icol<ncols && cc <= max_existing_col;
                icol++, cc =icol + fromCol) // insert cols,
        {
             // calc index of string to retrieve, formula = row*colwidth+col
             const char *cell_string = cells[(irow * ncols) + icol];
             if ( cell_string == NULL ) cell_string = "";

             // adjust the size of the
             if (cc > m_sheet->NCols()-1)
             {
                if (m_sheet->CanAutoAddCol(rr, cc))
                {
                    // create the column so that the spreadsheet SetCellText will
                    // call this new column
                    m_sheet->InsertCols( m_sheet->NCols()-1, 1, True, groupid, "Paste Column", True ); // jam in the column
                }
                else
                {
                    // no need to continue if we're not allowed
                    break;
                }
             }

             // paste the contents if cell allows the pasting
             if (m_sheet->CanPasteCell(rr, cc))
             {
                 m_sheet->SetCellText(rr, cc, cell_string, groupid, "Paste", True );
             }

             // update our knowledge of the spreadsheet's dimension in case
             // something above changed it.
             max_existing_row = m_sheet->NRows()-1;
             max_existing_col = m_sheet->NCols()-1;

        } // end of col for loop
      } // end of row for loop

       m_sheet->RedrawCells(fromRow, fromCol, toRow, toCol);
       m_sheet->SelectCells(fromRow, fromCol, toRow, toCol);
       releaseCells( cells, numcells );
   } // end of if cells
   return;
}


/** virtual SelectedPasteBoundaries
 * expand if and only if the paste area is less than the clipboard AND
 * the selection goes to the end. you must also be doing a row paste
 * or a column paste
 */
void SHPasteExpandedHandler::SelectedPasteBoundaries(int nrows, int ncols,
                                                int& fromRow, int& fromCol,
                                                int& toRow, int& toCol)
{
    // b/c I need to use the starting to's in deciding if this is a row/column paste,
    // I create a temp value to change and then set the to's to those before returning.
    int tmpToRow = toRow;
    int tmpToCol = toCol;

     if (m_sheet == NULL)
        return;

     // if we are are doing a row paste,
     if (fromCol == 0 && toCol == m_sheet->NCols()-1 && ncols >= m_sheet->NCols())
     {
          // we expand if and only if the selection is smaller than the contents
          // AND we've selected the last row.
          int num_rows_selected = (toRow - fromRow)+1;// convert from indices to count

          if ( num_rows_selected < nrows && toRow == m_sheet->NRows()-1)
          {
            tmpToRow = fromRow+nrows-1;
          }
          // if we are are doing a column paste, then we need to extend the selected columns

          // we expand if and only if the selection is smaller than the contents
          // AND we've selected the last col.
          int num_cols_selected = (toCol - fromCol)+1;// convert from indices to count
          if (num_cols_selected < ncols && toCol == m_sheet->NCols()-1 )
          {
            tmpToCol = fromCol+ncols-1;
          }
     }

     // if we are are doing a column paste, then we need to extend the selected columns
     else if (fromRow == 0 && toRow == m_sheet->NRows()-1 && nrows >= m_sheet->NRows())
     {
          // we expand if and only if the selection is smaller than the contents
          // AND we've selected the last col.
          int num_cols_selected = (toCol - fromCol)+1;// convert from indices to count
          if (num_cols_selected < ncols && toCol == m_sheet->NCols()-1 )
          {
            tmpToCol = fromCol+ncols-1;
          }

          // now adjust the number of rows if necessary

          // we expand if and only if the selection is smaller than the contents
          // AND we've selected the last row.
          int num_rows_selected = (toRow - fromRow)+1;// convert from indices to count
          if ( num_rows_selected < nrows && toRow == m_sheet->NRows()-1)
          {
            tmpToRow = fromRow+nrows-1;
          }
    }

    toRow = tmpToRow;
    toCol = tmpToCol;
}

