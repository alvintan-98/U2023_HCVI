#include "wxprec.h"
#include <wx/listctrl.h>
#include "cgemSIMFrm.h"
#include "TSEMDLPlans.h"
#include "libcgemIF.h"
#include "cgemSIMCfg.h"
#include "cgemSIMOptDlg.h"
#include "SECSHelper.h"
#include "cgemSIMPP.h"

// the application icon
#if defined(__WXGTK__) || defined(__WXMOTIF__)
    #include "res/cgemGUI.xpm"
#endif

namespace
{
    const char g_szFROM[]               = "cgemSIM";

    const char PRD_LOADING[]            = "10A0";
    const char PRD_TESTING[]            = "10A1";
    const char PRD_CLEANUP[]            = "10A2";
    const char SBY[]                    = "2000";
    const char SBY_WAIT_PP_LOAD[]       = "20A0";
    const char SBY_WAIT_RESUME[]        = "20A1";
    const char SBY_WAIT_TESTING[]       = "20A2";
    const char UDT[]                    = "5000";

    const char g_szSTART_EXEC[]         = "START EXEC";
    const char g_szSTOP_EXEC[]          = "STOP EXEC";
    const char g_szPP_SELECT[]          = "PP-SELECT";
    const char g_szSTOP[]               = "STOP";
    const char g_szABORT[]              = "ABORT";
    const char g_szSTART[]              = "START";
    const char g_szPAUSE[]              = "PAUSE";
    const char g_szRESUME[]             = "RESUME";
    const char g_szDEFINE_DATALOG_PLAN[]= "DEFINE-DATALOG-PLAN";

    const char g_szSTART_EXEC_BEGIN[]   = "STARTEXEC-BEGIN";
    const char g_szSTART_EXEC_END[]     = "STARTEXEC-END";
    const char g_szSTART_EXEC_FAILED[]  = "STARTEXEC-FAILED";

    const char g_szSTOP_EXEC_BEGIN[]    = "STOPEXEC-BEGIN";
    const char g_szSTOP_EXEC_END[]      = "STOPEXEC-END";
    const char g_szSTOP_EXEC_FAILED[]   = "STOPEXEC-FAILED";

    const char g_szPP_SELECT_BEGIN[]    = "PPSELECT-BEGIN";
    const char g_szPP_SELECT_END[]      = "PPSELECT-END";
    const char g_szPP_SELECT_FAILED[]   = "PPSELECT-FAILED";

    const char g_szSTOP_BEGIN[]         = "STOP-BEGIN";
    const char g_szSTOP_END[]           = "STOP-END";
    const char g_szSTOP_FAILED[]        = "STOP-FAILED";

    const char g_szABORT_BEGIN[]        = "ABORT-BEGIN";
    const char g_szABORT_END[]          = "ABORT-END";
    const char g_szABORT_FAILED[]       = "ABORT-FAILED";

    const char g_szSTART_BEGIN[]        = "START-BEGIN";
    const char g_szSTART_END[]          = "START-END";
    const char g_szSTART_FAILED[]       = "START-FAILED";

    const char g_szPAUSE_BEGIN[]        = "PAUSE-BEGIN";
    const char g_szPAUSE_END[]          = "PAUSE-END";
    const char g_szPAUSE_FAILED[]       = "PAUSE-FAILED";

    const char g_szRESUME_BEGIN[]       = "RESUME-BEGIN";
    const char g_szRESUME_END[]         = "RESUME-END";
    const char g_szRESUME_FAILED[]      = "RESUME-FAILED";
    const char g_szDUT_RESULT[]         = "DUTResult";
    
    const char g_szLOT_START[]          = "LOT-START";
    const char g_szWAFER_START[]        = "WAFER-START";
    const char g_szLOT_END[]            = "LOT-END";
    const char g_szWAFER_END[]          = "WAFER-END";

    // IDs for timers
    enum 
    {
        TIMER_LOG                       = 500
    };

    // menu items
    enum
    {
        mnuFILE_OPTIONS = 100,
    };

    const int iMAX_STR                  = 256;
}

using namespace cgem;
using namespace amcl::mt;

static bool isCond(bool bFlag, Mutex& mut)
{
    MutexLock lock(mut);
    if(bFlag)
    {
        return true;
    }
    return false;
}

inline void lockGui() 
{
    if (wxThread::IsMain() == false) 
    {
        ::wxMutexGuiEnter();
    }
}

inline void unlockGui() 
{
    if (wxThread::IsMain() == false) 
    {
        ::wxMutexGuiLeave();
    }
}


DEFINE_EVENT_TYPE(wxEVT_SIM_UPDATE_STATUS)
DEFINE_EVENT_TYPE(wxEVT_SIM_LOG_INFO)
DEFINE_EVENT_TYPE(wxEVT_SIM_LOG_WARN)
DEFINE_EVENT_TYPE(wxEVT_SIM_LOG_ERRR)
DEFINE_EVENT_TYPE(wxEVT_SIM_UPDATE_PPID_LIST)
DEFINE_EVENT_TYPE(wxEVT_SIM_HOST_SET_EC)
DEFINE_EVENT_TYPE(wxEVT_SIM_ALARM_SET)

IMPLEMENT_CLASS(cgemSIMFrm, wxFrame)
BEGIN_EVENT_TABLE(cgemSIMFrm, wxFrame)

    EVT_MENU(mnuFILE_OPTIONS, cgemSIMFrm::onOptions)
    EVT_CLOSE(cgemSIMFrm::onCloseWindow)
    EVT_TIMER(TIMER_LOG, cgemSIMFrm::onTimerLog)

    EVT_BUTTON(ID_BUTTON_START_EXEC, cgemSIMFrm::onButtonSTART_EXEC)
    EVT_UPDATE_UI(ID_BUTTON_START_EXEC, cgemSIMFrm::onButtonSTART_EXEC_UPDATE)

    EVT_BUTTON(ID_BUTTON_STOP_EXEC, cgemSIMFrm::onButtonSTOP_EXEC)
    EVT_UPDATE_UI(ID_BUTTON_STOP_EXEC, cgemSIMFrm::onButtonSTOP_EXEC_UPDATE)

    EVT_BUTTON(ID_BUTTON_LOAD_PROG, cgemSIMFrm::onButtonPP_SELECT)
    EVT_UPDATE_UI(ID_BUTTON_LOAD_PROG, cgemSIMFrm::onButtonPP_SELECT_UPDATE)

    EVT_UPDATE_UI(ID_CHOICE_PPID, cgemSIMFrm::onChoicePPID_UPDATE)

    EVT_BUTTON(ID_BUTTON_STOP, cgemSIMFrm::onButtonSTOP)
    EVT_UPDATE_UI(ID_BUTTON_STOP, cgemSIMFrm::onButtonSTOP_UPDATE)

    EVT_BUTTON(ID_BUTTON_ABORT, cgemSIMFrm::onButtonABORT)
    EVT_UPDATE_UI(ID_BUTTON_ABORT, cgemSIMFrm::onButtonABORT_UPDATE)

    EVT_BUTTON(ID_BUTTON_START, cgemSIMFrm::onButtonSTART)
    EVT_UPDATE_UI(ID_BUTTON_START, cgemSIMFrm::onButtonSTART_UPDATE)

    EVT_BUTTON(ID_BUTTON_PAUSE, cgemSIMFrm::onButtonPAUSE)
    EVT_UPDATE_UI(ID_BUTTON_PAUSE, cgemSIMFrm::onButtonPAUSE_UPDATE)

    EVT_BUTTON(ID_BUTTON_RESUME, cgemSIMFrm::onButtonRESUME)
    EVT_UPDATE_UI(ID_BUTTON_RESUME, cgemSIMFrm::onButtonRESUME_UPDATE)
    
    EVT_BUTTON(ID_BUTTON_ALARM_CLEAR, cgemSIMFrm::onButtonAlarmClear)

    EVT_BUTTON(ID_BUTTON_SET_OPERATOR_ID, cgemSIMFrm::onButtonSetOperID)
    EVT_BUTTON(ID_BUTTON_SET_LOT_ID, cgemSIMFrm::onButtonSetLotID)
    
    EVT_BUTTON(ID_BUTTON_CLEAR_LOG, cgemSIMFrm::onButtonClearLog)
    EVT_UPDATE_UI(ID_BUTTON_CLEAR_LOG, cgemSIMFrm::onButtonClearLog_UPDATE)

    EVT_COMMAND(-1, wxEVT_SIM_UPDATE_STATUS, cgemSIMFrm::onUpdateStatus)
    EVT_COMMAND(-1, wxEVT_SIM_LOG_INFO, cgemSIMFrm::onLogInfo)
    EVT_COMMAND(-1, wxEVT_SIM_LOG_WARN, cgemSIMFrm::onLogWarn)
    EVT_COMMAND(-1, wxEVT_SIM_LOG_ERRR, cgemSIMFrm::onLogErrr)
    EVT_COMMAND(-1, wxEVT_SIM_UPDATE_PPID_LIST, cgemSIMFrm::onUpdatePPIDList)
    EVT_COMMAND(-1, wxEVT_SIM_HOST_SET_EC, cgemSIMFrm::onHostSetECAfter)
    EVT_COMMAND(-1, wxEVT_SIM_ALARM_SET, cgemSIMFrm::onAlarmSet)
END_EVENT_TABLE()

cgemSIMFrm::cgemSIMFrm(const cgemCB* pCB, cgemSIMCfg* pCFG, 
                       TSEMProcessState* pPS,
                       const wxString& title, const wxPoint& pos, 
                       const wxSize& size, long style)
    : wxFrame((wxFrame*)NULL, -1, title, pos, size, style)
    , m_pTimerLog(NULL)
    , m_bClosePermit(false)
    , m_pCB(pCB)
    , m_pCFG(pCFG)
    , m_pPS(pPS)
    , m_pDLPlans(NULL)
    , m_bQuit(false)
    , m_bPause(false)
    , m_bAbort(false)
    , m_bStop(false)
    , m_bTesting(false)
    , m_bDlgOpen(false)
    , m_bStopExecCalled(false)
    , m_pThStartExec(NULL)
    , m_pThStopExec(NULL)
    , m_pThPPSelect(NULL)
    , m_pThStop(NULL)
    , m_pThAbort(NULL)
    , m_pThStart(NULL)
    , m_pThPause(NULL)
    , m_pThResume(NULL)
    , m_pPoolBinData(NULL)
{
    m_pPoolBinData = new MemPoolFixed<TSEMBinData>(1024);
    m_pDLPlans = new TSEMDLPlans(m_pCB);

    wxString sWndTitle;
    sWndTitle.Printf("%s [%s]", g_szFROM, 
        m_pCB->m_pfnGetHSMSDesc(m_pCB->m_pvCtx));
    SetTitle(sWndTitle);

    // set the frame icon
    SetIcon(wxICON(cgemGUI));

    // create menu bars
    wxMenu* fileMenu    = new wxMenu("", wxMENU_TEAROFF);
    fileMenu->Append(mnuFILE_OPTIONS, 
        _("&Options\tCtrl+O"), _("cgemSIM Options"));

    // now append the newly created menu to the menu bar...
    wxMenuBar* menuBar = new wxMenuBar();
    menuBar->Append(fileMenu, _("&File"));

    // ... and attach this menu bar to the frame
    SetMenuBar(menuBar);

    wxPanel* pPanel = new wxPanel(this);
    wxSizer* pSizer = InitView(pPanel);

    m_txtLotID->SetMaxLength(iMAX_STR);
    m_txtOperatorID->SetMaxLength(TSEM_STR);

    initLogWnd();
        
    //Timers initialization:
    //Log timer: used to preiodically examine the log and output its content
    //to the log window
    m_pTimerLog = new wxTimer(this, TIMER_LOG);
    m_pTimerLog->Start(m_pCFG->m_iREFRESH_INTERVAL);

    logInfo(">>>>Begin cgemSIM session<<<<");

    pSizer->SetSizeHints(this);
    pSizer->Fit(this);
   
    initAlarmsWnd();
    initPPIDWnd();
    initVarsWnd();

    switchPS(GEM_READY);
}

cgemSIMFrm::~cgemSIMFrm(void)
{
    {
        MutexLock lock(m_mutQuit);
        m_bQuit = true;
        m_evtQuit.signal();
    }

    //Threads destruction
    delete m_pThStartExec;
    m_pThStartExec = NULL;

    delete m_pThStopExec;
    m_pThStopExec = NULL;

    delete m_pThPPSelect;
    m_pThPPSelect = NULL;

    delete m_pThStop;
    m_pThStop = NULL;

    delete m_pThAbort;
    m_pThAbort = NULL;

    delete m_pThStart;
    m_pThStart = NULL;

    delete m_pThPause;
    m_pThPause = NULL;

    delete m_pThResume;
    m_pThResume = NULL;

    //DLPlans destruction
    delete m_pDLPlans;
    m_pDLPlans = NULL;

    //Pools destruction
    delete m_pPoolBinData;
    m_pPoolBinData = NULL;
}

void cgemSIMFrm::logErrr(const char* pszMessage)
{
    m_bDlgOpen = true;
    m_log.add(Errr, g_szFROM, pszMessage);
    wxMessageBox(pszMessage, g_szFROM, wxICON_ERROR, this);
    m_bDlgOpen = false;
}

void cgemSIMFrm::logInfo(const char* pszMessage, bool bShowMsgBox)
{
    m_log.add(Info, g_szFROM, pszMessage);
    if(bShowMsgBox)
    {
        m_bDlgOpen = true;
        wxMessageBox(pszMessage, g_szFROM, wxOK, this);
        m_bDlgOpen = false;
    }
}

void cgemSIMFrm::logWarn(const char* pszMessage, bool bShowMsgBox)
{
    m_log.add(Warn, g_szFROM, pszMessage);
    if(bShowMsgBox)
    {
        m_bDlgOpen = true;
        wxMessageBox(pszMessage, g_szFROM, wxOK, this);
        m_bDlgOpen = false;
    }
}

bool cgemSIMFrm::goRemote()
{
    if(m_bDlgOpen)
    {
        return false;
    }

    /*
    wxCommandEvent event(wxEVT_SIM_CTRL_MODE);
    event.SetInt(0);
    AddPendingEvent(event);
    */

    return true;
}

bool cgemSIMFrm::goLocal()
{
    /*
    wxCommandEvent event(wxEVT_SIM_CTRL_MODE);
    event.SetInt(1);
    AddPendingEvent(event);
    */
    
    return true;
}

void cgemSIMFrm::updatePPIDList()
{
    wxCommandEvent event(wxEVT_SIM_UPDATE_PPID_LIST);
    AddPendingEvent(event);
}

unsigned char cgemSIMFrm::hostSetECBefore(const char* pszVarName, 
                                          const void* pValue)
{
    SECS_BYTE  EAC = 0; // return code 
                        // 0 - accepted
                        // 1 - denied, at least one constant does not exist
                        // 2 - denied, busy
                        // 3 - denied, at least one constant out of range
                        // 4-63 - reserved, other equipment specific error
    return EAC;
}

void cgemSIMFrm::hostSetECAfter(const char* pszVarName, const void* pValue)
{
    if(strcmp(pszVarName, "TsemOperatorID") == 0 ||
        strcmp(pszVarName, "SIMLotID") == 0)
    {
        wxCommandEvent event(wxEVT_SIM_HOST_SET_EC);
        event.SetString(pszVarName);
        AddPendingEvent(event);
    }
}

void cgemSIMFrm::onUpdateStatus(wxCommandEvent& event)
{
    wxString sStatus = event.GetString();
    if(!sStatus.IsEmpty())
    {
        wxString sMsg;
        sMsg.Printf("%s - %s", 
            TSEMProcessState::getProcessStateDesc(m_pPS->getCurProcessState()),
            sStatus.c_str());
        m_statStatus->SetLabel(sMsg);
    }
    else
    {
        m_statStatus->SetLabel(
            TSEMProcessState::getProcessStateDesc(m_pPS->getCurProcessState()));
    }
}

void cgemSIMFrm::onLogInfo(wxCommandEvent& event)
{
    bool bShowMsgBox = (event.GetInt() != 0);
    wxString sMsg = event.GetString();
    logInfo(sMsg.c_str(), bShowMsgBox);
}

void cgemSIMFrm::onLogWarn(wxCommandEvent& event)
{
    bool bShowMsgBox = (event.GetInt() != 0);
    wxString sMsg = event.GetString();
    logWarn(sMsg.c_str(), bShowMsgBox);
}

void cgemSIMFrm::onLogErrr(wxCommandEvent& event)
{
    wxString sMsg = event.GetString();
    logErrr(sMsg.c_str());
}

/*
void cgemSIMFrm::onCtrlMode(wxCommandEvent& event)
{
    bool bLocal = (event.GetInt() != 0);
    
    m_btnStartExec->Enable(bLocal);
    m_btnStopExec->Enable(bLocal);
    m_cboPPID->Enable(bLocal);
    m_btnLoadProg->Enable(bLocal);
    m_btnStart->Enable(bLocal);
    m_btnStop->Enable(bLocal);
    m_btnAbort->Enable(bLocal);
    m_btnPause->Enable(bLocal);
    m_btnResume->Enable(bLocal);
    m_txtOperatorID->Enable(bLocal);
    m_btnSetOperatorID->Enable(bLocal);
    m_txtLotID->Enable(bLocal);
    m_btnSetLotID->Enable(bLocal);

    logInfo(bLocal ? "Local mode activated" : "Remote mode activated");
}
*/

void cgemSIMFrm::onUpdatePPIDList(wxCommandEvent& event)
{
    initPPIDWnd();
}

void cgemSIMFrm::onHostSetECAfter(wxCommandEvent& event)
{
    initVarsWnd();
}

void cgemSIMFrm::onAlarmSet(wxCommandEvent& event)
{
    wxString sALName = event.GetString();

    if(sALName.IsEmpty())
    {
        logErrr("Please select the Alarm Name of Alarm you want to set!");
        return;
    }

    //we can set alarm if there is a transition exist to the "alarm"
    //state or if we are already there
    if(!(m_pPS->canSwitchTo(INIT_WITH_ALARMS) ||
        m_pPS->canSwitchTo(IDLE_WITH_ALARMS) ||
        m_pPS->canSwitchTo(ALARM_PAUSED) ||
        m_pPS->getCurProcessState() == INIT_WITH_ALARMS ||
        m_pPS->getCurProcessState() == IDLE_WITH_ALARMS ||
        m_pPS->getCurProcessState() == ALARM_PAUSED))
    {
        logErrr("This state is free of alarms, the Alarm can not be set!");
        return;
    }

    try
    {
        bool bRet = m_pCB->m_pfnAlarm(m_pCB->m_pvCtx, 
            sALName.c_str(), true, true);
        if(!bRet)
        {
            logErrr("The Alarm is already set!");
            return;
        }

        //append the alarm to the alarms combo 
        int iPos = m_cboAlarms->Append(sALName);

        if(m_cboAlarms->GetCount() > 0)
        {
            m_cboAlarms->Enable(true);
            m_btnAlarmClear->Enable(true);

            m_cboAlarms->SetSelection(iPos);
        }

        //allow to terminate waiting threads if any
        {
            MutexLock lock(m_mutQuit);
            m_evtQuit.signal();
        }

        if(!(m_pPS->getCurProcessState() == INIT_WITH_ALARMS ||
            m_pPS->getCurProcessState() == IDLE_WITH_ALARMS ||
            m_pPS->getCurProcessState() == ALARM_PAUSED))
        {
            if(m_pPS->getCurProcessState() == INIT)
            {
                switchPS(INIT_WITH_ALARMS);
            }
            else if(m_pPS->getCurProcessState() == IDLE)
            {
                switchPS(IDLE_WITH_ALARMS);
            }
            else
            {
                switchPS(ALARM_PAUSED);
            }
        }
    }
    catch(CGEMErr& gErr)
    {
        logErrr(gErr.what());
    }
}

void cgemSIMFrm::onOptions(wxCommandEvent& event)
{
    cgemSIMOptDlg dlg(this, m_pCFG);
    dlg.Centre();
    dlg.ShowModal();
}

void cgemSIMFrm::onCloseWindow(wxCloseEvent& event)
{
    if(!m_bClosePermit)
    {
        logErrr("Unable to close the window while application is running!");
        return;
    }

    if(!canClose())
    {
        logErrr("Unable to close the window while there is an open dialog!");
        return;
    }

    if(m_pTimerLog)
    {
        logInfo(">>>>End cgemSIM session<<<<");

        wxTimerEvent event;
        onTimerLog(event);

        m_pTimerLog->Stop();
        delete m_pTimerLog;
    }

    this->Destroy();
}

void cgemSIMFrm::onTimerLog(wxTimerEvent& event)
{
    std::list<LogItem*> lstLog;
    m_log.get(lstLog);

    if(!lstLog.empty())
    {
        //lockGui();
    
        std::list<LogItem*>::iterator iter;
        for(iter = lstLog.begin(); iter != lstLog.end(); ++iter)
        {
            LogItem* pLogItem = (*iter);
            outputToLogWnd(pLogItem);
        }
        
        long lCount = (long)m_lstLog->GetItemCount() - 1;
        if(lCount)
        {
            m_lstLog->EnsureVisible(lCount);
        }

        m_log.free(lstLog);

        //unlockGui();
    }
}

void cgemSIMFrm::outputToLogWnd(const LogItem* pLogItem)
{
    assert(pLogItem != NULL);

    //this provides the "ring" property of m_Log window
    //long lMaxLines = m_logInfo.m_nSLMaxLines;
    static long lMaxLines = 2048;
    long lCount = static_cast<long>(m_lstLog->GetItemCount());

    while (lCount >= lMaxLines)
    {
        m_lstLog->DeleteItem(0);
        lCount--;
    }

    long tmp = m_lstLog->InsertItem(lCount, pLogItem->szTimeStamp, 0);
    m_lstLog->SetItemData(tmp, lCount);
    m_lstLog->SetItem(lCount, 1, LogCollector::getLogTypeDesc(pLogItem->type));
    m_lstLog->SetItem(lCount, 2, pLogItem->szMsg);
}

void cgemSIMFrm::logOpStart(const char* pszCMD, bool bLocal)
{
    wxString sMsg;
    sMsg.Printf("Performing %s '%s'", bLocal ? "Local":"Remote", pszCMD);
    logInfo(sMsg.c_str());
}

void cgemSIMFrm::logOpEnd(const char* pszCMD, unsigned char HCACK, 
                          bool bLocal)
{
    wxString sMsg;
    if(HCACK == HCACK_OK)
    {
        sMsg.Printf("%s '%s': OK", 
            bLocal ? "Local":"Remote", pszCMD);
    }
    else if(HCACK == HCACK_DEFERRED_RUN)
    {
        sMsg.Printf("%s '%s': OK deferred", 
            bLocal ? "Local":"Remote", pszCMD);
    }
    else if(HCACK == HCACK_WRONG_PARAM)
    {
        sMsg.Printf("%s '%s': Fail, wrong param.", 
            bLocal ? "Local":"Remote", pszCMD);
    }
    else
    {
        sMsg.Printf("%s '%s': Failed", 
            bLocal ? "Local":"Remote", pszCMD);
    }
    
    logInfo(sMsg.c_str());
}

void cgemSIMFrm::logOpStatus(const char* pszStatus, bool bNote)
{
    m_pCB->m_pfnEvent(m_pCB->m_pvCtx, pszStatus, bNote);
    logInfo(pszStatus);
}

void cgemSIMFrm::warnHCACKRemote(const char* pszCmdName)
{
    wxString sMsg;
    sMsg.Printf("The '%s' command error: unable to perform in remote mode!",
        pszCmdName);
    logErrr(sMsg.c_str());
}

void cgemSIMFrm::warnHCACKErr(const char* pszCmdName, unsigned char HCACK)
{
    wxString sMsg;
    if(HCACK <= HCACK_OTHER)
    {
        sMsg.Printf("The '%s' command error: '%s'!",
            pszCmdName, CGStatesDesc::getHCACKDesc((eHCACK)HCACK));
    }
    else
    {
        sMsg.Printf("The '%s' command error: '%u'!",pszCmdName, HCACK);
    }
    logErrr(sMsg.c_str());
}

void cgemSIMFrm::onButtonSTART_EXEC(wxCommandEvent& event)
{
    if(m_pCB->m_pfnIsRemote(m_pCB->m_pvCtx))
    {
        warnHCACKRemote(g_szSTART_EXEC);
        return;
    }

    logOpStart(g_szSTART_EXEC);
    unsigned char HCACK = onCmd_START_EXEC();
    if(HCACK != HCACK_OK && HCACK != HCACK_DEFERRED_RUN)
    {
        warnHCACKErr(g_szSTART_EXEC, HCACK);
    }
    logOpEnd(g_szSTART_EXEC, HCACK);
}   

void cgemSIMFrm::onButtonSTART_EXEC_UPDATE(wxUpdateUIEvent& event)
{
    if(!m_pCB->m_pfnIsRemote(m_pCB->m_pvCtx) &&
        m_pPS->getCurProcessState() == GEM_READY)
    {
        event.Enable(true);
    }
    else
    {
        event.Enable(false);
    }   
}

void cgemSIMFrm::onButtonSTOP_EXEC(wxCommandEvent& event)
{
    if(m_pCB->m_pfnIsRemote(m_pCB->m_pvCtx))
    {
        warnHCACKRemote(g_szSTOP_EXEC);
        return;
    }
    
    logOpStart(g_szSTOP_EXEC);

    //verify that all alarms are cleared
    if(m_pCB->m_pfnIsAnyAlarmSet(m_pCB->m_pvCtx))
    {
        logErrr("Please verify that all alarms and abort conditions"
            " have been cleared before 'STOP EXEC'!");
    }
    
    unsigned char HCACK = onCmd_STOP_EXEC();
    if(HCACK != HCACK_OK && HCACK != HCACK_DEFERRED_RUN)
    {
        warnHCACKErr(g_szSTOP_EXEC, HCACK);
    }
    logOpEnd(g_szSTOP_EXEC, HCACK);
}

void cgemSIMFrm::onButtonSTOP_EXEC_UPDATE(wxUpdateUIEvent& event)
{
    if(!m_pCB->m_pfnIsRemote(m_pCB->m_pvCtx) &&
        m_pPS->canSwitchTo(GEM_READY) && 
        !m_bStopExecCalled &&
        !m_pCB->m_pfnIsAnyAlarmSet(m_pCB->m_pvCtx))
    {
        event.Enable(true);
    }
    else
    {
        event.Enable(false);
    }   
}

void cgemSIMFrm::onButtonPP_SELECT(wxCommandEvent& event)
{
    wxString sPPID;

    int iSel = m_cboPPID->GetSelection();
    if(iSel != wxNOT_FOUND)
    {
        if(m_cboPPID->GetCount() != 0)
        {
            sPPID = m_cboPPID->GetString(iSel);
        }
    }

    if(sPPID.IsEmpty())
    {
        logErrr("Please select the PPID of Process Program you want to load!");
        return;
    }

    if(m_pCB->m_pfnIsRemote(m_pCB->m_pvCtx))
    {
        warnHCACKRemote(g_szPP_SELECT);
        return;
    }

    logOpStart(g_szPP_SELECT);
    std::list<SECS_U4> lstSites;
    unsigned char HCACK = onCmd_PP_SELECT(sPPID.c_str(), lstSites);
    if(HCACK != HCACK_OK && HCACK != HCACK_DEFERRED_RUN)
    {
        warnHCACKErr(g_szPP_SELECT, HCACK);
    }
    logOpEnd(g_szPP_SELECT, HCACK);
}

void cgemSIMFrm::onButtonPP_SELECT_UPDATE(wxUpdateUIEvent& event)
{
    if(!m_pCB->m_pfnIsRemote(m_pCB->m_pvCtx) &&
        m_pPS->getCurProcessState() == IDLE && 
        !m_bStopExecCalled &&
        !m_cboPPID->IsEmpty())
    {
        event.Enable(true);
    }
    else
    {
        event.Enable(false);
    }
}

void cgemSIMFrm::onChoicePPID_UPDATE(wxUpdateUIEvent& event)
{
    onButtonPP_SELECT_UPDATE(event);
}

void cgemSIMFrm::onButtonSTOP(wxCommandEvent& event)
{
    if(m_pCB->m_pfnIsRemote(m_pCB->m_pvCtx))
    {
        warnHCACKRemote(g_szSTOP);
        return;
    }

    logOpStart(g_szSTOP);
    unsigned char HCACK = onCmd_STOP();
    if(HCACK != HCACK_OK && HCACK != HCACK_DEFERRED_RUN)
    {
        warnHCACKErr(g_szSTOP, HCACK);
    }
    logOpEnd(g_szSTOP, HCACK);
}

void cgemSIMFrm::onButtonSTOP_UPDATE(wxUpdateUIEvent& event)
{
    if(!m_pCB->m_pfnIsRemote(m_pCB->m_pvCtx) &&
        m_pPS->canSwitchTo(STOPPING))
    {
        event.Enable(true);
    }
    else
    {
        event.Enable(false);
    }
}

void cgemSIMFrm::onButtonABORT(wxCommandEvent& event)
{
    if(m_pCB->m_pfnIsRemote(m_pCB->m_pvCtx))
    {
        warnHCACKRemote(g_szABORT);
        return;
    }

    logOpStart(g_szABORT);
    unsigned char HCACK = onCmd_ABORT();
    if(HCACK != HCACK_OK && HCACK != HCACK_DEFERRED_RUN)
    {
        warnHCACKErr(g_szABORT, HCACK);
    }
    logOpEnd(g_szABORT, HCACK);
}

void cgemSIMFrm::onButtonABORT_UPDATE(wxUpdateUIEvent& event)
{
    if(!m_pCB->m_pfnIsRemote(m_pCB->m_pvCtx) &&
        m_pPS->canSwitchTo(ABORTING))
    {
        event.Enable(true);
    }
    else
    {
        event.Enable(false);
    }
}

void cgemSIMFrm::onButtonSTART(wxCommandEvent& event)
{
    if(m_pCB->m_pfnIsRemote(m_pCB->m_pvCtx))
    {
        warnHCACKRemote(g_szSTART);
        return;
    }

    logOpStart(g_szSTART);
    TSEMDLPlan dlPlan;
    std::list<SECS_U4> lstSites;
    unsigned char HCACK = onCmd_START(dlPlan, lstSites);
    if(HCACK != HCACK_OK && HCACK != HCACK_DEFERRED_RUN)
    {
        warnHCACKErr(g_szSTART, HCACK);
    }
    logOpEnd(g_szSTART, HCACK);
}

void cgemSIMFrm::onButtonSTART_UPDATE(wxUpdateUIEvent& event)
{
    if(!m_pCB->m_pfnIsRemote(m_pCB->m_pvCtx) &&
        m_pPS->getCurProcessState() == READY)
    {
        event.Enable(true);
    }
    else
    {
        event.Enable(false);
    }
}

void cgemSIMFrm::onButtonPAUSE(wxCommandEvent& event)
{
    if(m_pCB->m_pfnIsRemote(m_pCB->m_pvCtx))
    {
        warnHCACKRemote(g_szPAUSE);
        return;
    }

    logOpStart(g_szPAUSE);
    unsigned char HCACK = onCmd_PAUSE();
    if(HCACK != HCACK_OK && HCACK != HCACK_DEFERRED_RUN)
    {
        warnHCACKErr(g_szPAUSE, HCACK);
    }
    logOpEnd(g_szPAUSE, HCACK);
}

void cgemSIMFrm::onButtonPAUSE_UPDATE(wxUpdateUIEvent& event)
{
    if(!m_pCB->m_pfnIsRemote(m_pCB->m_pvCtx) &&
        m_pPS->canSwitchTo(PAUSING))
    {
        event.Enable(true);
    }
    else
    {
        event.Enable(false);
    }
}

void cgemSIMFrm::onButtonRESUME(wxCommandEvent& event)
{
    if(m_pCB->m_pfnIsRemote(m_pCB->m_pvCtx))
    {
        warnHCACKRemote(g_szRESUME);
        return;
    }

    logOpStart(g_szRESUME);
    unsigned char HCACK = onCmd_RESUME();
    if(HCACK != HCACK_OK && HCACK != HCACK_DEFERRED_RUN)
    {
        warnHCACKErr(g_szRESUME, HCACK);
    }
    logOpEnd(g_szRESUME, HCACK);
}

void cgemSIMFrm::onButtonRESUME_UPDATE(wxUpdateUIEvent& event)
{
    if(!m_pCB->m_pfnIsRemote(m_pCB->m_pvCtx) &&
        m_pPS->canSwitchTo(CHECKING))
    {
        event.Enable(true);
    }
    else
    {
        event.Enable(false);
    }
}

void cgemSIMFrm::onButtonAlarmClear(wxCommandEvent& event)
{
    wxString sALName = m_cboAlarms->GetString(m_cboAlarms->GetSelection());

    if(sALName.IsEmpty())
    {
        logErrr("Please select the Alarm Name of Alarm you want to clear!");
        return;
    }

    try
    {
        bool bRet = m_pCB->m_pfnAlarm(m_pCB->m_pvCtx, 
            sALName.c_str(), false, false);
        if(!bRet)
        {
            logErrr("The Alarm is not set to be cleared!");
            return;
        }

        //remove the alarm from the alarms combo 
        int iPos = m_cboAlarms->FindString(sALName);
        if(iPos == wxNOT_FOUND)
        {
            logErrr("The Alarm is not in the list of alarms set!");
            return;
        }
        m_cboAlarms->Delete(iPos);

        if(m_cboAlarms->GetCount() > 0)
        {
            m_cboAlarms->SetSelection(0);
        }
        else
        {
            m_cboAlarms->Enable(FALSE);
            m_btnAlarmClear->Enable(FALSE);
        }
        
        if(m_pCB->m_pfnIsAnyAlarmSet(m_pCB->m_pvCtx))
        {
            //the process state will not be changed until
            //there are alarms set.
            return;
        }

        if(m_pPS->getCurProcessState() == INIT_WITH_ALARMS)
        {
            switchPS(INIT);

            //because the START-EXEC thread has been already
            //terminated, we need to force the switch IDLE.
            switchPS(IDLE);
        }
        else if(m_pPS->getCurProcessState() == IDLE_WITH_ALARMS)
        {
            if(m_bStopExecCalled)
            {
                //the alarm can be generated while we are stopping the 
                //executive, so since the STOP exec thread has been already 
                //terminated, we need to force the switch to GEM-READY
                switchPS(GEM_READY);
                m_bStopExecCalled = false;
            }
            else
            {
                switchPS(IDLE);
            }
        }
        else
        {
            switchPS(PAUSED);
        }
    }
    catch(CGEMErr& gErr)
    {
        logErrr(gErr.what());        
    }
}

void cgemSIMFrm::onButtonSetOperID(wxCommandEvent& event)
{
    wxString sOperID = m_txtOperatorID->GetValue();

    try
    {
        m_pCB->m_pfnSetVarValue(m_pCB->m_pvCtx, "TsemOperatorID",
            sOperID.c_str(), (int)sOperID.length());
    }
    catch(CGEMErr& gErr)
    {
        logErrr(gErr.what());        
    }
}

void cgemSIMFrm::onButtonSetLotID(wxCommandEvent& event)
{
    wxString sLotID = m_txtLotID->GetValue();

    try
    {
        m_pCB->m_pfnSetVarValue(m_pCB->m_pvCtx, "SIMLotID",
            sLotID.c_str(), (int)sLotID.length());
    }
    catch(CGEMErr& gErr)
    {
        logErrr(gErr.what());        
    }
}

void cgemSIMFrm::onButtonClearLog(wxCommandEvent& event)
{
    if (wxMessageBox("Are you sure you want to clear the log?", 
        g_szFROM, wxYES_NO|wxICON_QUESTION|wxNO_DEFAULT) == wxYES) 
    {
        m_lstLog->DeleteAllItems();
    }
}

void cgemSIMFrm::onButtonClearLog_UPDATE(wxUpdateUIEvent& event)
{
    if(m_lstLog->GetItemCount())
    {
        event.Enable(true);
    }
    else
    {
        event.Enable(false);
    }
}

void cgemSIMFrm::initLogWnd()
{
    wxListItem itemCol;
    itemCol.m_mask = wxLIST_MASK_TEXT | wxLIST_MASK_WIDTH;
    itemCol.m_format = wxLIST_FORMAT_LEFT;
    itemCol.m_image = -1;

    wxRect rect = m_lstLog->GetClientRect();
    int nColInterval = rect.GetWidth()/32;

    itemCol.m_text = _T("Date/Time");
    itemCol.m_width = nColInterval*  10;
    m_lstLog->InsertColumn(0, itemCol);

    itemCol.m_text = _T("Type");
    itemCol.m_width = nColInterval*  4;
    m_lstLog->InsertColumn(1, itemCol);

    itemCol.m_text = _T("Message");
    itemCol.m_width = nColInterval*  17;
    m_lstLog->InsertColumn(2, itemCol); 
}

void cgemSIMFrm::initAlarmsWnd()
{
    //initialize ALARMS list
    m_cboAlarms->Enable(false);
    m_btnAlarmClear->Enable(false);
}

void cgemSIMFrm::initPPIDWnd()
{
    m_cboPPID->Clear();

    //initialize PPID list
    std::list<std::string> lstPPID;
    m_pCB->m_pfnPPIDList(m_pCB->m_pvCtx, &lstPPID);

    std::list<std::string>::iterator iter;
    for(iter = lstPPID.begin(); iter != lstPPID.end(); ++iter)
    {
        m_cboPPID->Append((*iter).c_str());
    }

    if(m_cboPPID->GetCount() >= 0)
    {
        m_cboPPID->SetSelection(0);
    }
}

void cgemSIMFrm::initVarsWnd()
{
    try
    {
        char szOperID[TSEM_STR + 1] = {0};
        m_pCB->m_pfnGetVarValue(m_pCB->m_pvCtx, "TsemOperatorID", szOperID);
        m_txtOperatorID->SetValue(szOperID);

        char szLotID[iMAX_STR + 1] = {0};
        m_pCB->m_pfnGetVarValue(m_pCB->m_pvCtx, "SIMLotID", szLotID);

        m_txtLotID->SetValue(szLotID);
        logInfo("Update variable values");

    }
    catch(CGEMErr& gErr)
    {
        logErrr(gErr.what());        
    }
}

void cgemSIMFrm::updateStatus(const char* pszStatus)
{
    if(!m_bQuit)
    {
        wxCommandEvent event(wxEVT_SIM_UPDATE_STATUS);
        if(pszStatus)
        {
            event.SetString(pszStatus);
            logInfo(pszStatus);
        }
        AddPendingEvent(event);
    }
}

unsigned char cgemSIMFrm::proc_START_EXEC(const CDataItem& diCommand, 
                                       CDataItem& diRespond)
{
    logOpStart(g_szSTART_EXEC, false);

    unsigned char HCACK = HCACK_OTHER;
    
    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    if(nParamCount == 0)
    {
        if(m_pCB->m_pfnIsRemote(m_pCB->m_pvCtx))
        {
            HCACK = onCmd_START_EXEC();
        }
        else
        {
            HCACK = HCACK_CAN_NOT_PERFORM_NOW;
        }   
    }
    else
    {
        //this command should have no parameters, however
        //in order to be SEMI E5 compliant, we need to perform 
        //the following check and tell the host that all parameters are
        //unknown(do not exist).
        composeRCWrongParams(diCommand, diRespond, nParamCount);
        HCACK = HCACK_WRONG_PARAM;
    }
    
    logOpEnd(g_szSTART_EXEC, HCACK, false);

    return HCACK;
}

unsigned char cgemSIMFrm::onCmd_START_EXEC()
{
    unsigned char ret = HCACK_OTHER;

    if (m_pPS->getCurProcessState() == GEM_READY &&
        m_pPS->canSwitchTo(INIT))
    {
        try
        {
            if (m_pThStartExec)
            {
                delete m_pThStartExec;
                m_pThStartExec = NULL;
            }

            m_pThStartExec = new Thread(thSTART_EXEC, this);
            ret = HCACK_DEFERRED_RUN;
        }
        catch (SyncErr& sErr) 
        {
            std::string sErrDesc;
            format(sErrDesc, "Error creating thSTART_EXEC thread: %s",
                sErr.what());

            m_pCB->m_pfnOnError(m_pCB->m_pvCtx, g_szFROM, sErrDesc.c_str());
        }
    }
    else if (m_pPS->getCurProcessState() == IDLE)
    {
        ret = HCACK_REJECT;
    }
    else
    {
        ret = HCACK_CAN_NOT_PERFORM_NOW;
    }

    return ret;
}

void* cgemSIMFrm::thSTART_EXEC(void* pvParam)
{
    cgemSIMFrm* pThis = (cgemSIMFrm*)pvParam;
    assert(pThis);

    pThis->START_EXEC();

    return NULL;
}

void cgemSIMFrm::START_EXEC()
{
    try
    {
        logOpStatus(g_szSTART_EXEC_BEGIN);
        switchPS(INIT);

        int iRet = waitForOpComplete(m_pCFG->m_iSTART_EXEC_TIMEOUT);
        if (iRet == WT_QUIT)
        {
            return;
        }

        if(m_pCFG->m_bSTART_EXEC_SUCCESS)
        {
            logOpStatus(g_szSTART_EXEC_END);
            switchPS(IDLE);
        }
        else
        {
            logOpStatus(g_szSTART_EXEC_FAILED);
            setAlarm("TesterExecInit01");
        }
    }
    catch (CGEMErr& gErr) 
    {
        m_pCB->m_pfnOnError(m_pCB->m_pvCtx, g_szFROM, gErr.what());
    }
}

unsigned char cgemSIMFrm::proc_STOP_EXEC(const CDataItem& diCommand, 
                                      CDataItem& diRespond)
{
    logOpStart(g_szSTOP_EXEC, false);

    unsigned char HCACK = HCACK_OTHER;
    
    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    if(nParamCount == 0)
    {
        
        if(m_pCB->m_pfnIsRemote(m_pCB->m_pvCtx))
        {
            //Command has no parameters
            HCACK = onCmd_STOP_EXEC();
        }
        else
        {
            HCACK = HCACK_CAN_NOT_PERFORM_NOW;
        }
    }
    else
    {
        //this command should have no parameters, however
        //in order to be SEMI E5 compliant, we need to perform 
        //the following check and tell the host that all parameters are
        //unknown(do not exist).
        composeRCWrongParams(diCommand, diRespond, nParamCount);
        HCACK = HCACK_WRONG_PARAM;
    }

    logOpEnd(g_szSTOP_EXEC, HCACK, false);

    return HCACK;
}

unsigned char cgemSIMFrm::onCmd_STOP_EXEC()
{
    unsigned char ret = HCACK_OTHER;

    if (m_pPS->canSwitchTo(GEM_READY) && 
        !m_bStopExecCalled &&
        !m_pCB->m_pfnIsAnyAlarmSet(m_pCB->m_pvCtx))
    {
        try
        {
            //this flag will prevent from  reentry to this function if 
            //previously this function was called. Flag will reset in 
            //appropriate thread function when operation is finish or 
            //in the following catch block.
            m_bStopExecCalled = true;

            if (m_pThStopExec)
            {
                delete m_pThStopExec;
                m_pThStopExec = NULL;
            }

            m_pThStopExec = new Thread(thSTOP_EXEC, this);
            ret = HCACK_DEFERRED_RUN;
        }
        catch (SyncErr& sErr) 
        {
            m_bStopExecCalled = false;

            std::string sErrDesc;
            format(sErrDesc, "Error creating thSTOP_EXEC thread: %s",
                sErr.what());
            m_pCB->m_pfnOnError(m_pCB->m_pvCtx, g_szFROM, sErrDesc.c_str());
        }
    }
    else if (m_pPS->getCurProcessState() == GEM_READY)
    {
        ret = HCACK_REJECT;
    }
    else
    {
        ret = HCACK_CAN_NOT_PERFORM_NOW;
    }

    return ret;
}

void* cgemSIMFrm::thSTOP_EXEC(void* pvParam)
{
    cgemSIMFrm* pThis = (cgemSIMFrm*)pvParam;
    assert(pThis);

    pThis->STOP_EXEC();

    return NULL;
}

void cgemSIMFrm::STOP_EXEC()
{
    try
    {
        logOpStatus(g_szSTOP_EXEC_BEGIN);
        
        int iRet = waitForOpComplete(m_pCFG->m_iSTOP_EXEC_TIMEOUT);
        if (iRet == WT_QUIT)
        {
            return;
        }
        
        if(m_pCFG->m_bSTOP_EXEC_SUCCESS)
        {
            logOpStatus(g_szSTOP_EXEC_END);
            switchPS(GEM_READY);
        }
        else
        {
            logOpStatus(g_szSTOP_EXEC_FAILED);
            setAlarm("TesterExecDeInit01");
        }
        m_bStopExecCalled = false;
    }
    catch (CGEMErr& gErr) 
    {
        m_pCB->m_pfnOnError(m_pCB->m_pvCtx, 
            g_szFROM, gErr.what());
    }
}

unsigned char cgemSIMFrm::proc_PP_SELECT(const CDataItem& diCommand, 
                                         CDataItem& diRespond)
{
    logOpStart(g_szPP_SELECT, false);

    unsigned char HCACK = HCACK_OTHER;
    
    std::list<SECS_U4> lstSites;
    std::string sPARAM;
    std::string sPPID;
    bool bPPID = false;

    std::list<CDataItem> lstWrongParams;

    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    for (int i = 0; i < nParamCount; ++i)
    {
        std::string sCPNAME;
        processCP(diCommand, sCPNAME);

        if(sCPNAME == "DEFINEDSITELIST")
        {
            proc_SITELIST(lstWrongParams, sCPNAME, diCommand, lstSites);
        }
        else if(sCPNAME == "PROCESSPARAMETER")
        {
            if(diCommand.GetNextDataType() == SEMI_A)
            {
                readSEMI_A(diCommand, sPARAM);
                if(sPARAM.length() > 80)
                {
                    //format is incorrect
                    addToRCWrongParamsList(sCPNAME, 3, lstWrongParams);
                }
            }
            else
            {
                //type is incorrect
                addToRCWrongParamsList(sCPNAME, 3, lstWrongParams);
                diCommand.skipDataItem();
            }
        }
        else if(sCPNAME == "PPID")
        {
            if(diCommand.GetNextDataType() == SEMI_A)
            {
                readSEMI_A(diCommand, sPPID);
                if(sPPID.length() > 80 || sPPID.length() == 0)
                {
                    //format is incorrect
                    addToRCWrongParamsList(sCPNAME, 3, lstWrongParams);
                }
            }
            else
            {
                //type is incorrect
                addToRCWrongParamsList(sCPNAME, 3, lstWrongParams);
                diCommand.skipDataItem();
            }

            bPPID = true;
        }
        else
        {
            //parameter is unknown
            addToRCWrongParamsList(sCPNAME, 1, lstWrongParams);
            diCommand.skipDataItem();
        }
    }

    if(!bPPID)
    {
        //the parameter is mandatory, but not given
        addToRCWrongParamsList("PPID", 1, lstWrongParams);
    }

    if(lstWrongParams.empty())
    {
        if(m_pCB->m_pfnIsRemote(m_pCB->m_pvCtx))
        {
            HCACK = onCmd_PP_SELECT(sPPID.c_str(), lstSites);
        }
        else
        {
            HCACK = HCACK_CAN_NOT_PERFORM_NOW;
        }
    }
    else
    {
        fillRCWrongParamsList(lstWrongParams, diRespond);
        HCACK = HCACK_WRONG_PARAM;
    }

    logOpEnd(g_szPP_SELECT, HCACK, false);

    return HCACK;
}

unsigned char cgemSIMFrm::onCmd_PP_SELECT(const char* pszPPID,
    const std::list<SECS_U4>& lstSites)
{
    unsigned char ret = HCACK_OTHER;

    if (m_pPS->getCurProcessState() == IDLE && 
        m_pPS->canSwitchTo(SETTING_UP) && !m_bStopExecCalled)
    {
        try
        {
            m_sPPID = pszPPID;

            {
                MutexLock lock(m_mutSites);
                if(lstSites.empty())
                {
                    //if PP-SELECT command has no SITELIST parameter
                    //or it is empty we assume that all current test sites
                    //should be initially enabled
                    m_lstPPSelectSites.assign(m_lstDefaultSites.begin(),
                        m_lstDefaultSites.end());
                }
                else
                {
                    if(isSiteListValid(lstSites))
                    {
                        m_lstPPSelectSites.assign(lstSites.begin(), 
                            lstSites.end());
                    }
                    else
                    {
                        return HCACK_NO_OBJECT_EXIST;
                    }
                }
            }

            if (m_pThPPSelect)
            {
                delete m_pThPPSelect;
                m_pThPPSelect = NULL;
            }

            m_pThPPSelect = new Thread(thPP_SELECT, this);
            ret = HCACK_DEFERRED_RUN;
        }
        catch (SyncErr& sErr) 
        {
            std::string sErrDesc;
            format(sErrDesc, "Error creating thPP_SELECT thread: %s",
                sErr.what());
            m_pCB->m_pfnOnError(m_pCB->m_pvCtx, g_szFROM, sErrDesc.c_str());
        }
    }
    else if (m_pPS->getCurProcessState() == SETTING_UP ||
        m_pPS->getCurProcessState() == READY)
    {
        ret = HCACK_REJECT;
    }
    else
    {
        ret = HCACK_CAN_NOT_PERFORM_NOW;
    }

    return ret;
}

void* cgemSIMFrm::thPP_SELECT(void* pvParam)
{
    cgemSIMFrm* pThis = (cgemSIMFrm*)pvParam;
    assert(pThis);

    pThis->PP_SELECT(pThis->m_sPPID.c_str(), pThis->m_lstPPSelectSites);

    return NULL;
}

void cgemSIMFrm::PP_SELECT(const char* pszPPID, 
                           const std::list<SECS_U4>& lstSites)
{
    if(PP_SELECT_before(pszPPID, lstSites) == PP_OK)
    {
        if(waitForOpComplete(m_pCFG->m_iPP_SELECT_TIMEOUT) != WT_QUIT)
        {
            if(canContinuePPSELECT())
            {
                PP_SELECT_after(pszPPID, lstSites);
            }
        }
    }
}

int cgemSIMFrm::PP_SELECT_before(const char* pszPPID, 
                                  const std::list<SECS_U4>& lstSites)
{
    int iRet = PP_UNKNOWN_ERR;
    try
    {
        logOpStatus(g_szPP_SELECT_BEGIN);
        switchPS(SETTING_UP);

        iRet = parsePP(pszPPID);
        if(iRet != PP_OK)
        {
            logOpStatus(g_szPP_SELECT_FAILED);
            //we will not transition to the ALARM_PAUSED, because the program
            //is not loaded, so we return to IDLE and generate an alarm
            switchPS(IDLE);

            if(iRet == PP_VALIDATE_ERR)
            {
                setAlarm("PPValidate");
            }
            else if(iRet == PP_DATA_GET_ERR)
            {
                setAlarm("PPDataGet");
            }
            else if(iRet == PP_NOT_EXIST_ERR)
            {
                setAlarm("PPNotExist");
            }
        }
    }
    catch (CGEMErr& gErr) 
    {
        m_pCB->m_pfnOnError(m_pCB->m_pvCtx, g_szFROM, gErr.what());
    }
    return iRet;
}

void cgemSIMFrm::PP_SELECT_after(const char* pszPPID, 
                                 const std::list<SECS_U4>& lstSites)
{
    try
    {
        if(m_pCFG->m_bPP_SELECT_SUCCESS)
        {
            //set PP vars
            int iLen = (int)strlen(pszPPID);
            m_pCB->m_pfnSetVarValue(m_pCB->m_pvCtx, 
                "GemPPExecName", pszPPID, iLen);
            m_pCB->m_pfnSetVarValue(m_pCB->m_pvCtx, 
                "TsemProcessProgramID", pszPPID, iLen);

            logOpStatus(g_szPP_SELECT_END);
            switchPS(READY);
        }
        else
        {
            logOpStatus(g_szPP_SELECT_FAILED);
            //we will not transition to the ALARM_PAUSED, because the program
            //is not loaded, so we return to IDLE and generate an alarm
            switchPS(IDLE);
            setAlarm("PPSelectFail01");
        }
    }
    catch (CGEMErr& gErr) 
    {
        m_pCB->m_pfnOnError(m_pCB->m_pvCtx, g_szFROM, gErr.what());
    }
}

int cgemSIMFrm::parsePP(const char* pszPPID)
{
    int iRet = PP_OK;

    int nSize = m_pCB->m_pfnGetPPSize(m_pCB->m_pvCtx, pszPPID);
    char* pszBody = NULL;
    if (nSize > 0)
    {
        pszBody = new char[nSize + 1];
        memset(pszBody, 0, nSize + 1);
        if(m_pCB->m_pfnGetPPData(m_pCB->m_pvCtx, pszPPID, 
            (unsigned char*)pszBody, nSize))
        {
            try
            {
                //check, if pBody is a valid XML
                cgemSIMPP pp(pszBody);
                if (pp.getType() == "cgemSIM_PP" &&
                    pp.getVersion() == "1.0.0.0")
                {
                    m_sPPVersion = pp.getVersion();
                    if(pp.getProgram().size() == 0 ||
                       pp.getProjectFile().size() == 0)
                    {
                        iRet = PP_VALIDATE_ERR; 
                    }
                }
                else
                {
                    iRet = PP_VALIDATE_ERR; 
                }
            }
            catch (CGEMErr&)
            {
                iRet = PP_VALIDATE_ERR; 
            }
        }
        else
        {
            iRet = PP_DATA_GET_ERR; 
        }

        delete[] pszBody;
    }
    else
    {
        iRet = PP_NOT_EXIST_ERR;
    }

    return iRet;
}

unsigned char cgemSIMFrm::proc_STOP(const CDataItem& diCommand, 
                                         CDataItem& diRespond)
{
    logOpStart(g_szSTOP, false);

    unsigned char HCACK = HCACK_OTHER;

    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    if(nParamCount == 0)
    {
        if(m_pCB->m_pfnIsRemote(m_pCB->m_pvCtx))
        {
            //Command has no parameters
            HCACK = onCmd_STOP();
        }
        else
        {
            HCACK = HCACK_CAN_NOT_PERFORM_NOW;
        }
    }
    else
    {
        //this command should have no parameters, however
        //in order to be SEMI E5 compliant, we need to perform 
        //the following check and tell the host that all parameters are
        //unknown(do not exist).
        composeRCWrongParams(diCommand, diRespond, nParamCount);
        HCACK = HCACK_WRONG_PARAM;
    }

    logOpEnd(g_szSTOP, HCACK, false);

    return HCACK;
}

unsigned char cgemSIMFrm::onCmd_STOP()
{
    unsigned char ret = HCACK_OTHER;

    if (m_pPS->canSwitchTo(STOPPING))
    {
        try
        {
            if (m_pThStop)
            {
                delete m_pThStop;
                m_pThStop = NULL;
            }

            m_pThStop = new Thread(thSTOP, this);
            ret = HCACK_DEFERRED_RUN;
        }
        catch (SyncErr& sErr) 
        {
            std::string sErrDesc;
            format(sErrDesc, "Error creating thSTOP thread: %s", sErr.what());
            m_pCB->m_pfnOnError(m_pCB->m_pvCtx, g_szFROM, sErrDesc.c_str());
        }
    }
    else if (m_pPS->getCurProcessState() == STOPPING)
    {
        ret = HCACK_REJECT;
    }
    else
    {
        ret = HCACK_CAN_NOT_PERFORM_NOW;
    }

    return ret;
}

void* cgemSIMFrm::thSTOP(void* pvParam)
{
    cgemSIMFrm* pThis = (cgemSIMFrm*)pvParam;
    assert(pThis);

    pThis->STOP();

    return NULL;
}


void cgemSIMFrm::STOP()
{
    try
    {
        logOpStatus(g_szSTOP_BEGIN);
        switchPS(STOPPING);

        {
            MutexLock lock(m_mutOp);
            m_bStop = true;
        }

        //allow to terminate waiting threads if any
        {
            MutexLock lock(m_mutQuit);
            m_evtQuit.signal();
        }

        int iRet = waitForOpComplete(m_pCFG->m_iSTOP_TIMEOUT);
        if (iRet == WT_QUIT)
        {
            return;
        }

        //wait until start thread is finished
        if (m_pThStart)
        {
            delete m_pThStart;
            m_pThStart = NULL;	
        }

        if(canContinueSTOP())
        {
            if(m_pCFG->m_bSTOP_SUCCESS)
            {
                logOpStatus(g_szSTOP_END);
                switchPS(IDLE);

                //after STOP it is possible that we have a set alarm, 
                //so the IDLE is a pass through state to IDLE_WITH_ALARMS
                if(m_pCB->m_pfnIsAnyAlarmSet(m_pCB->m_pvCtx))
                {
                    switchPS(IDLE_WITH_ALARMS);
                }
            }
            else
            {
                logOpStatus(g_szSTOP_FAILED);
                //we can not set alarm in the STOPPING state, we need to
                //go to IDLE and then generate an alarm.
                switchPS(IDLE);
                setAlarm("StopFail01");
            }
        }
    }
    catch (CGEMErr& gErr) 
    {
        m_pCB->m_pfnOnError(m_pCB->m_pvCtx, g_szFROM, gErr.what());
    }
}

unsigned char cgemSIMFrm::proc_ABORT(const CDataItem& diCommand, 
                                    CDataItem& diRespond)
{
    logOpStart(g_szABORT, false);

    unsigned char HCACK = HCACK_OTHER;

    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    if(nParamCount == 0)
    {
        if(m_pCB->m_pfnIsRemote(m_pCB->m_pvCtx))
        {
            //Command has no parameters
            HCACK = onCmd_ABORT();
        }
        else
        {
            HCACK = HCACK_CAN_NOT_PERFORM_NOW;
        }
    }
    else
    {
        //this command should have no parameters, however
        //in order to be SEMI E5 compliant, we need to perform 
        //the following check and tell the host that all parameters are
        //unknown(do not exist).
        composeRCWrongParams(diCommand, diRespond, nParamCount);
        HCACK = HCACK_WRONG_PARAM;
    }

    logOpEnd(g_szABORT, HCACK, false);

    return HCACK;
}

unsigned char cgemSIMFrm::onCmd_ABORT()
{
    unsigned char ret = HCACK_OTHER;

    if (m_pPS->canSwitchTo(ABORTING))
    {
        try
        {
            if (m_pThAbort)
            {
                delete m_pThAbort;
                m_pThAbort = NULL;
            }

            m_pThAbort = new Thread(thABORT, this);
            ret = HCACK_DEFERRED_RUN;
        }
        catch (SyncErr& sErr) 
        {
            std::string sErrDesc;
            format(sErrDesc, "Error creating thABORT thread: %s",sErr.what());
            m_pCB->m_pfnOnError(m_pCB->m_pvCtx, g_szFROM, sErrDesc.c_str());
        }
    }
    else if (m_pPS->getCurProcessState() == ABORTING)
    {
        ret = HCACK_REJECT;
    }
    else
    {
        ret = HCACK_CAN_NOT_PERFORM_NOW;
    }

    return ret;
}

void* cgemSIMFrm::thABORT(void* pvParam)
{
    cgemSIMFrm* pThis = (cgemSIMFrm*)pvParam;
    assert(pThis);

    pThis->ABORT();

    return NULL;
}

void cgemSIMFrm::ABORT()
{
    try
    {
        logOpStatus(g_szABORT_BEGIN);
        switchPS(ABORTING);

        {
            MutexLock lock(m_mutOp);
            m_bAbort = true;
        }
        
        {
            MutexLock lock(m_mutQuit);
            m_evtQuit.signal();
        }

        int iRet = waitForOpComplete(m_pCFG->m_iABORT_TIMEOUT);
        if (iRet == WT_QUIT)
        {
            return;
        }

        if(m_pCFG->m_bABORT_SUCCESS)
        {
            logOpStatus(g_szABORT_END);
            switchPS(IDLE);

            //after ABORT it is possible that we have a set alarm, 
            //so the IDLE is a pass through state to IDLE_WITH_ALARMS
            if(m_pCB->m_pfnIsAnyAlarmSet(m_pCB->m_pvCtx))
            {
                switchPS(IDLE_WITH_ALARMS);
            }
        }
        else
        {
            logOpStatus(g_szABORT_FAILED);
            //we can not set alarm in the ABORTING state, we need to
            //go to IDLE and then generate an alarm.
            switchPS(IDLE);
            setAlarm("AbortFail01");
        }
    }
    catch (CGEMErr& gErr) 
    {
        m_pCB->m_pfnOnError(m_pCB->m_pvCtx, g_szFROM, gErr.what());
    }
}

unsigned char cgemSIMFrm::proc_PAUSE(const CDataItem& diCommand, 
                                     CDataItem& diRespond)
{
    logOpStart(g_szPAUSE, false);

    unsigned char HCACK = HCACK_OTHER;

    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    if(nParamCount == 0)
    {
        if(m_pCB->m_pfnIsRemote(m_pCB->m_pvCtx))
        {
            //Command has no parameters
            HCACK = onCmd_PAUSE();
        }
        else
        {
            HCACK = HCACK_CAN_NOT_PERFORM_NOW;
        }
    }
    else
    {
        //this command should have no parameters, however
        //in order to be SEMI E5 compliant, we need to perform 
        //the following check and tell the host that all parameters are
        //unknown(do not exist).
        composeRCWrongParams(diCommand, diRespond, nParamCount);
        HCACK = HCACK_WRONG_PARAM;
    }

    logOpEnd(g_szPAUSE, HCACK, false);

    return HCACK;
}

unsigned char cgemSIMFrm::onCmd_PAUSE()
{
    unsigned char ret = HCACK_OTHER;

    if (m_pPS->canSwitchTo(PAUSING))
    {
        try
        {
            if (m_pThPause)
            {
                delete m_pThPause;
                m_pThPause = NULL;
            }

            m_pThPause = new Thread(thPAUSE, this);
            ret = HCACK_DEFERRED_RUN;
        }
        catch (SyncErr& sErr) 
        {
            std::string sErrDesc;
            format(sErrDesc, "Error creating thPAUSE thread: %s",
                sErr.what());
            m_pCB->m_pfnOnError(m_pCB->m_pvCtx, g_szFROM, sErrDesc.c_str());
        }
    }
    else if (m_pPS->getCurProcessState() == PAUSING ||
             m_pPS->getCurProcessState() == PAUSED)
    {
        ret = HCACK_REJECT;
    }
    else
    {
        ret = HCACK_CAN_NOT_PERFORM_NOW;
    }

    return ret;
}

void* cgemSIMFrm::thPAUSE(void* pvParam)
{
    cgemSIMFrm* pThis = (cgemSIMFrm*)pvParam;
    assert(pThis);

    pThis->PAUSE();

    return NULL;
}

void cgemSIMFrm::PAUSE()
{
    try
    {
        logOpStatus(g_szPAUSE_BEGIN);
        switchPS(PAUSING);

        {
            MutexLock lock(m_mutOp);
            m_bPause = true;
        }
                
        {
            MutexLock lock(m_mutQuit);
            m_evtQuit.signal();
        }

        int iRet = waitForOpComplete(m_pCFG->m_iPAUSE_TIMEOUT);
        if (iRet == WT_QUIT)
        {
            return;
        }
        
        if(canContinuePAUSE())
        {
            if(m_pCFG->m_bPAUSE_SUCCESS)
            {
                logOpStatus(g_szPAUSE_END);
                switchPS(PAUSED);
            }
            else
            {
                logOpStatus(g_szPAUSE_FAILED);
                setAlarm("PauseFail01");
            }
        }
    }
    catch (CGEMErr& gErr) 
    {
        m_pCB->m_pfnOnError(m_pCB->m_pvCtx, g_szFROM, gErr.what());
    }
}

unsigned char cgemSIMFrm::proc_RESUME(const CDataItem& diCommand, 
                                     CDataItem& diRespond)
{
    logOpStart(g_szRESUME, false);

    unsigned char HCACK = HCACK_OTHER;

    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    if(nParamCount == 0)
    {
        if(m_pCB->m_pfnIsRemote(m_pCB->m_pvCtx))
        {
            //Command has no parameters
            HCACK = onCmd_RESUME();
        }
        else
        {
            HCACK = HCACK_CAN_NOT_PERFORM_NOW;
        }
    }
    else
    {
        //this command should have no parameters, however
        //in order to be SEMI E5 compliant, we need to perform 
        //the following check and tell the host that all parameters are
        //unknown(do not exist).
        composeRCWrongParams(diCommand, diRespond, nParamCount);
        HCACK = HCACK_WRONG_PARAM;
    }

    logOpEnd(g_szRESUME, HCACK, false);

    return HCACK;
}

unsigned char cgemSIMFrm::onCmd_RESUME()
{
    unsigned char ret = HCACK_OTHER;

    if (m_pPS->canSwitchTo(CHECKING))
    {
        try
        {
            if (m_pThResume)
            {
                delete m_pThResume;
                m_pThResume = NULL;
            }

            m_pThResume = new Thread(thRESUME, this);
            ret = HCACK_DEFERRED_RUN;
        }
        catch (SyncErr& sErr) 
        {
            std::string sErrDesc;
            format(sErrDesc, "Error creating thRESUME thread: %s", sErr.what());
            m_pCB->m_pfnOnError(m_pCB->m_pvCtx, g_szFROM, sErrDesc.c_str());
        }
    }
    else if (m_pPS->getCurProcessState() == CHECKING)
    {
        ret = HCACK_REJECT;
    }
    else
    {
        ret = HCACK_CAN_NOT_PERFORM_NOW;
    }

    return ret;
}

void* cgemSIMFrm::thRESUME(void* pvParam)
{
    cgemSIMFrm* pThis = (cgemSIMFrm*)pvParam;
    assert(pThis);

    pThis->RESUME();

    return NULL;
}

void cgemSIMFrm::RESUME()
{
    try
    {
        logOpStatus(g_szRESUME_BEGIN);
        switchPS(CHECKING);

        int iRet = waitForOpComplete(m_pCFG->m_iRESUME_TIMEOUT);
        if (iRet == WT_QUIT)
        {
            return;
        }

        if(canContinueRESUME())
        {
            if(m_pCFG->m_bRESUME_SUCCESS)
            {
                logOpStatus(g_szRESUME_END);

                eTSEMState st = m_pPS->getPrevProcessingProcessState();
                if(st == SETTING_UP)
                {
                    switchPS(st);
                }
                else if(st == EXECUTING)
                {
                    switchPS(READY);
                    switchPS(EXECUTING);
                }
                else
                {
                    switchPS(st);
                }

                {
                    MutexLock lock(m_mutOp);
                    m_bPause = false;
                }
            }
            else
            {
                logOpStatus(g_szRESUME_FAILED);
                setAlarm("ResumeFail01");
            }
        }
    }
    catch (CGEMErr& gErr) 
    {
        m_pCB->m_pfnOnError(m_pCB->m_pvCtx, g_szFROM, gErr.what());
    }
}

unsigned char cgemSIMFrm::proc_DEFINE_DATALOG_PLAN(const CDataItem& diCommand,
                                                   CDataItem& diRespond)
{
    logOpStart(g_szDEFINE_DATALOG_PLAN, false);

    unsigned char HCACK = HCACK_OTHER;

    TSEMDLPlan dlPlan;
    bool bPlanName = false;

    std::list<CDataItem> lstWrongParams;

    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    for (int i = 0; i < nParamCount; ++i)
    {
        std::string sCPNAME;
        processCP(diCommand, sCPNAME);

        if(sCPNAME == "DATALOGPLANNAME")
        {
            proc_DATALOGPLANNAME(lstWrongParams, sCPNAME, diCommand, dlPlan);
            bPlanName = true;
        }
        else if(sCPNAME == "DATALOGDATASETS")
        {
            proc_DATALOGDATASETS(lstWrongParams, sCPNAME, diCommand, dlPlan);
        }
        else if(sCPNAME == "DATALOGBYTESTYPE")
        {
            proc_DATALOGBYTESTYPE(lstWrongParams, sCPNAME, diCommand, dlPlan);
        }
        else if(sCPNAME == "DATALOGBYTESID")
        {
            proc_DATALOGBYTESID(lstWrongParams, sCPNAME, diCommand, dlPlan);            
        }
        else if(sCPNAME == "DATALOGOPTION")
        {
            proc_DATALOGOPTION(lstWrongParams, sCPNAME, diCommand, dlPlan);
        }
        else
        {
            //parameter is unknown
            addToRCWrongParamsList(sCPNAME, 1, lstWrongParams);
            diCommand.skipDataItem();
        }
    }

    if(!bPlanName)
    {
        //the parameter is mandatory, but not given
        addToRCWrongParamsList("DATALOGPLANNAME", 1, lstWrongParams);
    }

    if(lstWrongParams.empty())
    {
        if(m_pCB->m_pfnIsRemote(m_pCB->m_pvCtx))
        {
            HCACK = onCmd_DEFINE_DATALOG_PLAN(dlPlan);
        }
        else
        {
            HCACK = HCACK_CAN_NOT_PERFORM_NOW;
        }
    }
    else
    {
        fillRCWrongParamsList(lstWrongParams, diRespond);
        HCACK = HCACK_WRONG_PARAM;
    }

    logOpEnd(g_szDEFINE_DATALOG_PLAN, HCACK, false);

    return HCACK;
}

unsigned char cgemSIMFrm::onCmd_DEFINE_DATALOG_PLAN(const TSEMDLPlan& dlPlan)
{
    eHCACK ret = HCACK_OK;

    if (m_pPS->getCurProcessState() == READY ||
        m_pPS->getCurProcessState() == PAUSED)
    {
        m_pDLPlans->add(dlPlan);        
    }
    else
    {
        ret = HCACK_CAN_NOT_PERFORM_NOW;
    }

    return ret;
}

unsigned char cgemSIMFrm::proc_START(const CDataItem& diCommand,
                                     CDataItem& diRespond)
{
    logOpStart(g_szSTART, false);

    unsigned char HCACK = HCACK_OTHER;

    TSEMDLPlan dlPlan;
    std::list<SECS_U4> lstSites;

    std::list<CDataItem> lstWrongParams;

    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    for (int i = 0; i < nParamCount; ++i)
    {
        std::string sCPNAME;
        processCP(diCommand, sCPNAME);

        if(sCPNAME == "SELECTEDSITELIST")
        {
            proc_SITELIST(lstWrongParams, sCPNAME, diCommand, lstSites);
            dlPlan.m_bSupplied = true;
        }
        else if(sCPNAME == "DATALOGPLANNAME")
        {
            proc_DATALOGPLANNAME(lstWrongParams, sCPNAME, diCommand, dlPlan);
            dlPlan.m_bSupplied = true;
        }
        else if(sCPNAME == "DATALOGDATASETS")
        {
            proc_DATALOGDATASETS(lstWrongParams, sCPNAME, diCommand, dlPlan);
            dlPlan.m_bSupplied = true;
        }
        else if(sCPNAME == "DATALOGBYTESTYPE")
        {
            proc_DATALOGBYTESTYPE(lstWrongParams, sCPNAME, diCommand, dlPlan);
            dlPlan.m_bSupplied = true;
        }
        else if(sCPNAME == "DATALOGBYTESID")
        {
            proc_DATALOGBYTESID(lstWrongParams, sCPNAME, diCommand, dlPlan);
            dlPlan.m_bSupplied = true;
        }
        else if(sCPNAME == "DATALOGOPTION")
        {
            proc_DATALOGOPTION(lstWrongParams, sCPNAME, diCommand, dlPlan);
            dlPlan.m_bSupplied = true;
        }
        else
        {
            //parameter is unknown
            addToRCWrongParamsList(sCPNAME, 1, lstWrongParams);
            diCommand.skipDataItem();
        }
    }

    if(lstWrongParams.empty())
    {
        if(m_pCB->m_pfnIsRemote(m_pCB->m_pvCtx))
        {
            HCACK = onCmd_START(dlPlan, lstSites);
        }
        else
        {
            HCACK = HCACK_CAN_NOT_PERFORM_NOW;
        }
    }
    else
    {
        fillRCWrongParamsList(lstWrongParams, diRespond);
        HCACK = HCACK_WRONG_PARAM;
    }

    logOpEnd(g_szSTART, HCACK, false);

    return HCACK;
}

unsigned char cgemSIMFrm::onCmd_START(const TSEMDLPlan& dlPlan, 
                                      const std::list<SECS_U4>& lstSites)
{
    eHCACK ret = HCACK_OTHER;

    if (m_pPS->getCurProcessState() == READY)
    {
        try
        {
            {
                MutexLock lock(m_mutSites);
                if(lstSites.empty())
                {
                    //use the same sites as PP-SELECT defines
                    m_lstStartSites.assign(m_lstPPSelectSites.begin(), 
                        m_lstPPSelectSites.end());
                }
                else
                {
                    //the TSEM standard defines that START command
                    //sites list parameter should be a subset of 
                    //list of sites that were enabled during PP-SELECT

                    //WARNING: the check below assumes that list of sites
                    //are already sorted
                    if(!std::includes(m_lstPPSelectSites.begin(),
                        m_lstPPSelectSites.end(),
                        lstSites.begin(),
                        lstSites.end()))
                    {
                        return HCACK_NO_OBJECT_EXIST;
                    }

                    //use sites defined by START
                    m_lstStartSites.assign(lstSites.begin(), lstSites.end());
                }
                }

            if(dlPlan.m_bSupplied)
            {
                if(dlPlan.m_sDLPlanName.empty())
                {
                    //add an unnamed datalog plan
                    m_pDLPlans->add(dlPlan);
                    m_pDLPlans->activate(dlPlan.m_sDLPlanName);
                }
                else
                {
                    //add an unnamed datalog plan
                    if(!m_pDLPlans->activate(dlPlan.m_sDLPlanName))
                    {
                        return HCACK_NO_OBJECT_EXIST;
                    }
                }
            }
            else
            {
                //use previously defined plan
            }

            if (m_pThStart)
            {
                delete m_pThStart;
                m_pThStart = NULL;	
            }
            m_pThStart = new Thread(thSTART, this);

            ret = HCACK_DEFERRED_RUN;
        }
        catch (SyncErr& sErr) 
        {
            std::string sErrDesc;
            format(sErrDesc, "Error creating thSTART thread: %s", sErr.what());
            m_pCB->m_pfnOnError(m_pCB->m_pvCtx, g_szFROM, sErrDesc.c_str());
        }
    }
    else if(m_pPS->getCurProcessState() == EXECUTING)
    {
        ret = HCACK_REJECT;
    }
    else
    {
        ret = HCACK_CAN_NOT_PERFORM_NOW;
    }

    return ret;
}

void* cgemSIMFrm::thSTART(void* pvParam)
{
    cgemSIMFrm* pThis = (cgemSIMFrm*)pvParam;
    assert(pThis);

    pThis->START();

    return NULL;
}

void cgemSIMFrm::START()
{
    try
    {
        logOpStatus(g_szSTART_BEGIN);
        switchPS(EXECUTING);

        if(waitForOpComplete(m_pCFG->m_iSTART_TIMEOUT) != WT_QUIT)
        {
            if(m_pCFG->m_bSTART_SUCCESS)
            {
                logOpStatus(g_szSTART_END);
                PerformTest();
            }
            else
            {
                logOpStatus(g_szSTART_FAILED);
                setAlarm("StartFail01");
            }
        }
    }
    catch (CGEMErr& gErr) 
    {
        m_pCB->m_pfnOnError(m_pCB->m_pvCtx, g_szFROM, gErr.what());
    }
}

void cgemSIMFrm::PerformTest()
{
    size_t nCurWafer = 0;
    size_t nCurTouch = 0;

    size_t nSitesNum = m_lstStartSites.size();
    size_t nWaferNum = m_pCFG->m_iWAFERS_PER_LOT;
    size_t nMode = m_pCFG->m_iTEST_MODE;
    size_t nDUTPerWafer = m_pCFG->m_iDUTS_PER_WAFER;

    if(m_pPS->canSwitchTo(EXECUTING))
    {
        switchPS(EXECUTING);
    }

    while(true)
    {
        if(nMode == cgemSIMCfg::AUTO_PROBER &&
           nCurTouch == 0 &&
           nCurWafer == 0)
        {
            //send lot start event 
            logOpStatus(g_szLOT_START);
        }

        if(nMode == cgemSIMCfg::AUTO_PROBER &&
           nCurTouch == 0)
        {
            //send wafer start event 
            logOpStatus(g_szWAFER_START);
        }

        PerformDUTsTest(nMode, nCurWafer, nCurTouch);
        Thread::sleep(10);

        if(!canContinueOp())
        {
            break;
        }

        nCurTouch += nSitesNum;

        if(nMode == cgemSIMCfg::AUTO_PROBER &&
           nCurTouch != 0 &&
           nCurTouch % nDUTPerWafer == 0)
        {
            //send wafer end 
            logOpStatus(g_szWAFER_END);

            //reset group counter
            nCurTouch = 0;

            //next wafer
            nCurWafer++;

            if (nCurWafer == nWaferNum)
            {
                //send lot end event 
                logOpStatus(g_szLOT_END);
            }
        }

        if(nMode == cgemSIMCfg::SINGLE)
        {
            break;
        }
        else if(nMode == cgemSIMCfg::AUTO_PROBER)
        {
            if(nCurWafer == nWaferNum)
            {
                break;
            }
        }
        else if(nMode == cgemSIMCfg::AUTO_HANDLER)
        {
            //continue until user stop or abort
        }
    }

    if(m_pPS->canSwitchTo(READY))
    {
        switchPS(READY);
    }
}

void cgemSIMFrm::PerformDUTsTest(size_t nMode, size_t nWaferNum, 
                                 size_t nTouchDown)
{
    {
        MutexLock lock(m_mutOp);
        m_bTesting = true;
    }

    int iUnitCounter = 0;
    std::list<SECS_U4>::iterator iter;
    wxString sMsg;
    bool bResult = false;

    srand((unsigned)time(NULL));

    MutexLock lockSite(m_mutSites);

    size_t nSitesNum = m_lstStartSites.size();
    for(iter = m_lstStartSites.begin(); 
        iter != m_lstStartSites.end();
        ++iter)
    {
        if (isCond(m_bQuit, m_mutQuit) || isCond(m_bAbort, m_mutOp))
        {
            break;
        }
        //perform single DUT testing
        if(m_pCFG->m_iDUT_TEST_TIME > 0)
        {
            Thread::sleep(m_pCFG->m_iDUT_TEST_TIME);
        }

        if (isCond(m_bQuit, m_mutQuit) || isCond(m_bAbort, m_mutOp))
        {
            break;
        }

        //determine result category
        if(m_pCFG->m_iTEST_RESULT == cgemSIMCfg::ALL_PASS)
        {
            bResult = true;
        }
        else if(m_pCFG->m_iTEST_RESULT == cgemSIMCfg::ALL_FAIL)
        {
            bResult = false;
        }
        else
        {
            bResult = rand() & 1;
        }

        TSEMBinData binData;

        binData.m_uiSiteID    = (*iter);
        binData.m_uiUnitID    = iUnitCounter;
        binData.m_uiHardBinID = bResult;
        binData.m_uiSoftBinID = bResult;
        binData.m_uiClassID   = bResult;
        binData.m_bPass       = bResult;

        updateBinData(binData);

        ++iUnitCounter;

        if(nMode == cgemSIMCfg::AUTO_PROBER)
        {
            sMsg.Printf("Wfr[%u] TchDwn[%u] DUT[%u] - %s", 
                nWaferNum, nTouchDown / nSitesNum,
                (*iter), bResult ? "PASS" : "FAIL");
        }
        else if(nMode == cgemSIMCfg::AUTO_HANDLER)
        {
            sMsg.Printf("TchDwn[%u] DUT[%u] - %s", 
                nTouchDown / nSitesNum,
                (*iter), bResult ? "PASS" : "FAIL");
        }
        else
        {
            sMsg.Printf("DUT[%u] - %s", (*iter), 
                bResult ? "PASS" : "FAIL");
        }
        
        logInfo(sMsg.c_str());

        logOpStatus(g_szDUT_RESULT);
    }
    {
        MutexLock lock(m_mutOp);
        m_bTesting = false;
    }
}

void cgemSIMFrm::proc_DATALOGDATASETS(std::list<CDataItem>& lstWrongParams,
                                 const std::string& sCPNAME, 
                                 const CDataItem& diCommand, 
                                 TSEMDLPlan& dlPlan)
{
    if(diCommand.GetNextDataType() == SEMI_L)
    {
        SECS_COUNT nDSCount = diCommand.GetNextValue(SEMI_L);
        if(!nDSCount)
        {
            //format is incorrect
            addToRCWrongParamsList(sCPNAME, 3, lstWrongParams);
        }
        else
        {
            char szTempDSName[MAX_DSNAME_STR + 1];
            for (int j = 0; j < nDSCount; ++j)
            {
                SECS_COUNT nCount = diCommand.GetNextValue(SEMI_L);
                TSEMDLDataSet dlDataSet;

                if(diCommand.GetNextCount() > MAX_DSNAME_STR)
                {
                    //format is incorrect
                    addToRCWrongParamsList(sCPNAME, 3, lstWrongParams);
                }
                else
                {
                    nCount = diCommand.GetNextValue(SEMI_A, szTempDSName);
                    szTempDSName[nCount] = '\0';

                    //we need to map the received Data Set name to the 
                    //real file system dataset name

                    m_pCB->m_pfnMapDStoFile(m_pCB->m_pvCtx,
                        szTempDSName, &dlDataSet.m_sDataSet);

                    SECS_U4 nSiteID;

                    SECS_COUNT nSites = diCommand.GetNextValue(SEMI_L);
                    for (int k = 0; k < nSites; ++k)
                    {
                        nSiteID = 0;

                        diCommand.GetNextValue(SEMI_U4, &nSiteID); 
                        dlDataSet.m_lstSites.push_back(nSiteID);
                    }
                    dlPlan.m_lstDLDataSet.push_back(dlDataSet);
                }
            }
        }
    }
    else
    {
        //type is incorrect
        addToRCWrongParamsList(sCPNAME, 3, lstWrongParams);
        diCommand.skipDataItem();
    }
}

void cgemSIMFrm::proc_DATALOGPLANNAME(std::list<CDataItem>& lstWrongParams,
                                 const std::string& sCPNAME, 
                                 const CDataItem& diCommand, 
                                 TSEMDLPlan& dlPlan)
{
    if(diCommand.GetNextDataType() == SEMI_A)
    {
        readSEMI_A(diCommand, dlPlan.m_sDLPlanName);

        if(dlPlan.m_sDLPlanName.length() > 80)
        {
            //format is incorrect
            addToRCWrongParamsList(sCPNAME, 3, lstWrongParams);
        }    
    }
    else
    {
        //type is incorrect
        addToRCWrongParamsList(sCPNAME, 3, lstWrongParams);
        diCommand.skipDataItem();
    }
}

void cgemSIMFrm::proc_DATALOGBYTESTYPE(std::list<CDataItem>& lstWrongParams,
                                  const std::string& sCPNAME, 
                                  const CDataItem& diCommand, 
                                  TSEMDLPlan& dlPlan)
{
    if(diCommand.GetNextDataType() == SEMI_L)
    {
        SECS_COUNT nBTCount = diCommand.GetNextValue(SEMI_L);
        if(!nBTCount)
        {
            //format is incorrect
            addToRCWrongParamsList(sCPNAME, 3, lstWrongParams);
        }
        else
        {
            for (int j = 0; j < nBTCount; ++j)
            {
                diCommand.GetNextValue(SEMI_L);
                TSEMDLBytesType dlBytesType;

                diCommand.GetNextValue(SEMI_U4, &dlBytesType.m_uiTestType);
                diCommand.GetNextValue(SEMI_U4, &dlBytesType.m_uiTestStatus);
                diCommand.GetNextValue(SEMI_U4, &dlBytesType.m_uiReportID);

                dlPlan.m_lstDLBytesType.push_back(dlBytesType);
            }
        }
    }
    else
    {
        //type is incorrect
        addToRCWrongParamsList(sCPNAME, 3, lstWrongParams);
        diCommand.skipDataItem();
    }
}

void cgemSIMFrm::proc_DATALOGBYTESID(std::list<CDataItem>& lstWrongParams,
                                const std::string& sCPNAME, 
                                const CDataItem& diCommand, 
                                TSEMDLPlan& dlPlan)
{
    if(diCommand.GetNextDataType() == SEMI_L)
    {
        SECS_COUNT nBICount = diCommand.GetNextValue(SEMI_L);
        if(!nBICount)
        {
            //format is incorrect
            addToRCWrongParamsList(sCPNAME, 3, lstWrongParams);
        }
        else
        {
            for (int j = 0; j < nBICount; ++j)
            {
                diCommand.GetNextValue(SEMI_L);
                TSEMDLBytesID dlBytesID;

                diCommand.GetNextValue(SEMI_U4, &dlBytesID.m_uiTestID);
                diCommand.GetNextValue(SEMI_U4, &dlBytesID.m_uiTestStatus);
                diCommand.GetNextValue(SEMI_U4, &dlBytesID.m_uiReportID);

                dlPlan.m_lstDLBytesID.push_back(dlBytesID);
            }
        }
    }
    else
    {
        //type is incorrect
        addToRCWrongParamsList(sCPNAME, 3, lstWrongParams);
        diCommand.skipDataItem();
    }
}

void cgemSIMFrm::proc_DATALOGOPTION(std::list<CDataItem>& lstWrongParams,
                               const std::string& sCPNAME, 
                               const CDataItem& diCommand, 
                               TSEMDLPlan& dlPlan)
{
    if(diCommand.GetNextDataType() == SEMI_U4)
    {
        SECS_U4 nDLOption = 0;
        diCommand.GetNextValue(SEMI_U4, &nDLOption);

        if(nDLOption < 0 || nDLOption > 3)
        {
            //value is incorrect
            addToRCWrongParamsList(sCPNAME, 2, lstWrongParams);
        }
        else
        {
            dlPlan.m_DLOption = static_cast<eTSEMDLOption>(nDLOption);
        }
    }
    else
    {
        //type is incorrect
        addToRCWrongParamsList(sCPNAME, 3, lstWrongParams);
        diCommand.skipDataItem();
    }
}

void cgemSIMFrm::proc_SITELIST(std::list<CDataItem>& lstWrongParams, 
    const std::string& sCPNAME, const CDataItem& diCommand, 
    std::list<SECS_U4>& lstSites)
{
    if(diCommand.GetNextDataType() == SEMI_L)
    {
        SECS_COUNT nCount = diCommand.GetNextValue(SEMI_L);
        for (SECS_COUNT i = 0; i < nCount; ++i)
        {
            SECS_U4 nSite = 0;
            diCommand.GetNextValue(SEMI_U4, &nSite);
            lstSites.push_back(nSite);
        }
        lstSites.sort();
    }
    else
    {
        //type is incorrect
        addToRCWrongParamsList(sCPNAME, 3, lstWrongParams);
        diCommand.skipDataItem();
    }
}

bool cgemSIMFrm::isSiteListValid(const std::list<SECS_U4>& lstSites) const
{
    bool bRet = false;

    if(!m_lstDefaultSites.empty())
    {
        if(std::includes(m_lstDefaultSites.begin(),
            m_lstDefaultSites.end(),
            lstSites.begin(),
            lstSites.end()))
        {
            bRet = true;;
        }
    }
    return bRet;
}

int cgemSIMFrm::waitForOpComplete(unsigned int uiTimeout)
{
    m_semQuit.lock();

    MutexLock lock(m_mutQuit);
    if(!m_bQuit)
    {
        if(m_evtQuit.wait(m_mutQuit, uiTimeout))
        {
            if(m_bQuit)
            {
                m_semQuit.unlock();
                return WT_QUIT;
            }
            else
            {
                m_semQuit.unlock();
                return WT_OK;
            }
        }
    }
    m_semQuit.unlock();

    return WT_TIMEOUT;
}

bool cgemSIMFrm::canContinueOp()
{
    if(isCond(m_bStop,  m_mutOp) ||
       isCond(m_bAbort, m_mutOp) ||
       isCond(m_bQuit,  m_mutQuit))
    {
        return false;
    }

    if(isCond(m_bPause, m_mutOp))
    {
        while(true)
        {
            if(!isCond(m_bPause, m_mutOp))
            {
                return true;
            }

            if(isCond(m_bStop,  m_mutOp) ||
               isCond(m_bAbort, m_mutOp) ||
               isCond(m_bQuit,  m_mutQuit))
            {
                return false;
            }
            Thread::sleep(10);
        }
    }

    return true;
}

bool cgemSIMFrm::canContinueSTOP()
{
    if(isCond(m_bAbort, m_mutOp) ||
       isCond(m_bQuit,  m_mutQuit))
    {
        return false;
    }

    if(isCond(m_bTesting, m_mutOp))
    {
        while(true)
        {
            if(!isCond(m_bTesting, m_mutOp) &&
               !isCond(m_bAbort, m_mutOp))
            {
                return true;
            }

            if(isCond(m_bAbort, m_mutOp) ||
               isCond(m_bQuit,  m_mutQuit))
            {
                return false;
            }
            Thread::sleep(10);
        }
    }

    return true;
}

bool cgemSIMFrm::canContinuePPSELECT()
{
    if(isCond(m_bStop,  m_mutOp) ||
       isCond(m_bAbort, m_mutOp) ||
       isCond(m_bQuit,  m_mutQuit))
    {
        return false;
    }

    if(isCond(m_bPause, m_mutOp))
    {
        while(true)
        {
            if(!isCond(m_bPause, m_mutOp) &&
               !isCond(m_bStop,  m_mutOp) &&
               !isCond(m_bAbort, m_mutOp))
            {
                return true;
            }

            if(isCond(m_bStop,  m_mutOp) ||
               isCond(m_bAbort, m_mutOp) ||
               isCond(m_bQuit,  m_mutQuit))
            {
                return false;
            }
            Thread::sleep(10);
        }
    }

    return true;
}

bool cgemSIMFrm::canContinuePAUSE()
{
    if(isCond(m_bStop,  m_mutOp) ||
       isCond(m_bAbort, m_mutOp) ||
       isCond(m_bQuit,  m_mutQuit))
    {
        return false;
    }

    if(isCond(m_bTesting, m_mutOp))
    {
        while(true)
        {
            if(!isCond(m_bTesting, m_mutOp) &&
               !isCond(m_bStop, m_mutOp) &&
               !isCond(m_bAbort, m_mutOp))
            {
                return true;
            }

            if(isCond(m_bStop,  m_mutOp) ||
               isCond(m_bAbort, m_mutOp) ||
               isCond(m_bQuit,  m_mutQuit))
            {
                return false;
            }
            Thread::sleep(10);
        }
    }

    return true;
}

bool cgemSIMFrm::canContinueRESUME()
{
    if(isCond(m_bStop,  m_mutOp) ||
        isCond(m_bAbort, m_mutOp) ||
        isCond(m_bQuit,  m_mutQuit))
    {
        return false;
    }
 
    return true;
}

void cgemSIMFrm::updateBinData(const TSEMBinData& binData)
{
    CDataItem diSiteID;
    CDataItem diUnitID;
    CDataItem diHardBinID;
    CDataItem diSoftBinID;
    CDataItem diClassID;

    diSiteID.SetFirstValue(SEMI_U4, &binData.m_uiSiteID, 1);
    diUnitID.SetFirstValue(SEMI_U4, &binData.m_uiUnitID, 1);
    diHardBinID.SetFirstValue(SEMI_U4, &binData.m_uiHardBinID, 1);
    diSoftBinID.SetFirstValue(SEMI_U4, &binData.m_uiSoftBinID, 1);
    diClassID.SetFirstValue(SEMI_U4, &binData.m_uiClassID, 1);

    try
    {
        m_pCB->m_pfnSetVarValueDyn(m_pCB->m_pvCtx, "TsemSiteID", &diSiteID);
        m_pCB->m_pfnSetVarValueDyn(m_pCB->m_pvCtx, "TsemUnitID", &diUnitID);
        m_pCB->m_pfnSetVarValueDyn(m_pCB->m_pvCtx, "TsemHardBinID", &diHardBinID);
        m_pCB->m_pfnSetVarValueDyn(m_pCB->m_pvCtx, "TsemSoftBinID", &diSoftBinID);
        m_pCB->m_pfnSetVarValueDyn(m_pCB->m_pvCtx, "TsemClassID", &diClassID);
    }
    catch(CGEMErr& gErr)
    {
        logErrr(gErr.what());
    }
}

void cgemSIMFrm::setAlarm(const char* pszAlarmName)
{
    assert(pszAlarmName != NULL);

    wxCommandEvent event(wxEVT_SIM_ALARM_SET);
    event.SetString(pszAlarmName);
    AddPendingEvent(event);
}

void cgemSIMFrm::switchPS(eTSEMState newState)
{
    if(m_pPS->canSwitchTo(newState))
    {
        switchPSBefore(newState);
        if(m_pPS->switchTo(newState))
        {
            switchPSAfter(newState);
        }
        else
        {
            wxString sMsg;
            sMsg.Printf("Unable to switch from '%s' to '%s'",
                TSEMProcessState::getProcessStateDesc(m_pPS->getCurProcessState()),
                TSEMProcessState::getProcessStateDesc(newState));
            logErrr(sMsg.c_str());
        }
    }
    else
    {
        wxString sMsg;
        sMsg.Printf("Unable to switch from '%s' to '%s'",
            TSEMProcessState::getProcessStateDesc(m_pPS->getCurProcessState()),
            TSEMProcessState::getProcessStateDesc(newState));
        logErrr(sMsg.c_str());
    }
}

void cgemSIMFrm::switchPSBefore(eTSEMState newState)
{
    wxString sMsg;
    sMsg.Printf("'%s' -> '%s'",
        TSEMProcessState::getProcessStateDesc(m_pPS->getCurProcessState()),
        TSEMProcessState::getProcessStateDesc(newState));
    updateStatus(sMsg.c_str());

    //before process state change
    switch (newState)
    {
        case POWER_OFF:
        {

        }
        break;
        
        case GEM_READY:
        {
            //reset DatalogPlan variable
            m_pCB->m_pfnSetVarValue(m_pCB->m_pvCtx, 
                "TsemDatalogPlanName", "NONE", 4);
        }
        break;

        case INIT:
        {

        }
        break;

        case INIT_WITH_ALARMS:
        {

        }
        break;

        case IDLE:
        {
            //reset DatalogPlan variable
            m_pCB->m_pfnSetVarValue(m_pCB->m_pvCtx,
                "TsemDatalogPlanName", "NONE", 4);

            //reset PP vars
            m_sPPID.clear();

            m_pCB->m_pfnSetVarValue(m_pCB->m_pvCtx,
                "GemPPExecName", NULL, 0);
            m_pCB->m_pfnSetVarValue(m_pCB->m_pvCtx,
                "TsemPPExecVersion", NULL, 0);
            m_pCB->m_pfnSetVarValue(m_pCB->m_pvCtx,
                "TsemProcessProgramID", NULL, 0);

            //cleanup Datalog Plan structures
            //according to SEMI E122-0703:
            //15.4 Named datalog plans defined in
            //     this manner are undefined when the tester leaves the
            //     PROCESSING ACTIVE state. There must be one
            //     predefined datalog plan called "NONE" that will
            //     disable all datalog reports.
            m_pDLPlans->removeAll();

            //define and activate the "NONE" plan which
            //disables all datalog reporting.
            TSEMDLPlan dlPlan;
            dlPlan.m_sDLPlanName = "NONE";

            m_pDLPlans->add(dlPlan);
            m_pDLPlans->activate(dlPlan.m_sDLPlanName);

            {
                MutexLock lock(m_mutSites);
                //sites configuration:
                m_lstPPSelectSites.clear();
                m_lstStartSites.clear();

                //initialize default sites list
                m_lstDefaultSites.clear();
                for (int i = 0; i < m_pCFG->m_iSITES_NUMBER; ++i)
                {
                    m_lstDefaultSites.push_back(i);
                }
            }
            
            {
                MutexLock lock(m_mutOp);
                m_bStop = false;
                m_bAbort = false;
                m_bPause = false;
            }
        }
        break;

        case IDLE_WITH_ALARMS:
        {

        }
        break;

        case SETTING_UP:
        {
            
        }
        break;

        case READY:
        {
            
        }
        break;

        case EXECUTING:
        {
            
        }
        break;

        case PAUSING:
        {

        }
        break;

        case PAUSED:
        {
            
        }
        break;

        case CHECKING:
        {

        }
        break;

        case ALARM_PAUSED:
        {
            
        }
        break;

        case ABORTING:
        {
            
        }
        break;

        case STOPPING:
        {
            
        }
        break;

        default:
        break;
    }
}

void cgemSIMFrm::switchPSAfter(eTSEMState newState)
{
    updateStatus(NULL);

    //before process state change
    switch (newState)
    {
    case POWER_OFF:
        {

        }
        break;

    case GEM_READY:
        {
            
        }
        break;

    case INIT:
        {

        }
        break;

    case INIT_WITH_ALARMS:
        {
            m_pCB->m_pfnARAMSChange(m_pCB->m_pvCtx, UDT, true);
        }
        break;

    case IDLE:
        {
            m_pCB->m_pfnARAMSChange(m_pCB->m_pvCtx, SBY_WAIT_PP_LOAD, false);
        }
        break;

    case IDLE_WITH_ALARMS:
        {
            m_pCB->m_pfnARAMSChange(m_pCB->m_pvCtx, UDT, true);
        }
        break;

    case SETTING_UP:
        {
            m_pCB->m_pfnARAMSChange(m_pCB->m_pvCtx, PRD_LOADING, false);
        }
        break;

    case READY:
        {
            m_pCB->m_pfnARAMSChange(m_pCB->m_pvCtx, SBY_WAIT_TESTING, false);
        }
        break;

    case EXECUTING:
        {
            m_pCB->m_pfnARAMSChange(m_pCB->m_pvCtx, PRD_TESTING, false);
        }
        break;

    case PAUSING:
        {

        }
        break;

    case PAUSED:
        {
            m_pCB->m_pfnARAMSChange(m_pCB->m_pvCtx, SBY_WAIT_RESUME, false);
        }
        break;

    case CHECKING:
        {

        }
        break;

    case ALARM_PAUSED:
        {
            m_pCB->m_pfnARAMSChange(m_pCB->m_pvCtx, UDT, true);
        }
        break;

    case ABORTING:
        {
            m_pCB->m_pfnARAMSChange(m_pCB->m_pvCtx, PRD_CLEANUP, false);
        }
        break;

    case STOPPING:
        {
            m_pCB->m_pfnARAMSChange(m_pCB->m_pvCtx, PRD_CLEANUP, false);
        }
        break;

    default:
        break;
    }
}

bool cgemSIMFrm::getARAMSCode(const char* pszRequestedCode, char* pszEqCode)
{
    bool bRet = true;

    eTSEMState curPS = m_pPS->getCurProcessState();

    strcpy(pszEqCode, pszRequestedCode);
    if(strcmp(pszRequestedCode, "0000") == 0)
    {
        if(curPS == EXECUTING ||
            curPS == SETTING_UP ||
            curPS == STOPPING ||
            curPS == ABORTING)            
        {
            //default PRD
            strcpy(pszEqCode, "1000");
        }
        else if(curPS != INIT_WITH_ALARMS &&
            curPS != IDLE_WITH_ALARMS &&
            curPS != ALARM_PAUSED)
        {
            //default SBY
            strcpy(pszEqCode, "2000");
        }
    } 
    else if(pszRequestedCode[0] == '1' || pszRequestedCode[0] == '2')
    {
        if(curPS == INIT_WITH_ALARMS ||
            curPS == IDLE_WITH_ALARMS ||
            curPS == ALARM_PAUSED)
        {
            strcpy(pszEqCode, "0000");
            bRet = false;
        }
        else
        {
            if(pszRequestedCode[0] == '1')
            {
                //16.4.3 At Transition 2, the equipment determines the
                //new state as either PRODUCTIVE or STANDBY,
                //based on its internal condition at the time. It is
                //prohibited from transitioning to PRODUCTIVE unless
                //its productive criteria have been met and it is busy
                //performing its intended function.
                if(curPS != EXECUTING &&
                    curPS != SETTING_UP &&
                    curPS != STOPPING &&
                    curPS != ABORTING)
                {
                    strcpy(pszEqCode, "0000");
                    bRet = false;
                }
            }
        }
    }
    return bRet;
}

wxSizer* cgemSIMFrm::InitView(wxWindow* parent, bool bFit, bool bSetSizer)
{
    wxBoxSizer* item0 = new wxBoxSizer(wxVERTICAL);

    wxFlexGridSizer* item1 = new wxFlexGridSizer(1, 0, 0);
    item1->AddGrowableCol(0);
    item1->AddGrowableRow(0);
    item1->AddGrowableRow(1);

    wxStaticBox* item3 = new wxStaticBox(parent, -1, 
        wxT("TSEM Process State"));

    wxStaticBoxSizer* item2 = new wxStaticBoxSizer(item3, wxVERTICAL);

    wxFlexGridSizer* item4 = new wxFlexGridSizer(1, 0, 0);
    item4->AddGrowableCol(0);

    m_statStatus = new wxStaticText(parent, ID_TEXT_STATUS, 
        wxT("N/A"), wxDefaultPosition, wxDefaultSize, 0);

    m_statStatus->SetName(wxT("m_statStatus"));
    item4->Add(m_statStatus, 0, 
        wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxBOTTOM, 5);

    item2->Add(item4, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5);

    item1->Add(item2, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticBox* item7 = new wxStaticBox(parent, -1, 
        wxT("Control panel"));

    wxStaticBoxSizer* item6 = new wxStaticBoxSizer(item7, wxVERTICAL);

    wxFlexGridSizer* item8 = new wxFlexGridSizer(5, 0, 0);

    m_btnStartExec = new wxButton(parent, ID_BUTTON_START_EXEC, 
        wxT("START EXEC"), wxDefaultPosition, wxDefaultSize, 0);

    m_btnStartExec->SetName(wxT("m_btnStartExec"));
    item8->Add(m_btnStartExec, 0, wxALIGN_CENTER|wxALL, 5);

    m_btnStopExec = new wxButton(parent, ID_BUTTON_STOP_EXEC, 
        wxT("STOP EXEC"), wxDefaultPosition, wxDefaultSize, 0);

    m_btnStopExec->SetName(wxT("m_btnStopExec"));
    item8->Add(m_btnStopExec, 0, wxALIGN_CENTER|wxRIGHT|wxTOP|wxBOTTOM, 5);

    item6->Add(item8, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5);

    wxFlexGridSizer* item11 = new wxFlexGridSizer(3, 0, 0);
    item11->AddGrowableCol(1);

    wxStaticText* item12 = new wxStaticText(parent, ID_TEXT, 
        wxT("Proc. Prog.:"), wxDefaultPosition, wxDefaultSize, 0);

    item11->Add(item12, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxString* strs13 = (wxString*) NULL;
    m_cboPPID = new wxChoice(parent, ID_CHOICE_PPID, 
        wxDefaultPosition, wxDefaultSize, 0, strs13, 0);

    m_cboPPID->SetName(wxT("m_cboPPID"));
    item11->Add(m_cboPPID, 0, 
        wxGROW|wxALIGN_CENTER_HORIZONTAL|wxRIGHT|wxTOP|wxBOTTOM, 5);

    m_btnLoadProg = new wxButton(parent, ID_BUTTON_LOAD_PROG, 
        wxT("PP-SELECT"), wxDefaultPosition, wxDefaultSize, 0);

    m_btnLoadProg->SetName(wxT("m_btnLoadProg"));
    item11->Add(m_btnLoadProg, 0, wxALIGN_CENTER|wxRIGHT|wxTOP|wxBOTTOM, 5);

    item6->Add(item11, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5);

    wxFlexGridSizer* item15 = new wxFlexGridSizer(5, 0, 0);

    m_btnStart = new wxButton(parent, ID_BUTTON_START, 
        wxT("START"), wxDefaultPosition, wxDefaultSize, 0);

    m_btnStart->SetName(wxT("m_btnStart"));
    item15->Add(m_btnStart, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_btnStop = new wxButton(parent, ID_BUTTON_STOP, 
        wxT("STOP"), wxDefaultPosition, wxDefaultSize, 0);

    m_btnStop->SetName(wxT("m_btnStop"));
    item15->Add(m_btnStop, 0, 
        wxGROW|wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, 5);

    m_btnAbort = new wxButton(parent, ID_BUTTON_ABORT, 
        wxT("ABORT"), wxDefaultPosition, wxDefaultSize, 0);

    m_btnAbort->SetName(wxT("m_btnAbort"));
    item15->Add(m_btnAbort, 0, wxALIGN_CENTER|wxRIGHT|wxTOP|wxBOTTOM, 5);

    m_btnPause = new wxButton(parent, ID_BUTTON_PAUSE, 
        wxT("PAUSE"), wxDefaultPosition, wxDefaultSize, 0);

    m_btnPause->SetName(wxT("m_btnPause"));
    item15->Add(m_btnPause, 0, 
        wxGROW|wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, 5);

    m_btnResume = new wxButton(parent, ID_BUTTON_RESUME, 
        wxT("RESUME"), wxDefaultPosition, wxDefaultSize, 0);

    m_btnResume->SetName(wxT("m_btnResume"));
    item15->Add(m_btnResume, 0, 
        wxGROW|wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, 5);

    item6->Add(item15, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5);

    item1->Add(item6, 0, 
        wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxBOTTOM, 5);

    wxStaticBox* item22 = new wxStaticBox(parent, -1, wxT("Set Alarms"));
    wxStaticBoxSizer* item21 = new wxStaticBoxSizer(item22, wxVERTICAL);

    wxFlexGridSizer* item23 = new wxFlexGridSizer(3, 0, 0);
    item23->AddGrowableCol(1);

    wxStaticText* item24 = new wxStaticText(parent, ID_TEXT, 
        wxT("Alarm name:"), wxDefaultPosition, wxDefaultSize, 0);

    item23->Add(item24, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxString* strs25 = (wxString*) NULL;
    m_cboAlarms = new wxChoice(parent, ID_CHOICE_ALARMS, 
        wxDefaultPosition, wxDefaultSize, 0, strs25, 0);

    m_cboAlarms->SetName(wxT("m_cboAlarms"));
    item23->Add(m_cboAlarms, 0, wxGROW|wxRIGHT|wxTOP|wxBOTTOM, 5);

    m_btnAlarmClear = new wxButton(parent, ID_BUTTON_ALARM_CLEAR, 
        wxT("Clear"), wxDefaultPosition, wxDefaultSize, 0);

    m_btnAlarmClear->SetName(wxT("m_btnAlarmClear"));
    item23->Add(m_btnAlarmClear, 0, wxALIGN_CENTER|wxRIGHT|wxTOP|wxBOTTOM, 5);

    item21->Add(item23, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5);

    item1->Add(item21, 0, 
        wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxBOTTOM, 5);

    wxStaticBox* item28 = new wxStaticBox(parent, -1, wxT("Shared variables"));
    wxStaticBoxSizer* item27 = new wxStaticBoxSizer(item28, wxVERTICAL);

    wxFlexGridSizer* item29 = new wxFlexGridSizer(3, 0, 0);
    item29->AddGrowableCol(1);

    wxStaticText* item30 = new wxStaticText(parent, ID_TEXT, 
        wxT("Operator ID:"), wxDefaultPosition, wxDefaultSize, 0);

    item29->Add(item30, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtOperatorID = new wxTextCtrl(parent, ID_TEXTCTRL_OPERATOR_ID, 
        wxT(""), wxDefaultPosition, wxDefaultSize, 0);

    m_txtOperatorID->SetName(wxT("m_txtOperatorID"));
    item29->Add(m_txtOperatorID, 0, 
        wxGROW|wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, 5);

    m_btnSetOperatorID = new wxButton(parent, ID_BUTTON_SET_OPERATOR_ID, 
        wxT("Set"), wxDefaultPosition, wxDefaultSize, 0);

    m_btnSetOperatorID->SetName(wxT("m_btnSetOperatorID"));
    item29->Add(m_btnSetOperatorID, 0, 
        wxALIGN_CENTER|wxRIGHT|wxTOP|wxBOTTOM, 5);

    wxStaticText* item33 = new wxStaticText(parent, ID_TEXT, 
        wxT("Lot ID:"), wxDefaultPosition, wxDefaultSize, 0);

    item29->Add(item33, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_txtLotID = new wxTextCtrl(parent, ID_TEXTCTRL_LOT_ID, 
        wxT(""), wxDefaultPosition, wxDefaultSize, 0);

    m_txtLotID->SetName(wxT("m_txtLotID"));
    item29->Add(m_txtLotID, 0, 
        wxGROW|wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, 5);

    m_btnSetLotID = new wxButton(parent, ID_BUTTON_SET_LOT_ID, 
        wxT("Set"), wxDefaultPosition, wxDefaultSize, 0);

    m_btnSetLotID->SetName(wxT("m_btnSetLotID"));
    item29->Add(m_btnSetLotID, 0, wxALIGN_CENTER|wxRIGHT|wxTOP|wxBOTTOM, 5);

    item27->Add(item29, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5);

    item1->Add(item27, 0, 
        wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxBOTTOM, 5);

    wxStaticBox* item37 = new wxStaticBox(parent, -1, wxT("Activity log"));
    wxStaticBoxSizer* item36 = new wxStaticBoxSizer(item37, wxVERTICAL);

    wxFlexGridSizer* item38 = new wxFlexGridSizer(1, 0, 0);
    item38->AddGrowableCol(0);
    item38->AddGrowableRow(0);

    wxBoxSizer* item39 = new wxBoxSizer(wxVERTICAL);

    m_btnClearLog = new wxButton(parent, ID_BUTTON_CLEAR_LOG, 
        wxT("Clear log"), wxDefaultPosition, wxDefaultSize, 0);

    m_btnClearLog->SetName(wxT("m_btnClearLog"));
    item39->Add(m_btnClearLog, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item38->Add(item39, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5);

    m_lstLog = new wxListCtrl(parent, ID_LISTCTRL_LOG, 
        wxDefaultPosition, wxSize(-1,124), 
        wxLC_REPORT|wxLC_SINGLE_SEL|wxSUNKEN_BORDER);

    m_lstLog->SetName(wxT("m_lstLog"));
    item38->Add(m_lstLog, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item36->Add(item38, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5);

    item1->Add(item36, 0, 
        wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxBOTTOM, 5);

    item0->Add(item1, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    if (bSetSizer)
    {
        parent->SetSizer(item0);
        if (bFit)
        {
            item0->SetSizeHints(parent);
        }
    }

    return item0;
}
