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
// Pattern Display Widget resources and callable routines (see patDisp.cxx,
// and patDispActions.cxx for routine descriptions)
//
#ifndef  PatDisp_H
#define  PatDisp_H

#include <X11/Intrinsic.h>

/** @def N_PAT_HORIZ_FIELDS The horizontal divisions of the pattern display */
const int N_PAT_HORIZ_FIELDS = 8;

/** @enum hFieldIndex, horizontal fields enumeration */
enum hFieldIndex {  
  HF_INDEX,     ///< Index field
  HF_LABEL,     ///< Label field
  HF_VECTOR,    ///< Vector field 
  HF_WFREF,     ///< Wfref field
  HF_MICRO,     ///< Microinstruction field
  HF_DSP,       ///< DSP field
  HF_SYNC,      ///< Sync field
  HF_COMMENT,   ///< Commentfield
  HF_ALL,       ///< All fields
  HF_NONE       ///< no fields
};

// Resource strings
#define patDispNdata "data"
#define patDispCData "Data"
#define patDispNpatternFont "patternFont"
#define patDispCPatternFont "PatternFont"
#define patDispNboldPatternFont "boldPatternFont"
#define patDispCBoldPatternFont "BoldPatternFont"
#define patDispNheaderTitleFont "headerTitleFont"
#define patDispCHeaderTitleFont "HeaderTitleFont"
#define patDispNheaderSignalFont "headerSignalFont"
#define patDispCHeaderSignalFont "HeaderSignalFont"
#define patDispNheaderSignalBoldFont "headerSignalBoldFont"
#define patDispCHeaderSignalBoldFont "HeaderSignalBoldFont"
#define patDispNrows "rows"
#define patDispCRows "Rows"
#define patDispNmarginWidth "marginWidth"
#define patDispCMarginWidth "MarginWidth"
#define patDispNmarginHeight "marginHeight"
#define patDispCMarginHeight "MarginHeight"
#define patDispNscanWrapMargin "scanWrapMargin"
#define patDispCScanWrapMargin "ScanWrapMargin"
#define patDispNpatternForeground "patternForeground"
#define patDispCPatternForeground "PatternForeground"
#define patDispNpatternBackground "patternBackground"
#define patDispCPatternBackground "PatternBackground"
#define patDispNheaderBackground "headerBackground"
#define patDispCHeaderBackground "HeaderBackground"
#define patDispNselectBackground "selectBackground"
#define patDispCSelectBackground "SelectBackground"
#define patDispNcursorForeground "cursorForeground"
#define patDispCCursorForeground "CursorForeground"
#define patDispNfailColor "failColor"
#define patDispCFailColor "FailColor"
#define patDispNprohibColor "prohibColor"
#define patDispCProhibColor "ProhibColor"
#define patDispNcellColor1 "cellColor1"
#define patDispCCellColor1 "CellColor1"
#define patDispNcellColor2 "cellColor2"
#define patDispCCellColor2 "CellColor2"
#define patDispNcellColor3 "cellColor3"
#define patDispCCellColor3 "CellColor3"
#define patDispNcellColor4 "cellColor4"
#define patDispCCellColor4 "CellColor4"
#define patDispNcellColor5 "cellColor5"
#define patDispCCellColor5 "CellColor5"
#define patDispNcellColor6 "cellColor6"
#define patDispCCellColor6 "CellColor6"
#define patDispNcellColor7 "cellColor7"
#define patDispCCellColor7 "CellColor7"
#define patDispNcellColor8 "cellColor8"
#define patDispCCellColor8 "CellColor8"
#define patDispNcellColor9 "cellColor9"
#define patDispCCellColor9 "CellColor9"
#define patDispNcellColor10 "cellColor10"
#define patDispCCellColor10 "CellColor10"
#define patDispNvScrollBar "vScrollBar"
#define patDispCVScrollBar "VScrollBar"
#define patDispNblinkRate "blinkRate"
#define patDispCBlinkRate "BlinkRate"
#define patDispNfocusCallback "focusCallback"
#define patDispCFocusCallback "FocusCallback"
#define patDispNlosingFocusCallback "losingFocusCallback"
#define patDispCLosingFocusCallback "LosingFocusCallback"
#define patDispNindexColumns "indexColumns"
#define patDispCIndexColumns "IndexColumns"
#define patDispNlabelColumns "labelColumns"
#define patDispCLabelColumns "LabelColumns"
#define patDispNvectorColumns "vectorColumns"
#define patDispCVectorColumns "VectorColumns"
#define patDispNwfRefColumns "wfRefColumns"
#define patDispCWfRefColumns "WfRefColumns"
#define patDispNmicroInstColumns "microInstColumns"
#define patDispCMicroInstColumns "MicroInstColumns"
#define patDispNeventColumns "eventColumns"
#define patDispCEventColumns "EventColumns"
#define patDispNdspControlColumns "dspControlColumns"
#define patDispCPinReferenceColumns "PinReferenceColumns"
#define patDispNcommentColumns "commentColumns"
#define patDispCCommentColumns "CommentColumns"
#define patDispNindexScrollBar "indexScrollBar"
#define patDispCIndexScrollBar "IndexScrollBar"
#define patDispNlabelScrollBar "labelScrollBar"
#define patDispCLabelScrollBar "LabelScrollBar"
#define patDispNvectorScrollBar "vectorScrollBar"
#define patDispCVectorScrollBar "VectorScrollBar"
#define patDispNwfRefScrollBar "wfRefScrollBar"
#define patDispCWfRefScrollBar "WfRefScrollBar"
#define patDispNmicroInstScrollBar "microInstScrollBar"
#define patDispCMicroInstScrollBar "MicroInstScrollBar"
#define patDispNdspControlScrollBar "dspControlScrollBar"
#define patDispCPinReferenceScrollBar "PinReferenceScrollBar"
#define patDispNeventScrollBar "eventScrollBar"
#define patDispCEventScrollBar "EventScrollBar"
#define patDispNcommentScrollBar "commentScrollBar"
#define patDispCCommentScrollBar "CommentScrollBar"
#define patDispNheaderBGMenuPane "headerBGMenuPane"
#define patDispCHeaderBGMenuPane "HeaderBGMenuPane"
#define patDispNvectorBGMenuPane "vectorBGMenuPane"
#define patDispCVectorBGMenuPane "VectorBGMenuPane"
#define patDispNoverstrike "overstrike"
#define patDispCOverstrike "Overstrike"
#define patDispNvecOverstrike "vecOverstrike"
#define patDispCVecOverstrike "VecOverstrike"
#define patDispNconstrainToHdr "constrainToHdr"
#define patDispCConstrainToHdr "ConstrainToHdr"
#define patDispNinlineHeaders "inlineHeaders"
#define patDispCInlineHeaders "InlineHeaders"
#define patDispNmoveVertical "moveVertical"
#define patDispCMoveVertical "MoveVertical"
 
extern WidgetClass patDispWidgetClass;

typedef struct _PatDispClassRec *PatDispWidgetClass; ///< the pattern widget class
typedef struct _PatDispRec *PatDispWidget;  ///< the pattern widget

// Callable routines
void PatDispScrollTo(Widget w, int newTopVector, int newVectorLine);
void PatDispGetScrollPos(Widget w, int *topVector, int *topVectorLine);
void PatDispScrollHorizTo(Widget w, int hField, int scrollPos);
int PatDispLastMenuPostVector(Widget w);
void PatDispSetCursorPos(Widget w, int vector, int field, int pos, int scrollTo=True);
void PatDispGetCursorPos(Widget w, int *vector, int *field, int *pos);
void PatDispCutClipboard(Widget w);
void PatDispCopyClipboard(Widget w);
void PatDispPasteClipboard(Widget w);
void PatDispDeleteSelected(Widget w);
void PatDispInsertVector(Widget w, int before, int vector=-1);
void PatDispInsertComment(Widget w, int before, int vector=-1);
void PatDispRefreshDataDisplay(PatDispWidget w, int fix_sb = 0 );
// Add a helper function to dip into the font struct or XTextExtent as necessary.
void GetTextExtents( XFontStruct *fs, int *ascent, int *decent, 
                     int *min_width, int *max_width, int *height );

#endif

 
