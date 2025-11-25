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

#ifndef IDEOUTLINEEDITOR_H
#include "IdeOutlineEditor.h"
#endif

#ifndef IDEAPPLICATION_H
#include "IdeApplication.h"
#endif

#ifndef OUTLINECONFIG_H
#endif

#ifndef IDEFRAME_H
#endif

#ifndef IDEDEBUGSERVICE_H
#endif

#ifndef IDEDOCUMENTDISPLAY_H
#include "IdeDocumentDisplay.h"
#endif

#include <wx/button.h>
#include <wx/numdlg.h>
#include <wx/tokenzr.h>
#include <wx/clipbrd.h>

#ifndef FILEDATAH
#include <Filedata.h>
#endif

#include <wx/dataobj.h>
#include <wx/stopwatch.h>

#include <wx/regex.h>

#ifndef   _WX_FILENAME_H_
#include "wx/filename.h"
#endif
#ifndef _WX_DATETIME_H
#include <wx/datetime.h>
#endif

#include <SupportDlogs.h>
#include "LSPGuiImpl.h"
#include "AppLibData.h"
#include <iterator>

using namespace stgcore;

extern wxString OUTLINE_LIST_DOUBLE_CLICK_PROMPT;
extern wxString OUTLINE_DOT_MESSAGE;

IMPLEMENT_DYNAMIC_CLASS(IdeOutlineView, ewView)
BEGIN_EVENT_TABLE			( StcOutlineWindow, wxStyledTextCtrl )
	EVT_SET_FOCUS			( StcOutlineWindow::OnFocusWindow)  // who has the focus?
	EVT_KILL_FOCUS			( StcOutlineWindow::OnFocusWindow)  // who has the focus?
	EVT_KEY_DOWN			( StcOutlineWindow::OnKeyDown)
	EVT_KEY_UP				( StcOutlineWindow::OnKeyUp)
	EVT_STC_CHARADDED		( wxID_ANY, StcOutlineWindow::OnCharAdded)
	EVT_STC_UPDATEUI		( wxID_ANY, StcOutlineWindow::OnUpdateUI)
	//  need a dwellaphore to do a dwell+tooltip implementation
	// EVT_STC_CHANGE			( wxID_ANY, StcOutlineWindow::OnChange)  // was setting the stc state to changed, grrrr
	EVT_STC_MODIFIED			( wxID_ANY, StcOutlineWindow::OnChange)
	EVT_STC_URIDROPPED		( wxID_ANY, StcOutlineWindow::OnUriDrop)
	EVT_STC_DO_DROP			( wxID_ANY, StcOutlineWindow::OnDoDrop)
	EVT_STC_ROMODIFYATTEMPT	( wxID_ANY, StcOutlineWindow::OnModifyRo)
	EVT_MOUSE_EVENTS		( StcOutlineWindow::OnMouse ) 
	EVT_MOUSEWHEEL			( StcOutlineWindow::OnMouseWheel) 
	EVT_CONTEXT_MENU		( StcOutlineWindow::OnContextMenu)
	EVT_MENU_RANGE			( FUNC_BEGIN_MENU_ID, FUNC_END_MENU_ID, StcOutlineWindow::OnSubmenu ) //125933  
	EVT_MENU_RANGE			( IDE_STC_PLOT_LINE, IDE_STC_PLOT_LAST, StcOutlineWindow::OnSubmenu ) // 133179
	EVT_MENU_RANGE			( IDE_STC_FOLD_ALL, IDE_STC_EXPAND_TOP_ONLY, StcOutlineWindow::OnSubmenu ) // 136539
	EVT_MENU_RANGE			( GOTO_FUNC, GOTO_INCLUDE, StcOutlineWindow::OnSubmenu ) 
	EVT_MENU_RANGE			( UNDO_MENU_ID, SELECTALL_MENU_ID, StcOutlineWindow::OnSubmenu ) 
	EVT_COMMAND             ( wxID_ANY, wxEVT_COMMAND_TEXT_UPDATED, StcOutlineWindow::OnCommand)
	EVT_MENU				( IDE_STC_ADD_PLOT, StcOutlineWindow::OnSubmenu )
	EVT_MENU				( IDE_STC_ADD_TEXT, StcOutlineWindow::OnSubmenu )
	EVT_MENU				( HOME_MENU_ID, StcOutlineWindow::OnSubmenu ) //125933  
	EVT_MENU				( IDE_STC_INDENT_MORE, StcOutlineWindow::OnSubmenu ) //136975
	EVT_MENU				( IDE_STC_INDENT_LESS, StcOutlineWindow::OnSubmenu ) //136975
	EVT_MIDDLE_UP			( StcOutlineWindow::OnMouseMiddleUp ) //137694 m2 paster
	EVT_SCROLLWIN			( StcOutlineWindow::OnWindowScroll ) //135807
END_EVENT_TABLE ()


// is the string (from the clipboard ) a rectangular 
// selection (RS) by counting the chars between the newlines
// hmmm this will/may break if there are lines that are shorter.
extern bool isStringRS ( const wxString &str, int *numlines, int *numcols );
extern bool getRSLine ( const wxString &str, int linenum, wxString &linestr );

wxString getLoadFromPath( UTL_ImmediateMode * im ) 
{
  if(!UnisonCanAccessSharedMemory())
  {
    IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
    if (frame)frame->SetStatusText(_T(AtSrcBrkptString(ASB_USER)));
    else wxLogMessage(wxT(AtSrcBrkptString(ASB_DEBUG)));
    return wxEmptyString;
  }
  
   SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
   if ( tryShmLock ) // is the semaphore avaliable?
   {
     wxString from = im ? im->getLoadFromFile() : wxEmptyString;
  
     if(!from.IsEmpty() )
     {
       from = ::wxPathOnly(from.c_str());
     }
     return from;
   }
   return wxEmptyString;
}

/// Convert the path to ve relative to the im's UNA/UNO file's path
/// path is assumed to be the path NOT a fullfilename
wxString MakeRelativeToLoadFile( UTL_ImmediateMode * im, const wxString& path)
{
  wxString result = path;
  if(im)
  {
   wxString loadFromPath = getLoadFromPath( im );

   EV_RefString to = resolvingPath( loadFromPath.c_str(), path.c_str());
   result = to.getSafeString();
  }

  return result;
}

/// Expand the given path using the loadFromPath (that is the im's UNA/UNO file's path)
wxString MakeExpandedFromLoadFile( UTL_ImmediateMode * im, const wxString& path)
{
  wxString result = path;
  if(im)
  {
   wxString loadFromPath = getLoadFromPath( im );
   EV_RefString to = expandingPath( path.c_str(),loadFromPath.c_str() );
   result = to.getSafeString();
  }

  return result;
}

/// Although wx provides some nice conversion methods, they interpret "." as current 
/// working directory. So, we'll use the enVision ones for now.
/// the wxFilename stuff assumes that directories are represented with a trailing '/'
/// calling functions should be sure to append one if not there
wxString ConvertFilePath(UTL_ImmediateMode * im,const wxString& originalString, bool convertToRelative)
{
  wxFileName filename = originalString;
  wxString convertedString = originalString;
  bool isFile = !filename.IsDir(); // Carefull: if this doesn't end in a '/', then it is considered a file!

  wxString path = isFile ? ::wxPathOnly(originalString) : originalString;
  if(convertToRelative)
  {
    convertedString = MakeRelativeToLoadFile(im, path);
    // if 2 strings are equal then MakeRelativeToLoadFile return empty string which need to be translated to "."
    if(convertedString == "")
        convertedString = ".";
  }
  else
  {
    convertedString = MakeExpandedFromLoadFile(im, path);
  }

  // recombine the converted path with the filename is this was a file
  if (isFile && !convertedString.IsEmpty())
  {
    if (convertedString.Last() != '/')
    {
      convertedString += "/";
    }
    convertedString += filename.GetFullName(); // put the filename back on
  }
  return convertedString;
}


namespace
{
	const int OutlineFoldingMarkerArray[][N_FOLDER_STATES] = {
		{wxSTC_MARKNUM_FOLDEROPEN, wxSTC_MARKNUM_FOLDER,  wxSTC_MARKNUM_FOLDERSUB, wxSTC_MARKNUM_FOLDERTAIL, wxSTC_MARKNUM_FOLDEREND,        wxSTC_MARKNUM_FOLDEROPENMID,     wxSTC_MARKNUM_FOLDERMIDTAIL},
		{wxSTC_MARK_ARROWDOWN,     wxSTC_MARK_ARROW,      wxSTC_MARK_EMPTY,        wxSTC_MARK_EMPTY,         wxSTC_MARK_EMPTY,               wxSTC_MARK_EMPTY,                wxSTC_MARK_EMPTY},
		{wxSTC_MARK_MINUS,         wxSTC_MARK_PLUS,       wxSTC_MARK_EMPTY,        wxSTC_MARK_EMPTY,         wxSTC_MARK_EMPTY,               wxSTC_MARK_EMPTY,                wxSTC_MARK_EMPTY},
		{wxSTC_MARK_CIRCLEMINUS,   wxSTC_MARK_CIRCLEPLUS, wxSTC_MARK_VLINE,        wxSTC_MARK_LCORNERCURVE,  wxSTC_MARK_CIRCLEPLUSCONNECTED, wxSTC_MARK_CIRCLEMINUSCONNECTED, wxSTC_MARK_TCORNERCURVE},
		{wxSTC_MARK_BOXMINUS,      wxSTC_MARK_BOXPLUS,    wxSTC_MARK_VLINE,        wxSTC_MARK_LCORNER,       wxSTC_MARK_BOXPLUSCONNECTED,    wxSTC_MARK_BOXMINUSCONNECTED,    wxSTC_MARK_TCORNER}
	};
	const wxColour OutlineBraceHilightColor = wxColor(0xff,0xcc,0x00);
	const wxColour OutlineBadBraceHilightColor  = wxColor(0xff,0x33,0x33);
	const wxString OutlineLineNumberColorStr = wxT("#f2f4ff"); // very light blue
	const wxColour OutlineLightCursorColor = wxColor(0xCC,0xCC,0xCC);; // very light gray
	const wxColour OutlineDarkCursorColor  = wxColor(0,0,0);; // black
}

StcOutlineWindow::StcOutlineWindow(ewView *vv, 
		wxWindow *frameTab, 
		const wxPoint& pos, 
		const wxSize& size, 
		signed int style )
: wxStyledTextCtrl ( frameTab, wxID_ANY, pos, size, style ),
	m_view (vv),
	m_context_line (-2),
	m_context_pos (0),
	m_brace(false),
	m_fold(false),
	m_popupmenu(false),
	m_type_ahead_delay(500),
	m_highlight_delay(600),  // Set highlight delay - for element matching highlighter 135807
	m_match_word(),
	m_highlight_enable(false),
	m_highlight_match(false),
	m_match_count_displayed(false),
	m_mousewheel_lines(4),
	m_highlightTimer(this, IDE_HIGHLIGHTTIMER),
	m_typeAheadTimer(this, IDE_TYPEAHEADTIMER),
	m_mouse_down(false),   // variable that keeps track of the mouse down state
	m_clipboard_cleared(true),  //(131329)  variable that keeps track of the clipboard
	m_prev_lines(-1),   //  Keep track of the number of lines
	m_m2Timer(this, -1), ///< Timer to block m2 scroll+paste 137694
	m2_paste_mode(0),
	m_paste_holdoff(0),  ///< mode, holdoff for m2 paste 137694  
	m_hyperlink_enabled(false),
	m_hyperlink_clicked(false),
	m_hyperlink_word_start(-1),
	m_ttipTimer(this, -2),
	m_ttip_move_radius(8), // mouse vibration radius
	m_ttip_exit_point(-1,-1),
	m_ttip_exit_word_start(-1),
	m_ttip_once_hidden(false),
	lspManager(this),
    lspOptions(lspManager.lspOptions)
{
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
	SetLayoutCache (wxSTC_CACHE_PAGE);

	// 'D' 	CTRL 				LINEDUPLICATE
	// 'L' 	CTRL 				LINECUT
	// 'L' 	CTRL+SHIFT 		LINEDELETE
	// 'T' 	CTRL 				LINETRANSPOSE
	// 'T' 	CTRL+SHIFT 		LINECOPY
	// 'U' 	CTRL 				LOWERCASE
	// 'U' 	CTRL 				UPPERCASE
	// Note: The entries 'D', 'L', 'T', 'U' seldom fits anyones need, so simply 
	// remove them with CmdKeyClear if you don't need them.
	CmdKeyClear ('D',  wxSTC_SCMOD_CTRL );
	CmdKeyClear ('L',  wxSTC_SCMOD_CTRL );
	CmdKeyClear ('L',  wxSTC_SCMOD_CTRL | wxSTC_SCMOD_SHIFT );
	CmdKeyClear ('T',  wxSTC_SCMOD_CTRL );
	CmdKeyClear ('T',  wxSTC_SCMOD_CTRL | wxSTC_SCMOD_SHIFT);
	CmdKeyClear ('U',  wxSTC_SCMOD_CTRL );

	/// clear out all style information... 
	StyleClearAll();

	SetLexer (wxSTC_LEX_NULL); // dont hardcode to c++
	// Clicking the right button on the mouse pops up a short default editing menu. 
	// This may be turned off with UsePopUp (false). If you turn it off, context menu 
	// commands will not be handled by Scintilla, so the parent of the Scintilla window 
	// will have the opportunity to handle it. 
	UsePopUp (false);

	// to detect when the doc is modified
	SetModEventMask ( wxSTC_MOD_INSERTTEXT | wxSTC_MOD_DELETETEXT );


	Colourise(0, -1);

	//This removes markers of the given number from all lines.
	//If markerNumber is -1, it deletes all markers from all lines.  

	SetMarginType ( M_LINENUM, wxSTC_MARGIN_NUMBER ); // By convention, margin 0 is used for line numbers 
	SetMarginType ( M_BRKPTS, wxSTC_MARGIN_SYMBOL ); // and the next two are used for symbols
	SetMarginType ( M_FOLD, wxSTC_MARGIN_SYMBOL ); //125664 and the next two are used for symbols

	//Line number margins widths should take into account the number of lines in the 
	// document and the line number style. You could use something like 
	// TextWidth (wxSCI_STYLE_LINENUMBER, "_99999") to get a suitable width.
	SetMarginWidth ( M_LINENUM, 0 ); // turn off line numbers  
	SetMarginWidth ( M_BRKPTS, 22 ); // turn on breakpoint/compile markers
	if (m_fold)
		SetMarginWidth  (M_FOLD, M_FOLD_WIDTH); //125664 fold pixmap widths  136539 changed to 14px
	else
		SetMarginWidth  (M_FOLD, 0); //125664 fold pixmap widths

	SetMarginMask (M_LINENUM, 0); // turn off markers for line nums???
	SetMarginMask (M_BRKPTS, ~wxSTC_MASK_FOLDERS); // 0xFF); //0x7 ); // turn on the first 8 markers
	SetMarginMask( M_FOLD, wxSTC_MASK_FOLDERS);  //125664 fold pixmap widths

	SetMarginSensitive(M_LINENUM, false); // don't mouse in line numbers
	SetMarginSensitive(M_BRKPTS, true); // allow mouse clicks in markers for files which can allow breakpoints
	if (m_fold)
	{
		SetMarginSensitive(M_FOLD, true); //125664 fold pixmap widths
		SetFoldFlags (wxSTC_FOLDFLAG_LINEAFTER_CONTRACTED); //136539
	}
	else
		SetMarginSensitive(M_FOLD, false); //125664 fold pixmap widths

	// Set linenumber margin area color -- (135062)
	StyleSetBackground(wxSTC_STYLE_LINENUMBER, OutlineLineNumberColorStr ); // very light blue

	// Connect highlight delay timer 135807
	Connect( IDE_HIGHLIGHTTIMER, wxEVT_TIMER, wxTimerEventHandler(StcOutlineWindow::OnTimerHighlight), NULL, this );

	// Connect type-ahead delay timer 135509
	Connect( IDE_TYPEAHEADTIMER, wxEVT_TIMER, wxTimerEventHandler(StcOutlineWindow::OnTimerTypeAhead), NULL, this );
    Connect(IDE_UPDATENOTIFICATIONTIMER, wxEVT_TIMER, wxTimerEventHandler(StcOutlineWindow::OnUpdateNotification), NULL, this);

	Connect( m_m2Timer.GetId(), wxEVT_TIMER, wxTimerEventHandler(StcOutlineWindow::OnM2ScrollPaste), NULL, this );

	Connect( m_ttipTimer.GetId(), wxEVT_TIMER, wxTimerEventHandler(StcOutlineWindow::OnToolTipTimer), NULL, this );

	// Set smart highlight indicator (roundbox overrides the T-shape indicator) 135807
	IndicatorSetStyle(1, wxSTC_INDIC_ROUNDBOX);

	IndicatorSetStyle(0, wxSTC_INDIC_ROUNDBOX);//AA.
	IndicatorSetForeground(0, wxColour("BLUE VIOLET")); //AA.//"SKY BLUE"//"CADET BLUE" //BLUE VIOLET//"LIGHT BLUE"

	// Set other indicator colors 135807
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
void StcOutlineWindow::ApplyConfig()
{
	IdeOutlineDocument* docx = GetStcDocument();

	if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
		fprintf (stderr, "001 S::ApplyConfig() \n" ); 
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC2 )
		fprintf (stderr, "StcOutlineWindow::ApplyConfig() %s \n", wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() ); 

	// get settings from config 
	IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
	if( frame)
	{
		int fontsize = frame->GetSettings()->GetLong("/TextEditor/FontSize");
		wxString fontname = frame->GetSettings()->GetString("/TextEditor/FontName");
		// is this risky doing this here?
		for(int ii = wxSTC_C_DEFAULT; ii <= wxSTC_C_GLOBALCLASS; ++ii)
		{
			StyleSetFaceName(ii, fontname ); // "mono", "Arial" 
			StyleSetSize(ii, fontsize );
		}

		StyleSetFaceName(wxSTC_STYLE_BRACELIGHT, fontname ); // "mono", "Arial" 
		StyleSetSize(wxSTC_STYLE_BRACELIGHT, fontsize );

		StyleSetFaceName(wxSTC_STYLE_BRACEBAD, fontname ); // "mono", "Arial" 
		StyleSetSize(wxSTC_STYLE_BRACEBAD, fontsize );

		StyleSetFaceName(wxSTC_STYLE_BRACELIGHT, fontname ); // "mono", "Arial" 
		StyleSetSize(wxSTC_STYLE_BRACELIGHT, fontsize );

		// turn on droning ... err I mean dwelling
		SetMouseDwellTime( frame->GetSettings()->GetLong("/TextEditor/DwellTime")); // 1275 milliseconds

		// Get type-ahead help delay - default 500ms 135509
		m_type_ahead_delay = frame->GetSettings()->GetLong("/TextEditor/TypeAheadDelay");

		// Sets the line ending mode for the active Document to the integer value eolMode. It is 
		// important to realize that this is NOT a global setting, but is done on a 
		// document-by-document basis. 

		if( frame->GetSettings()->GetBool( "/TextEditor/LineNumbers")){
			// Set linenumber margin width based on linecount (135062)
			// Add one char to linecount width to be safe
			int num_lines = GetLineCount();
			int width = TextWidth(wxSTC_STYLE_LINENUMBER,wxString::Format("_%d", num_lines));
			SetMarginWidth(M_LINENUM, width);
		}
		else SetMarginWidth ( M_LINENUM, 0 );

		SetIndent( frame->GetSettings()->GetLong("/TextEditor/IndentWidth")); 
		SetTabWidth( frame->GetSettings()->GetLong("/TextEditor/TabWidth")); 

		if( frame->GetSettings()->GetBool( "/TextEditor/UseTabs")) // 
		{
			SetUseTabs(true); 
			SetTabIndents(1); 
		}
		else
		{
			SetUseTabs(false); 
			SetTabIndents(0); 
		}
		SetViewEOL( frame->GetSettings()->GetBool( "/TextEditor/EOLVisible") );
		SetViewWhiteSpace (frame->GetSettings()->GetBool( "/TextEditor/WSVisible") );
		if( frame->GetSettings()->GetBool( "/TextEditor/WordWrap") )
			SetWrapMode(1);
		else SetWrapMode(0);

		wxString colorString = frame->GetSettings()->GetColorString("/TextEditor/TooltipBackground[COLOR]");
		wxColour bgColor = wxTheColourDatabase->Find(colorString);
		if(!bgColor.Ok())
		{
			bgColor.Set(colorString);
		}
		CallTipSetBackground (bgColor);

		colorString = frame->GetSettings()->GetColorString("/TextEditor/TooltipForeground[COLOR]");
		wxColour fgColor = wxTheColourDatabase->Find(colorString);
		if(!fgColor.Ok())
		{
			fgColor.Set(colorString);
		}
		CallTipSetForeground (fgColor); 

		m_fold = frame->GetSettings()->GetBool( "/TextEditor/EnableCodeFolding"); // 125664
		if (m_fold)
		{
			SetMarginWidth  (M_FOLD, M_FOLD_WIDTH); //125664 fold pixmap widths
			SetMarginSensitive(M_FOLD, true); //125664 fold pixmap widths
			SetFoldFlags (wxSTC_FOLDFLAG_LINEAFTER_CONTRACTED); // 136539
		}
		else
		{
			SetMarginWidth  (M_FOLD, 0); //125664 fold pixmap widths
			SetMarginSensitive(M_FOLD, false); //125664 fold pixmap widths
		}

		m_brace = frame->GetSettings()->GetBool( "/TextEditor/BraceMatch"); // 125664

		//Enable highlighting of matching elements 135807
		m_highlight_enable = frame->GetSettings()->GetBool("/TextEditor/HighlightMatchingElements");

		// Get smart highlight indicator color 135807
		wxString colorStr = frame->GetSettings()->GetColorString("/TextEditor/HighlightMatchColor[COLOR]");
		wxColour useColor = wxTheColourDatabase->Find(colorStr);
		if( !useColor.Ok()) useColor.Set(colorStr);
		IndicatorSetForeground(1, useColor); // Dark Blue (30% alpha)

		// Get number of lines to scroll with the mousewheel 135807
		m_mousewheel_lines = frame->GetSettings()->GetLong("/TextEditor/MouseWheelLines" );

		// Get folding style from user.  Make sure it's valid.  136539
		signed int fold_style = frame->GetSettings()->GetLong("/TextEditor/FoldingStyle");
		if (fold_style < 1) fold_style = 1;
		if (fold_style > N_FOLDING_STYLES) fold_style = N_FOLDING_STYLES;
		for (int i=0; i<N_FOLDER_STATES; i++) {
			MarkerDefine (OutlineFoldingMarkerArray[0][i], OutlineFoldingMarkerArray[fold_style][i], wxT("WHITE"), wxT("BLACK"));
		}

		m2_paste_mode = frame->GetSettings()->GetLong("/TextEditor/M2PasteMode" );

		// Get cursor line background color preferences
		SetCaretLineVisible(frame->GetSettings()->GetBool("/TextEditor/EnableCursorLine"));     // Enable or Disable
		colorStr = frame->GetSettings()->GetColorString("/TextEditor/CursorLineColor[COLOR]");  // Color
		useColor = wxTheColourDatabase->Find(colorStr);
		if( !useColor.Ok()) useColor.Set(colorStr);
		SetCaretLineBackground(useColor);
		signed int cursor_line_alpha = frame->GetSettings()->GetLong("/TextEditor/CursorLineAlpha");  // Alpha
		if (cursor_line_alpha > 255) cursor_line_alpha = 255;
		if (cursor_line_alpha < 0)   cursor_line_alpha = 0;
		SetCaretLineBackAlpha (cursor_line_alpha);

		// Force a redraw of the entire STC to update style changes  136539
		Colourise(0, -1);

		// Guided Programming Options
		ewView *viewx = GetView();
		lspManager.ReadConfig(frame, viewx);
	}
}


/** SetupCMode() is the function to call when the file is determined to be a c source code or
  header file, it enables all the goodies like syntax hilighting, autocompletion, calltips, tagging
 */
void StcOutlineWindow::SetStcBackgroundColor(wxColour useColor)
{
	IdeOutlineDocument* docx = GetStcDocument();
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
		fprintf (stderr, "002 S::SetStcBackgroundColor()\n" ); 
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC2 )
		fprintf (stderr, "StcOutlineWindow::SetStcBackgroundColor() %s\n", wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() ); 


	//StyleClearAll();

	StyleSetBackground(wxSTC_STYLE_DEFAULT, useColor);
	StyleSetBackground(wxSTC_C_DEFAULT, useColor);

	StyleSetBackground(wxSTC_C_COMMENT,useColor);

	StyleSetBackground(wxSTC_C_COMMENTLINE, useColor );

	StyleSetBackground(wxSTC_C_COMMENTDOC, useColor );

	StyleSetBackground(wxSTC_C_NUMBER, useColor );

	StyleSetBackground(wxSTC_C_WORD, useColor );

	StyleSetBackground(wxSTC_C_STRING, useColor );

	StyleSetBackground(wxSTC_C_CHARACTER, useColor );

	StyleSetBackground(wxSTC_C_UUID, useColor );

	StyleSetBackground(wxSTC_C_PREPROCESSOR, useColor );

	StyleSetBackground(wxSTC_C_OPERATOR, useColor );

	StyleSetBackground(wxSTC_C_IDENTIFIER, useColor );

	StyleSetBackground(wxSTC_C_STRINGEOL, useColor );

	StyleSetBackground(wxSTC_C_VERBATIM, useColor );

	StyleSetBackground(wxSTC_C_REGEX, useColor );

	StyleSetBackground(wxSTC_C_COMMENTLINEDOC, useColor );

	StyleSetBackground(wxSTC_C_WORD2, useColor );

	StyleSetBackground(wxSTC_C_COMMENTDOCKEYWORD, useColor );

	StyleSetBackground(wxSTC_C_COMMENTDOCKEYWORDERROR, useColor );

	StyleSetBackground(wxSTC_C_GLOBALCLASS, useColor );

	// make sure the defaults are as hardcoded.
	StyleSetBackground(wxSTC_STYLE_BRACELIGHT, OutlineBraceHilightColor); // brace highlight
	StyleSetBackground(wxSTC_STYLE_BRACEBAD, OutlineBadBraceHilightColor); // brace bad highlight

}
void StcOutlineWindow::SetupCMode()
{
	IdeOutlineDocument* docx = GetStcDocument();
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
		fprintf (stderr, "003 S::SetupCMode() %s\n", wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() ); 
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC2 )
		fprintf (stderr, "StcOutlineWindow::SetupCMode() %s\n", wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() ); 

	SetLexer (wxSTC_LEX_CPP); // hardcode to c++

	/// TODO: StcOutlineWindow::SetupCMode need to add these colors to config preferences and then
	/// move the setting to the ApplyConfig. Did it in 125804.
	IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);

	// we need to do the background color first, so the rest of the changes dont
	// change the background color value 
	wxString colorStr = frame->GetSettings()->GetColorString("/TextEditor/BackgroundColor[COLOR]");
	wxColour useColor = wxTheColourDatabase->Find(colorStr);
	if( !useColor.Ok()) useColor.Set(colorStr);
	SetStcBackgroundColor(useColor);

	// Make sure the cursor color is easily visible against the 
	// STC background color.  If the STC BG is darker than ~medium gray, 
	// then set a light colored cursor.  137068
	if (((int)useColor.Blue() + (int)useColor.Green() + (int)useColor.Red()) < 350)
		SetCaretForeground(OutlineLightCursorColor);
	else
		SetCaretForeground(OutlineDarkCursorColor);

	colorStr = frame->GetSettings()->GetColorString("/TextEditor/SyntaxHilight/DefaultColor[COLOR]");
	useColor = wxTheColourDatabase->Find(colorStr);
	if( !useColor.Ok()) useColor.Set(colorStr);
	StyleSetForeground(wxSTC_C_DEFAULT, useColor);

	colorStr = frame->GetSettings()->GetColorString( "/TextEditor/SyntaxHilight/CommentColor[COLOR]");
	useColor = wxTheColourDatabase->Find(colorStr);
	if( !useColor.Ok()) useColor.Set(colorStr);
	StyleSetForeground(wxSTC_C_COMMENT,useColor);

	colorStr = frame->GetSettings()->GetColorString("/TextEditor/SyntaxHilight/CommentLineColor[COLOR]");
	useColor = wxTheColourDatabase->Find(colorStr);
	if( !useColor.Ok()) useColor.Set(colorStr);
	StyleSetForeground(wxSTC_C_COMMENTLINE, useColor );

	colorStr = frame->GetSettings()->GetColorString("/TextEditor/SyntaxHilight/CommentDocColor[COLOR]");
	useColor = wxTheColourDatabase->Find(colorStr);
	if( !useColor.Ok()) useColor.Set(colorStr);
	StyleSetForeground(wxSTC_C_COMMENTDOC, useColor ); 

	colorStr = frame->GetSettings()->GetColorString("/TextEditor/SyntaxHilight/NumberColor[COLOR]");
	useColor = wxTheColourDatabase->Find(colorStr);
	if( !useColor.Ok()) useColor.Set(colorStr);
	StyleSetForeground(wxSTC_C_NUMBER, useColor ); 

	colorStr = frame->GetSettings()->GetColorString("/TextEditor/SyntaxHilight/WordColor[COLOR]");
	useColor = wxTheColourDatabase->Find(colorStr);
	if( !useColor.Ok()) useColor.Set(colorStr);
	StyleSetForeground(wxSTC_C_WORD, useColor ); 

	colorStr = frame->GetSettings()->GetColorString("/TextEditor/SyntaxHilight/StringColor[COLOR]");
	useColor = wxTheColourDatabase->Find(colorStr);
	if( !useColor.Ok()) useColor.Set(colorStr);
	StyleSetForeground(wxSTC_C_STRING, useColor );  

	colorStr = frame->GetSettings()->GetColorString("/TextEditor/SyntaxHilight/CharacterColor[COLOR]");
	useColor = wxTheColourDatabase->Find(colorStr);
	if( !useColor.Ok()) useColor.Set(colorStr);
	StyleSetForeground(wxSTC_C_CHARACTER, useColor );  

	colorStr = frame->GetSettings()->GetColorString("/TextEditor/SyntaxHilight/UuidColor[COLOR]");
	useColor = wxTheColourDatabase->Find(colorStr);
	if( !useColor.Ok()) useColor.Set(colorStr);
	StyleSetForeground(wxSTC_C_UUID, useColor ); 

	colorStr = frame->GetSettings()->GetColorString("/TextEditor/SyntaxHilight/PreprocessorColor[COLOR]");
	useColor = wxTheColourDatabase->Find(colorStr);
	if( !useColor.Ok()) useColor.Set(colorStr);
	StyleSetForeground(wxSTC_C_PREPROCESSOR, useColor ); 

	colorStr = frame->GetSettings()->GetColorString("/TextEditor/SyntaxHilight/OperatorColor[COLOR]");
	useColor = wxTheColourDatabase->Find(colorStr);
	if( !useColor.Ok()) useColor.Set(colorStr);
	StyleSetForeground(wxSTC_C_OPERATOR, useColor );  

	colorStr = frame->GetSettings()->GetColorString("/TextEditor/SyntaxHilight/IdentifierColor[COLOR]");
	useColor = wxTheColourDatabase->Find(colorStr);
	if( !useColor.Ok()) useColor.Set(colorStr);
	StyleSetForeground(wxSTC_C_IDENTIFIER, useColor ); 

	colorStr = frame->GetSettings()->GetColorString("/TextEditor/SyntaxHilight/StringEOLColor[COLOR]");
	useColor = wxTheColourDatabase->Find(colorStr);
	if( !useColor.Ok()) useColor.Set(colorStr);
	StyleSetForeground(wxSTC_C_STRINGEOL, useColor ); 

	colorStr = frame->GetSettings()->GetColorString("/TextEditor/SyntaxHilight/VerbatimColor[COLOR]");
	useColor = wxTheColourDatabase->Find(colorStr);
	if( !useColor.Ok()) useColor.Set(colorStr);
	StyleSetForeground(wxSTC_C_VERBATIM, useColor ); 

	colorStr = frame->GetSettings()->GetColorString("/TextEditor/SyntaxHilight/RegexColor[COLOR]");
	useColor = wxTheColourDatabase->Find(colorStr);
	if( !useColor.Ok()) useColor.Set(colorStr);
	StyleSetForeground(wxSTC_C_REGEX, useColor ); 

	colorStr = frame->GetSettings()->GetColorString("/TextEditor/SyntaxHilight/CommentLDocColor[COLOR]");
	useColor = wxTheColourDatabase->Find(colorStr);
	if( !useColor.Ok()) useColor.Set(colorStr);
	StyleSetForeground(wxSTC_C_COMMENTLINEDOC, useColor );  

	colorStr = frame->GetSettings()->GetColorString("/TextEditor/SyntaxHilight/Word2Color[COLOR]");
	useColor = wxTheColourDatabase->Find(colorStr);
	if( !useColor.Ok()) useColor.Set(colorStr);
	StyleSetForeground(wxSTC_C_WORD2, useColor );  

	colorStr = frame->GetSettings()->GetColorString("/TextEditor/SyntaxHilight/CommentDKeyColor[COLOR]");
	useColor = wxTheColourDatabase->Find(colorStr);
	if( !useColor.Ok()) useColor.Set(colorStr);
	StyleSetForeground(wxSTC_C_COMMENTDOCKEYWORD, useColor ); 

	colorStr = frame->GetSettings()->GetColorString("/TextEditor/SyntaxHilight/CommentDKErrColor[COLOR]");
	useColor = wxTheColourDatabase->Find(colorStr);
	if( !useColor.Ok()) useColor.Set(colorStr);
	StyleSetForeground(wxSTC_C_COMMENTDOCKEYWORDERROR, useColor );  

	colorStr = frame->GetSettings()->GetColorString("/TextEditor/SyntaxHilight/GlobalClassColor[COLOR]");
	useColor = wxTheColourDatabase->Find(colorStr);
	if( !useColor.Ok()) useColor.Set(colorStr);
	StyleSetForeground(wxSTC_C_GLOBALCLASS, useColor );

	// Folding style choices
	SetStyleBits(5);                       // 125664 used to enable code folding
	SetProperty("fold","1");               // 125664
	SetProperty("fold.comment", "1");      // 125664
	SetProperty("fold.preprocessor", "1"); // 125664
	if (frame->GetSettings()->GetBool( "/TextEditor/FoldWhitespace"))
		SetProperty("fold.compact", "1");      // 136539  fold whitespace
	else
		SetProperty("fold.compact", "0");      // 136539  don't fold whitespace

	// brace hilighting from http://www.flamerobin.org/dokuwiki/doku.php?id=wiki:stc
	StyleSetBackground(wxSTC_STYLE_BRACELIGHT, OutlineBraceHilightColor); // brace highlight
	StyleSetBackground(wxSTC_STYLE_BRACEBAD, OutlineBadBraceHilightColor); // brace bad highlight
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
int StcOutlineWindow::GetTypeAheadDelay() const { return m_type_ahead_delay; }
int StcOutlineWindow::GetHighlightDelay() const  { return m_highlight_delay; }
bool StcOutlineWindow::GetHighlightEnable() const  { return m_highlight_enable; }
bool StcOutlineWindow::GetHighlightMatch() const { return m_highlight_match; } 
bool StcOutlineWindow::GetMatchCountDisplayed() const  { return m_match_count_displayed; }
int StcOutlineWindow::GetMousewheelLines() const { return m_mousewheel_lines; } 
bool StcOutlineWindow::GetMouseDown() const  { return m_mouse_down; }
bool StcOutlineWindow::GetClipboardCleared() const  { return m_clipboard_cleared; }
int StcOutlineWindow::GetPrevLines() const  { return m_prev_lines; }
void StcOutlineWindow::StartHighlightTimer() { m_highlightTimer.Start(GetHighlightDelay(), true); }
void StcOutlineWindow::Start2HighlightTimer() { m_highlightTimer.Start(25, true); }
void StcOutlineWindow::StopHighlightTimer() {  m_highlightTimer.Stop(); }
void StcOutlineWindow::StartTypeAheadTimer() { m_typeAheadTimer.Start(GetTypeAheadDelay(), true); }
void StcOutlineWindow::SetMatchCountDisplayed( bool val ) { m_match_count_displayed = val; }
void StcOutlineWindow::SetPrevLines( int val ) { m_prev_lines = val; }
void StcOutlineWindow::SetClipboardCleared (bool val) { m_clipboard_cleared=val; }
void StcOutlineWindow::SetHighlightMatch(bool val) { m_highlight_match = val; } 
bool StcOutlineWindow::HighlightTimerRunning() const { return m_highlightTimer.IsRunning(); }
void StcOutlineWindow::SetMouseDown(bool val) { m_mouse_down = val; }
// 137694 trap m2 scroll + paste 
void StcOutlineWindow::SetM2PasteHoldoff( int val )  { m_paste_holdoff = val; }
int StcOutlineWindow::GetM2PasteMode() const { return m2_paste_mode; }
int StcOutlineWindow::GetM2PasteHoldoff() const  { return m_paste_holdoff; }

void StcOutlineWindow::StartM2PasteTimer()  // 137694 trap m2 scroll + paste
{
	IdeOutlineDocument* docx = GetStcDocument();
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
		fprintf (stderr, "333 S::StartM2PasteTimer() cpos=%d, mode=%d, holdoff=%d\n",
				GetCurrentPos(), GetM2PasteMode(), GetM2PasteHoldoff() ); 
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC2 )
		fprintf (stderr, "StcOutlineWindow::StartM2PasteTimer() %s\n", wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() ); 

	m_m2Timer.Start( M2PASTE_WAIT, wxTIMER_ONE_SHOT );
	SetM2PasteHoldoff ( 1 ); // dont allow m2 paste at this time...
}

void StcOutlineWindow::OnM2ScrollPaste (wxTimerEvent& )  
{ 
	SetM2PasteHoldoff (0); // allow pasting if we havent been scrolling with m2

	IdeOutlineDocument* docx = GetStcDocument();
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
		fprintf (stderr, "334 S::OnM2ScrollPaste () mode=%d, holdoff=%d\n", GetM2PasteMode(), GetM2PasteHoldoff() ); 
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC2 )
		fprintf (stderr, "StcOutlineWindow::OnM2ScrollPaste () %s \n", wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() ); 
}



int StcOutlineWindow::getContextPos() 
{
	return m_context_pos;
}

// return bracematch flag  125664 
bool StcOutlineWindow::GetConfigBrace()  
{
	return m_brace;
}


void StcOutlineWindow::OnFocusWindow( wxFocusEvent &event) 
{ 	
	IdeOutlineDocument* docx = GetStcDocument();
	// SPR 140337 MEM Added check for valid pointers. When the window is closed using the tab,
	// there is a race condition. Don't focus the window if the pointer are NULL.
	if(docx == NULL)
	{
		return;
	}

	if (docx->internal_debug() & DEBUGSTC_FUNC1 )
		fprintf (stderr, "004 S::OnFocusWindow(%d)  %s\n", event.GetId(), (event.GetId() == wxEVT_SET_FOCUS) ? "SET":"KILL" ); 
	if (docx->internal_debug() & DEBUGSTC_FUNC2 )
		fprintf (stderr, "StcOutlineWindow::OnFocusWindow (%d) %s\n",
				event.GetId(), wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() ); 

	// Before doing anything we need to be sure that tooltips are hidden.and hotspots are disabled
	HideToolTip();
	FinishHotSpot();
	m_ttip_exit_word_start = -1;

	IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);

	bool skippy = true;
	// tell the docmanager that this is the focused view
	ewView *viewx = GetView();
	if (viewx )
	{
		ewDocManager *edm = viewx->GetDocumentManager();
		if (edm)
		{
			if (event.GetId() == wxEVT_SET_FOCUS)
			{
				edm->ActivateView( viewx, true ); 
				//     event.Skip();
			}
		}
		if(event.GetEventType() == wxEVT_SET_FOCUS && !frame->GetExtModifDecetLock()) {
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
void StcOutlineWindow::OnMouse(wxMouseEvent &event )
{
	bool skippy = true;
	IdeOutlineDocument* docx = GetStcDocument();
	if (docx && docx->internal_debug() & DEBUGSTC_RT1 )
		fprintf (stderr, "005 S:::OnMouse (%d) mode=%d, holdoff=%d \n", event.GetId(), GetM2PasteMode(), GetM2PasteHoldoff() ); 
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC2 )
		fprintf (stderr, "StcOutlineWindow::OnMouse (%d) %s\n", 
				event.GetId(), wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() ); 

	// M1 DOUBLE-CLICK
	if( event.ButtonDClick(wxMOUSE_BTN_LEFT) ) {
		int mypos         = GetCurrentPos();
		int word_srt      = WordStartPosition(mypos, true);
		int word_end      = WordEndPosition(mypos, true);

		wxString my_word  = GetTextRange(word_srt,word_end);
		int word_sz       = my_word.size();

		if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
			fprintf (stderr, "005a S::OnMouse()  %s,%s, %d,%d,%d,`%s`,%d\n",
					GetMouseDown()?"t":"f", GetClipboardCleared()?"t":"f",
					mypos,word_srt,word_end,my_word.c_str(),word_sz  ); 

		if (my_word != wxEmptyString) {
			// Search whole file and count matches
			int cnt = 0, new_loc = 0;
			int srt_pos = 0;
			int end_pos = GetLength();
			while (new_loc != -1) {
				new_loc = FindText( srt_pos, end_pos, my_word, wxSTC_FIND_WHOLEWORD | wxSTC_FIND_MATCHCASE );
				if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
					fprintf(stderr, "005b S::OnMouse() `%s` %d,%d Match loc: %d\n",my_word.c_str(), srt_pos, end_pos, new_loc);
				if (new_loc != -1) cnt++;  // count # of matches
				srt_pos = new_loc+word_sz;
			}
			// Notify the user of the count
			wxString msg_txt = wxString::Format("\"%s\": found %d matches.",my_word.c_str(), cnt);
			IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
			frame->UnisonStatusText( msg_txt, USTATUS_LONG );
			SetMatchCountDisplayed(true); // track it so any typing shuts it off
		}
	}

	if( event.ButtonDown(wxMOUSE_BTN_LEFT) ){
		if(m_hyperlink_enabled){
			if(IsHotSpot(event.GetPosition()))
				m_hyperlink_clicked = true;
			skippy = false;
		}else{
			SetMouseDown(true);
			SetClipboardCleared( false );

			if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
				fprintf (stderr, "005c S::OnMouse()  %s,%s\n", GetMouseDown()?"t":"f", GetClipboardCleared()?"t":"f" ); 

			// Start a timer to highlight identical words 135807
			if (GetHighlightEnable()) StartHighlightTimer();

			// If there's a match count being displayed, clear it 135807
			if (GetMatchCountDisplayed()) {
				IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
				frame->UnisonStatusText( wxT(""), USTATUS_FOREVER );
				SetMatchCountDisplayed(false);
			}

		}
	}

	/*
	 * Once the user releases M1, if there is a selection, 
	 * copy it to the global clipboard
	 */
	if( event.ButtonUp(wxMOUSE_BTN_LEFT) ){   //  check if we have a selection
		if(m_hyperlink_clicked){
			OnHotSpot(event.GetPosition());
		}else{

			//wxLogMessage( wxT("StcOutlineWindow::OnMouseUp"));
			SetMouseDown(false);
			SetClipboardCleared(true);  // safety, should have been cleared in the drag event
			int srt = GetSelectionStart();        // selection start position
			int stp = GetSelectionEnd();          // selection end position

			if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
				fprintf (stderr, "005d S::OnMouse()  %s,%s,%d,%d\n",
						GetMouseDown()?"t":"f", GetClipboardCleared()?"t":"f",
						srt,stp ); 

			if ( (srt > -1)            // is valid selection start region
					&& (stp > -1 )           // is valid selection end region
					&& ( srt != stp ) )      // selection range is not the same, i.e. there is a selection
			{
				wxString str = GetTextRange(srt,stp); // get the text in the selected range
				if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
					fprintf (stderr, "005e S::OnMouse()  %s,%s,%d,%d,`%s`\n",
							GetMouseDown()?"t":"f", GetClipboardCleared()?"t":"f",
							srt,stp, str.c_str()); 
				// Talk to the global clipboard
				wxTheClipboard->UsePrimarySelection(true);
				if (wxTheClipboard->Open())
				{
					// Copy the selection to the global clipboard
					wxTheClipboard->SetData( new wxTextDataObject(str.c_str()) );
					SetClipboardCleared(true);
					wxTheClipboard->Close();
				}
				wxTheClipboard->UsePrimarySelection(false); // turn off so we don't break other copy/paste functions
			}    

			//ewView *viewx = GetView(); 
			//if(viewx && viewx->IsKindOf(CLASSINFO(IdeOutlineView)))
			//{
			//IdeOutlineView *view = (IdeOutlineView*)viewx;
			//wxPoint pt = event.GetPosition();
			//view->SelectionOnMouse(pt);//AA.
			//}
		}

	}

	// If the mouse is down and we're moving (selecting), clear the global clipboard (131329)
	if( event.Dragging() ) { // does not take mouse button
		if (GetMouseDown() && !GetClipboardCleared()) {
			int srt = GetSelectionStart();        // selection start position
			int stp = GetSelectionEnd();          // selection end position

			if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
				fprintf (stderr, "005f S::OnMouse()  %s,%s,%d,%d\n", 
						GetMouseDown()?"t":"f", GetClipboardCleared()?"t":"f",
						srt,stp ); 

			if ( (srt > -1)            // is valid selection start region
					&& (stp > -1 )           // is valid selection end region
					&& ( srt != stp ) )      // selection range is not the same, i.e. there is a selection
			{
				if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
					fprintf (stderr, "005g S::OnMouse()  %s,%s,%d,%d\n",
							GetMouseDown()?"t":"f", GetClipboardCleared()?"t":"f",
							srt,stp ); 
				// Clear smart highlighting if we're dragging a selection 135807
				if (GetHighlightEnable() && HighlightTimerRunning()){
					StopHighlightTimer(); 
					ClearHighlighting();
				}
				// Erase any contents on the global clipboard to clear external selections
				wxTheClipboard->UsePrimarySelection(true); // Talk to the global clipboard
				if (wxTheClipboard->Open())
				{
					// Blank the global clipboard
					wxTheClipboard->SetData( new wxTextDataObject("") );
					SetClipboardCleared (true);
					wxTheClipboard->Close();
				}
				wxTheClipboard->UsePrimarySelection(false);  // turn off so we don't break other copy/paste functions
			}
		}
	}
	if(event.Moving() && lspOptions.enable){
		int pos = PositionFromPointClose(event.GetPosition().x, event.GetPosition().y);
		if(pos != wxSTC_INVALID_POSITION){
			int wordStartPos = WordStartPosition(pos, true);
			if(m_ttip_exit_word_start == -1 || m_ttip_exit_word_start != wordStartPos){
				m_ttip_exit_word_start = wordStartPos;
				m_ttip_exit_point = wxPoint(-1,-1);
				m_ttip_once_hidden = false;
			}
			StartToolTipTimer();

			if(event.ControlDown() && ! (event.AltDown() || event.ShiftDown() || event.MetaDown())){

				IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);

				bool disableHyperlink = false;
				if(m_hyperlink_word_start > 0 && wordStartPos == m_hyperlink_word_start){
					disableHyperlink = true;
				}else if(m_hyperlink_word_start > 0){
					m_hyperlink_word_start = -1;
				}

				if(!disableHyperlink){
					// We need GP to decide which hyperlink need to be highlighted
					if(GetStyleAt(pos) == wxSTC_C_PREPROCESSOR){
						EnableHyperlinks(lspManager.LineHasInclude(pos));
					}else{
						EnableHyperlinks(true);
					}
				}
			}else{
				EnableHyperlinks(false);
			}
		}else{
			HideToolTip();
			m_ttip_exit_word_start = -1;
		}
	}else{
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
void StcOutlineWindow::OnMouseMiddleUp(wxMouseEvent &event )
{
	IdeOutlineDocument* docx = GetStcDocument();
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
		fprintf (stderr, "335 S::OnMouseMiddleUp() cpos=%d, mode=%d, holdoff=%d\n",
				GetCurrentPos(), GetM2PasteMode(),GetM2PasteHoldoff() ); 
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC2 )
		fprintf (stderr, "StcOutlineWindow::OnMouseMiddleUp(%d) %s\n",
				event.GetId(), wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() ); 

	if ( (GetM2PasteMode() == M2_WHEEL_MODE && GetM2PasteHoldoff() > 0 ) || GetM2PasteMode() == M2_OFF_MODE )
	{
		if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
			fprintf (stderr, "336 S::OnMouseMiddleUp() cpos=%d, mode=%d, holdoff=%d DONT PASTE!\n",
					GetCurrentPos(), GetM2PasteMode(), GetM2PasteHoldoff() ); 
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
void StcOutlineWindow::OnContextMenu( wxContextMenuEvent &event )
{
	IdeOutlineDocument* docx = GetStcDocument();
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
		fprintf (stderr, "007 S::OnContextMenu()\n" ); 
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC2 )
		fprintf (stderr, "StcOutlineWindow::OnContextMenu(%d) %s\n", 
				event.GetId(),wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() ); 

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

	m_context_line = -2; 
	m_context_pos = 0;

	int isdebug = true; 

	StcOutlineWindow *mystc = dynamic_cast<StcOutlineWindow*>((wxWindow*)event.GetEventObject());

	if (mystc == NULL) return; // was not the driod we were looking for

	mystc->SetFocus(); // to make the control active and the popups work better VG 2-17-11

	wxMenu menu;

	if ( ((wxWindow*)event.GetEventObject())->IsKindOf(CLASSINFO(wxStyledTextCtrl)))
	{
		m_context_pos = mystc->PositionFromPoint ( point );
		m_context_line = mystc->LineFromPosition( m_context_pos ); // capture this line for later

		wxMenu *commentmenu=NULL, *gotomenu=NULL;
		wxMenu *plotmenu=NULL, *foldingmenu=NULL;

		menu.Append( CUT_MENU_ID, _T( "Cut\tCtrl+X" ) );
		// local copy, use clipboard (primary) one VG	  menu.Append( COPY_MENU_ID, _T( "Copy\tCtrl+C" ) );
		menu.Append( COPY_PRIMARY_MENU_ID, _T( "Copy\tCtrl+C" ) );
		menu.Append( PASTE_MENU_ID, _T( "Paste\tCtrl+V" ) );

		menu.AppendSeparator();
		menu.Append( COPY_LINE_MENU_ID, _T( "Copy Line\tCtrl+F1" ) );
		menu.Append( CUT_LINE_MENU_ID, _T( "Delete Line\tCtrl+K" ) );
		menu.Append( UNDO_MENU_ID, _T( "Undo\tCtrl+Z" ) );
		menu.Append( REDO_MENU_ID, _T( "Redo\tCtrl+Y" ) );
		menu.AppendSeparator();

		menu.Append( IDE_STC_ADD_PLOT, _T( "Add Plot" ) ); //133179

		plotmenu = new wxMenu;  //133179 
		plotmenu->Append( IDE_STC_PLOT_SCATTER, _T( "Scatter" ) );
		plotmenu->Append( IDE_STC_PLOT_LINE, _T( "Line" ) );
		plotmenu->Append( IDE_STC_PLOT_STEP, _T( "Step" ) );
		plotmenu->Append( IDE_STC_PLOT_PAIRS_PLUS, _T( "Pairs Pluses" ) );
		plotmenu->Append( IDE_STC_PLOT_PAIRS_CIRCLE, _T( "Pairs Circles" ) );
		plotmenu->Append( IDE_STC_PLOT_PAIRS_LINE, _T( "Pairs Line" ) );
		plotmenu->Append( IDE_STC_PLOT_PAIRS_PL, _T( "Pairs Line + Plus" ) );
		plotmenu->Append( IDE_STC_PLOT_PAIRS_CL, _T( "Pairs Line + Circle" ) );
		plotmenu->Append( IDE_STC_PLOT_SPECTRUM, _T( "Spectrum" ) );
		plotmenu->Append( IDE_STC_PLOT_HISTOGRAM, _T( "Histogram" ) );
		menu.Append ( IDE_STC_ADD_PLOT_OPTIONS, "Add Plot with Options", plotmenu, "Plot with options" ); 
		menu.AppendSeparator();

		gotomenu = new wxMenu; // put these in a submenu 
		gotomenu->Append( GOTO_MENU_ID, _T( "Line...\tCtrl+L" ) );

		gotomenu->Append( GOTO_FUNC, _T( "Goto Declaration" ) );
		gotomenu->Append( GOTO_DEF, _T( "Goto Definition" ) );

		gotomenu->Append( HOME_MENU_ID, _T( "First Line of File" ) );
		gotomenu->Append(FUNC_BEGIN_MENU_ID, _T( "Beginning of Routine" ) );
		gotomenu->Append(FUNC_END_MENU_ID, _T( "End of Routine" ) );
		menu.AppendSubMenu ( gotomenu, "Goto" );

		// Code Folding submenu 136539
		foldingmenu = new wxMenu;
		foldingmenu->Append(IDE_STC_FOLD_ALL, _T( "Fold All" ) );
		foldingmenu->Append(IDE_STC_FOLD_TOP_ONLY, _T( "Fold Top Level Only" ) );
		foldingmenu->Append(IDE_STC_EXPAND_ALL, _T( "Expand All" ) );
		foldingmenu->Append(IDE_STC_EXPAND_TOP_ONLY, _T( "Expand Top Level Only" ) );
		wxMenuItem *folding = menu.AppendSubMenu ( foldingmenu, "Code Folding" );
		menu.Enable(folding->GetId(), GetMarginWidth(M_FOLD) ); // Only show if margin is visible

		// put these in a submenu 
		commentmenu = new wxMenu;
		commentmenu->Append(IDE_STC_CPP_COUT, _T( "Per Line, using //\tCtrl+/" ) );
		commentmenu->Append(IDE_STC_C_COUT, _T( "Multiline, using /* */" ) );
		commentmenu->Append(IDE_STC_IFDEF_COUT, _T( "Multiline using, #ifdef 0" ) );
		menu.AppendSubMenu ( commentmenu, "Comment Out Code" );

		menu.AppendSeparator();

		menu.Append(IDE_STC_INDENT_MORE, _T( "Indent more" ) );
		menu.Append(IDE_STC_INDENT_LESS, _T( "Indent less" ) );
		menu.Append( ZOOMIN_ID, _T( "Zoom In\tCtrl+=" ) );
		menu.Append( ZOOMOUT_ID, _T( "Zoom Out\tCtrl+-" ) );
		menu.Append( SELECTALL_MENU_ID, _T( "Select All\tCtrl+A" ) );

		// we DO NOT disable the plot menus if the semaphore isn't available because it
		// if the user moves the mouse while the popup is up, then when they release the
		// mouse, another Dwell cycle can occur making it look like the menus are never
		// available. 142511
		menu.Enable( IDE_STC_ADD_PLOT, isdebug );
		menu.Enable( IDE_STC_ADD_PLOT_OPTIONS, isdebug );
		menu.Enable( IDE_STC_ADD_TEXT_OPTIONS, isdebug );
		menu.Enable( IDE_STC_PLOT_LINE,isdebug );
		menu.Enable( IDE_STC_PLOT_SCATTER,isdebug );
		menu.Enable( IDE_STC_PLOT_STEP,isdebug );
		menu.Enable( IDE_STC_PLOT_SPECTRUM,isdebug );
		menu.Enable( IDE_STC_PLOT_HISTOGRAM,isdebug );
		menu.Enable( IDE_STC_PLOT_PAIRS_LINE,isdebug );
		menu.Enable( IDE_STC_PLOT_PAIRS_PLUS,isdebug );
		menu.Enable( IDE_STC_PLOT_PAIRS_CIRCLE,isdebug );
		menu.Enable( IDE_STC_PLOT_PAIRS_PL,isdebug );
		menu.Enable( IDE_STC_PLOT_PAIRS_CL,isdebug );
		m_popupmenu = true;
		PopupMenu(&menu, point.x, point.y);
		m_popupmenu = false;
	}
}

// submenus are handled differently in context menus! 1-13-09 VG
void StcOutlineWindow::OnSubmenu(wxCommandEvent &event )
{
	IdeOutlineDocument* docx = GetStcDocument();
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
		fprintf (stderr, "008 S::OnSubmenu(%d)\n", event.GetId() ); 
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
		fprintf (stderr, "StcOutlineWindow::OnSubmenu (%d) %s\n",
				event.GetId(),  wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() ); 

	IdeApplication *app = (IdeApplication *)wxTheApp;
	IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
	//ewDocManager *docmgr = NULL;
	IdeOutlineView *viewx = (IdeOutlineView*)GetView(); 
	if (viewx)
	{
		docx = (IdeOutlineDocument*)viewx->GetDocument();
		/*if (docx)
			docmgr = docx->GetDocumentManager();*/
	}

	if (event.GetId() == IDE_STC_C_COUT )  // Comment out selection C Style
	{
		int srt =  GetSelectionStart();
		int stp = GetSelectionEnd();
		if ( srt == -1 || stp == -1 )  return; // no selected region, return
		if ( srt > stp )   // theyre backasswards! 
		{
			stp = GetSelectionStart();
			srt = GetSelectionEnd();
		}
		BeginUndoAction();
		InsertText( srt , "/*" );
		InsertText( stp + 2, "*/\n" ); // oi! we have to add the inserted #of chars to the 
		// end to make it work - yeah. nice bug-ish.
		EndUndoAction();
	}
	else if (event.GetId() == IDE_STC_CPP_COUT )  //  Comment out selection C++ Style
	{
		ToggleComments();
	}
	else if (event.GetId() == IDE_STC_IFDEF_COUT )  //  ifdef 0 out selection
	{
		int srt = GetSelectionStart();
		int stp = GetSelectionEnd();
		if ( srt == -1 || stp == -1 )  return;
		if ( srt > stp ) // theyre backasswards!
		{
			stp = GetSelectionStart();
			srt = GetSelectionEnd();
		}
		BeginUndoAction();
		InsertText( srt , "#if 0\n" );
		InsertText( stp + 6, "\n#endif\n" ); // have to add chars inserted on front end.
		EndUndoAction();
	}
	else if (event.GetId() == FUNC_BEGIN_MENU_ID )  //  find the start of the routine/function/method
	{
		// map the entire file for top level braces ... this method FAR exceeds any
		// algorithm that does syntax parsing and other such high-brain activities.
		int iposition = GetCurrentPos(); // where I am now 
		int got_char = 0;
		int obx =  0; //open brace
		int cbx = -1; // close brace 
		int last = GetLength();
		while ( obx < last )
		{
			got_char = GetCharAt (obx);  // look for open braces
			if ( got_char == '{' ) // found fwdbrace
			{
				cbx = BraceMatch (obx);
				if ( cbx != wxSTC_INVALID_POSITION )
				{
					if ( iposition > obx && iposition <cbx )   // we did all we could do ...
					{
						SetSelection (obx-1,obx-1);  // set the location
						return;
					}
					obx = cbx; // skip internal blocks ...
				}
			}
			obx++; // keep going
		}
	}
	else if (event.GetId() == FUNC_END_MENU_ID )  //  find the end of the routine/function/method
	{
		// map the entire file for top level braces ...
		int iposition = LineFromPosition(GetCurrentPos()); // where I am now 
		int got_char = 0;
		int obx =  0; //open brace
		int cbx = -1; // close brace 
		int last = GetLength();
		while ( obx < last )
		{
			got_char = GetCharAt (obx);  // look for open braces
			if ( got_char == '{' ) // found fwdbrace
			{
				cbx = BraceMatch (obx);
				if ( cbx != wxSTC_INVALID_POSITION )
				{
					if ( iposition > LineFromPosition(obx) && iposition <= LineFromPosition(cbx) ) // we did all we could do ...
					{
						SetSelection (cbx,cbx);  // set the location
						return;
					}
					obx = cbx; // skip internal blocks ...
				}
			}
			obx++; // keep going
		}
		wxLogMessage( wxT("End of Routine failed, probably the BraceMatch failure..."));
	}
	else if ( event.GetId() == HOME_MENU_ID ) // 1st line
	{
		GotoLine(1);
	}
	else if ( event.GetId() == IDE_STC_ADD_PLOT 
			||  ( event.GetId() >= IDE_STC_PLOT_LINE && event.GetId() < IDE_STC_PLOT_LAST ) ) // 133179 
	{
		// 142511 - reorganized this section and added the idea of the QueuedPlotCache. This is because
		// if we can't get the semaphore, then we can't create the Plot document. So, we queue up that
		// request
		IdePlotDocument* plotdoc = NULL;
		ewDocManager *docmgr = docx->GetDocumentManager();
		plotdoc = (IdePlotDocument*)docmgr->FindDocument(app->PlotWsName(0), ewDOCVIEW_SERVICE );
        SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
		if (plotdoc == NULL && tryShmLock && UnisonCanAccessSharedMemory() ) // is the semaphore avaliable?
		{ // put in a block, incase we have to gate it.
			plotdoc = (IdePlotDocument*)docmgr->CreateService(app->PlotWsName(0), wxDOC_SILENT, ewOS_UNKNOWN );
		}

		wxString myword;
		int mypos = -1;
		int sel_srt = GetSelectionStart();
		int sel_end = GetSelectionEnd();
		if ( sel_end-sel_srt > 0 ) // have a selection
		{
			mypos = sel_srt;
			myword = GetTextRange(sel_srt,sel_end);
		}
		else // hunt for the word we are (may be) over
		{
			int posnum = getContextPos(); // get position the popup was in...
			int w_srt = WordStartPosition( posnum, true ); // figure out where the start of the word is
			int w_end = WordEndPosition( posnum, true );
			mypos = w_srt;
			myword = GetTextRange(w_srt,w_end);
		}
		if ( !myword.IsEmpty() )
		{
			int iline = LineFromPosition( mypos ); // where I am now 
			// send a vardata to the active plot
			int args = -1; // use default plot type
			if ( event.GetId() >= IDE_STC_PLOT_LINE && event.GetId() < IDE_STC_PLOT_PAIRS_CL + 1 ) 
			{
				if ( event.GetId() == IDE_STC_PLOT_SCATTER ) args = (int)SCATTER_PLOT;
				else if ( event.GetId() == IDE_STC_PLOT_LINE ) args = (int)LINE_PLOT;
				else if ( event.GetId() == IDE_STC_PLOT_STEP ) args = (int)STEP_PLOT;
				else if ( event.GetId() == IDE_STC_PLOT_PAIRS_PLUS ) args = (int)PAIRS_PLUSES_PLOT;
				else if ( event.GetId() == IDE_STC_PLOT_PAIRS_CIRCLE ) args = (int)PAIRS_CIRCLES_PLOT;
				else if ( event.GetId() == IDE_STC_PLOT_PAIRS_LINE ) args = (int)PAIRS_LINE_PLOT;
				else if ( event.GetId() == IDE_STC_PLOT_PAIRS_PL ) args = (int)PAIRS_LINE_PLUSES_PLOT;
				else if ( event.GetId() == IDE_STC_PLOT_PAIRS_CL ) args = (int)PAIRS_LINE_CIRCLES_PLOT;
				else if ( event.GetId() == IDE_STC_PLOT_SPECTRUM ) args = (int)SPECTRUM_PLOT;
				else if ( event.GetId() == IDE_STC_PLOT_HISTOGRAM ) args = (int)HISTOGRAM_PLOT;
			}


			if(plotdoc == NULL)
			{
				frame->UnisonStatusText(wxT("System is busy."), USTATUS_SHORT);
				return;
			}

			// 142511 if we made it here, then the plot document exists.
			plotdoc->AddUserPlot( myword, docx->GetImmediateFilePath(), iline, mypos, args );
		}
	}
	else if ( event.GetId() == IDE_STC_ADD_TEXT  
			|| ( event.GetId() >= IDE_STC_TEXT_CMD0 && event.GetId() < IDE_STC_TEXT_LAST) ) // 133179
	{

		// 142511 - reorganized this section and added the idea of the QueuedPlotCache. This is because
		// if we can't get the semaphore, then we can't create the Plot document. So, we queue up that
		// request
		IdePlotDocument* plotdoc = NULL;
		ewDocManager *docmgr = docx->GetDocumentManager();
		plotdoc = (IdePlotDocument*)docmgr->FindDocument(app->PlotWsName(0), ewDOCVIEW_SERVICE );

        SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
		if (plotdoc == NULL && tryShmLock && UnisonCanAccessSharedMemory() ) // is the semaphore avaliable?
		{ // put in a block, incase we have to gate it.
			plotdoc = (IdePlotDocument*)docmgr->CreateService(app->PlotWsName(0), wxDOC_SILENT, ewOS_UNKNOWN );
		}

		wxString myword;
		int mypos = -1;
		int sel_srt = GetSelectionStart();
		int sel_end = GetSelectionEnd();
		if ( sel_end-sel_srt > 0 ) // have a selection
		{
			mypos = sel_srt;
			myword = GetTextRange(sel_srt,sel_end);
		}
		else // hunt for the word we are (may be) over
		{
			int posnum = getContextPos(); // get position the popup was in...
			int w_srt = WordStartPosition( posnum, true ); // figure out where the start of the word is
			int w_end = WordEndPosition( posnum, true );
			mypos = w_srt;
			myword = GetTextRange(w_srt,w_end);
		}
		if ( !myword.IsEmpty() )
		{
			int iline = LineFromPosition( mypos ); // where I am now 

			if(plotdoc == NULL)
			{
				frame->UnisonStatusText(wxT("System is busy."), USTATUS_SHORT);
				return;
			}

			// 142511 - if we made it here then we're ok to do the plotting.
			// send a vardata to the active plot
			plotdoc->AddUserText( myword, docx->GetImmediateFilePath(), iline, mypos, event.GetId() );
		}
		// send a vardata + formatting to the active tabular
	} 
	else if ( event.GetId() ==  IDE_STC_FOLD_ALL  ) // 136539
	{
		FoldCode (true, true);
	}
	else if ( event.GetId() ==  IDE_STC_FOLD_TOP_ONLY  ) // 136539
	{
		FoldCode (false, true);
	}
	else if ( event.GetId() ==  IDE_STC_EXPAND_ALL  ) // 136539
	{
		FoldCode (true, false);
	}
	else if ( event.GetId() ==  IDE_STC_EXPAND_TOP_ONLY  ) // 136539
	{
		FoldCode (false, false);
	}
	else if (event.GetId() == IDE_STC_INDENT_MORE )  //  indent more  //136975
	{
		int srt = GetSelectionStart();
		int stp = GetSelectionEnd();
		if ( srt == -1 || stp == -1 )  return;
		if ( srt > stp )   // theyre backasswards!
		{
			stp = GetSelectionStart();
			srt = GetSelectionEnd();
		}
		BeginUndoAction();
		int linenum = LineFromPosition( srt );
		do 
		{
			SetLineIndentation(linenum, wxMax( GetLineIndentation(linenum) + GetIndent(), 0));
			++linenum;
		} 
		while ( PositionFromLine(linenum) < stp );
		EndUndoAction();
	}
	else if (event.GetId() == IDE_STC_INDENT_LESS )  //  indent less //136975
	{
		int srt = GetSelectionStart();
		int stp = GetSelectionEnd();
		if ( srt == -1 || stp == -1 )  return;
		if ( srt > stp )   // theyre backasswards!
		{
			stp = GetSelectionStart();
			srt = GetSelectionEnd();
		}
		BeginUndoAction();
		int linenum = LineFromPosition( srt );
		do 
		{
			SetLineIndentation(linenum, wxMax( GetLineIndentation(linenum) - GetIndent(), 0));
			++linenum;
		} 
		while ( PositionFromLine(linenum + 1 ) < stp );  
		EndUndoAction();
	}
	else if ( event.GetId() == GOTO_FUNC ) // goto declaration
	{
		IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
		if(frame){
			string fileNameGoTo;
			int lineNumGoTo = -1;
			int posGoTo = -1;

			int pos = -1;
			int sel_srt = GetSelectionStart();
			int sel_end = GetSelectionEnd();
			if ( sel_end-sel_srt > 0 ) // have a selection
			{
				pos = sel_srt;
			}
			else // hunt for the word we are (may be) over
			{
				int w_srt = WordStartPosition( getContextPos(), true ); // figure out where the start of the word is
				pos = w_srt;
			}

			if (docx)
                // try online help first
                lspManager.SendSymbolInfoRequest(pos, IDE_STC_GOTO_DECLARATION);
		}      
	}
	else if ( event.GetId() == GOTO_DEF ) // goto defintion 
	{
		IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
		if(frame){
			string fileNameGoTo;
			int lineNumGoTo = -1;
			int posGoTo = -1;

			int pos = -1;
			int sel_srt = GetSelectionStart();
			int sel_end = GetSelectionEnd();
			if ( sel_end-sel_srt > 0 ) // have a selection
			{
				pos = sel_srt;
			}
			else // hunt for the word we are (may be) over
			{
				int w_srt = WordStartPosition( getContextPos(), true ); // figure out where the start of the word is
				pos = w_srt;
			}

			if (docx)
                // try online help first
                lspManager.SendSymbolInfoRequest(pos, IDE_STC_GOTO_DEFINITION);
		}
	}
	else if ( event.GetId() == REDO_MENU_ID )
	{
		if (!CanRedo()) return;
		Redo();
	}
	else if ( event.GetId() == UNDO_MENU_ID )
	{
		if (!CanUndo()) return;
		Undo();
	}
	else if ( event.GetId() == CUT_MENU_ID )
	{
		if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
			fprintf (stderr, "047a V::OC  %d CUT_MENU_ID  %d,%d \n", event.GetId(), 
					GetSelectionEnd(),GetSelectionStart() );
		if (GetReadOnly() 
				|| (GetSelectionEnd()-GetSelectionStart() <= 0)) return;
		Cut ();
	}
	else if ( event.GetId() == COPY_MENU_ID )
	{  // GetSelectedText() == wxEmptyString ??
		if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
			fprintf (stderr, "047b V::OC  %d COPY_MENU_ID  %d,%d \n", event.GetId(), 
					GetSelectionEnd(),GetSelectionStart() );
		if (GetSelectionEnd()-GetSelectionStart() <= 0) return;
		Copy ();
	}
	else if ( event.GetId() == COPY_PRIMARY_MENU_ID )
	{  // GetSelectedText() == wxEmptyString ??
		if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
			fprintf (stderr, "047c V::OC  %d COPY_PRIMARY_MENU_ID   %d,%d \n", event.GetId(), 
					GetSelectionEnd(),GetSelectionStart() );

		if (GetSelectionEnd()-GetSelectionStart() <= 0) return;
		// TODO: IdeOutlineView::OnCommand remove this when PASTE is update to use primary.
		Copy ();
	}
	else if ( event.GetId() == PASTE_MENU_ID )
	{
		if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
			fprintf (stderr, "047d V::OC  %d PASTE_MENU_ID   %d %d,%d \n", event.GetId(),  CanPaste(),
					GetSelectionEnd(),GetSelectionStart() );
		if (! CanPaste()) return;
		// TODO: IdeOutlineView::OnCommand update PASTE is update to use primary.
		Paste ();
		AdjustHScrollbar( GetCurrentLine() ); // handle pastes too, 144223
	}
	else if ( event.GetId() == SELECTALL_MENU_ID )
	{
		SetSelection (0, GetTextLength());
	}
	else if ( event.GetId() == GOTO_MENU_ID ) // goto
	{
		signed int num = wxGetNumberFromUser( "Goto Line in current editor", 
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
	else if ( event.GetId() == ZOOMIN_ID )
	{
		ZoomIn(); // SetZoom( 1 );
	}
	else if ( event.GetId() == ZOOMOUT_ID )
	{
		ZoomOut(); //SetZoom( -1 );
	}
	else if (event.GetId() == COPY_LINE_MENU_ID )  //  copy the line the caret is in
	{
		int linenum = LineFromPosition( GetCurrentPos() ); // get line we are in
		int lsrt = PositionFromLine (linenum);  // get starting pos
		int lstp = lsrt + LineLength (linenum);  // get ending pos
		CopyRange(lsrt, lstp);  //  copy it
	}
	else if (event.GetId() == CUT_LINE_MENU_ID )  //  delete (actually cut) the line the caret is in
	{
		int linenum = LineFromPosition( GetCurrentPos() ); // get line we are in
		int lsrt = PositionFromLine (linenum);  // get starting pos
		int lstp = lsrt + LineLength (linenum);  // get ending pos
		SetSelection (lsrt, lstp);  // select it
		Cut(); // cut line
		SetSelection (lsrt, lsrt);  // reset the location
	}
	// hack now to restore partial functionality
	else if (event.GetId() == SAVE_MENU_ID ) 
	{
		IdeOutlineDocument *docx = (IdeOutlineDocument*)viewx->GetDocument();
		if (docx)
			docx->Save(); 
	}
	else if (event.GetId() == SAVEAS_MENU_ID )
	{
		IdeOutlineDocument *docx = (IdeOutlineDocument*)viewx->GetDocument();
		if (docx)
			docx->SaveAs(); 
	}
}

void StcOutlineWindow::OnKeyUp(wxKeyEvent& event)
{
	if (!lspOptions.enable)
        return;

	lspManager.UpdateGui();

	if(event.GetKeyCode() == WXK_CONTROL){
		FinishHotSpot();
	}else if( event.ControlDown()){
		bool altUp = event.AltDown()   && event.GetKeyCode() == WXK_ALT;
		bool shiftUp = event.ShiftDown() && event.GetKeyCode() == WXK_SHIFT;
		bool metaUp = event.MetaDown()  && event.GetKeyCode() == WXK_ALT; // Meta and Alt is same in Linux???

		if((altUp ^ shiftUp ^ metaUp) && !(altUp && shiftUp))
			StartHotSpot();
	}

	//m_ttip_exit_word_start = -1;
}

void StcOutlineWindow::OnKeyDown(wxKeyEvent& event)
{
	IdeOutlineDocument* docx = GetStcDocument();
	if (docx && docx->internal_debug() & DEBUGSTC_RT1 )
		fprintf (stderr, "009 S::OnKeyDown()\n" );
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC2 )
		fprintf (stderr, "StcOutlineWindow::OnKeyDown(%d) %s\n",
				event.GetId(), wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() ); 

	// Before doing anything we need to be sure that tooltips are hidden.
	HideToolTip();

	IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);

	if (lspManager.InterfaceHandleKeyDownEvents(event)) {
		// GP handled the event, it is necessary to insert this hook, to avoid
		// controlling from outside
		event.Skip(false);
		return;
	}

	// Check if it is not CTRL, disable hotspots
	if(event.GetKeyCode() != WXK_CONTROL)
	{
		FinishHotSpot();
	}

	switch ( event.GetKeyCode() )
	{
		/* 
		 * Automatic comment toggling via keyboard kung-fu (CTRL + /) 136539
		 */
		case int('/'):
			{
				if (event.ControlDown())
				{
					if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
						fprintf (stderr, "009a S::OKD key/ \n" );
					ToggleComments();
					break;
				}
				else{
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
					if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
						fprintf (stderr, "009b S::OnKeyDown() keyH \n" );
					wxString myword;
					int newLocation = -1;
					int sel_srt = GetSelectionStart();
					int sel_end = GetSelectionEnd();
					if ( sel_end-sel_srt > 0 ) // have a selection
					{
						myword = GetTextRange(sel_srt,sel_end);
						int flags = 0;
						SetCurrentPos(sel_srt);
						SearchAnchor();
						newLocation = SearchPrev (flags, myword);
						if (newLocation == -1)
						{
							SetSelectionStart(sel_srt);
							SetSelectionEnd(sel_end);
							wxString msg_txt = wxString::Format("Search backward - no more matches for \"%s\"",myword.c_str());
							IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
							frame->UnisonStatusText( msg_txt, USTATUS_VSHORT );
						}
						else
						{
							EnsureVisible (LineFromPosition(newLocation)); //125664 open folds if necessary
							SetSelectionStart(newLocation);
							SetSelectionEnd(newLocation + myword.size());
							EnsureCaretVisible(); 
							if (GetHighlightEnable() && GetHighlightMatch()) HighlightVisibleMatches(m_match_word);
						}
					}
				}
				else if (event.ControlDown())
				{
					wxString myword;
					int newLocation = -1;
					int sel_srt = GetSelectionStart();
					int sel_end = GetSelectionEnd();
					if ( sel_end-sel_srt > 0 ) // have a selection
					{
						myword = GetTextRange(sel_srt,sel_end);
						int flags = 0;
						newLocation = FindText( sel_end,
								GetLength(),
								myword,
								flags );
						if (newLocation == -1)
						{
							SetSelectionStart(sel_srt);
							SetSelectionEnd(sel_end);
							wxString msg_txt = wxString::Format("Search forward - no more matches for \"%s\"",myword.c_str());
							IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
							frame->UnisonStatusText( msg_txt, USTATUS_VSHORT );
						}
						else
						{
							EnsureVisible (LineFromPosition(newLocation)); //125664 open folds if necessary
							SetSelectionStart(newLocation);
							SetSelectionEnd(newLocation + myword.size());
							EnsureCaretVisible(); 
							if (GetHighlightEnable() && GetHighlightMatch()) HighlightVisibleMatches(m_match_word);
						}
					}
				}
				event.Skip();
				break;
			}
		case WXK_RETURN:
			{
				if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
					fprintf (stderr, "009c S::OnKeyDown() keyRETURN \n" );
				if (event.ControlDown())
				{
					return;
				} 
				event.Skip();
				break;
			}
		case WXK_ESCAPE:
			{
				if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
					fprintf (stderr, "009d S::OnKeyDown() keyESCAPE \n" );
				bool has_sel = GetSelectionStart() != GetSelectionEnd();

				// note: Clear() actually deletes the selected text
				if (has_sel)
					SetSelection(GetCurrentPos(), GetCurrentPos());

				event.Skip(); // always allow default processing
				break;
			}
		case WXK_INSERT :
			{
				if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
					fprintf (stderr, "009e S::OnKeyDown() keyINS \n" );

				event.Skip();

				break;
			}
		case WXK_LEFT:
		case WXK_RIGHT:
		case WXK_UP:
		case WXK_DOWN :
		case WXK_PAGEUP:
		case WXK_PAGEDOWN:
		case WXK_HOME:
		case WXK_END:
			{
				if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
					fprintf (stderr, "009f S::OnKeyDown() key LRUD PU PD H E \n" );

				// Start a timer to highlight identical words 135807
				if (GetHighlightEnable()) StartHighlightTimer();  

				// If there's a match count being displayed, clear it 135807
				if (m_match_count_displayed) {
					IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
					frame->UnisonStatusText( wxT(""), USTATUS_FOREVER );
					m_match_count_displayed = false;
				}
				event.Skip();
				break;
			}
		case WXK_CONTROL:
			{
				StartHotSpot();
				event.Skip();
				break;
			}

		default : event.Skip(); break;
	}

}


void StcOutlineWindow::AdjustHScrollbar(int lineNo)
{
	int maxWidth = GetScrollWidth(); 
	int lineWidth=0;
	if (lineNo == -1)  // scan through all lines
	{                  // faster ERT144223
		lineWidth = 0;
		int maxLine = GetLineCount();
		int myline=1;
		int len = 0;
		for (int line = 0; line < maxLine; line++) 
		{
			len = LineLength(line);
			if (len > lineWidth )
			{
				lineWidth = len;
				myline = line;
			}
		}       // we only need the longest lines pixel width
		lineWidth = TextWidth(wxSTC_C_DEFAULT, GetLine(myline));
		if (lineWidth > maxWidth)  
			maxWidth = lineWidth;
	} else {
		lineWidth = TextWidth(wxSTC_C_DEFAULT, GetLine(lineNo));
		if (lineWidth > maxWidth) maxWidth = lineWidth;
	}
	SetScrollWidth(maxWidth);
}

// happens in idle time, so keep operations short, if possible

void StcOutlineWindow::OnUpdateUI(wxStyledTextEvent &event) 
{
	IdeOutlineDocument* docx = GetStcDocument();
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
		fprintf (stderr, "010 S::OnUpdateUI(%d) \n", event.GetId() );
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC2 )
		fprintf (stderr, "StcOutlineWindow::OnUpdateUI (%d) %s\n",
				event.GetId(), wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() ); 

	IdeOutlineDocument *xdoc = (IdeOutlineDocument *)GetView()->GetDocument(); 

	// See if the linenumber margin needs to grow (135062)
	if (GetMarginWidth(M_LINENUM)!=0) //Make sure margin is visible
		RecalcLineMargin();

	if ( GetConfigBrace() ) // return bracematch flag  125664  
	{
		// fix for 125664, note to self, this brace match ONLY works  
		// backwards, if you attempt a forward BraceMatch, nothing
		// happens. Can we do forward too, yes we can. Brilliant.
		BraceHighlight (wxSTC_INVALID_POSITION, wxSTC_INVALID_POSITION); // Clear previous BraceMatch
		char backward_char = GetCharAt( GetCurrentPos() - 1 ); // get backward match char
		char forward_char = GetCharAt( GetCurrentPos() ); // get forward match char
		if ( (backward_char == '}') || (backward_char == ')') || (backward_char == ']') ) // backward match
		{
			int currentBrace = GetCurrentPos() - 1;
			int matchingBrace = BraceMatch(currentBrace); // find the other end     
			if (matchingBrace != wxSTC_INVALID_POSITION) 
				BraceHighlight(matchingBrace, currentBrace);
			else
				BraceBadLight(currentBrace);
		}
		else if ( (forward_char == '{') || (forward_char == '(') || (forward_char == '[') ) //forward match
		{
			int currentBrace = GetCurrentPos();
			int matchingBrace = BraceMatch(currentBrace); // find the other end     
			if (matchingBrace != wxSTC_INVALID_POSITION) 
				BraceHighlight(matchingBrace, currentBrace);
			else
				BraceBadLight(currentBrace);
		}
	}


	IdeOutlineView *viewx = (IdeOutlineView*)GetView();  // check icon work --- should be done in its own event handler!
	if (viewx && xdoc)                           // because doing it here is a little "heavy"
	{
		if ( GetReadOnly() )
			viewx->ChangeAuiBitmap( EwIconReadOnly );
		else if ( xdoc->IsModified() )
			viewx->ChangeAuiBitmap( EwIconModified );
		else if ( !xdoc->IsModified() )
			viewx->ChangeAuiBitmap( EwIconRegular );

		// report so stuff 
		IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
		if ( frame)
		{
			wxString statustxt = wxString::Format(wxT("%s Ln %d Col %d %s"), 
					GetReadOnly() ? "R" : (xdoc->IsModified()?"*":"W"),
					GetCurrentLine() + 1,
					GetColumn(GetCurrentPos()) + 1,
					GetOvertype() ? "[OVR]" : "[INS]" );	  
			frame->SetStatusText( statustxt, IDE_MODE_FIELD );
		}
	}

	event.Skip(true);
}

void StcOutlineWindow::OnCharAdded(wxStyledTextEvent &event ) 
{
	IdeOutlineDocument* docx = GetStcDocument();
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
		fprintf (stderr, "011 S::OnCharAdded (%d)\n",event.GetId() ); 
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC2 )
		fprintf (stderr, "StcOutlineWindow::OnCharAdded (%d) %s\n",
				event.GetId(), wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() ); 

	// If there's a match count being displayed, clear it 135807
	if (GetMatchCountDisplayed()) {
		IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
		frame->UnisonStatusText( wxT(""), USTATUS_FOREVER );
		SetMatchCountDisplayed ( false );
	}

	// Start a timer to highlight identical words 135807
	if (GetHighlightEnable() && GetHighlightMatch()) StartHighlightTimer(); 

	// 129961 editor indentation issue, make new line match old lines indentation.
	const int line = GetCurrentLine(); // what line we are on now
	int chr = event.GetKey(); //Stc will only add printable chars to the control
	if( chr == '\n' ) // check is Enter has been pressed
	{
		const int indent = line  <  1 ? 0 : GetLineIndentation( line-1 ); // indent on previous line
		if (indent > 0 ) // is the previous line indentation greater than 0
		{              // otherwise we dont have to do anything
			SetLineIndentation(line, indent);  // indent the current line
			GotoPos(GetLineIndentPosition(line));  // and set the caret there
		}
	}
	AdjustHScrollbar(line); //144223
	// Start the timer for type-ahead help 135509
	StartTypeAheadTimer();
}


/*
 * Recalculate the line number margin width
 * based on the current line count to keep 
 * the margin wide enough to hold all characters. (135062)
 */
void StcOutlineWindow::RecalcLineMargin()
{
	IdeOutlineDocument* docx = GetStcDocument();
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
		fprintf (stderr, "013 S::RecalcLineMargin() \n"  ); 
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC2 )
		fprintf (stderr, "StcOutlineWindow::RecalcLineMargin() %s\n", wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() ); 

	int num_lines = GetLineCount();

	if (num_lines != GetPrevLines() ) {
		// Add one char to linecount width to be safe
		int width = TextWidth(wxSTC_STYLE_LINENUMBER,wxString::Format("_%d", num_lines));
		SetMarginWidth(M_LINENUM, width);
		SetPrevLines( num_lines);
		if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
			fprintf (stderr, "013a S::RecalcLineMargin() now has  l=%d w=%d\n", num_lines, width  ); 
	}
}


// something changed ... used to report back to ewdocview framework
void StcOutlineWindow::OnChange(wxStyledTextEvent &event ) 
{
	IdeOutlineDocument* docx = GetStcDocument();
	IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
	if(docx && !frame->GetExtModifDecetLock())
	{
		// MEM 2012-04-16 SPR 142201
		bool detectedExternalMod = false; 
		frame->SetExtModifDecetLock(true);
		docx->DetectExternalModification(detectedExternalMod);
		frame->SetExtModifDecetLock(false);

		IdeOutlineService* os = docx->GetOutlineService();
		if(os)
		{
			os->SetModified();
		}
	}
	// Send an update notification to the Language Server
    if (lspOptions.enable)
        lspManager.OnChange(event);

	event.Skip();
}

/// Only on the GTK+ version. Indicates that the user has dragged a URI  such as a file 
// name or web address onto Scintilla. The container could interpret this as a request to open the file.  
void StcOutlineWindow::OnUriDrop(wxStyledTextEvent &event )  
{
	IdeOutlineDocument* docx = GetStcDocument();
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
		fprintf (stderr, "018 S::OnUriDrop() \n" );

	wxLogMessage( wxT("IdeOutlineView::OnUriDrop() pos=%d,key=%d,mod=%d,modt=%d,str=%s"), 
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
}

void StcOutlineWindow::OnDoDrop(wxStyledTextEvent &event )  
{
	IdeOutlineDocument* docx = GetStcDocument();
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
		fprintf (stderr, "019 S::OnDoDrop() \n" );

	wxLogMessage( wxT("IdeOutlineView::OnDoDrop()  pos=%d,key=%d,mod=%d,modt=%d,str=%s"), 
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
}

void StcOutlineWindow::OnModifyRo(wxStyledTextEvent & )  
{
	IdeOutlineDocument* docx = GetStcDocument();
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
		fprintf (stderr, "020 S::OnModifyRo() \n" );

	IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
	if ( frame)
	{
		frame->UnisonStatusText( "The active document is Read Only." );
	}
	wxBell();
}

/** MouseWheel event, called whenever the mouse wheel is rotated.
  Shift+Mousewheel will scroll by page instead of by n lines.
 */
void StcOutlineWindow::OnMouseWheel(wxMouseEvent& event)
{
	IdeOutlineDocument* docx = GetStcDocument();
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
		fprintf (stderr, "021 S::OnMouseWheel(%d) m2 mode=%d \n", event.GetId(), GetM2PasteMode() );
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC2 )
		fprintf (stderr, "StcOutlineWindow::OnMouseWheel (%d) %s\n",
				event.GetId(), wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() ); 

	if ( GetM2PasteMode() == M2_WHEEL_MODE ) //137694 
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
	else if (event.GetWheelRotation() > 0) {
		LineScroll(0, -GetMousewheelLines() );
	}
	else if (event.GetWheelRotation() < 0) {
		LineScroll(0, GetMousewheelLines() );
	}

	// Handle the smart highlighting 135807
	if (docx && !( docx->internal_debug() & DEBUGSTC_KILL1 ) )
	{
		ClearHighlighting();  // HELP -- THIS CALL SHOULD BE GATED BY GetHighlightEnable()
	}
	else 
		fprintf (stderr, "021 S::OnMouseWheel(%d) ClearHighlighting() disabled \n", event.GetId() );


	if (GetHighlightEnable() && GetHighlightMatch()) {
		HighlightVisibleMatches(m_match_word);
	}
}

/*
 * This gets called after a hold-off time to scan the document
 * and highlight any word matches that are in the current view.  135807
 */
void StcOutlineWindow::OnTimerHighlight (wxTimerEvent &event )
{
	IdeOutlineDocument* docx = GetStcDocument();
	//   if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
	//     fprintf (stderr, "024 S::OTH %d\n", event.GetId() );
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC2 )
		fprintf (stderr, "StcOutlineWindow::OnTimerHighlight (%d) %s\n",
				event.GetId(), wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() ); 

	int mypos         = GetCurrentPos();
	int word_srt      = WordStartPosition(mypos, true);
	int word_end      = WordEndPosition(mypos, true);
	int word_style    = GetStyleAt(mypos);

	if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
		fprintf (stderr, "024- S::OnTimerHighlight(%d)  %d,%d,%d,0x%X\n", event.GetId(), mypos,word_srt,word_end, word_style  );

	m_match_word  = GetTextRange(word_srt,word_end);

	// If the cursor is in an empty space, clear all the matches and exit.
	if (word_srt == word_end) {
		if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
			fprintf (stderr, "024a S::OnTimerHighlight(%d) `%s`\n", event.GetId(), m_match_word.c_str() );
		SetHighlightMatch(false);
		ClearHighlighting();
		return;
	}
	// We're inside a word
	else {
		if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
			fprintf (stderr, "024b S::OnTimerHighlight(%d) 0x%X\n", event.GetId(), word_style );
		// List exceptions here
		// -- don't match words that are comments, numbers, strings, or base c++ keywords
		if (word_style == wxSTC_C_COMMENT ||
				word_style == wxSTC_C_COMMENTLINE ||
				word_style == wxSTC_C_COMMENTDOC ||
				word_style == wxSTC_C_NUMBER ||
				word_style == wxSTC_C_STRING ||
				word_style == wxSTC_C_PREPROCESSOR ||
				word_style == wxSTC_C_WORD) {
			if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
				fprintf (stderr, "024c S:OnTimerHighlight(%d) matched %d\n", event.GetId(), word_style );
			SetHighlightMatch(false);
			ClearHighlighting();
			return;
		}

		// We got a valid word.  Match it!
		else {
			if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
				fprintf (stderr, "024d S::OnTimerHighlight(%d) word: %s style: %d end_styled: %d\n",
						event.GetId(), m_match_word.c_str(), word_style, GetEndStyled() ); 
			ClearHighlighting();
			HighlightVisibleMatches(m_match_word);
		}
	}
}

/*
 * This function will walk through all the visible code and 
 * highlight any words that match the word currently under
 * the cursor.  A quick way to see where something is used.
 * RM 135807
 */
void StcOutlineWindow::HighlightVisibleMatches(const wxString &in_word)
{
	IdeOutlineDocument* docx = GetStcDocument();
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
		fprintf (stderr, "025 S::HighlightVisibleMatches() \n" );
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC2 )
		fprintf (stderr, "StcOutlineWindow::HighlightVisibleMatches (%s) %s\n",
				in_word.c_str(), wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() ); 

	int word_style = 0;  // VG initialized this to 0
	int new_loc    = 0;
	int max_loc    = GetLength();
	int word_sz    = in_word.size();
	int first_line = GetFirstVisibleLine();
	int num_lines  = LinesOnScreen()+1;
	int last_line  = first_line + num_lines;
	int srt_pos = 0, end_pos = 0;

	// If we're not at line 0, back it up one more
	if (first_line) first_line--;

	// Don't go past the EOF
	if (last_line > GetLineCount()) last_line = GetLineCount();

	if (docx && docx->internal_debug() & DEBUGSTC_FUNC2 )
		fprintf(stderr, "StcOutlineWindow::HighlightVisibleMatches() first_line: %d last_line: %d\n", first_line, last_line);

	SetHighlightMatch(true);

	// Search the visible window for matches
	// Need to use DocLineFromVisible() to decode code folding line numbers
	for (int cur_line=first_line; cur_line < last_line; cur_line++) {
		srt_pos = PositionFromLine(DocLineFromVisible(cur_line));
		end_pos = PositionFromLine(DocLineFromVisible(cur_line+1));

		if (end_pos == -1) { // check for EOF
			end_pos = max_loc;
		}
		// Clear any previous highlighting on the line
		StartStyling(srt_pos, STC_SMART_HILIGHTING_MASK);
		SetStyling  (end_pos-srt_pos, 0);

		new_loc = 0;
		while(new_loc != -1){
			new_loc = FindText( srt_pos, end_pos, in_word, wxSTC_FIND_WHOLEWORD | wxSTC_FIND_MATCHCASE );
			if (docx && docx->internal_debug() & DEBUGSTC_FUNC2 )
				fprintf(stderr,"StcOutlineWindow::HighlightVisibleMatches() srt_pos: %d end_pos: %d Match loc: %d\n" , srt_pos, end_pos, new_loc);
			if (new_loc != -1){
				word_style = GetStyleAt(new_loc);
				// List exceptions here
				// -- don't match words that are comments, numbers, strings, or base c++ keywords
				if (word_style != wxSTC_C_COMMENT &&
						word_style != wxSTC_C_COMMENTLINE &&
						word_style != wxSTC_C_COMMENTDOC &&
						word_style != wxSTC_C_NUMBER &&
						word_style != wxSTC_C_STRING &&
						word_style != wxSTC_C_PREPROCESSOR &&
						word_style != wxSTC_C_WORD)
				{ 
					StartStyling(new_loc, STC_SMART_HILIGHTING_MASK);
					SetStyling  (word_sz, STC_SMART_HILIGHTING_MASK);
					if (docx && docx->internal_debug() & DEBUGSTC_FUNC2 )
						fprintf(stderr,"StcOutlineWindow::HighlightVisibleMatches() Match! Line: %d Loc: %d Style: 0x%X\n",
								LineFromPosition(new_loc), new_loc, word_style );
				}
				srt_pos = new_loc + word_sz;
			}
		}
	}
}

/*
 * Clears any smart highlighting in the currently viewable window 135807
 */
void StcOutlineWindow::ClearHighlighting()
{
	IdeOutlineDocument* docx = GetStcDocument();
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC2 )
		fprintf (stderr, "StcOutlineWindow::ClearHighlighting() %s\n",
				wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() ); 

	int first_line = GetFirstVisibleLine();
	int num_lines  = LinesOnScreen()+1;
	int last_line  = first_line + num_lines;
	int max_loc    = GetLength();

	// If we're not at line 0, back it up one more
	if (first_line) first_line--;

	// Don't go past the EOF
	if (last_line > GetLineCount()) last_line = GetLineCount();


	// Clear any highlighting
	// Need to use DocLineFromVisible() to decode code folding line numbers
	for (int cur_line=first_line; cur_line < last_line; cur_line++)
	{
		int srt_pos = PositionFromLine(DocLineFromVisible(cur_line));
		int end_pos = PositionFromLine(DocLineFromVisible(cur_line+1));
		if (end_pos == -1)  // check for EOF
			end_pos = max_loc;
		StartStyling(srt_pos, STC_SMART_HILIGHTING_MASK);
		SetStyling  (end_pos-srt_pos, 0);
	}

	if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
		fprintf (stderr, "026b S::ClearHighlighting()  %d,%d,%d \n", first_line, num_lines, last_line );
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
void StcOutlineWindow::OnWindowScroll (wxScrollWinEvent& event)
{
	IdeOutlineDocument* docx = GetStcDocument();
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
		fprintf (stderr, "027 S::OnWindowScroll (%d) \n", event.GetId());
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC2 )
		fprintf (stderr, "StcOutlineWindow::OnWindowScroll(%d) %s\n",
				event.GetId(), wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() ); 

	wxEventType type = event.GetEventType();
	//wxLogMessage( wxT("OnWindowScroll() type: %d id: %d" ), type, wxEVT_SCROLLWIN_LINEUP);

	if (type == wxEVT_SCROLLWIN_LINEUP && event.GetOrientation() == wxVERTICAL){
		LineScroll(0, -1);
	}
	else if (type == wxEVT_SCROLLWIN_LINEDOWN && event.GetOrientation() == wxVERTICAL) {
		LineScroll(0, 1);
	}
	else if (type == wxEVT_SCROLLWIN_PAGEUP) {
		int num = LinesOnScreen();
		LineScroll(0, -num);
	}
	else if (type == wxEVT_SCROLLWIN_PAGEDOWN) {
		int num = LinesOnScreen();
		LineScroll(0, num);
	}
	else
		event.Skip(); // For dragging the scroll bar

	// Start a timer to highlight identical words 135807
	// 25ms holdoff, in case the user is dragging the scrollbar
	if (GetHighlightEnable()) Start2HighlightTimer();  
}

/*
 * Timer to hold off triggering type-ahead help
 */
void StcOutlineWindow::OnTimerTypeAhead (wxTimerEvent &event ) // 135509
{
	IdeOutlineDocument* docx = GetStcDocument();
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
		fprintf (stderr, "028 S:OnWindowScroll(%d) \n",  event.GetId() );
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC2 )
		fprintf (stderr, "StcOutlineWindow::OnWindowScroll (%d) %s\n",
				event.GetId(), wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() ); 

	int pos = GetCurrentPos();
	if (pos > 0)
	{
		int start = WordStartPosition(pos, true);
		if ((pos - start) > 2 && !AutoCompActive())    // require 3 characters to show auto-complete
		{
			// GTK version crashes if nothing matches, so this check must be made for GTK
			// For MSW, it doesn't crash but it flashes on the screen (also not very nice)
			// confirmed as still a problem, only flashes in wxGTK, VG 3/39/07
		}
	}
}

void StcOutlineWindow::OnUpdateNotification(wxTimerEvent&)
{
    lspManager.FlushNotificationEvents();
}

void StcOutlineWindow::OnCommand(wxCommandEvent& event)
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

bool StcOutlineWindow::Load(const wxString& filename, IdeOutlineService* service)
{
	if (service)
	    service->CreateContextHeader();

    return lspManager.Load(filename);
}

bool StcOutlineWindow::Save(const wxString& filename)
{
    return lspManager.Save(filename);
}

void StcOutlineWindow::Close()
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
void StcOutlineWindow::FoldCode (bool all_levels, bool fold_the_code ) // 136539
{
	IdeOutlineDocument* docx = GetStcDocument();
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
		fprintf (stderr, "029 S::FoldCode() \n" );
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
	Colourise (0, -1);

	// Process the entire file line-by-line
	int lines = GetLineCount();
	for (int i=0; i<lines; i++) {
		int level = GetFoldLevel(i);
		if (level & wxSTC_FOLDLEVELHEADERFLAG){
			// Fold all levels
			if (all_levels && fold_the_code && GetFoldExpanded(i)) {
				ToggleFold(i);        
			}
			// Only fold top levels
			else if (!all_levels && 
					fold_the_code &&
					((level & wxSTC_FOLDLEVELNUMBERMASK) == wxSTC_FOLDLEVELBASE) &&
					GetFoldExpanded(i)) {
				ToggleFold(i);        
			}
			// Expand all levels
			else if (all_levels && !fold_the_code && !GetFoldExpanded(i)) {
				ToggleFold(i);
			}
			// Expand only top levels
			else if (!all_levels && 
					!fold_the_code && 
					((level & wxSTC_FOLDLEVELNUMBERMASK) == wxSTC_FOLDLEVELBASE) &&
					!GetFoldExpanded(i)) {
				ToggleFold(i);
			}
		}
	}
	// Re-run the highlighter to update the window after folding/unfolding
	if (GetHighlightEnable()) StartHighlightTimer();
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
void StcOutlineWindow::ToggleComments()
{
	IdeOutlineDocument* docx = GetStcDocument();
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
		fprintf (stderr, "030 S::ToggleComments() \n" );

	int sel_srt_offset;
	int sel_srt = GetSelectionStart();
	int sel_end = GetSelectionEnd();

	// Check if we have a selection
	if ( sel_end-sel_srt > 0 ) 
	{
		int linenum_srt = LineFromPosition( sel_srt );
		int linenum_end = LineFromPosition( sel_end );

		// Check to see if the user highlighted by dragging in the margin
		// [Cursor would be on a line below the selection]
		if (sel_end == PositionFromLine(linenum_end)) --linenum_end;

		int num_lines   = linenum_end - linenum_srt + 1;

		sel_srt_offset = (sel_srt - PositionFromLine(linenum_srt)) < 2 ? 
			sel_srt - PositionFromLine(linenum_srt) : 2;
		bool all_lines_commented = true;

		// Check to see whether all lines are already commented.
		for (int i=linenum_srt; i <= linenum_end; ++i) {
			wxString line_txt    = GetLine(i);
			wxString trimmed_txt = line_txt.Trim(false); // Trim whitespace from the left
			// Check first two characters for a c++ style comment
			if (trimmed_txt.SubString(0, 1) != wxT("//")) {
				all_lines_commented = false;
				break;
			}
		}

		// Uncomment all the selected lines
		if (all_lines_commented) {
			BeginUndoAction();
			for (int i=linenum_srt; i <= linenum_end; ++i) {
				wxString line_txt   = GetLine(i);
				int first_slash     = line_txt.First('/');
				wxString new_string = line_txt.Remove(first_slash, 2);
				int new_pos = PositionFromLine(i);
				SetCurrentPos(new_pos);
				LineDelete();
				InsertText(GetCurrentPos(), new_string);
				// Re-create the selection so it looks like nothing changed
				SetSelection(sel_srt-sel_srt_offset, sel_end-(2*num_lines));
			}
			EndUndoAction();
		}
		// Comment all the selected lines
		else{
			BeginUndoAction();
			for (int i=linenum_srt; i <= linenum_end; ++i) {
				InsertText( PositionFromLine(i), "//" );
			}
			SetSelection(sel_srt+sel_srt_offset, sel_end+(2*num_lines));
			EndUndoAction();
		}
	}

	// No selection, just toggle the comment on the current line
	else
	{
		int cur_pos = GetCurrentPos();
		int linenum = LineFromPosition( cur_pos );
		int line_srt = PositionFromLine(linenum);
		int line_end = GetLineEndPosition(linenum);
		wxString line_txt = GetLine(linenum);
		line_txt = line_txt.Trim(false); // Trim whitespace from the left

		// Already commented.  Uncomment it now.
		if (line_txt.SubString(0, 1) == wxT("//")) {
			BeginUndoAction();
			int slash_pos = FindText(line_srt, line_end, wxT("//"));
			SetSelection(slash_pos, slash_pos+2);
			ReplaceSelection(wxT(""));
			// To set the cursor position back to where it was
			// use SetSelection() with the same start & stop values
			// because SetCurrentPos() creates a selection for some reason ...
			int offset = cur_pos - slash_pos;
			if (offset <= 0) 
				offset = 0;
			else if (offset >= 2) 
				offset = 2;      
			SetSelection(cur_pos-offset, cur_pos-offset);
			EndUndoAction();
		}
		// Not commented.  Comment it out.
		else{
			BeginUndoAction();
			InsertText( PositionFromLine(linenum), "//" );
			int new_pos = GetCurrentPos();
			int offset  = new_pos - cur_pos;
			if (offset <= 0) offset = 0;
			else if (offset >= 2) offset = 2;
			SetSelection(cur_pos+offset, cur_pos+offset);
			EndUndoAction();
		}
	}
	EnsureVisible(GetCurrentLine()); // Unfold if necessary
}


bool StcOutlineWindow::IsHotSpot(const wxPoint &position){
	int style = GetStyleAt(PositionFromPoint(position));

	if(style == wxSTC_C_PREPROCESSOR ||
			style == wxSTC_C_IDENTIFIER ||
			style == wxSTC_C_WORD2){
		return true;
	}

	return false;
}

void StcOutlineWindow::OnHotSpot(const wxPoint &position){
	if(!IsHotSpot(position)){
		return;
	}
	// We need GP to decide what to do with current word
	IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
	if (frame)
    {
        IdeOutlineDocument* sdoc = GetStcDocument();
        if (sdoc)
        {
            std::string filename = sdoc->GetFilename().c_str();
            int         pos      = PositionFromPoint(position);
            if (lspManager.LineHasInclude(pos))
                lspManager.SendDefinitionRequestt(pos, IDE_STC_ON_HOTSPOT, filename);
            else
                // try online help first
                lspManager.SendSymbolInfoRequest(pos, IDE_STC_ON_HOTSPOT, filename);
        }
    }
}

void StcOutlineWindow::NavigateTo(const wxString &WXUNUSED(fileNameGoTo), int lineNumGoTo, int posGoTo, int wordPos)
{
	FinishHotSpot();

	IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
	StcOutlineWindow *vw = this;//((IdeOutlineView *)(docmgr->GetCurrentView()))->GetEditor();

        posGoTo += vw->PositionFromLine(lineNumGoTo);
		vw->ClearHighlighting();
		if(posGoTo >= 0){
			int numLines  = vw->LinesOnScreen()+1;
			int posLine = vw->LineFromPosition(posGoTo);
			int firstLine = vw->GetFirstVisibleLine();
			int lastLine  = firstLine + numLines - 1;
			int posEnd = vw->WordEndPosition(posGoTo, true);

			if(posLine > lastLine || posLine < firstLine){
				int delta = numLines / 3;

				int visibleLine = 0;

				visibleLine = posLine - delta;

				if(visibleLine > vw->GetLineCount()){
					visibleLine = vw->GetLineCount() - numLines;
				}

				if(visibleLine < 0){
					visibleLine = 0;
				}

				vw->ScrollToLine(visibleLine);

			}

			if(vw->LineFromPosition(posEnd + 1) == posLine){
				posEnd++;
			}else if(vw->LineFromPosition(posEnd) != posLine){
				posEnd = vw->GetLineEndPosition(posLine);
			}

			if(vw == this){
				m_hyperlink_word_start = WordStartPosition(wordPos, true);
			}

			vw->GotoPos(posEnd);// There is no direct way in STC to show the last character of the valiable/function.
			vw->GotoPos(posGoTo);
			vw->StartHotSpotHighlighter(posGoTo);
		}
		frame->RaisePage(vw->GetView());
		vw->SetFocus();
}

void StcOutlineWindow::StartHotSpot(){
	m_hyperlink_clicked = false;
	m_hyperlink_word_start = -1;

	wxPoint point = ScreenToClient(wxGetMousePosition());
	wxMouseEvent dummyMove(wxEVT_MOTION);
	dummyMove.m_controlDown = true;
	dummyMove.m_x = point.x;
	dummyMove.m_y = point.y;
	ProcessEvent(dummyMove);
}

void StcOutlineWindow::FinishHotSpot(){
	m_hyperlink_clicked = false;
	m_hyperlink_word_start = -1;

	wxPoint point = ScreenToClient(wxGetMousePosition());
	wxMouseEvent dummyMove(wxEVT_MOTION);
	dummyMove.m_controlDown = false;
	dummyMove.m_x = point.x;
	dummyMove.m_y = point.y;
	ProcessEvent(dummyMove);
}

void StcOutlineWindow::EnableHyperlinks(bool enable){
	if(m_hyperlink_enabled != enable){
		if(enable){
			StopHighlightTimer(); 
			ClearHighlighting();
		}

		m_hyperlink_enabled = enable;
		StyleSetHotSpot(wxSTC_C_PREPROCESSOR, enable);
		StyleSetHotSpot(wxSTC_C_IDENTIFIER, enable);
		StyleSetHotSpot(wxSTC_C_WORD2, enable);
	}
}

void StcOutlineWindow::StartHotSpotHighlighter(int pos){
	StopHotSpotHighlitghter();

	int word_srt      = WordStartPosition(pos, true);
	int word_end      = WordEndPosition(pos, true);

	m_match_word  = GetTextRange(word_srt,word_end);

	if (word_srt != word_end) {
		StartStyling(word_srt, STC_SMART_HILIGHTING_MASK);
		SetStyling  (word_end - word_srt, STC_SMART_HILIGHTING_MASK);
	}
}

void StcOutlineWindow::StopHotSpotHighlitghter(){
}

void StcOutlineWindow::HideToolTip(){
	m_ttipTimer.Stop();
	m_ttip_once_hidden = true;

	lspManager.GetGui()->HideToolTip();
}

void StcOutlineWindow::StartToolTipTimer(){
	IdeOutlineView *viewx = (IdeOutlineView*)GetView(); 
	IdeOutlineDocument* docx = NULL;

	if (viewx)
		docx = (IdeOutlineDocument*)viewx->GetDocument();

	bool debuggerOnBreak = false;

	ewDocManager *docmgr = (docx ? docx->GetDocumentManager() : 0);
	IdeDebugDocument *debugdoc = NULL;
	if(docmgr)
		debugdoc = (IdeDebugDocument*)docmgr->FindDocument("DebugService", ewDOCVIEW_SERVICE ); 
	if (debugdoc && (debugdoc->PollState() == EVM_DebuggerTargetStopped))
	{
		debuggerOnBreak = true;
	}

	if (lspOptions.enableToolTips && !m_ttip_once_hidden && !debuggerOnBreak) {
		if(m_ttip_exit_point == wxPoint(-1,-1)){
			m_ttipTimer.Start(lspOptions.toolTipDelay, wxTIMER_ONE_SHOT);
		}else{
			wxPoint mousePos = ScreenToClient(wxGetMousePosition());

			double distance = sqrt( pow(((double)(mousePos.x - m_ttip_exit_point.x)), 2) +
					pow(((double)(mousePos.y - m_ttip_exit_point.y)), 2));

			if(distance > (double)m_ttip_move_radius){
				HideToolTip();
			}
		}
	}
}

void StcOutlineWindow::OnToolTipTimer(wxTimerEvent& WXUNUSED(event)){
	wxPoint mousePos = ScreenToClient(wxGetMousePosition());

	if(m_ttip_exit_point == wxPoint(-1,-1)){
		m_ttip_exit_point = mousePos;
	}

	int position = PositionFromPointClose(m_ttip_exit_point.x, m_ttip_exit_point.y);
	lspManager.SendHoverRequest(position);
}

/**  class IdeOutlineView constructor 
 */

IdeOutlineView::IdeOutlineView():
	ewView(),
	m_midPanel(NULL),
	m_configWindow(NULL),
	current_icon(EwIconBlack),
	m_bSelectedLines(false)
{
}

IdeOutlineView::~IdeOutlineView() 
{
	SetWindow(NULL); 
	m_midPanel = NULL;
}

StcOutlineWindow *IdeOutlineView::GetEditor()
{
	if(m_midPanel != NULL)
		return m_midPanel->m_stc;

	return NULL;
}

/** OnCreate()  ewDocManager or ewDocument creates a ewView via an
  ewDocTemplate. Just after the ewDocTemplate creates the ewView, 
  it calls ewView::OnCreate. In its OnCreate member function, the
  ewView can create a ewDocChildFrame or a derived class. This 
  ewDocChildFrame provides user interface elements to view and/or 
  edit the contents of the ewDocument. By default, simply returns 
  true. If the function returns false, the view will be deleted. 
 */
bool IdeOutlineView::OnCreate( ewDocument *doc, signed int ) // flags)
{
	IdeOutlineDocument* docx = (IdeOutlineDocument*)doc;
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
		fprintf (stderr, "032 V::OnCreate() \n");
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC2 )
		fprintf (stderr, "IdeOutlineView::OnCreate()  %s\n",
				wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() ); 

	bool addpageselect = false;
	IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
	if (frame)
	{
		frame->ShowImmediateNotebook();
		if(frame->GetSettings())
		{
			addpageselect = frame->GetSettings()->GetBool("/Aui/AddPageSelect");
		}
	}

	wxAuiNotebook *farm = (wxAuiNotebook *)wxWindow::FindWindowById(IDE_IMMEDIATEFARM);
	if (farm && doc)
	{
        SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
		if ( tryShmLock && UnisonCanAccessSharedMemory() ) // is the semaphore avaliable?)
		{
			UTL_ImmediateMode *imo = GetContext();
			if(imo)
			{
				wxFileName fn(imo->getImmediateFilePath());
				wxString title = fn.GetFullName();
				m_midPanel = new(std::nothrow) IdeOutlinePanel(farm, this);
				SetWindow(m_midPanel);
				farm->AddPage( m_midPanel, title, addpageselect ); 
				SetupCMode();
				return true; // success
			}
		}
	}
	return false; // didnt work
}

/** Override this function to render the view on the given device context. */
void IdeOutlineView::OnDraw(wxDC *)
{
}

void IdeOutlineView::SetObject(UTL_ImmediateMode *ol, int do_what)
{
	if ( !UnisonCanAccessSharedMemory() )
	{
		IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
		if ( frame )frame->SetStatusText(_T(AtSrcBrkptString(ASB_USER)));
		else wxLogMessage(wxT(AtSrcBrkptString(ASB_DEBUG)));
		return;
	}
	IdeOutlineDocument* docx = (IdeOutlineDocument*)GetDocument();

	if (  ol &&  docx )
	{
		bool tooltips_enabled = true;
		signed int tooltips_delay = 1000;

		IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
		if ( frame && frame->GetSettings() )
		{
			tooltips_enabled =  frame->GetShowToolTips();
			tooltips_delay = frame->GetSettings()->GetLong("/Appearance/ToolTips/Delay");
		}
		if(m_configWindow)
		{
			m_configWindow->SetDotMessage(getLoadFromPath(ol));
		}

		if ( do_what & IdeOutlineConfigWindow::OC_REBUILD_ALL )
		{
			if(m_configWindow)
			{
				m_configWindow->SetLinkedFilename(docx->GetLibraryName());
				m_configWindow->SetBuildPath(docx->GetBuildPath());
				m_configWindow->SetSourceFilePath(docx->GetSourcePath());
			}

			RebuildItemsList(GetLibraryPathsID());
		}

		if (do_what & IdeOutlineConfigWindow::OC_REBUILD_ALL || do_what & IdeOutlineConfigWindow::OC_CONFIG_CHANGED )
		{
			RebuildItemsList(GetIncludePathsID());
			RebuildItemsList(GetLibraryPathsID());
			RebuildItemsList(GetCompilerFlagsID());
			RebuildItemsList(GetLibraryFlagsID());
		}

		if(m_configWindow)
		{
			m_configWindow->SetToolTipEnable(tooltips_enabled,tooltips_delay );
		}
	}

}

/** Implements closing behaviour. The default implementation calls 
  ewDocument::Close to close the associated document. Does not delete 
  the view. The application may wish to do some cleaning up operations 
  in this function, if a call to ewDocument::Close succeeded. For 
  example, if your views all share the same window, you need to 
  disassociate the window from the view and perhaps clear the window. 
  If deleteWindow is true, delete the frame associated with the view. 
 */

// This gets called by the docmanager's updatemenus
exIdHandles IdeOutlineView::GetToolbarHandles()
{
	IdeOutlineDocument* docx = (IdeOutlineDocument*)GetDocument();
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
		fprintf (stderr, "034 V::GetToolbarHandles() \n");
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC2 )
		fprintf (stderr, "IdeOutlineView::GetToolbarHandles ()  %s\n",
				wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() ); 

	exIdHandles viewToolbarHandles;
	bool compileInProcess = UnisonCompileInProcess();
	bool amCurrentView = GetDocument() == GetDocumentManager()->GetCurrentDocument(); 

	if(amCurrentView)
	{
		viewToolbarHandles.Add(CUT_MENU_ID );
		viewToolbarHandles.Add(COPY_PRIMARY_MENU_ID );
		viewToolbarHandles.Add(PASTE_MENU_ID );

		if (!compileInProcess)
		{  
			viewToolbarHandles.Add(SAVE_MENU_ID);
			viewToolbarHandles.Add(SAVEAS_MENU_ID);
		}

		viewToolbarHandles.Add(UNDO_MENU_ID );
		viewToolbarHandles.Add(REDO_MENU_ID );
	}

	return viewToolbarHandles;
}

// this gets called by the doc manager's updatetoolbars
exIdHandles IdeOutlineView::GetMenuHandles()
{
	IdeOutlineDocument* docx = (IdeOutlineDocument*)GetDocument();
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
		fprintf (stderr, "035 V::GetMenuHandles() \n");
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC2 )
		fprintf (stderr, "IdeOutlineView::GetMenuHandles ()  %s\n",
				wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() ); 

	bool compileInProcess = UnisonCompileInProcess();
	bool amCurrentView = GetDocument() == GetDocumentManager()->GetCurrentDocument(); 

	exIdHandles viewMenuHandles;

	if(amCurrentView)
	{
		viewMenuHandles.Add(GOTO_MENU_ID);
		viewMenuHandles.Add(LINENUMBERS_MENU_ID);

		viewMenuHandles.Add( ZOOMIN_ID );
		viewMenuHandles.Add( ZOOMOUT_ID );

		viewMenuHandles.Add(CUT_MENU_ID);
		viewMenuHandles.Add(CUT_LINE_MENU_ID);
		viewMenuHandles.Add(COPY_PRIMARY_MENU_ID);
		viewMenuHandles.Add(COPY_LINE_MENU_ID);
		viewMenuHandles.Add(DUPLICATE_LINE_MENU_ID); //135807
		viewMenuHandles.Add(PASTE_MENU_ID);
		viewMenuHandles.Add(SELECTALL_MENU_ID);

		if (!compileInProcess)
		{  
			viewMenuHandles.Add(SAVE_MENU_ID );
			viewMenuHandles.Add(SAVEAS_MENU_ID);
		}
		
		viewMenuHandles.Add(REDO_MENU_ID );
		viewMenuHandles.Add(UNDO_MENU_ID );
	}

	return viewMenuHandles;
}

// something else called this to update specific menu items based upon the system and document state
void IdeOutlineView::UpdateMenus()
{
	IdeOutlineDocument* docx = (IdeOutlineDocument*) GetDocument();
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
		fprintf (stderr, "036 V::UpdateMenus() \n" );
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC2 )
		fprintf (stderr, "IdeOutlineView::UpdateMenus ()  %s\n",
				wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() ); 

	bool compileInProcess = UnisonCompileInProcess();
	bool amCurrentView = GetDocument() == GetDocumentManager()->GetCurrentDocument(); 

	ex_menubar_manager * menu_bar_manager = GetDocumentManager()->GetMenuManager();
	exIdHandles viewMenuHandles;
	if(menu_bar_manager && amCurrentView)
	{
		viewMenuHandles.Empty();
		viewMenuHandles.Add(SAVE_MENU_ID );
		viewMenuHandles.Add(SAVEAS_MENU_ID);
		if (!compileInProcess)
		{  
			menu_bar_manager->enable_on(viewMenuHandles);
		}
		else
		{
			menu_bar_manager->enable_off(viewMenuHandles);
		}
	}
}

// something else called this to update specific toolbar items based upon the system and document state
void IdeOutlineView::UpdateToolbars()
{
	IdeOutlineDocument* docx = (IdeOutlineDocument*) GetDocument();
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
		fprintf (stderr, "037 V::UpdateToolbars() \n" );
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC2 )
		fprintf (stderr, "IdeOutlineView::UpdateToolbars()  %s\n",
				wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() ); 

	bool compileInProcess = UnisonCompileInProcess();
	bool amCurrentView = GetDocument() == GetDocumentManager()->GetCurrentDocument(); 

	ex_toolbar_manager * tool_bar_manager = GetDocumentManager()->GetToolbarManager();
	if(tool_bar_manager && amCurrentView)
	{
		exIdHandles viewMenuHandles;

		viewMenuHandles.Empty();
		viewMenuHandles.Add(SAVE_MENU_ID );
		viewMenuHandles.Add(SAVEAS_MENU_ID);
		if (!compileInProcess)
		{  
			tool_bar_manager->enable_on(viewMenuHandles);
		}
		else
		{
			tool_bar_manager->enable_off(viewMenuHandles);
		}
	}

	ewDocManager * docmgr = GetDocumentManager();
	//bool isDebug = false;
	if(docmgr)
	{
		IdeDebugDocument *debugdoc = (IdeDebugDocument*)docmgr->FindDocument("DebugService", ewDOCVIEW_SERVICE );
		/*if(debugdoc && (debugdoc->PollState() == EVM_DebuggerTargetStopped))
			isDebug = true;*/
	}
	bool canAccessSM = UnisonCanAccessSharedMemory();
	bool canExecGhost = UnisonCanExecGhost();
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	bool shmSemaphore = tryShmLock;

	m_midPanel->m_btnExecute->Enable( canAccessSM && EV_CURTP->AtBreakPoint() );
	m_midPanel->m_btnConfig->Enable( canAccessSM && canExecGhost && shmSemaphore );
	m_midPanel->m_btnSaveAs->Enable( canAccessSM && canExecGhost && shmSemaphore );
}

/** Called when the view should be updated. sender is a pointer to 
    the view that sent the update request, or NULL if no single view 
    requested the update (for instance, when the document is opened).
*/
void IdeOutlineView::OnUpdate(ewView *, wxObject *hint )
{
	IdeOutlineDocument* docx = (IdeOutlineDocument*)GetDocument();
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
		fprintf (stderr, "038 V::OnUpdate() \n" );
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC2 )
		fprintf (stderr, "IdeOutlineView::OnUpdate()  %s\n",
				wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() );

	exVIEW_REASON reason = exVIEW_REASON_NO;
	if (hint) 
	{
		std::intptr_t ireason = reinterpret_cast<std::intptr_t>(hint);
		reason = (exVIEW_REASON)ireason;
	}

	if(reason == exVIEW_REASON_CONFIG_ANY && GetWindow())
	{
		StcOutlineWindow *stc = NULL;
		if(m_midPanel)
			stc = m_midPanel->m_stc;

		if(stc)
		{
			stc->SetupCMode();
			stc->ApplyConfig();
		}
	}

	UpdateMenus();
	UpdateToolbars();
}

bool IdeOutlineView::OnClose( bool deleteWindow )
{
	IdeOutlineDocument* docx = (IdeOutlineDocument*)GetDocument();
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
		fprintf (stderr, "039 V::OnClose() \n" );
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC2 )
		fprintf (stderr, "IdeOutlineView::OnClose ()  %s\n",
				wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() );

	Activate(false);

	if (deleteWindow)
	{ 
		wxAuiNotebook *immediatefarm = (wxAuiNotebook *)wxWindow::FindWindowById(IDE_IMMEDIATEFARM);
		IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);

		if(immediatefarm)
		{
			if(m_configWindow)
			{
				int pageConfig = immediatefarm->GetPageIndex(m_configWindow);
				if (pageConfig >= 0 )
				{
					immediatefarm->DeletePage(pageConfig);
				}
			}
			// According to comment for IdeFrame::OnNotebookPageClose
			// I need to look for a value in GetWindow which will be NULL if user close the window using x button
			// and it is not equal to NULL if user removes the object and it's window get automatically closed
			if(m_midPanel && GetWindow() != NULL)
			{
				int page = immediatefarm->GetPageIndex(m_midPanel);
				if(page >= 0)
				{
					immediatefarm->DeletePage(page);
					SetWindow(NULL);
				}
			}
			if(frame)
			{
				frame->HideImmediateNotebookPane();
			}
		}
	}

	return true;
}


//< for aui gui changes 
void IdeOutlineView::ChangeAuiTitle( const wxString &str )  
{
	IdeOutlineDocument* docx = (IdeOutlineDocument*)GetDocument();
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
		fprintf (stderr, "040 V::ChangeAuiTitle() \n" );
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC2 )
		fprintf (stderr, "IdeOutlineView::ChangeAuiTitle ()  %s\n",
				wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() );

	// lookup just wtf this things is...
	wxAuiNotebook* ctrl = (wxAuiNotebook*)m_midPanel->GetParent();
	if (ctrl && GetEditor() != NULL )
	{
		int page = ctrl->GetPageIndex(m_midPanel);
		if ( page >= 0 )
		{
			ctrl->SetPageText ( page, str );
		}
	}
}

void IdeOutlineView::ChangeAuiBitmap( ewViewIcons whichicon ) //< for aui gui changes
{
	IdeOutlineDocument* docx = (IdeOutlineDocument*)GetDocument();
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
		fprintf (stderr, "041 V::ChangeAuiBitmap() \n" );
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC2 )
		fprintf (stderr, "IdeOutlineView::ChangeAuiBitmap ()  %s\n",
				wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() );

	if ( current_icon == whichicon ) return;  // only call on changes

	// lookup just wtf this things is...
	wxAuiNotebook* ctrl = (wxAuiNotebook*)m_midPanel->GetParent();
	if (ctrl && GetEditor() != NULL )
	{
		int page = ctrl->GetPageIndex(m_midPanel);
		if ( page >= 0 )
		{
			wxBitmap m_bitmap = wxNullBitmap;
			switch ( whichicon )
			{
				case EwIconRegular: m_bitmap = wxBitmap(tab_regular_xpm); break;
				case EwIconModified : m_bitmap = wxBitmap(tab_modified_xpm ); break;
				case EwIconReadOnly : m_bitmap = wxBitmap(tab_readonly_xpm ); break;
				case EwIconCaution : m_bitmap = wxBitmap(tab_caution_xpm ); break;
				case EwIconBlack : m_bitmap = wxBitmap(tab_black_xpm ); break;
				case EwIconGreen : m_bitmap = wxBitmap(tab_green_xpm ); break;
				case EwIconBlue : m_bitmap = wxBitmap(tab_blue_xpm ); break;
				case EwIconMagenta : m_bitmap = wxBitmap(tab_magenta_xpm ); break;
				default : break;
			}
			if ( !m_bitmap.IsOk() ) 
				m_bitmap = wxArtProvider::GetBitmap( wxART_MISSING_IMAGE );

			//  wxBitmap wuz = ctrl->GetPageBitmap( page);
			//    if (wuz.IsOk() ) // need to clear it ??? that woould be stoopid.
			//       ctrl->SetPageBitmap  ( page,  wxNullBitmap  );

			current_icon = whichicon;  
			ctrl->SetPageBitmap ( page, m_bitmap );
		}
	}
}

/** Called when the filename has changed. The default implementation 
  constructs a suitable title and sets the title of the view frame
  (if any).
 */
void IdeOutlineView::OnChangeFilename()
{
	IdeOutlineDocument* docx = (IdeOutlineDocument*)GetDocument();
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC1 )
		fprintf (stderr, "042 V::OnChangeFilename() \n" );
	if (docx && docx->internal_debug() & DEBUGSTC_FUNC2 )
		fprintf (stderr, "IdeOutlineView::OnChangeFilename()  %s\n",
				wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() );

	// GetFrame can return wxWindow rather than wxTopLevelWindow due to
	// generic MDI implementation so use SetLabel rather than SetTitle.
	// It should cause SetTitle() for top level windows.
	if (GetEditor() && GetDocument())
	{
        SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
		if ( tryShmLock && UnisonCanAccessSharedMemory() ) // is the semaphore avaliable?)
		{
			UTL_ImmediateMode *imo = GetContext();
			if(imo)
			{
				wxFileName fn(imo->getImmediateFilePath());
				wxString title = fn.GetFullName();
				GetEditor()->SetName(title);
				// this should get back to the editorfarm page somehow, and now does
				ChangeAuiTitle( title ) ;
			}
		}
	}
}


void IdeOutlineView::SetupCMode()
{
	StcOutlineWindow *stc = NULL;
	if(m_midPanel)
		stc = m_midPanel->m_stc;

	if(stc)
	{
		stc->SetupCMode();
	}
}

// Config window interface
void IdeOutlineView::SetDirectory(int whichId, const wxString &path, bool convertToRelative)
{
	IdeOutlineDocument* doc = (IdeOutlineDocument*)GetDocument();
	if( doc == NULL || whichId >= 0 || !UnisonCanAccessSharedMemory() )
		// Non negative value for whichId means that it is not constructed using wxID_ANY
		return;

    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if ( tryShmLock ) // is the semaphore avaliable?)
	{
		UTL_ImmediateMode *imo = GetContext();
		if(m_configWindow && imo && whichId == GetBuildPathID())
		{
			wxString buildPath = path;

			// Strange variable name, it does not reflect what it does - copied from AppLibView::SetBuildPath
			if ( convertToRelative )
			{
				if ( buildPath.Last() != '/' )
				{
					buildPath += '/';
				}
				buildPath = ConvertFilePath(imo, buildPath, convertToRelative);
			}
			if(m_configWindow)
			{
				m_configWindow->SetBuildPath(path);
			}
			doc->SetBuildPath(buildPath);
		}
		else if (m_configWindow && whichId == GetLibraryNameID())
		{
			if(m_configWindow)
			{
				m_configWindow->SetLinkedFilename(path);
			}
			doc->SetLibraryName(path);
		}
		else if (m_configWindow && whichId == GetSourcePathID())
		{
			if(m_configWindow)
			{
				m_configWindow->SetSourceFilePath(path);
			}
			doc->SetSourcePath(path);
		}
	}
}

void IdeOutlineView::DoUpdateViews()
{
}

bool IdeOutlineView::AddItems( int whichList, const wxArrayString& itemArray, bool convertToRelative)
{
	if ( !UnisonCanAccessSharedMemory() )
	{
		IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
		if ( frame )frame->SetStatusText(_T(AtSrcBrkptString(ASB_USER)));
		else wxLogMessage(wxT(AtSrcBrkptString(ASB_DEBUG)));
		return false;
	}

	bool doRebuild = false;
	if ( whichList == GetIncludePathsID() ||
			whichList == GetLibraryPathsID() )
	{
		doRebuild = addDirectories(whichList, itemArray, convertToRelative);
	}
	else if ( whichList == GetCompilerFlagsID() ||
			whichList == GetLibraryFlagsID() )
	{
		doRebuild = addFlags(whichList, itemArray);
	}

	if ( doRebuild )
	{
		RebuildItemsList(whichList);
		DoUpdateViews();
	}
	return doRebuild;
}

UTL_ImmediateMode * IdeOutlineView::GetContext()
{
	if(GetDocument() == NULL){
		return NULL;
	}

	IdeOutlineDocument *tdoc = (IdeOutlineDocument *) GetDocument();
	return tdoc->GetObject();
}


bool IdeOutlineView::addDirectories( int whichList, const wxArrayString& itemArray, bool convertToRelative)
{
	IdeOutlineDocument* docx = (IdeOutlineDocument*)GetDocument();

	if ( docx == NULL || itemArray.IsEmpty() || whichList == wxNOT_FOUND || !UnisonCanAccessSharedMemory() )
	{
		return false;
	}

	bool doRebuild = false;
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if ( tryShmLock ) // is the semaphore avaliable?)
	{
		UTL_ImmediateMode *imo = GetContext();
		if(imo)
		{
			int num_items = itemArray.GetCount();
			for ( int ii = 0; ii < num_items; ii++ )
			{
				if ( !itemArray[ii].IsEmpty() )
				{
					wxString path = itemArray[ii];

					// if we're told to convert it , then convert it
					if ( convertToRelative )
					{
						if ( path.Last() != '/' )
						{
							path += '/';
						}
						path = ConvertFilePath(imo, path, convertToRelative);
					}

					if ( whichList == GetIncludePathsID() )
					{
						// tell the object to take the string as given
						doRebuild = true;
						imo->addIncludePath(path.c_str());
					}
					else if ( whichList ==  GetLibraryPathsID() )
					{
						// tell the object to take the string as given
						doRebuild = true;
						imo->addLinkerPath(path.c_str());
					}
				}
			}
		}
	}
	return doRebuild;	
}

bool IdeOutlineView::addFlags( int whichList, const wxArrayString& itemArray)
{
	IdeOutlineDocument* docx = (IdeOutlineDocument*)GetDocument();

	if ( docx == NULL ||  itemArray.IsEmpty() || whichList == wxNOT_FOUND || !UnisonCanAccessSharedMemory() )
	{
		return false;
	}
	bool doRebuild = false;
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if ( tryShmLock ) // is the semaphore avaliable?)
	{
		UTL_ImmediateMode *imo = GetContext();
		if(imo)
		{
			int num_items = itemArray.GetCount();
			for ( int ii = 0; ii < num_items; ii++ )
			{
				if ( !itemArray[ii].IsEmpty() )
				{
					if ( whichList == GetCompilerFlagsID() )
					{
						doRebuild = true;
						imo->addCompilerFlag(itemArray[ii].c_str());
					}
					else if ( whichList == GetLibraryFlagsID() )
					{
						doRebuild = true;
						imo->addLinkerFlag(itemArray[ii].c_str());
					}
				}
			}
		}
	}
	return doRebuild;
}

void IdeOutlineView::ReplaceItem( int whichList, const wxString& itemText, signed int index)
{
	if ( !UnisonCanAccessSharedMemory() )
	{
		IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
		if ( frame )frame->SetStatusText(_T(AtSrcBrkptString(ASB_USER)));
		else wxLogMessage(wxT(AtSrcBrkptString(ASB_DEBUG)));
		return;
	}

	bool doRebuild = false;
	if ( whichList == GetIncludePathsID() ||
			whichList == GetLibraryPathsID() )
	{
		doRebuild = replaceDirectory(whichList, itemText, index);
	}
	else if ( whichList == GetCompilerFlagsID() ||
			whichList == GetLibraryFlagsID() )
	{
		doRebuild = replaceFlag(whichList, itemText, index);
	}
	if ( doRebuild )
	{
		RebuildItemsList(whichList);
		DoUpdateViews();
	}
}
bool IdeOutlineView::replaceDirectory( int whichList, const wxString& itemText, signed int index)
{
	IdeOutlineDocument* docx = (IdeOutlineDocument*)GetDocument();

	if ( docx == NULL || itemText.IsEmpty() || whichList == wxNOT_FOUND || index == wxNOT_FOUND || !UnisonCanAccessSharedMemory() )
	{
		return false;
	}
	bool doRebuild = false;
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if ( tryShmLock ) // is the semaphore avaliable?)
	{
		UTL_ImmediateMode *imo = GetContext();
		if(imo)
		{
			if ( whichList ==  GetLibraryPathsID() )
			{
				doRebuild = true;
				imo->replaceLinkerPath(index, itemText.c_str());
			}
			else if ( whichList == GetIncludePathsID() )
			{
				doRebuild = true;
				imo->replaceIncludePath(index, itemText.c_str());
			}
		}
	}
	return doRebuild;
}
bool IdeOutlineView::replaceFlag( int whichList, const wxString& itemText, signed int index)
{
	IdeOutlineDocument* docx = (IdeOutlineDocument*)GetDocument();

	if (docx == NULL || itemText.IsEmpty() || whichList == wxNOT_FOUND || index == wxNOT_FOUND || !UnisonCanAccessSharedMemory() )
	{
		return false;
	}
	bool doRebuild = false;
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if ( tryShmLock ) // is the semaphore avaliable?)
	{
		UTL_ImmediateMode *imo = GetContext();
		if(imo)
		{
			if ( whichList == GetCompilerFlagsID() )
			{
				doRebuild = true;
				imo->replaceCompilerFlag(index, itemText.c_str());
			}
			else if ( whichList == GetLibraryFlagsID() )
			{
				doRebuild = true;
				imo->replaceLinkerFlag(index, itemText.c_str());
			}
		}
	}
	return doRebuild;
}

bool IdeOutlineView::RemoveItem(int whichList, signed int whichItem, bool updateView)
{
	if ( !UnisonCanAccessSharedMemory() )
	{
		IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
		if ( frame )frame->SetStatusText(_T(AtSrcBrkptString(ASB_USER)));
		else wxLogMessage(wxT(AtSrcBrkptString(ASB_DEBUG)));
		return false;
	}

	bool doRebuild = false;
	if ( whichList == GetIncludePathsID() ||
			whichList == GetLibraryPathsID() )
	{
		doRebuild = removeDirectory(whichList, whichItem);
	}
	else if ( whichList == GetCompilerFlagsID() ||
			whichList == GetLibraryFlagsID() )
	{
		doRebuild = removeFlag(whichList, whichItem);
	}

	if ( doRebuild && updateView )
	{
		RebuildItemsList(whichList);
		DoUpdateViews();
	}
	return doRebuild;
}

bool IdeOutlineView::removeDirectory(int whichList, signed int whichItem)
{
	IdeOutlineDocument* docx = (IdeOutlineDocument*)GetDocument();
	if (docx == NULL || whichList == wxNOT_FOUND || whichItem == wxNOT_FOUND )
	{
		return false;
	}
	bool doRebuild = false;
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if ( tryShmLock || !UnisonCanAccessSharedMemory() ) // is the semaphore avaliable?)
	{
		UTL_ImmediateMode *imo = GetContext();
		if(imo)
		{

			if ( whichList == GetIncludePathsID() )
			{
				doRebuild = true;
				imo->removeIncludePath(whichItem);
			}
			else if ( whichList ==  GetLibraryPathsID() )
			{
				doRebuild = true;
				imo->removeLinkerPath(whichItem);
			}
		}
	}
	return doRebuild;
}

bool IdeOutlineView::removeFlag(int whichList, signed int whichItem)
{
	IdeOutlineDocument* docx = (IdeOutlineDocument*)GetDocument();
	if (docx == NULL || whichList == wxNOT_FOUND || whichItem == wxNOT_FOUND || !UnisonCanAccessSharedMemory() )
	{
		return false;
	}
	bool doRebuild = false;
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if ( tryShmLock ) // is the semaphore avaliable?)
	{
		UTL_ImmediateMode *imo = GetContext();
		if(imo)
		{

			if ( whichList == GetCompilerFlagsID() )
			{
				doRebuild = true;
				imo->removeCompilerFlag(whichItem);
			}
			else if ( whichList == GetLibraryFlagsID() )
			{
				doRebuild = true;
				imo->removeLinkerFlag(whichItem);
			}
		}
	}

	return doRebuild;
}

bool IdeOutlineView::MoveItems( int whichList, int from_item, int num_items, int to_item, bool updateView)
{
	if ( !UnisonCanAccessSharedMemory())
	{
		IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
		if ( frame )frame->SetStatusText(_T(AtSrcBrkptString(ASB_USER)));
		else wxLogMessage(wxT(AtSrcBrkptString(ASB_DEBUG)));
		return false;
	}
	bool doRebuild = false;

	if ( whichList == GetIncludePathsID() ||
			whichList == GetLibraryPathsID() )
	{
		doRebuild = moveDirectory(whichList, from_item, num_items, to_item);
	}
	else if ( whichList == GetCompilerFlagsID() ||
			whichList == GetLibraryFlagsID() )
	{
		doRebuild = moveFlag(whichList, from_item, num_items, to_item);
	}

	if ( doRebuild && updateView )
	{
		RebuildItemsList(whichList);
		DoUpdateViews();
	}
	return doRebuild;
}

bool IdeOutlineView::moveDirectory(int whichList, int from_item, int num_items, int to_item)
{
	if ( whichList == wxNOT_FOUND || from_item == wxNOT_FOUND || num_items == 0 )
	{
		return false;
	}
	bool doRebuild = false;
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if ( tryShmLock || !UnisonCanAccessSharedMemory() ) // is the semaphore avaliable?)
	{
		UTL_ImmediateMode *imo = GetContext();
		if(imo)
		{
			if ( whichList ==  GetLibraryPathsID() )
			{
				doRebuild = true;
				imo->moveLinkerPath(from_item, num_items, to_item);
			}
			else if ( whichList == GetIncludePathsID() )
			{
				doRebuild = true;
				imo->moveIncludePath(from_item, num_items, to_item);
			}
		}
	}
	return doRebuild;
}

bool IdeOutlineView::moveFlag( int whichList, int from_item, int num_items, int to_item)
{
	if ( whichList == wxNOT_FOUND || from_item == wxNOT_FOUND || num_items == 0 )
	{
		return false;
	}
	bool doRebuild = false;
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if ( tryShmLock || !UnisonCanAccessSharedMemory() ) // is the semaphore avaliable?)
	{
		UTL_ImmediateMode *imo = GetContext();
		if(imo)
		{
			if ( whichList == GetCompilerFlagsID() )
			{
				doRebuild = true;
				imo->moveCompilerFlag(from_item, num_items, to_item);
			}
			else if ( whichList == GetLibraryFlagsID() )
			{
				doRebuild = true;
				imo->moveLinkerFlag(from_item, num_items, to_item);
			}
		}
	}
	return doRebuild;
}

int IdeOutlineView::GetNumItems(int whichList)
{
	IdeOutlineDocument* docx = (IdeOutlineDocument*)GetDocument();

	if( whichList == wxNOT_FOUND || docx == NULL)
	{
		return 0;
	}

	if ( whichList == GetCompilerFlagsID() )
	{
		return docx->m_compilerFlags.GetCount();
	}
	else if ( whichList == GetLibraryFlagsID() )
	{
		return docx->m_libraryFlags.GetCount();
	}
	else if ( whichList == GetLibraryPathsID() )
	{
		return docx->m_libraryPaths.GetCount();
	}
	else if ( whichList == GetIncludePathsID() )
	{
		return docx->m_includePaths.GetCount();
	}
	return 0;
}

int IdeOutlineView::GetIncludePathsID()
{
	if( m_configWindow == NULL)
	{
		return 0;
	}

	return m_configWindow->GetChildId(IdeOutlineConfigWindow::CHILD_INCLUDE_PATHS);
}
int IdeOutlineView::GetLibraryPathsID()
{
	if( m_configWindow == NULL)
	{
		return 0;
	}

	return m_configWindow->GetChildId(IdeOutlineConfigWindow::CHILD_LIB_PATHS);
}
int IdeOutlineView::GetCompilerFlagsID()
{
	if( m_configWindow == NULL)
	{
		return 0;
	}

	return m_configWindow->GetChildId(IdeOutlineConfigWindow::CHILD_COMPILER_FLAGS);
}
int IdeOutlineView::GetLibraryFlagsID()
{
	if( m_configWindow == NULL)
	{
		return 0;
	}

	return m_configWindow->GetChildId(IdeOutlineConfigWindow::CHILD_LINKER_FLAGS);
}
int IdeOutlineView::GetBuildPathID()
{
	if( m_configWindow == NULL)
	{
		return 0;
	}

	return m_configWindow->GetChildId(IdeOutlineConfigWindow::CHILD_BUILD_PATH);
}
int IdeOutlineView::GetLibraryNameID()
{
	if( m_configWindow == NULL)
	{
		return 0;
	}

	return m_configWindow->GetChildId(IdeOutlineConfigWindow::CHILD_LIB_NAME);
}
int IdeOutlineView::GetSourcePathID()
{
	if( m_configWindow == NULL)
	{
		return 0;
	}

	return m_configWindow->GetChildId(IdeOutlineConfigWindow::CHILD_SOURCE_PATH);
}

wxString IdeOutlineView::GetItemText(int listId, signed int item, int WXUNUSED(col))
{
	IdeOutlineDocument* docx = (IdeOutlineDocument*)GetDocument();
	if ( docx == NULL || m_configWindow == NULL ||
			item == wxNOT_FOUND || listId == wxNOT_FOUND )
	{
		return wxEmptyString;
	}

	if ( listId == GetCompilerFlagsID() )
	{
		return item < GetNumItems(listId) ? docx->m_compilerFlags[item]: wxString(wxEmptyString);
	}
	else if ( listId == GetLibraryFlagsID() )
	{
		return item < GetNumItems(listId) ? docx->m_libraryFlags[item]: wxString(wxEmptyString);
	}
	else if ( listId == GetLibraryPathsID() )
	{
		return item < GetNumItems(listId) ? docx->m_libraryPaths[item]: wxString(wxEmptyString);
	}
	else if ( listId == GetIncludePathsID() )
	{
		return item < GetNumItems(listId) ? docx->m_includePaths[item]: wxString(wxEmptyString);
	}

	return wxEmptyString;
}

void IdeOutlineView::RebuildItemsList(int whichList, bool doReload)
{
	// This function does not a much at this point, because ImmMode is not using BaseObject yet!

	IdeOutlineDocument* docx = (IdeOutlineDocument*)GetDocument();

	if ( !UnisonCanAccessSharedMemory() || docx == NULL || m_configWindow == NULL)
	{
		IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
		if ( frame )frame->SetStatusText(_T(AtSrcBrkptString(ASB_USER)));
		else wxLogMessage(wxT(AtSrcBrkptString(ASB_DEBUG)));
		return;
	}
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if ( tryShmLock ) // is the semaphore avaliable?)
	{
		UTL_ImmediateMode *imo = GetContext();
		if(imo)
		{
			if ( whichList == GetCompilerFlagsID() )
			{
				docx->m_compilerFlags.Empty();
				int num_flags = imo->getNumCompilerFlags();

				for ( int flag = 0; flag < num_flags; flag++ )
				{
					wxString flagString = imo->getCompilerFlag(flag);

					if ( !flagString.IsEmpty() )
					{
						docx->m_compilerFlags.Add(flagString.c_str());
					}
				}
				docx->m_compilerFlags.Add(wxT(OUTLINE_LIST_DOUBLE_CLICK_PROMPT));
			}
			else if ( whichList == GetLibraryFlagsID() )
			{
				docx->m_libraryFlags.Empty();
				int num_flags = imo->getNumLinkerFlags();

				for ( int flag = 0; flag < num_flags; flag++ )
				{
					wxString flagString = imo->getLinkerFlag(flag);

					if ( !flagString.IsEmpty() )
					{
						docx->m_libraryFlags.Add(flagString.c_str());
					}
				}
				docx->m_libraryFlags.Add(wxT(OUTLINE_LIST_DOUBLE_CLICK_PROMPT));
			}
			else if ( whichList == GetLibraryPathsID() )
			{
				docx->m_libraryPaths.Empty();
				int num_paths = imo->getNumLinkerPaths();

				for ( int path = 0; path < num_paths; path++ )
				{
					wxString pathString = imo->getLinkerPath(path);

					if ( !pathString.IsEmpty() )
					{
						docx->m_libraryPaths.Add(pathString.c_str());
					}
				}
				docx->m_libraryPaths.Add(wxT(OUTLINE_LIST_DOUBLE_CLICK_PROMPT));
			}
			else if ( whichList == GetIncludePathsID() )
			{
				docx->m_includePaths.Empty();
				int num_paths = imo->getNumIncludePaths();

				for ( int path = 0; path < num_paths; path++ )
				{
					wxString pathString = imo->getIncludePath(path);

					if ( !pathString.IsEmpty() )
					{
						docx->m_includePaths.Add(pathString.c_str());
					}
				}
				docx->m_includePaths.Add(wxT(OUTLINE_LIST_DOUBLE_CLICK_PROMPT));
			}
		}
	}

	if ( doReload )
		m_configWindow->ReloadItemsList(whichList);
}

bool IdeOutlineView::CreateConfigWindow()
{
	bool addpageselect = false;
	bool tooltips_enabled = true;
	signed int tooltip_delay = 1000; // in ms

	IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
	IdeOutlineDocument *sdoc = (IdeOutlineDocument *)GetDocument();

	if ( frame && frame->GetSettings() )
	{
		addpageselect = frame->GetSettings()->GetBool("/Aui/AddPageSelect");
		tooltips_enabled = frame->GetShowToolTips(); // using the View->Tooltips menu that has been hooked up to the settings.
		tooltip_delay = frame->GetSettings()->GetLong("/Appearance/ToolTips/Delay");
	}

	wxAuiNotebook *immediatefarm = (wxAuiNotebook *)wxWindow::FindWindowById(IDE_IMMEDIATEFARM);

	if ( immediatefarm && sdoc)
	{
		wxString title = "";
		sdoc->GetPrintableName(title);
		title += " Config";
		if(m_configWindow == NULL)
		{
			m_configWindow = new(std::nothrow) IdeOutlineConfigWindow(this, immediatefarm, tooltips_enabled, tooltip_delay, wxDefaultPosition,  immediatefarm->GetClientSize(), 0 ); // m_parent
			if ( m_configWindow )
			{
				immediatefarm->AddPage( m_configWindow, title, addpageselect ); 
				sdoc->GlobalRefresh();
			}
		}
		else
		{
			int page = immediatefarm->GetPageIndex(m_configWindow);
			if(page == wxNOT_FOUND)
			{
				immediatefarm->AddPage( m_configWindow, title, addpageselect ); 
			}
			else
			{
				immediatefarm->SetSelection(page);
			}
			sdoc->GlobalRefresh();
		}
	}

	return false;
}

void IdeOutlineView::ConfigClosed()
{
	m_configWindow = NULL;
}

/** @note the IMPLEMENT_DYNAMIC_CLASS(className, baseClassName) is
  used in a C++ implementation file to complete the declaration 
  of a class that has run-time type information, and whose 
  instances can be created dynamically.
 */
IMPLEMENT_DYNAMIC_CLASS(IdeOutlineDocument, ewDocument)

	IdeOutlineDocument::IdeOutlineDocument() : ewDocument(),
											   m_modify_ignored(0),
											   m_internal_debug(0),
											   m_includePaths(0, ""),
											   m_libraryPaths(0, ""),
											   m_compilerFlags(0, ""),
											   m_libraryFlags(0, ""),
											   m_libraryName(""),
											   m_outlineService(NULL),
											   m_outlineObject(NULL),
											   m_objName("")
{
	IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
	if (frame && frame->GetSettings())
		m_internal_debug = frame->GetSettings()->GetLong("/Internal/DocMgr/StcDebug");

	if ( internal_debug() & DEBUGSTC_FUNC1 )
		fprintf (stderr, "060 D::D \n" );
	if ( internal_debug() & DEBUGSTC_FUNC2 )
		fprintf (stderr, "IdeOutlineDocument::IdeOutlineDocument()  %s\n",
				wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() );
}

IdeOutlineDocument::~IdeOutlineDocument()
{
	if(m_outlineService != NULL)
	{
		delete m_outlineService;
		m_outlineService = NULL;
	}
}

bool IdeOutlineDocument::checkIMObjectIntegrity()
{
	bool ret = false;
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if ( UnisonCanAccessSharedMemory() &&  tryShmLock ) // is the semaphore avaliable?
	{
		UTL_ImmediateMode *imo = GetObject();
		if ( imo != NULL )
		{
			// This block uses the following logic:
			// 1. if file path is empty it is corruption in any case!
			// Fix with default file path, i.e. "./[ObjectName].cpp"
			// 2. if options are empty but file path is not empty,
			// then it is newly created object, there are 2 subcases:
			// 2.1 file exist, it mean that there was IM object before with same name
			// which cpp file is not deleted, in this case ask user what to do
			// load default cpp template or use existing (or cancel the operation)
			// 2.2 file does not exist, then do nothing, it is normal behave for newly created object
			wxString fn = imo->getImmediateFilePath();
			wxString bldPaht = imo->getBuildPath();

			// Shows that there is at least one
			bool optionsOK = imo->getNumIncludePaths() != 0 || imo->getNumCompilerFlags() != 0 ||
							 imo->getNumLinkerPaths() != 0 || imo->getNumLinkerFlags() != 0 ;

			bool filePathOK = !fn.IsEmpty();
			bool buildPathOK = !bldPaht.IsEmpty();

			if(!filePathOK)
			{
				// Corruption. set default file path using BS name
				fn = wxString::Format("./libImm/%s.cpp", imo->GetName());
			}

			wxString filename = ConvertFilePath(imo, fn, false);
			bool fileExists = wxFileName::FileExists(filename);

			// There are 2 cases when this function will force Doc to close itself
			// In other cases it should continue it's work
			ret = true;
			if(filePathOK && !optionsOK && fileExists)
			{
				// Newly created object but c++ file exists, ask what to do with it.
				int answer = imo->isTemporary() ? wxYES : wxNO;
				if(answer == wxNO)
				{
					answer = wxMessageBox("File already exists:\n\n" + filename + "\n\nWould you like to use it or owervrite with default template?",
						wxTheApp->GetAppName().empty() ? "File exists" : wxTheApp->GetAppName(), 
						wxYES_NO | wxICON_QUESTION);
				}

				if(answer == wxYES)
				{
					// Use the old one
				}
				else if(answer == wxNO)
				{
					// Owerwrite the old file with default template
					// move it to [Old_path].bak, InitOutlineService will do the rest
					wxString bak_file = filename + ".bak";
					while(wxFileName::FileExists(bak_file))
					{
						static int counter = 0;
						if(counter < 255)
						{
							bak_file = filename + wxString::Format(".bak.%d", counter);
						}
						else
						{
							//Should not happen
							bak_file = "";
							break;
						}
						counter++;
					}
					if(bak_file.IsEmpty())
					{
						// Should not happen
						wxMessageBox("Could not create backup file for:\n\n" + filename + "\n\nToo much backups detected. Using the old file.",
								wxTheApp->GetAppName().empty() ? "File error" : wxTheApp->GetAppName(), 
								wxOK | wxICON_ERROR);
					}
					else
					{
						// Good, move the file
						wxRenameFile(filename, bak_file);
					}
				}
				else
				{
					// Do nothing, return false and close the document.
					ret = false;
				}
			}
			else if(filePathOK && optionsOK && !fileExists)
			{
				// Existing object, but file is removed
				// Ask what to do - recreate or exit?
				int answer = imo->isTemporary() ? wxYES : wxNO;
				if(answer == wxNO)
				{
					answer = wxMessageBox("File does not exist:\n\n" + filename + "\n\nWould you like to create default Immediate Mode object?",
							wxTheApp->GetAppName().empty() ? "File error" : wxTheApp->GetAppName(), 
							wxYES_NO | wxICON_ERROR);
				}

				if(answer == wxYES)
				{
					// Do nothing, just return true, InitOutlineService will do the rest
				}
				else
				{
					// Do nothing, return false and close the document.
					ret = false;
				}
			}
			else if(!filePathOK)
			{
				// All data was lost, but repaired
				// if file exists it will be used, otherwise default template will be used.
				int answer = wxMessageBox("Immediate Mode object was corrupted but successfully recovered.",
						wxTheApp->GetAppName().empty() ? "Object error" : wxTheApp->GetAppName(), 
						wxOK | wxICON_WARNING);
			}

			if(ret)
			{
				if(!optionsOK)
				{
					setDefaultOptions();
				}
				if(!filePathOK)
				{
					// Corruption. set default file path using BS name
					imo->setImmediateFilePath(fn);
				}
				if(!buildPathOK)
				{
					// Corruption, fix build path
					imo->setBuildPath("/tmp/");
				}
			}
		}
	}

	return ret;
}

bool IdeOutlineDocument::setDefaultOptions()
{
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if ( UnisonCanAccessSharedMemory() &&  tryShmLock ) // is the semaphore avaliable?)
	{
		UTL_ImmediateMode *imo = GetObject();
		if ( imo == NULL )
		{
			return false;
		}

		//Clear all info, if there is any
		imo->clearCompilerFlags();
		imo->clearLinkerFlags();
		imo->clearIncludePaths();
		imo->clearLinkerPaths();

		wxString options =	"-fnon-call-exceptions "
			"-funsigned-bitfields "
			"-Wwrite-strings "
			"-Werror "
			"-Wno-unused-value "
			"-m64 "
        #if LINUX_VERSION_CODE < KERNEL_VERSION(3,10,0)
			"-std=c++0x "
        #else
            "-std=c++1y "
        #endif   
			;

		//"$CUSTOMER_DIR/unison/ltx/include " - This one is included by default in Outline Service constructor
		wxString includes =	
			"$CUSTOMER_DIR/unison/ltx/methods/LTXCBIFGroups "
			"$CUSTOMER_DIR/unison/ltx/methods/LTXCCoreMethods "
			"$CUSTOMER_DIR/unison/ltx/methods/LTXCDatalogMethods "
			"$CUSTOMER_DIR/unison/ltx/methods/LTXCSystemEnums "
			"$CUSTOMER_DIR/unison/site/methods "
			"$CUSTOMER_DIR/unison/site/libraries "
			"$CUSTOMER_DIR/unison/site/include "
			"./ "
			;
		wxString libPaths =	
			"$CUSTOMER_DIR/unison/ltx/methods/$ARCH_NAME "
			;

		wxStringTokenizer tkz(options, " ");
		while(tkz.HasMoreTokens())
		{
			imo->addCompilerFlag(tkz.GetNextToken());
		}

		wxStringTokenizer tkz2(includes, " ");
		while(tkz2.HasMoreTokens())
		{
			imo->addIncludePath(tkz2.GetNextToken());
		}

		wxStringTokenizer tkz3(libPaths, " ");
		while(tkz3.HasMoreTokens())
		{
			imo->addLinkerPath(tkz3.GetNextToken());
		}

		return true;
	}
	return false;
}

// Since text windows have their own method for saving to/loading from files,
// we override OnSave/OpenDocument instead of Save/LoadObject

/** Constructs an output file stream for the given filename (which must
  not be empty), and calls SaveObject. If SaveObject returns true, the
  document is set to unmodified; otherwise, an error message box is
  displayed.
 */
bool IdeOutlineDocument::Save()
{
	if (!IsModified() && m_savedYet )
	{
		return true;
	}

    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if ( UnisonCanAccessSharedMemory() &&  tryShmLock ) // is the semaphore avaliable?)
	{
		UTL_ImmediateMode *imo = GetObject();
		if(imo == NULL)
			return false;

		IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
		if(imo->isTemporary() && frame && frame->IsClosing())
		{
			Modify(false);
			return true;
		}

		wxString filename = ConvertFilePath(imo, imo->getImmediateFilePath(), false);
		if ( filename.empty() || !m_savedYet )
		{
			return SaveAs();
		}

		return OnSaveDocument(filename);
	}

	return false;
}

bool IdeOutlineDocument::OnSaveDocument(const wxString& filename)
{ 
	if ( internal_debug() & DEBUGSTC_FUNC1 )
		fprintf (stderr, "062 D::OnSaveDocument() \n" );
	if ( internal_debug() & DEBUGSTC_FUNC2 )
		fprintf (stderr, "IdeOutlineDocument::OnSaveDocument()  %s\n",
				wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() );

	IdeOutlineView *view = (IdeOutlineView *)GetFirstView();
	
	// integrate single level file backup
	// check stc to see if it is modified, if not, dont create backup file
	if ( view && view->GetEditor() && view->GetEditor()->GetModify() ) // it has changed since last save
	{
		check_trailing_return ( view ); // 137949 service to add return at eof

		ewDocManager *docman = view->GetDocumentManager();
		// check docmanager to see if backup files is turned on
		if ( docman->GetBackupFiles() )
		{
			// if so, call for backup... may determine it cant, silently.
			docman->DoBackupFile ( filename, ".bak" );
		}
	}

	if (view && view->GetEditor() && !view->GetEditor()->Save(filename))   // use native STC function to save file
		return false;

	// If the frame is closing then we're not allowed to refresh. 
	// We CANNOT dip into shared memory at that point or the tool will
	// crash. 2012-04-17 MEM 142201
	IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
	if(frame && !frame->IsClosing() && view)
	{
		// regenerate ctags when source files change
		ewDocTemplate *templ = GetDocumentTemplate();
		if (templ && // 143152 MEM 2012-07012
				(templ->GetDescription().Cmp("Source and Header") == 0  
				 || templ->GetDescription().Cmp("Source Code") == 0  
				 || templ->GetDescription().Cmp("Source Header") == 0 ))
		{
			ewDocManager *docmgr = GetDocumentManager();
			if(docmgr)
			{
				// although the applib documents don't do anything specific for compile complete,
				// we need to get kicked so that the icon is updated. The browsers are also updated
				// this lets the rest of the system ignore this message if they don't care
				docmgr->UpdateAllViews((wxObject*)exVIEW_REASON_COMPILE_STATUS);
			}
		}
		view->ChangeAuiBitmap( EwIconRegular ); // we ASSume
	}

        if (view && view->GetEditor())
	    view->GetEditor()->SetSavePoint(); 	// tell stc we saved...
	Modify(false);

	// If the frame is closing then we're not allowed to refresh. 
	// We CANNOT dip into shared memory at that point or the tool will
	// crash. 2012-04-17 MEM 142201
	if(frame && !frame->IsClosing() && view)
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

	if(!fname.GetTimes(&dtAccess, &dtMod, &dtCreate))
		return false;

	// 144532 vsargsya 2012-03-12 if the load_timeval is not vaild which is for the new file only
	// then initializing it
	if(!load_timeval.IsValid())
	  load_timeval = dtCreate;

	lastwrite_timeval = dtMod;
	return true;
}

/** Constructs an input file stream for the given filename (which must 
  not be empty), and calls LoadObject. If LoadObject returns true, the
  document is set to unmodified; otherwise, an error message box is 
  displayed. The document's views are notified that the filename has 
  changed, to give windows an opportunity to update their titles. All 
  of the document's views are then updated.
 */  
bool IdeOutlineDocument::OnOpenDocument(const wxString& WXUNUSED(unused))
{
	if ( internal_debug() & DEBUGSTC_FUNC1 )
		fprintf (stderr, "064 D::OnOpenDocument() \n" );
	if ( internal_debug() & DEBUGSTC_FUNC2 )
		fprintf (stderr, "IdeOutlineDocument::OnOpenDocument()  %s\n",
				wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() );

	bool retVal = true;

    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if ( UnisonCanAccessSharedMemory() &&  tryShmLock ) // is the semaphore avaliable?)
	{
		UTL_ImmediateMode *imo = GetObject();
		IdeOutlineView *view = (IdeOutlineView *)GetFirstView();

		retVal = (imo != NULL) && (view != NULL);

		wxString filename;
		if(retVal)
		{
			filename = ConvertFilePath(imo, imo->getImmediateFilePath(), false);
			if (!view->GetEditor()->Load(filename, GetOutlineService()))  // use native STC function to load file
			{
				wxMessageBox("Could not load the file:\n\n" + filename,
						wxTheApp->GetAppName().empty() ? "File error" : wxTheApp->GetAppName(), 
						wxOK | wxICON_ERROR);

				retVal = false;
			}
		}

		if(retVal)
		{
			// 143735 MEM 2012-07-13 Returning these 2 lines of code so we can show if the file
			// is read only or not.
			FileData ocd( filename );
			view->GetEditor()->SetReadOnly(!ocd.CanTHISUserWrite()); // ro status 

			// cant we get this info from the template ?
			wxString ext;
			wxSplitPath(filename, NULL, NULL, &ext);

			if ( ext.Matches("ImmediateMode") && view)  // blindly match c,cxx,cpp,h,hxx
			{
				view->SetupCMode();
			}
			// collect timestaps, RO status, bookmark lines, other marker lines here. 
			// also check extension to see what sort of syntax hilighting to use, and autocompletion.

			// Object filename should not contain .cpp
			SetFilename(m_objName, true);
			Modify(false);
			SavedYet(true); // fix docview save chain
			UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_BRK_ANY);
			wxFileName fname(filename);
			wxDateTime dtAccess;
			wxDateTime dtMod;
			wxDateTime dtCreate;

			if(!fname.GetTimes(&dtAccess, &dtMod, &dtCreate))
			{
				retVal = false;
			}
			else
			{
				lastwrite_timeval = dtMod;

				// load_timeval is not set for newly opened file, so it need to be initialized
				if(!load_timeval.IsValid())
					load_timeval = dtCreate;
			}
		}
	}
	else
	{
		retVal = false;
	}

	if(!retVal)
	{
		// Error detected, can not continue
		ewDocManager * docmgr = ewDocManager::GetDocumentManager();
		DeleteAllViews();
		if(docmgr)
			docmgr->RemoveDocument(this);
	}

	return retVal;
}

/** Called just after the document object is created to give it a 
  chance to initialize itself. The default implementation uses 
  the template associated with the document to create an initial 
  view. If this function returns false, the document is deleted.
  @param path location of the infernal document (unused)
  @param are additional user flags to pass into the view creation.
  @return returns true if a view was created, fasle on failure.
 */
bool IdeOutlineDocument::OnCreate(const wxString& path, signed int userflags)
{
	ewDocTemplate *docTemplate = GetDocumentTemplate();
	bool retVal = false;
	if (docTemplate && docTemplate->GetDefaultExtension().Matches("ImmediateMode"))
	{
        SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
		if ( UnisonCanAccessSharedMemory() &&  tryShmLock ) // is the semaphore avaliable?)
		{
			UTL_ImmediateMode * imo = (UTL_ImmediateMode *)TR_FindSymbol ( path.c_str(), EV_IMM_MODE );
			if(imo)
			{
				SetObject(imo);

				if(checkIMObjectIntegrity())
				{
					m_objName = path;
					InitOutlineService();
					if(docTemplate->CreateView(this, userflags))
					{

						IdeOutlineView *view = (IdeOutlineView *)GetFirstView();
						if (view) view->SetupCMode(); 
						retVal = true;
					}
				}
			}
		}
	}

	if(!retVal)
	{
		// Error detected, can not continue
		ewDocManager * docmgr = ewDocManager::GetDocumentManager();
		DeleteAllViews();
		if(docmgr)
			docmgr->RemoveDocument(this);
	}

	return retVal;
}

/**   You may need to override this if your document view maintains
  its own record of being modified (for example if using wxTextWindow
  to view and edit the document).
  @return  true if the document has been modified since the
  last save, false otherwise.
 */
bool IdeOutlineDocument::IsModified(void) const
{
	IdeOutlineView *view = (IdeOutlineView *)GetFirstView();
	if (view && view->GetEditor())
	{
		return (ewDocument::IsModified() || view->GetEditor()->GetModify());
	}
	else
		return ewDocument::IsModified();
}

/** You may need to override this if your document view maintains its
  own record of being modified (for example if using wxTextWindow to
  view and edit the document).
  @param mod  Call with true to mark the document as modified
  since the last save, false otherwise. 
 */
void IdeOutlineDocument::Modify(bool mod)
{
	if ( internal_debug() & DEBUGSTC_FUNC1 )
		fprintf (stderr, "066 D::Modify() \n" );
	if ( internal_debug() & DEBUGSTC_FUNC2 )
		fprintf (stderr, "IdeOutlineDocument::Modify()  %s\n",
				wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() );

	IdeOutlineView *view = (IdeOutlineView *)GetFirstView();

	ewDocument::Modify(mod);

	// @bug what to do about this! the STC has no DiscardEdits type function - do we care? YEESS 
	// the DiscardEdits is called SetSavePoint
	if (!mod && view && view->GetEditor()) // MEM 2009-10-27 125663 
		view->GetEditor()->SetSavePoint();
}

ewCommandProcessor *IdeOutlineDocument::OnCreateCommandProcessor() 
{
	return NULL; // not required for this type editor
}

int IdeOutlineDocument::internal_debug()  // are we adding assistive debugging?
{
	return m_internal_debug;
}

// this function simpley appends the text to the style text control and sets the
// modified state to true.
void IdeOutlineDocument::AppendText(const wxString& text )
{
	if ( internal_debug() & DEBUGSTC_FUNC1 )
		fprintf (stderr, "063 D::AppendText() \n" );
	if ( internal_debug() & DEBUGSTC_FUNC2 )
		fprintf (stderr, "IdeOutlineDocument::AppendText()  %s\n",
				wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() );

	IdeOutlineView *view = (IdeOutlineView *)GetFirstView();
	StcOutlineWindow *editor = (view != NULL)? view->GetEditor() : NULL;
	if (editor && !text.IsEmpty())  // use native STC function to load file
	{
		int last = editor->GetLength();
		editor->InsertText(last, text);

		Modify(true);
		view->ChangeAuiBitmap( EwIconModified );
		UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_BRK_ANY);
	}
}

// if the last line of the file is NOT a return, then the 
// compilier generates:  error: no newline at end of file
// This code detects this condition, and if it exists, 
// manually fixes the users source file before the save happens.
void IdeOutlineDocument::check_trailing_return( IdeOutlineView *myview )  
{
	if ( internal_debug() & DEBUGSTC_FUNC1 )
		fprintf (stderr, "061 D::check_trailing_return() \n" );
	if ( internal_debug() & DEBUGSTC_FUNC2 )
		fprintf (stderr, "IdeOutlineDocument::check_trailing_return()  %s\n",
				wxDateTime::UNow().Format("%H:%M:%S.%l").c_str() );
	if (myview)
	{
		StcOutlineWindow *myeditor = myview->GetEditor();
		if (myeditor)
		{
			int len = myeditor->GetLength();
			int lastchar = myeditor->GetCharAt(len-1);
			if (lastchar != '\n' ) // the last character is not a return
			{
				myeditor->InsertText(len, '\n' ); // fix it
			}
		}
	}
}

// 2012-04-18 MEM 142201 Added the detectedExternalMod so that this function can let the callers
// know that a window has been open. Added the allowRefresh so that the callers can tell this
// function whether functions that it calls can touch shared memory.
bool IdeOutlineDocument::DetectExternalModification( bool& detectedExternalMod, bool allowRefresh)  
{
	bool bCanceled = false;
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if ( UnisonCanAccessSharedMemory() &&  tryShmLock ) // is the semaphore avaliable?)
	{
		UTL_ImmediateMode *imo = GetObject();
		if(imo == NULL)
			return bCanceled;

		wxString fileName = ConvertFilePath(imo, imo->getImmediateFilePath(), false);

		// 144532 vsargsya 2012-03-12 Return if the load_timeval is not vaild 
		// which means that the new file is not saved yet
		if(!load_timeval.IsValid())
			return bCanceled;

		if(lastwrite_timeval > wxDateTime::Now() || fileName.IsEmpty())
			return bCanceled;

		wxWindow *pWindow = wxWindow::GetCapture();
		wxPoint pnt(::wxGetMousePosition());

		wxString title;
		wxString message;
		wxString action;

		wxFileName filename(fileName);
		wxString strFileName = ::wxFileNameFromPath(fileName);
		wxDateTime dtAccess;
		wxDateTime dtMod;
		wxDateTime dtCreate;
		bool bActionDflt = true;

		if(!filename.GetTimes(&dtAccess, &dtMod, &dtCreate))
		{
			Modify (true);

			// If we're not allowed to refresh then, assume that things are going
			// away. We CANNOT dip into shared memory at that point or the tool will
			// crash. 2012-04-17 MEM 142201
			if(allowRefresh)
			{
				((IdeOutlineView *)GetFirstView())->ChangeAuiBitmap( EwIconModified );
				UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_BRK_ANY);
			}
			title = "File removed externally";
			message = wxString::Format(wxT("%s has been removed by another program." 
						"\nResave?"), strFileName.c_str());
			action = "Resave";
			bActionDflt = false;
			detectedExternalMod = true; // 2012-04-18 MEM 142201 we're opening a dialog

			DetectExtModifDlg dlg(GetDocumentWindow(), title, message, action, bActionDflt);  
			//		dlg.CaptureMouse(); // commented out as this can cause intermittent problems 2012-04-17 MEM 142201

            int ret = wxID_ANY;
            {
                SharedMemory::reverse_lock reverseShmLock;
    			ret = dlg.ShowModal();
            }
			//		dlg.ReleaseMouse(); // 2012-04-17 MEM 142201
			if(wxID_OK == ret)
			{
				OnSaveDocument(m_documentFile);
				// If we're not allowed to refresh then, assume that things are going
				// away. We CANNOT dip into shared memory at that point or the tool will
				// crash. 2012-04-17 MEM 142201
				if (allowRefresh)
				{
					UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_BRK_ANY);
				}
			}
			else
			{
				lastwrite_timeval+=wxDateSpan(1000);
				bCanceled = true;
			}
		}
		else
		{
			if(load_timeval >= dtMod || lastwrite_timeval >= dtMod)
				return bCanceled;

			if(IsModified()) {
				title = "Warning!";
				message = wxString::Format(wxT("%s has been modified by another program."
							"\nSaving these changes will overwrite the file on disk."
							"\nOverwrite?"), strFileName.c_str());
				action = "Overwrite";
				bActionDflt = false;
			}
			else
			{
				title = "File modified externally";
				message = wxString::Format(wxT("%s has been modified by another program."
							"\nReplace?"), strFileName.c_str());
				action = "Replace";
			}
			detectedExternalMod = true; // 2012-04-18 MEM 142201 we're opening a dialog

			DetectExtModifDlg dlg(GetDocumentWindow(), title, message, action, bActionDflt);
            int ret = wxID_ANY;
            {
                SharedMemory::reverse_lock reverseShmLock;
    			ret = dlg.ShowModal();
            }
			if(IsModified()) // Overwrite
			{
				if(wxID_OK == ret)
				{
					OnSaveDocument(m_documentFile);
					// If we're not allowed to refresh then, assume that things are going
					// away. We CANNOT dip into shared memory at that point or the tool will
					// crash. 2012-04-17 MEM 142201
					if (allowRefresh)
					{
						UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_BRK_ANY);
					}
				}
				else 
				{
					lastwrite_timeval = dtMod;
					bCanceled = true;
				}
			}
			else // Replace
			{
				if(wxID_OK == ret)
				{
					// If we're not allowed to refresh then, assume that things are going
					// away. We CANNOT dip into shared memory at that point or the tool will
					// crash. 2012-04-17 MEM 142201
					if(allowRefresh)
					{
						((IdeOutlineView *)GetFirstView())->ChangeAuiBitmap( EwIconRegular );
						OnOpenDocument(m_documentFile);
					}
				}
				else 
				{
					// If we're not allowed to refresh then, assume that things are going
					// away. We CANNOT dip into shared memory at that point or the tool will
					// crash. 2012-04-17 MEM 142201
					if(allowRefresh)
					{
						// in this case, the user has already declined to save this or replace it.
						// don't ask again on the way out.2012-04-17 MEM 142201
						Modify (true);

						((IdeOutlineView *)GetFirstView())->ChangeAuiBitmap( EwIconModified );
						UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_BRK_ANY);
					}
					lastwrite_timeval = dtMod;
					bCanceled = true;
				}
			}
		}
		if(pWindow && pWindow->IsKindOf(CLASSINFO(wxAuiTabCtrl)))
		{
			wxMouseEvent evt(wxEVT_LEFT_UP);
			evt.m_x = pnt.x;
			evt.m_y = pnt.y;
			pWindow->AddPendingEvent(evt);
		}
	}
	return bCanceled;
}

bool IdeOutlineDocument::Close()
{
	IdeOutlineView *view = (IdeOutlineView *)GetFirstView();
	StcOutlineWindow* pStcOutlineWindow = NULL;
	int iMouseDwellTime = 0;
	if(view)
	{
		pStcOutlineWindow = view->GetEditor();
	}

	if(pStcOutlineWindow)
	{
		iMouseDwellTime = pStcOutlineWindow->GetMouseDwellTime();
		pStcOutlineWindow->SetMouseDwellTime(1000000000);
	}
	bool bClosed = ewDocument::Close();
	if(pStcOutlineWindow && !bClosed)
	{
		pStcOutlineWindow->SetMouseDwellTime(iMouseDwellTime);
	}
    if (pStcOutlineWindow)
        pStcOutlineWindow->Close();

	return bClosed;
}

wxWindow *IdeOutlineDocument::GetDocumentWindow() const
{
	IdeOutlineView *view = (IdeOutlineView *)GetFirstView();
	if (view)
		return view->GetEditor();
	else
		return wxTheApp->GetTopWindow();
}

// Build preferences manipulation interface (set/get functions)
void IdeOutlineDocument::InitOutlineService()
{
	// Create outline service
	if(m_outlineService == NULL)
	{
		m_outlineService = new(std::nothrow) IdeOutlineService(this);
		m_outlineService->SyncWithDoc();
	}

	// Refresh outline service environment
	if(m_outlineService)
	{
		ewDocManager *docmgr = NULL;
		IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
		if(frame)
		{
			docmgr = frame->GetDocManager();
		}
		if(docmgr)
		{
			IdeDebugDocument *debugdoc = (IdeDebugDocument*)docmgr->FindDocument("DebugService", ewDOCVIEW_SERVICE );
			if (debugdoc)
			{
				debugdoc->DebugInitOutlineCode(GetOutlineService());
			}
		}
	}
}

IdeOutlineService* IdeOutlineDocument::GetOutlineService()
{
	return m_outlineService;
}

// Paths functions
int IdeOutlineDocument::SetObject(UTL_ImmediateMode *ol)
{
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if ( UnisonCanAccessSharedMemory() &&  tryShmLock ) // is the semaphore avaliable?)
	{
		m_outlineObjectName = wxEmptyString;
		m_outlineObject = ol;
		IdeOutlineView *view = (IdeOutlineView *)GetFirstView();

		if ( m_outlineObject != NULL && m_outlineObject != ol && WindowID != 0 && m_outlineObject->AmIRegistered() )
		{
			m_outlineObject->UnRegister(WindowID);
		}
		if ( m_outlineObject )
		{
			m_outlineObjectName = m_outlineObject->GetName();
		}
		if ( view && view->IsKindOf(CLASSINFO(IdeOutlineView)) )
		{
			view->SetObject(m_outlineObject, IdeOutlineConfigWindow::OC_REBUILD_ALL);
		}

		RegisterObjects();
	}
	return(0);
}

UTL_ImmediateMode *IdeOutlineDocument::GetObject() 
{
	return m_outlineObject;
}

void IdeOutlineDocument::RegisterObjects()
{
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if ( UnisonCanAccessSharedMemory() &&  tryShmLock ) // is the semaphore avaliable?)
	{
		if ( m_outlineObject && !m_outlineObject->AmIRegistered() && WindowID != 0 )
		{
			m_outlineObject->Register();
		}
	}
}

void IdeOutlineDocument::GlobalRefresh()
{
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if ( UnisonCanAccessSharedMemory() &&  tryShmLock ) // is the semaphore avaliable?)
	{
		UTL_ImmediateMode *imo = GetObject();
		if(imo)
		{
			SetObject( imo );
		}
	}
}


void IdeOutlineDocument::SetBuildPath(const wxString &path)
{
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if ( UnisonCanAccessSharedMemory() &&  tryShmLock ) // is the semaphore avaliable?)
	{
		UTL_ImmediateMode *imo = GetObject();
		if(imo)
		{
			imo->setBuildPath(path);
		}
	}
}

bool IdeOutlineDocument::GetIncludePaths(std::set<wxString> &ret)
{
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if ( UnisonCanAccessSharedMemory() &&  tryShmLock ) // is the semaphore avaliable?)
	{
		UTL_ImmediateMode *imo = GetObject();
		if(imo)
		{
			int num_paths = imo->getNumIncludePaths();

			for ( int path = 0; path < num_paths; path++ )
			{
				ret.insert(ConvertFilePath(imo, imo->getIncludePath(path), false));
			}
			return true;
		}
	}
	return false;
}

bool IdeOutlineDocument::GetLibraryPaths(std::set<wxString> &ret)
{
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if ( UnisonCanAccessSharedMemory() &&  tryShmLock ) // is the semaphore avaliable?)
	{
		UTL_ImmediateMode *imo = GetObject();
		if(imo)
		{
			int num_paths = imo->getNumLinkerPaths();

			for ( int path = 0; path < num_paths; path++ )
			{
				ret.insert(ConvertFilePath(imo, imo->getLinkerPath(path), false));
			}
			return true;
		}
	}
	return false;
}

bool IdeOutlineDocument::GetLinkerFlags(std::set<wxString> &ret)
{
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if ( UnisonCanAccessSharedMemory() &&  tryShmLock ) // is the semaphore avaliable?)
	{
		UTL_ImmediateMode *imo = GetObject();
		if(imo)
		{
			int num_flags = imo->getNumLinkerFlags();

			for ( int flag = 0; flag < num_flags; flag++ )
			{
				ret.insert(imo->getLinkerFlag(flag));
			}
			return true;
		}
	}
	return false;
}

bool IdeOutlineDocument::GetCompilerFlags(std::set<wxString> &ret)
{
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if ( UnisonCanAccessSharedMemory() &&  tryShmLock ) // is the semaphore avaliable?)
	{
		UTL_ImmediateMode *imo = GetObject();
		if(imo)
		{
			int num_flags = imo->getNumCompilerFlags();

			for ( int flag = 0; flag < num_flags; flag++ )
			{
				ret.insert(imo->getCompilerFlag(flag));
			}
			return true;
		}
	}
	return false;
}

wxString IdeOutlineDocument::GetImmediateFilePath()
{
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if ( UnisonCanAccessSharedMemory() &&  tryShmLock ) // is the semaphore avaliable?)
	{
		UTL_ImmediateMode *imo = GetObject();
		if(imo)
		{
			return imo->getImmediateFilePath();
		}
	}

	return "";
}

wxString IdeOutlineDocument::GetBuildPath()
{
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if ( UnisonCanAccessSharedMemory() &&  tryShmLock ) // is the semaphore avaliable?)
	{
		UTL_ImmediateMode *imo = GetObject();
		if(imo)
		{
			return imo->getBuildPath();
		}
	}

	return "";
}

void IdeOutlineDocument::SetSourcePath(const wxString& name)
{
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if ( UnisonCanAccessSharedMemory() &&  tryShmLock ) // is the semaphore avaliable?)
	{
		UTL_ImmediateMode *imo = GetObject();
		if(imo)
		{
			imo->setImmediateFilePath(name.c_str());
		}
	}
}
wxString IdeOutlineDocument::GetSourcePath()
{
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if ( UnisonCanAccessSharedMemory() &&  tryShmLock ) // is the semaphore avaliable?)
	{
		UTL_ImmediateMode *imo = GetObject();
		if(imo)
		{
			return imo->getImmediateFilePath();
		}
	}
	return "";
}

void IdeOutlineDocument::SetLibraryName(const wxString& name)
{
	m_libraryName = name;
}
const wxString&  IdeOutlineDocument::GetLibraryName()
{
	return m_libraryName;
}

void IdeOutlineDocument::TransferFileFullName()
{
	IdeOutlineService *os = GetOutlineService();
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if ( UnisonCanAccessSharedMemory() &&  tryShmLock ) // is the semaphore avaliable?)
	{
		UTL_ImmediateMode *imo = GetObject();
		if(os && imo)
		{
			os->SetOutlineFilePath(ConvertFilePath(imo, GetImmediateFilePath(), false));
		}
		else if(os)
		{
			os->SetOutlineFilePath(wxEmptyString);
		}
	}
	else if (os)
	{
		os->SetOutlineFilePath(wxEmptyString);
	}
}

void IdeOutlineDocument::TransferIMName()
{
	IdeOutlineService *os = GetOutlineService();
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if ( UnisonCanAccessSharedMemory() &&  tryShmLock ) // is the semaphore avaliable?)
	{
		UTL_ImmediateMode *imo = GetObject();
		if(os && imo)
		{
			os->SetOutlineObjectName(imo->GetName());
		}
		else if(os)
		{
			os->SetOutlineObjectName(wxEmptyString);
		}
	}
	else if (os)
	{
		os->SetOutlineObjectName(wxEmptyString);
	}
}

void IdeOutlineDocument::ClearExternalIncludes()
{
	IdeOutlineService *os = GetOutlineService();
	if(os)
	{
		os->ClearExternalIncludes();
	}
}

void IdeOutlineDocument::AddExternalIncludeDir(const wxString &dir)
{
	IdeOutlineService *os = GetOutlineService();
	if(os)
	{
		os->AddExternalIncludeDir(dir);
	}
}

void IdeOutlineDocument::ClearExternalLibraryDirs()
{
	IdeOutlineService *os = GetOutlineService();
	if(os)
	{
		os->ClearExternalLibraryDirs();
	}
}

void IdeOutlineDocument::AddExternalLibraryDir(const wxString &dir)
{
	IdeOutlineService *os = GetOutlineService();
	if(os)
	{
		os->AddExternalLibraryDir(dir);
	}
}

void IdeOutlineDocument::ClearExternalLibraryFlags()
{
	IdeOutlineService *os = GetOutlineService();
	if(os)
	{
		os->ClearExternalLibraryFlags();
	}
}

void IdeOutlineDocument::AddExternalLibraryFlag(const wxString &flag)
{
	IdeOutlineService *os = GetOutlineService();
	if(os)
	{
		os->AddExternalLibraryFlag(flag);
	}
}

void IdeOutlineDocument::ClearAppLibBuildDirs()
{
	IdeOutlineService *os = GetOutlineService();
	if(os)
	{
		os->ClearAppLibBuildDirs();
	}
}

void IdeOutlineDocument::AddAppLibBuildDir(const wxString &dir)
{
	IdeOutlineService *os = GetOutlineService();
	if(os)
	{
		os->AddAppLibBuildDir(dir);
	}
}

IMPLEMENT_DYNAMIC_CLASS(IdeOutlinePanel, wxPanel)

BEGIN_EVENT_TABLE ( IdeOutlinePanel, wxPanel )
	EVT_BUTTON (wxID_ANY, IdeOutlinePanel::OnButton)
END_EVENT_TABLE ()

IdeOutlinePanel::IdeOutlinePanel(wxAuiNotebook *parent, ewView *view,
			const wxPoint &position, const wxSize &size) : 
		wxPanel(parent),
		//m_view(NULL),
		m_stc(NULL),
		m_btnExecute(NULL),
		m_btnConfig(NULL),
		m_btnSaveAs(NULL)
{
	m_stc = new(std::nothrow) StcOutlineWindow ( view, this, position, size, 0 );

	wxToolBar *buildBar = new(std::nothrow) wxToolBar(
			this, wxID_ANY);//, wxDefaultPosition, wxDefaultSize,

	wxBoxSizer *vbox = new(std::nothrow) wxBoxSizer(wxVERTICAL);

	if (m_stc && buildBar && vbox)
	{
		m_btnExecute =	new(std::nothrow) wxButton(buildBar, wxID_ANY, "Execute");
		m_btnConfig  =	new(std::nothrow) wxButton(buildBar, wxID_ANY, "Build Options");
		m_btnSaveAs  =	new(std::nothrow) wxButton(buildBar, wxID_ANY, "Save As...");

		buildBar->AddControl(m_btnExecute);
		buildBar->AddControl(m_btnConfig);
		buildBar->AddControl(m_btnSaveAs);

		vbox->Add(buildBar,0, 0, 1);
		vbox->Add(m_stc, 1, +wxEXPAND | wxALL);
		SetSizer(vbox);
	}
}

IdeOutlinePanel::~IdeOutlinePanel()
{
	//m_view = NULL;
	m_stc = NULL;
	m_btnExecute = NULL;
	m_btnConfig = NULL;
	m_btnSaveAs = NULL;
}

ewView* IdeOutlinePanel::GetView()
{
	return m_stc != NULL ? m_stc->GetView() : NULL;
}

ewDocument* IdeOutlinePanel::GetDocument()
{
	return m_stc != NULL ? (ewDocument *)m_stc->GetStcDocument() : NULL;
}

// Message Handlers
void IdeOutlinePanel::OnButton(wxCommandEvent &event)
{
	if(event.GetId() == m_btnExecute->GetId())
	{
		Execute();
	}
	else if(event.GetId() == m_btnConfig->GetId())
	{
		ShowSettings();
	}
	else if(event.GetId() == m_btnSaveAs->GetId())
	{
		SaveAs();
	}
}

void IdeOutlinePanel::Execute()
{
	if (!EV_CURTP->AtBreakPoint())
	{
		return;
	}

	if(m_stc == NULL)
	{
		wxMessageBox("Please open the immediate window first");
		return;
	}

	IdeOutlineView *view = (IdeOutlineView *)m_stc->GetView();
	IdeOutlineDocument *sdoc = NULL;
	IdeOutlineService *srv = NULL;
	if(view)
	{
		sdoc = (IdeOutlineDocument *)view->GetDocument();
		if(sdoc)
			srv = sdoc->GetOutlineService();
	}
	if(srv == NULL || !srv->SyncWithDoc())
	{
		return;
	}
	else
	{
		sdoc->Save();
		sdoc->TransferFileFullName();
		sdoc->TransferIMName();
	}

	IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
	if(frame && !frame->DebuggerOn())
	{
		wxCommandEvent *evt = new(std::nothrow) wxCommandEvent(wxEVT_COMMAND_MENU_SELECTED, DEBUG_START_ID);
		if(evt)
		{
			evt->SetString("RunImmediateMode");
			frame->AddPendingEvent(*evt);
			wxMessageBox("Please wait while debugger connects");
		}
	}
	else
	{
		ExecuteImmediateMode();
	}
}

void IdeOutlinePanel::ExecuteImmediateMode()
{
	if (!EV_CURTP->AtBreakPoint())
	{
		return;
	}

	if(m_stc == NULL)
	{
		wxMessageBox("Please open the immediate window first");
		return;
	}

	ewDocManager * docmgr = ewDocManager::GetDocumentManager();
	IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
	IdeOutlineView *view = (IdeOutlineView *)m_stc->GetView();
	IdeOutlineDocument *sdoc = NULL;
	bool isDebug = false;
	if(docmgr)
	{
		IdeDebugDocument *debugdoc = (IdeDebugDocument*)docmgr->FindDocument("DebugService", ewDOCVIEW_SERVICE );
		if(debugdoc && (debugdoc->PollState() == EVM_DebuggerTargetStopped))
			isDebug = true;
	}

	if(view && frame)
	{
		docmgr = frame->GetDocManager();
		sdoc = (IdeOutlineDocument *)view->GetDocument();
	}
	if(docmgr && sdoc)
	{
		IdeOutlineService *srv = sdoc->GetOutlineService();
		IdeDebugDocument *debugdoc = (IdeDebugDocument*)docmgr->FindDocument("DebugService", ewDOCVIEW_SERVICE );
		if (debugdoc && srv)// && (libName.IsEmpty() || callback.IsEmpty()))
		{
			wxString libName = srv->GetFullBuildPath();
			wxString callback = srv->GetCallbackName();
			if( !(libName.IsEmpty() || callback.IsEmpty()) )
				debugdoc->DebugBuildOutlineCode(sdoc->GetOutlineService(), libName, callback, !isDebug);
		}
	}
}

void IdeOutlinePanel::SaveAs()
{
	if(m_stc == NULL)
	{
		return;
	}

	IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
	IdeOutlineView *view = (IdeOutlineView *)m_stc->GetView();
	IdeOutlineDocument *sdoc = NULL;

	if(view && frame)
	{
		sdoc = (IdeOutlineDocument *)view->GetDocument();
	}
	if ( sdoc && frame)
	{
		ewDocTemplate *docTemplate = sdoc->GetDocumentTemplate();
		if (!docTemplate)
			return;

#if defined(__WXMSW__) || defined(__WXGTK__) || defined(__WXMAC__)
		wxString filter = docTemplate->GetDescription() + wxT(" (") + docTemplate->GetFileFilter() + wxT(")|") + docTemplate->GetFileFilter();

		// Now see if there are some other template with identical view and document
		// classes, whose filters may also be used.

		if (docTemplate->GetViewClassInfo() && docTemplate->GetDocClassInfo())
		{
			wxList::compatibility_iterator node = ewDocManager::GetDocumentManager()->GetTemplates().GetFirst();
			while (node)
			{
				ewDocTemplate *t = (ewDocTemplate*) node->GetData();

				if (t->IsVisible() && t != docTemplate &&
						t->GetViewClassInfo() == docTemplate->GetViewClassInfo() &&
						t->GetDocClassInfo() == docTemplate->GetDocClassInfo())
				{
					// add a '|' to separate this filter from the previous one
					if ( !filter.empty() )
						filter << wxT('|');

					filter << t->GetDescription() << wxT(" (") << t->GetFileFilter() << wxT(") |")
						<< t->GetFileFilter();
				}

				node = node->GetNext();
			}
		}
#else
		wxString filter = docTemplate->GetFileFilter() ;
#endif

        SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
		if ( UnisonCanAccessSharedMemory() &&  tryShmLock ) // is the semaphore avaliable?)
		{
			UTL_ImmediateMode *imo = sdoc->GetObject();
			if(!imo)
				return;

			wxString filename = ConvertFilePath(imo, imo->getImmediateFilePath(), false);
			wxString directoryName = ::wxPathOnly(ConvertFilePath(imo, imo->getLoadFromFile(), false));
			wxString path, name, ext;
			wxSplitPath(filename, & path, & name, & ext);

			if(directoryName.IsEmpty() && frame)
			{
				directoryName = frame->GetLastDirectory();
			}

			bool objectCreated = false;
			while(!objectCreated)
			{
				wxGenericFileDialog dfile(this, wxT("Save as"), directoryName, wxFileNameFromPath(name + "_0." + ext),
						filter, wxFD_SAVE|wxFD_OVERWRITE_PROMPT,  wxDefaultPosition);

				wxString bsName = wxEmptyString;
                {
                    SharedMemory::reverse_lock reverseShmLock;
    				if(dfile.ShowModal() == wxID_OK)
    				{
    					bsName = dfile.GetPath();
    				}
    				else
    				{
    					// Cancel
    					return;
    				}
                }

				if (!bsName.IsEmpty())
				{
					wxString fileName(bsName);
					wxSplitPath(fileName, & path, & name, & ext);
					directoryName = path;

					// the user didnt type in an extension
					if (ext.empty())
					{
						fileName += wxT(".cpp");
					}

					// check if the directory is write protected or not when trying to save a new file into it 
					if (!wxFileName::IsDirWritable(path)) 
					{
						wxMessageBox("Could not save the file:\n\n"+fileName + "\n\nPermission denied. Directory is read-only.",
								wxTheApp->GetAppName().empty() ? "File error" : wxTheApp->GetAppName(), 
								wxOK | wxICON_ERROR, this);
						continue;
					}

					//if(frame && !path.IsEmpty())
					//{
						//frame->SetLastDirectory(path);
					//}

					if(!name.IsEmpty())
					{
						if ( UnisonCanAccessSharedMemory() &&  tryShmLock ) // is the semaphore avaliable?)
						{
							BaseSymbol * bs = TR_FindSymbol(name);
							if(bs == NULL)
							{
								// Create new base object named "Immediate"
								// we have 'OS' relative path to file save location, first we need to make it absolute
								wxFileName fn(fileName);
								fn.MakeAbsolute();
								// save absolute file path, so we can change it later
								wxString tmp_abs = fn.GetFullPath();
								// Now we need to make im object file path relative to current test folder
								wxString tmp_rel = ConvertFilePath(imo, tmp_abs, true);

								wxFileName fnLocal(imo->getImmediateFilePath());
								fnLocal.MakeAbsolute();
								if(!wxCopyFile(fnLocal.GetFullPath() /*from*/, tmp_abs /*to*/, true /*overwrite*/))
								{

									if (!wxFileName::IsFileWritable(path)) 
									{
										wxMessageBox("Could not save the file:\n\n"+ fileName + "\n\nPermission denied. File is read-only.",
												wxTheApp->GetAppName().empty() ? "File error" : wxTheApp->GetAppName(), 
												wxOK | wxICON_ERROR, this);
									}
									else
									{
										wxMessageBox("Could not save the file:\n\n" + fileName,
												wxTheApp->GetAppName().empty() ? "File error" : wxTheApp->GetAppName(), 
												wxOK | wxICON_ERROR, this);
									}
								}
								else
								{
									BaseSymbol * bs = (UTL_ImmediateMode *)ewObjectFactory(name, EV_IMM_MODE);
									if(bs != NULL)
									{
										UTL_ImmediateMode *im = (UTL_ImmediateMode*)bs;
										im->setImmediateFilePath(tmp_rel.c_str());
										// Copy options!
										im->setBuildPath(imo->getBuildPath());

										for ( int path = 0; path < imo->getNumIncludePaths(); path++ )
										{
											im->addIncludePath(imo->getIncludePath(path));
										}
										for ( int flag = 0; flag < imo->getNumCompilerFlags(); flag++ )
										{
											im->addCompilerFlag(imo->getCompilerFlag(flag));
										}
										for ( int path = 0; path < imo->getNumLinkerPaths(); path++ )
										{
											im->addLinkerPath(imo->getLinkerPath(path));
										}
										for ( int flag = 0; flag < imo->getNumLinkerFlags(); flag++ )
										{
											im->addLinkerFlag(imo->getLinkerFlag(flag));
										}
									}
									else
									{
                                        SharedMemory::reverse_lock reverseShmLock;
										//Object exists
										wxMessageBox("Could not save the file:\n\n" + fileName + "\n\nUnknown error while creating Immediate Mode object.",
												wxTheApp->GetAppName().empty() ? "File error" : wxTheApp->GetAppName(), 
												wxOK | wxICON_ERROR, this);
									}
									objectCreated = true;
								}
							}
							else
							{
                                SharedMemory::reverse_lock reverseShmLock;
								wxMessageBox("Could not save the file:\n\n" + fileName + "\n\nObject with same name already exist.",
										wxTheApp->GetAppName().empty() ? "File error" : wxTheApp->GetAppName(), 
										wxOK | wxICON_ERROR, this);
							}
						}
					}
					else
					{
                        SharedMemory::reverse_lock reverseShmLock;
						wxMessageBox("File name can not be empty.",
								wxTheApp->GetAppName().empty() ? "File error" : wxTheApp->GetAppName(), 
								wxOK | wxICON_ERROR, this);
					}
				}
				else
				{
                    SharedMemory::reverse_lock reverseShmLock;
					wxMessageBox("File name can not be empty.",
							wxTheApp->GetAppName().empty() ? "File error" : wxTheApp->GetAppName(), 
							wxOK | wxICON_ERROR, this);
				}
			}
		}
	}
}

void IdeOutlinePanel::ShowSettings()
{
	if(m_stc == NULL)
	{
		return;
	}
	IdeOutlineView *view = (IdeOutlineView *)m_stc->GetView();

	if(view)
	{
		view->CreateConfigWindow();
	}
}
ewView * IdeOutlinePanel::StartClosing()
{
	if(m_stc)
	{
		return m_stc->StartClosing();
	}
	return NULL;
}
void IdeOutlinePanel::CancelClosing(ewView* view)
{
	if(m_stc)
	{
		m_stc->CancelClosing(view);
	}
}
