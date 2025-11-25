/*
** Copyright (C) LTX-CREDENCE 2009
**               ALL RIGHTS RESERVED
** Author: Mylene Marquez
** Module: UnisonFramework.cpp
** Created: March 10, 2009
*/

/** @file
*   UnisonFramework.cpp   This is a light weight
*   wrapping of the wxFrame class mainly for common access to the application
*   level state data
*/
#include "EWDocView.h"
#ifndef UNISON_FRAMEWORK_H
#include <UnisonFramework.h>
#endif

#ifndef EWDOCVIEW
#endif 

#include <TestProg.hxx>


/// this is the main window of the app. It will be equivalent to the wxApp::GetTopWindow. However,
/// there are times that this can be needed before the top window is set.
UnisonFrame* _topWindow = NULL;

/// UnisonGetFrame returns the stored top window. This allows us to access the derived class's (IdeFrame) virtual
/// functions via the common library
UnisonFrame * UnisonGetFrame()
{
  // used to be the app's top window, but sometimes I need the top window BEFORE the app's 
  // top window has been set ... such as in the IdeFrame::IdeFrame
  return _topWindow;
}

/// UnisonSetFrame returns the stored top window
static void UnisonSetFrame( UnisonFrame * frame)
{
  _topWindow = frame;
}

void UnisonAuiChildFocusEvent(wxWindow * win)
{
  if(win == NULL)
  {
    wxLogMessage(wxT("UnisonAuiChildFocusEvent window is NULL"));
    return;
  }
  wxAuiManager * manager = NULL;
  UnisonFrame *frame = UnisonGetFrame();
  if(frame && frame->GetAuiManager())
  {
    wxChildFocusEvent event(win);
    frame->GetAuiManager()->ProcessEvent(event);
  }
}

// 140515 MEM 2012-02-17 tell the derived application what object was just created.
void UnisonSetCreatedBaseSymbol(BaseSymbol* bs)
{
   UnisonFrame *frame = UnisonGetFrame();
   if(frame)
   {
     frame->SetCreatedBaseSymbol(bs);
   }
}

IMPLEMENT_CLASS(UnisonFrame, wxFrame)
BEGIN_EVENT_TABLE (UnisonFrame, wxFrame)
END_EVENT_TABLE ()


UnisonFrame::UnisonFrame(wxWindowID id,const wxString& title,
               const wxPoint& pos,const wxSize& size,signed int style)
: wxFrame( (wxFrame *)NULL, id, title, pos, size, style, title ),
  m_mgr(NULL, wxAUI_MGR_DEFAULT | wxAUI_MGR_ALLOW_ACTIVE_PANE ), 
  _editorWorkspacePtr(NULL),
  _browserWorkspacePtr(NULL),
  _consoleWorkspacePtr(NULL), 
  _immediateWorkspacePtr(NULL), 
  m_lastDirectory(),
  m_docManager(NULL), ///< ew doc view architecture
  m_overlay_in_progress(false),
  m_sync_state(EV_TP_READY),
  m_closing(false) // 2012-04-17 MEM 142201
{
  UnisonSetFrame( this );
}

ewDocManager * UnisonFrame::GetDocManager()
{
  return m_docManager;
}

void UnisonFrame::initLastDirectory()
{
  m_lastDirectory.Empty();
}


void UnisonFrame::SetSyncState(int state)
{
  m_sync_state = state;
}
bool UnisonFrame::CanExecClientMessage()
{
  return GetSyncState() == EV_TP_READY;
}

void UnisonFrame::SetActivePage(WORKSPACE_NOTE_BOOK workspace, wxWindow* win, bool force)
{
  wxAuiNotebook *nb = GetWorkspaceNotebook(workspace);
  if(nb && win)
  {
    int pageIdx = nb->GetPageIndex(win);
    //make sure the page is popped up 
    if (pageIdx >= 0) nb->SetSelection(pageIdx, force);
  }
}
void UnisonFrame::AddLibraryStatus(BaseSymbol*bs)
{
  // default does nothing
}
wxString UnisonFrame::GetLastDirectory()
{
  if(m_lastDirectory.IsEmpty())
  {
    initLastDirectory();
  }
  return m_lastDirectory;
}

void UnisonFrame::SetWorkspaceNotebook(WORKSPACE_NOTE_BOOK which, wxAuiNotebook * nb)
{
  switch(which)
  {
    case EDITOR_WORKSPACE:
      _editorWorkspacePtr = nb;
      break;
    case BROWSER_WORKSPACE:
      _browserWorkspacePtr = nb;
      break;
    case CONSOLE_WORKSPACE:
      _consoleWorkspacePtr = nb;
      break;
    case IMMEDIATE_WORKSPACE:
      _immediateWorkspacePtr = nb;
      break;
  }
}
wxAuiNotebook *UnisonFrame::GetWorkspaceNotebook(WORKSPACE_NOTE_BOOK which)
{
  switch(which)
  {
    case EDITOR_WORKSPACE:
      return(_editorWorkspacePtr);
    case BROWSER_WORKSPACE:
      return(_browserWorkspacePtr);
    case CONSOLE_WORKSPACE:
      return(_consoleWorkspacePtr);
    case IMMEDIATE_WORKSPACE:
      return(_immediateWorkspacePtr);
  }
  return(NULL);
}


/// iterate through the panes and return the window associated with the active pane
wxWindow * UnisonFrame::GetActivePane()
{
  if(m_mgr.GetManagedWindow() != NULL)
  {
    wxAuiPaneInfoArray paneInfoArray = m_mgr.GetAllPanes();
    for(int ii = 0; ii < paneInfoArray.GetCount(); ii++)
    {
      wxAuiPaneInfo pane = paneInfoArray.Item(ii);
      if(pane.HasFlag(wxAuiPaneInfo::optionActive))
      {
        return pane.window;
      }
    }
  }
  return NULL;
}

void UnisonFrame::CheckClipboardAndUpdateMenu()
{
	
}
void UnisonFrame::update_menu_entries (exIdHandles &menuHandles,bool &bEnableOn)
{
	
}

void UnisonFrame::update_menu_entry (int menuId,bool bEnableOn)
{
	
}

exIdHandles UnisonFrame::GetFrameEnableMenuHandles()
{
  exIdHandles frameIds;
  if (UnisonCanExecGhost())
  {
    frameIds.Add(TEST_START_ID);
    frameIds.Add(NEW_OBJECT_MENU_ID);
  }
  {
    SharedMemory::lock tryShmLock {SharedMemory::try_to_lock};
    if (UnisonCanAccessSharedMemory() && tryShmLock)
    {
        frameIds.Add(DEBUG_SURETEST_LOG_ID);
        if (AtSureTestBreakpoint())
        {
            frameIds.Add(DEBUG_RUN_ID);
            frameIds.Add(DEBUG_STEPOVER_ID);
            frameIds.Add(DEBUG_ACTIVELINE_ID);
        }
    }
  }
  return frameIds;
}

exIdHandles UnisonFrame::GetFrameEnableTBHandles()
{
  exIdHandles toolbarIds;
  if (UnisonCanExecGhost())
  {
    toolbarIds.Add(TEST_START_ID);
    toolbarIds.Add(NEW_OBJECT_MENU_ID);
  }
  {
    SharedMemory::lock tryShmLock {SharedMemory::try_to_lock};
    if (UnisonCanAccessSharedMemory() && tryShmLock)
    {
        toolbarIds.Add(DEBUG_SURETEST_LOG_ID);
        if (AtSureTestBreakpoint())
        {
            toolbarIds.Add(DEBUG_RUN_ID);
            toolbarIds.Add(DEBUG_STEPOVER_ID);
            toolbarIds.Add(DEBUG_ACTIVELINE_ID);
        }
    }
  }
  return toolbarIds;
}

exIdHandles UnisonFrame::GetFrameDisableMenuHandles()
{
  exIdHandles frameIds;
  if (UnisonDebuggerOn())
  {
    frameIds.Add(DEBUG_START_ID);
  }
  return frameIds;
}

exIdHandles UnisonFrame::GetFrameDisableTBHandles()
{
  exIdHandles frameIds;
  return frameIds;
}

void UnisonSetOverlay(bool setit)
{
  UnisonFrame * uframe = UnisonGetFrame();
   if(uframe)
   {
     uframe->SetOverlay(setit);
   }
}

#ifdef UNUSED_IDE_LIB_CODE
bool UnisonIsOverlay()
{
  UnisonFrame * uframe = UnisonGetFrame();
   if(uframe)
   {
     return uframe->IsOverlay();
   }
   return false;
}
#endif // UNUSED_IDE_LIB_CODE


bool UnisonDebuggerOn()
{
    UnisonFrame * uframe = UnisonGetFrame();
    if(uframe)
       return uframe->DebuggerOn();
    return false;
}


bool UnisonCompileInProcess()
{
  UnisonFrame * uframe = UnisonGetFrame();
  if(uframe)
     return uframe->CompileInProcess();
  return false;
}

void UnisonCompileDone(bool isDone)
{
  UnisonFrame * uframe = UnisonGetFrame();
  if(uframe)
     uframe->CompileDone(isDone);
}

bool UnisonCanExecGhost()
{
  UnisonFrame * uframe = UnisonGetFrame();
  if(uframe)
    return uframe->CanExecGhost();
  return false;
}

bool UnisonCanAccessSharedMemory()
{
  UnisonFrame * uframe = UnisonGetFrame();
  if(uframe)
    return uframe->CanAccessSharedMemory();
  return false;
}

bool AtSureTestBreakpoint()
{
  UnisonFrame * uframe = UnisonGetFrame();
  if(uframe)
    return uframe->AtSureTestBreakpoint();
  return false;
}

void UnisonSetStatusText(const wxString &message, int duration)
{
  UnisonFrame * uframe = UnisonGetFrame();
  if(uframe)
    uframe->DynamicStatusText(message, duration);
}


// caller must get the semaphore before calling
void UnisonAddLibraryStatus(BaseSymbol*bs)
{
  UnisonFrame * uframe = UnisonGetFrame();
  if(uframe)
  {
    uframe->AddLibraryStatus(bs);
  }
}


#ifdef UNUSED_IDE_LIB_CODE
void UnisonSetSyncState(int state)
{
  UnisonFrame * uframe = UnisonGetFrame();
  if(uframe)
    uframe->SetSyncState(state);
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
int UnisonGetSyncState() 
{
  UnisonFrame * uframe = UnisonGetFrame();
  if(uframe)
    return uframe->GetSyncState();
  return -1;
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
bool UnisonCanExecClientMessage()
{
  UnisonFrame * uframe = UnisonGetFrame();
  if(uframe)
      return uframe->CanExecClientMessage();
  return false;
}
#endif // UNUSED_IDE_LIB_CODE


ewView * UnisonGetWorkspaceView(WORKSPACE_NOTE_BOOK which)
{
  UnisonFrame * uframe = UnisonGetFrame();
  if(uframe)
  {
    wxAuiNotebook * nb = uframe->GetWorkspaceNotebook(which);
    wxWindow * page = GetActivePage(nb);
    return uframe->GetViewFromPage(page); // have to ask the application level code... call the virtual
  }
  return NULL;
}

/// iterate through the notebook's pages and return the window associated with the active page
wxWindow * GetActivePage(wxAuiNotebook* nb)
{
  if(nb != NULL)
  {
    int idx = nb->GetSelection();
    if (idx >= 0 && idx < nb->GetPageCount())
    {
      return nb->GetPage(idx);
    }
  }
  return NULL;
}


IMPLEMENT_CLASS(UnisonPanel, wxPanel)
BEGIN_EVENT_TABLE (UnisonPanel, wxPanel)
END_EVENT_TABLE ()

UnisonPanel::UnisonPanel(ewView *vv, wxWindow *parent, wxWindowID id,const wxPoint& pos,const wxSize& size,
                         signed int style,const wxString& name)
: wxPanel( parent, id, pos, size, style, name ), m_view (vv)
{

}

ewView *UnisonPanel::GetFocusedView()
{
  return m_view; // return the only view tha this panel has
}

