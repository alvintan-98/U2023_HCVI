#include "wx/wxprec.h"

#ifndef WX_PRECOMP
    #include "wx/wx.h"
#endif

#include <wx/image.h>
//#include <wx/grid.h>

//#include "SmcApplication.h"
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
#include "SmcTaskSelectionWnd.h"
#include "SmcTreeListCtrls.h"
#include "SmcTesterConfig.h"
#include "SmcPinFinder.h"
#include "SmcPreferencesDlg.h"
#include "SmcRoleManager.h"
#include "SmcAttributeDlg.h"


/*
SmcTaskDef* GetActiveTask_Level2()
{
    SmcTaskDef* pTask = NULL;

        smcASSERT(SmcTasksSessionTreeCtrl::GetInstance());

    // First check if we have a selected item in the session tree
    wxTreeItemId idSelItem = SmcTasksSessionTreeCtrl::GetInstance()->GetSelection();
    if(idSelItem.IsOk())
    {
        pTask = SmcTasksSessionTreeCtrl::GetInstance()->GetTaskDef(idSelItem);
    }
    else
    {
        wxArrayTreeItemIds arrSelItems;

        // Check if task selection window is shown and contains single selection among tasks
        if(SmcTaskSelWnd::GetInstance()  &&  SmcTaskSelWnd::GetInstance()->IsShown())
        {
                smcASSERT(SmcTaskSelWnd::GetInstance()->GetTasksChoiceTreeCtrl());

            if(0 < SmcTaskSelWnd::GetInstance()->GetTasksChoiceTreeCtrl()->GetSelections(arrSelItems))
            {
                if(1 == arrSelItems.GetCount())
                {
                    pTask == SmcTaskSelWnd::GetInstance()->GetTasksChoiceTreeCtrl()->GetTaskDef(arrSelItems[0]);
                        smcASSERT(pTask);
                }
            }
        }

        // If still not found see if Utility Selection Window is on and contines single selection
        if(pTask == NULL)
        {
            if(SmcUtilitySelWnd::GetInstance()  &&  SmcUtilitySelWnd::GetInstance()->IsShown())
            {
                    smcASSERT(SmcUtilitySelWnd::GetInstance()->GetUtilitiesChoiceTreeCtrl());

                if(0 < SmcUtilitySelWnd::GetInstance()->GetUtilitiesChoiceTreeCtrl()->GetSelections(arrSelItems))
                {
                    if(1 == arrSelItems.GetCount())
                    {
                        pTask == SmcUtilitySelWnd::GetInstance()->GetUtilitiesChoiceTreeCtrl()->GetTaskDef(arrSelItems[0]);
                            smcASSERT(pTask);
                    }
                }
            }
        }
    }

    // Just return what we finally got (may be NULL)
    return pTask;
}
*/
int GetCurrExpandSettings()
{
    if(Preferences::GetShowGroups())
        return -1;

    if(Preferences::GetExpColLevelRB())
        return (int)Preferences::GetExpandCollapsLevel();

    if(Preferences::GetExpandAll())
    {
        if(!Preferences::GetExpandAllCB())
        {
            return 1;  // That rediculous substitute for "expand to level 1"
        }
    }

    return -999; // To expand all
}


const char* SmcHwCfgTreeCtrl::ms_szLayoutName = "ConfigTreeList";
const char* SmcTasksChoiceTreeCtrl::ms_szLayoutName = "TaskChoiceTreeList";
const char* SmcUtilitiesChoiceTreeCtrl::ms_szLayoutName = "UtilityChoiceTreeList";
const char* SmcTasksSessionTreeCtrl::ms_szLayoutName = "MainSessionTreeList";

//////////////////////////////////////////////////////////////////////////////////////
// SmcHwCfgTreeCtrl implementation
int		SmcHwCfgTreeCtrl::m_Images[STATE_IMAGES_MAX] = 
{
    IMGID_NONE,             //  0  SI_NONE,            
    IMGID_EXPCAL,           //  1  SI_EXPCAL,          
    IMGID_FAILED,           //  2  SI_FAILED,          
    IMGID_EXP_FAIL,         //  3  SI_EXP_FAIL,        
    IMGID_CHK,              //  4  SI_CHK,             
    IMGID_EXPCAL_CHK,       //  5  SI_EXPCAL_CHK,      
    IMGID_FAILED_CHK,       //  6  SI_FAILED_CHK,      
    IMGID_EXP_FAIL_CHK,     //  7  SI_EXP_FAIL_CHK,    
	IMGID_CHK_SOME,         //  8  SI_CHK_SOME,         
	IMGID_EXPCAL_CHK_SOME,  //  9  SI_EXPCAL_CHK_SOME,  
	IMGID_FAILED_CHK_SOME,  // 10  SI_FAILED_CHK_SOME,  
	IMGID_EXP_FAIL_CHK_SOME,// 11  SI_EXP_FAIL_CHK_SOME 
    IMGID_CHK_SOME,         // 12  SI_CHK_SOME,        
    IMGID_EXPCAL_CHK_SOME,  // 13  SI_EXPCAL_CHK_SOME, 
    IMGID_FAILED_CHK_SOME,  // 14  SI_FAILED_CHK_SOME, 
    IMGID_EXP_FAIL_CHK_SOME // 15  SI_EXP_FAIL_CHK_SOME
};

int		SmcHwCfgTreeCtrl::m_StateImageMap[SmcInventoryEntry::STATES_MAX] = 
{
	SI_NONE,                //  0                                                               
    SI_EXPCAL,              //  1                                                     ST_EXP_CAL
	SI_FAILED,              //  2                                           ST_FAIL             
	SI_EXP_FAIL,            //  3                                           ST_FAIL | ST_EXP_CAL
	SI_NONE,                //  4                            ST_SOME_PINS                       
	SI_EXPCAL,              //  5                            ST_SOME_PINS           | ST_EXP_CAL
	SI_FAILED,              //  6                            ST_SOME_PINS | ST_FAIL             
	SI_EXP_FAIL,            //  7                            ST_SOME_PINS | ST_FAIL | ST_EXP_CAL
	SI_NONE,                //  8            ST_SOME_SLOTS                                      
	SI_EXPCAL,              //  9            ST_SOME_SLOTS                          | ST_EXP_CAL
	SI_FAILED,              // 10            ST_SOME_SLOTS                | ST_FAIL             
	SI_EXP_FAIL,            // 11            ST_SOME_SLOTS                | ST_FAIL | ST_EXP_CAL
	SI_NONE,                // 12            ST_SOME_SLOTS | ST_SOME_PINS                       
	SI_EXPCAL,              // 13            ST_SOME_SLOTS | ST_SOME_PINS           | ST_EXP_CAL
	SI_FAILED,              // 14            ST_SOME_SLOTS | ST_SOME_PINS | ST_FAIL             
	SI_EXP_FAIL,            // 15            ST_SOME_SLOTS | ST_SOME_PINS | ST_FAIL | ST_EXP_CAL
	SI_CHK,                 // 16   ST_CHK                                                      
	SI_EXPCAL_CHK,          // 17   ST_CHK                                          | ST_EXP_CAL
	SI_FAILED_CHK,          // 18   ST_CHK                                | ST_FAIL             
	SI_EXP_FAIL_CHK,        // 19   ST_CHK                                | ST_FAIL | ST_EXP_CAL
	SI_CHK_SOME,            // 20   ST_CHK                 | ST_SOME_PINS                       
	SI_EXPCAL_CHK_SOME,     // 21   ST_CHK                 | ST_SOME_PINS           | ST_EXP_CAL
	SI_FAILED_CHK_SOME,     // 22   ST_CHK                 | ST_SOME_PINS | ST_FAIL             
	SI_EXP_FAIL_CHK_SOME,   // 23   ST_CHK                 | ST_SOME_PINS | ST_FAIL | ST_EXP_CAL
	SI_CHK_SOME,            // 24   ST_CHK | ST_SOME_SLOTS                                      
	SI_EXPCAL_CHK_SOME,     // 25   ST_CHK | ST_SOME_SLOTS                          | ST_EXP_CAL
	SI_FAILED_CHK_SOME,     // 26   ST_CHK | ST_SOME_SLOTS                | ST_FAIL             
	SI_EXP_FAIL_CHK_SOME,   // 27   ST_CHK | ST_SOME_SLOTS                | ST_FAIL | ST_EXP_CAL
	SI_CHK_SOME,            // 28   ST_CHK | ST_SOME_SLOTS | ST_SOME_PINS                       
	SI_EXPCAL_CHK_SOME,     // 29   ST_CHK | ST_SOME_SLOTS | ST_SOME_PINS           | ST_EXP_CAL
	SI_FAILED_CHK_SOME,     // 30   ST_CHK | ST_SOME_SLOTS | ST_SOME_PINS | ST_FAIL             
	SI_EXP_FAIL_CHK_SOME    // 31   ST_CHK | ST_SOME_SLOTS | ST_SOME_PINS | ST_FAIL | ST_EXP_CAL
};

bool SmcHwCfgTreeCtrl::ms_bIsDeviceBasedHierarchy = IS_DEVICE_HIERARCHY_DEFAULT;

//IMPLEMENT_DYNAMIC_CLASS(SmcHwCfgTreeCtrl, wxChkTreeListCtrl);
//IMPLEMENT_CLASS(SmcHwCfgTreeCtrl, wxChkTreeListCtrl)
BEGIN_EVENT_TABLE(SmcHwCfgTreeCtrl, wxChkTreeListCtrl)
    EVT_TREE_ITEM_RIGHT_CLICK(SMC::ID_TSW_CFGTREE, SmcHwCfgTreeCtrl::OnItemRClick)
    EVT_SMC_SIGNAL_RAISED(wxID_ANY, SmcHwCfgTreeCtrl::OnSmcSignal)
    EVT_MENU(SMC::mnupCfg_Select,      SmcHwCfgTreeCtrl::OnMnuSelectSlots)
    EVT_MENU(SMC::mnupCfg_Unselect,    SmcHwCfgTreeCtrl::OnMnuUnselectSlots)
    EVT_MENU(SMC::mnupCfg_EditPins,    SmcHwCfgTreeCtrl::OnEditSlotPins)
    EVT_MENU(SMC::mnupCfg_EditAssociatedHwPins,    SmcHwCfgTreeCtrl::OnEditAssociatedHWPins)
    EVT_MENU(SMC::mnupCfg_Inventory,   SmcHwCfgTreeCtrl::OnShowInventoryInfo)
    EVT_MENU(SMC::mnupCfg_CompactView, SmcHwCfgTreeCtrl::OnCompactView)
    EVT_SMCTLC_ITEM_CHECK_CHANGING(SMC::ID_TSW_CFGTREE, SmcHwCfgTreeCtrl::OnItemCheckChanging)
    EVT_SMCTLC_ITEM_CHECK_CHANGED(SMC::ID_TSW_CFGTREE, SmcHwCfgTreeCtrl::OnItemCheckChanged)
    EVT_MENU_RANGE(SMC::mnupCfg_HierSlotBased, SMC::mnupCfg_HierInstrBased, SmcHwCfgTreeCtrl::OnHierTypeChange)
    EVT_UPDATE_UI_RANGE(SMC::mnupCfg_HierSlotBased, SMC::mnupCfg_HierInstrBased, SmcHwCfgTreeCtrl::UI_HierTypeChange)
END_EVENT_TABLE()

const char* g_szHierBaseTitle = "Hierarchy_Base";
const char* g_szHbInstrument = "Instrument";
const char* g_szHbConfiguration = "Configuration";


SmcHwCfgTreeCtrl::SmcHwCfgTreeCtrl(wxWindow* pParent, wxWindowID id, 
                                   const wxPoint& pos, const wxSize& size, wxConfigBase* pCfg)
    : wxChkTreeListCtrl(pParent, id, pos, size, 
                        wxTR_HAS_BUTTONS | wxTR_FULL_ROW_HIGHLIGHT |wxTR_LINES_AT_ROOT | wxTR_MULTIPLE)
//    , m_bIsDeviceBasedHierarchy(IS_DEVICE_HIERARCHY_DEFAULT)
{
    m_pHwCfgTreeImageList = new wxImageList(22, 16, true);
    m_pHwCfgTreeImageListWBox = new wxImageList(26, 16, true);

    for(int i = 0; i < STATE_IMAGES_MAX; i++)
    {
        m_pHwCfgTreeImageList->Add(GetTreeImage(m_Images[i]));
        m_pHwCfgTreeImageListWBox->Add(GetTreeImageWBox(m_Images[i]));
    }

    SetImageList( Preferences::GetUseOutlinedChecks() ? m_pHwCfgTreeImageListWBox : m_pHwCfgTreeImageList, 8);

    if(pCfg)
    {
        wxString strLayoutPath = pCfg->GetPath();
        strLayoutPath << "/" << SmcHwCfgTreeCtrl::ms_szLayoutName;

        pCfg->SetPath(strLayoutPath);

        pCfg->Read(g_szHierBaseTitle, &strLayoutPath, (IS_DEVICE_HIERARCHY_DEFAULT  ?  g_szHbInstrument : g_szHbConfiguration));
        ms_bIsDeviceBasedHierarchy = (0 == strLayoutPath.CmpNoCase(g_szHbInstrument));
    }

    //int debugDummy;
    /*debugDummy =*/ AddEtlcColumn("Inventory", pCfg, 200);
        //smcASSERT(keTree == debugDummy);
    /*debugDummy =*/ AddEtlcColumn("FRU", pCfg, 100);
        //smcASSERT(kePartNmb == debugDummy);
    /*debugDummy =*/ AddEtlcColumn("Serial Number", pCfg, 100);
        //smcASSERT(keSerNmb == debugDummy);

    RealizeColumns();
//    AddColumn("Inventory", pCfg, 200);
//    AddColumn("", pCfg, 100);
//    AddColumn("Serial Number", pCfg, 100);

//    SetColumnWidth(0, 200);
//    SetColumnWidth(1, 100);
//    SetColumnWidth(2, 100);
}


SmcHwCfgTreeCtrl::~SmcHwCfgTreeCtrl()
{
    delete m_pHwCfgTreeImageList;
    delete m_pHwCfgTreeImageListWBox;
}


SmcInventoryEntry* SmcHwCfgTreeCtrl::GetInventoryEntry(const wxTreeItemId& idTreeItem) const
{
 //   wxChkTreeItemData* pItemData = static_cast<wxChkTreeItemData*> (GetItemData(idTreeItem));
    SmcInventoryEntry* pEntry = static_cast<SmcInventoryEntry*>(GetItemClientPtr(idTreeItem));

    if(pEntry   &&   idTreeItem != pEntry->GetTreeItemId())
        pEntry = NULL;

    return pEntry;
}


#ifdef UNUSED_SMC_CODE
void SmcHwCfgTreeCtrl::SetInventoryEntry(const wxTreeItemId& idTreeItem, SmcInventoryEntry* pEntryPtr)
{
//    ChkTreeItemData* pItemData = static_cast<ChkTreeItemData*> (GetItemData(idTreeItem));
//    pItemData->SetPtr(pEntryPtr);
    SetItemClientPtr(idTreeItem, pEntryPtr);
}
#endif // UNUSED_SMC_CODE


int SmcHwCfgTreeCtrl::InitContents()
{
    DeleteRoot();

    SmcGuiDataManager* pDataManager = SmcGuiDataManager::GetInstance();
        smcASSERT(pDataManager);

    int retVal = 0;
    if(ms_bIsDeviceBasedHierarchy)
        retVal = pDataManager->BuildHwCfgTreeInstrTypeBase(this);
    else
        retVal = pDataManager->BuildHwCfgTreeSlotBase(this);

    UnselectCalInvolvedTasks();

    // TODO: Error processing, if necessary

    wxTreeItemId idRoot = GetRootItem();
    if(idRoot.IsOk())
    {
        if(ms_bIsDeviceBasedHierarchy   &&   0 <= GetCurrExpandSettings())
        {
            ExpandTillSpecifiedDepth(idRoot, 0);
        }
        else
        {
            ExpandAll(idRoot);
        }
    }
    return retVal;
}

// Unselect all calibration tasks for the all shared instruments (Slot-to-Slot),
// when instrument is unchecked in PMUser role.(SPR 155762)
void SmcHwCfgTreeCtrl::UnselectCalInvolvedTasks()
{
    if(SmcRoleManager::getInstance().IsFeatureAllowed(eCalibrationTasks))
    {
        if (m_uncheckedInstr.IsEmpty() )
            return;

        SmcGuiDataManager* pDataMan = SmcGuiDataManager::GetInstance();
        wxArrayInt arrTaskUdsIDs;
        size_t nTasks = pDataMan->GetSelectedTasksIndexes(arrTaskUdsIDs);

        SmcArrayTaskDefs arrpSelTasks;
        pDataMan->GetArrayTasksFromIDs(arrTaskUdsIDs, arrpSelTasks);
        smcASSERT(arrpSelTasks.GetCount() == arrTaskUdsIDs.GetCount());
        SmcArrayInstrTypes arrpHwTypes;
        size_t n = pDataMan->GetCalInvolvedInstruments(arrpSelTasks, arrpHwTypes);
        if(n > 1)
        {
            SmcInstrType* pInstrument;
            for(size_t i = 0; i < n; ++i) 
            {
                pInstrument = arrpHwTypes[i];
                if(m_uncheckedInstr.IsSameAs(pInstrument->GetNiceName())) {
                    // Now set selection state to 'false' for all calibration tasks we have
                    // for set of instruments we got in 'arrpHwTypes'
                    pDataMan->GetTasksRoot()->AdjustCalTasksSelection(arrpHwTypes, false);
                    break;
                }
            }
        }
    }
}

const char* SmcHwCfgTreeCtrl::DecideName(SmcInventoryEntry* pEntry)
{
    static wxString strName;
    
    if(0 <= pEntry->GetSlot())
    {
        strName = wxString::Format("Slot %d", pEntry->GetSlot());
    
        if(!ms_bIsDeviceBasedHierarchy)
        {
                smcASSERT(pEntry->GetInstrument());
            strName += " - ";
            strName += pEntry->GetInstrument()->GetNiceName();
        }
    }
    else if(0 <= pEntry->GetCage())
    {
        strName = wxString::Format("Cage %d", pEntry->GetCage());
    }
    else if(pEntry->GetInstrument())
    {
            smcASSERT(ms_bIsDeviceBasedHierarchy);
        strName = pEntry->GetInstrument()->GetNiceName(); // GetName();
    }
    else
    {
        // Root item
        strName = "Configuration";
    }
    
    return strName.c_str();
}


void SmcHwCfgTreeCtrl::AddEntry(SmcInventoryEntry* pEntry, SmcInventoryEntry* pParentEntry,
                                SmcInventoryEntry* pEntryToInsertAfter, bool bAppendAtBeginning)
{
    wxTreeItemId idItem;
    
    wxString strName = DecideName(pEntry);

    SmcInventoryEntry::EState state = pEntry->InitInvState();
    int idImage = GetImageIndex(state);

    if(pParentEntry)
    {
            smcASSERT(pParentEntry->GetTreeItemId().IsOk());
        if(bAppendAtBeginning)
        {
            idItem = InsertItem(pParentEntry->GetTreeItemId(), 0,
                                strName, idImage, idImage, pEntry->GetCheckState(), (void*)pEntry);
        }
        else if(pEntryToInsertAfter)
        {
                smcASSERT(pEntryToInsertAfter->GetTreeItemId().IsOk());
            idItem = InsertItem(pParentEntry->GetTreeItemId(), pEntryToInsertAfter->GetTreeItemId(),
                                strName, idImage, idImage, pEntry->GetCheckState(), (void*)pEntry);
        }
        else
        {
            idItem = AppendItem(pParentEntry->GetTreeItemId(), strName, idImage, idImage, 
                                pEntry->GetCheckState(), (void*)pEntry);
        }
    }
    else
    {
        idItem = AddRoot(strName, idImage, idImage, pEntry->GetCheckState(), (void*)pEntry);
    }

    pEntry->SetTreeItemId(idItem);
    SetItemText(idItem, 1, pEntry->GetPartNmb());
    SetItemText(idItem, 2, pEntry->GetSerialNmb());
    DoGreySomePinsItem(idItem, state);
}


void SmcHwCfgTreeCtrl::DetachSlots(const wxTreeItemId& id)   const
{
    if(id.IsOk())
    {
        SmcInventoryEntry* pEntry = GetInventoryEntry(id);
    
        if(pEntry)
        {
            pEntry->SetTreeItemId(SMC::smcEmptyTreeId);
        }
    
        wxTreeItemIdValue cookie;
        wxTreeItemId idChild = GetFirstChild(id, cookie);
        while(idChild.IsOk())
        {
            DetachSlots(idChild);
            idChild = GetNextChild(id, cookie);
        }
    }
}


void SmcHwCfgTreeCtrl::RemoveSlots(const SmcArraySlotEntries& arrpSlots)
{
    SmcGuiDataManager* pGuiDataMan = SmcGuiDataManager::GetInstance();
        smcASSERT(pGuiDataMan);

    SmcInventoryEntry* pSlot;
//    wxTreeItemIdValue cookie;
    wxTreeItemId idSlot, idParent;
    size_t n = arrpSlots.GetCount();
    while(n--)
    {
        pSlot = arrpSlots[n];
        idSlot = pSlot->GetTreeItemId();
            smcASSERT(idSlot.IsOk());
        DetachSlots(idSlot);

        idParent = GetItemParent(idSlot);
        Delete(idSlot);

        // Delete parent nodes up by tree if they got empty
        while(idParent.IsOk())
        {
            if(HasChildren(idParent))
            {
                break; // do not continue
            }

            // Delete empty node
            idSlot = GetItemParent(idParent);
            pSlot = GetInventoryEntry(idParent);
            DetachSlots(idParent);
            pGuiDataMan->DeleteHwNode(pSlot);
            Delete(idParent);
            idParent = idSlot;
        }
    }
}


void SmcHwCfgTreeCtrl::AddSlots(const SmcArraySlotEntries& arrpSlots)
{
    SmcGuiDataManager* pGuiDataMan = SmcGuiDataManager::GetInstance();
        smcASSERT(pGuiDataMan);

    pGuiDataMan->AddSlots(this, arrpSlots, ms_bIsDeviceBasedHierarchy);
}


void SmcHwCfgTreeCtrl::ChangeSlots(const SmcArraySlotEntries& arrpSlots)
{
    SmcGuiDataManager* pGuiDataMan = SmcGuiDataManager::GetInstance();
        smcASSERT(pGuiDataMan);

    wxString strName;
    SmcInventoryEntry* pSlot;
    wxTreeItemId idSlot;
    size_t n = arrpSlots.GetCount();
    for(size_t i = 0;   i < n;   ++i)
    {
        pSlot = arrpSlots[i];
        idSlot = pSlot->GetTreeItemId();
            smcASSERT(idSlot.IsOk());

        strName = DecideName(pSlot);
        SetItemText(idSlot, 0, strName);
        SetItemText(idSlot, 1, pSlot->GetPartNmb());
        SetItemText(idSlot, 2, pSlot->GetSerialNmb());
    }
}


void SmcHwCfgTreeCtrl::UpdateCheckState()
{
    SmcGuiDataManager* pGuiDataMan = SmcGuiDataManager::GetInstance();
        smcASSERT(pGuiDataMan);

    pGuiDataMan->UpdateHwCfgTreeCheckState(this);
}

SmcInventoryEntry::EState SmcHwCfgTreeCtrl::UpdateDeviceNodeIcons(const wxTreeItemId& id)
{
        smcASSERT(ms_bIsDeviceBasedHierarchy); // <-- the function designed only or this case

    SmcInventoryEntry::EState state = SmcInventoryEntry::ST_NONE;

    // Show combined icon at (non-root) device node level
    wxTreeItemIdValue cookie;
    wxTreeItemId idChild = GetFirstChild(id, cookie);

    if(idChild.IsOk())
    {
        while(idChild.IsOk())
        {
            state = SmcInventoryEntry::EState(state | UpdateDeviceNodeIcons(idChild));

            idChild = GetNextChild(id, cookie);
        }

        if(id != GetRootItem() && (((state & GetItemState(id)) & SmcInventoryEntry::ST_PURE) ^ SmcInventoryEntry::ST_PURE))
        {
            SetItemPureState(id, state);
        }
    }
    else
    {
        state = GetItemState(id);
    }

    return state;
}

void SmcHwCfgTreeCtrl::UpdateChkState(const wxTreeItemId& id)  
{ 
    SmcInventoryEntry::EState oldState = GetItemState(id) ;

    wxTreeItemIdValue cookie;
    wxTreeItemId idChild = GetFirstChild(id, cookie);

    if(idChild.IsOk())
    {
		SmcInventoryEntry::EState state = SmcInventoryEntry::ST_NONE;

        while(idChild.IsOk())
        {
			UpdateChkState(idChild);

            SmcInventoryEntry::EState childState = GetItemState(idChild);

			if (childState & SmcInventoryEntry::ST_CHK)
				state = SmcInventoryEntry::EState (state | SmcInventoryEntry::ST_CHK);
			else if (state & SmcInventoryEntry::ST_CHK)
				state = SmcInventoryEntry::EState (state | SmcInventoryEntry::ST_SOME_SLOTS);

			if ((state & SmcInventoryEntry::ST_CHK) && (childState & SmcInventoryEntry::ST_SOME_PINS))
				state = SmcInventoryEntry::EState (state | SmcInventoryEntry::ST_SOME_PINS);

            idChild = GetNextChild(id, cookie);
        }

		state = SmcInventoryEntry::EState( state | ( oldState & ~(  SmcInventoryEntry::ST_CHK 
																   | SmcInventoryEntry::ST_SOME_SLOTS 
																   | SmcInventoryEntry::ST_SOME_PINS ) ) );
		
		
        if( oldState ^ state )
            SetItemState(id, state);
    }
}



void SmcHwCfgTreeCtrl::SaveLayout(const char* szName, wxConfigBase* pCfg) const
{
    if(pCfg)
    {
        wxString strPath = pCfg->GetPath();

        // Call base class SaveLayout() to save columns layout
        wxExtTreeListCtrl::SaveLayout(szName, pCfg);

        // Write hierarchy base choice
        strPath << '/' << szName;
        pCfg->SetPath(strPath);
        pCfg->Write(g_szHierBaseTitle, (ms_bIsDeviceBasedHierarchy   ?   g_szHbInstrument : g_szHbConfiguration));
    }
}


size_t SmcHwCfgTreeCtrl::GetChildSlots(const wxTreeItemId& id, SmcArraySlotEntries& arrpSlots, bool bRecoursive) const
{
    size_t nSlotsFound = 0;
    SmcInventoryEntry* pHwEntry;

    wxTreeItemIdValue cookie;
    wxTreeItemId idChild = GetFirstChild(id, cookie);

    while(idChild.IsOk())
    {
        pHwEntry = GetInventoryEntry(idChild);

        if(pHwEntry->IsSlot())
        {
            arrpSlots.Add(pHwEntry);
            ++nSlotsFound;
        }
        else if(bRecoursive)
        {
            nSlotsFound += GetChildSlots(idChild, arrpSlots, true);
        }

        idChild = GetNextChild(id, cookie);
    }

    return nSlotsFound;
}


void SmcHwCfgTreeCtrl::SetAllSubslotsSelectionState(const wxTreeItemId& id, bool bState) const
{
    SmcInventoryEntry* pHwEntry = GetInventoryEntry(id);

    if(pHwEntry->IsSlot())
    {
        pHwEntry->Select(bState);
    }
    else
    {
        SmcArraySlotEntries arrpSlots;
        size_t nSlots = GetChildSlots(id, arrpSlots, true);
        while(nSlots--)
        {
                smcASSERT(arrpSlots[nSlots]->IsSlot());
            arrpSlots[nSlots]->Select(bState);
        }
    }
}


void SmcHwCfgTreeCtrl::SetSelectedItemsCheckState(bool bState)
{
    SmcInventoryEntry* pHwEntry = NULL;
    wxArrayTreeItemIds arrSelecteds;
    size_t i, nSelected = GetSelections(arrSelecteds);

    for(i = 0;   i < nSelected;   ++i)
    {
        pHwEntry = GetInventoryEntry(arrSelecteds[i]);
        if(pHwEntry->IsSlot())
        {
            pHwEntry->Select(bState);
        }
        else if(nSelected == 1   ||   !IsExpanded(arrSelecteds[i]))
        {
            SetAllSubslotsSelectionState(arrSelecteds[i], bState);
        }
        // Do nothing to expanded nodes
    }
}


#ifdef UNUSED_SMC_CODE
void SmcHwCfgTreeCtrl::OnClose(wxCloseEvent& event)
{
    DetachSlots(GetRootItem());

    event.Skip();
}
#endif // UNUSED_SMC_CODE


void SmcHwCfgTreeCtrl::OnSmcSignal(wxSmcSignalEvent& event)
{
//        smcASSERT((smcSig_InstrSelectionChanged | smcSig_TaskSelectionChanged)  &  event.GetSignalType());
        smcASSERT(SmcGuiDataManager::GetInstance());

    if(smcSig_HwCofigChanged  &  event.GetSignalType())
    {
        const wxArrayInt* parrDiffMasks = NULL;
        if(ms_bIsDeviceBasedHierarchy)
        {
            // In device based hierarchy pick out from array of changed slots those which
            // changed instrument type (loadboards), make these slot be removed first then
            // added as a new one.

            const SmcArraySlotEntries& arrpSlotsChanged = event.GetSlotsChanged(parrDiffMasks);
            SmcArraySlotEntries arrpRemoved;
            SmcArraySlotEntries arrpAdded;
            SmcArraySlotEntries arrpChanges;
            size_t i, n = arrpSlotsChanged.GetCount();
                smcASSERT(parrDiffMasks  &&  n == parrDiffMasks->GetCount());
            for(i = 0;   i < n;   ++i)
            {
                // Move all slots with changed instrument type to 'added'
                    smcASSERT(0 == (0x03  &  parrDiffMasks->Item(i)));
                if(0 != (0x04  &  parrDiffMasks->Item(i)))
                {
                    arrpAdded.Add(arrpSlotsChanged[i]);
                    arrpRemoved.Add(arrpSlotsChanged[i]);
                }
                else
                {
                    arrpChanges.Add(arrpSlotsChanged[i]);
                }
            }

            const SmcArraySlotEntries& arrpSlotsRemoved = event.GetSlotsRemoved();
            n = arrpSlotsRemoved.GetCount();
            for(i = 0;   i < n;   ++i)
            {
                arrpRemoved.Add(arrpSlotsRemoved[i]);
            }
            RemoveSlots(arrpRemoved);

            const SmcArraySlotEntries& arrpSlotsAdded = event.GetSlotsAdded();
            n = arrpSlotsAdded.GetCount();
            for(i = 0;   i < n;   ++i)
            {
                arrpAdded.Add(arrpSlotsAdded[i]);
            }
            AddSlots(arrpAdded);

            ChangeSlots(arrpChanges);
        }
        else
        {
            RemoveSlots(event.GetSlotsRemoved());
            AddSlots(event.GetSlotsAdded());
            ChangeSlots(event.GetSlotsChanged(parrDiffMasks));
        }

        UpdateCheckState();
        UpdateNodeIconsCheckState(GetRootItem());
    }
    else if(smcSig_SlotSelectionChanged  &  event.GetSignalType())
    {
        InitContents();
            smcASSERT(SmcSlotEmptyPinSetDetector::GetInstance());
        SmcSlotEmptyPinSetDetector::GetInstance()->Check();
    }

    if(smcSig_OptionsChanged  &  event.GetSignalType())
    {
        if(smcOpt_TreeImage  &  event.GetOptionsChanged())
        {
            SetImageList(Preferences::GetUseOutlinedChecks() ? m_pHwCfgTreeImageListWBox : m_pHwCfgTreeImageList, 0);
        }
    }
}


void SmcHwCfgTreeCtrl::OnItemCheckChanging(wxChkTreeListCtrlEvent& event)
{
        smcASSERT(event.GetItem().IsOk());

    if(!SmcRoleManager::getInstance().IsFeatureAllowed(eHwConfigModif))
    {
        event.Veto();
    }
    else
    {
        event.Skip();
    }
}


void SmcHwCfgTreeCtrl::OnItemCheckChanged(wxChkTreeListCtrlEvent& event)
{
        smcASSERT(event.GetItem().IsOk());
    SmcInventoryEntry* pEntry = GetInventoryEntry(event.GetItem());
        smcASSERT(pEntry);
        smcASSERT(pEntry->GetTreeItemId() == event.GetItem());
    if(pEntry->IsSlot())
    {
        pEntry->Select(event.GetChkState());
        if (wxCHK_UNCHECKED == event.GetChkState() ) {
            m_uncheckedInstr = pEntry->GetInstrument()->GetNiceName();
        }
        else
        {
            m_uncheckedInstr = "";
        }
    }
}


void SmcHwCfgTreeCtrl::OnItemRClick(wxTreeEvent& event)
{
    wxMenu menu("");

//    menu.Append(SMC::mnupCfg_Inventory, "Inventory info", "Show Inventory info (?)");
    if(ms_bIsDeviceBasedHierarchy   &&   event.GetItem() == GetRootItem())
    {
        if(IsExpandedToAll(event.GetItem()))
        {
            menu.Append(SMC::mnupCfg_CompactView, "Compact View", "Expand to only device names");
        }
        else
        {
            menu.Append(SMC::mnupCfg_CompactView, "Expand All", "Expand all nodes");
        }
    }

    menu.Append(SMC::mnupCfg_EditPins,  "Edit pins...", "Select pins");
    menu.Append(SMC::mnupCfg_EditAssociatedHwPins,  "Edit associated HW pins...", "Select associated HW pins");
    menu.AppendSeparator();

    wxArrayTreeItemIds arrSelecteds;
    size_t nSelected = GetSelections(arrSelecteds);

    //SmcInventoryEntry* pHwEntry = NULL;
    wxString strEntry;
    if(nSelected == 1)
    {
            smcASSERT(event.GetItem() == arrSelecteds[0]);

        //pHwEntry = GetInventoryEntry(event.GetItem());
        if(event.GetItem() == GetRootItem())
            strEntry += "all slots";
        else
        {
            if(HasChildren(event.GetItem()))
            {
                strEntry << "All slots in \"" << GetItemText(event.GetItem()) << "\"";
            }
            else
            {
                strEntry << "\"" << GetItemText(event.GetItem()) << "\"";
            }
        }
    }

    // Decide enabled state of "Select" and "Unselect" items
    bool bEnableSelect = false;
    bool bEnableUnselect = false;
    if(nSelected == 1)
    {
        bEnableSelect = (wxCHK_CHECKED != GetCheckState(arrSelecteds[0]));
        bEnableUnselect = (wxCHK_UNCHECKED != GetCheckState(arrSelecteds[0]));
    }
    else
    {
        size_t canSkipMask = 0x00;
        for(size_t i = 0;   i < nSelected;   ++i)
        {
            if(!IsExpanded(arrSelecteds[i]))
            {
                if(wxCHK_UNCHECKED != GetCheckState(arrSelecteds[i]))
                {
                    bEnableUnselect = true;
                    canSkipMask |= 0x01;
                }
                else
                {
                    bEnableSelect = true;
                    canSkipMask |= 0x10;
                }
    
                if(canSkipMask == 0x11)
                {
                    // Both state are true. No need for farther checking
                    break;
                }
            }
        }
    }

    menu.Append(SMC::mnupCfg_Select,  "Select "   + strEntry,  "Select");
    menu.Append(SMC::mnupCfg_Unselect, "Unselect " + strEntry,  "Unselect");

    menu.Enable(SMC::mnupCfg_Select,  bEnableSelect);
    menu.Enable(SMC::mnupCfg_Unselect, bEnableUnselect);
    menu.AppendSeparator();


    wxMenu* subMnuHierarchy = new wxMenu("");
    subMnuHierarchy->AppendRadioItem(SMC::mnupCfg_HierSlotBased,  "by Slot", "");
    subMnuHierarchy->AppendRadioItem(SMC::mnupCfg_HierInstrBased, "by Instrument", "");

    menu.AppendSubMenu(subMnuHierarchy, "Hierarchy", "Which hierarchy to create...");


//    wxTreeItemId idSel = event.GetItem();
    wxTreeItemId idItem = GetSelection();
    bool bEnableEditPins = false;
    bool bEnableEditAssocHwPins = false;
    if(idItem.IsOk() && SmcRoleManager::getInstance().IsFeatureAllowed(eAllowEditPins))
    {
        SmcInventoryEntry* pEntry = GetInventoryEntry(idItem);
            smcASSERT(pEntry);
        bEnableEditAssocHwPins = true;

        if(pEntry->IsSlot())
        {
            unsigned int uiCage = pEntry->GetCage();
            unsigned int uiSlot = pEntry->GetSlot();
            bEnableEditPins = SmcTesterConfig::getInstance().isSlotSelected(uiCage, uiSlot);
        }
    }
    menu.Enable(SMC::mnupCfg_EditPins, bEnableEditPins);
    menu.Enable(SMC::mnupCfg_EditAssociatedHwPins, bEnableEditAssocHwPins);
    //menu.AppendSeparator();

    wxPoint pt = ScreenToClient(::wxGetMousePosition());
    PopupMenu(&menu, pt.x, pt.y);
}


void SmcHwCfgTreeCtrl::OnMnuSelectSlots(wxCommandEvent& event)
{
    SetSelectedItemsCheckState(true);
    // If 'bad' slots detected SmcSlotEmptyPinSetDetector::Check() will be called 
    // from OnSmcSignal() 
}


void SmcHwCfgTreeCtrl::OnMnuUnselectSlots(wxCommandEvent& event)
{
    SetSelectedItemsCheckState(false);
}


void SmcHwCfgTreeCtrl::OnEditSlotPins(wxCommandEvent& event)
{
    wxTreeItemId idItem = GetSelection();
    bool bEnableEditPins = false;
    if(idItem.IsOk())
    {
        SmcInventoryEntry* pEntry = GetInventoryEntry(idItem);
            smcASSERT(pEntry);
        if(pEntry->IsSlot())
        {
            unsigned int uiCage = pEntry->GetCage();
            unsigned int uiSelSlot = pEntry->GetSlot();
            wxString strSlotPinGrp;
            wxArrayString arrSlotPins;
            wxString strOldSelPins, strSelPins;
            if(!SmcTesterConfig::getInstance().getSelSlotPins(uiCage, uiSelSlot, strSlotPinGrp, arrSlotPins, strSelPins))
            {
                wxMessageBox("There is no Pin group defined for slot: " + wxString::Format("%d",uiSelSlot), "Pin Selection Error:",wxOK | wxICON_ERROR,this);
                return;
            }
 
			strOldSelPins = strSelPins;

            // create the dialog from UnisonPinFinder subclass
            if ( ewPinFinder( this, strSlotPinGrp, arrSlotPins, strSelPins) == wxID_OK && !strOldSelPins.IsSameAs(strSelPins)) {
        
                //std::cout<<std::endl;
                //std::cout<<" Selected pins for slot : " << uiSelSlot <<std::endl;
                //std::cout<<"   " << strSelPins <<std::endl;

                wxString strError;
                if(!verifySelPin(strSlotPinGrp, arrSlotPins, strSelPins, strError))
                {
                    strError = strSelPins + "\n\nInvalid pin expression:  " + strError; 
                    wxMessageBox(strError,"Pin Selection Error:",wxOK | wxICON_ERROR,this);
                    return;
                }

				SmcInventoryEntry::EState state = SmcTesterConfig::getInstance().setSelSlotPinSel(uiCage, uiSelSlot, strSelPins) 
										? pEntry->RemoveInvState(SmcInventoryEntry::ST_SOME_PINS)
										: pEntry->AddInvState(SmcInventoryEntry::ST_SOME_PINS);

				SetItemState(idItem,state);
				UpdateNodeIconsCheckState(GetRootItem());
            }
        }
    }
    return;
}


void SmcHwCfgTreeCtrl::OnEditAssociatedHWPins(wxCommandEvent& event)
{
    // It is now just a repeat of regular HW type pin selection dialog. Should be adjusted for associated pins.

    wxTreeItemId idItem = GetSelection();
    bool bEnableEditPins = false;
    if(idItem.IsOk())
    {
        SmcInventoryEntry* pEntry = GetInventoryEntry(idItem);
            smcASSERT(pEntry);
        if(pEntry->IsSlot())
        {
            unsigned int uiCage = pEntry->GetCage();
            unsigned int uiSelSlot = pEntry->GetSlot();
            wxString strSlotPinGrp;
            wxArrayString arrSlotPins;
            wxString strOldSelPins, strAssocHwPins;
            if(!SmcTesterConfig::getInstance().getSelAssociatedPins(uiCage, uiSelSlot, strSlotPinGrp, arrSlotPins, strAssocHwPins))
            {
                wxMessageBox("There is no Pin group defined for slot: " + wxString::Format("%d",uiSelSlot), "Pin Selection Error:",wxOK | wxICON_ERROR,this);
                return;
            }

//            SmcInstrType* pInstrumentType = GetInstrument();
//                smcASSERT(pInstrumentType);

//			strOldSelPins = strAssocHwPins = pInstrumentType->GetSelectedAssociatedPins();

            // create the dialog from UnisonPinFinder subclass
            if ( ewPinFinder( this, strSlotPinGrp, arrSlotPins, strAssocHwPins) == wxID_OK    &&    !strOldSelPins.IsSameAs(strAssocHwPins)) 
            {
                //std::cout<<std::endl;
                //std::cout<<" Selected pins for slot : " << uiSelSlot <<std::endl;
                //std::cout<<"   " << strSelPins <<std::endl;

                wxString strError;
                if(!verifySelPin(strSlotPinGrp, arrSlotPins, strAssocHwPins, strError))
                {
                    strError = strAssocHwPins + "\n\nInvalid pin expression:  " + strError; 
                    wxMessageBox(strError,"Pin Selection Error:",wxOK | wxICON_ERROR,this);
                    return;
                }

                SmcTesterConfig::getInstance().setSelAssocHwPins(uiCage, uiSelSlot, strAssocHwPins);

//				SmcInventoryEntry::EState state = SmcTesterConfig::getInstance().setSelAssocHwPins(uiCage, uiSelSlot, strSelPins);
//										? pEntry->RemoveInvState(SmcInventoryEntry::ST_SOME_PINS)
//										: pEntry->AddInvState(SmcInventoryEntry::ST_SOME_PINS);

//				SetItemState(idItem,state);
//				UpdateNodeIconsCheckState(GetRootItem());
            }
        }
    }
    return;
}


void SmcHwCfgTreeCtrl::OnShowInventoryInfo(wxCommandEvent& event)
{
    ::wxMessageBox("Not implemented yet");
}


void SmcHwCfgTreeCtrl::OnHierTypeChange(wxCommandEvent& event)
{
        smcASSERT(SmcGuiDataManager::GetInstance());

    int menuID = event.GetId();
    bool bChanged = false;

    if(menuID == SMC::mnupCfg_HierSlotBased   &&   ms_bIsDeviceBasedHierarchy)
    {
        bChanged = true;
        SmcGuiDataManager::GetInstance()->BuildHwCfgTreeSlotBase(this);
            smcASSERT(!ms_bIsDeviceBasedHierarchy);
    }
    else if(menuID == SMC::mnupCfg_HierInstrBased   &&   !ms_bIsDeviceBasedHierarchy)
    {
        bChanged = true;
        ms_bIsDeviceBasedHierarchy = true;
        SmcGuiDataManager::GetInstance()->BuildHwCfgTreeInstrTypeBase(this);
            smcASSERT(ms_bIsDeviceBasedHierarchy);
    }

    if(bChanged)
    {
        wxTreeItemId idRoot = GetRootItem();
        if(idRoot.IsOk())
        {
            if(ms_bIsDeviceBasedHierarchy   &&   0 <= GetCurrExpandSettings())
            {
                ExpandTillSpecifiedDepth(idRoot, 0);
            }
            else
            {
                ExpandAll(idRoot);
            }
        }
    }
}


void SmcHwCfgTreeCtrl::UI_HierTypeChange(wxUpdateUIEvent& event)
{
    int menuID = event.GetId();
    if(menuID == SMC::mnupCfg_HierSlotBased)
    {
        event.Check(!ms_bIsDeviceBasedHierarchy);
    }
    else
    {
            smcASSERT(menuID == SMC::mnupCfg_HierInstrBased);
        event.Check(ms_bIsDeviceBasedHierarchy);
    }
}


void SmcHwCfgTreeCtrl::OnCompactView(wxCommandEvent& event)
{
    wxTreeItemId item = GetRootItem();
        smcASSERT(item.IsOk());
        smcASSERT(ms_bIsDeviceBasedHierarchy);

    if(IsExpandedToAll(item))
    {
        wxTreeItemIdValue cookie;
        wxTreeItemId idChild = GetFirstChild(item, cookie);

        if(idChild.IsOk())
        {
            do
            {
                CollapseAll(idChild);

                idChild = GetNextChild(item, cookie);

            } while(idChild.IsOk());
        }

            smcASSERT(IsExpanded(item));
    }
    else
    {
        ExpandAll(item);
    }

}

int SmcHwCfgTreeCtrl::GetCheckState(const wxTreeItemId& id) const
{
    if(id.IsOk())
    {
        SmcInventoryEntry::EState state = GetInventoryEntry(id)->GetInvState(); 

        return state & SmcInventoryEntry::ST_CHK ? wxCHK_CHECKED : wxCHK_UNCHECKED;
    }
    return wxCHK_UNDETERMINED;
}

bool SmcHwCfgTreeCtrl::AdjustChkedImageId(const wxTreeItemId& id, int checkState)
{
    SmcInventoryEntry* inv = GetInventoryEntry(id) ;
	SmcInventoryEntry::EState state = inv->GetInvState();

    if(checkState == wxCHK_CHECKED)
		state = SmcInventoryEntry::EState((state | SmcInventoryEntry::ST_CHK) & ~SmcInventoryEntry::ST_SOME_SLOTS);
	else if(checkState == wxCHK_UNCHECKED)
		state = SmcInventoryEntry::EState(state & ~(SmcInventoryEntry::ST_CHK | SmcInventoryEntry::ST_SOME_SLOTS));
	else
		state = SmcInventoryEntry::EState(state | SmcInventoryEntry::ST_CHK | SmcInventoryEntry::ST_SOME_SLOTS);

	inv->SetInvState(state);

    // Set new image
    int idPrevImage = GetItemImage(id);
    int idNewImage = GetImageIndex(state);

        smcASSERT(idNewImage < GetImageList()->GetImageCount());

    if(idNewImage != idPrevImage)
    {
        SetItemImage(id, idNewImage, wxTreeItemIcon_Normal);
        SetItemImage(id, idNewImage, wxTreeItemIcon_Selected);
        return true;
    }

    return false;
}

void SmcHwCfgTreeCtrl::DoGreySomePinsItem(const wxTreeItemId& id, SmcInventoryEntry::EState state)
{
	if ( (state & SmcInventoryEntry::ST_SOME_PINS)  || (state & SmcInventoryEntry::ST_SOME_SLOTS))
		SetItemTextColour(id,wxColour(0x80, 0x80, 0x80));// grey color
	else
		SetItemTextColour(id,*wxBLACK);
}



void SmcHwCfgTreeCtrl::SetItemPureState(const wxTreeItemId& id, SmcInventoryEntry::EState state)
{
	SmcInventoryEntry::EState oldState = GetItemState(id);

	state = SmcInventoryEntry::EState( (oldState & SmcInventoryEntry::ST_CHK) | (state & SmcInventoryEntry::ST_PURE));
	SetItemState(id, state);
}

void  SmcHwCfgTreeCtrl::SetItemState(const wxTreeItemId& id, SmcInventoryEntry::EState state) 
{ 
	int image = GetImageIndex(state);
	SmcInventoryEntry* pEntry = GetInventoryEntry(id);

	pEntry->SetInvState(state);

	SetItemImage(id, image, wxTreeItemIcon_Normal);
	SetItemImage(id, image, wxTreeItemIcon_Selected);
	DoGreySomePinsItem(id, state);
}

wxTreeItemId SmcHwCfgTreeCtrl::AddRoot(const wxString& text, int pureImage, int pureSelImage, 
                                        const int initialCheckState, void* pClientData)
{
    return wxTreeListCtrl::AddRoot(text, pureImage, pureSelImage, 
                               static_cast<wxTreeItemData*>(new wxChkTreeItemData(pClientData)));
}


wxTreeItemId SmcHwCfgTreeCtrl::AppendItem(const wxTreeItemId& parent, const wxString& text, 
                                           int pureImage, int pureSelImage, 
                                           const int initialCheckState, void* pClientData)
{
    return wxTreeListCtrl::AppendItem(parent, text, pureImage, pureSelImage,
                               static_cast<wxTreeItemData*>(new wxChkTreeItemData(pClientData)));
}


wxTreeItemId SmcHwCfgTreeCtrl::InsertItem(const wxTreeItemId& parent, const wxTreeItemId& previous, 
                                           const wxString& text, int pureImage, int pureSelImage, 
                                           const int initialCheckState, void* pClientData)
{
    return wxTreeListCtrl::InsertItem(parent, previous, text, pureImage, pureSelImage,
                               static_cast<wxTreeItemData*>(new wxChkTreeItemData(pClientData)));
}


wxTreeItemId SmcHwCfgTreeCtrl::InsertItem(const wxTreeItemId& parent, size_t indexBefore, 
                                           const wxString& text, int pureImage, int pureSelImage, 
                                           const int initialCheckState, void* pClientData)
{
    return wxTreeListCtrl::InsertItem(parent, indexBefore, text, pureImage, pureSelImage,
                               static_cast<wxTreeItemData*>(new wxChkTreeItemData(pClientData)));
}



///////////////////////////////////////////////////////////////////////////////////////
// SmcLoadbrdTreeCtrl implementation

const char* SmcLoadbrdTreeCtrl::ms_szLayoutName = "LoadboardsList";

IMPLEMENT_CLASS(SmcLoadbrdTreeCtrl, wxChkTreeListCtrl)
BEGIN_EVENT_TABLE(SmcLoadbrdTreeCtrl, wxChkTreeListCtrl)
//    EVT_TREE_ITEM_RIGHT_CLICK(SMC::ID_TSW_LBRDTREE, SmcLoadbrdTreeCtrl::OnItemRClick)
    EVT_SMC_SIGNAL_RAISED(wxID_ANY, SmcLoadbrdTreeCtrl::OnSmcSignal)
//    EVT_MENU(SMC::mnupCfg_CompactView, SmcHwCfgTreeCtrl::OnCompactView)
//    EVT_SMCTLC_ITEM_CHECK_CHANGING(SMC::ID_TSW_LBRDTREE, SmcLoadbrdTreeCtrl::OnItemCheckChanging)
    EVT_SMCTLC_ITEM_CHECK_CHANGED(SMC::ID_TSW_LBRDTREE, SmcLoadbrdTreeCtrl::OnItemCheckChanged)
END_EVENT_TABLE()


SmcLoadbrdTreeCtrl::SmcLoadbrdTreeCtrl(wxWindow* pParent, wxWindowID id, 
                                       const wxPoint& pos, const wxSize& size, wxConfigBase* pCfg)
    : wxChkTreeListCtrl(pParent, id, pos, size, 
                        wxTR_HAS_BUTTONS | wxTR_FULL_ROW_HIGHLIGHT | wxTR_MULTIPLE)
//    , m_bIsDeviceBasedHierarchy(IS_DEVICE_HIERARCHY_DEFAULT)
{
    SetImageList(SmcMainFrame::GetInstance()->GetTreeImgListOfSelectedType(), 8);

    if(pCfg)
    {
        wxString strLayoutPath = pCfg->GetPath();
        strLayoutPath << "/" << SmcLoadbrdTreeCtrl::ms_szLayoutName;

        pCfg->SetPath(strLayoutPath);
    }

//    int debugDummy = 
    AddEtlcColumn("Loadboards", pCfg, 200);
//        smcASSERT(keTree == debugDummy);
//    debugDummy = AddEtlcColumn("Part Number", pCfg, 100);
//        smcASSERT(kePartNmb == debugDummy);
//    debugDummy = AddEtlcColumn("Serial Number", pCfg, 100);
//        smcASSERT(keSerNmb == debugDummy);

    RealizeColumns();
}


SmcLoadbrdTreeCtrl::~SmcLoadbrdTreeCtrl()
{
}


SmcLoadboardType* SmcLoadbrdTreeCtrl::GetLoadboardType(const wxTreeItemId& idTreeItem) const
{
    SmcLoadboardType* pLoadboard = static_cast<SmcLoadboardType*>(GetItemClientPtr(idTreeItem));

    if(pLoadboard   &&   idTreeItem != pLoadboard->GetTreeItemId())
        pLoadboard = NULL;

    return pLoadboard;
}


#ifdef UNUSED_SMC_CODE
void SmcLoadbrdTreeCtrl::SetLoadboardType(const wxTreeItemId& idTreeItem, SmcLoadboardType* pLoadboard)
{
    SetItemClientPtr(idTreeItem, pLoadboard);
}
#endif // UNUSED_SMC_CODE


int SmcLoadbrdTreeCtrl::InitContents()
{
    DeleteRoot();

    SmcGuiDataManager* pDataManager = SmcGuiDataManager::GetInstance();
        smcASSERT(pDataManager);

    DetachLoadboards();

    wxTreeItemId idRoot = GetRootItem();
    if(idRoot.IsOk())
    {
        DeleteChildren(idRoot);
    }
    else
    {
        idRoot = AddLoadboard(NULL);  // Add root node
    }

    wxTreeItemId idLbrd;
    SmcLoadboardType* pLoadboard;
    size_t n = pDataManager->GetLoadboardsCount();
    for(size_t i = 0;   i < n;   ++i)
    {
        pLoadboard = pDataManager->GetLoadboard(i);
            smcASSERT(pLoadboard);

        if(pLoadboard->IsActive()   &&   pDataManager->HasValidTaskUsingLoadboard(pLoadboard))
        {
            idLbrd = AddLoadboard(pLoadboard);

            SetCheckState(idLbrd,  (pLoadboard->IsSelected()  ?  wxCHK_CHECKED : wxCHK_UNCHECKED));
        }
    }

    if(!HasChildren(idRoot))
    {
        DeleteRoot();
    }
    else
    {
        Expand(idRoot);
    
        UpdateNodeIconsCheckState(idRoot);
    }

    return 0;
}


void SmcLoadbrdTreeCtrl::DetachLoadboards() const
{
    wxTreeItemId id = GetRootItem();
    if(id.IsOk())
    {
            smcASSERT(NULL == GetLoadboardType(id));

        SmcLoadboardType* pLoadboard;
    
        wxTreeItemIdValue cookie;
        wxTreeItemId idChild = GetFirstChild(id, cookie);
        while(idChild.IsOk())
        {
            pLoadboard = GetLoadboardType(idChild);
                smcASSERT(pLoadboard);

            pLoadboard->SetTreeItemId(SMC::smcEmptyTreeId);

            idChild = GetNextChild(id, cookie);
        }
    }
}


wxTreeItemId SmcLoadbrdTreeCtrl::AddLoadboard(SmcLoadboardType* pLoadboard)
{
    wxTreeItemId idItem;
    wxTreeItemId idRoot = GetRootItem();

    if(pLoadboard)
    {
        if(!idRoot.IsOk())
        {
            idRoot = AddLoadboard(NULL);
        }
            smcASSERT(idRoot.IsOk());

        int idImage = pLoadboard->GetStatus();
        // Insert loaboard to the correct place (Later. Now just append...)
        idItem = AppendItem(idRoot, pLoadboard->GetNiceName(), idImage, idImage, 
                            (pLoadboard->IsSelected() ? wxCHK_CHECKED : wxCHK_UNCHECKED), (void*)pLoadboard);
        pLoadboard->SetTreeItemId(idItem);

//        SetItemText(idItem, 1, pLoadboard->GetPartNmb());
    }
    else
    {
        if(idRoot.IsOk())
        {
            return idRoot;
        }

        idItem = AddRoot("Loadboards", 0, 0, wxCHK_UNCHECKED, NULL);
    }

    return idItem;
}


void SmcLoadbrdTreeCtrl::UpdateCheckState()
{
    SmcLoadboardType* pLoadboard;
    wxTreeItemId idRoot = GetRootItem();
    if(idRoot.IsOk())
    {
        wxTreeItemIdValue cookie;
        wxTreeItemId idChild = GetFirstChild(idRoot, cookie);
        while(idChild.IsOk())
        {
            pLoadboard = GetLoadboardType(idChild);
                smcASSERT(pLoadboard);
                smcASSERT(pLoadboard->IsActive());

            int checkState = (pLoadboard->IsSelected()  ?  wxCHK_CHECKED : wxCHK_UNCHECKED);
            if(checkState != GetCheckState(idChild))
            {
                SetCheckState(idChild, checkState);
            }

            idChild = GetNextChild(idRoot, cookie);
        }
    }
}

//void SmcLoadbrdTreeCtrl::SaveLayout(const char* szName, wxConfigBase* pCfg) const
//{
//    if(pCfg)
//    {
//        // Call base class SaveLayout() to save columns layout
//        wxExtTreeListCtrl::SaveLayout(szName, pCfg);
//    }
//}


#ifdef UNUSED_SMC_CODE
void SmcLoadbrdTreeCtrl::OnClose(wxCloseEvent& event)
{
    DetachLoadboards();

    event.Skip();
}
#endif // UNUSED_SMC_CODE


#ifdef UNUSED_SMC_CODE
void SmcLoadbrdTreeCtrl::OnItemRClick(wxTreeEvent& event)
{
    wxArrayTreeItemIds arrSelecteds;
    size_t nSelected = GetSelections(arrSelecteds);

    wxString strTask;
    if(nSelected == 1)
    {
            smcASSERT(event.GetItem() == arrSelecteds[0]);

    }

    wxMenu menu("");

    wxPoint pt = ScreenToClient(::wxGetMousePosition());
    PopupMenu(&menu, pt.x, pt.y);
}
#endif // UNUSED_SMC_CODE


void SmcLoadbrdTreeCtrl::OnSmcSignal(wxSmcSignalEvent& event)
{
        smcASSERT(SmcGuiDataManager::GetInstance());

    if( ((smcSig_InstrSelectionChanged  | smcSig_UserRoleChanged)   &    event.GetSignalType())
        ||  ((smcSig_OptionsChanged  &  event.GetSignalType())  &&  (smcOpt_ToolMode  &  event.GetOptionsChanged())) )
    {
        InitContents();
    }

    if(smcSig_SlotSelectionChanged  &  event.GetSignalType())
    {
        UpdateCheckState();
        UpdateNodeIconsCheckState(GetRootItem());
    }

    if(smcSig_OptionsChanged  &  event.GetSignalType())
    {
        if(smcOpt_TreeImage  &  event.GetOptionsChanged())
        {
            SetImageList(SmcMainFrame::GetInstance()->GetTreeImgListOfSelectedType(), 8);
        }
    }
}


#ifdef UNUSED_SMC_CODE
void SmcLoadbrdTreeCtrl::OnItemCheckChanging(wxChkTreeListCtrlEvent& event)
{
        smcASSERT(event.GetItem().IsOk());
    SmcLoadboardType* pLoadboard = GetLoadboardType(event.GetItem());
        smcASSERT(pLoadboard);
        smcASSERT(pLoadboard->GetTreeItemId() == event.GetItem());

    // Disallow changing selection state of "Mandatory" tasks, whose selection is managed automatically
//    if(!pTask->IsManualSelectionAllowed(false)) // ATTENTION! 'false' need to be checked more
//    {
//        event.Veto();
//    }
//    else
//    {
        event.Skip();
//    }
}
#endif // UNUSED_SMC_CODE


void SmcLoadbrdTreeCtrl::OnItemCheckChanged(wxChkTreeListCtrlEvent& event)
{
        smcASSERT(event.GetItem().IsOk());
    SmcLoadboardType* pLoadboard = GetLoadboardType(event.GetItem());
    if(pLoadboard)
    {
            smcASSERT(pLoadboard->GetTreeItemId() == event.GetItem());
            smcASSERT(SmcGuiDataManager::GetInstance());
        SmcGuiDataManager::GetInstance()->SelectLoadboard(pLoadboard, event.GetChkState());
    }
}


///////////////////////////////////////////////////////////////////////////////////////
// SmcTasksChoiceTreeCtrl implementation


//IMPLEMENT_DYNAMIC_CLASS(SmcTasksChoiceTreeCtrl, wxChkTreeListCtrl);
//IMPLEMENT_CLASS(SmcTasksChoiceTreeCtrl, wxChkTreeListCtrl)
BEGIN_EVENT_TABLE(SmcTasksChoiceTreeCtrl, wxChkTreeListCtrl)
    EVT_TREE_ITEM_RIGHT_CLICK(SMC::ID_TSW_TASKTREE, SmcTasksChoiceTreeCtrl::OnItemRClick)
//    EVT_MENU(SMC::mnupTSWtree_Expand,      SmcTasksChoiceTreeCtrl::OnMakeGroupExpand)
    EVT_MENU(SMC::mnupTSWtree_ExpandAll,      SmcTasksChoiceTreeCtrl::OnMnuExpandAll)
    EVT_MENU(SMC::mnupTSWtree_ExpandOneLevel, SmcTasksChoiceTreeCtrl::OnMnuExpandCompact)
    EVT_MENU(SMC::mnupTSWtree_ExpandToGroups, SmcTasksChoiceTreeCtrl::OnMnuExpandGrpLvl)
    EVT_MENU(SMC::mnupTSWtree_Check,          SmcTasksChoiceTreeCtrl::OnCheck)
    EVT_MENU(SMC::mnupTSWtree_Uncheck,        SmcTasksChoiceTreeCtrl::OnUncheck)
    EVT_MENU(SMC::mnupTSWtree_Find_ByName,    SmcTasksChoiceTreeCtrl::OnFindByName)
    EVT_MENU(SMC::mnupTSWtree_Find_ByAttr,    SmcTasksChoiceTreeCtrl::OnFindByAttr)
    EVT_MENU(SMC::mnupTSWtree_Find_Next,      SmcTasksChoiceTreeCtrl::OnFindNext)
    EVT_MENU(SMC::mnupTSWtree_Find_ClearResults, SmcTasksChoiceTreeCtrl::OnClearBold)
    EVT_MENU(SMC::mnupTSWtree_Properties,     SmcTasksChoiceTreeCtrl::OnProperties)
//    EVT_MENU(SMC::mnupTSWtree_Flt_Select, SmcTasksChoiceTreeCtrl::OnFilterSelect)
//    EVT_MENU(SMC::mnupTSWtree_Flt_Check,  SmcTasksChoiceTreeCtrl::OnFilterCheck)
//    EVT_MENU(SMC::mnupTSWtree_Flt_Bold,   SmcTasksChoiceTreeCtrl::OnFilterBold)
    EVT_SMCTLC_ITEM_CHECK_CHANGING(SMC::ID_TSW_TASKTREE, SmcTasksChoiceTreeCtrl::OnItemCheckChanging)
    EVT_SMCTLC_ITEM_CHECK_CHANGED(SMC::ID_TSW_TASKTREE, SmcTasksChoiceTreeCtrl::OnItemCheckChanged)
    EVT_SMCTLC_CHANGE_MULTI_CHECK(wxID_ANY, SmcTasksChoiceTreeCtrl::OnItemChangeMultiCheck)
    EVT_TREE_SEL_CHANGED(SMC::ID_TSW_TASKTREE, SmcTasksChoiceTreeCtrl::OnItemSelectionChange)
    EVT_SMC_SIGNAL_RAISED(wxID_ANY, SmcTasksChoiceTreeCtrl::OnSmcSignal)
END_EVENT_TABLE()


SmcTasksChoiceTreeCtrl::SmcTasksChoiceTreeCtrl(wxWindow* pParent, wxWindowID id, 
                                               const wxPoint& pos, const wxSize& size, wxConfigBase* pCfg)
    : wxChkTreeListCtrl(pParent, id, pos, size, 
                        wxTR_HAS_BUTTONS | wxTR_FULL_ROW_HIGHLIGHT | wxTR_LINES_AT_ROOT | wxTR_MULTIPLE)
    , m_pAttrRecords(NULL)
{
    SetImageList(SmcMainFrame::GetInstance()->GetTreeImgListOfSelectedType(), 8);

    if(pCfg)
    {
        wxString strLayoutPath = pCfg->GetPath();
        strLayoutPath << "/" << SmcTasksChoiceTreeCtrl::ms_szLayoutName;
    
        pCfg->SetPath(strLayoutPath);
    }

    //int debugDummy;
//    debugDummy = AddEtlcColumn("Tasks to select from", pCfg, 360);
    /*debugDummy =*/ AddEtlcColumn("Tasks selection", pCfg, 360);
        //smcASSERT(keTree == debugDummy);
    /*debugDummy =*/ AddEtlcColumn("Instruments", pCfg);
        //smcASSERT(keHWtype == debugDummy);
    /*debugDummy =*/ AddEtlcColumn("Loadboards", pCfg);
        //smcASSERT(keLbdType == debugDummy);
    /*debugDummy =*/ AddEtlcColumn("Total", pCfg, 50, -1, wxALIGN_CENTRE);
        //smcASSERT(keTotal == debugDummy);
    /*debugDummy =*/ AddEtlcColumn("Failed", pCfg, 50, -1, wxALIGN_CENTRE);
        //smcASSERT(keFailed == debugDummy);
    /*debugDummy =*/ AddEtlcColumn("Last Run", pCfg, 130, -1, wxALIGN_CENTRE);
        //smcASSERT(keLastRun == debugDummy);

    RealizeColumns();

    wxAcceleratorEntry accEntry;
    accEntry.Set(wxACCEL_CTRL, (int)'G', SMC::mnupTSWtree_Find_Next);
    wxAcceleratorTable accTable(1, &accEntry);
    SetAcceleratorTable(accTable);

//        smcASSERT(SmcSignalManager::GetInstance());
//    SmcSignalManager::GetInstance()->Register(this, smcSig_InstrSelectionChanged 
//                                                    | smcSig_TaskSelectionChanged
//                                                    | smcSig_DetailViewTask_Changed);
}


SmcTasksChoiceTreeCtrl::~SmcTasksChoiceTreeCtrl()
{
    DetachTasks(GetRootItem());
    ClearAttrRecords();
}


void SmcTasksChoiceTreeCtrl::DetachTasks(const wxTreeItemId& id)    const
{
    if(id.IsOk())
    {
        SmcTaskDef* pTask = GetTaskDef(id);
    
        if(pTask)
        {
            pTask->DetachFromChoiceTree();
        }
    
        wxTreeItemIdValue cookie;
        wxTreeItemId idChild = GetFirstChild(id, cookie);
        while(idChild.IsOk())
        {
            DetachTasks(idChild);
            idChild = GetNextChild(id, cookie);
        }
    }
}


SmcTaskDef* SmcTasksChoiceTreeCtrl::GetTaskDef(const wxTreeItemId& idTreeItem) const
{
    SmcTaskDef* pTask = static_cast<SmcTaskDef*>(GetItemClientPtr(idTreeItem));

    if(pTask   &&   idTreeItem != pTask->GetTaskChoiceTreeId())
    {
        pTask = NULL;
    }

    return pTask;
}


#ifdef UNUSED_SMC_CODE
void SmcTasksChoiceTreeCtrl::SetTaskDef(const wxTreeItemId& idTreeItem, SmcTaskDef* pEntryPtr)
{
    SetItemClientPtr(idTreeItem, pEntryPtr);
}
#endif // UNUSED_SMC_CODE


//void SmcTasksChoiceTreeCtrl::InitFonts()
//{
//        smcASSERT(GetRootItem().IsOk());
//    m_fontItalic = GetItemFont(GetRootItem());
//    m_fontItalic.SetPointSize(10);
//    m_fontItalic.SetStyle(wxFONTSTYLE_ITALIC);
//}


//void SmcTasksChoiceTreeCtrl::MakeItalic(const wxTreeItemId& id)
//{
//        smcASSERT(id.IsOk());
//    SetItemFont(id, m_fontItalic);
//}


int SmcTasksChoiceTreeCtrl::InitContents()
{
        smcASSERT(SmcGuiDataManager::GetInstance());

    SmcTaskDef* pTaskRoot = SmcGuiDataManager::GetInstance()->GetTasksRoot();
    
    SmcArrayOfTreeItemIds arrpLeftIds;
    arrpLeftIds.Add(NULL); // For root item
    pTaskRoot->UpdateInTaskChoiceTreeCtrl(this, arrpLeftIds);

    if(pTaskRoot->GetTaskChoiceTreeId().IsOk())
    {
        UpdateChkState(pTaskRoot->GetTaskChoiceTreeId());
    }

    const SmcTaskDef* pSelectedTask = SmcGuiDataManager::GetInstance()->GetDetailedTaskShown();
    if(pSelectedTask  &&  pSelectedTask->GetTaskChoiceTreeId().IsOk())
    {
        SelectItem(pSelectedTask->GetTaskChoiceTreeId());
    }


/*    DeleteRoot();

    SmcGuiDataManager* pDataManager = SmcGuiDataManager::GetInstance();
        smcASSERT(pDataManager);


    SmcTaskDef* pTaskDef = pDataManager->GetTasksRoot();

    pTaskDef->AddToTaskChoiceTree(this);

    // TODO: Error processing, if necessary

    wxTreeItemId idRoot = GetRootItem();
    if(idRoot.IsOk())
    {
        ExpandAll(idRoot);
    }
*/
    return 0;
}


void SmcTasksChoiceTreeCtrl::ClearBoldItems()
{
    size_t n = m_arrTasksInBold.GetCount();
    while(n--)
    {
        if(m_arrTasksInBold[n]->GetTaskChoiceTreeId().IsOk())
        {
            SetItemBold(m_arrTasksInBold[n]->GetTaskChoiceTreeId(), false);
        }
    }
    m_arrTasksInBold.Clear();
}


size_t SmcTasksChoiceTreeCtrl::GetBoldItemsCount()
{
    size_t n = m_arrTasksInBold.GetCount();
    while(n--)
    {
        if(!m_arrTasksInBold[n]->GetTaskChoiceTreeId().IsOk())
        {
            m_arrTasksInBold.RemoveAt(n);
        }
    }
    return m_arrTasksInBold.GetCount();
}


void SmcTasksChoiceTreeCtrl::ClearAttrRecords()
{
    if(m_pAttrRecords)
    {
        size_t n = m_pAttrRecords->GetCount();
        while(n--)
        {
            delete m_pAttrRecords->Item(n);
        }
        delete m_pAttrRecords;
        m_pAttrRecords = NULL;
    }
}


wxCheckBoxState SmcTasksChoiceTreeCtrl::GetTypeDependentState(SmcTaskDef::teTaskType type)  const
{
    wxTreeItemId idRoot = GetRootItem();

    if(!idRoot.IsOk())
    {
        return wxCHK_UNCHECKED;
    }

    bool bAllOk = true;
    bool bNoneOk = true;

    return GetTypeDependentState(idRoot, type, bAllOk, bNoneOk);
}


wxCheckBoxState SmcTasksChoiceTreeCtrl::GetTypeDependentState(const wxTreeItemId& id, SmcTaskDef::teTaskType type, 
                                                  bool& bAllOk, bool& bNoneOk)  const
{
    if(id.IsOk())
    {
        SmcTaskDef* pTask = GetTaskDef(id);
        if(pTask->IsGroup())
        {
            wxTreeItemIdValue cookie;
            wxTreeItemId idChild = GetFirstChild(id, cookie);
            while(idChild.IsOk()   &&   (bAllOk   ||   bNoneOk))
            {
                GetTypeDependentState(idChild, type, bAllOk, bNoneOk);
                idChild = GetNextChild(id, cookie);
            }
        }
        else
        {
                smcASSERT(pTask->IsValid());
            if(type == pTask->GetTaskType())
            {
                if(wxCHK_CHECKED == pTask->GetSelectionState())
                {
                    bNoneOk = false;
                }
                else
                {
                    bAllOk = false;
                }
            }
        }

        if(bNoneOk)
        {
            return wxCHK_UNCHECKED;
        }
        else if(bAllOk)
        {
            return wxCHK_CHECKED;
        }
    }

    return wxCHK_UNDETERMINED;
}


void SmcTasksChoiceTreeCtrl::SetTypeDependentState(SmcTaskDef::teTaskType type, bool bSelect)
{
    wxTreeItemId idRoot = GetRootItem();
    if (SmcRoleManager::getInstance().IsFeatureAllowed(eCalibrationTasks)  && bSelect && type == SmcTaskDef::Calibration)
        m_checkCalTasks = true;

    return SetTypeDependentState(idRoot, type, bSelect);
}


void SmcTasksChoiceTreeCtrl::SetTypeDependentState(const wxTreeItemId& id, SmcTaskDef::teTaskType type, bool bSelect)
{
    if(id.IsOk())
    {
        SmcTaskDef* pTask = GetTaskDef(id);
        if(pTask->IsGroup())
        {
            wxTreeItemIdValue cookie;
            wxTreeItemId idChild = GetFirstChild(id, cookie);
            while(idChild.IsOk())
            {
                SetTypeDependentState(idChild, type, bSelect);
                idChild = GetNextChild(id, cookie);
            }
        }
        else
        {
            if(type == pTask->GetTaskType())
            {
                pTask->Select(bSelect);
            }
        }
    }
}


size_t SmcTasksChoiceTreeCtrl::GetNmbOfTasks(SmcTaskDef::teTaskType type)
{
    wxTreeItemId idRoot = GetRootItem();

    return GetNmbOfTasks(idRoot, type);
}


size_t SmcTasksChoiceTreeCtrl::GetNmbOfTasks(const wxTreeItemId& id, SmcTaskDef::teTaskType type)
{
    size_t nTasks = 0;

    if(id.IsOk())
    {
        SmcTaskDef* pTask = GetTaskDef(id);
        if(pTask->IsGroup())
        {
            wxTreeItemIdValue cookie;
            wxTreeItemId idChild = GetFirstChild(id, cookie);
            while(idChild.IsOk())
            {
                nTasks += GetNmbOfTasks(idChild, type);
                idChild = GetNextChild(id, cookie);
            }
        }
        else
        {
            if(type == pTask->GetTaskType())
            {
                nTasks = 1;
            }
        }
    }

    return nTasks;
}


void SmcTasksChoiceTreeCtrl::GetTaskArrrayFromIds(const wxArrayTreeItemIds sourceArrayOfIds, SmcArrayTaskDefs& targetArrayOfTasks) const
{
    size_t nTasks = sourceArrayOfIds.GetCount();
    targetArrayOfTasks.Empty();

    SmcTaskDef* pTask;
    for(size_t i = 0;   i < nTasks;   ++i)
    {
        pTask = GetTaskDef(sourceArrayOfIds[i]);
            smcASSERT(pTask);
        targetArrayOfTasks.Add(pTask);
    }
}


#ifdef UNUSED_SMC_CODE
void SmcTasksChoiceTreeCtrl::OnClose(wxCloseEvent& event)
{
    DetachTasks(GetRootItem());

    event.Skip();
}
#endif // UNUSED_SMC_CODE


void SmcTasksChoiceTreeCtrl::OnItemRClick(wxTreeEvent& event)
{
    wxTreeItemId id = event.GetItem();

    if(!IsSelected(id))
    {
        SelectItem(event.GetItem(), (wxTreeItemId*)NULL, false);
    }

    wxArrayTreeItemIds arrSelecteds;
    size_t nSelected = GetSelections(arrSelecteds);

    SmcTaskDef* pTask = NULL;
    wxString strTask;
    if(nSelected == 1)
    {
            smcASSERT(event.GetItem() == arrSelecteds[0]);

        pTask = GetTaskDef(event.GetItem());
        if(event.GetItem() == GetRootItem())
            strTask += "\"All tasks\"";
        else
        {
            strTask << "\"" << pTask->GetExtName() << "\"";

            if(pTask->IsGroup())
                strTask = "group " + strTask;
        }
    }

    wxMenu menu("");


    // See if selection contains groups...
    bool bHasGroups = false;
    int n = nSelected;
    while(n--)
    {
        pTask = GetTaskDef(arrSelecteds[n]);
        if(pTask->IsGroup())
        {
            bHasGroups = true;
            break;
        }
    }

    if(bHasGroups)
    {
        // See if selection contains sub-nodes
        bool bNoSubNodes = true;
        n = nSelected;
        while(n--)
        {
            pTask = GetTaskDef(arrSelecteds[n]);
            if(pTask->IsGroup()   &&   HasSubNodes(arrSelecteds[n]))
            {
                bNoSubNodes = false;
                break;
            }
        }

        // See if all nodes in selection are expanded till the end
        // See if selection contains 
        bool bIsAlreadyExpanded = true;
        n = nSelected;
        while(n--)
        {
            pTask = GetTaskDef(arrSelecteds[n]);
            if(pTask->IsGroup())
            {
                if(!IsExpandedToAll(arrSelecteds[n]))
                {
                    bIsAlreadyExpanded = false;
                    break;
                }
            }
        }

        if(bNoSubNodes   &&   bIsAlreadyExpanded)
        {
            menu.Append(SMC::mnupTSWtree_Expand, "Expand " + strTask, "Set expansion level for the group");
            menu.Enable(SMC::mnupTSWtree_Expand, false);
        }
        else
        {
            // There are groups in selection. Offer to expand.
            wxMenu* subMnuExpand = new wxMenu("");
            subMnuExpand->Append(SMC::mnupTSWtree_ExpandAll,      "All",  "Find tasks in the tree by name");
            subMnuExpand->Append(SMC::mnupTSWtree_ExpandOneLevel, "Compact (1 level)", "Expand to one level only");
            subMnuExpand->Append(SMC::mnupTSWtree_ExpandToGroups, "Show all groups", "Expand to see all group nodes");
    
            menu.AppendSubMenu(subMnuExpand, "Expand " + strTask, "Set expansion level for the group");
    
    //        menu.Append(SMC::mnupTSWtree_Expand, "Expand all " + strTask, "Expand all tasks in the group");
    //        menu.Enable(SMC::mnupTSWtree_Expand, !bIsAlreadyExpanded);
            menu.AppendSeparator();
    
            // Decide Enable/Disable state
            menu.Enable(SMC::mnupTSWtree_ExpandAll, !bIsAlreadyExpanded);
    
            bIsAlreadyExpanded = true;
            n = nSelected;
            while(n--)
            {
                pTask = GetTaskDef(arrSelecteds[n]);
                if(pTask->IsGroup())
                {
                    if(!IsExpandedTillSpecifiedDepth(arrSelecteds[n], 0))
                    {
                        bIsAlreadyExpanded = false;
                        break;
                    }
                }
            }
            menu.Enable(SMC::mnupTSWtree_ExpandOneLevel, !bIsAlreadyExpanded);
    
    
            bIsAlreadyExpanded = true;
            n = nSelected;
            while(n--)
            {
                pTask = GetTaskDef(arrSelecteds[n]);
                if(pTask->IsGroup())
                {
                    if(!IsExpandedToNodes(arrSelecteds[n]))
                    {
                        bIsAlreadyExpanded = false;
                        break;
                    }
                }
            }
            menu.Enable(SMC::mnupTSWtree_ExpandToGroups, !(bNoSubNodes  ||  bIsAlreadyExpanded));
        }
    }

    menu.Append(SMC::mnupTSWtree_Check,   "Check " + strTask, "Execute selected task now");
    menu.Append(SMC::mnupTSWtree_Uncheck, "Uncheck " + strTask, "Remove selected task from session");
    menu.AppendSeparator();
//    menu.Append(SMC::mnupTSWtree_Find,     "Find...", "Select tasks to highlight");

    wxMenu* subMnuFind = new wxMenu("");
    subMnuFind->Append(SMC::mnupTSWtree_Find_ByName,   "By name...",  "Find tasks in the tree by name");
    subMnuFind->Append(SMC::mnupTSWtree_Find_ByAttr,   "By attribute...", "Find tasks in the tree by attributes");

    menu.AppendSubMenu(subMnuFind, "Find...", "Find tasks...");

        smcASSERT(SmcGuiDataManager::GetInstance());
    if(SmcGuiDataManager::GetInstance()->GetNumberOfFindResults(SMC::TaskSelectionTree))
    {
        if(SmcGuiDataManager::GetInstance()->FindNextAvailable(SMC::TaskSelectionTree))
        {
            menu.Append(SMC::mnupTSWtree_Find_Next, "Find Next\tCTRL+G", "");
        }
    }

    if(GetBoldItemsCount())
    {
        menu.Append(SMC::mnupTSWtree_Find_ClearResults, "Clear Find Results", "Unmark bold tasks to normal");
    }

    SmcTaskPropertyDialog* pPopupPropertyDlg = SmcTaskPropertyDialog::GetInstance();
    if(!(pPopupPropertyDlg  &&  pPopupPropertyDlg->IsShown()))
    {
        menu.AppendSeparator();
        menu.Append(SMC::mnupTSWtree_Properties, "Properties", "Show task properties.");
    }

    // Enable "Check" and "Uncheck" menues only if selection is not empty and doesn't contain mandatory tasks
    bool bEnableChkUnchk = true;
    bool bAllChecked = true;
    bool bAllUnchecked = true;
    int chekState;

    if(nSelected > 0)
    {
        while(nSelected--)
        {
            pTask = GetTaskDef(arrSelecteds[nSelected]);
            if(!pTask->NoMandatoryRestriction())
            {
                bEnableChkUnchk = false;
                break;
            }

            chekState = pTask->GetSelectionState();
            if(chekState == wxCHK_CHECKED)
            {
                bAllUnchecked = false;
            }
            else
            {
                bAllChecked = false;

                if(chekState == wxCHK_UNDETERMINED)
                {
                    bAllUnchecked = false;
                }
            }
        }
    }
    else
    {
        bEnableChkUnchk = false;
    }

// ATTENTION: TODO:
//    if(Executing something now)
//    {
//        menu.Enable(SMC::mnupTasks_RunNow, false);
//        menu.Enable(SMC::mnupTasks_Remove, false);
//    }

    menu.Enable(SMC::mnupTSWtree_Check,   bEnableChkUnchk  &&  !bAllChecked);
    menu.Enable(SMC::mnupTSWtree_Uncheck, bEnableChkUnchk  &&  !bAllUnchecked);


    wxPoint pt = ScreenToClient(::wxGetMousePosition());
    PopupMenu(&menu, pt.x, pt.y);
}


void SmcTasksChoiceTreeCtrl::CheckSelectedTasks(bool bCheck)
{
    wxArrayTreeItemIds arrSelecteds;
    size_t i, nSelected = GetSelections(arrSelecteds);

//    SmcTaskDef* pTask;

    int checkState = (bCheck  ?  wxCHK_CHECKED  :  wxCHK_UNCHECKED);

    for(i = 0;   i < nSelected;   ++i)
    {
        SetCheckState(arrSelecteds[i], checkState);
/*
        SmcTaskDef* pTask = GetTaskDef(arrSelecteds[i]);
            smcASSERT(pTask);
    
        if(!pTask->IsGroup())
        {
                smcASSERT(!pTask->IsMandatory());
            pTask->Select(bCheck);
        }
*/
    }
}


void SmcTasksChoiceTreeCtrl::OnMnuExpandAll(wxCommandEvent& event)
{
    wxArrayTreeItemIds arrSelecteds;
    size_t nSelected = GetSelections(arrSelecteds);

    for(size_t i = 0;   i < nSelected;   ++i)
    {
        if(HasChildren(arrSelecteds[i]))
        {
            ExpandAll(arrSelecteds[i]);
        }
    }
}


void SmcTasksChoiceTreeCtrl::OnMnuExpandCompact(wxCommandEvent& event)
{
    wxArrayTreeItemIds arrSelecteds;
    size_t nSelected = GetSelections(arrSelecteds);

    for(size_t i = 0;   i < nSelected;   ++i)
    {
        if(HasChildren(arrSelecteds[i]))
        {
            ExpandTillSpecifiedDepth(arrSelecteds[i], 0);
        }
    }
}


void SmcTasksChoiceTreeCtrl::OnMnuExpandGrpLvl(wxCommandEvent& event)
{
    wxArrayTreeItemIds arrSelecteds;
    size_t nSelected = GetSelections(arrSelecteds);

    for(size_t i = 0;   i < nSelected;   ++i)
    {
        if(HasChildren(arrSelecteds[i]))
        {
            ExpandToAllNodes(arrSelecteds[i]);
        }
    }
}


void SmcTasksChoiceTreeCtrl::OnCheck(wxCommandEvent& event)
{
    CheckSelectedTasks(true);
}


void SmcTasksChoiceTreeCtrl::OnUncheck(wxCommandEvent& event)
{
    CheckSelectedTasks(false);
}


void SmcTasksChoiceTreeCtrl::OnFindByName(wxCommandEvent& event)
{
    SmcGuiDataManager* pDataMan = SmcGuiDataManager::GetInstance();
        smcASSERT(pDataMan);
    SmcDlgFindByName dlgFindByName(this, SMC::TaskSelectionTree);

    // Clear all previous "find" results
    ClearBoldItems();
    pDataMan->ClearFindResults();

    const SmcTaskDef* pTask = NULL;
    int userChoice = dlgFindByName.ShowModal();
    if(userChoice == wxCANCEL   ||   userChoice == wxID_CANCEL)
    {
        return;
    }

    bool bNothingFound = false;

    if(userChoice == SmcDlgFindByName::FindFirst)
    {
        pTask = pDataMan->GetFirstTaskFound(SMC::TaskSelectionTree);
        if(pTask)
        {
            pDataMan->SetDetailedTaskShown(pTask, SMC::TaskSelectionTree);
            EnsureVisible(pTask->GetTaskChoiceTreeId());
        }
        else
        {
            bNothingFound = true;
        }
    }
    else
    {
        if(userChoice == SmcDlgFindByName::MakeBold)
        {
            while(pTask = pDataMan->GetNextTaskFound(SMC::TaskSelectionTree))
            {
                    smcASSERT(pTask->GetTaskChoiceTreeId().IsOk());
                SetItemBold(pTask->GetTaskChoiceTreeId(), true);
                EnsureVisible(pTask->GetTaskChoiceTreeId());
                m_arrTasksInBold.Add(pTask);
            }

            if(0 == m_arrTasksInBold.GetCount())
            {
                bNothingFound = true;
            }
            else
            {
                SelectItem(m_arrTasksInBold[0]->GetTaskChoiceTreeId());
                EnsureVisible(m_arrTasksInBold[0]->GetTaskChoiceTreeId());
                pTask = pDataMan->GetFirstTaskFound(SMC::TaskSelectionTree);
                    smcASSERT(pTask == m_arrTasksInBold[0]);
                // pDataMan->ResetCurrFindTaskIndex();
            }
        }
        else
        {
            UnselectAll();

                smcASSERT(userChoice == SmcDlgFindByName::SelectInTree);
            while(pTask = pDataMan->GetNextTaskFound(SMC::TaskSelectionTree))
            {
                    smcASSERT(pTask->GetTaskChoiceTreeId().IsOk());
                EnsureVisible(pTask->GetTaskChoiceTreeId());
                SelectItem(pTask->GetTaskChoiceTreeId(), NULL, false);
            }

            wxArrayTreeItemIds arrSelected;
            if(0 == GetSelections(arrSelected))
            {
                bNothingFound = true;
            }
            else
            {
                EnsureVisible(arrSelected[0]);
                pDataMan->ResetCurrFindTaskIndex();
            }
        }

//        pDataMan->ClearFindResults();
    }

    if(bNothingFound)
    {
        wxString str(SmcDlgFindByName::GetCurrentWildcard());
        if(!str.IsEmpty())
        {
            ::wxMessageBox("No match!", "Find results:", wxOK | wxICON_EXCLAMATION, this);
        }
        return;
    }
}


void SmcTasksChoiceTreeCtrl::OnFindByAttr(wxCommandEvent& event)
{
    SmcGuiDataManager* pDataMan = SmcGuiDataManager::GetInstance();
        smcASSERT(pDataMan);

#if 1 // old
    wxArrayString parrAttrNames = pDataMan->GetAttributes();
    if (m_pAttrRecords == NULL)
    {
        m_pAttrRecords = new SmcArrayAttrRecordsPtrs;
    }
#endif

    // Clear all previous "find" results
    ClearBoldItems();
    pDataMan->ClearFindResults();

    // New implementation
    SmcArrayAttrNamePtrs arrpAttrNames;
    pDataMan->GetAttrNamesForDialog(arrpAttrNames);

    SelectbyAttribute dlgFindByAttr(this, m_pAttrRecords, &arrpAttrNames, ID_SELECTBYATTRIBUTE, 
                                    wxDefaultPosition, wxSize(500, 340), false);

    const SmcTaskDef* pTask = NULL;
    int userChoice = dlgFindByAttr.ShowModal();

    // Clean up arrpAttrNames
    size_t n = arrpAttrNames.GetCount();
    while(n--)
    {
        delete arrpAttrNames[n];
    }
    arrpAttrNames.Clear();

    // Check return value
    if(userChoice == wxID_CANCEL  ||  userChoice == wxCANCEL)
    {
        return;
    }

    bool bNothingFound = false;

    if(0 == m_pAttrRecords->GetCount())
    {
        UnselectAll();
        return;
    }

    if(0 == pDataMan->ApplyFind(m_pAttrRecords, SMC::TaskSelectionTree))
    {
        bNothingFound = true;
    }
    else
    {
    
        if(userChoice == SelectbyAttribute::FindFirst)
        {
            pTask = pDataMan->GetFirstTaskFound(SMC::TaskSelectionTree);
            if(pTask)
            {
                pDataMan->SetDetailedTaskShown(pTask, SMC::TaskSelectionTree);
                EnsureVisible(pTask->GetTaskChoiceTreeId());
            }
            else
            {
                bNothingFound = true;
            }
        }
        else
        {
            if(userChoice == SelectbyAttribute::MakeBold)
            {
                while(pTask = pDataMan->GetNextTaskFound(SMC::TaskSelectionTree))
                {
                        smcASSERT(pTask->GetTaskChoiceTreeId().IsOk());
                    SetItemBold(pTask->GetTaskChoiceTreeId(), true);
                    EnsureVisible(pTask->GetTaskChoiceTreeId());
                    m_arrTasksInBold.Add(pTask);
                }
    
                if(0 == m_arrTasksInBold.GetCount())
                {
                    bNothingFound = true;                
                }
                else
                {
                    SelectItem(m_arrTasksInBold[0]->GetTaskChoiceTreeId());
                    EnsureVisible(m_arrTasksInBold[0]->GetTaskChoiceTreeId());
                    pTask = pDataMan->GetFirstTaskFound(SMC::TaskSelectionTree);
                        smcASSERT(pTask == m_arrTasksInBold[0]);
                    // pDataMan->ResetCurrFindTaskIndex();
                }
            }
            else
            {
                UnselectAll();
    
                    smcASSERT(userChoice == SmcDlgFindByName::SelectInTree);
                while(pTask = pDataMan->GetNextTaskFound(SMC::TaskSelectionTree))
                {
                        smcASSERT(pTask->GetTaskChoiceTreeId().IsOk());
                    EnsureVisible(pTask->GetTaskChoiceTreeId());
                    SelectItem(pTask->GetTaskChoiceTreeId(), NULL, false);
                }
        
                wxArrayTreeItemIds arrSelected;
                if(0 == GetSelections(arrSelected))
                {
                    bNothingFound = true;
                }
                else
                {
                    EnsureVisible(arrSelected[0]);
                    pDataMan->ResetCurrFindTaskIndex();
                }
            }
    
//            pDataMan->ClearFindResults();
        }
    }

    if(bNothingFound)
    {
        ::wxMessageBox("No match!", "Find results:", wxOK | wxICON_EXCLAMATION, this);
    }
}


void SmcTasksChoiceTreeCtrl::OnClearBold(wxCommandEvent& event)
{
    ClearBoldItems();
        smcASSERT(SmcGuiDataManager::GetInstance());
    SmcGuiDataManager::GetInstance()->ClearFindResults();
}


void SmcTasksChoiceTreeCtrl::OnFindNext(wxCommandEvent& event)
{
    SmcGuiDataManager* pDataMan = SmcGuiDataManager::GetInstance();
        smcASSERT(pDataMan);

    if(0 == pDataMan->GetNumberOfFindResults(SMC::TaskSelectionTree)   ||   !pDataMan->FindNextAvailable(SMC::TaskSelectionTree))
    {
        return;
    }

    const SmcTaskDef* pTask = pDataMan->GetNextTaskFound(SMC::TaskSelectionTree);
    if(pTask == NULL)
    {
        if(wxYES == ::wxMessageBox("No more matching tasks found. Do you want to start from beginning?", 
                                   "Find next", wxYES_NO, this))
        {
            pDataMan->ResetCurrFindTaskIndex();
            pTask = pDataMan->GetNextTaskFound(SMC::TaskSelectionTree);
                smcASSERT(pTask);
        }
        else
        {
            pDataMan->ClearFindResults();
        }
    }

    if(pTask)
    {
            smcASSERT(pTask->GetTaskChoiceTreeId().IsOk());
        pDataMan->SetDetailedTaskShown(pTask, SMC::TaskSelectionTree);
        EnsureVisible(pTask->GetTaskChoiceTreeId());
    }
}


void SmcTasksChoiceTreeCtrl::OnProperties(wxCommandEvent& event)
{
        smcASSERT(NULL == SmcTaskPropertyDialog::GetInstance()
                  ||   !SmcTaskPropertyDialog::GetInstance()->IsShown());

    wxCommandEvent evtInit(wxEVT_COMMAND_MENU_SELECTED, SMC::mnuView_PopupDlgProperties);

        smcASSERT(SmcMainFrame::GetInstance());
    SmcMainFrame::GetInstance()->AddPendingEvent(evtInit);
}


void SmcTasksChoiceTreeCtrl::OnItemCheckChanging(wxChkTreeListCtrlEvent& event)
{
        smcASSERT(event.GetItem().IsOk());
    SmcTaskDef* pTask = GetTaskDef(event.GetItem());
        smcASSERT(pTask);
        smcASSERT(pTask->GetTaskChoiceTreeId() == event.GetItem());
    m_checkCalTasks = (wxCHK_CHECKED == event.GetChkState() ? true : false);

    // Disallow changing selection state of "Mandatory" tasks, whose selection is managed automatically
    if(!pTask->IsManualSelectionAllowed(false)) // ATTENTION! 'false' need to be checked more
    {
        event.Veto();
    }
    else
    {
        event.Skip();
    }
}


void SmcTasksChoiceTreeCtrl::OnItemCheckChanged(wxChkTreeListCtrlEvent& event)
{
        smcASSERT(event.GetItem().IsOk());
    SmcTaskDef* pTask = GetTaskDef(event.GetItem());
        smcASSERT(pTask);
        smcASSERT(pTask->GetTaskChoiceTreeId() == event.GetItem());

    wxArrayTreeItemIds arrDummy;
    int nSelecteds = GetSelections(arrDummy);

    // Unchecking tasks will cause them be removed from the task session tree.
    // If check mark is changed on a single selected task or group (i.e. detailed task shown) 
    // after the task (which is selected task) is removed from the session tree the wxTreeCtrl 
    // (according its implementation logic) will move selection to yhe next task not to leave the 
    // tree without selection. As a result of synchronization this would cause selection in this tree
    // move to the next task too, wheich we don't want to happen.
    // To prevent this we will temporarilly force session tree remove selection for not to change it 
    // after removing this task. Will restore the selection to the same task afterwise.
    // The only case we need to do it only when single selection is being unselected.
    SmcTaskDef* pDtailedTaskToRestore = NULL;
    SmcGuiDataManager* pDataMan = SmcGuiDataManager::GetInstance();
        smcASSERT(pDataMan);

    if(nSelecteds == 1   &&   pTask == pDataMan->GetDetailedTaskShown()   
       &&   wxCHK_UNCHECKED == event.GetChkState())
    {
            smcASSERT(pTask->GetTaskSessionTreeId().IsOk());
        pDtailedTaskToRestore = pTask;
        pDataMan->RemoveDetailedTaskShown(pDtailedTaskToRestore, SMC::SessionTree);
    }

    if(!pTask->IsGroup())
    {
//            smcASSERT(pTask->IsManualSelectionAllowed(event.GetChkState()));
        // If PM_USER is checking/unchecking a calibration task 
        if(SmcRoleManager::getInstance().IsFeatureAllowed(eCalibrationTasks)
           &&   SmcTaskDef::Calibration == pTask->GetTaskType())
        {
            if(nSelecteds <= 1) // otherwise this is already done in OnItemChangeMultiCheck caused this event
            {
                // Get instrument types for this task
                SmcArrayInstrTypes arrpHwTypes;
                if(pTask->AddCalInvolvedInstruments(arrpHwTypes))
                {
                    // ...and force all calibration tasks of these instrument types get checked/unchecked
                        smcASSERT(SmcGuiDataManager::GetInstance());
                    pTask = SmcGuiDataManager::GetInstance()->GetTasksRoot();
                        smcASSERT(pTask);
                    pTask->AdjustCalTasksSelection(arrpHwTypes, wxCHK_CHECKED == event.GetChkState());
                    return;
                }
            }
        }

        pTask->Select(event.GetChkState(), false); //true);
    }

    if(pDtailedTaskToRestore)
    {
        // If we have detailed task to restore force all accumulated signals be processed immediately
        SmcSignalManager::GetInstance()->Raise();

        // Then restore the selection again
        pDataMan->SetDetailedTaskShown(pDtailedTaskToRestore, SMC::TaskSelectionTree);
    }
}



void SmcTasksChoiceTreeCtrl::OnItemChangeMultiCheck(wxChkTreeListCtrlEvent& event)
{
    // Disallow for PM_USER check/uncheck subset of calibration tasks 
    if(SmcRoleManager::getInstance().IsFeatureAllowed(eCalibrationTasks))
    {
        wxArrayTreeItemIds arrSelected;
        size_t i, nSelecteds = GetSelections(arrSelected);
            smcASSERT(nSelecteds == arrSelected.GetCount());

        // First process selection toggle in normal way
        int checkState = event.GetChkState();
//        wxTreeItemId idCausedItem = event.GetItemCausedCheckChange();

        for(i = 0;   i < nSelecteds;   ++i)
        {
            if(checkState != GetCheckState(arrSelected[i]))
            {
                SetCheckState(arrSelected[i], checkState); //, idCausedItem, true);
            }
        }

        // Now see which instrument type is affected by this selection
        SmcGuiDataManager* pDataMan = SmcGuiDataManager::GetInstance();
            smcASSERT(pDataMan);

        SmcArrayTaskDefs arrpSelTasks;
        GetTaskArrrayFromIds(arrSelected, arrpSelTasks);
            smcASSERT(arrSelected.GetCount() == arrpSelTasks.GetCount());

        SmcArrayInstrTypes arrpHwTypes;
        if(pDataMan->GetCalInvolvedInstruments(arrpSelTasks, arrpHwTypes))
        {
            // Now set selection state to 'checkState' for all calibration tasks we have for 
            // set of instruments we got in 'arrpHwTypes'
                smcASSERT(pDataMan->GetTasksRoot());
            pDataMan->GetTasksRoot()->AdjustCalTasksSelection(arrpHwTypes, checkState == wxCHK_CHECKED);
    
            return;
        }
    }

    // Else let the base wxChkTreeListCtrl class process multiple selection case
    event.Skip();
}


void SmcTasksChoiceTreeCtrl::OnItemSelectionChange(wxTreeEvent& event)
{
//    static wxTreeItemId itemLastSelection;
//fprintf(stderr, "##### OnItemSelectionChange:\n");

    wxTreeItemId itemSelected = SMC::smcEmptyTreeId;

    wxArrayTreeItemIds arrSelected;
    if(1 == GetSelections(arrSelected))
    {
        itemSelected = arrSelected[0];
    }
    else
    {
        // If detailed view task is specified when selecting multiple tasks make it void.
        const SmcTaskDef* pDetViewTask = SmcGuiDataManager::GetInstance()->GetDetailedTaskShown();
        if(pDetViewTask)
        {
            SmcGuiDataManager::GetInstance()->RemoveDetailedTaskShown(pDetViewTask, SMC::AnySource); //SMC::TaskSelectionTree);
            m_lastSelectedItem = itemSelected; // == SMC::smcEmptyTreeId
            return;
        }
    }

    if(!(itemSelected == m_lastSelectedItem))
    {
            smcASSERT(SmcGuiDataManager::GetInstance());

        if(itemSelected.IsOk())
        {
            SmcTaskDef* pTask = GetTaskDef(itemSelected);
                smcASSERT(pTask);

            SmcGuiDataManager::GetInstance()->SetDetailedTaskShown(pTask, SMC::TaskSelectionTree);
        }
        else if(m_lastSelectedItem.IsOk())
        {
            SmcTaskDef* pTask = GetTaskDef(m_lastSelectedItem);
                smcASSERT(pTask);

            SmcGuiDataManager::GetInstance()->RemoveDetailedTaskShown(pTask, SMC::TaskSelectionTree);
        }

//            smcASSERT(SmcSignalManager::GetInstance());
//fprintf(stderr, "Act_1(NULL) Act_2(%s)  ### SmcTasksChoiceTreeCtrl::OnItemSelectionChange()\n", pTask ? "pTask" : "null");
//        SmcSignalManager::GetInstance()->SetDetailViewTask_Changed(NULL);

        m_lastSelectedItem = itemSelected;
    }

    event.Skip();
}


void SmcTasksChoiceTreeCtrl::OnSmcSignal(wxSmcSignalEvent& event)
{
//        smcASSERT((smcSig_InstrSelectionChanged | smcSig_TaskSelectionChanged)  &  event.GetSignalType());
        smcASSERT(SmcGuiDataManager::GetInstance());
/*
    if(smcSig_DetailViewTask_Changed  &  event.GetSignalType())
    {
        // See if there are selected items in the control
        int nSelected = 0;

        {
            wxArrayTreeItemIds arrSelItems;
            nSelected = GetSelections(arrSelItems);
            // We don't need arrSelItems any more
        }

        const SmcTaskDef* pNewTask = event.GetDetailViewTask();

        // Clear selection if non-NULL task is selected
        if(pNewTask)
        {
            wxTreeItemId id = pNewTask->GetTaskChoiceTreeId();
            if(!id.IsOk())
            {
                // Task Selection Tree does not contain pNewTask
                if(nSelected > 0)
                {
                    m_lastSelectedItem = SMC::smcEmptyTreeId;
                    UnselectAll();
                }
            }
            else if(!IsSelected(id))
            {
                SelectItem(id);
            }
        }
        else if(nSelected > 0)
        {
            m_lastSelectedItem = SMC::smcEmptyTreeId;
            if(nSelected == 1)
            {
                UnselectAll();
            }
            // else leave multiple selection in Task Choice Tree intact
        }
    }
*/
    if(smcSig_OptionsChanged  &  event.GetSignalType())
    {
        if(smcOpt_TreeImage  &  event.GetOptionsChanged())
        {
            SetImageList(SmcMainFrame::GetInstance()->GetTreeImgListOfSelectedType(), 8);
        }
    }

    if((   smcSig_SlotSelectionChanged
        |  smcSig_InstrSelectionChanged
        |  smcSig_LoadbrdSelChanged
        |  smcSig_ActiveTasksSetChanged)   &   event.GetSignalType())
    {
        InitContents();
            smcASSERT(SmcGuiDataManager::GetInstance()->GetTasksRoot());
        SmcGuiDataManager::GetInstance()->GetTasksRoot()->UpdateDataInTaskChoiceTree(this, true);

//        SmcTaskDef* pTaskRoot = SmcGuiDataManager::GetInstance()->GetTasksRoot();
//    
//        SmcArrayOfTreeItemIds arrpLeftIds;
//        arrpLeftIds.Add(NULL); // For root item
//        pTaskRoot->UpdateInTaskChoiceTreeCtrl(this, arrpLeftIds);
//
//        if(pTaskRoot->GetTaskChoiceTreeId().IsOk())
//        {
//            UpdateChkState(pTaskRoot->GetTaskChoiceTreeId());
//        }
    }
    
    if(smcSig_TaskSelectionChanged  &  event.GetSignalType())
    {
        size_t nChanges = 0;
        const SmcTaskDef* pTask;

        // Check match of newly selected tasks
        const SmcArrayConstTaskDefs& arrTasksSelected = event.GetSelectedTasks();
        size_t n = arrTasksSelected.GetCount();
        while(n--)
        {
            pTask = arrTasksSelected[n];
            if(!pTask->IsUtility()  &&  !pTask->IsGroup())
            {
                // When changing role while the window is shown, then pTask->GetTaskChoiceTreeId() may be false
                if(pTask->GetTaskChoiceTreeId().IsOk())
                {
                        smcASSERT(wxCHK_CHECKED == pTask->GetSelectionState());
    
                    if(wxCHK_CHECKED != GetCheckState(pTask->GetTaskChoiceTreeId()))
                    {
                        SetCheckState(pTask->GetTaskChoiceTreeId(), wxCHK_CHECKED);
                        ++nChanges;
                    }
                }
            }
        }
        // Check match of newly unselected tasks
        const SmcArrayConstTaskDefs& arrTasksUnselected = event.GetUnselectedTasks();
        n = arrTasksUnselected.GetCount();
        while(n--)
        {
            pTask = arrTasksUnselected[n];
            // In case of unselection pTask->GetTaskChoiceTreeId() can be invalid because the task 
            // might have been removed from the tree as a result of instrument unselect. 
            // Do nothing in such case
            if(!pTask->IsUtility()  &&  !pTask->IsGroup()  &&  pTask->GetTaskChoiceTreeId().IsOk())
            {
                    smcASSERT(wxCHK_UNCHECKED == pTask->GetSelectionState());
                if(wxCHK_UNCHECKED != GetCheckState(pTask->GetTaskChoiceTreeId()))
                {
                    SetCheckState(pTask->GetTaskChoiceTreeId(), wxCHK_UNCHECKED);
                    ++nChanges;
                }
            }
        }

        if(nChanges > 0)
        {
            UpdateChkState(GetRootItem());
        }
        // look at the hardware types for all of the tasks that have been selected 
        // and to automatically select all installed instruments
        // matching those hardware types (SPR 155762)
        if(SmcRoleManager::getInstance().IsFeatureAllowed(eCalibrationTasks))
        {
            SmcGuiDataManager* pDataMan = SmcGuiDataManager::GetInstance();
            wxArrayInt arrTaskUdsIDs;
            size_t nTasks = pDataMan->GetSelectedTasksIndexes(arrTaskUdsIDs);

            SmcArrayTaskDefs arrpSelTasks;
            pDataMan->GetArrayTasksFromIDs(arrTaskUdsIDs, arrpSelTasks);

            SmcArrayInstrTypes arrpHwTypes;
            size_t n = pDataMan->GetCalInvolvedInstruments(arrpSelTasks, arrpHwTypes);
            if(n > 1 && m_checkCalTasks)
            {
                SmcHwCfgTreeCtrl* pTree = SmcTaskSelWnd::GetInstance()->GetHwCfgTreeCtrl();
                pDataMan->SelectCalTasksSharedInstr(pTree, arrpHwTypes);
                m_checkCalTasks = false;
            }
        }
    }

    if(smcSig_DetailViewTask_Changed  &  event.GetSignalType())
    {
        // See if there are selected items in the control
        int nSelected = 0;

        {
            wxArrayTreeItemIds arrSelItems;
            nSelected = GetSelections(arrSelItems);
            // We don't need arrSelItems any more
        }

        const SmcTaskDef* pNewTask = event.GetDetailViewTask();

        // Clear selection if non-NULL task is selected"
        if(pNewTask)
        {
            wxTreeItemId id = pNewTask->GetTaskChoiceTreeId();
            if(!id.IsOk())
            {
                // Task Selection Tree does not contain pNewTask
                if(nSelected > 0)
                {
                    m_lastSelectedItem = SMC::smcEmptyTreeId;
                    UnselectAll();
                }
            }
            else if(!IsSelected(id))
            {
                SelectItem(id);
            }
        }
        else if(nSelected > 0)
        {
            m_lastSelectedItem = SMC::smcEmptyTreeId;
            if(nSelected == 1)
            {
                UnselectAll();
            }
            // else leave multiple selection in Task Choice Tree intact
        }
    }
}



///////////////////////////////////////////////////////////////////////////////////////
// SmcUtilitiesChoiceTreeCtrl implementation


//IMPLEMENT_DYNAMIC_CLASS(SmcUtilitiesChoiceTreeCtrl, wxChkTreeListCtrl);
//IMPLEMENT_CLASS(SmcUtilitiesChoiceTreeCtrl, wxChkTreeListCtrl)
BEGIN_EVENT_TABLE(SmcUtilitiesChoiceTreeCtrl, wxChkTreeListCtrl)
//    EVT_TREE_ITEM_RIGHT_CLICK(SMC::ID_USW_TASKTREE, SmcUtilitiesChoiceTreeCtrl::OnItemRClick)
    EVT_SMCTLC_ITEM_CHECK_CHANGING(SMC::ID_USW_TASKTREE, SmcUtilitiesChoiceTreeCtrl::OnItemCheckChanging)
    EVT_SMCTLC_ITEM_CHECK_CHANGED(SMC::ID_USW_TASKTREE, SmcUtilitiesChoiceTreeCtrl::OnItemCheckChanged)
    EVT_TREE_SEL_CHANGED(SMC::ID_USW_TASKTREE, SmcUtilitiesChoiceTreeCtrl::OnItemSelectionChange)
    EVT_SMC_SIGNAL_RAISED(wxID_ANY, SmcUtilitiesChoiceTreeCtrl::OnSmcSignal)
END_EVENT_TABLE()


SmcUtilitiesChoiceTreeCtrl::SmcUtilitiesChoiceTreeCtrl(wxWindow* pParent, wxWindowID id, 
                                                       const wxPoint& pos, const wxSize& size, wxConfigBase* pCfg)
    : wxChkTreeListCtrl(pParent, id, pos, size, 
                        wxTR_HAS_BUTTONS | wxTR_FULL_ROW_HIGHLIGHT | wxTR_LINES_AT_ROOT | wxTR_MULTIPLE | wxTR_HIDE_ROOT)
{
    SetImageList(SmcMainFrame::GetInstance()->GetTreeImgListOfSelectedType(), 8);

    if(pCfg)
    {
        wxString strLayoutPath = pCfg->GetPath();
        strLayoutPath << "/" << SmcUtilitiesChoiceTreeCtrl::ms_szLayoutName;
    
        pCfg->SetPath(strLayoutPath);
    }

    //int debugDummy;
    /*debugDummy =*/; AddEtlcColumn("System Utilities", pCfg, 360);
        //smcASSERT(0 == debugDummy);
//    debugDummy = AddEtlcColumn("Total", pCfg, 50, -1, wxALIGN_CENTRE);
//        smcASSERT(keTotal == debugDummy);
//    debugDummy = AddEtlcColumn("Failed", pCfg, 50, -1, wxALIGN_CENTRE);
//        smcASSERT(keFailed == debugDummy);
//    debugDummy = AddEtlcColumn("Last Run", pCfg, 130, -1, wxALIGN_CENTRE);
//        smcASSERT(keLastRun == debugDummy);

    RealizeColumns();

//        smcASSERT(SmcSignalManager::GetInstance());
//    SmcSignalManager::GetInstance()->Register(this, smcSig_TaskSelectionChanged | smcSig_DetailViewTask_Changed);
}


SmcUtilitiesChoiceTreeCtrl::~SmcUtilitiesChoiceTreeCtrl()
{
    DetachTasks(GetRootItem());
}


void SmcUtilitiesChoiceTreeCtrl::DetachTasks(const wxTreeItemId& id)    const
{
    if(id.IsOk())
    {
        SmcTaskDef* pTask = GetTaskDef(id);
    
        if(pTask)
        {
            pTask->DetachFromUtlChoiceTree();
        }

        wxTreeItemIdValue cookie;
        wxTreeItemId idChild = GetFirstChild(id, cookie);
        while(idChild.IsOk())
        {
            DetachTasks(idChild);
            idChild = GetNextChild(id, cookie);
        }
    }
}


SmcTaskDef* SmcUtilitiesChoiceTreeCtrl::GetTaskDef(const wxTreeItemId& idTreeItem) const
{
    SmcTaskDef* pTask = static_cast<SmcTaskDef*>(GetItemClientPtr(idTreeItem));

    if(pTask   &&   idTreeItem != pTask->GetUtilityChoiceTreeId())
    {
        pTask = NULL;
    }

    return pTask;
}


#ifdef UNUSED_SMC_CODE
void SmcUtilitiesChoiceTreeCtrl::SetTaskDef(const wxTreeItemId& idTreeItem, SmcTaskDef* pEntryPtr)
{
    SetItemClientPtr(idTreeItem, pEntryPtr);
}
#endif // UNUSED_SMC_CODE


//void SmcUtilitiesChoiceTreeCtrl::InitFonts()
//{
//        smcASSERT(GetRootItem().IsOk());
//    m_fontItalic = GetItemFont(GetRootItem());
//    m_fontItalic.SetPointSize(10);
//    m_fontItalic.SetStyle(wxFONTSTYLE_ITALIC);
//}


//void SmcUtilitiesChoiceTreeCtrl::MakeItalic(const wxTreeItemId& id)
//{
//        smcASSERT(id.IsOk());
//    SetItemFont(id, m_fontItalic);
//}


int SmcUtilitiesChoiceTreeCtrl::InitContents()
{
        smcASSERT(SmcGuiDataManager::GetInstance());

    SmcTaskDef* pTaskRoot = SmcGuiDataManager::GetInstance()->GetTasksRoot();

    SmcArrayOfTreeItemIds arrpLeftIds;
    arrpLeftIds.Add(NULL); // For root item
    pTaskRoot->UpdateInUtilityChoiceTreeCtrl(this, arrpLeftIds);

    if(pTaskRoot->GetUtilityChoiceTreeId().IsOk())
    {
        UpdateChkState(pTaskRoot->GetUtilityChoiceTreeId());
    }

    const SmcTaskDef* pSelectedTask = SmcGuiDataManager::GetInstance()->GetDetailedTaskShown();
    if(pSelectedTask  &&  pSelectedTask->GetUtilityChoiceTreeId().IsOk())
    {
        SelectItem(pSelectedTask->GetUtilityChoiceTreeId());
    }

/*    DeleteRoot();

    SmcGuiDataManager* pDataManager = SmcGuiDataManager::GetInstance();
        smcASSERT(pDataManager);


    SmcTaskDef* pTaskDef = pDataManager->GetTasksRoot();

    pTaskDef->AddToTaskChoiceTree(this);

    // TODO: Error processing, if necessary

    wxTreeItemId idRoot = GetRootItem();
    if(idRoot.IsOk())
    {
        ExpandAll(idRoot);
    }
*/
    return 0;
}


#ifdef UNUSED_SMC_CODE
void SmcUtilitiesChoiceTreeCtrl::OnClose(wxCloseEvent& event)
{
    DetachTasks(GetRootItem());

    event.Skip();
}
#endif // UNUSED_SMC_CODE


void SmcUtilitiesChoiceTreeCtrl::OnItemCheckChanging(wxChkTreeListCtrlEvent& event)
{
        smcASSERT(event.GetItem().IsOk());

    if(!SmcRoleManager::getInstance().IsFeatureAllowed(eUtilitySelectModif))
    {
        event.Veto();
    }
    else
    {
        event.Skip();
    }
}


void SmcUtilitiesChoiceTreeCtrl::OnItemCheckChanged(wxChkTreeListCtrlEvent& event)
{
        smcASSERT(event.GetItem().IsOk());
    SmcTaskDef* pTask = GetTaskDef(event.GetItem());
        smcASSERT(pTask);
        smcASSERT(pTask->GetUtilityChoiceTreeId() == event.GetItem());

    wxArrayTreeItemIds arrDummy;
    int nSelecteds = GetSelections(arrDummy);

    // Unchecking tasks will cause them be removed from the task session tree.
    // If check mark is changed on a single selected task or group (i.e. detailed task shown) 
    // after the task (which is selected task) is removed from the session tree the wxTreeCtrl 
    // (according its implementation logic) will move selection to yhe next task not to leave the 
    // tree without selection. As a result of synchronization this would cause selection in this tree
    // move to the next task too, wheich we don't want to happen.
    // To prevent this we will temporarilly force session tree remove selection for not to change it 
    // after removing this task. Will restore the selection to the same task afterwise.
    // The only case we need to do it only when single selection is being unselected.
    SmcTaskDef* pDtailedTaskToRestore = NULL;
    SmcGuiDataManager* pDataMan = SmcGuiDataManager::GetInstance();
        smcASSERT(pDataMan);

    if(nSelecteds == 1   &&   pTask == pDataMan->GetDetailedTaskShown()   
       &&   wxCHK_UNCHECKED == event.GetChkState())
    {
            smcASSERT(pTask->GetTaskSessionTreeId().IsOk());
        pDtailedTaskToRestore = pTask;
        pDataMan->RemoveDetailedTaskShown(pDtailedTaskToRestore, SMC::SessionTree);
    }

    if(!pTask->IsGroup())
    {
        pTask->Select(event.GetChkState());
    }

    if(pDtailedTaskToRestore)
    {
        // If we have detailed task to restore force all accumulated signals be processed immediately
        SmcSignalManager::GetInstance()->Raise();

        // Then restore the selection again
        pDataMan->SetDetailedTaskShown(pDtailedTaskToRestore, SMC::TaskSelectionTree);
    }
}


void SmcUtilitiesChoiceTreeCtrl::OnItemSelectionChange(wxTreeEvent& event)
{
//    static wxTreeItemId itemLastSelection;

    wxTreeItemId itemSelected = SMC::smcEmptyTreeId;

    wxArrayTreeItemIds arrSelected;
    if(1 == GetSelections(arrSelected))
    {
        itemSelected = arrSelected[0];
    }

    if(!(itemSelected == m_lastSelectedItem))
    {
            smcASSERT(SmcGuiDataManager::GetInstance());

        SmcTaskDef* pTask = NULL;

        if(itemSelected.IsOk())
        {
            pTask = GetTaskDef(itemSelected);
                smcASSERT(pTask);
            SmcGuiDataManager::GetInstance()->SetDetailedTaskShown(pTask, SMC::UtilitySelectionTree);
        }
        else if(m_lastSelectedItem.IsOk())
        {
            pTask = GetTaskDef(m_lastSelectedItem);
                smcASSERT(pTask);
            SmcGuiDataManager::GetInstance()->RemoveDetailedTaskShown(pTask, SMC::UtilitySelectionTree);
        }

//            smcASSERT(SmcSignalManager::GetInstance());
//fprintf(stderr, "Act_1(NULL) Act_2(%s)  ### SmcUtilitiesChoiceTreeCtrl::OnItemSelectionChange()\n", pTask ? "pTask" : "null");
//        SmcSignalManager::GetInstance()->SetDetailViewTask_Changed(NULL);

        m_lastSelectedItem = itemSelected;
    }
}


void SmcUtilitiesChoiceTreeCtrl::OnSmcSignal(wxSmcSignalEvent& event)
{
//        smcASSERT(smcSig_TaskSelectionChanged  &  event.GetSignalType());
        smcASSERT(SmcGuiDataManager::GetInstance());

    if(smcSig_OptionsChanged  &  event.GetSignalType())
    {
        if(smcOpt_TreeImage  &  event.GetOptionsChanged())
        {
            SetImageList(SmcMainFrame::GetInstance()->GetTreeImgListOfSelectedType(), 8);
        }
    }

    if(smcSig_DetailViewTask_Changed  &  event.GetSignalType())
    {
        const SmcTaskDef* pNewTask = event.GetDetailViewTask();

        // See if there are selected items in the control
        int nSelected = 0;

        {
            wxArrayTreeItemIds arrSelItems;
            nSelected = GetSelections(arrSelItems);
            // We don't need arrSelItems any more
        }

        // Clear selection if non-NULL task is selected as Detail View Task
        if(pNewTask)
        {
            wxTreeItemId id = pNewTask->GetUtilityChoiceTreeId();
            if(!id.IsOk())
            {
                // Utility Selection Tree does not contain pNewTask
                if(nSelected > 0)
                {
                    m_lastSelectedItem = SMC::smcEmptyTreeId;
                    UnselectAll();
                }
            }
            else if(!IsSelected(id))
            {
                SelectItem(id);
            }
        }
        else if(nSelected > 0)
        {
            m_lastSelectedItem = SMC::smcEmptyTreeId;
            UnselectAll();
        }
    }

    if(smcSig_ActiveTasksSetChanged  &  event.GetSignalType())
    {
        InitContents();
    }

    if(smcSig_TaskSelectionChanged  &  event.GetSignalType())
    {
        size_t nChanges = 0;
        const SmcTaskDef* pTask;

        // Check match of newly selected tasks
        const SmcArrayConstTaskDefs& arrTasksSelected = event.GetSelectedTasks();
        size_t n = arrTasksSelected.GetCount();
        while(n--)
        {
            pTask = arrTasksSelected[n];
            if(pTask->IsUtility()  &&  !pTask->IsGroup())
            {
                    smcASSERT(pTask->GetUtilityChoiceTreeId().IsOk());
                    smcASSERT(wxCHK_CHECKED == pTask->GetSelectionState());
                if(wxCHK_CHECKED != GetCheckState(pTask->GetUtilityChoiceTreeId()))
                {
                    SetCheckState(pTask->GetUtilityChoiceTreeId(), wxCHK_CHECKED);
                    ++nChanges;
                }
            }
        }

        // Check match of newly unselected tasks
        const SmcArrayConstTaskDefs& arrTasksUnselected = event.GetUnselectedTasks();
        n = arrTasksUnselected.GetCount();
        while(n--)
        {
            pTask = arrTasksUnselected[n];
            if(pTask->IsUtility()  &&  !pTask->IsGroup())
            {
                    smcASSERT(pTask->GetUtilityChoiceTreeId().IsOk());
                    smcASSERT(wxCHK_UNCHECKED == pTask->GetSelectionState());
                if(wxCHK_UNCHECKED != GetCheckState(pTask->GetUtilityChoiceTreeId()))
                {
                    SetCheckState(pTask->GetUtilityChoiceTreeId(), wxCHK_UNCHECKED);
                    ++nChanges;
                }
            }
        }

        if(nChanges > 0)
        {
            UpdateChkState(GetRootItem());
        }
    }
}



//////////////////////////////////////////////////////////////////////////////////////
// SmcTasksSessionTreeCtrl implementation


SmcTasksSessionTreeCtrl* SmcTasksSessionTreeCtrl::ms_pThis = NULL;

//IMPLEMENT_DYNAMIC_CLASS(SmcTasksSessionTreeCtrl, wxTreeListCtrl)
//IMPLEMENT_CLASS(SmcTasksSessionTreeCtrl, wxTreeListCtrl)
BEGIN_EVENT_TABLE(SmcTasksSessionTreeCtrl, wxExtTreeListCtrl)
    EVT_TREE_KEY_DOWN(wxID_ANY, SmcTasksSessionTreeCtrl::OnTreeKeyDown)
    EVT_TREE_ITEM_RIGHT_CLICK(SMC::ID_FRM_TASKTREE, SmcTasksSessionTreeCtrl::OnItemRClick)
//    EVT_MENU(SMC::mnupTasks_Expand, SmcTasksSessionTreeCtrl::OnMakeGroupExpand)
    EVT_MENU(SMC::mnupTasks_ExpandAll,      SmcTasksSessionTreeCtrl::OnMnuExpandAll)
    EVT_MENU(SMC::mnupTasks_ExpandOneLevel, SmcTasksSessionTreeCtrl::OnMnuExpandCompact)
    EVT_MENU(SMC::mnupTasks_ExpandToGroups, SmcTasksSessionTreeCtrl::OnMnuExpandGrpLvl)
    EVT_MENU(SMC::mnupTasks_Remove,         SmcTasksSessionTreeCtrl::OnTaskRemove)
    EVT_MENU(SMC::mnupTasks_RunNow,         SmcTasksSessionTreeCtrl::OnTaskExecute)
    EVT_MENU(SMC::mnupTasks_LastRun_RunAgain,    SmcTasksSessionTreeCtrl::OnExecuteLastAgain)
    EVT_MENU(SMC::mnupTasks_LastRun_RestoreSel,  SmcTasksSessionTreeCtrl::OnRestoreLastSelection)
    EVT_MENU(SMC::mnupTasks_Breakpoint,     SmcTasksSessionTreeCtrl::OnTaskBpStateChange)
    EVT_MENU(SMC::mnupTasks_BrkptSetAll,    SmcTasksSessionTreeCtrl::OnSetBreakOnTask)
    EVT_MENU(SMC::mnupTasks_BrkptClearAll,  SmcTasksSessionTreeCtrl::OnClearBreakOnTask)
    EVT_MENU(SMC::mnupTasks_Find_ByName,    SmcTasksSessionTreeCtrl::OnFindByName)
    EVT_MENU(SMC::mnupTasks_Find_ByAttr,    SmcTasksSessionTreeCtrl::OnFindByAttr)
    EVT_MENU(SMC::mnupTasks_Find_Next,      SmcTasksSessionTreeCtrl::OnFindNext)
    EVT_MENU(SMC::mnupTasks_Find_ClearResults, SmcTasksSessionTreeCtrl::OnClearBold)
    EVT_MENU(SMC::mnupTasks_SetCurrRunTaskDetailed, SmcTasksSessionTreeCtrl::OnShowDetailOfRunningTask)
    EVT_MENU(SMC::mnupTasks_Properties,     SmcTasksSessionTreeCtrl::OnProperties)
    EVT_SMC_SIGNAL_RAISED(wxID_ANY,         SmcTasksSessionTreeCtrl::OnSmcSignal)
    EVT_TREE_SEL_CHANGED(SMC::ID_FRM_TASKTREE, SmcTasksSessionTreeCtrl::OnItemSelectionChange)
END_EVENT_TABLE()


SmcTasksSessionTreeCtrl::SmcTasksSessionTreeCtrl(wxWindow* pParent, wxWindowID id, 
                                               const wxPoint& pos, const wxSize& size, wxConfigBase* pCfg)
    : wxExtTreeListCtrl(pParent, id, pos, size,
                        wxTR_HAS_BUTTONS | wxTR_FULL_ROW_HIGHLIGHT | wxTR_LINES_AT_ROOT | wxTR_MULTIPLE)
//    , m_bDisableSignalSend(false)
    , m_pAttrRecords(NULL)
    , m_clrRunningHghlght(140, 170, 140)
{
    SetImageList(SmcMainFrame::GetInstance()->GetSessionTreeImgList());

    wxString strTaskSessionLayoutPath = SmcMainFrame::ms_szLayoutName;
    strTaskSessionLayoutPath << "/" << SmcTasksSessionTreeCtrl::ms_szLayoutName;

    //int debugDummy;
    pCfg->SetPath(strTaskSessionLayoutPath);
//    debugDummy = AddEtlcColumn("Tasks selected for run session", pCfg, 360);
    /*debugDummy =*/ AddEtlcColumn("Session tasks", pCfg, 360);
        //smcASSERT(keTree == debugDummy);
    pCfg->SetPath(strTaskSessionLayoutPath);
    /*debugDummy =*/ AddEtlcColumn("Instruments", pCfg);
        //smcASSERT(keHWtype == debugDummy);
    pCfg->SetPath(strTaskSessionLayoutPath);
    /*debugDummy =*/ AddEtlcColumn("Loadboards", pCfg);
        //smcASSERT(keLbdType == debugDummy);
    pCfg->SetPath(strTaskSessionLayoutPath);
    /*debugDummy =*/ AddEtlcColumn("Total", pCfg, 50, -1, wxALIGN_CENTRE);
        //smcASSERT(keTotal == debugDummy);

    pCfg->SetPath(strTaskSessionLayoutPath);
    /*debugDummy =*/ AddEtlcColumn("Aborted", pCfg, 60, -1, wxALIGN_CENTRE);
        //smcASSERT(keAborted == debugDummy);

    pCfg->SetPath(strTaskSessionLayoutPath);
    /*debugDummy =*/ AddEtlcColumn("Failed", pCfg, 50, -1, wxALIGN_CENTRE);
        //smcASSERT(keFailed == debugDummy);
    pCfg->SetPath(strTaskSessionLayoutPath);
    /*debugDummy =*/ AddEtlcColumn("Last Run", pCfg, 130, -1, wxALIGN_CENTRE);
        //smcASSERT(keLastRun == debugDummy);
    pCfg->SetPath(strTaskSessionLayoutPath);
    /*debugDummy =*/ AddEtlcColumn("Time", pCfg, 90, -1, wxALIGN_CENTRE);
        //smcASSERT(keTime == debugDummy);
//        smcASSERT(GetEtlcColumn(keTime));
//    GetEtlcColumn(keTime)->SetPosition(-1);

/*
#if USE_ABORTED_COLUMN
    GetEtlcColumn(keAborted)->SetPosition(keAborted);
    GetEtlcColumn(keLastRun)->SetPosition(keLastRun);
    GetEtlcColumn(keTime)->SetPosition(keTime);
#else
    // Temporary adjustment to disable previously saved value
    GetEtlcColumn(keLastRun)->SetPosition(keLastRun);
    GetEtlcColumn(keTime)->SetPosition(keTime);
#endif
*/

//    if(!Preferences::GetExpandAllCB())  // if(!Preferences::ContinueOnError())
//    {
//        GetEtlcColumn(keAborted)->SetPosition(-1);
//    }

    RealizeColumns();

    if(!Preferences::GetContOnErrorCB())  // if(!Preferences::ContinueOnError())
    {
        GetEtlcColumn(keAborted)->Show(false);
    }


//    SetColumnWidth(0, 360);

        smcASSERT(ms_pThis == NULL);
    ms_pThis = this;
//    SetColumnWidth(1, 110);
//    SetColumnWidth(2,  40);

//    SmcSignalManager::GetInstance()->Register(this, smcSig_TaskSelectionChanged | smcSig_StartOfTask | smcSig_EndOfTask);

    wxAcceleratorEntry accEntries[3];
    accEntries[0].Set(wxACCEL_CTRL, (int)'G', SMC::mnupTasks_Find_Next);
    accEntries[1].Set(wxACCEL_NORMAL, WXK_DELETE, SMC::mnupTasks_Remove);
    accEntries[2].Set(wxACCEL_NORMAL, WXK_RETURN, SMC::mnupTasks_RunNow);
    wxAcceleratorTable accTable(3, accEntries);
    SetAcceleratorTable(accTable);
}


SmcTasksSessionTreeCtrl::~SmcTasksSessionTreeCtrl()
{
//    DetachTasks(GetRootItem());
    ms_pThis = NULL;
}


void SmcTasksSessionTreeCtrl::DetachTasks(const wxTreeItemId& id)    const
{
    if(id.IsOk())
    {
        SmcTaskDef* pTask = GetTaskDef(id);

        if(pTask)
        {
            pTask->DetachFromSessionTree();
        }
    
        wxTreeItemIdValue cookie;
        wxTreeItemId idChild = GetFirstChild(id, cookie);
        while(idChild.IsOk())
        {
            DetachTasks(idChild);
            idChild = GetNextChild(id, cookie);
        }
    }
}


void SmcTasksSessionTreeCtrl::UpdateDataWithSubnodes(const wxTreeItemId& id, const bool* pbUsePdb)
{
    if(id.IsOk())
    {
        SmcTaskDef* pTask = GetTaskDef(id);

        bool bUsePdb = true;
//        if(pbUsePdb)
//        {
//            bUsePdb = *pbUsePdb;
//        }
//        else
//        {
//                smcASSERT(SmcMainFrame::GetInstance());
//            bUsePdb = SmcMainFrame::GetInstance()->IsShowingPdbData();
//        }

        UpdateItemImages(id, false, false, &bUsePdb);

        if(pTask)
        {
            pTask->UpdateDataInTaskSessionTree(this, &bUsePdb);
        }

        wxTreeItemIdValue cookie;
        wxTreeItemId idChild = GetFirstChild(id, cookie);

        while(idChild.IsOk())
        {
            UpdateDataWithSubnodes(idChild, pbUsePdb);
            idChild = GetNextChild(id, cookie);
        }
    }
}


void SmcTasksSessionTreeCtrl::UpdateDataUpByTree(const SmcArrayConstTaskDefs& arrpTasks)
{
    SmcArrayConstTaskDefs arrGroupsToUpdate;

    const SmcTaskDef* pTask;
    size_t i, nTasks = arrpTasks.GetCount();
    int n;
    for(i = 0;   i < nTasks;   ++i)
    {
        // For all parents...
        pTask = arrpTasks[i]->GetParent();
        if(pTask)
        {
            // If the parent have not been added to 'arrGroupsToUpdate' yet...
            n = arrGroupsToUpdate.GetCount();
            while(n--)
            {
                if(pTask == arrGroupsToUpdate[n])
                {
                    break;
                }
            }

            // Add the parent to 'arrGroupsToUpdate'
            if(n < 0)
            {
                arrGroupsToUpdate.Add(pTask);
            }
        }
    }

    // Now update all valid "parents" we got
//    int status;
    nTasks = arrGroupsToUpdate.GetCount();
    for(i = 0;   i < nTasks;   ++i)
    {
        pTask = arrGroupsToUpdate[i];

            smcASSERT(pTask);

        if(pTask->GetTaskSessionTreeId().IsOk())
        {
            UpdateItemImages(pTask->GetTaskSessionTreeId(), false, false);
/*
                smcASSERT(8 > GetItemImage(pTask->GetTaskSessionTreeId()));
    
            status = pTask->GetLastRunGeneralStatus();
                smcASSERT(0 <= status   &&   status < 8);

            // Adjust for break-on-task image
            if(pTask->IsBreakOnTaskSet())
            {
                status |= IMGID_CHK; // In session tree IMGID_CHK used to get an icon with brkpt image
            }

            if(status != GetItemImage(pTask->GetTaskSessionTreeId()))
            {
                SetItemImage(pTask->GetTaskSessionTreeId(), status, wxTreeItemIcon_Normal);
                SetItemImage(pTask->GetTaskSessionTreeId(), status, wxTreeItemIcon_Selected);
            }
*/    
            pTask->UpdateDataInTaskSessionTree(this);
        }
    }

    // And do the same for grand-parents
    if(nTasks > 0)
    {
        UpdateDataUpByTree(arrGroupsToUpdate);
    }
}


SmcTaskDef* SmcTasksSessionTreeCtrl::GetTaskDef(const wxTreeItemId& idTreeItem) const
{
    if(!idTreeItem.IsOk())
        return NULL;

    wxChkTreeItemData* pItemData = static_cast<wxChkTreeItemData*>(GetItemData(idTreeItem));
        smcASSERT(pItemData);

    SmcTaskDef* pTask = static_cast<SmcTaskDef*>(pItemData->GetPtr());

    if(pTask   &&   idTreeItem != pTask->GetTaskSessionTreeId())
    {
        pTask = NULL;
    }

    return pTask;
}


#ifdef UNUSED_SMC_CODE
void SmcTasksSessionTreeCtrl::SetTaskDef(const wxTreeItemId& idTreeItem, SmcTaskDef* pTaskPtr)
{
    SetItemData(idTreeItem, new wxChkTreeItemData(pTaskPtr));
}
#endif // UNUSED_SMC_CODE


void SmcTasksSessionTreeCtrl::InitFonts()
{
//        smcASSERT(GetRootItem().IsOk());
//    m_fontItalic = GetItemFont(GetRootItem());
//    m_fontItalic.SetPointSize(10);
//    m_fontItalic.SetStyle(wxFONTSTYLE_ITALIC);

    wxExtTreeListCtrl::InitFonts();

    m_clrNormalBckgr = GetItemBackgroundColour(GetRootItem());
}


//void SmcTasksSessionTreeCtrl::MakeItalic(const wxTreeItemId& id)
//{
//        smcASSERT(id.IsOk());
//    SetItemFont(id, m_fontItalic);
//}


#ifdef UNUSED_SMC_CODE
int SmcTasksSessionTreeCtrl::InitContents()
{
        smcASSERT(SmcGuiDataManager::GetInstance());
        smcASSERT(SmcMainFrame::GetInstance());
    bool bUsePdb = true; //SmcMainFrame::GetInstance()->IsShowingPdbData();

    SmcTaskDef* pTaskRoot = SmcGuiDataManager::GetInstance()->GetTasksRoot();
    
    SmcArrayOfTreeItemIds arrpLeftIds;
    arrpLeftIds.Add(NULL); // For root item
    pTaskRoot->UpdateInTaskSessionTreeCtrl(this, arrpLeftIds, bUsePdb);

    const SmcTaskDef* pSelectedTask = SmcGuiDataManager::GetInstance()->GetDetailedTaskShown();
    if(pSelectedTask  &&  pSelectedTask->GetTaskSessionTreeId().IsOk())
    {
        SelectItem(pSelectedTask->GetTaskSessionTreeId());
        EnsureVisible(pSelectedTask->GetTaskSessionTreeId());
    }


/*    DeleteRoot();

    SmcGuiDataManager* pDataManager = SmcGuiDataManager::GetInstance();
        smcASSERT(pDataManager);


    SmcTaskDef* pTaskDef = pDataManager->GetTasksRoot();

    pTaskDef->AddToTaskChoiceTree(this);

    // TODO: Error processing, if necessary

    wxTreeItemId idRoot = GetRootItem();
    if(idRoot.IsOk())
    {
        ExpandAll(idRoot);
    }
*/
    return 0;
}
#endif // UNUSED_SMC_CODE

/*
int SmcTasksSessionTreeCtrl::GetColumnNdx(const int columnType) const
{
    static const int arrFixedNdx[] = 
    {  
        -1, // keNone
         1, // keHWtype
         2, // keTotal
         3, // keFailed
         4, // keAborted
        -1, // keTime
         5  // keSlotStart
    };

    // For non-slot columns...
    if(columnType < keSlotStart)
    {
        return arrFixedNdx[columnType];
    }

    // For slot columns
    int ndxColumn = arrFixedNdx[keSlotStart] + (columnType - keSlotStart);

    // Check if slot column index is not out of range
    if(ndxColumn < GetColumnCount())
    {
        return ndxColumn;
    }

    // if out of range...
    return -1;
}


int SmcTasksSessionTreeCtrl::GetColumnType(const int ndxColumn, wxString* pStrName) const
{
    static const int arrFixedTypes[] = 
    {  
        keNone,
        keHWtype,
        keTotal,
        keFailed,
        keAborted,
        // keTime,
        keSlotStart
    };

    static const char* szFixedTitles[] = 
    {  
        "Tasks selected for run session",
        "HW Type",
        "Total",
        "Failed",
        "Aborted",
        // "Time",
    };

    if(pStrName)
    {
        pStrName->Empty();
    }

    if(0 <= ndxColumn < 0    &&   ndxColumn < GetColumnCount())
    {
        if(ndxColumn < 5)
        {
            if(pStrName)
            {
                *pStrName = szFixedTitles[ndxColumn];
            }
            return arrFixedTypes[ndxColumn];
        }
        else
        {
            int slotNum = ndxColumn - 5;
            if(pStrName)
            {
                *pStrName = wxString::Format("Slot %d", slotNum);
            }
    
            return keSlotStart + slotNum;
        }
    }

    return -1;
}
*/

void SmcTasksSessionTreeCtrl::OnStartExecution(wxArrayInt& arrNdxTasksToRun)
{
    SmcGuiDataManager* pDataManager = SmcGuiDataManager::GetInstance();
        smcASSERT(pDataManager);

    wxTreeItemId id;
    SmcTaskDef* pTask;
    size_t i, nTasks = arrNdxTasksToRun.GetCount();
    for(i = 0;   i < nTasks;   ++i)
    {
        pTask = pDataManager->GetTaskFromUdsIndex(arrNdxTasksToRun[i]);
            smcASSERT(pTask);
            smcASSERT(wxCHK_CHECKED == pTask->GetSelectionState());
        id = pTask->GetTaskSessionTreeId();
            smcASSERT(id.IsOk());

            smcASSERT(!pTask->IsGroup());
        pTask->SetLastRunGeneralStatus(IMGID_NOT_RUN);

        // Adjust for break-on-task image
        int idImg = (pTask->IsBreakOnTaskSet()  ?  IMGID_NRUN_BKPT : IMGID_NOT_RUN);

        SetItemImage(id, idImg, wxTreeItemIcon_Normal);
        SetItemImage(id, idImg, wxTreeItemIcon_Selected);

        // Update status up by tree
        pTask = pTask->GetParent();
        while(pTask)
        {
                smcASSERT(pTask->GetTaskSessionTreeId().IsOk());
//                smcASSERT(8 > GetItemImage(pTask->GetTaskSessionTreeId())  ||  pTask->IsBreakOnTaskSet());

            // Adjust for break-on-task image
            int idImg = (pTask->IsBreakOnTaskSet()  ?  IMGID_NRUN_BKPT : IMGID_NOT_RUN);

            if(idImg != GetItemImage(pTask->GetTaskSessionTreeId()))
            {
                SetItemImage(pTask->GetTaskSessionTreeId(), idImg, wxTreeItemIcon_Normal);
                SetItemImage(pTask->GetTaskSessionTreeId(), idImg, wxTreeItemIcon_Selected);
            }
            pTask = pTask->GetParent();
        }
    }
}


void SmcTasksSessionTreeCtrl::AddTaskIDs(const wxTreeItemId& item, wxArrayInt& arrSelectedTaskNdxs) const
{
    wxTreeItemIdValue cookie;
    wxTreeItemId idChild = GetFirstChild(item, cookie);

    if(idChild.IsOk())
    {
        // Add indexes of all child items
        do
        {
            AddTaskIDs(idChild, arrSelectedTaskNdxs);

            idChild = GetNextChild(item, cookie);

        } while(idChild.IsOk());
    }
    else
    {
        // Add indexes of all child items
        arrSelectedTaskNdxs.Add(GetTaskDef(item)->GetUDSTaskIndex());
    }
}


bool SmcTasksSessionTreeCtrl::GetSelectedTaskIDs(wxArrayInt& arrSelectedTaskNdxs) const
{
    wxArrayTreeItemIds arrSelectedIDs;

    wxTreeItemId id;
    wxTreeItemIdValue cookie;
    wxTreeItemId idChild;
    bool bAllIncluded;
    bool bNoneIncluded;

//    SmcArrayConstTaskDefs arrpGroupsToCheck;
//    SmcTaskDef* pTask;
    int n, ndx;
    size_t i, nSelected = GetSelections(arrSelectedIDs);

    if(nSelected == 0)
    {
        return false;
    }

    for(i = 0;   i < nSelected;   ++i)
    {
        id = arrSelectedIDs[i];

        bAllIncluded = true;
        bNoneIncluded = true;

        idChild = GetFirstChild(id, cookie);
        if(!idChild.IsOk())
        {
            // Get task's UDS_UTL task index ...
            ndx = GetTaskDef(id)->GetUDSTaskIndex();

            // ...and add to arrSelectedTaskNdxs if none yet added
            n = arrSelectedTaskNdxs.GetCount();
            while(n--)
            {
                if(ndx == arrSelectedTaskNdxs[n])
                {
                    break;
                }
            }

                smcASSERT(n < 0);  // <-- Remove the 'already there' verification above ^ after some 
                                   // quarantine time when this code becomes final.
            if(n < 0)
            {
                arrSelectedTaskNdxs.Add(ndx);
            }
        }
        else // i.e. if 'id' is a node item
        {
            do
            {
                // Check that all or no subitems are included into selection
                n = nSelected;
                while(n--)
                {
                    if(idChild == arrSelectedIDs[n])
                    {
                        bNoneIncluded = false;
                        break;
                    }
                }
    
                if(n < 0)
                {
                    bAllIncluded = false;
                    if(!bNoneIncluded)
                    {
                        break;
                    }
                }

                idChild = GetNextChild(id, cookie);

            } while(idChild.IsOk());

            if(bNoneIncluded)
            {
                AddTaskIDs(id, arrSelectedTaskNdxs);
            }
            else if(!bAllIncluded)
            {
                arrSelectedTaskNdxs.Clear();

                ::wxMessageBox("Only part of subtasks of a group is selected while the group itself is included in the selection.\n"
                               "This creates an ambiguity since selecting a group means selecting all tasks in the group.\n"
                               "Please correct the selection and try again.", "Ambiguous selection", wxOK | wxICON_EXCLAMATION, SmcMainFrame::GetInstance());

                return false;
            }
        }

    }

    return true;
}


void SmcTasksSessionTreeCtrl::ClearLastSelection()
{
    m_arrLastPartSelRunTasks.Empty();
}


void SmcTasksSessionTreeCtrl::SaveSelection()
{
    ClearLastSelection();

    wxArrayTreeItemIds arrSelectedIDs;
    size_t i, nSelected = GetSelections(arrSelectedIDs);
    for(i = 0;   i < nSelected;   ++i)
    {
            smcASSERT(GetTaskDef(arrSelectedIDs[i]));
        m_arrLastPartSelRunTasks.Add(GetTaskDef(arrSelectedIDs[i]));
    }
}


bool SmcTasksSessionTreeCtrl::RestoreLastSelection()
{
    wxArrayTreeItemIds arrSelectedIDs;
    SmcTaskDef* pTask;
    bool bExactMatch = true;
    size_t i, nSelected = m_arrLastPartSelRunTasks.GetCount();
    for(i = 0;   i < nSelected;   ++i)
    {
        pTask = m_arrLastPartSelRunTasks[i];
        if(pTask->GetTaskSessionTreeId().IsOk())
        {
            arrSelectedIDs.Add(pTask->GetTaskSessionTreeId());
            EnsureVisible(pTask->GetTaskSessionTreeId());
        }
        else
        {
            bExactMatch = false;
        }
    }

    nSelected = arrSelectedIDs.GetCount();
    if(nSelected > 0)
    {
        UnselectAll();
        for(i = 0;   i < nSelected;   ++i)
        {
            SelectItem(arrSelectedIDs[i], NULL, false);
        }
    }

    return bExactMatch;
}


void SmcTasksSessionTreeCtrl::ClearBoldItems()
{
    size_t n = m_arrTasksInBold.GetCount();
    while(n--)
    {
        if(m_arrTasksInBold[n]->GetTaskSessionTreeId().IsOk())
        {
            SetItemBold(m_arrTasksInBold[n]->GetTaskSessionTreeId(), false);
        }
    }
    m_arrTasksInBold.Clear();
}


size_t SmcTasksSessionTreeCtrl::GetBoldItemsCount()
{
    size_t n = m_arrTasksInBold.GetCount();
    while(n--)
    {
        if(!m_arrTasksInBold[n]->GetTaskSessionTreeId().IsOk())
        {
            m_arrTasksInBold.RemoveAt(n);
        }
    }
    return m_arrTasksInBold.GetCount();
}


#ifdef UNUSED_SMC_CODE
void SmcTasksSessionTreeCtrl::ClearAttrRecords()
{
    if(m_pAttrRecords)
    {
        size_t n = m_pAttrRecords->GetCount();
        while(n--)
        {
            delete m_pAttrRecords->Item(n);
        }
        delete m_pAttrRecords;
        m_pAttrRecords = NULL;
    }
}
#endif // UNUSED_SMC_CODE



////////////////////////////////////////////////////////////////////////////////////
// Event handlers

#ifdef UNUSED_SMC_CODE
void SmcTasksSessionTreeCtrl::OnClose(wxCloseEvent& event)
{
    DetachTasks(GetRootItem());

    event.Skip();
}
#endif // UNUSED_SMC_CODE


void SmcTasksSessionTreeCtrl::OnTreeKeyDown(wxTreeEvent& event)
{
    if(' ' == event.GetKeyEvent().GetKeyCode()
       &&   m_itemExecuting.IsOk()
       &&   !SmcGuiDataManager::GetInstance()->IsDetailedViewCurrRunningTask())
    {
        wxCommandEvent dummyCmdEvt;
        OnShowDetailOfRunningTask(dummyCmdEvt);
    }
    else
    {
        event.Skip();
    }
}


void SmcTasksSessionTreeCtrl::OnItemSelectionChange(wxTreeEvent& event)
{
    wxTreeItemId itemSelected = SMC::smcEmptyTreeId;

    wxArrayTreeItemIds arrSelected;
    if(1 == GetSelections(arrSelected))
    {
        itemSelected = arrSelected[0];
    }
    else
    {
        // If detailed view task is specified when selecting multiple tasks make it void.
        const SmcTaskDef* pDetViewTask = SmcGuiDataManager::GetInstance()->GetDetailedTaskShown();
        if(pDetViewTask)
        {
            SmcGuiDataManager::GetInstance()->RemoveDetailedTaskShown(pDetViewTask, SMC::AnySource); //SMC::SessionTree);
            m_lastSelectedItem = itemSelected; // == SMC::smcEmptyTreeId
            return;
        }
    }

    if(!(itemSelected == m_lastSelectedItem))
    {
            smcASSERT(SmcGuiDataManager::GetInstance());

        if(itemSelected.IsOk())
        {
            SmcTaskDef* pTask = GetTaskDef(itemSelected);
                smcASSERT(pTask);

            SmcGuiDataManager::GetInstance()->SetDetailedTaskShown(pTask, SMC::SessionTree);
        }
        else if(m_lastSelectedItem.IsOk())
        {
            SmcTaskDef* pTask = GetTaskDef(m_lastSelectedItem);
                smcASSERT(pTask);

            SmcGuiDataManager::GetInstance()->RemoveDetailedTaskShown(pTask, SMC::SessionTree);
        }

        m_lastSelectedItem = itemSelected;
    }

    event.Skip();

/*
//    static wxTreeItemId itemLastSelection;

    wxTreeItemId item = GetSelection();

    if(!m_bDisableSignalSend)
    {
//    fprintf(stderr, "####======== OnSelChange()...\n");
    
        if(item.IsOk())
        {
            if(!(item == m_lastSelectedItem))
            {
//    fprintf(stderr, "####======== SENDING SIGNAL...\n");
                SmcTaskDef* pTask = GetTaskDef(item);
                    smcASSERT(pTask);
//                    smcASSERT(SmcSignalManager::GetInstance());
//fprintf(stderr, "Act_2(NULL) Act_1(%s)  ### SmcTasksSessionTreeCtrl::OnItemSelectionChange()\n", pTask ? "pTask" : "null");
//                SmcSignalManager::GetInstance()->SetDetailViewTask_Changed(pTask);
                    smcASSERT(SmcGuiDataManager::GetInstance());
                SmcGuiDataManager::GetInstance()->SetDetailedTaskShown(pTask, SMC::SessionTree);
            }
        }

    }
    m_lastSelectedItem = item;
*/
}


void SmcTasksSessionTreeCtrl::OnItemRClick(wxTreeEvent& event)
{
    wxTreeItemId id = event.GetItem();

    if(!IsSelected(id))
    {
        SelectItem(event.GetItem(), (wxTreeItemId*)NULL, false);
    }

    wxArrayTreeItemIds arrSelectedIDs;
    size_t nSelected = GetSelections(arrSelectedIDs);

    if(nSelected == 0)
    {
        // Weird, but somehow sometimes it happens, regardless that the code above provides at least
        // one item selected. Can not reproduce intentionally. So, just for prophylactics...
        return;
    }

    const SmcTaskDef* pTask = NULL;
    wxString strTask;
    if(nSelected == 1)
    {
            smcASSERT(event.GetItem() == arrSelectedIDs[0]);

        pTask = GetTaskDef(event.GetItem());
        if(event.GetItem() == GetRootItem())
            strTask += "\"All tasks\"";
        else
        {
            strTask << "\"" << pTask->GetExtName() << "\"";

            if(pTask->IsGroup())
                strTask = "group " + strTask;
        }
    }

    // Create an array of correspondent seleted SmcTaskDef* pointers
    SmcArrayConstTaskDefs arrpSelTasks;
    for(int i = 0;   i < nSelected;   ++i)
    {
        pTask = GetTaskDef(arrSelectedIDs[i]);
            smcASSERT(pTask);
        arrpSelTasks.Add(pTask);
    }

    // See if selection contains groups...
    bool bHasGroups = false;
    bool bGroupsOnly = true;
    bool bTasksOnly = true;
    int n = nSelected;
    while(n--)
    {
        pTask = arrpSelTasks[n];
        if(pTask->IsGroup())
        {
            bHasGroups = true;
            bTasksOnly = false;
        }
        else
        {
            bGroupsOnly = false;
        }
    }

    if(strTask.IsEmpty())
    {
        if(bTasksOnly)
        {
                smcASSERT(!bGroupsOnly);
            strTask = "Selected Tasks";
        }
        else if(bGroupsOnly)
        {
            strTask = "Selected Groups";
        }
        else
        {
            strTask = "Selection";
        }
    }

    wxMenu menu("");

    if(m_itemExecuting.IsOk()   &&   // !IsSelected(m_itemExecuting)    &&
       !SmcGuiDataManager::GetInstance()->IsDetailedViewCurrRunningTask())
    {
        menu.Append(SMC::mnupTasks_SetCurrRunTaskDetailed, "Select running task\tSpace", "Move selection to running task");
        menu.AppendSeparator();
    }

    if(bHasGroups)
    {
        // See if selection contains sub-nodes
        bool bNoSubNodes = true;
        n = nSelected;
        while(n--)
        {
            pTask = arrpSelTasks[n];
            if(pTask->IsGroup()   &&   HasSubNodes(arrSelectedIDs[n]))
            {
                bNoSubNodes = false;
                break;
            }
        }

        // See if all nodes in selection are expanded till the end
        // See if selection contains 
        bool bIsAlreadyExpanded = true;
        n = nSelected;
        while(n--)
        {
            pTask = arrpSelTasks[n];
            if(pTask->IsGroup())
            {
                if(!IsExpandedToAll(arrSelectedIDs[n]))
                {
                    bIsAlreadyExpanded = false;
                    break;
                }
            }
        }

        if(bNoSubNodes   &&   bIsAlreadyExpanded)
        {
            menu.Append(SMC::mnupTasks_Expand, "Expand " + strTask, "Set expansion level for the group");
            menu.Enable(SMC::mnupTasks_Expand, false);
        }
        else
        {
            // There are groups in selection. Offer to expand.
            wxMenu* subMnuExpand = new wxMenu("");
            subMnuExpand->Append(SMC::mnupTasks_ExpandAll,      "All",  "Find tasks in the tree by name");
            subMnuExpand->Append(SMC::mnupTasks_ExpandOneLevel, "Compact (1 level)", "Expand to one level only");
            subMnuExpand->Append(SMC::mnupTasks_ExpandToGroups, "Show all groups", "Expand to see all group nodes");
    
            menu.AppendSubMenu(subMnuExpand, "Expand " + strTask, "Set expansion level for the group");
    
    //        menu.Append(SMC::mnupTSWtree_Expand, "Expand all " + strTask, "Expand all tasks in the group");
    //        menu.Enable(SMC::mnupTSWtree_Expand, !bIsAlreadyExpanded);
    
            // Decide Enable/Disable state
            menu.Enable(SMC::mnupTasks_ExpandAll, !bIsAlreadyExpanded);
    
            bIsAlreadyExpanded = true;
            n = nSelected;
            while(n--)
            {
                pTask = arrpSelTasks[n];
                if(pTask->IsGroup())
                {
                    if(!IsExpandedTillSpecifiedDepth(arrSelectedIDs[n], 0))
                    {
                        bIsAlreadyExpanded = false;
                        break;
                    }
                }
            }
            menu.Enable(SMC::mnupTasks_ExpandOneLevel, !bIsAlreadyExpanded);
    
    
            bIsAlreadyExpanded = true;
            n = nSelected;
            while(n--)
            {
                pTask = arrpSelTasks[n];
                if(pTask->IsGroup())
                {
                    if(!IsExpandedToNodes(arrSelectedIDs[n]))
                    {
                        bIsAlreadyExpanded = false;
                        break;
                    }
                }
            }
            menu.Enable(SMC::mnupTasks_ExpandToGroups, !(bNoSubNodes  ||  bIsAlreadyExpanded));
        }

        menu.AppendSeparator();
    }

    // Not show "Execute", "Remove", "Last run..." and "Break on task" items for PM_USER
    if(SmcRoleManager::getInstance().IsFeatureAllowed(eMenusOnRClick))
    {
        menu.Append(SMC::mnupTasks_RunNow, "Execute " + strTask + "\tEnter", "Execute selected task now");
        menu.Append(SMC::mnupTasks_Remove, "Remove "  + strTask + "\tDel", "Remove selected task from session");
    
            smcASSERT(SmcMainFrame::GetInstance());
        bool bTesterBusy = SmcMainFrame::GetInstance()->IsTesterBusy();

        if(0 < m_arrLastPartSelRunTasks.GetCount()  &&  !bTesterBusy)
        {
            wxMenu* subMnuLastRun = new wxMenu("");
            subMnuLastRun->Append(SMC::mnupTasks_LastRun_RunAgain,   "Execute again",  "Execute last selection again");
            subMnuLastRun->Append(SMC::mnupTasks_LastRun_RestoreSel, "Restore Selection", "Restore selection on tasks selected for last execution");
    
            menu.AppendSubMenu(subMnuLastRun, "Last Run...", "Tasks participated on last execution");
        }
        else
        {
            menu.Append(SMC::mnupTasks_LastRun_RunAgain, "Last Run...", "Tasks participated on last execution");
            menu.Enable(SMC::mnupTasks_LastRun_RunAgain, false);
        }

        if(bTesterBusy)
        {
            menu.Enable(SMC::mnupTasks_RunNow, false);
            menu.Enable(SMC::mnupTasks_Remove, false);
        }
        else
        {
            menu.Enable(SMC::mnupTasks_RunNow, true); // SmcRoleManager::getInstance().IsFeatureAllowed(eRunMenu));
            menu.Enable(SMC::mnupTasks_Remove, SmcTaskDef::IsManualSelectionAllowed(arrpSelTasks, true));
        }

        // Add "Breakpoint" item only for if all selected tasks are leaf (non-group) 
        if(SmcRoleManager::getInstance().IsFeatureAllowed(eOptionsBreakpoint)  &&  nSelected > 0)
        {
            // See which "breakoint" settings we have
            bool bBrkAllOn = true;
            bool bBrkAllOff = true;

            int nBreaks;
            n = nSelected;

            while(n--)
            {
                pTask = arrpSelTasks[n];

                    smcASSERT(pTask->IsValid());

                nBreaks = pTask->GetNumberOfSubTasksWithBreakEnabled(true);
    
                if(nBreaks)
                {
                    bBrkAllOff = false;
                    if(nBreaks < 0)
                    {
                        bBrkAllOn = false;
                    }
                }
                else
                {
                    bBrkAllOn = false;
                }
            }
    
                smcASSERT(!(bBrkAllOff  &&  bBrkAllOn));

            menu.AppendSeparator();

//            if(bBrkAllOff  ||  bBrkAllOn)
            if(nSelected == 1   &&   !bHasGroups)  // Single leaf task is selected
            {
                    smcASSERT(1 == arrpSelTasks.GetCount()  &&  !arrpSelTasks[0]->IsGroup());

                menu.AppendCheckItem(SMC::mnupTasks_Breakpoint, "Break on task", "Enable/Disable break on task");
                menu.Check(SMC::mnupTasks_Breakpoint, bBrkAllOn);
                menu.Enable(SMC::mnupTasks_Breakpoint, !bTesterBusy);
            }
            else
            {
                if(nSelected > 1)
                {
                    const char* sz = "Set break on all selected tasks";
                    menu.Append(SMC::mnupTasks_BrkptSetAll, sz, sz);
                    sz = "Remove break from all selected tasks";
                    menu.Append(SMC::mnupTasks_BrkptClearAll, sz, sz);
                }
                else
                {
                        smcASSERT(arrpSelTasks[0]->IsGroup());

                    wxString s = "Set break on all tasks of " + strTask;
                    menu.Append(SMC::mnupTasks_BrkptSetAll, s, s);

                    s = "Remove break from all tasks of " + strTask;
                    menu.Append(SMC::mnupTasks_BrkptClearAll, s, s);
                }

                menu.Enable(SMC::mnupTasks_BrkptSetAll,   !(bTesterBusy   ||   bBrkAllOn));
                menu.Enable(SMC::mnupTasks_BrkptClearAll, !(bTesterBusy   ||   bBrkAllOff));
            }
        }
    
        menu.AppendSeparator();
    }
//    menu.Append(SMC::mnupTSWtree_Find,     "Find...", "Select tasks to highlight");

    wxMenu* subMnuFind = new wxMenu("");
    subMnuFind->Append(SMC::mnupTasks_Find_ByName,   "By name...",  "Find tasks in the tree by name");
    subMnuFind->Append(SMC::mnupTasks_Find_ByAttr,   "By attribute...", "Find tasks in the tree by attributes");

    menu.AppendSubMenu(subMnuFind, "Find...", "Find tasks...");

        smcASSERT(SmcGuiDataManager::GetInstance());
    if(SmcGuiDataManager::GetInstance()->GetNumberOfFindResults(SMC::SessionTree))
    {
        if(SmcGuiDataManager::GetInstance()->FindNextAvailable(SMC::SessionTree))
        {
            menu.Append(SMC::mnupTasks_Find_Next, "Find Next\tCTRL+G", "");
        }
    }

    if(GetBoldItemsCount())
    {
        menu.Append(SMC::mnupTasks_Find_ClearResults, "Clear Find Results", "Unmark bold tasks to normal");
    }


    SmcMainFrame* pMainFrame = SmcMainFrame::GetInstance();
    if(!pMainFrame->IsDetailedModeOn()   &&   SmcRoleManager::getInstance().IsFeatureAllowed(eSummaryPanelViewDetailed))
    {
        menu.AppendSeparator();
        menu.Append(SMC::mnupTasks_Properties, "Detailed", "Show task detailed results");
    }
// ATTENTION: TODO:
//    if(Executing something now)
//    {
//        menu.Enable(SMC::mnupTasks_RunNow, false);
//        menu.Enable(SMC::mnupTasks_Remove, false);
//    }



    wxPoint pt = ScreenToClient(::wxGetMousePosition());
    PopupMenu(&menu, pt.x, pt.y);

//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
/*



    SelectItem(event.GetItem());

    wxMenu menu("");

    SmcTaskDef* pTask = GetTaskDef(event.GetItem());
    wxString strTask("\"");
    if(event.GetItem() == GetRootItem())
        strTask += "All selectd tasks";
    else
        strTask += pTask->GetExtName();
    strTask += "\"";

    if(pTask->IsGroup())
    {
        strTask = "group " + strTask;

        if(IsExpandedToAll(event.GetItem())   &&   !HasSubNodes(event.GetItem()))
        {
            menu.Append(SMC::mnupTasks_Expand, "Expand " + strTask, "Set expansion level for the group");
            menu.Enable(SMC::mnupTasks_Expand, false);
        }
        else
        {
            // There are groups in selection. Offer to expand.
            wxMenu* subMnuExpand = new wxMenu("");
            subMnuExpand->Append(SMC::mnupTasks_ExpandAll,      "All",  "Find tasks in the tree by name");
            subMnuExpand->Append(SMC::mnupTasks_ExpandOneLevel, "Compact (1 level)", "Expand to one level only");
            subMnuExpand->Append(SMC::mnupTasks_ExpandToGroups, "Show all groups", "Expand to see all group nodes");
    
            menu.AppendSubMenu(subMnuExpand, "Expand " + strTask, "Set expansion level for the group");
    
            menu.AppendSeparator();
    
    //        menu.Append(SMC::mnupTasks_Expand, "Expand all " + strTask, "Expand all tasks in the group");
    //        menu.Enable(SMC::mnupTasks_Expand, !bIsAlreadyExpanded);
    //        menu.AppendSeparator();
    
            // Decide Enable/Disable state
            // Se if selection contains groups...
            menu.Enable(SMC::mnupTasks_ExpandAll, !IsExpandedToAll(event.GetItem()));
            menu.Enable(SMC::mnupTasks_ExpandOneLevel, !IsExpandedTillSpecifiedDepth(event.GetItem(), 0));
            menu.Enable(SMC::mnupTasks_ExpandToGroups, !IsExpandedToNodes(event.GetItem()));
        }
    }


    menu.Append(SMC::mnupTasks_RunNow, "Execute " + strTask, "Execute selected task now");
    menu.Append(SMC::mnupTasks_Remove, "Remove "  + strTask, "Remove selected task from session");
    menu.AppendSeparator();
    menu.AppendCheckItem(SMC::mnupTasks_Breakpoint, "Breakpoint", "Remove selected task from session");

    menu.Check(SMC::mnupTasks_Breakpoint, pTask->IsBreakOnTaskSet());

        smcASSERT(SmcMainFrame::GetInstance());
    if(SmcMainFrame::GetInstance()->IsTesterBusy())
    {
        menu.Enable(SMC::mnupTasks_RunNow, false);
        menu.Enable(SMC::mnupTasks_Remove, false);
        menu.Enable(SMC::mnupTasks_Breakpoint, false);
    }
    else
    {
        menu.Enable(SMC::mnupTasks_RunNow, true); // SmcRoleManager::getInstance().IsFeatureAllowed(eRunMenu));
        menu.Enable(SMC::mnupTasks_Remove, pTask->IsManualSelectionAllowed());
        menu.Enable(SMC::mnupTasks_Breakpoint, (!pTask->IsGroup()  &&  SmcRoleManager::getInstance().IsFeatureAllowed(eOptionsBreakpoint)));
    }

    wxPoint pt = ScreenToClient(::wxGetMousePosition());
    PopupMenu(&menu, pt.x, pt.y);
*/
}


void SmcTasksSessionTreeCtrl::OnMnuExpandAll(wxCommandEvent& event)
{
    wxArrayTreeItemIds arrSelecteds;
    size_t nSelected = GetSelections(arrSelecteds);

    for(size_t i = 0;   i < nSelected;   ++i)
    {
        if(HasChildren(arrSelecteds[i]))
        {
            ExpandAll(arrSelecteds[i]);
        }
    }
}


void SmcTasksSessionTreeCtrl::OnMnuExpandCompact(wxCommandEvent& event)
{
    wxArrayTreeItemIds arrSelecteds;
    size_t nSelected = GetSelections(arrSelecteds);

    for(size_t i = 0;   i < nSelected;   ++i)
    {
        if(HasChildren(arrSelecteds[i]))
        {
            ExpandTillSpecifiedDepth(arrSelecteds[i], 0);
        }
    }
}


void SmcTasksSessionTreeCtrl::OnMnuExpandGrpLvl(wxCommandEvent& event)
{
    wxArrayTreeItemIds arrSelecteds;
    size_t nSelected = GetSelections(arrSelecteds);

    for(size_t i = 0;   i < nSelected;   ++i)
    {
        if(HasChildren(arrSelecteds[i]))
        {
            ExpandToAllNodes(arrSelecteds[i]);
        }
    }
}


//#define _TEMP_DEBUG_

void SmcTasksSessionTreeCtrl::OnTaskRemove(wxCommandEvent& event)
{
    wxArrayInt arrSelectedTaskNdxs;

    if(GetSelectedTaskIDs(arrSelectedTaskNdxs))
    {
        SmcGuiDataManager* pDataManager = SmcGuiDataManager::GetInstance();
            smcASSERT(pDataManager);
        SmcTaskDef* pTask = NULL;

        SmcArrayTaskDefs arrpSelTasks;

//#ifdef _TEMP_DEBUG_
        SmcArrayConstTaskDefs arrpConstSelTasks;
//#endif

        size_t nSelected = arrSelectedTaskNdxs.GetCount();
        for(int i = 0;   i < nSelected;   ++i)
        {
            pTask = pDataManager->GetTaskFromUdsIndex(arrSelectedTaskNdxs[i]);
                smcASSERT(pTask);
            arrpSelTasks.Add(pTask);
//#ifdef _TEMP_DEBUG_
            arrpConstSelTasks.Add(pTask);
//#endif
        }

//#ifdef _TEMP_DEBUG_
//            smcASSERT(SmcTaskDef::IsManualSelectionAllowed(arrpConstSelTasks, true));
//#endif

        // If called from menu the item is disabled in case if IsManualSelectionAllowed() returns false
        // However if this call is caused by pressing shortcut key this condition should be checked
        if(!SmcTaskDef::IsManualSelectionAllowed(arrpConstSelTasks, true))
        {
            // Do nothing
            return;
        }

        // First remove only non-mandatory tasks
        while(nSelected--)
        {
            pTask = arrpSelTasks[nSelected];
            if(!pTask->IsMandatory())
            {
                pTask->Select(false);
                arrpSelTasks.RemoveAt(nSelected);
            }
        }

        // Then try to remove remaining Mandatory tasks
        arrpSelTasks.Sort(CmpTaskDefByHierLvl);
        nSelected = arrpSelTasks.GetCount();
        for(size_t i = 0;   i < nSelected;   ++i)
        {
                smcASSERT(arrpSelTasks[i]->IsMandatory());
            arrpSelTasks[i]->Select(false);
        }
    }

/*
    wxArrayTreeItemIds arrSelectedIDs;
    size_t nSelected = GetSelections(arrSelectedIDs);

    const SmcTaskDef* pTask = NULL;

    // Create an array of correspondent seleted SmcTaskDef* pointers
    SmcArrayConstTaskDefs arrpSelTasks;
    for(int i = 0;   i < nSelected;   ++i)
    {
        pTask = GetTaskDef(arrSelectedIDs[i]);
            smcASSERT(pTask);
        arrpSelTasks.Add(pTask);
    }

        smcASSERT(SmcTaskDef::IsManualSelectionAllowed(arrpSelTasks, true));

    while(nSelected--)
    {
        GetTaskDef(arrSelectedIDs[nSelected])->Select(false, true);
    }
*/
}


void SmcTasksSessionTreeCtrl::OnTaskExecute(wxCommandEvent& event)
{
    SmcGuiDataManager* pDataManager = SmcGuiDataManager::GetInstance();
        smcASSERT(pDataManager);

    wxArrayInt arrSelectedTaskNdxs;

    if(GetSelectedTaskIDs(arrSelectedTaskNdxs))
    {
        SmcTaskDef::EnsureMandatoryCompleteness(arrSelectedTaskNdxs);
        SaveSelection();
        pDataManager->StartSession(arrSelectedTaskNdxs);

        wxTreeItemId idRoot = GetRootItem();
        if(idRoot.IsOk())
        {
            bool bUsePdb = true; //SmcMainFrame::GetInstance()->IsShowingPdbData();
            UpdateDataWithSubnodes(idRoot, &bUsePdb);
        }
    }

//    wxTreeItemId idItem = GetSelection();
//        smcASSERT(idItem.IsOk());
//
//    SmcTaskDef* pTask = GetTaskDef(idItem);
//        smcASSERT(pTask);
//
//    SmcGuiDataManager* pDataManager = SmcGuiDataManager::GetInstance();
//        smcASSERT(pDataManager);
//
//    wxArrayInt arrSelectedTaskNdxs;
//    size_t nTasks = pTask->GetSelectedTasksIndexes(arrSelectedTaskNdxs);
//        smcASSERT(nTasks == arrSelectedTaskNdxs.GetCount());
//
//    pDataManager->StartSession(arrSelectedTaskNdxs);
}


void SmcTasksSessionTreeCtrl::OnExecuteLastAgain(wxCommandEvent& event)
{
        smcASSERT(m_arrLastPartSelRunTasks.GetCount());
    RestoreLastSelection();
    OnTaskExecute(event);
}


void SmcTasksSessionTreeCtrl::OnRestoreLastSelection(wxCommandEvent& event)
{
        smcASSERT(m_arrLastPartSelRunTasks.GetCount());
    RestoreLastSelection();
}


void SmcTasksSessionTreeCtrl::UpdateItemImages(const wxTreeItemId& id, bool bUpdateChildren, bool bAlsoUpByTree, const bool* pbUsePdb)
{
        smcASSERT(id.IsOk());

    bool bUsePdb = true;
//    if(pbUsePdb)
//    {
//        bUsePdb = *pbUsePdb;
//    }
//    else
//    {
//            smcASSERT(SmcMainFrame::GetInstance());
//        bUsePdb = SmcMainFrame::GetInstance()->IsShowingPdbData();
//    }

    SmcTaskDef* pTask = GetTaskDef(id);
        smcASSERT(pTask);

    int status = pTask->GetWiseSessionTreeImage(); //(bUsePdb  ?  pTask->GetGeneralPdbStatus(true, true) : pTask->GetLastRunGeneralStatus());
//        smcASSERT(0 <= status   &&   status < 8);

//    // Adjust for break-on-task image
//    if(pTask->IsBreakOnTaskSet())
//    {
//        status |= IMGID_CHK; // In session tree IMGID_CHK used to get an icon with brkpt image
//    }

    if(status != GetItemImage(pTask->GetTaskSessionTreeId()))
    {
        SetItemImage(pTask->GetTaskSessionTreeId(), status, wxTreeItemIcon_Normal);
        SetItemImage(pTask->GetTaskSessionTreeId(), status, wxTreeItemIcon_Selected);
    }

    if(bUpdateChildren)
    {
        wxTreeItemIdValue cookie;
        wxTreeItemId idChild = GetFirstChild(id, cookie);
        while(idChild.IsOk())
        {
            UpdateItemImages(idChild, true, false, &bUsePdb); // update only children
            idChild = GetNextChild(id, cookie);
        }
    }

    if(bAlsoUpByTree)
    {
        wxTreeItemId idParent = GetItemParent(id);
        if(idParent.IsOk())
        {
            UpdateItemImages(idParent, false, true, &bUsePdb); // update only parents up by tree
        }
    }
}


void SmcTasksSessionTreeCtrl::UpdateLoadboardsColumn()
{
    SmcTaskDef* pTask;
    wxTreeItemId item = GetRootItem();
    while(item.IsOk())
    {
        pTask = GetTaskDef(item);
            smcASSERT(pTask);

        SetTypeItemText(item, SmcTasksSessionTreeCtrl::keLbdType, 
                        pTask->GetLoadboardsString(true, true, true));

        item = GetNext(item);
    }
}


void SmcTasksSessionTreeCtrl::SetBreakOnSelectedTask(bool bSet)
{
    SmcGuiDataManager* pDataManager = SmcGuiDataManager::GetInstance();
        smcASSERT(pDataManager);

    wxArrayInt arrSelectedTaskNdxs;

    if(GetSelectedTaskIDs(arrSelectedTaskNdxs))
    {
            smcASSERT(SmcMainFrame::GetInstance());
        bool bUsePdb = true; // SmcMainFrame::GetInstance()->IsShowingPdbData();
        size_t nSelected = arrSelectedTaskNdxs.GetCount();
    
        SmcTaskDef* pTask = NULL;
    
        for(int i = 0;   i < nSelected;   ++i)
        {
            pTask = pDataManager->GetTaskFromUdsIndex(arrSelectedTaskNdxs[i]);
                smcASSERT(pTask  &&  pTask->IsValid());
            pTask->SetBreakOnTask(bSet, true);

                smcASSERT(pTask->GetTaskSessionTreeId().IsOk());
            UpdateItemImages(pTask->GetTaskSessionTreeId(), true, true, &bUsePdb);
        }
    }
}


void SmcTasksSessionTreeCtrl::OnTaskBpStateChange(wxCommandEvent& event)
{
    wxArrayTreeItemIds arrSelectedIDs;
    if(GetSelections(arrSelectedIDs))
    {
        SmcTaskDef* pTask = GetTaskDef(arrSelectedIDs[0]);
            smcASSERT(pTask);
            smcASSERT(!pTask->IsGroup());
        SetBreakOnSelectedTask(!pTask->IsBreakOnTaskSet());
    }

/*
    size_t nSelected = GetSelections(arrSelectedIDs);

    SmcTaskDef* pTask = NULL;

    for(int i = 0;   i < nSelected;   ++i)
    {
        pTask = GetTaskDef(arrSelectedIDs[i]);
            smcASSERT(pTask);
            smcASSERT(!pTask->IsGroup());
        pTask->SetBreakOnTask(!pTask->IsBreakOnTaskSet(), true);
    }

//    wxTreeItemId idItem = GetSelection();
//        smcASSERT(idItem.IsOk());

//    SmcTaskDef* pTask = GetTaskDef(idItem);
//        smcASSERT(pTask);
//        smcASSERT(!pTask->IsGroup());

//    pTask->SetBreakOnTask(!pTask->IsBreakOnTaskSet());
*/
}


void SmcTasksSessionTreeCtrl::OnSetBreakOnTask(wxCommandEvent& event)
{
    SetBreakOnSelectedTask(true);
/*
    SmcGuiDataManager* pDataManager = SmcGuiDataManager::GetInstance();
        smcASSERT(pDataManager);

    wxArrayInt arrSelectedTaskNdxs;

    if(GetSelectedTaskIDs(arrSelectedTaskNdxs))
    {
        size_t nSelected = arrSelectedTaskNdxs.GetCount();
    
        SmcTaskDef* pTask = NULL;
    
        for(int i = 0;   i < nSelected;   ++i)
        {
            pTask = pDataManager->GetTaskFromUdsIndex(arrSelectedTaskNdxs[i]);
                smcASSERT(pTask  &&  pTask->IsValid());
            pTask->SetBreakOnTask(true, true);
        }
    }
*/
}


void SmcTasksSessionTreeCtrl::OnClearBreakOnTask(wxCommandEvent& event)
{
    SetBreakOnSelectedTask(false);
/*
    SmcGuiDataManager* pDataManager = SmcGuiDataManager::GetInstance();
        smcASSERT(pDataManager);

    wxArrayInt arrSelectedTaskNdxs;

    if(GetSelectedTaskIDs(arrSelectedTaskNdxs))
    {
        size_t nSelected = arrSelectedTaskNdxs.GetCount();

        SmcTaskDef* pTask = NULL;

        for(int i = 0;   i < nSelected;   ++i)
        {
            pTask = pDataManager->GetTaskFromUdsIndex(arrSelectedTaskNdxs[i]);
                smcASSERT(pTask  &&  pTask->IsValid());
            pTask->SetBreakOnTask(false, true);
        }
    }
*/
}


void SmcTasksSessionTreeCtrl::OnShowDetailOfRunningTask(wxCommandEvent& event)
{
        smcASSERT(SmcGuiDataManager::GetInstance());
    SmcGuiDataManager::GetInstance()->SetDetailedViewCurrRunningTask(true);

    if(m_itemExecuting.IsOk())
    {
        SmcTaskDef* pTask = GetTaskDef(m_itemExecuting);
            smcASSERT(pTask);
        SmcGuiDataManager::GetInstance()->SetDetailedTaskShown(pTask, SMC::SessionTree);
    }
}


void SmcTasksSessionTreeCtrl::OnFindByName(wxCommandEvent& event)
{
    SmcGuiDataManager* pDataMan = SmcGuiDataManager::GetInstance();
        smcASSERT(pDataMan);
    SmcDlgFindByName dlgFindByName(this, SMC::SessionTree);

    // Clear all previous "find" results
    ClearBoldItems();
    pDataMan->ClearFindResults();

    const SmcTaskDef* pTask = NULL;
    int userChoice = dlgFindByName.ShowModal();
    if(userChoice == wxCANCEL   ||   userChoice == wxID_CANCEL)
    {
        return;
    }

    bool bNothingFound = false;

    if(userChoice == SmcDlgFindByName::FindFirst)
    {
        pTask = pDataMan->GetFirstTaskFound(SMC::SessionTree);
        if(pTask)
        {
            pDataMan->SetDetailedTaskShown(pTask, SMC::SessionTree);
            EnsureVisible(pTask->GetTaskSessionTreeId());
        }
        else
        {
            bNothingFound = true;
        }
    }
    else
    {
        if(userChoice == SmcDlgFindByName::MakeBold)
        {
            while(pTask = pDataMan->GetNextTaskFound(SMC::SessionTree))
            {
                    smcASSERT(pTask->GetTaskSessionTreeId().IsOk());
                SetItemBold(pTask->GetTaskSessionTreeId(), true);
                EnsureVisible(pTask->GetTaskSessionTreeId());
                m_arrTasksInBold.Add(pTask);
            }

            if(0 == m_arrTasksInBold.GetCount())
            {
                bNothingFound = true;
            }
            else
            {
                SelectItem(m_arrTasksInBold[0]->GetTaskSessionTreeId());
                EnsureVisible(m_arrTasksInBold[0]->GetTaskSessionTreeId());
                pTask = pDataMan->GetFirstTaskFound(SMC::SessionTree);
                    smcASSERT(pTask == m_arrTasksInBold[0]);
                // pDataMan->ResetCurrFindTaskIndex();
            }
        }
        else
        {
            UnselectAll();

                smcASSERT(userChoice == SmcDlgFindByName::SelectInTree);
            while(pTask = pDataMan->GetNextTaskFound(SMC::SessionTree))
            {
                    smcASSERT(pTask->GetTaskSessionTreeId().IsOk());
                EnsureVisible(pTask->GetTaskSessionTreeId());
                SelectItem(pTask->GetTaskSessionTreeId(), NULL, false);
            }

            wxArrayTreeItemIds arrSelected;
            if(0 == GetSelections(arrSelected))
            {
                bNothingFound = true;
            }
            else
            {
                EnsureVisible(arrSelected[0]);
                pDataMan->ResetCurrFindTaskIndex();
            }
        }

//        pDataMan->ClearFindResults();
    }

    if(bNothingFound)
    {
        wxString str(SmcDlgFindByName::GetCurrentWildcard());
        if(!str.IsEmpty())
        {
            ::wxMessageBox("No match!", "Find results:", wxOK | wxICON_EXCLAMATION, this);
        }
        return;
    }
}


void SmcTasksSessionTreeCtrl::OnFindByAttr(wxCommandEvent& event)
{
    SmcGuiDataManager* pDataMan = SmcGuiDataManager::GetInstance();
        smcASSERT(pDataMan);

#if 1 // old
    wxArrayString parrAttrNames = pDataMan->GetAttributes();
    if (m_pAttrRecords == NULL)
    {
        m_pAttrRecords = new SmcArrayAttrRecordsPtrs;
    }
#endif

    // Clear all previous "find" results
    ClearBoldItems();
    pDataMan->ClearFindResults();

    // New implementation
    SmcArrayAttrNamePtrs arrpAttrNames;
    pDataMan->GetAttrNamesForDialog(arrpAttrNames);

    SelectbyAttribute dlgFindByAttr(this, m_pAttrRecords, &arrpAttrNames, ID_SELECTBYATTRIBUTE, 
                                    wxDefaultPosition, wxSize(500, 340), false);

    const SmcTaskDef* pTask = NULL;
    int userChoice = dlgFindByAttr.ShowModal();

    // Clean up arrpAttrNames
    size_t n = arrpAttrNames.GetCount();
    while(n--)
    {
        delete arrpAttrNames[n];
    }
    arrpAttrNames.Clear();

    // Check return value
    if(userChoice == wxID_CANCEL  ||  userChoice == wxCANCEL)
    {
        return;
    }

    bool bNothingFound = false;

    if(0 == m_pAttrRecords->GetCount())
    {
        UnselectAll();
        return;
    }

    if(0 == pDataMan->ApplyFind(m_pAttrRecords, SMC::SessionTree))
    {
        bNothingFound = true;
    }
    else
    {
    
        if(userChoice == SelectbyAttribute::FindFirst)
        {
            pTask = pDataMan->GetFirstTaskFound(SMC::SessionTree);
            if(pTask)
            {
                pDataMan->SetDetailedTaskShown(pTask, SMC::SessionTree);
                EnsureVisible(pTask->GetTaskSessionTreeId());
            }
            else
            {
                bNothingFound = true;
            }
        }
        else
        {
            if(userChoice == SelectbyAttribute::MakeBold)
            {
                while(pTask = pDataMan->GetNextTaskFound(SMC::SessionTree))
                {
                        smcASSERT(pTask->GetTaskSessionTreeId().IsOk());
                    SetItemBold(pTask->GetTaskSessionTreeId(), true);
                    EnsureVisible(pTask->GetTaskSessionTreeId());
                    m_arrTasksInBold.Add(pTask);
                }
    
                if(0 == m_arrTasksInBold.GetCount())
                {
                    bNothingFound = true;                
                }
                else
                {
                    SelectItem(m_arrTasksInBold[0]->GetTaskSessionTreeId());
                    EnsureVisible(m_arrTasksInBold[0]->GetTaskSessionTreeId());
                    pTask = pDataMan->GetFirstTaskFound(SMC::SessionTree);
                        smcASSERT(pTask == m_arrTasksInBold[0]);
                    // pDataMan->ResetCurrFindTaskIndex();
                }
            }
            else
            {
                UnselectAll();
    
                    smcASSERT(userChoice == SmcDlgFindByName::SelectInTree);
                while(pTask = pDataMan->GetNextTaskFound(SMC::SessionTree))
                {
                        smcASSERT(pTask->GetTaskSessionTreeId().IsOk());
                    EnsureVisible(pTask->GetTaskSessionTreeId());
                    SelectItem(pTask->GetTaskSessionTreeId(), NULL, false);
                }
        
                wxArrayTreeItemIds arrSelected;
                if(0 == GetSelections(arrSelected))
                {
                    bNothingFound = true;
                }
                else
                {
                    EnsureVisible(arrSelected[0]);
                    pDataMan->ResetCurrFindTaskIndex();
                }
            }
    
//            pDataMan->ClearFindResults();
        }
    }

    if(bNothingFound)
    {
        ::wxMessageBox("No match!", "Find results:", wxOK | wxICON_EXCLAMATION, this);
    }
}


void SmcTasksSessionTreeCtrl::OnClearBold(wxCommandEvent& event)
{
    ClearBoldItems();
        smcASSERT(SmcGuiDataManager::GetInstance());
    SmcGuiDataManager::GetInstance()->ClearFindResults();
}


void SmcTasksSessionTreeCtrl::OnFindNext(wxCommandEvent& event)
{
    SmcGuiDataManager* pDataMan = SmcGuiDataManager::GetInstance();
        smcASSERT(pDataMan);

    if(0 == pDataMan->GetNumberOfFindResults(SMC::SessionTree)   ||   !pDataMan->FindNextAvailable(SMC::SessionTree))
    {
        return;
    }

    const SmcTaskDef* pTask = pDataMan->GetNextTaskFound(SMC::SessionTree);
    if(pTask == NULL)
    {
        if(wxYES == ::wxMessageBox("No more matching tasks found. Do you want to start from beginning?", 
                                   "Find next", wxYES_NO, this))
        {
            pDataMan->ResetCurrFindTaskIndex();
            pTask = pDataMan->GetNextTaskFound(SMC::SessionTree);
                smcASSERT(pTask);
        }
        else
        {
            pDataMan->ClearFindResults();
        }
    }

    if(pTask)
    {
            smcASSERT(pTask->GetTaskSessionTreeId().IsOk());
        pDataMan->SetDetailedTaskShown(pTask, SMC::SessionTree);
        EnsureVisible(pTask->GetTaskSessionTreeId());
    }
}


void SmcTasksSessionTreeCtrl::OnProperties(wxCommandEvent& event)
{
        smcASSERT(SmcRoleManager::getInstance().IsFeatureAllowed(eSummaryPanelViewDetailed));
//        smcASSERT(NULL == SmcTaskPropertyDialog::GetInstance()
//                  ||   !SmcTaskPropertyDialog::GetInstance()->IsShown());

        smcASSERT(SmcMainFrame::GetInstance());
        smcASSERT(!SmcMainFrame::GetInstance()->IsDetailedModeOn());

    SmcMainFrame::GetInstance()->SetDetailedMode(true);
}


void SmcTasksSessionTreeCtrl::OnSmcSignal(wxSmcSignalEvent& event)
{
        smcASSERT(SmcGuiDataManager::GetInstance());
        smcASSERT(SmcMainFrame::GetInstance());

    if(smcSig_DetailViewTask_Changed  &  event.GetSignalType())
    {
        // See if there are selected items in the control
        int nSelected = 0;

        {
            wxArrayTreeItemIds arrSelItems;
            nSelected = GetSelections(arrSelItems);
            // We don't need arrSelItems any more
        }

        const SmcTaskDef* pNewTask = event.GetDetailViewTask();
//        wxTreeItemId idSelection = GetSelection();

        // Clear selection if non-NULL task is selected
        if(pNewTask)
        {
            wxTreeItemId id = pNewTask->GetTaskSessionTreeId();
            if(!id.IsOk())
            {
                // Task Selection Tree does not contain pNewTask
                if(nSelected > 0)
                {
                    m_lastSelectedItem = SMC::smcEmptyTreeId;
                    UnselectAll();
                }
            }
            else if(!IsSelected(id))
            {
                SelectItem(id);
                MakeItemCurrent(id);
                EnsureVisible(id);
            }
/*
            wxTreeItemId idTask = pNewTask->GetTaskSessionTreeId();

            if(idTask.IsOk())
            {
                if(idSelection != idTask)
                {
                    SelectItem(idTask);
                }
            }
            else
            {
                if(idSelection.IsOk())
                {
                    m_lastSelectedItem = SMC::smcEmptyTreeId;
                    Unselect();
                }
            }
*/
        }
        else if(nSelected > 0)
        {
            m_lastSelectedItem = SMC::smcEmptyTreeId;
            if(nSelected == 1)
            {
                UnselectAll();
            }
            // else leave multiple selection in Task Choice Tree intact
        }

//        else if(idSelection.IsOk())
//        {
//            m_lastSelectedItem = SMC::smcEmptyTreeId;
//            Unselect();
//        }


/*
        SmcTaskDef* pNewTask = event.GetDetailViewTask();
        wxTreeItemId id = GetSelection();
        SmcTaskDef* pOldTask = GetTaskDef(id);

        if(pNewTask != pOldTask)
        {
            m_bDisableSignalSend = true;

            if(pNewTask)
            {
//fprintf(stderr, "#### Selecting item...\n");
                m_lastSelectedItem = pNewTask->GetTaskSessionTreeId();
                SelectItem(m_lastSelectedItem);
//fprintf(stderr, "#### End of selecting item...\n");
            }
            else
            {
//fprintf(stderr, "#### Unselecting item...\n");
                Unselect();
                m_lastSelectedItem = SMC::smcEmptyTreeId;
//fprintf(stderr, "#### End of Unselecting item...\n");
            }

            m_bDisableSignalSend = false;
        }
*/
    }

    if((  smcSig_TaskSelectionChanged
//        | smcSig_UserRoleChanged
        | smcSig_ActiveTasksSetChanged)      &  event.GetSignalType()) 
    {
        SmcTaskDef* pTaskRoot = SmcGuiDataManager::GetInstance()->GetTasksRoot();

        bool bUsePdb = true; //SmcMainFrame::GetInstance()->IsShowingPdbData();

        SmcArrayOfTreeItemIds arrpLeftIds;
        arrpLeftIds.Add(NULL); // For root item
        pTaskRoot->UpdateInTaskSessionTreeCtrl(this, arrpLeftIds, bUsePdb);

        if(0 < event.GetUnselectedTasks().GetCount())
        {
            UpdateDataUpByTree(event.GetUnselectedTasks());
        }

        if(0 < event.GetSelectedTasks().GetCount())
        {
            UpdateDataUpByTree(event.GetSelectedTasks());
        }

//        pTaskRoot->UpdateDataInTaskSessionTree(this);
    }

    if(smcSig_LoadbrdSelChanged   &   event.GetSignalType())
    {
        // Update "Loadboards" column data
        UpdateLoadboardsColumn();
    }

    size_t i, nTasks;
    const SmcTaskDef* pTask;

    if(smcSig_StartOfTask   &  event.GetSignalType())
    {
        const SmcArrayTaskDefs& arrpTasks = event.GetStartedTasks();

        nTasks = arrpTasks.GetCount();
            smcASSERT(nTasks);

        pTask = arrpTasks[nTasks-1];

        m_itemExecuting = pTask->GetTaskSessionTreeId();
            smcASSERT(m_itemExecuting.IsOk());

        SetItemBackgroundColour(m_itemExecuting, m_clrRunningHghlght);

        // TODO: Adjust for break-on-task image if decided
        SetItemImage(m_itemExecuting, IMGID_NOW_RUNNING, wxTreeItemIcon_Normal);
        SetItemImage(m_itemExecuting, IMGID_NOW_RUNNING, wxTreeItemIcon_Selected);

        ExpandAllUpByTree(m_itemExecuting);

//        if(!SmcMainFrame::GetInstance()->IsShowingPdbData())
//        {
            // Update currently installed loadboard type
            SetTypeItemText(m_itemExecuting, SmcTasksSessionTreeCtrl::keLbdType, pTask->GetLoadboardsString(true, true, true));
//        }
    }

    if(smcSig_EndOfTask  &  event.GetSignalType())
    {
        bool bUsePdb = true; //SmcMainFrame::GetInstance()->IsShowingPdbData();

        const SmcArrayTaskDefs& arrpTasks = event.GetEndedTasks();

        nTasks = arrpTasks.GetCount();
            smcASSERT(nTasks);

        pTask = arrpTasks[nTasks-1];

            smcASSERT(m_itemExecuting == pTask->GetTaskSessionTreeId());
            smcASSERT(m_itemExecuting.IsOk());

        int status = pTask->GetWiseSessionTreeImage(); //(bUsePdb  ?  pTask->GetGeneralPdbStatus(true, true) : pTask->GetLastRunGeneralStatus());

//        // Adjust for break-on-task image
//        if(pTask->IsBreakOnTaskSet())
//        {
//            status |= IMGID_CHK; // In session tree IMGID_CHK used to get an icon with brkpt image
//        }

        SetItemBackgroundColour(m_itemExecuting, m_clrNormalBckgr);
        SetItemImage(m_itemExecuting, status, wxTreeItemIcon_Normal);
        SetItemImage(m_itemExecuting, status, wxTreeItemIcon_Selected);

        m_itemExecuting = SMC::smcEmptyTreeId;

        pTask->UpdateDataInTaskSessionTree(this, &bUsePdb);

        // Update status up by tree
        pTask = pTask->GetParent();
        while(pTask)
        {
            UpdateItemImages(pTask->GetTaskSessionTreeId(), false, false, &bUsePdb);
/*
                smcASSERT(pTask->GetTaskSessionTreeId().IsOk());
                smcASSERT(8 > GetItemImage(pTask->GetTaskSessionTreeId())  ||  pTask->IsBreakOnTaskSet());

            status = pTask->GetLastRunGeneralStatus();
                smcASSERT(0 <= status   &&   status < 8);

            // Adjust for break-on-task image
            if(pTask->IsBreakOnTaskSet())
            {
                status |= IMGID_CHK; // In session tree IMGID_CHK used to get an icon with brkpt image
            }

            if(status != GetItemImage(pTask->GetTaskSessionTreeId()))
            {
                SetItemImage(pTask->GetTaskSessionTreeId(), status, wxTreeItemIcon_Normal);
                SetItemImage(pTask->GetTaskSessionTreeId(), status, wxTreeItemIcon_Selected);
            }
*/
            pTask->UpdateDataInTaskSessionTree(this);

            pTask = pTask->GetParent();
        }
    }

    if(smcSig_OptionsChanged  &  event.GetSignalType())
    {
        if(smcOpt_ContinueOnError  &  event.GetOptionsChanged())
        {
            if(Preferences::GetContOnErrorCB())
            {
                if(!IsTypeColumnShown(SmcTasksSessionTreeCtrl::keAborted))
                {
                    GetEtlcColumn(SmcTasksSessionTreeCtrl::keAborted)->Show(true);
//                    pRootTask->UpdateDataInTaskSessionTree(this);
                }
            }
            else
            {
                if(IsTypeColumnShown(SmcTasksSessionTreeCtrl::keAborted))
                {
                    GetEtlcColumn(SmcTasksSessionTreeCtrl::keAborted)->Show(false);
                }
            }
        }
    }

    if(smcSig_ShowPdbDataChanged  &  event.GetSignalType())
    {
        wxTreeItemId idRoot = GetRootItem();
        if(idRoot.IsOk())
        {
            bool bUsePdb = true; //SmcMainFrame::GetInstance()->IsShowingPdbData();
            UpdateDataWithSubnodes(idRoot, &bUsePdb);
        }
    }

    if(smcSig_SlotSelectionChanged  &  event.GetSignalType())
    {
        wxTreeItemId idRoot = GetRootItem();
        if(idRoot.IsOk())
        {
            bool bUsePdb = true; //SmcMainFrame::GetInstance()->IsShowingPdbData();
            UpdateDataWithSubnodes(idRoot, &bUsePdb);
        }
    }
}


#if 0  // Not needed
    int ExpandAccordingSettings(wxExtTreeListCtrl* pTreeCtrl, const wxTreeItemId& item)
    {
            smcASSERT(pTreeCtrl);
            smcASSERT(item.IsOk());
    
        int mode = GetCurrExpandSettings();
    
        if(mode >= 0)
        {
            pTreeCtrl->ExpandBranchToLevel(item, (unsigned int)mode, true);
        }
        else if(mode == -1)
        {
            pTreeCtrl->ExpandToAllNodes(item);
        }
        else
        {
            if(pTreeCtrl->HasChildren(item)   &&   !pTreeCtrl->IsExpanded(item))
            {
                pTreeCtrl->Expand(item);
            }
        }
    }
#endif

void EnsureNodeCorrectExpansion(wxExtTreeListCtrl* pTreeCtrl, const wxTreeItemId& item)
{
        smcASSERT(pTreeCtrl);
        smcASSERT(item.IsOk());
        smcASSERT(pTreeCtrl->HasChildren(item)); // 'item' supposed to be a node item
    
    int mode = GetCurrExpandSettings();
    
    if(mode >= 0)
    {
        // Expand to specified level (level = value of 'mode')
        EnsureExpansionToLevelOfUpperNodes(pTreeCtrl, item, (unsigned int)mode, false);
    }
    else if(mode == -1)
    {
        // Show group nodes only
        if(pTreeCtrl->HasSubNodes(item)) //   &&   !pTreeCtrl->IsExpanded(item))
        {
            pTreeCtrl->ExpandAllUpByTree(item);
        }
    }
    else
    {
        // Expand all
//        if(!pTreeCtrl->IsExpanded(item))
        {
            pTreeCtrl->ExpandAllUpByTree(item);
        }
    }
}


void EnsureExpansionToLevelOfUpperNodes(wxExtTreeListCtrl* pTreeCtrl, const wxTreeItemId& item, 
                                        unsigned int level, bool bForseCollapseAfterLevel)
{
        smcASSERT(pTreeCtrl);
        smcASSERT(item.IsOk());
    wxArrayTreeItemIds arrBranchNodes;

    wxTreeItemId idParent = pTreeCtrl->GetItemParent(item);
    while(idParent.IsOk())
    {
        arrBranchNodes.Add(idParent);
        idParent = pTreeCtrl->GetItemParent(idParent);
    }

    unsigned int nItemLevel = arrBranchNodes.GetCount();

    if(nItemLevel >= level)
    {
        if(bForseCollapseAfterLevel)
        {
            // Need to collapse also some of the parents
    
            if(nItemLevel > level)
            {
                // If have parents to collaps before level 'level'
                // Make sure they all are collapsed
                idParent = arrBranchNodes[nItemLevel - 1 - level];
//                if(pTreeCtrl->IsExpanded(idParent))
                {
                    pTreeCtrl->CollapseAll(idParent);
                }
            }
            else if(pTreeCtrl->HasChildren(item))
            {
                pTreeCtrl->CollapseAll(item);
            }
        }

        if(level > 0)
        {
            // Make sure all higher nodes are expanded
            pTreeCtrl->ExpandAllUpByTree(arrBranchNodes[nItemLevel - level]);
        }
    }
    else 
    {
        // Just expand
        pTreeCtrl->ExpandAllUpByTree(item);
    }

    arrBranchNodes.Clear();
}




