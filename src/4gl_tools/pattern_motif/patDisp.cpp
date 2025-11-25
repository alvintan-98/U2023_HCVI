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
// The pattern display widget is split across patDisp.cxx, patDispActions.cxx,
// and patDispDraw.cxx.  This file contains the central (initialization,
// widget methods, responding to events, resource settings, etc.) parts of
// the widget, leaving drawing and mouse/keyboard actions to the other two
// parts.
//

#include <stdio.h>
#include <math.h>
#include <primitives.h> //enables TR_DEBUG usage
#include "pt.hxx"
#include "patDispP.hxx"
#include "patData.hxx"
#include "patDispDraw.hxx"
#include "patDispActions.hxx"
#include "util.hxx"
#include "include/tr_typedefs.h"

#ifndef _PATTOOL_HXX_
#include "patTool.hxx"
#endif
extern PatToolApp *ThePatApp; //UDIG


extern Display * DisplayP;
void UpdateStatus (const char* string ); 

/** @def BOUNDARY_PICK_DIST Number of pixels from a boundary line 
    that the user may pick to begin a boundary drag */
const int BOUNDARY_PICK_DIST = 2;

/** @def MIN_FIELD_WIDTH Minimum width for a horizontal field */
const int MIN_FIELD_WIDTH = 5;

/** @def DENSITY_SAMPLE_SIZE Number of vectors to sample to predict
    avg. number of vectors per line for pattern */
const int DENSITY_SAMPLE_SIZE = 102;

static void initialize(PatDispWidget request, PatDispWidget newW);
static void destroy(PatDispWidget w);
static void resize(PatDispWidget w);
static void redisplay(PatDispWidget w, XEvent *event, Region region);
static Boolean setValues(PatDispWidget current, PatDispWidget request,
	PatDispWidget newW);
static void vScrollCB(Widget w, XtPointer clientData, XtPointer callData);
static void hScrollCB(Widget w, XtPointer clientData, XtPointer callData);
void scrollHorizTo(PatDispWidget pw, int hField, int scrollPos);
void patModifiedCB(int vector, int nVectorsInserted, int nVectorsDeleted,
	int nVectorsRestyled, int inField, int fieldPos, int nCharsInserted,
	int nCharsDeleted, int nCharsRestyled, const char *deletedText, const void *cbArg);
static void setFieldBoundaries(PatDispWidget w);
static void updateScrollBarLocations(PatDispWidget w);
static void updateHScrollBarParams(PatDispWidget w, int field=HF_ALL);
static void updateVScrollBarParams(PatDispWidget w, int oldSBVec = -1,
	int oldSBLine = -1);
static void visibilityEH(Widget w, XtPointer data, XEvent *event,
	Boolean *continueDispatch);
static int countLines(const PatDispWidget w, int fromVector, int fromLine,
	int toVector, int toLine);
static int countLinesBetween(const char *string, int fromPos, int toPos);
static int getLastTopVector(PatDispWidget w, int *lastTopVectorLine);
static inline int isCommentField(int field);
static inline int nCharsInField(PatDispWidget w, int field);
static int nLinesInPattern(PatDispWidget w);
static int nLinesInVector(PatDispWidget w, int vector);
static int endOfLine(const char *string, int pos);

static char defaultTranslations[] = 
    "Ctrl<KeyPress>osfBackSpace: delete_previous_word()\n\
     <KeyPress>osfBackSpace: delete_previous_character()\n\
     Alt <KeyPress>w: show_signals()\n\
     Meta <KeyPress>w: show_signals()\n\
     Alt <KeyPress>x: hide_signals()\n\
     Meta <KeyPress>x: hide_signals()\n\
     Ctrl<KeyPress>osfDelete: delete_to_end_of_line()\n\
     Shift<KeyPress>osfDelete: cut_clipboard()\n\
     <KeyPress>osfDelete: delete_next_character()\n\
     Shift<KeyPress>osfInsert: paste_clipboard()\n\
     Ctrl<KeyPress>osfInsert: copy_clipboard()\n\
     <KeyPress>osfCut: cut_clipboard()\n\
     <KeyPress>osfCopy: copy_clipboard()\n\
     <KeyPress>osfPaste: paste_clipboard()\n\
     Alt Shift Ctrl<KeyPress>osfBeginLine: beginning_of_file(\"extend\", \"rect\")\n\
     Meta Shift Ctrl<KeyPress>osfBeginLine: beginning_of_file(\"extend\" \"rect\")\n\
     Alt Shift<KeyPress>osfBeginLine: beginning_of_line(\"extend\", \"rect\")\n\
     Meta Shift<KeyPress>osfBeginLine: beginning_of_line(\"extend\", \"rect\")\n\
     Shift Ctrl<KeyPress>osfBeginLine: beginning_of_file(\"extend\")\n\
     Ctrl<KeyPress>osfBeginLine: beginning_of_file()\n\
     Shift<KeyPress>osfBeginLine: beginning_of_line(\"extend\")\n\
     <KeyPress>osfBeginLine: beginning_of_line()\n\
     Alt Shift Ctrl<KeyPress>osfEndLine: end_of_file(\"extend\", \"rect\")\n\
     Meta Shift Ctrl<KeyPress>osfEndLine: end_of_file(\"extend\", \"rect\")\n\
     Alt Shift<KeyPress>osfEndLine: end_of_line(\"extend\", \"rect\")\n\
     Meta Shift<KeyPress>osfEndLine: end_of_line(\"extend\", \"rect\")\n\
     Shift Ctrl<KeyPress>osfEndLine: end_of_file(\"extend\")\n\
     Ctrl<KeyPress>osfEndLine: end_of_file()\n\
     Shift<KeyPress>osfEndLine: end_of_line(\"extend\")\n\
     <KeyPress>osfEndLine: end_of_line()\n\
     Alt Shift Ctrl<KeyPress>osfLeft: backward_word(\"extend\", \"rect\")\n\
     Meta Shift Ctrl<KeyPress>osfLeft: backward_word(\"extend\", \"rect\")\n\
     Alt Shift<KeyPress>osfLeft: backward_character(\"extend\", \"rect\")\n\
     Meta Shift<KeyPress>osfLeft: backward_character(\"extend\", \"rect\")\n\
     Shift Ctrl<KeyPress>osfLeft: backward_word(\"extend\")\n\
     Ctrl<KeyPress>osfLeft: backward_word()\n\
     Shift<KeyPress>osfLeft: backward_character(\"extend\")\n\
     <KeyPress>osfLeft: backward_character()\n\
     Alt Shift Ctrl<KeyPress>osfRight: forward_word(\"extend\", \"rect\")\n\
     Meta Shift Ctrl<KeyPress>osfRight: forward_word(\"extend\", \"rect\")\n\
     Alt Shift<KeyPress>osfRight: forward_character(\"extend\", \"rect\")\n\
     Meta Shift<KeyPress>osfRight: forward_character(\"extend\", \"rect\")\n\
     Shift Ctrl<KeyPress>osfRight: forward_word(\"extend\")\n\
     Ctrl<KeyPress>osfRight: forward_word()\n\
     Shift<KeyPress>osfRight: forward_character(\"extend\")\n\
     <KeyPress>osfRight: forward_character()\n\
     Alt Shift<KeyPress>osfUp: process_up(\"extend\", \"rect\")\n\
     Meta Shift<KeyPress>osfUp: process_up(\"extend\", \"rect\")\n\
     Shift<KeyPress>osfUp: process_up(\"extend\")\n\
     <KeyPress>osfUp: process_up()\n\
     Alt Shift<KeyPress>osfDown: process_down(\"extend\", \"rect\")\n\
     Meta Shift<KeyPress>osfDown: process_down(\"extend\", \"rect\")\n\
     Shift<KeyPress>osfDown: process_down(\"extend\")\n\
     <KeyPress>osfDown: process_down()\n\
     Alt Shift<KeyPress>osfPageUp: previous_page(\"extend\", \"rect\")\n\
     Meta Shift<KeyPress>osfPageUp: previous_page(\"extend\", \"rect\")\n\
     Shift<KeyPress>osfPageUp: previous_page(\"extend\")\n\
     <KeyPress>osfPageUp: previous_page()\n\
     Alt Shift<KeyPress>osfPageDown: next_page(\"extend\", \"rect\")\n\
     Meta Shift<KeyPress>osfPageDown: next_page(\"extend\", \"rect\")\n\
     Shift<KeyPress>osfPageDown: next_page(\"extend\")\n\
     <KeyPress>osfPageDown: next_page()\n\
     <KeyPress>osfCancel: process_cancel()\n\
     Ctrl~Alt~Meta<KeyPress>v: paste_clipboard()\n\
     Ctrl~Alt~Meta<KeyPress>c: copy_clipboard()\n\
     Ctrl~Alt~Meta<KeyPress>x: cut_clipboard()\n\
     Ctrl~Alt~Meta<KeyPress>u: delete_to_start_of_line()\n\
     Shift Ctrl<KeyPress>Return: insert_comment(\"before\")\n\
     Ctrl<KeyPress>Return: insert_comment()\n\
     Shift <KeyPress>Return: insert_vector(\"before\")\n\
     <KeyPress>Return: insert_vector()\n\
     Shift<KeyPress>Tab: previous_field()\n\
     <KeyPress>Tab: next_field()\n\
     Ctrl~Meta~Alt<KeyPress>slash: select_all()\n\
     Ctrl~Meta~Alt<KeyPress>backslash: deselect_all()\n\
     <KeyPress>: self_insert()\n\
     Alt Ctrl<Btn1Down>: move_destination()\n\
     Meta Ctrl<Btn1Down>: move_destination()\n\
     Shift Ctrl<Btn1Down>: extend_start(\"rect\")\n\
     Shift<Btn1Down>: extend_start()\n\
     <Btn1Down>: grab_focus()\n\
     Button1 Ctrl<MotionNotify>: extend_adjust(\"rect\")\n\
     Button1~Ctrl<MotionNotify>: extend_adjust()\n\
     <Btn1Up>: extend_end()\n\
     <Btn2Down>: boundary_drag_start()\n\
     Button2<MotionNotify>: boundary_drag_adjust()\n\
     Shift <Btn2Up>: move_to_or_end_drag()\n\
     <Btn2Up>: copy_to_or_end_drag()\n\
     <Btn3Down>: post_bg_menu()\n\
     <FocusIn>: focusIn()\n\
     <FocusOut>: focusOut()\n";

static XtResource resources[] = {
    {XmNhighlightThickness, XmCHighlightThickness, XmRDimension,
      sizeof(Dimension), XtOffset(PatDispWidget, primitive.highlight_thickness),
      XmRInt, 0},
    {XmNshadowThickness, XmCShadowThickness, XmRDimension, sizeof(Dimension),
      XtOffset(PatDispWidget, primitive.shadow_thickness), XmRInt, 0},
    {(String)patDispNpatternBackground, (String)patDispCPatternBackground, XmRPixel,
      sizeof(Pixel), XtOffset(PatDispWidget, core.background_pixel),
      XmRString, (void*)"#e5e5e5"}, // Note the change of name (for Xdefaults dialog)
    {(String)patDispNpatternForeground, (String)patDispCPatternForeground, XmRPixel,
      sizeof(Pixel), XtOffset(PatDispWidget, primitive.foreground),
      XmRString, (void*)"black"}, // Note the change of name (for Xdefaults dialog)
    {(String)patDispNdata,(String) patDispCData, XtRPointer, sizeof(XtPointer),
      XtOffset(PatDispWidget, patDisp.data), XmRPointer, NULL},
    {(String)patDispNpatternFont, (String)patDispCPatternFont, XmRFontStruct,
      sizeof(XFontStruct *), XtOffset(PatDispWidget, patDisp.fontStruct),
      XmRString, (void*)"fixed"},
    {(String)patDispNboldPatternFont, (String)patDispCBoldPatternFont, XmRFontStruct,
      sizeof(XFontStruct *), XtOffset(PatDispWidget, patDisp.boldFontStruct),
      XmRString, (void*)"fixed"},
    {(String)patDispNheaderTitleFont, (String)patDispCHeaderTitleFont, XmRFontStruct,
      sizeof(XFontStruct *), XtOffset(PatDispWidget, patDisp.hdrTitleFont),
      XmRString, (void*)"fixed"},
    {(String)patDispNheaderSignalFont, (String)patDispCHeaderSignalFont, XmRFontStruct,
      sizeof(XFontStruct *), XtOffset(PatDispWidget, patDisp.hdrSignalFont),
      XmRString, (void*)"fixed"},
    {(String)patDispNheaderSignalBoldFont, (String)patDispCHeaderSignalBoldFont, XmRFontStruct,
      sizeof(XFontStruct *), XtOffset(PatDispWidget, patDisp.hdrSignalBoldFont),
      XmRString, (void*)"fixed"},
    {(String)patDispNheaderBackground, (String)patDispCHeaderBackground, XmRPixel, sizeof(Pixel),
      XtOffset(PatDispWidget, patDisp.headerBGPixel), XmRString, (void*)"#cccccc"},
    {(String)patDispNselectBackground, (String)patDispCSelectBackground, XmRPixel, sizeof(Pixel),
      XtOffset(PatDispWidget, patDisp.selectBGPixel), XmRString, (void*)"#bbbbbb"},
    {(String)patDispNcursorForeground, (String)patDispCCursorForeground, XmRPixel,sizeof(Pixel),
      XtOffset(PatDispWidget, patDisp.cursorFGPixel), XmRString, (void*)"black"},
    {(String)patDispNfailColor, (String)patDispCFailColor, XmRPixel,sizeof(Pixel),
      XtOffset(PatDispWidget, patDisp.failColor), XmRString, (void*)"red"},
    {(String)patDispNcellColor1, (String)patDispCCellColor1, XmRPixel,sizeof(Pixel),
      XtOffset(PatDispWidget, patDisp.cellColors[0]), XmRString, (void*)"#111111"},
    {(String)patDispNcellColor2, (String)patDispCCellColor2, XmRPixel,sizeof(Pixel),
      XtOffset(PatDispWidget, patDisp.cellColors[1]), XmRString, (void*)"#006400"},
    {(String)patDispNcellColor3, (String)patDispCCellColor3, XmRPixel,sizeof(Pixel),
      XtOffset(PatDispWidget, patDisp.cellColors[2]), XmRString, (void*)"#FFF68F"},
    {(String)patDispNcellColor4, (String)patDispCCellColor4, XmRPixel,sizeof(Pixel),
      XtOffset(PatDispWidget, patDisp.cellColors[3]), XmRString, (void*)"#2368BD"},
    {(String)patDispNcellColor5, (String)patDispCCellColor5, XmRPixel,sizeof(Pixel),
      XtOffset(PatDispWidget, patDisp.cellColors[4]), XmRString, (void*)"#A60049"},
    {(String)patDispNcellColor6, (String)patDispCCellColor6, XmRPixel,sizeof(Pixel),
      XtOffset(PatDispWidget, patDisp.cellColors[5]), XmRString, (void*)"#FFC500"},
    {(String)patDispNcellColor7, (String)patDispCCellColor7, XmRPixel,sizeof(Pixel),
      XtOffset(PatDispWidget, patDisp.cellColors[6]), XmRString, (void*)"#616470"},
    {(String)patDispNcellColor8, (String)patDispCCellColor8, XmRPixel,sizeof(Pixel),
      XtOffset(PatDispWidget, patDisp.cellColors[7]), XmRString, (void*)"#1E90FF"},
    {(String)patDispNcellColor9, (String)patDispCCellColor9, XmRPixel,sizeof(Pixel),
      XtOffset(PatDispWidget, patDisp.cellColors[8]), XmRString, (void*)"#E9967A"},
    {(String)patDispNcellColor10, (String)patDispCCellColor10, XmRPixel,sizeof(Pixel),
      XtOffset(PatDispWidget, patDisp.cellColors[9]), XmRString, (void*)"#00CD00"},
    {(String)patDispNprohibColor, (String)patDispCProhibColor, XmRPixel,sizeof(Pixel),
      XtOffset(PatDispWidget, patDisp.prohibColor), XmRString, (void*)"blue"},
    {(String)patDispNscanWrapMargin, (String)patDispCScanWrapMargin, XmRInt, sizeof(int),
      XtOffset(PatDispWidget, patDisp.scanWrapMargin), XmRString, (void*)"100"},
    {(String)patDispNmarginWidth, (String)patDispCMarginWidth, XmRInt, sizeof(int),
      XtOffset(PatDispWidget, patDisp.marginWidth), XmRString, (void*)"3"},
    {(String)patDispNmarginHeight, (String)patDispCMarginHeight, XmRInt, sizeof(int),
      XtOffset(PatDispWidget, patDisp.marginHeight), XmRString, (void*)"2"},
    {(String)patDispNrows, (String)patDispCRows, XmRInt,sizeof(int),
      XtOffset(PatDispWidget, patDisp.rows), XmRString, (void*)"30"},
    {(String)patDispNindexColumns, (String)patDispCIndexColumns, XmRInt, sizeof(int),
      XtOffset(PatDispWidget, patDisp.columns[HF_INDEX]), XmRString, (void*)"5"},
    {(String)patDispNlabelColumns, (String)patDispCLabelColumns, XmRInt, sizeof(int),
      XtOffset(PatDispWidget, patDisp.columns[HF_LABEL]), XmRString, (void*)"10"},
    {(String)patDispNvectorColumns, (String)patDispCVectorColumns, XmRInt, sizeof(int),
      XtOffset(PatDispWidget, patDisp.columns[HF_VECTOR]), XmRString, (void*)"45"},
    {(String)patDispNwfRefColumns, (String)patDispCWfRefColumns, XmRInt, sizeof(int),
      XtOffset(PatDispWidget, patDisp.columns[HF_WFREF]), XmRString, (void*)"7"},
    {(String)patDispNmicroInstColumns, (String)patDispCMicroInstColumns, XmRInt, sizeof(int),
      XtOffset(PatDispWidget, patDisp.columns[HF_MICRO]), XmRString, (void*)"11"},
    {(String)patDispNeventColumns, (String)patDispCEventColumns, XmRInt, sizeof(int),
      XtOffset(PatDispWidget, patDisp.columns[HF_DSP]), XmRString, (void*)"7"},  // MSC
    {(String)patDispNeventColumns, (String)patDispCEventColumns, XmRInt, sizeof(int),
      XtOffset(PatDispWidget, patDisp.columns[HF_SYNC]), XmRString, (void*)"7"},  // MSC
    {(String)patDispNcommentColumns, (String)patDispCCommentColumns, XmRInt, sizeof(int),
      XtOffset(PatDispWidget, patDisp.columns[HF_COMMENT]), XmRString, (void*)"18"},
    {(String)patDispNindexScrollBar, (String)patDispCIndexScrollBar, XmRWidget, sizeof(Widget),
      XtOffset(PatDispWidget, patDisp.hScrollBars[HF_INDEX]), XtRWidget, NULL},
    {(String)patDispNlabelScrollBar, (String)patDispCLabelScrollBar, XmRWidget, sizeof(Widget),
      XtOffset(PatDispWidget, patDisp.hScrollBars[HF_LABEL]), XtRWidget, NULL},
    {(String)patDispNvectorScrollBar, (String)patDispCVectorScrollBar, XmRWidget, sizeof(Widget),
      XtOffset(PatDispWidget, patDisp.hScrollBars[HF_VECTOR]), XtRWidget, NULL},
    {(String)patDispNwfRefScrollBar, (String)patDispCWfRefScrollBar, XmRWidget, sizeof(Widget),
      XtOffset(PatDispWidget, patDisp.hScrollBars[HF_WFREF]), XtRWidget, NULL},
    {(String)patDispNmicroInstScrollBar, (String)patDispCMicroInstScrollBar, XmRWidget, sizeof(Widget),
      XtOffset(PatDispWidget, patDisp.hScrollBars[HF_MICRO]), XtRWidget, NULL},
    {(String)patDispNdspControlScrollBar, (String)patDispCPinReferenceScrollBar, XmRWidget, sizeof(Widget),
      XtOffset(PatDispWidget, patDisp.hScrollBars[HF_DSP]), XtRWidget, NULL},
    {(String)patDispNeventScrollBar, (String)patDispCEventScrollBar, XmRWidget, sizeof(Widget),
      XtOffset(PatDispWidget, patDisp.hScrollBars[HF_SYNC]), XtRWidget, NULL},
    {(String)patDispNcommentScrollBar, (String)patDispCCommentScrollBar, XmRWidget, sizeof(Widget),
      XtOffset(PatDispWidget, patDisp.hScrollBars[HF_COMMENT]), XtRWidget, NULL},
    {(String)patDispNheaderBGMenuPane, (String)patDispCHeaderBGMenuPane, XmRWidget, sizeof(Widget),
      XtOffset(PatDispWidget, patDisp.headerBGMenuPane), XtRWidget, NULL},
    {(String)patDispNvectorBGMenuPane, (String)patDispCVectorBGMenuPane, XmRWidget, sizeof(Widget),
      XtOffset(PatDispWidget, patDisp.vectorBGMenuPane), XtRWidget, NULL},
    {(String)patDispNoverstrike, (String)patDispCOverstrike, XmRBoolean, sizeof(Boolean),
      XtOffset(PatDispWidget, patDisp.overstrike), XmRString, (void*)"False"},
    {(String)patDispNvecOverstrike, (String)patDispCVecOverstrike, XmRBoolean, sizeof(Boolean),
      XtOffset(PatDispWidget, patDisp.vecOverstrike), XmRString, (void*)"True"},
    {(String)patDispNconstrainToHdr, (String)patDispCConstrainToHdr, XmRBoolean, sizeof(Boolean),
      XtOffset(PatDispWidget, patDisp.constrainToHdr), XmRString, (void*)"True"},
    {(String)patDispNinlineHeaders, (String)patDispCInlineHeaders, XmRBoolean, sizeof(Boolean),
      XtOffset(PatDispWidget, patDisp.inlineHeaders), XmRString, (void*)"True"},
    {(String)patDispNmoveVertical, (String)patDispCMoveVertical, XmRBoolean, sizeof(Boolean),
      XtOffset(PatDispWidget, patDisp.moveVertical), XmRString, (void*)"False"},
    {(String)patDispNvScrollBar, (String)patDispCVScrollBar, XmRWidget, sizeof(Widget),
      XtOffset(PatDispWidget, patDisp.vScrollBar), XtRWidget, NULL},
    {(String)patDispNblinkRate, (String)patDispCBlinkRate, XmRInt, sizeof(int),
      XtOffset(PatDispWidget, patDisp.cursorBlinkRate), XmRString, (void*)"500"},
    {(String)patDispNfocusCallback, (String)patDispCFocusCallback, XmRCallback, sizeof(caddr_t),
      XtOffset(PatDispWidget, patDisp.focusInCB), XtRCallback, NULL},
    {(String)patDispNlosingFocusCallback, (String)patDispCLosingFocusCallback, XmRCallback,
      sizeof(caddr_t), XtOffset(PatDispWidget, patDisp.focusOutCB), XtRCallback,NULL},
};

PatDispClassRec patDispClassRec = {
     /// CoreClassPart
  {
    (WidgetClass) &xmPrimitiveClassRec,  ///< superclass  
    (String)"PatDisp",              ///< class_name
    sizeof(PatDispRec),             ///< widget_size
    NULL,                           ///< class_initialize
    NULL,                           ///< class_part_initialize
    FALSE,                          ///< class_inited
    (XtInitProc)initialize,         ///< initialize
    NULL,                           ///< initialize_hook
    XtInheritRealize,   	    ///< realize
    PDActionsList,                  ///< actions
    PD_N_ACTIONS,   	            ///< num_actions
    resources,                      ///< resources
    XtNumber(resources),            ///< num_resources
    NULLQUARK,                      ///< xrm_class
    TRUE,                           ///< compress_motion
    TRUE,                           ///< compress_exposure
    TRUE,                           ///< compress_enterleave
    FALSE,                          ///< visible_interest
    (XtWidgetProc)::destroy,          ///< destroy
    (XtWidgetProc)resize,           ///< resize
    (XtExposeProc)redisplay,        ///< expose
    (XtSetValuesFunc)setValues,     ///< set_values
    NULL,                           ///< set_values_hook
    XtInheritSetValuesAlmost,       ///< set_values_almost
    NULL,                           ///< get_values_hook
    NULL,                           ///< accept_focus
    XtVersion,                      ///< version
    NULL,                           ///< callback
    defaultTranslations,            ///< tm_table
    NULL,   	                    ///< query_geometry
    NULL,                           ///< display_accelerator
    NULL,                           ///< extension
  },
  ///< Motif primitive class fields
  {
     (XtWidgetProc)_XtInherit,   	///< Primitive border_highlight
     (XtWidgetProc)_XtInherit,   	///< Primitive border_unhighlight
     NULL, /*XtInheritTranslations,*/	///< translations
     NULL,				///< arm_and_activate
     NULL,				///< get resources
     0,					///< num get_resources
     NULL,         			///< extension
  },
  // PatDisp class part
  {
    0,                              	// ignored
  }
};

WidgetClass patDispWidgetClass = (WidgetClass)&patDispClassRec;

/** Wrapper to pull out the box required to draw an average character
 in the given font. This is to protect the pattern tool from when
 the user changes the font in the style manager but doesn't re-login
 In this state, the width, ascent, and descent are 0.  */
void GetTextExtents( XFontStruct *fs, int *ascent, int *descent, 
                     int *min_width, int *max_width, int *height)
{
    *ascent = 0; 
    *descent = 0;
    
    if (fs) {
        
        // try again
        if (fs->min_bounds.width == 0) {
            int dir = 0;
            XCharStruct run;

            // do it to get the ascent and descent
            XTextExtents( fs, "Mj", 2, &dir, ascent, descent, &run );   
            
            // do it again to get the width for 1 char
            int temp_ascent = 0, temp_descent = 0;
            XTextExtents( fs, "W", 1, &dir, &temp_ascent, &temp_descent, &run );    
            
            *min_width = *max_width = run.width;
            *height = *ascent + *descent;

          //  fprintf(stderr, "GetTextExtents: tried again\n");
        }
        else {
            *ascent = fs->ascent;
            *descent = fs->descent;
            *min_width  = fs->min_bounds.width;
            *max_width  = fs->max_bounds.width;
            *height = *ascent + *descent;
           // fprintf(stderr, "GetTextExtents: shshshshshsh\n");
        }
    }

    // protect against 0
    *ascent = *ascent ? *ascent : 13;
    *descent = *descent ? *descent : 5;
    *min_width  = *min_width ? *min_width : 9;
    *max_width  = *max_width ? *max_width : *min_width;
    *height = *height ? *height : *ascent + *descent;
}

void blast_font( PatDispWidget w, XFontStruct *fs, 
                 const char * resource_str, 
                 const char * font_name )
{
    if ( w && fs->min_bounds.width == 0 && font_name 
         && *font_name && resource_str && *resource_str ) 
    {
        // we're missing our font
       XFontStruct* value = XLoadQueryFont( DisplayP,  font_name );

        if (value) 
        {
           // fprintf(stderr, "XLoadQueryFont loaded %s into %s\n", resource_str, font_name); 
            XtVaSetValues((Widget)w, resource_str, value, NULL);	// 32_to_64_porting
            int buf_len = 128 + strlen(resource_str);
            buf_len += strlen(font_name);
            char * buf = new char[buf_len];
            memset(buf, 0, buf_len);
            sprintf(buf, "%s font is not available. Using \"%s\" instead.",
                    resource_str, font_name);
            UpdateStatus(buf);
            delete [] buf;
        }
    }
}

/** Widget initialize method
 */
static void initialize(PatDispWidget request, PatDispWidget newW)
{
    // check if we can load the font that the user has set in the
    // xdefaults. If not, then slam in the fixed font.
    blast_font(newW, newW->patDisp.fontStruct, "patternFont", "fixed");
    blast_font(newW, newW->patDisp.boldFontStruct, "boldPatternFont", "*fixed-bold*");
    blast_font(newW, newW->patDisp.hdrTitleFont, "headerTitleFont", "fixed");
    blast_font(newW, newW->patDisp.hdrSignalFont, "headerSignalFont", "fixed");
    blast_font(newW, newW->patDisp.hdrSignalBoldFont, "headerSignalBoldFont", "*fixed-bold*");

    int ascent = 0, descent = 0;
    int min_width = 0, max_width = 0, theight = 0;
    
    GetTextExtents( newW->patDisp.fontStruct, &ascent, &descent, 
                    &min_width, &max_width, &theight );
   
    // Find the implied horizontal partitioning of the space in the
    // widget from the xxxColumn resources
    //... note that this is wrong if width is specified, must go through
    //    sizing first
    setFieldBoundaries(newW);
    
    // Set the initial window size based on the rows and columns resources
    if (request->core.width == 0)
	newW->core.width = newW->patDisp.fieldBoundaries[N_PAT_HORIZ_FIELDS-1];
    if (request->core.height == 0)
   	newW->core.height = theight * newW->patDisp.rows +
   		newW->patDisp.marginHeight * 2;

#if 0 // B&W not properly handled yet    
    // The default colors work for B&W as well as color, except for
    // selectFGPixel and selectBGPixel, where coloring looks
    // much better without reverse video, so if we get here, and the
    // selection is totally unreadable because of the bad default colors,
    // swap the colors and make the selection reverse video
    Pixel white = WhitePixelOfScreen(XtScreen((Widget)newW));
    Pixel black = BlackPixelOfScreen(XtScreen((Widget)newW));
    if (    newW->patDisp.selectBGPixel == white &&
    	    newW->core.background_pixel == white &&
    	    newW->patDisp.selectFGPixel == black &&
    	    newW->primitive.foreground == black) {
    	newW->patDisp.selectBGPixel = black;
    	newW->patDisp.selectFGPixel = white;
    }
#endif
        
    // Create graphics contexts
    XGCValues gcValues;
    gcValues.font = newW->patDisp.fontStruct->fid;
    gcValues.background = newW->core.background_pixel;
    gcValues.foreground = newW->primitive.foreground;
    newW->patDisp.gc = XCreateGC(XtDisplay(newW),
	    RootWindowOfScreen(XtScreen(newW)),
    	    GCFont|GCForeground|GCBackground, &gcValues);

    // Start with the cursor blanked (widgets don't have focus on creation,
    // the initial FocusIn event will unblank it and get blinking started),
    // and with trackers shown.
    newW->patDisp.cursorOn = False;
    newW->patDisp.hdrTrackerBlanked = False;
    newW->patDisp.indexTrackerBlanked = False;
    
    // Initialize the widget variables
    newW->patDisp.autoScrollProcID = 0;
    newW->patDisp.cursorBlinkProcID = 0;
    newW->patDisp.visibility = VisibilityUnobscured;
    newW->patDisp.topVector = 0;
    newW->patDisp.topVectorLine = 0;
    newW->patDisp.estLineNum = 0;
    newW->patDisp.lhCacheValid = False;
    newW->patDisp.lineCountCacheValid = False;
    newW->patDisp.cursorOn = True;
    newW->patDisp.cursorVector = 0;
    newW->patDisp.cursorHeader = -1;
    newW->patDisp.cursorField = PDFV_VECTOR;
    newW->patDisp.cursorPos = 0;
    newW->patDisp.cursorPreferredCol = -1;
    newW->patDisp.cursorBlinkProcID = 0;
    newW->patDisp.menuPostVector = 0;
    newW->patDisp.fixTopHdrHeight = False;
    newW->patDisp.dragState = NOT_CLICKED;
    newW->patDisp.multiClickState = NO_CLICKS;
    newW->patDisp.lastBtnDown = 0;
    newW->patDisp.lastTopVector = -1;
    newW->patDisp.lastFieldCopied = INT_MAX; // 120262 05-22-2008 AE 
    int i = 0;
    for (i=0; i<N_PAT_HORIZ_FIELDS; i++)
    	newW->patDisp.hScrollPos[i] = 0;
    
    // Fill in style background colors & fonts
    PDInitStyles(newW);

    // Adjust the locations of the horiz. scroll bars in the enclosing form
    updateScrollBarLocations(newW);

    // Attach movement callbacks to the scroll bars */
    XtAddCallback(newW->patDisp.vScrollBar, XmNdragCallback, vScrollCB, newW);
    XtAddCallback(newW->patDisp.vScrollBar, XmNvalueChangedCallback,vScrollCB, newW);
    for (i=0; i<N_PAT_HORIZ_FIELDS; i++) {
    	XtAddCallback(newW->patDisp.hScrollBars[i], XmNdragCallback,hScrollCB, newW);
    	XtAddCallback(newW->patDisp.hScrollBars[i],XmNvalueChangedCallback, hScrollCB, newW);
    }
    
    // Attach modification callback to pattern data (through which changes
    // to pattern data will be reported to the widget).
    newW->patDisp.data->AddModifyCB(patModifiedCB, newW);
    
    // Attach an event handler to the widget so we can know the visibility
    // (used for choosing the fastest drawing method)
    XtAddEventHandler((Widget)newW, VisibilityChangeMask, False,
    	    visibilityEH, NULL);
    
    // Reduce the scroll bars' repeat delays
    XtVaSetValues(newW->patDisp.vScrollBar, XmNrepeatDelay, 10, NULL);		// 32_to_64_porting
    for (i=0; i<N_PAT_HORIZ_FIELDS; i++)
    	XtVaSetValues(newW->patDisp.hScrollBars[i], XmNrepeatDelay, 10, NULL);
    
    // Allocate space to the permanent header at the top of the widget
    newW->patDisp.topHeaderHeight = 0;
    PDUpdateTopHeaderHeight(newW, False);
    
    // Set up scroll bars
    updateVScrollBarParams(newW);
    updateHScrollBarParams(newW);
}

/** Widget destroy method
 */
static void destroy(PatDispWidget w)
{
    if (w->patDisp.cursorBlinkProcID != 0)
    	XtRemoveTimeOut(w->patDisp.cursorBlinkProcID);
    XtRemoveAllCallbacks((Widget)w, patDispNfocusCallback);
    XtRemoveAllCallbacks((Widget)w, patDispNlosingFocusCallback);
    // 152653 removing this, because of sequenceing, the .data 
    //   portion of patDisp is being deleted before destroy, and
    //   it calls RemoveModifyCB with deleted data.
    // w->patDisp.data->RemoveModifyCB(patModifiedCB, w);
}

/** Widget resize method.  Called when the size of the widget changes
 */
static void resize(PatDispWidget w)
{
    int ascent = 0, descent = 0;
    int min_width = 0, max_width = 0,theight = 0;
    GetTextExtents(w->patDisp.fontStruct, &ascent, &descent, 
                   &min_width, &max_width, &theight);
    
    w->patDisp.rows = (w->core.height - w->patDisp.marginHeight*2) /
	    (theight);
    PDAdjustFieldBoundary(w, PDFV_COMMENT, w->core.width);
    w->patDisp.lastTopVector = -1;
    updateVScrollBarParams(w);
    updateHScrollBarParams(w);
}

/** Widget redisplay method
 */
static void redisplay(PatDispWidget w, XEvent *event, Region)
{
    XExposeEvent *e = (XExposeEvent *)event;

    // draw the permanent header at the top of the widget
    if (e == NULL || e->y < w->patDisp.topHeaderHeight)
    	PDDrawTopHeader(w);
    
    // Draw the data contents
    if (e == NULL)
	PDDrawData(w);
    else
    	PDDrawData(w, e->x, e->y, e->width, e->height);
}


/** Widget setValues method
 */
static Boolean setValues(PatDispWidget current, PatDispWidget,
	PatDispWidget newW)
{
    Boolean redraw = False, restyle = False;
    
    if (newW->patDisp.inlineHeaders != current->patDisp.inlineHeaders ||
	    newW->patDisp.scanWrapMargin != current->patDisp.scanWrapMargin)
	redraw = True;
    
    if (newW->core.background_pixel != current->core.background_pixel ||
	    newW->primitive.foreground != current->primitive.foreground ||
	    newW->patDisp.headerBGPixel != current->patDisp.headerBGPixel ||
	    newW->patDisp.selectBGPixel != current->patDisp.selectBGPixel ||
	    newW->patDisp.failColor != current->patDisp.failColor ||
	    newW->patDisp.fontStruct != current->patDisp.fontStruct ||
	    newW->patDisp.boldFontStruct != current->patDisp.boldFontStruct ||
	    newW->patDisp.hdrTitleFont != current->patDisp.hdrTitleFont ||
	    newW->patDisp.hdrSignalFont != current->patDisp.hdrSignalFont ||
	    newW->patDisp.hdrSignalBoldFont !=
	    	current->patDisp.hdrSignalBoldFont) {
	redraw = True;
	restyle = True;
    }
    for (int i=0; i<10; i++) {
	if (newW->patDisp.cellColors[i] != current->patDisp.cellColors[i]) {
	    redraw = True;
	    restyle = True;
	}
    }
    
    if (restyle)
    	PDInitStyles(newW);
    return redraw;
} 

/** Scroll vertically to a new location in the pattern
 */
void PatDispScrollTo(Widget w, int newTopVector, int newVectorLine)
{	
    PatDispWidget pw = (PatDispWidget)w;

    // If no scrolling is required, do none.  Because of the iterative
    // nature of scroll bar positioning, bar may actually change position
    // on a zero line scroll, which would be unasthetic.
    if (newTopVector == pw->patDisp.topVector &&
	    pw->patDisp.topVectorLine == newVectorLine)
	return;
     
    
    // Limit scroll bar travel to allowable bounds.  
    // Note that it is legal to be scrolled beyond this limit (the window
    // may be emptied via deletion), so don't apply the limit if the user
    // is scrolling upwards in the pattern.
    // Also, don't ask for lastTopVectorLine unless it really is needed.
    int oldTopVector = pw->patDisp.topVector;
    int oldVectorLine = pw->patDisp.topVectorLine;
    if (newTopVector < 0)
	newTopVector = 0;
    if ((newTopVector > oldTopVector || newTopVector == oldTopVector &&
	    newVectorLine > oldVectorLine) &&
	    newTopVector >= pw->patDisp.data->NVectors()-pw->patDisp.rows) {
	int lastTopVectorLine = 0;
	int lastTopVector = getLastTopVector(pw, &lastTopVectorLine);
	if (newTopVector > lastTopVector) {
	    newTopVector = lastTopVector;
	    newVectorLine = lastTopVectorLine;
	} else if (newTopVector == lastTopVector &&
	    	newVectorLine > lastTopVectorLine) {
	    newVectorLine = lastTopVectorLine;
	}
    }
    
    // Enter the new location in the widget
    pw->patDisp.topVector = newTopVector;
    pw->patDisp.topVectorLine = newVectorLine;

    if (ThePatApp) ThePatApp->PositionMediator( (Widget)pw, newTopVector );  // tie into caching subsystem 149542

    // Reset the scroll bar positions
    updateVScrollBarParams(pw, oldTopVector, oldVectorLine);
    updateHScrollBarParams(pw);
    
    // Redisplay the content in the new position
    PDDrawScrolledData(pw, oldTopVector, oldVectorLine);

    // Update the top header, if changed
    if (pw->patDisp.data->GetSignalHeaderID(oldTopVector) !=
	    pw->patDisp.data->GetSignalHeaderID(newTopVector))
	PDDrawTopHeader(pw);
}

void PatDispGetScrollPos(Widget w, int *topVector, int *topVectorLine)
{
    *topVector = ((PatDispWidget)w)->patDisp.topVector;
    *topVectorLine = ((PatDispWidget)w)->patDisp.topVectorLine;
}

/**
 Redraw the data (as for when coloring is changed externally by changing
 the default waveform table).  Does not re-draw top header or re-evaluate
 the header boundary. (unless now requested to do so, AND fix the scrollbars) 
*/
void PatDispRefreshDataDisplay(PatDispWidget w, int fix_sb )
{
  if (fix_sb)  // VG UDIG
    {
      //UDIG barnicle, Discard cached vector heights
      w->patDisp.lastTopVector = -1;  // this makes getLastTopVector() go off and seek the last top vector instead of ignoring it.
      w->patDisp.lhCacheValid = False;
      w->patDisp.lineCountCacheValid = False;
      PDUpdateTopHeaderHeight( w, True, -1 ); //152653 have to kick it now because of MTD sequencing... VG 
      updateVScrollBarParams(w);
      updateHScrollBarParams(w);
      PDDrawTopHeader(w);  
    }
    PDDrawData(w);
}

/** Vertical scrollbar callback for drag or valueChanged
 */
static void vScrollCB(Widget w, XtPointer clientData, XtPointer)
{
    PatDispWidget pw = (PatDispWidget)clientData;

    // We can theoretically be called recursively, since this routine itself
    // changes the value setting of the scroll bar.  I believe, in practice,
    // it doesn't happen.
    static int inCall = False;
    if (inCall)
	return;
    inCall = True;

    //tasatrya, SPR158584, 6/22/2015
    if (ThePatApp && ThePatApp->GetReloadPosition() != -1)
    {
       ThePatApp->SetReloadPosition(-1);
    }
    
    // Get the current scroll position implied by the scroll bar
    int sbValue = 0, sbMax = 0;
    XtVaGetValues(w, XmNvalue, &sbValue, XmNmaximum, &sbMax, NULL);	// 32_to_64_porting
    
    // Choose the new top vector and line, as implied by the
    // scroll bar position
    int newTopVector = 0, newVectorLine = 0;
    int scrollLines = sbValue - pw->patDisp.estLineNum;
    int nVectors = pw->patDisp.data->NVectors();
    double lastDensity = (double)sbMax / nVectors;
    if (abs(scrollLines) < SB_LOOKAROUND_DIST) {
	// count nLines back or forward from the current top vector and line
	PDCountNLines(pw, scrollLines, pw->patDisp.topVector,
		pw->patDisp.topVectorLine, &newTopVector, &newVectorLine,
		&scrollLines);
    } else {
	// jump to vector nearest scrollLines/lastDensity
	newTopVector = (int) (pw->patDisp.topVector + scrollLines/lastDensity);
	newVectorLine = 0;
    }
    
    // Limit scroll bar travel to allowable bounds.  
    // Note that it is legal to be scrolled beyond this limit (the window
    // may be emptied via deletion), so don't apply the limit if the user
    // is scrolling upwards in the pattern.
    // Also, don't ask for lastTopVectorLine unless it really is needed.
    if (newTopVector < 0)
	newTopVector = 0;
    if (scrollLines > 0 && newTopVector >= nVectors - pw->patDisp.rows) {
	int lastTopVectorLine = 0;
	int lastTopVector = getLastTopVector(pw, &lastTopVectorLine);
	if (newTopVector > lastTopVector) {
	    newTopVector = lastTopVector;
	    newVectorLine = lastTopVectorLine;
	} else if (newTopVector == lastTopVector &&
	    	newVectorLine > lastTopVectorLine) {
	    newVectorLine = lastTopVectorLine;
	}
    }
    
    // Enter the new location in the widget
    int oldTopVector = pw->patDisp.topVector;
    int oldTopVectorLine = pw->patDisp.topVectorLine;
    TR_DEBUG5( PATTERN_TOOL, BIT_27, 0, " vScrollCB domain[%d] scrolling from %d, %d to %d, %d",
	       pw->patDisp.data->GetDomainNumber(), oldTopVector, oldTopVectorLine, newTopVector, newVectorLine);
    pw->patDisp.topVector = newTopVector;
    pw->patDisp.topVectorLine = newVectorLine;
    
    if (ThePatApp) ThePatApp->PositionMediator( (Widget)pw, newTopVector );  // UDIG VG 

    // Reset the vertical scroll bar position
    updateVScrollBarParams(pw, pw->patDisp.topVector, pw->patDisp.topVectorLine);
    
    // Check for possible changes in horizontal scroll bar ranges
    updateHScrollBarParams(pw);
    
    // Redisplay the content, scrolled
    PDDrawScrolledData(pw, oldTopVector, oldTopVectorLine);
    
    // Update the top header, if changed
    if (pw->patDisp.data->GetSignalHeaderID(oldTopVector) !=
	    pw->patDisp.data->GetSignalHeaderID(newTopVector))
	PDDrawTopHeader(pw);
    
    inCall = False;
}

/** Callback for drag or valueChanged on horizontal scroll bars
 */
static void hScrollCB(Widget w, XtPointer clientData, XtPointer)
{
    PatDispWidget pw = (PatDispWidget)clientData;
   
    // Find which field this scroll bar applies to
    int field = 0;
    for (field=0; field<N_PAT_HORIZ_FIELDS; field++)
	if (pw->patDisp.hScrollBars[field] == w)
	    break;

    // Get it's scroll position and scroll there
    int scrollPos = 0;
    XtVaGetValues(w, XmNvalue, &scrollPos, NULL);	// 32_to_64_porting
    scrollHorizTo(pw, field, scrollPos);
}

/** Scroll a field horizontally to put scrollPos on the left edge
 */
void PatDispScrollHorizTo(Widget w, int hField, int scrollPos)
{
    PatDispWidget pw = (PatDispWidget)w;
    scrollHorizTo(pw, hField, scrollPos);
    int scrollMax = 0, sliderSize = 0;
    XtVaGetValues(pw->patDisp.hScrollBars[hField], XmNmaximum, &scrollMax,
	    XmNsliderSize, &sliderSize, NULL);		// 32_to_64_porting
    XtVaSetValues(pw->patDisp.hScrollBars[hField],
	    XmNvalue, Min(scrollPos, scrollMax - sliderSize), NULL);
}

/** Scroll a field horizontally to put scrollPos on the left edge, without
 updating horizontal scroll bar settings
*/
void scrollHorizTo(PatDispWidget pw, int hField, int scrollPos)
{
    pw->patDisp.hScrollPos[hField] = scrollPos;
    pw->patDisp.cursorPreferredCol = -1;
    int leftBoundary = hField==0 ? 0 : pw->patDisp.fieldBoundaries[hField-1];
    int width = pw->patDisp.fieldBoundaries[hField] - leftBoundary;
    PDDrawData(pw, leftBoundary, 0, width, pw->core.height);
    if (hField == HF_VECTOR)
    	PDDrawTopHeader(pw, leftBoundary, 0, width, pw->core.height);
    if (hField == HF_DSP) // MSC
    	PDDrawTopHeader(pw, leftBoundary, 0, width, pw->core.height);
    if (hField == HF_SYNC) // MSC
    	PDDrawTopHeader(pw, leftBoundary, 0, width, pw->core.height);
}

/** Return the last vector or vector of header for which a menu was posted
 (so menu actions can act on that specific vector or header).
*/
int PatDispLastMenuPostVector(Widget w)
{
    return ((PatDispWidget)w)->patDisp.menuPostVector;
}

/** Callback for processing external changes to patternData
 */
void patModifiedCB(int vector, int nVectorsInserted, int nVectorsDeleted,
	int nVectorsRestyled, int inField, int fieldPos, int nCharsInserted,
	int nCharsDeleted, int nCharsRestyled, const char *deletedText, const void *cbArg)
{
    PatDispWidget pw = (PatDispWidget)cbArg;
    int topVector = pw->patDisp.topVector;

    // If it's just re-styling, just redraw what was re-styled
    if (nVectorsInserted == 0 && nVectorsDeleted == 0 &&
	    nCharsInserted == 0 && nCharsDeleted == 0) {
	if (nVectorsRestyled == 0) {
	    PDDrawData(pw, 0, 0, INT_MAX, INT_MAX, vector, vector+1, inField,
		    fieldPos, fieldPos + nCharsRestyled);
	} else if (inField == PDFV_HEADER) {
	    PDDrawTopHeader(pw);
	    PDDrawData(pw, 0, 0, INT_MAX, INT_MAX, vector,
		    vector+nVectorsRestyled, PDFV_HEADER);
	    if (nCharsRestyled != 0)
		updateHScrollBarParams(pw);
	} else
	    PDDrawData(pw, 0, 0, INT_MAX, INT_MAX, vector,
		    vector+nVectorsRestyled);
	return;
    }
    
    // If change is on character level only, redisplay only character
    // changes, unless it changed the number of lines or a header
    if (nVectorsInserted == 0 && nVectorsDeleted == 0) {
	int linesChanged = False;
	int drawFromVector = vector;
	int lineEnd = INT_MAX;
	if (isCommentField(inField)) {
	    char *newString = pw->patDisp.data->GetFieldString(vector,
		    inField);
	    int newNLines = countLinesBetween(newString, fieldPos,
		    fieldPos + nCharsInserted);
	    lineEnd = endOfLine(newString, fieldPos);
    	    delete [] newString;
    	    newString = NULL;
	    int oldNLines = countLinesBetween(deletedText, 0, nCharsDeleted);
	    drawFromVector = Max(0, vector-1);  // Adding a comment before a
	    	    	    	    	        // vector may require line above
	    linesChanged = newNLines != oldNLines;
	} else if (inField == PDFV_HEADER) {
	    PDUpdateTopHeaderHeight(pw, True);
	    if (vector == topVector)
	    	PDDrawTopHeader(pw);
	    drawFromVector = 0;
	    linesChanged = True;
	} else if (inField == PDFV_VECTOR &&
	    	pw->patDisp.data->IsScanVector(vector)) {
	    if (nCharsInserted != nCharsDeleted || nCharsInserted > 10 ||
		    deletedText == NULL)
		linesChanged = True;
	    else {
		const char *c;
		for (c=deletedText; *c != '\0'; c++)
		    if (*c == ';')
			linesChanged = True;
		char *newString = pw->patDisp.data->GetFieldRange(vector,
			inField, fieldPos, fieldPos + nCharsInserted);
		for (c=newString; *c != '\0'; c++)
		    if (*c == ';')
			linesChanged = True;
		delete []newString;
		newString = NULL;
	    }
	}
	if (linesChanged) {
	    PDDrawData(pw, 0, 0, INT_MAX, INT_MAX, drawFromVector, INT_MAX);
	    updateVScrollBarParams(pw);
	    updateHScrollBarParams(pw);
	    pw->patDisp.lastTopVector = -1;
	    pw->patDisp.lhCacheValid = False;
	    pw->patDisp.lineCountCacheValid = False;
	    return;
	}
	if (!isCommentField(inField) && nCharsInserted != nCharsDeleted) {
	    int fieldLength = pw->patDisp.data->FieldLength(vector, inField);
	    int fieldWidthInChars = nCharsInField(pw, PDToHField[inField]);
	    if (fieldLength + nCharsInserted > fieldWidthInChars)
		updateHScrollBarParams(pw, PDToHField[inField]);
	}
	PDDrawData(pw, 0, 0, INT_MAX, INT_MAX, vector, vector+1, inField,
		fieldPos, nCharsInserted == nCharsDeleted ?
		fieldPos + nCharsInserted + 1 : lineEnd);
	return;
    }        
    
    // Change is at the vector level
    
    // Discard cached vector heights
    pw->patDisp.lhCacheValid = False;
    pw->patDisp.lineCountCacheValid = False;
    
    // Keep the cursor position correct if the change preceded or encompased
    // the vector containing the cursor
    if (vector + nVectorsDeleted < pw->patDisp.cursorVector)
	pw->patDisp.cursorVector += nVectorsInserted - nVectorsDeleted;
    else if (vector <= pw->patDisp.cursorVector) {
//	pw->patDisp.cursorVector += nVectorsInserted - nVectorsDeleted;
	pw->patDisp.cursorVector = Max(0,
		Min(vector, pw->patDisp.data->NVectors()-1));
	pw->patDisp.cursorField = PDFV_VECTOR;
	pw->patDisp.cursorPos = 0;
    }
    
    // New vectors can also bring new headers, check top header height
    pw->patDisp.lastTopVector = -1;
    enum toRedrawValues {REDRAW_INDEX=1, REDRAW_FROM_CHANGE=2, REDRAW_ALL=4};
    int toRedraw = 0;
    int redrawTopHeader = FALSE;
    if (PDUpdateTopHeaderHeight(pw, False)) {
	redrawTopHeader = TRUE;
	toRedraw |= REDRAW_ALL;
    }
    
    // If change happend entirely before displayed area, update top vector
    // redisplay just the index number field
    if (vector + nVectorsDeleted < topVector) {
	pw->patDisp.topVector += nVectorsInserted - nVectorsDeleted;
	toRedraw |= REDRAW_INDEX;
    
    // If change encompassed the top vector, keep the top vector where it
    // is (unless it's now beyond the end of the pattern), redraw everthing
    // beyond it, and check if top header needs to be changed
    } else if (vector <= topVector) {
	if (topVector >= pw->patDisp.data->NVectors()) {
	    pw->patDisp.topVector = Max(0,
		    pw->patDisp.topVector + nVectorsInserted - nVectorsDeleted);
	    toRedraw |= REDRAW_ALL;
	} else
    	    toRedraw |= REDRAW_FROM_CHANGE;
	pw->patDisp.topVectorLine = 0;
	redrawTopHeader = TRUE;
    
    // Change began beyond top vector, redraw from changed vector down
    } else
	toRedraw |= REDRAW_FROM_CHANGE;
    
    // Draw the changed portions of the data (Note, REDRAW_FROM_CHANGE
    // redraws from vector-1, because vector above controls display of
    // separating line between vectors, which may change if the new vector
    // contains comments or changes the header).
    if (redrawTopHeader)
	PDDrawTopHeader(pw);
    if (toRedraw & REDRAW_ALL)
	PDDrawData(pw, 0, 0, INT_MAX, INT_MAX, 0, INT_MAX);
    else if (toRedraw & REDRAW_FROM_CHANGE)
	PDDrawData(pw, 0, 0, INT_MAX, INT_MAX, Max(0, vector-1), INT_MAX);
    else if (toRedraw & REDRAW_INDEX)
	PDDrawData(pw, 0, 0, pw->patDisp.fieldBoundaries[HF_INDEX], INT_MAX);
	
    // Update scroll bars
    updateVScrollBarParams(pw);
    updateHScrollBarParams(pw);
}

/** Change the position of a field boundary and redraw
 */
void PDAdjustFieldBoundary(PatDispWidget w, int field, int newBoundary)
{
    char hidden[N_PAT_HORIZ_FIELDS];
    int i = 0;
    for (i=0; i<N_PAT_HORIZ_FIELDS; i++)
	hidden[i] = PDHiddenField(w, i);
    int origBoundary = w->patDisp.fieldBoundaries[field];
    int offset = (Max(field == 0 ? 0 : w->patDisp.fieldBoundaries[field-1],
	    newBoundary) + MIN_FIELD_WIDTH) - origBoundary;
    for (i=field; i<N_PAT_HORIZ_FIELDS; i++)
	w->patDisp.fieldBoundaries[i] += offset;
    int rightLimit = w->core.width;
    if (w->patDisp.fieldBoundaries[N_PAT_HORIZ_FIELDS-1] < rightLimit) {
	for (i=N_PAT_HORIZ_FIELDS-1; i>=0; i--) {
	    w->patDisp.fieldBoundaries[i] = rightLimit;
	    if (!hidden[i])
		break;
	}
    } else {
	for (i=N_PAT_HORIZ_FIELDS-1; i>=0; i--) {
	    if (w->patDisp.fieldBoundaries[i] > rightLimit) {
		w->patDisp.fieldBoundaries[i] = rightLimit;
		if (!hidden[i])
		    rightLimit -= MIN_FIELD_WIDTH;
	    }
	}
    }
    updateScrollBarLocations(w);
    updateHScrollBarParams(w);
    redisplay(w, NULL, NULL);
}

/**
 Update the appearance of the horizontal scroll bars to reflect the current
 widget parameters.  field can be used to limit the update to a particular
 horizontal field of the widget, or passed as HF_ALL to update all fields.

 Degrades vertical scrolling performance by a about 20%.  May be worth
 caching field widths.
*/
static void updateHScrollBarParams(PatDispWidget w, int field)
{
    if (field == HF_NONE)
	return;

    int ascent = 0, descent = 0;
    int min_width = 0, max_width = 0, theight = 0;
    GetTextExtents( w->patDisp.fontStruct, &ascent, &descent, 
                    &min_width, &max_width, &theight);
    
    // Find the last displayed vector
    int bottomVector = 0, unusedField = 0, unusedPos = 0;
    if (w->patDisp.data->NVectors() == 0)
	bottomVector = -1;
    else {

        PDXYToPos(w, 0, w->core.height - w->patDisp.marginHeight - ascent - descent,
                  UNCONSTRAINED, &bottomVector, &unusedField, &unusedPos);
        	      bottomVector = Max(0, Min(bottomVector, w->patDisp.data->NVectors()-1));
    }
    
    // Set the scroll bar maximum to the longest line in of each field for
    // all displayed vectors, and set the slider size to the portion of it
    // that is viewable in the field
    int startField = field == HF_ALL ? HF_INDEX : field;
    int endField = field == HF_ALL ? HF_COMMENT : field;
    for (int f=startField; f <= endField; f++) {
	if (PDHiddenField(w, f))
	    continue;
	int maxFieldLen = 0;
	if (bottomVector == -1)
	    maxFieldLen = 0;
	else if (f == HF_INDEX) {
	    maxFieldLen = bottomVector == 0 ? 1 : (int) (log10((double)bottomVector) + 1);
	    HeaderData *hdr = w->patDisp.data->GetHeaderData(
		    w->patDisp.data->GetSignalHeaderID(w->patDisp.topVector));
	    if (hdr && hdr->IsScanHeader())
		maxFieldLen = (Max(maxFieldLen, (int) (log10((double)bottomVector) + 1 + 
		log10((double)(hdr->ScanChainsMaxLength())) + 1)));
	} else if (f == HF_VECTOR)
	    for (int v=w->patDisp.topVector; v <= bottomVector; v++)
		maxFieldLen = Max(maxFieldLen, w->patDisp.data->
	    	    	VectorVisFieldLength(v, w->patDisp.scanWrapMargin));
	else
	    for (int v=w->patDisp.topVector; v <= bottomVector; v++)
		maxFieldLen = Max(maxFieldLen,
			w->patDisp.data->FieldLength(v, HToPDField[f]));
	int sliderSize = Max(1, (w->patDisp.fieldBoundaries[f] -
		(f==0 ? 0 : w->patDisp.fieldBoundaries[f-1]) -
		2*w->patDisp.marginWidth) / max_width);
	int scrollPos = w->patDisp.hScrollPos[f];
	XtVaSetValues(w->patDisp.hScrollBars[f],
		XmNvalue, scrollPos,
		XmNsliderSize, sliderSize,
		XmNmaximum, Max(maxFieldLen, sliderSize + scrollPos),
     		XmNpageIncrement, 10, NULL);		// 32_to_64_porting
    }
}

/**
 Update the appearance of the vertical scroll bar to reflect the current
 widget parameters.  The algorithm for calculating scroll bar position uses
 relative positioning for stability in some situations, so it needs to know
 what position, "oldSBVec" and "oldSBLine", the scroll bar currently
 shows.  If stability is not important, these may be passed as -1.
*/
static void updateVScrollBarParams(PatDispWidget w, int oldSBVec,
	int oldSBLine)
{
  TR_DEBUG6( PATTERN_TOOL, BIT_27, 0, "updateVScrollBarParams(%X, oldvec=%d, oldline=%d ) domain[%d] nvec[%d], rows=%d, entry",
	     w, oldSBVec, oldSBLine, w->patDisp.data->GetDomainNumber(), w->patDisp.data->NVectors(), w->patDisp.rows );

    // If pattern is empty, default to:
    if (w->patDisp.data->NVectors() == 0) {
	XtVaSetValues(w->patDisp.vScrollBar, XmNvalue, 0,
		XmNsliderSize, w->patDisp.rows,
		XmNmaximum, w->patDisp.rows,
     		XmNpageIncrement, w->patDisp.rows, NULL);	// 32_to_64_porting
	return;
    }
    
    // To avoid scanning the entire pattern to find the exact number of
    // lines (we know the number of vectors, but there are full-width
    // comments, inline headers, and serial-scan data), scroll bar
    // positions and sizes must be estimated.  Reconciling the estimate
    // with reality, such that the scroll bars operate smoothly, yet come
    // in for a nice acurate landing at either end, is complicated.
    //
    // The vector index is a globally acurate estimate of the position, but
    // is worthless for local positioning, because, locally, large numbers
    // of lines can be associated with a single vector.  To damp out these
    // fluctuations, local scrolling is relative, but kept globally on
    // track, by averaging in a factor of BASE_REALITY_INDEX of the more
    // acurate, vector-based, position with each change in scroll bar
    // position.  At either end of the scroll bar, it becomes increasingly
    // more important to be true to the actual number of lines from the
    // end.  Near either end, there's a "zone of reality", which gradually
    // transitions to relative scrolling.
    
    // Predict the total number of lines in the pattern and the average
    // density in lines per vector
    int nPatLines = nLinesInPattern(w);
    int nVectors = w->patDisp.data->NVectors();
    double density = (double)nPatLines / nVectors;
    
    TR_DEBUG4( PATTERN_TOOL, BIT_27, 0, "updateVScrollBarParams() domain[%d] nPatLines %d, nVectors %d, density %g",
	       w->patDisp.data->GetDomainNumber(), nPatLines, nVectors, density );
    
    // Decide on slider size based upon the theoretical maximum number of
    // lines displayable
    int ascent = 0, descent = 0;
    int min_width = 0,  max_width = 0,theight = 0;
    GetTextExtents( w->patDisp.fontStruct, &ascent, &descent, 
                    &min_width, &max_width, &theight);

    int sliderSize = Max(1, (w->core.height - w->patDisp.topHeaderHeight -
	    2 * w->patDisp.marginHeight) / (theight));
    
    // Make a guess at the absolute line number by counting from the beginning
    // or last displayable vector and estimating when there are too many
    // lines to count.
    int topVector = w->patDisp.topVector;
    int topLine = w->patDisp.topVectorLine;
    int absLineNum = 0;
    if (topVector <= nVectors / 2) {
	int firstRealVector = 0, firstRealLine = 0, linesBefore = 0;
	PDCountBackwardNLines(w, SB_LOOKAROUND_DIST, topVector, topLine,
		&firstRealVector, &firstRealLine, &linesBefore);
	linesBefore += firstRealLine;

 	absLineNum = (int) (firstRealVector * density + linesBefore);
	TR_DEBUG4( PATTERN_TOOL, BIT_27, 0, "updateVScrollBarParams() firstRealVector=%d, linesBefore=%d, density=%g    1absLineNum=%d",
		   firstRealVector, linesBefore, density, absLineNum );
    } else {
	int lastRealVector = 0, lastRealLine = 0, linesAfter = 0;
	PDCountNLines(w, SB_LOOKAROUND_DIST, topVector, topLine,
		&lastRealVector, &lastRealLine, &linesAfter);
	linesAfter += nLinesInVector(w, lastRealVector) - lastRealLine;
	if (lastRealVector < nVectors - 1)
	  {
	    absLineNum = (int) ( nPatLines -
		    (nVectors - lastRealVector - 1) * density - linesAfter);
	TR_DEBUG1( PATTERN_TOOL, BIT_27, 0, "updateVScrollBarParams() 2absLineNum=%d",
		    absLineNum );
	  }
	else {
	    int lastTopVectorLine = 0;
	    int lastTopVector = getLastTopVector(w, &lastTopVectorLine);
	    int linesOnLastPage = countLines(w, lastTopVector,
		    lastTopVectorLine, nVectors, 0);
	    absLineNum = (nPatLines - linesAfter) +
		    (linesOnLastPage - sliderSize);
	    TR_DEBUG7( PATTERN_TOOL, BIT_27, 0, 
		       "updateVScrollBarParams() 3absLineNum=%d, nPatLines=%d, density=%g, linesAfter=%d, linesOnLastPage=%d, sliderSize=%d, lastTopVector=%d",
		       absLineNum, nPatLines, density, linesAfter, linesOnLastPage, sliderSize, lastTopVector);
	}
    }
 
    // Calculate the scroll-bar-relative position.  If scrolling wasn't done
    // via the scroll bar, the current top vector and top line will disagree
    // with oldSBVec and oldSBLine passed in by the caller, and the scroll
    // position (curSBValue) must first be adjusted as if the bar had been
    // moved there.  Also, correct for differences in density estimate between
    // when the scroll bar was last calibrated and the current estimate.
    int stabilize = oldSBVec != -1;
    int relLineNum = 0;
    if (stabilize) {
	int curSBValue = 1, curSBMax = 1;
	XtVaGetValues(w->patDisp.vScrollBar, XmNvalue, &curSBValue,
		XmNmaximum, &curSBMax, NULL);				// 32_to_64_porting
	if (abs (oldSBVec - topVector) < DENSITY_SAMPLE_SIZE/2) {
	  TR_DEBUG2( PATTERN_TOOL, BIT_27, 0, "updateVScrollBarParams() domain[%d] uncorrected curSBValue of %d", w->patDisp.data->GetDomainNumber(), curSBValue );
	  curSBValue += countLines(w, oldSBVec, oldSBLine, topVector,
		    topLine);
	  TR_DEBUG2( PATTERN_TOOL, BIT_27, 0, "updateVScrollBarParams() domain[%d] corrected %d", w->patDisp.data->GetDomainNumber(), curSBValue);
	    relLineNum = curSBMax == nPatLines ? curSBValue :
		    (int) ((double)curSBValue/curSBMax * nPatLines);
	} else
	    stabilize = False;
    }
    
    // Decide how "real" (absolute) to make the scroll bar position.  If we
    // know what the line number of the top line is for sure, or don't care
    // how jittery the scroll bar gets, choose a reality index of 100.  When
    // the best guess is estimated, and on transition to estimated values, the
    // best guess value is only averaged in, to nudge the bar toward sensible
    // values, but without making it unstable.
    const int TOTAL_REALITY_ZONE = SB_LOOKAROUND_DIST/2;
    int linesFromEnd = nPatLines - absLineNum;
    int realityIndex = 0;
    if (stabilize) {
	if (absLineNum < TOTAL_REALITY_ZONE ||
		linesFromEnd < TOTAL_REALITY_ZONE)
	    realityIndex = 100;
	else if (absLineNum < linesFromEnd &&
	    	absLineNum < SB_LOOKAROUND_DIST)
	    realityIndex = Max(BASE_REALITY_INDEX,
	    	    (SB_LOOKAROUND_DIST - absLineNum) * 100 /
	    	    (SB_LOOKAROUND_DIST - TOTAL_REALITY_ZONE));
	else if (linesFromEnd < SB_LOOKAROUND_DIST)
	    realityIndex = Max(BASE_REALITY_INDEX,
	    	    (SB_LOOKAROUND_DIST - linesFromEnd) * 100 /
	    	    (SB_LOOKAROUND_DIST - TOTAL_REALITY_ZONE));
	else
	    realityIndex = BASE_REALITY_INDEX;
	TR_DEBUG5( PATTERN_TOOL, BIT_27, 0, "updateVScrollBarParams() nPatLines=%d stablize=%s, realityIndex = %d absLineNum = %d, linesFromEnd %d",
		   nPatLines,  stabilize?"T":"f", realityIndex,absLineNum,linesFromEnd);
    }
    
    // Calculate the new scroll bar value taking in to account the current
    // scroll bar position, if scroll-bar stability is more important than
    // accuracy.
    int newSBValue = !stabilize ? absLineNum :
	    (int) (((double)absLineNum * realityIndex +
	    (double)relLineNum * (100 - realityIndex)) / 100);

    // Set the scroll bar maximum and position and slider size
    TR_DEBUG6( PATTERN_TOOL, BIT_27, 0, "updateVScrollBarParams() domain[%d] render sb value=%d, slider=%d, page=%d, max=%d, npl=%d",
	       w->patDisp.data->GetDomainNumber(), newSBValue,  sliderSize, Max(1, sliderSize-1), Max(nPatLines+1, sliderSize + newSBValue), nPatLines );
    XtVaSetValues(w->patDisp.vScrollBar, XmNvalue, newSBValue,
	    XmNsliderSize, sliderSize,
	    XmNmaximum, Max(nPatLines + 1, sliderSize + newSBValue),
     	    XmNpageIncrement, Max(1, sliderSize - 1), NULL);		// 32_to_64_porting
    
    // Remember the last scroll bar value
    w->patDisp.estLineNum = newSBValue;
}

static void setFieldBoundaries(PatDispWidget w)
{
    int ascent = 0, descent = 0;
    int min_width = 0, max_width = 0, theight = 0;
    GetTextExtents(w->patDisp.fontStruct, &ascent, &descent, 
                   &min_width, &max_width, &theight);

    int width = 0;
    for (int i=0; i<N_PAT_HORIZ_FIELDS; i++) {
	width += w->patDisp.columns[i] == 0 ? 0 : w->patDisp.columns[i] *
	    	max_width + w->patDisp.marginWidth * 2;
    	w->patDisp.fieldBoundaries[i] = width;
    }
}

static void updateScrollBarLocations(PatDispWidget w)
{
    int left = 0, right = 0;
    for (int i=0; i<N_PAT_HORIZ_FIELDS; i++) {
	if (PDHiddenField(w, i)) {
	    XtUnmanageChild(w->patDisp.hScrollBars[i]);
	} else {
	    left = (i == 0 ? 0 : w->patDisp.fieldBoundaries[i-1]);
	    right = w->patDisp.fieldBoundaries[i];
	    XtManageChild(w->patDisp.hScrollBars[i]);
	    XtVaSetValues(w->patDisp.hScrollBars[i],
		    XmNleftOffset, left,
		    XmNwidth, right - left + 1, NULL);		// 32_to_64_porting
	}
    }
}

/**
 When something can change the maximum height of the permanent header
 displayed at the top of the pattern, call this to check and make the 
 adjustment if necessary.  If height changed, return True.  Optional
 parameter requestedHeight can be used to force a height change
*/
int PDUpdateTopHeaderHeight(PatDispWidget w, int redisplayOnChange,
	int requestedHeight)
{
    // Find the height of the tallest header in the pattern
    int hdrTitleascent = 0, hdrTitledescent = 0;
    int hdrTitle_min_width = 0, hdrTitle_max_width = 0, hdrTitletheight = 0;
    GetTextExtents( w->patDisp.hdrTitleFont, &hdrTitleascent, 
                    &hdrTitledescent, &hdrTitle_min_width, &hdrTitle_max_width,
                    &hdrTitletheight);

    int minHeight = hdrTitleascent + hdrTitledescent + 2*w->patDisp.marginHeight + 1;

    int hdrSignalascent = 0, hdrSignaldescent = 0;
    int hdrSignal_min_width = 0, hdrSignal_max_width = 0, hdrSignaltheight = 0;
    GetTextExtents( w->patDisp.hdrSignalFont, &hdrSignalascent, 
                    &hdrSignaldescent, &hdrSignal_min_width, &hdrSignal_max_width, 
                    &hdrSignaltheight);

    // Added UDIG, this is just great, we have to know more and more about the
    // state of the pattern, vectors and headers just to make things work right.
    HeaderData *hdr = w->patDisp.data->GetHeaderData(
		    w->patDisp.data->GetSignalHeaderID(w->patDisp.topVector));

    TR_DEBUG10( PATTERN_TOOL, BIT_27, 0, "PDUpdateTopHeaderHeight (%X,%d,%d) domain[%d] hdr=%p maxhh=%d,mh=%d,shs=%d == %d  ctth=%d",
  	       w, redisplayOnChange, requestedHeight, 
		w->patDisp.data->GetDomainNumber(), hdr,
	       w->patDisp.data->MaxHeaderHeight(), w->patDisp.marginHeight, hdrSignaltheight,
	       ( w->patDisp.data->MaxHeaderHeight() * hdrSignaltheight + 2*w->patDisp.marginHeight + 1), w->patDisp.topHeaderHeight );

    // Find the new height based on the drag request, or on the minimum
    // height if not doing a drag.
    // 
    // 116590 AE 12-12-07 - removed max height limit
    //
    int newHeight = 0;
    if (requestedHeight == -1) {
      int stupid_ht = 0;  //UDIG this is here to resolve an order of operation "bug" ?
      if (hdr && hdr->IsScanHeader()) // if scan...
	stupid_ht = w->patDisp.data->MaxHeaderHeight() * (hdrSignaltheight + w->patDisp.marginHeight )
	  +  w->patDisp.marginHeight + 1;
      else // if non-scan  
	stupid_ht = w->patDisp.data->MaxHeaderHeight() * hdrSignaltheight
	  + 2*w->patDisp.marginHeight + 1;
      newHeight = Max(minHeight,stupid_ht);
    } else {
      newHeight = Max(minHeight, requestedHeight);
    }
    
    // Header height has changed, update and redraw
    if (w->patDisp.topHeaderHeight == newHeight)
	return False;
    w->patDisp.topHeaderHeight = newHeight;
    if (redisplayOnChange)
    	redisplay(w, NULL, NULL);
    return True;
}

/**
 Event handler for recording current visibility of the widget.  This
 information is used for choosing the scrolling methodology for optimal
 performance, if the window is partially obscured, XCopyArea may not work.
*/
static void visibilityEH(Widget w, XtPointer, XEvent *event,
	Boolean *)
{
    ((PatDispWidget)w)->patDisp.visibility = ((XVisibilityEvent *)event)->state;
}

/**
 Count "nLines" forward or backward from fromVector, returning the
 result in "toVector" and "toLine".  If the count would put the position
 before the first vector or after the last, returns the actual number
 of lines traversed in "actualLines"
*/
void PDCountNLines(PatDispWidget w, int nLines, int fromVector,
	int fromLine, int *toVector, int *toLine, int *actualLines)
{
    
    // Count backward
    if (nLines < 0) {
	PDCountBackwardNLines(w, -nLines, fromVector, fromLine, toVector,
		toLine, actualLines);
	if (actualLines != NULL)
    	    *actualLines = -*actualLines;
	return;
    }
    
    // Count forward
    int linesLeft = nLines + fromLine;
    for (int v=fromVector; v < w->patDisp.data->NVectors(); v++) {
	int linesInVec = nLinesInVector(w, v);
	if (linesLeft < linesInVec) {
	    *toVector = v;
	    *toLine = linesLeft;
	    if (actualLines != NULL)
	    	*actualLines = nLines;
	    return;
	}
	linesLeft -= linesInVec;
    }
    *toVector = w->patDisp.data->NVectors()-1;
    *toLine = nLinesInVector(w, w->patDisp.data->NVectors()-1)-1;
    if (actualLines != NULL)
    	*actualLines = nLines - linesLeft - 1; // back up one from end
}

/**
 Count "nLines" backward from fromVector, returning the result in
 "toVector" and "toLine".  If the count would put the position before
 the first vector or after the last, returns the actual number of lines
 traversed in "actualLines"
*/
void PDCountBackwardNLines(PatDispWidget w, int nLines, int fromVector,
	int fromLine, int *toVector, int *toLine, int *actualLines)
{
    int linesLeft = nLines + nLinesInVector(w, fromVector) - fromLine;
    for (int v=fromVector; v >= 0; v--) {
	int linesInVec = nLinesInVector(w, v);
	if (linesLeft <= linesInVec) {
	    *toVector = v;
	    *toLine = nLinesInVector(w, v) - linesLeft;
	    if (actualLines != NULL)
	    	*actualLines = nLines;
	    return;
	}
	linesLeft -= linesInVec;
    }
    *toVector = 0;
    *toLine = 0;
    if (actualLines != NULL)
	*actualLines = nLines - linesLeft;
    return;
}
    
/**  Count the number of lines between two positions (vector/line pairs)
*/
static int countLines(const PatDispWidget w, int fromVector, int fromLine,
	int toVector, int toLine)
{
    // Change parameter order if from > to
    int temp = 0, swapped = False;
    if (fromVector == toVector) {
	if (fromLine > toLine) {
	    temp = toLine;
	    toLine = fromLine;
	    fromLine = temp;
	    swapped = True;
	}
    } else if (fromVector > toVector) {
	temp = toVector;
	toVector = fromVector;
	fromVector = temp;
	temp = toLine;
	toLine = fromLine;
	fromLine = temp;
	swapped = True;
    }
    
    // Count the lines
    int nLines = -fromLine;
    for (int v=fromVector; v<w->patDisp.data->NVectors() && v<toVector; v++)
	nLines += nLinesInVector(w, v);
    nLines += toLine;
    return swapped ? -nLines : nLines;
}

/** Count the number of newlines in a null terminated string between
 positions fromPos and toPos
*/
static int countLinesBetween(const char *string, int fromPos, int toPos)
{
    int lines = 0;
    const char *c=string;
    for (int i=0; *c !='\0' && i < toPos; c++, i++)
	if (*c == '\n' && i >= fromPos)
	    lines++;
    return lines;
}

/**
 Find the last line of the pattern which will fit completely in the
 current window.  This value is cached in the widget data structure, and
 invalidated by routines which modify the pattern contents or the window
 size.  This calculation is expensive, so don't call this if not needed.
*/
static int getLastTopVector(PatDispWidget w, int *lastTopVectorLine)
{
  TR_DEBUG2( PATTERN_TOOL, BIT_29, 0, "getLastTopVector() domain[%d] lastTopVector=%d", w->patDisp.data->GetDomainNumber(), w->patDisp.lastTopVector );
    if (w->patDisp.lastTopVector == -1) {
	int lastVector = w->patDisp.data->NVectors() - 1;
	PDFitLineAtBottom(w, lastVector, nLinesInVector(w, lastVector),
		&w->patDisp.lastTopVector, &w->patDisp.lastTopVectorLine);
    }
    *lastTopVectorLine = w->patDisp.lastTopVectorLine;
    return w->patDisp.lastTopVector;
}
    
/** Returns True if field is a full-width comment
 */
static inline int isCommentField(int field)
{
    return field == PDFV_COMMENT_BEFORE || field == PDFV_COMMENT_AFTER;
}

static inline int nCharsInField(PatDispWidget w, int field)
{
    int ascent = 0, descent = 0;
    int min_width = 0, max_width = 0, theight = 0;
    GetTextExtents( w->patDisp.fontStruct, &ascent, &descent, 
                    &min_width, &max_width, &theight);

    int leftX = (field == 0 ? 0 : w->patDisp.fieldBoundaries[field-1]+1);
    return (w->patDisp.fieldBoundaries[field] - leftX -
	    2 * w->patDisp.marginWidth) / min_width;
}

/** Returns a guess at the total number of lines in the pattern.  Returns
 a correct count if the number of vectors in the pattern is below
 DENSITY_SAMPLE_SIZE, otherwise an estimated count.
*/
static int nLinesInPattern(PatDispWidget w)
{
    // Use the cached value if possible
    if (w->patDisp.lineCountCacheValid) {
      TR_DEBUG2( PATTERN_TOOL, BIT_27, 0, "nLinesInPattern()1 domain[%d] returns cached %d", w->patDisp.data->GetDomainNumber(), w->patDisp.cachedLineCount );
      return w->patDisp.cachedLineCount;
    }
    
    // Sample DENSITY_SAMPLE_SIZE vectors randomly throughout the pattern to
    // make a guess at the average line density in lines per vector
    int nVectors = w->patDisp.data->NVectors();
    TR_DEBUG4( PATTERN_TOOL, BIT_29, 0, "nLinesInPattern()2 domain[%d]  nVectors=%d,  DENSITY_SAMPLE_SIZE=%d valid= %d",
	       w->patDisp.data->GetDomainNumber(), nVectors, DENSITY_SAMPLE_SIZE, w->patDisp.lineCountCacheValid );
    if (DENSITY_SAMPLE_SIZE >= nVectors) {
	int nLines = 0;
	for (int v=0; v<nVectors; v++)
	    nLines += nLinesInVector(w, v);
	w->patDisp.cachedLineCount = nLines;
	w->patDisp.lineCountCacheValid = TRUE;
	TR_DEBUG3( PATTERN_TOOL, BIT_29, 0, "nLinesInPattern()3 domain[%d] returns guess %d valid = %d",
		   w->patDisp.data->GetDomainNumber(), w->patDisp.cachedLineCount, w->patDisp.lineCountCacheValid );

	return w->patDisp.cachedLineCount;
    }
    int miniSampleSize = DENSITY_SAMPLE_SIZE / 3;
    int nLines = 0;
    int nSampledVectors = 0;
    int v = 0;
    for (v=0; v<miniSampleSize; v++) {
	nLines += nLinesInVector(w, v);
	nSampledVectors++;
    }
    TR_DEBUG4( PATTERN_TOOL, BIT_29, 0, "nLinesInPattern()4 domain[%d]  nSampledVectors = %d, mss=%d, lines=%d",
	       w->patDisp.data->GetDomainNumber(), nSampledVectors,miniSampleSize, nLines);

    int midSampleStart = nVectors/2-miniSampleSize/2;
    int midSampleEnd = midSampleStart + miniSampleSize;
    for (v=midSampleStart; v<midSampleEnd; v++) {
	nLines += nLinesInVector(w, v);
	nSampledVectors++;
    }

    TR_DEBUG4( PATTERN_TOOL, BIT_29, 0, "nLinesInPattern()5 domain[%d]  nSampledVectors = %d, mss=%d, lines=%d",
	       w->patDisp.data->GetDomainNumber(), nSampledVectors,miniSampleSize, nLines);
    for (v=nVectors-miniSampleSize; v<nVectors; v++) {
	nLines += nLinesInVector(w, v);
	nSampledVectors++;
    }

    TR_DEBUG5( PATTERN_TOOL, BIT_29, 0, "nLinesInPattern()6 domain[%d] nSampledVectors = %d, mss=%d, lines=%d, nVectors=%d",
 	      w->patDisp.data->GetDomainNumber(), nSampledVectors, miniSampleSize, nLines, nVectors);
    
    w->patDisp.cachedLineCount = (int) (nVectors * (((double)nLines)/nSampledVectors));
    w->patDisp.lineCountCacheValid = TRUE;
    TR_DEBUG3( PATTERN_TOOL, BIT_29, 0, "nLinesInPattern()7 domain[%d] returns computed %d valid = %d",
	       w->patDisp.data->GetDomainNumber(), w->patDisp.cachedLineCount, w->patDisp.lineCountCacheValid );
    return w->patDisp.cachedLineCount;
}

/**
 Cached version of patData->NLinesInVector.  Caching provides more than
 a factor of 2 improvement in scrolling speed for an SB_LOOKAROUND_DIST
 of 400.  It is very important to invalidate the cache when any changes
 are made which affect vector height.
*/
static int nLinesInVector(PatDispWidget w, int vector)
{
    // If the cache is currently invalid, initialize it to put vector
    // aproximately in the center
    unsigned char *cache = w->patDisp.lineHeightCache;
    if (!w->patDisp.lhCacheValid) {
 	int start = Max(0, vector - LH_CACHE_SIZE/2);
	int end = start + LH_CACHE_SIZE;
	for (int i=0; i<LH_CACHE_SIZE; i++)
	    cache[i] = 0;
	w->patDisp.lhCacheValid = True;
	w->patDisp.lhCacheStart = start;
	w->patDisp.lhCacheEnd = end;
	TR_DEBUG5( PATTERN_TOOL, BIT_27, 0, "nLinesInVector(%d)1 domain[%d] cache was invalid, initializing %d..%d, %d",
		   vector, w->patDisp.data->GetDomainNumber(), start,end, LH_CACHE_SIZE );
    }
    
    // If the cache doesn't cover the requested vector, shift the contents
    // so it includes the requested vector
    int cacheStart = w->patDisp.lhCacheStart;
    int cacheEnd = w->patDisp.lhCacheEnd;
    if (vector < cacheStart || vector >= cacheEnd) {
	int newStart = (vector >= cacheEnd) ?
		vector - LH_CACHE_SIZE + 1 : vector;
	int newEnd = newStart + LH_CACHE_SIZE;
// spammy	TR_DEBUG6( PATTERN_TOOL, BIT_27, 0, "nLinesInVector(%d)2 cache out of range (v=%d, start=%d, end=%d), shifting to %d - %d", 
// 		   vector, vector, cacheStart, cacheEnd, newStart, newEnd);
	int overlapStart = Max(newStart, cacheStart);
	int overlapEnd = Min(newEnd, cacheEnd);
//  spammy	TR_DEBUG4( PATTERN_TOOL, BIT_27, 0, "nLinesInVector(%d)3  memmove(%d, %d, %d)",  vector, overlapStart-newStart,
//    		overlapStart-cacheStart, overlapEnd - overlapStart);
	if (overlapStart < overlapEnd) {
	    memmove(&cache[overlapStart-newStart],
		    &cache[overlapStart-cacheStart], overlapEnd - overlapStart);
	    int i = 0;
	    for (i=0; i < overlapStart-newStart; i++)
		cache[i] = 0;
	    for (i=overlapEnd-newStart; i<LH_CACHE_SIZE; i++)
		cache[i] = 0;
	} else
	    for (int i=0; i<LH_CACHE_SIZE; i++)
		cache[i] = 0;
	w->patDisp.lhCacheValid = True;
	w->patDisp.lhCacheStart = newStart;
	w->patDisp.lhCacheEnd = newEnd;
    }
	
    // Lookup the cached height for the requested vector
    int cachedHeight = cache[vector - w->patDisp.lhCacheStart];
    
    // If the value was not computed yet, compute it, cache it, and return
    // the result
    if (cachedHeight == 0) {
	int height = w->patDisp.data->NLinesInVector(vector,
		w->patDisp.inlineHeaders, w->patDisp.scanWrapMargin);
	// spammy	TR_DEBUG2( PATTERN_TOOL, BIT_27, 0, "nLinesInVector(%d)4 * return=%d", vector,height ); 
	cache[vector - w->patDisp.lhCacheStart] = height >= 255 ? 255 : height;
 	return height;
    }
    
    // If the height was out of range for an unsigned char, re-compute and
    // return the computed value
    if (cachedHeight == 255) {
	TR_DEBUG1( PATTERN_TOOL, BIT_27, 0, "nLinesInVector(%d)5 > 255, re-fetching", vector);
	return w->patDisp.data->NLinesInVector(vector,
		w->patDisp.inlineHeaders, w->patDisp.scanWrapMargin);
    }
    
    // Return the cached height
    TR_DEBUG3( PATTERN_TOOL, BIT_27, 0, "nLinesInVector(%d)6 domain[%d] cachedHeight=%d", vector, w->patDisp.data->GetDomainNumber(), cachedHeight ); 
    return cachedHeight;
}

static int endOfLine(const char *string, int pos)
{
    int i = 0;
    for (i=pos; string[i] != '\0'; i++)
	if (string[i] == '\n')
	    return i;
    return i;
}
