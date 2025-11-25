/////////////////////////////////////////////////////////////////////////////
// Name:        IdeOutlineEditor.h
// Purpose:     Styled text Ctrl ewView
// Author:      Vardan Kurkchiyan
// Licence:     wxWindows Licence
/////////////////////////////////////////////////////////////////////////////

#ifndef IDEOUTLINEEDITOR_H
#define IDEOUTLINEEDITOR_H

#include <wx/stc/stc.h>
#include <wx/toolbar.h>
#include <set>


#ifndef EWDOCVIEWH 
#include "EWDocView.h"
#endif

#ifndef IDESTCEDITOR_H
#include "IdeStcEditor.h"
#endif

#ifndef IDEOUTLINEIMMEDIATE_H
#include "IdeOutlineService.h"
#endif

#ifndef OUTLINECONFIG_H
#include "IdeOutlineConfig.h"
#endif

#include <memory>
#include "LSPManager.h"

class IdeFrame;
class IdeOutlineDocument; // Forward declaration

class StcOutlineWindow: public wxStyledTextCtrl
{ 
	DECLARE_EVENT_TABLE() 
	protected:
		ewView *m_view; ///< the view the STC is associated with.
		int m_context_line; ///< used to capture the line where a context menu is brought up or margin clicked.
		int m_context_pos; ///< used to capture the position in the line where a context menu is brought up.
		bool m_brace; ///< the flag to use brace matching, since it is in a time critical region 125664
		bool m_fold; ///< the flag to use code folding, since it is in a time critical region 125664
		bool m_popupmenu; ///< flag whether popup menu is up
		int m_type_ahead_delay;     ///< From config.  Default delay 500ms.  135509
		int m_highlight_delay;      ///< Delay before triggering automatic highlighting 135807
		wxString m_match_word;      ///< The word we want to match for syntax highlighting 135807
		bool m_highlight_enable;    ///< Does the user want to use syntax highlighting? 135807
		bool m_highlight_match;     ///< Do we currently have a word to highlight? 135807
		bool m_match_count_displayed;///< Are we currently showing the match count? 135807
		int  m_mousewheel_lines;     ///< Number of lines to scroll with the mousewheel 
		wxTimer m_highlightTimer;   ///< Timer to holdoff highlighting a new word 135807
		wxTimer m_typeAheadTimer;   ///< Timer to holdoff on type-ahead help 135509
		bool m_mouse_down;         ///< variable that keeps track of the mouse down state
		bool m_clipboard_cleared;  //(131329) ///< variable that keeps track of the clipboard
		int m_prev_lines;          ///< Keep track of the number of lines
		wxTimer m_m2Timer;         ///< Timer to block m2 scroll+paste 137694
		int m2_paste_mode, m_paste_holdoff; ///< mode for m2 paste 137694  
		bool m_hyperlink_enabled;  ///< Indicates is hyperlinks active at this moment
		bool m_hyperlink_clicked;  ///< Indicates is hyperlink selected
		int m_hyperlink_word_start;///< Word start pos at which hyperlink was activated. (-1) by default
		wxTimer m_ttipTimer;       ///< Timer to show tool tip
		int m_ttip_move_radius;    ///< User is not a 'sniper', he needs some tolerance while moving the mouse
		wxPoint m_ttip_exit_point; ///< Position at which tooltip was showed (-1,-1) by default
		int m_ttip_exit_word_start;///< Word start pos at which tooltip was showed. (-1) by default
		bool m_ttip_once_hidden;   ///< Indicates is tooltip was once hidden for current word
		int m_maxScrollWidth;
	public:
		/** StcOutlineWindow constructor
		  @param vv  is the view this controls is linked to
		  @param parentw  is the aui notebook tab in the editor farm
		  @param pos  is the position (aui notbook will override this)
		  @param size  is the size of the control (aui notbook will override this)
		  @param style  is the window styles flag
		 */
		StcOutlineWindow(ewView *vv, wxWindow *parentw, const wxPoint& pos, const wxSize& size, signed int style);
		void OnFocusWindow( wxFocusEvent & event); // focus 
		ewView *GetView() const { return m_view; }
		IdeOutlineDocument* GetStcDocument() const {   return  (IdeOutlineDocument*)(m_view  ?  m_view->GetDocument()  :  NULL); } //aararaty 140127
		void OnContextMenu(wxContextMenuEvent& event); // define own popup menu
		void OnCharAdded(wxStyledTextEvent &event);
		void OnUpdateUI(wxStyledTextEvent &event);
		void OnKeyUp(wxKeyEvent& event);
		void OnKeyDown(wxKeyEvent& event);

		void OnChange(wxStyledTextEvent &event );  // something changed ... used to report back to ewdocview framework
		void OnUriDrop(wxStyledTextEvent &event );  // Only on the GTK+ version. Indicates that the user has dragged a URI  such as a file name or web address onto Scintilla. The container could interpret this as a request to open the file.  
		void OnDoDrop(wxStyledTextEvent &event );  
		void OnModifyRo(wxStyledTextEvent &event );  //When in read-only mode, this notification is sent to the container if the user tries to change the text.
		void OnMouse     (wxMouseEvent& event);
		void OnMouseWheel(wxMouseEvent& event);
		void OnSubmenu(wxCommandEvent & ); // submenus are handled differently in context menus! 1-13-09 VG
		void OnTimerTypeAhead (wxTimerEvent& ); // 135509  Hold-off timer for type-ahead help
		void OnTimerHighlight (wxTimerEvent& ); // 135807  Hold-off timer for highlighting matching elements
		void OnUpdateNotification(wxTimerEvent&);
		void OnWindowScroll (wxScrollWinEvent& event); // 135807 
		void OnCommand(wxCommandEvent& event);

        bool Load(const wxString& filename, IdeOutlineService* service);
		bool Save(const wxString& filename);
		void Close();

		int getContextPos();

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
		void RecalcLineMargin();  // Recalculate line-number margin width when user adds new lines (135062)


		// special cased so we don't use a deleted view 
		ewView * StartClosing() {ewView * tmp = m_view; m_view = NULL; return tmp;}// SPR 135722 06/21/2011
		void CancelClosing(ewView* view) { m_view = view;} // SPR 135722 06/21/2011

		void HighlightVisibleMatches(const wxString &in_word); //135807
		void ClearHighlighting(); //135807
		void SetStcBackgroundColor(wxColour clr);
		void FoldCode (bool all_levels, bool fold_the_code ); // 136539

		bool IsHotSpot(const wxPoint &position);
		void OnHotSpot(const wxPoint &position);
		void NavigateTo(const wxString &fileNameGoTo, int lineNumGoTo, int posGoTo, int wordPos);
		void StartHotSpot();
		void FinishHotSpot();
		void EnableHyperlinks(bool enable);
		void StartHotSpotHighlighter(int pos);
		void StopHotSpotHighlitghter();

		void HideToolTip();
		void StartToolTipTimer();
		void OnToolTipTimer(wxTimerEvent& );

		void ToggleComments (); //136539
		// remove direct variable accesses in event handlers 137694
		int GetTypeAheadDelay() const;
		int GetHighlightDelay() const;
		bool GetHighlightEnable() const;
		bool GetHighlightMatch() const; 
		bool GetMatchCountDisplayed() const;
		int GetMousewheelLines() const;
		bool GetMouseDown() const;
		bool GetClipboardCleared() const;
		int GetPrevLines() const;
		void SetMatchCountDisplayed( bool ); 
		void SetPrevLines( int );
		void SetClipboardCleared (bool);
		void SetMouseDown(bool);
		void SetHighlightMatch(bool); 
		void StartHighlightTimer(); 
		void Start2HighlightTimer();  
		void StopHighlightTimer();  
		bool HighlightTimerRunning() const; 
		void StartTypeAheadTimer();

		void SetM2PasteHoldoff( int );
		int GetM2PasteMode() const;
		int GetM2PasteHoldoff() const;
		void StartM2PasteTimer();  // 137694 trap m2 scroll + paste 
		void OnM2ScrollPaste (wxTimerEvent& ); // 137694 trap m2 scroll + paste 
		void OnMouseMiddleUp (wxMouseEvent& event);  // the real selection paste event handler

		void AdjustHScrollbar(int lineNo = -1); 

	private:
		stgcore::LSP::LSPManager  lspManager;
		stgcore::LSP::LSPOptions& lspOptions;
};

class IdeOutlinePanel : public wxPanel
{
	DECLARE_DYNAMIC_CLASS(IdeOutlinePanel)
	DECLARE_EVENT_TABLE() 
	public:
		IdeOutlinePanel(wxAuiNotebook *parent = NULL, ewView *view = NULL,
				const wxPoint &position = wxDefaultPosition,
				const wxSize &size = wxDefaultSize);
		~IdeOutlinePanel();

		StcOutlineWindow	*m_stc;
		wxButton	*m_btnExecute;
		wxButton	*m_btnConfig;
		wxButton	*m_btnSaveAs;
	public:
		ewView *GetView();
		ewDocument *GetDocument();

	public: // Message handlers
		void OnButton(wxCommandEvent &event);
		void Execute();
		void SaveAs();
		void ShowSettings();

		void ExecuteImmediateMode();

		// special cased so we don't use a deleted view 
		ewView * StartClosing();
		void CancelClosing(ewView* view);
};

class IdeOutlineView : public ewView
{
	DECLARE_DYNAMIC_CLASS(IdeOutlineView)
	private:
		IdeOutlinePanel *m_midPanel;   //< pointer to the mid layer
		IdeOutlineConfigWindow *m_configWindow;
		ewViewIcons current_icon; //< current icon being used
		bool m_bSelectedLines;

	public:  
		IdeOutlineView();
		~IdeOutlineView();

		StcOutlineWindow *GetEditor();
		// update the menus and toolbars based upon contextual change
		void UpdateMenus(); //< just stc envision related menus
		void UpdateToolbars();//< just stc envision related toolbars

		bool OnCreate(ewDocument *doc, signed int flags);
		void OnDraw(wxDC *dc);
		void OnUpdate(ewView *sender, wxObject *hint = (wxObject *) NULL);
		bool OnClose(bool deleteWindow = true);

		virtual void ChangeAuiTitle( const wxString & ) ; //< for aui gui changes
		virtual void ChangeAuiBitmap( ewViewIcons ); //< for aui gui changes
		virtual void OnChangeFilename();

		void SetupCMode();
		bool CreateConfigWindow();
		void ConfigClosed();

		virtual exIdHandles GetMenuHandles();
		virtual exIdHandles GetToolbarHandles();

	public: // Config window interface
		void SetObject(UTL_ImmediateMode *ol, int do_what = IdeOutlineConfigWindow::OC_REBUILD_ALL );
		void SetDirectory(int whichId, const wxString &path, bool convertToRelative);
		void DoUpdateViews();
		void RebuildItemsList(int listId, bool doReload=true);
		bool RemoveItem(int listId, signed int whichItem, bool updateView=false);
		void ReplaceItem( int listId, const wxString& itemText, signed int index);
		bool AddItems( int whichList, const wxArrayString& itemArray, bool convertToRelative);
		bool MoveItems( int whichList, int from_item, int num_items, int to_item, bool updateView);
		int GetNumItems(int whichId);
		wxString GetItemText(int listId, signed int item, int col);

	protected: // Config window interface utilities
		UTL_ImmediateMode* GetContext();
		bool addDirectories( int listId, const wxArrayString& fileList, bool resolve);
		bool addFlags( int listId, const wxArrayString& fileList);

		bool replaceDirectory( int listId, const wxString& directoryName, signed int index);
		bool replaceFlag( int listId, const wxString& directoryName, signed int index);

		bool removeDirectory(int listId, signed int itemId);
		bool removeFlag(int listId, signed int itemId);

		bool moveDirectory(int listId, int from_item, int num_items, int to_item);
		bool moveFlag( int whichList, int from_item, int num_items, int to_itemw);

		int GetIncludePathsID();
		int GetLibraryPathsID();
		int GetCompilerFlagsID();
		int GetLibraryFlagsID();
		int GetBuildPathID();
		int GetLibraryNameID();
		int GetSourcePathID();

		friend class IdeOutlineConfigWindow;
};

/** The ewDocument class can be used to model an application's object and 
  file-based data. It is part of the document/view framework, and cooperates 
  with the ewView, ewDocTemplate and ewDocManager classes.
 */
class IdeOutlineDocument: public ewDocument
{
	private:
		DECLARE_DYNAMIC_CLASS(IdeOutlineDocument)

	protected :
			bool m_modify_ignored; //< return fal
			int m_internal_debug;  //< for internal debugging 125621

			// Variables used for build process
			wxArrayString m_includePaths; // Include paths for this imm project
			wxArrayString m_libraryPaths; // Libraries location
			wxArrayString m_compilerFlags; // compiler flags used for imm code compile
			wxArrayString m_libraryFlags; // libraries to link and other linking options
			wxString m_buildPath; // Where to build the imm code library
			wxString m_libraryName; // Imm library name
			wxString m_sourcePath; // Imm library name
			bool m_compileType; // compile using -g (debug build, m_compileType == true) or without (release build, m_compileType == false)
			wxString m_outlineObjectName; // Used to recover immediate BaseObject during global refresh

			IdeOutlineService *m_outlineService;
			UTL_ImmediateMode *m_outlineObject;
			wxString m_objName;

	public:
			IdeOutlineDocument();
			virtual ~IdeOutlineDocument();
			virtual bool Save();
			virtual bool OnSaveDocument(const wxString& filename);
			virtual bool OnOpenDocument(const wxString& filename);
			virtual bool OnCreate(const wxString& path, signed int userflags);
			virtual bool IsModified(void) const;
			virtual void Modify(bool mod);
			virtual ewCommandProcessor *OnCreateCommandProcessor(); 

			virtual int internal_debug(); // are we adding assistive debugging?
			virtual void AppendText(const wxString& ); //< appends the text to the style text control and sets the modified state to true.

			void check_trailing_return( IdeOutlineView * ); // 137949 service to add return at eof

			// MEM 2012-04-16 SPR 142201 - added detectedExtMod so function could indicate if it opened a window.
			// added allowRefresh so caller could tell the function not to resync with SharedMemory.
			virtual bool DetectExternalModification(bool& detectedExtMod, bool allowRefresh = true);

			virtual bool Close();

			virtual wxWindow *GetDocumentWindow() const;
			bool checkIMObjectIntegrity();
			bool setDefaultOptions();

			// Build preferences manipulation interface (set/get functions)
			void InitOutlineService();
			IdeOutlineService *GetOutlineService();
			// Paths functions
			int SetObject(UTL_ImmediateMode *ol);
			UTL_ImmediateMode* GetObject();
			void RegisterObjects();
			void GlobalRefresh();
			bool GetIncludePaths(std::set<wxString> &ret);
			bool GetLibraryPaths(std::set<wxString> &ret);
			bool GetLinkerFlags(std::set<wxString> &ret);
			bool GetCompilerFlags(std::set<wxString> &ret);
			wxString GetImmediateFilePath();
			void SetBuildPath(const wxString &path);
			wxString GetBuildPath();

			void SetSourcePath(const wxString& name);
			wxString  GetSourcePath();

			void SetLibraryName(const wxString& name);
			const wxString&  GetLibraryName();

			void TransferFileFullName();
			void TransferIMName();

			void ClearExternalIncludes();
			void AddExternalIncludeDir(const wxString &dir);

			void ClearExternalLibraryDirs();
			void AddExternalLibraryDir(const wxString &dir);

			void ClearExternalLibraryFlags();
			void AddExternalLibraryFlag(const wxString &flag);

			void ClearAppLibBuildDirs();
			void AddAppLibBuildDir(const wxString &dir);

			friend class IdeOutlineView;
};


#endif // IDEOUTLINEEDITOR_H

