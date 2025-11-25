#pragma once

//class SmcInventoryEntry;
//class SmcInstrType;
//class SmcTaskDef;
#include "SmcGuiDataMan.h"

#define _SMC_SIGNAL_DEBUG 0

/////////////////////////////////////////////////////////////////////////////////////
//  Define custom events for SMCPLUS Signal Management
BEGIN_DECLARE_EVENT_TYPES()
    DECLARE_EVENT_TYPE(wxSmcEVT_SIGNAL_RAISED,   wxEVT_USER_FIRST + 600)
END_DECLARE_EVENT_TYPES()


#define EVT_SMC_SIGNAL_RAISED(id, fn)   DECLARE_EVENT_TABLE_ENTRY(wxSmcEVT_SIGNAL_RAISED,  id, -1, (wxObjectEventFunction) (wxEventFunction) & fn, NULL),


enum teMaskSignals
{
    smcSig_SlotSelectionChanged     = 0x0001,
    smcSig_InstrSelectionChanged    = 0x0002,
    smcSig_TaskSelectionChanged     = 0x0004,
    smcSig_ActiveTasksSetChanged    = 0x0008,
    smcSig_StartOfTask              = 0x0010,
    smcSig_EndOfTask                = 0x0020,
    smcSig_DetailViewTask_Changed   = 0x0040,
    smcSig_TaskInitFinished         = 0x0080,
    smcSig_UserRoleChanged          = 0x0100,
    smcSig_SelectedLoopChanged      = 0x0200,
//    smcSig_FactoryModeChanged       = 0x0400,
    smcSig_ShowPdbDataChanged       = 0x0400,
    smcSig_OptionsChanged           = 0x0800,
    smcSig_LoadbrdSelChanged        = 0x1000,
    smcSig_HwCofigChanged           = 0x2000,

    smcSig_All                      = 0x0FFFFFFF
};


enum teMaskOptions
{
    smcOpt_ContinueOnError          = 0x0001,
    smcOpt_TreeImage                = 0x0002,
    smcOpt_FactoryMode              = 0x0004,
    smcOpt_CharacterizationMode     = 0x0008,
    smcOpt_ToolMode                 = 0x0010,

    smcOpt_All                      = 0x0FFFFFFF
};

class SmcSignalManager;

class wxSmcSignalEvent  :  public wxCommandEvent
{
public:
    wxSmcSignalEvent();
    wxSmcSignalEvent(const wxSmcSignalEvent& event);

    virtual ~wxSmcSignalEvent();

    wxEvent* Clone() const;

    void SetSubscribtionMask(unsigned int mask) {  m_maskSigTypeSubscribed = mask; }
    unsigned int GetSubscriptionMask() const    { return m_maskSigTypeSubscribed;  }

    void AddSlotSelectionChanged(SmcInventoryEntry*           pSlot,           bool bState);
    void AddInstrSelectionChanged(SmcInstrType*               pInstrument,     bool bState);
    void AddLoadbrdSelectionChanged(SmcLoadboardType*         pLoadbrd,        bool bState);
    void AddTaskSelectionChanged(const SmcTaskDef*            pTask,           bool bState);
    void AddDetailViewTaskChanged(const SmcTaskDef*           pTask);
    void AddStartTask(SmcTaskDef* pTask);
    void AddEndTask(SmcTaskDef*   pTask);
    void AddJustInitializedTask(SmcTaskDef* pTask);
//    void AddUserRoleChanged();
    void AddSelectedLoop(int selectedLoop);
    void AddOptionChanged(unsigned int maskOptionsChanged);

    void HwCfgSlotAdded(SmcInventoryEntry* pSlot);
    void HwCfgSlotRemoved(SmcInventoryEntry* pSlot);
    void HwCfgSlotChanged(SmcInventoryEntry* pSlot, unsigned int maskDiff);

    const SmcArrayLoadbrdTypes&   GetLoadbrdsOn()       const { return m_arrpLoadboardsOn;   }
    const SmcArrayLoadbrdTypes&   GetLoadbrdsOff()      const { return m_arrpLoadboardsOff;  }
    const SmcArrayInstrTypes&     GetInstrumentsOn()    const { return m_arrpInstrumentsOn;   }
    const SmcArrayInstrTypes&     GetInstrumentsOff()   const { return m_arrpInstrumentsOff;  }
    const SmcArraySlotEntries&    GetSlotsOn()          const { return m_arrpSlotsOn;  }
    const SmcArraySlotEntries&    GetSlotsOff()         const { return m_arrpSlotsOff; }
    const SmcArrayConstTaskDefs&  GetSelectedTasks()    const { return m_arrpSelectedTasks;   }
    const SmcArrayConstTaskDefs&  GetUnselectedTasks()  const { return m_arrpUnselectedTasks; }

    const SmcTaskDef*             GetDetailViewTask()   const { return m_pDetailViewTask; }

    const SmcArrayTaskDefs&       GetStartedTasks()     const { return m_arrpStartedTasks; }
    const SmcArrayTaskDefs&       GetEndedTasks()       const { return m_arrpEndedTasks;   }

    const SmcArrayTaskDefs&       GetJustInitializedTasks() const { return m_arrpJustInitializedTasks;   }

    const SmcArraySlotEntries&    GetSlotsAdded()       const { return m_arrpSlotsAdded;  }
    const SmcArraySlotEntries&    GetSlotsRemoved()     const { return m_arrpSlotsRemoved;  }
    const SmcArraySlotEntries&    GetSlotsChanged(const wxArrayInt*& parrDiffMasks)  const 
                                      { parrDiffMasks = &m_arrDiffMasks; return m_arrpSlotsChanged;  }

    int  GetSelectedLoop() const { return m_selectedLoop; }
    unsigned int  GetOptionsChanged() const { return m_maskOptionsChanged; }


    void SetSignalFlag(teMaskSignals signal)  {  m_maskSignalType |= signal;  }
    unsigned int GetSignalType() const;

    unsigned int UpdateSignalTypeMask() {  m_maskSignalType = GetSignalType();  return m_maskSignalType;  }

    #if _SMC_SIGNAL_DEBUG
        const char* DbgDumpSignalMask() const;
    #endif

protected:
    // Called after the event processing is finished.
    // A place to clean up any relocated memory
    void Purge();

protected:
    unsigned int            m_maskSignalType;
    unsigned int            m_maskSigTypeSubscribed;

    SmcArrayLoadbrdTypes    m_arrpLoadboardsOn;
    SmcArrayLoadbrdTypes    m_arrpLoadboardsOff;
    SmcArrayInstrTypes      m_arrpInstrumentsOn;
    SmcArrayInstrTypes      m_arrpInstrumentsOff;
    SmcArraySlotEntries     m_arrpSlotsOn;
    SmcArraySlotEntries     m_arrpSlotsOff;
    SmcArrayConstTaskDefs   m_arrpSelectedTasks;
    SmcArrayConstTaskDefs   m_arrpUnselectedTasks;

    // For hw configuration change
    SmcArraySlotEntries     m_arrpSlotsAdded;
    SmcArraySlotEntries     m_arrpSlotsRemoved;
    SmcArraySlotEntries     m_arrpSlotsChanged;
    wxArrayInt              m_arrDiffMasks;

    const SmcTaskDef*       m_pDetailViewTask;
    SmcArrayTaskDefs        m_arrpStartedTasks;
    SmcArrayTaskDefs        m_arrpEndedTasks;

    SmcArrayTaskDefs        m_arrpJustInitializedTasks;

    int                     m_selectedLoop;

    unsigned int            m_maskOptionsChanged;

    friend class SmcSignalManager;  // for the sake of Purge()
};


struct SmcSignalClient
{
    SmcSignalClient(wxEvtHandler* pClient, unsigned int maskSignals) 
        : m_pClient(pClient), m_maskSignals(maskSignals)    {}

    wxEvtHandler*           m_pClient;
    unsigned int            m_maskSignals;
    // int                 m_priority;
};

WX_DEFINE_ARRAY_PTR(SmcSignalClient*, SmcArraySignalClients);


class SmcSignalManager  : public wxEvtHandler
{
public:
    enum signalSendCommand
    {
        lazy = 0,            // Set pending signal. Accumulate event till it signal is raised
        justAccumulate,      // Initiate no signal. Just wait and accumulate
        processImmediately   // Signal and process immediately
    };

    SmcSignalManager();
    virtual ~SmcSignalManager();

    static SmcSignalManager* GetInstance()  {  return ms_pThis;  }

    int  Register(wxEvtHandler* pClient, unsigned int maskSignal);
    bool Unregister(wxEvtHandler* pClient, unsigned int maskSignal = smcSig_All);

    void SetSlotSelectionChanged(SmcInventoryEntry*           pSlot,           bool bState);
#ifdef UNUSED_SMC_CODE
    void SetSlotSelectionChanged(const SmcArraySlotEntries&   arrpSlots,       bool bState);
#endif // UNUSED_SMC_CODE
    void SetInstrSelectionChanged(SmcInstrType*               pInstrument,     bool bState);
#ifdef UNUSED_SMC_CODE
    void SetInstrSelectionChanged(const SmcArrayInstrTypes&   arrpInstruments, bool bState);
#endif // UNUSED_SMC_CODE
    void SetLoadbrdSelectionChanged(SmcLoadboardType*         pLoadboard,      bool bState);
#ifdef UNUSED_SMC_CODE
    void SetLoadbrdSelectionChanged(const SmcArrayLoadbrdTypes& arrpLoadboards,bool bState);
#endif // UNUSED_SMC_CODE
    void SetTaskSelectionChanged(const SmcTaskDef*            pTask,           bool bState);
#ifdef UNUSED_SMC_CODE
    void SetTaskSelectionChanged(const SmcArrayConstTaskDefs& arrpTasks,       bool bState);
#endif // UNUSED_SMC_CODE

    void SetStartTask(SmcTaskDef* pTask);
    void SetEndTask(SmcTaskDef* pTask);
    void SetTaskInitializationFinished(SmcTaskDef* pTask);
    void SetDetailViewTask_Changed(const SmcTaskDef* pTask);
#ifdef UNUSED_SMC_CODE
    void SetShowPdbModeChanged();
#endif // UNUSED_SMC_CODE
    void SetUserRoleChanged();
//    void SetFactoryModeChanged();
    void SetActiveTasksSetChanged();
    void SetSelectedLoopChanged(int selectedLoop);
    void SetOptionsChanged(unsigned int maskOptionsChanged);

    void SetHwCfgSlotAdded(SmcInventoryEntry* pSlot);
    void SetHwCfgSlotRemoved(SmcInventoryEntry* pSlot);
    void SetHwCfgSlotChanged(SmcInventoryEntry* pSlot, unsigned int maskDiff);

    // Immediately raises any forced signals accumulated
    void Raise();


protected:
    int FindClient(wxEvtHandler* pClient);
    void ClearClients();

    void SetSignal(bool bEnforce = false);

    void OnSignal(wxCommandEvent& event);


protected:
    static SmcSignalManager*    ms_pThis;

    SmcArraySignalClients       m_arrpClients;

    wxSmcSignalEvent*           m_evtPending;
    wxSmcSignalEvent*           m_evtProcessing;

    DECLARE_EVENT_TABLE()
};



