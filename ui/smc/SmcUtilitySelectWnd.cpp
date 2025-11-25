#include "wx/wxprec.h"

#ifndef WX_PRECOMP
	#include "wx/wx.h"
#endif
//#include <wx/xrc/xmlres.h>
#include <wx/image.h>

#include "SmcMainFrame.h"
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
#include "SmcUtilitySelectWnd.h"

const char*         SmcUtilitySelWnd::ms_szLayoutName = "UtilitySelectionWindow";
SmcUtilitySelWnd*   SmcUtilitySelWnd::ms_pThis = NULL;
wxPoint             SmcUtilitySelWnd::ms_Position(700, 100);
wxSize              SmcUtilitySelWnd::ms_Size(305, 300);
wxPoint             SmcUtilitySelWnd::ms_listScrollPos(0, 0);


IMPLEMENT_CLASS(SmcUtilitySelWnd, SmcSpecialDialog)
BEGIN_EVENT_TABLE(SmcUtilitySelWnd, SmcSpecialDialog)
//    EVT_INIT_DIALOG(SmcUtilitySelWnd::OnInitDialog)
    EVT_IDLE(SmcUtilitySelWnd::OnIdle)
    EVT_CLOSE(SmcUtilitySelWnd::OnClose)
    EVT_SIZE(SmcUtilitySelWnd::OnSize)
    EVT_BUTTON(SMC::ID_USW_BTN_CLOSE, SmcUtilitySelWnd::OnBtnCloseUSW)
    EVT_SMC_SIGNAL_RAISED(wxID_ANY, SmcUtilitySelWnd::OnSmcSignal)
//    EVT_TREE_ITEM_RIGHT_CLICK(SMC::ID_USW_LIST, SmcUtilitySelWnd::OnItemRClick)
//    EVT_MENU(ID_MNU_INIT,  SmcTaskSelWnd::OnInit)
//    EVT_MENU(ID_MNU_RETURN_TO_TROUBLE,  SmcTaskSelWnd::ReturnFocus)
//    EVT_BUTTON(wxID_OK, SmcTaskSelWnd::OnBtnOK)
END_EVENT_TABLE()

static int g_cntRestoreScrlOnIdle = 0;

SmcUtilitySelWnd::SmcUtilitySelWnd(wxWindow* parent, wxWindowID id, wxConfigBase* pCfg)
    : SmcSpecialDialog((g_bUseZOrder ? parent : NULL), id, "System Utilities", ms_Position, ms_Size, wxDEFAULT_DIALOG_STYLE | wxDEFAULT_FRAME_STYLE)
    , m_plstUtilities(NULL)
{
//    SetTitle("Select Utilities");

    ms_pThis = this;

    CreateGUI(pCfg);

//CreateSimulationData();
//    wxCommandEvent event(wxEVT_COMMAND_MENU_SELECTED, ID_MNU_INIT);
//    AddPendingEvent(event);

    wxSizeEvent dummy;
    OnSize(dummy);

    g_cntRestoreScrlOnIdle = 2;
}


SmcUtilitySelWnd::~SmcUtilitySelWnd()
{
    if(ms_pThis == this)
    {
        ms_pThis = NULL;
    }

    // This is to guarantee for children are unregistered in case if the window is destroyed 
    // bypassing Close event. There is no harm in attempt to unregister not registered handler
    SmcSignalManager* pSignalManager = SmcSignalManager::GetInstance();
    if(pSignalManager)
    {
        pSignalManager->Unregister(m_plstUtilities);
    }
}


void SmcUtilitySelWnd::CreateGUI(wxConfigBase* pCfg)
{
    wxWindow* pParent = this;

    wxBoxSizer* szrMain = new wxBoxSizer(wxVERTICAL);

    m_plstUtilities = new SmcUtilitiesChoiceTreeCtrl(pParent, SMC::ID_USW_TASKTREE, wxDefaultPosition, wxSize(305, 400), pCfg);

//    m_plstUtilities->SetImageList(SmcMainFrame::GetInstance()->GetTreeImgList());
//    m_plstUtilities->AddColumn("");
//    m_plstUtilities->SetColumnWidth(0, 300);

    szrMain->Add(m_plstUtilities, 1, +wxEXPAND|wxALL, 5);

    wxButton* pBtnClose = new wxButton( pParent, SMC::ID_USW_BTN_CLOSE, "Ok", wxDefaultPosition, wxDefaultSize, 0 );
    szrMain->Add( pBtnClose, 0, +wxALIGN_CENTER|wxALL, 5 );
    pBtnClose->SetToolTip("Close this window and go to execution window");

//    m_plstUtilities->InitContents();

    SetSizer(szrMain);
    Layout();
}


void SmcUtilitySelWnd::Initialize(bool bOn)
{
        smcASSERT(m_plstUtilities);

    if(bOn)
    {
        m_plstUtilities->InitContents();

            smcASSERT(SmcSignalManager::GetInstance());
//        SmcSignalManager::GetInstance()->Register(this, smcSig_StartOfTask);
        SmcSignalManager::GetInstance()->Register(m_plstUtilities, smcSig_TaskSelectionChanged 
                                                                   | smcSig_DetailViewTask_Changed
                                                                   | smcSig_ActiveTasksSetChanged
                                                                   | smcSig_OptionsChanged);
    }
    else
    {
        m_plstUtilities->DetachTasks();
        m_plstUtilities->DeleteRoot();

        SmcSignalManager* pSignalManager = SmcSignalManager::GetInstance();
        if(pSignalManager)
        {
            pSignalManager->Unregister(m_plstUtilities);
        }
    }
}


void SmcUtilitySelWnd::RestoreScrollPositions()
{
    // Provide correct scrolling (all previously set is voided after Show())
        smcASSERT(m_plstUtilities);

    ((wxScrolledWindow*)m_plstUtilities->GetMainWindow())->Scroll(ms_listScrollPos.x, ms_listScrollPos.y);
}


void SmcUtilitySelWnd::SaveLayout() const
{
    if(IsShown())
    {
        ms_Position = GetScreenPosition();
        ms_Size = GetSize();
        wxConfigBase* pCfg = SmcMainFrame::GetConfig();

        wxString strPath = "/Layout/";
        strPath += ms_szLayoutName;

        pCfg->SetPath(strPath);

        pCfg->Write("Left",   (signed int)ms_Position.x);
        pCfg->Write("Top",    (signed int)ms_Position.y);
        pCfg->Write("Width",  (signed int)ms_Size.GetWidth());
        pCfg->Write("Height", (signed int)ms_Size.GetHeight());

        //pCfg->SetPath(strPath);
        m_plstUtilities->SaveLayout(SmcUtilitiesChoiceTreeCtrl::ms_szLayoutName, pCfg);
        ((wxScrolledWindow*)m_plstUtilities->GetMainWindow())->GetViewStart(&(ms_listScrollPos.x), &(ms_listScrollPos.y));  // GetScrollPos(wxVERTICAL);
    }
//    SmcSpecialDialog::CloseAndDestroy();
}


void SmcUtilitySelWnd::CloseAndDestroy()
{
    if(ms_pThis == this)
        ms_pThis = NULL;

    SmcSpecialDialog::CloseAndDestroy();

        smcASSERT(SmcGuiDataManager::GetInstance());
    SmcGuiDataManager::GetInstance()->RemoveDetailedTaskShown(NULL, SMC::UtilitySelectionTree);

        smcASSERT(SmcMainFrame::GetInstance());
    SmcMainFrame::GetInstance()->SetFocusOnTree();
}


void SmcUtilitySelWnd::SetNewParent(wxWindow* pNewParent)
{
    SmcTaskSelWnd* pTaskSelectWnd = SmcTaskSelWnd::GetInstance();

        smcASSERT(pNewParent == NULL  ||  pNewParent == SmcMainFrame::GetInstance()
                  ||  pNewParent == SmcTaskSelWnd::GetInstance());

    SmcUtilitySelWnd* pUtilitySelectWnd = SmcUtilitySelWnd::GetInstance();

    wxArrayInt arrTopDialogs;
    SmcMainFrame::GetInstance()->GetTopDialogIDs(arrTopDialogs);

    // Temporatilly lock possible shown (utility) task (for not to be reset while recreating the window)
        smcASSERT(SmcGuiDataManager::GetInstance());
    const SmcTaskDef* pLockTask = SmcGuiDataManager::GetInstance()->GetDetailedTaskShown();
    if(pLockTask)
    {
        if(pLockTask->IsUtility())
        {
            SmcGuiDataManager::GetInstance()->SetDetailedTaskShown(pLockTask, SMC::TempLock);
        }
        else
            pLockTask = NULL;
    }

    wxWindow* ptrWnd = NULL;

    if(pUtilitySelectWnd)
    {
        ptrWnd = pUtilitySelectWnd->GetParent();
            smcASSERT(ptrWnd == SmcMainFrame::GetInstance()
                      || ptrWnd == SmcTaskSelWnd::GetInstance()
                      || !g_bUseZOrder);

        if(pNewParent)
        {
            if(g_bUseZOrder)
            {
                if(pNewParent == ptrWnd)
                    return; // Do nothing

                SmcMainFrame::GetInstance()->SetTopDialogsParent(NULL, arrTopDialogs);
            }
            else if(ptrWnd == NULL)
            {
                return;  // Do nothing
            } //Else g_bUseZOrder has just switched off. Close the window to create with NULL parent
        }

        pUtilitySelectWnd->CloseAndDestroy();
    }

    if(pNewParent)
    {
        wxConfigBase* pCfg = SmcMainFrame::GetConfig();
        wxString strPath = "/Layout/";
        strPath += SmcUtilitySelWnd::ms_szLayoutName;

        pCfg->SetPath(strPath);

        signed int width, height;

        pCfg->Read("Left",   &(ms_Position.x),   ms_Position.x);
        pCfg->Read("Top",    &(ms_Position.y),    ms_Position.y);
        pCfg->Read("Width",  &width,  ms_Size.GetWidth());
        pCfg->Read("Height", &height, ms_Size.GetHeight());
        ms_Size = wxSize(width, height);

        pUtilitySelectWnd = new SmcUtilitySelWnd(pNewParent, SMC::ID_USW_WND);
        pUtilitySelectWnd->MakeOn();

        ptrWnd = pUtilitySelectWnd; // Just to use the variable

        // If we had a utility task selected before it shouldn't have changed
            smcASSERT(pLockTask == NULL  ||  pLockTask == SmcGuiDataManager::GetInstance()->GetDetailedTaskShown());
    }

    // Release locked task (if any)
    if(pLockTask)
    {
        SmcGuiDataManager::GetInstance()->RemoveDetailedTaskShown(pLockTask, SMC::TempLock);
    }

    // Reparent all top-order dialogs
    SmcMainFrame::GetInstance()->SetTopDialogsParent(ptrWnd, arrTopDialogs);
}


void SmcUtilitySelWnd::OnClose(wxCloseEvent& event)
{
    SetNewParent(NULL);
}


void SmcUtilitySelWnd::OnIdle(wxIdleEvent& event)
{
    // Only from second OnIdle() is possible to restore scroll positions
    if(g_cntRestoreScrlOnIdle >= 0)
    {
        if(--g_cntRestoreScrlOnIdle == 0)
        {
            RestoreScrollPositions();
        }
    }
}


void SmcUtilitySelWnd::OnSize(wxSizeEvent& event)
{
    Layout();
    int w, h;
    GetClientSize(&w, &h);
    if(w < 250)
        w = 250;

    m_plstUtilities->SetColumnWidth(0, w -16);
}


void SmcUtilitySelWnd::OnBtnCloseUSW(wxCommandEvent& event)
{
    Close();
}


void SmcUtilitySelWnd::OnSmcSignal(wxSmcSignalEvent& event)
{
    if(event.GetSignalType()  &  smcSig_StartOfTask)
    {
        smcASSERT(false); // Bad Idea
//        // TODO: Enable this when smcSig_StartOfTask firing is implemented
//        Close();
//        MakeOff();

        // Close the window if execution starts
        SetNewParent(NULL);
    }
}


#ifdef UNUSED_SMC_CODE
void SmcUtilitySelWnd::CreateSimulationData()
{
#if 0
    wxTreeItemId idRoot = m_plstUtilities->AddRoot("Root");
    
    wxTreeItemId idItem = m_plstUtilities->AppendItem(idRoot, "Fan check");
    m_plstUtilities->SetItemImage(idItem, IMGID_CHK, wxTreeItemIcon_Normal);
    m_plstUtilities->SetItemBold(idItem, false);

    idItem = m_plstUtilities->AppendItem(idRoot, "Etc...");
    m_plstUtilities->SetItemImage(idItem, IMGID_NONE, wxTreeItemIcon_Normal);
    m_plstUtilities->SetItemBold(idItem, true);
#endif
}
#endif // UNUSED_SMC_CODE

