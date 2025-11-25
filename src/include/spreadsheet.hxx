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
// Include file for enVision spreadsheet widget.  For information on how to use
// the spreadsheet widget including documentation for all of the routines
// declared below, see the file USING in the spreadsheet widget source
// directory (...?)
//
#ifndef  Spreadsheet_H
#define  Spreadsheet_H

#include <X11/Intrinsic.h>
#include <limits.h>
#include <pointer_base.hxx>

#include <xpm.h>

#ifndef NO_UNDO
#include "undo.hxx"
#endif

// for seeking to represent we've reached the end of the cell string
#define SEARCH_CELL_END 111111
#define SEARCH_CELL_BEGIN 0

// Built-in cell display styles
const int SH_START_PREDEF = 1000;
const int SH_N_BUILTIN_STYLES = 11;
enum shStyles {SH_STY_PLAIN=SH_START_PREDEF, SH_STY_ROW_HEADING,
    SH_STY_COL_HEADING, SH_STY_READ_ONLY, SH_STY_BOLD, SH_STY_GRAPHIC,
    SH_STY_MIXED, SH_STY_TOGGLE_BUTTON, SH_STY_COMBO_BOX, SH_STY_SPIN_BOX, SH_STY_TA_TEXT_BOX};

// Cell display modes
enum shDisplayMode {SH_TEXT_MODE, SH_GRAPHICS_MODE, SH_MIXED_MODE,
    SH_TOGGLE_BUTTON_MODE, SH_COMBO_BOX_MODE, SH_SPIN_BOX_MODE, SH_TA_TEXT_BOX_MODE};

// Text justification and alignment settings
enum shAlignType {SH_BOTTOM_ALIGN, SH_TOP_ALIGN, SH_CENTER_ALIGN};
enum shJustifyType {SH_LEFT_JUSTIFY, SH_RIGHT_JUSTIFY, SH_CENTER_JUSTIFY};

// Selection types
enum shSelectionType {SH_NO_SELECTION=0, SH_ROW_SELECTION, SH_COL_SELECTION,
    SH_CELL_SELECTION, SH_TEXT_SELECTION};

//Automatic heading types (note that SH_HEADING_STRING_LIST is for internal use)
enum shHeadings {SH_NO_HEADING, SH_NUMBERED, SH_SMALL_LETTERED, SH_CAP_LETTERED,
    SH_HEADING_STRING_LIST};

enum shStoreOpType {SH_TEXT_ENTRY, SH_CELL_ENTRY, SH_UNDO, SH_DRAG_OP,
    SH_EXTERNAL_OP};

enum shDragResult { SH_DRAG_TYPICAL, SH_DRAG_CUSTOM_OK, SH_DRAG_CUSTOM_FAIL};

// for specifying corner(s) for marker1 markers, ORable. 3-12-03 VG
const int SH_MK1_BOTRIGHT = 0x1;
const int SH_MK1_TOPRIGHT = 0x2;
const int SH_MK1_BOTLEFT = 0x4;
const int SH_MK1_TOPLEFT = 0x8;


// for specifying borders for marker3 markers, ORable. 9-14-05 VG
const int SH_MK3_BOTTOM = 0x1;
const int SH_MK3_TOP = 0x2;
const int SH_MK3_LEFT = 0x4;
const int SH_MK3_RIGHT = 0x8;



// for additional drawing of marker2 markers 3-12-03 VG
enum shMarker2Display { SH_MK2_UNDERLINE, SH_MK2_BOX, SH_MK2_VBRACE,
            SH_MK2_HBRACE, SH_MK2_LCHBAR, SH_MK2_RCHBAR };

// Row value for PostBGMenu callback indicating that the menu post button
// was clicked outside of any cell
const int SH_NOT_IN_CELL = -2;

// Special string value for SetCellText undoLabel which says to use quoted cell
// content as undo menu item text
#define LABEL_WITH_CONTENT (const char *)1

// Default column width in characters, used if column widths are not specified
const int DEFAULT_COLUMN_WIDTH = 10;

// Default printer page width, height, and margin for PostScript pagination
const double DEFAULT_PS_PAGE_WIDTH = 8.5;
const double DEFAULT_PS_PAGE_HEIGHT = 11;
const double DEFAULT_PS_PAGE_MARGIN = .25;

// Style flags
const int SH_READ_ONLY = 1 << 0;
const int SH_NO_SELECT = 1 << 1;
const int SH_NO_TEXT_EDIT = 1 << 2;
const int SH_TRACK_SELECTION = 1 << 3;
const int SH_BLANK_GRAPHICS = 1 << 4;
const int SH_BORDER_MARK = 1 << 5;
const int SH_MARKER_1 = 1 << 6;
const int SH_MARKER_2 = 1 << 7;
const int SH_MARKER_3 = 1 << 8;
const int SH_HEADING_SHADOWS = 1 << 9;
const int SH_ROW_HEADING_BEHAVIOR = 1 << 10;
const int SH_COL_HEADING_BEHAVIOR = 1 << 11;
const int SH_OWNS_PS_FONT = 1 << 12;
const int SH_OWNS_PS_FOREGROUND = 1 << 13;
const int SH_OWNS_PS_BACKGROUND = 1 << 14;
const int SH_OWNS_CHOICE_LIST = 1 << 15;

// Style change flags
const int SH_CHANGE_DISPLAY_MODE = 1 << 0;
const int SH_CHANGE_FONT = 1 << 1;
const int SH_CHANGE_BACKGROUND = 1 << 2;
const int SH_CHANGE_FOREGROUND = 1 << 3;
const int SH_CHANGE_CONTROL_COLOR = 1 << 4;
const int SH_CHANGE_BORDER_MARK_COLOR = 1 << 5;
const int SH_CHANGE_MARKER_1_COLOR = 1 << 6;
const int SH_CHANGE_MARKER_2_COLOR = 1 << 7;
const int SH_CHANGE_MARKER_3_COLOR = 1 << 8;
const int SH_CHANGE_TOP_SHADOW_COLOR = 1 << 9;
const int SH_CHANGE_BOTTOM_SHADOW_COLOR = 1 << 10;
const int SH_CHANGE_TEXT_JUSTIFY = 1 << 11;
const int SH_CHANGE_TEXT_VERT_ALIGN = 1 << 12;
const int SH_CHANGE_TEXT_LOCATION = 1 << 13;
const int SH_CHANGE_PS_FONT = 1 << 14;
const int SH_CHANGE_PS_BACKGROUND = 1 << 15;
const int SH_CHANGE_PS_FOREGROUND = 1 << 16;
const int SH_CHANGE_STRING_LIMIT = 1 << 17;
const int SH_CHANGE_CHOICE_LIST = 1 << 18;
const int SH_CHANGE_MARKER1_CORNER = 1 << 19;
const int SH_CHANGE_MARKER2_DRAW = 1 << 20;
const int SH_CHANGE_MARKER3_DRAW = 1 << 21;

// Resource strings
#define spreadsheetNinterface "interface"
#define spreadsheetCInterface "Interface"
#define spreadsheetNplainFont "plainFont"
#define spreadsheetCPlainFont "PlainFont"
#define spreadsheetNboldFont "boldFont"
#define spreadsheetCBoldFont "BoldFont"
#define spreadsheetNheadingFont "headingFont"
#define spreadsheetCHeadingFont "HeadingFont"
#define spreadsheetNboldHeadingFont "boldHeadingFont"
#define spreadsheetCBoldHeadingFont "BoldHeadingFont"
#define spreadsheetNtinyZoomFont "tinyZoomFont"
#define spreadsheetCTinyZoomFont "TinyZoomFont"
#define spreadsheetNpsPlainFont "psPlainFont"
#define spreadsheetCPSPlainFont "PSPlainFont"
#define spreadsheetNpsBoldFont "psBoldFont"
#define spreadsheetCPSBoldFont "PSBoldFont"
#define spreadsheetNpsHeadingFont "psHeadingFont"
#define spreadsheetCPSHeadingFont "PSHeadingFont"
#define spreadsheetNpsHeadingBGColor "psHeadingBGColor"
#define spreadsheetCPSHeadingBGColor "CPSHeadingBGColor"
#define spreadsheetNmarginWidth "marginWidth"
#define spreadsheetCMarginWidth "MarginWidth"
#define spreadsheetNseparatorWidth "separatorWidth"
#define spreadsheetCSeparatorWidth "SeparatorWidth"
#define spreadsheetNhighlightWidth "highlightWidth"
#define spreadsheetCHighlightWidth "HighlightWidth"
#define spreadsheetNjumpScroll "jumpScroll"
#define spreadsheetCJumpScroll "JumpScroll"
#define spreadsheetNforegroundColor "foregroundColor"
#define spreadsheetCForegroundColor "ForegroundColor"
#define spreadsheetNbackgroundColor "backgroundColor"
#define spreadsheetCBackgroundColor "BackgroundColor"
#define spreadsheetNgridColor "gridColor"
#define spreadsheetCGridColor "GridColor"
#define spreadsheetNseparatorColor "separatorColor"
#define spreadsheetCSeparatorColor "SeparatorColor"
#define spreadsheetNheadingBackground "headingBackground"
#define spreadsheetCHeadingBackground "HeadingBackground"
#define spreadsheetNheadingForeground "headingForeground"
#define spreadsheetCHeadingForeground "HeadingForeground"
#define spreadsheetNheadingTopShadowColor "headingTopShadowColor"
#define spreadsheetCHeadingTopShadowColor "HeadingTopShadowColor"
#define spreadsheetNheadingBottomShadowColor "headingBottomShadowColor"
#define spreadsheetCHeadingBottomShadowColor "HeadingBottomShadowColor"
#define spreadsheetNcontrolColor "controlColor"
#define spreadsheetCControlColor "ControlColor"
#define spreadsheetNborderMarkColor "borderMarkColor"
#define spreadsheetCBorderMarkColor "BorderMarkColor"
#define spreadsheetNmarker1Color "marker1Color"
#define spreadsheetCMarker1Color "Marker1Color"
#define spreadsheetNmarker2Color "marker2Color"
#define spreadsheetCMarker2Color "Marker2Color"
#define spreadsheetNmarker3Color "marker3Color"
#define spreadsheetCMarker3Color "Marker3Color"
#define spreadsheetNcontrolFGColor "controlFGColor"
#define spreadsheetCControlFGColor "ControlFGColor"
#define spreadsheetNcontrolTopShadowColor "controlTopShadowColor"
#define spreadsheetCControlTopShadowColor "ControlTopShadowColor"
#define spreadsheetNcontrolBottomShadowColor "controlBottomShadowColor"
#define spreadsheetCControlBottomShadowColor "ControlBottomShadowColor"
#define spreadsheetNselectColor "selectColor"
#define spreadsheetCSelectColor "SelectColor"
#define spreadsheetNentryHighlightColor "entryHighlightColor"
#define spreadsheetCEntryHighlightColor "EntryHighlightColor"
#define spreadsheetNcursorForeground "cursorForeground"
#define spreadsheetCCursorForeground "CursorForeground"
#define spreadsheetNblinkRate "blinkRate"
#define spreadsheetCBlinkRate "BlinkRate"
#define spreadsheetNcomboBoxMaxVis "comboBoxMaxVis"
#define spreadsheetCComboBoxMaxVis "ComboBoxMaxVis"
#define spreadsheetNvScrollBar "vScrollBar"
#define spreadsheetCVScrollBar "VScrollBar"
#define spreadsheetNhScrollBar "hScrollBar"
#define spreadsheetCHScrollBar "HScrollBar"
#define spreadsheetNtextEntryWidget "textEntryWidget"
#define spreadsheetCTextEntryWidget "TextEntryWidget"
#define spreadsheetNfocusCallback "focusCallback"
#define spreadsheetCFocusCallback "FocusCallback"
#define spreadsheetNlosingFocusCallback "losingFocusCallback"
#define spreadsheetCLosingFocusCallback "LosingFocusCallback"

class SpreadsheetInterface;
class enterUndoOp;

extern WidgetClass spreadsheetWidgetClass;

typedef struct _SpreadsheetClassRec *SpreadsheetWidgetClass;
typedef struct _SpreadsheetRec *SpreadsheetWidget;

/** SHPasteHandler
 * paste event information that the concrete spreadsheets can redefine
 * as necessary. For convenience and consistency, several standard paste
 * behaviors are available for use.
 * Unless the spreadsheet defines a SHPasteHandler, the default paste handler
 * is the widget's pasteFromClipboard function
 * The base SHPasteHandler does not support adding rows or columns
 */
class SHPasteHandler {

    protected:
     SpreadsheetInterface *m_sheet; // provides access to the spreadsheet
                                   // also so we can use the widget in X calls

    // helper function to iterate through the cells char* array
    // and release the allocated memory
    virtual void  releaseCells(char ** cells, int num_cells);

    virtual void  destroy() { m_sheet = NULL; } // called by destructor

    public:
        // simple constructor b/c it contains little data
        SHPasteHandler(SpreadsheetInterface *ss) {m_sheet = ss;}
        virtual ~SHPasteHandler() {destroy();}

        // reads the contents of the clipboard and calls GetClipboardStats
        // to calculate dimensions. Returns True if string retrieved from
        // clipboard otherwise False.
        virtual Boolean ClipboardStats(int*rows, int*cols);

        // reads the contents of the clipboard and calls GetClipboardStats
        // to calculate dimensions.  Returns array of char*s if string
        // retrieved from clipboard and decomposed into the array. Otherwise,
        // it returns NULL. Caller should use releaseCells on the returned
        // allocated memory when done.
        virtual char ** DecomposeClipboard(int*rows, int*cols);

        // adjusts the tos to be the full size of the nrows and
        // ncols starting at the fromRow and fromCol. If the sheet allows
        // auto add, then this will automatically work
        virtual void EntryPasteBoundaries(int nrows, int ncols, int& fromRow,
                                        int& fromCol, int& toRow, int& toCol);

        // calculate how many rows and columns are in the contained string
        virtual void GetClipboardStats(const char *string, int stringLength,
                                        int*rows, int*cols);

        // adjusts the froms and tos based upon what is selected or the entry
        // cell. If nothing selected and no entry cell, returns False.
        // Calls SelectedPasteBoundaries and EntryPasteBoundaries to do the
        // appropriate adjustments
        virtual Boolean GetPasteBoundaries(int nrows, int ncols, int& fromRow,
                                        int& fromCol, int& toRow, int& toCol);

        // supposed to adjust the froms and tos, but the default does nothing
        // this is the main place to update if you want to auto add rows or cols
        virtual void SelectedPasteBoundaries(int nrows, int ncols, int& fromRow,
                                        int& fromCol, int& toRow, int& toCol);

        // provides improved access to several decision points in the
        // paste from clipboard behavior.
        virtual void PasteFromClipboard();

        friend class SpreadsheetInterface;
};

/** SHPasteExpandedHandler
 * supports adding rows or columns
 */
class SHPasteExpandedHandler : public SHPasteHandler  {

    protected:

    public:
        // contains no data of its own.
        SHPasteExpandedHandler(SpreadsheetInterface *ss) : SHPasteHandler(ss) {};
        ~SHPasteExpandedHandler() {destroy();}

        // supposed to adjust the froms and tos, but the default does nothing
        // this is the main place to update if you want to auto add rows or cols
        virtual void SelectedPasteBoundaries(int nrows, int ncols, int& fromRow,
                                        int& fromCol, int& toRow, int& toCol);

        friend class SpreadsheetInterface;
};

// Undo event information to pass from SetCellText to StoreCellText allowing
// control over what and how undo operations are performed
class SHUndoEvent {
protected:
    int            m_GroupId;   // undo Group Id to use
    shStoreOpType  m_OpType;    // what type of operation is this?
    char *         m_Label;     // label to use
    Boolean        m_Done;      // set to False, processing of this op is not
                                // finished. set to True, processing is complete
                                // processing is done
public:
    SHUndoEvent( int groupId, shStoreOpType  opType, const char *label=NULL );
    ~SHUndoEvent();
    int GetGroupId() { return m_GroupId;}
    void SetGroupId( int id ) { m_GroupId = id; }

    shStoreOpType  GetOpType() { return m_OpType; }
    void SetOpType(shStoreOpType op) { m_OpType = op; }

    const char * GetLabel() { return (const char*)m_Label; }
    Boolean IsDone() { return m_Done; }
    void SetDone( Boolean bSet ) { m_Done = bSet; }

    friend class _SpreadsheetRec;
    friend class SpreadsheetInterface;
};

// stock undo class tags 8-16-04 VG
#define UNDO_TAG_DEFAULT 0
#define UNDO_TAG_ENTER   1
#define UNDO_TAG_BUFFER  2
#define UNDO_TAG_ROWMOV  3
#define UNDO_TAG_COLMOV  4
#define UNDO_TAG_ROWINS  5
#define UNDO_TAG_COLINS  6
#define UNDO_TAG_ROWDEL  7
#define UNDO_TAG_COLDEL  8

#ifndef NO_UNDO
// Undo type for undoing spreadsheet entry (including multi-cell cut
// and paste)
class enterUndoOp : public UndoOperation {
    _SpreadsheetRec *widget;
    int row;
    int col;
    unsigned short checksum;
    char *deletedText;

    virtual undoApplyResult Apply(UndoList*);

public:
    enterUndoOp(_SpreadsheetRec *w, int opRow, int opCol, const char *newText,
        const char *oldText, int undoGroupID=0,
        const char *undoLabel=LABEL_WITH_CONTENT);
    virtual ~enterUndoOp();
    virtual void DebugDump(); // 8-17-04 VG
    virtual void CustomCtor ();   // called at the end of the constructor 8-18-04 VG
    virtual int CustomPreApply(); // called at the beginning of Apply
    virtual void CustomPostApply(); // called at the end of Apply
};

// Undo type for undoing and redoing buffer modification, only
class bufferUndoOp : public UndoOperation {
    _SpreadsheetRec *widget;
    int row;
    int col;
    char *deletedText;

    virtual undoApplyResult Apply(UndoList *undoList);

public:
    bufferUndoOp(_SpreadsheetRec *w, int opRow, int opCol, const char *oldText,
        int group);
    virtual ~bufferUndoOp();
    virtual void DebugDump(); // 8-18-04 VG
    virtual void CustomCtor ();   // called at the end of the constructor 8-18-04 VG
    virtual int CustomPreApply(); // called at the beginning of Apply
    virtual void CustomPostApply(); // called at the end of Apply
};

// Undo types for undoing row and column insert/delete.
class rowInsertUndoOp : public UndoOperation {
    _SpreadsheetRec *widget;
    int fromRow;
    int thruRow;

    virtual undoApplyResult Apply(UndoList *undoList);

public:
    rowInsertUndoOp(_SpreadsheetRec *w, int from, int thru, int group,
        const char *undoLabel=NULL);
    virtual void DebugDump(); // 8-18-04 VG
    virtual void CustomCtor ();   // called at the end of the constructor 8-18-04 VG
    virtual int CustomPreApply(); // called at the beginning of Apply
    virtual void CustomPostApply(); // called at the end of Apply
};

class colInsertUndoOp : public UndoOperation {
    _SpreadsheetRec *widget;
    int fromCol;
    int thruCol;

    virtual undoApplyResult Apply(UndoList *undoList);

public:
    colInsertUndoOp(_SpreadsheetRec *w, int from, int thru, int group,
        const char *undoLabel=NULL);
    virtual void DebugDump(); // 8-18-04 VG
    virtual void CustomCtor ();   // called at the end of the constructor 8-18-04 VG
    virtual int CustomPreApply(); // called at the beginning of Apply
    virtual void CustomPostApply(); // called at the end of Apply
};

class rowDeleteUndoOp : public UndoOperation {
    _SpreadsheetRec *widget;
    int atRow;
    int nRows;
    char *deletedData;

    virtual undoApplyResult Apply(UndoList *undoList);

public:
    rowDeleteUndoOp(_SpreadsheetRec *w, int at, int n, char *data, int group,
        const char *undoLabel=NULL);
    ~rowDeleteUndoOp() {if (deletedData != NULL) delete [] deletedData;}
    virtual void DebugDump(); // 8-18-04 VG
    virtual void CustomCtor ();   // called at the end of the constructor 8-18-04 VG
    virtual int CustomPreApply(); // called at the beginning of Apply
    virtual void CustomPostApply(); // called at the end of Apply
};

class colDeleteUndoOp : public UndoOperation {
    _SpreadsheetRec *widget;
    int atCol;
    int nCols;
    char *deletedData;
    virtual undoApplyResult Apply(UndoList *undoList);
public:
    colDeleteUndoOp(_SpreadsheetRec *w, int at, int n, char *data, int group,
        const char *undoLabel=NULL);
    ~colDeleteUndoOp() {if (deletedData != NULL) delete [] deletedData;}
    virtual void DebugDump(); // 8-18-04 VG
    virtual void CustomCtor ();   // called at the end of the constructor 8-18-04 VG
    virtual int CustomPreApply(); // called at the beginning of Apply
    virtual void CustomPostApply(); // called at the end of Apply
};

// Undo types for undoing row and column move drag
class rowMoveUndoOp : public UndoOperation {
    _SpreadsheetRec *widget;
    int fromRow;
    int thruRow;
    int targetRow;
    unsigned short checksum;

    virtual undoApplyResult Apply(UndoList *undoList);

public:
    rowMoveUndoOp(_SpreadsheetRec *w, int from, int thru, int target,
        unsigned short cksum, int group, const char *undoLabel);
    virtual void DebugDump(); // 8-18-04 VG
    virtual void CustomCtor ();   // called at the end of the constructor 8-18-04 VG
    virtual int CustomPreApply(); // called at the beginning of Apply
    virtual void CustomPostApply(); // called at the end of Apply
};

class colMoveUndoOp : public UndoOperation {
    _SpreadsheetRec *widget;
    int fromCol;
    int thruCol;
    int targetCol;
    unsigned short checksum;

    virtual undoApplyResult Apply(UndoList *undoList);

public:
    colMoveUndoOp(_SpreadsheetRec *w, int from, int thru, int target,
        unsigned short cksum, int group, const char *undoLabel);
    virtual void DebugDump(); // 8-18-04 VG
    virtual void CustomCtor ();   // called at the end of the constructor 8-18-04 VG
    virtual int CustomPreApply(); // called at the beginning of Apply
    virtual void CustomPostApply(); // called at the end of Apply
};

#endif

// Entry for list of overlapping cells
struct SHOverlapCell {
    int row, col;
    int toRow, toCol;
    int handle; // added 3-7-03 VG
};

// expandable array of overlaps  3-7-03 VG
class overlap_array : public pointer_base
{
protected :
  int handle_gen;
  void dealloc_node ( int at_index );
public :
  overlap_array ();
  virtual ~overlap_array();
  virtual void Zap();
  virtual SHOverlapCell* overlap( int ); // by index
  virtual SHOverlapCell* get_overlap( int ); // by handle
  virtual SHOverlapCell* get_overlap( int, int, int, int ); // by location
  virtual int get_overlap_handle( int, int, int, int ); // by location
  virtual void DebugDump() const;  // 3-24-03 VG
};

// Cell-style information
class SHStyleData {
    void copyFrom(const SHStyleData *from, Boolean copyStrings=True);
    void freeStrings();
public:
    int baseStyle;
    unsigned int fieldChangeFlags, flagsToSet, flagsToClear;
    unsigned int flags;
    shDisplayMode displayMode;
    shJustifyType textJustify;
    shAlignType textVertAlign;
    XFontStruct *font;
    Pixel background;
    Pixel foreground;
    Pixel controlColor;
    Pixel borderMarkColor;
    Pixel marker1Color;
    Pixel marker2Color;
    Pixel marker3Color;
    Pixel topShadowColor;
    Pixel bottomShadowColor;
    char *psFont;
    char *psForeground;
    char *psBackground;
    char **choiceList;
    int nChoices;
    int stringLimit;
    int textLeft, textTop, textRight, textBottom;
    int marker1_corners;  // 3-12-03 VG
    shMarker2Display marker2_display;  // 3-12-03 VG
    int marker3_display;

    // Convenience functions for setting up style data
    SHStyleData(int base=SH_STY_PLAIN, int set=0, int clear=0);
    SHStyleData(const SHStyleData *);
    ~SHStyleData();
    void operator=(const SHStyleData &from) { copyFrom(&from); }
    void changeBaseStyle(int style);
    void setFlags(unsigned int newFlags);
    void unsetFlags(unsigned int removeFlags);
    void changeFont(XFontStruct *newFont);
    void changeTextJustify(shJustifyType newJustify);
    void changeTextVertAlign(shAlignType newAlign);
    void changeDisplayMode(shDisplayMode newMode);
    void changeBackground(Pixel newColor);
    void changeForeground(Pixel newColor);
    void changeControlColor(Pixel newColor);
    void changeBorderMarkColor(Pixel newColor);
    void changeMarker1Color(Pixel newColor);
    void changeMarker2Color(Pixel newColor);
    void changeTopShadowColor(Pixel newColor);
    void changeBottomShadowColor(Pixel newColor);
    void changeChoiceList(const char **choices, int nChoices, Boolean copy=True);
    void changeTextLocation(int left, int top, int right, int bottom);
    void changeMarker1Corners (int);
    void changeMarker2Display ( shMarker2Display );
    friend class _SpreadsheetRec;
};

// Bounding box and associated style for mapping cell styles statically to
// spreadsheet cells, via SetStyleRegions.
struct SHStyleRegion {
    int topRow, leftCol, bottomRow, rightCol;
    int style;
};

// Interface class for controlling spreadsheet widget
class SpreadsheetInterface {
    SpreadsheetWidget widget;
    int nRows, nCols;
    int rowHeadingType, colHeadingType;
    int rowHeadingStart, colHeadingStart;
    char **rowHeadings, **colHeadings;
    int *colMinWidths;
    int *reqRowHeights;
    int startScrollRow, startScrollCol;
    int maxVisRow, maxVisCol, minVisRow, minVisCol;
    int showNextRowMax, showNextColMax, showNextRowMin, showNextColMin;
    int predictedRowSize, predictedColSize;
    int nStyles;
    SHStyleData *styleData;
    int nStyleRegions;
    SHStyleRegion *styleRegions;
//     int nOverlaps;
//     SHOverlapCell *overlaps;
    overlap_array *overlaps; // 3-7-03 VG
    Boolean allowRowResize, allowColResize;
    int dragMoveMinRow;
    int dragMoveMinCol;
    Boolean *rowSeparators;
    Boolean *colSeparators;
    char *psPrologString;


    int *preserveColWidths(Boolean overrideUser=False, int fromCol=0,
        int toCol=INT_MAX);
    int updateDefaultColWidths(int *origColWidths, Boolean suppressRedraw);
    int *preserveRowHeights(Boolean overrideUser=False, int fromRow=0,
        int toRow=INT_MAX);
    void updateDefaultRowHeights(int *origRowHeights, Boolean suppressRedraw);
    Boolean checkOverlap(int row, int col, int *toRow, int *toCol,
        int *obscuringRow=NULL, int *obscuringCol=NULL);
    int styleFromRegions(int row, int col);
    int scrollRow() {return startScrollRow >= nRows ? nRows : startScrollRow;}
    int scrollCol() {return startScrollCol >= nCols ? nCols : startScrollCol;}
protected:
  // let derived classes have access to these values so they can build
  // custom search routines
    int seek_row, seek_col, seek_pos; //search API current locus
    int seek_top;    //search API limit range top
    int seek_bottom; //search API limit range bottom
    int seek_left;   //search API limit range left side
    int seek_right;  //search API limit range right side

    SHPasteHandler * pasteHandler; // custom paste handler

    int lastMouseRow; // row where the mouse was last clicked for a BG
                      // Menu operation 116943 2007/10/31 MEM
    int lastMouseCol; // col where the mouse was last clicked for a BG
                      // Menu operation 116943 2007/10/31 MEM
#ifdef NO_UNDO
    void *filler;
    Boolean fillerBool1; // 127341 2010/09/02 MEM this was also fixed in unison couldn't fm it b/c
                         // too many other changes in the unison version.
    Boolean fillerBool2; // 127341 2010/09/02 MEM this was also fixed in unison couldn't fm it b/c
                         // too many other changes in the unison version.
#else

  // ----------- WARNING!!! -------------------
  // add fillers for any members you add here. We do have tools that
  //  define NO_UNDO and you'll crash if the sizes don't match

  UndoList *undoList; // moved here so derived class access 3-19-03 VG
  Boolean undoRowDragOk; // use the default undo creation for row drags? 02-28-2006 MEM
  Boolean undoColDragOk;// use the default undo creation for row drags? 02-28-2006 MEM
#endif

public:
    SpreadsheetInterface();
    virtual ~SpreadsheetInterface();
    virtual char *FetchCellText(int row, int col, Boolean useValue,
        Boolean isCellOp);
    virtual Boolean StoreCellText(int row, int col, const char *text,
        Boolean isCellOp, SHUndoEvent* undo=NULL);
    virtual void FetchCellStyle(int row, int col, SHStyleData *style);
    virtual Boolean FetchCellOverlap(int row, int col, int &toRow, int &toCol,
            int &obscuringRow, int &obscuringCol);
    virtual void GenerateChoices(int row, int col, SHStyleData *style);
    virtual void DrawCell(int row, int col);
    virtual void DrawListText(int row, int col); // draw the text in a graphics cell
    virtual char *PrintCell(int row, int col, int width, int height);
    virtual Boolean MouseEvent(int row, int col, XEvent *event);
    virtual Boolean KeyEvent(int row, int col, const char *keyChars,
        XEvent *event);
    virtual void PostBGMenu(int row, int col, XEvent *event);
    virtual void ProcessInsertRows(int nRows, int atRow);
    virtual void ProcessInsertCols(int nCols, int atCol);
    virtual void ProcessDeleteRows(int nDeleted, int fromRow);
    virtual void ProcessDeleteCols(int nDeleted, int fromCol);
    virtual shDragResult ProcessRowDrag(int fromRow, int toRow, int targetRow);
    virtual shDragResult ProcessColDrag(int fromCol, int toCol, int targetCol);
    virtual void CompleteEntry(int row, int col);
    virtual void SelectionChange();
    virtual void EntryCellChange(int row, int col);
    virtual void CtrlMouseLEvent(int row, int col, XEvent *event);

    // SPR 112323 02-21-2007 MEM ask the derived sheet if this is ok
    virtual Boolean CanEntryCellChange(int row, int col);
    // 148063 2014-0129 MEM added so that we can click in a cell when there
    // is text. We needed this for the site control
    virtual Boolean CanClickInText(int row,  int col) { return False;}

    void SetDimensions(int rows, int cols, Boolean suppressRedraw=False);
    void SetRowHeadings(const char **RowHeadings, Boolean suppressRedraw=False);
    void SetRowHeading(shHeadings type, int startAtRow=0,
        Boolean suppressRedraw=False);
    void SetColHeadings(const char **ColHeadings, Boolean suppressRedraw=False);
    void SetColHeading(shHeadings type, int startAtCol=0,
        Boolean suppressRedraw=False);
    void SetColMinWidth(int minWidth, Boolean inPixels=False, int fromCol=0,
        int toCol=INT_MAX, Boolean suppressRedraw=False,
        Boolean overrideUser=False);
    void SetColMinWidths(const int *minWidths, Boolean inPixels=False,
        int fromCol=0, int toCol=INT_MAX, Boolean suppressRedraw=False,
        Boolean overrideUser=False);
    void SetRowHeight(int height, Boolean inPixels=False, int fromRow=0,
        int toRow=INT_MAX, Boolean suppressRedraw=False,
        Boolean overrideUser=False);
    void SetRowHeights(int *heights, Boolean inPixels=False, int fromRow=0,
        int toRow=INT_MAX, Boolean suppressRedraw=False,
        Boolean overrideUser=False);
    void SetScrollRow(int row);
    void SetScrollCol(int col);
    void SetStyles(SHStyleData *StyleData, int NStyles,
        Boolean suppressRedraw=False);
    void SetColSeparators(const int *colList, int nColsInList,
        Boolean suppressRedraw=False);
    void DisableResizeDragging(Boolean rows=True, Boolean cols=True)
        {allowRowResize = !rows; allowColResize = !cols;}
    void EnableRowDragging(int fromRow=0);

#ifndef NO_UNDO
    void SetUndoList(UndoList *list) {undoList = list;}
  UndoList *GetUndoList() { return undoList;} // 3-19-03 VG
#endif
    void RedrawCells(int fromRow, int fromCol, int toRow, int toCol);
    void RedrawCell(int row, int col);
    void RedrawAll();
    void InsertRows(int nInsertedRows, int atRow, Boolean modifyData=True,
        int undoType=0, const char *undoLabel="Insert Row(s)",
        Boolean suppressRedraw=False);
    void DeleteRows(int nDeletedRows, int fromRow, Boolean modifyData=True,
        int undoType=0, const char *undoLabel="Delete Row(s)",
        Boolean suppressRedraw=False);
    void InsertCols(int nInsertedRows, int atCol, Boolean modifyData=True,
        int undoType=0, const char *undoLabel="Insert Column(s)",
        Boolean suppressRedraw=False);
    void DeleteCols(int nDeletedRows, int fromCol, Boolean modifyData=True,
        int undoType=0, const char *undoLabel="Delete Column(s)",
        Boolean suppressRedraw=False);
    void CopyToClipboard();
    void CutToClipboard();
    void PasteFromClipboard();
    // add custom paste handler to the spreadsheet. spreadsheet doesn't
    // own the handler, so you'll have to free it's memory yourself
    void SetPasteHandler(SHPasteHandler * ph) {pasteHandler = ph;}
    SHPasteHandler * GetPasteHandler() { return pasteHandler;}

    // functions used by the custom paste handler
    virtual Boolean CanAutoAddRow(int row, int col); // automatically add row?
    virtual Boolean CanAutoAddCol(int row, int col); // automatically add column?
    virtual Boolean CanPasteCell(int row, int col); // ok to call SetCellText?

    virtual Boolean CanPasteClipboard(); // can do checking of paste buffer for wanted consistancy.
    virtual Boolean PasteRowsFromClipboard( int *order_array = NULL ); // custom app row paste
    virtual Boolean OverlayRowsFromClipboard( int *order_array = NULL ); // custom app row overlay
    Boolean ClipboardStats ( int *rows, int *cols );  // returns some paste buffer range
    char ** DecomposeClipboard(int *rows, int *cols); // returns 2d array of strings

    virtual Boolean DoCustomCut() { return False; } // for apps that need special
                                                    // cuts override this and return True 3-29-06MEM

    // 148063 2014-0129 MEM So that we know that the corner has been selected.
    // we needed this for site control
    virtual void SelectCorner(int row, int col){}// default does nothing

    void EnableCutPaste(int value); // for app spreadsheets that do not
    // require these services. The default state is enabled. 4-18-03 VG
    void EnableMultiRowPaste(int value); // for app spreadsheets that do
    // require this service. The default state is disabled. 2-17-04 MEM
    void EnableListMode(Boolean value); // True then draw as a list 2009-05-05 MEM

#ifndef NO_UNDO

    void EnableRowDragUndo(Boolean value) {undoRowDragOk = value;} // to bypass the default undo so that
    // drags can create their own custom undo. The default state is enabled 02-28-2006 MEM

    void EnableColDragUndo(Boolean value) {undoColDragOk = value;} // to bypass the default undo so that
    // drags can create their own custom undo. The default state is enabled 02-28-2006 MEM
#endif
    void ZoomIn();
    void ZoomOut();
    Boolean IsZoomedOut();
    void ShowRows(int fromRow, int toRow, Boolean suppressRedraw=False);
    void ShowCols(int fromCol, int toCol, Boolean suppressRedraw=False);
    void ShowAllHidden(Boolean suppressRedraw=False);
    void HideCols(int fromCol, int toCol, Boolean suppressRedraw=False);
    Boolean IsRowHidden(int row);
    Boolean IsColHidden(int col);
    shStoreOpType StoreOpType();
    void ScrollHorizontally(int scrollTo, Boolean inPixels=False);
    void ScrollVertically(int scrollTo, Boolean inPixels=False);
    void CompleteCurrentEntry();
    Widget GetWidget() {return (Widget)widget;}
    int NRows() {return nRows-1;}
    int NCols() {return nCols-1;}
    GC GetGC(int row, int col, Boolean unclipped=False);
    Boolean GetCellLocation(int row, int col, int &left, int &top, int &right,
        int &bottom);
    void GetRowHeights(int *rowHeights, int fromRow=0, int toRow=INT_MAX);
    void GetColWidths(int *colWidths, int fromCol=0, int toCol=INT_MAX);
    Boolean XYToCell(int x, int y, int &row, int &col);
    Boolean GetCellClipping(int row, int col, int &leftClip, int &topClip,
        int &rightClip, int &bottomClip);
    void GetCellStyleData(int row, int col, SHStyleData *styleData);
    Boolean SetCellText(int row, int col, const char *text, int undoType=0,
        const char *undoLabel=LABEL_WITH_CONTENT,
        Boolean suppressRedraw=False);
    char *GetCellText(int row, int col);
    int HasSelection();
    Boolean SelectedCells(int &fromRow, int &fromCol, int &toRow, int &toCol);
    void SelectCells(int fromRow, int fromCol, int toRow, int toCol);
    void SelectRows(int fromRow, int toRow);
    void SelectCols(int fromCol, int toCol);
    void Unselect();
    Boolean EntryCell(int &row, int &col);
    Boolean ChangeEntryCell(int row, int col);
    char *GetEntryCellText(int fromChar=-1, int toChar=-1);
    void UpdateEntryTextWidget();
    // allows the spreadsheet to inform other interested parties that a scrolling
    // event has occurred. By default, the sheet does nothing. These calls are
    // placed after the updateVScrollBarParams and updateHScrollBarParams as
    // appropriate. 117259 2007-11-09 MEM
    virtual void VScrolledEvent();
    virtual void HScrolledEvent();

    // allows the spreadsheet to inform other interested parties that a resize
    // event has occurred. By default, the sheet does nothing. This call is made
    // at the end of resize. 124564 2009-05-13 MEM
    virtual void ResizeEvent(bool suppressRedraw = false);

    // feature request #15 search support 11-13-02 VG
    virtual void ResetSeekPosition ();
    virtual void GetSeekPosition (int *irow, int *icol, int *ipos );
    virtual int NextSeekPosition (int *irow, int *icol, int *ipos, int dir );
    virtual int FindString ( char *string, int csen, int dir, Boolean useValue );
    virtual int ReplaceCellSubstring ( int row, int col, int position, char *from_str, char* to_str );

    // overlap API additions 3-7-03 VG
    int NumOverlaps(); // how many are programmed
    SHOverlapCell* Overlap( int ); // retrieve by array index

    virtual void SheetBusy ( int );  // added 2-20-03 VG
    virtual int IsSheetBusy ();  // added 2-20-03 VG

    // caches the last BG menu mouse click local. set to SH_NOT_IN_CELL to indicate not set
    virtual void SetBGMouseCoords(int row, int col);
    // return the cached last BG menu mouse click local. May be SH_NOT_IN_CELL if not set
    virtual void GetBGMouseCoords(int& row, int& col);

#ifndef NO_UNDO
    // -------------------------------- WARNING!!! -----------------------
    //  add virtual functions about this We do have tools that
    //  define NO_UNDO and you'll crash if the sizes don't match

    // automagically seek, focus the spreadsheet in the app, and is used
    // by the custom and embedded undo classes. return 0 for success.  8-17-04 VG
    virtual void CustomUndoCtor ( UndoOperation * ); // called at the end of the undo constructor 8-18-04 VG
    virtual int CustomUndoPreApply(UndoOperation *); // called at the beginning of undo Apply
    virtual void CustomUndoPostApply(UndoOperation *); // called at the end of successful undo Apply
    // values for encoding spreadsheetInferface identity into embedded undo  8-17-04 VG
    virtual int GetContext1();
    virtual int GetContext2();
    virtual char GetContext3();
    virtual char GetContext4();
#endif


    friend class _SpreadsheetRec;
    friend class bufferUndoOp;
    friend class rowMoveUndoOp;
    friend class colMoveUndoOp;

    friend class SHPasteHandler;
};

char *SHStrDup(const char *string);

#endif
