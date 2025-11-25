//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
// Author: Val  Greene
// Module: xbin.cxx
// Created: Jun 02, 2005
// Description:  source code for the re-engineered docview
//   framework to make the core be non-file based.
//

#ifndef EWDOCVIEWH
#endif
 
 
#ifndef _WX_APP_H_BASE_
#include "wx/app.h"
#endif
#ifndef   _WX_CONFBASE_H_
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
#ifndef UNISON_FRAMEWORK_H
#include <UnisonFramework.h>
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


// 144532 vsargsya 2012-03-12 the following header file is included for wxFileName usage 
#ifndef _WX_FILENAME_H_
#include "wx/filename.h"
#endif

bool ewContext::IsTrivial() const
{
  return  (GetContextData() == NULL && GetContextType() == EW_CONTEXT_TYPE_NONE);
}

bool ewContext::SameAs(const ewContext & other) const
{
  if ( GetContextType() == EW_EVOBJECT_CONTEXT_TYPE )
    {
      if(_context_data == other._context_data)
	{
	  return true;
	}
    }
  else if ( GetContextType() == EW_STRING_CONTEXT_TYPE )
    {
      if ( m_string == other.m_string )
	{
	  return true;
	}
    }
  return false;
}


/// converts the data pointer to a BaseSymbol if type is EW_EVOBJECT_CONTEXT_TYPE else returns NULL
BaseSymbol * ewContext::GetBaseSymbol()
{
  if(m_context_type == EW_EVOBJECT_CONTEXT_TYPE)
  {
    return (BaseSymbol*)_context_data;
  }
  return NULL;
}

// 125883 returns the string if the right type.
const char* ewContext::GetString() const
{
  if ( GetContextType() == EW_STRING_CONTEXT_TYPE && !m_string.empty()) 
    return (const char*) m_string.c_str(); 
  else return NULL;
}

// ----------------------------------------------------------------------------
// wxWidgets macros
// ----------------------------------------------------------------------------

IMPLEMENT_ABSTRACT_CLASS(ewDocument, wxEvtHandler)
 
// ----------------------------------------------------------------------------
// Definition of ewDocument
// ----------------------------------------------------------------------------

ewDocument::ewDocument(ewDocument *parent) 
  : m_documentViews(),
    m_documentFile(),
    m_documentTitle(), 
    m_documentTypeName(),
    m_documentTemplate((ewDocTemplate *)NULL),
    m_documentModified(false),
    m_documentParent(parent),
    m_commandProcessor((ewCommandProcessor*)NULL),
    m_savedYet(false),
    load_timeval(),
    lastsave_timeval(),
    lastwrite_timeval(),
    m_needs_service(false)
{
#if 0
// 144532 vsargsya 2012-03-12 the following line should be removed
// since the new file has not load_timeval here
	load_timeval = wxDateTime::Now();
#endif
}

bool ewDocument::DeleteContents()
{
  return true;
}

ewDocument::~ewDocument()
{
  DeleteContents();
  
  //   if (m_commandProcessor) -- 119334 docmanager now owns this object
  //     delete m_commandProcessor;
  
  if (GetDocumentManager())
    GetDocumentManager()->RemoveDocument(this);
  
  // Not safe to do here, since it'll invoke virtual view functions
  // expecting to see valid derived objects: and by the time we get here,
  // we've called destructors higher up.
  // DeleteAllViews();
}


void ewDocument::SetContext(const ewContext& context)
{
  _context.SetContext(context.GetContextData(), context.GetContextType(), context.GetBaseSymbolType(), context.GetString() );
}
void ewDocument::SetContext(const ewContext* context)
{
  if(context)
  {
    _context.SetContext(context->GetContextData(), context->GetContextType(), context->GetBaseSymbolType(), context->GetString());
  }
}



ewTemplateType ewDocument::GettemplateType() const 
{ 
  return m_documentTemplate?m_documentTemplate->GettemplateType() : ewDOCVIEW_UNKNOWN; 
}

/** Closes the document, by calling OnSaveModified and then 
    (if this returned true) OnCloseDocument. This does not normally
    delete the document object: use DeleteAllViews to do this implicitly.
*/
bool ewDocument::Close()
{
  //fprintf ( stderr, "ewDocument::Close()\n" );
  if (OnSaveModified())
    return OnCloseDocument();
  else
    return false;
}


/** The default implementation calls DeleteContents (an empty 
    implementation) sets the modified flag to false. Override 
    this to supply additional behaviour when the document is 
    closed with Close.
*/
bool ewDocument::OnCloseDocument()
{
  //fprintf ( stderr, "ewDocument::OnCloseDocument()\n" );
  // Tell all views that we're about to close
  NotifyClosing();
  DeleteContents();
  Modify(false);
  return true;
}

/** method to lookup a view based on the declared wxWindow VG
 @param win  pointer to the window of interest
 @return returns the view associated with the window pointer
*/
ewView *ewDocument::GetViewByWindow( wxWindow *win )  // VG
{
  const wxList::iterator end = m_documentViews.end();
  for ( wxList::iterator ii = m_documentViews.begin(); ii != end; ++ii )
    {
      ewView *view = (ewView *)*ii;
      //fprintf ( stderr, "ewDocument 0x%X ::GetViewByWindow(0x%X) compare 0x%X\n", this, win, view->GetWindow() );
      if ( view->GetWindow() == win )
	return view;
    }
  return NULL; 
}

/** Calls wxView::Close and deletes each view. Deleting the final view 
    will implicitly delete the document itself, because the wxView 
    destructor calls RemoveView. This in turns calls 
    wxDocument::OnChangedViewList, whose default implemention is to 
    save and delete the document if no views exist.
    
    Note that this implicitly deletes the document when the last view is
    deleted.
*/
bool ewDocument::DeleteAllViews()
{
  ewDocManager* manager = GetDocumentManager();
  

  // Make a copy of the view list because Close can remove items from
  // m_documentViews, invalidating the iterator.
  auto documentViewsCopy = m_documentViews;

  const wxList::iterator end = documentViewsCopy.end();
  for ( wxList::iterator i = documentViewsCopy.begin(); i != end; i++ )
    {
      ewView *view = (ewView *)*i;
      if ( !view->Close() ) return false;
      delete view;
    }
    if (manager && manager->GetDocuments().Member(this))
      manager->RemoveDocument(this);
  return true;
}


/** A convenience function to get the first view for a document, 
    because in many cases a document will only have a single view.
*/
ewView *ewDocument::GetFirstView() const
{
  if (m_documentViews.GetCount() == 0)
    return (ewView *) NULL;
  return (ewView *)m_documentViews.GetFirst()->GetData();
}

/** Gets a pointer to the associated document manager. */
ewDocManager *ewDocument::GetDocumentManager() const
{
  return (m_documentTemplate ? m_documentTemplate->GetDocumentManager() : (ewDocManager*) NULL);
}

/** The default implementation calls OnSaveModified and
    DeleteContents, makes a default title for the document, 
    and notifies the views that the filename (in fact, the 
    title) has changed. 
*/
bool ewDocument::OnNewDocument()
{
  if (!OnSaveModified())
    return false;
  
  if (OnCloseDocument()==false) return false;
  DeleteContents();
  Modify(false);
  SetDocumentSaved(false);
  
  wxString name;
  GetDocumentManager()->MakeDefaultName(name);
  SetTitle(name);
  SetFilename(name, true);
  
  return true;
}

/** Saves the document by calling OnSaveDocument if there 
    is an associated filename, or SaveAs if there is no 
    filename.
*/
bool ewDocument::Save()
{
  //  fprintf ( stderr, " ewDocument::Save()\n" );

  if (!IsModified() && m_savedYet )
    {
//       fprintf ( stderr, " ewDocument::Save() modified = %s savedyet = %s, returning true\n", 
// 		IsModified()? "true":"false", m_savedYet ? "true":"false");      
      return true;
    }
  
    /// I maintain that this clause is a bug in the wx docview system, if I load an
    /// existing file, and modify it, I should be able to Save() it without SaveAs 
    /// getting in my face (except overwrite and filetimemodified) just because
    /// I havent "m_savedYet" yet. I Can see where it is a new file, this should 
    /// happen, but not an existing file. Maybe the bug is that a new file should
    /// make m_savedYet false, and loading a file should set it to true.
    
  if ( m_documentFile.empty() || !m_savedYet )
    {
//       fprintf ( stderr, " ewDocument::Save() docfileempty = %s savedyet = %s,returning SaveAs() \n", 
// 		m_documentFile.empty() ? "true":"false", m_savedYet ? "true":"false");
      return SaveAs();
    }

  return OnSaveDocument(m_documentFile);
}

/** Prompts the user for a file to save to, and then calls 
    OnSaveDocument. 
*/
bool ewDocument::SaveAs()
{
  ewDocTemplate *docTemplate = GetDocumentTemplate();
  if (!docTemplate)
    return false;
  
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

  // SPR 125521 2009-06-03 MEM 
  wxString directoryName = ::wxPathOnly(GetFilename());
  UnisonFrame * frame = UnisonGetFrame();

  if(directoryName.IsEmpty() && frame)
  {
    // if we don't supply a directory, the working directory will be used. That's not
    // what will be wanted.
    directoryName = frame->GetLastDirectory();
  }
  wxString tmp = wxEmptyString;

  // 2009-09-16 MEM changed from wxFileSelector so that we don't have the gtk problem
  wxGenericFileDialog dfile(GetDocumentWindow(), wxT("Save as"),directoryName, wxFileNameFromPath(GetFilename()), 
                            filter, wxFD_SAVE|wxFD_OVERWRITE_PROMPT,  wxDefaultPosition);
  if(dfile.ShowModal() == wxID_OK)
  {
    tmp = dfile.GetPath();
  }
  if (tmp.empty())
    return false;
  
  wxString fileName(tmp);
  wxString path, name, ext;
  wxSplitPath(fileName, & path, & name, & ext);
  
  // the user didnt type in an extension, add one based upon
  // the doc's template type.
  if (ext.empty())
    {
      // need to add exception here if the  
      // docTemplate->GetDefaultExtension() is '*'

      if ( !docTemplate->GetDefaultExtension().IsEmpty()
	   && docTemplate->GetDefaultExtension().Cmp ("*") != 0 )
	{
	  fileName += wxT(".");
	  fileName += docTemplate->GetDefaultExtension();
	}
    }

// 144532 vsargsya 2012-03-12 
	// check if the existing file is write protected or not when trying to replace the existing file with the new file
	if (wxFileName::FileExists(fileName)) 
	{
		if (!wxFileName::IsFileWritable(fileName))
		{
			wxMessageBox("Could not save the file:\n\n"+fileName + "\n\n Access denied. It is read-only.",
						 wxTheApp->GetAppName().empty() ? "File error" : wxTheApp->GetAppName(), 
						 wxOK | wxICON_ERROR, GetDocumentWindow());
			return false;
		}
	}
	// check if the directory is write protected or not when trying to save a new file into it 
	else if (!wxFileName::IsDirWritable(path)) 
	{
		wxMessageBox("Could not save the file:\n\n"+fileName + "\n\n Permission denied. Directory is read-only.",
				   wxTheApp->GetAppName().empty() ? "File error" : wxTheApp->GetAppName(), 
				   wxOK | wxICON_ERROR, GetDocumentWindow());
		return false;
	}

  if(frame && !path.IsEmpty())
  {
    frame->SetLastDirectory(path);
  }
  SetFilename(fileName);
  SetTitle(wxFileNameFromPath(fileName));
  
  // Notify the views that the filename has changed
  wxList::compatibility_iterator node = m_documentViews.GetFirst();
  while (node)
    {
      ewView *view = (ewView *)node->GetData();
      view->OnChangeFilename();
      node = node->GetNext();
    }
  
  // Files that were not saved correctly are not added to the FileHistory.
  if (!OnSaveDocument(m_documentFile))
    return false;
  
  // A file that doesn't use the default extension of its document template cannot be opened
  // via the FileHistory, so we do not add it.
  if (docTemplate->FileMatchesTemplate(fileName))
    {
      GetDocumentManager()->AddFileToHistory(docTemplate->GetHistoryId(), fileName);
    }
  else
    {
      // The user will probably not be able to open the file again, so
      // we could warn about the wrong file-extension here.
    }
  // MEM 2009-03-31 we've saved this so, make sure we set the flag
  // I added this b/c OnSaveDocument could go off to a derived class and not get set
  m_savedYet = true;
  return true;
}

/** Constructs an output file stream for the given filename (which 
    must not be empty), and calls SaveObject. If SaveObject returns 
    true, the document is set to unmodified; otherwise, an error
    message box is displayed.
*/
bool ewDocument::OnSaveDocument(const wxString& file)
{
//   fprintf ( stderr,"ewDocument::OnSaveDocument(%s)", file.c_str() ); 
  if ( !file )
    return false;
  
  if ( !DoSaveDocument(file) )
    return false;
  
  Modify(false);
  SetFilename(file);
  SetDocumentSaved(true);
  lastsave_timeval = wxDateTime::Now(); // tag time VG 
  m_savedYet = true; /// set this -- missing from wxDocView!
  return true;
}


/** Prompts the user for a export file to save to, and then calls 
    OnExportDocument. The export formats are determined by
    the view ??? 
*/
bool ewDocument::Export()
{
  ewDocTemplate *docTemplate = GetDocumentTemplate();
  if (!docTemplate)
    return false;

#if 0
/// build a list of extensons we can export to here instead of doing this :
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

#endif // if 0

  /// build a list of extensons we can export to here
  wxString filter = docTemplate->GetFileFilter() ;
   
  /// Get directory path
  wxString directoryName = wxEmptyString;
  UnisonFrame * frame = UnisonGetFrame();

  if(frame) directoryName = frame->GetLastDirectory();

  // 2009-09-16 MEM changed from wxFileSelector so that we don't have the gtk problem
  wxGenericFileDialog dfile(GetDocumentWindow(), wxT("Export"), directoryName, 
                             wxFileNameFromPath(GetFilename()), 
                             filter, wxFD_SAVE|wxFD_OVERWRITE_PROMPT,  wxDefaultPosition);

  wxString tmp = wxEmptyString;
  if(dfile.ShowModal() == wxID_OK)
  {
    tmp = dfile.GetPath();
  }
  else
     return false;     // User canceled

  // Save the user's last directory
  if (frame) frame->SetLastDirectory(dfile.GetDirectory());

  // attempt to export file 
  if (!OnExportDocument(tmp))
    return false;

  return true; // were good.
}

/** Constructs an output file stream for the given filename (which 
    must not be empty), and calls ExportObject.  The current document
    does not change state in an export operation, it only saves
    the contents in a different form than the docTemplate.
*/
bool ewDocument::OnExportDocument(const wxString& file)
{
//   fprintf ( stderr,"ewDocument::OnExportDocument(%s)", file.c_str() ); 

  if ( file.IsEmpty() )
    return false;
  
  if ( !DoExportDocument(file) )
    return false;

  return true;
}



/** Constructs an input file stream for the given filename 
    (which must not be empty), and calls LoadObject. If LoadObject 
    returns true, the document is set to unmodified; otherwise, an 
    error message box is displayed. The document's views are notified 
    that the filename has changed, to give windows an opportunity to 
    update their titles. All of the document's views are then updated.
*/
bool ewDocument::OnOpenDocument(const wxString& file)
{
  // fprintf ( stderr, "ewDocument::OnOpenDocument(%s)\n", file.c_str() );   
  
  if (!OnSaveModified())
    { 
      // fprintf ( stderr, "ewDocument::OnOpenDocument(%s) !OnSaveModified()\n", file.c_str() );   
      return false;
    }
  if ( !DoOpenDocument(file) )
    {
      // fprintf ( stderr, "ewDocument::OnOpenDocument(%s) !DoOpenDocument(file)\n", file.c_str() );   
      return false;
    }
  SetFilename(file, true);
  Modify(false);
  SavedYet(true); // fix docview save chain  
  UpdateAllViews();
  
  return true;
}

#if wxUSE_STD_IOSTREAM
wxSTD istream& ewDocument::LoadObject(wxSTD istream& stream)
#else
  wxInputStream& ewDocument::LoadObject(wxInputStream& stream)
#endif
{
  return stream;
}

#if wxUSE_STD_IOSTREAM
wxSTD ostream& ewDocument::SaveObject(wxSTD ostream& stream)
#else
  wxOutputStream& ewDocument::SaveObject(wxOutputStream& stream)
#endif
{
  return stream;
}

bool ewDocument::Revert()
{
  return false;
}


/** Get title, or filename if no title, else unnamed */
bool ewDocument::GetPrintableName(wxString& buf) const
{
  if (!m_documentTitle.empty())
    {
      buf = m_documentTitle;
      return true;
    }
  else if (!m_documentFile.empty())
    {
      buf = wxFileNameFromPath(m_documentFile);
      return true;
    }
  else
    {
      buf = _("unnamed");
      return true;
    }
}

/** Intended to return a suitable window for using as a parent for 
    document-related dialog boxes. By default, uses the frame 
    associated with the first view. 
*/
wxWindow *ewDocument::GetDocumentWindow() const
{
  ewView *view = GetFirstView();
  if (view)
    return view->GetWindow();
  else
    return wxTheApp->GetTopWindow();
}

// default for handling a client message is to do nothing and return false
bool ewDocument::OnClientMessage(void * WXUNUSED(client_obj_ptr), 
							 int16 WXUNUSED(message1), int16 WXUNUSED(message2),
							 int16 WXUNUSED(message3), int16 WXUNUSED(message4), 
							 int16 WXUNUSED(message5))
{
    bool wasHandled = false;
	return wasHandled;
}

/** 
    Override this function if you want a different (or no) 
    command processor to be created when the document is created.
    By default, it returns an instance of wxCommandProcessor.
    
    119334 changes this behavior, there is now a single command
    processor that is owned by the ewDocManager. So this command 
    now only returns that command processer instead of creating
    a new one.
*/
ewCommandProcessor *ewDocument::OnCreateCommandProcessor()
{
  ewDocManager *dman = GetDocumentManager();
  if (dman)
    return dman->GetCommandProcessor();
  return NULL;
}

/**
   returns the command processor that is owned by the ewDocManager,
   as per 119334.
*/
ewCommandProcessor *ewDocument::GetCommandProcessor() const
{
  ewDocManager *dman = GetDocumentManager();
  if (dman)
    return dman->GetCommandProcessor();
  return NULL;
}  

/** 119334 makes this method obselete, it is left here for 
    compatibility reasons.
*/
void ewDocument::SetCommandProcessor(ewCommandProcessor * ) 
{
//   fprintf ( stderr, "ewDocument::SetCommandProcessor(0x%X) called\n",
// 	    (int)proc );   
}


/**   true if safe to close
      If the document has been modified, prompts the user to ask if 
      the changes should be changed. If the user replies Yes, the Save 
      function is called. If No, the document is marked as unmodified 
      and the function succeeds. If Cancel, the function fails.
*/
bool ewDocument::OnSaveModified()
{
  if (IsModified())
    {
      wxString title;
      GetPrintableName(title);
      
	  wxString msgTitle("Unsaved changes");
      
      wxString prompt;
      prompt.Printf(_("Do you want to save changes to document %s?"),
		    (const wxChar *)title);
      int res = wxMessageBox(prompt, msgTitle,
			     wxYES_NO|wxCANCEL|wxICON_QUESTION,
			     GetDocumentWindow());
      if (res == wxNO)
        {
	  Modify(false);
	  return true;
        }
      else if (res == wxYES)
	return Save();
      else if (res == wxCANCEL)
	return false;
    }
  return true;
}

bool ewDocument::Draw(wxDC& WXUNUSED(context))
{
  return true;
}

bool ewDocument::AddView(ewView *view)
{
  if (!m_documentViews.Member(view))
    {
      m_documentViews.Append(view);
      OnChangedViewList();
    }
  return true;
}

bool ewDocument::RemoveView(ewView *view)
{
  (void)m_documentViews.DeleteObject(view);
  OnChangedViewList();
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
bool ewDocument::OnCreate(const wxString& path, signed int userflags)
{
	// 144532 vsargsya 2012-03-12 Initialize load_timeval here if the path not empty which means the file exists
	if (!path.IsEmpty()) 
		load_timeval = wxDateTime::Now();

  if (GetDocumentTemplate()->CreateView(this, userflags))
    return true;
  else
    return false;
}

/** Called after a view is added or removed.
    The default implementation deletes the document if
    there are no more views.
*/
void ewDocument::OnChangedViewList()
{
  if (m_documentViews.GetCount() == 0)
    {
      if (OnSaveModified())
	{
   // MEM don't delete this here... it is difficult to find it again.
	 //  delete this;
	}
    }
}

/** Updates all views. If sender is non-NULL, does not 
    update this view. hint represents optional information to 
    allow a view to optimize its update.
*/
void ewDocument::UpdateAllViews(ewView *sender, wxObject *hint)
{
  wxList::compatibility_iterator node = m_documentViews.GetFirst();
  while (node)
    {
      ewView *view = (ewView *)node->GetData();
      if (view != sender)
	view->OnUpdate(sender, hint);
      node = node->GetNext();
    }
}

void ewDocument::NotifyClosing()
{
  wxList::compatibility_iterator node = m_documentViews.GetFirst();
  while (node)
    {
      ewView *view = (ewView *)node->GetData();
      view->OnClosingDocument();
      node = node->GetNext();
    }
}

void ewDocument::SetFilename(const wxString& filename, bool notifyViews)
{
  m_documentFile = filename;
  if ( notifyViews )
    {
      // Notify the views that the filename has changed
      wxList::compatibility_iterator node = m_documentViews.GetFirst();
      while (node)
        {
	  ewView *view = (ewView *)node->GetData();
	  view->OnChangeFilename();
	  node = node->GetNext();
        }
    }
}

bool ewDocument::DoSaveDocument(const wxString& file)
{
  // fprintf ( stderr,"ewDocument::DoSaveDocument(%s)", file.c_str() ); 

  wxString msgTitle;
  if (!wxTheApp->GetAppName().empty())
    msgTitle = wxTheApp->GetAppName();
  else
    msgTitle = wxString(_("File error"));
  
#if wxUSE_STD_IOSTREAM
  wxSTD ofstream store(file.mb_str());
  if (store.fail() || store.bad())
#else
    wxFileOutputStream store(file);
  if (store.GetLastError() != wxSTREAM_NO_ERROR)
#endif
    {
      (void)wxMessageBox(_("Sorry, could not open this file for saving."),
			 msgTitle, wxOK | wxICON_EXCLAMATION,
			 GetDocumentWindow());
      // Saving error
      return false;
    }
  if (!SaveObject(store))
    {
      (void)wxMessageBox(_("Sorry, could not save this file."),
			 msgTitle, wxOK | wxICON_EXCLAMATION,
			 GetDocumentWindow());
      // Saving error
      return false;
    }
  return true;
}

bool ewDocument::DoOpenDocument(const wxString& file)
{
  wxString msgTitle;
  if (!wxTheApp->GetAppName().empty())
    msgTitle = wxTheApp->GetAppName();
  else
    msgTitle = wxString(_("File error"));
  
#if wxUSE_STD_IOSTREAM
  wxSTD ifstream store(file.mb_str());
  if (store.fail() || store.bad())
#else
    wxFileInputStream store(file);
  if (store.GetLastError() != wxSTREAM_NO_ERROR)
#endif
    {
      (void)wxMessageBox(_("Sorry, could not open this file."), msgTitle, wxOK|wxICON_EXCLAMATION,
			 GetDocumentWindow());
      return false;
    }
#if wxUSE_STD_IOSTREAM
  LoadObject(store);
  if ( !store && !store.eof() )
#else
    int res = LoadObject(store).GetLastError();
  if ((res != wxSTREAM_NO_ERROR) &&
      (res != wxSTREAM_EOF))
#endif
    {
      (void)wxMessageBox(_("Sorry, could not open this file."), msgTitle, wxOK|wxICON_EXCLAMATION,
			 GetDocumentWindow());
      return false;
    }
  
  return true;
}

/** DoExportDocument is the method  that performs the export of
the document data to a file. the type of export is determined by
the extension of the file that gets here. If the extension is unknown,
post an error.
*/
bool ewDocument::DoExportDocument(const wxString& file)
{
  // fprintf ( stderr,"ewDocument::DoExportDocument(%s)", file.c_str() ); 

  wxString msgTitle;
  if (!wxTheApp->GetAppName().empty())
    msgTitle = wxTheApp->GetAppName();
  else
    msgTitle = wxString(_("Export error"));

   (void)wxMessageBox(_("No Export formats defined."),
			 msgTitle, wxOK | wxICON_EXCLAMATION,
			 GetDocumentWindow());


   return false;
}


// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
