#ifndef cgemD10Dlg_h_included
#define cgemD10Dlg_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       cgemD10Frm.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        11/7/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    cgemD10 dialog window.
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

#include "D10Ctrl.h"
#include "D10RemInHandler.h"
#include "CSCRemoteException.h"
#include "CscDmdApi.h"

const char PRD_LOADING[]                    = "10A0";
const char PRD_TESTING[]                    = "10A1";
const char PRD_CLEANUP[]                    = "10A2";
const char SBY[]                            = "2000";
const char SBY_WAIT_PP_LOAD[]               = "20A0";
const char SBY_WAIT_RESUME[]                = "20A1";
const char SBY_WAIT_TESTING[]               = "20A2";
const char UDT[]                            = "5000";

const char g_szSTART_EXEC[]                 = "START-EXEC";
const char g_szSTOP_EXEC[]                  = "STOP-EXEC";
const char g_szPP_SELECT[]                  = "PP-SELECT";
const char g_szSTOP[]                       = "STOP";
const char g_szABORT[]                      = "ABORT";
const char g_szSTART[]                      = "START";
const char g_szPAUSE[]                      = "PAUSE";
const char g_szRESUME[]                     = "RESUME";
const char g_szDEFINE_DATALOG_PLAN[]        = "DEFINE-DATALOG-PLAN";
const char g_szCLI_SEND[]                   = "CLI-SEND";

const char g_szSTART_EXEC_BEGIN[]           = "STARTEXEC-BEGIN";
const char g_szSTART_EXEC_END[]             = "STARTEXEC-END";
const char g_szSTART_EXEC_FAILED[]          = "STARTEXEC-FAILED";

const char g_szPP_SELECT_BEGIN[]            = "PPSELECT-BEGIN";
const char g_szPP_SELECT_END[]              = "PPSELECT-END";
const char g_szPP_SELECT_FAILED[]           = "PPSELECT-FAILED";

const char g_szSTOP_BEGIN[]                 = "STOP-BEGIN";
const char g_szSTOP_END[]                   = "STOP-END";
const char g_szSTOP_FAILED[]                = "STOP-FAILED";

const char g_szABORT_BEGIN[]                = "ABORT-BEGIN";
const char g_szABORT_END[]                  = "ABORT-END";
const char g_szABORT_FAILED[]               = "ABORT-FAILED";

const char g_szSTART_BEGIN[]                = "START-BEGIN";
const char g_szSTART_END[]                  = "START-END";
const char g_szSTART_FAILED[]               = "START-FAILED";

const char g_szPAUSE_BEGIN[]                = "PAUSE-BEGIN";
const char g_szPAUSE_END[]                  = "PAUSE-END";
const char g_szPAUSE_FAILED[]               = "PAUSE-FAILED";

const char g_szRESUME_BEGIN[]               = "RESUME-BEGIN";
const char g_szRESUME_END[]                 = "RESUME-END";
const char g_szRESUME_FAILED[]              = "RESUME-FAILED";

const char g_szCLI_SEND_BEGIN[]             = "CLI-SEND-BEGIN";
const char g_szCLI_SEND_END[]               = "CLI-SEND-END";
const char g_szCLI_SEND_FAILED[]            = "CLI-SEND-FAILED";
const char g_szCLI_SEND_FAIL_VAR[]          = "D10CLISendStatus";

const char g_szCLI_GET_RESULT_BEGIN[]       = "CLI-GET-RESULT-BEGIN";
const char g_szCLI_GET_RESULT_END[]         = "CLI-GET-RESULT-END";
const char g_szCLI_GET_RESULT_FAILED[]      = "CLI-GET-RESULT-FAILED";
const char g_szCLI_GET_RESULT_FAIL_VAR[]    = "D10CLIGetResult";

const char g_szD10_EXCEPTION_VAR[]          = "D10ExceptionDescription";

const char g_szDUT_RESULT[]                 = "DUTResult";

const char g_szLOT_START[]                  = "LOT-START";
const char g_szWAFER_START[]                = "WAFER-START";
const char g_szLOT_END[]                    = "LOT-END";
const char g_szWAFER_END[]                  = "WAFER-END";

const int ID_TEXT_STATUS                    = 10000;
const int ID_BUTTON_START_EXEC              = 10001;
const int ID_BUTTON_STOP_EXEC               = 10002;
const int ID_TEXT                           = 10003;
const int ID_CHOICE_PPID                    = 10004;
const int ID_BUTTON_LOAD_PROG               = 10005;
const int ID_BUTTON_START                   = 10006;
const int ID_BUTTON_STOP                    = 10007;
const int ID_BUTTON_ABORT                   = 10008;
const int ID_BUTTON_PAUSE                   = 10009;
const int ID_BUTTON_RESUME                  = 10010;
const int ID_GAUGE_TEST_PTOG                = 10011;
const int ID_CHOICE_ALARMS                  = 10012;
const int ID_BUTTON_ALARM_CLEAR             = 10013;
const int ID_TEXTCTRL_OPERATOR_ID           = 10014;
const int ID_BUTTON_SET_OPERATOR_ID         = 10015;
const int ID_TEXTCTRL_LOT_ID                = 10016;
const int ID_BUTTON_SET_LOT_ID              = 10017;
const int ID_BUTTON_CLEAR_LOG               = 10018;
const int ID_TEXTCTRL_LOG                   = 10019;

DECLARE_LOCAL_EVENT_TYPE(wxEVT_D10_UPDATE_STATUS, -1)
DECLARE_LOCAL_EVENT_TYPE(wxEVT_D10_LOG_INFO, -1)
DECLARE_LOCAL_EVENT_TYPE(wxEVT_D10_LOG_WARN, -1)
DECLARE_LOCAL_EVENT_TYPE(wxEVT_D10_LOG_ERRR, -1)
DECLARE_LOCAL_EVENT_TYPE(wxEVT_D10_UPDATE_PPID_LIST, -1)
DECLARE_LOCAL_EVENT_TYPE(wxEVT_D10_HOST_SET_EC, -1)
DECLARE_LOCAL_EVENT_TYPE(wxEVT_D10_ALARM_SET, -1)
DECLARE_LOCAL_EVENT_TYPE(wxEVT_D10_EVENT_SET, -1)

struct  cgemCB;
class   cgemD10Cfg;
class   CDataItem;

class cgemD10Frm : public wxFrame
{
friend class D10Ctrl;
public:

    /**
    * Host command acknowledge extended (D10) codes
    */
    enum eHCACK_D10
    {
        /**
        * Acknowledge, OK
        */
        HCACK_D10_OK = cgem::HCACK_OK,

        /**
        * Connection Lost Exception
        */
        HCACK_D10_DISCONNECTED = cgem::HCACK_OTHER + 1,

        /**
        * Connection Lost Exception
        */
        HCACK_D10_CONN_LOST = cgem::HCACK_OTHER + 2,

        /**
        * Socket Error Exception
        */
        HCACK_D10_SOCK_ERR = cgem::HCACK_OTHER + 3,

        /**
        * Exception
        */
        HCACK_D10_EXCEPTION = cgem::HCACK_OTHER + 4,

        /**
        * Job file parse error
        */
        HCACK_D10_JOB_ERR = cgem::HCACK_OTHER + 5,

        /**
        * Invalid argument error
        */
        HCACK_D10_INVALID_ARG_ERR = cgem::HCACK_OTHER + 6,

        /**
        * Not connected error
        */
        HCACK_D10_NOT_CONNECTED_ERR = cgem::HCACK_OTHER + 7,

        /**
        * Test executive error
        */
        HCACK_D10_TEST_EXECUTIVE_ERR = cgem::HCACK_OTHER + 8,

        /**
        * Test executive busy
        */
        HCACK_D10_TEST_EXECUTIVE_BUSY = cgem::HCACK_OTHER + 9,

        /**
        * Other Error
        */
        HCACK_D10_OTHER_ERR = cgem::HCACK_OTHER + 10,
    };
       
    static cgemD10Frm* createInstance(const cgemCB* pCB, cgemD10Cfg* pCFG, 
        TSEMProcessState* pPS, const wxString& title, const wxPoint& pos, 
        const wxSize& size, long style = wxDEFAULT_FRAME_STYLE)
    {
        if(!m_instance)
        {
            m_instance = new cgemD10Frm(pCB, pCFG, pPS, title, 
                pos, size, style);
        }
        return m_instance;
    }
    
    static cgemD10Frm* getInstance()
    {
        return m_instance;
    }

    static void destroyInstance(cgemD10Frm* inst)
    {
        delete m_instance;
        m_instance = NULL;
    }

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

    unsigned char proc_START(const CDataItem& diCommand, 
        CDataItem& diRespond);

    unsigned char proc_PAUSE(const CDataItem& diCommand, 
        CDataItem& diRespond);

    unsigned char proc_RESUME(const CDataItem& diCommand, 
        CDataItem& diRespond);

    unsigned char proc_SET_DATALOG_VALUES(const CDataItem& diCommand, 
        CDataItem& diRespond);

    unsigned char proc_SET_USER_DATALOG_VALUES(const CDataItem& diCommand, 
        CDataItem& diRespond);

    unsigned char proc_CLI_SEND(const CDataItem& diCommand, 
        CDataItem& diRespond);

    unsigned char proc_CLI_GET_RESULT(const CDataItem& diCommand, 
        CDataItem& diRespond);

    bool getARAMSCode(const char* pszRequestedCode,
        char* pszEqCode);

    bool isAbortCalled()
    {
        return m_bAbortCalled;
    }

    static const char* getHCACK_D10_Desc(eHCACK_D10 HCACK)
    {
        if (HCACK == HCACK_D10_OK)
        {
            return "OK";
        }
        else if (HCACK == HCACK_D10_DISCONNECTED)
        {
            return "the tester is disconnected";
        }
        else if (HCACK == HCACK_D10_CONN_LOST)
        {
            return "connection with tester is lost";
        }
        else if (HCACK == HCACK_D10_SOCK_ERR)
        {
            return "connection with tester socket error";
        }
        else if (HCACK == HCACK_D10_NOT_CONNECTED_ERR)
        {
            return "connection with tester is not established";
        }
        else if (HCACK == HCACK_D10_TEST_EXECUTIVE_ERR)
        {
            return "test executive error";
        }
        else if (HCACK == HCACK_D10_EXCEPTION)
        {
            return "tester specific exception has been thrown";
        }
        else
        {
            return "other tester specific error";
        }
    }

    static bool isManualRobot(const std::string& sRobotType)
    {
        #ifdef WIN32
            return ::_strnicmp(sRobotType.c_str(), "manual", 6) == 0
                ? true : false;
        #else
            return ::strncasecmp(sRobotType.c_str(), "manual", 6) == 0
                ? true : false;
        #endif
    }

    static bool isManualSingleStepRobot(const std::string& sRobotType)  
    {
        #ifdef WIN32
            return ::_stricmp(sRobotType.c_str(), "manual") == 0 
                ? true : false;
        #else
            return ::strcasecmp(sRobotType.c_str(), "manual") == 0 
                ? true : false;
        #endif
    }

    static bool isManualContinousRobot(const std::string& sRobotType)
    {
        #if WIN32
            return ::_strnicmp(sRobotType.c_str(), "manual cont", 11) == 0
                ? true : false;
        #else
            return ::strncasecmp(sRobotType.c_str(), "manual cont", 11) == 0
                ? true : false;
        #endif
    }
            
protected:

    cgemD10Frm(const cgemCB* pCB, cgemD10Cfg* pCFG, TSEMProcessState* pPS,
        const wxString& title, const wxPoint& pos, 
        const wxSize& size, 
        long style = wxDEFAULT_FRAME_STYLE);
    virtual ~cgemD10Frm();

    unsigned char onCmd_START_EXEC();
    void START_EXEC();

    unsigned char onCmd_STOP_EXEC();

    unsigned char onCmd_PP_SELECT(const char* pszPPID);

    unsigned char onCmd_STOP();

    unsigned char onCmd_ABORT();

    unsigned char onCmd_START();
    
    unsigned char onCmd_PAUSE();

    unsigned char onCmd_RESUME();

    unsigned char onCmd_SET_DATALOG_VALUES(const std::map<std::string,
        std::string>& datalogValues);

    unsigned char onCmd_SET_USER_DATALOG_VALUES(const std::map<std::string,
        std::string>& datalogValues);

    unsigned char onCmd_CLI_SEND();
    void CLI_SEND();

    unsigned char onCmd_CLI_GET_RESULT();
    void CLI_GET_RESULT();

private:
    DECLARE_CLASS(cgemD10Frm)
    // any class wishing to process wxWindows events must use this macro
    DECLARE_EVENT_TABLE()

    void onHide(wxCommandEvent& event);
    void onOptions(wxCommandEvent& event);
    void onUpdateStatus(wxCommandEvent& event);
    void onLogInfo(wxCommandEvent& event);
    void onLogWarn(wxCommandEvent& event);
    void onLogErrr(wxCommandEvent& event);
    void onUpdatePPIDList(wxCommandEvent& event);
    void onHostSetECAfter(wxCommandEvent& event);
    void onAlarmSet(wxCommandEvent& event);
    void onEventSet(wxCommandEvent& event);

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

    wxSizer* InitView(wxWindow* parent, bool bFit = true, 
        bool bSetSizer = true);
    void initAlarmsWnd();
    void initPPIDWnd();
    void initVarsWnd();
    void outputToLogWnd(const cgem::LogItem* pLogItem);

    void updateStatus(const char* pszStatus);

    int  parsePP(const char* pszPPID);
    void parseJob(const char* pszJob);
    
    void setAlarm(const char* pszAlarmName);
    void setEvent(const char* pszEventName, bool bNote = true);

    void switchPS(eTSEMState newState);
    void switchPSBefore(eTSEMState newState);
    void switchPSAfter(eTSEMState newState);

    void warnHCACKErr(const char* pszCmdName, unsigned char HCACK);
    void warnHCACKRemote(const char* pszCmdName);

    void logOpStart(const char* pszCMD, bool bLocal = true);
    void logOpEnd(const char* pszCMD, unsigned char HCACK, 
        bool bLocal = true);

    void opStatus(const char* pszStatus, bool bNote = true);
    void opFailed(const char* pszFailEventName, 
        const char* pszAlarmName, 
        const char* pszFailStatusVarName, 
        const std::string& sFailStatusVarValue);
    
    void disconnectEquip();

    void updateDUTResults(const std::list<CSC::Datalog::DeviceResultRecord>& 
        lstResults);
    
    static void* thSTART_EXEC(void* pvParam);

    static void* thCLI_SEND(void* pvParam);

    static void* thCLI_GET_RESULT(void* pvParam);

    

    enum 
    {
        PP_OK = 0,
        PP_VALIDATE_ERR, 
        PP_DATA_GET_ERR, 
        PP_NOT_EXIST_ERR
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
    wxTextCtrl* m_txtLog;

    static cgemD10Frm* m_instance;

    bool m_bClosePermit;
    const cgemCB* m_pCB;
    cgemD10Cfg* m_pCFG;
    TSEMProcessState* m_pPS;

    cgem::LogCollector m_log;
    
    amcl::mt::Mutex m_mutQuit;
    amcl::mt::Event m_evtQuit;

    bool m_bQuit;
    bool m_bDlgOpen;
    bool m_bStopExecCalled;
    bool m_bAbortCalled;
    
    amcl::mt::Thread* m_pThStartExec;
    amcl::mt::Thread* m_pThCLI_SEND;
    amcl::mt::Thread* m_pThCLI_GET_RESULT;

    wxString m_sPPID;
    wxString m_sPPVersion;
    wxString m_sJobFileName;
    wxString m_sJobFile;
    wxString m_sJobPath;

    std::string m_sCLI_SEND;
    std::string m_sCLI_GET_RESULT;
    
    wxThread* m_thRemInHandler;
};

#endif // #ifndef cgemD10Dlg_h_included
