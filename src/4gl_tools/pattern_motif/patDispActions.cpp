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
// This file contains the action routines for the pattern display widget,
// callable versions of the actions, and related code.
//
#include <sstream>
#include <stdio.h>
#include <math.h>
#include <X11/Xatom.h>

#include <Xm/Xm.h>
#include <Xm/XmP.h>
#include <Xm/RowColumn.h>
#include <Xm/CutPaste.h>
#include <primitives.h> // TR_DEBUG
#include "pt.hxx"
#include "patDispP.hxx"
#include "patData.hxx"
#include "patDispDraw.hxx"
#include "patDispActions.hxx"
#include "util.hxx"
#include "include/tr_typedefs.h"
#include <EV_String.hxx>
#include "include/VMemString.hxx"
#include "patTool.hxx" //tasatrya, SPR158584, 6/22/2015
#include "crash_handler/CrashHandler.h"

extern PatToolApp *ThePatApp; //tasatrya, SPR158584, 6/22/2015

void UpdateStatus (const char* string ); //86643 5/12/2004 VG 
void AlertStatus (const char* string ); //86643 5/12/2004 VG

/** @def SELECT_THRESHOLD Number of pixels of motion from the initial (grab-focus) button press
 required to begin recognizing a mouse drag for the purpose of making a
 selection */
const int SELECT_THRESHOLD = 5;

/** @def AUTO_SCROLL_DELAY Length of delay in milliseconds for auto-scrolling */
const int AUTO_SCROLL_DELAY = 50;

/** @def BOUNDARY_PICK_DIST Number of pixels from a boundary line 
    that the user may pick to begin a boundary drag */
const int BOUNDARY_PICK_DIST = 2;

static void grabFocusAP(Widget w, XEvent *event, String *args, Cardinal *nArgs);
static void focusInAP(Widget w, XEvent *event, String *args, Cardinal *nArgs);
static void focusOutAP(Widget w, XEvent *event, String *args, Cardinal *nArgs);
static void moveDestinationAP(Widget w, XEvent *event, String *args,
	Cardinal *nArgs);
static void extendAdjustAP(Widget w, XEvent *event, String *args,
	Cardinal *nArgs);
static void extendStartAP(Widget w, XEvent *event, String *args,
	Cardinal *nArgs);
static void extendEndAP(Widget w, XEvent *event, String *args,
	Cardinal *nArgs);
static void processCancelAP(Widget w, XEvent *event, String *args,
	Cardinal *nArgs);
static void boundaryDragStartAP(Widget w, XEvent *event, String *args,
	Cardinal *nArgs);
static void boundaryDragAdjustAP(Widget w, XEvent *event, String *args,
	Cardinal *nArgs);
static void copyToAP(Widget w, XEvent *event, String *args, Cardinal *nArgs);
static void copyToOrEndDragAP(Widget w, XEvent *event, String *args,
    	Cardinal *nArgs);
static void moveToAP(Widget w, XEvent *event, String *args, Cardinal *nArgs);
static void moveToOrEndDragAP(Widget w, XEvent *event, String *args,
    	Cardinal *nArgs);
static void endDragAP(Widget w, XEvent *event, String *args, Cardinal *nArgs);
static void pasteClipboardAP(Widget w, XEvent *event, String *args,
	Cardinal *nArgs);
static void copyClipboardAP(Widget w, XEvent *event, String *args,
	Cardinal *nArgs);
static void cutClipboardAP(Widget w, XEvent *event, String *args,
	Cardinal *nArgs);
static void insertStringAP(Widget w, XEvent *event, String *args,
	Cardinal *nArgs);
static void selfInsertAP(Widget w, XEvent *event, String *args,
	Cardinal *n_args);
static void insertVectorAP(Widget w, XEvent *event, String *args,
	Cardinal *nArgs);
static  void insertCommentAP(Widget w, XEvent *event, String *args,
	Cardinal *nArgs);
static void nextFieldAP(Widget w, XEvent *event, String *args,
	Cardinal *nArgs);
static void previousFieldAP(Widget w, XEvent *event, String *args,
	Cardinal *nArgs);
static void endOfLineAP(Widget w, XEvent *event, String *args, Cardinal *nArgs);
static void beginningOfLineAP(Widget w, XEvent *event, String *args,
	Cardinal *nArgs);
static void deletePreviousCharacterAP(Widget w, XEvent *event, String *args,
	Cardinal *nArgs);
static void deleteNextCharacterAP(Widget w, XEvent *event, String *args,
	Cardinal *nArgs);
static void deletePreviousWordAP(Widget w, XEvent *event, String *args,
	Cardinal *nArgs);
static void deleteToStartOfLineAP(Widget w, XEvent *event, String *args,
	Cardinal *nArgs);
static void deleteToEndOfLineAP(Widget w, XEvent *event, String *args,
	Cardinal *nArgs);
static void forwardCharacterAP(Widget w, XEvent *event, String *args,
	Cardinal *nArgs);
static void backwardCharacterAP(Widget w, XEvent *event, String *args,
	Cardinal *nArgs);
static void forwardWordAP(Widget w, XEvent *event, String *args,
	Cardinal *nArgs);
static void backwardWordAP(Widget w, XEvent *event, String *args,
	Cardinal *nArgs);
static void processUpAP(Widget w, XEvent *event, String *args, Cardinal *nArgs);
static void processDownAP(Widget w, XEvent *event, String *args,
	Cardinal *nArgs);
static void beginningOfFileAP(Widget w, XEvent *event, String *args,
	Cardinal *nArgs);
static void endOfFileAP(Widget w, XEvent *event, String *args, Cardinal *nArgs);
static void nextPageAP(Widget w, XEvent *event, String *args, Cardinal *nArgs);
static void previousPageAP(Widget w, XEvent *event, String *args,
	Cardinal *nArgs);
static void selectAllAP(Widget w, XEvent *event, String *args,
	Cardinal *nArgs);
static void deselectAllAP(Widget w, XEvent *event, String *args,
	Cardinal *nArgs);
static void hideSignalsAP(Widget w, XEvent *event, String *args,
	Cardinal *nArgs);
static void showSignalsAP(Widget w, XEvent *event, String *args,
	Cardinal *nArgs);
static void postBGMenuAP(Widget w, XEvent *event, String *args,
	Cardinal *nArgs);
static void moveCursor(Widget w, int vector, int field, int pos,
	String *args=NULL, Cardinal *nArgs=NULL, int favorLeft=False,
	int allowPadToPos=False, int preserveSelection=False);
static void simpleMoveCursor(PatDispWidget pw, int vector, int field, int pos);
static int legalCursorPos(PatDispWidget w, int vector, int field, int pos,
	int favorLeft=False, int allowPadToPos=False);
static void insertAtCursor(Widget w, const char *string, int textType,
	int allowPendingDelete, String *args, Cardinal *nArgs);
static void insertPartialAtCursor(Widget w, char *string, int textType,
	int allowPendingDelete, String *args, Cardinal *nArgs);
static void cancelDrag(Widget w);
static void endDrag(Widget w);
static void keyMoveExtendSelection(Widget w, int fromVector,
	int fromField, int fromPos, int rectangular);
static void checkAutoShowInsertPos(Widget w);
static int checkAutoScroll(PatDispWidget w, int x, int y);
static void getSelectionCB(Widget w, XtPointer clientData, Atom *selType,
	Atom *type, XtPointer value, unsigned long *length, int *format);
static void adjustSelection(PatDispWidget pw, int x, int y);
static void adjustHeaderSelection(PatDispWidget pw, int x, int y);
static int deletePendingSelection(Widget w);
static int deleteCommentIfEmpty(Widget w);
static int nextField(PatDispWidget w, int *vector, int *field, int *cursorPos);
static int prevField(PatDispWidget w, int *vector, int *field, int *cursorPos);
static void unblankCursor(PatDispWidget w, int showHdrTracker=False,
	int showIndexTracker=False);
static void blankCursor(PatDispWidget w, int blankHdrTracker=False,
	int blankIndexTracker=False);
static void drawCursorLocation(PatDispWidget w);
static void autoScrollTimerProc(XtPointer clientData, XtIntervalId *id);
static void cursorBlinkTimerProc(XtPointer clientData, XtIntervalId *id);
static int startOfLine(const char *string, int pos);
static int endOfLine(const char *string, int pos);
static int startOfWord(const char *string, int pos);
static int endOfWord(const char *string, int pos);
static void selectWord(PatDispWidget w);
static void selectFieldOrLine(PatDispWidget w);
static void selectAllSignals(PatDispWidget pw);
static void selectContiguousSignals(PatDispWidget pw);
static int checkNonWrite(Widget w, int allowReadOnly);
static int hasKey(const char *key, String *args, Cardinal *nArgs);
static inline int overstrike(PatDispWidget w, int field);
static void cleanCtrlChars(char *string);
static void trackersChange(PatDispWidget w, int newCursorVector,
	int newCursorField, int newCursorPos, int *headerTrackerChanges,
	int *indexTrackerChanges);
static inline int isCommentField(int field);
static inline int isProhibField(PatDispWidget w, int vector, int field);

XtActionsRec PDActionsList[PD_N_ACTIONS] = 
{
  {(String)"grab_focus", grabFocusAP},
  {(String)"focusOut", focusOutAP},
  {(String)"focusIn", focusInAP},
  {(String)"self_insert", selfInsertAP},
  {(String)"extend_adjust", extendAdjustAP},
  {(String)"extend_start", extendStartAP},
  {(String)"extend_end", extendEndAP},
  {(String)"boundary_drag_adjust", boundaryDragAdjustAP},
  {(String)"boundary_drag_start", boundaryDragStartAP},
  {(String)"process_bdrag", boundaryDragStartAP},
  {(String)"move_destination", moveDestinationAP},
  {(String)"move_to", moveToAP},
  {(String)"move_to_or_end_drag", moveToOrEndDragAP},
  {(String)"end_drag", endDragAP},
  {(String)"copy_to", copyToAP},
  {(String)"copy_to_or_end_drag", copyToOrEndDragAP},
  {(String)"process_cancel", processCancelAP},
  {(String)"paste_clipboard", pasteClipboardAP},
  {(String)"copy_clipboard", copyClipboardAP},
  {(String)"cut_clipboard", cutClipboardAP},
  {(String)"insert_vector", insertVectorAP},
  {(String)"insert_comment", insertCommentAP},
  {(String)"delete_previous_character", deletePreviousCharacterAP},
  {(String)"delete_next_character", deleteNextCharacterAP},
  {(String)"delete_previous_word", deletePreviousWordAP},
  {(String)"delete_to_start_of_line", deleteToStartOfLineAP},
  {(String)"delete_to_end_of_line", deleteToEndOfLineAP},
  {(String)"process_return", selfInsertAP},
  {(String)"next_field", nextFieldAP},
  {(String)"previous_field", previousFieldAP},
  {(String)"process_up", processUpAP},
  {(String)"process_down", processDownAP},
  {(String)"forward_character", forwardCharacterAP},
  {(String)"backward_character", backwardCharacterAP},
  {(String)"forward_word", forwardWordAP},
  {(String)"backward_word", backwardWordAP},
  {(String)"beginning_of_line", beginningOfLineAP},
  {(String)"end_of_line", endOfLineAP},
  {(String)"beginning_of_file", beginningOfFileAP},
  {(String)"end_of_file", endOfFileAP},
  {(String)"next_page", nextPageAP},
  {(String)"previous_page", previousPageAP},
  {(String)"select_all", selectAllAP},
  {(String)"deselect_all", deselectAllAP},
  {(String)"insert_string", insertStringAP},
  {(String)"hide_signals", hideSignalsAP},
  {(String)"show_signals", showSignalsAP},
  {(String)"post_bg_menu", postBGMenuAP},
};

/** Action to move the cursor to the click location
 */
static void grabFocusAP(Widget w, XEvent *event, String *args, Cardinal *nArgs)
{
  TR_DEBUG1(PATTERN_TOOL, BIT_19, 0, "grabFocusAP(%X) ", 
	    w );
  
    XmProcessTraversal(w, XmTRAVERSE_CURRENT);
    
    // Find out in what vector, field, and position the mouse was clicked
    PatDispWidget pw = (PatDispWidget)w;
    XButtonEvent *e = (XButtonEvent *)event;
    int vector = 0, field = 0, pos = 0;
    PDXYToPos((PatDispWidget)w, e->x, e->y, CURSOR_POS, &vector, &field,
	    &pos);
    
    // If it's beyond the end, or an empty pattern, do nothing
    if (field == PDFV_NO_FIELD || pw->patDisp.data->NVectors() == 0)
	return;
    
    // Indicate state for future events, PRIMARY_CLICKED indicates that
    // the proper initialization has been done for primary dragging and/or
    // multi-clicking.  Also record the timestamp for multi-click processing
    pw->patDisp.dragState = field == PDFV_HEADER ?
	    HEADER_CLICKED : PRIMARY_CLICKED;
    Time lastBtnDown = pw->patDisp.lastBtnDown;
    pw->patDisp.lastBtnDown = e->time;
    
    // Check for possible multi-click sequence in progress
    if (pw->patDisp.multiClickState != NO_CLICKS) {
	if (e->time < lastBtnDown + XtGetMultiClickTime(XtDisplay(w))) {
	    if (field == PDFV_HEADER) {
		if (pw->patDisp.multiClickState == ONE_CLICK) {
		    selectContiguousSignals(pw);
		    return;
		} else if (pw->patDisp.multiClickState == TWO_CLICKS) {
    		    selectAllSignals(pw);
		    return;
		} else if (pw->patDisp.multiClickState > TWO_CLICKS)
    		    pw->patDisp.multiClickState = NO_CLICKS;
	    } else {
    		if (pw->patDisp.multiClickState == ONE_CLICK) {
    		    selectWord(pw);
		    return;
    		} else if (pw->patDisp.multiClickState == TWO_CLICKS) {
    		    selectFieldOrLine(pw);
    		    return;
    		} else if (pw->patDisp.multiClickState == THREE_CLICKS) {
    		    pw->patDisp.data->VectorSelect(pw->patDisp.cursorVector,
			    pw->patDisp.cursorVector+1);
    		    return;
    		} else if (pw->patDisp.multiClickState > THREE_CLICKS)
    		    pw->patDisp.multiClickState = NO_CLICKS;
	    }
	} else
    	    pw->patDisp.multiClickState = NO_CLICKS;
    }
    
    // Clear any existing selections, or, if clicked in a header,
    // select clicked signal
    if (field == PDFV_HEADER && e->x > pw->patDisp.fieldBoundaries[HF_VECTOR-1]
	    && e->x < pw->patDisp.fieldBoundaries[HF_VECTOR]) {
	HeaderHandle headerID = pw->patDisp.data->GetSignalHeaderID(vector);
	HeaderData *hdr = pw->patDisp.data->GetHeaderData(headerID);

	if ( hdr == NULL ) return; // stop crash

	int nextPos = pos + 1;
	if ((!hdr->ColumnIsVisible(pos) || hdr->ColumnIsSeparator(pos)))
	    while (nextPos < hdr->NDataColumns() &&
		    (!hdr->ColumnIsVisible(nextPos) ||
		    hdr->ColumnIsSeparator(nextPos)))
		nextPos++;
	while ((!hdr->ColumnIsVisible(pos) || hdr->ColumnIsSeparator(pos)) &&
		pos > 0  &&
		(!hdr->ColumnIsVisible(pos-1) || hdr->ColumnIsSeparator(pos-1)))
	    pos--;
	int startSignal=0, endSignal=0;
	hdr->DataColumnsToSignals(pos, nextPos, &startSignal, &endSignal);
	if (startSignal != endSignal)
	    pw->patDisp.data->HeaderSelect(headerID, startSignal, endSignal);
	else
	    pw->patDisp.data->Unselect();
    } else
	pw->patDisp.data->Unselect();
    
    // Put the cursor at the clicked position
    if (field != PDFV_HEADER && !isProhibField(pw, vector, field))
    	moveCursor(w, vector, field, pos, args, nArgs, False, True);
    
    /* Record the site of the initial button press and the initial character
       position so subsequent motion events and clicking can decide when and
       where to begin a primary selection */
    pw->patDisp.btnDownX = e->x;
    pw->patDisp.btnDownY = e->y;
    pw->patDisp.anchorVector = vector;
    pw->patDisp.anchorField = field;
    pw->patDisp.anchorPos = pos;
    PDVectorXToPos(pw, vector, e->x, UNCONSTRAINED_CURSOR_POS,
	    PDFV_ALL_FIELDS, &pw->patDisp.rectAnchor);
}

/** Action called when widget gains keyboard focus
 */
static void focusInAP(Widget w, XEvent *event, String *, Cardinal *)
{
  TR_DEBUG1(PATTERN_TOOL, BIT_19, 0, "focusInAP(%X) ", 
	    w );
    PatDispWidget pw = (PatDispWidget)w;

    // I don't know why the widget gets focus-in events when it does not
    // actually have the input focus.  According to the documentation, each
    // focus in should be paired with a focus out.  This was true in Motif
    // 1.1, it is not true in Motif 1.2
    if (w != XmGetFocusWidget(w))
    	return;

    // If the timer is not already started, start it
//    fprintf(stderr, "focusing in\n");

    if (pw->patDisp.cursorBlinkRate != 0 && pw->patDisp.cursorBlinkProcID == 0) {
    	pw->patDisp.cursorBlinkProcID = XtAppAddTimeOut(
    	    	XtWidgetToApplicationContext(w),
    		pw->patDisp.cursorBlinkRate, cursorBlinkTimerProc, w);
    }
        
    // begin with cursor in drawn state
    unblankCursor(pw);

    // Call any registered focus-in callbacks
    XtCallCallbacks(w, patDispNfocusCallback, event);
}

/** Action called when widget loses keyboard focus
 */
static void focusOutAP(Widget w, XEvent *event, String *, Cardinal *)
{
  TR_DEBUG1(PATTERN_TOOL, BIT_19, 0, "focusOutAP(%X) ", 
	    w );
    PatDispWidget pw = (PatDispWidget)w;
    
//    fprintf(stderr, "focusing out\n");
    
    // Remove the cursor blinking timer procedure
    if (pw->patDisp.cursorBlinkProcID != 0)
    	XtRemoveTimeOut(pw->patDisp.cursorBlinkProcID);
    pw->patDisp.cursorBlinkProcID = 0;

    // Erase the cursor
    blankCursor(pw);

    // Call any registered focus-out callbacks
    XtCallCallbacks(w, patDispNlosingFocusCallback, event);
}

/** Move the cursor to click location without disturbing the current selection
 */
static void moveDestinationAP(Widget w, XEvent *event, String *args,
	Cardinal *nArgs)
{
  TR_DEBUG2(PATTERN_TOOL, BIT_19, 0, "moveDestinationAP(%X) RW=%d ", 
	    w, checkNonWrite(w, TRUE) );
    if (!checkNonWrite(w, TRUE))
	return;
    XmProcessTraversal(w, XmTRAVERSE_CURRENT);
    XButtonEvent *e = (XButtonEvent *)event;
    if (!checkNonWrite(w, FALSE))
	return;
    PatDispWidget pw = (PatDispWidget)w;
    int vector = 0, field = 0, pos = 0;
    PDXYToPos(pw, e->x, e->y, CURSOR_POS, &vector, &field, &pos);
    if (field == PDFV_HEADER || field == PDFV_NO_FIELD ||
	    isProhibField(pw, vector, field))
	return;
    moveCursor(w, vector, field, pos, args, nArgs, False, True, True);
}

/** Adjust the selection to track the moving mouse
 */
static void extendAdjustAP(Widget w, XEvent *event, String *args,
	Cardinal *nArgs)
{
  TR_DEBUG2(PATTERN_TOOL, BIT_19, 0, "extendAdjustAP(%X) RW=%d ", 
	    w, checkNonWrite(w, TRUE));
    PatDispWidget pw = (PatDispWidget)w;
    if (!checkNonWrite(w, TRUE))
	return;

    // Make sure the proper initialization was done on mouse down
    int dragState = pw->patDisp.dragState;
    if (dragState != PRIMARY_DRAG && dragState != PRIMARY_CLICKED &&
    	    dragState != PRIMARY_RECT_DRAG && dragState != HEADER_CLICKED &&
    	    dragState != HEADER_DRAG)
    	return;
    	
    // If the selection hasn't begun, decide whether the mouse has moved
    // far enough from the initial mouse down to be considered a drag
    XMotionEvent *e = (XMotionEvent *)event;
    int rectDrag = hasKey("rect", args, nArgs);
    if (dragState == PRIMARY_CLICKED || dragState == HEADER_CLICKED) {
    	if (abs(e->x - pw->patDisp.btnDownX) > SELECT_THRESHOLD ||
    	    	abs(e->y - pw->patDisp.btnDownY) > SELECT_THRESHOLD)
    	    dragState = dragState == HEADER_CLICKED ?
		    HEADER_DRAG : (rectDrag ? PRIMARY_RECT_DRAG : PRIMARY_DRAG);
    	else
    	    return;
	pw->patDisp.dragState = dragState;
    }
    
    // Do header dragging
    if (dragState == HEADER_DRAG) {
    	if (!checkAutoScroll(pw, e->x, e->y))
	    adjustHeaderSelection(pw, e->x, e->y);
	return;
    }
    
    // If "rect" argument has appeared or disappeared, keep dragState up
    // to date about which type of drag this is
    pw->patDisp.dragState = rectDrag ? PRIMARY_RECT_DRAG : PRIMARY_DRAG;
    
    // Record the new position for the autoscrolling timer routine, and
    // engage or disengage the timer if the mouse is in/out of the window
    if (checkAutoScroll(pw, e->x, e->y))
	return;
    
    // Adjust the selection and move the cursor
    adjustSelection(pw, e->x, e->y);
}

/** Move the cursor and extend the selection to click location
 */
static void extendStartAP(Widget w, XEvent *event, String *args,
	Cardinal *nArgs)
{
  TR_DEBUG2(PATTERN_TOOL, BIT_19, 0, "extendStartAP(%X) RW=%d ", 
	    w, checkNonWrite(w, TRUE) );
    PatDispWidget pw = (PatDispWidget)w;
    XMotionEvent *e = (XMotionEvent *)event;
    if (!checkNonWrite(w, TRUE))
	return;

    // Find out where the pointer was clicked
    int vector = 0, field = 0, pos = 0, column = 0;
    PDXYToPos((PatDispWidget)w, e->x, e->y, CURSOR_POS, &vector, &field,
	    &pos);
    if (field == PDFV_NO_FIELD)
	return;
    
    // If the user clicked in a prohibited field (the microinstruction or label
    // field of a synthetic vector), ignore the click
    if (isProhibField(pw, vector, field))
	return;
    
    // If the click was in a header, handle it here
    Selection *sel = pw->patDisp.data->GetSelection();
    if (field == PDFV_HEADER) {
	PDVectorXToPos(pw, vector, e->x, UNCONSTRAINED_CHARACTER_POS,
		PDFV_VECTOR, &column);
	pw->patDisp.anchorVector = vector;
	HeaderHandle headerID = pw->patDisp.data->GetSignalHeaderID(vector);
	HeaderData *hdr = pw->patDisp.data->GetHeaderData(headerID);
	if (sel->Selected() && sel->Type() == HEADER_SELECTION) {
   	    int startCol = hdr->SignalToDataColumn(sel->StartPos());
	    int endCol = hdr->SignalToDataColumn(sel->EndPos()) - 1;
	    pw->patDisp.anchorPos = abs(column-startCol) < abs(column-endCol) ?
		    endCol : startCol;
	} else {
	    int nextCol = hdr->VisColToDataCol(hdr->DataColToVisCol(column)+1);
	    int startSignal=0, endSignal=0;
	    hdr->DataColumnsToSignals(column, nextCol, &startSignal,&endSignal);
	    if (startSignal != endSignal)
		pw->patDisp.data->HeaderSelect(headerID, startSignal, endSignal);
	    else
		pw->patDisp.data->Unselect();
	    pw->patDisp.anchorPos = column;
	}
	pw->patDisp.dragState = HEADER_DRAG;
	pw->patDisp.multiClickState = NO_CLICKS;
	adjustHeaderSelection(pw, e->x, e->y);
	return;
    }

    // Find the new anchor point (at the opposite corner of the existing
    // selection from the mouse position) for the rest of this drag operation.
    PDVectorXToPos(pw, vector, e->x, UNCONSTRAINED_CURSOR_POS,
	    PDFV_ALL_FIELDS, &column);
    if (sel->Selected()) {
	pw->patDisp.anchorVector = abs(vector - sel->StartVector()) <
		abs(vector - sel->EndVector()) ? sel->EndVector()-1 :
	    	sel->StartVector();
    	if (sel->Type() == RECTANGULAR_SELECTION) {
    	    pw->patDisp.rectAnchor =
		    column < (sel->EndPos() + sel->StartPos()) / 2 ?
    	    	    sel->EndPos() - (overstrike(pw, sel->Field()) ? 1 : 0) :
		    sel->StartPos();
	    pw->patDisp.anchorPos = pw->patDisp.rectAnchor; //... string length
    	} else {
    	    pw->patDisp.anchorPos = pw->patDisp.rectAnchor = 
	    	    abs(pos - sel->StartPos()) < abs(pos - sel->EndPos()) ?
    		    sel->EndPos() - (overstrike(pw, sel->Field()) ? 1 : 0) :
		    sel->StartPos();
    	}
    } else {
    	pw->patDisp.anchorPos = pw->patDisp.rectAnchor = pw->patDisp.cursorPos;
	pw->patDisp.anchorVector = pw->patDisp.cursorVector;
    }
    
    // Never mind the motion threshold, go right to dragging since
    // extend-start is unambiguously the start of a selection
    pw->patDisp.dragState = hasKey("rect", args, nArgs) ? PRIMARY_RECT_DRAG :
	    PRIMARY_DRAG;
    
    // Don't do by-word or by-line adjustment, just by character
    pw->patDisp.multiClickState = NO_CLICKS;
    
    // Make the selection (this is somewhat wasteful, since we've already
    // calculated all the positions, but performance doesn't matter here).
    adjustSelection(pw, e->x, e->y);
}

/** Finish a click or drag operation
 */
static void extendEndAP(Widget w, XEvent *event, String *,
	Cardinal *)
{
 TR_DEBUG2(PATTERN_TOOL, BIT_19, 0, "extendEndAP(%X) RW=%d", 
	   w, checkNonWrite(w, TRUE) );
    if (!checkNonWrite(w, TRUE))
	return;
    XButtonEvent *e = (XButtonEvent *)event;
    PatDispWidget pw = (PatDispWidget)w;
    int dragState = pw->patDisp.dragState;
    if ((dragState == PRIMARY_CLICKED || dragState == HEADER_CLICKED) &&
	    pw->patDisp.lastBtnDown <= e->time +
	    XtGetMultiClickTime(XtDisplay(w)))
    	pw->patDisp.multiClickState++;
    endDrag(w);
}

/** Cancel a drag operation in progress
 */
static void processCancelAP(Widget w, XEvent *, String *,
	Cardinal *)
{
 TR_DEBUG2(PATTERN_TOOL, BIT_19, 0, "processCancelAP(%X) RW=%d ", 
	   w,checkNonWrite(w, TRUE)  );
    if (!checkNonWrite(w, TRUE))
	return;
    cancelDrag(w);
}

/** Mouse down on boundary drag button (middle mouse button)
 */
static void boundaryDragStartAP(Widget w, XEvent *event, String *,
	Cardinal *)
{
 TR_DEBUG2(PATTERN_TOOL, BIT_19, 0, "boundaryDragStartAP(%X) RW=%d ", 
	    w,checkNonWrite(w, TRUE) );
    if (!checkNonWrite(w, TRUE))
	return;

    // Find the closest field boundary or the top header boundary
    PatDispWidget pw = (PatDispWidget)w;
    XButtonEvent *e = (XButtonEvent *)event;
    int dist = 0, minFieldDist = INT_MAX, minField = INT_MAX;
    for (int i=0; i<N_PAT_HORIZ_FIELDS-1; i++) {
	if (!PDHiddenField(pw, i)) {
	    dist = abs(e->x - pw->patDisp.fieldBoundaries[i]);
	    if (dist < minFieldDist) {
		minFieldDist = dist;
		minField = i;
	    }
	}
    }
    int hdrDist = abs(e->y - pw->patDisp.topHeaderHeight);
    
    // If the mouse-down was near a field boundary, begin dragging by
    // recording the site of the initial button press and saving the
    // original positions of the boundaries being dragged
    if (minFieldDist <= BOUNDARY_PICK_DIST && minFieldDist < hdrDist) {
	pw->patDisp.btnDownX = e->x;
	pw->patDisp.btnDownY = e->y;
	pw->patDisp.dragState = DRAGGING_FIELD_BOUNDARY;
	pw->patDisp.dragField = minField;
	memcpy(pw->patDisp.dragOrigFieldBoundaries, pw->patDisp.fieldBoundaries,
		sizeof(pw->patDisp.fieldBoundaries));
    } else if (hdrDist <= BOUNDARY_PICK_DIST) {
	pw->patDisp.btnDownX = e->x;
	pw->patDisp.btnDownY = e->y;
	pw->patDisp.dragState = DRAGGING_HEADER_BOUNDARY;
	pw->patDisp.dragOrigHeaderHeight = pw->patDisp.topHeaderHeight;
    }
}

/** Process dragging on boundary drag button (middle mouse button)
 */
static void boundaryDragAdjustAP(Widget w, XEvent *event, String *,
	Cardinal *)
{
 TR_DEBUG2(PATTERN_TOOL, BIT_19, 0, "boundaryDragAdjustAP(%X) RW=%d ", 
	   w, checkNonWrite(w, TRUE) );
    if (!checkNonWrite(w, TRUE))
	return;
    
    // Move the clicked field boundary to the cursor location
    PatDispWidget pw = (PatDispWidget)w;
    XButtonEvent *e = (XButtonEvent *)event;
    if (pw->patDisp.dragState == DRAGGING_FIELD_BOUNDARY) {
	int field = pw->patDisp.dragField;
	memcpy(pw->patDisp.fieldBoundaries, pw->patDisp.dragOrigFieldBoundaries,
		sizeof(pw->patDisp.fieldBoundaries));
	PDAdjustFieldBoundary(pw, field, e->x);
    } else if (pw->patDisp.dragState == DRAGGING_HEADER_BOUNDARY)
	PDUpdateTopHeaderHeight(pw, True, Max(5, e->y));
	
}

/** Move the cursor to the clicked location, and insert the primary selection
 */
static void copyToAP(Widget w, XEvent *event, String *args, Cardinal *nArgs)
{
 TR_DEBUG2(PATTERN_TOOL, BIT_19, 0, "copyToAP(%X) RW=%d", 
	   w,  checkNonWrite(w, TRUE));
    if (!checkNonWrite(w, FALSE))
	return;
    endDrag(w);
    
    // Find the cursor position implied by the click and move the cursor there
    PatDispWidget pw = (PatDispWidget)w;
    XButtonEvent *e = (XButtonEvent *)event;
    int vector = 0, field = 0, pos = 0;
    PDXYToPos(pw, e->x, e->y, CURSOR_POS, &vector, &field, &pos);
    if (field == PDFV_HEADER || isProhibField(pw, vector, field))
	return;
    moveCursor(w, vector, field, pos, args, nArgs, False, True, True);
    
    // Check for local selection
    Selection *sel = pw->patDisp.data->GetSelection();
    if (sel->Selected() && sel->Type() != HEADER_SELECTION) {
	int textType = 0;
	char *textToCopy = pw->patDisp.data->GetSelected(&textType);
	insertAtCursor(w, textToCopy, textType, False, args, nArgs);
	delete [] textToCopy;
	return;
    }

    // Check other windows, apps
    static Atom targets[2] = {XA_STRING, 0};
    if (targets[1] == 0)
	targets[1] = XInternAtom(XtDisplay(w), "VECTOR_TEXT", False);
    static XtPointer clientData[2] = {NULL, NULL};
    XtGetSelectionValues(w, XA_PRIMARY, targets, 2, getSelectionCB,
   	    clientData, e->time);
}

/** If boundary dragging is going on, finish that up, otherwise do copy-to
 */
static void copyToOrEndDragAP(Widget w, XEvent *event, String *args,
    	Cardinal *nArgs)
{
 TR_DEBUG2(PATTERN_TOOL, BIT_19, 0, "copyToOrEndDragAP(%X) RW=%d", 
	   w,checkNonWrite(w, FALSE) );
    if (!checkNonWrite(w, FALSE))
	return;
    if (((PatDispWidget)w)->patDisp.dragState == NOT_CLICKED)
	copyToAP(w, event, args, nArgs);
    else
    	((PatDispWidget)w)->patDisp.dragState = NOT_CLICKED;
}

/** Move the cursor to the clicked location, insert the primary selection,
 and delete the original selection from it's source (possibly in another
 application).
*/
static void moveToAP(Widget w, XEvent *event, String *args, Cardinal *nArgs)
{
 TR_DEBUG2(PATTERN_TOOL, BIT_19, 0, "moveToAP(%X) RW=%d ", 
	   w, checkNonWrite(w, FALSE) );
    if (!checkNonWrite(w, FALSE))
	return;
    endDrag(w);
    
    // Find the cursor position implied by the click and move the cursor there
    PatDispWidget pw = (PatDispWidget)w;
    XButtonEvent *e = (XButtonEvent *)event;
    int vector = 0, field = 0, pos = 0;
    PDXYToPos(pw, e->x, e->y, CURSOR_POS, &vector, &field, &pos);
    if (field == PDFV_HEADER || isProhibField(pw, vector, field))
	return;
    moveCursor(w, vector, field, pos, args, nArgs, False, True, True);
    
    // Check for local selection
    Selection *sel = pw->patDisp.data->GetSelection();
    if (sel->Selected() && sel->Type() != HEADER_SELECTION) {
	int textType=0;
	char *textToCopy = pw->patDisp.data->GetSelected(&textType);
	insertAtCursor(w, textToCopy, textType, False, args, nArgs);
	pw->patDisp.data->DeleteSelected(overstrike(pw, sel->Field()));
	delete [] textToCopy;
	return;
    }

    // Check other windows, apps
    static Atom targets[3] = {XA_STRING, 0, 0};
    if (targets[1] == 0) {
	targets[1] = XInternAtom(XtDisplay(w), "VECTOR_TEXT", False);
    	targets[2] = XInternAtom(XtDisplay(w), "DELETE", False);
    }
    static XtPointer clientData[2] = {NULL, NULL};
    XtGetSelectionValues(w, XA_PRIMARY, targets, 3, getSelectionCB,
   	    clientData, e->time);
}

/** If boundary dragging is going on, finish that up, otherwise do move-to
 */
static void moveToOrEndDragAP(Widget w, XEvent *event, String *args,
    	Cardinal *nArgs)
{
 TR_DEBUG2(PATTERN_TOOL, BIT_19, 0, "moveToOrEndDragAP(%X) RW=%d ", 
	   w,checkNonWrite(w, FALSE) );
    if (!checkNonWrite(w, FALSE))
	return;
    if (((PatDispWidget)w)->patDisp.dragState == NOT_CLICKED)
	moveToAP(w, event, args, nArgs);
    else
    	((PatDispWidget)w)->patDisp.dragState = NOT_CLICKED;
}

/** End (left button) mouse drag
 */
static void endDragAP(Widget w, XEvent *, String *, Cardinal *)
{
 TR_DEBUG2(PATTERN_TOOL, BIT_19, 0, "endDragAP(%X) RW=%d ", 
	    w,checkNonWrite(w, TRUE ) );
    if (!checkNonWrite(w, TRUE))
	return;
    endDrag(w);
}

/** Paste the clipboard at the current cursor position or selection
 */
static void pasteClipboardAP(Widget w, XEvent *, String *,
	Cardinal *)
{
 TR_DEBUG2(PATTERN_TOOL, BIT_19, 0, "pasteClipboardAP(%X) RW=%d", 
	    w,checkNonWrite(w, FALSE) );
    if (!checkNonWrite(w, FALSE))
	return;
    PatDispPasteClipboard(w);
}

/** Copy the current selection to the clipboard
 */
static void copyClipboardAP(Widget w, XEvent *, String *,
	Cardinal *)
{
 TR_DEBUG2(PATTERN_TOOL, BIT_19, 0, "copyClipboardAP(%X) RW=%d", 
	   w, checkNonWrite(w, FALSE) );
    if (!checkNonWrite(w, FALSE))
	return;
    PatDispCopyClipboard(w);
}

/** Copy the current selection to the clipboard and then delete
 */
static void cutClipboardAP(Widget w, XEvent *, String *,
	Cardinal *)
{
 TR_DEBUG2(PATTERN_TOOL, BIT_19, 0, "cutClipboardAP(%X) RW=%d", 
	   w, checkNonWrite(w, FALSE) );
    if (!checkNonWrite(w, FALSE))
	return;
    PatDispCutClipboard(w);
}

/** Insert argument text string at the cursor or selection
 */
static void insertStringAP(Widget w, XEvent *, String *args,
	Cardinal *nArgs)
{
 TR_DEBUG2(PATTERN_TOOL, BIT_19, 0, "insertStringAP(%X) RW=%d", 
	   w, checkNonWrite(w, FALSE) );
    //... test this
    if (!checkNonWrite(w, FALSE))
	return;
    if (*nArgs == 0)
    	return;
    cancelDrag(w);
    char *cleanString = strdup(args[0]);
    cleanCtrlChars(cleanString);
    insertAtCursor(w, cleanString, PLAIN_TEXT, True, args, nArgs);
    free(cleanString);
}

/** Insert key-event characters at the cursor or selection
 */
static void selfInsertAP(Widget w, XEvent *event, String *args,
	Cardinal *nArgs)
{
 TR_DEBUG2(PATTERN_TOOL, BIT_19, 0, "selfInsertAP(%X) RW=%d", 
	   w, checkNonWrite(w, FALSE) );
    if (!checkNonWrite(w, FALSE))
	return;
    char chars[20];
    KeySym keysym;
    static XComposeStatus compose = {NULL, 0};
    int nChars = XLookupString((XKeyEvent *)event, chars, 19, &keysym, &compose);
    if (nChars == 0)
    	return;

    cancelDrag(w);
    chars[nChars] = '\0';
    cleanCtrlChars(chars);
    insertAtCursor(w, chars, PLAIN_TEXT, True, args, nArgs);
}

/** Insert a new vector or a new line in a comment
 */
static void insertVectorAP(Widget w, XEvent *, String *args,
	Cardinal *nArgs)
{
 TR_DEBUG2(PATTERN_TOOL, BIT_19, 0, "insertVectorAP(%X) RW=%d", 
	   w, checkNonWrite(w, FALSE) );
    if (!checkNonWrite(w, FALSE))
	return;
    cancelDrag(w);
    PatDispWidget pw = (PatDispWidget)w;
    if (isCommentField(pw->patDisp.cursorField))
	insertAtCursor(w, "\n", PLAIN_TEXT, True, args, nArgs);
    else
	PatDispInsertVector(w, hasKey("before", args, nArgs));
}

/** Insert a new comment after the current vector (though attached to the
 next vector, unless it's the last).  Keyword "before" attaches above
 instead.
*/
static  void insertCommentAP(Widget w, XEvent *, String *args,
	Cardinal *nArgs)
{
 TR_DEBUG2(PATTERN_TOOL, BIT_19, 0, "insertCommentAP(%X) RW=%d", 
	   w,checkNonWrite(w, FALSE) );
    if (!checkNonWrite(w, FALSE))
	return;
   PatDispInsertComment(w, hasKey("before", args, nArgs)); 
}

/** Move the cursor to the next field to the right or down
 */
static void nextFieldAP(Widget w, XEvent *, String *args,
	Cardinal *nArgs)
{
 TR_DEBUG2(PATTERN_TOOL, BIT_19, 0, "nextFieldAP(%X) RW=%d", 
	   w, checkNonWrite(w, TRUE) );
    if (!checkNonWrite(w, TRUE))
	return;
    PatDispWidget pw = (PatDispWidget)w;
    int vector = pw->patDisp.cursorVector;
    int field = pw->patDisp.cursorField;
    int cursorPos=0;
    if (!nextField(pw, &vector, &field, &cursorPos)) {
	XBell(XtDisplay(w), 0);
	return;
    }
    moveCursor(w, vector, field, cursorPos, args, nArgs);
}

/** Move the cursor to the next field to the left or up
 */
static void previousFieldAP(Widget w, XEvent *, String *args,
	Cardinal *nArgs)
{
 TR_DEBUG2(PATTERN_TOOL, BIT_19, 0, "previousFieldAP(%X) RW=%d", 
	   w, checkNonWrite(w, TRUE) );
    if (!checkNonWrite(w, TRUE))
	return;
    PatDispWidget pw = (PatDispWidget)w;
    int vector = pw->patDisp.cursorVector;
    int field = pw->patDisp.cursorField;
    int cursorPos=0;
    if (!prevField(pw, &vector, &field, &cursorPos)) {
	XBell(XtDisplay(w), 0);
	return;
    }
    moveCursor(w, vector, field, cursorPos, args, nArgs);
}

/** Move the cursor to the end of the current line
 */
static void endOfLineAP(Widget w, XEvent *, String *args, Cardinal *nArgs)
{
 TR_DEBUG2(PATTERN_TOOL, BIT_19, 0, "endOfLineAP(%X) RW=%d", 
	   w, checkNonWrite(w, TRUE) );
    if (!checkNonWrite(w, TRUE))
	return;
    PatDispWidget pw = (PatDispWidget)w;
    char *string = pw->patDisp.data->GetFieldString(pw->patDisp.cursorVector,
	    pw->patDisp.cursorField);
    moveCursor(w, pw->patDisp.cursorVector, pw->patDisp.cursorField,
	    endOfLine(string, pw->patDisp.cursorPos), args, nArgs,
	    False, True);
    delete [] string;
}

/** Move the cursor to the end of the current line
 */
static void beginningOfLineAP(Widget w, XEvent *, String *args,
	Cardinal *nArgs)
{
 TR_DEBUG2(PATTERN_TOOL, BIT_19, 0, "beginningOfLineAP(%X) RW=%d", 
	   w,checkNonWrite(w, TRUE) );
    if (!checkNonWrite(w, TRUE))
	return;
    PatDispWidget pw = (PatDispWidget)w;
    char *string = pw->patDisp.data->GetFieldString(pw->patDisp.cursorVector,
	    pw->patDisp.cursorField);
    moveCursor(w, pw->patDisp.cursorVector, pw->patDisp.cursorField,
	    startOfLine(string, pw->patDisp.cursorPos), args, nArgs);
    delete [] string;
}

/** Delete the character before the cursor
 */
static void deletePreviousCharacterAP(Widget w, XEvent *, String *args,
	Cardinal *nArgs)
{
 TR_DEBUG2(PATTERN_TOOL, BIT_19, 0, "deletePreviousCharacterAP(%X) RW=%d", 
	   w, checkNonWrite(w, FALSE) );
    if (!checkNonWrite(w, FALSE))
	return;
    cancelDrag(w);
    
    // Delete selection if one exists, or empty full-width comment if the
    // cursor is in one
    PatDispWidget pw = (PatDispWidget)w;

    if (deletePendingSelection(w) || deleteCommentIfEmpty(w))
    	return;

    // For vertical cursor motion, delete the character on top of the cursor
    int cursorPos = pw->patDisp.cursorPos;
    int cursorVector = pw->patDisp.cursorVector;
    int cursorField = pw->patDisp.cursorField;
    if (pw->patDisp.moveVertical && (cursorField == PDFV_VECTOR 
				     || cursorField == PDFV_DSP
				     || cursorField == PDFV_SYNC)) {
	if (cursorVector == 0) { 
	    XBell(XtDisplay(w), 0);
    	    return;
	}
	int vector = cursorVector - 1;
	int fieldLength = pw->patDisp.data->FieldLength(vector, cursorField);
	if (cursorPos < fieldLength && !overstrike(pw, cursorField))
	    pw->patDisp.data->ReplaceInField(vector, cursorField,
		    cursorPos, cursorPos+1, "");
	moveCursor(w, vector, cursorField, Min(fieldLength, cursorPos), args,
		nArgs, True);
	return;
    }
    
    // Beep and return if already at the start of the field
    if (cursorPos == 0) {
    	XBell(XtDisplay(w), 0);
    	return;
    }
    
    // Delete the character before the cursor (except in overstrike mode,
    // delete only if at the end of the field or line) and move backwards
    if (!overstrike(pw, cursorField) || cursorPos ==
	    pw->patDisp.data->FieldLength(cursorVector, cursorField))
	pw->patDisp.data->ReplaceInField(cursorVector, cursorField,
		cursorPos-1, cursorPos, "");
    else if (overstrike(pw, cursorField) && isCommentField(cursorField)) {
	char *string = pw->patDisp.data->GetFieldString(cursorVector,
		cursorField);
	if (string[cursorPos] == '\n')
	    pw->patDisp.data->ReplaceInField(cursorVector, cursorField,
		    cursorPos-1, cursorPos, "");
	delete [] string;
    }
    moveCursor(w, cursorVector, cursorField, cursorPos-1, args, nArgs, True);
}

/** Delete the character after (under) the cursor
 */
static void deleteNextCharacterAP(Widget w, XEvent *, String *args,
	Cardinal *nArgs)
{
 TR_DEBUG2(PATTERN_TOOL, BIT_19, 0, "deleteNextCharacterAP(%X) RW=%d", 
	   w, checkNonWrite(w, FALSE) );
    if (!checkNonWrite(w, FALSE))
	return;
    cancelDrag(w);
    
    // Delete selection if one exists, or empty full-width comment if the
    // cursor is in one
    PatDispWidget pw = (PatDispWidget)w;
    if (deletePendingSelection(w) || deleteCommentIfEmpty(w))
    	return;
	
    // Beep and return if already at the end of the field
    int cursorVector = pw->patDisp.cursorVector;
    int cursorPos = pw->patDisp.cursorPos;
    int cursorField = pw->patDisp.cursorField;
    int fieldLength = pw->patDisp.data->FieldLength(cursorVector,cursorField);
    if (cursorPos >= fieldLength || isCommentField(cursorField) &&
	    cursorPos >= fieldLength - 1) {
    	XBell(XtDisplay(w), 0);
    	return;
    }
    
    // Delete the character after the cursor (except in overstrike mode,
    // delete only the last character of the field or line)
    if (overstrike(pw, cursorField) && cursorPos != fieldLength-1) {
	if (isCommentField(cursorField)) {
	    char *string = pw->patDisp.data->GetFieldString(cursorVector,
		    cursorField);
	    int atEOL = cursorPos < fieldLength && string[cursorPos] == '\n';
	    delete []string;
	    if (atEOL) {
		moveCursor(w, cursorVector, cursorField, cursorPos+1,
			args, nArgs, True, True);
		return;
	    }
	}
	pw->patDisp.data->ReplaceInField(cursorVector, cursorField,
		    cursorPos, cursorPos+1, " ");
	if (pw->patDisp.moveVertical && (cursorField == PDFV_VECTOR 
					 || cursorField == PDFV_DSP
					 || cursorField == PDFV_SYNC ))
	    moveCursor(w, Min(cursorVector+1, pw->patDisp.data->NVectors()),
		    cursorField, cursorPos, args, nArgs, True, True);
	else
	    moveCursor(w, cursorVector, cursorField, cursorPos+1, args,
		    nArgs, True, True);
    } else {
	pw->patDisp.data->ReplaceInField(cursorVector, cursorField,
		cursorPos, cursorPos+1, "");
	if (pw->patDisp.moveVertical && (cursorField == PDFV_VECTOR
					 || cursorField == PDFV_DSP
					 || cursorField == PDFV_SYNC ))
	    moveCursor(w, Min(cursorVector+1, pw->patDisp.data->NVectors()),
		    cursorField, cursorPos, args, nArgs, True, True);
    }
}

/** Delete from the cursor position to the beginning of a word
 */
static void deletePreviousWordAP(Widget w, XEvent *, String *args,
	Cardinal *nArgs)
{
 TR_DEBUG2(PATTERN_TOOL, BIT_19, 0, "deletePreviousWordAP(%X) RW=%d", 
	   w, checkNonWrite(w, FALSE) );
    if (!checkNonWrite(w, FALSE))
	return;
    cancelDrag(w);
    
    // Delete selection if one exists, or empty full-width comment if the
    // cursor is in one
    PatDispWidget pw = (PatDispWidget)w;
    if (deletePendingSelection(w) || deleteCommentIfEmpty(w))
    	return;
	
    // Beep and return if already at the start of the field
    if (pw->patDisp.cursorPos == 0) {
    	XBell(XtDisplay(w), 0);
    	return;
    }
    
    // Delete to the start of the word (except in overstrike mode,
    // delete only if at the end of the field or line) and move backwards
    int cursorPos = pw->patDisp.cursorPos;
    int cursorField = pw->patDisp.cursorField;
    int cursorVector = pw->patDisp.cursorVector;
    char *string = pw->patDisp.data->GetFieldString(cursorVector, cursorField);
    int atEOL = string[cursorPos] == '\n';
    int wordStart = cursorPos;
    while (strchr(" \t\n", string[wordStart-1]) != NULL && wordStart != 0)
    	wordStart--;
    wordStart = startOfWord(string, wordStart);
    delete []string;
    string = NULL;
    if ((!overstrike(pw, cursorField) || cursorPos ==
	    pw->patDisp.data->FieldLength(cursorVector,cursorField)) || atEOL &&
	    overstrike(pw, cursorField) && isCommentField(cursorField))
	pw->patDisp.data->ReplaceInField(cursorVector, cursorField,
		wordStart, cursorPos, "");
    moveCursor(w, cursorVector, cursorField, wordStart, args, nArgs, True);
}

/** Delete from the cursor position to the beginning of the line
 */
static void deleteToStartOfLineAP(Widget w, XEvent *, String *args,
	Cardinal *nArgs)
{
 TR_DEBUG2(PATTERN_TOOL, BIT_19, 0, "deleteToStartOfLineAP(%X) RW=%d", 
	   w, checkNonWrite(w, FALSE) );
    if (!checkNonWrite(w, FALSE))
	return;
    cancelDrag(w);
    
    // Delete selection if one exists, or empty full-width comment if the
    // cursor is in one
    PatDispWidget pw = (PatDispWidget)w;
    if (deletePendingSelection(w) || deleteCommentIfEmpty(w))
    	return;
	
    // Beep and return if already at the start of the field
    if (pw->patDisp.cursorPos == 0) {
    	XBell(XtDisplay(w), 0);
    	return;
    }
    
    // Delete to the start of the line (except in overstrike mode,
    // delete only if at the end of the field or line) and move backwards
    int cursorPos = pw->patDisp.cursorPos;
    int cursorField = pw->patDisp.cursorField;
    int cursorVector = pw->patDisp.cursorVector;
    char *string = pw->patDisp.data->GetFieldString(cursorVector, cursorField);
    int atEOL = string[cursorPos] == '\n';
    int lineStart = string[cursorPos-1] == '\n' ? cursorPos-1:
	    startOfLine(string, cursorPos);
    delete [] string;
    if ((!overstrike(pw, cursorField) || cursorPos ==
	    pw->patDisp.data->FieldLength(cursorVector,cursorField)) || atEOL &&
	    overstrike(pw, cursorField) && isCommentField(cursorField))
	pw->patDisp.data->ReplaceInField(cursorVector, cursorField,
		lineStart, cursorPos, "");
    moveCursor(w, cursorVector, cursorField, lineStart, args, nArgs,
	    True);
}

/** Delete from the cursor position to the end of the line
 */
static void deleteToEndOfLineAP(Widget w, XEvent *, String *args,
	Cardinal *nArgs)
{
 TR_DEBUG2(PATTERN_TOOL, BIT_19, 0, "deleteToEndOfLineAP(%X) RW=%d", 
	   w, checkNonWrite(w, FALSE) );
    if (!checkNonWrite(w, FALSE))
	return;
    cancelDrag(w);
    
    // Delete selection if one exists, or empty full-width comment if the
    // cursor is in one
    PatDispWidget pw = (PatDispWidget)w;
    if (deletePendingSelection(w) || deleteCommentIfEmpty(w))
    	return;
	
    // Beep and return if already at the end of the field
    int cursorVector = pw->patDisp.cursorVector;
    int cursorPos = pw->patDisp.cursorPos;
    int cursorField = pw->patDisp.cursorField;
    int fieldLength = pw->patDisp.data->FieldLength(cursorVector, cursorField);
    if (cursorPos >= fieldLength || isCommentField(cursorField) &&
	    cursorPos >= fieldLength - 1) {
    	XBell(XtDisplay(w), 0);
    	return;
    }
    
    // Delete the character after the cursor (except in overstrike mode,
    // delete only the last character of the field or line)
    char *string = pw->patDisp.data->GetFieldString(cursorVector, cursorField);
    int atEOL = string[cursorPos] == '\n';
    int lineEnd = string[cursorPos] == '\n' ? cursorPos+1:
	    endOfLine(string, cursorPos);
    delete [] string;
    if (overstrike(pw, cursorField) && cursorPos != fieldLength-1) {
	if (isCommentField(cursorField)) {
	    if (atEOL) {
		moveCursor(w, cursorVector, cursorField, cursorPos+1,
			args, nArgs, True, True);
		return;
	    }
	}
	int replaceLen = lineEnd - cursorPos;
	char *replaceStr = new char[replaceLen+1];
	int i = 0;
	for (i=0; i<replaceLen; i++)
	    replaceStr[i] = ' ';
	replaceStr[i] = '\0';
	pw->patDisp.data->ReplaceInField(cursorVector, cursorField,
		    cursorPos, lineEnd, replaceStr);
	delete [] replaceStr;
	moveCursor(w, cursorVector, cursorField, lineEnd, args,
		nArgs, True, True);
    } else
	pw->patDisp.data->ReplaceInField(cursorVector, cursorField,
		cursorPos, lineEnd, "");
}

/** Move the cursor forward one character
 */
static void forwardCharacterAP(Widget w, XEvent *, String *args,
	Cardinal *nArgs)
{
 TR_DEBUG1(PATTERN_TOOL, BIT_19, 0, "forwardCharacterAP(%X) ", 
	    w );
    if (!checkNonWrite(w, TRUE))
	return;
    PatDispWidget pw = (PatDispWidget)w;
    int cursorPos = pw->patDisp.cursorPos;
    int cursorField = pw->patDisp.cursorField;
    int cursorVector = pw->patDisp.cursorVector;
    
    cancelDrag(w);
    
    // Move forward one character, limited by length of field.  Cursor is
    // stopped at the character before the last in full-width comments,
    // because of the mandatory terminating newline
    int fieldLen = pw->patDisp.data->FieldLength(cursorVector, cursorField);
    if (cursorPos >= fieldLen || isCommentField(cursorField) &&
	    cursorPos == fieldLen - 1) {
	XBell(XtDisplay(w), 0);
	return;
    }
    moveCursor(w, cursorVector, cursorField,
    	    cursorPos+1, args, nArgs, False, True);
}

/** Move the cursor backward one character
 */
static void backwardCharacterAP(Widget w, XEvent *, String *args,
	Cardinal *nArgs)
{
 TR_DEBUG1(PATTERN_TOOL, BIT_19, 0, "backwardCharacterAP(%X) ", 
	    w );
    if (!checkNonWrite(w, TRUE))
	return;
    cancelDrag(w);
    
    // Move backward one character, limited to start of field
    PatDispWidget pw = (PatDispWidget)w;
    if (pw->patDisp.cursorPos == 0) {
	XBell(XtDisplay(w), 0);
	return;
    }
    moveCursor(w, pw->patDisp.cursorVector, pw->patDisp.cursorField,
    	    Max(pw->patDisp.cursorPos-1, 0), args, nArgs, True);
}

/** Move the cursor forward by one word
 */
static void forwardWordAP(Widget w, XEvent *, String *args,
	Cardinal *nArgs)
{
 TR_DEBUG1(PATTERN_TOOL, BIT_19, 0, "forwardWordAP(%X) ", 
	    w );
    if (!checkNonWrite(w, TRUE))
	return;
    PatDispWidget pw = (PatDispWidget)w;
    int cursorPos = pw->patDisp.cursorPos;
    int cursorField = pw->patDisp.cursorField;
    int cursorVector = pw->patDisp.cursorVector;
    
    cancelDrag(w);
    
    // Move forward one word, limited by length of field.  Cursor is
    // stopped at the character before the last in full-width comments,
    // because of the mandatory terminating newline
    int fieldLen = pw->patDisp.data->FieldLength(cursorVector, cursorField);
    if (cursorPos >= fieldLen || isCommentField(cursorField) &&
	    cursorPos == fieldLen - 1) {
	XBell(XtDisplay(w), 0);
	return;
    }
    char *string = pw->patDisp.data->GetFieldString(cursorVector, cursorField);
    int atEOL = string[cursorPos] == '\n';
    int wordEnd = cursorPos;
    while (strchr(" \t\n", string[wordEnd]) != NULL && string[wordEnd] != '\0')
    	wordEnd++;
    wordEnd = endOfWord(string, wordEnd);
    delete []string;
    string = NULL;
    moveCursor(w, pw->patDisp.cursorVector, pw->patDisp.cursorField,
    	    wordEnd, args, nArgs, False, True);
}

/** Move the cursor backward by one word
 */
static void backwardWordAP(Widget w, XEvent *, String *args,
	Cardinal *nArgs)
{
 TR_DEBUG1(PATTERN_TOOL, BIT_19, 0, "backwardWordAP(%X) ", 
	    w );
    if (!checkNonWrite(w, TRUE))
	return;
    cancelDrag(w);
    PatDispWidget pw = (PatDispWidget)w;
    int cursorPos = pw->patDisp.cursorPos;
    int cursorField = pw->patDisp.cursorField;
    int cursorVector = pw->patDisp.cursorVector;
    char *string = pw->patDisp.data->GetFieldString(cursorVector, cursorField);
    int wordStart = cursorPos;
    while (strchr(" \t\n", string[wordStart-1]) != NULL && wordStart != 0)
    	wordStart--;
    wordStart = startOfWord(string, wordStart);
    delete []string;
    moveCursor(w, cursorVector, cursorField, wordStart, args, nArgs,
	    True);
}

/** Move the cursor up one line
 */
static void processUpAP(Widget w, XEvent *, String *args, Cardinal *nArgs)
{
 TR_DEBUG1(PATTERN_TOOL, BIT_19, 0, "processUpAP(%X) ", 
	    w );
    if (!checkNonWrite(w, TRUE))
	return;
    cancelDrag(w);
    
    // Find the current line and column of the cursor
    PatDispWidget pw = (PatDispWidget)w;
    int cursorColumn = 0;
    int cursorLine = PDPosToLine(pw, pw->patDisp.cursorVector,
	    pw->patDisp.cursorField, pw->patDisp.cursorPos, &cursorColumn);
    if (pw->patDisp.cursorPreferredCol != -1)
	cursorColumn = pw->patDisp.cursorPreferredCol;
   
    // Move up 1 line, beep and return if already at top
    int newVector = 0, newLine = 0, actualLines = 0;
    PDCountBackwardNLines(pw, 1, pw->patDisp.cursorVector, cursorLine,
	    &newVector, &newLine, &actualLines);
    if (actualLines != 1) {
	XBell(XtDisplay(w), 0);
	return;
    }
    
    // If that puts the cursor on a header or prohibited field, continue up
    int newField = 0;
    int newPos = PDLineToPos(pw, newVector, newLine, cursorColumn, &newField);
    while (newField == PDFV_HEADER || isProhibField(pw, newVector, newField)) {
	PDCountBackwardNLines(pw, 1, newVector, newLine,
	    	&newVector, &newLine, &actualLines);
	if (actualLines != 1) {
	    XBell(XtDisplay(w), 0);
	    return;
	}
	newPos = PDLineToPos(pw, newVector, newLine, cursorColumn, &newField);
    }
    
    // Move the cursor to the new location
    moveCursor(w, newVector, newField, newPos, args, nArgs);
    
    // Establish or re-establish preferred cursor column
    pw->patDisp.cursorPreferredCol = cursorColumn;
}

/** Move the cursor down one line
 */
static void processDownAP(Widget w, XEvent *, String *args,
	Cardinal *nArgs)
{
 TR_DEBUG1(PATTERN_TOOL, BIT_19, 0, "processDownAP(%X) ", 
	    w );
    if (!checkNonWrite(w, TRUE))
	return;
    cancelDrag(w);
    
    PatDispWidget pw = (PatDispWidget)w;
    int cursorColumn=0;
    int cursorLine = PDPosToLine(pw, pw->patDisp.cursorVector,
	    pw->patDisp.cursorField, pw->patDisp.cursorPos, &cursorColumn);
    if (pw->patDisp.cursorPreferredCol != -1)
	cursorColumn = pw->patDisp.cursorPreferredCol;
    
    // Move down 1 line, beep and return if already at bottom
    int newVector = 0, newLine = 0, actualLines = 0;
    PDCountNLines(pw, 1, pw->patDisp.cursorVector, cursorLine, &newVector,
	    &newLine, &actualLines);
    if (actualLines != 1) {
	XBell(XtDisplay(w), 0);
	return;
    }
    int newField = 0;
    int newPos = PDLineToPos(pw, newVector, newLine, cursorColumn,&newField);
    while (newField == PDFV_HEADER || isProhibField(pw, newVector, newField)) {
	PDCountNLines(pw, 1, newVector, newLine, &newVector, &newLine,
		&actualLines);
	if (actualLines != 1) {
	    XBell(XtDisplay(w), 0);
	    return;
	}
    	newPos = PDLineToPos(pw, newVector, newLine, cursorColumn, &newField);
    }
    moveCursor(w, newVector, newField, newPos, args, nArgs);
    
    // Establish or re-establish preferred cursor column
    pw->patDisp.cursorPreferredCol = cursorColumn;
}

/** Move the cursor to the beginning of the pattern
 */
static void beginningOfFileAP(Widget w, XEvent *, String *args,
	Cardinal *nArgs)
{
 TR_DEBUG1(PATTERN_TOOL, BIT_19, 0, "beginningOfFileAP(%X) ", 
	    w );
    if (!checkNonWrite(w, TRUE))
	return;
    moveCursor(w, 0, PDFV_VECTOR, 0, args, nArgs);
}

/** Move the cursor to the end of the pattern
 */
static void endOfFileAP(Widget w, XEvent *, String *args,
	Cardinal *nArgs)
{
 TR_DEBUG1(PATTERN_TOOL, BIT_19, 0, "endOfFileAP(%X) ", 
	    w );
    if (!checkNonWrite(w, TRUE))
	return;
    moveCursor(w, ((PatDispWidget)w)->patDisp.data->NVectors()-1, PDFV_VECTOR,
	    0, args, nArgs);
}

/** Scroll down until bottom display line becomes top
 */
static void nextPageAP(Widget w, XEvent *, String *,
	Cardinal *)
{
 TR_DEBUG1(PATTERN_TOOL, BIT_19, 0, "nextPageAP(%X) ", 
	    w );
    if (!checkNonWrite(w, TRUE))
	return;
    cancelDrag(w);

    if (ThePatApp && ThePatApp->GetReloadPosition() != -1) //tasatrya, SPR158584, 6/22/2015
    {
        ThePatApp->SetReloadPosition(-1);
    }
    
    PatDispWidget pw = (PatDispWidget)w;
    int vector = 0, field = 0, pos = 0;
    PDXYToPos(pw, pw->patDisp.marginWidth,
	    pw->core.height - pw->patDisp.marginHeight,
	    UNCONSTRAINED_CHARACTER_POS, &vector, &field, &pos);
    if (vector >= pw->patDisp.data->NVectors()) {
	XBell(XtDisplay(w), 0);
	return;
    }
    int col = 0;
    int line = PDPosToLine(pw, vector, field, pos, &col);
    PatDispScrollTo(w, vector, line);
}

/** Scroll up until top display line becomes bottom line
 */
static void previousPageAP(Widget w, XEvent *, String *,
	Cardinal *)
{
 TR_DEBUG1(PATTERN_TOOL, BIT_19, 0, "previousPageAP(%X) ", 
	    w );
    if (!checkNonWrite(w, TRUE))
	return;
    cancelDrag(w);

    if (ThePatApp && ThePatApp->GetReloadPosition() != -1) //tasatrya, SPR158584, 6/22/2015
    {
        ThePatApp->SetReloadPosition(-1);
    }
    
    PatDispWidget pw = (PatDispWidget)w;
    int topVector=0,topLine=0;
    PDFitLineAtBottom(pw, pw->patDisp.topVector, pw->patDisp.topVectorLine,
	    &topVector, &topLine);
    if (topVector == pw->patDisp.topVector &&
	    topLine == pw->patDisp.topVectorLine) {
	XBell(XtDisplay(w), 0);
	return;
    }
    PatDispScrollTo(w, topVector, topLine);
}

/** Select the entire pattern
 */
static void selectAllAP(Widget w, XEvent *, String *,
	Cardinal *)
{
 TR_DEBUG1(PATTERN_TOOL, BIT_19, 0, "selectAllAP(%X) ", 
	    w );
    if (!checkNonWrite(w, TRUE))
	return;
    PatDispWidget pw = (PatDispWidget)w;
    pw->patDisp.data->VectorSelect(0, pw->patDisp.data->NVectors());
}

/** Clear selection
 */
static void deselectAllAP(Widget w, XEvent *, String *,
	Cardinal *)
{
 TR_DEBUG1(PATTERN_TOOL, BIT_19, 0, "deselectAllAP(%X) ", 
	    w );
    if (!checkNonWrite(w, TRUE))
	return;
    ((PatDispWidget)w)->patDisp.data->Unselect();
}

/** Hide signals currently selected in a header
 */
static void hideSignalsAP(Widget w, XEvent *, String *,
	Cardinal *)
{
 TR_DEBUG1(PATTERN_TOOL, BIT_19, 0, "hideSignalsAP(%X) ", 
	    w );
    if (!checkNonWrite(w, TRUE))
	return;
    PatDispWidget pw = (PatDispWidget)w;
    Selection *sel = pw->patDisp.data->GetSelection();
    if (sel->Type() != HEADER_SELECTION)
	return;
    pw->patDisp.data->HideSignalRange(sel->HeaderID(), sel->StartPos(),
	    sel->EndPos());
}

/** Show selected signals in a header
 */
static void showSignalsAP(Widget w, XEvent *, String *,
	Cardinal *)
{
 TR_DEBUG1(PATTERN_TOOL, BIT_19, 0, "showSignalsAP(%X) ", 
	    w );
    if (!checkNonWrite(w, TRUE))
	return;
    PatDispWidget pw = (PatDispWidget)w;
    Selection *sel = pw->patDisp.data->GetSelection();
    if (sel->Type() != HEADER_SELECTION)
	return;
    pw->patDisp.data->ShowSignalRange(sel->HeaderID(), sel->StartPos(),
	    sel->EndPos());
}

/** Post the appropriate vector or header background menu (set via resources
 patDispNheaderBGMenuPane, and patDispNvectorBGMenuPane), depending
 on where in the display the user clicked. 
*/
static void postBGMenuAP(Widget w, XEvent *event, String *args,
	Cardinal *nArgs)
{
 TR_DEBUG1(PATTERN_TOOL, BIT_19, 0, "postBGMenuAP(%X) ", 
	    w );
    // Find out in what kind of field the mouse was clicked in, and choose
    // the appropriate menu to post for that
    PatDispWidget pw = (PatDispWidget)w;
    XButtonEvent *e = (XButtonEvent *)event;
    int vector = 0, field = 0, pos = 0;
    PDXYToPos(pw, e->x, e->y, CURSOR_POS, &vector, &field, &pos);
    Widget bgMenuPane = field == PDFV_HEADER ? pw->patDisp.headerBGMenuPane :
	    pw->patDisp.vectorBGMenuPane;
    if (bgMenuPane == NULL)
	return;
    
    // The Motif popup handling code BLOCKS events while the menu is posted,
    // including the matching btn-up events which complete various dragging
    // operations which it may interrupt.  Cancel to head off problems
    processCancelAP(w, event, args, nArgs);
    
    // If the button is not pressed over a vector or header, release the
    // pointer grab made by the moronic and unavoidable event handler
    // Motif installs when you create a popup menu.
    if (vector >= pw->patDisp.data->NVectors()) {
	XUngrabPointer(XtDisplay(w), CurrentTime);
	return;
    }
    
    // Pop up the menu
    XmMenuPosition(bgMenuPane, (XButtonPressedEvent *)event);
    XtManageChild(bgMenuPane); 
    XtPopup(XtParent(bgMenuPane), XtGrabNonexclusive);
    XtMapWidget(XtParent(bgMenuPane));
    XtMapWidget(bgMenuPane);
    
    // Remember which vector or header the menu was posted on so the
    // menu actions can inquire later
    pw->patDisp.menuPostVector = vector;
}

/** Do all the things that need to be done to move the cursor.  (see
 legalCursorPos for description of favorLeft && allowPadToPos)
*/
static void moveCursor(Widget w, int vector, int field, int pos,
	String *args, Cardinal *nArgs, int favorLeft, int allowPadToPos,
	int preserveSelection)
{
 TR_DEBUG4(PATTERN_TOOL, BIT_19, 0, "moveCursor(%X, V%d, F%d, P%d) ", 
	   w, vector, field, pos );

    if (ThePatApp && ThePatApp->GetReloadPosition() != -1) //tasatrya, SPR158584, 6/22/2015
    {
     ThePatApp->SetReloadPosition(-1);
    }

    PatDispWidget pw = (PatDispWidget)w;
    int oldVector = pw->patDisp.cursorVector;
    int oldField = pw->patDisp.cursorField;
    int oldPos = pw->patDisp.cursorPos;
    simpleMoveCursor(pw, vector, field, legalCursorPos(pw, vector, field, pos,
	    favorLeft, allowPadToPos));
    Cardinal noArgs = 0;
    if (nArgs == NULL)
	nArgs = &noArgs;
    if (hasKey("extend", args, nArgs))
    	keyMoveExtendSelection(w, oldVector, oldField, oldPos,
	        hasKey("rect", args, nArgs));
    else if (!preserveSelection)
	pw->patDisp.data->Unselect();
    checkAutoShowInsertPos(w);
}

/** Move cursor without checking legal position, selection changes, etc..
 Just checks changes and redraws cursor area and trackers.
*/
static void simpleMoveCursor(PatDispWidget pw, int vector, int field, int pos)
{	
 TR_DEBUG4(PATTERN_TOOL, BIT_19, 0, "simpleMoveCursor(%X, %d,%d,%d) ", 
	   pw, vector, field, pos );
    int hdrTrackerChanges=0, indexTrackerChanges=0;
    trackersChange(pw, vector, field, pos, &hdrTrackerChanges,
	    &indexTrackerChanges);
    blankCursor(pw, hdrTrackerChanges, indexTrackerChanges);
    pw->patDisp.cursorVector = vector;
    pw->patDisp.cursorField = field;
    pw->patDisp.cursorPos = pos;
    pw->patDisp.cursorPreferredCol = -1;
    pw->patDisp.data->PosNow( vector, field ); // VG UDIG
    unblankCursor(pw, hdrTrackerChanges, indexTrackerChanges);
}

/** Move the text insertion cursor.  Optional argument scrollTo=True, scrolls
 display to make the cursor position visible
*/
void PatDispSetCursorPos(Widget w, int vector, int field, int pos, int scrollTo)
{
 TR_DEBUG5(PATTERN_TOOL, BIT_19, 0, "PatDispSetCursorPos (%X, %d,%d,%d, %d) ", 
	   w, vector, field, pos,scrollTo );
    PatDispWidget pw = (PatDispWidget)w;
    simpleMoveCursor(pw, vector, field, legalCursorPos(pw, vector, field, pos));
    if (scrollTo)
	checkAutoShowInsertPos(w);
}

/** Return the position of the text cursor
 */
void PatDispGetCursorPos(Widget w, int *vector, int *field, int *pos)
{
 TR_DEBUG1(PATTERN_TOOL, BIT_19, 0, "PatDispGetCursorPos(%X)", 
	   w  );
    PatDispWidget pw = (PatDispWidget)w;
    *vector = pw->patDisp.cursorVector;
    *field = pw->patDisp.cursorField;
    *pos = pw->patDisp.cursorPos;
}

/** Copy the selected text or vectors to the X clipboard and delete the
 selection
*/
void PatDispCutClipboard(Widget w)
{
 TR_DEBUG1(PATTERN_TOOL, BIT_19, 0, "PatDispCutClipboard(%X)", 
	   w );
    PatDispCopyClipboard(w);
    deletePendingSelection(w);
}

/** Insert the contents of the X clipboard at the cursor (or replace the
 current selection)
*/
void PatDispPasteClipboard(Widget w)
{
 TR_DEBUG1(PATTERN_TOOL, BIT_19, 0, "PatDispPasteClipboard(%X)", 
	   w );
    // Fetch clipboard contents
    unsigned long length =0, retLength = 0;
    int textType=0;
  if(XmClipboardInquireLength(XtDisplay(w), XtWindow(w), (String)"VECTOR_TEXT",
	    &length) == ClipboardSuccess && length != 0)
    	textType = VECTOR_TEXT;
  else if(XmClipboardInquireLength(XtDisplay(w), XtWindow(w), (String)"STRING",
	    &length) == ClipboardSuccess && length != 0)
	textType = PLAIN_TEXT;
    else
    	return;
    long id = 0;
    char *string = new char[length+1];
  if(XmClipboardRetrieve(XtDisplay(w), XtWindow(w), (char*) (textType == VECTOR_TEXT ?
	    "VECTOR_TEXT" : "STRING"), string, length, &retLength, &id) !=
	    ClipboardSuccess || retLength == 0) {
    	delete [] string;
    	return;
    }
    string[retLength] = '\0';

    // Groom string for bad characters (VECTOR_TEXT is from us, so it
    // probably doesn't need grooming, and it may be very large).
  if(textType == PLAIN_TEXT)
    	cleanCtrlChars(string);
    
  PatDispWidget pw = (PatDispWidget)w;

  // BEGIN: I removed the code modifications put in with 121039 since there were so many
  // re-fix SPR's because of it. Note that this code should also be fixed in patDispDActions.
  // Yes, I reformatted this function, but only the below has changed... sorry, it was a mess
  // and difficult to understand.123314 11-13-2008 MEM
  if(pw->patDisp.lastFieldCopied == PDFV_ALL_FIELDS || 
     pw->patDisp.lastFieldCopied != PDFV_VECTOR)
  {
    insertAtCursor(w, string, textType, True, NULL, NULL);
  }
  else 
  {
    // string will be modified inside insertPartialAtCursor
    insertPartialAtCursor(w, string, textType, True, NULL, NULL);
  }
  delete [] string;
}

/** Copy the selected text or vectors to the X clipboard
 */
void PatDispCopyClipboard(Widget w)
{
 TR_DEBUG1(PATTERN_TOOL, BIT_19, 0, "PatDispCopyClipboard(%X)", 
	   w );
    PatDispWidget pw = (PatDispWidget)w;
    
    // Get the selected text, if there's no selection, do nothing
    int textType=0;
    char *text = pw->patDisp.data->GetSelected(&textType);
    if (text == NULL)
    	return;
    
    // 120262 05-20-2008 AE begin -- rewrote for robustness.
    int stat = 0;
    long itemID = 0;
    XmString ss = XmStringCreateSimple((char*)"patternTool");

    stat = XmClipboardStartCopy(XtDisplay(w), XtWindow(w), ss, 
	    XtLastTimestampProcessed(XtDisplay(w)), w, NULL, &itemID);

    XmStringFree(ss);
    if (stat != ClipboardSuccess)
    {
       XmClipboardUnlock(XtDisplay(w), XtWindow(w), False);
       delete [] text;
       return;
    }
    stat = XmClipboardCopy(XtDisplay(w), XtWindow(w), itemID,
	    (char*) (textType == VECTOR_TEXT ? "VECTOR_TEXT" : "STRING"),
                           text, strlen(EV_NS(text)), 0, NULL);

    if (stat != ClipboardSuccess)
    {
       XmClipboardUnlock(XtDisplay(w), XtWindow(w), False);
       delete [] text;
       return;
    }
    XmClipboardEndCopy(XtDisplay(w), XtWindow(w), itemID);
    XmClipboardUnlock(XtDisplay(w), XtWindow(w), False);

    if (pw->patDisp.data->GetSelection())
    {
       pw->patDisp.lastFieldCopied = pw->patDisp.data->GetSelection()->Field();
    }
    delete [] text;
    // 120262 05-20-2008 AE end
}

/** Delete the selected text
 */
void PatDispDeleteSelected(Widget w)
{
 TR_DEBUG1(PATTERN_TOOL, BIT_19, 0, "PatDispDeleteSelected(%X)", 
	   w );
    deletePendingSelection(w);
}

/** Insert a new vector either before or after the vector containing the
 cursor  If vector is passed with a value, rather than the default of -1,
 vector is used instead of the cursor vector.
*/
void PatDispInsertVector(Widget w, int before, int vector)
{    
 TR_DEBUG3(PATTERN_TOOL, BIT_19, 0, "PatDispInsertVector(%X,%d,%d)", 
	   w, before, vector);

    std::ostringstream strm;
    strm << "Insert vector: vector " << vector <<  (before == 0 ? " after" : " before");
    stgcore::CommUtils::CrashHandler::getInstance()->addAction(strm.str());

    PatDispWidget pw = (PatDispWidget)w;
    int insVector = vector == -1 ? pw->patDisp.cursorVector : vector;
    int headerID = pw->patDisp.data->GetSignalHeaderID(insVector);
    int num_vectors =   pw->patDisp.data->NVectors();
    if (before || num_vectors == 0) {
	pw->patDisp.data->InsertEmptyVector(insVector, headerID);
	moveCursor(w, insVector, PDFV_VECTOR, 0);
    } else {
	pw->patDisp.data->InsertEmptyVector(insVector+1, headerID);
	moveCursor(w, insVector+1, PDFV_VECTOR, 0);
    }
}

/** Insert a new comment after the cursor vector (though attached to the
 next vector, unless it's the last).  If "before" is true, attaches above
 instead.  If vector is passed with a value, rather than the default of -1,
 vector is used instead of the cursor vector.
*/
void PatDispInsertComment(Widget w, int before, int vector)
{
 TR_DEBUG3(PATTERN_TOOL, BIT_19, 0, "PatDispInsertComment(%X,%d,%d)", 
	   w, before, vector);

    std::ostringstream strm;
    strm << "Insert comment: vector " << vector << (before == 0 ? " after" : " before");
    stgcore::CommUtils::CrashHandler::getInstance()->addAction(strm.str());

    PatDispWidget pw = (PatDispWidget)w;
    int num_vectors =   pw->patDisp.data->NVectors();
    int commentVector = (vector == -1 ? pw->patDisp.cursorVector : vector) +
	((before || num_vectors == 0) ? 0 : 1);
    if (commentVector == num_vectors) {
	// Insert a comment after the last vector
	pw->patDisp.data->ReplaceInField(commentVector-1, PDFV_COMMENT_AFTER,
		0, 0, "\n");
	moveCursor(w, commentVector-1, PDFV_COMMENT_AFTER, 0);
	return;
    }

    pw->patDisp.data->ReplaceInField(commentVector,PDFV_COMMENT_BEFORE,0,0,"\n");
    moveCursor(w, commentVector, PDFV_COMMENT_BEFORE, 0);
}

/**
 Find a position for the cursor near <vector, field, pos>, which is
 acceptable to the various limits imposed by field length, header
 constraints, hidden signals, etc.  Favors rightward adjustment of the
 cursor position, unless favorLeft is specified as True.  If allowPadToPos
 is true, if the requested position is beyond the end of the field, but
 separated only by prohibited cursor positions (hidden fields or separators
 in constrain-to-header mode), append space characters to the field to allow
 the position to be reached.
*/
static int legalCursorPos(PatDispWidget w, int vector, int field, int pos,
	int favorLeft, int allowPadToPos)
{
 TR_DEBUG4(PATTERN_TOOL, BIT_19, 0, "legalCursorPos(%X, V%d, F%d, P%d)", 
	   w, vector, field, pos);
    // Headers are not legal cursor fields and should never be requested
    if (field == PDFV_HEADER || field == PDFV_INDEX || field == PDFV_NO_FIELD) {
        UpdateStatus("Cursor placed in improper field"); 
	return pos;
    }
    // Keep pos within field text boundaries
    int fieldLength = w->patDisp.data->FieldLength(vector, field);
    pos = Max(0, Min(pos, fieldLength));

    // If it's not a vector (or event) field, that's all the enforcement done
    if (field != PDFV_VECTOR && field != PDFV_DSP && field != PDFV_SYNC ) 
    	return pos;
    
    if (field == PDFV_VECTOR) 
      {  // Allow for possible padding if allowPadToPos is true
	int hdrID = w->patDisp.data->GetSignalHeaderID(vector);
	HeaderData *hdr = w->patDisp.data->GetHeaderData(hdrID);
	
	if ( hdr == NULL ) return pos; // VG udig
	if ( hdr->GetValid() == false ) return pos; // VG udig

	int headerConstrained = w->patDisp.constrainToHdr &&
	  hdrID != NULL_HEADER_HANDLE;
	int hdrCols = hdr->NDataColumns();
	int maxPos = fieldLength;
	if (allowPadToPos)
	  while (maxPos <= hdrCols && (!hdr->ColumnIsVisible(maxPos) ||
				       headerConstrained && hdr->ColumnIsSeparator(maxPos)))
	    maxPos++;
	
	// PDFV_VECTOR: Stay off hidden signals and banned positions
	int dir = favorLeft ? (pos==0?1:-1) : (pos==maxPos?-1:1);
	int changedDir = False;
	//    fprintf(stderr, "pos before legal %d, max = %d, dir = %d\n", pos, maxPos, dir);
	while (True) {
	  if (hdr->ColumnIsVisible(pos) &&
	      !(headerConstrained &&
		((pos >= hdrCols && !(fieldLength > hdrCols &&
				      pos < fieldLength)) ||
		 (hdr->ColumnIsSeparator(pos) &&
		  (pos >= fieldLength ||
		   !w->patDisp.data->SepColContainsChar(vector,field,pos))))))
	    break;
	    // 115263 08/16/2007 MEM
	  if (dir == -1 && pos <= 0 || dir == 1 && pos >= maxPos) {
	    if (changedDir)
	      break;
	    dir = -dir;
	    changedDir = True;
	  }
	  pos += dir;
	}
	//    fprintf(stderr, "pos after legal %d\n", pos);
	
	// If optional padding was used, add it
	if (pos > fieldLength && maxPos > fieldLength && pos <= maxPos) {
	  int padLength = pos - fieldLength;
	  char *padText = new char[padLength+1];
	  int i = 0;
	  for (i=0; i<padLength; i++)
	    padText[i] = ' ';
	  padText[i] = '\0';
	  w->patDisp.data->ReplaceInField(vector, field, fieldLength,
					  fieldLength, padText);
	  delete [] padText;
	}
	return pos;
      }
    else if (field == PDFV_DSP) // MSC 
      { 
	// Allow for possible padding if allowPadToPos is true -- NO!
	if ( favorLeft ) // leftward ho
	  {
 	    if (pos<0) // cap at 0
 	      pos = 0;
	  }
	else // rightward
	  {
 	    if ( pos>=fieldLength )
          pos = Max(0, fieldLength-1); // 120774 07-07-2008 AE - not less than zero!
	  }
	return pos;
      }
    else if (field == PDFV_SYNC) // MSC 
      { 
	// Allow for possible padding if allowPadToPos is true -- NO!
	if ( favorLeft ) // leftward ho
	  {
 	    if (pos<0) // cap at 0
 	      pos = 0;
	  }
	else // rightward
	  {
 	    if ( pos>=fieldLength )
          pos = Max(0, fieldLength-1); // 120774 07-07-2008 AE - not less than zero!
	  }
	return pos;
      }
    return -1; // something went very, very wrong. 
}

/** Insert vector text at the current cursor position.  It checks to make
sure separators are not overwritten. It checks to make sure that there
 is not overrun of the vector. 
*/
static void  insertPartialAtCursor(Widget w, char *string, int textType,
                           int allowPendingDelete, String *args, Cardinal *nArgs)
{
 TR_DEBUG1(PATTERN_TOOL, BIT_19, 0, "insertPartialAtCursor(%X)", 
	   w );
  PatDispWidget pw = (PatDispWidget)w;
  if(pw->patDisp.data->GetSelection()->Type() == HEADER_SELECTION)
    pw->patDisp.data->Unselect();

  // If there's a selection, replace it
  int cursorVector = pw->patDisp.cursorVector;
  int cursorPos = pw->patDisp.cursorPos;

  // start by making this fit with in the available space
  int text_len = string?strlen(string):0;

  // we have to have a temporary buffer as we need to make sure each line is
  // the proper width... not just the whole string
  EV_String tmpBuf;
  EV_String vectorString;

  int lineVector = cursorVector;
  int pos = cursorPos;

  // now put the separators in where they belong.
  for(int ii = 0; ii < text_len; ii++)
  {
    HeaderHandle headerID = pw->patDisp.data->GetSignalHeaderID(lineVector);
    HeaderData *hdr = pw->patDisp.data->GetHeaderData(headerID);
    
    if (hdr) 
    {
      if(vectorString.isEmpty())
      {
        vectorString = pw->patDisp.data->GetFieldString(lineVector, PDFV_VECTOR);
      }
      // for each column separator, replace with a space, we'll paste the ii'th character
      // if there is still room. 
      // Note:
      //  -- that we skip over invisible columns
      //  -- that if the ii'th character is a separator, then add it here if
      //     the current position is a separator
      while(hdr->NDataColumns() > pos 
            && (hdr->ColumnIsSeparator(pos) || !hdr->ColumnIsVisible(pos))
            && string[ii] != '\n')
      {
        if (hdr->ColumnIsVisible(pos)) // must be a separator
        {
          tmpBuf+= " ";
        }
        else if(!hdr->ColumnIsVisible(pos) && vectorString.length() > pos)
        {
          char charBuf[2];
          sprintf(charBuf, "%c",vectorString[pos]); 
          tmpBuf+= charBuf;
        }
        pos++;
      }

      // copy the character if we haven't gotten too wide
      // Even if we are too wide, we still want the new line... even if it's not in the
      // same position.
      // -- don't add a separator here. Drop this data as it is only appropriate
      //    on separator columns which were handled above
      if((hdr->NDataColumns() > pos && string[ii] != ' ') || string[ii] == '\n'  )
      {
        char charBuf[2];
        sprintf(charBuf, "%c",string[ii]); 
        tmpBuf+= charBuf;
        pos++;
      }

      // get ready for the next loop
      if(string[ii] == '\n')
      {
        lineVector++;
        pos = cursorPos;
        vectorString = ""; // empty it out
      }
    }
  }
  insertAtCursor(w, tmpBuf.getSafeString(), textType, allowPendingDelete, args, nArgs);
}

/** Insert text or vector text at the current cursor position.  If
 allowPendingDelete is true and there's a selection, replace that instead.
 Text may be single character, or multi-line.
*/
static void insertAtCursor(Widget w, const char *string, int textType,
	int allowPendingDelete, String *args, Cardinal *nArgs)
{
 TR_DEBUG4(PATTERN_TOOL, BIT_19, 0, "insertAtCursor(%X) `%s` %d,%d", 
	   w, string?string:"NULL", textType,allowPendingDelete  );
    PatDispWidget pw = (PatDispWidget)w;
  if(pw->patDisp.data->GetSelection()->Type() == HEADER_SELECTION)
	pw->patDisp.data->Unselect();

    // If there's a selection, replace it
    int cursorVector = pw->patDisp.cursorVector;
    int cursorField = pw->patDisp.cursorField;
    int cursorPos = pw->patDisp.cursorPos;
    int newCursorVector=cursorVector,newCursorPos=cursorPos;
  //  int newCursorVector=0,newCursorPos=0;

 TR_DEBUG6(PATTERN_TOOL, BIT_19, 0, "insertAtCursor(%X) `%s` - cursor V%d, F%d, P%d N%d", 
	   w, string?string:"NULL",  
	   cursorVector, cursorField, cursorPos, newCursorVector );

  if(allowPendingDelete && pw->patDisp.data->HasSelection()) 
  {
     if(!pw->patDisp.data->ReplaceSelected(string, textType,
		overstrike(pw, pw->patDisp.data->GetSelection()->Field()),
		&newCursorVector, &newCursorPos)) {
	    XBell(XtDisplay(w), 0);
 TR_DEBUG2(PATTERN_TOOL, BIT_19, 0, "insertAtCursor(%X) HasSelection1  `%s` ", 
	   w, string?string:"NULL"  );
	    return;
	}
	moveCursor(w, newCursorVector, cursorField, newCursorPos,
		args, nArgs, False, True);
 TR_DEBUG2(PATTERN_TOOL, BIT_19, 0, "insertAtCursor(%X) HasSelection2  `%s` ", 
	   w, string?string:"NULL"  );
	return;
    }
    
    // If text is vector text, insert that
  if(textType == VECTOR_TEXT) {
	int nVectors = CountVectorsInString(string);
	pw->patDisp.data->InsertVectors(cursorVector, string, nVectors);
	moveCursor(w, cursorVector + nVectors, PDFV_VECTOR, 0, args,
		nArgs, False, False, True);
 TR_DEBUG3(PATTERN_TOOL, BIT_19, 0, "insertAtCursor(%X)VECTOR_TEXT `%s` - V=%d ", 
	   w, string?string:"NULL",  
	   nVectors );
	return;
    }
    
    // Insert plain text at the cursor.  Halfheartedly screen out spaces
    // from waveform reference field (more rigorously enforced on save).
  if(cursorField == PDFV_WFREF && string[0] == ' ' && string[1] == '\0') {
    	XBell(XtDisplay(w), 0);
  //spr:161388 - Klocwork (RNPD.DEREF)
 TR_DEBUG2(PATTERN_TOOL, BIT_19, 0, "insertAtCursor(%X)PDFV_WFREF `%s` ", 
	   w, strlen(string)?string:"NULL"  );
	return;
    }
  if(overstrike(pw, cursorField))
    {
	pw->patDisp.data->OverlayText(cursorVector, cursorField, cursorPos,
		string, &newCursorVector, &newCursorPos);
	TR_DEBUG2(PATTERN_TOOL, BIT_19, 0, "insertAtCursor(%X) OverlayText `%s` ", 
		  w, string?string:"NULL"  );
    }
  else
    {
	pw->patDisp.data->InsertText(cursorVector, cursorField, cursorPos,
		string, &newCursorVector, &newCursorPos);
	TR_DEBUG2(PATTERN_TOOL, BIT_19, 0, "insertAtCursor(%X) InsertText `%s` ", 
		  w, string?string:"NULL"  );
    }
    
    // If the vector typing direction is vertical, move vertically, instead
  if(pw->patDisp.moveVertical && (cursorField == PDFV_VECTOR 
				  || cursorField == PDFV_DSP 
				  || cursorField == PDFV_SYNC))
    {
	newCursorVector = Min(pw->patDisp.data->NVectors()-1,newCursorVector+1);
	newCursorPos = cursorPos;
	TR_DEBUG2(PATTERN_TOOL, BIT_19, 0, "insertAtCursor(%X) PDFV_VECTOR,DSP,SYNC `%s` ", 
	   w, string?string:"NULL"  );
    }
    
    // Move the cursor (preserve any remaining selection protected from
    // pending delete)
    moveCursor(w, newCursorVector, cursorField, newCursorPos, args,
	    nArgs, False, True, True);
	TR_DEBUG2(PATTERN_TOOL, BIT_19, 0, "insertAtCursor(%X) moveCursor `%s` ", 
	   w, string?string:"NULL"  );
}

/** Cancel any drag operation that might be in progress.  Should be included
 in nearly every key event to cleanly end any dragging before edits are made
 which might change the insert position or the content of the buffer during
 a drag operation)
*/
static void cancelDrag(Widget w)
{
 TR_DEBUG1(PATTERN_TOOL, BIT_19, 0, "cancelDrag(%X)", 
	   w );
    PatDispWidget pw = (PatDispWidget)w;
    if (pw->patDisp.autoScrollProcID != 0)
    	XtRemoveTimeOut(pw->patDisp.autoScrollProcID);
    if (pw->patDisp.dragState == DRAGGING_FIELD_BOUNDARY) {
	memcpy(pw->patDisp.fieldBoundaries, pw->patDisp.dragOrigFieldBoundaries,
		sizeof(pw->patDisp.fieldBoundaries));
    	PDDrawTopHeader(pw);
	PDDrawData(pw);
    } else if (pw->patDisp.dragState == DRAGGING_HEADER_BOUNDARY) {
	pw->patDisp.topHeaderHeight = pw->patDisp.dragOrigHeaderHeight;
	PDDrawTopHeader(pw);
	PDDrawData(pw);
    }
    if (pw->patDisp.dragState != NOT_CLICKED)
    	pw->patDisp.dragState = DRAG_CANCELED;
}

/** Reset drag state and cancel the auto-scroll timer
 */
static void endDrag(Widget w)
{
 TR_DEBUG1(PATTERN_TOOL, BIT_19, 0, "endDrag(%X)", 
	   w );
    PatDispWidget pw = (PatDispWidget)w;
    if (pw->patDisp.autoScrollProcID != 0)
    	XtRemoveTimeOut(pw->patDisp.autoScrollProcID);
    pw->patDisp.autoScrollProcID = 0;
    pw->patDisp.dragState = NOT_CLICKED;
}

/** If a selection change was requested via a keyboard command for moving
 the insertion cursor (usually with the "extend" keyword), adjust the
 selection to include the new cursor position, or begin a new selection
 between startPos and the new cursor position with anchor at startPos.
*/
static void keyMoveExtendSelection(Widget w, int fromVector,
	int fromField, int fromPos, int rectangular)
{
 TR_DEBUG1(PATTERN_TOOL, BIT_19, 0, "keyMoveExtendSelection(%X)", 
	   w );
    // If there's already a selection, apply balance-beam method both
    // horizontally and vertically to extend or contract it.  Otherwise
    // just use the original cursor position as the opposite end for the
    // new selection.
    PatDispWidget pw = (PatDispWidget)w;
    int toVector = pw->patDisp.cursorVector;
    int toField = pw->patDisp.cursorField;
    int toPos = pw->patDisp.cursorPos;
    Selection *sel = pw->patDisp.data->GetSelection();
    int startPos = 0, endPos = 0, startVector = 0, endVector = 0;
    int overstrikeOffset = overstrike(pw, toField) ? 1 : 0;
    if (sel->TextSelected()) {
	int cursorToSelStart = abs(fromPos - sel->StartPos());
	int cursorToSelEnd = abs(fromPos + overstrikeOffset - sel->EndPos());
	int anchorPos = 0;
	if (cursorToSelStart == cursorToSelEnd)
	    anchorPos = toPos > fromPos ? sel->StartPos() : sel->EndPos();
	else if (cursorToSelStart > cursorToSelEnd)
	    anchorPos = sel->StartPos();
	else
	    anchorPos = sel->EndPos();
	startPos = Min(anchorPos, toPos);
	endPos = Max(anchorPos, toPos + overstrikeOffset);
	cursorToSelStart = abs(fromVector - sel->StartVector());
	cursorToSelEnd = abs(fromVector + 1 - sel->EndVector());
	int anchorVector = 0;
	if (cursorToSelStart == cursorToSelEnd)
	    anchorVector = toVector > fromVector ? sel->StartVector() :
		    sel->EndVector();
	else if (cursorToSelStart > cursorToSelEnd)
	    anchorVector = sel->StartVector();
	else
	    anchorVector = sel->EndVector();
	startVector = Min(anchorVector, toVector);
	endVector = Max(anchorVector, toVector + 1);
    } else {
	startPos = Min(fromPos, toPos);
	endPos = Max(fromPos, toPos) + overstrikeOffset;
	startVector = Min(fromVector, toVector);
	endVector = Max(fromVector, toVector) + 1;
    }
    
    // Don't allow rectangular selections in comment fields
    if (isCommentField(toField))
	rectangular = False;
    
    // If original selection was a vector selection, or cursor moved out of
    // it's original field or vector, select vectors.  Otherwise select based
    // on user-supplied hint.
    if (sel->Type() == VECTOR_SELECTION || fromField != toField ||
	    startVector != endVector-1 && !rectangular)
	pw->patDisp.data->VectorSelect(startVector, endVector);
    else if (rectangular)
	pw->patDisp.data->RectSelect(startVector, endVector,
		toField, startPos, endPos);
    else
        pw->patDisp.data->CharSelect(toVector, toField, startPos, endPos);
}

/** Make sure cursor is visible after cursor movement operations
 */
static void checkAutoShowInsertPos(Widget w)
{
     // Scroll the cursor in to position vertically
    PatDispWidget pw = (PatDispWidget)w;
    int cursorVector = pw->patDisp.cursorVector;
    int cursorField = pw->patDisp.cursorField;
    int cursorPos = pw->patDisp.cursorPos;
    int topVector = pw->patDisp.topVector;
    int topLine = pw->patDisp.topVectorLine;
    int column = 0;
    int cursorLine = PDPosToLine(pw, cursorVector, cursorField, cursorPos,
	    &column);

 TR_DEBUG7(PATTERN_TOOL, BIT_19, 0, "checkAutoShowInsertPos(%X) V%d,F%d,P%d, %d,%d,%d ", 
	   w , cursorVector,cursorField,cursorPos, topVector,topLine,cursorLine);


    if (cursorVector < topVector ||
	    (cursorVector == topVector && cursorLine < topLine))
	PatDispScrollTo(w, cursorVector, cursorLine);
    else {
	int minTopVector = 0, minTopLine = 0;
	PDFitLineAtBottom(pw, cursorVector, cursorLine, &minTopVector,
		&minTopLine);
	if (topVector < minTopVector || topVector == minTopVector &&
		topLine < minTopLine)
	    PatDispScrollTo(w, minTopVector, minTopLine);
    }
    
    // Scroll horizontally within the field
    int hField = PDToHField[cursorField];
    if (hField == HF_NONE)  // Field is not horizontally scrollable
	return;
    int hScrollPos = pw->patDisp.hScrollPos[hField];
    int cursorCol = cursorPos;
    HeaderData *hdr = NULL;
    if (cursorField == PDFV_VECTOR) {
	// vector field cursor position is in data coordinates
	hdr = pw->patDisp.data->GetHeaderData(
		pw->patDisp.data->GetSignalHeaderID(cursorVector));
        
	if (hdr == NULL) return; // VG UDIG 

	if (hdr->IsScanHeader())
	    cursorCol = pw->patDisp.data->ScanPosToColumn(cursorVector,
		    cursorPos, pw->patDisp.scanWrapMargin);
	else
	    cursorCol = hdr->DataColToVisCol(cursorCol);
    }
    int scrollTo = 0;
    if (cursorCol < hScrollPos)
	scrollTo = cursorCol;
    else {
        int ascent = 0, descent = 0;
        int char_min_Width = 0, char_max_Width = 0,theight = 0;
        GetTextExtents( pw->patDisp.fontStruct, &ascent, &descent, 
                        &char_min_Width, &char_max_Width, &theight );

    	int fieldWidthInChars = (pw->patDisp.fieldBoundaries[hField] -
		(hField == 0 ? 0 : pw->patDisp.fieldBoundaries[hField-1]) -
		2 * pw->patDisp.marginWidth) / char_min_Width;
	if (overstrike(pw, cursorField))
	    cursorCol++;
	if (cursorCol > hScrollPos + fieldWidthInChars)
	    scrollTo = cursorCol - fieldWidthInChars;
	else
	    return;
    }
    PatDispScrollHorizTo(w, hField, cursorField == PDFV_VECTOR ?
	    hdr->VisColToDataCol(scrollTo) : scrollTo);
}

/** If a drag is in progress and the pointer is out of the field where the drag
 began, pass the position on to the autoscroll timer routine, and make sure
 the timer is on when it's needed and off when it's not.  Returns True if
 autoscrolling is in progress.  The autoscrolling timer routine will handle
 drag extension as well as scrolling.
*/
static int checkAutoScroll(PatDispWidget w, int x, int y)
{
 TR_DEBUG1(PATTERN_TOOL, BIT_19, 0, "checkAutoScroll(%X)", 
	   w );
    // Make sure a drag is in progress
    int dragState = w->patDisp.dragState;
    if (dragState != PRIMARY_DRAG && dragState != PRIMARY_RECT_DRAG &&
    	    dragState != HEADER_DRAG)
    	return False;
    
    // Is the pointer in or out of the field boundary
    int inField = 0;
    if (isCommentField(w->patDisp.anchorField)) {
	inField = x >= w->patDisp.marginWidth &&
    	    x < w->core.width - w->patDisp.marginWidth &&
    	    y >= w->patDisp.topHeaderHeight + w->patDisp.marginHeight &&
    	    y < w->core.height - w->patDisp.marginHeight;
    } else {
	int field = w->patDisp.anchorField == PDFV_HEADER ? HF_VECTOR :
		    PDToHField[w->patDisp.anchorField];
	if (field == HF_NONE || field == HF_INDEX)
	    return False;
	int fieldLeft = w->patDisp.fieldBoundaries[field-1];
	int fieldRight = w->patDisp.fieldBoundaries[field];
	inField = x >= fieldLeft + w->patDisp.marginWidth &&
    		x < fieldRight - w->patDisp.marginWidth &&
    		y >= w->patDisp.topHeaderHeight + w->patDisp.marginHeight &&
    		y < w->core.height - w->patDisp.marginHeight;
    }
    
    // If it's in the window, cancel the timer procedure
    if (inField) {
    	if (w->patDisp.autoScrollProcID != 0)
    	    XtRemoveTimeOut(w->patDisp.autoScrollProcID);;
    	w->patDisp.autoScrollProcID = 0;
    	return False;
    }

    // If the timer is not already started, start it
    if (w->patDisp.autoScrollProcID == 0) {
    	w->patDisp.autoScrollProcID = XtAppAddTimeOut(
    	    	XtWidgetToApplicationContext((Widget)w),
    		0, autoScrollTimerProc, w);
    }
    
    // Pass on the newest mouse location to the autoscroll routine
    w->patDisp.mouseX = x;
    w->patDisp.mouseY = y;
    return True;
}

/** Called when data arrives from a request for the PRIMARY selection.  If
 everything is in order, it inserts it at the cursor in the requesting
 widget.
*/
static void getSelectionCB(Widget w, XtPointer , Atom *,
	Atom *type, XtPointer value, unsigned long *length, int *format)
{
 TR_DEBUG1(PATTERN_TOOL, BIT_19, 0, "getSelectionCB(%X)", 
	   w );
    // Confirm that the returned value is of the correct type
    static Atom vectorTextAtom = 0;
    if (vectorTextAtom == 0)
    	vectorTextAtom = XInternAtom(XtDisplay(w), "VECTOR_TEXT", FALSE);
    char *string = (char *)value;
    if ((*type != XA_STRING && *type != vectorTextAtom) || *format != 8) {
    	if (value != NULL)
    	    XtFree(string);
    	return;
    }
    int textType = *type == vectorTextAtom ? VECTOR_TEXT : PLAIN_TEXT;
    
    // The convention for passing strings via the selections (supported only
    // weakly in the X documentation, but on which nearly all X apps depend),
    // is that the string is indeed nul terminated, even though the reported
    // length is the length of the string w/o the null byte.  Really paranoid
    // apps may re-allocate and copy this string to add the terminating nul
    // byte, but I believe this is safe (MWE).
    string[*length] = '\0';
    
    // Insert it in the text widget
    insertAtCursor(w, string, textType, False, NULL, NULL);
    
    // The selection requstor is required to free the memory passed
    // to it via value
    XtFree(string);
}

/** Find the next field in the tab sequence.  Returns false if vector
 and field represent the last displayable field.
*/
static int nextField(PatDispWidget w, int *vector, int *field, int *cursorPos)
{
 TR_DEBUG1(PATTERN_TOOL, BIT_19, 0, "nextField(%X)", 
	   w );
    // Move from comment
    if (*field == PDFV_COMMENT_AFTER) {
    	if (*vector == w->patDisp.data->NVectors()-1)
	    return False;
	(*vector)++;
	*field = isProhibField(w, *vector, PDFV_LABEL) ? PDFV_VECTOR : PDFV_LABEL;
	*cursorPos = legalCursorPos(w, *vector, *field,
		w->patDisp.hScrollPos[PDToHField[*field]]);
	return True;
    } else if (*field == PDFV_COMMENT_BEFORE) {
	*field = isProhibField(w, *vector, PDFV_LABEL) ? PDFV_VECTOR : PDFV_LABEL;
	*cursorPos = legalCursorPos(w, *vector, *field,
		w->patDisp.hScrollPos[PDToHField[*field]]);
	return True;
    }
    
    // If the movement direction is vertical, move down to the next field
    if (w->patDisp.moveVertical) {
	for (int v = *vector + 1; v <= w->patDisp.data->NVectors()-1; v++) {
	    if (!isProhibField(w, v, *field)) {
		*vector = v;
		*cursorPos = 0;
		return True;
	    }
	}
	return False;
    }
    
    // Move right to next horizontal field, skipping hidden fields
    if (*field != PDFV_COMMENT) {
	int newField = PDToHField[*field] + 1;
	while ((PDHiddenField(w, newField) ||
		isProhibField(w, *vector, HToPDField[newField])) &&
		newField < N_PAT_HORIZ_FIELDS)
	    newField++;
	if (newField < N_PAT_HORIZ_FIELDS) {
	    *field = HToPDField[newField];
	    *cursorPos = legalCursorPos(w, *vector, *field,
		    w->patDisp.hScrollPos[newField]);
	    return True;
	}
    }
    
    // Traverse forward from vector-comment field
    if (w->patDisp.data->VectorHasPostComment(*vector)) {
	*field = PDFV_COMMENT_AFTER;
	*cursorPos = 0;
    } else {
	if (*vector == w->patDisp.data->NVectors()-1)
	    return False;
    	(*vector)++;
	if (w->patDisp.data->VectorHasPreComment(*vector)) {
	    *field = PDFV_COMMENT_BEFORE;
	    *cursorPos = 0;
	    return True;
	}
	*field = isProhibField(w, *vector, PDFV_LABEL) ? PDFV_VECTOR : PDFV_LABEL;
	*cursorPos = legalCursorPos(w, *vector, *field,
    		w->patDisp.hScrollPos[PDToHField[*field]]);
    }
    return True;
}

/** Find the next field backward in the tab sequence.  Returns false if vector
 and field represent the first displayable field of vector 0.
*/
static int prevField(PatDispWidget w, int *vector, int *field, int *cursorPos)
{
 TR_DEBUG1(PATTERN_TOOL, BIT_19, 0, "prevField(%X)", 
	   w );
    if (*field == PDFV_COMMENT_BEFORE) {
	if (*vector == 0)
	    return False;
	(*vector)--;
	*field = w->patDisp.data->VectorHasPostComment(*vector) ?
	    	PDFV_COMMENT_AFTER : PDFV_COMMENT;
	*cursorPos = 0;
	return True;
    }
    if (*field == PDFV_COMMENT_AFTER) {
	*field = PDFV_COMMENT;
	*cursorPos = 0;
	return True;
    }
    
    // If the movement direction is vertical, move up to the same field
    if (w->patDisp.moveVertical) {
	for (int v = *vector - 1; v >= 0; v--) {
	    if (!isProhibField(w, v, *field)) {
		*vector = v;
		*cursorPos = 0;
		return True;
	    }
	}
	return False;
    }
    
    // Move left to previous horizontal field, skipping hidden fields
    if (*field != PDFV_LABEL) {
	int newField = PDToHField[*field] - 1;
	while (newField >= HF_LABEL && (PDHiddenField(w, newField) ||
		isProhibField(w, *vector, newField)))
	    newField--;
	if (newField >= HF_LABEL) {
	    *field = HToPDField[newField];
	    *cursorPos = legalCursorPos(w, *vector, *field,
		    w->patDisp.hScrollPos[newField]);
	    return True;
	}
    }
    
    // Traverse backward from label field
    if (w->patDisp.data->VectorHasPreComment(*vector)) {
	*field = PDFV_COMMENT_BEFORE;
	*cursorPos = 0;
	return True;
    }
    if (*vector == 0)
	return False;
    (*vector)--;
    if (w->patDisp.data->VectorHasPostComment(*vector)) {
	*field = PDFV_COMMENT_AFTER;
	*cursorPos = 0;
	return True;
    }
    *field = PDFV_COMMENT;
    *cursorPos = legalCursorPos(w, *vector, PDFV_COMMENT,
	    w->patDisp.hScrollPos[HF_COMMENT]);
    return True;
}

/** If there's a selection, delete it, position the cursor where the selection
 was deleted, and return True.  (Called by routines which do deletion to
 check first for and do possible selection delete)
*/
static int deletePendingSelection(Widget w)
{
 TR_DEBUG1(PATTERN_TOOL, BIT_19, 0, "deletePendingSelection(%X)", 
	   w );
    PatDispWidget pw = (PatDispWidget)w;
    Selection *sel = pw->patDisp.data->GetSelection();
    if (!sel->Selected() || sel->Type() == HEADER_SELECTION)
	return False;

    // Delete the selection
    int cursorField = sel->Type()==VECTOR_SELECTION ? PDFV_VECTOR : sel->Field();
    int cursorVector = 0, cursorPos = 0;
    pw->patDisp.data->DeleteSelected(overstrike(pw, sel->Field()),
	    &cursorVector, &cursorPos);

    // Move the cursor
    if (sel->Type() == VECTOR_SELECTION)
	cursorPos = pw->patDisp.hScrollPos[HF_VECTOR];
    simpleMoveCursor(pw, cursorVector, cursorField,
	    legalCursorPos(pw, cursorVector, cursorField, cursorPos));
    checkAutoShowInsertPos(w);
    return True;
}

/** If the cursor is in an empty full-width comment, delete it and return True.
 (Common code for all routines which do deletion).
*/
static int deleteCommentIfEmpty(Widget w)
{
 TR_DEBUG1(PATTERN_TOOL, BIT_19, 0, "deleteCommentIfEmpty(%X)", 
	   w );
    PatDispWidget pw = (PatDispWidget)w;
    int cursorPos = pw->patDisp.cursorPos;
    int cursorField = pw->patDisp.cursorField;
    int cursorVector = pw->patDisp.cursorVector;
    if (cursorPos == 0 && isCommentField(cursorField)) {
    	char *string = pw->patDisp.data->GetFieldString(cursorVector,
		cursorField);
	if (string[0] == '\n' && string[1] == '\0') {
	    pw->patDisp.data->ReplaceInField(cursorVector, cursorField, 0,1,"");
	    delete [] string;
	    moveCursor(w, cursorVector, PDFV_VECTOR, 0, NULL, NULL);
	    return True;
	}
	delete [] string;
    }
    return False;
}

/** Adjust a header selection as the mouse is dragged to position: (x, y).
 */
static void adjustHeaderSelection(PatDispWidget pw, int x, int)
{
 TR_DEBUG1(PATTERN_TOOL, BIT_19, 0, "adjustHeaderSelection(%X)", 
	   pw );
    int anchorCol = pw->patDisp.anchorPos;
    int newCol = 0;
    PDVectorXToPos(pw, pw->patDisp.anchorVector, x,
	    UNCONSTRAINED_CHARACTER_POS, PDFV_VECTOR, &newCol);
    HeaderHandle headerID =
	    pw->patDisp.data->GetSignalHeaderID(pw->patDisp.anchorVector);
    HeaderData *hdr = pw->patDisp.data->GetHeaderData(headerID);
    if ( hdr) // pointer check...
      {
	int startCol = Min(anchorCol, newCol);
	int endCol = hdr->VisColToDataCol( hdr->DataColToVisCol(Max(anchorCol, newCol)) + 1);
	int startSignal=0, endSignal=0;
	hdr->DataColumnsToSignals(startCol, endCol, &startSignal, &endSignal);
	if (startSignal < endSignal)
	  pw->patDisp.data->HeaderSelect(headerID, startSignal, endSignal);
	else
	  pw->patDisp.data->Unselect();
      }
}    

/** Adjust the selection as the mouse is dragged to position: (x, y).
 */
static void adjustSelection(PatDispWidget pw, int x, int y)
{
 TR_DEBUG1(PATTERN_TOOL, BIT_19, 0, "adjustSelection(%X)", 
	   pw );
    // Find the cursor position associated with x,y.
    int newVector = 0, newField = 0, newCursorPos = 0;
    PDXYToPos(pw, x, y, CURSOR_POS, &newVector, &newField, &newCursorPos);
    if (newField == PDFV_NO_FIELD)
	return;
    int newPos = newCursorPos;
    
    // In overstrike mode, extend character-based selections to encompass
    // everything under the overstrike cursor (if the cursor would fall on
    // a hidden signal column, that means all the hidden signals).
    int anchorVector = pw->patDisp.anchorVector;
    int anchorField = pw->patDisp.anchorField;
    int anchorPos = pw->patDisp.anchorPos;
    int withinField = newVector == anchorVector && newField == anchorField;
    int startPos = Min(anchorPos, newPos);
    int endPos = Max(anchorPos, newPos);
    if (overstrike(pw, anchorField) && withinField) {
    	HeaderData *hdr = pw->patDisp.data->GetHeaderData(
		pw->patDisp.data->GetSignalHeaderID(anchorVector));
	endPos = Min(pw->patDisp.data->FieldLength(anchorVector, anchorField),
		hdr->VisColToDataCol(hdr->DataColToVisCol(endPos) + 1));
    }
    
    // Adjust the selection
    if (pw->patDisp.dragState == PRIMARY_RECT_DRAG) {
	int rectCol = 0;
	int rectAnchor = pw->patDisp.rectAnchor;
	PDVectorXToPos(pw, newVector, x, UNCONSTRAINED_CURSOR_POS,
		anchorField, &rectCol);
	int startCol = Min(rectAnchor, rectCol);
	int endCol = Max(rectAnchor, rectCol) +
		(overstrike(pw, anchorField) ? 1 : 0);
	int startVector = Min(anchorVector, newVector);
	int endVector = Max(anchorVector, newVector) + 1;
	pw->patDisp.data->RectSelect(startVector, endVector,
		anchorField, startCol, endCol);
	if (newField == PDFV_HEADER)
	    newField = anchorField;
    } else if (withinField && pw->patDisp.multiClickState == ONE_CLICK) {
	char *string = pw->patDisp.data->GetFieldString(newVector, newField);
	startPos = startOfWord(string, startPos);
    	endPos = endOfWord(string, endPos);
    	pw->patDisp.data->CharSelect(newVector, newField, startPos, endPos);
    } else if (withinField && pw->patDisp.multiClickState == TWO_CLICKS &&
	    isCommentField(newField)) {
        char *string = pw->patDisp.data->GetFieldString(newVector, newField);
	startPos = startOfLine(string, startPos);
        endPos = endOfLine(string, endPos);
        pw->patDisp.data->CharSelect(newVector, newField, startPos,
		Min(endPos+1, strlen(EV_NS(string))));// 81770 01-20-2004 MEM
    } else if (withinField) {
	pw->patDisp.data->CharSelect(newVector, newField, startPos, endPos);
    } else {
	pw->patDisp.data->VectorSelect(Min(anchorVector, newVector),
		Max(anchorVector, newVector) + 1);
	if (newField == PDFV_HEADER) {
	    newField = PDFV_LABEL;
	    newCursorPos = pw->patDisp.hScrollPos[HF_LABEL];
	}
    }
    
    // Move the cursor
    simpleMoveCursor(pw, newVector, newField,
	    legalCursorPos(pw, newVector, newField, newCursorPos));
}

/** Turn display of the cursor on and off, and optionally the header and
index trackers (bolding) as well
*/
static void blankCursor(PatDispWidget w, int blankHdrTracker,
	int blankIndexTracker)
{
 //too spammy TR_DEBUG1(PATTERN_TOOL, BIT_19, 0, "blankCursor(%X)",   w );
    if (w->patDisp.cursorOn) {
	w->patDisp.cursorOn = False;
	drawCursorLocation(w);
    }
    if (blankHdrTracker && !w->patDisp.hdrTrackerBlanked) {
	w->patDisp.hdrTrackerBlanked  = True;
	if (w->patDisp.cursorField == PDFV_VECTOR) {
	    if (w->patDisp.data->GetSignalHeaderID(w->patDisp.cursorVector) ==
		    w->patDisp.data->GetSignalHeaderID(w->patDisp.topVector))
		PDDrawTopHeader(w, 0, 0, INT_MAX, INT_MAX, 
			w->patDisp.cursorPos, w->patDisp.cursorPos + 1);
	    PDDrawData(w, 0, 0, INT_MAX, INT_MAX, 0, INT_MAX, PDFV_HEADER,
		    w->patDisp.cursorPos, w->patDisp.cursorPos + 1);
	}
    }
    if (blankIndexTracker && !w->patDisp.indexTrackerBlanked) {
    	w->patDisp.indexTrackerBlanked = True;
	if (!isCommentField(w->patDisp.cursorField))
	    PDDrawData(w, 0, 0, INT_MAX, INT_MAX, w->patDisp.cursorVector,
		    w->patDisp.cursorVector + 1, PDFV_INDEX, 0, INT_MAX);
	
    }
}

static void unblankCursor(PatDispWidget w, int showHdrTracker,
	int showIndexTracker)
{
 //too spammy TR_DEBUG1(PATTERN_TOOL, BIT_19, 0, "unblankCursor(%X)",   w );
    if (!w->patDisp.cursorOn) {
    	w->patDisp.cursorOn = True;
    	drawCursorLocation(w);
    }
    if (showHdrTracker && w->patDisp.hdrTrackerBlanked) {
	w->patDisp.hdrTrackerBlanked = False;
	if (w->patDisp.cursorField == PDFV_VECTOR) {
	    if (w->patDisp.data->GetSignalHeaderID(w->patDisp.cursorVector) ==
		    w->patDisp.data->GetSignalHeaderID(w->patDisp.topVector))
		PDDrawTopHeader(w, 0, 0, INT_MAX, INT_MAX, 
			w->patDisp.cursorPos, w->patDisp.cursorPos + 1);
	    PDDrawData(w, 0, 0, INT_MAX, INT_MAX, 0, INT_MAX, PDFV_HEADER,
		    w->patDisp.cursorPos, w->patDisp.cursorPos + 1);
	}
    }
    if (showIndexTracker && w->patDisp.indexTrackerBlanked) {
    	w->patDisp.indexTrackerBlanked = False;
	if (!isCommentField(w->patDisp.cursorField))
	    PDDrawData(w, 0, 0, INT_MAX, INT_MAX, w->patDisp.cursorVector,
		    w->patDisp.cursorVector + 1, PDFV_INDEX, 0, INT_MAX);
    }
}

/** Draw the characters adjacent to the cursor (and the cursor itself,
 indirectly, if the cursorOn is true).
*/
static void drawCursorLocation(PatDispWidget w)
{
  //too spammy  TR_DEBUG1(PATTERN_TOOL, BIT_19, 0, "drawCursorLocation(%X)",   w );
    PDDrawData(w, 0, 0, INT_MAX, INT_MAX, w->patDisp.cursorVector,
	    w->patDisp.cursorVector+1, w->patDisp.cursorField,
	    w->patDisp.cursorPos - 1, w->patDisp.cursorPos + 1);
}

/** Xt timer procedure for autoscrolling
 */
static void autoScrollTimerProc(XtPointer clientData, XtIntervalId *)
{
 TR_DEBUG1(PATTERN_TOOL, BIT_19, 0, "autoScrollTimerProc(%X)", 
	    clientData );
    PatDispWidget w = (PatDispWidget)clientData;
    int ascent = 0, descent = 0;
    int font_min_Width = 0, font_max_Width = 0,fontHeight = 0;
    GetTextExtents( w->patDisp.fontStruct, &ascent, &descent, 
                    &font_min_Width, &font_max_Width, &fontHeight);
        
    // Figure out how far to scroll, and in which dimension.
    // Scroll away from the pointer, 1 character (horizontal), or 1 character
    // for each fontHeight distance from the mouse to the text (vertical).
    int headerDrag = w->patDisp.anchorField == PDFV_HEADER;
    int field = headerDrag ? HF_VECTOR : PDToHField[w->patDisp.anchorField];
    int fieldLeft = w->patDisp.fieldBoundaries[field-1];
    int fieldRight = w->patDisp.fieldBoundaries[field];
    int marginHeight = w->patDisp.marginHeight;
    int marginWidth = w->patDisp.marginWidth;
    int mouseX = w->patDisp.mouseX;
    int mouseY = w->patDisp.mouseY;
    int hScrollDist = 0;
    int vScrollDist = 0;
    if (mouseY >= w->core.height - marginHeight && !headerDrag)
	vScrollDist = 1 +
		((mouseY - w->core.height - marginHeight) / fontHeight) + 1;
    else if (mouseY < w->patDisp.topHeaderHeight + marginHeight && !headerDrag)
	vScrollDist = -1 - ((w->patDisp.topHeaderHeight + marginHeight -
	    	mouseY) / fontHeight);
    else if (mouseX >= fieldRight - marginWidth)
    	hScrollDist = 1;
    else if (mouseX < fieldLeft + marginWidth)
    	hScrollDist = -1;
    
    // Scroll vertically
    int toVector = 0, toLine = 0;
    if (vScrollDist != 0) {
	PDCountNLines(w, vScrollDist, w->patDisp.topVector,
		w->patDisp.topVectorLine, &toVector, &toLine, &vScrollDist);
	if (vScrollDist != 0)
	    PatDispScrollTo((Widget)w, toVector, toLine);
    }
    
    // Scroll horizontally
    if (hScrollDist != 0) {
	int scrollTo = w->patDisp.hScrollPos[field] + hScrollDist;
	int selType = w->patDisp.data->GetSelection()->Type();
	int fieldWidthInChars = (fieldRight - fieldLeft - 2*marginWidth) /
		font_min_Width;
	int fieldLength = field == HF_VECTOR ?
		w->patDisp.data->VectorVisFieldLength(w->patDisp.anchorVector,
		w->patDisp.scanWrapMargin) :
		w->patDisp.data->FieldLength(w->patDisp.anchorVector,
		HToPDField[field]);
	if (scrollTo >= 0 && selType != VECTOR_SELECTION &&
		(selType == RECTANGULAR_SELECTION || hScrollDist < 0 ||
		fieldLength - scrollTo >= fieldWidthInChars))
    	    PatDispScrollHorizTo((Widget)w, field, scrollTo);
	else
	    hScrollDist = 0;
    }
    
    // If scrolling was done, move the mouse position seen by adjustSelection
    // inside the field boundaries, so it will see a valid, in-field position.
    if (hScrollDist < 0)
	mouseX = fieldLeft + 1;
    if (hScrollDist > 0)
	mouseX = fieldRight - 1;
    if (vScrollDist < 0)
	mouseY = w->patDisp.topHeaderHeight + 1;
    if (vScrollDist > 0)
	mouseY = w->core.height - 1;
    
    // Continue the drag operation in progress.  If none is in progress
    // (safety check) don't continue to re-establish the timer proc
    if (w->patDisp.dragState == PRIMARY_DRAG) {
	adjustSelection(w, mouseX, mouseY);
    } else if (w->patDisp.dragState == PRIMARY_RECT_DRAG) {
	adjustSelection(w, mouseX, mouseY);
    } else if (w->patDisp.dragState == HEADER_DRAG) {
	adjustHeaderSelection(w, mouseX, mouseY);
    } else {
    	w->patDisp.autoScrollProcID = 0;
    	return;
    }
    
    // re-establish the timer proc (this routine) to continue processing
    w->patDisp.autoScrollProcID = XtAppAddTimeOut(
    	    XtWidgetToApplicationContext((Widget)w),
    	    AUTO_SCROLL_DELAY, autoScrollTimerProc, w);
}

/** Xt timer procedure for cursor blinking
 */
static void cursorBlinkTimerProc(XtPointer clientData, XtIntervalId *)
{
//too spammy  TR_DEBUG1(PATTERN_TOOL, BIT_19, 0, "cursorBlinkTimerProc(%X)",   clientData );
    PatDispWidget w = (PatDispWidget)clientData;
    
    // Reverse the state of the cursor
    if (w->patDisp.cursorOn)
    	blankCursor(w);
    else
    	unblankCursor(w);
    	
    // re-establish the timer proc (this routine) to continue processing
    w->patDisp.cursorBlinkProcID = XtAppAddTimeOut(
    	    XtWidgetToApplicationContext((Widget)w),
    	    w->patDisp.cursorBlinkRate, cursorBlinkTimerProc, w);
}

static int startOfLine(const char *string, int pos)
{
    for(int i=pos-1; i>=0; i--)
        if(string[i] == '\n')
            return(i + 1);
    return(0);
}

static int endOfLine(const char *string, int pos)
{
    int i = 0;
    for(i=pos; string[i] != '\0'; i++)
        if(string[i] == '\n')
            return(i);
    return(i);
}

static int startOfWord(const char *string, int pos)
{
    for(int i=pos-1; i>=0; i--)
        if(string[i] == ' ' || string[i] == '\t' || string[i] == '\n')
            return(i + 1);
    return(0);
}

static int endOfWord(const char *string, int pos)
{
    int i = 0;
    for(i=pos; string[i] != '\0'; i++)
        if(string[i] == ' ' || string[i] == '\t' || string[i] == '\n')
            return(i);
    return(i);
}

/** Select the word adjacent to the cursor
 */
static void selectWord(PatDispWidget w)
{
 TR_DEBUG1(PATTERN_TOOL, BIT_19, 0, "selectWord(%X)", 
	   w );
    int vector = w->patDisp.cursorVector;
    int field = w->patDisp.cursorField;
    int pos = w->patDisp.cursorPos;
    char *string = w->patDisp.data->GetFieldString(vector, field);
    if (field == PDFV_VECTOR) { // In vectors w/hidden signals, ignore hidden
    	HeaderData *hdr = w->patDisp.data->GetHeaderData(
		w->patDisp.data->GetSignalHeaderID(vector));
	if (!hdr->IsScanHeader()) {
	    hdr->HideVectorChars(string);
	    w->patDisp.data->CharSelect(vector, field, hdr->VisColToDataCol(
		    startOfWord(string, hdr->DataColToVisCol(pos))),
		    hdr->VisColToDataCol(endOfWord(string,
		    hdr->DataColToVisCol(pos))));
	}
    } else
	w->patDisp.data->CharSelect(vector, field,
		startOfWord(string, pos), endOfWord(string, pos));
    delete [] string;
}

/** Select the line containing the cursor if the field is a full-width
 comment, otherwise the whole field.
*/
static void selectFieldOrLine(PatDispWidget w)
{
 TR_DEBUG1(PATTERN_TOOL, BIT_19, 0, "selectFieldOrLine(%X)", 
	   w );
    int vector = w->patDisp.cursorVector;
    int field = w->patDisp.cursorField;
    int pos = w->patDisp.cursorPos;
    char *string = w->patDisp.data->GetFieldString(vector, field);
    
    if (field == PDFV_COMMENT_BEFORE || field == PDFV_COMMENT_AFTER)
	w->patDisp.data->CharSelect(vector, field,
		startOfLine(string, pos), endOfLine(string, pos));
    else
	w->patDisp.data->CharSelect(vector, field, 0, strlen(EV_NS(string)));// 81770 01-20-2004 MEM
    delete [] string;
}

/** Select all signals between the nearest separators in the header
 containing the current selection
*/
static void selectContiguousSignals(PatDispWidget pw)
{
 TR_DEBUG1(PATTERN_TOOL, BIT_19, 0, "selectContiguousSignals(%X)", 
	   pw );
    Selection *sel = pw->patDisp.data->GetSelection();
    if (sel->Type() != HEADER_SELECTION)
	return;
    HeaderHandle headerID = sel->HeaderID();
    HeaderData *hdr = pw->patDisp.data->GetHeaderData(headerID);
    int nSignals = hdr->NSignalsInHeader();
    int s = 0;
    for (s = sel->StartPos(); s > 0; s--)
	if (hdr->SignalDisplaysSeparator(s) || hdr->NVisColumnsInSignal(s) == 0)
	    break;
    int startSignal = s;
    for (s = sel->EndPos(); s < nSignals; s++)
	if (hdr->SignalDisplaysSeparator(s) || hdr->NVisColumnsInSignal(s) == 0)
	    break;
    int endSignal = s;
    pw->patDisp.data->HeaderSelect(headerID, startSignal, endSignal);
}

/** Select all signals in the header containing the current selection
 */
static void selectAllSignals(PatDispWidget pw)
{
 TR_DEBUG1(PATTERN_TOOL, BIT_19, 0, "selectAllSignals(%X)", 
	   pw );
    Selection *sel = pw->patDisp.data->GetSelection();
    if (sel->Type() != HEADER_SELECTION)
	return;
    HeaderHandle headerID = sel->HeaderID();
    HeaderData *hdr = pw->patDisp.data->GetHeaderData(headerID);
    pw->patDisp.data->HeaderSelect(headerID, 0, hdr->NSignalsInHeader());
}


/** Check loaded and write-locked status of current pattern and returns false
 if pattern modification should be prohibited.  Note that currently no form
 of read-only or write locked status is supported, and this routine is more
 of a placeholder for that.  All action routines are required to call this,
 and its current function is to ensure that actions don't try to write when
 there's no pattern to write into.
*/
static int checkNonWrite(Widget w, int)
{
    PatDispWidget pw = (PatDispWidget)w;

//     fprintf ( stderr, "checkNonWrite(%X) = %s\n", pw, pw->patDisp.data->PatternLoaded()?"LOADED":"RO" );

    if (!pw->patDisp.data->PatternLoaded())
	return FALSE;
    // Add read-only checking here
    return TRUE;
}

/** look at an action procedure's arguments to see if argument "key" has been
 specified in the argument list
*/
static int hasKey(const char *key, String *args, Cardinal *nArgs)
{
    int i = 0;
    
    for (i=0; i<*nArgs; i++)
    	if (!strcasecmp(args[i], key))
    	    return True;
    return False;
}

/** Return the overstrike setting appropriate to "field"
 */
static inline int overstrike(PatDispWidget w, int field)
{
    if(field == PDFV_VECTOR)
        return(w->patDisp.vecOverstrike);
    else if(field == PDFV_SYNC || field == PDFV_DSP )
        return(w->patDisp.vecOverstrike);

    return(w->patDisp.overstrike);  
}

/** Groom string for characters which don't print, and more importantly, of
those which would interfere with the ascii vector format.
*/
static void cleanCtrlChars(char *string)
{
    for (char *c=string; *c != '\0'; c++)
	if (*c < 0x1f && *c != '\n')
	    *c = ' ';
}

/** Decide whether trackers need redrawing for a change in cursor position
 */
static void trackersChange(PatDispWidget w, int newCursorVector,
	int newCursorField, int newCursorPos, int *headerTrackerChanges,
	int *indexTrackerChanges)
{
 TR_DEBUG4(PATTERN_TOOL, BIT_19, 0, "trackersChange(%X, %d, %d, %d )", 
	   w, newCursorVector, newCursorField, newCursorPos );
    *indexTrackerChanges = newCursorVector != w->patDisp.cursorVector ||
	    newCursorField != w->patDisp.cursorField;
    if (w->patDisp.cursorField != newCursorField) {
	*headerTrackerChanges = True;
	return;
    }
    if (newCursorField != PDFV_VECTOR) {
	*headerTrackerChanges = False;
	return;
    }
    int oldHdrID = w->patDisp.data->GetSignalHeaderID(w->patDisp.cursorVector);
    int newHdrID = w->patDisp.data->GetSignalHeaderID(newCursorVector);
    if (oldHdrID != newHdrID) {
	*headerTrackerChanges = True;
	return;
    }
    HeaderData *hdr = w->patDisp.data->GetHeaderData(oldHdrID);

    if ( hdr == NULL ) return;  // VG udig, nothing to track

    if (hdr->IsScanHeader()) {
	if (newCursorVector != w->patDisp.cursorVector) // different vector
	    *headerTrackerChanges = True;
	else if (newCursorPos == w->patDisp.cursorPos)  // cursor didn't move
	    *headerTrackerChanges = False;
	else {	    	    	    // same vector, different cursor position
	    *headerTrackerChanges = True;
	    int newSignal = 0, oldSignal = 0, newSignalPos = 0, oldSignalPos = 0;
	    w->patDisp.data->ScanPosToSignalOffset(w->patDisp.cursorVector,
		    w->patDisp.cursorPos, &oldSignal, &oldSignalPos);
	    w->patDisp.data->ScanPosToSignalOffset(newCursorVector,
		    newCursorPos, &newSignal, &newSignalPos);
	    *indexTrackerChanges = *indexTrackerChanges ||
		    oldSignal != newSignal ||
		    oldSignalPos / w->patDisp.scanWrapMargin !=
		    newSignalPos / w->patDisp.scanWrapMargin;
	}
	return;
    }
    int oldSignal = 0, newSignal = 0, endSignal = 0;
    hdr->DataColumnsToSignals(w->patDisp.cursorPos, w->patDisp.cursorPos+1,
	    &oldSignal, &endSignal);
    hdr->DataColumnsToSignals(newCursorPos, newCursorPos+1,
	    &newSignal, &endSignal);
    int oldPosIsSep = hdr->ColumnIsSeparator(w->patDisp.cursorPos);
    int newPosIsSep = hdr->ColumnIsSeparator(newCursorPos);
    *headerTrackerChanges = oldSignal != newSignal ||
	    oldPosIsSep && !newPosIsSep || newPosIsSep && !oldPosIsSep ||
	    hdr->SignalIsBus(newSignal) && hdr->SignalRadix(newSignal) == 1;
}
    
/** Returns True if field is a full-width comment
 */
static inline int isCommentField(int field)
{
    return field == PDFV_COMMENT_BEFORE || field == PDFV_COMMENT_AFTER;
}

/** Returns True if field is one where entry is prohibited (label and
 microinstruction fields of synthetic vectors).  Traversal and entry are
 allowed if somehow data managed to get in there (for example via a
 multi-line paste or by vectors being added to a pattern to change which
 vectors are synthetic).
*/
static inline int isProhibField(PatDispWidget w, int vector, int field)
{
 
  if ( w->patDisp.data->GetSERowView() > 0 )  // barnicle for small editors UDIG
    {
      int got = w->patDisp.data->GetSERowView (vector);
      //   printf ( "isProhibField (%X, %d, %d ) GetSERowView=%d = %d\n", w, vector, field,  w->patDisp.data->GetSERowView(), got );
      if ( got == SE_ONLYVEC && field != PDFV_VECTOR ) return true;  // = all fields except vector are disabled
      if ( got == SE_LABVEC && !( field == PDFV_VECTOR || field == PDFV_LABEL )  ) return true;  // = all fields except vector and label are disabled
      if ( got ==  SE_ONLYLAB && field != PDFV_LABEL ) return true;  // = all fields except label are disabled
      return false;
    }

    return (field == PDFV_MICRO || field == PDFV_LABEL) &&
	    w->patDisp.data->IsSynthVector(vector) &&
	    w->patDisp.data->FieldLength(vector, field) == 0;
}

 
