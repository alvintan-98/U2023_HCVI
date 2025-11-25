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
#include "SmcRoleManager.h"

bool g_bUseZOrder = true;

///////////////////////////////////////////////////////////////////////////////////////
//  SmcTaskWndHeaderPanel implementation

//const wxPoint gc_hiddenPos(-1000, -1000);


IMPLEMENT_CLASS(SmcSpecialDialog, wxDialog)
BEGIN_EVENT_TABLE(SmcSpecialDialog, wxDialog)
    EVT_CLOSE(SmcSpecialDialog::OnClose)
END_EVENT_TABLE()

SmcSpecialDialog::SmcSpecialDialog(wxWindow* parent, wxWindowID id, 
                             const wxString& title, const wxPoint& pos, const wxSize& size, signed int style)
    : wxDialog(parent, id, title, pos, size, style)
    , m_Size(size)
{
}


SmcSpecialDialog::~SmcSpecialDialog()
{
}


void SmcSpecialDialog::MakeOn()
{
    if(!IsOn())
    {
        Initialize(true);
        Show();
    }
}


void SmcSpecialDialog::MakeOff()
{
    if(IsOn())
    {
        Hide();

        Initialize(false);
    }
}


bool SmcSpecialDialog::IsOn() const
{
    return IsShown();
}


void SmcSpecialDialog::OnClose(wxCloseEvent& event)
{
    CloseAndDestroy();
}

///////////////////////////////////////////////////////////////////////////////////////
//  SmcTaskWndHeaderPanel implementation

static const char* gs_szBtnName_ToolsMode = "Switch to Tools";
static const char* gs_szBtnName_NonToolsMode = "Switch to non-Tools";

IMPLEMENT_CLASS(SmcTaskWndHeaderPanel, wxPanel)
BEGIN_EVENT_TABLE(SmcTaskWndHeaderPanel, wxPanel)
    EVT_CHECKBOX(SMC::ID_TSW_CB_CAL,   SmcTaskWndHeaderPanel::OnCbCalChanged)
    EVT_CHECKBOX(SMC::ID_TSW_CB_VRF,   SmcTaskWndHeaderPanel::OnCbVrfChanged)
    EVT_CHECKBOX(SMC::ID_TSW_CB_CHK,   SmcTaskWndHeaderPanel::OnCbChkChanged)
    EVT_BUTTON(SMC::ID_TSW_BTN_EXEC,   SmcTaskWndHeaderPanel::OnBtnExecute)
    EVT_BUTTON(SMC::ID_TSW_BTN_TOOLS_MODE, SmcTaskWndHeaderPanel::OnBtnTools)
    EVT_UPDATE_UI(SMC::ID_TSW_BTN_TOOLS_MODE, SmcTaskWndHeaderPanel::UI_Tools)
    EVT_SMC_SIGNAL_RAISED(wxID_ANY,    SmcTaskWndHeaderPanel::OnSmcSignal)
END_EVENT_TABLE()

SmcTaskWndHeaderPanel::SmcTaskWndHeaderPanel(wxWindow* pParent, wxWindowID id)
    : wxPanel(pParent, id)
    , m_pcbCalibration(NULL)
    , m_pcbVerification(NULL)
    , m_pcbCheker(NULL)
{
    CreateGUI();

    // Register with SmcSignalManager later to make sure it is registered after 
//        smcASSERT(SmcSignalManager::GetInstance());
//    SmcSignalManager::GetInstance()->Register(this, smcSig_TaskSelectionChanged | smcSig_InstrSelectionChanged);
}


void SmcTaskWndHeaderPanel::CreateGUI()
{
    wxPanel* pParent = this;

    wxBoxSizer* pszrMain = new wxBoxSizer(wxHORIZONTAL);

    m_pcbCheker = new wxCheckBox( pParent, SMC::ID_TSW_CB_CHK, "Checkers", wxDefaultPosition, wxDefaultSize, wxCHK_3STATE );
    pszrMain->Add( m_pcbCheker, 0, +wxALIGN_CENTER|wxALL, 5 );

    pszrMain->Add( 20, 20, 0, +wxALIGN_CENTER|wxALL, 5 );

    m_pcbCalibration = new wxCheckBox( pParent, SMC::ID_TSW_CB_CAL, "Calibrations", wxDefaultPosition, wxDefaultSize, wxCHK_3STATE );
    pszrMain->Add( m_pcbCalibration, 0, +wxALIGN_CENTER|wxALL, 5 );

    pszrMain->Add( 20, 20, 0, +wxALIGN_CENTER|wxALL, 5 );

    m_pcbVerification = new wxCheckBox( pParent, SMC::ID_TSW_CB_VRF, "Verifications", wxDefaultPosition, wxDefaultSize, wxCHK_3STATE );
    pszrMain->Add( m_pcbVerification, 0, +wxALIGN_CENTER|wxALL, 5 );

    pszrMain->Add( 20, 20, 0, +wxALIGN_CENTER|wxALL, 5 );

    m_pBtnExecute = new wxButton( pParent, SMC::ID_TSW_BTN_EXEC, "Execute now", wxDefaultPosition, wxDefaultSize, 0 );
    pszrMain->Add( m_pBtnExecute, 0, +wxALIGN_CENTER|wxALL, 5 );
    m_pBtnExecute->SetToolTip("Close this window and start execution of all selected tasks");

    wxButton* pBtnClose = new wxButton( pParent, SMC::ID_TSW_BTN_CLOSE, "Ok", wxDefaultPosition, wxDefaultSize, 0 );
    pszrMain->Add( pBtnClose, 0, +wxALIGN_CENTER|wxALL, 5 );
    pBtnClose->SetToolTip("Close this window and go to execution window");

    // Create a separate panel for m_pBtnTools so we can hide/show it without disturbing header panel layout
    wxPanel* pPanel = new wxPanel( pParent, wxID_ANY, wxDefaultPosition, wxSize(133, -1), wxBORDER_NONE);

    wxBoxSizer* pszrForButton = new wxBoxSizer(wxHORIZONTAL);
    pszrForButton->Add(20, 20, 0, wxALIGN_CENTER, 0 );
    m_pBtnTools = new wxButton( pPanel, SMC::ID_TSW_BTN_TOOLS_MODE, gs_szBtnName_NonToolsMode, wxDefaultPosition, wxSize(130, -1), 0 );
    pszrForButton->Add( m_pBtnTools, 0,  +wxALIGN_CENTER|wxALL, 5 );

    pPanel->SetSizer(pszrForButton);
    pPanel->Layout();

    pszrMain->Add( pPanel, 0, +wxALIGN_CENTER|wxALL, 5 );

    SetSizer( pszrMain );
    Layout();
}


void SmcTaskWndHeaderPanel::UpdateStatus(SmcTaskDef::teTaskType whichCheckBox)
{
    SmcTaskSelWnd* pTaskSelWnd = SmcTaskSelWnd::GetInstance();
        smcASSERT(pTaskSelWnd);
    SmcTasksChoiceTreeCtrl* pTreeCtrl = pTaskSelWnd->GetTasksChoiceTreeCtrl();
        smcASSERT(pTreeCtrl);

    wxCheckBoxState state = wxCHK_UNDETERMINED;

    if(whichCheckBox == SmcTaskDef::NotSet  ||  whichCheckBox == SmcTaskDef::Calibration)
    {
        state = pTreeCtrl->GetTypeDependentState(SmcTaskDef::Calibration);

            smcASSERT(m_pcbCalibration);
        m_pcbCalibration->Set3StateValue(state);

        m_bCalFromUndetermined = (state == wxCHK_UNDETERMINED);
    }

    if(whichCheckBox == SmcTaskDef::NotSet  ||  whichCheckBox == SmcTaskDef::Verification)
    {
        state = pTreeCtrl->GetTypeDependentState(SmcTaskDef::Verification);

            smcASSERT(m_pcbVerification);
        m_pcbVerification->Set3StateValue(state);

        m_bVrfFromUndetermined = (state == wxCHK_UNDETERMINED);
    }

    if(whichCheckBox == SmcTaskDef::NotSet  ||  whichCheckBox == SmcTaskDef::Checker)
    {
        state = pTreeCtrl->GetTypeDependentState(SmcTaskDef::Checker);

            smcASSERT(m_pcbCheker);
        m_pcbCheker->Set3StateValue(state);

        m_bChkFromUndetermined = (state == wxCHK_UNDETERMINED);
    }

        smcASSERT(SmcGuiDataManager::GetInstance());
    m_pBtnExecute->Enable(!SmcGuiDataManager::GetInstance()->IsTaskSelectionEmpty());
}


void SmcTaskWndHeaderPanel::UpdateUI()
{
    SmcTaskSelWnd* pTaskSelWnd = SmcTaskSelWnd::GetInstance();
        smcASSERT(pTaskSelWnd);
    SmcTasksChoiceTreeCtrl* pTreeCtrl = pTaskSelWnd->GetTasksChoiceTreeCtrl();
        smcASSERT(pTreeCtrl);

    m_pcbCalibration->Enable(0 < pTreeCtrl->GetNmbOfTasks(SmcTaskDef::Calibration));
    m_pcbVerification->Enable(0 < pTreeCtrl->GetNmbOfTasks(SmcTaskDef::Verification));
    m_pcbCheker->Enable(0 < pTreeCtrl->GetNmbOfTasks(SmcTaskDef::Checker));

        smcASSERT(SmcGuiDataManager::GetInstance());
    m_pBtnExecute->Enable(!SmcGuiDataManager::GetInstance()->IsTaskSelectionEmpty());

    if(SmcRoleManager::getInstance().IsFeatureAllowed(eAllowFilteringByToolAttr))
    {
        m_pBtnTools->Show();

        if(SmcGuiDataManager::IsToolsMode())
            m_pBtnTools->SetLabel(gs_szBtnName_NonToolsMode);
        else
            m_pBtnTools->SetLabel(gs_szBtnName_ToolsMode);
    }
    else
    {
        m_pBtnTools->Hide();
    }
}


void SmcTaskWndHeaderPanel::OnCbCalChanged(wxCommandEvent& event)
{

    wxCheckBoxState state = m_pcbCalibration->Get3StateValue();
    
    SmcTaskSelWnd* pTaskSelWnd = SmcTaskSelWnd::GetInstance();
        smcASSERT(pTaskSelWnd);
    SmcTasksChoiceTreeCtrl* pTreeCtrl = pTaskSelWnd->GetTasksChoiceTreeCtrl();
        smcASSERT(pTreeCtrl);

    pTreeCtrl->SetTypeDependentState(SmcTaskDef::Calibration, state == wxCHK_CHECKED  ||  m_bCalFromUndetermined);
}


void SmcTaskWndHeaderPanel::OnCbVrfChanged(wxCommandEvent& event)
{
    wxCheckBoxState state = m_pcbVerification->Get3StateValue();
    
    SmcTaskSelWnd* pTaskSelWnd = SmcTaskSelWnd::GetInstance();
        smcASSERT(pTaskSelWnd);
    SmcTasksChoiceTreeCtrl* pTreeCtrl = pTaskSelWnd->GetTasksChoiceTreeCtrl();
        smcASSERT(pTreeCtrl);

    pTreeCtrl->SetTypeDependentState(SmcTaskDef::Verification, state == wxCHK_CHECKED  ||  m_bVrfFromUndetermined);
}


void SmcTaskWndHeaderPanel::OnCbChkChanged(wxCommandEvent& event)
{
    wxCheckBoxState state = m_pcbCheker->Get3StateValue();
    
    SmcTaskSelWnd* pTaskSelWnd = SmcTaskSelWnd::GetInstance();
        smcASSERT(pTaskSelWnd);
    SmcTasksChoiceTreeCtrl* pTreeCtrl = pTaskSelWnd->GetTasksChoiceTreeCtrl();
        smcASSERT(pTreeCtrl);

    pTreeCtrl->SetTypeDependentState(SmcTaskDef::Checker, state == wxCHK_CHECKED  ||  m_bChkFromUndetermined);
}


void SmcTaskWndHeaderPanel::OnBtnTools(wxCommandEvent& event)
{
    bool bState = SmcGuiDataManager::IsToolsMode();  //m_pcbTools->IsChecked();

    SmcGuiDataManager::GetInstance()->SetToolsMode(!bState, true);
}


// Not necessary in current implementation. Just an additional level of security.
// However may get more useful if we change button design later
void SmcTaskWndHeaderPanel::UI_Tools( wxUpdateUIEvent& event )
{
    m_pBtnTools->Enable(SmcRoleManager::getInstance().IsFeatureAllowed(eAllowFilteringByToolAttr));
}


void SmcTaskWndHeaderPanel::OnBtnExecute(wxCommandEvent& event)
{
        smcASSERT(SmcMainFrame::GetInstance());
    wxCommandEvent evt(wxEVT_COMMAND_MENU_SELECTED, SMC::mnuRun_Start);
    SmcMainFrame::GetInstance()->AddPendingEvent(evt);
}


void SmcTaskWndHeaderPanel::OnSmcSignal(wxSmcSignalEvent& event)
{
    if(event.GetSignalType()  &  (smcSig_InstrSelectionChanged 
                                  | smcSig_ActiveTasksSetChanged
                                  | smcSig_LoadbrdSelChanged))
    {
        UpdateStatus();
        UpdateUI();

        // Recalculate layout to make "Tools" button appear properly if turned to visible from unvisible state.
        if(m_pBtnTools->IsShown())
        {
            Layout();
        }
    }
    else if(event.GetSignalType()  &  smcSig_TaskSelectionChanged)
    {
        UpdateStatus();
    }

}

///////////////////////////////////////////////////////////////////////////////////////
//  SmcTaskSelWnd implementation

const char*         SmcTaskSelWnd::ms_szLayoutName = "TaskSelectionWindow";
SmcTaskSelWnd*      SmcTaskSelWnd::ms_pThis = NULL;
wxPoint             SmcTaskSelWnd::ms_Position(50,150);
wxSize              SmcTaskSelWnd::ms_Size(1200, 800);
SmcEtlcSavedState   SmcTaskSelWnd::ms_taskTreeStates[UDS::ENG_DEV + 1];
SmcEtlcSavedState   SmcTaskSelWnd::ms_loadboardsTreeStates[UDS::ENG_DEV + 1];
SmcEtlcSavedState   SmcTaskSelWnd::ms_hwCfgTreeStates[UDS::ENG_DEV + 1];
wxPoint             SmcTaskSelWnd::ms_tasksScrollPos(0, 0);
wxPoint             SmcTaskSelWnd::ms_hwCfgScrollPos(0, 0);
wxPoint             SmcTaskSelWnd::ms_lbrdsScrollPos(0, 0);
int                 SmcTaskSelWnd::ms_posLoadbrdSplitrSash(150);


IMPLEMENT_CLASS(SmcTaskSelWnd, SmcSpecialDialog)
BEGIN_EVENT_TABLE(SmcTaskSelWnd, SmcSpecialDialog)
    EVT_IDLE(SmcTaskSelWnd::OnIdle)
    EVT_CLOSE(SmcTaskSelWnd::OnClose)
    EVT_BUTTON(SMC::ID_TSW_BTN_CLOSE, SmcTaskSelWnd::OnBtnCloseTSW)
    EVT_SMC_SIGNAL_RAISED(wxID_ANY, SmcTaskSelWnd::OnSmcSignal)
    EVT_SPLITTER_SASH_POS_CHANGED(SMC::ID_SW_VSPLITTER2, SmcTaskSelWnd::OnLoadboardSplitChanged)
    EVT_SPLITTER_SASH_POS_CHANGING(SMC::ID_SW_VSPLITTER2, SmcTaskSelWnd::OnLoadboardSplitChanging)
END_EVENT_TABLE()

static int g_cntRestoreOnIdle = 0;

SmcTaskSelWnd::SmcTaskSelWnd(wxWindow* parent, wxWindowID id, wxConfigBase* pCfg)
    : SmcSpecialDialog((g_bUseZOrder ? parent : NULL), id, "Select Tasks", ms_Position, ms_Size, wxDEFAULT_DIALOG_STYLE | wxDEFAULT_FRAME_STYLE)
    , m_pSplitter(NULL)
    , m_pTlstInventory(NULL)
    , m_pTlstLoadboards(NULL)
    , m_pTlstTasks(NULL)
    , m_pHeaderPanel(NULL)
{
    ms_pThis = this;

    CreateGUI(pCfg);

    g_cntRestoreOnIdle = 2;
}


SmcTaskSelWnd::~SmcTaskSelWnd()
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
        pSignalManager->Unregister(m_pTlstInventory);
        pSignalManager->Unregister(m_pTlstLoadboards);
        pSignalManager->Unregister(m_pTlstTasks);
        pSignalManager->Unregister(m_pHeaderPanel);
        pSignalManager->Unregister(this);
    }
}


void SmcTaskSelWnd::CreateGUI(wxConfigBase* pCfg)
{
    wxWindow* pParent = this;

    SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNFACE));

    wxBoxSizer* pszrMain = new wxBoxSizer(wxVERTICAL);

    m_pHeaderPanel = new SmcTaskWndHeaderPanel(this, SMC::ID_TSW_HEADER_PANEL);

    pszrMain->Add(m_pHeaderPanel, 0, +wxEXPAND|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT, 5);

    m_pSplitter = new wxSplitterWindow(pParent, SMC::ID_SW_VSPLITTER, wxDefaultPosition, wxSize(1000, 800), wxSP_LIVE_UPDATE | wxCLIP_CHILDREN);
    m_pSplitter->SetMinimumPaneSize(20);

    wxString strPath;
    if(pCfg) 
        strPath = pCfg->GetPath();

    m_pTlstInventory = new SmcHwCfgTreeCtrl(m_pSplitter, SMC::ID_TSW_CFGTREE, wxDefaultPosition, wxSize(100, 200), pCfg);

    m_pSplitter2 = new wxSplitterWindow(m_pSplitter, SMC::ID_SW_VSPLITTER2, wxDefaultPosition, wxSize(1000, 800), wxSP_LIVE_UPDATE | wxCLIP_CHILDREN);
    m_pSplitter2->SetMinimumPaneSize(20);

    if(pCfg) 
        pCfg->SetPath(strPath);

    m_pTlstLoadboards = new SmcLoadbrdTreeCtrl(m_pSplitter2, SMC::ID_TSW_LBRDTREE, wxDefaultPosition, wxSize(360, 200), pCfg);

    if(pCfg) 
        pCfg->SetPath(strPath);

    m_pTlstTasks = new SmcTasksChoiceTreeCtrl(m_pSplitter2, SMC::ID_TSW_TASKTREE, wxDefaultPosition, wxSize(360, 200), pCfg); 

    int w = m_pTlstLoadboards->GetColumnWidth(0);
    m_pSplitter2->SplitVertically(m_pTlstLoadboards, m_pTlstTasks, w);
    ms_posLoadbrdSplitrSash = m_pSplitter2->GetSashPosition();  // = w; ?

    int i, n = m_pTlstInventory->GetColumnCount();
    w = 0;
    for(i = 0;   i < n;    ++i)
        w += m_pTlstInventory->GetColumnWidth(i);

    if(pCfg)
    {
        pCfg->SetPath(strPath);
        pCfg->Read("SashPosition", &w, w);
    }

    m_pSplitter->SplitVertically(m_pTlstInventory, m_pSplitter2, w);


    pszrMain->Add( m_pSplitter, 1, +wxEXPAND|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT, 5 );

    n = m_pTlstTasks->GetColumnCount();

    for(i = 0;   i < n;    ++i)
        w += m_pTlstTasks->GetColumnWidth(i);

    m_pSplitter->SetSize(w + 10, 799);

    SetSizer( pszrMain );

    SetSize(ms_Size);

    Layout();
}


void SmcTaskSelWnd::Initialize(bool bOn)
{
    int currRole = SmcRoleManager::getInstance().GetDiagRole();

    if(bOn)
    {
        // Register for signals, initialize all data
            smcASSERT(SmcSignalManager::GetInstance());
    
        // Register m_pHeaderPanel with SmcSignalManager later to make sure it is registered after
        SmcSignalManager::GetInstance()->Register(m_pTlstInventory, smcSig_SlotSelectionChanged 
                                                                    | smcSig_OptionsChanged
                                                                    | smcSig_HwCofigChanged);
        SmcSignalManager::GetInstance()->Register(m_pTlstLoadboards, smcSig_InstrSelectionChanged 
                                                                     | smcSig_LoadbrdSelChanged
                                                                     | smcSig_UserRoleChanged
                                                                     | smcSig_OptionsChanged);
        SmcSignalManager::GetInstance()->Register(m_pTlstTasks,   smcSig_TaskSelectionChanged
                                                                  | smcSig_SlotSelectionChanged
                                                                  | smcSig_InstrSelectionChanged
                                                                  | smcSig_LoadbrdSelChanged
                                                                  | smcSig_DetailViewTask_Changed
                                                                  | smcSig_ActiveTasksSetChanged
                                                                  | smcSig_OptionsChanged);
        // IMPORTANT! m_pHeaderPanel shuld be regiserd after m_pTlstTasks
        SmcSignalManager::GetInstance()->Register(m_pHeaderPanel, smcSig_TaskSelectionChanged 
                                                                  | smcSig_InstrSelectionChanged
                                                                  | smcSig_LoadbrdSelChanged
                                                                  | smcSig_ActiveTasksSetChanged);


            smcASSERT(m_pTlstInventory);
        m_pTlstInventory->InitContents();
        ms_hwCfgTreeStates[currRole].SetState(m_pTlstInventory);

            smcASSERT(m_pTlstLoadboards);
        m_pTlstLoadboards->InitContents();
        ms_loadboardsTreeStates[currRole].SetState(m_pTlstLoadboards);

            smcASSERT(m_pTlstTasks);
        m_pTlstTasks->InitContents();
        ms_taskTreeStates[currRole].SetState(m_pTlstTasks);

            smcASSERT(m_pHeaderPanel);
        m_pHeaderPanel->UpdateStatus();
        m_pHeaderPanel->UpdateUI();
    }
    else
    {
        ms_hwCfgTreeStates[currRole].GetState(m_pTlstInventory);
        ms_loadboardsTreeStates[currRole].GetState(m_pTlstLoadboards);
        ms_taskTreeStates[currRole].GetState(m_pTlstTasks);

        // Empty all data and unregister from signals. Make the GUI window object as light as possible.
        m_pTlstTasks->DetachTasks();
        m_pTlstLoadboards->DetachLoadboards();
        m_pTlstInventory->DetachSlots();

        m_pTlstTasks->DeleteRoot();
        m_pTlstLoadboards->DeleteRoot();
        m_pTlstInventory->DeleteRoot();

        SmcSignalManager* pSignalManager = SmcSignalManager::GetInstance();
        if(pSignalManager)
        {
            pSignalManager->Unregister(m_pTlstInventory);
            pSignalManager->Unregister(m_pTlstLoadboards);
            pSignalManager->Unregister(m_pTlstTasks);
            pSignalManager->Unregister(m_pHeaderPanel);
            pSignalManager->Unregister(this);
        }
    }
}


void SmcTaskSelWnd::RestoreScrollPositions()
{
    // Provide correct scrolling (all previously set is voided after Show())

        smcASSERT(m_pTlstInventory);
    ((wxScrolledWindow*)m_pTlstInventory->GetMainWindow())->Scroll(ms_hwCfgScrollPos.x, ms_hwCfgScrollPos.y);
    
        smcASSERT(m_pTlstTasks);
    ((wxScrolledWindow*)m_pTlstTasks->GetMainWindow())->Scroll(ms_tasksScrollPos.x, ms_tasksScrollPos.y);

        smcASSERT(m_pTlstLoadboards);
    ((wxScrolledWindow*)m_pTlstLoadboards->GetMainWindow())->Scroll(ms_lbrdsScrollPos.x, ms_lbrdsScrollPos.y);
}


void SmcTaskSelWnd::ResetScrollPositions()
{
    SmcTaskSelWnd::ms_tasksScrollPos =
    SmcTaskSelWnd::ms_hwCfgScrollPos = 
    SmcTaskSelWnd::ms_lbrdsScrollPos = wxPoint(0,0);
}


void SmcTaskSelWnd::SaveLayout() const
{
    if(IsShown())
    {
        ms_Position = GetScreenPosition();
        ms_Size = GetSize();

        wxConfigBase* pCfg = wxConfigBase::Get();

        wxString strPath = "/Layout/";
        strPath += ms_szLayoutName;

        pCfg->SetPath(strPath);

        pCfg->Write("Left",   (signed int)ms_Position.x);
        pCfg->Write("Top",    (signed int)ms_Position.y);
        pCfg->Write("Width",  (signed int)ms_Size.GetWidth());
        pCfg->Write("Height", (signed int)ms_Size.GetHeight());

        int nSashPos = m_pSplitter->GetSashPosition();
        pCfg->Write("SashPosition", (signed int)nSashPos);

        //pCfg->SetPath(strPath);
        m_pTlstInventory->SaveLayout(SmcHwCfgTreeCtrl::ms_szLayoutName, pCfg);
        ((wxScrolledWindow*)m_pTlstInventory->GetMainWindow())->GetViewStart(&(ms_hwCfgScrollPos.x), &(ms_hwCfgScrollPos.y));  // GetScrollPos(wxVERTICAL);

        pCfg->SetPath(strPath);
        m_pTlstLoadboards->SaveLayout(SmcLoadbrdTreeCtrl::ms_szLayoutName, pCfg);
        ((wxScrolledWindow*)m_pTlstLoadboards->GetMainWindow())->GetViewStart(&(ms_lbrdsScrollPos.x), &(ms_lbrdsScrollPos.y));  // GetScrollPos(wxVERTICAL);

        pCfg->SetPath(strPath);
        m_pTlstTasks->SaveLayout(SmcTasksChoiceTreeCtrl::ms_szLayoutName, pCfg);
        ((wxScrolledWindow*)m_pTlstTasks->GetMainWindow())->GetViewStart(&(ms_tasksScrollPos.x), &(ms_tasksScrollPos.y));  // GetScrollPos(wxVERTICAL);
    }
}


void SmcTaskSelWnd::CloseAndDestroy()
{
    if(ms_pThis == this)
        ms_pThis = NULL;

    SmcSpecialDialog::CloseAndDestroy();

        smcASSERT(SmcGuiDataManager::GetInstance());
    SmcGuiDataManager::GetInstance()->RemoveDetailedTaskShown(NULL, SMC::TaskSelectionTree);

        smcASSERT(SmcMainFrame::GetInstance());
    SmcMainFrame::GetInstance()->SetFocusOnTree();
}


void SmcTaskSelWnd::SetNewParent(wxWindow* pNewParent)
{
        smcASSERT(pNewParent == NULL  ||  pNewParent == SmcMainFrame::GetInstance());
        smcASSERT(SmcMainFrame::GetInstance());

    SmcTaskSelWnd* pTaskSelectWnd = SmcTaskSelWnd::GetInstance();

    SmcUtilitySelWnd* pUtilitySelectWnd = SmcUtilitySelWnd::GetInstance();

    wxArrayInt arrTopDialogs;
    SmcMainFrame::GetInstance()->GetTopDialogIDs(arrTopDialogs);

    if(pTaskSelectWnd)
    {
        // Means - cllosing window
            smcASSERT(pNewParent == NULL);
            smcASSERT(pTaskSelectWnd->IsShown());

        // Rearent Utility window (if any) befre closing
        if(pUtilitySelectWnd)
            pUtilitySelectWnd->SetNewParent(SmcMainFrame::GetInstance());
        else
        {
            SmcMainFrame::GetInstance()->SetTopDialogsParent(SmcMainFrame::GetInstance(), arrTopDialogs);
        }

        pTaskSelectWnd->CloseAndDestroy();
    }
    else if(pNewParent)
    {
        // Means - opening window
            smcASSERT(pNewParent == SmcMainFrame::GetInstance());

        wxConfigBase* pCfg = wxConfigBase::Get();
        wxString strPath = "/Layout/";
        strPath += SmcTaskSelWnd::ms_szLayoutName;

        pCfg->SetPath(strPath);

        signed int width, height;

        pCfg->Read("Left",   &(ms_Position.x),   ms_Position.x);
        pCfg->Read("Top",    &(ms_Position.y),    ms_Position.y);
        pCfg->Read("Width",  &width,  ms_Size.GetWidth());
        pCfg->Read("Height", &height, ms_Size.GetHeight());
        ms_Size = wxSize(width, height);

        // First create the window
        pTaskSelectWnd = new SmcTaskSelWnd(pNewParent, SMC::ID_TSW_WND, pCfg);
        pTaskSelectWnd->MakeOn();

        // Then rearent Utility window (if any)
        if(pUtilitySelectWnd)
            pUtilitySelectWnd->SetNewParent(pTaskSelectWnd);
        else
        {
            SmcMainFrame::GetInstance()->SetTopDialogsParent(pTaskSelectWnd, arrTopDialogs);
        }
    }
}


void SmcTaskSelWnd::OnIdle(wxIdleEvent& event)
{
    // Only from second OnIdle() is possible to restore scroll positions
    if(g_cntRestoreOnIdle >= 0)
    {
        if(--g_cntRestoreOnIdle == 0)
        {
            RestoreScrollPositions();
        }
    }
}


void SmcTaskSelWnd::OnClose(wxCloseEvent& event)
{
    SetNewParent(NULL);
}


void SmcTaskSelWnd::OnBtnCloseTSW(wxCommandEvent& event)
{
    Close();
}


void SmcTaskSelWnd::OnSmcSignal(wxSmcSignalEvent& event)
{
    if(event.GetSignalType()  &  smcSig_StartOfTask)
    {
        smcASSERT(false); // Bad Idea. Should not get here.

        // Close the window if execution starts
        SetNewParent(NULL);
    }
}


void SmcTaskSelWnd::OnLoadboardSplitChanging(wxSplitterEvent& event)
{
    int sachPosition = event.GetSashPosition();
    if(sachPosition > ms_posLoadbrdSplitrSash)
    {
        m_pTlstLoadboards->SetColumnWidth(0, sachPosition);
        ms_posLoadbrdSplitrSash = sachPosition;
    }

    event.Skip();
}

void SmcTaskSelWnd::OnLoadboardSplitChanged(wxSplitterEvent& event)
{
    ms_posLoadbrdSplitrSash = event.GetSashPosition();
    m_pTlstLoadboards->SetColumnWidth(0, ms_posLoadbrdSplitrSash);

    event.Skip();

}



