#ifndef __CGEM_EVXA_COMMAND_PROCESSOR__H__
#define __CGEM_EVXA_COMMAND_PROCESSOR__H__

//-----------------------------------------------------------------------------
//
//  Workfile:                   cgemCmdProcessor.h 
//
//  Adapted from CGEM file:     cgemSIMFrm.h
//-----------------------------------------------------------------------------
//
//  Copyright(c)    LTX-Credence
//
//  Created:        Sep 14, 2012
//
//  Author:         Adapted by Andtanik Araratyan forom Armen Margaryan
//
//  Description:    Cgem host command processor.
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           11/7/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission of cgemSIMFrm.h in CGEM.
//
//  Date:           Sep 14, 2012
//  Author:         Andranik Araratyan
//  Comment:        The first goal was to strip command processing functionality from cgemSimFrm
//                  class, which was wxWidgets' window.
//                  
//-----------------------------------------------------------------------------


#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "libcgemIF.h"
#include "TSEMResults.h"
#include "TSEMDLPlans.h"
#include "TSEMProcessState.h"
#include "CgemCfg.h"
#include "secsapi.h"
#include "LogCollector.h"
#include "EquipCtrl.h"
#include <list>
#include "evxa/EVX_Types.hxx"
#include "evxa/alarms_def.hxx"
#include <cassert>

class cgemEvxaEvent;

// Later these macros should be moved to the core/cgem/common area as
// they can be used by any cgem derived object. For now putting here
// so the evxa cgem client can use them.
#ifndef cgemASSERT
    #if (defined(USE_ASSERT) && defined(DEBUG))
       #define cgemASSERT(x)  assert(x)
    #else
       #define cgemASSERT(x)  if (!(x)) return;
    #endif
#endif

#ifndef cgemASSERT_r
    #if (defined(USE_ASSERT) && defined(DEBUG))
       #define cgemASSERT_r(x, r)  assert(x)
    #else
       #define cgemASSERT_r(x, r)  if (!(x)) return r;
    #endif
#endif


class cgemCommandProcessor
{
    virtual ~cgemCommandProcessor();
public:
	enum EndState
	{
		statePassed = 0,
		stateFailed = 1,
		stateAborted = 3
	};

    cgemCommandProcessor(const cgemCB* pCB, cgemCfg* pCFG, TSEMProcessState* pPS, const char* szTitle);
    void Destroy() {  delete this; }

    static cgemCommandProcessor* GetInstancePtr() {  return m_pThis; }

    void logErr(const char* pszMessage);
    void logInfo(const char* pszMessage, bool bShowMsgBox = false);
    void logWarn(const char* pszMessage, bool bShowMsgBox = false);

    bool goRemote();
    bool goLocal();
    bool tellTheTesterToUpdateStates();

    // Returns Gem time difference with local time (in seconds)
    // To adjust use: Tgem = Tlocal + GetGemTimeDifference();
    long long GetGemTimeDifference();

    // Returns tm* to local 'now' adjusted for Gem time.
    // If milliseconds precision required it can be returned in pMilliSeconds
    struct tm* GetGemTime(struct tm& buffer, int* pMilliSeconds = NULL); 

    void EvtStdfCreated(const char* szStdfFile, const char* szStdfWorkingFile);
    void EvtStdfClosed(const char* szStdfFile, const char* szStdfWorkingFile);

    unsigned char proc_START_EXEC(const CDataItem& diCommand, CDataItem& diRespond);

//    unsigned char proc_STOP_EXEC(const CDataItem& diCommand, CDataItem& diRespond);

    int validateLoading(const char* someName);
    unsigned char proc_PP_SELECT(const CDataItem& diCommand, CDataItem& diRespond);
    void EvtPP_SELECT_Done(const char* szProgName)  {  OnPP_SELECT_Done(szProgName, statePassed, false);  }

    unsigned char proc_PP_UPDATE(const CDataItem& diCommand, CDataItem& diRespond);
    void EvtPP_UPDATE_Done(int state);

    void EvtPP_UPDATE_Begin(bool bSuccess) {  PP_UPDATE_Started();  }

    unsigned char proc_STOP(const CDataItem& diCommand, CDataItem& diRespond);
    void EvtStopping();
    void EvtSTOP_Done()  {  OnSTOP_Done(true);  }

    unsigned char proc_ABORT_LOAD(const CDataItem& diCommand, CDataItem& diRespond);

//    unsigned char proc_DEFINE_DATALOG_PLAN(const CDataItem& diCommand, CDataItem& diRespond);

    unsigned char proc_START(const CDataItem& diCommand, CDataItem& diRespond);
    void EvtEndOfTest();
    void EvtDieTest_Start();

    unsigned char proc_LOT_START(const CDataItem& diCommand, CDataItem& diRespond);
    unsigned char proc_END_LOT(const CDataItem& diCommand, CDataItem& diRespond);
    bool EvtLotChange(bool isStarted, const std::string& lotID);

    unsigned char proc_PAUSE(const CDataItem& diCommand, CDataItem& diRespond);
    bool EvtPause(bool isPaused);

    unsigned char proc_RESUME(const CDataItem& diCommand, CDataItem& diRespond);

    unsigned char proc_RESET(const CDataItem& diCommand, CDataItem& diRespond);
    void EvtRESET(); // <-- Check if obsolete
    void EvtRESET_Done()  {   OnRESET_Done(true);  }

    unsigned char proc_RESTART_TESTER(const CDataItem& diCommand, CDataItem& diRespond);

    unsigned char proc_OPEN_STDF(const CDataItem& diCommand, CDataItem& diRespond);
    unsigned char proc_CLOSE_STDF(const CDataItem& diCommand, CDataItem& diRespond);

//    bool getARAMSCode(const char* pszRequestedCode, char* pszEqCode);

    unsigned char proc_SHUT_DOWN(const CDataItem& diCommand, CDataItem& diRespond);

    unsigned char proc_LOCAL(const CDataItem& diCommand, CDataItem& diRespond);


    enum POLLING_STATE
    {
        RS_STOPPED,
        RS_STARTED,
        RS_STOPPING,
        RS_STARTING
    };

    unsigned char proc_START_POLLING(const CDataItem& diCommand, CDataItem& diRespond);
    #if 0 // STOP POLLING
    unsigned char proc_STOP_POLLING(const CDataItem& diCommand, CDataItem& diRespond);
    #endif
    void EvtRobotStateChange(POLLING_STATE bNewState);
    POLLING_STATE GetCurrentRobotPollingState() {  return m_currRoboPollingState;  }


//    unsigned char proc_SINGLE_START(const CDataItem& diCommand, CDataItem& diRespond); // <-- Excluded when implemented technichal intervention

    void EvtWaferStart();
    void EvtWaferEnd();
    void EvtRestartTesterEnd()  {  if(m_RestartTesterBegin) OnRESTART_TESTER_Done(true);  }
    void EvtRestartTesterStart(bool bCallTester) {  DoRESTART_TESTER(bCallTester);  }

    bool ProcessEvent(cgemEvxaEvent* pEvent);

    void onTimerLog();

    enum
    {
        PENDING_NONE,
        PENDING_DIE_TEST,
        PENDING_LOT_TEST
    };

    int getPendingExec() const {  return m_pendingExec; }
//    bool IsSingleStartInProgress() const {  return m_bSingleStartInProgress;  }
//    bool IsInLot() const { return (PENDING_LOT_TEST == m_pendingExec); }

    void initTesterState();

    bool getPPList(std::list<std::string>& recipeList);
    bool getPPBody(const std::string& ppid, std::string& ppBody);
    bool addPP(const std::string& ppid, const std::string& ppBody);
    bool removePP(const std::string& ppid);
    bool editPP(const std::string& ppid, const std::string& ppBody);
    bool selectPP(const std::string& ppid);
    std::string getParamFileName();
    void clearParamFileName();

    bool uploadPPToHost(const std::string& ppid);
    bool downloadPPFromHost(const std::string& ppid);
    bool sendTextToHost(const std::string& msg);
    bool sendTermTextMsgAck(void);

    signed int cgemToEvxaLinkState(signed int cgemState);
    signed int evxaToCgemLinkState(signed int evxaState);
    signed int cgemToEvxaControlState(signed int cgemState);
    signed int evxaToCgemControlState(signed int evxaState);

private:
    bool getVariable(const std::string& token, void *value);
public:

    bool getVariable(const std::string& token, char &value);
    bool getVariable(const std::string& token, unsigned char &value);

    bool getVariable(const std::string& token, float &value);
    bool getVariable(const std::string& token, double &value);

    bool getVariable(const std::string& token, unsigned short &value);
    bool getVariable(const std::string& token, short &value);

    bool getVariable(const std::string& token, unsigned int &value);
    bool getVariable(const std::string& token, int &value);

    bool getVariable(const std::string& token, unsigned long long& value);
    bool getVariable(const std::string& token, long long& value);

    bool getVariable(const std::string& token, std::string& value);

    bool getVariable(const std::string& token, bool &value);

    bool setVariable(const std::string& token, const std::string& value);

    bool setDV(const std::string& token, const std::string& value);
    bool setDV(const std::string& token, float value);
    bool setDV(const std::string& token, unsigned int value);

    signed int getLinkState(void);
    bool setLinkState(signed int state);

    signed int getInitLinkState(void);
    bool setInitLinkState(signed int state);

    signed int getControlState(void);
    bool setControlState(signed int state);
    bool setControlSubState(signed int state);

    signed int getInitControlState(void);
    bool setInitControlState(signed int state);

    signed int getSpoolState(void);

    void updateDataList(const std::string& dvid, const std::map<int, int>& data);
    void updateDataList(const std::string& dvid, const std::map<int, unsigned int>& data);
    void updateDataList(const std::string& dvid, const std::map<int, float>& data);
    void updateDataList(const std::string& dvid, const std::map<int, bool>& data);
    void updateDataList(const std::string& dvid, const std::map<int, std::string>& data);
    void uutStart(void);
    void uutComplete(void);
    // void updateBinData(const CcgemInterface::TSEMdataCollector& tsemData);
    // void updateBinData(const TSEMBinData& binData);
    
    void controlStateChange(int previousState, int currentState);
    void linkStateChange(int previousState, int currentState);
    void spoolStateChange(int previousState, int currentState);
    void processStateChange(int curState, const char* stateStr);
    bool displayTerminalMessage(const char *message);

    // Notification callbacks
    void AlarmStateChange(const EVX_ALARM_STATE alarm_state, const ALARM_TYPE alarm_type);
    void initAlarmLevelEC(const char* pszAlarmName);

    bool isTIsupprted();
    void CheckAlarmClearCondition(int whatEvent);  // whatEvent: 1 - program run done, 2 - RESET received, 3 - RESET done, 4 - RESET cmd successfully sent

protected:
    void outputToLogWnd(const cgem::LogItem* pLogItem);
    unsigned char onCmd_START_EXEC();
    unsigned char DoSTART_EXEC();
    void OnStart_EXEC_Done();

    unsigned char onCmd_PP_SELECT(const char* pszPPID, const std::list<SECS_U4>& lstSites, std::string& paramFileName);
    int PP_SELECT_prepare(const char* pszPPID, const std::string& paramFileName); // , const std::list<SECS_U4>& lstSites);
    unsigned char DoPP_SELECT(const char* pszPPID, const std::list<SECS_U4>& lstSites, const std::string& paramFileName);
    void OnPP_SELECT_Done(const char* szProgName, int status, bool isXtrf);
    void ResetPP_SELECTvariables();

    unsigned char onCmd_PP_UPDATE(const char* pszPPID);
//    int PP_UPDATE_prepare(const char* pszPPID); // , const std::list<SECS_U4>& lstSites);
    void PP_UPDATE_Started(); //const char* pszPPID); // , const std::list<SECS_U4>& lstSites);
    unsigned char DoPP_UPDATE(const char* pszPPID);
    void OnPP_UPDATE_Done(int status);

    unsigned char onCmd_STOP();
    unsigned char DoSTOP();
    void OnSTOP_Done(bool bSuccess);

    unsigned char onCmd_ABORT_LOAD();
    unsigned char DoABORT_LOAD();
    // ABORT_LOAD uses the same OnSTOP_Done() from above

    unsigned char onCmd_START(const TSEMDLPlan& dlPlan, const std::list<SECS_U4>& lstSites);
    unsigned char DoSTART();
    void OnSTART_Done(bool bSuccess);
    void OnDieTest_Done(bool bSuccess);

    unsigned char onCmd_LOT_START(const TSEMDLPlan& dlPlan, const std::list<SECS_U4>& lstSites);
    unsigned char DoLOT_START(const TSEMDLPlan& dlPlan, const std::list<SECS_U4>& lstSites);
    void OnLOT_START_Done(const char* pszLotID);

    unsigned char onCmd_LOT_END();
    unsigned char DoLOT_END();
    void OnLOT_END_Done(bool bSuccess);

    unsigned char onCmd_PAUSE();
    unsigned char DoPAUSE();
    void OnPAUSE_Done(bool bSuccess);

    unsigned char onCmd_RESUME();
    unsigned char DoRESUME();
    void OnRESUME_Done(bool bSuccess);

    unsigned char onCmd_RESET(const char* szReason);
    unsigned char DoRESET(const char* szReason);
    void OnRESET_Done(bool bSuccess);

    unsigned char onCmd_RESTART_TESTER();
    bool PrepareRESTART_TESTER();
    void DoRESTART_TESTER(bool bCallTester);
    void OnRESTART_TESTER_Done(bool bSuccess);

    unsigned char onCmd_SHUT_DOWN();
    void DoSHUT_DOWN();

    unsigned char onCmd_OPEN_STDF(const std::string& sFileName);
    unsigned char DoOPEN_STDF(const std::string);
    void OnOPEN_STDF_Done(bool bSuccess);

    // SINGLE_START command was excluded when implemented technichal intervention
//    unsigned char onCmd_SINGLE_START(const char* pszFLOW, const char* pszSITES);
//    unsigned char DoSINGLE_START(const char* pszFLOW, const char* pszSITES);
//    void OnSINGLE_START_Done(bool bSuccess);

    unsigned char onCmd_LOCAL();
    unsigned char DoLOCAL();
    void OnLOCAL_Done(bool bSuccess);

    unsigned char onCmd_START_POLLING();
    unsigned char DoSTART_POLLING();
    void OnSTART_POLLING_Done(bool bSuccess);

#if 0 // STOP POLLING
    unsigned char onCmd_STOP_POLLING();
    unsigned char DoSTOP_POLLING();
#endif
    void OnSTOP_POLLING_Done(bool bSuccess);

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

    // From GUI handlers
    void onAlarmSet(const char* szAlarm);
    void onAlarmClear(const char* szAlarm, const EVX_ALARM_STATE alarm_state, const ALARM_TYPE alarm_type);

    const char* GetProgramLoaded() const;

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

//    bool m_bClosePermit;
    const cgemCB* m_pCB;
    cgemCfg* m_pCFG;
    TSEMProcessState* m_pPS;
    TSEMDLPlans* m_pDLPlans;

    cgem::LogCollector m_log;

//    cgem::EquipCtrl* m_pDrv;
//    bool m_bLogInfoChanged;
//    bool m_bPauseLog;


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

    std::string m_sLotID;
    std::string m_sPPID;
    std::string m_sTIrecipeID;
    //bool        m_RecipeFromPP_SELECT;
    std::string m_sPPVersion;

    // Probably may be used in implementation of OPEN_STDF command. 
    // May be this will be not necessary to have this variable as a member of the class.
    std::string m_sStdfFileName;  

    amcl::mt::Mutex m_mutSites;
    std::list<SECS_U4> m_lstDefaultSites;
    std::list<SECS_U4> m_lstPPSelectSites;
    std::list<SECS_U4> m_lstStartSites;

    MemPoolFixed<TSEMBinData>* m_pPoolBinData;

    // 'm_pendingExec' is used to indicate when lot started and die started. Can be used instead of 'm_inLot'
    // A funcion  bool IsInLot()  is added for convenience
    int m_pendingExec;  // PENDING_NONE, PENDING_DIE_TEST or PENDING_LOT_TEST
//    bool m_bSingleStartInProgress;
    bool m_bStoppingFromSettingUp;
    bool m_bLockS2F41;
    bool m_bOperatorResetFlag;  // Indicates if RESET occured as a resul of remote command or issued by the operator
    bool m_bPauseCmdAsCgemClearAlarm; // Let the host call PAUSE from ALARM_PAUSED state to switch to PAUSE state as a kind of way to clear alarm.
      
private:
    // A pointer to get pointer to the (singleton) object
    static cgemCommandProcessor* m_pThis;

    // The following are used to determine if "Begin" state was executed before the "Complete" state.
    // The "Begin" state should come out even if the command did not originate from the host.
    bool m_StartExecBegin;
    bool m_StopExecBegin;
//    bool m_PPSelectBegin;
    bool m_PPUpdateBegin;
//    bool m_PPUpdateCommandCalled;
    bool m_UnloadBegin;
    bool m_AbortLoadBegin;
    bool m_AbortBegin;
    bool m_StartLotBegin;
    bool m_EndLotBegin;
    bool m_PauseBegin;
    bool m_ResumeBegin;
//    bool m_ResetBegin;
    bool m_LocalBegin;
    bool m_RestartTesterBegin;

    bool m_bStartLotCmdCalled;
    bool m_bEndLotCmdCalled;
    bool m_bCalledFromPausedState;  // works only in combination with 'm_bStartLotCmdCalled = true' or 'm_bEndLotCmdCalled = true'
    bool m_bCloseSTDFCmdCalled;
    bool m_bOpenSTDFCmdCalled;

    bool m_bInLot;
    bool m_bPP_SELECT_BEGIN_posted;
    bool m_bPP_SELECTfromIDLE;
    int  m_cntLoadingSteps;
    bool m_bNowLoading;
    bool m_bhintResetReceived;
    bool m_bhintResettingReceived;
    bool m_bhintResetSuccessfullySent;
    bool m_bhintProgRunDoneReceived;

    // For the sake of get correct reply on CcgemInterface::processEvxaCommand(CMD_CGEM_GET_CONTROL_STATE) REQUEST
    // which is called during onControlStateChange() when CGEM variable has not been set yet we need a local variable
    long m_contolState;

    // condtional setup for StateNotification calls to wait
    pthread_mutex_t m_condMutex;
    pthread_cond_t  m_wakeUp;
    bool m_condComplete;

    bool m_bSTART_POLLING_posted;
    bool m_bSTOP_POLLING_posted;
    POLLING_STATE m_currRoboPollingState;

    // File name for additional PPSelect parameters which is passed to RecipeHandler
    std::string m_paramFileName;
};


#endif // __CGEM_EVXA_COMMAND_PROCESSOR__H__

