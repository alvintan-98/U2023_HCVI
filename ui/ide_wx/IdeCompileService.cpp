//
// Copyright (C) LTX 2007  ALL RIGHTS RESERVED
//
// Author: Val  Greene
// Module: IdeCompileService.cpp
// Created: May 24, 2007
// Description:
//   gdb integration  

#ifndef EWDOCVIEW
#endif

#ifndef IDECOMPILESERVICE_H
#include "IdeCompileService.h"
#endif

#ifndef SUPPORT_DLOGS_H
#include <SupportDlogs.h>
#endif

#ifndef IDEFRAME_H
#endif
#ifndef IDEDEBUGSERVICE_H
#include "IdeDebugService.h"
#endif

#ifndef  IDETRANSCRIPT_H 
#endif

#ifndef IDEPROCESS_H
#endif

#ifndef IDEBROWSERSERVICEH
#include <IdeBrowserService.h>
#endif
#ifndef UNISON_FRAMEWORK_H
#endif
#ifndef __WX__SIZERPROD__
#endif

#ifndef IDESTCEDITOR_H
#endif

#include <wx/log.h>
#include <wx/tokenzr.h>
#include "wx/sheet/sheetspt.h"
#include "wx/sheet/sheetatr.h"
#include <wx/clipbrd.h>
#include <wx/wfstream.h>

#ifndef APPLIBEDITOR_H
#include <AppLibEditor.h>
#endif

#ifndef EWOBJECTFINDER_H
#endif

#include "crash_handler/CrashHandler.h"
#include <string>
#include "encryption/EncryptionInterface.h"

extern wxString ConvertFilePath(UTL_ApplicationLibrary * alo, wxString& originalString, bool convertToRelative);

// Icon definitions in /vobs/ui/ide_wx/IdeFrameIcons.cpp
extern const char *class_obj_xpm[];
extern const char *define_obj_xpm[];
extern const char *enum_obj_xpm[];
extern const char *include_obj_xpm[];
extern const char *struct_obj_xpm[];
extern const char *variable_obj_xpm[];
extern const char *function_obj_xpm[];
extern const char *tab_regular_xpm[];


/** @note the IMPLEMENT_DYNAMIC_CLASS(className, baseClassName) is
    used in a C++ implementation file to complete the declaration 
    of a class that has run-time type information, and whose 
    instances can be created dynamically. Use it or get vtable
    issues linking.
 */
IMPLEMENT_DYNAMIC_CLASS(IdeCompileDocument, ewDocument)
IMPLEMENT_DYNAMIC_CLASS(IdeCompileView, ewView)
IMPLEMENT_DYNAMIC_CLASS(CtagsTreeCtrl, wxTreeCtrl)
 
 
IdeCompileDocument::IdeCompileDocument() :
  ewDocument(),
  m_frame(NULL),   ///< frame
  m_process(NULL),  ///< process
  m_pid(0),         ///< process id
  m_cmd(),           ///< command to execute
  m_force_rebuild(false), ///< by default we will not force a rebuild
  m_ensureVisible(false), ///< cursor doesn't set at bottom of transcript
  m_is_not_running(true), ///< it is true we are not running a compile
  m_build_all(false),
  m_cancel(false)
{ 
    m_objectArray.Empty();
}

IdeCompileDocument::~IdeCompileDocument() 
{
  // make sure the process is shut down, no really.
  if ( m_frame->IsRegistered(m_process) )
    {
      stop_process();
    }
  m_frame = NULL;
}

 
// wxSTD ostream& IdeCompileDocument::SaveObject(wxSTD ostream& stream)
// wxSTD istream& IdeCompileDocument::LoadObject(wxSTD istream& stream)

bool IdeCompileDocument::OnSaveDocument(const wxString& )
{
  return false;
}

bool IdeCompileDocument::OnOpenDocument(const wxString& )
{
  UpdateAllViews();
  return true;
}

bool IdeCompileDocument::OnCreate(const wxString& WXUNUSED(path), signed int userflags)
{
  if (GetDocumentTemplate()->CreateView(this, userflags))
    return true;
  else
    return false;
}

bool IdeCompileDocument::OnUserFlags( signed int )
{
  return true;
}

bool IdeCompileDocument::IsModified(void) const
{
  return false;
}

void IdeCompileDocument::Modify(bool mod )
{
  ewDocument::Modify(mod);
}

void IdeCompileDocument::SetFrame ( IdeFrame *frame )
{
  m_frame = frame;
}


bool IdeCompileDocument::IsDone()
{
  return m_is_not_running;
}

namespace
{
    void SetupMenuBarEnabled(IdeCompileView * view, bool enable)
    {
        if (!view)
            return;

        ewDocManager * docManager = view->GetDocumentManager();
        if (!docManager)
            return;

        ex_menubar_manager * menuBarManager = docManager->GetMenuManager();
        if (!menuBarManager)
            return;

        exIdHandles viewMenuHandles;
        viewMenuHandles.Add(DEBUG_START_ID);

        if (enable)
            menuBarManager->enable_on(viewMenuHandles);
        else
            menuBarManager->enable_off(viewMenuHandles);
    }
}

void IdeCompileDocument::SetDone(bool done)
{
  m_is_not_running = done;
  
  // Re-enable debug menu item when done compiling
  if (done)
  {
    IdeCompileView * view = static_cast<IdeCompileView *>(GetFirstView());
    SetupMenuBarEnabled(view, true);
  }
}


void IdeCompileDocument::SetAppLibList(ewBaseSymbolArray& appList)
{
  m_objectArray = appList;
}


void IdeCompileDocument::BeginCompileApplicationLibrary(bool loadOnly)
{
   SharedMemory::lock shmLock;
   bool force = GetRebuildFlag();

   EV_RefString basicCmd = UTL_ApplicationLibrary::getAppLibBuilder( force, "-fmessage-length=0", loadOnly );
   if(!basicCmd.isEmpty())
   {
   
     if( GetDocumentManager() ) /// message to cache current breakpoints 130656
     {
       GetDocumentManager()->UpdateAllViews( (wxObject*)exVIEW_REASON_BRK_DEL );
     }
     
     wxString cmd = basicCmd.getSafeString();

     for(int ii = 0; ii < m_objectArray.GetCount(); ii++)
     {
       BaseSymbol * bs = m_objectArray[ii];
       if(bs && bs->GetName())
       {
         cmd += wxString::Format(wxT(" %s"), bs->GetName());
       }
     }
     // look through the provided base symbol array and append to all. Make sure to append
     // a space before the alo's name 
     
     // Check if this is a DCV program  163665
     // If so, run clearmake on the vobs Makefile
     if (EV_CURTP->IsBoardDiagnostic())
     {
         // Find Makefile  (must be same directory as UNA)
         wxString path = EV_CURTP->GetDir();
         int lastSlash = path.Find('/', true);
         path = path.SubString(0, lastSlash);

         // Check if Makefile exists
         wxString makefile  = path + "Makefile";
         if (!wxFileExists(makefile))
             path += "../";  // Last chance.  Go up one directory

         // Create compile command
         cmd = "/usr/atria/bin/clearmake -C gnu BUILD_TYPE=dbg --directory=" + path;
     }

         //  wxBeginBusyCursor();
      SetCommand ( cmd.c_str() ); // do it. 

      if(GetDocumentManager() && GetDocumentManager()->GetEwdvDebug() & EWDV_DEBUG_02)
      {
        wxLogMessage(wxT("getAppLibBuilder: %s"), cmd.c_str());
      }
   }
   else
   {
     SetDone(true);
  	   IdeCompileView *viewx = (IdeCompileView*)GetFirstView();
  		 if(viewx && viewx->GetEditor() )
  		 {
         int last_item = 0;
  		   viewx->GetEditor()->EnsureVisible(last_item);
  		   viewx->GetEditor()->Refresh();
  
  		   viewx->ChangeAuiTitle ( wxT(loadOnly ? "Reloading Failed" : "Compile Failed") );
       }
     }
   }


bool IdeCompileDocument::doSaveModified(bool silent)
{
  wxList fileDocuments;
  GetDocumentManager()->GetOpenFileDocuments(fileDocuments); // this returns FILE documents
  if(m_frame == NULL)
    {
      return false;
    }
  /// TODO: filter out anything that isn't an STC document
  
  // checking the saved state. We'll bail with the first one that isn't saved.
  
  bool we_answered_no = false; // did we answer no, if asked the question
  bool auto_save_check = m_frame->GetSettings()->GetBool( "/App/Program/CompilerAutosave");  
  int res = wxID_OK; // we have clean slate...  
  
  // walk thru the documents and see if there are any that are modified
  // though technically they should be checked to see if they are in an
  // applib (correct?) and then at the 1st modified doc, ask the question
  // 
  wxList::compatibility_iterator docNode = fileDocuments.GetFirst();
  while (docNode)
    {   
      ewDocument *currentDoc = (ewDocument *)docNode->GetData();
      if (currentDoc)
	{
	  IdeStcDocument *stcd = dynamic_cast<IdeStcDocument*>(currentDoc);
	  if(stcd && stcd->IsModified())
	    {
	      if ( auto_save_check == false && !silent) // we should do the dialog box
		{
		  res = LtxDontAskDialog (m_frame, wxT("Unsaved Documents"), 
                                   wxT("Builds cannot be done while there are unsaved\nmodified documents open. Ok to save documents?"),
                                   wxT("/App/Program/CompilerAutosave"), wxID_OK);

		  if( res == wxID_CANCEL || res == wxID_ANY ) we_answered_no = true;
		}
	      //else there is a modified doc, and we want to auto save it
	      if ( res == wxID_CANCEL || res == wxID_ANY|| res == wxID_OK )
		{
		  break; // weve answered your question, now bail.
		}
	    }
	}
      docNode = docNode->GetNext();
    }
  
  if( res == wxID_OK ) // there is a document that needs saving.
    {
      // save anything that needs saving
      wxList::compatibility_iterator saveNode = fileDocuments.GetFirst();
      while (saveNode)
	{   
	  ewDocument *currentDoc = (ewDocument *)saveNode->GetData();
	  if(currentDoc && currentDoc->IsModified())
	    {
	      currentDoc->Save();
	    }
	  saveNode = saveNode->GetNext();
	}
    }
  
  // if noting had to be saved, or was save successfully wee good, if we cancelled pass that info on.
  return !we_answered_no;
}


bool IdeCompileDocument::CanBuild()
{
  // this has changed... 
  // the idea is that if a user is at a breakpoint, they can modify the code and have the system
  // still build things... but here is where we get it un at a breakpoint...

  // otherwise... we'll fall to the regular stuff
  if(!UnisonCanExecGhost())
  {
     int answer = wxMessageBox( _T("The test program must be reset and any modified files must be saved before the build action can be started.\n\nOK to reset the test program and save any modified files?"),
                          _T("System Busy"), wxOK|wxCANCEL );

     if(answer != wxOK)
     {
       wxLogMessage(wxT("Build was cancelled."));
       return false;
     }
     // take care of resetting the debugger and the system.
     m_frame->ResetSystem();

     WaitForGhostDialog dlog(m_frame, wxID_ANY, wxString(wxT("Waiting")),wxString(wxT("Please wait while Unison is being reset.")),
                              wxDefaultPosition,  wxSize(300,100),wxDEFAULT_DIALOG_STYLE|wxSTAY_ON_TOP );

     // in the dialog's OnInternalIdle, it checks to see if UnisonCanExecGhost is true. If so,
     // it exits the dialog with a wxID_OK;
     {
       SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
       if(dlog.ShowModal() != wxID_OK)
       {
         return false;
       }
     }

     //then save here so we can do it silently
     doSaveModified(true);
  }
  return true;
}

void IdeCompileDocument::CancelBuild()   //SPR 126758 Click on the Cancel button
{
    IdeCompileView *viewv = (IdeCompileView*)GetFirstView();
    IdeTranscript * aList =  viewv->GetEditor();
    m_cancel = true;
    if ( m_process && m_pid > 0 ) // process is alive ...
    {
      if ( m_process->Kill ( m_pid, wxSIGTERM, wxKILL_NOCHILDREN ) == wxKILL_OK )
      {
        if (m_frame) m_frame->UnregisterProcess( m_process );
        // appLibBuilder states that SIGTERM exit must deal with controlling
        // it's own cleanup
        {
          SharedMemory::lock shmLock;
          EV_CURTP->EVXStateNotification(EVX_PROGRAM_LIBCOMPILED, "Compile Cancelled");
          EV_CURTP->Notify(EV_TP_NT_ENDLIBCOMPILE);
          EV_CURTP->NotifyState(EV_TP_READY);
        } 
        if (viewv) {
        
          aList =  viewv->GetEditor();
          viewv->ChangeAuiTitle ( "Compile Cancelled" );
          wxString msg = wxT("Compile cancelled" );
          if (aList)
          {
            aList->OnAppendItemText (msg, false);
            aList->EnsureVisible(true);
          }   
        }
        SetDone(true);
      }
    }

} 

void IdeCompileDocument::Build(ewBaseSymbolArray& baseArray, bool force)
{
  if (m_frame == NULL) return; // don't do anything

  IdeCompileView *viewv = (IdeCompileView*)GetFirstView();
  // Don't build in secure programs
  bool secure = false;
  {
    SharedMemory::lock shmLock;
    secure = stgcore::Encryption::IsProtectedProgram() && !stgcore::Encryption::IsRemoteDebug();
  }
  if (secure)
  {
    if (viewv) 
    {
      IdeTranscript * aList =  viewv->GetEditor();
      viewv->ChangeAuiTitle ( "Compile not allowed" );
      wxString msg = wxT("Encrypted programs may only be compiled during a remote debug session." );
      if (aList)
      {
        aList->OnAppendItemText (msg, false);
        aList->EnsureVisible(true);
      }   
    }
    return;
  }


  // Disable debug menu item so debugger cannot be started while compiling
  SetupMenuBarEnabled(viewv, false);

  stgcore::CommUtils::CrashHandler::getInstance()->addAction("Compile Started");

  // all checks happen with in the IdeCompileDocument domain. So if we passed in 
  // nothing, then we assume you meant all
  SetBuildAll(baseArray.GetCount() < 1);

  SetAppLibList(baseArray);
  SetRebuildFlag(force);

  if ( !force && !IsBuildAll() && m_objectArray.GetCount() < 1)
  {
    SetDone(true);
    return;
  }
  SetDone(false);

  bool ensureVisible = false;
  IdeSettings *settings = m_frame->GetSettings();  
  if (settings)
  {
    ensureVisible = settings->GetBool("/App/Program/CompilerAutoScroll");
    EnsureVisible(ensureVisible);
  }

  IdeTranscript * aList =  NULL;
  if(viewv) 
  {
     aList =  viewv->GetEditor();
     viewv->ChangeAuiTitle ( "Compile Setup" );
     if (aList)
     {
       aList->ClearList();
     }

     m_frame->RaisePage(viewv);
  }

  if (CanBuild())
  {
    m_cancel = false;
    RunBuild();
  }
  else if(viewv) 
  {
    SetDone(true);
    aList =  viewv->GetEditor();
    viewv->ChangeAuiTitle ( "Compile Cancelled" );
    wxString msg = wxT("Compile cancelled ." );
    if (aList)
    {
      aList->OnAppendItemText (msg, false);
      aList->EnsureVisible(true);
    }   
  }
}

void IdeCompileDocument::ClearLog()
{
    IdeCompileView *viewv = (IdeCompileView*)GetFirstView();
    IdeTranscript * aList =  NULL;
    if(viewv)
    {
        aList =  viewv->GetEditor();

        if (aList)
            aList->ClearList();
    }

}

void IdeCompileDocument::RunBuild(bool loadOnly)
{
  IdeCompileView *viewv = (IdeCompileView*)GetFirstView();
  IdeTranscript * aList =  NULL;
  m_bDoReload = false;
  if(viewv) 
  {
     aList =  viewv->GetEditor();
  }

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if ( !UnisonCanExecGhost() || m_frame == NULL || !tryShmLock) 
   {
     m_frame->SetStatusText(wxT(AtSrcBrkptString(ASB_USER)));
     SetDone(true);
     if(viewv) 
     {
       viewv->ChangeAuiTitle ( loadOnly ? "Reload Aborted" : "Compile Aborted" );
       wxString msg = wxT("System is busy." );
       if (aList)
        {
          aList->OnAppendItemText (msg, false);
          aList->EnsureVisible(true);
        }
     }
     return;
   }

  bool doLoad = false;
  // only do this if build/forcebuild is asked 
  if (!loadOnly) {
    if (!doSaveModified())
  {
    SetDone(true);
    if(viewv) 
    {
      viewv->ChangeAuiTitle ( "Compile Aborted" );
      wxString msg = wxT("Cannot build with out saving the modified files." );
      if (aList)
      {
        aList->OnAppendItemText (msg, false);
        aList->EnsureVisible(true);
      }
    }
    return;
  }
  } else { // check if OkToReload
    doLoad = m_frame->GetSettings()->GetBool( "/App/Program/OkToReload");  
    int res = wxID_OK; // we have clean slate...  

    if ( doLoad == false ) // we should do the dialog box
    {
      res = LtxDontAskDialog (m_frame, wxT("Reload Documents"), 
                wxT("Ok to reload documents?"),
                wxT("/App/Program/OkToReload"), wxID_OK);

      if( res == wxID_CANCEL || res == wxID_ANY ) doLoad = false;
      else doLoad = true;
    }
  }

  int num_objs = m_objectArray.GetCount();

  // now we can do pruning if necessary
  if((loadOnly && !IsReloadAll()) || (!m_force_rebuild && !IsBuildAll()))
  {
    m_objectArray.Empty();
    globalAppLibCache.CopyBaseSymbolArray(m_objectArray, true);
  }

  if ((loadOnly && !doLoad) || (((loadOnly && !IsReloadAll()) || (!m_force_rebuild && !IsBuildAll())) && (m_objectArray.GetCount() < 1)))
  {
    SetDone(true);
    if(viewv) 
    {
      viewv->ChangeAuiTitle ( loadOnly ? "Reload Aborted" : "Compile Aborted" );

      wxString msg = wxT(loadOnly ? (!doLoad ? "Reload aborted" : "No Application Library objects needed to be reloaded") : 
                         "No Application Library objects needed to be compiled." );
      if (aList)
      {
        aList->OnAppendItemText (msg, false);
        aList->EnsureVisible(true);
  }
    }
    return;
  }

  if (doLoad) m_bDoReload = true;
  BeginCompileApplicationLibrary(loadOnly); // do it. 
}


// Reload these indicated libraries
void IdeCompileDocument::Reload(ewBaseSymbolArray& baseArray)
{
  if (m_frame == NULL) return; // don't do anything

  // all checks happen with in the IdeCompileDocument domain. So if we passed in 
  // nothing, then we assume you meant all
  SetReloadAll(baseArray.GetCount() < 1);

  SetAppLibList(baseArray);

  SetDone(false);

  bool ensureVisible = false;
  IdeSettings *settings = m_frame->GetSettings();  
  if (settings)
  {
    ensureVisible = settings->GetBool("/App/Program/CompilerStick");
    EnsureVisible(ensureVisible);
  }

  IdeTranscript * aList =  NULL;
  IdeCompileView *viewv = (IdeCompileView*)GetFirstView();
  if(viewv) 
  {
     aList =  viewv->GetEditor();
     viewv->ChangeAuiTitle ( "Reloading Setup" );
     if (aList)
     {
       aList->ClearList();
     }

     m_frame->RaisePage(viewv);
  }

  if (CanBuild())
  {
    RunBuild(true); // just reload not build
  }
  else if(viewv) 
  {
    SetDone(true);
    aList =  viewv->GetEditor();
    viewv->ChangeAuiTitle ( "Reloading Cancelled" );
    wxString msg = wxT("Reloading cancelled ." );
    if (aList)
    {
      aList->OnAppendItemText (msg, false);
      aList->EnsureVisible(true);
    }   
  }
}


void IdeCompileDocument::SetCommand ( const wxString &cmd )  ///< start the process
{
   m_cmd = cmd;

  IdeCompileView *viewx = (IdeCompileView*)GetFirstView();
  if( viewx && m_frame )
  {
    if(viewx->GetEditor())
    {
      viewx->GetEditor()->ClearList();
      viewx->GetEditor()->Refresh();
    }
    viewx->ChangeAuiTitle ( "Compiling..." );

    m_process = new CompileProcess ( m_frame, viewx->GetEditor(), m_cmd );
    m_process->EnsureVisible(m_ensureVisible);

    m_pid = wxExecute( m_cmd, wxEXEC_ASYNC, m_process);
    if( !m_pid )
    {
      SetDone(true);

      wxLogError( _T("Execution of '%s' failed."), m_cmd.c_str() );
      delete m_process;
      m_process = NULL;
      m_pid = 0;
    }
    else m_frame->RegisterProcess(m_process);
  }
}

wxString IdeCompileDocument::GetCommand () ///< return issuing command
{
  return m_cmd;
}

void IdeCompileDocument::stop_process() ///< stops the process, if running 
{
  if ( m_process && m_pid > 0 ) // process is alive ...
    {
      m_process->LostGUI();  // dont do view gui anymore
      if ( m_process->Kill ( m_pid, wxSIGTERM, wxKILL_NOCHILDREN ) == wxKILL_OK )
	{
	  if (m_frame) m_frame->UnregisterProcess( m_process );
	  // m_process = NULL; // dont do this, let the wxprocess die by itself
	  // m_pid = 0;
	}
    }
}


IdeCompileView::IdeCompileView()
  : ewView(),
    m_frame(NULL),
    m_editor(NULL),
	m_panel(NULL), //SPR 126758 
	m_toolbar(NULL)
{ 
  // wxLogMessage( wxT("IdeCompileView ctor") ); 

  Connect( wxID_ANY, wxEVT_COMMAND_FIND, wxFindDialogEventHandler( IdeCompileView::OnFind));
  Connect( wxID_ANY, wxEVT_COMMAND_FIND_NEXT, wxFindDialogEventHandler( IdeCompileView::OnFind));
  Connect( wxID_ANY, wxEVT_COMMAND_FIND_CLOSE, wxFindDialogEventHandler( IdeCompileView::OnFind));
} 

IdeCompileView::~IdeCompileView() 
{ 
  m_editor->Disconnect( -1, wxEVT_CONTEXT_MENU, wxContextMenuEventHandler( IdeCompileView::OnContextMenu), NULL, this );
  m_editor->Disconnect( -1, wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler( IdeCompileView::OnCommand), NULL, this ); 
  m_editor->Disconnect(m_editor->GetId(), wxEVT_SET_FOCUS, wxFocusEventHandler ( IdeCompileView::OnFocusWindow), NULL, this ); 
  m_frame = NULL; 
  m_panel = NULL;
  m_toolbar = NULL; 
} 

// edit event handlers
void IdeCompileView::OnCommand (wxCommandEvent &event )
{
  // IdeCompileDocument *ddoc = (IdeCompileDocument *)GetDocument();
  if ( event.GetId() == wxID_COPY )
    {
      // make an array string of the list control contents
      wxString mycontents;
      wxListCtrl *mylist = GetEditor();
      if (mylist)
	{
	  int nn =0, num = mylist->GetItemCount();
	  for ( nn=0; nn<num; nn++)
	    {
	      mycontents.Append ( mylist->GetItemText(nn) );
	      mycontents.Append ( "\n" );
	    }
	}
      
      // now stuff this into the paste buffer
      if(wxTheClipboard->Open())
	{ 
	  // This data objects are held by the clipboard,  
	  // so do not delete them in the app. 
	  wxTheClipboard->SetData( new wxTextDataObject( mycontents ) ); 
	  wxTheClipboard->Close(); 
	}
      
    }  
  event.Skip(); // let the docmanager handle this event
}

bool IdeCompileView::OnCreate(ewDocument *doc, signed int )
{
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  m_frame = (wxAuiNotebook *) wxWindow::FindWindowById (IDE_CONSOLEFARM );
  if (m_frame && frame)
    {
      frame->MakeConsoleVisible(); // 134144 03-15-2011 MEM
	  m_panel = new wxPanel ( m_frame, -1 ); //SPR 126758 Add Cancel button to Transcript panel
      // create sizer
      wxBoxSizer *topsizer = new wxBoxSizer(wxVERTICAL); 
      
	  m_toolbar = new wxToolBar(m_panel, IDE_COMPILE_TB, wxDefaultPosition, 
				wxDefaultSize, 
				wxTB_FLAT | wxTB_NODIVIDER | wxTB_TEXT | wxTB_NOICONS,
				"CompileToolbar" );
      if( m_toolbar )
	  {
		  m_toolbar->SetToolBitmapSize( wxSize( 17,17) );
		  m_toolbar->SetMargins(2, 1);
	  
		  m_toolbar->AddTool( BUILD_CANCEL_ID, "Cancel", wxNullBitmap, "Cancel");
	  
		  m_toolbar->Connect( BUILD_CANCEL_ID, wxEVT_COMMAND_MENU_SELECTED,
			      wxCommandEventHandler(IdeFrame::MenuOp), NULL, frame);
		  topsizer->Add( m_toolbar, 0, wxEXPAND );
	  }

      m_editor = new IdeTranscript ( m_panel, IDE_COMPILELOG, wxDefaultPosition, wxDefaultSize,  
				     wxLC_REPORT | wxLC_NO_HEADER | wxLC_VIRTUAL, frame->GetDocManager() );
	  topsizer->Add( m_editor, 1, wxEXPAND| wxFIXED_MINSIZE );
	  m_panel->SetSizerAndFit( topsizer ); 

      m_editor->Connect( -1, wxEVT_CONTEXT_MENU, wxContextMenuEventHandler( IdeCompileView::OnContextMenu), NULL, this );
      m_editor->Connect( -1, wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler( IdeCompileView::OnCommand), NULL, this ); // 125984

      m_editor->Connect(m_editor->GetId(), wxEVT_SET_FOCUS, wxFocusEventHandler ( IdeCompileView::OnFocusWindow), NULL, this );//AA.

      SetWindow( m_panel );
      if (m_editor) 
      {
          m_frame->AddPage ( m_panel, "Compiling...", true ); //, m_settings.GetBool("/Aui/AddPageSelect") );
      }
  }
  if (frame && frame->GetAui()) 
    frame->GetAui()->Update(); // and make sure its all done.
  
  return true;
}
 
bool IdeCompileView::OnClose(bool deleteWindow)
{
  Activate(false);

  // SPR 163277
  if(deleteWindow && m_frame)
  {
      int page = m_frame->GetPageIndex(m_editor);
      if (page >= 0)
      {
          m_frame->DeletePage(page);
          SetWindow(NULL);
      }
  }

  return true;
} 

void IdeCompileView::OnFind(wxFindDialogEvent& event)//AA.
{
  //IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  //frame->SetStatusText("IdeCompileView::OnFind");

  wxEventType type = event.GetEventType();
  if( m_editor && ( type == wxEVT_COMMAND_FIND || type == wxEVT_COMMAND_FIND_NEXT ) )
  {
    if(m_editor->SearchString(event))
    {
    }    
    event.Skip(false);
  }
}

void IdeCompileView::OnFocusWindow( wxFocusEvent &event ) 
{
  // tell the docmanager that this is the focused view
  ewDocManager *edm = GetDocumentManager();
  if (edm)
    edm->ActivateView( this, true );

  event.Skip(); // text editor did this, we should too?
}


bool IdeCompileView::IsSelectedMultiple()
{
  return m_editor->GetSelectedItemCount() > 1;
}

void IdeCompileView::SetStartFindInSelection(bool bFindInSelection)
{
  m_editor->SetFirstTimeFlag(bFindInSelection);
}//AA.

void IdeCompileView::ChangeAuiTitle( const wxString &str )  ///< for aui gui changes
{   // lookup just wtf this things is...
  if (GetPanel()) {			//changed in 08.07.2013, by LM, SPR126758  
	  wxAuiNotebook* ctrl = (wxAuiNotebook*)GetPanel()->GetParent();
      if ( ctrl && GetWindow() != NULL )
      {
		  int page = ctrl->GetPageIndex(GetPanel() );
		  if ( page >= 0 )
		  {
			  ctrl->SetPageText ( page, str );
		  }
	}
    }
}

void IdeCompileView::ShowContextMenu(const wxPoint &pos ) // 125984
{
  wxMenu menu;
  menu.SetTitle (_T("Compilation Results"));
  menu.Append( wxID_COPY, _T("Copy"));
  m_editor->PopupMenu(&menu, pos.x, pos.y);
}

void IdeCompileView::OnContextMenu(wxContextMenuEvent& event) // 125984
{
  wxPoint point = event.GetPosition();
  
  // If from keyboard
  if(point.x == -1 && point.y == -1)
    {
      wxSize size = GetEditor()->GetSize();
      point.x = size.x / 2;
      point.y = size.y / 2;
    }
  else
    {
      point = GetEditor()->ScreenToClient(point);
    }
  
  ShowContextMenu(point);
}


/** exDocView OnUpdate method 
    Called when the view should be updated. sender is a pointer 
    to the view that sent the update request, or NULL if no single 
    view requested the update (for instance, when the document is 
    opened). hint is as yet unused but may in future contain 
    application-specific information for making updating more efficient.
*/
void IdeCompileView::OnUpdate(ewView *myview , wxObject *hint ) 
{
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  IdeCompileDocument *compdoc = (IdeCompileDocument*)GetDocument(); // get doc for ewView

  if (frame )
    {
      wxToolBar *tb = ( wxToolBar *)wxWindow::FindWindowById ( IDE_COMPILE_TB );
  
      if (tb)
	  {
		  tb->EnableTool(BUILD_CANCEL_ID, UnisonCompileInProcess());  //added in 08.07.2013, by LM, SPR126758  Enable Cance button on Compile transcript panel
      }
  }
}



//======================================================================
//
// 125883 cscope integration 9/10/2008
//
//======================================================================


IMPLEMENT_DYNAMIC_CLASS(IdeCscopeDocument, ewDocument)
IMPLEMENT_DYNAMIC_CLASS(IdeCscopeView, ewView)
 
IdeCscopeDocument::IdeCscopeDocument() :
  ewDocument(),
  m_frame(NULL),    ///< frame
  m_process(NULL),  ///< process
  m_pid(0),         ///< process id
  m_cmd(),          ///< command to execute
  m_cse(),          ///< cscope engine
  m_mode(0)         ///< default cscope mode
{ 
}

IdeCscopeDocument::~IdeCscopeDocument() 
{
  // make sure the process is shut down
  m_frame = NULL;
}

bool IdeCscopeDocument::OnSaveDocument(const wxString& )
{
  return false;
}

bool IdeCscopeDocument::OnOpenDocument(const wxString& )
{
  UpdateAllViews();
  return true;
}

bool IdeCscopeDocument::OnCreate(const wxString& WXUNUSED(path), signed int userflags)
{
  if (GetDocumentTemplate()->CreateView(this, userflags))
    return true;
  else
    return false;
}

bool IdeCscopeDocument::OnUserFlags( signed int )
{
  return true;
}

bool IdeCscopeDocument::IsModified(void) const
{
  return false;
}

void IdeCscopeDocument::Modify(bool mod )
{
  ewDocument::Modify(mod);
}

void IdeCscopeDocument::SetFrame ( IdeFrame *frame )
{
  m_frame = frame;
}

void IdeCscopeDocument::SetCommand ( const wxString &cmd )  ///< start the process
{
  m_cmd = cmd;
  
  IdeCscopeView *viewx = (IdeCscopeView*)GetFirstView();
  if ( viewx && m_frame )
    {
      if (viewx->GetEditor()) 
	viewx->GetEditor()->ClearList();
      
      m_process = new CscopeProcess ( m_frame, viewx->GetEditor(), m_cmd );
      m_pid = wxExecute( m_cmd, wxEXEC_ASYNC, m_process);
      if ( !m_pid )
	{
	  wxLogError( _T(" Execution of '%s' failed."), m_cmd.c_str() );
	  delete m_process;
	  m_process = NULL;
	  m_pid = 0;
	}
      else m_frame->RegisterProcess(m_process);
     }
}

const wxString &IdeCscopeDocument::GetToken() { return m_token; }
int IdeCscopeDocument::GetMode() const { return m_mode; }

void IdeCscopeDocument::SetCscope ( int mode, const wxString &pattern )  ///< start the process
{
  m_mode = mode;  // cache the latest mode
  m_token = pattern; // cache last token
  SetCommand ( m_cse.GenerateCommand(mode,pattern) ); // do it. 

  /// get the view, and fiX0r the toolbar setting indicator
  IdeCscopeView *viewx = (IdeCscopeView*)GetFirstView();
  if ( viewx  )
    {
      wxString title = "Search Text";
      if (!pattern.IsEmpty()) 
	{
	  title.Append (": ");
	  title.Append (pattern);
	}
      viewx->ChangeAuiTitle ( title ); // not called...


      wxToolBar *tbx = viewx->GetToolbar();
      if (tbx)
	{
	  int toolId = IDE_CSCOPE_CMD0 + m_mode;
	  if ( !tbx->GetToolState( toolId ) )  // is it already teh one
	    tbx->ToggleTool( toolId, true);
	}
    }
}

// for use in view toolbar
void IdeCscopeDocument::SetCscopeMode ( int mode )  ///< set mode
{
  m_mode = mode; 
}

wxString IdeCscopeDocument::GetCommand () ///< return issuing command
{
  return m_cmd;
}

void IdeCscopeDocument::stop_process() ///< stops the process, if running 
{
  if ( m_process && m_pid > 0 ) // process is alive ...
    {
      if ( m_process->Kill ( m_pid,wxSIGTERM, wxKILL_NOCHILDREN ) == wxKILL_OK )
	{
	  m_process = NULL;
	  m_pid = 0;
	}
    }
} 

// fish applibs and remake db   
void IdeCscopeDocument::ApplicationLibrariesChanged()   
{
}


//=====================================================================
//
//IdeCscopeView
//
//=====================================================================
 
IdeCscopeView::IdeCscopeView()
  : ewView(),
    m_frame(NULL),
    m_editor(NULL),
    m_panel(NULL)
{ 
  // wxLogMessage( wxT("IdeCscopeView ctor") ); 
  
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  m_frame = (wxAuiNotebook *) wxWindow::FindWindowById (IDE_CONSOLEFARM );
  if (m_frame && frame)
    {
      // 134144 03-15-2011 MEM 
      if(frame){frame->MakeConsoleVisible();}
      m_panel = new wxPanel ( m_frame, -1 ); 
      // create sizer
      wxBoxSizer *topsizer = new wxBoxSizer(wxVERTICAL); 
      
      m_toolbar = new wxToolBar(m_panel, IDE_CSCOPE_TOOLBAR, wxDefaultPosition, 
				wxDefaultSize, 
				wxTB_FLAT | wxTB_NODIVIDER | wxTB_TEXT | wxTB_NOICONS,
				"Cscope" ); 
      if( m_toolbar )
	{
	  m_toolbar->SetToolBitmapSize( wxSize( 17,17) );
	  m_toolbar->SetMargins(2, 1);
	  
	  m_toolbar->AddTool( IDE_CSCOPE_CMD0, "Symbol", wxNullBitmap, "Find This Symbol", wxITEM_RADIO );
	  m_toolbar->AddTool( IDE_CSCOPE_CMD1, "Definition", wxNullBitmap, "Find This Definition ", wxITEM_RADIO );
	  m_toolbar->AddTool( IDE_CSCOPE_CMD2, "Functions Called By This", wxNullBitmap, "Find Functions Called By This Function", wxITEM_RADIO );
	  m_toolbar->AddTool( IDE_CSCOPE_CMD3, "Function Calling", wxNullBitmap, "Find Functions Calling This Function", wxITEM_RADIO );
	  m_toolbar->AddTool( IDE_CSCOPE_CMD4, "Assignment", wxNullBitmap, "Find Assignments To", wxITEM_RADIO );
	  m_toolbar->AddTool( IDE_CSCOPE_CMD5, "grep", wxNullBitmap, "Search Using This grep Pattern", wxITEM_RADIO );
	  m_toolbar->AddTool( IDE_CSCOPE_CMD6, "egrep", wxNullBitmap, "Search Using This egrep Pattern", wxITEM_RADIO );
	  m_toolbar->AddTool( IDE_CSCOPE_CMD7, "File", wxNullBitmap, "Find This File", wxITEM_RADIO );
	  m_toolbar->AddTool( IDE_CSCOPE_CMD8, "FileInc", wxNullBitmap, "Find Files Including This File", wxITEM_RADIO );
	  // m_toolbar->AddTool( IDE_CSCOPE_CMD9, " ", wxNullBitmap, " ", wxITEM_RADIO );
	  m_toolbar->AddTool( IDE_CSCOPE_CMD10, "Off", wxNullBitmap, "take no action", wxITEM_RADIO );
	  // m_toolbar->AddTool( IDE_CSCOPE_CMD11, "Help", wxNullBitmap, "Online Help", wxITEM_RADIO );
	  
	  m_toolbar->Connect( IDE_CSCOPE_CMD0, wxEVT_COMMAND_MENU_SELECTED,
			      wxCommandEventHandler(IdeCscopeView::OnToolbar), NULL, this );
	  m_toolbar->Connect( IDE_CSCOPE_CMD1, wxEVT_COMMAND_MENU_SELECTED,
			      wxCommandEventHandler(IdeCscopeView::OnToolbar), NULL, this );
	  m_toolbar->Connect( IDE_CSCOPE_CMD2, wxEVT_COMMAND_MENU_SELECTED,
			      wxCommandEventHandler(IdeCscopeView::OnToolbar), NULL, this );
	  m_toolbar->Connect( IDE_CSCOPE_CMD3, wxEVT_COMMAND_MENU_SELECTED,
			      wxCommandEventHandler(IdeCscopeView::OnToolbar), NULL, this );
	  m_toolbar->Connect( IDE_CSCOPE_CMD4, wxEVT_COMMAND_MENU_SELECTED,
			      wxCommandEventHandler(IdeCscopeView::OnToolbar), NULL, this );
	  m_toolbar->Connect( IDE_CSCOPE_CMD5, wxEVT_COMMAND_MENU_SELECTED,
			      wxCommandEventHandler(IdeCscopeView::OnToolbar), NULL, this );
	  m_toolbar->Connect( IDE_CSCOPE_CMD6, wxEVT_COMMAND_MENU_SELECTED,
			      wxCommandEventHandler(IdeCscopeView::OnToolbar), NULL, this );
	  m_toolbar->Connect( IDE_CSCOPE_CMD7, wxEVT_COMMAND_MENU_SELECTED,
			      wxCommandEventHandler(IdeCscopeView::OnToolbar), NULL, this );
	  m_toolbar->Connect( IDE_CSCOPE_CMD8, wxEVT_COMMAND_MENU_SELECTED,
			      wxCommandEventHandler(IdeCscopeView::OnToolbar), NULL, this );
	  // m_toolbar->Connect( IDE_CSCOPE_CMD9, wxEVT_COMMAND_MENU_SELECTED,
	  //		      wxCommandEventHandler(IdeCscopeView::OnToolbar), NULL, this );
	  m_toolbar->Connect( IDE_CSCOPE_CMD10, wxEVT_COMMAND_MENU_SELECTED,
			      wxCommandEventHandler(IdeCscopeView::OnToolbar), NULL, this );
	  m_toolbar->Connect( IDE_CSCOPE_CMD11, wxEVT_COMMAND_MENU_SELECTED,
			      wxCommandEventHandler(IdeCscopeView::OnToolbar), NULL, this );
	  topsizer->Add( m_toolbar, 0, wxEXPAND );
  	}
      
      m_editor = new IdeFileResults ( m_panel, IDE_COMPILELOG, wxDefaultPosition, wxDefaultSize,  
				      wxLC_REPORT | wxLC_NO_HEADER | wxLC_VIRTUAL, frame->GetDocManager() );
      topsizer->Add( m_editor, 1, wxEXPAND| wxFIXED_MINSIZE );
      m_panel->SetSizerAndFit( topsizer ); 

      m_editor->Connect( -1, wxEVT_CONTEXT_MENU, wxContextMenuEventHandler(IdeCscopeView::OnContextMenu), NULL, this );
      m_editor->Connect( -1, wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler(IdeCscopeView::OnCommand), NULL, this );
     
      SetWindow( m_panel );
      m_frame->AddPage ( m_panel, "Search Text", true ); //, m_settings.GetBool("/Aui/AddPageSelect") );

    }
  
  if (frame && frame->GetAui()) 
    frame->GetAui()->Update(); // and make sure its all done.
} 

IdeCscopeView::~IdeCscopeView() 
{ 
  m_frame = NULL; 
  m_editor = NULL; 
  m_panel = NULL;
  m_toolbar = NULL;
} 

void IdeCscopeView::OnToolbar ( wxCommandEvent &event ) 
{
  IdeCscopeDocument *ddoc = (IdeCscopeDocument *)GetDocument();
  // wxLogMessage( wxT("IdeCscopeView::OnToolbar() for %d "), event.GetId() ); 
  if (ddoc)
    {      
      // wxLogMessage( wxT("IdeCscopeView::OnToolbar() for %d set( %d,%s )"), 
      //    event.GetId(), event.GetId()-IDE_CSCOPE_CMD0, ddoc->GetToken().c_str() ); 
      
      ddoc->SetCscope ( event.GetId()-IDE_CSCOPE_CMD0, ddoc->GetToken() ); // do it. 
    }
}

// edit event handlers
void IdeCscopeView::OnCommand (wxCommandEvent &event )
{
  // wxLogMessage( wxT("IdeCscopeView::OnCommand() for event %d"), event.GetId() ); 
  // IdeCscopeDocument *ddoc = (IdeCscopeDocument *)GetDocument();
  if ( event.GetId() == wxID_COPY || event.GetId() == wxID_CUT)
    {
      // make an array string of the list control contents
      wxString mycontents;
      wxListCtrl *mylist = GetEditor();
      if (mylist)
	{
	  int nn =0, num = mylist->GetItemCount();
	  for ( nn=0; nn<num; nn++)
	    {
	      mycontents.Append ( mylist->GetItemText(nn) );
	      mycontents.Append ( "\n" );
	    }
	}
      
      // now stuff this into the paste buffer
      if(wxTheClipboard->Open())
      { 
        // This data objects are held by the clipboard,  
        // so do not delete them in the app. 
        wxTheClipboard->SetData( new wxTextDataObject( mycontents ) ); 
        wxTheClipboard->Close(); 
      }

    }
 
  event.Skip(); // let the docmanager handle this event
}

bool IdeCscopeView::OnCreate(ewDocument *, signed int )
{
  return true;
}

bool IdeCscopeView::OnClose(bool deleteWindow)
{
 // MEM 2009-10-27 125663 added because it was crashing when
 // the system attempted to send paint events to the control's internal window.

  Activate(false);

  if(deleteWindow && m_editor)
  {
    // 135722 there is one more level between the editor and the notebook. 2011-06-23 MEM
    wxPanel *panel = dynamic_cast<wxPanel*>(m_editor->GetParent());
    wxAuiNotebook* ctrl = NULL;

    if (panel) ctrl = dynamic_cast<wxAuiNotebook*>(panel->GetParent());
    // tell the aui to remove the page this view occupies

    /** @bug in the future, this control parent may not
    be an auinotebook, just a regular pane, will this
    then be crash code  ? */
      if( ctrl && GetWindow() != NULL)
      {
        int page = ctrl->GetPageIndex(m_editor );
        if( page >= 0 )
        {
          ctrl->DeletePage(page);
          SetWindow(NULL);
        }
      }
  }
  return(true);
} 

void IdeCscopeView::ChangeAuiTitle( const wxString &str )  ///< for aui gui changes
{
  wxAuiNotebook* ctrl = (wxAuiNotebook*)GetPanel()->GetParent();
  if ( ctrl && GetWindow() != NULL )
    {
      int page = ctrl->GetPageIndex(GetPanel() );
      if ( page >= 0 )
	{
	  ctrl->SetPageText ( page, str );
	}
    } 
}

void IdeCscopeView::ShowContextMenu(const wxPoint &pos )
{
  wxMenu menu;
  menu.SetTitle (_T("Cscope Search Results"));
  menu.Append( wxID_COPY, _T("Copy"));
  // menu.Append( wxID_CUT, _T("Cut"));
  m_editor->PopupMenu(&menu, pos.x, pos.y);
}

void IdeCscopeView::OnContextMenu(wxContextMenuEvent& event)
{
  wxPoint point = event.GetPosition();
  
  // If from keyboard
  if(point.x == -1 && point.y == -1)
    {
      wxSize size = GetEditor()->GetSize();
      point.x = size.x / 2;
      point.y = size.y / 2;
    }
  else
    {
      point = GetEditor()->ScreenToClient(point);
    }
  
  ShowContextMenu(point);
}


//
// Ctags wxTreeCtrl wrapper includes additional event handlers for
// the wxTreeCtrl widget.
const static signed int pollInterval = 100;

BEGIN_EVENT_TABLE ( CtagsTreeCtrl, wxTreeListCtrl )
EVT_TREE_ITEM_MENU( wxID_ANY,     CtagsTreeCtrl::OnItemMenu )
EVT_TREE_ITEM_ACTIVATED( wxID_ANY, CtagsTreeCtrl::OnItemActivated )
EVT_MENU_RANGE( EXPAND_ALL_ID, COLLAPSE_ALL_ID, CtagsTreeCtrl::OnExpand )
EVT_MENU_RANGE( IDE_BROWSER_EXPAND_ALL, IDE_BROWSER_COLLAPSE_ALL, CtagsTreeCtrl::OnExpand )
EVT_TIMER(IDE_CTAGTIMER,                 CtagsTreeCtrl::OnTimer)
END_EVENT_TABLE ()

CtagsTreeCtrl::CtagsTreeCtrl( wxWindow* parent, 
			      wxWindowID id,
			      const wxPoint& pos,
			      const wxSize& size,
			      signed int style, 
			      const wxValidator& validator,
			      const wxString& name )
    : wxTreeListCtrl ( parent, id, pos, size, style, validator, name ),
      m_wakeUpTimer(this, IDE_CTAGTIMER),
      m_view (NULL)
{
    // kick off polling
    m_wakeUpTimer.Start(pollInterval);
}

CtagsTreeCtrl::~CtagsTreeCtrl() 
{
    m_view = NULL; 
}

ewView *CtagsTreeCtrl::GetView() 
{
    return m_view;
}

void CtagsTreeCtrl::SetView(ewView *view)
{
    m_view = view;
}

// deals with the general browser behaviors. So far, these are non
// view specific.
void CtagsTreeCtrl::OnExpand (wxCommandEvent &event)
{
  int id = event.GetId();
  switch( id )
  {
    case COLLAPSE_ALL_ID:
    case IDE_BROWSER_COLLAPSE_ALL:
      {
        wxTreeItemId rootId = GetRootItem();
        if(IsExpanded(rootId))
        {
          CollapseAll (rootId);
        }
      }
      break;
    case EXPAND_ALL_ID:
    case IDE_BROWSER_EXPAND_ALL:
      {
        wxTreeItemId rootId = GetRootItem();
        ExpandAll(rootId);
      }
      break;
  }

  // instruct event processing that we have dealt with this event 
  // and to go away and never darken our doors again.
  event.Skip(false);
}
//
// Tree control for use by the ctags browser
// PAR - help, this is supposed to happen on a double click
void CtagsTreeCtrl::OnItemActivated(wxTreeEvent& event)
{
    ewView * view = GetView(); 

    wxTreeItemId itemId = event.GetItem();
    CtagsItemData *itemData = itemId.IsOk() ? (CtagsItemData *)GetItemData(itemId) : NULL;
    if (itemData)
    {
	//	wxLogMessage(wxT("CtagsTreeCtrl::OnSelectionChanged() file=%s, line=%d "), itemData->GetPath().c_str(), itemData->GetLine());
	view->GetDocumentManager()->CreateDocument (itemData->GetPath(), NULL, wxDOC_SILENT, itemData->GetLine());
    }
}

//
// just a stub in case we decide we need some right-click actions
void CtagsTreeCtrl::OnItemMenu(wxTreeEvent& /*event*/)
{
    //    wxLogMessage(wxT("CtagsTreeCtrl::OnItemMenu() "));
}

// 
// find a child of the given node. If not found, there is an option to create it.
bool CtagsTreeCtrl::FindChild (const wxTreeItemId& parentNode, wxString label, wxTreeItemId& childNode, bool createIfNotFound, int image)
{
    wxTreeItemIdValue cookie; // required for GetFirstChild/GetNextChild
    wxTreeItemId child = GetFirstChild (parentNode, cookie); // current child that we are searching
    bool not_found = true;
    bool failed = false;
    while (not_found && !failed)
    {
	if (!child.IsOk()) // no more kids
	{
	    if (createIfNotFound) // make this a node if we were requested to
	    {
		childNode = AppendItem (parentNode, label, image);
		not_found = false;
	    }
	    else                  // fail
		failed = true;
	}
	else
	{
	    if (GetItemText(child) == label) // if we found it
	    {
		childNode = child;
		not_found = false;
	    }
	    else                            // advance to the next child
		child = GetNextChild (parentNode, cookie);
	}
    }
    return !failed;
}

// entry point for tree traversal
void CtagsTreeCtrl::SaveAllOpenNodes ()
{
    openNodes.Clear();             // initialize node list
    SaveOpenNodes (GetRootItem()); // start tree traversal at root node
}

// recursive tree traversal
void CtagsTreeCtrl::SaveOpenNodes (wxTreeItemId node)
{
    wxTreeItemId child;       // next node to traverse
    wxTreeItemIdValue cookie; // Make GetFirstChild happy

    if (!node.IsOk())
	return;
    
    // save this node to our list of expanded nodes
    if (IsExpanded(node))
	openNodes.Add (GetItemText (node));

    SaveOpenNodes (GetFirstChild(node, cookie)); // traverse tree to child
    SaveOpenNodes (GetNextSibling (node));       // traverse tree to sibling
}

// entry point for tree traversal
void CtagsTreeCtrl::RestoreAllOpenNodes ()
{
    Collapse(GetRootItem());              // reset all nodes to closed
    if (openNodes.GetCount() > 0)         // if there are any open nodes in the list
	RestoreOpenNodes (GetRootItem()); // start tree traversal at the root node
}

// recursive tree traversal
void CtagsTreeCtrl::RestoreOpenNodes (wxTreeItemId node)
{
    wxTreeItemId child;       // next node to check
    wxTreeItemIdValue cookie; // make GetFirstChild happy

    if (!node.IsOk())
	return;

    if (openNodes.Index (GetItemText (node)) != wxNOT_FOUND) // if this node is in the list of open nodes
	Expand (node);                                       //   expand the node

    RestoreOpenNodes(GetFirstChild(node, cookie)); // traverse tree to child
    RestoreOpenNodes(GetNextSibling (node));       // traverse tree to sibling
}

bool CtagsTreeCtrl::SearchString(wxFindDialogEvent& event)
{
  int evFlags = event.GetFlags();

  int flags = 0;
  if(!(event.GetFlags() & wxFR_WHOLEWORD)) flags |= wxTL_MODE_FIND_PARTIAL;
  if(!(event.GetFlags() & wxFR_MATCHCASE)) flags |= wxTL_MODE_FIND_NOCASE;
  if(event.GetFlags() & wxFR_DOWN) flags |= wxTL_MODE_NAV_FULLTREE;// find next

  int dir = (evFlags & TT_FR_DOWN) == 0 ;
  bool whole_word = ( evFlags & TT_FR_WHOLEWORD) != 0 ;
  bool csen = (evFlags & wxFR_MATCHCASE) != 0;
  bool wrap = (evFlags & TT_FR_WRAP) != 0;
  bool regex = (evFlags & TT_FR_REGEXP) != 0;
  
  
  wxTreeItemId selectedItem =  GetSelection();
  wxTreeItemId beginItem;
  wxEventType type = event.GetEventType();    
  if( selectedItem.IsOk())
  {
    beginItem = selectedItem;
  }else return false;

  wxTreeItemId foundItem = FindItemR (beginItem, event.GetFindString(), dir,
                                      whole_word, csen, wrap, regex, flags|wxTL_MODE_NAV_FULLTREE);

  if(!foundItem.IsOk())
  {
    wxBell();
    TTFindReplaceDialog * dlg = (TTFindReplaceDialog*)event.GetDialog();
    wxString strInfo = "There are no more matches.";
    dlg->SetInfoString(strInfo);
  }
  else
  {
    EnsureVisible(foundItem);
    SelectItem(foundItem);
  }
  return(true);
}

// process the data queue chunk into the tree (big programs takes a while, so don't block UI)
void CtagsTreeCtrl::OnTimer(wxTimerEvent& WXUNUSED(event))
{
    if (ctagsQueue.empty())
    {
        if (m_wakeUpTimer.GetInterval() == 1)
            m_wakeUpTimer.Start(pollInterval);
        return;
    }

    wxTreeItemId rootx = GetRootItem();
    if (!rootx.IsOk()) return;

    int processedCount = 0;
    int processChunkSize = 100;
    int maxLoopMilliSec = 100; 
    wxString msg;
    msg.Printf(wxT("Updating %1$d%%..."), int(((initialQueueSize - ctagsQueue.size()) * 100 / initialQueueSize)));
    SetColumnText(0, msg);
    chrono::high_resolution_clock::time_point startTime = chrono::high_resolution_clock::now();
    int processTime = 0;
    while (!ctagsQueue.empty() && processTime < maxLoopMilliSec)
    {
      ++processedCount;
	    int img = CtagsImgNone;
	    wxTreeItemId node = rootx;
	    // 
	    // This symbol is an element or member of something else, find the proper parent in the tree
	    if (ctagsQueue.front().refType == wxT("struct") || ctagsQueue.front().refType == wxT("union"))
		    FindChild (struct_folder, ctagsQueue.front().reference, node, true, CtagsImgStructure);
	    else if (ctagsQueue.front().refType == wxT("class"))
		    FindChild (rootx, ctagsQueue.front().reference, node, true, CtagsImgClass);
	    else if (ctagsQueue.front().refType == wxT("enum"))
		    FindChild(enum_folder, ctagsQueue.front().reference, node, true, CtagsImgEnum);

	    CtagsItemData *treeData = new CtagsItemData (ctagsQueue.front().file, ctagsQueue.front().lineNumber); // tree widget will take care of destroying this

	    if (ctagsQueue.front().type == wxT("c"))  // classes, goes in the root folder
	    {
        img = CtagsImgClass;
        node = rootx;
	    }
	    else if (ctagsQueue.front().type == wxT("d"))  // macro definitions, has it's own folder
	    {
        img = CtagsImgDefine;
        node = def_folder;
	    }
	    else if (ctagsQueue.front().type == wxT("g") || ctagsQueue.front().type == wxT("t"))  // enumerations and typedefs, the declaration, not the individual enums
	    {
        img = CtagsImgEnum;
        node = enum_folder;
	    }
	    else if (ctagsQueue.front().type == wxT("m"))  // members of class or struct, node should have been found above
	    {
		    img = CtagsImgMember;
	    }
	    else if (ctagsQueue.front().type == wxT("s") || ctagsQueue.front().type == wxT("u"))  // structure/unions names, the declaration, not the members
	    {
        img = CtagsImgStructure;
        node = struct_folder;
	    }
	    else if (ctagsQueue.front().type == wxT("v"))  // variable definitions, have their own folder
	    {
        img = CtagsImgVariable;
        node = var_folder;
	    }
	    else if (ctagsQueue.front().type == wxT("e"))  // enumerators (values inside an enumeration), parent node should have been found above
	    {
		    img = CtagsImgEnum;
	    }
	    else if (ctagsQueue.front().type == wxT("F"))  // files, have their own folder
	    {
        img = CtagsImgFile;
        node = files_folder;
	    }
	    else if (ctagsQueue.front().type == wxT("f"))  // functions, could be stand-alone or part of a class/struct
	    {
		    img = CtagsImgFunction;

        if (ctagsQueue.front().refType != wxT("struct") && ctagsQueue.front().refType != wxT("class"))
            node = func_folder;
	    }
	    else // E=events, g=enumeration names, i=interfaces, l=local variables, n=namespaces, p=properties
	    {
        ctagsQueue.pop();
        continue;
	    }
	    //
	    // see if the item already exists, it may have been created if class members 
	    // preceeded the class definition in the tag file (for example)
	    wxTreeItemId childNode;
	    if (FindChild (node, ctagsQueue.front().name, childNode, false))
	    {
		    SetItemData (childNode, treeData); // add the file/line number to item already in the tree
	    }
	    else
	    {
		    AppendItem (node, ctagsQueue.front().name, img, -1, treeData); // add item to the tree
	    }
      ctagsQueue.pop();
      if (processedCount >= processChunkSize)
      {
        chrono::duration<double, std::milli> time_span = chrono::high_resolution_clock::now() - startTime;
        processTime = time_span.count();
        processedCount = 0;
      }
	}     
  if (ctagsQueue.empty())
  {
      RestoreAllOpenNodes();
      SetColumnText(0, "Object");
      SetCursor(*wxSTANDARD_CURSOR);
      m_wakeUpTimer.Start(pollInterval);
  }
  else if (m_wakeUpTimer.GetInterval() != 1)
      m_wakeUpTimer.Start(1);
}  

//
// Load the given ctags file into the queue and fire a process event
void CtagsTreeCtrl::ReadFileIntoTree(wxString reffile)
{
    EnumLookup::Clear();
    
    if (GetCount() > 0)
    {
	    SaveAllOpenNodes();
	    DeleteRoot();  // clear the tree
    }
    wxTreeItemId rootx = AddRoot ( "CTAGS_ROOT" ); // root level node of the tre
    if (!rootx.IsOk())
	    return;

    SetColumnText(0, "Updating 0%...");
    SetCursor(*wxHOURGLASS_CURSOR);

    // make predefined folders...
    var_folder = PrependItem(rootx, "variables", CtagsImgVariable);  
    def_folder = PrependItem(rootx, "defines", CtagsImgDefine); 
    struct_folder = PrependItem(rootx, "structs/unions", CtagsImgStructure); 
    enum_folder = PrependItem(rootx, "enums/typedefs", CtagsImgEnum);  
    func_folder = PrependItem(rootx, "functions",CtagsImgFunction);  
    files_folder = PrependItem(rootx, "files", CtagsImgFile);

    const int MAXLINE = 1024; // max input file line length
    tagFileInfo ctagsInfo;
    tagFile *ctagsFile = tagsOpen (reffile.c_str(), &ctagsInfo);
    tagResult result = TagSuccess;
    if (ctagsInfo.status.opened)
    {
        tagEntry entry;
        for (tagResult result = tagsFirst (ctagsFile, &entry); 
            result == TagSuccess;
            result = tagsNext (ctagsFile, &entry))
        {
            IdeCtagsFileData entryData;
            entryData.name=entry.name;
            entryData.file=entry.file;
            // wxString pattern(entry.address.pattern);
            entryData.lineNumber = entry.address.lineNumber;
            entryData.type=entry.kind;

            wxString typedefTarget;
            wxString namespaceStr;

            for (int i = 0; i < entry.fields.count; i++)
            {
                wxString key(entry.fields.list[i].key), value(entry.fields.list[i].value);
                if (key == wxString("struct") || key == wxString("enum") || key == wxString("class") || key == wxString("union"))
                {
                    entryData.refType = key;
                    entryData.reference = value;
                    break;
                }
                if (entryData.type==wxT("t"))
                {
                    if (key == wxString("namespace")) 
                    {
                        namespaceStr = value;
                        typedefTarget = value + "::" + typedefTarget;
                    }
                    else if (key == wxString("typeref"))
                    {
                        if (value.StartsWith("typename:"))
                          value = value.Mid(9, wxSTRING_MAXLEN);

                        if (value.StartsWith("EnumS<"))
                          typedefTarget = typedefTarget + value.Mid(6, value.Len()-7);
                        else
                          typedefTarget = typedefTarget + value;
                    }
                }   
            }
            if (!typedefTarget.IsEmpty())
                EnumLookup::AddTypedef(entryData.name.c_str(), namespaceStr.c_str(), typedefTarget.c_str());
            if (entryData.type==wxT("e"))
                EnumLookup::AddEnum(entryData.reference.c_str(), entryData.name.c_str());

            ctagsQueue.push(entryData);
        }
        initialQueueSize = ctagsQueue.size();
        tagsClose (ctagsFile);
        auto frame = UnisonGetFrame();
        if (frame && !frame->IsClosing())
            m_wakeUpTimer.Start(1); // quicken the timer to update gui
    }
}

//======================================================================
//
// 126092 Ctags broswer
//
//======================================================================


IMPLEMENT_DYNAMIC_CLASS(IdeCtagsDocument, ewDocument)
IMPLEMENT_DYNAMIC_CLASS(IdeCtagsView, ewView)
 
IdeCtagsDocument::IdeCtagsDocument() :
    ewDocument(),
    m_frame(NULL),    ///< frame
    m_process(NULL),  ///< process
    m_pid(0),         ///< process id
    m_cmd(),          ///< command to execute
    m_cse()          ///< ctags engine
{ 
    m_frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
    //    wxLogMessage( wxT("IdeCtagsDocument::IdeCtagsDocument()"));
}

IdeCtagsDocument::~IdeCtagsDocument() 
{
    StopCtagsProcess(); // make sure the process is shut down
}

void IdeCtagsDocument::UpdateAllViews(ewView *sender, wxObject *hint)
{
  std::intptr_t reason = 0;
  if (hint) reason = reinterpret_cast<std::intptr_t>(hint);
  // wxLogMessage( wxT("IdeCtagsDocument::UpdateAllViews (%X,%X) reason = %d"),
  //   (int)sender,(int)hint,reason ); 

  // don't do this while were running
  if (UnisonCanExecGhost() && reason <= 0 || reason == exVIEW_REASON_GLOBAL_REFRESH) 
    GenerateCtags();
}

bool IdeCtagsDocument::OnSaveDocument(const wxString& )
{
    //    wxLogMessage( wxT("IdeCtagsDocument::OnSaveDocument()"));
    return false;
}

bool IdeCtagsDocument::OnOpenDocument(const wxString& )
{
    //    wxLogMessage( wxT("IdeCtagsDocument::OnOpenDocument()"));
    UpdateAllViews();
    return true;
}

bool IdeCtagsDocument::OnCreate(const wxString& WXUNUSED(path), signed int userflags)
{
    //    wxLogMessage( wxT("IdeCtagsDocument::OnCreate()"));
    if (GetDocumentTemplate()->CreateView(this, userflags))
	return true;
    else
	return false;
}

void IdeCtagsDocument::SetFrame ( IdeFrame *frame )
{
    m_frame = frame;
}

void IdeCtagsDocument::StartCtagsProcess ( const wxString &cmd )  ///< start the process
{
    //    wxLogMessage( wxT("IdeCtagsDocument::StartCtagsProcess()"));
    m_cmd = cmd;
  
    IdeCtagsView *viewx = (IdeCtagsView*)GetFirstView();
    if ( viewx && m_frame )
    {
	if (m_process && (m_pid > 0)) // there is already one running, kill it.
	    StopCtagsProcess();

	m_process = new CtagsProcess ( m_frame, this, m_cmd );
	m_pid = wxExecute( m_cmd, wxEXEC_ASYNC, m_process);
	if ( !m_pid )
	{
	    wxLogError( _T(" Execution of '%s' failed."), m_cmd.c_str() );
	    delete m_process;
	    m_process = NULL;
	    m_pid = 0;
	}
	else m_frame->RegisterProcess(m_process);
    }
}

void IdeCtagsDocument::GenerateCtags ()  ///< start the process
{
    static time_t lastExe = 0;
    static time_t lastDbStamp = 0;
    struct stat newDb;
    time_t latestTime = 0;

    ApplicationFileDatabase appDb(ApplicationFileDatabase::ApplicationFilesCache);
    stat(appDb.GetFileName(), &newDb);
    time_t currentDbStamp = newDb.st_mtime;
    if (currentDbStamp == lastDbStamp || lastExe == 0) // need timestamps on files for initialization
    {
      // same db file we read last time, check to see if files inside have newer timestamps
      // if no changes, skip over ctags update
      wxTextFile inFile;
      inFile.Open(appDb.GetFileName());
      if (inFile.IsOpened())
      {
        struct stat fileTime;
        for (wxString str = inFile.GetFirstLine(); !inFile.Eof(); str = inFile.GetNextLine())
        {
          if (stat(str, &fileTime) != 0) continue; // likely missing file, so ctags can't read, so skip it
          latestTime = std::max(latestTime, fileTime.st_mtime);
        }
      }
      inFile.Close();
      if (latestTime <= lastExe && lastExe != 0) 
        return;
    }

    // update the last Db stamp as we're running Ctags
    lastDbStamp = currentDbStamp;
    lastExe = latestTime;
    GenerateCtagsFileList(); // generate the list of file on which to run ctags
    StartCtagsProcess ( m_cse.GenerateCommand() ); // do it.      
}

wxString IdeCtagsDocument::GetCommand () ///< return issuing command
{
    return m_cmd;
}

void IdeCtagsDocument::StopCtagsProcess() ///< stops the process, if running 
{
    if ( m_process && m_pid > 0 ) // process is alive ...
    {
	if ( m_process->Kill ( m_pid,wxSIGTERM, wxKILL_NOCHILDREN ) == wxKILL_OK )
	{
	    m_process = NULL;
	    m_pid = 0;
	}
    }
}

// fish applibs and remake db   
void IdeCtagsDocument::GenerateCtagsFileList()   
{
}

//
// Load the ctags output file into the tree control
void IdeCtagsDocument::LoadCtagsReffile()
{
    wxString reffile = m_cse.GetCtagsReffile(); // this is the path to the ctags output file
    
    IdeCtagsView *viewx = (IdeCtagsView*)GetFirstView();

    if ( viewx && viewx->m_editor )
	    viewx->m_editor->ReadFileIntoTree(reffile);
}
   
// get list of functions in a file, specify no file to get all functions in all files
// function list is the list of symbols, locations is a list of filename:lineNumber 
// synchronized with the functionList array
// this function assumes that the ctags file has been build and is up to date
void IdeCtagsDocument::GetCtagsFunctionList(wxArrayString &functionList, wxArrayString &locations, const wxString &fileArg)
{
    functionList.Clear();
    locations.Clear();

    wxString reffile = m_cse.GetCtagsReffile(); // this is the path to the ctags output file

    tagFileInfo ctagsInfo;
    tagFile *ctagsFile = tagsOpen (reffile.c_str(), &ctagsInfo);
    tagResult result = TagSuccess;
    if (ctagsInfo.status.opened)
    {
	tagEntry entry;
	for (tagResult result = tagsFirst (ctagsFile, &entry); 
	     result == TagSuccess;
	     result = tagsNext (ctagsFile, &entry))
	{
	    wxString name(entry.name);
	    wxString type(entry.kind);
	    wxString file(entry.file);

	    for (int i = 0; i < entry.fields.count; i++)
	    {
		const char *key = entry.fields.list[i].key;
		if (strcmp (key, "struct") == 0 || strcmp (key, "class") == 0)
		{
		    name = wxString::Format ("%s::%s", entry.fields.list[i].value, entry.name);
		    break;
		}
	    }
	    // if this tag is a function, and it meets the file spec, add it to the list
	    if (type == wxT('f') && (fileArg.IsEmpty() || file == fileArg))
	    {
		functionList.Add (name);
		locations.Add(wxString::Format ("%s:%d", entry.file, entry.address.lineNumber));
	    }
	}
	tagsClose (ctagsFile);
    }
}

//=====================================================================
//
//IdeCtagsView
//
//=====================================================================

BEGIN_EVENT_TABLE ( IdeCtagsView, ewView )
EVT_MENU_RANGE( EXPAND_ALL_ID, COLLAPSE_ALL_ID, IdeCtagsView::OnExpand )
EVT_MENU_RANGE( IDE_BROWSER_EXPAND_ALL, IDE_BROWSER_COLLAPSE_ALL, IdeCtagsView::OnExpand )
END_EVENT_TABLE ()

IdeCtagsView::IdeCtagsView()
    : ewView(),
      m_frame(NULL),
      m_editor(NULL),
      m_imagelist(NULL)
{ 
    //  wxLogMessage( wxT("IdeCtagsView ctor") ); 
} 

IdeCtagsView::~IdeCtagsView() 
{
  //  if (m_editor) -- this cores the tool on exit, the view doesnt own this pointer.
  //	delete m_editor;

    if (m_imagelist)
	delete m_imagelist;
} 

bool IdeCtagsView::OnCreate(ewDocument *doc, signed int )
{
    //    wxLogMessage( wxT("IdeCtagsView OnCreate") );

    // get a pointer to the browser farm
    wxAuiNotebook *farm = (wxAuiNotebook *)wxWindow::FindWindowById(IDE_BROWSERFARM);
    if (farm && doc)
    {
	m_frame = farm;

	if (m_editor) delete m_editor; // there shouldn't be one already, but delete if there is

	m_editor = new CtagsTreeCtrl( farm, IDE_BROWSER_HEIRARCHY, 
				      wxDefaultPosition, 
				      wxDefaultSize,
				      wxTR_HAS_BUTTONS | wxTR_HIDE_ROOT );
	if (m_editor)
	{
	    farm->AddPage( m_editor, wxT("Project Tags") ); // add new tab to browser window

	    m_editor->SetView (this);
	    //
	    // populate the tree control's image list, these must match CtagsImg enum.
	    // The xpm data is in IdeFrameIcons.cpp
	    m_imagelist = new wxImageList(16, 16, true);
	    m_imagelist->Add( wxBitmap(class_obj_xpm)); 	// CtagsImgClass
	    m_imagelist->Add( wxBitmap(define_obj_xpm)); 	// CtagsImgDefine
	    m_imagelist->Add( wxBitmap(enum_obj_xpm)); 		// CtagsImgEnum
	    m_imagelist->Add( wxBitmap(include_obj_xpm)); 	// CtagsImgMember
	    m_imagelist->Add( wxBitmap(struct_obj_xpm)); 	// CtagsImgStructure
	    m_imagelist->Add( wxBitmap(variable_obj_xpm)); 	// CtagsImgVariable
	    m_imagelist->Add( wxBitmap(function_obj_xpm)); 	// CtagsImgFunction
	    m_imagelist->Add( wxArtProvider::GetBitmap( wxART_NORMAL_FILE,wxART_OTHER, wxSize(16,16)) );  	// CtagsImgFile 2009-07-23 MEM changed to match the rest of the 
	    m_editor->SetImageList ( m_imagelist);
	    //
	    // initialize wxTreeListCtrl ...
	    m_editor->AddColumn (_T("Object") );
	    m_editor->SetColumnEditable (0, false);
	    m_editor->SetColumnAlignment (0, wxALIGN_LEFT);
	    m_editor->SetColumnWidth ( 0, 512 ); // autosize with resize event handler?
	    m_editor->SetIndent (1);

        Connect( wxID_ANY, wxEVT_COMMAND_FIND, wxFindDialogEventHandler( IdeCtagsView::OnFind));
        Connect( wxID_ANY, wxEVT_COMMAND_FIND_NEXT, wxFindDialogEventHandler( IdeCtagsView::OnFind));

	    SetWindow(m_editor);
	}
	return true;
    }
    return false;
}

exIdHandles IdeCtagsView::GetMenuHandles()
{
  exIdHandles viewMenuHandles;

  // add Find and Find Again
  viewMenuHandles.Add(FIND_MENU_ID);
  viewMenuHandles.Add(FINDAGAIN_MENU_ID);
  viewMenuHandles.Add(FINDAGAINBACK_MENU_ID);

  viewMenuHandles.Add(EXPAND_ALL_ID);
  viewMenuHandles.Add(COLLAPSE_ALL_ID);

  // TODO: Add edit menu when we support the cut/copy/paste/undo etc.

  return(viewMenuHandles);
}

void IdeCtagsView::OnExpand(wxCommandEvent& event)
{
    if(event.GetId() == EXPAND_ALL_ID || event.GetId() == COLLAPSE_ALL_ID ||
       event.GetId() == IDE_BROWSER_EXPAND_ALL || event.GetId() == IDE_BROWSER_COLLAPSE_ALL)
    {
        if(m_editor)
        {
         m_editor->ProcessEvent(event);
        }
        // we processed this so stop processing it
         event.Skip(false);
    }
}

void IdeCtagsView::OnFind(wxFindDialogEvent& event)
{
  wxEventType type = event.GetEventType();    
  if( m_editor && ( type == wxEVT_COMMAND_FIND || type == wxEVT_COMMAND_FIND_NEXT ) )
  {
    if(m_editor->SearchString(event))
    {
    }
    // we processed this so stop processing it
    event.Skip(false);
  }
}

wxString IdeCtagsView::GetSelectedStr()
{
  wxTreeItemId selectedItem =  m_editor->GetSelection();
  wxString itemText="";
  if(selectedItem.IsOk())
  {
    itemText = m_editor->GetItemText (selectedItem);//AA.
  }
  return itemText;
}

bool IdeCtagsView::OnClose(bool deleteWindow)
{
 // MEM 2009-10-27 125663 added because it was crashing when
 // the system attempted to send paint events to the control's internal window.

  Activate(false);

  if(deleteWindow)
  {
    // tell the aui to remove the page this view occupies
    wxAuiNotebook* ctrl = (wxAuiNotebook*)m_editor->GetParent();
    /** @bug in the future, this control parent may not
    be an auinotebook, just a regular pane, will this
    then be crash code ? */
    if( ctrl && GetWindow() != NULL)
    {
      int page = ctrl->GetPageIndex(m_editor );
      if( page >= 0 )
      {
        ctrl->DeletePage(page);
        SetWindow(NULL);
      }
    }
  }
  return(true);
} 

  void OnExpand(wxCommandEvent &event);// 125523

