#ifndef __SPE_FRAME__H__
#define __SPE_FRAME__H__

#include "CustomEvents.h"

extern const char* g_cszTreeColRoot;

extern const char* g_cszHWTreeColModule;
extern const char* g_cszHWTreeColSlot;
extern const char* g_cszHWTreeColVendor;
extern const char* g_cszHWTreeColDeviceID;
extern const char* g_cszHWTreeColRevision;
extern const char* g_cszHWTreeColPartNumber;
extern const char* g_cszHWTreeColActiveState;

extern const char* g_cszTaskTreeColDll;
extern const char* g_cszTaskTreeColLibName;
extern const char* g_cszTaskTreeColLibVersion;
extern const char* g_cszTaskTreeColDescription;
extern const char* g_cszTaskTreeSerNumber;

extern const char* g_cszTaskWndStatus;
extern const char* g_cszTaskWndCategory;
extern const char* g_cszTaskWndComponent;

class wxExtHelpController;  // Is not used in Windows though.

class wxSplitterWindow;
class wxTreeCtrl;
class wxTreeItemId;
class wxArrayTreeItemIds;
class wxImageList;
class wxSplitterEvent;
class wxDropTarget;
class wxCTreeListCtrl;
class wxCTreeLstCtrlEvent;
class wndLogOutput;
class CTask;
class CDataManager;
class CComponentNode;
class ArrayOfComponentNodes;
class CTaskNode;
class CDynamicTaskNode;
class CRunResult;
class CTaskWndDropTarget;
class CDlgPause;
class CDlgProperty;
class wxDataFormat;
class wxHtmlHelpController;
class wxHelpControllerHelpProvider;
class CTaskAttributeFilter;
class wxTimer;

// Define a new frame type: this is going to be our main frame
class speFrame : public wxFrame
{
    // GUI controls
    wxSplitterWindow*       m_pSpltrHoriz;
    wxSplitterWindow*       m_pVSpltr1;
    wxSplitterWindow*       m_pVSpltr2;
    int                     m_posHSpltrSash;    // LogWnd/Trees sash position
    int                     m_posVSplitr1Sash;  // Chosing trees/task window sash
    int                     m_posVSplitr2Sash;  // HwConfig/TaskTree sash position

    wxCTreeListCtrl*        m_pWndTreeComponents;
    wxCTreeListCtrl*        m_pWndTreeTasks;
    wxCTreeListCtrl*        m_pWndTasks;

    wxColor                 m_clrWndTasksData;
    wxColor                 m_clrWndTasksDataTxt;
    wxColor                 m_clrWndTasksTotal;
    wxColor                 m_clrWndTasksTotalTxt;
    wxColor                 m_clrWndTasksGrndTotal;
    wxColor                 m_clrWndTasksGrndTotalTxt;
    wxColor                 m_clrWndTasksHighlight;
    wxColor                 m_clrWndTasksHighlightSelected;
    wxColor                 m_clrWndTasksHighlightTxt;
    wxColor                 m_clrWndTasksHighlightSelectedTxt;
    wxColor                 m_clrSysSelected;
    wxColor                 m_clrSysSelectedTxt;
    wxColor                 m_clrTlcNeutral;
    wxColor                 m_clrTlcSelected;
    wxColor                 m_clrTlcSelectedTxt;
    wxColor                 m_clrTlcInactiveTxt;

    wxStatusBar*            m_pStatusBar;

    wxTimer*                m_pTimer;

public:
    bool                    m_bShowChainRunTotalNodes;
    bool                    m_bKeepLastSavedSession;

private:
    wxHtmlHelpController*   m_pHelpController;

    CDlgPause*              m_pDlgPause;     // Modeless dialog
    CDlgProperty*           m_pDlgProperty;  // Modeless dialog

    enum teStateMaskBits
    {
        keMaximized  = 0x0001
    };

    enum teLayoutMaskBits
    {
        keHwTree     = 0x0001,
        keTaskTree   = 0x0002,
        keTaskWnd    = 0x0004,
        keLogWnd     = 0x0008,
        keAllWindows = 0x000F
    };

    int                     m_maskLayout; // A combination of teLayoutItems

    wxImageList*            m_pTskTreeImageList;
    wxImageList*            m_pTskWndImageList;
    wxImageList*            m_pHwTreeImageList;

    // Data
    CDataManager*           m_pDataManager;
    CDynamicTaskNode*       m_pCompTasksTree; // Tasks tree for selected components

    // Task, highlighted in m_pWndTasks (due to multithreading and delayed GUI
    // reaction may not always be the same as CTaskFlowManager::m_pCurrentTask
    CDynamicTaskNode*       m_pCurrTask;

    bool                    m_bCloseCmd;
    bool                    m_bInitialised;
    bool                    m_bAllowSplitterPosChange;

    // Tasks drag&drop stuff

    wxDataFormat*           m_pFrm;
    CTaskWndDropTarget*     m_pTaskWndDropTarget;

    enum teTaskWndTreeDataType
    {
        keNotInitialized = 0,
        keDynTaskNode,
        keRunResult
    };

    struct STaskWndData
    {
        teTaskWndTreeDataType   dataType;
        void*                   dataPtr;
    };

    wxArrayPtrVoid          m_arrpTaskWndTreeData;

#ifndef WIN32
    wxExtHelpController* m_smc_cshelp;
#endif

public:
    wndLogOutput*           m_pWndLogOutput;

public:
    // ctor(s)
    speFrame(const wxString& title, const wxPoint& pos, const wxSize& size);
    virtual ~speFrame();

    void InitColors();

    // event handlers (these functions should _not_ be virtual)
    void OnClose(wxCloseEvent& event);
    void OnIdle(wxIdleEvent& event);
    void OnQuit(wxCommandEvent& event);
    void OnTimer(wxTimerEvent& event);
    void OnAbout(wxCommandEvent& event);
    void OnHelpGeneral(wxCommandEvent& event);
    void OnInitialize(wxCommandEvent& event);
    void OnReloadParameters(wxCommandEvent& event);
    void OnEditParam(wxCommandEvent& event);
    void OnSelectChannels(wxCommandEvent& event);

    void OnSessionFileOpen(wxCommandEvent& event);
    void OnSessionFileSave(wxCommandEvent& event);

    void OnRunOptions(wxCommandEvent& event);
    void OnStartTaskChain(wxCommandEvent& event);
    void OnStopTaskChain(wxCommandEvent& event);
//    void OnStartTask(wxCommandEvent& event);
    void OnPause(wxCommandEvent& event);
//    void OnContinue(wxCommandEvent& event);
    void OnRepeatTask(wxCommandEvent& event);
    void OnStopTask(wxCommandEvent& event);
    void OnRepeatMsrment(wxCommandEvent& event);
//    void OnAh(wxCommandEvent& event);
    void OnDCGeneralEvent(dcGeneralEvent& event);

    //void OnPauseOnFail(dcGeneralEvent& event);
    //void OnPauseOnPass(dcGeneralEvent& event);
    //void OnPauseOnEvery(dcGeneralEvent& event);
    //void OnLoopOnFail(dcGeneralEvent& event);
    //void OnLoopOnPass(dcGeneralEvent& event);
    //void OnLoopOnEvery(dcGeneralEvent& event);

//    void UI_StartTask(wxUpdateUIEvent& event);
    void UI_PauseTask(wxUpdateUIEvent& event);
    void UI_RepeatMsrment(wxUpdateUIEvent& event);
//    void UI_ContinueTask(wxUpdateUIEvent& event);
    void UI_StartTaskChain(wxUpdateUIEvent& event);
    void UI_StopTask(wxUpdateUIEvent& event);
    void UI_TestRunning(wxUpdateUIEvent& event);
    void UI_NoTaskRunning(wxUpdateUIEvent& event);

    //void UI_PauseOnFail(wxUpdateUIEvent& event);
    //void UI_PauseOnPass(wxUpdateUIEvent& event);
    //void UI_PauseOnEvery(wxUpdateUIEvent& event);
    //void UI_LoopOnFail(wxUpdateUIEvent& event);
    //void UI_LoopOnPass(wxUpdateUIEvent& event);
    //void UI_LoopOnEvery(wxUpdateUIEvent& event);

    void OnUnsplitHLog(wxSplitterEvent& event);
    void OnUnsplitV1(wxSplitterEvent& event);
    void OnUnsplitV2(wxSplitterEvent& event);
    void OnHSplitChanged(wxSplitterEvent& event);
    void OnV1SplitChanged(wxSplitterEvent& event);
    void OnV2SplitChanged(wxSplitterEvent& event);

    void OnShowComponentTree(wxCommandEvent& event);
    void OnShowTaskTree(wxCommandEvent& event);
    void OnShowTaskWnd(wxCommandEvent& event);
    void OnShowLog(wxCommandEvent& event);
    void OnResetLayout(wxCommandEvent& event);
    void UI_ShowComponentTree(wxUpdateUIEvent& event);
    void UI_ShowTaskTree(wxUpdateUIEvent& event);
    void UI_ShowTaskWnd(wxUpdateUIEvent& event);
    void UI_ShowLog(wxUpdateUIEvent& event);

    void OnPropertyWnd(wxCommandEvent& event);
    void OnRequestTasks(wxCommandEvent& event);
    void OnRemoveSchdTask(wxCommandEvent& event);
    void OnRemoveAllSchdTasks(wxCommandEvent& event);

    void OnComponentSelChanged(wxCTreeLstCtrlEvent& event);
    void OnComponentItemCheck(wxCTreeLstCtrlEvent& event);
    void OnComponentExpanded(wxCTreeLstCtrlEvent& event);
    void OnTaskTreeSelChanged(wxCTreeLstCtrlEvent& event);
    void OnTaskTreeItemCheck(wxCTreeLstCtrlEvent& event);
    void OnTaskTreeExpanded(wxCTreeLstCtrlEvent& event);
    void OnTaskTreeRClick(wxCTreeLstCtrlEvent& event);
    void OnTaskWndRClick(wxCTreeLstCtrlEvent& event);
    void OnTaskTreeBeginDrag(wxCTreeLstCtrlEvent& event);

    void OnTaskTreeColRClick(wxCTreeLstCtrlEvent& event);
    void OnTaskWndColRClick(wxCTreeLstCtrlEvent& event);
    void OnCompTreeColRClick(wxCTreeLstCtrlEvent& event);
    void OnTaskTreeColumns(wxCommandEvent& event);
    void OnTaskWndColumns(wxCommandEvent& event);
    void OnCompTreeColumns(wxCommandEvent& event);

    void OnTaskTreeSelectAll(wxCommandEvent& event);
    void OnTaskTreeUnselectAll(wxCommandEvent& event);
    void OnTaskTreeSelectType(wxCommandEvent& event);
//    void OnTaskTreeUnselectType(wxCommandEvent& event); // use OnSelect...
    void OnTaskTreeSelectFilter(wxCommandEvent& event);
    void UI_TaskTreeSelectFilter(wxUpdateUIEvent& event);
    void OnTaskTreeResetFilter(wxCommandEvent& event);
    void UI_TaskTreeResetFilter(wxUpdateUIEvent& event);

//    CTask* GetCurrTask();
//    CTask* GetTask(void* hTask);

    CDataManager* GetDataManager() { return m_pDataManager; }

    bool IsInitialized()  {  return  m_bInitialised;  }
    bool Initialize();
    void InitLayout();
    void InitTaskWndOptions();
    void SaveTaskWndOptions();
    bool UpdateWndTreeTasks(int iExpandLevel = 0);
    bool UpdateWndComponents(int iExpandLevel = 0);
    bool UpdateTaskWnd(int iExpandLevel = 0);

    bool UpdateMeasurementsInGrids();
//    void UpdateRequestedNodeComponents(CDynamicTaskNode* pDynTask);
    void GetSelectedComponentNodes(ArrayOfComponentNodes& arrpComponents);

    void ClearCompTasksTree();
    void UpdateHwCfgTreeSelections(wxTreeItemId* pNode = NULL);
    void UpdateTaskTreeSelections(wxTreeItemId* pNode = NULL);
    // Updates Active (currently running) task highlight in m_pWndTasks
//    void SetActiveTask(CDynamicTaskNode* pNode, bool bStarted);
    void SetActiveTask(CRunResult* pResult, bool bStarted);

    bool AddComponentTreeNode(CComponentNode* pNode, int iExpandLevel = 0);
    bool AddTasksTreeNode(CDynamicTaskNode* pNode, int iExpandLevel = 0);
    bool AddScheduledTasksTreeNode(CDynamicTaskNode* pNode, int iExpandLevel = 0);
//    bool RemoveScheduledTask(CDynamicTaskNode* pNode);

    void GetTaskNodeTreeImages(CDynamicTaskNode* pNode, int* pImg, int* pImgSel);
//    void GetTaskWndNodeTreeImages(CDynamicTaskNode* pNode, int* pImg, int* pImgSel);
    void GetTaskWndNodeTreeImage(CRunResult* pResult, int* pImg);
    void GetTaskWndNodeTreeImage(CDynamicTaskNode* pNode, int* pImg);
//    void GetTaskNodeStatusString(CDynamicTaskNode* pNode, wxString* pStr);
    // Resets conditions for all taksk in m_pWndTasks to NotTested and updates tree icons
    void ResetTaskNodeConditions();
    // if 'recursionDirection' < 0, then goes from child to parents, if > 0, then from
    // parent to children, if 0 - no recursive call.
    void UpdateStatusInTreeWnd(CDynamicTaskNode* pNode, CRunResult* pResult, int recursionDirection);
    void UpdateStatusInTreeWndParallelTask(CTask* pTask, int loopID, int repeatID);

    // Brings to the compliance with the rule "if parent selected then all children selected"
    void AdjustMultipleSelection(wxCTreeListCtrl* pCtrl, const wxTreeItemId& item);

    // Used for SMC GUI system log output. Adds szText to Log Window immediately.
    // Never saves szText into Log File.
    //void LogText(const char* szText, bool bAddTimeStamp = FALSE);

    // Pass bResizeSplitters = TRUE  if you want just to change sash positions
    void RecalcLayout(bool bResizeSplitters = FALSE);
    void SetStandardLayout();
    void SaveLayout();
    int GetState();

    void SaveTreeListLayout(const char* szTLCkey, wxCTreeListCtrl* pCtrlTLC);
    // Returns number of columns read
    int LoadTreeListLayout(const char* szTLCkey, wxCTreeListCtrl* pCtrlTLC, 
                                            const wxArrayString& sarrObsoleteComumns);

    void ClearResultsFromWndTasks(CDynamicTaskNode* pNode = NULL);
    CDynamicTaskNode* GetTaskNodeFromWndTask(wxTreeItemId& item);
    STaskWndData* CreateNewWndTaskData(teTaskWndTreeDataType type, void* pObject) 
                {   STaskWndData* pDat = new STaskWndData; 
                    pDat->dataType = type; pDat->dataPtr = pObject; 
                    m_arrpTaskWndTreeData.Add(pDat); 
                    return pDat; 
                }

//    void AddResultsNodeToWndTasks(CRunResult* pResults);
//    void UpdateResultsNodeInWndTasks(CRunResult* pResults);

//    void AddResultNodeToWndTaskTree(CRunResult* pResult, long treeItemInsertVal);
    void UpdateTaskWndRow(wxTreeItemIdValue treeItemVal, CRunResult* pResult);
    void UpdateTaskWndNodeImage(wxTreeItemIdValue treeNodeId);
    wxTreeItemIdValue GetResultTreeItem(CRunResult* pResult);

    // Brings tree ctrl to "speed" condition (wxWindows' tree initialization
    // depends much on scrolling position and selection different for Windows and Linux)
    void SetTreeScrollToOptimal();

    void UpdateResultNodesInTree(CDynamicTaskNode* pTaskNode);
    wxColor GetWndTaskRowColor(CRunResult* pResult, wxColor* pTxtColor);
    wxColor GetWndTaskRowColor(CDynamicTaskNode* pTaskNode, wxColor* pTxtColor);

#ifndef WIN32
    wxExtHelpController* GetSMCcsHelp() const { return m_smc_cshelp; }
    void StartHelp();
    void QuitHelp();
#endif

    void SetProgressText(const char* szText);
    void SetProgressState(double dPercentValue);
//int GetSelections(wxTreeCtrl* pTree, wxTreeItemId* item, wxArrayTreeItemIds* selection) const;

    bool ReloadTaskLibsAndTree(const char* szLibPath, const char* szTaskTreeFile, bool bForceReload = FALSE);

    wxMenu* CreateTaskFilterMenu() const;
    wxMenu* CreateTaskFilterPopup(CTaskAttributeFilter* pAttrFilter) const;
    int CalculateTaskFilterMenuID(CTaskAttributeFilter* pAttrFilter) const;
    CTaskAttributeFilter* FindTaskFilterFromMenuID(int menuID, int* pNdxValue) const;
    void UpdateFilterMenu();

    void SetTimer(bool bOnOff);

    bool ReloadParameters(wxString* pStrErr, bool bAskForFile = false);

private:
    void CreateGUI();
    void InitMenu();
    void InitToolbar();
    void SetToolbar(bool bRunning);
    void InitStatusBar();

    void SaveSessionBackupFile();
    void LoadSessionBackupFile(bool bUpdateTaskWnd);
    wxString GetSessionBackupFileName();

    bool CheckIfParametersNeedSave();

private:

    DECLARE_CLASS(speFrame)
    // any class wishing to process wxWindows events must use this macro
    DECLARE_EVENT_TABLE()

    friend class CDlgPause;
    friend class CDlgProperty;
};


speFrame* GetMainFrameWnd();

#endif // __SPE_FRAME__H__
