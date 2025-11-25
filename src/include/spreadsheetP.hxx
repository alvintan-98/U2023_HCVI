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
// Private include file for the enVision spreadsheet widget.
//
#ifndef SPREADSHEETP_H
#define SPREADSHEETP_H

#include <limits.h>
#include <stdarg.h>
#include <X11/Intrinsic.h>
#include <X11/IntrinsicP.h>
#include <Xm/XmP.h>
#include <Xm/PrimitiveP.h>
#include "spreadsheet.hxx"

// Default minimum column width of column 0 (row headings) in characters, if
// not specified by the user or implied by content.
const int DEFAULT_COL_0_WIDTH = 1;

// Number of pixels from a boundary line that the user may pick to
// begin a boundary drag
const int BOUNDARY_PICK_DIST = 3;

// Minimum sizes for (non hidden) row and columns
const int MIN_COL_WIDTH = 2 * BOUNDARY_PICK_DIST;
const int MIN_ROW_HEIGHT = 2 * BOUNDARY_PICK_DIST;

// m_entryPos takes either a text cursor position or one of these constants
// which indicate the spreadsheet entry mode: text entry, graphics entry,
// or cell selection.
enum entryMode {CELL_SELECT = -1, GRAPHICS_ENTRY = -2};

// xyToTextPos needs to know whether to return cursor positions (between
// characters), or character positions (on characters)
enum positionType {CURSOR_POS, CHARACTER_POS};

// For clip(Min/Max)Vis, what limits are being requested.
enum rowColEnum {ROW, COL};
enum fixedScrollingEnum {FIXED, SCROLLING};

// AppendF composes a printf-style formatted string with no length checking
// Do not use it if the string + arguments are longer than:
const int BUF_MAX_APPENDF_LEN = 4096;

// buffer.cxx
class Buffer {
    int m_length;           // Length of the text in the buffer (the length
                                // of the buffer itself must be calculated:
                                // gapEnd - gapStart + length)
    char *m_buf;                // Allocated memory where the data is stored
    int m_gapStart;             // Points to the first character of the gap
    int m_gapEnd;               // Points to the first char after the gap
        
    void moveGap(int pos);
    void reallocateBuf(int newGapStart, int newGapLen);

public:
    char *GetRange(int start, int end) const;
    int Length() { return m_length; }
    inline char GetCharacter(int pos) const;
    void Replace(int start, int end, const char *text);
    void Insert(int pos, const char *text);
    void Append(const char *text) { Insert(m_length, text); }
    void AppendF(const char *text, ...);
    void Delete(int start, int end);
    Buffer(int requestedSize=0);
    void Initialize(int requestedSize=0);
    void Destroy();
    ~Buffer();
    void SetAll(const char *text);
    char *GetAll() const;
};

// Structure for passing data to callbacks for the combo box dropdown list
struct comboBoxData {
    int row, col;
    Widget shell;
    Widget list;
    unsigned int firstBtnDownSerial;
    Boolean listSelectionNeedsStart;
    Time postTime;
};

// Structure for passing data to callbacks for the extended (TypeAhead) text box dropdown list
struct taTextBoxData {
    int row, col;
    Widget shell;
    Widget list;
    Boolean scrollUsed;
    Boolean hideList;
};
typedef struct _SpreadsheetClassPart {
    int ignore;
} SpreadsheetClassPart;

typedef struct _SpreadsheetClassRec {
    CoreClassPart  core_class;
    XmPrimitiveClassPart primitive_class;
    SpreadsheetClassPart  spreadsheet_class;
} SpreadsheetClassRec;

enum multiClickStates {NO_CLICKS, ONE_CLICK, TWO_CLICKS, THREE_CLICKS};

enum dragStates {NOT_CLICKED, H_BOUNDARY_CLICK, H_BOUNDARY_DRAG,
    V_BOUNDARY_CLICK, V_BOUNDARY_DRAG, TEXT_CLICK, TEXT_DRAG,
    CELL_CLICK, CELL_DRAG, COL_SEL_CLICK, COL_SEL_DRAG,
    ROW_SEL_CLICK, ROW_SEL_DRAG, COL_MOVE_CLICK, COL_MOVE_DRAG,
    ROW_MOVE_CLICK, ROW_MOVE_DRAG, DRAG_CANCELED, 
SHEET_BUSY // added 2-20-03 VG 
};

typedef struct _SpreadsheetPart {
} SpreadsheetPart;

//
// _SpreadsheetRec is the spreadsheet's widget instance structure defined as a
// C++ class.  It does not have a constructor, because it is created and
// allocated by Xt, which thinks it is a plain C struct.  The code for this
// class is spread over nine files: spreadsheet.cxx, actions.cxx, draw.cxx,
// format.cxx, content.cxx, drag.cxx, print.cxx, buffer.cxx, and widgets.cxx.
//
typedef struct _SpreadsheetRec {
   CorePart        core;
   XmPrimitivePart primitive;

    // resources
    SpreadsheetInterface *m_io;
    Pixel m_background, m_gridPixel, m_selectPixel, m_entryHighlightPixel;
    Pixel m_cursorFGPixel, m_headingFGPixel, m_headingBGPixel;
    Pixel m_headTopShadPixel, m_headBottomShadPixel, m_separatorPixel;
    Pixel m_borderMarkPixel, m_marker1Pixel, m_marker2Pixel, m_controlPixel, m_marker3Pixel;
    Pixel m_controlFGPixel, m_controlTopShadPixel, m_controlBottomShadPixel;
    XFontStruct *m_fontStruct, *m_boldFontStruct, *m_headingFont;
    XFontStruct *m_boldHeadingFont, *m_tinyZoomFont;
    char *m_psPlainFont, *m_psBoldFont, *m_psHeadingFont, *m_psHeadingBGColor;
    Boolean m_jumpScroll;
    int m_marginWidth;
    int m_highlightWidth;
    int m_separatorWidth;
    int m_comboMaxVis;
    int m_cursorBlinkRate;
    Widget m_vScrollBar, m_hScrollBar;
    Widget m_textEntryW;
    XtCallbackList m_focusInCB;
    XtCallbackList m_focusOutCB;
    
    // widget methods (spreadsheet.cxx)
    static void initialize(Widget, Widget, Arg*, unsigned*);
    static void destroy(Widget w);
    static void resize(Widget w);
    static void redisplay(Widget w, XEvent *event, Region region);
    static Boolean setValues(Widget, Widget, Widget, Arg*, unsigned*);
    static void realize(Widget w, XtValueMask *valueMask,
        XSetWindowAttributes *attributes);
    
private:
    GC m_gc, m_gc1, m_userGC;
    Cursor cellSelectCursor, vDivideCursor, hDivideCursor; // 3-12-03 VG 
    Cursor ibeamCursor, arrowCursor, rowDragCursor, colDragCursor;
    Cursor busyCursor; // added 2-20-03 VG  
    int *m_colBoundaries, *m_rowBoundaries;
    int m_hScrollOffset, m_vScrollOffset;
    int m_entryRow, m_entryCol;     // Cell in which user is typing, or -1
                                        //  if no cell selected for text entry
    int m_entryPos;                     // Cursor position in entry text or -1
                                        //  if not in type-in mode
    Buffer m_entryBuf;                  // The text in the cell where the user
                                    //  is typing.
    int m_entrySelStart, m_entrySelEnd; // Range of selected text within the
                                        //  typein area, or -1 if no selection
    int m_entryScrollOffset;            // Amount by which entry text is
                                    //  scrolled from its normal position
    int m_selTop, m_selLeft;            // Selected rectangle of cells,
    int m_selBottom, m_selRight;    //  inclusive of bottom/right
    int m_cursorOn;                     // Cursor blanking
    Time m_lastBtnDown;         // Timestamp of last button down event
                        // for multi-click recognition
    int m_multiClickState;      // How many clicks in this multi-click
                        // sequence so far
    int m_mouseX, m_mouseY;     // Last known mouse position in drag
                        // operation (for autoscroll)
    int m_dragState;                    // Marker for drag in progress
    int m_btnDownX, m_btnDownY;     // Original button press starting drag
    int m_anchorRow, m_anchorCol;       // Where original click landed to start
                                        //  cell selection
    int m_anchorPos;                    // Where original click landed to start
                                        //  text selection
    int *m_dragOrigBoundaries;          // State of col or row boundaries before
                                        //  drag operation began
    XtIntervalId m_autoScrollProcID;    // id of timer proc for cursor blink
    XtIntervalId m_cursorBlinkProcID;   // id of timer proc for cursor blink
    int m_visibility;           // Window visibility (see XVisibility
                        //  event)
    int m_dragMoveTargetRow;            // During row/col move (rearangement)
    int m_dragMoveTargetCol;        //  dragging, the target row/col
    Boolean m_zoomedOut;                // Spreadsheet is in miniature zoomed
                                        //  out state.
    Boolean m_modifyingTextW;           // Flag set when changing attached text
                                        //  widget to prevent circular mods
    Boolean m_highlightUnfocused;   // Flag set when the attached text
                                        //  widget is ours and has focus or
                                        //  our combo-box drop-down is posted
    Boolean m_entryControlPressed;      // The entry cell is on a built-in
                                        //  control and the button has been
                                        //  clicked but not yet released
    Boolean m_entryControlArmed;    // The entry cell control button should
                                        //  be drawn in its "armed" (will
                                        //  toggle when released) state
    comboBoxData *m_comboBoxData;       // Holds pointers and data used for
                                        //  managing combo box drop down list
    taTextBoxData *m_taTextBoxData;     // Holds pointers and data used for
                                        //  managing TypeAhead text box drop down list
    int m_bufferUndoID;                 // Undo groupID for canceling the last
                                        //  buffer entry undo operation
    int m_multiCellIDForStore;          // For passing multiCellOpIDs on to
                                        //  interface class' MultiCellOpID fn
    shStoreOpType m_storeOpType;        // For passing operation type on to
                                        //  interface class StoreOpType fn
    static int M_nextMultiCellID;   // For generating multiCellOpIDs
    int m_cutpaste;                     // for the disabling of intrinsic cut, 
                                        // paste actions. 4-18-03 VG  
                                        
    int m_multirow_paste;                 // for disabling/enabling multiple
                                        // row pastes. 02-17-2004 MEM
    Boolean m_listMode;     //specialized form of the sheet 

    int getMarginWidth() { return m_zoomedOut ? 0 : m_marginWidth; }
    int getSeparatorWidth() { return m_zoomedOut ? 1 : m_separatorWidth; }
    
    // spreadsheet.cxx
    void initVScrollBar();
    void initHScrollBar();
    void initTextEntryWidget();
    // added so the the EditorWorks destruction of whole editors wouldn't
    // cause a crash due to remaining callbacks
    void detachTextEntryWidget(); 
    static void hScrollCB(Widget w, XtPointer clientData, XtPointer callData);
    static void vScrollCB(Widget w, XtPointer clientData, XtPointer callData);
    static void vScrollPageCB(Widget w, XtPointer clientData,
        XtPointer callData);
    static void hScrollPageCB(Widget w, XtPointer clientData,
        XtPointer callData);
    static void textActivateCB(Widget w, XtPointer clientData,
        XtPointer callData);
    static void textModifyVerifyCB(Widget w, XtPointer clientData,
        XtPointer callData);
    static void textModifyCB(Widget w, XtPointer clientData,
        XtPointer callData);
    static void textFocusInCB(Widget w, XtPointer clientData,
        XtPointer callData);
    static void textFocusOutCB(Widget w, XtPointer clientData,
        XtPointer callData);
    static void visibilityEH(Widget w, XtPointer data, XEvent *event,
        Boolean *continueDispatch);
    void updateHScrollBarParams();
    void updateVScrollBarParams();
    void updateEntryTextWidget();
    void clearEntryTextWidget();
    int jumpScrollIndexToScrollOffset(int index);
    int scrollOffsetToJumpScrollIndex(int offset);
    int maxJumpScrollIndex();
    
    // actions.cxx
    void pageUp();
    void pageDown();
    void pageLeft();
    void pageRight();
    static void cursorBlinkTimerProc(XtPointer clientData,  XtIntervalId *id);
    Boolean moveEntryCellUp(String *args=NULL, Cardinal *nArgs=NULL);
    Boolean moveEntryCellDown(String *args=NULL, Cardinal *nArgs=NULL);
    Boolean moveEntryCellLeft(String *args=NULL, Cardinal *nArgs=NULL);
    Boolean moveEntryCellRight(String *args=NULL, Cardinal *nArgs=NULL);
    void moveCursor(int pos, String *args=NULL, Cardinal *nArgs=NULL,
        Boolean preserveSelection=False);
    void keyMoveExtendSelection(int fromPos);
    void beginEntryMode(int pos=-1);
    Boolean completeCellEntry();
    Boolean changeEntryCell(int row, int col, Boolean doUnselect=True,
        String *args=NULL, Cardinal *nArgs=NULL);
    void cancelEntry();
    void checkAutoShowInsertPos();
    void checkAutoShowEntryCell();
    Boolean deletePendingSelection();
    Boolean graphicsKeyEvent(XEvent *event, const char *keyChars);
    Boolean graphicsMouseEvent(XEvent *event);
    void graphicsCompleteEntry();
    void expandColToFitData(int col);
    void selectWord();
    void selectLine();
    void sheet_busy( int ); // added 2-20-03 VG 
    int is_sheet_busy();    // added 2-20-03 VG 

    Boolean doListMode(); // added 2009-05-05 MEM
    void enableListMode(Boolean listMode);// added 2009-05-05 MEM
    // draw.cxx
    void drawShadows();
    void drawHighlight();
    // when in list mode, will use this drawing function added 05-04-2009 MEM
    void drawListCell(int row, int col, int fromChar=-1, int toChar=INT_MAX);

    void drawCell(int row, int col, int fromChar=-1, int toChar=INT_MAX);
    void drawCursor(int x, int y, XFontStruct *font);
    void drawCellRange(int topRow, int leftCol, int bottomRow, int rightCol);
    void drawCells(int topRow=0, int leftCol=0, int bottomRow=INT_MAX,
        int rightCol=INT_MAX, int rectX=0, int rectY=0,
        int rectWidth=INT_MAX, int rectHeight=INT_MAX);
    void scrollVertically(int newVOffset, Boolean updateScrollBar=True);
    void scrollHorizontally(int newHOffset, Boolean updateScrollBar=True);
    void updateCursorWindows();
    void blankCursor();
    void unblankCursor();
    void drawCursorLocation();
    Boolean isSelected(int row, int col, SHStyleData *style);
    Boolean inRowOrColOfSel(int row, int col, Boolean *invertShadows=NULL);
    Boolean isEntryCell(int row, int col);
    static void clip(Display *display, GC gc, int minX, int minY, int maxX,
        int maxY);
    static void clipAroundRect(Display *display, GC gc, int minX, int minY,
        int maxX, int maxY, int holeMinX, int holeMinY, int holeMaxX,
        int holeMaxY);
    static Boolean toggleOnString(const char *string);
    
    // format.cxx
    void initRowColBoundaries();
    int defaultColWidth(int col);
    int defaultRowHeight(int row);
    int xyToCell(int x, int y, int *row, int *col);
    int xyToTextPos(int x, int y, positionType posType);
    Boolean locateCell(int row, int col, int *top, int *left, int *right,
        int *bottom, int *topClip, int *leftClip, int *rightClip,
            int *bottomClip, int *gridRight=NULL, int *gridBottom=NULL);
    Boolean getCellTextData(int row, int col, char **string=NULL,
        XFontStruct **font=NULL, int *startX=NULL, int *endX=NULL,
        int *textRLeft=NULL, int *textRTop=NULL, int *textRRight=NULL,
        int *textRBottom=NULL, int *leftClip=NULL, int *topClip=NULL,
        int *rightClip=NULL, int *bottomClip=NULL);
    int clipMaxVis(int rowCol, int nonScrolling, int pixLimit, int cellLimit);
    int clipMinVis(int rowCol, int nonScrolling, int pixLimit, int cellLimit);
    Boolean hiddenRow(int row);
    Boolean hiddenCol(int col);
    int leftOfCol(int col);
    int topOfRow(int row);
    int rowToScrollOffset(int row);
    int colToScrollOffset(int col);
    int scrollOffsetToRow(int offset, int *remainder=NULL);
    int scrollOffsetToCol(int offset, int *remainder=NULL);
    Boolean inBoundaryDragRegion(int x, int y, int *boundaryRow,
        int *boundaryCol);
    unsigned int getStyleFlags(int row, int col);
    void getStyle(int row, int col, SHStyleData *styleData);
    void composeStyleData(SHStyleData *styleDataOut, SHStyleData *styleDataIn);
    void showRows(int fromRow, int toRow, Boolean suppressRedraw=False);
    void showCols(int fromCol, int toCol, Boolean suppressRedraw=False);
    void hideRows(int fromRow, int toRow, Boolean suppressRedraw=False);
    void hideCols(int fromCol, int toCol, Boolean suppressRedraw=False);
    void hideSelected();
    void showHidden();
    void zoomIn();
    void zoomOut();
    
    // content.cxx
    void replace(int fromPos, int toPos, const char *text);
    void updateTextSelection(int pos, int nDeleted, int nInserted);
    void insertAtCursor(const char *string, int allowPendingDelete=True);
    void insertCellsOrText(const char *string, Boolean taggedAsTable,
        Boolean replaceSelection, const char *undoLabel);
    void overlayCells(const char *string, Boolean replaceSelection,
        const char *undoLabel);
    void storeTabDelimTable(const char *string, int startRow, int startCol,
        int endRow, int endCol, Boolean padToLimit, int undoType,
        const char *undoLabel);
    // 116474 2007-11-06 MEM added optional label argment so that CutToClipboard's undo string
    // would say Cut NOT Delete.
    Boolean deleteSelected(const char * optional_label = False);
    char *makeSelectionString();
    char *makeTabDelimTable(int top, int left, int bottom, int right);
    void constrainSelRect(int &fromRow, int &fromCol, int &toRow,
        int &toCol);
    void copyTo(XEvent *event);
    void moveTo(XEvent *event);
    static Boolean convertSelectionCB(Widget w, Atom *, Atom *target,
        Atom *type, XtPointer *value, unsigned long *length, int *format);
    static void loseSelectionCB(Widget w, Atom *);
    static void getSelectionCB(Widget w, XtPointer clientData, Atom *selType,
        Atom *type, XtPointer value, unsigned long *length, int *format);
    void copyToClipboard();
    void cutToClipboard();
    void pasteFromClipboard();
    void selectCells(int top, int left, int bottom, int right,
        Boolean suppressRedraw=False);
    void selectText(int fromPos, int toPos, Boolean suppressRedraw=False);
    void selectRows(int fromRow, int toRow, Boolean suppressRedraw=False);
    void selectCols(int fromCol, int toCol, Boolean suppressRedraw=False);
    void unselect(Boolean suppressRedraw=False);
    void redisplayCellSel(int oldTop, int oldLeft, int oldBottom,
        int oldRight);
    void redisplayTextSel(int oldStart, int oldEnd);
    void redisplayTrackedHeadings(int oldTop, int oldLeft, int oldBottom,
        int oldRight, int newTop, int newLeft, int newBottom, int newRight);
    void drawColTrackers(int left, int right);
    void drawRowTrackers(int top, int bottom);
    char *getCellText(int row, int col, Boolean isCellOp,
        Boolean useSource=False);
    Boolean setCellText(int row, int col, const char *text, Boolean isCellOp,
        shStoreOpType opType, int undoType=0,
        const char *undoLabel=LABEL_WITH_CONTENT, int multiCellID=0);
    void enableCutPaste(int value); // gate these services  4-18-03 VG 
    int  getCutPaste();  // returns the state of the service 4-18-03 VG 
    void enableMultiRowCCP(int value); // gate this service 2-17-04 MEM  
    int getMultiRowCCP(); // returns the state of the service 2-17-04 MEM

    // drag.cxx
    void beginRowOrColDrag(XEvent *event);
    void extendStart(XEvent *event);
    void dragAdjust(XEvent *event);
    void adjustCellSelection(int x, int y);
    void adjustTextSelection(int x, int y);
    void adjustHeadingSelection(int x, int y);
    void dragBoundary(int mouseX, int mouseY);
    void dragRows(int mouseY, Boolean afterScroll=False);
    void dragCols(int mouseX, Boolean afterScroll=False);
    void endDragMove();
    void dragEnd(XEvent *event);
    void cancelDrag();
    int checkAutoScroll(int x, int y);
    void moveRows(int fromRow, int thruRow, int targetRow,
        Boolean selectMovedCols, int undoType, const char *undoLabel,
        Boolean suppressRedraw=False);
    void moveRowData(int fromRow, int toRow, int targetRow);
    void moveCols(int fromCol, int thruCol, int targetCol,
        Boolean selectMovedCols, int undoType,const char *undoLabel,
        Boolean suppressRedraw=False);
    void moveColData(int fromCol, int toCol, int targetCol);
    static void autoScrollTimerProc(XtPointer clientData, XtIntervalId *id);
    
    // print.cxx
    void createPagePS(Buffer *outBuf, int left, int top, int right,int bottom,
        double pageHeight, double pageMargin, Boolean landscape);
    void createCellPS(Buffer *outBuf, int row, int col, int left, int top);
    void createTextPS(Buffer *outBuf, const char *string, const char *psColor,
        const char *psFontName, XFontStruct *matchXFont, int x, int y,
        int width, int height, shAlignType vAlign, shJustifyType justify);
    
    // widgets.cxx
    void  drawToggleButton(int row, int col);
    Boolean toggleButtonMouseEvent(int row, int col, XEvent *event);
    void toggleButtonKeyEvent(XEvent *event);
    void comboBoxKeyEvent(XEvent *event);
    void spinBoxKeyEvent(XEvent *event);
    void taTextBoxKeyEvent(XEvent *event);
    int comboBoxIconWidth(int row, int col);
    int spinBoxIconWidth(int row, int col);
    void drawComboBoxIcon(int row, int col);
    void drawSpinBoxIcon(int row, int col);
    Boolean comboBoxMouseEvent(int row, int col, XEvent *event);
    Boolean spinBoxMouseEvent(int row, int col, XEvent *event);
    void toggleToggleButton(int row, int col);
    void spinSpinBox(int row, int col);
    void popUpComboBoxList(int row, int col, XEvent *event);
    void popUpTATextBoxList(int row, int col, XEvent *event, Boolean textChanged);
    void popDownComboBoxList(Boolean acceptSelection);
    void popDownTATextBoxList(Boolean acceptSelection);
    Boolean comboBoxListKeyEvent(XKeyEvent *event, Boolean ignoreSel=False);
    static void listEH(Widget, XtPointer, XEvent*, Boolean*);
    static void listSelectCB(Widget, XtPointer, XtPointer);
    static void taListSelectCB(Widget, XtPointer, XtPointer);
    static void shellEH(Widget, XtPointer, XEvent*, Boolean*);
    static void taShellEH(Widget, XtPointer, XEvent*, Boolean*);
    static void scrollBarEH(Widget, XtPointer, XEvent*, Boolean*);
    static void taScrollBarEH(Widget, XtPointer, XEvent*, Boolean*);
    
public:
    // Widget actions.  For Sun's C++ these can be private, with XtActionRec as
    // a friend class, but for some reason for gcc, declaring XtActionRec a
    // friend class is not sufficient, and they must be public. Defined in
    // actions.cxx
    static void grabFocusAP(Widget, XEvent*, String*, Cardinal*);
    static void selfInsertAP(Widget, XEvent*, String*, Cardinal*);
    static void insertStringAP(Widget, XEvent*, String*, Cardinal*);
    static void deletePreviousCharacterAP(Widget, XEvent*, String*, Cardinal*);
    static void deleteNextCharacterAP(Widget, XEvent*, String*, Cardinal*);
    static void focusInAP(Widget, XEvent*, String*, Cardinal*);
    static void focusOutAP(Widget, XEvent*, String*, Cardinal*);
    static void extendStartAP(Widget, XEvent*, String*, Cardinal*);
    static void processCtrlBtn1AP(Widget, XEvent*, String*, Cardinal*);
    static void dragAdjustAP(Widget, XEvent*, String*, Cardinal*);
    static void dragEndAP(Widget, XEvent*, String*, Cardinal*);
    static void processCancelAP(Widget, XEvent*, String*, Cardinal*);
    static void pasteClipboardAP(Widget, XEvent*, String*, Cardinal*);
    static void copyClipboardAP(Widget, XEvent*, String*, Cardinal*);
    static void cutClipboardAP(Widget, XEvent*, String*, Cardinal*);
    static void beginRowColDragAP(Widget, XEvent*, String*, Cardinal*);
    static void copyToOrEndDragAP(Widget, XEvent*, String*, Cardinal*);
    static void endDragMoveAP(Widget, XEvent*, String*, Cardinal*);
    static void copyToAP(Widget, XEvent*, String*, Cardinal*);
    static void moveToAP(Widget, XEvent*, String*, Cardinal*);
    static void processUpAP(Widget, XEvent*, String*, Cardinal*);
    static void processDownAP(Widget, XEvent*, String*, Cardinal*);
    static void processRightAP(Widget, XEvent*, String*, Cardinal*);
    static void processLeftAP(Widget, XEvent*, String*, Cardinal*);
    static void processReturnAP(Widget, XEvent*, String*, Cardinal*);
    static void processTabAP(Widget, XEvent*, String*, Cardinal*);
    static void deletePreviousWordAP(Widget, XEvent*, String*, Cardinal*);
    static void deleteToStartOfLineAP(Widget, XEvent*, String*, Cardinal*);
    static void deleteToEndOfLineAP(Widget, XEvent*, String*, Cardinal*);
    static void forwardWordAP(Widget, XEvent*, String*, Cardinal*);
    static void backwardWordAP(Widget, XEvent*, String*, Cardinal*);
    static void bolOrLeftCellAP(Widget, XEvent*, String*, Cardinal*);
    static void eolOrRightCellAP(Widget, XEvent*, String*, Cardinal*);
    static void cellStartOrTopCellAP(Widget, XEvent*, String*, Cardinal*);
    static void cellEndOrBottomCellAP(Widget, XEvent*, String*, Cardinal*);
    static void pageUpAP(Widget, XEvent*, String*, Cardinal*);
    static void pageDownAP(Widget, XEvent*, String*, Cardinal*);
    static void pageLeftAP(Widget, XEvent*, String*, Cardinal*);
    static void pageRightAP(Widget, XEvent*, String*, Cardinal*);
    static void selectAllAP(Widget, XEvent*, String*, Cardinal*);
    static void deselectAllAP(Widget, XEvent*, String*, Cardinal*);
    static void graphicsMouseEventAP(Widget, XEvent*, String*, Cardinal*);
    static void graphicsKeyEventAP(Widget, XEvent*, String*, Cardinal*);
    static void hideAP(Widget, XEvent*, String*, Cardinal*);
    static void showHiddenAP(Widget, XEvent*, String*, Cardinal*);
    static void postBGMenuAP(Widget, XEvent*, String*, Cardinal*);
    static void zoomInAP(Widget, XEvent*, String*, Cardinal*);
    static void zoomOutAP(Widget, XEvent*, String*, Cardinal*);
    static void activateCellAP(Widget, XEvent*, String*, Cardinal*);
    static void activateEditModeAP(Widget, XEvent*, String*, Cardinal*);
    static void undoAP(Widget, XEvent*, String*, Cardinal*);
    static void redoAP(Widget, XEvent*, String*, Cardinal*);
    // Type ahead
    static void positioningTATextBoxList(Widget, int, int, SHStyleData);

    friend class SpreadsheetInterface;
    friend class SHPasteHandler;
    friend class XtActionRec;
    friend class enterUndoOp;
    friend class bufferUndoOp;
    friend class rowMoveUndoOp;
    friend class colMoveUndoOp;
    friend class rowDeleteUndoOp;
    friend class colDeleteUndoOp;
	
} SpreadsheetRec;


#endif
