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
//    kept intact (at least as long as I am maintaining it).
//
//    1) Variable names
//       * Global variables, including (static) module globals, begin with
//	   a capital letter
//	 * Member variables begin with m_
//	 * Local variables begin with a lowercase letter
//	 * Constants are all-caps
//
//    2) Function names
//	 * Global functions and public member functions begin with a capital
//	   letter
//	 * module-local functions and private and protected member functions
//  	   begin with a lowercase letter
//
//    3) Comments
//       * Normal (//-style) comments apply to contiguous (no empty lines)
//	   code or complete code block below them
//	 * Floating comments (no-contiguous code) apply generally to more
//	   than the first commented code section below them
//	 * Extended comments (blank // comment lines before and after) apply
//	   to entire routine or line groups until next extended comment
//
// The spreadsheet widget is split across several files.  This file contains
// the central (initialization, widget methods, responding to events,
// resource settings, etc.) parts of the widget, and the code for controlling
// attached widgets (scroll bars, and text entry field).  Also contains (for
// the moment, at least) the convenience routines SHStrDup and SHPostPopup.
//
//
#include <stdio.h>
#include <stdlib.h>
#include <Xm/XmP.h>
#include <Xm/PrimitiveP.h>
#include <Xm/DrawP.h>
#include <Xm/Text.h>
#include <Xm/TextF.h>
#include <Xm/RowColumn.h> // For SHPostPopup
#include "spreadsheetP.hxx"

#if __GNUC__ >= 3
// The gcc 3.4.6 compiler is smart enough to realize that we are doing math on
// a NULL pointer in the standard macro.  It then throws a warning.  If we use
// any other address it leaves us alone.  This is nearly identical to the one
// in /usr/X11R6/include/X11/Intrinsic.h.

#undef XtOffset
#define XtOffset(p_type,field) \
	((Cardinal) (((char *) (&(((p_type)1)->field))) - ((char *) 1)))
#endif

static void defaultToBackground(Widget w, int, XrmValue *value);
static void defaultHeadContrast(Widget w, int, XrmValue *value);
static void defaultHeadTopShad(Widget w, int, XrmValue *value);
static void defaultHeadBottomShad(Widget w, int, XrmValue *value);
static void defaultControlTopShad(Widget w, int, XrmValue *value);
static void defaultControlBottomShad(Widget w, int, XrmValue *value);
static void defaultControlContrast(Widget w, int, XrmValue *value);
inline int max(int a, int b) { return a >= b ? a : b; }
inline int min(int a, int b) { return a <= b ? a : b; }

// For generating numbers to be used to identify members of a multi-cell
// operation in SetCellText.
int _SpreadsheetRec::M_nextMultiCellID = 1;

static char defaultTranslations[] =
     "Shift<Btn1Down>: extend_start()\n\
     Ctrl<Btn1Down>: process_ctrl_btn1()\n\
     <Btn1Down>: grab_focus()\n\
     Button1<MotionNotify>: drag_adjust()\n\
     <Btn1Up>: drag_end()\n\
     <Btn2Down>: begin_row_col_drag()\n\
     Button2<MotionNotify>: drag_adjust()\n\
     Shift <Btn2Up>: move_to()\n\
     <Btn2Up>: copy_to_or_end_drag()\n\
     <Btn3Down>: post_bg_menu()\n\
     <BtnDown>: graphics_mouse_event()\n\
     <BtnUp>: graphics_mouse_event()\n\
     Button2<MotionNotify>: graphics_mouse_event()\n\
     Button3<MotionNotify>: graphics_mouse_event()\n\
     <KeyPress>osfCancel: process_cancel()\n\
     Shift Ctrl<KeyPress>osfLeft: backward_word(\"extend\")\n\
     Ctrl<KeyPress>osfLeft: backward_word()\n\
     Shift<KeyPress>osfLeft: process_left(\"extend\")\n\
     <KeyPress>osfLeft: process_left()\n\
     Shift Ctrl<KeyPress>osfRight: forward_word(\"extend\")\n\
     Ctrl<KeyPress>osfRight: forward_word()\n\
     Shift<KeyPress>osfRight: process_right(\"extend\")\n\
     <KeyPress>osfRight: process_right()\n\
     Shift<KeyPress>osfUp: process_up(\"extend\")\n\
     <KeyPress>osfUp: process_up()\n\
     Shift<KeyPress>osfDown: process_down(\"extend\")\n\
     <KeyPress>osfDown: process_down()\n\
     Shift<KeyPress>Return: process_return(\"reverse\")\n\
     <KeyPress>Return: process_return()\n\
     Shift<KeyPress>osfActivate: process_return(\"reverse\")\n\
     <KeyPress>osfActivate: process_return()\n\
     Shift<KeyPress>KP_Enter: process_return(\"reverse\")\n\
     <KeyPress>KP_Enter: process_return()\n\
     Shift<KeyPress>Tab: process_tab(\"reverse\")\n\
     <KeyPress>Tab: process_tab()\n\
     Ctrl<KeyPress>osfBackSpace: delete_previous_word()\n\
     <KeyPress>osfBackSpace: delete_previous_character()\n\
     Ctrl<KeyPress>osfDelete: delete_to_end_of_line()\n\
     Shift<KeyPress>osfDelete: cut_clipboard()\n\
     <KeyPress>osfDelete: delete_next_character()\n\
     Shift Ctrl<KeyPress>osfBeginLine: cell_start_or_top_cell(\"extend\")\n\
     Ctrl<KeyPress>osfBeginLine: cell_start_or_top_cell()\n\
     Shift<KeyPress>osfBeginLine: bol_or_left_cell(\"extend\")\n\
     <KeyPress>osfBeginLine: bol_or_left_cell()\n\
     Shift Ctrl<KeyPress>osfEndLine: cell_end_or_bottom_cell(\"extend\")\n\
     Ctrl<KeyPress>osfEndLine: cell_end_or_bottom_cell(()\n\
     Shift<KeyPress>osfEndLine: eol_or_right_cell(\"extend\")\n\
     <KeyPress>osfEndLine: eol_or_right_cell()\n\
     Ctrl Shift<KeyPress>osfPageUp: page_left(\"extend\")\n\
     Ctrl <KeyPress>osfPageUp: page_left()\n\
     Ctrl Shift<KeyPress>osfPageDown: page_right(\"extend\")\n\
     Ctrl <KeyPress>osfPageDown: page_right()\n\
     Shift<KeyPress>osfPageUp: page_up(\"extend\")\n\
     <KeyPress>osfPageUp: page_up()\n\
     Shift<KeyPress>osfPageDown: page_down(\"extend\")\n\
     <KeyPress>osfPageDown: page_down()\n\
     Ctrl~Alt~Meta<KeyPress>u: delete_to_start_of_line()\n\
     Ctrl~Meta~Alt<KeyPress>slash: select_all()\n\
     Ctrl~Meta~Alt<KeyPress>backslash: deselect_all()\n\
     Shift<KeyPress>osfInsert: paste_clipboard()\n\
     Ctrl<KeyPress>osfInsert: copy_clipboard()\n\
     <KeyPress>osfCut: cut_clipboard()\n\
     <KeyPress>osfCopy: copy_clipboard()\n\
     <KeyPress>osfPaste: paste_clipboard()\n\
     Ctrl~Alt~Meta<KeyPress>v: paste_clipboard()\n\
     Ctrl~Alt~Meta<KeyPress>c: copy_clipboard()\n\
     Ctrl~Alt~Meta<KeyPress>x: cut_clipboard()\n\
     Ctrl Shift<KeyPress>z: redo()\n\
     Ctrl<KeyPress>z: undo()\n\
     Alt <KeyPress>w: show_hidden()\n\
     Meta <KeyPress>w: show_hidden()\n\
     Alt <KeyPress>x: hide()\n\
     Meta <KeyPress>x: hide()\n\
     Ctrl <KeyPress>=: zoom_in()\n\
     Ctrl <KeyPress>-: zoom_out()\n\
     <KeyPress>F2: activate_edit()\n\
     Ctrl <KeyPress> : activate_cell()\n\
     <KeyPress>: self_insert()\n\
     <KeyRelease>: graphics_key_event()\n\
     <FocusIn>: focusIn()\n\
     <FocusOut>: focusOut()\n";

// Action list.  Actions are defined in actions.cxx
const int SH_N_ACTIONS = 52;
XtActionsRec SHActionsList[SH_N_ACTIONS] = {
    {(String)"grab_focus", _SpreadsheetRec::grabFocusAP},
    {(String)"focusOut", _SpreadsheetRec::focusOutAP},
    {(String)"focusIn", _SpreadsheetRec::focusInAP},
    {(String)"self_insert", _SpreadsheetRec::selfInsertAP},
    {(String)"drag_adjust", _SpreadsheetRec::dragAdjustAP},
    {(String)"drag_end", _SpreadsheetRec::dragEndAP},
    {(String)"process_cancel", _SpreadsheetRec::processCancelAP},
    {(String)"delete_previous_character", _SpreadsheetRec::deletePreviousCharacterAP},
    {(String)"delete_next_character", _SpreadsheetRec::deleteNextCharacterAP},
    {(String)"process_left", _SpreadsheetRec::processLeftAP},
    {(String)"process_right", _SpreadsheetRec::processRightAP},
    {(String)"process_up", _SpreadsheetRec::processUpAP},
    {(String)"process_down", _SpreadsheetRec::processDownAP},
    {(String)"extend_start", _SpreadsheetRec::extendStartAP},
    {(String)"process_ctrl_btn1", _SpreadsheetRec::processCtrlBtn1AP},
    {(String)"paste_clipboard", _SpreadsheetRec::pasteClipboardAP},
    {(String)"copy_clipboard", _SpreadsheetRec::copyClipboardAP},
    {(String)"cut_clipboard", _SpreadsheetRec::cutClipboardAP},
    {(String)"begin_row_col_drag", _SpreadsheetRec::beginRowColDragAP},
    {(String)"copy_to_or_end_drag", _SpreadsheetRec::copyToOrEndDragAP},
    {(String)"end_drag_move", _SpreadsheetRec::endDragMoveAP},
    {(String)"copy_to", _SpreadsheetRec::copyToAP},
    {(String)"move_to", _SpreadsheetRec::moveToAP},
    {(String)"graphics_mouse_event", _SpreadsheetRec::graphicsMouseEventAP},
    {(String)"graphics_key_event", _SpreadsheetRec::graphicsKeyEventAP},
    {(String)"process_return", _SpreadsheetRec::processReturnAP},
    {(String)"process_tab", _SpreadsheetRec::processTabAP},
    {(String)"hide", _SpreadsheetRec::hideAP},
    {(String)"show_hidden", _SpreadsheetRec::showHiddenAP},
    {(String)"delete_previous_word", _SpreadsheetRec::deletePreviousWordAP},
    {(String)"delete_to_start_of_line", _SpreadsheetRec::deleteToStartOfLineAP},
    {(String)"delete_to_end_of_line", _SpreadsheetRec::deleteToEndOfLineAP},
    {(String)"forward_word", _SpreadsheetRec::forwardWordAP},
    {(String)"backward_word", _SpreadsheetRec::backwardWordAP},
    {(String)"bol_or_left_cell", _SpreadsheetRec::bolOrLeftCellAP},
    {(String)"eol_or_right_cell", _SpreadsheetRec::eolOrRightCellAP},
    {(String)"cell_start_or_top_cell", _SpreadsheetRec::cellStartOrTopCellAP},
    {(String)"cell_end_or_bottom_cell", _SpreadsheetRec::cellEndOrBottomCellAP},
    {(String)"page_left", _SpreadsheetRec::pageLeftAP},
    {(String)"page_right", _SpreadsheetRec::pageRightAP},
    {(String)"page_up", _SpreadsheetRec::pageUpAP},
    {(String)"page_down", _SpreadsheetRec::pageDownAP},
    {(String)"select_all", _SpreadsheetRec::selectAllAP},
    {(String)"deselect_all", _SpreadsheetRec::deselectAllAP},
    {(String)"insert_string", _SpreadsheetRec::insertStringAP},
    {(String)"post_bg_menu", _SpreadsheetRec::postBGMenuAP},
    {(String)"zoom_in", _SpreadsheetRec::zoomInAP},
    {(String)"zoom_out", _SpreadsheetRec::zoomOutAP},
    {(String)"activate_cell", _SpreadsheetRec::activateCellAP},
    {(String)"activate_edit", _SpreadsheetRec::activateEditModeAP},
    {(String)"undo", _SpreadsheetRec::undoAP},
    {(String)"redo", _SpreadsheetRec::redoAP},
};

static XtResource resources[] = {
    {XmNhighlightThickness, XmCHighlightThickness, XmRDimension,
     sizeof(Dimension), XtOffset(SpreadsheetWidget,
      primitive.highlight_thickness), XmRString, (void *)"1"},
    {XmNshadowThickness, XmCShadowThickness, XmRDimension, sizeof(Dimension),
      XtOffset(SpreadsheetWidget, primitive.shadow_thickness), XmRString, (void *)"2"},
    {(String)spreadsheetNbackgroundColor, (String)spreadsheetCBackgroundColor, XmRPixel,
      sizeof(Pixel), XtOffset(SpreadsheetWidget, m_background),
      XmRString, (void *)"#e5e5e5e5e5e5"}, // Note name change (for Xdefaults dialog)
    {(String)spreadsheetNforegroundColor, (String)spreadsheetCForegroundColor, XmRPixel,
      sizeof(Pixel), XtOffset(SpreadsheetWidget, primitive.foreground),
      XmRString, (void *)"black"},// Note name change (for Xdefaults dialog)
    {(String)spreadsheetNgridColor, (String)spreadsheetCGridColor, XmRPixel, sizeof(Pixel),
      XtOffset(SpreadsheetWidget, m_gridPixel), XmRString, (void *)"gray60"},
    {(String)spreadsheetNseparatorColor, (String)spreadsheetCSeparatorColor, XmRPixel,
      sizeof(Pixel), XtOffset(SpreadsheetWidget, m_separatorPixel),
      XmRString, (void *)"black"},
    {(String)spreadsheetNheadingBackground, (String)spreadsheetCHeadingBackground , XmRPixel,
      sizeof(Pixel), XtOffset(SpreadsheetWidget, m_headingBGPixel), XtRCallProc,
      (XtPointer)defaultToBackground},
    {(String)spreadsheetNheadingForeground, (String)spreadsheetCHeadingForeground , XmRPixel,
      sizeof(Pixel), XtOffset(SpreadsheetWidget, m_headingFGPixel), XtRCallProc,
      (XtPointer)defaultHeadContrast},
    {(String)spreadsheetNheadingTopShadowColor, (String)spreadsheetCHeadingTopShadowColor,
      XmRPixel, sizeof(Pixel), XtOffset(SpreadsheetWidget, m_headTopShadPixel),
      XtRCallProc, (XtPointer)defaultHeadTopShad},
    {(String)spreadsheetNheadingBottomShadowColor, (String)spreadsheetCHeadingBottomShadowColor,
      XmRPixel, sizeof(Pixel), XtOffset(SpreadsheetWidget, m_headBottomShadPixel),
      XtRCallProc, (XtPointer)defaultHeadBottomShad},
    {(String)spreadsheetNborderMarkColor, (String)spreadsheetCBorderMarkColor,
      XmRPixel, sizeof(Pixel), XtOffset(SpreadsheetWidget, m_borderMarkPixel),
      XmRString, (void *)"#1e90ff"/* DodgerBlue */},
    {(String)spreadsheetNmarker1Color, (String)spreadsheetCMarker1Color, XmRPixel,
      sizeof(Pixel), XtOffset(SpreadsheetWidget, m_marker1Pixel),
      XmRString, (void *)"red"},
    {(String)spreadsheetNmarker2Color, (String)spreadsheetCMarker2Color, XmRPixel,
      sizeof(Pixel), XtOffset(SpreadsheetWidget, m_marker2Pixel),
      XmRString, (void *)"black"},
    {(String)spreadsheetNcontrolColor, (String)spreadsheetCControlColor, XmRPixel,
      sizeof(Pixel), XtOffset(SpreadsheetWidget, m_controlPixel),
      XtRCallProc, (XtPointer)defaultToBackground},
    {(String)spreadsheetNcontrolFGColor, (String)spreadsheetCControlFGColor, XmRPixel,
      sizeof(Pixel), XtOffset(SpreadsheetWidget, m_controlFGPixel),
      XtRCallProc, (XtPointer)defaultControlContrast},
    {(String)spreadsheetNcontrolTopShadowColor, (String)spreadsheetCControlTopShadowColor,
      XmRPixel, sizeof(Pixel), XtOffset(SpreadsheetWidget,
      m_controlTopShadPixel), XtRCallProc, (XtPointer)defaultControlTopShad},
    {(String)spreadsheetNcontrolBottomShadowColor, (String)spreadsheetCControlBottomShadowColor,
      XmRPixel, sizeof(Pixel), XtOffset(SpreadsheetWidget,
      m_controlBottomShadPixel), XtRCallProc, (XtPointer)defaultControlBottomShad},
    {(String)spreadsheetNinterface, (String)spreadsheetCInterface, XtRPointer,
      sizeof(XtPointer), XtOffset(SpreadsheetWidget, m_io), XmRPointer, NULL},
    {(String)spreadsheetNplainFont, (String)spreadsheetCPlainFont, XmRFontStruct,
      sizeof(XFontStruct *), XtOffset(SpreadsheetWidget, m_fontStruct),
      XmRString, (void *)"-adobe-courier-medium-r-normal-*-14-*-*-*-*-*-*-*"},
    {(String)spreadsheetNboldFont, (String)spreadsheetCBoldFont, XmRFontStruct,
      sizeof(XFontStruct *), XtOffset(SpreadsheetWidget, m_boldFontStruct),
      XmRString, (void *)"-adobe-courier-bold-r-normal-*-14-*-*-*-*-*-*-*"},
    {(String)spreadsheetNheadingFont, (String)spreadsheetCHeadingFont, XmRFontStruct,
      sizeof(XFontStruct *), XtOffset(SpreadsheetWidget, m_headingFont),
      XmRString, (void *)"-adobe-helvetica-medium-r-normal--12-*-*-*-*-*-*-*"},
    {(String)spreadsheetNboldHeadingFont, (String)spreadsheetCBoldHeadingFont, XmRFontStruct,
      sizeof(XFontStruct *), XtOffset(SpreadsheetWidget, m_boldHeadingFont),
      XmRString, (void *)"-adobe-helvetica-bold-r-normal--12-*-*-*-*-*-*-*"},
    {(String)spreadsheetNtinyZoomFont, (String)spreadsheetCTinyZoomFont, XmRFontStruct,
      sizeof(XFontStruct *), XtOffset(SpreadsheetWidget, m_tinyZoomFont),
      XmRString, (void *)"-misc-fixed-medium-r-normal--7-*-*-*-*-*-*-*"},
    {(String)spreadsheetNpsPlainFont, (String)spreadsheetCPSPlainFont, XmRString, sizeof(char *),
      XtOffset(SpreadsheetWidget, m_psPlainFont), XmRString, (void *)"Courier"},
    {(String)spreadsheetNpsBoldFont, (String)spreadsheetCPSBoldFont, XmRString, sizeof(char *),
      XtOffset(SpreadsheetWidget, m_psBoldFont), XmRString, (void *)"Courier-Bold"},
    {(String)spreadsheetNpsHeadingFont, (String)spreadsheetCPSHeadingFont, XmRString,
      sizeof(char *), XtOffset(SpreadsheetWidget, m_psHeadingFont),
      XmRString, (void *)"Helvetica"},
    {(String)spreadsheetNpsHeadingBGColor, (String)spreadsheetCPSHeadingBGColor, XmRString,
      sizeof(char *), XtOffset(SpreadsheetWidget, m_psHeadingBGColor),
      XmRString, (void *)".94 setgray"},
    {(String)spreadsheetNselectColor, (String)spreadsheetCSelectColor, XmRPixel, sizeof(Pixel),
      XtOffset(SpreadsheetWidget, m_selectPixel), XmRString, (void *)"#cccccccccccc"},
    {(String)spreadsheetNcursorForeground, (String)spreadsheetCCursorForeground, XmRPixel,
      sizeof(Pixel), XtOffset(SpreadsheetWidget, m_cursorFGPixel), XmRString,
      (void *)"black"},
    {(String)spreadsheetNentryHighlightColor, (String)spreadsheetCEntryHighlightColor, XmRPixel,
      sizeof(Pixel), XtOffset(SpreadsheetWidget, m_entryHighlightPixel),
      XmRString, (void *)"black"},
    {(String)spreadsheetNseparatorWidth, (String)spreadsheetCSeparatorWidth, XmRInt,
      sizeof(int), XtOffset(SpreadsheetWidget, m_separatorWidth),
      XmRString, (void *)"2"},
    {(String)spreadsheetNmarginWidth, (String)spreadsheetCMarginWidth, XmRInt, sizeof(int),
      XtOffset(SpreadsheetWidget, m_marginWidth), XmRString, (void *)"1"},
    {(String)spreadsheetNhighlightWidth, (String)spreadsheetCHighlightWidth, XmRInt,
      sizeof(int), XtOffset(SpreadsheetWidget, m_highlightWidth), XmRString,
      (void *)"1"},
    {(String)spreadsheetNjumpScroll, (String)spreadsheetCJumpScroll, XmRBoolean, sizeof(Boolean),
      XtOffset(SpreadsheetWidget, m_jumpScroll), XmRString, (void *)"True"},
    {(String)spreadsheetNcomboBoxMaxVis, (String)spreadsheetCComboBoxMaxVis, XmRInt,
      sizeof(int), XtOffset(SpreadsheetWidget, m_comboMaxVis), XmRString, (void *)"20"},
    {(String)spreadsheetNvScrollBar, (String)spreadsheetCVScrollBar, XmRWidget, sizeof(Widget),
      XtOffset(SpreadsheetWidget, m_vScrollBar), XtRWidget, NULL},
    {(String)spreadsheetNhScrollBar, (String)spreadsheetCHScrollBar, XmRWidget, sizeof(Widget),
      XtOffset(SpreadsheetWidget, m_hScrollBar), XtRWidget, NULL},
    {(String)spreadsheetNtextEntryWidget, (String)spreadsheetCTextEntryWidget, XmRWidget,
      sizeof(Widget), XtOffset(SpreadsheetWidget, m_textEntryW), XtRWidget,
      NULL},
    {(String)spreadsheetNblinkRate, (String)spreadsheetCBlinkRate, XmRInt, sizeof(int),
      XtOffset(SpreadsheetWidget, m_cursorBlinkRate), XmRString, (void *)"500"},
    {(String)spreadsheetNfocusCallback, (String)spreadsheetCFocusCallback, XmRCallback,
      sizeof(caddr_t), XtOffset(SpreadsheetWidget, m_focusInCB), XtRCallback,
      NULL},
    {(String)spreadsheetNlosingFocusCallback, (String)spreadsheetCLosingFocusCallback,
      XmRCallback, sizeof(caddr_t), XtOffset(SpreadsheetWidget, m_focusOutCB),
      XtRCallback, NULL},
};

SpreadsheetClassRec spreadsheetClassRec = {
     // CoreClassPart
  {
    (WidgetClass) &xmPrimitiveClassRec, // superclass
    (String)"Spreadsheet",                      // class_name
    sizeof(SpreadsheetRec),             // widget_size
    NULL,                           // class_initialize
    NULL,                           // class_part_initialize
    FALSE,                          // class_inited
    _SpreadsheetRec::initialize,    // initialize
    NULL,                           // initialize_hook
    _SpreadsheetRec::realize,       // realize
    SHActionsList,                  // actions
    SH_N_ACTIONS,   	            // num_actions
    resources,                      // resources
    XtNumber(resources),            // num_resources
    NULLQUARK,                      // xrm_class
    TRUE,                           // compress_motion
    TRUE,                           // compress_exposure
    TRUE,                           // compress_enterleave
    FALSE,                          // visible_interest
    _SpreadsheetRec::destroy,       // destroy
    _SpreadsheetRec::resize,        // resize
    _SpreadsheetRec::redisplay,     // expose
    _SpreadsheetRec::setValues,     // set_values
    NULL,                           // set_values_hook
    XtInheritSetValuesAlmost,       // set_values_almost
    NULL,                           // get_values_hook
    NULL,                           // accept_focus
    XtVersion,                      // version
    NULL,                           // callback
    defaultTranslations,            // tm_table
    NULL,   	                    // query_geometry
    NULL,                           // display_accelerator
    NULL,                           // extension
  },
  // Motif primitive class fields
  {
     (XtWidgetProc)_XtInherit,   	// Primitive border_highlight
     (XtWidgetProc)_XtInherit,   	// Primitive border_unhighlight
     NULL, /*XtInheritTranslations,*/	// translations
     NULL,				// arm_and_activate
     NULL,				// get resources
     0,					// num get_resources
     NULL,         			// extension
  },
  // Spreadsheet class part
  {
    0,                              	// ignored
  }
};

WidgetClass spreadsheetWidgetClass = (WidgetClass)&spreadsheetClassRec;

//
// Widget initialize method
//
void _SpreadsheetRec::initialize(Widget reqWid, Widget newWid, ArgList,
    	Cardinal *)
{
    SpreadsheetWidget requestW = (SpreadsheetWidget)reqWid;
    SpreadsheetWidget newW = (SpreadsheetWidget)newWid;

    // Give the interface object (if it exists, yet) a pointer to the widget
    if (newW->m_io != NULL)
	newW->m_io->widget = newW;

    // Initialize the widget variables
    newW->m_vScrollOffset = 0;
    newW->m_hScrollOffset = 0;
    newW->m_autoScrollProcID = 0;
    newW->m_cursorBlinkProcID = 0;
    newW->m_visibility = VisibilityUnobscured;
    newW->m_cursorOn = False;
    newW->m_entryRow = -1;
    newW->m_entryCol = -1;
    newW->m_entryPos = -1;
    newW->m_entrySelStart = -1;
    newW->m_entrySelEnd = -1;
    newW->m_entryScrollOffset = 0;
    newW->m_selTop = -1;
    newW->m_selBottom = -1;
    newW->m_selLeft = -1;
    newW->m_selRight = -1;
    newW->m_dragState = NOT_CLICKED;
    newW->m_dragOrigBoundaries = NULL;
    newW->m_multiClickState = NO_CLICKS;
    newW->m_lastBtnDown = 0;
    newW->m_dragMoveTargetRow = -1;
    newW->m_dragMoveTargetCol = -1;
    newW->m_zoomedOut = False;
    newW->m_modifyingTextW = False;
    newW->m_highlightUnfocused = False;
    newW->m_entryControlPressed = False;
    newW->m_entryControlArmed = False;
    newW->m_comboBoxData = NULL;
    newW->m_taTextBoxData = NULL;
    newW->m_bufferUndoID = 0;
    newW->m_cutpaste = True; // enable cut,paste by default, 4-18-03 VG
    newW->m_multirow_paste = False; // disable multi row paste by default, 2-17-04 MEM
    newW->m_listMode = False; // by default, this is NOT a list 2009-05-05 MEM

    // Initialize the row and column boundary arrays using data from
    // the interface object
    newW->m_rowBoundaries = NULL;
    newW->m_colBoundaries = NULL;
    newW->initRowColBoundaries();

    // Set the initial window size based on data from the interface class
    int borderPixels = newW->primitive.highlight_thickness +
		newW->primitive.shadow_thickness + 1;
    if (requestW->core.width == 0) {
	if (requestW->m_io == NULL) {
	    newW->core.width = 10 + borderPixels;
	} else if (newW->m_io->maxVisCol != -1 &&
	    	newW->m_io->maxVisCol <= newW->m_io->nCols-1) {
	    newW->core.width = newW->m_colBoundaries[newW->m_io->maxVisCol] +
		    borderPixels;
	    if (newW->m_io->showNextColMax)
		newW->core.width += 10;
	} else if (newW->m_io->minVisCol != -1 &&
	    	newW->m_io->minVisCol >= newW->m_io->nCols-1) {
	    int predSize = 2*newW->getMarginWidth() + 2*newW->m_highlightWidth +
		    1 + (newW->m_io->predictedColSize < 0 ?
		         -newW->m_io->predictedColSize :
		         newW->m_io->predictedColSize *
		    	 newW->m_fontStruct->max_bounds.width);
	    newW->core.width = newW->m_colBoundaries[newW->m_io->nCols-1] +
		    borderPixels +
		    (newW->m_io->minVisCol - newW->m_io->nCols + 1) * predSize;
	    if (newW->m_io->showNextColMin)
		newW->core.width += 10;
	} else
	    newW->core.width = newW->m_colBoundaries[newW->m_io->nCols-1] +
		    borderPixels;
    }
    if (requestW->core.height == 0) {
	if (requestW->m_io == NULL) {
	    newW->core.height = 10 + borderPixels;
	} else if (newW->m_io->maxVisRow != -1 &&
	    	newW->m_io->maxVisRow <= newW->m_io->nRows-1) {
	    newW->core.height = newW->m_rowBoundaries[newW->m_io->maxVisRow] +
		    borderPixels;
	    if (newW->m_io->showNextRowMax)
		newW->core.height += 10;
	} else if (newW->m_io->minVisRow != -1 &&
	    	newW->m_io->minVisRow >= newW->m_io->nRows-1) {
	    int predSize = 2*newW->getMarginWidth() + 2*newW->m_highlightWidth +
		    1 + (newW->m_io->predictedRowSize < 0 ?
		    -newW->m_io->predictedRowSize : newW->m_io->predictedRowSize
		    *(newW->m_fontStruct->ascent+newW->m_fontStruct->descent));
	    newW->core.height = newW->m_rowBoundaries[newW->m_io->nRows-1] +
		    borderPixels +
		    (newW->m_io->minVisRow - newW->m_io->nRows + 1) * predSize;
	    if (newW->m_io->showNextRowMin)
		newW->core.height += 10;
	} else
	    newW->core.height = newW->m_rowBoundaries[newW->m_io->nRows-1] +
		    borderPixels;
   }

    // Create graphics contexts
    XGCValues gcValues;
    gcValues.font = newW->m_fontStruct->fid;
    gcValues.background = newW->m_background;
    gcValues.foreground = newW->primitive.foreground;
    newW->m_gc = XCreateGC(XtDisplay(newW), RootWindowOfScreen(XtScreen(newW)),
    	    GCFont|GCForeground|GCBackground, &gcValues);
    newW->m_gc1 = XCreateGC(XtDisplay(newW), RootWindowOfScreen(XtScreen(newW)),
    	    GCFont|GCForeground|GCBackground, &gcValues);
    newW->m_userGC = XCreateGC(XtDisplay(newW),
	    RootWindowOfScreen(XtScreen(newW)),
    	    GCFont|GCForeground|GCBackground, &gcValues);

    // Zero out cursors 3-12-03 VG
    newW->cellSelectCursor=0;
    newW->vDivideCursor=0;
    newW->hDivideCursor=0;
    newW->ibeamCursor=0;
    newW->arrowCursor=0;
    newW->rowDragCursor=0;
    newW->colDragCursor=0;
    newW->busyCursor=0; // added 2-20-03 VG

    // Explicitly call constructor(s) for contained objects, since this
    // is not considered C++ object when Xt creates it.
    newW->m_entryBuf.Initialize();

    // Set up attached widgets (scroll bars and text entry widget) if they
    // were specified at creation time.
    newW->initVScrollBar();
    newW->initHScrollBar();
    newW->initTextEntryWidget();

    // Attach an event handler to the widget so we can know the visibility
    // (used for choosing the fastest drawing method)
    XtAddEventHandler((Widget)newW, VisibilityChangeMask, False,
    	    visibilityEH, NULL);
}

//
// Widget destroy method
//
void _SpreadsheetRec::destroy(Widget wid)
{
    SpreadsheetWidget w = (SpreadsheetWidget)wid;
    if (w->m_cursorBlinkProcID != 0)
    	XtRemoveTimeOut(w->m_cursorBlinkProcID);

    // added so the the EditorWorks destruction of whole editors wouldn't
    // cause a crash due to remaining callbacks
    w->detachTextEntryWidget();

    XtRemoveAllCallbacks(wid, spreadsheetNfocusCallback);
    XtRemoveAllCallbacks(wid, spreadsheetNlosingFocusCallback);

    XFreeGC(XtDisplay(wid), w->m_gc);
    XFreeGC(XtDisplay(wid), w->m_gc1);
    XFreeGC(XtDisplay(wid), w->m_userGC);

    //destroy cursors, avoid xserver memory leak 3-12-03 VG
    if (w->cellSelectCursor ) XFreeCursor ( XtDisplay(wid), w->cellSelectCursor );
    if (w->vDivideCursor ) XFreeCursor ( XtDisplay(wid), w->vDivideCursor );
    if (w->hDivideCursor ) XFreeCursor ( XtDisplay(wid), w->hDivideCursor );
    if (w->ibeamCursor ) XFreeCursor ( XtDisplay(wid), w->ibeamCursor );
    if (w->arrowCursor ) XFreeCursor ( XtDisplay(wid), w->arrowCursor );
    if (w->rowDragCursor ) XFreeCursor ( XtDisplay(wid), w->rowDragCursor );
    if (w->colDragCursor ) XFreeCursor ( XtDisplay(wid), w->colDragCursor );
    if (w->busyCursor ) XFreeCursor ( XtDisplay(wid), w->busyCursor );

    w->m_entryBuf.Destroy();
    if (w->m_rowBoundaries != NULL)
	delete [] w->m_rowBoundaries;
    if (w->m_colBoundaries != NULL)
	delete [] w->m_colBoundaries;
}

//
// Widget resize method.  Called when the size of the widget changes
//
void _SpreadsheetRec::resize(Widget w)
{

    // If the window became shorter or narrower, redraw the motif shadows and
    // highlight
    SpreadsheetWidget sw = (SpreadsheetWidget)w;
    sw->drawShadows();
    sw->drawHighlight();
    if (sw->m_io == NULL)
	return;

    // If the window became taller or wider, there may be an opportunity to
    // display more content by scrolling down or right
    //... if (w->m_rowBoundaries[m_io->scrollRow()-1] - w->m_hScrollOffset

    sw->updateVScrollBarParams();
    sw->m_io->VScrolledEvent(); // 117259 2007-11-09 MEM
    sw->updateHScrollBarParams();
    sw->m_io->HScrolledEvent();// 117259 2007-11-09 MEM
    sw->updateCursorWindows();
    sw->m_io->ResizeEvent(); // 124564 2009-05-13 MEM
}

//
// Widget redisplay method
//
void _SpreadsheetRec::redisplay(Widget w, XEvent *event, Region)
{
    XExposeEvent *e = (XExposeEvent *)event;
    SpreadsheetWidget sw = (SpreadsheetWidget)w;

    if(w == NULL || !XtIsRealized(w) ||  !XtIsManaged(w))
    {
        return;
    }
    // Draw the Motif required shadows and highlights
    sw->drawShadows();
    sw->drawHighlight();
    if (sw->m_io == NULL)
	return;

    // Draw the data contents
    if (e == NULL)
	sw->drawCells();
    else
    	sw->drawCells(0, 0, INT_MAX, INT_MAX, e->x, e->y, e->width, e->height);
}

//
// Widget setValues method
//
Boolean _SpreadsheetRec::setValues(Widget currentWid, Widget, Widget newWid,
	Arg*, unsigned*)
{
    SpreadsheetWidget newW = (SpreadsheetWidget)newWid;
    SpreadsheetWidget current = (SpreadsheetWidget)currentWid;
    Boolean redraw = False;

    // Set the interface (I think this is everything that needs to be done,
    // but it might need some further testing)
    if (newW->m_io != current->m_io) {
	newW->m_io->widget = newW;
    	newW->initRowColBoundaries();
	redraw = True;
    }

    // Initialize newly attached widgets
    if (newW->m_vScrollBar != current->m_vScrollBar)
	newW->initVScrollBar();
    if (newW->m_hScrollBar != current->m_hScrollBar)
	newW->initHScrollBar();
    if (newW->m_textEntryW != current->m_textEntryW)
	newW->initTextEntryWidget();

    if (newW->m_background != current->m_background ||
	    newW->primitive.foreground != current->primitive.foreground ||
	    newW->m_headingFGPixel != current->m_headingFGPixel ||
	    newW->m_headingBGPixel != current->m_headingBGPixel ||
	    newW->m_selectPixel != current->m_selectPixel ||
	    newW->m_fontStruct != current->m_fontStruct ||
	    newW->m_boldFontStruct != current->m_boldFontStruct ||
	    newW->m_headingFont != current->m_headingFont) {
	redraw = True;
    }
    return redraw;
}

//
// Widget realize method
//
void _SpreadsheetRec::realize(Widget w, XtValueMask *valueMask,
	XSetWindowAttributes *attributes)
{

    // Set bit gravity window attribute.  This saves a full blank and redraw
    // on window resizing
    //
    // This is a worthwhile cause, but the ultimate effect is that the
    // tiny area of redraw this saves when embedded in the slightly
    // messed up scrolled window widget, happens to be the area where
    // the Motif shadow and highlight have to be painted over anyhow.
    //    *valueMask |= CWBitGravity;
    //    attributes->bit_gravity = NorthWestGravity;

    // Realize method from superclass, primitive, creates the window
    (xmPrimitiveClassRec.core_class.realize)(w, valueMask, attributes);

    // Add our own sub-windows for flipping the pointer cursor
    ((SpreadsheetWidget)w)->updateCursorWindows();

    // This is a sick hack for an awful design flaw in Motif, that you can't
    // stop the bulletin-board widget from installing it's own translations
    // for return and cancel on its child widgets.  As far as I know, there is
    // no way to tell it not to install these translations.  It appears to
    // install them blindly on any widget which is not an XmText.
    static XtTranslations table = NULL;
    static const char *translations =
    	"Shift<KeyPress>Return: process_return(\"reverse\")\n\
	 <KeyPress>Return: process_return()\n\
	 <KeyPress>osfCancel: process_cancel()\n";
    if (table == NULL)
    	table = XtParseTranslationTable(translations);
    XtOverrideTranslations(w, table);
}

//
// Set up the vertical scroll bar (in m_vScrollBar) by attaching movement
// callbacks, reducing repeat delays, and filling in values from interface
// object.  This is for initialization and should only be called once, when
// the widget is first attached..
//
void _SpreadsheetRec::initVScrollBar()
{
    if (m_vScrollBar == NULL)
	return;
    XtAddCallback(m_vScrollBar, XmNdragCallback, vScrollCB, this);
    XtAddCallback(m_vScrollBar, XmNvalueChangedCallback, vScrollCB, this);
    XtAddCallback(m_vScrollBar, XmNpageIncrementCallback, vScrollPageCB, this);
    XtAddCallback(m_vScrollBar, XmNpageDecrementCallback, vScrollPageCB, this);
    XtVaSetValues(m_vScrollBar, XmNrepeatDelay, 10, NULL);
    updateVScrollBarParams();
}

//
// Set up the horizontal scroll bar (in m_hScrollBar) by attaching movement
// callbacks, reducing repeat delays, and filling in values from interface
// object.  This is for initialization and should only be called once, when
// the widget is first attached.
//
void _SpreadsheetRec::initHScrollBar()
{
    if (m_hScrollBar == NULL)
	return;
    XtAddCallback(m_hScrollBar, XmNdragCallback, hScrollCB, this);
    XtAddCallback(m_hScrollBar, XmNvalueChangedCallback, hScrollCB, this);
    XtAddCallback(m_hScrollBar, XmNpageIncrementCallback, hScrollPageCB, this);
    XtAddCallback(m_hScrollBar, XmNpageDecrementCallback, hScrollPageCB, this);
    XtVaSetValues(m_hScrollBar, XmNrepeatDelay, 10, NULL);
    updateHScrollBarParams();
}



const char *sheet_text_table = // 78421, 10-2-03 VG, 92685 10-29-2004 MEM
    "None<Key>Tab:          activate()\n"
    "<Key>Return :          activate()\n"
    "None<Key>Return:       activate()\n"
    "Shift<Key>Tab:         activate()\n"
    "Shift<Key>Return:      activate()\n"
    "Ctrl<Key>osfCancel:    activate()\n"
    "None<Key>Home:    traverse-home()\n";


//
// Set up the text entry widget (in m_textEntryW) by attaching callbacks.
// Also, asserts ownership, even though we don't necessarily have focus.
// (Theoretically, this could leave the wrong spreadsheet in charge of the text
// entry field, but it's got to be initialized.).  This is for initialization
// and should only be called once, when the widget is first attached.
//
void _SpreadsheetRec::initTextEntryWidget()
{
    if (m_textEntryW == NULL)
	return;

    int editmode = 0; // if its a multiline widget, fix the translations 78421
    XtVaGetValues( m_textEntryW, XmNeditMode, &editmode, NULL );
    if ( editmode == XmMULTI_LINE_EDIT ){
        //fprintf(stderr, "over-riding %s\n",
             //   XtName(m_textEntryW)?XtName(m_textEntryW):"unnamed");
        XtOverrideTranslations ( m_textEntryW, XtParseTranslationTable(sheet_text_table ));
    }

    XtAddCallback(m_textEntryW, XmNactivateCallback, textActivateCB, this);
    XtAddCallback(m_textEntryW, XmNmodifyVerifyCallback, textModifyVerifyCB,
	    this);
    XtAddCallback(m_textEntryW, XmNvalueChangedCallback, textModifyCB, this);
    XtAddCallback(m_textEntryW, XmNfocusCallback, textFocusInCB, this);
    XtAddCallback(m_textEntryW, XmNlosingFocusCallback, textFocusOutCB, this);
    XtVaSetValues(m_textEntryW, XmNuserData, this, NULL);
}

// added so the the EditorWorks destruction of whole editors wouldn't
// cause a crash due to remaining callbacks
void _SpreadsheetRec::detachTextEntryWidget()
{
    if (m_textEntryW == NULL)
	return;

    XtRemoveCallback(m_textEntryW, XmNactivateCallback, textActivateCB, this);
    XtRemoveCallback(m_textEntryW, XmNmodifyVerifyCallback, textModifyVerifyCB, this);
    XtRemoveCallback(m_textEntryW, XmNvalueChangedCallback, textModifyCB, this);
    XtRemoveCallback(m_textEntryW, XmNfocusCallback, textFocusInCB, this);
    XtRemoveCallback(m_textEntryW, XmNlosingFocusCallback, textFocusOutCB, this);

    void * user_data = NULL;
    XtVaGetValues(m_textEntryW, XmNuserData, &user_data, NULL);
    if(user_data != NULL && user_data == this)
    {
        XtVaSetValues(m_textEntryW, XmNuserData, NULL, NULL);
    }
}


//
// Callback for drag or valueChanged on horizontal scroll bar
//
void _SpreadsheetRec::hScrollCB(Widget w, XtPointer clientData, XtPointer)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)clientData;
    if (sw->m_io == NULL)
	return;

    // We can theoretically be called recursively, since this routine itself
    // changes the value setting of the scroll bar.  I believe, in practice,
    // it doesn't happen.
    static int inCall = False;
    if (inCall)
	return;
    inCall = True;

    // Get the current scroll position implied by the scroll bar
    int sbValue;
    XtVaGetValues(w, XmNvalue, &sbValue, NULL);

    // Scroll horizontally to that value, be it row # or pixel
    sw->scrollHorizontally(sbValue, False);
    inCall = False;
}

//
// Vertical scrollbar callback for drag or valueChanged
//
void _SpreadsheetRec::vScrollCB(Widget w, XtPointer clientData, XtPointer)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)clientData;
    if (sw->m_io == NULL)
	return;

    // We can theoretically be called recursively, since this routine itself
    // changes the value setting of the scroll bar.  I believe, in practice,
    // it doesn't happen.
    static int inCall = False;
    if (inCall)
	return;
    inCall = True;

    // Get the current scroll position implied by the scroll bar
    int sbValue;
    XtVaGetValues(w, XmNvalue, &sbValue, NULL);

    // Scroll vertically to that value, be it index # or pixel
    if (sw->m_jumpScroll)
	sw->scrollVertically(sw->jumpScrollIndexToScrollOffset(sbValue), False);
    else
    	sw->scrollVertically(sbValue, False);
    inCall = False;
}

//
// Callback for page increment and page decrement (click to scroll bar trough)
// for vertical scroll bar.
//
void _SpreadsheetRec::vScrollPageCB(Widget, XtPointer clientData,
	XtPointer callData)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)clientData;
    XmScrollBarCallbackStruct *cb = (XmScrollBarCallbackStruct *)callData;
    if (sw->m_io == NULL)
	return;
    if (cb->reason == XmCR_PAGE_DECREMENT)
	sw->pageUp();
    else if (cb->reason == XmCR_PAGE_INCREMENT)
	sw->pageDown();
}

//
// Callback for page increment and page decrement (click to scroll bar trough)
// for horizontal scroll bar.
//
void  _SpreadsheetRec::hScrollPageCB(Widget, XtPointer clientData,
	XtPointer callData)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)clientData;
    XmScrollBarCallbackStruct *cb = (XmScrollBarCallbackStruct *)callData;
    if (sw->m_io == NULL)
	return;
    if (cb->reason == XmCR_PAGE_DECREMENT)
	sw->pageLeft();
    else if (cb->reason == XmCR_PAGE_INCREMENT)
	sw->pageRight();
}

// decode keys for multiline text widget 78421
#include <X11/keysym.h>

//
// Callback for return pressed in text entry widget
//
void  _SpreadsheetRec::textActivateCB(Widget w, XtPointer clientData, XtPointer callData )
{
    XmAnyCallbackStruct *cb = (XmAnyCallbackStruct *)callData;
    // This may not be for us.  Multiple spreadsheets can be attached to
    // a single text field.  If we had last focus, userData will be set to us
    SpreadsheetWidget sw = (SpreadsheetWidget)clientData;
    XtPointer userData;
    XtVaGetValues(w, XmNuserData, &userData, NULL);
    if (userData != sw)
	return;

    int editmode = 0; // if its a multiline widget...78421
    XtVaGetValues( w, XmNeditMode, &editmode, NULL );
    if ( editmode == XmMULTI_LINE_EDIT ) // special handling for multiline text
      {
        XmProcessTraversal( (Widget)sw, XmTRAVERSE_CURRENT); // re focus sheet
	XEvent *ev = cb->event;  // find out who made it call the activate callback
	if ( ev )
	  {
	    if ( ev->type == KeyPress ) // a key did it... which one ?
	      {               // we dont have an API to handle shift states...
		KeySym keysym = XLookupKeysym((XKeyEvent *)ev, 0);
		if (keysym  == XK_Tab ) // simulate Tab response, let Return fall thru
		  {
		    sw->processTabAP((Widget)sw, NULL, NULL, NULL);
		    return; // and get out
		  }
	      }
	  }
      }
    // Treat as if user pressed return in the spreadsheet
    sw->processReturnAP((Widget)sw, NULL, NULL, NULL);
}

//
// Callback for preventing text entry in text entry widget when no cell is
// selected for entry
//
void  _SpreadsheetRec::textModifyVerifyCB(Widget w, XtPointer clientData,
	XtPointer callData)
{
    // This may not be for us.  Multiple spreadsheets can be attached to
    // a single text field.  If we had last focus, userData will be set to us
    SpreadsheetWidget sw = (SpreadsheetWidget)clientData;
    XtPointer userData;
    XtVaGetValues(w, XmNuserData, &userData, NULL);
    if (userData != sw)
	return;

    // If there's no entry cell, don't allow user text entry
    XmTextVerifyCallbackStruct *modData = (XmTextVerifyCallbackStruct*)callData;
    if (sw->m_entryRow == -1 && !sw->m_modifyingTextW) {
	modData->doit = False;
    }
}

//
// Callback for text entry in text entry widget
//
void  _SpreadsheetRec::textModifyCB(Widget w, XtPointer clientData, XtPointer)
{
    SpreadsheetWidget sw = (SpreadsheetWidget)clientData;
    if (sw->m_io == NULL)
	return;

    // This may not be for us.  Multiple spreadsheets can be attached to
    // a single text field.  If we had last focus, userData will be set to us
    XtPointer userData;
    XtVaGetValues(w, XmNuserData, &userData, NULL);
    if (userData != sw)
	return;

    // Avoid circularities.  This gets called for programatic changes as
    // well as user data entry
    if (sw->m_modifyingTextW)
	return;

    // If we're not in text (or graphics) entry mode, put us there
    if (sw->m_entryPos == CELL_SELECT)
	sw->beginEntryMode();

    // Get the updated text string from the widget
    char *widgetString;
    if (XtClass(sw->m_textEntryW) == xmTextWidgetClass)
	widgetString = XmTextGetString(sw->m_textEntryW);
    else if (XtClass(sw->m_textEntryW) == xmTextFieldWidgetClass)
	widgetString = XmTextFieldGetString(sw->m_textEntryW);

    // Make the entry cell agree, if it doesn't already
    char *cellString = sw->getCellText(sw->m_entryRow, sw->m_entryCol, False,
	    True);
    if (strcmp(cellString, widgetString))
	sw->replace(0, INT_MAX, widgetString);
    delete [] cellString;
    XtFree(widgetString);
}

//
// Callbacks for text entry widget gaining and losing focus.  The associated
// spreadsheet highlights its text entry cell when the text widget has focus,
// to show where and to which attached spreadsheet the input is going.
//
void  _SpreadsheetRec::textFocusInCB(Widget w, XtPointer clientData, XtPointer)
{
    XtPointer userData;
    XtVaGetValues(w, XmNuserData, &userData, NULL);
    SpreadsheetWidget sw = (SpreadsheetWidget)clientData;
    if (userData != sw)
	return;

    sw->m_highlightUnfocused = True;
    sw->drawCell(sw->m_entryRow, sw->m_entryCol);
}
void  _SpreadsheetRec::textFocusOutCB(Widget w, XtPointer clientData, XtPointer)
{
    XtPointer userData;
    XtVaGetValues(w, XmNuserData, &userData, NULL);
    SpreadsheetWidget sw = (SpreadsheetWidget)clientData;
    if (userData != sw)
	return;

    sw->m_highlightUnfocused = False;
    sw->drawCell(sw->m_entryRow, sw->m_entryCol);
}

//
// Event handler for recording current visibility of the widget.  This
// information is used for choosing the scrolling methodology for optimal
// performance, if the window is partially obscured, XCopyArea can't be
// used because whatever is in front of the window will get copied.
//
void _SpreadsheetRec::visibilityEH(Widget w, XtPointer, XEvent *event,
	Boolean *)
{
    ((SpreadsheetWidget)w)->m_visibility = ((XVisibilityEvent *)event)->state;
}

//
// Update the appearance of the horizontal scroll bar (if it exists) to reflect
// the current widget parameters.
//
void _SpreadsheetRec::updateHScrollBarParams()
{
    if (m_hScrollBar == NULL)
	return;

    int scrollPos, sliderSize, maximum, increment;
    if (m_io == NULL || m_io->scrollCol() >= m_io->nCols) {
	scrollPos = sliderSize = maximum = increment = 1;
    } else {
	int startScrollPos = m_io->scrollCol() == 0 ?
		primitive.highlight_thickness + primitive.shadow_thickness :
		m_colBoundaries[m_io->scrollCol()-1];
    	scrollPos = m_hScrollOffset;
	maximum = max(1, m_colBoundaries[m_io->nCols-1] - startScrollPos);
	sliderSize = min(maximum, core.width - primitive.highlight_thickness -
		primitive.shadow_thickness - startScrollPos);
	increment = m_fontStruct->max_bounds.width;
    }
    sliderSize = max(1, sliderSize);
    maximum = max(maximum, scrollPos + sliderSize);
    XtVaSetValues(m_hScrollBar,
	    XmNvalue, scrollPos,
	    XmNsliderSize, sliderSize,
	    XmNmaximum, maximum,
	    XmNincrement, increment,
     	    XmNpageIncrement, 1, NULL);
}

//
// Update the appearance of the vertical scroll bar (if it exists) to reflect
// the current widget parameters.
//
void _SpreadsheetRec::updateVScrollBarParams()
{
    if (m_vScrollBar == NULL)
	return;

    // fix XtWarning in some spreadsheet creations 2-13-03 VG
    if (m_io == NULL || m_io->scrollRow() >= m_io->nRows) {
	XtVaSetValues(m_vScrollBar, XmNvalue, 0, XmNsliderSize, 1,
		XmNmaximum, 1, XmNincrement, 1, XmNpageIncrement, 1, NULL);
	return;
    }

    int startScrollPos = m_io->scrollRow() == 0 ?
	    primitive.highlight_thickness + primitive.shadow_thickness :
	    m_rowBoundaries[m_io->scrollRow()-1];
    int scrollRegionHeight = core.height - primitive.highlight_thickness -
	    primitive.shadow_thickness - startScrollPos;
    int value=0, sliderSize=0, maximum=0, increment=0, subslide=0;
    if (m_jumpScroll) {
	value = scrollOffsetToJumpScrollIndex(m_vScrollOffset);
	maximum = max(1, maxJumpScrollIndex());
	subslide = m_rowBoundaries[m_io->nRows-1] - m_rowBoundaries[m_io->scrollRow()-1];
	if (subslide == 0)
	    sliderSize = scrollRegionHeight+value+m_rowBoundaries[m_io->scrollRow()-1]; // 115025
	else sliderSize = min(maximum, scrollRegionHeight * maximum / subslide ); // fix div0 115025
 	increment = 1;
    } else { // smooth scroll
	value = m_vScrollOffset;
	maximum = max(1, m_rowBoundaries[m_io->nRows-1] - startScrollPos);
	sliderSize = min(maximum, scrollRegionHeight);
	increment = m_fontStruct->descent + m_fontStruct->ascent +
		getMarginWidth() + m_highlightWidth + 1;
    }
    sliderSize = max(1, sliderSize);
    maximum = max(maximum, value + sliderSize);
    XtVaSetValues(m_vScrollBar,
	    XmNvalue, value,
	    XmNsliderSize, sliderSize,
	    XmNmaximum, maximum,
	    XmNincrement, increment,
     	    XmNpageIncrement, 1, NULL);
}

//
// Make sure the text entry widget agrees with the current entry cell
//
void _SpreadsheetRec::updateEntryTextWidget()
{
    // If there's no entry text widget, or we don't own it, do nothing
    if (m_textEntryW == NULL)
	return;
    XtPointer userData;
    XtVaGetValues(m_textEntryW, XmNuserData, &userData, NULL);
    if (userData != this)
	return;

    // If we have no entry cell, yet, just clear the widget
    if (m_entryRow == -1) {
	clearEntryTextWidget();
	return;
    }

    // If the entry cell is a user graphics cell, do nothing
    SHStyleData style;
    getStyle(m_entryRow, m_entryCol, &style);
    if (style.displayMode == SH_GRAPHICS_MODE)
	return;

    // If the widget's contents are the same as our entry cell, do nothing
    char *string = getCellText(m_entryRow, m_entryCol, False, True);
    char *widgetString;
    if (XtClass(m_textEntryW) == xmTextWidgetClass)
	widgetString = XmTextGetString(m_textEntryW);
    else if (XtClass(m_textEntryW) == xmTextFieldWidgetClass)
	widgetString = XmTextFieldGetString(m_textEntryW);
    if (!strcmp(string, widgetString)) {
	delete [] string;
	XtFree(widgetString);
	return;
    }

    // Make the change
    m_modifyingTextW = True;
    if (XtClass(m_textEntryW) == xmTextWidgetClass)
	XmTextSetString(m_textEntryW, string);
    else if (XtClass(m_textEntryW) == xmTextFieldWidgetClass)
	XmTextFieldSetString(m_textEntryW, string);
    delete [] string;
    m_modifyingTextW = False;
    XtFree(widgetString);
}

//
// Remove any text in the associated text widget
//
void _SpreadsheetRec::clearEntryTextWidget()
{
    // If there's no entry text widget, or we don't own it, do nothing
    if (m_textEntryW == NULL)
	return;
    XtPointer userData;
    XtVaGetValues(m_textEntryW, XmNuserData, &userData, NULL);
    if (userData != this)
	return;
    m_modifyingTextW = True;
    if (XtClass(m_textEntryW) == xmTextWidgetClass)
	XmTextSetString(m_textEntryW, (char *)"");
    else if (XtClass(m_textEntryW) == xmTextFieldWidgetClass)
	XmTextFieldSetString(m_textEntryW, (char*)"");
    m_modifyingTextW = False;
}

//
// The jump scroll index is the unit in which the vertical scroll bar is
// calibrated for jump scrolling.  One unit is roughly equivalent to a single
// row, but tall rows are split into regions aproximately one standard row in
// height.  The index to pixel-scroll-offset correspondence is maintained by
// this routine and scrollOffsetToJumpScrollIndex.  They currently divide rows
// into equal parts of a size close to the single row size.  When multi-line
// text is supported, splitting at whole line boundaries would probably be
// nicer.
//
int _SpreadsheetRec::jumpScrollIndexToScrollOffset(int index)
{
    // The target scroll unit is the size of a single line row in the default
    // plain style font.
    int stdRowHeight = 2*getMarginWidth() + 2*m_highlightWidth +
	    m_fontStruct->ascent + m_fontStruct->descent;

    // Traverse the vertical boundary array splitting large rows and comparing
    // to index.  When reached, return scroll offset for the row plus whatever
    // fractional height is implied by the index.
    int accumIndex = 0;
    for (int r = m_io->scrollRow(); r < m_io->nRows; r++) {
	int rowHeight = m_rowBoundaries[r] - topOfRow(r);
	int nDivisions = max(1, rowHeight / stdRowHeight);
	if (accumIndex + nDivisions > index)
	    return rowToScrollOffset(r) +
		    (index - accumIndex) * rowHeight / nDivisions;
	accumIndex += nDivisions;
    }
    return m_rowBoundaries[m_io->nRows-1] - topOfRow(m_io->scrollRow());
}

//
// Reverse of jumpScrollIndexToScrollOffset, converts a pixel scroll offset
// into a jump scroll index value.
//
int _SpreadsheetRec::scrollOffsetToJumpScrollIndex(int offset)
{
    // The target scroll unit is the size of a single line row in the default
    // plain style font.
    int stdRowHeight = 2*getMarginWidth() + 2*m_highlightWidth +
	    m_fontStruct->ascent + m_fontStruct->descent;

    // Traverse the vertical boundary array splitting large rows and comparing
    // to index.  When reached, return scroll offset for the row plus whatever
    // fractional height is implied by the index.  Mathematically, this could
    // be simpler, but after several HOURS of attempting to slog out the
    // rounding problems, I decided that mirroring the reverse calculation in
    // jumpScrollIndexToScrollOffset was easiest and safest.
    int accumIndex = 0;
    for (int r = m_io->scrollRow(); r < m_io->nRows; r++) {
	int rowHeight = m_rowBoundaries[r] - topOfRow(r);
	int nDivisions = max (1, rowHeight / stdRowHeight);
	if (m_rowBoundaries[r] - topOfRow(m_io->scrollRow()) > offset) {
	    int offsetIntoRow = offset - rowToScrollOffset(r);
	    for (int d = 0; d < nDivisions; d++)
		if (d * rowHeight / nDivisions >= offsetIntoRow)
		    return accumIndex + d;
	}
	accumIndex += nDivisions;
    }
    return accumIndex;
}

//
// Return the jump scroll index for the bottom of the bottom row of the
// spreadsheet (see jumpScrollIndexToScrollOffset) for calibrating scroll bar.
//
int _SpreadsheetRec::maxJumpScrollIndex()
{
    return scrollOffsetToJumpScrollIndex(m_rowBoundaries[m_io->nRows-1]);
}

//
// Default a resource to the background color of the widget
//
static void defaultToBackground(Widget w, int, XrmValue *value)
{
    value->addr = (char *)&((SpreadsheetWidget)w)->core.background_pixel;
}

//
// Calculate and allocate appropriate foreground and shadow colors if not
// specified.
//
// Programming note:  It bothers me that the resource defaulting mechanism
// requires the address of the default value, as opposed to the value itself.
// I am assuming, here, that it simply dereferences the address and stores the
// contents in the resource, otherwise the static variable below would cause
// trouble.  It works properly for the case of multiple heading colors within
// one program, so I'm guessing it's ok (MWE).
//
static void defaultHeadContrast(Widget w, int, XrmValue *value)
{
    static Pixel color;
    XmGetColors(XtScreen(w), DefaultColormapOfScreen(XtScreen(w)),
	    ((SpreadsheetWidget)w)->m_headingBGPixel, &color, NULL, NULL, NULL);
    value->addr = (char *)&color;
}
static void defaultHeadTopShad(Widget w, int, XrmValue *value)
{
    static Pixel color;
    XmGetColors(XtScreen(w), DefaultColormapOfScreen(XtScreen(w)),
	    ((SpreadsheetWidget)w)->m_headingBGPixel, NULL, &color, NULL, NULL);
    value->addr = (char *)&color;
}
static void defaultHeadBottomShad(Widget w, int, XrmValue *value)
{
    static Pixel color;
    XmGetColors (XtScreen(w), DefaultColormapOfScreen(XtScreen(w)),
	    ((SpreadsheetWidget)w)->m_headingBGPixel, NULL, NULL, &color, NULL);
    value->addr = (char *)&color;
}
static void defaultControlContrast(Widget w, int, XrmValue *value)
{
    static Pixel color;
    XmGetColors(XtScreen(w), DefaultColormapOfScreen(XtScreen(w)),
	    ((SpreadsheetWidget)w)->m_controlPixel, &color, NULL, NULL, NULL);
    value->addr = (char *)&color;
}
static void defaultControlTopShad(Widget w, int, XrmValue *value)
{
    static Pixel color;
    XmGetColors (XtScreen(w), DefaultColormapOfScreen(XtScreen(w)),
	    ((SpreadsheetWidget)w)->m_controlPixel, NULL, &color, NULL, NULL);
    value->addr = (char *)&color;
}
static void defaultControlBottomShad(Widget w, int, XrmValue *value)
{
    static Pixel color;
    XmGetColors (XtScreen(w), DefaultColormapOfScreen(XtScreen(w)),
	    ((SpreadsheetWidget)w)->m_controlPixel, NULL, NULL, &color, NULL);
    value->addr = (char *)&color;
}

//
// In practice all C++ implementations use malloc for memory allocation
// and don't do any additional processing on their allocated memory, but
// theoretically, mixing malloc and delete is not allowed.  This is just
// a C++ safe version of strdup.
//
char *SHStrDup(const char *string)
{
    if (string == NULL)
	string = "";
    char *newStr = new char[strlen(string) + 1];
    strcpy(newStr, string);
    return newStr;
}


