/*
** Copyright (C) Trillium A Division of LTX 2007
**               ALL RIGHTS RESERVED
** Author: Val  Greene
** Module: IdeFrame.h
** Created: Feb 26, 2007
*/

/** 
*   This is tte main window for the ide, it contains most of the
*   top level functions.
*/

#pragma once

#ifndef _WX_FRAME_H_BASE_
#include <wx/frame.h>
#endif
#ifndef _WX_AUI_H_
#include <wx/aui/aui.h>
#endif
#ifndef _WX_IMAGE_H_
#include <wx/image.h>
#endif
#ifndef _WX_ARTPROV_H_
#include <wx/artprov.h>
#endif
#ifndef _WX_UTILSH__
#include <wx/utils.h>
#endif
#ifndef _WX_LOG_H_
#include <wx/log.h>
#endif

#include "UTL_ImmediateMode.h"

#include <tt_fdrepdlg.h>//AA.
#include <wx/dnd.h>
#include <wx/process.h>

#ifndef PROGRAMCONTROL_HXX
#include <evxa/ProgramControl.hxx>
#endif

#ifndef MULTISITE_HXX
#include <Multisite.hxx>
#endif

#ifndef EV_EXPRDISPLAYMODE
#include <mtplib/ev_ExprDisplayMode.hxx>
#endif

#ifndef UNISON_FRAMEWORK_H
#include <UnisonFramework.h>
#include "include/EV_Comm.hxx"
#endif

#ifndef IDEIDS_H
#include "IdeIds.h"
#endif
 
#ifndef IDECONFIG_H
#include "IdeConfig.h"
#endif

#ifndef IDESTATUSBAR_H
#include "IdeStatusbar.h"
#endif

#ifndef IDETAGS_H
#include "IdeTags.h"
#endif

#ifndef IDE_UTILITY_H
#include <utility.h>
#endif

#ifndef PROGRAMCONTROL_HXX
#include <evxa/ProgramControl.hxx>
#endif

#ifndef EWOBJECTFINDER_H
#include <ewObjectFinder.h>
#include "include/primitives.h"
#include "include/shmptr_template.hxx"
#include "include/symtab.hxx"
#endif

#include "4gl_tools/gp/lib/GpBridge.h"
#include "4gl_tools/gp/lib/GpDefs.h"
#include "GPDBManagerImpl.h"


#ifdef __WXGTK__
// Pizza ! from ./wxWidgets-2.8.0/contrib/src/mmedia
 #include <X11/Xlib.h>
#include <X11/Intrinsic.h>
#include <gtk/gtkwidget.h>
#include <gtk/gtkwindow.h>
#include <gdk/gdk.h>
#include <gdk/gdkx.h>
#include <gdk/gdkprivate.h>
// To avoid collisions between Qt and GTK signals definitions
// we need to undefine signals before including gtksignals
#undef signals
#include <gtk/gtksignal.h>  // collect client messages...
#include <wx/gtk/win_gtk.h>

#include <queue>

// X11 data structures to talk with enVision
extern Display *DisplayP; 
extern Window WindowID;

#endif

//126913 create UnisonStatusText() function that can automagically clear
#define UTIME_VSHORT 2500
#define UTIME_SHORT 5000
#define UTIME_LONG 15000

enum UStatusTime
{
    USTATUS_VSHORT,
    USTATUS_SHORT,
    USTATUS_LONG,
    USTATUS_FOREVER,
};

#define ASB_USER 0
#define ASB_DEBUG 1
#define IDE_DEFAULT_CONSOLE_HEIGHT 30
#define IDE_WORKING_CONSOLE_HEIGHT 150

bool WaitForDebugger(); // true if debugger still coming up
int AtSourceBreakpoint(); // if true, dont ask for semiphores.
const char *AtSrcBrkptString(int user=0); // what to report for this condition 1-16-09 VG
bool AtBreakpoint(); 

// Note! EWDocView.h must be included last, or else will produce these 
// errors when the program is executed :
// (ide:4534): GLib-GObject-WARNING **: invalid uninstantiatable type 
//      `GtkTextView' in cast to `GtkTextView'

#ifndef EWDOCVIEWH 
#include "EWDocView.h"
#endif
   
class IdeFrame;
class ewDocManager;
class ewMenubarManager;
class ewToolbarManager;
class IdeProcess;
class IdeSettings;
class IdeDebugDocument;
class wxSocketServer;
class wxSocketEvent;
class wxServerEvent;
class AppLibElement;
class RemoteDebugDialog;
class RFFocusFrequencyDlg;
class RFDspFrequencyDlg;

// defined in IdeFrameMenus.cpp
extern const int TOOLS_PLOTWS;
extern const int SUBMENU_PLOTWS_ID;
extern const int SUBMENU_PLOTWSA_ID;
extern const int SUBMENU_PLOTWSB_ID;
extern const int SUBMENU_PLOTWSC_ID;
extern const int SUBMENU_PLOTWSD_ID;
extern const int SUBMENU_PLOTWSE_ID;
extern const int SUBMENU_PLOTWSF_ID;
extern const int SUBMENU_PLOTWSG_ID;
extern const int BROWSER_PANEL;
extern const int EDITOR_PANEL;
extern const int TOOLS_LEDBAR;
extern const int TOOLS_TAGME;
extern const int PROJECT_TB;
extern const int BUILD_TB;
extern const int DEBUG_TB;
extern const int TOOLS_TB;
extern const int SETUP_TB;
extern const int OPTIONS_TB;
extern const int HELP_TB;
extern const int WINDOW_SHOW_LEBBAR;
extern const int WINDOW_SHOW_LAST;
extern const int TOOLS_STATUSINC;
extern const int TOOLS_STATUSCLEAR;
extern const int TOOLS_CONSOLECLEAR;
extern const int TOOLS_SCREENSHOT;
extern const int TOOLS_SCRIPT1;
extern const int TOOLS_SCRIPT2;
extern const int TOOLS_SCRIPT3;
extern const int TOOLS_SCRIPT4;
extern const int TOOLS_SCRIPT5;
extern const int TOOLS_SCRIPT6;
extern const int TOOLS_SCRIPT7;
extern const int TOOLS_SCRIPT8;
extern const int TOOLS_PS_EF;
extern const int HELP_ON_KEYS;

extern const char *tab_regular_xpm[];
extern const char *tab_readonly_xpm[];
extern const char *tab_modified_xpm[];
extern const char *tab_magenta_xpm[];
extern const char *tab_html_xpm[];
extern const char *tab_green_xpm[];
extern const char *tab_caution_xpm[];
extern const char *tab_blue_xpm[];
extern const char *tab_black_xpm[];
extern const char *tab_ltx_xpm[];
extern const char *tab_object_xpm[];

// global functions
extern ev_SiteNumber getSiteNumber();
extern ev_ExprDisplayMode getDisplayMode();

// find a tool for a basesymbol in IdeFrame.cxx 
extern void ExamineObject ( const BaseSymbol *bs, const ewContext *context );
extern void ExamineExpr( Expr * ee );
extern EV_Comm * GetParentComm();
extern void ExamineGlobalPaths();

// MEM 2009-04-17 125276 removed ide_project b/c removed IdeProject


class IdeMenuManager : public ex_menubar_manager
{
  exIdHandles   m_applicationMenuIds; ///< Menu id's that the app always has on.
  void initApplicationMenus();
   
public:
  IdeMenuManager();
  virtual ~IdeMenuManager(){}

  virtual exIdHandles GetApplicationMenuIds(); ///< reaches into the acutal application to get the always on menus

};

/// 146644 MEM 02-19-2013 
/// This derived class encapsulates the items necessary to display a message after a slight delay.
/// This useful in cases where displaying a dialog is no allowed. The first case where this is 
/// being used is in the debugger process's OnTerminate handler. In the event that the debugger's 
/// license is not correct.
class IdeDelayedMessage : public wxTimer
{
  IdeFrame *m_frame;
  wxString m_delayedMessage;     ///< message to display.
  wxString m_delayedTitle;       ///< title of the dialog.

  void (*post_display_function)(IdeFrame *);    ///< post processing function to run after the message has been dismissed

  virtual void doMessage(); ///< Function that actually displays the message

public:
  IdeDelayedMessage(IdeFrame * frame, int timer_id); ///< Constuctor takes pointer to frame, and the id for the timer
  virtual ~IdeDelayedMessage() {}  ///< Destructor does nothing for now

  virtual void StartMessage(const wxString& message,const wxString& title,  
                            void (*post_func)(IdeFrame*) = NULL, int delay_ms = 10000); ///< Set the specifics and start the timer going
  virtual void OnDelayedMessageTimer(wxTimerEvent& ); ///< Do whatever the timer should do when he timer kicks off
};

/// <summary>
/// This class is used to keep track of the list of tabs (pages) that are opened 
/// in the TestEditor widget. 
/// When opening a new tab, if (ShowTabOnOpen) is true, then the focus moves to the new tab.
/// If ShowTabOnOpen is false, then the new tab is opened and is set to the bottom of the list
/// 
/// Everytime the user selects a new tab to view (aka bring-to-front of an existing tab) - either by launching the tab
/// or by bringing an xisting tab to front, the list of pages is reordered
/// 
/// NOTE: 6/13/11 In the future, we need to provide a mechanism where, the tabs can be moved across multiple notebooks
///  this implementation does not provide that facility (yet)
/// </summary>
class PageOrdering
{
	std::list<int> listOfPages;
	int activeTab;
	wxString PrintList()
	{
		wxString str ;
		std::list<int>::iterator it;
		for (it = listOfPages.begin(); it != listOfPages.end(); it++) {
		
			str.Append(wxString::Format("%d, ",(int)(*it)));
		}
		return str;
	}
	void UpdatePageNumbers(int page)
	{
		wxString str ;
		std::list<int>::iterator it;
		for (it = listOfPages.begin(); it != listOfPages.end(); it++) {
			if ((int)(*it)>page) {
				(*it)-=1;
			}
		}
		
	}
public:
	void  AddToTop (int page)
	{
		// check if list of pages is empty
		// if so, add the new page to list (add to top)
		// if not, move the existing page to top of stack
		if (listOfPages.size () > 0)
		{
			// remove the page if it is already in the list
			 listOfPages.remove(page);

		}
		listOfPages.push_front(page);
		//wxLogMessage ("Add PageList : " + PrintList());

	}
	void BringToTop (int page)
	{
		AddToTop(page);
	}
	int GetLastOpenedPage ()
	{

		std::list<int>::iterator it = listOfPages.begin();

		if(listOfPages.size() > 1)
		{
			if (it != listOfPages.end()) {
				(it++);
			
			}
		}
		return (int)(*it);
		
	}
	int Remove(int page)
	{	
		//if stack is empty return -1
		// else if stack contains the page (and is @top), pop it and return the top page on the stack
		// else if stack contains page and is not @top, Remove page from stack and return top page of the stack
		// else (stack contains no such page) (error?) return top page of stack

		listOfPages.remove(page);
		UpdatePageNumbers(page);
		//wxLogMessage ("Remove:PageList : " + PrintList());
   
    if (listOfPages.empty())
      return -1;

		return (int)listOfPages.front();
	}
};

struct RemoteDebugAttemptInfo
{
  const static int rapidAttemptPeriod = 5; // 5 second window
  const static int rapidAttemptMax = 5; // 5 attempts 
  const static int rapidAttackDelay = 5;
  std::queue<time_t>   rapidAttemptTimes;
  unsigned             totalAttempts;
  bool                 isRapidAttack;
  RemoteDebugAttemptInfo(): totalAttempts(0), isRapidAttack(false) {}
};

class IdeFrame : public UnisonFrame 
{
   DECLARE_EVENT_TABLE()
 private :
 // wxAuiManager   m_mgr;         ///< the (wxaui) mainwindow moved to UnisonFrame
  IdeSettings    m_settings;    ///< globals, with persistance foro the application
  bool           deviceSetupAutoFinder;
public:
  wxTextCtrl     *m_logCtrl;    ///< logging view control
  wxLogTextCtrl  *m_logger;     ///< logging view  
  stgcore::LSP::GpDbManagerImpl *m_gpDBManager;
private:
  wxTextCtrl     *watermarkText;
  wxLog          *m_logOld;     ///< old log destination
  wxList         m_processes;   ///< List of processes that the app knows about
  wxTimer        m_wakeUpTimer; ///< timer to process potential idle events
  wxSocketServer *m_server;
  RFFocusFrequencyDlg *m_fffRecordDlg; // FocusFrequency Record dialog
  RFDspFrequencyDlg   *m_dspRecordDlg; // DSP Frequency Record dialog
  ewDocHistory  *m_project_history; ///< history of project files loaded
  Window        m_xid;  // window to focus client messages to  
  bool          m_init_launch; // similar to the m_xid, however, this does the Unison/Envision initialization
  TTFindReplaceDialog *m_dlgFindReplace;

  wxFindReplaceData *m_findReplaceData;   ///< find/replace data container, ro once created.

  wxTreeListCtrl *m_proj_tags;  ///< tags for project files wxTreeCtrl
  wxTreeListCtrl *m_file_tags;  ///< tags for current file
  wxTimer        m_pulseTimer; ///< Timer to for statusbar gauge
  bool           m_showToolTips; ///<follows the settings and the View->Tooltips menu
  bool           m_showTagName; ///<follow the settings and the View->TagName menu
  ewDocument* _sticky_doc; ///< cached target for tab context commands
  ewView * _sticky_view;
  signed int m_poll_interval; ///< 125695 polling interval 
  int  m_frame_debug; ///< 125695 internal debug text enable
  int m_client_message_debug;  ///<131473 
  wxArrayString m_cscope_cache; ///< 125883 add cache for include files needed for cscope operations
  BaseSymbol* _current_object; // during a multiple object open with test objects opened for the first time,
                               // the test object cell matrix code spews EV_QUEUED events that ALL the documents react to
                               // if in the client message, this is set then we only activate if the document matches this.
  wxTimer m_statusTimer; ///< 126913 Timer to clear statusbar messages
  wxTimer m_internal_test_timer; ///< timer to do some internal testing
  wxTimer m_debuggerKillTimer; ///< timer to do some internal testing

  // 146644 MEM 02-05-2013 display a message via a timer
  IdeDelayedMessage m_delayedMessageTimer; ///< timer to do display a message. 
  wxDateTime m_debugger_start_time;  // 146644 MEM 02-05-2013 Time that debugger started.Initialized with the start of the frame

  int m_debuggerKillCounter;
  int16 m_senderid; //2-8-10 VG
  bool m_in_reset; // 128222 add reset handling VG
  int16 m_reset_message; 
           
  bool m_bDeleteSubFlowBegin;
  bool m_bExtModifDecetLocked;
  bool m_bDebuggerOn;

  UTL_ImmediateMode *m_immediateTemporary;
  bool m_immediateExists; // indicates that IM object is already created and there is no need to handle it in OnIdle


  bool m_tool_reset; /// 127478 from ResetSystem to end reset client message
  //tag-mks-begin
  PageOrdering pageList;
  //tag-mks-end

  // building is now done in a timer
  wxTimer    m_build_timer;  ///< timer to do initiate a build
  bool       m_cancel_build; ///< set by the message box to allow users to cancel
  wxDialog*  m_build_dlog;   ///< message box to allow users to cancel build request if not already started 
  RemoteDebugDialog* remoteDebugDialog;
  RemoteDebugAttemptInfo   remoteDebugAttemptInfo;

  virtual void setToolbar ( int bar_id, int state, int row, int pos );

  int InitMenusToolbars();

  void tags_for_project(); // generate a tag file for the project files, fill the browser
  void tags_for_file(); // generate a tag file for the current file editor, fill the browser
  void aui_traverse_nbtabs(int); // increments thru notebooks and editors

protected:
  void initLastDirectory(); ///< initialize the last directory to the UNA path
  bool closeNotebookPage(ewDocument * doc);
  signed int getPollInterval() const;  ///< 125695 process polling interval
  int getFrameDebug() const;  ///< 125695 internal debug text enable

  void renameObject(BaseSymbol * bs);  ///< does the actual rename, build library if necessary, and updates browsers
  void renameActiveObject(ewDocument * doc); // 125523 rename the object in the active editor
  void cloneActiveObject(ewDocument * doc); // 125523  clone the object in the active editor
  void deleteActiveObject(ewDocument * doc); // 125523 delete the object in the active editor
  void setWatermarkFile(const std::string& filename);
  void setWatermarkText(const std::string& watermark);
  void showWatermark();
  void remoteDebugRefresh();

 public:
  IdeFrame();   //< constructor
  virtual ~IdeFrame ();  //< destructor
  int GetClientMessageDebug() const;  ///< 131473 internal client message debug text enable
  wxAuiManager *GetAui() { return GetAuiManager(); }
  wxAuiNotebook *GetEditorFarm() { return GetWorkspaceNotebook(EDITOR_WORKSPACE);}
  wxAuiNotebook *GetConsoleFarm() { return GetWorkspaceNotebook(CONSOLE_WORKSPACE);}
  wxAuiNotebook *GetBrowserFarm() { return GetWorkspaceNotebook(BROWSER_WORKSPACE);}
  wxAuiNotebook *GetImmediateFarm() { return GetWorkspaceNotebook(IMMEDIATE_WORKSPACE);}
  ewDocManager *GetDocManager() { return m_docManager; }
  IdeSettings *GetSettings() { return &m_settings; }  
  IdeConfigAccess *GetConfigAccess() {return GetSettings()->GetConfigAccess();}
  virtual wxStatusBar* OnCreateStatusBar(int number, long style, wxWindowID id, const wxString& name);
  virtual void ConfigToolbars();
  virtual void AddLibraryStatus(BaseSymbol*bs);

  // Immediate Mode stuff
  size_t NumImmediateTabs();
  void HideImmediateNotebook();
  void ShowImmediateNotebook();
  void CreateImmediateNotebook( const BaseSymbol* bs = NULL, const ewContext * context = NULL );
  void HideImmediateNotebookPane(bool force = false);
  void ImmediateObjectDeleted(const BaseSymbol *imm);

  void ToggleDebugLog();
  bool GetDebugLogEnable();
  void UpdateDebugLogIcon();

  /// synchronize the clientmessage between the tool and the system
  virtual void SetSyncState(int state);
  virtual int GetSyncState() { return m_sync_state;}

  virtual void SetDebugConnectionTime(); // 146644 MEM 02-19-2013 Set the stored time that the debugger started
  virtual bool AssumeConnectionError(int less_than_ms); // 146644 MEM 02-19-2013 Returns true if the debugger was started less than
                                                        // the passed in number of milliseconds. returns false otherwise.

  BaseSymbol* ConvertClientMessageObjPtr(int16 message1, BaseSymbol * client_obj_ptr);
  wxString print_client_message(time_t timestamp, BaseSymbol * client_obj_ptr, int16 message1, int16 message2,
							            int16 message3, int16 message4, int16 message5);

  virtual void RaiseWindow(); // wrapped XRaise and wx raise
  virtual bool GetShowToolTips() {return m_showToolTips;}
  virtual void SetShowToolTips( bool show ) {m_showToolTips = show;} ///< doesn't do anything except cache the settings

  // ----------------------------------------------------------------//
  // ------------------  Program Control access ---------------------//
  // ----------------------------------------------------------------//
  ProgramControl* GetProgramControlPtr(); //gets the program control pointer from the test programs w/o semaphore
  void ResetSystem();                     // disables source bps and runs debugger OR calls FinishResetSystem

  void StartTestProgram();

  // ----------------------------------------------------------------//
  // ----------------------------------------------------------------//

  // ----------------------------------------------------------------//
  // ------------------ Developer tools functions -------------------//
  // ----------------------------------------------------------------//
  // 134144 03-15-2011 MEM
  bool NeedsDebugLogging(); ///< checks the debug flags and returns true if ANY of them are true
  void MakeConsoleVisible(); ///< added just because we are minimizing the console by default
  // ----------------------------------------------------------------//
  // ----------------------------------------------------------------//
  virtual bool GetShowTagName() { return m_showTagName; }
  virtual void SetShowTagName( bool show );


  bool           m_browser_state;

  RFFocusFrequencyDlg *GetFocusFreqDialog() { return m_fffRecordDlg; }
  RFDspFrequencyDlg   *GetDspFreqDialog()   { return m_dspRecordDlg; }

  // handle client message stuff here
  virtual bool OnClientMessage(void * client_obj_ptr, int16 message1, int16 message2,
			       int16 message3, int16 message4, int16 message5 );
 
  /// this is stricly for when opening multiple objects from the browser to prevent us
  /// from thrashing on the possible EV_QUEUED_EVENT flood
  virtual BaseSymbol* GetCurrentObject() {return _current_object;}
  virtual void SetCurrentObject(BaseSymbol *bs = NULL) {_current_object = bs;}
  virtual bool IsMultipleOpenEvent() {return _current_object != NULL;}

  /**
   * Helper to null out the view's window and to null out the
   * window's view. Otherwise, things go haywire during the close.
   * Specifially, when there is a cell editor and then we cloase.
   * @param window
   * @param view
   */
  void startClosing(wxWindow* window, ewView*view);

  /**
   * Helper to return the default view to the window. This is used
   * to cancel a closing that startClosing was first called on
   * @param window
   * @param view
   */
  void cancelClosing(wxWindow* window, ewView*view);
  /**
   * Helper to save file or object documents from both the doc
   * manager AND the notebook.
   * 
   * @param doc  If doc is NULL, it saves ALL files.
   */
  void CloseDocuments(ewDocument *doc);

  void DestroyContents();

  void StartDeleteSubFlow() { m_bDeleteSubFlowBegin = true; }
  void EndDeleteSubFlow()   { m_bDeleteSubFlowBegin = false; }
  bool IsDeleteSubFlowDone(){ return !m_bDeleteSubFlowBegin; }

  /**
   * Helper to save file documents from both the doc manager AND the notebook. 
   * 
   * @param doc  If doc is NULL, it saves ALL files.
   */
  void SaveDocuments(ewDocument *doc);
  ewView * GetViewFromPage(wxWindow* window);

  void SetSticky(ewDocument * doc, ewView *view){ _sticky_doc = doc; _sticky_view = view;} ///< for context menu commands
  ewDocument*  GetStickyDocument(){return _sticky_doc;} 
  ewView * GetStickyView() {return _sticky_view;}
  void ApplyGeometry(); ///< reads the saved geometry settings from the config and applies it to the window
  void SaveGeometry();
  /// if parent == NULL, then we use this
  void SetToolTipEnable(wxWindow* parent, bool tooltipEnable, signed int tooltipDelay); ///< recurively enable/disable the childeren of parent then parent

  // nb can be NULL, but if so it will not be automatically set as the active pane
  void MaximizePane(wxAuiNotebook* nb, wxAuiPaneInfo& pane);
  // nb can be NULL, but if so it will not be automatically set as the active pane
  void RestorePane(wxAuiNotebook* nb, wxAuiPaneInfo& pane);

  // searches through the various notebooks for this window
  void ActivatePage(wxWindow * win);
  void RaisePage(ewView* viewv);

 // AUI event handlers
  void OnAllowNotebookDnD(wxAuiNotebookEvent& evt); 
  void OnNotebookPageClose(wxAuiNotebookEvent& evt);  
  void OnNotebookPageClosed(wxAuiNotebookEvent& evt);  
  void OnNotebookPageChanged(wxAuiNotebookEvent& evt);  
  void OnNotebookPageChanging(wxAuiNotebookEvent& evt);  
  void OnNotebookButton(wxAuiNotebookEvent& evt);  
  void OnNotebookDrag(wxAuiNotebookEvent& evt);  
  void OnPaneClose(wxAuiManagerEvent& evt);  
  void OnPaneButton(wxAuiManagerEvent& evt);  
  void OnPaneMax(wxAuiManagerEvent& evt);  
  void OnPaneRestore(wxAuiManagerEvent& evt);  
  void OnPaneFindManager(wxAuiManagerEvent& evt);  
  void OnActivePaneChanged(wxAuiManagerEvent& event );
  void OnRightMouse(wxAuiNotebookEvent& event);
  void OnDClick(wxAuiNotebookEvent& event);

  void OnClose(wxCloseEvent& event);
  void OnAppCommand(wxCommandEvent& evt); ///< handle events app local.
  void OnSaveLayout(wxCommandEvent& evt); ///< handle events app local.
  void ApplyLayout(); ///< apply the settings that were saved by OnSaveLayout
  void GetToolbarNames(wxArrayString&);//130678 2013-12-06 MEM
  void ForceToolbarCreation(int tb_index);//130678 2013-12-06 MEM

  void OnLimitTableMenuCommand(wxCommandEvent& event) ;///< handle events app local for LimitTable.
  void OnConcurrentTestMenuCommand(wxCommandEvent& event) ;
  void OnDeviceSetupMenuCommand(wxCommandEvent& event) ;

  void MenuOp(wxCommandEvent& evt); ///< parcel out events to app, docmgr
  void FindOp(wxFindDialogEvent& event); ///< handle find events 
  void FindOpClose(wxFindDialogEvent& event); ///< handle close find/replace events 
  void ToolbarToggle(wxCommandEvent& evt); ///< toolbar event handler
  void ToolbarChoice(wxCommandEvent& evt); ///< toolbar event handler
  void ToolbarText(wxCommandEvent& evt); ///< toolbar event handler
  void ChangeSiteID( ev_SiteNumber SiteID );

  bool ProcessClientRecord(ClientMessageRecord* crec); ///< 131473 see if we should process record

  bool HandleProcessInput(); ///< Handle any pending input, in idle time
  bool RegisterProcess(IdeProcess* process); ///< Register a process with the  
                          ///< application, and start idle timer if necessary
  bool UnregisterProcess(IdeProcess* process); ///< UnregisterProcess
  bool HasProcesses() { return m_processes .GetCount() > 0; } ///< Are there processes?
  bool IsRegistered(IdeProcess* process); ///< Is this process registered?
  void OnProcessEnd(wxProcessEvent& ); ///< handle process completion 123340 1-14-09 VG

  void OnTimer(wxTimerEvent& );  ///< Handle idle events on a timer basis
  void OnPulseTimer(wxTimerEvent& ); ///< timer events for statusbar pulse 
  void startPulseTimer();
  void stopPulseTimer();
 
  void OnServerStart();
  void OnPlotMessage (wxCommandEvent &event );

  void UpdateRemoteDebugAttemptInfo();
  void ResetRemoteDebugAttemptInfo();  // called when a passing attempt made
  RemoteDebugAttemptInfo GetRemoteDebugAttemptInfo() { return remoteDebugAttemptInfo; }

  /// Forward command events to the ewDocView 
  bool ProcessEvent(wxEvent& event);

  /// find who has focus and tell the ewDocView sysem
  void OnFocusWindow( wxFocusEvent & event);

  /// popup menus for those that do not define their own 
  void OnContextMenu(wxContextMenuEvent& event);

  /// seed find (0), replace(1) dialogs strings 
  //void SeedFindReplace ( int which, const wxString &find,  const wxString &replace );
  void StopSourceDebugging(); // method that will stop the debugger, detach and close the debugdoc


  // 140515 MEM 2012-2-17 tell the derived application class which object was 
  // last created by the tool. so that it can finish desired processing once 
  // the semaphore is available after the object's creation.
  virtual void SetCreatedBaseSymbol(BaseSymbol* bs);

  // Added for replacements for AtSourceBreakpoint. These functions 
  // deal with more than just source breakpoints
  virtual bool CanAccessSharedMemory();
  virtual bool CanExecGhost();
  virtual bool AtSureTestBreakpoint();

  // convenience function to see if there is an active compile in progress.
  virtual bool CompileInProcess();
  virtual void CompileDone(bool setIt);

  virtual bool DebuggerOn();

  // Debuger On/Off interface
  void DisengageDebugger();

  // 146644 MEM 02-19-2013 Debugger has unexpectedly quit and document is already disengaged. 
  // Reset the frame's settings
  void ClearDebugger();

  virtual exIdHandles GetFrameEnableMenuHandles();
  virtual exIdHandles GetFrameDisableMenuHandles();
  virtual exIdHandles GetFrameDisableTBHandles();

  // 146644 MEM 02-19-2013 start the delayed message
  void SendDelayedMessage(wxString& message, wxString& title, void (*post_func)(IdeFrame*) = NULL, int delay = 10);

  // 126913 make a function that can automatically clear itself.
  void UnisonStatusText ( const wxString &, UStatusTime duration = USTATUS_SHORT ); // 126913 
  void OnStatusTimer(wxTimerEvent& ); // 126913 timer event to clear the statusbar 
  void DynamicStatusText(const wxString& message, int duration);

  void OnInternalTestTimer(wxTimerEvent& );
  void OnDebuggerKillTimer(wxTimerEvent& );
  void OnDelayedMessageTimer(wxTimerEvent& ); // 146644 MEM 02-05-2013 event handler for the delayed message
  bool InReset() const; //128222 add reset handling
  void ResetStateMachine (int16 message );  //128222 add reset handling

  bool IsToolIssuedReset() {return m_tool_reset;} ///< 127478 ResetSystem to End Reset client message
  void UpdatePinMap(); // Rebuild the pin map from the currently selected loadboard

  // override for Checking clipboard and updting the Copy/paste menus
  virtual void CheckClipboardAndUpdateMenu();
  virtual void update_menu_entry (int menuId,bool bEnableOn);
  virtual void update_menu_entries (exIdHandles& menuHandles,bool &bEnableOn);
  
  // Used to tell GP and Immediate Mode to update external data
  void SwitchStcTab(wxStyledTextCtrl *newParent, const std::string& currentFileName, bool updateIM = true);
  // Update Immediate Mode external data
  void IMUpdateExternalData(const wxString& filename);

  //find/repl. dialog 
  TTFindReplaceDialog * GetFindReplaceDlg() { return m_dlgFindReplace;}

  bool GetExtModifDecetLock(){return m_bExtModifDecetLocked;};
  void SetExtModifDecetLock(bool bLock){m_bExtModifDecetLocked = bLock;};

  void SetDeviceSetupAutoFinder(bool isChecked)
  {
      deviceSetupAutoFinder = isChecked;
  }

  bool GetDeviceSetupAutoFinder()
  {
      return deviceSetupAutoFinder;
  }

  void IndexingEventCallback(bool done, std::string msg);
  void OnIndexingEvent(wxCommandEvent&);

  friend class BrowserTreeListCtrl;
};

// class to drag file names into the IdeFrame and load them
class IdeDropFiles : public wxFileDropTarget
{    
 private:
  IdeFrame *m_frame;
 public:
  IdeDropFiles( IdeFrame *target) { m_frame=target; }
  virtual bool OnDropFiles(wxCoord x, wxCoord y, const wxArrayString& filenames);
};
