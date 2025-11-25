#pragma once
/////////////////////////////////////////////////////////////////////////////
// Name:        treelistctrl.h
// Purpose:     wxTreeListCtrl class
// Author:      Robert Roebling
// Maintainer:  Otto Wyss
// Created:     01/02/97
// RCS-ID:      $Id: treelistctrl.h,v 1.35 2008/07/28 13:55:12 pgriddev Exp $
// Copyright:   (c) 2004 Robert Roebling, Julian Smart, Alberto Griggio,
//              Vadim Zeitlin, Otto Wyss
// Licence:     wxWindows
/////////////////////////////////////////////////////////////////////////////

//#if defined(__GNUG__) && !defined(__APPLE__)
//    #pragma interface "treelistctrl.h"
//#endif

#include <wx/treectrl.h>

namespace  SMC 
{

class WXDLLEXPORT wxTreeListItem;
class WXDLLEXPORT wxTreeListHeaderWindow;
class WXDLLEXPORT wxTreeListMainWindow;

#define wxTR_COLUMN_LINES 0x1000 // put border around items
#define wxTR_VIRTUAL      0x4000 // The application provides items text on demand.

// Using this typedef removes an ambiguity when calling Remove()
#ifdef __WXMSW__
#if !wxCHECK_VERSION(2, 5, 0)
typedef long wxTreeItemIdValue;
#else
typedef void *wxTreeItemIdValue;
#endif
#endif

//-----------------------------------------------------------------------------
// wxTreeListColumnAttrs
//-----------------------------------------------------------------------------

enum {
    DEFAULT_COL_WIDTH = 100
};

class WXDLLEXPORT wxTreeListColumnInfo: public wxObject {

public:
    wxTreeListColumnInfo (const wxString &text = wxEmptyString,
                          int width = DEFAULT_COL_WIDTH,
                          int flag = wxALIGN_LEFT,
                          int image = -1,
                          bool shown = true,
                          bool edit = false) {
        m_text = text;
        m_width = width;
        m_flag = flag;
        m_image = image;
        m_selected_image = -1;
        m_shown = shown;
        m_edit = edit;
    }

    wxTreeListColumnInfo (const wxTreeListColumnInfo& other) {
        m_text = other.m_text;
        m_width = other.m_width;
        m_flag = other.m_flag;
        m_image = other.m_image;
        m_selected_image = other.m_selected_image;
        m_shown = other.m_shown;
        m_edit = other.m_edit;
    }

    virtual ~wxTreeListColumnInfo() {}

    // get/set
    wxString GetText() const { return m_text; }

    wxTreeListColumnInfo& SetText (const wxString& text) { m_text = text; return *this; }

    int GetWidth() const { return m_width; }
    wxTreeListColumnInfo& SetWidth (int width) { m_width = width; return *this; }

    int GetAlignment() const { return m_flag; }
    wxTreeListColumnInfo& SetAlignment (int flag) { m_flag = flag; return *this; }

    int GetImage() const { return m_image; }
    wxTreeListColumnInfo& SetImage (int image) { m_image = image; return *this; }

    int GetSelectedImage() const { return m_selected_image; }
    wxTreeListColumnInfo& SetSelectedImage (int image) { m_selected_image = image; return *this; }

    bool IsEditable() const { return m_edit; }
    wxTreeListColumnInfo& SetEditable (bool edit)
        { m_edit = edit; return *this; }

    bool IsShown() const { return m_shown; }
    wxTreeListColumnInfo& SetShown(bool shown) { m_shown = shown; return *this; }

private:
    wxString m_text;
    int m_width;
    int m_flag;
    int m_image;
    int m_selected_image;
    bool m_shown;
    bool m_edit;
};

//----------------------------------------------------------------------------
// wxTreeListCtrl - the multicolumn tree control
//----------------------------------------------------------------------------

// modes for navigation
const int wxTL_MODE_NAV_FULLTREE = 0x0000; // default
const int wxTL_MODE_NAV_EXPANDED = 0x0001;
const int wxTL_MODE_NAV_VISIBLE  = 0x0002;
const int wxTL_MODE_NAV_LEVEL    = 0x0004;

// modes for FindItem
const int wxTL_MODE_FIND_EXACT   = 0x0000; // default
const int wxTL_MODE_FIND_PARTIAL = 0x0010;
const int wxTL_MODE_FIND_NOCASE  = 0x0020;

// additional flag for HitTest
const int wxTREE_HITTEST_ONITEMCOLUMN = 0x2000;
extern WXDLLEXPORT const wxChar* wxTreeListCtrlNameStr;


class WXDLLEXPORT wxTreeListCtrl : public wxControl
{
public:
    // creation
    // --------
    wxTreeListCtrl()
        : m_header_win(0), m_main_win(0), m_headerHeight(0)
    {}

    wxTreeListCtrl(wxWindow *parent, wxWindowID id = -1,
               const wxPoint& pos = wxDefaultPosition,
               const wxSize& size = wxDefaultSize,
               signed int style = wxTR_DEFAULT_STYLE,
               const wxValidator &validator = wxDefaultValidator,
               const wxString& name = wxTreeListCtrlNameStr )
        : m_header_win(0), m_main_win(0), m_headerHeight(0)
    {
        Create(parent, id, pos, size, style, validator, name);
    }

    virtual ~wxTreeListCtrl() {}

    bool Create(wxWindow *parent, wxWindowID id = -1,
                const wxPoint& pos = wxDefaultPosition,
                const wxSize& size = wxDefaultSize,
                signed int style = wxTR_DEFAULT_STYLE,
                const wxValidator &validator = wxDefaultValidator,
                const wxString& name = wxTreeListCtrlNameStr );

    void Refresh(bool erase=TRUE, const wxRect* rect=NULL);
    void SetFocus();

    // 2008-09-25 MEM added
    virtual void NotifySetFocusEvent();
    virtual void NotifyKillFocusEvent();

    // accessors
    // ---------

    // get the total number of items in the control
    size_t GetCount() const;

    // indent is the number of pixels the children are indented relative to
    // the parents position. SetIndent() also redraws the control
    // immediately.
#ifdef UNUSED_WX_CODE
    unsigned int GetIndent() const;
#endif // UNUSED_WX_CODE
#ifdef UNUSED_WX_CODE
    void SetIndent(unsigned int indent);
#endif // UNUSED_WX_CODE

#ifdef UNUSED_WX_CODE
    // line spacing is the space above and below the text on each line
    unsigned int GetLineSpacing() const;
#endif // UNUSED_WX_CODE
#ifdef UNUSED_WX_CODE
    void SetLineSpacing(unsigned int spacing);
#endif // UNUSED_WX_CODE

    // image list: these functions allow to associate an image list with
    // the control and retrieve it. Note that when assigned with
    // SetImageList, the control does _not_ delete
    // the associated image list when it's deleted in order to allow image
    // lists to be shared between different controls. If you use
    // AssignImageList, the control _does_ delete the image list.
    //
    // The normal image list is for the icons which correspond to the
    // normal tree item state (whether it is selected or not).
    // Additionally, the application might choose to show a state icon
    // which corresponds to an app-defined item state (for example,
    // checked/unchecked) which are taken from the state image list.
#ifdef UNUSED_WX_CODE
    wxImageList *GetImageList() const;
#endif // UNUSED_WX_CODE
#ifdef UNUSED_WX_CODE
    wxImageList *GetStateImageList() const;
#endif // UNUSED_WX_CODE
#ifdef UNUSED_WX_CODE
    wxImageList *GetButtonsImageList() const;
#endif // UNUSED_WX_CODE

    void SetImageList(wxImageList *imageList);
#ifdef UNUSED_WX_CODE
    void SetStateImageList(wxImageList *imageList);
#endif // UNUSED_WX_CODE
#ifdef UNUSED_WX_CODE
    void SetButtonsImageList(wxImageList *imageList);
#endif // UNUSED_WX_CODE
#ifdef UNUSED_WX_CODE
    void AssignImageList(wxImageList *imageList);
#endif // UNUSED_WX_CODE
#ifdef UNUSED_WX_CODE
    void AssignStateImageList(wxImageList *imageList);
#endif // UNUSED_WX_CODE
#ifdef UNUSED_WX_CODE
    void AssignButtonsImageList(wxImageList *imageList);
#endif // UNUSED_WX_CODE


    // Functions to work with columns

#ifdef UNUSED_WX_CODE
    // adds a column
    void AddColumn (const wxString& text,
                    int width = DEFAULT_COL_WIDTH,
                    int flag = wxALIGN_LEFT,
                    int image = -1,
                    bool shown = true,
                    bool edit = false) {
        AddColumn (wxTreeListColumnInfo (text, width, flag, image, shown, edit));
    }
#endif // UNUSED_WX_CODE
    void AddColumn (const wxTreeListColumnInfo& colInfo);

#ifdef UNUSED_WX_CODE
    // inserts a column before the given one
    void InsertColumn (int before,
                       const wxString& text,
                       int width = DEFAULT_COL_WIDTH,
                       int flag = wxALIGN_LEFT,
                       int image = -1,
                       bool shown = true,
                       bool edit = false) {
        InsertColumn (before,
                      wxTreeListColumnInfo (text, width, flag, image, shown, edit));
    }
#endif // UNUSED_WX_CODE
#ifdef UNUSED_WX_CODE
    void InsertColumn (int before, const wxTreeListColumnInfo& colInfo);
#endif // UNUSED_WX_CODE

#ifdef UNUSED_WX_CODE
    // deletes the given column - does not delete the corresponding column
    void RemoveColumn (int column);
#endif // UNUSED_WX_CODE

    // returns the number of columns in the ctrl
    int GetColumnCount() const;

#ifdef UNUSED_WX_CODE
    // tells which column is the "main" one, i.e. the "threaded" one
    void SetMainColumn (int column);
#endif // UNUSED_WX_CODE
    int GetMainColumn() const;

#ifdef UNUSED_WX_CODE
    void SetColumn (int column, const wxTreeListColumnInfo& colInfo);
#endif // UNUSED_WX_CODE
    wxTreeListColumnInfo& GetColumn (int column);
    const wxTreeListColumnInfo& GetColumn (int column) const;

#ifdef UNUSED_WX_CODE
    void SetColumnText (int column, const wxString& text);
#endif // UNUSED_WX_CODE
    wxString GetColumnText (int column) const;

    void SetColumnWidth (int column, int width);
    int GetColumnWidth (int column) const;

#ifdef UNUSED_WX_CODE
    void SetColumnAlignment (int column, int flag);
#endif // UNUSED_WX_CODE
#ifdef UNUSED_WX_CODE
    int GetColumnAlignment (int column) const;
#endif // UNUSED_WX_CODE

#ifdef UNUSED_WX_CODE
    void SetColumnImage (int column, int image);
#endif // UNUSED_WX_CODE
#ifdef UNUSED_WX_CODE
    int GetColumnImage (int column) const;
#endif // UNUSED_WX_CODE

    void SetColumnShown (int column, bool shown = true);
    bool IsColumnShown (int column) const;

#ifdef UNUSED_WX_CODE
    void SetColumnEditable (int column, bool edit = true);
#endif // UNUSED_WX_CODE
#ifdef UNUSED_WX_CODE
    bool IsColumnEditable (int column) const;
#endif // UNUSED_WX_CODE

    // Functions to work with items.

    // accessors
    // ---------

    // retrieve item's label (of the main column)
    wxString GetItemText (const wxTreeItemId& item) const
        { return GetItemText (item, GetMainColumn()); }
    // retrieves item's label of the given column
    wxString GetItemText (const wxTreeItemId& item, int column) const;

    // get one of the images associated with the item (normal by default)
    int GetItemImage (const wxTreeItemId& item,
                      wxTreeItemIcon which = wxTreeItemIcon_Normal) const
    { return GetItemImage (item, GetMainColumn(), which); }
    int GetItemImage (const wxTreeItemId& item, int column,
                      wxTreeItemIcon which = wxTreeItemIcon_Normal) const;

    // get the data associated with the item
    wxTreeItemData *GetItemData (const wxTreeItemId& item) const;

#ifdef UNUSED_WX_CODE
    bool GetItemBold (const wxTreeItemId& item) const;
#endif // UNUSED_WX_CODE
#ifdef UNUSED_WX_CODE
    wxColour GetItemTextColour (const wxTreeItemId& item) const;
#endif // UNUSED_WX_CODE
    wxColour GetItemBackgroundColour (const wxTreeItemId& item) const;
    wxFont GetItemFont (const wxTreeItemId& item) const;

    // modifiers

#ifdef UNUSED_WX_CODE
    // set item's label
    void SetItemText (const wxTreeItemId& item, const wxString& text)
        { SetItemText (item, GetMainColumn(), text); }
#endif // UNUSED_WX_CODE
    void SetItemText (const wxTreeItemId& item, int column, const wxString& text);

    // get one of the images associated with the item (normal by default)
    void SetItemImage (const wxTreeItemId& item, int image,
                       wxTreeItemIcon which = wxTreeItemIcon_Normal)
        { SetItemImage (item, GetMainColumn(), image, which); }
    // the which parameter is ignored for all columns but the main one
    void SetItemImage (const wxTreeItemId& item, int column, int image,
                       wxTreeItemIcon which = wxTreeItemIcon_Normal);

#ifdef UNUSED_WX_CODE
    // associate some data with the item
    void SetItemData (const wxTreeItemId& item, wxTreeItemData *data);
#endif // UNUSED_WX_CODE

#ifdef UNUSED_WX_CODE
    // force appearance of [+] button near the item. This is useful to
    // allow the user to expand the items which don't have any children now
    // - but instead add them only when needed, thus minimizing memory
    // usage and loading time.
    void SetItemHasChildren(const wxTreeItemId& item, bool has = true);
#endif // UNUSED_WX_CODE

    // the item will be shown in bold
    void SetItemBold (const wxTreeItemId& item, bool bold = true);

    // set the item's text colour
    void SetItemTextColour (const wxTreeItemId& item, const wxColour& colour);

    // set the item's background colour
    void SetItemBackgroundColour (const wxTreeItemId& item, const wxColour& colour);

    // set the item's font (should be of the same height for all items)
    void SetItemFont (const wxTreeItemId& item, const wxFont& font);

    // set the window font
    virtual bool SetFont ( const wxFont &font );

#ifdef UNUSED_WX_CODE
    // set the styles.
    void SetWindowStyle (const long styles);
#endif // UNUSED_WX_CODE
    long GetWindowStyle() const;
    long GetWindowStyleFlag () const { return GetWindowStyle(); }

    // item status inquiries
    // ---------------------

#ifdef UNUSED_WX_CODE
    // is the item visible (it might be outside the view or not expanded)?
    bool IsVisible (const wxTreeItemId& item, bool fullRow = false) const;
#endif // UNUSED_WX_CODE
    // does the item has any children?
    bool HasChildren (const wxTreeItemId& item) const;
    // is the item expanded (only makes sense if HasChildren())?
    bool IsExpanded (const wxTreeItemId& item) const;
    // is this item currently selected (the same as has focus)?
    bool IsSelected (const wxTreeItemId& item) const;
#ifdef UNUSED_WX_CODE
    // is item text in bold font?
    bool IsBold (const wxTreeItemId& item) const;
#endif // UNUSED_WX_CODE
    // does the layout include space for a button?

    // number of children
    // ------------------

#ifdef UNUSED_WX_CODE
    // if 'recursively' is FALSE, only immediate children count, otherwise
    // the returned number is the number of all items in this branch
    size_t GetChildrenCount (const wxTreeItemId& item, bool recursively = true);
#endif // UNUSED_WX_CODE

    // navigation
    // ----------

    // wxTreeItemId.IsOk() will return FALSE if there is no such item

    // get the root tree item
    wxTreeItemId GetRootItem() const;

    // get the item currently selected (may return NULL if no selection)
    wxTreeItemId GetSelection() const;

    // get the items currently selected, return the number of such item
    size_t GetSelections (wxArrayTreeItemIds&) const;

    // get the parent of this item (may return NULL if root)
    wxTreeItemId GetItemParent (const wxTreeItemId& item) const;

    // for this enumeration function you must pass in a "cookie" parameter
    // which is opaque for the application but is necessary for the library
    // to make these functions reentrant (i.e. allow more than one
    // enumeration on one and the same object simultaneously). Of course,
    // the "cookie" passed to GetFirstChild() and GetNextChild() should be
    // the same!

    // get child of this item
#if !wxCHECK_VERSION(2, 5, 0)
    wxTreeItemId GetFirstChild(const wxTreeItemId& item, long& cookie) const;
    wxTreeItemId GetNextChild(const wxTreeItemId& item, long& cookie) const;
#ifdef UNUSED_WX_CODE
    wxTreeItemId GetPrevChild(const wxTreeItemId& item, long& cookie) const;
    wxTreeItemId GetLastChild(const wxTreeItemId& item, long& cookie) const;
#endif // UNUSED_WX_CODE
#else
    wxTreeItemId GetFirstChild(const wxTreeItemId& item, wxTreeItemIdValue& cookie) const;
    wxTreeItemId GetNextChild(const wxTreeItemId& item, wxTreeItemIdValue& cookie) const;
#ifdef UNUSED_WX_CODE
    wxTreeItemId GetPrevChild(const wxTreeItemId& item, wxTreeItemIdValue& cookie) const;
    wxTreeItemId GetLastChild(const wxTreeItemId& item, wxTreeItemIdValue& cookie) const;
#endif // UNUSED_WX_CODE
#endif

    // get sibling of this item
#ifdef UNUSED_WX_CODE
    wxTreeItemId GetNextSibling(const wxTreeItemId& item) const;
#endif // UNUSED_WX_CODE
#ifdef UNUSED_WX_CODE
    wxTreeItemId GetPrevSibling(const wxTreeItemId& item) const;
#endif // UNUSED_WX_CODE

    // get item in the full tree (currently only for internal use)
    wxTreeItemId GetNext(const wxTreeItemId& item) const;
#ifdef UNUSED_WX_CODE
    wxTreeItemId GetPrev(const wxTreeItemId& item) const;
#endif // UNUSED_WX_CODE

#ifdef UNUSED_WX_CODE
    // get expanded item, see IsExpanded()
    wxTreeItemId GetFirstExpandedItem() const;
#endif // UNUSED_WX_CODE
#ifdef UNUSED_WX_CODE
    wxTreeItemId GetNextExpanded(const wxTreeItemId& item) const;
#endif // UNUSED_WX_CODE
#ifdef UNUSED_WX_CODE
    wxTreeItemId GetPrevExpanded(const wxTreeItemId& item) const;
#endif // UNUSED_WX_CODE

    // get visible item, see IsVisible()
    wxTreeItemId GetFirstVisibleItem(bool fullRow = false) const;
    wxTreeItemId GetNextVisible(const wxTreeItemId& item, bool fullRow = false) const;
#ifdef UNUSED_WX_CODE
    wxTreeItemId GetPrevVisible(const wxTreeItemId& item, bool fullRow = false) const;
#endif // UNUSED_WX_CODE

    // operations
    // ----------

    // add the root node to the tree
    wxTreeItemId AddRoot (const wxString& text,
                          int image = -1, int selectedImage = -1,
                          wxTreeItemData *data = NULL);

#ifdef UNUSED_WX_CODE
    // insert a new item in as the first child of the parent
    wxTreeItemId PrependItem (const wxTreeItemId& parent,
                              const wxString& text,
                              int image = -1, int selectedImage = -1,
                              wxTreeItemData *data = NULL);
#endif // UNUSED_WX_CODE

    // insert a new item after a given one
    wxTreeItemId InsertItem (const wxTreeItemId& parent,
                             const wxTreeItemId& idPrevious,
                             const wxString& text,
                             int image = -1, int selectedImage = -1,
                             wxTreeItemData *data = NULL);

    // insert a new item before the one with the given index
    wxTreeItemId InsertItem (const wxTreeItemId& parent,
                             size_t index,
                             const wxString& text,
                             int image = -1, int selectedImage = -1,
                             wxTreeItemData *data = NULL);

    // insert a new item in as the last child of the parent
    wxTreeItemId AppendItem (const wxTreeItemId& parent,
                             const wxString& text,
                             int image = -1, int selectedImage = -1,
                             wxTreeItemData *data = NULL);

    // delete this item (except root) + children and associated data if any
    void Delete (const wxTreeItemId& item);
    // delete all children (but don't delete the item itself)
    void DeleteChildren (const wxTreeItemId& item);
    // delete the root and all its children from the tree
    void DeleteRoot();

    // expand this item
    void Expand (const wxTreeItemId& item);
    // expand this item and all subitems recursively
    void ExpandAll (const wxTreeItemId& item);
    // collapse the item without removing its children
    void Collapse (const wxTreeItemId& item);
    // collapse this item and all subitems recursively without removing children
    void CollapseAll(const wxTreeItemId& item);
#ifdef UNUSED_WX_CODE
    // collapse the item and remove all children
    void CollapseAndReset(const wxTreeItemId& item); //? TODO ???
#endif // UNUSED_WX_CODE
#ifdef UNUSED_WX_CODE
    // toggles the current state
    void Toggle (const wxTreeItemId& item);
#endif // UNUSED_WX_CODE

    // remove the selection from currently selected item (if any)
#ifdef UNUSED_WX_CODE
    void Unselect();
#endif // UNUSED_WX_CODE
    void UnselectAll();
    // select this item - return true if selection was allowed (no veto)
    bool SelectItem (const wxTreeItemId& item,
                     const wxTreeItemId& last = (wxTreeItemId*)NULL,
                     bool unselect_others = true);
#ifdef UNUSED_WX_CODE
    // select all items in the expanded tree
    void SelectAll();
#endif // UNUSED_WX_CODE
    // make sure this item is visible (expanding the parent item and/or
    // scrolling to this item if necessary)
    void EnsureVisible (const wxTreeItemId& item);
#ifdef UNUSED_WX_CODE
    // scroll to this item (but don't expand its parent)
    void ScrollTo (const wxTreeItemId& item);
#endif // UNUSED_WX_CODE

    // The first function is more portable (because easier to implement
    // on other platforms), but the second one returns some extra info.
#ifdef UNUSED_WX_CODE
    wxTreeItemId HitTest (const wxPoint& point)
        { int flags; int column; return HitTest (point, flags, column); }
#endif // UNUSED_WX_CODE
    wxTreeItemId HitTest (const wxPoint& point, int& flags)
        { int column; return HitTest (point, flags, column); }
    wxTreeItemId HitTest (const wxPoint& point, int& flags, int& column);

#ifdef UNUSED_WX_CODE
    // get the bounding rectangle of the item (or of its label only)
    bool GetBoundingRect (const wxTreeItemId& item, wxRect& rect,
                          bool textOnly = false) const;
#endif // UNUSED_WX_CODE

#ifdef UNUSED_WX_CODE
    // Start editing the item label: this (temporarily) replaces the item
    // with a one line edit control. The item will be selected if it hadn't
    // been before.
    void EditLabel (const wxTreeItemId& item)
        { EditLabel (item, GetMainColumn()); }
#endif // UNUSED_WX_CODE 
#ifdef UNUSED_WX_CODE
    // edit item's label of the given column
    void EditLabel (const wxTreeItemId& item, int column);
#endif // UNUSED_WX_CODE

    // virtual mode
    virtual wxString OnGetItemText( wxTreeItemData* item, signed int column ) const;

    // sorting
    // this function is called to compare 2 items and should return -1, 0
    // or +1 if the first item is less than, equal to or greater than the
    // second one. The base class version performs alphabetic comparaison
    // of item labels (GetText)
    virtual int OnCompareItems (const wxTreeItemId& item1, const wxTreeItemId& item2);
#ifdef UNUSED_WX_CODE
    // sort the children of this item using OnCompareItems
    // NB: this function is not reentrant and not MT-safe (FIXME)!
    void SortChildren(const wxTreeItemId& item);
#endif // UNUSED_WX_CODE

    // searching
    wxTreeItemId FindItem (const wxTreeItemId& item, const wxString& str, int mode = 0);

    // overridden base class virtuals
    virtual bool SetBackgroundColour (const wxColour& colour);
    virtual bool SetForegroundColour (const wxColour& colour);

#ifdef UNUSED_WX_CODE
    // drop over item
    void SetDragItem (const wxTreeItemId& item = (wxTreeItemId*)NULL);
#endif // UNUSED_WX_CODE


    wxTreeListHeaderWindow* GetHeaderWindow() const
        { return m_header_win; }

    wxTreeListMainWindow* GetMainWindow() const
        { return m_main_win; }

    virtual wxSize DoGetBestSize() const;

#ifdef UNUSED_WX_CODE
    // MEM added convenience functions since wxTreeListItem is opaque. Note that they are not virtual for the same reason
    wxTreeListItem * GetTreeListItemFromId(wxTreeItemId& target);
#endif // UNUSED_WX_CODE
#ifdef UNUSED_WX_CODE
    wxTreeItemData * GetTreeListItemDataFromId(wxTreeItemId& target);
#endif // UNUSED_WX_CODE
    // MEM added so that the rectangle isn't drawn around the wrong item. This (plus EnsureVisible and SelectItem) 
    // is equivalent to the OnMouse
    virtual void MakeItemCurrent(const wxTreeItemId& item);

protected:
    // header window, responsible for column visualization and manipulation
    wxTreeListHeaderWindow* m_header_win;

    // main window, the "true" tree ctrl
    wxTreeListMainWindow* m_main_win;

    void CalculateAndSetHeaderHeight();
    void DoHeaderLayout();
    void OnSize(wxSizeEvent& event);

private:
    int m_headerHeight;

    DECLARE_EVENT_TABLE()
    DECLARE_DYNAMIC_CLASS(wxTreeListCtrl)
};
}


