#include "wxprec.h"
#include <wx/listctrl.h>
#include <wx/file.h>
#include <wx/filename.h>
#include "cgemD10Frm.h"
#include "libcgemIF.h"
#include "cgemD10Cfg.h"
#include "cgemD10OptDlg.h"
#include "SECSHelper.h"
#include "cgemD10PP.h"

#include <signal.h>

// the application icon
#if defined(__WXGTK__) || defined(__WXMOTIF__)
    #include "res/cgemGUI.xpm"
#endif

namespace
{
    const char g_szFROM[]   = "cgemD10";
    const int iMAX_STR      = 256;
    
    // IDs for timers
    enum 
    {
        TIMER_LOG = 500
    };

    // menu items
    enum
    {
        mnuFILE_OPTIONS = 100,
    };
}

using namespace cgem;
using namespace amcl::mt;

using namespace CSC::Remote;
using namespace CSC::Datalog;

cgemD10Frm* cgemD10Frm::m_instance = NULL;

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

DEFINE_EVENT_TYPE(wxEVT_D10_UPDATE_STATUS)
DEFINE_EVENT_TYPE(wxEVT_D10_LOG_INFO)
DEFINE_EVENT_TYPE(wxEVT_D10_LOG_WARN)
DEFINE_EVENT_TYPE(wxEVT_D10_LOG_ERRR)
DEFINE_EVENT_TYPE(wxEVT_D10_UPDATE_PPID_LIST)
DEFINE_EVENT_TYPE(wxEVT_D10_HOST_SET_EC)
DEFINE_EVENT_TYPE(wxEVT_D10_ALARM_SET)
DEFINE_EVENT_TYPE(wxEVT_D10_EVENT_SET)

DEFINE_EVENT_TYPE(wxEVT_D10_RUN_STATUS)
DEFINE_EVENT_TYPE(wxEVT_D10_DEVICE_START)
DEFINE_EVENT_TYPE(wxEVT_D10_DEVICE_END)
DEFINE_EVENT_TYPE(wxEVT_D10_END_OF_TEST)

IMPLEMENT_CLASS(cgemD10Frm, wxFrame)
BEGIN_EVENT_TABLE(cgemD10Frm, wxFrame)
    EVT_MENU(mnuFILE_OPTIONS, cgemD10Frm::onOptions)
    EVT_CLOSE(cgemD10Frm::onCloseWindow)
    EVT_TIMER(TIMER_LOG, cgemD10Frm::onTimerLog)

    EVT_BUTTON(ID_BUTTON_START_EXEC, cgemD10Frm::onButtonSTART_EXEC)
    EVT_UPDATE_UI(ID_BUTTON_START_EXEC, cgemD10Frm::onButtonSTART_EXEC_UPDATE)
    
    EVT_BUTTON(ID_BUTTON_STOP_EXEC, cgemD10Frm::onButtonSTOP_EXEC)
    EVT_UPDATE_UI(ID_BUTTON_STOP_EXEC, cgemD10Frm::onButtonSTOP_EXEC_UPDATE)
    
    EVT_BUTTON(ID_BUTTON_LOAD_PROG, cgemD10Frm::onButtonPP_SELECT)
    EVT_UPDATE_UI(ID_BUTTON_LOAD_PROG, cgemD10Frm::onButtonPP_SELECT_UPDATE)
    
    EVT_UPDATE_UI(ID_CHOICE_PPID, cgemD10Frm::onChoicePPID_UPDATE)
    
    EVT_BUTTON(ID_BUTTON_STOP, cgemD10Frm::onButtonSTOP)
    EVT_UPDATE_UI(ID_BUTTON_STOP, cgemD10Frm::onButtonSTOP_UPDATE)
    
    EVT_BUTTON(ID_BUTTON_ABORT, cgemD10Frm::onButtonABORT)
    EVT_UPDATE_UI(ID_BUTTON_ABORT, cgemD10Frm::onButtonABORT_UPDATE)
    
    EVT_BUTTON(ID_BUTTON_START, cgemD10Frm::onButtonSTART)
    EVT_UPDATE_UI(ID_BUTTON_START, cgemD10Frm::onButtonSTART_UPDATE)
    
    EVT_BUTTON(ID_BUTTON_PAUSE, cgemD10Frm::onButtonPAUSE)
    EVT_UPDATE_UI(ID_BUTTON_PAUSE, cgemD10Frm::onButtonPAUSE_UPDATE)
    
    EVT_BUTTON(ID_BUTTON_RESUME, cgemD10Frm::onButtonRESUME)
    EVT_UPDATE_UI(ID_BUTTON_RESUME, cgemD10Frm::onButtonRESUME_UPDATE)
    
    EVT_BUTTON(ID_BUTTON_ALARM_CLEAR, cgemD10Frm::onButtonAlarmClear)

    EVT_BUTTON(ID_BUTTON_SET_OPERATOR_ID, cgemD10Frm::onButtonSetOperID)
    //EVT_BUTTON(ID_BUTTON_SET_LOT_ID, cgemD10Frm::onButtonSetLotID)
    EVT_BUTTON(ID_BUTTON_CLEAR_LOG, cgemD10Frm::onButtonClearLog)

    EVT_COMMAND(-1, wxEVT_D10_UPDATE_STATUS, cgemD10Frm::onUpdateStatus)
    EVT_COMMAND(-1, wxEVT_D10_LOG_INFO, cgemD10Frm::onLogInfo)
    EVT_COMMAND(-1, wxEVT_D10_LOG_WARN, cgemD10Frm::onLogWarn)
    EVT_COMMAND(-1, wxEVT_D10_LOG_ERRR, cgemD10Frm::onLogErrr)
    EVT_COMMAND(-1, wxEVT_D10_UPDATE_PPID_LIST, cgemD10Frm::onUpdatePPIDList)
    EVT_COMMAND(-1, wxEVT_D10_HOST_SET_EC, cgemD10Frm::onHostSetECAfter)
    EVT_COMMAND(-1, wxEVT_D10_ALARM_SET, cgemD10Frm::onAlarmSet)
    EVT_COMMAND(-1, wxEVT_D10_EVENT_SET, cgemD10Frm::onEventSet)
   
END_EVENT_TABLE()

cgemD10Frm::cgemD10Frm(const cgemCB* pCB, cgemD10Cfg* pCFG, 
                       TSEMProcessState* pPS,
                       const wxString& title, const wxPoint& pos, 
                       const wxSize& size, long style)
    : wxFrame((wxFrame*)NULL, -1, title, pos, size, style)
    , m_pTimerLog(NULL)
    , m_bClosePermit(false)
    , m_pCB(pCB)
    , m_pCFG(pCFG)
    , m_pPS(pPS)
    , m_bQuit(false)
    , m_bDlgOpen(false)
    , m_bStopExecCalled(false)
    , m_bAbortCalled(false)
    , m_pThStartExec(NULL)
    , m_pThCLI_SEND(NULL)
    , m_pThCLI_GET_RESULT(NULL)
    , m_thRemInHandler(NULL)
{
    m_instance = this;
        
    wxString sWndTitle;
    sWndTitle.Printf("%s [%s]", g_szFROM, 
        m_pCB->m_pfnGetHSMSDesc(m_pCB->m_pvCtx));
    SetTitle(sWndTitle);

    // set the frame icon
    SetIcon(wxICON(cgemGUI));

    
    // create menu bars
    wxMenu* fileMenu = new wxMenu("", wxMENU_TEAROFF);
    
    fileMenu->Append(mnuFILE_OPTIONS, 
        _("&Options\tCtrl+O"), _("cgemD10 Options"));
    
    // now append the newly created menu to the menu bar...
    wxMenuBar* menuBar = new wxMenuBar();
    menuBar->Append(fileMenu, _("&File"));

    // ... and attach this menu bar to the frame
    SetMenuBar(menuBar);
    

    wxPanel* pPanel = new wxPanel(this);
    wxSizer* pSizer = InitView(pPanel);

    //m_txtLotID->SetMaxLength(iMAX_STR);
    m_txtOperatorID->SetMaxLength(80);

    //Timers initialization:
    //Log timer: used to periodically examine the log and output its content
    //to the log window
    m_pTimerLog = new wxTimer(this, TIMER_LOG);
    m_pTimerLog->Start(m_pCFG->m_iREFRESH_INTERVAL);

    logInfo(">>>>Begin cgemD10 session<<<<");

    pSizer->SetSizeHints(this);
    pSizer->Fit(this);
   
    initAlarmsWnd();
    initPPIDWnd();
    initVarsWnd();

    switchPS(GEM_READY);
}

cgemD10Frm::~cgemD10Frm(void)
{
    {
        MutexLock lock(m_mutQuit);
        m_bQuit = true;
        m_evtQuit.signal();
    }

    //Threads destruction
    delete m_pThStartExec;
    m_pThStartExec = NULL;
    
    delete m_pThCLI_SEND;
    m_pThCLI_SEND = NULL;

    delete m_pThCLI_GET_RESULT;
    m_pThCLI_GET_RESULT = NULL;
    
    if(m_thRemInHandler)
    {
        m_thRemInHandler->Delete();
        m_thRemInHandler->Wait();

        delete m_thRemInHandler;
        m_thRemInHandler = NULL;
    }

    D10Ctrl::unload();
}

void cgemD10Frm::logOpStart(const char* pszCMD, bool bLocal)
{
    wxString sMsg;
    sMsg.Printf("Performing %s '%s'", bLocal ? "Local":"Remote", pszCMD);
    logInfo(sMsg.c_str());
}

void cgemD10Frm::logOpEnd(const char* pszCMD, unsigned char HCACK, 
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

void cgemD10Frm::logErrr(const char* pszMessage)
{
    if(wxThread::IsMain())
    {
        m_bDlgOpen = true;
        m_log.add(Errr, g_szFROM, pszMessage);
        wxMessageBox(pszMessage, g_szFROM, wxICON_ERROR, this);
        m_bDlgOpen = false;
    }
    else
    {
        wxCommandEvent evt(wxEVT_D10_LOG_ERRR, wxID_ANY);
        evt.SetString(pszMessage);
        cgemD10Frm::getInstance()->GetEventHandler()->AddPendingEvent(evt);
    }
}

void cgemD10Frm::logInfo(const char* pszMessage, bool bShowMsgBox)
{
    if(wxThread::IsMain())
    {
        m_log.add(Info, g_szFROM, pszMessage);
        if(bShowMsgBox)
        {
            m_bDlgOpen = true;
            wxMessageBox(pszMessage, g_szFROM, wxOK, this);
            m_bDlgOpen = false;
        }
    }
    else
    {
        wxCommandEvent evt(wxEVT_D10_LOG_INFO, wxID_ANY);
        evt.SetString(pszMessage);
        evt.SetInt(bShowMsgBox);
        cgemD10Frm::getInstance()->GetEventHandler()->AddPendingEvent(evt);
    }
}

void cgemD10Frm::logWarn(const char* pszMessage, bool bShowMsgBox)
{
    if(wxThread::IsMain())
    {
        m_log.add(Warn, g_szFROM, pszMessage);
        if(bShowMsgBox)
        {
            m_bDlgOpen = true;
            wxMessageBox(pszMessage, g_szFROM, wxOK, this);
            m_bDlgOpen = false;
        }
    }
    else
    {
        wxCommandEvent evt(wxEVT_D10_LOG_WARN, wxID_ANY);
        evt.SetString(pszMessage);
        evt.SetInt(bShowMsgBox);
        cgemD10Frm::getInstance()->GetEventHandler()->AddPendingEvent(evt);
    }
}

void cgemD10Frm::onLogInfo(wxCommandEvent& event)
{
    bool bShowMsgBox = (event.GetInt() != 0);
    wxString sMsg = event.GetString();
    logInfo(sMsg.c_str(), bShowMsgBox);
}

void cgemD10Frm::onLogWarn(wxCommandEvent& event)
{
    bool bShowMsgBox = (event.GetInt() != 0);
    wxString sMsg = event.GetString();
    logWarn(sMsg.c_str(), bShowMsgBox);
}

void cgemD10Frm::onLogErrr(wxCommandEvent& event)
{
    wxString sMsg = event.GetString();
    logErrr(sMsg.c_str());
}

void cgemD10Frm::warnHCACKRemote(const char* pszCmdName)
{
    wxString sMsg;
    sMsg.Printf("The '%s' command error: unable to perform in remote mode!",
        pszCmdName);
    logErrr(sMsg.c_str());
}

void cgemD10Frm::warnHCACKErr(const char* pszCmdName, unsigned char HCACK)
{
    wxString sMsg;
    if(HCACK <= HCACK_OTHER)
    {
        sMsg.Printf("The '%s' command error: '%s'!",
            pszCmdName, CGStatesDesc::getHCACKDesc((eHCACK)HCACK));
    }
    else
    {
        sMsg.Printf("The '%s' command error: '%s'!",pszCmdName, 
            cgemD10Frm::getHCACK_D10_Desc((eHCACK_D10)HCACK));
    }
    logErrr(sMsg.c_str());
}

bool cgemD10Frm::goRemote()
{
    if(m_bDlgOpen)
    {
        return false;
    }

    if(!D10Ctrl::getInstance()->isConnected())
    {
        return true;
    }

    bool bRet = false;

    try
    {
        if(D10Ctrl::getInstance()->getTSEMControlMode() == TSEMLocal)
        {
            D10Ctrl::getInstance()->setTSEMControlMode(TSEMRemote);

            /*
            Mutex& mut = D10Ctrl::getInstance()->m_mutControlMode;
            Event& evt = D10Ctrl::getInstance()->m_evtControlMode;
            bool& cond = D10Ctrl::getInstance()->m_bControlModeChanged;

            MutexLock lock(mut);
            while(!cond)
            {
                evt.wait(mut);
            }
            cond = false;
            */
        }
        bRet = true;
    }
    catch(ConnectionRefusedException& e) 
    {
        logErrr("Connection refused exception in goRemote()");
    } 
    catch(Exception& e) 
    {
        logErrr("Unknown exception in goRemote()");
    }

    return bRet;
}

bool cgemD10Frm::goLocal()
{
    if(!D10Ctrl::getInstance()->isConnected())
    {
        return true;
    }

    bool bRet = false;

    try
    {
        if(D10Ctrl::getInstance()->getTSEMControlMode() == TSEMRemote)
        {
            D10Ctrl::getInstance()->setTSEMControlMode(TSEMLocal);
            
            /*
            Mutex& mut = D10Ctrl::getInstance()->m_mutControlMode;
            Event& evt = D10Ctrl::getInstance()->m_evtControlMode;
            bool& cond = D10Ctrl::getInstance()->m_bControlModeChanged;

            MutexLock lock(mut);
            while(!cond)
            {
                evt.wait(mut);
            }
            cond = false;
            */
        }

        bRet = true;
    }
    catch(ConnectionRefusedException& e) 
    {
        logErrr("Connection refused exception in goLocal()");
    } 
    catch(Exception& e) 
    {
        logErrr("Unknown exception in goLocal()");
    }

    return bRet;
}

void cgemD10Frm::updatePPIDList()
{
    wxCommandEvent event(wxEVT_D10_UPDATE_PPID_LIST);
    AddPendingEvent(event);
}

unsigned char cgemD10Frm::hostSetECBefore(const char* pszVarName, 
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

void cgemD10Frm::hostSetECAfter(const char* pszVarName, const void* pValue)
{
    if(strcmp(pszVarName, "TsemOperatorID") == 0)
    {
        wxCommandEvent event(wxEVT_D10_HOST_SET_EC);
        event.SetString(pszVarName);
        AddPendingEvent(event);
    }
}

void cgemD10Frm::onUpdateStatus(wxCommandEvent& event)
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

void cgemD10Frm::onUpdatePPIDList(wxCommandEvent& event)
{
    initPPIDWnd();
}

void cgemD10Frm::onHostSetECAfter(wxCommandEvent& event)
{
    initVarsWnd();
}

void cgemD10Frm::onAlarmSet(wxCommandEvent& event)
{
    wxString sALName = event.GetString();

    //remove the alarm from the alarms combo 
    int iPos = m_cboAlarms->FindString(sALName);
    if(iPos != wxNOT_FOUND)
    {
        logErrr("The Alarm is already in the list of alarms set!");
        return;
    }

    //append the alarm to the alarms combo 
    iPos = m_cboAlarms->Append(sALName);

    if(m_cboAlarms->GetCount() > 0)
    {
        m_cboAlarms->Enable(true);
        m_btnAlarmClear->Enable(true);

        m_cboAlarms->SetSelection(iPos);
    }
}

void cgemD10Frm::onEventSet(wxCommandEvent& event)
{
    wxString sCEName = event.GetString();
    bool bNote = (event.GetInt() != 0);

    try
    {
        m_pCB->m_pfnEvent(m_pCB->m_pvCtx, sCEName.c_str(), bNote);
    }
    catch(CGEMErr& e)
    {
        logErrr(e.what());
    }
}

void cgemD10Frm::onOptions(wxCommandEvent& event)
{
    int iPrevRefreshInterval = m_pCFG->m_iREFRESH_INTERVAL;

    cgemD10OptDlg dlg(this, m_pCFG);
    dlg.Centre();
    if (dlg.ShowModal() == wxID_OK)
    {
        if(iPrevRefreshInterval != m_pCFG->m_iREFRESH_INTERVAL)
        {
            if(m_pTimerLog)
            {
                m_pTimerLog->Stop();
                delete m_pTimerLog;
            }

            m_pTimerLog = new wxTimer(this, TIMER_LOG);
            m_pTimerLog->Start(m_pCFG->m_iREFRESH_INTERVAL);
        }
    }
}

void cgemD10Frm::onCloseWindow(wxCloseEvent& event)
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

    try
    {
        disconnectEquip();
    }
    catch(Exception& e) 
    {
        logErrr(e.getMessage().c_str());
    }
    catch(CGEMErr& e) 
    {
        logErrr(e.what());
    }

    if(m_pTimerLog)
    {
        logInfo(">>>>End cgemD10 session<<<<");

        wxTimerEvent event;
        onTimerLog(event);

        m_pTimerLog->Stop();
        delete m_pTimerLog;
    }

    this->Destroy();
}

void cgemD10Frm::onTimerLog(wxTimerEvent& event)
{
    std::list<LogItem*> lstLog;
    m_log.get(lstLog);

    if(!lstLog.empty())
    {
        wxString sMsg;

        std::list<LogItem*>::iterator iter;
        for(iter = lstLog.begin(); iter != lstLog.end(); ++iter)
        {
            sMsg += (*iter)->szMsg;
            if(sMsg.Right(1) != "\n")
            {
                sMsg += "\n";
            }
        }
        
        m_txtLog->AppendText(sMsg);
        m_log.free(lstLog);

        while(m_txtLog->GetNumberOfLines() > m_pCFG->m_iLOG_LINES)
        {
            int nRemovePos = m_txtLog->XYToPosition(0, 1); 
            if (nRemovePos > 0) 
            { 
                m_txtLog->Remove(0, nRemovePos); 
            } 
        }
    }
}

void cgemD10Frm::opStatus(const char* pszStatus, bool bNote)
{
    setEvent(pszStatus, bNote);
    logInfo(pszStatus);
}

void cgemD10Frm::opFailed(const char* pszFailEventName, 
                          const char* pszAlarmName, 
                          const char* pszFailStatusVarName, 
                          const std::string& sFailStatusVarValue)
{
    try
    {
        CDataItem di;
        di.SetFirstValue(SEMI_L, NULL, 1);
        di.SetNextValue(SEMI_A, sFailStatusVarValue.c_str(), 
            sFailStatusVarValue.size());

        m_pCB->m_pfnSetVarValueDyn(m_pCB->m_pvCtx, pszFailStatusVarName, 
            &di);

        if(!sFailStatusVarValue.empty())
        {
            logInfo(sFailStatusVarValue.c_str());
        }

        if(pszFailEventName)
        {
            setEvent(pszFailEventName);
            logInfo(pszFailEventName);
        }

        if(pszAlarmName)
        {
            setAlarm(pszAlarmName);
        }
    }
    catch(CGEMErr& e)
    {
        logErrr(e.what());
    }
    catch(SECSError::SECS_error& e)
    {
        logErrr(e.ExDescription());
    }
}

void cgemD10Frm::onButtonSTART_EXEC(wxCommandEvent& event)
{
    logOpStart(g_szSTART_EXEC);
    unsigned char HCACK = onCmd_START_EXEC();
    if(HCACK != HCACK_OK && HCACK != HCACK_DEFERRED_RUN)
    {
        warnHCACKErr(g_szSTART_EXEC, HCACK);
    }
    logOpEnd(g_szSTART_EXEC, HCACK);
}   

void cgemD10Frm::onButtonSTART_EXEC_UPDATE(wxUpdateUIEvent& event)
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

void cgemD10Frm::onButtonSTOP_EXEC(wxCommandEvent& event)
{
    logOpStart(g_szSTOP_EXEC);
    unsigned char HCACK = onCmd_STOP_EXEC();
    if(HCACK != HCACK_OK && HCACK != HCACK_DEFERRED_RUN)
    {
        warnHCACKErr(g_szSTOP_EXEC, HCACK);
    }
    logOpEnd(g_szSTOP_EXEC, HCACK);
}

void cgemD10Frm::onButtonSTOP_EXEC_UPDATE(wxUpdateUIEvent& event)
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

void cgemD10Frm::onButtonPP_SELECT(wxCommandEvent& event)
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
   
    //Perform PP-SELECT
    logOpStart(g_szPP_SELECT);
    unsigned char HCACK = onCmd_PP_SELECT(sPPID.c_str());
    if(HCACK != HCACK_OK && HCACK != HCACK_DEFERRED_RUN)
    {
        warnHCACKErr(g_szPP_SELECT, HCACK);
    }
    logOpEnd(g_szPP_SELECT, HCACK);
}

void cgemD10Frm::onButtonPP_SELECT_UPDATE(wxUpdateUIEvent& event)
{
    if(!m_pCB->m_pfnIsRemote(m_pCB->m_pvCtx) &&
        m_pPS->getCurProcessState() == IDLE && 
       !m_bStopExecCalled &&
       !m_pCB->m_pfnIsAnyAlarmSet(m_pCB->m_pvCtx) &&
       !m_cboPPID->IsEmpty())
    {
        event.Enable(true);
    }
    else
    {
        event.Enable(false);
    }
}

void cgemD10Frm::onChoicePPID_UPDATE(wxUpdateUIEvent& event)
{
    onButtonPP_SELECT_UPDATE(event);
}

void cgemD10Frm::onButtonSTOP(wxCommandEvent& event)
{
    logOpStart(g_szSTOP);
    unsigned char HCACK = onCmd_STOP();
    if(HCACK != HCACK_OK && HCACK != HCACK_DEFERRED_RUN)
    {
        warnHCACKErr(g_szSTOP, HCACK);
    }
    logOpEnd(g_szSTOP, HCACK);
}

void cgemD10Frm::onButtonSTOP_UPDATE(wxUpdateUIEvent& event)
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

void cgemD10Frm::onButtonABORT(wxCommandEvent& event)
{
    logOpStart(g_szABORT);
    unsigned char HCACK = onCmd_ABORT();
    if(HCACK != HCACK_OK && HCACK != HCACK_DEFERRED_RUN)
    {
        warnHCACKErr(g_szABORT, HCACK);
    }
    logOpEnd(g_szABORT, HCACK);
}

void cgemD10Frm::onButtonABORT_UPDATE(wxUpdateUIEvent& event)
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

void cgemD10Frm::onButtonSTART(wxCommandEvent& event)
{
    logOpStart(g_szSTART);
    unsigned char HCACK = onCmd_START();
    if(HCACK != HCACK_OK && HCACK != HCACK_DEFERRED_RUN)
    {
        warnHCACKErr(g_szSTART, HCACK);
    }
    logOpEnd(g_szSTART, HCACK);
}

void cgemD10Frm::onButtonSTART_UPDATE(wxUpdateUIEvent& event)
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

void cgemD10Frm::onButtonPAUSE(wxCommandEvent& event)
{
    logOpStart(g_szPAUSE);
    unsigned char HCACK = onCmd_PAUSE();
    if(HCACK != HCACK_OK && HCACK != HCACK_DEFERRED_RUN)
    {
        warnHCACKErr(g_szPAUSE, HCACK);
    }
    logOpEnd(g_szPAUSE, HCACK);
}

void cgemD10Frm::onButtonPAUSE_UPDATE(wxUpdateUIEvent& event)
{
    eTSEMState procState = m_pPS->getCurProcessState();
    if(!m_pCB->m_pfnIsRemote(m_pCB->m_pvCtx) &&
        m_pPS->canSwitchTo(PAUSING) && 
        procState != READY &&
        procState != SETTING_UP)
    {
        event.Enable(true);
    }
    else
    {
        event.Enable(false);
    }
}

void cgemD10Frm::onButtonRESUME(wxCommandEvent& event)
{
    logOpStart(g_szRESUME);
    unsigned char HCACK = onCmd_RESUME();
    if(HCACK != HCACK_OK && HCACK != HCACK_DEFERRED_RUN)
    {
        warnHCACKErr(g_szRESUME, HCACK);
    }
    logOpEnd(g_szRESUME, HCACK);
}

void cgemD10Frm::onButtonRESUME_UPDATE(wxUpdateUIEvent& event)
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

void cgemD10Frm::onButtonAlarmClear(wxCommandEvent& event)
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
    catch(CGEMErr& e)
    {
        logErrr(e.what());        
    }
}

void cgemD10Frm::onButtonSetOperID(wxCommandEvent& event)
{
    wxString sOperID = m_txtOperatorID->GetValue();

    try
    {
        m_pCB->m_pfnSetVarValue(m_pCB->m_pvCtx, "TsemOperatorID",
            sOperID.c_str(), (int)sOperID.length());
    }
    catch(CGEMErr& e)
    {
        logErrr(e.what());        
    }
}

/*
void cgemD10Frm::onButtonSetLotID(wxCommandEvent& event)
{
    wxString sLotID = m_txtLotID->GetValue();

    try
    {
        m_pCB->m_pfnSetVarValue(m_pCB->m_pvCtx, "D10LotID",
            sLotID.c_str(), (int)sLotID.length());
    }
    catch(CGEMErr& e)
    {
        logErrr(e.what());        
    }
}
*/

void cgemD10Frm::onButtonClearLog(wxCommandEvent& event)
{
    if(!m_txtLog->GetValue().IsEmpty())
    {
        if (wxMessageBox("Are you sure you want to clear the log?", 
            g_szFROM, wxYES_NO|wxICON_QUESTION|wxNO_DEFAULT) == wxYES) 
        {
            m_txtLog->Clear();
        }
    }
    else
    {
        wxMessageBox("Nothing to clear, the log is empty.", g_szFROM);
    }
}

void cgemD10Frm::initAlarmsWnd()
{
    m_cboAlarms->Enable(false);
    m_btnAlarmClear->Enable(false);
}

void cgemD10Frm::initPPIDWnd()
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

void cgemD10Frm::initVarsWnd()
{
    try
    {
        char szOperID[80 + 1] = {0};
        m_pCB->m_pfnGetVarValue(m_pCB->m_pvCtx, "TsemOperatorID", szOperID);
        m_txtOperatorID->SetValue(szOperID);

        /*
        char szLotID[iMAX_STR + 1] = {0};
        m_pCB->m_pfnGetVarValue(m_pCB->m_pvCtx, "D10LotID", szLotID);
        m_txtLotID->SetValue(szLotID);
        */
    }
    catch(CGEMErr& e)
    {
        logErrr(e.what());        
    }
}

void cgemD10Frm::updateStatus(const char* pszStatus)
{
    if(!m_bQuit)
    {
        wxCommandEvent event(wxEVT_D10_UPDATE_STATUS);
        if(pszStatus)
        {
            event.SetString(pszStatus);
            logInfo(pszStatus);
        }
        AddPendingEvent(event);
    }
}

void cgemD10Frm::disconnectEquip()
{
    if(D10Ctrl::getInstance()->isConnected())
    {
        SECS_BOOL bShutdown = false;
        try
        {
            m_pCB->m_pfnGetVarValue(m_pCB->m_pvCtx, "D10ShutdownExec", &bShutdown);
        }
        catch(...)
        {
            logErrr("Error while getting D10ShutdownExec variable value");
        }

        D10Ctrl::getInstance()->disconnect(bShutdown);
    }
    
    if(m_thRemInHandler)
    {
        m_thRemInHandler->Delete();
        m_thRemInHandler->Wait();

        delete m_thRemInHandler;
        m_thRemInHandler = NULL;
    }
}

void cgemD10Frm::updateDUTResults(const std::list<DeviceResultRecord>& 
                                  lstResults)
{
    static CDataItem diSiteID;
    static CDataItem diUnitID;
    static CDataItem diHardBinID;
    static CDataItem diSoftBinID;
    static CDataItem diClassID;
    static CDataItem diXCoord;
    static CDataItem diYCoord;
    static CDataItem diZCoord;

    size_t nResultSize = lstResults.size();

    diSiteID.SetFirstValue(SEMI_L, NULL, nResultSize);
    diUnitID.SetFirstValue(SEMI_L, NULL, nResultSize);
    diHardBinID.SetFirstValue(SEMI_L, NULL, nResultSize);
    diSoftBinID.SetFirstValue(SEMI_L, NULL, nResultSize);
    diClassID.SetFirstValue(SEMI_L, NULL, nResultSize);
    diXCoord.SetFirstValue(SEMI_L, NULL, nResultSize);
    diYCoord.SetFirstValue(SEMI_L, NULL, nResultSize);
    diZCoord.SetFirstValue(SEMI_L, NULL, nResultSize);

    SECS_U4 nSiteID     = 0;
    std::string sUnitID;
    SECS_U4 nHardBinID  = 0;
    SECS_U4 nSoftBinID  = 0;
    SECS_U4 nClassID    = 0;

    SECS_I4 nXCoord     = 0;
    SECS_I4 nYCoord     = 0;
    SECS_I4 nZCoord     = 0;

    std::list<DeviceResultRecord>::const_iterator it;
    for(it = lstResults.begin(); it != lstResults.end(); ++it)
    {
        const DeviceResultRecord& result = (*it);

        nSiteID = result.getSiteNumber();
        diSiteID.SetNextValue(SEMI_U4, &nSiteID, 1);

        sUnitID = result.getId();
        diUnitID.SetNextValue(SEMI_A, sUnitID.c_str(), sUnitID.size());

        nHardBinID = result.getHardBinNumber();
        diHardBinID.SetNextValue(SEMI_U4, &nHardBinID, 1);

        nSoftBinID = result.getSoftBinNumber();
        diSoftBinID.SetNextValue(SEMI_U4, &nSoftBinID, 1);

        nClassID = (SECS_U4)result.getStatus();
        diClassID.SetNextValue(SEMI_U4, &nClassID, 1);

        nXCoord = (SECS_I4)result.getXCoordinate();
        diXCoord.SetNextValue(SEMI_I4, &nXCoord, 1);

        nYCoord = (SECS_I4)result.getYCoordinate();
        diYCoord.SetNextValue(SEMI_I4, &nYCoord, 1);

        nZCoord = (SECS_I4)result.getZCoordinate();
        diZCoord.SetNextValue(SEMI_I4, &nZCoord, 1);
    }

    //for BIN-DATA-REPORT report
    //TsemSiteID     - List of U4
    //TsemUnitID     - List of A
    //TsemHardBinID  - List of U4
    //TsemSoftBinID  - List of U4
    //TsemClassID    - List of U4
    try
    {
        m_pCB->m_pfnSetVarValueDyn(m_pCB->m_pvCtx, "TsemSiteID", &diSiteID);
        m_pCB->m_pfnSetVarValueDyn(m_pCB->m_pvCtx, "TsemUnitID", &diUnitID);
        m_pCB->m_pfnSetVarValueDyn(m_pCB->m_pvCtx, "TsemHardBinID", &diHardBinID);
        m_pCB->m_pfnSetVarValueDyn(m_pCB->m_pvCtx, "TsemSoftBinID", &diSoftBinID);
        m_pCB->m_pfnSetVarValueDyn(m_pCB->m_pvCtx, "TsemClassID", &diClassID);

        m_pCB->m_pfnSetVarValueDyn(m_pCB->m_pvCtx, "ResultXCoord", &diXCoord);
        m_pCB->m_pfnSetVarValueDyn(m_pCB->m_pvCtx, "ResultYCoord", &diYCoord);
        m_pCB->m_pfnSetVarValueDyn(m_pCB->m_pvCtx, "ResultZCoord", &diZCoord);
    }
    catch(CGEMErr& e)
    {
        logErrr(e.what());
    }

    opStatus(g_szDUT_RESULT);
}

unsigned char cgemD10Frm::proc_START_EXEC(const CDataItem& diCommand, 
                                       CDataItem& diRespond)
{
    logOpStart(g_szSTART_EXEC, false);

    unsigned char HCACK = HCACK_D10_OTHER_ERR;
    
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

unsigned char cgemD10Frm::onCmd_START_EXEC()
{
    unsigned char ret = HCACK_D10_OTHER_ERR;

    if (m_pPS->getCurProcessState() == GEM_READY)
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
        catch(SyncErr& e) 
        {
            std::string sErrDesc;
            format(sErrDesc, "Error creating thSTART_EXEC thread: %s",
                e.what());

            logErrr(sErrDesc.c_str());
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

void* cgemD10Frm::thSTART_EXEC(void* pvParam)
{
    cgemD10Frm* pThis = (cgemD10Frm*)pvParam;
    assert(pThis);

    pThis->START_EXEC();

    return NULL;
}

void cgemD10Frm::START_EXEC()
{
    if (m_pPS->getCurProcessState() == GEM_READY)
    {
        try
        {
            opStatus(g_szSTART_EXEC_BEGIN);
            switchPS(INIT);
            
            // Interface::suppressStartupMessages
            //D10Ctrl::getInstance()->suppressStartupMessages(true);
            D10Ctrl::getInstance()->connect();

            m_thRemInHandler = new D10RemInHandler;
            m_thRemInHandler->Create();
            m_thRemInHandler->Run();
        }
        catch(ConnectionRefusedException& e) 
        {
            opFailed(g_szSTART_EXEC_FAILED, "D10ConnectionRefused",
                g_szD10_EXCEPTION_VAR, e.getMessage().c_str());
        }
        catch(FileAccessException& e) 
        {
            opFailed(g_szSTART_EXEC_FAILED, "D10FileAccessError",
                g_szD10_EXCEPTION_VAR, e.getMessage().c_str());
        }
        catch(HostResolveException& e) 
        {
            opFailed(g_szSTART_EXEC_FAILED, "D10HostResolve",
                g_szD10_EXCEPTION_VAR, e.getMessage().c_str());
        }
        catch(RemoteForkException& e) 
        {
            opFailed(g_szSTART_EXEC_FAILED, "D10RemoteFork",
                g_szD10_EXCEPTION_VAR, e.getMessage().c_str());
        }
        catch(SocketErrorException& e) 
        {
            opFailed(g_szSTART_EXEC_FAILED, "D10SocketError",
                g_szD10_EXCEPTION_VAR, e.getMessage().c_str());
        }
        catch(SystemErrorException& e) 
        {
            opFailed(g_szSTART_EXEC_FAILED, "D10SystemError",
                g_szD10_EXCEPTION_VAR, e.getMessage().c_str());
        }
        catch(UndefinedDmdEnvException& e) 
        {
            opFailed(g_szSTART_EXEC_FAILED, "D10UndefEnv",
                g_szD10_EXCEPTION_VAR, e.getMessage().c_str());
        }
        catch(CGEMErr& e) 
        {
            logErrr(e.what());
        }
        catch(...) 
        {
            logErrr("Unknown exception in START_EXEC");
        }
    }
}


unsigned char cgemD10Frm::proc_STOP_EXEC(const CDataItem& diCommand, 
                                      CDataItem& diRespond)
{
    logOpStart(g_szSTOP_EXEC, false);

    unsigned char HCACK = HCACK_D10_OTHER_ERR;
    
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

unsigned char cgemD10Frm::onCmd_STOP_EXEC()
{
    unsigned char ret = HCACK_D10_OTHER_ERR;

    if (m_pPS->canSwitchTo(GEM_READY) && 
        !m_bStopExecCalled &&
        !m_pCB->m_pfnIsAnyAlarmSet(m_pCB->m_pvCtx))
    {
        try
        {
            disconnectEquip();
            switchPS(GEM_READY);
            ret = HCACK_OK;
        }
        catch(NotConnectedException& e) 
        {
            opFailed(NULL, "D10NotConnected",
                g_szD10_EXCEPTION_VAR, e.getMessage().c_str());
            ret = HCACK_D10_NOT_CONNECTED_ERR;
        }
        catch(ConnectionLostException& e) 
        {
            opFailed(NULL, "D10ConnectionLost",
                g_szD10_EXCEPTION_VAR, e.getMessage().c_str());
            ret = HCACK_D10_CONN_LOST;
        } 
        catch(SocketErrorException& e) 
        {
            opFailed(NULL, "D10SocketError",
                g_szD10_EXCEPTION_VAR, e.getMessage().c_str());
            ret = HCACK_D10_SOCK_ERR;
        }
        catch(CGEMErr& e) 
        {
            logErrr(e.what());
        }
        catch(...) 
        {
            logErrr("Unknown exception in onCmd_STOP_EXEC()");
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

unsigned char cgemD10Frm::proc_PP_SELECT(const CDataItem& diCommand, 
                                         CDataItem& diRespond)
{
    logOpStart(g_szPP_SELECT, false);

    unsigned char HCACK = HCACK_D10_OTHER_ERR;
        
    std::string sPPID;
    bool bPPID = false;

    std::list<CDataItem> lstWrongParams;

    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    if(nParamCount == 1)
    {
        std::string sCPNAME;
        processCP(diCommand, sCPNAME);
        if(sCPNAME == "PPID")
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

    if(lstWrongParams.empty())
    {
        if(m_pCB->m_pfnIsRemote(m_pCB->m_pvCtx))
        {
            HCACK = onCmd_PP_SELECT(sPPID.c_str());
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

unsigned char cgemD10Frm::onCmd_PP_SELECT(const char* pszPPID)
{
    unsigned char ret = HCACK_D10_OTHER_ERR;

    if (m_pPS->getCurProcessState() == IDLE && !m_bStopExecCalled)
    {
        m_sPPID = pszPPID;
        int iRet = parsePP(pszPPID);
        if(iRet != PP_OK)
        {
            if(iRet == PP_VALIDATE_ERR)
            {
                opFailed(NULL, "D10ParsePP", g_szD10_EXCEPTION_VAR, 
                    "Error validating Process Program");
            }
            else if(iRet == PP_DATA_GET_ERR)
            {
                opFailed(NULL, "D10ParsePP", g_szD10_EXCEPTION_VAR, 
                    "Error reading Process Program content");
            }   
            else if(iRet == PP_NOT_EXIST_ERR)
            {
                opFailed(NULL, "D10ParsePP", g_szD10_EXCEPTION_VAR, 
                    "Process Program does not exist");
            }   
            else
            {
                //other codes processing goes here
            }
            
            return HCACK_NO_OBJECT_EXIST;   
        }
        
        if(D10Ctrl::getInstance()->isBusy())
        {
            std::string sErr("The Test Executive is Busy");
            cgemD10Frm::getInstance()->opFailed(NULL, 
                "D10TestExecutiveBusy", g_szD10_EXCEPTION_VAR, sErr);
            return HCACK_D10_TEST_EXECUTIVE_BUSY;
        }

        try 
        {
            parseJob(m_sJobFileName);

            D10Ctrl::getInstance()->startJobLoad(m_sJobFile.c_str());

            //note that job loading will be performed asynchronously
            ret = HCACK_DEFERRED_RUN;
        } 
        catch(NotConnectedException& e) 
        {
            opFailed(NULL, "D10NotConnected",
                g_szD10_EXCEPTION_VAR, e.getMessage().c_str());
            ret = HCACK_D10_NOT_CONNECTED_ERR;
        } 
        catch(ConnectionLostException& e) 
        {
            opFailed(NULL, "D10ConnectionLost",
                g_szD10_EXCEPTION_VAR, e.getMessage().c_str());
            ret = HCACK_D10_CONN_LOST;
        } 
        catch(SocketErrorException& e) 
        {
            opFailed(NULL, "D10SocketError",
                g_szD10_EXCEPTION_VAR, e.getMessage().c_str());
            ret = HCACK_D10_SOCK_ERR;
        }
        catch(CGEMErr& e) 
        {
            logErrr(e.what());
        }
        catch(...) 
        {
            logErrr("Unknown exception in onCmd_PP_SELECT()");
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

int cgemD10Frm::parsePP(const char* pszPPID)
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
                cgemD10PP pp(pszBody);
                if (pp.getType() == "cgemD10_PP" &&
                    pp.getVersion() == "1.0.0.0")
                {
                    m_sPPVersion = pp.getVersion();
                    m_sJobFileName = pp.getJobFile(); 
                    if(m_sJobFileName.IsEmpty())
                    {
                        iRet = PP_VALIDATE_ERR; 
                    }
                }
                else
                {
                    iRet = PP_VALIDATE_ERR; 
                }
            }
            catch(CGEMErr&)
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

void cgemD10Frm::parseJob(const char* pszJob)
{
    wxFileName fileName(m_sJobFileName);
        
#if !defined(_MSC_VER)
       

    if (fileName.GetPath().IsEmpty() == true || 
        fileName.GetPath() == '.') 
    {
        D10Ctrl::getInstance()->setCwd(::wxGetCwd().c_str());
    } 
    else 
    {
        D10Ctrl::getInstance()->setCwd(fileName.GetPath().c_str());
    }
#endif

    m_sJobFile = fileName.GetFullName();
    m_sJobPath = fileName.GetFullPath();
}

unsigned char cgemD10Frm::proc_STOP(const CDataItem& diCommand, 
                                         CDataItem& diRespond)
{
    logOpStart(g_szSTOP, false);

    unsigned char HCACK = HCACK_D10_OTHER_ERR;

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

unsigned char cgemD10Frm::onCmd_STOP()
{
    unsigned char ret = HCACK_D10_OTHER_ERR;

    eTSEMState procState = m_pPS->getCurProcessState();

    if(m_pPS->canSwitchTo(STOPPING))
    {
        try 
        {
            m_bAbortCalled = false;

            if(D10Ctrl::getInstance()->isConnected())
            {
                if(procState == PAUSED)
                {
                    D10Ctrl::getInstance()->resumeRun(true);
                }

                D10Ctrl::getInstance()->requestStop();

                if(procState == READY || 
                procState == ALARM_PAUSED)
                {
                    cgemD10Frm::getInstance()->opStatus(g_szSTOP_BEGIN);
                    switchPS(STOPPING);
                    cgemD10Frm::getInstance()->opStatus(g_szSTOP_END);
                    switchPS(IDLE);
                }
            }
            else
            {
                cgemD10Frm::getInstance()->opStatus(g_szSTOP_BEGIN);
                switchPS(STOPPING);
                cgemD10Frm::getInstance()->opStatus(g_szSTOP_END);
                switchPS(IDLE);
            }
            ret = HCACK_DEFERRED_RUN;
        } 
        catch(NotConnectedException& e) 
        {
            opFailed(NULL, "D10NotConnected",
                g_szD10_EXCEPTION_VAR, e.getMessage().c_str());
            ret = HCACK_D10_NOT_CONNECTED_ERR;
        } 
        catch(ConnectionLostException& e) 
        {
            opFailed(NULL, "D10ConnectionLost",
                g_szD10_EXCEPTION_VAR, e.getMessage().c_str());
            ret = HCACK_D10_CONN_LOST;
        } 
        catch(SocketErrorException& e) 
        {
            opFailed(NULL, "D10SocketError",
                g_szD10_EXCEPTION_VAR, e.getMessage().c_str());
            ret = HCACK_D10_SOCK_ERR;
        }
        catch(TestExecutiveException& e) 
        {
            opFailed(NULL, "D10TestExecutive",
                g_szD10_EXCEPTION_VAR, e.getMessage().c_str());
            ret = HCACK_D10_TEST_EXECUTIVE_ERR;
        }
        catch(CGEMErr& e) 
        {
            logErrr(e.what());
        }
        catch(...) 
        {
            logErrr("Unknown exception in onCmd_STOP()");
        }
    }
    else if (procState == STOPPING)
    {
        ret = HCACK_REJECT;
    }
    else
    {
        ret = HCACK_CAN_NOT_PERFORM_NOW;
    }

    return ret;
}

unsigned char cgemD10Frm::proc_ABORT(const CDataItem& diCommand, 
                                    CDataItem& diRespond)
{
    logOpStart(g_szABORT, false);

    unsigned char HCACK = HCACK_D10_OTHER_ERR;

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

unsigned char cgemD10Frm::onCmd_ABORT()
{
    unsigned char ret = HCACK_D10_OTHER_ERR;

    eTSEMState procState = m_pPS->getCurProcessState();

    if (m_pPS->canSwitchTo(ABORTING))
    {
        try 
        {
            m_bAbortCalled = true;

            if(D10Ctrl::getInstance()->isConnected())
            {
                if(procState == PAUSED)
                {
                    D10Ctrl::getInstance()->resumeRun(true);
                }

                D10Ctrl::getInstance()->requestStop();

                if(procState == READY || procState == ALARM_PAUSED)
                {
                    cgemD10Frm::getInstance()->opStatus(g_szABORT_BEGIN);
                    switchPS(ABORTING);
                    cgemD10Frm::getInstance()->opStatus(g_szABORT_END);
                    switchPS(IDLE);
                }
            }
            else
            {
                cgemD10Frm::getInstance()->opStatus(g_szABORT_BEGIN);
                switchPS(ABORTING);
                cgemD10Frm::getInstance()->opStatus(g_szABORT_END);
                switchPS(IDLE);
            }

            ret = HCACK_DEFERRED_RUN;
        } 
        catch(NotConnectedException& e) 
        {
            opFailed(NULL, "D10NotConnected",
                g_szD10_EXCEPTION_VAR, e.getMessage().c_str());
            ret = HCACK_D10_NOT_CONNECTED_ERR;
        } 
        catch(ConnectionLostException& e) 
        {
            opFailed(NULL, "D10ConnectionLost",
                g_szD10_EXCEPTION_VAR, e.getMessage().c_str());
            ret = HCACK_D10_CONN_LOST;
        } 
        catch(SocketErrorException& e) 
        {
            opFailed(NULL, "D10SocketError",
                g_szD10_EXCEPTION_VAR, e.getMessage().c_str());
            ret = HCACK_D10_SOCK_ERR;
        }
        catch(TestExecutiveException& e) 
        {
            opFailed(NULL, "D10TestExecutive",
                g_szD10_EXCEPTION_VAR, e.getMessage().c_str());
            ret = HCACK_D10_TEST_EXECUTIVE_ERR;
        }
        catch(CGEMErr& e) 
        {
            logErrr(e.what());
        }
        catch(...) 
        {
            logErrr("Unknown exception in onCmd_ABORT()");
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

unsigned char cgemD10Frm::proc_PAUSE(const CDataItem& diCommand, 
                                     CDataItem& diRespond)
{
    logOpStart(g_szPAUSE, false);

    unsigned char HCACK = HCACK_D10_OTHER_ERR;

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

unsigned char cgemD10Frm::onCmd_PAUSE()
{
    unsigned char ret = HCACK_D10_OTHER_ERR;

    eTSEMState procState = m_pPS->getCurProcessState();

    if (m_pPS->canSwitchTo(PAUSING) && 
        procState != READY &&
        procState != SETTING_UP)
    {
        try 
        {
            D10Ctrl::getInstance()->pauseRun();
            ret = HCACK_DEFERRED_RUN;
        } 
        catch(NotConnectedException& e) 
        {
            opFailed(NULL, "D10NotConnected",
                g_szD10_EXCEPTION_VAR, e.getMessage().c_str());
            ret = HCACK_D10_NOT_CONNECTED_ERR;
        } 
        catch(ConnectionLostException& e) 
        {
            opFailed(NULL, "D10ConnectionLost",
                g_szD10_EXCEPTION_VAR, e.getMessage().c_str());
            ret = HCACK_D10_CONN_LOST;
        } 
        catch(SocketErrorException& e) 
        {
            opFailed(NULL, "D10SocketError",
                g_szD10_EXCEPTION_VAR, e.getMessage().c_str());
            ret = HCACK_D10_SOCK_ERR;
        }
        catch(TestExecutiveException& e) 
        {
            opFailed(NULL, "D10TestExecutive",
                g_szD10_EXCEPTION_VAR, e.getMessage().c_str());
            ret = HCACK_D10_TEST_EXECUTIVE_ERR;
        }
        catch(CGEMErr& e) 
        {
            logErrr(e.what());
        }
        catch(...) 
        {
            logErrr("Unknown exception in onCmd_PAUSE()");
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

unsigned char cgemD10Frm::proc_RESUME(const CDataItem& diCommand, 
                                     CDataItem& diRespond)
{
    logOpStart(g_szRESUME, false);

    unsigned char HCACK = HCACK_D10_OTHER_ERR;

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

unsigned char cgemD10Frm::onCmd_RESUME()
{
    unsigned char ret = HCACK_D10_OTHER_ERR;

    if (m_pPS->canSwitchTo(CHECKING))
    {
        try 
        {
            D10Ctrl::getInstance()->resumeRun();
            ret = HCACK_DEFERRED_RUN;
        } 
        catch(NotConnectedException& e) 
        {
            opFailed(NULL, "D10NotConnected",
                g_szD10_EXCEPTION_VAR, e.getMessage().c_str());
            ret = HCACK_D10_NOT_CONNECTED_ERR;
        } 
        catch(ConnectionLostException& e) 
        {
            opFailed(NULL, "D10ConnectionLost",
                g_szD10_EXCEPTION_VAR, e.getMessage().c_str());
            ret = HCACK_D10_CONN_LOST;
        } 
        catch(SocketErrorException& e) 
        {
            opFailed(NULL, "D10SocketError",
                g_szD10_EXCEPTION_VAR, e.getMessage().c_str());
            ret = HCACK_D10_SOCK_ERR;
        }
        catch(TestExecutiveException& e) 
        {
            opFailed(NULL, "D10TestExecutive",
                g_szD10_EXCEPTION_VAR, e.getMessage().c_str());
            ret = HCACK_D10_TEST_EXECUTIVE_ERR;
        }
        catch(CGEMErr& e) 
        {
            logErrr(e.what());
        }
        catch(...) 
        {
            logErrr("Unknown exception in onCmd_RESUME()");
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

unsigned char cgemD10Frm::proc_SET_DATALOG_VALUES(const CDataItem& diCommand, 
                                                 CDataItem& diRespond)
{
    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    if(nParamCount != 1)
    {
        //this command should have at least one parameter defined
        composeRCWrongParams(diCommand, diRespond, nParamCount);
        return HCACK_WRONG_PARAM;
    }

    std::map<std::string, std::string> datalogValues;

    std::list<CDataItem> lstWrongParams;
    std::string sCPNAME;
    
    processCP(diCommand, sCPNAME);
    if(sCPNAME == "VALUES")
    {
        SECS_COUNT nValCount = diCommand.GetNextValue(SEMI_L);
        for(SECS_COUNT i = 0; i < nValCount; ++i)
        {
            std::string sKey;
            std::string sValue;
            
            //each value is stored in the list, containing
            //2 elements: 1 - key (SEMI_A), 2- value (SEMI_A)
            SECS_COUNT nCount = diCommand.GetNextValue(SEMI_L);

            if (nCount == 2)
            {
                readSEMI_A(diCommand, sKey);
                readSEMI_A(diCommand, sValue);
                datalogValues[sKey] = sValue;
            }
            else
            {
                //format is incorrect
                addToRCWrongParamsList(sCPNAME, 3, lstWrongParams);
                break;
            }
        }
    }
    else
    {
        //parameter is unknown
        addToRCWrongParamsList(sCPNAME, 1, lstWrongParams);
    }
    
    unsigned char ret = HCACK_D10_OTHER_ERR;
    if(lstWrongParams.empty())
    {
        if(m_pCB->m_pfnIsRemote(m_pCB->m_pvCtx))
        {
            ret = onCmd_SET_DATALOG_VALUES(datalogValues);
        }
        else
        {
            ret = HCACK_CAN_NOT_PERFORM_NOW;
        }
    }
    else
    {
        fillRCWrongParamsList(lstWrongParams, diRespond);
        ret = HCACK_WRONG_PARAM;
    }

    return ret;
}

unsigned char cgemD10Frm::onCmd_SET_DATALOG_VALUES(const std::map<std::string,
                                       std::string>& datalogValues)
{
    unsigned char ret = HCACK_D10_OTHER_ERR;

    if (m_pPS->getCurProcessState() == READY)
    {
        try 
        {
            wxString sMsg;
            std::string sRobotType;

            std::map<std::string, std::string>::const_iterator it;
            for(it = datalogValues.begin(); 
                it != datalogValues.end();
                ++it)
            {
                const std::string& sKey = (*it).first;
                const std::string& sValue = (*it).second;
                
                sMsg.Printf("Set '%s' value = '%s'.",
                    sKey.c_str(), sValue.c_str());
                logInfo(sMsg.c_str());
                
                DatalogKey key = 
                    D10Ctrl::getInstance()->getDatalogDescriptionKey(sKey);

                D10Ctrl::getInstance()->setDatalogValue(key, sValue);

                if (key == KeyHandlerType) 
                {
                    sRobotType = sValue;
                }
            }
           
            if(!sRobotType.empty()) 
            {
                if(sRobotType != D10Ctrl::getInstance()->getRobotType()) 
                {
                    D10Ctrl::getInstance()->setRobotType(sRobotType);
                }
            }
            ret = HCACK_OK;
        } 
        catch(InvalidArgumentException& e) 
        {
            opFailed(NULL, "D10InvalidArgument",
                g_szD10_EXCEPTION_VAR, e.getMessage().c_str());
            ret = HCACK_D10_INVALID_ARG_ERR;
        } 
        catch(NotConnectedException& e) 
        {
            opFailed(NULL, "D10NotConnected",
                g_szD10_EXCEPTION_VAR, e.getMessage().c_str());
            ret = HCACK_D10_NOT_CONNECTED_ERR;
        } 
        catch(ConnectionLostException& e) 
        {
            opFailed(NULL, "D10ConnectionLost",
                g_szD10_EXCEPTION_VAR, e.getMessage().c_str());
            ret = HCACK_D10_CONN_LOST;
        } 
        catch(SocketErrorException& e) 
        {
            opFailed(NULL, "D10SocketError",
                g_szD10_EXCEPTION_VAR, e.getMessage().c_str());
            ret = HCACK_D10_SOCK_ERR;
        }
        catch(TestExecutiveException& e) 
        {
            opFailed(NULL, "D10TestExecutive",
                g_szD10_EXCEPTION_VAR, e.getMessage().c_str());
            ret = HCACK_D10_TEST_EXECUTIVE_ERR;
        }
        catch(CGEMErr& e) 
        {
            logErrr(e.what());
        }
        catch(...) 
        {
            logErrr("Unknown exception in onCmd_SET_DATALOG_VALUES()");
        }
    }
    else
    {
        ret = HCACK_CAN_NOT_PERFORM_NOW;
    }

    return ret;
}

unsigned char cgemD10Frm::proc_SET_USER_DATALOG_VALUES(const CDataItem& diCommand, 
                                                  CDataItem& diRespond)
{
    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    if(nParamCount != 1)
    {
        //this command should have at least one parameter defined
        composeRCWrongParams(diCommand, diRespond, nParamCount);
        return HCACK_WRONG_PARAM;
    }

    std::map<std::string, std::string> datalogValues;

    std::list<CDataItem> lstWrongParams;
    std::string sCPNAME;

    processCP(diCommand, sCPNAME);
    if(sCPNAME == "VALUES")
    {
        SECS_COUNT nValCount = diCommand.GetNextValue(SEMI_L);
        for(SECS_COUNT i = 0; i < nValCount; ++i)
        {
            std::string sKey;
            std::string sValue;

            //each value is stored in the list, containing
            //2 elements: 1 - key (SEMI_A), 2- value (SEMI_A)
            SECS_COUNT nCount = diCommand.GetNextValue(SEMI_L);

            if (nCount == 2)
            {
                readSEMI_A(diCommand, sKey);
                readSEMI_A(diCommand, sValue);
                datalogValues[sKey] = sValue;
            }
            else
            {
                //format is incorrect
                addToRCWrongParamsList(sCPNAME, 3, lstWrongParams);
                break;
            }
        }
    }
    else
    {
        //parameter is unknown
        addToRCWrongParamsList(sCPNAME, 1, lstWrongParams);
    }

    unsigned char ret = HCACK_D10_OTHER_ERR;
    if(lstWrongParams.empty())
    {
        if(m_pCB->m_pfnIsRemote(m_pCB->m_pvCtx))
        {
            ret = onCmd_SET_USER_DATALOG_VALUES(datalogValues);
        }
        else
        {
            ret = HCACK_CAN_NOT_PERFORM_NOW;
        }
    }
    else
    {
        fillRCWrongParamsList(lstWrongParams, diRespond);
        ret = HCACK_WRONG_PARAM;
    }

    return ret;
}

unsigned char cgemD10Frm::onCmd_SET_USER_DATALOG_VALUES(const std::map<std::string,
                                                   std::string>& datalogValues)
{
    unsigned char ret = HCACK_D10_OTHER_ERR;

    if (m_pPS->getCurProcessState() == READY)
    {
        try 
        {
            wxString sMsg;

            std::map<std::string, std::string>::const_iterator it;
            for(it = datalogValues.begin(); 
                it != datalogValues.end();
                ++it)
            {
                const std::string& sKey = (*it).first;
                const std::string& sValue = (*it).second;

                sMsg.Printf("Set '%s' value = '%s'.",
                    sKey.c_str(), sValue.c_str());
                logInfo(sMsg.c_str());

                D10Ctrl::getInstance()->setUserDatalogValue(sKey, sValue);
            }

            ret = HCACK_OK;
        } 
        catch(InvalidArgumentException& e) 
        {
            opFailed(NULL, "D10InvalidArgument",
                g_szD10_EXCEPTION_VAR, e.getMessage().c_str());
            ret = HCACK_D10_INVALID_ARG_ERR;
        } 
        catch(NotConnectedException& e) 
        {
            opFailed(NULL, "D10NotConnected",
                g_szD10_EXCEPTION_VAR, e.getMessage().c_str());
            ret = HCACK_D10_NOT_CONNECTED_ERR;
        } 
        catch(ConnectionLostException& e) 
        {
            opFailed(NULL, "D10ConnectionLost",
                g_szD10_EXCEPTION_VAR, e.getMessage().c_str());
            ret = HCACK_D10_CONN_LOST;
        } 
        catch(SocketErrorException& e) 
        {
            opFailed(NULL, "D10SocketError",
                g_szD10_EXCEPTION_VAR, e.getMessage().c_str());
            ret = HCACK_D10_SOCK_ERR;
        }
        catch(TestExecutiveException& e) 
        {
            opFailed(NULL, "D10TestExecutive",
                g_szD10_EXCEPTION_VAR, e.getMessage().c_str());
            ret = HCACK_D10_TEST_EXECUTIVE_ERR;
        }
        catch(CGEMErr& e) 
        {
            logErrr(e.what());
        }
        catch(...) 
        {
            logErrr("Unknown exception in onCmd_SET_DATALOG_VALUES()");
        }
    }
    else
    {
        ret = HCACK_CAN_NOT_PERFORM_NOW;
    }

    return ret;
}

unsigned char cgemD10Frm::proc_START(const CDataItem& diCommand,
                                     CDataItem& diRespond)
{
    logOpStart(g_szSTART, false);

    unsigned char HCACK = HCACK_D10_OTHER_ERR;

    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    if(nParamCount == 0)
    {
        if(m_pCB->m_pfnIsRemote(m_pCB->m_pvCtx))
        {
            //Command has no parameters
            HCACK = onCmd_START();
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

    logOpEnd(g_szSTART, HCACK, false);

    return HCACK;
}

unsigned char cgemD10Frm::onCmd_START()
{
    unsigned char ret = HCACK_D10_OTHER_ERR;

    if (m_pPS->getCurProcessState() == READY)
    {
        try 
        {
            if(D10Ctrl::getInstance()->isConnected())
            {
                std::string sRobotType = D10Ctrl::getInstance()->getRobotType();

                if(isManualSingleStepRobot(sRobotType)) 
                {
                    D10Ctrl::getInstance()->startRun(
                        CSC::Remote::RunSingleStep);
                } 
                else if(isManualContinousRobot(sRobotType)) 
                {
                    D10Ctrl::getInstance()->startRun(
                        CSC::Remote::RunContinuous);
                } 
                else 
                {
                    D10Ctrl::getInstance()->startRun();
                }

                ret = HCACK_DEFERRED_RUN;
            }
            else
            {
                ret= HCACK_D10_DISCONNECTED;
            }
            
        } 
        catch(NotConnectedException& e) 
        {
            opFailed(NULL, "D10NotConnected",
                g_szD10_EXCEPTION_VAR, e.getMessage().c_str());
            ret = HCACK_D10_NOT_CONNECTED_ERR;
        } 
        catch(ConnectionLostException& e) 
        {
            opFailed(NULL, "D10ConnectionLost",
                g_szD10_EXCEPTION_VAR, e.getMessage().c_str());
            ret = HCACK_D10_CONN_LOST;
        } 
        catch(SocketErrorException& e) 
        {
            opFailed(NULL, "D10SocketError",
                g_szD10_EXCEPTION_VAR, e.getMessage().c_str());
            ret = HCACK_D10_SOCK_ERR;
        }
        catch(TestExecutiveException& e) 
        {
            opFailed(NULL, "D10TestExecutive",
                g_szD10_EXCEPTION_VAR, e.getMessage().c_str());
            ret = HCACK_D10_TEST_EXECUTIVE_ERR;
        }
        catch(CGEMErr& e) 
        {
            logErrr(e.what());
        }
        catch(...) 
        {
            logErrr("Unknown exception in onCmd_START()");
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

unsigned char cgemD10Frm::proc_CLI_SEND(const CDataItem& diCommand,
                                       CDataItem& diRespond)
{
    logOpStart(g_szCLI_SEND, false);

    unsigned char ret = HCACK_D10_OTHER_ERR;
    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    if(nParamCount != 1)
    {
        //this command should have at least one parameter defined
        composeRCWrongParams(diCommand, diRespond, nParamCount);
        ret = HCACK_WRONG_PARAM;

        logOpEnd(g_szCLI_SEND, ret, false);
        return ret;
    }

    m_sCLI_SEND.clear();

    std::list<CDataItem> lstWrongParams;
    std::string sCPNAME;

    processCP(diCommand, sCPNAME);
    if(sCPNAME == "VALUE")
    {
        readSEMI_A(diCommand, m_sCLI_SEND);
    }
    else
    {
        //parameter is unknown
        addToRCWrongParamsList(sCPNAME, 1, lstWrongParams);
    }

    if(lstWrongParams.empty())
    {
        ret = onCmd_CLI_SEND();
    }
    else
    {
        fillRCWrongParamsList(lstWrongParams, diRespond);
        ret = HCACK_WRONG_PARAM;
    }

    logOpEnd(g_szCLI_SEND, ret, false);
    return ret;
}

unsigned char cgemD10Frm::onCmd_CLI_SEND()
{
    unsigned char ret = HCACK_D10_OTHER_ERR;

    try
    {
        if (m_pThCLI_SEND)
        {
            delete m_pThCLI_SEND;
            m_pThCLI_SEND = NULL;
        }

        m_pThCLI_SEND = new Thread(thCLI_SEND, this);
        ret = HCACK_DEFERRED_RUN;
    }
    catch(SyncErr& e) 
    {
        std::string sErrDesc;
        format(sErrDesc, "Error creating thCLI_SEND thread: %s", e.what());
        logErrr(sErrDesc.c_str());
    }

    return ret;
}

void* cgemD10Frm::thCLI_SEND(void* pvParam)
{
    cgemD10Frm* pThis = (cgemD10Frm*)pvParam;
    assert(pThis);

    pThis->CLI_SEND();

    return NULL;
}

void cgemD10Frm::CLI_SEND()
{
    try
    {
        opStatus(g_szCLI_SEND_BEGIN);
        D10Ctrl::getInstance()->sendCommand(m_sCLI_SEND, true);
        opStatus(g_szCLI_SEND_END);
    }
    catch(Exception& e) 
    {
        opFailed(g_szCLI_SEND_FAILED, NULL, g_szCLI_SEND_FAIL_VAR,
            e.getMessage());
    }
}

unsigned char cgemD10Frm::proc_CLI_GET_RESULT(const CDataItem& diCommand,
                                        CDataItem& diRespond)
{
    logOpStart(g_szCLI_GET_RESULT_BEGIN, false);

    unsigned char ret = HCACK_D10_OTHER_ERR;
    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    if(nParamCount != 1)
    {
        //this command should have at least one parameter defined
        composeRCWrongParams(diCommand, diRespond, nParamCount);
        ret = HCACK_WRONG_PARAM;

        logOpEnd(g_szCLI_GET_RESULT_BEGIN, ret, false);
        return ret;
    }

    m_sCLI_GET_RESULT.clear();

    std::list<CDataItem> lstWrongParams;
    std::string sCPNAME;

    processCP(diCommand, sCPNAME);
    if(sCPNAME == "VALUE")
    {
        readSEMI_A(diCommand, m_sCLI_GET_RESULT);
    }
    else
    {
        //parameter is unknown
        addToRCWrongParamsList(sCPNAME, 1, lstWrongParams);
    }

    if(lstWrongParams.empty())
    {
        ret = onCmd_CLI_GET_RESULT();
    }
    else
    {
        fillRCWrongParamsList(lstWrongParams, diRespond);
        ret = HCACK_WRONG_PARAM;
    }

    logOpEnd(g_szCLI_GET_RESULT_BEGIN, ret, false);
    return ret;
}

unsigned char cgemD10Frm::onCmd_CLI_GET_RESULT()
{
    unsigned char ret = HCACK_D10_OTHER_ERR;

    try
    {
        if (m_pThCLI_GET_RESULT)
        {
            delete m_pThCLI_GET_RESULT;
            m_pThCLI_GET_RESULT = NULL;
        }

        m_pThCLI_GET_RESULT = new Thread(thCLI_GET_RESULT, this);
        ret = HCACK_DEFERRED_RUN;
    }
    catch(SyncErr& e) 
    {
        std::string sErrDesc;
        format(sErrDesc, "Error creating thCLI_GET_RESULT thread: %s",e.what());
        logErrr(sErrDesc.c_str());
    }

    return ret;
}

void* cgemD10Frm::thCLI_GET_RESULT(void* pvParam)
{
    cgemD10Frm* pThis = (cgemD10Frm*)pvParam;
    assert(pThis);

    pThis->CLI_GET_RESULT();

    return NULL;
}

void cgemD10Frm::CLI_GET_RESULT()
{
    try
    {
        opStatus(g_szCLI_GET_RESULT_BEGIN);

        /*
        CSCCmdResult *result = dynamic_cast<CSCCmdResult*>(
            Helper::getInstance()->getCmdResult("Log Count",
            cscCmdData::CmdIntCollection));
        unsigned long count = result->getResult().at(0);
        delete result;
        */
        opStatus(g_szCLI_GET_RESULT_END);
    }
    catch(Exception& e) 
    {
        opFailed(g_szCLI_GET_RESULT_FAILED, NULL, 
            g_szCLI_GET_RESULT_FAIL_VAR, e.getMessage());
    }
}

void cgemD10Frm::setAlarm(const char* pszAlarmName)
{
    assert(pszAlarmName != NULL);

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
            pszAlarmName, true, true);
        if(!bRet)
        {
            logErrr("The Alarm is already set!");
            return;
        }

        //we can not add the alarm directly to alarms combo
        //since we are probably not in the main thread
        wxCommandEvent event(wxEVT_D10_ALARM_SET);
        event.SetString(pszAlarmName);
        AddPendingEvent(event);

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

void cgemD10Frm::setEvent(const char* pszEventName, bool bNote)
{
    assert(pszEventName != NULL);

    /*
    wxCommandEvent event(wxEVT_D10_EVENT_SET);
    event.SetString(pszEventName);
    event.SetInt(bNote);
    AddPendingEvent(event);
    */

    try
    {
        m_pCB->m_pfnEvent(m_pCB->m_pvCtx, pszEventName, bNote);
    }
    catch(CGEMErr& gErr)
    {
        logErrr(gErr.what());
    }
}

void cgemD10Frm::switchPS(eTSEMState newState)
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

void cgemD10Frm::switchPSBefore(eTSEMState newState)
{
    try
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
                //reset PP vars
                m_sPPID.clear();
                
                m_pCB->m_pfnSetVarValue(m_pCB->m_pvCtx,
                    "GemPPExecName", NULL, 0);

                m_pCB->m_pfnSetVarValue(m_pCB->m_pvCtx,
                    "TsemProcessProgramID", NULL, 0);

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
                m_pCB->m_pfnSetVarValue(m_pCB->m_pvCtx,
                    "GemPPExecName", m_sPPID.c_str(), m_sPPID.size());                        

                m_pCB->m_pfnSetVarValue(m_pCB->m_pvCtx, 
                    "TsemProcessProgramID", m_sPPID.c_str(), m_sPPID.size());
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
    catch(CGEMErr& e)
    {
        logErrr(e.what());
    }
}

void cgemD10Frm::switchPSAfter(eTSEMState newState)
{
    try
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
                //after STOP/ABORT it is possible that we have a set alarm, 
                //so the IDLE is a pass through state to IDLE_WITH_ALARMS
                if(m_pCB->m_pfnIsAnyAlarmSet(m_pCB->m_pvCtx))
                {
                    switchPS(IDLE_WITH_ALARMS);
                }
                else
                {
                    m_pCB->m_pfnARAMSChange(m_pCB->m_pvCtx, 
                            SBY_WAIT_PP_LOAD, false);
                }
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
    catch(CGEMErr& e)
    {
        logErrr(e.what());
    }
}

bool cgemD10Frm::getARAMSCode(const char* pszRequestedCode, char* pszEqCode)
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

wxSizer* cgemD10Frm::InitView(wxWindow* parent, bool bFit, bool bSetSizer)
{
    wxBoxSizer* item0 = new wxBoxSizer(wxVERTICAL);

    wxFlexGridSizer* item1 = new wxFlexGridSizer(1, 0, 0);
    item1->AddGrowableCol(0);
    item1->AddGrowableRow(0);
    item1->AddGrowableRow(1);

    wxStaticBox* item3 = new wxStaticBox(parent, -1, 
        wxT("Process State"));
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

    wxStaticBox* item7 = new wxStaticBox(parent, -1, wxT("Control panel"));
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

    /*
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
    */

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

    m_txtLog = new wxTextCtrl( parent, ID_TEXTCTRL_LOG, 
        wxT(""), wxDefaultPosition, wxSize(80,166), 
        wxTE_MULTILINE|wxTE_READONLY );

    m_txtLog->SetName( wxT("m_txtLog") );
    item38->Add( m_txtLog, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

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
