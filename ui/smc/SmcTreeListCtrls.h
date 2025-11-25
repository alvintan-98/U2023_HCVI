#pragma once

#include "chkTreeListCtrl.h"
#include "SmcGuiSignalMan.h"


#define IS_DEVICE_HIERARCHY_DEFAULT  false



class SmcHwCfgTreeCtrl   :  public wxChkTreeListCtrl
{
public:
    SmcHwCfgTreeCtrl() : 
		wxChkTreeListCtrl()
	, m_pHwCfgTreeImageList(NULL)
	, m_pHwCfgTreeImageListWBox(NULL)
	{}
    
    SmcHwCfgTreeCtrl(wxWindow* pParent, wxWindowID id = -1, 
                     const wxPoint& pos = wxDefaultPosition,
                     const wxSize& size = wxDefaultSize,
                     wxConfigBase* pCfg = NULL);

    virtual ~SmcHwCfgTreeCtrl();

    SmcInventoryEntry* GetInventoryEntry(const wxTreeItemId& id) const;
#ifdef UNUSED_SMC_CODE
    void SetInventoryEntry(const wxTreeItemId& id, SmcInventoryEntry* pEntryPtr);
#endif // UNUSED_SMC_CODE

    int InitContents();
    void UnselectCalInvolvedTasks();

    const char* DecideName(SmcInventoryEntry* pEntry);
    void AddEntry(SmcInventoryEntry* pEntry, SmcInventoryEntry* pParentEntry, 
                  SmcInventoryEntry* pEntryToInsert = NULL, bool bAppendAtBeginning = false);

    static void SetInstrumentBasedHierarchy(bool bSet) {  ms_bIsDeviceBasedHierarchy = bSet;  }
    static bool IsHierarchyInstrumentBased()  { return ms_bIsDeviceBasedHierarchy; }

	virtual void UpdateChkState(const wxTreeItemId& id);

    void UpdateNodeIconsCheckState(const wxTreeItemId& id)  { if(id.IsOk()) UpdateChkState(id); }

    SmcInventoryEntry::EState UpdateDeviceNodeIcons(const wxTreeItemId& id);

    void DetachSlots() const  {   DetachSlots(GetRootItem());  }

    void SaveLayout(const char* szName, wxConfigBase* pCfg) const;

	int  GetCheckState(const wxTreeItemId& id) const;

	bool AdjustChkedImageId(const wxTreeItemId& id, int checkState);

	void DoGreySomePinsItem(const wxTreeItemId& id, SmcInventoryEntry::EState state);

    void SetItemPureState(const wxTreeItemId& id, SmcInventoryEntry::EState state);

    SmcInventoryEntry::EState GetItemState(const wxTreeItemId& id) { return GetInventoryEntry(id)->GetInvState();};

	void  SetItemState(const wxTreeItemId& id, SmcInventoryEntry::EState state);

    wxTreeItemId AddRoot(const wxString& text, int pureImage, int pureSelImage, 
                         const int initialCheckState, void* pClientData);

    wxTreeItemId AppendItem(const wxTreeItemId& parent, const wxString& text, 
                            int pureImage, int pureSelImage, 
                            const int initialCheckState, void* pClientData);

    wxTreeItemId InsertItem(const wxTreeItemId& parent, const wxTreeItemId& previous, const wxString& text, 
                            int pureImage, int pureSelImage, 
                            const int initialCheckState, void* pClientData);

    wxTreeItemId InsertItem(const wxTreeItemId& parent, size_t indexBefore, const wxString& text, 
                            int pureImage, int pureSelImage, 
                            const int initialCheckState, void* pClientData);
protected:
    size_t GetChildSlots(const wxTreeItemId& id, SmcArraySlotEntries& arrpSlots, bool bRecoursive = true) const;
    void DetachSlots(const wxTreeItemId& id) const;
    void UpdateCheckState();

    // Provides intelligent check state change of selected items
    // For all selection items
    //    if slot - set state to 'bState'
    //    if collapsed node - set state of all children to 'bState'
    //    if expanded node - just ignore
    void SetSelectedItemsCheckState(bool bState);

    void SetAllSubslotsSelectionState(const wxTreeItemId& id, bool bState) const;

    void RemoveSlots(const SmcArraySlotEntries& arrpSlots);
    void AddSlots(const SmcArraySlotEntries& arrpSlots);
    void ChangeSlots(const SmcArraySlotEntries& arrpSlots);

    void OnClose(wxCloseEvent& event);
    void OnSmcSignal(wxSmcSignalEvent& event);
    void OnItemRClick(wxTreeEvent& event);
    void OnEditSlotPins(wxCommandEvent& event);
    void OnEditAssociatedHWPins(wxCommandEvent& event);
    void OnShowInventoryInfo(wxCommandEvent& event);
    void OnItemCheckChanging(wxChkTreeListCtrlEvent& event);
    void OnItemCheckChanged(wxChkTreeListCtrlEvent& event);
    void OnHierTypeChange(wxCommandEvent& event);
    void UI_HierTypeChange(wxUpdateUIEvent& event);
    void OnCompactView(wxCommandEvent& event);
    void OnMnuSelectSlots(wxCommandEvent& event);
    void OnMnuUnselectSlots(wxCommandEvent& event);

    wxImageList* GetHwCfgTreeImgList() { return m_pHwCfgTreeImageList; }

    wxImageList* GetHwCfgTreeImgListWBox() { return m_pHwCfgTreeImageListWBox; }

    int GetImageIndex(SmcInventoryEntry::EState state) const {return m_StateImageMap[state];};

public:
    static const char*      ms_szLayoutName;

protected:
    static bool             ms_bIsDeviceBasedHierarchy;
    wxString            m_uncheckedInstr;
    
    enum teColummns
    {
        keTree,
        kePartNmb,
        keSerNmb,
        keTotalCols
    };

	enum EStateImages
	{
		SI_NONE,             
		SI_EXPCAL,           
		SI_FAILED,           
		SI_EXP_FAIL,         
		SI_CHK,              
		SI_EXPCAL_CHK,       
		SI_FAILED_CHK,       
		SI_EXP_FAIL_CHK,     
		SI_NAP_CHK,          
		SI_NAP_EXPCAL_CHK,   
		SI_NAP_FAILED_CHK,   
		SI_NAP_EXP_FAIL_CHK, 
		SI_CHK_SOME,         
		SI_EXPCAL_CHK_SOME,  
		SI_FAILED_CHK_SOME,  
		SI_EXP_FAIL_CHK_SOME, 

		STATE_IMAGES_MAX
	};

	static int		m_Images[STATE_IMAGES_MAX];

	static int		m_StateImageMap[SmcInventoryEntry::STATES_MAX];

    wxImageList*                m_pHwCfgTreeImageList;

    wxImageList*                m_pHwCfgTreeImageListWBox; // With outlined check boxes

//private:
//    DECLARE_CLASS(SmcHwCfgTreeCtrl)
    DECLARE_EVENT_TABLE()
//    DECLARE_DYNAMIC_CLASS(SmcHwCfgTreeCtrl)
};


class SmcLoadbrdTreeCtrl   :  public wxChkTreeListCtrl
{
public:
    SmcLoadbrdTreeCtrl() : wxChkTreeListCtrl() {}
    
    SmcLoadbrdTreeCtrl(wxWindow* pParent, wxWindowID id = -1, 
                       const wxPoint& pos = wxDefaultPosition,
                       const wxSize& size = wxDefaultSize,
                       wxConfigBase* pCfg = NULL);
    
    virtual ~SmcLoadbrdTreeCtrl();
    
    SmcLoadboardType* GetLoadboardType(const wxTreeItemId& id) const;
#ifdef UNUSED_SMC_CODE
    void SetLoadboardType(const wxTreeItemId& id, SmcLoadboardType* pEntryPtr);
#endif // UNUSED_SMC_CODE
    
    int InitContents();
    
    wxTreeItemId AddLoadboard(SmcLoadboardType* pLoadboard);

    void UpdateNodeIconsCheckState(const wxTreeItemId& id)  {   wxChkTreeListCtrl::UpdateChkState(id); }
    void DetachLoadboards() const;

//    void SaveLayout(const char* szName, wxConfigBase* pCfg) const;

protected:
    void UpdateCheckState();

#ifdef UNUSED_SMC_CODE
    void OnClose(wxCloseEvent& event);
#endif // UNUSED_SMC_CODE
    void OnSmcSignal(wxSmcSignalEvent& event);
#ifdef UNUSED_SMC_CODE
    void OnItemRClick(wxTreeEvent& event);
#endif // UNUSED_SMC_CODE
#ifdef UNUSED_SMC_CODE
    void OnItemCheckChanging(wxChkTreeListCtrlEvent& event);
#endif // UNUSED_SMC_CODE
    void OnItemCheckChanged(wxChkTreeListCtrlEvent& event);

public:
    static const char*      ms_szLayoutName;

protected:

//private:
    DECLARE_CLASS(SmcLoadbrdTreeCtrl)
    DECLARE_EVENT_TABLE()
};


class SmcTasksChoiceTreeCtrl   :  public wxChkTreeListCtrl
{
public:
    SmcTasksChoiceTreeCtrl() : wxChkTreeListCtrl() {}
    
    SmcTasksChoiceTreeCtrl(wxWindow* pParent, wxWindowID id = -1, 
                         const wxPoint& pos = wxDefaultPosition,
                         const wxSize& size = wxDefaultSize,
                         wxConfigBase* pCfg = NULL);
    
    virtual ~SmcTasksChoiceTreeCtrl();
    
    SmcTaskDef* GetTaskDef(const wxTreeItemId& id) const;
#ifdef UNUSED_SMC_CODE
    void SetTaskDef(const wxTreeItemId& id, SmcTaskDef* pEntry);
#endif // UNUSED_SMC_CODE

    int  InitContents();
    void DetachTasks() const  {   DetachTasks(GetRootItem());  }
    void ClearBoldItems();
    size_t GetBoldItemsCount();
    void ClearAttrRecords();

    // Returns wxCHK_CHECKED, wxCHK_UNCHECKED or wxCHK_UNDETERMINED
    wxCheckBoxState GetTypeDependentState(SmcTaskDef::teTaskType type) const;
    void SetTypeDependentState(SmcTaskDef::teTaskType type, bool bSelect);
    size_t GetNmbOfTasks(SmcTaskDef::teTaskType type);

    void GetTaskArrrayFromIds(const wxArrayTreeItemIds sourceArrayOfIds, SmcArrayTaskDefs& targetArrayOfTasks) const;


protected:
    void DetachTasks(const wxTreeItemId& id) const;
    wxCheckBoxState GetTypeDependentState(const wxTreeItemId& id, SmcTaskDef::teTaskType type, 
                                          bool& bAllOk, bool& bNoneOk) const;
    void SetTypeDependentState(const wxTreeItemId& id, SmcTaskDef::teTaskType type, bool bSelect);
    size_t GetNmbOfTasks(const wxTreeItemId& id, SmcTaskDef::teTaskType type);

    void CheckSelectedTasks(bool bCheck);


#ifdef UNUSED_SMC_CODE
    void OnClose(wxCloseEvent& event);
#endif // UNUSED_SMC_CODE
    void OnItemRClick(wxTreeEvent& event);
    void OnItemCheckChanging(wxChkTreeListCtrlEvent& event);
    void OnItemCheckChanged(wxChkTreeListCtrlEvent& event);
    void OnItemChangeMultiCheck(wxChkTreeListCtrlEvent& event);
    void OnItemSelectionChange(wxTreeEvent& event);
    void OnSmcSignal(wxSmcSignalEvent& event);

    void OnMnuExpandAll(wxCommandEvent& event);
    void OnMnuExpandCompact(wxCommandEvent& event);
    void OnMnuExpandGrpLvl(wxCommandEvent& event);
    void OnCheck(wxCommandEvent& event);
    void OnUncheck(wxCommandEvent& event);
    void OnFindByName(wxCommandEvent& event);
    void OnFindByAttr(wxCommandEvent& event);
    void OnClearBold(wxCommandEvent& event);
    void OnFindNext(wxCommandEvent& event);
    void OnProperties(wxCommandEvent& event);

    void OnIdle(wxIdleEvent& event);

public:
    enum teColummns
    {
        keTree,
        keHWtype,
        keLbdType,
        keTotal,
        keFailed,
        keLastRun,
//        keSlotStart,
        keTotalTypes
    };

public:
    static const char*          ms_szLayoutName;

protected:
//    wxFont                  m_fontItalic;
    wxTreeItemId                m_lastSelectedItem;
    SmcArrayConstTaskDefs       m_arrTasksInBold;
    SmcArrayAttrRecordsPtrs*    m_pAttrRecords;

    bool                        m_checkCalTasks;

//private:
//    DECLARE_CLASS(SmcTasksChoiceTreeCtrl)
    DECLARE_EVENT_TABLE()
//    DECLARE_DYNAMIC_CLASS(SmcTasksChoiceTreeCtrl)
};



class SmcUtilitiesChoiceTreeCtrl   :  public wxChkTreeListCtrl
{
public:
    SmcUtilitiesChoiceTreeCtrl() : wxChkTreeListCtrl() {}
    
    SmcUtilitiesChoiceTreeCtrl(wxWindow* pParent, wxWindowID id = -1, 
                         const wxPoint& pos = wxDefaultPosition,
                         const wxSize& size = wxDefaultSize,
                         wxConfigBase* pCfg = NULL);
    
    virtual ~SmcUtilitiesChoiceTreeCtrl();
    
    SmcTaskDef* GetTaskDef(const wxTreeItemId& id) const;
#ifdef UNUSED_SMC_CODE
    void SetTaskDef(const wxTreeItemId& id, SmcTaskDef* pEntry);
#endif // UNUSED_SMC_CODE

    int  InitContents();
    void DetachTasks() const  {   DetachTasks(GetRootItem());  }

protected:
	void DetachTasks(const wxTreeItemId& id) const;

#ifdef UNUSED_SMC_CODE
    void OnClose(wxCloseEvent& event);
#endif // UNUSED_SMC_CODE
//    void OnItemRClick(wxTreeEvent& event);
    void OnItemCheckChanging(wxChkTreeListCtrlEvent& event);
    void OnItemCheckChanged(wxChkTreeListCtrlEvent& event);
    void OnItemSelectionChange(wxTreeEvent& event);
    void OnSmcSignal(wxSmcSignalEvent& event);

public:
    static const char*  ms_szLayoutName;

protected:
    wxTreeItemId        m_lastSelectedItem;

//private:
//    DECLARE_CLASS(SmcUtilitiesChoiceTreeCtrl)
    DECLARE_EVENT_TABLE()
//    DECLARE_DYNAMIC_CLASS(SmcUtilitiesChoiceTreeCtrl)
};



class SmcTasksSessionTreeCtrl   :  public wxExtTreeListCtrl
{
    SmcTasksSessionTreeCtrl() : wxExtTreeListCtrl() {}
public:
    SmcTasksSessionTreeCtrl(wxWindow* pParent, wxWindowID id = -1, 
                            const wxPoint& pos = wxDefaultPosition,
                            const wxSize& size = wxDefaultSize,
                            wxConfigBase* pCfg = NULL);
    
    virtual ~SmcTasksSessionTreeCtrl();

    static SmcTasksSessionTreeCtrl* GetInstance() { return ms_pThis; }

    SmcTaskDef* GetTaskDef(const wxTreeItemId& id) const;
#ifdef UNUSED_SMC_CODE
    void SetTaskDef(const wxTreeItemId& id, SmcTaskDef* pEntry);
#endif // UNUSED_SMC_CODE

    void InitFonts();
#ifdef UNUSED_SMC_CODE
    int  InitContents();
#endif // UNUSED_SMC_CODE
    void DetachTasks() const  {   DetachTasks(GetRootItem());  }

    void OnStartExecution(wxArrayInt& arrNdxTasksToRun);

    void UpdateItemImages(const wxTreeItemId& id, bool bUpdateChildren, bool bAlsoUpByTree, const bool* bUsePdb = NULL);
    void UpdateDataWithSubnodes(const wxTreeItemId& id, const bool* bUsePdb = NULL);

protected:
    void SetBreakOnSelectedTask(bool bSet);
    void UpdateDataUpByTree(const SmcArrayConstTaskDefs& arrpTasks);
    void UpdateLoadboardsColumn();
    void DetachTasks(const wxTreeItemId& id) const;
    bool GetSelectedTaskIDs(wxArrayInt& arrSelectedTaskNdxs) const;
    void AddTaskIDs(const wxTreeItemId& idNode, wxArrayInt& arrSelectedTaskNdxs) const;

    void ClearLastSelection();
    void SaveSelection();
    bool RestoreLastSelection();

    void ClearBoldItems();
    size_t GetBoldItemsCount();
#ifdef UNUSED_SMC_CODE
    void ClearAttrRecords();
#endif // UNUSED_SMC_CODE

//    int  GetColumnNdx(const int columnType) const;
//    int  GetColumnType(const int ndxColumn, wxString* pStrName = NULL) const;

#ifdef UNUSED_SMC_CODE
    void OnClose(wxCloseEvent& event);
#endif // UNUSED_SMC_CODE
    void OnTreeKeyDown(wxTreeEvent& event);
    void OnItemRClick(wxTreeEvent& event);
    void OnItemSelectionChange(wxTreeEvent& event);
    void OnTaskRemove(wxCommandEvent& event);
    void OnTaskExecute(wxCommandEvent& event);
    void OnExecuteLastAgain(wxCommandEvent& event);
    void OnRestoreLastSelection(wxCommandEvent& event);
    void OnTaskBpStateChange(wxCommandEvent& event);
    void OnClearBreakOnTask(wxCommandEvent& event);
    void OnSetBreakOnTask(wxCommandEvent& event);
//    void OnMakeGroupExpand(wxCommandEvent& event);
    void OnMnuExpandAll(wxCommandEvent& event);
    void OnMnuExpandCompact(wxCommandEvent& event);
    void OnMnuExpandGrpLvl(wxCommandEvent& event);

    void OnShowDetailOfRunningTask(wxCommandEvent& event);

    void OnFindByName(wxCommandEvent& event);
    void OnFindByAttr(wxCommandEvent& event);
    void OnClearBold(wxCommandEvent& event);
    void OnFindNext(wxCommandEvent& event);

    void OnProperties(wxCommandEvent& event);

    void OnSmcSignal(wxSmcSignalEvent& event);

public:
    enum teColummns
    {
        keTree,
        keHWtype,
        keLbdType,
        keTotal,
        keAborted,
        keFailed,
        keLastRun,
        keTime,
//        keSlotStart,
        keTotalTypes
    };

public:
    static const char*               ms_szLayoutName;
protected:

//    bool                             m_bDisableSignalSend;
    static SmcTasksSessionTreeCtrl*  ms_pThis;
//    wxArrayTreeItemIds               m_arrLastSelectionItems;
    SmcArrayTaskDefs                 m_arrLastPartSelRunTasks;
    SmcArrayConstTaskDefs            m_arrTasksInBold;
    SmcArrayAttrRecordsPtrs*         m_pAttrRecords;

    wxColour                         m_clrNormalBckgr;
    wxColour                         m_clrRunningHghlght;
    wxTreeItemId                     m_lastSelectedItem;
    wxTreeItemId                     m_itemExecuting;

//private:
//    DECLARE_CLASS(SmcTasksSessionTreeCtrl)
    DECLARE_EVENT_TABLE()
//    DECLARE_DYNAMIC_CLASS(SmcTasksSessionTreeCtrl)
};


// Return:  0     - for "Expand all"
//         -1     - for "Expand to groups only"
//          n > 0 - for "Expand to 'n' levels
int GetCurrExpandSettings();

#if 0  // Not needed
    // Returns applied expansion mode (i.e. the same as GetCurrExpandSettings();
    int ExpandAccordingSettings(wxExtTreeListCtrl* pTreeCtrl, const wxTreeItemId& item);
#endif

// 'item' should be a node item.
// Makes sure all nodes in the branch containing 'item', which has to be expanded according
// current expannsion settings are expanded. NOTE - Does note collapse already expanded nodes.
void EnsureNodeCorrectExpansion(wxExtTreeListCtrl* pTreeCtrl, const wxTreeItemId& item);

void EnsureExpansionToLevelOfUpperNodes(wxExtTreeListCtrl* pTreeCtrl, const wxTreeItemId& item, 
                                        unsigned int level, bool bForseCollapseAfterLevel);




