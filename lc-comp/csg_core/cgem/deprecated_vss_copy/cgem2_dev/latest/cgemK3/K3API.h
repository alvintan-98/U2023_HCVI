#ifndef K3API_h_included
#define K3API_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       K3API.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        22/6/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Defines an interface for GEM compliant Kalos 3
//                  integrated controller.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           22/6/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "TSEMApi.h"
#include "TSEMDLPlans.h"

//Kalos headers
#include "WinSock.h"
#include "knet.h"
#include "dib.h"
#include "hwconf.h"
#include "kplan.h"
#include "ktl.h"

/**
* Max string length, which represents section names in KPJ file.
* The KPJ file has a structure of Windows standard INI files.
*/
#define MAX_KALOS_SECT 2000

/**
* Structure represents Kalos 2 modules
*/
struct Modules
{
    DWORD MaskSize;
    DWORD ActiveModuleMask[MAX_MODULES];
};

/**
* Macros, used to determine is n's module active or not
*/
#define RC2_MODISSET(p, n) ((p)->ActiveModuleMask[(n)/32] & \
    (0x80000000 >> ((n) % (32))))

namespace cgem
{

class LogCollector;
class CfgItemNVM;
class ARAMSCtrlK3;

class K3API : public TSEMApi
{
public:

    friend LRESULT CALLBACK WindowProcHelperMsg(HWND hWnd, WORD msg, 
        WPARAM wParam, LPARAM lParam);

    friend LRESULT CALLBACK WindowProcHelperLog(HWND hWnd, WORD msg, 
        WPARAM wParam, LPARAM lParam);

    friend LRESULT CALLBACK CBTProc(int code, 
        WPARAM wParam, LPARAM lParam);

    static K3API* getInstance(const char* pszCfgFileName, 
        const char* pszRTPath, 
        LogCollector* pLog, 
        HWND hwnd) throw (CGEMErr);

    static void doneInstance(K3API*& pDrv);

    virtual void onDiag(const char* pszFrom, const char* pszMsg);
    virtual void onError(const char* pszFrom, const char* pszMsg);
    
    ARAMSCtrlK3* getARAMS()
    {
        return m_pARAMS;
    }
    
    bool k3_getARAMSCode(const std::string& sRequestedCode,
        std::string& sEqCode);

    virtual void updateEquipLibPPIDList()
    {
    };

protected:
    
    struct KalosVar 
    {
        std::string m_sVarName;
        SECS_U1 m_nType;
        std::string m_sVarValue;
    };  

    LRESULT CALLBACK WindowProcMsg(HWND hWnd, UINT msg,  
        WPARAM wParam, LPARAM lParam);

    LRESULT CALLBACK WindowProcLog(HWND hWnd, UINT msg,  
        WPARAM wParam, LPARAM lParam);

    K3API(LogCollector* pLog, HWND hwnd);
    virtual ~K3API(void);
    
    K3API& operator = (const K3API& other);
    K3API(const K3API& other);
    
    void initEquip() throw (CGEMErr);
    void initEquipLib(const char* pszEquipLibName,
        const char* pszRTPath) throw (CGEMErr);
    void terminateEquip() throw (CGEMErr);
    
    virtual SECS_B onHostSetECBefore(VID uiID, const CDataItem& diValue);
    virtual void onHostSetECAfter(VID uiID, const CDataItem& diValue);

    virtual bool onControlStateChange(eCGControlState prevState, 
        eCGControlState curState);

    virtual void onLinkStateChange(eCGLinkState prevState, 
        eCGLinkState curState);

    virtual void onSpoolStateChange(eCGSpoolState prevState, 
        eCGSpoolState curState);

    virtual void beforeProcessStateChange(eTSEMState prevState,
        eTSEMState curState);

    virtual void afterProcessStateChange(eTSEMState prevState,
        eTSEMState curState);

    virtual SECS_B onTermDispSingle(SECS_B TID, 
        const char* pszText);

    virtual SECS_B onTermDispMulti(SECS_B TID, 
        std::list<std::string>& lstTextLines);

    virtual eMsgErr onHostRemoteCommand(const CDataItem& diCommand, 
        CDataItem& diRespond, eHCACK& HCACK);
    
    virtual eMsgErr onHostRemoteCommandEnh(const CDataItem& diCommand, 
        CDataItem& diRespond, eHCACK& HCACK);

    virtual void proc_ABORT(const std::string& sRCMD, 
        const CDataItem& diCommand, CDataItem& diRespond, eHCACK& HCACK);

    virtual void proc_PAUSE(const std::string& sRCMD, 
        const CDataItem& diCommand, CDataItem& diRespond, eHCACK& HCACK);

    virtual void proc_RESUME(const std::string& sRCMD, 
        const CDataItem& diCommand, CDataItem& diRespond, eHCACK& HCACK);

    virtual void proc_START_EXEC(const std::string& sRCMD, 
        const CDataItem& diCommand, CDataItem& diRespond, eHCACK& HCACK);

    virtual void proc_STOP(const std::string& sRCMD, 
        const CDataItem& diCommand, CDataItem& diRespond, eHCACK& HCACK);

    virtual void proc_STOP_EXEC(const std::string& sRCMD, 
        const CDataItem& diCommand, CDataItem& diRespond, eHCACK& HCACK);

    virtual void proc_GO_REMOTE(const std::string& sRCMD, 
        const CDataItem& diCommand, CDataItem& diRespond, eHCACK& HCACK);

    virtual void proc_GO_LOCAL(const std::string& sRCMD, 
        const CDataItem& diCommand, CDataItem& diRespond, eHCACK& HCACK);

    virtual void proc_RESET_UNIT_COUNT(const std::string& sRCMD, 
        const CDataItem& diCommand, CDataItem& diRespond, eHCACK& HCACK);

    virtual void proc_RESET_ACCUMULATORS(const std::string& sRCMD, 
        const CDataItem& diCommand, CDataItem& diRespond, eHCACK& HCACK);

    virtual void proc_SUBSTRATE_CLEAR(const std::string& sRCMD, 
        const CDataItem& diCommand, CDataItem& diRespond, eHCACK& HCACK);
    
    virtual void proc_DEFINE_DATALOG_PLAN(const std::string& sRCMD, 
        const CDataItem& diCommand, CDataItem& diRespond, eHCACK& HCACK);

    virtual void proc_DISABLE_SITE(const std::string& sRCMD, 
        const CDataItem& diCommand, CDataItem& diRespond, eHCACK& HCACK);

    virtual void proc_ENABLE_SITE(const std::string& sRCMD, 
        const CDataItem& diCommand, CDataItem& diRespond, eHCACK& HCACK);

    virtual void proc_PP_SELECT(const std::string& sRCMD, 
        const CDataItem& diCommand, CDataItem& diRespond, eHCACK& HCACK);

    virtual void proc_START(const std::string& sRCMD, 
        const CDataItem& diCommand, CDataItem& diRespond, eHCACK& HCACK);

    virtual void proc_ARAMS_STATE_CHANGE(const std::string& sRCMD, 
        const CDataItem& diCommand, CDataItem& diRespond, eHCACK& HCACK);

    virtual void proc_HANDLER_TEMP_SELECT(const std::string& sRCMD, 
        const CDataItem& diCommand, CDataItem& diRespond, eHCACK& HCACK);

    virtual void proc_SET_KALOS_VARS(const std::string& sRCMD, 
        const CDataItem& diCommand, CDataItem& diRespond, eHCACK& HCACK);

    virtual void proc_AUTORETEST(const std::string& sRCMD, 
        const CDataItem& diCommand, CDataItem& diRespond, eHCACK& HCACK);

    virtual void proc_HPP_SELECT(const std::string& sRCMD, 
        const CDataItem& diCommand, CDataItem& diRespond, eHCACK& HCACK);

    virtual void proc_DATALOGDATASETS(std::list<CDataItem>& lstWrongParams, 
        const std::string& sCPNAME, const CDataItem& diCommand, 
        TSEMDLPlan& dlPlan);

    virtual void proc_DATALOGPLANNAME(std::list<CDataItem>& lstWrongParams, 
        const std::string& sCPNAME, const CDataItem& diCommand, 
        TSEMDLPlan& dlPlan);

    virtual void proc_DATALOGBYTESTYPE(std::list<CDataItem>& lstWrongParams, 
        const std::string& sCPNAME, const CDataItem& diCommand, 
        TSEMDLPlan& dlPlan);

    virtual void proc_DATALOGBYTESID(std::list<CDataItem>& lstWrongParams, 
        const std::string& sCPNAME, const CDataItem& diCommand, 
        TSEMDLPlan& dlPlan);

    virtual void proc_DATALOGOPTION(std::list<CDataItem>& lstWrongParams, 
        const std::string& sCPNAME, const CDataItem& diCommand, 
        TSEMDLPlan& dlPlan);

    virtual void proc_SITELIST(std::list<CDataItem>& lstWrongParams, 
        const std::string& sCPNAME, const CDataItem& diCommand, 
        std::list<SECS_U4>& lstSites);

    virtual eHCACK onCmd_ABORT();
    virtual eHCACK onCmd_PAUSE();
    virtual eHCACK onCmd_RESUME();
    virtual eHCACK onCmd_START_EXEC();
    virtual eHCACK onCmd_STOP();
    virtual eHCACK onCmd_STOP_EXEC();
    virtual eHCACK onCmd_GO_REMOTE();
    virtual eHCACK onCmd_GO_LOCAL();
    virtual eHCACK onCmd_RESET_UNIT_COUNT();
    virtual eHCACK onCmd_RESET_ACCUMULATORS();
    virtual eHCACK onCmd_HANDLER_TEMP_SELECT(SECS_F4 fTemp);
    virtual eHCACK onCmd_SUBSTRATE_CLEAR();
    virtual eHCACK onCmd_SET_KALOS_VARS(const std::list<KalosVar>& lstVars);
    virtual eHCACK onCmd_AUTORETEST(const std::list<SECS_U4>& lstBins);
    virtual eHCACK onCmd_HPP_SELECT(const std::string& sPPID);

    virtual eHCACK onCmd_DEFINE_DATALOG_PLAN(const TSEMDLPlan& dlPlan);
    virtual eHCACK onCmd_DISABLE_SITE(const std::list<SECS_U4>& lstSites);
    virtual eHCACK onCmd_ENABLE_SITE(const std::list<SECS_U4>& lstSites);
    virtual eHCACK onCmd_PP_SELECT(const char* pszPPID,
        const std::list<SECS_U4>& lstSites);
    virtual eHCACK onCmd_START(const TSEMDLPlan& dlPlan,
        const std::list<SECS_U4>& lstSites);
    virtual eHCACK onCmd_ARAMS_STATE_CHANGE(const std::string& sState,
        unsigned int uiSymptomID, const std::string& sSymptomText);
        
    virtual bool validatePP(const char* pszPPID, unsigned char* pBody, 
        unsigned int uiSize);

    static unsigned int __stdcall thRecvLoopMsg(void* pvParam);
    static unsigned int __stdcall thRecvLoopLog(void* pvParam);

    void createRecvWnd(const char* pszWndName, HWND& hwnd, 
        WNDPROC& oldProc, LONG curProc);
	
    static void* thConnectRT(void* pvParam);
    static void* thCheckCoreSoft(void* pvParam);
    static void* thTargetPoll(void* pvParam);

    static void* thSTART_EXEC(void* pvParam);
    static void* thSTOP_EXEC(void* pvParam);
    static void* thSTOP(void* pvParam);

    static void* thPP_SELECT(void* pvParam);
    static void* thSTART(void* pvParam);

    void onMsg_PopupMsg(WPARAM wParam, LPARAM lParam);
    void onMsg_SiteChange();
    void onMsg_SetCoreSoftwareAlarm();
    void onMsg_ClearCoreSoftwareAlarm();
    void onMsg_Shutdown();
    void onMsg_LoadStart();
    void onMsg_LoadFail();
    void onMsg_LoadEnd(WPARAM wParam, LPARAM lParam);
    void onMsg_Abort();
    void onMsg_TestTesting(WPARAM wParam, LPARAM lParam);
    void onMsg_TestReady(WPARAM wParam, LPARAM lParam);
    void onMsg_TestResult(WPARAM wParam, LPARAM lParam);
	void onMsg_BinInfo(WPARAM wParam, LPARAM lParam);
    void onMsg_Pause();
    void onMsg_Resume();
    void onMsg_StartOfWafer(WPARAM wParam);
    void onMsg_EndOfWafer();
    void onMsg_EndOfLot();
    
    void onMsg_SetOperatorName();
    void onMsg_SetComment();
    void onMsg_SetUserComment();
    void onMsg_SetLotNum();
    void onMsg_SetDeviceName();

    void onMsg_SetAlarm(WPARAM wParam, LPARAM lParam);
    void onMsg_ClearAlarm(WPARAM wParam, LPARAM lParam);
    void onMsg_TestError();
    void onMsg_TestNotReady();

    void onMsg_Datalog(WPARAM wParam, LPARAM lParam);

    bool k3_connectRT();
    void k3_shutdownRT();

    bool k3_waitCoreSoftInit();
    bool k3_coreSoftWatchDog();

    bool k3_isW32MutexExist(const char* pszHandleName);
    
    void k3_startExecFailed();
    bool k3_getInitModules(Modules& modules);
    void k3_setStrVar(const char* pszVarName, const char* pszValue);
    void k3_getStrVar(const char* pszVarName, std::string& sValue);
    void k3_readStrValue(const char* pszVarName, const CDataItem& diVal, 
        std::string& sVal);

    void k3_waitModulesReady();
    
    void k3_updateTesterInfo();
    void k3_updateTestList();
    void k3_updatePinList();
    void k3_updateTPClassList();
    void k3_updateTPBinList();
    void k3_updateBinData();
	void k3_updateBinData(const TSEMBinData* pBinData);
    void k3_updateTestResults(SECS_U4 uiSiteID, SECS_U4 uiTestID, 
        SECS_U4 uiTestInstance, SECS_BOOL bPass, SECS_U4 uiTestTime);
    void k3_updateSiteListVar(const char* pszVarName);
    
    const char* k3_getCurrentProgram();
    void k3_getCurrentModuleSet(module_set& mset);
    bool k3_setModules(const std::list<SECS_U4>& lstSites, bool bSet);
    void k3_getCurrentModules(std::list<SECS_U4>& lstSites);

    void k3_wrongRCParam(const std::string& sRCMD,
        const char* pszDesc, eHCACK& HCACK);

    int k3_getDUTSite(int iModule, int iDUT, int iPhysDUT = -1);

    void onParamTestResult(UINT iIndex);
    void onFuncTestResult(UINT iIndex);
    void onTextTestResult(UINT iIndex);

    void waitForW32ThreadAndCleanup(HANDLE thHandle);
    
    HANDLE m_pThWndRecvMsg;
    HANDLE m_pThWndRecvLog;
    HANDLE m_hQuitEvent;

    amcl::mt::Thread* m_pThCheckCoreSoft;
    amcl::mt::Thread* m_pThStartExec;
    amcl::mt::Thread* m_pThTargetPoll;
    amcl::mt::Thread* m_pThStopExec;
    amcl::mt::Thread* m_pThStop;
    amcl::mt::Thread* m_pThAbort;
    amcl::mt::Thread* m_pThPPSelect;
    amcl::mt::Thread* m_pThStart;
    
    WNDPROC m_lpfnOldWndProcMsg;
    WNDPROC m_lpfnOldWndProcLog;

    HWND m_hwnd;
    HWND m_hwndRecvMsg;
    HWND m_hwndRecvLog;

    bool m_bShutdownReceived;
    bool m_bRTConnected;
    bool m_bStopExecCalled;
    bool m_bAbortCalled;
    bool m_bStartCalled;
    bool m_bRuntimeErrorAlarm;
    bool m_bTargetPoll;
    bool m_bTerminate;

    Modules     m_initModules;
	module_set  m_curModulesSet;
	

    LogCollector* m_pLog;

    int m_ModuleTestingStatus;
    int m_iSetGetModule;
	long m_ModulesTested;
    
    amcl::mt::Mutex m_mutTPData;
    amcl::mt::Mutex m_mutBinData;
    amcl::mt::Mutex m_mutARAMS;

    amcl::mt::Mutex m_mutPause;

    MemPoolFixed<TSEMBinData>* m_pPoolBinData;
    std::list<TSEMBinData*> m_lstBinData;
    
    std::list<SECS_U4> m_lstDefaultSites;
    std::list<SECS_U4> m_lstPPSelectSites;
    std::list<SECS_U4> m_lstStartSites;
    std::list<SECS_U4> m_lstDisabledSites;
    std::list<SECS_U4> m_lstEnabledSites;

    TSEMDLPlans* m_pDLPlans;

    ARAMSCtrlK3* m_pARAMS;

    MemPoolFixed<DLOG_PTR>* m_pPoolParamResult;
    MemPoolFixed<DLOG_PG_TG_HIST_RAM_ALL>* m_pPoolFuncResult;
    MemPoolFixed<DLOG_PRINTF_PKT>* m_pPoolTextResult;

    int m_arrKalosSites[MAX_SITES][MAX_DUTS];
    int m_iDUTSPerModule;
};

};//namespace cgem

#endif // #ifndef K3API_h_included

