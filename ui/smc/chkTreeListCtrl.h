#pragma once

#include <wx/checkbox.h>
#include <wx/image.h>
#include <wx/imaglist.h>
#include <wx/config.h>
#include "treelistctrl.h"
#include <wx/pen.h>
#include <wx/listctrl.h> // for wxListEvent
#include <wx/control.h>


#ifdef ENABLE_ASSERT
#ifndef smcASSERT
    #ifdef __WXDEBUG
        #define smcASSERT(expr)   wxASSERT(expr)
    #else
        #define smcASSERT(expr)   assert(expr)
    #endif
#endif
#else
    #define smcASSERT(expr)
#endif

class SmcEtlcSavedStateNode;
WX_DEFINE_ARRAY_PTR(SmcEtlcSavedStateNode*, wxArrayOfEtlcSavedNodes);


class SmcEtlcSavedStateNode
{
public:
    SmcEtlcSavedStateNode(const wxString& strName, SmcEtlcSavedStateNode* pParent)
                   : m_strName(strName), m_pParent(pParent), m_bSelected(false) {}

    virtual ~SmcEtlcSavedStateNode();

    const char* GetName() const  {  return m_strName.c_str(); } 
    void SetName(const wxString& strName) {  m_strName = strName; }

    SmcEtlcSavedStateNode* GetParent() const {  return m_pParent; }

    void Select()  {  m_bSelected = true; }
    bool IsSelected() const {   return m_bSelected;  }

    SmcEtlcSavedStateNode*  GetSubNode(const wxString& strPath);
    virtual SmcEtlcSavedStateNode* AddSubNode(const wxString& strName);

    virtual void GetState(SMC::wxTreeListCtrl* pTreeCtrl, const wxTreeItemId& item);
    virtual void SetState(SMC::wxTreeListCtrl* pTreeCtrl, const wxTreeItemId& item) const;

protected:  
    SmcEtlcSavedStateNode*      m_pParent;
    wxString                    m_strName;
    bool                        m_bSelected;
    wxArrayOfEtlcSavedNodes     m_arrpSubNodes;
};


class SmcEtlcSavedState
{
public:
    SmcEtlcSavedState() : m_pRootNode(NULL) {}
    virtual ~SmcEtlcSavedState();

    SmcEtlcSavedStateNode* GetRootNode()  {  return m_pRootNode;  }

    virtual void SetRootNode(SmcEtlcSavedStateNode* pRootNode); // Deletes old root. pRootNode can be NULL
    virtual void AddRootNode(const wxString& strName);
    void SetLastVisibleItem(const wxString& strLastVisibleItem) {  m_strLastVisibleItem = strLastVisibleItem; }
    wxString GetLastVisibleItem() const { return m_strLastVisibleItem; }
#ifdef UNUSED_WX_CODE
    wxTreeItemId GetLastVisibleItem(SMC::wxTreeListCtrl* pTreeCtrl) const;
#endif // UNUSED_WX_CODE

    virtual void GetState(SMC::wxTreeListCtrl* pTreeCtrl);
    virtual void SetState(SMC::wxTreeListCtrl* pTreeCtrl) const;

    virtual bool IsOk() const {  return m_pRootNode != NULL; }

protected:
    SmcEtlcSavedStateNode*      m_pRootNode; // Nodes included here are to be expanded
    wxString                    m_strLastVisibleItem;
};


class wxExtTreeListCtrl;

class wxEtlcColumn  :  public SMC::wxTreeListColumnInfo
{
    wxEtlcColumn();

public:
    wxEtlcColumn(wxExtTreeListCtrl* pCtrl, const char* szTitle, unsigned int id, 
                 int ndxPos, int width = -1, int image = -1, int flag = wxALIGN_LEFT);

#ifdef UNUSED_WX_CODE
    wxEtlcColumn(const SMC::wxTreeListColumnInfo& colInfo);
#endif // UNUSED_WX_CODE

    virtual ~wxEtlcColumn() {}

    int GetID() const { return m_id; }
    int GetPosition() const { return m_ndxPosition; }
    wxExtTreeListCtrl* GetParenControl() const {  return m_pTreeListCtrl; }

    void SetID(int id) { m_id = id; }
    void SetPosition(int pos) { m_ndxPosition = pos; }
    void SetParenControl(wxExtTreeListCtrl* pCtrl) {  m_pTreeListCtrl = pCtrl; }

#ifdef UNUSED_WX_CODE
    void SetTitle(const char szTitle, bool bUpdate = true);
#endif // UNUSED_WX_CODE
    void Show(bool bShow);
#ifdef UNUSED_WX_CODE
    void SetColWidth(int width);
#endif // UNUSED_WX_CODE

    void SaveLayout(wxConfigBase* pCfg) const;

    SMC::wxTreeListColumnInfo& operator=(const SMC::wxTreeListColumnInfo& colInfo);

protected:
    wxExtTreeListCtrl*  m_pTreeListCtrl;
    int                 m_id;
    int                 m_ndxPosition;
};


WX_DEFINE_ARRAY_PTR(wxEtlcColumn*, wxArrayOfEtlcColumns);


class wxExtTreeListCtrl   :  public SMC::wxTreeListCtrl
{
public:
    wxExtTreeListCtrl() : SMC::wxTreeListCtrl() {}
    wxExtTreeListCtrl(wxWindow* pParent, wxWindowID id = -1, 
                       const wxPoint& pos = wxDefaultPosition,
                       const wxSize& size = wxDefaultSize,
                       signed int style = wxTR_DEFAULT_STYLE,
                       const wxValidator& validator = wxDefaultValidator,
                       const wxString& name = "smcTreeListCtrl");

    virtual ~wxExtTreeListCtrl();

    void ClearColumns();

    virtual void InitFonts();
    void MakeItalic(const wxTreeItemId& id);

    int AddEtlcColumn(const char* szTitle, wxConfigBase* pCfg = NULL, int initialWidth = -1, int image = -1, int flag = wxALIGN_LEFT);
    int RealizeColumns();
    wxEtlcColumn* GetEtlcColumn(unsigned int colType) const; // Just returns m_arrpColumns item without updating from SMC::wxTreeListCtrl
//    wxEtlcColumn& GetEtlcColumn(unsigned int colType) const;
    int GetColumnNdx(unsigned int colType) const;
    int GetColumnType(const int columnPosition) const;

    bool IsTypeColumnShown(int columnType) const;

    void SetTypeItemText(const wxTreeItemId& item, int columnType, const wxString& text);

    bool HasSubNodes(const wxTreeItemId& item) const;
#ifdef UNUSED_WX_CODE
    void ExpandToAllNodes();
#endif // UNUSED_WX_CODE
//    void ExpandToLevel(unsigned int level);
//    void ExpandBranchToLevel(const wxTreeItemId& item, unsigned int level, bool bForseCollapseAfterLevel = false);
    void ExpandToAllNodes(const wxTreeItemId& item);
    void ExpandAllUpByTree(const wxTreeItemId& item);
    void ExpandTillSpecifiedDepth(const wxTreeItemId& item, unsigned int depth);
    bool IsExpandedToAll(const wxTreeItemId& item) const;
    bool IsExpandedToNodes(const wxTreeItemId& item) const;
    bool IsExpandedTillSpecifiedDepth(const wxTreeItemId& item, unsigned int depth) const;

    virtual void SaveLayout(const char* szName, wxConfigBase* pCfg) const;

protected:
//    void ExpandToLevel(const wxTreeItemId& item, unsigned int level);

protected:
    wxFont                  m_fontItalic;
    wxArrayOfEtlcColumns    m_arrpColumns;

    DECLARE_EVENT_TABLE()
    DECLARE_DYNAMIC_CLASS(wxExtTreeListCtrl)
};


/////////////////////////////////////////////////////////////////////////////////////
//  Define custom events for Check Tree List Control
BEGIN_DECLARE_EVENT_TYPES()
    DECLARE_EVENT_TYPE(wxSmcEVT_TLC_ITEM_ICONPRESSED,   wxEVT_USER_FIRST + 500)
    DECLARE_EVENT_TYPE(wxSmcEVT_TLC_ITEM_CHK_CHANGING,  wxEVT_USER_FIRST + 501)
    DECLARE_EVENT_TYPE(wxSmcEVT_TLC_ITEM_CHK_CHANGED,   wxEVT_USER_FIRST + 502)
    DECLARE_EVENT_TYPE(wxSmcEVT_TLC_CHANGE_MULTI_CHK,   wxEVT_USER_FIRST + 503)
END_DECLARE_EVENT_TYPES()


#define EVT_SMCTLC_ICONPRESSED(id, fn)         DECLARE_EVENT_TABLE_ENTRY(wxSmcEVT_TLC_ITEM_ICONPRESSED,  id, -1, (wxObjectEventFunction) (wxEventFunction) & fn, NULL),
#define EVT_SMCTLC_ITEM_CHECK_CHANGING(id, fn) DECLARE_EVENT_TABLE_ENTRY(wxSmcEVT_TLC_ITEM_CHK_CHANGING, id, -1, (wxObjectEventFunction) (wxEventFunction) & fn, NULL),
#define EVT_SMCTLC_ITEM_CHECK_CHANGED(id, fn)  DECLARE_EVENT_TABLE_ENTRY(wxSmcEVT_TLC_ITEM_CHK_CHANGED,  id, -1, (wxObjectEventFunction) (wxEventFunction) & fn, NULL),
#define EVT_SMCTLC_CHANGE_MULTI_CHECK(id, fn)  DECLARE_EVENT_TABLE_ENTRY(wxSmcEVT_TLC_CHANGE_MULTI_CHK,  id, -1, (wxObjectEventFunction) (wxEventFunction) & fn, NULL),


//////////////////////////////////////////////////////////////////////////////////////
// Define custom event type
// 
// Derived from wxTreeEvent it supports CanVeto() and 3-state Check State
// Also informs about an item caused check state change indirectly
// 
class wxChkTreeListCtrlEvent  :  public wxTreeEvent
{
public:
    wxChkTreeListCtrlEvent(const wxTreeItemId& id, const int ctrlID, wxEventType eventType, 
                           const int state = wxCHK_UNCHECKED, const wxTreeItemId* pIdItemCausedChk = NULL);
    wxChkTreeListCtrlEvent(const wxChkTreeListCtrlEvent& event);

    virtual ~wxChkTreeListCtrlEvent();

    wxEvent* Clone() const;

    void SetCanVeto(bool bCanVeto) {   m_bCanVeto = bCanVeto;  }
    bool CanVeto() const {  return true; }
    void Veto()  {  if(m_bCanVeto) wxNotifyEvent::Veto();  }
    void Allow() {  if(m_bCanVeto) wxNotifyEvent::Allow(); }
    wxTreeItemId GetItemCausedCheckChange() const {  return m_itemCausedChk; }
    void SetItemCausedCheckChange(const wxTreeItemId& id)  {   m_itemCausedChk = id;   }

    // Supports wxCHK_UNCHECKED, wxCHK_CHECKED and wxCHK_UNDETERMINED check states
    int  GetChkState() const    {  return m_bState;   }
    void SetChkState(int state) {  m_bState = state;  }

protected:
    bool                m_bCanVeto;
    int                 m_bState;         // one of wxCHK_UNCHECKED, wxCHK_CHECKED or wxCHK_UNDETERMINED
    wxTreeItemId        m_itemCausedChk;  // an item caused check state change (can be a node item )
};


//////////////////////////////////////////////////////////////////////////////////
// wxChkTreeItemData - client item data just to keep client object pointer

// Class to get simple pointer from wxTreeCtrl and SMC::wxTreeListCtrl items
class wxChkTreeItemData : public wxTreeItemData
{
public:
    wxChkTreeItemData(void* ptr) : wxTreeItemData(), m_ptr(ptr) {}
    wxChkTreeItemData() : wxTreeItemData(), m_ptr(NULL) {}
    virtual ~wxChkTreeItemData() {}

    void SetPtr(void* ptr) {  m_ptr = ptr; }
    void* GetPtr() const {  return m_ptr; }

protected:
    void* m_ptr;  // a pointer to a Client Data
};


//////////////////////////////////////////////////////////////////////////////////
// wxChkTreeListCtrl class iteself
// 
// TODO: When have time make generate new image list by adding check marks to the
//       images supplied by caller.

class wxChkTreeListCtrl   :  public wxExtTreeListCtrl
{
public:
    wxChkTreeListCtrl() : wxExtTreeListCtrl() {}
    wxChkTreeListCtrl(wxWindow* pParent, wxWindowID id = -1, 
                       const wxPoint& pos = wxDefaultPosition,
                       const wxSize& size = wxDefaultSize,
                       signed int style = wxTR_DEFAULT_STYLE,
                       const wxValidator& validator = wxDefaultValidator,
                       const wxString& name = "smcTreeListCtrl");

    virtual ~wxChkTreeListCtrl();

    void SetImageList(wxImageList* pImageList, unsigned int nmbPureImages);
#ifdef UNUSED_WX_CODE
    void AssignImageList(wxImageList* pImageList, unsigned int nmbPureImages);
#endif // UNUSED_WX_CODE

    // Set/Get pure image withoug check state (i.e. in range of 0..m_imgChkOffset
    virtual void SetItemPureImage(const wxTreeItemId& id, int image);
    int  GetItemPureImage(const wxTreeItemId& id);
#ifdef UNUSED_WX_CODE
    int  GetItemCheckImage(const wxTreeItemId& id, const int checkState);
#endif // UNUSED_WX_CODE
    int  GetCheckImage(const int image, const int checkState);

    // Check state can be wxCHK_UNCHECKED, wxCHK_CHECKED or wxCHK_UNDETERMINED
    virtual int  GetCheckState(const wxTreeItemId& id) const;
    void SetCheckState(const wxTreeItemId& id, int checkState);

    // Returns true if changed. If item 'id' already had requested state returns false.
    virtual bool AdjustChkedImageId(const wxTreeItemId& id, int checkState);

#ifdef UNUSED_WX_CODE
    void  SetItemClientPtr(const wxTreeItemId& id, void* ptr);
#endif // UNUSED_WX_CODE
    void* GetItemClientPtr(const wxTreeItemId& id) const;

    virtual wxTreeItemId AddRoot(const wxString& text, int pureImage, int pureSelImage, 
                         const int initialCheckState, void* pClientData);
    virtual wxTreeItemId AppendItem(const wxTreeItemId& parent, const wxString& text, 
                            int pureImage, int pureSelImage, 
                            const int initialCheckState, void* pClientData);
    virtual wxTreeItemId InsertItem(const wxTreeItemId& parent, const wxTreeItemId& previous, const wxString& text, 
                            int pureImage, int pureSelImage, 
                            const int initialCheckState, void* pClientData);
    virtual wxTreeItemId InsertItem(const wxTreeItemId& parent, size_t indexBefore, const wxString& text, 
                            int pureImage, int pureSelImage, 
                            const int initialCheckState, void* pClientData);

protected:
//    int  AdjustImageCheck(const int idImage, const int chkState) const;

    void OnMouseEvent(wxMouseEvent& event);
    void OnItemIconPressed(wxChkTreeListCtrlEvent& event);
//    void OnItemCheckChanging(wxChkTreeListCtrlEvent& event);
//    void OnItemCheckChanged(wxChkTreeListCtrlEvent& event);
    void OnUserImplExpectedEvent(wxChkTreeListCtrlEvent& event); // <-- an event handler which does nothing

    void OnTreeKeyDown(wxTreeEvent& event);

    void UpdateChkStateUpByTree(const wxTreeItemId& id);
    virtual void UpdateChkState(const wxTreeItemId& id);
    void ToggleCheckState(const wxTreeItemId& id); // Toggles check state of single or multiple selection

private:
    void SetCheckState(const wxTreeItemId& id, int checkState, 
                       const wxTreeItemId& idItemCauseChange,
                       bool  bUpdateChkStateUpByTree);


    void CreateInternalImageList();

protected:
    // Minimal image list will be created if none provided by caller
    wxImageList*        m_pInteralImagList;

    // Images from  0..(m_imgChkOffset-1)  have wxCHK_UNCHECKED state,
    // from m_imgChkOffset .. (2 * m_imgChkOffset - 1) - have wxCHK_UNSETERMINED state
    // above (2 * m_imgChkOffset) have wxCHK_CHECKED state
    unsigned int        m_imgChkOffset;

    // Enable/disable whole node content check/uncheck by clicking on the node item
    bool                m_bNoClickOnNodes;


    DECLARE_EVENT_TABLE()
    DECLARE_DYNAMIC_CLASS(wxChkTreeListCtrl)
};



