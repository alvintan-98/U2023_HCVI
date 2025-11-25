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
// This file contains the action routines and basic editing functionality for
// the spreadsheet widget.  Part of class  _SpreadsheetRec declared in
// spreadsheetP.hxx.
//
#include <stdio.h>
#include <stdlib.h>
#include <Xm/Xm.h>
#include <Xm/XmP.h>
#include <Xm/RowColumn.h>
#include <Xm/Text.h>
#include <Xm/TextF.h>
#include <Xm/List.h>
#include "spreadsheetP.hxx"

static int hasKey(const char *key, String *args, Cardinal *nArgs);
static int startOfLine(const char *string, int pos);
static int endOfLine(const char *string, int pos);
static int startOfWord(const char *string, int pos);
static int endOfWord(const char *string, int pos);
static void makePosVisible(Widget list, int item_no);

inline int max(int a, int b) { return a >= b ? a : b; }
inline int min(int a, int b) { return a <= b ? a : b; }

//
// Process a (probably left) mouse click on the spreadsheet.  Accept focus and
// act according which cell was clicked and which mode the spreadsheet is in.
//
void _SpreadsheetRec::grabFocusAP(Widget w, XEvent *event, String *args,
	Cardinal *nArgs)
{
    XmProcessTraversal(w, XmTRAVERSE_CURRENT);
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
    if (sw->m_io == NULL)
	return;
    
    // Check if the click was on a row or column boundary, if so, record mouse-
    // down position information for dragging and check for double click which
    // means expand the colum to the right to fit the widest data in the column.
    XButtonEvent *e = (XButtonEvent *)event;
    Time lastBtnDown = sw->m_lastBtnDown;
    sw->m_lastBtnDown = e->time;
    int row, col;
    if (sw->inBoundaryDragRegion(e->x, e->y, &row, &col)) {
	if (e->time < lastBtnDown + XtGetMultiClickTime(XtDisplay(w)) &&
		col != -1) {
	    sw->expandColToFitData(col);
	    sw->m_dragState = NOT_CLICKED;
	    return;
	}
    	sw->m_btnDownX = e->x;
	sw->m_btnDownY = e->y;
	sw->m_anchorRow = row;
	sw->m_anchorCol = col;
	sw->m_dragState = row == -1 ? H_BOUNDARY_CLICK : V_BOUNDARY_CLICK;
	return;
    }
	
    // Find out in what row, col, and position the mouse was clicked.  If the
    // user clicked in a new cell (not the current entry cell) comit the
    // changes in the former entry cell, regardless of whether the new cell
    // is successfully made the entry cell.
    if (!sw->xyToCell(e->x, e->y, &row, &col))
	return;
    int pos = sw->xyToTextPos(e->x, e->y, CURSOR_POS);
    if (sw->m_entryRow != row || sw->m_entryCol != col)
	sw->changeEntryCell(row, col, False);
    
    // Indicate state for future events (drag, button-up), TEXT_CLICK means
    // the user clicked somewhere in the text entry cell, CELL_CLICK means
    // he clicked somewhere else.  
    // the proper initialization has been done for primary dragging and/or
    // multi-clicking.  Also record the timestamp for multi-click processing
    if (sw->m_entryPos == GRAPHICS_ENTRY) {
	sw->m_dragState = NOT_CLICKED;
    } else if (sw->m_entryPos == CELL_SELECT) {
	SHStyleData style;
   	sw->getStyle(row, col, &style);
	sw->m_dragState = style.flags & SH_ROW_HEADING_BEHAVIOR ?
		ROW_SEL_CLICK : (style.flags & SH_COL_HEADING_BEHAVIOR ?
		COL_SEL_CLICK : CELL_CLICK);
    } else { // text entry mode
	SHStyleData style;
   	sw->getStyle(row, col, &style);
	if (style.displayMode == SH_MIXED_MODE) {
	    int textLeft, textRight, textTop, textBottom;
	    sw->getCellTextData(row, col, NULL, NULL, NULL, NULL,
		    &textLeft, &textTop, &textRight, &textBottom);
	    if (e->x >= textLeft && e->x <= textRight && e->y >= textTop &&
		    e->y <= textBottom) {
		sw->m_dragState = TEXT_CLICK;
	    } else {
		if (sw->completeCellEntry())
		    sw->m_dragState = CELL_CLICK;
	    }
	} else
	    sw->m_dragState = TEXT_CLICK;
    }
    
    // If this is a graphics cell, pass on mouse down event
    if (sw->graphicsMouseEvent(event)) {
	sw->m_dragState = NOT_CLICKED;
	return;
    }
    
    // Check for possible multi-click sequence in progress
    if (sw->m_multiClickState != NO_CLICKS) {
	if (e->time < lastBtnDown + XtGetMultiClickTime(XtDisplay(w))) {
	    if (sw->m_dragState == TEXT_CLICK) {
    		if (sw->m_multiClickState == ONE_CLICK) {
		    sw->moveCursor(pos, args, nArgs, False);
    		    sw->selectWord();
		    return;
    		} else if (sw->m_multiClickState == TWO_CLICKS) {
		    sw->moveCursor(pos, args, nArgs, False);
    		    sw->selectLine();
    		    return;
    		} else if (sw->m_multiClickState > TWO_CLICKS)
    		    sw->m_multiClickState = NO_CLICKS;
	    }
	    if (sw->m_dragState == CELL_CLICK) {
		if (sw->m_multiClickState == ONE_CLICK) {
		    // double click on cell, go into entry mode
		    sw->beginEntryMode(pos);
		    sw->m_dragState = sw->m_entryPos >= 0 ?
			    TEXT_CLICK : NOT_CLICKED;
		    sw->m_multiClickState = NO_CLICKS;
		} else if (sw->m_multiClickState > TWO_CLICKS)
    		    sw->m_multiClickState = NO_CLICKS;
	    }
	} else
    	    sw->m_multiClickState = NO_CLICKS;
    }
    
    // Clear any existing selections
    sw->unselect();
    
    // Do the click action: If this is a text click, put cursor at the
    // clicked position.  If it's a row or column heading click, select the
    // clicked row or column.
    if (sw->m_dragState == TEXT_CLICK)
	sw->moveCursor(pos, args, nArgs, False);
    else if (sw->m_dragState == ROW_SEL_CLICK)
	sw->selectRows(row, row);
    else if (sw->m_dragState == COL_SEL_CLICK)
	sw->selectCols(col, col);
	// 148063 2014-0129 MEM added to so we know when the corner is clicked
	// this was needed for the site control
	else if (row == 0 && col == 0)
	{
	  sw->m_io->SelectCorner(row, col);
	}
    
    /* Record the site of the initial button press and the initial character
       position so subsequent motion events and clicking can decide when and
       where to begin a primary selection */
    sw->m_btnDownX = e->x;
    sw->m_btnDownY = e->y;
    sw->m_anchorRow = row;
    sw->m_anchorCol = col;
    sw->m_anchorPos = pos;
}

//
// Action called when widget gains keyboard focus
//
void _SpreadsheetRec::focusInAP(Widget w, XEvent *event, String *args,
	Cardinal *nArgs)
{
    // _XmPrimitiveFocusIn(w, event, args, nArgs); not available in Motif 2.0?
    XtCallActionProc(w, "PrimitiveFocusIn", event, args, *nArgs);
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
    if (sw->m_io == NULL)
	return;
    
    // If we're sharing a text entry field with another spreadsheet, take
    // ownership by setting userData field to us, and set the contents
    // of the widget to our entry field.
    if (sw->m_textEntryW != NULL) {
	XtVaSetValues(sw->m_textEntryW, XmNuserData, w, NULL);
	sw->updateEntryTextWidget();
    }

    // If the cursor blink timer is not already started, start it
    if (sw->m_cursorBlinkRate != 0 && sw->m_cursorBlinkProcID == 0) {
    	sw->m_cursorBlinkProcID = XtAppAddTimeOut(
    	    	XtWidgetToApplicationContext(w),
    		sw->m_cursorBlinkRate, cursorBlinkTimerProc, w);
    }
    
    // Redraw the entry cell whose highlight is hidden when we're not focused
    if (sw->m_entryRow != -1)
	sw->drawCell(sw->m_entryRow, sw->m_entryCol);
        
    // begin with cursor in drawn state
    sw->unblankCursor();

    // Call any registered focus-in callbacks
    XtCallCallbacks(w, spreadsheetNfocusCallback, event);
}

//
// Action called when widget loses keyboard focus
//
void _SpreadsheetRec::focusOutAP(Widget w, XEvent *event, String *args,
	Cardinal *nArgs)
{
    // _XmPrimitiveFocusOut(w, event, args, nArgs); not available in Motif 2.0?
    XtCallActionProc(w, "PrimitiveFocusOut", event, args, *nArgs);
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
    if (sw->m_io == NULL)
	return;
    
    // Remove the cursor blinking timer procedure
    if (sw->m_cursorBlinkProcID != 0)
    	XtRemoveTimeOut(sw->m_cursorBlinkProcID);
    sw->m_cursorBlinkProcID = 0;
    
    // Redraw the entry cell whose highlight is hidden when we're not focused
    if (sw->m_entryRow != -1)
	sw->drawCell(sw->m_entryRow, sw->m_entryCol);

    // Erase the cursor
    sw->blankCursor();

    // Call any registered focus-out callbacks
    XtCallCallbacks(w, spreadsheetNlosingFocusCallback, event);

    // Destroy Type Ahead text box list if it exist 
    // and if focus-out was not result of clicking on scroll bar.
    if(sw->m_taTextBoxData != NULL)
    { 
        if(!sw->m_taTextBoxData->scrollUsed)
            sw->popDownTATextBoxList(False);
        else
            sw->m_taTextBoxData->scrollUsed = False;
    }
}

//
// Insert key-event characters at the cursor or selection
//
void _SpreadsheetRec::selfInsertAP(Widget w, XEvent *event, String*, Cardinal*)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
    if (sw->m_io == NULL)
	return;

    // do nothing if we don't have an entry cell
    if (sw->m_entryRow == -1)
	return;
    
    // Insert the character the text, entering text entry mode if necessary.
    char chars[20];
    KeySym keysym;
    static XComposeStatus compose = {NULL, 0};
    int nChars = XLookupString((XKeyEvent *)event, chars, 19, &keysym,&compose);
    if (nChars == 0)
    	return;
    sw->cancelDrag();
    chars[nChars] = '\0';
    if (sw->m_entryPos == CELL_SELECT)
    	sw->beginEntryMode();
    if (sw->m_entryPos >= 0)
    	sw->insertAtCursor(chars);
    else
	sw->graphicsKeyEvent(event, chars);
}

//
// Insert a string at the cursor or selection.  This is usually not bound to a
// key by default.  The Motif text widget defines a similar action, which I've
// found useful for testing.  It also has some value for end users who can use
// it to add functionality at runtime, like "hot keys" for commonly used strings
//
void _SpreadsheetRec::insertStringAP(Widget w, XEvent*, String *args,
	Cardinal *nArgs)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
    if (sw->m_io == NULL)
	return;

    // do nothing if we don't have an entry cell, or there's nothing to insert
    if (sw->m_entryRow == -1 || *nArgs == 0 || args[0][0] == '\0')
	return;
    
    // Insert the character the text, entering text entry mode if necessary.
    sw->cancelDrag();
    if (sw->m_entryPos == CELL_SELECT)
    	sw->beginEntryMode();
    if (sw->m_entryPos >= 0)
    	sw->insertAtCursor(args[0]);
}

//
// Delete the character before the cursor
//
void _SpreadsheetRec::deletePreviousCharacterAP(Widget w, XEvent* event, String*,
	Cardinal*)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
    if (sw->m_io == NULL)
	return;
    sw->cancelDrag();
    
    // If there's a cell selection delete that (cells or text)
    if (sw->m_selTop != -1 || sw->m_entrySelStart != -1) {
	sw->deleteSelected();
    if(sw->m_taTextBoxData != NULL)
    {
        // Update Type Ahead text box list if it is created.
        sw->popUpTATextBoxList(sw->m_entryRow, sw->m_entryCol, event, True);
    }
	return;
    }
    
    // if we're in cell selection mode and there's an entry cell, clear it
    if (sw->m_entryRow != -1 && sw->m_entryPos == CELL_SELECT) {
        // changed functionality here for SPR 97500 2/3/2004 MEM
        // fixes problem with entering a cell, pressing backspace,
        // this function would then send the empty string to setCellText.
        // Now, it clears the display buffer only which is now correct
        sw->m_entryPos = 0; // enter text entry mode
        sw->selectText(0, sw->m_entryBuf.Length(), True);
        sw->insertAtCursor("");
        if(sw->m_taTextBoxData != NULL)
        {
            // Update Type Ahead text box list if it is created.
            sw->popUpTATextBoxList(sw->m_entryRow, sw->m_entryCol, event, True);
        }
	return;
    }
    // Delete the character before the cursor.  Do nothing if the cursor is
    // at the beginning of the cell text.  replace will (hopefully) do the
    // necessary cursor redrawing.
    if (sw->m_entryPos < 0)
	return;
    if (sw->m_entryPos == 0)
	return;
    sw->replace(sw->m_entryPos-1, sw->m_entryPos, "");
    if(sw->m_taTextBoxData != NULL)
    {
        // Update Type Ahead text box list if it is created.
        sw->popUpTATextBoxList(sw->m_entryRow, sw->m_entryCol, event, True);
    }
}

//
// Delete the character before the cursor
//
void _SpreadsheetRec::deleteNextCharacterAP(Widget w, XEvent* event, String*,
	Cardinal*)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
    if (sw->m_io == NULL)
	return;
    sw->cancelDrag();
    
    // If there's a cell selection delete that (cells or text)
    if (sw->m_selTop != -1 || sw->m_entrySelStart != -1) {
	sw->deleteSelected();
    if(sw->m_taTextBoxData != NULL)
    {
        // Update Type Ahead text box list if it is created.
        sw->popUpTATextBoxList(sw->m_entryRow, sw->m_entryCol, event, True);
    }
	return;
    }
    
    // if we're in cell selection mode and there's an entry cell, clear it
    if (sw->m_entryRow != -1 && sw->m_entryPos == CELL_SELECT) {
        // changed functionality here for SPR 97500 2/3/2004 MEM
        // fixes problem with entering a cell, pressing delete,
        // this function would then send the empty string to setCellText.
        // Now, it clears the display buffer only which is now correct
        sw->m_entryPos = 0; // enter text entry mode
        sw->selectText(0, sw->m_entryBuf.Length(), True);
        sw->insertAtCursor("");
        if(sw->m_taTextBoxData != NULL)
        {
            // Update Type Ahead text box list if it is created.
            sw->popUpTATextBoxList(sw->m_entryRow, sw->m_entryCol, event, True);
        }
	return;
    }
	
    
    // Delete the character after the cursor.  Do nothing if the cursor is
    // at the beginning end of the cell text.  replace will (hopefully) do the
    // necessary cursor redrawing. 

    // 104610 11-02-2005 MEM
    // was || sw->m_entryPos >= sw->m_io->nCols-1 but that doesn't work    
    if (sw->m_entryPos < 0 || sw->m_entryPos >= sw->m_entryBuf.Length())
	return;
    sw->replace(sw->m_entryPos, sw->m_entryPos+1, "");
    if(sw->m_taTextBoxData != NULL)
    {
        // Update Type Ahead text box list if it is created.
        sw->popUpTATextBoxList(sw->m_entryRow, sw->m_entryCol, event, True);
    }
}

//
// Move the entry cell up one cell
//
void _SpreadsheetRec::processUpAP(Widget w, XEvent*, String *args,
	Cardinal *nArgs)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
    sw->cancelDrag();

	// If Type Ahead text box list is created, managed and there is any item selected
    // move selection up and make it visible if necessary.
    if(sw->m_taTextBoxData != NULL && XtIsManaged(XtParent(sw->m_taTextBoxData->list)))
    {
        int i = 0, selCount = 0;
        int *pos = 0;

        if (XmListGetSelectedPos(sw->m_taTextBoxData->list, &pos, &selCount)) 
        {
            if(pos[0] != 1)
            {
                XmListSelectPos(sw->m_taTextBoxData->list, pos[0] - 1, False);
                makePosVisible(sw->m_taTextBoxData->list, pos[0] - 1);
            }

            XtFree((char*)pos);           
        }

        return; 
    }
    
    sw->moveEntryCellUp(args, nArgs);
}

//
// Move the entry cell down one cell
//
void _SpreadsheetRec::processDownAP(Widget w, XEvent*, String *args,
	Cardinal *nArgs)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
    sw->cancelDrag();

	// If Type Ahead text box list is created, managed and there is any item selected
    // move selection down and make it visible if necessary.
    if(sw->m_taTextBoxData != NULL && XtIsManaged(XtParent(sw->m_taTextBoxData->list)))
    {
        int i = 0, selCount = 0, itemCount = 0;
        int *pos = 0;

        XtVaGetValues(sw->m_taTextBoxData->list, XmNitemCount, &itemCount, NULL);
        if (XmListGetSelectedPos(sw->m_taTextBoxData->list, &pos, &selCount)) 
        {    
            if(pos[0] != itemCount)
            {         
                XmListSelectPos(sw->m_taTextBoxData->list, pos[0] + 1, False);
                makePosVisible(sw->m_taTextBoxData->list, pos[0] + 1);
            }
            XtFree((char*)pos);
        }
        else
        {
            XmListSelectPos(sw->m_taTextBoxData->list, 1, False);
        }

        return; 
    }

    sw->moveEntryCellDown(args, nArgs);
}

//
// In cell selection mode, move the entry cell right one cell.  In text
// mode, move the text cursor right one character.
//
void _SpreadsheetRec::processRightAP(Widget w, XEvent*, String *args,
	Cardinal *nArgs)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
    sw->cancelDrag();
    
    if (sw->m_io == NULL || sw->m_entryRow == -1)
	return;
    
    if (sw->m_entryPos < 0)
	sw->moveEntryCellRight(args, nArgs);
    else
	sw->moveCursor(sw->m_entryPos+1, args, nArgs, False);
}

//
// In cell selection mode, move the entry cell left one cell.  In text
// mode, move the text cursor left one character.
//
void _SpreadsheetRec::processLeftAP(Widget w, XEvent*, String *args,
	Cardinal *nArgs)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
    sw->cancelDrag();
    
    if (sw->m_io == NULL || sw->m_entryRow == -1)
	return;
    
    if (sw->m_entryPos < 0)
	sw->moveEntryCellLeft(args, nArgs);
    else
	sw->moveCursor(sw->m_entryPos-1, args, nArgs, False);
}

//
// Complete the current entry and move the entry cell down one cell,
// regardless of mode.  Accepts "reverse" keyword for binding to shift+return,
// which moves the entry cell up rather than down.
//
void _SpreadsheetRec::processReturnAP(Widget w, XEvent*, String *args,
	Cardinal *nArgs)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
    sw->cancelDrag();
    
    if (sw->m_io == NULL || sw->m_entryRow == -1)
	return;

    if(sw->m_taTextBoxData != NULL)
    {
        sw->popDownTATextBoxList(True);
    }

    // Move the entry cell down (or up in the "reverse" case)
    if (hasKey("reverse", args, nArgs))
	sw->moveEntryCellUp();
    else
	sw->moveEntryCellDown();
}

//
// Complete the current entry and move the entry cell right one cell,
// regardless of mode.  Accepts "reverse" keyword for binding to shift+tab,
// which moves the entry cell left rather than right.
//
void _SpreadsheetRec::processTabAP(Widget w, XEvent*, String *args,
	Cardinal *nArgs)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
    sw->cancelDrag();
    if (sw->m_io == NULL || sw->m_entryRow == -1)
	return;

    // Move the entry cell right (or left in the "reverse" case)
    if (hasKey("reverse", args, nArgs))
	sw->moveEntryCellLeft();
    else
	sw->moveEntryCellRight();
}

//
// Delete from the cursor position to the beginning of a word
//
void _SpreadsheetRec::deletePreviousWordAP(Widget w, XEvent*, String*,Cardinal*)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
    sw->cancelDrag();
    if (sw->m_io == NULL || sw->m_entryPos < 0)
	return;
    
    // Delete selection if one exists
    if (sw->deletePendingSelection())
    	return;
	
    // Do nothing if already at the start of the cell
    if (sw->m_entryPos == 0)
	return;
    
    // Delete to the start of the word
    char *string = sw->m_entryBuf.GetAll();
    int wordStart = sw->m_entryPos;
    while (wordStart > 0 && strchr(" \t\n", string[wordStart-1]) != NULL)
    	wordStart--;
    wordStart = startOfWord(string, wordStart);
    delete [] string;
    sw->replace(wordStart, sw->m_entryPos, "");
}

//
// Delete from the cursor position to the beginning of the line
//
void _SpreadsheetRec::deleteToStartOfLineAP(Widget w, XEvent*, String*,
	Cardinal*)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
    sw->cancelDrag();
    if (sw->m_io == NULL || sw->m_entryPos < 0)
	return;
    
    // Delete selection if one exists
    if (sw->deletePendingSelection())
    	return;
	
    // Do nothing if already at the start of the cell
    if (sw->m_entryPos == 0)
	return;
    
    // Delete to the start of the line
    char *string = sw->m_entryBuf.GetAll();
    int lineStart = sw->m_entryPos;
    lineStart = startOfLine(string, lineStart);
    delete [] string;
    sw->replace(lineStart, sw->m_entryPos, "");
}

//
// Delete from the cursor position to the end of the line
//
void _SpreadsheetRec::deleteToEndOfLineAP(Widget w, XEvent*, String*, Cardinal*)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
    sw->cancelDrag();
    if (sw->m_io == NULL || sw->m_entryPos < 0)
	return;
    
    // Delete selection if one exists
    if (sw->deletePendingSelection())
    	return;
   
    // Delete to the end of the line
    char *string = sw->m_entryBuf.GetAll();
    int lineEnd = string[sw->m_entryPos] == '\n' ? sw->m_entryPos + 1 :
	    endOfLine(string, sw->m_entryPos);
    delete [] string;
    sw->replace(sw->m_entryPos, lineEnd, "");
}

//
// Move the cursor forward by one word
//
void _SpreadsheetRec::forwardWordAP(Widget w, XEvent*, String *args,
	Cardinal *nArgs)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
    sw->cancelDrag();
    if (sw->m_io == NULL || sw->m_entryPos < 0)
	return;
    char *string = sw->m_entryBuf.GetAll();
    int wordEnd = sw->m_entryPos;
    while (strchr(" \t\n", string[wordEnd]) != NULL && string[wordEnd] != '\0')
    	wordEnd++;
    wordEnd = endOfWord(string, wordEnd);
    delete [] string;
    sw->moveCursor(wordEnd, args, nArgs, False);   
}

//
// Move the cursor backward by one word
//
void _SpreadsheetRec::backwardWordAP(Widget w, XEvent*, String *args,
	Cardinal *nArgs)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
    sw->cancelDrag();
    if (sw->m_io == NULL || sw->m_entryPos < 0)
	return;
    char *string = sw->m_entryBuf.GetAll();
    int wordStart = sw->m_entryPos;
    while (wordStart > 0 && strchr(" \t\n", string[wordStart-1]) != NULL)
    	wordStart--;
    wordStart = startOfWord(string, wordStart);
    delete [] string;
    sw->moveCursor(wordStart, args, nArgs, False);   
}

//
// Move the cursor to the beginning of the current line (text entry mode), or
// to the farthest left selectable cell of the spreadsheet (cell selection mode)
//
void _SpreadsheetRec::bolOrLeftCellAP(Widget w, XEvent*,
	String *args, Cardinal *nArgs)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
    sw->cancelDrag();
    
    if (sw->m_io == NULL || sw->m_entryRow == -1)
	return;
    
    if (sw->m_entryPos < 0) {
        // save a copy of what gets overlapped here. we'll need it in case we have to 
        // wrap on a spanned row in which case m_entryRow != refToRow.
        int toRow, toCol, refToRow, refToCol, overRow;
        sw->m_io->checkOverlap(sw->m_entryRow, sw->m_entryCol, &refToRow, &refToCol);  // once for the referenceToRow for current cell
        sw->m_io->checkOverlap(sw->m_entryRow, 1, &toRow, &toCol, &overRow, &refToCol);// once for the bounds where we're going next
    
        int newCol = 1;
        int newRow = sw->m_entryRow;
        Boolean found = False;

        // look across the row at least once
        while (!found && newRow < sw->m_io->nRows && newRow <= refToRow)
        {
            while(newCol <= sw->m_io->nCols - 1 && newCol < sw->m_entryCol)
            {
                if (!sw->hiddenCol(newCol) && !(sw->getStyleFlags(newRow, newCol) & SH_READ_ONLY))
                {
                    found = True;  // so I can break out of the rows
                    break;
                }
            	sw->m_io->checkOverlap(newRow, newCol, &toRow, &toCol);
                newCol = toCol + 1;
            }

            // realistically, we know we overlap if the refToRow != newRow. But I don't want a coding
            // error where we only check for != and suddenly newRow > refToRow and we never stop.
            if(!found && newRow <= refToRow)
            {
                newRow++; // try another row
                newCol = 1;
            }
        } 

        if(found)
        {
            sw->changeEntryCell(newRow, newCol, True, args, nArgs);
        }
    } else {
	char *string = sw->m_entryBuf.GetAll();
	int lineStart = sw->m_entryPos;
	lineStart = startOfLine(string, lineStart);
	delete [] string;
	sw->moveCursor(lineStart, args, nArgs, False);
    }
}

//
// Move the cursor to the end of the current line (text entry mode), or to the
// farthest right selectable cell of the spreadsheet (cell selection mode)
//
void _SpreadsheetRec::eolOrRightCellAP(Widget w, XEvent*,
	String *args, Cardinal *nArgs)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
    Boolean found = False;
    sw->cancelDrag();
    if (sw->m_io == NULL || sw->m_entryRow == -1)
	return;
    
    if (sw->m_entryPos < 0) {
        int rightCol, overRow, toRow, toCol, refToRow, refToCol;

        // save a copy of where we are now and what is overlapped as a reference
        sw->m_io->checkOverlap(sw->m_entryRow, sw->m_entryCol, &refToRow, &refToCol);  // once for the referenceToRow for current cell
        sw->m_io->checkOverlap(refToRow, sw->m_io->nCols-1, &toRow, &toCol, &overRow, &rightCol);// once for the bounds where we're going next

        // starting position is (newRow, rightCol)
        int newRow = refToRow;

         // look across the row at least once
        while (!found && newRow >= sw->m_entryRow && newRow < sw->m_io->nRows)
        {
            while (rightCol > 1 )
            {
                if (!sw->hiddenCol(rightCol) && !(sw->getStyleFlags(newRow, rightCol) & SH_READ_ONLY))
                {
                    found = True; // so I can break out of the rows
                    break;
                }
                sw->m_io->checkOverlap(newRow, rightCol-1, &toRow, &toCol, &overRow, &rightCol);
                if (sw->hiddenCol(rightCol))
                    return;  // can't find non-hidden cols before
            }
            // realistically, we know we overlap if the refToRow != newRow. But I don't want a coding
            // error where we only check for != and suddenly newRow > refToRow and we never stop.
            if(!found && newRow >=  sw->m_entryRow)
            {
                newRow--; // try another row            
                rightCol = sw->m_io->nCols-1;// reset the column.
            }
        } 

        if(found)
        {        
            sw->changeEntryCell(newRow, rightCol, True, args, nArgs);
        }
    } else {
    	char *string = sw->m_entryBuf.GetAll();
	sw->moveCursor(endOfLine(string, sw->m_entryPos), args, nArgs, False);
	delete [] string;
    }
}

//
// Move the cursor to the beginning of the cell text (text entry mode), or to
// the topmost selectable cell of the spreadsheet (cell selection mode).
//
void _SpreadsheetRec::cellStartOrTopCellAP(Widget w, XEvent*,
	String *args, Cardinal *nArgs)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
    sw->cancelDrag();
    if (sw->m_io == NULL || sw->m_entryRow == -1)
	return;
    
    if (sw->m_entryPos < 0) {
	int topRow = 1;
	int toCol = sw->m_entryCol, toRow;
	while (topRow < sw->m_io->nRows && (sw->hiddenRow(topRow) ||
	    	sw->getStyleFlags(topRow, sw->m_entryCol) & SH_READ_ONLY)) {
	    sw->m_io->checkOverlap(topRow, sw->m_entryCol, &toRow, &toCol);
	    topRow = toRow + 1;
	}
	sw->changeEntryCell(topRow, toCol, True, args, nArgs);
    } else
	sw->moveCursor(0, args, nArgs, False);
}

//
// Move the cursor to the end of the cell text (text entry mode), or to
// the bottommost selectable cell of the spreadsheet (cell selection mode).
//
void _SpreadsheetRec::cellEndOrBottomCellAP(Widget w, XEvent*,
	String *args, Cardinal *nArgs)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
    sw->cancelDrag();
    if (sw->m_io == NULL || sw->m_entryRow == -1)
	return;
    
    if (sw->m_entryPos < 0) {
	int bottomRow, overCol, toRow, toCol;
	sw->m_io->checkOverlap(sw->m_io->nRows-1, sw->m_entryCol, &toRow,
		&toCol, &bottomRow, &overCol);
	while (bottomRow > 1 && (sw->hiddenRow(bottomRow) ||
		sw->getStyleFlags(bottomRow, overCol) & SH_READ_ONLY))
	    sw->m_io->checkOverlap(bottomRow-1, sw->m_entryCol, &toRow,
		&toCol, &bottomRow, &overCol);
	sw->changeEntryCell(bottomRow, overCol, True, args, nArgs);
    } else
	sw->moveCursor(sw->m_entryBuf.Length(), args, nArgs, False);
}

//
// Scroll down one page (such that the bottommost fully visible scrolling row
// is now positioned at the top of the scrolling region of the spreadsheet.
//
void _SpreadsheetRec::pageDownAP(Widget w, XEvent*, String*, Cardinal*)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
    sw->cancelDrag();
    if (sw->m_io == NULL)
	return;
    sw->pageDown();
}
void _SpreadsheetRec::pageDown()
{
    // Add height of scrollable region minus about 1.4 standard row heights to
    // the current scroll position, to ensure that the currently visible bottom
    // row will probably end up at the top.
    int startScrollPos = m_io->scrollRow() == 0 ?
	    primitive.highlight_thickness + primitive.shadow_thickness :
	    m_rowBoundaries[m_io->scrollRow()-1];
    int scrollRegionHeight = core.height - primitive.highlight_thickness -
	    primitive.shadow_thickness - startScrollPos;
    int stdRowHeight = 2*getMarginWidth() + 2*m_highlightWidth + 1 +
	    m_fontStruct->ascent + m_fontStruct->descent;
    int scrollTo = m_vScrollOffset + scrollRegionHeight -
	    stdRowHeight * 14 / 10;
	
    // Round it to the nearest jump-scroll detent (even if we're smooth
    // scrolling), which will usually be a whole row boundary
    scrollTo = jumpScrollIndexToScrollOffset(
	    scrollOffsetToJumpScrollIndex(scrollTo));
    
    // Scroll there
    scrollVertically(scrollTo);
}

//
// Scroll down right page (such that the rightmost fully visible scrolling
// column is now positioned at the left of the scrolling region of the
// spreadsheet.
//
void _SpreadsheetRec::pageRightAP(Widget w, XEvent*, String*, Cardinal*)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
    sw->cancelDrag();
    if (sw->m_io == NULL)
	return;
    sw->pageRight();
}
void _SpreadsheetRec::pageRight()
{
    int rightCol = clipMaxVis(COL, SCROLLING, INT_MAX, INT_MAX);
    if (rightCol <= 2) {
	scrollHorizontally(INT_MAX);
	return;
    }
    scrollHorizontally(colToScrollOffset(rightCol));
}

//
// Scroll up one page (such that the topmost fully visible scrolling row
// is now positioned at the bottom of the scrolling region of the spreadsheet.
//
void _SpreadsheetRec::pageUpAP(Widget w, XEvent*, String*, Cardinal*)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
    sw->cancelDrag();
    if (sw->m_io == NULL)
	return;
    sw->pageUp();
}
void _SpreadsheetRec::pageUp()
{
    // Subtract height of scrollable area minus about .6 standard row height
    // from the current scroll position (best guess at getting the bottom
    // visible line at the top and also to match pageDown behavior)
    int startScrollPos = m_io->scrollRow() == 0 ?
	    primitive.highlight_thickness + primitive.shadow_thickness :
	    m_rowBoundaries[m_io->scrollRow()-1];
    int scrollRegionHeight = core.height - primitive.highlight_thickness -
	    primitive.shadow_thickness - startScrollPos;
    int stdRowHeight = 2*getMarginWidth() + 2*m_highlightWidth + 1 +
	    m_fontStruct->ascent + m_fontStruct->descent;
    int scrollTo = m_vScrollOffset -
	    (scrollRegionHeight - stdRowHeight * 6 / 10);
	
    // Round it to the nearest jump-scroll detent (even if we're smooth
    // scrolling), which will usually be a whole row boundary
    scrollTo = jumpScrollIndexToScrollOffset(
	    scrollOffsetToJumpScrollIndex(scrollTo));
    
    // Scroll there
    scrollVertically(scrollTo);
}

//
// Scroll left one page (such that the leftmost fully visible scrolling column
// is now positioned at the right of the scrolling region of the spreadsheet.
//
void _SpreadsheetRec::pageLeftAP(Widget w, XEvent*, String*, Cardinal*)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
    sw->cancelDrag();
    if (sw->m_io == NULL)
	return;
    sw->pageLeft();
}
void _SpreadsheetRec::pageLeft()
{
    int leftCol = clipMinVis(COL, SCROLLING, 0, 0);
    int startScrollPos = m_io->scrollCol() == 0 ?
	    primitive.highlight_thickness + primitive.shadow_thickness :
	    m_colBoundaries[m_io->scrollCol()-1];
    int scrollRegionWidth = core.width - primitive.highlight_thickness -
	    primitive.shadow_thickness - startScrollPos;
    int newLeftCol = leftCol - 1;
    for (; newLeftCol >= m_io->scrollCol(); newLeftCol--)
	if (m_colBoundaries[leftCol] - m_colBoundaries[newLeftCol-1] >=
		scrollRegionWidth - 1)
	    break;
    scrollHorizontally(colToScrollOffset(newLeftCol));
}

void _SpreadsheetRec::selectAllAP(Widget w, XEvent*, String*, Cardinal*)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
    sw->cancelDrag();
    if (sw->m_io == NULL)
	return;
    sw->selectCells(1, 1, sw->m_io->nRows-1, sw->m_io->nCols-1);
}

void _SpreadsheetRec::deselectAllAP(Widget w, XEvent*, String*, Cardinal*)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
    sw->cancelDrag();
    if (sw->m_io == NULL)
	return;
    sw->unselect();
}

//
// Extend the selection (text or cell) to click location
//
void _SpreadsheetRec::extendStartAP(Widget w, XEvent *event, String*, Cardinal*)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
    if (sw->m_io == NULL)
	return;
    
    // Check the user-written-graphics event handler, first
    if (sw->graphicsMouseEvent(event))
	return;
    
    sw->extendStart(event);
}

//
// Ctl + Left Mouse Btn
//
void _SpreadsheetRec::processCtrlBtn1AP(Widget w, XEvent *event, String*, Cardinal*)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
    if (sw->m_io == NULL)
        return;
    
    // Check the user-written-graphics event handler, first
    if (sw->graphicsMouseEvent(event))
        return;
    
    // Find out where the pointer was clicked.
    int row, col;
    XButtonEvent *e = (XButtonEvent *)event;
    if (sw->xyToCell(e->x, e->y, &row, &col))
    {
        sw->m_io->CtrlMouseLEvent(row - 1, col - 1, event);
    }
}

//
// Adjust the selection to track the moving mouse
//
void _SpreadsheetRec::dragAdjustAP(Widget w, XEvent *event, String*, Cardinal*)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
    if (sw->m_io == NULL)
	return;

    // Call the user-written-graphics event handler if this is a user-graphics
    // cell.  It will return true if it took the event...
    if (sw->graphicsMouseEvent(event))
	return;
    
    sw->dragAdjust(event);
}

//
// Finish a (left mouse) click or drag operation
//
void _SpreadsheetRec::dragEndAP(Widget w, XEvent *event, String*, Cardinal*)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
    if (sw->m_io == NULL)
	return;
    sw->dragEnd(event);
    sw->graphicsMouseEvent(event);
}

//
// Cancel a drag operation in progress
//
void _SpreadsheetRec::processCancelAP(Widget w, XEvent*, String*, Cardinal*)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)w;

    if(sw->m_taTextBoxData != NULL)
    {
        return;
    }
    sw->cancelDrag();
    sw->cancelEntry();
}

//
// Paste the clipboard at the current cursor position or selection
//
void _SpreadsheetRec::pasteClipboardAP(Widget w, XEvent*, String*, Cardinal*)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
    if (sw->m_io == NULL)
	return;
    sw->pasteFromClipboard();
}

//
// Copy the current selection to the clipboard
//
void _SpreadsheetRec::copyClipboardAP(Widget w, XEvent*, String*, Cardinal*)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
    if (sw->m_io == NULL)
	return;
    sw->copyToClipboard();
}

//
// Copy the current selection to the clipboard and then delete
//
void _SpreadsheetRec::cutClipboardAP(Widget w, XEvent*, String*, Cardinal*)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
    if (sw->m_io == NULL)
	return;
    sw->cutToClipboard();
}

//
// If the mouse was clicked on a cell with row or col heading behavior,
// record for a row or column drag, if mouse movement follows.
//
void _SpreadsheetRec::beginRowColDragAP(Widget w, XEvent *event, String*,
	Cardinal*)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
    if (sw->m_io == NULL)
	return;

    // Pass on the event if this is a user-graphics cell
    if (sw->graphicsMouseEvent(event))
	return;
    
    sw->beginRowOrColDrag(event);
}

//
// Move the cursor or entry cell to the clicked location, and insert the
// primary selection, unless this is the end of a row/column drag operation,
// in which case, do the drag.  This functionality is intertwined, because
// the translation table only knows this as a button-up event, but not the
// surrounding context.  This would probably be more properly called "Btn2UpAP",
// except that it is still possible to rebind all of the button2 functionality
// onto other buttons.
//
void _SpreadsheetRec::copyToOrEndDragAP(Widget w, XEvent *event,
	String *args, Cardinal *nArgs)
{
    int ds = ((SpreadsheetWidget)w)->m_dragState;
    if (ds == ROW_MOVE_DRAG || ds == COL_MOVE_DRAG)
	endDragMoveAP(w, event, args, nArgs);
    else
	copyToAP(w, event, args, nArgs);
}

//
// If this is the end of a row/column drag operation, complete the operation
// moving the requested rows to their requested destination.
//
void _SpreadsheetRec::endDragMoveAP(Widget w, XEvent*, String*, Cardinal*)
{
    ((SpreadsheetWidget)w)->endDragMove();
}

//
// Move the cursor or entry cell to the clicked location, and insert the
// primary selection.  If you are using this action, you may be unwittingly
// disabling row/col move dragging, since it usually shares button-up
// responsibility with endDragMoveAP, via copyToOrEndDragAP.
//
void _SpreadsheetRec::copyToAP(Widget w, XEvent *event, String*, Cardinal*)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
    sw->cancelDrag();
    if (sw->m_io == NULL)
	return;

    // Pass on the event if this is a user-graphics cell
    if (sw->graphicsMouseEvent(event))
	return;
    
    sw->copyTo(event);
}

//
// Move the cursor to the clicked location, insert the primary selection,
// and delete the original selection from it's source (possibly in another
// application).
//
void _SpreadsheetRec::moveToAP(Widget w, XEvent *event, String*, Cardinal*)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
    if (sw->m_io == NULL)
	return;

    // Pass on the event if this is a user-graphics cell
    if (sw->graphicsMouseEvent(event))
	return;
    
    sw->moveTo(event);
}

//
// Hide selected rows or columns.  Note that the selection must explicitly be
// a row or column selection (a plain one would be ambiguous as to whether the
// user meant row or column).
//
void _SpreadsheetRec::hideAP(Widget w, XEvent*, String*, Cardinal*)
{
    ((SpreadsheetWidget)w)->hideSelected();
}

//
// Show selected hidden rows or columns, and those adjacent to selected
// rows or columns.
//
void _SpreadsheetRec::showHiddenAP(Widget w, XEvent*, String*, Cardinal*)
{
    ((SpreadsheetWidget)w)->showHidden();
}

//
// Pass un-processed mouse events on to customized event handling defined in
// the interface object
//
void _SpreadsheetRec::graphicsMouseEventAP(Widget w, XEvent *event, String*,
	Cardinal*)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
    if (sw->m_io == NULL)
	return;
    sw->graphicsMouseEvent(event);
}

//
// Pass un-processed keyboard events (really, just KeyRelease, since
// self_insert is usually bound to take all remaining KeyPress events)
// on to customized event handling defined in the interface object
//
void _SpreadsheetRec::graphicsKeyEventAP(Widget w, XEvent *event, String*,
	Cardinal*)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
    if (sw->m_io == NULL)
	return;
    char chars[20];
    KeySym keysym;
    static XComposeStatus compose = {NULL, 0};
    int nChars = XLookupString((XKeyEvent *)event, chars, 19, &keysym,&compose);
    sw->graphicsKeyEvent(event, chars);
}

//
// Call the registered procedure for posting a background (right mouse) menu.
// Motif's popup handling code is awful, and there are many subtlties relating
// to the pointer grabs which get done on behalf of popup menus.  As long as
// you stick to using the right mouse button and don't try to attach any other
// functionality to that button, you don't have to worry about most of these,
// except the following:  when you define popup menu(s), a passive grab gets
// activated on the XmNmenuPost (XmRowColumn widget) button.  If you don't
// post a menu, that grab needs to be canceled or you risk a lockup (see
// SHPostMenu).  If you want to bind other actions to the right mouse button
// in addition to the menu, or (woe to you) change it to a different button,
// there are other issues to consider which are too detailed to cover here.
//
void _SpreadsheetRec::postBGMenuAP(Widget w, XEvent *event, String*, Cardinal*)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
    if (sw->m_io == NULL)
	return;
    
    // Motif's popup code does all kinds of sick pointer grabbing, which blocks
    // events while the menu is posted (and even sometimes when it's not),
    // including matching btn-up events which complete various dragging
    // operations which it may interrupt.  Canceling any drag operation in
    // progress is essential, here.
    sw->cancelDrag();

    // Pass on the event if this is a user-graphics cell
    if (sw->graphicsMouseEvent(event))
	return;

    // clear the cache where the mouse click happend in terms. 116943 10/31/2007 MEM
    sw->m_io->SetBGMouseCoords(SH_NOT_IN_CELL, SH_NOT_IN_CELL);

    // Find out where the pointer was clicked.
    int row, col;
    XButtonEvent *e = (XButtonEvent *)event;
    if (!sw->xyToCell(e->x, e->y, &row, &col)) {
	sw->m_io->PostBGMenu(SH_NOT_IN_CELL, SH_NOT_IN_CELL, event);
	return;
    }
    
    // If the row and column are different from the current entry cell, move
    // the entry cell (if possible) to the clicked cell to orient the menu
    // commands.  If the spreadsheet is in text entry mode, it is possible that
    // there will be an error trying to enter the pending text.  If the user's
    // StoreCellText procedure rejects the entered value, don't pop up the menu
    // because it is now ambiguous to which cell a menu command would apply.
    if (row != sw->m_entryRow || col != sw->m_entryCol) {
	if (!sw->completeCellEntry()) {
	    XUngrabPointer(XtDisplay(w), CurrentTime);
	    return;
	}
    	sw->changeEntryCell(row, col, False);
    }
    
    // A selection which does not encompas the clicked cell would also make
    // it ambiguous to which cell(s) the menu commands apply.  Unselect any
    // spreadsheet selection which doesn't involve the clicked cell.
    if (sw->m_selTop != -1 && (row < sw->m_selTop || row > sw->m_selBottom ||
	    col < sw->m_selLeft || col > sw->m_selRight))
	sw->unselect();
    
    // cache where the mouse click happend in terms. 116943 10/31/2007 MEM
    sw->m_io->SetBGMouseCoords(row-1, col-1);

    // Call the user procedure for posting the menu
    sw->m_io->PostBGMenu(row-1, col-1, event);
}

//
// Return to normal full-sized spreadsheet display
//
void _SpreadsheetRec::zoomInAP(Widget w, XEvent*, String*, Cardinal*)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
    if (sw->m_io == NULL)
	return;
    sw->zoomIn();
}

//
// Zoom out, view the spreadsheet in miniature 50% size
//
void _SpreadsheetRec::zoomOutAP(Widget w, XEvent*, String*, Cardinal*)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
    if (sw->m_io == NULL)
	return;
    sw->zoomOut();
}

//
// If the entry cell has an editable text content, then switch to edit
// mode and place the cursor at the end of the text.
// 101875 10-0702005 MEM
void _SpreadsheetRec::activateEditModeAP(Widget w, XEvent *event, String*,
	Cardinal*)
{ 
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
    if (sw->m_io == NULL || sw->m_entryRow == -1)
	return;

    if ( event && event->type == KeyPress )
    { 
        SHStyleData style;
        sw->getStyle(sw->m_entryRow, sw->m_entryCol, &style);
        if (style.displayMode != SH_GRAPHICS_MODE 
            && style.displayMode != SH_TOGGLE_BUTTON_MODE
            && style.flags != SH_READ_ONLY 
            && style.flags != SH_NO_TEXT_EDIT)
        {
            int pos = 0;
            char *text = sw->getCellText(sw->m_entryRow, sw->m_entryCol, False, True);
            if (text)
            {
                pos = strlen(text);
                delete [] text;
            }
            sw->beginEntryMode(pos);
        }
    }
}



//
// If the entry cell is a built-in widget, activate it (pop up, toggle, spin).
//
void _SpreadsheetRec::activateCellAP(Widget w, XEvent *event, String*,
	Cardinal*)
{ 
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
    if (sw->m_io == NULL || sw->m_entryRow == -1)
	return;

    // this code is to stop the combo box from being activated
    // if you do a Ctrl then Shift keypress sequence, such as 
    // you might do in a redo operation which is Ctrl+Shift+z
    // 8-23-04 VG
    if ( event && event->type == KeyPress )
      { 
	// Find out what key the user pressed
	KeySym keysym;
	char charString[5];
	int nChars = XLookupString((XKeyEvent *)event, charString,
				   sizeof(charString), &keysym, NULL);
	if ( nChars == 0 ) // no real keys yet, just modifier keys
	  return;
      }
    
    SHStyleData style;
    sw->getStyle(sw->m_entryRow, sw->m_entryCol, &style);
    if (style.displayMode == SH_TOGGLE_BUTTON_MODE)
	sw->toggleToggleButton(sw->m_entryRow, sw->m_entryCol);
    else if (style.displayMode == SH_COMBO_BOX_MODE)
	sw->popUpComboBoxList(sw->m_entryRow, sw->m_entryCol, event);
    else if (style.displayMode == SH_TA_TEXT_BOX_MODE)
    sw->popUpTATextBoxList(sw->m_entryRow, sw->m_entryCol, event, False);
    else if (style.displayMode == SH_SPIN_BOX_MODE)
	sw->spinSpinBox(sw->m_entryRow, sw->m_entryCol);
}


//
// Undo/Redo the last action on the undo list on which we're storing our undo
// operations.  Remember that the undo list acts globally across the
// application, not just on the spreadsheet widget.  The operation which gets
// undone might not even be in this widget.  In most applications, this will
// never be called because the ^Z and Shift+Ctrl+Z accelerators will (and
// should) be grabbed by the main menu.  I hope that defining undo here will
// not lead implementors to forget to define the menu bar accelerators,
// because that will leave ^Z working only in spreadsheets and nowhere else.
//
void _SpreadsheetRec::undoAP(Widget w, XEvent*, String*, Cardinal*)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
#ifndef NO_UNDO
    if (sw->m_io != NULL && sw->m_io->undoList != NULL)
	sw->m_io->undoList->Undo();
#endif
}
void _SpreadsheetRec::redoAP(Widget w, XEvent*, String*, Cardinal*)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
#ifndef NO_UNDO
    if (sw->m_io != NULL && sw->m_io->undoList != NULL)
	sw->m_io->undoList->Redo();
#endif
}

//
// Xt timer procedure for cursor blinking
//
void _SpreadsheetRec::cursorBlinkTimerProc(XtPointer clientData, XtIntervalId*)
{
    SpreadsheetWidget w = (SpreadsheetWidget)clientData;
    
    // Reverse the state of the cursor (if there's a text cursor to show)
    if (w->m_entryPos >= 0) {
	if (w->m_cursorOn)
    	    w->blankCursor();
	else
    	    w->unblankCursor();
    }
    
    // re-establish the timer proc (this routine) to continue processing
    w->m_cursorBlinkProcID = XtAppAddTimeOut(
    	    XtWidgetToApplicationContext((Widget)w),
    	    w->m_cursorBlinkRate, cursorBlinkTimerProc, w);
}

//
// Move the entry cell up one cell.  If args and nArgs are non-null, check
// for "extend" keyword and extend the selection to the new cell if present.
// Returns true if the entry cell was successfully moved.
//
Boolean _SpreadsheetRec::moveEntryCellUp(String *args, Cardinal *nArgs)
{
    if (m_io == NULL || m_entryRow == -1 || m_entryRow <= 1)
	return False;
    
    int newRow, overCol, toRow, toCol;
    m_io->checkOverlap(m_entryRow-1, m_entryCol, &toRow,
	    &toCol, &newRow, &overCol);
    while (newRow > 1 && (hiddenRow(newRow) ||
	    getStyleFlags(newRow, overCol) & SH_READ_ONLY))
	m_io->checkOverlap(newRow-1, m_entryCol, &toRow,
	    &toCol, &newRow, &overCol);
    if (hiddenRow(newRow))
	return False;  // can't find non-hidden rows before
	
    return changeEntryCell(newRow, overCol, True, args, nArgs);
}

//
// Move the entry cell down one cell.  If args and nArgs are non-null, check
// for "extend" keyword and extend the selection to the new cell if present.
// Returns true if the entry cell was successfully moved.
//
Boolean _SpreadsheetRec::moveEntryCellDown(String *args, Cardinal *nArgs)
{
  if (m_io == NULL || m_entryRow == -1 ) 
	return False;
    
    int toRow, toCol;
    m_io->checkOverlap(m_entryRow, m_entryCol, &toRow, &toCol);
    int newRow = toRow + 1;

    // removed check for the last row and rely on the check in changeEntryCell 
    // so that our storecelltext can add a new row if appropriate and then
    // we can advance to it.

//    if ( m_entryRow >= m_io->nRows-1 ) // LTXun24511 return in last row
//      newRow = toRow;                  // doesnt commit data 11-14-02 VG 

    if ( m_entryRow < m_io->nRows-1 ) // no need to do this if we are adding a row
    {                                 // 84684 04-16-2004 MEM

        while(newRow < m_io->nRows - 1 && (hiddenRow(newRow) ||
    	    getStyleFlags(newRow, m_entryCol) & SH_READ_ONLY)) {
            	m_io->checkOverlap(newRow, m_entryCol, &toRow, &toCol);
                newRow = toRow + 1;
        }
    }
    return changeEntryCell(newRow, m_entryCol, True, args, nArgs);
}

//
// Move the entry cell left one cell.  If args and nArgs are non-null, check
// for "extend" keyword and extend the selection to the new cell if present.
// Returns true if the entry cell was successfully moved.
//
Boolean _SpreadsheetRec::moveEntryCellLeft(String *args, Cardinal *nArgs)
{
    if (m_io == NULL || m_entryRow == -1 || m_entryCol <= 1)
	return False;
    
    // save a copy of what gets overlapped here. we'll need it in case we have to 
    // wrap on a spanned row in which case m_entryRow != refToRow. 
    int overRow, toRow, toCol, refToRow, refToCol;
    m_io->checkOverlap(m_entryRow, m_entryCol, &refToRow, &refToCol); // once for the referenceToRow for current cell
    m_io->checkOverlap(m_entryRow, m_entryCol-1, &overRow, &refToCol);// once for the bounds where we're going next
    int newCol = refToCol;
    int newRow = m_entryRow;

    Boolean found = False;

     // look across the row at least once
    while (!found && newRow <= m_io->nRows-1 && newRow <= refToRow)
    {
        while (newCol >= 1 )
        {
            if (!hiddenCol(newCol) && !(getStyleFlags(newRow, newCol) & SH_READ_ONLY))
            {
                found = True; // so I can break out of the rows
                break;
            }
            m_io->checkOverlap(newRow, newCol-1, &toRow, &toCol, &overRow, &newCol);
    if (hiddenCol(newCol))
	return False;  // can't find non-hidden cols before
        }
        // realistically, we know we overlap if the refToRow != newRow. But I don't want a coding
        // error where we only check for != and suddenly newRow > refToRow and we never stop.
        if(!found && newRow <= refToRow)
        {
            newRow++; // try another row            
            newCol = refToCol;// reset the column.
        }
    } 

    if(!found){return False;}
    return changeEntryCell(newRow, newCol, True, args, nArgs);
}

//
// Move the entry cell right one cell.  If args and nArgs are non-null, check
// for "extend" keyword and extend the selection to the new cell if present.
// Returns true if the entry cell was successfully moved.
//
Boolean _SpreadsheetRec::moveEntryCellRight(String *args, Cardinal *nArgs)
{
    if (m_io == NULL || m_entryRow == -1 )
	return False;
    
    // save a copy of what gets overlapped here. we'll need it in case we have to 
    // wrap on a spanned row in which case m_entryRow != refToRow.
    int toRow, toCol, refToRow, refToCol;
    m_io->checkOverlap(m_entryRow, m_entryCol, &refToRow, &refToCol);
    toCol = refToCol;
    
    int newCol = toCol + 1;
    int newRow = m_entryRow;
    if ( m_entryCol >= m_io->nCols-1) // tab in last column does not
      newCol = toCol;          // commit data LTXun24511 11-14-02 VG

    Boolean found = False;

    // look across the row at least once
    while (!found && newRow <= m_io->nRows-1 && newRow <= refToRow)
    {
        while(newCol <= m_io->nCols - 1)
        {
            if (!hiddenCol(newCol) && !(getStyleFlags(newRow, newCol) & SH_READ_ONLY))
            {
                found = True;  // so I can break out of the rows
                break;
            }
        	m_io->checkOverlap(newRow, newCol, &toRow, &toCol);
            newCol = toCol + 1;
        }

        // realistically, we know we overlap if the refToRow != newRow. But I don't want a coding
        // error where we only check for != and suddenly newRow > refToRow and we never stop.
        if(!found && newRow <= refToRow)
        {
            newRow++; // try another row
            // reset the column.
            toCol = refToCol;
            newCol = toCol + 1;

            if ( m_entryCol >= m_io->nCols-1) // tab in last column does not
               newCol = toCol;          // commit data LTXun24511 11-14-02 VG
        }
    } 

    if(!found){return False;}
    return changeEntryCell(newRow, newCol, True, args, nArgs);
}

//
// Do the things that need to be done to move the cursor, and possibly
// extend the selection along with it.
//
void _SpreadsheetRec::moveCursor(int pos, String *args, Cardinal *nArgs,
	Boolean preserveSelection)
{
    if (pos > m_entryBuf.Length())
	pos = m_entryBuf.Length();
    else if (pos < 0)
	pos = 0;
    int oldPos = m_entryPos;
    blankCursor();
    m_entryPos = pos;
    unblankCursor();
    if (hasKey("extend", args, nArgs))
    	keyMoveExtendSelection(oldPos);
    else if (!preserveSelection)
	unselect();
    checkAutoShowInsertPos();
}

//
// If a selection change was requested via a keyboard command for moving
// the insertion cursor (usually with the "extend" keyword), adjust the
// selection to include the new cursor position, or begin a new selection
// between startPos and the new cursor position with anchor at startPos.
//
void _SpreadsheetRec::keyMoveExtendSelection(int fromPos)
{
    // If there's already a selection, apply balance-beam method both
    // horizontally and vertically to extend or contract it.  Otherwise
    // just use the original cursor position as the opposite end for the
    // new selection.
    int startPos, endPos;
    if (m_entrySelStart != -1) {
	int cursorToSelStart = abs(fromPos - m_entrySelStart);
	int cursorToSelEnd = abs(fromPos - m_entrySelEnd);
	int anchorPos;
	if (cursorToSelStart == cursorToSelEnd)
	    anchorPos = m_entryPos > fromPos ? m_entrySelStart : m_entrySelEnd;
	else if (cursorToSelStart > cursorToSelEnd)
	    anchorPos = m_entrySelStart;
	else
	    anchorPos = m_entrySelEnd;
	startPos = min(anchorPos, m_entryPos);
	endPos = max(anchorPos, m_entryPos);
    } else {
	startPos = min(fromPos, m_entryPos);
	endPos = max(fromPos, m_entryPos);
    }
    
    selectText(startPos, endPos);
}

//
// look at an action procedure's arguments to see if argument "key" has been
// specified in the argument list
//
static int hasKey(const char *key, String *args, Cardinal *nArgs)
{
    if (args == NULL || nArgs == NULL)
	return False;
    for (int i=0; i<*nArgs; i++)
    	if (!strcasecmp(args[i], key))
    	    return True;
    return False;
}

//
// Begin text (or graphics) entry in the current entry cell.  If pos is
// not specified (-1), start with the entry buffer empty.  Otherwise leave
// the cell text intact and place the cursor at pos.
//
void _SpreadsheetRec::beginEntryMode(int pos)
{
    if (m_entryRow == -1)
	return;
    unselect();
    SHStyleData style;
    getStyle(m_entryRow, m_entryCol, &style);
    if (style.flags & SH_READ_ONLY || style.displayMode == SH_GRAPHICS_MODE ||
	    style.displayMode == SH_TOGGLE_BUTTON_MODE ||
	    style.flags & SH_NO_TEXT_EDIT)
	return;

    m_entryScrollOffset = 0;
    if (pos == -1) {
	m_entryBuf.SetAll("");
	m_entryPos = 0;
    } else {
	char *string = m_io->FetchCellText(m_entryRow-1, m_entryCol-1, False,
		False);
	m_entryBuf.SetAll(string);
	delete [] string;
	m_entryPos = pos;
    }
    drawCell(m_entryRow, m_entryCol);
    updateCursorWindows();
}

//
// Finish text entry in the currently selected text entry cell, redraw the
// cell, and enter CELL_SELECT mode.  Returns True if entry was successfully
// made.  Returns false if user's StoreCellText function returned false
// (rejected the entry), in which case the cell may remain in text entry mode.
//
Boolean _SpreadsheetRec::completeCellEntry()
{
    if (m_entryPos != CELL_SELECT && m_entryPos != GRAPHICS_ENTRY) {
	char *newText = m_entryBuf.GetAll();
	Boolean setOK = setCellText(m_entryRow, m_entryCol, newText, False,
		SH_TEXT_ENTRY);
	delete [] newText;
	if (!setOK)
	    return False;
    }
    m_entryPos = CELL_SELECT;
    drawCell(m_entryRow, m_entryCol);
    updateCursorWindows();
    graphicsCompleteEntry();
    return True;
}

//
// Select a different cell for text entry.  If doUnselect is true, unselect the
// current selection unless the "extend" keyword is present in args. If args
// and nArgs are specified, look for "extend" keyword and extend the selection
// to the new cell.  Returns true if the entry cell was actually changed (and
// old and new cells redrawn), false if the new cell was out of bounds,
// read-only, or the same as the existing entry cell.
//
// Note: This now ALWAYS completes the entry in the current cell first (if
// possible)..
//
Boolean _SpreadsheetRec::changeEntryCell(int row, int col, Boolean doUnselect,
	String *args, Cardinal *nArgs)
{
    // If the caller requested unselecting, do it unless this is an extend
    if (doUnselect && (args == NULL || !hasKey("extend", args, nArgs)))
	unselect();
    
    // Complete the entry on the old entry cell (Note that this is done even
    // if the new cell is the same as the old one)
    if (!completeCellEntry())
	return False;

    // If the entry cell hasn't actually changed, do nothing
    if (m_entryRow == row && m_entryCol == col)
	return False;

    // Make sure the new cell is within the bounds of the spreadsheet
    if (row <= 0 || row >= m_io->nRows || col <= 0 || col >= m_io->nCols)
	return False;
    
    // Check for overlapping cells and change row, col to the cell which
    // overlaps.
    int toRow, toCol;
    m_io->checkOverlap(row, col, &toRow, &toCol, &row, &col);
    
    // Make sure the new entry is writeable
    SHStyleData style;
    getStyle(row, col, &style);
    if (style.flags & SH_READ_ONLY)
        return False;

    // SPR 112323 02-21-2007 MEM ask the derived sheet if this is ok
    if(!m_io->CanEntryCellChange(row-1, col-1)) {
        return False;
    }
    // Clear the entry text widget (this necessary only for graphics cells
    // which have nothing to display in the text entry widget.  For everything
    // else, the updateEntryTextWidget call, below, will reset the contents
    clearEntryTextWidget();
    
    // Set the new entry, remember the old
    int oldEntryRow = m_entryRow;
    int oldEntryCol = m_entryCol;
    m_entryRow = row;
    m_entryCol = col;
    m_entryPos = -1;
    m_entryScrollOffset = 0;
    
    // If the "extend" keyword is present in args, extend the current
    // selection to the new cell.  In either case, change the heading trackers
    // to match the new entry position or selection.
    if (args != NULL && hasKey("extend", args, nArgs)) {
	if (m_selTop == -1) {
	    m_anchorRow = oldEntryRow;
	    m_anchorCol = oldEntryCol;
	} else {
	    if (oldEntryRow == m_selBottom)
		m_anchorRow = m_selTop;
	    else if (oldEntryRow == m_selTop ||
		    row <= (m_selTop + m_selBottom) / 2)
		m_anchorRow = m_selBottom;
	    else
		m_anchorRow = m_selTop;
	    if (oldEntryCol == m_selRight)
		m_anchorCol = m_selLeft;
	    else if (oldEntryCol == m_selLeft ||
		    col <= (m_selLeft + m_selRight) / 2)
		m_anchorCol = m_selRight;
	    else
		m_anchorCol = m_selLeft;
	}
	selectCells(min(row, m_anchorRow), min(col, m_anchorCol),
		max(row, m_anchorRow), max(col, m_anchorCol));
    } else
	redisplayTrackedHeadings(oldEntryRow, oldEntryCol, oldEntryRow,
		oldEntryCol, row, col, row, col);

    // redraw old and new entry cells to draw or undraw the entry border
    drawCell(oldEntryRow, oldEntryCol);
    drawCell(row, col);
    
    // Make sure the new entry cell is visible, and update dependent displays
    updateCursorWindows();
    checkAutoShowEntryCell();
    updateEntryTextWidget();
    
    // Call the user's focus change procedure
    m_io->EntryCellChange(row == -1 ? -1 : row-1, col == -1 ? -1 : col-1);
    if(m_taTextBoxData != NULL)
        popDownTATextBoxList(False);
    
    return True;
}
void _SpreadsheetRec::cancelEntry()
{
    if (m_entryPos == CELL_SELECT)
	return;

    m_entryPos = CELL_SELECT;
#ifndef NO_UNDO
    if (m_io->undoList != NULL) {
	char *bufferString = m_entryBuf.GetAll();
	m_io->undoList->AddOp(new bufferUndoOp(this, m_entryRow, m_entryCol,
		bufferString, 0));
	delete [] bufferString;
    }
#endif
    drawCell(m_entryRow, m_entryCol);
    updateCursorWindows();
}
    
//
// Make sure cursor is visible after cursor movement operations
//
void _SpreadsheetRec::checkAutoShowInsertPos()
{
    if (m_entryRow == -1 || m_entryPos < 0)
	return;
    
    // Locate the cell text in the widget window
    char *string;
    XFontStruct *fs;
    int textStart, textEnd, leftClip, rightClip, cellLeft, cellRight;
    if (!getCellTextData(m_entryRow, m_entryCol, &string, &fs, &textStart,
	    &textEnd, &cellLeft, NULL, &cellRight, NULL, &leftClip, NULL,
	    &rightClip, NULL))
	return;
    
    // Locate the insert cursor within the text
    int cursorX = textStart + XTextWidth(fs, string, m_entryPos);
    delete [] string;
    
    // Bring the position in to view, either by scrolling the whole
    // spreadsheet (if possible), or by scrolling within the cell
    int hScroll = 0, textScroll = 0;
    if (cursorX < max(cellLeft, leftClip)) {
	if (leftClip > cellLeft) {
	    hScroll = cellLeft - leftClip;
	    cursorX += hScroll;
	}
	if (textStart < cellLeft)
	    textScroll = max(cursorX - cellLeft, textStart - cellLeft);
    } else if (cursorX > min(cellRight, rightClip)) {
	if (rightClip < cellRight) {
	    hScroll = cellRight - rightClip;
	    cursorX += hScroll;
	}
	if (textEnd > cellRight)
        textScroll = min(cursorX  - cellRight, textEnd - cellRight);
    }

    // Scroll if indicated. 
    if (hScroll != 0)
    	scrollHorizontally(max(0, m_hScrollOffset + hScroll));
    if (textScroll != 0) {
	m_entryScrollOffset += textScroll;
	drawCell(m_entryRow, m_entryCol);
    }
}
	    
//
// Make sure the entry cell is fully visible
// Align everything on the top-left corner of the
// target cell.
//
void _SpreadsheetRec::checkAutoShowEntryCell()
{
    if (m_entryRow == -1)
	return;
    
    // Find the theoretical location of the cell in window coordinates, even
    // if the cell is not shown
    int left, top, right, bottom, tClip, lClip, rClip, bClip;
    int hScroll = 0, vScroll = 0;
    locateCell(m_entryRow, m_entryCol, &left, &top, &right, &bottom,
	    &lClip, &tClip, &rClip, &bClip);

    // if the left side is scrolled too far to the left,
    // then determine the amount to scroll right.
    if (left < lClip)          
	hScroll = left - lClip;  
    // otherwise, if the left side is scrolled too far to the
    // right, then determine the amount to scroll right PLUS
    // the amount needed to bring the left corner into view.
    else if (left > rClip) {  
	hScroll = left - rClip;
        hScroll += min(rClip - lClip, right - left);
    }

    // if the top corner is scrolled too far up, then determine
    // the amount to scroll down.
    if (top < tClip)
	vScroll = top - tClip;
    // otherwise, if the top corner is scrolled too far down,
    // then determine the amount to scroll up PLUS the 
    // amount needed to bring the top corner into view.
    else if (top > bClip) {
	vScroll = top - bClip;
        vScroll += min(bClip - tClip, bottom - top);
    }

    // scroll if we have to correct the display
    if (hScroll != 0)
    	scrollHorizontally(max(0, m_hScrollOffset + hScroll));
    if (vScroll != 0)
    	scrollVertically(max(0, m_vScrollOffset + vScroll));
}

//
// If there's a selection, delete it, position the cursor where the selection
// was deleted, and return True.  (Called by routines which do deletion to
// check first for and do possible selection delete)
//
Boolean _SpreadsheetRec::deletePendingSelection()
{
    if (m_entrySelStart == -1)
	return False;
    deleteSelected();
    return True;
}

//
// Call the user graphics callback, or our built-in toggle button handler
// with a key event.  Adds cell row + col before calling user's KeyEvent
// routine.
//
Boolean _SpreadsheetRec::graphicsKeyEvent(XEvent *event, const char *keyChars)
{
    if (m_io == NULL || m_entryRow == -1)
	return False;
    
    SHStyleData style;
    getStyle(m_entryRow, m_entryCol, &style);
    if (style.displayMode == SH_TOGGLE_BUTTON_MODE) {
	toggleButtonKeyEvent(event);
	return True;
    } else if (style.displayMode == SH_COMBO_BOX_MODE &&
	    style.flags & SH_NO_TEXT_EDIT) {
	comboBoxKeyEvent(event);
	return True;
    } else if (style.displayMode == SH_TA_TEXT_BOX_MODE) {
    taTextBoxKeyEvent(event);
    return True;
    } else if (style.displayMode == SH_SPIN_BOX_MODE &&
	    style.flags & SH_NO_TEXT_EDIT) {
	spinBoxKeyEvent(event);
	return True;
    }
    return m_io->KeyEvent(m_entryRow-1, m_entryCol-1, keyChars, event);
}
    
//
// For cells containing user-drawn graphics or our own toggle buttons, pass
// on mouse events to be handled.  For SH_TEXT_MODE cells, does nothing.
// For SH_GRAPHICS_MODE and SH_MIXED_MODE cells, calls the user graphics
// callback with the mouse event, adding cell row + col based on the mouse
// location of the last buttonPress event.  Returns true if the event was
// handled and should not be used for further actions by the spreadsheet.
//
Boolean _SpreadsheetRec::graphicsMouseEvent(XEvent *event)
{
    if (m_io == NULL)
	return False;
    
    // Determine what cell this event applies to, based on where the last
    // ButtonPress event went
    int row, col;
    static int btnDownRow = -1, btnDownCol = -1;
    if (event->type == ButtonRelease || event->type == MotionNotify) 
    {
        row = btnDownRow;
        col = btnDownCol;
        if (event->type == ButtonRelease)
            btnDownRow = -1;
    }
    else if (event->type == ButtonPress) 
    {
        XButtonEvent *e = (XButtonEvent *)event;
        if (!xyToCell(e->x, e->y, &row, &col))
        {
            if(m_taTextBoxData != NULL)
                popDownTATextBoxList(False);
            return False;
        }
        if(m_taTextBoxData != NULL)
            popDownTATextBoxList(False);

        btnDownRow = row;
        btnDownCol = col;
    } else
        return False;

    // If we don't know in what cell the operation started, give up
    if (row < 0)
    {
        if(m_taTextBoxData != NULL)
            popDownTATextBoxList(False);

        return False;
    }
    
    // Dispatch the event based on the display mode.  For SH_MIXED_MODE,
    // don't pass on button presses originating in the text area.
    SHStyleData style;
    getStyle(row, col, &style);
 //   if (style.displayMode == SH_MIXED_MODE && !(style.flags & SH_NO_TEXT_EDIT)){
    // removed to allow mixed cells to get a MouseEvent even if text is not
    // editable. 95700 05-07-2005 MEM
    if (style.displayMode == SH_MIXED_MODE){
	if (event->type == ButtonPress) {
	    XButtonEvent *e = (XButtonEvent *)event;
	    int left, top, right, bottom;
	    getCellTextData(row, col, NULL, NULL, NULL, NULL,
		    &left, &top, &right, &bottom);
		// 148063 2014-0129 MEM added this so that we can process a mouse
		// event even if we have text. Default setting of CanClickInText is false.
	    if (!m_io->CanClickInText(row, col) && e->x >= left && e->x < right && e->y >= top && e->y < bottom) {
		btnDownRow = -1; // don't pass on release or motion, either
		return False;
	    }
	}
	return m_io->MouseEvent(row-1, col-1, event);
    } else if (style.displayMode == SH_GRAPHICS_MODE)
	return m_io->MouseEvent(row-1, col-1, event);
    else if (style.displayMode == SH_TOGGLE_BUTTON_MODE)
	return toggleButtonMouseEvent(row, col, event);
    else if (style.displayMode == SH_COMBO_BOX_MODE)
	return comboBoxMouseEvent(row, col, event);
	else if (style.displayMode == SH_TA_TEXT_BOX_MODE)
            if((m_entryRow != row || m_entryCol != col) && m_taTextBoxData != NULL)
                popDownTATextBoxList(False);
    else if (style.displayMode == SH_SPIN_BOX_MODE)
	return spinBoxMouseEvent(row, col, event);
    return False;
}

//
// Expand or contract the width column, col, to fit the data in the column
//
void _SpreadsheetRec::expandColToFitData(int col)
{
    // Calculate the maximum cell width, including space for non-textual
    // contents and cell borders (but not grid line)
    int maxWidth = 0;
    for (int row = 1; row < m_io->nRows; row++) {
	SHStyleData style;
	getStyle(row, col, &style);
	char *text = getCellText(row, col, False, False);
	int textWidth = XTextWidth(style.font, text, strlen(text));
	delete [] text;
	if (style.textLeft > 0)
	    textWidth += style.textLeft;
	if (style.textRight < 0)
	    textWidth -= style.textRight;
	maxWidth = max(textWidth, maxWidth);
    }
    if (maxWidth == 0)
	return;
    maxWidth += 2 * (m_highlightWidth + getMarginWidth());
    maxWidth = max(maxWidth, MIN_COL_WIDTH);
    
    // Adjust the colBoundaries array and redraw
    int delta = maxWidth + 1 - (m_colBoundaries[col] - leftOfCol(col));
    for (int b = col; b < m_io->nCols; b++)
	m_colBoundaries[b] += delta;
    drawCells(0, col, INT_MAX, INT_MAX);
    updateHScrollBarParams();
}

//
// Call the user graphics when focus gets moved away from the current entry
// cell, and the user graphics code must complete any pending entries.  Adds
// cell row + col and the same drawing information as DrawCell.
//
void _SpreadsheetRec::graphicsCompleteEntry()
{
    if (m_io == NULL || m_entryRow == -1)
	return;
    SHStyleData style;
    getStyle(m_entryRow, m_entryCol, &style);
    if (style.displayMode == SH_GRAPHICS_MODE ||
	    style.displayMode == SH_MIXED_MODE)
	m_io->CompleteEntry(m_entryRow-1, m_entryCol-1);
}

//
// Select the word adjacent to the cursor
//
void _SpreadsheetRec::selectWord()
{
    if (m_io == NULL || m_entryRow == -1 || m_entryPos < 0)
	return;
    
    char *string = m_entryBuf.GetAll();
    selectText(startOfWord(string, m_entryPos), endOfWord(string, m_entryPos));
    delete [] string;
}

//
// Select the line adjacent to the cursor (note that spreadsheet is not yet
// supporting multi-line text, but this is tested code from the pattern tool,
// so it will be here and work when it does).
//
void _SpreadsheetRec::selectLine()
{
    if (m_io == NULL || m_entryRow == -1 || m_entryPos < 0)
	return;
    
    char *string = m_entryBuf.GetAll();
    selectText(startOfLine(string, m_entryPos), endOfLine(string, m_entryPos));
    delete [] string;
}

static int startOfLine(const char *string, int pos)
{
    for (int i=pos-1; i>=0; i--)
	if (string[i] == '\n')
	    return i + 1;
    return 0;
}

static int endOfLine(const char *string, int pos)
{
    int i;
    for (i=pos; string[i] != '\0'; i++)
	if (string[i] == '\n')
	    return i;
    return i;
}

static int startOfWord(const char *string, int pos)
{
    for (int i=pos-1; i>=0; i--)
	if (string[i] == ' ' || string[i] == '\t' || string[i] == '\n')
	    return i + 1;
    return 0;
}

static int endOfWord(const char *string, int pos)
{
    int i;
    for (i=pos; string[i] != '\0'; i++)
	if (string[i] == ' ' || string[i] == '\t' || string[i] == '\n')
	    return i;
    return i;
} 

//
// Scrolls the list and makes the item visible
// 
static void makePosVisible(Widget list, int item_no)
{
    int top, visible;

    XtVaGetValues(list, XmNtopItemPosition, &top,
                XmNvisibleItemCount, &visible, NULL);

    if(item_no < top)
        XmListSetPos(list, item_no);
    else if(item_no >= top + visible)
        XmListSetBottomPos(list, item_no);
}

//
// change the sheet to the busy (watch) cursor, and back
//
void _SpreadsheetRec::sheet_busy ( int value )
{
    // LTXun18177 09-24-03 MEM removed check for NOT_CLICKED
    // so that the spreadsheet can get the busy cursor.
  if ( value == True ) // set it to busy only if its idle.
    m_dragState = SHEET_BUSY;
  else if ( m_dragState == SHEET_BUSY && value == False ) // jam it off if necessary
    m_dragState = NOT_CLICKED;
  
  updateCursorWindows(); // force update of cursor change (in draw.cxx)
}


int _SpreadsheetRec::is_sheet_busy() // added 2-20-03 VG 
{
  if ( m_dragState == SHEET_BUSY ) return True;
  else return False;
}
