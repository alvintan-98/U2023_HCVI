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
// This file contains spreadsheet widget code which handles selections, cut/
// copy/paste, and the textual content of the spreadsheet in general.  Part of
// class  _SpreadsheetRec declared in spreadsheetP.hxx.
//
#include <stdio.h>
#include <X11/Xatom.h>
#include <Xm/Xm.h>
#include <Xm/CutPaste.h>
#ifndef NO_UNDO
#endif
#include "spreadsheetP.hxx"

// Maximum length of description to add to an undo operation for display
// in a menu with the Undo command
const int MAX_UNDO_LABEL_LEN = 25;

// For communicating request type(s) via clientData of XtSelectionCallbackProc
const XtPointer TABLE_SELECTION_REQUESTED = (XtPointer)1;

static char *cleanTabsAndNewlines(const char *string);
static const char *makeTitle(int index, int type);
inline int max(int a, int b) { return a >= b ? a : b; }
inline int min(int a, int b) { return a <= b ? a : b; }

//
// Replace the characters in the entry text buffer between fromPos and toPos
// with string, text, and update the selections and the display accordingly.
// The replaced range is not inclusive of toPos.
//
void _SpreadsheetRec::replace(int fromPos, int toPos, const char *text)
{
    toPos = min(toPos, m_entryBuf.Length());
    
    // Replace the text
    m_entryBuf.Replace(fromPos, toPos, text);
    int textLen = strlen(text);
    
    // Fix the cursor location if it was in the deleted part
    if (m_entryPos > fromPos && m_entryPos < toPos)
	m_entryPos = fromPos;
    else if (m_entryPos >= toPos)
	m_entryPos += textLen - (toPos - fromPos);
    
    // If there was a text selection which crossed the deleted text, fix that
    updateTextSelection(fromPos, toPos - fromPos, textLen);
    
    // Redraw the region of the change, and anything else that might need
    // redrawing
    SHStyleData style;
    getStyle(m_entryRow, m_entryCol, &style);
    if (style.textJustify == SH_RIGHT_JUSTIFY)
	drawCell(m_entryRow, m_entryCol, 0, fromPos + textLen);
    else if (style.textJustify == SH_CENTER_JUSTIFY)
	drawCell(m_entryRow, m_entryCol, 0, INT_MAX);
    else
	drawCell(m_entryRow, m_entryCol, fromPos, INT_MAX);
    
    // Make sure the modification is noted for undo.  Since spreadsheet cells
    // usually contain only small amounts of text, it seems sufficient to
    // consider buffer modification as a single undo step, even though the user
    // may be making a whole bunch of separate changes.  The slight strangeness
    // with this scheme is that however minor the last change, undo undoes the
    // whole thing.  Note that the undo record being created is empty. The
    // empty undo record with row and col set to -1 tells the bufferUndoOp
    // Apply routine to look for modified text in the entry buffer.  If it
    // finds some, it restores the saved state of the cell.  If it doesn't find
    // any, it just goes on to the next undo operation on the list.  Uses and
    // stores an undo groupID so that the buffer undo operation can be removed
    // when a real, data setting, undo operation takes its place.
#ifndef NO_UNDO
    if (m_io->undoList != NULL) {
	if (m_bufferUndoID != 0)
	    m_io->undoList->RemoveUndoItem(m_bufferUndoID);
	m_bufferUndoID = UndoList::GetUndoGroupID();
    	m_io->undoList->AddOp(new bufferUndoOp(this, -1, -1, NULL,
		m_bufferUndoID), False);
    }
#endif
    
    // If there's a text entry field attached to this spreadsheet, update
    // that, too.
    updateEntryTextWidget();
}
	
//
// Update the entry text selection positions for changes in the corresponding
// text
//
void _SpreadsheetRec::updateTextSelection(int pos, int nDeleted, int nInserted)
{
    if (m_entrySelStart == -1 || pos > m_entrySelEnd)
    	return;
    if (pos+nDeleted <= m_entrySelStart) {
    	m_entrySelStart += nInserted - nDeleted;
	m_entrySelEnd += nInserted - nDeleted;
    } else if (pos <= m_entrySelStart && pos+nDeleted >= m_entrySelEnd) {
    	m_entrySelStart = pos;
    	m_entrySelEnd = pos;
    	m_entrySelStart = -1;
    } else if (pos <= m_entrySelStart && pos+nDeleted < m_entrySelEnd) {
    	m_entrySelStart = pos;
    	m_entrySelEnd = nInserted + m_entrySelEnd - nDeleted;
    } else if (pos < m_entrySelEnd) {
    	m_entrySelEnd += nInserted - nDeleted;
	if (m_entrySelEnd <= m_entrySelStart)
	    m_entrySelStart = -1;
    }
}

//
// Insert text at the current text cursor position in the entry cell.  If
// allowPendingDelete is true and there's a selection, replace that instead.
//
void _SpreadsheetRec::insertAtCursor(const char *string, int allowPendingDelete)
{
    // If there's no current entry cell, give up
    if (m_entryRow == -1) {
	XBell(XtDisplay(this), 0);
	return;
    }
    
    // If the cell selected for text entry is not yet in type-in mode,
    // beep and give up (... though maybe it would be better to enter typein
    // mode, here rather than always in the callers).  Also, beeps if the
    // cell is in graphics entry mode, as an annoying signal to the developers
    // that this should not be called when there's no text to edit.
    if (m_entryPos < 0) {
	XBell(XtDisplay(this), 0);
	return;
    }
    
    // Limit the length of the inserted string if requested
    SHStyleData style;
    getStyle(m_entryRow, m_entryCol, &style);
    if (style.stringLimit != INT_MAX) {
	char *curString = getCellText(m_entryRow, m_entryCol, False, True);
    	int length = strlen(curString);
	delete [] curString;
	if (allowPendingDelete && m_entrySelStart != -1)
	    length -= m_entrySelEnd - m_entrySelStart;
	if (strlen(string) + length > style.stringLimit) {
	    XBell(XtDisplay(this), 0);
	    return;
	}
    }
    
    // If there's a selection, replace it
    if (allowPendingDelete && m_entrySelStart != -1) {
	int insertPos = m_entrySelStart + strlen(string);
	replace(m_entrySelStart, m_entrySelEnd, string);
	m_entryPos = insertPos;
	return;
    }
    
    // Insert text at the cursor and move it after the new text.  It would
    // be possible to save some redraws here by letting replace do the cursor
    // drawing, but let's see if it matters, first...
    blankCursor();
    int oldInsertPos = m_entryPos;
    replace(m_entryPos, m_entryPos, string);
    m_entryPos = oldInsertPos + strlen(string);
    unblankCursor();
    checkAutoShowInsertPos();
}

//
// Given a string from a paste or selection copy, insert it either in the
// text of the entry cell, or overlay it as cell data over a range of cells.
// Uses the entry modes of the spreadsheet to determine how to treat the
// data.  taggedAsTable is only a hint that the string is supposed to be
// tab formatted data, since this style of data can also come from a text
// editor with a type of XA_STRING or XA_TEXT.
//
void _SpreadsheetRec::insertCellsOrText(const char *string,
	Boolean taggedAsTable, Boolean replaceSelection, const char *undoLabel)
{
    Boolean expectingText = m_entryPos != -1;
    Boolean hasTabs = False;
    for (const char *c = string; *c != '\0'; c++) {
	if (*c == '\t') {
	    hasTabs = True;
	    break;
	}
    }
    
    // If the string is what we expected, insert it or overlay it and be done
    if (expectingText && !hasTabs) {
	insertAtCursor(string, replaceSelection);
	return;
    }
    if (!expectingText) {
	overlayCells(string, replaceSelection, undoLabel);
	return;
    }
    
    // The string has tabs, but it's expected to be pasted into a single cell
    //... we should ask the user, here whether they want the tabs removed or
    //    they expect it to be overlaid as cells.  For the moment, make the
    //    assumption that spreadsheet cell data will be tagged as such and
    //    should be overlaid as cells, and untagged (text) data should just
    //    have the tabs removed.
    if (taggedAsTable)
	overlayCells(string, replaceSelection, undoLabel);
    else {
	char *cleanString = cleanTabsAndNewlines(string);
	insertAtCursor(cleanString, replaceSelection);
	delete [] cleanString;
    }
}

//
// Given a string from a paste or selection copy, count the number of newlines.
//
int countStringLines(const char *string)
{
    int count = 0;
    while (string&&*string) {
        string = strchr(string, '\n');
        if (string) {
            count++;
            string++;
        }
    }
    return count;
}

//
// Take a string containing tabs and newlines delimiting fields in a
// rectangular array of strings, break it apart at the tabs and
// newlines, and fill each corresponding field of the spreadsheet, beginning
// either from the entry cell (if there's no selection or replaceSelection
// is false) or constrained to the current selection.
//
void _SpreadsheetRec::overlayCells(const char *string,
	Boolean replaceSelection, const char *undoLabel)
{
    int startRow, startCol, endRow, endCol;
    Boolean replacingSelection = replaceSelection && m_selTop != -1;
    if (replacingSelection) {
	startRow = m_selTop;
	startCol = m_selLeft;
	endRow = m_selBottom;
	endCol = m_selRight;
	constrainSelRect(startRow, startCol, endRow, endCol);
    } else {
	startRow = m_entryRow;
	startCol = m_entryCol;
	endRow = m_io->nRows - 1; // entry row


    int count = 0;
    if (getMultiRowCCP()) {
        count = countStringLines(string);
        endRow = startRow + count;  // overwrite previous setting of endRow
    }
	endCol = m_io->nCols - 1;
    }
#ifdef NO_UNDO
    int undoGroupID = -1;
#else
    int undoGroupID = UndoList::GetUndoGroupID();
#endif
    
    storeTabDelimTable(string, startRow, startCol, endRow, endCol,
	    replacingSelection, undoGroupID, undoLabel);
}

//
// Call the user's StoreCellText routine repeatedly to distribute the contents
// of a tab/newline separated table string into the cells of the spreadsheet.
// Begins at startRow and startCol, and proceeds as directed by the contents
// of the string (even if it is irregular), but limited by endRow and endCol.
// If padToLimit is true, will clear the cells beyond the data provided in the
// string up to endRow and endCol.  undoType should either be -1 (don't record
// undo) or an undo groupID (passing 0 (ungrouped) would result force the user
// to undo the operation one cell at a time).
//
void _SpreadsheetRec::storeTabDelimTable(const char *string, int startRow,
	int startCol, int endRow, int endCol, Boolean padToLimit,
	int undoType, const char *undoLabel)
{
    // If this will replace the entry cell and there's changed text
    // there, flush it.  It's much simpler to just ignore it than enter it
    // just to wipe it out again.
    if (m_entryPos != -1 && m_entryRow >= startRow && m_entryRow <= endRow &&
	    m_entryCol >= startCol && m_entryCol <= endCol)
	m_entryPos = CELL_SELECT;
    
    // Allocate a buffer large enough for the longest cell's string;
    int maxLen = 0;
    int len = 0;
    int nCells = 1;
    for (const char *c = string; *c != '\0'; c++) {
	if (*c == '\n' || *c == '\t') {
	    maxLen = max(len, maxLen);
	    len = 0;
	    if (c[1] != '\0')
		nCells++;
	} else
	    len++;
    }
    maxLen = max(len, maxLen);
    char *stringBuf = new char[maxLen+1];
    
    // If this is a multi-cell operation, generate a unique ID number for it
    // so users StoreCellText routines can know the group each call is part of
    int opID = 0;
    if (nCells > 1) {
	if (M_nextMultiCellID == INT_MAX)
	    M_nextMultiCellID = 1;
	opID = M_nextMultiCellID++;
    }
    
    // Iterate through the string setting the corresponding cell to each
    // tab-delimited field of the string
    const char *stringPtr = string;
    int row = startRow;
    int col = startCol;
    int maxCol = startCol;
    while (True) {
	char *bufPtr = stringBuf;
	while (*stringPtr != '\0' && *stringPtr != '\t' && *stringPtr != '\n')
	    *bufPtr++ = *stringPtr++;
	*bufPtr = '\0';
	if (col <= endCol)
	    if (!setCellText(row, col, stringBuf, True, SH_CELL_ENTRY,
		    undoType, undoLabel, opID))
		goto abortOverlay;
	if (*stringPtr == '\t') {
	    col++;
	    stringPtr++;
	    bufPtr = stringBuf;
	} else if (*stringPtr == '\0' || *stringPtr == '\n') {
	    if (padToLimit)
		for (col++; col <= endCol; col++)
		    setCellText(row, col, "", True, SH_CELL_ENTRY, undoType,
			    undoLabel, opID);
	    maxCol = max(col, maxCol);
	    row++;
	    if (row > endRow || *stringPtr == '\0' || *(stringPtr+1) == '\0') {
		if (padToLimit)
		    for (; row <= endRow; row++)
			for (col = startCol; col <= endCol; col++)
			    setCellText(row, col, "", True, SH_CELL_ENTRY,
				    undoType, undoLabel, opID);
		break;
	    }
	    col = startCol;
	    stringPtr++;
	    bufPtr = stringBuf;
	}
    }
    
abortOverlay:
    delete [] stringBuf;
    
    // Refresh the changed cells, and make sure the text entry widget gets
    // updated with the (probably) changed contents of the entry cell
    drawCells(startRow, startCol, row, maxCol);
    updateEntryTextWidget();
}

//
// Clear out the contents of all of the selected cells if there's a cell
// selection, or delete the selected text if there's a text selection.
// Returns true if there was something to delete, and false if nothing
// was selected.
//
Boolean _SpreadsheetRec::deleteSelected(const char * optional_label)
{
    if (m_entrySelStart != -1) {
	replace(m_entrySelStart, m_entrySelEnd, "");
	return True;
    } else if (m_selTop != -1) {
	overlayCells("", True, optional_label?optional_label:"Delete");
	unselect();
	return True;
    }
    return False;
}

//
// Create and return a text string with the data from the current selection,
// either text selected within a single cell, or tab/newlined delimited string
// containing the data from all the cells in the selection rectangle.  The
// returned string must be freed by the caller.
//
char *_SpreadsheetRec::makeSelectionString()
{
    if (m_entrySelStart != -1) {
    	return m_entryBuf.GetRange(m_entrySelStart, m_entrySelEnd);
    } else if (m_selTop != -1) {
	int fromRow = m_selTop, toRow = m_selBottom;
	int fromCol = m_selLeft, toCol = m_selRight;
	constrainSelRect(fromRow, fromCol, toRow, toCol);
	return makeTabDelimTable(fromRow, fromCol, toRow, toCol);
    } else
	return NULL;
}

//
// Return a single string containing the contents of the rectangular region
// of cells delimited by top, left, bottom, right (inclusive of bottom, right).
// The format of the string is the contents of each cell in a row delimited
// by a tab, with a newline at the end of each row.  The returned string must
// be freed by the caller.
//
char *_SpreadsheetRec::makeTabDelimTable(int top, int left, int bottom,
	int right)
{
    int fromRow = top, toRow = bottom, fromCol = left, toCol = right;
    toRow += 1;  // make non-inclusive
    toCol += 1;

    // Constrain to allowable area of spreadsheet
    fromRow = max(1, fromRow);
    toRow = min(toRow, m_io->nRows);
    fromCol = max(1, fromCol);
    toCol = min(toCol, m_io->nCols);

    int nRows = toRow - fromRow, nCols = toCol - fromCol;
    char **cellStrings = new char *[nRows * nCols];
    int outLen = 0;
    int row;
    int index = 0;
    for (row = fromRow; row < toRow; row++) {
	for (int col = fromCol ; col < toCol; col++) {
	    SHStyleData style;
	    getStyle(row, col, &style);
	    char *string;
	    if (style.flags & SH_NO_SELECT)
		string = SHStrDup("");
	    else
		string = getCellText(row, col, True, True);
	    cellStrings[index++] = string;
	    outLen += strlen(string) + 1;  // + 1 is room for tab or newline
	}
    }
    char *outString = new char [outLen + 1];
    char *outPtr = outString;
    index = 0;
    for (row = fromRow; row < toRow; row++) {
	for (int col = fromCol ; col < toCol; col++) {
	    char *string = cellStrings[index++];
	    strcpy(outPtr, string);
	    outPtr += strlen(string);
	    *outPtr++ = (col == toCol-1 ? '\n' : '\t');
	}
    }
    *outPtr++ = '\0';
    for (int i = 0; i < nRows * nCols; i++)
	delete [] cellStrings[i];
    delete [] cellStrings;
    return outString;
}

//
// Selections are allowed to extend beyond the bounds of the spreadsheet, and
// over SH_NO_SELECT cells.  This routine constrains the selection rectangle
// to the spreadsheet bounds and rows and columns that have at least one
// selectable cell.
//
void _SpreadsheetRec::constrainSelRect(int &fromRow, int &fromCol,
	int &toRow, int &toCol)
{
    // Constrain to allowable area of spreadsheet
    fromRow = max(1, fromRow);
    toRow = min(toRow, m_io->nRows - 1);
    fromCol = max(1, fromCol);
    toCol = min(toCol, m_io->nCols - 1);
    
    // Remove rows and columns which are entirely marked SH_NO_SELECT
    // top
    int row, col;
    if (fromRow <= toRow && fromCol <= toCol) {
	for (row = fromRow; row <= toRow; row++) {
	    for (col = fromCol; col <= toCol; col++)
		if (!(getStyleFlags(row, col) & SH_NO_SELECT))
		    break;
	    if (col <= toCol)
		break;
	    fromRow++;
	}
    }
    // bottom
    if (fromRow <= toRow && fromCol <= toCol) {
	for (row = toRow; row >= fromRow; row--) {
	    for (col = fromCol; col <= toCol; col++) 
		if (!(getStyleFlags(row, col) & SH_NO_SELECT))
		    break;
	    if (col <= toCol)
		break;
	    toRow--;
	}
    }
    // left
    if (fromRow <= toRow && fromCol <= toCol) {
	for (col = fromCol; col <= toCol; col++) {
	    for (row = fromRow; row <= toRow; row++)
		if (!(getStyleFlags(row, col) & SH_NO_SELECT))
		    break;
	    if (row <= toRow)
		break;
	    fromCol++;
	}
    }
    //right
    if (fromRow <= toRow && fromCol <= toCol) {
	for (col = toCol; col >= fromCol; col--) {
	    for (row = fromRow; row <= toRow; row++)
		if (!(getStyleFlags(row, col) & SH_NO_SELECT))
		    break;
	    if (row <= toRow)
		break;
	    toCol--;
	}
    }
}

//
// Move the cursor or entry cell to the clicked location, and insert the
// primary selection.
//
void _SpreadsheetRec::copyTo(XEvent *event)
{
    // Find out where the pointer was clicked.
    int row, col;
    XButtonEvent *e = (XButtonEvent *)event;
    if (!xyToCell(e->x, e->y, &row, &col))
	return;
    
    // Look at the style flags for the cell.  If it's not for entry, bail out.
    unsigned int styleFlags = getStyleFlags(row, col);
    if (styleFlags & SH_READ_ONLY || styleFlags & SH_NO_SELECT)
	return;
    
    // The work of inserting the selection is done by getSelectionCB, and
    // how it acts depends upon the mode of the spreadsheet, preferring
    // text insertion if the spreadsheet is in text entry mode, and doing
    // cell replacement in cell selection mode.  In graphics entry mode,
    // it's not me worry.
    if (row == m_entryRow && col == m_entryCol) {
	if (m_entryPos >= 0) {
	    int pos = xyToTextPos(e->x, e->y, CURSOR_POS);
	    moveCursor(pos, NULL, NULL, True);
	} else if (m_entryPos == GRAPHICS_ENTRY)
	    return;
    } else
	changeEntryCell(row, col, False);	

    // Request the selection (via getSelectionCB, even if it's local).  Note
    // that we always request "TABLE" format first, even if we want plain
    // text, since "TABLE" is our own native format, and produces a string
    // clean of tabs for the content of a single cell.  The advantage is
    // that if the supplied format is "TABLE" we get the benefit of knowing
    // whether the selection in the owning spreadsheet widget was of text or
    // of multiple cells.
    static Atom tableAtom = 0;
    if (tableAtom == 0)
	tableAtom = XInternAtom(XtDisplay(this), "TABLE", False);
    XtGetSelectionValue((Widget)this, XA_PRIMARY, tableAtom , getSelectionCB,
	    TABLE_SELECTION_REQUESTED, e->time);
}

//
// Move the cursor to the clicked location, insert the primary selection,
// and delete the original selection from it's source (possibly in another
// application).
//
void _SpreadsheetRec::moveTo(XEvent *event)
{
    if (m_io == NULL)
	return;

    // Pass on the event if this is a user-graphics cell
    if (graphicsMouseEvent(event))
	return;

    // Find out where the pointer was clicked.
    int row, col;
    XButtonEvent *e = (XButtonEvent *)event;
    if (!xyToCell(e->x, e->y, &row, &col))
	return;
    
    // The work of inserting the selection is done by getSelectionCB, and
    // how it acts depends upon the mode of the spreadsheet, preferring
    // text insertion if the spreadsheet is in text entry mode, and doing
    // cell replacement in cell selection mode.
    if (row == m_entryRow && col == m_entryCol) {
	if (m_entryPos >= 0) {
	    int pos = xyToTextPos(e->x, e->y, CURSOR_POS);
	    moveCursor(pos, NULL, NULL, True);
	} else if (m_entryPos == GRAPHICS_ENTRY)
	    return;
    } else
	changeEntryCell(row, col, False);	

    // Request the selection (via getSelectionCB, even if it's local).  Note
    // that we always request "TABLE" format first, even if we want plain
    // text, since "TABLE" is our own native format, and produces a string
    // clean of tabs for the content of a single cell.  The advantage is
    // that if the supplied format is "TABLE" we get the benefit of knowing
    // whether the selection in the owning spreadsheet widget was of text or
    // of multiple cells.
    //
    // Move is implemented as a data request followed by a delete request.
    // Moving data from another application, which doesn't support "TABLE"
    // format may be problematic because X does not guranteed which
    // XtGetSelectionValues request will happen first, the delete requested
    // here, or the resignaled "STRING" request from our getSelectionCB.
    static Atom tableAtom = 0;
    static Atom targets[2] = {0, 0};
    if (targets[0] == 0) {
	targets[0] = XInternAtom(XtDisplay(this), "TABLE", False);
    	targets[1] = XInternAtom(XtDisplay(this), "DELETE", False);
    }
    static XtPointer clientData[2] = {TABLE_SELECTION_REQUESTED, NULL};
    XtGetSelectionValues((Widget)this, XA_PRIMARY, targets, 2, getSelectionCB,
   	    clientData, e->time);
}

//
// Selection converter procedure used to answer selection requests when
// the a spreadsheet widget owns the primary selection.  Provides data to
// the selection requestor in the requested format.
//
// Note: Memory left in the *value field is freed by Xt as long as there is no
// done_proc procedure registered in the XtOwnSelection call where this
// procdeure is registered.
//
// Second Note: Purify is going to whine about mismatched memory, here, because
// makeTabDelimTable and m_entryBuf.GetRange both return memory allocated with
// the C++ new operator.  In the highly unlikely case that you've reconfigured
// the new operator not to use malloc, you'll need to make copies of these
// strings, rather than passing them directly.
//
Boolean _SpreadsheetRec::convertSelectionCB(Widget w, Atom *, Atom *target,
	Atom *type, XtPointer *value, unsigned long *length, int *format)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
    Display *display = XtDisplay(w);
    const int N_SELECT_TARGETS = 7;
    static Atom targetsAtom, tableAtom, textAtom, deleteAtom = 0;
    static Atom targets[N_SELECT_TARGETS];
    if (deleteAtom == 0) {
    	deleteAtom = XInternAtom(display, "DELETE", FALSE);
	tableAtom = XInternAtom(display, "TABLE", FALSE);
	textAtom = XInternAtom(display, "TEXT", FALSE);
	targetsAtom = XInternAtom(display, "TARGETS", FALSE);
	targets[0] = XA_STRING;
	targets[1] = textAtom;
	targets[2] = tableAtom;
	targets[3] = targetsAtom;
	targets[4] = XInternAtom(display, "MULTIPLE", FALSE);
	targets[5] = XInternAtom(display, "TIMESTAMP", FALSE);
	targets[6] = deleteAtom;
    }
    
    // Target is "TARGETS", return a list of targets we can handle
    if (*target == targetsAtom) {
	Atom *retTargets = (Atom *)XtMalloc(sizeof(Atom) * N_SELECT_TARGETS);
	memcpy(retTargets, targets, sizeof(targets));
	*type = XA_ATOM;
	*value = retTargets;
	*length = N_SELECT_TARGETS;
	*format = 32;
	return True;
    }
    
    // Target is text or string
    if (*target == XA_STRING || *target == textAtom) {
	if (sw->m_entrySelStart == -1 && sw->m_selTop == -1)
	    return False;
	*type = XA_STRING;

        // 104946 01/27/2006 MEM - BEGIN
        // shut up about mismatch frees and deletes
        // it is possible for     sw->makeSelectionString() to
        // return NULL
        char * newd_str = sw->makeSelectionString();
        if (newd_str)
        {
            *value = strdup(newd_str);
            delete [] newd_str;
            newd_str = NULL;
            *length = strlen((char *)*value);
        }
        else
        {           
            *value = NULL;
            *length = 0;
        }
        // 104946 01/27/2006 MEM - END
    	*format = 8;
    	return True;
    }

    // Target is TABLE
    if (*target == tableAtom) {
    	if (sw->m_entrySelStart == -1 && sw->m_selTop == -1)
    	    return False;
    	*type = tableAtom;
        // 104946 01/27/2006 MEM - BEGIN
        // shut up about mismatch frees and deletes
        // it is possible for     sw->makeSelectionString() to
        // return NULL
        char * newd_str = sw->makeSelectionString();
        if (newd_str)
        {
            *value = (char *)strdup(newd_str);
            delete [] newd_str;
            newd_str = NULL;
            *length = strlen((char *)*value);
        }
        else
        {           
            *value = NULL;
            *length = 0;
        }
        // 104946 01/27/2006 MEM - END
    	*format = 8;
    	return True;
    }
    
    // Target is "DELETE": delete primary selection.
    if (*target == deleteAtom) {
	if (!sw->deleteSelected())
	    return False;
    	*length = 0;
    	*format = 8;
    	*type = deleteAtom;
    	*value = NULL;
    	return True;
    }
    
    // targets TIMESTAMP and MULTIPLE are handled by the toolkit, any
    // others are unrecognized, return FALSE
    return FALSE;
}

void _SpreadsheetRec::loseSelectionCB(Widget w, Atom *)
{
    ((SpreadsheetWidget)w)->unselect();
}

//
// Called when data arrives from a request for the PRIMARY selection.  If
// everything is in order, it inserts either text or tab delimited cell
// data based upon the current spreadsheet mode.  Setting clientData to
// TABLE_SELECTION_REQUESTED will cause this to reissue the request as
// XA_STRING if the selection owner can't supply "TABLE" format.
//
// Note: Something feels wrong about this method for negotiating selection
// formats among applications (requesting each format in turn with a separate
// XtGetSelectionValue call). Specifically, I thought it was possible to
// request all valid formats in one XtGetSelectionValues call in order of
// preference, and to halt the process when the owner provided one.
// Unfortunately there appears to be no way to stop an XtGetSelectionValues
// once underway.  Taking the risk that selections will change between the
// first and second (or third) XtGetSelectionValue call seems better than
// doing two or even three conversions of the data and picking the best one. 
// There's still at least one more data format we should be handling, but I
// don't have enough details to implement it, yet. (MWE)
//
void _SpreadsheetRec::getSelectionCB(Widget w, XtPointer clientData,
	Atom*, Atom *type, XtPointer value, unsigned long *length,
	int *format)
{
    // If the owner was unable to provide a more difficult format, ask for text
    static Atom tableAtom = 0;
    if (tableAtom == 0)
    	tableAtom = XInternAtom(XtDisplay(w), "TABLE", FALSE);
    if (*type == None) {
	if (clientData == TABLE_SELECTION_REQUESTED)
	    XtGetSelectionValue(w, XA_PRIMARY, XA_STRING, getSelectionCB, NULL,
		    XtLastTimestampProcessed(XtDisplay(w)));
	return;
    }
    
    // Confirm that the returned value is of a type we accept
    char *string = (char *)value;
    if ((*type != XA_STRING && *type != tableAtom) || *format != 8) {
    	if (value != NULL)
    	    XtFree(string);
    	return;
    }
    
    // The convention for passing strings via the selections (supported only
    // weakly in the X documentation, but on which nearly all X apps depend),
    // is that the string is indeed nul terminated, even though the reported
    // length is the length of the string w/o the null byte.  Really paranoid
    // apps may re-allocate and copy this string to add the terminating nul
    // byte, but I believe this is safe (MWE).
    string[*length] = '\0';
    
    // If we're expecting text and the text contains tabs, warn the user
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
    if ( sw->getCutPaste() ) // gate cut action 4-18-03 VG
        sw->insertCellsOrText(string, *type == tableAtom, False, "Mouse Paste");
    
    // The selection requstor is required to free the memory passed
    // to it via value
    XtFree(string);
}

//
// Gate the cut and paste services for the spreadsheet. This actually
// turns cut into a copy operation, but can disallow paste entirely
// This behavior is needed for spreadsheets that are read only or do
// not have a typical editting behavior. 4-18-03 VG 
// 
void _SpreadsheetRec::enableCutPaste(int value)  
{
  m_cutpaste = value; 
}
//
// return state of the cut paste control  4-18-03 VG 
//
int _SpreadsheetRec::getCutPaste()  
{
  return m_cutpaste; 
}

//
// Gate the mulit row cut and paste services for the spreadsheet. 
// This behavior is needed for spreadsheets that are ready for multiple
// row ccp. 2-17-04 MEM 
// 
void _SpreadsheetRec::enableMultiRowCCP(int value)  
{
  m_multirow_paste = value; 
}

//
// return state of the mulit row cut and paste service control 2-17-04 MEM 
//
int _SpreadsheetRec::getMultiRowCCP()  
{
  return m_multirow_paste; 
}

//
// Copy the selected cells or text to the X clipboard
//
void _SpreadsheetRec::copyToClipboard()
{
    // Get a text version of the selection, either by composing a string
    // from the selected cells, or fetching the text from the entry buffer.
    // If there's no selection, do nothing.
    char *selString = makeSelectionString();
    if (selString == NULL)
	return;
    
    // Use the XmClipboard routines to copy the text to the clipboard.
    // If errors occur, just give up.
    long itemID = 0;
    XmString s;
    int stat = XmClipboardStartCopy(XtDisplay(this), XtWindow(this),
	    s=XmStringCreateSimple( (char *) "enVisionSpreadsheet"),
	    XtLastTimestampProcessed(XtDisplay(this)), (Widget)this, NULL,
	    &itemID);
    XmStringFree(s);
    if (stat != ClipboardSuccess)
    	return;
    if (XmClipboardCopy(XtDisplay(this), XtWindow(this), itemID, (char *)"STRING",
    	    selString, strlen(selString), 0, NULL) != ClipboardSuccess) {
    	delete [] selString;
    	return;
    }
    delete [] selString;
    
    // If the selection is a group of cells, add an additional clipboard
    // type "STRING_IS_TABLE", which contains no data, but indicates that
    // the clipboard type is actually "TABLE", as opposed to a string which
    // just happens to contain tabs.  The purpose of this is to save space
    // on the clipboard.  Usually when you want to post in multiple formats,
    // you have to duplicate the data, but since our text representation is
    // the same for both "STRING" and "TABLE" we just post a notice rather
    // than duplicating the data.
    if (m_selTop != -1 && (m_selTop != m_selBottom || m_selLeft != m_selRight))
    {
	char buf[4];
	strcpy(buf,"yes");
	XmClipboardCopy(XtDisplay(this), XtWindow(this), itemID,
		(char *)"STRING_IS_TABLE", buf, 3, 0, NULL);
    }
    XmClipboardEndCopy(XtDisplay(this), XtWindow(this), itemID);
}

//
// Copy the selected cells or text to the X clipboard and delete it from
// the spreadsheet
//
void _SpreadsheetRec::cutToClipboard()
{
    copyToClipboard();
    if ( m_cutpaste ) // gate cut action 4-18-03 VG
        deleteSelected("Cut"); // 116474 2007-11-06 MEM added optional label argment 
                               // so that CutToClipboard's undo string
                               //  would say Cut NOT Delete.

}

//
// Insert the contents of the X clipboard at the cursor (text entry mode)
// or overlay it over cells (cell selection mode) or replace the
// current selection (cells or text).
//
void _SpreadsheetRec::pasteFromClipboard()
{
    if ( !m_cutpaste ) return;  // gate paste action 4-18-03 VG

    // Fetch clipboard contents
    unsigned long length, retLength;
    if (XmClipboardInquireLength(XtDisplay(this), XtWindow(this), (char *)"STRING",
	    &length) != ClipboardSuccess || length == 0)
	return;
    long id = 0;
    char *string = new char[length+1];
    if (XmClipboardRetrieve(XtDisplay(this), XtWindow(this), (char *)"STRING", string,
	    length, &retLength, &id) != ClipboardSuccess || retLength == 0) {
    	delete [] string;
    	return;
    }
    string[retLength] = '\0';
    
    // Look for additional clipboard data type "STRING_IS_TABLE" which
    // contains only the string "yes" but indicates that the clipboard
    // contents represents multi-cell data
    Boolean isTable = False;
    if (XmClipboardInquireLength(XtDisplay(this), XtWindow(this),
	    (char *)"STRING_IS_TABLE", &length) == ClipboardSuccess && length == 3)
    	isTable = True;

    // Stuff it into the spreadsheet
    insertCellsOrText(string, isTable, False, "Paste"); // changed to stop padding!
    delete [] string;    
}

//
// Select cells in rectangular region from top to bottom, left to right,
// inclusive of right and bottom.
//
void _SpreadsheetRec::selectCells(int top, int left, int bottom, int right,
	Boolean suppressRedraw)
{
    int oldTop = m_selTop;
    int oldLeft = m_selLeft;
    int oldBottom = m_selBottom;
    int oldRight = m_selRight;
    if (top == -1 || top > bottom || left > right) {
	m_selTop = -1;
	m_selLeft = -1;
	m_selBottom = -1;
	m_selRight = -1;
	XtDisownSelection((Widget)this, XA_PRIMARY,
		XtLastTimestampProcessed(XtDisplay(this)));
    } else {
	m_selTop = min(top, bottom);
	m_selLeft = min(left, right);
	m_selBottom = max(top, bottom);
	m_selRight = max(left, right);
	if (!XtOwnSelection((Widget)this, XA_PRIMARY,
		XtLastTimestampProcessed(XtDisplay(this)),
		convertSelectionCB, loseSelectionCB, NULL)) {
	    m_selTop = -1;
	    m_selLeft = -1;
	    m_selBottom = -1;
	    m_selRight = -1;
	}
    }
    if (m_selTop == oldTop && m_selLeft == oldLeft &&
	    m_selBottom == oldBottom && m_selRight == oldRight)
	return;
    if (!suppressRedraw)
    	redisplayCellSel(oldTop, oldLeft, oldBottom, oldRight);
    m_io->SelectionChange();
}

//
// Select text between fromPos and toPos, not inclusive of toPos
//
void _SpreadsheetRec::selectText(int fromPos, int toPos, Boolean suppressRedraw)
{
    int oldStart = m_entrySelStart;
    int oldEnd = m_entrySelEnd;
    if (fromPos == -1 || fromPos == toPos) {
	m_entrySelStart = -1;
	m_entrySelEnd = -1;
	XtDisownSelection((Widget)this, XA_PRIMARY,
		XtLastTimestampProcessed(XtDisplay(this)));
    } else {
	m_entrySelStart = min(fromPos, toPos);
	m_entrySelEnd = max(fromPos, toPos);
	if (!XtOwnSelection((Widget)this, XA_PRIMARY,
		XtLastTimestampProcessed(XtDisplay(this)),
		convertSelectionCB, loseSelectionCB, NULL)) {
	    m_entrySelStart = -1;
	    m_entrySelEnd = -1;
	}
    }
    if (oldStart == m_entrySelStart && oldEnd == m_entrySelEnd)
	return;
    if (!suppressRedraw)
    	redisplayTextSel(oldStart, oldEnd);
    m_io->SelectionChange();
}

//
// Select complete rows of the spreadsheet between fromRow and toRow (inclusive
// of toRow).
//
void _SpreadsheetRec::selectRows(int fromRow, int toRow, Boolean suppressRedraw)
{
    // Check that the rows are really selectable.  If a row is made entirely of
    // SH_NO_SELECT cells, skip it.  Selecting such rows is safe but unasthetic
    int fromCol = 0, toCol = INT_MAX;
    constrainSelRect(fromRow, fromCol, toRow, toCol);
    if (toCol < fromCol ||  toRow < fromRow)
	return;
    selectCells(fromRow, 0, toRow, INT_MAX, suppressRedraw);
}

//
// Select complete columns of the spreadsheet between fromRow and toRow
// (inclusive of toCol).
//
void _SpreadsheetRec::selectCols(int fromCol, int toCol, Boolean suppressRedraw)
{
    // Check that the cols are really selectable.  If a row is made entirely of
    // SH_NO_SELECT cells, skip it.  Selecting such cols is safe but unasthetic
    int fromRow = 0, toRow = INT_MAX;
    constrainSelRect(fromRow, fromCol, toRow, toCol);
    if (toCol < fromCol ||  toRow < fromRow)
	return;
    selectCells(0, fromCol, INT_MAX, toCol, suppressRedraw);
}
    
void _SpreadsheetRec::unselect(Boolean suppressRedraw)
{
    if (m_entrySelStart != -1)
	selectText(-1, -1, suppressRedraw);
    if (m_selTop != -1)
	selectCells(-1, -1, -1, -1, suppressRedraw);
}

//
// Update the display for a change in text selection.
//
void _SpreadsheetRec::redisplayCellSel(int oldTop, int oldLeft, int oldBottom,
	int oldRight)
{
    int newLeft = m_selLeft;
    int newTop = m_selTop;
    int newRight = m_selRight;
    int newBottom = m_selBottom;

    // If the selections are the same, draw nothing
    if ((oldTop == newTop && oldLeft == newLeft && oldBottom == newBottom &&
	    oldRight == newRight) || (oldLeft == -1 && newLeft == -1))
    	return;
    
    // Update the tracked headings
    redisplayTrackedHeadings(oldTop, oldLeft, oldBottom, oldRight, m_selTop,
	    m_selLeft, m_selBottom, m_selRight);

    // If the old or new selection is unselected, just redisplay the
    // single area that is (was) selected and return
    if (oldLeft == -1) {
    	drawCells(newTop, newLeft, newBottom, newRight);
    	return;
    }
    if (newLeft == -1) {
    	drawCells(oldTop, oldLeft, oldBottom, oldRight);
    	return;
    }

    // If the selections are non-contiguous, do two separate updates
    // and return
    if (oldRight < newLeft || newRight < oldLeft || oldBottom < newTop
	    || newBottom < oldTop) {
    	drawCells(oldTop, oldLeft, oldBottom, oldRight);
    	drawCells(newTop, newLeft, newBottom, newRight);
	return;
    }

    // Here's where we should get fancy and try to display only those
    // cells which have actually changed.  The code for text selections
    // does this, but it's adapted from tested code.  The two dimensional
    // case is more difficult, so for the moment, I'm punting and redrawing
    // the union of the two rectangles.
    drawCells(min(oldTop, newTop), min(oldLeft, newLeft),
	    max(oldBottom, newBottom), max(oldRight, newRight));
}

//
// Update the display for a change in text selection.
//
void _SpreadsheetRec::redisplayTextSel(int oldStart, int oldEnd)
{
    int newStart = m_entrySelStart;
    int newEnd = m_entrySelEnd;

    // If the selections are the same, draw nothing
    if ((oldStart == newStart && oldEnd == newEnd) ||
    	    (oldStart == -1 && newStart == -1))
    	return;
	 
    // If the old or new selection is unselected, just redisplay the
    // single area that is (was) selected and return
    if (oldStart == -1) {
    	drawCell(m_entryRow, m_entryCol, newStart, newEnd);
    	return;
    }
    if (newStart == -1) {
    	drawCell(m_entryRow, m_entryCol, oldStart, oldEnd);
    	return;
    }
    
    // If the selections are non-contiguous, do two separate updates
    // and return
    if (oldEnd < newStart || newEnd < oldStart) {
	drawCell(m_entryRow, m_entryCol, oldStart, oldEnd);
	drawCell(m_entryRow, m_entryCol, newStart, newEnd);
	return;
    }
    
    // Otherwise, separate into 3 separate regions: ch1, and ch2 (the two
    // changed areas), and the unchanged area of their intersection,
    // and update only the changed area(s)
    int ch1Start = min(oldStart, newStart);
    int ch2End = max(oldEnd, newEnd);
    int ch1End = max(oldStart, newStart);
    int ch2Start = min(oldEnd, newEnd);
    if (ch1Start != ch1End)
    	drawCell(m_entryRow, m_entryCol, ch1Start, ch1End);
    if (ch2Start != ch2End)
    	drawCell(m_entryRow, m_entryCol, ch2Start, ch2End);
}

//
// Update tracked headings for a change in text selection or entry cell
// position (but it can only handle one such change at a time).
//
void _SpreadsheetRec::redisplayTrackedHeadings(int oldTop, int oldLeft,
	int oldBottom, int oldRight, int newTop, int newLeft, int newBottom,
	int newRight)
{
    // If the selections are the same, draw nothing
    if ((oldTop == newTop && oldLeft == newLeft && oldBottom == newBottom &&
	    oldRight == newRight) || (oldLeft == -1 && newLeft == -1))
    	return;
	 
    // If the old or new selection is unselected, just redisplay the
    // headings for the single area that is (was) selected and return
    if (oldLeft == -1) {
    	drawRowTrackers(newTop, newBottom);
	drawColTrackers(newLeft, newRight);
    	return;
    }
    if (newLeft == -1) {
    	drawRowTrackers(oldTop, oldBottom);
	drawColTrackers(oldLeft, oldRight);
    	return;
    }
    
    // If the row or column selections are non-contiguous, do two separate
    // updates. Otherwise, separate into 3 separate regions: ch1, and ch2 (the
    // two changed areas), and the unchanged area of their intersection, and
    // update only the changed area(s)
    if (oldBottom < newTop || newBottom < oldTop) {
	drawRowTrackers(oldTop, oldBottom);
	drawRowTrackers(newTop, newBottom);
    } else {
	int ch1Top = min(oldTop, newTop);
	int ch2Bottom = max(oldBottom, newBottom);
	int ch1Bottom = max(oldTop, newTop);
	int ch2Top = min(oldBottom, newBottom);
	if (ch1Top != ch1Bottom)
    	    drawRowTrackers(ch1Top, ch1Bottom);
	if (ch2Top != ch2Bottom)
    	    drawRowTrackers(ch2Top, ch2Bottom);
    }
    if (oldRight < newLeft || newRight < oldLeft) {
	drawColTrackers(oldLeft, oldRight);
	drawColTrackers(newLeft, newRight);
    } else {
	int ch1Left = min(oldLeft, newLeft);
	int ch2Right = max(oldRight, newRight);
	int ch1Right = max(oldLeft, newLeft);
	int ch2Left = min(oldRight, newRight);
	if (ch1Left != ch1Right)
    	    drawColTrackers(ch1Left, ch1Right);
	if (ch2Left != ch2Right)
    	    drawColTrackers(ch2Left, ch2Right);
    }
}

//
// Look for visible cells which contain the SH_TRACK_SELECTION style flag
// (meaning they want to track the selection and/or entry cell) in all
// columns from left to right (inclusive of right), and draw them.
//
void _SpreadsheetRec::drawColTrackers(int left, int right)
{
    // If right == INT_MAX, this is a row selection, and col trackers are not
    // activated.
    if (right == INT_MAX)
	return;
    
    int minScrollRow = clipMinVis(ROW, SCROLLING, 0, 0);
    int maxScrollRow = clipMaxVis(ROW, SCROLLING, INT_MAX, INT_MAX);
    int minScrollCol = max(left, clipMinVis(COL, SCROLLING, 0, 0));
    int maxScrollCol = min(right, clipMaxVis(COL, SCROLLING, INT_MAX, INT_MAX));
    int col;
    for (col = left; col < m_io->scrollCol(); col++) {
	int row;
	for (row = 0; row < m_io->scrollRow(); row++) {
	    SHStyleData style;
	    getStyle(row, col, &style);
	    if (style.flags & SH_TRACK_SELECTION)
		drawCell(row, col);
	}
   	for (row = minScrollRow; row <= maxScrollRow; row++) {
	    SHStyleData style;
	    getStyle(row, col, &style);
	    if (style.flags & SH_TRACK_SELECTION)
		drawCell(row, col);
	}
    }
    for (col = minScrollCol; col <= maxScrollCol; col++) {
	int row;
	for (row = 0; row < m_io->scrollRow(); row++) {
	    SHStyleData style;
	    getStyle(row, col, &style);
	    if (style.flags & SH_TRACK_SELECTION)
		drawCell(row, col);
	}
   	for (row = minScrollRow; row <= maxScrollRow; row++) {
	    SHStyleData style;
	    getStyle(row, col, &style);
	    if (style.flags & SH_TRACK_SELECTION)
		drawCell(row, col);
	}
    }
}

//
// Look for visible cells which contain the SH_TRACK_SELECTION style flag
// (meaning they want to track the selection and/or entry cell) in all
// rows from top to bottom (inclusive of bottom), and draw them.
//
void _SpreadsheetRec::drawRowTrackers(int top, int bottom)
{
    // If right == INT_MAX, this is a column selection, and row trackers are
    // not activated.
    if (bottom == INT_MAX)
	return;

    int minScrollCol = clipMinVis(COL, SCROLLING, 0, 0);
    int maxScrollCol = clipMaxVis(COL, SCROLLING, INT_MAX, INT_MAX);
    int minScrollRow = max(top, clipMinVis(ROW, SCROLLING, 0, 0));
    int maxScrollRow = min(bottom, clipMaxVis(ROW, SCROLLING, INT_MAX, INT_MAX));
    int row;
    for (row = top; row < m_io->scrollRow(); row++) {
	int col;
	for (col = 0; col < m_io->scrollCol(); col++) {
	    SHStyleData style;
	    getStyle(row, col, &style);
	    if (style.flags & SH_TRACK_SELECTION)
		drawCell(row, col);
	}
   	for (col = minScrollCol; col <= maxScrollCol; col++) {
	    SHStyleData style;
	    getStyle(row, col, &style);
	    if (style.flags & SH_TRACK_SELECTION)
		drawCell(row, col);
	}
    }
    for (row = minScrollRow; row <= maxScrollRow; row++) {
	int col;
	for (col = 0; col < m_io->scrollCol(); col++) {
	    SHStyleData style;
	    getStyle(row, col, &style);
	    if (style.flags & SH_TRACK_SELECTION)
		drawCell(row, col);
	}
   	for (col = minScrollCol; col <= maxScrollCol; col++) {
	    SHStyleData style;
	    getStyle(row, col, &style);
	    if (style.flags & SH_TRACK_SELECTION)
		drawCell(row, col);
	}
    }
}

//
// Get the text to draw in a given cell, either from the user-suplied routine
// or from the built-in heading mechanism.  cellOp and useSource are passed on
// to the fetch routine for descriminating whole-cell vs. text-part and
// expression source vs. value.
//
char *_SpreadsheetRec::getCellText(int row, int col, Boolean cellOp,
	Boolean useSource)
{
    
    // row 0 and column 0 are reserved for optional titles.
    if (row == 0 && col == 0)
	return SHStrDup("");
    if (row == 0) {
	if (m_io->colHeadingType == SH_HEADING_STRING_LIST) {
	    if (!m_io->colHeadings)
		return SHStrDup("");
	    return SHStrDup(m_io->colHeadings[col-1]);
	}
	return SHStrDup(makeTitle(col - m_io->colHeadingStart,
		m_io->colHeadingType));
    }
    if (col == 0) {
	if (m_io->rowHeadingType == SH_HEADING_STRING_LIST) {
	    if (!m_io->rowHeadings)
		return SHStrDup("");
	    return SHStrDup(m_io->rowHeadings[row-1]);
	}
	return SHStrDup(makeTitle(row - m_io->rowHeadingStart,
		m_io->rowHeadingType));
    }
    
    // If the spreadsheet is in text entry mode, use the buffer contents,
    // instead of the user's data.  I can't think of any cases where we would
    // do a cell fetch while in text entry mode.  If there are, they will
    // cause problems for SH_MIXED_MODE cells with stored graphics information.
    // Checking here will force such conflicts into the open.
    if (isEntryCell(row, col) && m_entryPos != -1 && !cellOp)
	return m_entryBuf.GetAll();
    
    // Get the contents by calling the user specified routine in the
    // interface class.  Note that the user's row/col coordinates
    // are off by one from the widget's
    char *string = m_io->FetchCellText(row-1, col-1, !useSource, cellOp);
    if (string == NULL)
	return SHStrDup("");
    return string;
}

//
// Call the user-supplied routine (StoreCellText) for setting new contents in
// for a cell.  undoType should be passed 0 (default) for the operation to be
// recorded for undo as an individual operation, -1 to skip undo recording, or
// a positive integer returned from UndoList::GetUndoGroupID() to record it
// with a group it with other undo operations.  multiCellID should be passed
// as a non-zero id number derived from M_nextMultiCellID if the operation
// is part of a multi-cell operation.  Returns false if user routine
// returned false, indicating that the spreadsheet should stop any multi-cell
// operations in progress.
//
// updated for custom text undo handling 8-16-04 VG
//
Boolean _SpreadsheetRec::setCellText(int row, int col, const char *text,
    	Boolean isCellOp, shStoreOpType opType, 
#ifdef NO_UNDO
    	int, const char *, int multiCellID)
#else
	int undoType, const char *undoLabel, int multiCellID)
#endif
{
    // Make sure it's ok to store in this cell
    if (row <= 0 || row >= m_io->nRows || col <= 0 || col >= m_io->nCols) {
	fprintf(stderr, "Invalid row/column to setCellText %d,%d vs %d,%d\n", 
             row, col ,m_io->nRows, m_io->nCols );
	return False;
    }
    SHStyleData style;
    getStyle(row, col, &style);
    if (style.flags & SH_READ_ONLY)
	return True;
    int toRow, toCol;
    if (m_io->checkOverlap(row, col, &toRow, &toCol))
	return True;
    
#ifndef NO_UNDO
    // Remember old contents for undo.  (gcc rejects char* = NULL ???)
    char *oldText = m_io->undoList == NULL || undoType == -1 ? (char *)NULL :
	    m_io->FetchCellText(row-1, col-1, False, True); 
#endif
    
    // Make the operation type and multiCellID available to the MultiCellOpID
    // and StoreOpType calls from the spreadsheet interface (information which
    // helps in presenting errors to users, added after interface was defined)
    m_multiCellIDForStore = multiCellID;
    m_storeOpType = opType;

    SHUndoEvent *undoEvent = NULL;
#ifndef NO_UNDO
    undoEvent = new SHUndoEvent( undoType, m_storeOpType, undoLabel );
#endif

    // Call StoreCellText in the interface class to set the data
    Boolean retVal;
    if (style.stringLimit != INT_MAX && strlen(text) > style.stringLimit) {
	char *tempText = SHStrDup(text);
	tempText[style.stringLimit] = '\0';
	retVal = m_io->StoreCellText(row-1, col-1, tempText, isCellOp, undoEvent);
	delete [] tempText;
    } else
    	retVal = m_io->StoreCellText(row-1, col-1, text, isCellOp, undoEvent);
    m_multiCellIDForStore = -1;
    m_storeOpType = SH_EXTERNAL_OP;
    if (!retVal) {
#ifndef NO_UNDO
        if (oldText) delete [] oldText;
#endif
        return False;
    }
    
#ifndef NO_UNDO
    // Record the operation for undo.  Note that StoreCellText is allowed to
    // store text different from what it is passed, even if isCellOp is true.
    // The only way to know for sure what was stored is to fetch it back with
    // FetchCellText.  Also, clear out any buffer entry undo operations since
    // there's now a real entry which can be used in its place.
    if (m_io->undoList != NULL && undoType != -1) {
        // if originally, we were supposed to do an undo record, then clear         
        // out the uncompleted text
	if (m_bufferUndoID != 0)
	    m_io->undoList->RemoveUndoItem(m_bufferUndoID);
	m_bufferUndoID = 0;
    }
    if (m_io->undoList != NULL && undoEvent && !undoEvent->IsDone()
        && undoEvent->GetGroupId() != -1) {
        // if we're still supposed to do an undo record, then do it. 
        char *newText = m_io->FetchCellText(row-1, col-1, False, True);
        if (strcmp(oldText, newText))
        {
            m_io->undoList->AddOp(new enterUndoOp(this, row, col, newText,
		oldText, undoEvent->GetGroupId(), undoEvent->GetLabel()));

        }
        delete [] newText;
    }
    if (oldText) delete [] oldText;
#endif
    if (undoEvent) {
        delete undoEvent;
    }
    return True;
}

#ifndef NO_UNDO

void enterUndoOp::CustomCtor() // called at the end of the constructor 8-18-04 VG
{
  if ( widget && widget->m_io ) widget->m_io->CustomUndoCtor ( this );
}

int enterUndoOp::CustomPreApply() // called at the beginning of Apply
{
  if ( widget && widget->m_io ) return widget->m_io->CustomUndoPreApply ( this );
  return 0;
}

void enterUndoOp::CustomPostApply() // called at the end of (successful) Apply
{
  if ( widget && widget->m_io ) widget->m_io->CustomUndoPostApply  ( this );
}

enterUndoOp::enterUndoOp(_SpreadsheetRec *w, int opRow, int opCol,
	const char *newText, const char *oldText, int undoGroupID,
	const char *undoLabel)
{
    SetTypeTag(UNDO_TAG_ENTER); 
    SetSize(sizeof(enterUndoOp) + (oldText == NULL ? 0 : strlen(oldText)) + 1);
    SetGroupID(undoGroupID);
    if (undoLabel == LABEL_WITH_CONTENT) {
	if (newText == NULL || newText[0] == '\0')
	    SetLabel("Clear");
	else {
	    char *lbl = new char [strlen(newText) + 3];
	    sprintf(lbl, "\"%s\"", newText);
	    if (strlen(newText) > MAX_UNDO_LABEL_LEN + 4)
		strcpy(&lbl[MAX_UNDO_LABEL_LEN], "...\"");
	    SetLabel(lbl);
	    delete [] lbl;
	}
    } else
	SetLabel(undoLabel);
    widget = w;
    row = opRow;
    col = opCol;
    checksum = ChecksumString(newText == NULL ? "" : newText);
    deletedText = SHStrDup(oldText);
    CustomCtor();
}

enterUndoOp::~enterUndoOp()
{
    delete [] deletedText;
}

void enterUndoOp::DebugDump ()
{
  fprintf ( stderr, "enterUndoOp 0x%tX, ", (uintptr_t)this ); // 32_to_64_porting
  fprintf ( stderr, "id=%d, ", GetGroupID()  );
  fprintf ( stderr, "ty=%d, ", GetTypeTag () ); 
  fprintf ( stderr, "lb=%s, ", GetLabel() ? GetLabel()  : "NULL" );
  fprintf ( stderr, "tx=%s, ",  deletedText? deletedText:"");
  fprintf ( stderr, "rc=%d,%d\n", row, col );
}

//
// Perform an undo operation
//
undoApplyResult enterUndoOp::Apply(UndoList*)
{
    if ( CustomPreApply() > 0 ) // custom undo, app support 8-18-04 VG
      return UNDO_ABORT;

    // Make sure the data matches what was put there when we recorded the
    // operation.  If not, something has changed and the whole undo list
    // is in question.  Returning UNDO_ABORT dumps the rest of the undo list.
    // Note that read only cells are exempt from checksum failure since they
    // will not be written (if a whole row is being copied/pasted/moved), and
    // might possibly be used for display of unrelated data independent of
    // user entry(the pattern map tool exemption).
    char *checkText = widget->m_io->FetchCellText(row-1, col-1, False, True);
    if (ChecksumString(checkText) != checksum) {
//	printf("cancelling undo for checksum mismatch\n");
	delete [] checkText;
	return widget->getStyleFlags(row, col) & SH_READ_ONLY ?
		UNDO_SUCCESS : UNDO_ABORT;
    }
    delete [] checkText;
    
    // Apply the operation by setting the cell text
    widget->setCellText(row, col, deletedText, True, SH_UNDO, GetGroupID(),
	    GetLabel());
    
    // If this is an individual operation or the first of a group, put the
    // entry cell here (and autoscroll to the position) to emphasize change.
    static int lastGroupID = 0;
    Boolean redrawn = False;
    if (GetGroupID() == 0 || GetGroupID() != lastGroupID)
	redrawn = widget->changeEntryCell(row, col, True, NULL, NULL);
    if (!redrawn)
    	widget->drawCell(row, col);
    lastGroupID = GetGroupID();
    XmProcessTraversal((Widget)widget, XmTRAVERSE_CURRENT);
    CustomPostApply (); // 8-19-04 VG
    return UNDO_SUCCESS;
}

bufferUndoOp::bufferUndoOp(_SpreadsheetRec *w, int opRow, int opCol,
	const char *oldText, int group)
{
    SetTypeTag(UNDO_TAG_BUFFER); 
    SetSize(sizeof(bufferUndoOp) + (oldText == NULL ? 0 : strlen(oldText)) + 1);
    SetLabel("Typing");
    SetGroupID(group);
    widget = w;
    row = opRow;
    col = opCol;
    deletedText = SHStrDup(oldText);
    CustomCtor();
}

void bufferUndoOp::DebugDump ()
{
  fprintf ( stderr, "bufferUndoOp 0x%tX, ", (uintptr_t)this ); // 32_to_64_porting
  fprintf ( stderr, "id=%d, ", GetGroupID() );
  fprintf ( stderr, "ty=%d, ", GetTypeTag() ); 
  fprintf ( stderr, "lb=%s, ", GetLabel() ? GetLabel()  : "NULL" );
  fprintf ( stderr, "tx=%s, ", deletedText? deletedText:"");
  fprintf ( stderr, "rc=%d,%d\n", row, col );
}

 
bufferUndoOp::~bufferUndoOp()
{
    delete [] deletedText;
}

void bufferUndoOp::CustomCtor() // called at the end of the constructor 8-18-04 VG
{
  if ( widget && widget->m_io ) widget->m_io->CustomUndoCtor ( this );
}

int bufferUndoOp::CustomPreApply() // called at the beginning of Apply
{
  if ( widget && widget->m_io ) return widget->m_io->CustomUndoPreApply ( this );
  return 0;
}

void bufferUndoOp::CustomPostApply() // called at the end of (successful) Apply
{
  if ( widget && widget->m_io ) widget->m_io->CustomUndoPostApply  ( this );
}

undoApplyResult bufferUndoOp::Apply(UndoList *undoList)
{
    if ( CustomPreApply() > 0 ) // custom undo, app support 8-18-04 VG
      return UNDO_ABORT;

    // Row == -1 means just check for a modified text buffer and clear it out.
    // This is not a real undo operation.  It's more of a "heads up, there may
    // be a modified text buffer".  If there is a modified text buffer, the
    // action is to dump it and go back to cell selection mode.  If there's
    // not, ignore the undo operation and go on to the next one (adding undo
    // labels, I've had to change the code to remove most of these extraneous
    // operations and their inappropriate labels, so most should be real).
    if (row == -1) {
        if (widget->m_entryPos == CELL_SELECT)
	    return UNDO_SKIP;
        widget->cancelEntry();
	XmProcessTraversal((Widget)widget, XmTRAVERSE_CURRENT);
    	return UNDO_SUCCESS;
    }
    
    if (widget->m_entryPos != CELL_SELECT)
	return UNDO_SKIP;

    // Modify the buffer only, not the saved data (no checksumming since this
    // isn't modifying any real data).
    widget->changeEntryCell(row, col, True, NULL, NULL);
    widget->m_entryBuf.SetAll(deletedText);
    widget->m_entryPos = strlen(deletedText);
    widget->drawCell(row, col);
    widget->updateCursorWindows();
    XmProcessTraversal((Widget)widget, XmTRAVERSE_CURRENT);
    
    // Record for redo/undo.
    undoList->AddOp(new bufferUndoOp(widget, -1,-1, NULL, GetGroupID()), False);
    CustomPostApply();
    return UNDO_SUCCESS;
}
#endif

//
// Generate an automatic title for a given index
//  
static const char *makeTitle(int index, int type)
{
    if (index <= 0 || type == SH_NO_HEADING)
	return "";
    
    static char string[15];
    if (type == SH_NUMBERED) {
	sprintf(string, "%d", index);
	return string;
    }
    
    // This silly algorithm works only up to 475,000, but
    // that should be sufficient.
    index -= 1;
    if (type != SH_SMALL_LETTERED && type != SH_CAP_LETTERED)
	fprintf(stderr, "Invalid automatic title type\n");
    char startLetter = (type == SH_SMALL_LETTERED ? 'a' : 'A');
    if (index < 26)
	sprintf(string, "%c", index + startLetter);
    else if (index < 702)
	sprintf(string, "%c%c", ((index / 26 - 1) % 26) + startLetter,
	    	(index % 26) + startLetter);
    else if (index < 18278)
	sprintf(string, "%c%c%c", (((index - 702)/ 676) % 26) + startLetter,
	    	((index / 26 - 1) % 26) + startLetter, (index % 26) + startLetter);
    else
	sprintf(string, "%c%c%c%c", (((index - 18278) / 17576) % 26) + startLetter,
		(((index - 702)/ 676) % 26) + startLetter,
		((index / 26 - 1) % 26) + startLetter, (index % 26) +
		startLetter);
    return string;
}

//
// Replace tabs and newlines in string with spaces.  Caller must free
// returned string
//
static char *cleanTabsAndNewlines(const char *string)
{
    char *cleanString = new char [strlen(string)+1];
    strcpy(cleanString, string);
    for (char *c = cleanString; *c != '\0'; c++)
	if (*c == '\t' || *c == '\n')
	    *c = ' ';
    return cleanString;
}
