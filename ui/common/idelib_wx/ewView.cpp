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
#include "EWDocView.h"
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

#include "tt_fdrepdlg.h"//AA.

// ----------------------------------------------------------------------------
// wxWidgets macros
// ----------------------------------------------------------------------------

IMPLEMENT_ABSTRACT_CLASS(ewView, wxEvtHandler)


// ----------------------------------------------------------------------------
// Document view
// ----------------------------------------------------------------------------

ewView::ewView() 
  : m_viewDocument(NULL), 
    m_viewWindow(NULL),
    m_viewTypeName()
{
  // create event table dynamically
  Connect( wxID_ANY, wxEVT_COMMAND_FIND, wxFindDialogEventHandler(ewView::OnFind));
  Connect( wxID_ANY, wxEVT_COMMAND_FIND_NEXT, wxFindDialogEventHandler(ewView::OnFind));
  Connect( wxID_ANY, wxEVT_COMMAND_FIND_CLOSE, wxFindDialogEventHandler(ewView::OnFind));
  Connect( wxID_ANY, wxEVT_COMMAND_FIND_REPLACE, wxFindDialogEventHandler(ewView::OnFind));
  Connect( wxID_ANY, wxEVT_COMMAND_FIND_REPLACE_FIND, wxFindDialogEventHandler(ewView::OnFind));
  Connect( wxID_ANY, wxEVT_COMMAND_FIND_REPLACE_ALL, wxFindDialogEventHandler(ewView::OnFind));
  Connect( wxID_ANY, wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler(ewView::OnCommand) ); 
}

ewView::~ewView()
{
  GetDocumentManager()->ActivateView(this, false);
  m_viewDocument->RemoveView(this);
}

/**
   Extend event processing to search the document's event table
   @param event the event to forward

   @warn there is a severe problem here when adding new functions
   that require an event handler, and none is (initially) supplied.
   the docmanager(frame?) event handler goes into a recursive loop
   until an event handler is supplied in the ewView.
*/
bool ewView::ProcessEvent(wxEvent& event)
{
  //   fprintf ( stderr, "ewView::ProcessEvent type=%d, id=%d, skipped=%d\n",
  // 	    event.GetEventType(), event.GetId(), event.GetSkipped() );
  if ( !GetDocument() || !GetDocument()->ProcessEvent(event) )
    return wxEvtHandler::ProcessEvent(event);
  
  // event.Skip(); // do we need to skip here? lets try no - didnt 
  //                  appear to effect anything, leave it out.

  return true;
}

/** ewDocManager or ewDocument creates a ewView via a ewDocTemplate.
    Just after the ewDocTemplate creates the ewView, it calls 
    ewView::OnCreate. In its OnCreate member function the ewView can 
    create a ewDocChildFrame or a derived class. This ewDocChildFrame 
    provides user interface elements to view and/or edit the contents 
    of the wxDocument.
    @param doc the document for this view
    @param userflags additional user flags that can get apssed into this view
    @return By default, simply returns true. If the function returns false, the view will be deleted. 
*/
bool ewView::OnCreate(ewDocument* doc, signed int userflags)
{
  // can we use flags as we like here -- yes?

  return true;
}

/** Called when a view is activated by means of ewView::Activate.
    The default implementation does nothing.
    @param activate unused 
    @param activeView unused 
    @param deactiveView unused 
*/
void ewView::OnActivateView(bool WXUNUSED(activate), ewView *WXUNUSED(activeView), ewView *WXUNUSED(deactiveView))
{
}


/** Called when the view should be updated. sender is a pointer to 
    the view that sent the update request, or NULL if no single view 
    requested the update (for instance, when the document is opened). 
    hint is as yet unused but may in future contain application-specific 
    information for making updating more efficient.
*/
void ewView::OnUpdate(ewView *WXUNUSED(sender), wxObject *WXUNUSED(hint))
{
}

/** Called when the filename has changed. The default implementation 
    constructs a suitable title and sets the title of the view frame
    (if any).
*/
void ewView::OnChangeFilename()
{
  // GetFrame can return wxWindow rather than wxTopLevelWindow due to
  // generic MDI implementation so use SetLabel rather than SetTitle.
  // It should cause SetTitle() for top level windows.
  if (GetWindow() && GetDocument())
    {
      wxString title;
      
      GetDocument()->GetPrintableName(title);
      
      /// @bug this should get back to the editorfarm page somehow ...
      ///  GetFrame()->SetTitle(title);
      GetWindow()->SetName(title);
    }
}

/** Associates the given document with the view. Normally 
    called by the framework.
    @param doc the document to associate with this view
*/
void ewView::SetDocument(ewDocument *doc)
{
  m_viewDocument = doc;
  if (doc)
    doc->AddView(this);
}


/** Closes the view by calling OnClose. 
    @param deleteWindow if it is true, this function should 
    delete the window associated with the view.
*/
bool ewView::Close(bool deleteWindow)
{
  //fprintf( stderr, "ewView::Close(%d)\n", (int)deleteWindow );
  if (OnClose(deleteWindow))
    return true;
  else
    return false;
}

/** Call this from your view frame's OnActivate member to tell the 
    framework which view is currently active. If your windowing 
    system doesn't call OnActivate, you may need to call this function 
    from any place where you know the view must be active, and the 
    framework will need to get the current view.
    The prepackaged view frame ewDocChildFrame calls ewView::Activate 
    from its OnActivate member. This function calls ewView::OnActivateView.
    @param activate true if the view is active, false if it is not.
*/
void ewView::Activate(bool activate)
{
  if (GetDocument() && GetDocumentManager())
  {
    if(GetDocumentManager()->GetEwdvDebug() & EWDV_DEBUG_05)
    {      
      wxLogMessage(wxT("ewView::Activate(%s, %d)"), GetViewName().c_str(), (int)activate);
    }
    OnActivateView(activate, this, GetDocumentManager()->GetCurrentView());
    GetDocumentManager()->ActivateView(this, activate);
  }
}


/** Default returns an empty arrary
 */
exIdHandles ewView::GetMenuHandles() 
{
  exIdHandles menuHandles;

//  wxLogMessage(wxT("View %s uses the default ewView::GetMenuHandles()"), GetViewName().c_str());
  return menuHandles;
}

/** Default returns an empty arrary
 */
exIdHandles ewView::GetToolbarHandles() 
{
  exIdHandles toolbarHandles;

//  wxLogMessage(wxT("View %s uses the default ewView::GetToolbarHandles()"), GetViewName().c_str());
  return toolbarHandles;
}

/**
   Implements closing behaviour. The default implementation calls 
   ewDocument::Close to close the associated document. Does not 
   delete the view. The application may wish to do some cleaning up 
   operations in this function, if a call to ewDocument::Close 
   succeeded. For example, if your views all share the same window, 
   you need to disassociate the window from the view and perhaps
   clear the window. If deleteWindow is true, delete the frame 
   associated with the view.
   @param deleteWindow unused
*/
bool ewView::OnClose(bool WXUNUSED(deleteWindow))
{
  return GetDocument() ? GetDocument()->Close() : true;
}


/**
   Implements find... behaviour.
*/
void ewView::OnFind( wxFindDialogEvent &) {}
// other event handler for view specific actions 3/16/07 VG
void ewView::OnCommand (wxCommandEvent &event) {event.Skip(); }

void ewView::OnPrint(wxDC *dc, wxObject *WXUNUSED(info))
{
  OnDraw(dc);
}

/**
   If the printing framework is enabled in the library, this function
   returns a wxPrintout object for the purposes of printing. It should
   create a new object every time it is called; the framework will 
   delete objects it creates.
   By default, this function returns an instance of wxDocPrintout, 
   which prints and previews one page by calling wxView::OnDraw.
   Override to return an instance of a class other than wxDocPrintout.
*/
#if wxUSE_PRINTING_ARCHITECTURE
wxPrintout *ewView::OnCreatePrintout()
{
#ifdef EW_PRINTING
  return new ewDocPrintout(this);
#else
  return NULL;
#endif
}
#endif // wxUSE_PRINTING_ARCHITECTURE


// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
