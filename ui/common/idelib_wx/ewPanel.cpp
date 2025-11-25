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

#if 0 

// ----------------------------------------------------------------------------
// wxWidgets macros
// ----------------------------------------------------------------------------

IMPLEMENT_CLASS(ewDocChildFrame, wxFrame)
 

// ----------------------------------------------------------------------------
// Default document child frame
// ----------------------------------------------------------------------------

BEGIN_EVENT_TABLE(ewDocChildFrame, wxFrame)
    EVT_ACTIVATE(ewDocChildFrame::OnActivate)
    EVT_CLOSE(ewDocChildFrame::OnCloseWindow)
END_EVENT_TABLE()

ewDocChildFrame::ewDocChildFrame(ewDocument *doc,
                                 ewView *view,
                                 wxFrame *frame,
                                 wxWindowID id,
                                 const wxString& title,
                                 const wxPoint& pos,
                                 const wxSize& size,
                                 long style,
                                 const wxString& name)
               : wxFrame(frame, id, title, pos, size, style, name)
{
    m_childDocument = doc;
    m_childView = view;
    if (view)
        view->SetWindow(this);
}

// Extend event processing to search the view's event table
bool ewDocChildFrame::ProcessEvent(wxEvent& event)
{
    if (m_childView)
        m_childView->Activate(true);

    if ( !m_childView || ! m_childView->ProcessEvent(event) )
    {
        // Only hand up to the parent if it's a menu command
        if (!event.IsKindOf(CLASSINFO(wxCommandEvent)) || !GetParent() || !GetParent()->ProcessEvent(event))
            return wxEvtHandler::ProcessEvent(event);
        else
            return true;
    }
    else
        return true;
}

void ewDocChildFrame::OnActivate(wxActivateEvent& event)
{
    wxFrame::OnActivate(event);

    if (m_childView)
        m_childView->Activate(event.GetActive());
}

void ewDocChildFrame::OnCloseWindow(wxCloseEvent& event)
{
    if (m_childView)
    {
        bool ans = event.CanVeto()
                    ? m_childView->Close(false) // false means don't delete associated window
                    : true; // Must delete.

        if (ans)
        {
            m_childView->Activate(false);
            delete m_childView;
            m_childView = (ewView *) NULL;
            m_childDocument = (ewDocument *) NULL;

            this->Destroy();
        }
        else
            event.Veto();
    }
    else
        event.Veto();
}

// ----------------------------------------------------------------------------
// Default parent frame
// ----------------------------------------------------------------------------

BEGIN_EVENT_TABLE(ewDocParentFrame, wxFrame)
    EVT_MENU(wxID_EXIT, ewDocParentFrame::OnExit)
    EVT_MENU_RANGE(wxID_FILE1, wxID_FILE9, ewDocParentFrame::OnMRUFile)
    EVT_CLOSE(ewDocParentFrame::OnCloseWindow)
END_EVENT_TABLE()

ewDocParentFrame::ewDocParentFrame(ewDocManager *manager,
                                   wxFrame *frame,
                                   wxWindowID id,
                                   const wxString& title,
                                   const wxPoint& pos,
                                   const wxSize& size,
                                   long style,
                                   const wxString& name)
                : wxFrame(frame, id, title, pos, size, style, name)
{
    m_docManager = manager;
}

void ewDocParentFrame::OnExit(wxCommandEvent& WXUNUSED(event))
{
    Close();
}

void ewDocParentFrame::OnMRUFile(wxCommandEvent& event)
{
    int n = event.GetId() - wxID_FILE1;  // the index in MRU list
    wxString filename(m_docManager->GetHistoryFile(n));
    if ( !filename.empty() )
    {
        // verify that the file exists before doing anything else
        if ( wxFile::Exists(filename) )
        {
            // try to open it
            if (!m_docManager->CreateDocument(filename, wxDOC_SILENT))
            {
                // remove the file from the MRU list. The user should already be notified.
                m_docManager->RemoveFileFromHistory(n);

                wxLogError(_("The file '%s' couldn't be opened.\nIt has been removed from the most recently used files list."),
                       filename.c_str());
            }
        }
        else
        {
            // remove the bogus filename from the MRU list and notify the user
            // about it
            m_docManager->RemoveFileFromHistory(n);

            wxLogError(_("The file '%s' doesn't exist and couldn't be opened.\nIt has been removed from the most recently used files list."),
                       filename.c_str());
        }
    }
}

// Extend event processing to search the view's event table
bool ewDocParentFrame::ProcessEvent(wxEvent& event)
{
    // Try the document manager, then do default processing
    if (!m_docManager || !m_docManager->ProcessEvent(event))
        return wxEvtHandler::ProcessEvent(event);
    else
        return true;
}

// Define the behaviour for the frame closing
// - must delete all frames except for the main one.
void ewDocParentFrame::OnCloseWindow(wxCloseEvent& event)
{
    if (m_docManager->Clear(!event.CanVeto()))
    {
        this->Destroy();
    }
    else
        event.Veto();
}
 
/////////////////////////////////////////////////////////////////////////////
// Name:        docmdi.cpp
// Purpose:     Frame classes for MDI document/view applications
// Author:      Julian Smart
// Modified by:
// Created:     01/02/97
// RCS-ID:      $Id: docmdi.cpp,v 1.25 2005/02/01 19:37:34 ABX Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////
  
/*
 * Docview MDI parent frame
 */

IMPLEMENT_CLASS(ewDocMDIParentFrame, wxMDIParentFrame)

BEGIN_EVENT_TABLE(ewDocMDIParentFrame, wxMDIParentFrame)
    EVT_MENU(wxID_EXIT, ewDocMDIParentFrame::OnExit)
    EVT_MENU_RANGE(wxID_FILE1, wxID_FILE9, ewDocMDIParentFrame::OnMRUFile)
    EVT_CLOSE(ewDocMDIParentFrame::OnCloseWindow)
END_EVENT_TABLE()

ewDocMDIParentFrame::ewDocMDIParentFrame()
{
    Init();
}

ewDocMDIParentFrame::ewDocMDIParentFrame(ewDocManager *manager, wxFrame *frame, wxWindowID id, const wxString& title,
  const wxPoint& pos, const wxSize& size, long style, const wxString& name)
{
    Init();
    Create(manager, frame, id, title, pos, size, style, name);
}

bool ewDocMDIParentFrame::Create(ewDocManager *manager, wxFrame *frame, wxWindowID id, const wxString& title,
  const wxPoint& pos, const wxSize& size, long style, const wxString& name)
{
    m_docManager = manager;
    return wxMDIParentFrame::Create(frame, id, title, pos, size, style, name);
}

void ewDocMDIParentFrame::OnExit(wxCommandEvent& WXUNUSED(event))
{
    Close();
}

void ewDocMDIParentFrame::Init()
{
    m_docManager = NULL;
}

void ewDocMDIParentFrame::OnMRUFile(wxCommandEvent& event)
{
    wxString f(m_docManager->GetHistoryFile(event.GetId() - wxID_FILE1));
    if (!f.empty())
        (void)m_docManager->CreateDocument(f, wxDOC_SILENT);
}

// Extend event processing to search the view's event table
bool ewDocMDIParentFrame::ProcessEvent(wxEvent& event)
{
    // Try the document manager, then do default processing
    if (!m_docManager || !m_docManager->ProcessEvent(event))
        return wxEvtHandler::ProcessEvent(event);
    else
        return true;
}

void ewDocMDIParentFrame::OnCloseWindow(wxCloseEvent& event)
{
  if (m_docManager->Clear(!event.CanVeto()))
  {
    this->Destroy();
  }
  else
    event.Veto();
}


/*
 * Default document child frame for MDI children
 */

IMPLEMENT_CLASS(ewDocMDIChildFrame, wxMDIChildFrame)

BEGIN_EVENT_TABLE(ewDocMDIChildFrame, wxMDIChildFrame)
    EVT_ACTIVATE(ewDocMDIChildFrame::OnActivate)
    EVT_CLOSE(ewDocMDIChildFrame::OnCloseWindow)
END_EVENT_TABLE()

void ewDocMDIChildFrame::Init()
{
    m_childDocument = (ewDocument*)  NULL;
    m_childView = (ewView*) NULL;
}

ewDocMDIChildFrame::ewDocMDIChildFrame()
{
    Init();
}

ewDocMDIChildFrame::ewDocMDIChildFrame(ewDocument *doc, ewView *view, wxMDIParentFrame *frame, wxWindowID  id,
  const wxString& title, const wxPoint& pos, const wxSize& size, long style, const wxString& name)
{
    Init();
    Create(doc, view, frame, id, title, pos, size, style, name);
}

bool ewDocMDIChildFrame::Create(ewDocument *doc, ewView *view, wxMDIParentFrame *frame, wxWindowID  id,
  const wxString& title, const wxPoint& pos, const wxSize& size, long style, const wxString& name)
{
    m_childDocument = doc;
    m_childView = view;
    if (wxMDIChildFrame::Create(frame, id, title, pos, size, style, name))
    {
        if (view)
            view->SetWindow(this);
        return true;
    }

    return false;
}

ewDocMDIChildFrame::~ewDocMDIChildFrame(void)
{
    m_childView = (ewView *) NULL;
}

// Extend event processing to search the view's event table
bool ewDocMDIChildFrame::ProcessEvent(wxEvent& event)
{
    static wxEvent *ActiveEvent = NULL;

    // Break recursion loops
    if (ActiveEvent == &event)
        return false;

    ActiveEvent = &event;

    bool ret;
    if ( !m_childView || ! m_childView->ProcessEvent(event) )
    {
        // Only hand up to the parent if it's a menu command
        if (!event.IsKindOf(CLASSINFO(wxCommandEvent)) || !GetParent() || !GetParent()->ProcessEvent(event))
            ret = wxEvtHandler::ProcessEvent(event);
        else
            ret = true;
    }
    else
        ret = true;

    ActiveEvent = NULL;
    return ret;
}

void ewDocMDIChildFrame::OnActivate(wxActivateEvent& event)
{
  wxMDIChildFrame::OnActivate(event);

  if (event.GetActive() && m_childView)
    m_childView->Activate(event.GetActive());
}

void ewDocMDIChildFrame::OnCloseWindow(wxCloseEvent& event)
{
  // Close view but don't delete the frame while doing so!
  // ...since it will be deleted by wxWidgets if we return true.
  if (m_childView)
  {
    bool ans = event.CanVeto()
                ? m_childView->Close(false) // false means don't delete associated window
                : true; // Must delete.

    if (ans)
    {
      m_childView->Activate(false);
      delete m_childView;
      m_childView = (ewView *) NULL;
      m_childDocument = (ewDocument *) NULL;

      this->Destroy();
    }
    else
        event.Veto();
  }
  else
    event.Veto();
}

#endif


// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
