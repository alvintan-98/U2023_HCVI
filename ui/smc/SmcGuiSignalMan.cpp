#include "wx/wxprec.h"

#ifndef WX_PRECOMP
    #include "wx/wx.h"
#endif

#include <wx/splitter.h>
#include "SmcGuiIDs.h"
#include "SmcTaskSelectionWnd.h"

const unsigned int  maskSignalStatic = smcSig_DetailViewTask_Changed | smcSig_UserRoleChanged 
                                       | smcSig_ActiveTasksSetChanged | smcSig_SelectedLoopChanged
                                       | smcSig_ShowPdbDataChanged;
//                                       | smcSig_FactoryModeChanged;

DEFINE_EVENT_TYPE(wxSmcEVT_SIGNAL_RAISED)

int TODO_addID = 99999; 
////////////////////////////////////////////////////////////////////////////////////////////
// wxSmcSignalEvent implementation
 
wxSmcSignalEvent::wxSmcSignalEvent()
   : wxCommandEvent(0, TODO_addID)
   , m_maskSignalType(0)
   , m_maskSigTypeSubscribed(0)
   , m_pDetailViewTask(NULL)
   , m_maskOptionsChanged(0)
{
    SetEventType(wxSmcEVT_SIGNAL_RAISED);
}


wxSmcSignalEvent::wxSmcSignalEvent(const wxSmcSignalEvent& event)
   : wxCommandEvent(event)
   , m_maskSignalType(event.m_maskSignalType)
   , m_maskSigTypeSubscribed(event.m_maskSigTypeSubscribed)

   , m_arrpLoadboardsOn(event.m_arrpLoadboardsOn)
   , m_arrpLoadboardsOff(event.m_arrpLoadboardsOff)
   , m_arrpInstrumentsOn(event.m_arrpInstrumentsOn)
   , m_arrpInstrumentsOff(event.m_arrpInstrumentsOff)
   , m_arrpSlotsOn(event.m_arrpSlotsOn)
   , m_arrpSlotsOff(event.m_arrpSlotsOff)
   , m_arrpSelectedTasks(event.m_arrpSelectedTasks)
   , m_arrpUnselectedTasks(event.m_arrpUnselectedTasks)
   , m_arrpSlotsAdded(event.m_arrpSlotsAdded)
   , m_arrpSlotsRemoved(event.m_arrpSlotsRemoved)
   , m_arrpSlotsChanged(event.m_arrpSlotsChanged)
   , m_arrDiffMasks(event.m_arrDiffMasks)
   , m_pDetailViewTask(event.m_pDetailViewTask)
   , m_arrpStartedTasks(event.m_arrpStartedTasks)
   , m_arrpEndedTasks(event.m_arrpEndedTasks)
   , m_arrpJustInitializedTasks(event.m_arrpJustInitializedTasks)
   , m_selectedLoop(-1)
   , m_maskOptionsChanged(0)
{
    SetEventType(wxSmcEVT_SIGNAL_RAISED);
}


wxSmcSignalEvent::~wxSmcSignalEvent()
{
}


wxEvent* wxSmcSignalEvent::Clone() const
{
    wxSmcSignalEvent* pEvt = new wxSmcSignalEvent(*this);

    return pEvt;
}


void wxSmcSignalEvent::Purge()
{
    // Delete removed slot objects
    size_t n = m_arrpSlotsRemoved.GetCount();
    while(n--)
    {
        delete m_arrpSlotsRemoved[n];
    }
}

void wxSmcSignalEvent::AddSlotSelectionChanged(SmcInventoryEntry* pSlot, bool bState)
{
    SmcArraySlotEntries& arrOpposite =  (bState   ?   m_arrpSlotsOff  :  m_arrpSlotsOn);
    // There is no point to accumulate events of toggling the same slot back and forth for the same event
    // So, just delete from the opposite array if found.
    int n = arrOpposite.GetCount();
    while(n--)
    {
        if(arrOpposite[n] == pSlot)
        {
            arrOpposite.RemoveAt(n);
            break;
        }
    }

    if(n < 0)
    {
        SmcArraySlotEntries& arrDest     =  (bState   ?   m_arrpSlotsOn   :  m_arrpSlotsOff);
        arrDest.Add(pSlot);
    }
}


void wxSmcSignalEvent::AddInstrSelectionChanged(SmcInstrType* pInstrument, bool bState)
{
    SmcArrayInstrTypes& arrOpposite =  (bState   ?   m_arrpInstrumentsOff  :  m_arrpInstrumentsOn);
    // There is no point to accumulate events of toggling the same instrument back and forth for the same event
    // So, just delete from the opposite array if found.
    int n = arrOpposite.GetCount();
    while(n--)
    {
        if(arrOpposite[n] == pInstrument)
        {
            arrOpposite.RemoveAt(n);
            break;
        }
    }

    if(n < 0)
    {
        SmcArrayInstrTypes& arrDest     =  (bState   ?   m_arrpInstrumentsOn   :  m_arrpInstrumentsOff);
        arrDest.Add(pInstrument);
    }

}


void wxSmcSignalEvent::AddLoadbrdSelectionChanged(SmcLoadboardType* pLoadbrd, bool bState)
{
    SmcArrayLoadbrdTypes& arrOpposite =  (bState   ?   m_arrpLoadboardsOff  :  m_arrpLoadboardsOn);
    // There is no point to accumulate events of toggling the same loadboard back and forth for the same event
    // So, just delete from the opposite array if found.
    int n = arrOpposite.GetCount();
    while(n--)
    {
        if(arrOpposite[n] == pLoadbrd)
        {
            arrOpposite.RemoveAt(n);
            break;
        }
    }

    if(n < 0)
    {
        SmcArrayLoadbrdTypes& arrDest =  (bState   ?   m_arrpLoadboardsOn   :  m_arrpLoadboardsOff);
        arrDest.Add(pLoadbrd);
    }
}


void wxSmcSignalEvent::AddTaskSelectionChanged(const SmcTaskDef* pTask, bool bState)
{
        smcASSERT(pTask);
    SmcArrayConstTaskDefs& arrOpposite =  (bState   ?   m_arrpUnselectedTasks  :  m_arrpSelectedTasks);
    // There is no point to accumulate events of toggling the same tasks back and forth for the same event
    // So, just delete from the opposite array if found.
    int n = arrOpposite.GetCount();
    while(n--)
    {
        if(arrOpposite[n] == pTask)
        {
            arrOpposite.RemoveAt(n);
            break;
        }
    }

    if(n < 0)
    {
        SmcArrayConstTaskDefs& arrDest = (bState   ?   m_arrpSelectedTasks   :  m_arrpUnselectedTasks);
        arrDest.Add(pTask);
    }

    // If 'm_pDetailViewTask' is removed from the selection add proper signal (not going to work if pTask is group
//    if(m_pDetailViewTask == pTask)
//    {
//            smcASSERT(!bState);
//
//        AddDetailViewTask_Changed(NULL);
//    }
}


void wxSmcSignalEvent::AddDetailViewTaskChanged(const SmcTaskDef* pTask)
{
    m_pDetailViewTask = pTask;
    m_maskSignalType |= smcSig_DetailViewTask_Changed;
}


void wxSmcSignalEvent::AddStartTask(SmcTaskDef* pTask)
{
    m_arrpStartedTasks.Add(pTask);
}


void wxSmcSignalEvent::AddEndTask(SmcTaskDef*   pTask)
{
    m_arrpEndedTasks.Add(pTask);
}


void wxSmcSignalEvent::AddJustInitializedTask(SmcTaskDef* pTask)
{
    m_arrpJustInitializedTasks.Add(pTask);
}


void wxSmcSignalEvent::AddSelectedLoop(int selectedLoop)
{
    m_selectedLoop = selectedLoop;
    m_maskSignalType |= smcSig_SelectedLoopChanged;
}

void wxSmcSignalEvent::AddOptionChanged(unsigned int maskOptionsChanged)
{
    m_maskOptionsChanged |= maskOptionsChanged;
}


void wxSmcSignalEvent::HwCfgSlotAdded(SmcInventoryEntry* pSlot)
{
    m_arrpSlotsAdded.Add(pSlot);
}


void wxSmcSignalEvent::HwCfgSlotRemoved(SmcInventoryEntry* pSlot)
{
    m_arrpSlotsRemoved.Add(pSlot);
}


void wxSmcSignalEvent::HwCfgSlotChanged(SmcInventoryEntry* pSlot, unsigned int maskDiff)
{
    m_arrpSlotsChanged.Add(pSlot);
    m_arrDiffMasks.Add(maskDiff);
}

//void wxSmcSignalEvent::AddUserRoleChanged()
//{
//    m_maskSignalType |= smcSig_UserRoleChanged;
//}


unsigned int wxSmcSignalEvent::GetSignalType() const
{
    unsigned int mask = (m_maskSignalType & maskSignalStatic);

    if(!(m_arrpInstrumentsOn.IsEmpty()  &&  m_arrpInstrumentsOff.IsEmpty()))
    {
        mask |= smcSig_InstrSelectionChanged;
    }

    if(!(m_arrpSlotsOn.IsEmpty()  &&  m_arrpSlotsOff.IsEmpty()))
    {
        mask |= smcSig_SlotSelectionChanged;
    }

    if(!(m_arrpLoadboardsOn.IsEmpty()  &&  m_arrpLoadboardsOff.IsEmpty()))
    {
        mask |= smcSig_LoadbrdSelChanged;
    }

    if(!(m_arrpSelectedTasks.IsEmpty()  &&  m_arrpUnselectedTasks.IsEmpty()))
    {
        mask |= smcSig_TaskSelectionChanged;
    }

    if(m_pDetailViewTask)
    {
        mask |= smcSig_DetailViewTask_Changed;
    }

    if(!m_arrpStartedTasks.IsEmpty())
    {
        mask |= smcSig_StartOfTask;
    }

    if(!m_arrpEndedTasks.IsEmpty())
    {
        mask |= smcSig_EndOfTask;
    }

    if(!m_arrpJustInitializedTasks.IsEmpty())
    {
        mask |= smcSig_TaskInitFinished;
    }

    if(m_maskOptionsChanged)
    {
        mask |= smcSig_OptionsChanged;
    }

    if(!(m_arrpSlotsAdded.IsEmpty()  
         &&  m_arrpSlotsRemoved.IsEmpty()
         &&  m_arrpSlotsChanged.IsEmpty()))
    {
        mask |= smcSig_HwCofigChanged;
    }

    return mask;
}


#if _SMC_SIGNAL_DEBUG

const char* wxSmcSignalEvent::DbgDumpSignalMask() const
{
    static wxString str;

    str.Empty();
    unsigned int mask = GetSignalType();
    if(mask  &  smcSig_SlotSelectionChanged)
    {
        str += "[Slot Selection Changed]";
    }
    if(mask  &  smcSig_InstrSelectionChanged)
    {
        if(!str.IsEmpty())
        {
            str += "\n";
        }
        str += "[Instrument Selection Changed]";
    }
    if(mask  &  smcSig_LoadbrdSelChanged)
    {
        if(!str.IsEmpty())
        {
            str += "\n";
        }
        str += "[Loadboard Selection Changed]";
    }
    if(mask  &  smcSig_TaskSelectionChanged)
    {
        if(!str.IsEmpty())
        {
            str += "\n";
        }
        str += "[Task Selection (Check state) Changed]";
    }
    if(mask  &  smcSig_ActiveTasksSetChanged)
    {
        if(!str.IsEmpty())
        {
            str += "\n";
        }
        str += "[Active Task Set changed]";
    }
    if(mask  &  smcSig_StartOfTask)
    {
        if(!str.IsEmpty())
        {
            str += "\n";
        }
        str += "[Start Of Task]";
    }
    if(mask  &  smcSig_EndOfTask)
    {
        if(!str.IsEmpty())
        {
            str += "\n";
        }
        str += "[End Of Task]";
    }
    if(mask  &  smcSig_DetailViewTask_Changed)
    {
        if(!str.IsEmpty())
        {
            str += "\n";
        }
        str += "[Detailed View Task Changed]";
    }
    if(mask  &  smcSig_TaskInitFinished)
    {
        if(!str.IsEmpty())
        {
            str += "\n";
        }
        str += "[Task Initialization Finished]";
    }
    if(mask  &  smcSig_UserRoleChanged)
    {
        if(!str.IsEmpty())
        {
            str += "\n";
        }
        str += "[User Role Changed]";
    }
    if(mask  &  smcSig_SelectedLoopChanged)
    {
        if(!str.IsEmpty())
        {
            str += "\n";
        }
        str += "[Loop Selection Changed]";
    }
//    if(mask  &  smcSig_FactoryModeChanged)
//    {
//        if(!str.IsEmpty())
//        {
//            str += "\n";
//        }
//        str += "[Factory Mode Changed]";
//    }
    if(mask  &  smcSig_ShowPdbDataChanged)
    {
        if(!str.IsEmpty())
        {
            str += "\n";
        }
        str += "[Show PDB Mode Changed]";
    }
    if(mask  &  smcSig_OptionsChanged)
    {
        if(!str.IsEmpty())
        {
            str += "\n";
        }
        str += "[Options Changed]";
    }
    if(mask  &  smcSig_HwCofigChanged)
    {
        if(!str.IsEmpty())
        {
            str += "\n";
        }
        str += "[Slot Configuration Changed]";
    }

    return str.c_str();
}

#endif // _SMC_SIGNAL_DEBUG

////////////////////////////////////////////////////////////////////////////////////////////
// SmcSignalManager Implementation


SmcSignalManager* SmcSignalManager::ms_pThis = NULL;


BEGIN_EVENT_TABLE(SmcSignalManager, wxEvtHandler)
    EVT_MENU(SMC::mnu_Initialize,    SmcSignalManager::OnSignal)
END_EVENT_TABLE()


SmcSignalManager::SmcSignalManager()
   : m_evtPending(NULL)
   , m_evtProcessing(NULL)
{
    ms_pThis = this;
}


SmcSignalManager::~SmcSignalManager()
{
    ms_pThis = NULL;

    ClearClients();

    delete m_evtPending;
    delete m_evtProcessing;
}


void SmcSignalManager::ClearClients()
{
    size_t n = m_arrpClients.GetCount();
    while(n--)
    {
        delete m_arrpClients[n];
    }
    m_arrpClients.Clear();
}


int SmcSignalManager::Register(wxEvtHandler* pClient, unsigned int maskSignals)
{
    int n = FindClient(pClient);
    if(n >= 0)
    {
         m_arrpClients[n]->m_maskSignals |= maskSignals;
         return n;
    }

    m_arrpClients.Add(new SmcSignalClient(pClient, maskSignals));

    return m_arrpClients.GetCount();
}


bool SmcSignalManager::Unregister(wxEvtHandler* pClient, unsigned int maskSignals /* = smcSig_All */)
{
    int n = FindClient(pClient);
    if(n >= 0)
    {
        SmcSignalClient* pClientLink = m_arrpClients[n];

        pClientLink->m_maskSignals &= ~maskSignals;

        if(pClientLink->m_maskSignals == 0)
        {
            m_arrpClients.RemoveAt(n);
            delete pClientLink;
        }
        return true;
    }

    return false;
}


int SmcSignalManager::FindClient(wxEvtHandler* pClient)
{
    size_t n = m_arrpClients.GetCount();
    while(n--)
    {
        if(m_arrpClients[n]->m_pClient == pClient)
        {
             return n;
        }
    }

    return -1;
}


void SmcSignalManager::SetSlotSelectionChanged(SmcInventoryEntry* pSlot, bool bState)
{
    SetSignal();

    m_evtPending->AddSlotSelectionChanged(pSlot, bState);
}


#ifdef UNUSED_SMC_CODE
void SmcSignalManager::SetSlotSelectionChanged(const SmcArraySlotEntries& arrpSlots,  bool bState)
{
    size_t i, n = arrpSlots.GetCount();
    for(i = 0;  i < n;   ++i)
    {
        m_evtPending->AddSlotSelectionChanged(arrpSlots[i], bState);
    }
}
#endif // UNUSED_SMC_CODE


void SmcSignalManager::SetInstrSelectionChanged(SmcInstrType* pInstrument, bool bState)
{
    SetSignal();

    m_evtPending->AddInstrSelectionChanged(pInstrument, bState);
}


#ifdef UNUSED_SMC_CODE
void SmcSignalManager::SetInstrSelectionChanged(const SmcArrayInstrTypes&   arrpInstruments, bool bState)
{
    size_t i, n = arrpInstruments.GetCount();
    for(i = 0;  i < n;   ++i)
    {
        m_evtPending->AddInstrSelectionChanged(arrpInstruments[i], bState);
    }
}
#endif // UNUSED_SMC_CODE


void SmcSignalManager::SetLoadbrdSelectionChanged(SmcLoadboardType* pLoadboard, bool bState)
{
    SetSignal();

    m_evtPending->AddLoadbrdSelectionChanged(pLoadboard, bState);
}


#ifdef UNUSED_SMC_CODE
void SmcSignalManager::SetLoadbrdSelectionChanged(const SmcArrayLoadbrdTypes& arrpLoadboards, bool bState)
{
    size_t i, n = arrpLoadboards.GetCount();
    for(i = 0;  i < n;   ++i)
    {
        m_evtPending->AddLoadbrdSelectionChanged(arrpLoadboards[i], bState);
    }
}
#endif // UNUSED_SMC_CODE


void SmcSignalManager::SetTaskSelectionChanged(const SmcTaskDef* pTask, bool bState)
{
    SetSignal();

    m_evtPending->AddTaskSelectionChanged(pTask, bState);
}


#ifdef UNUSED_SMC_CODE
void SmcSignalManager::SetTaskSelectionChanged(const SmcArrayConstTaskDefs& arrpTasks, bool bState)
{
    size_t i, n = arrpTasks.GetCount();
    for(i = 0;  i < n;   ++i)
    {
        m_evtPending->AddTaskSelectionChanged(arrpTasks[i], bState);
    }
}
#endif // UNUSED_SMC_CODE


void SmcSignalManager::SetDetailViewTask_Changed(const SmcTaskDef* pTask)
{
    SetSignal();

        smcASSERT(m_evtPending);
    m_evtPending->AddDetailViewTaskChanged(pTask);
}


void SmcSignalManager::SetStartTask(SmcTaskDef* pTask)
{
    SetSignal();

        smcASSERT(m_evtPending);
    m_evtPending->AddStartTask(pTask);
}


void SmcSignalManager::SetEndTask(SmcTaskDef* pTask)
{
    SetSignal();

        smcASSERT(m_evtPending);
    m_evtPending->AddEndTask(pTask);
}


void SmcSignalManager::SetTaskInitializationFinished(SmcTaskDef* pTask)
{
    SetSignal();

        smcASSERT(m_evtPending);
    m_evtPending->AddJustInitializedTask(pTask);
}


void SmcSignalManager::SetUserRoleChanged()
{
    SetSignal();

        smcASSERT(m_evtPending);
    m_evtPending->SetSignalFlag(smcSig_UserRoleChanged);
}


void SmcSignalManager::SetActiveTasksSetChanged()
{
    SetSignal();

        smcASSERT(m_evtPending);
    m_evtPending->SetSignalFlag(smcSig_ActiveTasksSetChanged);
}


void SmcSignalManager::SetSelectedLoopChanged(int selectedLoop)
{
    SetSignal();

        smcASSERT(m_evtPending);
    m_evtPending->AddSelectedLoop(selectedLoop);
}


#if 0
void SmcSignalManager::SetFactoryModeChanged()
{
    SetSignal();

        smcASSERT(m_evtPending);
    m_evtPending->SetSignalFlag(smcSig_FactoryModeChanged);
}
#endif


#ifdef UNUSED_SMC_CODE
void SmcSignalManager::SetShowPdbModeChanged()
{
    SetSignal();

        smcASSERT(m_evtPending);
    m_evtPending->SetSignalFlag(smcSig_ShowPdbDataChanged);
}
#endif // UNUSED_SMC_CODE


void SmcSignalManager::SetOptionsChanged(unsigned int maskOptionsChanged)
{
    SetSignal();

        smcASSERT(m_evtPending);
    m_evtPending->AddOptionChanged(maskOptionsChanged);
}


void SmcSignalManager::SetHwCfgSlotAdded(SmcInventoryEntry* pSlot)
{
    SetSignal();

    m_evtPending->HwCfgSlotAdded(pSlot);
}


void SmcSignalManager::SetHwCfgSlotRemoved(SmcInventoryEntry* pSlot)
{
    SetSignal();

    m_evtPending->HwCfgSlotRemoved(pSlot);
}


void SmcSignalManager::SetHwCfgSlotChanged(SmcInventoryEntry* pSlot, unsigned int maskDiff)
{
    SetSignal();

    m_evtPending->HwCfgSlotChanged(pSlot, maskDiff);
}


void SmcSignalManager::SetSignal(bool bEnforce /* = false */)
{
    // Make sure m_evtPending is created
    if(m_evtPending == NULL)
    {
        m_evtPending = new wxSmcSignalEvent();

        // Send pending event to raise signal because we will now get one to raise
        wxCommandEvent evtSignal(wxEVT_COMMAND_MENU_SELECTED, SMC::mnu_Initialize);
        AddPendingEvent(evtSignal);
    }
}


void SmcSignalManager::Raise()
{
    if(m_evtPending)
    {
        // Send pending event to raise signal because we will now get one to raise
        wxCommandEvent evtSignal(wxEVT_COMMAND_MENU_SELECTED, SMC::mnu_Initialize);
        ProcessEvent(evtSignal);
//            smcASSERT(m_evtPending == NULL);  // New signals may be created during processing previous signals
    }
}


void SmcSignalManager::OnSignal(wxCommandEvent& event)
{
        smcASSERT(m_evtProcessing == NULL);

    // Collected events may be enforced to signal earlier. In this case we may have m_evtPending == NULL.
    // Do nothing in that case
    if(m_evtPending)
    {
#if _SMC_SIGNAL_DEBUG
        fprintf(stderr, "### Signalling: %s\n", m_evtPending->DbgDumpSignalMask());
#endif
//fprintf(stderr, "SmcSignalManager::OnSignal() - START\n");
        m_evtProcessing = m_evtPending;
        m_evtPending = NULL;
    
        SmcSignalClient* pClient;
    
        size_t i, nClients = m_arrpClients.GetCount();
    
        for(i = 0;   i < nClients;   ++i)
        {
            pClient = m_arrpClients[i];
            if( pClient->m_maskSignals  &  m_evtProcessing->GetSignalType() )
            {
                m_evtProcessing->SetSubscribtionMask(pClient->m_maskSignals);
                pClient->m_pClient->ProcessEvent(*m_evtProcessing);
            }
        }

        m_evtProcessing->Purge();
        delete m_evtProcessing;
        m_evtProcessing = NULL;
//fprintf(stderr, "SmcSignalManager::OnSignal() - END\n");
    }
}





