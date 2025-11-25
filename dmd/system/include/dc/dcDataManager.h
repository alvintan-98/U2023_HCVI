#ifndef __DC__DATA_MANAGER__H__
#define __DC__DATA_MANAGER__H__

//#include <wx/longlong.h>
#ifdef WIN32
    typedef __int64  dcInt64;
#else
    typedef int64_t  dcInt64;
#endif

#ifndef _WX_TREEBASE_H_
    #ifndef  __DC_CUSTOM_EVENTS__H__
//        #ifdef SMCWX28
            typedef void* wxTreeItemIdValue;
//        #else
//            typedef long int wxTreeItemIdValue;
//        #endif
    #endif
#endif



#define TXT_DEFAULT_TASK_HIERARCHY_FILE_NAME  "dcTaskTree.xml"
#define TXT_DEFAULT_PARAMETERS_FILE_NAME  "dcParams.xml"

#define TXT_DIAG_CTRLR_LOG_PROMPT  ">>> SMC: >>> "

#define TXT_TYPE_ATTRIBUTE_NAME  "Type"

// setting dcMAKE_TASKS_WAIT_GUI to 1 would significantly delay session processing time
// but keep the user able to control the task flow and see what is happening.
// Setting to 0 would make tasks run fast but GUI would clutter and the User would hardly 
// have chance to notice any log output or make some GUI interaction.
// Whole the GUI would be stunned without having time to update untill the task session
// is over.
#define dcMAKE_TASKS_WAIT_GUI   1


class wxXmlNode;
class wxXmlDocument;
class wxFile;
class CDynamicTaskNode;
class CModuleNode;
class CBoardNode;
class wxDateTime;
class CDataManager;
class wxConfig;

#define STR_ATTR_ANY  "any"

class CTaskAttributeDef
{
public:
    wxString        m_strName;
    wxArrayString   m_sarrValues;

    wxString        m_strDefValue;      // The default selection for ke_EXCLUSIVE type
    int             m_ndxDefault;     // An index of default value for ke_EXCLUSIVE type

    static bool     ms_bAllowInit;

    enum teType
    {
        ke_REGULAR = 0,
        ke_EXCLUSIVE
    }               m_Type;

    CTaskAttributeDef() {  m_Type = ke_REGULAR;  }
    CTaskAttributeDef(const char* szName) { m_strName = szName; m_Type = ke_REGULAR; m_ndxDefault = -1; }
    virtual ~CTaskAttributeDef() {  m_sarrValues.Clear(); }

    int AddValue(const char* szValName)  {  return GetValNdx(szValName, TRUE);  }
    int GetValNdx(const char* szValName, bool bAddIfNotFound);

    void SetType(teType type) {  m_Type = type;  }
    bool IsExclusive() {  return m_Type == ke_EXCLUSIVE; }

    int InitDefaultNdx();
};

class CTaskAttribute
{
public:
    CTaskAttributeDef*  m_pAttrDef;
    wxArrayInt          m_arrAttrSet;   // Array of indexes from m_pAttrDef->m_sarrValues, which are set;

    CTaskAttribute(CTaskAttributeDef* pAttrDef) { m_pAttrDef = pAttrDef; }
    CTaskAttribute(CTaskAttribute* pSrcAttr);
    virtual ~CTaskAttribute() {  m_arrAttrSet.Clear();  }

    bool IsAttrSet(int ndxValue);
    bool IsAttrSet(const char* szAttrValue);

    int AddValue(const char* szValName);
    int AddValue(int ndxValue);
};


class CTaskAttributeFilter
{
public:
    CTaskAttributeDef*          m_pAttrDef;
    wxArrayInt                  m_arrAttrState;
    bool                        m_bEnableNotSet;
//    bool                        m_bEnableAny;

    CTaskAttributeFilter(CTaskAttributeDef* pAttrDef);
    virtual ~CTaskAttributeFilter() {  m_arrAttrState.Clear();  };

    void ResetAll();
    bool IsResetState();

    // Sets On/Off filter for ndxValue value. If ndxValue == -1, then m_bEnableNotSet is set to On/Off
    bool Enable(int ndxValue, bool bState);
    bool IsEnabled(int ndxValue);

    bool CheckTask(CTaskAttribute* pTaskAttr);
    bool CheckTask(CTaskNode* pTaskNode);
};


class CTaskFilter
{
public:
    CDataManager*               m_pDataManager;
    ArrayOfTaskAttrFilters      m_arrTaskFilters;

    CTaskFilter(CDataManager* pDataManager);
    virtual ~CTaskFilter();

    bool CheckTask(CTaskNode* pTaskNode);
    void ResetAll();
    bool IsResetState();

//    void SaveTaskFilter();
//    void LoadTaskFilter();
};



class CTaskNode
{
public:
    wxString           m_strName;

    CTask*             m_pTask;
    CTaskNode*         m_pParent;
//    CTaskNode*         m_pNodeInMainList; // Corresponding node in main hierarchy list
    ArrayOfTaskNodes   m_arrpSubItems;

    ArrayOfTaskAttr    m_arrTaskAttr;   // Array of task attributes

    CTaskNode*         m_pSon;
    CTaskNode*         m_pRight;

    bool               m_bEnabled;

//    long               m_treeItem;    // wxTreeItemId::m_pItem

//    CTaskNode();
    CTaskNode(const char* szName = NULL, CTask* pTask = NULL);
    CTaskNode(const CTaskNode* pNode);
    virtual ~CTaskNode();

    // Returns 0 - success, -1 - fatal error, 1 - there are missing tasks
    int Init(wxXmlNode* pNode, CTaskNode* pParent, wxArrayString& sarrMissingTasks, wxString* pStrErr);

    CTask* GetTask() { return m_pTask; }
    void   SetTask(CTask* pTask) { m_pTask = pTask; }
    bool   HasTask() { return (m_pTask && m_pTask != CTask::ms_pInvalidTask); }
    CTaskNode* GetFirstTask(); // Returns frist node with a valid task
    int ExtractAllLeafTasks(ArrayOfTaskNodes* pArrpTskNodes);

    const char* GetName() { return m_strName; }
    void   SetName(const char* szName) { m_strName = szName; }

    CTaskNode* GetParent() { return m_pParent; }
    void   SetParent(CTaskNode* pTaskNode) { m_pParent = pTaskNode; }
    CTaskNode* GetRoot() { CTaskNode* pNode=this; while(pNode->GetParent()) pNode=GetParent(); return pNode; } 
//    void   ClearTreeItemIDs();

    bool DiscardTaskLib(ITaskLib* pLib);
    // Removes itself from parent's chain. if bDestroy is TRUE, then deletes itself
    void Remove(bool bDestroy);

    void   RemoveChildren();
    bool   AddChildTask(CTaskNode* pTaskNode, bool bCheckForDuplicate = FALSE);
    CTaskNode* AddChildTask(const char* szName, CTask* pTask);
    CTaskNode* FindTaskNode(CTask* pTask, bool bRecursive = FALSE);
    int    FindTaskNodeNdx(CTask* pTask);
    CTaskNode* FindTaskNode(const char* szName, bool bRecursive = FALSE);
    int    FindTaskNodeNdx(const char* szName);

    // Creates a new task tree, which includes only tasks which involve any of given components 
    CDynamicTaskNode* FilterByComponent(const ArrayOfComponents& arrComponents);

    // Not to be used now. "/" delimiter may occur in task name
    // (as in "PMU Vforce / Vmeas test")
    wxString GetFullPath();

    bool PassesFilter();

    void RemoveAttributes();
    int  AddAttribute(const char* szAttrName, const char* szAttrValue);
    int  FindAttribute(CTaskAttributeDef* pAttrDef);
    bool IsAttributeSet(const char* szAttrName, const char* szAttrValue);
    bool IsAttributeSet(CTaskAttributeDef* pAttrDef, int ndxAttrValue);
    CTaskAttribute* GetEffectiveAttribute(CTaskAttributeDef* pAttrDef); // returns CTaskAttribute obj for pAttrDef (looks for inheritage) or NULL

    bool IsEnabled();
    bool Enable(bool bStatus) { bool bOld = m_bEnabled;  m_bEnabled = bStatus;  return bOld; }

    void SetAttributes(CTask* pTask);  // Sets task-specific attribute values, if any is necessary
};

class CRunResult
{
public:
    CDynamicTaskNode*   m_pParentTask;
    wxTreeItemIdValue   m_treeItem;         // wxTreeItemId::m_pItem

    dcInt64             m_nTotalMsrmntsDone;
    dcInt64             m_nPassedMsrmnts;   // Failed Measurements = Total - Passed
    int                 m_nTime;            // Time in miliseconds;
    int                 m_nmbChainRepeat;
    int                 m_nmbTaskRepeat;

    int                 m_nmbSubTasksPassed;
    int                 m_nmbSubTasksFailed;
    int                 m_nmbSubTasksNotRun;

    wxDateTime          m_tmStarted;
    wxDateTime          m_tmEnded;

    int                 m_OverallResult;    // keTR_NONE, keTR_PASSED or keTR_FAILED

    // Per-Channel Results
//    wxString            m_strPerChnlFails;
//    wxString            m_strPerChnlPasses;
    unsigned int*       m_pChnlBuf;

    CRunResult(CDynamicTaskNode* pParentTask);
    ~CRunResult()  {    Reset();  }

    void SetStart();  // initializes m_tmStarted
    void SetEnd();    // initializes m_tmEnded
    wxString GetPassedTime();

    void SetFinalResult(int result) { m_OverallResult = result; 
                                    wxASSERT(result==keTR_NONE || result==keTR_PASSED || result==keTR_FAILED 
                                                || result==keTR_ABORTED || result==-1); }

    void operator+=(CRunResult& result);

    void Reset();
    bool HasResults() { return (m_OverallResult == keTR_PASSED
                                || m_OverallResult == keTR_FAILED
                                ||  (m_nmbSubTasksPassed + m_nmbSubTasksFailed > 0)); }

    bool CompactPerChannelResults(); // Returns true if any change occured

    // pStrPassed or pStrFailed can be NULL, if you are not interested in one.
    void GetPerChannelResults(wxString* pStrPassed, wxString* pStrFailed, 
                                    wxString* pStrUsed = NULL, int formatType = 0);
    wxString GetPerChannelAdvancedReport(int indent);
};

class CDynamicTaskNode
{
public:
    CTaskNode*           m_pTaskNodeInMainTree; // Corresponding node in main hierarchy list
    CDynamicTaskNode*    m_pParent;
    ArrayOfDynTskNodes   m_arrpSubItems;
    ArrayOfComponentNodes  m_arrpComponents;

    CDynamicTaskNode*    m_pSon;
    CDynamicTaskNode*    m_pRight;

    bool                 m_bIsSelected;

//    wxString             m_strAlternateName;

    enum teCondition
    {
        keNotTested = 0,
        keRunning,
        keLooping,
        keInterrupted,
        kePassed,
        keFailed
    }                    m_currCondition; // to decide a proper icon in a tree
    wxTreeItemIdValue    m_treeItem;      // wxTreeItemId::m_pItem

    int                  m_nmbChainRepeat;
    int                  m_nmbTaskRepeat;
//    ArrayOfRunResults    m_arrpRunResults;
    CRunResult**         m_arrpRunResults;
    int                  m_nResults;

    // Theoretically ready to become individual for each task if required in the future
    static wxString      m_strDataLogHeader;
    static int           m_nLogHeaderLinesCount;
    static int           m_nLogLinesCounter;

//    CDynamicTaskNode();
//    CDynamicTaskNode(const char* szName = NULL, CTask* pTask = NULL);
    CDynamicTaskNode(const CTaskNode* pNode);
    virtual ~CDynamicTaskNode();

    // Removes itself from parent's chain. if bDestroy is TRUE, then deletes itself
    void Remove(bool bDestroy);
    bool DiscardTaskLib(ITaskLib* pLib);
    void ClearResults(bool bRemovePtrs);  // If bClearAll is TRUE, then "total" result is kept

    CTaskNode* GetTaskNodeInMainTree() { return m_pTaskNodeInMainTree; }
    CTask* GetTask() { wxASSERT(m_pTaskNodeInMainTree); return m_pTaskNodeInMainTree->GetTask(); }
    bool   HasTask() { wxASSERT(m_pTaskNodeInMainTree); return m_pTaskNodeInMainTree->HasTask(); }
    bool   IsFinalTask() { return (HasTask() && 0 < m_arrpComponents.GetCount());  }
    CDynamicTaskNode* GetFirstTask(); // Returns frist node with a valid task
    int GetNumbTasksNotRun();


    const char* GetName() { wxASSERT(m_pTaskNodeInMainTree); return m_pTaskNodeInMainTree->GetName(); }
    wxString GetTreeName();
    wxString GetFullInfo();
    wxString GetBoardInfo();

    teCondition GetCondition() { return m_currCondition; }
    teCondition SetCondition(teCondition newCond) { teCondition oldCnd = m_currCondition;
                                                    m_currCondition = newCond;
                                                    return oldCnd;
                                                  }

    CDynamicTaskNode* GetParent() { return m_pParent; }
    void   SetParent(CDynamicTaskNode* pTaskNode) { m_pParent = pTaskNode; }
    CDynamicTaskNode* GetRoot() { CDynamicTaskNode* pNode=this; while(pNode->GetParent()) pNode=pNode->GetParent(); return pNode; } 
    
    void   ClearTreeItemIDs();
    void   RemoveChildren();

    CDynamicTaskNode* AddChildTask(CTaskNode* pTaskNode);
    // Returns an index in m_arrpSubItems where it was added
    int AddChildTask(CDynamicTaskNode* pDynTaskNode);
    CDynamicTaskNode* FindTaskNode(CTask* pTask, bool bRecursive = FALSE);
    CDynamicTaskNode* FindTaskNode(CTaskNode* pTaskNode, bool bRecursive = FALSE);
    int  FindTaskNodeNdx(const char* szName);
    int  FindTaskNodeNdx(CTask* pTask);
    int  FindTaskNodeNdx(CTaskNode* pTask);

    // Returns true if this node's task is added as subtasks for each 
    // component separately (as a result of SetTargetComponents() call)
    bool IsDroppedToComponentChildern();

    // Adds children with the same m_pTaskNodeInMainTree for each
    // component in parrComponents, involved in associated task
    // (if more than one component fit, else just adds one to m_arrpComponents)
    void SetTargetComponents(ArrayOfComponentNodes* parrComponents, bool bClearOld = TRUE, bool bRecursive = FALSE);
    void GetComponentsInString(wxString& str, bool bAddLocation);
    
    bool GetComponenLocation(int* piModule, int* piSlot);
//    CDynamicTaskNode* FindTaskNode(const char* szName, bool bRecursive = FALSE);

//    // Creates new task tree, which includes only tasks which involve any of given components 
//    CTaskNode* FilterByComponent(const ArrayOfComponents& arrComponents);

    bool IsEnabled();

    // Selection management
    bool IsSelected() {  return m_bIsSelected;  }
    bool Select(bool bState, bool bSelectChildrenToo, int taskType = keTSKTYPE_NOT_SET); // returns old state

    // If has children then unselected only if ALL children where selected
    // Otherwise gets selected with all children. Returns resulting state.
    bool Toggle();
    bool AreAllChildrenSelected();
    bool HasSelectedChild();
    // Returns  in pArrDynTskNodes selected end-point task nodes (i.e. non-containers),
    // which belong to pTask (or all if pTask == NULL); 
    int GetAllSelectedLeafTasks(ArrayOfDynTskNodes* pArrDynTskNodes, CTask* pTask, bool bOnlySelected, bool bWithTargets);
    int ExtractAllLeafTasks(ArrayOfTaskNodes* pArrpTskNodes);

    wxXmlNode* SaveTaskTreeXML();
    int LoadTaskTreeXML(wxXmlNode* pXmlNode, wxString* pStrErr);

    // Returns ndx of the new result in m_arrpRunResults, or -1 if failed
//    int CreateNewResult();
//    CRunResult* GetLastResult();

    CRunResult* GetResult(int idChainRepeat, int idTaskRepeat, bool bAddIfNecessary);
//    void UpdateResultsSummary(CRunResult* pResult);
    void UpdateResultsSummaryUp(int idChainRepeat);
    void UpdateResultsSummary(int idChainRepeat, int idTaskRepeat);

    int GetFinalTaskNodeCount();
    void AllocResults(int count);
//    CRunResult* AddResultsSummary(int idChainRepeat, int idTaskRepeat);

    wxString GetLoopRptStrInfo();

    CDynamicTaskNode* ApplyTasksFilter();
    bool CheckForExclAttribCompatability(CTaskAttributeDef* pAttrDef, int ndxValue, wxString* pStrErr, bool bCheckOnlyEndLeafTasks= TRUE);

    // Check for task and all subnodes if all declared parameters present
    bool CheckParametersReadiness(wxString* pStrErr, bool bReset);
    bool AddDeclaredParamsToRoot(CParameterNode* pRootNode);
    bool RemoveDeclaredParamsFromRoot(CParameterNode* pRootNode);
};


class CComponentNode
{
public:
    wxString               m_strName;
//    CComponent*            m_pComponent;
//    CSlot*                 m_pSlot;

    CComponentNode*        m_pParent;
    ArrayOfComponentNodes  m_arrpSubItems;

    enum teCompNodeType
    {
        keCNT_undefined = 0,
        keCNT_tester,           // root
        keCNT_module,
        keCNT_board,
        keCNT_subboard,
        keCNT_pin
    }                      m_type;
 

    wxTreeItemIdValue      m_treeItem;    // wxTreeItemId::m_pItem
    bool                   m_bIsSelected;

    CComponentNode(const char* szName = NULL);
    virtual ~CComponentNode();

    void ClearTreeItemIDs();
    teCompNodeType GetType()  { return m_type;  }
    virtual CComponent* GetComponent() { return NULL; }
//    virtual const char* GetModule();
//    virtual const char* GetSlot() { return NULL;  }
    virtual int GetModuleID();
    virtual int GetSlotID() { return -1; }
    // Returns number of components found (0 if none)
    // Adds its component (if any) and all children to pArrComponents (uniquely)
    virtual int GetAllComponents(ArrayOfComponents* pArrComponents);
    virtual int GetAllComponentNodes(ArrayOfComponentNodes* pArrComponents);
    virtual int GetAllSelectedLeafComponents(ArrayOfComponents* pArrComponents);
    virtual const char* GetPartNumber()  {  static const char* szUndefPartNum = "Undefined"; return szUndefPartNum; }
    virtual const char* GetSerialNumber()  {  static const char* szUndefSerNum = "Undefined"; return szUndefSerNum; }
    virtual int GetVendorID()  {  return 0;  }
    virtual int GetInstrRev()  {  return 0;  }
    virtual int GetInstrVer()  {  return 0;  }
    virtual int GetFVRevs(wxArrayString* psarrFVRevs) {  if(psarrFVRevs) psarrFVRevs->Empty();   return 0;  }
    virtual const char* GetBpmRevision();

    bool AddChild(CComponentNode* pNode, bool bCheckForDuplicate = FALSE);

    virtual const char* GetSpecialName() { return GetName(); }
    virtual const char* GetComponentName() { return NULL; }
    const char* GetName() { return m_strName.c_str(); }
    void SetName(const char* szName) { m_strName = szName; }
    CComponentNode* GetParent() { return m_pParent; }
    void SetParent(CComponentNode* pParent) { m_pParent = pParent; }

    CModuleNode* FindModule(int idModule); 
    CBoardNode* FindSlot(int idSlot);

    // Selection management
    bool IsSelected() {  return m_bIsSelected;  }
    bool Select(bool bState, bool bSelectChildrenToo); // returns old state
    // If has children then unselected only if ALL children where selected
    // Otherwise gets selected with all children. Returns resulting state.
    bool Toggle();
    bool AreAllChildrenSelected();
    bool HasSelectedChild();
    virtual int GetAllSelectedLeafComponentNodes(ArrayOfComponentNodes* pArrComponents);
};

class CModuleNode : public CComponentNode
{
public:
//    wxString    m_strModule;
    int         m_ModuleID;
    wxString    m_strBpmRevision;


    CModuleNode(int idModule);
    virtual ~CModuleNode() {}

//    virtual const char* GetModule() { return wxString::Format("%d", m_ModuleID); }
    virtual int GetModuleID() { return m_ModuleID; }
    virtual const char* GetBpmRevision() { return m_strBpmRevision.c_str(); }
};

class CBoardNode : public CComponentNode
{
public:
//    wxString        m_strSlot;
    int             m_SlotID;
    wxString        m_strPartNumber;
    wxString        m_strSerialNumber;
    unsigned int    m_VendorID;
    unsigned int    m_iInstrRev;
    unsigned int    m_iInstrVer;
    wxArrayString   m_sarrFVrevs;
//    int                   m_iActiveState;

    CComponent*     m_pComponent;

    CBoardNode(int idSlot, CComponent* pComponent);
    virtual ~CBoardNode() {  m_sarrFVrevs.Clear();  }

    virtual CComponent* GetComponent() { return m_pComponent; }
//    virtual const char* GetSlot() { return wxString::Format("%d", m_SlotID);  }
    virtual int GetSlotID() { return m_SlotID;  }
    virtual int GetAllComponents(ArrayOfComponents* pArrComponents);
    virtual int GetAllSelectedLeafComponents(ArrayOfComponents* pArrComponents);
    virtual int GetAllSelectedLeafComponentNodes(ArrayOfComponentNodes* pArrComponents);
    virtual const char* GetPartNumber() {  return m_strPartNumber.c_str(); }
    virtual const char* GetSerialNumber() {  return m_strSerialNumber.c_str(); }
    virtual int GetVendorID()  {  return m_VendorID;  }
    virtual int GetInstrRev()  {  return m_iInstrRev;  }
    virtual int GetInstrVer()  {  return m_iInstrVer;  }
    virtual int GetFVRevs(wxArrayString* psarrFVRevs);

    virtual const char* GetSpecialName();
    virtual const char* GetComponentName();
//    virtual const char* GetBpmRevision();
};


class CParameterNode
{
    wxXmlNode*             m_pXmlNode;
public:
    wxString               m_strName;
    wxString               m_strDescription;

    CParameter*            m_pParameter;
    CParameterNode*        m_pParent;
    ArrayOfParameterNodes  m_arrpSubItems;

    CParameterNode*        m_pSon;
    CParameterNode*        m_pRight;

    int                    m_refCount;

    CParameterNode();
    virtual ~CParameterNode();

    void RemoveChildren();
    bool AddChildParameter(CParameterNode* pNode, bool bCheckForDuplicate = false);
    bool RemoveChildParameter(CParameterNode* pNode, bool bDelete = true);
    bool Init(wxXmlNode* pXmlNode, CParameterNode* pParent, wxString* pStrErr);
    int  FindParamNodeNdx(const char* szName);

    CParameterNode* GetParent() { return m_pParent; }
    void   SetParent(CParameterNode* pNode) { m_pParent = pNode; }
    CParameterNode* GetRoot() { CParameterNode* pNode=this; while(pNode->GetParent()) pNode=GetParent(); return pNode; } 

    bool GetStringValue(const char** pszValue, int nmbChainLoop, int nmbTaskRepeat);
    bool GetIntValue(int* piValue, int nmbChainLoop, int nmbTaskRepeat);
    bool GetFloatValue(double* pdValue, int nmbChainLoop, int nmbTaskRepeat);

    CParameterNode* FindParameter(wxString& strPath);

    const char* GetName() { return (m_strName.IsEmpty()  ?  NULL  :  m_strName.c_str()); }

    CParameterNode* Clone();
    // returns number of differing parameters (including sub-nodes) in pDiffCount
    bool CompareParameter(CParameterNode* pParNode, int* pDiffCount = NULL);

    // This function is called to copy only value changes from pParNode;
    // pParNode is expected to hav exact structure, as 'this'.
    void CopyValueChanges(CParameterNode* pParNode);

    int IsModified(); // returns the number od sub-nodes modified
    int UpdateModificationsInXmlDoc(); // returns the same as IsModified()
    int ClearModificationsFlag();
};

struct IDiagsCommon;

// Definitions for PASS_ON_XXX and LOOP_ON_XXX features
#define DO_ON_NONE       0x0000
#define DO_ON_PASS       0x0001
#define DO_ON_FAIL       0x0002
#define DO_ON_EVERY      0x0003  // == DO_ON_PASS | DO_ON_FAIL


// Definitions for channel string format type
#define CHNLS_STR_SHOWIDS       1
#define CHNLS_STR_SHOWHEX       2
#define CHNLS_STR_AUTO          3

union USMCVariant 
{ 
    int         n;
    double      d;
    char*       szPtr; 
};

class CDlgCallInfo
{
protected:

    enum teValType
    {
        keValType_None = 0,
        keValType_Int,
        keValType_Real,
        keValType_String,
        keValType_Total
    } m_usrValType;

    USMCVariant m_usrValue;
public:

    void*       m_hTask;
    int         m_dlgID;
    int         m_retValue;

    CDlgCallInfo() { m_hTask = NULL;  m_dlgID = -1;  m_retValue = 0; m_usrValType = keValType_None;  m_usrValue.d = 0.0; }
    virtual ~CDlgCallInfo() { CleanOldValue(); }

    void SetUserValue(int iVal);
    void SetUserValue(double dVal);
    void SetUserValue(const char* szVal);

    // Get... functions return 'false' in case of type mismatch
    bool GetUserValue(int* pVal);   
    bool GetUserValue(double* pVal);
    bool GetUserValue(const char** pszVal);

protected:
    void CleanOldValue();
};


class CSpecialDialogTracker
{
public:
    ArrayOfDiagCallInfo    m_arrpDlgCallInfo;

    CSpecialDialogTracker() {};
    virtual ~CSpecialDialogTracker() { Reset(); };

    void Reset();

    // Returns teDcAnswer got during the first call or -1 if dialog has not been called yet.
    int  GetAutoAnswer(void* hTask, int dlgID);
    int  GetAutoAnswerEx(void* hTask, int dlgID, int* piVal);
    int  GetAutoAnswerEx(void* hTask, int dlgID, double* pdVal);
    int  GetAutoAnswerEx(void* hTask, int dlgID, const char** pszVal);

    void AddAutoAnswer(void* hTask, int dlgID, int answer);
    void AddAutoAnswer(void* hTask, int dlgID, int answer, const char* szUsrText);

    bool DlgHasBeenAlreadyCalled(void* hTask, int dlgID) {  return NULL != FindCallInfo(hTask, dlgID); }
protected:
    CDlgCallInfo* FindCallInfo(void* hTask, int dlgID);
};



class CTaskFlowManager
{
    CDataManager*       m_pDataManager;
    bool                m_bStopChain;
    bool                m_bSessionIsRunning;

public:
    static IDiagsCommon* m_IDiagsCommon;

    // Task flow settings
    int                 m_nMaxFailCount;
    int                 m_cmdPauseOnResult; // a bit mask of DO_ON_XXX values
    int                 m_cmdLoopOnResult;  // a bit mask of DO_ON_XXX values
    int                 m_nLoopNumber;
    int                 m_nRepeatNumber;
    double              m_dGuardBandLow;
    double              m_dGuardBandHigh;

    bool                m_bCallHardwareInit;

    bool                m_bEnablePerSwp;
    int                 m_perSweepStart;
    int                 m_perSweepEnd;
    int                 m_perSweepStep;
//    int                 m_currPeriod;

    static bool         ms_bIsSingleThread;
    teDcCommitResult    m_autoCommit;

    static int          m_ioptShowChannelsInSummary;
    static int          m_ioptChnlsStrFormat;   // one of CHNLS_STR_XXX values

    // Task flow management
    CDynamicTaskNode*   m_pTaskFlowRoot;
    CDynamicTaskNode*   m_pCurrentTask;
    CParameterNode*     m_pCurSessionParamsRoot;

//    wxMutex*            m_pMutexTaskTreeChange;
#if dcMAKE_TASKS_WAIT_GUI
    wxMutex*            m_pMutexTaskChange;
    wxCondition*        m_pConditionAllowNextTask;
#endif

#ifdef WIN32
    HANDLE              m_hTaskThread;
    DWORD               m_TaskThreadID;
#else
    pthread_t           m_TaskThreadID;
#endif

    wxFile*             m_pHistoryFile;
    wxString            m_strLastLogFileName;

    CSpecialDialogTracker   m_SpecDlgTracker;

    bool                m_bKeepListOfSkippedTasks;
    int                 m_StopCondition; // 0 - no stop condition, 1 - candidate to stop, -1 - ignored stop (the task doesn't process correctly keCMD_STOP)
    ArrayOfRunResults   m_arrpSkippedNodes;
    ArrayOfRunResults   m_arrpAbortedNodes;

    //enum teRunState
    //{
    //    keIdle     = 0x0000,
    //    keRunning  = 0x0002,
    //    keClosing  = 0x0008
    //};
//    teTaskState          m_TaskFlowState;
//    teDcState            m_DemandState;

    // Buffer for intermediate step to collect per channel results
    // for non-multitargets (non parallel) tasks
    // For parallel tasks appropriate buffer is in 
    // (CTargetDataSMC*)(CTask::m_arrpSelectedTargets[i].ptrSMC)->m_pPerChannelData
//    unsigned int*       m_bufPerChnlResultsSglTrgt;

    CTaskFlowManager(CDataManager* pDataManager);
    ~CTaskFlowManager();

    void ClearScheduledTasks(bool bDeleteRoot);
    void ClearSessionParamsRoot()  {  if(m_pCurSessionParamsRoot) { delete m_pCurSessionParamsRoot; m_pCurSessionParamsRoot = NULL; } }
    // Removes all task nodes from m_pTaskFlowRoot which reference tasks from pLib
    bool DiscardTaskLib(ITaskLib* pLib);
    bool Initialize();
    bool IsInitialized() { return (m_pTaskFlowRoot && m_pTaskFlowRoot->GetFirstTask() != NULL); }
    CTask* GetRunningTask() { return (m_pCurrentTask ? m_pCurrentTask->GetTask() : NULL); }
    int CalcResultsNumber(bool bEndTask);
    int GetResultNdx(int idChainRepeat, int idTaskRepeat);

    int  RunSingleThreadChain();

    bool IsBusy()  {  return m_bSessionIsRunning;  }

    bool StartJob();
    void EndJob();

    void StopRunning();
    void AbortCurrentTaskAndContinue();
    void RunScheduledTasks();
    void GenerateSummaryReport();
    void GenerateResultReport(CRunResult* pRunResult);
    void GenerateAbortedTasksList();
    void UpdateMultiTargetResultsSummary(CDynamicTaskNode* pTaskNode);
    void CompactPerChannelResults(CDynamicTaskNode* pTaskNode, bool bIsMultiTarget);
    void PrintTaskStartHeader(CDynamicTaskNode* pTaskNode);
//    CTask*  RunNextTask(CTask* pTask);
//    CTaskNode*  GetNextTask(CTaskNode* pTaskNode, bool bHasTask = FALSE);

//    void    SetFlowState(teTaskState state) { m_TaskFlowState = state; }
//    teTaskState GetFlowState()   {  return m_TaskFlowState;  }

    int GetMaxFailCount() { return m_nMaxFailCount; }
    int GetLoopsNumber() { return (m_nLoopNumber >  0  ?   m_nLoopNumber  :  1); }
    int GetRepeatNumber() { return (m_nRepeatNumber >  0  ?   m_nRepeatNumber  :  1); }

    // Returns -1 to indicate, that Period Sweep feature is disabled
    int GetCurrPeriod();

    // Actually returns 'teMsrmntResult', not 'int'. Should always be casted
    // (not to include dcTask.h here, where teMsrmntResult is defined) (TODO: Improve later)
    int GetMsrmentsResultCommand();

    bool ChkTskExclAttrCmpatabilityBe4Adding(CTaskNode* pTaskNode, wxString* pStrErr);
    bool AddTaskToRun(CTaskNode* pTaskNode, ArrayOfComponentNodes* parrpComponents, wxString* pStrErr);

    void LoadOptions();
    void SaveOptions();
    void ResetOptionsToDef(); // resets options to their default values

    // Updates the runnung task (if any) with new options if changed during the session
    void UpdateOptionsChange();

    //Save / Restore contents
    int LoadFromFile(const char* szFileName, wxString* pStrErr);
    int SaveToFile(const char* szFileName, wxString* pStrErr);

    wxXmlNode* SaveOptionsXMLNode();
    wxXmlNode* SaveRunOptionsXML();
    wxXmlNode* SaveLogOptionsXML();
    wxXmlNode* SaveChnlOptionsXML();
    wxXmlNode* SaveTaskTreeXML(wxString* pStrErr);

    int LoadOptionsXMLNode(wxXmlNode* pNode, wxString* pStrErr);
    int LoadRunOptionsXML(wxXmlNode* pNode, wxString* pStrErr);
    int LoadLogOptionsXML(wxXmlNode* pNode, wxString* pStrErr);
    int LoadChnlOptionsXML(wxXmlNode* pNode, wxString* pStrErr);
    int LoadTaskTreeXML(wxXmlNode* pNode, wxString* pStrErr);

    void CallInitHardware();

    CParameterNode* CreateCurrSessionParamsRoot();
    void LoadLibDiagsCommon();

//    bool StartBoardTest(CBoardNode* pBoard); 

    int GetSessionInvolvedBoards(ArrayOfComponentNodes& arrpSubItems);
    void UpdateHistoryFile();
    static bool GetHistoryFullFileName(wxString* pStrFileName, bool bCreatePathIfNone);
    void SaveHeaderToHistoryFile();
    void SaveToHistoryFile(const char* szText);
    void SaveToHistoryFile(CBoardNode* pBoard, wxDateTime* pTime);
    int CheckHistoryFileLengthLimit(); // returns -1 - no file, 0 - no swap, 1 - swapped
    bool OpenHistoryFile();
    void CloseHistoryFile();
};

class CSMCAccessRights;

// The interface with the object which creates CDataManager
// The purpose of this interface is to keep task data and flow managment
// engines GUI independent.
struct IUserInput
{
    void (*Notify)(int evtType, int iParam, const char* szParam, void* ptrParam, wxTreeItemIdValue treeItemId);
    bool (*AskStringFromUser)(const char* szPrompt, wxString* pStrResponse);
    bool (*AskAlternativeFile)(const char* szPrompt, wxString& strFile, const char* szType, const char* sxExt);
    bool (*AskAlternativePath)(const char* szPrompt, wxString& strPath);
    int  (*AskYesNoFromUser)(const char* szPrompt);  // return wxYES or wxNO
    void (*WarnUser)(const char* szPrompt, const char* szCaption, int mbType);  
};

#define ERROR_MISSING_FILE   -11

class CSCTesterResourceLock;

// Mask bits for CDataManager::m_maskLoadSavedPaths
#define DMLOAD_TASKTREE   0x0001
#define DMLOAD_PARAMS     0x0002
#define DMLOAD_LIBPATH    0x0004
#define DMLOAD_LOGPATH    0x0010
#define DMLOAD_LOGFILE    0x0020
#define DMLOAD_ALL        0x00FF
#define DMLOAD_NONE       0x0000

class CDataManager
{
    // Window to notify about task results
protected:
    IUserInput          m_IUserInput; // an interface with the creator object
    wxArrayString       m_sarrTasksToGhost;  // Used to allow to ghost (disable) selected tasks
    CSCTesterResourceLock*  m_pLock;
public:

    // Task flow management
    ITaskLib*           m_pCurrentlyLoadingLibrary;
    CTaskFlowManager*   m_pFlowManager;

    // Available tasks
    ArrayOfTasks        m_arrpTasks;
    CTaskNode*          m_pAllTasksRoot;
    ArrayOfTaskModules  m_arrpTaskModules;

    // HW Configuration
    ArrayOfComponents   m_arrpComponents;
    CComponentNode*     m_pComponentRoot;

    // Filter settigs
    ArrayOfTaskAttrDef  m_arrpTaskAttrDefs;
    CTaskFilter*        m_pTaskFilter;

    // Parameters
//    ArrayOfParameters   m_arrpParams;
    CParameterNode*     m_pParametersRoot;
    wxXmlDocument*      m_pParamsDefXML;

    // Options
    //==============

    static bool   m_bNoDmdLock; // do not lock DMD software

    // Initialization paths
protected:
    // 3 strings to load then restore old values toprovie switching with dmd versions older than 2.0.0
    wxString            m_strOldPathToTaskModules;
    wxString            m_strOldTaskHierarchyFile;
    wxString            m_strOldParamSpecFile;

    wxString            m_strPathToTaskModules;
public:
    wxString            m_strTaskHierarchyFile;
    wxString            m_strParamSpecFile;

    wxString            m_strDMD; // DMD environment variable's value

    // Filters
    int                 m_maskLogOutput;
    int                 m_maskTrace;

    bool                m_bLogToFile;
    bool                m_bLogFileUseStandardNaming;
    wxString            m_strLogFileName;
    bool                m_bAppendToLogFile;

    unsigned int        m_maskLoadSavedPaths;  // bit mask of DMLOAD_xxx values
protected:
    wxString            m_strLogFilesPath;
public:
    wxFile*             m_pLogFile;

    CSMCAccessRights*   m_pAccessRights;  // pointer to access rights decision class

    CDataManager(IUserInput* pIUserInput, unsigned int maskLoadStuff);
    virtual ~CDataManager();

    void    ClearComponents();
    void    ClearLoadedTasks();
    void    ClearTaskAttributes();
    void    ClearParameters();

    const char* GetPathToTaskModules() { return m_strPathToTaskModules.c_str(); }
    void SetPathToTaskModules(const char* szPath);
    const char* GetLogFilesPath() { return m_strLogFilesPath.c_str(); }
    void SetLogFilesPath(const char* szPath);


    CTask*  AddTask(CTask* pTask);
    CTask*  FindTaskByName(const char* szName);
    CTask*  FindTask(void* hTask);
    ITaskLib* FindTaskLibByName(const char* szName);

    // szFullPath is delimited with '\t' instead of '/', since the last one 
    // may occur in task name (as in "PMU Vforce / Vmeas test")
    CTaskNode* FindTaskNodeByPath(const char* szFullPath);

    CComponentNode* FindComponentNode(const char* szName, int idModule, int idSlot);
    CComponentNode* FindBoardBySlot(int idModule, int idSlot);
    // Removes pLib from m_arrpTaskModules and all its tasks from m_arrpTasks.
    // Calls also m_pFlowManager->DiscardTaskLib(pLib)
    bool DiscardTaskLib(ITaskLib* pLib);

    CParameterNode* GetParameter(wxString& strParamPath) { return (m_pParametersRoot ? m_pParametersRoot->FindParameter(strParamPath) : NULL); }

    int FindComponents(const char* szComponent, ArrayOfComponents& arrpCompts);
    CComponent* FindComponent(const char* szComponent);

    CTaskFlowManager* GetFlowManager() {  return  m_pFlowManager;  }

    // Data initialization
    int Initialize(wxString* pStrErr = NULL);    // General initialization 
    // Load all task handlers
    int LoadTaskModules(wxString* pStrErr = NULL); // returns number of modules loaded, -1 if failed
    // Load tasks hierarchy (if szFile is NULL, then m_strTaskHierarchyFile is taken)
    int InitTaskTree(const char* szFile = NULL, 
                            wxString* pStrErr = NULL);
    // Load parameters (if szFile is NULL, then m_strParamSpecFile is taken)
    int LoadParameters(const char* szFile = NULL, wxString* pStrErr = NULL);
    // Load tester configuration
#ifdef WIN32
    int LoadComponentsOffLine(wxString* pStrErr = NULL); // arguments are unknown
#endif
    int LoadComponents(wxString* pStrErr = NULL); // arguments are unknown
//    int LoadComponentsTree(wxString* pStrErr = NULL); // arguments are unknown

    void PrepareTasks();    // prepares tasks before running the task session.

    void LoadOptions();
    void SaveOptions();
    void ResetOptionsToDef(bool bOnlySessionFileConcerningOptions = FALSE);

    void SaveLogToFile(const char* szLogText);
    bool OpenLogFile();
    void CloseLogFile();

//    bool AddTaskToRun(CTaskNode* pTaskNode);
    void Notify(int evtType, int iParam, const char* szParam, void* ptrParam, wxTreeItemIdValue treeItemId)
    {
            wxASSERT(m_IUserInput.Notify != NULL);
        m_IUserInput.Notify(evtType, iParam, szParam, ptrParam, treeItemId);
    }

    bool SetParamSpecFile(const char* szParamSpecFile, wxString* pStrErr, bool bForceReload = FALSE);

    // Returns negative if failed
    int LoadTaskLibsAndTree(const char* szLibPath, const char* szTaskTreeFile, wxString* pStrErr, bool bForceReload = FALSE);

    CTaskAttributeDef* GetAttributeDef(const char* szAttrName, bool bAddNewIfNotFound);
    void InitTaskFilter();
    void DisableCalTasks(CTaskNode* pNode = NULL);
    void DisableTask(const char* szTaskName);
    void DisableTasks(int iTaskType);

    void AddTaskToGhost(const char* szTaskName);
    void DisableGhostTasks();

    int UpdateParamModificationsInXmlFile(const char* szFile);

    // Attention! Returns 1-based order of board of 'type' in current configuration
    // Retuns 0 in case of an error   (no single board of 'type' found, 
    // board at given module/slot is not of the 'type', no configuration loaded at all, etc.)
    int GetOrderOfBoardType(int idModule, int slot, int type);


    // Looks if the path starts with $DMD and if yeas replace a proper part with "$DMD"
    // Returns true if any change occured.
    bool smcConvertDmdPath(wxString& strPath);
    // Looks if the path starts with an environment variable expands it to actual path
    // Return values: 0 - no change made, 1 - strPath was expanded, -1 - variable not found in ENV.
    int smcExpandDmdPath(wxString& strPath);

    static bool IsStartingWithDMD(const char* szPath) { return 0 == strncmp(szPath, "$DMD", sizeof("$DMD")-1); }
    bool smcComparePaths(const char* szPath1, const char* szPath2); // Makes '$DMD' normalization before comparison

    bool cfgWritePathVar(wxConfig* pCfg, const char* szKey);

    bool DmdLock(wxString* pStrErr, bool bTryOnlyOnce = true);
    bool DmdUnlock();

//void GenerateDemoTaskModules();
    friend class CTaskFlowManager;
private:
    void NormalizeTasksRoot();
};

CDynamicTaskNode*  GetNextTask(CDynamicTaskNode* pTaskNode, bool bHasTask = FALSE);

CDataManager* GetDataManager();
CTaskFlowManager* GetFlowManager();

const char* GetResultString(int result);

// Accumulates log text and call CDataManager::Notify() function when SMC is ready
// to process new portion of log text (unless bForceToSend is used).
// Outputs to a log file if set.
// ATTENTION!!! This function should be called only from run task thread.
// or should be properly synchronized.
void AddLogText(const char* szText, bool bForceToSend);

// Adds SMC prefix (TXT_DIAG_CTRLR_LOG_PROMPT) with time stamp (if 'bAddTimeStamp'). 
// Used to log SMC system messages.
// Calls AddLogText() function. So, see comments above.
void LogSMCText(const char* szText, bool bAddTimeStamp, bool bForceToAddNow, bool bAddNewLine);

wxString GetDmdVersion();
wxString NormalizePath(const char* szPath, bool bAddtRailingSeparator = true);

// If maxDigits > 0, then return string would be as if formatted with "%<maxDigits>d".
// "##...##" ('#' maxDigits times) string would be returned if value is representing 
// with more than 'maxDigits' decimal digits
wxString dcGetInt64String(const dcInt64 value, const int maxDigits = 0);

#endif  //  __DC__DATA_MANAGER__H__
