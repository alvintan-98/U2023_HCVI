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
// This file contains the spreadsheet widget code which handles mouse-dragging
// operations.  Part of class  _SpreadsheetRec declared in spreadsheetP.hxx.
//
#include <stdio.h>
#include <stdlib.h>
#include <Xm/Xm.h>
#include "spreadsheetP.hxx"

// Length of delay in milliseconds for auto-scrolling
const int AUTO_SCROLL_DELAY = 50;

// Autoscroll acceleration as cursor is moved farther from scroll boundary.
const float JUMP_SCROLL_ACCEL = .1; // (lines per pixel of distance)
const int SMOOTH_SCROLL_ACCEL = 2;  // (pixels per pixel of distance)

// Number of pixels of motion from the initial (grab-focus) button press
// required to begin recognizing a mouse drag for the purpose of making a
// selection, or dragging a boundary
const int SELECT_THRESHOLD = 5;
const int DRAG_THRESHOLD = 1;

// Dimensions of the triangular marker used to point to the target row in
// column or row dragging.
const int DRAG_MARK_BASE = 12;
const int DRAG_MARK_LENGTH = 12;

inline int max(int a, int b) { return a >= b ? a : b; }
inline int min(int a, int b) { return a <= b ? a : b; }

//
// If the mouse was clicked on a cell with row or col heading behavior,
// record for a row or column drag, if mouse movement follows.
//
void _SpreadsheetRec::beginRowOrColDrag(XEvent *event)
{
    // Find out where the pointer was clicked.
    int row, col;
    XButtonEvent *e = (XButtonEvent *)event;
    if (!xyToCell(e->x, e->y, &row, &col))
	return;
    
    // If it's not on a row or column heading, bail out
    unsigned int styleFlags = getStyleFlags(row, col);
    Boolean isRowHeading = (styleFlags & SH_ROW_HEADING_BEHAVIOR) != 0;
    if (!isRowHeading && !(styleFlags & SH_COL_HEADING_BEHAVIOR))
	return;
    
    // Eliminate rows/cols prohibited from dragging
    if (isRowHeading) {
	if (row < m_io->dragMoveMinRow)
	    return;
    } else {
	if (col < m_io->dragMoveMinCol)
	    return;
    }
    
    // prime for row or column drag
    m_dragState = isRowHeading ? ROW_MOVE_CLICK : COL_MOVE_CLICK;
    m_btnDownX = e->x;
    m_btnDownY = e->y;
    m_anchorRow = row;
    m_anchorCol = col;
}

//
// Extend the selection (text or cell) to click location
//
void _SpreadsheetRec::extendStart(XEvent *event)
{
    XButtonEvent *e = (XButtonEvent *)event;

    // Find out where the pointer was clicked.
    int row, col;
    if (!xyToCell(e->x, e->y, &row, &col))
	return;
    if (row == m_entryRow && col == m_entryCol && m_entryPos == GRAPHICS_ENTRY)
	return;
    
    // If the pointer was clicked in the active entry cell, extend the
    // text selection to the pointer, or if there's no selection, select
    // between the cursor and the pointer.
    //
    // How this works: If there's a text selection, set the anchor to the far
    // end of the selection.  If not, set it to the cursor location.  Select
    // between the anchor and the mouse pointer, and begin a drag, since this
    // is unambiguously a selection operation.
    if (row == m_entryRow && col == m_entryCol && m_entryPos >= 0){
    	
	if (m_entrySelStart == -1) {
	    m_anchorPos = m_entryPos;
	} else {
	    int pos = xyToTextPos(e->x, e->y, CURSOR_POS);
	    if (pos <= (m_entrySelStart + m_entrySelEnd) / 2)
		m_anchorPos = m_entrySelEnd;
	    else
		m_anchorPos = m_entrySelStart;
	}
	m_dragState = TEXT_DRAG;
	adjustTextSelection(e->x, e->y);
	return;
    }
    
    // Check if the click was in a row or column heading.  If so, extend the
    // row or column selection or just select the column of the click
    unsigned int styleFlags = getStyleFlags(row, col);
    if (styleFlags & SH_ROW_HEADING_BEHAVIOR) {
	if (m_selTop != -1 && m_selRight == INT_MAX) {
	    if (row <= (m_selTop + m_selBottom) / 2)
		m_anchorRow = m_selBottom;
	    else
		m_anchorRow = m_selTop;
	} else
	    m_anchorRow = row;
	m_dragState = ROW_SEL_DRAG;
	adjustHeadingSelection(e->x, e->y);
	return;
    }
    if (styleFlags & SH_COL_HEADING_BEHAVIOR) {
	if (m_selTop != -1 && m_selBottom == INT_MAX) {
	    if (col <= (m_selLeft + m_selRight) / 2)
		m_anchorCol = m_selRight;
	    else
		m_anchorCol = m_selLeft;
	} else
	    m_anchorCol = col;
	m_dragState = COL_SEL_DRAG;
	adjustHeadingSelection(e->x, e->y);
	return;
    }
    
    // The click was not in the active entry cell or in a row or column
    // heading.  Extend the cell selection or if there's no existing cell
    // selection, select between the entry cell and the cell being pointed to.
    if (m_selTop == -1) {
	if (m_entryRow == -1)
	    changeEntryCell(row, col, False, NULL, NULL);
	m_anchorRow = m_entryRow;
	m_anchorCol = m_entryCol;
    } else {
	if (row <= (m_selTop + m_selBottom) / 2)
	    m_anchorRow = m_selBottom;
	else
	    m_anchorRow = m_selTop;
	if (col <= (m_selLeft + m_selRight) / 2)
	    m_anchorCol = m_selRight;
	else
	    m_anchorCol = m_selLeft;
    }
    m_dragState = CELL_DRAG;
    adjustCellSelection(e->x, e->y);
}

//
// Process an XMotionEvent event. If m_dragState indicates that dragging has
// not been initiated, test the distance between the event's mouse location and
// m_btnDownX/Y against the appropriate drag start distance threshold and begin
// a drag operation if the mouse has been dragged far enough.  If dragging has
// begun, dispatch to the appropriate drag operation.
//
void _SpreadsheetRec::dragAdjust(XEvent *event)
{
    // Make sure the proper initialization was done on mouse down
    if (m_dragState == NOT_CLICKED || m_dragState == DRAG_CANCELED)
    	return;
    	
    // If the selection hasn't begun, decide whether the mouse has moved
    // far enough from the initial mouse down to be considered a drag. If
    // so, begin the drag.  UpdateCursorWindows is called when initiating
    // several types of drags, as a safer substitute for a pointer grab. 
    // For boundary drags, updateCursorWindows maintains the boundary
    // cursor, for cell and row/col drags, it gets rid of the boundary
    // drag area windows which interfere with motion events (which don't
    // get generated when the motion is across a window border).
    XMotionEvent *e = (XMotionEvent *)event;
    int ds = m_dragState;
    if (ds == H_BOUNDARY_CLICK || ds == V_BOUNDARY_CLICK) {
    	if (abs(e->x - m_btnDownX) > DRAG_THRESHOLD ||
    	    	abs(e->y - m_btnDownY) > DRAG_THRESHOLD) {
	    if (ds == H_BOUNDARY_CLICK) {
		m_dragState = H_BOUNDARY_DRAG;
		m_dragOrigBoundaries = new int [m_io->nCols];
		memcpy(m_dragOrigBoundaries, m_colBoundaries,
			sizeof(int) * m_io->nCols);
	    } else {
		m_dragState = V_BOUNDARY_DRAG;
	    	m_dragOrigBoundaries = new int [m_io->nRows];
		memcpy(m_dragOrigBoundaries, m_rowBoundaries,
			sizeof(int) * m_io->nRows);
	    }
	    updateCursorWindows();
	} else
    	    return;
    }
    if (ds == TEXT_CLICK || ds == CELL_CLICK || ds == ROW_SEL_CLICK || ds == 
	    COL_SEL_CLICK || ds == ROW_MOVE_CLICK || ds == COL_MOVE_CLICK) {
    	if (abs(e->x - m_btnDownX) > SELECT_THRESHOLD ||
    	    	abs(e->y - m_btnDownY) > SELECT_THRESHOLD) {
	    if (ds == TEXT_CLICK)
		m_dragState = TEXT_DRAG;
	    else if (ds == CELL_CLICK)
		m_dragState = CELL_DRAG;
	    else if (ds == ROW_SEL_CLICK)
		m_dragState = ROW_SEL_DRAG;
	    else if (ds == COL_SEL_CLICK)
		m_dragState = COL_SEL_DRAG;
	    else if (ds == ROW_MOVE_CLICK)
		m_dragState = ROW_MOVE_DRAG;
	    else if (ds == COL_MOVE_CLICK)
		m_dragState = COL_MOVE_DRAG;
	    if (ds != TEXT_CLICK)
		updateCursorWindows();
    	} else
    	    return;
    }
    
    // Record the new position for the autoscrolling timer routine, and
    // engage or disengage the timer if the mouse is in/out of the window.
    // (don't continue with the drag if autoscrolling is in progress, the
    // autoscroll timer proc takes over in that case.
    if (checkAutoScroll(e->x, e->y))
	return;
    
    // Drag whatever's being dragged (row/col boundaries, the text selection
    // or the cell selection.
    if (m_dragState == H_BOUNDARY_DRAG ||
	    m_dragState == V_BOUNDARY_DRAG)
	dragBoundary(e->x, e->y);
    else if (m_dragState == TEXT_DRAG)
    	adjustTextSelection(e->x, e->y);
    else if (m_dragState == ROW_SEL_DRAG ||
	    m_dragState == COL_SEL_DRAG)
	adjustHeadingSelection(e->x, e->y);
    else if (m_dragState == ROW_MOVE_DRAG)
	dragRows(e->y);
    else if (m_dragState == COL_MOVE_DRAG)
	dragCols(e->x);
    else
	adjustCellSelection(e->x, e->y);
}    

//
// Adjust the cell selection as the mouse is dragged to position: (x, y).
//
void _SpreadsheetRec::adjustCellSelection(int x, int y)
{
    // Find the cell pointed to by x,y.
    int row, col;
    if (!xyToCell(x, y, &row, &col))
	return;
    
    // If the cell is marked SH_NO_SELECT, check if the selection would extend
    // on to a fully select-protected row or column, and contract it if it
    // would.  This allows the selection being dragged to grow to the maximum
    // size the user's mouse drag would imply, without impinging on heading
    // rows or columns (as opposed to simply not allowing the selection, which
    // leave selection of intermediate cells dependent on the resolution of
    // mouse movement events).
    int minRow = min(row, m_anchorRow);
    int minCol = min(col, m_anchorCol);
    int maxRow = max(row, m_anchorRow);
    int maxCol = max(col, m_anchorCol);
    SHStyleData style;
    getStyle(row, col, &style);
    if (style.flags & SH_NO_SELECT)
	constrainSelRect(minRow, minCol, maxRow, maxCol);

    // Make the selection    
    selectCells(minRow, minCol, maxRow, maxCol);
}

//
// Adjust a full column or full row selection (user dragging over headings)
// as the mouse is dragged to position: (x, y).
//
void _SpreadsheetRec::adjustHeadingSelection(int x, int y)
{
    // Find the cell pointed to by x,y
    int row, col;
    int decorWid = primitive.highlight_thickness + primitive.shadow_thickness;
    if (!xyToCell(max(decorWid + 1, min(core.width - decorWid - 1, x)),
	    max(decorWid+1, min(core.height - decorWid - 1, y)), &row, &col))
	return;

    // Select the Rows or columns between the anchor cell and the one
    // pointed to by x and y
    if (m_dragState == ROW_SEL_DRAG)
	selectRows(min(row, m_anchorRow), max(row, m_anchorRow));
    else if (m_dragState == COL_SEL_DRAG)
	selectCols(min(col, m_anchorCol), max(col, m_anchorCol));
}

//
// Adjust the text selection in the cell currently being used for text entry
// as the mouse is dragged to position: (x, y).
//
void _SpreadsheetRec::adjustTextSelection(int x, int y)
{
    if (m_entryRow == -1)
	return;
    int pos = xyToTextPos(x, y, CURSOR_POS);
    selectText(min(m_anchorPos, pos), max(m_anchorPos, pos));
}

//
// Process a row or column boundary drag.
//
void _SpreadsheetRec::dragBoundary(int mouseX, int mouseY)
{
    int *boundaries, nBoundaries, pos, anchor, minSize;
    if (m_dragState == H_BOUNDARY_DRAG) {
	memcpy(m_colBoundaries, m_dragOrigBoundaries, sizeof(int)*m_io->nCols);
	boundaries = m_colBoundaries;
	nBoundaries = m_io->nCols;
	pos = mouseX + 
		(m_anchorCol < m_io->scrollCol() ? 0 : m_hScrollOffset);
	anchor = m_anchorCol;
	minSize = MIN_COL_WIDTH;
    }
    if (m_dragState == V_BOUNDARY_DRAG) {
	memcpy(m_rowBoundaries, m_dragOrigBoundaries, sizeof(int)*m_io->nRows);
	boundaries = m_rowBoundaries;
	nBoundaries = m_io->nRows;
	pos = mouseY +
		(m_anchorRow < m_io->scrollRow() ? 0 : m_vScrollOffset);
	anchor = m_anchorRow;
	minSize = MIN_ROW_HEIGHT;
    }
    pos = max(pos, primitive.highlight_thickness + primitive.shadow_thickness);
    int b = 0;
    for ( ; b < anchor; b++) {
	if (boundaries[b] >= pos)
	    boundaries[b] = pos; 
	else if (boundaries[b] + minSize >= pos)
	    pos = boundaries[b] + minSize;
    }
    int delta = pos - boundaries[anchor];
    for ( ; b < nBoundaries; b++)
	boundaries[b] += delta;
    drawCells();
    if (m_dragState == H_BOUNDARY_DRAG)
	{
        updateHScrollBarParams();
        m_io->HScrolledEvent();// 117259 2007-11-09 MEM
    }
    else
	{
        updateVScrollBarParams();
        m_io->VScrolledEvent();// 117259 2007-11-09 MEM
    }
}    

//
// Process a row move drag.  mouseY is the window location being dragged to. 
// Setting afterScroll true will cause the drag target marker to be redrawn
// regardless of whether the target row/col has changed (because the marker is
// drawn on top of the cell display, and scrolling can erase it)
//
void _SpreadsheetRec::dragRows(int mouseY, Boolean afterScroll)
{
    if (m_dragState != ROW_MOVE_DRAG)
	return;
    
    // If the drag is just starting and the row where the button was pressed
    // is not selected yet, select it. If the selection extends back into
    // prohibited rows, trim it.
    if (m_dragMoveTargetRow == -1) {
	completeCellEntry();
	if (m_anchorRow < m_selTop || m_anchorRow > m_selBottom ||
		m_selRight != INT_MAX)
	    selectRows(m_anchorRow, m_anchorRow);
	else if (m_selTop < m_io->dragMoveMinRow)
	    selectRows(m_io->dragMoveMinRow, m_selBottom);
    }
	
    // Locate nearest visible row boundary
    int decorWid = primitive.highlight_thickness + primitive.shadow_thickness;
    int minRow = max(m_io->dragMoveMinRow - 1,
	    max(0, clipMinVis(ROW, SCROLLING, 0, 0) - 1));
    int maxRow = clipMaxVis(ROW, SCROLLING, INT_MAX, INT_MAX);
    int closestRow = -1;
    int closestDist = INT_MAX;
    for (int row = minRow; row <= maxRow; row++) {
	int rowBoundary = m_rowBoundaries[row] - m_vScrollOffset;
	// Don't select invisible boundaries
	if (rowBoundary < m_rowBoundaries[m_io->scrollRow()-1] ||
		rowBoundary >= core.height - decorWid)
	    continue;
	// Keep away from bottom and top until scrolling is maxxed
	if (rowBoundary >= core.height - decorWid - 8 &&
		maxRow != m_io->nRows-1 || m_vScrollOffset != 0 &&
		rowBoundary <= m_rowBoundaries[m_io->scrollRow()-1] + 8)
	    continue;
	int dist = abs(mouseY - rowBoundary);
	if (dist < closestDist) {
	    closestRow = row;
	    closestDist = dist;
	}
    }
    if  (closestRow == -1 || closestRow >= m_selTop &&
	    closestRow <= m_selBottom)
	closestRow = m_selTop - 1;

    // The target row has changed
    int oldRow = m_dragMoveTargetRow;
    if (closestRow != m_dragMoveTargetRow) {

	// Record the new target row.  When the cells of this row are drawn,
	// their bottom grid line will be dashed
	m_dragMoveTargetRow = closestRow;

	// Redraw cells over old target row to erase dashed grid line
	if (oldRow != -1)
	    drawCells(oldRow, 0, oldRow, INT_MAX);

	// Redraw cells of new row to draw dashed grid line
	drawCells(m_dragMoveTargetRow, 0, m_dragMoveTargetRow, INT_MAX);

	// Erase old drag marker by redrawing cells where it was drawn
	if (oldRow != -1) {
	    int x = decorWid;
	    int y = m_rowBoundaries[oldRow] - m_vScrollOffset;
	    drawCells(0, 0, INT_MAX, INT_MAX, x, y - DRAG_MARK_BASE/2,
		    DRAG_MARK_LENGTH, DRAG_MARK_BASE);
	}
    }
    
    // If autoscrolling has occured, the part of the marker which crosses the
    // scroll boundary is not necessarily erased above.  Here we redraw any
    // of the non-scrolling cells which might still have leftovers (ack).
    if (afterScroll) {
	int scrollBoundary = m_rowBoundaries[m_io->scrollRow()-1];
	drawCells(0, 0, m_io->scrollRow()-1, m_io->scrollCol()-1,
		decorWid, scrollBoundary - DRAG_MARK_BASE/2,
		DRAG_MARK_LENGTH, DRAG_MARK_BASE/2);
    }

    // Draw drag target marker triangle
    if (oldRow != m_dragMoveTargetRow || afterScroll) {
	int x = decorWid;
	int y = m_rowBoundaries[closestRow] - m_vScrollOffset;
	if (y < m_rowBoundaries[m_io->scrollRow()-1])
	    return;
	int top = y - DRAG_MARK_BASE/2;
	int right = x + DRAG_MARK_LENGTH;
	int bottom = y + DRAG_MARK_BASE/2;
	XPoint points[3];
	points[0].x = x + 1; points[0].y = top;
	points[1].x = right; points[1].y = y;
	points[2].x = x + 1; points[2].y = bottom;
	Display *display = XtDisplay(this);
	clip(display, m_gc, x, max(decorWid, top), right,
		min(core.height - decorWid, bottom));
	XSetForeground(display, m_gc, BlackPixelOfScreen(
		DefaultScreenOfDisplay(XtDisplay(this))));
	XFillPolygon(display, XtWindow(this), m_gc, points, 3,
		Convex, CoordModeOrigin);
	XSetForeground(display, m_gc, WhitePixelOfScreen(
		DefaultScreenOfDisplay(XtDisplay(this))));
	XDrawLine(display, XtWindow(this), m_gc, x, top, x, bottom);
	XDrawLine(display, XtWindow(this), m_gc, x+1, top, right, y);
    }
}
	
//
// Process a column move drag.  mouseX and mouseY are the window location being
// dragged to.  Setting afterScroll true will cause some additional redrawing
// to ensure that the drag marker is properly erased and redrawn despite
// changed positions.
//
void _SpreadsheetRec::dragCols(int mouseX, Boolean afterScroll)
{
    if (m_dragState != COL_MOVE_DRAG)
	return;
    
    // If the drag is just starting and there are no columns selected yet,
    // select column of the original button-down.   If the selection extends
    // back into prohibited columns, trim it.
    if (m_dragMoveTargetCol == -1) {
	if (m_anchorCol < m_selLeft || m_anchorCol > m_selRight ||
		m_selBottom != INT_MAX)
	    selectCols(m_anchorCol, m_anchorCol);
	else if (m_selLeft < m_io->dragMoveMinCol)
	    selectCols(m_io->dragMoveMinCol, m_selRight);
    }
    
    // Locate nearest visible column boundary not in selection
    int decorWid = primitive.highlight_thickness + primitive.shadow_thickness;
    int minCol = max(m_io->dragMoveMinCol - 1,
	    max(0, clipMinVis(COL, SCROLLING, 0, 0) - 1));
    int maxCol = clipMaxVis(COL, SCROLLING, INT_MAX, INT_MAX);
    int closestCol = -1;
    int closestDist = INT_MAX;
    for (int col = minCol; col <= maxCol; col++) {
	int colBoundary = m_colBoundaries[col] - m_hScrollOffset;
	// Don't select invisible boundaries
	if (colBoundary < m_colBoundaries[m_io->scrollCol()-1] ||
		colBoundary >= core.width - decorWid)
	    continue;
	// Keep away from left and right until scrolling is maxxed
	if (colBoundary >= core.width - decorWid - 8 &&
		maxCol != m_io->nCols-1 || m_hScrollOffset != 0 &&
		colBoundary <= m_colBoundaries[m_io->scrollCol()-1] + 8)
	    continue;
	int dist = abs(mouseX - colBoundary);
	if (dist < closestDist) {
	    closestCol = col;
	    closestDist = dist;
	}
    }
    if (closestCol == -1 ||
	    closestCol >= m_selLeft && closestCol <= m_selRight)
	closestCol = m_selLeft - 1;

    // The target col has changed
    int oldCol = m_dragMoveTargetCol;
    if (closestCol != m_dragMoveTargetCol) {
	// Record the new target column.  When the cells of this column are
	// drawn, their right grid line will be dashed
    	m_dragMoveTargetCol = closestCol;

	// Redraw cells over old target column to erase dashed grid line
	if (oldCol != -1)
	    drawCells(0, oldCol, INT_MAX, oldCol);

	// Redraw cells of new column to draw dashed grid line
	drawCells(0, m_dragMoveTargetCol, INT_MAX, m_dragMoveTargetCol);

	// Erase old drag marker by redrawing cells where it was drawn
	if (oldCol != -1) {
	    int y = decorWid;
	    int x = m_colBoundaries[oldCol] - m_hScrollOffset;
	    drawCells(0, 0, INT_MAX, INT_MAX, x - DRAG_MARK_BASE/2, y,
		    DRAG_MARK_BASE, DRAG_MARK_LENGTH);
	}
    }
    
    // If autoscrolling has occured, the part of the marker which crosses the
    // scroll boundary is not necessarily erased above.  Here we redraw any
    // of the non-scrolling cells which might still have leftovers (ack).
    if (afterScroll) {
	int scrollBoundary = m_colBoundaries[m_io->scrollCol()-1];
	drawCells(0, 0, m_io->scrollRow()-1, m_io->scrollCol()-1,
		scrollBoundary - DRAG_MARK_BASE/2, decorWid,
		DRAG_MARK_BASE/2, DRAG_MARK_LENGTH);
    }

    // Draw drag target marker triangle
    if (oldCol != m_dragMoveTargetCol || afterScroll) {
	int y = decorWid;
	int x = m_colBoundaries[closestCol] - m_hScrollOffset;
	if (x < m_colBoundaries[m_io->scrollCol()-1])
	    return;
	int left = x - DRAG_MARK_BASE/2;
	int bottom = y + DRAG_MARK_LENGTH;
	int right = x + DRAG_MARK_BASE/2;
	XPoint points[3];
	points[0].x = left; points[0].y = y + 1;
	points[1].x = x; points[1].y = bottom;
	points[2].x = right; points[2].y = y + 1;
	Display *display = XtDisplay(this);
	clip(display, m_gc, max(decorWid, left), y,
		min(core.width - decorWid, right), bottom);
	XSetForeground(display, m_gc, BlackPixelOfScreen(
		DefaultScreenOfDisplay(XtDisplay(this))));
	XFillPolygon(display, XtWindow(this), m_gc, points, 3,
		Convex, CoordModeOrigin);
	XSetForeground(display, m_gc, WhitePixelOfScreen(
		DefaultScreenOfDisplay(XtDisplay(this))));
	XDrawLine(display, XtWindow(this), m_gc, left, y, right, y);
	XDrawLine(display, XtWindow(this), m_gc, left, y+1, x, bottom);
    }
}


//
// If this is the end of a row/column drag operation, complete the operation
// moving the requested rows to their requested destination.
//
// There is excessive redrawing going on, here, but do we care?
//
void _SpreadsheetRec::endDragMove()
{
    Boolean isRowDrag = m_dragState == ROW_MOVE_DRAG;
    if (!isRowDrag && m_dragState != COL_MOVE_DRAG)
	return;
    if (isRowDrag) {
	if (m_selTop == -1)  // selection disappeared
	    goto dragMoveCleanup;
	int targetRow = m_dragMoveTargetRow + 1; // AFTER the marked row
	if (m_selTop == targetRow)
	    goto dragMoveCleanup;
    	m_dragMoveTargetRow = -1;
	m_dragState = NOT_CLICKED;
    	moveRows(m_selTop, m_selBottom, targetRow, True, 0, "Row Drag");
    } else {
	if (m_selTop == -1)
	    goto dragMoveCleanup;
	int targetCol = m_dragMoveTargetCol + 1; // AFTER the marked col;
	if (m_selLeft == targetCol)
	    goto dragMoveCleanup;
    	m_dragMoveTargetCol = -1;
	m_dragState = NOT_CLICKED;
	moveCols(m_selLeft, m_selRight, targetCol, True, 0, "Column Drag");
    }
    return;
    
dragMoveCleanup: // operation aborted, clean up drag controls
    updateCursorWindows();
    drawCells();
}

//
// Move a group of rows to another position in the spreadsheet, relocating
// data (if the interface class's ProcessRowDrag routine says it's ok), and
// moving the boundaries, the entry cell, and the selection, to make the
// movement look real to the user.
//
#ifndef NO_UNDO
void _SpreadsheetRec::moveRows(int fromRow, int thruRow, int targetRow,
	Boolean selectMovedRows, int undoType, const char *undoLabel,
	Boolean suppressRedraw)
#else
void _SpreadsheetRec::moveRows(int fromRow, int thruRow, int targetRow,
	Boolean selectMovedRows, int, const char *,
	Boolean suppressRedraw)
#endif
{
    // 105401 01-16-2006 MEM b/c we're moving to the apps's coords
    // 106698 03-03-2006 MEM b/c we need to know if the custom drag succeeded or not
    // so now the moveRowData will be called by default if ProcessRowDrag returns
    // SH_DRAG_TYPICAL
    shDragResult dragOk = m_io->ProcessRowDrag(fromRow-1, thruRow-1, targetRow-1);
    if ( dragOk == SH_DRAG_TYPICAL) 
	moveRowData(fromRow, thruRow, targetRow);
            
    // 106698 03-03-2006 MEM only change the selection if it didn't failed.
    // this way a custom ProcessRowDrag can call unselect if appropriate
    // and not have it select where the rows would have been
    if (dragOk != SH_DRAG_CUSTOM_FAIL)
    {
        // Select the moved rows
        int destRow = fromRow > targetRow ? targetRow :
            targetRow - (thruRow - fromRow) - 1;
        
        if (selectMovedRows)
        	selectRows(destRow, destRow + thruRow - fromRow, True);
        
        // Relocate the entry cell with the containing row, even if it's live
        // and the user is entering text
        int newEntryToRow = m_entryRow;
        if (m_entryRow >= fromRow && m_entryRow <= thruRow)
    	newEntryToRow += destRow - fromRow;
        else if (m_entryRow >= targetRow && m_entryRow < fromRow)
    	newEntryToRow += thruRow - fromRow + 1;
        else if (m_entryRow > thruRow && m_entryRow < targetRow)
    	newEntryToRow -= thruRow - fromRow + 1;
        m_entryRow = newEntryToRow;
        
        // Make the row heights track the moving data
        int *newRowBoundaries = new int [m_io->nRows];
        int y = 0;
        int nMoved = thruRow - fromRow + 1;
        int row;
        for (row = 0; row < m_io->nRows; row++) {
    	int srcRow;
    	if (row < min(fromRow, destRow) ||
    		row >= max(thruRow+1, destRow + nMoved))
    	    srcRow = row;
    	else if (row >= destRow && row < destRow + nMoved)
    	    srcRow = row - destRow + fromRow;
    	else if (fromRow < destRow)
    	    srcRow = row + nMoved;
    	else
    	    srcRow = row - nMoved;
    	y += m_rowBoundaries[srcRow] - (srcRow == 0 ? 0 :
    		m_rowBoundaries[srcRow-1]);
    	newRowBoundaries[row] = y;
        }
        delete [] m_rowBoundaries;
        m_rowBoundaries = newRowBoundaries;
        
#ifndef NO_UNDO
        // Record the operation for undo
        if (m_io->undoList != NULL && undoType != -1 && m_io->undoRowDragOk != False) {
    	unsigned short cksum = 0;
    	for (row = destRow; row < destRow + nMoved; row++) {
    	    for (int col = 0; col < m_io->nCols; col++) {
    		char *string = getCellText(row, col, True, True);
    		cksum = UndoOperation::ChecksumString(string, cksum);
    		delete [] string;
    	    }
    	}
    	m_io->undoList->AddOp(new rowMoveUndoOp(this, destRow, destRow+nMoved-1,
    		fromRow + (fromRow > targetRow ? nMoved : 0), cksum, undoType,
    		undoLabel));
        }
#endif
    }    
    // Reset and redraw everything
    updateCursorWindows();
    if (!suppressRedraw)
    	drawCells();
}

//
// Move a group of columns to another position in the spreadsheet, relocating
// data (if the interface class's ProcessRowDrag routine says it's ok), and
// moving the boundaries, the entry cell, and the selection, to make the
// movement look real to the user.
//
#ifndef NO_UNDO
void _SpreadsheetRec::moveCols(int fromCol, int thruCol, int targetCol,
	Boolean selectMovedCols, int undoType, const char *undoLabel,
	Boolean suppressRedraw)
#else
void _SpreadsheetRec::moveCols(int fromCol, int thruCol, int targetCol,
	Boolean selectMovedCols, int, const char *,
	Boolean suppressRedraw)
#endif
{
    // 105401 01-16-2006 MEM b/c we're moving to the apps's coords
    // 106698 03-03-2006 MEM b/c we need to know if the custom drag succeeded or not
    // so now the moveRowData will be called by default if ProcessColDrag returns
    // SH_DRAG_TYPICAL
    shDragResult dragOk = m_io->ProcessColDrag(fromCol-1, thruCol-1, targetCol-1);
    if ( dragOk == SH_DRAG_TYPICAL) 
	moveColData(fromCol, thruCol, targetCol);

    // 106698 03-03-2006 MEM only change the selection if it didn't failed.
    // this way a custom ProcessColDrag can call unselect if appropriate
    // and not have it select where the rows would have been
    if ( dragOk != SH_DRAG_CUSTOM_FAIL)
    {
        // Select the moved columns
        int destCol = fromCol > targetCol ? targetCol :
    	    targetCol - (thruCol - fromCol) - 1;
        if (selectMovedCols)
        	selectCols(destCol, destCol + thruCol - fromCol, True);
        
        // Relocate the entry cell with the containing column, even if it's live
        // and the user is entering text
        int newEntryToCol = m_entryCol;
        if (m_entryCol >= fromCol && m_entryCol <= thruCol)
    	newEntryToCol += destCol - fromCol;
        else if (m_entryCol >= targetCol && m_entryCol < fromCol)
    	newEntryToCol += thruCol - fromCol + 1;
        else if (m_entryCol > thruCol && m_entryCol < targetCol)
    	newEntryToCol -= thruCol - fromCol + 1;
        m_entryCol = newEntryToCol;
    
        // Make the column widths track the moving data
        int *newColBoundaries = new int [m_io->nCols];
        int x = 0;
        int nMoved = thruCol - fromCol + 1;
        int col;
        for (col = 0; col < m_io->nCols; col++) {
    	int srcCol;
    	if (col < min(fromCol, destCol) ||
    		col >= max(thruCol+1, destCol + nMoved))
    	    srcCol = col;
    	else if (col >= destCol && col < destCol + nMoved)
    	    srcCol = col - destCol + fromCol;
    	else if (fromCol < destCol)
    	    srcCol = col + nMoved;
    	else
    	    srcCol = col - nMoved;
    	x += m_colBoundaries[srcCol] - (srcCol == 0 ? 0 :
    		m_colBoundaries[srcCol-1]);
    	newColBoundaries[col] = x;
        }
        delete [] m_colBoundaries;
        m_colBoundaries = newColBoundaries;
    
#ifndef NO_UNDO
        // Record the operation for undo
        if (m_io->undoList != NULL && undoType != -1 && m_io->undoColDragOk != False) {
    	unsigned short cksum = 0;
    	for (col = destCol; col < destCol + nMoved; col++) {
    	    for (int row = 0; row < m_io->nRows; row++) {
    		char *string = getCellText(row, col, True, True);
    		cksum = UndoOperation::ChecksumString(string, cksum);
    		delete [] string;
    	    }
    	}
    	m_io->undoList->AddOp(new colMoveUndoOp(this, destCol, destCol+nMoved-1,
    		fromCol + (fromCol > targetCol ? nMoved : 0), cksum, undoType,
    		undoLabel));
        }
#endif
    }
    // Reset and redraw everything
    updateCursorWindows();
    if (!suppressRedraw)
    	drawCells();
}

//
// Finish a (left mouse) click or drag operation
//
void _SpreadsheetRec::dragEnd(XEvent *event)
{
    XButtonEvent *e = (XButtonEvent *)event;
    if ((m_dragState == TEXT_CLICK || m_dragState == CELL_CLICK) &&
	    m_lastBtnDown <= e->time + XtGetMultiClickTime(XtDisplay(this)))
    	m_multiClickState++;
    if (m_dragOrigBoundaries != NULL) {
	delete [] m_dragOrigBoundaries;
	m_dragOrigBoundaries = NULL;
    }
    if (m_autoScrollProcID != 0)
    	XtRemoveTimeOut(m_autoScrollProcID);
    m_autoScrollProcID = 0;
    m_dragState = NOT_CLICKED;
    updateCursorWindows();
}

//
// Cancel any drag operation that might be in progress.  Should be included
// in nearly every key event to cleanly end any dragging before edits are made
// which might change the insert position or the content of the buffer during
// a drag operation)
//
void _SpreadsheetRec::cancelDrag()
{
    if (m_io == NULL)
	return;
    if (m_autoScrollProcID != 0)
    	XtRemoveTimeOut(m_autoScrollProcID);
    if (m_dragState == H_BOUNDARY_DRAG) {
    	delete [] m_colBoundaries;
	m_colBoundaries = m_dragOrigBoundaries;
	m_dragOrigBoundaries = NULL;
	updateCursorWindows();
	drawCells();
    } else if (m_dragState == V_BOUNDARY_DRAG) {
    	delete [] m_rowBoundaries;
	m_rowBoundaries = m_dragOrigBoundaries;
	m_dragOrigBoundaries = NULL;
	updateCursorWindows();
	drawCells();
    } else if (m_dragState == ROW_MOVE_DRAG) {
	m_dragMoveTargetRow = -1;
	updateCursorWindows();
	drawCells();
    } else if (m_dragState == COL_MOVE_DRAG) {
	m_dragMoveTargetCol = -1;
	updateCursorWindows();
	drawCells();
    } else if (m_dragState == CELL_DRAG || m_dragState == ROW_SEL_DRAG ||
	    m_dragState == COL_SEL_DRAG|| m_dragState == TEXT_DRAG)
	updateCursorWindows();
    if (m_dragState != NOT_CLICKED)
    	m_dragState = DRAG_CANCELED;
}

//
// If a drag is in progress and the pointer is out of the cell to which the
// text selection is constrained, or out of the scrolling region for boundary
// drags or cell selections, pass the position on to the autoscroll timer
// routine, and make sure the timer is on when it's needed and off when it's
// not.  Returns True if autoscrolling is in progress.  The autoscrolling
// timer routine will handle drag extension as well as scrolling.
//
int _SpreadsheetRec::checkAutoScroll(int x, int y)
{
    // Make sure a drag is in progress
    if (m_dragState != H_BOUNDARY_DRAG && m_dragState != V_BOUNDARY_DRAG &&
    	    m_dragState != TEXT_DRAG && m_dragState != CELL_DRAG &&
	    m_dragState != ROW_SEL_DRAG && m_dragState != COL_SEL_DRAG &&
	    m_dragState != ROW_MOVE_DRAG && m_dragState != COL_MOVE_DRAG)
    	return False;
    
    // Is the pointer in or out of whatever boundary
    int inBounds;
    int decorWid = primitive.highlight_thickness + primitive.shadow_thickness;
    if (m_dragState == H_BOUNDARY_DRAG) {
	inBounds = x < core.width - decorWid &&
		x > (m_anchorCol < m_io->scrollCol() ? decorWid : 
		m_colBoundaries[m_io->scrollCol()-1]);
    } else if (m_dragState == V_BOUNDARY_DRAG) {
	inBounds = y < core.height - decorWid &&
	    	y > (m_anchorRow < m_io->scrollRow() ? decorWid : 
		m_rowBoundaries[m_io->scrollRow()-1]);
    } else if (m_dragState == CELL_DRAG) {
	inBounds = x < core.width - decorWid &&
		x > (m_anchorCol < m_io->scrollCol() ? decorWid : 
		m_colBoundaries[m_io->scrollCol()-1]) &&
		y < core.height - decorWid &&
	    	y > (m_anchorRow < m_io->scrollRow() ? decorWid : 
		m_rowBoundaries[m_io->scrollRow()-1]);
    } else if (m_dragState == COL_SEL_DRAG || m_dragState == COL_MOVE_DRAG) {
	inBounds = x < core.width - decorWid &&
		x > (m_anchorCol < m_io->scrollCol() ? decorWid : 
		m_colBoundaries[m_io->scrollCol()-1]);
    } else if (m_dragState == ROW_SEL_DRAG || m_dragState == ROW_MOVE_DRAG) {
	inBounds = y < core.height - decorWid &&
	    	y > (m_anchorRow < m_io->scrollRow() ? decorWid : 
		m_rowBoundaries[m_io->scrollRow()-1]);
    } else if (m_dragState == TEXT_DRAG) {
	int left, top, right, bottom, topClip, leftClip, rightClip, bottomClip;
	if (getCellTextData(m_entryRow, m_entryCol, NULL, NULL, NULL, NULL,
		&left, &top, &right, &bottom,
		&leftClip, &topClip, &rightClip, &bottomClip))
	    inBounds = x < min(right, rightClip) && x > max(left, leftClip);
	else
	    return False;
    }
    
    // If it's in the window, cancel the timer procedure
    if (inBounds) {
    	if (m_autoScrollProcID != 0)
    	    XtRemoveTimeOut(m_autoScrollProcID);;
    	m_autoScrollProcID = 0;
    	return False;
    }

    // If the timer is not already started, start it
    if (m_autoScrollProcID == 0) {
    	m_autoScrollProcID = XtAppAddTimeOut(
    	    	XtWidgetToApplicationContext((Widget)this),
    		0, autoScrollTimerProc, this);
    }
    
    // Pass on the newest mouse location to the autoscroll routine
    m_mouseX = x;
    m_mouseY = y;
    return True;
}

//
// Xt timer procedure for autoscrolling.  Active when the user is dragging
// with the mouse.
//
void _SpreadsheetRec::autoScrollTimerProc(XtPointer clientData, XtIntervalId*)
{
    // Compute offset(s) for horizontal (hScroll), vertical (vScroll), and
    // text (textScroll) scrolling
    SpreadsheetWidget w = (SpreadsheetWidget)clientData;
    int mouseX = w->m_mouseX, mouseY = w->m_mouseY;
    int hScroll = 0, vScroll = 0, textScroll = 0;
    int decorWid = w->primitive.highlight_thickness +
	    w->primitive.shadow_thickness;
    int hScrollBoundary = w->m_anchorCol < w->m_io->scrollCol() ?
	    decorWid : w->m_colBoundaries[w->m_io->scrollCol()-1];
    int vScrollBoundary = w->m_anchorRow < w->m_io->scrollRow() ?
	    decorWid : w->m_rowBoundaries[w->m_io->scrollRow()-1];
    int right = w->core.width - decorWid;
    int bottom = w->core.height - decorWid;
    int ds = w->m_dragState;
    if (ds == H_BOUNDARY_DRAG || ds == CELL_DRAG || ds == COL_SEL_DRAG ||
	    ds == COL_MOVE_DRAG) {
	if (mouseX >= right)
	    hScroll = (mouseX - right) * SMOOTH_SCROLL_ACCEL;
	if (mouseX <= hScrollBoundary)
	    hScroll = (mouseX - hScrollBoundary) * SMOOTH_SCROLL_ACCEL;
    }
    if (ds == V_BOUNDARY_DRAG || ds == CELL_DRAG || ds == ROW_SEL_DRAG ||
	    ds == ROW_MOVE_DRAG) {
	if (w->m_jumpScroll && ds != V_BOUNDARY_DRAG) {
	    int topRow = w->clipMinVis(ROW, SCROLLING, 0, 0);
	    int offset = 0;
	    if (mouseY >= bottom)
		offset = max(1, (int)((mouseY - bottom) * JUMP_SCROLL_ACCEL));
	    if (mouseY <= vScrollBoundary)
		offset = min(-1,
			(int)(((mouseY-vScrollBoundary) * JUMP_SCROLL_ACCEL)));
	    if (offset != 0)
		vScroll = w->m_rowBoundaries[min(w->m_io->nRows-1,
			max(w->m_io->scrollRow(), topRow + offset)) - 1] -
		    	w->m_rowBoundaries[topRow-1];
	} else {
	    if (mouseY >= bottom)
		vScroll = (mouseY - bottom) * SMOOTH_SCROLL_ACCEL;
	    if (mouseY <= vScrollBoundary)
		vScroll = (mouseY - vScrollBoundary) * SMOOTH_SCROLL_ACCEL;
	}
    }
    if (ds == TEXT_DRAG) {
	int textStart, textEnd, leftClip, rightClip, cellLeft, cellRight;
	if (w->getCellTextData(w->m_entryRow, w->m_entryCol, NULL, NULL,
		&textStart, &textEnd, &cellLeft, NULL, &cellRight, NULL,
		&leftClip, NULL, &rightClip, NULL)) {
	    if (mouseX < max(cellLeft, leftClip)) {
		if (leftClip > cellLeft)
		    hScroll = mouseX - leftClip;
		else if (textStart < max(cellLeft, leftClip))
		    textScroll = max(mouseX - cellLeft, textStart - cellLeft);
	    } else if (mouseX > min(cellRight, rightClip)) {
		if (rightClip < cellRight)
		    hScroll = mouseX - rightClip;
		else
		    textScroll = min(mouseX - cellRight, textEnd - cellRight);
	    }
	}
    }
    
    // Scroll if indicated.  dragBoundary does a full redraw, so leave
    // redraw to that.
    if (vScroll != 0) {
	if (ds == V_BOUNDARY_DRAG) 
	    w->m_vScrollOffset = max(0, w->m_vScrollOffset + vScroll);
	else
	    w->scrollVertically(max(0, w->m_vScrollOffset + vScroll));
    }
    if (hScroll != 0) {
	if (ds == H_BOUNDARY_DRAG) 
	    w->m_hScrollOffset = max(0, w->m_hScrollOffset + hScroll);
	else
	   w->scrollHorizontally(max(0, w->m_hScrollOffset + hScroll));
    }
    if (textScroll != 0) {
	w->m_entryScrollOffset += textScroll;
	w->drawCell(w->m_entryRow, w->m_entryCol);
    }
    
    // If scrolling was done, move the mouse position seen by adjustSelection
    // inside the field boundaries, so it will see a valid, in-field position.
    if (hScroll < 0)
	mouseX = hScrollBoundary;
    else if (hScroll > 0)
	mouseX = right - 1;
    if (vScroll < 0)
	mouseY = vScrollBoundary;
    else if (vScroll > 0)
	mouseY = bottom - 1;
    
    // Continue the drag operation in progress.  If none is in progress
    // (safety check) don't continue to re-establish the timer proc
    if (ds == H_BOUNDARY_DRAG || ds == V_BOUNDARY_DRAG)
	w->dragBoundary(mouseX, mouseY);
    else if (ds == TEXT_DRAG)
   	w->adjustTextSelection(mouseX, mouseY);
    else if (ds == CELL_DRAG)
	w->adjustCellSelection(mouseX, mouseY);
    else if (ds == COL_SEL_DRAG || ds == ROW_SEL_DRAG)
	w->adjustHeadingSelection(mouseX, mouseY);
    else if (ds == COL_MOVE_DRAG)
	w->dragCols(mouseX, hScroll != 0);
    else if (ds == ROW_MOVE_DRAG)
	w->dragRows(mouseY, vScroll != 0);
    else {
    	w->m_autoScrollProcID = 0;
    	return;
    }
    
    // re-establish the timer proc (this routine) to continue processing
    w->m_autoScrollProcID = XtAppAddTimeOut(
    	    XtWidgetToApplicationContext((Widget)w),
    	    AUTO_SCROLL_DELAY, autoScrollTimerProc, w);
}

//
// Use fetch and store calls to implement a row move (rearrangement)
// operation.
//
void _SpreadsheetRec::moveRowData(int fromRow, int toRow, int targetRow)
{
    // Redefine the operation as swapping two groups of rows in a block
    // of rows starting at blockStart and ending at blockEnd (not inclusive),
    // with swap point at swapStart
    int blockStart, blockEnd, swapStart;
    if (fromRow < targetRow) {
	blockStart = fromRow;
	blockEnd = targetRow;
	swapStart = toRow + 1;
    } else  if (fromRow > targetRow) {
	blockStart = targetRow;
	blockEnd = toRow + 1;
	swapStart = fromRow;
    } else
	return;
    
    // Copy the contents of all of the affected cells into a temporary array,
    // tempArray in the swapped configuration
    int nCols = m_io->nCols;
    int blockLen = blockEnd - blockStart;
    char **tempArray = new char *[(blockEnd - blockStart) * nCols];
    int i, srcRow, dstRow;
    for (i = 0; i < blockLen; i++) {
	srcRow = blockStart + i;
	dstRow = srcRow < swapStart ?
		i + blockEnd - swapStart : srcRow - swapStart;
	for (int col = 1; col < nCols; col++)
	    tempArray[dstRow * nCols + col] =
		    getCellText(srcRow, col, True, True);
    }
    
    // Store the contents of the cells back to the spreadsheet's data, not
    // recording the change for undo because the whole the move operation
    // is recorded as a unit
    for (i = 0; i < blockLen; i++)
	for (int col = 1; col < nCols; col++)
	    setCellText(blockStart + i, col, tempArray[i*nCols+col], True,
		    SH_DRAG_OP, -1);
    
    // Free the temporary array and its contents
    for (i = 0; i < blockLen; i++)
	for (int col = 1; col < nCols; col++)
	    delete [] tempArray[i * nCols + col];
    delete [] tempArray;
}

//
// Use fetch and store calls to implement a column move (rearrangement)
// operation.
//
void _SpreadsheetRec::moveColData(int fromCol, int toCol, int targetCol)
{
    // Redefine the operation as swapping two groups of rows in a block
    // of rows starting at blockStart and ending at blockEnd (not inclusive),
    // with swap point at swapStart
    int blockStart, blockEnd, swapStart;
    if (fromCol < targetCol) {
	blockStart = fromCol;
	blockEnd = targetCol;
	swapStart = toCol + 1;
    } else  if (fromCol > targetCol) {
	blockStart = targetCol;
	blockEnd = toCol + 1;
	swapStart = fromCol;
    } else
	return;
    
    // Copy the contents of all of the affected cells into a temporary array,
    // tempArray in the swapped configuration
    int nRows = m_io->nRows;
    int blockLen = blockEnd - blockStart;
    char **tempArray = new char *[(blockEnd - blockStart) * nRows];
    int i, srcCol, dstCol;
    for (i = 0; i < blockLen; i++) {
	srcCol = blockStart + i;
	dstCol = srcCol < swapStart ?
		i + blockEnd - swapStart : srcCol - swapStart;
	for (int row = 1; row < nRows; row++)
	    tempArray[dstCol * nRows + row] =
		    getCellText(row, srcCol, True, True);
    }
    
    // Store the contents of the cells back to the spreadsheet's data, not
    // recording the change for undo because the whole the move operation
    // is recorded as a unit
    for (i = 0; i < blockLen; i++)
	for (int row = 1; row < nRows; row++)
	    setCellText(row, blockStart + i, tempArray[i*nRows+row], True,
		    SH_DRAG_OP, -1);
    
    // Free the temporary array and its contents
    for (i = 0; i < blockLen; i++)
	for (int row = 1; row < nRows; row++)
	    delete [] tempArray[i * nRows + row];
    delete [] tempArray;
}

#ifndef NO_UNDO
//
//Constructor
//
rowMoveUndoOp::rowMoveUndoOp(_SpreadsheetRec *w, int from, int thru, int target,
                             unsigned short cksum, int group, const char *undoLabel)
{
        SetTypeTag(UNDO_TAG_ROWMOV); 
        widget=w; 
        fromRow=from; 
        thruRow=thru;
        targetRow=target; 
        checksum=cksum; 
        SetLabel(undoLabel);
	SetGroupID(group);
        CustomCtor();
}

//
// for debugging purposes  8-17-04 VG
//
void rowMoveUndoOp::DebugDump ()
{
  fprintf ( stderr, "rowMoveUndoOp 0x%tX, ", (uintptr_t)this ); // 32_to_64_porting
  fprintf ( stderr, "id=%d, ", GetGroupID() );
  fprintf ( stderr, "ty=%d, ", GetTypeTag() ); 
  fprintf ( stderr, "lb=%s, ", GetLabel() ? GetLabel()  : "NULL" );
  fprintf ( stderr, "r=%d,%d to %d\n", fromRow, thruRow, targetRow );
}

void rowMoveUndoOp::CustomCtor() // called at the end of the constructor 8-18-04 VG
{
  if ( widget && widget->m_io ) widget->m_io->CustomUndoCtor ( this );
}

int rowMoveUndoOp::CustomPreApply() // called at the beginning of Apply
{
  if ( widget && widget->m_io ) return widget->m_io->CustomUndoPreApply ( this );
  return 0;
}

void rowMoveUndoOp::CustomPostApply() // called at the end of (successful) Apply
{
  if ( widget && widget->m_io ) widget->m_io->CustomUndoPostApply  ( this );
}

//
// Undo a row drag move operation
//
undoApplyResult rowMoveUndoOp::Apply(UndoList*)
{
    if ( CustomPreApply() > 0 ) // custom undo, app support 8-18-04 VG
      return UNDO_ABORT;

    // Checksum the data to be moved and compare it with the recorded checksum
    unsigned short cksum = 0;
    for (int row = fromRow; row <= thruRow; row++) {
	for (int col = 0; col < widget->m_io->nCols; col++) {
	    char *string = widget->getCellText(row, col, True, True);
	    cksum = UndoOperation::ChecksumString(string, cksum);
	    delete [] string;
	}
    }
    if (cksum != checksum)
	return UNDO_ABORT;
    
    // Move the rows, moveRows will record the operation for redo
    widget->moveRows(fromRow, thruRow, targetRow, False, 0, NULL);
    XmProcessTraversal((Widget)widget, XmTRAVERSE_CURRENT);
    CustomPostApply();
    return UNDO_SUCCESS;
}

//
//constructor
//
colMoveUndoOp::colMoveUndoOp(_SpreadsheetRec *w, int from, int thru, 
                             int target,unsigned short cksum, int group, const char *undoLabel) 
{
    SetTypeTag(UNDO_TAG_COLMOV); 
    widget=w; 
    fromCol=from; 
    thruCol=thru;
    targetCol=target; 
    checksum=cksum; 
    SetLabel(undoLabel); 
    SetGroupID(group);
    CustomCtor();
}

//
// for debugging purposes  8-17-04 VG
//
void colMoveUndoOp::DebugDump ()
{
  fprintf ( stderr, "colMoveUndoOp 0x%tX, ", (uintptr_t)this ); // 32_to_64_porting
  fprintf ( stderr, "id=%d, ", GetGroupID() );
  fprintf ( stderr, "ty=%d, ", GetTypeTag() ); 
  fprintf ( stderr, "lb=%s, ", GetLabel() ? GetLabel()  : "NULL" );
  fprintf ( stderr, "c=%d,%d to %d\n", fromCol, thruCol, targetCol );
}

void colMoveUndoOp::CustomCtor() // called at the end of the constructor 8-18-04 VG
{
  if ( widget && widget->m_io ) widget->m_io->CustomUndoCtor ( this );
}

int colMoveUndoOp::CustomPreApply() // called at the beginning of Apply
{
  if ( widget && widget->m_io ) return widget->m_io->CustomUndoPreApply ( this );
  return 0;
}

void colMoveUndoOp::CustomPostApply() // called at the end of (successful) Apply
{
  if ( widget && widget->m_io ) widget->m_io->CustomUndoPostApply  ( this );
}

//
// Undo a column drag move operation
//
undoApplyResult colMoveUndoOp::Apply(UndoList*)
{
    if ( CustomPreApply() > 0 ) // custom undo, app support 8-18-04 VG
      return UNDO_ABORT;
  
    // Checksum the data to be moved and compare it with the recorded checksum
    unsigned short cksum = 0;
    for (int col = fromCol; col <= thruCol; col++) {
	for (int row = 0; row < widget->m_io->nRows; row++) {
	    char *string = widget->getCellText(row, col, True, True);
	    cksum = UndoOperation::ChecksumString(string, cksum);
	    delete [] string;
	}
    }
    if (cksum != checksum)
	return UNDO_ABORT;
    
    // Move the columns, moveCols will record the operation for redo
    widget->moveCols(fromCol, thruCol, targetCol, True, 0, NULL);
    XmProcessTraversal((Widget)widget, XmTRAVERSE_CURRENT);
    CustomPostApply();
    return UNDO_SUCCESS;
}
#endif
