///////////////////////////////////////////////////////////////////////////////
// Name:        wx/aui/dockinfo.h
// Purpose:     wxaui: wx advanced user interface - docking window manager
// Author:      Benjamin I. Williams
// Modified by: jjn
// Created:     2008-09-25
// Copyright:   (C) Copyright 2005-2006, Kirix Corporation, All Rights Reserved
// Licence:     wxWindows Library Licence, Version 3.1
///////////////////////////////////////////////////////////////////////////////

#ifndef _WX_DOCKINFO_H_
#define _WX_DOCKINFO_H_

#include "wx/defs.h"

#if wxUSE_AUI

#include "wx/aui/auidefs.h"

#ifndef WX_PRECOMP
    #include "wx/dcclient.h"
    #include "wx/image.h"
    #include "wx/icon.h"
    #include "wx/dynarray.h"
    #include "wx/sizer.h"
    #if defined (__WXMSW__)
        #include "wx/msw/private.h"
    #endif
#endif

class wxAuiDockUIPart;
class wxAuiPaneButton;
class wxAuiPaneInfo;
class wxAuiDockInfo;
class wxAuiDockingGuideInfo;
class wxAuiDockingGuide;
class wxAuiNotebook;

#ifndef SWIG
WX_DECLARE_USER_EXPORTED_OBJARRAY(wxAuiDockUIPart, wxAuiDockUIPartArray, WXDLLIMPEXP_AUI);
WX_DECLARE_USER_EXPORTED_OBJARRAY(wxAuiPaneButton, wxAuiPaneButtonArray, WXDLLIMPEXP_AUI);
WX_DECLARE_USER_EXPORTED_OBJARRAY(wxAuiPaneInfo, wxAuiPaneInfoArray, WXDLLIMPEXP_AUI);
WX_DECLARE_USER_EXPORTED_OBJARRAY(wxAuiDockInfo, wxAuiDockInfoArray, WXDLLIMPEXP_AUI);
WX_DECLARE_USER_EXPORTED_OBJARRAY(wxAuiDockingGuideInfo, wxAuiDockingGuideInfoArray, WXDLLIMPEXP_AUI);
WX_DEFINE_USER_EXPORTED_ARRAY_PTR(wxAuiPaneInfo*, wxAuiPaneInfoPtrArray, class WXDLLIMPEXP_AUI);
WX_DEFINE_USER_EXPORTED_ARRAY_PTR(wxAuiDockInfo*, wxAuiDockInfoPtrArray, class WXDLLIMPEXP_AUI);
WX_DEFINE_USER_EXPORTED_ARRAY_PTR(wxAuiNotebook*, wxAuiNotebookPtrArray, class WXDLLIMPEXP_AUI);
#endif // SWIG

extern WXDLLIMPEXP_AUI wxAuiDockInfo wxAuiNullDockInfo;
extern WXDLLIMPEXP_AUI wxAuiPaneInfo wxAuiNullPaneInfo;
extern WXDLLIMPEXP_AUI wxAuiDockingGuideInfo wxAuiNullDockTargetInfo;

class WXDLLIMPEXP_AUI wxAuiDockUIPart
{
public:
    enum
    {
        typeCaption,
        typeGripper,
        typeDock,
        typeDockSizer,
        typePane,
        typePaneSizer,
        typeBackground,
        typePaneBorder,
        typePaneButton
    };

    int type;                   // ui part type (see enum above)
    int orientation;            // orientation (either wxHORIZONTAL or wxVERTICAL)
    wxAuiDockInfo* dock;        // which dock the item is associated with
    wxAuiPaneInfo* pane;        // which pane the item is associated with
    wxAuiPaneButton* button;    // which pane button the item is associated with
    wxSizer* cont_sizer;        // the part's containing sizer
    wxSizerItem* sizer_item;    // the sizer item of the part
    wxRect rect;                // client coord rectangle of the part itself
};

class WXDLLIMPEXP_AUI wxAuiPaneButton
{
public:
    int button_id;        // id of the button (e.g. buttonClose)
};

class WXDLLIMPEXP_AUI wxAuiPaneInfo
{
public:
    wxAuiPaneInfo();
#ifndef SWIG
    wxAuiPaneInfo(const wxAuiPaneInfo& c);
    wxAuiPaneInfo& operator=(const wxAuiPaneInfo& c);
#endif

    wxAuiPaneInfo& SetDockPos(const wxAuiPaneInfo &source);
    void SafeSet(wxAuiPaneInfo source);

    bool IsOk() const { return window != NULL; }
    bool IsFixed() const { return !HasFlag(optionResizable); }
    bool IsResizable() const { return HasFlag(optionResizable); }
    bool IsShown() const { return !HasFlag(optionHidden); }
    bool IsFloating() const { return HasFlag(optionFloating); }
    bool IsDocked() const { return !HasFlag(optionFloating); }
    bool IsToolbar() const { return HasFlag(optionToolbar); }
    bool IsTopDockable() const { return HasFlag(optionTopDockable); }
    bool IsBottomDockable() const { return HasFlag(optionBottomDockable); }
    bool IsLeftDockable() const { return HasFlag(optionLeftDockable); }
    bool IsRightDockable() const { return HasFlag(optionRightDockable); }
    bool IsFloatable() const { return HasFlag(optionFloatable); }
    bool IsMovable() const { return HasFlag(optionMovable); }
    bool IsDestroyOnClose() const { return HasFlag(optionDestroyOnClose); }
    bool IsMaximized() const { return HasFlag(optionMaximized); }
    bool IsNotebookDockable() const { return HasFlag(optionNotebookDockable); }

    bool HasCaption() const { return HasFlag(optionCaption); }
    bool HasGripper() const { return HasFlag(optionGripper); }
    bool HasBorder() const { return HasFlag(optionPaneBorder); }
    bool HasCloseButton() const { return HasFlag(buttonClose); }
    bool HasMaximizeButton() const { return HasFlag(buttonMaximize); }
    bool HasMinimizeButton() const { return HasFlag(buttonMinimize); }
    bool HasPinButton() const { return HasFlag(buttonPin); }
    bool HasGripperTop() const { return HasFlag(optionGripperTop); }

#ifdef SWIG
    %typemap(out) wxAuiPaneInfo& { $result = $self; Py_INCREF($result); }
#endif
    wxAuiPaneInfo& Window(wxWindow* w) { window = w; return *this; }
    wxAuiPaneInfo& Name(const wxString& n) { name = n; return *this; }
    wxAuiPaneInfo& Caption(const wxString& c) { caption = c; return *this; }
    wxAuiPaneInfo& Left() { dock_direction = wxAUI_DOCK_LEFT; return *this; }
    wxAuiPaneInfo& Right() { dock_direction = wxAUI_DOCK_RIGHT; return *this; }
    wxAuiPaneInfo& Top() { dock_direction = wxAUI_DOCK_TOP; return *this; }
    wxAuiPaneInfo& Bottom() { dock_direction = wxAUI_DOCK_BOTTOM; return *this; }
    wxAuiPaneInfo& Center() { dock_direction = wxAUI_DOCK_CENTER; return *this; }
    wxAuiPaneInfo& Centre() { dock_direction = wxAUI_DOCK_CENTRE; return *this; }
    wxAuiPaneInfo& Direction(int direction) { dock_direction = direction; return *this; }
    wxAuiPaneInfo& Layer(int layer) { dock_layer = layer; return *this; }
    wxAuiPaneInfo& Row(int row) { dock_row = row; return *this; }
    wxAuiPaneInfo& Position(int pos) { dock_pos = pos; return *this; }
    wxAuiPaneInfo& BestSize(const wxSize& size) { best_size = size; return *this; }
    wxAuiPaneInfo& MinSize(const wxSize& size) { min_size = size; return *this; }
    wxAuiPaneInfo& MaxSize(const wxSize& size) { max_size = size; return *this; }
    wxAuiPaneInfo& BestSize(int x, int y) { best_size.Set(x,y); return *this; }
    wxAuiPaneInfo& MinSize(int x, int y) { min_size.Set(x,y); return *this; }
    wxAuiPaneInfo& MaxSize(int x, int y) { max_size.Set(x,y); return *this; }
    wxAuiPaneInfo& FloatingPosition(const wxPoint& pos) { floating_pos = pos; return *this; }
    wxAuiPaneInfo& FloatingPosition(int x, int y) { floating_pos.x = x; floating_pos.y = y; return *this; }
    wxAuiPaneInfo& FloatingSize(const wxSize& size) { floating_size = size; return *this; }
    wxAuiPaneInfo& FloatingSize(int x, int y) { floating_size.Set(x,y); return *this; }

    wxAuiPaneInfo& Fixed() { return SetFlag(optionResizable, false); }
    wxAuiPaneInfo& Resizable(bool resizable = true) { return SetFlag(optionResizable, resizable); }
    wxAuiPaneInfo& Hide() { return SetFlag(optionHidden, true); }
    wxAuiPaneInfo& Show(bool show = true) { return SetFlag(optionHidden, !show); }
    wxAuiPaneInfo& CaptionVisible(bool visible = true) { return SetFlag(optionCaption, visible); }
    wxAuiPaneInfo& Maximize() { return SetFlag(optionMaximized, true); }
    wxAuiPaneInfo& Restore() { return SetFlag(optionMaximized, false); }
    wxAuiPaneInfo& PaneBorder(bool visible = true) { return SetFlag(optionPaneBorder, visible); }
    wxAuiPaneInfo& Gripper(bool visible = true) { return SetFlag(optionGripper, visible); }
    wxAuiPaneInfo& GripperTop(bool attop = true) { return SetFlag(optionGripperTop, attop); }
    wxAuiPaneInfo& CloseButton(bool visible = true) { return SetFlag(buttonClose, visible); }
    wxAuiPaneInfo& MaximizeButton(bool visible = true) { return SetFlag(buttonMaximize, visible); }
    wxAuiPaneInfo& MinimizeButton(bool visible = true) { return SetFlag(buttonMinimize, visible); }
    wxAuiPaneInfo& PinButton(bool visible = true) { return SetFlag(buttonPin, visible); }
    wxAuiPaneInfo& DestroyOnClose(bool b = true) { return SetFlag(optionDestroyOnClose, b); }
    wxAuiPaneInfo& TopDockable(bool b = true) { return SetFlag(optionTopDockable, b); }
    wxAuiPaneInfo& BottomDockable(bool b = true) { return SetFlag(optionBottomDockable, b); }
    wxAuiPaneInfo& LeftDockable(bool b = true) { return SetFlag(optionLeftDockable, b); }
    wxAuiPaneInfo& RightDockable(bool b = true) { return SetFlag(optionRightDockable, b); }
    wxAuiPaneInfo& Floatable(bool b = true) { return SetFlag(optionFloatable, b); }
    wxAuiPaneInfo& NotebookDockable(bool b = true) { return SetFlag(optionNotebookDockable, b); }
    wxAuiPaneInfo& Movable(bool b = true) { return SetFlag(optionMovable, b); }
    wxAuiPaneInfo& DockFixed(bool b = true) { return SetFlag(optionDockFixed, b); }

    wxAuiPaneInfo& Dockable(bool b = true);
    wxAuiPaneInfo& DefaultPane();
    wxAuiPaneInfo& CentrePane();
    wxAuiPaneInfo& CenterPane();
    wxAuiPaneInfo& ToolbarPane();
    wxAuiPaneInfo& SetFlag(unsigned int flag, bool option_state);
    bool HasFlag(unsigned int flag) const;
    int CountButtons() const;
    bool IsDockable() const;
    wxAuiPaneInfo& Dock();
    wxAuiPaneInfo& Float();

    wxAuiPaneInfo& Icon(const wxIcon &inIcon);
    wxAuiPaneInfo& NotebookPage(int id, int tab_position = 1000);
    wxAuiPaneInfo& NotebookControl(int id);
    bool HasNotebook() const;
    bool IsNotebookPage() const;
    bool IsNotebookControl() const;
    wxAuiPaneInfo& SetNameFromNotebookId();

#ifdef SWIG
    %typemap(out) wxAuiPaneInfo& ;
#endif

public:

    // NOTE: You can add and subtract flags from this list,
    // but do not change the values of the flags, because
    // they are stored in a binary integer format in the
    // perspective string.  If you really need to change the
    // values around, you'll have to ensure backwards-compatibility
    // in the perspective loading code.
    enum wxAuiPaneState
    {
        optionFloating        = 1 << 0,
        optionHidden          = 1 << 1,
        optionLeftDockable    = 1 << 2,
        optionRightDockable   = 1 << 3,
        optionTopDockable     = 1 << 4,
        optionBottomDockable  = 1 << 5,
        optionFloatable       = 1 << 6,
        optionMovable         = 1 << 7,
        optionResizable       = 1 << 8,
        optionPaneBorder      = 1 << 9,
        optionCaption         = 1 << 10,
        optionGripper         = 1 << 11,
        optionDestroyOnClose  = 1 << 12,
        optionToolbar         = 1 << 13,
        optionActive          = 1 << 14,
        optionGripperTop      = 1 << 15,
        optionMaximized       = 1 << 16,
        optionDockFixed       = 1 << 17,
        optionNotebookDockable= 1 << 18,

        needsRefresh           = 1 << 19, // MEM 2009-03-05 for panes w/o captions that need refreshing

        buttonClose           = 1 << 21,
        buttonMaximize        = 1 << 22,
        buttonMinimize        = 1 << 23,
        buttonPin             = 1 << 24,

        buttonCustom1         = 1 << 26,
        buttonCustom2         = 1 << 27,
        buttonCustom3         = 1 << 28,

        savedHiddenState      = 1 << 30, // used internally
        actionPane            = 1 << 31, // used internally
    };

public:
    wxString name;        // name of the pane
    wxString caption;     // caption displayed on the window
    wxIcon icon;          // icon of the pane

    wxWindow* window;     // window that is in this pane
    wxFrame* frame;       // floating frame window that holds the pane
    unsigned int state;   // a combination of wxPaneState values

    int dock_direction;   // dock direction (top, bottom, left, right, center)
    int dock_layer;       // layer number (0 = innermost layer)
    int dock_row;         // row number on the docking bar (0 = first row)
    int dock_pos;         // position inside the row (0 = first position)

    int notebook_id;      // Notebook associated with pane. -1 if none.

    wxSize best_size;     // size that the layout engine will prefer
    wxSize min_size;      // minimum size the pane window can tolerate
    wxSize max_size;      // maximum size the pane window can tolerate

    wxPoint floating_pos; // position while floating
    wxSize floating_size; // size while floating
    int dock_proportion;  // proportion while docked

    wxAuiPaneButtonArray buttons; // buttons on the pane

    wxRect rect;          // current rectangle (populated by wxAUI)
};

class WXDLLIMPEXP_AUI wxAuiDockInfo
{
public:
    wxAuiDockInfo();
#ifndef SWIG
    wxAuiDockInfo(const wxAuiDockInfo& c);
    wxAuiDockInfo& operator=(const wxAuiDockInfo& c);
#endif
    bool IsOk() const;
    bool IsHorizontal() const;
    bool IsVertical() const;

public:
    wxAuiPaneInfoPtrArray panes; // array of panes
    wxRect rect;                // current rectangle
    int dock_direction;         // dock direction (top, bottom, left, right, center)
    int dock_layer;             // layer number (0 = innermost layer)
    int dock_row;               // row number on the docking bar (0 = first row)
    int size;                   // size of the dock
    int min_size;               // minimum size of a dock (0 if there is no min)
    bool resizable;             // flag indicating whether the dock is resizable
    bool toolbar;               // flag indicating dock contains only toolbars
    bool fixed;                 // flag indicating that the dock operates on
                                // absolute coordinates as opposed to proportional
    bool reserved1;
};

class WXDLLIMPEXP_AUI wxAuiDockingGuideInfo
{
public:
	wxAuiDockingGuideInfo();
#ifndef SWIG
    wxAuiDockingGuideInfo(const wxAuiDockingGuideInfo& c);
    wxAuiDockingGuideInfo& operator=(const wxAuiDockingGuideInfo& c);
#endif

    wxAuiDockingGuideInfo& Host(wxAuiDockingGuide* h) { host = h; return *this; }
    wxAuiDockingGuideInfo& Left() { dock_direction = wxAUI_DOCK_LEFT; return *this; }
    wxAuiDockingGuideInfo& Right() { dock_direction = wxAUI_DOCK_RIGHT; return *this; }
    wxAuiDockingGuideInfo& Top() { dock_direction = wxAUI_DOCK_TOP; return *this; }
    wxAuiDockingGuideInfo& Bottom() { dock_direction = wxAUI_DOCK_BOTTOM; return *this; }
    wxAuiDockingGuideInfo& Center() { dock_direction = wxAUI_DOCK_CENTER; return *this; }
    wxAuiDockingGuideInfo& Centre() { dock_direction = wxAUI_DOCK_CENTRE; return *this; }

public:
    int dock_direction;         // dock direction (top, bottom, left, right, center)
	wxAuiDockingGuide* host;	// window representing the docking target
};

class wxAuiUtils
{
public:
    static void DrawResizeHint(wxDC& dc, const wxRect& rect);
    static void CopyDocksAndPanes(wxAuiDockInfoArray& dest_docks,
        wxAuiPaneInfoArray& dest_panes,
        const wxAuiDockInfoArray& src_docks,
        const wxAuiPaneInfoArray& src_panes);
    static int GetMaxLayer(const wxAuiDockInfoArray& docks, int dock_direction);
    static int GetMaxRow(const wxAuiPaneInfoArray& panes, int direction, int layer);
    static void DoInsertDockLayer(wxAuiPaneInfoArray& panes, int dock_direction,
        int dock_layer);
    static void DoInsertDockRow(wxAuiPaneInfoArray& panes, int dock_direction,
        int dock_layer, int dock_row);
    static void DoInsertPane(wxAuiPaneInfoArray& panes, int dock_direction,
        int dock_layer, int dock_row, int dock_pos);
    static void FindDocks(wxAuiDockInfoArray& docks, int dock_direction,
        int dock_layer, int dock_row, wxAuiDockInfoPtrArray& arr);
    static void FindOppositeDocks(wxAuiDockInfoArray& docks, int dock_direction,
        wxAuiDockInfoPtrArray& arr);
    static wxAuiPaneInfo* FindPaneInDock(const wxAuiDockInfo& dock, wxWindow* window);
    static void GetToolBarDockOffsets(const wxAuiDockInfoArray& docks,
        wxSize& top_left, wxSize& bottom_right);
    static wxRect GetInternalFrameRect(wxWindow* window,
        const wxAuiDockInfoArray& docks);
    static int CheckEdgeDrop(wxWindow* window, const wxAuiDockInfoArray& docks,
        const wxPoint& pt);
    static void RemovePaneFromDocks(wxAuiDockInfoArray& docks,
        wxAuiPaneInfo& pane, wxAuiDockInfo* ex_cept = NULL);
    static void RenumberDockRows(wxAuiDockInfoPtrArray& docks);
    static bool SetActivePane(wxAuiPaneInfoArray& panes, wxWindow* active_pane);
    static void ShowDockingGuides(const wxAuiDockingGuideInfoArray& guides, bool show);
    static int PaneSortFunc(wxAuiPaneInfo** p1, wxAuiPaneInfo** p2);
    static void SortPanes(wxAuiPaneInfoPtrArray& panes);
    static wxAuiPaneInfo* GetNotebookRoot(wxAuiPaneInfoArray& panes,
        int notebook_id);
    static wxString EscapeDelimiters(const wxString& s);
    static wxString SavePaneInfo(wxAuiPaneInfo& paneInfo);
    static void LoadPaneInfo(wxString panePart, wxAuiPaneInfo& paneInfo);
};

#endif // wxUSE_AUI
#endif //_WX_DOCKINFO_H_
