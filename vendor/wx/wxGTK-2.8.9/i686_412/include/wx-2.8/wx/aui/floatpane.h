///////////////////////////////////////////////////////////////////////////////
// Name:        wx/aui/floatpane.h
// Purpose:     wxaui: wx advanced user interface - docking window manager
// Author:      Benjamin I. Williams
// Modified by: jjn
// Created:     2005-05-17
// Copyright:   (C) Copyright 2005-2006, Kirix Corporation, All Rights Reserved
// Licence:     wxWindows Library Licence, Version 3.1
///////////////////////////////////////////////////////////////////////////////

#ifndef _WX_FLOATPANE_H_
#define _WX_FLOATPANE_H_

#include "wx/defs.h"

#if wxUSE_AUI

#include "wx/aui/framemanager.h"

class WXDLLIMPEXP_AUI wxAuiFloatingFrame : public wxFrame
{
public:
    wxAuiFloatingFrame();
#ifndef SWIG
    wxAuiFloatingFrame(wxWindow* parent, wxAuiManager* owner_mgr,
        const wxAuiPaneInfo& pane);
#endif
    virtual ~wxAuiFloatingFrame();
    virtual bool Create(wxWindow* parent, wxAuiManager* owner_mgr,
        const wxAuiPaneInfo& pane);
    void SetPaneWindow(const wxAuiPaneInfo& pane);
    wxAuiManager* GetOwnerManager() const;
    
protected:
    void Init();
    void OnSize(wxSizeEvent& event);
    void OnClose(wxCloseEvent& event);
    void OnActivate(wxActivateEvent& event);
    void OnFindManager(wxAuiManagerEvent& evt);

private:
    wxWindow* m_paneWindow;
    wxAuiManager* m_ownerManager;
    wxAuiManager m_embbedManager;

#ifndef SWIG
    DECLARE_EVENT_TABLE()
    DECLARE_CLASS(wxAuiFloatingFrame)
#endif
};

#endif // wxUSE_AUI
#endif //_WX_FLOATPANE_H_
