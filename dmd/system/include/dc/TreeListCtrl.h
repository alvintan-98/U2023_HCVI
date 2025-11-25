//
// - TreeListCtrl.h
//

#ifndef __C__TREE_LIST_CONTROL__H__
#define __C__TREE_LIST_CONTROL__H__

#include <wx/treectrl.h>

// TCL Row type mask definitions
#define TCLRT_DISABLED      0x0001

// This class conatains data for ListControl's row (i.e. text for each column)
// It is derrived from wxTreeItemData, so that it can be bound to tree items

struct TlcCell
{
    wxString        strCellText;
    wxColour        colourCell;
    wxColour        colourFrgCell;
};

WX_DEFINE_ARRAY(TlcCell*, wxTlcCellArray);

class wxCTLCRow :   public wxTreeItemData
{
public:
    int                             m_type; // bit mask of TCLRT_XXX values
    // An array of texts for each column in the list control
    wxTlcCellArray                  m_arrCellProp;
    void*                           m_ptrClientData;    // to set client data to item
    bool                            m_bEnable;          // being set by EnableRow(bool bEnable) function

    wxColour                        m_BkgColour;        // being set by SetRowColour function
    wxColour                        m_BkgSelColour;     // being set by SetRowColourSelected function
    wxColour                        m_FrgColour;        // being set by SetRowColour function
    wxColour                        m_FrgSelColour;     // being set by SetRowColourSelected function

    wxCTLCRow();
    virtual ~wxCTLCRow();
};

// Column Types definitions
#define CT_ALLOW_EDIT       0x0001
#define CT_ALLOW_HIDE       0x0002  // may wait for a while
#define CT_CHECK_BOX        0x0004  // may wait for a while

#define CT_VISIBLE          0x0100

#define CT_DEFAULT          0x0002

class wxCTreeLstCtrlEvent;

class wxCTreeListCtrl;
class wxListWindow;
class wxCellsWindow;
class wxTLCHeaderButton : public wxButton
{
public:
    wxTLCHeaderButton(wxWindow* parent, wxCTreeListCtrl* pCTreeListCtrl, wxListWindow* pListWindow, wxWindowID id, const wxString& label, const wxPoint& pos, const wxSize& size = wxDefaultSize, long style = 0);
    ~wxTLCHeaderButton();

    wxTLCHeaderButton& operator =(wxTLCHeaderButton& TLCButton);

    void SetLeftPos(int iPos){m_iLeftPos = iPos;}
    int GetLeftPos(){return m_iLeftPos;}

    void SetButtonWidth(int iWidth){m_iWidth = iWidth;}
    int GetButtonWidth(){return m_iWidth;}
    void SetCellsWindowPtr(wxCellsWindow* pCellsWindow){m_pCellsWindow = pCellsWindow;}

    wxWindow*           m_pParent;
    wxListWindow*       m_pListWindow;
    wxCTreeListCtrl*    m_pCTreeListCtrl;
    wxCellsWindow*      m_pCellsWindow;
    int                 m_iLeftPos;
    int                 m_iWidth;
    bool                m_bAllowResize;

    void OnAllMouseEvents(wxMouseEvent& event);
    void OnMouseCaptureLost(wxMouseCaptureLostEvent& event);

    DECLARE_CLASS(wxTLCHeaderButton)
    DECLARE_EVENT_TABLE()
};

class wxCTLCColumn
{
public:
    wxCTLCColumn();
    ~wxCTLCColumn();

    void SetColumnBkgColour(wxColour& colour){m_ColumnBkgColour = colour;}
    wxColour GetColumnBkgColour(){return m_ColumnBkgColour;}

    void SetColumnFrgColour(const wxColour& colour){m_ColumnFrgColour = colour;}
    wxColour GetColumnFrgColour(){return m_ColumnFrgColour;}

    wxString m_strHeaderName;
    int m_iType;
    int m_iWidth;
    int m_iLeftPos;

    // In case of reseting customer's settings
    int m_iInitialPosition;
    int m_iInitialType;
    int m_iInitialWidth;

    // Default values
    int m_iDefaultPosition;
    int m_iDefaultType;

    wxTLCHeaderButton* pHeaderButton;

//    ArrayOfTxtCtrls m_arrpCells;
protected:
    wxColour m_ColumnBkgColour;
    wxColour m_ColumnFrgColour;
};

WX_DEFINE_ARRAY(wxCTLCColumn*, ArrayOfColumns);

class wxTLCTree : public wxTreeCtrl
{
public:
    wxTLCTree(wxWindow* parent, wxWindowID id, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxTR_DEFAULT_STYLE);
    ~wxTLCTree();

    int m_iVertScrollPos;
//  bool GetCtrlKeyStatus(){return m_bContDown;}
protected:
    wxCTreeListCtrl* m_pCTreeListCtrl;
    bool m_bScrollEvtPending;   // pos. - up, neg. - down

    int GetExpandedLinesCount();

    // Events handler's declarations
    void OnLineUp(wxScrollWinEvent& event);
    void OnLineDown(wxScrollWinEvent& event);
    void OnPageUp(wxScrollWinEvent& event);
    void OnPageDown(wxScrollWinEvent& event);
    void OnThumbtruck(wxScrollWinEvent& event);

//  void OnMouseWheel(wxMouseEvent& event);
    void OnAllMouseEvents(wxMouseEvent& event);

    void OnAfterScroll(wxEvent& event);
    // End of events handler's declarations

    DECLARE_CLASS(wxTLCTree)
    DECLARE_EVENT_TABLE()
};

class ListCtrlCell;
class wxCellsWindow : public wxWindow
{
public:
    wxCellsWindow(wxWindow* parent, wxCTreeListCtrl* pCTreeListCtrl, wxWindowID id = -1, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize);
    ~wxCellsWindow();

    void DoColumnsResize(int iResizeWidth);
    void EndResizing(bool bResizeCol = TRUE);
    bool GetResizeState(){return m_bAllowResize;}
    void RefreshItem(wxTreeItemId item);
    wxCTreeListCtrl* GetTreeListCtrlPtr(){return m_pCTreeListCtrl;}
    void SetTreeListCtrlPtr(wxCTreeListCtrl* pCTreeListCtrl){m_pCTreeListCtrl = pCTreeListCtrl;}
    bool m_bAllowOnPaint;
    ListCtrlCell* GetListCtrlCell(){return m_pListCtrlCell;}
protected:
    wxCTreeListCtrl*    m_pCTreeListCtrl;
    wxListWindow*       m_pListWindow;
    bool                m_bAllowResize;
    wxCTLCColumn*       m_pActiveColumn;

    ListCtrlCell* m_pListCtrlCell;
    // Events handler's declarations

    void OnAllMouseEvents(wxMouseEvent& event);
    void OnPaint(wxPaintEvent& event);

    // End of events handler's declarations

    wxRect GetInvalidCells(wxRect rectInvalPxl);
    int GetColumnFromIndent(int iIndent);
    int GetRowFromPoint(wxTreeItemId& Id, int iVertPos);
    int GetHeaderButtonHeight();
    void GetCellBkgColour(const wxTreeItemId& item, int iColumn, wxColour& colourText, wxColour& colourBkg);
    int GetVerticalOffset(int& iFirstVisibleItemNum, wxTreeItemId& FirstVisibleItemId);

    void OnMouseCaptureLost(wxMouseCaptureLostEvent& event);

    DECLARE_CLASS(wxCellsWindow)
    DECLARE_EVENT_TABLE()
};

class ListCtrlCell : public wxTextCtrl
{
public:
    ListCtrlCell(wxWindow* parent, wxWindowID id, const wxString& value = wxT(""), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxSIMPLE_BORDER);
    virtual ~ListCtrlCell();

    void SetRowCol(wxTreeItemId Id, int iRow, int iColumn);
    void CloseCell();
private:

    // Event handlers
    void OnKillFocus(wxFocusEvent& event);    // Tries to validate changes and exit edit mode
    void OnKeyDown(wxKeyEvent& event);
    void OnEnter(wxCommandEvent& event);
    // End of event handlers

    //  Row/Column in parent List Control (wxListWindow)
    int m_iRow;
    int m_iColumn;
    wxTreeItemId m_Id;  // The Id of the m_iRow

    wxCellsWindow* m_pCellsWindow;

    DECLARE_CLASS(ListCtrlCell)

    DECLARE_EVENT_TABLE()
};

class wxListWindow : public wxScrolledWindow
{
public:
    wxListWindow(wxWindow* parent, wxWindowID id = -1, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize);
    ~wxListWindow();

    void RecalcScrollLayout();
    int GetScrollUnit(){return m_iUnit;}
protected:
    wxCTreeListCtrl*    m_pCTreeListCtrl;
    wxCellsWindow*      m_pCellsWindow;
    int                 m_iUnit;

    // Events handler's declarations
    // End of events handler's declarations

    DECLARE_CLASS(wxListWindow)
    DECLARE_EVENT_TABLE()

};

class wxCTreeListCtrl   :   public wxPanel
{
public:
// Construction/Destruction
    wxCTreeListCtrl(wxWindow* parent, wxWindowID id = -1, 
                const wxPoint& pos = wxDefaultPosition, 
                const wxSize& size = wxDefaultSize, long style = wxTR_DEFAULT_STYLE);
    virtual ~wxCTreeListCtrl();

// Initialization (TLC Configuration):
    
    // delete all Configuration and the Data
    // (Use DeleteAllItems() to delete only the Data)
    void Clear();

    // List control's columns construction/deletion:
    // (in first version return false and do nothing if there is data in a control.
    // i.e. require columns configuration before filling the TreeListCtrl with data
    // and then freeze the configuration. In later version go through all data and 
    // make a proper column data changes.)
    bool AddColumn(const char* szTitle, int iType = CT_DEFAULT, int width = -1);
    bool InsertColumn(int ndxColumn, const char* szTitle, int iType = CT_DEFAULT, int width = -1);
    bool DeleteColumn(int ndxColumn);
    
    const char* GetColumnName(int ndxColumn);
    void SetColumnName(int ndxColumn, const char* szNewName);

    // Exactly as in wxTreeCtrl
    void SetImageList(wxImageList* imageList);
    void AssignImageList(wxImageList* imageList);

    // Call create after setting TLC configuration to create subcontrols
    void Create();

    // All are analogs of wxTreeCtrl, except that it takes void* pointer to client defined data 
    // instead of wxTreeItemData*.
    // If 'data' is NULL, an empty wxCTLCRow should be created and assigned.
    wxTreeItemId AddRoot(const wxString& text, int image = -1, int selImage = -1, void* pClientData = NULL);
    wxTreeItemId AppendItem(const wxTreeItemId& parent, const wxString& text, int image = -1, int selImage = -1, void* pClientData = NULL);
    wxTreeItemId InsertItem(const wxTreeItemId& parent, const wxTreeItemId& previous, const wxString& text, int image = -1, int selImage = -1, void* pClientData = NULL);
    wxTreeItemId InsertItem(const wxTreeItemId& parent, size_t before, const wxString& text, int image = -1, int selImage = -1, void* pClientData = NULL);

    // Set/Get associated wxCTLCRow::m_ptrClientData
    bool SetItemData(const wxTreeItemId& item, void* pData);
    bool GetItemData(const wxTreeItemId& item, void*& pData);

    // Exactly as in wxTreeCtrl
    void Delete(const wxTreeItemId& item);
    void DeleteChildren(const wxTreeItemId& item);
    void DeleteAllItems();

    // If bEnable is FALSE, then this row in List Ctrl part would be drawed
    // with different color and would not react on mouse clicks.
    bool EnableItem(const wxTreeItemId& item, bool bEnable = TRUE);
    bool IsEnabled(const wxTreeItemId& item);
    
    // Set/Get column text for row. If ndxColumn = -1, then tree item name should be changed
    virtual void SetItemText(const wxTreeItemId& item, int ndxColumn, const char* szText);
    wxString GetItemtext(const wxTreeItemId& item, int ndxColumn);

    void SetItemTextColour(const wxTreeItemId& item, const wxColour& col);
    wxColour GetItemTextColour(const wxTreeItemId& item) const;
    void SetRowColour(const wxTreeItemId& item, wxColour* col, wxColour* SelCol, wxColour* txtColour, wxColour* txtSelCol, bool bRapaint = TRUE);
    void SetItemFont(const wxTreeItemId& item, const wxFont& font);
    void SetItemBold(const wxTreeItemId& item, bool bold = TRUE);
    void SetItemBackgroundColour(const wxTreeItemId& item, const wxColour& col);
    void SortChildren(const wxTreeItemId& item);

    void SetDefaultColumnsOrder(const wxArrayString& sarrColNames, int nVisibles = -1);

    // Set/Get one cell, column, all cells text colour. Valid for listctrl part
    // iColumn >= 0

    void SetCellColour(const wxTreeItemId& item, int iColumn, const wxColour& colour, const wxColour& frgcolour);  
    wxColour GetCellDefaultColour(const wxTreeItemId& item, int iColumn);
    wxColour GetCellDefaultForegroundColour(const wxTreeItemId& item, int iColumn);

    void SetColumnBkgColour(int iColumn, const wxColour& colour);  
    wxColour GetColumnBkgColour(int iColumn);

    void SetColumnFrgColour(int iColumn, const wxColour& colour);  
    wxColour GetColumnFrgColour(int iColumn);

    void SetTLCBkgColour(const wxColour& colour);  
    wxColour GetTLCBkgColour();

    void SetTLCTextColour(const wxColour& colour);  
    wxColour GetTLCTextColour();
    

    void SetItemImage(const wxTreeItemId& item, int image, wxTreeItemIcon which = wxTreeItemIcon_Normal);
//    void SetItemSelectedImage(const wxTreeItemId& item, int selImage);

// Selection management
    void SelectItem(const wxTreeItemId& item);
    void SelectItemWithChildren(const wxTreeItemId& item);
    wxTreeItemId GetSelection() const;
    size_t GetSelections(wxArrayTreeItemIds& selection) const;
    void Unselect();
    void UnselectAll();

// Expand/Collapse
    void Expand(const wxTreeItemId& item);
    void Collapse(const wxTreeItemId& item);
    void Toggle(const wxTreeItemId& item);

    bool IsExpanded(const wxTreeItemId& item) const;
    bool IsSelected(const wxTreeItemId& item) const;

// Iterations
    wxTreeItemId GetRootItem() const;
    wxTreeItemId GetFirstChild(const wxTreeItemId& item, wxTreeItemIdValue& cookie) const;
    wxTreeItemId GetNextChild(const wxTreeItemId& item, wxTreeItemIdValue& cookie) const;
    wxTreeItemId GetNextSibling(const wxTreeItemId& item) const;
    wxTreeItemId GetPrevSibling(const wxTreeItemId& item) const;

    wxTreeItemId GetFirstVisibleItem() const;
    wxTreeItemId GetNextVisible(const wxTreeItemId& item) const;
    wxTreeItemId GetPrevVisible(const wxTreeItemId& item) const;
    wxTreeItemId GetItemParent(const wxTreeItemId& item) const;

    wxCTLCRow* GetFirstRow(wxTreeItemId& cookie) const;
    wxCTLCRow* GetNextRow(wxTreeItemId& cookie) const;

    void EnsureVisible(const wxTreeItemId& item);

    // Set/Get the column width
    void SetColumnWidth(int ndxColumn, int iWidth);
    int GetColumnWidth(int ndxColumn);
    int GetColumnIndex(const char* szColName);  // If not found it returns (-5)

    // if bAbsolute = FALSE, then ndxRow is the index of visible rows
    wxTreeItemId GetRowItem(int ndxRow, bool bAbsolute = FALSE);

// Hide/Show columns. If bShow is FALSE, then column is to be hidden
    // Implementation of this function may wait till second version
    void ShowColumn(int ndxColumn, bool bShow = TRUE);
    int ShowColumnsChoiceDialog();

    bool IsColumnVisible(const char* szColumnName);
    bool IsColumnVisible(int iColumnNdx);

    // if ndxColumn = -1, then tree item's text has to be edited
    void EditLabel(const wxTreeItemId& item, int ndxColumn);

    wxTreeCtrl* GetTreeCtrl(){return m_pTreeCtrl;}
    // If ndxColumn = -1 then tree item was clicked
//  virtual void OnRButtonClick(const wxTreeItemId& item, int ndxColumn);
    // Instead - generate wxcEVT_COMMAND_TLC_ITEM_RIGHT_CLICK event

    void SetNewSizes(wxSize new_size);
    void ResizeHeaderButtons(wxTLCHeaderButton* pTLCHeaderButton, /*wxPoint ptMousePos*/int iXIndent);
    void ResizeColumns();
    void SetCellText(int iRow, int iCol, char* szText);

    void InitTLCEvent(wxCTreeLstCtrlEvent& event);
    bool IsValidCell(int iRow, int iCol);
    void GenerateEventFromCell(int iRow, int iCol, wxEventType eventType);
    int GetColumnsSummaryWidth(int iExcludeColumn = -1);
    int GetColumnsCount(){return (int)m_arrpColumns.GetCount();}
    int GetColumnLeftPos(int iColumnNumber);
    wxCTLCColumn* GetColumn(int iColumn);
    int GetItemHeight(){return m_iItemHeight;}
    void SetColumnsNewOrder(ArrayOfColumns& m_arrColumns);
    int GetButtonNdx(wxTLCHeaderButton* pTreeCtrlHeader);
    void GenerateEventFromButton(int iCol, wxEventType eventType);
    void ScrollPanelToPosition(int iScrollPosition);
    void RecalcColumnsLayout();
    wxTLCHeaderButton* GetTreeCtrlHeaderBtn(){return m_pTreeCtrlHeader;}

    wxListWindow* GetListWnd(){ return m_pListWindow; }
    wxCellsWindow* GetCellsWnd(){ return m_pCellsWindow; }
    wxPanel* GetUnderCellsPanel(){ return m_pUnderCellsPanel; }

    int GetTLCFirstVisibleItem(){return m_iTreeCtrlVertScrollPos;}
    wxColour GetAllCellsBkgColour(){return m_AllCellsBkgColour;}
    wxColour GetAllCellsFrgColour(){return m_AllCellsFrgColour;}
    int GetTotalVisibleLines(){return m_iTotalVisibleLines;}
    wxTreeItemId GetSelectedItemId(){return m_SelectedTreeItemId;}

    wxTreeItemId GetTreeItemIdFromRowNdx(int iRequestedNdx);
    int GetRowNdxFromTreeItemId(wxTreeItemId Id);
    void SetFreeze(bool bFrozen){m_bFrozen = bFrozen;}
    int GetScrollStep(){return m_iScrollStep;}
    void SetScrollStep(int iStep){m_iScrollStep = iStep;}
protected:
    bool                m_bFrozen;
    wxTLCTree*          m_pTreeCtrl;
    wxListWindow*       m_pListWindow;
    wxCellsWindow*      m_pCellsWindow;
    wxPanel*            m_pUnderCellsPanel;
    wxImageList*        m_ImageList;
    wxTreeItemId        m_SelectedTreeItemId;
    wxColour            m_AllCellsBkgColour;
    wxColour            m_AllCellsFrgColour;
    int                 m_iTotalVisibleLines;
    int                 m_iItemHeight;
    int                 m_iScrollStep;

    long                m_lUserProvidedTreeStyle;

    wxTLCHeaderButton* m_pTreeCtrlHeader;
    ArrayOfColumns m_arrpColumns;
    int m_iTreeCtrlWidth;

    int m_iCurrentItemNdx;
    int m_iNextItemNdx;
    wxTreeItemId m_NextItemId;

    int m_iTreeCtrlVertScrollPos;
    int m_iUpdateTreeScrollPos;

    void CalcItemHeight();
    void AdjustVertScroll(){m_iUpdateTreeScrollPos = 2;}
    void SetNewPositions(int iDelta);
    void AddStrCellInRow(wxTreeItemId Id, int iPosition = -1);
    void DeleteColumnFromRow(wxTreeItemId Id, int ndxColumn);
    int GetLastVisibleColumn();
    void ToggleColumnText(wxTreeItemId Id, int iFrom, int iTo);
    bool IsItemInExpandedBranch(wxTreeItemId Id);
    bool GetRowNdxFromTreeItemIdRecursive(wxTreeItemId Id, wxTreeItemId Id_child, int& iNdx);
    wxTreeItemId GetTreeItemIdFromRowNdxRecursive(int iRequestedNdx, wxTreeItemId Id_child, int& iNdx);
    void DeleteTlcCellRec(wxTreeItemId Id, int iColumn);

    // Events handler's declarations
    void OnTreeBeginDrag(wxTreeEvent& event);
    void OnTreeBeginRDrag(wxTreeEvent& event);
    void OnTreeBeginLabelEdit(wxTreeEvent& event);
    void OnTreeEndDrag(wxTreeEvent& event);
    void OnTreeEndLabelEdit(wxTreeEvent& event);
    void OnTreeDeleteItem(wxTreeEvent& event);
    void OnItemExpanded(wxTreeEvent& event);
    void OnItemExpanding(wxTreeEvent& event);
    void OnItemCollapsed(wxTreeEvent& event);
    void OnItemCollapsing(wxTreeEvent& event);
    void OnTreeSelChanged(wxTreeEvent& event);
    void OnTreeSelChanging(wxTreeEvent& event);
    void OnItemRightClick(wxTreeEvent& event);
    void OnItemActivated(wxTreeEvent& event);

    void OnSize(wxSizeEvent& event);
    void OnKeyDown(wxTreeEvent& event);

    void OnAllMouseEvents(wxMouseEvent& event);

    void OnSPEIdle(wxIdleEvent& event);
    // End of events handler's declarations

    DECLARE_CLASS(wxCTreeListCtrl)
    DECLARE_EVENT_TABLE()
};


class wxTLCColumnsOrderDlg : public wxDialog
{
public:
    wxTLCColumnsOrderDlg(wxWindow* parent, wxCTreeListCtrl* pCTreeListCtrl, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize);
    virtual ~wxTLCColumnsOrderDlg();
protected:
    wxCTreeListCtrl* m_pCTreeListCtrl;
    wxCheckListBox* m_TLCcolumns;
    wxButton*       m_TLCBtnMoveUp;
    wxButton*       m_TLCBtnMoveDown;
    wxButton*       m_TLCBtnReset;
    wxButton*       m_TLCBtnOk;
    wxButton*       m_TLCBtnCancel;
    ArrayOfColumns  m_arColumns;
    wxArrayInt      m_arColumnOrder;
    int             m_iSelected;
    void InitDlg();
    void EnableButtons();
    wxSizer* Columns( wxWindow *parent, bool call_fit = TRUE, bool set_sizer = TRUE );
    void OnCloseDlg(wxCloseEvent& event);

    void OnSelection(wxCommandEvent& event);
    void OnBtnMoveUp(wxCommandEvent& event);
    void OnBtnMoveDown(wxCommandEvent& event);
    void OnBtnReset(wxCommandEvent& event);
    void OnBtnOk(wxCommandEvent& event);
    void OnBtnCancel(wxCommandEvent& event);

    DECLARE_CLASS(wxTLCColumnsOrderDlg)
    DECLARE_EVENT_TABLE()
};

// The following events should be generated by wxCTreeListCtrl

// All wxCTreeListCtrl events are firing wxCTreeLstCtrlEvent
// Make sure to initialize proper wxTreeEvent data (wxTreeItemId, etc.) if 
// the event is not originated from wxTeeCtrl events.
class wxCTreeLstCtrlEvent   :   public wxTreeEvent
{
public:
    wxCTLCRow*          m_pRow;
    int                 m_ndxColumn;    // -1 or column index for those events, where it is required

    wxCTreeLstCtrlEvent(wxTreeItemId Id, int ndxColumn, wxCTLCRow* pRow, int ctrlID, wxEventType eventType = wxEVT_NULL);
    wxCTreeLstCtrlEvent(const wxTreeEvent& Event, wxEventType eventType = wxEVT_NULL);
    wxCTreeLstCtrlEvent(const wxCTreeLstCtrlEvent& event);

    ~wxCTreeLstCtrlEvent();

    wxEvent* Clone() const;// { return new wxCTreeLstCtrlEvent(*this); }
};


BEGIN_DECLARE_EVENT_TYPES()
    DECLARE_LOCAL_EVENT_TYPE(wxcEVT_COMMAND_TLC_BEGIN_DRAG,     wxEVT_USER_FIRST + 600)
    DECLARE_LOCAL_EVENT_TYPE(wxcEVT_COMMAND_TLC_BEGIN_RDRAG,        wxEVT_USER_FIRST + 601)
    DECLARE_LOCAL_EVENT_TYPE(wxcEVT_COMMAND_TLC_END_DRAG,           wxEVT_USER_FIRST + 617)
    DECLARE_LOCAL_EVENT_TYPE(wxcEVT_COMMAND_TLC_BEGIN_LABEL_EDIT,   wxEVT_USER_FIRST + 602)
    DECLARE_LOCAL_EVENT_TYPE(wxcEVT_COMMAND_TLC_END_LABEL_EDIT, wxEVT_USER_FIRST + 603)
    DECLARE_LOCAL_EVENT_TYPE(wxcEVT_COMMAND_TLC_DELETE_ITEM,        wxEVT_USER_FIRST + 604)
//    DECLARE_LOCAL_EVENT_TYPE(wxcEVT_COMMAND_TLC_GET_INFO,     wxEVT_USER_FIRST + 605)
//    DECLARE_LOCAL_EVENT_TYPE(wxcEVT_COMMAND_TLC_SET_INFO,     wxEVT_USER_FIRST + 606)
    DECLARE_LOCAL_EVENT_TYPE(wxcEVT_COMMAND_TLC_ITEM_EXPANDED,  wxEVT_USER_FIRST + 607)
    DECLARE_LOCAL_EVENT_TYPE(wxcEVT_COMMAND_TLC_ITEM_EXPANDING, wxEVT_USER_FIRST + 608)
    DECLARE_LOCAL_EVENT_TYPE(wxcEVT_COMMAND_TLC_ITEM_COLLAPSED, wxEVT_USER_FIRST + 609)
    DECLARE_LOCAL_EVENT_TYPE(wxcEVT_COMMAND_TLC_ITEM_COLLAPSING,    wxEVT_USER_FIRST + 610)
    DECLARE_LOCAL_EVENT_TYPE(wxcEVT_COMMAND_TLC_SEL_CHANGED,        wxEVT_USER_FIRST + 611)
    DECLARE_LOCAL_EVENT_TYPE(wxcEVT_COMMAND_TLC_SEL_CHANGING,       wxEVT_USER_FIRST + 612)
//    DECLARE_LOCAL_EVENT_TYPE(wxcEVT_COMMAND_TLC_KEY_DOWN,     wxEVT_USER_FIRST + 613)
    DECLARE_LOCAL_EVENT_TYPE(wxcEVT_COMMAND_TLC_ITEM_ACTIVATED, wxEVT_USER_FIRST + 614)
    DECLARE_LOCAL_EVENT_TYPE(wxcEVT_COMMAND_TLC_ITEM_RIGHT_CLICK, wxEVT_USER_FIRST + 615)
    DECLARE_LOCAL_EVENT_TYPE(wxcEVT_COMMAND_TLC_ITEM_CLICK,     wxEVT_USER_FIRST + 618)
//    DECLARE_LOCAL_EVENT_TYPE(wxcEVT_COMMAND_TLC_ITEM_MIDDLE_CLICK, wxEVT_USER_FIRST + 616)

// wxListCtrl originated events
    DECLARE_LOCAL_EVENT_TYPE(wxcEVT_COMMAND_TLC_COLUMN_CLICK,       wxEVT_USER_FIRST + 712)
    DECLARE_LOCAL_EVENT_TYPE(wxcEVT_COMMAND_TLC_COLUMN_RCLICK,      wxEVT_USER_FIRST + 715)
    DECLARE_LOCAL_EVENT_TYPE(wxcEVT_COMMAND_TLC_ITEM_FOCUSED,       wxEVT_USER_FIRST + 721)
    DECLARE_LOCAL_EVENT_TYPE(wxcEVT_COMMAND_TLC_ITEM_ICONPRESSED,   wxEVT_USER_FIRST + 730)
    DECLARE_LOCAL_EVENT_TYPE(wxcEVT_COMMAND_TLC_NO_ITEM_RCLICK,     wxEVT_USER_FIRST + 731)

    DECLARE_LOCAL_EVENT_TYPE(wxcEVT_COMMAND_TLCTREE_AFTERSCROLL,    wxEVT_USER_FIRST + 740)
END_DECLARE_EVENT_TYPES()


#define EVT_TLC_BEGIN_DRAG(id, fn) DECLARE_EVENT_TABLE_ENTRY( wxcEVT_COMMAND_TLC_BEGIN_DRAG, id, -1, (wxObjectEventFunction) (wxEventFunction) (wxTreeEventFunction) & fn, (wxObject *) NULL ),
#define EVT_TLC_BEGIN_RDRAG(id, fn) DECLARE_EVENT_TABLE_ENTRY( wxcEVT_COMMAND_TLC_BEGIN_RDRAG, id, -1, (wxObjectEventFunction) (wxEventFunction) (wxTreeEventFunction) & fn, (wxObject *) NULL ),
#define EVT_TLC_END_DRAG(id, fn) DECLARE_EVENT_TABLE_ENTRY( wxcEVT_COMMAND_TLC_END_DRAG, id, -1, (wxObjectEventFunction) (wxEventFunction) (wxTreeEventFunction) & fn, (wxObject *) NULL ),
#define EVT_TLC_BEGIN_LABEL_EDIT(id, fn) DECLARE_EVENT_TABLE_ENTRY( wxcEVT_COMMAND_TLC_BEGIN_LABEL_EDIT, id, -1, (wxObjectEventFunction) (wxEventFunction) (wxTreeEventFunction) & fn, (wxObject *) NULL ),
#define EVT_TLC_END_LABEL_EDIT(id, fn) DECLARE_EVENT_TABLE_ENTRY( wxcEVT_COMMAND_TLC_END_LABEL_EDIT, id, -1, (wxObjectEventFunction) (wxEventFunction) (wxTreeEventFunction) & fn, (wxObject *) NULL ),
#define EVT_TLC_ITEM_EXPANDED(id, fn) DECLARE_EVENT_TABLE_ENTRY( wxcEVT_COMMAND_TLC_ITEM_EXPANDED, id, -1, (wxObjectEventFunction) (wxEventFunction) (wxTreeEventFunction) & fn, (wxObject *) NULL ),
#define EVT_TLC_ITEM_EXPANDING(id, fn) DECLARE_EVENT_TABLE_ENTRY( wxcEVT_COMMAND_TLC_ITEM_EXPANDING, id, -1, (wxObjectEventFunction) (wxEventFunction) (wxTreeEventFunction) & fn, (wxObject *) NULL ),
#define EVT_TLC_ITEM_COLLAPSED(id, fn) DECLARE_EVENT_TABLE_ENTRY( wxcEVT_COMMAND_TLC_ITEM_COLLAPSED, id, -1, (wxObjectEventFunction) (wxEventFunction) (wxTreeEventFunction) & fn, (wxObject *) NULL ),
#define EVT_TLC_ITEM_COLLAPSING(id, fn) DECLARE_EVENT_TABLE_ENTRY( wxcEVT_COMMAND_TLC_ITEM_COLLAPSING, id, -1, (wxObjectEventFunction) (wxEventFunction) (wxTreeEventFunction) & fn, (wxObject *)NULL ),
#define EVT_TLC_SEL_CHANGED(id, fn) DECLARE_EVENT_TABLE_ENTRY( wxcEVT_COMMAND_TLC_SEL_CHANGED, id, -1, (wxObjectEventFunction) (wxEventFunction) (wxTreeEventFunction) & fn, (wxObject *)NULL ),
#define EVT_TLC_SEL_CHANGING(id, fn) DECLARE_EVENT_TABLE_ENTRY( wxcEVT_COMMAND_TLC_SEL_CHANGING, id, -1, (wxObjectEventFunction) (wxEventFunction) (wxTreeEventFunction) & fn, (wxObject *)NULL ),
//#define EVT_TLC_KEY_DOWN(id, fn) DECLARE_EVENT_TABLE_ENTRY( wxcEVT_COMMAND_TLC_KEY_DOWN, id, -1, (wxObjectEventFunction) (wxEventFunction) (wxTreeEventFunction) & fn, NULL ),
#define EVT_TLC_DELETE_ITEM(id, fn) DECLARE_EVENT_TABLE_ENTRY( wxcEVT_COMMAND_TLC_DELETE_ITEM, id, -1, (wxObjectEventFunction) (wxEventFunction) (wxTreeEventFunction) & fn, (wxObject *) NULL ),
#define EVT_TLC_ITEM_ACTIVATED(id, fn) DECLARE_EVENT_TABLE_ENTRY( wxcEVT_COMMAND_TLC_ITEM_ACTIVATED, id, -1, (wxObjectEventFunction) (wxEventFunction) (wxTreeEventFunction) & fn, NULL ),

#define EVT_TLC_ITEM_RIGHT_CLICK(id, fn) DECLARE_EVENT_TABLE_ENTRY( wxcEVT_COMMAND_TLC_ITEM_RIGHT_CLICK, id, -1, (wxObjectEventFunction) (wxEventFunction) (wxTreeEventFunction) & fn, NULL ),
#define EVT_TLC_ITEM_CLICK(id, fn) DECLARE_EVENT_TABLE_ENTRY( wxcEVT_COMMAND_TLC_ITEM_CLICK, id, -1, (wxObjectEventFunction) (wxEventFunction) (wxTreeEventFunction) & fn, NULL ),
//#define EVT_TLC_ITEM_MIDDLE_CLICK(id, fn) DECLARE_EVENT_TABLE_ENTRY( wxcEVT_COMMAND_TLC_ITEM_MIDDLE_CLICK, id, -1, (wxObjectEventFunction) (wxEventFunction) (wxTreeEventFunction) & fn, NULL ),

#define EVT_TLC_COL_CLICK(id, fn) DECLARE_EVENT_TABLE_ENTRY( wxcEVT_COMMAND_TLC_COLUMN_CLICK, id, -1, (wxObjectEventFunction) (wxEventFunction) (wxTreeEventFunction) & fn, NULL ),
#define EVT_TLC_COL_RCLICK(id, fn) DECLARE_EVENT_TABLE_ENTRY( wxcEVT_COMMAND_TLC_COLUMN_RCLICK, id, -1, (wxObjectEventFunction) (wxEventFunction) (wxTreeEventFunction) & fn, NULL ),
#define EVT_TLC_ITEM_FOCUSED(id, fn) DECLARE_EVENT_TABLE_ENTRY( wxcEVT_COMMAND_TLC_ITEM_FOCUSED, id, -1, (wxObjectEventFunction) (wxEventFunction) (wxTreeEventFunction) & fn, (wxObject *) NULL ),

#define EVT_TLC_ITEM_ICONPRESSED(id, fn) DECLARE_EVENT_TABLE_ENTRY( wxcEVT_COMMAND_TLC_ITEM_ICONPRESSED, id, -1, (wxObjectEventFunction) (wxEventFunction) (wxTreeEventFunction) & fn, (wxObject *) NULL ),
#define EVT_TLC_NO_ITEM_RCLICK(id, fn) DECLARE_EVENT_TABLE_ENTRY( wxcEVT_COMMAND_TLC_NO_ITEM_RCLICK, id, -1, (wxObjectEventFunction) (wxEventFunction) (wxTreeEventFunction) & fn, (wxObject *) NULL ),

#endif
