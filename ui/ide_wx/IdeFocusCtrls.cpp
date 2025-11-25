/////////////////////////////////////////////////////////////////////////////
// Name:        IdeFocusCtrls.h
// Purpose:     Controls which can accept ewDocView focus
// Author:      Val Greene
// Licence:	wxWindows Licence
/////////////////////////////////////////////////////////////////////////////
 
#ifndef IDEFOCUSCTRLS_H
#include "IdeFocusCtrls.h"
#endif

#ifndef TESTEDITOR_H
#include "TestEditor.h"
#endif


wxTreeItemId &get_toplevel_item ( wxTreeListCtrl *, const wxString &, wxTreeItemId & );


// BEGIN_EVENT_TABLE ( FocusDirTree, wxVirtualDirTreeCtrl )
//   EVT_SET_FOCUS( FocusDirTree::OnFocusWindow)  // who has the ewDocView focus?
// END_EVENT_TABLE ()

// void FocusDirTree::OnFocusWindow( wxFocusEvent & ) 
// { 
//   // wxWindow *eventobject = (wxWindow*)event.GetEventObject();  
//   //   wxLogMessage( wxT("FocusDirTree::OnFocusWindow(%s) %s (%s)"),
//   // 		(event.GetEventType() == wxEVT_SET_FOCUS ) ? "SET_FOCUS" : "KILL_FOCUS",
//   // 		eventobject ? (eventobject->GetName().IsEmpty() ?
//   // 			       "None" : eventobject->GetName().c_str()) : "nix",
//   // 		eventobject ? eventobject->GetClassInfo()->GetClassName(): "None"
//   // 		);
// }

BEGIN_EVENT_TABLE ( FocusGenericDirTree, wxGenericDirCtrl )
  EVT_SET_FOCUS( FocusGenericDirTree::OnFocusWindow)  // who has the ewDocView focus?
//  EVT_TREE_BEGIN_DRAG(wxID_ANY,  FocusGenericDirTree::OnBeginDrag)
//  EVT_TREE_ITEM_ACTIVATED(wxID_ANY,  FocusGenericDirTree::OnDClick)
END_EVENT_TABLE ()
  
  FocusGenericDirTree::FocusGenericDirTree(ewView *vv, wxWindow* parent, 
					   const wxWindowID id, 
					   const wxString& dir, 
					   const wxPoint& pos,
					   const wxSize& size, 
					   signed int style, 
					   const wxString& filter, 
					   int defaultFilter, 
					   const wxString& name  ) 
    : wxGenericDirCtrl (parent,id, dir,pos,size,style,filter,defaultFilter,name ),
      m_view(vv)
{
  GetTreeCtrl()->Connect (  GetTreeCtrl()->GetId(),  wxEVT_COMMAND_TREE_BEGIN_DRAG,
			    wxTreeEventHandler (FocusGenericDirTree::OnBeginDrag),  NULL, this );
  GetTreeCtrl()->Connect (  GetTreeCtrl()->GetId(),  wxEVT_COMMAND_TREE_ITEM_ACTIVATED,
			    wxTreeEventHandler (FocusGenericDirTree::OnDClick),  NULL, this );
  //   GetTreeCtrl()->Connect (  GetTreeCtrl()->GetId(),  wxEVT_COMMAND_TREE_SEL_CHANGED,
  //        wxTreeEventHandler (FocusGenericDirTree::OnDClick),  NULL, this );
}

void FocusGenericDirTree::OnFocusWindow( wxFocusEvent & ) 
{ 
  //  wxWindow *eventobject = (wxWindow*)event.GetEventObject();  
  //   wxLogMessage( wxT("FocusGenericDirTree::OnFocusWindow(%s) %s (%s)"),
  // 		(event.GetEventType() == wxEVT_SET_FOCUS ) ? "SET_FOCUS" : "KILL_FOCUS",
  // 		eventobject ? (eventobject->GetName().IsEmpty() ?
  // 			       "None" : eventobject->GetName().c_str()) : "nix",
  // 		eventobject ? eventobject->GetClassInfo()->GetClassName(): "None"
  // 		);
}

void FocusGenericDirTree::OnBeginDrag (wxTreeEvent& )
{
  //	wxWindow *eventobject = (wxWindow*)event.GetEventObject();  
  //	wxLogMessage( wxT("FocusGenericDirTree::OnBeginDrag  %s (%s)"),
  //		eventobject ? (eventobject->GetName().IsEmpty() ?
  //			       "NoName" : eventobject->GetName().c_str()) : "NoObject",
  //		eventobject ? eventobject->GetClassInfo()->GetClassName(): "None" );
  //	if (eventobject)
  //	{
  //		wxGenericDirCtrl  *paren = (wxGenericDirCtrl  *)eventobject->GetParent();
  //		if  (paren) 
  //		{
  //			wxLogMessage( wxT("paren( %s %s)  thing = %s"),
  //				paren->GetName().c_str(),
  //				paren->GetClassInfo()->GetClassName(),
  //				paren->GetPath().c_str()
  //				);
  //		}
  //	}
}

void FocusGenericDirTree::OnDClick(wxTreeEvent& event)
{
  wxWindow *eventobject = (wxWindow*)event.GetEventObject();  
  
  //	wxLogMessage( wxT("FocusGenericDirTree::OnDClick( %s %s)"),
  //		eventobject ? (eventobject->GetName().IsEmpty() ?
  //			       "NoName" : eventobject->GetName().c_str()) : "NoObject",
  //		eventobject ? eventobject->GetClassInfo()->GetClassName(): "None" );
  //
  //	wxLogMessage( wxT("FocusGenericDirTree::OnDClick() item = %s"),
  //		event.GetLabel().c_str() );
  
  if (eventobject)
    {
      FocusGenericDirTree  *paren = (FocusGenericDirTree  *)eventobject->GetParent();
      if  (paren) 
	{
	  //			wxLogMessage( wxT("paren( %s %s)  thing = %s"),
	  //				paren->GetName().c_str(),
	  //				paren->GetClassInfo()->GetClassName(),
	  //				paren->GetPath().c_str() );
	  
	  // check to make sure GetPath() is a real filename too with wxFileExists
	  ewView * i_view = paren->GetView();
	  if (i_view && wxFileExists(GetPath()) ) // tell the docman to load it up
	    {
	      ewDocManager *dmgr = i_view->GetDocumentManager();
	      if ( dmgr )
		dmgr->CreateDocument(  paren->GetPath(), NULL, wxDOC_SILENT ); 
	    }	
	}
    }
}




BEGIN_EVENT_TABLE ( FocusTextCtrl, wxTextCtrl )
END_EVENT_TABLE ()

FocusTextCtrl::FocusTextCtrl(wxWindow* parent, wxWindowID id,
		const wxString& value, 
		const wxPoint& pos, 
		const wxSize& size, 
		signed int style, 
		const wxValidator& validator, 
		const wxString& name,
        bool useFixedWidthFont)     
    : wxTextCtrl( parent, id, value, pos, size, style, validator, name ), m_view(NULL)
{
    if (useFixedWidthFont)
    {
        wxFont newFont;
        // "mono" font won't work here - must be a special StyledTextCtrl thing, so can't use user /TextEditor/FontName
        // but "monospace" is the same font from the looks and we really need to enforce a monospaced font for 
        // error-pointer positioning here        
        newFont.SetFaceName("monospace");
        newFont.SetPointSize(11);
        wxTextAttr newStyle(GetDefaultStyle());
        newStyle.SetFont(newFont);
        SetDefaultStyle(newStyle);
    }
}


///// docs and views

IMPLEMENT_DYNAMIC_CLASS(IdeDirectoryDocument, ewDocument)
IMPLEMENT_DYNAMIC_CLASS(IdeDirectoryView, ewView)

bool IdeDirectoryView::OnCreate(ewDocument *doc, signed int )
{
  // land this service in the browser farm
  wxAuiNotebook *farm = (wxAuiNotebook *)wxWindow::FindWindowById(IDE_BROWSERFARM);
  if (farm && doc)
    {
      // stupid borken link gives an warning dialog when this control is created! 
      wxLogNull NoMoreErrorMessages; // this will suppress that message
      m_frame = farm;
      m_editor = new FocusGenericDirTree ( this, farm, wxID_ANY, wxEmptyString,  
					   wxDefaultPosition, wxDefaultSize, 
					   +wxDIRCTRL_3D_INTERNAL|wxSUNKEN_BORDER,
					   "All files (*.*)|*.*"  ); 
      if (m_editor)
	{
	  SetWindow(m_editor);
	  wxString title;
	  doc->GetPrintableName(title);
	  farm->AddPage( m_editor, title ); 
	  return true; // success
	  }
    }
  return false; // didnt work
}

bool IdeDirectoryView::OnClose(bool deleteWindow  ) 
{
  //wxLogMessage( wxT("IdeDirectoryDocument::OnClose()") );
  
  if (!GetDocument()->Close())
    return false;
  
  Activate(false);
  
  if (deleteWindow)
    {
      // tell the aui to remove the page this view occupies
      wxAuiNotebook* ctrl = (wxAuiNotebook*)m_editor->GetParent();
      /** @bug in the future, this control parent may not
	  be an auinotebook, just a regular pane, will this
	  then be crash code ? */
      if ( ctrl && GetWindow() != NULL)
	{
	  int page = ctrl->GetPageIndex(m_editor );
	  if ( page >= 0 )
	    {
	      ctrl->DeletePage(page);
	      SetWindow(NULL);
	      return true;
	    }
	}
      // delete m_frame; // should this be auinotebook->DeletePage(n) ??
      // return true;
    }
  return true;
}

bool IdeDirectoryDocument::OnSaveDocument(const wxString& )
{
  //wxLogMessage( wxT("IdeDirectoryDocument::OnSaveDocument()") );
  // IdeDirectoryView *view = (IdeDirectoryView*)GetFirstView();
  
  //  if (!view->GetEditor()->SaveFile(filename))
  //    return false;
  Modify(false);
  return true;
}

bool IdeDirectoryDocument::OnOpenDocument(const wxString& filename)
{
  //wxLogMessage( wxT("IdeDirectoryDocument::OnOpenDocument()") );
  IdeDirectoryView* view = (IdeDirectoryView*)GetFirstView();
  view->GetEditor()->SetDefaultPath(filename);
  SetFilename(filename, true);
  Modify(false);
  SavedYet(true); // fix docview save chain
  UpdateAllViews();
  return true;
}

bool IdeDirectoryDocument::IsModified(void) const { return false; } // always
void IdeDirectoryDocument::Modify(bool) { }

// MEM 2009-04-17 125276 removed Project browser/view stuff b/c we're not doing the IdeProject model
