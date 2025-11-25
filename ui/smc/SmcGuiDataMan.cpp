#include "wx/wxprec.h"

#ifndef WX_PRECOMP
    #include "wx/wx.h"
#endif

#include <wx/image.h>


#ifndef EWOBJECTFINDER_H
  #include <ewObjectFinder.h>
#endif

#include "TestProg.hxx"

//#include "SmcApplication.h"
#include <errno.h>
#include "SmcUtilitySelectWnd.h"
#include "SmcMainFrame.h"
#include "SmcImages.h"
#include "wx/imagjpeg.h"
#include "wx/imagpcx.h"
#include "wx/imagtga.h"
#include "wx/imagxpm.h"
#include "wx/imagpng.h"
#include "wx/imaggif.h"
#include "wx/object.h"
#include <wx/imaglist.h>
#include "wx/imagtiff.h"
#include "wx/hashmap.h"
#include "string.h"
#include "wx/imagbmp.h"
#include "wx/variant.h"
#include "wx/defs.h"
#include "wx/stream.h"
#include "wx/imagpnm.h"
#include "wx/imagiff.h"
#include "SmcPreferencesDlg.h"
#include "SmcPdbClient.h"
#include "SmcRoleManager.h"
#include "SmcLoadboard.h"
#include "SmcHwNameDictionary.h"
#include <assert.h>
#include <sys/stat.h>
#include <sys/types.h>
#include "cosmlib/file/FileUtil.h"
#include <memory>
#include "dcv_optionscfg/DCVOptions.h"

using namespace std;
using namespace LTXC;


const char* g_szTasksRootName = "All tasks";


//#define smcGUI_USE_ENABLE_vs_UTL_UDSTaskSetup_obj

// Task order definiiton funxtion used to sort loaded tasks
// The tasks/subgroups are sorted inside parent group according their "order" value 
// defined in the task definitions XML file. If multiple tasks/subgroups in the 
// same group have same order value they are sorted according their order
// in the global task list in the shared memory.
int CmpTaskDefOrder(SmcTaskDef** pTask1, SmcTaskDef** pTask2)
{
        smcASSERT(pTask1  &&  *pTask1);
        smcASSERT(pTask2  &&  *pTask2);
        smcASSERT((*pTask1)->m_pTaskDef);
        smcASSERT((*pTask2)->m_pTaskDef);

    if((*pTask1)->m_pTaskDef->GetOrder() == (*pTask2)->m_pTaskDef->GetOrder())
    {
            smcASSERT((*pTask1)->GetUDSTaskIndex() != (*pTask2)->GetUDSTaskIndex());
        return (*pTask1)->GetUDSTaskIndex() - (*pTask2)->GetUDSTaskIndex();
    }

    return (*pTask1)->m_pTaskDef->GetOrder() - (*pTask2)->m_pTaskDef->GetOrder();
}


int CmpTaskDefByHierLvl(SmcTaskDef** pTask1, SmcTaskDef** pTask2)
{
        smcASSERT(pTask1  &&  *pTask1);
        smcASSERT(pTask2  &&  *pTask2);

    int hrLvl1 = (*pTask1)->GetHierarchyLevel();
    int hrLvl2 = (*pTask2)->GetHierarchyLevel();
    if(hrLvl1 == hrLvl2)
    {
            smcASSERT((*pTask1)->GetFinalOrderIndex() != (*pTask2)->GetFinalOrderIndex());
        return (*pTask1)->GetFinalOrderIndex() - (*pTask2)->GetFinalOrderIndex();
    }

    // Higher level should come first
    return hrLvl2 - hrLvl1;
}


int CmpLoadboards(SmcLoadboardType** pLbd1, SmcLoadboardType** pLbd2)
{
        smcASSERT(pLbd1  &&  *pLbd1);
        smcASSERT(pLbd2  &&  *pLbd2);
        smcASSERT(SmcGuiDataManager::GetInstance());

    int ndxLbd1 = SmcGuiDataManager::GetInstance()->GetLoadboardNdx(*pLbd1);
        smcASSERT(ndxLbd1 >= 0);

    int ndxLbd2 = SmcGuiDataManager::GetInstance()->GetLoadboardNdx(*pLbd2);
        smcASSERT(ndxLbd1 >= 0);

    return ndxLbd1 - ndxLbd2;
}


wxString GetFormattedDuration(const timeval& tVal)
{
    wxString str;

    if(timerisset(&tVal))
    {
    
        int secs = tVal.tv_sec % 60;
        int mins = tVal.tv_sec / 60;
        int hours = mins / 60;
        mins = mins % 60;
    
        if(hours > 0)
        {
            str = wxString::Format("%02d:", hours);
        }
        else
        {
            str = "   ";
        }
    
        if(mins > 0)
        {
            str += wxString::Format("%02d:", mins);
        }
        else
        {
            str += "   ";
        }
    
        str += wxString::Format("%02d.%03lu", secs, (tVal.tv_usec / 1000));//32_to_64_porting
    }
    else
    {
        str = "-";
    }

    return str;
}

// defined in SmcHwNameDictionary.cpp
int ResolveCommaSeparatedStrings(const char* szTextWithCommas, wxArrayString& sarrTokens);


///////////////////////////////////////////////////////////////////////////////
// SmcLoadboardType implementation

const char* SmcLoadboardType::GetNiceName() const
{
    const char* ptr = m_strName.c_str();

#if 0
    // Make 'nice' name by cutting LTXC_PHX_... or LTXC_DMD_... or LTXC_... prefixes)
    //--------------------------------------------------------------------------------

    if(0 == strncmp(ptr, "LTXC_", 5))
    {
        ptr += 5;
    }

    if(0 == strncmp(ptr, "PHX_", 4))
    {
        ptr += 4;
    }
#endif

    return ptr;
}


void SmcLoadboardType::Select(bool bSelect)
{
    if(bSelect != IsSelected())
    {
#if SQCR_EMULATION
        m_bIsSelected = bSelect;
#else
        SmcLoadBoardsConfig::getInstance().loadboardSelect(m_strName, bSelect);
#endif
            smcASSERT(SmcSignalManager::GetInstance());
        SmcSignalManager::GetInstance()->SetLoadbrdSelectionChanged(this, bSelect);
    }
}


bool SmcLoadboardType::IsSelected() const
{   
#if SQCR_EMULATION
    return m_bIsSelected;
#else
    return SmcLoadBoardsConfig::getInstance().isLoadboardSelected(m_strName);
#endif
}


void SmcLoadboardType::Activate()
{
    ++m_actRefCnt;

    // No necessity for a special signal. Boards are activated or desactivated
    // only when instrument type is activated/desactivated. Proper signal shuoud be on already.

//    if(m_actRefCnt++ == 0)
//    {
//            smcASSERT(SmcSignalManager::GetInstance());
//        SmcSignalManager::GetInstance()->SetInstrSelectionChanged(this, true);
//    }
}


// If bUnconditionally == true  resets 'm_selRefCnt' instead of decrementing it
void SmcLoadboardType::Desactivate(bool bUnconditionally /*false*/)
{
    if(m_actRefCnt > 0)
    {
        if(bUnconditionally)
            m_actRefCnt = 1;

        if(--m_actRefCnt == 0)
        {
            // Unselect before desactivating
            if(IsSelected())
            {
                    smcASSERT(SmcGuiDataManager::GetInstance());
                SmcGuiDataManager::GetInstance()->SelectLoadboard(this,false);
            }

            // No necessity for a special signal. Boards are activated or desactivated
            // only when instrument type is activated/desactivated. Proper signal shuoud be on already.

//                smcASSERT(SmcSignalManager::GetInstance());
//            SmcSignalManager::GetInstance()->SetInstrSelectionChanged(this, false);
        }
    }
}

///////////////////////////////////////////////////////////////////////////////
// SmcInstrType implementation

SmcInstrType::SmcInstrType(const char* szName)
  : m_strName(szName)
  , m_selRefCnt(0)
  , m_bCalConditionReady(false)
{
        smcASSERT(SmcHwNameDictionary::GetInstance());
    const char* szLocalName = SmcHwNameDictionary::GetInstance()->GetShortInstrumentName(szName);
    if(szLocalName)
    {
        m_strLocalName = szLocalName;
    }
}

const char*  SmcInstrType::GetNiceName() const
{
    const char* ptr = m_strName.c_str();

    // m_strLocalName does not contain vendor name
    if(!m_strLocalName.empty())
    {
        ptr = m_strLocalName.c_str();
    
        // Make 'nice' name by cutting LTXC_PHX_... or LTXC_DMD_... or LTXC_... prefixes)
        //--------------------------------------------------------------------------------

//        if(0 == strncmp(ptr, "LTXC_", 5))
//        {
//            ptr += 5;
//        }

        if(0 == strncmp(ptr, "PHX_", 4))
        {
            ptr += 4;
        }
        else if(0 == strncmp(ptr, "DMD_", 4))
        {
            ptr += 4;
        }
        if(ptr[1] == 'X'  &&  ptr[2] == '_')
        {
            if(*ptr == 'E'  ||  *ptr == 'M'   ||   *ptr == 'L')
            {
                ptr += 3;
            }
        }
    }

    return ptr;
}



void SmcInstrType::Select()
{
    if(m_selRefCnt++ == 0)
    {
        SmcLoadboardType* pLoadboard;
        SmcGuiDataManager* pDataMan = SmcGuiDataManager::GetInstance();
            smcASSERT(pDataMan);
        // Activate proper loadboards
        size_t n = m_arrLoadboardRefs.GetCount();
            smcASSERT(n == pDataMan->GetLoadboardsCount());

        while(n--)
        {
            if(m_arrLoadboardRefs[n])
            {
                pLoadboard = pDataMan->GetLoadboard(n);
                   smcASSERT(pLoadboard);

                pLoadboard->Activate();
            }
        }

            smcASSERT(SmcSignalManager::GetInstance());
        SmcSignalManager::GetInstance()->SetInstrSelectionChanged(this, true);
    }
}


// If bUnconditionally == true  resets 'm_selRefCnt' instead of decrementing it
void SmcInstrType::Unselect(bool bUnconditionally /*false*/)
{
    if(m_selRefCnt > 0)
    {
        if(bUnconditionally)
            m_selRefCnt = 1;

        if(--m_selRefCnt == 0)
        {
            SmcLoadboardType* pLoadboard;
            SmcGuiDataManager* pDataMan = SmcGuiDataManager::GetInstance();
                smcASSERT(pDataMan);

            // Desactivate proper loadboards
            size_t n = m_arrLoadboardRefs.GetCount();
                smcASSERT(n == pDataMan->GetLoadboardsCount());

            while(n--)
            {
                if(m_arrLoadboardRefs[n])
                {
                    pLoadboard = pDataMan->GetLoadboard(n);
                       smcASSERT(pLoadboard);

                    pLoadboard->Desactivate(false);
                }
            }

                smcASSERT(SmcSignalManager::GetInstance());
            SmcSignalManager::GetInstance()->SetInstrSelectionChanged(this, false);
        }
    }
}


int SmcInstrType::AddLoadboard(SmcLoadboardType* pLoadboard)
{
        smcASSERT(SmcGuiDataManager::GetInstance());
    int ndx = SmcGuiDataManager::GetInstance()->GetLoadboardNdx(pLoadboard);

    if(ndx >= 0)
    {
        return AddLoadboard(ndx);
    }

    return -1;
}


int SmcInstrType::AddLoadboard(const size_t ndxLoadboard)
{
    if(m_arrLoadboardRefs.IsEmpty())
    {
        InitLoadboardCounter();
    }

    if(ndxLoadboard < m_arrLoadboardRefs.GetCount())
    {
        // Activate loadboard if added the first time and this instrument type is selected
        if(0 == m_arrLoadboardRefs[ndxLoadboard]    &&   IsSelected())
        {
                smcASSERT(SmcGuiDataManager::GetInstance());
            SmcLoadboardType* pLoadboard = SmcGuiDataManager::GetInstance()->GetLoadboard(ndxLoadboard);
                smcASSERT(pLoadboard);
            pLoadboard->Activate();
        }

        return ++m_arrLoadboardRefs[ndxLoadboard];
    }

    return -1;
}


#ifdef UNUSED_SMC_CODE
bool SmcInstrType::RemoveLoadboard(SmcLoadboardType* pLoadboard)
{
        smcASSERT(SmcGuiDataManager::GetInstance());
    int ndx = SmcGuiDataManager::GetInstance()->GetLoadboardNdx(pLoadboard);
    
    if(ndx >= 0)
    {
        return RemoveLoadboard(ndx);
    }
    
    return true; // Always return "removed" for invalid loadboard
}
#endif // UNUSED_SMC_CODE


#ifdef UNUSED_SMC_CODE
bool SmcInstrType::RemoveLoadboard(const size_t ndxLoadboard)
{
    if(ndxLoadboard < m_arrLoadboardRefs.GetCount())
    {
        if(m_arrLoadboardRefs[ndxLoadboard] > 0)
        {
            return (--m_arrLoadboardRefs[ndxLoadboard] == 0);
        }
    }

    return true; // Always return "removed" for invalid loadboard
}
#endif // UNUSED_SMC_CODE


void SmcInstrType::SelectAllLoadboards() const
{
    SmcGuiDataManager* pDataManager = SmcGuiDataManager::GetInstance();
        smcASSERT(pDataManager);

    int n = pDataManager->GetLoadboardsCount();
        smcASSERT(n == m_arrLoadboardRefs.GetCount());

    SmcLoadboardType* pLoadboard;
    while(n--)
    {
        if(m_arrLoadboardRefs[n])
        {
            pLoadboard = pDataManager->GetLoadboard(n);
                smcASSERT(pLoadboard);
            pDataManager->SelectLoadboard(pLoadboard, true);
        }
    }
}


void SmcInstrType::InitLoadboardCounter()
{
        smcASSERT(SmcGuiDataManager::GetInstance());
    m_arrLoadboardRefs.Empty();
    m_arrLoadboardRefs.Add(0, SmcGuiDataManager::GetInstance()->GetLoadboardsCount());
}


bool SmcInstrType::HasTargetTasks() const
{
    size_t n = m_arrLoadboardRefs.GetCount();

    while(n--)
    {
        if(m_arrLoadboardRefs[n] > 0)
        {
            return true;
        }
    }

    return false;
}


void SmcInstrType::CheckCalCondition()
{
    if(!SmcRoleManager::getInstance().IsFeatureAllowed(eCalibrationTasks)) 
    {
        m_bCalConditionReady = true;
        return;
    }

    SmcGuiDataManager* pDataMan = SmcGuiDataManager::GetInstance();
        smcASSERT(pDataMan);

    SmcLoadboardType* pLoadboard;
    SmcArrayLoadbrdTypes arrLoadboards;
    size_t n = m_arrLoadboardRefs.GetCount();

    while(n--)
    {
        if(m_arrLoadboardRefs[n] > 0)
        {
            pLoadboard = pDataMan->GetLoadboard(n);
            arrLoadboards.Add(pLoadboard);
        }
    }

    SmcTaskDef* pRoot = pDataMan->GetTasksRoot();
    m_bCalConditionReady = pRoot->CheckCalTasksLoadboardsState(arrLoadboards, this);
    arrLoadboards.Clear();
}


#ifdef UNUSED_SMC_CODE
void SmcInstrType::debugDumpRelatedLoadboards() const
{
        smcASSERT(SmcGuiDataManager::GetInstance());
    SmcLoadboardType* pLoadboard;
    wxString strDump(m_strName);
    strDump << " - Loadboards\n";
    size_t n = m_arrLoadboardRefs.GetCount();
    if(n == 0)
    {
        strDump << "    (none)\n";
    }
    else
    {
        for(size_t i = 0;   i < n;   ++i)
        {
            if(m_arrLoadboardRefs[i] > 0)
            {
                pLoadboard = SmcGuiDataManager::GetInstance()->GetLoadboard(i);
                    smcASSERT(pLoadboard);
                strDump << "    " << pLoadboard->GetName()
                        << " - "  << (pLoadboard->IsActive() ? "active" : "inactive")
                        << ", "   << (pLoadboard->IsSelected() ? "selected" : "not selected") << '\n';
            }
        }
    }

    fprintf(stderr, strDump.c_str());
}
#endif // UNUSED_SMC_CODE

///////////////////////////////////////////////////////////////////////////////
// SmcInventoryEntry implementation

#ifdef UNUSED_SMC_CODE
SmcInventoryEntry::SmcInventoryEntry()
    : m_idCage(-1)
    , m_idSlot(-1)
    , m_pInstrType(NULL)
//    , m_status(IMGID_NONE)
//    , m_selRefCnt(0)
{
        smcASSERT(!m_idTreeItem.IsOk());
}
#endif // UNUSED_SMC_CODE


SmcInventoryEntry::SmcInventoryEntry(const int cage, const int slot, SmcInstrType* pInstrType,
                  const char* szPartNmb, const char* szSerNmb)
    : m_idCage(cage)
    , m_idSlot(slot)
    , m_pInstrType(pInstrType)
    , m_strPartNmb(szPartNmb)
    , m_strSerNmb(szSerNmb)
	, m_state(ST_NONE)
//    , m_status(IMGID_NONE)
//    , m_chkStatus(wxCHK_UNCHECKED)
//    , m_selRefCnt(0)
{
}


SmcInventoryEntry::~SmcInventoryEntry()
{
    smcASSERT(!m_idTreeItem.IsOk());
}

// returns mask of diffs for slot (0x01), cage (0x02), instr (0x04), part# (0x08), Ser# (0x10). 
// returns 0 if no diffa detected.
unsigned int SmcInventoryEntry::HasSame(const int cage, const int slot, SmcInstrType* pInstrType,
                                const char* szPartNmb, const char* szSerNmb) const
{
    unsigned int mask = 0;

    if(m_idSlot != slot)
        mask |= 0x01;

    if(m_idCage != cage)
    {
        mask |= 0x02;
    }

    if(m_pInstrType != pInstrType)
    {
        mask |= 0x04;
    }

    if(m_strPartNmb.CmpNoCase(szPartNmb))
    {
        mask |= 0x08;
    }

    if(m_strSerNmb.CmpNoCase(szSerNmb))
    {
        mask |= 0x10;
    }

    return mask;
}


bool SmcInventoryEntry::operator==(const SmcInventoryEntry& other) const
{
    return (0 == other.HasSame(m_idCage, m_idSlot, m_pInstrType, m_strPartNmb.c_str(), m_strSerNmb.c_str()));
}


#if 0
const char* SmcInventoryEntry::GetPartNmb() const
{
    static wxString strPartNmb;

    if(IsSlot())
    {
        wxString strDummy;
    
        SmcTesterConfig::getInstance().getSlotInstrInfo(m_idCage, m_idSlot, strDummy, strPartNmb, strDummy);

        return strPartNmb.c_str();
    }

    return "";
}


const char* SmcInventoryEntry::GetSerialNmb() const
{
    static wxString strSerNmb;
    if(IsSlot())
    {
        wxString strDummy;
    
        SmcTesterConfig::getInstance().getSlotInstrInfo(m_idCage, m_idSlot, strDummy, strDummy, strSerNmb);
    
        return strSerNmb.c_str();
    }

    return "";
}
#endif


int SmcInventoryEntry::GetCheckState() const
{
    if(IsSlot())
    {
            smcASSERT(m_idCage >= 0    &&   m_idSlot >= 0);
        return (SmcTesterConfig::getInstance().isSlotSelected(m_idCage, m_idSlot)   ?   wxCHK_CHECKED : wxCHK_UNCHECKED);
    }

    // Currently GetCheckState() is not really called to decide the state for the group
    return wxCHK_UNDETERMINED;
}

SmcInventoryEntry::EState SmcInventoryEntry::InitInvState()
{
        smcASSERT(SmcGuiDataManager::GetInstance());

    m_state = ST_NONE;

    if(IsSlot())
    {
        SmcTaskDef* pTaskRoot = SmcGuiDataManager::GetInstance()->GetTasksRoot();
            smcASSERT(pTaskRoot);

		if (pTaskRoot->HasExpiredCalibration(this, false))
			m_state = EState(m_state | ST_EXP_CAL);

		if (pTaskRoot->HasFailsInPdb(this, false))
			m_state = EState(m_state | ST_FAIL);

		if (!SmcTesterConfig::getInstance().IsSlotAllPinsSelected(m_idSlot))
			m_state = EState(m_state | ST_SOME_PINS);

		if (SmcTesterConfig::getInstance().isSlotSelected(m_idCage, m_idSlot))
			m_state = EState(m_state | ST_CHK);
    }

    return m_state;
}


bool SmcInventoryEntry::Select(bool bSelect)
{
    int newChkState;
    bool bReturn = false;


    if(IsSlot())
    {
        // Slot entries can not have wxUNDETERMINED state
        newChkState = (bSelect  ?  wxCHK_CHECKED  :  wxCHK_UNCHECKED);
        int oldChkState = GetCheckState();

            smcASSERT(m_pInstrType);

        // Change the status only if necessary
        if(newChkState != oldChkState)
        {
            if(newChkState == wxCHK_CHECKED)
            {
                if(!SmcTesterConfig::getInstance().IsSlotPinGroupExist(GetSlot())
                   &&  m_pInstrType->HasTargetTasks())
                {
                        smcASSERT(SmcSlotEmptyPinSetDetector::GetInstance());
                    SmcSlotEmptyPinSetDetector::GetInstance()->ReportEmptySlot(GetSlot());

                    // Force 'bad slot' to be unselected (ERT 142414)
                    newChkState = wxCHK_UNCHECKED;
                    bSelect = false;
                }
                else
                {
                    m_pInstrType->Select();
                    bReturn = true;
                }
            }
            else
            {
                    smcASSERT(newChkState == wxCHK_UNCHECKED);
                m_pInstrType->Unselect();
                bReturn = true;
            }

            //m_chkStatus = newChkState;
            SmcTesterConfig::getInstance().slotSelect(m_idCage, m_idSlot, bSelect);

                smcASSERT(SmcSignalManager::GetInstance());
            SmcSignalManager::GetInstance()->SetSlotSelectionChanged(this, newChkState == wxCHK_CHECKED);
        }

        // Changing check mark in a tree will be done in SmcTaskSelWnd::GetInstance()->GetHwCfgTreeCtrl()
        // object when it receives smcSig_SlotSelectionChanged signal
    }
    else // i.e. for node items
    {
            smcASSERT(false); // not supposed to be called for node items
/*
            // Select/Unselect all children entries
            SmcInventoryEntry* pChild;
            void* cookie;
            wxTreeItemId idTree = pTree->GetFirstChild(m_idTreeItem, cookie);
            while(idTree.IsOk())
            {
                pChild = pTree->GetInventoryEntry(idTree);
                    smcASSERT(pChild);

                pChild->Select(bSelect);

                idTree = pTree->GetNextChild(m_idTreeItem, cookie);
            }
*/
    }

    return bReturn;
}


void SmcInventoryEntry::SetTreeItemId(const wxTreeItemId& treeItemId)
{  
    m_idTreeItem = treeItemId;

    // The following seems to be redundant at the moment, but keep the commented code. We may still happen to need this.
//    if(m_idTreeItem.IsOk())
//    {
//            smcASSERT(SmcTaskSelWnd::GetInstance()->GetHwCfgTreeCtrl());
//        SmcTaskSelWnd::GetInstance()->GetHwCfgTreeCtrl()->SetItemPureImage(m_idTreeItem, GetStatus());
//    }
}


/*
void SmcInventoryEntry::UpdateSelectionState()
{
    if(IsSlot())
        return;   // This function has sense for node entries only

    if(m_idTreeItem.IsOk())
    {
            smcASSERT(SmcTaskSelWnd::GetInstance());

        int childStat;

        bool bAllSelected = true;
        bool bNoneSelected = true;

        SmcHwCfgTreeCtrl* pTree = SmcTaskSelWnd::GetInstance()->GetHwCfgTreeCtrl();

            smcASSERT(pTree);  // If m_idTreeItem.IsOk() the tree is supposed to be there

        // Take existing status
        int status = m_status;
            smcASSERT(m_status == pTree->GetItemImage(m_idTreeItem));

        // Check all children entries
        void* cookie;
        wxTreeItemId idTree = pTree->GetFirstChild(m_idTreeItem, cookie);
        while(idTree.IsOk())
        {
            childStat = (IMGID_CHK  |  IMGID_CHK_SOME)  &  pTree->GetItemImage(idTree);

            if(childStat == IMGID_CHK_SOME)
            {
                bAllSelected = bNoneSelected = false;
                break;
            }
            else if(childStat == IMGID_CHK)
            {
                bNoneSelected = false;
            }
            else
            {
                    smcASSERT(childStat == 0);
                bAllSelected = false;
            }

            idTree = pTree->GetNextChild(m_idTreeItem, cookie);
        }
            smcASSERT( ! (bAllSelected  &&  bNoneSelected) );

        // Forse proper selection status
        if(bAllSelected)
        {
            // Forse selection bits to IMGID_CHK
            status |= IMGID_CHK;
            status &= ~IMGID_CHK_SOME;
        }
        else if(bNoneSelected)
        {
            // Forse selection bits to IMGID_NONE 
            status &= ~(IMGID_CHK  |  IMGID_CHK_SOME);
        }
        else
        {
            // Forse selection bits to IMGID_CHK_SOME
            status &= ~IMGID_CHK;
            status |= IMGID_CHK_SOME;
        }

        // Adjust current status if necessary
        SetStatus(status);
    }
}
*/


int CmpInventoryEntries(SmcInventoryEntry** pEntry1, SmcInventoryEntry** pEntry2)
{
        smcASSERT(pEntry1  &&  *pEntry1);
        smcASSERT(pEntry2  &&  *pEntry2);

    if(*pEntry1 == SMC::UTILITY_FAKE_PTR)
    {
        if(*pEntry2 == SMC::UTILITY_FAKE_PTR)
        {
            return 0;
        }

        return -1;
    }
    else if(*pEntry2 == SMC::UTILITY_FAKE_PTR)
    {
        return 1;
    }
    else if((*pEntry1)->GetCage() == (*pEntry2)->GetCage())
    {
            smcASSERT((*pEntry1)->GetSlot() != (*pEntry2)->GetSlot());
        return (*pEntry1)->GetSlot() - (*pEntry2)->GetSlot();
    }

    return (*pEntry1)->GetCage() - (*pEntry2)->GetCage();
}


///////////////////////////////////////////////////////////////////////////////
// SmcGuiDataManager implementation


SmcGuiDataManager* SmcGuiDataManager::ms_pThis = NULL;
bool SmcGuiDataManager::ms_bFactoryMode = false;
bool SmcGuiDataManager::ms_bCharacterizationMode = false;
bool SmcGuiDataManager::ms_bToolsMode = false;
bool SmcGuiDataManager::ms_bDisplayAllIfTophatMode = false;
bool SmcGuiDataManager::ms_bTophatPresent = false;

SmcTaskDef** SmcGuiDataManager::ms_parrIndexToTaskBuffer = NULL;

// This EmptyTreeId should always stay uninitialized
wxTreeItemId SMC::smcEmptyTreeId;


// Predefined attributes support
//==================================
static const char* gs_szCalibration      = "Calibration";
static const char* gs_szVerification     = "Verify";
static const char* gs_szChecker          = "Check";
static const char* gs_szUtility          = "Utility";
static const char* gs_szMandatory        = "Mandatory";
static const char* gs_szInternalService  = "Hidden";
static const char* gs_szEngineering      = "Engineering";
static const char* gs_szFactory          = "Factory";
static const char* gs_szCharacterization = "Characterization";
static const char* gs_szTool             = "Tool";
static const char* gs_szTopHat           = "Tophat";
static const char* gs_szTophatNoDisplay  = "Tophat_No_Display";
static const char* gs_szConnect_ck       = "Connect_ck";


//#define SMC_SIMULATE_ATTRIBUTES


SmcGuiDataManager::SmcGuiDataManager()
    : m_maxCageId(0)
    , m_nCages(0)
    , m_totalAttrPresenceIndicator(0)
    , m_pRootTaskDef(NULL)
    , m_parrFinalNdxToTaskPtr(NULL)
    , m_parrUdsIndexToTaskPtr(NULL)
    , m_maxGlobTaskLstNdx(0)
    , m_maskDetailTaskShown(0) 
    , m_pDetailShownTask(NULL)
    , m_currLoopShown(-1)
    , m_nLoopsSet(1)
    , m_ndxCurrLoop(-1)
    , m_pCurrentlyRunningTask(NULL)
    , m_pTaskStartTime(NULL)
    , m_bViewCurrRunningTask(true)
    , m_pSignalManager(NULL)
    , m_findSourceType(0)
    , m_ndxCurrFindOkTask(-1)
{
        smcASSERT(ms_pThis == NULL);

    ms_pThis = this;

    m_pSignalManager = new SmcSignalManager();
}


SmcGuiDataManager::~SmcGuiDataManager()
{
    ClearHwEntries(false);
    ClearLoadboards();

    ms_pThis = NULL;

    delete m_pRootTaskDef;
    delete m_pSignalManager;

    free(m_parrUdsIndexToTaskPtr);

    free(ms_parrIndexToTaskBuffer);
    ms_parrIndexToTaskBuffer = NULL;
}


void SmcGuiDataManager::ClearLoadboards()
{
    size_t n = m_arrLoadboardTypes.GetCount();
    while(n--)
    {
        delete m_arrLoadboardTypes[n];
    }
    m_arrLoadboardTypes.Clear();
}


const int SmcGuiDataManager::GetLoadboardNdx(const SmcLoadboardType* pLoadboard) const
{
    int n = m_arrLoadboardTypes.GetCount();
    while(n--)
    {
        if(pLoadboard == m_arrLoadboardTypes[n])
           break;
    }

    return n;
}


const int SmcGuiDataManager::GetLoadboardNdx(const char* szName) const
{
    if(szName == NULL   ||   *szName == '\0')
    {
        szName = SmcLoadboard::m_szLbOptional;
    }

    int n = m_arrLoadboardTypes.GetCount();
    while(n--)
    {
        if(0 == ::wxStricmp(szName, m_arrLoadboardTypes[n]->GetName()))
           break;
    }
    
    return n;
}


#ifdef UNUSED_SMC_CODE
const char* SmcGuiDataManager::GetLoadboardNameFromNdx(const int ndx) const
{
    if(0 <= ndx   &&   ndx < m_arrLoadboardTypes.GetCount())
        return m_arrLoadboardTypes[ndx]->GetName();

    return NULL;
}
#endif // UNUSED_SMC_CODE


SmcLoadboardType* SmcGuiDataManager::GetLoadboard(const char* szName) const
{
    int ndx = GetLoadboardNdx(szName);
    if(ndx >= 0)
        return m_arrLoadboardTypes[ndx];
  
    return NULL;
}


size_t SmcGuiDataManager::AddLoadboard(const char* szLoadboardName)
{
    int ndx = GetLoadboardNdx(szLoadboardName);
    if(ndx < 0)
    {
        SmcLoadboardType* pNewLoadBoard = new SmcLoadboardType(szLoadboardName);

        m_arrLoadboardTypes.Add(pNewLoadBoard);

        ndx = m_arrLoadboardTypes.GetCount() - 1;
    }

    return ndx;
}


#ifdef UNUSED_SMC_CODE
void SmcGuiDataManager::CollectLoadboards(const char* szTaskLoadboardsSet)
{
    if(szTaskLoadboardsSet   &&   *szTaskLoadboardsSet)
    {
        wxArrayString sarrLoadboards;
        size_t i, nLoadboards = ::ResolveCommaSeparatedStrings(szTaskLoadboardsSet, sarrLoadboards);

        for(i = 0;   i < nLoadboards;   ++i)
        {
            AddLoadboard(sarrLoadboards[i].c_str());
        }
    }
}
#endif // UNUSED_SMC_CODE


void SmcGuiDataManager::InitLoadboards()
{
    SmcLoadboardType* pLoadboard;
    size_t i, nLoadboards;

#if SQCR_EMULATION
    // First sort loadboards
    //======================

    nLoadboards = m_arrLoadboardTypes.GetCount();
    wxArrayString sarrLoadboards;

    for(i = 2;   i < nLoadboards;   ++i)
    {
        sarrLoadboards.Add(m_arrLoadboardTypes[i]->GetName());
    }

    // Sort names' array
    sarrLoadboards.Sort();

    // Now sort loadboard pointers (except "optonal" and"removed" to a new array 'arrHelper'
    nLoadboards -= 2;
    SmcArrayLoadbrdTypes arrHelper;
    arrHelper.Add(NULL, nLoadboards);
        smcASSERT(nLoadboards == sarrLoadboards.GetCount());

    for(i = 0;   i < nLoadboards;   ++i)
    {
        pLoadboard = GetLoadboard(sarrLoadboards[i].c_str());
            smcASSERT(pLoadboard);
        arrHelper[i] = pLoadboard;
    }

    // Copy pointers from sorted 'arrHelper' to 'm_arrLoadboardTypes'
    for(i = 0;   i < nLoadboards;   ++i)
    {
        m_arrLoadboardTypes[i+2] = arrHelper[i];
    }

    arrHelper.Clear();
    sarrLoadboards.Clear();

#else
        smcASSERT(m_arrLoadboardTypes.IsEmpty());

    wxArrayString sarrLoadboards;
    SmcLoadBoardsConfig::getInstance().loadboardsDispLst(sarrLoadboards);

    nLoadboards = sarrLoadboards.GetCount();
    for(i = 0;   i < nLoadboards;   ++i)
    {
        AddLoadboard(sarrLoadboards[i].c_str());
    }

#endif

    // Initialize instrument types'loadboards part
    i = m_arrInstrTypes.GetCount();
    while(i--)
    {
        m_arrInstrTypes[i]->InitLoadboardCounter();
    }
    
    // At this point 'GetTasksRoot()' is not valid yet
#if 0
    // Now init all loadboard task with necessary links
    SmcTaskDef* pTask = GetTasksRoot();
    if(pTask)
    {
//        SharedMemory::lock shmLock;
//        UDS::UTL_UDSGlobalTaskList* globalTaskList = EV_CURTP->GetUDSGlobalTaskList();
//        if(globalTaskList)
//        {
            pTask->InitLoadboards();
//        }
    }
#endif
}


void SmcGuiDataManager::SelectLoadboard(SmcLoadboardType* pLoadboard, bool bSelect)
{
    pLoadboard->Select(bSelect);

    if(SmcRoleManager::getInstance().IsFeatureAllowed(eCalibrationTasks))
    {
        UpdateCalTasksCondition();
    }
}


void SmcGuiDataManager::UpdateCalTasksCondition() const //int ndx)
{
    size_t n = m_arrInstrTypes.GetCount();
    while(n--)
    {
        m_arrInstrTypes[n]->CheckCalCondition(); //ndx);
    }
}


void SmcGuiDataManager::SelectLoadboard(size_t ndxLoadboard, bool bSelect)
{
    SmcLoadboardType* pLoadboard = GetLoadboard(ndxLoadboard);
        smcASSERT(pLoadboard);
    SelectLoadboard(pLoadboard, bSelect);
}


bool SmcGuiDataManager::HasValidTaskUsingLoadboard(const SmcLoadboardType* pLoadboard) const
{
    if(m_pRootTaskDef)
    {
        return m_pRootTaskDef->WorksForLoadboard(pLoadboard);
    }

    return false;
}


#if 0
int SmcGuiDataManager::BuildLoadboardTypeTree(SmcLoadbrdTreeCtrl* pTree)
{
    pTree->DetachLoadboards();

    wxTreeItemId idRoot = pTree->GetRootItem();
    if(idRoot.IsOk())
    {
        pTree->DeleteChildren(idRoot);
    }
    else
    {
        idRoot = pTree->AddLoadboard(NULL);  // Add root node
    }

    wxTreeItemId idLbrd;
    SmcLoadboardType* pLoadboard;
    size_t n = m_arrLoadboardTypes.GetCount();
    for(size_t i = 0;   i < n;   ++i)
    {
        pLoadboard = m_arrLoadboardTypes[i];

        if(pLoadboard->IsSelected())
        {
            idLbrd = pTree->AddLoadboard(pLoadboard);
        }
    }

    pTree->UpdateNodeIconsCheckState(idRoot);

    return 0;
}
#endif

int SmcGuiDataManager::LoadHwInventoryCfg()
{
    // Clean up previous data if any
    ClearHwEntries(false);

    SmcTesterConfig& hwCfg = SmcTesterConfig::getInstance();

    ArrayOfUInts arrCages;
    ArrayOfUInts arrSlots;
    hwCfg.getTesterCages(arrCages);


    int ndxSlot, nSlots, ndxCage, nCages;
    m_nCages = arrCages.GetCount();
    unsigned int idCage, idSlot;

    wxString strName;
    wxString strPartNmb;
    wxString strSerNmb;

    SmcInstrType* pInstrType = NULL;


    for(ndxCage = 0;    ndxCage < m_nCages;    ++ndxCage)
    {
        idCage = arrCages[ndxCage];

        if(m_maxCageId < idCage)
            m_maxCageId = idCage;

        hwCfg.getTesterCageSlots(idCage, arrSlots);

        nSlots = arrSlots.GetCount();

        for(ndxSlot = 0;   ndxSlot < nSlots;   ++ndxSlot)
        {
            idSlot = arrSlots[ndxSlot];

            hwCfg.getSlotInstrInfo(idCage, idSlot, strName, strPartNmb, strSerNmb);

            // hwCfg.getTesterCageSlots() is supposed to return only non-empty slots
                smcASSERT(!strName.IsEmpty());

            pInstrType = GetInstrType(strName.c_str());
            if(pInstrType == NULL)
            {
                pInstrType = new SmcInstrType(strName.c_str());
                m_arrInstrTypes.Add(pInstrType);
            }

            m_arrHwSlotEntries.Add(new SmcInventoryEntry(idCage, idSlot, pInstrType, 
                                                         strPartNmb.c_str(), strSerNmb.c_str()));
        }
    }

    m_arrHwSlotEntries.Sort(CmpInventoryEntries);
    
    UpdateTophatPresent();
    
    // The SmcTesterConfig object is supposed to have taken care for slots initial selection state
    // upon creation. So, update instrument's selection state.

    // Initially select all slots

    SmcInventoryEntry* pSlotEntry;
    nSlots = m_arrHwSlotEntries.GetCount();
    for(ndxSlot = 0;   ndxSlot < nSlots;   ++ndxSlot)
    {
        pSlotEntry = m_arrHwSlotEntries[ndxSlot];
            smcASSERT(pSlotEntry);
        if(wxCHK_CHECKED == pSlotEntry->GetCheckState())
        {
                smcASSERT(pSlotEntry->GetInstrument());
            pSlotEntry->GetInstrument()->Select(); //true);
        }
    }
    
    return 0;
}



bool SmcGuiDataManager::UpdateHwInventoryCfg()
{
    SmcTesterConfig& hwCfg = SmcTesterConfig::getInstance();

    ArrayOfUInts arrCages;
    ArrayOfUInts arrSlots;
    hwCfg.getTesterCages(arrCages);

    int ndxSlot, nSlots, ndxCage, ndx;
    // Cage number may change if there is a cage with only loadboard(s), 
    // and it is (they are) selected/unselected
    m_nCages = arrCages.GetCount();

    unsigned int idCage, idSlot, maskDiff;

    wxString strName;
    wxString strPartNmb;
    wxString strSerNmb;

    SmcArraySlotEntries arrSlotsRemoved;
    SmcArraySlotEntries arrSlotsAdded;
    SmcArraySlotEntries arrSlotsChanged;

    SmcInstrType* pInstrType = NULL;
    SmcInventoryEntry* pSlot = NULL;

    SmcSignalManager* pSignalManager = SmcSignalManager::GetInstance();
        smcASSERT(pSignalManager);

    // Create a copy of m_arrHwSlotEntries in arrSlotsRemoved
    nSlots = m_arrHwSlotEntries.GetCount();
    arrSlotsRemoved.Add(NULL, nSlots);
    for(ndxSlot = 0;   ndxSlot < nSlots;   ++ndxSlot)
    {
        arrSlotsRemoved[ndxSlot] = m_arrHwSlotEntries[ndxSlot];
    }

    // 'm_maxCageId' needs to be updated
    m_maxCageId = 0;

    for(ndxCage = 0;    ndxCage < m_nCages;    ++ndxCage)
    {
        idCage = arrCages[ndxCage];

        if(m_maxCageId < idCage)
            m_maxCageId = idCage;

        hwCfg.getTesterCageSlots(idCage, arrSlots);

        nSlots = arrSlots.GetCount();

        for(ndxSlot = 0;   ndxSlot < nSlots;   ++ndxSlot)
        {
            idSlot = arrSlots[ndxSlot];

            hwCfg.getSlotInstrInfo(idCage, idSlot, strName, strPartNmb, strSerNmb);

            // hwCfg.getTesterCageSlots() is supposed to return only non-empty slots
                smcASSERT(!strName.IsEmpty());

            pInstrType = GetInstrType(strName.c_str());
            if(pInstrType == NULL)
            {
                // Add instument type if it is new
                pInstrType = new SmcInstrType(strName.c_str());
                pInstrType->InitLoadboardCounter();
                m_arrInstrTypes.Add(pInstrType);
            }

            ndx = GetSlotObjNdx(idSlot);
            if(ndx < 0)
            {
                pSlot = new SmcInventoryEntry(idCage, idSlot, pInstrType, strPartNmb.c_str(), strSerNmb.c_str());
                arrSlotsAdded.Add(pSlot);
                // Signal about it
                pSignalManager->SetHwCfgSlotAdded(pSlot);
            }
            else
            {
                pSlot = m_arrHwSlotEntries[ndx];
                maskDiff = pSlot->HasSame(idCage, idSlot, pInstrType, strPartNmb.c_str(), strSerNmb.c_str());
                if(maskDiff)
                {
                        smcASSERT(!pSlot->GetInstrument()->HasTargetTasks()); // We expect only loadboards change

                    pSlot->SetInstrument(pInstrType);
                    pSlot->SetCage(idCage);
                    pSlot->SetSlot(idSlot);
                    pSlot->SetPartNmb(strPartNmb.c_str());
                    pSlot->SetSerialNmb(strSerNmb.c_str());

                    arrSlotsChanged.Add(pSlot);
                    // Signal about it
                    pSignalManager->SetHwCfgSlotChanged(pSlot, maskDiff);
                }
                arrSlotsRemoved[ndx] = NULL;
            }
        }
    }

    // Now extract removed slots if any
    //----------------------------------
        smcASSERT(arrSlotsRemoved.GetCount() == m_arrHwSlotEntries.GetCount());
    ndx = nSlots = arrSlotsRemoved.GetCount();

    // Remove pointers of removed slots from 'm_arrHwSlotEntries'
    while(ndx--)
    {
        pSlot = arrSlotsRemoved[ndx];
        if(pSlot)
        {
                smcASSERT(!pSlot->GetInstrument()->HasTargetTasks()); // We expect only loadboards change
            // Signal about it
            pSignalManager->SetHwCfgSlotRemoved(pSlot);

            m_arrHwSlotEntries.RemoveAt(ndx);
        }
    }

    // Remove 'holes' in 'arrSlotsRemoved' (i.e compress it)
    ndx = 0;
    for(ndxSlot = 0;   ndxSlot < nSlots;   ++ndxSlot)
    {
        pSlot = arrSlotsRemoved[ndxSlot];
        if(pSlot   &&   ndx < ndxSlot)
        {
            arrSlotsRemoved[ndx++] = pSlot;
        }
    }

    // Remove the 'tail' of 'arrSlotsRemoved' after compression
    if(ndx > 0)
    {
        arrSlotsRemoved.RemoveAt(ndx, nSlots - ndx);
    }

    // Add all newly added hardware (if any)
    nSlots = arrSlotsAdded.GetCount();
    for(ndxSlot = 0;   ndxSlot < nSlots;   ++ndxSlot)
    {
        m_arrHwSlotEntries.Add(arrSlotsAdded[ndxSlot]);
    }

    // Sort 'm_arrHwSlotEntries' if changed
    if(arrSlotsRemoved.GetCount()  ||  arrSlotsAdded.GetCount())
    {
        m_arrHwSlotEntries.Sort(CmpInventoryEntries);
    }
    else if(0 == arrSlotsChanged.GetCount())
    {
        // No changes detected. Return 'false'
        return false;
    }

    return true;
}


// Update selection state of GUI objcts base on info from SmcTesterConfig
void SmcGuiDataManager::UpdateSlotsSelectionState(bool bTryToPreserveLoadboardSelection)
{
    size_t i, n;
    wxArrayInt arrLoadboardState;

    // Save previous loadboards' selection state if requested
    // (because following below resetting instrument selection state may change it)
    if(bTryToPreserveLoadboardSelection)
    {
        n = m_arrLoadboardTypes.GetCount();
        for(i = 0;   i < n;   ++i)
        {
            arrLoadboardState.Add(m_arrLoadboardTypes[i]->IsSelected()  ?  1 : 0);
        }
    }

    // First reset selection counter for all instrument types
    n = m_arrInstrTypes.GetCount();
    for(i = 0;   i < n;   ++i)
    {
        m_arrInstrTypes[i]->Unselect(true);
    }
    
    // If all instruments referencing loadboard X was already unselected at the moment of calling
    // this function then attempt to unselect already unselected instrument may not cause loadboards'
    // direct unselection and some of the loadboards may stay selected.
    // To prevent this manually unselect all loadboards
    n = m_arrLoadboardTypes.GetCount();
    for(i = 0;   i < n;   ++i)
    {
            // Active state should have been already reset by unselecting all instruments
            smcASSERT(!m_arrLoadboardTypes[i]->IsActive());
        m_arrLoadboardTypes[i]->Select(false);
    }

    // Now go by all slots and adjust selection counter of instrument types according selected slots
    SmcInstrType* pInstrType = NULL;
    SmcInventoryEntry* pSlot = NULL;

    SmcSignalManager* pSignalManager = SmcSignalManager::GetInstance();
        smcASSERT(pSignalManager);
    bool bIsSelected;
    size_t nSlots = m_arrHwSlotEntries.GetCount();
    for(i = 0;   i < nSlots;   ++i)
    {
        pSlot = m_arrHwSlotEntries[i];
            smcASSERT(pSlot->IsSlot());
        bIsSelected = (wxCHK_CHECKED == pSlot->GetCheckState());
        if(bIsSelected)
        {
            pInstrType = pSlot->GetInstrument();
                smcASSERT(pInstrType);
            pInstrType->Select();
        }
        pSignalManager->SetSlotSelectionChanged(pSlot, bIsSelected);
    }

    // Restore previous loadboards' selection state if requested
    if(bTryToPreserveLoadboardSelection)
    {
        n = m_arrLoadboardTypes.GetCount();
            smcASSERT(n == arrLoadboardState.GetCount());
        for(i = 0;   i < n;   ++i)
        {
                smcASSERT(!m_arrLoadboardTypes[i]->IsSelected());
            if(m_arrLoadboardTypes[i]->IsActive())
            {
                m_arrLoadboardTypes[i]->Select(arrLoadboardState[i] != 0);
            }
        }
    }
}


void SmcGuiDataManager::DeleteHwNode(SmcInventoryEntry* pHwNode)
{
    size_t n = m_arrHwNodeEntries.GetCount();
    while(n--)
    {
        if(pHwNode == m_arrHwNodeEntries[n])
        {
            delete pHwNode;
            m_arrHwNodeEntries.RemoveAt(n);
        }
    }
}


void SmcGuiDataManager::ClearHwEntries(bool bNodesOnly /* false */)
{
    size_t n = m_arrHwNodeEntries.GetCount();
    while(n--)
    {
        delete m_arrHwNodeEntries[n];
    }
    m_arrHwNodeEntries.Clear();

    if(!bNodesOnly)
    {
        n = m_arrInstrTypes.GetCount();
        while(n--)
        {
            delete m_arrInstrTypes[n];
        }
        m_arrInstrTypes.Clear();
    
        n = m_arrHwSlotEntries.GetCount();
        while(n--)
        {
            delete m_arrHwSlotEntries[n];
        }
        m_arrHwSlotEntries.Clear();

        m_maxCageId = 0;
        m_nCages = 0;
    }
}


int SmcGuiDataManager::BuildHwCfgTreeSlotBase(SmcHwCfgTreeCtrl* pTree)
{
    pTree->DetachSlots();

    // Delete only Node Entries
    ClearHwEntries(true);

    pTree->DeleteRoot();
    pTree->SetInstrumentBasedHierarchy(false);

//    SmcHwCfgTreeCtrl* pTree = SmcTaskSelWnd::GetInstance()->GetHwCfgTreeCtrl();

    SmcInventoryEntry* pRootNode = new SmcInventoryEntry(-1, -1, NULL);
    pTree->AddEntry(pRootNode, NULL);
    m_arrHwNodeEntries.Add(pRootNode);

    size_t ndx, nSlotEntries = m_arrHwSlotEntries.GetCount();

    SmcInventoryEntry* pCageNode;
    SmcInventoryEntry* pSlot;

    for(unsigned int idCage = 0;   idCage <= m_maxCageId;   ++idCage)
    {
        pCageNode = NULL;

        for(ndx = 0;   ndx < nSlotEntries;   ++ndx)
        {
            pSlot = m_arrHwSlotEntries[ndx];
            if(idCage == pSlot->GetCage())
            {
                if(pCageNode == NULL)
                {
                    // Do not add cage entry in case of single cage
                    if(m_nCages > 1)
                    {
                        // AddCage
                        pCageNode = new SmcInventoryEntry(idCage, -1, NULL);
                        pTree->AddEntry(pCageNode, pRootNode);
                        m_arrHwNodeEntries.Add(pCageNode);
                    }
                    else
                    {
                        // Just skip adding pCageNode to a tree
                        pCageNode = pRootNode;
                    }
                }

                // Slots are assumed to be sorted by slot ID
                pTree->AddEntry(pSlot, pCageNode);
            }
        }
    }

    pTree->UpdateNodeIconsCheckState(pRootNode->GetTreeItemId());

    return 0;
}

// Select all instruments which have the same name from the list of arrpHwTypes
void SmcGuiDataManager::SelectCalTasksSharedInstr(SmcHwCfgTreeCtrl* pCtrl, SmcArrayInstrTypes& arrpHwTypes)
{
    size_t ndx, i, nSlotEntries = m_arrHwSlotEntries.GetCount();
    size_t n = arrpHwTypes.GetCount();

    SmcInventoryEntry* pSlotEntry;
    for(ndx = 0;   ndx < nSlotEntries;   ++ndx)
    {
        pSlotEntry = m_arrHwSlotEntries[ndx];
        const char *instrName = pSlotEntry->GetInstrument()->GetNiceName();
        for(i = 0;  i < n;   ++i)
        {
            if(strcmp(arrpHwTypes[i]->GetNiceName(),instrName) == 0)  // same name
            {
                if (!pSlotEntry->GetCheckState())
                {
                    pCtrl->SetCheckState(pSlotEntry->GetTreeItemId(), true);
                }
                break;
            }
        }
    }
}


// Function for sorting instrument type netries based by their "nice name" - the name which appears in the tree control.
int CmpInstrTypesByName(SmcInstrType** pEntry1, SmcInstrType** pEntry2)
{
        smcASSERT(pEntry1  &&  *pEntry1);
        smcASSERT(pEntry2  &&  *pEntry2);

    return strcmp((*pEntry1)->GetNiceName(), (*pEntry2)->GetNiceName());
}


int SmcGuiDataManager::BuildHwCfgTreeInstrTypeBase(SmcHwCfgTreeCtrl* pTree)
{
    pTree->DetachSlots();

    // Delete only Node Entries
    ClearHwEntries(true);

    pTree->DeleteRoot();
    pTree->SetInstrumentBasedHierarchy(true);

    SmcInventoryEntry* pRootNode = new SmcInventoryEntry(-1, -1, NULL);
    pTree->AddEntry(pRootNode, NULL);
    m_arrHwNodeEntries.Add(pRootNode);

    size_t ndx, nSlotEntries = m_arrHwSlotEntries.GetCount();

    SmcInstrType* pInstrType;
    SmcInventoryEntry* pInstrNode;
    SmcInventoryEntry* pCageNode;
    SmcInventoryEntry* pSlot;

    size_t nInstrTypes = m_arrInstrTypes.GetCount();

    // Create an array of sorted pointers to instrumet types (SPR 164479)
    SmcArrayInstrTypes arrSortedInstrTypesPtr;
    for(size_t ndxInstr = 0;   ndxInstr < nInstrTypes;   ++ndxInstr)
    {
        arrSortedInstrTypesPtr.Add(m_arrInstrTypes[ndxInstr]);
    }

       smcASSERT(nInstrTypes == arrSortedInstrTypesPtr.GetCount());

    arrSortedInstrTypesPtr.Sort(CmpInstrTypesByName);


    for(size_t ndxInstr = 0;   ndxInstr < nInstrTypes;   ++ndxInstr)
    {
        pInstrNode = NULL;
        SmcInstrType* pInstrType = arrSortedInstrTypesPtr[ndxInstr];

        for(unsigned int idCage = 0;   idCage <= m_maxCageId;   ++idCage)
        {
            pCageNode = NULL;
    
            for(ndx = 0;   ndx < nSlotEntries;   ++ndx)
            {
                pSlot = m_arrHwSlotEntries[ndx];
                if(pInstrType == pSlot->GetInstrument()   &&   idCage == pSlot->GetCage())
                {
                    if(pInstrNode == NULL)
                    {
                        // Add Instrument
                        pInstrNode = new SmcInventoryEntry(-1, -1, pInstrType);
                        pTree->AddEntry(pInstrNode, pRootNode);
                        m_arrHwNodeEntries.Add(pInstrNode);
                    }

                    if(pCageNode == NULL)
                    {
                        // Do not add cage entry in case of single cage
                        if(m_nCages > 1)
                        {
                            // AddCage
                            pCageNode = new SmcInventoryEntry(idCage, -1, NULL);  // pInstrType); ??
                            pTree->AddEntry(pCageNode, pInstrNode);
                            m_arrHwNodeEntries.Add(pCageNode);
                        }
                        else
                        {
                            // Just skip adding pCageNode to a tree
                            pCageNode = pInstrNode;
                        }
                    }

                    // Slots are assumed to be sorted by slot ID
                    pTree->AddEntry(pSlot, pCageNode);
                }
            }
        }
    }

    pTree->UpdateDeviceNodeIcons(pRootNode->GetTreeItemId());
    pTree->UpdateNodeIconsCheckState(pRootNode->GetTreeItemId());

    return 0;
}


int SmcGuiDataManager::AddSlots(SmcHwCfgTreeCtrl* pTree, const SmcArraySlotEntries& arrpSlots, 
                                bool bInstrBasedHierarhy)
{
    SmcInventoryEntry* pSlot;
    size_t nNodes;
    SmcInventoryEntry* pRootNode = m_arrHwNodeEntries[0];
    SmcInventoryEntry* pNode = pRootNode;
        smcASSERT(-1 == pRootNode->GetCage()   &&   -1 == pRootNode->GetSlot());

    size_t i, j, nSlots = arrpSlots.GetCount();
    int n;

    for(i = 0;   i < nSlots;   ++i)
    {
        nNodes = m_arrHwNodeEntries.GetCount();

        pSlot = arrpSlots[i];

        // Initialize pNode to a correct parent node
        if(!bInstrBasedHierarhy)
        {
            // Do not add cage entry in case of single cage
            if(m_nCages > 1)
            {
                SmcInventoryEntry* pCage;
                n = nNodes;
                while(n--)
                {
                    pCage = m_arrHwNodeEntries[n];
                        smcASSERT(-1 == pCage->GetSlot());
    
                    if(pCage->GetCage() == pSlot->GetCage())
                    {
                        break;
                    }
                    else if(pCage->GetCage() < pSlot->GetCage())
                    {
                        // m_arrHwNodeEntries is supposed to be sorted by cages
                        // So, cage not found, insert new one
                        pSlot = pCage;
                        pCage = new SmcInventoryEntry(pSlot->GetCage(), -1, NULL);
    
                        // if n == 0 then pSlot->GetCage() is less than any present cage
                        // (m_arrHwNodeEntries[0] is the root item with cage = -1)
                        pTree->AddEntry(pCage, pRootNode, pSlot, n == 0);
                        m_arrHwNodeEntries.Insert(pCage, ++n);
    
                        break;
                    }
                }

                pNode = pCage; // to use in pTree->AddEntry() for slot
            }
        }
        else
        {
            SmcInventoryEntry* pInstrNode;
            SmcInstrType* pInstrType = pSlot->GetInstrument();
                smcASSERT(pInstrType);

            SmcInventoryEntry* pCage;
            for(n = 0;   n < nNodes;  ++n)
            {
                pInstrNode = m_arrHwNodeEntries[n];
                    smcASSERT(-1 == pInstrNode->GetSlot());

                if(-1 == pInstrNode->GetCage()) // i.e. Instrument node
                {
                    if(pInstrType == pInstrNode->GetInstrument())
                    {
                        break;
                    }
                }
            }

            if(n >= nNodes)
            {
                // Instrument node was not found
                // Add Instrument
                pInstrNode = new SmcInventoryEntry(-1, -1, pInstrType);
                pTree->AddEntry(pInstrNode, pRootNode);
                m_arrHwNodeEntries.Add(pInstrNode);
                pNode = pInstrNode;

                // Do not add cage entry in case of single cage
                // (We do not expect added loadboard can be the only hardware from a new cage)
                if(m_nCages > 1)
                {
                    // Add Cage node
                    pCage = new SmcInventoryEntry(pSlot->GetCage(), -1, pInstrType);
                    pTree->AddEntry(pCage, pInstrNode);
                    m_arrHwNodeEntries.Add(pCage);
                    pNode = pCage;
                }

                // Add slot
                pTree->AddEntry(pSlot, pCage);

                continue;  // with the next slot
            }
            else
            {
                pNode = pInstrNode;

                if(m_nCages > 1)
                {
                    // Find correct cage
                    while(++n < nNodes)
                    {
                        pCage = m_arrHwNodeEntries[n];
                            smcASSERT(-1 == pCage->GetSlot());

                        if(pInstrType == pCage->GetInstrument())
                        {
                            if(pCage->GetCage() == pSlot->GetCage())
                            {
                                break;
                            }
                            else if(pCage->GetCage() > pSlot->GetCage())
                            {
                                // See if previous item is a cage of the same instrument
                                // if not - append to beginning
                                pSlot = m_arrHwNodeEntries[n-1];
                                bool bAppendToBeginning = !(pInstrType == pSlot->GetInstrument()
                                                           &&  0 <= pSlot->GetCage());

                                // m_arrHwNodeEntries is supposed to be sorted by cages
                                // So, cage not found, insert new one
                                pCage = new SmcInventoryEntry(pSlot->GetCage(), -1, NULL);
                                pTree->AddEntry(pCage, pInstrNode, pSlot, bAppendToBeginning);
                                m_arrHwNodeEntries.Insert(pCage, n);
                                ++nNodes;

                                break;
                            }
                        }
                        else
                        {
                            // Add Cage node
                            pCage = new SmcInventoryEntry(pSlot->GetCage(), -1, pInstrType);
                            pTree->AddEntry(pCage, pInstrNode);
                            m_arrHwNodeEntries.Insert(pCage, n);
                            ++nNodes;
                            break;
                        }
                    }

                    pNode = pCage;
                }
            }
        }

        // Now decide the correct position to insert the slot
        n = GetSlotObjNdx(pSlot->GetSlot());
            smcASSERT(n >= 0);

        if(n > 0)
        {
            SmcInventoryEntry* pPrevSlot = m_arrHwSlotEntries[n-1];

            if(bInstrBasedHierarhy)
            {
                if(pSlot->GetInstrument() == pPrevSlot->GetInstrument())
                {
                    if(m_nCages <= 1   ||   pSlot->GetCage() == pPrevSlot->GetCage())
                    {
                        pTree->AddEntry(pSlot, pNode, pPrevSlot, false);
                        continue;
                    }
                }
            }
            else
            {
                if(m_nCages <= 1   ||   pSlot->GetCage() == pPrevSlot->GetCage())
                {
                    pTree->AddEntry(pSlot, pNode, pPrevSlot, false);
                    continue;
                }
            }
        }

        // Insert at the beginning of pNode group
        pTree->AddEntry(pSlot, pNode, NULL, true);
    }

    return 0; // Always return 0 (consider making this function returning 'void') 
}


bool SmcGuiDataManager::UpdateHwCfgTreeCheckState(SmcHwCfgTreeCtrl* pCtrl)
{
        smcASSERT(pCtrl);

    bool bHasChanged = false;
    size_t ndx, nSlotEntries = m_arrHwSlotEntries.GetCount();

    SmcInventoryEntry* pSlotEntry;
    int checkState;
    for(ndx = 0;   ndx < nSlotEntries;   ++ndx)
    {
        pSlotEntry = m_arrHwSlotEntries[ndx];
            smcASSERT(pSlotEntry);
        checkState = pSlotEntry->GetCheckState();
            smcASSERT(pSlotEntry->GetTreeItemId().IsOk());
            smcASSERT(checkState == wxCHK_CHECKED  ||  checkState == wxCHK_UNCHECKED); // No wxCHK_UNDETERMINED expcted

        if(checkState != pCtrl->GetCheckState(pSlotEntry->GetTreeItemId()))
        {
            bHasChanged = true;
            pCtrl->SetCheckState(pSlotEntry->GetTreeItemId(), checkState);
        }
    }

//    if(bHasChanged)
//    {
//        pCtrl->UpdateNodeIconsCheckState(pCtrl->GetRootItem());
//    }

    return bHasChanged;
}


#ifdef UNUSED_SMC_CODE
void SmcGuiDataManager::DetachHwCfgTree()
{
    ClearHwEntries(true);

    size_t n = m_arrHwSlotEntries.GetCount();
    while(n--)
    {
        m_arrHwSlotEntries[n]->SetTreeItemId(SMC::smcEmptyTreeId);
    }
}
#endif // UNUSED_SMC_CODE


const int SmcGuiDataManager::GetInstrTypeNdx(const char* szName) const
{
    if(szName   &&   *szName)
    {
        int n = m_arrInstrTypes.GetCount();
        while(n--)
        {
            if(0 == ::wxStricmp(szName, m_arrInstrTypes[n]->GetName()))
               return n;
        }
    }

    return -1;
}


#ifdef UNUSED_SMC_CODE
const char* SmcGuiDataManager::GetInstrTypeNameFromNdx(const int ndx, bool bGetNiceName) const
{
    if(0 <= ndx   &&   ndx < m_arrInstrTypes.GetCount())
        return (bGetNiceName   ?   m_arrInstrTypes[ndx]->GetNiceName()  :  m_arrInstrTypes[ndx]->GetName());

    return NULL;
}
#endif // UNUSED_SMC_CODE


SmcInstrType* SmcGuiDataManager::GetInstrType(const char* szName) const
{
    int ndx = GetInstrTypeNdx(szName);
    if(ndx >= 0)
        return m_arrInstrTypes[ndx];
  
    return NULL;
}


SmcInventoryEntry* SmcGuiDataManager::GetSlotObj(const unsigned int slotNumber) const
{
    int ndx = GetSlotObjNdx(slotNumber);
    if(ndx >= 0)
    {
        return m_arrHwSlotEntries[ndx];
    }

    return NULL;
}


int SmcGuiDataManager::GetSlotObjNdx(const unsigned int slotNumber) const
{
    size_t n = m_arrHwSlotEntries.GetCount();
    while(n--)
    {
        if(slotNumber == m_arrHwSlotEntries[n]->GetSlot())
        {
            return n;
        }
    }

    return -1;
}


size_t SmcGuiDataManager::GetAllSlots(const SmcArrayInstrTypes& arrpInstTypes, SmcArraySlotEntries& arrpSlotsFound) const
{
    const SmcInstrType* pInstrType;
    SmcInventoryEntry* pSlot;

    size_t ndxSlot, nSlots = m_arrHwSlotEntries.GetCount();
    size_t ndxInstr, nInstruments = arrpInstTypes.GetCount();

    arrpSlotsFound.Empty();

    for(ndxInstr = 0;   ndxInstr < nInstruments;   ++ndxInstr)
    {
        pInstrType = arrpInstTypes[ndxInstr];
            smcASSERT(pInstrType);

        for(ndxSlot = 0;   ndxSlot < nSlots;  ++ndxSlot)
        {
            pSlot = m_arrHwSlotEntries[ndxSlot];
                smcASSERT(pSlot);

            if(pInstrType == pSlot->GetInstrument())
            {
                arrpSlotsFound.Add(pSlot);
            }
        }
    }

    return arrpSlotsFound.GetCount();
}


int SmcGuiDataManager::GetAttributeIndex(const char* szName) const
{
    wxSmcMapTaskAttributesNdx::const_iterator itrAttr = m_mapAttrIndex.find(szName);
    if(itrAttr != m_mapAttrIndex.end())
    {
        return itrAttr->second;
    }
    return -1;
}

void SmcGuiDataManager::InitMapTophatNiceNames()
{
    SmcInventoryEntry* pSlotEntry;

    SmcTesterConfig& hwCfg = SmcTesterConfig::getInstance();
    ArrayOfUInts arrTophatSlots;
    hwCfg.getTesterTophatSlots(arrTophatSlots);
    if(arrTophatSlots.IsEmpty())
        return; 
    
    size_t ndx, nSlotEntries = m_arrHwSlotEntries.GetCount();
    size_t i, n  = arrTophatSlots.GetCount();

    for(ndx = 0;   ndx < nSlotEntries;   ++ndx)
    {
        pSlotEntry = m_arrHwSlotEntries[ndx];
        for(i = 0;  i < n;   ++i)
        {
            if (pSlotEntry->GetSlot() == arrTophatSlots[i] )
                m_mapTophatNiceNames[pSlotEntry->GetInstrument()->GetNiceName()] = i;
        }
    }
}

int SmcGuiDataManager::LoadTasks()
{
    SmcReportManager* pErrReportManager = SmcReportManager::GetInstance();
        smcASSERT(pErrReportManager);

    m_maxGlobTaskLstNdx = 0;
    free(m_parrUdsIndexToTaskPtr);
    m_parrUdsIndexToTaskPtr = NULL;
    m_parrFinalNdxToTaskPtr = NULL;
    ClearLoadboards();

    #if SQCR_EMULATION
        AddLoadboard(g_szLoadboardOptional);
        AddLoadboard(g_szLoadboardRemoved);
    #endif
    WX_DECLARE_STRING_HASH_MAP(int, MapInstrNiceName);
    MapInstrNiceName instrNiceNameMap;
    size_t n = m_arrInstrTypes.GetCount();
    while(n--)
    {  
    	instrNiceNameMap[m_arrInstrTypes[n]->GetNiceName()] = n;
    }

    int nTasks = 0;
    SharedMemory::lock shmLock;
    UDS::UTL_UDSGlobalTaskList* globalTaskList = EV_CURTP->GetUDSGlobalTaskList();
    if(globalTaskList)
    {
        UDS::UTL_UDSTaskDesc* pUdsTask;
        nTasks = globalTaskList->GetNumberOfTaskDescs();

        m_maxGlobTaskLstNdx = (unsigned int)nTasks;
        m_parrUdsIndexToTaskPtr = (SmcTaskDef**)malloc((2 * m_maxGlobTaskLstNdx + 3) * sizeof(void*));
        memset(m_parrUdsIndexToTaskPtr,   0,   (2 * m_maxGlobTaskLstNdx + 3) * sizeof(void*));
        m_parrUdsIndexToTaskPtr[m_maxGlobTaskLstNdx] = (SmcTaskDef*)(-1);

        // 'm_parrFinalNdxToTaskPtr' includes also the root task (unlike 'm_parrUdsIndexToTaskPtr')
        m_parrFinalNdxToTaskPtr = m_parrUdsIndexToTaskPtr + m_maxGlobTaskLstNdx + 1;
        m_parrFinalNdxToTaskPtr[m_maxGlobTaskLstNdx + 1] = (SmcTaskDef*)(-1);

        // Initialize 'ms_parrIndexToTaskBuffer'
        ms_parrIndexToTaskBuffer = (SmcTaskDef**)realloc(ms_parrIndexToTaskBuffer, (m_maxGlobTaskLstNdx + 3) * sizeof(void*));
        *ms_parrIndexToTaskBuffer = reinterpret_cast<SmcTaskDef*>(-(m_maxGlobTaskLstNdx + 2));

        SmcTaskDef* pTaskDef = NULL;
        SmcArrayTaskDefs arrpTaskDefs;
        wxArrayString sarrAttributes;
        wxArrayString sarrLoadboards;
        SmcArrayInstrTypes arrpInstruments;
        SmcArrayInstrTypes arrpInstrNameTag;

        WX_DECLARE_STRING_HASH_MAP(SmcTaskDef*, MapTaskNodePtrs);
        MapTaskNodePtrs::const_iterator itr;
        MapTaskNodePtrs mapNodePtrs;
        wxString strKey;
        SmcTaskDef::teTailorBoardType typeTB = SmcTaskDef::No_tb;

        SmcTaskDef* pRoot = new SmcTaskDef(NULL, -1, typeTB);
        pRoot->DeclareGroup();
        mapNodePtrs["root"] = pRoot;

        int i;

        wxSmcMapTaskAttributesNdx::const_iterator itrAttr;
        size_t ndxAttr = 0, iAttr, nAttributes;

        // First 'register' predefined attributes regardless of their presence
            smcASSERT(0 == m_sarrAttNames.GetCount());
        m_sarrAttNames.Add(gs_szCalibration);
        m_mapAttrIndex[gs_szCalibration] = 0;

        m_sarrAttNames.Add(gs_szVerification);
        m_mapAttrIndex[gs_szVerification] = 1;

        m_sarrAttNames.Add(gs_szChecker);
        m_mapAttrIndex[gs_szChecker] = 2;

        m_sarrAttNames.Add(gs_szUtility);
        m_mapAttrIndex[gs_szUtility] = 3;

        m_sarrAttNames.Add(gs_szMandatory);
        m_mapAttrIndex[gs_szMandatory] = 4;

        m_sarrAttNames.Add(gs_szEngineering);
        m_mapAttrIndex[gs_szEngineering] = 5;

        m_sarrAttNames.Add(gs_szFactory);
        m_mapAttrIndex[gs_szFactory] = 6;

        m_sarrAttNames.Add(gs_szCharacterization);
        m_mapAttrIndex[gs_szCharacterization] = 7;

        m_sarrAttNames.Add(gs_szTool);
        m_mapAttrIndex[gs_szTool] = 8;

        m_sarrAttNames.Add(gs_szTopHat);
        m_mapAttrIndex[gs_szTopHat] = 9;

        m_sarrAttNames.Add(gs_szTophatNoDisplay);
        m_mapAttrIndex[gs_szTophatNoDisplay] = 10;

        m_sarrAttNames.Add(gs_szConnect_ck);
        m_mapAttrIndex[gs_szConnect_ck] = 11;

        InitMapTophatNiceNames();
        
        const char* szHwType;
        const char* szInstrumentName;
        const char* szAssociatedHwType;
        // Create SmcTaskDef object for each task and save them into one plain array
        for(i = 0;   i < nTasks;   ++i)
        {
            szInstrumentName = 0;
            pUdsTask = globalTaskList->GetTaskDesc(i);
            if(pUdsTask) 
            {
              // Skip the task if SMC_TASK_FILTER is set
              const char* smcFilterParam;
              bool exists = pUdsTask->GetTaskParameter("SMC_TASK_FILTER", smcFilterParam);
              if (exists) {
                bool xmlSetting(false); // True/False setting in the XML Char Param
                bool dcvOptionsCfgSetting(false); // True/False setting in dcv_option.cfg
                bool skipTask(false);
                std::string dcvOptionsName = smcFilterParam;
                exists = pUdsTask->GetTaskParameter(smcFilterParam, xmlSetting);
                if (exists) {
                  // Skip this task if it exists in the dcv_options.cfg and selection matches xmlSetting
                  try {
                    auto config = stgcore::DCVConfigOptions::Parse();
                    auto it = config.instruments.enabled_tasks.find(dcvOptionsName);
                    if(it != config.instruments.enabled_tasks.end()){
                      // Found in dcv_options.cfg
                      dcvOptionsCfgSetting = it->second;
                    }
                  } catch (exception& e) {
                    std::cerr << "Error parsing dcv_option.cfg: " << e.what() << std::endl;
                  }

                  skipTask = (xmlSetting != dcvOptionsCfgSetting);
                  //std::cout << "xmlSetting: " << xmlSetting << std::endl;
                  //std::cout << "dcvOptionsCfgSetting: " << dcvOptionsCfgSetting << std::endl;
                  //std::cout << "skipTask: " << skipTask << std::endl;
                  if (skipTask)
                    continue; // skip the task
                }
              }
                szHwType = pUdsTask->GetHardwareTypeStr();

                typeTB = SmcTaskDef::No_tb;
                if(szHwType  &&  *szHwType)
                {
                    ResolveInstruments(szHwType, arrpInstruments, typeTB);
                    szInstrumentName = pUdsTask->GetInstrumentName();
                    if(szInstrumentName  &&  *szInstrumentName) 
                    {
                        ResolveInstrumentNames(szInstrumentName, arrpInstrNameTag);
                    }
                    else
                        arrpInstrNameTag.Empty();
                }
                else
                    arrpInstruments.Empty();

                // Do not load nor perform any check for internal service special tasks.
                // SMC GUI has nothing to do with them.
                if(pUdsTask->GetAttributes())
                {
                    // Choosing the name like "_Hidden_" instead of "Hidden" might make the following parsing unnecessary
                    // For "Hidden" make sure we check for "whole word" occurance.

                    char* ptr = (char *) strstr(pUdsTask->GetAttributes(), gs_szInternalService);
                    char* ptrEnd = ptr + strlen(gs_szInternalService) + 1;
                    if(ptr 
                       && (     ptr == pUdsTask->GetAttributes()    // "Hidden" is at the beginning of the attr string
                            ||  *(ptr-1) == ','  ||  *(ptr-1) == ' ')  // or preceeded by a separator
                       && (     *ptrEnd == '\0'                        // last word in attr string
                            ||  *ptrEnd == ','  ||  *ptrEnd == ' ')    // or followed by a separator
                       )
                    {
                        // Skip the task
                        continue;
                    }
                }

                if(pUdsTask->IsTaskGroup())
                {
                    pTaskDef = new SmcTaskDef(pUdsTask, i, typeTB);

                        smcASSERT(pUdsTask->GetInternalName());
                    strKey = pUdsTask->GetInternalName();
                    strKey.MakeLower();
                    mapNodePtrs[strKey] = pTaskDef;
                }
                else
                {
#if 0 
    // For debug purposes only - do not load any utility task
    if(NULL != pUdsTask->GetAttributes()  &&  NULL != strstr(pUdsTask->GetAttributes(), gs_szUtility))
    {
        continue;
    }
#endif

                    // Check for task to support current tester type
                    const char *taskTesterType = pUdsTask->GetTesterType();
                    if(!SmcTesterConfig::getInstance().IsTesterExists(taskTesterType))
                    {
                        // Skip the task
                        continue;
                    }

                    // Do not load tasks for non-present instruments
                    // (unless it is a Sysem Utility Task, which is supposed to work with no instrument)
                    if(0 == arrpInstruments.GetCount()
                       &&   (NULL == pUdsTask->GetAttributes()  ||  NULL == strstr(pUdsTask->GetAttributes(), gs_szUtility))) // <- not a System Utility
                    {

                        #ifdef SMC_SIMULATE_ATTRIBUTES
                            // For simulation purposes declare as utilities some tasks from an abscent instrument.
                            // For debug purposes here HSIO were taken.
                            // Do not skip these tasks here. Later they will be added "Utility" attribute
                            if(0 == strstr(pUdsTask->GetInternalName(), "HSIO"))
                        #endif

                        // Add to 'pStrErr' non-utility tasks which have no HW type set
                        if(szHwType == NULL   ||   *szHwType == '\0')  // )  &&  pStrErr)
                        {
                            pErrReportManager->AddTaskReport(i, "Error: no <HWType> tag defined in the task nor its parent group",globalTaskList);
                        }

                        // Skip the task
                        continue;
                    }
                    // Do not load tasks which has <InstrumentName> tag and the instrument(s) are non-present
                    if(szInstrumentName  &&  *szInstrumentName && arrpInstrNameTag.GetCount() == 0)
                    {
                        // Skip the task
                        continue;
                    }

                    // Check for invalid loadboards (i.e. if required loadboard is not supported
                    // by current tester type
                    int nLoadboards = ::ResolveCommaSeparatedStrings(pUdsTask->GetLoadboards(), sarrLoadboards);
                    if(nLoadboards > 0) 
                    {
                        while(nLoadboards--)
                        {
                            // ATTENTION! Currently the only reason why loadboard listed in task not
                            // filtered by improper tester or instrument can not be found in
                            // SmcLoadBoardsConfig is that loadboard is not supported by curent tester type.
                            // If other reasons come up the following condition checking should be changed properly.
    
                            if(SmcLoadBoardsConfig::getInstance().isLoadboardExist(sarrLoadboards[nLoadboards]))
                            {
                                // Loadboard was ok. Count task as "good" if it atleast one of 
                                // listed loadboards is good
                                break;
                            }
                        }
    
                        if(nLoadboards < 0)
                        {
                            // No valid loadboard was found.
    
                            // Issue error message
                            wxString strErr("Error: Requested loadboards are not supported by the current tester: ");
                            nLoadboards = sarrLoadboards.GetCount();
    
                            for(size_t j = 0;    j < nLoadboards;    ++j)
                            {
                                if(j > 0)
                                {
                                    strErr << ", ";
                                }
                                strErr << sarrLoadboards[j];
                            }
    
                            pErrReportManager->AddTaskReport(i, strErr.c_str(), globalTaskList);
    
                            // Skip the task
                            continue;
                        }
                    }
                    sarrLoadboards.Empty();

                    #if SQCR_EMULATION
                        CollectLoadboards(pUdsTask->GetLoadboards());
                    #endif
                    // Skip task, if no instruments with the associated hardware type are present.SPR161817
                    szAssociatedHwType = pUdsTask->GetAssociatedHwTypeStr();
                    if(szAssociatedHwType  &&  *szAssociatedHwType)
                    {
                        wxArrayString sarrAssociatedHwTypes;
                        int i, nInstruments = ::ResolveCommaSeparatedStrings(szAssociatedHwType, sarrAssociatedHwTypes);
                        if(nInstruments) 
                        {
                            bool find = false; 
                            for(i = 0;   i < nInstruments;   ++i)
                            {
                                if (instrNiceNameMap.find(sarrAssociatedHwTypes[i]) != instrNiceNameMap.end()) 
                                {
                                    find = true; 
                                    break;
                                }
                            }
                            if (!find)
                                continue; // Skip the task
                        }
                    }

                    pTaskDef = new SmcTaskDef(pUdsTask, i, typeTB );
                }

                m_parrUdsIndexToTaskPtr[i] = pTaskDef;

                // Set target instrumen type(s)
                pTaskDef->InitInstruments(arrpInstruments,arrpInstrNameTag);

                // Now 'register' all possible attributes
                sarrAttributes.Empty();

                if(0 < ::ResolveCommaSeparatedStrings(pUdsTask->GetAttributes(), sarrAttributes))
                {
                    nAttributes = sarrAttributes.GetCount();
                    for(iAttr = 0;   iAttr < nAttributes;   ++iAttr)
                    {
                        strKey = sarrAttributes[iAttr];
                        itrAttr = m_mapAttrIndex.find(strKey);
                        if(itrAttr == m_mapAttrIndex.end())
                        {
                            // The attribute has not been 'registered' yet
                            m_mapAttrIndex[strKey] = m_sarrAttNames.GetCount();
                            m_sarrAttNames.Add(strKey);
                        }
                    }
                }

                arrpTaskDefs.Add(pTaskDef);
            }
        }

        SmcTaskDef* pParentTaskDef;
        const char* szName;

        // Build the hierarchy and init attributes
        //=========================================
        nTasks = arrpTaskDefs.GetCount();

        for(i = 0;   i < nTasks;   ++i)
        {
            pTaskDef = arrpTaskDefs[i];

            // Resolve hierarchy
            pParentTaskDef = pRoot;

            szName = pTaskDef->GetParentName();
            if(szName  &&   *szName)
            {
                strKey = szName;
                strKey.MakeLower();
                itr = mapNodePtrs.find(strKey);
                if(itr != mapNodePtrs.end())
                    pParentTaskDef = itr->second;
                else
                {
                    strKey = "Warning: parent group \"" + strKey + "\" not found.";
                    pErrReportManager->AddTaskReport(pTaskDef->GetUDSTaskIndex(), strKey.c_str(), globalTaskList);
                }
            }

            // Check for non-empty external name
            szName = pTaskDef->GetExtName();
            if(szName == NULL   ||   *szName == '\0')
            {
                pErrReportManager->AddTaskReport(pTaskDef->GetUDSTaskIndex(), "Warning: no external name set", globalTaskList);
            }

                smcASSERT(pParentTaskDef->IsGroup());
            pParentTaskDef->AddSubTask(pTaskDef);
        }

        // Get rid of empty groups
        pRoot->GetRidOfEmptySubGroups();

        // The full hierarchy construction is ready. Init final order indexes
            smcASSERT(m_parrFinalNdxToTaskPtr);
        pRoot->InitFinalOrderIndexes(m_parrFinalNdxToTaskPtr);

        // Init Attributes
        m_totalAttrPresenceIndicator = 0;
        pRoot->InitAttributes();

        // Init Loadboards
        InitLoadboards();
        pRoot->InitLoadboards();

        // Check if expiration time is set for calibration tasks
        pRoot->InitCalibrationInfo(); //strErrReport, 0);

        // Put sub-tasks in correct order
        pRoot->AdjustSubTasksOrder();

        // Update PDB results
        pRoot->UpdatePdbResults();

        pRoot->EndOfShmemReady();

        m_pRootTaskDef = pRoot;

        mapNodePtrs.clear();
        arrpTaskDefs.Clear();
    }

    return nTasks;
}


#ifdef UNUSED_SMC_CODE
bool SmcGuiDataManager::CheckMandatoryAttributes() const
{
    SmcTaskDef* pRootTask = GetTasksRoot();

    if(pRootTask)
    {
        return (0 == pRootTask->CheckMandatoryAttributes());
    }

    return true;
}
#endif // UNUSED_SMC_CODE


//#define _smcDEBUG_SELECT_ALL

int SmcGuiDataManager::LoadSetupList(bool bReset)
{
    int counter = 0;

    if(m_pRootTaskDef)
    {
        m_pRootTaskDef->ResetBreakOnTaskFlag();

        if(bReset)
        {
            // Initially unselect all tasks
            m_pRootTaskDef->Select(false, true);
        }
    }

#ifdef _smcDEBUG_SELECT_ALL
    // NOTE about current implementation:
    // At the moment select all but utilities untill Setup Lists related questions are cleared
    SmcTaskDef** pPtrTask = m_parrUdsIndexToTaskPtr;
    for(unsigned int i = 0;    i < m_maxGlobTaskLstNdx;    ++i)
    {
        if(*pPtrTask   &&   !(*pPtrTask)->IsGroup())
        {
            (*pPtrTask)->Select(!(*pPtrTask)->IsUtility());
            if(!*pPtrTask)->IsUtility())
            {
                ++counter;
            }
        }
        ++pPtrTask;
    }
#else

    // Check if we have an active global filter
    SmcMainFrame* pMainFrm = SmcMainFrame::GetInstance();
        smcASSERT(pMainFrm);
    const SmcArrayAttrRecordsPtrs* pGlobalAtrFillter = pMainFrm->GetGlobalAttrFilter();

    // Create a buffer of record pointers
    const SmcAttrFilterRecord** pAttrRecBuffer = NULL;
    if(pGlobalAtrFillter   &&   0 < pGlobalAtrFillter->GetCount())
    {
        pAttrRecBuffer = CreateAttrFilterBuffer(pGlobalAtrFillter);
    }

    size_t nTasksFilteredOut = 0;

    // Load tasks from the setup list
    SharedMemory::lock shmLock;

    UDS::UTL_UDSGlobalTaskList* globalTaskList = EV_CURTP->GetUDSGlobalTaskList();
    if(globalTaskList)
    {
        wxString strError;
            smcASSERT(NULL == SmcReportManager::GetInstance());
        SmcReportManager errReportManager(globalTaskList);

        UDS::UTL_UDSTaskDesc* pUDSTask;

        SmcTaskDef** pPtrTask = m_parrUdsIndexToTaskPtr;

        #ifndef smcGUI_USE_ENABLE_vs_UTL_UDSTaskSetup_obj
            int nTasksInSetupList = globalTaskList->GetNumberOfTasksInSetupList();

            const char* szIntName;
        #endif

        for(unsigned int i = 0;    i < m_maxGlobTaskLstNdx;    ++i)
        {
            if(*pPtrTask   &&   !(*pPtrTask)->IsGroup())
            {
                    smcASSERT(i == (*pPtrTask)->GetUDSTaskIndex());
                pUDSTask = globalTaskList->GetTaskDesc(i);
                if(pUDSTask)
                {
                  #ifdef smcGUI_USE_ENABLE_vs_UTL_UDSTaskSetup_obj
                    if(pUDSTask->IsTaskEnable())
                    {
                  #else
                    szIntName = pUDSTask->GetInternalName();

                    if(szIntName   &&   0 <= globalTaskList->GetTaskSetupIndex(szIntName))
                    {
                  #endif
                        bool bValid = true;
                        // If the *pPtrTask is included in the setup list then slect it if it was
                        // not disabled by any reason (Attr filter, role settings, factory mode... etc)
                        if(!(*pPtrTask)->IsValid(&strError))
                        {
                            errReportManager.AddTaskReport(i, strError, globalTaskList);
                            bValid = false;
                        }
                        if(!((*pPtrTask)->IsInstrumentSelected()  ||  (*pPtrTask)->IsUtility()))
                        {
                        	// SPR162451 - remove below message,  these messages didn't really benefit anybody.
                            // errReportManager.AddTaskReport(i, "no slot with proper instrument is selected", globalTaskList);
                            bValid = false;
                        }
                        else if(!((*pPtrTask)->IsLoadboardSelected()  ||  (*pPtrTask)->IsMandatory()  ||  (*pPtrTask)->IsUtility()))
                        {
                        	// SPR162451 - remove below message,  these messages didn't really benefit anybody.
                            //errReportManager.AddTaskReport(i, "no proper loadboard selected", globalTaskList);
                            bValid = false;
                        }
                        if(bValid)
                        {
                            // Select this task and proceed with next one
                            (*pPtrTask)->Select(true);
                            ++pPtrTask;
                            ++counter;
                            continue;
                        }

                        // Count tasks from the setup list which has not ben selected by some reason
                        ++nTasksFilteredOut;
                    }
                }   // end of if(*pPtrTask   &&   !(*pPtrTask)->IsGroup())

                if(bReset)
                {
                    // Unselect *pPtrTask
                    (*pPtrTask)->Select(false);
                }
            }
            ++pPtrTask;
        }   // end of tasks' loop

        if(nTasksFilteredOut)
        {
            if(0 < errReportManager.GetErrorsCount())
            {
                const char* szReportHeader = "Attention!\nSome tasks from the setup list were not selected.\n\n";

                // Report dialog window will not be appeared more. The code has been removed.
                // SmcTaskReportDlg dlgReportError("Attention! Not all tasks loaded"  ...

                SmcMainFrame* pMainFrm = SmcMainFrame::GetInstance();
                    smcASSERT(pMainFrm);

                // Output error report to data viewer
                wxString strErrorReport;
                errReportManager.GetWholeReport(strErrorReport, true);
                strErrorReport = szReportHeader + strErrorReport;
                pMainFrm->PrintToDataViewer(strErrorReport.c_str());
            }
/*
            wxString strErrorReport;
            if(0 < errReportManager.GetWholeReport(strErrorReport))
            {
                 wxReportDialog dlgReportError("Attention! Not all tasks loaded",
                                               NULL, -1, wxDefaultPosition, wxSize(600, 300));

                 strErrorReport = "Attention!\nSome tasks from the setup list were not selected.\n\n" + strErrorReport;
                 dlgReportError.AddText(strErrorReport.c_str());

                 dlgReportError.ShowModal();

                 SmcMainFrame* pMainFrm = SmcMainFrame::GetInstance();
                     smcASSERT(pMainFrm);
    
                 pMainFrm->TasksFilterReportToDataViewer(strErrorReport.c_str());
            }
*/
/*
            ::wxMessageBox("Attention!\n"
                           "Some tasks from the setup list were not selected.\n"
                           "Possible reasons:\n\n"
                           "   - task was filtered out by a global attribute filter set\n"
                           "   - task is not allowed for the currrent role set\n"
                           "   - factory type task if factory mode is set to 'OFF'\n"
                           "   - no instrument for the task is selected", "Attention!", 
                           wxOK | wxICON_INFORMATION, NULL); // pMainFrm);
*/
        }

    }   // end of if(globalTaskList)

    free(pAttrRecBuffer);

#endif   // if not defined _smcDEBUG_SELECT_ALL

    return counter;
}


bool SmcGuiDataManager::LoadSetupList(const char* szFileName, bool bReset)
{
    bool bDoLoadSetupList = false;

    {
        SharedMemory::lock shmLock;
    
        UDS::UTL_UDSGlobalTaskList* pGlobalTaskList = EV_CURTP->GetUDSGlobalTaskList();
        if(pGlobalTaskList)
        {
            if(pGlobalTaskList->LoadSetupList(szFileName))
            {
                bDoLoadSetupList = true;
            }
        }
    }

    // Call LoadSetupList() separately providing shm lock is no longer locked.
    if(bDoLoadSetupList)
    {
        return (0 < LoadSetupList(bReset));
    }

    return false;
}


bool SmcGuiDataManager::SaveSetupList(const char* szFileName) const
{
    #ifndef smcGUI_USE_ENABLE_vs_UTL_UDSTaskSetup_obj
        if(szFileName == NULL   ||   *szFileName == '\0')
        {
            return false;
        }
    #endif

    SharedMemory::lock shmLock;

    UDS::UTL_UDSGlobalTaskList* pGlobalTaskList = EV_CURTP->GetUDSGlobalTaskList();
    if(pGlobalTaskList)
    {
        #ifdef smcGUI_USE_ENABLE_vs_UTL_UDSTaskSetup_obj
            // Clear "Enabled" flag for all tasks
            int n = pGlobalTaskList->GetNumberOfTaskDescs();
            while(n--)
            {
                pGlobalTaskList->GetTaskDesc(n)->DisableTask();
            }
        #else
            pGlobalTaskList->CleanupSetupList();
        #endif // smcGUI_USE_ENABLE_vs_UTL_UDSTaskSetup_obj

        if(GetTasksRoot())
        {
            size_t nSavedTasks = GetTasksRoot()->SaveSetupList(pGlobalTaskList);
        }

        if(szFileName   &&   *szFileName)
        {
            // How to get error description if SaveSetupList() fails?
            return pGlobalTaskList->SaveSetupList(szFileName, "1.0");
        }

        return true; // empty filename and/or empty setup list are ok
    }

    return false;
}


// Resolves the comma-separated instrument names given in 'szInstruments' and fills 'arrInstruments'
// with matching instrument. Returns number of instruments matched. 
// Returns 0 if wasn't able to match any instrument name (i.e. invalid instrument name or no board of requested type is present, for example)
int SmcGuiDataManager::ResolveInstruments(const char* szHwResources, SmcArrayInstrTypes& arrpInstruments, SmcTaskDef::teTailorBoardType &typeTB)
{
    arrpInstruments.Empty();

    wxArrayString sarrHwResources;
    int i, n, nInstruments = ::ResolveCommaSeparatedStrings(szHwResources, sarrHwResources);


    if(nInstruments)
    {
            smcASSERT(nInstruments == sarrHwResources.GetCount());
        // typeTB is initiated to display only Tophat tasks when a Tophat is installed. 
        // Those are tasks that are associated with a Tophat instrument, 
        // as indicated by the LTXC_TAILOR_TOPHAT resource group. 
        for (i = 0; i < nInstruments; ++i)
        {
            if (m_mapTophatNiceNames.find(sarrHwResources[i]) != m_mapTophatNiceNames.end()) 
            {
                typeTB = SmcTaskDef::Tophat_tb;
                break;
            }
        }

        SmcInstrType* pInstrument;
        for(i = 0;   i < nInstruments;   ++i)
        {
			vector<string> instrumentTypes;

			if (SmcTesterConfig::getInstance().getTaskInstrTypes(instrumentTypes, sarrHwResources[i].c_str()))
			{
				for (int i = 0; i < instrumentTypes.size(); i++)
				{
					pInstrument = GetInstrType(instrumentTypes[i].c_str());

					if(pInstrument)
					{
						// Look if pInstrument is already there
						n = arrpInstruments.GetCount();
						while(n--)
						{
							if(pInstrument == arrpInstruments[n])
								break;
						}

						if(n < 0)
							arrpInstruments.Add(pInstrument);
					}
				}
			}
        }
    }

    return arrpInstruments.GetCount();
}

// Initiated arrpInstrNames  by values related  to xml <InstrumentName> tag value
void SmcGuiDataManager::ResolveInstrumentNames(const char* szInstrumentName, SmcArrayInstrTypes& arrpInstrNames)
{
    arrpInstrNames.Empty();

    wxArrayString sarrInstrNames;
    int i, n, nInstrNames = ::ResolveCommaSeparatedStrings(szInstrumentName, sarrInstrNames);
    if (nInstrNames)
    {
        smcASSERT(nInstrNames == sarrInstrNames.GetCount());
        for (i = 0; i < nInstrNames; ++i)
            sarrInstrNames[i] = "LTXC_" + sarrInstrNames[i];

        SmcInstrType* pInstrument;
        for (int i = 0; i < sarrInstrNames.size(); i++)
        {
            pInstrument = GetInstrType(sarrInstrNames[i].c_str());

            if (pInstrument)
            {
                // Look if pInstrument is already there
                n = arrpInstrNames.GetCount();
                while (n--)
                {
                    if (pInstrument == arrpInstrNames[n])
                        break;
                }

                if (n < 0)
                    arrpInstrNames.Add(pInstrument);
            }
        }
    }
}

size_t SmcGuiDataManager::GetSelectedTasksIndexes(wxArrayInt& arrNdxSelecteds) const
{
    arrNdxSelecteds.Empty();

    SmcTaskDef* pRoot = GetTasksRoot();
    if(pRoot)
    {
        return pRoot->GetSelectedTasksIndexes(arrNdxSelecteds);
    }

    return 0;
}

#ifdef UNUSED_SMC_CODE
size_t SmcGuiDataManager::GetSelectedTasksNotInitialized(wxArrayInt& arrNdxSelecteds) const
{
    arrNdxSelecteds.Empty();

    SmcTaskDef* pRoot = GetTasksRoot();
    if(pRoot)
    {
        return pRoot->GetSelectedTasksNotInitialized(arrNdxSelecteds);
    }

    return 0;
}
#endif // UNUSED_SMC_CODE


void SmcGuiDataManager::SetTasksInitialized(const wxArrayInt& arrNdxInitializeds) const
{
    size_t n = arrNdxInitializeds.GetCount();
    while(n--)
    {
            smcASSERT(arrNdxInitializeds[n] < m_maxGlobTaskLstNdx);
            smcASSERT(m_parrUdsIndexToTaskPtr[arrNdxInitializeds[n]]);
        m_parrUdsIndexToTaskPtr[arrNdxInitializeds[n]]->MarkInitialized();
    }
}


bool SmcGuiDataManager::IsTaskInitialized(unsigned int ndxInGlobalTaskList) const
{
        smcASSERT(ndxInGlobalTaskList < m_maxGlobTaskLstNdx);
        smcASSERT(GetTaskFromUdsIndex(ndxInGlobalTaskList));
    return GetTaskFromUdsIndex(ndxInGlobalTaskList)->IsInitialized();
}


bool SmcGuiDataManager::IsTaskSelectionEmpty() const
{
    SmcTaskDef* pRoot = GetTasksRoot();
    if(pRoot)
    {
        return (NULL == pRoot->GetFirstSelectedExecTask());
    }

    return true;
}


#include "SmcTaskSequencer.h"


void SmcGuiDataManager::StartSession(wxArrayInt& arrNdxTasksToRun)
{
    SmcMainFrame* pMainFrm = SmcMainFrame::GetInstance();
        smcASSERT(pMainFrm);

    // Make sure Task and Utility windows are closed
    if(SmcUtilitySelWnd::GetInstance()  ||  SmcTaskSelWnd::GetInstance())
    {
        wxArrayInt arrTopDialogs;
        if(0 < pMainFrm->GetTopDialogIDs(arrTopDialogs))
            pMainFrm->SetTopDialogsParent(pMainFrm, arrTopDialogs);

        if(SmcUtilitySelWnd::GetInstance())
        {
            SmcUtilitySelWnd::GetInstance()->CloseAndDestroy();
        }

        if(SmcTaskSelWnd::GetInstance())
        {
            SmcTaskSelWnd::GetInstance()->CloseAndDestroy();
        }
    }

    // Pick not initialized tasks and reset results of selected tasks
    SmcTaskDef* pTask;
    wxArrayInt arrNdxNotInitTask;
    size_t nTasks = arrNdxTasksToRun.GetCount();

    for(size_t i = 0;   i < nTasks;   ++i)
    {
        // Check if task is initialized
        if(!IsTaskInitialized(arrNdxTasksToRun[i]))
        {
            arrNdxNotInitTask.Add(arrNdxTasksToRun[i]);
        }

        // Reset session results
        pTask = GetTaskFromUdsIndex(arrNdxTasksToRun[i]);
            smcASSERT(pTask);
        pTask->ResetTestResults(true, true);
    }

    // Mark selected tasks as NotRun
        smcASSERT(SmcTasksSessionTreeCtrl::GetInstance());
    SmcTasksSessionTreeCtrl::GetInstance()->OnStartExecution(arrNdxTasksToRun);

    // Mark the starting time to acquire results later
    m_timeSessionStart = wxDateTime::GetTimeNow();

    // Initially as new task starts move detailed view task selection to it.
    SetDetailedViewCurrRunningTask(true);

    // Start the execution
    pMainFrm->SessionStart(arrNdxTasksToRun, arrNdxNotInitTask);
}


void SmcGuiDataManager::OnTaskAboutToStart(const int iTaskInd)
{
    SmcTaskDef* pTask = GetTaskFromUdsIndex(iTaskInd);
        smcASSERT(pTask);

    SetDetailedTaskShown(pTask, SMC::TaskSelectionTree);
}


void SmcGuiDataManager::OnStartTask()
{
    unsigned int uiCurrLoop;
    int iCurrTask;
    int iTaskInd;
    wxString strLoadboard;
    wxString strCages;
    unsigned int uiLbTasks;

    SmcTaskSequencer::getInstance().getStatus(uiCurrLoop, strLoadboard, strCages, uiLbTasks, iCurrTask, iTaskInd);

    SmcTaskDef* pTask = GetTaskFromUdsIndex(iTaskInd);
        smcASSERT(pTask);

        smcASSERT(SmcSignalManager::GetInstance());

    SmcLoadboardType* pLoadboard = GetLoadboard(strLoadboard.c_str());
        smcASSERT(pLoadboard);
    pTask->SetLastLoadboardUsed(pLoadboard);

    m_pCurrentlyRunningTask = pTask;

    if(IsDetailedViewCurrRunningTask())
    {
        SetDetailedTaskShown(pTask, SMC::SessionTree);
    }
//    SmcSignalManager::GetInstance()->SetDetailViewTask_Changed(pTask);
    SmcSignalManager::GetInstance()->SetStartTask(pTask);
    SmcSignalManager::GetInstance()->Raise();
}


void SmcGuiDataManager::OnEndOfTask(int iTaskInd, time_t taskStart, int status, 
                                    const timeval* pTaskStartTime, int realLoopNmb, wxArrayInt& arrCages)
{
    SmcTaskDef* pTask = GetTaskFromUdsIndex(iTaskInd);
        smcASSERT(pTask);
        smcASSERT(0 <= status   &&   status < 8);

    // Retrieva and initialize session run results
    pTask->OnEndOfTask(taskStart, status, pTaskStartTime, realLoopNmb, arrCages);
    m_pCurrentlyRunningTask = NULL;

        smcASSERT(SmcSignalManager::GetInstance());

    SmcSignalManager::GetInstance()->SetEndTask(pTask);
    SmcSignalManager::GetInstance()->Raise();
}


void SmcGuiDataManager::InvalidateUdsTaskIndex(unsigned int ndxUDSTask)
{
    // Clear corresponding entry in 'm_parrIndexToTaskPtr'
    if(ndxUDSTask >= 0)
    {
            smcASSERT(ndxUDSTask < m_maxGlobTaskLstNdx);
        m_parrUdsIndexToTaskPtr[ndxUDSTask] = NULL;
    }
}


#ifdef UNUSED_SMC_CODE
void SmcGuiDataManager::InvalidateFinalTaskIndex(unsigned int ndxTaskFinal)
{
    // Clear corresponding entry in 'm_parrIndexToTaskPtr'
    if(ndxTaskFinal >= 0)
    {
            smcASSERT(ndxTaskFinal <= m_maxGlobTaskLstNdx);
        m_parrFinalNdxToTaskPtr[ndxTaskFinal] = NULL;
    }
}
#endif // UNUSED_SMC_CODE


void SmcGuiDataManager::SetTaskInitialized(unsigned int ndxInGlobalTaskList)
{
    SmcTaskDef* pTask = GetTaskFromUdsIndex(ndxInGlobalTaskList);
        smcASSERT(pTask);

    pTask->MarkInitialized();

        smcASSERT(SmcSignalManager::GetInstance());
    SmcSignalManager::GetInstance()->SetTaskInitializationFinished(pTask);
}


bool SmcGuiDataManager::SetDetailedTaskShown(const SmcTaskDef* pTask, unsigned int maskFromWhere)
{
//        smcASSERT(pTask);
        smcASSERT(maskFromWhere);
        smcASSERT(SmcSignalManager::GetInstance());

    if(m_pDetailShownTask != pTask)
    {
        m_pDetailShownTask = pTask;
        m_maskDetailTaskShown = maskFromWhere;

        // See if 'm_currLoopShown' should be adjusted (i.e. if is valid for a new task)
        if(m_currLoopShown >= 0   &&   pTask)
        {
            int loopBase = -1;
            int nLoops = pTask->GetTestedLoopsCount(loopBase);
    
            int diff = loopBase + nLoops - m_currLoopShown;
            if(diff < 0   ||   diff > nLoops)
            {
                // Reset 'm_currLoopShown' to 'general'
                m_currLoopShown = -1;
            }

            // No need to send SmcSignalManager::GetInstance()->SetSelectedLoopChanged() here, 
            // since SetDetailViewTask_Changed() will handle this;
        }
    
        SmcSignalManager::GetInstance()->SetDetailViewTask_Changed(pTask);

        if(m_pCurrentlyRunningTask
           &&  pTask != m_pCurrentlyRunningTask
           &&  maskFromWhere == SMC::SessionTree)
        {
            SetDetailedViewCurrRunningTask(false);
        }

        return true;
    }
    else
    {
        m_maskDetailTaskShown |= maskFromWhere;
    }

    return false;
}


bool SmcGuiDataManager::RemoveDetailedTaskShown(const SmcTaskDef* pTask, unsigned int maskFromWhere)
{
        smcASSERT(maskFromWhere);
        smcASSERT(SmcSignalManager::GetInstance());

    if(m_pDetailShownTask   &&    (pTask == NULL  ||  m_pDetailShownTask == pTask))
    {
        m_maskDetailTaskShown &= ~maskFromWhere;
        if(m_maskDetailTaskShown == 0)
        {
            m_pDetailShownTask = NULL;
            SmcSignalManager::GetInstance()->SetDetailViewTask_Changed(NULL);

            return true;
        }
    }

    return false;
}


void SmcGuiDataManager::SetLoopShown(int loop)
{
    if(m_currLoopShown != loop)
    {
        m_currLoopShown = loop;
    
            smcASSERT(SmcSignalManager::GetInstance());
        SmcSignalManager::GetInstance()->SetSelectedLoopChanged(m_currLoopShown);
    }
}


void SmcGuiDataManager::UpdateFromGlobalOptions(bool bApplyTaskFilterNow)
{
    GetInstance()->UpdateFactoryMode(bApplyTaskFilterNow);
    GetInstance()->SetCharacterizationMode(PreferencesDlg::m_bCharacterizationMode, bApplyTaskFilterNow);
}


void SmcGuiDataManager::OnUserRoleChanged()
{
        smcASSERT(SmcSignalManager::GetInstance());
    SmcSignalManager::GetInstance()->SetUserRoleChanged();

    UpdateSlotsSelectionState(true);

    UpdateFromGlobalOptions(false);

    // When SmcMainFrame::LoadRoleDependendConfig() is called there is no SmcGuiDataManager yet.
    // So update some role-dependent non-global options features here (like "Tools" mode)
    UpdateFromRoleDependentConfig();

    // Apply role attribute filter (if any)
    UpdateTaskValidity(false);
    UpdateCalTasksCondition();


    //  TOBD: SetupList: Include the following line 
    // when new setup list will be implemented  
#if 0
    LoadSetupList(true);
#endif

//#ifdef smcGUI_USE_ENABLE_vs_UTL_UDSTaskSetup_obj
// Temporarilly by Vasil's request
// ATTENTION!!!! DO NOT FORGET TO REMOVE IT after UTL_UDSTaskDesc Enabled state switching is implemented by setup list parser.  
if(m_pRootTaskDef)
    m_pRootTaskDef->Select(false);
//#endif
}


// When SmcMainFrame::LoadRoleDependendConfig() is called there is no SmcGuiDataManager yet.
// So update some role-dependent non-global options features here (like "Tools" mode)
void SmcGuiDataManager::UpdateFromRoleDependentConfig()
{
    // Reset Tools mode if role doesn't accept it
    signed int lToolsMode = 0;

    if(SmcRoleManager::getInstance().IsFeatureAllowed(eAllowFilteringByToolAttr))
    {
        lToolsMode = (SmcGuiDataManager::IsToolsMode() ? 1 : 0);

        wxConfigBase* pConfig = SmcMainFrame::GetConfig();
        wxString strPerRole("/PerRoleSettings/"); 
        strPerRole += SmcRoleManager::getInstance().m_arrRoleNames[SmcRoleManager::getInstance().GetDiagRole()];
        strPerRole += "/ToolsMode";
        pConfig->Read(strPerRole, &lToolsMode, lToolsMode );
    }

    SetToolsMode(lToolsMode != 0, false);
}


void SmcGuiDataManager::SetToolsMode(bool bMode, bool bApplyTaskFilterNow)
{
    if((ms_bToolsMode && !bMode)  ||  (!ms_bToolsMode && bMode))
    {
        ms_bToolsMode = bMode;

        if(bApplyTaskFilterNow)
        {
            // Has changed. See if some tasks should be hidden
            SmcGuiDataManager::GetInstance()->UpdateTaskValidity(false); // <-- Will signal about tasks' list changed
        }

            smcASSERT(SmcSignalManager::GetInstance());
        SmcSignalManager::GetInstance()->SetOptionsChanged(smcOpt_ToolMode);
    }
}

void SmcGuiDataManager::SetDisplayAllIfTophatMode(bool bMode,bool bApplyTaskFilterNow)
{
      ms_bDisplayAllIfTophatMode = bMode;
      // Has changed. See if some tasks should be hidden
      if (bApplyTaskFilterNow)
        SmcGuiDataManager::GetInstance()->UpdateTaskValidity(false); // <-- Will signal about tasks' list changed
      SmcSignalManager::GetInstance()->SetOptionsChanged(smcOpt_All);
}


void SmcGuiDataManager::UpdateTophatPresent()
{
    SmcTesterConfig& hwCfg = SmcTesterConfig::getInstance();
    ArrayOfUInts arrTophatSlots;
    hwCfg.getTesterTophatSlots(arrTophatSlots);
    if(arrTophatSlots.IsEmpty())
        ms_bTophatPresent = false;
    else
        ms_bTophatPresent = true;
}



void SmcGuiDataManager::UpdateFactoryMode(bool bApplyTaskFilterNow)
{
    bool bOldSetting = ms_bFactoryMode;

    SharedMemory::lock shmLock;
    UDS::UTL_UDSGlobalOptions* globalOptions = EV_CURTP->GetUDSGlobalOptions();
        smcASSERT(globalOptions);

    // Reset factory mode if role doesn't allow it
    if(!SmcRoleManager::getInstance().IsFeatureAllowed(eFactoryMode))
    {
        globalOptions->SetFactoryMode(false);
        ms_bFactoryMode = false;
    }
    else
    {
        ReadFactoryModeFromShmem(globalOptions);
    }

    if((bOldSetting  &&  !ms_bFactoryMode)  ||  (!bOldSetting  &&  ms_bFactoryMode))
    {
        if(bApplyTaskFilterNow)
        {
            // Has changed. See if some tasks should be hidden
            SmcGuiDataManager::GetInstance()->UpdateTaskValidity(false);
        }

            smcASSERT(SmcSignalManager::GetInstance());
//        SmcSignalManager::GetInstance()->SetFactoryModeChanged();
        SmcSignalManager::GetInstance()->SetOptionsChanged(smcOpt_FactoryMode);

        // If we have tasks with "Factory" attributes signal to 
        // all windows about possible changes in active tasks' set
        // (NOTE! Looks to be redundant! UpdateTaskValidity() above should have already signalled)
//        if(m_totalAttrPresenceIndicator   &&   SMC::keMaskAttr_Factory)
//        {
//            SmcSignalManager::GetInstance()->SetActiveTasksSetChanged();
//        }



#if 0  // Done in SmcSignalManager::UpdateTaskValidity()
        if(m_pDetailShownTask   &&   !m_pDetailShownTask->IsValid())
        {
            RemoveDetailedTaskShown(m_pDetailShownTask, SMC::AnySource);
        }
#endif
    }
}


bool SmcGuiDataManager::ReadFactoryModeFromShmem(UDS::UTL_UDSGlobalOptions* globalOptions)
{
    // Lock semafore if necessary
    std::unique_ptr<SharedMemory::lock> pSemLock;
    if(globalOptions == NULL)
    {
        pSemLock.reset(new SharedMemory::lock);
        UDS::UTL_UDSGlobalOptions* globalOptions = EV_CURTP->GetUDSGlobalOptions();
            smcASSERT(globalOptions);
    }

    bool bNewMode = globalOptions->GetFactoryMode();
    if((bNewMode   &&   !ms_bFactoryMode)  ||  (!bNewMode   &&   ms_bFactoryMode))
    {
        ms_bFactoryMode = bNewMode;
        bNewMode = true;  // to return - changed
    }
    else
    {
        bNewMode = false;  // to return - no changes
    }

    return bNewMode;
}


void SmcGuiDataManager::SetCharacterizationMode(bool bSet, bool bApplyTaskFilterNow)
{
    bool bOldSetting = ms_bCharacterizationMode;

    // Reset Characterization mode if role doesn't allow it
    if(!SmcRoleManager::getInstance().IsFeatureAllowed(eCharacterizationMode))
    {
        ms_bCharacterizationMode = false;
    }
    else
    {
        ms_bCharacterizationMode = bSet;
    }

    if((bOldSetting  &&  !ms_bCharacterizationMode)  ||  (!bOldSetting  &&  ms_bCharacterizationMode))
    {
        if(bApplyTaskFilterNow)
        {
            // Has changed. See if some tasks should be hidden
            SmcGuiDataManager::GetInstance()->UpdateTaskValidity(false);
        }

            smcASSERT(SmcSignalManager::GetInstance());
        SmcSignalManager::GetInstance()->SetOptionsChanged(smcOpt_CharacterizationMode);

        // If we have tasks with "Characterization" attributes signal to 
        // all windows about possible changes in active tasks' set
        // (NOTE! Looks to be redundant! UpdateTaskValidity() above should have already signalled)
//        if(m_totalAttrPresenceIndicator   &&   SMC::keMaskAttr_Characterization)
//        {
//            SmcSignalManager::GetInstance()->SetActiveTasksSetChanged();
//        }
    }
}


#if 0
size_t SmcGuiDataManager::ReviseSelectedTasksForValidity()
{
    size_t i, nTasksUnselected = 0;
    SmcTaskDef** pPtrTask = m_parrIndexToTaskPtr;

    SmcArrayTaskDefs arrpMandTasks;

    // First for non-mandatory tasks
    for(i = 0;    i < m_maxGlobTaskLstNdx;    ++i)
    {
        if(*pPtrTask   &&   !(*pPtrTask)->IsGroup())
        {   
            if(*pPtrTask)->IsMandatory())
            {
                arrpMandTasks.Add(*pPtrTask);
            }
            else
            {
    
                if(wxCHK_CHECKED == (*pPtrTask)->GetSelectionState())
                {
                    if(!(*pPtrTask)->IsValid())
                    {
                        (*pPtrTask)->Select(false);
                        ++nTasksUnselected;
                    }
                }
            }
        }
        ++pPtrTask;
    }

    // Then for mandatory tasks (to allow correct decision of veto it or not)
    arrpMandTasks.Sort(CmpTaskDefByHierLvl);
    size_t n = arrpMandTasks.GetCount();
    for(i = 0;    i < n;    ++i)
    {
            smcASSERT(*pPtrTask   &&   !(*pPtrTask)->IsGroup()   &&   (*pPtrTask)->IsMandatory());

        if(wxCHK_CHECKED == (*pPtrTask)->GetSelectionState())
        {
            if(!(*pPtrTask)->IsValid())
            {
                (*pPtrTask)->Select(false);
                ++nTasksUnselected;
            }
        }

        ++pPtrTask;
    }

    arrpMandTasks.Clear();

    return nTasksUnselected;
}
#endif


int SmcGuiDataManager::CombineResults(int& combinedResult, const int singleResultToAdd)
{
        smcASSERT((singleResultToAdd & IMGID_EXPCAL) == 0);
        smcASSERT((singleResultToAdd & IMGID_BKPT) == 0);
        smcASSERT( singleResultToAdd != IMGID_NOW_RUNNING);

    if(singleResultToAdd < 0)
    {
        // Do not combine
        return combinedResult;
    }

    // Decide result based on priorities order: Failed, Not Run, Aborted, Passed

    if(singleResultToAdd == IMGID_FAILED)
    {
        combinedResult = IMGID_FAILED;  // highest priority
    }
    else if(combinedResult < 0  ||  combinedResult == IMGID_NOT_RUN)
    {
        if(combinedResult == IMGID_ABORT)
        {
            // There was a requirement to count combination of "Aborted" and "Passed" as "Passed"
            if(singleResultToAdd != IMGID_NOT_RUN) // only in this case
            {
                combinedResult = singleResultToAdd; // Passed
            }
        }
        else
        {
            combinedResult = singleResultToAdd; // Not run, Aborted, Passed
        }
    }

    return combinedResult;
}


#ifdef UNUSED_SMC_CODE
void SmcGuiDataManager::CombineSelectionStatus(int& combinedStatus, const int singleStatusToAdd)
{
        smcASSERT(combinedStatus >= 0);
        smcASSERT(singleStatusToAdd >= 0);
        smcASSERT(singleStatusToAdd != IMGID_NOW_RUNNING);

    // Decide check state
    int checkStatus = 0;
    if(combinedStatus >= IMGID_CHK_SOME  ||  singleStatusToAdd >= IMGID_CHK_SOME)
    {
        if(combinedStatus >= IMGID_CHK  &&  singleStatusToAdd >= IMGID_CHK)
        {
            checkStatus = IMGID_CHK;
        }
        else
        {
            checkStatus = IMGID_CHK_SOME;
        }
    }

    // Deciede pure status
    combinedStatus = combinedStatus % 8;
    int pureSingleStatus = singleStatusToAdd % 8;

    if(combinedStatus == 0)
    {
        combinedStatus = pureSingleStatus;
    }
    else if(combinedStatus != pureSingleStatus)
    {
        if(combinedStatus == IMGID_NOT_RUN  ||  combinedStatus == IMGID_NOW_RUNNING)
        {
            combinedStatus = 0;
        }
    
        if(pureSingleStatus  &&  pureSingleStatus != IMGID_NOT_RUN)
        {
            combinedStatus |= pureSingleStatus;
            // Exclude Abort and Fail combination. Fail olways dominant
            if(combinedStatus  &  IMGID_FAILED)
            {
                combinedStatus &= ~IMGID_ABORT;
            }
        }
    }

    // Add check state
    combinedStatus |= checkStatus;
}
#endif // UNUSED_SMC_CODE


const char* SmcGuiDataManager::StatusToString(const int status, bool bInSelectionTree)
{
    if(status >= 0)
    {
        const char* szStatus;
        const char* szRunning = "Running...";

        switch(status & 0x0007)
        {
            case IMGID_PASSED:  // == IMGID_NONE
                                    szStatus = "Passed";
                                    break;
            case IMGID_EXPCAL:      szStatus = "Calibration Expired";
                                    break;
            case IMGID_FAILED:      szStatus = "Failed";
                                    break;
            case IMGID_EXP_FAIL:    szStatus = "Failed, Calibration Expired";
                                    break;
            case IMGID_ABORT:       szStatus = "Aborted";
                                    break;
            case IMGID_EXP_ABORT:   szStatus = "Aborted, Calibration Expired";
                                    break;
            case IMGID_NOW_RUNNING: szStatus = szRunning;
                                    break;
//            case IMGID_NOT_RUN:     return "Not run yet";
            default:                    smcASSERT(false);  // imposiible
                                    szStatus =  "?";
        }

        static wxString strResult;
        if(bInSelectionTree)
        {
            strResult.Empty();
            if((status  &  IMGID_NOT_RUN)   &&    szStatus != szRunning)
            {
                strResult = "No current session result yet. Old status: ";
            }

            strResult += szStatus;

            if(status  &  IMGID_BKPT)
            {
                strResult += " (Has \"break on task\" set)";
            }

            return strResult.c_str();
        }

        return szStatus;
    }

    return "-";
}


size_t SmcGuiDataManager::ApplyFind(const char* szWildcard, bool bUseInternalNames, bool bMatchCase, 
                                    bool bIncludeGrpNames, SMC::teCmdSource source)
{
    ClearFindResults();
    m_findSourceType = source;

    wxString strRefinedWildCard(szWildcard);
    strRefinedWildCard.Trim(true);
    strRefinedWildCard.Trim(false);
    if(strRefinedWildCard.IsEmpty())
    {
        return 0;
    }

    if(!bMatchCase)
    {
        // Make wildcard all lowercase
        strRefinedWildCard = szWildcard;
        szWildcard = strRefinedWildCard.MakeLower().c_str();
    }

    m_pRootTaskDef->ApplyFind(strRefinedWildCard.c_str(), m_arrpLastFindOkTasks, bUseInternalNames, 
                              bMatchCase, bIncludeGrpNames, source);

    size_t nFound = m_arrpLastFindOkTasks.GetCount();
    m_ndxCurrFindOkTask = -1;

    return nFound;
}


size_t SmcGuiDataManager::ApplyFind(const SmcArrayAttrRecordsPtrs* pAttrRecords, SMC::teCmdSource source)
{
    ClearFindResults();
    m_findSourceType = source;

        smcASSERT(0 == m_arrpLastFindOkTasks.GetCount());
        smcASSERT(m_pRootTaskDef);

    SmcTaskDef* pTask;
    wxArrayInt arrTaskNdxs;
    size_t nTasks = m_pRootTaskDef->GetAllLeafTasksNdxs(arrTaskNdxs, true);
    if(nTasks > 0)
    {
            smcASSERT(nTasks == arrTaskNdxs.GetCount());

        // Filter those tasks according requested source
        while(nTasks--)
        {
            pTask = GetTaskFromUdsIndex(arrTaskNdxs[nTasks]);

                smcASSERT(pTask);

            if(!(    ((source & SMC::SessionTree)  &&  pTask->GetTaskSessionTreeId().IsOk())
                  || ((source & SMC::TaskSelectionTree)  &&  pTask->GetTaskChoiceTreeId().IsOk())
                  || ((source & SMC::UtilitySelectionTree)  &&  pTask->GetUtilityChoiceTreeId().IsOk())))
            {
                arrTaskNdxs.RemoveAt(nTasks);
            }
        }

        wxArrayInt arrNdxFilteredOff;
        FilterTasksByAttr(pAttrRecords, arrTaskNdxs, arrNdxFilteredOff);

        nTasks = arrTaskNdxs.GetCount();
        for(size_t i = 0;   i < nTasks;   ++i)
        {
            pTask = GetTaskFromUdsIndex(arrTaskNdxs[i]);
                smcASSERT(pTask);
            m_arrpLastFindOkTasks.Add(pTask);
        }
    }

    size_t nFound = m_arrpLastFindOkTasks.GetCount();
    m_ndxCurrFindOkTask = -1;

    return nFound;
}


const SmcTaskDef* SmcGuiDataManager::GetNextTaskFound(SMC::teCmdSource source)
{
    if(m_findSourceType != source)
    {
        return NULL;
    }

    const SmcTaskDef* pTask;
    size_t nTasks = m_arrpLastFindOkTasks.GetCount();
    for(size_t i = ++m_ndxCurrFindOkTask;   i < nTasks;   ++i)
    {
        pTask = m_arrpLastFindOkTasks[i];

            smcASSERT((   ((source & SMC::SessionTree)  &&  pTask->GetTaskSessionTreeId().IsOk())
                       || ((source & SMC::TaskSelectionTree)  &&  pTask->GetTaskChoiceTreeId().IsOk())
                       || ((source & SMC::UtilitySelectionTree)  &&  pTask->GetUtilityChoiceTreeId().IsOk())));

        m_ndxCurrFindOkTask = i;
        return pTask;
    }

    return NULL;
}


void SmcGuiDataManager::GetArrayTasksFromIDs(const wxArrayInt& arrTaskUdsIDs, SmcArrayTaskDefs& arrpTasks) const
{
    size_t nTasks = arrTaskUdsIDs.GetCount();

    arrpTasks.Empty();
    arrpTasks.Add(NULL, nTasks);

    for(size_t i = 0;   i < nTasks;   ++i)
    {
        arrpTasks[i] = GetTaskFromUdsIndex(arrTaskUdsIDs[i]);
    }
}


void SmcGuiDataManager::GetArrayIDsFromTasks(const SmcArrayTaskDefs& arrpTasks, wxArrayInt& arrTaskUdsIDs) const
{
    size_t nTasks = arrpTasks.GetCount();

    arrTaskUdsIDs.Empty();
    arrTaskUdsIDs.Add(0, nTasks);

    for(size_t i = 0;   i < nTasks;   ++i)
    {
        arrTaskUdsIDs[i] = arrpTasks[i]->GetUDSTaskIndex();
    }
}


int SmcTaskDef::EnsureMandatoryCompleteness(SmcArrayTaskDefs& arrpLeafTasks)
{
    SmcTaskDef* pTask;
    SmcTaskDef* pGroup = NULL;
    SmcTaskDef** pNdxToTaskBuffer = SmcGuiDataManager::GetIndexToTaskBuffer();
        smcASSERT(pNdxToTaskBuffer    &&    NULL == *pNdxToTaskBuffer);
    int nBufSize = *((int*)(pNdxToTaskBuffer - 1));

    int i, nTasks = arrpLeafTasks.GetCount();
    int nTasksOriginal = nTasks;
    bool bAllowRunningSeparateMandatoryTasks = SmcRoleManager::getInstance().IsFeatureAllowed(eAllowMandTasksDirectSelect);

    // First 'register' all selected tasks and all their parent groups up by chain in 'pNdxToTaskBuffer'

    for(i = 0;   i < nTasks;   ++i)
    {
        pTask = arrpLeafTasks[i];

            smcASSERT(pTask == NULL   ||   !pTask->IsGroup());

        while(pTask)
        {
                smcASSERT(0 <= pTask->GetFinalOrderIndex());
                smcASSERT(pTask->GetFinalOrderIndex() < nBufSize);
                smcASSERT(pTask->IsValid());

            pNdxToTaskBuffer[pTask->GetFinalOrderIndex()] = pTask;

            if(pTask->IsMandatory()   &&   bAllowRunningSeparateMandatoryTasks)
            {
                    smcASSERT(!pTask->IsGroup()); // We have no mandatory groups

                // To allow running of separate mandatory tasks (for EngDev users only)
                // skip registering immediate parent for madatory completeness.
                // If there are other non-mandatory tasks of the same group in selection
                // the parent will be included for their 'pTask'. 
                // If not (i.e. selection contains only mandatory task(s)) do not force
                // including others for EngDev users.
                pTask = pTask->GetParent();

                if(pTask == NULL)
                {
                    break;
                }
            }

            pTask = pTask->GetParent();
        }
    }

    // Now for each "registered" group register their set of mandatory tasks
    SmcArrayTaskDefs arrpTasks;
    SmcTaskDef** pTaskPtr = pNdxToTaskBuffer;

    for(i = 0;   i < nBufSize;   ++i)
    {
        pTask = *pTaskPtr++;

        if(pTask   &&   pTask->IsGroup())
        {
            nTasks = pTask->GetLocalMandatoryTasks(arrpTasks);
                smcASSERT(nTasks == arrpTasks.GetCount());

            while(nTasks--)
            {
                pTask = arrpTasks[nTasks];

                    smcASSERT(0 <= pTask->GetFinalOrderIndex());
                    smcASSERT(pTask->GetFinalOrderIndex() < nBufSize);
                    smcASSERT(pTask->IsValid());

                pNdxToTaskBuffer[pTask->GetFinalOrderIndex()] = pTask;
            }
        }
    }

    // Now collect all leaf tasks 'registered' in 'pNdxToTaskBuffer' into 'arrpLeafTasks'

    arrpLeafTasks.Empty();
    pTaskPtr = pNdxToTaskBuffer;

    for(i = 0;   i < nBufSize;   ++i)
    {
        pTask = *pTaskPtr++;

        if(pTask   &&   !pTask->IsGroup())
        {
                smcASSERT(pTask->IsValid());

            arrpLeafTasks.Add(pTask);
        }
    }

    SmcGuiDataManager::ReleaseIndexToTaskBuffer();

        smcASSERT(nTasksOriginal <= arrpLeafTasks.GetCount());

    return (arrpLeafTasks.GetCount() - nTasksOriginal);
}


int SmcTaskDef::EnsureMandatoryCompleteness(wxArrayInt& arrTaskUdsIDs)
{
    SmcGuiDataManager* pDataManager = SmcGuiDataManager::GetInstance();
        smcASSERT(pDataManager);

    SmcArrayTaskDefs arrpTasks;
    int nTasksAdded = 0;
    pDataManager->GetArrayTasksFromIDs(arrTaskUdsIDs, arrpTasks);
    // for tasks execution add not selected mandatory tasks to the list of selected tasks(arrTaskUdsIDs)
    if (!SmcRoleManager::getInstance().IsFeatureAllowed(eAllowMandTasksDirectSelect))
    {
        nTasksAdded = EnsureMandatoryCompleteness(arrpTasks);
        pDataManager->GetArrayIDsFromTasks(arrpTasks, arrTaskUdsIDs);
    }
    return nTasksAdded;
}


size_t SmcTaskDef::GetMandatoriesForTask(SmcArrayTaskDefs& arrpMandTasks, const int part) const
{
    arrpMandTasks.Empty();

    if(IsGroup()   &&   0 < m_arrpSubTask.GetCount())
    {
        return GetMandatoriesForTask(arrpMandTasks, m_arrpSubTask[0], part);
    }
    else if(GetParent())
    {
        return GetParent()->GetMandatoriesForTask(arrpMandTasks, this, part);
    }

    return 0;  // no mandatory tasks for root
}


size_t SmcTaskDef::GetMandatoriesForTask(SmcArrayTaskDefs& arrpMandTasks, const SmcTaskDef* pTask, 
                                         const int part) const
{
        smcASSERT(IsGroup()   &&   pTask   &&   this == pTask->GetParent());

    // First make parents fill the array with mandatory tasks before 'this'
    if(GetParent()   &&   part <= 0)
    {
        GetParent()->GetMandatoriesForTask(arrpMandTasks, this, -1);
    }

    // Then fill mandatory tasks, which come prior to 'pTask'
    SmcTaskDef* pSubTask;
    size_t i = 0, nTasks = m_arrpSubTask.GetCount();

    while(i < nTasks   &&   m_arrpSubTask[i] != pTask)
    {
        pSubTask = m_arrpSubTask[i++];
        if(part <= 0   &&   pSubTask->IsMandatory()   &&   pSubTask->IsValid())
        {
            arrpMandTasks.Add(pSubTask);
        }
    }

        smcASSERT(i < nTasks);   // pTask ought to be among subtasks
        smcASSERT(pTask == m_arrpSubTask[i]);

    // Add 'pTask' itself if it is Mandatory and 'all' mandatory tasks are requested
    if(part == 0   &&   pTask->IsMandatory()    &&    pTask->IsValid())
    {
            smcASSERT(!pTask->IsGroup());

        arrpMandTasks.Add(m_arrpSubTask[i]);
    }

    // Add mandatory subtasks, which come after 'pTask'
    if(part >= 0)
    {
        while(++i < nTasks)
        {
            pSubTask = m_arrpSubTask[i];
            if(pSubTask->IsMandatory()   &&   pSubTask->IsValid())
            {
                arrpMandTasks.Add(pSubTask);
            }
        }

        // Now make parents fill the array with mandatory tasks coming after 'this'
        if(GetParent()   &&   part >= 0)
        {
            GetParent()->GetMandatoriesForTask(arrpMandTasks, this, 1);
        }
    }

    return arrpMandTasks.GetCount();
}


/*
size_t SmcTaskDef::GetTrailingMandatoryTasksInGroup(wxArrayInt& arrMandTaskUdsIDs) const
{
    arrMandTaskUdsIDs.Empty();

    if(IsGroup())
    {
        return 0;
    }

    SmcTaskDef* pParent = GetParent();
        smcASSERT(pParent);

    size_t i = 0, n = pParent->m_arrpSubTask.GetCount();

    // Find 'this' task first
    while(i < n   &&   this != pParent->m_arrpSubTask[i])
    {
        ++i;
    }
        smcASSERT(i < n);

    // Now look for all mandatory tasks after 'i'
    SmcTaskDef* pTask;
    while(++i < n)
    {
        pTask = pParent->m_arrpSubTask[i];

        // Normally Mandatory tasks should always be valid, but just put here a check for prophylactic
        // since conditions and requirements are constantly changing...
        if(pTask->IsMandatory()   &&   pTask->IsValid())
        {
            arrMandTaskUdsIDs.Add(pTask->GetUDSTaskIndex());
        }
    }

    return arrMandTaskUdsIDs.GetCount();
}
*/

#ifdef UNUSED_SMC_CODE
size_t SmcGuiDataManager::GetTrailingMandatoryTasksInGroup(unsigned int taskUdsID, wxArrayInt& arrMandTaskUdsIDs) const
{
    SmcTaskDef* pTask = GetTaskFromUdsIndex(taskUdsID);
    if(pTask)
    {
        SmcArrayTaskDefs arrpMandTasks;

        if(0 < pTask->GetMandatoriesForTask(arrpMandTasks, 1))
        {
            GetArrayIDsFromTasks(arrpMandTasks, arrMandTaskUdsIDs);
            return arrMandTaskUdsIDs.GetCount();
        }
    }

    arrMandTaskUdsIDs.Empty();

    return 0;
}
#endif // UNUSED_SMC_CODE


SmcTaskDef** SmcGuiDataManager::GetIndexToTaskBuffer()
{
        smcASSERT(ms_parrIndexToTaskBuffer);

    int size = reinterpret_cast<intptr_t>(*ms_parrIndexToTaskBuffer);

        // If *ms_parrIndexToTaskBuffer is positive then this buffer is currently being used by other 
        // part of code. Change the code in this case. This buffer is supposed to be used by only one 
        // part of code at the same time.
        // The following assert is used to to catch the case:
        smcASSERT(size < 0);

    size = -size;

    // Make *ms_parrIndexToTaskBuffer positive to show that the buffer is busy
    *ms_parrIndexToTaskBuffer = reinterpret_cast<SmcTaskDef*>(size);

    // Reset buffer values
    memset(ms_parrIndexToTaskBuffer + 1, 0, size * sizeof(void*));

    return (ms_parrIndexToTaskBuffer + 1);
}


void SmcGuiDataManager::ReleaseIndexToTaskBuffer()
{
        smcASSERT(ms_parrIndexToTaskBuffer);
    
    int size = reinterpret_cast<intptr_t>(*ms_parrIndexToTaskBuffer);
        // If *ms_parrIndexToTaskBuffer is negative then this buffer is currently being used by other code
        // Change the code in this case. This buffer is supposed to be used by only one part of code
        // at the same time. 
        // Put the following assert to catch tha case:
        smcASSERT(size > 0);
    
    size = -size;
    
    // Make *ms_parrIndexToTaskBuffer positive to show that the buffer is busy
    *ms_parrIndexToTaskBuffer = reinterpret_cast<SmcTaskDef*>(size);
}


bool SmcGuiDataManager::SaveSummaryCSV(const char* szFileName, SmcTasksSessionTreeCtrl* pTreeCtrl, 
                                       wxString* pStrErr) const
{
        smcASSERT(pTreeCtrl);
        smcASSERT(szFileName  &&  *szFileName);

    const char* szCrLf = "\r\n";
    FILE* fOut = fopen(szFileName, "w");
    if(fOut == NULL)
    {
       if(pStrErr)
       {
           char szError[1024];
           *pStrErr << "Can not create \"" <<  szFileName << "\" for writing:\n\n" << strerror_r(errno, szError, 1024);
       }
       return false;
    }

    // Create columns header row
    wxString strRow;
    int nColumns = pTreeCtrl->GetColumnCount();
    int nColumnsShown = 0;
    for(int i = 0;   i < nColumns;   ++i)
    {
        if(pTreeCtrl->IsColumnShown(i))
        {
            if(!strRow.IsEmpty())
            {
                strRow << ',';
            }

            if(SmcTasksSessionTreeCtrl::keTime == pTreeCtrl->GetColumnType(i))
            {
                strRow << "Duration (sec.)";
            }
            else
            {
                strRow << pTreeCtrl->GetColumnText(i);
            }

            ++nColumnsShown;
        }
    }

    // Create header part
        wxASSERT(nColumnsShown >= 2);
    wxString strTailCommas(',', nColumnsShown - 2);
    strTailCommas << szCrLf;
    wxString strHeader;

    // Add build name (aka version)

    string szBuffBbuildString;
    szBuffBbuildString = Cosmos::FileUtil::getTargetName();

    strHeader << "Version:," << szBuffBbuildString << strTailCommas;

    // Add tester name
    strHeader << "Tester:," << tr_sp->tester_name << strTailCommas;

    // Add creation date
    wxDateTime tm = wxDateTime::Now();
    wxString strCreationDate = tm.FormatISODate() + " " + tm.FormatISOTime();

    strHeader << "Created:," << strCreationDate << strTailCommas;

    // Add separator row
    strHeader << szCrLf;

    // Add columns header row
    strHeader << strRow << szCrLf;
    fwrite(strHeader.c_str(), strHeader.Length(), 1, fOut);

    SmcTaskDef* pTask = NULL;
    wxTreeItemId item = pTreeCtrl->GetRootItem();
    while(item.IsOk())
    {
        pTask = pTreeCtrl->GetTaskDef(item);
        strRow = pTask->GetSummaryCVSrow(pTreeCtrl);
        strRow << szCrLf;

        fwrite(strRow.c_str(), strRow.Length(), 1, fOut);

        item = pTreeCtrl->GetNext(item);
    }

    fclose(fOut);

    return true;
}



bool SmcGuiDataManager::SaveSummaryXML(const char* szFileName, SmcTasksSessionTreeCtrl* pTreeCtrl, 
                                       wxString* pStrErr) const
{
    const char* szXmlTmpl_1_Autor =
                "<?xml version=\"1.0\"?>\r\n"
                "<?mso-application progid=\"Excel.Sheet\"?>\r\n"
                "<Workbook xmlns=\"urn:schemas-microsoft-com:office:spreadsheet\"\r\n"
                " xmlns:o=\"urn:schemas-microsoft-com:office:office\"\r\n"
                " xmlns:x=\"urn:schemas-microsoft-com:office:excel\"\r\n"
                " xmlns:ss=\"urn:schemas-microsoft-com:office:spreadsheet\"\r\n"
                " xmlns:html=\"http://www.w3.org/TR/REC-html40\">\r\n"
                " <DocumentProperties xmlns=\"urn:schemas-microsoft-com:office:office\">\r\n"
                "  <LastAuthor>";
    
    const char* szXmlTmpl_2_CreationTime = "</LastAuthor>\r\n  <Created>";
    
    const char* szXmlTmpl_3_Name = "Z</Created>\r\n"
                "  <Version>11.9999</Version>\r\n"
                " </DocumentProperties>\r\n"
                " <ExcelWorkbook xmlns=\"urn:schemas-microsoft-com:office:excel\">\r\n"
                "  <WindowHeight>10000</WindowHeight>\r\n"
                "  <WindowWidth>10000</WindowWidth>\r\n"
                "  <WindowTopX>100</WindowTopX>\r\n"
                "  <WindowTopY>100</WindowTopY>\r\n"
                "  <ProtectStructure>False</ProtectStructure>\r\n"
                "  <ProtectWindows>False</ProtectWindows>\r\n"
                " </ExcelWorkbook>\r\n"
                " <Styles>\r\n"
                "  <Style ss:ID=\"Default\" ss:Name=\"Normal\">\r\n"
                "   <Alignment ss:Vertical=\"Bottom\"/>\r\n"
                "   <Borders/>\r\n"
                "   <Font/>\r\n"
                "   <Interior/>\r\n"
                "   <NumberFormat/>\r\n"
                "   <Protection/>\r\n"
                "  </Style>\r\n"
                "  <Style ss:ID=\"s21\">\r\n"
                "   <Font x:CharSet=\"204\" x:Family=\"Swiss\" ss:Bold=\"1\"/>\r\n"
                "  </Style>\r\n"
                "  <Style ss:ID=\"s22\">\r\n"
                "   <NumberFormat ss:Format=\"yyyy\\-m\\-d\\ h:mm:ss\"/>\r\n"
                "  </Style>\r\n"
                "  <Style ss:ID=\"s23\">\r\n"
    //            "   <NumberFormat ss:Format=\"h:mm:ss.000\"/>\r\n"
                "   <NumberFormat ss:Format=\"#,##0.000\"/>\r\n"
                "  </Style>\r\n"
                "  <Style ss:ID=\"s24\">\r\n"
                "   <Alignment ss:Horizontal=\"Left\" ss:Vertical=\"Bottom\"/>\r\n"
                "   <NumberFormat ss:Format=\"yyyy\\-m\\-d\\ h:mm:ss\"/>\r\n"
                "  </Style>\r\n"
                "  <Style ss:ID=\"s25\">\r\n"
                "   <Font x:CharSet=\"204\" x:Family=\"Swiss\" ss:Bold=\"1\"/>\r\n"
                "   <Interior ss:Color=\"#C0C0C0\" ss:Pattern=\"Solid\"/>\r\n"
                "  </Style>\r\n"
                " </Styles>\r\n"
                " <Worksheet ss:Name=\"";
    
    const char* szXmlTmpl_4_Columns = "\">\r\n  <Table ss:ExpandedColumnCount=\"";
    
    const char* szXmlTmpl_5_Rows = "\" ss:ExpandedRowCount=\"";
    
    const char* szXmlTmpl_ColWidtsStart = "\" x:FullColumns=\"1\"\r\n   x:FullRows=\"1\">\r\n";
    
    const char* szXmlTmpl_ColWidth = "   <Column ss:AutoFitWidth=\"0\" ss:Width=\"";
    const char* szXmlTmpl_ColWidthEnd = "\"/>\r\n";
    
    const char* szXmlTmpl_TargetNameRowStart = "   <Row>\r\n"
                                               "    <Cell ss:StyleID=\"s21\"><Data ss:Type=\"String\">Version:</Data></Cell>\r\n"
                                               "    <Cell><Data ss:Type=\"String\">";
    
    const char* szXmlTmpl_TesterNameRowStart = "</Data></Cell>\r\n"
                                               "   </Row>\r\n"
                                               "   <Row>\r\n"
                                               "    <Cell ss:StyleID=\"s21\"><Data ss:Type=\"String\">Tester:</Data></Cell>\r\n"
                                               "    <Cell><Data ss:Type=\"String\">";
    
    const char* szXmlTmpl_CreateDateRowStart = "</Data></Cell>\r\n"
                                               "   </Row>\r\n"
                                               "   <Row>\r\n"
                                               "    <Cell ss:StyleID=\"s21\"><Data ss:Type=\"String\">Created:</Data></Cell>\r\n"
                                               "    <Cell ss:MergeAcross=\"2\" ss:StyleID=\"s24\"><Data ss:Type=\"DateTime\">";
    
    const char* szXmlTmpl_HeaderRowStart  = "</Data></Cell>\r\n"
                                            "   </Row>\r\n"
                                            "   <Row ss:Index=\"5\" ss:StyleID=\"s25\">\r\n";
    
    const char* szXmlTmpl_HeaderColNameStart = "    <Cell><Data ss:Type=\"String\">";
    const char* szXmlTmpl_HeaderColNameEnd = "</Data></Cell>\r\n";
    
    const char* szXmlTmpl_RowEnd = "   </Row>\r\n";

    const char* szXmlTmpl_Tile =
                    "  </Table>\r\n"
                    "  <WorksheetOptions xmlns=\"urn:schemas-microsoft-com:office:excel\">\r\n"
                    "   <Print>\r\n"
                    "    <ValidPrinterInfo/>\r\n"
                    "    <HorizontalResolution>600</HorizontalResolution>\r\n"
                    "    <VerticalResolution>600</VerticalResolution>\r\n"
                    "   </Print>\r\n"
                    "   <Selected/>\r\n"
                    "   <Panes>\r\n"
                    "    <Pane>\r\n"
                    "     <Number>3</Number>\r\n"
                    "     <ActiveRow>1</ActiveRow>\r\n"
                    "    </Pane>\r\n"
                    "   </Panes>\r\n"
                    "   <ProtectObjects>False</ProtectObjects>\r\n"
                    "   <ProtectScenarios>False</ProtectScenarios>\r\n"
                    "  </WorksheetOptions>\r\n"
                    " </Worksheet>\r\n"
                    "</Workbook>\r\n";

        smcASSERT(pTreeCtrl);
        smcASSERT(szFileName  &&  *szFileName);

    // Create the file
    const char* szCrLf = "\r\n";
    FILE* fOut = fopen(szFileName, "w");
    if(fOut == NULL)
    {
       if(pStrErr)
       {
           char szError[1024];
           *pStrErr << "Can not create \"" <<  szFileName << "\" for writing:\n\n" << strerror_r(errno, szError, 1024);
       }
       return false;
    }

    // Start to fill with data using XML template texts

    wxString strText = szXmlTmpl_1_Autor;

    // Add user (autor) name
    wxString str;
    wxString strName = cuserid(NULL);
    char buf_passw[1024];
    int rc;
    struct passwd password;
    struct passwd *pw;

    rc = getpwnam_r(strName.c_str(), &password, buf_passw, 1024, &pw);
    if (pw == NULL)
    {
        if (rc != 0)
            errno = rc;
        return false;
    }
    if(pw != NULL   &&   pw->pw_gecos != NULL)
    {
        str = pw->pw_gecos;
        str += " (" + strName + ")";
        strName = str;
    }

#if 0
    // Add host name
    char buf[250];
    if(0 == gethostname(buf, 250))
    {
        strName << " - " << buf;
    }
#endif

    // Add "Name (login) - hostname" string
    strText << strName;

    // Add creation time
    strText << szXmlTmpl_2_CreationTime;

    wxDateTime tm = wxDateTime::Now();
    wxString strCreationDate = tm.FormatISODate() + "T" + tm.FormatISOTime();

    strText << strCreationDate;

    // Add sheet name
    strText << szXmlTmpl_3_Name << "SMC+ Session Summary";

    // Add # of columns
    strText << szXmlTmpl_4_Columns;

    int i, nColumns = pTreeCtrl->GetColumnCount();
    int nColumnsShown = nColumns;
    for(i = 0;   i < nColumns;   ++i)
    {
        if(!pTreeCtrl->IsColumnShown(i))
        {
            --nColumnsShown;
        }
    }
    str = wxString::Format("%d", nColumnsShown);

    strText << str << szXmlTmpl_5_Rows;

    // Add number of rows
    int nRows = pTreeCtrl->GetCount();

    // Reserve 1 row for column names + 3 rows for Build, Tester and Creation Date
    // + 1 empty separator row 
    str = wxString::Format("%d", nRows + 2 + 4);

    strText << str << szXmlTmpl_ColWidtsStart;

    // Add column widths
    for(i = 0;   i < nColumns;   ++i)
    {
        if(pTreeCtrl->IsColumnShown(i))
        {
            str = wxString::Format("%d", (8 * pTreeCtrl->GetColumnWidth(i)) / 10);
            strText << szXmlTmpl_ColWidth << str << szXmlTmpl_ColWidthEnd;
        }
    }

    // Add target build (aka version) name
    string szBuffBbuildString = Cosmos::FileUtil::getTargetName();

    strText << szXmlTmpl_TargetNameRowStart << szBuffBbuildString;

    // Add tester name
    strText << szXmlTmpl_TesterNameRowStart << tr_sp->tester_name;

    // Add creation date
    strText << szXmlTmpl_CreateDateRowStart << strCreationDate;

    // Add now column names
    strText << szXmlTmpl_HeaderRowStart;
    for(i = 0;   i < nColumns;   ++i)
    {
        if(pTreeCtrl->IsColumnShown(i))
        {
            strText << szXmlTmpl_HeaderColNameStart;

            if(SmcTasksSessionTreeCtrl::keTime == pTreeCtrl->GetColumnType(i))
            {
                strText << "Duration (sec.)";
            }
            else
            {
                strText << pTreeCtrl->GetColumnText(i);
            }
            strText << szXmlTmpl_HeaderColNameEnd;
        }
    }
    strText << szXmlTmpl_RowEnd;

    // Flush data we got till now
    fwrite(strText.c_str(), strText.Length(), 1, fOut);
    strText.Empty();

    // Now go ahead and fill rows
    wxString strRow;
    SmcTaskDef* pTask = NULL;
    wxTreeItemId item = pTreeCtrl->GetRootItem();
    while(item.IsOk())
    {
        pTask = pTreeCtrl->GetTaskDef(item);
        strRow = pTask->GetSummaryXMLrow(pTreeCtrl);

        fwrite(strRow.c_str(), strRow.Length(), 1, fOut);

        item = pTreeCtrl->GetNext(item);

        --nRows;
    }
        wxASSERT(nRows == 0);

    strRow = szXmlTmpl_Tile;
    fwrite(strRow.c_str(), strRow.Length(), 1, fOut);

    fclose(fOut);

    return true;
}


wxString SmcTaskDef::GetSummaryXMLrow(SmcTasksSessionTreeCtrl* pTreeCtrl) const
{
        wxASSERT(m_idItem.IsOk());

    const char* szXmlTmpl_RowStart = "   <Row>\r\n";
    const char* szXmlTmpl_RowEnd   = "   </Row>\r\n";
    const char* szXmlTmpl_CellStart = "    <Cell";
    const char* szXmlTmpl_CellIndexStart = " ss:Index=\"";
    const char* szXmlTmpl_CellIndexEnd = "\"";
    const char* szXmlTmpl_CellStyleStart = " ss:StyleID=\"s";
    const char* szXmlTmpl_CellStyleEnd = "\"";
    const char* szXmlTmpl_CellDataType = "><Data ss:Type=\"";
    const char* szXmlTmpl_CellValue = "\">";
    const char* szXmlTmpl_CellEnd = "</Data></Cell>\r\n";

    const char* sarrDataType[] = {
                                    "String",   // keTree,
                                    "String",   // keHWtype,
                                    "String",   // keLbdType,
                                    "Number",   // keTotal,
                                    "Number",   // keAborted,
                                    "Number",   // keFailed,
                                    "DateTime", // keLastRun,
                                    "Number",   // keTime,
                                 };

    wxString strRow(szXmlTmpl_RowStart);

    int n, i, nColumns = pTreeCtrl->GetColumnCount();
    int nColumnsShown = 0;
    wxString strValue;
    wxString strCell;
    for(i = 0;   i < nColumns;   ++i)
    {
        if(pTreeCtrl->IsColumnShown(i))
        {
            strCell = szXmlTmpl_CellStart;

            // Add column index if last column has no data
            if(i > 0    &&   strValue.IsEmpty())
            {
                strCell << szXmlTmpl_CellIndexStart << wxString::Format("%d", nColumnsShown+1) << szXmlTmpl_CellIndexEnd;
            }

            strValue.Empty();

            int columnType = pTreeCtrl->GetColumnType(i);
            switch(columnType)
            {
                case SmcTasksSessionTreeCtrl::keTree:
                            {
                                // Decide number of indents
                                const int nSingleIndent = 4;
                                int nIndents = 0;
            
                                SmcTaskDef* pParent = GetParent();
                                while(pParent)
                                {
                                    ++nIndents;
                                    pParent = pParent->GetParent();
                                }
            
                                strValue.Append(' ', nIndents * nSingleIndent);
            
                                // Name and HW Type...
                                if(IsRoot())
                                {
                                    strValue << g_szTasksRootName << ",";
                                }
                                else
                                {
                                    strValue << GetExtName();
                                }
                            }
                            break;

                case SmcTasksSessionTreeCtrl::keHWtype:

                            strValue << GetHwTypeString();
                            break;

                case SmcTasksSessionTreeCtrl::keLbdType:

                            strValue << GetLoadboardsString(true, true, true); //!bUsePdb);
                            break;

                case SmcTasksSessionTreeCtrl::keTotal:

                            strValue << wxString::Format("%zd", GetWiseNumberOfSessionRuns());
                            break;

                case SmcTasksSessionTreeCtrl::keAborted:

                            strValue << wxString::Format("%zd", GetNumberOfSessionAborteds());
                            break;

                case SmcTasksSessionTreeCtrl::keFailed:

                            n = GetWiseNumberOfFaileds(NULL, false);
                            strValue << wxString::Format("%d", n);
                            break;

                case SmcTasksSessionTreeCtrl::keLastRun:
                            {
                                time_t lastTime = GetWiseLastRunTime();
                                if(lastTime)
                                {
                                    wxDateTime tm(lastTime);
                                    wxString str = tm.FormatISODate() + "T" + tm.FormatISOTime();
                                    str.Trim(true);
                                    str.Trim(false);

                                    strCell << szXmlTmpl_CellStyleStart << "22" << szXmlTmpl_CellStyleEnd;

                                    strValue << str;
                                }
                            }
                            break;

                case SmcTasksSessionTreeCtrl::keTime:
//                            if(0 < GetNumberOfSessionRuns(false))
                            {
                                // The time it took from the task to finish during last run
                                timeval tVal = GetLastDuration();
                            if(timerisset(&tVal))
                            {
                                int secs = tVal.tv_sec % 60;
                                int mins = tVal.tv_sec / 60;
                                int hours = mins / 60;
                                mins = mins % 60;

                                wxString str;

                                if(hours > 0)
                                {
                                    secs += hours * 3600;
//                                    str << wxString::Format("%02d:", hours);
                                }
                                //else
                                //{
                                //    str = "   ";
                                //}
        
                                if(mins > 0)
                                {
                                    secs += mins * 60;
//                                    str << wxString::Format("%02d:", mins);
                                }
                                //else
                                //{
                                //    str << "   ";
                                //}


                                str << wxString::Format("%02d.%03lu", secs, (tVal.tv_usec / 1000));//32_to_64_porting
        
                                //str.Trim(true);
                                //str.Trim(false);
        
                                strCell << szXmlTmpl_CellStyleStart << "23" << szXmlTmpl_CellStyleEnd;
                                strValue << str;
                            }
                            }
                            break;

                default:    ;  smcASSERT(strValue.IsEmpty()); // Leave strValue empty
            }

            if(!strValue.IsEmpty())
            {
                strCell << szXmlTmpl_CellDataType << sarrDataType[columnType] 
                        << szXmlTmpl_CellValue << strValue
                        << szXmlTmpl_CellEnd;

                strRow << strCell;
            }

            ++nColumnsShown;
        }
    }

    strRow << szXmlTmpl_RowEnd;

    return strRow;
}


wxString SmcTaskDef::GetSummaryCVSrow(SmcTasksSessionTreeCtrl* pTreeCtrl) const
{
        smcASSERT(SmcMainFrame::GetInstance());

    int n, i, nColumns = pTreeCtrl->GetColumnCount();
    int columnType = 0;
    wxString strValue, strRow;
    int cntColsWritten = 0;

    for(i = 0;   i < nColumns;   ++i)
    {
        strValue.Empty();
        if(pTreeCtrl->IsColumnShown(i))
        {
            columnType = pTreeCtrl->GetColumnType(i);
            switch(columnType)
            {
                case SmcTasksSessionTreeCtrl::keTree:
                            {
                                // Decide number of indents
                                const int nSingleIndent = 4;
                                int nIndents = 0;
        
                                SmcTaskDef* pParent = GetParent();
                                while(pParent)
                                {
                                    ++nIndents;
                                    pParent = pParent->GetParent();
                                }
        
                                strValue.Append(' ', nIndents * nSingleIndent);
        
                                // Name and HW Type...
                                if(IsRoot())
                                {
                                    strValue << g_szTasksRootName;
                                }
                                else
                                {
                                    strValue << GetExtName();
                                }
                            }
                            break;
        
                case SmcTasksSessionTreeCtrl::keHWtype:
        
                            strValue << GetHwTypeString();
                            break;
        
                case SmcTasksSessionTreeCtrl::keLbdType:

                            strValue << GetLoadboardsString(true, true, true); //!bUsePdb);
                            break;

                case SmcTasksSessionTreeCtrl::keTotal:
        
                            strValue << wxString::Format("%zd", GetWiseNumberOfSessionRuns());
                            break;
        
                case SmcTasksSessionTreeCtrl::keAborted:
        
                            strValue << wxString::Format("%zd", GetNumberOfSessionAborteds());
                            break;
        
                case SmcTasksSessionTreeCtrl::keFailed:

                            n = GetWiseNumberOfFaileds(NULL, false);
                            strValue << wxString::Format("%d", n);
                            break;
        
                case SmcTasksSessionTreeCtrl::keLastRun:
                            {
                                time_t lastTime = GetWiseLastRunTime();
                                if(lastTime)
                                {
                                    wxDateTime tm(lastTime);
                                    wxString str = tm.FormatISODate() + " " + tm.FormatISOTime();
                                    str.Trim(true);
                                    str.Trim(false);
        
                                    strValue << str;
                                }
                            }
                            break;
        
                case SmcTasksSessionTreeCtrl::keTime:
//                            if(0 < GetNumberOfSessionRuns(false))
                            {
                                // The time it took from the task to finish during last run
                                timeval tVal = GetLastDuration();
                            if(timerisset(&tVal))
                            {
                                int secs = tVal.tv_sec % 60;
                                int mins = tVal.tv_sec / 60;
                                int hours = mins / 60;
                                mins = mins % 60;
        
                                wxString str;
        
                                if(hours > 0)
                                {
                                    secs += hours * 3600;
        //                                    str << wxString::Format("%02d:", hours);
                                }
                                //else
                                //{
                                //    str = "   ";
                                //}
        
                                if(mins > 0)
                                {
                                    secs += mins * 60;
        //                                    str << wxString::Format("%02d:", mins);
                                }
                                //else
                                //{
                                //    str << "   ";
                                //}
        
        
                                str << wxString::Format("%02d.%03lu", secs, (tVal.tv_usec / 1000));//32_to_64_porting
        
                                //str.Trim(true);
                                //str.Trim(false);
        
                                strValue << str;
                            }
                            }
                            break;
        
                default:    ;  smcASSERT(strValue.IsEmpty()); // Leave strValue empty
            }

            if(cntColsWritten++ > 0)
            {
                strRow << ',';
            }
            strRow << strValue;
        }
    }

    return strRow;
}


size_t SmcTaskDef::GetSummaryRow(wxArrayPtrVoid& arrpSarrColumns, SmcTasksSessionTreeCtrl* pTreeCtrl) const
{
        smcASSERT(SmcMainFrame::GetInstance());

    size_t n, i, nColumns = pTreeCtrl->GetColumnCount();
        smcASSERT(nColumns == arrpSarrColumns.GetCount());
    int columnType = 0;
    wxString strValue;

    for(i = 0;   i < nColumns;   ++i)
    {
        strValue.Empty();
        if(pTreeCtrl->IsColumnShown(i))
        {
            columnType = pTreeCtrl->GetColumnType(i);
            switch(columnType)
            {
                case SmcTasksSessionTreeCtrl::keTree:
                            {
                                // Decide number of indents
                                const int nSingleIndent = 4;
                                int nIndents = 0;

                                SmcTaskDef* pParent = GetParent();
                                while(pParent)
                                {
                                    ++nIndents;
                                    pParent = pParent->GetParent();
                                }

                                strValue.Append(' ', nIndents * nSingleIndent);

                                // Name and HW Type...
                                if(IsRoot())
                                {
                                    strValue << g_szTasksRootName;
                                }
                                else
                                {
                                    strValue << GetExtName();
                                }
                            }
                            break;

                case SmcTasksSessionTreeCtrl::keHWtype:

                            strValue << GetHwTypeString();
                            break;

                case SmcTasksSessionTreeCtrl::keLbdType:

                            strValue << GetLoadboardsString(true, true, true); //!bUsePdb);
                            break;

                case SmcTasksSessionTreeCtrl::keTotal:

                            strValue << wxString::Format("%zd", GetWiseNumberOfSessionRuns());
                            break;

                case SmcTasksSessionTreeCtrl::keAborted:

                            strValue << wxString::Format("%zd", GetNumberOfSessionAborteds());
                            break;

                case SmcTasksSessionTreeCtrl::keFailed:

                            n = GetWiseNumberOfFaileds(NULL, false);
                            strValue << wxString::Format("%zd", n);
                            break;

                case SmcTasksSessionTreeCtrl::keLastRun:
                            {
                                time_t lastTime = GetWiseLastRunTime();
                                if(lastTime)
                                {
                                    wxDateTime tm(lastTime);
                                    wxString str = tm.FormatISODate() + " " + tm.FormatISOTime();
                                    str.Trim(true);
                                    str.Trim(false);

                                    strValue << str;
                                }
                            }
                            break;

                case SmcTasksSessionTreeCtrl::keTime:
//                            if(0 < GetNumberOfSessionRuns(false))
                            {
                                // The time it took from the task to finish during last run
                                timeval tVal = GetLastDuration();
                            if(timerisset(&tVal))
                            {
                                int secs = tVal.tv_sec % 60;
                                int mins = tVal.tv_sec / 60;
                                int hours = mins / 60;
                                mins = mins % 60;

                                wxString str;

                                if(hours > 0)
                                {
                                    secs += hours * 3600;
        //                                    str << wxString::Format("%02d:", hours);
                                }
                                //else
                                //{
                                //    str = "   ";
                                //}

                                if(mins > 0)
                                {
                                    secs += mins * 60;
        //                                    str << wxString::Format("%02d:", mins);
                                }
                                //else
                                //{
                                //    str << "   ";
                                //}


                                str << wxString::Format("%02d.%03lu", secs, (tVal.tv_usec / 1000));//32_to_64_porting

                                //str.Trim(true);
                                //str.Trim(false);

                                strValue << str;
                            }
                            }
                            break;

                default:    ;  smcASSERT(strValue.IsEmpty()); // Leave strValue empty
            }

            ((wxArrayString*)(arrpSarrColumns[i]))->Add(strValue);
        }
    }

    return arrpSarrColumns.GetCount();
}


bool SmcGuiDataManager::GetSummaryText(wxString& strText, SmcTasksSessionTreeCtrl* pTreeCtrl) const
{
        smcASSERT(pTreeCtrl);

    // Create columns header row
    wxString strCol;
    wxArrayPtrVoid arrpSarrColumns;
    int i, nColumns = pTreeCtrl->GetColumnCount();
    int nColumnsShown = 0, columnType = 0;
    wxArrayString* pSarr;

    arrpSarrColumns.Add(NULL, nColumns);

    for(i = 0;   i < nColumns;   ++i)
    {
        strCol.Empty();

        if(pTreeCtrl->IsColumnShown(i))
        {
            if(SmcTasksSessionTreeCtrl::keTime == pTreeCtrl->GetColumnType(i))
            {
                strCol = "Duration (sec.)";
            }
            else
            {
                strCol = pTreeCtrl->GetColumnText(i);
            }

            ++nColumnsShown;
        }

        pSarr = new wxArrayString;
        pSarr->Add(strCol);
//        pSarr->Add(wxEmptyString);  // reserve 2nd item for separator

        arrpSarrColumns[i] = pSarr;
    }

    // Create header part (Make first (titles') column have fixed (12 symbols) width)
        wxASSERT(nColumnsShown >= 2);

    // Add build name (aka version)
    string szBuffBbuildString = Cosmos::FileUtil::getTargetName();
    strText << "Version:" << wxString(' ', 13 - sizeof("Version:")) << szBuffBbuildString << '\n';

    // Add tester name
    strText << "Tester:" << wxString(' ', 13 - sizeof("Tester:")) << tr_sp->tester_name << '\n';

    // Add creation date
    wxDateTime tm = wxDateTime::Now();
    wxString strCreationDate = tm.FormatISODate() + " " + tm.FormatISOTime();
    strText << "Created:" << wxString(' ', 13 - sizeof("Created:")) << strCreationDate << "\n\n\n";

    // Initialize main table
    SmcTaskDef* pTask = NULL;
    wxTreeItemId item = pTreeCtrl->GetRootItem();
    while(item.IsOk())
    {
        pTask = pTreeCtrl->GetTaskDef(item);
        pTask->GetSummaryRow(arrpSarrColumns, pTreeCtrl);

        item = pTreeCtrl->GetNext(item);
    }

    // Calculate column widths
    int w = 0, nRows = 0, totalWidth = 1;
    wxArrayInt arrColWidths;
    arrColWidths.Add(0, nColumns);

    for(i = 0;   i < nColumns;   ++i)
    {
        w = 0;

        if(pTreeCtrl->IsColumnShown(i))
        {
            pSarr = (wxArrayString*)(arrpSarrColumns[i]);
                smcASSERT(pSarr);
    
            nRows = pSarr->GetCount();
                smcASSERT(nRows == ((wxArrayString*)(arrpSarrColumns[0]))->GetCount());
    
            while(nRows--)
            {
                if(w < pSarr->Item(nRows).Length())
                {
                    w = pSarr->Item(nRows).Length();
                }
            }

            totalWidth += w + 3;  // for bounding spaces and the separator
        }

        arrColWidths[i] = w;

    }

    // Output main table
    //===================

    // Create total separator
    wxString strSeparatorLine('-', totalWidth);
    const int maxLen = 70;
    strText << strSeparatorLine << "\n|";

    // Output column titles
    for(i = 0;   i < nColumns;   ++i)
    {
        w = arrColWidths[i];
        if(w > maxLen)
        {
            w = maxLen;
        }

        if(pTreeCtrl->IsColumnShown(i))
        {
            pSarr = (wxArrayString*)(arrpSarrColumns[i]);
            strCol = pSarr->Item(0);

            if(w < strCol.Length())
            {
                strCol = strCol.Left(w);
            }
            else if(w > strCol.Length())
            {
                // Make titles always left justified
                strCol += wxString(' ', w - strCol.Length());
            }

            strText << ' ' << strCol << " |";
        }
    }

    strText << "\n|";

    // Output title separator line
    for(i = 0;   i < nColumns;   ++i)
    {
        w = arrColWidths[i];
        if(w > maxLen)
        {
            w = maxLen;
        }

        if(pTreeCtrl->IsColumnShown(i))
        {
            strText << wxString('-', w + 2);

            strText << ((i < nColumns - 1)  ?  '+'  :  '|');
        }
    }

    // Output table values
    pSarr = (wxArrayString*)(arrpSarrColumns[0]);
        smcASSERT(pSarr);

    nRows = pSarr->GetCount();

    for(int row = 1;   row < nRows;   ++row)
    {
        strText << "\n|";

        for(i = 0;   i < nColumns;   ++i)
        {
            w = arrColWidths[i];
            if(w > maxLen)
            {
                w = maxLen;
            }
    
            if(pTreeCtrl->IsColumnShown(i))
            {
                pSarr = (wxArrayString*)(arrpSarrColumns[i]);
                strCol = pSarr->Item(row);
    
                if(w < strCol.Length())
                {
                    strCol = strCol.Left(w);
                }
                else if(w > strCol.Length())
                {
                    columnType = pTreeCtrl->GetColumnType(i);
    
                    if(columnType == SmcTasksSessionTreeCtrl::keTree
                       ||   columnType == SmcTasksSessionTreeCtrl::keHWtype
                       ||   columnType == SmcTasksSessionTreeCtrl::keLbdType)
                    {
                        // Left justified
                        strCol += wxString(' ', w - strCol.Length());
                    }
                    else
                    {
                        // Right justified
                        strCol = wxString(' ', w - strCol.Length()) + strCol;
                    }
                }
    
                strText << ' ' << strCol << " |";
            }
        }
    }

    // Add Finishing separator
    strText << "\n" << strSeparatorLine << "\n";

    // Cleanup
    for(i = 0;   i < nColumns;   ++i)
    {
        pSarr = (wxArrayString*)(arrpSarrColumns[i]);
            smcASSERT(pSarr);
        pSarr->Clear();
        delete pSarr;
    }
    arrpSarrColumns.Clear();

    return true;
}

size_t SmcTaskDef::AddCalInvolvedInstruments(SmcArrayInstrTypes& arrpHwTypes) const
{
    size_t i, n, nChanged = 0;

    if(IsGroup())
    {
        n = m_arrpSubTask.GetCount();
        for(i = 0;   i < n;   ++i)
        {
            nChanged += m_arrpSubTask[i]->AddCalInvolvedInstruments(arrpHwTypes);
        }
    }
    else if(Calibration == GetTaskType()   &&   IsValid()) // For valid calibration tasks only
    {
        SmcInstrType* pInstrument = NULL;
        SmcArrayInstrTypes arrpTaskHwTypes = GetHwTypes();
        size_t iTaskHwType, nTaskHwTypes = arrpTaskHwTypes.GetCount();
        n = arrpHwTypes.GetCount();

        // For each instr. type useful for this task...
        for(iTaskHwType = 0;   iTaskHwType < nTaskHwTypes;   ++iTaskHwType)
        {
                // Tasks an not have NULL as instr type, as well as not supposed to have 
                // multiple definitions of the same instrument
                wxASSERT(pInstrument != arrpTaskHwTypes[iTaskHwType]);

            pInstrument = arrpTaskHwTypes[iTaskHwType];

            // See if 'arrpHwTypes' already has it
            for(i = 0;   i < n;   ++i)
            {
                if(pInstrument == arrpHwTypes[i])
                {
                    break;
                }
            }

            // Add if not
            if(i >= n)
            {
                arrpHwTypes.Add(pInstrument);
                ++nChanged;
                // No need to do ++n here, since next instr. types of the ask are going to be different
            }
        }
    }

    return nChanged;
}


// Make all calibration subtasks to have 'bSelect' state
size_t SmcTaskDef::AdjustCalTasksSelection(const SmcArrayInstrTypes& arrpHwTypes, bool bSelect)
{
    size_t i, n, nChanged = 0;

    if(IsGroup())
    {
        SmcArrayTaskDefs arrpMandTasks;

        // For non-mandatory tasks first
        n = m_arrpSubTask.GetCount();
        for(i = 0;   i < n;   ++i)
        {
            if(m_arrpSubTask[i]->IsMandatory())
            {
                arrpMandTasks.Add(m_arrpSubTask[i]);
            }
            else
            {
                nChanged += m_arrpSubTask[i]->AdjustCalTasksSelection(arrpHwTypes, bSelect);
            }
        }

        // Then for mandatory tasks
        arrpMandTasks.Sort(CmpTaskDefByHierLvl);
        n = arrpMandTasks.GetCount();
        for(i = 0;   i < n;   ++i)
        {
                smcASSERT(arrpMandTasks[i]->IsMandatory());
            nChanged += arrpMandTasks[i]->AdjustCalTasksSelection(arrpHwTypes, bSelect);
        }
    }
    else if(Calibration == GetTaskType()   &&   IsValid()) // For valid calibration tasks only
    {
        n = arrpHwTypes.GetCount();
        for(i = 0;   i < n;   ++i)
        {
            if(WorksForInstrument(arrpHwTypes[i]))
            {
                if((bSelect   &&   wxCHK_CHECKED != GetSelectionState())
                   ||   (!bSelect   &&   wxCHK_UNCHECKED != GetSelectionState()))
                {
                    Select(bSelect, false);
                    ++nChanged;
                }

                break;
            }
        }
    }

    return nChanged;
}


bool SmcTaskDef::CheckCalTasksLoadboardsState(const SmcArrayLoadbrdTypes& arrpLoadboardsToCheck, const SmcInstrType* pInstrument) const
{
    size_t i, n, nLoadboards = arrpLoadboardsToCheck.GetCount();
    SmcLoadboardType* pLoadboard;

    if(IsGroup())
    {
        // For non-mandatory tasks first
        n = m_arrpSubTask.GetCount();
        while(n--)
        {
            if(!m_arrpSubTask[n]->CheckCalTasksLoadboardsState(arrpLoadboardsToCheck, pInstrument))
            {
                return false;
            }
        }
    }
    else if(SmcTaskDef::Calibration == GetTaskType()   &&   !IsMandatory()
            &&   (pInstrument == NULL   ||  WorksForInstrument(pInstrument)))
    {
        n = m_arrLoadboardType.GetCount();
            smcASSERT(n);

        while(n--)
        {
            pLoadboard = m_arrLoadboardType[n];
            i = nLoadboards;
            while(i--)
            {
                if(pLoadboard == arrpLoadboardsToCheck[i])
                {
                    if(pLoadboard->IsSelected())
                    {
                        return true;
                    }
                }
            }
        }

        return false;
    }

    return true;
}


size_t SmcTaskDef::GetWiseNumberOfSessionRuns() const
{
    if(IsGroup())
    {
        SmcTaskDef* pTask;
        size_t nTotalRuns = 0;
        size_t n = m_arrpSubTask.GetCount();
        while(n--)
        {
            pTask = m_arrpSubTask[n];
            if(wxCHK_UNCHECKED != pTask->GetSelectionState())
            {
                nTotalRuns += pTask->GetWiseNumberOfSessionRuns();
            }
        }

        return nTotalRuns;
    }

    
    return GetNumberOfSessionRuns(!HasAlreadyRun()   &&   !m_SessionCallResults.IsInResetState());
}


size_t SmcTaskDef::GetWiseNumberOfFaileds(const SmcInventoryEntry* pSlot, bool bPerSlot) const
{
    if(IsGroup())
    {
        SmcTaskDef* pTask;
        size_t nTotalRuns = 0;
        size_t n = m_arrpSubTask.GetCount();
        while(n--)
        {
            pTask = m_arrpSubTask[n];
            if(wxCHK_UNCHECKED != pTask->GetSelectionState())
            {
                nTotalRuns += pTask->GetWiseNumberOfFaileds(pSlot, bPerSlot);
            }
        }

        return nTotalRuns;
    }

    if(!HasAlreadyRun()   &&   !m_SessionCallResults.IsInResetState())
    {
        return GetNumberOfPdbFaileds(pSlot, bPerSlot, true);
    }

    return GetNumberOfSessionFaileds(pSlot, -1, bPerSlot);
}


time_t SmcTaskDef::GetWiseLastRunTime() const
{
    if(IsGroup())
    {
        SmcTaskDef* pTask;
        time_t tm, time = 0;
        size_t n = m_arrpSubTask.GetCount();
        while(n--)
        {
            pTask = m_arrpSubTask[n];
            if(wxCHK_UNCHECKED != pTask->GetSelectionState())
            {
                tm = pTask->GetWiseLastRunTime();
                if(time < tm)
                {
                    time = tm;
                }
            }
        }

        return time;
    }

    if(!HasAlreadyRun()   &&   !m_SessionCallResults.IsInResetState())
    {
        return GetPdbLastRunTime(true);
    }

    return GetSessionLastRunTime();
}


int SmcTaskDef::GetWiseSessionTreeImage() const
{
        smcASSERT(wxCHK_UNCHECKED != GetSelectionState());

    bool bNotRun = false;
    bool bExpCal = false;
    int img = -1;

    if(IsGroup())
    {
        SmcTaskDef* pTask;
        int status;
        size_t n = m_arrpSubTask.GetCount();
        while(n--)
        {
            pTask = m_arrpSubTask[n];

            if(wxCHK_UNCHECKED != pTask->GetSelectionState()) // i.e. if wxCHK_CHECKED or wxCHK_UNDETERMINED
            {
                status = pTask->GetWiseSessionTreeImage();
                if(status  &  IMGID_NOT_RUN)
                {
                    bNotRun = true;
                }

                if(status  &  IMGID_EXPCAL)
                {
                    bExpCal = true;
                }

                status &= (IMGID_FAILED | IMGID_ABORT | IMGID_NOT_RUN);

                SmcGuiDataManager::CombineResults(img, status);
            }
        }

        if(bExpCal)
        {
            img |= IMGID_EXPCAL;
        }
    }
    else
    {
        if(HasAlreadyRun()   ||   m_SessionCallResults.IsInResetState())
        {
            img = GetLastRunGeneralStatus();
        }
        else
        {
            img = GetGeneralPdbStatus(true, true);

            bNotRun = true;
        }

        if(IsBreakOnTaskSet())
        {
            img |= IMGID_BKPT; // == IMGID_CHK;  In Session Tree xx_CHK is taken as xx_BK_ON_TASK
        }

        if(0 == (IMGID_FAILED & img)  &&  HasExpiredCalibration(NULL, true))
        {
            img |= IMGID_EXPCAL;
        }
    }

    if(bNotRun)
    {
        img |= IMGID_NOT_RUN;  // == IMGID_CHK_SOME;  In Session Tree xx_CHK_SOME is taken as xx_NOT_RUN
    }

    return img;
}


size_t SmcGuiDataManager::GetCalInvolvedInstruments(const SmcArrayTaskDefs& arrpSelectedTasks, SmcArrayInstrTypes& arrpHwTypes) const
{
    arrpHwTypes.Empty();

    size_t n = arrpSelectedTasks.GetCount();
    for(size_t i = 0;   i < n;   ++i)
    {
        arrpSelectedTasks[i]->AddCalInvolvedInstruments(arrpHwTypes);
    }

    return arrpHwTypes.GetCount();
}


//////////////////////////////////////////////////////////////////////////////////////////////
//  SmcSessionTestResults and SmcSlotResults implementation
// 

const SmcInventoryEntry* SMC::UTILITY_FAKE_PTR = (SmcInventoryEntry*)0x0001;


#ifdef UNUSED_SMC_CODE
void SmcSlotResults::SetData(const SmcSlotResults& other)
{
    m_pSlot         = other.m_pSlot;
    m_strPassedPins = other.m_strPassedPins;
    m_strFailedPins = other.m_strFailedPins;
    m_time          = other.m_time;
}
#endif // UNUSED_SMC_CODE


int SmcSlotResults::GetGeneralResult() const
{
    if(!m_strFailedPins.IsEmpty())
        return IMGID_FAILED;

    if(!m_strPassedPins.IsEmpty())
        return IMGID_PASSED; // == IMGID_NONE

    if(m_time == 0)
        return IMGID_NOT_RUN;

    return IMGID_ABORT;
}


#ifdef UNUSED_SMC_CODE
SmcLoopResult::SmcLoopResult(const SmcArrayOfSlotResults& arrpSlotResults, int status, const timeval& duration)
    :  m_overallStatus(status)
    ,  m_timeDuration(duration)
{
    size_t nSlotResults = arrpSlotResults.GetCount();
    for(size_t i = 0;   i < nSlotResults;    ++i)
    {
        m_arrpSlotResults.Add(new SmcSlotResults( *(arrpSlotResults[i]) ));
    }
}
#endif // UNUSED_SMC_CODE


void SmcLoopResult::Clear()
{
    size_t n = m_arrpSlotResults.GetCount();
    while(n--)
    {
        delete m_arrpSlotResults[n];
    }
    m_arrpSlotResults.Clear();
    timerclear(&m_timeDuration);
    m_overallStatus = IMGID_NONE;
}


void SmcLoopResult::AddSlots(const SmcArrayOfSlotResults& arrpSlotResults, int status, const timeval& duration)
{
    size_t nSlotResults = arrpSlotResults.GetCount();
    for(size_t i = 0;   i < nSlotResults;    ++i)
    {
            smcASSERT(NULL == GetResult(arrpSlotResults[i]->GetSlot()));
        m_arrpSlotResults.Add(new SmcSlotResults( *(arrpSlotResults[i]) ));
    }

    SmcGuiDataManager::CombineResults(m_overallStatus, status);
    m_timeDuration = duration;
}


SmcSlotResults* SmcLoopResult::GetResult(const SmcInventoryEntry* pSlot) const
{
    // Check if we have results for requested slot

    SmcSlotResults* pSlotResult;
    size_t nSlot = m_arrpSlotResults.GetCount();
    while(nSlot--)
    {
        pSlotResult = m_arrpSlotResults[nSlot];
            smcASSERT(pSlotResult);
        if(pSlot == pSlotResult->GetSlot())
        {
            // Return requested results
            return pSlotResult;
        }
    }

    return NULL;
}


bool SmcLoopResult::GetGeneralResult(const SmcInventoryEntry* pSlot, int& result) const
{
    int genResult = -1;
    int res = -1;
    SmcSlotResults* pSlotResult;

    size_t nSlot = m_arrpSlotResults.GetCount();
    while(nSlot--)
    {
        pSlotResult = m_arrpSlotResults[nSlot];
            smcASSERT(pSlotResult);

        if(pSlot == pSlotResult->GetSlot())
        {
            res = pSlotResult->GetGeneralResult();
                smcASSERT(result >= 0);

            if(IMGID_FAILED == SmcGuiDataManager::CombineResults(genResult, res))
            {
                // Do not continue. If we have single fail, all combined result gets failstatus
                result = IMGID_FAILED;
            }
            else
            {
                result = genResult;
            }

            return true;
        }
    }

    return false;  // No result for requested slot found
}


int SmcLoopResult::GetGeneralResult()  const
{
#ifdef _SMC_DECIDE_OVERALL_RESULT_FROM_SLOT_RESULTS_
    int genResult = -1;
    int result = -1;
    SmcSlotResults* pSlotResult;
    size_t nSlot = m_arrpSlotResults.GetCount();
    while(nSlot--)
    {
        pSlotResult = m_arrpSlotResults[nSlot];
            smcASSERT(pSlotResult);

        result = pSlotResult->GetGeneralResult();
            smcASSERT(result >= 0);

        if(IMGID_FAILED == SmcGuiDataManager::CombineResults(genResult, result))
        {
            // Do not continue. If we have single fail, all combined result gets failstatus
            return IMGID_FAILED;
        }
    }

    return genResult;
#else
    return m_overallStatus;
#endif
}


int SmcLoopResult::GetFailedsCount(const SmcInventoryEntry* pSlot, bool bPerSlot) const
{
    int nFailCount = 0;
    SmcSlotResults* pSlotResults;

    int n = m_arrpSlotResults.GetCount();

    while(n--)
    {
        pSlotResults = m_arrpSlotResults[n];

        if(pSlot)
        {
            // Was requested for particular pSlot/loop pair (return value can be 1 or 0).
            // Find pSlot
            if(pSlot == pSlotResults->GetSlot())
            {
                if(IMGID_FAILED == pSlotResults->GetGeneralResult())
                {
                    return 1;
                }

                return 0;
            }
        }
        else if(IMGID_FAILED == pSlotResults->GetGeneralResult())
        {
            if(bPerSlot)
            {
                ++nFailCount;
            }
            else
            {
                return 1;
            }
        }
    }

        smcASSERT(pSlot == NULL); // if not then should have already returned

    return nFailCount;
}


time_t SmcLoopResult::GetLastRunTime() const
{
    time_t retValue = 0;

    SmcSlotResults* pSlotResults;

    int n = m_arrpSlotResults.GetCount();
    while(n--)
    {
        pSlotResults = m_arrpSlotResults[n];
        if(retValue < pSlotResults->GetTime())
        {
            retValue = pSlotResults->GetTime();
        }
    }

    return retValue;
}


void SmcSessionTestResults::ClearResults(bool bAll)
{
    SmcLoopResult* pLoopResult;
    size_t n, nLoop = m_arrpLoopsResults.GetCount();

    if(bAll)
    {
        m_nExecNum = 0;

        // Clear all data to zero
        while(nLoop--)
        {
            pLoopResult = m_arrpLoopsResults[nLoop];

                smcASSERT(pLoopResult);
            delete pLoopResult;
        }

        m_arrpLoopsResults.Empty();
        m_arrSlotsToFindNdx.Empty();
        m_arrSlotsFailed.Empty();

        m_nFailedLoopCount = 0;

        timerclear(&m_totalDuration);

        m_pLoadboardUsed = NULL;
    }
    else
    {
        m_nExecNum = 1;

        if(nLoop > 0)
        {
            if(nLoop > 1)
            {
                // Save last loop
                n = --nLoop;
                pLoopResult = m_arrpLoopsResults[n];

                // Remove all loops but the very last one
                while(n--)
                {
                    delete m_arrpLoopsResults[n];
                }

                // Make 'm_arrpLoopsResults' have single element
                m_arrpLoopsResults.RemoveAt(1, nLoop);
                    smcASSERT(1 == m_arrpLoopsResults.GetCount());

                // ...and put saved last loop result in it
                m_arrpLoopsResults[0] = pLoopResult;

                // Adjust total duration
                m_totalDuration = GetLastDuration();
            }
            else 
                pLoopResult = m_arrpLoopsResults[0];
            
            // Update 'm_arrSlotsFailed'
            SmcSlotResults* pSlotResults;
            m_nFailedLoopCount = 0;
            int n = m_arrSlotsToFindNdx.GetCount();
            while(n--)
            {
                pSlotResults = pLoopResult->GetResult(m_arrSlotsToFindNdx[n]);
                    smcASSERT(pSlotResults);

                if(IMGID_FAILED == pSlotResults->GetGeneralResult())
                {
                    m_arrSlotsFailed[n] = 1;
                    m_nFailedLoopCount = 1;
                }
                else
                {
                    m_arrSlotsFailed[n] = 0;
                }
            }
        }
    }
    // elsel leave 'm_totalDuration' intact

    // Always reset to zero
    m_currLoopBase = 0;      // after clera always have the only one or no loops
    m_nAbortedsCount = 0;    // do not save aborted state
}


int SmcSessionTestResults::GetSlotDataIndex(const SmcInventoryEntry* pSlot) const
{
    size_t i, nSlotsData = m_arrSlotsToFindNdx.GetCount();
    for(i = 0;   i < nSlotsData;   ++i)
    {
        if(pSlot == m_arrSlotsToFindNdx[i])
        {
            return i;
        }
    }

    return -1;
}


int SmcSessionTestResults::AddSlotDataIndex(const SmcInventoryEntry* pSlot)
{
        smcASSERT(0 > GetSlotDataIndex(pSlot));

    m_arrSlotsToFindNdx.Add((SmcInventoryEntry*)pSlot);
    m_arrSlotsFailed.Add(0);

            smcASSERT(m_arrSlotsFailed.GetCount() == m_arrSlotsToFindNdx.GetCount());

    return m_arrSlotsToFindNdx.GetCount() - 1;
}


void SmcSessionTestResults::AddResult(const SmcArrayOfSlotResults& arrpSlotResults, int status,
                                      const timeval& duration, const int realLoopNumber)
{
    ++m_nExecNum;

    m_bHasLastLoopAborted = (status == IMGID_ABORT);

    if(m_bHasLastLoopAborted)
    {
        ++m_nAbortedsCount;
    }

    // TODO: Needs to be decided wether the rest should be processed the same way or not in case of Aborted.

    int ndx;
    size_t i, nSlots = arrpSlotResults.GetCount();

    SmcSlotResults* pSlotResults;
    // First update loop-history failed info...
    bool bHasFailedSlots = false;
    for(i = 0;   i < nSlots;   ++i)
    {
        pSlotResults = arrpSlotResults[i];

        //    smcASSERT(!bStatusIsAborted  ||  0 == pSlotResults->GetTime()); // time expected 0 for aborted case

        ndx = GetSlotDataIndex(pSlotResults->GetSlot());
        if(ndx < 0)
        {
            ndx = AddSlotDataIndex(pSlotResults->GetSlot());
        }
            smcASSERT(ndx >= 0);
            smcASSERT(ndx < m_arrSlotsFailed.GetCount());

        // Update number of fails
        if(IMGID_FAILED == pSlotResults->GetGeneralResult())
        {
            ++(m_arrSlotsFailed[ndx]);

            bHasFailedSlots = true;
        }
    }

    if(bHasFailedSlots)
    {
        ++m_nFailedLoopCount;
    }

    SmcLoopResult* pLoopResult = GetLoopResult(realLoopNumber);

    if(NULL == pLoopResult)
    {
        // Add new loop
    
        // Decide the position in 'm_arrpLoopsResults' to put it
        size_t ndxLoop = m_arrpLoopsResults.GetCount();

        if(ndxLoop >= Preferences::GetMaxLoops())
        {
            // Loose the oldest result to add the new one.
                smcASSERT(ndxLoop > 0);
    
            // Copy new slot results to m_arrpLoopsResults[0] (to save on memory relocations);
            pLoopResult = m_arrpLoopsResults[0];
                smcASSERT(pLoopResult);
            pLoopResult->Clear();

            --ndxLoop;

            // Shift loop results down
            for(i = 0;   i < ndxLoop;   ++i)
            {
                m_arrpLoopsResults[i] = m_arrpLoopsResults[i + 1];
            }
    
            m_arrpLoopsResults[ndxLoop] = pLoopResult;
    
            ++m_currLoopBase;
        }
        else
        {
            pLoopResult = new SmcLoopResult();
            m_arrpLoopsResults.Add(pLoopResult);
        }
    }

        smcASSERT(pLoopResult);

    pLoopResult->AddSlots(arrpSlotResults, status, duration);

    timeval t = m_totalDuration;
    timeradd(&t, &duration, &m_totalDuration);

    m_bResetState = false;
}


SmcSlotResults* SmcSessionTestResults::GetResult(const SmcInventoryEntry* pSlot, const int realLoopNumber) const
{
    if(realLoopNumber >= (int)m_currLoopBase)
    {
        size_t ndxLoop = realLoopNumber - m_currLoopBase;
        if(ndxLoop < m_arrpLoopsResults.GetCount())
        {
            // ...then we have the results for requested loop.
            SmcLoopResult* pLoopResult = m_arrpLoopsResults[ndxLoop];
            return pLoopResult->GetResult(pSlot);
        }
    }
    else if(realLoopNumber < 0   &&   1 == m_arrpLoopsResults.GetCount()   &&   m_currLoopBase == 0)
    {
        // i.e. in case of single loop return that single result if asked for -1
        return GetResult(pSlot, 0);
    }

    return NULL;
}


int SmcSessionTestResults::GetGeneralResult(const SmcInventoryEntry* pSlot) const
{
    int n;
    int genResult = -1;
    int result = -1;

    if(pSlot)
    {
        // First check if we have fails for this slot from pre-loop-cut history
        n = GetSlotDataIndex(pSlot);

        if(n >= 0   &&   m_arrSlotsFailed[n] > 0)
        {
            return IMGID_FAILED;
        }

        // Else examine currently keeping loop data 
        SmcLoopResult* pLoopResult;
        n = m_arrpLoopsResults.GetCount(); //realLoopNumber - m_currLoopBase;
        while(n--)
        {
            pLoopResult = m_arrpLoopsResults[n];

            if(pLoopResult->GetGeneralResult(pSlot, result))
            {
                    smcASSERT(result >= 0);

                if(IMGID_FAILED == SmcGuiDataManager::CombineResults(genResult, result))
                {
                    // Do not continue. If we have single fail, all combined result gets failstatus
                    return IMGID_FAILED;
                }
            }
        }
    }
    else // return combined general result for all slots
    {
        // Here "for all slots" and "for all loops" is the same thing (=="for alll loops and slots") 
        // So return general result for all loops
        genResult = GetGeneralResult(-1);
    }

    return genResult;
}


int SmcSessionTestResults::GetGeneralResult(const int realLoopNumber) const
{
    int genResult = -1;
    int result = -1;

    if(realLoopNumber >= m_currLoopBase)
    {
        size_t ndxLoop = realLoopNumber - m_currLoopBase;
        if(ndxLoop < m_arrpLoopsResults.GetCount())
        {
            return m_arrpLoopsResults[ndxLoop]->GetGeneralResult();
        }
    }
    else if(realLoopNumber < 0)  // Get general for all loops
    {
        // First check if we have fails in the pre-loop-cut history
        if(m_nFailedLoopCount > 0)
            return IMGID_FAILED;

        // Else look among all loops
        size_t nLoops = m_currLoopBase + m_arrpLoopsResults.GetCount();
        for(size_t i = m_currLoopBase;   i < nLoops;   ++i)
        {
            // Get general result for all slots for loop i
            result = GetGeneralResult(i);
                smcASSERT(result >= 0);

            if(IMGID_FAILED == SmcGuiDataManager::CombineResults(genResult, result))
            {
                // Do not continue. If we have single fail, all combined result gets failstatus
                return IMGID_FAILED;
            }
        }

        #if 0
            // Here "for all slots" and "for all loops" is the same thing (=="for alll loops and slots") 
            // So return general result for all slots
            genResult = GetGeneralResult(NULL);
        #endif
    }

    return genResult; // Would return -1 if loop not found
}


timeval SmcSessionTestResults::GetLastDuration() const
{
    size_t nLoops = m_arrpLoopsResults.GetCount();
    if(nLoops > 0)
    {
        return m_arrpLoopsResults[--nLoops]->GetDuration();
    }

    timeval nullDuration;
    timerclear(&nullDuration);

    return nullDuration;
//    return m_totalDuration;
}


timeval SmcSessionTestResults::GetLoopDuration(const int realLoopNumber) const
{
    if(realLoopNumber < 0)
    {
        // Request for total duration
        return m_totalDuration;
    }

    if(realLoopNumber >= m_currLoopBase)
    {
        size_t ndxLoop = realLoopNumber - m_currLoopBase;
        if(ndxLoop < m_arrpLoopsResults.GetCount())
        {
            return m_arrpLoopsResults[ndxLoop]->GetDuration();
        }
    }

    // invalid loop number or requested loop info has already been discarded
    timeval nullDuration;
    timerclear(&nullDuration);

    return nullDuration;
}


size_t SmcSessionTestResults::GetAllTestedSots(SmcArraySlotEntries& arrpSlots) const
{
    SmcInventoryEntry* pSlot;
    size_t nLocalSlots = m_arrSlotsToFindNdx.GetCount();
    size_t ndxGen, nGeneralSlots = arrpSlots.GetCount();

    for(size_t ndxLoc = 0;   ndxLoc < nLocalSlots;   ++ndxLoc)
    {
        pSlot = m_arrSlotsToFindNdx[ndxLoc];

        // Slots in m_arrSlotsToFindNdx are unique. So, no need to grow nGeneralSlots.
        for(ndxGen = 0;   ndxGen < nGeneralSlots;   ++ndxGen)
        {
            if(pSlot == arrpSlots[ndxGen])
            {
                break;
            }
        }

        if(ndxGen >= nGeneralSlots)
        {
            // pSlot was not found in arrpSlots
            arrpSlots.Add(pSlot);
        }
    }

    return nLocalSlots;
}

int SmcSessionTestResults::GetFailedsCount(const SmcInventoryEntry* pSlot, const int realLoop, bool bPerSlot) const
{
    // Check if pSlot is valid
    int n = (pSlot  ?  GetSlotDataIndex(pSlot)  :  0);
    if(n < 0)
    {
        return -1; // No test results for requested slot found
    }

    if(realLoop >= 0)
    {
        if(realLoop < m_currLoopBase)
        {
            return -1; // requested loop results has been discarded
        }

        // Look for particular loop
        const int loop = realLoop - m_currLoopBase;
            smcASSERT(loop >= 0);

        if(loop >= m_arrpLoopsResults.GetCount())
        {
            // No result for requested loop
            return -1;
        }

        return m_arrpLoopsResults[loop]->GetFailedsCount(pSlot, bPerSlot);
    }
    else if(pSlot) // Fails for all loops for pSlot has requested
    {
        // Recall that we have n = GetSlotDataIndex(pSlot); at this moment
            smcASSERT(n >= 0);
            smcASSERT(n < m_arrSlotsFailed.GetCount());
        return m_arrSlotsFailed[n];
    }
    else if(bPerSlot)  // total fails has requested
    {
        int nFailCount = 0;

        n = m_arrSlotsFailed.GetCount();
        while(n--)
        {
            nFailCount += m_arrSlotsFailed[n];
        }
    
        return nFailCount; // number of slots failed during all runs
    }

    return m_nFailedLoopCount; // number of loops at least one slot has failed
}


time_t SmcSessionTestResults::GetLastRunTime() const
{
    time_t retValue = 0;

    SmcSlotResults* pSlotResults;
    SmcArrayOfSlotResults* parrpSlotResults;

    size_t n = m_arrpLoopsResults.GetCount();

    if(n > 0)
    {
        return m_arrpLoopsResults[n - 1]->GetLastRunTime();
    }

    return retValue;
}

#ifdef UNUSED_SMC_CODE
void SmcSessionTestResults::RollbackLastLoop(bool bDeleteLastLoop)
{
    int ndxLastLoop = m_arrpLoopsResults.GetCount() - 1;
    if(ndxLastLoop >= 0)
    {
        // Roll back m_nAbortedsCount
        if(m_bHasLastLoopAborted)
        {
                smcASSERT(m_nAbortedsCount > 0);
            --m_nAbortedsCount;
            m_bHasLastLoopAborted = false;
        }

        SmcLoopResult* pLoop = m_arrpLoopsResults[ndxLastLoop];

        // Roll back per-slot fail count
        SmcSlotResults* pSlotResult;
        bool bHadFailedSlots = false;
        int nSlot = m_arrSlotsToFindNdx.GetCount();

        while(nSlot--)
        {
            pSlotResult = pLoop->GetResult(m_arrSlotsToFindNdx[nSlot]);
            if(IMGID_FAILED == pSlotResult->GetGeneralResult())
            {
                    smcASSERT(m_arrSlotsFailed[nSlot] > 0);
                --m_arrSlotsFailed[nSlot];
                bHadFailedSlots = true;
            }
        }

        if(bHadFailedSlots)
        {
            --m_nFailedLoopCount;
        }

        // Roll back duration time
        timeval duration = pLoop->GetDuration();
            smcASSERT(timerisset(&duration));

        if(bDeleteLastLoop)
        {
            delete pLoop;
            m_arrpLoopsResults.RemoveAt(ndxLastLoop);
        }
    }
}
#endif // UNUSED_SMC_CODE

SmcLoopResult* SmcSessionTestResults::GetLoopResult(size_t realLoopNmb) const
{
        smcASSERT(m_currLoopBase <= realLoopNmb);

    if(m_currLoopBase <= realLoopNmb)
    {
        realLoopNmb -= m_currLoopBase;
        if(realLoopNmb < m_arrpLoopsResults.GetCount())
        {
            return m_arrpLoopsResults[realLoopNmb];
        }
    }

    return NULL;
}

//////////////////////////////////////////////////////////////////////////////////////////////
//  SmcTaskDef implementation
// 

#ifdef UNUSED_SMC_CODE
SmcTaskDef::SmcTaskDef()
    : m_pParent(NULL)
    , m_pTaskDef(NULL)
    , m_ndxUDSTaskDef(-1)
    , m_ndxFinalOrder(-1)
    , m_pAttrMask(NULL)
    , m_calPeriod(0)
    , m_bIsGroup(false)
    , m_status(0)
    , m_selected(wxCHK_UNCHECKED)
    , m_bIsInitialized(false)
    , m_bEnabled(true)
    , m_maskDisables(Fully_Enabled) // 0
{
}
#endif // UNUSED_SMC_CODE


SmcTaskDef::SmcTaskDef(UDS::UTL_UDSTaskDesc*  pTaskDef, int ndx, teTailorBoardType typeTB)
    : m_pParent(NULL)
    , m_pTaskDef(pTaskDef)
    , m_ndxUDSTaskDef(ndx)
    , m_ndxFinalOrder(-1)
    , m_pAttrMask(NULL)
    , m_calPeriod(0)
    , m_bIsGroup(false)
    , m_calExpirationHours(0)
    , m_status(0)
    , m_selected(wxCHK_UNCHECKED)
    , m_bIsInitialized(false)
    , m_bEnabled(true)
    , m_maskDisables(Fully_Enabled) // 0
    , m_bBreakOnTaskSet(false)
    , m_typeTB(typeTB)
{
    if(pTaskDef)
    {

        #ifdef _SMC_DEBUG
            if(pTaskDef)
                m_dbgOrder = pTaskDef->GetOrder();
            else
                m_dbgOrder = -1;
        #endif

        m_strExtName = pTaskDef->GetExternalName();
        m_strIntName = pTaskDef->GetInternalName();
        m_bIsGroup = pTaskDef->IsTaskGroup();
    }
}

#ifdef _DBG_VERIFY_TASK_TO_TREE_CONNECTION_SAFETY
    extern bool g_bBypassNormalCloseSequence;
#endif

SmcTaskDef::~SmcTaskDef()
{
#ifdef _DBG_VERIFY_TASK_TO_TREE_CONNECTION_SAFETY
        smcASSERT(!m_idItemCandidate.IsOk()  ||  g_bBypassNormalCloseSequence);
        smcASSERT(!m_idItemUtlCandidate.IsOk()  ||  g_bBypassNormalCloseSequence);
        smcASSERT(!m_idItem.IsOk()  ||  g_bBypassNormalCloseSequence);
#endif

    SmcGuiDataManager* pDataManager = SmcGuiDataManager::GetInstance();
    if(pDataManager)
    {
        pDataManager->InvalidateUdsTaskIndex(m_ndxUDSTaskDef);
    }

    int n = m_arrpSubTask.GetCount();
    while(n--)
        delete m_arrpSubTask[n];
    m_arrpSubTask.Clear();

    ClearPdbResults();

    free(m_pAttrMask);
}


void SmcTaskDef::AddSubTask(SmcTaskDef* pSubTask)
{
        smcASSERT(pSubTask);
    m_arrpSubTask.Add(pSubTask);
    pSubTask->m_pParent = this;
}


// ATTENTION! Shared Memory lock is implied before calling this function!
void SmcTaskDef::AdjustSubTasksOrder()
{
    m_arrpSubTask.Sort(CmpTaskDefOrder);

    size_t i, nSubTasks = m_arrpSubTask.GetCount();

    // Recursion
    for(i = 0;   i < nSubTasks;   ++i)
    {
        m_arrpSubTask[i]->AdjustSubTasksOrder();
    }
}


void SmcTaskDef::UpdateDataInTaskChoiceTree(SmcTasksChoiceTreeCtrl* pTreeCtrl, bool bUpdateChildren) const
{
    if(m_idItemCandidate.IsOk())
    {
        if(bUpdateChildren  &&  IsGroup())
        {
            size_t i, nSubTasks = m_arrpSubTask.GetCount();

            // Recursion
            for(i = 0;   i < nSubTasks;   ++i)
            {
                m_arrpSubTask[i]->UpdateDataInTaskChoiceTree(pTreeCtrl, true); // because bUpdateChildren == true
            }
        }

        // Check if status icon should be updated
        int idImage = GetGeneralPdbResult(NULL, false, true, false);
        if((IsGroup()  ||  0 == (idImage & IMGID_FAILED))
           &&  HasExpiredCalibration(NULL, true))
        {
            idImage |= IMGID_EXPCAL;
        }

            smcASSERT(idImage >= 0);
        if(idImage != pTreeCtrl->GetItemPureImage(m_idItemCandidate))
        {
            pTreeCtrl->SetItemPureImage(m_idItemCandidate, idImage);
        }

        wxString strNone("-");
        wxString str;

        // Accepted loadboard types (or loadboard used on last run)
        pTreeCtrl->SetTypeItemText(m_idItemCandidate, 
                                   SmcTasksChoiceTreeCtrl::keLbdType, 
                                   GetLoadboardsString(false, false, false)); //!bUsePdb));

        // Total number of all sub tasks:
        SmcArrayConstTaskDefs dummy;
        size_t n = GetAllLeafTasksWithSelectedInstrument(dummy);
        str = (n ? wxString::Format("%zd", n) : strNone);
        pTreeCtrl->SetTypeItemText(m_idItemCandidate, SmcTasksChoiceTreeCtrl::keTotal, str);

        // Number of times the task failed of these runs:
        n = GetNumberOfPdbFaileds(NULL, false, true);
        str = (n ? wxString::Format("%zd", n) : strNone);
        pTreeCtrl->SetTypeItemText(m_idItemCandidate, SmcTasksChoiceTreeCtrl::keFailed, str); //wxEmptyString.c_str());

        // The end_of_task time of the last run of this task
        time_t lastTime = GetPdbLastRunTime(true);
        if(lastTime == 0)
        {
            str = "-";

            pTreeCtrl->SetTypeItemText(m_idItemCandidate, SmcTasksChoiceTreeCtrl::keLastRun, str); //wxEmptyString.c_str());
        }
        else
        {
            wxDateTime tm(lastTime);
            str = tm.FormatISODate() + "   " + tm.FormatISOTime();
            pTreeCtrl->SetTypeItemText(m_idItemCandidate, SmcTasksChoiceTreeCtrl::keLastRun, str); //wxEmptyString.c_str());
        }
    }
}


bool SmcTaskDef::IsInstrumentSelected() const
{
    if(IsGroup())
    {
        // Return true if group has at least one child with Hw Type selected
        // (i.e. is supposed to appear in the task selection window)
        size_t n = m_arrpSubTask.GetCount();

        while(n--)
        {
            if(m_arrpSubTask[n]->IsInstrumentSelected())
            {
                return true;
            }
        }
    }
    else // if(IsValid())
    {
        // See if corresponding instrument is enabled (has slots selected)
        int n = m_arrTargetInstType.GetCount();
        int nN = m_arrInstrNameTag.GetCount();
        if (nN > 0 && nN != n)
        {
            while(nN--)
            {
               if ( m_arrInstrNameTag[nN]->IsSelected())
                   return true;
            }
        }
        else
        {
            while(n--)
            {
                if(m_arrTargetInstType[n]->IsSelected())
                    return true;
            }
        }
    }

    return false;
}


bool SmcTaskDef::IsLoadboardSelected() const
{
    if(IsGroup())
    {
        // Return true if group has at least one child with loadboard selected
        // (i.e. is supposed to appear in the task selection window)
        size_t n = m_arrpSubTask.GetCount();

        while(n--)
        {
            if(m_arrpSubTask[n]->IsLoadboardSelected())
            {
                return true;
            }
        }
    }
    else // if(IsValid())
    {
        // See if corresponding instrument is enabled (has slots selected)
        int n = m_arrLoadboardType.GetCount();
        while(n--)
        {
            if(m_arrLoadboardType[n]->IsSelected())
            {
                return true;
            }
        }
    }

    return false; //IsUtility();  // For utilities always return 'true'
}


bool SmcTaskDef::IsHwSelected() const
{

    if(IsInstrumentSelected())
    {
        if(IsMandatory())
        {
                smcASSERT(GetParent());
            if(GetParent()->HasNonMandatorySubTasksWithHwSelected())
            {
                return true; // regardless if loadboard is selected or not
            }
        }
        else
        {
            return IsLoadboardSelected();
        }
    }

    return false;
}


bool SmcTaskDef::WorksForInstrument(const SmcInstrType* pInstrument) const
{
        smcASSERT(!IsGroup());
    
    if(!IsGroup()  &&  IsValid())
    {
        // See if corresponding instrument is enabled (has slots selected)
        int n = m_arrTargetInstType.GetCount();
        while(n--)
        {
            if(m_arrTargetInstType[n] == pInstrument)
            {
                return true;
            }
        }
    }
    
    return false;
}


bool SmcTaskDef::WorksForLoadboard(const SmcLoadboardType* pLoadboard) const
{
    if(IsGroup())
    {
        size_t n = m_arrpSubTask.GetCount();

        while(n--)
        {
            if(m_arrpSubTask[n]->WorksForLoadboard(pLoadboard))
            {
                return true;
            }
        }
    }
    else if(IsValid())
    {
        // See if corresponding instrument is enabled (has slots selected)
        int n = m_arrLoadboardType.GetCount();
        while(n--)
        {
            if(m_arrLoadboardType[n] == pLoadboard)
            {
                return true;
            }
        }
    }
    
    return false;
}


bool SmcTaskDef::ValidForShowingInTaskChoiceTree() const
{
    if(IsValid()   &&   !IsUtility()   &&   IsHwSelected())
    {
        if(SmcTaskDef::Calibration == GetTaskType()   &&
               SmcRoleManager::getInstance().IsFeatureAllowed(eCalibrationTasks))
        {
            // Check if calibration condition is met for apprpriate instrument
            size_t n = m_arrTargetInstType.GetCount();
            while(n--)
            {
                if(!m_arrTargetInstType[n]->GetCalConditionReady())
                {
                    return false;
                }
            }
        }
        return true;
    }

    return false;
}


int SmcTaskDef::UpdateInTaskChoiceTreeCtrl(SmcTasksChoiceTreeCtrl* pTreeCtrl, SmcArrayOfTreeItemIds& arrpLeftIds)
{
    int itemsChanged = 0;

    if(IsGroup())
    {
        size_t ndxLevel = arrpLeftIds.GetCount();
        // Add new id for "left" item for subtasks
        arrpLeftIds.Add(NULL);

        SmcTaskDef* pSubTask;
        size_t ndxSubTask, nSubTasks = m_arrpSubTask.GetCount();
        
        for(ndxSubTask = 0;   ndxSubTask < nSubTasks;   ++ndxSubTask)
        {
            pSubTask = m_arrpSubTask[ndxSubTask];

            
            itemsChanged += pSubTask->UpdateInTaskChoiceTreeCtrl(pTreeCtrl, arrpLeftIds);

            if(pSubTask->m_idItemCandidate.IsOk())
            {
                arrpLeftIds[ndxLevel] = &(pSubTask->m_idItemCandidate);
            }
        }

        // Remove the group if it is empty
        if(arrpLeftIds[ndxLevel] == NULL)
        {
            DeleteFromChoiceTree(pTreeCtrl, true);
        }

        // Remove back added item from 
        arrpLeftIds.RemoveAt(ndxLevel);
    }
    else
    {
        // See if an instrument is on or off
        if(ValidForShowingInTaskChoiceTree())
        {
//                smcASSERT(IsValid());
            // Add the task to pTreeCtrl if not already in
            if(!m_idItemCandidate.IsOk())
            {
                AddToTaskChoiceTree(pTreeCtrl, arrpLeftIds);
                    smcASSERT(m_idItemCandidate.IsOk());

                if(IsMandatory())
                    pTreeCtrl->MakeItalic(m_idItemCandidate);

                ++itemsChanged;
            }
        }
        else
        {
            // Remove the task from pTreeCtrl if it is there
            if(m_idItemCandidate.IsOk())
            {
                DeleteFromChoiceTree(pTreeCtrl, true);
                    smcASSERT(!m_idItemCandidate.IsOk());

                ++itemsChanged;
            }
        }
    }

    return itemsChanged;
}


wxTreeItemId SmcTaskDef::AddToTaskChoiceTree(SmcTasksChoiceTreeCtrl* pTreeCtrl, SmcArrayOfTreeItemIds& arrpLeftIds)
{
        smcASSERT(IsValid());
    // Calculate correct member in 'arrpLeftIds':
    size_t ndx = 0;
    SmcTaskDef* pNode = m_pParent;

    while(pNode)
    {
        ++ndx;
        pNode = pNode->m_pParent;
    }
        smcASSERT(ndx < arrpLeftIds.GetCount());

    // See if this task already exist in pTreeCtrl
    if(!m_idItemCandidate.IsOk())
    {
        // If not first make sure all ancestors are added
        if(m_pParent)
        {
            m_pParent->AddToTaskChoiceTree(pTreeCtrl, arrpLeftIds);
        }

        int idImage = GetGeneralPdbResult(NULL, false, true, false); //GetGeneralPdbStatus();
        if((IsGroup()  ||  0 == (idImage & IMGID_FAILED))
           &&  HasExpiredCalibration(NULL, true))
        {
            idImage |= IMGID_EXPCAL;
        }

            smcASSERT(idImage >= 0);

        if(m_pParent == NULL)
        {
            // If root item...
            pTreeCtrl->DeleteRoot();
            m_idItemCandidate = pTreeCtrl->AddRoot("Available Tasks", idImage, idImage, 
                                                            GetSelectionState(), this);
            pTreeCtrl->InitFonts();
        }
        else
        {
            wxTreeItemId* pIdLeft = arrpLeftIds[ndx];
            if(pIdLeft == NULL)
            {
                // First item
                m_idItemCandidate = pTreeCtrl->InsertItem(m_pParent->m_idItemCandidate, 0, GetExtName(), 
                                                          idImage, idImage, GetSelectionState(), this);
            }
            else
            {
                // Insert after *pIdLeft item
                m_idItemCandidate = pTreeCtrl->InsertItem(m_pParent->m_idItemCandidate, *pIdLeft, GetExtName(), 
                                                          idImage, idImage, GetSelectionState(), this);
            }
        }

#ifdef _SMC_DEBUG
        pTreeCtrl->SetItemText(m_idItemCandidate, 1, wxString::Format("%5d - %3d", m_dbgOrder, m_ndxUDSTaskDef));
#endif

        // We set HW type value once, since it is not going to change
        pTreeCtrl->SetTypeItemText(m_idItemCandidate, SmcTasksChoiceTreeCtrl::keHWtype, GetHwTypeString());

        // Same to loadboard type
        pTreeCtrl->SetTypeItemText(m_idItemCandidate, 
                                   SmcTasksChoiceTreeCtrl::keLbdType, 
                                   GetLoadboardsString(false, false, false));

        UpdateDataInTaskChoiceTree(pTreeCtrl, false);

            smcASSERT(m_idItemCandidate.IsOk());

        if(m_pParent   &&   m_pParent->m_idItemCandidate.IsOk())
        {
            EnsureNodeCorrectExpansion(pTreeCtrl, m_pParent->m_idItemCandidate);
        }
    }

    arrpLeftIds[ndx] = &m_idItemCandidate;

    return m_idItemCandidate;
}


void SmcTaskDef::DeleteFromChoiceTree(SmcTasksChoiceTreeCtrl* pTreeCtrl, bool bSkipMandatoryCheck)
{
    if(m_idItemCandidate.IsOk())
    {
        // See if DetailedTaskShown should be adjusted
        if(pTreeCtrl->IsSelected(m_idItemCandidate))
        {
//                smcASSERT(SmcSignalManager::GetInstance());
                smcASSERT(SmcGuiDataManager::GetInstance());

            wxArrayTreeItemIds arrSelItems;
            if(2 == pTreeCtrl->GetSelections(arrSelItems))
            {
                    smcASSERT(NULL == SmcGuiDataManager::GetInstance()->GetDetailedTaskShown());
                    smcASSERT(2 == arrSelItems.GetCount());

                // Single selection is going to be left afer deletion
                wxTreeItemId idSingleSelectedTask = arrSelItems[0]; 
                if(idSingleSelectedTask == m_idItemUtlCandidate)
                {
                    idSingleSelectedTask = arrSelItems[1];
                }
                    smcASSERT(pTreeCtrl->GetTaskDef(idSingleSelectedTask));
                SmcGuiDataManager::GetInstance()->SetDetailedTaskShown(pTreeCtrl->GetTaskDef(idSingleSelectedTask), SMC::TaskSelectionTree);
            }
            else if(1 == arrSelItems.GetCount())
            {
                // This task was the only selection
                SmcGuiDataManager::GetInstance()->RemoveDetailedTaskShown(this, SMC::TaskSelectionTree);
            }

            // If tree control selection is going to contain more than 1 task after rmovig 'this'
            // leave everything as is. DetailViewTask is supposed to be NULL for multiple selection
        }

        if(m_pParent == NULL)
        {
            pTreeCtrl->DeleteRoot();
        }
        else
        {
            pTreeCtrl->Delete(m_idItemCandidate);
        }
        m_idItemCandidate = SMC::smcEmptyTreeId;

        if(!IsGroup())
            Select(false, bSkipMandatoryCheck);
    }
}


int SmcTaskDef::UpdateInUtilityChoiceTreeCtrl(SmcUtilitiesChoiceTreeCtrl* pTreeCtrl, SmcArrayOfTreeItemIds& arrpLeftIds)
{
    int itemsChanged = 0;

    if(IsGroup())
    {
        size_t ndxLevel = arrpLeftIds.GetCount();

        // Add new id for "left" item for subtasks
        arrpLeftIds.Add(NULL);

        SmcTaskDef* pSubTask;
        size_t ndxSubTask, nSubTasks = m_arrpSubTask.GetCount();
        for(ndxSubTask = 0;   ndxSubTask < nSubTasks;   ++ndxSubTask)
        {
            pSubTask = m_arrpSubTask[ndxSubTask];

            itemsChanged += pSubTask->UpdateInUtilityChoiceTreeCtrl(pTreeCtrl, arrpLeftIds);
    
            if(pSubTask->m_idItemUtlCandidate.IsOk())
            {
                arrpLeftIds[ndxLevel] = &(pSubTask->m_idItemUtlCandidate);
            }
        }

        // Remove the group if it is empty
        if(arrpLeftIds[ndxLevel] == NULL)
        {
            DeleteFromUtlChoiceTree(pTreeCtrl);
        }

        // Remove back added item from 
        arrpLeftIds.RemoveAt(ndxLevel);
    }
    else
    {
        if(IsUtility())
        {
            if(IsValid())
            {
                // Add the task to pTreeCtrl if not already in
                if(!m_idItemUtlCandidate.IsOk())
                {
                    AddToUtilityChoiceTree(pTreeCtrl, arrpLeftIds);
                        smcASSERT(m_idItemUtlCandidate.IsOk());

                    if(IsMandatory())
                        pTreeCtrl->MakeItalic(m_idItemUtlCandidate);

                    ++itemsChanged;
                }
            }
            else
            {
                // Remove the task from pTreeCtrl if it is there
                if(m_idItemUtlCandidate.IsOk())
                {
                    DeleteFromUtlChoiceTree(pTreeCtrl);
                        smcASSERT(!m_idItemUtlCandidate.IsOk());
    
                    ++itemsChanged;
                }
            }
        }
    }

    return itemsChanged;
}


wxTreeItemId SmcTaskDef::AddToUtilityChoiceTree(SmcUtilitiesChoiceTreeCtrl* pTreeCtrl, SmcArrayOfTreeItemIds& arrpLeftIds)
{
        smcASSERT(IsValid());
    // Calculate correct member in 'arrpLeftIds':
    size_t ndx = 0;
    SmcTaskDef* pNode = m_pParent;

    while(pNode)
    {
        ++ndx;
        pNode = pNode->m_pParent;
    }
        smcASSERT(ndx < arrpLeftIds.GetCount());

    // See if this task already exist in pTreeCtrl
    if(!m_idItemUtlCandidate.IsOk())
    {
        bool bNeedExpand = false;
        // If not first make sure all ancestors are added
        if(m_pParent)
        {
            bNeedExpand = !m_pParent->m_idItemUtlCandidate.IsOk();

            m_pParent->AddToUtilityChoiceTree(pTreeCtrl, arrpLeftIds);
        }

        int idImage = GetGeneralPdbResult(SMC::UTILITY_FAKE_PTR, true, false);  //GetGeneralPdbStatus();
            smcASSERT(idImage >= 0);

        if(m_pParent == NULL)
        {
            // If root item...
            pTreeCtrl->DeleteRoot();
            m_idItemUtlCandidate = pTreeCtrl->AddRoot("Available Tasks", idImage, idImage, 
                                                                    GetSelectionState(), this);
            pTreeCtrl->InitFonts();
        }
        else
        {
            wxTreeItemId* pIdLeft = arrpLeftIds[ndx];
            if(pIdLeft == NULL)
            {
                // First item
                m_idItemUtlCandidate = pTreeCtrl->InsertItem(m_pParent->m_idItemUtlCandidate, 0, GetExtName(), 
                                                             idImage, idImage, GetSelectionState(), this);
            }
            else
            {
                // Insert after *pIdLeft item
                m_idItemUtlCandidate = pTreeCtrl->InsertItem(m_pParent->m_idItemUtlCandidate, *pIdLeft, GetExtName(), 
                                                             idImage, idImage, GetSelectionState(), this);
            }
        }

#ifdef _SMC_DEBUG
        pTreeCtrl->SetItemText(m_idItemUtlCandidate, 1, wxString::Format("%5d - %3d", m_dbgOrder, m_ndxUDSTaskDef));
#endif

            smcASSERT(m_idItemUtlCandidate.IsOk());

        if(m_pParent   &&   m_pParent->m_idItemUtlCandidate.IsOk())
        {
            if(m_pParent->IsRoot())
            {
                if(bNeedExpand)
                {
                    pTreeCtrl->Expand(m_pParent->m_idItemUtlCandidate);
                }
            }
            else
            {
                EnsureNodeCorrectExpansion(pTreeCtrl, m_pParent->m_idItemUtlCandidate);
            }
        }
    }

    arrpLeftIds[ndx] = &m_idItemUtlCandidate;

    return m_idItemUtlCandidate;
}


void SmcTaskDef::DeleteFromUtlChoiceTree(SmcUtilitiesChoiceTreeCtrl* pTreeCtrl)
{
    if(m_idItemUtlCandidate.IsOk())
    {
        // See if DetailedTaskShown should be adjusted
        if(pTreeCtrl->IsSelected(m_idItem))
        {
//                smcASSERT(SmcSignalManager::GetInstance());
                smcASSERT(SmcGuiDataManager::GetInstance());

            wxArrayTreeItemIds arrSelItems;
            if(2 == pTreeCtrl->GetSelections(arrSelItems))
            {
                    smcASSERT(NULL == SmcGuiDataManager::GetInstance()->GetDetailedTaskShown());
                    smcASSERT(2 == arrSelItems.GetCount());

                // Single selection is going to be left afer deletion

                wxTreeItemId idSingleSelectedTask = arrSelItems[0]; 
                if(idSingleSelectedTask == m_idItemUtlCandidate)
                {
                    idSingleSelectedTask = arrSelItems[1];
                }
                    smcASSERT(pTreeCtrl->GetTaskDef(idSingleSelectedTask));
                SmcGuiDataManager::GetInstance()->SetDetailedTaskShown(pTreeCtrl->GetTaskDef(idSingleSelectedTask), SMC::UtilitySelectionTree);
            }
            else if(1 == arrSelItems.GetCount())
            {
                // This task was the only selection
                SmcGuiDataManager::GetInstance()->RemoveDetailedTaskShown(this, SMC::UtilitySelectionTree);
            }

            // If tree control selection is going to contain more than 1 task after rmovig 'this'
            // leave everything as is. DetailViewTask is supposed to be NULL for multiple selection
        }

        if(m_pParent == NULL)
        {
            pTreeCtrl->DeleteRoot();
        }
        else
        {
            pTreeCtrl->Delete(m_idItemUtlCandidate);
        }
        m_idItemUtlCandidate = SMC::smcEmptyTreeId;

        if(!IsGroup())
            Select(false);
    }
}


void SmcTaskDef::UpdateDataInTaskSessionTree(SmcTasksSessionTreeCtrl* pTreeCtrl, const bool* pbUsePdb) const
{
    if(m_idItem.IsOk())
    {
        wxString strNone("-");
        wxString str;

        // Accepted loadboard types (or loadboard used on last run)
        pTreeCtrl->SetTypeItemText(m_idItem, 
                                   SmcTasksSessionTreeCtrl::keLbdType, 
                                   GetLoadboardsString(true, true, true)); //!bUsePdb));

        // Total number of task's run (including loops):
        size_t n = GetWiseNumberOfSessionRuns();
        str = (n ? wxString::Format("%zd", n) : strNone);
        pTreeCtrl->SetTypeItemText(m_idItem, SmcTasksSessionTreeCtrl::keTotal, str);
    
        // Number of times the task failed of these runs:
        n = GetWiseNumberOfFaileds(NULL, false);
        str = (n ? wxString::Format("%zd", n) : strNone);
        pTreeCtrl->SetTypeItemText(m_idItem, SmcTasksSessionTreeCtrl::keFailed, str); //wxEmptyString.c_str());
    
    //        if(pTreeCtrl->IsTypeColumnShown(SmcTasksSessionTreeCtrl::keAborted))
        {
            // Number of times aborted tasks (bUsePdb or not - show the same data, since 'aborted' concept relates only to the 'current' last run)
            n = GetNumberOfSessionAborteds();
            str = (n ? wxString::Format("%zd", n) : strNone);
            pTreeCtrl->SetTypeItemText(m_idItem, SmcTasksSessionTreeCtrl::keAborted, str); //wxEmptyString.c_str());
        }

        // The end_of_task time of the last run of this task
        time_t lastTime = GetWiseLastRunTime();
        if(lastTime == 0)
        {
            pTreeCtrl->SetTypeItemText(m_idItem, SmcTasksSessionTreeCtrl::keLastRun, strNone); //wxEmptyString.c_str());
        }
        else
        {
            wxDateTime tm(lastTime);
            str = tm.FormatISODate() + "   " + tm.FormatISOTime();
            pTreeCtrl->SetTypeItemText(m_idItem, SmcTasksSessionTreeCtrl::keLastRun, str); //wxEmptyString.c_str());
        }

        // Output duration time (no dependency from bUsePdb)

        // The time it took from the task to finish during last run
        timeval tVal = GetLastDuration();
        if(timerisset(&tVal))
        {

            str = GetFormattedDuration(tVal);
        }
        else
        {
            str = strNone;
        }

        pTreeCtrl->SetTypeItemText(m_idItem, SmcTasksSessionTreeCtrl::keTime, str); //wxEmptyString.c_str());
    }
}


int SmcTaskDef::UpdateInTaskSessionTreeCtrl(SmcTasksSessionTreeCtrl* pTreeCtrl, 
                                            SmcArrayOfTreeItemIds& arrpLeftIds, 
                                            const bool bUsePdb)
{
    int itemsChanged = 0;

    if(IsGroup())
    {
        size_t ndxLevel = arrpLeftIds.GetCount();

        // Add new id for "left" item for subtasks
        arrpLeftIds.Add(NULL);

        SmcTaskDef* pSubTask;
        size_t ndxSubTask, nSubTasks = m_arrpSubTask.GetCount();
        for(ndxSubTask = 0;   ndxSubTask < nSubTasks;   ++ndxSubTask)
        {
            pSubTask = m_arrpSubTask[ndxSubTask];
            itemsChanged += pSubTask->UpdateInTaskSessionTreeCtrl(pTreeCtrl, arrpLeftIds, bUsePdb);

            if(pSubTask->m_idItem.IsOk())
            {
                arrpLeftIds[ndxLevel] = &(pSubTask->m_idItem);
            }
        }

        // Remove the group if it is empty
        if(arrpLeftIds[ndxLevel] == NULL)
        {
            DeleteFromSessionTree(pTreeCtrl);
        }

        // Remove back added item from 
        arrpLeftIds.RemoveAt(ndxLevel);
    }
    else
    {
        // See if task is selected
        if(m_selected)
        {
                smcASSERT(IsValid());

            if(!m_idItem.IsOk())
            {
                AddToTaskSessionTree(pTreeCtrl, arrpLeftIds, &bUsePdb);
                    smcASSERT(m_idItem.IsOk());

                if(IsMandatory())
                    pTreeCtrl->MakeItalic(m_idItem);

                ++itemsChanged;
            }
        }
        else
        {
            // Remove the task from pTreeCtrl if it is there
            if(m_idItem.IsOk())
            {
                DeleteFromSessionTree(pTreeCtrl);
                    smcASSERT(!m_idItem.IsOk());

                ++itemsChanged;
            }
        }
    }

    return itemsChanged;
}


wxTreeItemId SmcTaskDef::AddToTaskSessionTree(SmcTasksSessionTreeCtrl* pTreeCtrl, SmcArrayOfTreeItemIds& arrpLeftIds, const bool* pbUsePdb)
{
        smcASSERT(IsValid());

    bool bUsePdb = false;

    // Calculate correct member in 'arrpLeftIds':
    size_t ndx = 0;
    SmcTaskDef* pNode = m_pParent;
    while(pNode)
    {
        ++ndx;
        pNode = pNode->m_pParent;
    }
        smcASSERT(ndx < arrpLeftIds.GetCount());

    // See if this task already exist in pTreeCtrl
    if(!m_idItem.IsOk())
    {
        // If not first make sure all ancestors are added
        if(m_pParent)
        {
            m_pParent->AddToTaskSessionTree(pTreeCtrl, arrpLeftIds, &bUsePdb);
        }

        int idImage = GetWiseSessionTreeImage();

        if(m_pParent == NULL)
        {
            // If root item...
            pTreeCtrl->DeleteRoot();
            m_idItem = pTreeCtrl->AddRoot(g_szTasksRootName, idImage, idImage, new wxChkTreeItemData(this));

            pTreeCtrl->InitFonts();
        }
        else
        {
            wxTreeItemId* pIdLeft = arrpLeftIds[ndx];
            if(pIdLeft == NULL)
            {
                // First item
                m_idItem = pTreeCtrl->InsertItem(m_pParent->m_idItem, 0, GetExtName(), 
                                                          idImage, idImage, new wxChkTreeItemData(this));
            }
            else
            {
                // Insert after *pIdLeft item
                m_idItem = pTreeCtrl->InsertItem(m_pParent->m_idItem, *pIdLeft, GetExtName(), 
                                                          idImage, idImage, new wxChkTreeItemData(this));
            }
        }

//#ifdef _SMC_DEBUG
//        pTreeCtrl->SetItemText(m_idItem, 1, wxString::Format("%5d - %3d", m_dbgOrder, m_ndxUDSTaskDef));
//#endif
            smcASSERT(m_idItem.IsOk());

        // We set HW type value once, since it is not going to change
        pTreeCtrl->SetTypeItemText(m_idItem, SmcTasksSessionTreeCtrl::keHWtype, GetHwTypeString());

        // Update other, dynamic values
        UpdateDataInTaskSessionTree(pTreeCtrl, &bUsePdb);

        if(m_pParent   &&   m_pParent->m_idItem.IsOk())
        {
            EnsureNodeCorrectExpansion(pTreeCtrl, m_pParent->m_idItem);
        }

        if(this == SmcGuiDataManager::GetInstance()->GetDetailedTaskShown())
        {
            pTreeCtrl->SelectItem(m_idItem);
        }

    }

    arrpLeftIds[ndx] = &m_idItem;

    return m_idItem;
}


void SmcTaskDef::DeleteFromSessionTree(SmcTasksSessionTreeCtrl* pTreeCtrl)
{
    if(m_idItem.IsOk())
    {
        if(pTreeCtrl->IsSelected(m_idItem))
        {
            // If deleteing task is the selected one (Session Tree is allows single selection only)
            // Then "reset"  DetailViewTask.
                smcASSERT(SmcGuiDataManager::GetInstance());

            SmcGuiDataManager::GetInstance()->RemoveDetailedTaskShown(this, SMC::SessionTree);
        }

        if(m_pParent == NULL)
        {
            pTreeCtrl->DeleteRoot();
        }
        else
        {
            pTreeCtrl->Delete(m_idItem);
        }
        m_idItem = SMC::smcEmptyTreeId;
    }
}


// ATTENTION! Shared Memory lock is implied before calling this function!
bool SmcTaskDef::InitAttributes()
{
        smcASSERT(m_pAttrMask == NULL);
    if(m_pAttrMask)
    {
       free(m_pAttrMask);
       m_pAttrMask = NULL;
    }

    bool bResult = true;
    SmcGuiDataManager* pDataManager = SmcGuiDataManager::GetInstance();
        smcASSERT(pDataManager);
    size_t nMaskSize = pDataManager->GetAttributeMaskSize();
    if(nMaskSize)
    {
        m_pAttrMask = (unsigned int*)malloc(nMaskSize * sizeof(int));
        memset(m_pAttrMask, 0, nMaskSize * sizeof(int));

        if(m_pTaskDef)
        {
            wxArrayString sarrAttr;
            int ndxAttr;
            unsigned int attMask;

            const char* szAttributes = m_pTaskDef->GetAttributes();
            size_t n = ::ResolveCommaSeparatedStrings(szAttributes, sarrAttr);
                smcASSERT(n == sarrAttr.GetCount());
            while(n--)
            {
                // Internal service tasks are not supposed to have been loaded at all 
                // and not supposed to be called for InitAttributes(). 
                    smcASSERT(0 != sarrAttr[n].CmpNoCase(gs_szInternalService));

                ndxAttr = pDataManager->GetAttributeIndex(sarrAttr[n]);
                    smcASSERT(ndxAttr >= 0);
                attMask = 1 << (ndxAttr % (8 * sizeof(int)));
                m_pAttrMask[ndxAttr / (8 * sizeof(int))]  |=  attMask;
            }

            #ifdef SMC_SIMULATE_ATTRIBUTES
                // Simulate attributes for debug purposes while we have real examples
                if(!IsGroup()   &&   (m_pAttrMask[0] == 0   ||   strstr(m_pTaskDef->GetInternalName(), "HSIO")))
                {
                    // First clear any Cal, Vrf, Chk, Utl attributes if any was present
                    m_pAttrMask[0] &= ~(SMC::keMaskAttr_TypeMask); 

                    wxString strSimulatedAttributes;
                    const char* szInternalName = m_pTaskDef->GetInternalName();
                    if(strstr(szInternalName, "HSIO"))
                    {
                        // Declare Utility attribute for any DPS16 tasks
                        strSimulatedAttributes = gs_szUtility;
                    }
                    else if(strstr(szInternalName, "Calibration"))
                    {
                        strSimulatedAttributes = gs_szCalibration;
                    }
                    else if(strstr(szInternalName, "Verification"))
                    {
                        strSimulatedAttributes = gs_szVerification;
                    }
                    else if(strstr(szInternalName, "Checker"))
                    {
                        strSimulatedAttributes = gs_szChecker;
                    }
                    // (NOT QUITE TRUE! ->) Note: Some atsks (like SDU) will still have none of these attributes.
                    // Will be used to debug processing "missing mandatory attributes" tasks.
    
                    // Declare "Mandatory" every first, last and middle task in a group (if large enough)
                    // (Well, actually correct order calculation has not been done at this point yet.
                    // So, the tasks may appear in different order in the GUI.
                        smcASSERT(m_pParent);
                    n = m_pParent->m_arrpSubTask.GetCount();
                    if(n >= 5) 
                    {
                        if(this == m_pParent->m_arrpSubTask[0]
                           ||  this == m_pParent->m_arrpSubTask[n/2]
                           ||  this == m_pParent->m_arrpSubTask[n-1])
                        {
                            strSimulatedAttributes += ",";
                            strSimulatedAttributes += gs_szMandatory;
                        }
                    }
    
                    // Populate simulated attributes
                    n = ::ResolveCommaSeparatedStrings(strSimulatedAttributes.c_str(), sarrAttr);
                        smcASSERT(n == sarrAttr.GetCount());
                    while(n--)
                    {
                        ndxAttr = pDataManager->GetAttributeIndex(sarrAttr[n]);
                            smcASSERT(ndxAttr >= 0);
                        attMask = 1 << (ndxAttr % (8 * sizeof(int)));
                        m_pAttrMask[ndxAttr / (8 * sizeof(int))]  |=  attMask;
                    }
                }
                else if(!IsGroup()  &&  m_pAttrMask[0]  &&  0 == strstr(m_pTaskDef->GetInternalName(), "HSIO"))
                {
                    // Declare "Mandatory" every first, last and middle task in a group (if large enough)
                    // (Well, actually correct order calculation has not been done at this point yet.
                    // So, the tasks may appear in different order in the GUI.
                        smcASSERT(m_pParent);
                    n = m_pParent->m_arrpSubTask.GetCount();
                    if(n >= 5) 
                    {
                        if(this == m_pParent->m_arrpSubTask[0]
                           ||  this == m_pParent->m_arrpSubTask[n/2]
                           ||  this == m_pParent->m_arrpSubTask[n-1])
                        {
                            m_pAttrMask[0] |= SMC::keMaskAttr_Mandatory;
                        }
                    }

                }
            #endif
        }

        size_t i;

        #if 0
        // Different behavior has been decided. Conditional inherritance is implemented
        // during XML parsing. So, just take attributes from task's attribute string.
        // Keep this code just for case if this is reconsidered
         
            // Inherit paren'ts attributes
            if(m_pParent)
            {
                for(i = 0;   i < nMaskSize;   ++i)
                {
                    m_pAttrMask[i]  |=  m_pParent->m_pAttrMask[i];
                }
            }
        #endif

        ApplyAttributeExceptionsRule(m_pAttrMask);

        // Update dummyAutoAttrPresenceIndicator
        pDataManager->AdjustTotalAttrPresenceIndicator(*m_pAttrMask);

        // Continue down by hierarchy
        if(IsGroup())
        {
            size_t nSubTasks = m_arrpSubTask.GetCount();
            for(i = 0;   i < nSubTasks;   ++i)
            {
                if(!m_arrpSubTask[i]->InitAttributes())
                {
                    // Remove failed task
                    delete m_arrpSubTask[i];
                    m_arrpSubTask.RemoveAt(i--);
                    --nSubTasks;
                }
            }

            bResult = (nSubTasks > 0); // return false if all sub-tasks failed 
        }
        else
        {
            bResult =  (0 <= CheckMandatoryAttributes());

            // Check for combination "TOOL" + "UTILITY", which is illegal (see SPR 143852)
            const int badCombination =  (SMC::keMaskAttr_Utility  |  SMC::keMaskAttr_Tool);
            if(((*m_pAttrMask)   &   badCombination) == badCombination)
            {
                wxString str = wxString::Format("Error: Warning: Combination of \"%s\" and \"%s\" attributes are not allowed.",
                                                gs_szTool, gs_szUtility);
                SmcReportManager::GetInstance()->AddTaskReport(this, str.c_str());

                bResult = false;
            }
        }
    }

    return bResult;
}


// After initializing 'm_pAttrMask' apply different 'exception' (attributes inter-influence) 
// rule for 'standard' attributes, which SMC internally recognises and processes.
// Ideally it would be great to avoid any exceptions, which makes the code (and behaviour)
// complex, hard to understand and error prone.
// Returns true 'm_pAttrMask' was modified.
bool SmcTaskDef::ApplyAttributeExceptionsRule(unsigned int* pAttrMask)
{
    bool bAttributeMaskHasChanged = false;
    // Make "Tool" attribute override "Utility" - just clear "Utility" if we have "Tool".
    // SPR 143852
    // As a result of discussions it was decided to disallow "Utility" and "Tools" combination.
    // However leave this function as a place for exceptonal processing if needed.

    /* Example code:

    if(!IsGroup())
    {
        if((*pAttrMask  &  SMC::keMaskAttr_Tool)
           &&   (*pAttrMask  &  SMC::keMaskAttr_Utility))
        {
            *pAttrMask &= ~SMC::keMaskAttr_Utility;
            bAttributeMaskHasChanged = true;
        }
    }
    */

    return bAttributeMaskHasChanged;
}


bool SmcTaskDef::InitCalibrationInfo() //wxString& strErr, unsigned int nIndents)
{
    wxString strLocalErr;
    if(IsGroup())
    {
        size_t nFailed = 0;

        size_t nSubTasks = m_arrpSubTask.GetCount();
        for(size_t i = 0;   i < nSubTasks;   ++i)
        {
            if(!m_arrpSubTask[i]->InitCalibrationInfo()) //strLocalErr, nIndents + 1))
            {
                ++nFailed;
            }
        }

        if(nFailed == 0)
        {
            // All subtasks were ok
            return true;
        }
    }
    else
    {
        if(Calibration != GetTaskType())
        {
            // Nothing to check for non-calibration tasks
            return true;
        }
        else
        {
            int calInterval = 0;
            if(m_pTaskDef   &&   m_pTaskDef->GetTaskParameter("CalInterval", calInterval)   &&   calInterval > 0)
            {
                m_calExpirationHours = (unsigned int)calInterval;
                return true;
            }
        }

        SmcReportManager* pErrReportManager = SmcReportManager::GetInstance();
            smcASSERT(pErrReportManager);
        // TODO: Find the proper tag and the hint about it to the warning
        pErrReportManager->AddTaskReport(this, "Warning: no calibration expiration time span defined");
    }

    return false;
}


void SmcTaskDef::InitInstruments(const SmcArrayInstrTypes& arrpInstruments, const SmcArrayInstrTypes& arrpInstrNameTag)
{
    m_arrTargetInstType.Empty();

    size_t i, nInstr = arrpInstruments.GetCount();
    for(i = 0;   i < nInstr;   ++i)
    {
        m_arrTargetInstType.Add(arrpInstruments[i]);
    }
    
    m_arrInstrNameTag.Empty();

    nInstr = arrpInstrNameTag.GetCount();
    for(i = 0;   i < nInstr;   ++i)
    {
        m_arrInstrNameTag.Add(arrpInstrNameTag[i]);
    }

}


void SmcTaskDef::InitLoadboards()
{
    m_arrLoadboardType.Empty();

    if(IsGroup())
    {
        size_t nSubTasks = m_arrpSubTask.GetCount();
        for(size_t i = 0;   i < nSubTasks;   ++i)
        {
            m_arrpSubTask[i]->InitLoadboards();
        }
    }
    else
    {
            smcASSERT(m_pTaskDef);

        SmcGuiDataManager* pDataMan = SmcGuiDataManager::GetInstance();
            smcASSERT(pDataMan);

        // Extract a list of loadboards into 'm_arrLoadboardType'
        const char* szLoadboards = m_pTaskDef->GetLoadboards();

        SmcLoadboardType* pLoadboard; 
        if(szLoadboards == NULL   ||   *szLoadboards == '\0')
        {
            // No or empty loadboard string means loadboard "Optional"
            pLoadboard = pDataMan->GetLoadboard((const char*)NULL);
            m_arrLoadboardType.Add(pLoadboard);
        }
        else if(IsMandatory())
        {
            // Error. It was decided in discuttions that Mandatory tasks should not be loadboard dependent
            // Set "optional" loadboard
            pLoadboard = pDataMan->GetLoadboard((const char*)NULL);
            m_arrLoadboardType.Add(pLoadboard);
        }
        else
        {
            wxArrayString sarrLoadboards;
            size_t i, nLoadboards = ::ResolveCommaSeparatedStrings(szLoadboards, sarrLoadboards);
                smcASSERT(nLoadboards == sarrLoadboards.GetCount());

            for(i = 0;   i < nLoadboards;   ++i)
            {
                pLoadboard = pDataMan->GetLoadboard(sarrLoadboards[i].c_str());
                // Temporarilly replace this assert to if() untill 124414 is resolved.
                //    smcASSERT(pLoadboard);
                if(pLoadboard)
                {
                    m_arrLoadboardType.Add(pLoadboard);
                }
            }
        }

        #if 1
            // If ever conditions change so that smcASSERT(pLoadboard); should be changed with 'if' 
            // this block should be enabled
            if(0 == m_arrLoadboardType.GetCount())
            {
                // If no loadboard was identified for the task set it to "optional" loadboard
                pLoadboard = pDataMan->GetLoadboard((const char*)NULL);
                m_arrLoadboardType.Add(pLoadboard);
            }
        #else
            smcASSERT(0 < m_arrLoadboardType.GetCount());
        #endif

        // Init proper instruments that they have a task with given loadboard 
        SmcArrayInstrTypes arrpTaskHwTypes = GetHwTypes();
        size_t i, nLoadboards = m_arrLoadboardType.GetCount();
        size_t j, n = arrpTaskHwTypes.GetCount();
        SmcInstrType* pInstrument;

        for(j = 0;   j < n;   ++j)
        {
            pInstrument = arrpTaskHwTypes[j];
                smcASSERT(pInstrument);
            for(i = 0;   i < nLoadboards;   ++i)
            {
                pLoadboard = m_arrLoadboardType[i];
                pInstrument->AddLoadboard(pLoadboard);
            }
        }
    }
}


void SmcTaskDef::GetMaxNumberOfSubTasks(int& maxSubTasks) const
{
    int n = m_arrpSubTask.GetCount();

    if(n > maxSubTasks)
        maxSubTasks = n;

    while(n--)
    {
        m_arrpSubTask[n]->GetMaxNumberOfSubTasks(maxSubTasks);
    }
}


size_t SmcTaskDef::GetHierarchyLevel() const
{
    size_t level = 0;
    SmcTaskDef* pTask = GetParent();
    while(pTask)
    {
        ++level;
        pTask = pTask->GetParent();
    }

    return level;
}


void SmcTaskDef::GetRidOfEmptySubGroups()
{
    size_t n = m_arrpSubTask.GetCount();

    SmcTaskDef* pTaskDef;
    while(n--)
    {
        pTaskDef = m_arrpSubTask[n];
        if(pTaskDef->IsGroup())
        {
            pTaskDef->GetRidOfEmptySubGroups();
            if(0 == pTaskDef->m_arrpSubTask.GetCount())
            {
                delete pTaskDef;
                m_arrpSubTask.RemoveAt(n);
            }
        }
    }
}


void SmcTaskDef::InitFinalOrderIndexes(SmcTaskDef** pTaskBuffer)
{
    static int index = 0;

    if(IsRoot())
    {
        index = 0;
    }

    m_ndxFinalOrder = index++;
    *(pTaskBuffer + m_ndxFinalOrder) = this;

    size_t n = m_arrpSubTask.GetCount();
    for(size_t i = 0;   i < n;   ++i)
    {
        m_arrpSubTask[i]->InitFinalOrderIndexes(pTaskBuffer);
    }
}


int SmcTaskDef::GetSelectionState() const
{
    if(IsGroup())
    {
        bool bAllSelected = true;
        bool bNoneSelected = true;
        size_t n = m_arrpSubTask.GetCount();
        while(n--  &&  (bAllSelected  ||  bNoneSelected))
        {
            switch(m_arrpSubTask[n]->GetSelectionState())
            {
                case wxCHK_UNCHECKED:   bAllSelected = false;
                                        break;
                case wxCHK_CHECKED:     bNoneSelected = false;
                                            smcASSERT(m_arrpSubTask[n]->IsValid());
                                        break;
                default:  // == wxCHK_UNDETERMINED
                                        return wxCHK_UNDETERMINED;
            }
        }

        if(bAllSelected)
        {
            if(bNoneSelected)
            {
                // Can happen only if group is empty. In theory we do not expect to have 
                // an empty group but who knows... So, just handle this case.
                return wxCHK_UNCHECKED;
            }

            return wxCHK_CHECKED;
        }
        if(bNoneSelected)
            return wxCHK_UNCHECKED;

        return wxCHK_UNDETERMINED;
    }

    return m_selected;
}


void SmcTaskDef::SelectUnconditional(bool bSelect)
{
        smcASSERT(IsValid()  ||  !bSelect);

    if(IsGroup())
    {
        size_t n = m_arrpSubTask.GetCount();
        while(n--)
        {
            m_arrpSubTask[n]->SelectUnconditional(bSelect);
        }
    }
    else // not group
    {
        int selecionState = (bSelect   ?   wxCHK_CHECKED   :   wxCHK_UNCHECKED);

        if(selecionState != m_selected)
        {
            // Update selection state
            m_selected = selecionState;

            // Clear enabled "break on task" flag when task is unselected
            if(selecionState == wxCHK_UNCHECKED   &&   IsBreakOnTaskSet())
            {
                SetBreakOnTask(false);
            }

            // Send appropriate signal
                smcASSERT(SmcSignalManager::GetInstance());
            SmcSignalManager::GetInstance()->SetTaskSelectionChanged(this, bSelect);

            // Reset last general status of just selected task
            if(bSelect  &&  !HasAlreadyRun())
                SetLastRunGeneralStatus(IMGID_NOT_RUN);

            // Reset session task results whenever task selection state chages
            // no matter selected or unselected
            ResetTestResults(false, false);
        }
    }
}


bool SmcTaskDef::Select(bool bSelect, bool bForseMandatoryToo)
{
        smcASSERT(IsValid()  ||  !bSelect);

    if(!IsGroup())
    {
            smcASSERT(m_pParent);

        int selecionState = (bSelect   ?   wxCHK_CHECKED   :   wxCHK_UNCHECKED);

        if(selecionState != m_selected)
        {
            if(!NoMandatoryRestriction()   &&   !bForseMandatoryToo)
            {   
                // Do nothing if clicked on mandatory task while not in EngDev role 
                // and not commanded to force the selection
                return false;
            }

            // Update selection state
            m_selected = selecionState;

            if(selecionState == wxCHK_UNCHECKED)
            {
                if(IsBreakOnTaskSet())
                {
                    // Clear enabled "break on task" flag when task is unselected
                    SetBreakOnTask(false);
                }
            }
            else
            {
                // If task is being selected...
                    smcASSERT(bSelect);

                // ...make sure all mandatory tasks are selected
                if(IsMandatory())
                {
                        // NoMandatoryRestriction() above would not pass only for roles which allow direct selection
                        smcASSERT(SmcRoleManager::getInstance().IsFeatureAllowed(eAllowMandTasksDirectSelect));

                    // Provide selection of mandatory tasks of only upper levels
                    // (parent group with this task selected is counted as non-mandatory
                    // child for its parent)
                    // This way we allow selecting only single mandatory task in a group
                    // without adding others from the same group
                        smcASSERT(GetParent());
                    if(GetParent()->GetParent())
                    {
                        GetParent()->GetParent()->UpdateMandatoryTasksSelection();
                    }
                }
                else
                {
                    // Provide selection of all upper level mandatory tasks as well 
                    // as members of the group containing 'this' task
                    UpdateMandatoryTasksSelection();
                }
            }

            // Send appropriate signal
                smcASSERT(SmcSignalManager::GetInstance());
            SmcSignalManager::GetInstance()->SetTaskSelectionChanged(this, bSelect);

            // Reset last general status of just selected task
            if(bSelect  &&  !HasAlreadyRun())
                SetLastRunGeneralStatus(IMGID_NOT_RUN);

            // Reset session task results whenever task selection state chages
            // no matter selected or unselected
            ResetTestResults(false, false);

            // If non-mandatory task is being unselected automatically unselect all mandatory
            // tasks if no other non-mandatory tasks left selected in the group
            // Note that when unselecting mandatory task we don't want unselect 
            // other mandatory tasks of the same group unless 'this' was the last selected
            // 
            if(!bSelect   &&                                                    // if unselecting
                  (!IsMandatory()                                               // non-mandatory
                   ||   wxCHK_UNCHECKED == GetParent()->GetSelectionState()))   // or last mandatory
            {
                    smcASSERT(GetParent());
                GetParent()->UnselectMandatoryTasksIfNoOthersSelected();
            }

            return true;
        }
    }
    else  // i.e. for groups
    {
        SmcTaskDef* pTask;
        size_t n = m_arrpSubTask.GetCount();

        if(!bSelect)
        {
            // When unselecting we don't care if task IsValid() or not

            // Unselect all non-mandatory first
            while(n--)
            {
                pTask = m_arrpSubTask[n];
                if(!pTask->IsMandatory())
                {
                    pTask->SelectUnconditional(false);
                }
            }

            // then mandatory tasks
            n = m_arrpSubTask.GetCount();
            while(n--)
            {
                pTask = m_arrpSubTask[n];
                if(pTask->IsMandatory())
                {
                    pTask->SelectUnconditional(false);
                }
            }

            if(GetParent())
            {
                GetParent()->UpdateMandatoryTasksSelection();
            }
        }
        else // i.e. 'bSelect' is 'true'
        {
            while(n--)
            {
                pTask = m_arrpSubTask[n];
                if(pTask->IsValid())
                {
                    pTask->Select(true, bForseMandatoryToo);
                }
            }
        }
    }

    return true;
}


bool SmcTaskDef::SelectSeparate(bool bSelect, bool bUtilities, bool bForseMandatoryToo)
{
    if(IsGroup())
    {
        SmcTaskDef* pTask;
        size_t n = m_arrpSubTask.GetCount();

        if(bUtilities)
        {
            while(n--)
            {
                pTask = m_arrpSubTask[n];

                pTask->SelectSeparate(bSelect, bUtilities, bForseMandatoryToo);
            }
        }
        else
        {
            // Removing all tasks sequensially may block unselecting mandatory tasks while
            // others are still selected. Selection of first mandatory task while no 
            // non-mandatories are still selected may block its selection to.
            // To handle this we'll handle first all non-mandatory tasks
            while(n--)
            {
                pTask = m_arrpSubTask[n];
                if(!pTask->IsMandatory())
                {
                    pTask->SelectSeparate(bSelect, false, bForseMandatoryToo);
                }
            }

            // then mandatory tasks.
            n = m_arrpSubTask.GetCount();
            while(n--)
            {
                pTask = m_arrpSubTask[n];
                if(pTask->IsMandatory())
                {
                        smcASSERT(!pTask->IsGroup());
                    pTask->SelectSeparate(bSelect, false, bForseMandatoryToo);
                }
            }
        }
    }
    else if(IsValid()
            &&  ((bUtilities  &&  IsUtility())
                 ||  (!bUtilities   
                      &&  !IsUtility()   
                      &&  (!bSelect   ||   IsHwSelected()))) )  // for non-utility tasks select only if slot/loadboard is selected
    {
        Select(bSelect, bForseMandatoryToo);
    }

    return true;
}


bool SmcTaskDef::UnselectMandatoryTasksIfNoOthersSelected()
{
    if(IsGroup()   &&   !HasNonMandatorySubTasksChecked())
    {
        // Unselect all mandatory tasks
        SmcTaskDef* pTask;
        size_t n = m_arrpSubTask.GetCount();

        while(n--)
        {
            pTask = m_arrpSubTask[n];
            if(pTask->IsMandatory())
            {
                pTask->SelectUnconditional(false);
            }
        }
    }

    if(GetParent())
    {
        GetParent()->UnselectMandatoryTasksIfNoOthersSelected();
    }

    return true;
}


void SmcTaskDef::UpdateMandatoryTasksSelection()  //bool bAllowSelectionOfOnlyMandTasks)
{
        wxASSERT(IsValid());

    SmcArrayTaskDefs arrpMandTasks;

    size_t i, n = 0;

    // If 'this' task or one of tasks contined in the same group (alwo down by hierarchy) is selected...
    if(wxCHK_UNCHECKED != GetSelectionState()  // <- for speed
       ||   (GetParent()   &&   wxCHK_UNCHECKED != GetParent()->GetSelectionState()))
    {
        // Forse selection of all mandatory tasks
        n = GetMandatoriesForTask(arrpMandTasks, 0);

        for(i = 0;   i < n;   ++i)
        {
            arrpMandTasks[i]->SelectUnconditional(true);
        }

    }
    else if(GetParent())
    {
        // Parent group containing 'this' task has no selected sub-tasks down by hierarchy

        // Unselect all mandatory tasks of parent group
        n = GetParent()->GetLocalMandatoryTasks(arrpMandTasks);

        for(i = 0;   i < n;   ++i)
        {
            arrpMandTasks[i]->SelectUnconditional(false);
        }
    }

    // Go up by hierarchy
    if(GetParent())
    {
        GetParent()->UpdateMandatoryTasksSelection();
    }
}


bool SmcTaskDef::IsUtility() const
{
        smcASSERT(m_pAttrMask);  // Is not supposed to be called before initialization

    return (!IsGroup()    &&    0 != (m_pAttrMask[0]  &  SMC::keMaskAttr_Utility));
}


bool SmcTaskDef::IsMandatory() const
{
        smcASSERT(m_pAttrMask);  // Is not supposed to be called before initialization

    return (!IsGroup()    &&    0 != (m_pAttrMask[0]  &  SMC::keMaskAttr_Mandatory));
}


SmcTaskDef::teTaskType SmcTaskDef::GetTaskType() const
{
    if(IsGroup()   ||   m_pAttrMask == NULL)
        return SmcTaskDef::NotSet;

    switch(m_pAttrMask[0]  &  SMC::keMaskAttr_TypeMask)
    {
        case SMC::keMaskAttr_Calibration:    return SmcTaskDef::Calibration;
        case SMC::keMaskAttr_Verification:   return SmcTaskDef::Verification;
        case SMC::keMaskAttr_Checker:        return SmcTaskDef::Checker;
        case SMC::keMaskAttr_Utility:        return SmcTaskDef::Utility;
        default: ;
            // All types are mutually exclusive. Wrong XML entries should be processed before this point
            smcASSERT(0 == (m_pAttrMask[0]  &  SMC::keMaskAttr_TypeMask));
    }

    return SmcTaskDef::NotSet;
}


const char* SmcTaskDef::GetTaskTypeStr() const
{
    switch(GetTaskType())
    {
        case SmcTaskDef::Calibration:    return gs_szCalibration;
        case SmcTaskDef::Verification:   return gs_szVerification;
        case SmcTaskDef::Checker:        return gs_szChecker;
        case SmcTaskDef::Utility:        return gs_szUtility;
        default: ;
    }

    return "<unknown>";
}


// For group-type SmcTaskDef retuns the combination bit mask of SMC::tePredefAttr values describing contents for the group
// For non group SmcTaskDef returns the sigle SMC::tePredefAttr bit corresponding the type of the task
unsigned int SmcTaskDef::GetGroupTypeByContents(bool bSelectedTasksOnly) const
{
    unsigned int maskToReturn = 0;

    if(IsGroup())
    {
        size_t i, n = m_arrpSubTask.GetCount();
        for(i = 0;   i < n;   ++i)
        {
            maskToReturn |= m_arrpSubTask[i]->GetGroupTypeByContents(bSelectedTasksOnly);
        }
    }
    else if(IsValid()  &&  (!bSelectedTasksOnly  ||  wxCHK_CHECKED == GetSelectionState()))
    {
        maskToReturn = (m_pAttrMask  &&  (*m_pAttrMask  &  SMC::keMaskAttr_AllPredefined));
    }

    return maskToReturn;
}


// Returns true if permissions allows user selecting/deselecting this task (or group) to/from task session
bool SmcTaskDef::IsManualSelectionAllowed(bool bUnselection) const
{
    // Decide if "Remove" item should be enabled
    bool bAllowed = true;

    // If utilities' selection modification disallowed
    if(!SmcRoleManager::getInstance().IsFeatureAllowed(eUtilitySelectModif))
    {
        if(IsGroup())
        {
            // disable if group contains (selected if 'bUnselection' is true) utility task
            bAllowed = (0 == (SMC::keMaskAttr_Utility & GetGroupTypeByContents(bUnselection)));
        }
        else
        {
            // disable if pTask is utility task
            bAllowed = !IsUtility();
        }
    }

    // If still allowed...
    if(bAllowed)
    {
        // if non-utility task modifications disallowed
        if(!SmcRoleManager::getInstance().IsFeatureAllowed(eTaskSelectModif))
        {
            if(IsGroup())
            {
                // enable only if group consists from solely utility-type tasks
                bAllowed = (SMC::keMaskAttr_Utility == GetGroupTypeByContents(bUnselection));
            }
            else
            {
                // enable only if pTask is utility
                bAllowed = IsUtility();
            }
        }
        else
        {
            bAllowed = NoMandatoryRestriction();
        }
    }

    return bAllowed;
}


// Version for selected sub-tasks
// If selection contains mandatory tasks then returns true if the selection contains also 
// all tasks of corresponding groups.
bool SmcTaskDef::IsManualSelectionAllowed(const SmcArrayConstTaskDefs& arrpTasks, bool bUnselection)
{
    bool bAllowUtlSelect = SmcRoleManager::getInstance().IsFeatureAllowed(eUtilitySelectModif);
    bool bAllowNonUtilSelect = SmcRoleManager::getInstance().IsFeatureAllowed(eTaskSelectModif);

    int n = 0;
    size_t i, nTasksInSelection = arrpTasks.GetCount();

    SmcArrayConstTaskDefs arrpGroupsToCheck;
    const SmcTaskDef* pTask;

    for(i = 0;   i < nTasksInSelection;   ++i)
    {
        pTask = arrpTasks[i];

            smcASSERT(pTask->IsValid()); // Task filtering is supposed to be done outside of this function

        if(pTask->IsGroup())
        {
            if(!bAllowUtlSelect   &&   0 != (SMC::keMaskAttr_Utility  &  pTask->GetGroupTypeByContents(bUnselection)))
            {
                // Selection contains group which contains utility tasks
                return false; 
            }

            if(!bAllowNonUtilSelect   &&   SMC::keMaskAttr_Utility != pTask->GetGroupTypeByContents(bUnselection))
            {
                // Selection contains group which contains non-utility tasks
                return false;
            }

            // esle group is OK to be selected manually, since selecting/unslecting whole group
            // is not restricted for mandatory tasks
        }
        else
        {
            if(!bAllowUtlSelect   &&   pTask->IsUtility())
            {
                return false;
            }

            if(!bAllowNonUtilSelect   &&   !pTask->IsUtility())
            {
                return false;
            }

            if(pTask->IsMandatory() && !SmcRoleManager::getInstance().IsFeatureAllowed(eAllowMandTasksDirectSelect) )
            {
                // Add its parent to 'arrpGroupsToCheck' if not there yet
                pTask = pTask->GetParent();
                    smcASSERT(pTask);

                n = arrpGroupsToCheck.GetCount();
                while(n--)
                {
                    if(pTask == arrpGroupsToCheck[n])
                    {
                        break;
                    }
                }

                if(n < 0)
                {
                    // 'pTask' was not found in 'arrpGroupsToCheck'
                    arrpGroupsToCheck.Add(pTask);
                }
            }
        }
    }


    if(!bUnselection)
    {
        // Revise this if we have call of this function with bUnselection = false.
        // (Currently we have none)
        return true; 
    }


    // Now let's see if we have task groups (whose mandatory sub-task(s) are included in 
    // requested array) to check
    const SmcTaskDef* pGroup;
    size_t nGroups = arrpGroupsToCheck.GetCount();
    while(nGroups--)
    {
        pGroup = arrpGroupsToCheck[nGroups];
            smcASSERT(pGroup  &&  pGroup->IsGroup());

        i = pGroup->m_arrpSubTask.GetCount();
            smcASSERT(i > 0);
        while(i--)
        {
            // For each valid non-mandatory sub-task/sub_group in pGroup check if it is included in selection
            pTask = pGroup->m_arrpSubTask[i];

            if(pTask->IsValid()   &&   wxCHK_CHECKED == pTask->GetSelectionState())         
            {
                // If unselection is asked check only selected tasks
                if(pTask->IsGroup())
                {
                    if(!pTask->AllSelectedNonMandSubTasksAreIncluded(arrpTasks))
                    {
                        return false;
                    }
                }
                else if(!pTask->IsMandatory())
                {
                    n = nTasksInSelection;
                    while(n--)
                    {
                        if(pTask == arrpTasks[n])
                        {
                            break;
                        }
                    }

                    if(n < 0   &&   bUnselection)
                    {
                        // sub-task/sub-group not included in selection
                        return false;
                    }
                }
            }
        }
    }

    return true;  // Manual selection/unselection of selected 'arrpTasks' set of tasks is allowed
}


bool SmcTaskDef::AllSelectedNonMandSubTasksAreIncluded(const SmcArrayConstTaskDefs& arrpTasksToLookAmong) const
{
        smcASSERT(IsGroup());

    SmcTaskDef* pTask;
    int n, i, nTasks = arrpTasksToLookAmong.GetCount();

    n = m_arrpSubTask.GetCount();
        smcASSERT(n > 0);
    while(n--)
    {
        // For each valid non-mandatory sub-task/sub_group in pGroup check if it is included in selection
        pTask = m_arrpSubTask[n];
        if(pTask->IsGroup()   &&   !pTask->AllSelectedNonMandSubTasksAreIncluded(arrpTasksToLookAmong))
        {
            return false;
        }
        else if(pTask->IsValid()   &&   !pTask->IsMandatory()   &&   wxCHK_CHECKED == pTask->GetSelectionState())
        {
            i = nTasks;
            while(i--)
            {
                if(pTask == arrpTasksToLookAmong[i])
                {
                    break;
                }
            }

            if(n < 0)
            {
                // sub-task/sub-group not included in selection
                return false;
            }
        }
    }

    return true;
}


bool SmcTaskDef::HasValidNonMandatorySubTasks() const
{
    if(!IsGroup())
    {
        return false;
    }

    SmcTaskDef* pTask;
    size_t n = m_arrpSubTask.GetCount();
    while(n--)
    {
        pTask = m_arrpSubTask[n];
        if(!pTask->IsMandatory()  &&  pTask->IsValid())
        {
            return true;
        }
    }

    return false;
}


bool SmcTaskDef::HasNonMandatorySubTasksChecked() const
{
    if(!IsGroup())
    {
        return false;
    }

    SmcTaskDef* pTask;
    size_t n = m_arrpSubTask.GetCount();
    while(n--)
    {
        pTask = m_arrpSubTask[n];

        // This checks if there are selections in sub-groups too
        if(pTask->IsValid()  &&  !pTask->IsMandatory()  &&  wxCHK_UNCHECKED != pTask->GetSelectionState())
        {
            // Note that 'true' is returned also in the case if child group has 
            // only mandatory task(s) checked. Sub-group is considered to be NON-MANDATORY 
            // sub-task even if it has only mandatory task(s) checked.
            return true;
        }
    }

    return false;
}


bool SmcTaskDef::HasNonMandatorySubTasksWithHwSelected() const
{
    if(!IsGroup())
    {
        return (!IsMandatory()   &&   IsHwSelected());
    }

    SmcTaskDef* pTask;
    size_t n = m_arrpSubTask.GetCount();
    while(n--)
    {
        pTask = m_arrpSubTask[n];

        // This checks if there are selections in sub-groups too
        if(pTask->IsValid()  
           &&  !pTask->IsMandatory()  
           &&  pTask->HasNonMandatorySubTasksWithHwSelected())
        {
            // Note that 'true' is returned also in the case if child group has 
            // only mandatory task(s) checked. Sub-group is considered to be NON-MANDATORY 
            // sub-task even if it has only mandatory task(s) checked.
            return true;
        }
    }

    return false;
}


// Previous condition was - in Engdev role, allow selection/unselection of mandatory tasks only 
// if there is no non-mandatory task selected in the same group
// New condition (SPR 160931) - in Engdev role, unconditional allow of selection/unselection of mandatory tasks  
bool SmcTaskDef::NoMandatoryRestriction() const
{
    if(IsMandatory())
    {
            smcASSERT(!IsGroup());
            smcASSERT(m_pParent);
        return (SmcRoleManager::getInstance().IsFeatureAllowed(eAllowMandTasksDirectSelect));
    }

    return true;
}


#ifdef UNUSED_SMC_CODE
bool SmcTaskDef::HasAttribute(const char* szAttributteName) const
{
        smcASSERT(SmcGuiDataManager::GetInstance());
    return HasAttribute(SmcGuiDataManager::GetInstance()->GetAttributeIndex(szAttributteName));
}
#endif // UNUSED_SMC_CODE


#ifdef UNUSED_SMC_CODE
bool SmcTaskDef::HasAttribute(const int ndx) const
{
    if(ndx >= 0   &&   m_pAttrMask)
    {
            smcASSERT(SmcGuiDataManager::GetInstance());
        // Change the fallowing assert to "if" later if find necessary
            smcASSERT(ndx < 8 * sizeof(int) * SmcGuiDataManager::GetInstance()->GetAttributeMaskSize());

        return ( 0 !=  m_pAttrMask[ndx / (8 * sizeof(int))]  &  (0x0001 << (ndx % (8 * sizeof(int)))) );
    }

    return false;
}
#endif // UNUSED_SMC_CODE


SmcTaskDef* SmcTaskDef::GetFirstSelectedExecTask()
{
    SmcTaskDef* pFirstTask = NULL;

    if(IsGroup())
    {
        size_t nSubTasks = m_arrpSubTask.GetCount();

        for(size_t i = 0;     pFirstTask == NULL && i < nSubTasks;   ++i)
        {
            pFirstTask = m_arrpSubTask[i]->GetFirstSelectedExecTask();
        }
    }
    else if(m_selected == wxCHK_CHECKED)
    {
            smcASSERT(IsValid());
        pFirstTask = this;
    }

    return pFirstTask;
}


SmcTaskDef* SmcTaskDef::GetLastSelectedExecTask()
{
    SmcTaskDef* pLastTask = NULL;

    if(IsGroup())
    {
        size_t nSubTasks = m_arrpSubTask.GetCount();

        while(pLastTask == NULL && nSubTasks--)
        {
            pLastTask = m_arrpSubTask[nSubTasks]->GetLastSelectedExecTask();
        }
    }
    else if(m_selected == wxCHK_CHECKED)
    {
            smcASSERT(IsValid());
        pLastTask = this;
    }

    return pLastTask;
}


size_t SmcTaskDef::GetSelectedTasksIndexes(wxArrayInt& arrNdxSelecteds) const
{
    if(IsGroup())
    {
        size_t nSubTasks = m_arrpSubTask.GetCount();
        for(size_t i = 0;   i < nSubTasks;   ++i)
        {
            m_arrpSubTask[i]->GetSelectedTasksIndexes(arrNdxSelecteds);
        }
    }
    else if(m_selected == wxCHK_CHECKED)
    {
            smcASSERT(IsValid());
        arrNdxSelecteds.Add(m_ndxUDSTaskDef);
    }

    return arrNdxSelecteds.GetCount();
}


size_t SmcTaskDef::GetSelectedTasksNotInitialized(wxArrayInt& arrNdxSelecteds) const
{
    if(IsGroup())
    {
        size_t nSubTasks = m_arrpSubTask.GetCount();
        for(size_t i = 0;   i < nSubTasks;   ++i)
        {
            m_arrpSubTask[i]->GetSelectedTasksNotInitialized(arrNdxSelecteds);
        }
    }
    else if(m_selected == wxCHK_CHECKED   &&   !IsInitialized())
    {
        arrNdxSelecteds.Add(m_ndxUDSTaskDef);
    }

    return arrNdxSelecteds.GetCount();
}


// Checks for presence of one (and only one) of mandatory task type attributes
// (calibration, verification, checker or utility)
int SmcTaskDef::CheckMandatoryAttributes() const // wxString& strErr, unsigned int nIndents) const
{
    int errorCode = 0;  // 0 - ok, 1 - warning, -1 - error
    wxString strLocalErr;
    if(IsGroup())
    {
        size_t nPassed = 0;
        int errorsCount = 0;
        int status;

        size_t nSubTasks = m_arrpSubTask.GetCount();
        for(size_t i = 0;   i < nSubTasks;   ++i)
        {
            status = m_arrpSubTask[i]->CheckMandatoryAttributes(); // strLocalErr, nIndents + 1);
            if(status == 0)
            {
                ++nPassed;
            }
            else if(status < 0)
            {
                ++errorsCount;
            }
        }

        if(nPassed == nSubTasks)
        {
            // Every subtask was ok
            return 0;  //  == success
        }

        errorCode = (errorsCount > 0   ?   -1 : 1);
    }
    else
    {
        SmcReportManager* pErrReportManager = SmcReportManager::GetInstance();
            smcASSERT(pErrReportManager);

        // Check for peresence of mandatory attributes: Calibration, Verify, Check or Utility
        // For each end-leaf task one and the only one of these mandatory attributes should be present.
        const char* pAttrFound = NULL;
        static const char* pszAttrNames[4] = { gs_szCalibration, gs_szVerification, gs_szChecker, gs_szUtility };

        for(size_t i = 0;   i < 4;   ++i)
        {
            if(*m_pAttrMask  &  (SMC::keMaskAttr_Calibration << i))
            {
                if(pAttrFound)
                {
                    // there is another attribute already found. Save the previous one in strLocalErr
                    strLocalErr += pAttrFound;
                    strLocalErr += ", ";
                }
                pAttrFound = pszAttrNames[i];
            }
        }

        if(pAttrFound)
        {
            if(!strLocalErr.IsEmpty())
            {
                // More than one of above mentioned attributes were set
                strLocalErr = "Error: type attribute ambiguity detected: " + strLocalErr + pAttrFound;

                pErrReportManager->AddTaskReport(this, strLocalErr.c_str());

                errorCode = -1; // == error
            }
        }
        else
        {
                smcASSERT(strLocalErr.IsEmpty());
            // None of the attributes were set
            strLocalErr << "Warning: no " << gs_szCalibration << " " << gs_szVerification;
            strLocalErr << " " << gs_szChecker << " or " << gs_szUtility << " atttibute found";

            pErrReportManager->AddTaskReport(this, strLocalErr.c_str());

            if(errorCode == 0)
                errorCode = 1; // == warning (with lesser priority than 'error')
        }


        // SPR 141172:  Do not warn about "Mandatory" combined with
        // Engineering, Factory, Characterization or Tool.  These are valid use
        // cases.

        if(strLocalErr.IsEmpty())
        {
            return 0;  //  == success
        }
    }

        smcASSERT(!strLocalErr.IsEmpty());

    return errorCode;
}


size_t SmcTaskDef::SaveSetupList(UDS::UTL_UDSGlobalTaskList* pGlobalTaskList) const
{
        smcASSERT(pGlobalTaskList);

    if(IsGroup())
    {
        size_t nCount = 0;
        size_t i, n = m_arrpSubTask.GetCount();
        for(i = 0;   i < n;  ++i)
        {
            nCount += m_arrpSubTask[i]->SaveSetupList(pGlobalTaskList);
        }

        return nCount;
    }

    if(wxCHK_CHECKED == GetSelectionState() && !IsUtility())
    {
            smcASSERT(IsValid());
        // Add to task setup list
            smcASSERT(!m_strIntName.IsEmpty());
        #ifdef smcGUI_USE_ENABLE_vs_UTL_UDSTaskSetup_obj
                smcASSERT(m_ndxUDSTaskDef >= 0);
                smcASSERT(pGlobalTaskList->GetTaskDesc(m_ndxUDSTaskDef));

            pGlobalTaskList->GetTaskDesc(m_ndxUDSTaskDef)->EnableTask();
        #else
            pGlobalTaskList->AddSetupTask(m_strIntName.c_str(), true);
        #endif // smcGUI_USE_ENABLE_vs_UTL_UDSTaskSetup_obj

        return 1;
    }

    return 0;
}


bool SmcTaskDef::IsValid(wxString* pStrReasonIfNot) const
{
    if(IsGroup())
    {
        // Return false only if ALL children are invalid (disabled)
        size_t n = m_arrpSubTask.GetCount();
        while(n--)
        {
            if(m_arrpSubTask[n]->IsValid())
            {
                return true;
            }
        }

        return false;
    }

    // Process mandatory tasks specially
    if(IsMandatory())
    {
        // See if all non-mandatory tasks in this group are disabled
        SmcTaskDef* pTask;
            smcASSERT(m_pParent);
        size_t n = m_pParent->m_arrpSubTask.GetCount();
        while(n--)
        {
            pTask = m_pParent->m_arrpSubTask[n];
            if(!pTask->IsMandatory()  &&  pTask->IsValid())
            {
                // return 'true' if any of non-mandatory task from this group is valid
                return true;
            }
        }

#if 0   // Allow existing only enabled mandatory tasks
        // If all non-mandatory tasks from this group are disabled, disable mandatory tasks as well
        if(pStrReasonIfNot)
        {
            *pStrReasonIfNot = "No non-mandatorty task of the ";
            if(m_pParent)
            {
                *pStrReasonIfNot << m_pParent->GetIntName() << ' ';
            }
            *pStrReasonIfNot << "group is enabled.";
            return false;
        }
#endif
    }

    // For other tasks:
    if(pStrReasonIfNot   &&   m_maskDisables != Fully_Enabled)
    {
        pStrReasonIfNot->Empty();
        if((m_maskDisables & UDS_Task_Disabled) != 0)
        {
            *pStrReasonIfNot = "Disabled in the global task list";
        }

        if((m_maskDisables & Filtered_By_Attr) != 0)
        {
            if(!pStrReasonIfNot->IsEmpty())
            {
                *pStrReasonIfNot << ", ";
            }
            *pStrReasonIfNot << "Didn't pass current global attribute filter";
        }

        if((m_maskDisables & Hidden_For_Role) != 0)
        {
            if(!pStrReasonIfNot->IsEmpty())
            {
                *pStrReasonIfNot << ", ";
            }

            if(!SmcRoleManager::getInstance().IsFeatureAllowed(eSelectByAttribute)
               &&   IsUtility())
            {
                *pStrReasonIfNot << "Utilities can not run together with CCV tasks for PM users";
            }
            else
            {
                *pStrReasonIfNot << "Is not allowed for current role";
            }
        }
        else if((m_maskDisables & Factory_Mode_Hide) != 0)
        {
            if(!pStrReasonIfNot->IsEmpty())
            {
                *pStrReasonIfNot << ", ";
            }
            *pStrReasonIfNot << "Allowed only in Factory Mode";
        }
        else if((m_maskDisables & Charact_Mode_Hide) != 0)
        {
            if(!pStrReasonIfNot->IsEmpty())
            {
                *pStrReasonIfNot << ", ";
            }
            *pStrReasonIfNot << "Allowed only in Characterization Mode";
        }
        else if((m_maskDisables & Tools_Mode_Hide) != 0)
        {
            if(!pStrReasonIfNot->IsEmpty())
            {
                *pStrReasonIfNot << ", ";
            }

            if(*m_pAttrMask   &   SMC::keMaskAttr_Tool)
            {
                *pStrReasonIfNot << "Tool-type tasks are not alowed if \"Tools\" mode is not set";
            }
            else
            {
                *pStrReasonIfNot << "Only Tool-type tasks are alowed if \"Tools\" mode is set";
            }
        }
    }
    
    return (m_maskDisables == Fully_Enabled); // i.e. == 0
}


void SmcTaskDef::SetDisableState(SmcTaskDef::teMaskDisableTypes maskStateType, bool bDisable)
{
    if(!IsGroup()  &&  maskStateType)
    {
        // Allow disabling of mandatory-type tasks only if they are disabled in shmem's global task list
//        if(IsMandatory()   &&   maskStateType != UDS_Task_Disabled)
//        {
//            return;
//        }

        if(bDisable)
        {
            m_maskDisables |= maskStateType;
        }
        else
        {
            m_maskDisables &= ~maskStateType;
        }

        if(m_maskDisables   &&   wxCHK_CHECKED == GetSelectionState())
        {
            Select(false);
        }
    }
}


// Valid for groups only.
// Return values
// 0 - not set
// positive - number of leaf sub-tasks with break enabled (in case when all sub-tasks have break set)
// negative - number of leaf sub-tasks with break enabled (when NOT ALL syb-tasks have enabled)
int SmcTaskDef::GetNumberOfSubTasksWithBreakEnabled(bool bSelectedTasksOnly) const
{
        smcASSERT(IsValid()   &&   (!bSelectedTasksOnly   ||   IsSelected()));

    if(IsGroup())
    {
        SmcTaskDef* pTask;
        int counter = 0;
        int nBreaks;
        bool bAllSet = true;
        size_t n = m_arrpSubTask.GetCount();
        for(size_t i = 0;   i < n;   ++i)
        {
            pTask = m_arrpSubTask[i];
            if(pTask->IsValid()   &&   (!bSelectedTasksOnly   ||   pTask->IsSelected()))
            {
                nBreaks = pTask->GetNumberOfSubTasksWithBreakEnabled(bSelectedTasksOnly);
                if(nBreaks <= 0)
                {
                    bAllSet = false;
                    nBreaks = -nBreaks;
                }
    
                    smcASSERT(nBreaks >= 0);
    
                counter += nBreaks;
            }
        }

        return (bAllSet  ?  counter : -counter);
    }

    // For leaf tasks
    return (m_bBreakOnTaskSet  ?  1 : 0);
}


bool SmcTaskDef::IsBreakOnTaskSet() const
{
#if 0  // do not take this info from ShMem each time. Just look at local var 'm_bBreakOnTaskSet'
    if(!IsGroup())
    {
        if(m_pTaskDef)
        {
            // Semafor is already locked, m_pTaskDef is a valid pointer.
            return m_pTaskDef->IsBreakpointEnable();
        }

        // Get a new valid UDS::UTL_UDSTaskDesc pointer
        SharedMemory::lock shmLock;

        UDS::UTL_UDSGlobalTaskList* globalTaskList = EV_CURTP->GetUDSGlobalTaskList();
        if(globalTaskList)
        {
            UDS::UTL_UDSTaskDesc* pUdsTask = globalTaskList->GetTaskDesc(m_ndxUDSTaskDef);
                smcASSERT(pUdsTask);
            if(pUdsTask)
            {
                return pUdsTask->IsBreakpointEnable();
            }
        }
    }
#endif
        smcASSERT(!(  IsGroup()    &&    m_bBreakOnTaskSet  )); // No bp enable for groups
    if(IsGroup())
    {
        size_t n = m_arrpSubTask.GetCount();
        while(n--)
        {
            if(m_arrpSubTask[n]->IsBreakOnTaskSet())
            {
                return true;
            }
        }

        return false;
    }

    // For leaf tasks...
    return m_bBreakOnTaskSet;
}


void SmcTaskDef::SetBreakOnTask(bool bOn, bool bSelectedTasksOnly)
{
    if(IsGroup())
    {
        SmcTaskDef* pTask;
        size_t n = m_arrpSubTask.GetCount();
        for(size_t i = 0;   i < n;    ++i)
        {
            pTask = m_arrpSubTask[i];
            if(pTask->IsValid()   &&   (!bSelectedTasksOnly   ||   pTask->IsSelected()))
            {
                pTask->SetBreakOnTask(bOn, bSelectedTasksOnly);
            }
        }

        return;
    }

    if((bOn  &&  m_bBreakOnTaskSet)   ||   !(bOn  ||  m_bBreakOnTaskSet))
    {
        // i.e. bOn == m_bBreakOnTaskSet. No change required
        return;
    }

    std::unique_ptr<SharedMemory::lock> pSemLock;
    UDS::UTL_UDSTaskDesc* pUdsTask = NULL;

    if(m_pTaskDef)
    {
        // Semafor is already locked, m_pTaskDef is a valid pointer.
        pUdsTask = m_pTaskDef;
    }
    else
    {
        // Get a new valid UDS::UTL_UDSTaskDesc pointer
        pSemLock.reset(new SharedMemory::lock);
        UDS::UTL_UDSGlobalTaskList* globalTaskList = EV_CURTP->GetUDSGlobalTaskList();
        if(globalTaskList)
        {
            pUdsTask = globalTaskList->GetTaskDesc(m_ndxUDSTaskDef);
        }
    }

        smcASSERT(pUdsTask);

    if(pUdsTask)
    {
            // Check that pUdsTask->IsBreakpointEnable() and m_bBreakOnTaskSet have the same state
            smcASSERT((pUdsTask->IsBreakpointEnable()   &&   m_bBreakOnTaskSet)
                      ||    !(pUdsTask->IsBreakpointEnable()   ||   m_bBreakOnTaskSet));

        if(bOn)
        {
            pUdsTask->EnableBreakpoint();
        }
        else
        {
            pUdsTask->DisableBreakpoint();
        }

        m_bBreakOnTaskSet = bOn;
    }
}


void SmcTaskDef::EndOfShmemReady()
{
    m_pTaskDef = NULL;

    if(IsGroup())
    {
        size_t n = m_arrpSubTask.GetCount();
        while(n--)
        {
            m_arrpSubTask[n]->EndOfShmemReady();
        }
    }
}


size_t SmcTaskDef::GetAllLeafTasksWithSelectedInstrument(SmcArrayConstTaskDefs& arrpTasks) const
{
    size_t nTasks = 0;
    if(IsGroup())
    {
        size_t i, nSubTasks = m_arrpSubTask.GetCount();
        for(i = 0;   i < nSubTasks;   ++i)
        {
            nTasks += m_arrpSubTask[i]->GetAllLeafTasksWithSelectedInstrument(arrpTasks);
        }
    }
    else if(IsValid()  &&  !IsUtility()  &&  IsHwSelected())
    {
        arrpTasks.Add(this);
        nTasks = 1;
    }

    return nTasks;
}


size_t SmcTaskDef::GetAllLeafTasks(SmcArrayConstTaskDefs& arrpTasks, bool bCheckValidity) const
{
    size_t nTasks = 0;
    if(IsGroup())
    {
        size_t i, nSubTasks = m_arrpSubTask.GetCount();
        for(i = 0;   i < nSubTasks;   ++i)
        {
            nTasks += m_arrpSubTask[i]->GetAllLeafTasks(arrpTasks, bCheckValidity);
        }
    }
    else if(!bCheckValidity  ||  IsValid())
    {
        arrpTasks.Add(this);
        nTasks = 1;
    }

    return nTasks;
}


size_t SmcTaskDef::GetAllLeafTasksNdxs(wxArrayInt& arrTasksNdxs, bool bCheckValidity) const
{
    size_t nTasks = 0;
    if(IsGroup())
    {
        size_t i, nSubTasks = m_arrpSubTask.GetCount();
        for(i = 0;   i < nSubTasks;   ++i)
        {
            nTasks += m_arrpSubTask[i]->GetAllLeafTasksNdxs(arrTasksNdxs, bCheckValidity);
        }
    }
    else if(!bCheckValidity  ||  IsValid())
    {
        arrTasksNdxs.Add(m_ndxUDSTaskDef);
        nTasks = 1;
    }

    return nTasks;
}


void SmcTaskDef::SetLastRunGeneralStatus(int status)
{
    m_status = status;
}


int SmcTaskDef::GetLastRunGeneralStatus() const
{
    if(IsGroup())
    {
        SmcTaskDef* pTask;
        int overallStatus = 0;
        size_t n = m_arrpSubTask.GetCount();
        while(n--)
        {
            pTask = m_arrpSubTask[n];
            if(pTask->IsSelected())
            {
                SmcGuiDataManager::CombineResults(overallStatus, pTask->GetLastRunGeneralStatus());
            }
        }

        return overallStatus;
    }

    return (IsValid()  ?  m_status : 0);
}


int SmcTaskDef::GetGeneralPdbStatus(bool bOnlySelectedSlots, bool bOnlySelectedTasks) const
{
    return GetGeneralPdbResult(NULL, true, bOnlySelectedSlots, bOnlySelectedTasks);
}


size_t SmcTaskDef::CollectHwTypes(SmcArrayInstrTypes& arrHwTypes) const
{
    int i, n;

    if(IsGroup())
    {
        n = m_arrpSubTask.GetCount();
        for(i = 0;   i < n;  ++i)
        {
            m_arrpSubTask[i]->CollectHwTypes(arrHwTypes);
        }
    }
    else
    {
        n = arrHwTypes.GetCount();

        SmcInstrType* pInstrument;
        bool instrType = true;
        int nT = m_arrTargetInstType.GetCount();
        int nN = m_arrInstrNameTag.GetCount();
        if (nN > 0 && nN != nT)
        {
            instrType = false;
            nT = nN;
            
        }
        for(int j = 0;   j < nT;   ++j)
        {
            if (instrType)
                pInstrument = m_arrTargetInstType[j];
            else
                pInstrument = m_arrInstrNameTag[j];

            // Add 'pInstrument' to 'arrHwTypes' if not already there
            i = n;
            while(i--)
            {
                if(pInstrument == arrHwTypes[i])
                {
                    break;
                }
            }

            if(i < 0)
            {
                arrHwTypes.Add(pInstrument);
            }
        }
    }

    return arrHwTypes.GetCount();
}


size_t SmcTaskDef::GetSelectedSlots(SmcArraySlotEntries& arrpSlots) const
{
    size_t n = GetAllSlots(arrpSlots);

        smcASSERT(n == arrpSlots.GetCount()  
                  ||  0 == (*m_pAttrMask & (SMC::keMaskAttr_Calibration | SMC::keMaskAttr_Verification | SMC::keMaskAttr_Checker)));

    while(n--)
    {
            smcASSERT(arrpSlots[n]);

        if(wxCHK_CHECKED != arrpSlots[n]->GetCheckState())
        {
            arrpSlots.RemoveAt(n);
        }
    }

    return arrpSlots.GetCount();
}


size_t SmcTaskDef::GetAllSlots(SmcArraySlotEntries& arrpSlots) const
{
    return SmcGuiDataManager::GetInstance()->GetAllSlots(m_arrTargetInstType, arrpSlots);

    #if 0
        arrpSlots.Empty();
        
        SmcArrayInstrTypes arrpInstrumentTypes;
        
        if(CollectHwTypes(arrpInstrumentTypes))
        {
                smcASSERT(SmcGuiDataManager::GetInstance());
            size_t n = SmcGuiDataManager::GetInstance()->GetAllSlots(arrpInstrumentTypes, arrpSlots);
                smcASSERT(n == arrpSlots.GetCount());
        }
        
        return arrpSlots.GetCount();
    #endif
}


const char* SmcTaskDef::GetHwTypeString() const
{
    static wxString str;

    str.Empty();

    if(IsRoot())
    {
        return str.c_str();
    }

    SmcArrayInstrTypes arrHwTypes;
    CollectHwTypes(arrHwTypes);

    size_t n = arrHwTypes.GetCount();

    if(n > 0)
    {
        str = arrHwTypes[0]->GetNiceName();
    }

    for(size_t i = 1;   i < n;   ++i)
    {
        str << "," << arrHwTypes[i]->GetNiceName();
    }

    return str.c_str();
}


const char* SmcTaskDef::GetSelectedSlotsString() const
{
    static wxString str;

    str.Empty();

    SmcArraySlotEntries arrpSlots;
    size_t n = GetSelectedSlots(arrpSlots);

    if(n > 0)
    {
        str = wxString::Format("S%d", arrpSlots[0]->GetSlot());
    }

    for(size_t i = 1;   i < n;   ++i)
    {
        str << ", S" << arrpSlots[i]->GetSlot();
    }

    return str.c_str();
}


size_t SmcTaskDef::CollectLoadboardTypes(SmcArrayLoadbrdTypes& arrLoadboards, bool bLastUsedOnly, 
                                         bool bOfSelectedTasksOnly, bool bOnlySelectedLoadboards) const
{
    int i, n;
    SmcLoadboardType* pLoadboard;

    if(IsGroup())
    {
        n = m_arrpSubTask.GetCount();
        for(i = 0;   i < n;  ++i)
        {
            m_arrpSubTask[i]->CollectLoadboardTypes(arrLoadboards, bLastUsedOnly, 
                                                    bOfSelectedTasksOnly, bOnlySelectedLoadboards);
        }
    }
    else if(IsValid()   &&   IsInstrumentSelected()
            &&  (!bOfSelectedTasksOnly  ||  wxCHK_CHECKED == GetSelectionState()))
    {
        n = arrLoadboards.GetCount();

        if(bLastUsedOnly)
        {
            pLoadboard = (SmcLoadboardType*)GetLastLoadboardUsed();
            if(pLoadboard)
            {
                while(n--)
                {
                    if(pLoadboard == arrLoadboards[n])
                    {
                        break;
                    }
                }

                if(n < 0)
                {
                    arrLoadboards.Add(pLoadboard);
                }

                return arrLoadboards.GetCount();
            }

            #if 0  //excluded as requested by SPR 141096
            else if(HasDataResetState())
            {
                return arrLoadboards.GetCount();
            }
            #endif
        }
//        else
        {
            size_t j, nLocalLoadboardTypes = m_arrLoadboardType.GetCount();
            for(j = 0;   j < nLocalLoadboardTypes;   ++j)
            {
                pLoadboard = m_arrLoadboardType[j];

                if(!bOnlySelectedLoadboards   ||   pLoadboard->IsSelected())
                {
                    // Add 'pLoadboard' to 'arrLoadboards' if not already there
                    i = n;
                    while(i--)
                    {
                        if(pLoadboard == arrLoadboards[i])
                        {
                            break;
                        }
                    }
        
                    if(i < 0)
                    {
                        arrLoadboards.Add(pLoadboard);
                    }
                }
            }
        }
    }

    return arrLoadboards.GetCount();
}


const char* SmcTaskDef::GetLoadboardsString(bool bFromSession, bool bOfSelectedTasksOnly, 
                                            bool bOnlySelectedLoadboards) const
{
    static wxString str;

    str.Empty();

    if(IsRoot())
    {
        return str.c_str();
    }

    if(bFromSession)
    {
        // Return the loadboard used during the last run
        const SmcLoadboardType* pLoadboard = NULL;

        if(!bOfSelectedTasksOnly  ||  wxCHK_CHECKED == GetSelectionState())
        {
            pLoadboard = GetLastLoadboardUsed();
        }

        if(pLoadboard)
        {
            str = pLoadboard->GetNiceName();
            // Return an empty string instead of loadboard "optional"
            if(0 == str.CmpNoCase(SmcLoadboard::m_szLbOptional))
            {
                str.Empty();
            }

            return str;
        }
    }

    SmcArrayLoadbrdTypes arrpLoadboards;
    CollectLoadboardTypes(arrpLoadboards, bFromSession, bOfSelectedTasksOnly, bOnlySelectedLoadboards);

    size_t i, n = arrpLoadboards.GetCount();

        smcASSERT(SmcGuiDataManager::GetInstance());

    // Sort loadboards for groups
    if(IsGroup())
    {
        arrpLoadboards.Sort(CmpLoadboards);
    }

    if(n > 0)
    {
        str = arrpLoadboards[0]->GetNiceName();
        // Return an empty string instead of loadboard "optional"
        if(0 == str.CmpNoCase(SmcLoadboard::m_szLbOptional))
        {
            str.Empty();
        }
    }

    for(size_t i = 1;   i < n;   ++i)
    {
        if(!str.IsEmpty())
        {
            str << ",";
        }
        str << arrpLoadboards[i]->GetNiceName();
    }

    return str.c_str();
}


void SmcTaskDef::ResetTestResults(bool bAll, bool bStrongReset)
{
    if(IsGroup())
    {
        size_t n = m_arrpSubTask.GetCount();
        while(n--)
        {
            m_arrpSubTask[n]->ResetTestResults(bAll, bStrongReset);
        }
    }
    else
    {
        m_SessionCallResults.ClearResults(bAll);

        // Always clear test result's reset state when unselected.
        if(wxCHK_UNCHECKED == GetSelectionState())
        {
            m_SessionCallResults.SetResetState(false);
        }
        else if(bAll  &&  bStrongReset)
        {
            m_SessionCallResults.SetResetState(true);
        }
    }
}


SmcSlotResults* SmcTaskDef::GetTestResult(SmcInventoryEntry* pSlot, int loopNumber) const
{
        smcASSERT(!IsGroup());
    return m_SessionCallResults.GetResult(pSlot, loopNumber);
}


#ifdef UNUSED_SMC_CODE
void SmcTaskDef::SetSlotTestResult(unsigned int loopNumber, const SmcInventoryEntry* pSlot, const time_t& time, 
                               const char* szPassedPins, const char* szFailedPins)
{
    smcASSERT(false); // Don't use it
}
#endif // UNUSED_SMC_CODE


void SmcTaskDef::AddTestResult(const SmcArrayOfSlotResults& arrpSlotResults, int status,
                               const timeval& duration, int realLoopNmb)
{
        smcASSERT(!IsGroup());
    m_SessionCallResults.AddResult(arrpSlotResults, status, duration, realLoopNmb);
}


int SmcTaskDef::GetGeneralResult(const SmcInventoryEntry* pSlot, int idLoop) const
{
    int genResult = -1;

    if(IsGroup())
    {
        int result;
        size_t n = m_arrpSubTask.GetCount();
        bool bIncomplete = false;
        while(n--)
        {
            result = m_arrpSubTask[n]->GetGeneralResult(pSlot, idLoop);

            if(result < 0)
            {
                bIncomplete = true;
                continue;
            }

            if(IMGID_FAILED == SmcGuiDataManager::CombineResults(genResult, result))
            {
                // Do not continue. If we have single fail, all combined result gets failstatus
                return IMGID_FAILED;
            }
        }

        if(bIncomplete)
        {
            return IMGID_NOT_RUN;
        }
    }
    else if(IsValid())
    {
        if(pSlot)
        {
            if(idLoop < 0)
            {
                genResult = m_SessionCallResults.GetGeneralResult(pSlot);
            }
            else
            {
                SmcSlotResults* pSlotResult = m_SessionCallResults.GetResult(pSlot, idLoop);
                    smcASSERT(pSlotResult);
                genResult = pSlotResult->GetGeneralResult();
            }
        }
        else
        {
            genResult = m_SessionCallResults.GetGeneralResult(idLoop); // idLoop can be -1 or not
        }
    }

    return genResult;
}


int SmcTaskDef::GetGeneralPdbResult(const SmcInventoryEntry* pSlot, bool bIncludeUtilities, 
                                    bool bOnlySelectedSlots, bool bOnlySelectedTasks) const
{
    int genResult = -1;
    int result = -1;

    if(IsGroup())
    {
        size_t n = m_arrpSubTask.GetCount();
        while(n--)
        {
            result = m_arrpSubTask[n]->GetGeneralPdbResult(pSlot, bIncludeUtilities, bOnlySelectedSlots, bOnlySelectedTasks);

            if(result <= 0)
                continue;

            if(IMGID_FAILED == SmcGuiDataManager::CombineResults(genResult, result))
            {
                // Do not continue. If we have single fail, all combined result gets failstatus
                return IMGID_FAILED;
            }
        }
    }
    else if(IsValid()   &&   (!bOnlySelectedTasks   ||  wxCHK_CHECKED == GetSelectionState()))
    {
        SmcSlotResults* pResult;
        size_t n = m_arrPdbResults.GetCount();
    
        if(pSlot)
        {
            while(n--)
            {
                pResult = m_arrPdbResults[n];
                if(pSlot == pResult->GetSlot())
                {
                    return pResult->GetGeneralResult();
                }
            }
        }
        else if(!IsUtility()   ||   bIncludeUtilities)
        {
            while(n--)
            {
                pResult = m_arrPdbResults[n];

                if(bOnlySelectedSlots   &&   !IsUtility())
                {
                    // Skip results of non-selected slots
                        smcASSERT(pResult->GetSlot());
                    if(wxCHK_CHECKED != pResult->GetSlot()->GetCheckState())
                        continue;
                }

                result =  pResult->GetGeneralResult();
                    smcASSERT(result >= 0);
    
                if(IMGID_FAILED  &  SmcGuiDataManager::CombineResults(genResult, result))
                {
                    // Do not continue. If we have single fail, all combined result gets failstatus
                    return IMGID_FAILED;
                }
            }
        }
    }

    if(genResult >= 0) //    &&    genResult != IMGID_NOT_RUN)
    {
        return genResult;
    }
    return IMGID_NONE;
}


size_t SmcTaskDef::GetAllTestedSots(SmcArraySlotEntries& arrpSlots, bool bSort) const
{
    if(IsGroup())
    {
        size_t n = m_arrpSubTask.GetCount();
        while(n--)
        {
            m_arrpSubTask[n]->GetAllTestedSots(arrpSlots, false); // Do not sort each time
        }
    }
    else if(wxCHK_CHECKED == GetSelectionState())
    {
            smcASSERT(IsValid());
        m_SessionCallResults.GetAllTestedSots(arrpSlots);
    }
    else
    {
        return arrpSlots.GetCount();
    }

    if(bSort)
    {
        arrpSlots.Sort(CmpInventoryEntries);
    }

    return arrpSlots.GetCount();
}


size_t SmcTaskDef::GetTestedLoopsCount(int& loopBase) const
{
    size_t nLoops= 0;

    if(IsGroup())
    {
        int locBase = 0;
        size_t nmbLoops = 0;

        size_t n = m_arrpSubTask.GetCount();
        while(n--)
        {
            locBase = -1;
            nmbLoops = m_arrpSubTask[n]->GetTestedLoopsCount(locBase);
            if(locBase >= 0)
            {
                if(nLoops < nmbLoops)
                {
                    nLoops = nmbLoops;
                }
                if(loopBase < 0   ||   loopBase > locBase)
                {
                    loopBase = locBase;
                }
            }
        }
    }
    else if(wxCHK_CHECKED != GetSelectionState())
    {
        loopBase = -1;
        nLoops = 0;
    }
    else
    {
            smcASSERT(IsValid()); // When invalidating, tasks are supposed to get unselected
            
        loopBase = m_SessionCallResults.GetSavedLoopDataBase();
        nLoops = m_SessionCallResults.GetLoopResultsCount();
    }

    return nLoops;
}


size_t SmcTaskDef::GetNumberOfSessionRuns(bool bUsePdb) const
{
    size_t nTotalRuns = 0;

    if(IsGroup())
    {
        size_t n = m_arrpSubTask.GetCount();
        while(n--)
        {
            nTotalRuns += m_arrpSubTask[n]->GetNumberOfSessionRuns(bUsePdb);
        }
    }
    else
    {
        // For end-leaf (executable, non-group) tasks:
        if(wxCHK_CHECKED == GetSelectionState())
        {
                smcASSERT(IsValid()); // When invalidating, tasks are supposed to get unselected
            nTotalRuns =  (bUsePdb   ?   1 : m_SessionCallResults.GetExecNum());
        }
    }

    return nTotalRuns;
}


size_t SmcTaskDef::GetNumberOfSessionFaileds(const SmcInventoryEntry* pSlot, const int loop, bool bPerSlot) const
{
    size_t nTotalFaileds = 0;

    if(IsGroup())
    {
        size_t n = m_arrpSubTask.GetCount();
        while(n--)
        {
            nTotalFaileds += m_arrpSubTask[n]->GetNumberOfSessionFaileds(pSlot, loop, bPerSlot);
        }
    }
    else
    {
        // For end-leaf (executable, non-group) tasks:
        if(wxCHK_CHECKED == GetSelectionState())
        {
                smcASSERT(IsValid()); // When invalidating, tasks are supposed to get unselected
            int nFails = m_SessionCallResults.GetFailedsCount(pSlot, loop, bPerSlot);
            nTotalFaileds = (nFails >= 0   ?   nFails : 0);
        }
    }

    return nTotalFaileds;
}


size_t SmcTaskDef::GetNumberOfSessionAborteds() const
{
    size_t nTotalAborteds = 0;

    if(IsGroup())
    {
        size_t n = m_arrpSubTask.GetCount();
        while(n--)
        {
            nTotalAborteds += m_arrpSubTask[n]->GetNumberOfSessionAborteds();
        }
    }
    else
    {
        // For end-leaf (executable, non-group) tasks:
        if(wxCHK_CHECKED == GetSelectionState())
        {
                smcASSERT(IsValid()); // When invalidating, tasks are supposed to get unselected
            nTotalAborteds =  m_SessionCallResults.GetAbortedsCount();
        }
    }

    return nTotalAborteds;
}


int SmcTaskDef::GetAbortedTasksCount(const unsigned int loop) const
{
    if(IsGroup())
    {
        int nAbortCount = 0;
        int nTaskCount;
        //bool bIsLoopValid = false;

        size_t n = m_arrpSubTask.GetCount();
        while(n--)
        {
            nTaskCount = m_arrpSubTask[n]->GetAbortedTasksCount(loop);
            if(nTaskCount >= 0)
            {
                //bIsLoopValid = true;
                nAbortCount += nTaskCount;
            }
        }

        return nAbortCount;
    }
    else
    {
        // For end-leaf (executable, non-group) tasks:
        if(wxCHK_CHECKED == GetSelectionState())
        {
                smcASSERT(IsValid()); // When invalidating, tasks are supposed to get unselected
            return m_SessionCallResults.GetAbortedsCount();
            //return (IMGID_ABORT == m_SessionCallResults.GetGeneralResult(loop)   ?   1 : 0);
        }
    }

    return -1;
}


const time_t SmcTaskDef::GetSessionLastRunTime() const
{
    time_t tm, time = 0;

    if(IsGroup())
    {
        size_t n = m_arrpSubTask.GetCount();
        while(n--)
        {
            tm = m_arrpSubTask[n]->GetSessionLastRunTime();
            if(time < tm)
            {
                time = tm;
            }
        }
    }
    else
    {
        // For end-leaf (executable, non-group) tasks:
        if(wxCHK_CHECKED == GetSelectionState())
        {
                smcASSERT(IsValid()); // When invalidating, tasks are supposed to get unselected
            time = m_SessionCallResults.GetLastRunTime();
        }
    }

    return time;
}


bool SmcTaskDef::HasAlreadyRun() const
{
    // TODO: Check for slots in results match selected slots

    return !m_SessionCallResults.IsEmpty();
}


timeval SmcTaskDef::GetLastDuration() const
{
    static timeval tVal;

    if(IsGroup())
    {
        timeval totalTime;
        timeval t;

        timerclear(&totalTime);

        size_t n = m_arrpSubTask.GetCount();
        while(n--)
        {
            t = totalTime;
            m_arrpSubTask[n]->GetLastDuration();
            // tVal contains new data
            timeradd(&t, &tVal, &totalTime);
        }

        tVal = totalTime;
    }
    else
    {
        // For end-leaf (executable, non-group) tasks:
        if(wxCHK_CHECKED == GetSelectionState())
        {
                smcASSERT(IsValid()); // When invalidating, tasks are supposed to get unselected
            tVal = m_SessionCallResults.GetLastDuration();
        }
        else
        {
            timerclear(&tVal);
        }
    }

    return tVal;
}


timeval SmcTaskDef::GetLoopDuration(const int loop) const
{
    static timeval tVal;

    if(IsGroup())
    {
        timeval totalTime;
        timeval t;

        timerclear(&totalTime);

        size_t n = m_arrpSubTask.GetCount();
        while(n--)
        {
            t = totalTime;
            m_arrpSubTask[n]->GetLoopDuration(loop);
            // Here tVal contains new data, because it is static
            timeradd(&t, &tVal, &totalTime);
        }

        tVal = totalTime;
    }
    else
    {
        // For end-leaf (executable, non-group) tasks:
        if(wxCHK_CHECKED == GetSelectionState())
        {
                smcASSERT(IsValid()); // When invalidating, tasks are supposed to get unselected
            tVal = m_SessionCallResults.GetLoopDuration(loop);
        }
        else
        {
            timerclear(&tVal);
        }
    }

    return tVal;
}

//#define TEMP_SIMULATION

SmcSlotResults* SmcTaskDef::GetSlotResult(SmcInventoryEntry* pSlot, time_t taskStart, time_t tm, string &strPassedPins, string &strFailedPins)
{
    // Update PDB results
#ifndef TEMP_SIMULATION
    SmcPdbClient::getInstance().getTaskResultCollected(GetIntName(), pSlot ? pSlot->GetSlot() : -1, 0, tm, strPassedPins, strFailedPins);
#endif                
    SetPdbTestResult(pSlot ? pSlot : SMC::UTILITY_FAKE_PTR, tm, strPassedPins.c_str(), strFailedPins.c_str());

#ifndef TEMP_SIMULATION
    SmcPdbClient::getInstance().getTaskResultCollected(GetIntName(), pSlot ? pSlot->GetSlot() : -1, taskStart, tm, strPassedPins, strFailedPins);
#endif    
    return new SmcSlotResults(pSlot ? pSlot : SMC::UTILITY_FAKE_PTR, strPassedPins.c_str(), strFailedPins.c_str(), tm);
}

void SmcTaskDef::OnEndOfTask(time_t taskStart, int status, const timeval* pTaskDuration, int realLoopNmb, wxArrayInt& arrCages)
{
        smcASSERT(!IsGroup());

    // Set session overall status
    if(m_status == IMGID_NOT_RUN)
    {
        m_status = status;
    }
    else
    {
        SmcGuiDataManager::CombineResults(m_status, status);
    }
    //SetLastRunGeneralStatus(status);

    // Set per-slot results
    SmcGuiDataManager* pDataManager = SmcGuiDataManager::GetInstance();
        smcASSERT(pDataManager);
        smcASSERT(0 != pDataManager->GetSessionTimeStarted());

// IMPORTANT!!! TODO: Check what to do in case of aborted state

    // Get all slots this task is valid for.
    std::string strPassedPins;
    std::string strFailedPins;
    time_t tm = 0;
    SmcArrayOfSlotResults arrpSlotResults;

#ifdef TEMP_SIMULATION
    if(status != IMGID_ABORT)
    {
        if(status == IMGID_PASSED)
        {
            strPassedPins = "Simulation";
        }
        else if(status == IMGID_FAILED)
        {
            strFailedPins = "Simulation";
        }
    }
    tm = wxDateTime::GetTimeNow();
#endif
    if(IsUtility())
    {
		arrpSlotResults.Add(GetSlotResult(NULL, taskStart, tm, strPassedPins, strFailedPins));
    }
    else
    {
        SmcInventoryEntry* pSlot;
        SmcArraySlotEntries arrpSlots;

        size_t nSlots = pDataManager->GetAllSlots(m_arrTargetInstType, arrpSlots);
            smcASSERT(nSlots == arrpSlots.GetCount());
            smcASSERT(nSlots > 0);

        for(size_t i = 0;   i < nSlots;   ++i)
        {
            pSlot = arrpSlots[i];
                smcASSERT(pSlot->IsSlot());
    
            if(wxCHK_CHECKED == pSlot->GetCheckState())
            {
				int cages = arrCages.GetCount();

				if (cages)
				{
					for (int i = 0; i < cages; i++)
					{
						if (pSlot->GetCage() == arrCages[i])
						{
							arrpSlotResults.Add(GetSlotResult(pSlot, taskStart, tm, strPassedPins, strFailedPins));
							break;
						}
					}
				}
				else
					arrpSlotResults.Add(GetSlotResult(pSlot, taskStart, tm, strPassedPins, strFailedPins));
            }
        }
    }

        smcASSERT(0 < arrpSlotResults.GetCount());
        smcASSERT(status == IMGID_PASSED  ||  status == IMGID_FAILED   ||  status == IMGID_ABORT);

    AddTestResult(arrpSlotResults, status, *pTaskDuration, realLoopNmb);
}


void SmcTaskDef::UpdatePdbResults()
{
    if(IsGroup())
    {
        size_t i, nSubTasks = m_arrpSubTask.GetCount();

        // Recursion
        for(i = 0;   i < nSubTasks;   ++i)
        {
            m_arrpSubTask[i]->UpdatePdbResults();
        }
    }
    else
    {
        // Get all slots this task is valid for.
        std::string strPassedPins;
        std::string strFailedPins;
        time_t tm = 0;

        if(IsUtility())
        {
#ifndef TEMP_SIMULATION
            SmcPdbClient::getInstance().getTaskResultCollected(GetIntName(), -1, 0, tm, strPassedPins, strFailedPins);
#endif
            SetPdbTestResult(SMC::UTILITY_FAKE_PTR, tm, strPassedPins.c_str(), strFailedPins.c_str());
        }
        else
        {
            SmcInventoryEntry* pSlot;
            SmcArraySlotEntries arrpSlots;
            time_t tmNow = wxDateTime::GetTimeNow();
    
                smcASSERT(SmcGuiDataManager::GetInstance());
    
            size_t nSlots = SmcGuiDataManager::GetInstance()->GetAllSlots(m_arrTargetInstType, arrpSlots);
                smcASSERT(nSlots == arrpSlots.GetCount());
                smcASSERT(nSlots > 0);

            bool bAlreadyDetectedInvalidTime = false;
            wxString strInvTimeError;
    
            for(size_t i = 0;   i < nSlots;   ++i)
            {
                pSlot = arrpSlots[i];
                    smcASSERT(pSlot->IsSlot());
    
#ifndef TEMP_SIMULATION
                SmcPdbClient::getInstance().getTaskResultCollected(GetIntName(), pSlot->GetSlot(), 0, tm, strPassedPins, strFailedPins);
#endif

                if(tm > tmNow)
                {
                    if(!bAlreadyDetectedInvalidTime)
                    {
                        wxString strCurTime;
                        wxDateTime dtNow(tmNow);
                        strCurTime << dtNow.FormatISODate() << " " << dtNow.FormatISOTime();
    
                        strInvTimeError<< "\nWarning: \"" << GetIntName() 
                                       << "\" has last run time set to the future for slots (now: "
                                       << strCurTime << ") :";

                        bAlreadyDetectedInvalidTime = true;
                    }

                    strInvTimeError << "\n    Slot " << pSlot->GetSlot() << ": ";

                    wxDateTime dtTime(tm);
                    strInvTimeError << dtTime.FormatISODate() << " " << dtTime.FormatISOTime();

                    SmcMainFrame* pMainFrm = SmcMainFrame::GetInstance();
                        smcASSERT(pMainFrm);
                    pMainFrm->PrintToDataViewer(strInvTimeError.c_str(), false);
                }

                SetPdbTestResult(pSlot, tm, strPassedPins.c_str(), strFailedPins.c_str());
            }
        }
    }
}


void SmcTaskDef::SetPdbTestResult(const SmcInventoryEntry* pSlot, const time_t& tm, 
                                  const char* szPassedPins, const char* szFailedPins)
{
        smcASSERT(!IsGroup());
        smcASSERT(IsUtility()  ||  (pSlot  &&  pSlot->IsSlot()));
        smcASSERT(szPassedPins);
        smcASSERT(szFailedPins);

    if(*szPassedPins == '\0'   &&   *szFailedPins == '\0')
    {
        // == no data exists

        // See if we have old data for pSlot
        size_t n = m_arrPdbResults.GetCount();
        while(n--)
        {
            if(pSlot == m_arrPdbResults[n]->GetSlot())
            {
                // Remove old data
                m_arrPdbResults.RemoveAt(n);
                break;
            }
        }

        // Do not add new pdb data
        return;
    }

    SmcSlotResults* pResults = GetPdbTestResult(pSlot);
    if(pResults)
    {
        // Update existing result
        pResults->SetPassedPins(szPassedPins);
        pResults->SetFailedPins(szFailedPins);
        pResults->SetTime(tm);
    }
    else
    {
        m_arrPdbResults.Add(new SmcSlotResults(pSlot, szPassedPins, szFailedPins, tm));
    }
}


SmcSlotResults* SmcTaskDef::GetPdbTestResult(const SmcInventoryEntry* pSlot) const
{
        smcASSERT(!IsGroup());
        smcASSERT((IsUtility()   &&   pSlot == SMC::UTILITY_FAKE_PTR)  ||  (pSlot  &&  pSlot->IsSlot()));

    SmcSlotResults* pResults;
    size_t n = m_arrPdbResults.GetCount();

    while(n--)
    {
        pResults = m_arrPdbResults[n];
        if(pSlot == pResults->GetSlot())
        {
            return pResults;
        }
    }

    return NULL;
}


void SmcTaskDef::ClearPdbResults()
{
    size_t n = m_arrPdbResults.GetCount();

    while(n--)
    {
        delete m_arrPdbResults[n];
    }
    m_arrPdbResults.Clear();
}


size_t SmcTaskDef::GetNumberOfPdbFaileds(const SmcInventoryEntry* pSlot, bool bPerSlot, bool bOfSelectedHwOnly) const
{
    size_t n;
    size_t nTotalFaileds = 0;
    SmcSlotResults* pSlotResult;

    if(IsGroup())
    {
        n = m_arrpSubTask.GetCount();
        while(n--)
        {
            nTotalFaileds += m_arrpSubTask[n]->GetNumberOfPdbFaileds(pSlot, bPerSlot, bOfSelectedHwOnly);
        }
    }
    else if(IsValid()  &&  (!bOfSelectedHwOnly   ||   IsHwSelected()   ||   IsUtility()))
    {
        if(pSlot)
        {
            // Requested result for particullar slot
            pSlotResult = GetPdbTestResult(pSlot);
            if(pSlotResult   &&   IMGID_FAILED == pSlotResult->GetGeneralResult())
            {
                return 1;
            }
        }
        else
        {
            // Requested result for all slots (or Utility)
    
            // For end-leaf (executable, non-group) tasks:
            n = m_arrPdbResults.GetCount();
            while(n--)
            {
                pSlotResult = m_arrPdbResults[n];

                // tasatrya, SPR162011
                if(bOfSelectedHwOnly   &&   !IsUtility())
                {
                    // Skip results of non-selected slots
                        smcASSERT(pSlotResult->GetSlot());
                    if(wxCHK_CHECKED != pSlotResult->GetSlot()->GetCheckState())
                        continue;
                }
                if(IMGID_FAILED == pSlotResult->GetGeneralResult())
                {
                    if(bPerSlot)
                    {
                        ++nTotalFaileds;
                    }
                    else
                    {
                        return 1;
                    }
                }
            }
        }
    }

    return nTotalFaileds;
}


bool SmcTaskDef::HasFailsInPdb(const SmcInventoryEntry* pSlot, bool bOfSelectedHwOnly) const
{
    size_t n;
    SmcSlotResults* pSlotResult;

    if(IsGroup())
    {
        n = m_arrpSubTask.GetCount();
        while(n--)
        {
            if(m_arrpSubTask[n]->HasFailsInPdb(pSlot, bOfSelectedHwOnly))
            {
                return true;
            }
        }
    }
    else if(IsValid()  &&  (!bOfSelectedHwOnly   ||   IsHwSelected()   ||   IsUtility()))
    {
        if(pSlot)
        {
            // Requested result for particullar slot
            pSlotResult = GetPdbTestResult(pSlot);
            if(pSlotResult   &&   IMGID_FAILED == pSlotResult->GetGeneralResult())
            {
                return true;
            }
        }
        else
        {
            // Requested result for all slots (or Utility)
    
            // For end-leaf (executable, non-group) tasks:
            n = m_arrPdbResults.GetCount();
            while(n--)
            {
                pSlotResult = m_arrPdbResults[n];
                if(IMGID_FAILED == pSlotResult->GetGeneralResult())
                {
                    return true;
                }
            }
        }
    }

    return false;
}


time_t SmcTaskDef::GetPdbLastRunTime(bool bOfSelectedInstrOnly) const
{
    time_t tm, time = 0;
    size_t n;

    if(IsGroup())
    {
        n = m_arrpSubTask.GetCount();
        while(n--)
        {
            tm = m_arrpSubTask[n]->GetPdbLastRunTime(bOfSelectedInstrOnly);
            if(time < tm)
            {
                time = tm;
            }
        }
    }
    else if(IsValid())
    {
        // For end-leaf (executable, non-group) tasks:
        SmcSlotResults* pSlotResult;

        n = m_arrPdbResults.GetCount();

        while(n--)
        {
            pSlotResult = m_arrPdbResults[n];

            tm = pSlotResult->GetTime();

            if(time < tm)
            {
                time = tm;
            }
        }
    }

    return time;
}


bool SmcTaskDef::HasExpiredCalibration(const SmcInventoryEntry* pSlot, bool bOfSelectedHwOnly) const
{
    size_t n;
    SmcSlotResults* pSlotResult;

    if(IsGroup())
    {
        n = m_arrpSubTask.GetCount();
        while(n--)
        {
            if(m_arrpSubTask[n]->HasExpiredCalibration(pSlot, bOfSelectedHwOnly))
            {
                return true;
            }
        }
    }
    else if(IsValid()   &&   Calibration == GetTaskType()   &&   m_calExpirationHours != 0)
    {
        // If this is calibration task and expiration time is set


            smcASSERT(!IsUtility()); // We do not suppose Calibration utilities. If we get this is probably design mistake 

        if(!bOfSelectedHwOnly   ||   IsHwSelected())
        {
            time_t tmNow = wxDateTime::GetTimeNow();
            time_t tmLastRun;

            const SmcArrayOfSlotResults* parrpSlots;
            SmcArrayOfSlotResults arrpSingleSlot;
            if(pSlot)
            {
                if(WorksForInstrument(pSlot->GetInstrument()))
                {
                    // Requested result for particullar slot
                    pSlotResult = GetPdbTestResult(pSlot);
                    if(pSlotResult)
                    {
                        arrpSingleSlot.Add(pSlotResult);
                    }
                    else
                    {
                        // If we have no previous results in PDB then this task hes not run yet at all.
                        // Report "required calibrtion" for this case (ERT 141266)
                        return true;
                    }
                }
                parrpSlots = &arrpSingleSlot;
            }
            else
            {
                // See if we have PDB results for all (selected or not) slots. 
                // Return true if any is missing (ERT 141266)
                SmcArraySlotEntries arrSlots;
                if(bOfSelectedHwOnly)
                {
                    GetSelectedSlots(arrSlots);
                }
                else
                {
                    GetAllSlots(arrSlots);
                }

                SmcInventoryEntry* ptrSlot;

                n = arrSlots.GetCount();
                while(n--)
                {
                    ptrSlot = arrSlots[n];

                    // Do not check slots this task does not belong to
                    if(WorksForInstrument(ptrSlot->GetInstrument()))
                    {
                        if(NULL == GetPdbTestResult(ptrSlot))
                        {
                            // No record about previous run found in PDB. 
                            // Report calibreation as expired
                            return true;
                        }
                    }
                }

                // Requested result for all slots (or Utility)
                parrpSlots = &m_arrPdbResults;
            }

            n = parrpSlots->GetCount();
            while(n--)
            {
                pSlotResult = parrpSlots->Item(n);
                tmLastRun = pSlotResult->GetTime();

                if(tmNow < tmLastRun)
                {
                    wxString strCurTime;
                    wxDateTime dtNow(tmNow);
                    strCurTime << dtNow.FormatISODate() << " " << dtNow.FormatISOTime();

                    wxString str = "\nWarning: \"";
                    str << GetIntName() 
                        << "\" has last calibration time set to the future for slots (now: "
                        << strCurTime << ") :"
                        << "\n    Slot " << pSlotResult->GetSlot()->GetSlot() << ": ";

                    wxDateTime tm(tmLastRun);
                    str << tm.FormatISODate() << " " << tm.FormatISOTime();

                    // Reset invalid 'tm' to expired
                    time_t tmExpired = tmNow - 3600 * (m_calExpirationHours + 1);
                    pSlotResult->SetTime(tmExpired);

                    while(n--)
                    {
                        pSlotResult = parrpSlots->Item(n);
                        tmLastRun = pSlotResult->GetTime();

                        if(tmNow < tmLastRun)
                        {
                            str << " \n    Slot " << pSlotResult->GetSlot()->GetSlot() << ": ";

                            wxDateTime t(tmLastRun);
                            str << t.FormatISODate() << " " << t.FormatISOTime();

                            pSlotResult->SetTime(tmExpired);
                        }
                    }

                    SmcMainFrame* pMainFrm = SmcMainFrame::GetInstance();
                        smcASSERT(pMainFrm);
                    pMainFrm->PrintToDataViewer(str.c_str(), false);
                    return true;
                }

                if((tmNow - tmLastRun) / 3600  > m_calExpirationHours
                   &&   !HasFailsInPdb(pSlot, bOfSelectedHwOnly))
                {
                    // Report about calibration expiration only if there was no fail.
                    // Failed state + xp cal = failed for leaf tasks
                    return true;
                }
            }

        }
    }

    return false;
}


bool SmcTaskDef::HasTaskOfParticullarType(const int type, bool bLookAmongSelectedTasksOnly) const
{
    if(IsGroup())
    {
        size_t n = m_arrpSubTask.GetCount();
        while(n--)
        {
            if(m_arrpSubTask[n]->HasTaskOfParticullarType(type))
            {
                return true;
            }
        }
    }
    else if(IsValid()   
            &&   (!bLookAmongSelectedTasksOnly   ||   wxCHK_CHECKED == GetSelectionState()))
    {
        return (0 != (type   &   m_pAttrMask[0]));
    }

    return false;
}


bool SmcCheckWildcard(const char* szName, const char* szFindWildcard)
{
//        smcASSERT(szName    &&   *szName);
        smcASSERT(szFindWildcard    &&   *szFindWildcard);

    while(*szFindWildcard)
    {
        if(*szFindWildcard == '*')
        {
            if(*(++szFindWildcard) == '\0')
            {
                // '*' at last place passes for any string
                return true;
            }

            // else look for match of any remaining part of szName
            while(*szName)
            {
                if(SmcCheckWildcard(szName++, szFindWildcard))
                {
                    return true;
                }
            }

            return false;
        }
        else if(*szFindWildcard == '?')
        {
            // check that (any) symbol is available in szName 
            if(*szName++ == '\0')
            {
                return false;
            }
            ++szFindWildcard;
        }
        else if(*szName++ != *szFindWildcard++) // check for exact match
        {
            return false;
        }
    }

    // Return 'true' if no extra tail remains in 'szName' after matching with 'szFindWildcard'
    return (*szName == '\0');
}


size_t SmcTaskDef::ApplyFind(const char* szWildcard, SmcArrayConstTaskDefs& arrpFoundOkTasks, 
                             bool bUseInternalNames, bool bMatchCase, 
                             bool bIncludeGrpNames, SMC::teCmdSource source) const
{
    size_t nTotal = 0;

    if(!(    ((source & SMC::SessionTree)  &&  GetTaskSessionTreeId().IsOk())
          || ((source & SMC::TaskSelectionTree)  &&  GetTaskChoiceTreeId().IsOk())
          || ((source & SMC::UtilitySelectionTree)  &&  GetUtilityChoiceTreeId().IsOk())))
    {
        return 0;
    }

    if(!IsGroup()   ||   bIncludeGrpNames)
    {
        wxString strName = (bUseInternalNames   ?   m_strIntName : m_strExtName);
        if(!bMatchCase)
        {
                // Actually whole szWildcard string should be like this, but check here just the first letter
                smcASSERT(islower(*szWildcard)  ||  !isalpha(*szWildcard));
    
            // Make name all lowercase
            strName.MakeLower();
        }
    
        if(SmcCheckWildcard(strName.c_str(), szWildcard))
        {
            arrpFoundOkTasks.Add(this);
            ++nTotal;
        }
    }

    if(IsGroup())
    {
        size_t nSubTasks = m_arrpSubTask.GetCount();
        for(size_t i = 0;   i < nSubTasks;   ++i)
        {
            nTotal += m_arrpSubTask[i]->ApplyFind(szWildcard, arrpFoundOkTasks, bUseInternalNames, bMatchCase, bIncludeGrpNames, source);
        }
    }

    return nTotal;
}


size_t SmcTaskDef::GetLocalMandatoryTasks(SmcArrayTaskDefs& arrpMandatoryTasks) const
{
    arrpMandatoryTasks.Empty();

    if(IsGroup())
    {
        SmcTaskDef* pTask;
        size_t n = m_arrpSubTask.GetCount();
        for(size_t i = 0;   i < n;   ++i)
        {
            pTask = m_arrpSubTask[i];
            if(pTask->IsMandatory()   &&   pTask->IsValid())
            {
                arrpMandatoryTasks.Add(pTask);
            }
        }
    }

    return arrpMandatoryTasks.GetCount();
}


///////////////////////////////////////////////////////////////////////////////////////////////
//  Attribute Filter application

inline size_t mask_offset(unsigned int ndx)     {  return (ndx / (8 * sizeof(int)));  }
inline unsigned int mask_bit(unsigned int ndx)  {  return (0x01  <<  (ndx % ( 8 * sizeof(int) )));  }

bool SmcAttrCheckSingle(unsigned int ndxAttr, unsigned int* pAttrMask)
{
    return ( (pAttrMask[mask_offset(ndxAttr)]   &   mask_bit(ndxAttr)) != 0 );
}


bool GetAndLvlValues(const SmcAttrFilterRecord**& pAttrRecords, unsigned int* pAttrMask)
{
        smcASSERT(pAttrRecords   &&   *pAttrRecords);

    bool bCurrVal = true;

    // Applies all "and" or "and not" records
    // (if *pAttrRecords is not "and" nor "and not" operation then just apply that single record and return)
    do
    {
        // If bCurrVal gets 'false' single time just loop records until they are "and" or "and not"-ing
        if(bCurrVal)
        {
            bCurrVal = SmcAttrCheckSingle((*pAttrRecords)->iAttrNdx, pAttrMask);
    
            if((*pAttrRecords)->cmd == keCmd_NOT
               ||  (*pAttrRecords)->cmd == keCmd_AND_NOT
               ||  (*pAttrRecords)->cmd == keCmd_OR_NOT)
            {
                bCurrVal = !bCurrVal;
            }
        }

        ++pAttrRecords;
    }while(*pAttrRecords  &&  ((*pAttrRecords)->cmd == keCmd_AND  ||  (*pAttrRecords)->cmd == keCmd_AND_NOT));

    return bCurrVal;
}


bool GetOrLvlValues(const SmcAttrFilterRecord** pAttrRecords, unsigned int* pAttrMask)
{
    if(pAttrRecords == NULL   ||   *pAttrRecords == NULL)
    {
        // count "No filter" as passed 
        return true;
    }

    bool bPassed = false;

    do
    {
        // Apply single records or "and" clouses while "true" is found
        bPassed = GetAndLvlValues(pAttrRecords, pAttrMask);
            smcASSERT(pAttrRecords);
            smcASSERT(*pAttrRecords == NULL  ||  (*pAttrRecords)->cmd == keCmd_OR  ||  (*pAttrRecords)->cmd == keCmd_OR_NOT);

    // Exit as soon as we get first 'passed' among "or"-ed parts
    } while(*pAttrRecords   &&   !bPassed);

    return bPassed;
}



bool SmcTaskDef::ApplyFilter(const SmcAttrFilterRecord** pFilterRecordBuffer) const
{
        smcASSERT(m_pAttrMask);

    return GetOrLvlValues(pFilterRecordBuffer, m_pAttrMask);
}


const SmcAttrFilterRecord** SmcGuiDataManager::CreateAttrFilterBuffer(const SmcArrayAttrRecordsPtrs* pAttrRecords) const
{
    const SmcAttrFilterRecord** pAttrRecBuffer = NULL;

    if(pAttrRecords)
    {
        size_t nRecords = pAttrRecords->GetCount();

        if(nRecords)
        {
            pAttrRecBuffer = (const SmcAttrFilterRecord**)malloc((nRecords + 1) * sizeof(void*));
            const SmcAttrFilterRecord** ptr = pAttrRecBuffer;
        
            for(size_t i = 0;   i < nRecords;   ++i)
            {
                *ptr++ = pAttrRecords->Item(i);
            }
            *ptr = NULL; // terminating NULL-pointer at the end
        }
    }

    return pAttrRecBuffer;
}


size_t SmcGuiDataManager::FilterTasksByAttr(const SmcArrayAttrRecordsPtrs* pAttrRecords, wxArrayInt& arrNdxTasks, wxArrayInt& arrpTasksFilteredOut) const
{
    // Create a buffer of record pointers
    const SmcAttrFilterRecord** pAttrRecBuffer = CreateAttrFilterBuffer(pAttrRecords);

    // Reset arrpTasksFilteredOut array
    arrpTasksFilteredOut.Empty();

    // Temporary array to be filled in reverse order
    wxArrayInt tmpArrayFilteredOut;

    SmcTaskDef* pTask;
    size_t n = arrNdxTasks.GetCount();
    while(n--)
    {
        pTask = GetTaskFromUdsIndex(arrNdxTasks[n]);
            smcASSERT(pTask);

        if(!pTask->ApplyFilter(pAttrRecBuffer))
        {
            tmpArrayFilteredOut.Add(arrNdxTasks[n]);
            arrNdxTasks.RemoveAt(n);
        }
    }

    free(pAttrRecBuffer);

    // Copy tmpArrayFilteredOut to arrpTasksFilteredOut in direct order
    n = tmpArrayFilteredOut.GetCount();
    while(n--)
    {
        arrpTasksFilteredOut.Add(tmpArrayFilteredOut[n]);
    }

    return arrNdxTasks.GetCount();
}


bool SmcGuiDataManager::ApplyGlobalFilter(const SmcArrayAttrRecordsPtrs* pAttrRecords)
{
        smcASSERT(m_pRootTaskDef);

    wxArrayInt arrTaskNdxs;
    size_t nTasks = m_pRootTaskDef->GetAllLeafTasksNdxs(arrTaskNdxs, false);
    if(nTasks > 0)
    {
        wxArrayInt arrNdxFilteredOff;
        FilterTasksByAttr(pAttrRecords, arrTaskNdxs, arrNdxFilteredOff);

        SmcArrayTaskDefs arrpMandTasks;

        // First apply attribute filter to non-mandatory tasks
        size_t i;
        SmcTaskDef* pTask;
        nTasks = arrTaskNdxs.GetCount();
        for(i = 0;   i < nTasks;   ++i)
        {
            pTask = GetTaskFromUdsIndex(arrTaskNdxs[i]);
                smcASSERT(pTask);
            //pTask->Enable(true);
            if(pTask->IsMandatory())
            {
                arrpMandTasks.Add(pTask);
            }
            else
            {
                pTask->SetDisableState(SmcTaskDef::Filtered_By_Attr, false);
            }
        }

        SmcArrayTaskDefs arrpMandTasksFilteredOff;

        nTasks = arrNdxFilteredOff.GetCount();
        for(i = 0;   i < nTasks;   ++i)
        {
            pTask = GetTaskFromUdsIndex(arrNdxFilteredOff[i]);
                smcASSERT(pTask);
            //pTask->Enable(false);
            if(pTask->IsMandatory())
            {
                arrpMandTasksFilteredOff.Add(pTask);
            }
            else
            {
                pTask->SetDisableState(SmcTaskDef::Filtered_By_Attr, true);
            }
        }



        // Now do it again for mandatory tasks
        // (will take effect only if no non-mandatory tasks in the group is left enabled)
        arrpMandTasks.Sort(CmpTaskDefByHierLvl);
        nTasks = arrpMandTasks.GetCount();
        for(i = 0;   i < nTasks;   ++i)
        {
            pTask = arrpMandTasks[i];

                smcASSERT(pTask->IsMandatory());

            pTask->SetDisableState(SmcTaskDef::Filtered_By_Attr, false);
        }

        arrpMandTasksFilteredOff.Sort(CmpTaskDefByHierLvl);
        nTasks = arrpMandTasksFilteredOff.GetCount();
        for(i = 0;   i < nTasks;   ++i)
        {
            pTask = arrpMandTasksFilteredOff[i];
                smcASSERT(pTask->IsMandatory());

            pTask->SetDisableState(SmcTaskDef::Filtered_By_Attr, true);
        }

    }

    return true;
}


void SmcTaskDef::UpdateTaskValidityFlag()
{
    if(!IsGroup())
    {
        // Check for visibility for current role
        bool bHiddenForRole = (((*m_pAttrMask   &   SMC::keMaskAttr_Engineering)  // Engineering tasks
                                    &&  !SmcRoleManager::getInstance().IsFeatureAllowed(eEngineeringTasks))
                               ||  ((*m_pAttrMask   &   SMC::keMaskAttr_Factory)  // Factory tasks
                                    &&   !SmcRoleManager::getInstance().IsFeatureAllowed(eFactoryMode))
                               ||  ((*m_pAttrMask   &   SMC::keMaskAttr_Characterization)  // Characterization tasks
                                    &&   !SmcRoleManager::getInstance().IsFeatureAllowed(eCharacterizationMode))
                               ||  ((*m_pAttrMask   &   SMC::keMaskAttr_Tool)  // Tool tasks
                                    &&   !SmcRoleManager::getInstance().IsFeatureAllowed(eAllowFilteringByToolAttr)));

        // Check Factory Mode visibility
        bool bFactoryModeHidden = (!bHiddenForRole  // "hidden for role" has higher priority
                                   &&   (*m_pAttrMask   &   SMC::keMaskAttr_Factory)
                                   &&  !SmcGuiDataManager::IsFactoryMode());

        // Check Characterization Mode visibility
        bool bCharactModeHidden = (!bHiddenForRole  // "hidden for role" has higher priority
                                   &&   (*m_pAttrMask   &   SMC::keMaskAttr_Characterization)
                                   &&  !SmcGuiDataManager::IsCharacterizationMode());

        // Check Tool Mode visibility
        bool bToolModeHidden = bHiddenForRole;  // "hidden for role" has higher priority
        if(!bToolModeHidden)
        {
            if(SmcGuiDataManager::IsToolsMode())
            {
                bToolModeHidden = (0 == (*m_pAttrMask   &   SMC::keMaskAttr_Tool));
            }
            else
            {
                bToolModeHidden = (0 != (*m_pAttrMask   &   SMC::keMaskAttr_Tool));
            }
        }


            smcASSERT(m_pParent   ||   !IsMandatory());

        // Allow disabling mandatory tasks only if no non-madatory task 
        // left enabled in the parent group.
        if(IsMandatory()   &&   m_pParent->HasValidNonMandatorySubTasks())
        {
            bHiddenForRole = bFactoryModeHidden = bCharactModeHidden = bToolModeHidden = false;  // <-- enable mandatory task in this case
        }
        // Check visibility for TopHat Attribute
        if ( SmcGuiDataManager::IsTophatPresent()  )
        {
          bool bHiddenForTopHat;
          if (*m_pAttrMask  &  SMC::keMaskAtrr_TophatNoDisplay)
              bHiddenForTopHat = true;
          else if ( *m_pAttrMask  &  SMC::keMaskAtrr_Tophat || *m_pAttrMask  &  SMC::keMaskAtrr_Connect_ck  || m_typeTB == Tophat_tb)
              bHiddenForTopHat = false;
          else if ( SmcRoleManager::getInstance().IsFeatureAllowed(eTophatTasks)
                  && SmcGuiDataManager::IsDisplayAllIfTophatMode() ) 
          {
               if (*m_pAttrMask  &  SMC::keMaskAtrr_TophatNoDisplay)
                   bHiddenForTopHat = true;
                else
                   bHiddenForTopHat = false;
          }
          else 
             bHiddenForTopHat = true;
          SetDisableState(SmcTaskDef::TopHat_Task_Hide, bHiddenForTopHat);
        }

        SetDisableState(SmcTaskDef::Hidden_For_Role,   bHiddenForRole);

        // TODO: Examine for which purpose bFactoryModeHidden, bCharactModeHidden and bToolModeHidden 
        // are set to 'true' if bHiddenForRole is 'true'. (aararaty)
        SetDisableState(SmcTaskDef::Factory_Mode_Hide, bFactoryModeHidden);
        SetDisableState(SmcTaskDef::Charact_Mode_Hide, bCharactModeHidden);
        SetDisableState(SmcTaskDef::Tools_Mode_Hide,   bToolModeHidden);
    }
}



// Only updates SmcTaskDef::m_maskDisables. No signal sent (except unselection)
void SmcGuiDataManager::UpdateTaskValidityFlag()
{
        smcASSERT(m_pRootTaskDef);
    
    wxArrayInt arrTaskNdxs;
    size_t nTasks = m_pRootTaskDef->GetAllLeafTasksNdxs(arrTaskNdxs, false);
    if(nTasks > 0)
    {
        size_t i;
        SmcTaskDef* pTask;
        SmcArrayTaskDefs arrpMandTasks;

        nTasks = arrTaskNdxs.GetCount();

        // First update non-mandatory tasks
        for(i = 0;   i < nTasks;   ++i)
        {
            pTask = GetTaskFromUdsIndex(arrTaskNdxs[i]);
                smcASSERT(pTask);

            if(pTask->IsMandatory())
            {
                arrpMandTasks.Add(pTask);
            }
            else
            {
                pTask->UpdateTaskValidityFlag();
            }
        }

        // Then update mandatory tasks 
        // (will take effect only if no non-mandatory tasks left enabled in the parent group)
        arrpMandTasks.Sort(CmpTaskDefByHierLvl);
        nTasks = arrpMandTasks.GetCount();

        for(i = 0;   i < nTasks;   ++i)
        {
            pTask = arrpMandTasks[i];
                smcASSERT(pTask->IsMandatory());

            pTask->UpdateTaskValidityFlag();
        }
    }
}


// Update all flags and sends signal
void SmcGuiDataManager::UpdateTaskValidity(bool bAttributeFilterOnly)
{
    // Apply attribute filter
    SmcMainFrame* pMainFrm = SmcMainFrame::GetInstance();
        smcASSERT(pMainFrm);
    const SmcArrayAttrRecordsPtrs* pGlobalAtrFillter = pMainFrm->GetGlobalAttrFilter();
    if(pGlobalAtrFillter)
    {
        ApplyGlobalFilter(pGlobalAtrFillter);
    }

    // Apply other cases (Engineering tasks, Factory mode)
    if(!bAttributeFilterOnly)
    {
        UpdateTaskValidityFlag();
    }

    // Ensure we don't have invalid detailed view task pointer
    CheckValidityOfDetailedViewTask();

    // Send notification signal
        smcASSERT(SmcSignalManager::GetInstance());
    SmcSignalManager::GetInstance()->SetActiveTasksSetChanged();

    // Reset scroll positions for task and utility selection windows
    SmcTaskSelWnd::ResetScrollPositions();
    SmcUtilitySelWnd::ResetScrollPositions();
}


bool SmcGuiDataManager::CheckValidityOfDetailedViewTask()
{
    if(m_pDetailShownTask   &&   !m_pDetailShownTask->IsValid())
    {
        // Set no Detailed View Task
        m_pDetailShownTask = NULL;
        m_maskDetailTaskShown = 0;

        // Send notification signal
            smcASSERT(SmcSignalManager::GetInstance());
        SmcSignalManager::GetInstance()->SetDetailViewTask_Changed(NULL);

        return true;
    }

    return false;
}


size_t SmcGuiDataManager::GetAttrNamesForDialog(SmcArrayAttrNamePtrs& arrpNames) const
{
    // Make sure given array is empty
    size_t i, n = arrpNames.GetCount();
    while(n--)
    {
        delete arrpNames[n];
    }
    arrpNames.Empty();

    // Copy all attributes into arrpNames
    SmcAttrName* ptr;
    n = m_sarrAttNames.GetCount();
    for(i = 0;   i < n;   ++i)
    {
        ptr = new SmcAttrName;
        ptr->szName = m_sarrAttNames[i].c_str();
        ptr->iAttrNdx = i;

        arrpNames.Add(ptr);
    }

    // Take out attributes which have not to appear in the filter dialog (start from the tail)
        smcASSERT(n >= 9);

    //if(!ms_bToolsMode   ||   0 == (m_totalAttrPresenceIndicator  &  SMC::keMaskAttr_Tool))
    {
        arrpNames.RemoveAt(8);  // Never let "Tool" attribute appear in the filter dialog!!!
    }

    if(!ms_bCharacterizationMode   
       ||   0 == (m_totalAttrPresenceIndicator  &  SMC::keMaskAttr_Characterization))
    {
        arrpNames.RemoveAt(7);  // take out "Characterization"
    }

    if(!ms_bFactoryMode   ||   0 == (m_totalAttrPresenceIndicator  &  SMC::keMaskAttr_Factory))
    {
        arrpNames.RemoveAt(6);  // take out "Factroty"
    }

    if(!SmcRoleManager::getInstance().IsFeatureAllowed(eEngineeringTasks)
       ||   0 == (m_totalAttrPresenceIndicator  &  SMC::keMaskAttr_Engineering))
    {
        arrpNames.RemoveAt(5);  // take out "Enginering"
    }


    arrpNames.RemoveAt(4);  // always take out "Mandatory"


    if(0 == (m_totalAttrPresenceIndicator  &  SMC::keMaskAttr_Utility))
    {
        arrpNames.RemoveAt(3);  // take out "Utility"
    }

    if(0 == (m_totalAttrPresenceIndicator  &  SMC::keMaskAttr_Checker))
    {
        arrpNames.RemoveAt(2);  // take out "Checker"
    }

    if(0 == (m_totalAttrPresenceIndicator  &  SMC::keMaskAttr_Verification))
    {
        arrpNames.RemoveAt(1);  // take out "Verify"
    }

    if(0 == (m_totalAttrPresenceIndicator  &  SMC::keMaskAttr_Calibration))
    {
        arrpNames.RemoveAt(0);  // take out "Calibration"
    }

    return arrpNames.GetCount();
}


void SmcGuiDataManager::SelectAllSlots()
{
    size_t n = m_arrHwSlotEntries.GetCount();
    while(n--)
    {
        m_arrHwSlotEntries[n]->Select(true); // (!bUtilities) // Do we need slots selected for Utilities?
    }

    //    smcASSERT(SmcSlotEmptyPinSetDetector::GetInstance());
    //SmcSlotEmptyPinSetDetector::GetInstance()->Check();
}


void SmcGuiDataManager::SelectAllLoadboards()
{
    size_t n = m_arrLoadboardTypes.GetCount();
    while(n--)
    {
        SelectLoadboard(n, false);
    }

    SmcInventoryEntry* pSlot;
    size_t nSlots = m_arrHwSlotEntries.GetCount();
    while(nSlots--)
    {
        pSlot = m_arrHwSlotEntries[nSlots];
        if(wxCHK_CHECKED == pSlot->GetCheckState())
        {
            SmcInstrType* pInstrument = pSlot->GetInstrument();
            pInstrument->SelectAllLoadboards();
        }
    }
}


void SmcGuiDataManager::SelectAllTasks(bool bUtilities)
{
    m_pRootTaskDef->SelectSeparate(false, !bUtilities, false); // unselect others
    m_pRootTaskDef->SelectSeparate(true, bUtilities, false);
}


#ifdef UNUSED_SMC_CODE
void SmcGuiDataManager::dump() const
{
    wxString strDump("GUI Data internal objects:\n");

    SmcLoadboardType* pLoadboard;
    strDump << " - Loadboards\n";
    size_t i, n = m_arrLoadboardTypes.GetCount();
    if(n == 0)
    {
        strDump << "    (none)\n";
    }
    else
    {
        for(i = 0;   i < n;   ++i)
        {
            if(m_arrLoadboardTypes[i])
            {
                pLoadboard = m_arrLoadboardTypes[i];
                    smcASSERT(pLoadboard);
                strDump << "    " << pLoadboard->GetName()
                        << " - "  << (pLoadboard->IsActive() ? "active" : "inactive")
                        << ", "   << (pLoadboard->IsSelected() ? "selected" : "not selected") << '\n';
            }
        }
    }

    SmcInstrType* pInstrument;
    strDump << "\n - Instrument types:\n";
    fprintf(stderr, strDump.c_str());

    n = m_arrInstrTypes.GetCount();
    if(n == 0)
    {
        strDump << "    (none)\n";
        fprintf(stderr, strDump.c_str());
    }
    else
    {
        for(i = 0;   i < n;   ++i)
        {
            if(m_arrInstrTypes[i])
            {
                pInstrument = m_arrInstrTypes[i];
                pInstrument->debugDumpRelatedLoadboards();
            }
        }
    }
    
}
#endif // UNUSED_SMC_CODE


/////////////////////////////////////////////////////////////////////////////////////////////////
// Smc Advanced Task Error Report Management implementation


WX_DEFINE_ARRAY_PTR(SmcTaskReport*, SmcArrayTaskReports);

/////////////////////////////////////////////////////////////////////////////////////////////////
// SmcTaskReport definition

class SmcTaskReport
{
public:
    SmcTaskReport(const int ndxUdsTask, const wxString& strIntName, const wxString& strExtName);
    virtual ~SmcTaskReport();

    void AddReportString(const char* szError) {  m_sarrErrors.Add(szError);  }
#ifdef UNUSED_SMC_CODE
    SmcTaskReport* AddSubReport(const int ndxUdsTask, const wxString& strIntName, const wxString& strExtName);
#endif // UNUSED_SMC_CODE
#ifdef UNUSED_SMC_CODE
    SmcTaskReport* GetSubReport(const int ndxUdsTask) const;
#endif // UNUSED_SMC_CODE
    bool AddSubReport(SmcTaskReport* pSubReport);
    size_t GetReportText(wxString& strReport, size_t nIndents, bool bUseInternalNames = true) const;
    size_t GetErrorsCount() const;
#ifdef UNUSED_SMC_CODE
    SmcTaskDef* GetTask() const;
#endif // UNUSED_SMC_CODE
    wxString GetTaskName(bool bInternalName) const;
    void Sort();

    static void InitializeBuffer(UDS::UTL_UDSGlobalTaskList* pGlobalTaskList = NULL);
    static void ClearBuffer();

private: 
    SmcTaskReport() {}; // to forbid usage

protected:
    int                     m_ndxUdsTask;
    wxString                m_strExtName;
    wxString                m_strIntName;
    SmcArrayTaskReports     m_arrpSubTaskReports;
    wxArrayString           m_sarrErrors;

public:
    static SmcTaskReport**  ms_parrIndexToTaskReportPtr;
    static unsigned int     ms_maxGlobTaskLstNdx;

    friend int CmpTaskReportOrder(SmcTaskReport** pTaskRep1, SmcTaskReport** pTaskRep2);
};


/////////////////////////////////////////////////////////////////////////////////////////////////
// SmcTaskReport implementation

SmcTaskReport**  SmcTaskReport::ms_parrIndexToTaskReportPtr = NULL;
unsigned int  SmcTaskReport::ms_maxGlobTaskLstNdx = 0;


SmcTaskReport::SmcTaskReport(const int ndxUdsTask, const wxString& strIntName, const wxString& strExtName)
    : m_ndxUdsTask(ndxUdsTask)
    , m_strExtName(strExtName)
    , m_strIntName(strIntName)
{
        smcASSERT(ms_maxGlobTaskLstNdx > 0);
        smcASSERT(ms_parrIndexToTaskReportPtr);
        smcASSERT(ndxUdsTask == -1    ||   ndxUdsTask < ms_maxGlobTaskLstNdx);
        smcASSERT(ndxUdsTask == -1    ||   ms_parrIndexToTaskReportPtr[ndxUdsTask] == NULL);

    if(ndxUdsTask >= 0)
    {
        ms_parrIndexToTaskReportPtr[ndxUdsTask] = this;
    }
}


SmcTaskReport::~SmcTaskReport()
{
    size_t n = m_arrpSubTaskReports.GetCount();
    while(n--)
    {
        delete m_arrpSubTaskReports[n];
    }
    m_arrpSubTaskReports.Clear();
}


#ifdef UNUSED_SMC_CODE
SmcTaskReport* SmcTaskReport::AddSubReport(const int ndxUdsTask, 
                                           const wxString& strIntName, const wxString& strExtName)
{
        smcASSERT(ms_maxGlobTaskLstNdx > 0);
        smcASSERT(0 <= ndxUdsTask   &&   ndxUdsTask < ms_maxGlobTaskLstNdx);

    SmcTaskReport* pReport = ms_parrIndexToTaskReportPtr[ndxUdsTask];
    if(pReport == NULL)
    {
        pReport = new SmcTaskReport(ndxUdsTask, strIntName, strExtName);
        ms_parrIndexToTaskReportPtr[ndxUdsTask] = pReport;
        m_arrpSubTaskReports.Add(pReport);
    }
        smcASSERT(NULL != GetSubReport(ndxUdsTask));

    return pReport;
}
#endif // UNUSED_SMC_CODE


bool SmcTaskReport::AddSubReport(SmcTaskReport* pSubReport)
{
    size_t n = m_arrpSubTaskReports.GetCount();
    while(n--)
    {
        if(m_arrpSubTaskReports[n] == pSubReport)
        {
            return false; // already exists
        }
    }

    m_arrpSubTaskReports.Add(pSubReport);

    return true;
}


#ifdef UNUSED_SMC_CODE
SmcTaskReport* SmcTaskReport::GetSubReport(const int ndxUdsTask) const
{
    int n = m_arrpSubTaskReports.GetCount();
    while(n--)
    {
        if(ndxUdsTask == m_arrpSubTaskReports[n]->m_ndxUdsTask)
        {
            return m_arrpSubTaskReports[n];
        }
    }

    return NULL;
}
#endif // UNUSED_SMC_CODE


void SmcTaskReport::InitializeBuffer(UDS::UTL_UDSGlobalTaskList* pGlobalTaskList)
{
    std::unique_ptr<SharedMemory::lock> pSemLock;

    if(pGlobalTaskList == NULL)
    {
        // Get a new valid UDS::UTL_UDSTaskDesc pointer
        pSemLock.reset(new SharedMemory::lock);
        pGlobalTaskList = EV_CURTP->GetUDSGlobalTaskList();
    }
        smcASSERT(pGlobalTaskList);

    ClearBuffer();

    ms_maxGlobTaskLstNdx = pGlobalTaskList->GetNumberOfTaskDescs();

    int nSize = ms_maxGlobTaskLstNdx * sizeof(void*);

    ms_parrIndexToTaskReportPtr = (SmcTaskReport**)malloc(nSize);
    memset(ms_parrIndexToTaskReportPtr, 0, nSize);
}


void SmcTaskReport::ClearBuffer()
{
    free(ms_parrIndexToTaskReportPtr);
    ms_parrIndexToTaskReportPtr = NULL;
    ms_maxGlobTaskLstNdx = 0;
}


size_t SmcTaskReport::GetReportText(wxString& strReport, size_t nIndents, bool bUseInternalNames) const
{
    size_t i, n = m_sarrErrors.GetCount();
    size_t nErrorsCount = n;

    const int indentSize = 4;

    // Print task (or group) name
    wxString strPureIndent(' ', indentSize * nIndents);

    strReport << strPureIndent << GetTaskName(bUseInternalNames);

    // Print errors
    if(n)
    {
//        strReport << " - " << m_sarrErrors[0];
    
//        if(n > 1)
        {
//            wxString strListIndent(' ', indentSize * nIndents + m_strName.Length());
            wxString strListIndent(' ', 25);
            strListIndent << " - ";
            strListIndent = "\n" + strListIndent;

            for(i = 0;   i < n;   ++i)
            {
                strReport << strListIndent << m_sarrErrors[i];
            }
        }
    }


    strReport << "\n";

    // Add sub-reports if any
    n = m_arrpSubTaskReports.GetCount();
    for(i = 0;   i < n;   ++i)
    {
        nErrorsCount += m_arrpSubTaskReports[i]->GetReportText(strReport, nIndents +1, bUseInternalNames);
    }

    return nErrorsCount;
}


size_t SmcTaskReport::GetErrorsCount() const
{
    size_t nErrorsCount = m_sarrErrors.GetCount();;

    size_t n = m_arrpSubTaskReports.GetCount();
    for(size_t i = 0;   i < n;   ++i)
    {
        nErrorsCount += m_arrpSubTaskReports[i]->GetErrorsCount();
    }

    return nErrorsCount;
}


#ifdef UNUSED_SMC_CODE
SmcTaskDef* SmcTaskReport::GetTask() const
{
        smcASSERT(SmcGuiDataManager::GetInstance());
    if(m_ndxUdsTask >= 0)
    {
        return SmcGuiDataManager::GetInstance()->GetTaskFromUdsIndex(m_ndxUdsTask);
    }
    else if(m_ndxUdsTask == -1)
    {
        // Attention! Some filtered out tasks from global task list may have been not loaded
        // by the SmcGuiDataManager and NULL will be returned
        return SmcGuiDataManager::GetInstance()->GetTasksRoot();
    }

        smcASSERT(false);

    return NULL;
}
#endif // UNUSED_SMC_CODE


wxString SmcTaskReport::GetTaskName(bool bInternalName) const
{
    wxString strName;

    if(m_ndxUdsTask == -1)
    {
        strName = (bInternalName  ?  "root" : g_szTasksRootName);
    }
    else
    {
        strName = (bInternalName  ?  m_strIntName : m_strExtName);
    }

    return strName;
}


int CmpTaskReportOrder(SmcTaskReport** pTaskRep1, SmcTaskReport** pTaskRep2)
{
        smcASSERT(pTaskRep1  &&  *pTaskRep1);
        smcASSERT(pTaskRep2  &&  *pTaskRep2);
        smcASSERT((*pTaskRep1)->m_ndxUdsTask != (*pTaskRep2)->m_ndxUdsTask);

    return (*pTaskRep1)->m_ndxUdsTask - (*pTaskRep2)->m_ndxUdsTask;
}


void SmcTaskReport::Sort()
{
    size_t n = m_arrpSubTaskReports.GetCount();

    if(n > 0)
    {
        m_arrpSubTaskReports.Sort(CmpTaskReportOrder);

        while(n--)
        {
            m_arrpSubTaskReports[n]->Sort();
        }
    }
}


/////////////////////////////////////////////////////////////////////////////////////////////////
// SmcReportManager implementation


SmcReportManager* SmcReportManager::ms_pThis = NULL;


SmcReportManager::SmcReportManager(UDS::UTL_UDSGlobalTaskList* pGlobalTaskList)
   : m_bSorted(false)
{
    SmcTaskReport::InitializeBuffer(pGlobalTaskList);
    ms_pThis = this;

    m_pRoot = new SmcTaskReport(-1, "root", g_szTasksRootName);
}


SmcReportManager::~SmcReportManager()
{
    ms_pThis = NULL;
    delete m_pRoot;
    SmcTaskReport::ClearBuffer();
}


SmcTaskReport* SmcReportManager::GetTaskReport(const SmcTaskDef* pTask, bool bCreateIfNone)
{
        smcASSERT(pTask);

    if(pTask->IsRoot())
    {
        return m_pRoot;
    }

    int ndxUdsTask = pTask->GetUDSTaskIndex();

        smcASSERT(0 <= ndxUdsTask   &&   ndxUdsTask < SmcTaskReport::ms_maxGlobTaskLstNdx);
    
    SmcTaskReport* pTaskReport = SmcTaskReport::ms_parrIndexToTaskReportPtr[ndxUdsTask];
    if(pTaskReport == NULL)
    {
        if(bCreateIfNone)
        {
            pTaskReport = new SmcTaskReport(ndxUdsTask, pTask->GetIntName(), pTask->GetExtName());
            SmcTaskReport::ms_parrIndexToTaskReportPtr[ndxUdsTask] = pTaskReport;

                smcASSERT(pTask->GetParent());
            SmcTaskReport* pParent = GetTaskReport(pTask->GetParent(), true);

            pParent->AddSubReport(pTaskReport);
            m_bSorted = false;
        }
    }

    return pTaskReport;
}


void SmcReportManager::AddTaskReport(const SmcTaskDef* pTask, const char* szErrorStr)
{
        smcASSERT(pTask);

    SmcTaskReport* pTaskReport = GetTaskReport(pTask, true);
        smcASSERT(pTaskReport);

    pTaskReport->AddReportString(szErrorStr);
}


SmcTaskReport* SmcReportManager::GetTaskReport(int ndxUdsTask,
                                               UDS::UTL_UDSGlobalTaskList* pGlobalTaskList, 
                                               bool bCreateIfNone)
{
        smcASSERT(0 <= ndxUdsTask   &&   ndxUdsTask < SmcTaskReport::ms_maxGlobTaskLstNdx);

    SmcTaskReport* pTaskReport = SmcTaskReport::ms_parrIndexToTaskReportPtr[ndxUdsTask];
    if(pTaskReport == NULL   &&   bCreateIfNone)
    {
        std::unique_ptr<SharedMemory::lock> pSemLock;

        if(pGlobalTaskList == NULL)
        {
            // Get a new valid UDS::UTL_UDSTaskDesc pointer
            pSemLock.reset(new SharedMemory::lock);
            pGlobalTaskList = EV_CURTP->GetUDSGlobalTaskList();
        }
            smcASSERT(pGlobalTaskList);
            smcASSERT(pGlobalTaskList->GetTaskDesc(ndxUdsTask));

        const char* szIntName = pGlobalTaskList->GetTaskDesc(ndxUdsTask)->GetInternalName();
        const char* szExtName = pGlobalTaskList->GetTaskDesc(ndxUdsTask)->GetExternalName();

        pTaskReport = new SmcTaskReport(ndxUdsTask, szIntName, szExtName);
        SmcTaskReport::ms_parrIndexToTaskReportPtr[ndxUdsTask] = pTaskReport;

        const char* szName = pGlobalTaskList->GetTaskDesc(ndxUdsTask)->GetParent();

        SmcTaskReport* pParent;
        if(szName == NULL  ||  *szName == '\0'  ||  0 == ::wxStricmp(szName, "root"))
        {
            pParent = m_pRoot;
        }
        else
        {
            int ndx = pGlobalTaskList->GetTaskDescIndex(szName);
            if(ndx < 0)
            {
                pParent = m_pRoot;
            }
            else
            {
                pParent = GetTaskReport(ndx, pGlobalTaskList, true);
            }
        }
            smcASSERT(pParent);

        pParent->AddSubReport(pTaskReport);
        m_bSorted = false;
    }

    return pTaskReport;
}


void SmcReportManager::AddTaskReport(int udsTaskNdx, const char* szErrorStr, UDS::UTL_UDSGlobalTaskList* pGlobalTaskList)
{
        smcASSERT(0 <= udsTaskNdx   &&   udsTaskNdx < SmcTaskReport::ms_maxGlobTaskLstNdx);
    
    SmcTaskReport* pTaskReport = GetTaskReport(udsTaskNdx, pGlobalTaskList, true);
        smcASSERT(pTaskReport);
    
    pTaskReport->AddReportString(szErrorStr);
}


size_t SmcReportManager::GetWholeReport(wxString& strReport, bool bUseInternalNames)
{
    if(!m_bSorted)
    {
        m_pRoot->Sort();
        m_bSorted = true;
    }

    size_t nErrorsFound = m_pRoot->GetReportText(strReport, 0, bUseInternalNames);
//    if(nErrorsFound)
//    {
//        strReport = "Inconsistent records found in task definition XML files:\n\n" + strReport;
//    }

    return nErrorsFound;
}


size_t SmcReportManager::GetErrorsCount() const
{
    if(m_pRoot)
    {
        return m_pRoot->GetErrorsCount();
    }

    return 0;
}

//////////////////////////////////////////////////////////////////////////////////////
//   SmcTaskReportDlg  implementation

const int idCB_USE_INTERNAL_NAMES = RD_LAST_GUI_ID + 1;

IMPLEMENT_CLASS(SmcTaskReportDlg, wxReportDialog)
BEGIN_EVENT_TABLE(SmcTaskReportDlg, wxReportDialog)
    EVT_CHECKBOX(idCB_USE_INTERNAL_NAMES, SmcTaskReportDlg::OnUseInternalNames)
END_EVENT_TABLE()

SmcTaskReportDlg::SmcTaskReportDlg(const wxString& strDlgTitle, 
                                   const wxString& strReportHeader,
                                   SmcReportManager* pReportManager,
                                   bool  bUseInternalNamesInitially,
                                   wxWindow* pParent, 
                                   wxWindowID id,
                                   const wxPoint& pos,
                                   const wxSize& size)
    : wxReportDialog(strDlgTitle, pParent, id, pos, size) //, bOfferToSave, "Use internal names")
    , m_strReportHeader(strReportHeader)
    , m_pReportManager(pReportManager)
    , m_bUseInternalNames(bUseInternalNamesInitially)
{
    smcASSERT(pReportManager);
}


SmcTaskReportDlg::~SmcTaskReportDlg()
{
}


void SmcTaskReportDlg::Initialize()
{
        smcASSERT(m_pChkBoxUseIntNames);
    m_pChkBoxUseIntNames->SetValue(m_bUseInternalNames);
    CreateText();
}


void SmcTaskReportDlg::AddButtons(wxBoxSizer* pSzrButtons, bool bAddSaveToFileButton)
{
    m_pChkBoxUseIntNames = new wxCheckBox(this, idCB_USE_INTERNAL_NAMES, "Use internal names");
    pSzrButtons->Add(m_pChkBoxUseIntNames, 0, +wxEXPAND|wxALL, 5);

    pSzrButtons->Add(20, 20, 1, +wxEXPAND|wxALL, 5);

    wxReportDialog::AddButtons(pSzrButtons, bAddSaveToFileButton);
}


void SmcTaskReportDlg::OnUseInternalNames(wxCommandEvent& event)
{
    m_bUseInternalNames = m_pChkBoxUseIntNames->IsChecked();

    m_pTxtCtrl->Hide();

    CreateText();

    m_pTxtCtrl->ShowPosition(m_pTxtCtrl->XYToPosition(0,0));
    m_pTxtCtrl->Show(true);
}


void SmcTaskReportDlg::CreateText()
{
        smcASSERT(m_pReportManager);

    wxString strReport;
    m_pReportManager->GetWholeReport(strReport, m_bUseInternalNames);
    strReport = m_strReportHeader + strReport;

    m_pTxtCtrl->Clear();
    AddText(strReport);
}

//////////////////////////////////////////////////////////
//   SmcSlotEmptyPinSetDetector implementation


SmcSlotEmptyPinSetDetector* SmcSlotEmptyPinSetDetector::ms_pThis = NULL;

SmcSlotEmptyPinSetDetector::SmcSlotEmptyPinSetDetector()
{
    ms_pThis = this;
    Reset();
}


SmcSlotEmptyPinSetDetector::~SmcSlotEmptyPinSetDetector()
{
    ms_pThis = NULL;
}

// clears reported 'bad slots list'
void SmcSlotEmptyPinSetDetector::Reset()
{
    m_arrBadSlots.Empty();
}

// adds 'idSlot' to the 'bad slots list'. Returns total number of 'bad slots'
int SmcSlotEmptyPinSetDetector::ReportEmptySlot(const int idSlot)
{
    m_arrBadSlots.Add(idSlot);
    return m_arrBadSlots.GetCount();
}

// Checks if there are 'bad slots' detected. 
// If yes sends a message to a GUI to display the message
// Returns true if there were 'bad slots' to report
bool SmcSlotEmptyPinSetDetector::Check()
{
    if(m_arrBadSlots.IsEmpty())
    {
        return false;
    }

    wxString* pStrErr = new wxString(GetReport());

    wxCommandEvent evt(wxEVT_COMMAND_MENU_SELECTED, SMC::mnu_ReportBadSlotPins);
    evt.SetClientData(pStrErr);
        smcASSERT(SmcMainFrame::GetInstance());
    SmcMainFrame::GetInstance()->AddPendingEvent(evt);

    // pStrErr will be deleted when the event is processed in SmcMainFrame

    Reset();

    return true;
}

// For to use in wxArrayInt::Sort()
int cmpInt(int* n1, int* n2)
{
    return ( *n1 - *n2 );
}

// constructs and returns error message string
wxString SmcSlotEmptyPinSetDetector::GetReport()
{
    wxString strErr;

    size_t nBadSlots = m_arrBadSlots.GetCount();
    if(nBadSlots)
    {
        const char* szX;

        if(nBadSlots == 1)
        {
            strErr = wxString::Format("Slot: #%d", m_arrBadSlots[0]);
            szX = "it.";
        }
        else
        {
            m_arrBadSlots.Sort(cmpInt);

            strErr = "Slots: ";
            strErr << m_arrBadSlots[0];

            for(size_t i = 1;   i < nBadSlots;   ++i)
            {
                strErr << ", " << m_arrBadSlots[i];
            }
            szX = "them.";
        }
        strErr << "\n";
        strErr << "cannot be selected because no pins were\n"
                  "found in the adapterboard for " << szX << "\n";
        strErr << "Check ID EEPROM contents.\n";
    }

    return strErr;
}


