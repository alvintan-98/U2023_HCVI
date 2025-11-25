//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
// Author: Val  Greene
// Module: ewDocManager.cpp
// Created: Mar 01, 2007
// Description:  source code for the re-engineered docview
//   framework to make the core be non-file based.
//

#include "EWDocView.h"
#ifndef EWDOCVIEWH
#endif

#ifndef _WX_APP_H_BASE_
#include "wx/app.h"
#endif
#ifndef _WX_CONFBASE_H_
#include "wx/confbase.h"
#endif
#ifndef _WX_FILEH__
#include "wx/file.h"
#endif
#ifndef   _WX_FFILE_H_
#include "wx/ffile.h"
#endif
#ifndef _WX_FILEDLG_H_BASE_
#include "wx/filedlg.h"
#endif
#ifndef _WX_INTL_H_
#include "wx/intl.h"
#endif
#ifndef _WX_LOG_H_
#include "wx/log.h"
#endif
#ifndef _WX_MENU_H_BASE_
#include "wx/menu.h"
#endif
#ifndef _WX_PRINTDLG_H_BASE_
#include "wx/printdlg.h"
#endif
#ifndef _WX_PRNTBASEH__
#include "wx/prntbase.h"
#endif
#ifndef _WX_WXSTRINGH__
#include "wx/string.h"
#endif
#ifndef _WX_UTILSH__
#include "wx/utils.h"
#endif
#ifndef _WX_MSGDLG_H_BASE_
#include "wx/msgdlg.h"
#endif
#ifndef _WX_CHOICDLG_H_BASE_
#include "wx/choicdlg.h"
#endif
#ifndef _WX_DC_H_BASE_
#include "wx/dc.h"
#endif
#ifndef _WX_DIALOG_H_BASE_
#include "wx/dialog.h"
#endif
#ifndef   _WX_FILENAME_H_
#include "wx/filename.h"
#endif

#if wxUSE_STD_IOSTREAM
#include "wx/ioswrap.h"
#if wxUSE_IOSTREAMH
#include <fstream.h>
#else
#include <fstream>
#endif
#else
#include "wx/wfstream.h"
#endif
#ifndef FILEDATAH
#endif
#ifndef EWOBJECTFINDER_H
#include <ewObjectFinder.h>
#endif
#ifndef UTILITY_H
#include <utility.h>
#endif
#ifndef ENVISIONSUPPORTH
#include <enVisionSupport.h>
#endif

#ifndef UNISON_FRAMEWORK_H
#include <UnisonFramework.h>
#endif

#include "tt_fdrepdlg.h"//AA

// ----------------------------------------------------------------------------
// wxWidgets macros
// ----------------------------------------------------------------------------
#include <wx/arrimpl.cpp> // this is a magic incantation which must be done!
WX_DEFINE_OBJARRAY(ArrayOfDocHistory);
IMPLEMENT_DYNAMIC_CLASS(ewDocManager, wxEvtHandler)
  

// ----------------------------------------------------------------------------
// ewDocManager
// ----------------------------------------------------------------------------

BEGIN_EVENT_TABLE(ewDocManager, wxEvtHandler)
  EVT_MENU( OPEN_FILE_MENU_ID, ewDocManager::OnFileOpen) // need to call Connect once app declares service?
  EVT_MENU( OPEN_OBJECT_MENU_ID, ewDocManager::OnObjectOpen) // need to call Connect once app declares service?
  EVT_MENU( CLOSE_MENU_ID, ewDocManager::OnFileClose)
  EVT_MENU( CLOSE_ALL_MENU_ID, ewDocManager::OnFileCloseAll)
  EVT_MENU( REVERT_MENU_ID, ewDocManager::OnFileRevert)
  EVT_MENU( NEW_FILE_MENU_ID, ewDocManager::OnFileNew)
  EVT_MENU( NEW_OBJECT_MENU_ID, ewDocManager::OnObjectNew)
  EVT_MENU( SAVE_MENU_ID, ewDocManager::OnFileSave)
  EVT_MENU( SAVEAS_MENU_ID, ewDocManager::OnFileSaveAs)
  EVT_MENU( EXPORT_MENU_ID, ewDocManager::OnFileExport)
  EVT_MENU( UNDO_MENU_ID, ewDocManager::OnUndo)
  EVT_MENU( REDO_MENU_ID, ewDocManager::OnRedo)
  EVT_FIND( wxID_ANY,        ewDocManager::OnFind )  // find implementation
  EVT_FIND_NEXT(wxID_ANY,    ewDocManager::OnFind )
  EVT_FIND_CLOSE(wxID_ANY,   ewDocManager::OnFind )
  EVT_FIND_REPLACE ( wxID_ANY,           ewDocManager::OnFind) // replace inplementation
  EVT_FIND_REPLACE_FIND ( wxID_ANY,           ewDocManager::OnFind) // replace/find inplementation
  EVT_FIND_REPLACE_ALL ( wxID_ANY,   ewDocManager::OnFind)

  EVT_UPDATE_UI(wxID_OPEN, ewDocManager::OnUpdateFileOpen)
  EVT_UPDATE_UI( CLOSE_MENU_ID, ewDocManager::OnUpdateFileClose)
  EVT_UPDATE_UI( CLOSE_ALL_MENU_ID, ewDocManager::OnUpdateFileClose)
  EVT_UPDATE_UI( REVERT_MENU_ID, ewDocManager::OnUpdateFileRevert)
  EVT_UPDATE_UI(wxID_NEW, ewDocManager::OnUpdateFileNew)
  EVT_UPDATE_UI( SAVE_MENU_ID, ewDocManager::OnUpdateFileSave)
  EVT_UPDATE_UI( SAVEAS_MENU_ID, ewDocManager::OnUpdateFileSaveAs)
  EVT_UPDATE_UI( UNDO_MENU_ID, ewDocManager::OnUpdateUndo)
  EVT_UPDATE_UI( REDO_MENU_ID, ewDocManager::OnUpdateRedo)
  EVT_UPDATE_UI( FIND_MENU_ID, ewDocManager::OnUpdateFind)
  EVT_UPDATE_UI( FINDAGAIN_MENU_ID, ewDocManager::OnUpdateFind)
  EVT_UPDATE_UI( FINDAGAINBACK_MENU_ID, ewDocManager::OnUpdateFind)
  EVT_UPDATE_UI( FINDPREV_MENU_ID, ewDocManager::OnUpdateFind)
  
#if wxUSE_PRINTING_ARCHITECTURE
  EVT_MENU(wxID_PRINT, ewDocManager::OnPrint)
  EVT_MENU(wxID_PREVIEW, ewDocManager::OnPreview)
  EVT_MENU(wxID_PRINT_SETUP, ewDocManager::OnPageSetup)
  EVT_UPDATE_UI(wxID_PRINT, ewDocManager::OnUpdatePrint)
  EVT_UPDATE_UI(wxID_PREVIEW, ewDocManager::OnUpdatePreview)
  EVT_UPDATE_UI(wxID_PRINT_SETUP, ewDocManager::OnUpdatePrintSetup)
#endif
  END_EVENT_TABLE()

ewDocManager* ewDocManager::sm_docManager = (ewDocManager*) NULL;

ewDocManager::ewDocManager(signed int flags, bool initialize, unsigned int wid )
  : m_flags(flags),
    m_defaultDocumentNameCounter(1),
    m_maxDocsOpen(1000), 
    m_docs(),
    m_templates(),
    m_currentView((ewView*) NULL), 
    m_backupfiles(true),
    m_menumgr(NULL),
    m_tbmgr(NULL),
#ifdef UNUSED_IDE_LIB_CODE
    m_contextmgr(NULL),
#endif // UNUSED_IDE_LIB_CODE
    m_ewdvdebug(EWDV_DEBUG_00),
    m_commandProcessor(NULL)
{
  sm_docManager = this;
  if (initialize)
    Initialize();
}

ewDocManager::~ewDocManager()
{
  Clear();
  int max_history = m_open_doc_histories.GetCount();
  for (int ii = 0; ii < max_history; ii++)
  {
    ewDocHistory* fileHistory = (ewDocHistory*)m_open_doc_histories.Item(0);
    m_open_doc_histories.RemoveAt(0); // don't have to advance the index as it smushes for us.
    int nowCount = m_open_doc_histories.GetCount();
    if(fileHistory)
    {
      delete fileHistory;
    }
  }
  m_open_doc_histories.Empty();

  if (m_commandProcessor) delete m_commandProcessor;  m_commandProcessor = NULL;
  delete m_menumgr; m_menumgr  = NULL;
  delete m_tbmgr; m_tbmgr = NULL;
#ifdef UNUSED_IDE_LIB_CODE
  delete m_contextmgr; m_contextmgr = NULL;
#endif // UNUSED_IDE_LIB_CODE
  if(m_printData)
  {
    delete m_printData;
    m_printData = NULL;
  }
  if(m_pageSetupDialogData)
  {
    delete m_pageSetupDialogData;
    m_pageSetupDialogData = NULL;
  }
  sm_docManager = (ewDocManager*) NULL;
}

// SPR 142131 2012-04-23 MEM Added so that we can close a document if
// it matches the BaseSymbol. This is needed for when we get a delete
// of an object that we are showing in the editor. Mainly, this happens
// when you delete items in the FlowTool.
// This assumes that only one view will ever have a BaseSymbol
// bool ewDocManager::CloseDocument(BaseSymbol* bs)
// 146032 MEM 04-15-2013 renamed because I want it CLEAR that the bs is dead. Don't talk to it!
bool ewDocManager::QuitDocument(BaseSymbol* bs)
{
  if(bs)
  {
    wxList docList;
    GetDocumentManager()->GetOpenObjectDocuments(docList);

    wxList::compatibility_iterator docNode = docList.GetFirst();
    while (docNode)
    {
      ewDocument *currentDoc = (ewDocument *)docNode->GetData();
      if(currentDoc && currentDoc->GettemplateType() == ewDOCVIEW_OBJECT)
      {
        if(currentDoc->SupportsBaseSymbol(bs))
        {
        currentDoc->QuitObject();// 146032 MEM sets the base symbol to NULL - DON'T delete, DON'T unregister. our pointer is dead!
          GetDocumentManager()->CloseDocument(currentDoc, true);
          return true;
        }
      }
      docNode = docNode->GetNext();
    }
  }
  return false;
}

// SPR 142131 2012-04-23 MEM Added so that we can close a document if
// it matches the BaseSymbol. This is needed for when we get a delete
// of an object that we are showing in the editor. Mainly, this happens
// when you delete items in the FlowTool.
// This assumes that only one view will ever have a BaseSymbol
// bool ewDocManager::CloseDocument(BaseSymbol* bs)
// 146032 MEM 04-15-2013 renamed because I want it CLEAR that the bs is dead. Don't talk to it!
bool ewDocManager::QuitDocuments()
{
  wxList docList;
  GetDocumentManager()->GetOpenObjectDocuments(docList);

  wxList::compatibility_iterator docNode = docList.GetFirst();
  while (docNode)
  {
    ewDocument *currentDoc = (ewDocument *)docNode->GetData();
    if(currentDoc && !currentDoc->ValidBaseSymbol(true))
    {
      currentDoc->QuitObject();// 146032 MEM sets the base symbol to NULL - DON'T delete, DON'T unregister. our pointer is dead!
      GetDocumentManager()->CloseDocument(currentDoc, true);
    }
    docNode = docNode->GetNext();
  }

  // now check file docs
  docList.Clear();
  GetDocumentManager()->GetOpenFileDocuments(docList);
  docNode = docList.GetFirst();
  while (docNode)
  {
    ewDocument *currentDoc = (ewDocument *)docNode->GetData();
    if(currentDoc && !currentDoc->ShouldIBeOpen())
      GetDocumentManager()->CloseDocument(currentDoc, true);
    docNode = docNode->GetNext();
  }

  // now check service docs
  docList.Clear();
  GetDocumentManager()->GetOpenServiceDocuments(docList);
  docNode = docList.GetFirst();
  while (docNode)
  {
    ewDocument *currentDoc = (ewDocument *)docNode->GetData();
    if(currentDoc && !currentDoc->ShouldIBeOpen())
      GetDocumentManager()->CloseDocument(currentDoc, true);
    docNode = docNode->GetNext();
  }
  return false;
}
// closes the specified document
bool ewDocManager::CloseDocument(ewDocument* doc, bool force)
{
  if ( doc == NULL ) return false; // no doc to close...? VG

  if (GetEwdvDebug() & EWDV_DEBUG_03 ) 
    fprintf ( stderr, "ewDocManager::CloseDocument(0x%tX,%d)\n",  (uintptr_t)doc, (int) force);

  if (doc->Close() || force)
    {
      // 129380 2010-06-21 MEM ALWAYS nulling out the current view. This causes the
      // notebook handlers to properly determine the active page (if there is one)
      // NOTE: This was to fix a bug I found while working on 129380 NOT something related to it.
      m_currentView = NULL;

      // Implicitly deletes the document when
      // the last view is deleted
      doc->DeleteAllViews();
      //fprintf ( stderr, "ewDocManager::CloseDocument(0x%X,%d) post DeleteAllViews() 0x%X \n",  doc, (int) force, doc);

      delete doc;
      
      // normally the document would be implicitly deleted when the document is deleted
      if (m_docs.Member(doc))
        m_docs.DeleteObject(doc); // deletes doc entry in m_docs list;

      if (GetEwdvDebug() & EWDV_DEBUG_03 ) 
        fprintf ( stderr, "ewDocManager::CloseDocument() post DeleteObject 0x%tX == true\n", (uintptr_t)doc );

      // 129380 2010-06-21 MEM The following 2 lines were removed because they were no longer needed.
      // when we close the document, the notebooks will be notified to change the page as necessary.
      // At that point, the menus and toolbars are calculated. Because I am now ALWAYS nulling the
      // current view, the following 2 functions are completely wasted.
     // UpdateMenu();
      //UpdateToolbars();
      return true;
    }
  //fprintf ( stderr, "ewDocManager::CloseDocument() false \n" );
  return false;
}

void ewDocManager::GetOpenServiceDocuments(wxList& docList)
{
  wxList::compatibility_iterator docNode = m_docs.GetFirst();
  while (docNode)
  {
    ewDocument *currentDoc = (ewDocument *)docNode->GetData();
    if(currentDoc && currentDoc->GettemplateType() == ewDOCVIEW_SERVICE)
    {
      docList.Append(currentDoc);
    }
    docNode = docNode->GetNext();
  }
}

void ewDocManager::GetOpenFileDocuments(wxList& docList)
{
  wxList::compatibility_iterator docNode = m_docs.GetFirst();
  while (docNode)
  {
    ewDocument *currentDoc = (ewDocument *)docNode->GetData();
    if(currentDoc && currentDoc->GettemplateType() == ewDOCVIEW_FILE)
    {
      docList.Append(currentDoc);
    }
    docNode = docNode->GetNext();
  }
}     

void ewDocManager::GetOpenObjectDocuments(wxList& docList)
{
  wxList::compatibility_iterator docNode = m_docs.GetFirst();
  while (docNode)
  {
    ewDocument *currentDoc = (ewDocument *)docNode->GetData();
    if(currentDoc && currentDoc->GettemplateType() == ewDOCVIEW_OBJECT)
    {
      docList.Append(currentDoc);
    }
    docNode = docNode->GetNext();
  }
}  


bool ewDocManager::CloseDocuments(bool force)
{
  wxList::compatibility_iterator node = m_docs.GetFirst();
  while (node)
    {
      ewDocument *doc = (ewDocument *)node->GetData();

      // MEM 2009-10-27 125663 CloseDocument removes the docs from
      // m_docs so next doesn't really work well. Just keep
      // calling GetFirst.
      if (!CloseDocument(doc, force))
        return false;

      // This assumes that documents are not connected in
      // any way, i.e. deleting one document does NOT
      // delete another.
      node = m_docs.GetFirst();
    }
  return true;
}

bool ewDocManager::Clear(bool force)
{
  if (!CloseDocuments(force))
    return false;

  m_currentView = NULL;

  wxList::compatibility_iterator node = m_templates.GetFirst();
  while (node)
    {
      ewDocTemplate *templ = (ewDocTemplate*) node->GetData();
      wxList::compatibility_iterator next = node->GetNext();
      delete templ;
      node = next;
    }
  return true;
}

bool ewDocManager::Initialize()
{
  m_open_doc_histories.Add(OnCreateFileHistory(wxT("AppLibObj"))); // app libs
  m_open_doc_histories.Add(OnCreateFileHistory(wxT("File"))); // source files
  m_open_doc_histories.Add(OnCreateFileHistory(wxT("FuncCallObj"))); // func calls
  m_open_doc_histories.Add(OnCreateFileHistory(wxT("TestObj"))); // tests
  m_open_doc_histories.Add(OnCreateFileHistory(wxT("LimitTable"))); // LimitTable
  m_open_doc_histories.Add(OnCreateFileHistory(wxT("ConcurrentObj"))); // concurrent Test
  m_open_doc_histories.Add(OnCreateFileHistory(wxT("DEVICE_SETUPObj"))); // Not sure this does anything as the strings don't match anything...

  m_commandProcessor = OnCreateCommandProcessor();

  m_printData = new wxPrintData;
  m_pageSetupDialogData = new wxPageSetupDialogData;
  m_pageSetupDialogData->SetMarginTopLeft (wxPoint(10,10));     // init margins to half a centimeter
  m_pageSetupDialogData->SetMarginBottomRight (wxPoint(10,10));
  return true;
}

ewDocHistory *ewDocManager::OnCreateFileHistory(const wxString& configString)
{
  ewDocHistory *fileHistory = new ewDocHistory;
  fileHistory->SetConfigString(configString);
  return fileHistory;
}

//119334 create the command processor 
ewCommandProcessor *ewDocManager::OnCreateCommandProcessor() 
{
  return new ewCommandProcessor;
}


void ewDocManager::OnFileClose(wxCommandEvent& WXUNUSED(event))
{
  ewDocument *doc = GetCurrentDocument();

  if (GetEwdvDebug() & EWDV_DEBUG_03 ) 
    fprintf ( stderr, "%s:%d ewDocManager::OnFileClose() doc = 0x%tX\n",
	      __FILE__, __LINE__, (uintptr_t)doc );

  if (!doc)
    return;

  CloseDocument ( doc, false ); // use existing API, genuises!

  // so we'll comment this code out.
  //   if (doc->Close())
  //     {
  //       doc->DeleteAllViews();
  //       if (m_docs.Member(doc))
  // 	delete doc;
  //     }
}

void ewDocManager::OnFileCloseAll(wxCommandEvent& WXUNUSED(event))
{
  CloseDocuments(false);
}
#ifdef UNUSED_IDE_LIB_CODE
void ewDocManager::OnLimitTableOpen(wxCommandEvent& WXUNUSED(event))
{
	wxMessageBox("Not Yet Implemented");
	/// if (GetEwdvDebug() & EWDV_DEBUG_03 ) 
    ///fprintf ( stderr, "%s:%d ewDocManager::OnLimitTableOpen() \n",
	///      __FILE__, __LINE__  );
	///if ( !CreateDocument( wxEmptyString, NULL, 0) )
    ///{
    ///  OnOpenFileFailure();
    ///}
}
#endif // UNUSED_IDE_LIB_CODE
#ifdef UNUSED_IDE_LIB_CODE
void ewDocManager::OnLimitTableNew(wxCommandEvent& WXUNUSED(event))
{
	wxMessageBox("Not Yet Implemented");
	/// if (GetEwdvDebug() & EWDV_DEBUG_03 ) 
    ///fprintf ( stderr, "%s:%d ewDocManager::OnLimitTableNew() \n",
    ///	      __FILE__, __LINE__  );
    ///CreateDocument( wxEmptyString, NULL, wxDOC_NEW );
}
#endif // UNUSED_IDE_LIB_CODE
void ewDocManager::OnFileNew(wxCommandEvent& WXUNUSED(event))
{
  if (GetEwdvDebug() & EWDV_DEBUG_03 ) 
    fprintf ( stderr, "%s:%d ewDocManager::OnFileNew() \n",
	      __FILE__, __LINE__  );
  CreateDocument( wxEmptyString, NULL, wxDOC_NEW );
}

void ewDocManager::OnFileOpen(wxCommandEvent& WXUNUSED(event))
{
  if (GetEwdvDebug() & EWDV_DEBUG_03 ) 
    fprintf ( stderr, "%s:%d ewDocManager::OnFileOpen() \n",
	      __FILE__, __LINE__  );
  if ( !CreateDocument( wxEmptyString, NULL, 0) )
    {
      OnOpenFileFailure();
    }
}

void ewDocManager::OnObjectNew(wxCommandEvent& WXUNUSED(event))
{
  if (GetEwdvDebug() & EWDV_DEBUG_03 ) 
    fprintf ( stderr, "%s:%d ewDocManager::OnObjectNew() \n",
	      __FILE__, __LINE__  );
  CreateObject ( wxEmptyString, NULL, wxDOC_NEW, ewOS_UNKNOWN ); // we dont know what kind, be sure to ask.
}

void ewDocManager::OnObjectOpen(wxCommandEvent& WXUNUSED(event))
{
  if (GetEwdvDebug() & EWDV_DEBUG_03 ) 
    fprintf ( stderr, "%s:%d ewDocManager::OnObjectOpen() \n",
	      __FILE__, __LINE__  );
  if ( !CreateObject( wxEmptyString, NULL, 0) ) // wxDOC_SILENT ) )
    {
      OnOpenFileFailure();
    }
}

void ewDocManager::OnFileRevert(wxCommandEvent& WXUNUSED(event))
{
  ewDocument *doc = GetCurrentDocument();
  if (GetEwdvDebug() & EWDV_DEBUG_03 ) 
    fprintf ( stderr, "%s:%d ewDocManager::OnFileRevert() doc = %p\n",
	      __FILE__, __LINE__, doc );
  if (!doc)
    return;

  doc->Revert();
}

void ewDocManager::OnFileSave(wxCommandEvent& WXUNUSED(event))
{
  ewDocument *doc = GetCurrentDocument();
  if (GetEwdvDebug() & EWDV_DEBUG_03 ) 
    fprintf ( stderr, "%s:%d ewDocManager::OnFileSave() doc = %p\n",
	      __FILE__, __LINE__, doc );
  if (!doc)
    return;
  doc->Save();
}

void ewDocManager::OnFileSaveAs(wxCommandEvent& WXUNUSED(event))
{
  ewDocument *doc = GetCurrentDocument();
  if (GetEwdvDebug() & EWDV_DEBUG_03 ) 
    fprintf ( stderr, "%s:%d ewDocManager::OnFileSaveAs() doc = 0x%tX\n",
	      __FILE__, __LINE__, (uintptr_t)doc );
  if (!doc)
    return;
  doc->SaveAs();
}

void ewDocManager::OnFileExport(wxCommandEvent& WXUNUSED(event))
{
  ewDocument *doc = GetCurrentDocument();
  if (GetEwdvDebug() & EWDV_DEBUG_03 ) 
    fprintf ( stderr, "%s:%d ewDocManager::OnFileExport() doc = %p\n",
	      __FILE__, __LINE__, doc );
  if (!doc)
    return;
  doc->Export();
}


void ewDocManager::OnFind( wxFindDialogEvent &event)
{
  if (GetEwdvDebug() & EWDV_DEBUG_03 ) 
    fprintf ( stderr, "ewDocManager::OnFind() type=%d, flags=%d, id=%d, skipped=%d\n",
	      event.GetEventType(), event.GetFlags(), event.GetId(), event.GetSkipped() );

  ewView *view = GetCurrentView(); // if there is no view, there is no
  if (!view) return;               // point, and this command will run away.
  
  ProcessEvent(event); // push it down into the current view
}


void ewDocManager::OnPrint(wxCommandEvent& WXUNUSED(event))
{

  ewView *view = GetCurrentView();
  if (!view)
    return;

  wxPrintout *printout = view->OnCreatePrintout();
  if (printout)
    {
      wxPrintDialogData printDialogData(* m_printData);
      wxPrinter printer(& printDialogData);
      printer.Print(view->GetWindow(), printout, true);

      delete printout;
    }
}

void ewDocManager::OnPreview(wxCommandEvent& WXUNUSED(event))
{
  ewView *view = GetCurrentView();
  if (!view)
    return;

  wxPrintout *printout = view->OnCreatePrintout();
  if (printout)
    {
      // Pass two printout objects: for preview, and possible printing.
      wxPrintPreviewBase *preview = new wxPrintPreview(printout, view->OnCreatePrintout());
      if ( !preview->Ok() )
        {
	  delete preview;
	  wxMessageBox( _("Sorry, print preview needs a printer to be installed.") );
	  return;
        }

      wxPreviewFrame *frame = new wxPreviewFrame(preview, (wxFrame *)wxTheApp->GetTopWindow(), _("Print Preview"));
      frame->Centre(wxBOTH);
      frame->Initialize();
      frame->Show(true);
    }
}

void ewDocManager::OnPageSetup(wxCommandEvent& WXUNUSED(event))
{
    (*m_pageSetupDialogData) = *m_printData;

    wxPageSetupDialog pageSetupDialog(evFindSuitableParent(), m_pageSetupDialogData);
    pageSetupDialog.ShowModal();

    (*m_printData) = pageSetupDialog.GetPageSetupDialogData().GetPrintData();
    (*m_pageSetupDialogData) = pageSetupDialog.GetPageSetupDialogData();
}

void ewDocManager::OnUndo(wxCommandEvent& event)
{
  if (GetEwdvDebug() & EWDV_DEBUG_03 ) 
    fprintf ( stderr, "%s:%d ewDocManager::OnUndo() processor = %p\n",
	      __FILE__, __LINE__, GetCommandProcessor()  );

  if ( GetCommandProcessor()) //let the global command processer do it
    {
      GetCommandProcessor()->Undo();
    }
  else 
    {
      ProcessEvent(event); // push it down into the current view
    }
  
  event.Skip();
}

void ewDocManager::OnRedo(wxCommandEvent& event)
{
  if (GetEwdvDebug() & EWDV_DEBUG_03 ) 
    fprintf ( stderr, "%s:%d ewDocManager::OnRedo() processor = %p\n",
	      __FILE__, __LINE__, GetCommandProcessor() );
  
  if ( GetCommandProcessor()) // let the editor command processer do it
    {
      GetCommandProcessor()->Redo();
    }
  else 
    {
      ProcessEvent(event); // push it down into the current view
    }
  event.Skip();
}

// Handlers for UI update commands
void ewDocManager::OnUpdateFileOpen(wxUpdateUIEvent& event)
{
  event.Enable( true );
}

void ewDocManager::OnUpdateFileClose(wxUpdateUIEvent& event)
{
  ewDocument *doc = GetCurrentDocument();
  event.Enable( (doc != (ewDocument*) NULL) );
}

void ewDocManager::OnUpdateFileRevert(wxUpdateUIEvent& event)
{
  ewDocument *doc = GetCurrentDocument();
  event.Enable( (doc != (ewDocument*) NULL) );
}

void ewDocManager::OnUpdateFileNew(wxUpdateUIEvent& event)
{
  event.Enable( true );
}

void ewDocManager::OnUpdateFileSave(wxUpdateUIEvent& event)
{
  ewDocument *doc = GetCurrentDocument();
  event.Enable( doc && doc->IsModified() );
}

void ewDocManager::OnUpdateFileSaveAs(wxUpdateUIEvent& event)
{
  ewDocument *doc = GetCurrentDocument();
  event.Enable( (doc != (ewDocument*) NULL) );
}

void ewDocManager::OnUpdateFind(wxUpdateUIEvent& event)
{
  ewView *view = GetCurrentView();
  event.Enable( (view != (ewView*) NULL) );
}

void ewDocManager::OnUpdateUndo(wxUpdateUIEvent& event)
{
  if (!GetCommandProcessor())
    event.Skip();
  else
    {
      event.Enable( GetCommandProcessor()->CanUndo() );
      GetCommandProcessor()->SetMenuStrings();
    }
}

void ewDocManager::OnUpdateRedo(wxUpdateUIEvent& event)
{
  if (!GetCommandProcessor())
    event.Skip();
  else
    {
      event.Enable( GetCommandProcessor()->CanRedo() );
      GetCommandProcessor()->SetMenuStrings();
    }
}

void ewDocManager::OnUpdatePrint(wxUpdateUIEvent& event)
{
  ewDocument *doc = GetCurrentDocument();
  event.Enable( (doc != (ewDocument*) NULL) );
}

void ewDocManager::OnUpdatePreview(wxUpdateUIEvent& event)
{
  ewDocument *doc = GetCurrentDocument();
  event.Enable( (doc != (ewDocument*) NULL) );
}

void ewDocManager::OnUpdatePrintSetup(wxUpdateUIEvent& event)
{
  ewDocument *doc = GetCurrentDocument();
  event.Enable( (doc != (ewDocument*) NULL) );
}

/** GetCurrentView() uses the the m_currentView to determine
    the current view, which should be set cooperatively by
    the Aui control. If m_currentView is NULL, and there
    is 1 view, it will return that view, otherwise it will
    return NULL. The current view is set in ActivateView().

    @return returns the currently active view or  NULL
*/
ewView *ewDocManager::GetCurrentView() const
{
  if (m_currentView)
    {
      if (GetEwdvDebug() & EWDV_DEBUG_02 ) 
	fprintf ( stderr, "%s:%d ewDocManager::GetCurrentView() = %p\n",
		  __FILE__, __LINE__, m_currentView );
      return m_currentView;
    }
  if (m_docs.GetCount() == 1)
    {
      ewDocument* doc = (ewDocument*) m_docs.GetFirst()->GetData();
      if (GetEwdvDebug() & EWDV_DEBUG_02 ) 
	fprintf ( stderr, "%s:%d ewDocManager::GetCurrentView() = using only view %p\n",
		  __FILE__, __LINE__, doc->GetFirstView() );
      return doc->GetFirstView();
    }
  
  if (GetEwdvDebug() & EWDV_DEBUG_02 ) 
    fprintf ( stderr, "%s:%d ewDocManager::GetCurrentView() = no current view\n",
	      __FILE__, __LINE__ );
  
  return (ewView *) NULL;
}

// Extend event processing to search the view's event table
bool ewDocManager::ProcessEvent(wxEvent& event)
{
  ewView* view = GetCurrentView();
  if (GetEwdvDebug() & EWDV_DEBUG_03 ) 
    fprintf ( stderr, "%s:%d  ProcessEvent(id=%d)  view= %p\n",
	      __FILE__, __LINE__ , event.GetId(), view );
  if (view)
    {
      if (view->ProcessEvent(event))
        return true;
    }

  view = UnisonGetWorkspaceView(EDITOR_WORKSPACE);
  if(view)
  {
    if(view->ProcessEvent(event))
    {
      return true;
    }
  }

  view = UnisonGetWorkspaceView(IMMEDIATE_WORKSPACE);
  if(view)
  {
    if(view->ProcessEvent(event))
    {
      return true;
    }
  }
  return wxEvtHandler::ProcessEvent(event);
}

bool ewDocManager::namesMatch(const wxString& f1, const wxString& f2)
{
    // if these are files then the stat will return 0 and we check the st_ino
    if (!f1.IsEmpty() && !f2.IsEmpty())
    {
        struct stat s1;
        struct stat s2;

        if (stat(f1.c_str(), &s1) == 0 && stat(f2.c_str(), &s2) == 0)
            return s1.st_ino == s2.st_ino;

        // one or both are not files so just do a string compare
        return f1.Cmp(f2) == 0;
    }
    return false;
}

/** Creates a new document in a manner determined by the flags parameter, which can be:
    - wxDOC_NEW Creates a fresh document. 
    - wxDOC_SILENT Silently loads the given document file.

    If wxDOC_NEW is present, a new document will be created and returned,
    possibly after asking the user for a template to use if there is more 
    than one document template. If wxDOC_SILENT is present, a new document
    will be created and the given file loaded into it. If neither of these
    flags is present, the user will be presented with a file selector for 
    the file to load, and the template to use will be determined by the 
    extension (Windows) or by popping up a template choice list (other platforms).
    If the maximum number of documents has been reached, this function will 
    delete the oldest currently loaded document before creating a new one.
    @param path is the document of interest
    @param flags can be wxDOC_NEW or wxDOC_SILENT, the entire set of flags is :
    - wxDOC_SDI
    - wxDOC_MDI
*   - wxDOC_NEW -- single open only
*   - wxDOC_SILENT -- single open only
    - wxDEFAULT_DOCMAN_FLAGS  ( wxDOC_SDI )
    @param userflags is a way to send a line number thru the framework or other
    view specific integer value.
    @return returns an ewDocument, or NULL if it cant figure it out.
*/
bool ewDocManager::CreateDocument(const wxString& path,  const ewContext *context, signed int flags, signed int userflags )
{
  if(GetEwdvDebug() & EWDV_DEBUG_03 )
    fprintf ( stderr," ewDocManager::CreateDocument(%s,%d,%d)\n", path.c_str(), flags, userflags );

  /* Build array of non-service templates   */
  ewDocTemplate **templates = new ewDocTemplate *[m_templates.GetCount()];
  int nn = 0;
  size_t ii = 0;

  for( ii = 0; ii < m_templates.GetCount(); ii++)
  {
    ewDocTemplate *temp = (ewDocTemplate *)(m_templates.Item(ii)->GetData());
    if(temp->IsVisible() ) // && temp->IsWritable() ) // services are non-visible.
    {
      templates[nn] = temp;
      nn ++;
    }
  }
  if(nn == 0)
  {
    delete[] templates;
    return(ewDocument *) NULL;
  }

  ewDocument* docToClose = NULL;

  // If we've reached the max number of docs, close the first one.
  if( (int)GetDocuments().GetCount() >= m_maxDocsOpen )
  {
    ewDocument *doc = (ewDocument *)GetDocuments().GetFirst()->GetData();
    docToClose = doc;
  }

  //////////////////////////////////////////////////////////////////////////////
  //                      Create a new document 
  //////////////////////////////////////////////////////////////////////////////

  // New document: user chooses a template, unless there's only one.
  // its got 4 templates and its only showing 2.... is the problem upstream???
  if(flags & wxDOC_NEW)
  {
    if(GetEwdvDebug() & EWDV_DEBUG_03 )
      fprintf ( stderr," ewDocManager::CreateDocument(%s,%d,%d) wxDOC_NEW %d templates\n",
                path.c_str(), flags, userflags, nn );

    ////////////////////////// only 1 so just do it /////////////////////////
    if(nn == 1) 
    {
      if(docToClose)
      {
        if(!CloseDocument(docToClose, false))
        {
          delete[] templates;
          return(false);
        }
      }

      ewDocTemplate *temp = templates[0];
      delete[] templates;
      ewDocument *newDoc = temp->CreateDocument(path, context, userflags);

      if(newDoc)
      {
        newDoc->SetDocumentName(temp->GetDocumentName());
        newDoc->SetDocumentTemplate(temp);
        if(!newDoc->OnNewDocument() )
        {
          // Document is implicitly deleted by DeleteAllViews
          newDoc->DeleteAllViews();
          return(false);
        }
      }
      return(true);
    }  // end only one template type -- this wont ever be ewDocView

    ////////////////////////// there are more templates to choose from. User must pick one /////////////////////////
    ewDocTemplate *temp = SelectDocumentType(templates, nn);
    delete[] templates;
    if(temp)
    {
      if(docToClose)
      {
        if(!CloseDocument(docToClose, false))
        {
          return false;
        }
      }

      ewDocument *newDoc = temp->CreateDocument(path, context, userflags);
      if(newDoc)
      {
        newDoc->SetDocumentName(temp->GetDocumentName());
        newDoc->SetDocumentTemplate(temp);
        if(!newDoc->OnNewDocument() )
        {
          // Document is implicitly deleted by DeleteAllViews
          newDoc->DeleteAllViews();
          return false;
        }
      }
      return true;
    }
    else
      return false;
  }

  //////////////////////////////////////////////////////////////////////////////
  //                      Open an existing document 
  //////////////////////////////////////////////////////////////////////////////
  // Existing document
  wxArrayInt tmpltIndices;
  wxArrayString pathArray;
  pathArray.Add(path);

  wxString path2 = path;

  // this means just open it. There is no confering with the user
  if(flags & wxDOC_SILENT)
  {
    if(GetEwdvDebug() & EWDV_DEBUG_03 )
      fprintf ( stderr," ewDocManager::CreateDocument(%s,%d,%d) wxDOC_SILENT \n",
                path.c_str(), flags, userflags  );

    int temp = FindTemplateForName(path2);  // how does it handle wildcard or no extension ??? VG
    if(temp == wxNOT_FOUND)
    {
      // Since we do not add files with non-default extensions to the FileHistory this
      // can only happen if the application changes the allowed templates in runtime.
      (void)wxMessageBox(_("Sorry, the format for this file is unknown."),
                         _("Open File"),
                         wxOK | wxICON_EXCLAMATION, evFindSuitableParent());
    }
    tmpltIndices.Add(temp);
  }
  else
  { // perform  wxDOC_LOAD actions 
    if(GetEwdvDebug() & EWDV_DEBUG_03 )
      fprintf ( stderr," ewDocManager::CreateDocument(%s,%d,%d) wxDOC_LOAD \n",
                path.c_str(), flags, userflags  );

    // SelectDocumentPath brings up a filefinder for files, and an object
    // finder for objects (userflags is the object type) and nothing for services.
    tmpltIndices = SelectDocumentPath(templates, nn, pathArray, userflags);
  }

  int num_opened = 0;
  // the number of selected templates must match the number of paths
  if(!pathArray.IsEmpty() && tmpltIndices.GetCount() == pathArray.GetCount())
  {
    int numSelected = pathArray.GetCount();
    for(int arrayIndex = 0; arrayIndex < numSelected; arrayIndex++)
    {
      int templateIndex = tmpltIndices[arrayIndex];
      ewDocTemplate *temp = templates[templateIndex];
      if(temp)
      {
        /// TODO: We need a better way to control how many documents are open than to silently close one. The user
        /// should be told to either do it or ok it first.
#if 0
        if(docToClose)
        {
          if(!CloseDocument(docToClose, false))
          {
            return false;
          }
          docToClose = false; // added this b/c when we're not commented out any more, we'll still be in a loop
        }
#endif
        // see if this file is already open 

        /** @bug there is a bug in this section, that brings up a new
        *   file of the same name as an existing file, usally from a
        *   compiliation error double click on a filename.
        */
        bool found = false;
        wxString currentPath = pathArray[arrayIndex];
        for(int docIndex = 0; docIndex < GetDocuments().GetCount() && !found; ++docIndex)
        {
          ewDocument* currentDoc = (ewDocument*)(GetDocuments().Item(docIndex)->GetData());
          if(namesMatch(currentPath,currentDoc->GetFilename()))
          {
	    if(GetEwdvDebug() & EWDV_DEBUG_03 )
	      fprintf ( stderr," ewDocManager::CreateDocument(%s,%d,%d) file already opened, context = %s\n",
			path.c_str(), flags, userflags, 
			context? ( context->GetString()?context->GetString() : "EMPTY") : "NULL" );
	    currentDoc->SetContext(context); // 125883 also forward the context info,
	                                     // needed for files seeking function names
            currentDoc->OnUserFlags(userflags);  // user flags can be doc specific
             //file already open. Just activate it and return
            if(currentDoc->GetFirstView())
            {
              currentDoc->GetFirstView()->OnUserFlags(userflags); // scroll to line
              ActivateView(currentDoc->GetFirstView(), true);
              if(currentDoc->GetDocumentWindow())
                currentDoc->GetDocumentWindow()->SetFocus();  ///@bug this aint gonna work!
              found = true;
              num_opened++;
              break;
            }
          }
        }
        // don't open it if its already open
        if(found)
        {
          found = false;
          continue; // go to the next document path
        }

        ewDocument *newDoc = temp->CreateDocument(pathArray[arrayIndex], context, userflags);
        if(newDoc)
        {
          newDoc->SetDocumentName(temp->GetDocumentName());
          newDoc->SetDocumentTemplate(temp);
          if(!newDoc->OnOpenDocument(pathArray[arrayIndex]))
          {
            newDoc->DeleteAllViews();
            // delete newDoc; // Implicitly deleted by DeleteAllViews
            return false;
          }
          else
          { // add in scroll to line
            if( newDoc->GetFirstView() )
            {
              newDoc->GetFirstView()->OnUserFlags(userflags);  
            }
          }
          // A file that doesn't use the default extension of its document
          // template cannot be opened via the FileHistory, so we do not
          // add it.
          if(temp->FileMatchesTemplate(pathArray[arrayIndex]))
          {
            // fprintf ( stderr," ewDocManager::CreateDocument(%s,%d) filehistory %s\n",
            //   path.c_str(), flags, path2.c_str() );
            AddFileToHistory(temp->GetHistoryId(), pathArray[arrayIndex]);
          }
        }
        num_opened++;
      }
    
    }
  }
  delete[] templates;

  return num_opened != 0;
}

/** Creates a new service in a manner determined by the flags 
    parameter, which can be:

    - wxDOC_NEW Creates a fresh service. 
    - wxDOC_SILENT Silently loads the given service, may use an existing service.

    If wxDOC_NEW is present, a new document will be created and returned,
    possibly after asking the user for a template to use if there is more 
    than one document template. If wxDOC_SILENT is present, a new document
    will be created and the given file loaded into it. If neither of these
    flags is present, the user will be presented with a file selector for 
    the file to load, and the template to use will be determined by the 
    extension (Windows) or by popping up a template choice list (other platforms).
    If the maximum number of documents has been reached, this function will 
    delete the oldest currently loaded document before creating a new one.
    @param servicename is the document of interest
    @param flags can be wxDOC_NEW or wxDOC_SILENT, the entire set of flags is :
    - wxDOC_SDI
    - wxDOC_MDI
    - wxDOC_NEW
    - wxDOC_SILENT
    - wxDEFAULT_DOCMAN_FLAGS  ( wxDOC_SDI )
    @param userflags is an additional service dependent argument.
    @return returns an ewDocument, or NULL if it cant figure it out.
*/
ewDocument *ewDocManager::CreateService(const wxString& servicename, signed int flags, signed int userflags )
{
  if (GetEwdvDebug() & EWDV_DEBUG_05 ) 
    fprintf ( stderr,"ewDocManager::CreateService(%s,%d, %d)\n", servicename.c_str(), flags, userflags );
  ewDocTemplate **templates = new ewDocTemplate *[m_templates.GetCount()];
  int nn = 0;
  size_t ii = 0;
  for ( ii = 0; ii < m_templates.GetCount(); ii++) // only collect the service templates
    {
      ewDocTemplate *temp = (ewDocTemplate *)(m_templates.Item(ii)->GetData());
      if (temp->GettemplateType() == ewDOCVIEW_SERVICE )
        {
	  if (GetEwdvDebug() & EWDV_DEBUG_05 ) 
	    fprintf ( stderr, "ewDocManager::CreateService(%s,%d) vis template[%d] = %s\n",
		      servicename.c_str(), flags,  nn, temp->GetDescription().c_str() ); 
	  templates[nn] = temp;
	  nn ++;
        }
    }
  if (nn == 0)  // no templates for ewDOCVIEW_SERVICE, bail
    {
      delete[] templates;
      return (ewDocument *) NULL;
    }

  // we'll assign something to this pointer if we need to close a doc
  ewDocument* docToClose = NULL;

  // If we've reached the max number of docs, close the first one.
  if ( (int)GetDocuments().GetCount() >= m_maxDocsOpen )
    {
      ewDocument *doc = (ewDocument *)GetDocuments().GetFirst()->GetData();
      docToClose = doc;
    }

  // New document: user chooses a template, unless there's only one.
  if (flags & wxDOC_NEW)
    {
      if (GetEwdvDebug() & EWDV_DEBUG_05 ) 
	fprintf ( stderr,"ewDocManager::CreateService(%s,%d, %d) wxDOC_NEW \n",
		  servicename.c_str(), flags, userflags );
      if (nn == 1) // only one template, just do it.
	{
	  if (docToClose)  // we have to close this thing, there are too many open.
	    {
	      if (!CloseDocument(docToClose, false))
		{
		  delete[] templates;
		  return NULL;
		}
	    }
	  ewDocTemplate *temp = templates[0];
	  delete[] templates; 
	  ewDocument *newDoc = temp->CreateDocument(servicename, NULL, userflags);
	  if (newDoc)
	    {
	      newDoc->SetDocumentName(temp->GetDocumentName());
	      newDoc->SetDocumentTemplate(temp);
	      if (!newDoc->OnNewDocument() )
		{
		  // Document is implicitly deleted by DeleteAllViews
		  newDoc->DeleteAllViews();
		  return NULL;
		}
	    }
	  return newDoc;
	}  // end only one template type -- this wont ever be ewDocView

      ewDocTemplate *temp = SelectDocumentType(templates, nn);
      delete[] templates;
      if (temp)
	{
	  if (docToClose)
	    {
	      if (!CloseDocument(docToClose, false))
		{
		  return NULL;
		}
	    }
	
	  ewDocument *newDoc = temp->CreateDocument(servicename, NULL, userflags);
	  if (newDoc)
	    {
	      if (GetEwdvDebug() & EWDV_DEBUG_05 ) 
		fprintf ( stderr,"ewDocManager::CreateService(%s,%d, %d) wxDOC_NEW newdoc\n",
			  servicename.c_str(), flags, userflags );
 	      newDoc->SetDocumentName(temp->GetDocumentName());
	      newDoc->SetDocumentTemplate(temp);
	      if (!newDoc->OnNewDocument() )
		{
		  // Document is implicitly deleted by DeleteAllViews
		  newDoc->DeleteAllViews();
		  return NULL;
		}
	    }
	  return newDoc;
	}
      else
	return (ewDocument *) NULL;
    } // end wxDOC_NEW

  // Existing document
  ewDocTemplate *temp = NULL;
  wxString path2 = servicename;
  if (flags & wxDOC_SILENT)  // go fish for one
    {
      temp = FindTemplateForExt(path2);   //look for the service template 
      if (!temp)
	{
	  (void)wxMessageBox(_("Sorry, this service is unknown."),
			     _("Start Service"),
			     wxOK | wxICON_EXCLAMATION, evFindSuitableParent());
	}
    }
  // dont need this functionality, services are not enumerated
  //   else
  //     temp = SelectDocumentPath(templates, nn, path2, flags);

  if (GetEwdvDebug() & EWDV_DEBUG_05 ) 
    fprintf ( stderr," ewDocManager::CreateService(%s,%d) template selected = %s\n",
	      servicename.c_str(), flags,
	      temp ? temp->GetDescription().c_str() : "NULL"  );
  
  delete[] templates;

  if (temp)
    {
      if (docToClose)
	{
	  if (!CloseDocument(docToClose, false))
	    {
	      return NULL;
	    }
	}
      
      //see if this service is already open
      for (ii = 0; ii < GetDocuments().GetCount(); ++ii)
        {
	  ewDocument* currentDoc = (ewDocument*)(GetDocuments().Item(ii)->GetData());
	  
	  if (GetEwdvDebug() & EWDV_DEBUG_05 ) 
	    fprintf ( stderr," ewDocManager::CreateService(%s,%d) is `%s` a service?\n",
		      // servicename.c_str(), flags, currentDoc->GetFilename().c_str() );
		      servicename.c_str(), flags, currentDoc->GetDocumentName().c_str() );
	  
	  if ( path2.Cmp(currentDoc->GetDocumentName()) == 0
	       && currentDoc->GetDocumentTemplate()->GettemplateType() == ewDOCVIEW_SERVICE )
	    {
	      currentDoc->OnUserFlags( userflags ); // userflags are document (or view) specific
	      // service already exists. Just activate it and return
	      if (currentDoc->GetFirstView())
		{
		  // we dont need to change focus for a service.
		  currentDoc->GetFirstView()->OnUserFlags (userflags);  
		  // ActivateView(currentDoc->GetFirstView(), true);

		  if (GetEwdvDebug() & EWDV_DEBUG_05 ) 
		    fprintf ( stderr," ewDocManager::CreateService(%s,%d) found existing service %s, userflags %d\n",
			      servicename.c_str(), flags, currentDoc->GetFilename().c_str(), userflags );

		  return currentDoc;
		}
	    }
        }
      
      ewDocument *newDoc = temp->CreateDocument(path2, NULL, userflags);
      if (newDoc)
        {
 	  newDoc->SetDocumentName(temp->GetDocumentName());
	  newDoc->SetDocumentTemplate(temp);
	  if (GetEwdvDebug() & EWDV_DEBUG_05 ) 
	    fprintf ( stderr," ewDocManager::CreateService(%s,%d) creating service %s\n",
		      path2.c_str(), flags, temp->GetDocumentName().c_str() );
	  if (!newDoc->OnOpenDocument(path2))
            {
	      if (GetEwdvDebug() & EWDV_DEBUG_05 ) 
		fprintf ( stderr," ewDocManager::CreateService(%s,%d) newDoc->OnOpenDocument(%s) failed\n",
			  path2.c_str(), flags, temp->GetDocumentName().c_str() );
	      newDoc->DeleteAllViews();
	      // delete newDoc; // Implicitly deleted by DeleteAllViews
	      return (ewDocument *) NULL;
            }
	  else  // do userflag preconditions 
	    {
	      newDoc->OnUserFlags( userflags ); // userflags are document (or view) specific
	      if( newDoc->GetFirstView() )
		newDoc->GetFirstView()->OnUserFlags(userflags);  
 	    }
        }
      return newDoc;
    }
  return (ewDocument *) NULL;
}

void ewDocManager::activateDocument(ewDocument * the_document)
{
  UnisonFrame*frame = UnisonGetFrame();
  if(the_document && frame && the_document->GetDocumentWindow())
  {
    wxAuiManager * mgr = frame->GetAuiManager();
    wxWindow * parentWin = the_document->GetDocumentWindow()->GetParent();
    if(parentWin && parentWin->IsKindOf(CLASSINFO(wxAuiNotebook)))
    {
      wxAuiNotebook * nb = (wxAuiNotebook*)parentWin;
      int page = nb->GetPageIndex(the_document->GetDocumentWindow());

      nb->SetSelection(page, true);          
      if (mgr)  
      {
        mgr->ActivatePane(the_document->GetDocumentWindow());
        mgr->Update();
      }
    }
  }
}

/**
 * Check to see if the desired document is already open some where.
 * A match occurs if the name matches and the contents of both
 * documents' contexts are the same.
 * 
 * @param newName    The name of the desired document
 * @param newContext The new context if one is passed in.
 * @param activateIfFound
 *                   If a match is found, should it be activated.
 * @param where      returns the index of the where the document
 *                   was found. If not found, it returns
 *                   wxNOT_FOUND
 * 
 * @return true of document was found, false otherwise
 */
bool ewDocManager::IsOpen(const wxString& newName, const ewContext * newContext, bool activateIfFound, int& where)
{
  where = wxNOT_FOUND;
  for(int docIndex = 0; docIndex < GetDocuments().GetCount(); docIndex++)
  {
    ewDocument* currentDoc = (ewDocument*)(GetDocuments().Item(docIndex)->GetData());

    // first match by the name
    if(newName.Cmp(currentDoc->GetFilename()) == 0)
    {
      // otherwise, we found a match
      if(activateIfFound)
      {
        activateDocument(currentDoc);
      }

      where = docIndex;
      return true;
    }
  }
  return false;
}
/** Creates a new object in a manner determined by the flags 
    parameter, which can be:

    - wxDOC_NEW Creates a fresh object document. Opening it this way, means only a single selection
*   - wxDOC_SILENT Silently loads the given object document, may use an existing
*     object document. Opening it this way, means only a single selection

    If wxDOC_NEW is present, a new document will be created and returned,
    possibly after asking the user for a template to use if there is more 
    than one document template. If wxDOC_SILENT is present, a new document
    will be created and the given file loaded into it. If neither of these
    flags is present, the user will be presented with a file selector for 
    the file to load, and the template to use will be determined by the 
    extension (Windows) or by popping up a template choice list (other platforms).
    If the maximum number of documents has been reached, this function will 
    delete the oldest currently loaded document before creating a new one.
    @param objectname is the name of the object of interest
    @param flags can be wxDOC_NEW or wxDOC_SILENT, while the entire set of flags is :
       wxDOC_SDI,wxDOC_MDI,wxDOC_NEW,wxDOC_SILENT, wxDEFAULT_DOCMAN_FLAGS (wxDOC_SDI)
    @param userflags is an additional object dependent argument, typically the object
    type (ewObjectServiceType) if it is a new object. if it is ewOS_UNKNOWN (0), the
      user will have to select a type.
*   @return returns true if a document was created or reopend, otherwise returns
*           false
*/
bool ewDocManager::CreateObject(const wxString& objectname, const ewContext * context, signed int flags, signed int userflags )
{
  if(GetEwdvDebug() & EWDV_DEBUG_04 )
    fprintf ( stderr," ewDocManager::CreateObject(%s,%d,%d)\n", objectname.c_str(), flags, userflags );

  wxString local_obj_name = objectname;

////////////////////////////////////////////////////////////////////////////////////////////////////////////////
  /////////////////////   build up the template list the called passed in. This is used by /////////////////////
  ////////////////////    the New dialog to present the combo of allowed types             /////////////////////
  //////////////////////////////////////////////////////////////////////////////////////////////////////////////
  wxArrayInt allowedTemplates; // switched from allocated array for memory management purposes
  for(int ii = 0; ii < m_templates.GetCount(); ii++) // only collect the object templates
  {
    ewDocTemplate *temp = (ewDocTemplate *)(m_templates.Item(ii)->GetData());
    if(temp->GettemplateType() == ewDOCVIEW_OBJECT )
    {
      if(GetEwdvDebug() & EWDV_DEBUG_04 )
        fprintf ( stderr, "ewDocManager::CreateObject(%s,%d,%d) found obj template[%d] = %s\n",
                  local_obj_name.c_str(), flags, userflags, ii, temp->GetDescription().c_str() );
      if( userflags == ewOS_UNKNOWN  // do all object template types.
          //or if im a TestDocument template when we are looking for TestDocuments
          || ( userflags == ewOS_OBJTEST && temp->GetDefaultExtension().Cmp("TestGroup") == 0  )  //  143919 2012-08-08 MEM Test templates are named TestGroup
          //or if im a AppLibDocument template when we are looking for AppLibDocuments
          || ( userflags == ewOS_OBJAPPLIB && temp->GetDefaultExtension().Cmp("ApplicationLibrary") == 0 )
          //or if im a ImmediateModeDocument template when we are looking for ImmediateModeDocument
          || ( userflags == ewOS_OBJIMMMODE && temp->GetDefaultExtension().Cmp("ImmediateMode") == 0 )
          //or if im a FuncCallDocument template when we are looking for FuncCallDocuments
          || ( userflags == evOS_OBJFUNCCALL && temp->GetDefaultExtension().Cmp("FunctionCall") == 0 ) 
          //or if im a FuncCallDocument template when we are looking for FuncCallDocuments
           || ( userflags == evOS_OBJWAFERDESCRIPTOR && temp->GetDefaultExtension().Cmp("WaferDescriptor") == 0 ) 
          //or if im a LimitTableDocument template when we are looking for LimitTableDocument
		  || ( userflags == evOS_LIMITTABLE && temp->GetDefaultExtension().Cmp("LimitTable") == 0 ) 
          //or if im a DeviceSetup template when we are looking for DeviceSetupDocument
		      || ( userflags == evOS_OBJDEVICE_SETUP && temp->GetDefaultExtension().Cmp("DeviceSetup") == 0 ) 
          //or if im a CTestDocument template when we are looking for CTestDocuments
          || ( userflags == ewOS_OBJCONCURTEST && temp->GetDefaultExtension().Cmp("ConcurrentTestGroup") == 0 )  //  143919 2012-08-08 MEM Test templates are named TestGroup


          // if more objects are added, they will have to be included here for this service...

        )
      {
        allowedTemplates.Add(ii);
      }
    }
  }

  if(GetEwdvDebug() & EWDV_DEBUG_04 )
    fprintf ( stderr," ewDocManager::CreateObject(%s,%d,%d) num templates=%zd\n",
              local_obj_name.c_str(), flags, userflags, allowedTemplates.GetCount() );

  if( allowedTemplates.IsEmpty() )  // no templates for ewDOCVIEW_OBJECT, bail
  {
    return false;
  }

  // we'll assign something to this pointer if we need to close a doc
  //ewDocument* docToClose = NULL;

  // If we've reached the max number of docs, close the first one.
  if( (int)GetDocuments().GetCount() >= m_maxDocsOpen )
  {
    ewDocument *doc = (ewDocument *)GetDocuments().GetFirst()->GetData();
    //docToClose = doc;
  }

  wxArrayInt tmpltIndices;
  wxArrayString pathArray;

  // New document request : user chooses a template, unless there's only one.
  if( flags & wxDOC_NEW )
  {
    if(GetEwdvDebug() & EWDV_DEBUG_04 )
    { 
      fprintf ( stderr," ewDocManager::CreateObject(%s,%d,%d) wxDOC_NEW nn=%d\n",
                local_obj_name.c_str(), flags, userflags, -1 );
    }

    /// build up the new object dialog with athe allowed template types
    wxArrayString arrytypes;
    for(int tt = 0; tt < allowedTemplates.GetCount(); tt++)
    {
      int tmpIndex = allowedTemplates[tt];
      ewDocTemplate *temp = (ewDocTemplate *)(m_templates.Item(tmpIndex)->GetData());
      if(temp && temp->GettemplateType() == ewDOCVIEW_OBJECT )
      {
        arrytypes.Add(temp->GetDefaultExtension());
      }
    }
    NewObjectDialog dlog(evFindSuitableParent(), wxT("Name:"),wxT("Create a new object"), arrytypes, local_obj_name);
    if(dlog.ShowModal() == wxID_OK)
    {
      // 140515 MEM 2012-02-17 Added this block of code to go out and find the the template for this 
      // object. But NOW, we find it based on the selection string of dlog type. We don't want to do 
      // this based on the object as right after an object creation, some other process steals the 
      // semaphore. So, we can't find out what type of object this is, so we don't know what to open.
      // instead if we support this type of object -- meaning we have a matching template then we'll
      // store a pointer to the object in the derived application so that the browser can open the 
      // proper editor at that time. Otherwise, we drop in the existing code.
      int templateIndex = wxNOT_FOUND;
      wxString typeString = dlog.GetTypeStringSelection();
      if(!typeString.IsEmpty())
      {
        templateIndex = FindTemplateForName(typeString);
        // if this is an object that we have a template for, than simply tell the derived
        // tool to handle this newly created object.
        if(templateIndex != wxNOT_FOUND)
        {
          // The client message handling should open it now that it was created.
          UnisonSetCreatedBaseSymbol(dlog.GetCreateBaseSymbol());
          return true;
        }
      }

      // 140515 MEM 2012-02-17 Mostly original code follows:

      // looks like we need to handle it the old way
      local_obj_name = dlog.GetValue();
      pathArray.Add(local_obj_name);

      templateIndex = FindTemplateForObject(local_obj_name);

      // in the event that we don't have a template, let things work how they have been working.
      tmpltIndices.Add(templateIndex);// look for the object template

      if(GetEwdvDebug() & EWDV_DEBUG_04 )
        fprintf ( stderr," ewDocManager::CreateObject(%s,%d,%d) wxDOC_NEW  local_obj_name=`%s`\n",
                  objectname.c_str(), flags, userflags, local_obj_name.c_str() );
    }
    else
    {
      return false;
    }
  } // end wxDOC_NEW


  // Its not a NEW request, so we must be looking for an existing document
  else if(flags & wxDOC_SILENT)  // We expect this object to be present. if its not, bail
  {
    pathArray.Add(local_obj_name);
    tmpltIndices.Add(FindTemplateForObject(local_obj_name));// look for the object template
    if(GetEwdvDebug() & EWDV_DEBUG_04 )
      fprintf ( stderr," ewDocManager::CreateObject(%s,%d,%d) wxDOC_SILENT  local_obj_name=`%s`\n",
                objectname.c_str(), flags, userflags, local_obj_name.c_str() );
    if(tmpltIndices[0] == wxNOT_FOUND)
    {
      (void)wxMessageBox(_("Sorry, this object type is unknown."),
                         _("Find Object"),
                         wxOK | wxICON_EXCLAMATION, evFindSuitableParent());
      return false;
    }
  }
  else
  { // wxDOC_LOAD 

    // select object has been updated to fill in the pathArray of selected object types. 
    int num_objects = SelectObject(pathArray, true); // (ev objfinder dialog)
    if(GetEwdvDebug() & EWDV_DEBUG_04 )
      fprintf ( stderr," ewDocManager::CreateObject(%s,%d,%d) wxDOC_LOAD  local_obj_name=`%s`\n",
                objectname.c_str(), flags, userflags, local_obj_name.c_str() );

    for(int obj = 0; obj < num_objects; obj++)
    {
      tmpltIndices.Add(FindTemplateForObject(pathArray[obj]));// look for the object template
    }
  }


  int num_opened = 0;
  // the number of selected templates must match the number of paths
  if(!pathArray.IsEmpty() && tmpltIndices.GetCount() == pathArray.GetCount())
  {
    int numSelected = pathArray.GetCount();
    for(int arrayIndex = 0; arrayIndex < numSelected; arrayIndex++)
    {
      int tmpIndex = tmpltIndices[arrayIndex];
      ewDocTemplate *temp = NULL;
      if(tmpIndex >= 0 && tmpIndex < m_templates.GetCount())
      {
         temp =(ewDocTemplate *)(m_templates.Item(tmpIndex)->GetData());
      }
      if(temp)
      {
        /// TODO: We need a better way to control how many documents are open than to silently close one. The user
        /// should be told to either do it or ok it first.
#if 0
        if(docToClose)
        {
          if(!CloseDocument(docToClose, false))
          {
            return false;
          }
          docToClose = false; // added this b/c when we're not commented out any more, we'll still be in a loop
        }
#endif

        /** @bug there is a bug in this section, that brings up a new
        *   file of the same name as an existing file, usally from a
        *   compiliation error double click on a filename.
        */

        int docIndex = wxNOT_FOUND;
        // search the open documents for one that matches the string. If context != NULL, then 
        // compare the document's context as well.on return, docIndex is the index of the document found
        bool found = IsOpen(pathArray[arrayIndex], context, true, docIndex );

        // don't open it if its already open
        if(found)
        {
          found = false;
          num_opened++;
          continue; // go to the next document path
        }
        ewDocument *newDoc = temp->CreateDocument(pathArray[arrayIndex], context, userflags);
        if(newDoc)
        {
          newDoc->SetDocumentName(temp->GetDocumentName());
          newDoc->SetDocumentTemplate(temp);
          if(!newDoc->OnOpenDocument(pathArray[arrayIndex]))
          {
            newDoc->DeleteAllViews();
            // delete newDoc; // Implicitly deleted by DeleteAllViews
            return false;
          }
          else
          { 
            activateDocument(newDoc);
          }
          AddObjectToHistory(temp->GetHistoryId(), pathArray[arrayIndex]);
          num_opened++;
        }
      }
    }
  }
  return num_opened != 0;
}

/** 125418 do save backup integration
    @return returns the state of the file backup system
 */
bool ewDocManager::GetBackupFiles ()
{
  return m_backupfiles;
}

/** DoBackupFile will create a backup file for en editor file if the
    doctemplate specifies that the doc type can be saved. it will maintain
    a single backup file with the default backup extension. If the file is 
    not editable, no backup file will be created. the backup file will
    be placed in the original file's location, if the location is writabe.
    @param file  the that is being loaded into the ide
    @param ext  is the extension for the backup file. the default is "bak"
*/

void ewDocManager::DoBackupFile ( const wxString& file, const wxString& ext ) // default ext = ".bak"
{
  wxString backfile = file;  // copy pathname

  if(GetEwdvDebug() & EWDV_DEBUG_04 )
    fprintf ( stderr," ewDocManager::DoBackupFile (%s,%s)\n",
	      file.c_str(), ext.c_str() );
  
  wxString currentpath;
  wxString currentext;
  wxSplitPath( backfile, &currentpath, NULL, &currentext); // split off extension
  currentpath.Append("/");
  
  if(GetEwdvDebug() & EWDV_DEBUG_04 )
    fprintf ( stderr," ewDocManager::DoBackupFile () split to %s,%s\n",
	      backfile.c_str(), currentext.c_str() );
  
  if ( ext.Cmp(currentext) != 0 ) // it doesnt have that extension, add it 
    {  // this is mainly for protection against passing in an existing bak file.
      backfile.Append (ext);
      if(GetEwdvDebug() & EWDV_DEBUG_04 )
	fprintf ( stderr," ewDocManager::DoBackupFile () now is %s\n",
		  backfile.c_str()  );
    }
  
  wxFileName mydir (currentpath );
  
  // see if the dir is accessable, genuis
  if ( mydir.IsDir() )
    {
      if ( mydir.IsDirWritable() )
	{
	  if ( !wxFileName::wxFileName::FileExists(backfile) )
	    {
	      if(GetEwdvDebug() & EWDV_DEBUG_04 )
		fprintf ( stderr," ewDocManager::DoBackupFile() Creating %s\n", backfile.c_str() );
	      if ( !wxCopyFile( file, backfile, true) ) // and ignore if this file already exists
 		{
		  if(GetEwdvDebug() & EWDV_DEBUG_04 )
		    fprintf ( stderr," ewDocManager::DoBackupFile() *** Error creating %s\n",
			      backfile.c_str() );
		}
	    }
	  else if ( wxFileName::IsFileWritable(backfile) )   // see if the bak file is writable
	    {
	      if(GetEwdvDebug() & EWDV_DEBUG_04 )
		fprintf ( stderr," ewDocManager::DoBackupFile() Writing %s\n", backfile.c_str() );
 	      if ( !wxCopyFile( file, backfile, true) ) // and ignore if this file already exists
 		{
		  if(GetEwdvDebug() & EWDV_DEBUG_04 )
		    fprintf ( stderr," ewDocManager::DoBackupFile() *** Error writing %s\n",
			      backfile.c_str() );
		}
	    }
	  else
	    {
	      if(GetEwdvDebug() & EWDV_DEBUG_04 )
		fprintf ( stderr," ewDocManager::DoBackupFile() problem with %s\n", backfile.c_str()  );
	    }
	}
      else 
	if(GetEwdvDebug() & EWDV_DEBUG_04 )
	  fprintf ( stderr,"ewDocManager::DoBackupFile() %s isnt writable\n", currentpath.c_str()  );
      
    }
  else 
    if(GetEwdvDebug() & EWDV_DEBUG_04 )
      fprintf ( stderr,"ewDocManager::DoBackupFile() %s isnt a directory\n", currentpath.c_str() ); 
}

ewView *ewDocManager::CreateView(ewDocument *doc, signed int flags)
{
  ewDocTemplate **templates = new ewDocTemplate *[m_templates.GetCount()];
  int n = 0;

  for (size_t i = 0; i < m_templates.GetCount(); i++)
    {
      ewDocTemplate *temp = (ewDocTemplate *)(m_templates.Item(i)->GetData());
      if (temp->IsVisible())
        {
	  if (temp->GetDocumentName() == doc->GetDocumentName())
            {
	      templates[n] = temp;
	      n ++;
            }
        }
    }
  if (n == 0)
    {
      delete[] templates;
      return (ewView *) NULL;
    }
  if (n == 1)
    {
      ewDocTemplate *temp = templates[0];
      delete[] templates;
      ewView *view = temp->CreateView(doc, flags);
      if (view)
	view->SetViewName(temp->GetViewName());
      return view;
    }

  ewDocTemplate *temp = SelectViewType(templates, n);
  delete[] templates;
  if (temp)
    {
      ewView *view = temp->CreateView(doc, flags);
      if (view)
	view->SetViewName(temp->GetViewName());
      return view;
    }
  else
    return (ewView *) NULL;
}

// Not yet implemented
void ewDocManager::DeleteTemplate(ewDocTemplate *WXUNUSED(temp), signed int WXUNUSED(flags))
{
}

// Not yet implemented
bool ewDocManager::FlushDoc(ewDocument *WXUNUSED(doc))
{
  return false;
}


/** GetCurrentDocument() gets the current document, used in
    many methods.
    @return the document associated with the currently active view (if any).
*/
ewDocument *ewDocManager::GetCurrentDocument() const
{
  ewView *view = GetCurrentView();
  if (view)
    {
      ewDocument *cdoc = view->GetDocument();
      if (cdoc) //// debug code
	{
	  wxString docName;
	  cdoc->GetPrintableName(docName);
	  if (GetEwdvDebug() & EWDV_DEBUG_03 ) 
	    fprintf ( stderr, "%s:%d ewDocManager::GetCurrentDocument() = %s for view %p\n",
		      __FILE__, __LINE__, docName.c_str(), view );
	}
      else
	{
	  if (GetEwdvDebug() & EWDV_DEBUG_03 ) 
	    
	    fprintf ( stderr, "%s:%d ewDocManager::GetCurrentDocument() = None in current view %p\n",
		      __FILE__, __LINE__, view );
	}
      return cdoc;  // return view->GetDocument();
    }
  else
    {
      if (GetEwdvDebug() & EWDV_DEBUG_03 ) 
	fprintf ( stderr, "%s:%d ewDocManager::GetCurrentDocument() = No current view, doc\n",
		  __FILE__, __LINE__ );
      return (ewDocument *) NULL;
    }
}

// Make a default document name
bool ewDocManager::MakeDefaultName(wxString& name)
{
  name = wxString::Format(_("unnamed%d"), m_defaultDocumentNameCounter);
  m_defaultDocumentNameCounter++;

  return true;
}

// Make a frame title (override this to do something different)
// If docName is empty, a document is not currently active.
wxString ewDocManager::MakeFrameTitle(ewDocument* doc)
{
  wxString appName = wxTheApp->GetAppName();
  wxString title;
  if (!doc)
    title = appName;
  else
    {
      wxString docName;
      doc->GetPrintableName(docName);
      title = docName + wxString(_(" - ")) + appName;
    }
  return title;
}


// Not yet implemented
ewDocTemplate *ewDocManager::MatchTemplate(const wxString& WXUNUSED(path))
{
  return (ewDocTemplate *) NULL;
}

ewDocHistory* ewDocManager::GetHistory(int which) const
{
  if (which >= 0 && m_open_doc_histories.GetCount() > which)
      return m_open_doc_histories[which];
  return NULL;
}

// File history management
void ewDocManager::AddFileToHistory(int which, const wxString& file)
{
  ewDocHistory* fileHistory = GetHistory(which);

  if (fileHistory)
    fileHistory->AddFileToHistory(file);
}

void ewDocManager::AddObjectToHistory(int which, const wxString& name, ewObjectServiceType objtype ) 
{
  ewDocHistory* fileHistory = GetHistory(which);

  if (fileHistory)
    fileHistory->AddObjectToHistory (name, objtype);
}

void ewDocManager::RemoveFileFromHistory(int which,size_t ii)
{
  ewDocHistory* fileHistory = GetHistory(which);

  if (fileHistory)
    fileHistory->RemoveFileFromHistory(ii);
}

wxString ewDocManager::GetHistoryFile(int which,size_t ii) const
{
  wxString histFile = wxEmptyString;
  ewDocHistory* fileHistory = GetHistory(which);

  if (fileHistory)    
    histFile = fileHistory->GetHistoryFile(ii);

  return histFile;
}

wxString ewDocManager::GetHistoryFileById(int which, wxWindowID hfn ) const
{
  wxString histFile;
  
  ewDocHistory* fileHistory = GetHistory(which);
  if (fileHistory)    
    histFile = fileHistory->GetHistoryFileById(hfn);
  
  return histFile;
}
   
void ewDocManager::SetFileHistoryViewMode( ewFilenameViewType fview ) 
{
  for (int ii = 0; ii < m_open_doc_histories.GetCount(); ii++)
  {
    m_open_doc_histories[ii]->SetViewMode( fview ); 
  }
}


/** 
    Use this menu for appending recently-visited document filenames, for 
    convenient access. Calling this function with a valid menu pointer 
    enables the history list functionality.
    Note that you can add multiple menus using this function, to be 
    managed by the file history object.
    Note - VG added the num, idbase arguments.

    @param menu the menu you want this document history on
    @param num the number of recent items to display, defaults to 9.
    @param idbase the starting menuid number, defaults to wxID_FILE1.
*/
void ewDocManager::FileHistoryUseMenu(int which, wxMenu *menu, size_t num, wxWindowID idbase  )
{
  ewDocHistory* fileHistory = GetHistory(which);
  if(fileHistory)
  {
    fileHistory->SetMaxFiles(num);
    fileHistory->SetIdBase(idbase);
    fileHistory->UseMenu(menu);
  }
}

void ewDocManager::FileHistoryRemoveMenu(int which,wxMenu *menu)
{
  ewDocHistory* fileHistory = GetHistory(which);
  if(fileHistory)
  {
    fileHistory->RemoveMenu(menu);
  }
}

#if wxUSE_CONFIG
void ewDocManager::FileHistoryLoad(int which, wxConfigBase& config)
{
//   ewDocHistory* fileHistory = GetHistory(which);
//   if(fileHistory)
//   {
//     fileHistory->Load(config);
//   }
}

void ewDocManager::FileHistorySaveAll ( wxConfigBase& config )
{
  for (int ii = 0; ii < m_open_doc_histories.GetCount(); ii++)
  {
    m_open_doc_histories[ii]->Save( config ); 
  }

}

void ewDocManager::FileHistorySave(int which, wxConfigBase& config)
{

  ewDocHistory* fileHistory = GetHistory(which);
  if(fileHistory)
  {
    fileHistory->Save(config);
  }
}
#endif

void ewDocManager::FileHistoryAddFilesToMenu(int which, wxMenu* menu)
{
  ewDocHistory* fileHistory = GetHistory(which);
  if(fileHistory)
  {
    fileHistory->AddFilesToMenu(menu);
  }
}

void ewDocManager::FileHistoryAddFilesToMenu(int which)
{
  ewDocHistory* fileHistory = GetHistory(which);
  if(fileHistory)
  {
    fileHistory->AddFilesToMenu();
  }
}

/**
   @return the number of files currently stored in the file history.
*/
size_t ewDocManager::GetHistoryFilesCount(int which) const
{
  ewDocHistory* fileHistory = GetHistory(which);
  return(fileHistory ? fileHistory->GetCount() : 0);
}


/** FindTemplateForObject determines the document template by 
    looking up the object name in the enVision symbol table
    and matching the template for the object ev_type.
    @param name  the path of a an alleged enVision Object
    @return ewDocTemplate pointer that relates to the given objects ev_type
    or NULL is the type is not handled by the Ide as an editor type
*/
int ewDocManager::FindTemplateForObject(const wxString& name)
{
  int tmplIndex = wxNOT_FOUND;

  // type of an existing enVision object, if present
  ev_type otype = ewObjectType (name);  

  if(GetEwdvDebug() & EWDV_DEBUG_04 )
    fprintf ( stderr," ewDocManager::FindTemplateForObject name=`%s`is type: %d\n",
              name.c_str(), otype );

  //convert to template type
  if (otype == (ev_type)EV_NOTHING ) return tmplIndex; // type not handled

  int myextnum = -1;
  if (otype == EV_TESTGROUP ) // 143919 2012-07-30 MEM
    {
      myextnum = ewOS_OBJTEST;
    }
  else if(otype == EV_CTESTGROUP)// 143919 2012-07-30 MEM
  {
    myextnum = ewOS_OBJCONCURTEST;
  }
  else if  (otype == EV_APPL_LIB ) // a Application Library
    {
      myextnum = ewOS_OBJAPPLIB; 
    } 
  else if  (otype == EV_IMM_MODE ) // a Application Library
    {
      myextnum = ewOS_OBJIMMMODE; 
    } 
  else if  (otype == EV_FUNCTION_CALL ) // a Function Call
    {
      myextnum = evOS_OBJFUNCCALL; 
    } 
  else if  (otype == EV_WAFER_DESCRIPTOR ) // a Wafer Descriptor
    {
      myextnum = evOS_OBJWAFERDESCRIPTOR; 
    } 
  else if  (otype == EV_BIN ) // a Bin
    {
      myextnum = evOS_SERVBIN;
    } 
   else if  (otype == EV_LIMIT_TABLE ) // a LimitTable (really ? tag-mks)
    {
      myextnum = evOS_LIMITTABLE;
    } 
  else if (otype == EV_DEVICE_SETUP)
  {
    myextnum = evOS_OBJDEVICE_SETUP;
  }
  else return tmplIndex; // type not handled, like EV_NOTHING
  
  if(GetEwdvDebug() & EWDV_DEBUG_04 )
    fprintf ( stderr," ewDocManager::FindTemplateForObject name=`%s`is myextnum: %d\n",
              name.c_str(), myextnum );

  // m_templates is a list of all document templates.
  // Find the template which this extension corresponds to
  for (size_t ii = 0; ii < m_templates.GetCount(); ii++)
  {
    ewDocTemplate *temp = (ewDocTemplate *)m_templates.Item(ii)->GetData();
    if( temp->GettemplateType() == ewDOCVIEW_OBJECT
        && temp->GetExtensionNumber() == myextnum )
    {
      tmplIndex = ii;
      break;
    }
  }

  if(GetEwdvDebug() & EWDV_DEBUG_04 )
     fprintf ( stderr," ewDocManager::FindTemplateForObject name=`%s`is returning: %d\n",
               name.c_str(), tmplIndex );

  return tmplIndex;
}

/** FindTemplateForName determines the document template by matching 
    the document file format against that of the template list.
    @param path the path of a file
    @return ewDocTemplate pointer that relates to the given path
*/
int ewDocManager::FindTemplateForName(const wxString& path)
{
  int tmplIndex = wxNOT_FOUND;

  // m_templates is a list of all document templates.
  // Find the template which this extension corresponds to
  for(size_t ii = 0; ii < m_templates.GetCount(); ii++)
  {
    ewDocTemplate *temp = (ewDocTemplate *)m_templates.Item(ii)->GetData();
     // The default extension for files of this type ( .cpp ) 
		 // for objects, it is the ev_type name, services, name of the service
    if( temp->FileMatchesTemplate(path) )
    {
      tmplIndex = ii;
      break;
    }
  }
  return tmplIndex;
}

/** FindTemplateForExt determines the document template by matching 
    the document Extension against that of the template list. Used
    for objects and services.
    @param extn the extension of the object or service
    @return ewDocTemplate pointer that relates to the given path
*/
ewDocTemplate *ewDocManager::FindTemplateForExt(const wxString& extn )
{
  ewDocTemplate *theTemplate = (ewDocTemplate *) NULL;

  // m_templates is a list of all document templates.
  // Find the template which this extension corresponds to
  for (size_t ii = 0; ii < m_templates.GetCount(); ii++)
    {
      ewDocTemplate *temp = (ewDocTemplate *)m_templates.Item(ii)->GetData();
      if ( temp->ExtMatchesTemplate(extn) )
        {
	  theTemplate = temp;
	  break;
        }
    }
  return theTemplate;
}



/** SelectDocumentPath Prompts user to open a file, using file 
    specs in templates. If there is more than one document template, 
    a choice list is popped up, followed by a file selector.

    This function is used in wxDocManager::CreateDocument.

    @note Must extend the file selector dialog or implement own; OR
    match the extension to the template extension.
    @param templates a list of templates that may match the path extension
    @param noTemplates number of templates passed in
    @param path the document path of interest
    @param flags  not used 
    @param save   not used
    @return returns the matching template for the doc.
*/
wxArrayInt ewDocManager::SelectDocumentPath(ewDocTemplate **templates,
#if defined(__WXMSW__) || defined(__WXGTK__) || defined(__WXMAC__)
                                                int noTemplates,
#else
                                                int WXUNUSED(noTemplates),
#endif
                                                wxArrayString& path,
                                                signed int WXUNUSED(flags),
                                                bool WXUNUSED(save))
{
  // We can only have multiple filters in Windows and GTK
#if defined(__WXMSW__) || defined(__WXGTK__) || defined(__WXMAC__)
  wxString descrBuf;

  int i=0;
  for(i = 0; i < noTemplates; i++)
  {      // only do visible templates that are file based...
    if(templates[i]->IsVisible() && templates[i]->GettemplateType() == ewDOCVIEW_FILE )
    {
      // add a '|' to separate this filter from the previous one
      if( !descrBuf.empty() )
        descrBuf << wxT('|');

      descrBuf << templates[i]->GetDescription()
      << wxT(" (") << templates[i]->GetFileFilter() << wxT(") |")
      << templates[i]->GetFileFilter();
    }
  }
#else
  wxString descrBuf = wxT("*.*");
#endif

  wxArrayInt tmpltIndices;
  path.Empty();
  
  wxWindow* parent = evFindSuitableParent();
  wxString lastDirectory = wxEmptyString;
  UnisonFrame * frame = UnisonGetFrame();
  if(frame)
  {
    lastDirectory = frame->GetLastDirectory();
  }

  wxGenericFileDialog dfile(parent, "Select file(s)", lastDirectory, wxEmptyString, 
                     descrBuf,wxFD_MULTIPLE|wxFD_OPEN|wxFD_FILE_MUST_EXIST, 
                     wxDefaultPosition);
  if(dfile.ShowModal() == wxID_OK)
  {
    wxArrayString fileArray;
    dfile.GetPaths(fileArray);

    for(int ii = 0; ii < fileArray.GetCount(); ii++)
    {
      wxString file = fileArray[ii];
      if(!file.IsEmpty() && wxFileExists(file))
      {
        int tmplId = FindTemplateForName(file);
        if( tmplId == wxNOT_FOUND )
        {
          // Since we do not add files with non-default extensions to the FileHistory this
          // can only happen if the application changes the allowed templates in runtime.
          (void)wxMessageBox(_("Can not open the file.\nThe format is unknown."),
                             _("Open File"),
                             wxOK | wxICON_EXCLAMATION, evFindSuitableParent());
        }
        else
        {
          path.Add(file);
          tmpltIndices.Add(tmplId);
        }

        // last thing we do
        if (frame) frame->SetLastDirectory(wxPathOnly(fileArray[ii]));
      }
    }
  }
  return(tmpltIndices);
}


/** SelectObject Prompts user to select an Unison object, using object 
    specs in templates. If there is more than one document template, 
    a choice list is popped up, followed by an object finder.

    This function is used in wxDocManager::CreateObject.

*   @param pathArray   the object names of interest, used as results
*                     too.
*   @return returns the number of objects
*/
int ewDocManager::SelectObject(wxArrayString& paths, bool acceptsMutliple)
{
  wxWindow* parent = evFindSuitableParent();

  //////////////////////////////////////////////////////////////////////////////////////////
  // make a dialog box with a combo to select the object type (preset if path has contents)
  // fill with object names from enVision. (somehow) change path to be the name of the 
  // selected object
  //////////////////////////////////////////////////////////////////////////////////////////

  // wxString pathTmp = ewFindObjectName ( parent, 0 );
  wxArrayString arrytypes;
  arrytypes.Add(ewObjectTypeName(EV_APPL_LIB));
  arrytypes.Add(ewObjectTypeName(EV_IMM_MODE));
  arrytypes.Add(ewObjectTypeName(EV_CTESTGROUP));// 143919 2012-07-30 MEM 
  arrytypes.Add(ewObjectTypeName(EV_FUNCTION_CALL));
  arrytypes.Add(ewObjectTypeName(EV_TESTGROUP));// 143919 2012-07-30 MEM  
  arrytypes.Add(ewObjectTypeName(EV_LIMIT_TABLE));

  // get a single name, will have to rewrite caller of SelectObject to deal with multiple returns
  int num_obj = ewFindObjectName2( parent, arrytypes, paths, wxEmptyString, true, acceptsMutliple);// in ewObjectFinder.cpp
  return num_obj; // 121937 2008-08-11 MEM, if you return some random thing, you'll regret it.
			   // return NULL and calling function must check
}

/** Prepares a list of editable (file) document types 
    @param templates  pre created list of templates 
    @param noTemplates  number of templates in the list
    @param sort  should we sort the names?
    @return returns an ewDocTemplate. This may be NULL if there are no visible
    templates, if there is only a single template, it will return that, or
    if there are multiple templates, the user must select one for return.
 */
ewDocTemplate *ewDocManager::SelectDocumentType(ewDocTemplate **templates, ///< templates of interest
                                                int noTemplates,    ///< number of templates
						bool sort)          ///< should we sort the names?
{
  wxArrayString strings;
  ewDocTemplate **data = new ewDocTemplate *[noTemplates];
  int ii=0, nn = 0, jj = 0;

  for (ii = 0; ii < noTemplates; ii++) // go thru the templates
    {
      if ( templates[ii]->IsNew() )  // can the template create new instances
        {
	  bool want = true;
	  if ( !templates[ii]->IsWritable() ) want = false; // we dont include templates that cant save either
	  
#ifdef UNWANTED_DOCVIEW_BEHAVIOR
	  for (jj = 0; jj < nn; jj++)
            {
	      //filter out NOT unique documents + view combinations
	      if ( templates[ii]->m_docTypeName == data[jj]->m_docTypeName  
		   && templates[ii]->m_viewTypeName == data[jj]->m_viewTypeName
                   )
		want = false;
            }
#endif
	  
	  if ( want ) // templates that survived can New and write to them
            {
	      strings.Add(templates[ii]->m_description);
	      data[nn] = templates[ii];
	      nn ++;
            }
        }
    }  // for

  if (sort)
    {
      strings.Sort(); // ascending sort
      // Yes, this will be slow, but template lists
      // are typically short.
      nn = strings.Count();
      for (ii = 0; ii < nn; ii++)
        {
	  for (jj = 0; jj < noTemplates; jj++)
            {
	      if (strings[ii] == templates[jj]->m_description)
		data[ii] = templates[jj];
            }
        }
    }

  ewDocTemplate *theTemplate = NULL;

  switch ( nn )
    {
    case 0:
      // no visible templates, hence nothing to choose from
      theTemplate = NULL;
      break;

    case 1:
      // don't propose the user to choose if s/he has no choice
      theTemplate = data[0];
      break;

    default:
      // propose the user to choose one of several
      theTemplate = (ewDocTemplate *)wxGetSingleChoiceData
	(
	 _("Select a document template"),
	 _("Templates"),
	 strings,
	 (void **)data,
	 evFindSuitableParent()
	 );
    }

  delete[] data;

  return theTemplate;
}


ewDocTemplate *ewDocManager::SelectViewType(ewDocTemplate **templates,
                                            int noTemplates, bool sort)
{
  wxArrayString strings;
  ewDocTemplate **data = new ewDocTemplate *[noTemplates];
  int ii=0, nn = 0;

  for (ii = 0; ii < noTemplates; ii++)
    {
      ewDocTemplate *templ = templates[ii];
      if ( templ->IsVisible() && !templ->GetViewName().empty() )
        {
	  int jj=0;
	  bool want = true;
	  for (jj = 0; jj < nn; jj++)
            {
	      //filter out NOT unique views
	      if ( templates[ii]->m_viewTypeName == data[jj]->m_viewTypeName )
		want = false;
            }

	  if ( want )
            {
	      strings.Add(templ->m_viewTypeName);
	      data[nn] = templ;
	      nn ++;
            }
        }
    }

  if (sort)
    {
      strings.Sort(); // ascending sort
      // Yes, this will be slow, but template lists
      // are typically short.
      int jj;
      nn = strings.Count();
      for (ii = 0; ii < nn; ii++)
        {
	  for (jj = 0; jj < noTemplates; jj++)
            {
	      if (strings[ii] == templates[jj]->m_viewTypeName)
		data[ii] = templates[jj];
            }
        }
    }

  ewDocTemplate *theTemplate = NULL;

  // the same logic as above
  switch ( nn )
    {
    case 0:
      theTemplate = (ewDocTemplate *)NULL;
      break;

    case 1:
      theTemplate = data[0];
      break;

    default:
      theTemplate = (ewDocTemplate *)wxGetSingleChoiceData
	(
	 _("Select a document view"),
	 _("Views"),
	 strings,
	 (void **)data,
	 evFindSuitableParent()
	 );

    }

  delete[] data;
  return theTemplate;
}

/** Prepares a list of enVision object types 
    @param templates  pre created list of templates 
    @param noTemplates  number of templates in the list
    @param sort  should we sort the names?
    @return returns an ewDocTemplate. This may be NULL if there are no visible
    templates, if there is only a single template, it will return that, or
    if there are multiple templates, the user must select one for return.
 */
ewDocTemplate *ewDocManager::SelectObjectType(ewDocTemplate **templates, ///< templates of interest
                                                int noTemplates,    ///< number of templates
						bool sort)          ///< should we sort the names?
{
  wxArrayString strings;
  ewDocTemplate **data = new ewDocTemplate *[noTemplates];
  int ii=0, nn = 0, jj = 0;

  for (ii = 0; ii < noTemplates; ii++) // go thru the templates
    {
      if ( templates[ii]-> GettemplateType() == ewDOCVIEW_OBJECT )
	{
	  strings.Add(templates[ii]->m_description);
	  data[nn] = templates[ii];
	  nn ++;
	}
    }

  if (sort)
    {
      strings.Sort(); // ascending sort
      // Yes, this will be slow, but template lists
      // are typically short.
      nn = strings.Count();
      for (ii = 0; ii < nn; ii++)
        {
	  for (jj = 0; jj < noTemplates; jj++)
            {
	      if (strings[ii] == templates[jj]->m_description)
		data[ii] = templates[jj];
            }
        }
    }

  ewDocTemplate *theTemplate = NULL;

  switch ( nn )
    {
    case 0:
      // no visible templates, hence nothing to choose from
      theTemplate = NULL;
      break;

    case 1:
      // don't propose the user to choose if s/he has no choice
      theTemplate = data[0];
      break;

    default:
      // propose the user to choose one of several
      theTemplate = (ewDocTemplate *)wxGetSingleChoiceData
	(
	 _("Select an Object template"),
	 _("Templates"),
	 strings,
	 (void **)data,
	 evFindSuitableParent()
	 );
    }

  delete[] data;

  return theTemplate;
}


/**
   Adds a template to the list of templates.
   @param temp the ewDocTemplate pointer to add
*/
void ewDocManager::AssociateTemplate(ewDocTemplate *temp)
{
  if (!m_templates.Member(temp))
    m_templates.Append(temp);
}

/**
   Removes the template from the list of templates.
   @param temp the ewDocTemplate pointer to remove
*/
void ewDocManager::DisassociateTemplate(ewDocTemplate *temp)
{
  m_templates.DeleteObject(temp);
}

/** Adds the document to the list of documents. 
    @param doc the document of interest
*/
void ewDocManager::AddDocument(ewDocument *doc)
{
  if (!m_docs.Member(doc))
    m_docs.Append(doc);
}

void ewDocManager::RemoveDocument(ewDocument *doc)
{
  m_docs.DeleteObject(doc);
}

/**
 * Gather up all the possible menu ids supported by the
 * current state and then set the menu
 * 
 * TODO: probably need to do something similar with the toolbars
 */
void ewDocManager::UpdateMenu()
{
  exIdHandles activeMenuIds;

  // Step 1. What are the application menus that are always on?
  exIdHandles applicationMenuIds = GetMenuManager()->GetApplicationMenuIds();
  //        and combine
  int num_app_menu_ids = applicationMenuIds.GetCount();
  for(int ii = 0; ii < num_app_menu_ids; ii++)
  {
    activeMenuIds.Add(applicationMenuIds[ii]);
  }

  UnisonFrame* uframe =  UnisonGetFrame();
  if (uframe)
  {
    exIdHandles frameIds = uframe->GetFrameEnableMenuHandles();
    int numFrameIds = frameIds.GetCount();
    for(int ii = 0; ii < numFrameIds; ii++)
    {
      activeMenuIds.Add(frameIds[ii]);
    }
  }
 
  // TODO: Val says I don't need to do this, just make all the toolbar menus always on?
  // Step 2. What are the toolbar menus
  exIdHandles toolbarMenuIds = getActiveTBMenuHandles();

  //        and combine
  int num_tb_menu_ids = toolbarMenuIds.GetCount();
  for(int ii = 0; ii < num_tb_menu_ids; ii++)
  {
    activeMenuIds.Add(toolbarMenuIds[ii]);
  }

  // Step 3. Query each visible view for what's available for them
  exIdHandles viewMenuIds = getViewMenuHandles();

  //        and combine
  int num_view_menu_ids = viewMenuIds.GetCount();
  for(int ii = 0; ii < num_view_menu_ids; ii++)
  {
    activeMenuIds.Add(viewMenuIds[ii]);
  }

  // Step 4. Pull the trigger  
  GetMenuManager()->enable_only(activeMenuIds);

  if (uframe)
  {
    exIdHandles removeIds = uframe->GetFrameDisableMenuHandles();
    if (removeIds.GetCount() > 0)
      GetMenuManager()->enable_off(removeIds);
  }
}	 
/**
 * Gather up all the possible menu ids supported by the
 * current state and then set the menu
 * 
 * TODO: probably need to do something similar with the toolbars
 */
void ewDocManager::UpdateToolbars()
{
  exIdHandles activeToolbarIds;

  // Step 1. What are the application menus that are always on?
  exIdHandles applicationToolbarIds = GetToolbarManager()->GetApplicationToolbarIds();
  //        and combine
  int num_app_toolbar_ids = applicationToolbarIds.GetCount();
  for(int ii = 0; ii < num_app_toolbar_ids; ii++)
  {
    activeToolbarIds.Add(applicationToolbarIds[ii]);
  }

  UnisonFrame* uframe =  UnisonGetFrame();
  if (uframe)
  {
    exIdHandles frameIds = uframe->GetFrameEnableTBHandles();
    int numFrameIds = frameIds.GetCount();
    for(int ii = 0; ii < numFrameIds; ii++)
    {
      activeToolbarIds.Add(frameIds[ii]);
    }
  }

  // Step 2. Query each visible view for what's available for them
   exIdHandles viewToolbarIds = getViewToolbarHandles();
   //        and combine
    int num_view_toolbar_ids = viewToolbarIds.GetCount();
    for(int ii = 0; ii < num_view_toolbar_ids; ii++)
    {
      activeToolbarIds.Add(viewToolbarIds[ii]);
    }

  // Step 3. Pull the trigger  
  GetToolbarManager()->enable_only(activeToolbarIds);

  if (uframe)
  {
    exIdHandles removeIds = uframe->GetFrameDisableTBHandles();
    if (removeIds.GetCount() > 0)
      GetToolbarManager()->enable_off(removeIds);
  }

  GetToolbarManager()->update_manager(true);
}	 
/**
 *  returns the menu ids for the all view
=*/
exIdHandles  ewDocManager::getViewToolbarHandles()
{
  exIdHandles viewToolbarIds;
  int num_docs = m_docs.GetCount();

  // if the current view belongs to a regular document,
  // then query it. Otherwise, it has no effect so ignore it
  if(m_currentView && m_currentView->GetDocument()->GettemplateType() != ewDOCVIEW_SERVICE
      && m_currentView->GetDocument()->GettemplateType() != ewDOCVIEW_UNKNOWN)
  {
    // Ask the view to determine Toolbar items based on its view of it's document
     exIdHandles cuurentViewToolbarIds = m_currentView->GetToolbarHandles();
    //        and combine
     int num_view_toolbar_ids = cuurentViewToolbarIds.GetCount();
     for(int ii = 0; ii < num_view_toolbar_ids; ii++)
     {
       viewToolbarIds.Add(cuurentViewToolbarIds[ii]);
     }
  }

  ewView *view = UnisonGetWorkspaceView(EDITOR_WORKSPACE);
  if(view && m_currentView)
  {
    if(view && view->GetDocument() != m_currentView->GetDocument())
    {
      // Ask the view to determine Toolbar items based on its view of it's document
       exIdHandles cuurentViewToolbarIds = view->GetToolbarHandles();
      //        and combine
       int num_view_toolbar_ids = cuurentViewToolbarIds.GetCount();
       for(int ii = 0; ii < num_view_toolbar_ids; ii++)
       {
         viewToolbarIds.Add(cuurentViewToolbarIds[ii]);
       }
    }
  }

  ewView *view_imm = UnisonGetWorkspaceView(IMMEDIATE_WORKSPACE);
  if(view_imm && m_currentView)
  {
    if(view_imm && view_imm->GetDocument() != m_currentView->GetDocument())
    {
      // Ask the view to determine Toolbar items based on its view of it's document
       exIdHandles cuurentViewToolbarIds = view_imm->GetToolbarHandles();
      //        and combine
       int num_view_toolbar_ids = cuurentViewToolbarIds.GetCount();
       for(int ii = 0; ii < num_view_toolbar_ids; ii++)
       {
         viewToolbarIds.Add(cuurentViewToolbarIds[ii]);
       }
    }
  }

   // all SERVICES must be queried
   wxList::compatibility_iterator docNode = m_docs.GetFirst();
   while (docNode)
   {
     ewDocument *currentDoc = (ewDocument *)docNode->GetData();
     if(currentDoc && currentDoc->GettemplateType() == ewDOCVIEW_SERVICE)
     {
       wxList viewList = currentDoc->GetViews();
       wxList::compatibility_iterator viewNode = viewList.GetFirst();
       while(viewNode)
       {
         ewView * view = (ewView*)viewNode->GetData();
         if(view)
         {
           // Ask the view to determine toolbars based on its view of it's document
            exIdHandles cuurentViewToolbarIds = view->GetToolbarHandles();
           //        and combine
            int num_view_toolbar_ids = cuurentViewToolbarIds.GetCount();
            for(int ii = 0; ii < num_view_toolbar_ids; ii++)
            {
              viewToolbarIds.Add(cuurentViewToolbarIds[ii]);
            }
         }
         viewNode = viewNode->GetNext();
       }
     }
     docNode = docNode->GetNext();
  }

  return viewToolbarIds;
}

/**
 *  returns the menu ids for the all view
=*/
exIdHandles  ewDocManager::getViewMenuHandles()
{
  exIdHandles viewMenuIds;
  int num_docs = m_docs.GetCount();

  // if the current view belongs to a regular document,
  // then query it. Otherwise, it has no effect so ignore it
  if(m_currentView && m_currentView->GetDocument()->GettemplateType() != ewDOCVIEW_SERVICE
      && m_currentView->GetDocument()->GettemplateType() != ewDOCVIEW_UNKNOWN)
  {
    // Ask the view to determine menus based on its view of it's document
     exIdHandles cuurentViewMenuIds = m_currentView->GetMenuHandles();
    //        and combine
     int num_view_menu_ids = cuurentViewMenuIds.GetCount();
     for(int ii = 0; ii < num_view_menu_ids; ii++)
     {
       viewMenuIds.Add(cuurentViewMenuIds[ii]);
     }
  }

  // This is a special case for the editor workspace. We should add more infrastructure to handle this more
  // generically. 
  ewView *view = UnisonGetWorkspaceView(EDITOR_WORKSPACE);
  if(view && m_currentView)
  {
    if(view && view->GetDocument() != m_currentView->GetDocument())
    {
      // Ask the view to determine menus based on its view of it's document
       exIdHandles cuurentViewMenuIds = view->GetMenuHandles();
      //        and combine
       int num_view_menu_ids = cuurentViewMenuIds.GetCount();
       for(int ii = 0; ii < num_view_menu_ids; ii++)
       {
         viewMenuIds.Add(cuurentViewMenuIds[ii]);
       }
    }
  }

  ewView *view_imm = UnisonGetWorkspaceView(IMMEDIATE_WORKSPACE);
  if(view_imm && m_currentView)
  {
    if(view_imm && view_imm->GetDocument() != m_currentView->GetDocument())
    {
      // Ask the view to determine menus based on its view of it's document
       exIdHandles cuurentViewMenuIds = view_imm->GetMenuHandles();
      //        and combine
       int num_view_menu_ids = cuurentViewMenuIds.GetCount();
       for(int ii = 0; ii < num_view_menu_ids; ii++)
       {
         viewMenuIds.Add(cuurentViewMenuIds[ii]);
       }
    }
  }

   // all SERVICES must be queried
   wxList::compatibility_iterator docNode = m_docs.GetFirst();
   while (docNode)
   {
     ewDocument *currentDoc = (ewDocument *)docNode->GetData();
     if(currentDoc && currentDoc->GettemplateType() == ewDOCVIEW_SERVICE)
     {
       wxList viewList = currentDoc->GetViews();
       wxList::compatibility_iterator viewNode = viewList.GetFirst();
       while(viewNode)
       {
         ewView * view = (ewView*)viewNode->GetData();
         if(view)
         {
           // Ask the view to determine menus based on its view of it's document
            exIdHandles cuurentViewMenuIds = view->GetMenuHandles();
           //        and combine
            int num_view_menu_ids = cuurentViewMenuIds.GetCount();
            for(int ii = 0; ii < num_view_menu_ids; ii++)
            {
              viewMenuIds.Add(cuurentViewMenuIds[ii]);
            }
         }
         viewNode = viewNode->GetNext();
       }
     }
     docNode = docNode->GetNext();
  }

  return viewMenuIds;
}
/**
 *  returns the menu ids for the created toolbars
 *  Yes, this is a hack
*/
exIdHandles  ewDocManager::getActiveTBMenuHandles()
{
  exIdHandles tbMenuHandles;

  // match this up with the currently created toolbars
  ex_toolbar_manager * toolBarManager =  GetToolbarManager();
  if(toolBarManager)
  {
    int num_toolbars = toolBarManager->num();
    for( int ii=0; ii < num_toolbars; ii++ )
    {
      if (toolBarManager->get_base_menu(ii))
      {
        tbMenuHandles.Add(TOOLBAR_DYNAMIC_ID+1+ii);
      }
    }
  }
  return tbMenuHandles;
}


/** Views or windows should inform the document manager
    when a view is going in or out of focus. This seems
    like a job of the Aui... or the Aui calls this 
    method.
    
    @note This method will be the trigger to adjust menus for the
    active view/doc.

    @param view the view in question
*   @param activate set to true if focus in, false for focus out.
* 
*   WARNING!!! Don't set breakpoints in here, Grab of Death
*   happens
*/
void ewDocManager::ActivateView(ewView *viewx, bool activate)
{
  wxString nameothing;
  if (viewx && viewx->GetDocument())
    viewx->GetDocument()->GetPrintableName(nameothing);
  else 
    nameothing = wxString::Format( "0x%tX", (uintptr_t)viewx );

  bool new_view = (m_currentView != viewx); // don't update the menus if this isn't a different
                                            // view. Doing this as I'm hooking up some controls'
                                            // SetFocus to call this. There may be more than one
                                            // in a view and we could get more than one ActivateView.
  if ( activate )
    {
    /*   fprintf ( stderr, "%s:%d ewDocManager::ActivateView(%s, %d) = 0x%X is a %s  cv = 0x%X\n",
 		__FILE__, __LINE__,  nameothing.c_str(), activate, (int)viewx,
 		viewx->GetClassInfo()->GetClassName(), m_currentView );      
      */
    if (m_currentView != viewx) // only do it on changes
	{
	  // what type of view is being activated ? look up its ewtemplate via the doc?
	  //ewDocTemplate *tplate = viewx->GetDocument()->GetDocumentTemplate(); // TODO: MEM 2009-03-17 commented out doesn't do anything

      }
	  /// @todo  do editor specific changes to the ide...
      m_currentView = viewx;
    }
  else // deactivate
    {
      if ( m_currentView == viewx )
        {
	  // don't keep stale pointer
	  if (GetEwdvDebug() & EWDV_DEBUG_02 ) 
	    fprintf ( stderr, "%s:%d ewDocManager::ActivateView(%s, %d) clears m_currentView\n",
		      __FILE__, __LINE__,  nameothing.c_str(), activate);
	  m_currentView = (ewView *) NULL;
        }
    }

   // MEM 2012-04-16 SPR 142201
  UnisonFrame* uframe =  UnisonGetFrame();

  // now update the menus based upon who is now the active view - but not if the tool is
  // closing
  if (uframe && !uframe->IsClosing() &&(new_view || (!activate && m_currentView != NULL))) 
  {
    UpdateMenu();
    UpdateToolbars();
  }

  if (GetEwdvDebug() & EWDV_DEBUG_01 ) 
    fprintf ( stderr, "%s:%d ewDocManager::ActivateView(%s, %d) = %p\n",
	      __FILE__, __LINE__,  nameothing.c_str(), activate, m_currentView);
}

ewView *ewDocManager::WindowToView( wxWindow * window )  // VG
{
  ewView *docview = NULL;
  ewDocument *doc = NULL;
  int ii=0;
  // search thru docs to find the one that harbors this windowid
  if (GetEwdvDebug() & EWDV_DEBUG_03 ) 
    fprintf ( stderr, "ewDocManager::WindowToView (0x%tX)\n", (uintptr_t)window );
  
  if ( window == NULL || m_docs.GetCount() == 0 ) return NULL;

  for ( ii = 0; ii < m_docs.GetCount(); ii++)
    {
      doc = ( ewDocument *)(m_docs.Item(ii)->GetData());
      if (doc)
	{
	  docview = doc->GetViewByWindow(window);
	  if (docview) return ( docview );
	}
    }
  return NULL;
}

/** assigns pointers to internal holders
    @param menu assigns the menubar manager
    @param tb assigns the toolbar manager
    @param ctxt assigns the context menu manager
*/
void ewDocManager::SetMenuManagers ( ex_menubar_manager *menu,
				     ex_toolbar_manager *tb,
				     ex_contextmenu_manager *ctxt  )
{
  m_menumgr = menu;
  m_tbmgr = tb;
#ifdef UNUSED_IDE_LIB_CODE
  m_contextmgr = ctxt;
#endif // UNUSED_IDE_LIB_CODE
}

/** 119334 do some additional configuration for the command 
    processor. This will enable the processor to identify and
    change the menubar undo,redo buttons and change their text
    according to context.
    @param menu  the pointer to the edit menu
    @param undo_id  undo buttons id (default is wxID_UNDO)
    @param redo_id  redo buttons id (default is wxID_REDO)
    @return  returns true if successful, false if there is no command processor.
*/ 
int ewDocManager::ConfigureCommandProcessor( wxMenu* menu, int undo_id, int redo_id )
{
  ewCommandProcessor *cpr = GetCommandProcessor();
  if (cpr)
    { 
      cpr->SetEditMenu (menu);
      cpr->SetCustomMenuIds ( undo_id, redo_id );
      return true;
    }
  return false;
}


// ewDOCVIEW_ANY look at all types 
ewDocument *ewDocManager::FindDocument( const wxString& name, ewTemplateType optionaltype )
{
  int ii=0;
  ewDocument* currentDoc = NULL;
  for (ii = 0; ii < GetDocuments().GetCount(); ++ii)
    {
      currentDoc = (ewDocument*)(GetDocuments().Item(ii)->GetData());
      if (currentDoc)
	{
	  if (name.Cmp(currentDoc->GetFilename()) == 0)
	    {
	      if (optionaltype == ewDOCVIEW_ANY )   return currentDoc; 
	      else if ( currentDoc->GetDocumentTemplate()->GettemplateType() == optionaltype ) 
		return currentDoc;
	    }
	}
    }
  return NULL;
}

// Used for the initial onidle once the x windowID has been determined
void ewDocManager::RegisterObjects( )
{
  for (int ii = 0; ii < GetDocuments().GetCount(); ++ii)
    {
      ewDocument* currentDoc = (ewDocument*)(GetDocuments().Item(ii)->GetData());
      if (currentDoc)
	  {	
		currentDoc->RegisterObjects();
	  }
    }
}
// Used for the exit
void ewDocManager::UnregisterObjects( )
{
  for (int ii = 0; ii < GetDocuments().GetCount(); ++ii)
    {
      ewDocument* currentDoc = (ewDocument*)(GetDocuments().Item(ii)->GetData());
      if (currentDoc)
	  {	
		currentDoc->UnregisterObjects();
	  }
    }
}

const char * UnisonTPNotifyAction(EV_TP_NOTIFY_TY nt_notify)
{
  switch(nt_notify)
  {
    case EV_TP_NT_LOADBOARD:
      return "EV_TP_NT_LOADBOARD";
      break;
    case EV_TP_NT_FLOW:
      return "EV_TP_NT_FLOW";
      break;
    case EV_TP_NT_TRIG:
      return "EV_TP_NT_TRIG";
      break;
    case EV_TP_NT_QDIAG:
      return "EV_TP_NT_QDIAG";
      break;
    case EV_TP_NT_PATLOAD:
      return "EV_TP_NT_PATLOAD";
      break;
    case EV_TP_NT_ENDPATLOAD:
      return "EV_TP_NT_ENDPATLOAD";
      break;
    case EV_TP_NT_BREAK:
      return "EV_TP_NT_BREAK";
      break;
    case EV_TP_NT_COUNTER:
      return "EV_TP_NT_COUNTER";
      break;
    case EV_TP_NT_DEBUG_UPDATE:
      return "EV_TP_NT_DEBUG_UPDATE";
      break;
    case EV_TP_NT_STARTCAL:
      return "EV_TP_NT_STARTCAL";
      break;
    case EV_TP_NT_ENDCAL:
      return "EV_TP_NT_ENDCAL";
      break;
    case EV_TP_NT_RESET:
      return "EV_TP_NT_RESET";
      break;
    case EV_TP_NT_START:
      return "EV_TP_NT_START";
      break;
    case EV_TP_NT_STARTRESOLVE:
      return "EV_TP_NT_STARTRESOLVE";
      break;
    case EV_TP_NT_ENDRESOLVE:
      return "EV_TP_NT_ENDRESOLVE";
      break;
    case EV_TP_NT_STOP:
      return "EV_TP_NT_STOP";
      break;
    case EV_TP_NT_SHOW_STATE:
      return "EV_TP_NT_SHOW_STATE";
      break;
    case EV_TP_NT_TESTID:
      return "EV_TP_NT_TESTID";
      break;
    case EV_TP_NT_START_CT_LINK:
      return "EV_TP_NT_START_CT_LINK";
      break;
    case EV_TP_NT_END_CT_LINK:
      return "EV_TP_NT_END_CT_LINK";
      break;
    case EV_TP_NT_CONFIG:
      return "EV_TP_NT_CONFIG";
      break;
    case EV_TP_NT_SERIAL:
      return "EV_TP_NT_SERIAL";
      break;
    case EV_TP_NT_WAFERMAP:
      return "EV_TP_NT_WAFERMAP";
      break;
    case EV_TP_NT_BINMAP:
      return "EV_TP_NT_BINMAP";
      break;
    case EV_TP_NT_PROFILER:
      return "EV_TP_NT_PROFILER";
      break;
    case EV_TP_NT_PATTERNMAP:
      return "EV_TP_NT_PATTERNMAP";
      break;
    case EV_TP_NT_LIMITTABLE:
      return "EV_TP_NT_LIMITTABLE";
      break;

    case EV_TP_NT_STARTLIBCOMPILE:
      return "EV_TP_NT_STARTLIBCOMPILE";
      break;
    case EV_TP_NT_ENDLIBCOMPILE:
      return "EV_TP_NT_ENDLIBCOMPILE";
      break;
    case EV_TP_NT_STARTSUBFLOWDESTROY:
      return "EV_TP_NT_STARTSUBFLOWDESTROY";
      break;
    case EV_TP_NT_ENDSUBFLOWDESTROY:
      return "EV_TP_NT_ENDSUBFLOWDESTROY";
      break;
    case EV_TP_NT_STARTBATCH:
      return "EV_TP_NT_STARTBATCH";
      break;
    case EV_TP_NT_ENDBATCH:
      return "EV_TP_NT_ENDBATCH";
      break;
  }
  return NULL;
};


bool ewDocManager::OnClientMessage(void * client_obj_ptr, int16 message1, int16 message2,
							       int16 message3, int16 message4, int16 message5)
{
    bool wasHandled = false;
    
    UnisonFrame* uframe =  UnisonGetFrame();
    if (wxIsBusy()) wxEndBusyCursor(); // this might be a little loosy goosy, but if we're getting client messages,
                                       // I'm going to be safer saying that the spawn is done even if I haven't
                                       // gotten the EV_CHANGE_CURSOR client message.
                                       // 
    if (message2 ==EV_BEGIN_ACTIONS )
    {
      if(GetEwdvDebug() & EWDV_DEBUG_04)
      {
        wxLogMessage(wxT("ewDocManager::OnClientMessage() message1=%d %s  message2=%d  message3=%d  message4=%d  message5=%d"), 
                   message1, EV_Name_ev_action(message1), message2, message3, message4, message5);
      }
      UnisonSetOverlay(true);
      wasHandled = true;
      return wasHandled;
    }
    else if (message2 == EV_END_ACTIONS ) // suppose to reanimate object zapped via overlay 
    {
      if(GetEwdvDebug() & EWDV_DEBUG_04)
      {
        wxLogMessage(wxT("ewDocManager::OnClientMessage() message1 = %d %s message2 = %d message3 = %d message4 = %d message5 = %d"), 
                   message1, EV_Name_ev_action(message1), message2, message3, message4, message5);
      }
      UnisonSetOverlay(false);
      UpdateAllViews((wxObject*)exVIEW_REASON_GLOBAL_REFRESH);
      wasHandled = true;
      return wasHandled;
    }
    if(uframe->IsOverlay())
    {
      if(GetEwdvDebug() & EWDV_DEBUG_04)
      {
        // ignore all other goings on until the all clear has been lifted
        wxLogMessage(wxT("ewDocManager::OnClientMessage(IGNORED) message1 = %d %s message2 = %d message3 = %d message4 = %d message5 = %d"), 
                      message1, EV_Name_ev_action(message1), message2, message3, message4, message5);
      }
      return wasHandled;
    }

    // only the frame OnClientMessage will deal with an EV_CHANGE and EV_QUIT messages
    if (uframe && (message1 == EV_CHANGE || message1 == EV_QUIT) && 
        uframe->OnClientMessage(client_obj_ptr, message1, message2, message3, message4, message5))
    {
      return true;
    }

    if(uframe)
    {
      // make sure to call SetDisplaySite before anything gets updated!
      uframe->OnClientMessage(client_obj_ptr, message1, message2, message3, message4, message5);
    }

    // let the individual documents handle what they can first
    for(int ii = 0; ii < GetDocuments().GetCount(); ++ii)
    {
      ewDocument* currentDoc = (ewDocument*)(GetDocuments().Item(ii)->GetData());
      if(currentDoc)
      {  
        if(currentDoc->OnClientMessage(client_obj_ptr, message1, message2,message3, message4, message5))
        {
          wasHandled = true;
        }
      }
    }


    // the frame may need to deal will the updating of all menus
    if(uframe && message1 ==  EV_TEST_PROG)
    {

      if(GetEwdvDebug() & EWDV_DEBUG_04)
        {

          wxLogMessage(wxT("ewDocManager::OnClientMessage() message1 = %d %s message2 = %d message3 = %d message4 = %d message5 = %d"), 
                       message1, EV_Name_ev_action(message1), message2, message3, message4, message5);
        }

        switch( message2)
        {
          case EV_TP_NT_ENDLIBCOMPILE:
          {
            // we get this message before the process terminates
            UnisonCompileDone(true); // do it here so the editors know that compile is done.
          
            // this is to update the dirty flag
            UpdateAllViews((wxObject*)exVIEW_REASON_COMPILE_STATUS);        
            UpdateMenu();
            UpdateToolbars();
          }
          break;

          case EV_TP_NT_SHOW_STATE:
          case EV_TP_NT_BREAK:
          case EV_START_OF_TEST:
          case EV_END_OF_TEST:
            if(GetEwdvDebug() & EWDV_DEBUG_04)
            {
              wxLogMessage(wxT("ewDocManager::OnClientMessage received message2 = %s : %d and is updating menus and toolbars"),
                           DeciperNTProgMessage(message2).c_str(),
                           message2);
            }
              UpdateMenu();
              UpdateToolbars();
              // so we have a clue of what is going on....
              if(message2 == EV_START_OF_TEST)
              {
                UnisonSetStatusText(wxT("Please wait. Testing in progress..."));
              }
              else if(message2 == EV_END_OF_TEST)
              {
                UnisonSetStatusText(wxT(""));
              }
          break;
          default:
            if(GetEwdvDebug() & EWDV_DEBUG_04)
             {
            wxLogMessage(wxT("ewDocManager::OnClientMessage received message2 = %s : %d not handled"),
                         DeciperNTProgMessage(message2).c_str(),message2);
            }
        }
    }

  return wasHandled;
}


// update broadcast with hint for context (the reason why) this
// implements a retrograde chain of command pattern.
// note : hints are really exVIEW_REASONs 
void ewDocManager::UpdateAllViews( wxObject *hint ) 
{

    if(GetEwdvDebug() & EWDV_DEBUG_01)
      {
        wxLogMessage(wxT("ewDocManager::UpdateAllViews(%td) "), (uintptr_t)hint);
      }

  int ii = 0;
  for ( ii = 0; ii < GetDocuments().GetCount(); ++ii)
    {
      ewDocument* currentDoc = (ewDocument*)(GetDocuments().Item(ii)->GetData());
      if (currentDoc)
	currentDoc->UpdateAllViews (NULL, hint);
    }
}

/// returns internal debugging value
unsigned char ewDocManager::GetEwdvDebug() const 
{
  return m_ewdvdebug;
}

/// sets the internal debugging value
void ewDocManager::SetEwdvDebug(unsigned char value ) 
{
  m_ewdvdebug = value;
}

// 2012-04-18 MEM 142201 Added the detectedExternalMod so that this function can let the callers
// know that a window has been open. Added the allowRefresh so that the callers can tell this
// function whether functions that it calls can touch shared memory.
// Detect externaly modified source code
bool ewDocManager::DetectExternalyModifiedDocs(bool& detectedExternalMod, bool allowRefresh)
{
	bool bCanceled = false; 
	wxList::compatibility_iterator node = m_docs.GetFirst();

	while (node) {
		ewDocument *doc = (ewDocument *)node->GetData();

		if (doc)
			bCanceled |= doc->DetectExternalModification(detectedExternalMod, allowRefresh);

		node = node->GetNext();
	}
	return bCanceled;
}

// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
