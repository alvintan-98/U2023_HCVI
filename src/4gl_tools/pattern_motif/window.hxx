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
// Per-window data and operations (see window.cxx file for descriptions of
// functions and data presented here)
//
#ifndef _window_hxx_
#define _window_hxx_

#include "util.hxx"
#include "pundo.hxx"
#include "search.hxx"
#include <support_dlogs.hxx>
#include <evm_tab_manager.hxx>  // 152038 add MTD domain controls


#define MAX_PANES 6  ///< maximum number of split screens
// If you change the fonts significantly, these dumb constants should be
 // updated to fix the appearance of the controls at the top of the window.
 // Since Motif doesn't do centering, but centering looks best, we guess at
 // relative offsets of the LTX bitmap label vs. a text field vs. a button,
 // but hedge the bet by attaching to both the top an bottom of a centering
 // m_mainForm widget so centering stays correct across font and pixmap changes
 // at the expense of stretching some widgets larger than they'd like to
 // be.  Stretching looks worst on text fields, so it's best to leave
 // wiggle room by stretching everything else by a few pixels.
const int BM_BTN_OFFSET = 4;
const int BM_TEXT_OFFSET = 3;

class PatToolApp;
class PatternEditor;
class BGMenus;
class TopMenus;

// make the pattern editor widget do M2 mouse wheel action ??
// not working so far...:(
void AddPatMouseEventHandler( Widget widget );



// ====================================================================================
/// This represents the control panel for the pattern tool. Mainly,
/// it manages the modified LTX display, the Pattern: button,
/// the Pattern Text widget and then the editors -- this is the big kahuna
/// b/c all access to the editor comes through this
// ====================================================================================
class PatternControl {
  Widget      _ctrlForm;                  /// PatToolApp container form for the entire control panel
  Widget      _editorForm;                /// PatToolApp container form for the editor panel
  Widget      m_pat_type;                 /// pattern type name widget
  Widget      m_patNameText;   	          /// Pattern name text field
  Widget      m_ltxLbl;	    	          /// LTX banner label
  Widget      m_privacyLabel;	    	  /// privacy label
  Widget      m_dirArrow;	    	  /// Tab/vector direction arrow button
  Widget      m_PatternTabForm;           /// top area container for domain tabs
  int         m_modified;     	          /// Modified visual-indicator on/off
  std::vector <PatternEditor *> m_pattern_editors; /// PatternEditor *m_pattern_editor  PatternEditors 152653 change API for MTD project
  evm_tab_manager *m_domain_tabs;         /// 152038 tab mamanger for domains
  int         m_error_domain;             /// 152653 a mtd compliant methodology to seek errors for all domains
  int         m_error_vector;
  std::vector <PatternEditor *> m_mothball_editors; /// mothball array for PatternEditor reuse 152653

protected:
    /// puts the widgets in place and allocates a pattern editor for each
    /// supportted compile mode
    void initMe();

    /// clears the m_tool_compile_mode and then unmanages all of the current
    /// editor's widgets.(eg it calls editor.Hide())
    void deActivateEditor();


    int CheckDomainNextError( bool gothere ); // implementation to seek and display next update workspace errors.
    int CheckDomainPrevError( bool gothere ); // implementation to seek and display prev update workspace errors.

public:
    ///////////////////////////////////////////////////////////////////////////////
     ////////////////////////////////////  Management  ////////////////////////////
     //////////////////////////////////////////////////////////////////////////////
    /// basic contructor
     PatternControl( Widget ctrlForm, Widget editorForm, Cosmos::CapArea::Pointer mycap );
     virtual ~PatternControl();

    Widget getEditorForm() const { return _editorForm; } // so we can make the patternEditor ctor simpler
    Widget getPrivacyLabel() { return m_privacyLabel; }

    /// sets the m_tool_compile_mode to which, and then manages all of the compile
    /// mode's editor's widgets. (eg it calls editor.Show())
    void activateEditor();

    /// deactivates the current editor if it isn't the same mode and tells the appropriate
    /// editor to load the pattern and then activates it.
    int AttachExistingPattern( const char *patName ); // 152653 removed segmentNumber

    virtual void ClearWindow(int badPattern=FALSE);

    ///////////////////////////////////////////////////////////////////////////////
    //////////////////////////////////// Editor Access ////////////////////////////
    ///////////////////////////////////////////////////////////////////////////////

    /// gets the specified domain editor, if not found will return NULL
    PatternEditor * GetDomainPatternEditor( int domain_number ); // 152653 change API for MTD project
    /// gets the specified (active domain) editor, if not found will return NULL
    PatternEditor * GetPatternEditor();

    /// adjusts the bottom offset of all of the editors bottom for use when turning
    /// on/off the status bar viewing.
    void SetEditorBottom( int offset);

    ////////////////////////////////////////////////////////////////////////////////
    ///////////////////////////////// Control Widget API ///////////////////////////
    ////////////////////////////////////////////////////////////////////////////////

    /// set the string for the pattern execution mode (this is NOT VLSI vs DMSD)
    virtual void SetPatTypeName(const char *name);

    /// set the direction arrow and then update the top level menus
    virtual void SetTabDir(int moveVertical);
    virtual void SetModifiedIndicator(int state);
    virtual int GetModifiedIndicator() const { return m_modified; }  //UDIG other edit checker

    /// set the Pattern Name text widget, changing the pattern can cause the
    /// editors to be switched
    virtual void SetPatName(const char *name);

    /// Get the name currently displayed in the Pattern: text field in the
    /// window.  Must be freed by the caller with XtFree()
    char *GetPatName();

    void ReloadWindow ( bool hrds, bool defs, bool scan, bool ukn );  // clear window for reload

    ////////////////////////////////////////////////////////////////////////////////
    ///////////////////////////// Control Widget Callbacks /////////////////////////
    ////////////////////////////////////////////////////////////////////////////////

    static void patBtnCB(Widget , XtPointer clientData, XtPointer);
    static void patNameCB(Widget w, XtPointer clientData, XtPointer callData);

    ////////////////////////////////////////////////////////////////////////////////
    //////////////////////////////////// domain tabs ///////////////////////////////
    ////////////////////////////////////////////////////////////////////////////////
    // append a pattern editor for Domain[domain number];
    void AppendPatternEditor ( int domain_number );
    // removes all pattern editors except the first one
    void RemovePatternEditors ();

    void reconfigure_domains ( int num );
    void set_domain_name ( int, const char *, Pixel bgcolor );
    void select_domain_tab ( int num, int cb=false );

    void SeekNextError() ;  // way to seek next error without arguments
    void SeekPrevError() ;  // way to seek prev error without arguments

};




// ====================================================================================
/// Top of the food chain for the pattern editors. It is an abstract class for
/// the VLSIPatternEditor (aka PTWindow - control form stuff) and the DMSDPatternEditor
// ====================================================================================
class PatternEditor
{
protected:
  PatternControl *_control;             ///< Tool Pattern Control Panel
  BGMenus *m_BGMenus;                   ///< popup menus
  Widget _editorForm;                   ///< the pattern editors all share this one form
  ReplaceDialog *m_replaceDialog;  	///< Find/replace dialog data
  PatternData m_patData; 	    	///< Access to the pattern data
  Widget m_splitPane;		    	///< Paned win. for splitting text area
  Widget m_patDispPanes[MAX_PANES];	///< patDisp widgets of each pane
  int m_nPanes;		                ///< Number of panes
  Widget m_lastFocus;		    	///< The last pane to have kbd. focus
  int m_lastSelType;	    	    	///< Used for detecting selection change for dimming/undimming menus
  int m_ignoreMod;	    	    	///< If true, do not record the next modify callback for undo.
  std::vector <edded *>m_capData;       ///< cap data source for pattern editors
  ev_object_finder *m_object_finder;    /// from UDIGPatternEditor
  Cosmos::CapArea::Pointer m_cap;       ///< cached cap ptr
  int m_domain;                         /// domain number for this editor

  virtual BGMenus *createBGMenus();
  virtual void attachExistingPattern(const char *patName ); // 152653 removed segmentNumber
  virtual Widget createPatDispForm(int panePosition, int domain_number );
  Widget GetLinkWidget();  // for pane[0] only, splits are ignored.

public:

  ////////////////////////////////////////////////////////////////////////////////
  ///////////////////////////////      Management   //////////////////////////////
  ////////////////////////////////////////////////////////////////////////////////

  /// base class contructor
  PatternEditor( PatternControl * controller, Cosmos::CapArea::Pointer mycap, int domain_number );
  virtual ~PatternEditor();  // dtor - what an idea.


  void Split();  ///< method to split the pattern editor screen
  void ClosePane();  ///< closes the latest (largest) screen split
  virtual void RefreshDisplay();
  virtual void ClearWindow(int badPattern=FALSE);

  /// set the attachment offset of the editor's internal containing form
  void SetBottomOffset(int offset);
  void SetShowLinkToggle( bool, bool );
  bool GetLinkState();  // for pane[0] only, splits are ignored.

  /// editor is being "closed".
  void Hide();

  /// editor is being "opened"
  void Show();

  ////////////////////////////////////////////////////////////////////////////////
  ///////////////////////////////      Accessors    //////////////////////////////
  ////////////////////////////////////////////////////////////////////////////////

  // for dataport to pattern editor coupling
  edded *GetDataPort( Widget wid ) const;
  edded *GetDataPort( int ) const;
  Cosmos::CapArea::Pointer GetCapPort() const { return m_cap; } ///< cached cap ptr
  void DestroyDataPort ( Widget key ); // destroy all DataPort the requested split
  static void destroyPatEdCB ( Widget, XtPointer, XtPointer );

  /// get the slit pane widget probably building a patDispPane
  Widget GetSplitPane() { return m_splitPane; }

  /// returns the Editor's pattern data pointer
  PatternData *GetData() { return &m_patData; }

  /// what patDispPane had the last focus
  Widget GetLastFocus() { return m_lastFocus; }
  void SetLastFocus(Widget w) { m_lastFocus = w; }

  /// returns m_patData.PatternLoaded
  Boolean PatternLoaded();

  /// determines the proper value fo the vector id enumeration
  int GetVectorId() {return PDFV_VECTOR;}  /// determines the proper value for the vector id enum
  int GetMicroId() { return PDFV_MICRO;} /// returns the proper value for the MICRO enum
  int GetLabelId() { return PDFV_LABEL;} /// returns the proper value for the LABEL enum
  int GetDspId() { return PDFV_DSP;} /// returns the proper value for the DSP enum
  int GetSyncId() { return PDFV_SYNC;} /// returns the proper value for the SYNC enum
  int GetEventId() { return PDFV_SYNC;} /// returns the proper value for the SYNC enum
  int GetAllFieldsId() { return PDFV_ALL_FIELDS;} /// returns the proper value for the ALL_FIELDS enum
  int GetCommentBeforeId() { return PDFV_COMMENT_BEFORE;} /// returns the proper value for the COMMENT_BEFORE enum
  int GetCommentAfterId(){ return PDFV_COMMENT_AFTER;} /// returns the proper value for the COMMENT_AFTER enum

  void SetDomain ( int domain_nmber );  // 152653 embed domain number
  int GetDomain() const;

  ////////////////////////////////////////////////////////////////////////////////
  ///////////////////////////////      Control     //////////////////////////////
  ////////////////////////////////////////////////////////////////////////////////
  virtual bool GetEditorModified() const; // is this editor dirty
  virtual void SetModifiedIndicator(int state); /// calls patterncontrol
  virtual void SetTabDir(int moveVertical);   /// calls patterncontrol
  virtual char *GetPatName();    /// calls patterncontrol

  ////////////////////////////////////////////////////////////////////////////////
  ///////////////////////////////      Behaviors    //////////////////////////////
  ////////////////////////////////////////////////////////////////////////////////

  virtual void doPatternRenameCB(const char* szNewName);
  void SetOverstrike(int state);
  void SetVectorOverstrike(int state);
  void SetConstrainToHeader(int state);
  void SetInlineHeaders(int state);
  virtual int AttachExistingPattern(const char *patName ); // 152653 removed segmentNumber
  void SetPatDispResource(const char *resource, XtArgVal value);
  void givePatDispFocus();
  void ShowFindDialog(int forReplace) { m_replaceDialog->Show(this, forReplace); }
  int CanUndo();
  int CanRedo();
  void Undo();
  void Redo();
  int UpdateWorkspace( std::vector <std::string> &results ); // 152653 add results API

  void ReloadWindow ( bool hrds, bool defs, bool scan, bool ukn );  // clear window for reload
  void ReloadDomain ( bool hrds, bool defs, bool scan, bool ukn );  //152653 clear domain for reload

  // UDIGPatternEditor reintegration
  virtual void PatternSetCursorPos(Widget w, int vector, int field, int pos,int scrollTo=True);
  virtual void PatternScrollTo(Widget w, int newTopVector, int newVectorLine);
  virtual void PatternGetCursorPos(Widget w, int *vector, int *field, int *pos);
  virtual void PatternGetScrollPos(Widget w, int *topVector, int *topVectorLine);
  virtual void AbortDialogs(int leaveLogDialog);

  Boolean ChangeTimeSet(const char * timeSet, Boolean useMenuContext);

  virtual void handleModify(int vector, int nVectorsInserted, int nVectorsDeleted,
			    int nVectorsRestyled, int inField, int fieldPos, int nCharsInserted,
			    int nCharsDeleted, int nCharsRestyled, const char *deletedText);
  static void typeMenuCB(Widget w, XtPointer clientData, XtPointer callData);

  virtual int SemOtherEditChecker();  // UDIG other edit checker if sem is free
  virtual void SemSetEditState( int );  // UDIG set edit state if sem is free

  static void linkChangedCB(Widget, XtPointer clientData, XtPointer);  // tell when the group linking changes
};


// ====================================================================================
//
// WAS PTWindow and the PTWindow (pattern tool window) class holds per-pattern-window
// information and processes actions on the controls at the top of the
// window.  Since the tool is currently not a multi-window application,
// per-pattern-window information means most of the global data for the
// tool.  The tool is organized this way to hold open the possibility of
// becomming a multi-window application, capable of displaying several
// different patterns at once.
// 143380 going back to a single control ( as the third one, remove the other two later )
// note - use the "D" series of pattern controls
// ====================================================================================



#endif
