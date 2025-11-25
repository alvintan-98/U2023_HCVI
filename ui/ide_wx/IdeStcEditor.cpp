/////////////////////////////////////////////////////////////////////////////
// Name:        IdeStcEditor.h
// Purpose:     Styled text Ctrl editor
// Author:      Val Greene
// Licence:	wxWindows Licence
/////////////////////////////////////////////////////////////////////////////
#define DEFFONTSIZE 11

#define M_LINENUM 0 // 125664 margin numbers
#define M_BRKPTS  1
#define M_FOLD    2

//#define GPLITE_ENABLED 1
#define M_FOLD_WIDTH  14	// 136539

//137694 how long to wait to enable m2 paste after scroll
#define M2PASTE_WAIT 678 
#define M2_WHEEL_MODE 0  // you cant m2 paste within 678ms of a mousewheel scroll
#define M2_ON_MODE 1    // there are no restrictions of m2 paste
#define M2_OFF_MODE 2    // m2 paste is shut off

#include "lsp/LSPInterface.h"

#ifndef IDESTCEDITOR_H
#include "IdeStcEditor.h"
#endif

#include "IdeApplication.h"

#ifndef IDEHTMLEDITOR_H
#include "IdeHtmlEditor.h"
#endif
#include "IdeCompileService.h"
#ifndef IDEBROWSERSERVICEH
#include <IdeBrowserService.h>
#endif
#ifndef IDEDOCUMENTDISPLAY_H
#include "IdeDocumentDisplay.h"
#endif
#ifndef APPLIBEDITOR_H
#include <AppLibEditor.h>
#endif

#include <SupportDlogs.h>

#include <wx/numdlg.h>
#include <wx/tokenzr.h>
#include <wx/clipbrd.h>       // wxClipboard

#ifndef FILEDATAH
#include <Filedata.h>  // file info
#endif

#include <wx/dataobj.h>
#include <wx/stopwatch.h>

#include <wx/regex.h>   //AA.
#include <FindHelper.h> //AA.


#ifndef   _WX_FILENAME_H_
#include "wx/filename.h"
#endif
#ifndef _WX_DATETIME_H
#include <wx/datetime.h>
#endif

#include <algorithm>
#include <iterator>
#include <boost/filesystem.hpp>
#include "crash_handler/CrashHandler.h"
#include "encryption/EncryptionInterface.h"
#include "encryption/IsEncryptedFile.h"
#include "LSPGuiImpl.h"

using namespace stgcore;

// Color Constants- so we dont override these when changing background color
const wxColour BraceHilightColor    = wxColor(0xff, 0xcc, 0x00);
const wxColour BadBraceHilightColor = wxColor(0xff, 0x33, 0x33);
const wxString LineNumberColorStr = wxT("#f2f4ff"); // very light blue
const wxColour LightCursorColor     = wxColor(0xCC, 0xCC, 0xCC); // very light gray
const wxColour DarkCursorColor      = wxColor(0, 0, 0);          // black

const wxColour SelectColor = wxColor(0x80, 0x80, 0xFF); //AA.

extern const char *breakpoint_pend[], *breakpoint_unset[], *breakpoint_set[];

const wxChar* defaultwordlist = _T("enVision LTX");

const wxChar* CppWordlist1 = _T("auto bool break case char class const ")                    // asm catch const_cast
  _T("continue default delete do double dynamic_cast else enum ")  // dynamic_cast explicit
  _T("export extern false float for friend goto if inline int long ")
  _T("new operator private protected public register namespace ")  // mutable
  _T("return short signed sizeof static ") // reinterpret_cast static_cast
  _T("struct switch template this throw true try typedef ") // typeid
  _T("union unsigned using virtual void volatile ") // typename wchar_t
  _T("while");
const wxChar* CppWordlist2 = _T("file CBIT CONV CPMU DEBUG DIGITAL DLOG DSP ERR GPIB IO MATH RF SYS TIME TMU UTL VI "); // add unison types
const wxChar* CppWordlist3 = _T("Adapterboard Axis Bin BinMap BitMap Expression Flow ")
  _T("FlowNode FunctionCall Levels Log Margin Mask MemoryDescriptor ")
  _T("OpVar Parameter Pattern PatternBurst PatternGroup ")
  _T("PatternSetup PinType RunTimeCache Search SignalHeader Spec SubFlow ")
  _T("Test TestProgram WaferMap WaveformTable ")
  _T("$ @ \"\" & < > # { }");

// WARNING -- this need to be sorted case insensitive, but keep capitalization.
// really. Otherwise the autocompletion list box flashes and goes away instead
// of providing the list.
const wxChar* AutoCompWordlist = _T("Adapterboard Axis BasicEnumM BasicEnumM1D BasicEnumM1D BasicEnumS BasicEnumS1D ")
  _T("BasicVar Bin BinMap BitMap BoolM BoolM1D BoolM2D BoolS BoolS1D BoolS1DIter BoolS2D BoolS2DIter Breakpoint ")
  _T("BreakpointActive CBIT CONV CPMU DEBUG DIGITAL ")
  _T("DLOG DSP EnumM EnumM1D EnumM2D EnumS EnumS1D EnumS1DIter EnumS2D EnumS2DIter ERR ErrLogIter Expression ")
  _T("FloatM FloatM1D FloatM2D FloatML FloatS FloatS1D FloatS1DIter FloatS2D FloatS2DIter FloatSL FloatSLIter Flow FlowNode ")
  _T("FunctionCall GPIB IntM IntM1D IntM2D IntML IntS IntS1D IntS1DIter IntS2D IntS2DIter IntSL IntSLIter IO Levels ")
  _T("MATH Margin Mask MemoryDescriptor ObjectM ObjectM1D ObjectML ObjectS ")
  _T("ObjectS1D ObjectS1DIter ObjectS2D ObjectS2DIter ObjectSL OpVar Parameter Pattern PatternBurst PatternGroup ")
  _T("PatternSetup PinM PinML PinMLIter PinType ")
  _T("RF RunTimeCache Search SignalHeader SiteIter Sites ")
  _T("Spec StringM StringM1D StringM2D StringML StringS StringS1D StringS1DIter StringS2D StringS2DIter StringSL StringSLIter ")
  _T("SubFlow SYS Test TestProgram TIME TMResultM TMU ")
  _T("UnsignedM UnsignedM1D UnsignedM2D UnsignedML UnsignedS UnsignedS1D UnsignedS1DIter UnsignedS2D UnsignedS2DIter UnsignedSL ")
  _T("UnsignedSLIter UTL VI WaferMap WaveformTable  ");


/*
  Style options for folding markers:

  SC_MARKNUM_*  Arrow       Plus/minus    Circle tree           Box tree
  FOLDEROPEN    ARROWDOWN   MINUS         CIRCLEMINUS           BOXMINUS
  FOLDER        ARROW       PLUS          CIRCLEPLUS            BOXPLUS
  FOLDERSUB     EMPTY       EMPTY         VLINE                 VLINE
  FOLDERTAIL    EMPTY       EMPTY         LCORNERCURVE          LCORNER
  FOLDEREND     EMPTY       EMPTY         CIRCLEPLUSCONNECTED   BOXPLUSCONNECTED
  FOLDEROPENMID EMPTY       EMPTY         CIRCLEMINUSCONNECTED  BOXMINUSCONNECTED
  FOLDERMIDTAIL EMPTY       EMPTY         TCORNERCURVE          TCORNER
*/
const int FoldingMarkerArray[][N_FOLDER_STATES] = {
    {wxSTC_MARKNUM_FOLDEROPEN, wxSTC_MARKNUM_FOLDER,  wxSTC_MARKNUM_FOLDERSUB, wxSTC_MARKNUM_FOLDERTAIL, wxSTC_MARKNUM_FOLDEREND,        wxSTC_MARKNUM_FOLDEROPENMID,     wxSTC_MARKNUM_FOLDERMIDTAIL},
    {wxSTC_MARK_ARROWDOWN,     wxSTC_MARK_ARROW,      wxSTC_MARK_EMPTY,        wxSTC_MARK_EMPTY,         wxSTC_MARK_EMPTY,               wxSTC_MARK_EMPTY,                wxSTC_MARK_EMPTY},
    {wxSTC_MARK_MINUS,         wxSTC_MARK_PLUS,       wxSTC_MARK_EMPTY,        wxSTC_MARK_EMPTY,         wxSTC_MARK_EMPTY,               wxSTC_MARK_EMPTY,                wxSTC_MARK_EMPTY},
    {wxSTC_MARK_CIRCLEMINUS,   wxSTC_MARK_CIRCLEPLUS, wxSTC_MARK_VLINE,        wxSTC_MARK_LCORNERCURVE,  wxSTC_MARK_CIRCLEPLUSCONNECTED, wxSTC_MARK_CIRCLEMINUSCONNECTED, wxSTC_MARK_TCORNERCURVE},
    {wxSTC_MARK_BOXMINUS, wxSTC_MARK_BOXPLUS, wxSTC_MARK_VLINE, wxSTC_MARK_LCORNER, wxSTC_MARK_BOXPLUSCONNECTED, wxSTC_MARK_BOXMINUSCONNECTED, wxSTC_MARK_TCORNER}};
 
IMPLEMENT_DYNAMIC_CLASS(IdeStcView, ewView)

BEGIN_EVENT_TABLE(StcWindow, wxStyledTextCtrl)
EVT_SET_FOCUS(StcWindow::OnFocusWindow)  // who has the focus?
EVT_KILL_FOCUS(StcWindow::OnFocusWindow) // who has the focus?
EVT_KEY_DOWN(StcWindow::OnKeyDown)
EVT_KEY_UP(StcWindow::OnKeyUp)
EVT_STC_CHARADDED(wxID_ANY, StcWindow::OnCharAdded)
EVT_STC_UPDATEUI(wxID_ANY, StcWindow::OnUpdateUI)
EVT_STC_MARGINCLICK(wxID_ANY, StcWindow::OnMarginClick)
EVT_STC_CALLTIP_CLICK(wxID_ANY, StcWindow::OnCalltip)
//  need a dwellaphore to do a dwell+tooltip implementation
EVT_STC_DWELLSTART(wxID_ANY, StcWindow::OnDwell)
//   EVT_STC_CHANGE( wxID_ANY,   StcWindow::OnChange)  // was setting the stc state to changed, grrrr
EVT_STC_MODIFIED(wxID_ANY, StcWindow::OnChange)
EVT_STC_URIDROPPED(wxID_ANY, StcWindow::OnUriDrop)
EVT_STC_DO_DROP(wxID_ANY, StcWindow::OnDoDrop)
EVT_STC_ROMODIFYATTEMPT(wxID_ANY, StcWindow::OnModifyRo)
EVT_MOUSE_EVENTS(StcWindow::OnMouse)
EVT_MOUSEWHEEL(StcWindow::OnMouseWheel)
EVT_CONTEXT_MENU(StcWindow::OnContextMenu)
EVT_MENU_RANGE(IDE_STC_BRK_ADD, IDE_STC_PRINT_SELSTAR, StcWindow::OnSubmenu)       // added 1-13-09 VG
EVT_MENU_RANGE(IDE_STC_C_COUT, IDE_STC_IFDEF_COUT, StcWindow::OnSubmenu)           // added 1-13-09 VG
EVT_MENU_RANGE(IDE_POPUP_STC_MARGIN1, IDE_POPUP_STC_MARGIN7, StcWindow::OnSubmenu) // added 1-13-09 VG
EVT_MENU_RANGE(IDE_CSCOPE_CMD0, IDE_CSCOPE_LAST, StcWindow::OnSubmenu)             // 125883, 128833
EVT_MENU_RANGE(IDE_STC_RECT_COPY, IDE_STC_RECT_OVERLAY, StcWindow::OnSubmenu)      // 126103
EVT_MENU_RANGE(FUNC_BEGIN_MENU_ID, FUNC_END_MENU_ID, StcWindow::OnSubmenu)         //125933
EVT_MENU_RANGE(IDE_STC_PLOT_LINE, IDE_STC_PLOT_LAST, StcWindow::OnSubmenu)         // 133179
EVT_MENU_RANGE(IDE_STC_TEXT_CMD0, IDE_STC_TEXT_LAST, StcWindow::OnSubmenu)         // 133179
EVT_MENU_RANGE(IDE_STC_FOLD_ALL, IDE_STC_EXPAND_TOP_ONLY, StcWindow::OnSubmenu)    // 136539
EVT_MENU_RANGE(GOTO_FUNC, GOTO_INCLUDE, StcWindow::OnSubmenu)
EVT_COMMAND(wxID_ANY, wxEVT_COMMAND_TEXT_UPDATED, StcWindow::OnCommand)

EVT_MENU(IDE_STC_ADD_PLOT, StcWindow::OnSubmenu)
EVT_MENU(IDE_STC_ADD_TEXT, StcWindow::OnSubmenu)
EVT_MENU(HOME_MENU_ID, StcWindow::OnSubmenu)        //125933
EVT_MENU(IDE_STC_INDENT_MORE, StcWindow::OnSubmenu) //136975
EVT_MENU(IDE_STC_INDENT_LESS, StcWindow::OnSubmenu) //136975
EVT_MIDDLE_UP(StcWindow::OnMouseMiddleUp)           //137694 m2 paster
EVT_SCROLLWIN(StcWindow::OnWindowScroll)            //135807
END_EVENT_TABLE()


// is the string (from the clipboard ) a rectangular 
// selection (RS) by counting the chars between the newlines
// hmmm this will/may break if there are lines that are shorter.
bool isStringRS(const wxString& str, int* numlines, int* numcols)
{
  *numlines = 0;  // init these
  *numcols = 0;
    if (str.IsEmpty())
        return false; // cheap check

    int nn = 0, len = str.Len(); // get the strlen
  int line = 0;
  int linelen = 0;
  int chcount = 0;
    for (nn = 0; nn < len; nn++) // evaluate all the chars in the string
    {
        if (str.GetChar(nn) == '\n') // we found a newline
	{
            if (linelen == 0)      // were at the end of the 1st line
	    linelen = chcount; // just log the character count
	  else  // check the character count for this line
	    {
                if (linelen != chcount) // the counts are different per line
		return false;           // its not a rectangle, bail
	    }
	  chcount = 0;  // reset character counter for the next line
	  line++;       // increment the line count
	}
      else
	{
	  chcount++; // count characters in the line
	}
    }
  *numlines = line;
  *numcols = linelen;
  return true; // its good
} 

// Get a line from a string from the clipboard string.
bool getRSLine(const wxString& str, int linenum, wxString& linestr)
{
    if (str.IsEmpty())
        return false; // cheap check
  wxChar ch = 0;
  wxString accstr;
    int      nn = 0, len = str.Len();
  int line = 0;
    for (nn = 0; nn < len; nn++)
    {
      ch = str.GetChar(nn);
        if (ch == '\n') // we fount a newline
	{
            if (linenum == line) // we found our line
	    {
	      linestr = accstr; // copy the accumulation
	      return true;
	    }
	  line++; // increment line and then 
	  accstr.Empty(); // clear the accumulation string
	}
      else
	{
            accstr.Append(ch); // accumulate chars
	}
    }
  return false; // fail
} 

std::string StcWindow::GetFilename()
{
    ewView*         viewx = GetView();
    IdeStcDocument* sdoc  = viewx ? (IdeStcDocument*)viewx->GetDocument() : nullptr;
    if (sdoc)
        return sdoc->GetFilename().c_str();
    return "";
}

StcWindow::StcWindow(ewView*        vv,
                     wxWindow*      frameTab,
		     const wxPoint& pos, 
		     const wxSize& size, 
                     signed int     style)
    : wxStyledTextCtrl(frameTab, wxID_ANY, pos, size, style)
    , m_view(vv)
    , m_context_line(-2)
    , m_context_pos(0)
    , m_brace(false)
    , m_fold(false)
    , m_popupmenu(false)
    , m_type_ahead_delay(500)
    , m_highlight_delay(600)
    , // Set highlight delay - for element matching highlighter 135807
    m_match_word()
    , m_highlight_enable(false)
    , m_highlight_match(false)
    , m_match_count_displayed(false)
    , m_mousewheel_lines(4)
    , m_highlightTimer(this, IDE_HIGHLIGHTTIMER)
    , m_typeAheadTimer(this, IDE_TYPEAHEADTIMER)
    , m_mouse_down(false)
    , // variable that keeps track of the mouse down state
    m_clipboard_cleared(true)
    , //(131329)  variable that keeps track of the clipboard
    m_was_debugging(-1)
    , // Keep track of debugging state 135509
    m_prev_lines(-1)
    , //  Keep track of the number of lines
    m_m2Timer(this, -1)
    , ///< Timer to block m2 scroll+paste 137694
    m2_paste_mode(0)
    , m_paste_holdoff(0)
    , ///< mode, holdoff for m2 paste 137694
    m_hyperlink_word_start(-1)
    , m_hyperlink_enabled(false)
    , m_hyperlink_clicked(false)
    , m_ttipTimer(this, -2)
    , m_ttip_move_radius(8)
    , // mouse vibration radius
    m_ttip_exit_point(-1, -1)
    , m_ttip_exit_word_start(-1)
    , m_ttip_once_hidden(false)
    , m_ttip_suppress_till_done(false)
    , m_hyperlink_in_progress(false) // 147926 MEM 2013-05-06
    , m_suppress_chkBox(false)       //SPR162794
    , m_alt_down(false)
    , lspManager(this)
    , lspOptions(lspManager.lspOptions)
{
  if (stgcore::Encryption::IsProtectedProgram())
    lspOptions.disableEverything = true;
  // SetCaretForeground (*wxBLACK);
  // SetCaretPeriod(0);

  /**  Much of the time used by the STC is spent on laying out and drawing 
       text. The same text layout calculations may be performed many times 
       even when the data used in these calculations does not change. To 
       avoid these unnecessary calculations in some circumstances, the line 
       layout cache can store the results of the calculations. The cache in 
       invalidated whenever the underlying data, such as the contents or 
       styling of the document changes.
       Caching the layout of the whole document has the most effect, making 
       dynamic line wrap as much as 20 times faster but this requires 7 times 
       the memory required by the document contents.
       Values for the integer parameter mode:
       * wxSTC_CACHE_NONE performs no caching and is the default.
       * wxSTC_CACHE_CARET caches the layout information for the line containing the caret.
       * wxSTC_CACHE_PAGE caches the layout of the visible lines and the caret line.
       * wxSTC_CACHE_DOCUMENT caches the layout of the entire document. 
       The return value is None.    */
    SetLayoutCache(wxSTC_CACHE_PAGE);
  
  // 'D' 	CTRL 				LINEDUPLICATE
  // 'L' 	CTRL 				LINECUT
  // 'L' 	CTRL+SHIFT 		LINEDELETE
  // 'T' 	CTRL 				LINETRANSPOSE
  // 'T' 	CTRL+SHIFT 		LINECOPY
  // 'U' 	CTRL 				LOWERCASE
  // 'U' 	CTRL 				UPPERCASE
  // Note: The entries 'D', 'L', 'T', 'U' seldom fits anyones need, so simply 
  // remove them with CmdKeyClear if you don't need them.
    CmdKeyClear('D', wxSTC_SCMOD_CTRL);
    CmdKeyClear('L', wxSTC_SCMOD_CTRL);
    CmdKeyClear('L', wxSTC_SCMOD_CTRL | wxSTC_SCMOD_SHIFT);
    CmdKeyClear('T', wxSTC_SCMOD_CTRL);
    CmdKeyClear('T', wxSTC_SCMOD_CTRL | wxSTC_SCMOD_SHIFT);
    CmdKeyClear('U', wxSTC_SCMOD_CTRL);
  
  /// clear out all style information... 
  StyleClearAll();
//   // want variable width font or fix width or user selected ???
//   for (int ii = wxSTC_C_DEFAULT; ii <= wxSTC_C_GLOBALCLASS; ++ii)
//     {
//       StyleSetFaceName(ii,  _T("mono") ); //  _T("Arial"));
//       StyleSetSize(ii, DEFFONTSIZE );
//     }
  
    SetLexer(wxSTC_LEX_NULL); // dont hardcode to c++
    SetKeyWords(0, defaultwordlist);
  // Clicking the right button on the mouse pops up a short default editing menu. 
  // This may be turned off with UsePopUp (false). If you turn it off, context menu 
  // commands will not be handled by Scintilla, so the parent of the Scintilla window 
  // will have the opportunity to handle it. 
    UsePopUp(false);
  
  // to detect when the doc is modified
    SetModEventMask(wxSTC_MOD_INSERTTEXT | wxSTC_MOD_DELETETEXT);
  
  
  Colourise(0, -1);

  wxBitmap m_bitmap = wxNullBitmap;

  //   MarkerDefine (BREAK_SET_PENDING, wxSTC_MARK_SMALLRECT );  // wxSTC_MARK_DOTDOTDOT
  //   MarkerSetBackground ( BREAK_SET_PENDING, *wxLIGHT_GREY );
  //   MarkerSetForeground ( BREAK_SET_PENDING, *wxBLACK );
    MarkerDefine(BREAK_SET_PENDING, wxSTC_MARK_PIXMAP);
    m_bitmap = wxBitmap(breakpoint_pend);
    if (!m_bitmap.IsOk())
        m_bitmap = wxArtProvider::GetBitmap(wxART_INFORMATION, wxART_OTHER, wxSize(16, 16));
    MarkerDefineBitmap(BREAK_SET_PENDING, m_bitmap);
  
  //   MarkerDefine (BREAK_SET_DISABLE, wxSTC_MARK_CIRCLE  );    // wxSTC_MARK_MINUS
  //   MarkerSetBackground ( BREAK_SET_DISABLE, *wxLIGHT_GREY );
  //   MarkerSetForeground ( BREAK_SET_DISABLE, *wxBLACK );
    MarkerDefine(BREAK_SET_DISABLE, wxSTC_MARK_PIXMAP);
    m_bitmap = wxBitmap(breakpoint_unset);
    if (!m_bitmap.IsOk())
        m_bitmap = wxArtProvider::GetBitmap(wxART_INFORMATION, wxART_OTHER, wxSize(16, 16));
    MarkerDefineBitmap(BREAK_SET_DISABLE, m_bitmap);
  
  //   MarkerDefine (BREAK_SET_ENABLE, wxSTC_MARK_CIRCLE );     // wxSTC_MARK_PLUS
  //   MarkerSetBackground ( BREAK_SET_ENABLE, *wxRED );
  //   MarkerSetForeground ( BREAK_SET_ENABLE, *wxBLACK );
    MarkerDefine(BREAK_SET_ENABLE, wxSTC_MARK_PIXMAP);
    m_bitmap = wxBitmap(breakpoint_set);
    if (!m_bitmap.IsOk())
        m_bitmap = wxArtProvider::GetBitmap(wxART_INFORMATION, wxART_OTHER, wxSize(16, 16));
    MarkerDefineBitmap(BREAK_SET_ENABLE, m_bitmap);

    MarkerDefine(BREAK_POSITION, wxSTC_MARK_ARROW);
    MarkerSetBackground(BREAK_POSITION, wxTheColourDatabase->Find(_T("AQUAMARINE"))); // *wxCYAN
    MarkerSetForeground(BREAK_POSITION, *wxBLACK);
  
  //   MarkerDefine (GENERAL_ERROR, wxSTC_MARK_ROUNDRECT ); // wxSTC_MARK_CIRCLE
  //   MarkerSetBackground ( GENERAL_ERROR, *wxRED );
  //   MarkerSetForeground ( GENERAL_ERROR, *wxBLACK );
    MarkerDefine(GENERAL_ERROR, wxSTC_MARK_PIXMAP);
    MarkerDefineBitmap(GENERAL_ERROR, wxArtProvider::GetBitmap(wxART_ERROR, wxART_OTHER, wxSize(16, 16)));

  //   MarkerDefine (GENERAL_WARNING, wxSTC_MARK_ROUNDRECT ); 
  //   MarkerSetBackground ( GENERAL_WARNING, wxTheColourDatabase->Find(_T("YELLOW")) );
  //   MarkerSetForeground ( GENERAL_WARNING, *wxBLACK );
    MarkerDefine(GENERAL_WARNING, wxSTC_MARK_PIXMAP);
    MarkerDefineBitmap(GENERAL_WARNING, wxArtProvider::GetBitmap(wxART_WARNING, wxART_OTHER, wxSize(16, 16)));
  
    MarkerDefine(GENERAL_SPARE1, wxSTC_MARK_EMPTY);
    MarkerDefine(GENERAL_SPARE2, wxSTC_MARK_EMPTY);
    MarkerDefine(GENERAL_SPARE3, wxSTC_MARK_EMPTY);

  //This removes markers of the given number from all lines.
  //If markerNumber is -1, it deletes all markers from all lines.  
    MarkerDeleteAll(-1);

    SetMarginType(M_LINENUM, wxSTC_MARGIN_NUMBER); // By convention, margin 0 is used for line numbers
    SetMarginType(M_BRKPTS, wxSTC_MARGIN_SYMBOL);  // and the next two are used for symbols
    SetMarginType(M_FOLD, wxSTC_MARGIN_SYMBOL);    //125664 and the next two are used for symbols

  //Line number margins widths should take into account the number of lines in the 
  // document and the line number style. You could use something like 
  // TextWidth (wxSCI_STYLE_LINENUMBER, "_99999") to get a suitable width.
    SetMarginWidth(M_LINENUM, 0); // turn off line numbers
    SetMarginWidth(M_BRKPTS, 22); // turn on breakpoint/compile markers
  //  SetMarginRight(18); // compile warn, error markers -- no effect
  if (m_fold)
        SetMarginWidth(M_FOLD, M_FOLD_WIDTH); //125664 fold pixmap widths  136539 changed to 14px
  else
        SetMarginWidth(M_FOLD, 0); //125664 fold pixmap widths
  
    SetMarginMask(M_LINENUM, 0);                  // turn off markers for line nums???
    SetMarginMask(M_BRKPTS, ~wxSTC_MASK_FOLDERS); // 0xFF); //0x7 ); // turn on the first 8 markers
    SetMarginMask(M_FOLD, wxSTC_MASK_FOLDERS);    //125664 fold pixmap widths

  SetMarginSensitive(M_LINENUM, false); // don't mouse in line numbers
  SetMarginSensitive(M_BRKPTS, true); // allow mouse clicks in markers for files which can allow breakpoints
  if (m_fold)
    {
      SetMarginSensitive(M_FOLD, true); //125664 fold pixmap widths
        SetFoldFlags(wxSTC_FOLDFLAG_LINEAFTER_CONTRACTED); //136539
    }
  else
    SetMarginSensitive(M_FOLD, false); //125664 fold pixmap widths
  
  // Set linenumber margin area color -- (135062)
    StyleSetBackground(wxSTC_STYLE_LINENUMBER, LineNumberColorStr); // very light blue

  // Connect highlight delay timer 135807
    Connect(IDE_HIGHLIGHTTIMER, wxEVT_TIMER, wxTimerEventHandler(StcWindow::OnTimerHighlight), NULL, this);

  // Connect type-ahead delay timer 135509
    Connect(IDE_TYPEAHEADTIMER, wxEVT_TIMER, wxTimerEventHandler(StcWindow::OnTimerTypeAhead), NULL, this);
    Connect(IDE_UPDATENOTIFICATIONTIMER, wxEVT_TIMER, wxTimerEventHandler(StcWindow::OnUpdateNotification), NULL, this);

    Connect(m_m2Timer.GetId(), wxEVT_TIMER, wxTimerEventHandler(StcWindow::OnM2ScrollPaste), NULL, this);

    Connect(m_ttipTimer.GetId(), wxEVT_TIMER, wxTimerEventHandler(StcWindow::OnToolTipTimer), NULL, this);

  // Set smart highlight indicator (roundbox overrides the T-shape indicator) 135807
  IndicatorSetStyle(1, wxSTC_INDIC_ROUNDBOX);

    IndicatorSetStyle(0, wxSTC_INDIC_ROUNDBOX);         //AA.
  IndicatorSetForeground(0, wxColour("BLUE VIOLET")); //AA.//"SKY BLUE"//"CADET BLUE" //BLUE VIOLET//"LIGHT BLUE"

  // Set other indicator colors 135807
  //IndicatorSetForeground(0, wxColour("ORANGE")); // Squiggle Warning (orange)
//IndicatorSetForeground(0, wxColour("RED"));    // Squiggle Error (red)
  IndicatorSetForeground(2, wxColour("BLUE"));   // Underline hyperlink (blue)

  // Hotspots disabled by default!
  StyleSetHotSpot(wxSTC_C_PREPROCESSOR, false);
  StyleSetHotSpot(wxSTC_C_IDENTIFIER, false);
  StyleSetHotSpot(wxSTC_C_WORD2, false);
}

/** ApplyConfig is a helper function to push the config
 *  settings into the window. This code is called from
 *  setupCMode and OnUpdate
 */
void StcWindow::ApplyConfig()
{
  IdeStcDocument* docx = GetStcDocument();
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "001 S::ApplyConfig() \n");
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "StcWindow::ApplyConfig() %s \n", wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

  // get settings from config 
    IdeFrame* frame = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
    if (frame)
  {
    int fontsize = frame->GetSettings()->GetLong("/TextEditor/FontSize");
    wxString fontname = frame->GetSettings()->GetString("/TextEditor/FontName");
    // is this risky doing this here?
        for (int ii = wxSTC_C_DEFAULT; ii <= wxSTC_C_GLOBALCLASS; ++ii)
    {
            StyleSetFaceName(ii, fontname); // "mono", "Arial"
            StyleSetSize(ii, fontsize);
    }

        StyleSetFaceName(wxSTC_STYLE_BRACELIGHT, fontname); // "mono", "Arial"
        StyleSetSize(wxSTC_STYLE_BRACELIGHT, fontsize);

        StyleSetFaceName(wxSTC_STYLE_BRACEBAD, fontname); // "mono", "Arial"
        StyleSetSize(wxSTC_STYLE_BRACEBAD, fontsize);

        StyleSetFaceName(wxSTC_STYLE_BRACELIGHT, fontname); // "mono", "Arial"
        StyleSetSize(wxSTC_STYLE_BRACELIGHT, fontsize);

    // turn on droning ... err I mean dwelling
        SetMouseDwellTime(frame->GetSettings()->GetLong("/TextEditor/DwellTime")); // 1275 milliseconds

    // Get type-ahead help delay - default 500ms 135509
    m_type_ahead_delay = frame->GetSettings()->GetLong("/TextEditor/TypeAheadDelay");

        if (frame->GetSettings()->GetBool("/TextEditor/LineNumbers"))
        {
      // Set linenumber margin width based on linecount (135062)
      // Add one char to linecount width to be safe
      int num_lines = GetLineCount();
            int width     = TextWidth(wxSTC_STYLE_LINENUMBER, wxString::Format("_%d", num_lines));
      SetMarginWidth(M_LINENUM, width);
    }
        else
            SetMarginWidth(M_LINENUM, 0);

    //SetIndent (8); // make it default to tabwidth, which is defaulted to 8 characters.
        SetIndent(frame->GetSettings()->GetLong("/TextEditor/IndentWidth"));
        SetTabWidth(frame->GetSettings()->GetLong("/TextEditor/TabWidth"));

        if (frame->GetSettings()->GetBool("/TextEditor/UseTabs")) //
    {
      SetUseTabs(true); 
      SetTabIndents(1); 
    }
    else
    {
      SetUseTabs(false); 
      SetTabIndents(0); 
    }
        SetViewEOL(frame->GetSettings()->GetBool("/TextEditor/EOLVisible"));
        SetViewWhiteSpace(frame->GetSettings()->GetBool("/TextEditor/WSVisible"));
        if (frame->GetSettings()->GetBool("/TextEditor/WordWrap"))
      SetWrapMode(1);
        else
            SetWrapMode(0);


    // Sets the line ending mode for the active Document to the integer value eolMode. It is 
    // important to realize that this is NOT a global setting, but is done on a 
    // document-by-document basis. 

    //oi! we have LFs! SetEOLMode( wxSTC_EOL_CR );
    SetEOLMode( wxSTC_EOL_LF );
    //SetViewEOL(true);  
    wxString colorString = frame->GetSettings()->GetColorString("/TextEditor/TooltipBackground[COLOR]");
    wxColour bgColor = wxTheColourDatabase->Find(colorString);
        if (!bgColor.Ok())
    {
      bgColor.Set(colorString);
    }
        CallTipSetBackground(bgColor);

    colorString = frame->GetSettings()->GetColorString("/TextEditor/TooltipForeground[COLOR]");
    wxColour fgColor = wxTheColourDatabase->Find(colorString);
        if (!fgColor.Ok())
    {
      fgColor.Set(colorString);
    }
        CallTipSetForeground(fgColor);

        m_fold = frame->GetSettings()->GetBool("/TextEditor/EnableCodeFolding"); // 125664
    if (m_fold)
      {
            SetMarginWidth(M_FOLD, M_FOLD_WIDTH);              //125664 fold pixmap widths
	SetMarginSensitive(M_FOLD, true); //125664 fold pixmap widths
            SetFoldFlags(wxSTC_FOLDFLAG_LINEAFTER_CONTRACTED); // 136539
      }
    else
      {
            SetMarginWidth(M_FOLD, 0);         //125664 fold pixmap widths
	SetMarginSensitive(M_FOLD, false); //125664 fold pixmap widths
      }

        m_brace = frame->GetSettings()->GetBool("/TextEditor/BraceMatch"); // 125664

    //Enable highlighting of matching elements 135807
    m_highlight_enable = frame->GetSettings()->GetBool("/TextEditor/HighlightMatchingElements");

    // Get smart highlight indicator color 135807
    wxString colorStr = frame->GetSettings()->GetColorString("/TextEditor/HighlightMatchColor[COLOR]");
    wxColour useColor = wxTheColourDatabase->Find(colorStr);
        if (!useColor.Ok())
            useColor.Set(colorStr);
    IndicatorSetForeground(1, useColor); // Dark Blue (30% alpha)
  //IndicatorSetAlpha(1, 100);           // Alpha doesn't exist in wx2.8.9  :(

    // Get number of lines to scroll with the mousewheel 135807
        m_mousewheel_lines = frame->GetSettings()->GetLong("/TextEditor/MouseWheelLines");

        IdeStcView* viewx = (IdeStcView*)GetView(); // 126103
    if (viewx)
            viewx->SetCalltipDuration(frame->GetSettings()->GetLong("/TextEditor/DwellDuration"));

    // Get folding style from user.  Make sure it's valid.  136539
    signed int fold_style = frame->GetSettings()->GetLong("/TextEditor/FoldingStyle");
        if (fold_style < 1)
            fold_style = 1;
        if (fold_style > N_FOLDING_STYLES)
            fold_style = N_FOLDING_STYLES;
        for (int i = 0; i < N_FOLDER_STATES; i++)
        {
            MarkerDefine(FoldingMarkerArray[0][i], FoldingMarkerArray[fold_style][i], wxT("WHITE"), wxT("BLACK"));
    }

    //SetIndentationGuides(true);  // Broken in wx2.8.9 version of Scintilla

        m2_paste_mode = frame->GetSettings()->GetLong("/TextEditor/M2PasteMode");

    // Get cursor line background color preferences
    colorStr = wxEmptyString;
    useColor = wxNullColour;
    SetCaretLineVisible(frame->GetSettings()->GetBool("/TextEditor/EnableCursorLine"));     // Enable or Disable
    colorStr = frame->GetSettings()->GetColorString("/TextEditor/CursorLineColor[COLOR]");  // Color
    useColor = wxTheColourDatabase->Find(colorStr);
        if (!useColor.Ok())
            useColor.Set(colorStr);
    SetCaretLineBackground(useColor);
    signed int cursor_line_alpha = frame->GetSettings()->GetLong("/TextEditor/CursorLineAlpha");  // Alpha
        if (cursor_line_alpha > 255)
            cursor_line_alpha = 255;
        if (cursor_line_alpha < 0)
            cursor_line_alpha = 0;
        SetCaretLineBackAlpha(cursor_line_alpha);

    // Force a redraw of the entire STC to update style changes  136539
    Colourise(0, -1);

        // Guided Programming Options
        lspManager.ReadConfig(frame, viewx);
  }
}


/** SetupCMode() is the function to call when the file is determined to be a c source code or
header file, it enables all the goodies like syntax hilighting, autocompletion, calltips, tagging
*/
void StcWindow::SetStcBackgroundColor(wxColour useColor)
{
  IdeStcDocument* docx = GetStcDocument();
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "002 S::SetStcBackgroundColor()\n");
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "StcWindow::SetStcBackgroundColor() %s\n", wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());
 
 
  //StyleClearAll();

   StyleSetBackground(wxSTC_STYLE_DEFAULT, useColor);
   StyleSetBackground(wxSTC_C_DEFAULT, useColor);

    StyleSetBackground(wxSTC_C_COMMENT, useColor);

    StyleSetBackground(wxSTC_C_COMMENTLINE, useColor);

    StyleSetBackground(wxSTC_C_COMMENTDOC, useColor);

    StyleSetBackground(wxSTC_C_NUMBER, useColor);

    StyleSetBackground(wxSTC_C_WORD, useColor);

    StyleSetBackground(wxSTC_C_STRING, useColor);

    StyleSetBackground(wxSTC_C_CHARACTER, useColor);

    StyleSetBackground(wxSTC_C_UUID, useColor);

    StyleSetBackground(wxSTC_C_PREPROCESSOR, useColor);

    StyleSetBackground(wxSTC_C_OPERATOR, useColor);

    StyleSetBackground(wxSTC_C_IDENTIFIER, useColor);

    StyleSetBackground(wxSTC_C_STRINGEOL, useColor);

    StyleSetBackground(wxSTC_C_VERBATIM, useColor);

    StyleSetBackground(wxSTC_C_REGEX, useColor);

    StyleSetBackground(wxSTC_C_COMMENTLINEDOC, useColor);

    StyleSetBackground(wxSTC_C_WORD2, useColor);

    StyleSetBackground(wxSTC_C_COMMENTDOCKEYWORD, useColor);

    StyleSetBackground(wxSTC_C_COMMENTDOCKEYWORDERROR, useColor);

    StyleSetBackground(wxSTC_C_GLOBALCLASS, useColor);

  // make sure the defaults are as hardcoded.
  StyleSetBackground(wxSTC_STYLE_BRACELIGHT, BraceHilightColor); // brace highlight
  StyleSetBackground(wxSTC_STYLE_BRACEBAD, BadBraceHilightColor); // brace bad highlight
}
void StcWindow::SetupCMode()
{
  IdeStcDocument* docx = GetStcDocument();
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "003 S::SetupCMode() %s\n", wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "StcWindow::SetupCMode() %s\n", wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());
 
    SetLexer(wxSTC_LEX_CPP); // hardcode to c++

  /// TODO: StcWindow::SetupCMode need to add these colors to config preferences and then
  /// move the setting to the ApplyConfig. Did it in 125804.
    IdeFrame* frame = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);

  // we need to do the background color first, so the rest of the changes dont
  // change the background color value 
  wxString colorStr = frame->GetSettings()->GetColorString("/TextEditor/BackgroundColor[COLOR]");
  wxColour useColor = wxTheColourDatabase->Find(colorStr);
    if (!useColor.Ok())
        useColor.Set(colorStr);
  SetStcBackgroundColor(useColor);
  
  // Make sure the cursor color is easily visible against the 
  // STC background color.  If the STC BG is darker than ~medium gray, 
  // then set a light colored cursor.  137068
  if (((int)useColor.Blue() + (int)useColor.Green() + (int)useColor.Red()) < 350)
    SetCaretForeground(LightCursorColor);
  else
    SetCaretForeground(DarkCursorColor);

  colorStr = frame->GetSettings()->GetColorString("/TextEditor/SyntaxHilight/DefaultColor[COLOR]");
  useColor = wxTheColourDatabase->Find(colorStr);
    if (!useColor.Ok())
        useColor.Set(colorStr);
  StyleSetForeground(wxSTC_C_DEFAULT, useColor);
 
    colorStr = frame->GetSettings()->GetColorString("/TextEditor/SyntaxHilight/CommentColor[COLOR]");
  useColor = wxTheColourDatabase->Find(colorStr);
    if (!useColor.Ok())
        useColor.Set(colorStr);
    StyleSetForeground(wxSTC_C_COMMENT, useColor);

  colorStr = frame->GetSettings()->GetColorString("/TextEditor/SyntaxHilight/CommentLineColor[COLOR]");
  useColor = wxTheColourDatabase->Find(colorStr);
    if (!useColor.Ok())
        useColor.Set(colorStr);
    StyleSetForeground(wxSTC_C_COMMENTLINE, useColor);

  colorStr = frame->GetSettings()->GetColorString("/TextEditor/SyntaxHilight/CommentDocColor[COLOR]");
  useColor = wxTheColourDatabase->Find(colorStr);
    if (!useColor.Ok())
        useColor.Set(colorStr);
    StyleSetForeground(wxSTC_C_COMMENTDOC, useColor);

  colorStr = frame->GetSettings()->GetColorString("/TextEditor/SyntaxHilight/NumberColor[COLOR]");
  useColor = wxTheColourDatabase->Find(colorStr);
    if (!useColor.Ok())
        useColor.Set(colorStr);
    StyleSetForeground(wxSTC_C_NUMBER, useColor);

  colorStr = frame->GetSettings()->GetColorString("/TextEditor/SyntaxHilight/WordColor[COLOR]");
  useColor = wxTheColourDatabase->Find(colorStr);
    if (!useColor.Ok())
        useColor.Set(colorStr);
    StyleSetForeground(wxSTC_C_WORD, useColor);

  colorStr = frame->GetSettings()->GetColorString("/TextEditor/SyntaxHilight/StringColor[COLOR]");
  useColor = wxTheColourDatabase->Find(colorStr);
    if (!useColor.Ok())
        useColor.Set(colorStr);
    StyleSetForeground(wxSTC_C_STRING, useColor);

  colorStr = frame->GetSettings()->GetColorString("/TextEditor/SyntaxHilight/CharacterColor[COLOR]");
  useColor = wxTheColourDatabase->Find(colorStr);
    if (!useColor.Ok())
        useColor.Set(colorStr);
    StyleSetForeground(wxSTC_C_CHARACTER, useColor);

  colorStr = frame->GetSettings()->GetColorString("/TextEditor/SyntaxHilight/UuidColor[COLOR]");
  useColor = wxTheColourDatabase->Find(colorStr);
    if (!useColor.Ok())
        useColor.Set(colorStr);
    StyleSetForeground(wxSTC_C_UUID, useColor);

  colorStr = frame->GetSettings()->GetColorString("/TextEditor/SyntaxHilight/PreprocessorColor[COLOR]");
  useColor = wxTheColourDatabase->Find(colorStr);
    if (!useColor.Ok())
        useColor.Set(colorStr);
    StyleSetForeground(wxSTC_C_PREPROCESSOR, useColor);

  colorStr = frame->GetSettings()->GetColorString("/TextEditor/SyntaxHilight/OperatorColor[COLOR]");
  useColor = wxTheColourDatabase->Find(colorStr);
    if (!useColor.Ok())
        useColor.Set(colorStr);
    StyleSetForeground(wxSTC_C_OPERATOR, useColor);

  colorStr = frame->GetSettings()->GetColorString("/TextEditor/SyntaxHilight/IdentifierColor[COLOR]");
  useColor = wxTheColourDatabase->Find(colorStr);
    if (!useColor.Ok())
        useColor.Set(colorStr);
    StyleSetForeground(wxSTC_C_IDENTIFIER, useColor);
 
  colorStr = frame->GetSettings()->GetColorString("/TextEditor/SyntaxHilight/StringEOLColor[COLOR]");
  useColor = wxTheColourDatabase->Find(colorStr);
    if (!useColor.Ok())
        useColor.Set(colorStr);
    StyleSetForeground(wxSTC_C_STRINGEOL, useColor);
 
  colorStr = frame->GetSettings()->GetColorString("/TextEditor/SyntaxHilight/VerbatimColor[COLOR]");
  useColor = wxTheColourDatabase->Find(colorStr);
    if (!useColor.Ok())
        useColor.Set(colorStr);
    StyleSetForeground(wxSTC_C_VERBATIM, useColor);
 
  colorStr = frame->GetSettings()->GetColorString("/TextEditor/SyntaxHilight/RegexColor[COLOR]");
  useColor = wxTheColourDatabase->Find(colorStr);
    if (!useColor.Ok())
        useColor.Set(colorStr);
    StyleSetForeground(wxSTC_C_REGEX, useColor);
 
  colorStr = frame->GetSettings()->GetColorString("/TextEditor/SyntaxHilight/CommentLDocColor[COLOR]");
  useColor = wxTheColourDatabase->Find(colorStr);
    if (!useColor.Ok())
        useColor.Set(colorStr);
    StyleSetForeground(wxSTC_C_COMMENTLINEDOC, useColor);
 
  colorStr = frame->GetSettings()->GetColorString("/TextEditor/SyntaxHilight/Word2Color[COLOR]");
  useColor = wxTheColourDatabase->Find(colorStr);
    if (!useColor.Ok())
        useColor.Set(colorStr);
    StyleSetForeground(wxSTC_C_WORD2, useColor);
 
  colorStr = frame->GetSettings()->GetColorString("/TextEditor/SyntaxHilight/CommentDKeyColor[COLOR]");
  useColor = wxTheColourDatabase->Find(colorStr);
    if (!useColor.Ok())
        useColor.Set(colorStr);
    StyleSetForeground(wxSTC_C_COMMENTDOCKEYWORD, useColor);
 
  colorStr = frame->GetSettings()->GetColorString("/TextEditor/SyntaxHilight/CommentDKErrColor[COLOR]");
  useColor = wxTheColourDatabase->Find(colorStr);
    if (!useColor.Ok())
        useColor.Set(colorStr);
    StyleSetForeground(wxSTC_C_COMMENTDOCKEYWORDERROR, useColor);
 
  colorStr = frame->GetSettings()->GetColorString("/TextEditor/SyntaxHilight/GlobalClassColor[COLOR]");
  useColor = wxTheColourDatabase->Find(colorStr);
    if (!useColor.Ok())
        useColor.Set(colorStr);
    StyleSetForeground(wxSTC_C_GLOBALCLASS, useColor);
  // StyleSetBold(wxSTC_H_ATTRIBUTEUNKNOWN, true);
  // StyleSetBold(wxSTC_H_ENTITY, true);
  
  // how do we get these used?
    SetKeyWords(0, CppWordlist1);
    SetKeyWords(1, CppWordlist2);
    SetKeyWords(2, CppWordlist3);

  // Folding style choices
  SetStyleBits(5);                       // 125664 used to enable code folding
    SetProperty("fold", "1");              // 125664
  SetProperty("fold.comment", "1");      // 125664
  SetProperty("fold.preprocessor", "1"); // 125664
    if (frame->GetSettings()->GetBool("/TextEditor/FoldWhitespace"))
    SetProperty("fold.compact", "1");      // 136539  fold whitespace
  else
    SetProperty("fold.compact", "0");      // 136539  don't fold whitespace

  // brace hilighting from http://www.flamerobin.org/dokuwiki/doku.php?id=wiki:stc
  StyleSetBackground(wxSTC_STYLE_BRACELIGHT, BraceHilightColor); // brace highlight
  StyleSetBackground(wxSTC_STYLE_BRACEBAD, BadBraceHilightColor); // brace bad highlight
  StyleSetBold(wxSTC_STYLE_BRACELIGHT, TRUE);
  StyleSetBold(wxSTC_STYLE_BRACEBAD, TRUE);
  
  // turn on autocomplete
  AutoCompSetIgnoreCase(true);
  AutoCompSetAutoHide(true);

  ApplyConfig();  

  SetHotspotActiveForeground(true, wxColour("BLUE"));
  SetHotspotActiveUnderline(true);
}

// remove direct variable accesses in event handlers 137694
int StcWindow::GetTypeAheadDelay() const { return m_type_ahead_delay; }
int StcWindow::GetHighlightDelay() const  { return m_highlight_delay; }
bool StcWindow::GetHighlightEnable() const  { return m_highlight_enable; }
bool StcWindow::GetHighlightMatch() const { return m_highlight_match; } 
bool StcWindow::GetMatchCountDisplayed() const  { return m_match_count_displayed; }
int StcWindow::GetMousewheelLines() const { return m_mousewheel_lines; } 
bool StcWindow::GetMouseDown() const  { return m_mouse_down; }
bool StcWindow::GetClipboardCleared() const  { return m_clipboard_cleared; }
int StcWindow::GetWasDebugging() const  { return m_was_debugging; }
int StcWindow::GetPrevLines() const  { return m_prev_lines; }
void StcWindow::StartHighlightTimer() { m_highlightTimer.Start(GetHighlightDelay(), true); }
void StcWindow::Start2HighlightTimer() { m_highlightTimer.Start(25, true); }
void StcWindow::StopHighlightTimer() {  m_highlightTimer.Stop(); }
void StcWindow::StartTypeAheadTimer() { m_typeAheadTimer.Start(GetTypeAheadDelay(), true); }
void StcWindow::SetMatchCountDisplayed(bool val) { m_match_count_displayed = val; }
void StcWindow::SetPrevLines(int val) { m_prev_lines = val; }
void StcWindow::SetClipboardCleared(bool val) { m_clipboard_cleared = val; }
void StcWindow::SetWasDebugging(int val) { m_was_debugging = val; }
void StcWindow::SetHighlightMatch(bool val) { m_highlight_match = val; } 
bool StcWindow::HighlightTimerRunning() const { return m_highlightTimer.IsRunning(); }
void StcWindow::SetMouseDown(bool val) { m_mouse_down = val; }
 // 137694 trap m2 scroll + paste 
void StcWindow::SetM2PasteHoldoff(int val) { m_paste_holdoff = val; }
int StcWindow::GetM2PasteMode() const { return m2_paste_mode; }
int StcWindow::GetM2PasteHoldoff() const  { return m_paste_holdoff; }

void StcWindow::StartM2PasteTimer()  // 137694 trap m2 scroll + paste
{
  IdeStcDocument* docx = GetStcDocument();
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "333 S::StartM2PasteTimer() cpos=%d, mode=%d, holdoff=%d\n",
                GetCurrentPos(), GetM2PasteMode(), GetM2PasteHoldoff());
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "StcWindow::StartM2PasteTimer() %s\n", wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

    m_m2Timer.Start(M2PASTE_WAIT, wxTIMER_ONE_SHOT);
    SetM2PasteHoldoff(1); // dont allow m2 paste at this time...
}

// 142511
QueuedPlotCache::QueuedPlotCache(const wxString& word, const wxString& filename, int line, int pos, int args, int max_attempts)
    : m_word(word)
    , m_filename(filename)
    , m_line(line)
    , m_pos(pos)
    , m_args(args)
    , m_num_attempts(max_attempts)
{
}

// 142511
bool SimplePlotCache::PlotCached()
{
    IdeFrame*       frame = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
    IdeApplication* app   = (IdeApplication*)wxTheApp;
  m_num_attempts--;

    if (frame && app)
  {
    IdePlotDocument* plotdoc = NULL;
        ewDocManager*    docmgr  = frame->GetDocManager();
        plotdoc                  = (IdePlotDocument*)docmgr->FindDocument(app->PlotWsName(0), ewDOCVIEW_SERVICE);
        SharedMemory::lock tryShmLock {SharedMemory::try_to_lock};
        if (plotdoc == NULL && tryShmLock) // is the semaphore avaliable?
    { // put in a block, incase we have to gate it.
            plotdoc = (IdePlotDocument*)docmgr->CreateService(app->PlotWsName(0), wxDOC_SILENT, ewOS_UNKNOWN);
        }

        if (plotdoc)
        {
            // stop timer
            plotdoc->AddUserPlot(m_word, m_filename, m_line, m_pos, m_args);
            return true;
        }
        else
        {
            frame->UnisonStatusText(wxT("Cannot display plot when system is busy."), USTATUS_SHORT);

            // do it again?
        }
    }

    // will tell caller this queued item has expired
    return (m_num_attempts <= 0);
}

// 142511
bool TextPlotCache::PlotCached()
{
    IdeFrame*       frame = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
    IdeApplication* app   = (IdeApplication*)wxTheApp;
  m_num_attempts--;

    if (frame && app)
  {
    IdePlotDocument* plotdoc = NULL;
        ewDocManager*    docmgr  = frame->GetDocManager();
        plotdoc                  = (IdePlotDocument*)docmgr->FindDocument(app->PlotWsName(0), ewDOCVIEW_SERVICE);
        SharedMemory::lock tryShmLock {SharedMemory::try_to_lock};
        if (plotdoc == NULL && tryShmLock) // is the semaphore avaliable?
    { // put in a block, incase we have to gate it.
            plotdoc = (IdePlotDocument*)docmgr->CreateService(app->PlotWsName(0), wxDOC_SILENT, ewOS_UNKNOWN);
        }

        if (plotdoc)
        {
            // stop timer
            plotdoc->AddUserText(m_word, m_filename, m_line, m_pos, m_args);
            return true;
        }
        else
        {
            frame->UnisonStatusText(wxT("Cannot display plot when system is busy."), USTATUS_SHORT);

            // do it again?
        }
    }
    // will tell caller this queued item has expired
    return (m_num_attempts <= 0);
}


void StcWindow::OnM2ScrollPaste(wxTimerEvent&)
{
    SetM2PasteHoldoff(0); // allow pasting if we havent been scrolling with m2

    IdeStcDocument* docx = GetStcDocument();
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "334 S::OnM2ScrollPaste () mode=%d, holdoff=%d\n", GetM2PasteMode(), GetM2PasteHoldoff());
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "StcWindow::OnM2ScrollPaste () %s \n", wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());
}


// line where the context menu was last brought up, or margin clicked
// for use in the method to handle commands issued from popup menus
// NOTE - this is 0 line number relative, not 1 line number relative.
int StcWindow::getContextLine() 
{
  return m_context_line;
}

int StcWindow::getContextPos() 
{
  return m_context_pos;
}

// return bracematch flag  125664 
bool StcWindow::GetConfigBrace()  
{
  return m_brace;
}


void StcWindow::OnFocusWindow(wxFocusEvent& event)
{ 	
  IdeStcDocument* docx = GetStcDocument();
  // SPR 140337 MEM Added check for valid pointers. When the window is closed using the tab,
  // there is a race condition. Don't focus the window if the pointer are NULL.
    if (docx == NULL)
  {
    return;
  }

    if (docx->internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "004 S::OnFocusWindow(%d)  %s\n", event.GetId(), (event.GetId() == wxEVT_SET_FOCUS) ? "SET" : "KILL");
    if (docx->internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "StcWindow::OnFocusWindow (%d) %s\n",
                event.GetId(), wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

  // Before doing anything we need to be sure that tooltips are hidden.and hotspots are disabled
  HideToolTip();
  FinishHotSpot();
  m_ttip_exit_word_start = -1;

    IdeFrame* frame = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);

  bool skippy = true;
  // tell the docmanager that this is the focused view
    ewView* viewx = GetView();
    if (viewx)
    {
        ewDocManager* edm = viewx->GetDocumentManager();
      if (edm)
	{
          if (event.GetId() == wxEVT_SET_FOCUS)
          {
                edm->ActivateView(viewx, true);
	      //     event.Skip();
          }
        }
        if (event.GetEventType() == wxEVT_SET_FOCUS && !frame->GetExtModifDecetLock())
        {
      bool detectedExtMod = false; // 2012-04-18 MEM 142201
		  frame->SetExtModifDecetLock(true);
		  viewx->GetDocument()->DetectExternalModification(detectedExtMod);
		  frame->SetExtModifDecetLock(false);
	  }
    }

  /// @warn MUST skip here or else the caret goes away!
  event.Skip(skippy);
}

/*
 * Catch M1 up/down events and mouse motion
 * Use this to clear the global clipboard when
 * the user makes a selection (131329)
 */
void StcWindow::OnMouse(wxMouseEvent& event)
{
  bool skippy = true;
  IdeStcDocument* docx = GetStcDocument();
    if (docx && docx->internal_debug() & DEBUGSTC_RT1)
        fprintf(stderr, "005 S:::OnMouse (%d) mode=%d, holdoff=%d \n", event.GetId(), GetM2PasteMode(), GetM2PasteHoldoff());
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "StcWindow::OnMouse (%d) %s\n",
                event.GetId(), wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());
 
   // Before doing anything we need to be sure that tooltips are hidden.
   //HideToolTip();

  // M1 DOUBLE-CLICK
    if (event.ButtonDClick(wxMOUSE_BTN_LEFT))
    {
    int mypos         = GetCurrentPos();
    int word_srt      = WordStartPosition(mypos, true);
    int word_end      = WordEndPosition(mypos, true);
 
        wxString my_word = GetTextRange(word_srt, word_end);
    int word_sz       = my_word.size();

        if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
            fprintf(stderr, "005a S::OnMouse()  %s,%s, %d,%d,%d,`%s`,%d\n",
                    GetMouseDown() ? "t" : "f", GetClipboardCleared() ? "t" : "f",
                    mypos, word_srt, word_end, my_word.c_str(), word_sz);

        if (my_word != wxEmptyString)
        {
      // Search whole file and count matches
      int cnt = 0, new_loc = 0;
      int srt_pos = 0;
      int end_pos = GetLength();
            while (new_loc != -1)
            {
                new_loc = FindText(srt_pos, end_pos, my_word, wxSTC_FIND_WHOLEWORD | wxSTC_FIND_MATCHCASE);
        //wxLogMessage( wxT("OnMouse() srt_pos: %d end_pos: %d Match loc: %d" ), srt_pos, end_pos, new_loc);
                if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
                    fprintf(stderr, "005b S::OnMouse() `%s` %d,%d Match loc: %d\n", my_word.c_str(), srt_pos, end_pos, new_loc);
                if (new_loc != -1)
                    cnt++; // count # of matches
                srt_pos = new_loc + word_sz;
      }
      // Notify the user of the count
            wxString  msg_txt = wxString::Format("\"%s\": found %d matches.", my_word.c_str(), cnt);
            IdeFrame* frame   = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
            frame->UnisonStatusText(msg_txt, USTATUS_LONG);
      SetMatchCountDisplayed(true); // track it so any typing shuts it off
    }
  }

    if (event.ButtonDown(wxMOUSE_BTN_LEFT))
    {
        if (m_hyperlink_enabled)
        {
            if (IsHotSpot(event.GetPosition()))
            m_hyperlink_clicked = true;
        skippy = false;
        }
        else
        {

    //wxLogMessage( wxT("StcWindow::OnMouseDown"));
    SetMouseDown(true);
            SetClipboardCleared(false);
            

            if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
                fprintf(stderr, "005c S::OnMouse()  %s,%s\n", GetMouseDown() ? "t" : "f", GetClipboardCleared() ? "t" : "f");

    // Start a timer to highlight identical words 135807
            if (GetHighlightEnable())
                StartHighlightTimer();

            // If there's a match count being displayed, clear it 135807
            if (GetMatchCountDisplayed())
            {
                IdeFrame* frame = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
                frame->UnisonStatusText(wxT(""), USTATUS_FOREVER);
                SetMatchCountDisplayed(false);
            }
    }
  }

  /*
   * Once the user releases M1, if there is a selection, 
   * copy it to the global clipboard
   */
    if (event.ButtonUp(wxMOUSE_BTN_LEFT))
    { //  check if we have a selection
        if (m_hyperlink_clicked)
        {
        OnHotSpot(event.GetPosition());
        }
        else
        {

    //wxLogMessage( wxT("StcWindow::OnMouseUp"));
    SetMouseDown(false);
    SetClipboardCleared(true);  // safety, should have been cleared in the drag event
    int srt = GetSelectionStart();        // selection start position
    int stp = GetSelectionEnd();          // selection end position

            if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
                fprintf(stderr, "005d S::OnMouse()  %s,%s,%d,%d\n",
                        GetMouseDown() ? "t" : "f", GetClipboardCleared() ? "t" : "f",
                        srt, stp);

            if ((srt > -1)       // is valid selection start region
                && (stp > -1)    // is valid selection end region
                && (srt != stp)) // selection range is not the same, i.e. there is a selection
            {
                wxString str = GetTextRange(srt, stp); // get the text in the selected range
                if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
                    fprintf(stderr, "005e S::OnMouse()  %s,%s,%d,%d,`%s`\n",
                            GetMouseDown() ? "t" : "f", GetClipboardCleared() ? "t" : "f",
                            srt, stp, str.c_str());
      // Talk to the global clipboard
      wxTheClipboard->UsePrimarySelection(true);
      if (wxTheClipboard->Open())
      {
        // Copy the selection to the global clipboard
                    wxTheClipboard->SetData(new wxTextDataObject(str.c_str()));
        SetClipboardCleared(true);
        wxTheClipboard->Close();
      }
      wxTheClipboard->UsePrimarySelection(false); // turn off so we don't break other copy/paste functions
     }    

            IdeStcView* viewx = (IdeStcView*)GetView();
            if (viewx)
            {
        wxPoint pt = event.GetPosition();
                viewx->SelectionOnMouse(pt); //AA.
    }
        }
  }

  // If the mouse is down and we're moving (selecting), clear the global clipboard (131329)
    if (event.Dragging())
    { // does not take mouse button
        if (GetMouseDown() && !GetClipboardCleared())
        {
            int srt = GetSelectionStart(); // selection start position
            int stp = GetSelectionEnd();   // selection end position

            if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
                fprintf(stderr, "005f S::OnMouse()  %s,%s,%d,%d\n",
                        GetMouseDown() ? "t" : "f", GetClipboardCleared() ? "t" : "f",
                        srt, stp);

            if ((srt > -1)       // is valid selection start region
                && (stp > -1)    // is valid selection end region
                && (srt != stp)) // selection range is not the same, i.e. there is a selection
            {
                if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
                    fprintf(stderr, "005g S::OnMouse()  %s,%s,%d,%d\n",
                            GetMouseDown() ? "t" : "f", GetClipboardCleared() ? "t" : "f",
                            srt, stp);
        // Clear smart highlighting if we're dragging a selection 135807
                if (GetHighlightEnable() && HighlightTimerRunning())
                {
            StopHighlightTimer(); 
            ClearHighlighting();
        }
	    // Erase any contents on the global clipboard to clear external selections
        wxTheClipboard->UsePrimarySelection(true); // Talk to the global clipboard
        if (wxTheClipboard->Open())
        {
          // Blank the global clipboard
                    wxTheClipboard->SetData(new wxTextDataObject(""));
                    SetClipboardCleared(true);
          //wxLogMessage( wxT("clearing global clipboard"));
          wxTheClipboard->Close();
        }
        wxTheClipboard->UsePrimarySelection(false);  // turn off so we don't break other copy/paste functions
      }
     }
   }
    if (event.Moving() && lspOptions.enable)
    {
       int pos = PositionFromPointClose(event.GetPosition().x, event.GetPosition().y);
        if (pos != wxSTC_INVALID_POSITION)
        {
           int wordStartPos = WordStartPosition(pos, true);
            if (m_ttip_exit_word_start == -1 || m_ttip_exit_word_start != wordStartPos)
            {
               m_ttip_exit_word_start = wordStartPos;
                m_ttip_exit_point      = wxPoint(-1, -1);
               m_ttip_once_hidden = false;
           }
           StartToolTipTimer();

            IdeFrame* frame            = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
           bool disableHyperlink = false;
            if (m_hyperlink_word_start > 0 && wordStartPos == m_hyperlink_word_start)
            {
               disableHyperlink = true;
            }
            else if (m_hyperlink_word_start > 0)
            {
                m_hyperlink_word_start = -1;
            }

            if (!disableHyperlink && (event.ControlDown() || event.AltDown()) && !(event.MetaDown()))
            {
                //  Control key will always tak precendence.  For now, at least
                if (event.ControlDown())
                    m_alt_down = false;
                else
                    m_alt_down = event.AltDown();

               // We need GP to decide which hyperlink need to be highlighted
                if (GetStyleAt(pos) == wxSTC_C_PREPROCESSOR)
                    EnableHyperlinks(lspManager.LineHasInclude(pos));
                else
                    EnableHyperlinks(true);
               }
            else
            {
                EnableHyperlinks(false);
            }
        }
        else
        {
            HideToolTip();
            EnableHyperlinks(false);
            m_ttip_exit_word_start = -1;
        }
    }
    else
    {
       HideToolTip();
   }
  event.Skip(skippy);
}

/*
 * Strategy for M2 paste:  
 * Let the window manager handle the M2 event, which both pastes from 
 * the global clipboard and gives us a free undo.
 * Note: wx bug #2536 where a <nul> gets appended to an external paste.
 * RM 06/29/2011  (131329)
 */
// 129964 make the "selection" get pasted with M2
// 137694 a better strategy -- lets operate on what the stc uses...
void StcWindow::OnMouseMiddleUp(wxMouseEvent& event)
{
  IdeStcDocument* docx = GetStcDocument();
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "335 S::OnMouseMiddleUp() cpos=%d, mode=%d, holdoff=%d\n",
                GetCurrentPos(), GetM2PasteMode(), GetM2PasteHoldoff());
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "StcWindow::OnMouseMiddleUp(%d) %s\n",
                event.GetId(), wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

    if ((GetM2PasteMode() == M2_WHEEL_MODE && GetM2PasteHoldoff() > 0) || GetM2PasteMode() == M2_OFF_MODE)
    {
        if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
            fprintf(stderr, "336 S::OnMouseMiddleUp() cpos=%d, mode=%d, holdoff=%d DONT PASTE!\n",
                    GetCurrentPos(), GetM2PasteMode(), GetM2PasteHoldoff());
      event.Skip(false); // skip, but we dont do anything...
    }
  else
  /*
   * Since either the selection is already on 
   * the global clipboard let the window manager handle the paste.
   * This includes an automatic undo. 131329
   */
  event.Skip();
}


// define own popup otherwise the client position calulation 
// is relative to the IdeFrame instead of the stc enbedded
// in the aui. grrrr
void StcWindow::OnContextMenu(wxContextMenuEvent& event)
{
  IdeStcDocument* docx = GetStcDocument();
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "007 S::OnContextMenu()\n");
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "StcWindow::OnContextMenu(%d) %s\n",
                event.GetId(), wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());
  
  wxPoint point, inpoint = event.GetPosition();
  if (inpoint.x == -1 && inpoint.y == -1)  // If from keyboard
    {
      wxSize size = GetSize();
      point.x = size.x / 2;
      point.y = size.y / 2;
    } 
  else 
    {
      point = ScreenToClient(inpoint);
    }
  
//   fprintf ( stderr, "StcWindow::OnContextMenu() inpt=%d,%d, clientpt=%d,%d \n",
// 	    inpoint.x, inpoint.y, point.x, point.y );	

  m_context_line = -2; 
  m_context_pos = 0;

  int isdebug = false; 
  
    StcWindow* mystc = dynamic_cast<StcWindow*>((wxWindow*)event.GetEventObject());

    if (mystc == NULL)
        return; // was not the driod we were looking for

  mystc->SetFocus(); // to make the control active and the popups work better VG 2-17-11

  // get view to ask the doc if we are debugging
    IdeStcView* viewx = (IdeStcView*)mystc->GetView();
  if (viewx)
    {
      IdeStcDocument* docx = (IdeStcDocument*)viewx->GetDocument();
      if (docx)
	{
	  isdebug = docx->isDebugging();
	}
    }
  
  wxMenu menu;
  
    if (((wxWindow*)event.GetEventObject())->IsKindOf(CLASSINFO(wxStyledTextCtrl)))
    {
      //StcWindow *mystc = (StcWindow*)((wxWindow*)event.GetEventObject());
      int marge = mystc->GetMarginWidth(M_LINENUM) 
	+ mystc->GetMarginWidth(M_BRKPTS)
	+ mystc->GetMarginWidth(M_FOLD); 

        m_context_pos  = mystc->PositionFromPoint(point);
        m_context_line = mystc->LineFromPosition(m_context_pos); // capture this line for later

//       fprintf ( stderr, "StcWindow::OnContextMenu(STC) inpt=%d,%d, pt=%d,%d, marginleft=%d, marge=%d\n",
// 		inpoint.x, inpoint.y, point.x, point.y, mystc->GetMarginLeft(), marge );	

      // FYI GetMarginLeft() == 1, whats up with that?
        if (point.x < marge) // its the margin ...
	{
            if (!isdebug)
                return; // we wont show this menu if not debugging (now) 4/14/08

            menu.Append(IDE_POPUP_STC_MARGIN1, _T( "New Breakpoint" ));
            menu.Append(IDE_POPUP_STC_MARGIN2, _T( "Delete Breakpoint" ));
            menu.Append(IDE_POPUP_STC_MARGIN7, _T( "Delete All" ));
            menu.Append(IDE_POPUP_STC_MARGIN3, _T( "Enable" ));
            menu.Append(IDE_POPUP_STC_MARGIN4, _T( "Enable All" ));
            menu.Append(IDE_POPUP_STC_MARGIN5, _T( "Disable" ));
            menu.Append(IDE_POPUP_STC_MARGIN6, _T( "Disable All" ));

            menu.Enable(IDE_POPUP_STC_MARGIN1, isdebug);
            menu.Enable(IDE_POPUP_STC_MARGIN2, isdebug);
            menu.Enable(IDE_POPUP_STC_MARGIN7, isdebug);
            menu.Enable(IDE_POPUP_STC_MARGIN3, isdebug);
            menu.Enable(IDE_POPUP_STC_MARGIN4, isdebug);
            menu.Enable(IDE_POPUP_STC_MARGIN5, isdebug);
            menu.Enable(IDE_POPUP_STC_MARGIN6, isdebug);
	}
      else // main editor menu
	{
            wxMenu *commentmenu = NULL, *brkmenu = NULL, *gotomenu = NULL, *cscopemenu = NULL, *rectmenu = NULL;
            wxMenu *plotmenu = NULL, *textmenu = NULL, *foldingmenu = NULL;
	  
            menu.Append(CUT_MENU_ID, _T( "Cut\tCtrl+X" ));
	  // local copy, use clipboard (primary) one VG	  menu.Append( COPY_MENU_ID, _T( "Copy\tCtrl+C" ) );
            menu.Append(COPY_PRIMARY_MENU_ID, _T( "Copy\tCtrl+C" ));
            menu.Append(PASTE_MENU_ID, _T( "Paste\tCtrl+V" ));

	  rectmenu = new wxMenu; //126103 rectangular ops
            rectmenu->Append(IDE_STC_RECT_COPY, _T( "Copy\tCtrl+Shift+C" ));
            rectmenu->Append(IDE_STC_RECT_CUT, _T( "Cut\tCtrl+Shift+X" ));
            rectmenu->Append(IDE_STC_RECT_CLEAR, _T( "Clear" ));
            rectmenu->Append(IDE_STC_RECT_PASTE, _T( "Paste\tCtrl+Shift+V" ));
            rectmenu->Append(IDE_STC_RECT_OVERLAY, _T( "Overlay" ));
            menu.AppendSubMenu(rectmenu, "Rectangular");

            menu.AppendSeparator();
            menu.Append(COPY_LINE_MENU_ID, _T( "Copy Line\tCtrl+F1" ));
            menu.Append(CUT_LINE_MENU_ID, _T( "Delete Line\tCtrl+K" ));
            menu.Append(UNDO_MENU_ID, _T( "Undo\tCtrl+Z" ));
            menu.Append(REDO_MENU_ID, _T( "Redo\tCtrl+Y" ));
            menu.AppendSeparator();

            menu.Append(IDE_STC_ADD_PLOT, _T( "Add Plot" )); //133179
   
	  plotmenu = new wxMenu;  //133179 
            plotmenu->Append(IDE_STC_PLOT_SCATTER, _T( "Scatter" ));
            plotmenu->Append(IDE_STC_PLOT_LINE, _T( "Line" ));
            plotmenu->Append(IDE_STC_PLOT_STEP, _T( "Step" ));
            plotmenu->Append(IDE_STC_PLOT_PAIRS_PLUS, _T( "Pairs Pluses" ));
            plotmenu->Append(IDE_STC_PLOT_PAIRS_CIRCLE, _T( "Pairs Circles" ));
            plotmenu->Append(IDE_STC_PLOT_PAIRS_LINE, _T( "Pairs Line" ));
            plotmenu->Append(IDE_STC_PLOT_PAIRS_PL, _T( "Pairs Line + Plus" ));
            plotmenu->Append(IDE_STC_PLOT_PAIRS_CL, _T( "Pairs Line + Circle" ));
            plotmenu->Append(IDE_STC_PLOT_SPECTRUM, _T( "Spectrum" ));
            plotmenu->Append(IDE_STC_PLOT_HISTOGRAM, _T( "Histogram" ));
	  // plotmenu->Append( IDE_STC_PLOT_XY, _T( "XY" ) );
	  // plotmenu->Append( IDE_STC_PLOT_3D, _T( "3D" ) );
            menu.Append(IDE_STC_ADD_PLOT_OPTIONS, "Add Plot with Options", plotmenu, "Plot with options");
 
            menu.Append(IDE_STC_ADD_TEXT, _T( "Add Text" )); //133179
 	  textmenu = new wxMenu;  //133179 
            textmenu->Append(IDE_STC_TEXT_CMD0, _T( "Decimal" ));
            textmenu->Append(IDE_STC_TEXT_CMD1, _T( "Hexadecimal" ));
            textmenu->Append(IDE_STC_TEXT_CMD2, _T( "Hexadecimal !z:2" ));
            textmenu->Append(IDE_STC_TEXT_CMD3, _T( "Hexadecimal !z:4" ));
            textmenu->Append(IDE_STC_TEXT_CMD4, _T( "Hexadecimal !z:6" ));
            textmenu->Append(IDE_STC_TEXT_CMD5, _T( "Hexadecimal !z:8" ));
            textmenu->AppendSeparator();
            textmenu->Append(IDE_STC_TEXT_CMD6, _T( "Binary" ));
            textmenu->Append(IDE_STC_TEXT_CMD7, _T( "Binary : 8" ));
            textmenu->Append(IDE_STC_TEXT_CMD8, _T( "Binary :16" ));
            textmenu->Append(IDE_STC_TEXT_CMD9, _T( "Binary !z: 8" ));
            textmenu->Append(IDE_STC_TEXT_CMD10, _T( "Binary !z:16" ));
            textmenu->Append(IDE_STC_TEXT_CMD11, _T( "Binary !z:24" ));
            textmenu->Append(IDE_STC_TEXT_CMD12, _T( "Binary !z:32" ));
            textmenu->AppendSeparator();
            textmenu->Append(IDE_STC_TEXT_CMD13, _T( "Scientific" ));
            textmenu->Append(IDE_STC_TEXT_CMD14, _T( "Engineering" ));
	  // textmenu->Append( IDE_STC_TEXT_CMD15, _T( "" ) );
	  // textmenu->Append( IDE_STC_TEXT_CMD16, _T( "" ) );
	  // textmenu->Append( IDE_STC_TEXT_CMD17, _T( "" ) );
	  // textmenu->Append( IDE_STC_TEXT_CMD18, _T( "" ) );
	  // textmenu->Append( IDE_STC_TEXT_CMD19, _T( "" ) );
	  // textmenu->Append( IDE_STC_TEXT_CMD20, _T( " " ) );
	  // textmenu->Append( IDE_STC_TEXT_CMD21, _T( " " ) );
	  // menu.AppendSubMenu ( textmenu, "Add Text with Options" ); //IDE_STC_ADD_PLOT_OPTIONS 
            menu.Append(IDE_STC_ADD_TEXT_OPTIONS, "Add Text with Options", textmenu, "Text with options");
 	  menu.AppendSeparator();
	 

	  cscopemenu = new wxMenu; //125883
            cscopemenu->Append(IDE_CSCOPE_CMD0, _T( "Find This Symbol" ));
            cscopemenu->Append(IDE_CSCOPE_CMD1, _T( "Find This Definition" ));
            cscopemenu->Append(IDE_CSCOPE_CMD2, _T( "Functions Called By This Function" ));
            cscopemenu->Append(IDE_CSCOPE_CMD3, _T( "Functions Calling This Function" ));
            cscopemenu->Append(IDE_CSCOPE_CMD4, _T( "Find Assignments To" ));
            cscopemenu->Append(IDE_CSCOPE_CMD5, _T( "Change This Grep Pattern" ));
            cscopemenu->Append(IDE_CSCOPE_CMD6, _T( "Find This Egrep Pattern" ));
            cscopemenu->Append(IDE_CSCOPE_CMD7, _T( "Find This File" ));
            cscopemenu->Append(IDE_CSCOPE_CMD8, _T( "Find Files Including This File" ));
	  // cscopemenu->Append( IDE_CSCOPE_CMD9, _T( " " ) );
            cscopemenu->Append(IDE_CSCOPE_CMD10, _T( "Disable search" ));
            cscopemenu->Append(IDE_CSCOPE_CMD11, _T( "Find in Online Help..." )); //127448
            menu.AppendSubMenu(cscopemenu, "Search Text");
	  
	  brkmenu = new wxMenu; // put these in a submenu 
            brkmenu->Append(IDE_STC_BRK_ADD, _T( "Add on line" ));
            brkmenu->Append(IDE_STC_BRK_DELETE, _T( "Delete on line" ));
            brkmenu->Append(IDE_STC_BRK_ENA, _T( "Enable" ));
            brkmenu->Append(IDE_STC_BRK_DIS, _T( "Disable" ));
	  brkmenu->AppendSeparator();
            brkmenu->Append(IDE_STC_BRK_ENA_ALL, _T( "Enable All" ));
            brkmenu->Append(IDE_STC_BRK_DIS_ALL, _T( "Disable All" ));
            brkmenu->Append(IDE_STC_BRK_DEL_ALL, _T( "Delete All" ));
            brkmenu->AppendSeparator();
            brkmenu->Append(IDE_STC_BRK_MOVETO_LINE, _T( "Move Execution Pointer" )); //126217
            brkmenu->Append(IDE_STC_BRK_RUNTO_LINE, _T( "Run to This Line" ));
            brkmenu->AppendSeparator();
            brkmenu->Append(IDE_STC_BRK_ASSIGN, _T( "Assign Value..." ));
            brkmenu->Append(IDE_STC_PRINT, _T( "Print Variable" ));          //125621
            brkmenu->Append(IDE_STC_PRINT_STAR, _T( "Print *Variable" ));    //125621
            brkmenu->Append(IDE_STC_PRINT_SEL, _T( "Print Selected" ));      //125621
            brkmenu->Append(IDE_STC_PRINT_SELSTAR, _T( "Print *Selected" )); //125621
            menu.AppendSubMenu(brkmenu, "Breakpoint");

	  gotomenu = new wxMenu; // put these in a submenu 
            gotomenu->Append(GOTO_MENU_ID, _T( "Line...\tCtrl+L" ));

            gotomenu->Append(GOTO_FUNC, _T( "Goto Declaration" ));
            gotomenu->Append(GOTO_DEF, _T( "Goto Definition" ));

            gotomenu->Append(HOME_MENU_ID, _T( "First Line of File" ));
	  // gotomenu->Append( , _T( "Last Line of file" ) );
            gotomenu->Append(FUNC_BEGIN_MENU_ID, _T( "Beginning of Routine" ));
            gotomenu->Append(FUNC_END_MENU_ID, _T( "End of Routine" ));
            menu.AppendSubMenu(gotomenu, "Goto");
	  
	  // Code Folding submenu 136539
	  foldingmenu = new wxMenu;
            foldingmenu->Append(IDE_STC_FOLD_ALL, _T( "Fold All" ));
            foldingmenu->Append(IDE_STC_FOLD_TOP_ONLY, _T( "Fold Top Level Only" ));
            foldingmenu->Append(IDE_STC_EXPAND_ALL, _T( "Expand All" ));
            foldingmenu->Append(IDE_STC_EXPAND_TOP_ONLY, _T( "Expand Top Level Only" ));
            wxMenuItem* folding = menu.AppendSubMenu(foldingmenu, "Code Folding");
            menu.Enable(folding->GetId(), GetMarginWidth(M_FOLD)); // Only show if margin is visible

	  // put these in a submenu 
	  commentmenu = new wxMenu;
            commentmenu->Append(IDE_STC_CPP_COUT, _T( "Per Line, using //\tCtrl+/" ));
            commentmenu->Append(IDE_STC_C_COUT, _T( "Multiline, using /* */" ));
            commentmenu->Append(IDE_STC_IFDEF_COUT, _T( "Multiline using, #ifdef 0" ));
            menu.AppendSubMenu(commentmenu, "Comment Out Code");

	  menu.AppendSeparator();

            menu.Append(IDE_STC_INDENT_MORE, _T( "Indent more" ));
            menu.Append(IDE_STC_INDENT_LESS, _T( "Indent less" ));
            menu.Append(ZOOMIN_ID, _T( "Zoom In\tCtrl+=" ));
            menu.Append(ZOOMOUT_ID, _T( "Zoom Out\tCtrl+-" ));
            menu.Append(SELECTALL_MENU_ID, _T( "Select All\tCtrl+A" ));


	  // we will only ungray these if debugging  4/08
            menu.Enable(IDE_STC_BRK_ADD, isdebug);    // 125933
            menu.Enable(IDE_STC_BRK_DELETE, isdebug); // 125933
            menu.Enable(IDE_STC_BRK_ENA, isdebug);
            menu.Enable(IDE_STC_BRK_DIS, isdebug);
            menu.Enable(IDE_STC_BRK_ENA_ALL, isdebug);
            menu.Enable(IDE_STC_BRK_DIS_ALL, isdebug);
            menu.Enable(IDE_STC_BRK_DEL_ALL, isdebug);
            menu.Enable(IDE_STC_BRK_MOVETO_LINE, isdebug);
            menu.Enable(IDE_STC_BRK_RUNTO_LINE, isdebug);
            menu.Enable(IDE_STC_BRK_ASSIGN, isdebug);
            menu.Enable(IDE_STC_PRINT, isdebug);
            menu.Enable(IDE_STC_PRINT_STAR, isdebug);
            menu.Enable(IDE_STC_PRINT_SEL, isdebug);
            menu.Enable(IDE_STC_PRINT_SELSTAR, isdebug);

    // we DO NOT disable the plot menus if the semaphore isn't available because it
    // if the user moves the mouse while the popup is up, then when they release the
    // mouse, another Dwell cycle can occur making it look like the menus are never
    // available. 142511
            menu.Enable(IDE_STC_ADD_PLOT, isdebug);
            menu.Enable(IDE_STC_ADD_PLOT_OPTIONS, isdebug);
            menu.Enable(IDE_STC_ADD_TEXT, isdebug);
            menu.Enable(IDE_STC_ADD_TEXT_OPTIONS, isdebug);
            menu.Enable(IDE_STC_PLOT_LINE, isdebug);
            menu.Enable(IDE_STC_PLOT_SCATTER, isdebug);
            menu.Enable(IDE_STC_PLOT_STEP, isdebug);
            menu.Enable(IDE_STC_PLOT_SPECTRUM, isdebug);
            menu.Enable(IDE_STC_PLOT_HISTOGRAM, isdebug);
            menu.Enable(IDE_STC_PLOT_PAIRS_LINE, isdebug);
            menu.Enable(IDE_STC_PLOT_PAIRS_PLUS, isdebug);
            menu.Enable(IDE_STC_PLOT_PAIRS_CIRCLE, isdebug);
            menu.Enable(IDE_STC_PLOT_PAIRS_PL, isdebug);
            menu.Enable(IDE_STC_PLOT_PAIRS_CL, isdebug);
	  /* let it happen ANYtime for the demo
	  menu.Enable( IDE_STC_TEXT_CMD0,isdebug );
	  menu.Enable( IDE_STC_TEXT_CMD1,isdebug );
	  menu.Enable( IDE_STC_TEXT_CMD2,isdebug );
	  menu.Enable( IDE_STC_TEXT_CMD3,isdebug );
	  menu.Enable( IDE_STC_TEXT_CMD4,isdebug );
	  menu.Enable( IDE_STC_TEXT_CMD5,isdebug );
	  menu.Enable( IDE_STC_TEXT_CMD6,isdebug );
	  */
	}
    }
  m_popupmenu = true;
  PopupMenu(&menu, point.x, point.y);
  m_popupmenu = false;
}

// submenus are handled differently in context menus! 1-13-09 VG
void StcWindow::OnSubmenu(wxCommandEvent& event)
{
  IdeStcDocument* docx = GetStcDocument();
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "008 S::OnSubmenu(%d)\n", event.GetId());
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "StcWindow::OnSubmenu (%d) %s\n",
                event.GetId(), wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

    IdeApplication* app         = (IdeApplication*)wxTheApp;
    IdeFrame*       frame       = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
    wxWindow*       eventobject = (wxWindow*)event.GetEventObject();
  //  IdeStcDocument *docx = NULL;
    ewDocManager* docmgr = NULL;
    IdeStcView*   viewx  = (IdeStcView*)GetView();
  if (viewx)
    {
      docx = (IdeStcDocument*)viewx->GetDocument();
      if (docx)
	docmgr = docx->GetDocumentManager();
     }
  
    if (event.GetId() == IDE_STC_C_COUT) // Comment out selection C Style
    {
      int srt =  GetSelectionStart();
      int stp = GetSelectionEnd();
        if (srt == -1 || stp == -1)
            return;    // no selected region, return
        if (srt > stp) // theyre backasswards!
	{
	  stp = GetSelectionStart();
	  srt = GetSelectionEnd();
	}
      BeginUndoAction();
        InsertText(srt, "/*");
        InsertText(stp + 2, "*/\n"); // oi! we have to add the inserted #of chars to the
      // end to make it work - yeah. nice bug-ish.
      EndUndoAction();
    }
    else if (event.GetId() == IDE_STC_CPP_COUT) //  Comment out selection C++ Style
    {
      ToggleComments();
    }
    else if (event.GetId() == IDE_STC_IFDEF_COUT) //  ifdef 0 out selection
    {
      int srt = GetSelectionStart();
      int stp = GetSelectionEnd();
        if (srt == -1 || stp == -1)
            return;
        if (srt > stp) // theyre backasswards!
	{
	  stp = GetSelectionStart();
	  srt = GetSelectionEnd();
	}
      BeginUndoAction();
        InsertText(srt, "#if 0\n");
        InsertText(stp + 6, "\n#endif\n"); // have to add chars inserted on front end.
      EndUndoAction();
    }
  else if (event.GetId() == IDE_STC_BRK_ADD 
             || event.GetId() == IDE_POPUP_STC_MARGIN1) // add a breakpoint on the current line
    {
      int linenum = getContextLine(); // get line the popup was in...
      linenum++; //125069 fix line off by one issue 
       if (docx)
            docx->set_break_line(linenum);
    }
  else if (event.GetId() == IDE_STC_BRK_ENA
             || event.GetId() == IDE_POPUP_STC_MARGIN3) // enable the breakpoint on this line
    {
      int linenum = getContextLine(); // get line the popup was in...
      linenum++; //125069 fix line off by one issue 
      if (docx)
            docx->toggle_break_line(linenum, true);
    }
  else if (event.GetId() == IDE_STC_BRK_DIS
             || event.GetId() == IDE_POPUP_STC_MARGIN5) // disable the breakpoint on this line
    {
      int linenum = getContextLine(); // get line the popup was in...
      linenum++; //125069 fix line off by one issue 
      if (docx)
            docx->toggle_break_line(linenum, false);
    }
  else if (event.GetId() == IDE_STC_BRK_DELETE
             || event.GetId() == IDE_POPUP_STC_MARGIN2) // delete the breakpoint on this line
    {
      int linenum = getContextLine(); // get line the popup was in...
      linenum++; //125069 fix line off by one issue 
      if (docx)
            docx->set_break_line(linenum, false);
    }
  else if (event.GetId() == IDE_POPUP_STC_MARGIN4 || event.GetId() == IDE_STC_BRK_ENA_ALL)  // enable all breakpoints (in this file?)

    {
        IdeDebugDocument* debugdoc = (IdeDebugDocument*)docmgr->FindDocument("DebugService", ewDOCVIEW_SERVICE);
      if (debugdoc) //1-5 refactor
	{
	  debugdoc->GetProcI()->stop_suspend(); //1-21 maunally stop suspend
            debuggerController* ctrl = debugdoc->GetController();
            std::shared_ptr<CommandPackage> cmd  = ctrl->setBreakEnable(-1, true); // -1 means all
            if (cmd)
                debugdoc->pushCommand(cmd);
            docmgr->UpdateAllViews((wxObject*)exVIEW_REASON_BRK_ANY); // and push out the changes
	}
    }
  else if (event.GetId() == IDE_POPUP_STC_MARGIN6 || event.GetId() == IDE_STC_BRK_DIS_ALL)  // disable all breakpoints
    {
        IdeDebugDocument* debugdoc = (IdeDebugDocument*)docmgr->FindDocument("DebugService", ewDOCVIEW_SERVICE);
      if (debugdoc) //1-5 refactor
	{
	  debugdoc->GetProcI()->stop_suspend(); //1-21 maunally stop suspend
            debuggerController* ctrl = debugdoc->GetController();
            std::shared_ptr<CommandPackage> cmd  = ctrl->setBreakEnable(-1, false); // -1 means all
            if (cmd)
                debugdoc->pushCommand(cmd);
            docmgr->UpdateAllViews((wxObject*)exVIEW_REASON_BRK_ANY); // and push out the changes
	}
    }
  else if (event.GetId() == IDE_POPUP_STC_MARGIN7 || event.GetId() == IDE_STC_BRK_DEL_ALL)  // delete all breakpoints
    {
        IdeDebugDocument* debugdoc = (IdeDebugDocument*)docmgr->FindDocument("DebugService", ewDOCVIEW_SERVICE);
      if (debugdoc) //1-5 refactor
    {
      debugdoc->GetProcI()->stop_suspend(); //1-21 maunally stop suspend
            debuggerController* ctrl = debugdoc->GetController();
            std::shared_ptr<CommandPackage> cmd  = ctrl->deleteBreakpoint(-1); // -1 means all
            if (cmd)
                debugdoc->pushCommand(cmd);
            docmgr->UpdateAllViews((wxObject*)exVIEW_REASON_BRK_ANY); // and push out the changes
        }
    }

    else if (event.GetId() == IDE_STC_BRK_RUNTO_LINE) //run debugger to this line
    {
        if (docx)
        {
            ewDocManager* docmgr = docx->GetDocumentManager();
            if (docmgr)
            {
                IdeDebugDocument* debugdoc = (IdeDebugDocument*)docmgr->FindDocument("DebugService", ewDOCVIEW_SERVICE);
                if (debugdoc)
                {
                    debugdoc->SetUntilLocation(wxFileNameFromPath(docx->GetFilename()), getContextLine() + 1);
		  debugdoc->DebugUntil();  // run to 126006
		}
	    }
	}
    }
    else if (event.GetId() == IDE_STC_BRK_MOVETO_LINE) // 126217 UTL TestTool move the execution pointer
    {
      if (docx)
	{
	  if (docmgr)
	    {
                IdeDebugDocument* debugdoc = (IdeDebugDocument*)docmgr->FindDocument("DebugService", ewDOCVIEW_SERVICE);
	      if (debugdoc)
		{
	      //SPR162794 Add Dialog after clicking Move Execution Pointer submenu
		  // wxLogMessage( wxT ( "IDE_STC_BRK_MOVETO_LINE %s"), fname.c_str() ); 
	      MoveExecPtrWarningDialog dlg(frame);
	      if (!m_suppress_chkBox)
	      {
                        if (dlg.ShowModal() == wxID_OK)
	          {
                            debugdoc->SetUntilLocation(wxFileNameFromPath(docx->GetFilename()), getContextLine() + 1);
	              debugdoc->DebugMovePC(); 
				  m_suppress_chkBox = dlg.IsChecked();
	          }
	      } 
	      else
	      {
                        debugdoc->SetUntilLocation(wxFileNameFromPath(docx->GetFilename()), getContextLine() + 1);
	          debugdoc->DebugMovePC(); 
	      }
		}
	    }
	}
    }
    else if (event.GetId() == IDE_STC_BRK_ASSIGN) // assign a value to a variable (maybe)
    {
      int posnum = getContextPos(); // get position the popup was in...
      // get the "word" this position is in...
        int start = WordStartPosition(posnum, true); // figure out where the start of the word is
        if (start != -1 && start <= posnum)          // we found it
	{
            wxString var = GetTextRange(start, WordEndPosition(posnum, true));
            wxString val = ::wxGetTextFromUser(var,
					      "Set Value",
					      "", // const wxString& default_value = "", 
					      this //wxWindow *parent = NULL,
					      // int x = wxDefaultCoord, 
					      // int y = wxDefaultCoord,
					      // bool centre = true
					      ); 
            if (!val.IsEmpty())
	    {
	      if (docx)
		{
		  if (docmgr)
		    {
                        IdeDebugDocument* debugdoc = (IdeDebugDocument*)docmgr->FindDocument("DebugService", ewDOCVIEW_SERVICE);
		      if (debugdoc)
			{
                            debugdoc->SetDebuggerValue(var, val);
			}
		    }
		}
	    }
	}
    }
    else if (event.GetId() == IDE_STC_PRINT) //125621
    {
      int posnum = getContextPos(); // get position the popup was in...
        int start  = WordStartPosition(posnum, true); // figure out where the start of the word is
      if (docx && docx->internal_debug() > 0)
            wxLogMessage(wxT("0IDE_STC_PRINT click_pos=%d, start_pos=%d"), posnum, start);
      
        if (start != -1 && start <= posnum) // we found it
        {
            // Check if variable is a class/structure member
            start = FindVariableHierarchy(start);

            wxString var = GetTextRange(start, WordEndPosition(posnum, true));
            if (docx && docx->internal_debug() > 0)
                wxLogMessage(wxT("0IDE_STC_PRINT var = `%s`"), var.c_str());
            if (docx && docx->isDebugging())
            {
                docx->debug_tip_request(var, posnum);
                if (docx && docx->internal_debug() > 0)
                    wxLogMessage(wxT("0IDE_STC_PRINT debug_tip_request(%s,%d)"), var.c_str(), posnum);
            }
        }
    }
    else if (event.GetId() == IDE_STC_PRINT_STAR)
    {
        int posnum = getContextPos();                 // get position the popup was in...
        int start  = WordStartPosition(posnum, true); // figure out where the start of the word is
        if (start != -1 && start <= posnum)           // we found it
        {
            wxString var = GetTextRange(start, WordEndPosition(posnum, true));
            if (docx && docx->isDebugging())
            {
                var.Prepend("*"); // add the star
                docx->debug_tip_request(var, posnum);
            }
        }
    }
    else if (event.GetId() == IDE_STC_PRINT_SEL)
    {
        int ssrt = GetSelectionStart();
        int send = GetSelectionEnd();
        if (send - ssrt > 0) // have a selection
        {
            wxString var = GetTextRange(ssrt, send);
            if (docx && docx->isDebugging())
            {
                docx->debug_tip_request(var, ssrt);
            }
        }
    }
    else if (event.GetId() == IDE_STC_PRINT_SELSTAR)
    {
        int ssrt = GetSelectionStart();
        int send = GetSelectionEnd();
        if (send - ssrt > 0) // have a selection
        {
            wxString var = GetTextRange(ssrt, send);
            if (docx && docx->isDebugging())
            {
                var.Prepend("*"); // add the star
                docx->debug_tip_request(var, ssrt);
            }
        }
    }
    else if (event.GetId() == IDE_STC_RECT_COPY) // 126103 rectangular actions
    {
        int srt = GetSelectionStart();
        int stp = GetSelectionEnd();
        if (srt == stp || srt == -1) // there is no selection
        {
            frame->UnisonStatusText("Rectangular Copy failed, there is no selection.");
            wxBell();
            return;
        }
        if (SelectionIsRectangle()) // only if a rect...
	{
	  Copy();

	  wxString cliptext;  ////// check the copy area...
	  if (wxTheClipboard->Open())        // get the clipboard...
	    {
                wxDataFormat dfx(wxDF_TEXT); // we want text from the clipboard
                if (wxTheClipboard->IsSupported(dfx))
		{
		  wxTextDataObject data;     // get text out
                    if (wxTheClipboard->GetData(data))
		    {
		      cliptext = data.GetText();
		    }
		}
	      wxTheClipboard->Close();
	    } 	  
	  int nlines = 0, ncols = 0;
            if (!isStringRS(cliptext, &nlines, &ncols)) // check the clipboard contents for rectanglurosity
	    {
                frame->UnisonStatusText("The Copy region is not rectangular, there are non-uniform length lines.");
	    }	  
        }
        else
        {
            frame->UnisonStatusText("Rectangular Copy failed, the selection is not rectangular.");
	  // wxLogMessage( wxT ("Use Shift+Alt+Left Mouse button to define a rectangular area.") ); 
 	  wxBell();
	}
    }
    else if (event.GetId() == IDE_STC_RECT_CUT) // 126103 rectangular actions
    {
      // Cut (removes RS, compresses space)
        if (SelectionIsRectangle()) // only if a rect...
	{
	  Cut(); // do a regular cut, it still does the right thing.

	  wxString cliptext;  ////// check the copy area...
	  if (wxTheClipboard->Open())        // get the clipboard...
	    {
                wxDataFormat dfx(wxDF_TEXT); // we want text from the clipboard
                if (wxTheClipboard->IsSupported(dfx))
		{
		  wxTextDataObject data;     // get text out
                    if (wxTheClipboard->GetData(data))
		    {
		      cliptext = data.GetText();
		    }
		}
	      wxTheClipboard->Close();
	    } 	  
	  int nlines = 0, ncols = 0;
            if (!isStringRS(cliptext, &nlines, &ncols)) // check the clipboard contents for rectanglurosity
	    {
                frame->UnisonStatusText("The Cut region is not rectangular, there are non-uniform length lines.");
	    }	  
	}
      else
	{
            frame->UnisonStatusText("Rectangular Cut failed, the selection is not rectangular.");
 	  wxBell();
	}
    }
    else if (event.GetId() == IDE_STC_RECT_CLEAR) // 126103 rectangular actions
    {
      int srt = GetSelectionStart();
      int stp = GetSelectionEnd();
        if (srt == stp || srt == -1) // there is no selection
	{
            frame->UnisonStatusText("Rectangular Clear failed, there is no selection.");
 	  wxBell();
	  return; 
	}
      // (fill RS with spaces)
        if (SelectionIsRectangle()) // only if a rect...
	{
	  //   Clear(); this doesnt leave space where it clears 
            if (srt > stp) // theyre backasswards! fiX0r it.
	    {
	      stp = GetSelectionStart();
	      srt = GetSelectionEnd();
	    }
            int ln = 0, col = 0, pos = 0, sline = 0, scol = 0, eline = 0, ecol = 0; // where things are
	  sline = LineFromPosition(srt);
	  scol = GetColumn(srt);
	  eline = LineFromPosition(stp);
	  ecol = GetColumn(stp);
	  wxString blankline;
            for (col = 0; col < ecol - scol; col++)
                blankline.Append(" "); // make the blank line

            BeginUndoAction();
            for (ln = sline; ln < eline + 1; ln++) // walk lines
	    {
	      pos = PositionFromLine(ln); // get the pos at the head of line ln
                SetTargetStart(pos + scol);
                SetTargetEnd(pos + ecol);
                ReplaceTarget(blankline);
	    }
  	  EndUndoAction();
 	}
      else
	{
            frame->UnisonStatusText("Rectangular Clear failed, selection is not rectangular.");
 	  wxBell();
	}
    }
    else if (event.GetId() == IDE_STC_RECT_PASTE) // 126103 rectangular actions
    {
      // Paste (insert RS at current position)

      int srt = GetSelectionStart();
      int stp = GetSelectionEnd();	 
      wxString cliptext;
      
      if (wxTheClipboard->Open())        // get the clipboard...
	{
            wxDataFormat dfx(wxDF_TEXT); // we want text from the clipboard
            if (wxTheClipboard->IsSupported(dfx))
	    {
	      wxTextDataObject data;     // get text out
                if (wxTheClipboard->GetData(data))
		{
		  cliptext = data.GetText();
		  // wxLogMessage( wxT ("IDE_STC_RECT_PASTE, clipboard =\n%s"), data.GetText().c_str()); 
		}
	    }
	  wxTheClipboard->Close();
	} 

      int nlines = 0, ncols = 0;
        if (!isStringRS(cliptext, &nlines, &ncols)) // check the clipboard contents for rectanglurosity
	{
            frame->UnisonStatusText("Rectangular Paste failed, the clipboard does not contain compatible text.");
       	  wxBell();
	}

        if (srt == stp || srt == -1) // there is no selection, use the currentpos as the anchor point
	{
	  int cpos = GetCurrentPos(); // where is the current position
	  int sline = LineFromPosition(cpos);
	  int col = GetColumn(cpos);
	  
	  BeginUndoAction();	  	  
            int      ln = 0, pos = 0; // where things are
	  wxString gotline;
            for (ln = 0; ln < nlines; ln++) // walk lines
	    {
                pos = PositionFromLine(ln + sline);
                getRSLine(cliptext, ln, gotline);
                InsertText(pos + col, gotline);
            }
            EndUndoAction();
        }
        else if (SelectionIsRectangle()) // only if a rect...
        {
            if (srt > stp) // theyre backasswards! fiX0r it.
            {
                stp = GetSelectionStart();
                srt = GetSelectionEnd();
            }
            int ln = 0, col = 0, pos = 0, sline = 0, scol = 0, eline = 0, ecol = 0; // where things are
            sline = LineFromPosition(srt);
            scol  = GetColumn(srt);
            eline = LineFromPosition(stp);
            ecol  = GetColumn(stp);
            if (nlines == (eline - sline) + 1 && ncols == (ecol - scol)) // areas match, replace selection
            {
                wxString gotline;
                BeginUndoAction();
                for (ln = 0; ln < (eline - sline) + 1; ln++) // walk lines
                {
                    pos = PositionFromLine(sline + ln); // get the pos at the head of line ln
                    SetTargetStart(pos + scol);
                    SetTargetEnd(pos + ecol);
                    getRSLine(cliptext, ln, gotline); // get text from clipboard by line
                    ReplaceTarget(gotline);           // mooove it into selection area
                }
                EndUndoAction();
            }
            else
            {
                frame->UnisonStatusText("Rectangular Paste failed, the clipboard does not match the selection area.");
                wxBell();
            }
        }
        else
        {
            frame->UnisonStatusText("Rectangular Paste failed.");
            wxBell();
        }
    }
    else if (event.GetId() == IDE_STC_RECT_OVERLAY) // 126103 rectangular actions
    {
      // Overlay (overlays RS at current position)

      int srt = GetSelectionStart();
      int stp = GetSelectionEnd();	 
      wxString cliptext;
      
      if (wxTheClipboard->Open())        // get the clipboard...
	{
            wxDataFormat dfx(wxDF_TEXT); // we want text from the clipboard
            if (wxTheClipboard->IsSupported(dfx))
	    {
	      wxTextDataObject data;     // get text out
                if (wxTheClipboard->GetData(data))
		{
		  cliptext = data.GetText();
		}
	    }
	  wxTheClipboard->Close();
	} 

      int nlines = 0, ncols = 0;
        if (!isStringRS(cliptext, &nlines, &ncols))
	{
            frame->UnisonStatusText("Rectangular Overlay failed, the clipboard does not contain compatible text.");
 	  wxBell();
	}

        if (srt == stp || srt == -1) // there is no selection, use the currentpos as the anchor point
	{
	  int cpos = GetCurrentPos(); // where is the current position
	  int sline = LineFromPosition(cpos); // get the line number
	  int col = GetColumn(cpos);          // and the column number

	  BeginUndoAction();	  	  
            int      ln = 0, pos = 0, len = 0; // where things are
	  wxString gotline;
            for (ln = 0; ln < nlines; ln++) // walk lines
	    {
                pos = PositionFromLine(ln + sline); // get position in text
                getRSLine(cliptext, ln, gotline);   // fish out line from clipboard copy
                SetTargetStart(pos + col);          // calculate the line segment positions
                SetTargetEnd(pos + col + ncols);
                ReplaceTarget(gotline); // and replace the current contents.
            }
            EndUndoAction();
        }
        else if (SelectionIsRectangle()) // only if a selection is a rect, and the paste buffer fits.
        {
            if (srt > stp) // theyre backasswards! fiX0r it.
            {
                stp = GetSelectionStart();
                srt = GetSelectionEnd();
            }
            int ln = 0, col = 0, pos = 0, sline = 0, scol = 0, eline = 0, ecol = 0; // where things are
	  sline = LineFromPosition(srt); // get selection extents
	  scol = GetColumn(srt);
	  eline = LineFromPosition(stp);
	  ecol = GetColumn(stp);
            if (nlines == (eline - sline) + 1 && ncols == (ecol - scol)) // areas match, replace selection
	    {
	      wxString gotline;
	      BeginUndoAction();
                for (ln = 0; ln < (eline - sline) + 1; ln++) // walk lines
		{
                    pos = PositionFromLine(sline + ln); // get the pos at the head of line ln
                    SetTargetStart(pos + scol);
                    SetTargetEnd(pos + ecol);
                    getRSLine(cliptext, ln, gotline); // get text from clipboard by line
                    ReplaceTarget(gotline);           // mooove it into selection area
                }
                EndUndoAction();
            }
            else
            {
                frame->UnisonStatusText("Rectangular Overlay failed, the clipboard does not match the selection area.");
                wxBell();
            }
        }
        else
        {
            frame->UnisonStatusText("Rectangular Overlay failed.");
            wxBell();
        }
    }
    else if (event.GetId() >= IDE_CSCOPE_CMD0 && event.GetId() < IDE_CSCOPE_LAST) // 125883 //162214 The source code is moved from U5.0.x to U4.3.X
    {
		// if anything is selected, use that other wise find the word were over ...
		wxString myword;
		int sel_srt = GetSelectionStart();
		int sel_end = GetSelectionEnd();
        if (sel_end - sel_srt > 0) // have a selection
        {
            myword = GetTextRange(sel_srt, sel_end);
			// wxLogMessage( wxT(" myword= `%s` [%d,%d]"), myword.c_str(), sel_srt, sel_end ); 
		}
		else // hunt for the word we are (may be) over
		{
			int posnum = getContextPos(); // get position the popup was in...
            int w_srt  = WordStartPosition(posnum, true); // figure out where the start of the word is
            int w_end  = WordEndPosition(posnum, true);
            myword     = GetTextRange(w_srt, w_end);
			// wxLogMessage( wxT(" myword= `%s` [%d,%d,%d]"), myword.c_str(), posnum, w_srt, w_end ); 
		}
        if (!myword.IsEmpty())
		{
            if (event.GetId() < IDE_CSCOPE_CMD11) // in cscope range of operations
			{
                ewDocManager* docmgr = docx->GetDocumentManager();
				// do the cscope thing
                IdeCscopeDocument* cscopeme = (IdeCscopeDocument*)docmgr->FindDocument("Cscope", ewDOCVIEW_SERVICE);
                if (cscopeme == NULL) // create and initialize the service
				{
                    cscopeme = (IdeCscopeDocument*)docmgr->CreateService("Cscope", wxDOC_SILENT, 0);
                    cscopeme->SetFrame(frame);               // context
					cscopeme->ApplicationLibrariesChanged(); // and start the cscope database
				}
				if (cscopeme)
				{
					// wxLogMessage( wxT("SetCscope(%d,`%s`) "), event.GetId()-IDE_CSCOPE_CMD0, myword.c_str()); 
                    cscopeme->SetCscope(event.GetId() - IDE_CSCOPE_CMD0, myword); // do it.
				}
			}
			else if (event.GetId() == IDE_CSCOPE_CMD11) //127448 access online help
    {
        //Redirect to GP Help run engine. Search the history for the old code (Jun 19, 2014) 
                IdeFrame* frame = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
                if (frame)
                {
			string fileNameGoTo;
			int lineNumGoTo = -1;
			int posGoTo = -1;

			int pos = -1;
			int sel_srt = GetSelectionStart();
			int sel_end = GetSelectionEnd();
                    if (sel_end - sel_srt > 0) // have a selection
			{
				pos = sel_srt;
			}
			else // hunt for the word we are (may be) over
			{
                        int w_srt = WordStartPosition(getContextPos(), true); // figure out where the start of the word is
				pos = w_srt;
			}

                    lspManager.SendSymbolInfoRequest(pos, IDE_STC_OPEN_HELP);
                }
            }
        }
			}
    else if (event.GetId() == FUNC_BEGIN_MENU_ID) //  find the start of the routine/function/method
    {
      // map the entire file for top level braces ... this method FAR exceeds any
      // algorithm that does syntax parsing and other such high-brain activities.
      int iposition = GetCurrentPos(); // where I am now 
      int got_char = 0;
      int obx =  0; //open brace
      int cbx = -1; // close brace 
      int last = GetLength();
      //wxLogMessage( wxT("FuncBegin starts at pos %d,  file range 0..%d"), iposition, last);
        while (obx < last)
	{
            got_char = GetCharAt(obx); // look for open braces
            if (got_char == '{')       // found fwdbrace
	    {
                cbx = BraceMatch(obx);
                // wxLogMessage( wxT("FuncBegin   BraceMatch( '%c' %d) = `%c` %d lines %d , %d "),
                //   got_char, obx,
                //   cbx>0?l_stc->GetCharAt (cbx):'-', cbx,
                //   l_stc->LineFromPosition(obx), l_stc->LineFromPosition(cbx));
                if (cbx != wxSTC_INVALID_POSITION)
                {
                    //  wxLogMessage( wxT("FuncBegin  BraceMatched ( pos %d, line %d )  at pos %d col %d, line %d  (%d)"),
                    //     obx, l_stc->LineFromPosition(obx),
                    //     cbx, l_stc->GetColumn(cbx), l_stc->LineFromPosition(cbx),
                    //     l_stc->LineFromPosition(cbx) - l_stc->LineFromPosition(obx) );
                    if (iposition > obx && iposition < cbx) // we did all we could do ...
                    {
                        //  wxLogMessage( wxT("FuncBegin  ** routine found at %d > %d > %d ** "),
                        //     obx, iposition, cbx );
                        SetSelection(obx - 1, obx - 1); // set the location
		      return;
		    }
		  obx = cbx; // skip internal blocks ...
		}
	    }
	  obx++; // keep going
	}
      // wxLogMessage( wxT("Beginning of Routine failed, probably the BraceMatch failure..."));
    }
    else if (event.GetId() == FUNC_END_MENU_ID) //  find the end of the routine/function/method
    {
      // map the entire file for top level braces ...
      int iposition = LineFromPosition(GetCurrentPos()); // where I am now 
      int got_char = 0;
      int obx =  0; //open brace
      int cbx = -1; // close brace 
      int last = GetLength();
      // wxLogMessage( wxT("FuncEnd starts at line %d,  file range 0..%d"), iposition, last);
        while (obx < last)
	{
            got_char = GetCharAt(obx); // look for open braces
            if (got_char == '{')       // found fwdbrace
	    {
                cbx = BraceMatch(obx);
                if (cbx != wxSTC_INVALID_POSITION)
                {
                    if (iposition > LineFromPosition(obx) && iposition <= LineFromPosition(cbx)) // we did all we could do ...
                    {
                        // wxLogMessage( wxT("FuncEnd  ** routine found at %d > %d > %d ** "),
                        // l_stc->LineFromPosition(obx), iposition,  l_stc->LineFromPosition(cbx) );
                        SetSelection(cbx, cbx); // set the location
                        return;
                    }
                    obx = cbx; // skip internal blocks ...
                }
            }
            obx++; // keep going
        }
        wxLogMessage(wxT("End of Routine failed, probably the BraceMatch failure..."));
    }
    else if (event.GetId() == HOME_MENU_ID) // 1st line
    {
      GotoLine(1);
    }
    else if (event.GetId() == IDE_STC_ADD_PLOT
             || (event.GetId() >= IDE_STC_PLOT_LINE && event.GetId() < IDE_STC_PLOT_LAST)) // 133179
    {
      // 142511 - reorganized this section and added the idea of the QueuedPlotCache. This is because
      // if we can't get the semaphore, then we can't create the Plot document. So, we queue up that
      // request
     IdePlotDocument* plotdoc = NULL;
        ewDocManager*    docmgr  = docx->GetDocumentManager();
        plotdoc                  = (IdePlotDocument*)docmgr->FindDocument(app->PlotWsName(0), ewDOCVIEW_SERVICE);
        SharedMemory::lock tryShmLock {SharedMemory::try_to_lock};
        if (plotdoc == NULL && tryShmLock) // is the semaphore avaliable?
     { // put in a block, incase we have to gate it.
            plotdoc = (IdePlotDocument*)docmgr->CreateService(app->PlotWsName(0), wxDOC_SILENT, ewOS_UNKNOWN);
        }

        wxString myword;
        int      mypos   = -1;
        int      sel_srt = GetSelectionStart();
        int      sel_end = GetSelectionEnd();
        if (sel_end - sel_srt > 0) // have a selection
        {
            mypos  = sel_srt;
            myword = GetTextRange(sel_srt, sel_end);
        }
        else // hunt for the word we are (may be) over
        {
            int posnum = getContextPos();                 // get position the popup was in...
            int w_srt  = WordStartPosition(posnum, true); // figure out where the start of the word is
            int w_end  = WordEndPosition(posnum, true);

      // Check if variable is a class/structure member (162936)
	  w_srt = FindVariableHierarchy(w_srt);

	  mypos = w_srt;
            myword = GetTextRange(w_srt, w_end);
	}
        if (!myword.IsEmpty())
	{
            int iline = LineFromPosition(mypos); // where I am now
	  // send a vardata to the active plot
	  int args = -1; // use default plot type
            if (event.GetId() >= IDE_STC_PLOT_LINE && event.GetId() < IDE_STC_PLOT_PAIRS_CL + 1)
	    {
                if (event.GetId() == IDE_STC_PLOT_SCATTER)
                    args = (int)SCATTER_PLOT;
                else if (event.GetId() == IDE_STC_PLOT_LINE)
                    args = (int)LINE_PLOT;
                else if (event.GetId() == IDE_STC_PLOT_STEP)
                    args = (int)STEP_PLOT;
                else if (event.GetId() == IDE_STC_PLOT_PAIRS_PLUS)
                    args = (int)PAIRS_PLUSES_PLOT;
                else if (event.GetId() == IDE_STC_PLOT_PAIRS_CIRCLE)
                    args = (int)PAIRS_CIRCLES_PLOT;
                else if (event.GetId() == IDE_STC_PLOT_PAIRS_LINE)
                    args = (int)PAIRS_LINE_PLOT;
                else if (event.GetId() == IDE_STC_PLOT_PAIRS_PL)
                    args = (int)PAIRS_LINE_PLUSES_PLOT;
                else if (event.GetId() == IDE_STC_PLOT_PAIRS_CL)
                    args = (int)PAIRS_LINE_CIRCLES_PLOT;
                else if (event.GetId() == IDE_STC_PLOT_SPECTRUM)
                    args = (int)SPECTRUM_PLOT;
                else if (event.GetId() == IDE_STC_PLOT_HISTOGRAM)
                    args = (int)HISTOGRAM_PLOT;
            }


            if (plotdoc == NULL)
    {
      // start timer to open the document if system is busy
      wxString filename = docx->GetFilename();

                SimplePlotCache* plotCache = new SimplePlotCache(myword, filename, iline, mypos, args);
      viewx->StartQueuedPlotTimer(plotCache); // StartQueuedPlotTimer owns plotCache memory now

      frame->UnisonStatusText(wxT("System is busy."), USTATUS_SHORT);
      return;
    }

    // 142511 if we made it here, then the plot document exists.
            plotdoc->AddUserPlot(myword, docx->GetFilename(), iline, mypos, args);
	}
    }
    else if (event.GetId() == IDE_STC_ADD_TEXT
             || (event.GetId() >= IDE_STC_TEXT_CMD0 && event.GetId() < IDE_STC_TEXT_LAST)) // 133179
     {

     // 142511 - reorganized this section and added the idea of the QueuedPlotCache. This is because
     // if we can't get the semaphore, then we can't create the Plot document. So, we queue up that
     // request
     IdePlotDocument* plotdoc = NULL;
        ewDocManager*    docmgr  = docx->GetDocumentManager();
        plotdoc                  = (IdePlotDocument*)docmgr->FindDocument(app->PlotWsName(0), ewDOCVIEW_SERVICE);


        SharedMemory::lock tryShmLock {SharedMemory::try_to_lock};
        if (plotdoc == NULL && tryShmLock) // is the semaphore avaliable?
     { // put in a block, incase we have to gate it.
            plotdoc = (IdePlotDocument*)docmgr->CreateService(app->PlotWsName(0), wxDOC_SILENT, ewOS_UNKNOWN);
	}
       
      wxString myword;
      int mypos = -1;
      int sel_srt = GetSelectionStart();
      int sel_end = GetSelectionEnd();
        if (sel_end - sel_srt > 0) // have a selection
	{
	  mypos = sel_srt;
            myword = GetTextRange(sel_srt, sel_end);
	  // wxLogMessage( wxT("IDE_STC_ADD_TEXT myword= `%s` [%d,%d]"), myword.c_str(), sel_srt, sel_end  ); 
	}
      else // hunt for the word we are (may be) over
	{
	  int posnum = getContextPos(); // get position the popup was in...
            int w_srt  = WordStartPosition(posnum, true); // figure out where the start of the word is
            int w_end  = WordEndPosition(posnum, true);
	  mypos = w_srt;
            myword     = GetTextRange(w_srt, w_end);
	  // wxLogMessage( wxT("IDE_STC_ADD_TEXT myword= `%s` [%d,%d,%d]"), myword.c_str(), posnum, w_srt, w_end ); 
	}
        if (!myword.IsEmpty())
	{
            int iline = LineFromPosition(mypos); // where I am now

            if (plotdoc == NULL)
   {
     // 142511 start timer to open the document if system is busy
     wxString filename = docx->GetFilename();

                TextPlotCache* plotCache = new TextPlotCache(myword, filename, iline, mypos, event.GetId());
     viewx->StartQueuedPlotTimer(plotCache); // StartQueuedPlotTimer owns plotCache memory now

     frame->UnisonStatusText(wxT("System is busy."), USTATUS_SHORT);
     return;
   }

    // 142511 - if we made it here then we're ok to do the plotting.
	  // send a vardata to the active plot
            plotdoc->AddUserText(myword, docx->GetFilename(), iline, mypos, event.GetId());
	}
      // send a vardata + formatting to the active tabular
    } 
    else if (event.GetId() == IDE_STC_FOLD_ALL) // 136539
    {
        FoldCode(true, true);
    }
    else if (event.GetId() == IDE_STC_FOLD_TOP_ONLY) // 136539
    {
        FoldCode(false, true);
    }
    else if (event.GetId() == IDE_STC_EXPAND_ALL) // 136539
    {
        FoldCode(true, false);
    }
    else if (event.GetId() == IDE_STC_EXPAND_TOP_ONLY) // 136539
    {
        FoldCode(false, false);
    }
    else if (event.GetId() == IDE_STC_INDENT_MORE) //  indent more  //136975
    {
        int srt = GetSelectionStart();
        int stp = GetSelectionEnd();
        if (srt == -1 || stp == -1)
            return;
        if (srt > stp) // theyre backasswards!
        {
            stp = GetSelectionStart();
            srt = GetSelectionEnd();
        }
        BeginUndoAction();
        int linenum = LineFromPosition(srt);
        do
        {
            SetLineIndentation(linenum, wxMax(GetLineIndentation(linenum) + GetIndent(), 0));
            ++linenum;
        } while (PositionFromLine(linenum) < stp);
        EndUndoAction();
    }
    else if (event.GetId() == IDE_STC_INDENT_LESS) //  indent less //136975
    {
        int srt = GetSelectionStart();
        int stp = GetSelectionEnd();
        if (srt == -1 || stp == -1)
            return;
        if (srt > stp) // theyre backasswards!
        {
            stp = GetSelectionStart();
            srt = GetSelectionEnd();
        }
        BeginUndoAction();
        int linenum = LineFromPosition(srt);
        do
        {
            SetLineIndentation(linenum, wxMax(GetLineIndentation(linenum) - GetIndent(), 0));
            ++linenum;
        } while (PositionFromLine(linenum + 1) < stp);
        EndUndoAction();
    }
    else if (event.GetId() == GOTO_FUNC) // goto declaration
    {
        IdeFrame* frame = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
        if (frame)
        {
            string fileNameGoTo;
            int    lineNumGoTo = -1;
            int    posGoTo     = -1;

            int pos     = -1;
            int sel_srt = GetSelectionStart();
            int sel_end = GetSelectionEnd();
            if (sel_end - sel_srt > 0) // have a selection
            {
                pos = sel_srt;
            }
            else // hunt for the word we are (may be) over
            {
                int w_srt = WordStartPosition(getContextPos(), true); // figure out where the start of the word is
                pos       = w_srt;
            }
            if (docx)
                // try online help first
                lspManager.SendSymbolInfoRequest(pos, IDE_STC_GOTO_DECLARATION);
        }
    }
    else if (event.GetId() == GOTO_DEF) // goto defintion
    {
        IdeFrame* frame = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
        if (frame)
        {
            string fileNameGoTo;
            int    lineNumGoTo = -1;
            int    posGoTo     = -1;

            int pos     = -1;
            int sel_srt = GetSelectionStart();
            int sel_end = GetSelectionEnd();
            if (sel_end - sel_srt > 0) // have a selection
            {
                pos = sel_srt;
            }
            else // hunt for the word we are (may be) over
            {
                int w_srt = WordStartPosition(getContextPos(), true); // figure out where the start of the word is
                pos       = w_srt;
            }

            if (docx)
                // try online help first
                lspManager.SendSymbolInfoRequest(pos, IDE_STC_GOTO_DEFINITION);
		}
	}
  //else
}

void StcWindow::OnKeyUp(wxKeyEvent& event)
{
    if (!lspOptions.enable)
        return;

    lspManager.UpdateGui();

    if (event.GetKeyCode() == WXK_CONTROL || event.GetKeyCode() == WXK_ALT)
    {
        FinishHotSpot();
    }
    else if (event.ControlDown())
    {
	  bool altUp = event.AltDown()   && event.GetKeyCode() == WXK_ALT;
	  bool shiftUp = event.ShiftDown() && event.GetKeyCode() == WXK_SHIFT;
	  bool metaUp = event.MetaDown()  && event.GetKeyCode() == WXK_ALT; // Meta and Alt is same in Linux???

        if ((altUp ^ shiftUp ^ metaUp) && !(altUp && shiftUp))
        {
		    StartHotSpot(true);
        }
  }

  //m_ttip_exit_word_start = -1;
}

void StcWindow::OnKeyDown(wxKeyEvent& event)
{
  IdeStcDocument* docx = GetStcDocument();
    if (docx && docx->internal_debug() & DEBUGSTC_RT1)
        fprintf(stderr, "009 S::OnKeyDown()\n");
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "StcWindow::OnKeyDown(%d) %s\n",
                event.GetId(), wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

    // Before doing anything we need to be sure that tooltips are hidden.
    HideToolTip();

    IdeFrame* frame = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);

    if (lspManager.InterfaceHandleKeyDownEvents(event))
    {
      // GP handled the event, it is necessary to insert this hook, to avoid
	  // controlling from outside
      event.Skip(false);
      return;
  }

  // Check if it is not CTRL or ALT, disable hotspots
    if (event.GetKeyCode() != WXK_CONTROL && event.GetKeyCode() != WXK_ALT)
  {
	  FinishHotSpot();
  }

    switch (event.GetKeyCode())
    {
    /* 
     * Automatic comment toggling via keyboard kung-fu (CTRL + /) 136539
     */
    case int('/'):
    {
      if (event.ControlDown())
      {
            if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
                fprintf(stderr, "009a S::OKD key/ \n");
         ToggleComments();
        break;
      }
        else
        {
        event.Skip();
        break;
      }
    }
    
    /* 
     * Search forward/backward NEdit style! (CTRL-h / CTRL-SHIFT-h)
     * If the user has a selection, let them make quick searches
     * without using the the Find Dialog box.  135807
     */
    case int('H'):
    {
      if (event.ControlDown() && event.ShiftDown())
      {
            if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
                fprintf(stderr, "009b S::OnKeyDown() keyH \n");
         wxString myword;
        int newLocation = -1;
        int sel_srt = GetSelectionStart();
        int sel_end = GetSelectionEnd();
            if (sel_end - sel_srt > 0) // have a selection
        {
                myword = GetTextRange(sel_srt, sel_end);
          //wxLogMessage( wxT("CTRL-H - Search backwards - %s, sel_srt: %d sel_end: %d"), myword.c_str(), sel_srt, sel_end );
          int flags = 0;
          SetCurrentPos(sel_srt);
          SearchAnchor();
                newLocation = SearchPrev(flags, myword);
          if (newLocation == -1)
          {
            SetSelectionStart(sel_srt);
            SetSelectionEnd(sel_end);
                    wxString  msg_txt = wxString::Format("Search backward - no more matches for \"%s\"", myword.c_str());
                    IdeFrame* frame   = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
                    frame->UnisonStatusText(msg_txt, USTATUS_VSHORT);
          }
          else
          {
                    EnsureVisible(LineFromPosition(newLocation)); //125664 open folds if necessary
            SetSelectionStart(newLocation);
            SetSelectionEnd(newLocation + myword.size());
            EnsureCaretVisible(); 
                    if (GetHighlightEnable() && GetHighlightMatch())
                        HighlightVisibleMatches(m_match_word);
          }
        }
      }
      else if (event.ControlDown())
      {
        //wxLogMessage( wxT("CTRL-h - Search forward") );
        wxString myword;
        int newLocation = -1;
        int sel_srt = GetSelectionStart();
        int sel_end = GetSelectionEnd();
            if (sel_end - sel_srt > 0) // have a selection
        {
                myword = GetTextRange(sel_srt, sel_end);
          //wxLogMessage( wxT("CTRL-H - Search forward - %s, sel_srt: %d sel_end: %d"), myword.c_str(), sel_srt, sel_end );
          int flags = 0;
                newLocation = FindText(sel_end,
                                  GetLength(),
                                  myword,
                                       flags);
          //wxLogMessage (wxT("OnKeyDown():  newLocation %d"), newLocation);
          if (newLocation == -1)
          {
            SetSelectionStart(sel_srt);
            SetSelectionEnd(sel_end);
                    wxString  msg_txt = wxString::Format("Search forward - no more matches for \"%s\"", myword.c_str());
                    IdeFrame* frame   = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
                    frame->UnisonStatusText(msg_txt, USTATUS_VSHORT);
          }
          else
          {
                    EnsureVisible(LineFromPosition(newLocation)); //125664 open folds if necessary
            SetSelectionStart(newLocation);
            SetSelectionEnd(newLocation + myword.size());
            EnsureCaretVisible(); 
                    if (GetHighlightEnable() && GetHighlightMatch())
                        HighlightVisibleMatches(m_match_word);
          }
        }
      }
      event.Skip();
      break;
    }
    case WXK_RETURN:
      {
        if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
            fprintf(stderr, "009c S::OnKeyDown() keyRETURN \n");
 	if (event.ControlDown())
	  {
	    //StartAutoComplete();
	    //StartAutoCompleteWord(false, true);
	    return;
	  } 
	event.Skip();
	break;
      }
    case WXK_ESCAPE:
      {
        if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
            fprintf(stderr, "009d S::OnKeyDown() keyESCAPE \n");
 	bool has_sel = GetSelectionStart() != GetSelectionEnd();
	
	// note: Clear() actually deletes the selected text
	if (has_sel)
	  SetSelection(GetCurrentPos(), GetCurrentPos());
	
	event.Skip(); // always allow default processing
	break;
      }
    case WXK_INSERT:
      {
        if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
            fprintf(stderr, "009e S::OnKeyDown() keyINS \n");
	// 	if (event.AltDown() && event.ShiftDown())
	// 	  PasteRectangular();
	// 	else

	event.Skip();
	
	break;
      }
    case WXK_LEFT:
    case WXK_RIGHT:
    case WXK_UP:
    case WXK_DOWN:
    case WXK_PAGEUP:
    case WXK_PAGEDOWN:
    case WXK_HOME:
    case WXK_END:
    {
        if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
            fprintf(stderr, "009f S::OnKeyDown() key LRUD PU PD H E \n");

      // Start a timer to highlight identical words 135807
        if (GetHighlightEnable())
            StartHighlightTimer();

        // If there's a match count being displayed, clear it 135807
        if (m_match_count_displayed)
        {
            IdeFrame* frame = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
            frame->UnisonStatusText(wxT(""), USTATUS_FOREVER);
        m_match_count_displayed = false;
      }
      event.Skip();
      break;
    }
    case WXK_CONTROL:
    case WXK_ALT:
    {
        bool isCtrl = (event.GetKeyCode() == WXK_CONTROL ? true : false);
		StartHotSpot(isCtrl);
		event.Skip();
        break;
    }

      //     case int('y') :
      //     case int('Y') : // FIXME GTK2 generates 'C' for the key c
      //       {
      // 	if (event.AltDown())
      // 	  RemoveCharsAroundPos();
      // 	else
      // 	  event.Skip();	
      // 	break;
      //       }
    default: event.Skip(); break;
    }
}

/**
 * Given a word in the STC (aka a user's variable name), check backwards for
 * a period '.' to see if the variable is a member of a class or structure, either
 * single or nested.
 *
 * Continue to check backwards until no period is found.
 *
 * @param startPos Cursor position of the start of the word (variable)
 *
 * @return Character position that starts the class/structure hierarchy, or the original
 *         start position if no class/structure hierarchy is found
 */
int StcWindow::FindVariableHierarchy(int startPos)
{
    int curPos = startPos;
    while (GetCharAt(curPos - 1) == '.')
    {
        int start = WordStartPosition(curPos - 1, true);
        if (start != -1 && start <= startPos)
        {
            curPos   = start;
            startPos = start;
        }
    }

    return startPos;
}

void StcWindow::AdjustHScrollbar(int lineNo)
{
    int maxWidth = GetScrollWidth(); 
    int lineWidth = 0;
    if (lineNo == -1)  // scan through all lines
    {                  // faster ERT144223
      lineWidth = 0;
      int maxLine = GetLineCount();
        int myline  = 1;
      int len = 0;
      for (int line = 0; line < maxLine; line++) 
	{
	  len = LineLength(line);
            if (len > lineWidth)
	    {
	      lineWidth = len;
	      myline = line;
	    }
	}       // we only need the longest lines pixel width
      lineWidth = TextWidth(wxSTC_C_DEFAULT, GetLine(myline));
      if (lineWidth > maxWidth)  
	maxWidth = lineWidth;
    }
    else
    {
        lineWidth = TextWidth(wxSTC_C_DEFAULT, GetLine(lineNo));
        if (lineWidth > maxWidth)
            maxWidth = lineWidth;
    }
    SetScrollWidth(maxWidth);
}

// happens in idle time, so keep operations short, if possible

void StcWindow::OnUpdateUI(wxStyledTextEvent& event)
{
  IdeStcDocument* docx = GetStcDocument();  // 163466 Use this approach for crash prevention

    if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "010 S::OnUpdateUI(%d) \n", event.GetId());
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "StcWindow::OnUpdateUI (%d) %s\n",
                event.GetId(), wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

  // See if the linenumber margin needs to grow (135062)
    if (GetMarginWidth(M_LINENUM) != 0) //Make sure margin is visible
    RecalcLineMargin();

    if (GetConfigBrace()) // return bracematch flag  125664
    {
      // fix for 125664, note to self, this brace match ONLY works  
      // backwards, if you attempt a forward BraceMatch, nothing
      // happens. Can we do forward too, yes we can. Brilliant.
        BraceHighlight(wxSTC_INVALID_POSITION, wxSTC_INVALID_POSITION);                 // Clear previous BraceMatch
        char backward_char = GetCharAt(GetCurrentPos() - 1);                            // get backward match char
        char forward_char  = GetCharAt(GetCurrentPos());                                // get forward match char
        if ((backward_char == '}') || (backward_char == ')') || (backward_char == ']')) // backward match
	{
	  int currentBrace = GetCurrentPos() - 1;
	  int matchingBrace = BraceMatch(currentBrace); // find the other end     
	  if (matchingBrace != wxSTC_INVALID_POSITION) 
	    BraceHighlight(matchingBrace, currentBrace);
	  else
	    BraceBadLight(currentBrace);
	}
        else if ((forward_char == '{') || (forward_char == '(') || (forward_char == '[')) //forward match
	{
	  int currentBrace = GetCurrentPos();
	  int matchingBrace = BraceMatch(currentBrace); // find the other end     
	  if (matchingBrace != wxSTC_INVALID_POSITION) 
	    BraceHighlight(matchingBrace, currentBrace);
	  else
	    BraceBadLight(currentBrace);
	}
    }
  
 
    IdeStcView* viewx = (IdeStcView*)GetView(); // check icon work --- should be done in its own event handler!
  if (viewx && docx)                           // because doing it here is a little "heavy"
    {
        if (GetReadOnly())
            viewx->ChangeAuiBitmap(EwIconReadOnly);
        else if (docx->IsModified())
            viewx->ChangeAuiBitmap(EwIconModified);
        else if (!docx->IsModified())
            viewx->ChangeAuiBitmap(EwIconRegular);
      

      // if not debugging, turn off margin clicks to set breakpoints
      //IdeStcDocument *sdoc = (IdeStcDocument  *)viewx->GetDocument();
      //if (docx)
	{
        /*
         * Enable/Disable margin breakpoints
         * Check if debugging and compare to previously stored state
         * Only change the margin sensitivity if there's a difference 135509
         */
        int debug_state = docx->isDebugging();
            if (debug_state != GetWasDebugging())
        {
          SetMarginSensitive(M_BRKPTS, debug_state); // this is a heavy call
                SetWasDebugging(debug_state);
        }

#if 0
    // MEM 2009-04-30 I hate to add this here, but there is no other way for the build items to 
    // keep in sync with the debugger stuff at the momment. Once an ALL_IS_CLEAR message is 
    // implemented by the debugger support module, then maybe I will be able to do this differently.
    if (sdoc == sdoc->GetDocumentManager()->GetCurrentDocument())
    {
      viewx->UpdateMenus();
      viewx->UpdateToolbars();
    }
#endif
 	}

      // report so stuff 
        IdeFrame* frame = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
        if (frame)
	{
	  wxString statustxt = wxString::Format(wxT("%s Ln %d Col %d %s"), 
                                                  GetReadOnly() ? "R" : (docx->IsModified() ? "*" : "W"),
						GetCurrentLine() + 1,
						GetColumn(GetCurrentPos()) + 1,
                                                  GetOvertype() ? "[OVR]" : "[INS]");
            frame->SetStatusText(statustxt, IDE_MODE_FIELD);
	}
    }

  event.Skip(true);
}

void StcWindow::OnCharAdded(wxStyledTextEvent& event)
{
  IdeStcDocument* docx = GetStcDocument();
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "011 S::OnCharAdded (%d)\n", event.GetId());
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "StcWindow::OnCharAdded (%d) %s\n",
                event.GetId(), wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

    // If there's a match count being displayed, clear it 135807
    if (GetMatchCountDisplayed())
    {
        IdeFrame* frame = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
        frame->UnisonStatusText(wxT(""), USTATUS_FOREVER);
        SetMatchCountDisplayed(false);
    }

    // Start a timer to highlight identical words 135807
    if (GetHighlightEnable() && GetHighlightMatch())
        StartHighlightTimer();

  // 129961 editor indentation issue, make new line match old lines indentation.
  const int line = GetCurrentLine(); // what line we are on now
  int chr = event.GetKey(); //Stc will only add printable chars to the control
    if (chr == '\n')                   // check is Enter has been pressed
    {
        const int indent = line < 1 ? 0 : GetLineIndentation(line - 1); // indent on previous line
        if (indent > 0)                                                 // is the previous line indentation greater than 0
	{              // otherwise we dont have to do anything
	  SetLineIndentation(line, indent);  // indent the current line
	  GotoPos(GetLineIndentPosition(line));  // and set the caret there
	}
    }
  AdjustHScrollbar(line); //144223
  // Start the timer for type-ahead help 135509
  StartTypeAheadTimer();
}

void StcWindow::OnMarginClick(wxStyledTextEvent& event)
{
  IdeStcDocument* docx = GetStcDocument();
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "012 S::OnMarginClick(%d)\n", event.GetId());
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "StcWindow::OnMarginClick  (%d) %s\n",
                event.GetId(), wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

  const int line = LineFromPosition(event.GetPosition());
  const int margin = event.GetMargin(); // which margin 125664 
  // int markermask = MarkerGet(line); // get current setting

  if (margin == M_FOLD)
    {
      const int level = GetFoldLevel(line);
        if ((level & wxSTC_FOLDLEVELHEADERFLAG) != 0)
        ToggleFold(line);
    }    
  else if (margin == M_BRKPTS)
    {
      int isdebug = false;
        IdeStcView* viewx   = (IdeStcView*)GetView(); // get view to ask the doc if we are debugging
      if (viewx)
	{
	  IdeStcDocument* docx = (IdeStcDocument*)viewx->GetDocument();
	  if (docx)
	    {
                IdeFrame* frame = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
                int       got   = docx->set_break_line(line + 1); //125069 fix line off by one issue
                if (got == -1 && frame)                           // tell them it cant be done
		{
                    if (!viewx->WaitForDebugger())
                    {
                        frame->UnisonStatusText("Can not set breakpoint - not debugging");
                        wxLogMessage(wxT("Can not set breakpoint - not debugging"));
                    }
                    else
                    {
                        frame->UnisonStatusText("Can not set breakpoint during debugger initialization.");
                        wxLogMessage(wxT("Can not set breakpoint during debugger initialization."));
                    }
                }
                else if (got == 1 && frame) // tell them it cant be done
                {
                    frame->UnisonStatusText("the debugger is running, can not create breakpoints");
		}
	      
	      // wxString outv = wxString::Format( "Added breakpoint at %s:%d", 
	      //    docx->GetFilename().c_str(), line );  
	      // frame->SetStatusText( outv.c_str() );
            }
	    }
	}
    else
        event.Skip();
}


/*
 * Recalculate the line number margin width
 * based on the current line count to keep 
 * the margin wide enough to hold all characters. (135062)
 */
void StcWindow::RecalcLineMargin()
{
  IdeStcDocument* docx = GetStcDocument();
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "013 S::RecalcLineMargin() \n");
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "StcWindow::RecalcLineMargin() %s\n", wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

  int num_lines = GetLineCount();

    if (num_lines != GetPrevLines())
    {
        // Add one char to linecount width to be safe
        int width = TextWidth(wxSTC_STYLE_LINENUMBER, wxString::Format("_%d", num_lines));
        SetMarginWidth(M_LINENUM, width);
        SetPrevLines(num_lines);
        if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
            fprintf(stderr, "013a S::RecalcLineMargin() now has  l=%d w=%d\n", num_lines, width);
  }
//    wxLogMessage( wxT("Line count: %d  Margin width: %d"), num_lines, width );
}


// this is used to select the embedded arrows in the popup and to select a resulting
// function ( not used at this time ).
void StcWindow::OnCalltip(wxStyledTextEvent& /*event*/)
{
  // figure out WHICH calltip we are showing, and 
  // if the event.GetPosition() is 1 or 2, and the
  // call tip has more tips, replace the  CallTipShow(start, calltip);
#if 0
   wxLogMessage( wxT("StcWindow::OnCalltip()   pos=%d,key=%d,mod=%d,modt=%d,str=%s"), 
 		event.GetPosition(), // <- this number increments when you clicky the arrows
 		event.GetKey(),
 		event.GetModifiers(),
 		event.GetModificationType(),
 		event.GetText().c_str() );
   wxLogMessage( wxT("   len=%d,ladd=%d,line=%d,fnow=%d,fpre=%d,mar=%d,mess=%d"), 
 		event.GetLength(),
 		event.GetLinesAdded(),
 		event.GetLine(),
 		event.GetFoldLevelNow(),
 		event.GetFoldLevelPrev(),
 		event.GetMargin(),
 		event.GetMessage() );
   wxLogMessage( wxT("   wp=%d,lp=%d,lstt=%d,x=%d,y=%d,dtxt=%s,adm=%d,shf=%d,ctrl=%d,alt=%d"), 
 		event.GetWParam(),
 		event.GetLParam(),
 		event.GetListType(),
 		event.GetX(),
 		event.GetY(),
 		event.GetDragText().c_str(),
 		event.GetDragAllowMove(),
 		event.GetShift(),
 		event.GetControl(),
 		event.GetAlt());
#endif
}

void StcWindow::OnDwell(wxStyledTextEvent& event)
{  
  IdeStcDocument* docx = GetStcDocument();
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "014 S:OnDwell(%d):\n", event.GetId());
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "StcWindow::OnDwell (%d) %s\n",
                event.GetId(), wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());
 
  if (m_popupmenu) // don't process dwell if there is a popup menu active
      return;

  // if we have a hyperlink in progress, don't do the dwell
    if (m_hyperlink_in_progress) // 147926 MEM 2013-05-06
  {
    return;
  }  

    IdeStcDocument* sdoc  = NULL;
    ewView*         viewx = GetView();
    if (viewx)
      sdoc = (IdeStcDocument*)viewx->GetDocument();


    if (sdoc && sdoc->internal_debug() & DEBUGSTC_FUNC2)
    {
        fprintf(stderr, "StcWindow::OnDwell()   pos=%d,key=%d,mod=%d,modt=%d,str=`%s`\n",
		    event.GetPosition(), // <- this number increments when you clicky the arrows
		    event.GetKey(),
		    event.GetModifiers(),
		    event.GetModificationType(),
                event.GetText().c_str());
        fprintf(stderr, "   len=%d,ladd=%d,line=%d,fnow=%d,fpre=%d,mar=%d,mess=%d\n",
		    event.GetLength(),
		    event.GetLinesAdded(),
		    event.GetLine(),
		    event.GetFoldLevelNow(),
		    event.GetFoldLevelPrev(),
		    event.GetMargin(),
                event.GetMessage());
        fprintf(stderr, " wp=%d,lp=%d,lstt=%d, x=%d, y=%d, dtxt=`%s`,adm=%d,shf=%d,ctrl=%d,alt=%d \n",
		    event.GetWParam(),
		    event.GetLParam(),
		    event.GetListType(),
		    event.GetX(),
		    event.GetY(),
		    event.GetDragText().c_str(),
		    event.GetDragAllowMove(),
		    event.GetShift(),
		    event.GetControl(),
		    event.GetAlt());
      
      wxPoint gp = GetPosition();
      wxPoint gsp = GetScreenPosition(); 
      wxRect rect = GetScreenRect();
      wxSize sz = GetSize();
      wxSize vsz = GetVirtualSize();
      
        fprintf(stderr, " OnDwell control gsp(%d,%d) r(%d,%d,%d,%d) sz(%d,%d), vsz(%d,%d), gp(%d,%d) \n",
		    gsp.x, gsp.y, 
		    rect.x, rect.y, rect.width, rect.height, 
		    sz.x, sz.y,
		    vsz.x, vsz.y,
                gp.x, gp.y);
    }

  // stop the popups when the stc isnt visible!!!
  if (!IsShownOnScreen())
    {
        if (sdoc && sdoc->internal_debug() & DEBUGSTC_FUNC2)
            fprintf(stderr, " OnDwell control IsShownOnScreen() = %s\n", IsShownOnScreen() ? "true" : "false");
      return;
    }

  wxPoint mp = ::wxGetMousePosition();
  wxPoint cp = ScreenToClient(mp); 
  
    if (sdoc && sdoc->internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, " OnDwell control mouse(%d,%d) client (%d,%d)\n",
                mp.x, mp.y,
                cp.x, cp.y);
  
    if (cp.x < 0 || cp.y < 0) // REJECT THIS ! sheesh its not even in the window.
    {                         // this will cut down the incidences of matching, but the event
                              // processing needs to be fixed. 125540
      // wxLogMessage( wxT("OnDwell mouse is outside client(%d,%d) REJECTED."), cp.x, cp.y  );
      return;
    }   
  
    if (event.GetPosition() != -1) // do dwell lookup
    { // figure out where the start of the word is
        int start = WordStartPosition(event.GetPosition(), true);
      if (start != -1 && start <= event.GetPosition())  // we found it
	{
      // Check if variable is a class/structure member
      start = FindVariableHierarchy(start);

            wxString word = GetTextRange(start, WordEndPosition(event.GetPosition(), true));
            if (!word.IsEmpty())
	    {
                if (sdoc && sdoc->internal_debug() & DEBUGSTC_FUNC2)
                    fprintf(stderr, "Dwell on word at %d = `%s`\n", start, word.c_str());
                if (viewx)
                {
                    ewDocManager* docx = viewx->GetDocumentManager();
                    if (docx && sdoc)
                    {
                        if (sdoc->isDebugging()) ///are we actively using the debugger?
			{ // we'll need to ask the debugdoc/debugger for the tool tip string

                            sdoc->debug_tip_request(word, event.GetPosition()); // async...
			}
		      else // lookup (other) information
			{
                            if (event.GetPosition() == GetCurrentPos()) // only if dwell pos == current pos
			    { 
                                IdeCscopeDocument* cscopeme = (IdeCscopeDocument*)docx->FindDocument("Cscope", ewDOCVIEW_SERVICE);
                                if (cscopeme != NULL) // and only if weve searched before
				{
				  int csmode = cscopeme->GetMode();
                                    if (csmode < 9)
                                        cscopeme->SetCscope(csmode, word); // do it.
				}
			    }
 			}
		    }
		}
	    }
	}
    }
}


// something changed ... used to report back to ewdocview framework
void StcWindow::OnChange(wxStyledTextEvent& event)
{
  IdeStcDocument* docx = GetStcDocument();
    IdeFrame*       frame = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
    if (docx && !frame->GetExtModifDecetLock())
	{
      // MEM 2012-04-16 SPR 142201
    bool detectedExternalMod = false; 
		frame->SetExtModifDecetLock(true);
		docx->DetectExternalModification(detectedExternalMod);
    frame->SetExtModifDecetLock(false);
  }
    // Send an update notification to the Language Server
    if (lspOptions.enable)
        lspManager.OnChange(event);

    event.Skip(false); // we handled it
}

/// Only on the GTK+ version. Indicates that the user has dragged a URI  such as a file 
// name or web address onto Scintilla. The container could interpret this as a request to open the file.  
void StcWindow::OnUriDrop(wxStyledTextEvent& event)
{
  IdeStcDocument* docx = GetStcDocument();
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "018 S::OnUriDrop() \n");

    wxLogMessage(wxT("IdeStcView::OnUriDrop() pos=%d,key=%d,mod=%d,modt=%d,str=%s"),
		event.GetPosition(), // <- this number increments when you clicky the arrows
		event.GetKey(),
		event.GetModifiers(),
		event.GetModificationType(),
                 event.GetText().c_str());
    wxLogMessage(wxT("   len=%d,ladd=%d,line=%d,fnow=%d,fpre=%d,mar=%d,mess=%d"),
		event.GetLength(),
		event.GetLinesAdded(),
		event.GetLine(),
		event.GetFoldLevelNow(),
		event.GetFoldLevelPrev(),
		event.GetMargin(),
                 event.GetMessage());
    wxLogMessage(wxT("   wp=%d,lp=%d,lstt=%d,x=%d,y=%d,dtxt=%s,adm=%d,shf=%d,ctrl=%d,alt=%d"),
		event.GetWParam(),
		event.GetLParam(),
		event.GetListType(),
		event.GetX(),
		event.GetY(),
		event.GetDragText().c_str(),
		event.GetDragAllowMove(),
		event.GetShift(),
		event.GetControl(),
		event.GetAlt());
}

void StcWindow::OnDoDrop(wxStyledTextEvent& event)
{
  IdeStcDocument* docx = GetStcDocument();
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "019 S::OnDoDrop() \n");

    wxLogMessage(wxT("IdeStcView::OnDoDrop()  pos=%d,key=%d,mod=%d,modt=%d,str=%s"),
		event.GetPosition(), // <- this number increments when you clicky the arrows
		event.GetKey(),
		event.GetModifiers(),
		event.GetModificationType(),
                 event.GetText().c_str());
    wxLogMessage(wxT("   len=%d,ladd=%d,line=%d,fnow=%d,fpre=%d,mar=%d,mess=%d"),
		event.GetLength(),
		event.GetLinesAdded(),
		event.GetLine(),
		event.GetFoldLevelNow(),
		event.GetFoldLevelPrev(),
		event.GetMargin(),
                 event.GetMessage());
    wxLogMessage(wxT("   wp=%d,lp=%d,lstt=%d,x=%d,y=%d,dtxt=%s,adm=%d,shf=%d,ctrl=%d,alt=%d"),
		event.GetWParam(),
		event.GetLParam(),
		event.GetListType(),
		event.GetX(),
		event.GetY(),
		event.GetDragText().c_str(),
		event.GetDragAllowMove(),
		event.GetShift(),
		event.GetControl(),
		event.GetAlt());
}

void StcWindow::OnModifyRo(wxStyledTextEvent&)
{
  IdeStcDocument* docx = GetStcDocument();
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "020 S::OnModifyRo() \n");

  //wxLogMessage( wxT("IdeStcView::OnMofifyRo()" ));
    IdeFrame* frame = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
    if (frame)
    {
        frame->UnisonStatusText("The active document is Read Only.");
    }
  wxBell();
}

/** MouseWheel event, called whenever the mouse wheel is rotated.
    Shift+Mousewheel will scroll by page instead of by n lines.
*/
void StcWindow::OnMouseWheel(wxMouseEvent& event)
{
  IdeStcDocument* docx = GetStcDocument();
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "021 S::OnMouseWheel(%d) m2 mode=%d \n", event.GetId(), GetM2PasteMode());
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "StcWindow::OnMouseWheel (%d) %s\n",
                event.GetId(), wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

    if (GetM2PasteMode() == M2_WHEEL_MODE) //137694
    StartM2PasteTimer();
  
  // Holding shift while rotating the mouse wheel should scroll pages
  if (event.ShiftDown() && event.GetWheelRotation() < 0)
    {
      CmdKeyExecute(wxSTC_CMD_PAGEDOWN);
      return;
    }
  else if (event.ShiftDown() && event.GetWheelRotation() > 0)
    {
      CmdKeyExecute(wxSTC_CMD_PAGEUP);
      return;
    }
    else if (event.GetWheelRotation() > 0)
    {
        LineScroll(0, -GetMousewheelLines());
    }
    else if (event.GetWheelRotation() < 0)
    {
        LineScroll(0, GetMousewheelLines());
  }

  // Handle the smart highlighting 135807
    if (docx && !(docx->internal_debug() & DEBUGSTC_KILL1))
    {
      ClearHighlighting();  // HELP -- THIS CALL SHOULD BE GATED BY GetHighlightEnable()
    }
  else 
        fprintf(stderr, "021 S::OnMouseWheel(%d) ClearHighlighting() disabled \n", event.GetId());
    

    if (GetHighlightEnable() && GetHighlightMatch())
    {
     HighlightVisibleMatches(m_match_word);
   }
//  event.Skip();  // Don't skip any more now that we handle the scroll internally 135807
}

/** f1 help decider functionality 126465
    @param cpos  pass in the current position
    @param inword  this is the word the current position is in
    @param pword  this is the previous word 
    @param pword  this is the next word 
    @param psep  these are the character that seperate the word and previous word, if any
    @param nsep  these are the character that seperate the word and next word, if any
    @return returns  true if the cpos identified a word otherwise it returns false.
    
    example :
              IntM1D Alarms = VI.ReadAlarms(OviSlot2);
                                     ^
              s....e_s....e_-_se-s...^....e-s......e--

	      The ^ is the current caret position
              The s is the start of a word
              The e is the end of a word
              The . is inside of a word
              The _ is a space
              The - is a non space, non word character

	      NextWord () would return OviSlot2
	      PrevWord () would return VI
	      ToNextWord() would return "("
	      ToPrevWord() would return "."
 
*/
int StcWindow::WordInfo(int cpos, wxString& inword, wxString& pword, wxString& nword, wxString& psep, wxString& nsep)
{
  IdeStcDocument* docx = GetStcDocument();
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "022 S::WordInfo() \n");

    int      wsrt   = WordStartPosition(cpos, true);
    int      wend   = WordEndPosition(cpos, true);
    wxString myword = GetTextRange(wsrt, wend); // see if we fished out a word.
  //  wxLogMessage( wxT("WordInfo(%d) search %d to %d, `%s`"),  // report phase 1 results
  //		cpos, wsrt, wend, myword.c_str() );
  inword = myword;
  
  if (myword.IsEmpty()) // nothing at the cpos.
    return false;
  
    int      nwsrt   = WordStartPosition(wsrt, false); // find the start of the word up to the previous word
    int      nwend   = WordEndPosition(wend, false);   // find the end of the word up to the next word
    wxString omyword = GetTextRange(nwsrt, nwend);     // not much of a change...
  //   wxLogMessage( wxT("WordInfo(%d) extended search %d to %d, `%s`"),  // report phase 2 results
  // 		cpos, nwsrt, nwend, omyword.c_str() );
  
    int      psrt   = WordStartPosition(nwsrt - 1, true); // find the start of the word up to the previous word
    int      pend   = WordEndPosition(nwsrt - 1, true);   // find the end of the word up to the next word
    wxString ptword = GetTextRange(psrt, pend);           // not much of a change...
  //   wxLogMessage( wxT("WordInfo(%d) previous word %d to %d, `%s`"),  // report phase 3 results
  // 		nwsrt-1, psrt, pend, ptword.c_str() );
  pword = ptword;
  
    int      nsrt   = WordStartPosition(nwend + 1, true); // find the start of the word up to the previous word
    int      nend   = WordEndPosition(nwend + 1, true);   // find the end of the word up to the next word
    wxString ntword = GetTextRange(nsrt, nend);           // not much of a change...
  //   wxLogMessage( wxT("WordInfo(%d) next word %d to %d, `%s`"),  // report phase 4 results
  // 		nwend+1, nsrt, nend, ntword.c_str() );
  nword = ntword;
  
    psep = GetTextRange(pend, wsrt);
  psep = psep.Trim(true);
  psep = psep.Trim(false);
    nsep = GetTextRange(wend, nsrt);
  nsep = nsep.Trim(true);
  nsep = nsep.Trim(false);
  
  return true;
}

/*
 * Find the next or previous location of the selected text
 * and scroll the display into view 135807
 */
int  StcWindow::FindSelection(search_direction srch_dir, int flags, bool notify)
{
  IdeStcDocument* docx = GetStcDocument();
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "023 S::FindSelection() \n");

  wxString myword;
  int newLocation = -1;
  int sel_srt = GetSelectionStart();
  int sel_end = GetSelectionEnd();
    if (sel_end - sel_srt > 0) // have a selection
  {
        myword = GetTextRange(sel_srt, sel_end);
        if (srch_dir == srch_reverse)
        {
            //wxLogMessage( wxT("CTRL-H - Search backwards - %s, sel_srt: %d sel_end: %d"), myword.c_str(), sel_srt, sel_end );
            SetCurrentPos(sel_srt);
            SearchAnchor();
            newLocation = SearchPrev(flags, myword);
            if (newLocation != -1)
            {
                EnsureVisible(LineFromPosition(newLocation)); //125664 open folds if necessary
                SetSelectionStart(newLocation);
                SetSelectionEnd(newLocation + myword.size());
                EnsureCaretVisible();
                if (GetHighlightEnable() && GetHighlightMatch())
                    HighlightVisibleMatches(m_match_word);
            }
            else
            {
                SetSelectionStart(sel_srt);
                SetSelectionEnd(sel_end);
                if (notify)
                {
                    wxString  msg_txt = wxString::Format("Search backward - no more matches for \"%s\"", myword.c_str());
                    IdeFrame* frame   = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
                    frame->UnisonStatusText(msg_txt, USTATUS_VSHORT);
        }
      }
    } // if srch_reverse

        else if (srch_dir == srch_forward)
        {
            //wxLogMessage( wxT("CTRL-H - Search forward - %s, sel_srt: %d sel_end: %d"), myword.c_str(), sel_srt, sel_end );
            newLocation = FindText(sel_end,
                                   GetLength(),
                                   myword,
                                   flags);
            //wxLogMessage (wxT("OnKeyDown():  newLocation %d"), newLocation);
            if (newLocation != -1)
            {
                EnsureVisible(LineFromPosition(newLocation)); //125664 open folds if necessary
                SetSelectionStart(newLocation);
                SetSelectionEnd(newLocation + myword.size());
                EnsureCaretVisible();
                if (GetHighlightEnable() && GetHighlightMatch())
                    HighlightVisibleMatches(m_match_word);
            }
            else
            {
                SetSelectionStart(sel_srt);
                SetSelectionEnd(sel_end);
                if (notify)
                {
                    wxString  msg_txt = wxString::Format("Search forward - no more matches for \"%s\"", myword.c_str());
                    IdeFrame* frame   = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
                    frame->UnisonStatusText(msg_txt, USTATUS_VSHORT);
        }
      }
    } // if srch_forward
  } // if selection
  return (newLocation);
}

/*
 * This gets called after a hold-off time to scan the document
 * and highlight any word matches that are in the current view.  135807
 */
void StcWindow::OnTimerHighlight(wxTimerEvent& event)
{
  IdeStcDocument* docx = GetStcDocument();
//   if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
//     fprintf (stderr, "024 S::OTH %d\n", event.GetId() );
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "StcWindow::OnTimerHighlight (%d) %s\n",
                event.GetId(), wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

  int mypos         = GetCurrentPos();
  int word_srt      = WordStartPosition(mypos, true);
  int word_end      = WordEndPosition(mypos, true);
  int word_style    = GetStyleAt(mypos);

    if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "024- S::OnTimerHighlight(%d)  %d,%d,%d,0x%X\n", event.GetId(), mypos, word_srt, word_end, word_style);

    m_match_word = GetTextRange(word_srt, word_end);

  //wxLogMessage( wxT("OnTimerHighlight() - cur_word: %s prev_word: %s"), m_match_word.c_str(), prev_word.c_str() );

  // If the cursor is in an empty space, clear all the matches and exit.
    if (word_srt == word_end)
    {
        if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
            fprintf(stderr, "024a S::OnTimerHighlight(%d) `%s`\n", event.GetId(), m_match_word.c_str());
    SetHighlightMatch(false);
    ClearHighlighting();
    return;
  }
  // We're inside a word
    else
    {
        if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
            fprintf(stderr, "024b S::OnTimerHighlight(%d) 0x%X\n", event.GetId(), word_style);
        // List exceptions here
        // -- don't match words that are comments, numbers, strings, or base c++ keywords
        if (word_style == wxSTC_C_COMMENT || word_style == wxSTC_C_COMMENTLINE || word_style == wxSTC_C_COMMENTDOC || word_style == wxSTC_C_NUMBER || word_style == wxSTC_C_STRING || word_style == wxSTC_C_PREPROCESSOR || word_style == wxSTC_C_WORD)
        {
            if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
                fprintf(stderr, "024c S:OnTimerHighlight(%d) matched %d\n", event.GetId(), word_style);
        SetHighlightMatch(false);
        ClearHighlighting();
        return;
    }

    // We got a valid word.  Match it!
        else
        {
            if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
                fprintf(stderr, "024d S::OnTimerHighlight(%d) word: %s style: %d end_styled: %d\n",
                        event.GetId(), m_match_word.c_str(), word_style, GetEndStyled());
        ClearHighlighting();
        HighlightVisibleMatches(m_match_word);
    }
  }
  //wxLogMessage( wxT("OnTimerHighlight"));
}

/*
 * This function will walk through all the visible code and 
 * highlight any words that match the word currently under
 * the cursor.  A quick way to see where something is used.
 * RM 135807
 */
void StcWindow::HighlightVisibleMatches(const wxString& in_word)
{
  IdeStcDocument* docx = GetStcDocument();
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "025 S::HighlightVisibleMatches() \n");
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "StcWindow::HighlightVisibleMatches (%s) %s\n",
                in_word.c_str(), wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

  int word_style = 0;  // VG initialized this to 0
  int new_loc    = 0;
  int max_loc    = GetLength();
  int word_sz    = in_word.size();
  int first_line = GetFirstVisibleLine();
    int num_lines  = LinesOnScreen() + 1;
  int last_line  = first_line + num_lines;
  int srt_pos = 0, end_pos = 0;

  // If we're not at line 0, back it up one more
    if (first_line)
        first_line--;

    // Don't go past the EOF
    if (last_line > GetLineCount())
        last_line = GetLineCount();

    if (docx && docx->internal_debug() & DEBUGSTC_FUNC2)
    fprintf(stderr, "StcWindow::HighlightVisibleMatches() first_line: %d last_line: %d\n", first_line, last_line);

  SetHighlightMatch(true);

  // Search the visible window for matches
  // Need to use DocLineFromVisible() to decode code folding line numbers
    for (int cur_line = first_line; cur_line < last_line; cur_line++)
    {
    srt_pos = PositionFromLine(DocLineFromVisible(cur_line));
        end_pos = PositionFromLine(DocLineFromVisible(cur_line + 1));

        if (end_pos == -1)
        { // check for EOF
      end_pos = max_loc;
    }
    // Clear any previous highlighting on the line
    StartStyling(srt_pos, STC_SMART_HILIGHTING_MASK);
        SetStyling(end_pos - srt_pos, 0);

    new_loc = 0;
        while (new_loc != -1)
        {
            new_loc = FindText(srt_pos, end_pos, in_word, wxSTC_FIND_WHOLEWORD | wxSTC_FIND_MATCHCASE);
      //wxLogMessage( wxT("HighlightVisibleMatches() srt_pos: %d end_pos: %d Match loc: %d" ), srt_pos, end_pos, new_loc);
            if (docx && docx->internal_debug() & DEBUGSTC_FUNC2)
                fprintf(stderr, "StcWindow::HighlightVisibleMatches() srt_pos: %d end_pos: %d Match loc: %d\n", srt_pos, end_pos, new_loc);
            if (new_loc != -1)
            {
        word_style = GetStyleAt(new_loc);
        // List exceptions here
        // -- don't match words that are comments, numbers, strings, or base c++ keywords
                if (word_style != wxSTC_C_COMMENT && word_style != wxSTC_C_COMMENTLINE && word_style != wxSTC_C_COMMENTDOC && word_style != wxSTC_C_NUMBER && word_style != wxSTC_C_STRING && word_style != wxSTC_C_PREPROCESSOR && word_style != wxSTC_C_WORD)
        { 
          StartStyling(new_loc, STC_SMART_HILIGHTING_MASK);
                    SetStyling(word_sz, STC_SMART_HILIGHTING_MASK);
                    if (docx && docx->internal_debug() & DEBUGSTC_FUNC2)
                        fprintf(stderr, "StcWindow::HighlightVisibleMatches() Match! Line: %d Loc: %d Style: 0x%X\n",
                                LineFromPosition(new_loc), new_loc, word_style);
        }
        srt_pos = new_loc + word_sz;
      }
    }
  }
}

/*
 * Clears any smart highlighting in the currently viewable window 135807
 */
void StcWindow::ClearHighlighting()
{
  IdeStcDocument* docx = GetStcDocument();
//   if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
//     fprintf (stderr, "026 S::ClearHighlighting() \n" );
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "StcWindow::ClearHighlighting() %s\n",
                wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

  int first_line = GetFirstVisibleLine();
    int num_lines  = LinesOnScreen() + 1;
  int last_line  = first_line + num_lines;
  int max_loc    = GetLength();

  // If we're not at line 0, back it up one more
    if (first_line)
        first_line--;

    // Don't go past the EOF
    if (last_line > GetLineCount())
        last_line = GetLineCount();

 
  // Clear any highlighting
  // Need to use DocLineFromVisible() to decode code folding line numbers
    for (int cur_line = first_line; cur_line < last_line; cur_line++)
  {
    int srt_pos = PositionFromLine(DocLineFromVisible(cur_line));
        int end_pos = PositionFromLine(DocLineFromVisible(cur_line + 1));
    if (end_pos == -1)  // check for EOF
      end_pos = max_loc;
    StartStyling(srt_pos, STC_SMART_HILIGHTING_MASK);
        SetStyling(end_pos - srt_pos, 0);
  }

    if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "026b S::ClearHighlighting()  %d,%d,%d \n", first_line, num_lines, last_line);
}

/*
 * We need to handle the window scrolling events manually
 * in order to highlight matches after a scroll occurs.
 * 
 * Otherwise, the system event handler will process the scroll event after 
 * we've already highlighted the matches we found in the window, causing us
 * to miss any new lines that just scrolled into view.  
 * What we really needed was a WindowScrolled() event...  RM  135807
 */
void StcWindow::OnWindowScroll(wxScrollWinEvent& event)
{
  IdeStcDocument* docx = GetStcDocument();
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "027 S::OnWindowScroll (%d) \n", event.GetId());
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "StcWindow::OnWindowScroll(%d) %s\n",
                event.GetId(), wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

  wxEventType type = event.GetEventType();
  //wxLogMessage( wxT("OnWindowScroll() type: %d id: %d" ), type, wxEVT_SCROLLWIN_LINEUP);
  
  // Only catching vertical scrolling  162831
  if (event.GetOrientation() != wxVERTICAL)
  {
      event.Skip();
      return;
  }

    if (type == wxEVT_SCROLLWIN_LINEUP)
    {
    LineScroll(0, -1);
  }
    else if (type == wxEVT_SCROLLWIN_LINEDOWN)
    {
    LineScroll(0, 1);
  }
    else if (type == wxEVT_SCROLLWIN_PAGEUP)
    {
    int num = LinesOnScreen();
    LineScroll(0, -num);
  }
    else if (type == wxEVT_SCROLLWIN_PAGEDOWN)
    {
    int num = LinesOnScreen();
    LineScroll(0, num);
  }
  else
    event.Skip(); // For dragging the scroll bar

  // Start a timer to highlight identical words 135807
  // 25ms holdoff, in case the user is dragging the scrollbar
    if (GetHighlightEnable())
        Start2HighlightTimer();
}

/*
 * Timer to hold off triggering type-ahead help
 */
void StcWindow::OnTimerTypeAhead(wxTimerEvent& event) // 135509
{
  IdeStcDocument* docx = GetStcDocument();
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "028 S:OnWindowScroll(%d) \n", event.GetId());
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "StcWindow::OnWindowScroll (%d) %s\n",
                event.GetId(), wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

    int pos = GetCurrentPos();
    if (pos > 0)
      {
        int start = WordStartPosition(pos, true);
        if ((pos - start) > 2 && !AutoCompActive())    // require 3 characters to show auto-complete
        {
        // GTK version crashes if nothing matches, so this check must be made for GTK
        // For MSW, it doesn't crash but it flashes on the screen (also not very nice)
        // confirmed as still a problem, only flashes in wxGTK, VG 3/39/07
  	    //if ( HasTagWord( GetTextRange(start, pos), GetTagWords()))
  	      //AutoCompShow(pos-start, GetTagWords());
        }
      }
  //wxLogMessage( wxT("OnTimerTypeAhead()"));
}

void StcWindow::OnUpdateNotification(wxTimerEvent&)
{
    lspManager.FlushNotificationEvents();
}

void StcWindow::OnCommand(wxCommandEvent& event)
{
    switch (event.GetId())
    {
    case IDE_STC_GOTO_DEFINITION:
    case IDE_STC_GOTO_DECLARATION:
    case IDE_STC_ON_HOTSPOT:
    {
        LSP::FileLocation fileloc = LSP::LSPManager::GetFileLoc(event.GetClientData());
        if (!fileloc.file.empty())
            NavigateTo(fileloc.file, fileloc.line, fileloc.character, event.GetInt());
        else if (event.GetId() == IDE_STC_ON_HOTSPOT)
            // if we weren't able to open this as a file, then try as an object.
            lspManager.TryObjectName(event.GetInt());
        else
        {
            IdeFrame* frame = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
            if (frame)
                frame->UnisonStatusText(LSP::LSPManager::GetErrorMessage(event.GetId()), USTATUS_SHORT);
        }
        return;
    }
    }

    lspManager.OnCommand(event);
}

bool StcWindow::Load(const wxString& filename)
{
    return lspManager.Load(filename);
}

bool StcWindow::Save(const wxString& filename)
{
    return lspManager.Save(filename);
}

void StcWindow::Close()
{
    lspManager.Close();
}

/*
 * Automatic code folding
 * all_levels:    TRUE  - collapses/expands every level
 *                FALSE - collapses/expands only the top level
 * fold_the_code: TRUE  - collapses the code
 *                FALSE - expands   the code
 */
void StcWindow::FoldCode(bool all_levels, bool fold_the_code) // 136539
{
  IdeStcDocument* docx = GetStcDocument();
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "029 S::FoldCode() \n");
  /*
   * According to the Scintilla document:
   * "Colourise (startPos, endPos)" is needed to force the lexer to style the document
   * between startPos and endPos.  If endPos is -1, the document is styled
   * from startPos to the end.
   * If the "fold" property is set to "1", fold levels are also set.
   * This causes a redraw.
   * 
   * We need to force a Colourise() because by default Scintilla only styles the document from the
   * start to the currently visible line.  Colourise (0, -1) forces it to style (set the fold levels)
   * for the entire document.  Once this is done, we can accurately check each line's fold levels.  RM 8/2/2011
   */
    Colourise(0, -1);

  // Process the entire file line-by-line
  int lines = GetLineCount();
    for (int i = 0; i < lines; i++)
    {
    int level = GetFoldLevel(i);
        if (level & wxSTC_FOLDLEVELHEADERFLAG)
        {
      // Fold all levels
            if (all_levels && fold_the_code && GetFoldExpanded(i))
            {
        ToggleFold(i);        
      }
      // Only fold top levels
            else if (!all_levels && fold_the_code && ((level & wxSTC_FOLDLEVELNUMBERMASK) == wxSTC_FOLDLEVELBASE) && GetFoldExpanded(i))
            {
        ToggleFold(i);        
      }
      // Expand all levels
            else if (all_levels && !fold_the_code && !GetFoldExpanded(i))
            {
        ToggleFold(i);
      }
      // Expand only top levels
            else if (!all_levels && !fold_the_code && ((level & wxSTC_FOLDLEVELNUMBERMASK) == wxSTC_FOLDLEVELBASE) && !GetFoldExpanded(i))
            {
        ToggleFold(i);
      }
    }
  }
  // Re-run the highlighter to update the window after folding/unfolding
    if (GetHighlightEnable())
        StartHighlightTimer();
}

/*
 * c++ '//' style comment toggling
 * 
 * If there's NO selection:  Toggle the comment state of the single line
 * If there is a selection:  Comment all out, unless all lines are already commented,
 *                           then uncomment all.
 * 
 * Leading whitespace is ignored.  
 * The user's cursor position and selection are preserved after the toggle. 136539
 */
void StcWindow::ToggleComments()
{
  IdeStcDocument* docx = GetStcDocument();
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "030 S::ToggleComments() \n");

  int sel_srt_offset;
  int sel_srt = GetSelectionStart();
  int sel_end = GetSelectionEnd();

  // Check if we have a selection
    if (sel_end - sel_srt > 0)
  {
        int linenum_srt = LineFromPosition(sel_srt);
        int linenum_end = LineFromPosition(sel_end);

    // Check to see if the user highlighted by dragging in the margin
    // [Cursor would be on a line below the selection]
        if (sel_end == PositionFromLine(linenum_end))
            --linenum_end;

    int num_lines   = linenum_end - linenum_srt + 1;

        sel_srt_offset           = (sel_srt - PositionFromLine(linenum_srt)) < 2 ? sel_srt - PositionFromLine(linenum_srt) : 2;
    bool all_lines_commented = true;

    // Check to see whether all lines are already commented.
        for (int i = linenum_srt; i <= linenum_end; ++i)
        {
      wxString line_txt    = GetLine(i);
      wxString trimmed_txt = line_txt.Trim(false); // Trim whitespace from the left
      // Check first two characters for a c++ style comment
            if (trimmed_txt.SubString(0, 1) != wxT("//"))
            {
        all_lines_commented = false;
        break;
      }
    }

    // Uncomment all the selected lines
        if (all_lines_commented)
        {
            BeginUndoAction();
            for (int i = linenum_srt; i <= linenum_end; ++i)
            {
        wxString line_txt   = GetLine(i);
        int first_slash     = line_txt.First('/');
        wxString new_string = line_txt.Remove(first_slash, 2);
        int new_pos = PositionFromLine(i);
        SetCurrentPos(new_pos);
        LineDelete();
        InsertText(GetCurrentPos(), new_string);
        // Re-create the selection so it looks like nothing changed
                SetSelection(sel_srt - sel_srt_offset, sel_end - (2 * num_lines));
      }
      EndUndoAction();
    }
    // Comment all the selected lines
        else
        {
            BeginUndoAction();
            for (int i = linenum_srt; i <= linenum_end; ++i)
            {
                InsertText(PositionFromLine(i), "//");
            }
            SetSelection(sel_srt + sel_srt_offset, sel_end + (2 * num_lines));
      EndUndoAction();
    }
  }

  // No selection, just toggle the comment on the current line
  else
  {
    int cur_pos = GetCurrentPos();
        int      linenum  = LineFromPosition(cur_pos);
    int line_srt = PositionFromLine(linenum);
    int line_end = GetLineEndPosition(linenum);
    wxString line_txt = GetLine(linenum);
    line_txt = line_txt.Trim(false); // Trim whitespace from the left

    // Already commented.  Uncomment it now.
        if (line_txt.SubString(0, 1) == wxT("//"))
        {
      BeginUndoAction();
      int slash_pos = FindText(line_srt, line_end, wxT("//"));
            SetSelection(slash_pos, slash_pos + 2);
      ReplaceSelection(wxT(""));
      // To set the cursor position back to where it was
      // use SetSelection() with the same start & stop values
      // because SetCurrentPos() creates a selection for some reason ...
      int offset = cur_pos - slash_pos;
      if (offset <= 0) 
        offset = 0;
      else if (offset >= 2) 
        offset = 2;      
            SetSelection(cur_pos - offset, cur_pos - offset);
      EndUndoAction();
    }
    // Not commented.  Comment it out.
        else
        {
            BeginUndoAction();
            InsertText(PositionFromLine(linenum), "//");
      int new_pos = GetCurrentPos();
      int offset  = new_pos - cur_pos;
            if (offset <= 0)
                offset = 0;
            else if (offset >= 2)
                offset = 2;
            SetSelection(cur_pos + offset, cur_pos + offset);
      EndUndoAction();
    }
  }
  EnsureVisible(GetCurrentLine()); // Unfold if necessary
}


bool StcWindow::IsHotSpot(const wxPoint& position)
{
    int style = GetStyleAt(PositionFromPoint(position));

    if (style == wxSTC_C_PREPROCESSOR || style == wxSTC_C_IDENTIFIER || style == wxSTC_C_WORD2)
    {
        return true;
	}

	return false;
}

void StcWindow::OnHotSpot(const wxPoint& position)
{
    if (!IsHotSpot(position))
    {
		return;
	}
    // set the hyperlink is in progress flag. This way, no new dwells will start. Of course,
    // if one has already started, we'll deal with it with the check for the semaphore below
    m_hyperlink_in_progress = true; // 147926 MEM 2013-05-06

	// We need GP to decide what to do with current word
    IdeFrame* frame = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
    if (frame)
    {
        IdeStcDocument* sdoc = GetStcDocument();
        if (sdoc)
        {
            std::string filename = sdoc->GetFilename().c_str();
	int pos = PositionFromPoint(position);
            if (lspManager.LineHasInclude(pos))
                lspManager.SendDefinitionRequestt(pos, IDE_STC_ON_HOTSPOT, filename);
            else
            {
                int stcCommand = (!m_alt_down ? IDE_STC_ON_HOTSPOT : IDE_STC_GOTO_DEFINITION);
                lspManager.SendSymbolInfoRequest(pos, stcCommand, filename);
            }
        }
    }

    // clear the hyperlink is in progress flag. Now we can do the dwells again.
    m_hyperlink_in_progress = false; // 147926 MEM 2013-05-06
}

void StcWindow::NavigateTo(const wxString& fileNameGoTo, int lineNumGoTo, int posGoTo, int wordPos)
{
    FinishHotSpot();

    IdeStcView* viewx = (IdeStcView*)GetView();
    if (viewx)
    {
        IdeStcDocument* docx = (IdeStcDocument*)viewx->GetDocument();
        if (!docx)
            return;

        ewDocManager* docmgr = docx->GetDocumentManager();
        if (docmgr && wxFileName::FileExists(fileNameGoTo))
        {
            IdeFrame* frame = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);

			ewContext cnt;
            docmgr->CreateDocument(fileNameGoTo, &cnt, wxDOC_SILENT);

            StcWindow* vw = ((IdeStcView*)(docmgr->GetCurrentView()))->GetEditor();
			
            if (vw)
            {
                posGoTo += vw->PositionFromLine(lineNumGoTo);
				vw->ClearHighlighting();
                if (posGoTo >= 0)
                {
                    int numLines  = vw->LinesOnScreen() + 1;
					int posLine = vw->LineFromPosition(posGoTo);
					int firstLine = vw->GetFirstVisibleLine();
					int lastLine  = firstLine + numLines - 1;
					int posEnd = vw->WordEndPosition(posGoTo, true);

                    if (posLine > lastLine || posLine < firstLine)
                    {
						int delta = numLines / 3;

						int visibleLine = 0;

						visibleLine = posLine - delta;

                        if (visibleLine > vw->GetLineCount())
                        {
							visibleLine = vw->GetLineCount() - numLines;
						}

                        if (visibleLine < 0)
                        {
							visibleLine = 0;
						}

						vw->ScrollToLine(visibleLine);
                    }

                    if (vw->LineFromPosition(posEnd + 1) == posLine)
                    {
						posEnd++;
                    }
                    else if (vw->LineFromPosition(posEnd) != posLine)
                    {
						posEnd = vw->GetLineEndPosition(posLine);
					}

                    if (vw == this)
                    {
						m_hyperlink_word_start = WordStartPosition(wordPos, true);
					}

                    vw->GotoPos(posEnd); // There is no direct way in STC to show the last character of the valiable/function.
					vw->GotoPos(posGoTo);
					vw->StartHotSpotHighlighter(posGoTo);
				}
				frame->RaisePage(vw->GetView());
				vw->SetFocus();
		}
	}
}
}

void StcWindow::StartHotSpot(bool isCtrl)
{
    m_hyperlink_clicked = false;
	m_hyperlink_word_start = -1;
	//EnableHyperlinks(true);

	wxPoint point = ScreenToClient(wxGetMousePosition());
	wxMouseEvent dummyMove(wxEVT_MOTION);
	dummyMove.m_controlDown = isCtrl;
    dummyMove.m_altDown = !isCtrl;
	dummyMove.m_x = point.x;
	dummyMove.m_y = point.y;
	ProcessEvent(dummyMove);
}

void StcWindow::FinishHotSpot()
{
    m_hyperlink_clicked = false;
	m_hyperlink_word_start = -1;
	//EnableHyperlinks(false);

	wxPoint point = ScreenToClient(wxGetMousePosition());
	wxMouseEvent dummyMove(wxEVT_MOTION);
	dummyMove.m_controlDown = false;
	dummyMove.m_x = point.x;
	dummyMove.m_y = point.y;
	ProcessEvent(dummyMove);
}

void StcWindow::EnableHyperlinks(bool enable)
{
    if (m_hyperlink_enabled != enable)
    {
        if (enable)
        {
			StopHighlightTimer(); 
			ClearHighlighting();
		}

		m_hyperlink_enabled = enable;
		StyleSetHotSpot(wxSTC_C_PREPROCESSOR, enable);
		StyleSetHotSpot(wxSTC_C_IDENTIFIER, enable);
		StyleSetHotSpot(wxSTC_C_WORD2, enable);
	}
}

void StcWindow::StartHotSpotHighlighter(int pos)
{
    StopHotSpotHighlitghter();

    int word_srt      = WordStartPosition(pos, true);
    int word_end      = WordEndPosition(pos, true);
    int word_style    = GetStyleAt(pos);

    m_match_word = GetTextRange(word_srt, word_end);

    if (word_srt != word_end)
    {
        StartStyling(word_srt, STC_SMART_HILIGHTING_MASK);
        SetStyling(word_end - word_srt, STC_SMART_HILIGHTING_MASK);
    }
}

void StcWindow::StopHotSpotHighlitghter()
{
}

void StcWindow::SuppressToolTips()
{
    m_ttip_suppress_till_done = true;
}

void StcWindow::EnableToolTips()
{
    m_ttip_suppress_till_done = false;
}

void StcWindow::HideToolTip()
{
    m_ttipTimer.Stop();
    m_ttip_once_hidden = true;

    lspManager.GetGui()->HideToolTip();
}

void StcWindow::StartToolTipTimer()
{
    IdeStcView*     viewx = (IdeStcView*)GetView();
    IdeStcDocument* docx = NULL;

    if (viewx)
        docx = (IdeStcDocument*)viewx->GetDocument();

    bool debuggerOnBreak = false;

    ewDocManager* docmgr = NULL;
    if (docx)
        docmgr = docx->GetDocumentManager();
        
    IdeDebugDocument* debugdoc = NULL;
    if (docmgr)
        debugdoc = (IdeDebugDocument*)docmgr->FindDocument("DebugService", ewDOCVIEW_SERVICE);
    if (debugdoc && (debugdoc->PollState() == EVM_DebuggerTargetStopped))
    {
        debuggerOnBreak = true;
    }

    if (lspOptions.enableToolTips && !m_ttip_once_hidden && !m_ttip_suppress_till_done && !debuggerOnBreak)
    {
        if (m_ttip_exit_point == wxPoint(-1, -1))
        {
            m_ttipTimer.Start(lspOptions.toolTipDelay, wxTIMER_ONE_SHOT);
        }
        else
        {
            wxPoint mousePos = ScreenToClient(wxGetMousePosition());

            double distance = sqrt(pow(((double)(mousePos.x - m_ttip_exit_point.x)), 2) + pow(((double)(mousePos.y - m_ttip_exit_point.y)), 2));

            if (distance > (double)m_ttip_move_radius)
            {
                HideToolTip();
            }
        }
    }
}

void StcWindow::OnToolTipTimer(wxTimerEvent& event)
{
    wxPoint mousePos = ScreenToClient(wxGetMousePosition());

    if (m_ttip_exit_point == wxPoint(-1, -1))
    {
        m_ttip_exit_point = mousePos;
    }

    int position = PositionFromPointClose(m_ttip_exit_point.x, m_ttip_exit_point.y);
    lspManager.SendHoverRequest(position);
}

/**  class IdeStcView constructor 
*/
IdeStcView::IdeStcView()
    : ewView()
    , m_frame(NULL)
    , m_stc(NULL)
    , current_icon(EwIconBlack)
    , m_calltipTimer(this)
    , m_calltipDuration(0)
    , m_queue_plot_delay(200)
    , // 142511 Set queued plot delay
    m_queuedPlotTimer(this, IDE_QUEUEDPLOTTIMER)
    , // 142511
    m_queuedPlotCache(NULL)
    ,                       // 142511
        m_bSelectedLines(false)    // spr 165210 valgrind uninit
        
{
  // broke when I made OnCommand non-virtual, fix here
    Connect(wxID_ANY, wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler(IdeStcView::OnCommand));
    Connect(wxID_ANY, wxEVT_COMMAND_FIND, wxFindDialogEventHandler(IdeStcView::OnFind));
    Connect(wxID_ANY, wxEVT_COMMAND_FIND_NEXT, wxFindDialogEventHandler(IdeStcView::OnFind));
    Connect(wxID_ANY, wxEVT_COMMAND_FIND_CLOSE, wxFindDialogEventHandler(IdeStcView::OnFind));
    Connect(wxID_ANY, wxEVT_COMMAND_FIND_REPLACE, wxFindDialogEventHandler(IdeStcView::OnFind));
    Connect(wxID_ANY, wxEVT_COMMAND_FIND_REPLACE_FIND, wxFindDialogEventHandler(IdeStcView::OnFind));
    Connect(wxID_ANY, wxEVT_COMMAND_FIND_REPLACE_ALL, wxFindDialogEventHandler(IdeStcView::OnFind));
    Connect(wxID_ANY, wxEVT_TIMER, wxTimerEventHandler(IdeStcView::OnTimer));

  // Connect queued plot timer 142511
    Connect(IDE_QUEUEDPLOTTIMER, wxEVT_TIMER, wxTimerEventHandler(IdeStcView::OnTimerQueuedPlot), NULL, this);
}

IdeStcView::~IdeStcView() 
{
  SetWindow(NULL); 
  m_frame = NULL;
  m_stc = NULL;
  DeleteQueuedPlotCache();
}

/** OnCreate()  ewDocManager or ewDocument creates a ewView via an
    ewDocTemplate. Just after the ewDocTemplate creates the ewView, 
    it calls ewView::OnCreate. In its OnCreate member function, the
    ewView can create a ewDocChildFrame or a derived class. This 
    ewDocChildFrame provides user interface elements to view and/or 
    edit the contents of the ewDocument. By default, simply returns 
    true. If the function returns false, the view will be deleted. 
*/
bool IdeStcView::OnCreate(ewDocument* doc, signed int) // flags)
{
  IdeStcDocument* docx = (IdeStcDocument*)doc;
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "032 V::OnCreate() \n");
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "IdeStcView::OnCreate()  %s\n",
                wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

  bool addpageselect = false;
    IdeFrame* frame         = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
  if (frame && frame->GetSettings())
      addpageselect = frame->GetSettings()->GetBool("/Aui/AddPageSelect");


  bool immediateMode = false;
    ewContext* cnt           = GetDocument()->GetContext();
    if (cnt != NULL && cnt->GetContextType() == ewContext::EW_EVOBJECT_CONTEXT_TYPE)
  {
        BaseSymbol* bs = cnt->GetBaseSymbol();
        if (bs && bs->GetType() == EV_IMM_MODE)
        {
            immediateMode = true;
            // Show the immediate pane if not shown
            if (frame)
            {
                // IsShown check is done in function
                frame->ShowImmediateNotebook();
            }
        }
  }

    wxAuiNotebook* farm = (wxAuiNotebook*)wxWindow::FindWindowById(immediateMode ? IDE_IMMEDIATEFARM : IDE_EDITORFARM);
  if (farm && doc)
    {
      m_frame = farm;
        m_stc   = new StcWindow(this, farm, wxDefaultPosition, wxDefaultSize, 0);
      if (m_stc)
	{
	  SetWindow(m_stc); 
	  wxString title;
	  doc->GetPrintableName(title);
            farm->AddPage(m_stc, title, addpageselect);

	 // get doc stats... and pick the right icon, fake it for now...
            if (m_stc->GetReadOnly())
                ChangeAuiBitmap(EwIconReadOnly);
	     else
                ChangeAuiBitmap(EwIconRegular);

	  return true; // success
	}
    }
   return false; // didnt work
}

/** Override this function to render the view on the given device context. */
void IdeStcView::OnDraw(wxDC*)
{
}

/// returns false if the debugger service is still coming up. returns true if
/// if the service is fully initialized or doesn't exist.
bool IdeStcView::WaitForDebugger()
{
  IdeStcDocument* docx = (IdeStcDocument*)GetDocument();
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "033 V::WaitForDebugger() \n");
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "IdeStcView::WaitForDebugger ()  %s\n",
                wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

    IdeStcDocument* sdoc   = (IdeStcDocument*)GetDocument();
    ewDocManager*   docmgr = (sdoc ? sdoc->GetDocumentManager() : 0);
    if (docmgr)
    {
        IdeDebugDocument* debugdoc = (IdeDebugDocument*)docmgr->FindDocument("DebugService", ewDOCVIEW_SERVICE);
    if (debugdoc)
     return !debugdoc->GetDebuggerOn();
  }
  return false;
}

// This gets called by the docmanager's updatemenus
exIdHandles IdeStcView::GetToolbarHandles()
{
  IdeStcDocument* docx = (IdeStcDocument*)GetDocument();
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "034 V::GetToolbarHandles() \n");
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "IdeStcView::GetToolbarHandles ()  %s\n",
                wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

  exIdHandles viewToolbarHandles;
    IdeStcDocument* sdoc             = (IdeStcDocument*)GetDocument();
  bool compileInProcess = UnisonCompileInProcess();
  bool amCurrentView = GetDocument() == GetDocumentManager()->GetCurrentDocument(); 

    if (amCurrentView)
  {
    // we no longer need the context
    /// TODO: probably should look to see if this document belongs to ANY loaded app lib
        if (UnisonCanExecGhost() // must be READY
        && !compileInProcess
        && !WaitForDebugger())
    {
      viewToolbarHandles.Add(BUILD_BUILD_ID);
      viewToolbarHandles.Add(BUILD_FORCE_ID);
      viewToolbarHandles.Add(BUILD_RELOAD_ID);
    }
    viewToolbarHandles.Add(FIND_MENU_ID);
    viewToolbarHandles.Add(FINDAGAIN_MENU_ID);
    viewToolbarHandles.Add(FINDAGAINBACK_MENU_ID);
    viewToolbarHandles.Add(FINDINFILES_MENU_ID);
    viewToolbarHandles.Add(REPLACE_MENU_ID);

        viewToolbarHandles.Add(CUT_MENU_ID);
        viewToolbarHandles.Add(COPY_PRIMARY_MENU_ID);
        viewToolbarHandles.Add(PASTE_MENU_ID);

        viewToolbarHandles.Add(wxID_PRINT);

    if (!compileInProcess)
    {  
      viewToolbarHandles.Add(SAVE_MENU_ID);
      viewToolbarHandles.Add(SAVEAS_MENU_ID);
    }
    else
    {
      viewToolbarHandles.Add(BUILD_CANCEL_ID);	//enable Cancel button  added in 08.07.2013, by LM, SPR126758
    }

    /// TODO: Should check if this is readonly.
        viewToolbarHandles.Add(UNDO_MENU_ID);
        viewToolbarHandles.Add(REDO_MENU_ID);
  }
  else
  {
    if (compileInProcess)
    {
      viewToolbarHandles.Add(BUILD_CANCEL_ID);  //enable Cancel button  added in 08.07.2013, by LM, SPR126758
    } 
  }

  // TODO: Add edit menu when we support the cut/copy/paste/undo etc.
  return viewToolbarHandles;
}

// this gets called by the doc manager's updatetoolbars
exIdHandles IdeStcView::GetMenuHandles()
{
  IdeStcDocument* docx = (IdeStcDocument*)GetDocument();
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "035 V::GetMenuHandles() \n");
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "IdeStcView::GetMenuHandles ()  %s\n",
                wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

    bool            compileInProcess = UnisonCompileInProcess();
    bool            amCurrentView    = GetDocument() == GetDocumentManager()->GetCurrentDocument();
    IdeStcDocument* sdoc             = (IdeStcDocument*)GetDocument();

  exIdHandles viewMenuHandles;
  //  TODO: should the clone/rename/delete be hooked up if something is selected?

    if (amCurrentView)
  {
    // add Find and Find Again
    viewMenuHandles.Add(FIND_MENU_ID);
    viewMenuHandles.Add(FINDAGAIN_MENU_ID);
    viewMenuHandles.Add(FINDAGAINBACK_MENU_ID);
    viewMenuHandles.Add(FINDINFILES_MENU_ID);
    viewMenuHandles.Add(FINDSELECTIONNEXT_MENU_ID);
    viewMenuHandles.Add(FINDSELECTIONPREV_MENU_ID);
    viewMenuHandles.Add(REPLACE_MENU_ID);

    viewMenuHandles.Add(GOTO_MENU_ID);
    viewMenuHandles.Add(LINENUMBERS_MENU_ID);

        viewMenuHandles.Add(ZOOMIN_ID);
        viewMenuHandles.Add(ZOOMOUT_ID);

    // TODO:IdeStcView::GetMenuHandles Add edit menu when we support the cut/copy/paste/undo etc.

    viewMenuHandles.Add(CUT_MENU_ID);
    viewMenuHandles.Add(CUT_LINE_MENU_ID);
    viewMenuHandles.Add(COPY_PRIMARY_MENU_ID);
    viewMenuHandles.Add(COPY_LINE_MENU_ID);
    viewMenuHandles.Add(DUPLICATE_LINE_MENU_ID); //135807
    viewMenuHandles.Add(PASTE_MENU_ID);
    viewMenuHandles.Add(SELECTALL_MENU_ID);
    viewMenuHandles.Add(IDE_STC_RECT_CUT);  
    viewMenuHandles.Add(IDE_STC_RECT_COPY);
    viewMenuHandles.Add(IDE_STC_RECT_PASTE);
    // TODO:IdeStcView::GetMenuHandles need to have this update based upon dirtiness of the data
    if (!compileInProcess)
    {  
            viewMenuHandles.Add(SAVE_MENU_ID);
       viewMenuHandles.Add(SAVEAS_MENU_ID);
    }
        viewMenuHandles.Add(REDO_MENU_ID);
        viewMenuHandles.Add(UNDO_MENU_ID);
    // we no longer need the context
    // 
    /// TODO: probably should look to see if this document belongs to ANY loaded app lib
        if (UnisonCanExecGhost() // must be READY
       && !compileInProcess
       && !WaitForDebugger())
    {
      viewMenuHandles.Add(BUILD_BUILD_ID); // make all dirty
      viewMenuHandles.Add(BUILD_FORCE_ID); // force make all
      viewMenuHandles.Add(BUILD_RELOAD_ID);
    }
    if (compileInProcess)
    {
      viewMenuHandles.Add(BUILD_CANCEL_ID);  //enable Cancel button  added in 08.07.2013, by LM, SPR126758
    }

    viewMenuHandles.Add(CLOSE_MENU_ID);
    viewMenuHandles.Add(CLOSE_ALL_MENU_ID);
    viewMenuHandles.Add(wxID_PRINT_SETUP);
    viewMenuHandles.Add(wxID_PREVIEW);
    viewMenuHandles.Add(wxID_PRINT);
  }
  else
  {
    if (!compileInProcess)
    {
      viewMenuHandles.Add(BUILD_CANCEL_ID);  //enable Cancel button  added in 08.07.2013, by LM, SPR126758
    }
  }

  return viewMenuHandles;
}

/// something else called this to update specific menu items based upon the system and document state
void IdeStcView::UpdateMenus()
{
  IdeStcDocument* docx = (IdeStcDocument*)GetDocument();
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "036 V::UpdateMenus() \n");
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "IdeStcView::UpdateMenus ()  %s\n",
                wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

    bool            compileInProcess = UnisonCompileInProcess();
    bool            amCurrentView    = GetDocument() == GetDocumentManager()->GetCurrentDocument();
    IdeStcDocument* sdoc             = (IdeStcDocument*)GetDocument();

    ex_menubar_manager* menu_bar_manager = GetDocumentManager()->GetMenuManager();
    if (menu_bar_manager && amCurrentView)
    {
        exIdHandles viewMenuHandles;
        viewMenuHandles.Add(BUILD_BUILD_ID); // make all dirty
        viewMenuHandles.Add(BUILD_FORCE_ID); // force make all
        viewMenuHandles.Add(BUILD_RELOAD_ID);

        if (UnisonCanExecGhost() // must be READY
            && !compileInProcess
            && !WaitForDebugger())
        {
            menu_bar_manager->enable_on(viewMenuHandles);
        }
        else
        {
            menu_bar_manager->enable_off(viewMenuHandles);
        }

        viewMenuHandles.Empty();
        viewMenuHandles.Add(SAVE_MENU_ID);
    viewMenuHandles.Add(SAVEAS_MENU_ID);
    if (!compileInProcess)
    {  
      menu_bar_manager->enable_on(viewMenuHandles);
    }
    else
    {
      menu_bar_manager->enable_off(viewMenuHandles);
    }
    viewMenuHandles.Empty();
    viewMenuHandles.Add(BUILD_CANCEL_ID);  //enable Cancel  menu button  added in 08.07.2013, by LM, SPR126758
    if (compileInProcess)
    {  
      menu_bar_manager->enable_on(viewMenuHandles);
    }
    else
    {
      menu_bar_manager->enable_off(viewMenuHandles);
    }
  }
  else if (menu_bar_manager)
  { 
    exIdHandles viewMenuHandles;
    viewMenuHandles.Add(BUILD_CANCEL_ID);
    if (!compileInProcess)
    { 
      menu_bar_manager->enable_off(viewMenuHandles);
    }
    else
    { 
      menu_bar_manager->enable_on(viewMenuHandles);
    }
  }
}

/// something else called this to update specific toolbar items based upon the system and document state
void IdeStcView::UpdateToolbars()
{
  IdeStcDocument* docx = (IdeStcDocument*)GetDocument();
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "037 V::UpdateToolbars() \n");
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "IdeStcView::UpdateToolbars()  %s\n",
                wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

    bool            compileInProcess = UnisonCompileInProcess();
    bool            amCurrentView    = GetDocument() == GetDocumentManager()->GetCurrentDocument();
    IdeStcDocument* sdoc             = (IdeStcDocument*)GetDocument();

    ex_toolbar_manager* tool_bar_manager = GetDocumentManager()->GetToolbarManager();
    if (tool_bar_manager && amCurrentView)
    {
        exIdHandles viewMenuHandles;
        viewMenuHandles.Add(BUILD_BUILD_ID); // make all dirty

        if (UnisonCanExecGhost() // must be READY
            && !compileInProcess
            && !WaitForDebugger())
        {
            tool_bar_manager->enable_on(viewMenuHandles);
        }
        else
        {
            tool_bar_manager->enable_off(viewMenuHandles);
        }

        viewMenuHandles.Empty();
        viewMenuHandles.Add(SAVE_MENU_ID);
    viewMenuHandles.Add(SAVEAS_MENU_ID);
    if (!compileInProcess)
    {  
      tool_bar_manager->enable_on(viewMenuHandles);
    }
    else
    {
      tool_bar_manager->enable_off(viewMenuHandles);
    }
    viewMenuHandles.Empty();
    viewMenuHandles.Add(BUILD_CANCEL_ID);  //enable Cancel Toolbar button  added in 08.07.2013, by LM, SPR126758
    if (compileInProcess)
    {
      tool_bar_manager->enable_on(viewMenuHandles);
    }
    else
    {
      tool_bar_manager->enable_off(viewMenuHandles);
    }
  }
    else if (tool_bar_manager)
  {
    exIdHandles viewMenuHandles;
    viewMenuHandles.Add(BUILD_CANCEL_ID);
    if (!compileInProcess) 
    {
      tool_bar_manager->enable_off(viewMenuHandles);
    }
    else 
    {
      tool_bar_manager->enable_on(viewMenuHandles);
    }
  }
}

/** Called when the view should be updated. sender is a pointer to 
    the view that sent the update request, or NULL if no single view 
    requested the update (for instance, when the document is opened).
*/
void IdeStcView::OnUpdate(ewView*, wxObject* hint)
{
  IdeStcDocument* docx = (IdeStcDocument*)GetDocument();
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "038 V::OnUpdate() \n");
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "IdeStcView::OnUpdate()  %s\n",
                wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

  //int dbg = false;
  exVIEW_REASON reason = exVIEW_REASON_NO;
    IdeFrame*       frame  = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
  IdeStcDocument* sdoc = (IdeStcDocument*)GetDocument(); // get our document
  /*if (sdoc) 
    {
      // are we debugging? if we are not, then the states of potential breakpoints are pending
      dbg = sdoc->isDebugging(); 
    }*/
  if (hint) 
    {
      std::intptr_t ireason = reinterpret_cast<std::intptr_t>(hint);
      reason = (exVIEW_REASON)ireason;
    }
  
    if (reason == exVIEW_REASON_BRK_ANY)
    { 
        ewDocManager* docmgr = GetDocumentManager(); // get docmanager
      if (docmgr && sdoc)
	{
            IdeDebugDocument* debugdoc = (IdeDebugDocument*)docmgr->FindDocument("DebugService", ewDOCVIEW_SERVICE);
	  if (debugdoc) // get debug doc 
	    {
                debuggerBreakpoints* brkii = debugdoc->GetBrkii();          //1-5
	      int nn, nb = brkii->NumRows(EVDB_VISIBLE); // ask session breakpoint mgr for # of brkpts
	      int line = 0;
	      bool state = false;
              std::set<int> bplines;
                StcWindow*           stc = (StcWindow*)GetWindow();

              bool clearAll = (nb == 0 || sdoc->getNumBreakpointMarkers() == 0);
              sdoc->clear_markers(clearAll);
 	      
                for (nn = 0; nn < nb; nn++) // walk the breakpoint db rows
		{
                    wxString fname = wxFileNameFromPath(sdoc->GetFilename());

                    if (brkii->getVisibleAttributes(nn, fname, &line, &state)) // we have a fish.
		    {  
                      bplines.insert(line);
                      int curline = line;
                        const BreakpointMarker* marker  = sdoc->getBreakpointMarker(line);
                        if (marker)
                        {
                          if (marker->enabled == state) // no change
                              continue;

                          // get the current line number in case lines are added/deleted without compiling
                          if (stc)
                              curline = stc->MarkerLineFromHandle(marker->markerHandle) + 1;
                      }

                        if (state)
                            sdoc->breakpoint_marker(curline, brk_set_enable, line);
                        else
                            sdoc->breakpoint_marker(curline, brk_set_disable, line);
 		    }
		}

              if (!clearAll)
                  sdoc->updateBreakpointMarkers(bplines, stc);
	      
                // SPR162412 - use canonical path (ie. resolve symlinks)

                namespace fs = boost::filesystem;
                fs::path dbgPath = fs::weakly_canonical(debugdoc->GetCDFile().c_str());
                fs::path docPath = fs::weakly_canonical(sdoc->GetFilename().c_str());
                if (dbgPath == docPath) // the CLP is in this file
                {
	      // 125451 fix current line pointer (CLP), since we cleared it with clear_markers(), genuis
                    sdoc->current_position_marker(debugdoc->GetCDLine()); // and on this line
		}
	    }
            else
	      sdoc->clear_markers();
	}
    }
    else if (reason == exVIEW_REASON_CONFIG_ANY && GetWindow())
    {
        StcWindow* stc = (StcWindow*)GetWindow();
	stc->SetupCMode();
 	stc->ApplyConfig();
  }

  UpdateMenus();
  UpdateToolbars();
}
  

/** Implements closing behaviour. The default implementation calls 
    ewDocument::Close to close the associated document. Does not delete 
    the view. The application may wish to do some cleaning up operations 
    in this function, if a call to ewDocument::Close succeeded. For 
    example, if your views all share the same window, you need to 
    disassociate the window from the view and perhaps clear the window. 
    If deleteWindow is true, delete the frame associated with the view. 
*/
bool IdeStcView::OnClose(bool deleteWindow)
{
  IdeStcDocument* docx = (IdeStcDocument*)GetDocument();
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "039 V::OnClose() \n");
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "IdeStcView::OnClose ()  %s\n",
                wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

  // fFormat ( stderr, "IdeStcView::OnClose(%d) doc = %X\n", (int)deleteWindow, GetDocument() );
//  if (!GetDocument()->Close())
//    return false;

  Activate(false);
 
  if (deleteWindow)
  { 
    // Cut GP bridge. 03/20/2013, spr 140422
        IdeFrame* frame = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
        if (frame)
        frame->SwitchStcTab(NULL, "");

    // tell the aui to remove the page this view occupies
    wxAuiNotebook* ctrl = (wxAuiNotebook*)m_stc->GetParent();
    //  fFormat ( stderr, "IdeStcView::OnClose(%d) ctrl  = %X\n", (int)deleteWindow, ctrl );
        if (ctrl && GetWindow() != NULL)
      {
	int page = ctrl->GetPageIndex(m_stc);
	//fFormat ( stderr, "IdeStcView::OnClose(%d) page = %d\n", (int)deleteWindow, page );
            if (page >= 0)
	  {
	    ctrl->DeletePage(page);
	    SetWindow(NULL);
	    return true;
	  }
	//  delete m_frame;
	// m_frame = NULL;
      }
  }
  return true;
}
 
///< for aui gui changes 
void IdeStcView::ChangeAuiTitle(const wxString& str)
{
  IdeStcDocument* docx = (IdeStcDocument*)GetDocument();
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "040 V::ChangeAuiTitle() \n");
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "IdeStcView::ChangeAuiTitle ()  %s\n",
                wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

    // lookup just wtf this things is...
    wxAuiNotebook* ctrl = (wxAuiNotebook*)m_stc->GetParent();
    if (ctrl && GetWindow() != NULL)
    {
        int page = ctrl->GetPageIndex(m_stc);
        if (page >= 0)
        {
            ctrl->SetPageText(page, str);
        }
    }
}

void IdeStcView::ChangeAuiBitmap(ewViewIcons whichicon) ///< for aui gui changes
{
    IdeStcDocument* docx = (IdeStcDocument*)GetDocument();
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "041 V::ChangeAuiBitmap() \n");
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "IdeStcView::ChangeAuiBitmap ()  %s\n",
                wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

    if (current_icon == whichicon)
        return; // only call on changes

    // lookup just wtf this things is...
    wxAuiNotebook* ctrl = (wxAuiNotebook*)m_stc->GetParent();
    if (ctrl && GetWindow() != NULL)
    {
        int page = ctrl->GetPageIndex(m_stc);
        if (page >= 0)
        {
            wxBitmap m_bitmap = wxNullBitmap;
            switch (whichicon)
	    {
	    case EwIconRegular: m_bitmap = wxBitmap(tab_regular_xpm); break;
            case EwIconModified: m_bitmap = wxBitmap(tab_modified_xpm); break;
            case EwIconReadOnly: m_bitmap = wxBitmap(tab_readonly_xpm); break;
            case EwIconCaution: m_bitmap = wxBitmap(tab_caution_xpm); break;
            case EwIconBlack: m_bitmap = wxBitmap(tab_black_xpm); break;
            case EwIconGreen: m_bitmap = wxBitmap(tab_green_xpm); break;
            case EwIconBlue: m_bitmap = wxBitmap(tab_blue_xpm); break;
            case EwIconMagenta: m_bitmap = wxBitmap(tab_magenta_xpm); break;
            default: break;
            }
            if (!m_bitmap.IsOk())
                m_bitmap = wxArtProvider::GetBitmap(wxART_MISSING_IMAGE);
	  
	  //  wxBitmap wuz = ctrl->GetPageBitmap( page);
	  //    if (wuz.IsOk() ) // need to clear it ??? that woould be stoopid.
	  //       ctrl->SetPageBitmap  ( page,  wxNullBitmap  );
	  
	  current_icon = whichicon;  
            ctrl->SetPageBitmap(page, m_bitmap);
	}
    }
}

/** Called when the filename has changed. The default implementation 
    constructs a suitable title and sets the title of the view frame
    (if any).
*/
void IdeStcView::OnChangeFilename()
{
  IdeStcDocument* docx = (IdeStcDocument*)GetDocument();
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "042 V::OnChangeFilename() \n");
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "IdeStcView::OnChangeFilename()  %s\n",
                wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

  // GetFrame can return wxWindow rather than wxTopLevelWindow due to
  // generic MDI implementation so use SetLabel rather than SetTitle.
  // It should cause SetTitle() for top level windows.
  if (GetWindow() && GetDocument())
    {
      wxString title;
      GetDocument()->GetPrintableName(title);
      
      ///  GetFrame()->SetTitle(title);
      GetWindow()->SetName(title);
      /// this should get back to the editorfarm page somehow, and now does
        ChangeAuiTitle(title);
    }
}

// service to find function line number 125883
// revised in 139934 to deal with namespaces and class methods
int IdeStcView::GetFunctionDefinitionLine(const wxString& funcname)
{
  int cline = 0; // init to 0, in case something fails along the way.
    const char* cscope_prg = tr_find_file(getenv("PATH")?:"", "cscope"); // find cscope in release
  if (cscope_prg)
    { // if there is and it contains a function name, see if we can 
      // figure out what line its a fire off a sync'd cscope query
      wxArrayString output;
      // make these tempfiles???
        wxString   searchfiles  = wxString::Format("/tmp/cscope_temp_%d.out", getuid());
        wxString   databasefile = wxString::Format("/tmp/cscope_temp_%d.files", getuid());
      wxTextFile dbfile;
        bool       fok = dbfile.Create(searchfiles); // make a file to put the
        if (fok)                                     // search file in.
	{
	  dbfile.Clear(); // clear the lines
            dbfile.AddLine(GetDocument()->GetFilename().c_str()); //add pathname
	  dbfile.Write(); // AND write it out
	  dbfile.Close(); // and close it
	} 

      wxString myfunc = funcname.AfterLast(':');  // 139934 strip off class or namespace, 
      // cscope will not process these, which adds risk of not finding the right function. 

      // build command to execute
        wxString cmd = wxString::Format("%s -L -k -f %s -i %s -1 %s",
					cscope_prg, 
					databasefile.c_str(),
					searchfiles.c_str(),
                                        myfunc.c_str());
      
      int got = -1;  // studipo wxExecute is FLAKI in wxGTK, use this instead (from forum)
                     // http://wxforum.shadonet.com/viewtopic.php?t=20145
        FILE* fp = NULL;
      char line[1024];
      memset(line, 0, sizeof(line));
        fp = popen(cmd.c_str(), "r");
        if (fp)
	{
            while (fgets(line, sizeof(line), fp))
	    {
	      output.Add(wxString(line, wxConvUTF8));
	      memset(line, 0, sizeof(line));
	    }
	  pclose(fp);
	  got = 0;
	}
      
        if (got == 0 && output.GetCount() > 0) // the 1st search passed, process.
	{
	  // parse the (1st) line for the line number, the cscope out may 
	  // have more lines if the function has multiple signatures.
            int               count = 0;
	  wxArrayString tokens; 
            wxStringTokenizer tkz(output[0], wxT(" \n"));
            while (tkz.HasMoreTokens())
	    {
	      tokens.Add(tkz.GetNextToken());
	      count++;
	    }
	  
	  // the sequence for the output of cscope is (should be) 
	  // token 0 = pathname
	  // token 1 = search term
	  // token 2 = line number
	  // token 3-n = the function prototype contents
            cline = atoi(tokens[2].c_str()); // simp conversion
	}
        else if (output.GetCount() == 0) // it failed in its search for the symbol(-1) we'll try
	{                                // for the definition(-0) here we may have multiples...
            cmd = wxString::Format("%s -L -k -f %s -i %s -0 %s",
					cscope_prg, 
					databasefile.c_str(),
					searchfiles.c_str(),
                                   myfunc.c_str());
	   got = -1;
	   fp = NULL;
	   memset(line, 0, sizeof(line));
            fp = popen(cmd.c_str(), "r");
            if (fp)
	     {
                while (fgets(line, sizeof(line), fp))
		 {
		   output.Add(wxString(line, wxConvUTF8));
		   memset(line, 0, sizeof(line));
		 }
	       pclose(fp);
	       got = 0;
	     }
 
            if (got == 0 && output.GetCount() > 0) // this pass worked, but may have to fish some...
	     {
                int nn = 0, nlines = output.GetCount(); // we have something
                for (nn = 0; nn < nlines; nn++)
	       {
                    int               count = 0;
                    wxArrayString     tokens;
                    wxStringTokenizer tkz(output[0], wxT(" \n"));
                    while (tkz.HasMoreTokens())
		   {
		     tokens.Add(tkz.GetNextToken());
		     count++;
		   }
		 
		 // the sequence for the output of cscope is (should be) 
		 // token 0 = pathname
		 // token 1 = scope ( like <global> what we are looking for )
		 // token 2 = line number
		 // token 3-n = the function prototype contents
                    if (tokens[1].Cmp("<global>") == 0)  // simp check
                        cline = atoi(tokens[2].c_str()); // simp conversion
	       }
	     }
	}
      
        if (got == 0) // remove our temp files ...
	{ 
	  wxRemoveFile(searchfiles);
	  wxRemoveFile(databasefile);
	}
    }
  return cline;
}


// process user flags as line num.
// And now checks for an ewContext object in the (stc) document
// and will use immediate mode cscope to determine what line number
// to automagically scroll to (125883)
bool IdeStcView::OnUserFlags(signed int userflags)
{
  IdeStcDocument* docx = (IdeStcDocument*)GetDocument();
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "044 V::OnUserFlags() \n");
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "IdeStcView::OnUserFlags () %s\n",
                wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

  // wxLogMessage( wxT("OnUserFlags( %d )"), userflags );
    if (userflags > 0) // some thing above knows what line to goto...
    GotoLine(userflags); 
  else // check for a context object in the doc to seek more information
    {
        ewContext* c1 = GetDocument()->GetContext();
        if (c1 && c1->GetContextType() == ewContext::EW_STRING_CONTEXT_TYPE)
	{
            int myline = GetFunctionDefinitionLine(c1->GetString());
            if (myline > 0) // we got something valid, do the action
	    {
	      // wxLogMessage( wxT("OnUserFlags() ewContext function %s is defined on line %d"), c1->GetString(), myline );
                GotoLineCentered(myline);
	    }
	}
    }
  return 0; 
}

/// this method should scroll to the right line, Same for the find/replace actions.
void IdeStcView::GotoLine(int linenumber)
{
  IdeStcDocument* docx = (IdeStcDocument*)GetDocument();
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "045 V::GotoLine(%d) \n", linenumber);
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "IdeStcView::GotoLine (%d)  %s\n",
                linenumber, wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

  // most of the visual representation starts at line 1 (complier, line numbering, debugger).
  // however, the data is stored internally starting at line 0. So, here convert the desired
  // linenumber into the correct coordinate for the stc. MEM 07/28/2008
  linenumber--;
 
    if (m_stc && linenumber > -1)
    {
        m_stc->EnsureVisible(linenumber); // 134657
      m_stc->GotoLine(linenumber);
    }
}

/// this method should scroll to the right line, also scroll the line to 
// the middle of the screen. 3-16-2009 VG
void IdeStcView::GotoLineCentered(int linenumber)
{
  IdeStcDocument* docx = (IdeStcDocument*)GetDocument();
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "046 V::GotoLineCentered(%d) \n", linenumber);
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "IdeStcView::GotoLineCentered()  %s\n",
                wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());
  // most of the visual representation starts at line 1 (complier, line numbering, debugger).
  // however, the data is stored internally starting at line 0. So, here convert the desired
  // linenumber into the correct coordinate for the stc. MEM 07/28/2008 ( 125069 too.)
  linenumber--;

    if (m_stc && linenumber > -1)
    {
        m_stc->EnsureVisible(linenumber); //125664 open folds if necessary
      
      int los = m_stc->LinesOnScreen(); // how many lines...
      
        if (los == 0)
            los = 1;

        if (linenumber < los / 2) // do boundry condition checking
            los = 0;
        else if (linenumber + (los / 2) > m_stc->GetLineCount())
	los = 0;
      else 
	los /= 2;
      
        m_stc->GotoLine(linenumber + los); // do the math
        if (los > 0)
	m_stc->GotoLine(linenumber); // fix the caret too
    }
}
// 142511
void IdeStcView::StartQueuedPlotTimer(QueuedPlotCache* plotCache)
{ 
    if (m_queuedPlotCache)
  {
    delete m_queuedPlotCache;
  }
  m_queuedPlotCache = plotCache;
    if (m_queuedPlotCache)
  {
    m_queuedPlotTimer.Start(GetQueuedPlotDelay(), false); // this is NOT a one shot so remember to shut it off
  }
}
/*
 * Timer to actually plot a queued plot 142511
 */
void IdeStcView::OnTimerQueuedPlot(wxTimerEvent& event) // 142511
{
    QueuedPlotCache* queuedPlot = GetQueuedPlot();
    if (queuedPlot)
  {
    if (queuedPlot->PlotCached())
    {
      m_queuedPlotTimer.Stop();
      DeleteQueuedPlotCache();
    }
    }
}

// edit event handlers
void IdeStcView::OnCommand(wxCommandEvent& event)
{
  {
  IdeStcDocument* docx = (IdeStcDocument*)GetDocument();
        if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
            fprintf(stderr, "047 V::OnCommand(%d) \n", event.GetId());
        if (docx && docx->internal_debug() & DEBUGSTC_FUNC2)
            fprintf(stderr, "IdeStcView::OnCommand()  %s\n",
                    wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());
    }

    IdeApplication* app         = (IdeApplication*)wxTheApp;
    StcWindow*      l_stc       = GetEditor();
    wxWindow*       eventobject = (wxWindow*)event.GetEventObject();
 
  // wxLogMessage( wxT("IdeStcView::OnCommand(%d) stc=%x, eventobject= %x"), event.GetId(), l_stc, eventobject );
  
  if (l_stc)
    {
        IdeFrame* frame = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
        // m_lspGui->HideAll();
        if (event.GetId() == REDO_MENU_ID)
        {
            if (!l_stc->CanRedo())
                return;
	  l_stc->Redo();
        }
        else if (event.GetId() == UNDO_MENU_ID)
        {
            if (!l_stc->CanUndo())
                return;
	  l_stc->Undo();
        }
        else if (event.GetId() == CUT_MENU_ID)
        {
            IdeStcDocument* docx = (IdeStcDocument*)GetDocument();
            if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
                fprintf(stderr, "047a V::OC  %d CUT_MENU_ID  %d,%d \n", event.GetId(),
                        l_stc->GetSelectionEnd(), l_stc->GetSelectionStart());
	  if (l_stc->GetReadOnly() 
                || (l_stc->GetSelectionEnd() - l_stc->GetSelectionStart() <= 0))
                return;
            l_stc->Cut();
        }
        else if (event.GetId() == COPY_MENU_ID)
        { // l_stc->GetSelectedText() == wxEmptyString ??
            IdeStcDocument* docx = (IdeStcDocument*)GetDocument();
            if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
                fprintf(stderr, "047b V::OC  %d COPY_MENU_ID  %d,%d \n", event.GetId(),
                        l_stc->GetSelectionEnd(), l_stc->GetSelectionStart());
            if (l_stc->GetSelectionEnd() - l_stc->GetSelectionStart() <= 0)
                return;
            l_stc->Copy();
        }
        else if (event.GetId() == COPY_PRIMARY_MENU_ID)
        { // l_stc->GetSelectedText() == wxEmptyString ??
            IdeStcDocument* docx = (IdeStcDocument*)GetDocument();
            if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
                fprintf(stderr, "047c V::OC  %d COPY_PRIMARY_MENU_ID   %d,%d \n", event.GetId(),
                        l_stc->GetSelectionEnd(), l_stc->GetSelectionStart());

            if (l_stc->GetSelectionEnd() - l_stc->GetSelectionStart() <= 0)
                return;
            l_stc->Copy();
        }
        else if (event.GetId() == PASTE_MENU_ID)
        {
            IdeStcDocument* docx = (IdeStcDocument*)GetDocument();
            if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
                fprintf(stderr, "047d V::OC  %d PASTE_MENU_ID   %d %d,%d \n", event.GetId(), l_stc->CanPaste(),
                        l_stc->GetSelectionEnd(), l_stc->GetSelectionStart());
            if (!l_stc->CanPaste())
                return;
            l_stc->Paste();
            l_stc->AdjustHScrollbar(l_stc->GetCurrentLine()); // handle pastes too, 144223
        }
        else if (event.GetId() == SELECTALL_MENU_ID)
        {
            l_stc->SetSelection(0, l_stc->GetTextLength());
        }
        else if (event.GetId() == HOME_MENU_ID) // 1st line
	{
	  l_stc->GotoLine(1);
	}
        else if (event.GetId() == GOTO_MENU_ID) // goto
	{
            signed int num = wxGetNumberFromUser("Goto Line in current editor",
					  "Line",
					  "Goto Line",
					  0, 
					  0,  // min line number
					  1000000,  // max line number
					  NULL, 
					  wxDefaultPosition);
	  if (num > -1) // -1 means cancel was pressed.
	    GotoLine(num);
	}
        else if (event.GetId() == ZOOMIN_ID)
	{
	  l_stc->ZoomIn(); // SetZoom( 1 );
	}
        else if (event.GetId() == ZOOMOUT_ID)
	{
	  l_stc->ZoomOut(); //SetZoom( -1 );
	}
      //Note:  need to iterate through all open editors and apply this margin setting
        else if (event.GetId() == LINENUMBERS_MENU_ID)
	{
            IdeFrame* frame = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
            if (event.IsChecked())
	    {
          // 135062 Determine linenumber margin width from a line count
                if (frame)
                {
            // Add one char to linecount width to be safe
            int num_lines = l_stc->GetLineCount();
                    int width     = l_stc->TextWidth(wxSTC_STYLE_LINENUMBER, wxString::Format("_%d", num_lines));
                    l_stc->SetMarginWidth(M_LINENUM, width);
            }
	    }
	  else 
	    {
                l_stc->SetMarginWidth(0, 0);
	    }	
	}
        else if (event.GetId() == COPY_LINE_MENU_ID) //  copy the line the caret is in
	{
	  /* l_stc->SetSelection (-1, 0);  // clear the selection, if any	   */
            int linenum = l_stc->LineFromPosition(l_stc->GetCurrentPos()); // get line we are in
            int lsrt    = l_stc->PositionFromLine(linenum);                // get starting pos
            int lstp    = lsrt + l_stc->LineLength(linenum);               // get ending pos
	  l_stc->CopyRange(lsrt, lstp);  //  copy it
	  // l_stc->Copy(); // copy line
	}
        else if (event.GetId() == CUT_LINE_MENU_ID) //  delete (actually cut) the line the caret is in
	{
	  // l_stc->SetSelection (-1, 0);  // clear the selection, if any	  
            int linenum = l_stc->LineFromPosition(l_stc->GetCurrentPos()); // get line we are in
            int lsrt    = l_stc->PositionFromLine(linenum);                // get starting pos
            int lstp    = lsrt + l_stc->LineLength(linenum);               // get ending pos
            l_stc->SetSelection(lsrt, lstp);                               // select it
	  l_stc->Cut(); // cut line
            l_stc->SetSelection(lsrt, lsrt);                               // reset the location
	}
      //  duplicate the line the caret is in
        else if (event.GetId() == DUPLICATE_LINE_MENU_ID)
      {
        l_stc->LineDuplicate();  //  duplicate it  135807
      }
      //  search forward for the selection 135807
        else if (event.GetId() == FINDSELECTIONNEXT_MENU_ID)
       {
         l_stc->FindSelection(srch_forward, 0, true);
       }
      //  search backward for the selection 135807
        else if (event.GetId() == FINDSELECTIONPREV_MENU_ID)
       {
         l_stc->FindSelection(srch_reverse, 0, true);
       }
        else if (event.GetId() == FUNC_BEGIN_MENU_ID) //  find the start of the routine/function/method
	{
	  // map the entire file for top level braces ... this method FAR exceeds any
	  // algorithm that does syntax parsing and other such high-brain activities.
	  int iposition =  l_stc->GetCurrentPos(); // where I am now 
	  int got_char = 0;
	  int obx =  0; //open brace
	  int cbx = -1; // close brace 
	  int last = l_stc->GetLength();
	  // wxLogMessage( wxT("FuncBegin starts at pos %d,  file range 0..%d"), 
	  //     iposition, last);
            while (obx < last)
	    {
                got_char = l_stc->GetCharAt(obx); // look for open braces
                if (got_char == '{')              // found fwdbrace
		{
                    cbx = l_stc->BraceMatch(obx);
                    // wxLogMessage( wxT("FuncBegin   BraceMatch( '%c' %d) = `%c` %d lines %d , %d "),
                    //   got_char, obx,
                    //   cbx>0?l_stc->GetCharAt (cbx):'-', cbx,
                    //   l_stc->LineFromPosition(obx), l_stc->LineFromPosition(cbx));
                    if (cbx != wxSTC_INVALID_POSITION)
                    {
                        //  wxLogMessage( wxT("FuncBegin  BraceMatched ( pos %d, line %d )  at pos %d col %d, line %d  (%d)"),
                        //     obx, l_stc->LineFromPosition(obx),
                        //     cbx, l_stc->GetColumn(cbx), l_stc->LineFromPosition(cbx),
                        //     l_stc->LineFromPosition(cbx) - l_stc->LineFromPosition(obx) );
                        if (iposition > obx && iposition < cbx) // we did all we could do ...
                        {
                            //  wxLogMessage( wxT("FuncBegin  ** routine found at %d > %d > %d ** "),
                            //     obx, iposition, cbx );
                            l_stc->SetSelection(obx - 1, obx - 1); // set the location
                            return;
                        }
                        obx = cbx; // skip internal blocks ...
                    }
                }
                obx++; // keep going
            }
            wxLogMessage(wxT("Beginning of Routine failed, probably the BraceMatch failure..."));
        }
        else if (event.GetId() == BUILD_BUILD_ID || event.GetId() == BUILD_FORCE_ID)
        {
            if (UnisonCanExecGhost()) // must be READY
            {
                IdeFrame* frame = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);

                ewDocManager* docManager = GetDocumentManager();

                bool bCanceled = false;

                if (!frame->GetExtModifDecetLock())
                {
    bool detectedExtMod = false; // 2012-04-18 MEM 142201
    frame->SetExtModifDecetLock(true);
		bCanceled = docManager->DetectExternalyModifiedDocs(detectedExtMod);
		frame->SetExtModifDecetLock(false);
	}

	if (!bCanceled)
	{
                    IdeCompileDocument* compileme = (IdeCompileDocument*)docManager->FindDocument("Compile", ewDOCVIEW_SERVICE);
	
                    if (compileme == NULL) // create and initialize the service
	  {
                        compileme = (IdeCompileDocument*)docManager->CreateService("Compile", wxDOC_SILENT, 0);
                        compileme->SetFrame(frame);
                    }

                    // doing all
                    if (compileme)
	  {
        // special edge case where tooltips are displaying over save dialog pop up on build of App Library.
        // force suppression and undo forced suppression when done
        l_stc->SuppressToolTips();
        l_stc->HideToolTip();

	    ewBaseSymbolArray baseArray;
	    compileme->Build(baseArray, event.GetId() == BUILD_FORCE_ID);
    
        // undo forced suppression
        l_stc->EnableToolTips();
	  }
	}
      }
  }
        else if (event.GetId() == BUILD_RELOAD_ID)
        {
            if (UnisonCanExecGhost()) // must be READY
            {
                IdeFrame* frame = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);

                ewDocManager* docManager = GetDocumentManager();

                IdeCompileDocument* compileme = (IdeCompileDocument*)docManager->FindDocument("Compile", ewDOCVIEW_SERVICE);

                if (compileme == NULL) // create and initialize the service
                {
                    compileme = (IdeCompileDocument*)docManager->CreateService("Compile", wxDOC_SILENT, 0);
                    compileme->SetFrame(frame);
                }

                // doing all
                if (compileme)
      {
        ewBaseSymbolArray baseArray;
        compileme->Reload(baseArray);
      }
    }
  }
        else if (event.GetId() == FUNC_END_MENU_ID) //  find the end of the routine/function/method
    {
	  // map the entire file for top level braces ...
	  int iposition =  l_stc->LineFromPosition(l_stc->GetCurrentPos()); // where I am now 
	  int got_char = 0;
	  int obx =  0; //open brace
	  int cbx = -1; // close brace 
	  int last = l_stc->GetLength();
	  // wxLogMessage( wxT("FuncEnd starts at line %d,  file range 0..%d"), 
	  //    iposition, last);
            while (obx < last)
	    {
                got_char = l_stc->GetCharAt(obx); // look for open braces
                if (got_char == '{')              // found fwdbrace
		{
                    cbx = l_stc->BraceMatch(obx);
                    if (cbx != wxSTC_INVALID_POSITION)
                    {
                        if (iposition > l_stc->LineFromPosition(obx) && iposition <= l_stc->LineFromPosition(cbx)) // we did all we could do ...
                        {
                            // wxLogMessage( wxT("FuncEnd  ** routine found at %d > %d > %d ** "),
                            // l_stc->LineFromPosition(obx), iposition,  l_stc->LineFromPosition(cbx) );
                            l_stc->SetSelection(cbx, cbx); // set the location
                            return;
                        }
                        obx = cbx; // skip internal blocks ...
                    }
                }
                obx++; // keep going
            }
            wxLogMessage(wxT("End of Routine failed, probably the BraceMatch failure..."));
        }
        else if (event.GetId() == COMMENTS_MENU_ID)
	{
	} // copied to StcWindow::OnSubmenu()
        else if (event.GetId() == IDE_STC_BRK_DIS_ALL)
    {
            IdeStcDocument* docx = (IdeStcDocument*)GetDocument();
      if (docx)
        docx->toggle_break_line(-1, false);
    }
        else if (event.GetId() == IDE_STC_BRK_ENA_ALL)
    {
            IdeStcDocument* docx = (IdeStcDocument*)GetDocument();
      if (docx)
        docx->toggle_break_line(-1, true);
    }
        else if (event.GetId() == IDE_STC_BRK_DEL_ALL)
    {
            IdeStcDocument* docx = (IdeStcDocument*)GetDocument();
      if (docx)
        docx->set_break_line(-1, false);
    }
        else if (event.GetId() == IDE_STC_BRK_ADD) // add a breakpoint on the current line
	{
	  int /*got = -1000,*/ linenum = l_stc->getContextLine(); // get line the popup was in...
            IdeStcDocument*      docx    = (IdeStcDocument*)GetDocument();
	  linenum++; //125069 fix line off by one issue 
	  if (docx)
                /*got =*/docx->set_break_line(linenum);
	}
        else if (event.GetId() == IDE_STC_BRK_ENA) // enable the breakpoint on this line
	{
	  int linenum = l_stc->getContextLine(); // get line the popup was in...
            IdeStcDocument* docx    = (IdeStcDocument*)GetDocument();
	  linenum++; //125069 fix line off by one issue 
	  if (docx)
                docx->toggle_break_line(linenum, true);
	}
        else if (event.GetId() == IDE_STC_BRK_DIS) // disable the breakpoint on this line
	{
	  int linenum = l_stc->getContextLine(); // get line the popup was in...
            IdeStcDocument* docx    = (IdeStcDocument*)GetDocument();
	  linenum++; //125069 fix line off by one issue 
	  if (docx)
                docx->toggle_break_line(linenum, false);
	}
        else if (event.GetId() == IDE_STC_BRK_DELETE) // delete the breakpoint on this line
  	{
	  int linenum = l_stc->getContextLine(); // get line the popup was in...
            IdeStcDocument* docx    = (IdeStcDocument*)GetDocument();
	  linenum++; //125069 fix line off by one issue 
	  if (docx)
                docx->set_break_line(linenum, false);
  	}
        else if (event.GetId() == IDE_STC_BRK_ASSIGN) // delete the breakpoint on this line
  	{
	  int posnum = l_stc->getContextPos(); // get position the popup was in...
	  // get the "word" this position is in...
            int start = l_stc->WordStartPosition(posnum, true); // figure out where the start of the word is
            if (start != -1 && start <= posnum)                 // we found it
	    {
                wxString var = l_stc->GetTextRange(start, l_stc->WordEndPosition(posnum, true));
	      
                wxString val = ::wxGetTextFromUser(var,
						  "Set Value",
						  "", // const wxString& default_value = "", 
						  l_stc //wxWindow *parent = NULL,
						  // int x = wxDefaultCoord, 
						  // int y = wxDefaultCoord,
						  // bool centre = true
						  ); 
                if (!val.IsEmpty())
		{
                    IdeStcDocument* docx = (IdeStcDocument*)GetDocument();
		  if (docx)
		    {
                        ewDocManager* docmgr = docx->GetDocumentManager();
		      if (docmgr)
			{
                            IdeDebugDocument* debugdoc = (IdeDebugDocument*)docmgr->FindDocument("DebugService", ewDOCVIEW_SERVICE);
			  if (debugdoc)
			    {
                                debugdoc->SetDebuggerValue(var, val);
			    }
			}
		    }
		}
	    }
  	}
        else if (event.GetId() == IDE_STC_PRINT) //never c  125621
  	{
	  int posnum = l_stc->getContextPos(); // get position the popup was in...
	  // get the "word" this position is in...
            int start = l_stc->WordStartPosition(posnum, true); // figure out where the start of the word is
            if (start != -1 && start <= posnum)                 // we found it
	    {
                wxString        var  = l_stc->GetTextRange(start, l_stc->WordEndPosition(posnum, true));
                IdeStcDocument* docx = (IdeStcDocument*)GetDocument();
                if (docx && docx->isDebugging())
                {
                    docx->debug_tip_request(var, posnum);
                }
            }
        }
        else if (event.GetId() == IDE_STC_PRINT_STAR)
        {
            int posnum = l_stc->getContextPos(); // get position the popup was in...
            // get the "word" this position is in...
            int start = l_stc->WordStartPosition(posnum, true); // figure out where the start of the word is
            if (start != -1 && start <= posnum)                 // we found it
            {
                wxString        var  = l_stc->GetTextRange(start, l_stc->WordEndPosition(posnum, true));
                IdeStcDocument* docx = (IdeStcDocument*)GetDocument();
                if (docx && docx->isDebugging())
                {
                    var.Prepend("*"); // add the star
                    docx->debug_tip_request(var, posnum);
                }
            }
        }
        else if (event.GetId() == IDE_STC_PRINT_SEL)
        {
            int ssrt = l_stc->GetSelectionStart();
            int send = l_stc->GetSelectionEnd();
            if (send - ssrt > 0) // have a selection
            {
                wxString        var  = l_stc->GetTextRange(ssrt, send);
                IdeStcDocument* docx = (IdeStcDocument*)GetDocument();
                if (docx && docx->isDebugging())
                {
                    docx->debug_tip_request(var, ssrt);
                }
            }
        }
        else if (event.GetId() == IDE_STC_PRINT_SELSTAR)
        {
            int ssrt = l_stc->GetSelectionStart();
            int send = l_stc->GetSelectionEnd();
            if (send - ssrt > 0) // have a selection
            {
                wxString        var  = l_stc->GetTextRange(ssrt, send);
                IdeStcDocument* docx = (IdeStcDocument*)GetDocument();
                if (docx && docx->isDebugging())
                {
                    var.Prepend("*"); // add the star
                    docx->debug_tip_request(var, ssrt);
                }
            }
        }
        else if (event.GetId() == IDE_POPUP_STC_MARGIN1) // add a breakpoint on the current line
        {
            int             linenum = l_stc->getContextLine(); // get line the popup was in...
            IdeStcDocument* docx    = (IdeStcDocument*)GetDocument();
            linenum++; //125069 fix line off by one issue
            if (docx)
                docx->set_break_line(linenum);
        }
        else if (event.GetId() == IDE_POPUP_STC_MARGIN2) // delete the breakpoint on this line
        {
            int             linenum = l_stc->getContextLine(); // get line the popup was in...
            IdeStcDocument* docx    = (IdeStcDocument*)GetDocument();
            linenum++; //125069 fix line off by one issue
            if (docx)
                docx->set_break_line(linenum, false);
        }
        else if (event.GetId() == IDE_POPUP_STC_MARGIN7) // delete all breakpoints
        {
            IdeStcDocument* docx = (IdeStcDocument*)GetDocument();
            if (docx)
                docx->set_break_line(-1, false);
        }
        else if (event.GetId() == IDE_POPUP_STC_MARGIN3) // enable the breakpoint on this line
        {
            int             linenum = l_stc->getContextLine(); // get line the popup was in...
            IdeStcDocument* docx    = (IdeStcDocument*)GetDocument();
            linenum++; //125069 fix line off by one issue
            if (docx)
                docx->toggle_break_line(linenum, true);
        }
        else if (event.GetId() == IDE_POPUP_STC_MARGIN4) // enable all breakpoints (in this file?)
        {
            IdeStcDocument* docx = (IdeStcDocument*)GetDocument();
            if (docx)
                docx->toggle_break_line(-1, true);
        }
        else if (event.GetId() == IDE_POPUP_STC_MARGIN5) // disable the breakpoint on this line
        {
            int             linenum = l_stc->getContextLine(); // get line the popup was in...
            IdeStcDocument* docx    = (IdeStcDocument*)GetDocument();
            if (docx)
                docx->toggle_break_line(linenum, false);
        }
        else if (event.GetId() == IDE_POPUP_STC_MARGIN6) // disable all breakpoints
        {
            IdeStcDocument* docx = (IdeStcDocument*)GetDocument();
            if (docx)
                docx->toggle_break_line(-1, false);
        }

        // hack now to restore partial functionality
        else if (event.GetId() == SAVE_MENU_ID)
        {
            IdeStcDocument* docx = (IdeStcDocument*)GetDocument();
	  if (docx)
	    docx->Save(); 
	}
        else if (event.GetId() == SAVEAS_MENU_ID)
	{
            IdeStcDocument* docx = (IdeStcDocument*)GetDocument();
	  if (docx)
	    docx->SaveAs(); 
	}
        else if (event.GetId() == IDE_STC_ADD_PLOT || event.GetId() == IDE_STC_ADD_TEXT) // 133179
	{
	  //wxLogMessage( wxT("IDE_STC_ADD_PLOT | IDE_STC_ADD_TEXT ") ); 
            IdeStcDocument*  docx    = (IdeStcDocument*)GetDocument();
            ewDocManager*    docmgr  = docx->GetDocumentManager();
            IdePlotDocument* plotdoc = (IdePlotDocument*)docmgr->FindDocument(app->PlotWsName(0), ewDOCVIEW_SERVICE);
	  if (plotdoc == NULL)
	    {
                plotdoc = (IdePlotDocument*)docmgr->CreateService(app->PlotWsName(0), wxDOC_SILENT, ewOS_UNKNOWN);
	    }
	  wxString myword;
	  int mypos = -1;
	  int sel_srt = l_stc->GetSelectionStart();
	  int sel_end = l_stc->GetSelectionEnd();
            if (sel_end - sel_srt > 0) // have a selection
	    {
	      mypos = sel_srt;
                myword = l_stc->GetTextRange(sel_srt, sel_end);
	      // wxLogMessage( wxT("IDE_STC_ADD_PLOT myword= `%s` [%d,%d]"), myword.c_str(), sel_srt, sel_end  ); 
	    }
	  else // hunt for the word we are (may be) over
	    {
	      int posnum = l_stc->getContextPos(); // get position the popup was in...
                int w_srt  = l_stc->WordStartPosition(posnum, true); // figure out where the start of the word is
                int w_end  = l_stc->WordEndPosition(posnum, true);
	      mypos = w_srt;
                myword     = l_stc->GetTextRange(w_srt, w_end);
	      // wxLogMessage( wxT("IDE_STC_ADD_PLOT myword= `%s` [%d,%d,%d]"), myword.c_str(), posnum, w_srt, w_end ); 
	    }
            if (!myword.IsEmpty())
	    {
                int iline = l_stc->LineFromPosition(mypos); // where I am now
	      // send a vardata to the active plot
	      if (event.GetId() == IDE_STC_ADD_PLOT)
                    plotdoc->AddUserPlot(myword, docx->GetFilename(), iline, mypos);
                else if (event.GetId() == IDE_STC_ADD_TEXT)
                    plotdoc->AddUserText(myword, docx->GetFilename(), iline, mypos);
	    }
	} 
      else if (event.GetId() == EXPAND_ALL_ID) 
        l_stc->FoldCode(true, false);
      else if (event.GetId() == COLLAPSE_ALL_ID) 
        l_stc->FoldCode(true, true);
     // hack now to restore partial functionality
      else
	{ 
          IdeStcDocument* docx = (IdeStcDocument*)GetDocument();
            if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
                fprintf(stderr, "047e V::OC  %d unhandled \n", event.GetId());
            wxLogMessage(wxT("IdeStcView::OnCommand unhandled %d"), event.GetId());
// 	  if ( event.GetId() > EX_FILE_BAR && event.GetId() < EX_BUILD_BAR )
	  event.Skip();  // will the skip magic here make the doc manager handle this command?
	  //?? the answer is ... yes?
	}
  }
}

int SEL_START = 0; //AA.
int SEL_END   = 0; //AA.

void IdeStcView::StyleSelection(int start, int end)
{
    m_stc->StartStyling(start, STC_SELECTINSEL_MASK); //STC_STYLE_SELECTINSEL);
  //m_stc->StartStyling(start, 31);
    m_stc->SetStyling(end - start, STC_SELECTINSEL_MASK); //STC_STYLE_SELECTINSEL);
  m_bSelectedLines = true;
}

void IdeStcView::ClearStyledSelection(int start, int end)
{
  if (start <= end)
  {
        m_stc->StartStyling(start, STC_SELECTINSEL_MASK);      //STC_STYLE_SELECTINSEL);
        m_stc->SetStyling(end - start, ~STC_SELECTINSEL_MASK); //~STC_STYLE_SELECTINSEL);
  }

  m_bSelectedLines = false;
  SEL_START = 0;
  SEL_END = 0;
}

int IdeStcView::ToScintillaFlags(int flags)
{
    int sci_flags = 0;
    if (HAS_BIT(flags, TT_FR_MATCHCASE))
        sci_flags |= wxSTC_FIND_MATCHCASE;
    if (HAS_BIT(flags, TT_FR_WHOLEWORD))
        sci_flags |= wxSTC_FIND_WHOLEWORD;
    if (HAS_BIT(flags, TT_FR_REGEXP))
        sci_flags |= wxSTC_FIND_REGEXP;
    
    return sci_flags;
}

    // Find the string using the flags
    //   start_pos is the starting position, -1 uses GetCursorPos()
    //   end_pos is the ending position, -1 uses GetTextLength or
    //     if flags doesn't have STE_FR_DOWN then 0.
    //   if flags = -1 uses GetFindFlags()
    //   found_start_pos/end_pos if !NULL are set to the start/end pos of string
    //     note found_end_pos - found_start_pos might not be string.length for regexp
    //   returns starting position of the found string


int IdeStcView::FindString(const wxString& findString,
                           int start_pos, int end_pos,
                           int flags,
                           int* found_start_pos, int* found_end_pos)
{
    if (findString.IsEmpty())
        return wxNOT_FOUND;
    
    int sci_flags = ToScintillaFlags(flags);
    m_stc->SetSearchFlags(sci_flags);

    int textLength = m_stc->GetTextLength();

    if (HAS_BIT(flags, wxFR_DOWN))
    {
        start_pos = (start_pos == -1) ? m_stc->GetCurrentPos() : wxMax(0, wxMin(start_pos, textLength));
        end_pos   = (end_pos   == -1) ? textLength      : wxMax(0, wxMin(end_pos,   textLength));
        int s_pos = wxMin(start_pos, end_pos);
        int e_pos = wxMax(start_pos, end_pos);
        start_pos = s_pos;
        end_pos   = e_pos;
    }
    else
    {
        start_pos = (start_pos == -1) ? m_stc->GetCurrentPos() : wxMax(0, wxMin(start_pos, textLength));
        end_pos   = (end_pos   == -1) ? 0               : wxMax(0, wxMin(end_pos,   textLength));
        int s_pos = wxMax(start_pos, end_pos);
        int e_pos = wxMin(start_pos, end_pos);
        start_pos = s_pos;
        end_pos   = e_pos;
    }

    // set the target to search within
    int target_start = m_stc->GetTargetStart();
    int target_end   = m_stc->GetTargetEnd();
    m_stc->SetTargetStart(start_pos);
    m_stc->SetTargetEnd(end_pos);

    // search for the string in target, target is changed to surround string
    int pos = m_stc->SearchInTarget(findString);
    int search_target_start = m_stc->GetTargetStart();
    int search_target_end   = m_stc->GetTargetEnd();
    if (found_start_pos)
        *found_start_pos = search_target_start;
    if (found_end_pos)
        *found_end_pos = search_target_end;

    // replace target to what it used to be
    m_stc->SetTargetStart(target_start);
    m_stc->SetTargetEnd(target_end);

  if (pos >= 0)
  {
     m_stc->SetSelection(search_target_start, search_target_end);
  }
  else if (HAS_BIT(flags, TT_FR_WRAP))
  {
    flags &= (~TT_FR_WRAP); // don't allow another recursion

    if (HAS_BIT(flags, wxFR_DOWN))
    {
      if (HAS_BIT(flags, TT_FR_SELECTEDLINES))
      {
        pos = FindString(findString, SEL_START, SEL_END, flags, found_start_pos, found_end_pos);
      }
      else
      {
                IdeFrame*            frame  = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
                TTFindReplaceDialog* dialog = frame->GetFindReplaceDlg();
        if (dialog)
          dialog->SetInfoString("Wrapped search");
        pos = FindString(findString, 0, -1, flags, found_start_pos, found_end_pos);
      }
    }
    else
    {
      if (HAS_BIT(flags, TT_FR_SELECTEDLINES))
      {
        pos = FindString(findString, SEL_END, SEL_START, flags, found_start_pos, found_end_pos);
      }
      else
      {
                IdeFrame*            frame  = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
                TTFindReplaceDialog* dialog = frame->GetFindReplaceDlg();
        if (dialog)
          dialog->SetInfoString("Wrapped search");
        pos = FindString(findString, textLength, -1, flags, found_start_pos, found_end_pos);
      }
    }
  }

  return pos;
}


void IdeStcView::OnFind(wxFindDialogEvent& event) // find event handlers 3-15-07 VG
{
  IdeStcDocument* docx = (IdeStcDocument*)GetDocument();
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "048 V::OnFind() \n");
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "IdeStcView::OnFind()  %s\n",
                wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

    if (m_stc == NULL)
        return;

    IdeFrame* frame = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);

  wxEventType type = event.GetEventType();
  wxString findString = event.GetFindString();

  int pos = m_stc->GetCurrentPos();
  int textLength = m_stc->GetTextLength();
    TTFindReplaceDialog* dlg        = (TTFindReplaceDialog*)event.GetDialog();
  wxString infoStr;

  int flags = event.GetFlags();

    if (!HAS_BIT(flags, wxFR_DOWN) && HAS_BIT(flags, TT_FR_REGEXP))
    {
    infoStr = "The search is always forward if RegEx is set";
        if (frame)
            frame->UnisonStatusText(infoStr);
    dlg->SetInfoString(infoStr);
    dlg->SetDirection(TTFindReplaceDialog::forward);
    return;
  }

    /**/ //13.06.12
    if (!HAS_BIT(flags, TT_FR_SELECTEDLINES))
    {
      m_bFirstTime = true;
        ClearStyledSelection(SEL_START, SEL_END);
      SEL_START = 0;
      SEL_END = 0;
   }
  /**/

  int newLocation = -1;

    if (type == wxEVT_COMMAND_FIND || type == wxEVT_COMMAND_FIND_NEXT)
    {
    //move cursor to start of word if last backwards search suceeded    
        if ((type == wxEVT_COMMAND_FIND_NEXT) && !HAS_BIT(flags, wxFR_DOWN))
        {
      wxString selText = m_stc->GetSelectedText();
      bool bCmp = false;
            bool     csen    = HAS_BIT(flags, TT_FR_MATCHCASE),
                 whole_word  = HAS_BIT(flags, TT_FR_WHOLEWORD);
            if (HAS_BIT(flags, TT_FR_REGEXP))
            {
        wxRegEx re;
        bool bLegalRegex = FindHelper::ConstrRegex(re, findString, csen, whole_word);
                if (!bLegalRegex)
                {
          //strInfo = "Illegal RegEx pattern";
          return;
        }
        bCmp = re.Matches(selText);
      }
            else
            {
        bCmp = csen ? (selText.Cmp(findString) == 0) : (selText.CmpNoCase(findString) == 0);
                bCmp = bCmp && (labs(m_stc->GetSelectionEnd() - m_stc->GetSelectionStart()) == int(findString.Length()));
            }

            if (bCmp)
        pos = m_stc->GetSelectionStart();
    }

    int start_pos = pos;
    int end_pos = -1;

        if (HAS_BIT(flags, TT_FR_SELECTEDLINES))
        { //AA.
            if (m_bFirstTime)
            {
        m_bFirstTime = false;
        start_pos = m_stc->GetSelectionStart();
        end_pos = m_stc->GetSelectionEnd();
        SEL_START = start_pos;
        SEL_END = end_pos;
        StyleSelection(SEL_START, SEL_END);
      }
            else
            {
                if (HAS_BIT(flags, wxFR_DOWN))
                {
                    start_pos = pos;
                    end_pos   = SEL_END;
                }
                else
                {
                    start_pos = pos;
                    end_pos   = SEL_START;
                }
            }
        }

        newLocation = FindString(findString, start_pos, end_pos, flags);

        if (newLocation == -1)
        {
      wxBell();
      infoStr = "There are no more matches";
            if (frame)
                frame->UnisonStatusText(infoStr);
      dlg->SetInfoString(infoStr);

      m_stc->EnsureCaretVisible();
      return;
    }
        m_stc->EnsureVisible(m_stc->LineFromPosition(newLocation)); //125664 open folds if necessary
    m_stc->EnsureCaretVisible(); 
    EnableDialogReplaceButt(true);
    }
    else if (type == wxEVT_COMMAND_FIND_REPLACE)
    {
        wxString replaceString = event.GetReplaceString();
        if (findString == replaceString)
            return;

        bool bReachEnd = false;
    FindReplace(findString, replaceString, flags, false, bReachEnd);
  }
    else if (type == wxEVT_COMMAND_FIND_REPLACE_FIND)
    {
    wxString replaceString = event.GetReplaceString();
    if (findString == replaceString)
      return;

        bool bReachEnd = false;
    FindReplace(findString, replaceString, flags, true, bReachEnd);
        if (bReachEnd)
        {
      wxBell();
      infoStr = "There are no more matches.";
            if (frame)
                frame->UnisonStatusText(infoStr);
      dlg->SetInfoString(infoStr);
    }
  }
    else if (type == wxEVT_COMMAND_FIND_REPLACE_ALL)
    {
    wxString replaceString = event.GetReplaceString();
    if (findString == replaceString)
      return;

    if (HAS_BIT(flags, TT_FR_SELECTEDLINES))
    {
        SEL_START = m_stc->GetSelectionStart();
        SEL_END = m_stc->GetSelectionEnd();
        StyleSelection(SEL_START, SEL_END);
    }

    int count = 0;
    {
        wxBusyCursor busy;
        if (HAS_BIT(flags, TT_FR_SELECTEDLINES))
            count = ReplaceAllStrings(findString, replaceString, flags, SEL_START, SEL_END);
      else
          count = ReplaceAllStrings(findString, replaceString, flags);
    }

    infoStr = wxString::Format(_("Replaced %d occurrences of\n'%s' with '%s'."),
                                    count, findString.c_str(), replaceString.c_str());


    //if( frame )frame->UnisonStatusText(infoStr);
    dlg->SetInfoString(infoStr);
    }
    else if (type == wxEVT_COMMAND_FIND_CLOSE)
    {
        if (SEL_START != SEL_END)
        {
          ClearStyledSelection(SEL_START, SEL_END);
          SEL_START = 0;
          SEL_END = 0;
      }
    }
}

void IdeStcView::FindReplace(const wxString& findString,
                             const wxString& replaceString,
                             int flags, bool bFindNext, bool& bReachEnd)
{
  // doh find it first? or is it already selected?

  bReachEnd = false;
  int pos = m_stc->GetCurrentPos();
  int newLocation = -1;

  int start_pos = pos;
  int end_pos = -1;

  int find_len = findString.Length();
  int replace_len = replaceString.Length();

    if (HAS_BIT(flags, TT_FR_SELECTEDLINES))
    { //AA.
        if (m_bFirstTime)
        {
      m_bFirstTime = false;
      start_pos = m_stc->GetSelectionStart();
      end_pos = m_stc->GetSelectionEnd();
      SEL_START = start_pos;
      SEL_END = end_pos;

      StyleSelection(SEL_START, SEL_END);
      m_stc->SetSelection(SEL_START, SEL_START);
    }
  }

  int sel_start = m_stc->GetSelectionStart();
  int sel_end   = m_stc->GetSelectionEnd();
  int diff = 0;

  if (sel_start != sel_end) 
  {
    int found_start_pos = 0;
    int found_end_pos   = 0;

    int find_pos = FindString(findString, sel_start, sel_end, flags & (~TT_FR_WRAP), &found_start_pos, &found_end_pos);

    if ((find_pos != -1) && (found_start_pos == sel_start) && (found_end_pos == sel_end)) 
    {
      pos = m_stc->GetSelectionStart();
      
      m_stc->SetTargetStart(found_start_pos);
      m_stc->SetTargetEnd(found_end_pos);
      if (HAS_BIT(flags, TT_FR_REGEXP))
          replace_len = m_stc->ReplaceTargetRE(replaceString);
      else
          replace_len = m_stc->ReplaceTarget(replaceString);

      m_stc->GotoPos(pos); // makes first part of selection visible
      m_stc->SetSelection(pos, pos + replace_len);

            if (HAS_BIT(flags, TT_FR_SELECTEDLINES))
            {
          StyleSelection(pos, pos + replace_len);
      }

      diff += replace_len - (found_end_pos - found_start_pos); 
            if (HAS_BIT(flags, TT_FR_SELECTEDLINES))
            {
                SEL_END += diff;
            }
        }
        else
        {
        //EnableDialogReplaceButt(false);
    }
    }
    else
    {
      EnableDialogReplaceButt(false);
  }

    if (!bFindNext)
    return;
  
  // go to the next "find" string

    if (HAS_BIT(flags, wxFR_DOWN))
    pos = m_stc->GetSelectionEnd();
  else
    pos = m_stc->GetSelectionStart();

  start_pos = pos;

    if (HAS_BIT(flags, TT_FR_SELECTEDLINES))
    { //AA.
        if (!m_bFirstTime)
        {
            if (HAS_BIT(flags, wxFR_DOWN))
            {
                start_pos = pos;
                end_pos   = SEL_END;
            }
            else
            {
                start_pos = pos;
                end_pos   = SEL_START;
            }
        }
    }

    newLocation = FindString(findString, start_pos, end_pos, flags);

  if (newLocation == -1) 
  {
    wxBell();

    bReachEnd = true;
    //m_stc->SetCurrentPos(0);//AA.
    m_stc->EnsureCaretVisible(); 
    return;
  }
    m_stc->EnsureVisible(m_stc->LineFromPosition(newLocation)); //125664 open folds if necessary
  m_stc->EnsureCaretVisible();
}

int IdeStcView::ReplaceAllStrings(const wxString& findString,
                                  const wxString& replaceString,
                                  int flags)
{
    if (findString.IsEmpty() || (findString == replaceString))
        return 0;

    int count = 0;
    int replace_len = replaceString.Length();

    
    flags = (flags | wxFR_DOWN) & (~TT_FR_WRAP); // do it in a single pass

    int cursor_pos = m_stc->GetCurrentPos();  // return here when done

    int found_start_pos = 0;
    int found_end_pos   = 0;
    int pos = FindString(findString, 0, -1, flags, &found_start_pos, &found_end_pos);

    while (pos != -1)
    {
        ++count;
        m_stc->SetTargetStart(found_start_pos);
        m_stc->SetTargetEnd(found_end_pos);
        if (HAS_BIT(flags, TT_FR_REGEXP))
            replace_len = m_stc->ReplaceTargetRE(replaceString);
        else
            replace_len = m_stc->ReplaceTarget(replaceString);

        // back up original cursor position to the "same" place
        if (pos < cursor_pos)
            cursor_pos += (replace_len - (found_end_pos - found_start_pos));

        pos = FindString(findString, pos + replace_len, -1, flags, &found_start_pos, &found_end_pos);
    }

    return count;
}

int IdeStcView::ReplaceAllStrings(const wxString& findString,
                                  const wxString& replaceString,
                                  int flags, int start, int end)
{
    if (findString.IsEmpty() || (findString == replaceString))
        return 0;

    int count = 0;
    int replace_len = replaceString.Length();

    
    flags = (flags | wxFR_DOWN) & (~TT_FR_WRAP); // do it in a single pass

    int cursor_pos = m_stc->GetCurrentPos();  // return here when done

    int found_start_pos = 0;
    int found_end_pos   = 0;
    int pos = FindString(findString, start, end, flags, &found_start_pos, &found_end_pos);

    while (pos != -1)
    {
        ++count;
        m_stc->SetTargetStart(found_start_pos);
        m_stc->SetTargetEnd(found_end_pos);
        if (HAS_BIT(flags, TT_FR_REGEXP))
            replace_len = m_stc->ReplaceTargetRE(replaceString);
        else
            replace_len = m_stc->ReplaceTarget(replaceString);

        // back up original cursor position to the "same" place
        if (pos < cursor_pos)
            cursor_pos += (replace_len - (found_end_pos - found_start_pos));

        int diff = replace_len - (found_end_pos - found_start_pos); 
        SEL_END += diff;
        end += diff;
        StyleSelection(pos, pos + replace_len);

        pos = FindString(findString, pos + replace_len, end, flags, &found_start_pos, &found_end_pos);
    }

    return count;
}

void IdeStcView::SelectionOnMouse(wxPoint& pt)
{
    if (!m_bSelectedLines)
        return;

    int  cursor_pos       = m_stc->PositionFromPoint(pt); //m_stc->GetCurrentPos();
    bool bInsideSelection = SEL_START <= cursor_pos && cursor_pos <= SEL_END || SEL_END <= cursor_pos && cursor_pos <= SEL_START;
    if (!bInsideSelection)
    {
        ClearStyledSelection(SEL_START, SEL_END);
        IdeFrame*            frame = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
        TTFindReplaceDialog* dlg   = frame->GetFindReplaceDlg();
        dlg->SetScope(TTFindReplaceDialog::current_file);
    }
}

void IdeStcView::EnableDialogReplaceButt(bool bEnable)
{
    IdeFrame*            frame = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
    TTFindReplaceDialog* pDlg  = frame->GetFindReplaceDlg();
    pDlg->EnableReplaceButt(bEnable);
}

void IdeStcView::OnTimer(wxTimerEvent&) // 126103
{
  IdeStcDocument* docx = (IdeStcDocument*)GetDocument();
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "049 V::OnTimer() \n");
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "IdeStcView::OnTimer()  %s\n",
                wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

    if (m_stc->CallTipActive()) // and check if there is a tipper, if so cancel it
    {
      m_stc->CallTipCancel();
    }
}

void IdeStcView::SetCalltipDuration(int value) // 126103
{
  m_calltipDuration = value;
}

void IdeStcView::StartCalltipCountdown() // 126103
{
  IdeStcDocument* docx = (IdeStcDocument*)GetDocument();
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "050 V::StartCalltipCountdown() \n");
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "IdeStcView::StartCalltipCountdown()  %s\n",
                wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

    if (m_calltipDuration > 0)
        m_calltipTimer.Start(m_calltipDuration, true);
}

void IdeStcView::StopCalltipCountdown() // 126103
{
  IdeStcDocument* docx = (IdeStcDocument*)GetDocument();
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "051 V::StopCalltipCountdown() \n");
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "IdeStcView::StopCalltipCountdown ()  %s\n",
                wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

  if (m_calltipTimer.IsRunning()) 
    m_calltipTimer.Stop();
}

IdeStcPrintout* IdeStcView::OnCreatePrintout()
{
  IdeStcDocument* docx = (IdeStcDocument*)GetDocument();
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "052 V::OnCreatePrintout() \n");
    if (docx && docx->internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "IdeStcView::OnCreatePrintout ()  %s\n",
                wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

    wxString fileName = GetDocument()->GetFilename();
    IdeStcPrintout* rval     = new IdeStcPrintout(m_stc, fileName, fileName, fileName);

    wxLogMessage(wxT("IdeStcView::OnCreatePrintout"));
    return rval;
}

//----------------------------------------------------------------------------
// IdeStcPrintout
//----------------------------------------------------------------------------

IMPLEMENT_ABSTRACT_CLASS(IdeStcPrintout, wxPrintout)


const wxPageSetupData* IdeStcPrintout::GetPageSetupData()
{
    if (m_editor)
    {
        ewView* view = m_editor->GetView();
	if (view)
	{
	    return view->GetDocumentManager()->GetPageSetupData();
	}
    }
    return NULL;
}

IdeStcPrintout::IdeStcPrintout(StcWindow* editor, const wxString& title, const wxString& header, const wxString& footer)
    : wxPrintout(title)
    , m_editor(editor)
    , m_margin0_width(-1)
    , m_margin1_width(-1)
    , m_margin2_width(-1)
    , m_edge_mode(-1)
    , m_headerHeight(30)
    , m_footerHeight(30)
    , m_pageNumberHeight(30)
    , m_header(header)
    , m_footer(footer)
    , m_pageNumber(true)
{
    wxCHECK_RET(m_editor, wxT("Invalid editor in IdeStcPrintout"));
}

bool IdeStcPrintout::OnBeginDocument(int startPage, int endPage)
{
    if (!m_editor)
        return false;

    // save the original values for edge mode and margin widths
    m_edge_mode = m_editor->GetEdgeMode();  // nobody wants to see this?
    m_editor->SetEdgeMode(wxSTC_EDGE_NONE);

//    IdeStcPrefs prefs = m_editor->GetEditorPrefs();

    m_margin0_width = m_editor->GetMarginWidth(0);
    m_margin1_width = m_editor->GetMarginWidth(1);
    m_margin2_width = m_editor->GetMarginWidth(2);

    // this defaults to wysiwyg for linenumbers if no prefs
    bool linenums_never  = false;
    bool linenums_always = false;
    bool has_linenums    = (m_margin0_width != 0) && (m_editor->GetMarginType(0) == wxSTC_MARGIN_NUMBER);
//     bool linenums_never  = prefs.Ok() && (prefs.GetPrefInt(STE_PREF_PRINT_LINENUMBERS) == STE_PRINT_LINENUMBERS_NEVER);
//     bool linenums_always = prefs.Ok() && (prefs.GetPrefInt(STE_PREF_PRINT_LINENUMBERS) == STE_PRINT_LINENUMBERS_ALWAYS);

    if (!linenums_never && (has_linenums || linenums_always))
    {
        // calculate the smallest line number width to save space
        int line_count = m_editor->GetLineCount();
        line_count     = wxMax(line_count, 1);
        wxString lineStr((int)log10((double)line_count) + 1, wxT('5'));

        int line_margin_width = m_editor->TextWidth(wxSTC_STYLE_LINENUMBER, lineStr);
        m_editor->SetMarginWidth(0, line_margin_width);
    }
    else
    {
         m_editor->SetMarginWidth(0, 0);
    }

    // the markers are not drawn by scintilla anyway so set margin widths to 0
    m_editor->SetMarginWidth(1, 0);
    m_editor->SetMarginWidth(2, 0);

    m_editor->SetPrintColourMode(wxSTC_PRINT_BLACKONWHITE); // force black and white printing. How to get printer capabilities?

    return wxPrintout::OnBeginDocument(startPage, endPage);
}

void IdeStcPrintout::OnEndDocument()
{
    if (m_editor)
    {
        // restore the original values for edge mode and margin widths
        if (m_edge_mode >= 0)
            m_editor->SetEdgeMode(m_edge_mode);

        if (m_margin0_width >= 0)
            m_editor->SetMarginWidth(0, m_margin0_width);
        if (m_margin1_width >= 0)
            m_editor->SetMarginWidth(1, m_margin1_width);
        if (m_margin2_width >= 0)
            m_editor->SetMarginWidth(2, m_margin2_width);
    }

    wxPrintout::OnEndDocument();
}

bool IdeStcPrintout::HasPage(int page)
{
    return (page > 0) && (page - 1 < int(m_pages.GetCount())); // pages start at 1
}

bool IdeStcPrintout::OnPrintPage(int page)
{
    wxDC* dc = GetDC();
    if (!m_editor || !HasPage(page) || !dc)
        return false;

    PrintScaling(dc);             // scale DC for preview
    PrintHeaderFooter(dc, page); // print header, footer, page number
    m_editor->FormatRange(true,
                          m_pages[page - 1],
                          (int(m_pages.GetCount()) > page) ? m_pages[page] : m_editor->GetLength(),
                          dc, dc,
                          m_printRect, m_pageRect);

    
    return true;
}


void IdeStcPrintout::PrintHeaderFooter(wxDC* dc, int page)
{
    wxFont origFont = dc->GetFont();
    wxFont  modFont(m_drawPointSize, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_LIGHT);
    wxCoord width, height, descent;	

    dc->SetFont(modFont);

    if (!m_header.IsEmpty())
    {
        dc->DrawText(m_header, m_headerLoc.x, m_headerLoc.y);
    }
    if (!m_footer.IsEmpty())
    {
	dc->GetTextExtent(m_footer, &width, &height, &descent); 
        dc->DrawText(m_footer, m_footerLoc.x, m_footerLoc.y - (height + descent)); // position footer at the bottom of the "footerHeight" window.
    }
    if (m_pageNumber)
    {
        wxString pageNumber = wxString::Format("Page %d", page);
	dc->GetTextExtent(pageNumber, &width, &height, &descent); 
        dc->DrawText(pageNumber, m_pageNumberLoc.x - width / 2, m_pageNumberLoc.y - (height + descent));
    }
    dc->SetFont(origFont);
}

void IdeStcPrintout::GetPageInfo(int* minPage, int* maxPage,
                                 int* pageFrom, int* pageTo)
{
    wxCHECK_RET(m_editor && minPage && maxPage && pageFrom && pageTo,
                wxT("Null value in IdeStcPrintout::GetPageInfo"));

    // initialize values
    *minPage  = 0;
    *maxPage  = 0;
    *pageFrom = 0;
    *pageTo   = 0;

    // scale DC if possible
    wxDC* dc = GetDC();
    if (!dc)
        return;
    PrintScaling(dc);

    // count pages
    int pos    = 0;
    int length = m_editor->GetLength();
    int lines  = m_editor->GetLineCount();
    //int pages  = 1;
    m_pages.Clear();

    while (pos < length)
    {
        if (*maxPage >= (int)m_pages.GetCount())
            m_pages.Add(pos);
        else
            m_pages[*maxPage] = pos;

        pos = m_editor->FormatRange(false,
                                    pos,
                                    length,
                                    dc, dc,
                                    m_printRect, m_pageRect);
        *maxPage += 1;

        int current_line = m_editor->LineFromPosition(wxMax(pos - 1, 0));
        current_line = wxMax(current_line, 1);
        //pages = 1+(*maxPage)*lines/current_line;
    }

    if (*maxPage > 0)
        *minPage = 1;

    *pageFrom = *minPage;
    *pageTo   = *maxPage;
}

//
// The scintilla editor does not respond well to setting the user scaling. Therefore,
// instead I am scaling the font point size and rendering the printout to fit within
// the given device context size.
bool IdeStcPrintout::PrintScaling(wxDC* dc)
{
    if (!dc)
        return false;

    // determine scale factor based on the device context size relative to the page size.
    wxSize dcSize, pageSize;
    dc->GetSize(&dcSize.x, &dcSize.y);
    GetPageSizePixels(&pageSize.x, &pageSize.y);
    float scaleFactorX = (float)dcSize.x / (float)pageSize.x;
    float scaleFactorY = (float)dcSize.y / (float)pageSize.y;
    //
    // Get margins and scale them
    wxPoint topLeft     = GetPageSetupData()->GetMarginTopLeft();
    wxPoint bottomRight = GetPageSetupData()->GetMarginBottomRight();

    wxSize PPI = dc->GetPPI();         // pixels per inch
    float PPMM_x = (float)PPI.GetWidth() / 25.4; // pixels per millimeter
    float PPMM_y = (float)PPI.GetHeight() / 25.4; // pixels per millimeter
    int topMargin = 0, bottomMargin = 0, leftMargin = 0, rightMargin = 0;
    int headerMargin = 0, footerMargin = 0, pageNumberMargin = 0;
    topMargin = int(topLeft.y * PPMM_y * scaleFactorY); // convert margin (in MM) to pixels and scale it
    if (!m_header.IsEmpty())                                  // add more room for the header
	headerMargin = (int)(m_headerHeight * scaleFactorY);

    bottomMargin = int(bottomRight.y * PPMM_y * scaleFactorY);
    if (!m_footer.IsEmpty())                                  // add more room for the footer
	footerMargin = (int)(m_footerHeight * scaleFactorY);

    if (m_pageNumber)
	pageNumberMargin = (int)(m_pageNumberHeight * scaleFactorY);

    leftMargin  = int(topLeft.x * PPMM_x * scaleFactorX);
    rightMargin = int(bottomRight.x * PPMM_x * scaleFactorX);
    //
    // determine writable page rectangle based on margins
    int pageWidth = dcSize.x - (leftMargin + rightMargin);
    int pageHeight = dcSize.y - (topMargin + bottomMargin + headerMargin + footerMargin + pageNumberMargin);
    m_pageRect     = wxRect(0, 0, dcSize.x, dcSize.y);
    m_printRect  = wxRect(leftMargin, topMargin + headerMargin, pageWidth, pageHeight);
    //
    // determine location of header, footer, page number
    m_headerLoc = wxPoint(leftMargin, topMargin);
    m_footerLoc = wxPoint(leftMargin, topMargin + headerMargin + pageHeight + footerMargin); // Note: this point is the bottom left of the allocated space
    m_pageNumberLoc = wxPoint(leftMargin + pageWidth / 2, topMargin + headerMargin + pageHeight + footerMargin + pageNumberMargin); // Note: this point is the bottom left of the allocated space
    //
    // scale the point size.
    IdeFrame* frame = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
    if (frame)
    {
	int fontSize = frame->GetSettings()->GetLong("/TextEditor/FontSize");
	m_drawPointSize = (int)(fontSize * scaleFactorY);
	int diff = m_drawPointSize - fontSize;
        m_editor->SetPrintMagnification(diff);
    }
    return true;
}


/** @note the IMPLEMENT_DYNAMIC_CLASS(className, baseClassName) is
    used in a C++ implementation file to complete the declaration 
    of a class that has run-time type information, and whose 
    instances can be created dynamically.
 */
IMPLEMENT_DYNAMIC_CLASS(IdeStcDocument, ewDocument)

  
IdeStcDocument::IdeStcDocument() 
    : ewDocument()
    , m_debugTipVar()
    , m_debugTipStr()
    , m_debugTipPosition(-1)
    , m_modify_ignored(0)
    , m_internal_debug(0)
{
    IdeFrame* frame = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
  if (frame && frame->GetSettings())
    m_internal_debug = frame->GetSettings()->GetLong("/Internal/DocMgr/StcDebug");

  // this needs to be initialized in order for the externally modified detection to
  // work properly. Otherwise, it just exits that function and never warns the user.
  // MEM 155168 04/01/2015
  load_timeval = wxDateTime::Now();

    if (internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "060 D::D \n");
    if (internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "IdeStcDocument::IdeStcDocument()  %s\n",
                wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());
}


// 137949 service to add return at eof
// if the last line of the file is NOT a return, then the 
// compilier generates:  error: no newline at end of file
// This code detects this condition, and if it exists, 
// manually fixes the users source file before the save happens.
void IdeStcDocument::check_trailing_return(IdeStcView* myview)
{
    if (internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "061 D::check_trailing_return() \n");
    if (internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "IdeStcDocument::check_trailing_return()  %s\n",
                wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());
  if (myview)
    {
        StcWindow* myeditor = myview->GetEditor();
      if (myeditor)
	{
	  int len = myeditor->GetLength();
            int lastchar = myeditor->GetCharAt(len - 1);
            if (lastchar != '\n') // the last character is not a return
	    {
                myeditor->InsertText(len, '\n'); // fix it
	    }
	}
    }
}

// Since text windows have their own method for saving to/loading from files,
// we override OnSave/OpenDocument instead of Save/LoadObject

/** Constructs an output file stream for the given filename (which must
    not be empty), and calls SaveObject. If SaveObject returns true, the
    document is set to unmodified; otherwise, an error message box is
    displayed.
*/
bool IdeStcDocument::OnSaveDocument(const wxString& filename)
{ 
    if (internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "062 D::OnSaveDocument() \n");
    if (internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "IdeStcDocument::OnSaveDocument()  %s\n",
                wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

    IdeStcView* view = (IdeStcView*)GetFirstView();
  if (!view)
    return false;
  //     wxLogMessage( wxT(" IdeStcDocument::OnSaveDocument(%s) modify=%d"), 
  // 		  filename.c_str(), 
  // 		  view->GetEditor()? view->GetEditor()->GetModify() : 0 );

    // 125418 integrate single level file backup
    // check stc to see if it is modified, if not, dont create backup file
    if (view->GetEditor()->GetModify()) // it has changed since last save
      {
        check_trailing_return(view); // 137949 service to add return at eof

        ewDocManager* docman = view->GetDocumentManager();
	// check docmanager to see if backup files is turned on
        if (docman->GetBackupFiles())
	  {
	    // if so, call for backup... may determine it cant, silently.
            docman->DoBackupFile(filename, ".bak");
	  }
      }

    if (!view->GetEditor()->Save(filename)) // use native STC function to save file
        return false;

    // If the frame is closing then we're not allowed to refresh. 
    // We CANNOT dip into shared memory at that point or the tool will
    // crash. 2012-04-17 MEM 142201
    IdeFrame* frame = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
    if (frame && !frame->IsClosing())
    {
      // regenerate ctags when source files change
        ewDocTemplate* templ = GetDocumentTemplate();
      if (templ && // 143152 MEM 2012-07012
          (templ->GetDescription().Cmp("Source and Header") == 0  
           || templ->GetDescription().Cmp("Source Code") == 0  
             || templ->GetDescription().Cmp("Source Header") == 0))
      {
            ewDocManager* docmgr = GetDocumentManager();
            if (docmgr)
        {
                IdeCtagsDocument* ctagsdoc = (IdeCtagsDocument*)docmgr->FindDocument("Ctags", ewDOCVIEW_SERVICE);
                if (ctagsdoc)
            ctagsdoc->UpdateAllViews();
  
          globalAppLibCache.Refresh(false); // don't update the object list, just the need compile status
  
          // although the applib documents don't do anything specific for compile complete,
          // we need to get kicked so that the icon is updated. The browsers are also updated
          // this lets the rest of the system ignore this message if they don't care
          docmgr->UpdateAllViews((wxObject*)exVIEW_REASON_COMPILE_STATUS);
        }
      }
        view->ChangeAuiBitmap(EwIconRegular); // we ASSume
    }

    view->GetEditor()->SetSavePoint(); 	// tell stc we saved...
    Modify(false);

    // If the frame is closing then we're not allowed to refresh. 
    // We CANNOT dip into shared memory at that point or the tool will
    // crash. 2012-04-17 MEM 142201
    if (frame && !frame->IsClosing())
    {
      // 2010-04-30 MEM 127942 enable/disable the SAVE_MENU_ID
      view->UpdateMenus();
      view->UpdateToolbars();
    }
    // MEM 2009-03-31 we've saved this so, make sure we set the flag
    // I added this b/c OnSaveDocument should set this otherwise, we'll never do 
    // a save... it will always want to be a save as.
    m_savedYet = true;

	wxFileName fname(filename);
	wxDateTime dtAccess;
	wxDateTime dtMod;
	wxDateTime dtCreate;

    if (!fname.GetTimes(&dtAccess, &dtMod, &dtCreate))
		return false;

	// 144532 vsargsya 2012-03-12 if the load_timeval is not vaild which is for the new file only
	// then initializing it
    if (!load_timeval.IsValid())
	  load_timeval = dtCreate;

	lastwrite_timeval = dtMod;

    return true;
}

// this function simpley appends the text to the style text control and sets the
// modified state to true.
void IdeStcDocument::AppendText(const wxString& text)
{
    if (internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "063 D::AppendText() \n");
    if (internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "IdeStcDocument::AppendText()  %s\n",
                wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

    IdeStcView* view = (IdeStcView*)GetFirstView();
    if (!view)
        return;

    StcWindow* editor = (view != NULL) ? view->GetEditor() : NULL;
  if (editor && !text.IsEmpty())  /// use native STC function to load file
  {
    int last = editor->GetLength();
    editor->InsertText(last, text);

    Modify(true);
        view->ChangeAuiBitmap(EwIconModified);
    UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_BRK_ANY);
  }
}

/** Constructs an input file stream for the given filename (which must 
    not be empty), and calls LoadObject. If LoadObject returns true, the
    document is set to unmodified; otherwise, an error message box is 
    displayed. The document's views are notified that the filename has 
    changed, to give windows an opportunity to update their titles. All 
    of the document's views are then updated.
 */  
bool IdeStcDocument::OnOpenDocument(const wxString& filename)
{
    if (internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "064 D::OnOpenDocument() \n");
    if (internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "IdeStcDocument::OnOpenDocument()  %s\n",
                wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

    IdeApplication* app  = (IdeApplication*)wxTheApp;
    IdeStcView*     view = (IdeStcView*)GetFirstView();

    if (!view || !view->GetEditor()->Load(filename))
        return false;

    // 143735 MEM 2012-07-13 Returning these 2 lines of code so we can show if the file
    // is read only or not.
    FileData ocd(filename);
    view->GetEditor()->SetReadOnly(!ocd.CanTHISUserWrite()); // ro status 

    wxString ext;
    wxSplitPath(filename, NULL, NULL, &ext);
    bool isCodeFile = (ext.Matches("c*") || ext.Matches("h*")); // blindly match c,cxx,cpp,h,hxx
    if (isCodeFile)
	{
	  //wxLogMessage( wxT("v--IdeStcDocument::OnOpenDocument(%s) %s:%d"), filename.c_str(), __FILE__, __LINE__  ); 
		view->GetEditor()->SetupCMode(); 
        make_file_ctags();
	}
	// collect timestaps, RO status, bookmark lines, other marker lines here. 
	// also check extension to see what sort of syntax hilighting to use, and autocompletion.

    SetFilename(filename, true);
    Modify(false);
    SavedYet(true); // fix docview save chain
    UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_BRK_ANY);
    StcWindow* editor = view->GetEditor();
    if (editor)
       editor->AdjustHScrollbar();
	wxFileName fname(filename);
	wxDateTime dtAccess;
	wxDateTime dtMod;
	wxDateTime dtCreate;

    if (!fname.GetTimes(&dtAccess, &dtMod, &dtCreate))
		return false;

	lastwrite_timeval = dtMod;
    return true;
}

/** Called just after the document object is created to give it a 
    chance to initialize itself. The default implementation uses 
    the template associated with the document to create an initial 
    view. If this function returns false, the document is deleted.
    @param path location of the infernal document (unused)
    @param are additional user flags to pass into the view creation.
    @return returns true if a view was created, fasle on failure.
*/
bool IdeStcDocument::OnCreate(const wxString& WXUNUSED(path), signed int userflags)
{
    ewDocTemplate* docTemplate = GetDocumentTemplate();
  if (docTemplate && docTemplate->CreateView(this, userflags))
  {
      // cant we get this info from the template ?
       wxString ext = docTemplate->GetDefaultExtension();
        if (ext.Matches("c*") || ext.Matches("h*")) // blindly match c,cxx,cpp,h,hxx
       {
            IdeStcView* view = (IdeStcView*)GetFirstView();
            if (view)
                view->GetEditor()->SetupCMode();
	   return true;
       }
  }
  return false;
}

/**   You may need to override this if your document view maintains
      its own record of being modified (for example if using wxTextWindow
      to view and edit the document).
      @return  true if the document has been modified since the
      last save, false otherwise.
*/
bool IdeStcDocument::IsModified(void) const
{
    IdeStcView* view = (IdeStcView*)GetFirstView();
  if (view && view->GetEditor())
  {
    return (ewDocument::IsModified() || view->GetEditor()->GetModify());
  }
  return ewDocument::IsModified();
}

/** You may need to override this if your document view maintains its
    own record of being modified (for example if using wxTextWindow to
    view and edit the document).
    @param mod  Call with true to mark the document as modified
    since the last save, false otherwise. 
*/
void IdeStcDocument::Modify(bool mod)
{
    if (internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "066 D::Modify() \n");
    if (internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "IdeStcDocument::Modify()  %s\n",
                wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

    IdeStcView* view = (IdeStcView*)GetFirstView();
  
  ewDocument::Modify(mod);
  
  /// @bug what to do about this! the STC has no DiscardEdits type function - do we care? YEESS 
  /// the DiscardEdits is called SetSavePoint
  if (!mod && view && view->GetEditor()) // MEM 2009-10-27 125663 
       view->GetEditor()->SetSavePoint();

  //  wxTextCtrl::DiscardEdits() Resets the internal 'modified' flag as if the current edits had been saved.
}

ewCommandProcessor* IdeStcDocument::OnCreateCommandProcessor()
{
  return NULL; // not required for this type editor
}

void IdeStcDocument::make_file_ctags()
{
    if (internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "067 D::make_file_ctags() \n");
    if (internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "IdeStcDocument::make_file_ctags()  %s\n",
                wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

  // wxLogMessage( wxT("v--IdeStcDocument::make_file_ctags () %s:%d"), __FILE__, __LINE__  ); 

  //	wxString cmd = "/net/metal/val/unison/bin/ctags --file-scope=yes --excmd=p --fields=+fkns -f file.tags  ";
	wxString cmd = "ctags --file-scope=yes --excmd=p --fields=+fkns -f file.tags  ";
	cmd = cmd +  GetFilename();
//	wxBusyCursor wait_for_me;
	//if ( wxShell (cmd ) ) // this call disables the entire gui when it is executing! use a ideprocess instead.
    {}
	//else // command failed 
	{
	}
}

// ALERT !!! ALERT !!! 125069  ALERT !!! ALERT !!!
// The MarkerAdd() method call expects a 0 relative
// file line number, and the display expects a 1 relative 
// file line number, so we'll fix it locally here.
void IdeStcDocument::breakpoint_marker(int line, break_markers state, int orgLine)
{
    if (internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "068 D::breakpoint_marker() \n");
    if (internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "IdeStcDocument::breakpoint_marker()  %s\n",
                wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

  //wxLogMessage( wxT(" IdeStcDocument::breakpoint_marker (%d, %d)"), line, (int)state );
    IdeStcView* view = (IdeStcView*)GetFirstView(); // iterate thru view(s)
  if (view && view->GetEditor()) // get a view
    {
        StcWindow* stc = view->GetEditor(); // get the stc
      if (stc)
	{
          // remove current one if exists
          auto itr = m_breakpointMarkers.find(orgLine);
            if (itr != m_breakpointMarkers.end())
            {
              stc->MarkerDelete(line - 1, itr->second.enabled ? BREAK_SET_ENABLE : BREAK_SET_DISABLE);
              m_breakpointMarkers.erase(itr);
          }

          int markerHandle = -1;
            switch (state) // set (or remove) line markers
	    {
            case brk_set_pending: stc->MarkerAdd(line - 1, BREAK_SET_PENDING); break;
            case brk_set_disable: markerHandle = stc->MarkerAdd(line - 1, BREAK_SET_DISABLE); break;
            case brk_set_enable: markerHandle = stc->MarkerAdd(line - 1, BREAK_SET_ENABLE); break;
 	    case brk_clear_all:
                stc->MarkerDelete(line - 1, BREAK_SET_PENDING);
                stc->MarkerDelete(line - 1, BREAK_SET_DISABLE);
                stc->MarkerDelete(line - 1, BREAK_SET_ENABLE);
	      break;
		default:
	      break;
	    }

            if (markerHandle >= 0)
                m_breakpointMarkers[orgLine] = BreakpointMarker {markerHandle, state == brk_set_enable};
	}
    }
}

// ALERT !!! ALERT !!! 125069  ALERT !!! ALERT !!!
// The MarkerAdd() method call expects a 0 relative
// file line number, and the display expects a 1 relative 
// file line number, so we'll fix it locally here.
void IdeStcDocument::compile_marker(int line, general_markers state)
{
    if (internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "069 D::compile_marker() \n");
    if (internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "IdeStcDocument::compile_marker()  %s\n",
                wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

    IdeStcView* view = (IdeStcView*)GetFirstView(); // iterate thru view(s)
    if (view && view->GetEditor())                  // get a view
    {
        StcWindow* stc = view->GetEditor(); // get the stc
        if (stc)
        {
            switch (state) // set (or remove) line markers
            {
            case gen_error: stc->MarkerAdd(line - 1, GENERAL_ERROR); break;
            case gen_warning: stc->MarkerAdd(line - 1, GENERAL_WARNING); break;
            case gen_clear_all:
            default:
                stc->MarkerDelete(line - 1, GENERAL_ERROR);
                stc->MarkerDelete(line - 1, GENERAL_WARNING);
                break;
            }
        }
    }
}

// ALERT !!! ALERT !!! 125069  ALERT !!! ALERT !!!
// The MarkerAdd() method call expects a 0 relative
// file line number, and the display expects a 1 relative
// file line number, so we'll fix it locally here.
void IdeStcDocument::current_position_marker(int line)
{
    if (internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "070 D::current_position_marker() \n");
    if (internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "IdeStcDocument::current_position_marker()  %s\n",
                wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

    IdeStcView* view = (IdeStcView*)GetFirstView(); // iterate thru view(s)
    if (view && view->GetEditor())                  // get a view
    {
        StcWindow* stc = view->GetEditor(); // get the stc
        if (stc)
        {
            if (line < 0) // remove it
            {
                stc->MarkerDeleteAll(BREAK_POSITION); // remove BREAK_POSITION marker dont care where it is
	      // stc->MarkerDelete ( line, BREAK_POSITION );
	    }
	  else // set the current position
	    {
                stc->MarkerDeleteAll(BREAK_POSITION);     // clear old marker - with a sledgehammer!
                stc->MarkerAdd(line - 1, BREAK_POSITION); // set current position marker. 125069
	    }
	}
    }
}

///remove all markers 
void IdeStcDocument::clear_markers(bool all)
{
    if (internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "071 D::clear_markers() \n");
    if (internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "IdeStcDocument::clear_markers()  %s\n",
                wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

    IdeStcView* view = (IdeStcView*)GetFirstView(); // iterate thru view(s)
    if (view && view->GetEditor())                  // get a view
    {
        StcWindow* stc = view->GetEditor(); // get the stc
        if (stc)
        {
            if (all)
            {
                stc->MarkerDeleteAll(-1);
              m_breakpointMarkers.clear();
          }
          else // don't delete breakpoint markers
              for (int idx = BREAK_POSITION; idx <= GENERAL_SPARE3; ++idx)
	          stc->MarkerDeleteAll(idx);
	}
    }
}

int IdeStcDocument::isDebugging()  ///are we actively using the debugger?
{
    if (internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "072 D::isDebugging() \n");
    if (internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "IdeStcDocument::isDebugging()  %s\n",
                wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

  // ask if there is a debug service created ?
    ewDocManager* docmgr = GetDocumentManager();
  if (docmgr)
    {
        IdeDebugDocument* debugdoc = (IdeDebugDocument*)docmgr->FindDocument("DebugService", ewDOCVIEW_SERVICE);
      if (debugdoc) // && debugdoc->PollState() > 1 )  
	return true;
    }
  return false; // no.
}

// returns 0 if the command was accepted when debugger is stopped, at a breakpoint
// returns 1 if the command was rejected because the debugger is running
// returns -1 if not debugging

// NOW ... return 0 == break entry created
//         return 1 == break entry failed
// create == true is ADD, create == false is remove
int IdeStcDocument::set_break_line(int line, int create)
{
    if (internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "073 D::set_break_line() \n");
    if (internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "IdeStcDocument::set_break_line()  %s\n",
                wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

  int retx = -1;
    IdeFrame*     frame  = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
    ewDocManager* docmgr = GetDocumentManager();
 
    if (internal_debug() > 0)
        wxLogMessage(wxT(" IdeStcDocument::set_break_line (%d, %d)"), line, create);
  if (frame && docmgr)
    {    
      //127098 UTL TestTool setting breakpoints during initialization screws up debugger
        debuggerBreakpoints* brkii    = NULL;
        IdeDebugDocument*    debugdoc = (IdeDebugDocument*)docmgr->FindDocument("DebugService", ewDOCVIEW_SERVICE);
      if (debugdoc)
	{
	  brkii = debugdoc->GetBrkii(); //1-5
            if (debugdoc->GetDebuggerOn() == false) // keep your ...garments on, not done with init yet
	    return -1;
	}
      else // no debug doc! not debugging -- bail
	return -1;

      bool found = false;
        if (line > -1)
        {
          if (isBlankLine(line)) // ignore if a blank line
              return -1;

           // get the line from marker in case lines are added or deleted without compiling
          int orgline = getMarkerOrgLine(line);
            if (orgline > -1)
            {
              found = true;
              line  = orgline;
          }
      }

        wxString linestr = wxString::Format("%d", line); //128833 move out so delete can get the handle
        wxString fname   = wxFileNameFromPath(GetFilename());
        int      brow    = brkii->getHandle(fname /*1-13 GetFilename()*/, wxEmptyString, linestr);
   
      // Prep string for CrashHandler
      std::ostringstream crashLog;
      crashLog << "User break point. Line: " << line;
      
      if (create) // add it
	{
            if (internal_debug() > 0)
                wxLogMessage(wxT("v--IdeStcDocument::set_break_line (%d, %d) h=%d for  %s:%s "),
                             line, create, brow, fname.c_str(), linestr.c_str());
	  
	  // see if the file:line is a row/handle already
	  // int brow = frame->GetBreakpointArray()->GetRow( GetFilename(), line, wxEmptyString, wxEmptyString ); 
	  if (found && brow != -1) // its already in database
	    {
                bool state = brkii->getEnable(brow);
          
	      // Add action to CrashHandler
	      crashLog << (state ? " toggled off" : " toggled on");
	      stgcore::CommUtils::CrashHandler::getInstance()->addAction(crashLog.str());

	      debugdoc->GetProcI()->stop_suspend(); //1-21 maunally stop suspend	      
                debuggerController* ctrl = debugdoc->GetController();

                std::shared_ptr<CommandPackage> cmd;
                if (state)
                    cmd = ctrl->setBreakEnable(brow, false); // toggle it
                else
                    cmd = ctrl->setBreakEnable(brow, true);
                if (cmd)
                    debugdoc->pushCommand(cmd);

                docmgr->UpdateAllViews((wxObject*)exVIEW_REASON_BRK_ANY);
	      retx = 0;
	    }
	  else // its not in the database, create it
	    {
	      // Add action to CrashHandler
	      crashLog << (" set");
	      stgcore::CommUtils::CrashHandler::getInstance()->addAction(crashLog.str());
          
	      debugdoc->GetProcI()->stop_suspend(); //1-21 maunally stop suspend
                debuggerController* ctrl  = debugdoc->GetController();
                wxString            fname = wxFileNameFromPath(GetFilename());
                std::shared_ptr<CommandPackage> cmd   = ctrl->setBreakpoint(line, fname /*1-13 GetFilename()*/, wxEmptyString, wxEmptyString);
                if (cmd)
                    debugdoc->pushCommand(cmd);
                retx = 0;
                docmgr->UpdateAllViews((wxObject*)exVIEW_REASON_BRK_ANY);
	    }
	}
      else // delete it
	{
	  if (brkii && found)
	    { 
	      int handle = brow; // 128833 fix deleting a breakpoint 
                if (internal_debug() > 0)
                    wxLogMessage(wxT(" IdeStcDocument::set_break_line (%d, %d) del handle = %d"), line, create, handle);
                if (handle > 0) // tell GetBreakpointArray object to remove this handle
		{
		  debugdoc->GetProcI()->stop_suspend(); //1-21 maunally stop suspend
                    debuggerController* ctrl = debugdoc->GetController();
                    std::shared_ptr<CommandPackage> cmd  = ctrl->deleteBreakpoint(handle);
                    if (cmd)
                        debugdoc->pushCommand(cmd);
                    docmgr->UpdateAllViews((wxObject*)exVIEW_REASON_BRK_ANY);
		}
	    }
	}
      return retx;
    }
  return -1; // not debugging
}

int IdeStcDocument::toggle_break_line(int line, bool state)
{
    if (internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "074 D::toggle_break_line() \n");
    if (internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "IdeStcDocument::toggle_break_line()  %s\n",
                wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

    IdeFrame*     frame  = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
    ewDocManager* docmgr = GetDocumentManager();
  if (docmgr && frame)
    {
      // Add action to CrashHandler
      std::ostringstream crashLog;
      crashLog << "User break point. Line: " << line << " toggled";
      stgcore::CommUtils::CrashHandler::getInstance()->addAction(crashLog.str());
      
        IdeDebugDocument* debugdoc = (IdeDebugDocument*)docmgr->FindDocument("DebugService", ewDOCVIEW_SERVICE);
      if (debugdoc) // get debug doc 
	{
            debuggerBreakpoints* brkii = debugdoc->GetBrkii(); //1-5
	  if (brkii)
	    {
                if (line > -1)
                {
                  if (isBlankLine(line)) // ignore if a blank line
                      return -1;

                  // get the line from marker in case lines are added or deleted without compiling
                  int orgline = getMarkerOrgLine(line);
                  if (orgline > -1)
                      line = orgline;
              }

                wxString linestr = wxString::Format("%d", line);
                wxString fname   = wxFileNameFromPath(GetFilename());
                int      handle  = brkii->getHandle(fname /*1-13 GetFilename()*/, wxEmptyString, linestr);
                if (handle > 0)
		{
		  //bool state = brkii->getEnable (handle); 
		  debugdoc->GetProcI()->stop_suspend(); //1-21 maunally stop suspend
		  
                    debuggerController* ctrl = debugdoc->GetController();
		  
		  //if (state) cmd = ctrl->setBreakEnable( handle, false );  // toggle it
		  //else  cmd = ctrl->setBreakEnable( handle, true );  
                    std::shared_ptr<CommandPackage> cmd = ctrl->setBreakEnable(handle, state);
                    if (cmd)
                        debugdoc->pushCommand(cmd);

                    docmgr->UpdateAllViews((wxObject*)exVIEW_REASON_BRK_ANY);
		  return 1;
		}	      
	    }
	} 
    }
  return -1;
}


void IdeStcDocument::set_debug_tip_var(const wxString& name) // for debugging tool tip usage
{
    if (internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "075 D::set_debug_tip_var()\n");
    if (internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "IdeStcDocument::set_debug_tip_var()  %s\n",
                wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

  m_debugTipVar = name; // what the tip should be for, if the var name does not match the hover word, 
                      // then do not proceed to fetching the string.
  m_debugTipStr = wxEmptyString; // what the tip text should be, if is wxEmptyString, then no tip is available.
}

void IdeStcDocument::set_debug_tip_str(const wxString& str) // for debugging tool tip usage
{
    if (internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "076 D::set_debug_tip_str() \n");
    if (internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "IdeStcDocument::set_debug_tip_str()  %s\n",
                wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

  m_debugTipStr = str; // what the tip text should be, if is wxEmptyString, then no tip is available.
}
   
const wxString& IdeStcDocument::get_debug_tip() // retrieve debug tip
{
  return m_debugTipStr;
}

const wxString& IdeStcDocument::get_debug_var() // retrieve debug var
{
  return m_debugTipVar;
}

int IdeStcDocument::get_debug_position() // retrieve debug tip position
{
  return m_debugTipPosition;
}

void IdeStcDocument::set_debug_position(int pos) // set debug tip position
{
    if (internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "077 D::set_debug_position()  \n");
    if (internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "IdeStcDocument::set_debug_position()  %s\n",
                wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

  m_debugTipPosition = pos;
}

// for debugging tool tip usage 
void IdeStcDocument::debug_tip_request(const wxString& forword, int position)
{
    if (internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "078 D::debug_tip_request()\n");
    if (internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "IdeStcDocument::debug_tip_request()  %s\n",
                wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

    set_debug_tip_var(forword);
    set_debug_position(position);
    ewDocManager*     docmgr   = GetDocumentManager();
    IdeDebugDocument* debugdoc = (IdeDebugDocument*)docmgr->FindDocument("DebugService", ewDOCVIEW_SERVICE);

    IdeStcView* view0 = (IdeStcView*)GetFirstView(); // get teh view
    StcWindow*  stc   = NULL;

    if (view0) // get a view
       stc = view0->GetEditor();

  if (stc && debugdoc && stc->GetStyleAt(position) != wxSTC_C_COMMENT && stc->GetStyleAt(position) != wxSTC_C_COMMENTLINE)
  {
        int line = stc->LineFromPosition(position); // 123340
        if (stc->CallTipActive())                   // and check if there is a tipper, if so cancel it
      {
          view0->StopCalltipCountdown(); // 126103
          stc->CallTipCancel();
      }

      // Check if this debug request comes from a UserBaseClass virtual method.  
      // If so, we need to extract method from the debugger and provide its return value.
//      forward = wxString("testClass.GetText()");
      
      // ask debugger for value, and setup the return tooltip
        debugdoc->StcDebuggerValue(this, forword, line);
  }
}

// debugdoc reply
void IdeStcDocument::debug_tip_reply(const wxString& forword, const wxString& istip)
{
    if (internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "079 D::debug_tip_reply() \n");
    if (internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "IdeStcDocument::debug_tip_reply()  %s\n",
                wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

  // Process debugger tooltip to extract just what's between the quotes - 138353 RM
  // This is to remove any extra information (hexidecimal address) from the user's view
  wxString processedToolTip = istip;
  int leftQuoteLocation = processedToolTip.Find('\"');  // leftmost quote
  if (leftQuoteLocation != wxNOT_FOUND)
  {
    int rightQuoteLocation = processedToolTip.Find('\"', true); // rightmost quote
    
    if ((rightQuoteLocation != wxNOT_FOUND) && (rightQuoteLocation > leftQuoteLocation))
    {
      // Keep what's between the quotes
            processedToolTip = processedToolTip.SubString(leftQuoteLocation + 1, rightQuoteLocation - 1);
    }
  }

    set_debug_tip_str(processedToolTip);
    IdeStcView* view0 = (IdeStcView*)GetFirstView(); // get teh view
    if (view0)                                       // get a view
    {
        StcWindow* stc = view0->GetEditor();
        if (stc)
        {
            if (stc->CallTipActive()) // and check if there is a tipper, if so cancel it
            {
                view0->StopCalltipCountdown(); // 126103
                stc->CallTipCancel();
            }
            if (get_debug_position() > -1 && !processedToolTip.IsEmpty())
            {
                stc->CallTipShow(get_debug_position(), processedToolTip); // get the position
	      view0->StartCalltipCountdown(); // 126103
	    }
	}
    }
}

// debug doc cancel 
void IdeStcDocument::debug_tip_cancel()
{
    if (internal_debug() & DEBUGSTC_FUNC1)
        fprintf(stderr, "080 D::debug_tip_cancel() \n");
    if (internal_debug() & DEBUGSTC_FUNC2)
        fprintf(stderr, "IdeStcDocument::debug_tip_cancel()  %s\n",
                wxDateTime::UNow().Format("%H:%M:%S.%l").c_str());

    set_debug_tip_var(wxEmptyString);
    set_debug_tip_str(wxEmptyString);
    set_debug_position(-1);
    IdeStcView* view0 = (IdeStcView*)GetFirstView(); // get teh view
    if (view0)                                       // get a view
    {
        StcWindow* stc = view0->GetEditor();
        if (stc)
            if (stc->CallTipActive()) // and check if there is a tipper, if so cancel it
	  {
	    view0->StopCalltipCountdown(); // 126103
	    stc->CallTipCancel();
	  }
    }
}
 
int IdeStcDocument::internal_debug()  // are we adding assistive debugging?
{
  return m_internal_debug;
}

// 2012-04-18 MEM 142201 Added the detectedExternalMod so that this function can let the callers
// know that a window has been open. Added the allowRefresh so that the callers can tell this
// function whether functions that it calls can touch shared memory.
bool IdeStcDocument::DetectExternalModification(bool& detectedExternalMod, bool allowRefresh)
{
    bool bCanceled = false;
    if (m_documentFile.empty())
        return bCanceled;

    // 144532 vsargsya 2012-03-12 Return if the load_timeval is not vaild
    // which means that the new file is not saved yet
    if (!load_timeval.IsValid())
        return bCanceled;

    if (lastwrite_timeval > wxDateTime::Now())
        return bCanceled;

    wxWindow* pWindow = wxWindow::GetCapture();
    wxPoint pnt(::wxGetMousePosition());

    wxString title;
    wxString message;
    wxString action;

    wxFileName filename(m_documentFile);
    wxString strFileName = ::wxFileNameFromPath(m_documentFile);
    wxDateTime dtAccess;
    wxDateTime dtMod;
    wxDateTime dtCreate;
    bool bActionDflt = true;

    if (!filename.GetTimes(&dtAccess, &dtMod, &dtCreate))
    {
        Modify(true);

        // If we're not allowed to refresh then, assume that things are going
        // away. We CANNOT dip into shared memory at that point or the tool will
        // crash. 2012-04-17 MEM 142201
        if (allowRefresh && GetFirstView())
        {
            ((IdeStcView*)GetFirstView())->ChangeAuiBitmap(EwIconModified);
            UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_BRK_ANY);
        }
        title = "File removed externally";
        message = wxString::Format(wxT("%s has been removed by another program."
                                       "\nResave?"),
                                   strFileName.c_str());
        action = "Resave";
        bActionDflt = false;
        detectedExternalMod = true; // 2012-04-18 MEM 142201 we're opening a dialog

        DetectExtModifDlg dlg(GetDocumentWindow(), title, message, action, bActionDflt);

        // When the window is hidden but the user brings it forward by clicking on the tab,
        // the tab control grabs the mouse and clicking in the dialogs we're about to popup can't happen.
        // BUT, there were other issues that have not been logged which led me to comment out the following
        // mouse capture. BUT, that cause the tab control to grab the mouse which appears to the user
        // as a system hang because it's the grab of death. I've added this back in (2 places) but, wrapped in
        // checking for the pWindow (which might be the tab control) so we only do it under that case. 
        // MEM 155168 04/01/2015
		if (pWindow) 
        {
            dlg.CaptureMouse(); 
        }
        SharedMemory::reverse_lock reverseShmLock;
        int ret = dlg.ShowModal();
		if (pWindow) 
        {
            dlg.ReleaseMouse(); // MEM 155168 04/01/2015
        }
        if (wxID_OK == ret)
        {
            OnSaveDocument(m_documentFile);
            // If we're not allowed to refresh then, assume that things are going
            // away. We CANNOT dip into shared memory at that point or the tool will
            // crash. 2012-04-17 MEM 142201
            if (allowRefresh)
                UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_BRK_ANY);
        }
        else
        {
            lastwrite_timeval += wxDateSpan(1000);
            bCanceled = true;
        }
    }
    else
    {
        if (load_timeval >= dtMod || lastwrite_timeval >= dtMod)
            return bCanceled;

        if (IsModified())
        {
            title = "Warning!";
            message = wxString::Format(wxT("%s has been modified by another program."
                                           "\nSaving these changes will overwrite the file on disk."
                                           "\nOverwrite?"),
                                       strFileName.c_str());
            action = "Overwrite";
            bActionDflt = false;
        }
        else
        {
            title = "File modified externally";
            message = wxString::Format(wxT("%s has been modified by another program."
                                           "\nReplace?"),
                                       strFileName.c_str());
            action = "Replace";
        }
        //message = wxString::Format(wxT("Another application has modified the following file:\n\n%s\n\nDo you want to reload it?"), m_documentFile.c_str());
        detectedExternalMod = true; // 2012-04-18 MEM 142201 we're opening a dialog

        DetectExtModifDlg dlg(GetDocumentWindow(), title, message, action, bActionDflt);
		if (pWindow) 
        {
            dlg.CaptureMouse(); 
        }
        SharedMemory::reverse_lock reverseShmLock;
        int ret = dlg.ShowModal();
		if (pWindow) 
        {
            dlg.ReleaseMouse();
        }
        if (IsModified()) // Overwrite
        {
            if (wxID_OK == ret)
            {
                OnSaveDocument(m_documentFile);
                // If we're not allowed to refresh then, assume that things are going
                // away. We CANNOT dip into shared memory at that point or the tool will
                // crash. 2012-04-17 MEM 142201
                if (allowRefresh)
                    UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_BRK_ANY);
            }
            else
            {
                lastwrite_timeval = dtMod;
                bCanceled = true;
            }
        }
        else // Replace
        {
            if (wxID_OK == ret)
            {
                // If we're not allowed to refresh then, assume that things are going
                // away. We CANNOT dip into shared memory at that point or the tool will
                // crash. 2012-04-17 MEM 142201
                if (allowRefresh && GetFirstView())
                {
                    ((IdeStcView*)GetFirstView())->ChangeAuiBitmap(EwIconRegular);
                    OnOpenDocument(m_documentFile);
                }
            }
            else
            {
                // If we're not allowed to refresh then, assume that things are going
                // away. We CANNOT dip into shared memory at that point or the tool will
                // crash. 2012-04-17 MEM 142201
                if (allowRefresh && GetFirstView())
                {
                    // in this case, the user has already declined to save this or replace it.
                    // don't ask again on the way out.2012-04-17 MEM 142201
                    Modify(true);

                    ((IdeStcView*)GetFirstView())->ChangeAuiBitmap(EwIconModified);
                    UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_BRK_ANY);
                }
                lastwrite_timeval = dtMod;
                bCanceled = true;
            }
        }
    }
    if (pWindow && pWindow->IsKindOf(CLASSINFO(wxAuiTabCtrl)))
    {
        wxMouseEvent evt(wxEVT_LEFT_UP);
        evt.m_x = pnt.x;
        evt.m_y = pnt.y;
        pWindow->AddPendingEvent(evt);
    }
    return bCanceled;
}

bool IdeStcDocument::Close()
{
    // Added safety measures (SPR 167081)
    bool bClosed = false;
    IdeStcView* view    = (IdeStcView*)GetFirstView();

    if (view)
    {
        StcWindow* pStcWindow = view->GetEditor();
        if (pStcWindow)
        {
            int iMouseDwellTime = pStcWindow->GetMouseDwellTime();
            pStcWindow->SetMouseDwellTime(1000000000);

        	bClosed = ewDocument::Close();
            if (!bClosed)
        		pStcWindow->SetMouseDwellTime(iMouseDwellTime);

            pStcWindow->Close();
        }
    }
    return bClosed;
}

wxWindow* IdeStcDocument::GetDocumentWindow() const
{
    IdeStcView* view = (IdeStcView*)GetFirstView();
	if (view)
	  return view->GetEditor();
	else
	  return wxTheApp->GetTopWindow();
}

void IdeStcDocument::saveBreakpointRestoreData(ewDocManager* docMgr)
{
    if (!docMgr)
        return;

    IdeDebugDocument*    dbgDoc = (IdeDebugDocument*)docMgr->FindDocument("DebugService", ewDOCVIEW_SERVICE);
    debuggerBreakpoints* brkii  = (dbgDoc ? dbgDoc->GetBrkii() : 0);
    if (!brkii)
        return;

    brkii->clearRestoreData();
    dbgRestoreData& restoreData = brkii->getRestoreData();

    // build file name to stc doc map
    std::map<wxString, IdeStcDocument*> stcDocMap;
    for (auto node = docMgr->GetDocuments().GetFirst(); node; node = node->GetNext())
    {
        ewDocument* doc = (ewDocument*)node->GetData();
        if (!doc || !doc->IsKindOf(CLASSINFO(IdeStcDocument)))
            continue;

        IdeStcDocument* stc = dynamic_cast<IdeStcDocument*>(doc);
        if (stc)
            stcDocMap[wxFileNameFromPath(stc->GetFilename())] = stc;
    }

    // save current breakpoint data
    int numRows = brkii->NumRows(EVDB_VISIBLE);
    for (int row = 0; row < numRows; ++row)
    {
        const debuggerRowData* rowData = brkii->getVisibleRowData(row);
        if (!rowData)
            continue;

        // get marker's current line number
        int  line = rowData->getLineNumber();
        auto itr  = stcDocMap.find(rowData->getFile());
        if (itr != stcDocMap.end())
        {
            int curline = itr->second->getMarkerCurLine(line);
            if (curline != line)
            {
                restoreData.lineChanged = true;
                line = curline;
            }
        }

        // add to the restore data
        dbgRestoreRow data {rowData->getFile(), rowData->getFunc(), rowData->getCond(), line};
        if (rowData->getEnable())
            restoreData.enabled.emplace_back(std::move(data));
        else
            restoreData.disabled.emplace_back(std::move(data));
    }

    restoreData.maxHandle = brkii->getMaxHandle();
}

void IdeStcDocument::clearBreakpointRestoreData(ewDocManager* docMgr, debuggerBreakpoints* brkii)
{
    brkii->clearRestoreData();

    // clear breakpoint markers of each stc document
    for (auto node = docMgr->GetDocuments().GetFirst(); node; node = node->GetNext())
    {
        ewDocument* doc = (ewDocument*)node->GetData();
        if (!doc || !doc->IsKindOf(CLASSINFO(IdeStcDocument)))
            continue;

        IdeStcDocument* stc = dynamic_cast<IdeStcDocument*>(doc);
        if (stc)
            stc->m_breakpointMarkers.clear();
    }
}

int IdeStcDocument::getMarkerCurLine(int line) const
{
    auto itr = m_breakpointMarkers.find(line);
    if (itr != m_breakpointMarkers.end())
    {
        IdeStcView* view = (IdeStcView*)GetFirstView();
        StcWindow*  stc  = (view ? view->GetEditor() : 0);
        if (stc)
            return stc->MarkerLineFromHandle(itr->second.markerHandle) + 1;
    }
    return line;
}

int IdeStcDocument::getMarkerOrgLine(int line) const
{
    IdeStcView* view = (IdeStcView*)GetFirstView();
    StcWindow*  stc  = (view ? view->GetEditor() : 0);
    if (stc)
    {
        for (auto itr = m_breakpointMarkers.begin(); itr != m_breakpointMarkers.end(); ++itr)
        {
            int curline = stc->MarkerLineFromHandle(itr->second.markerHandle) + 1;
            if (curline == line)
                return itr->first;
        }
    }
    return -1;
}

const BreakpointMarker* IdeStcDocument::getBreakpointMarker(int line) const
{
    auto itr = m_breakpointMarkers.find(line);
    return (itr != m_breakpointMarkers.end() ? &itr->second : 0);
}

void IdeStcDocument::updateBreakpointMarkers(std::set<int>& lines, StcWindow* stc)
{
    if (lines.empty())
    {
        clear_markers();
        return;
    }

    // removed deleted breakpoints
    for (auto itr = m_breakpointMarkers.begin(); itr != m_breakpointMarkers.end();)
    {
        if (lines.find(itr->first) == lines.end())
        {
            if (stc)
            {
                int curline = stc->MarkerLineFromHandle(itr->second.markerHandle);
                stc->MarkerDelete(curline, itr->second.enabled ? BREAK_SET_ENABLE
                                                               : BREAK_SET_DISABLE);
            }
            itr = m_breakpointMarkers.erase(itr);
        }
        else
            ++itr;
    }
}

bool IdeStcDocument::isBlankLine(int line) const
{
    IdeStcView* view = (IdeStcView*)GetFirstView();
    StcWindow*  stc  = (view ? view->GetEditor() : 0);

    // check if line is empty or contains only whitespaces
    if (stc)
    {
        std::string str(stc->GetLine(line - 1).mb_str());
        return (str.find_first_not_of(" \t\n\r") == str.npos);
    }
    return false;
}

bool IdeStcDocument::ShouldIBeOpen()
{
  return  (    !stgcore::Encryption::IsProtectedProgram() 
            ||  stgcore::Encryption::IsRemoteDebug() 
            || !stgcore::Encryption::IsEncryptedFile(GetFilename().c_str())
          ); 
}

//SPR162794 Add Dialog

const long MoveExecPtrWarningDialog::ID_OKBTN = wxNewId();
const long MoveExecPtrWarningDialog::ID_CHKBOX = wxNewId();

BEGIN_EVENT_TABLE(MoveExecPtrWarningDialog, wxDialog)
EVT_BUTTON(ID_OKBTN, MoveExecPtrWarningDialog::OnOK)
    EVT_CLOSE(MoveExecPtrWarningDialog::OnCancel)
    EVT_CHECKBOX(ID_CHKBOX, MoveExecPtrWarningDialog::OnChkBox)
END_EVENT_TABLE()

MoveExecPtrWarningDialog::MoveExecPtrWarningDialog(wxWindow* parent)
    : wxDialog(parent, -1, _("Warning"), wxDefaultPosition, wxSize(250, 230))
    , nChkBox(false)
{
    wxBoxSizer* BoxSizer2;
    wxBoxSizer* BoxSizer1;
    wxBoxSizer* BoxSizer3;
    wxBoxSizer* BoxSizer4;

    BoxSizer1 = new wxBoxSizer(wxVERTICAL);
    BoxSizer3 = new wxBoxSizer(wxHORIZONTAL);
    BoxSizer4 = new wxBoxSizer(wxHORIZONTAL);
    StaticText1 = new wxStaticText(this, wxID_ANY, _("Moving the execution pointer may cause adverse effects. Use at your own risk."), wxDefaultPosition, wxDefaultSize, 0, _T("ID_STATICTEXT1"));
    BoxSizer3->Add(StaticText1, 0, +wxALL | wxALIGN_CENTER_HORIZONTAL | wxALIGN_CENTER_VERTICAL, 5);
    BoxSizer1->Add(BoxSizer3, 0, wxALIGN_LEFT, 5);
    ChkBox = new wxCheckBox(this, ID_CHKBOX, wxT("Don't ask again"), wxDefaultPosition, wxDefaultSize);
    BoxSizer4->Add(ChkBox, 1, wxALIGN_CENTER, 5);
    BoxSizer1->Add(BoxSizer4, 0, wxALIGN_CENTER, 5);
    BoxSizer2 = new wxBoxSizer(wxHORIZONTAL);
    CancelBtn = new wxButton(this, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0, wxDefaultValidator, _T("wxID_CANCEL"));
    BoxSizer2->Add(CancelBtn, 1, +wxALL | wxALIGN_CENTER_HORIZONTAL | wxALIGN_CENTER_VERTICAL, 5);
    BoxSizer2->Add(-1, -1, 1, +wxALL | wxALIGN_CENTER_HORIZONTAL | wxALIGN_CENTER_VERTICAL, 5);
    OKBtn = new wxButton(this, ID_OKBTN, _("OK"), wxDefaultPosition, wxDefaultSize, 0, wxDefaultValidator, _T("ID_BUTTON2"));
    BoxSizer2->Add(OKBtn, 1, +wxALL | wxALIGN_CENTER_HORIZONTAL | wxALIGN_CENTER_VERTICAL, 5);
    BoxSizer1->Add(BoxSizer2, 0, +wxALL | wxALIGN_CENTER_HORIZONTAL | wxALIGN_CENTER_VERTICAL, 5);
    SetSizer(BoxSizer1);
    BoxSizer1->Fit(this);
    BoxSizer1->SetSizeHints(this);
}

MoveExecPtrWarningDialog::~MoveExecPtrWarningDialog()
{
}
void MoveExecPtrWarningDialog::OnCancel(wxCloseEvent& evt)
{
    SetReturnCode(wxID_CANCEL);
    EndModal(wxID_CANCEL);
}
void MoveExecPtrWarningDialog::OnOK(wxCommandEvent& evt)
{
    SetReturnCode(wxID_OK);
    EndModal(wxID_OK);
}

void MoveExecPtrWarningDialog::OnChkBox(wxCommandEvent& event)
{
    nChkBox = ChkBox->GetValue();
}

bool MoveExecPtrWarningDialog::IsChecked()
{
    return nChkBox;
}
