#ifndef __DC_TASK_DEFINITION__H__
#define __DC_TASK_DEFINITION__H__

#ifndef WIN32
#include <pthread.h>    // for multithreading support in Linux
#endif

// Task state for testGUIFrame::m_taskState
enum teTaskState
{
     keIDLE,
     keSTOPPED,
     keUSR_PAUSED,
     keCND_PAUSED,
     keCONTINUE,
     keRUNNING
};

// Definitions for measurement result's mode (testGUIFrame::m_msrResultMode)
enum teMsrmntResult
{
    keCONTINUE_ON_EVERY = 0x0000,
    kePAUSE_ON_FAIL     = 0x0001,
    kePAUSE_ON_PASS     = 0x0002,
    kePAUSE_ON_EVERY    = 0x0003, // == (kePAUSE_ON_FAIL | kePAUSE_ON_PASS)
    keLOOP_ON_FAIL      = 0x0010,
    keLOOP_ON_PASS      = 0x0020,
    keLOOP_ON_EVERY     = 0x0030  // == (keLOOP_ON_FAIL | keLOOP_ON_PASS)
};

struct ITaskLib;

class CTargetDataSMC
{
public:
    CDynamicTaskNode*   m_pDynTaskNode;
//    unsigned int*       m_pPerChannelData;

    CTargetDataSMC(CDynamicTaskNode* pNode) { m_pDynTaskNode = pNode;  /* m_pPerChannelData = NULL; */}
    ~CTargetDataSMC() { ClearPerChannelResults(); }

    void ClearPerChannelResults() { /* if(m_pPerChannelData) free(m_pPerChannelData); */ }
};

class CTask
{
    int                 m_nFailCount;
    bool                m_bEnabled;

public:
    void*               m_handle;
    int                 m_type;
    int                 m_maskSupportedFeatures;

    wxString            m_strName;
    wxString            m_strSerialNum;
    wxString            m_strRevNum;
    wxString            m_strDescription;

    wxArrayString       m_sarrParametersNeed;      // Array of parameters declared as necessary for this task

    ITaskLib*           m_pITaskLib;
    ArrayOfComponents   m_arrpComponents;      // Array of involved components
    ArrayOfTasks        m_arrpDependecyTasks;  // Array of dependent tasks

    // a special task object to reference in special cases
    static CTask*        ms_pInvalidTask;

    // The following members are made static while we are running one task 
    // at the time. When we run multiple tasks simultaneously then each task 
    // would have its own variables. 
    static wxMutex*     m_pMutexRun;
    static wxMutex*     m_pMutexCommitDlg;

    static wxCondition* m_pRunCondition;
    static wxCondition* m_pCommitCondition;

    static teTaskState  m_taskState;
    static teDcState    m_taskCommand;

    teDcCommitResult    m_commitAnswer;
    teDcAnswer          m_userAnswer;
    teDcState           m_msrmntAnswer;
    wxString            m_strUserInput;

    teMsrmntResult      m_msrResultMode;

    // NULL for ordinary tasks, selected targets for multi-target tasks;
    STargetLocation*    m_arrpSelectedTargets;
    int                 m_nSelectedTargets;

    wxArrayString       m_sarrAttrSet;  // An array with { strAttr.Name, strAttr.Value } pairs. 
                                        // I.e Even items are Attr.names. 

    CTask();
    virtual ~CTask();

    // Give bitMask = keTSKTYPE_TYPE_MASK to get 
    // keTSKTYPE_CALIBRATION, keTSKTYPE_DIAGNOSTICS or keTSKTYPE_VERIFICATION.
    // (see dcInterfaceDef.h)
    int GetType() {  return m_type; }
    void GetTypeString(wxString& strType);

    void PreSessionReset(); // Prepares the task before running the task session.
    void ClearSelectedTargets();

    bool IsEnabled() { return m_bEnabled; }
    bool Enable(bool bStatus) { bool oldStatus = m_bEnabled; m_bEnabled = bStatus; return oldStatus; }

    int Run();
    void Pause();
    void Continue();
    void Stop();
    void RepeatMeasurement();
    void SetCommit(teDcCommitResult commit);
    void SetAnswer(teDcAnswer answer);
    void SetTextAnswer(const char* szAnswer);

    teDcState OnReportMsrmntResult(int result, CDynamicTaskNode* pNode);

    // returns:
    //    -1 - circular dependency detected,
    //     0 - does not depend, 
    //     1 - immediately depends, 
    //     2 - derrivatively depends
    int  DependsOn(CTask* pTask); 
    int  AddDependency(CTask* pTask); // returns an index of pTask in m_arrpDependecyTasks (newly added or existing)
    int  RemoveDependency(CTask* pTask); // Only in m_arrpDependecyTasks. No recursion. Ret -1 - not found
                                         // if pTask == NULL, remove all dependencies

    bool InvolvesComponent(const CComponent* pComponent);
    int  InvolvesComponents(const ArrayOfComponents& arrpComponents); // returns first involved component index in arrpComponents or -1 if none
    int  AddComponent(CComponent* pComponent); // if pComponent==NULL, remove all components
    int  RemoveComponent(CComponent* pComponent);

    void SetSupportedFeatures(int level) { m_maskSupportedFeatures = level; }
    int  GetSupportedFeature(int mask) { return (m_maskSupportedFeatures & mask); }

    int GetResult(CDynamicTaskNode* pTaskNode);

    STargetLocation* FindTarget(int idModule, int idSlot);

    void AssignAttribute(const char* szAtrName, const char* szValue);

    bool AddDeclaredParameter(const char* szFullParameterPath);

    // Returns true if all declared parameters present or false if not.
    // In case of false sarrMissingParams is filled with nissing parameters
    bool CheckParametersReadiness(wxArrayString& sarrMissingParams);
    bool AddDeclaredParamsToRoot(CParameterNode* pRootNode);
    bool RemoveDeclaredParamsFromRoot(CParameterNode* pRootNode);
};


#endif  //  __DC_TASK_DEFINITION__H__

