///////////////////////////////////////////////////////////////////////////////
// Name:        wx/aui/framemanager.h
// Purpose:     wxaui: wx advanced user interface - docking window manager
// Author:      Benjamin I. Williams
// Modified by: jjn
// Created:     2005-05-17
// Copyright:   (C) Copyright 2005-2006, Kirix Corporation, All Rights Reserved
// Licence:     wxWindows Library Licence, Version 3.1
///////////////////////////////////////////////////////////////////////////////

#ifndef _WX_FRAMEMANAGER_H_
#define _WX_FRAMEMANAGER_H_

// ----------------------------------------------------------------------------
// headers
// ----------------------------------------------------------------------------

#include "wx/defs.h"

#if wxUSE_AUI

#include "wx/aui/auidefs.h"
#include "wx/aui/dockinfo.h"
#include "wx/dynarray.h"
#include "wx/gdicmn.h"
#include "wx/window.h"
#include "wx/timer.h"
#include "wx/sizer.h"
#include "wx/frame.h"

// forwards and array declarations
class wxAuiDockUIPart;
class wxAuiPaneButton;
class wxAuiDockArt;
class wxAuiManagerEvent;
class wxAuiDockingGuideInfo;
class wxAuiDockingHintWindow;
class wxAuiNotebookEvent;
class wxAuiFloatingFrame;

class WXDLLIMPEXP_AUI wxAuiManager : public wxEvtHandler
{
    friend class wxAuiFloatingFrame;
    friend class wxAuiToolBar;

public:
    wxAuiManager(wxWindow* managedWindow = NULL,
        unsigned int flags = wxAUI_MGR_DEFAULT);
    virtual ~wxAuiManager();
    void UnInit();
    void SetFlags(unsigned int flags);
    unsigned int GetFlags() const;
    void SetManagedWindow(wxWindow* managedWindow);
    wxWindow* GetManagedWindow() const;
    static wxAuiManager* GetManager(wxWindow* window);
    void SetArtProvider(wxAuiDockArt* art_provider);
    wxAuiDockArt* GetArtProvider() const;
    void SetDockSizeConstraint(double widthPct, double heightPct);
    void GetDockSizeConstraint(double* widthPct, double* heightPct) const;

protected:
    void CreateGuideWindows();
	void DestroyGuideWindows();
    void CreateHintWindow();
    void DestroyHintWindow();

public:
    virtual wxAuiFloatingFrame* CreateFloatingFrame(wxWindow* parent,
        const wxAuiPaneInfo& paneInfo);
    virtual bool CanDockPanel(const wxAuiPaneInfo& paneInfo);

public:
    wxAuiPaneInfo& GetPane(wxWindow* window);
    wxAuiPaneInfo& GetPane(const wxString& name);
    wxAuiPaneInfoArray& GetAllPanes();
    void ShowPane(wxWindow *window, bool show = true);
    bool AddPane(wxWindow* window, const wxAuiPaneInfo& paneInfo);
    bool AddPane(wxWindow* window, const wxAuiPaneInfo& paneInfo,
        const wxPoint& drop_pos);
    bool AddPane(wxWindow* window, int direction = wxLEFT,
        const wxString& caption = wxEmptyString);
    bool InsertPane(wxWindow* window, const wxAuiPaneInfo& insertLocation,
        int insertLevel = wxAUI_INSERT_PANE);
    bool DetachPane(wxWindow* window);
    void ClosePane(wxAuiPaneInfo& paneInfo);
    void MaximizePane(wxAuiPaneInfo& paneInfo);
    void RestorePane(wxAuiPaneInfo& paneInfo);
    void RestoreMaximizedPane();
    void ActivatePane(wxWindow* window);
    bool SetActivePane(wxAuiPaneInfoArray& panes, wxWindow* active_pane);

    wxAuiNotebook* CreateNotebook();
    wxString SavePerspective();
    bool LoadPerspective(const wxString& perspective, bool update = true);
    void Update();

protected:
    void UpdateNotebook();
    void SmartShrink(wxAuiDockInfoArray& docks, int direction);
	void UpdateDockingGuides(wxAuiPaneInfo& paneInfo);
    void DoFrameLayout();
    void LayoutAddPane(wxSizer* container, wxAuiDockInfo& dock,
        wxAuiPaneInfo& pane, wxAuiDockUIPartArray& uiparts, bool spacerOnly);
    void LayoutAddDock(wxSizer* container, wxAuiDockInfo& dock,
        wxAuiDockUIPartArray& uiparts, bool spacerOnly);
    wxSizer* LayoutAll(wxAuiPaneInfoArray& panes, wxAuiDockInfoArray& docks,
        wxAuiDockUIPartArray& uiparts, bool spacerOnly = false);
    virtual bool ProcessDockResult(wxAuiPaneInfo& target,
        const wxAuiPaneInfo& newPos);
    void SwitchToolBarOrientation(wxAuiPaneInfo& pane);
    bool DoDrop(wxAuiDockInfoArray& docks, wxAuiPaneInfoArray& panes,
        wxAuiPaneInfo& drop, const wxPoint& pt, const wxPoint& offset);
    bool DoDropToolbar(wxAuiDockInfoArray& docks, wxAuiPaneInfoArray& panes,
        wxAuiPaneInfo& drop, const wxPoint& pt, const wxPoint& offset);
    bool DoDropFloatingPane(wxAuiDockInfoArray& docks, wxAuiPaneInfoArray& panes,
        wxAuiPaneInfo& pane, const wxPoint& pt);
    bool DoDropNonFloatingPane(wxAuiDockInfoArray& docks, wxAuiPaneInfoArray& panes,
        wxAuiPaneInfo& pane, const wxPoint& pt);
    bool DoDropLayer(wxAuiDockInfoArray& docks, wxAuiPaneInfo& target,
        int dock_direction);
    bool DoDropPane(wxAuiPaneInfoArray& panes, wxAuiPaneInfo& target,
        int dock_direction, int dock_layer, int dock_row, int dock_pos);
    bool DoDropRow(wxAuiPaneInfoArray& panes, wxAuiPaneInfo& target,
        int dock_direction, int dock_layer, int dock_row);

    void ProcessMgrEvent(wxAuiManagerEvent& event);
    void GetPanePositionsAndSizes(wxAuiDockInfo& dock, wxArrayInt& positions,
        wxArrayInt& sizes);
    wxAuiDockUIPart* HitTest(int x, int y);
    wxAuiPaneInfo& PaneHitTest(wxAuiPaneInfoArray& panes, const wxPoint& pt);
    wxAuiDockUIPart* GetPanePart(wxWindow* pane);
    int GetDockPixelOffset(wxAuiPaneInfo& test);
    wxAuiDockInfo* GetPartnerDock(wxAuiDockInfo& dock);
    wxAuiPaneInfo* GetPartnerPane(wxAuiDockInfo& dock, wxAuiPaneInfo& pane);
    void GetTotalPixsizeAndProportion(wxAuiDockInfo& dock, int& totalPixsize,
        int& totalProportion);
    int GetOppositeDockTotalSize(wxAuiDockInfoArray& docks, int direction);
    void CalculateDockSizerLimits(wxAuiDockInfo& dock, int& minPix,
        int& maxPix);
    void CalculatePaneSizerLimits(wxAuiDockInfo& dock, wxAuiPaneInfo& pane,
        int& minPix, int& maxPix);
    bool CheckMovableSizer(wxAuiDockUIPart& part);

    // Snooped from notebooks
    wxAuiPaneInfo& PaneFromTabEvent(wxAuiNotebookEvent& event);
    void OnTabBeginDrag(wxAuiNotebookEvent& event);
    void OnTabPageClose(wxAuiNotebookEvent& event);
    void OnTabSelected(wxAuiNotebookEvent& event);

    wxAuiNotebookPtrArray& GetNotebooks();
    void SetMasterManager(wxAuiManager* manager);

public:
    wxRect CalculateHintRect(wxWindow* paneWindow, const wxPoint& pt,
        const wxPoint& offset);
    void DrawHintRect(wxWindow* paneWindow, const wxPoint& pt,
        const wxPoint& offset);
    virtual void ShowHint(const wxRect& rect);
    virtual void HideHint();

protected:
    void RefreshButton(wxAuiDockUIPart* part);
    void RefreshCaptions();
    void OnFloatingPaneActivated(wxWindow* window);
    void OnFloatingPaneClosed(wxWindow* window, wxCloseEvent& event);
    void OnFloatingPaneResized(wxWindow* window, const wxSize& size);
    void OnGripperClicked(wxWindow* paneWindow, const wxPoint& start,
        const wxPoint& offset);

protected:
    // protected events
    void OnPaint(wxPaintEvent& event);
    void OnEraseBackground(wxEraseEvent& event);
    void OnSize(wxSizeEvent& event);
    void OnFindManager(wxAuiManagerEvent& event);
    void OnPaneButton(wxAuiManagerEvent& event);
    void OnSetCursor(wxSetCursorEvent& event);
    void OnLeftDown(wxMouseEvent& event);
    void OnLeftUp(wxMouseEvent& event);
    void OnMotion(wxMouseEvent& event);
    void OnLeaveWindow(wxMouseEvent& event);
    void OnCaptureLost(wxMouseCaptureLostEvent& event);
    void OnChildFocus(wxChildFocusEvent& event);
   
    // division
    void OnMotion_ClickCaption(wxMouseEvent& event);
    void OnMotion_Resize(wxMouseEvent& event);
    void OnLeftUp_Resize(wxMouseEvent& event);
    void OnLeftUp_ClickButton(wxMouseEvent& event);
    void OnMotion_DragFloatingPane(wxMouseEvent& event);
    void OnLeftUp_DragFloatingPane(wxMouseEvent& event);
    void OnMotion_DragToolbarPane(wxMouseEvent& event);
    void OnLeftUp_DragToolbarPane(wxMouseEvent& event);

protected:
    enum
    {
        actionNone = 0,
        actionResize,
        actionClickButton,
        actionClickCaption,
        actionDragToolbarPane,
        actionDragFloatingPane
    };

protected:
    wxWindow* m_managedWindow;              // the window being managed
    wxAuiDockArt* m_art;                    // dock art object which does all drawing
    unsigned int m_flags;                   // manager flags wxAUI_MGR_*
    wxAuiManager* m_masterManager;          // it can create/destroy notebooks

    wxAuiPaneInfoArray m_panes;             // array of panes structures
    wxAuiDockInfoArray m_docks;             // array of docks structures
    wxAuiDockUIPartArray m_uiparts;         // array of UI parts (captions, buttons, etc)
	wxAuiDockingGuideInfoArray m_guides;	// array of docking guides
    wxAuiDockingHintWindow* m_hintWindow;   // transparent hint window
    wxAuiNotebookPtrArray m_notebooks;      // auto notebooks - referenced by "notebook_id"
                                            // in the wxAuiPaneInfo
    
    int m_action;                           // current mouse action
    wxPoint m_actionStart;                  // position where the action click started
    wxPoint m_actionOffset;                 // offset from upper left of the item clicked
    wxAuiDockUIPart* m_actionPart;          // ptr to the part the action happened to
    wxAuiPaneInfo* m_actionPane;            // ptr to the pane the action happened to
    wxWindow* m_actionWindow;               // action frame or window (NULL if none)
    wxRect m_actionRect;                    // last rectangle for the action
    wxAuiDockUIPart* m_hoverButton;         // button uipart being hovered over
    bool m_has_maximized;

    double m_dockConstraintX;   // 0.0 .. 1.0; max pct of window width a dock can consume
    double m_dockConstraintY;   // 0.0 .. 1.0; max pct of window height a dock can consume

#ifndef SWIG
    DECLARE_EVENT_TABLE()
    DECLARE_CLASS(wxAuiManager)
#endif // SWIG
};

// event declarations/classes

class WXDLLIMPEXP_AUI wxAuiManagerEvent : public wxEvent
{
public:
    wxAuiManagerEvent(wxEventType type=wxEVT_NULL) : wxEvent(0, type)
    {
        manager = NULL;
        pane = NULL;
        button = 0;
        veto_flag = false;
        canveto_flag = true;
    }
#ifndef SWIG
    wxAuiManagerEvent(const wxAuiManagerEvent& c) : wxEvent(c)
    {
        manager = c.manager;
        pane = c.pane;
        button = c.button;
        veto_flag = c.veto_flag;
        canveto_flag = c.canveto_flag;
    }
#endif
    wxEvent *Clone() const { return new wxAuiManagerEvent(*this); }

    void SetManager(wxAuiManager* mgr) { manager = mgr; }
    void SetPane(wxAuiPaneInfo* p) { pane = p; }
    void SetButton(int b) { button = b; }

    wxAuiManager* GetManager() const { return manager; }
    wxAuiPaneInfo* GetPane() const { return pane; }
    int GetButton() const { return button; }

    void Veto(bool veto = true) { veto_flag = veto; }
    bool GetVeto() const { return veto_flag; }
    void SetCanVeto(bool can_veto) { canveto_flag = can_veto; }
    bool CanVeto() const { return  canveto_flag && veto_flag; }

public:
    wxAuiManager* manager;
    wxAuiPaneInfo* pane;
    int button;
    bool veto_flag;
    bool canveto_flag;

#ifndef SWIG
private:
    DECLARE_DYNAMIC_CLASS_NO_ASSIGN(wxAuiManagerEvent)
#endif
};

#ifndef SWIG

extern WXDLLIMPEXP_AUI const wxEventType wxEVT_AUI_PANE_BUTTON;
extern WXDLLIMPEXP_AUI const wxEventType wxEVT_AUI_PANE_CLOSE;
extern WXDLLIMPEXP_AUI const wxEventType wxEVT_AUI_PANE_MAXIMIZE;
extern WXDLLIMPEXP_AUI const wxEventType wxEVT_AUI_PANE_RESTORE;
extern WXDLLIMPEXP_AUI const wxEventType wxEVT_AUI_FIND_MANAGER;

/// MEM 2009-03-10 Added for the active changing and changed messages
extern WXDLLIMPEXP_AUI const wxEventType wxEVT_AUI_ACTIVE_PANE_CHANGING;
extern WXDLLIMPEXP_AUI const wxEventType wxEVT_AUI_ACTIVE_PANE_CHANGED;

typedef void (wxEvtHandler::*wxAuiManagerEventFunction)(wxAuiManagerEvent&);

#define wxAuiManagerEventHandler(func) \
    (wxObjectEventFunction)(wxEventFunction)wxStaticCastEvent(wxAuiManagerEventFunction, &func)

#define EVT_AUI_PANE_BUTTON(func) \
   wx__DECLARE_EVT0(wxEVT_AUI_PANE_BUTTON, wxAuiManagerEventHandler(func))
#define EVT_AUI_PANE_CLOSE(func) \
   wx__DECLARE_EVT0(wxEVT_AUI_PANE_CLOSE, wxAuiManagerEventHandler(func))
#define EVT_AUI_PANE_MAXIMIZE(func) \
   wx__DECLARE_EVT0(wxEVT_AUI_PANE_MAXIMIZE, wxAuiManagerEventHandler(func))
#define EVT_AUI_PANE_RESTORE(func) \
   wx__DECLARE_EVT0(wxEVT_AUI_PANE_RESTORE, wxAuiManagerEventHandler(func))
#define EVT_AUI_FIND_MANAGER(func) \
   wx__DECLARE_EVT0(wxEVT_AUI_FIND_MANAGER, wxAuiManagerEventHandler(func))

/// MEM 2009-03-10 Added for the active changing and changed messages
#define EVT_AUI_ACTIVE_PANE_CHANGING(func) \
   wx__DECLARE_EVT0(wxEVT_AUI_ACTIVE_PANE_CHANGING, wxAuiManagerEventHandler(func))
#define EVT_AUI_ACTIVE_PANE_CHANGED(func) \
   wx__DECLARE_EVT0(wxEVT_AUI_ACTIVE_PANE_CHANGED, wxAuiManagerEventHandler(func))

#else

%constant wxEventType wxEVT_AUI_PANE_BUTTON;
%constant wxEventType wxEVT_AUI_PANE_CLOSE;
%constant wxEventType wxEVT_AUI_PANE_MAXIMIZE;
%constant wxEventType wxEVT_AUI_PANE_RESTORE;
%constant wxEventType wxEVT_AUI_FIND_MANAGER;

/// MEM 2009-03-10 Added for the active changing and changed messages
%constant wxEventType wxEVT_AUI_ACTIVE_PANE_CHANGING;
%constant wxEventType wxEVT_AUI_ACTIVE_PANE_CHANGED;

%pythoncode {
    EVT_AUI_PANE_BUTTON = wx.PyEventBinder( wxEVT_AUI_PANE_BUTTON )
    EVT_AUI_PANE_CLOSE = wx.PyEventBinder( wxEVT_AUI_PANE_CLOSE )
    EVT_AUI_PANE_MAXIMIZE = wx.PyEventBinder( wxEVT_AUI_PANE_MAXIMIZE )
    EVT_AUI_PANE_RESTORE = wx.PyEventBinder( wxEVT_AUI_PANE_RESTORE )
    EVT_AUI_FIND_MANAGER = wx.PyEventBinder( wxEVT_AUI_FIND_MANAGER )
    /// MEM 2009-03-10 Added for the active changing and changed messages
    EVT_AUI_ACTIVE_PANE_CHANGING = wx.PyEventBinder( wxEVT_AUI_ACTIVE_PANE_CHANGING )
    EVT_AUI_ACTIVE_PANE_CHANGED = wx.PyEventBinder( wxEVT_AUI_ACTIVE_PANE_CHANGED )
}
#endif // SWIG

#endif // wxUSE_AUI
#endif //_WX_FRAMEMANAGER_H_
