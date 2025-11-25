//-----------------------------------------------------------------------------
//
//  Workfile:       K3API.cpp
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
#include "stdafx.h"
#include <process.h>

#include "K3API.h"
#include "CfgEquip.h"
#include "CfgItemNVM.h"
#include "CfgItemAL.h"
#include "SMControl.h" 
#include "K3PP.h"
#include "LogCollector.h" 
#include "WndMsg.h"
#include "ARAMSCtrlK3.h"

/**
* KNET messages receiver window name
*/
#define RECV_WND_NAME_MSG "cgemK3_hidden_receiver_msg"
#define RECV_WND_NAME_LOG "cgemK3_hidden_receiver_log"

/**
* An unique mutex, created by TTARGET application, which indicates 
* that this application is started
*/
#define MUT_TTARGET "TTARGET"

/**
* An unique mutex, created by Front Panel application, which indicates 
* that this application is started
*/
#define MUT_FPANEL "FrntPanel"

/**
* Timeout value (in milliseconds), which should be passed after
* all Kalos 2 targets are ready, so the FrontPanel application 
* can be started
*/
#define FP_START_AFTER_POLL_TIMEOUT 2000

/**
* Kalos 3 modules polling timeout
*/
#define MODULES_POLL_TIMEOUT 10

/**
* Timeout value (in milliseconds), used during TTARGET and FrontPanel 
* applications unique mutexes polling
*/
#define MUTEX_WAIT_TIMEOUT 10

/**
* START-EXEC operation trigger event name
*/
#define TRG_START_EXEC_BEGIN "STARTEXEC-BEGIN"
#define TRG_START_EXEC_END "STARTEXEC-END"
#define TRG_START_EXEC_FAIL "STARTEXEC-FAILED"

/**
* STOP-EXEC operation trigger event name
*/
#define TRG_STOP_EXEC_BEGIN "STOPEXEC-BEGIN"
#define TRG_STOP_EXEC_END "STOPEXEC-END"
#define TRG_STOP_EXEC_FAIL "STOPEXEC-FAILED"

/**
* PP-SELECT operation trigger event name
*/
#define TRG_PP_SELECT_BEGIN "PPSELECT-BEGIN"
#define TRG_PP_SELECT_END "PPSELECT-END"
#define TRG_PP_SELECT_FAIL "PPSELECT-FAILED"

/**
* STOP operation trigger event name
*/
#define TRG_STOP_BEGIN "STOP-BEGIN"
#define TRG_STOP_END "STOP-END"
#define TRG_STOP_FAIL "STOP-FAILED"

/**
* ABORT operation trigger event name
*/
#define TRG_ABORT_BEGIN "ABORT-BEGIN"
#define TRG_ABORT_END "ABORT-END"
#define TRG_ABORT_FAIL "ABORT-FAILED"

/**
* START operation trigger event name
*/
#define TRG_START_BEGIN "START-BEGIN"
#define TRG_START_END "START-END"
#define TRG_START_FAIL "START-FAILED"

/**
* PAUSE operation trigger event name
*/
#define TRG_PAUSE_BEGIN "PAUSE-BEGIN"
#define TRG_PAUSE_END "PAUSE-END"
#define TRG_PAUSE_FAIL "PAUSE-FAILED"

/**
* RESUME operation trigger event name
*/
#define TRG_RESUME_BEGIN "RESUME-BEGIN"
#define TRG_RESUME_END "RESUME-END"
#define TRG_RESUME_FAIL "RESUME-FAILED"

/**
* CALIBRATE operation trigger event name
*/
#define TRG_CALIBRATE_BEGIN "CALIBRATE-BEGIN"
#define TRG_CALIBRATE_END "CALIBRATE-END"
#define TRG_CALIBRATE_FAIL "CALIBRATE-FAILED"

/**
* LOT start trigger event name
*/
#define TRG_LOT_START "LOT-START"

/**
* LOT end trigger event name
*/
#define TRG_LOT_END "LOT-END"

/**
* WAFER start trigger event name
*/
#define TRG_WAFER_START "WAFER-START"

/**
* WAFER end trigger event name
*/
#define TRG_WAFER_END "WAFER-END"

/**
* MAX Kalos 2 modules mask length
*/
#define MAX_MODULE_MASK_LENGTH 256

/**
* MAX Kalos 2 pop-up message length
*/
#define MAX_POPUP_MSG_LEN 256

#define MAX_HOST_NAME_LEN 64

#define UDT                 "5000"
#define PRD_LOADING         "10A0"
#define PRD_TESTING         "10A1"
#define PRD_CLEANUP         "10A2"

#define SBY_WAIT_PP_LOAD    "20A0"
#define SBY_WAIT_RESUME     "20A1"
#define SBY_WAIT_TESTING    "20A2"

using namespace cgem;
using namespace amcl::mt;

K3API::K3API(LogCollector* pLog, HWND hwnd) 
    : m_pLog(pLog)
    , m_hwnd(hwnd)
    , m_hwndRecvMsg(NULL)
    , m_hwndRecvLog(NULL)
    , m_hQuitEvent(NULL)
    , m_pThWndRecvMsg(NULL)
    , m_pThWndRecvLog(NULL)
    , m_pThCheckCoreSoft(NULL)
    , m_pThStartExec(NULL)
    , m_pThStopExec(NULL)
    , m_pThStop(NULL)
    , m_pThAbort(NULL)
    , m_pThPPSelect(NULL)
    , m_pThStart(NULL)
    , m_pThTargetPoll(NULL)
    , m_bShutdownReceived(false)
    , m_bStopExecCalled(false)
    , m_bAbortCalled(false)
    , m_bStartCalled(false)
    , m_bRuntimeErrorAlarm(false)
    , m_bTargetPoll(false)
    , m_bTerminate(false)
    , m_bRTConnected(false)
    , m_iSetGetModule(0)
    , m_pDLPlans(NULL)
    , m_pARAMS(NULL)
	, m_ModuleTestingStatus(0)
	, m_ModulesTested(0)
    , m_lpfnOldWndProcMsg(NULL)
    , m_lpfnOldWndProcLog(NULL)
    , m_pPoolParamResult(NULL)
    , m_pPoolFuncResult(NULL)
    , m_pPoolBinData(NULL)
    , m_pPoolTextResult(NULL)
    , m_iDUTSPerModule(1)
{
}

K3API::~K3API(void)
{
}

K3API* K3API::getInstance(const char* pszCfgFileName,
                          const char* pszRTPath, 
                          LogCollector* pLog,
                          HWND hwnd) 
throw (CGEMErr)
{
    K3API* pDrv = NULL;
    try
    {
        pDrv = new K3API(pLog, hwnd);

        pDrv->m_pPoolParamResult = new MemPoolFixed<DLOG_PTR>(2, 2);
        pDrv->m_pPoolFuncResult = new MemPoolFixed<DLOG_PG_TG_HIST_RAM_ALL>(6, 6);
        pDrv->m_pPoolTextResult = new MemPoolFixed<DLOG_PRINTF_PKT>(2, 2);

        //sites are initially initialized to -1
        memset(pDrv->m_arrKalosSites, -1, sizeof(int) * MAX_SITES * MAX_DUTS);
        
        pDrv->m_pPoolBinData = new MemPoolFixed<TSEMBinData>(1024);

        pDrv->m_pDLPlans = new TSEMDLPlans(pDrv);
        pDrv->init(pszCfgFileName, NULL, pszRTPath);
        pDrv->initProcessState();

        pDrv->m_pARAMS = ARAMSCtrlK3::getInstance(pDrv);
        
        pDrv->initEquip();
    }
    catch(...)
    {
        doneInstance(pDrv);
        throw;
    }
    return pDrv;
}

void K3API::doneInstance(K3API*& pDrv)
{
    if(pDrv)
    {
        pDrv->terminateEquip();

        ARAMSCtrlK3::doneInstance(pDrv->m_pARAMS);

        pDrv->done();   

        delete pDrv->m_pPoolParamResult;
        pDrv->m_pPoolParamResult = NULL;

        delete pDrv->m_pPoolFuncResult;
        pDrv->m_pPoolFuncResult = NULL;

        delete pDrv->m_pPoolTextResult;
        pDrv->m_pPoolTextResult = NULL;

        delete pDrv->m_pPoolBinData;
        pDrv->m_pPoolBinData = NULL;

        delete pDrv->m_pDLPlans;
        delete pDrv;
        pDrv = NULL;
    }
}

void K3API::initEquip() 
throw (CGEMErr)
{
    char szFULLCFG[MAX_PATH + 1];
    sprintf(szFULLCFG, "%s\\%s", m_pCfg->getRTPath(), "cgemK3.ini");

    m_iSetGetModule = GetPrivateProfileInt("MODULES", 
        "SetGetModule", 0, szFULLCFG);

    

    //start KALOS initialization procedure
    //  1. Creating two hidden windows, which will receive 
    //     notification messages from KNET dll. One window
	//	   receives only events, another - datalog messages
    //
	//  2. Creating a thread which will monitor the system for a 
    //     set of objects, that indicate TTarget and FrntPanel 
    //     are running and then connect to KALOS
    m_hQuitEvent = CreateEvent(NULL, TRUE, FALSE, NULL);

	//Events receiver window
    unsigned int dwThreadID;
    m_pThWndRecvMsg = (HANDLE)_beginthreadex(NULL, 0, 
        thRecvLoopMsg, this, 0, &dwThreadID);
    if(!m_pThWndRecvMsg)
    {
        throw CGEMErr("Error creating thRecvLoopMsg thread!");        
    }
    
	//Datalog receiver window
    m_pThWndRecvLog = (HANDLE)_beginthreadex(NULL, 0, 
        thRecvLoopLog, this, 0, &dwThreadID);
    if(!m_pThWndRecvLog)
    {
        throw CGEMErr("Error creating thRecvLoopLog thread!");        
    }
    
	//Coresoftware check
    try
    {
        m_pThCheckCoreSoft = new Thread(thCheckCoreSoft, this);
    }
    catch (SyncErr& SErr) 
    {
        std::string sErrDesc;
        format(sErrDesc, "Error creating thCheckCoreSoft thread: %s!",
                SErr.what());
        throw CGEMErr(sErrDesc.c_str());
    }
}

void K3API::initEquipLib(const char* pszEquipLibName,
                  const char* pszRTPath) 
throw (CGEMErr)
{
}

void K3API::terminateEquip() 
throw (CGEMErr)
{
    m_bTerminate = true;

    //set local mode in any case because CGEM is closing
    SetEvent(m_hQuitEvent);

    waitForW32ThreadAndCleanup(m_pThWndRecvMsg);
    waitForW32ThreadAndCleanup(m_pThWndRecvLog);

    //Event is no more required
    CloseHandle(m_hQuitEvent);

    KEnablePopupIntercept(FALSE);
    
    delete m_pThCheckCoreSoft;
    m_pThCheckCoreSoft = NULL;
    
    delete m_pThStartExec;
    m_pThStartExec = NULL;

    delete m_pThTargetPoll;
    m_pThTargetPoll = NULL;

    delete m_pThStopExec;
    m_pThStopExec = NULL;

    delete m_pThStop;
    m_pThStop = NULL;

    delete m_pThAbort;
    m_pThAbort = NULL;

    delete m_pThPPSelect;
    m_pThPPSelect = NULL;

    delete m_pThStart;
    m_pThStart = NULL;
}

void K3API::waitForW32ThreadAndCleanup(HANDLE thHandle)
{
    DWORD dwExitCode;
    BOOL bResult = GetExitCodeThread(thHandle, &dwExitCode);
    if (bResult)
    {
        if (dwExitCode == STILL_ACTIVE)
        {
            WaitForSingleObject(thHandle, INFINITE);
        }
    }
    CloseHandle(thHandle);
}

void K3API::onDiag(const char* pszFrom, const char* pszMsg)
{
    m_pLog->add(Diag, pszFrom, pszMsg);
}

void K3API::onError(const char* pszFrom, const char* pszMsg)
{
    m_pLog->add(Errr, pszFrom, pszMsg);
}

bool K3API::onControlStateChange(eCGControlState prevState,
                                 eCGControlState curState)
{
    if(curState == cgOnlineLocal)
    {
        KEnablePopupIntercept(FALSE);
    }
    else if(curState == cgOnlineRemote)
    {
        KEnablePopupIntercept(TRUE);
    }

    if(m_bDiag)
    {
        std::string sMsg;
        format(sMsg, "Control state: %s", 
            CGStatesDesc::getControlStateDesc(curState));

        onDiag("K3API", sMsg.c_str());
    }

    return true;
}

void K3API::onLinkStateChange(eCGLinkState prevState, 
                              eCGLinkState curState)
{
    if(m_bDiag)
    {
        std::string sMsg;
        format(sMsg, "Link state: %s", 
            CGStatesDesc::getLinkStateDesc(curState));

        onDiag("K3API", sMsg.c_str());
    }
}

void K3API::onSpoolStateChange(eCGSpoolState prevState, 
                               eCGSpoolState curState)
{
    if(m_bDiag)
    {
        std::string sMsg;
        format(sMsg, "Spool state: %s", 
            CGStatesDesc::getSpoolStateDesc(curState));

        onDiag("K3API", sMsg.c_str());
    }
}

void K3API::beforeProcessStateChange(eTSEMState prevState, eTSEMState curState)
{
    switch (curState)
    {
        case GEM_READY:
        {
            k3_setStrVar("TsemDatalogPlanName", "NONE");

            //Getting the host ID
            char szHostName[MAX_HOST_NAME_LEN + 1] = {0};
            gethostname(szHostName, MAX_HOST_NAME_LEN);
            k3_setStrVar("K3TesterID", szHostName);

            m_lstDefaultSites.clear();
        }
        break;

        case IDLE:
        {
			//reset current modules
			MODULE_ZERO(&m_curModulesSet);
			k3_getCurrentModuleSet(m_curModulesSet);

            //cleanup Datalog Plan structures
            //according to SEMI E122-0703:
            //15.4 Named datalog plans defined in
            //     this manner are undefined when the tester leaves the
            //     PROCESSING ACTIVE state. There must be one
            //     predefined datalog plan called “NONE” that will
            //     disable all datalog reports.
            m_pDLPlans->removeAll();

            //define and activate the "NONE" plan which
            //disables all datalog reporting.
            TSEMDLPlan dlPlan;
            dlPlan.m_sDLPlanName = "NONE";

            m_pDLPlans->add(dlPlan);
            m_pDLPlans->activate(dlPlan.m_sDLPlanName);
            k3_setStrVar("TsemDatalogPlanName", "NONE");

            //stop and unload any currently running program
            //KResetTest();
            KGemUnloadProgram();

            //reset PP vars
            k3_setStrVar("GemPPExecName", NULL);
            k3_setStrVar("TsemPPExecVersion", NULL);
            k3_setStrVar("TsemProcessProgramID", NULL);
            
            m_sPPExecName.erase();
            m_sPPExecVersion.erase();

            //reset sites
            m_lstPPSelectSites.clear();
            m_lstStartSites.clear();
            m_lstDisabledSites.clear();
            m_lstEnabledSites.clear();

            //update tester info
            k3_updateTesterInfo();
            k3_updateSiteListVar("TsemActiveSites");
        }
        break;
    }
}

void K3API::afterProcessStateChange(eTSEMState prevState, eTSEMState curState)
{
    static char szOperID[] = "N/A";
    k3_setStrVar("AramsARAMSInfo", szOperID);

    switch (curState)
    {
        case INIT_WITH_ALARMS:
        case IDLE_WITH_ALARMS:
        case ALARM_PAUSED:
        {
            DowntimeData dt;

            if(getCfg()->isAnyAlarmSet())
            {   
                getCfg()->getVarValue("GemAlarmId", &dt.m_uiAlarmID);
                if(dt.m_uiAlarmID)
                {
                    const CfgItemAL* pAL = getCfg()->getCfgItemAL(dt.m_uiAlarmID);
                    dt.m_sAlarmText = pAL->getALTX();
                    dt.m_sDowntimeData = pAL->getALTX();
                }
            }

            std::string sOperID;
            k3_getStrVar("TsemOperatorID", sOperID);
            k3_setStrVar("AramsARAMSInfo", sOperID.c_str());

            m_pARAMS->switchTo(UDT, true, 0, NULL, &dt);
        }
        break;

        case IDLE:
        {
            m_pARAMS->switchTo(SBY_WAIT_PP_LOAD, true);
        }
        break;

        case SETTING_UP:
        {
            m_pARAMS->switchTo(PRD_LOADING, true);
        }
        break;

        case READY:
        {
            m_pARAMS->switchTo(SBY_WAIT_TESTING, true);
        }
        break;

        case PAUSED:
        {
            m_pARAMS->switchTo(SBY_WAIT_RESUME, true);
        }
        break;

        case EXECUTING:
        {
            m_pARAMS->switchTo(PRD_TESTING, true);
        }
        break;

        case STOPPING:
        case ABORTING:
        {
            m_pARAMS->switchTo(PRD_CLEANUP, true);
        }
        break;
    }
}

SECS_B K3API::onTermDispSingle(SECS_B TID, const char* pszText)
{
    SECS_B ACKC10 = 2;  //0 - Accepted for display
                        //1 - Message will not be displayed
                        //2 - Terminal not available
                        //3-63 Reserved

    if (IsWindow(m_hwnd))
    {
        m_sTerminalText.erase();
        m_sTerminalText = pszText;
        m_bTerminalTextReceived = true;
        SendNotifyMessage(m_hwnd, WM_TERMINALMESSAGE, NULL, NULL);
        ACKC10 = 0;
    }

    return ACKC10;
}

SECS_B K3API::onTermDispMulti(SECS_B TID,
                              std::list<std::string>& lstTextLines)
{
    SECS_B ACKC10 = 2;  //0 - Accepted for display
                        //1 - Message will not be displayed
                        //2 - Terminal not available
                        //3-63 Reserved

    if (IsWindow(m_hwnd))
    {
        m_sTerminalText.erase();
        std::list<std::string>::iterator iter;
        for (iter = lstTextLines.begin(); 
            iter != lstTextLines.end(); 
            ++iter)
        {
            m_sTerminalText += (*iter) + "\r\n";
        }

        m_bTerminalTextReceived = true;
        SendNotifyMessage(m_hwnd, WM_TERMINALMESSAGE, NULL, NULL);
        ACKC10 = 0;
    }
    return ACKC10;
} 

SECS_B K3API::onHostSetECBefore(VID uiID, const CDataItem& diValue)
{
    SECS_BYTE  EAC = 0; // return code 
                        // 0 - accepted
                        // 1 - denied, at least one constant does not exist
                        // 2 - denied, busy
                        // 3 - denied, at least one constant out of range
                        // 4-63 - reserved, other equipment specific error
    
    if (m_CurProcessState != GEM_READY &&
        m_CurProcessState != INIT)
    {
        try
        {
            const CfgItemVAR* pVarItem = getCfg()->getCfgItemVAR(uiID);
            std::string sVal = "";

            if(strcmp(pVarItem->getName(), "K3FPOperatorName") == 0)
            {
                k3_readStrValue(pVarItem->getName(), diValue, sVal);
                KSetOperator(sVal.c_str());
            }
            else if(strcmp(pVarItem->getName(), "K3FPComment") == 0)
            {
                k3_readStrValue(pVarItem->getName(), diValue, sVal);
                KSetComment(sVal.c_str());
            }
            else if(strcmp(pVarItem->getName(), "K3FPUserComment") == 0)
            {
                k3_readStrValue(pVarItem->getName(), diValue, sVal);
                KSetUserComment(sVal.c_str());
            }
            else if(strcmp(pVarItem->getName(), "K3FPDeviceName") == 0)
            {
                k3_readStrValue(pVarItem->getName(), diValue, sVal);
                KSetDevice(sVal.c_str());
            }
            else if(strcmp(pVarItem->getName(), "K3FPLotID") == 0)
            {
                k3_readStrValue(pVarItem->getName(), diValue, sVal);
                KSetLotNum(sVal.c_str());
            }
            else
            {
                //other variables processing goes here
            }
        }
        catch(CGEMErr& GErr)
        {
            std::string sErrDesc;
            format(sErrDesc, "Error getting variable %u parameters: %s", 
                uiID, GErr.what());
            onError("K3API", sErrDesc.c_str());
           
            EAC = 1;
        }
    }
    else
    {
        EAC = 2;
    }
  

    return EAC;
}

void K3API::onHostSetECAfter(VID uiID, const CDataItem& diValue)
{
}

eMsgErr K3API::onHostRemoteCommand(const CDataItem& diCommand, 
                                   CDataItem& diRespond, 
                                   eHCACK& HCACK)
{
    eMsgErr ret = S9_OK;

    try
    {
        SECS_COUNT nCount = diCommand.GetFirstValue(SEMI_L);
        if (nCount != 2)
        {
            onError("K3API", "Error in hostRemoteCommand function,"
                " wrong SECS message");
            return S9_IDN;
        }

        //STEP1: read RCMD
        std::string sRCMD;
        readSTR(diCommand, sRCMD);

        if(m_bDiag)
        {
            std::string sMsg;
            format(sMsg, "Received the '%s' command from the Host", sRCMD.c_str());
            onDiag("K3API",  sMsg.c_str());
        }
       
        //DETERMINE the COMMAND to be processed
        if (sRCMD == "ABORT")
        {
            proc_ABORT(sRCMD, diCommand, diRespond, HCACK);   
        }
        else if (sRCMD == "PAUSE")
        {
            proc_PAUSE(sRCMD, diCommand, diRespond, HCACK);
        }
        else if (sRCMD == "RESUME")
        {
            proc_RESUME(sRCMD, diCommand, diRespond, HCACK);
        }
        else if (sRCMD == "START EXEC")
        {
            proc_START_EXEC(sRCMD, diCommand, diRespond, HCACK);
        }
        else if (sRCMD == "STOP")
        {
            proc_STOP(sRCMD, diCommand, diRespond, HCACK);
        }
        else if (sRCMD == "STOP EXEC")
        {
            proc_STOP_EXEC(sRCMD, diCommand, diRespond, HCACK);
        }
        else if (sRCMD == "GO-REMOTE")
        {
            proc_GO_REMOTE(sRCMD, diCommand, diRespond, HCACK);
        }
        else if (sRCMD == "GO-LOCAL")
        {
            proc_GO_LOCAL(sRCMD, diCommand, diRespond, HCACK);
        }
        else if (sRCMD == "RESET-UNIT-COUNT")
        {
            proc_RESET_UNIT_COUNT(sRCMD, diCommand, diRespond, HCACK);
        }
        else if (sRCMD == "ResetAccumulators")
        {
            proc_RESET_ACCUMULATORS(sRCMD, diCommand, diRespond, HCACK);
        }
        else if (sRCMD == "SUBSTRATE-CLEAR")
        {
            proc_SUBSTRATE_CLEAR(sRCMD, diCommand, diRespond, HCACK);
        }
        else if (sRCMD == "ARAMSStateChange")
        {
            proc_ARAMS_STATE_CHANGE(sRCMD, diCommand, diRespond, HCACK);
        }
        else if (sRCMD == "HANDLER-TEMPERATURE-SELECT")
        {
            proc_HANDLER_TEMP_SELECT(sRCMD, diCommand, diRespond, HCACK);
        }
        else if (sRCMD == "SET-KALOS-VARS")
        {
            proc_SET_KALOS_VARS(sRCMD, diCommand, diRespond, HCACK);
        }
        else if (sRCMD == "AUTORETEST")
        {
            proc_AUTORETEST(sRCMD, diCommand, diRespond, HCACK);
        }
        else if (sRCMD == "HPP-SELECT")
        {
            proc_HPP_SELECT(sRCMD, diCommand, diRespond, HCACK);
        }
        else
        {
            HCACK = HCACK_CMD_NOT_EXIST;
        }
        
        if(m_bDiag)
        {
            std::string sMsg;
            format(sMsg, "%s command returned: %s", sRCMD.c_str(), 
                CGStatesDesc::getHCACKDesc(HCACK));
            onDiag("K3API",  sMsg.c_str());
        }
    }
    catch (SECSError::SECS_error& MErr) 
    {
        ret = S9_IDN;
        std::string sErrDesc;
        format(sErrDesc, "Error in hostRemoteCommand function: %s",
            MErr.ExDescription());
        onError("K3API", sErrDesc.c_str());
    }
    catch (CGEMErr& GErr)
    {
        HCACK = HCACK_OTHER;
        std::string sErrDesc;
        format(sErrDesc, "Error in hostRemoteCommand function: %s",
            GErr.what());
        onError("K3API", sErrDesc.c_str());
    }

    return ret;
}



void K3API::proc_ABORT(const std::string& sRCMD,
                       const CDataItem& diCommand, 
                       CDataItem& diRespond, 
                       eHCACK& HCACK)
{
    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    if(nParamCount == 0)
    {
        if(m_pSMControl->getState() == cgOnlineRemote)
        {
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
        k3_wrongRCParam(sRCMD, "wrong params. count", HCACK);
    }
}


eHCACK K3API::onCmd_ABORT()
{
    eHCACK ret = HCACK_OTHER;

    if (canSwitchTo(ABORTING))
    {
        try
        {
            if (m_pThAbort)
            {
                delete m_pThAbort;
                m_pThAbort = NULL;	
            }

            m_bAbortCalled = true;
            m_pThAbort = new Thread(thSTOP, this);
            ret = HCACK_DEFERRED_RUN;
        }
        catch (SyncErr& SErr) 
        {
            std::string sErrDesc;
            format(sErrDesc, "Error creating thSTOP thread: %s",
                SErr.what());
            onError("K3API", sErrDesc.c_str());
        }
    }
    else if (getCurProcessState() == ABORTING)
    {
        ret = HCACK_REJECT;
    }
    else
    {
        ret = HCACK_CAN_NOT_PERFORM_NOW;
    }

    return ret;
}

void K3API::proc_PAUSE(const std::string& sRCMD,
                       const CDataItem& diCommand, 
                       CDataItem& diRespond, 
                       eHCACK& HCACK)
{
    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    if(nParamCount == 0)
    {
        if(m_pSMControl->getState() == cgOnlineRemote)
        {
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
        k3_wrongRCParam(sRCMD, "wrong params. count", HCACK);
    }
}

eHCACK K3API::onCmd_PAUSE()
{
    eHCACK ret = HCACK_OTHER;
    
    if (canSwitchTo(PAUSING))
    {
        //Perform pause in any case
        KGemPauseAutotesting();
        
        if(getCurProcessState() == READY || 
           getCurProcessState() == SETTING_UP)
        {
            //we are going to simulate a pause process
            //pause is started
            setProcessStateTriggerEvent(TRG_PAUSE_BEGIN);
            switchTo(PAUSING);

            //pause is finished
            if (canSwitchTo(PAUSED))
            {
                setProcessStateTriggerEvent(TRG_PAUSE_END);
                switchTo(PAUSED);
            }
            ret = HCACK_OK;
        }
        else
        {
            //KM_TEST_PAUSE_AUTOTEST handler will 
            //notify about completion of pause operation
            ret = HCACK_DEFERRED_RUN;
        }
    }
    else if (getCurProcessState() == PAUSING ||
             getCurProcessState() == PAUSED)
    {
        ret = HCACK_REJECT;
    }
    else
    {
        ret = HCACK_CAN_NOT_PERFORM_NOW;
    }

    return ret;
}

void K3API::proc_RESUME(const std::string& sRCMD,
                        const CDataItem& diCommand, 
                        CDataItem& diRespond, 
                        eHCACK& HCACK)
{
    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    if(nParamCount == 0)
    {
        if(m_pSMControl->getState() == cgOnlineRemote)
        {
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
        k3_wrongRCParam(sRCMD, "wrong params. count", HCACK);
    }
}

eHCACK K3API::onCmd_RESUME() 
{
    eHCACK ret = HCACK_OTHER;
    
    if (canSwitchTo(CHECKING))
    {
        //Perform Resume in any case
        KGemResumeAutotesting();

        if(getPrevProcessingProcessState() != EXECUTING)
        {
            onMsg_Resume();
            ret = HCACK_OK;
        }
        else
        {
            //KM_TEST_RESUME_AUTOTEST handler will 
            //notify about completion of pause operation
            ret = HCACK_DEFERRED_RUN;
        }
    }
    else if (getCurProcessState() == CHECKING)
    {
        ret = HCACK_REJECT;
    }
    else
    {
        ret = HCACK_CAN_NOT_PERFORM_NOW;
    }

    return ret;
}

void K3API::proc_START_EXEC(const std::string& sRCMD,
                            const CDataItem& diCommand, 
                            CDataItem& diRespond, 
                            eHCACK& HCACK)
{
    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    if(nParamCount == 0)
    {
        if(m_pSMControl->getState() == cgOnlineRemote)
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
        k3_wrongRCParam(sRCMD, "wrong params. count", HCACK);
    }
}

eHCACK K3API::onCmd_START_EXEC()
{
    eHCACK ret = HCACK_OTHER;

    if (getCurProcessState() == GEM_READY &&
        canSwitchTo(INIT))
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
        catch (SyncErr& SErr) 
        {
            std::string sErrDesc;
            format(sErrDesc, "Error creating thSTART_EXEC thread: %s",
                SErr.what());
            onError("K3API", sErrDesc.c_str());
        }
    }
    else if (getCurProcessState() == IDLE)
    {
        ret = HCACK_REJECT;
    }
    else
    {
        ret = HCACK_CAN_NOT_PERFORM_NOW;
    }

    return ret;
}

void* K3API::thSTART_EXEC(void* pvParam)
{
    K3API* pDrv = static_cast<K3API*>(pvParam);
    assert(pDrv);

    pDrv->setProcessStateTriggerEvent(TRG_START_EXEC_BEGIN);
    pDrv->switchTo(INIT);

    //  StartExec procedure
    //
    //  First we need to run a TTarget.exe process, 
    //  then we will run a thread, which will run until all 
    //  modules are ready. This thread will signal a calling thread 
    //  that all targets are ready. At the end we need to 
    //  start FrontPanel

    //determine how much modules comprise the system
    if(!pDrv->k3_getInitModules(pDrv->m_initModules))
    {
        pDrv->onError("K3API", "Error getting modules count"
            " that comprise the Kalos 3 system");
        
        pDrv->k3_startExecFailed();

        return NULL;
    }

    for(int i = 0; i < MAX_MODULES; i++)
    {
        if(RC2_MODISSET(&pDrv->m_initModules, i))
        {
            pDrv->m_lstDefaultSites.push_back(i);
        }
    }
    pDrv->m_lstDefaultSites.sort();

    char szKalosBin[MAX_PATH + 1];
    char szTTarget[MAX_PATH + 1];
    char szFPanel[MAX_PATH + 1];

    GetEnvironmentVariable("KALOS_BIN", szKalosBin, MAX_PATH);

    strcpy(szTTarget, szKalosBin);
    strcat(szTTarget, _T("\\TTarget.exe"));

    strcpy(szFPanel, szKalosBin);
    strcat(szFPanel, _T("\\FrntPanel.exe"));

    STARTUPINFO si;
    memset(&si, 0, sizeof(si));
    si.cb = sizeof(si);

    PROCESS_INFORMATION pi;

    if(!CreateProcess(szTTarget, NULL, NULL, NULL,
        FALSE, DETACHED_PROCESS | NORMAL_PRIORITY_CLASS, 
        NULL, NULL, &si, &pi))
    {
        pDrv->onError("K3API", "Unable to spawn TTarget.exe process!");

        pDrv->k3_startExecFailed();
        return NULL;
    }

    pDrv->onDiag("K3API", "TTarget process is spawned");

    HANDLE h[2];
    HANDLE hEvent;
    //Creating events in non-signaled state
    hEvent = CreateEvent(NULL, FALSE, FALSE, _T("tgtr_fail"));
    if(!hEvent)
    {
        pDrv->onError("K3API", "Unable to create event tgtr_fail!");
        pDrv->k3_shutdownRT();
        pDrv->k3_startExecFailed();
        return NULL;
    }
    h[0] = hEvent;

    hEvent= CreateEvent(NULL, FALSE, FALSE, _T("tgtr_successful"));
    if(!hEvent)
    {
        CloseHandle(h[0]);

        pDrv->onError("K3API", "Unable to create event tgtr_successful!");
        pDrv->k3_shutdownRT();
        pDrv->k3_startExecFailed();

        return NULL;
    }
    h[1] = hEvent;

    pDrv->onDiag("K3API", "TTarget events are created");

    //tested in TargetsPoll thread
    pDrv->m_bTargetPoll = true;

    //Running a thread, which will poll all targets and wait until all
    //targets are ready
    try
    {
        if(pDrv->m_pThTargetPoll)
        {
            delete pDrv->m_pThTargetPoll;
            pDrv->m_pThTargetPoll = NULL;
        }

        pDrv->m_pThTargetPoll = new Thread(pDrv->thTargetPoll, pDrv);

        pDrv->onDiag("K3API", "Waiting until all targets are initialized");

        //Wait until all targets initialization is finished
        DWORD dwResult = WaitForMultipleObjects(2, h, FALSE, INFINITE);

        if(pDrv->m_bTerminate)
        {
            //possibly application is closed before targets are ready
            return 0;
        }

        pDrv->m_bTargetPoll = false;

        switch (dwResult)
        {
        case WAIT_FAILED:
        case WAIT_OBJECT_0:
            CloseHandle(h[0]);
            CloseHandle(h[1]);

            pDrv->onError("K3API", "tgtr_fail event signaled!");
            pDrv->k3_shutdownRT();
            pDrv->k3_startExecFailed();
            return NULL;

        case WAIT_OBJECT_0 + 1:
            break;
        }

        //Targets are ready, but we need to wait before starting FrontPanel,
        //otherwise "Module 0: unknown KNET return" message box can 
        //appear when starting FrontPanel
        Sleep(FP_START_AFTER_POLL_TIMEOUT);

        STARTUPINFO siFP;
        memset(&siFP, 0, sizeof(siFP));
        siFP.cb = sizeof(siFP);

        PROCESS_INFORMATION piFP;

        if(!CreateProcess(szFPanel, NULL, NULL, NULL,
            FALSE, DETACHED_PROCESS | NORMAL_PRIORITY_CLASS, 
            NULL, NULL, &siFP, &piFP))
        {
            CloseHandle(h[0]);
            CloseHandle(h[1]);

            pDrv->onError("K3API", "Unable to spawn FrntPanel.exe process!");
            pDrv->k3_shutdownRT();
            pDrv->k3_startExecFailed();

            return NULL;
        }
        pDrv->onDiag("K3API", "FrntPanel process is spawned");
    }
    catch(CGEMErr& E)
    {
        pDrv->onError("K3API", E.what());
    }

    CloseHandle(h[0]);
    CloseHandle(h[1]);

    return NULL;
}

void* K3API::thTargetPoll(void* pvParam)
{
    K3API* pDrv = static_cast<K3API*>(pvParam);
    assert(pDrv);

    int aModules_Count = pDrv->m_initModules.MaskSize;
    module_set mset;

    pDrv->onDiag("K3API", "Targets polling is started");

    BOOL bIsAllInit = FALSE;
    while(!bIsAllInit && pDrv->m_bTargetPoll)
    {
        //warning, do not poll for FrontPanel mask!
        KGetActiveModuleMaskSet(&mset);

        BOOL bTargets = TRUE;

        bool n1;
        bool n2;

        for(int i = 0; i < MAX_MODULES; i++)
        {
            n1 = !RC2_MODISSET(&pDrv->m_initModules, i);
            n2 = !MODULE_ISSET(&mset, i);

            bTargets = bTargets && (n1 == n2);
        }
        if (bTargets)
        {
            bIsAllInit = TRUE;
        }

        if (pDrv->m_bTerminate)
        {
            break;
        }

        Sleep(MODULES_POLL_TIMEOUT);
    }

    pDrv->onDiag("K3API", "Targets polling is finished");

    if (bIsAllInit)
    {
        pDrv->onDiag("K3API", "All targets are initialized");

        //Opening already existing handle
        HANDLE hEvent = OpenEvent(EVENT_MODIFY_STATE, 
            FALSE, _T("tgtr_successful"));

        if(GetLastError() == ERROR_SUCCESS)
        {
            SetEvent(hEvent);
        }
    }
    else
    {
        pDrv->onDiag("K3API", "Not all targets are initialized");

        //Opening already existing handle
        HANDLE hEvent = OpenEvent(EVENT_MODIFY_STATE, 
            FALSE, _T("tgtr_fail"));

        if(GetLastError() == ERROR_SUCCESS)
        {
            SetEvent(hEvent);
        }
    }

    return NULL;
}

bool K3API::k3_getInitModules(Modules& modules)
{
    char szFULLCFG[MAX_PATH + 1];
    sprintf(szFULLCFG, "%s\\%s", m_pCfg->getRTPath(), "cgemK3.ini");

    char szBuf[MAX_MODULE_MASK_LENGTH];
    UINT nMaskStrLen = GetPrivateProfileString("MODULES",
        "ActiveModuleMask",
        NULL, 
        szBuf, 
        MAX_MODULE_MASK_LENGTH, 
        szFULLCFG);
    if(nMaskStrLen)
    {
        char* pBuf;
        // Check symbols
        for (pBuf = szBuf; *pBuf != NULL; pBuf++)
        {
            if (isspace(*pBuf) || isdigit(*pBuf))
            {
                continue;
            }
            else if (isalpha(*pBuf) && 
                (*pBuf >= 'A' && *pBuf <= 'F') || 
                (*pBuf >= 'a' && *pBuf <= 'f')) 
            {
                continue;
            }
            else
            {
                return FALSE;
            }
        }

        //  Get module mask values
        pBuf = szBuf;
        int nFieldCount = 0;
        memset(modules.ActiveModuleMask, 0, 
            sizeof(modules.ActiveModuleMask[0]) * MAX_MODULES);

        for (UINT i = 0; i < MAX_MODULES; i++)  
        {
            char szSubBuf[MAX_MODULE_MASK_LENGTH];
            int inf = 0; 
            int il = sscanf(pBuf,"%s%n", szSubBuf, &inf);
            int iLength = strlen(szSubBuf);

            if(iLength > 8)    // According to 32 bits
            {
                return FALSE;
            }

            UINT uValue;
            sscanf(szSubBuf,"%Xl", &uValue);
            modules.ActiveModuleMask[i] = uValue;
            nFieldCount++;
            pBuf += inf;

            while(*pBuf == ' ' || 
                  *pBuf == '\t')
            {
                pBuf++;
            }
            if(strlen(pBuf) == 0)
            {
                break;
            }
        }

        modules.MaskSize = nFieldCount;
    }
    else
    {
        modules.MaskSize = 0;
    }

    return TRUE;   
}

void K3API::proc_STOP(const std::string& sRCMD,
                      const CDataItem& diCommand, 
                      CDataItem& diRespond, 
                      eHCACK& HCACK)
{
    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    if(nParamCount == 0)
    {
        if(m_pSMControl->getState() == cgOnlineRemote)
        {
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
        k3_wrongRCParam(sRCMD, "wrong params. count", HCACK);
    }
}

eHCACK K3API::onCmd_STOP()
{
    eHCACK ret = HCACK_OTHER;

    if (canSwitchTo(STOPPING))
    {
        try
        {
            if (m_pThStop)
            {
                delete m_pThStop;
                m_pThStop = NULL;	
            }

            m_bAbortCalled = false;

            m_pThStop = new Thread(thSTOP, this);
            ret = HCACK_DEFERRED_RUN;
        }
        catch (SyncErr& SErr) 
        {
            std::string sErrDesc;
            format(sErrDesc, "Error creating thSTOP thread: %s",
                SErr.what());
            onError("K3API", sErrDesc.c_str());
        }
    }
    else if (getCurProcessState() == STOPPING)
    {
        ret = HCACK_REJECT;
    }
    else
    {
        ret = HCACK_CAN_NOT_PERFORM_NOW;
    }

    return ret;
}

void* K3API::thSTOP(void* pvParam)
{
    K3API* pDrv = static_cast<K3API*>(pvParam);
    assert(pDrv);
    
    if (pDrv->getCurProcessState() == PAUSED)
    {
#ifdef MATURITY_K3
        KGemResetTestOnResume();  
#endif
        KGemResumeAutotesting();
    }
    
    if(KResetTest() != K_OKAY)
    {
        if(pDrv->m_bAbortCalled)
        {
            pDrv->setProcessStateTriggerEvent(TRG_ABORT_FAIL);
        }
        else
        {
            pDrv->setProcessStateTriggerEvent(TRG_STOP_FAIL);
        }

        pDrv->onError("K3API", "Error performing KResetTest()");	
    }
    else
    {
        pDrv->m_bStartCalled = false;
    }

    return NULL;
}

void K3API::proc_STOP_EXEC(const std::string& sRCMD,
                           const CDataItem& diCommand, 
                           CDataItem& diRespond, 
                           eHCACK& HCACK)
{
    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    if(nParamCount == 0)
    {
        if(m_pSMControl->getState() == cgOnlineRemote)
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
        k3_wrongRCParam(sRCMD, "wrong params. count", HCACK);
    }
}

eHCACK K3API::onCmd_STOP_EXEC()
{
    eHCACK ret = HCACK_OTHER;

    if (canSwitchTo(GEM_READY) && !m_bStopExecCalled)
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
        catch (SyncErr& SErr) 
        {
            m_bStopExecCalled = false;

            std::string sErrDesc;
            format(sErrDesc, "Error creating thSTOP_EXEC thread: %s",
                SErr.what());
            onError("K3API", sErrDesc.c_str());
        }
    }
    else if (getCurProcessState() == GEM_READY)
    {
        ret = HCACK_REJECT;
    }
    else
    {
        ret = HCACK_CAN_NOT_PERFORM_NOW;
    }

    return ret;
}

void* K3API::thSTOP_EXEC(void* pvParam)
{
    K3API* pDrv = static_cast<K3API*>(pvParam);
    assert(pDrv);

    pDrv->k3_shutdownRT();

    return NULL;
}

void K3API::proc_GO_REMOTE(const std::string& sRCMD,
                           const CDataItem& diCommand, 
                           CDataItem& diRespond, 
                           eHCACK& HCACK)
{
    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    if(nParamCount == 0)
    {
        HCACK = onCmd_GO_REMOTE();
    }
    else
    {
        //this command should have no parameters, however
        //in order to be SEMI E5 compliant, we need to perform 
        //the following check and tell the host that all parameters are
        //unknown(do not exist).
        composeRCWrongParams(diCommand, diRespond, nParamCount);
        k3_wrongRCParam(sRCMD, "wrong params. count", HCACK);
    }
}

eHCACK K3API::onCmd_GO_REMOTE()
{
    eHCACK ret = HCACK_OTHER;

    if (getControlState() == cgOnlineRemote)
    {
        //do not process command if state is already remote
        ret = HCACK_REJECT;
    }
    else
    {
        eCGStateErr stateRet = goRemote();
        if(stateRet == cgSE_OK)
        {
            ret = HCACK_OK;
        }
        else
        {
            std::string sErrDesc;
            format(sErrDesc, "Error in onCmd_GO_REMOTE function: %s",
                CGStatesDesc::getStateErrDesc(stateRet));
            onError("K3API", sErrDesc.c_str());
        }
    }

    return ret;
}

void K3API::proc_GO_LOCAL(const std::string& sRCMD,
                          const CDataItem& diCommand, 
                          CDataItem& diRespond, 
                          eHCACK& HCACK)
{
    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    if(nParamCount == 0)
    {
        HCACK = onCmd_GO_LOCAL();
    }
    else
    {
        //this command should have no parameters, however
        //in order to be SEMI E5 compliant, we need to perform 
        //the following check and tell the host that all parameters are
        //unknown(do not exist).
        composeRCWrongParams(diCommand, diRespond, nParamCount);
        k3_wrongRCParam(sRCMD, "wrong params. count", HCACK);
    }
}

eHCACK K3API::onCmd_GO_LOCAL()
{
    eHCACK ret = HCACK_OTHER;

    if (getControlState() == cgOnlineLocal)
    {
        //do not process command if state is already local
        ret = HCACK_REJECT;
    }
    else
    {
        eCGStateErr stateRet = goLocal();
        if(stateRet == cgSE_OK)
        {
            ret = HCACK_OK;
        }
        else
        {
            std::string sErrDesc;
            format(sErrDesc, "Error in onCmd_GO_LOCAL function: %s",
                CGStatesDesc::getStateErrDesc(stateRet));
            onError("K3API", sErrDesc.c_str());
        }
    }

    return ret;
}

void K3API::proc_RESET_UNIT_COUNT(const std::string& sRCMD,
                                  const CDataItem& diCommand, 
                                  CDataItem& diRespond, 
                                  eHCACK& HCACK)
{
    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    if(nParamCount == 0)
    {
        HCACK = onCmd_RESET_UNIT_COUNT();
    }   
    else
    {
        //this command should have no parameters, however
        //in order to be SEMI E5 compliant, we need to perform 
        //the following check and tell the host that all parameters are
        //unknown(do not exist).
        composeRCWrongParams(diCommand, diRespond, nParamCount);
        k3_wrongRCParam(sRCMD, "wrong params. count", HCACK);
    }
}

eHCACK K3API::onCmd_RESET_UNIT_COUNT()
{
    SECS_U4 uiCount = 0;
    getCfg()->setVarValue("K3UnitCountProcessed", &uiCount);

    return HCACK_OK;
}

void K3API::proc_RESET_ACCUMULATORS(const std::string& sRCMD,
                                    const CDataItem& diCommand, 
                                    CDataItem& diRespond, 
                                    eHCACK& HCACK)
{
    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    if(nParamCount == 0)
    {
        HCACK = onCmd_RESET_ACCUMULATORS();
    }
    else
    {
        //this command should have no parameters, however
        //in order to be SEMI E5 compliant, we need to perform 
        //the following check and tell the host that all parameters are
        //unknown(do not exist).
        composeRCWrongParams(diCommand, diRespond, nParamCount);
        k3_wrongRCParam(sRCMD, "wrong params. count", HCACK);
    }
}

eHCACK K3API::onCmd_RESET_ACCUMULATORS()
{
    eHCACK ret = HCACK_OTHER;
                
    try
    {
        getARAMS()->resetAccumulators();
        ret = HCACK_OK;
    }
    catch (CGEMErr& GErr) 
    {
        std::string sErrDesc;
        format(sErrDesc, "Error in onCmd_RESET_ACCUMULATORS function: %s",
            GErr.what());
        onError("K3API", sErrDesc.c_str());
    }

    return ret;
}

void K3API::proc_ARAMS_STATE_CHANGE(const std::string& sRCMD,
                                    const CDataItem& diCommand, 
                                    CDataItem& diRespond, 
                                    eHCACK& HCACK)
{
    bool bARAMSCode = false;
    std::string sARAMSCode;
    unsigned int uiSymptomID;
    std::string sSymptomText;
    std::list<CDataItem> lstWrongParams;

    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    for (int i = 0; i < nParamCount; ++i)
    {
        std::string sCPNAME;
        processCP(diCommand, sCPNAME);

        if(sCPNAME == "ARAMSCode")
        {
            if(diCommand.GetNextDataType() == SEMI_A)
            {
                readSTR(diCommand, sARAMSCode);
            }
            else
            {
                addToRCWrongParamsList(sCPNAME, 3, lstWrongParams);
                diCommand.skipDataItem();
            }
            bARAMSCode = true;
        }
        else if(sCPNAME == "SympID")
        {   
            if(diCommand.GetNextDataType() == SEMI_U4)
            {
                diCommand.GetNextValueEx(SEMI_U4, &uiSymptomID, 1);
            }
            else
            {
                addToRCWrongParamsList(sCPNAME, 3, lstWrongParams);
                diCommand.skipDataItem();
            }
        }
        else if(sCPNAME == "SympText")
        {
            if(diCommand.GetNextDataType() == SEMI_A)
            {
                readSTR(diCommand, sSymptomText);
            }
            else
            {
                addToRCWrongParamsList(sCPNAME, 3, lstWrongParams);
                diCommand.skipDataItem();
            }
        }
        else
        {
            addToRCWrongParamsList(sCPNAME, 1, lstWrongParams);
            diCommand.skipDataItem();
        }
    }

    if(!bARAMSCode)
    {
        //the parameter is mandatory, but not given
        addToRCWrongParamsList("ARAMSCode", 1, lstWrongParams);
    }

    if(lstWrongParams.empty())
    {
        HCACK = onCmd_ARAMS_STATE_CHANGE(sARAMSCode, 
            uiSymptomID, sSymptomText); 
    }
    else
    {
        fillRCWrongParamsList(lstWrongParams, diRespond);
        k3_wrongRCParam(sRCMD, "wrong param.", HCACK);                
    }
}

eHCACK K3API::onCmd_ARAMS_STATE_CHANGE(const std::string& sState,
                                       unsigned int uiSymptomID, 
                                       const std::string& sSymptomText)
{
    eHCACK ret = HCACK_OTHER;
                
    try
    {
        std::string sEqCode;
        if(k3_getARAMSCode(sState, sEqCode))
        {
            if(m_pARAMS->switchTo(sEqCode.c_str(), 
                false, uiSymptomID, sSymptomText.c_str(), NULL, true))
            {
                ret = HCACK_OK;
            }
            else
            {
                ret = HCACK_REJECT;
            }
        }
        else
        {
            ret = HCACK_REJECT;       
        }
    }
    catch (CGEMErr& GErr) 
    {
        std::string sErrDesc;
        format(sErrDesc, "Error in onCmd_ARAMS_STATE_CHANGE function: %s",
            GErr.what());
        onError("K3API", sErrDesc.c_str());
    }

    return ret;
}

void K3API::proc_HANDLER_TEMP_SELECT(const std::string& sRCMD,
                                     const CDataItem& diCommand, 
                                     CDataItem& diRespond, 
                                     eHCACK& HCACK)
{
    bool bTemp = false;
    SECS_F4 fTemp = 0.0;
    
    std::list<CDataItem> lstWrongParams;

    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    for (int i = 0; i < nParamCount; ++i)
    {
        std::string sCPNAME;
        processCP(diCommand, sCPNAME);

        if(sCPNAME == "TEMPERATURE")
        {
            if(diCommand.GetNextDataType() == SEMI_F4)
            {
                diCommand.GetNextValueEx(SEMI_F4, &fTemp, 1);
            }
            else
            {
                //type is incorrect
                addToRCWrongParamsList(sCPNAME, 3, lstWrongParams);
                diCommand.skipDataItem();
            }
            bTemp = true;
        }
        else
        {
            //parameter is unknown
            addToRCWrongParamsList(sCPNAME, 1, lstWrongParams);
            diCommand.skipDataItem();
        }
    }

    if(!bTemp)
    {
        //the parameter is mandatory, but not given
        addToRCWrongParamsList("TEMPERATURE", 1, lstWrongParams);
    }

    if(lstWrongParams.empty())
    {
        HCACK = onCmd_HANDLER_TEMP_SELECT(fTemp);
    }
    else
    {
        fillRCWrongParamsList(lstWrongParams, diRespond);
        k3_wrongRCParam(sRCMD, "wrong param.", HCACK);                
    }
}

eHCACK K3API::onCmd_HANDLER_TEMP_SELECT(SECS_F4 fTemp)
{
    eHCACK ret = HCACK_OTHER;

    //TODO: add the call to select a handler temperature

    std::string sMsg;
    format(sMsg, "Set HANDLER temp: %f", fTemp);
    onDiag("K3API", sMsg.c_str());

    return ret;
}

void K3API::proc_SET_KALOS_VARS(const std::string& sRCMD,
                                const CDataItem& diCommand, 
                                CDataItem& diRespond, 
                                eHCACK& HCACK)
{
    std::list<KalosVar> lstVars;
    bool bVarDef = false;

    std::list<CDataItem> lstWrongParams;

    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    for (int i = 0; i < nParamCount; ++i)
    {
        std::string sCPNAME;
        processCP(diCommand, sCPNAME);

        if(sCPNAME == "VARDEF")
        {
            if (diCommand.GetNextDataType() == SEMI_L)
            {
                SECS_COUNT nVarsCount = diCommand.GetNextValue(SEMI_L);
                for(SECS_COUNT i = 0; i < nVarsCount; ++i)
                {
                    diCommand.GetNextValue(SEMI_L);
                    
                    KalosVar var;
                    readSTR(diCommand, var.m_sVarName);

                    diCommand.GetNextValue(SEMI_U1, &var.m_nType);
                    readSTR(diCommand, var.m_sVarValue);

                    lstVars.push_back(var);    
                }
            }
            else
            {
                //type is incorrect
                addToRCWrongParamsList(sCPNAME, 3, lstWrongParams);
                diCommand.skipDataItem();
            }
            bVarDef = true;
        }
        else
        {
            //parameter is unknown
            addToRCWrongParamsList(sCPNAME, 1, lstWrongParams);
            diCommand.skipDataItem();
        }
    }

    if(!bVarDef)
    {
        //the parameter is mandatory, but not given
        addToRCWrongParamsList("VARDEF", 1, lstWrongParams);
    }

    if(lstWrongParams.empty())
    {
        HCACK = onCmd_SET_KALOS_VARS(lstVars);
    }
    else
    {
        fillRCWrongParamsList(lstWrongParams, diRespond);
        k3_wrongRCParam(sRCMD, "wrong param.", HCACK);                
    }
}

eHCACK K3API::onCmd_SET_KALOS_VARS(const std::list<KalosVar>& lstVars)
{
    eHCACK ret = HCACK_OTHER;

    //TODO: add the call to set Kalos Vars

    std::list<KalosVar>::const_iterator iter;

    for(iter = lstVars.begin(); iter != lstVars.end(); ++iter)
    {
        const KalosVar& var = *iter;
        
        std::string sMsg;
        format(sMsg, "Set KALOS var: %s, %u, %s",
            var.m_sVarName.c_str(), var.m_nType, var.m_sVarValue.c_str());
        onDiag("K3API", sMsg.c_str());
    }

    return ret;
}

void K3API::proc_AUTORETEST(const std::string& sRCMD,
                            const CDataItem& diCommand, 
                            CDataItem& diRespond, 
                            eHCACK& HCACK)
{
    std::list<SECS_U4> lstBins;
    bool bBinID = false;

    std::list<CDataItem> lstWrongParams;

    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    for (int i = 0; i < nParamCount; ++i)
    {
        std::string sCPNAME;
        processCP(diCommand, sCPNAME);

        if(sCPNAME == "BINID")
        {
            if(diCommand.GetNextDataType() == SEMI_L)
            {
                SECS_COUNT nBinsCount = diCommand.GetNextValue(SEMI_L);
                for(SECS_COUNT i = 0; i < nBinsCount; ++i)
                {
                    SECS_U4 uiBin = 0;
                    diCommand.GetNextValue(SEMI_U4, &uiBin);
                    lstBins.push_back(uiBin);
                }
            }
            else
            {
                //type is incorrect
                addToRCWrongParamsList(sCPNAME, 3, lstWrongParams);
                diCommand.skipDataItem();
            }
            bBinID = true;
        }
        else
        {
            //parameter is unknown
            addToRCWrongParamsList(sCPNAME, 1, lstWrongParams);
            diCommand.skipDataItem();
        }
    }

    if(!bBinID)
    {
        //the parameter is mandatory, but not given
        addToRCWrongParamsList("BINID", 1, lstWrongParams);
    }

    if(lstWrongParams.empty())
    {
        HCACK = onCmd_AUTORETEST(lstBins);
    }
    else
    {
        fillRCWrongParamsList(lstWrongParams, diRespond);
        k3_wrongRCParam(sRCMD, "wrong param.", HCACK);                
    }
}

eHCACK K3API::onCmd_AUTORETEST(const std::list<SECS_U4>& lstBins)
{
    eHCACK ret = HCACK_OTHER;

    //TODO: add the call to AUTORETEST
    std::list<SECS_U4>::const_iterator iter;

    for(iter = lstBins.begin(); iter != lstBins.end(); ++iter)
    {
        std::string sMsg;
        format(sMsg, "AUTORETEST bin: %u", *iter);
        onDiag("K3API", sMsg.c_str());
    }

    return ret;    
}

void K3API::proc_HPP_SELECT(const std::string& sRCMD,
                            const CDataItem& diCommand, 
                            CDataItem& diRespond, 
                            eHCACK& HCACK)
{
    std::string sHPPID;
    bool bHPPID = false;

    std::list<CDataItem> lstWrongParams;

    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    for (int i = 0; i < nParamCount; ++i)
    {
        std::string sCPNAME;
        processCP(diCommand, sCPNAME);
    
        if(sCPNAME == "PPID")
        {
            if(diCommand.GetNextDataType() == SEMI_A)        
            {
                readSTR(diCommand, sHPPID);
            }
            else
            {
                //type is incorrect
                addToRCWrongParamsList(sCPNAME, 3, lstWrongParams);
                diCommand.skipDataItem();
            }
            bHPPID = true;
        }
        else
        {
            //parameter is unknown
            addToRCWrongParamsList(sCPNAME, 1, lstWrongParams);
            diCommand.skipDataItem();
        }
    }

    if(!bHPPID)
    {
        //the parameter is mandatory, but not given
        addToRCWrongParamsList("PPID", 1, lstWrongParams);
    }

    if(lstWrongParams.empty())
    {
        HCACK = onCmd_HPP_SELECT(sHPPID);
    }
    else
    {
        fillRCWrongParamsList(lstWrongParams, diRespond);
        k3_wrongRCParam(sRCMD, "wrong param.", HCACK);                
    }
}

eHCACK K3API::onCmd_HPP_SELECT(const std::string& sPPID)
{
    eHCACK ret = HCACK_OTHER;

    //TODO: add the call to HPP-SELECT
    std::string sMsg;
    format(sMsg, "HPP-SELECT: %s", sPPID.c_str());
    onDiag("K3API", sMsg.c_str());

    return ret;    
}

void K3API::proc_SUBSTRATE_CLEAR(const std::string& sRCMD,
                                 const CDataItem& diCommand, 
                                 CDataItem& diRespond, 
                                 eHCACK& HCACK)
{
    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    if(nParamCount == 0)
    {
        HCACK = onCmd_SUBSTRATE_CLEAR();
    }
    else
    {
        //this command should have no parameters, however
        //in order to be SEMI E5 compliant, we need to perform 
        //the following check and tell the host that all parameters are
        //unknown(do not exist).
        composeRCWrongParams(diCommand, diRespond, nParamCount);
        k3_wrongRCParam(sRCMD, "wrong params. count", HCACK);
    }
}

eHCACK K3API::onCmd_SUBSTRATE_CLEAR()
{
    eHCACK ret = HCACK_OTHER;
    
    //TODO: add the call to SUBSTRATE-CLEAR
    onDiag("K3API", "SUBSTRATE-CLEAR");
 
    return ret;
}

eMsgErr K3API::onHostRemoteCommandEnh(const CDataItem& diCommand, 
                                      CDataItem& diRespond, 
                                      eHCACK& HCACK)
{
    eMsgErr ret = S9_OK;

    try
    {
        SECS_COUNT nCount = diCommand.GetFirstValue(SEMI_L);
        if (nCount != 4)
        {
            onError("K3API", "Error in hostRemoteCommandEnh function,"
                " wrong SECS message");
            return S9_IDN;
        }

        //STEP 1: read DATAID
        readDATAID(diCommand);

        //STEP2: read OBJSPEC
        std::string sObjSpec;
        readSTR(diCommand, sObjSpec);

        //STEP3: read RCMD
        std::string sRCMD;
        readSTR(diCommand, sRCMD);

        if(m_bDiag)
        {
            std::string sMsg;
            format(sMsg, "Received the '%s' enhanced command from the Host", 
                sRCMD.c_str());
            onDiag("K3API",  sMsg.c_str());
        }

        //DETERMINE the COMMAND to be processed
        if (sRCMD == "PP-SELECT")
        {
            proc_PP_SELECT(sRCMD, diCommand, diRespond, HCACK);
        }
        else if (sRCMD == "DEFINE-DATALOG-PLAN")
        {
            proc_DEFINE_DATALOG_PLAN(sRCMD, diCommand, diRespond, HCACK);
        }
        else if (sRCMD == "DISABLE-SITE")
        {
            proc_DISABLE_SITE(sRCMD, diCommand, diRespond, HCACK);
        }
        else if (sRCMD == "ENABLE-SITE")
        {
            proc_ENABLE_SITE(sRCMD, diCommand, diRespond, HCACK);
        }
        else if (sRCMD == "START")
        {
            proc_START(sRCMD, diCommand, diRespond, HCACK);
        }
        else
        {
            HCACK = HCACK_CMD_NOT_EXIST;
        }

        if(m_bDiag)
        {
            std::string sMsg;
            format(sMsg, "%s command returned: %s", sRCMD.c_str(), 
                CGStatesDesc::getHCACKDesc(HCACK));
            onDiag("K3API",  sMsg.c_str());
        }
    }
    catch (SECSError::SECS_error& MErr) 
    {
        ret = S9_IDN;

        std::string sErrDesc;
        format(sErrDesc, "Error in hostRemoteCommandEnh function: %s",
            MErr.ExDescription());
        onError("K3API", sErrDesc.c_str());
    }
    catch (CGEMErr& GErr)
    {
        HCACK = HCACK_OTHER;

        std::string sErrDesc;
        format(sErrDesc, "Error in hostRemoteCommandEnh function: %s",
            GErr.what());
        onError("K3API", sErrDesc.c_str());
    }

    return ret;
}

void K3API::proc_DATALOGDATASETS(std::list<CDataItem>& lstWrongParams,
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
                    mapDStoFile(szTempDSName, dlDataSet.m_sDataSet);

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

void K3API::proc_DATALOGPLANNAME(std::list<CDataItem>& lstWrongParams,
                                 const std::string& sCPNAME, 
                                 const CDataItem& diCommand, 
                                 TSEMDLPlan& dlPlan)
{
    if(diCommand.GetNextDataType() == SEMI_A)
    {
        readSTR(diCommand, dlPlan.m_sDLPlanName);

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

void K3API::proc_DATALOGBYTESTYPE(std::list<CDataItem>& lstWrongParams,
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
                SECS_COUNT nCount = diCommand.GetNextValue(SEMI_L);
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

void K3API::proc_DATALOGBYTESID(std::list<CDataItem>& lstWrongParams,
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
                SECS_COUNT nCount = diCommand.GetNextValue(SEMI_L);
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

void K3API::proc_DATALOGOPTION(std::list<CDataItem>& lstWrongParams,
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

void K3API::proc_DEFINE_DATALOG_PLAN(const std::string& sRCMD,
                                     const CDataItem& diCommand, 
                                     CDataItem& diRespond, 
                                     eHCACK& HCACK)
{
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
        if(m_pSMControl->getState() == cgOnlineRemote)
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
        k3_wrongRCParam(sRCMD, "wrong param.", HCACK);                
    }
}

eHCACK K3API::onCmd_DEFINE_DATALOG_PLAN(const TSEMDLPlan& dlPlan)
{
    eHCACK ret = HCACK_OK;

    if (getCurProcessState() == READY ||
        getCurProcessState() == PAUSED)
    {
        m_pDLPlans->add(dlPlan);        
    }
    else
    {
        ret = HCACK_CAN_NOT_PERFORM_NOW;
    }
    
    return ret;
}

void K3API::proc_SITELIST(std::list<CDataItem>& lstWrongParams, 
                          const std::string& sCPNAME, 
                          const CDataItem& diCommand, 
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

void K3API::proc_DISABLE_SITE(const std::string& sRCMD,
                              const CDataItem& diCommand, 
                              CDataItem& diRespond, 
                              eHCACK& HCACK)
{
    bool bSites = false;
    std::list<SECS_U4> lstSites;

    std::list<CDataItem> lstWrongParams;

    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    for (int i = 0; i < nParamCount; ++i)
    {
        std::string sCPNAME;
        processCP(diCommand, sCPNAME);

        if(sCPNAME == "DISABLESITELIST")
        {
            proc_SITELIST(lstWrongParams, sCPNAME, diCommand, lstSites);
            bSites = true;
        }
        else
        {
            //parameter is unknown
            addToRCWrongParamsList(sCPNAME, 1, lstWrongParams);
            diCommand.skipDataItem();
        }
    }

    if(!bSites)
    {
        //the parameter is mandatory, but not given
        addToRCWrongParamsList("DISABLESITELIST", 1, lstWrongParams);
    }

    if(lstWrongParams.empty())
    {
        if(m_pSMControl->getState() == cgOnlineRemote)
        {
            HCACK = onCmd_DISABLE_SITE(lstSites);
        }
        else
        {
            HCACK = HCACK_CAN_NOT_PERFORM_NOW;
        }
    }
    else
    {
        fillRCWrongParamsList(lstWrongParams, diRespond);
        k3_wrongRCParam(sRCMD, "wrong param.", HCACK);                
    }
}

eHCACK K3API::onCmd_DISABLE_SITE(const std::list<SECS_U4>& lstSites)
{
    eHCACK ret = HCACK_OTHER;

    if (getCurProcessState() == READY ||
        getCurProcessState() == PAUSED)
    {

        //the TSEM standard defines that DISABLE-SITE command
        //sites list parameter should be a subset of 
        //list of sites that were enabled during PP-SELECT

        //WARNING: the check below assumes that list of sites
        //are already sorted
        if(!std::includes(m_lstPPSelectSites.begin(),
                          m_lstPPSelectSites.end(),
                          lstSites.begin(),
                          lstSites.end()))
        {
            return ret;
        }

        if(lstSites.empty())
        {
            //disable all sites. Select initial list
            m_lstDisabledSites.assign(m_lstPPSelectSites.begin(),
                m_lstPPSelectSites.end());
        }
        else
        {
            //disable only selected
            m_lstDisabledSites.assign(lstSites.begin(),
                lstSites.end());
        }

        if(k3_setModules(m_lstDisabledSites, false))
        {
            k3_updateSiteListVar("TsemEnabledSites");
            ret = HCACK_OK;;
        }
        else
        {
            m_lstDisabledSites.clear();
        }
    }
    else
    {
        ret = HCACK_REJECT;
    }
    return ret;
}

void K3API::proc_ENABLE_SITE(const std::string& sRCMD,
                             const CDataItem& diCommand, 
                             CDataItem& diRespond, 
                             eHCACK& HCACK)
{
    bool bSites = false;
    std::list<SECS_U4> lstSites;

    std::list<CDataItem> lstWrongParams;

    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    for (int i = 0; i < nParamCount; ++i)
    {
        std::string sCPNAME;
        processCP(diCommand, sCPNAME);

        if(sCPNAME == "ENABLESITELIST")
        {
            proc_SITELIST(lstWrongParams, sCPNAME, diCommand, lstSites);
            bSites = true;
        }
        else
        {
            //parameter is unknown
            addToRCWrongParamsList(sCPNAME, 1, lstWrongParams);
            diCommand.skipDataItem();
        }
    }

    if(!bSites)
    {
        //the parameter is mandatory, but not given
        addToRCWrongParamsList("ENABLESITELIST", 1, lstWrongParams);
    }

    if(lstWrongParams.empty())
    {
        if(m_pSMControl->getState() == cgOnlineRemote)
        {
            HCACK = onCmd_ENABLE_SITE(lstSites);
        }
        else
        {
            HCACK = HCACK_CAN_NOT_PERFORM_NOW;
        }
    }
    else
    {
        fillRCWrongParamsList(lstWrongParams, diRespond);
        k3_wrongRCParam(sRCMD, "wrong param.", HCACK);                
    }
}

eHCACK K3API::onCmd_ENABLE_SITE(const std::list<SECS_U4>& lstSites)
{
    eHCACK ret = HCACK_OTHER;

    if (getCurProcessState() == READY ||
        getCurProcessState() == PAUSED)
    {
        //the TSEM standard defines that ENABLE-SITE command
        //sites list parameter should be a subset of 
        //list of sites that were enabled during DISABLE-SITE

        //WARNING: the check below assumes that list of sites
        //are already sorted
        if(!std::includes(m_lstDisabledSites.begin(),
                          m_lstDisabledSites.end(),
                          lstSites.begin(),
                          lstSites.end()))
        {
            return ret;
        }

        if(lstSites.empty())
        {
            //enable all sites. Select disabled list
            m_lstEnabledSites.assign(m_lstDisabledSites.begin(),
                m_lstDisabledSites.end());
        }
        else
        {
            //enable only selected
            m_lstEnabledSites.assign(lstSites.begin(),
                lstSites.end());
        }

        if(k3_setModules(m_lstEnabledSites, true))
        {
            k3_updateSiteListVar("TsemEnabledSites");
            ret = HCACK_OK;;
        }
        else
        {
            m_lstEnabledSites.clear();
        }
    }
    else
    {
        ret = HCACK_REJECT;
    }
    return ret;
}

void K3API::proc_PP_SELECT(const std::string& sRCMD,
                           const CDataItem& diCommand, 
                           CDataItem& diRespond, 
                           eHCACK& HCACK)
{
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
                readSTR(diCommand, sPARAM);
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
                readSTR(diCommand, sPPID);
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
        if(m_pSMControl->getState() == cgOnlineRemote)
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
        k3_wrongRCParam(sRCMD, "wrong param.", HCACK);                
    }
}

eHCACK K3API::onCmd_PP_SELECT(const char* pszPPID,
                              const std::list<SECS_U4>& lstSites)
{
    eHCACK ret = HCACK_OTHER;

    if (getCurProcessState() == IDLE && canSwitchTo(SETTING_UP) &&
        !m_bStopExecCalled)
    {
        char* pszName = NULL;
        PPSelectPrm* pPrm = NULL;
        try
        {
            
            if(lstSites.empty())
            {
                //if PP-SELECT command has no SITELIST parameter
                //or it is empty we assume that all current test sites
                //should be initially enabled
                k3_getCurrentModules(m_lstPPSelectSites);
                if(!k3_setModules(m_lstPPSelectSites, true))
                {
                    return ret;
                }
            }
            else
            {
                if(!k3_setModules(lstSites, true))
                {
                    return ret;
                }
                m_lstPPSelectSites.assign(lstSites.begin(), lstSites.end());
            }


            //this string will be deleted in called thread
            pszName = new char[strlen(pszPPID) + 1];
            strcpy(pszName, pszPPID);

            if (m_pThPPSelect)
            {
                delete m_pThPPSelect;
                m_pThPPSelect = NULL;
            }


            //this will be deleted in called thread
            pPrm = new PPSelectPrm;
            pPrm->m_pDrv = this;
            pPrm->m_pszPPID = pszName;
    

            m_pThPPSelect = new Thread(thPP_SELECT, pPrm);
            ret = HCACK_DEFERRED_RUN;
        }
        catch (SyncErr& SErr) 
        {
            delete[] pszName;
            delete pPrm;

            std::string sErrDesc;
            format(sErrDesc, "Error creating thPP_SELECT thread: %s",
                SErr.what());
            onError("K3API", sErrDesc.c_str());
        }
    }
    else if (getCurProcessState() == SETTING_UP ||
        getCurProcessState() == READY)
    {
        ret = HCACK_REJECT;
    }
    else
    {
        ret = HCACK_CAN_NOT_PERFORM_NOW;
    }

    return ret;
}

void* K3API::thPP_SELECT(void* pvParam)
{
    PPSelectPrm* pPrm = static_cast<PPSelectPrm*>(pvParam);
    assert(pPrm);

    K3API* pDrv = static_cast<K3API*>(pPrm->m_pDrv);
    char* pszPPName = pPrm->m_pszPPID;

    int nSize = pDrv->getPPSize(pszPPName);
    char* pszBody = NULL;
    if (nSize > 0)
    {
        pszBody = new char[nSize + 1];
        memset(pszBody, 0, nSize + 1);
        if(pDrv->getPPData(pszPPName, (unsigned char*)pszBody, nSize))
        {
            try
            {
                K3PP pp(pszBody);
                // we don't proceed the return of KLoadProgram because we 
                // receive appropriate messages about completion of 
                // this operation
                KLoadProgram(pp.getProjectFile(), pp.getProgram());

                pDrv->m_sPPExecName = pszPPName;
                pDrv->m_sPPExecVersion = pp.getVersion();
            }
            catch (CGEMErr& GErr)
            {
                pDrv->onMsg_LoadStart();
                std::string sErrDesc;
                format(sErrDesc, "Can not load '%s' Process Program: %s",
                    pszPPName, GErr.what());
                pDrv->onError("K3API", sErrDesc.c_str());
                pDrv->onMsg_LoadFail();
            }
        }
        else
        {
            pDrv->onMsg_LoadStart();
            std::string sErrDesc;
            format(sErrDesc, "Can not load '%s' Process Program, "
                " pp read error", pszPPName);
            pDrv->onError("K3API", sErrDesc.c_str());
            pDrv->onMsg_LoadFail();
        }
    }
    else
    {
        pDrv->onMsg_LoadStart();
        std::string sErrDesc;
        format(sErrDesc, "Can not load '%s' Process Program, "
            " pp size error", pszPPName);
        pDrv->onError("K3API", sErrDesc.c_str());
        pDrv->onMsg_LoadFail();
    }
    delete[] pszBody;
    delete[] pszPPName;
    delete pPrm;

    return 0;
}

void K3API::proc_START(const std::string& sRCMD,
                       const CDataItem& diCommand, 
                       CDataItem& diRespond, 
                       eHCACK& HCACK)
{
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
        if(m_pSMControl->getState() == cgOnlineRemote)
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
        k3_wrongRCParam(sRCMD, "wrong param.", HCACK);                
    }
}

eHCACK K3API::onCmd_START(const TSEMDLPlan& dlPlan, 
                          const std::list<SECS_U4>& lstSites)
{
    eHCACK ret = HCACK_OTHER;

    if (getCurProcessState() == READY &&
        canSwitchTo(EXECUTING) && 
        !m_bStartCalled)
    {
        //m_bStartCalled flag will prevent from  reentry to this function 
        //if previously this function was called. Flag will reset 
        //in appropriate thread function when operation is finish 
        //or in the following catch block.

        try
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
                return ret;
            }

            if(lstSites.empty())
            {
                //use the same sites as PP-SELECT defines
                m_lstStartSites.assign(m_lstPPSelectSites.begin(), 
                    m_lstPPSelectSites.end());
            }
            else
            {
                //use sites defined by START
                if(!k3_setModules(lstSites, true))
                {
                    return ret;
                }
                m_lstStartSites.assign(lstSites.begin(), lstSites.end());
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

            m_bStartCalled = true;
            m_pThStart = new Thread(thSTART, this);
            ret = HCACK_DEFERRED_RUN;
        }
        catch (SyncErr& SErr) 
        {
            m_bStartCalled = false;

            std::string sErrDesc;
            format(sErrDesc, "Error creating thSTART thread: %s",
                SErr.what());
            onError("K3API", sErrDesc.c_str());
        }
    }
    else if (getCurProcessState() == EXECUTING)
    {
        ret = HCACK_REJECT;
    }
    else
    {
        ret = HCACK_CAN_NOT_PERFORM_NOW;
    }

    return ret;
}

void* K3API::thSTART(void* pvParam)
{
    K3API* pDrv = static_cast<K3API*>(pvParam);
    assert(pDrv);

    int iRet = KGemStartTest();

    if(iRet != K_OKAY)
    {
        pDrv->setProcessStateTriggerEvent(TRG_START_FAIL);

        std::string sErrDesc;
        format(sErrDesc, "KGemStartTest() returned err %d", iRet);
        pDrv->onError("K3API", sErrDesc.c_str());
    }

    pDrv->m_bStartCalled = false;    

    return NULL;
}

bool K3API::validatePP(const char* pszPPID, unsigned char* pBody, 
                       unsigned int uiSize)
{
    bool bRet = false;   
    
    try
    {
        //step 1: check, if pBody is a valid XML
        K3PP pp((char*)pBody);
        if (strcmp(pp.getType(), "K3PP") == 0 &&
            strcmp(pp.getVersion(), "1.0") == 0)
        {
            File file(pp.getProjectFile(), "r");

            //step 3: check, if configuration exists
            char szSect[MAX_KALOS_SECT + 1] = {0};
            if ((GetPrivateProfileSectionNames(szSect, 
                MAX_KALOS_SECT, 
                pp.getProjectFile())) != 0)
            {
                char* psect = szSect;
                while (*psect != '\0')
                {
                    if (strcmp(pp.getProgram(), psect) == 0)
                    {
                        //verification is OK
                        bRet = true;
                        break;
                    }
                    psect += strlen(psect) + 1; 
                }
            }
        }
    }
    catch (CGEMErr& GErr)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error while validating the PP '%s': %s",
            pszPPID, GErr.what());

        onError("K3API", sErrDesc.c_str());
    }
    return bRet;   
}

LRESULT CALLBACK K3API::WindowProcMsg(HWND hWnd, UINT msg,
                                   WPARAM wParam, LPARAM lParam)
{
    try
    {
        switch(msg)
        {
            case WM_DESTROY:
                PostQuitMessage(0); 
                break;

            case KM_MSGBOX_INTERCEPT:	
                onMsg_PopupMsg(wParam, lParam);
                break;

            case KM_KNET_RUNTIME_NOTIFY_SHUTDOWN:
                onMsg_Shutdown();
                break;

            case KM_TEST_FP_MODULE_MASK:
                onMsg_SiteChange();
                break;

            case KM_TEST_LOAD_START:
                onMsg_LoadStart();
                break;

            case KM_TEST_LOAD_PROGRAM_FAIL:
            case KM_TEST_LOAD_DEVICELIB_FAIL:
                onMsg_LoadFail();
                break;

            case KM_TEST_LOAD_PROGRAM:
                onMsg_LoadEnd(wParam, lParam);
                break;

            case KM_TEST_SET_OPERATOR:
                onMsg_SetOperatorName();
                break;

            case KM_TEST_SET_COMMENT:
                onMsg_SetComment();
                break;

            case KM_TEST_SET_USERCOMMENT:
                onMsg_SetUserComment();
                break;

            case KM_TEST_SET_LOTNUM:
                onMsg_SetLotNum();
                break;

            case KM_TEST_SET_DEVICE:
                onMsg_SetDeviceName();
                break;

            case KM_TEST_READY:
                onMsg_TestReady(wParam, lParam);
                break;

            case KM_TEST_TESTING:
                onMsg_TestTesting(wParam, lParam);
                break;

            case KM_TEST_RESULT:
                onMsg_TestResult(wParam, lParam);
                break;
				
			case KM_KNET_SEND_BIN_INFO:
                onMsg_BinInfo(wParam, lParam);
                break;

            case KM_TEST_PAUSE_AUTOTEST:
                onMsg_Pause();
                break;

            case KM_TEST_RESUME_AUTOTEST:
                onMsg_Resume();
                break;

            case KM_TEST_SET_ALARM:
                onMsg_SetAlarm(wParam, lParam);
                break;

            case KM_TEST_CLEAR_ALARM:
                onMsg_ClearAlarm(wParam, lParam);
                break;

            case KM_TEST_ERROR:
                onMsg_TestError();
                break;

            case KM_TEST_NOTREADY:
                onMsg_TestNotReady();
                break;

            case KM_TEST_START_OF_WAFER:
                onMsg_StartOfWafer(wParam);
                break;

            case KM_TEST_END_OF_WAFER:
                onMsg_EndOfWafer();
                break;

            case KM_TEST_END_OF_LOT:
                onMsg_EndOfLot();
                break;

            case KM_TEST_ABORT_TESTING:
                onMsg_Abort();
                break;
        }
    }
    catch (CGEMErr& GErr)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error while processing KNET msg: %s",
            GErr.what());
        onError("K3API", sErrDesc.c_str());
    }
    catch (...)
    {
        onError("K3API", "Unknown error while processing KNET msg");
    }

    return CallWindowProc(m_lpfnOldWndProcMsg, hWnd, msg, wParam, lParam);
}

LRESULT CALLBACK K3API::WindowProcLog(HWND hWnd, UINT msg,
                                      WPARAM wParam, LPARAM lParam)
{
    try
    {
        switch(msg)
        {
            case WM_DESTROY:
                PostQuitMessage(0); 
                break;

            case KM_TEST_DATALOG:
                onMsg_Datalog(wParam, lParam);
                break;
        }
    }
    catch (CGEMErr& GErr)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error while processing KNET datalog msg: %s",
            GErr.what());
        onError("K3API", sErrDesc.c_str());
    }
    catch (...)
    {
        onError("K3API", "Unknown error while processing KNET datalog msg");
    }

    return CallWindowProc(m_lpfnOldWndProcLog, hWnd, msg, wParam, lParam);
}

LRESULT CALLBACK cgem::WindowProcHelperMsg(HWND hWnd, WORD msg,
                                  WPARAM wParam, LPARAM lParam)
{
    // Get a K3API pointer associated with this window
    K3API* pDrv = reinterpret_cast<K3API*>(GetWindowLong(hWnd, GWL_USERDATA));
    assert(pDrv);

    // Redirect messages to the window procedure of the associated window
    return pDrv->WindowProcMsg(hWnd, msg, wParam, lParam);
}

LRESULT CALLBACK cgem::WindowProcHelperLog(HWND hWnd, WORD msg,
                                  WPARAM wParam, LPARAM lParam)
{
    // Get a K3API pointer associated with this window
    K3API* pDrv = reinterpret_cast<K3API*>(GetWindowLong(hWnd, GWL_USERDATA));
    assert(pDrv);

    // Redirect messages to the window procedure of the associated window
    return pDrv->WindowProcLog(hWnd, msg, wParam, lParam);
}

LRESULT CALLBACK cgem::CBTProc(int code, WPARAM wParam, LPARAM lParam)
{
    // The CBT hook procedure
    // It is called during CreateWindow call before WindowProc receives any 
    // messages its job is to set per-window K3API pointer to the one 
    // passed through lpParam to CreateWindow

    if (code != HCBT_CREATEWND) 
    {
        return 0;
    }
    // Grab a pointer passed to CreateWindow as lpParam
    std::pair<K3API*, HHOOK>* pVal = (std::pair<K3API*, HHOOK>*) 
        LPCBT_CREATEWND(lParam)->lpcs->lpCreateParams;

    if(pVal)
    {
        // Only handle this window if it wasn't handled before, 
        // to prevent re-hooking windows when CreateWindow is called 
        // recursively i.e., when we create windows from a WM_CREATE handler
        if (pVal->first) 
        {
            // Stash the associated K3API pointer, 
            // which is the first member of the pair, 
            // into per-window data area
            SetWindowLong((HWND)wParam, GWL_USERDATA, (LONG)pVal->first);

            // Mark this window as handled
            pVal->first = 0;
        }
        // Call the next hook in chain, using the second member of the pair
        return CallNextHookEx(pVal->second, code, wParam, lParam);
    }
    else
    {
        return 0;
    }
}

unsigned int __stdcall K3API::thRecvLoopMsg(void* pvParam)
{
    K3API* pDrv = static_cast<K3API*>(pvParam);
    assert(pDrv);

    pDrv->createRecvWnd(RECV_WND_NAME_MSG, pDrv->m_hwndRecvMsg, 
        pDrv->m_lpfnOldWndProcMsg, (LONG)WindowProcHelperMsg);

    return NULL;
}

unsigned int __stdcall K3API::thRecvLoopLog(void* pvParam)
{
    K3API* pDrv = static_cast<K3API*>(pvParam);
    assert(pDrv);
    
    pDrv->createRecvWnd(RECV_WND_NAME_LOG, pDrv->m_hwndRecvLog, 
        pDrv->m_lpfnOldWndProcLog, (LONG)WindowProcHelperLog);

    return NULL;
}

void K3API::createRecvWnd(const char* pszWndName, HWND& hwnd, WNDPROC& oldProc, 
                          LONG curProc)
{
    // Install the CBT hook
    // Hook the thread immediately before, and unhook it immediately 
    // after CreateWindow call since the hook procedure can 
    // only process window creation notifications.
    HHOOK hook = SetWindowsHookEx(WH_CBT, CBTProc, 0, GetCurrentThreadId());
    assert(hook);

    // Pass a pair consisting of K3API object pointer and hook as lpParam
    std::pair<K3API*, HHOOK> val(this, hook);

    // Create window
    hwnd = CreateWindow("STATIC", pszWndName,
        WS_POPUP, 0, 0, 0, 0, NULL, NULL, NULL, &val);

    // Unhook, since the hook is no more required
    UnhookWindowsHookEx(hook);

    if(hwnd != NULL)
    {
        oldProc = (WNDPROC)SetWindowLong(hwnd, GWL_WNDPROC, curProc);
        
        //hide window
        ShowWindow(hwnd, SW_HIDE);

        BOOL bQuit = FALSE;

        // message loop to process user input 
        while(!bQuit) 
        { 
            DWORD dwResult = MsgWaitForMultipleObjectsEx(1, 
                &m_hQuitEvent, INFINITE, QS_ALLINPUT, 0);

            switch (dwResult)
            {
                case WAIT_OBJECT_0:
                {
                    bQuit = TRUE;
                }
                break;

                default:
                {
                    MSG msg; 
                    while(PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
                    {
                        if (msg.message == WM_QUIT)
                        {
                            bQuit = TRUE;
                        }
                        else
                        {
                            //TranslateMessage(&msg);
                            DispatchMessage(&msg); 
                        }
                    }
                }
                break;
            }
        } 
        DestroyWindow(hwnd);
    } 
}

void* K3API::thCheckCoreSoft(void* pvParam)
{
    K3API* pDrv = static_cast<K3API*>(pvParam);
    assert(pDrv);
    
    while (!pDrv->m_bTerminate)
    {
        if(!pDrv->m_pCfg->isAnyAlarmSet())
        {
            if(pDrv->k3_waitCoreSoftInit())
            {
                if (pDrv->k3_connectRT())
                {
                    while (pDrv->k3_coreSoftWatchDog())
                    {
                    }
                }   
            }
        }
        Sleep(MUTEX_WAIT_TIMEOUT);
    }

    return NULL;
}

bool K3API::k3_isW32MutexExist(const char* pszHandleName)
{
    HANDLE handle = OpenMutex(SYNCHRONIZE, FALSE, pszHandleName);
    if(handle)
    {
        WaitForSingleObject(handle, INFINITE);
        CloseHandle(handle);

        return true;
    }
    return false;
}

bool K3API::k3_waitCoreSoftInit()
{
    //Change process state and notify host
    if (canSwitchTo(GEM_READY))
    {
        switchTo(GEM_READY);
    }

    bool bIsTTExist = false;
    bool bIsFPExist = false;

    //wait until TTarget creates a mutex
    while (!bIsTTExist)
    {
        bIsTTExist = k3_isW32MutexExist(MUT_TTARGET);
        
        if (m_bTerminate)
        {
            return false;
        }
        Thread::sleep(MUTEX_WAIT_TIMEOUT);
    }   

    //Change process state and notify host
    if (getCurProcessState() == GEM_READY &&
        canSwitchTo(INIT))
    {
        setProcessStateTriggerEvent(TRG_START_EXEC_BEGIN);
        switchTo(INIT);
    }

    //wait until frontpanel is also available or
    //the ttarget is closed
    while (!bIsFPExist && bIsTTExist)
    {
        bIsTTExist = k3_isW32MutexExist(MUT_TTARGET);
        bIsFPExist = k3_isW32MutexExist(MUT_FPANEL);

        if (m_bTerminate)
        {
            return false;
        }
        Thread::sleep(MUTEX_WAIT_TIMEOUT);
    }

    if(!bIsTTExist || !bIsFPExist)
    {
        k3_startExecFailed();
    }

    return bIsTTExist && bIsFPExist;
}

bool K3API::k3_coreSoftWatchDog()
{
    bool bRet = false;

    bool bIsTTExist = true;
    bool bIsFPExist = true;
    
    while (bIsFPExist && bIsTTExist)
    {
        bIsFPExist = k3_isW32MutexExist(MUT_FPANEL);
        bIsTTExist = k3_isW32MutexExist(MUT_TTARGET);

        if (m_bTerminate)
        {
            return false;
        }

        Sleep(MUTEX_WAIT_TIMEOUT);
    }

    if(!m_bShutdownReceived && m_bRTConnected)
    {
        onMsg_SetCoreSoftwareAlarm();
    
        while (!(bIsFPExist && bIsTTExist))
        {
            bIsFPExist = k3_isW32MutexExist(MUT_FPANEL);
            bIsTTExist = k3_isW32MutexExist(MUT_TTARGET);

            if (m_bTerminate)
            {
                return false;
            }

            if(bIsFPExist == false &&
               bIsTTExist == false)
            {
                break;
            }

            Sleep(MUTEX_WAIT_TIMEOUT);
        }

        if(bIsFPExist && bIsTTExist)
        {
            onMsg_ClearCoreSoftwareAlarm();
        }

        bRet = true;
    }
    else
    {
        setProcessStateTriggerEvent(TRG_STOP_EXEC_BEGIN);

        while (bIsTTExist)
        {
            bIsTTExist = k3_isW32MutexExist(MUT_TTARGET);

            if (m_bTerminate)
            {
                return false;
            }

            Sleep(MUTEX_WAIT_TIMEOUT);
        }

        setProcessStateTriggerEvent(TRG_STOP_EXEC_END);

        m_bShutdownReceived = false;
        m_bStopExecCalled = false;
    }

    return bRet;
}

bool K3API::k3_connectRT()
{
    bool bRet = false;
    try
    {
        //if we call a thConnectRT instead of creating a thread,
        //the FrontPanel application can not run.
        Thread th(thConnectRT, this);
        bRet = true;
    }
    catch (SyncErr& SErr) 
    {
        std::string sErrDesc;
        format(sErrDesc, "Error creating thConnectRuntime() thread: %s",
            SErr.what());
        onError("K3API", sErrDesc.c_str());
    }
    return bRet;
}

void* K3API::thConnectRT(void* pvParam)
{
    K3API* pDrv = static_cast<K3API*>(pvParam);
    assert(pDrv);

    int iRet = KConnectRuntime();
    if (iRet == K_OKAY)
    {
        pDrv->m_bRTConnected = true;
        KNotifyEvents(pDrv->m_hwndRecvMsg);
        KNotifyShutdown(pDrv->m_hwndRecvMsg);
        KSetSetgetModule(pDrv->m_iSetGetModule);

        //note that datalog messages are routed 
        //to another window
        KNotifyDatalog(pDrv->m_hwndRecvLog);

#ifdef MATURITY_K3 
        UINT uiVendorNumber = KGetVendorId();
        UINT uiSystemNumber = KGetSystemNumber();

        char szSerialNum[32] = {0};
        sprintf(szSerialNum, "%X-%X", uiVendorNumber, uiSystemNumber);

        pDrv->k3_setStrVar("AramsEqpSerialNum", szSerialNum);
        pDrv->k3_setStrVar("TsemEquipSerialID", szSerialNum);
#endif

        //Change process state and notify host
        if (pDrv->getCurProcessState() == INIT &&
            pDrv->canSwitchTo(IDLE))
        {
            pDrv->setProcessStateTriggerEvent(TRG_START_EXEC_END);
            pDrv->switchTo(IDLE);
        }
    }
    else
    {
        pDrv->m_bRTConnected = false;
        pDrv->k3_startExecFailed();

        std::string sErrDesc;
        format(sErrDesc, "Error connecting Kalos runtime: %d",
            iRet);
        pDrv->onError("K3API", sErrDesc.c_str());
    }

    return NULL;
}

void K3API::k3_shutdownRT()
{
    KSendAppShutdown();
    KCloseRuntime();

    HWND hWnd;
    if ((hWnd = FindWindow(NULL, _T("Target Manager Viewer"))))
    {
        SendNotifyMessage(hWnd, KM_CLOSE_TTARGET, 0, 0);
    }
}

void K3API::k3_startExecFailed()
{
    //Change process state and notify host
    if (getCurProcessState() == INIT && 
        canSwitchTo(INIT_WITH_ALARMS))
    {
        setProcessStateTriggerEvent(TRG_START_EXEC_FAIL);
        
        m_pCfg->noteAlarm("PremFailureInit", true);
        switchTo(INIT_WITH_ALARMS);
    }
}

void K3API::onMsg_SetCoreSoftwareAlarm()
{
    try
    {
        m_pCfg->noteAlarm("CoreSoftware", true);
        if(getCurProcessState() == IDLE)
        {
            switchTo(IDLE_WITH_ALARMS);
        }
        else
        {
            switchTo(ALARM_PAUSED);
        }
        m_bRuntimeErrorAlarm = true;
    }
    catch(CGEMErr& GErr)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error setting 'CoreSoftware' alarm: %s", 
            GErr.what());
        onError("K3API", sErrDesc.c_str());
    }
}

void K3API::onMsg_ClearCoreSoftwareAlarm()
{
    try
    {
        m_pCfg->noteAlarm("CoreSoftware", false);
        if(getCurProcessState() == IDLE_WITH_ALARMS)
        {
            switchTo(IDLE);
        }
        else
        {
            switchTo(PAUSED);
            onCmd_STOP();
        }

        m_bRuntimeErrorAlarm = false;
    }
    catch(CGEMErr& GErr)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error clearing 'CoreSoftware' alarm: %s", 
            GErr.what()); 
        onError("K3API", sErrDesc.c_str());
    }
}

void K3API::onMsg_Shutdown()
{
    if(!m_bShutdownReceived)
    {
        m_bShutdownReceived = true;   
        if(m_bDiag)
        {
            onDiag("K3API", "Runtime shutdown received");
        }

        if(getCurProcessState() != IDLE &&
           getCurProcessState() != IDLE_WITH_ALARMS)
        {
            onMsg_SetCoreSoftwareAlarm();
        }
    }
}

void K3API::onMsg_SiteChange()
{
	module_set mset = KGetFPModuleMaskSet();

	if (memcmp(&mset, &m_curModulesSet, sizeof(module_set)) != 0)
	{
		m_curModulesSet = mset;
		KSetModuleMask(mset);

		//update site list variable
		k3_updateSiteListVar("TsemActiveSites");    
    
		//notify the host about active sites number change
		getCfg()->noteEvent("ActiveSiteChange");
	}
}

void K3API::onMsg_LoadStart()
{
    if (getCurProcessState() == IDLE && canSwitchTo(SETTING_UP))
    {
        setProcessStateTriggerEvent(TRG_PP_SELECT_BEGIN);
        switchTo(SETTING_UP);
    }
    else
    {
        //if program is reloaded in states other than IDLE sending of 
        //stop is needed before load in order to switch to IDLE state
        if(strcmp(KGetCurrentProgramName(),"") != 0)
        {
            setProcessStateTriggerEvent(TRG_STOP_BEGIN);
            switchTo(STOPPING);

            setProcessStateTriggerEvent(TRG_STOP_END);
            switchTo(IDLE);

            setProcessStateTriggerEvent(TRG_PP_SELECT_BEGIN);
            switchTo(SETTING_UP);
        }
    } 
}

void K3API::onMsg_LoadFail()
{
    if (canSwitchTo(IDLE))
    {
        setProcessStateTriggerEvent(TRG_PP_SELECT_FAIL);
        switchTo(IDLE);
    }   
}

void K3API::onMsg_LoadEnd(WPARAM wParam, LPARAM lParam)
{
    if((wParam) || (lParam))
    {
        const char* pszPrgName = k3_getCurrentProgram();
        if(strcmp(pszPrgName, "\0") != 0)
        {
            if (canSwitchTo(READY))
            {
                k3_setStrVar("GemPPExecName", m_sPPExecName.c_str());
                k3_setStrVar("TsemProcessProgramID", m_sPPExecName.c_str());
                k3_setStrVar("TsemPPExecVersion", m_sPPExecVersion.c_str());

                m_sPPExecName.erase();
                m_sPPExecVersion.erase();

                SECS_U4 uiCount = 0;
                getCfg()->setVarValue("K3UnitCountProcessed", &uiCount);

                k3_updateTestList();
                k3_updatePinList();
                k3_updateTPClassList();
                k3_updateTPBinList();
                k3_updateSiteListVar("TsemEnabledSites");

                setProcessStateTriggerEvent(TRG_PP_SELECT_END);
                switchTo(READY);
            }
        }
        else
        {
            if (canSwitchTo(IDLE))
            {
                setProcessStateTriggerEvent(TRG_PP_SELECT_FAIL);
                switchTo(IDLE);
            }
        }

        m_ModuleTestingStatus = 0;
    }
}

const char* K3API::k3_getCurrentProgram()
{
    const char* pszRet = NULL;
    DI_DEVICE_INFO devinfo;
    if(KGetDeviceInfo(&devinfo) == K_OKAY)
    {
        module_set mset;
        k3_getCurrentModuleSet(mset);

        int i;
        for(i = 0; i < MAX_MODULES; i++)
        {
            if (MODULE_ISSET(&mset, i))
            {
                break;
            }
        }
        pszRet = KGetCurrentProgramName(i);
    }
   
    return pszRet;
}

void K3API::k3_updateTestList()
{
    TEST_BLOCK block;
    std::list<TSEMTestList*> lstTest;

    for (int i = 0; i < k_get_system_table_size(ST_TEST); ++i) 
    {
        LPCTSTR pszTestName = k_get_table_symbol(ST_TEST, i);
        if(strcmp(pszTestName, "\0") != 0)
        {
            int iResult = k_get_resource(pszTestName, ST_TEST, 
                (RESOURCE_DATA*)&block);
        
            TSEMTestList* pTestPrm = new TSEMTestList;
            strncpy(pTestPrm->m_szTestName, block.name, MAX_TSEM_STR);
            strncpy(pTestPrm->m_szTestSetup, block.description, MAX_TSEM_STR);
 
            pTestPrm->m_uiTestID = block.number;
            lstTest.push_back(pTestPrm);
        }
    }
    std::list<TSEMTestList*>::iterator iter;
    for (iter = lstTest.begin(); iter != lstTest.end(); ++iter)
    {
        delete (*iter);
    }
}

void K3API::k3_updatePinList()
{
    char szPinNames[1024+1] = {0};
    int iRet = k_get_pingroup_names(szPinNames, 1024);
    if(iRet == K_OKAY)
    {
        std::string sPinNames = szPinNames;
        std::vector<std::string> vecPinNames;
        tokenize(sPinNames, "\n", vecPinNames);
        for(size_t i = 0; i < vecPinNames.size(); ++i)
        {
            int* piChannel = k_get_pingroup_vplist(vecPinNames[i].c_str());
#ifdef MATURITY_K3
            int iPinID = KGetPingroupPinId(vecPinNames[i].c_str());
#endif
        }
    }
}

void K3API::k3_updateTPClassList()
{
    //Update TsemTPClassID and TsemClassName variables
    //Currently we support only 4 classes
    //0 for PASS, 1 for FAIL, 6 for NO_RESULT and 7 for RUNTIME_ERR

    //update the list of ClassID
    CDataItem diID;
    SECS_U4 nID = 0;
    diID.SetFirstValue(SEMI_L, NULL, 4);
    
    nID = 0;
    diID.SetNextValue(SEMI_U4, &nID, 1);

    nID = 1;
    diID.SetNextValue(SEMI_U4, &nID, 1);

    nID = 6;
    diID.SetNextValue(SEMI_U4, &nID, 1);

    nID = 7;
    diID.SetNextValue(SEMI_U4, &nID, 1);


    //update the list of ClassName
    CDataItem diName;
    char szName[MAX_TSEM_STR + 1] = {0};
    diName.SetFirstValue(SEMI_L, NULL, 4);

    strncpy(szName, "PASS", MAX_TSEM_STR);
    diName.SetNextValue(SEMI_A, szName, strlen(szName));

    strncpy(szName, "FAIL", MAX_TSEM_STR);
    diName.SetNextValue(SEMI_A, szName, strlen(szName));

    strncpy(szName, "NO_RESULT", MAX_TSEM_STR);
    diName.SetNextValue(SEMI_A, szName, strlen(szName));

    strncpy(szName, "RUNTIME_ERR", MAX_TSEM_STR);
    diName.SetNextValue(SEMI_A, szName, strlen(szName));
    
    //set variables
    getCfg()->setVarValueDyn("TsemTPClassID", diID);
    getCfg()->setVarValueDyn("TsemClassName", diName);
    
}

void K3API::k3_updateTPBinList()
{
    BINTABLE_BLOCK block;
    BINTABLE_ENTRY entry;
    std::list<TSEMSoftBinList*> lstBin;

    MutexLock lock(m_mutTPData);

    LPCTSTR pszBinName = k_get_bintable_name();

    if(strcmp(pszBinName, " ") != 0)
    {
        int iResult = k_get_resource(pszBinName, ST_BIN, 
            (RESOURCE_DATA*)&block);

        if(iResult != TPE_OKAY)
        {
            std::string sErrDesc;
            format(sErrDesc, "Error updating 'BinList', "
                "resource block error: %d", iResult); 
            onError("K3API", sErrDesc.c_str());                

            return;
        }

        for(int i = 0; i < block.len; ++i)
        {
            iResult = k_get_resource_entry(pszBinName, ST_BIN,
                i, (RESOURCE_DATA*)&entry);

            if(iResult != TPE_OKAY)
            {
                std::string sErrDesc;
                format(sErrDesc, "Error updating 'HardBinList', "
                    "resource entry error: %d", iResult); 
                onError("K3API", sErrDesc.c_str());                

                return;
            }

            if(strcmp(entry.name,"NULL_BIN") != 0)
			{
                TSEMSoftBinList* pPrm = new TSEMSoftBinList;
                strncpy(pPrm->m_szSoftBinName, entry.name, MAX_TSEM_STR);
                pPrm->m_uiHardBinID = entry.hardbin;
                pPrm->m_uiSoftBinID = entry.softbin;
                pPrm->m_uiClassID = entry.result;

                lstBin.push_back(pPrm);
			}
        }
    }

    
    CDataItem diHardBinID;
    CDataItem diSoftBinID;
    CDataItem diBinName;
    CDataItem diClassID;

    diHardBinID.SetFirstValue(SEMI_L, NULL, lstBin.size());
    diSoftBinID.SetFirstValue(SEMI_L, NULL, lstBin.size());
    diBinName.SetFirstValue(SEMI_L, NULL, lstBin.size());
    diClassID.SetFirstValue(SEMI_L, NULL, lstBin.size());

    std::list<TSEMSoftBinList*>::iterator iter;
    for (iter = lstBin.begin(); iter != lstBin.end(); ++iter)
    {
        TSEMSoftBinList* pPrm = (*iter);

        diHardBinID.SetNextValue(SEMI_U4, &pPrm->m_uiHardBinID, 1);
        diSoftBinID.SetNextValue(SEMI_U4, &pPrm->m_uiSoftBinID, 1);
        diClassID.SetNextValue(SEMI_U4, &pPrm->m_uiClassID, 1);
        diBinName.SetNextValue(SEMI_A, pPrm->m_szSoftBinName, 
            strlen(pPrm->m_szSoftBinName));

        delete pPrm;
    }

    //we need to update the following variables:
        
    //for HARDBIN-LIST report
    //TsemTPHardBinID       - List of U4
    //TsemTPHardBinName     - List of A
    //TsemTPHardBinClassID  - List of U4

    //for SOFTBIN-LIST report
    //TsemTPSoftBinID       - List of U4
    //TsemTPSoftBinName     - List of A
    //TsemTPHardBinID       - List of U4
    //TsemTPSoftBinClassID  - List of U4

    getCfg()->setVarValueDyn("TsemTPHardBinID", diHardBinID);
    getCfg()->setVarValueDyn("TsemTPHardBinName", diBinName);
    getCfg()->setVarValueDyn("TsemTPHardBinClassID", diClassID);
    getCfg()->setVarValueDyn("TsemTPSoftBinID", diSoftBinID);
    getCfg()->setVarValueDyn("TsemTPSoftBinName", diBinName);
    getCfg()->setVarValueDyn("TsemTPHardBinID", diHardBinID);
    getCfg()->setVarValueDyn("TsemTPSoftBinClassID", diClassID);

}

void K3API::k3_updateBinData()
{
    //MutexLock lock(m_mutBinData);
    
    CDataItem diSiteID;
    CDataItem diUnitID;
    CDataItem diHardBinID;
    CDataItem diSoftBinID;
    CDataItem diClassID;
    CDataItem diDeviceResult;

    diSiteID.SetFirstValue(SEMI_L, NULL, m_lstBinData.size());
    diUnitID.SetFirstValue(SEMI_L, NULL, m_lstBinData.size());
    diHardBinID.SetFirstValue(SEMI_L, NULL, m_lstBinData.size());
    diSoftBinID.SetFirstValue(SEMI_L, NULL, m_lstBinData.size());
    diClassID.SetFirstValue(SEMI_L, NULL, m_lstBinData.size());
    diDeviceResult.SetFirstValue(SEMI_L, NULL, m_lstBinData.size());

    std::list<TSEMBinData*>::iterator iter;
    for (iter = m_lstBinData.begin(); iter!= m_lstBinData.end(); ++iter)
    {
        TSEMBinData* pPrm = (*iter);
        
        diSiteID.SetNextValue(SEMI_U4, &pPrm->m_uiSiteID, 1);
        diUnitID.SetNextValue(SEMI_U4, &pPrm->m_uiUnitID, 1);
        diHardBinID.SetNextValue(SEMI_U4, &pPrm->m_uiHardBinID, 1);
        diSoftBinID.SetNextValue(SEMI_U4, &pPrm->m_uiSoftBinID, 1);
        diClassID.SetNextValue(SEMI_U4, &pPrm->m_uiClassID, 1);

        //update device data
        diDeviceResult.SetNextValue(SEMI_L, NULL, 4);
        diDeviceResult.SetNextValue(SEMI_U4, &pPrm->m_uiSiteID, 1);
        diDeviceResult.SetNextValue(SEMI_BOOL, &pPrm->m_bPass, 1);
        diDeviceResult.SetNextValue(SEMI_U4, &pPrm->m_uiSoftBinID, 1);
        diDeviceResult.SetNextValue(SEMI_U4, &pPrm->m_uiHardBinID, 1);

        m_pPoolBinData->free(pPrm);
    }   
    m_lstBinData.clear();

    //for BIN-DATA-REPORT report
    //TsemSiteID     - List of U4
    //TsemUnitID     - List of A
    //TsemHardBinID  - List of U4
    //TsemSoftBinID  - List of U4
    //TsemClassID    - List of U4

    getCfg()->setVarValueDyn("TsemSiteID", diSiteID);
    getCfg()->setVarValueDyn("TsemUnitID", diUnitID);
    getCfg()->setVarValueDyn("TsemHardBinID", diHardBinID);
    getCfg()->setVarValueDyn("TsemSoftBinID", diSoftBinID);
    getCfg()->setVarValueDyn("TsemClassID", diClassID);

    //for DEVICE-RESULT report
    getCfg()->setVarValueDyn("TsemDeviceResult", diDeviceResult);

	/* moved to k3_updateBinData(const TSEMBinData* pBinData)
    SECS_U4 uiCount = 0;
    getCfg()->getVarValue("K3UnitCountProcessed", &uiCount);

    ++uiCount;
    getCfg()->setVarValue("K3UnitCountProcessed", &uiCount);
	*/
}

void K3API::k3_updateBinData(const TSEMBinData* pBinData)
{
	CDataItem diSiteID;
    CDataItem diUnitID;
    CDataItem diHardBinID;
    CDataItem diSoftBinID;
    CDataItem diClassID;

	diSiteID.SetFirstValue(SEMI_U4, &pBinData->m_uiSiteID, 1);
    diUnitID.SetFirstValue(SEMI_U4, &pBinData->m_uiUnitID, 1);
    diHardBinID.SetFirstValue(SEMI_U4, &pBinData->m_uiHardBinID, 1);
    diSoftBinID.SetFirstValue(SEMI_U4, &pBinData->m_uiSoftBinID, 1);
    diClassID.SetFirstValue(SEMI_U4, &pBinData->m_uiClassID, 1);

	getCfg()->setVarValueDyn("TsemSiteID", diSiteID);
    getCfg()->setVarValueDyn("TsemUnitID", diUnitID);
    getCfg()->setVarValueDyn("TsemHardBinID", diHardBinID);
    getCfg()->setVarValueDyn("TsemSoftBinID", diSoftBinID);
    getCfg()->setVarValueDyn("TsemClassID", diClassID);

	SECS_U4 uiCount = 0;
    getCfg()->getVarValue("K3UnitCountProcessed", &uiCount);

    ++uiCount;
    getCfg()->setVarValue("K3UnitCountProcessed", &uiCount);
}

void K3API::k3_updateTestResults(SECS_U4 uiSiteID, SECS_U4 uiTestID, 
                                 SECS_U4 uiTestInstance, SECS_BOOL bPass, 
                                 SECS_U4 uiTestTime)
{
    CDataItem diSiteID;
    diSiteID.SetFirstValue(SEMI_U4, &uiSiteID, 1);
    getCfg()->setVarValueDyn("TsemSiteID", diSiteID);
    
    CDataItem diTestID;
    diTestID.SetFirstValue(SEMI_U4, &uiTestID, 1);
    getCfg()->setVarValueDyn("TsemTestID", diTestID);

    CDataItem diTestInstance;
    diTestInstance.SetFirstValue(SEMI_U4, &uiTestInstance, 1);
    getCfg()->setVarValueDyn("TsemTestInstance", diTestInstance);

    CDataItem diPass;
    diPass.SetFirstValue(SEMI_BOOL, &bPass, 1);
    getCfg()->setVarValueDyn("TsemPass", diPass);

    CDataItem diTestTime;

    SECS_F4 fTestTime = (SECS_F4)uiTestTime / 1000; //convert milliseconds to seconds
    diTestTime.SetFirstValue(SEMI_F4, &fTestTime, 1);
    getCfg()->setVarValueDyn("TsemTestTime", diTestTime);
}

void K3API::k3_updateSiteListVar(const char* pszVarName)
{
    //determine which sites are active
    std::list<SECS_U4> lstSites;
    k3_getCurrentModules(lstSites);

    //Update TsemActiveSites variable value
    CDataItem diSites;
    diSites.SetFirstValue(SEMI_L, NULL, lstSites.size());
    
    std::list<SECS_U4>::iterator iter;
    for (iter = lstSites.begin(); iter != lstSites.end(); ++iter)
    {
        diSites.SetNextValue(SEMI_U4, &(*iter), 1);
    }
    getCfg()->setVarValueDyn(pszVarName, diSites);    
}

void K3API::onMsg_TestReady(WPARAM wParam, LPARAM lParam)
{
    m_ModuleTestingStatus &= ~(1<<wParam);
    
    if(m_ModuleTestingStatus == 0)
    {
        if ((getCurProcessState() == EXECUTING) &&
            canSwitchTo(READY))
        {
			//k3_updateBinData();    
			if(m_bDiag)
			{
				std::string sDesc;
				format(sDesc, "KM_TEST_READY"); 
				onDiag("K3API", sDesc.c_str());    
			}

			getCfg()->noteEvent("EndOfTestCycle");
            switchTo(READY);
        }
    }

    const CfgItemAL* pAL = getCfg()->getCfgItemAL("NoConnection");
    if(pAL->getAlarmStatus())
    {
        m_pCfg->noteAlarm("NoConnection", false);
    }

    if (getCurProcessState() == IDLE_WITH_ALARMS)
    {
        switchTo(IDLE);
    }
    else if(getCurProcessState() == ALARM_PAUSED)
    {
        switchTo(PAUSED);
    }
}

void K3API::onMsg_TestTesting(WPARAM wParam, LPARAM lParam)
{
    m_ModuleTestingStatus |= (1<<wParam);
	
    if ((getCurProcessState() == READY) &&
        canSwitchTo(EXECUTING))
    {
        setProcessStateTriggerEvent(TRG_START_BEGIN);
        setProcessStateTriggerEvent(TRG_START_END);
        switchTo(EXECUTING);

		if(m_bDiag)
		{
			std::string sDesc;
            format(sDesc, "KM_TEST_TESTING"); 
            onDiag("K3API", sDesc.c_str());    
		}
    }
}

void K3API::onMsg_TestResult(WPARAM wParam, LPARAM lParam)
{
    if(getCurProcessState() == EXECUTING)
    {
        RESULT_PKT resultPkt;
        KReadResultBuffer(wParam, &resultPkt);

        //MutexLock lock(m_mutBinData);

        TSEMBinData* pPrm = m_pPoolBinData->alloc();
        memset(pPrm, 0, sizeof(TSEMBinData));
        
#ifdef MATURITY_K3
        pPrm->m_uiSiteID    = k3_getDUTSite(resultPkt.moduleId, 
            resultPkt.dutNum);
        pPrm->m_uiUnitID    = KGetSerialNumber();
        pPrm->m_uiHardBinID = resultPkt.hardbin;
        pPrm->m_uiSoftBinID = resultPkt.softbin;
        pPrm->m_uiClassID   = resultPkt.result;

        (resultPkt.result == PASS) ? 
            pPrm->m_bPass = true : pPrm->m_bPass = false;

#else
        pPrm->m_uiSiteID    = k3_getDUTSite(resultPkt.moduleId, 
            resultPkt.dutNum);
        pPrm->m_uiUnitID    = KGetSerialNumber();
        pPrm->m_uiHardBinID = resultPkt.hardbin;
        pPrm->m_uiSoftBinID = resultPkt.softbin;
        pPrm->m_uiClassID   = resultPkt.result;

        (resultPkt.result == PASS) ? 
            pPrm->m_bPass = true : pPrm->m_bPass = false;
#endif
        
        //m_lstBinData.push_back(pPrm);

		k3_updateBinData(pPrm);
		getCfg()->noteEvent("DUTResult");

		if(m_bDiag)
		{
			std::string sDesc;
            format(sDesc, "KM_TEST_RESULT"
                " siteID: %u", pPrm->m_uiSiteID); 
            onDiag("K3API", sDesc.c_str());    
		}
    }
}

void K3API::onMsg_BinInfo(WPARAM wParam, LPARAM lParam)
{
	if(m_bDiag)
	{
		std::string sDesc;
        format(sDesc, "BIN INFO AVAILABLE"); 
        onDiag("K3API", sDesc.c_str());    
	}
}

void K3API::onMsg_SetAlarm(WPARAM wParam, LPARAM lParam)
{
    m_pCfg->noteAlarm("YieldMonitor", true);
    switchTo(ALARM_PAUSED);
}

void K3API::onMsg_ClearAlarm(WPARAM wParam, LPARAM lParam)
{
    m_pCfg->noteAlarm("YieldMonitor", false);
    switchTo(PAUSED);
}

void K3API::onMsg_Datalog(WPARAM wParam, LPARAM lParam)
{
    UINT iIndex = (UINT)wParam;
    int iMsg = 0;
    int iRet = KReadDatalogBuffer(iIndex, (void*)&iMsg, sizeof(iMsg));

    if(iRet)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error reading datalog buffer: %d", iRet);
        onError("K3API", sErrDesc.c_str());
        return;
    }
    
    switch(iMsg)
    {
        case PKT_DLOG_PTR:
        case PKT_DLOG_VLOG:
            onParamTestResult(iIndex);
            break;
        
        case PKT_DLOG_PG_TG_HIST_RAM_ALL:
	        onFuncTestResult(iIndex);
            break;

        case PKT_DLOG_PRINTF:
            onTextTestResult(iIndex);
            break;
    }
}

void K3API::onParamTestResult(UINT iIndex)
{
    DLOG_PTR* pParamResult =  m_pPoolParamResult->alloc();
    memset(pParamResult, 0, sizeof(DLOG_PTR));

    if(int iRet = KReadDatalogBuffer(iIndex, (void*)pParamResult, 
        sizeof(DLOG_PTR)))
    {
        std::string sErrDesc;
        format(sErrDesc, "Error reading datalog buffer"
            " DLOG_PTR data: %d", iRet);
        onError("K3API", sErrDesc.c_str());
        return;
    }

    int iPhysDut = KGetPhysDUT(pParamResult->module_num,
        pParamResult->site_num);
    SECS_U4 uiSiteID =  k3_getDUTSite(pParamResult->module_num,
        pParamResult->site_num, iPhysDut);
#ifdef MATURITY_K3
    k3_updateTestResults(uiSiteID, pParamResult->test_num, 
        pParamResult->tsem_info.serialNum, 
        (pParamResult->PassFail == PASS), 
        pParamResult->tsem_info.testTime);
#else
	k3_updateTestResults(uiSiteID, pParamResult->test_num, 
        0, (pParamResult->PassFail == PASS), 0);
#endif

    CDataItem diResult;
    //Number of results reported
    diResult.SetFirstValue(SEMI_L, NULL, 1);
    diResult.SetNextValue(SEMI_L, NULL, 3);

#ifdef MATURITY_K3
    diResult.SetNextValue(SEMI_U4, &pParamResult->tsem_info.pinID, 1);
#else
	SECS_U4 uiPinID = 0;
	diResult.SetNextValue(SEMI_U4, &uiPinID, 1);
#endif

    SECS_F4 fValue = static_cast<SECS_F4>(pParamResult->meas_value.value);
    diResult.SetNextValue(SEMI_F4, &fValue, 1);

    fValue = static_cast<SECS_F4>(pParamResult->meas_range.value);
    diResult.SetNextValue(SEMI_F4, &fValue, 1);
    
    getCfg()->setVarValueDyn("TsemParametricTestResult", diResult);

    eTSEMTestStatus ts = (pParamResult->PassFail == PASS) ? TS_PASS : TS_FAIL;
    //perform the data logging
    m_pDLPlans->performLog(pParamResult->site_num,
        pParamResult->test_num, TT_PARA, ts);
    
    m_pPoolParamResult->free(pParamResult);
}

void K3API::onFuncTestResult(UINT iIndex)
{
    DLOG_PG_TG_HIST_RAM_ALL* pFuncResult = m_pPoolFuncResult->alloc();
    memset(pFuncResult, 0, sizeof(DLOG_PG_TG_HIST_RAM_ALL));

    DLOG_PG_TG_HIST_RAM_ALL* pFuncResultRaw = m_pPoolFuncResult->alloc();
    memset(pFuncResultRaw, 0, sizeof(PG_TG_BUF_SIZE));
    char* pFuncRaw = (char*)pFuncResultRaw;

    UINT uiSize = 0;
    int iRet = 0;

    //the first is result buffer size
    if(iRet = KReadDatalogBuffer(iIndex + sizeof(int), 
        (void*)&uiSize, sizeof(UINT)))
    {
        std::string sErrDesc;
        format(sErrDesc, "Error reading datalog buffer"
            " DLOG_PG_TG_HIST_RAM_ALL size data: %d", iRet);
        onError("K3API", sErrDesc.c_str());
        return;
    }

    //the the second is result buffer itself
    if(iRet = KReadDatalogBuffer(iIndex, pFuncRaw, uiSize))
    {
        std::string sErrDesc;
        format(sErrDesc, "Error reading datalog buffer"
            " DLOG_PG_TG_HIST_RAM_ALL data: %d", iRet);
        onError("K3API", sErrDesc.c_str());
        return;
    }

    //we need to decode the buffer content
    if(iRet = KUnpackData(pFuncResult, pFuncRaw))
    {
        std::string sErrDesc;
        format(sErrDesc, "Error decoding datalog buffer"
            " DLOG_PG_TG_HIST_RAM_ALL data: %d", iRet);
        onError("K3API", sErrDesc.c_str());
        return;
    }

    //determine how much pins and cycles we have reported
    UINT uiCycles = max(min(pFuncResult->num_cycles, S_TGHRAM), 0);
    UINT uiPins = max(min(pFuncResult->num_pins, KALOS_PINS), 0);

    //Because we have 4 tg reported per pin, we need to increase
    //the reported pass/fail vector 4 times to include all
    //pass/fail values
    UINT uiTotalPins = uiPins * 4;
    static SECS_BOOL arrPinRes[4 * KALOS_PINS];
    
    int iPhysDut = KGetPhysDUT(pFuncResult->header.module_num,
        pFuncResult->header.site_num);
    SECS_U4 uiSiteID =  k3_getDUTSite(pFuncResult->header.module_num,
        pFuncResult->header.site_num, iPhysDut);

#ifdef MATURITY_K3
    k3_updateTestResults(uiSiteID, pFuncResult->header.test_num, 
        pFuncResult->tsem_info.serialNum, 
        (pFuncResult->result == PASS), 
        pFuncResult->tsem_info.testTime);
#else
	k3_updateTestResults(uiSiteID, pFuncResult->header.test_num, 
        0, (pFuncResult->result == PASS), 0);
#endif

    CDataItem diResult;

    //Number of results reported
    diResult.SetFirstValue(SEMI_L, NULL, uiCycles);
    for (UINT k = 0; k < uiCycles; ++k)
    {
        diResult.SetNextValue(SEMI_L, NULL, 4);

        //set PatternName[k]
        diResult.SetNextValue(SEMI_A, pFuncResult->pat_name,
            strlen(pFuncResult->pat_name));

        //set Address[k]
        diResult.SetNextValue(SEMI_U4, &pFuncResult->pg[k].loc, 1);

        //set Cycle[k]
        diResult.SetNextValue(SEMI_U4, &pFuncResult->pg[k].cyc_ctr, 1);

        UINT uiVal;

        //memset(pPinRes, 0, uiTotalPins);

        for (UINT i = 0; i < uiTotalPins; i += 4)
        {
            uiVal = pFuncResult->tg[i * uiCycles + k].T1Flatch;
            arrPinRes[i + 0] = (uiVal>>4) & 0x1;

            uiVal = pFuncResult->tg[i * uiCycles + k].T2Flatch;
            arrPinRes[i + 1] = (uiVal>>4) & 0x1;

            uiVal = pFuncResult->tg[i * uiCycles + k].T3Flatch;
            arrPinRes[i + 2] = (uiVal>>4) & 0x1;

            uiVal = pFuncResult->tg[i * uiCycles + k].T4Flatch;
            arrPinRes[i + 3] = (uiVal>>4) & 0x1;
        }
        diResult.SetNextValue(SEMI_BOOL, arrPinRes, uiTotalPins);
    }

    getCfg()->setVarValueDyn("TsemFunctionalTestResult", diResult);

    eTSEMTestStatus ts = (pFuncResult->result == PASS) ? TS_PASS : TS_FAIL;
    //perform the data logging
    m_pDLPlans->performLog(pFuncResult->header.site_num,
        pFuncResult->header.test_num, TT_FUNC, ts);

    m_pPoolFuncResult->free(pFuncResult);
    m_pPoolFuncResult->free(pFuncResultRaw);
}

void K3API::onTextTestResult(UINT iIndex)
{
    DLOG_PRINTF_PKT* pTextResult =  m_pPoolTextResult->alloc();
    memset(pTextResult, 0, sizeof(DLOG_PRINTF_PKT));

    if(int iRet = KReadDatalogBuffer(iIndex, (void*)pTextResult, 
        sizeof(DLOG_PRINTF_PKT)))
    {
        std::string sErrDesc;
        format(sErrDesc, "Error reading datalog buffer"
            " DLOG_PRINTF_PKT data: %d", iRet);
        onError("K3API", sErrDesc.c_str());
        return;
    }

    //TODO: Need to add test instance
    //TODO: Need to add test time
    //TODO: add pTextResult->site_num instead of 0
    //TODO: add pTextResult->PassFail instead of PASS
    k3_updateTestResults(0,
        pTextResult->testno, 0, 
        (PASS == PASS), 0);

    CDataItem diResult;
    //Number of results reported
    diResult.SetFirstValue(SEMI_L, NULL, 1);
    diResult.SetNextValue(SEMI_L, NULL, 1);
    
    diResult.SetNextValue(SEMI_A, pTextResult->string, 
        strlen(pTextResult->string));
    
    getCfg()->setVarValueDyn("TsemTextTestResult", diResult);

    //TODO: add pTextResult->PassFail instead of PASS
    eTSEMTestStatus ts = (PASS == PASS) ? TS_PASS : TS_FAIL;
    //perform the data logging
    //TODO: add pTextResult->site_num instead of 0
    m_pDLPlans->performLog(0,
        pTextResult->testno, TT_TEXT, ts);

    m_pPoolTextResult->free(pTextResult);
}

void K3API::onMsg_Abort()
{
    if (canSwitchTo(ABORTING) ||
        canSwitchTo(STOPPING))
    {
        if(m_bAbortCalled)
        {
            setProcessStateTriggerEvent(TRG_ABORT_BEGIN);
            switchTo(ABORTING);
        }
        else
        {
            setProcessStateTriggerEvent(TRG_STOP_BEGIN);
            switchTo(STOPPING);
        }

        if(!m_bShutdownReceived)
        {
            k3_waitModulesReady();
        }

        if (canSwitchTo(IDLE))
        {
            if(m_bAbortCalled)
            {
                setProcessStateTriggerEvent(TRG_ABORT_END);
            }
            else
            {
                setProcessStateTriggerEvent(TRG_STOP_END);
            }
            m_bAbortCalled = false;
            switchTo(IDLE);    
        }
    }
    else if(getCurProcessState() == IDLE_WITH_ALARMS)
    {
        switchTo(IDLE);	
    }

	m_ModuleTestingStatus = 0;

    if(m_bRuntimeErrorAlarm)
    {
        m_pCfg->noteAlarm("RuntimeError", false);
        m_bRuntimeErrorAlarm = false;
    }
}

void K3API::onMsg_TestError()
{
    m_pCfg->noteAlarm("RuntimeError", true);
    if(getCurProcessState() == IDLE)
    {
        switchTo(IDLE_WITH_ALARMS);
    }
    else
    {
        switchTo(ALARM_PAUSED);
    }
}

void K3API::onMsg_TestNotReady()
{
    if(!m_bShutdownReceived)
    {
        m_pCfg->noteAlarm("NoConnection", true);
        if(getCurProcessState() == IDLE)
        {
            switchTo(IDLE_WITH_ALARMS);
        }
        else
        {
            switchTo(ALARM_PAUSED);
        }
    }
}

void K3API::k3_waitModulesReady()
{
    //wait until stop operation finished
    bool bModuleInState     = false;
    bool bAllModulesInState = false;

    module_set mset;
    k3_getCurrentModuleSet(mset);
    
    while (!bAllModulesInState && !m_bTerminate)
    {
        bAllModulesInState = true;
        for (int i = 0; i < MAX_MODULES; i++)
        {
            if(MODULE_ISSET(&mset,i))
            {
                RunState curState = KGetState(i);
                if(curState == TestEnd)
                {
                    bModuleInState = true;
                }
                else
                {
                    bModuleInState = false;
                }
                bAllModulesInState = bAllModulesInState && bModuleInState;
            } 
        }

        Sleep(MODULES_POLL_TIMEOUT);
    }
}

void K3API::k3_getCurrentModuleSet(module_set& mset)
{
	KGetActiveModuleMaskSet(&mset);
}

void K3API::onMsg_Pause()
{
    MutexLock lock(m_mutPause);
    if (canSwitchTo(PAUSING))
    {
        setProcessStateTriggerEvent(TRG_PAUSE_BEGIN);
        switchTo(PAUSING);

        // wait until pause finished
        k3_waitModulesReady();

        //pause is finished
        if (canSwitchTo(PAUSED))
        {
            setProcessStateTriggerEvent(TRG_PAUSE_END);
            switchTo(PAUSED);
        }
    }
}

void K3API::onMsg_Resume()
{
    if (canSwitchTo(CHECKING))
    {
        setProcessStateTriggerEvent(TRG_RESUME_BEGIN);
        switchTo(CHECKING);

        if (canSwitchTo(EXECUTING) ||
            canSwitchTo(SETTING_UP) || 
            canSwitchTo(READY))
        {
            setProcessStateTriggerEvent(TRG_RESUME_END);
            switchTo(m_PrevProcessingState);
        }

        //todo: need to determine if program is loaded
        if (!KBusyTesting())
        {
            if(canSwitchTo(READY))
            {
                switchTo(READY);
            }
        }
    }
}

void K3API::onMsg_StartOfWafer(WPARAM wParam)
{
    if(wParam == -1)
    {
        setProcessStateTriggerEvent(TRG_LOT_START);
    }
    else
    {
        setProcessStateTriggerEvent(TRG_WAFER_START);
    }
}

void K3API::onMsg_EndOfWafer()
{
    setProcessStateTriggerEvent(TRG_WAFER_END);
}

void K3API::onMsg_EndOfLot()
{
    setProcessStateTriggerEvent(TRG_LOT_END);
}

void K3API::k3_setStrVar(const char* pszVarName, 
                             const char* pszValue)
{
    assert(pszVarName != NULL);
    try
    {
        if(pszValue == NULL)
        {
            m_pCfg->setVarValue(pszVarName, NULL, 0);
        }
        else
        {
            m_pCfg->setVarValue(pszVarName, 
                pszValue, (SECS_COUNT)strlen(pszValue));
        }
    }
    catch(CGEMErr& GErr)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error setting '%s' value: %s", 
            pszVarName, GErr.what());
        onError("K3API", sErrDesc.c_str());
    }
}

void K3API::k3_getStrVar(const char* pszVarName, 
                         std::string& sValue)
{
    assert(pszVarName != NULL);
    try
    {
        k3_readStrValue(pszVarName, m_pCfg->getVarValue(pszVarName), 
            sValue);
    }
    catch(CGEMErr& GErr)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error setting '%s' value: %s", 
            pszVarName, GErr.what());
        onError("K3API", sErrDesc.c_str());
    }
}

void K3API::k3_readStrValue(const char* pszVarName, 
                            const CDataItem& diVal, 
							std::string& sVal)
{

    assert(pszVarName != NULL);

    char* pBuf = NULL;
    try
    {
        SECS_COUNT nCount = diVal.GetCount();
        pBuf = new char[nCount + 1];

        nCount = diVal.GetFirstValue(SEMI_A, pBuf);
        pBuf[nCount] = '\0';

        sVal = pBuf;

    }
    catch(SECSError::SECS_error& ES)
    {
        std::string sErrDesc;
        format(sErrDesc, "Error getting variable '%s' value: %s", 
            pszVarName, ES.ExDescription());
        onError("K3API", sErrDesc.c_str());
    }
    delete[] pBuf;    
}

void K3API::k3_updateTesterInfo()
{
    try
    {
        //Getting the software version
        LPCTSTR pszSVersion = (LPCTSTR)KGetKnetVersion();
        k3_setStrVar("K3TesterSoftwareVersion", pszSVersion);
        
        //Getting the ProbeCard ID
        char szSerial[DIB_SERIAL_LEN + 1] = {0};

        int iRes = KSearchDib();
        if(iRes == K_OKAY)
        {
            iRes = DibGetSerial(m_iSetGetModule, szSerial, 
                sizeof(szSerial));
            if(iRes == K_OKAY)
            {
                k3_setStrVar("K3ProbeCardID", szSerial);
            }
            else
            {
                onError("K3API", "Error in DibGetSerial()");
            }
        }
        else
        {
            onError("K3API", "Error in KSearchDib()");
        }
    
        //Getting the hardware version
        LPCTSTR pszHVersion = (LPCTSTR)CfgGetSystemName(NULL);
        k3_setStrVar("K3TesterHardwareVersion", pszHVersion);
    }
    catch(CGEMErr& GErr)
    {
        onError("K3API", GErr.what());
    }
}

void K3API::k3_wrongRCParam(const std::string& sRCMD,
                            const char* pszDesc, 
                            eHCACK& HCACK)
{
    std::string sErrDesc;
    format(sErrDesc, "%s %s", sRCMD.c_str(), pszDesc);
    onError("K3API", sErrDesc.c_str());

    HCACK = HCACK_WRONG_PARAM;   
}

int K3API::k3_getDUTSite(int iModule, int iDUT, int iPhysDUT)
{
    if ((iModule < 0) || (iModule > (MAX_SITES - 1)) || 
        (iDUT < 0) || (iDUT > (MAX_DUTS - 1))) 
    {
        return -1;
    }

    //  Kalos DUT site = module * (DUTs per module) + (DUT site this module)
    int* piVal = &m_arrKalosSites[iModule][iDUT];
    if(*piVal == -1)
    {
        if(iPhysDUT != -1)
        {
            *piVal = iPhysDUT;
        }
        else
        {
            *piVal = iModule * m_iDUTSPerModule + iDUT;
        }
    }
    return *piVal;
}

void K3API::onMsg_PopupMsg(WPARAM wParam, LPARAM lParam)
{
    char szMsg[MAX_POPUP_MSG_LEN + 1] = {0};
    char szTitle[MAX_POPUP_MSG_LEN + 1] = {0};

    KGetPopupMsg(wParam, MAX_POPUP_MSG_LEN, szMsg, szTitle);
    
    k3_setStrVar("K3PopupMsgTitle", szTitle);
    k3_setStrVar("K3PopupMsgContent", szMsg);

    //notify the host about pop-up message
    getCfg()->noteEvent("KalosPopupMsg");
}   

void K3API::onMsg_SetOperatorName()
{
    k3_setStrVar("K3FPOperatorName", KGetOperator());
}

void K3API::onMsg_SetComment()
{
    k3_setStrVar("K3FPComment", KGetComment());
}

void K3API::onMsg_SetUserComment()
{
    k3_setStrVar("K3FPUserComment", KGetUserComment());
}

void K3API::onMsg_SetDeviceName()
{
    k3_setStrVar("K3FPDeviceName", KGetDevice());
}

void K3API::onMsg_SetLotNum()
{
    k3_setStrVar("K3FPLotID", KGetLotNum());
}

bool K3API::k3_setModules(const std::list<SECS_U4>& lstSites, bool bSet)
{

    if(!m_lstDefaultSites.empty())
    {
        if(!std::includes(m_lstDefaultSites.begin(),
                          m_lstDefaultSites.end(),
                          lstSites.begin(),
                          lstSites.end()))
        {
            return false;
        }
    }

    module_set mset;
    MODULE_ZERO(&mset);

    std::list<SECS_U4>::const_iterator iter;
    for (iter = lstSites.begin(); iter != lstSites.end(); ++iter)
    {
        bSet ? MODULE_SET(&mset, *iter) : MODULE_CLR(&mset, *iter);
    }    
#ifdef MATURITY_K3
    return (KGemSetFPModuleMaskSet(mset) == K_OKAY);
#else
    return (KSetModuleMask(mset) == K_OKAY);
#endif 
}

void K3API::k3_getCurrentModules(std::list<SECS_U4>& lstSites)
{
    module_set mset;
    MODULE_ZERO(&mset);    
    
    k3_getCurrentModuleSet(mset);

    for(int i = 0; i < MAX_MODULES; i++)
    {
        if (MODULE_ISSET(&mset, i))
        {
            lstSites.push_back(i);
        }
    }   
}

bool K3API::k3_getARAMSCode(const std::string& sRequestedCode,
                            std::string& sEqCode)
{
    bool bRet = true;

    MutexLock lock(m_mutState);
    sEqCode = sRequestedCode;
    if(sRequestedCode == "0000")
    {
        if(m_CurProcessState == EXECUTING ||
           m_CurProcessState == SETTING_UP ||
           m_CurProcessState == STOPPING ||
           m_CurProcessState == ABORTING)            
        {
            //default PRD
            sEqCode = "1000";
        }
        else if(m_CurProcessState != INIT_WITH_ALARMS &&
            m_CurProcessState != IDLE_WITH_ALARMS &&
            m_CurProcessState != ALARM_PAUSED)
        {
            //default SBY
            sEqCode = "2000";
        }
    } 
    else if(sRequestedCode[0] == '1' || sRequestedCode[0] == '2')
    {
        if(m_CurProcessState == INIT_WITH_ALARMS ||
            m_CurProcessState == IDLE_WITH_ALARMS ||
            m_CurProcessState == ALARM_PAUSED)
        {
            sEqCode = "0000";
            bRet = false;
        }
        else
        {
            if(sRequestedCode[0] == '1')
            {
                //16.4.3 At Transition 2, the equipment determines the
                //new state as either PRODUCTIVE or STANDBY,
                //based on its internal condition at the time. It is
                //prohibited from transitioning to PRODUCTIVE unless
                //its productive criteria have been met and it is busy
                //performing its intended function.
                if(m_CurProcessState != EXECUTING &&
                    m_CurProcessState != SETTING_UP &&
                    m_CurProcessState != STOPPING &&
                    m_CurProcessState != ABORTING)
                {
                    sEqCode = "0000";
                    bRet = false;
                }
            }
        }
    }
    return bRet;
}