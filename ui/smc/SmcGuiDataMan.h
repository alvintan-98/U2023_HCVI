#pragma once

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

#include <UTL_UDSTaskDescription.h>
#include <wx/hashmap.h>
#include <wx/arrstr.h>
#include <wx/dynarray.h>
#include <wx/treebase.h>
#include <treelistctrl.h>
#include <wx/checkbox.h>

//#define _SMC_DEBUG
#define _DBG_VERIFY_TASK_TO_TREE_CONNECTION_SAFETY

class SmcSignalManager;
class SmcHwCfgTreeCtrl;
class SmcLoadbrdTreeCtrl;
class SmcTasksChoiceTreeCtrl;
class SmcUtilitiesChoiceTreeCtrl;
class SmcTasksSessionTreeCtrl;
class SmcTaskDef;
class SmcInventoryEntry;
class SmcArrayAttrNamePtrs;

WX_DEFINE_ARRAY_PTR(SmcTaskDef*, SmcArrayTaskDefs);
WX_DEFINE_ARRAY_PTR(const SmcTaskDef*, SmcArrayConstTaskDefs);

namespace SMC
{
    extern wxTreeItemId smcEmptyTreeId; // This ID should always stay uninitialized

    enum teCmdSource
    {
        SessionTree           = 0x0001,
        TaskSelectionTree     = 0x0002,
        UtilitySelectionTree  = 0x0004,
        TempLock              = 0x0080,
        AnySource             = 0x0087
    };

    enum teTestStatus
    {
        Passed             =  0,    // = 0x0000
        ExpCal             =  1,    // = 0x0001
        Failed             =  2,    // = 0x0002
        ExpFailed          =  3,    // = 0x0003 = SMC::ExpCal | SMC::Failed
        Aborted            =  4,    // = 0x0004
        ExpAborted         =  5,    // = 0x0005 = SMC::ExpCal | SMC::Aborted
        Running            =  6,    // = This will never be combined with any other
        NotRun             =  7,    // = NotRun is never going to appear where check marks are used
    };

    enum tePredefAttr
    {
        keMaskAttr_Calibration      = 0x0001,
        keMaskAttr_Verification     = 0x0002,
        keMaskAttr_Checker          = 0x0004,
        keMaskAttr_Utility          = 0x0008,
        keMaskAttr_TypeMask         = 0x000F, // = keMaskAttr_Calibration | keMaskAttr_Verification | keMaskAttr_Checker | keMaskAttr_Utility
        keMaskAttr_Mandatory        = 0x0010,
        keMaskAttr_Engineering      = 0x0020,
        keMaskAttr_Factory          = 0x0040,
        keMaskAttr_Characterization = 0x0080,
        keMaskAttr_Tool             = 0x0100,
        keMaskAtrr_Tophat           = 0x0200,
        keMaskAtrr_TophatNoDisplay  = 0x0400,
        keMaskAtrr_Connect_ck       = 0x0800,
        keMaskAttr_AllPredefined    = 0x1FFF
    };

    extern const SmcInventoryEntry* UTILITY_FAKE_PTR;  // == 0x0001;
}


#define SQCR_EMULATION 0

class SmcLoadboardType
{
public:
    SmcLoadboardType(const char* szName) : m_strName(szName), m_actRefCnt(0), m_bIsSelected(false) {}
    virtual ~SmcLoadboardType() {}

    void SetName(const char* szName) {  m_strName = szName; }
    const char* GetName() const {  return m_strName.c_str(); }
    const char* GetNiceName() const;

    wxTreeItemId GetTreeItemId() const {  return m_idTreeItem; }
    void SetTreeItemId(const wxTreeItemId& treeItemId) {  m_idTreeItem = treeItemId; }

    void Select(bool bSelect);
    bool IsSelected() const;

    int GetStatus() const { return 0; }

    void Activate();
    void Desactivate(bool bUnconditionally = false);
    bool IsActive() const  {   return (m_actRefCnt > 0);  }


protected:
    wxString            m_strName;
    wxTreeItemId        m_idTreeItem;

    unsigned int        m_actRefCnt;  // Load board is active (appears in list) when m_actRefCnt > 0

    bool                m_bIsSelected;
};

WX_DEFINE_ARRAY_PTR(SmcLoadboardType*, SmcArrayLoadbrdTypes);



class SmcInstrType
{
public:
    SmcInstrType(const char* szName);
    virtual ~SmcInstrType() {   m_arrLoadboardRefs.Clear();  }

    void SetName(const char* szName) {  m_strName = (szName    ?   szName : ""); };
    const char* GetName() const { return m_strName.c_str(); }
    const char* GetNiceName() const;

    void Select(); //bool bForce = false);
    void Unselect(bool bUnconditionally = false);

    bool IsSelected() const  {   return (m_selRefCnt > 0);  }

    // Return ref count of added loadboard or -1 if loadboard not found
    int AddLoadboard(SmcLoadboardType* pLoadboard);
    int AddLoadboard(const size_t ndxLoadboard);

    // Return true if loadboard was really removed (as ref count reached 0)
#ifdef UNUSED_SMC_CODE
    bool RemoveLoadboard(SmcLoadboardType* pLoadboard);
#endif // UNUSED_SMC_CODE
#ifdef UNUSED_SMC_CODE
    bool RemoveLoadboard(const size_t ndxLoadboard);
#endif // UNUSED_SMC_CODE

    void SelectAllLoadboards() const;

    bool HasTargetTasks() const;

    bool GetCalConditionReady() const  {   return m_bCalConditionReady;  }
    void CheckCalCondition(); //int ndxLoadboard = -1); // Checks for all loadboards if -1

    void InitLoadboardCounter();

#ifdef UNUSED_SMC_CODE
    void debugDumpRelatedLoadboards() const;
#endif // UNUSED_SMC_CODE
protected:
    wxString                m_strName;          // full factory name, like "LTXC_PHX_XXX"
    wxString                m_strLocalName;     // shorter name, like "PHX_XXX"
    unsigned int            m_selRefCnt;

    // Array of ref counts for each loadboard. 
    // (Items correspond to entries in SmcGuiDataManager::m_arrLoadboardTypes)
    wxArrayInt              m_arrLoadboardRefs;
    bool                    m_bCalConditionReady; // for PM user. True if all loadboards for calibration tasks are selected
};


class SmcInventoryEntry
{
public:
	enum EState
	{
		ST_NONE			= 0,
		ST_EXP_CAL		= 0x01,
		ST_FAIL			= 0x02,
		ST_SOME_PINS	= 0x04,
		ST_SOME_SLOTS	= 0x08,
		ST_CHK			= 0x10,

		STATES_MAX 		= (ST_CHK | ST_SOME_SLOTS | ST_SOME_PINS | ST_FAIL| ST_EXP_CAL) + 1,

		ST_PURE		    =  ST_SOME_SLOTS | ST_SOME_PINS | ST_FAIL| ST_EXP_CAL
	};

#ifdef UNUSED_SMC_CODE
    SmcInventoryEntry();
#endif // UNUSED_SMC_CODE
    SmcInventoryEntry(const int cage, const int slot, SmcInstrType* pInstrType = NULL,
                      const char* szPartNmb = "", const char* szSerNmb = "");

    virtual ~SmcInventoryEntry();

    // Gets...
    const int      GetCage()       const {  return m_idCage;  }
    const int      GetSlot()       const {  return m_idSlot;  }
    SmcInstrType*  GetInstrument() const {  return m_pInstrType;  }
    const char*    GetPartNmb()    const {  return m_strPartNmb.c_str();  };
    const char*    GetSerialNmb()  const {  return m_strSerNmb.c_str();  };
    wxTreeItemId   GetTreeItemId() const {  return m_idTreeItem; }
    int            GetCheckState() const;

    // Sets...
    void SetCage(const int idCage)             {  m_idCage = idCage;  }
    void SetSlot(const int idSlot)             {  m_idSlot = idSlot;  }
    void SetInstrument(SmcInstrType* pInstr)   {  m_pInstrType = pInstr;  }
    void SetPartNmb(const char*    szPartNmb)  {  m_strPartNmb = szPartNmb;  }
    void SetSerialNmb(const char* szSerNmb)    {  m_strSerNmb = szSerNmb;  }
    void SetTreeItemId(const wxTreeItemId& treeItemId);
    void SetCheckState(const int chkState);

    bool Select(bool bSelect);

    bool IsSlot() const {  return m_idSlot >= 0; }

    // returns mask of diffs for slot (0x01), cage (0x02), instr (0x04), part# (0x08), Ser# (0x10). 0 if same
    unsigned int HasSame(const int cage, const int slot, SmcInstrType* pInstrType,
                         const char* szPartNmb, const char* szSerNmb) const;

    bool operator==(const SmcInventoryEntry& other) const;

	EState InitInvState();

	EState GetInvState() const {return m_state;};

	void SetInvState(EState state) {m_state = state;};

	EState AddInvState(EState state) {return m_state = EState(m_state | state);};

	EState RemoveInvState(EState state) {return m_state = EState(m_state & ~state);};
	
protected:
    int                    m_idCage;
    int                    m_idSlot;
    SmcInstrType*          m_pInstrType;

    wxString               m_strPartNmb;
    wxString               m_strSerNmb;

    wxTreeItemId           m_idTreeItem;

	EState m_state;
};



WX_DEFINE_ARRAY_PTR(SmcInventoryEntry*, SmcArraySlotEntries);
WX_DEFINE_ARRAY_PTR(SmcInstrType*, SmcArrayInstrTypes);

class SmcSlotResults
{
public:
    SmcSlotResults(const SmcInventoryEntry* pSlot = NULL) : m_pSlot(pSlot) {}

    SmcSlotResults(const SmcInventoryEntry* pSlot = NULL,
                   const char* szPassedPins = "",
                   const char* szFailedPins = "",
                   time_t time = 0)
       : m_pSlot(pSlot)
       , m_strPassedPins(szPassedPins)
       , m_strFailedPins(szFailedPins)
       , m_time(time)
    {}

    SmcSlotResults(const SmcSlotResults& other) 
       : m_pSlot(other.m_pSlot)
       , m_strPassedPins(other.m_strPassedPins)
       , m_strFailedPins(other.m_strFailedPins)
       , m_time(other.m_time)
    {}

    virtual ~SmcSlotResults() {}

    const char* GetPassedPins() const {  return m_strPassedPins.c_str(); }
    const char* GetFailedPins() const {  return m_strFailedPins.c_str(); }
    time_t GetTime() const  {   return m_time;  }
    const SmcInventoryEntry* GetSlot() const {  return m_pSlot; }

    void SetPassedPins(const char* szPinsCompact) {   m_strPassedPins = szPinsCompact; }
    void SetFailedPins(const char* szPinsCompact) {   m_strFailedPins = szPinsCompact; }
    void SetTime(const time_t time) {  m_time = time;  }
    void SetSlot(SmcInventoryEntry* pSlot)  {  m_pSlot = pSlot;  }

#ifdef UNUSED_SMC_CODE
    void SetData(const SmcSlotResults& other);
#endif // UNUSED_SMC_CODE

    int  GetGeneralResult() const;  // Returns IMGID_PASSED, IMGID_FAILED, IMGID_ABORTED or IMGID_NOT_RUN
    
protected:
    const SmcInventoryEntry*  m_pSlot;            // NULL for utility (and THCTL?)
    wxString                  m_strPassedPins;
    wxString                  m_strFailedPins;
    time_t                    m_time;
};


WX_DEFINE_ARRAY_PTR(SmcSlotResults*, SmcArrayOfSlotResults);


class SmcLoopResult
{
public:
    SmcLoopResult() {  Clear(); }
#ifdef UNUSED_SMC_CODE
    SmcLoopResult(const SmcArrayOfSlotResults& arrpSlotResults, int status, const timeval& duration);
#endif // UNUSED_SMC_CODE
    virtual ~SmcLoopResult() {  Clear();  }

    void Clear();
    void AddSlots(const SmcArrayOfSlotResults& arrpSlotResults, int status, const timeval& duration);

    SmcSlotResults* GetResult(const SmcInventoryEntry* pSlot) const;
    bool GetGeneralResult(const SmcInventoryEntry* pSlot, int& result)  const;
    int GetGeneralResult()  const;
    int GetOverallStatus()  const {  return m_overallStatus;  }
    int GetFailedsCount(const SmcInventoryEntry* pSlot = NULL, bool bPerSlot = true) const;
    time_t GetLastRunTime() const;
    timeval GetDuration() const  {  return m_timeDuration;  }

protected:
    int                     m_overallStatus;
    timeval                 m_timeDuration;   // The time it took for the task to run for this loop
    SmcArrayOfSlotResults   m_arrpSlotResults;
};


WX_DEFINE_ARRAY_PTR(SmcLoopResult*, SmcArrayOfLoopResults);


class SmcSessionTestResults
{
public:
    SmcSessionTestResults() 
        : m_currLoopBase(0)
        , m_nFailedLoopCount(0)
        , m_nAbortedsCount(0)
        , m_bHasLastLoopAborted(false)
        , m_bResetState(false)
        , m_pLoadboardUsed(NULL)
	    , m_nExecNum(0)        {  ClearResults(true); }

    virtual ~SmcSessionTestResults()  {  ClearResults(true); }

    void ClearResults(bool bAll);
    void SetResetState(bool bOn) {    m_bResetState = bOn;   }
    bool IsInResetState() const  {   return m_bResetState;   }
    bool IsEmpty() const {   return m_arrpLoopsResults.IsEmpty();  }
    void AddResult(const SmcArrayOfSlotResults& arrpSlotResults, int status, const timeval& duration,
                   const int realLoopNumber);
    SmcSlotResults* GetResult(const SmcInventoryEntry* pSlot, const int realLoopNumber) const;
    size_t GetSavedLoopDataBase() const  {  return m_currLoopBase;  }

    int GetGeneralResult(const SmcInventoryEntry* pSlot = NULL) const;
    int GetGeneralResult(const int loop = -1) const;

    time_t GetLastRunTime() const;

    timeval GetLastDuration() const; //  {   return m_timeLastDuration;   }
    timeval GetLoopDuration(const int loop = -1) const;

    size_t GetLoopResultsCount() const { return  m_arrpLoopsResults.GetCount();}

    int GetFailedsCount(const SmcInventoryEntry* pSlot = NULL, const int loop = -1, bool bPerSlot = true) const;
    size_t GetAbortedsCount() const  {  return m_nAbortedsCount;  }

    size_t GetAllTestedSots(SmcArraySlotEntries& arrpSlots) const;

#ifdef UNUSED_SMC_CODE
    void RollbackLastLoop(bool bDeleteLastLoop = true);
#endif // UNUSED_SMC_CODE

    void SetLastLoadboardUsed(const SmcLoadboardType* pLoadboardUsed) {   m_pLoadboardUsed = pLoadboardUsed; }
    const SmcLoadboardType* GetLastLoadboardUsed() const  {   return m_pLoadboardUsed;  }

    SmcLoopResult* GetLoopResult(size_t realLoopNmb) const;

	size_t GetExecNum() const {return m_nExecNum;} ;

protected:
    int GetSlotDataIndex(const SmcInventoryEntry* pSlot) const;
    int AddSlotDataIndex(const SmcInventoryEntry* pSlot);

protected:
    size_t                  m_currLoopBase;     // The number of loop below which test results were lost.
                                                // I.e. real loop number of m_arrpLoopsResults[N] is 'm_currLoopBase + N'
    SmcArrayOfLoopResults   m_arrpLoopsResults;

    // The fallowing 2 arrays serve to keep the real number of per-slot failed loops when loops are truncated
    // (not using map to save the space)
    SmcArraySlotEntries     m_arrSlotsToFindNdx; // These array will be served to find indexes for the values
                                                 // in the next array 
    wxArrayInt              m_arrSlotsFailed;    // Total number of fails for all loops for corresponding slot (see last array)
                                                 // m_arrSlotsToFindNdx.GetCount() always == m_arrSlotsFailed.GetCount().
    size_t                  m_nFailedLoopCount;  // Total number of loops when at least one slot failed
    size_t                  m_nAbortedsCount;
    timeval                 m_totalDuration;

    bool                    m_bHasLastLoopAborted;  // For rollback 'm_nAbortedsCount' value for the last loop
    bool                    m_bResetState;       // Results of a task is turning to reset state when started the execution of a set of tasks
                                                 // This flag is cleared as soon as new result is arrived or task got unselected.

    const SmcLoadboardType* m_pLoadboardUsed;    // Loadboard used for last run

    size_t                  m_nExecNum;
};

class SmcSlotEmptyPinSetDetector
{
public:
    SmcSlotEmptyPinSetDetector();
    virtual ~SmcSlotEmptyPinSetDetector();

    static SmcSlotEmptyPinSetDetector* GetInstance() {  return ms_pThis; }

    // clears reported 'bad slots list'
    void Reset();

    // adds 'idSlot' to the 'bad slots list'. Returns total number of 'bad slots'
    int ReportEmptySlot(int idSlot);

    // Checks if there are 'bad slots' detected. 
    // If yes sends a message to a GUI to display the message
    // Returns true if there were 'bad slots' to report
    virtual bool Check();

    // constructs and returns error message string
    wxString GetReport();

protected:
    // The 'bad slots list'
    wxArrayInt                             m_arrBadSlots;
    static SmcSlotEmptyPinSetDetector*     ms_pThis;
};

WX_DEFINE_ARRAY_PTR(wxTreeItemId*, SmcArrayOfTreeItemIds);

// Forward declarations
struct SmcAttrFilterRecord;
class SmcArrayAttrRecordsPtrs;

class SmcTaskDef
{
public:
    enum teSelStatus
    {
        NotSelected    = 0,
        MixedSelection = 1,    //  - only bit 1 set == contains selection
        Selected       = 3,    //  - bit 2 is set too == full selection
        Disabled       = 4,    //  - bit 3
        FilteredOut    = 8     //  - bit 4. Such tasks are not shown even if proper instrument type is selected
    };

    enum teTaskType
    {
        NotSet        = 0,
        Calibration   = SMC::keMaskAttr_Calibration,
        Verification  = SMC::keMaskAttr_Verification,
        Checker       = SMC::keMaskAttr_Checker,
        Utility       = SMC::keMaskAttr_Utility
    };

    enum teMaskDisableTypes
    {
        Fully_Enabled     = 0x0000,
        UDS_Task_Disabled = 0x0001,
        Filtered_By_Attr  = 0x0002,
        Hidden_For_Role   = 0x0004,
        Factory_Mode_Hide = 0x0008,
        Charact_Mode_Hide = 0x0010,
        Tools_Mode_Hide   = 0x0020,
        TopHat_Task_Hide  = 0x0040,
        All_Disable_Types = 0x00FF
    };

    enum teTailorBoardType
    {
      No_tb,
      Tophat_tb,
    };
#ifdef UNUSED_SMC_CODE
    SmcTaskDef();
#endif // UNUSED_SMC_CODE
    SmcTaskDef(UDS::UTL_UDSTaskDesc*  pTaskDef, int ndx, teTailorBoardType typeTB);

    virtual ~SmcTaskDef();

    SmcTaskDef* GetParent() const {   return m_pParent;  }
    const char* GetExtName() const      {   return m_strExtName.c_str();  }
    void SetExtName(const char* szName) {   m_strExtName = szName;        }
    const char* GetIntName() const      {   return m_strIntName.c_str();  }
    void SetIntName(const char* szName) {   m_strIntName = szName;        }

    const char* GetHwTypeString() const;
    const char* GetLoadboardsString(bool bFromSession, bool bOfSelectedTasksOnly, bool bOnlySelectedLoadboards = true) const;
    const char* GetSelectedSlotsString() const;

    bool IsInitialized() const  {   return m_bIsInitialized;  }
    void MarkInitialized() {   m_bIsInitialized = true;  }
    int  GetLastRunGeneralStatus() const;
    void SetLastRunGeneralStatus(int status);
    int  GetGeneralPdbStatus(bool bOnlySelectedSlots, bool bOnlySelectedTasks = false) const;
    int  GetSelectionState() const;

    // faster version of GetSelectionState() for groups if we just want to know 
    // if it has at least one valid subtask selected
    // ATTENTION! Use carefully. Make sure there is a match between 'm_selected' and 'm_idItem'
    // at the calling point!
    bool IsSelected() const {   return GetTaskSessionTreeId().IsOk();  }

    void SelectUnconditional(bool bSelect);
    bool Select(bool bSelect, bool bForseMandatoryToo = false);
    // Select (add or remove) only utility subtasks if 'bUtilities' is true, and only CCV tasks if 'false'
    bool SelectSeparate(bool bSelect, bool bUtilities, bool bForseMandatoryToo = false);

    // Unselect mandatory tasks for a group if no regular task is selected
    bool UnselectMandatoryTasksIfNoOthersSelected();

    void UpdateMandatoryTasksSelection(); //bool bAllowSelectionOfOnlyMandTasks = true);
    static int EnsureMandatoryCompleteness(SmcArrayTaskDefs& arrpLeafTasks); // Adds mandatory tasks if necessary
    static int EnsureMandatoryCompleteness(wxArrayInt& arrTaskUdsIDs); // Adds mandatory tasks if necessary

    // part:  0 - return all mandatory tasks
    //        1 - return all mandatory tasks which are to be executing after pTask
    //       -1 - return all mandatory tasks which are to be executing before pTask
    size_t GetMandatoriesForTask(SmcArrayTaskDefs& arrpMandTasks, const int part = 0) const;
protected:
    size_t GetMandatoriesForTask(SmcArrayTaskDefs& arrpMandTasks, const SmcTaskDef* pSubTask, const int part) const;
public:

    bool IsGroup() const {   return m_bIsGroup;   }

    // For group-type SmcTaskDef retuns the combination bit mask of SMC::tePredefAttr values describing contents for the group
    // For non group SmcTaskDef returns the sigle SMC::tePredefAttr bit corresponding the type of the task
    unsigned int GetGroupTypeByContents(bool bSelectedTasksOnly) const;
    bool IsManualSelectionAllowed(bool bUnselection) const;  // Returns true if role or other permissions allow user selecting/deselecting this task/group to/from setup list
    static bool IsManualSelectionAllowed(const SmcArrayConstTaskDefs& arrpTasks, bool bUnselection);  // version for selected set of tasks
    bool AllSelectedNonMandSubTasksAreIncluded(const SmcArrayConstTaskDefs& arrpTasksToLookAmong) const;
    void DeclareGroup(bool bIsGroup = true) {   m_bIsGroup = bIsGroup;  }
    bool IsRoot()  const  {  return (m_pParent == NULL);  }
    bool IsUtility() const;
    bool IsMandatory() const;
    bool NoMandatoryRestriction() const; // returns true if not madatory, or mandatory but no non-mandatory tasks are checked in the group;
    bool HasNonMandatorySubTasksChecked() const;
    bool HasNonMandatorySubTasksWithHwSelected() const;
    bool HasValidNonMandatorySubTasks() const;
    SmcTaskDef::teTaskType GetTaskType() const;
    const char* GetTaskTypeStr() const;
    bool IsValid(wxString* pStrReasonIfNot = NULL) const;
    bool IsHwSelected() const; // Returns true if at least one of task-related board+loadboard pair is selected 
    bool IsInstrumentSelected() const; // Returns true if at least one of task-related board is selected 
    bool IsLoadboardSelected() const; // Returns true if at least one of task-related loadboard is selected.
    bool WorksForInstrument(const SmcInstrType* pInstrument) const;
    bool WorksForLoadboard(const SmcLoadboardType* pLoadboard) const;
#ifdef UNUSED_SMC_CODE
    bool HasAttribute(const char* szAttributteName) const;
#endif // UNUSED_SMC_CODE
#ifdef UNUSED_SMC_CODE
    bool HasAttribute(const int ndx) const;
#endif // UNUSED_SMC_CODE
    bool ApplyFilter(const SmcAttrFilterRecord** pFilterRecordBuffer) const;
    void SetDisableState(SmcTaskDef::teMaskDisableTypes maskStateType, bool bDisable);
    bool IsBreakOnTaskSet() const;
    int  GetNumberOfSubTasksWithBreakEnabled(bool bSelectedTasksOnly = false) const;  // 0 - not set, positive - set for all sub-tasks (for a group), negative - number of (not all) subtasks set
    void SetBreakOnTask(bool bOn, bool bSelectedTasksOnly = false);
    void ResetBreakOnTaskFlag()   {  SetBreakOnTask(false, false);  }
    void EndOfShmemReady();

    // Add to 'arrpHwTypes' all types of all calibration subtasks
    size_t AddCalInvolvedInstruments(SmcArrayInstrTypes& arrpHwTypes) const;
    size_t AdjustCalTasksSelection(const SmcArrayInstrTypes& arrpHwTypes, bool bSelect); // Make all calibration subtasks to have 'bSelect' state
    bool CheckCalTasksLoadboardsState(const SmcArrayLoadbrdTypes& arrpLoadboardsToCheck, const SmcInstrType* pInstrument) const;
    
    void UpdateTaskValidityFlag(); // << Only updates SmcTaskDef::m_maskDisables. No signal sent (excep unselection)

    size_t ApplyFind(const char* szWildcard, SmcArrayConstTaskDefs& arrpFoundOkTasks, 
                     bool bUseInternalNames, bool bMatchCase = true, 
                     bool bIncludeGrpName = true, SMC::teCmdSource source = SMC::AnySource) const;

    SmcTaskDef* GetFirstSelectedExecTask();
    SmcTaskDef* GetLastSelectedExecTask();
    size_t GetSelectedTasksIndexes(wxArrayInt& arrNdxSelecteds) const;
    size_t GetSelectedTasksNotInitialized(wxArrayInt& arrNdxSelecteds) const;
    size_t GetAllLeafTasks(SmcArrayConstTaskDefs& arrpTasks, bool bCheckValidity = true) const;
    size_t GetAllLeafTasksNdxs(wxArrayInt& arrTasksNdxs, bool bCheckValidity = true) const;
    size_t GetAllLeafTasksWithSelectedInstrument(SmcArrayConstTaskDefs& arrpTasks) const;

    const SmcArrayInstrTypes& GetHwTypes() const {  return m_arrTargetInstType; }
    size_t CollectHwTypes(SmcArrayInstrTypes& arrHwTypes) const;
    size_t GetSelectedSlots(SmcArraySlotEntries& srrpSlots) const;
    size_t GetAllSlots(SmcArraySlotEntries& srrpSlots) const;

    const SmcArrayLoadbrdTypes& GetLoadboardTypes() const {  return m_arrLoadboardType; }
    size_t CollectLoadboardTypes(SmcArrayLoadbrdTypes& arrLoadboardTypes, bool bLastUsedOnly, 
                                 bool bOfSelectedTasksOnly, bool bOnlySelectedLoadboards = true) const;

    //=== ATTENTION! Shared Memory lock is implied before calling GetParentName() or SaveSetupList() ===
    const char* GetParentName() const {  return (m_pTaskDef  ?  m_pTaskDef->GetParent()  :  NULL); }
    size_t SaveSetupList(UDS::UTL_UDSGlobalTaskList* pGlobalTaskList) const;

    void AddSubTask(SmcTaskDef* pSubTask);
    void AdjustSubTasksOrder();
    void GetMaxNumberOfSubTasks(int& maxSubTasks) const;
    int  GetUDSTaskIndex() const  {  return m_ndxUDSTaskDef; }
    int  GetFinalOrderIndex() const  {  return m_ndxFinalOrder; }
    size_t GetHierarchyLevel() const;

    bool InitAttributes();
    bool ApplyAttributeExceptionsRule(unsigned int* pAttrMask);
    bool InitCalibrationInfo();
    void InitLoadboards();
    //========= ...end of Shared Memory lock requirement==========

    void InitInstruments(const SmcArrayInstrTypes& arrpInstruments,const SmcArrayInstrTypes& arrpInstrNameTag);

    // Returns:
    //  0 - ok
    //  1 - warning(s)
    // -1 - at least 1 error
    int CheckMandatoryAttributes() const; //wxString& strErr, unsigned int nIndents = 0) const;

    size_t GetLocalMandatoryTasks(SmcArrayTaskDefs& arrpMandatoryTasks) const; // Get mandatory tasks of group. Returns 0 for end-leaf tasks
    void GetRidOfEmptySubGroups();
    void InitFinalOrderIndexes(SmcTaskDef** pTaskBuffer);

    // Instrument Task Choice tree related functions
    int UpdateInTaskChoiceTreeCtrl(SmcTasksChoiceTreeCtrl* pTreeCtrl, SmcArrayOfTreeItemIds& arrpLeftIds);

    bool ValidForShowingInTaskChoiceTree() const;
    wxTreeItemId AddToTaskChoiceTree(SmcTasksChoiceTreeCtrl* pTreeCtrl, SmcArrayOfTreeItemIds& arrpLeftIds);
    void DeleteFromChoiceTree(SmcTasksChoiceTreeCtrl* pTreeCtrl, bool bSkipMandatoryCheck = false);
    void DetachFromChoiceTree()   {   m_idItemCandidate = SMC::smcEmptyTreeId;  }
    wxTreeItemId GetTaskChoiceTreeId() const {  return m_idItemCandidate;  }

    void UpdateDataInTaskChoiceTree(SmcTasksChoiceTreeCtrl* pTreeCtrl, bool bUpdateChildren = false) const;

    // System Utilities Choice tree related functions
    int UpdateInUtilityChoiceTreeCtrl(SmcUtilitiesChoiceTreeCtrl* pTreeCtrl, SmcArrayOfTreeItemIds& arrpLeftIds);

    wxTreeItemId AddToUtilityChoiceTree(SmcUtilitiesChoiceTreeCtrl* pTreeCtrl, SmcArrayOfTreeItemIds& arrpLeftIds);
    void DeleteFromUtlChoiceTree(SmcUtilitiesChoiceTreeCtrl* pTreeCtrl);
    void DetachFromUtlChoiceTree()   {   m_idItemUtlCandidate = SMC::smcEmptyTreeId;  }
    wxTreeItemId GetUtilityChoiceTreeId() const {  return m_idItemUtlCandidate;  }


    // Task Session (main) tree related functions
    int UpdateInTaskSessionTreeCtrl(SmcTasksSessionTreeCtrl* pTreeCtrl, 
                                    SmcArrayOfTreeItemIds& arrpLeftIds,
                                    const bool bUsePdb = NULL);

    wxTreeItemId AddToTaskSessionTree(SmcTasksSessionTreeCtrl* pTreeCtrl, SmcArrayOfTreeItemIds& arrpLeftIds, const bool* bUsePdb = NULL);
    void DeleteFromSessionTree(SmcTasksSessionTreeCtrl* pTreeCtrl);
    void DetachFromSessionTree()   {   m_idItem = SMC::smcEmptyTreeId;  }
    wxTreeItemId GetTaskSessionTreeId() const {  return m_idItem;  }

    void UpdateDataInTaskSessionTree(SmcTasksSessionTreeCtrl* pTreeCtrl, const bool* pbUsePdb = NULL) const;

    wxString GetSummaryCVSrow(SmcTasksSessionTreeCtrl* pTreeCtrl) const;
    wxString GetSummaryXMLrow(SmcTasksSessionTreeCtrl* pTreeCtrl) const;
    size_t   GetSummaryRow(wxArrayPtrVoid& arrpSarrColumns, SmcTasksSessionTreeCtrl* pTreeCtrl) const;


    // Test results support
    //======================================================

    // === Session Run Results ===
    void SetLastLoadboardUsed(const SmcLoadboardType* pLoadboardUsed) {  m_SessionCallResults.SetLastLoadboardUsed(pLoadboardUsed); }
    const SmcLoadboardType* GetLastLoadboardUsed() const  {   return m_SessionCallResults.GetLastLoadboardUsed();  }

    // Clear all session test results (if any) got from last run
    // Setting 'bStrongReset' to true (has effect only if 'bAll' is true) will force showing 
    // no data in task session tree spreadsheet
    void ResetTestResults(bool bAll, bool bStrongReset);

    // Get last run test result for particullar slot/loop
    SmcSlotResults* GetTestResult(SmcInventoryEntry* pSlot, int loopNumber = 0) const;
    // Add new test result
#ifdef UNUSED_SMC_CODE
    void SetSlotTestResult(unsigned int loop, const SmcInventoryEntry* pSlot, const time_t& time, 
                       const char* szPassedPins, const char* szFailedPins);
#endif // UNUSED_SMC_CODE
    void AddTestResult(const SmcArrayOfSlotResults& arrpSlotResults, int status, const timeval& duration, int realLoopNmb);

    // Returns all slots which task (or any subtask) have tested results set during last (or current) session
    size_t GetAllTestedSots(SmcArraySlotEntries& arrpSlots, bool bsort = true) const;

    size_t GetTestedLoopsCount(int& loopBase) const;

    // Returns number of selected in session tasks, which has already run (including number of loops)
    // For groups - summary of above
    size_t GetNumberOfSessionRuns(bool bUsePdb) const;

    // if pSlot != NULL returns total number of runs when this task has failed for slot
    // if pSlot = NULL  if 'bPerSlot' is 'true' returns total number of slots failed for all runs (loops) of this task
    //                  if 'bPerSlot' is 'false' returns total number of runs (llops) when at least one slot has failed
    // For groups - summary of above
    size_t GetNumberOfSessionFaileds(const SmcInventoryEntry* pSlot = NULL, const int loop = -1, bool bPerSlot = true) const;

    size_t GetNumberOfSessionAborteds() const;

    // Allows to find out if group had aborted tasks for particullar loop
    // (if loop results has been discarded returns false)
    int GetAbortedTasksCount(const unsigned int loop) const;

    const time_t GetSessionLastRunTime() const;

    bool HasAlreadyRun() const;
    bool HasDataResetState() const {  return m_SessionCallResults.IsInResetState();  }
    timeval GetLastDuration() const;
    timeval GetLoopDuration(const int loop = -1) const;

    // === PDB Results ===

    // Update PDB results
    void UpdatePdbResults();

    // Get last test results from pesistent database
    SmcSlotResults* GetPdbTestResult(const SmcInventoryEntry* pSlot) const;

    size_t GetNumberOfPdbFaileds(const SmcInventoryEntry* pSlot = NULL, bool bPerSlot = true, bool bOfSelectedHwOnly = false) const;

    // In general expected to take much less exec time than GetNumberOfPdbFaileds()
    bool HasFailsInPdb(const SmcInventoryEntry* pSlot = NULL, bool bOfSelectedHwOnly = false) const;

    time_t GetPdbLastRunTime(bool bOfSelectedInstrOnly) const;

    // The following functions return a bit mask of teImages values, or -1 if slot/loop is not found
    int GetGeneralResult(const SmcInventoryEntry* pSlot = NULL, int idLoop = -1) const;

    // If 'pSlot' = NULL and 'bIncludeUtilities' = false would count only non-utility sub-tasks
    int GetGeneralPdbResult(const SmcInventoryEntry* pSlot = NULL, bool bIncludeUtilities = false, 
                            bool bOnlySelectedSlots = false, bool bOnlySelectedTasks = false) const;

    // Get 'Wise' data (i.e. data of last run if available, or from PDB if not
    size_t GetWiseNumberOfSessionRuns() const;
    size_t GetWiseNumberOfFaileds(const SmcInventoryEntry* pSlot = NULL, bool bPerSlot = true) const;
    time_t GetWiseLastRunTime() const;
    int    GetWiseSessionTreeImage() const;

    bool HasExpiredCalibration(const SmcInventoryEntry* pSlot = NULL, bool bOfSelectedInstrOnly = false) const;

    // Usable for groups. Returns true if it has at least one subtask of 'typeAttrValue' down by hierarchy
    // 'typeAttrValue' can be combination of SMC::tePredefAttr. If combined 'or' logic is applied.
    bool HasTaskOfParticullarType(const int typeAttrValue, bool bLookAmongSelectedTasksOnly = false) const; 

protected:
    // Set test result from persistent data base
    void SetPdbTestResult(const SmcInventoryEntry* pSlot, const time_t& time, 
                       const char* szPassedPins, const char* szFailedPins);

public:
    // Clear persistent results
    void ClearPdbResults();

    void OnEndOfTask(time_t taskStart, int status, const timeval* pTaskStartTime, int relLoopNmb, 
					 wxArrayInt& arrCages);

	SmcSlotResults* GetSlotResult(SmcInventoryEntry* pSlot, time_t taskStart, time_t tm, std::string &strPassedPins, std::string &strFailedPins);

#ifdef _SMC_DEBUG
    int m_dbgOrder;
#endif

protected:
    teTailorBoardType         m_typeTB;
    SmcTaskDef*             m_pParent;
    UDS::UTL_UDSTaskDesc*   m_pTaskDef;  // This is a point in a shared memory. Consider locking it before use.
    int                     m_ndxUDSTaskDef; // An index of this task in a Global Task List in the shared memory
    int                     m_ndxFinalOrder; // An order of a task after constructing the final hierarchy (an order in which tasks would run if 'run all'

    unsigned int*           m_pAttrMask;

    SmcArrayInstrTypes      m_arrTargetInstType;  // Empty for utility tasks
    SmcArrayInstrTypes      m_arrInstrNameTag;
    SmcArrayLoadbrdTypes    m_arrLoadboardType;   // never empty, evem for loadboard-independent tasks
    int /*?*/               m_calPeriod;

    bool                    m_bIsGroup;
    SmcArrayTaskDefs        m_arrpSubTask;

    // Test results info
    SmcSessionTestResults   m_SessionCallResults;
    SmcArrayOfSlotResults   m_arrPdbResults;
    unsigned int            m_calExpirationHours;

    wxTreeItemId            m_idItem;               // id in the main (tasks running) window
    wxTreeItemId            m_idItemCandidate;      // id in the Task Selection window
    wxTreeItemId            m_idItemUtlCandidate;   // id in the Utilities Selection window

    int                     m_status;
    int                     m_selected;  // wxCHK_UNCHECKED, wxCHK_CHECKED or wxCHK_UNDETERMINED
    bool                    m_bIsInitialized;
    bool                    m_bEnabled;
    unsigned int            m_maskDisables;
    bool                    m_bBreakOnTaskSet;

    wxString                m_strExtName;
    wxString                m_strIntName;

    friend int CmpTaskDefOrder(SmcTaskDef** pTask1, SmcTaskDef** pTask2);
};

// SmcTaskDef compare functions
int CmpTaskDefOrder(SmcTaskDef** pTask1, SmcTaskDef** pTask2);
int CmpTaskDefByHierLvl(SmcTaskDef** pTask1, SmcTaskDef** pTask2);

WX_DECLARE_STRING_HASH_MAP(int, wxSmcMapTaskAttributesNdx);
WX_DECLARE_STRING_HASH_MAP(int, wxSmcMapTophatNiceNames);

class SmcGuiDataManager
{
public:
    SmcGuiDataManager();
    virtual ~SmcGuiDataManager();

    static SmcGuiDataManager* GetInstance() {  return ms_pThis; }


    // Hardware Configuration
    //========================
    
    // Load Hardware Configuration Info
    int  LoadHwInventoryCfg();
    bool UpdateHwInventoryCfg(); // returns false if no update required
    void UpdateSlotsSelectionState(bool bTryToPreserveLoadboardSelection); // Update selection state of GUI objcts base on info from SmcTesterConfig

    // Creating Configuration Tree
    int  BuildHwCfgTreeSlotBase(SmcHwCfgTreeCtrl* pCtrl);
    int  BuildHwCfgTreeInstrTypeBase(SmcHwCfgTreeCtrl* pCtrl);
    int  AddSlots(SmcHwCfgTreeCtrl* pCtrl, const SmcArraySlotEntries& arrpSlots, bool bIntrBasedHierarhy);
    bool UpdateHwCfgTreeCheckState(SmcHwCfgTreeCtrl* pCtrl); // Returns false if no change occured
    void SelectCalTasksSharedInstr(SmcHwCfgTreeCtrl* pCtrl, SmcArrayInstrTypes& arrInstrSlotToSlot);
#ifdef UNUSED_SMC_CODE
    void DetachHwCfgTree();
#endif // UNUSED_SMC_CODE

    // Instrument type handling
    const int GetInstrTypeNdx(const char* szName) const;
#ifdef UNUSED_SMC_CODE
    const char* GetInstrTypeNameFromNdx(const int ndx, bool bGetNiceName = true) const;
#endif // UNUSED_SMC_CODE
    SmcInstrType* GetInstrType(const char* szName) const;
    int GetSlotObjNdx(const unsigned int slotNumber) const;
    SmcInventoryEntry* GetSlotObj(const unsigned int slotNumber) const;
    size_t GetAllSlots(const SmcArrayInstrTypes& arrpInstTypes, SmcArraySlotEntries& arrpSlotsFound) const;
    // Returns all instrument types of all calibration tasks contained in the selection
    size_t GetCalInvolvedInstruments(const SmcArrayTaskDefs& arrpSelectedTasks, SmcArrayInstrTypes& arrpHwTypes) const;

    // Loadboard type handling
    const int GetLoadboardNdx(const char* szName) const;
    const int GetLoadboardNdx(const SmcLoadboardType* pLoadboard) const;
#ifdef UNUSED_SMC_CODE
    const char* GetLoadboardNameFromNdx(const int ndx) const;
#endif // UNUSED_SMC_CODE
    SmcLoadboardType* GetLoadboard(const char* szName) const;
    SmcLoadboardType* GetLoadboard(size_t ndx) const  {   return m_arrLoadboardTypes[ndx];  }
    size_t GetLoadboardsCount() const {  return m_arrLoadboardTypes.GetCount(); }
    size_t AddLoadboard(const char* szLoadboardName);
#ifdef UNUSED_SMC_CODE
    void CollectLoadboards(const char* szTaskLoadboardsSet);
#endif // UNUSED_SMC_CODE
    void InitLoadboards();
    void SelectLoadboard(SmcLoadboardType* pLoadboard, bool bSelect);
    void SelectLoadboard(size_t ndxLoadboard, bool bSelect);
    bool HasValidTaskUsingLoadboard(const SmcLoadboardType* pLoadboard) const;
    size_t GetTotalNumberOfCages()  const {  return m_nCages;  }
    void UpdateCalTasksCondition() const;

    // Misc...
    void ClearHwEntries(bool bNodesOnly = false);
    void DeleteHwNode(SmcInventoryEntry* pHwNode);
    void ClearLoadboards();
#ifdef UNUSED_SMC_CODE
    static void CombineSelectionStatus(int& combinedStatus, const int singleStatusToAdd);
#endif // UNUSED_SMC_CODE
    static int  CombineResults(int& combinedResult, const int singleResultToAdd);
    static const char* StatusToString(const int status, bool bInSelectionTree);
    static bool IsFactoryMode() {  return ms_bFactoryMode;  }
    static bool IsCharacterizationMode() {  return ms_bCharacterizationMode;  }
    static bool IsToolsMode() {  return ms_bToolsMode;  }
    static bool IsDisplayAllIfTophatMode() {  return ms_bDisplayAllIfTophatMode;  }
    static bool IsTophatPresent() {  return ms_bTophatPresent;  }
    
    static bool ReadFactoryModeFromShmem(UDS::UTL_UDSGlobalOptions* globalOptions = NULL);
    void UpdateFromGlobalOptions(bool bApplyTaskFilterNow = true);
    void UpdateFromRoleDependentConfig();
    void UpdateFactoryMode(bool bApplyTaskFilterNow = true);
    void SetCharacterizationMode(bool bSet, bool bApplyTaskFilterNow = true);
    void SetToolsMode(bool bSet, bool bApplyTaskFilterNow = true);
    void SetDisplayAllIfTophatMode(bool bMode, bool bApplyTaskFilterNow);
    void UpdateTophatPresent();
#if 0
    size_t ReviseSelectedTasksForValidity(); // returns number of tasks unselected
#endif

    void InitMapTophatNiceNames();

    // Global Task List
    //==================
    int  LoadTasks(); //wxString* pStrErr = NULL);  // load tasks, build the 'm_pRootTaskDef'
    int  LoadSetupList(bool bReset = true); // load default selection (role-default setup list?)
    bool LoadSetupList(const char* szFileName, bool bReset = true); // load setup list from the given file
    bool SaveSetupList(const char* szFileName) const;  // If(szFileName == NULL) just updates setup list in the shared memory
#ifdef UNUSED_SMC_CODE
    bool CheckMandatoryAttributes() const; //wxString& strErr) const;
#endif // UNUSED_SMC_CODE


    // Attributes
    static int ResolveCommaSeparatedStrings(const char* szTextWithCommas, wxArrayString& sarrTokens);
    size_t GetTotalAttributesNumber() const {  return m_sarrAttNames.GetCount(); }
    size_t GetAttributeMaskSize() const {    return (m_sarrAttNames.GetCount() + 8 * sizeof(int) - 1) / (8 * sizeof(int));  }
    int GetAttributeIndex(const char* szName) const;
    const char* GetAttributeName(size_t ndx) const {  return (ndx < m_sarrAttNames.GetCount()  ?  m_sarrAttNames[ndx].c_str()  :  NULL); }
    wxArrayString GetAttributes() const  {  return m_sarrAttNames; }


    // For filter dialog request (the returned pointers should be deleted afterwards by requester);
    size_t GetAttrNamesForDialog(SmcArrayAttrNamePtrs& arrpNames) const;
    // and...
    void AdjustTotalAttrPresenceIndicator(unsigned int mask) {  m_totalAttrPresenceIndicator |= mask; }

    enum teValidytyTypeMasks
    {
        maskAttrFilter  = 0x01,
        maskRole        = 0x02,
        maskFactoryMode = 0x04,
        maskAllValTypes = 0xFF
    };
    bool ApplyGlobalFilter(const SmcArrayAttrRecordsPtrs* pAttrRecords);
    size_t FilterTasksByAttr(const SmcArrayAttrRecordsPtrs* pAttrRecords, wxArrayInt& arrNdxTasks, wxArrayInt& arrpTasksFilteredOut) const;
    void UpdateTaskValidityFlag(); // << Only updates SmcTaskDef::m_maskDisables. No signal sent (excep unselection)
    void UpdateTaskValidity(bool bForAttributeFilterOnly = false); // Update all flags and sends signal
    bool CheckValidityOfDetailedViewTask();

    // Execution Information
    unsigned int GetLoopsNumber() const      {   return m_nLoopsSet; }
    void SetLoopsNumber(unsigned int nLoops) {   m_nLoopsSet = nLoops;  }
    int  GetLoopShown() const  {  return m_currLoopShown; }
    void SetLoopShown(int loop);
    size_t GetSelectedTasksIndexes(wxArrayInt& arrNdxSelecteds) const;

#ifdef UNUSED_SMC_CODE
    size_t GetSelectedTasksNotInitialized(wxArrayInt& arrNdxSelecteds) const;
#endif // UNUSED_SMC_CODE
    void SetTasksInitialized(const wxArrayInt& arrNdxInitializeds) const;
    bool IsTaskInitialized(unsigned int ndxInGlobalTaskList) const;
    bool IsTaskSelectionEmpty() const;

    void StartSession(wxArrayInt& arrNdxTasksToRun);
    void OnTaskAboutToStart(const int iTaskInd);
    void OnStartTask();
    void OnEndOfTask(int iTaskInd, time_t taskStart, int status, const timeval* pTaskStartTime, int realLoopNmb, wxArrayInt& arrCages);
    time_t GetSessionTimeStarted() const {  return m_timeSessionStart;  }

    // User Role
    void OnUserRoleChanged();

    // Find stuff
    void ClearFindResults() {   m_arrpLastFindOkTasks.Clear();   m_ndxCurrFindOkTask = -1;  m_findSourceType = 0; }
    size_t ApplyFind(const char* szFindStr, bool bUseInternalNames, bool bMatchCase = true, 
                     bool bIncludeGrpNames = true, SMC::teCmdSource source = SMC::AnySource);
    size_t ApplyFind(const SmcArrayAttrRecordsPtrs* pAttrRecords, SMC::teCmdSource source = SMC::AnySource);
    size_t GetNumberOfFindResults(SMC::teCmdSource source = SMC::AnySource) const 
        {  return (m_findSourceType == source   ?   m_arrpLastFindOkTasks.GetCount() : 0);  }

    void ResetCurrFindTaskIndex() {   m_ndxCurrFindOkTask = -1;  }
    const SmcTaskDef* GetFirstTaskFound(SMC::teCmdSource source = SMC::AnySource)  
                        {  ResetCurrFindTaskIndex();  return GetNextTaskFound(source); }
    const SmcTaskDef* GetNextTaskFound(SMC::teCmdSource source = SMC::AnySource);
    bool FindNextAvailable(SMC::teCmdSource source = SMC::AnySource) const 
                        {   return (m_findSourceType == source   &&   m_ndxCurrFindOkTask >= 0);  }


    // Misc.
    //=========
    SmcTaskDef* GetTasksRoot() const  {  return m_pRootTaskDef;  }
    SmcTaskDef* GetTaskFromUdsIndex(int ndx) const {  smcASSERT(ndx < m_maxGlobTaskLstNdx);  return m_parrUdsIndexToTaskPtr[ndx];  }
    SmcTaskDef* GetTaskFromFinalIndex(int ndx) const {  smcASSERT(ndx <= m_maxGlobTaskLstNdx);  return m_parrFinalNdxToTaskPtr[ndx];  }
    void GetArrayTasksFromIDs(const wxArrayInt& arrTaskUdsIDs, SmcArrayTaskDefs& arrpTasks) const;
    void GetArrayIDsFromTasks(const SmcArrayTaskDefs& arrpTasks, wxArrayInt& arrTaskUdsIDs) const;

#ifdef UNUSED_SMC_CODE
    // returns in arrMandTaskUdsIDs IDs of all mandatory tasks of the same group as 'taskUdsID',
    // which come after given task. If 'taskUdsID' is a group returns 0;
    size_t GetTrailingMandatoryTasksInGroup(unsigned int taskUdsID, wxArrayInt& arrMandTaskUdsIDs) const;
#endif // UNUSED_SMC_CODE

    // Resolves the comma separated instrument names given in 'szInstruments' and fills 'arrInstruments'
    // with matching instrument. Returns number of instruments matched. 
    // Returns 0 if wasn't able to match any instrument name (i.e. invalid instrument name or no board of requested type is present, for example)
    int ResolveInstruments(const char* szInstruments, SmcArrayInstrTypes& arrInstruments, SmcTaskDef::teTailorBoardType &typeTB);
    // Initiated arrpInstrNames  by values related  to xml <InstrumentName> tag value
    void ResolveInstrumentNames(const char* szInstrumentName, SmcArrayInstrTypes&  arrpInstruments);
    int LoadSavedTaskResults();
    bool SaveSummaryCSV(const char* szFileName, SmcTasksSessionTreeCtrl* pTreeCtrl, wxString* pStrErr = NULL) const;
    bool SaveSummaryXML(const char* szFileName, SmcTasksSessionTreeCtrl* pTreeCtrl, wxString* pStrErr = NULL) const;
    bool GetSummaryText(wxString& strText, SmcTasksSessionTreeCtrl* pTreeCtrl) const;

    // Build task tree based on total task tree and selected slots for Task Selection Window
    // If 'pCtrl' is NULL then invalidates 'SmcTaskDef::m_idItemCandidate' member of all non-utility tasks.
    int BuildTaskCandidatesTree(SMC::wxTreeListCtrl* pCtrl);
    // Add/remove tasks for particullar instrument
    int UpdateTaskCandidatesTree(SMC::wxTreeListCtrl* pCtrl, SmcInstrType* pHwType, bool bSelect = true);

    // Build utilities tree for the Utility Selection Window 
    // If 'pCtrl' is NULL then invalidates 'SmcTaskDef::m_idItemCandidate' member of all utility tasks.
    int BuildUtilityCandidatesTree(SMC::wxTreeListCtrl* pCtrl); 
    
    // Build task tree for the main (running session) window 
    // If 'pCtrl' is NULL then invalidates 'SmcTaskDef::m_idItem' member of all tasks.
    int BuildSelectedTasksTree(SmcHwCfgTreeCtrl* pCtrl);

    // Wrappers:
    void SetTaskInitialized(unsigned int ndxInGlobalTaskList);

    bool SetDetailedTaskShown(const SmcTaskDef* pTask, unsigned int maskFromWhere);
    bool RemoveDetailedTaskShown(const SmcTaskDef* pTask, unsigned int maskFromWhere);
    const SmcTaskDef* GetDetailedTaskShown()   {    return m_pDetailShownTask;   }
    void SetDetailedViewCurrRunningTask(bool bSet) {   m_bViewCurrRunningTask = bSet; }
    bool IsDetailedViewCurrRunningTask() const {   return m_bViewCurrRunningTask; }
    SmcTaskDef* GetCurrentlyRunningTask() const {  return m_pCurrentlyRunningTask; }

    // For internal use only:
    void InvalidateUdsTaskIndex(unsigned int ndxUDSTask);
#ifdef UNUSED_SMC_CODE
    void InvalidateFinalTaskIndex(unsigned int ndxTaskFinal);
#endif // UNUSED_SMC_CODE

    static SmcTaskDef** GetIndexToTaskBuffer();
    static void ReleaseIndexToTaskBuffer();

    // select all slots and tasks
    void SelectAllSlots();
    void SelectAllLoadboards();
    void SelectAllTasks(bool bUtilities);
    void SelectAll(bool bUtilities) {  SelectAllSlots();  SelectAllLoadboards();  SelectAllTasks(bUtilities); }

protected:
    const SmcAttrFilterRecord** CreateAttrFilterBuffer(const SmcArrayAttrRecordsPtrs* pAttrRecords) const;

public:
#ifdef UNUSED_SMC_CODE
    void dump() const;
#endif // UNUSED_SMC_CODE

protected:
    static SmcGuiDataManager*       ms_pThis;

    // Hardware Configuration
    //========================
    SmcArrayLoadbrdTypes            m_arrLoadboardTypes;
    SmcArrayInstrTypes              m_arrInstrTypes;
    SmcArraySlotEntries             m_arrHwSlotEntries;
    SmcArraySlotEntries             m_arrHwNodeEntries;
    unsigned int                    m_maxCageId;
    size_t                          m_nCages;
    static bool                     ms_bFactoryMode;
    static bool                     ms_bCharacterizationMode;
    static bool                     ms_bToolsMode;
    static bool                     ms_bDisplayAllIfTophatMode;
    static bool                     ms_bTophatPresent;
    
    // Attributes info
    //=================
    wxArrayString                   m_sarrAttNames;
    wxSmcMapTaskAttributesNdx       m_mapAttrIndex; // map of attribute index (0 - based)
    wxSmcMapTophatNiceNames         m_mapTophatNiceNames;
    unsigned int                    m_totalAttrPresenceIndicator;

    // Tasks
    //=============
    SmcTaskDef*                     m_pRootTaskDef;  // a container for all tasks
    SmcTaskDef**                    m_parrFinalNdxToTaskPtr; // A plain order for tasks after complete hierarchy resolving
    SmcTaskDef**                    m_parrUdsIndexToTaskPtr;
    unsigned int                    m_maxGlobTaskLstNdx;

    static SmcTaskDef**             ms_parrIndexToTaskBuffer;  // a buffer to be used for local task selection calculation

    // Mask consists from the following bits: SMC::SessionTree, SMC::TaskSelectionTree  or SMC::UtilitySelectionTree
    unsigned int                    m_maskDetailTaskShown;
    const SmcTaskDef*               m_pDetailShownTask;
    int                             m_currLoopShown;

    
    // Running info
    //================
    int                             m_nLoopsSet;
    int                             m_ndxCurrLoop;
    SmcTaskDef*                     m_pCurrentlyRunningTask;
    time_t                          m_timeSessionStart;
    wxDateTime*                     m_pTaskStartTime;
    bool                            m_bViewCurrRunningTask; // set current running task as detailed view task

    SmcSignalManager*               m_pSignalManager;

    // Find First / Find Next stuff
    //================================
    unsigned int                    m_findSourceType;
    SmcArrayConstTaskDefs           m_arrpLastFindOkTasks;
    int                             m_ndxCurrFindOkTask; // To go find next/prev from

    SmcSlotEmptyPinSetDetector     m_badSlotDetector;
};


class SmcTaskReport;

class SmcReportManager
{
public:
    SmcReportManager(UDS::UTL_UDSGlobalTaskList* pGlobalTaskList);
    virtual ~SmcReportManager();

    static SmcReportManager* GetInstance() {  return ms_pThis; }

    void AddTaskReport(const SmcTaskDef* pTask, const char* szErrorStr);
    void AddTaskReport(int udsTaskNdx, const char* szErrorStr, UDS::UTL_UDSGlobalTaskList* pGlobalTaskList = NULL);
    size_t GetWholeReport(wxString& strReport, bool bUseInternalNames = true); // returns 0 if no error found
    size_t GetErrorsCount() const;

protected:
    SmcTaskReport* GetTaskReport(const SmcTaskDef* pTask, bool bCreateIfNone = true);
    SmcTaskReport* GetTaskReport(int udsTaskNdx, UDS::UTL_UDSGlobalTaskList* pGlobalTaskList, bool bCreateIfNone);

    static SmcReportManager*  ms_pThis;
    SmcTaskReport*            m_pRoot;
    bool                      m_bSorted;
};


#include "reportDialog.h"

class SmcTaskReportDlg  : public wxReportDialog
{
public:
    // if 'bOfferToSave' = false then "Save to file" button will not appear
    SmcTaskReportDlg(const wxString& strDlgTitle, 
                     const wxString& strReportHeader,
                     SmcReportManager* pReportManager,
                     bool  bUseInternalNamesInitially,
                     wxWindow* pParent = NULL, 
                     wxWindowID id = -1,
                     const wxPoint& pos = wxDefaultPosition,
                     const wxSize& size = wxDefaultSize);

    virtual ~SmcTaskReportDlg();

    void Initialize();

protected:
    // Event handlers:
    //=================
    void OnUseInternalNames(wxCommandEvent& event);

    virtual void AddButtons(wxBoxSizer* pSzrButtons, bool bAddSaveToFileButton);

    virtual void CreateText();

    DECLARE_CLASS(SmcTaskReportDlg)

    DECLARE_EVENT_TABLE()

protected:
    wxCheckBox*         m_pChkBoxUseIntNames;
    wxString            m_strReportHeader;
    SmcReportManager*   m_pReportManager;
    bool                m_bUseInternalNames;
};




