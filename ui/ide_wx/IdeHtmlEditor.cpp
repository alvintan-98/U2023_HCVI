/////////////////////////////////////////////////////////////////////////////
// Name:        IdeStcEditor.h
// Purpose:     Styled text Ctrl editor
// Author:      Val Greene
// Licence:	wxWindows Licence
/////////////////////////////////////////////////////////////////////////////
 
#ifndef IDEHTMLEDITOR_H
#include "IdeHtmlEditor.h"
#endif

#ifndef IDEFRAME_H
#include "IdeFrame.h"
#endif


IMPLEMENT_DYNAMIC_CLASS(IdeHtmlView, ewView)

/// @warn REQUIRED to establish the focus control
BEGIN_EVENT_TABLE ( HtmlWindow, wxHtmlWindow )
  EVT_SET_FOCUS(              HtmlWindow::OnFocusWindow)  // who has the focus?
  EVT_FIND( wxID_ANY,         IdeHtmlView::OnFind ) // find implementation
  EVT_FIND_NEXT(wxID_ANY,     IdeHtmlView::OnFind )
  EVT_FIND_CLOSE(wxID_ANY,    IdeHtmlView::OnFind )
END_EVENT_TABLE ()

HtmlWindow::HtmlWindow(ewView *vv, 
		     wxWindow *parentTab, 
		     const wxPoint&, 
		     const wxSize&, 
		     signed int )
  : wxHtmlWindow (parentTab),
    m_view (vv)
{
}

void HtmlWindow::OnFocusWindow( wxFocusEvent &  ) 
{ 
 // wxWindow *eventobject = (wxWindow*)event.GetEventObject();  
  // tell the docmanager that this is the focused view
  ewView *viewx = GetView();
  if (viewx )
    {
      ewDocManager *edm = viewx->GetDocumentManager();
      if (edm)
	{
	  edm->ActivateView( viewx, true ); 
// 	  wxLogMessage( wxT("HtmlWindow::OnFocusWindow(%s) %s (%s), Activated view. "),
// 			(event.GetEventType() == wxEVT_SET_FOCUS ) ? "SET_FOCUS" : "KILL_FOCUS",
// 			eventobject ? (eventobject->GetName().IsEmpty() ?
// 				       "None" : eventobject->GetName().c_str()) : "nix",
// 			eventobject ? eventobject->GetClassInfo()->GetClassName(): "None"
// 			);
	}
    }
}

IdeHtmlView::IdeHtmlView(): ewView()
{
  m_parent = (wxWindow *)NULL; 
  m_html = (HtmlWindow *)NULL; 
}

IdeHtmlView::~IdeHtmlView() 
{
}

/** OnCreate()  ewDocManager or ewDocument creates a ewView via an
    ewDocTemplate. Just after the ewDocTemplate creates the ewView, 
    it calls ewView::OnCreate. In its OnCreate member function, the
    ewView can create a ewDocChildFrame or a derived class. This 
    ewDocChildFrame provides user interface elements to view and/or 
    edit the contents of the ewDocument. By default, simply returns 
    true. If the function returns false, the view will be deleted. 
*/
bool IdeHtmlView::OnCreate( ewDocument *doc, signed int ) // flags)
{
  bool addpageselect = false;
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  if (frame && frame->GetSettings())
     addpageselect = frame->GetSettings()->GetBool("/Aui/AddPageSelect");
  
  // exception code :  if the doc == IdeHelpDocument, dock it into the console farm
  int docking_area = IDE_EDITORFARM;

  // val says this manifestation will go away once this is rewritten.
  if ( doc->IsKindOf(CLASSINFO(IdeHelpDocument )))
  {
    docking_area = IDE_CONSOLEFARM;
    addpageselect = false;
  }
  // we'll need a better api for this...
  wxAuiNotebook *editorfarm = (wxAuiNotebook *)wxWindow::FindWindowById(docking_area);
  if (editorfarm && doc )
    {
      m_html = new HtmlWindow(this, editorfarm, wxDefaultPosition, wxDefaultSize, 0 ); // m_parent
      if (m_html)
	{
	  SetWindow(m_html);
	  wxString title;
	  doc->GetPrintableName(title);
	  editorfarm->AddPage( m_html, title, addpageselect ); 
          ChangeAuiBitmap( EwIconHtml );
	  return true; // success
	}
    }
  return false; // didnt work
}


/** Override this function to render the view on the given device context. */
void IdeHtmlView::OnDraw(wxDC *)
{
}

/** Called when the view should be updated. sender is a pointer to 
    the view that sent the update request, or NULL if no single view 
    requested the update (for instance, when the document is opened).
    hint is as yet unused but may in future contain application-specific
    information for making updating more efficient.
*/
void IdeHtmlView::OnUpdate(ewView *, wxObject *)
{
}

///< for aui gui changes 
void IdeHtmlView::ChangeAuiTitle( const wxString &str )  
{
   // lookup just wtf this things is...
    wxAuiNotebook* ctrl = (wxAuiNotebook*)m_html->GetParent();
    if (ctrl && GetWindow() != NULL )
      {
	int page = ctrl->GetPageIndex(m_html);
	if ( page >= 0 )
	  {
	      ctrl->SetPageText ( page, str );
	  }
      }
}

void IdeHtmlView::ChangeAuiBitmap( ewViewIcons whichicon ) ///< for aui gui changes
{
    wxAuiNotebook* ctrl = (wxAuiNotebook*)m_html->GetParent();
    if (ctrl && GetWindow() != NULL )
      {
	int page = ctrl->GetPageIndex(m_html);
	if ( page >= 0 )
	  {
	    wxBitmap m_bitmap = wxNullBitmap;
	    switch (  whichicon )
	      {
	      case EwIconHtml : m_bitmap = wxBitmap( tab_html_xpm ); break;
	      default : break;
	      }
	    if ( !m_bitmap.IsOk() ) 
	      m_bitmap = wxArtProvider::GetBitmap( wxART_MISSING_IMAGE );
	    ctrl->SetPageBitmap  ( page, m_bitmap );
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
bool IdeHtmlView::OnClose(bool deleteWindow )
{
  if (!GetDocument()->Close())
    return false;

  Activate(false);

  if (deleteWindow)
  {
    // tell the aui to remove the page this view occupies
    wxAuiNotebook* ctrl = (wxAuiNotebook*)m_html->GetParent();
    if (ctrl && GetWindow() != NULL)
      {
	int page = ctrl->GetPageIndex(m_html);
	if ( page >= 0 )
	  {
	    ctrl->DeletePage(page);
	    SetWindow(NULL);
	    return true;
	  }
   }
//     delete m_parent;
//     return true;
  }
  return true;
}


void IdeHtmlView::OnFind(wxFindDialogEvent& event) // find event handlers 3-15-07 VG
{
  wxEventType type = event.GetEventType();

//   fprintf(stderr,"IdeHtmlView::OnFind() type=%d, flags=%d, id=%d, skipped=%d\n",
// 	  event.GetEventType(), event.GetFlags(), event.GetId(), event.GetSkipped() );

  if ( m_html && ( type == wxEVT_COMMAND_FIND || type == wxEVT_COMMAND_FIND_NEXT ) )
    {
#if 0 
      //this only exists in the findHtmlWindow class
      if ( m_html->FindString ( event.GetFindString(), 
				(event.GetFlags() & wxFR_MATCHCASE) == wxFR_MATCHCASE,
				true) == 0 ) // no match
	{
	  wxLogMessage( wxT("No more matches for %s"), event.GetFindString().c_str() );
	  wxBell();
	  wxMessageBox(_T("There are no more matches."), _T("Search"), wxOK);
	  m_html->ResetSearch();  
	}
#endif
    }
}

#include <wx/clipbrd.h>
#include <wx/dataobj.h>



/** @note the IMPLEMENT_DYNAMIC_CLASS(className, baseClassName) is
    used in a C++ implementation file to complete the declaration 
    of a class that has run-time type information, and whose 
    instances can be created dynamically.
 */
IMPLEMENT_DYNAMIC_CLASS(IdeHtmlDocument, ewDocument)

// Since text windows have their own method for saving to/loading from files,
// we override OnSave/OpenDocument instead of Save/LoadObject

/** Constructs an output file stream for the given filename (which must
    not be empty), and calls SaveObject. If SaveObject returns true, the
    document is set to unmodified; otherwise, an error message box is
    displayed.
*/
bool IdeHtmlDocument::OnSaveDocument( const wxString& ) // filename
{
  // doesnt need to implement save???
//     IdeHtmlView *view = (IdeHtmlView *)GetFirstView();
//     if (!view->GetEditor()->SaveFile(filename))
//         return false;
//     Modify(false);
    return true;
}


/** Constructs an input file stream for the given filename (which must 
    not be empty), and calls LoadObject. If LoadObject returns true, the
    document is set to unmodified; otherwise, an error message box is 
    displayed. The document's views are notified that the filename has 
    changed, to give windows an opportunity to update their titles. All 
    of the document's views are then updated.
 */
bool IdeHtmlDocument::OnOpenDocument(const wxString& filename)
{
    IdeHtmlView *view = (IdeHtmlView *)GetFirstView();
    if (!view->GetEditor()->LoadFile(filename))
        return false;

    SetFilename(filename, true);
    Modify(false);
    UpdateAllViews();
    return true;
}

/**   You may need to override this if your document view maintains
      its own record of being modified (for example if using wxTextWindow
      to view and edit the document).
      @return  true if the document has been modified since the
      last save, false otherwise.
*/
bool IdeHtmlDocument::IsModified(void) const
{
  // is read only - cant be modified ..
//   IdeHtmlView *view = (IdeHtmlView *)GetFirstView();
//   if (view && view->GetEditor())
//   {
//     return (ewDocument::IsModified() || view->GetEditor()->GetModify());
//   }
//   else
//     return ewDocument::IsModified();

  return false;
}

/** You may need to override this if your document view maintains its
    own record of being modified (for example if using wxTextWindow to
    view and edit the document).
    @param mod  Call with true to mark the document as modified
    since the last save, false otherwise. 
*/
void IdeHtmlDocument::Modify(bool mod)
{
  ///  IdeHtmlView *view = (IdeHtmlView *)GetFirstView();

    ewDocument::Modify(mod);

  /// @bug what to do about this! the STC has no DiscardEdits type function - do we care?
//   if (!mod && view && view->GetEditor())
//     view->GetEditor()->DiscardEdits();
//  wxTextCtrl::DiscardEdits() Resets the internal 'modified' flag as if the current edits had been saved.
}




/** @note the IMPLEMENT_DYNAMIC_CLASS(className, baseClassName) is
    used in a C++ implementation file to complete the declaration 
    of a class that has run-time type information, and whose 
    instances can be created dynamically.
 */
IMPLEMENT_DYNAMIC_CLASS(IdeHelpDocument, ewDocument)

// Since text windows have their own method for saving to/loading from files,
// we override OnSave/OpenDocument instead of Save/LoadObject

/** Constructs an output file stream for the given filename (which must
    not be empty), and calls SaveObject. If SaveObject returns true, the
    document is set to unmodified; otherwise, an error message box is
    displayed.
*/
bool IdeHelpDocument::OnSaveDocument( const wxString& ) // filename
{
  // doesnt need to implement save.
    return true;
}


/** Constructs an input file stream for the given filename (which must 
    not be empty), and calls LoadObject. If LoadObject returns true, the
    document is set to unmodified; otherwise, an error message box is 
    displayed. The document's views are notified that the filename has 
    changed, to give windows an opportunity to update their titles. All 
    of the document's views are then updated.
 */
bool IdeHelpDocument::OnOpenDocument(const wxString& )
{  
  // doesnt read a file ... 
  return true;
}

/**   You may need to override this if your document view maintains
      its own record of being modified (for example if using wxTextWindow
      to view and edit the document).
      @return  true if the document has been modified since the
      last save, false otherwise.
*/
bool IdeHelpDocument::IsModified(void) const
{
  // is read only - cant be modified.
  return false;
}

/** You may need to override this if your document view maintains its
    own record of being modified (for example if using wxTextWindow to
    view and edit the document).
    @param mod  Call with true to mark the document as modified
    since the last save, false otherwise. 
*/
void IdeHelpDocument::Modify(bool mod)
{
  ewDocument::Modify(mod);
}

void IdeHelpDocument::SetContextHtml ( const wxString &str ) 
{
  IdeHtmlView *view = (IdeHtmlView *)GetFirstView();
  if (view)
    view->GetEditor()->SetPage( str ); 
}

void IdeHelpDocument::SetContextText ( const wxString &str ) 
{
  IdeHtmlView *view = (IdeHtmlView *)GetFirstView();
  if (view)
    {
      wxString txt = wxString::Format ("<html><body>%s</body></html>", str.c_str() );
      view->GetEditor()->SetPage( txt ); 
    }
}

void IdeHelpDocument::ClearHelp () 
{
  IdeHtmlView *view = (IdeHtmlView *)GetFirstView();
  if (view)
    view->GetEditor()->SetPage( "<html><body></body></html>" ); 
}
