/*
** Copyright (C) LTX-CREDENCE 2009
**               ALL RIGHTS RESERVED
** Author: Mylene Marquez
** Module: UnisonFramework.h
** Created: March 10, 2009
*/

/** @file UnisonFramework.h
*   This is a light weight wrapping of the
*   wxFrame classes mainly for
*   common access to application level state
*/

#ifndef UNISON_FRAMEWORK_H
#define UNISON_FRAMEWORK_H

#ifndef _WX_WX_H_
#include <wx/wx.h>
#endif
#ifndef _WX_APP_H_BASE_
#include <wx/app.h>
#endif

#ifndef _WX_AUI_H_
#include <wx/aui/aui.h>
#endif
#ifndef EWDOCVIEW
#include <EWDocView.h>
#endif 

class UnisonFrame;
class ewView;
enum WORKSPACE_NOTE_BOOK
{
  NO_WORKSPACE = 0,
  EDITOR_WORKSPACE,
  BROWSER_WORKSPACE,
  CONSOLE_WORKSPACE,
  IMMEDIATE_WORKSPACE
};

extern UnisonFrame * UnisonGetFrame();
extern wxWindow * GetActivePage(wxAuiNotebook* nb);
extern void UnisonAuiChildFocusEvent(wxWindow * win);
extern ewView * UnisonGetWorkspaceView(WORKSPACE_NOTE_BOOK which);

/// safely at a breakpoint (source or unison) or system state is EV_TP_READY
extern bool UnisonCanAccessSharedMemory();

/// NOT at a breakpoing of any kind and system state is EV_TP_READY
extern bool UnisonCanExecGhost();

extern bool AtSureTestBreakpoint();

//convience function to send messages to the Status bar -- DON'T DO THAT LIGHTLY!!!!
extern void UnisonSetStatusText(const wxString &text, int number = 0);

// convenince functions for getting and setting the overlay in progress flag
#ifdef UNUSED_IDE_LIB_CODE
extern bool UnisonIsOverlay();
#endif // UNUSED_IDE_LIB_CODE
extern void UnisonSetOverlay(bool setit);

// caller must get the semaphore before calling
extern void UnisonAddLibraryStatus(BaseSymbol*bs);

// convenience function to determine if there is a running compile
extern bool UnisonCompileInProcess();
extern void UnisonCompileDone(bool isDone);
extern bool UnisonDebuggerOn();

// 140515 MEM 2012-02-17 tell the derived application what object was just created.
extern void UnisonSetCreatedBaseSymbol(BaseSymbol* bs);

#ifdef UNUSED_IDE_LIB_CODE
extern void UnisonSetSyncState(int state);
#endif // UNUSED_IDE_LIB_CODE
#ifdef UNUSED_IDE_LIB_CODE
extern int UnisonGetSyncState();
#endif // UNUSED_IDE_LIB_CODE
#ifdef UNUSED_IDE_LIB_CODE
extern bool UnisonCanExecClientMessage();
#endif // UNUSED_IDE_LIB_CODE
       
/// the application frame is based off of this. In this way, we have access to the frame's AUI manager.
class UnisonFrame : public wxFrame
{
  DECLARE_CLASS(UnisonFrame)
  DECLARE_EVENT_TABLE()

protected :
  wxAuiManager   m_mgr;         ///< the (wxaui) mainwindow 
  wxAuiNotebook *_editorWorkspacePtr;///< cache of the editor workspace notebook
  wxAuiNotebook *_browserWorkspacePtr;///< cache of the browser workspace notebook
  wxAuiNotebook *_consoleWorkspacePtr;///< cache of the console workspace notebook
  wxAuiNotebook *_immediateWorkspacePtr;///< cache of the immediate workspace notebook
  wxString       m_lastDirectory; ///< cache of where the main file/directory selection was last used
  ewDocManager   *m_docManager; ///< ew doc view architecture

  bool m_overlay_in_progress; 
  int m_sync_state; /// <used to synchronize the handling of message between the tool and the system

  virtual void initLastDirectory(); ///< the default is to set it empty. 

  // 2012-04-17 MEM 142201
  bool            m_closing;   ///< if this is true, then the frame is closing down don't access shared memory


public:
  UnisonFrame( wxWindowID id,
               const wxString& title,
               const wxPoint& pos = wxDefaultPosition,
               const wxSize& size = wxDefaultSize,
               signed int style = wxDEFAULT_FRAME_STYLE);

  virtual ~UnisonFrame(){}
  virtual wxAuiManager *GetAuiManager() { return &m_mgr; }
  virtual wxWindow * GetActivePane();
  virtual ewDocManager * GetDocManager(); ///< get the document manager so that we can query it

  // If the frame is closing then we're not allowed to touch shared memory. 
  // We CANNOT dip into shared memory at that point or the tool will
  // crash. 2012-04-17 MEM 142201
  virtual bool IsClosing() {return m_closing;}

  virtual void SetWorkspaceNotebook(WORKSPACE_NOTE_BOOK which, wxAuiNotebook * nb);
  virtual wxAuiNotebook *GetWorkspaceNotebook(WORKSPACE_NOTE_BOOK which);

  virtual bool OnClientMessage(void * client_obj_ptr, int16 message1, int16 message2,
							       int16 message3, int16 message4, int16 message5){return false;}
 
  virtual void SetSyncState(int state);
  virtual int GetSyncState() { return m_sync_state;}
  virtual bool CanExecClientMessage();
 
  virtual wxString GetLastDirectory();
  virtual void SetLastDirectory(const wxString& dir) { m_lastDirectory = dir; }         

  /// allow the derived class to gain access to the ewView based on its knowledge of the different window types it supports
  virtual ewView * GetViewFromPage(wxWindow*window) {return NULL;}

  virtual bool IsOverlay() {return m_overlay_in_progress;}
  virtual void SetOverlay(bool setit) {m_overlay_in_progress = setit;}

  virtual bool CompileInProcess() {return false;}
  virtual void CompileDone(bool setit) {}
  virtual void SetActivePage(WORKSPACE_NOTE_BOOK workspace, wxWindow* win, bool force = false);

  // caller must get the semaphore before calling
  virtual void AddLibraryStatus(BaseSymbol*bs);

  // Added for replacements for AtSourceBreakpoint. These functions 
  // deal with more than just source breakpoints
  virtual bool CanAccessSharedMemory() {return false;}
  virtual bool AtSureTestBreakpoint() {return false;}
  virtual bool CanExecGhost() {return false;}
  virtual bool DebuggerOn() { return false; }

  virtual exIdHandles GetFrameEnableMenuHandles();
  virtual exIdHandles GetFrameEnableTBHandles();
  virtual exIdHandles GetFrameDisableMenuHandles();
  virtual exIdHandles GetFrameDisableTBHandles();

  virtual void DynamicStatusText(const wxString& WXUNUSED(message), int WXUNUSED(duration)){ /* default does nothing */}
  // update menu entries - Enables or disables a menu entry based
  // on actions that may happen inside the spreadsheet object. 
  // This method wil have to be overridden to handle behavior in the 
  // derived classes. 
  virtual void update_menu_entry (int menuId,bool bEnableOn);
  virtual void update_menu_entries (exIdHandles& menuHandles,bool &bEnableOn);
  virtual void CheckClipboardAndUpdateMenu();

  // 140515 MEM 2012-02-17 tell the derived application class what object 
  // was last created by the tool. so that it can finish desired processing 
  // once the semaphore is available after the object's creation. Default 
  // function does nothing.
  virtual void SetCreatedBaseSymbol(BaseSymbol* ) {}

};



class UnisonPanel : public wxPanel
{
  DECLARE_CLASS(UnisonPanel)
  DECLARE_EVENT_TABLE()

protected:
    ewView * m_view; // this is the default view. 
public:

  // by default, the panel takes a single view
  UnisonPanel( ewView *vv, wxWindow *parent, wxWindowID id,
               const wxPoint& pos = wxDefaultPosition,
               const wxSize& size = wxDefaultSize,
               signed int style = wxTAB_TRAVERSAL | wxNO_BORDER,
               const wxString& name = wxT("UnisonPanel"));

  virtual ~UnisonPanel(){}
  virtual ewView *GetFocusedView();

  // special cased so we don't use a deleted view (this only handles the default view
  ewView * StartClosing() {ewView * tmp = m_view; m_view = NULL; return tmp;}  // SPR 132944 01/10/2011
  void CancelClosing(ewView* view) { m_view = view;}  // SPR 132944 01/10/2011
};


#endif
