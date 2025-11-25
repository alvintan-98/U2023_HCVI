#ifndef cgemSIMDlg_h_included
#define cgemSIMDlg_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       cgemSIMFrm.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        11/7/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    cgemSIM dialog window.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           11/7/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "LogCollector.h"
#include "cgem.h"
#include "amcl_threads.h"
#include "TSEMProcessState.h"
#include "MemPool.h"
#include "TSEMResults.h"

const int ID_TEXT_STATUS            = 10000;
const int ID_BUTTON_START_EXEC      = 10001;
const int ID_BUTTON_STOP_EXEC       = 10002;
const int ID_TEXT                   = 10003;
const int ID_CHOICE_PPID            = 10004;
const int ID_BUTTON_LOAD_PROG       = 10005;
const int ID_BUTTON_START           = 10006;
const int ID_BUTTON_STOP            = 10007;
const int ID_BUTTON_ABORT           = 10008;
const int ID_BUTTON_PAUSE           = 10009;
const int ID_BUTTON_RESUME          = 10010;
const int ID_GAUGE_TEST_PTOG        = 10011;
const int ID_CHOICE_ALARMS          = 10012;
const int ID_BUTTON_ALARM_CLEAR     = 10013;
const int ID_TEXTCTRL_OPERATOR_ID   = 10014;
const int ID_BUTTON_SET_OPERATOR_ID = 10015;
const int ID_TEXTCTRL_LOT_ID        = 10016;
const int ID_BUTTON_SET_LOT_ID      = 10017;
const int ID_BUTTON_CLEAR_LOG       = 10018;
const int ID_LISTCTRL_LOG           = 10019;

DECLARE_LOCAL_EVENT_TYPE(wxEVT_SIM_UPDATE_STATUS, -1)
DECLARE_LOCAL_EVENT_TYPE(wxEVT_SIM_LOG_INFO, -1)
DECLARE_LOCAL_EVENT_TYPE(wxEVT_SIM_LOG_WARN, -1)
DECLARE_LOCAL_EVENT_TYPE(wxEVT_SIM_LOG_ERRR, -1)
DECLARE_LOCAL_EVENT_TYPE(wxEVT_SIM_UPDATE_PPID_LIST, -1)
DECLARE_LOCAL_EVENT_TYPE(wxEVT_SIM_HOST_SET_EC, -1)
DECLARE_LOCAL_EVENT_TYPE(wxEVT_SIM_ALARM_SET, -1)

class   wxListCtrl;

struct  cgemCB;
class   cgemSIMCfg;
class   CDataItem;

struct  TSEMDLPlan;
class   TSEMDLPlans;

class cgemSIMFrm : public wxFrame
{
public:
    
    cgemSIMFrm(const cgemCB* pCB, cgemSIMCfg* pCFG, TSEMProcessState* pPS,
        const wxString& title, const wxPoint& pos, 
        const wxSize& size, 
        long style = wxDEFAULT_FRAME_STYLE);
    virtual ~cgemSIMFrm();

    void setCloseFlag(bool bAllow)
    {
        m_bClosePermit = bAllow;
    }

    bool canClose() const
    {
        return !m_bDlgOpen;
    }

    void logErrr(const char* pszMessage);
    void logInfo(const char* pszMessage, bool bShowMsgBox = false);
    void logWarn(const char* pszMessage, bool bShowMsgBox = false);

    bool goRemote();
    bool goLocal();

    void updatePPIDList();

    unsigned char hostSetECBefore(const char* pszVarName, const void* pValue);
    void hostSetECAfter(const char* pszVarName, const void* pValue);

    unsigned char proc_START_EXEC(const CDataItem& diCommand, 
        CDataItem& diRespond);

    unsigned char proc_STOP_EXEC(const CDataItem& diCommand, 
        CDataItem& diRespond);

    unsigned char proc_PP_SELECT(const CDataItem& diCommand, 
        CDataItem& diRespond);

    unsigned char proc_STOP(const CDataItem& diCommand, 
        CDataItem& diRespond);

    unsigned char proc_ABORT(const CDataItem& diCommand, 
        CDataItem& diRespond);

    unsigned char proc_DEFINE_DATALOG_PLAN(const CDataItem& diCommand, 
        CDataItem& diRespond);

    unsigned char proc_START(const CDataItem& diCommand, 
        CDataItem& diRespond);

    unsigned char proc_PAUSE(const CDataItem& diCommand, 
        CDataItem& diRespond);

    unsigned char proc_RESUME(const CDataItem& diCommand, 
        CDataItem& diRespond);

    bool getARAMSCode(const char* pszRequestedCode,
        char* pszEqCode);

protected:
    unsigned char onCmd_START_EXEC();
    void START_EXEC();

    unsigned char onCmd_STOP_EXEC();
    void STOP_EXEC();

    unsigned char onCmd_PP_SELECT(const char* pszPPID,
        const std::list<SECS_U4>& lstSites);
    void PP_SELECT(const char* pszPPID, const std::list<SECS_U4>& lstSites);
    int PP_SELECT_before(const char* pszPPID, 
        const std::list<SECS_U4>& lstSites);

    void PP_SELECT_after(const char* pszPPID, 
        const std::list<SECS_U4>& lstSites);

    unsigned char onCmd_STOP();
    void STOP();

    unsigned char onCmd_ABORT();
    void ABORT();

    unsigned char onCmd_DEFINE_DATALOG_PLAN(const TSEMDLPlan& dlPlan);

    unsigned char onCmd_START(const TSEMDLPlan& dlPlan, 
        const std::list<SECS_U4>& lstSites);
    void START();
    void PerformTest();
    void PerformDUTsTest(size_t nMode, size_t nWaferNum, size_t nTouchDown);

    unsigned char onCmd_PAUSE();
    void PAUSE();

    unsigned char onCmd_RESUME();
    void RESUME();

    void proc_DATALOGDATASETS(std::list<CDataItem>& lstWrongParams, 
        const std::string& sCPNAME, const CDataItem& diCommand, 
        TSEMDLPlan& dlPlan);

    void proc_DATALOGPLANNAME(std::list<CDataItem>& lstWrongParams, 
        const std::string& sCPNAME, const CDataItem& diCommand, 
        TSEMDLPlan& dlPlan);

    void proc_DATALOGBYTESTYPE(std::list<CDataItem>& lstWrongParams, 
        const std::string& sCPNAME, const CDataItem& diCommand, 
        TSEMDLPlan& dlPlan);

    void proc_DATALOGBYTESID(std::list<CDataItem>& lstWrongParams, 
        const std::string& sCPNAME, const CDataItem& diCommand, 
        TSEMDLPlan& dlPlan);

    void proc_DATALOGOPTION(std::list<CDataItem>& lstWrongParams, 
        const std::string& sCPNAME, const CDataItem& diCommand, 
        TSEMDLPlan& dlPlan);

    void proc_SITELIST(std::list<CDataItem>& lstWrongParams, 
        const std::string& sCPNAME, const CDataItem& diCommand, 
        std::list<SECS_U4>& lstSites);

private:
    DECLARE_CLASS(cgemSIMFrm)
    // any class wishing to process wxWindows events must use this macro
    DECLARE_EVENT_TABLE()

    void onHide(wxCommandEvent& event);
    void onOptions(wxCommandEvent& event);
    void onUpdateStatus(wxCommandEvent& event);
    void onLogInfo(wxCommandEvent& event);
    void onLogWarn(wxCommandEvent& event);
    void onLogErrr(wxCommandEvent& event);
    void onCtrlMode(wxCommandEvent& event);
    void onUpdatePPIDList(wxCommandEvent& event);
    void onHostSetECAfter(wxCommandEvent& event);
    void onAlarmSet(wxCommandEvent& event);

    void onTimerLog(wxTimerEvent& event);
    void onCloseWindow(wxCloseEvent& event);
    
    void onButtonSTART_EXEC(wxCommandEvent& event);
    void onButtonSTART_EXEC_UPDATE(wxUpdateUIEvent& event);

    void onButtonSTOP_EXEC(wxCommandEvent& event);
    void onButtonSTOP_EXEC_UPDATE(wxUpdateUIEvent& event);

    void onButtonPP_SELECT(wxCommandEvent& event);
    void onButtonPP_SELECT_UPDATE(wxUpdateUIEvent& event);

    void onChoicePPID_UPDATE(wxUpdateUIEvent& event);

    void onButtonSTOP(wxCommandEvent& event);
    void onButtonSTOP_UPDATE(wxUpdateUIEvent& event);

    void onButtonABORT(wxCommandEvent& event);
    void onButtonABORT_UPDATE(wxUpdateUIEvent& event);

    void onButtonSTART(wxCommandEvent& event);
    void onButtonSTART_UPDATE(wxUpdateUIEvent& event);

    void onButtonPAUSE(wxCommandEvent& event);
    void onButtonPAUSE_UPDATE(wxUpdateUIEvent& event);

    void onButtonRESUME(wxCommandEvent& event);
    void onButtonRESUME_UPDATE(wxUpdateUIEvent& event);
  
    void onButtonAlarmClear(wxCommandEvent& event);

    void onButtonSetOperID(wxCommandEvent& event);
    void onButtonSetLotID(wxCommandEvent& event);
    
    void onButtonClearLog(wxCommandEvent& event);
    void onButtonClearLog_UPDATE(wxUpdateUIEvent& event);

    wxSizer* InitView(wxWindow* parent, bool bFit = true, 
        bool bSetSizer = true);
    void initLogWnd();
    void initAlarmsWnd();
    void initPPIDWnd();
    void initVarsWnd();
    void outputToLogWnd(const cgem::LogItem* pLogItem);

    void updateStatus(const char* pszStatus);

    int  parsePP(const char* pszPPID);
    
    void setAlarm(const char* pszAlarmName);

    void switchPS(eTSEMState newState);
    void switchPSBefore(eTSEMState newState);
    void switchPSAfter(eTSEMState newState);

    void warnHCACKErr(const char* pszCmdName, unsigned char HCACK);
    void warnHCACKRemote(const char* pszCmdName);

    void logOpStart(const char* pszCMD, bool bLocal = true);
    void logOpEnd(const char* pszCMD, unsigned char HCACK, 
        bool bLocal = true);
    void logOpStatus(const char* pszStatus, bool bNote = true);

    bool isSiteListValid(const std::list<SECS_U4>& lstSites) const;

    int waitForOpComplete(unsigned int uiTimeout);
    bool canContinueOp();
    bool canContinueSTOP();
    bool canContinuePPSELECT();
    bool canContinuePAUSE();
    bool canContinueRESUME();

    void updateBinData(const TSEMBinData& binData);
    
    static void* thSTART_EXEC(void* pvParam);
    static void* thSTOP_EXEC(void* pvParam);
    static void* thPP_SELECT(void* pvParam);
    static void* thSTOP(void* pvParam);
    static void* thABORT(void* pvParam);
    static void* thSTART(void* pvParam);
    static void* thPAUSE(void* pvParam);
    static void* thRESUME(void* pvParam);


    enum 
    {
        PP_OK = 0,
        PP_VALIDATE_ERR, 
        PP_DATA_GET_ERR, 
        PP_NOT_EXIST_ERR,
        PP_UNKNOWN_ERR
    };

    enum 
    {
        WT_OK,
        WT_QUIT,
        WT_TIMEOUT
    };
    
    wxTimer* m_pTimerLog;
    wxStaticText* m_statStatus;
    wxButton* m_btnStartExec;
    wxButton* m_btnStopExec;
    wxChoice* m_cboPPID;
    wxButton* m_btnLoadProg;
    wxButton* m_btnStart;
    wxButton* m_btnStop;
    wxButton* m_btnAbort;
    wxButton* m_btnPause;
    wxButton* m_btnResume;
    wxChoice* m_cboAlarms;
    wxButton* m_btnAlarmSet;
    wxButton* m_btnAlarmClear;
    wxTextCtrl* m_txtOperatorID;
    wxButton* m_btnSetOperatorID;
    wxTextCtrl* m_txtLotID;
    wxButton* m_btnSetLotID;
    wxButton* m_btnClearLog;
    wxListCtrl* m_lstLog;

    bool m_bClosePermit;
    const cgemCB* m_pCB;
    cgemSIMCfg* m_pCFG;
    TSEMProcessState* m_pPS;
    TSEMDLPlans* m_pDLPlans;

    cgem::LogCollector m_log;

    amcl::mt::BinSem m_semQuit;
    amcl::mt::Mutex m_mutQuit;
    amcl::mt::Event m_evtQuit;
    amcl::mt::Mutex m_mutOp;

    bool m_bQuit;
    bool m_bPause;
    bool m_bAbort;
    bool m_bStop;
    bool m_bTesting;
    bool m_bDlgOpen;
    bool m_bStopExecCalled;
    
    amcl::mt::Thread* m_pThStartExec;
    amcl::mt::Thread* m_pThStopExec;
    amcl::mt::Thread* m_pThPPSelect;
    amcl::mt::Thread* m_pThStop;
    amcl::mt::Thread* m_pThAbort;
    amcl::mt::Thread* m_pThStart;
    amcl::mt::Thread* m_pThPause;
    amcl::mt::Thread* m_pThResume;

    wxString m_sPPID;
    wxString m_sPPVersion;

    amcl::mt::Mutex m_mutSites;
    std::list<SECS_U4> m_lstDefaultSites;
    std::list<SECS_U4> m_lstPPSelectSites;
    std::list<SECS_U4> m_lstStartSites;

    MemPoolFixed<TSEMBinData>* m_pPoolBinData;
};

#endif // #ifndef cgemSIMDlg_h_included
