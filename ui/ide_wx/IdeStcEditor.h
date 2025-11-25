/////////////////////////////////////////////////////////////////////////////
// Name:        IdeStcEditor.h
// Purpose:     Styled text Ctrl ewView
// Author:      Val Greene
// Licence:	wxWindows Licence
/////////////////////////////////////////////////////////////////////////////

#ifndef IDESTCEDITOR_H
#define IDESTCEDITOR_H

#include <unordered_map>

#ifndef __stc_h__
#include <wx/stc/stc.h>
#endif

#ifndef EWDOCVIEWH
#endif

#ifndef IDETAGS_H
#include "IdeTags.h"
#endif

#include <wx/popupwin.h>
#include <memory>
#include "LSPManager.h"

/*
 * Style indicators are the upper 3-bits in the style byte [XXXXX 111]
 * For smart highlighting we're overriding the 2nd style indicator [XXXXX X1X] 
 * which, by default, was "small T-shapes".  We make it a round box
 * and give it a mask, so we don't overwrite any other style indicators.  
 * Name the other masks for future use.  RM 135807
 */
//#define STC_ERROR_MASK             0x20   //32
#define STC_SELECTINSEL_MASK 0x20      //32
#define STC_SMART_HILIGHTING_MASK 0x40 //64
#define STC_HYPERLINK_MASK 0x80        //128

#define N_FOLDER_STATES 7  // Number of folding marker states
#define N_FOLDING_STYLES 4 // Number of folding types the user can choose from

/** stc margin markerdefinitions */
#define BREAK_SET_PENDING 0
#define BREAK_SET_DISABLE 1
#define BREAK_SET_ENABLE 2
#define BREAK_POSITION 3
#define GENERAL_ERROR 4
#define GENERAL_WARNING 5
#define GENERAL_SPARE1 6
#define GENERAL_SPARE2 7
#define GENERAL_SPARE3 8

// hacked guided programming lite functions
#define GOTO_FUNC SEARCH_DYNAMIC_ID + 4
#define GOTO_DEF SEARCH_DYNAMIC_ID + 5
#define GOTO_INCLUDE SEARCH_DYNAMIC_ID + 6

#define DEBUGSTC_FUNC1 0x01
#define DEBUGSTC_FUNC2 0x02
#define DEBUGSTC_FUNC3 0x04
#define DEBUGSTC_FUNC4 0x08
#define DEBUGSTC_RT1 0x10
#define DEBUGSTC_RT2 0x20
#define DEBUGSTC_KILL1 0x40
#define DEBUGSTC_KILL2 0x80

enum break_markers
{
    brk_set_pending,
    brk_set_disable,
    brk_set_enable,
    brk_set_position,
    brk_clear_all
};

enum general_markers
{
    gen_error,
    gen_warning,
    gen_spare1,
    gen_spare2,
    gen_spare3,
    gen_clear_all
};

enum search_direction
{
    srch_forward,
    srch_reverse
};

class IdeFrame;
class IdeStcDocument; // Forward declaration
class debuggerBreakpoints;

// 142511 QueuedPlotCache is for when the user has asked to plot something but the system
// can't get the semaphore.We queue the request. Note that there is only a single item on the
// queue at this time. Note that this is an abstract class
class QueuedPlotCache
{
protected:
    const wxString m_word;
    const wxString m_filename;
    int            m_line;
    int            m_pos;
    int            m_args;

    int m_num_attempts; // number of times that the PlotCached will be called in the event that system is busy

public:
    QueuedPlotCache(const wxString& word, const wxString& filename, int line, int pos, int args, int max_attempt = 10);
    virtual ~QueuedPlotCache() {}

    virtual bool PlotCached() = 0;
};

// 142511 QueuedPlotCache type that will do post a graphical plot
class SimplePlotCache : public QueuedPlotCache
{
public:
    SimplePlotCache(const wxString& word, const wxString& filename, int line, int pos, int args)
        : QueuedPlotCache(word, filename, line, pos, args)
    {
    }
    virtual ~SimplePlotCache() {}

    virtual bool PlotCached();
};

// 142511 QueuedPlotCache type that will do post a spreadsheet representation.
class TextPlotCache : public QueuedPlotCache
{
public:
    TextPlotCache(const wxString& word, const wxString& filename, int line, int pos, int args)
        : QueuedPlotCache(word, filename, line, pos, args)
    {
    }
    virtual ~TextPlotCache() {}

    virtual bool PlotCached();
};

/**  StcWindow is the STC derived editor window, it contains the
    actual STC control that interfaces with the aui editorfarm
    notebook. 

    dwell issues :
       1. The dwell start gets called when the stc is not (necessarilly) the
	focused editor - this may be because its in an AUI notebook?
        -- factor into a dwellaphore...
	2. Dwelling interferes with the calltips that have number buttons,
	since you have to close, then reopen the calltip.
	-- need a dwellaphore, a semaphore for a dwell, har har har *cough* *spit*
	3. Since dwelling uses calltips, you shouldn't insert new code when you 
       click in the calltip (other than on a number button), which is 
		what would happen with a calltip, autocomplete.
	4. Should there be a dwell off time?

    5. in debug mode, the calltips should switch from function and method, to 
	link up with the debugger to show values.
*/

class StcWindow : public wxStyledTextCtrl
{
    DECLARE_EVENT_TABLE()
protected:
    ewView*  m_view;                         ///< the view the STC is associated with.
    int      m_context_line;                 ///< used to capture the line where a context menu is brought up or margin clicked.
    int      m_context_pos;                  ///< used to capture the position in the line where a context menu is brought up.
    bool     m_brace;                        ///< the flag to use brace matching, since it is in a time critical region 125664
    bool     m_fold;                         ///< the flag to use code folding, since it is in a time critical region 125664
    bool     m_popupmenu;                    ///< flag whether popup menu is up
    int      m_type_ahead_delay;             ///< From config.  Default delay 500ms.  135509
    int      m_highlight_delay;              ///< Delay before triggering automatic highlighting 135807
    wxString m_match_word;                   ///< The word we want to match for syntax highlighting 135807
    bool     m_highlight_enable;             ///< Does the user want to use syntax highlighting? 135807
    bool     m_highlight_match;              ///< Do we currently have a word to highlight? 135807
    bool     m_match_count_displayed;        ///< Are we currently showing the match count? 135807
    int      m_mousewheel_lines;             ///< Number of lines to scroll with the mousewheel
    wxTimer  m_highlightTimer;               ///< Timer to holdoff highlighting a new word 135807
    wxTimer  m_typeAheadTimer;               ///< Timer to holdoff on type-ahead help 135509
    bool     m_mouse_down;                   ///< variable that keeps track of the mouse down state
    bool     m_clipboard_cleared;            //(131329) ///< variable that keeps track of the clipboard
    int      m_was_debugging;                ///< Keep track of debugging state 135509
    int      m_prev_lines;                   ///< Keep track of the number of lines
    wxTimer  m_m2Timer;                      ///< Timer to block m2 scroll+paste 137694
    int      m2_paste_mode, m_paste_holdoff; ///< mode for m2 paste 137694
    bool     m_hyperlink_enabled;            ///< Indicates is hyperlinks active at this moment
    bool     m_hyperlink_clicked;            ///< Indicates is hyperlink selected
    int      m_hyperlink_word_start;         ///< Word start pos at which hyperlink was activated. (-1) by default
    wxTimer  m_ttipTimer;                    ///< Timer to show tool tip
    int      m_ttip_move_radius;             ///< User is not a 'sniper', he needs some tolerance while moving the mouse
    wxPoint  m_ttip_exit_point;              ///< Position at which tooltip was showed (-1,-1) by default
    int      m_ttip_exit_word_start;         ///< Word start pos at which tooltip was showed. (-1) by default
    bool     m_ttip_once_hidden;             ///< Indicates is tooltip was once hidden for current word
    bool     m_ttip_suppress_till_done;
    int      m_maxScrollWidth;
    bool     m_hyperlink_in_progress; ///< to help the dwell not stomp on the hyperlink - 147926 MEM 2013-05-06
    bool     m_suppress_chkBox;       //SPR162794
    bool     m_alt_down;

    std::string GetFilename();

public:
    /** StcWindow constructor
      @param vv  is the view this controls is linked to
      @param parentw  is the aui notebook tab in the editor farm
      @param pos  is the position (aui notbook will override this)
      @param size  is the size of the control (aui notbook will override this)
      @param style  is the window styles flag
  */
    StcWindow(ewView* vv, wxWindow* parentw, const wxPoint& pos, const wxSize& size, signed int style);
    void            OnFocusWindow(wxFocusEvent& event); // focus
    ewView*         GetView() const { return m_view; }
    IdeStcDocument* GetStcDocument() const { return (IdeStcDocument*)(m_view ? m_view->GetDocument() : NULL); } //aararaty 140127
    void            OnContextMenu(wxContextMenuEvent& event);                                                   // define own popup menu
    void            OnCharAdded(wxStyledTextEvent& event);
    void            OnMarginClick(wxStyledTextEvent& event);
    void            OnUpdateUI(wxStyledTextEvent& event);
    void            OnKeyUp(wxKeyEvent& event);
    void            OnKeyDown(wxKeyEvent& event);
    void            OnCalltip(wxStyledTextEvent& event);
    void            OnDwell(wxStyledTextEvent& event);

    void OnChange(wxStyledTextEvent& event);  // something changed ... used to report back to ewdocview framework
    void OnUriDrop(wxStyledTextEvent& event); // Only on the GTK+ version. Indicates that the user has dragged a URI  such as a file name or web address onto Scintilla. The container could interpret this as a request to open the file.
    void OnDoDrop(wxStyledTextEvent& event);
    void OnModifyRo(wxStyledTextEvent& event); //When in read-only mode, this notification is sent to the container if the user tries to change the text.
    void OnMouse(wxMouseEvent& event);
    void OnMouseWheel(wxMouseEvent& event);
    void OnSubmenu(wxCommandEvent&);      // submenus are handled differently in context menus! 1-13-09 VG
    void OnTimerTypeAhead(wxTimerEvent&); // 135509  Hold-off timer for type-ahead help
    void OnTimerHighlight(wxTimerEvent&); // 135807  Hold-off timer for highlighting matching elements
    void OnUpdateNotification(wxTimerEvent&);
    void OnWindowScroll(wxScrollWinEvent& event); // 135807
    void OnCommand(wxCommandEvent& event);

    bool Load(const wxString& filename);
    bool Save(const wxString& filename);
    void Close();

    int getContextPos();
    int getContextLine();

    virtual void SetupCMode();

    const wxString GetStatusString(); // get row, col, ins/owr, dirty for status bar
    // push the config settings into the window
    void ApplyConfig();
    bool GetConfigBrace(); // return bracematch flag  125664
    /** f1 help decider functionality for 126465
       @param cpos  pass in the current position
       @param inword  this is the word the current position is in
       @param pword  this is the previous word 
       @param pword  this is the next word 
       @param psep these are the character that seperate the word and previous word, if any
       @param nsep these are the character that seperate the word and next word, if any
       @return returns  true if the cpos identified a word otherwise it returns false.
   */
    int  WordInfo(int cpos, wxString& inword, wxString& pword, wxString& nword, wxString& psep, wxString& nsep);
    void RecalcLineMargin(); // Recalculate line-number margin width when user adds new lines (135062)


    // special cased so we don't use a deleted view
    ewView* StartClosing()
    {
        ewView* tmp = m_view;
        m_view      = NULL;
        return tmp;
    }                                                   // SPR 135722 06/21/2011
    void CancelClosing(ewView* view) { m_view = view; } // SPR 135722 06/21/2011

    void HighlightVisibleMatches(const wxString& in_word);                         //135807
    void ClearHighlighting();                                                      //135807
    int  FindSelection(search_direction srch_dir, int flags, bool notify = false); //135807
    void SetStcBackgroundColor(wxColour clr);
    void FoldCode(bool all_levels, bool fold_the_code); // 136539

    bool IsHotSpot(const wxPoint& position);
    void OnHotSpot(const wxPoint& position);
    void NavigateTo(const wxString& fileNameGoTo, int lineNumGoTo, int posGoTo, int wordPos);
    void StartHotSpot(bool isCtrl);
    void FinishHotSpot();
    void EnableHyperlinks(bool enable);
    void StartHotSpotHighlighter(int pos);
    void StopHotSpotHighlitghter();

    void SuppressToolTips();
    void EnableToolTips();
    void HideToolTip();
    void StartToolTipTimer();
    void OnToolTipTimer(wxTimerEvent&);

    void ToggleComments(); //136539
    // remove direct variable accesses in event handlers 137694
    int  GetTypeAheadDelay() const;
    int  GetHighlightDelay() const;
    bool GetHighlightEnable() const;
    bool GetHighlightMatch() const;
    bool GetMatchCountDisplayed() const;
    int  GetMousewheelLines() const;
    bool GetMouseDown() const;
    bool GetClipboardCleared() const;
    int  GetWasDebugging() const;
    int  GetPrevLines() const;
    void SetMatchCountDisplayed(bool);
    void SetPrevLines(int);
    void SetClipboardCleared(bool);
    void SetWasDebugging(int);
    void SetMouseDown(bool);
    void SetHighlightMatch(bool);
    void StartHighlightTimer();
    void Start2HighlightTimer();
    void StopHighlightTimer();
    bool HighlightTimerRunning() const;
    void StartTypeAheadTimer();

    void SetM2PasteHoldoff(int);
    int  GetM2PasteMode() const;
    int  GetM2PasteHoldoff() const;
    void StartM2PasteTimer();                  // 137694 trap m2 scroll + paste
    void OnM2ScrollPaste(wxTimerEvent&);       // 137694 trap m2 scroll + paste
    void OnMouseMiddleUp(wxMouseEvent& event); // the real selection paste event handler

    void AdjustHScrollbar(int lineNo = -1);
    int  FindVariableHierarchy(int startPos);
    bool GetValueSuppressChkBox() { return m_suppress_chkBox; } //SPR162794
    void SetValueSuppressChkBox(bool value) { m_suppress_chkBox = value; }

    // LSP stuff
private:
    stgcore::LSP::LSPManager  lspManager;
    stgcore::LSP::LSPOptions& lspOptions;
};

//
// This code adapted from code in steprint.cpp, from the wxStEdit control in the wx code repository
class IdeStcPrintout : public wxPrintout
{
public:
    IdeStcPrintout(StcWindow* editor, const wxString& title = wxEmptyString, const wxString& header = wxEmptyString, const wxString& footer = wxEmptyString);
    virtual bool OnBeginDocument(int startPage, int endPage);
    virtual void OnEndDocument();

    virtual bool HasPage(int page); // wxWin starts at page 1
    virtual bool OnPrintPage(int page);
    virtual void GetPageInfo(int* minPage, int* maxPage, int* pageFrom, int* pageTo);

    // Get/Set the wxPrintData/wxPageSetupData that will be used
    //   if NULL then one will be created on first use and deleted when the
    //   program exits.
    const wxPageSetupData* GetPageSetupData();
    // Set the wxPrintData/PageSetupData, if !is_static then it will be deleted
    //   when the program exits

protected:
    bool PrintScaling(wxDC* dc);
    void PrintHeaderFooter(wxDC* dc, int page);

    StcWindow* m_editor;        // parent window
    int        m_margin0_width; // remember original widths
    int        m_margin1_width;
    int        m_margin2_width;
    int        m_edge_mode;

    wxArrayInt m_pages;            // starting position of each page
    wxRect     m_pageRect;         // the dc rect of the whole page
    wxRect     m_printRect;        // the dc rect of the page - margins
    int        m_drawPointSize;    // point size of the font used for printout
    wxString   m_header;           // header string
    wxString   m_footer;           // footer string
    int        m_headerHeight;     // pixels allocated to header
    int        m_footerHeight;     // pixels allocated to footer
    int        m_pageNumberHeight; // pixels allocated to page number
    bool       m_pageNumber;       // flag to print page number
    wxPoint    m_headerLoc;        // location to print the header
    wxPoint    m_footerLoc;        // location to print the footer
    wxPoint    m_pageNumberLoc;    // location to print the page number

private:
    DECLARE_ABSTRACT_CLASS(IdeStcPrintout)
};

/** The ewView class can be used to model the viewing and editing component 
    of an application's file-based data. It is part of the document/view framework 
    and cooperates with the ewDocument, ewDocTemplate and ewDocManager classes.
*/
class IdeStcView : public ewView
{
    DECLARE_DYNAMIC_CLASS(IdeStcView)
private:
    wxWindow*   m_frame;           ///< pointer to the parent wxWindow object
    StcWindow*  m_stc;             ///< pointer to the StcWindow
    ewViewIcons current_icon;      ///< current icon being used
    wxTimer     m_calltipTimer;    ///< Timer to hide calltips if requested 126103
    int         m_calltipDuration; ///< how long to display the tips

    bool             m_bFirstTime;       //AA. flag is used to set selection scope, when start find in selection
    bool             m_bSelectedLines;   //AA. is there styled selection
    int              m_queue_plot_delay; ///< Delay before activating the queue plot request 142511
    wxTimer          m_queuedPlotTimer;  ///< Timer to create a Plot document if debugger was busy 142511
    QueuedPlotCache* m_queuedPlotCache;  ///< cache to hold what to send to newly created Plot document  if debugger was busy 142511

public:
    IdeStcView();
    ~IdeStcView();
    StcWindow* GetEditor() const { return m_stc; }

    // update the menus and toolbars based upon contextual change
    void UpdateMenus();    ///< just stc envision related menus
    void UpdateToolbars(); ///< just stc envision related toolbars

    bool            OnCreate(ewDocument* doc, signed int flags);
    void            OnDraw(wxDC* dc);
    void            OnUpdate(ewView* sender, wxObject* hint = (wxObject*)NULL);
    bool            OnClose(bool deleteWindow = true);
    void            GotoLine(int);
    void            GotoLineCentered(int); // for better presentation 3-16-2009
    void            OnFind(wxFindDialogEvent&);
    void            OnCommand(wxCommandEvent&);
    void            OnTimer(wxTimerEvent&); // 126103
    IdeStcPrintout* OnCreatePrintout();

    int  FindString(const wxString& findString,
                    int start_pos = -1, int end_pos = -1,
                    int  flags           = -1,
                    int* found_start_pos = NULL, int* found_end_pos = NULL); //AA.
    int  ToScintillaFlags(int flags);                                        //AA.
    void StyleSelection(int start, int end);                                 //AA.
    void ClearStyledSelection(int start, int end);                           //AA.

    void SetStartFindInSelection(bool bFindInSelection) { m_bFirstTime = bFindInSelection; } //AA.

    int ReplaceAllStrings(const wxString& findString,
                          const wxString& replaceString,
                          int             flags); //AA.

    //replace in selection
    int ReplaceAllStrings(const wxString& findString,
                          const wxString& replaceString,
                          int flags, int start /* = 0*/, int end /* = -1*/); //AA.

    void FindReplace(const wxString& findString,
                     const wxString& replaceString,
                     int flags, bool bFindNext, bool& bReachEnd); //AA.

    void SelectionOnMouse(wxPoint& pt); //AA.
    void EnableDialogReplaceButt(bool bEnable);


    /// returns false if the debugger service is still coming up. returns true if
    /// if the service is fully initialized or doesn't exist.
    virtual bool        WaitForDebugger(); // reverse logic of GetDebuggerOn
    virtual exIdHandles GetMenuHandles();
    virtual exIdHandles GetToolbarHandles();

    virtual bool OnUserFlags(signed int userflags); // process user flags as line num
    virtual void ChangeAuiTitle(const wxString&);   ///< for aui gui changes
    virtual void ChangeAuiBitmap(ewViewIcons);      ///< for aui gui changes
    virtual void OnChangeFilename();

    // service to find function line number 125883
    virtual int GetFunctionDefinitionLine(const wxString&);

    //calltip duration handling
    void StartCalltipCountdown(); // 126103
    void StopCalltipCountdown();  // 126103
    void SetCalltipDuration(int); // 126103


    void             StartQueuedPlotTimer(QueuedPlotCache* plotCache); //142511
    QueuedPlotCache* GetQueuedPlot() { return m_queuedPlotCache; }     // 142511
    void             DeleteQueuedPlotCache()
    {
        if (m_queuedPlotCache)
            delete m_queuedPlotCache;
        m_queuedPlotCache = NULL;
    }                                                              // 142511
    int  GetQueuedPlotDelay() const { return m_queue_plot_delay; } // 142511
    void OnTimerQueuedPlot(wxTimerEvent&);                         // 142511  Hold-off timer for plotting when the system is busy
};

struct BreakpointMarker
{
    int  markerHandle;
    bool enabled;
};

/** The ewDocument class can be used to model an application's object and 
    file-based data. It is part of the document/view framework, and cooperates 
    with the ewView, ewDocTemplate and ewDocManager classes.
 */
class IdeStcDocument : public ewDocument
{
private:
    DECLARE_DYNAMIC_CLASS(IdeStcDocument)

    std::unordered_map<int, BreakpointMarker> m_breakpointMarkers; // key is original line number

    int                     getMarkerCurLine(int line) const;
    int                     getMarkerOrgLine(int line) const;
    const BreakpointMarker* getBreakpointMarker(int line) const;
    void                    updateBreakpointMarkers(std::set<int>& lines, StcWindow* stc);
    bool                    isBlankLine(int line) const;

protected:
    wxString m_debugTipVar;      // what the tip should be for, if the var name does not match the hover word,
                                 // then do not proceed to fetching the string.
    wxString m_debugTipStr;      // what the tip text should be, if is wxEmptyString, then no tip is available.
    int      m_debugTipPosition; // where a tip should be created from
    bool     m_modify_ignored;   ///< return fal
    int      m_internal_debug;   ///< for internal debugging 125621

    virtual void            set_debug_tip_var(const wxString& name); // for debugging tool tip usage
    virtual void            set_debug_tip_str(const wxString& tip);  // for debugging tool tip usage
    virtual void            set_debug_position(int pos);             // set debug tip position
    virtual const wxString& get_debug_var();                         // retrieve debug var
    virtual const wxString& get_debug_tip();                         // retrieve debug tip
    virtual int             get_debug_position();                    // retrieve debug tip position

public:
    IdeStcDocument();
    virtual ~IdeStcDocument() {}
    wxSTD ostream& SaveObject(wxSTD ostream& stream);
    wxSTD istream&              LoadObject(wxSTD istream& stream);
    virtual bool                OnSaveDocument(const wxString& filename);
    virtual bool                OnOpenDocument(const wxString& filename);
    virtual bool                OnCreate(const wxString& path, signed int userflags);
    virtual bool                IsModified(void) const;
    virtual void                Modify(bool mod);
    virtual ewCommandProcessor* OnCreateCommandProcessor();

    virtual void make_file_ctags();

    virtual void breakpoint_marker(int line, break_markers state, int orgLine);
    virtual void compile_marker(int line, general_markers state);
    virtual void current_position_marker(int line);
    virtual void clear_markers(bool all = true);
    virtual int  isDebugging(); ///are we actively using the debugger?

    virtual int set_break_line(int line, int create = true);
    virtual int toggle_break_line(int line, bool state);

    virtual void debug_tip_request(const wxString& forword, int position);        // for debugging tool tip usage
    virtual void debug_tip_reply(const wxString& forword, const wxString& istip); // debugdoc reply
    virtual void debug_tip_cancel();                                              // debug doc cancel

    virtual int  internal_debug();            // are we adding assistive debugging?
    virtual void AppendText(const wxString&); ///< appends the text to the style text control and sets the modified state to true.

    void check_trailing_return(IdeStcView*); // 137949 service to add return at eof

    // MEM 2012-04-16 SPR 142201 - added detectedExtMod so function could indicate if it opened a window.
    // added allowRefresh so caller could tell the function not to resync with SharedMemory.
    virtual bool DetectExternalModification(bool& detectedExtMod, bool allowRefresh = true);

    virtual bool ShouldIBeOpen();
    virtual bool Close();

    virtual wxWindow* GetDocumentWindow() const;

    int         getNumBreakpointMarkers() const { return m_breakpointMarkers.size(); }
    static void saveBreakpointRestoreData(ewDocManager* docMgr);
    static void clearBreakpointRestoreData(ewDocManager* docMgr, debuggerBreakpoints* brkii);
};

//SPR162794 Add Dialog
class MoveExecPtrWarningDialog : public wxDialog
{
public:
    MoveExecPtrWarningDialog(wxWindow* parent);
    virtual ~MoveExecPtrWarningDialog();
    bool IsChecked();

private:
    //(*Handlers(CopyToAllDialog)
    void OnOK(wxCommandEvent& evt);
    void OnCancel(wxCloseEvent& evt);
    void OnChkBox(wxCommandEvent& event);

    static const long ID_OKBTN;
    static const long ID_CHKBOX;

    wxStaticText* StaticText1;
    wxCheckBox*   ChkBox;
    wxButton*     CancelBtn;
    wxButton*     OKBtn;
    bool          nChkBox;
    DECLARE_EVENT_TABLE()
};

#endif
