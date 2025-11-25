#include "cgemCmdProcessor.h"
#include "TSEMDLPlans.h"
#include "cgemInitializer.h"
//#include "cgemSIMCfg.h"
#include "SECSHelper.h"
#include "cgem.h"
#include "CgemEvxaPP.h"
#include "cgemInterface.h"
#include "pugixml.hpp"

#include <stdlib.h>
#include <iostream>
#include <chrono>
#include <fstream>

#include "Singleton.h"
#include "uxi/UxiManager.h"
#include "uxi/GemNotifyPublisher.h"

// Special comments helping to identify correct places for refactoring after we make it work.
// {
//    CANDIDATE_TO_SKIP
//    PASS_TO_MAIN_THREAD
//    TEMPORARY_HINT
//    OTHER_ATENTION
// }

#define _ALLOW_START_LOT_ON_PAUSE       1
#define _ALLOW_END_LOT_ON_PAUSE         1


namespace
{
struct SNCMutexLock
{
    SNCMutexLock(pthread_mutex_t & mutex) : snc_mutex(mutex)
    {
	    pthread_mutex_lock(&snc_mutex);
    }
    ~SNCMutexLock()
    {
	    pthread_mutex_unlock(&snc_mutex);
    }
    pthread_mutex_t & snc_mutex;
};

    const char g_szFROM[]               = "cgemEVXA";  // OTHER_ATENTION <-- give better name?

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
    const char g_szPP_SELECT[]          = "PP_SELECT";
    const char g_szPP_UPDATE[]          = "PP_UPDATE";
    const char g_szSTOP[]               = "STOP";
    const char g_szABORT_LOAD[]         = "ABORT_LOAD";
    const char g_szSTART[]              = "START";
    const char g_szPAUSE[]              = "PAUSE";
    const char g_szRESUME[]             = "RESUME";
    const char g_szRESET[]              = "RESET";
    const char g_szRESTART_TESTER[]     = "RESTART_TESTER";
//    const char g_szSINGLE_START[]       = "SINGLE_START";  // <-- Excluded when implementing technichal intervention
    const char g_szDEFINE_DATALOG_PLAN[]= "DEFINE-DATALOG-PLAN";

    const char g_szSTART_EXEC_BEGIN[]   = "StartExec-Begin";    // ProcessStateModelTransition0";   // "STARTEXEC-BEGIN";
    const char g_szSTART_EXEC_END[]     = "StartExec-Complete"; // ProcessStateModelTransition1";   // "STARTEXEC-END";
    const char g_szSTART_EXEC_FAILED[]  = "StartExec-Failed";  // ProcessStateModelTransition20";  // "STARTEXEC-FAILED";

    const char g_szSTOP_EXEC_BEGIN[]    = "STOPEXEC-BEGIN";
    const char g_szSTOP_EXEC_END[]      = "STOPEXEC-END";
    const char g_szSTOP_EXEC_FAILED[]   = "STOPEXEC-FAILED";

    const char g_szPP_SELECT_BEGIN[]    = "PPSelect-Begin"; // ProcessStateModelTransition2";   // "PPSELECT-BEGIN";
    const char g_szPP_SELECT_END[]      = "PPSelect-Complete"; //"ProcessStateModelTransition3";   // "PPSELECT-END";
    const char g_szPP_SELECT_FAILED[]   = "PPSelect-Failed"; //ProcessStateModelTransition16";  // "PPSELECT-FAILED";

    const char g_szPP_UPDATE_BEGIN[]    = "PPSelect-Begin";    // "PPUpdate-Begin";  // These events are new. Part of Technical Intervention support.  
    const char g_szPP_UPDATE_END[]      = "PPSelect-Complete"; //"PPUpdate-Complete";
    const char g_szPP_UPDATE_FAILED[]   = "PPSelect-Failed";   //"PPUpdate-Failed";

    const char g_szPP_TI_RECIPE_BEGIN[]    = "TIRecipe-Begin";  // These events are new. Part of Technical Intervention support.  
    const char g_szPP_TI_RECIPE_END[]      = "TIRecipe-Completed";
    const char g_szPP_TI_RECIPE_FAILED[]   = "TIRecipe-Failed";

//    const char g_szSTOP_BEGIN2[]        = "ProcessStateModelTransition24";   // "STOP-BEGIN";
    const char g_szSTOP_BEGIN[]         = "Unload-Begin";  // "ProcessStateModelTransition9";   // "STOP-BEGIN";
    const char g_szSTOP_END[]           = "Unload-Complete"; //"ProcessStateModelTransition10";  // "STOP-END";
    const char g_szSTOP_FAILED[]        = "Unload-Failed"; //~ not quite "ProcessStateModelTransition16";  // "STOP-FAILED";

    const char g_szABORTLOAD_BEGIN[]    = "AbortLoad-Begin"; // ProcessStateModelTransition24";  // "ABORT-BEGIN"
    const char g_szABORTLOAD_END[]      = "AbortLoad-Complete";
    const char g_szABORTLOAD_FAILED[]   = "Abortzload-Failed";

    const char g_szABORT_BEGIN[]        = "Abort-Begin";  // "ABORT-BEGIN"
    const char g_szABORT_END[]          = "Abort-Complete"; //ABORT-END";
    const char g_szABORT_FAILED[]       = "Abort-Failed";  //ABORT-FAILED";

//    const char g_szSTART_BEGIN[]        = "Start-Begin";
//    const char g_szSTART_END[]          = "Start-Complete";
//    const char g_szSTART_FAILED[]       = "Start-Failed";

    const char g_szSTART_BEGIN[]     = "Start-Begin";  // "ProcessStateModelTransition4";   // "DIE_TEST-BEGIN";
    const char g_szSTART_END[]       = "Start-Complete";
    const char g_szSTART_FAILED[]    = "Start-Failed";  // ~ not quite... "ProcessStateModelTransition16";  // "DIE_TEST-FAILED";

    const char g_szDIE_TEST_END[]    = "TestRunComplete";  // "ProcessStateModelTransition5";   // "DIE_TEST-END";

    const char g_szLOT_START_BEGIN[]     = "StartLot-Begin";  // "ProcessStateModelTransition6";   // "LOT_TEST-BEGIN";
    const char g_szLOT_START_END[]       = "StartLot-Complete"; //"ProcessStateModelTransition7";   // "LOT_TEST-END";
    const char g_szLOT_START_FAILED[]    = "StartLot_Failed";               // "LOT_START-FAILED";

    const char g_szEND_LOT_BEGIN[]     = "EndLot-Begin";
    const char g_szEND_LOT_END[]       = "EndLot-Complete";   // "LOT_TEST-END";
    const char g_szEND_LOT_FAILED[]    = "EndLot-Failed";     // "LOT_TEST-FAILED";

    const char g_szPAUSE_BEGIN[]        = "Pause-Begin";     // "ProcessStateModelTransition11";  // "PAUSE-BEGIN";
    const char g_szPAUSE_END[]          = "Pause-Complete";  // "ProcessStateModelTransition12";  // "PAUSE-END";
    const char g_szPAUSE_FAILED[]       = "Pause-Failed";    // "ProcessStateModelTransition14";  // "PAUSE-FAILED";

    const char g_szRESUME_BEGIN[]       = "Resume-Begin";    // "ProcessStateModelTransition13";
    const char g_szRESUME_END[]         = "Resume-Complete"; // "RESUME_END";
    const char g_szRESUME_FAILED[]      = "Resume-Failed";   // "ProcessStateModelTransition14";

    const char g_szDUT_RESULT[]         = "DUTResult";
    
    const char g_szSTART_LOT[]          = "START_LOT";
    const char g_szWAFER_START[]        = "WAFER-START";
    const char g_szEND_LOT[]            = "END_LOT";
    const char g_szWAFER_END[]          = "WAFER-END";
    const char g_szOPEN_STDF[]          = "OPEN_STDF";
    const char g_szRobotStart[]         = "START_POLLING";
    #if 0 // STOP POLLING
    const char g_szStopPolling[]          = "STOP_POLLING";
    #endif

    const char g_szRESET_BEGIN[]        = "Reset-Begin";    // "ProcessStateModelTransition8";   // "RESET-BEGIN";
    const char g_szRESET_END[]          = "Reset-Complete"; // ProcessStateModelTransition19";
    const char g_szRESET_FAILED[]       = "Reset-Failed";   // "RESET-FAILED";

    const char g_szPP_OPENSTDF_BEGIN[]    = "OpenSTDF-Begin";  // These events are new. Part of Technical Intervention support.  
    const char g_szPP_OPENSTDF_END[]      = "OpenSTDF-Complete";
    const char g_szPP_OPENSTDF_FAILED[]   = "OpenSTDF-Failed";

    const char g_szPP_CLOSESTDF_BEGIN[]    = "CloseSTDF-Begin";  // These events are new. Part of Technical Intervention support.  
    const char g_szPP_CLOSESTDF_END[]      = "CloseSTDF-Complete";
    const char g_szPP_CLOSESTDF_FAILED[]   = "CloseSTDF-Failed";

// Excluded when implementing technichal intervention
//    const char g_szSINGLE_START_BEGIN[]   = "SingleStart-Begin"; // "ProcessStateModelTransition25";   // "SINGLE_START-BEGIN";
//    const char g_szSINGLE_START_END[]     = "SingleStart-Complete"; //ProcessStateModelTransition26";
//    const char g_szSINGLE_START_FAILED[]  = "SingleStart-Failed"; //SINGLE-START-FAILED";

    const char g_szRESTART_TESTER_BEGIN[]  = "RestartTester-Begin";
    const char g_szRESTART_TESTER_END[]    = "RestartTester-Complete";
    const char g_szRESTART_TESTER_FAILED[] = "RestartTester-Failed";  // "TESTER-RESTART-FAILED";

    const char g_szSHUTDOWN_BEGIN[]        = "Shutdown-Begin";
    const char g_szSHUTDOWN_END[]          = "Shutdown-Complete";
    const char g_szSHUTDOWN_FAILED[]       = "Shutdown-Failed";

    const char g_szLOCAL_BEGIN[]           = "Local-Begin";
    const char g_szLOCAL_END[]             = "Local-Complete";
    const char g_szLOCAL_FAILED[]          = "Local-Failed";

    const char g_szSTART_POLLING_BEGIN[]        = "StartRobotPolling-Begin";
    const char g_szSTART_POLLING_END[]          = "StartRobotPolling-Complete";
    const char g_szSTART_POLLING_FAILED[]       = "StartRobotPolling-Failed";

    const char g_szSTOP_POLLING_BEGIN[]        = "StopRobotPolling-Begin";
    const char g_szSTOP_POLLING_END[]          = "StopRobotPolling-Complete";
    const char g_szSTOP_POLLING_FAILED[]       = "StopRobotPolling-Failed";

    const char g_szALARM_PAUSED[]       = "AlarmPaused";    // ProcessStateModelTransition14";
    const char g_szPAUSE_ALARM_CLEARED_TO_PAUSE[] = "PauseAlarmClearedToPause"; // ProcessStateModelTransition15";
    const char g_szALARM_FROM_PROCESS[]  = "AlarmFromProcess";  // ProcessStateModelTransition16";
    const char g_szPAUSE_ALARM_CLEARED_TO_PROCESS[] = "PauseAlarmClearedToProcess";    // ProcessStateModelTransition17";
    const char g_szOPERATOR_RESET_BEGIN[] = "OperatorReset-Begin"; // ProcessStateModelTransition18";
    const char g_szINIT_ALARM_CLEARED[]  = "InitAlarmCleared";  // ProcessStateModelTransition21";
    const char g_szALARM_FROM_IDLE[]   = "AlarmFromIdle";    // ProcessStateModelTransition22";
    const char g_szALARM_CLEARED_TO_IDLE[]     = "AlarmClearedToIdle"; // ProcessStateModelTransition23";
    const char g_szREADY[]  = "Ready";  // ProcessStateModelTransition3";

    const char g_szSTDF_CREATED[]       = "STDF-Created";
    const char g_szSTDF_CLOSED[]        = "STDF-Closed";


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

    void openTempFile(std::string& pathStr, const std::string& prefix, const std::string& suffix, std::ofstream& fileStream) {
        std::string origPathStr(pathStr); // save copy of original
        pathStr += prefix;
        pathStr += "XXXXXX";
        pathStr += suffix;
        std::vector<char> path(pathStr.begin(), pathStr.end());
        path.push_back('\0');
        int fileDesc(mkstemps(&path[0], suffix.length()));
        if (fileDesc == -1) {
            // error could not create file
        }
        else {
            pathStr.assign(path.begin(), path.end()-1);
            fileStream.open(pathStr.c_str(), std::ios_base::trunc | std::ios_base::out);
            close(fileDesc);
            std::string logMsg("Opened temp file ");
            logMsg += pathStr;
            logMsg += "\n";
            writeToCgemLog(logMsg.c_str());
        }
    }
}


using namespace cgem;
using namespace amcl::mt;
using namespace pugi;

cgemCommandProcessor* cgemCommandProcessor::m_pThis = NULL;

static char gs_ioBuffer[3000];

static bool isCond(bool bFlag, Mutex& mut)
{
    MutexLock lock(mut);
    if(bFlag)
    {
        return true;
    }
    return false;
}


cgemCommandProcessor::cgemCommandProcessor(const cgemCB* pCB, cgemCfg* pCFG, 
                                           TSEMProcessState* pPS,
                                           const char* szTitle)
    : m_pCB(pCB)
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
//    , m_RecipeFromPP_SELECT(false)
    , m_pendingExec(PENDING_NONE)
//    , m_bSingleStartInProgress(false)  // SINGLE_START was excluded when implemented technichal intervention
    , m_bStoppingFromSettingUp(false)
    , m_bLockS2F41(false)
    , m_bOperatorResetFlag(true)
    , m_bPauseCmdAsCgemClearAlarm(false)
    , m_StartExecBegin(false)
    , m_StopExecBegin(false)
//    , m_PPSelectBegin(false)
    , m_PPUpdateBegin(false)
//    , m_PPUpdateCommandCalled(false)
    , m_UnloadBegin(false)
    , m_AbortLoadBegin(false)
    , m_AbortBegin(false)
    , m_StartLotBegin(false)
    , m_EndLotBegin(false)
    , m_PauseBegin(false)
    , m_ResumeBegin(false)
    , m_LocalBegin(false)
    , m_bStartLotCmdCalled(false)
    , m_bEndLotCmdCalled(false)
    , m_bCalledFromPausedState(false)
    , m_bCloseSTDFCmdCalled(false)
    , m_bOpenSTDFCmdCalled(false)
    , m_bInLot(false)
    , m_bPP_SELECT_BEGIN_posted(false)
    , m_bPP_SELECTfromIDLE(false)
    , m_cntLoadingSteps(0)
    , m_bNowLoading(false)
    , m_bhintResetReceived(false)
    , m_bhintResettingReceived(false)
    , m_bhintResetSuccessfullySent(false)
    , m_bhintProgRunDoneReceived(false)
    , m_contolState(0)
    , m_condComplete(false)
    , m_bSTART_POLLING_posted(false)
    , m_bSTOP_POLLING_posted(false)
    , m_currRoboPollingState(RS_STOPPED)
    , m_paramFileName("")

{
//    m_pPoolBinData = new MemPoolFixed<TSEMBinData>(1024);
    m_pDLPlans = new TSEMDLPlans(m_pCB);

    cgemASSERT(m_pThis == NULL);
    m_pThis = this;

    switchPS(GEM_READY);
}

cgemCommandProcessor::~cgemCommandProcessor(void)
{
    m_pThis = NULL;

    {
        MutexLock lock(m_mutQuit);
        m_bQuit = true;
        m_evtQuit.signal();
    }

    //DLPlans destruction
    delete m_pDLPlans;
    m_pDLPlans = NULL;

    //Pools destruction
//    delete m_pPoolBinData;
//    m_pPoolBinData = NULL;
}



void cgemCommandProcessor::logErr(const char* pszMessage)
{
    m_log.add(Errr, g_szFROM, pszMessage);
    std::cerr << "Error from " << g_szFROM << ": " << pszMessage << std::endl;
}

void cgemCommandProcessor::logInfo(const char* pszMessage, bool bShowMsgBox)
{
    m_log.add(Info, g_szFROM, pszMessage);
    if(bShowMsgBox)
    {
        std::cerr << "Error from " << g_szFROM << ": " << pszMessage << std::endl;
    }
}

void cgemCommandProcessor::logWarn(const char* pszMessage, bool bShowMsgBox)
{
    m_log.add(Warn, g_szFROM, pszMessage);
    if(bShowMsgBox)
    {
        std::cerr << "Error from " << g_szFROM << ": " << pszMessage << std::endl;
    }
}

bool cgemCommandProcessor::goRemote()
{
//  This is a link state change, so notify evxa

    CcgemInterface* IEvxa = CcgemInterface::GetInstancePtr();
    if (NULL == IEvxa) return false;
    evxaTester::CevxaTester* pTester = IEvxa->GetTesterClass();
    if (NULL == pTester) return false;

    //auto manger = Singleton<LTXC::Uxi::UxiManager>::init(l_switches.testerName());


    pTester->progCtrl()->clearStatus();
    pTester->progCtrl()->notifyGemStateChange(false, true, false, "");
    return true;
}

bool cgemCommandProcessor::goLocal()
{
//  This is a link state change, so notify evxa
    
    CcgemInterface* IEvxa = CcgemInterface::GetInstancePtr();
    if (NULL == IEvxa) return false;
    evxaTester::CevxaTester* pTester = IEvxa->GetTesterClass();
    if (NULL == pTester) return false;
    pTester->progCtrl()->clearStatus();
    pTester->progCtrl()->notifyGemStateChange(false, true, false, "");
    
    return true;
}


bool cgemCommandProcessor::tellTheTesterToUpdateStates()
{
    CcgemInterface* IEvxa = CcgemInterface::GetInstancePtr();
    if (NULL == IEvxa) return false;
    evxaTester::CevxaTester* pTester = IEvxa->GetTesterClass();
    if (NULL == pTester) return false;
    pTester->progCtrl()->clearStatus();
    // Link Control Spool
    if(EVXA::OK != pTester->progCtrl()->notifyGemStateChange(true, true, true, ""))
    {
        return false;
    }
    
    return true;
}


void cgemCommandProcessor::onAlarmSet(const char* szAlarm)
{
    //wxString sALName = event.GetString();
    std::string sALName = szAlarm;

    m_bhintResetReceived = false;
    m_bhintResettingReceived = false;
    m_bhintResetSuccessfullySent = false;
    m_bhintProgRunDoneReceived = false;

    //if(sALName.IsEmpty())
    if(sALName.empty())
    {
        logErr("Please select the Alarm Name of Alarm you want to set!");
        return;
    }

    // Init "ABORTLEVEL" EC
    initAlarmLevelEC(szAlarm);

    //we can set alarm if there is a transition exist to the "alarm"
    //state or if we are already there
    if(!(m_pPS->canSwitchTo(INIT_WITH_ALARMS) ||
        m_pPS->canSwitchTo(IDLE_WITH_ALARMS) ||
        m_pPS->canSwitchTo(ALARM_PAUSED) ||
        m_pPS->getCurProcessState() == INIT_WITH_ALARMS ||
        m_pPS->getCurProcessState() == IDLE_WITH_ALARMS ||
        m_pPS->getCurProcessState() == ALARM_PAUSED))
    {
        logErr("This state is free of alarms, the Alarm can not be set!");
        return;
    }

    try
    {
        bool bRet = m_pCB->m_pfnAlarm(m_pCB->m_pvCtx, 
            sALName.c_str(), true, true);
        if(!bRet)
        {
            logErr("The Alarm is already set!");
            return;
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
        logErr(gErr.what());
    }
}


void cgemCommandProcessor::onAlarmClear(const char* szAlName, 
                                        const EVX_ALARM_STATE alarm_state, 
                                        const ALARM_TYPE alarm_type)
{
    // Set proper alarm-cleared collection event
    const char* szCEname;

    eTSEMState newStateToSwitchTo = m_pPS->getPrevProcessState();
    if(RESETTING == newStateToSwitchTo)
    {
        // If 
        newStateToSwitchTo = PAUSED;
    }

    eTSEMState currState = m_pPS->getCurProcessState();

    bool bChanged = m_pCB->m_pfnAlarm(m_pCB->m_pvCtx, szAlName, false, true);
    if(!bChanged)
    {
        logErr("The Alarm is already cleared!");
        return; //??? TODO: Check this
    }

    szCEname = "";  // Just for the sake of get rid of compiler warning. Logically we are not to come to 'default' case below.
    if(currState == ALARM_PAUSED)
    {
        switch(newStateToSwitchTo)
        {
            case PAUSING:
            case PAUSED:    szCEname = "PauseAlarmClearedToPause";
                            break;

            case SETTING_UP:
            case STOPPING:
            case READY:
            case DIE_TEST:
            case LOT_TEST:  szCEname = "PauseAlarmClearedToProcess";
                            break;

            default:        ; cgemASSERT(false);  // the case should be discussed and decided what to do if happens
        }
    }
    else if(currState == INIT_WITH_ALARMS)
    {
        cgemASSERT(newStateToSwitchTo == INIT);

        if(m_pCB->m_pfnIsAnyAlarmSet(m_pCB->m_pvCtx))
        {
            // Not all alarms are cleared yet
            return;
        }
        szCEname = "InitAlarmCleared";
    }
    else if(currState == IDLE_WITH_ALARMS)
    {
        cgemASSERT(newStateToSwitchTo == IDLE);

        if(m_pCB->m_pfnIsAnyAlarmSet(m_pCB->m_pvCtx))
        {
            // Not all alarms are cleared yet
            logOpStatus(szCEname);
            return;
        }
        szCEname = "AlarmClearedToIdle";
    }
    else if(currState == newStateToSwitchTo)
    {
        // Already paused (actually for the case of going back from resetting to paused.
        logOpStatus(szCEname);
        return;
    }
    else
    {
        // TODO: Check what to do in this case
        // logErr("Error in state transitions...");
        return;
    }

    logOpStatus(szCEname);
    switchPS(newStateToSwitchTo);
}


void cgemCommandProcessor::CheckAlarmClearCondition(int whatEvent)
{
    if(whatEvent == 1)
    {
        m_bhintProgRunDoneReceived = true;
    }
    else if(whatEvent == 2)
    {
        m_bhintResettingReceived = true;
    }
    else if(whatEvent == 3)
    {
        if (m_bhintResettingReceived   ||   m_bhintResetSuccessfullySent)
        {
            m_bhintResetReceived = true;
        }
    }
    else if(whatEvent == 4)
    {
        m_bhintResetSuccessfullySent = true;
    }

    if(m_pCB->m_pfnIsAnyAlarmSet(m_pCB->m_pvCtx)   // ||   ALARM_PAUSED == m_pPS->getCurProcessState()
       &&   m_bhintProgRunDoneReceived
       &&   (m_bhintResetReceived   ||   m_bhintResettingReceived   ||   m_bhintResetSuccessfullySent))
    {
        onAlarmClear("RuntimeError", EVX_ALARM_CLEAR, RUNTIME_ERROR);
    }
}


void cgemCommandProcessor::onTimerLog()
{
    std::list<cgem::LogItem*> lstLog;
    m_log.get(lstLog);

    if(!lstLog.empty())
    {
        std::list<cgem::LogItem*>::iterator iter;
        for(iter = lstLog.begin(); iter != lstLog.end(); ++iter)
        {
            LogItem* pLogItem = (*iter);
            outputToLogWnd(pLogItem);
        }
    }
}


void cgemCommandProcessor::outputToLogWnd(const LogItem* pLogItem)
{
    cgemASSERT(pLogItem != NULL);

    std::string sData = pLogItem->szTimeStamp;
    sData += "\t";
    sData += cgem::LogCollector::getLogTypeDesc(pLogItem->type);
    sData += "\t";
    sData += pLogItem->szFrom;
    sData += "\t";
    sData += pLogItem->szMsg;
    sData += "\n";

    std::cout << sData << std::endl;
}

void cgemCommandProcessor::logOpStart(const char* pszCMD, bool bLocal)
{
    sprintf(gs_ioBuffer, "Performing %s '%s'", bLocal ? "Local":"Remote", pszCMD);

    logInfo(gs_ioBuffer);
}

void cgemCommandProcessor::logOpEnd(const char* pszCMD, unsigned char HCACK, 
                          bool bLocal)
{
    if(HCACK == HCACK_OK)
    {
        sprintf(gs_ioBuffer, "%s '%s': OK", bLocal ? "Local":"Remote", pszCMD);
    }
    else if(HCACK == HCACK_DEFERRED_RUN)
    {
        sprintf(gs_ioBuffer, "%s '%s': OK deferred", bLocal ? "Local":"Remote", pszCMD);
    }
    else if(HCACK == HCACK_WRONG_PARAM)
    {
        sprintf(gs_ioBuffer, "%s '%s': Fail, wrong param.", bLocal ? "Local":"Remote", pszCMD);
    }
    else
    {
        sprintf(gs_ioBuffer, "%s '%s': Failed", bLocal ? "Local":"Remote", pszCMD);
    }
    
    logInfo(gs_ioBuffer);
}

void cgemCommandProcessor::logOpStatus(const char* pszStatus, bool bNote)
{
    m_pCB->m_pfnEvent(m_pCB->m_pvCtx, pszStatus, bNote);
    logInfo(pszStatus);
}

void cgemCommandProcessor::warnHCACKRemote(const char* pszCmdName)
{
//    wxString sMsg;
//    sMsg.Printf("The '%s' command error: unable to perform in remote mode!",
//        pszCmdName);
//    logErrr(sMsg.c_str());
}

void cgemCommandProcessor::warnHCACKErr(const char* pszCmdName, unsigned char HCACK)
{
//    wxString sMsg;
//    if(HCACK <= HCACK_OTHER)
//    {
//        sMsg.Printf("The '%s' command error: '%s'!",
//            pszCmdName, CGStatesDesc::getHCACKDesc((eHCACK)HCACK));
//    }
//    else
//    {
//        sMsg.Printf("The '%s' command error: '%u'!",pszCmdName, HCACK);
//    }
//    logErrr(sMsg.c_str());
}


void cgemCommandProcessor::updateStatus(const char* pszStatus)
{
    /*  CANDIDATE_TO_SKIP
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
    */
}


unsigned char cgemCommandProcessor::proc_START_EXEC(const CDataItem& diCommand, 
                                       CDataItem& diRespond)
{
    logOpStart(g_szSTART_EXEC, false);

    // We do not support START_EXEC command
    // RESTART_TESTER should be used instead
    return HCACK_REJECT;

    #if 0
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

    #endif
}

unsigned char cgemCommandProcessor::onCmd_START_EXEC()
{
    if(m_bLockS2F41)
    {
        return HCACK_CAN_NOT_PERFORM_NOW;
    }

    unsigned char ret = HCACK_OTHER;

    if (m_pPS->getCurProcessState() == GEM_READY &&
        m_pPS->canSwitchTo(INIT))
    {
        try
        {
            ret = DoSTART_EXEC();
        }
        catch (SyncErr& sErr) 
        {
            std::string sErrDesc;
            format(sErrDesc, "Error creating thSTART_EXEC thread: %s",
                sErr.what());

            m_pCB->m_pfnOnError(m_pCB->m_pvCtx, g_szFROM, sErrDesc.c_str());
        }

//	        testerClass->progCtrl().restartTester(); // switchPS(INIT) now happens in state notification callback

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

unsigned char  cgemCommandProcessor::DoSTART_EXEC()
{
    logOpStatus(g_szSTART_EXEC_BEGIN);
    m_StartExecBegin = true;
    switchPS(INIT);

    CcgemInterface* IEvxa = CcgemInterface::GetInstancePtr();
   
    evxaTester::CevxaTester* pTester = NULL;

    if (NULL != IEvxa) 
        pTester = IEvxa->GetTesterClass();

    if (NULL != pTester) 
    {
        // We have already connected to the tester
        if(pTester->haveTesterConnection())
        {
            // TODO: Find out if we need to check the state of the tester 
            //       and probably switch to state other than INIT.
            //       (Check TSEM122 requirements)
            OnStart_EXEC_Done();
            //logOpStatus(g_szSTART_EXEC_END);
            //switchPS(IDLE);
            return HCACK_OK;
        }
    
        // -ngem as we are already running, so don't kill this process
        if(pTester->connect(true, "-ngem"))
        {
            return HCACK_DEFERRED_RUN;
        }
    }

    logOpStatus(g_szSTART_EXEC_FAILED);
    logOpStatus(g_szALARM_FROM_IDLE);
    setAlarm("RuntimeError");
    m_StartExecBegin = false;

    return HCACK_OTHER;
}


void cgemCommandProcessor::OnStart_EXEC_Done()
{
    if (false == m_StartExecBegin) 
    {
	logOpStatus(g_szSTART_EXEC_BEGIN);
	m_StartExecBegin = true;
    }
    logOpStatus(g_szSTART_EXEC_END);
    switchPS(IDLE);
    m_StartExecBegin = false;
}

/*

void cgemCommandProcessor::START_EXEC()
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


unsigned char cgemCommandProcessor::proc_STOP_EXEC(const CDataItem& diCommand, 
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

unsigned char cgemCommandProcessor::onCmd_STOP_EXEC()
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

void* cgemCommandProcessor::thSTOP_EXEC(void* pvParam)
{
    cgemCommandProcessor* pThis = (cgemCommandProcessor*)pvParam;
    cgemASSERT_r(pThis, NULL);

    pThis->STOP_EXEC();

    return NULL;
}

void cgemCommandProcessor::STOP_EXEC()
{
    try
    {
        logOpStatus(g_szSTOP_EXEC_BEGIN);
        m_StopExecBegin = false;
        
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
*/

unsigned char cgemCommandProcessor::proc_PP_SELECT(const CDataItem& diCommand, 
                                                   CDataItem& diRespond)
{
    logOpStart(g_szPP_SELECT, false);
    m_paramFileName = "";

    if(m_bLockS2F41)
    {
	writeToCgemLog("proc_PP_SELECT CANNOT PERFORM NOW 1\n");
        return HCACK_CAN_NOT_PERFORM_NOW;
    }

    unsigned char HCACK = HCACK_OTHER;
    
    std::list<SECS_U4> lstSites;
    std::string sPARAM;
    std::string sPPID;
    bool bPPID = false;
    bool foundExistingKeyword(false);
    bool hasExtraParams(false);
    std::vector<std::pair<std::string, std::string>> paramVec;
    std::list<CDataItem> lstWrongParams;

    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    for (int i = 0; i < nParamCount; ++i)
    {
        std::string sCPNAME;
        processCP(diCommand, sCPNAME);

        if(sCPNAME == "DEFINEDSITELIST")
        {
            foundExistingKeyword = true;
            proc_SITELIST(lstWrongParams, sCPNAME, diCommand, lstSites);
            if (hasExtraParams) {
                addToRCWrongParamsList(sCPNAME, 3, lstWrongParams);
            }
        }
        else if(sCPNAME == "PROCESSPARAMETER")
        {
            foundExistingKeyword = true;
            if(diCommand.GetNextDataType() == SEMI_A)
            {
                readSEMI_A(diCommand, sPARAM);
                if(sPARAM.length() > 80)
                {
                    //format is incorrect
                    addToRCWrongParamsList(sCPNAME, 3, lstWrongParams);
                }
                else if (hasExtraParams) {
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
            foundExistingKeyword = true;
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
            hasExtraParams = true;
            //put it in the wrong params list. don't know the order and could find wrong params before or after existing keywords
            addToRCWrongParamsList(sCPNAME, 3, lstWrongParams);
            //diCommand.skipDataItem();
            //Get the params passed in and create the xml file
            if(diCommand.GetNextDataType() == SEMI_A) {
                readSEMI_A(diCommand, sPARAM);
                paramVec.push_back(std::pair<std::string,std::string>(sCPNAME, sPARAM));
            }
            else {
                //type is incorrect
                addToRCWrongParamsList(sCPNAME, 3, lstWrongParams);
                diCommand.skipDataItem();
            }
        }
    }
    if (hasExtraParams) {
        if (!foundExistingKeyword) {
            // construct the xml file
            std::ofstream paramFile;
            std::string dirFileName("/tmp/");
            std::string prefix("cgemload");
            std::string suffix(".tpwithparams");
            std::string paramFileName("");
            openTempFile(dirFileName, prefix, suffix, paramFile);
            m_paramFileName = dirFileName;
            if (paramFile.is_open()) {
                pugi::xml_document doc;
                auto declarationNode = doc.append_child(pugi::node_declaration);
                declarationNode.append_attribute("version") = "1.0";
                declarationNode.append_attribute("encoding") = "UTF-8";
                auto root = doc.append_child("testerRecipe");
                //loop through parameters and write to xml
                for (auto const &param : paramVec) {
                    pugi::xml_node parameters = root.append_child("parameter");
                    parameters.append_attribute("name") = param.first.c_str();
                    parameters.append_child(pugi::node_pcdata).set_value(param.second.c_str());
                }
                doc.save(paramFile);
            }
            else {
                std::string logMsg("proc_PP_SELECT: failed to open temp file ");
                logMsg += paramFileName;
                logMsg += "\n";
                writeToCgemLog(logMsg.c_str());
                HCACK = HCACK_WRONG_PARAM;
            }
        }
    }

    if(!bPPID && !hasExtraParams)
    {
        // either PPID is mandatory or extra params are mandatory
        // If multiple params are passed in and any of the keywords are used then report an error listing the params
        addToRCWrongParamsList("PPID", 1, lstWrongParams);
    }

    if(lstWrongParams.empty() || (hasExtraParams && !foundExistingKeyword))
    {
        if(m_pCB->m_pfnIsRemote(m_pCB->m_pvCtx))
        {
            HCACK = onCmd_PP_SELECT(sPPID.c_str(), lstSites, m_paramFileName); // also pass the file name down
        }
        else
        {
	    writeToCgemLog("proc_PP_SELECT CANNOT PERFORM NOW\n");
            HCACK = HCACK_CAN_NOT_PERFORM_NOW;
        }
    }
    else
    {
        if (bPPID) {
            addToRCWrongParamsList("PPID", 3, lstWrongParams);
        }
        fillRCWrongParamsList(lstWrongParams, diRespond);
        HCACK = HCACK_WRONG_PARAM;
 	writeToCgemLog("proc_PP_SELECT WRONG PARAM\n");
    }

    logOpEnd(g_szPP_SELECT, HCACK, false);
    return HCACK;
}

unsigned char cgemCommandProcessor::onCmd_PP_SELECT(const char* pszPPID,
    const std::list<SECS_U4>& lstSites, std::string& paramFileName)
{
    if(m_bLockS2F41)
    {
    	writeToCgemLog("onCmd_PP_SELECT CANNOT PERFORM NOW\n");
        return HCACK_CAN_NOT_PERFORM_NOW;
    }

    unsigned char ret = HCACK_OTHER;

    if((m_pPS->canSwitchTo(PAUSED_SETTING_UP)  &&  isTIsupprted())  &&  !m_bStopExecCalled)
    {
        if (ALARM_PAUSED == m_pPS->getCurProcessState())
    {
            return HCACK_CAN_NOT_PERFORM_NOW;
            // switchPS(PAUSED);
        }
        if (paramFileName.empty()) {
        try
        {
            ret = DoPP_UPDATE(pszPPID); // m_sTIrecipeID.c_str());
        }
        catch (SyncErr& sErr) 
        {
            std::string sErrDesc;
            format(sErrDesc, "Error creating thPP_SELECT thread: %s", sErr.what());
            m_pCB->m_pfnOnError(m_pCB->m_pvCtx, g_szFROM, sErrDesc.c_str());
            }
        }
    }
    else if (((m_pPS->getCurProcessState() == IDLE)
         ||  (m_pPS->getCurProcessState() == IDLE_WITH_ALARMS))
         &&  m_pPS->canSwitchTo(SETTING_UP) && !m_bStopExecCalled)
    {
        // Clear any alarm before doing new PP_SELECT (that is from IDLE_WITH_ALARMS or ALARM_PAUSED
        if(m_pCB->m_pfnIsAnyAlarmSet(m_pCB->m_pvCtx))
        {
            onAlarmClear("RuntimeError", EVX_ALARM_CLEAR, RUNTIME_ERROR);
        }

        if (m_pPS->getCurProcessState() == IDLE_WITH_ALARMS)  
        {
            switchPS(IDLE);
        }

        try
        {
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
                        writeToCgemLog("onCmd_PP_SELECT NO OBJECT EXISTS\n");
                        return HCACK_NO_OBJECT_EXIST;
                    }
                }
            }

            ret = DoPP_SELECT(pszPPID, m_lstPPSelectSites, paramFileName); // pass the file name
        }
        catch (SyncErr& sErr) 
        {
            std::string sErrDesc;
            format(sErrDesc, "Error creating thPP_SELECT thread: %s", sErr.what());
            m_pCB->m_pfnOnError(m_pCB->m_pvCtx, g_szFROM, sErrDesc.c_str());
        }
    }
    else if (SETTING_UP == m_pPS->getCurProcessState()   ||   READY == m_pPS->getCurProcessState())
    {
        writeToCgemLog("onCmd_PP_SELECT wrong CurProcessState\n");
        ret = HCACK_REJECT;
    }
    else
    {
        writeToCgemLog("onCmd_PP_SELECT wrong cannot perform now\n");
        ret = HCACK_CAN_NOT_PERFORM_NOW;
    }
    return ret;
}


unsigned char cgemCommandProcessor::DoPP_SELECT(const char* pszPPID, const std::list<SECS_U4>& lstSites, const std::string& paramFileName)
{
//    m_PPUpdateCommandCalled = false;
    if(PP_OK == PP_SELECT_prepare(pszPPID, paramFileName)) //, lstSites)
    {
        if(canContinuePPSELECT())
        {
            CcgemInterface* IEvxa = CcgemInterface::GetInstancePtr();

            if(IEvxa)
            {
                evxaTester::CevxaTester* pTester = IEvxa->GetTesterClass();
                if(pTester)
                {
                    if(pTester->haveTestHead())
                    {
                        pTester->testHead()->clearStatus();
                        if(pTester->testHead()->isTesterReady())
                            writeToCgemLog("DoPP_SELECT isTesterReady=YES\n");
                        else
                            writeToCgemLog("DoPP_SELECT isTesterReady=NO\n");
                    }
                    else 
                    {
                        writeToCgemLog("DoPP_SELECT haveTestHead = NO\n");
                    }
			     
                    ProgramControl* pProgCtrl = pTester->progCtrl();
                    if(pProgCtrl)
                    {
                        std::string l_ppBody;
                        if (paramFileName.empty()) {
                            getPPBody(pszPPID, l_ppBody); // if it's a file name don't call getPPBody
                        }
                        else {
                            l_ppBody = paramFileName;
                        }
            			pProgCtrl->clearStatus();
            			writeToCgemLog("DoPP_SELECT pProgCtrl->load %s\n",l_ppBody.c_str());
            			if(EVXA::OK == pProgCtrl->load(l_ppBody.c_str(), EVXA::NO_WAIT))
                        {
                            return HCACK_DEFERRED_RUN;
                        }
            			else 
            			{
            			    writeToCgemLog("DoPP_SELECT pProgCtrl->load failed: %s\n", pProgCtrl->getStatusBuffer());
            			    if (0 == access(l_ppBody.c_str(), F_OK))
            			    {
            				writeToCgemLog("DoPP_SELECT file found: %s\n", l_ppBody.c_str());
            			    }
            			    else
            			    {
            				writeToCgemLog("DoPP_SELECT file NOT found: %s\n", l_ppBody.c_str());
            			    }
                            if (!paramFileName.empty()) {
                                if (remove(paramFileName.c_str()) != 0) {
                                    std::string errStr("Failed to delete ");
                                    errStr += paramFileName;
                                    writeToCgemLog(errStr.c_str());
                                }
                                else {
                                    std::string msgStr("Successfully deleted ");
                                    msgStr += paramFileName;
                                    msgStr += "\n";
                                    writeToCgemLog(msgStr.c_str());
                                } 
                            }
            			}
                    }
        		    else
        		    {
        			writeToCgemLog("DoPP_SELECT ProgCtrl=NULL\n");
        		    }
                }
        		else
        		{
        		    writeToCgemLog("DoPP_SELECT pTester=NULL\n");
        		}
            }
    	    else 
    	    {
                writeToCgemLog("DoPP_SELECT IEvxa=NULL\n");
    	    }

            OnPP_SELECT_Done(pszPPID, stateFailed, false); //, lstSites);
            return HCACK_OTHER;
        }
    	else
    	{
    	    writeToCgemLog("DoPP_SELECT canContinuePPSELECT=FALSE");
    	}
    }
    else
    {
        writeToCgemLog("DoPP_SELECT ppselect_prepare failed\n");
    }

    m_sPPID = "";

    ResetPP_SELECTvariables();

    return HCACK_OTHER;
}

int cgemCommandProcessor::validateLoading(const char* someName)
{
    ++m_cntLoadingSteps;

    m_bNowLoading = true;

//    if(!m_bPP_SELECT_BEGIN_posted) 
//    {
//        logOpStatus(g_szPP_SELECT_BEGIN);
//        m_bPP_SELECT_BEGIN_posted = true;

//        m_PPSelectBegin = true;
//    }

    if (m_sPPID.empty())
    {
        if (m_sTIrecipeID.empty())
        {
            m_sPPID = "unknown";  // someName
        }
        else
            m_sPPID = m_sTIrecipeID;
    }

    if(m_bPP_SELECTfromIDLE   &&   m_PPUpdateBegin)
    {
        if (!m_pPS->canSwitchTo(SETTING_UP))
            return PP_VALIDATE_ERR;

        switchPS(SETTING_UP);
    }

    return PP_OK;
}

void cgemCommandProcessor::ResetPP_SELECTvariables()
{
//    m_PPSelectBegin = false;
}

int cgemCommandProcessor::PP_SELECT_prepare(const char* pszPPID, const std::string& paramFileName) // , const std::list<SECS_U4>& lstSites)
{
    int iRet = PP_UNKNOWN_ERR;
    try
    {
        logOpStatus(g_szPP_SELECT_BEGIN);
        m_bPP_SELECT_BEGIN_posted = true;

        m_bPP_SELECTfromIDLE = (IDLE == m_pPS->getCurProcessState());
        m_cntLoadingSteps = 0;
        m_bNowLoading = false;
//        m_PPSelectBegin = true;
        if (paramFileName.empty()) {
        m_sPPID = pszPPID;
        }
        // Sometimes ProgramControl::load() function responds late. To prevent any operation take place before 
        // EVX_PROGRAM_LOADING notification received switch to SETTING_UP state here.
        // (aararaty)
        switchPS(SETTING_UP);

        if (paramFileName.empty()) {
            iRet = parsePP(pszPPID);
        }
        else {
            iRet = PP_OK; // using paramFileName instead of PPID. Always valid at this point
        }
        if(iRet != PP_OK)
        {
            logOpStatus(g_szPP_SELECT_FAILED);
//            m_PPSelectBegin = false;
            logOpStatus(g_szALARM_FROM_PROCESS);
            //we will not transition to the ALARM_PAUSED, because the program
            //is not loaded, so we return to IDLE and generate an alarm
            switchPS(IDLE);

            if(iRet == PP_VALIDATE_ERR)
            {
                setAlarm("RuntimeError");  //"PPValidate");
            }
            else if(iRet == PP_DATA_GET_ERR)
            {
                setAlarm("RuntimeError"); //"PPDataGet");
            }
            else if(iRet == PP_NOT_EXIST_ERR)
            {
                setAlarm("RuntimeError");  //"PPNotExist");
            }
        }
    }
    catch (CGEMErr& gErr) 
    {
        m_pCB->m_pfnOnError(m_pCB->m_pvCtx, g_szFROM, gErr.what());
    }
    return iRet;
}


void cgemCommandProcessor::OnPP_SELECT_Done(const char* szProgName, int status, bool isXtrf) // const char* pszPPID)  //, const std::list<SECS_U4>& lstSites)
{
    if(m_bLockS2F41)
    {
        // It might be not safe to play with nvm if the tester is going to restart (and  kill CGEM)
        return;
    }

    try
    {
        m_bNowLoading = false;
//    	if (false == m_PPSelectBegin) 
//    	{
//    	    logOpStatus(g_szPP_SELECT_BEGIN);
//    	    m_PPSelectBegin = true;
//    	}
    	if (statePassed == status)
        {
            if(GetProgramLoaded())
            {
                // If PP_SELECT was called from IDLE and is reloading a program then OnPP_SELECT_Done is going to be called twice, once when 
                // PP program is loaded and second time when XTRF processing is completed. (Can happen in any order)
                if(READY != m_pPS->getCurProcessState())
                {
                    // The program has been successfully loaded
            //set PP vars
            int iLen = (int)m_sPPID.length();

                    m_pCB->m_pfnSetVarValue(m_pCB->m_pvCtx, "GemPPExecName", m_paramFileName.empty() ? m_sPPID.c_str() : m_paramFileName.c_str(), iLen);
                    m_pCB->m_pfnSetVarValue(m_pCB->m_pvCtx, "TsemProcessProgramID", m_paramFileName.empty() ? m_sPPID.c_str() : m_paramFileName.c_str(), iLen);
	    logOpStatus("GemPPSelect");
            logOpStatus("SetupComplete");

//                    if (!m_PPUpdateBegin)
                    if(m_bPP_SELECTfromIDLE)
                    {
                        switchPS(READY);
                    }

//                    if(PAUSED == m_pPS->getCurProcessState())
//                    {
//                    }
//                    else if(PAUSED_SETTING_UP == m_pPS->getCurProcessState())
//                    {
//                        switchPS(PAUSED);
//                    }
//                    else
//                    {
//                        switchPS(READY);
//                    }
                }

                // stay in READY state
            }
            else if(m_PPUpdateBegin)
            {
                //Switch back to IDLE
                switchPS(IDLE);
            }

            if (isXtrf)
            {
                logOpStatus(g_szPP_TI_RECIPE_END);
            }

            // Call g_szPP_SELECT_END event here only if PP_SELECT was called for Program, not TI recipe.
            if(m_cntLoadingSteps <= 1)
            {
                if(m_bPP_SELECT_BEGIN_posted)
                {
                    logOpStatus(g_szPP_SELECT_END);
                    m_bPP_SELECT_BEGIN_posted = false;
                }
            }
        }
		else if (stateFailed == status)
        {
            // if failed...

            if(isXtrf)
            {
                // If we got here then PP_SELECT for XTRF was called from IDLE state. Otherwise OnPP_UPDATE_Done() will be called instead

                logOpStatus(g_szPP_TI_RECIPE_FAILED);

                // We are not going to have double notifications if the program load failed. So, force m_cntLoadingSteps to 'last' step
                if(m_cntLoadingSteps > 1)
                    m_cntLoadingSteps = 1;
            }

            if(m_cntLoadingSteps <= 1)
            {
                if(m_bPP_SELECT_BEGIN_posted)
                {
                    logOpStatus(g_szPP_SELECT_FAILED);
                    m_bPP_SELECT_BEGIN_posted = false;
                }
            }

            logOpStatus(g_szALARM_FROM_PROCESS);

            if(GetProgramLoaded())
            {
                // TI recipe has been called with PP_SELECT, which successfully reloaded the program
                // but then failed
                if(READY != m_pPS->getCurProcessState())
                    switchPS(READY);

                switchPS(PAUSING);
                switchPS(PAUSED);

                // Will cause transition to ALARM_PAUSED from READY state
            }
            else
            {
                //we will not transition to the ALARM_PAUSED, because the program
                //is not loaded, so we return to IDLE and generate an alarm
                switchPS(IDLE);
            }

            setAlarm("RuntimeError");  //"PPSelectFail01");
        }
		else
		{
			if(m_PPUpdateBegin)
    {
			   //Switch back to IDLE
               switchPS(STOPPING);
			   switchPS(IDLE);
			}

			if (isXtrf)
			{
			   logOpStatus(g_szABORTLOAD_END);
			   logOpStatus(g_szPP_TI_RECIPE_END);

			   // We are not going to have double notifications if the program load was not finished (aborted).
			   // So, force m_cntLoadingSteps to 'last' step
			   if(m_cntLoadingSteps > 1)
				   m_cntLoadingSteps = 1;
			}

			// Call g_szPP_SELECT_END event here only if PP_SELECT was called for Program, not TI recipe.
			if(m_cntLoadingSteps <= 1)
			{
			   if(m_bPP_SELECT_BEGIN_posted)
			   {
				   logOpStatus(g_szPP_SELECT_FAILED);
				   m_bPP_SELECT_BEGIN_posted = false;
			   }
			}
		}
    }
    catch (CGEMErr& gErr) 
    {
        m_pCB->m_pfnOnError(m_pCB->m_pvCtx, g_szFROM, gErr.what());
    }

    if(--m_cntLoadingSteps <= 0)
    {
        m_bPP_SELECTfromIDLE = false;
        m_PPUpdateBegin = false;
    }
}


// agilliga, not going to use this funtion at this time
int cgemCommandProcessor::parsePP(const char* pszPPID)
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
#if 0
//#ifndef HAVE_CGEM_ENVISION
            try
            {
                //check, if pBody is a valid XML
                cgemEvxaPP pp(pszBody);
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
#endif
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


unsigned char cgemCommandProcessor::proc_PP_UPDATE(const CDataItem& diCommand, CDataItem& diRespond)
{
    logOpStart(g_szPP_UPDATE, false);

    if(m_bLockS2F41)
    {
        writeToCgemLog("proc_PP_UPDATE CANNOT PERFORM NOW 1\n");
        return HCACK_CAN_NOT_PERFORM_NOW;
    }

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

//        if(sCPNAME == "DEFINEDSITELIST")
//        {
//            proc_SITELIST(lstWrongParams, sCPNAME, diCommand, lstSites);
//        }
//        else if(sCPNAME == "PROCESSPARAMETER")
//        {
//            if(diCommand.GetNextDataType() == SEMI_A)
//            {
//                readSEMI_A(diCommand, sPARAM);
//                if(sPARAM.length() > 80)
//                {
//                    //format is incorrect
//                    addToRCWrongParamsList(sCPNAME, 3, lstWrongParams);
//                }
//            }
//            else
//            {
//                //type is incorrect
//                addToRCWrongParamsList(sCPNAME, 3, lstWrongParams);
//                diCommand.skipDataItem();
//            }
//        }
//        else 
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

    if(!bPPID)
    {
        //the parameter is mandatory, but not given
        addToRCWrongParamsList("PPID", 1, lstWrongParams);
    }

    if(lstWrongParams.empty())
    {
        if(m_pCB->m_pfnIsRemote(m_pCB->m_pvCtx))
        {
            HCACK = onCmd_PP_UPDATE(sPPID.c_str());
        }
        else
        {
            writeToCgemLog("proc_PP_UPDATE CANNOT PERFORM NOW\n");
            HCACK = HCACK_CAN_NOT_PERFORM_NOW;
        }
    }
    else
    {
        fillRCWrongParamsList(lstWrongParams, diRespond);
        HCACK = HCACK_WRONG_PARAM;
        writeToCgemLog("proc_PP_UPDATE WRONG PARAM\n");
    }

    logOpEnd(g_szPP_UPDATE, HCACK, false);
    return HCACK;
}

unsigned char cgemCommandProcessor::onCmd_PP_UPDATE(const char* pszPPID)
{
    if(m_bLockS2F41)
    {
        writeToCgemLog("onCmd_PP_UPDATE CANNOT PERFORM NOW\n");
        return HCACK_CAN_NOT_PERFORM_NOW;
    }

    unsigned char ret = HCACK_OTHER;

    if (m_pPS->canSwitchTo(PAUSED_SETTING_UP) && !m_bStopExecCalled)
    {
        if (m_pPS->getCurProcessState() == ALARM_PAUSED)
	    switchPS(PAUSED);

        try
        {
//            {
/*                MutexLock lock(m_mutSites);
//                if(lstSites.empty())
                {
                    //if PP-SELECT command has no SITELIST parameter
                    //or it is empty we assume that all current test sites
                    //should be initially enabled
                    m_lstPPSelectSites.assign(m_lstDefaultSites.begin(),
                        m_lstDefaultSites.end());
                }
/ *
                else
                {
                    if(isSiteListValid(lstSites))
                    {
                        m_lstPPSelectSites.assign(lstSites.begin(), 
                            lstSites.end());
                    }
                    else
                    {
			writeToCgemLog("onCmd_PP_UPDATE NO OBJECT EXISTS\n");
			return HCACK_NO_OBJECT_EXIST;
                    }
                }
*/
//            }

            ret = DoPP_UPDATE(pszPPID); // m_sTIrecipeID.c_str());
        }
        catch (SyncErr& sErr) 
        {
            std::string sErrDesc;
            format(sErrDesc, "Error creating thPP_UPDATE thread: %s",
                sErr.what());
            m_pCB->m_pfnOnError(m_pCB->m_pvCtx, g_szFROM, sErrDesc.c_str());
        }
    }
    else if (m_pPS->getCurProcessState() == PAUSED_SETTING_UP)
    {
        writeToCgemLog("onCmd_PP_UPDATE wrong CurProcessState\n");
        ret = HCACK_REJECT;
    }
    else
    {
        writeToCgemLog("onCmd_PP_UPDATE wrong cannot perform now\n");
        ret = HCACK_CAN_NOT_PERFORM_NOW;
    }

    return ret;
}


unsigned char cgemCommandProcessor::DoPP_UPDATE(const char* pszPPID)
{
//    m_PPUpdateCommandCalled = true;
    logOpStatus(g_szPP_SELECT_BEGIN);
    m_bPP_SELECT_BEGIN_posted = true;

    m_PPUpdateBegin = true;
//    m_PPSelectBegin = false;
    m_sTIrecipeID = pszPPID;
    setDV("GemTIRecipeID", m_sTIrecipeID);
    logOpStatus(g_szPP_TI_RECIPE_BEGIN);

    switchPS(PAUSED_SETTING_UP);

//    if(PP_OK == PP_UPDATE_prepare(pszPPID)) //, lstSites)
    {
        if(canContinuePPSELECT())  // Fits work OK for PP_UPDATE the same way
        {
            CcgemInterface* IEvxa = CcgemInterface::GetInstancePtr();

            if(IEvxa)
            {
                evxaTester::CevxaTester* pTester = IEvxa->GetTesterClass();
                if(pTester)
                {
                    if(pTester->haveTestHead())
                    {
                        pTester->testHead()->clearStatus();
                        if(pTester->testHead()->isTesterReady())
                            writeToCgemLog("DoPP_UPDATE isTesterReady=YES\n");
                        else
                            writeToCgemLog("DoPP_UPDATE isTesterReady=NO\n");
                    }
                    else
                    {
                        writeToCgemLog("DoPP_UPDATE haveTestHead = NO\n");
                    }
			     
                    ProgramControl* pProgCtrl = pTester->progCtrl();

                    if(pProgCtrl)
                    {
                        std::string l_ppBody;
                        getPPBody(pszPPID, l_ppBody);

                        pProgCtrl->clearStatus();
                        writeToCgemLog("DoPP_UPDATE pProgCtrl->load %s\n",l_ppBody.c_str());
                        if(EVXA::OK == pProgCtrl->load(l_ppBody.c_str(), EVXA::NO_WAIT))
                        {
                            return HCACK_DEFERRED_RUN;
                        }
            			else 
            			{
                            writeToCgemLog("DoPP_UPDATE pProgCtrl->load failed: %s\n", pProgCtrl->getStatusBuffer());
                            if (0 == access(l_ppBody.c_str(), F_OK))
                            {
                                writeToCgemLog("DoPP_UPDATE file found: %s\n", l_ppBody.c_str());
                            }
                            else
                            {
                                writeToCgemLog("DoPP_UPDATE file NOT found: %s\n", l_ppBody.c_str());
                            }
            			}
                    }
                    else
                    {
                        writeToCgemLog("DoPP_UPDATE ProgCtrl=NULL\n");
                    }
                }
                else
                {
                    writeToCgemLog("DoPP_UPDATE pTester=NULL\n");
                }
            }
            else 
            {
                writeToCgemLog("DoPP_UPDATE IEvxa=NULL\n");
            }

            OnPP_UPDATE_Done(stateFailed); //, lstSites);
            return HCACK_OTHER;
        }
        else
        {
            writeToCgemLog("DoPP_UPDATE canContinuePPSELECT=FALSE");
        }
    }
//    else
//    {
//        writeToCgemLog("DoPP_UPDATE ppselect_prepare failed\n");
//    }

    return HCACK_OTHER;
}

void cgemCommandProcessor::PP_UPDATE_Started()
{

//    if (m_PPSelectBegin)  //m_sTIrecipeID.empty())
//    {
        // The recipe is being processed as a result of PP_SELECT() from IDLE state, but not PP_UPDATE()
//        m_sTIrecipeID = m_sPPID;
//        m_RecipeFromPP_SELECT = true;
//    }
//    else if (false == m_PPUpdateBegin)
    if (false == m_PPUpdateBegin)
    {
//        m_PPUpdateCommandCalled = false;
        ++m_cntLoadingSteps;

        if (m_sTIrecipeID.empty())
        {

            if(m_sPPID.empty())
            {
                m_sTIrecipeID = "unknown";
            }
            else
                m_sTIrecipeID = m_sPPID;

            setDV("GemTIRecipeID", m_sTIrecipeID);
            logOpStatus(g_szPP_TI_RECIPE_BEGIN);
        }

        // For proper reaction on remote-local mode.
        if(!m_bStopExecCalled)
        {
            if(IDLE == m_pPS->getCurProcessState())
            {
                switchPS(SETTING_UP);
            }
            else if (PAUSED_SETTING_UP != m_pPS->getCurProcessState()  &&  
                     m_pPS->canSwitchTo(PAUSED_SETTING_UP) && !m_bStopExecCalled)
            {
                switchPS(PAUSED_SETTING_UP);
            }
        }
        m_PPUpdateBegin = true;
    }
}

/*
int cgemCommandProcessor::PP_UPDATE_prepare(const char* pszPPID) // , const std::list<SECS_U4>& lstSites)
{
    int iRet = PP_UNKNOWN_ERR;

#if 0
    try
    {
        logOpStatus(g_szPP_UPDATE_BEGIN);

        m_PPUpdateBegin = true;
        switchPS(PAUSED_SETTING_UP);

        iRet = parsePP(pszPPID);
        if(iRet != PP_OK)
        {
            logOpStatus(g_szPP_UPDATE_FAILED);
            m_PPUpdateBegin = false;
            logOpStatus(g_szALARM_FROM_PROCESS);
            switchPS(ALARM_PAUSED);

            if(iRet == PP_VALIDATE_ERR)
            {
                setAlarm("RuntimeError");  //"PPValidate");
            }
            else if(iRet == PP_DATA_GET_ERR)
            {
                setAlarm("RuntimeError"); //"PPDataGet");
            }
            else if(iRet == PP_NOT_EXIST_ERR)
            {
                setAlarm("RuntimeError");  //"PPNotExist");
            }
        }
    }
    catch (CGEMErr& gErr) 
    {
        m_pCB->m_pfnOnError(m_pCB->m_pvCtx, g_szFROM, gErr.what());
    }
#endif
    return iRet;
}
*/

void cgemCommandProcessor::OnPP_UPDATE_Done(int state) // const char* pszPPID)  //, const std::list<SECS_U4>& lstSites)
{
    if(m_bLockS2F41)
    {
        // It might be not safe to play with nvm if the tester is going to restart (and  kill CGEM)
        return;
    }

    try
    {
//        if (false == m_PPUpdateBegin)
//        {
//            logOpStatus(g_szPP_UPDATE_BEGIN);
//            m_PPUpdateBegin = true;
//        }

        if(statePassed == state)
        {
            //set PP vars
//            int iLen = (int)m_sTIrecipeID.length();
//            m_pCB->m_pfnSetVarValue(m_pCB->m_pvCtx, "GemTecIntUpdateRecipe", m_sTIrecipeID.c_str(), iLen);

            // It is assumed that if XTRF tries to reload a program and loading failed RecipeHandler will return 'failed' Recipe Status


            logOpStatus(g_szPP_TI_RECIPE_END);

            if(m_cntLoadingSteps <= 1)
            {
                if(m_bPP_SELECT_BEGIN_posted)
                {
                    logOpStatus(g_szPP_SELECT_END);
                    m_bPP_SELECT_BEGIN_posted = false;
                }
            }

            //if(m_PPUpdateCommandCalled)
            //{
            //    logOpStatus(g_szPP_UPDATE_END);
            //}

            if(!m_bPP_SELECTfromIDLE)
            {
                // Send pause command to the tester if needed..
                CcgemInterface* IEvxa = CcgemInterface::GetInstancePtr();
                if (IEvxa)
                {
                    evxaTester::CevxaTester* pTester = IEvxa->GetTesterClass();
                    if (pTester)
                    {
                        ProgramControl* pProgCtrl = pTester->progCtrl();
                        if (pProgCtrl)
                        {
                            pProgCtrl->clearStatus();
                            if (pProgCtrl->isTesterPaused()) 
                            {
                                // tester is in paused state so make cgem match.
                                if (!m_pPS->canSwitchTo(PAUSED))
                                {
                                    if (m_pPS->canSwitchTo(PAUSING))
                                    {
					switchPS(PAUSING);
                                    }
                                }
				switchPS(PAUSED);
                            }
                            else 
                            {
                                // tester is not in paused state so send the pause command.
                                pProgCtrl->clearStatus();
                                pProgCtrl->pause();
                            }
                        }
                    }
                }
            }
        }
		else if (stateFailed == state)
        {
            logOpStatus(g_szPP_TI_RECIPE_FAILED);

            if (0 == GetProgramLoaded())
            {
                // We are not going to have double notifications if the program load failed. So, force m_cntLoadingSteps to 'last' step
                if(m_cntLoadingSteps > 1)
                    m_cntLoadingSteps = 1;
            }

            if(m_cntLoadingSteps <= 1)
            {
                if(m_bPP_SELECT_BEGIN_posted)
                {
                    logOpStatus(g_szPP_SELECT_FAILED);
                    m_bPP_SELECT_BEGIN_posted = false;
                }

                m_bPP_SELECTfromIDLE = false;
                m_PPUpdateBegin = false;
            }
//            if (m_PPUpdateCommandCalled)
//            {
//                logOpStatus(g_szPP_UPDATE_FAILED);
//            }

            if(m_pPS->canSwitchTo(PAUSED))
                switchPS(PAUSED);

            logOpStatus(g_szALARM_FROM_PROCESS);
            setAlarm("RuntimeError");
        }
		else
		{
            logOpStatus(g_szABORTLOAD_END);
			logOpStatus(g_szPP_TI_RECIPE_END);

			if(m_cntLoadingSteps <= 1)
			{
				if(m_bPP_SELECT_BEGIN_posted)
				{
					logOpStatus(g_szPP_SELECT_FAILED);
					m_bPP_SELECT_BEGIN_posted = false;
				}
			}

            switchPS(STOPPING);
            switchPS(IDLE);
		}

//        m_PPUpdateBegin = false;
//        m_PPUpdateCommandCalled = false;
    }
    catch (CGEMErr& gErr) 
    {
        m_pCB->m_pfnOnError(m_pCB->m_pvCtx, g_szFROM, gErr.what());
    }

    if(--m_cntLoadingSteps <= 0)
    {
        m_bPP_SELECTfromIDLE = false;
        m_PPUpdateBegin = false;
    }

    m_sTIrecipeID = "";
}

////////////////////////// PPPP 


unsigned char cgemCommandProcessor::proc_STOP(const CDataItem& diCommand, CDataItem& diRespond)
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


unsigned char cgemCommandProcessor::onCmd_STOP()
{
    if(m_bLockS2F41)
    {
        return HCACK_CAN_NOT_PERFORM_NOW;
    }

    unsigned char ret = HCACK_OTHER;

    if (ALARM_PAUSED != m_pPS->getCurProcessState()   &&   m_pPS->canSwitchTo(STOPPING))
    {
        // Clear any alarm before unloading
        if(m_pCB->m_pfnIsAnyAlarmSet(m_pCB->m_pvCtx))
        {
            onAlarmClear("RuntimeError", EVX_ALARM_CLEAR, RUNTIME_ERROR);
        }

//        if (ALARM_PAUSED == m_pPS->getCurProcessState())
//        {
//            switchPS(PAUSED);  // Skip checking m_pPS->canSwitchTo(STOPPING), because it CAN
//        }

        ret = DoSTOP();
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


unsigned char cgemCommandProcessor::DoSTOP()
{
    logOpStatus(g_szSTOP_BEGIN);
    m_UnloadBegin = true;
    m_bStoppingFromSettingUp = false;

    CcgemInterface* IEvxa = CcgemInterface::GetInstancePtr();
    if(IEvxa != NULL)
    {
        evxaTester::CevxaTester* pTester = IEvxa->GetTesterClass();
	if(pTester != NULL)   
        {
	    writeToCgemLog("DoSTOP calling unload\n");
	    pTester->progCtrl()->clearStatus();
	    if (EVXA::OK == pTester->progCtrl()->unload(EVXA::NO_WAIT))
	    {
		return HCACK_DEFERRED_RUN;
	    }
	    else
		writeToCgemLog("DoSTOP calling unload failed\n");
        }
    }

    // Failed
    OnSTOP_Done(false);
    return HCACK_OTHER;
}

/*
unsigned char cgemCommandProcessor::start_STOP()
{
    CcgemInterface* IEvxa = CcgemInterface::GetInstancePtr();
    if(IEvxa == NULL)
        return HCACK_OTHER;

    evxaTester::CevxaTester* pTester = IEvxa->GetTesterClass();
    if(NULL == pTester)
        return HCACK_OTHER;

    if(EVXA::OK != pTester->progCtrl()->unload(EVXA::NO_WAIT))
    {
        OnStop_Done(false);
        return HCACK_OTHER;
    }

    return HCACK_DEFERRED_RUN;
}
*/

void cgemCommandProcessor::EvtStopping()
{
    if(m_bLockS2F41)
    {
        // It might be not safe to play with nvm if the tester is going to restart (and  kill CGEM)
        return;
    }

    m_bNowLoading = false;

    if(STOPPING == m_pPS->getCurProcessState()
       ||  m_pPS->canSwitchTo(STOPPING))
    {
        /*
        if(READY == m_pPS->getCurProcessState())
        {
            logOpStatus(g_szSTOP_BEGIN);
	m_UnloadBegin = true;    
            m_bStoppingFromSettingUp = false;
        }
        else if(SETTING_UP == m_pPS->getCurProcessState())
        {
            logOpStatus(g_szABORTLOAD_BEGIN);
	 m_AbortLoadBegin = true;
            m_bStoppingFromSettingUp = true;
        }
        */

        // Do not switch to STOPPING if called from XTRF
        if(STOPPING != m_pPS->getCurProcessState()   &&   !m_PPUpdateBegin)
            switchPS(STOPPING);
    }
}


void cgemCommandProcessor::OnSTOP_Done(bool bSuccess)
{
    if(m_bLockS2F41)
    {
        // It may be not safe to play with nvm if the tester is going to restart (and  kill CGEM)
        return;
    }

    try
    {
//        if(canContinueSTOP())
//        {

    // Do not change state if called from XTRF. State change on either success or fail case
    // will be done on EvtPP_UPDATE_Done event 
    if (!m_PPUpdateBegin)
    {
	if (true == m_bStoppingFromSettingUp)
	{
	    if (false == m_AbortLoadBegin)
	    {
		logOpStatus(g_szABORTLOAD_BEGIN);
		m_AbortLoadBegin = true;
	    }
	}
	else
	{
	    if (false == m_UnloadBegin) 
	    {
		logOpStatus(g_szSTOP_BEGIN);
		m_UnloadBegin = true;
	    }
	}

            if(bSuccess)
            {
//            logOpStatus(m_bStoppingFromSettingUp  ?   g_szABORTLOAD_END : g_szSTOP_END);
            if(m_bStoppingFromSettingUp)
            {
                logOpStatus(g_szABORTLOAD_END);

                if(m_bPP_SELECT_BEGIN_posted)
                {
                    logOpStatus(g_szPP_SELECT_FAILED);
                    m_bPP_SELECT_BEGIN_posted = false;
                }
            }
            else
            {
                logOpStatus(g_szSTOP_END);
            }
            switchPS(IDLE);

            //after STOP it is possible that we have a set alarm, 
            //so the IDLE is a pass through state to IDLE_WITH_ALARMS
            if(m_pCB->m_pfnIsAnyAlarmSet(m_pCB->m_pvCtx))
            {
                switchPS(IDLE_WITH_ALARMS);
            }

            // Unless unloading from XTRF unblock the robot if it is blocked.
            CcgemInterface* IEvxa = CcgemInterface::GetInstancePtr();
            if(IEvxa != NULL)
            {
                evxaTester::CevxaTester* pTester = IEvxa->GetTesterClass();
                if(pTester != NULL)   
                {
		    std::string blockVal("");
		    pTester->progCtrl()->faprocGet("FaprocBlockRobot", blockVal);
		    if (blockVal.compare("true") == 0) {
			writeToCgemLog("OnSTOP_done calling UnblockRobot()\n");
			pTester->progCtrl()->clearStatus();
			pTester->progCtrl()->UnblockRobot();
		    }
                }
                }
            }
            else
            {
                logOpStatus(m_bStoppingFromSettingUp  ?   g_szABORTLOAD_FAILED : g_szSTOP_FAILED);
                logOpStatus(g_szALARM_FROM_PROCESS);
                //we can not set alarm in the STOPPING state, we need to
                //go to IDLE and then generate an alarm.
                switchPS(IDLE);
                setAlarm("RuntimeError"); // Will switch to IDLE_WITH_ALARMS
            }
    }

	m_bStoppingFromSettingUp = false;

	if (true == m_bStoppingFromSettingUp)
	{
	    m_AbortLoadBegin = false;
	}
	else
	{
	    m_UnloadBegin = false;
	}
    }
    catch (CGEMErr& gErr) 
    {
        m_pCB->m_pfnOnError(m_pCB->m_pvCtx, g_szFROM, gErr.what());
    }

    m_bInLot = false;
}

/*
void* cgemCommandProcessor::thSTOP(void* pvParam)
{
    cgemCommandProcessor* pThis = (cgemCommandProcessor*)pvParam;
    cgemASSERT_r(pThis, NULL);

    pThis->STOP();

    return NULL;
}


void cgemCommandProcessor::STOP()
{
    try
    {
        if(READY == m_pPS->getCurProcessState())
        {
            logOpStatus(g_szSTOP_BEGIN);
	 m_UnloadBegin = true;
        }
//        else
//        {
//            logOpStatus(g_szSTOP_BEGIN2);
//	  m_UnloadBegin = true;
//        }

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
                setAlarm("RuntimeError"); //"StopFail01");
            }
        }
    }
    catch (CGEMErr& gErr) 
    {
        m_pCB->m_pfnOnError(m_pCB->m_pvCtx, g_szFROM, gErr.what());
    }
}
*/

unsigned char cgemCommandProcessor::proc_ABORT_LOAD(const CDataItem& diCommand, 
                                    CDataItem& diRespond)
{
    logOpStart(g_szABORT_LOAD, false);

    if(m_bLockS2F41   ||   (SETTING_UP != m_pPS->getCurProcessState() &&
        PAUSED_SETTING_UP != m_pPS->getCurProcessState()))
    {
        return HCACK_CAN_NOT_PERFORM_NOW;
    }

    unsigned char HCACK = HCACK_OTHER;

    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    if(nParamCount == 0)
    {
        if(m_pCB->m_pfnIsRemote(m_pCB->m_pvCtx))
        {
            //Command has no parameters

            HCACK = onCmd_ABORT_LOAD();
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

//    logOpEnd(g_szABORT_LOAD, HCACK, false);

    return HCACK;
}

unsigned char cgemCommandProcessor::onCmd_ABORT_LOAD()
{
    if(m_bLockS2F41   ||   !m_bNowLoading)
    {
        return HCACK_CAN_NOT_PERFORM_NOW;
    }

    unsigned char ret = HCACK_OTHER;

    if (m_pPS->canSwitchTo(STOPPING)) //ABORTING))
    {
        try
        {
            {
                MutexLock lock(m_mutOp);
                m_bStop = true;
            }

            ret = DoABORT_LOAD();
        }
        catch (SyncErr& sErr) 
        {
            std::string sErrDesc;
            format(sErrDesc, "Error creating thABORT thread: %s",sErr.what());
            m_pCB->m_pfnOnError(m_pCB->m_pvCtx, g_szFROM, sErrDesc.c_str());
        }
    }
    else if (m_pPS->getCurProcessState() == STOPPING) //ABORTING)
    {
        ret = HCACK_REJECT;
    }
    else
    {
        ret = HCACK_CAN_NOT_PERFORM_NOW;
    }

    return ret;
}


unsigned char cgemCommandProcessor::DoABORT_LOAD()
{
    logOpStatus(g_szABORTLOAD_BEGIN);
    m_AbortLoadBegin = true;
    m_bStoppingFromSettingUp = true;

    CcgemInterface* IEvxa = CcgemInterface::GetInstancePtr();
    if(IEvxa != NULL)
    {
        evxaTester::CevxaTester* pTester = IEvxa->GetTesterClass();
        if(pTester != NULL)
        {
	    writeToCgemLog("DoABORT_LOAD calling abortLoad\n");
	    pTester->progCtrl()->clearStatus();
	    if (EVXA::OK == pTester->progCtrl()->abortLoad(EVXA::NO_WAIT))
	    {
		return HCACK_DEFERRED_RUN;
	    }
	    else
	    {
		writeToCgemLog("DoABORT_LOAD calling abortLoad failed\n");
	    }
        }
    }

    OnSTOP_Done(false);
    return HCACK_OTHER;
}


/*
void* cgemCommandProcessor::thABORT(void* pvParam)
{
    cgemCommandProcessor* pThis = (cgemCommandProcessor*)pvParam;
    cgemASSERT_r(pThis, NULL);

    pThis->ABORT();

    return NULL;
}

void cgemCommandProcessor::ABORT()
{
    try
    {
        logOpStatus(g_szABORT_BEGIN);
        m_AbortBegin = true;
        switchPS(STOPPING); //ABORTING);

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
            setAlarm("RuntimeError"); //"AbortFail01");
        }
    }
    catch (CGEMErr& gErr) 
    {
        m_pCB->m_pfnOnError(m_pCB->m_pvCtx, g_szFROM, gErr.what());
    }
}
*/


unsigned char cgemCommandProcessor::proc_PAUSE(const CDataItem& diCommand, 
                                     CDataItem& diRespond)
{
//    if(LOT_TEST != m_pPS->getCurProcessState())
//    {
//        return HCACK_CAN_NOT_PERFORM_NOW;
//    }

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

unsigned char cgemCommandProcessor::onCmd_PAUSE()
{
    if(m_bLockS2F41)
    {
        return HCACK_CAN_NOT_PERFORM_NOW;
    }

    unsigned char ret = HCACK_OTHER;

    // PAUSE host command is allowed only in LOT_TEST state
    // while canSwitchTo() may return true for DIE_TEST as well
    // (as an exception to support SINGLE_START command)
    //if (LOT_TEST == m_pPS->getCurProcessState()) // if(m_pPS->canSwitchTo(PAUSING))

    // When implemented technical intervention feature the requirements were changed. PAUSE command is accepted only from READY state.
    if(m_pPS->canSwitchTo(PAUSING))
    {
        ret = DoPAUSE();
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


unsigned char cgemCommandProcessor::DoPAUSE()
{
    logOpStatus(g_szPAUSE_BEGIN);
    m_PauseBegin = true;

    m_condComplete = false;
    pthread_cond_init(&m_wakeUp, 0);
    pthread_mutex_init(&m_condMutex, 0);
    
    CcgemInterface* IEvxa = CcgemInterface::GetInstancePtr();
    if(IEvxa != NULL)
    {
        evxaTester::CevxaTester* pTester = IEvxa->GetTesterClass();
        if(pTester != NULL)
        {
            pTester->progCtrl()->clearStatus();
            if(pTester->progCtrl()->isTesterPaused()   ||   ALARM_PAUSED == m_pPS->getCurProcessState())
            {
//                if(ALARM_PAUSED == m_pPS->getCurProcessState()   &&   m_pCB->m_pfnIsAnyAlarmSet(m_pCB->m_pvCtx))
                {
                    m_bPauseCmdAsCgemClearAlarm = true;
                }
                DoRESET("PAUSE command reset.");
		        m_condComplete = true;  // allow OnPAUSE_Done to continue.
                OnPAUSE_Done(true);
                //logOpStatus(g_szPAUSE_END);
                //m_PauseBegin = false;
                return HCACK_OK;
            }

	    // lock the block so all this gets done before the evtPause function can continue.
	    // Sometimes the StateNotifiation will occur before switchPS(PAUSING)
	    // Use a conditional variable so DoPAUSE_Done will wait until switchPS(PAUSING) occured.
	    {
		SNCMutexLock mtx(m_condMutex);
		writeToCgemLog("DoPAUSE calling pause\n");
		pTester->progCtrl()->clearStatus();
		if(EVXA::OK == pTester->progCtrl()->pause())
		{
		    switchPS(PAUSING);
		    m_condComplete = true;
		    pthread_cond_signal(&m_wakeUp);
		    return HCACK_DEFERRED_RUN;
		}
		else {
		    writeToCgemLog("DoPAUSE calling pause failed: %s\n",
				   pTester->progCtrl()->getStatusBuffer());
		    m_condComplete = true;
		    pthread_cond_signal(&m_wakeUp);
		}
	    }
        }
    }

    m_condComplete = true; // allow OnPAUSE_Done to continue.
    OnPAUSE_Done(false);

    return HCACK_OTHER;
}


void cgemCommandProcessor::OnPAUSE_Done(bool bNormalEnd)
{
//    if(canContinuePAUSE())
//    {
    if (false == m_PauseBegin)
    {
	logOpStatus(g_szPAUSE_BEGIN);
    }
    
    if (true == m_PauseBegin)
    {
	// lock the block and wait for DoPause to finish
	SNCMutexLock mtx(m_condMutex);
	while (m_condComplete == false) {
	    // Wait for something to happen.
	    pthread_cond_wait(&m_wakeUp, &m_condMutex);
	}
    }	

    if(bNormalEnd)
    {
        if (m_pPS->canSwitchTo(PAUSED))
        {
            logOpStatus(g_szPAUSE_END);
	    m_PauseBegin = false;
            switchPS(PAUSED);
    
            //after PAUSE it is possible that we have an alarm set, 
            //so the PAUSED is a pass through state to ALARM_PAUSED
            //(unless a PAUSE comand was called in ALARM_PAUSED mode as a way to clear alarm, since the tester does not
            //provide operator with the means to clear it for ALL cases. For example if Tech. Int. recipe failed)
            if(m_pCB->m_pfnIsAnyAlarmSet(m_pCB->m_pvCtx))
            {
                if(m_bPauseCmdAsCgemClearAlarm)
                {
                    onAlarmClear("RuntimeError", EVX_ALARM_CLEAR, RUNTIME_ERROR);
                }
                else
                {
                    switchPS(ALARM_PAUSED);
                }
            }

            m_bPauseCmdAsCgemClearAlarm = false;
            return;
        }
    }

    // Switch to PAUSED so that after clearing the alarm it goes to PAUSED state
    // TODO: Check if this is correct.
    switchPS(PAUSED);
    logOpStatus(g_szPAUSE_FAILED);
    logOpStatus(g_szALARM_PAUSED);
    setAlarm("RuntimeError");
    m_PauseBegin = false;
    m_bPauseCmdAsCgemClearAlarm = false;  
}


unsigned char cgemCommandProcessor::proc_RESUME(const CDataItem& diCommand, 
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

unsigned char cgemCommandProcessor::onCmd_RESUME()
{
    if(m_bLockS2F41)
    {
        return HCACK_CAN_NOT_PERFORM_NOW;
    }

    unsigned char ret = HCACK_OTHER;

    //// Perform additional test exept m_pPS->canSwitchTo(LOT_TEST)
    //// to reduce the cases for RESUME, because subset is necessary

    // For technical intervention feature it has been changed. RESUME always returns to READY state

    if (PAUSED == m_pPS->getCurProcessState())
    {
        ret = DoRESUME();
    }
    else if (m_pPS->getCurProcessState() == READY)  // LOT_TEST)
    {
        ret = HCACK_REJECT;
    }
    else
    {
        ret = HCACK_CAN_NOT_PERFORM_NOW;
    }

    return ret;
}


unsigned char cgemCommandProcessor::DoRESUME()
{
    logOpStatus(g_szRESUME_BEGIN);
    m_ResumeBegin = true;

    CcgemInterface* IEvxa = CcgemInterface::GetInstancePtr();
    if(IEvxa != NULL)
    {
        evxaTester::CevxaTester* pTester = IEvxa->GetTesterClass();
        if(pTester != NULL)
        {
            // Jim's suggestion
            pTester->progCtrl()->clearStatus();
            if(!pTester->progCtrl()->isTesterPaused())
            {
                // This is done in OnRESUME_Done(); 
                // Since current state is PAUSED the result is going to be the same
                // Changed the following statements with OnRESUME_Done() to keep the code solid (aararaty)
                //logOpStatus(g_szRESUME_END);
                //switchPS(LOT_TEST);
                OnRESUME_Done(true);

                return HCACK_OK;
            }

    	    writeToCgemLog("DoRESUME calling resume\n");
    	    pTester->progCtrl()->clearStatus();
    	    if(EVXA::OK == pTester->progCtrl()->resume())
            {
                return HCACK_DEFERRED_RUN;
            }
    	    else
            {
                writeToCgemLog("DoRESUME calling resume failed: %s\n",
                               pTester->progCtrl()->getStatusBuffer());
	    }
        }
    }

    OnRESUME_Done(false);
    return HCACK_OTHER;
}


void cgemCommandProcessor::OnRESUME_Done(bool bNormalEnd)
{
//    if(canContinueRESUME())
//    {
        if (false == m_ResumeBegin)
	{
	    logOpStatus(g_szRESUME_BEGIN);
	    m_ResumeBegin = true;
	}

        if(bNormalEnd)
        {
            // For Technical Intervention returns to READY or LOT_TEST if currently in lot
            eTSEMState nextState = READY;

            if(m_bInLot  &&  isTIsupprted())
                nextState = LOT_TEST;

            if(PAUSED == m_pPS->getCurProcessState()) // m_pPS->canSwitchTo(nextState))
            {
                // RESUME command has no parameters. Switch to the CHECKING state 
                // as a pass trhough the next state
                switchPS(CHECKING);
                logOpStatus(g_szRESUME_END);
		m_ResumeBegin = false;

                switchPS(nextState);
                if(m_pCB->m_pfnIsAnyAlarmSet(m_pCB->m_pvCtx))
                {
                    switchPS(ALARM_PAUSED);
                }

                return;
            }
        }

        logOpStatus(g_szRESUME_FAILED);
        logOpStatus(g_szALARM_FROM_PROCESS);
        setAlarm("RuntimeError"); //"ResumeFail01");
	m_ResumeBegin = false;
//    }
}

/*
void* cgemCommandProcessor::thRESUME(void* pvParam)
{
    cgemCommandProcessor* pThis = (cgemCommandProcessor*)pvParam;
    cgemASSERT_r(pThis, NULL);

    pThis->RESUME();

    return NULL;
}

void cgemCommandProcessor::RESUME()
{
    try
    {
        logOpStatus(g_szRESUME_BEGIN);
        m_ResumeBegin = true;
        switchPS(LOT_TEST);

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
//                else if(st == EXECUTING)  // TSEM122
//                {
//                    switchPS(READY);
//                    switchPS(EXECUTING);
//                }
                else if(st == DIE_TEST   ||   st == LOT_TEST)
                {
                    switchPS(READY);
                    switchPS(st);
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
                setAlarm("RuntimeError"); //"ResumeFail01");
            }
        }
    }
    catch (CGEMErr& gErr) 
    {
        m_pCB->m_pfnOnError(m_pCB->m_pvCtx, g_szFROM, gErr.what());
    }
}
*/

unsigned char cgemCommandProcessor::proc_RESET(const CDataItem& diCommand, 
                                               CDataItem& diRespond)
{
    logOpStart(g_szRESET_BEGIN, false);

    unsigned char HCACK = HCACK_OTHER;

    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    if(nParamCount == 0)
    {
        if(m_pCB->m_pfnIsRemote(m_pCB->m_pvCtx))
        {
            //Command has no parameters
            m_bOperatorResetFlag = false;

            HCACK = onCmd_RESET("Gem Reset");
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

    logOpEnd(g_szRESET, HCACK, false);

    return HCACK;
}

unsigned char cgemCommandProcessor::onCmd_RESET(const char* szReason)
{
    if(m_bLockS2F41)
    {
        return HCACK_CAN_NOT_PERFORM_NOW;
    }

    unsigned char ret = HCACK_OTHER;

    if (m_pPS->canSwitchTo(RESETTING))
    {
        ret = DoRESET(szReason);
    }
    else if (m_pPS->getCurProcessState() == RESETTING)
    {
        m_bOperatorResetFlag = true;
        ret = HCACK_REJECT;
    }
    else
    {
        m_bOperatorResetFlag = true;
        ret = HCACK_CAN_NOT_PERFORM_NOW;
    }

    return ret;
}


unsigned char cgemCommandProcessor::DoRESET(const char* szReason)
{
    // If reset is initiated not by RESET host remote command then the host is going to get OPERATOR_RESET_BEGIN event
    // So, we don't need to fake RESET_BEGIN event
    logOpStatus(g_szRESET_BEGIN);

    CcgemInterface* IEvxa = CcgemInterface::GetInstancePtr();
    if(IEvxa != NULL)
    {
        evxaTester::CevxaTester* pTester = IEvxa->GetTesterClass();
    	if(pTester != NULL)
        {
    	    writeToCgemLog("DoRESET calling reset\n");
    	    pTester->progCtrl()->clearStatus();
    	    if(EVXA::OK == pTester->progCtrl()->reset(szReason))
    	    {
                switchPS(RESETTING);
                CheckAlarmClearCondition(4);
                return HCACK_DEFERRED_RUN;
    	    }
    	    else
            {
                writeToCgemLog("DoRESET calling reset failed: %s\n", pTester->progCtrl()->getStatusBuffer() );
            }
        }
    }

    OnRESET_Done(false);
    return HCACK_OTHER;
}

void cgemCommandProcessor::EvtRESET()
{
    if(m_bLockS2F41)
    {
        // It may be not safe to play with nvm if the tester is going to restart (and  kill CGEM)
        return;
    }

    if(!m_pCB->m_pfnIsRemote(m_pCB->m_pvCtx)   ||   m_bOperatorResetFlag)
    {
        // Send CE for transition 18 - "The operator performs a reset of the tester for curent run"
        // However it was noticed, that if operator resets we grt EVX_PROGRAM_RESET_DONE
        // but no EVX_PROGRAM_RESET. So, duplicate it on OnRESET_Done too.
        logOpStatus(g_szOPERATOR_RESET_BEGIN);
        m_bOperatorResetFlag = true;
    }

    // EVX_PROGRAM_RESET may or may not be combined with RESET remote command call. So, duplicate switching to RESETTING state
    if(RESETTING != m_pPS->getCurProcessState()   &&   m_pPS->canSwitchTo(RESETTING))
    {
        switchPS(RESETTING);
    }


    // Moved to onCmd_RESET by Jim's suggestion
}


void cgemCommandProcessor::OnRESET_Done(bool bNormalEnd)
{
    if(m_bLockS2F41)
    {
        // It may be not safe to play with nvm if the tester is going to restart (and  kill CGEM)
        return;
    }

    eTSEMState newState = (m_bInLot   ?   LOT_TEST  :  PAUSED);

    if(m_pPS->canSwitchTo(newState))
    {
        switchPS(newState);
    }

    if(bNormalEnd)
    {
//        if(m_bOperatorResetFlag)
//        {
//            logOpStatus(g_szOPERATOR_RESET_BEGIN); 
//        }
        logOpStatus(g_szRESET_END);
    }
    else
    {
        // There is no transaction in HIS defined for RESET failing... 
        // However don't know how correct is to switch to ALARM_PAUSED without setting any alarm. (aararaty)
        // TODO: Find out about this logic
        switchPS(ALARM_PAUSED);
       logOpStatus(g_szRESET_FAILED);
    }

    if(m_pCB->m_pfnIsAnyAlarmSet(m_pCB->m_pvCtx))
    {
        switchPS(ALARM_PAUSED);
    }

    m_bOperatorResetFlag = true;
}


unsigned char cgemCommandProcessor::proc_RESTART_TESTER(const CDataItem& diCommand, 
                                                        CDataItem& diRespond)
{
    unsigned char HCACK = HCACK_OTHER;

    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    if(nParamCount == 0)
    {
        if(m_pCB->m_pfnIsRemote(m_pCB->m_pvCtx))
        {
            //Command has no parameters
            HCACK = onCmd_RESTART_TESTER();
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

    logOpEnd(g_szRESTART_TESTER, HCACK, false);

    return HCACK;
}

unsigned char cgemCommandProcessor::onCmd_RESTART_TESTER()
{
    if(m_bLockS2F41)
    {
        return HCACK_CAN_NOT_PERFORM_NOW;
    }

    if(PrepareRESTART_TESTER())
    {
        CcgemInterface* IEvxa = CcgemInterface::GetInstancePtr();
        if(IEvxa != NULL)
        {
            evxaTester::CevxaTester* pTester = IEvxa->GetTesterClass();
            if(pTester != NULL)
            {
                cgemEvxaEvent* pEvent = new cgemEvxaEvent(cgemEvxaEvent::EVT_RESTART_TESTER, "");
                cgemEvxaEventCollector::GetInstancePtr()->Push(pEvent);
        
                return HCACK_DEFERRED_RUN;
            }
        }

        OnRESTART_TESTER_Done(false);

        return HCACK_OTHER;
    }

    return HCACK_REJECT;
}


bool cgemCommandProcessor::PrepareRESTART_TESTER()
{
    if(INIT == m_pPS->getCurProcessState())
    {
        // Already called
        return false;
    }

    m_bLockS2F41 = true;

    if(m_pPS->canSwitchTo(INIT))
    {
        switchPS(INIT);

        if(!m_RestartTesterBegin)
        {
    logOpStatus(g_szRESTART_TESTER_BEGIN);
            m_RestartTesterBegin = true;
        }

        m_StartExecBegin = false;
        m_StopExecBegin = false;
        m_PPUpdateBegin = false;
        m_UnloadBegin = false;
        m_AbortLoadBegin = false;
        m_AbortBegin = false;
        m_StartLotBegin = false;
        m_EndLotBegin = false;
        m_PauseBegin = false;
        m_ResumeBegin = false;
        m_LocalBegin = false;
        m_bStartLotCmdCalled = false;
        m_bEndLotCmdCalled = false;
        m_bCalledFromPausedState = false;  // works only in combination with 'm_bStartLotCmdCalled = true' or 'm_bEndLotCmdCalled = true'
        m_bCloseSTDFCmdCalled = false;
        m_bOpenSTDFCmdCalled = false;
        m_bInLot = false;
        m_bPP_SELECT_BEGIN_posted = false;
        m_bPP_SELECTfromIDLE = false;
        m_cntLoadingSteps = false;
        m_bNowLoading = false;
        m_bhintResetReceived = false;
        m_bhintResettingReceived = false;
        m_bhintResetSuccessfullySent = false;
        m_bhintProgRunDoneReceived = false;
        m_bOperatorResetFlag = false;
        m_bStoppingFromSettingUp = false;
        m_condComplete = false;
        m_bSTART_POLLING_posted = false;
        m_bSTOP_POLLING_posted = false;
        m_currRoboPollingState = RS_STOPPED;
    }

    return true;
}

void cgemCommandProcessor::DoRESTART_TESTER(bool bCallTester)
{
    if(PrepareRESTART_TESTER())
    {
        if(bCallTester)
        {
            CcgemInterface* IEvxa = CcgemInterface::GetInstancePtr();
            if(IEvxa != NULL)
            {
                evxaTester::CevxaTester* pTester = IEvxa->GetTesterClass();

                writeToCgemLog("DoRESTART_TESTER calling restartTester\n");
                fprintf(stdout, "DoRESTART_TESTER calling restartTester("")\n");
                if(pTester != NULL)
                {
                    if(EVXA::OK == pTester->evxaTester()->restartTester(""))
                    {
                        return;  // Sucess!!!
                    }

                    writeToCgemLog("DoRESTART_TESTER calling restartTester failed: %s\n",
                                   pTester->evxaTester()->getStatusBuffer());
                }
            }

            OnRESTART_TESTER_Done(false);
        }
//        else
//        {
//            if(!m_RestartTesterBegin)
//            {
//                logOpStatus(g_szRESTART_TESTER_BEGIN);   // Done in PrepareRESTART_TESTER
//                m_RestartTesterBegin = true;
//            }
//        }
    }
}

void cgemCommandProcessor::OnRESTART_TESTER_Done(bool bSuccess)
{
    if(bSuccess)
    {
        if (m_pPS->canSwitchTo(IDLE))
        {
            logOpStatus(g_szRESTART_TESTER_END);
            switchPS(IDLE);

            if(m_pCB->m_pfnIsAnyAlarmSet(m_pCB->m_pvCtx))
            {
                // Clear all alarms in case of (successful!) restart tester
                onAlarmClear("RuntimeError", EVX_ALARM_CLEAR, RUNTIME_ERROR);
                //switchPS(IDLE_WITH_ALARMS);
            }
        }
    }
    else
    {
        logOpStatus(g_szRESTART_TESTER_FAILED);
        //logOpStatus(g_szALARM_FROM_PROCESS);
        switchPS(INIT);
        setAlarm("RuntimeError");
    }

    m_bLockS2F41 = false;
    m_RestartTesterBegin = false;
}

unsigned char cgemCommandProcessor::proc_SHUT_DOWN(const CDataItem& diCommand,
                                                   CDataItem& diRespond)
{
    unsigned char ret = HCACK_OTHER;

    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    if(nParamCount == 0)
    {
        if(m_pCB->m_pfnIsRemote(m_pCB->m_pvCtx))
        {
            //Command has no parameters
            ret = onCmd_SHUT_DOWN();
        }
        else
        {
            ret = HCACK_CAN_NOT_PERFORM_NOW;
        }
    }
    else
    {
        //this command should have no parameters, however
        //in order to be SEMI E5 compliant, we need to perform 
        //the following check and tell the host that all parameters are
        //unknown(do not exist).
        composeRCWrongParams(diCommand, diRespond, nParamCount);
        ret = HCACK_WRONG_PARAM;
    }

    return ret;
}


unsigned char cgemCommandProcessor::onCmd_SHUT_DOWN()
{
    if(m_bLockS2F41)
    {
        return HCACK_CAN_NOT_PERFORM_NOW;
    }

    logOpStatus(g_szSHUTDOWN_BEGIN);

    CcgemInterface* IEvxa = CcgemInterface::GetInstancePtr();
    if(IEvxa != NULL)
    {
        evxaTester::CevxaTester* pTester = IEvxa->GetTesterClass();
        if(pTester != NULL)
        {
            m_bLockS2F41 = true;

            // Simulate 'complete' event (148495)
            logOpStatus(g_szSHUTDOWN_END);

            //cgemASSERT(cgemEvxaEventCollector::GetInstancePtr());
            cgemEvxaEvent* pEvent = new cgemEvxaEvent(cgemEvxaEvent::EVT_SHUTDOWN, "");
            cgemEvxaEventCollector::GetInstancePtr()->Push(pEvent);
    
            return HCACK_DEFERRED_RUN;
        }
    }

    logOpStatus(g_szSHUTDOWN_FAILED);
    logOpStatus(g_szALARM_FROM_PROCESS);
    setAlarm("RuntimeError"); // Is this correct ??? (IDLE_WITH_ALARMS will be set by setAlarm())
    return HCACK_OTHER;
}


void cgemCommandProcessor::DoSHUT_DOWN()
{
    CcgemInterface* IEvxa = CcgemInterface::GetInstancePtr();
    if(IEvxa != NULL)
    {
        evxaTester::CevxaTester* pTester = IEvxa->GetTesterClass();

    	writeToCgemLog("DoSHUT_DOWN calling restartTester -k\n");
    	if(pTester != NULL   &&   EVXA::OK != pTester->evxaTester()->restartTester("-k"))
        {
            writeToCgemLog("DoSHUT_DOWN calling restartTester failed: %s\n",
			   pTester->evxaTester()->getStatusBuffer());
            logOpStatus(g_szSHUTDOWN_FAILED);
            logOpStatus(g_szALARM_FROM_PROCESS);
            setAlarm("RuntimeError"); // Is this correct ??? (IDLE_WITH_ALARMS will be set by setAlarm())

            m_bLockS2F41 = false;
        }
    }
}


unsigned char cgemCommandProcessor::proc_LOCAL(const CDataItem& diCommand,
                                                   CDataItem& diRespond)
{
    unsigned char ret = HCACK_OTHER;

    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    if(nParamCount == 0)
    {
        if(m_pCB->m_pfnIsRemote(m_pCB->m_pvCtx))
        {
            //Command has no parameters
            ret = onCmd_LOCAL();
        }
        else
        {
            ret = HCACK_CAN_NOT_PERFORM_NOW;
        }
    }
    else
    {
        //this command should have no parameters, however
        //in order to be SEMI E5 compliant, we need to perform 
        //the following check and tell the host that all parameters are
        //unknown(do not exist).
        composeRCWrongParams(diCommand, diRespond, nParamCount);
        ret = HCACK_WRONG_PARAM;
    }

    return ret;
}


unsigned char cgemCommandProcessor::onCmd_LOCAL()
{
    if(m_bLockS2F41)
    {
        return HCACK_CAN_NOT_PERFORM_NOW;
    }

    if(!m_pCB->m_pfnIsRemote(m_pCB->m_pvCtx))
    {
        return HCACK_REJECT;
    }

    return DoLOCAL();
}


unsigned char cgemCommandProcessor::DoLOCAL()
{
    logOpStatus(g_szLOCAL_BEGIN);
    m_LocalBegin = true;

    if(setControlState(EVX_onlineLocal))
    {
        OnLOCAL_Done(true);
        return HCACK_OK;
    }

    OnLOCAL_Done(false);

    return HCACK_OTHER;
}


void cgemCommandProcessor::OnLOCAL_Done(bool bNormalEnd)
{
    if (false == m_LocalBegin)
    {
	logOpStatus(g_szLOCAL_BEGIN);
	m_LocalBegin = true;
    }
    if(bNormalEnd)
    {
        logOpStatus(g_szLOCAL_END);
    }
    else
    {
        logOpStatus(g_szLOCAL_FAILED);
        logOpStatus(g_szALARM_FROM_PROCESS);
        setAlarm("RuntimeError");
    }
    m_LocalBegin = false;
}


// Excluded when implementing technichal intervention
/*
unsigned char cgemCommandProcessor::proc_SINGLE_START(const CDataItem& diCommand, 
                                                      CDataItem& diRespond)
{
    unsigned char HCACK = HCACK_OTHER;
    
    std::string sPARAM;
    std::string sFLOW;
    std::string sSITES;

    std::list<CDataItem> lstWrongParams;

    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    for (int i = 0; i < nParamCount; ++i)
    {
        std::string sCPNAME;
        processCP(diCommand, sCPNAME);

        if(sCPNAME == "FLOW")
        {
            if(diCommand.GetNextDataType() == SEMI_A)
            {
                readSEMI_A(diCommand, sFLOW);
            }
            else
            {
                //type is incorrect
                addToRCWrongParamsList(sCPNAME, 3, lstWrongParams);
                diCommand.skipDataItem();
            }
        }
        else if(sCPNAME == "SITES")
        {
            if(diCommand.GetNextDataType() == SEMI_A)
            {
                readSEMI_A(diCommand, sSITES);
            }
            else
            {
                //type is incorrect
                addToRCWrongParamsList(sCPNAME, 3, lstWrongParams);
                diCommand.skipDataItem();
            }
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
            HCACK = onCmd_SINGLE_START(sFLOW.c_str(), sSITES.c_str());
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

    logOpEnd(g_szSINGLE_START, HCACK, false);

    return HCACK;
}


unsigned char cgemCommandProcessor::onCmd_SINGLE_START(const char* pszFLOW, const char* pszSITES)
{
    if(m_bLockS2F41)
    {
        return HCACK_CAN_NOT_PERFORM_NOW;
    }

    unsigned char ret = HCACK_OTHER;

    if (LOT_TEST == m_pPS->getCurProcessState())
    {
        ret = DoSINGLE_START(pszFLOW, pszSITES);
    }
//    else if(m_pPS->getCurProcessState() == DIE_TEST)  // GWGEM
//    {
//        ret = HCACK_REJECT;
//    }
    else
    {
        ret = HCACK_CAN_NOT_PERFORM_NOW;
    }

    return ret;
}


unsigned char cgemCommandProcessor::DoSINGLE_START(const char* pszFLOW, const char* pszSITES)
{
    logOpStatus(g_szSINGLE_START_BEGIN);

    switchPS(DIE_TEST);

    m_bSingleStartInProgress = true;

    CcgemInterface* IEvxa = CcgemInterface::GetInstancePtr();

    if(IEvxa != NULL)
    {
        evxaTester::CevxaTester* pTester = IEvxa->GetTesterClass();
        if(pTester != NULL)
        {
            ProgramControl* pProgCtrl = pTester->progCtrl();
        
            if(pProgCtrl != NULL)
            {
                if(pszFLOW  &&  *pszFLOW)
                {
                    evo_flow_entry_point l_evoFlow;
            
                    if(!IEvxa->getFlow(pszFLOW, l_evoFlow))
                    {
                        OnSINGLE_START_Done(false);
                        return HCACK_OTHER;
                    }
                    else
                    {
			writeToCgemLog("DoSINGLE_START calling executeTestFlow\n");
			pTester->progCtrl()->clearStatus();
			if(EVXA::OK != pProgCtrl->executeTestFlow(l_evoFlow, EVXA::NO_WAIT))
			{
			    writeToCgemLog("DoSINGLE_START calling executeTestFlow failed: %s\n",
					   pProgCtrl->getStatusBuffer());
			    OnSINGLE_START_Done(false);
			    return HCACK_OTHER;
			}
		    }
                }
                else
                {
		    writeToCgemLog("DoSINGLE_START calling start\n");
		    pTester->progCtrl()->clearStatus();
                    if(EVXA::OK != pProgCtrl->start(EVXA::NO_WAIT))
                    {
			writeToCgemLog("DoSINGLE_START calling start failed: %s\n",
				       pProgCtrl->getStatusBuffer());
                        OnSINGLE_START_Done(false);
                        return HCACK_OTHER;
                    }
                }

                return HCACK_DEFERRED_RUN;
            }
        }
    }

    OnSINGLE_START_Done(false);
    return HCACK_OTHER;
}

void cgemCommandProcessor::OnSINGLE_START_Done(bool bSuccess)
{
    if(m_bLockS2F41)
    {
        // It may be not safe to play with nvm if the tester is going to restart (and  kill CGEM)
        return;
    }

    try
    {
        m_pCFG->m_bSINGLE_START_SUCCESS = bSuccess;
        m_bSingleStartInProgress = false;

        if(bSuccess)
        {
            //TODO:  Find out if we want to set any variable concerned SINGLE_START...

            //m_pCB->m_pfnSetVarValue(m_pCB->m_pvCtx, 
            //    "TsemProcessProgramID", pszPPID, iLen);

            logOpStatus(g_szSINGLE_START_END);

            // TODO: CHECK THIS!!!!!!
            switchPS(LOT_TEST);
        }
        else
        {
            logOpStatus(g_szSINGLE_START_FAILED);
            logOpStatus(g_szALARM_FROM_PROCESS);

            // TODO: Check this carefully for SINGLE_START
            // switchPS(PAUSED);
            setAlarm("RuntimeError");
        }
    }
    catch (CGEMErr& gErr) 
    {
        m_pCB->m_pfnOnError(m_pCB->m_pvCtx, g_szFROM, gErr.what());
    }
}
*/


unsigned char cgemCommandProcessor::proc_CLOSE_STDF(const CDataItem& diCommand, 
                                                 CDataItem& diRespond)
{
    logOpStart("CLOSE_STDF", false);

    unsigned char HCACK = HCACK_OTHER;
    m_bEndLotCmdCalled = true;
    m_bCalledFromPausedState = (PAUSED == m_pPS->getCurProcessState());

    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    if(nParamCount == 0)
    {
        if(m_pCB->m_pfnIsRemote(m_pCB->m_pvCtx))
        {
            //Command has no parameters
            m_bCloseSTDFCmdCalled = true;
            HCACK = onCmd_LOT_END();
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

    logOpEnd(g_szEND_LOT, HCACK, false);

    return HCACK;
}


unsigned char cgemCommandProcessor::proc_END_LOT(const CDataItem& diCommand, 
                                                 CDataItem& diRespond)
{
    m_bCloseSTDFCmdCalled = false;
    logOpStart(g_szEND_LOT, false);

    unsigned char HCACK = HCACK_OTHER;
    m_bEndLotCmdCalled = true;
    m_bCalledFromPausedState = (PAUSED == m_pPS->getCurProcessState());

    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    if(nParamCount == 0)
    {
        if(m_pCB->m_pfnIsRemote(m_pCB->m_pvCtx))
        {
            //Command has no parameters
            HCACK = onCmd_LOT_END();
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

    logOpEnd(g_szEND_LOT, HCACK, false);

    return HCACK;
}


unsigned char cgemCommandProcessor::onCmd_LOT_END()
{
    if(m_bLockS2F41)
    {
        m_bEndLotCmdCalled = false;
        m_bCloseSTDFCmdCalled = false;

        return HCACK_CAN_NOT_PERFORM_NOW;
    }

    unsigned char ret = HCACK_OTHER;

//    if (m_pPS->canSwitchTo(READY))
#if _ALLOW_END_LOT_ON_PAUSE
    if(LOT_TEST == m_pPS->getCurProcessState()
       ||  ( PAUSED == m_pPS->getCurProcessState()   &&   isTIsupprted()) )
#else
    if(LOT_TEST == m_pPS->getCurProcessState())
#endif
    {
        ret = DoLOT_END();
    }
    else if (STOPPING == m_pPS->getCurProcessState())
    {
        ret = HCACK_REJECT;
        m_bEndLotCmdCalled = false;
        m_bCloseSTDFCmdCalled = false;
    }
    else
    {
        ret = HCACK_CAN_NOT_PERFORM_NOW;
        m_bEndLotCmdCalled = false;
        m_bCloseSTDFCmdCalled = false;
    }

    return ret;
}


unsigned char cgemCommandProcessor::DoLOT_END()
{
    if (m_bEndLotCmdCalled   ||   m_bCloseSTDFCmdCalled)
    {
        logOpStatus(m_bCloseSTDFCmdCalled  ?   g_szPP_CLOSESTDF_BEGIN  :  g_szEND_LOT_BEGIN);
    }
    m_EndLotBegin = true;

    CcgemInterface* IEvxa = CcgemInterface::GetInstancePtr();
    if(IEvxa != NULL)
    {
	    evxaTester::CevxaTester* pTester = IEvxa->GetTesterClass();
        if(pTester != NULL)
        {
            writeToCgemLog("DoLOT_END calling setEndOfLot\n");
            pTester->progCtrl()->clearStatus();

            if (m_bCalledFromPausedState  &&  m_pPS->canSwitchTo(PAUSED_SETTING_UP))
            {
                m_pPS->switchTo(PAUSED_SETTING_UP);
            }

            if(EVXA::OK == pTester->progCtrl()->setEndOfLot(TRUE))
            {
                if(EVXA::OK == pTester->progCtrl()->setLotInformation(EVX_LotNextSerial, "1"))
                {
                    return HCACK_DEFERRED_RUN;
                }
                else 
                {
                    writeToCgemLog("DoLOT_END calling seLotInformation NextSerial failed: %s\n",
                       pTester->progCtrl()->getStatusBuffer() );		    
                }
            }
            else
            {
                writeToCgemLog("DoLOT_END calling setEndOfLot failed: %s\n",
                       pTester->progCtrl()->getStatusBuffer() );
            }
        }
    }

    OnLOT_END_Done(false);
    m_bCloseSTDFCmdCalled = false;

    return HCACK_OTHER;
}


void cgemCommandProcessor::OnLOT_END_Done(bool bNormalEnd)
{
    if (bNormalEnd)  
    {
        m_bInLot = false;

        if (m_bEndLotCmdCalled   ||   m_bCloseSTDFCmdCalled)
        {
            if(m_bCalledFromPausedState)
            {
                // If called from PAUSED state should return to PAUSED state
                if(PAUSED == m_pPS->getCurProcessState())
                {
                    m_bCloseSTDFCmdCalled = false;
                    m_bEndLotCmdCalled = false;
                    return;
                }
                
                if(!m_pPS->canSwitchTo(PAUSED)  &&  !m_pPS->canSwitchTo(PAUSING))
                {
                    m_bCloseSTDFCmdCalled = false;
                    m_bEndLotCmdCalled = false;
                    return;
                }
            }
            else
            {
                // If called from LOT_TEST state should return to READY state
                if(READY == m_pPS->getCurProcessState())
                {
                    m_bCloseSTDFCmdCalled = false;
                    m_bEndLotCmdCalled = false;
                    return;
                }
                
                if(!m_pPS->canSwitchTo(READY))
                {
                    m_bCloseSTDFCmdCalled = false;
                    m_bEndLotCmdCalled = false;
                    return;
                }
            }
        }
    }

    m_pendingExec = PENDING_NONE;
    m_sLotID.clear();

    if(!m_EndLotBegin)
    {
        if(m_bEndLotCmdCalled)
        {
            logOpStatus(g_szEND_LOT_BEGIN);
        }
        else if(m_bCloseSTDFCmdCalled)
        {
            logOpStatus(g_szPP_CLOSESTDF_END);
        }
    	m_EndLotBegin = true;
    }

    if(bNormalEnd)
        {
            logOpStatus("LOT-END");

        if (m_bEndLotCmdCalled   ||   m_bCloseSTDFCmdCalled)
        {
            if(m_bCalledFromPausedState)
            {
                if(!m_pPS->canSwitchTo(PAUSED))
                {
                    if(m_pPS->canSwitchTo(PAUSING))
			switchPS(PAUSING);
                    else
                    {
                        m_bEndLotCmdCalled = false;
                    }
                }

                if(m_pPS->canSwitchTo(PAUSED))
                {
                    logOpStatus(m_bCloseSTDFCmdCalled  ?   g_szPP_CLOSESTDF_END  :  g_szEND_LOT_END);
                    switchPS(PAUSED);

                    m_EndLotBegin = false;
                    m_bEndLotCmdCalled = false;
                    m_bCloseSTDFCmdCalled = false;
                    m_bCalledFromPausedState = false;
                    
                    return;
                }
            }
            else
            {
                if(m_pPS->canSwitchTo(READY))
                {
                    logOpStatus(m_bCloseSTDFCmdCalled  ?   g_szPP_CLOSESTDF_END  :  g_szEND_LOT_END);
                    switchPS(READY);
                        
                    m_EndLotBegin = false;
                    m_bEndLotCmdCalled = false;
                    m_bCloseSTDFCmdCalled = false;
                    
                    return;
                }
            }
        }
    }

    if(m_bEndLotCmdCalled   ||   m_bCloseSTDFCmdCalled)
    {
        logOpStatus(m_bCloseSTDFCmdCalled  ?   g_szPP_CLOSESTDF_FAILED  :  g_szEND_LOT_FAILED);

        // Generate an alarm from here only if lot end has been directly initiated from host with END_LOT remote command.
        // If lot change has been initiated from elsewhere (local/on-line mode, or from a recipe) then we expect an alarm 
        // be generated from that "elsewhere" and not generate it from here.
        logOpStatus(g_szALARM_FROM_PROCESS);
        setAlarm("RuntimeError"); //"StartFail02");
    }
    m_EndLotBegin = false;
    m_bEndLotCmdCalled = false;
    m_bCloseSTDFCmdCalled = false;
    m_bCalledFromPausedState = false;
}

/*
unsigned char cgemCommandProcessor::proc_DEFINE_DATALOG_PLAN(const CDataItem& diCommand,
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

unsigned char cgemCommandProcessor::onCmd_DEFINE_DATALOG_PLAN(const TSEMDLPlan& dlPlan)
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
*/

unsigned char cgemCommandProcessor::proc_START(const CDataItem& diCommand, 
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

      // ST "standard" takes only a single parameter with no value - "START"
      #if 0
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
     #endif

        if(!(sCPNAME == "START"))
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

unsigned char cgemCommandProcessor::onCmd_START(const TSEMDLPlan& dlPlan, 
                                      const std::list<SECS_U4>& lstSites)
{
    if(m_bLockS2F41)
    {
        return HCACK_CAN_NOT_PERFORM_NOW;
    }

    unsigned char ret = HCACK_OTHER;

    if (m_pPS->getCurProcessState() == PAUSED) // READY)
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

            ret = DoSTART();
        }
        catch (SyncErr& sErr) 
        {
            std::string sErrDesc;
            format(sErrDesc, "Error creating thSTART thread: %s", sErr.what());
            m_pCB->m_pfnOnError(m_pCB->m_pvCtx, g_szFROM, sErrDesc.c_str());
        }
    }
//    else if(m_pPS->getCurProcessState() == EXECUTING)  // TSEM122
//    {
//        ret = HCACK_REJECT;
//    }
    else if(m_pPS->getCurProcessState() == DIE_TEST)  // GWGEM
    {
        ret = HCACK_REJECT;
    }
    else
    {
        ret = HCACK_CAN_NOT_PERFORM_NOW;
    }

    return ret;
}


unsigned char cgemCommandProcessor::DoSTART()
{
    logOpStatus(g_szSTART_BEGIN);

    m_bhintResetReceived = false;
    m_bhintResettingReceived = false;
    m_bhintResetSuccessfullySent = false;
    m_bhintProgRunDoneReceived = false;

    CcgemInterface* IEvxa = CcgemInterface::GetInstancePtr();
    if(IEvxa != NULL)
    {
        evxaTester::CevxaTester* pTester = IEvxa->GetTesterClass();
        if(pTester != NULL)
        {
            m_pendingExec = PENDING_DIE_TEST;
            writeToCgemLog("DoStart calling start\n");
    	    pTester->progCtrl()->clearStatus();
            if(EVXA::OK == pTester->progCtrl()->start(EVXA::NO_WAIT))
            {
                return HCACK_DEFERRED_RUN;
            }
    	    else
    		writeToCgemLog("DoStart calling start failed: %s\n",
                           pTester->progCtrl()->getStatusBuffer());

        }
    }

    OnSTART_Done(false); //m_sPPID.c_str()); //, lstSites);

    return HCACK_OTHER;
}


void cgemCommandProcessor::OnSTART_Done(bool bResult) //const char* pszPPID)
{
    try
    {	
        if(bResult  &&  m_pPS->canSwitchTo(DIE_TEST))
        {
            //logOpStatus(g_szSTART_END);
            //switchPS(READY);
            switchPS(DIE_TEST);
        }
        else
        {
            logOpStatus(g_szSTART_FAILED);
            logOpStatus(g_szALARM_FROM_PROCESS);
            setAlarm("RuntimeError"); //"StartFail02");
	    // switchPS(ALARM_PAUSED);  //??? Seems to be set during setAlarm() call.
        }
    }
    catch (CGEMErr& gErr) 
    {
        m_pCB->m_pfnOnError(m_pCB->m_pvCtx, g_szFROM, gErr.what());
    }
}


void cgemCommandProcessor::EvtEndOfTest()
{
    if(m_bLockS2F41)
    {
        // It may be not safe to play with nvm if the tester is going to restart (and  kill CGEM)
        return;
    }

    if(PENDING_DIE_TEST == getPendingExec())
    {
        m_pendingExec = PENDING_NONE;
        eTSEMState curState = m_pPS->getCurProcessState();

        if((DIE_TEST == curState) || (ALARM_PAUSED == curState  &&  !m_StartLotBegin))
        {
            OnDieTest_Done(true);
        }
    }

    uutComplete();
}


void cgemCommandProcessor::EvtDieTest_Start()
{
    if(m_bLockS2F41)
    {
        // It might be not safe to play with nvm if the tester is going to restart (and  kill CGEM)
        return;
    }

    if(PENDING_DIE_TEST == getPendingExec())
    {
        OnSTART_Done(true);
//        if(m_pPS->canSwitchTo(DIE_TEST))
//        {
//            logOpStatus(g_szSTART_COMPLETE);
//            //logOpStatus(g_szDIE_TEST_BEGIN);
//            switchPS(DIE_TEST);
//        }
//        else
//        {
//            logOpStatus(g_szSTART_FAILED);
//            setAlarm("RuntimeError");
//        }
    }
//    else if(PENDING_LOT_TEST == getPendingExec()   &&   m_bSingleStartInProgress)
//    {
//        OnSINGLE_START_Done(true);
//    }
}


//void cgemCommandProcessor::OnDieTest_End()
//{
//    m_pendingExec = PENDING_NONE;
//    OnStart_Ready(bNormalEnd);
//    if(DIE_TEST == m_pPS->getCurProcessState())
//    {
//        m_pCFG->m_bSTART_SUCCESS = bNormalEnd;
//        OnSTART_Done(true); //START_after(m_sPPID.c_str());
//    }
//}


unsigned char cgemCommandProcessor::proc_OPEN_STDF(const CDataItem& diCommand, 
                                               CDataItem& diRespond)
{
    logOpStart(g_szOPEN_STDF, false);

    m_bOpenSTDFCmdCalled = true;

    unsigned char HCACK = HCACK_OTHER;

    std::list<CDataItem> lstWrongParams;

    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    m_sStdfFileName.clear();

    for (int i = 0; i < nParamCount; ++i)
    {
        std::string sCPNAME;
        processCP(diCommand, sCPNAME);

        if(sCPNAME == "FILENAME")
        {
            if(i < nParamCount)
            {
                if(diCommand.GetNextDataType() == SEMI_A)
                {
                    readSEMI_A(diCommand, m_sStdfFileName);
                }
                ++i;
            }
        }
        else
        {
            //parameter is unknown
            addToRCWrongParamsList(sCPNAME, 1, lstWrongParams);
            diCommand.skipDataItem(1);
        }
    }

    if(lstWrongParams.empty())
    {
        if(m_pCB->m_pfnIsRemote(m_pCB->m_pvCtx))
        {
            HCACK = onCmd_OPEN_STDF(m_sStdfFileName);
        }
        else
        {
            HCACK = HCACK_CAN_NOT_PERFORM_NOW;
            m_bStartLotCmdCalled = false;
            m_bOpenSTDFCmdCalled = false;
            m_bCalledFromPausedState = false;
        }
    }
    else
    {
        fillRCWrongParamsList(lstWrongParams, diRespond);
        HCACK = HCACK_WRONG_PARAM;
        m_bStartLotCmdCalled = false;
        m_bOpenSTDFCmdCalled = false;
        m_bCalledFromPausedState = false;
    }

    logOpEnd(g_szOPEN_STDF, HCACK, false);

    return HCACK;
}


unsigned char cgemCommandProcessor::onCmd_OPEN_STDF(const std::string& sFileName)
{
    if(m_bLockS2F41)
    {
        m_bOpenSTDFCmdCalled = false;

        return HCACK_CAN_NOT_PERFORM_NOW;
    }

    unsigned char ret = HCACK_OTHER;

    // OPENSTDFTODO: Check correct process state where 
    if (m_pPS->getCurProcessState() == PAUSED)
    {
        ret = DoOPEN_STDF(sFileName);
    }
    else
    {
        m_bOpenSTDFCmdCalled = false;
        ret = HCACK_CAN_NOT_PERFORM_NOW;
    }
    
    return ret;
}


unsigned char cgemCommandProcessor::DoOPEN_STDF(const std::string)
{
    logOpStatus(g_szPP_OPENSTDF_BEGIN);

    evxaTester::CevxaTester* pTester = NULL;
    CcgemInterface* IEvxa = CcgemInterface::GetInstancePtr();
    if(IEvxa != NULL)
    {
        pTester = IEvxa->GetTesterClass();
    
       if(pTester != NULL)
    	{
    	    writeToCgemLog("DoOPEN_STDF calling ????.\n");
    	    pTester->progCtrl()->clearStatus();
            // OPENSTDFTODO: Do necessary actions when decided what.
//     	    if(EVXA::OK == pTester->progCtrl()->..call something???)
//    	    {
//                // choose the correct value to return
// 
//                // If will get the notification about completeion later...
//                return HCACK_DEFERRED_RUN;
// 
// 
//                // or if returned immediately
                m_bOpenSTDFCmdCalled = false;
                logOpStatus(g_szPP_OPENSTDF_END);
 
                // No state switch is expected for this command. Or do we?
                return HCACK_OK;
//    	    }
//    	    else
//                writeToCgemLog("DoOPEN_STDFT calling ???? failed: %s\n",
//                               pTester->progCtrl()->getStatusBuffer());
    	}
    }

    logOpStatus(g_szPP_OPENSTDF_FAILED);
    logOpStatus(g_szALARM_FROM_PROCESS);
    setAlarm("RuntimeError"); //"StartFail02");

    return HCACK_OTHER;
}

// OPENSTDFTODO: Implement in the case of deferred run
// Do not forget to call this function in that case (from proper notification?).
void cgemCommandProcessor::OnOPEN_STDF_Done(bool bSuccess)
{
    if(bSuccess)
    {
        logOpStatus(g_szPP_OPENSTDF_END);
    }
    else
    {
        logOpStatus(g_szPP_OPENSTDF_FAILED);
    }
}


unsigned char cgemCommandProcessor::proc_LOT_START(const CDataItem& diCommand, 
                                               CDataItem& diRespond)
{
    logOpStart(g_szSTART_LOT, false);

    m_bOpenSTDFCmdCalled = false;
    m_bStartLotCmdCalled = true;
    m_bCalledFromPausedState = (PAUSED == m_pPS->getCurProcessState());

    unsigned char HCACK = HCACK_OTHER;

    TSEMDLPlan dlPlan;
    std::list<SECS_U4> lstSites;

    std::list<CDataItem> lstWrongParams;

    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    m_sLotID.clear();

    for (int i = 0; i < nParamCount; ++i)
    {
        std::string sCPNAME;
        processCP(diCommand, sCPNAME);

        if(sCPNAME == "LOTID")
        {
            if(i < nParamCount)
            {
                if(diCommand.GetNextDataType() == SEMI_A)
                {
                    readSEMI_A(diCommand, m_sLotID);
                }
                ++i;
            }
        }
        else
        {
            //parameter is unknown
            addToRCWrongParamsList(sCPNAME, 1, lstWrongParams);
            diCommand.skipDataItem(1);
        }
    }

    if(lstWrongParams.empty())
    {
        if(m_pCB->m_pfnIsRemote(m_pCB->m_pvCtx))
        {
            HCACK = onCmd_LOT_START(dlPlan, lstSites);
        }
        else
        {
            HCACK = HCACK_CAN_NOT_PERFORM_NOW;
            m_bStartLotCmdCalled = false;
            m_bCalledFromPausedState = false;
        }
    }
    else
    {
        fillRCWrongParamsList(lstWrongParams, diRespond);
        HCACK = HCACK_WRONG_PARAM;
        m_bStartLotCmdCalled = false;
        m_bCalledFromPausedState = false;
    }

    logOpEnd(g_szSTART_LOT, HCACK, false);

    return HCACK;
}

unsigned char cgemCommandProcessor::onCmd_LOT_START(const TSEMDLPlan& dlPlan, 
                                      const std::list<SECS_U4>& lstSites)
{
#if _ALLOW_START_LOT_ON_PAUSE
    if(m_bLockS2F41)
#else
    if(m_bLockS2F41  ||  m_bCalledFromPausedState)
#endif
    {
        m_bStartLotCmdCalled = false;
        m_bCalledFromPausedState = false;
        m_bOpenSTDFCmdCalled = false;

        return HCACK_CAN_NOT_PERFORM_NOW;
    }

    unsigned char ret = HCACK_OTHER;

#if _ALLOW_START_LOT_ON_PAUSE
    if(m_bCalledFromPausedState)
    {
        ret = DoLOT_START(dlPlan, lstSites);
    }
    else 
#endif
    if (m_pPS->getCurProcessState() == READY)
    {
        // This command comes in from GEM/SECS, so trigger the lot start in evxa
        // evxa will then notify us of the state to lot start in notifications.
        // It is also possible for Lot Start to come directly from evxa
        // So don't block that conditon with code in here

        if(m_pPS->canSwitchTo(LOT_TEST))
        {
            ret = DoLOT_START(dlPlan, lstSites);
        }
        else
        {
            m_bStartLotCmdCalled = false;
            m_bOpenSTDFCmdCalled = false;
            ret = HCACK_CAN_NOT_PERFORM_NOW;
        }
    }
    else if((m_pPS->getCurProcessState() == LOT_TEST) ||
            (m_pPS->getCurProcessState() == PAUSED) ||
            (m_pPS->getCurProcessState() == PAUSING) ||
            (m_pPS->getCurProcessState() == RESUMING))
    {
        m_bStartLotCmdCalled = false;
        m_bOpenSTDFCmdCalled = false;
        m_bCalledFromPausedState = false;
        ret = HCACK_REJECT;
    }
    
    return ret;
}


unsigned char cgemCommandProcessor::DoLOT_START(const TSEMDLPlan& dlPlan, const std::list<SECS_U4>& lstSites)
{
    // Set "GemCurrentLotId" SV variable
    //---------------------------------
    std::string sLotIDvalue = m_sLotID;
    // "GemCurrentLotId" variable is limited to 16 symbols.
    // Trancate the name if too long

    if(16 < m_sLotID.length())
    {
        sLotIDvalue = m_sLotID.substr(0, 16);
    }
    setVariable("GemCurrentLotId", sLotIDvalue);

    if(m_bStartLotCmdCalled    ||   m_bOpenSTDFCmdCalled)
    {
        logOpStatus(m_bOpenSTDFCmdCalled   ?   g_szPP_OPENSTDF_BEGIN : g_szLOT_START_BEGIN);

        if(m_bCalledFromPausedState  &&  m_pPS->canSwitchTo(PAUSED_SETTING_UP))
        {
            m_pPS->switchTo(PAUSED_SETTING_UP);
        }
    }
    m_StartLotBegin = true;


    evxaTester::CevxaTester* pTester = NULL;
    CcgemInterface* IEvxa = CcgemInterface::GetInstancePtr();
    if(IEvxa != NULL)
    {
        pTester = IEvxa->GetTesterClass();
    
       if(pTester != NULL)
    	{
    	    writeToCgemLog("DoLOT_START calling setStartOfLot\n");
    	    pTester->progCtrl()->clearStatus();
     	    if(EVXA::OK == pTester->progCtrl()->setStartOfLot(m_sLotID.c_str()))
    	    {
                return HCACK_DEFERRED_RUN;
    	    }
    	    else
                writeToCgemLog("DoLOT_START calling setStartOfLot failed: %s\n",
                               pTester->progCtrl()->getStatusBuffer());
    	}
    }

    if(m_bStartLotCmdCalled   ||   m_bOpenSTDFCmdCalled)
    {
        logOpStatus(m_bOpenSTDFCmdCalled  ?  g_szPP_OPENSTDF_FAILED : g_szLOT_START_FAILED);

        if(m_bCalledFromPausedState  &&  m_pPS->canSwitchTo(PAUSED))
        {
            m_pPS->switchTo(PAUSED);
        }
    }

    logOpStatus(g_szALARM_FROM_PROCESS);
    setAlarm("RuntimeError"); //"StartFail02");

    m_bCalledFromPausedState = false;

    return HCACK_OTHER;
}

void cgemCommandProcessor::OnLOT_START_Done(const char* pszLotID)
{
    m_bInLot = true;

    if((m_pPS->getCurProcessState() == LOT_TEST) ||
       (m_pPS->getCurProcessState() == PAUSED) ||
       (m_pPS->getCurProcessState() == PAUSING) ||
       (m_pPS->getCurProcessState() == RESUMING))
    {
        m_bStartLotCmdCalled = false;
        m_bOpenSTDFCmdCalled = false;
        return; // Already in the condition for cgem.
    }

    if (false == m_StartLotBegin)
    {
        if(m_bStartLotCmdCalled)
        {
            logOpStatus(g_szLOT_START_BEGIN);
        }
    	m_StartLotBegin = true;
    }

        m_pendingExec = PENDING_LOT_TEST;
        m_sLotID = pszLotID;  // TODO: Doublecheck this

        // Set "GemCurrentLotId" SV variable
        //---------------------------------
        std::string sLotIDvalue = m_sLotID;
        // "GemCurrentLotId" variable is limited to 16 symbols.
        // Trancate the name if too long

        if(16 < m_sLotID.length())
        {
            sLotIDvalue = m_sLotID.substr(0, 16);
        }
        setVariable("GemCurrentLotId", sLotIDvalue);

        logOpStatus("LOT-START");
    if(m_bStartLotCmdCalled   ||   m_bOpenSTDFCmdCalled)
    {
        logOpStatus(m_bOpenSTDFCmdCalled   ?   g_szPP_OPENSTDF_END : g_szLOT_START_END);
    }

    if(m_bCalledFromPausedState)
    {
        switchPS(PAUSED);
    }
    else if(m_pPS->canSwitchTo(LOT_TEST))
    {
        switchPS(LOT_TEST);
    }
/*    else
    {
        m_pendingExec = PENDING_NONE;
        if(m_bStartLotCmdCalled)
        {
            logOpStatus(g_szLOT_START_FAILED);
        }
        logOpStatus(g_szALARM_FROM_PROCESS);
        setAlarm("RuntimeError"); //"StartFail02");
    }
*/
    m_StartLotBegin = false;
    m_bStartLotCmdCalled = false;
    m_bOpenSTDFCmdCalled = false;
}


void cgemCommandProcessor::OnDieTest_Done(bool bResult) //const char* pszPPID)
{
    if(m_bLockS2F41)
    {
        // It may be not safe to play with nvm if the tester is going to restart (and  kill CGEM)
        return;
    }


    try
    {
//        if(bResult)
//        {
            logOpStatus(g_szDIE_TEST_END);
            logOpStatus(g_szSTART_END);
            // After implementing Technical Intervention DIE_TEST is being done from (and return to) from PAUSED state only
	    switchPS(PAUSED); //READY);  
//        }
//        else
//        {
//            logOpStatus(g_szDIE_TEST_FAILED);
//            setAlarm("RuntimeError"); //"StartFail02");
//            // switchPS(ALARM_PAUSED);  //??? Seems to be set during setAlarm() call.
//        }
    }
    catch (CGEMErr& gErr) 
    {
        m_pCB->m_pfnOnError(m_pCB->m_pvCtx, g_szFROM, gErr.what());
    }
}

void cgemCommandProcessor::proc_DATALOGDATASETS(std::list<CDataItem>& lstWrongParams,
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

void cgemCommandProcessor::proc_DATALOGPLANNAME(std::list<CDataItem>& lstWrongParams,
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

void cgemCommandProcessor::proc_DATALOGBYTESTYPE(std::list<CDataItem>& lstWrongParams,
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

void cgemCommandProcessor::proc_DATALOGBYTESID(std::list<CDataItem>& lstWrongParams,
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

void cgemCommandProcessor::proc_DATALOGOPTION(std::list<CDataItem>& lstWrongParams,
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


void cgemCommandProcessor::proc_SITELIST(std::list<CDataItem>& lstWrongParams, 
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


unsigned char cgemCommandProcessor::proc_START_POLLING(const CDataItem& diCommand, CDataItem& diRespond)
{
    unsigned char HCACK = HCACK_OTHER;

    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    if(nParamCount == 0)
    {
        if(m_pCB->m_pfnIsRemote(m_pCB->m_pvCtx))
        {
            //Command has no parameters
            HCACK = onCmd_START_POLLING();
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

    logOpEnd(g_szRobotStart, HCACK, false);

    return HCACK;
}


unsigned char cgemCommandProcessor::onCmd_START_POLLING()
{
    if(m_bLockS2F41)
    {
        return HCACK_CAN_NOT_PERFORM_NOW;
    }

    unsigned char ret = HCACK_OTHER;

    if(READY == m_pPS->getCurProcessState()
       ||  LOT_TEST == m_pPS->getCurProcessState()
       ||  PAUSED == m_pPS->getCurProcessState())
    {
        if(RS_STARTING == m_currRoboPollingState)
        {
            ret = HCACK_REJECT;
        }
        else
        {
            ret = DoSTART_POLLING();
        }
    }
    else
    {
        ret = HCACK_CAN_NOT_PERFORM_NOW;
    }

    return ret;
}


unsigned char cgemCommandProcessor::DoSTART_POLLING()
{
    m_bSTART_POLLING_posted = true;
    logOpStatus(g_szSTART_POLLING_BEGIN);

    CcgemInterface* IEvxa = CcgemInterface::GetInstancePtr();
    if(IEvxa != NULL)
    {
	    evxaTester::CevxaTester* pTester = IEvxa->GetTesterClass();
        if(pTester != NULL)
        {
            writeToCgemLog("DoSTART_POLLING calling faprocInvoke(\"start\")\n");
            pTester->progCtrl()->clearStatus();

            // m_pPS->switchTo(???); - START robot command is supposed to resume PAUSED state.
            // However this will be done by regular way - reacting on pause events.
            // No need to do anything about it here.

            m_currRoboPollingState = RS_STARTING;

            if(EVXA::OK == pTester->progCtrl()->faprocInvoke("start"))
            {
                return HCACK_DEFERRED_RUN;
            }
            else 
            {
                writeToCgemLog("DoSTART_ROOT calling faprocInvoke(\"start\") failed\n");		    
            }
        }	    
    }

    OnSTART_POLLING_Done(false);

    return HCACK_OTHER;
}


void cgemCommandProcessor::OnSTART_POLLING_Done(bool bSuccess)
{
    if(bSuccess)
    {
        m_currRoboPollingState = RS_STARTED;
        logOpStatus(g_szSTART_POLLING_END);
    }
    else
    {
        m_currRoboPollingState = RS_STOPPED;
        logOpStatus(g_szSTART_POLLING_FAILED);
    }

    m_bSTART_POLLING_posted = false;
}

#if 0 // STOP POLLING

unsigned char cgemCommandProcessor::proc_STOP_POLLING(const CDataItem& diCommand, CDataItem& diRespond)
{
    unsigned char HCACK = HCACK_OTHER;

    SECS_COUNT nParamCount = diCommand.GetNextValue(SEMI_L);
    if(nParamCount == 0)
    {
        if(m_pCB->m_pfnIsRemote(m_pCB->m_pvCtx))
        {
            //Command has no parameters
            HCACK = onCmd_STOP_POLLING();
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

    logOpEnd(g_szStopPolling, HCACK, false);

    return HCACK;
}


unsigned char cgemCommandProcessor::onCmd_STOP_POLLING()
{
    if(m_bLockS2F41)
    {
        return HCACK_CAN_NOT_PERFORM_NOW;
    }

    unsigned char ret = HCACK_OTHER;

    if(READY == m_pPS->getCurProcessState()
       ||  LOT_TEST == m_pPS->getCurProcessState()
       ||  PAUSED == m_pPS->getCurProcessState())
    {
        if(RS_STOPPING == m_currRoboPollingState)
        {
            ret = HCACK_REJECT;
        }
        else
        {
            ret = DoSTOP_POLLING();
        }
    }
    else
    {
        ret = HCACK_CAN_NOT_PERFORM_NOW;
    }

    return ret;
}


unsigned char cgemCommandProcessor::DoSTOP_POLLING()
{
    m_bSTOP_POLLING_posted = true;
    logOpStatus(g_szSTOP_POLLING_BEGIN);

    CcgemInterface* IEvxa = CcgemInterface::GetInstancePtr();
    if(IEvxa != NULL)
    {
	    evxaTester::CevxaTester* pTester = IEvxa->GetTesterClass();
        if(pTester != NULL)
        {
            writeToCgemLog("DoSTOP_ROBOT calling faprocInvoke(\"suspend\")\n");
            pTester->progCtrl()->clearStatus();

            // m_pPS->switchTo(???); - STOP robot command is supposed to change state to PAUSED.
            // However this will be done by regular way - reacting on pause events.
            // No need to do anything about it here.

            m_currRoboPollingState = RS_STOPPING;

            if(EVXA::OK == pTester->progCtrl()->faprocInvoke("suspend"))
            {
                return HCACK_DEFERRED_RUN;
            }
            else 
            {
                writeToCgemLog("DoSTART_ROOT calling faprocInvoke(\"start\") failed\n");		    
            }
        }	    
    }

    OnSTOP_POLLING_Done(false);

    return HCACK_OTHER;
}

#endif


void cgemCommandProcessor::OnSTOP_POLLING_Done(bool bSuccess)
{
    if(bSuccess)
    {
        m_currRoboPollingState = RS_STOPPED;
        logOpStatus(g_szSTOP_POLLING_END);
    }
    else
    {
        m_currRoboPollingState = RS_STARTED;
        logOpStatus(g_szSTOP_POLLING_FAILED);
    }
}


void cgemCommandProcessor::EvtRobotStateChange(POLLING_STATE bNewState)
{
    if( RS_STARTED == bNewState)
    {
//        if( RS_STOPPED == m_currRoboPollingState )
//        {
            if (!m_bSTART_POLLING_posted )
            {
                logOpStatus(g_szSTART_POLLING_BEGIN);
            }

            OnSTART_POLLING_Done(true);
//        }
    }
    else if( RS_STOPPED == bNewState )
    {
//        if( RS_STARTED == m_currRoboPollingState )
//        {
            if (!m_bSTOP_POLLING_posted)
            {
                logOpStatus(g_szSTOP_POLLING_BEGIN);
            }

            OnSTOP_POLLING_Done(true);
//        }
    }

    m_bSTART_POLLING_posted = false;
    m_bSTOP_POLLING_posted = false;

    m_currRoboPollingState = bNewState;
}


bool cgemCommandProcessor::isSiteListValid(const std::list<SECS_U4>& lstSites) const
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

int cgemCommandProcessor::waitForOpComplete(unsigned int uiTimeout)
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


bool cgemCommandProcessor::canContinueOp()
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


bool cgemCommandProcessor::canContinueSTOP()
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


bool cgemCommandProcessor::canContinuePPSELECT()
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


bool cgemCommandProcessor::canContinuePAUSE()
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


bool cgemCommandProcessor::canContinueRESUME()
{
    if(isCond(m_bStop,  m_mutOp) ||
        isCond(m_bAbort, m_mutOp) ||
        isCond(m_bQuit,  m_mutQuit))
    {
        return false;
    }
 
    return true;
}


void cgemCommandProcessor::updateDataList(const std::string& dvid, const std::map<int, int>& data)
{
    CDataItem diDataList;

    std::map<int, int>::const_iterator iter;

    std::vector<int> l_trans;
    for (iter = data.begin(); iter != data.end(); iter++) {
        l_trans.push_back(iter->second);
    }

    diDataList.SetFirstValue(SEMI_I4, &(l_trans[0]), l_trans.size());

    try {
         m_pCB->m_pfnSetVarValueDyn(m_pCB->m_pvCtx, dvid.c_str(), &diDataList);
    }
    catch(CGEMErr& gErr)
    {
        logErrr(gErr.what());
    }
}

void cgemCommandProcessor::updateDataList(const std::string& dvid, const std::map<int, unsigned int>& data)
{
    CDataItem diDataList;

    std::map<int, unsigned int>::const_iterator iter;

    std::vector<unsigned int> l_trans;
    for (iter = data.begin(); iter != data.end(); iter++) {
        l_trans.push_back(iter->second);
    }

    diDataList.SetFirstValue(SEMI_U4, &(l_trans[0]), l_trans.size());

    try {
         m_pCB->m_pfnSetVarValueDyn(m_pCB->m_pvCtx, dvid.c_str(), &diDataList);
    }
    catch(CGEMErr& gErr)
    {
        logErrr(gErr.what());
    }
}

void cgemCommandProcessor::updateDataList(const std::string& dvid, const std::map<int, float>& data)
{
    CDataItem diDataList;

    std::map<int, float>::const_iterator iter;

    std::vector<float> l_trans;
    for (iter = data.begin(); iter != data.end(); iter++) {
        l_trans.push_back(iter->second);
    }

    diDataList.SetFirstValue(SEMI_F4, &(l_trans[0]), l_trans.size());

    try {
         m_pCB->m_pfnSetVarValueDyn(m_pCB->m_pvCtx, dvid.c_str(), &diDataList);
    }
    catch(CGEMErr& gErr)
    {
        logErrr(gErr.what());
    }
}

void cgemCommandProcessor::updateDataList(const std::string& dvid, const std::map<int, bool>& data)
{
    CDataItem diDataList;

    std::map<int, bool>::const_iterator iter;

    std::vector<char> l_trans;
    for (iter = data.begin(); iter != data.end(); iter++) {
        l_trans.push_back((iter->second ? 0x01 : 0x00));
    }

    diDataList.SetFirstValue(SEMI_BOOL, &(l_trans[0]), l_trans.size());

    try {
         m_pCB->m_pfnSetVarValueDyn(m_pCB->m_pvCtx, dvid.c_str(), &diDataList);
    }
    catch(CGEMErr& gErr)
    {
        logErrr(gErr.what());
    }
}

void cgemCommandProcessor::updateDataList(const std::string& dvid, const std::map<int, std::string>& data)
{
    CDataItem diDataList;
    diDataList.SetFirstValue(SEMI_L, NULL, data.size());

    std::map<int, std::string>::const_iterator iter;

    for (iter = data.begin(); iter != data.end(); iter++) {
        diDataList.SetNextValue(SEMI_A, iter->second.c_str(), iter->second.length());
    }
    try {
         m_pCB->m_pfnSetVarValueDyn(m_pCB->m_pvCtx, dvid.c_str(), &diDataList);
    }
    catch(CGEMErr& gErr)
    {
        logErrr(gErr.what());
    }
}

void cgemCommandProcessor::uutStart(void) // Units Under Test Started
{
    if(m_bLockS2F41)
    {
        // It may be not safe to play with nvm if the tester is going to restart (and  kill CGEM)
        return;
    }

    try {
        logOpStatus("StartOfDie"); // we have two CEID's that are similar
    }
    catch(CGEMErr& gErr)
    {
        logErrr(gErr.what());
    }
}

void cgemCommandProcessor::uutComplete(void) // Units Under Test Completed
{
    if(m_bLockS2F41)
    {
        // It may be not safe to play with nvm if the tester is going to restart (and  kill CGEM)
        return;
    }

    try {
        logOpStatus("EndOfDie");
        logOpStatus(g_szDUT_RESULT); // we have two CEID's that are similar
    }
    catch(CGEMErr& gErr)
    {
        logErrr(gErr.what());
    }
}

#if 0
void cgemCommandProcessor::updateBinData(const CcgemInterface::TSEMdataCollector& tsemData)
{
    CDataItem diSiteID;
    CDataItem diUnitID; // TSEM 122
    CDataItem diHardBinID; // TSEM 122
    CDataItem diSoftBinID; // TSEM 122
    CDataItem diHardBinName; // TSEM 122
    CDataItem diSoftBinName; // TSEM 122
    CDataItem diTestStatus; // TSEM 122
    CDataItem diPass; // TSEM 122
//    CDataItem diClassID;

    diSiteID.SetFirstValue(SEMI_L, NULL, binData.size());
    diUnitID.SetFirstValue(SEMI_L, NULL, binData.size());
    diHardBinID.SetFirstValue(SEMI_L, NULL, binData.size());
    diSoftBinID.SetFirstValue(SEMI_L, NULL, binData.size());
    diTestStatus.SetFirstValue(SEMI_L, NULL, binData.size());
    diPass.SetFirstValue(SEMI_L, NULL, binData.size());
    // diClassID.SetFirstValue(SEMI_L, NULL, binData.size());
    diHardBinName.SetFirstValue(SEMI_L, NULL, binData.size());
    diSoftBinName.SetFirstValue(SEMI_L, NULL, binData.size());


    const std::map<int, TSEMBinData&>::const_iterator iter;

    for (iter = binData.begin(); iter != binData.end(); iter++) {
        diSiteID.SetNextValue(SEMI_U4, &(iter->second.m_uiSiteID), 1);
        diUnitID.SetNextValue(SEMI_U4, &(iter->second.m_uiUnitID), 1);
        diHardBinID.SetNextValue(SEMI_U4, &(iter->second.m_uiHardBinID), 1);
        diSoftBinID.SetNextValue(SEMI_U4, &(iter->second.m_uiSoftBinID), 1);
        int ts = (iter->second.m_bPass ? 1 : 0);
        diTestStatus.SetNextValue(SEMI_U4, &ts, 1);
        diPass.SetNextValue(SEMI_BOOL, &(iter->second.m_bPass), 1);
    //    diClassID.SetNextValue(SEMI_U4, &(iter->second.m_uiClassID), 1);
        diHardBinName.SetNextValue(SEMI_A, iter->second.m_uiHardBinName.c_str(), iter->second.m_uiHardBinName.length());
        diSoftBinName.SetNextValue(SEMI_A, iter->second.m_uiSoftBinName.c_str(), iter->second.m_uiSoftBinName.length());
    }

    try
    {
        m_pCB->m_pfnSetVarValueDyn(m_pCB->m_pvCtx, "TsemSiteID", &diSiteID);
        m_pCB->m_pfnSetVarValueDyn(m_pCB->m_pvCtx, "TsemSerialNum", &diUnitID);
        m_pCB->m_pfnSetVarValueDyn(m_pCB->m_pvCtx, "TsemHardBinID", &diHardBinID);
        m_pCB->m_pfnSetVarValueDyn(m_pCB->m_pvCtx, "TsemSoftBinID", &diSoftBinID);

        m_pCB->m_pfnSetVarValueDyn(m_pCB->m_pvCtx, "TsemTestStatus", &diTestStatus);
        m_pCB->m_pfnSetVarValueDyn(m_pCB->m_pvCtx, "TsemPass", &diPass);
//        m_pCB->m_pfnSetVarValueDyn(m_pCB->m_pvCtx, "TsemClassID", &diClassID);

        logOpStatus(g_szDUT_RESULT);
    }
    catch(CGEMErr& gErr)
    {
        logErrr(gErr.what());
    }
}
#endif

void cgemCommandProcessor::AlarmStateChange(const EVX_ALARM_STATE alarm_state, const ALARM_TYPE alarm_type)
{
    const char* szAlarmName;

    switch(alarm_type)
    {
        case PWR_UP_ERROR:      szAlarmName = "PowerUpError";
                                break;

        case HARDWARE_FAILURE:  szAlarmName = "HardwareFailure";
                                break;


        case RUNTIME_ERROR:
        default:                szAlarmName = "RuntimeError";
    }

    if(alarm_state == EVX_ALARM_SET)
    {
        setAlarm(szAlarmName);
    }
    else
    {
        onAlarmClear(szAlarmName, alarm_state, alarm_type);
//            cgemASSERT(szAlarmName != NULL);
//            cgemASSERT(cgemEvxaEventCollector::GetInstancePtr());
//    
//        cgemEvxaEvent* pEvent = new cgemEvxaEvent(cgemEvxaEvent::EVT_SIM_ALARM_CLEAR, szAlarmName);
//        pEvent->SetInt(0, alarm_state); 
//        pEvent->SetInt(1, alarm_type); 
//        cgemEvxaEventCollector::GetInstancePtr()->Push(pEvent);
    }
}


void cgemCommandProcessor::setAlarm(const char* pszAlarmName)
{
        cgemASSERT(pszAlarmName != NULL);

      onAlarmSet(pszAlarmName);
//        cgemASSERT(cgemEvxaEventCollector::GetInstancePtr());

//    cgemEvxaEvent* pEvent = new cgemEvxaEvent(cgemEvxaEvent::EVT_SIM_ALARM_SET, pszAlarmName);
//    cgemEvxaEventCollector::GetInstancePtr()->Push(pEvent);

//    wxCommandEvent event(wxEVT_SIM_ALARM_SET);
//    event.SetString(pszAlarmName);
//    AddPendingEvent(event);
}


void cgemCommandProcessor::initAlarmLevelEC(const char* pszAlarmName)
{
    // ALARM_TYPE alType = RUNTIME_ERROR;
    SECS_U1 alType = RUNTIME_ERROR;
    if(0 == strcmp(pszAlarmName, "PowerUpError"))
    {
        alType = PWR_UP_ERROR;
    }
    else if(0 == strcmp(pszAlarmName, "HardwareFailure"))
    {
        alType = HARDWARE_FAILURE;
    }

//    const char* szAlLvl = get_alarm_level_description(get_alarm_level(alType));
//        cgemASSERT(szAlLvl  &&  *szAlLvl);

    m_pCB->m_pfnSetVarValue(m_pCB->m_pvCtx, 
        "GemAbortLevel", &alType, 1);
}


void cgemCommandProcessor::switchPS(eTSEMState newState)
{
    char buffer[1024];

    eTSEMState prevState = m_pPS->getCurProcessState();

    sprintf(buffer, "switch from '%s' to '%s'",
            TSEMProcessState::getProcessStateDesc(prevState),
            TSEMProcessState::getProcessStateDesc(newState));

    sprintf(gs_ioBuffer, "PSC: Trying to %s", buffer);

    logInfo(gs_ioBuffer);

    if(m_pPS->canSwitchTo(newState))
    {
        switchPSBefore(newState);
        if(m_pPS->switchTo(newState))
        {
            switchPSAfter(newState);

            // First this was added because requested in ST characterisation Report
            // Then it was decided not to do it because there was no SPR created about this
            //
            //// Raise proper status collection event (CE)
            //char bufCEname[40];
            //sprintf(bufCEname, "ProcessState-%s", TSEMProcessState::getProcessStateDesc(newState));
            //logOpStatus(bufCEname);

            return;
        }
    }

    if (prevState != ALARM_PAUSED)  // To support alarm clear bypassing RESET
    {
    sprintf(gs_ioBuffer, "PSG: Unable to %s", buffer);
    }

    logErr(gs_ioBuffer);
}

void cgemCommandProcessor::switchPSBefore(eTSEMState newState)
{
/*
    wxString sMsg;
    sMsg.Printf("'%s' -> '%s'",
        TSEMProcessState::getProcessStateDesc(m_pPS->getCurProcessState()),
        TSEMProcessState::getProcessStateDesc(newState));
*/

    sprintf(gs_ioBuffer, "'%s' -> '%s'",
        TSEMProcessState::getProcessStateDesc(m_pPS->getCurProcessState()),
        TSEMProcessState::getProcessStateDesc(newState)); 

    updateStatus(gs_ioBuffer);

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
            m_sTIrecipeID.clear();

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

//        case EXECUTING:
//        {
//        }
//        break;

        case PAUSING:
        {

        }
        break;

        case PAUSED:
        {
            
        }
        break;

//        case CHECKING:
//        {
//        }
//        break;

        case ALARM_PAUSED:
        {
            
        }
        break;

//        case ABORTING:
//        {
//        }
//        break;

        case STOPPING:
        {
            
        }
        break;

        case LOT_TEST:
        {

        }
        break;

        case DIE_TEST:
        {

        }
        break;

        case RESETTING:
        {

        }
        break;

        default:
        break;
    }
}

void cgemCommandProcessor::switchPSAfter(eTSEMState newState)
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

//    case EXECUTING:
//        {
//            m_pCB->m_pfnARAMSChange(m_pCB->m_pvCtx, PRD_TESTING, false);
//        }
//        break;

    case DIE_TEST:
        {
            m_pCB->m_pfnARAMSChange(m_pCB->m_pvCtx, PRD_TESTING, false);
        }
        break;

    case LOT_TEST:
        {
            m_pCB->m_pfnARAMSChange(m_pCB->m_pvCtx, PRD_TESTING, false);
        }
        break;

    case PAUSING:
        {

        }
        break;

    case RESETTING:
        {
            // TODO: m_pCB->m_pfnARAMSChange(m_pCB->m_pvCtx, ????, false);
        }
        break;

    case PAUSED:
        {
            m_pCB->m_pfnARAMSChange(m_pCB->m_pvCtx, SBY_WAIT_RESUME, false);
        }
        break;

//    case CHECKING:
//        {
//        }
//    break;

    case ALARM_PAUSED:
        {
            m_pCB->m_pfnARAMSChange(m_pCB->m_pvCtx, UDT, true);
        }
    break;

//    case ABORTING:
//        {
//            m_pCB->m_pfnARAMSChange(m_pCB->m_pvCtx, PRD_CLEANUP, false);
//        }
//    break;

    case STOPPING:
        {
            m_pCB->m_pfnARAMSChange(m_pCB->m_pvCtx, PRD_CLEANUP, false);
        }
        break;

    default:
        break;
    }
}


/*
bool cgemCommandProcessor::getARAMSCode(const char* pszRequestedCode, char* pszEqCode)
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


bool CheckSpan(timeval& tv)
{
    if(tv.tv_sec == 0)
        return false;

    timeval tNow;
    gettimeofday(&tNow, NULL);

    int dDiff = 1000000;

    if(tNow.tv_sec - tv.tv_sec < 2)
    {
        dDiff = tNow.tv_usec - tv.tv_usec;
        if(dDiff < 0)
        {
            dDiff += 1000000;
        }
    }

    if(dDiff > 1000) // 0.1 second
    {
        // Reset tv
        tv.tv_sec = tv.tv_usec = 0;

        return true;
    }

    return false;
}
*/


bool cgemCommandProcessor::ProcessEvent(cgemEvxaEvent* pEvent)
{
    bool ok = (NULL != pEvent);

    if(ok)
    {
        switch(pEvent->GetID())
        {
            case cgemEvxaEvent::EVT_SIM_ALARM_SET:      onAlarmSet(pEvent->GetText());
                                                        break;
    
            case cgemEvxaEvent::EVT_SIM_ALARM_CLEAR:    {
                                                            const EVX_ALARM_STATE alarm_state = (EVX_ALARM_STATE)pEvent->GetInt(0); 
                                                            const ALARM_TYPE alarm_type = (ALARM_TYPE)pEvent->GetInt(1);
                                                            onAlarmClear(pEvent->GetText(), alarm_state, alarm_type);
                                                        }
                                                        break;

            case cgemEvxaEvent::EVT_RESTART_TESTER:     DoRESTART_TESTER(true);
                                                        break;

            case cgemEvxaEvent::EVT_SHUTDOWN:           DoSHUT_DOWN();
                                                        break;

            default:  ok = false;
        }
    }

    return ok;
}


bool cgemCommandProcessor::getPPList(std::list<std::string>& recipeList)
{
    if (NULL == m_pCB) return false;

    // if (NULL != m_pCB->pfn_cgemPPIDList) return false;

    m_pCB->m_pfnPPIDList(m_pCB->m_pvCtx, (void *)&recipeList);
    return true;
}


bool cgemCommandProcessor::getPPBody(const std::string& ppid, std::string& ppBody)
{
    if (NULL == m_pCB) return false;

    int nSize = m_pCB->m_pfnGetPPSize(m_pCB->m_pvCtx, ppid.c_str());
    if (nSize < 1) return false;
    char* pszBody = new char[nSize + 1];
    if (NULL == pszBody) return false;

    memset(pszBody, 0, nSize + 1);

    bool ret = false;

    if(m_pCB->m_pfnGetPPData(m_pCB->m_pvCtx, ppid.c_str(), (unsigned char*)pszBody, nSize)) {
        ppBody.insert(0, pszBody, nSize+1);
        ret = true;
    }

    return ret;
}

bool cgemCommandProcessor::addPP(const std::string& ppid, const std::string& ppBody)
{
    if(NULL == m_pCB   ||   ppid.empty())
        return false;

    bool bRet = m_pCB->m_pfnWritePPData(m_pCB->m_pvCtx, ppid.c_str(), (const unsigned char*) ppBody.c_str(), ppBody.length());

    if(bRet)
    {
        //send create notification
        m_pCB->m_pfnSetPPOperationStatus(m_pCB->m_pvCtx, ppid.c_str(), CreatePP);
    }

    return bRet;
}

bool cgemCommandProcessor::removePP(const std::string& ppid)
{
    if(NULL == m_pCB   ||   ppid.empty())
        return false;

    bool bRet = m_pCB->m_pfnRemovePP(m_pCB->m_pvCtx, ppid.c_str());
    if(bRet)
    {
        //send delete notification
        m_pCB->m_pfnSetPPOperationStatus(m_pCB->m_pvCtx, ppid.c_str(), DeletePP);
    }

    return bRet;
}

bool cgemCommandProcessor::editPP(const std::string& ppid, const std::string& ppBody)
{
    if(NULL == m_pCB   ||   ppid.empty())
        return false;

    bool bRet = m_pCB->m_pfnWritePPData(m_pCB->m_pvCtx, ppid.c_str(), (const unsigned char*) ppBody.c_str(), ppBody.length());
    if(bRet)
    {
        //send edit notification
        m_pCB->m_pfnSetPPOperationStatus(m_pCB->m_pvCtx, ppid.c_str(), EditPP);
    }

    return bRet;
}

bool cgemCommandProcessor::uploadPPToHost(const std::string& ppid)
{
    if (NULL == m_pCB) return false;

    return m_pCB->m_pfnUploadPPToHost(m_pCB->m_pvCtx, ppid.c_str());
}

bool cgemCommandProcessor::downloadPPFromHost(const std::string& ppid)
{
    if (NULL == m_pCB) return false;

    return m_pCB->m_pfnDownloadPPFromHost(m_pCB->m_pvCtx, ppid.c_str());
}

bool cgemCommandProcessor::sendTextToHost(const std::string& msg)
{
    if (NULL == m_pCB) return false;

    return m_pCB->m_pfnSendTextToHost(m_pCB->m_pvCtx, msg.c_str());
}

bool cgemCommandProcessor::sendTermTextMsgAck(void)
{
    if (NULL == m_pCB) return false;

    return m_pCB->m_pfnSendTermTextMsgAck(m_pCB->m_pvCtx);
}

bool cgemCommandProcessor::selectPP(const std::string& ppid)
{
    if (NULL == m_pCB) return false;

    if(m_pCB->m_pfnIsRemote(m_pCB->m_pvCtx))
    {
        // warnHCACKRemote(g_szPP_SELECT);
        return false;
    }

    logOpStart(g_szPP_SELECT);
    std::list<SECS_U4> lstSites;
    bool ok = true;
    unsigned char HCACK = onCmd_PP_SELECT(ppid.c_str(), lstSites, m_paramFileName);
    if(HCACK != HCACK_OK && HCACK != HCACK_DEFERRED_RUN)
    {
        // warnHCACKErr(g_szPP_SELECT, HCACK);
        ok = false;
    }
    logOpEnd(g_szPP_SELECT, HCACK);
    return ok;
}

std::string cgemCommandProcessor::getParamFileName()
{
    return m_paramFileName;
}

void cgemCommandProcessor::clearParamFileName()
{
    m_paramFileName = "";
}

signed int cgemCommandProcessor::cgemToEvxaLinkState(signed int cgemState)
{
    EVX_GemLinkState l_state = EVX_linkDisabled;

    if      (cgLinkEnabledNotComm == cgemState) l_state = EVX_notCommunicating;
    else if (cgLinkEnabledComm == cgemState)    l_state = EVX_communicating;
    else if (cgLinkDisabled == cgemState)       l_state = EVX_linkDisabled;

    return (signed int) l_state;
}

signed int cgemCommandProcessor::evxaToCgemLinkState(signed int evxaState)
{
    eCGLinkState l_state = cgLinkUndef;

    if      (EVX_notCommunicating == evxaState) l_state = cgLinkEnabledNotComm;
    else if (EVX_communicating == evxaState)    l_state = cgLinkEnabledComm;
    else if (EVX_linkDisabled == evxaState)     l_state = cgLinkDisabled;
 
    return (signed int) l_state;
}


signed int cgemCommandProcessor::getLinkState(void)
{
    signed int l_state = cgLinkDisabled;
    if (NULL != m_pCB) {
        try { l_state = m_pCB->m_pfnGetLinkState(m_pCB->m_pvCtx); }
        catch (...) {}
    }

    return cgemToEvxaLinkState(l_state);
}

bool cgemCommandProcessor::setLinkState(signed int state)
{
    bool ok = false;
    if (NULL != m_pCB) {
        try { ok = m_pCB->m_pfnSetLinkState(m_pCB->m_pvCtx, (evxaToCgemLinkState(state))); }
        catch (...) {}
    }

    return ok;
}

signed int cgemCommandProcessor::getInitLinkState(void)
{
    signed int l_state = cgLinkDisabled;
    if (NULL != m_pCB) {
        try { l_state = m_pCB->m_pfnGetInitLinkState(m_pCB->m_pvCtx); }
        catch (...) {}
    }

    return cgemToEvxaLinkState(l_state);
}

bool cgemCommandProcessor::setInitLinkState(signed int state)
{
    bool ok = false;
    if (NULL != m_pCB) {
        try { ok = m_pCB->m_pfnSetInitLinkState(m_pCB->m_pvCtx, (evxaToCgemLinkState(state))); }
        catch (...) {}
    }

    return ok;
}

bool cgemCommandProcessor::getVariable(const std::string& token, void *value)
{
    if (NULL == m_pCB) return false;
    if (token.length() < 1) return false;
    bool ok = true;
    try
    {
        m_pCB->m_pfnGetVarValue(m_pCB->m_pvCtx, token.c_str(), value);
    }
    catch(...) { ok = false; }

    return ok;
}

bool cgemCommandProcessor::getVariable(const std::string& token, char &value)
{
    return getVariable(token, (void *) &value);
}

bool cgemCommandProcessor::getVariable(const std::string& token, unsigned char &value)
{
    return getVariable(token, (void *) &value);
}

bool cgemCommandProcessor::getVariable(const std::string& token, float &value)
{
    return getVariable(token, (void *) &value);
}

bool cgemCommandProcessor::getVariable(const std::string& token, double &value)
{
    return getVariable(token, (void *) &value);
}

bool cgemCommandProcessor::getVariable(const std::string& token, unsigned short &value)
{
    return getVariable(token, (void *) &value);
}

bool cgemCommandProcessor::getVariable(const std::string& token, short &value)
{
    return getVariable(token, (void *) &value);
}

bool cgemCommandProcessor::getVariable(const std::string& token, unsigned int &value)
{
    return getVariable(token, (void *) &value);
}

bool cgemCommandProcessor::getVariable(const std::string& token, int &value)
{
    return getVariable(token, (void *) &value);
}

bool cgemCommandProcessor::getVariable(const std::string& token, unsigned long long& value)
{
    return getVariable(token, (void *) &value);
}

bool cgemCommandProcessor::getVariable(const std::string& token, long long& value)
{
    return getVariable(token, (void *) &value);
}

bool cgemCommandProcessor::getVariable(const std::string& token, std::string& value)
{
    char buffer[1024];
    memset(buffer, 0, sizeof(buffer));
    bool ok = getVariable(token, (void *) buffer);

    if (ok) value = buffer;

    return ok;
}

bool cgemCommandProcessor::getVariable(const std::string& token, bool& value)
{
    char ch = '\0';
    bool ok = getVariable(token, (void *) &ch);

    if (ok) value = ('\0' == ch ? false : true);

    return ok;
}

/*
bool cgemCommandProcessor::setVariable(const std::string& token, long& value)
{
    char strValue[256];

    memset(strValue, 0, sizeof(strValue));

    sprintf(strValue, "%ld", value);

    return setVariable(token, strValue);
}
*/

bool cgemCommandProcessor::setVariable(const std::string& token, const std::string& value)
{
    if(m_bLockS2F41)
    {
        // It may be not safe to play with nvm if the tester is going to restart (and  kill CGEM)
        return true;
    }

    if (NULL == m_pCB) return false;
    if (token.length() < 1) return false;
    bool ok = true;
    try
    {
        m_pCB->m_pfnSetVarValue(m_pCB->m_pvCtx, token.c_str(),
            value.c_str(), (int)value.length());
    }
    catch(...) { ok = false; }

    return ok;
}

bool cgemCommandProcessor::setDV(const std::string& token, const std::string& value)
{
    CDataItem diDataList;
    if (NULL == m_pCB) return false;
    if (token.length() < 1) return false;
    bool ok = true;

    diDataList.SetFirstValue(SEMI_A, value.c_str(), value.length());
    try
    {
        m_pCB->m_pfnSetVarValueDyn(m_pCB->m_pvCtx, token.c_str(), &diDataList);
    }
    catch(...) { ok = false; }

    return ok;
}


bool cgemCommandProcessor::setDV(const std::string& token, float value)
{
//    CDataItem diDataList;
    if (NULL == m_pCB) return false;
    if (token.length() < 1) return false;
    bool ok = true;

//    diDataList.SetFirstValue(SEMI_F4, value, 1);
    try
    {
        m_pCB->m_pfnSetVarValue(m_pCB->m_pvCtx, token.c_str(), &value, 1);
    }
    catch(...) { ok = false; }

    return ok;
}


bool cgemCommandProcessor::setDV(const std::string& token, unsigned int value)
{
//    CDataItem diDataList;
    if (NULL == m_pCB) return false;
    if (token.length() < 1) return false;
    bool ok = true;

//    diDataList.SetFirstValue(SEMI_U4, value, 1);
    try
    {
        m_pCB->m_pfnSetVarValue(m_pCB->m_pvCtx, token.c_str(), &value, 1);
    }
    catch(...) { ok = false; }

    return ok;
}


signed int cgemCommandProcessor::cgemToEvxaControlState(signed int cgemState)
{
    EVX_GemControlState l_state = EVX_controlNoConnect;

    if      (cgEquipOffline == cgemState)  l_state = EVX_equipOffline;
    else if (cgAttemptOnline == cgemState) l_state = EVX_attemptOnline;
    else if (cgHostOffline == cgemState)   l_state = EVX_hostOffline;
    else if (cgOnlineLocal == cgemState)   l_state = EVX_onlineLocal;
    else if (cgOnlineRemote == cgemState)  l_state = EVX_onlineRemote;
    else if (cgCntlPowerOn == cgemState)   l_state = EVX_controlDisabled;

    return (signed int) l_state;
}

signed int cgemCommandProcessor::evxaToCgemControlState(signed int evxaState)
{
    eCGControlState l_state = cgCntlPowerOn;

    if      (EVX_equipOffline == evxaState)     l_state = cgEquipOffline;
    else if (EVX_attemptOnline == evxaState)    l_state = cgAttemptOnline;
    else if (EVX_hostOffline == evxaState)      l_state = cgHostOffline;
    else if (EVX_onlineLocal == evxaState)      l_state = cgOnlineLocal;
    else if (EVX_onlineRemote == evxaState)     l_state = cgOnlineRemote;
    else if (EVX_controlDisabled == evxaState)  l_state = cgCntlPowerOn;

    return (signed int) l_state;
}

signed int cgemCommandProcessor::getControlState(void)
{
    signed int cgemState = cgHostOffline;

    if(m_contolState > 0)
    {
        return cgemToEvxaControlState(m_contolState);
    }

    if (NULL != m_pCB) {
        try { cgemState = m_pCB->m_pfnGetControlState(m_pCB->m_pvCtx); }
        catch (...) {}
    }
    return cgemToEvxaControlState(cgemState);
}

bool cgemCommandProcessor::setControlState(signed int state)
{
    if (NULL != m_pCB) 
    {
        try 
        { 
            if(m_pCB->m_pfnSetControlState(m_pCB->m_pvCtx, (evxaToCgemControlState(state))))
            {
                m_contolState = state;
                return true;
            }
        }
        catch (...)
        {
        }
    }

    return false;
}

signed int cgemCommandProcessor::getInitControlState(void)
{
    signed int cgemState = cgHostOffline;

    if (NULL != m_pCB) {
        try { cgemState = m_pCB->m_pfnGetInitControlState(m_pCB->m_pvCtx); }
        catch (...) {}
    }

    return cgemToEvxaControlState(cgemState);
}

bool cgemCommandProcessor::setInitControlState(signed int state)
{
    if(NULL != m_pCB)
    {
        try
        { 
            if(m_pCB->m_pfnSetInitControlState(m_pCB->m_pvCtx, evxaToCgemControlState(state))) 
                return true;
        }
        catch (...)
        {
        }
    }

    return false;
}

bool cgemCommandProcessor::setControlSubState(signed int state)
{
    if(NULL != m_pCB)
    {
        try
        { 
            if(m_pCB->m_pfnSetCtrlSubState(m_pCB->m_pvCtx, (evxaToCgemControlState(state))))
                return true;
        }
        catch (...)
        {
        }
    }

    return false;
}

signed int cgemCommandProcessor::getSpoolState(void)
{
    if (NULL == m_pCB) return false;
    EVX_GemSpoolState l_state = EVX_spoolNoConnect;

    try {
        signed int cgemState = m_pCB->m_pfnGetSpoolState(m_pCB->m_pvCtx);
        switch (cgemState) {
          case cgSpoolEnabled:
	    l_state = EVX_spoolActive;
            break;
          case cgSpoolDisabled:
          default:
	    l_state = EVX_spoolInactive;
        }
    }
    catch (...) {}

    return (signed int) l_state;
}

void cgemCommandProcessor::initTesterState()
{
    CcgemInterface* IEvxa = CcgemInterface::GetInstancePtr();
    if (NULL == IEvxa) return;
    evxaTester::CevxaTester* pTester = IEvxa->GetTesterClass();
    if (NULL == pTester) return;

    if(m_pPS->getCurProcessState() == GEM_READY   &&   m_pPS->canSwitchTo(INIT))
    {
//        m_StartExecBegin = true;
//        logOpStatus(g_szSTART_EXEC_BEGIN);
        switchPS(INIT);
    }

    if (m_pPS->getCurProcessState() == INIT   &&   m_pPS->canSwitchTo(IDLE)   &&   !m_RestartTesterBegin)
    {
        if(pTester->haveTestHead())
        {
// TODO: !!!REMEMBER TO UNCOMMENT THIS!!! when isTesterReady() works
#if 0
            if(pTester->testHead()->isTesterReady())
            {
//                logOpStatus(g_szSTART_EXEC_END);
                switchPS(IDLE);
//                m_StartExecBegin = false;
            }
#else
            switchPS(IDLE);
#endif
        }
    }

    m_bLockS2F41 = false;

    if (m_pPS->getCurProcessState() == IDLE   
        &&   m_pPS->canSwitchTo(SETTING_UP)
        &&   pTester->haveTestHead())
    {
        if (pTester->testHead()->isProgramLoaded())
        {
           //cgemASSERT(m_pCB);
           //char buffer[1024];
           //m_pCB->m_pfnGetVarValue(m_pCB->m_pvCtx, "GemPPExecName", buffer);
           //m_sPPID = buffer;
           m_sPPID = pTester->testHead()->getProgramName(); //szProgramName;
           switchPS(SETTING_UP);
           OnPP_SELECT_Done(m_sPPID.c_str(), statePassed, false);
        }
    }
//    else if(m_StartExecBegin)
//    {
//        logOpStatus(g_szSTART_EXEC_FAILED);
//        logOpStatus(g_szALARM_FROM_IDLE);
//        setAlarm("TesterExecInit01");
//        m_StartExecBegin = false;
//    }

#if 0 
// Still need to figure out how to init to in lot
    if (m_pPS->getCurProcessState() == READY && (m_pPS->canSwitchTo(LOT_TEST) || m_pPS->canSwitchTo(DIE_TEST))) {
        if (pTester->haveProgramControl()) {
            char *lotInfo = pTester->progCtrl()->isProgramRunning()) switchPS(READY);
    }
#endif

    if (m_pPS->getCurProcessState() == LOT_TEST && m_pPS->canSwitchTo(PAUSED)) {
        if (pTester->haveProgramControl()) {
	    pTester->progCtrl()->clearStatus();
            if (pTester->progCtrl()->isTesterPaused()) 
                switchPS(PAUSED);
        }
    }

}

const char* cgemCommandProcessor::GetProgramLoaded() const
{
    CcgemInterface* IEvxa = CcgemInterface::GetInstancePtr();
    if (NULL == IEvxa) 
        return NULL;

    evxaTester::CevxaTester* pTester = IEvxa->GetTesterClass();
    if (NULL == pTester) 
        return NULL;

    if(pTester->haveTestHead())
    {
        if(pTester->testHead()->isTesterReady())
        {
            if (pTester->testHead()->isProgramLoaded())
            {
                const char* dummyDebug = pTester->testHead()->getProgramName();
                return dummyDebug;

                // return pTester->testHead()->getProgramName(); //szProgramName;

            }
        }
    }

    return NULL;
}

void cgemCommandProcessor::controlStateChange(int previousState, int currentState)
{
    CcgemInterface* IEvxa = CcgemInterface::GetInstancePtr();
    if (NULL == IEvxa) 
        return;

    evxaTester::CevxaTester* pTester = IEvxa->GetTesterClass();

    if (NULL == pTester)
        return;

    if(pTester->haveProgramControl()) 
    {
        m_contolState = currentState;
        pTester->progCtrl()->clearStatus();
        pTester->progCtrl()->notifyGemStateChange(false, true, false, "");
    }
}

void cgemCommandProcessor::linkStateChange(int previousState, int currentState)
{
    CcgemInterface* IEvxa = CcgemInterface::GetInstancePtr();
    if (NULL == IEvxa) return;
    evxaTester::CevxaTester* pTester = IEvxa->GetTesterClass();
    if (NULL == pTester) return;

    if(pTester->haveProgramControl())
    {
	pTester->progCtrl()->clearStatus();
        pTester->progCtrl()->notifyGemStateChange(true, false, false, "");
}
}

void cgemCommandProcessor::spoolStateChange(int previousState, int currentState)
{
    CcgemInterface* IEvxa = CcgemInterface::GetInstancePtr();
    if (NULL == IEvxa) return;
    evxaTester::CevxaTester* pTester = IEvxa->GetTesterClass();
    if (NULL == pTester) return;

    if(pTester->haveProgramControl())
    {
	pTester->progCtrl()->clearStatus();
        pTester->progCtrl()->notifyGemStateChange(false, false, true, "");
}
}

void cgemCommandProcessor::processStateChange(int curState, const char* stateStr)
{
    CcgemInterface* IEvxa = CcgemInterface::GetInstancePtr();
    if (NULL == IEvxa) return;
    evxaTester::CevxaTester* pTester = IEvxa->GetTesterClass();
    if (NULL == pTester) return;

    // if(pTester->haveProgramControl())
    //    pTester->progCtrl()->notifyGemStateChange(false, false, false, (stateStr ? stateStr : ""));
}

bool cgemCommandProcessor::displayTerminalMessage(const char *message)
{
    LTXC::Uxi::GemNotifyPublisherSingleton::instance()->GemTerminalMessage(message, -1);
    bool ok = true;
    CcgemInterface* IEvxa = CcgemInterface::GetInstancePtr();
    if (NULL == IEvxa) return false;
    evxaTester::CevxaTester* pTester = IEvxa->GetTesterClass();
    if (NULL == pTester) return false;

#if 1
    // New functionality just merged into enVision, waiting for build
    if(pTester->haveProgramControl())
    {
	pTester->progCtrl()->clearStatus();
        ok = pTester->progCtrl()->notifyGemTerminalMessage((NULL == message ? "" : std::string(message)));
    }
#endif

    return ok;
}


bool cgemCommandProcessor::EvtLotChange(bool isStarted, const std::string& lotID)
{
    if(m_bLockS2F41)
    {
        // It may be not safe to play with nvm if the tester is going to restart (and  kill CGEM)
        return true;
    }

    bool ok = true;
    if (isStarted) 
        OnLOT_START_Done(lotID.c_str());
    else 
        OnLOT_END_Done(true);

    return ok;
}


void cgemCommandProcessor::EvtWaferStart()
{
    logOpStatus("WAFER-START");
}


void cgemCommandProcessor::EvtWaferEnd()
{
    logOpStatus("WAFER-END");
}


bool cgemCommandProcessor::EvtPause(bool isPaused)
{
    if(m_bLockS2F41)
    {
        // It may be not safe to play with nvm if the tester is going to restart (and  kill CGEM)
        return true;
    }

    bool ok = true;

    if (isPaused) 
        OnPAUSE_Done(true);
    else
        OnRESUME_Done(true);

    return ok;
}


void cgemCommandProcessor::EvtStdfCreated(const char* szStdfFile, const char* szStdfWorkingFile)
{
    if(szStdfFile)
        setVariable("GemCurrentSTDF", szStdfFile);

    if(szStdfWorkingFile)
        setVariable("GemCurrentWorkingSTDF", szStdfWorkingFile);

    logOpStatus(g_szSTDF_CREATED);
}


void cgemCommandProcessor::EvtStdfClosed(const char* szStdfFile, const char* szStdfWorkingFile)
{
    if(szStdfFile)
        setVariable("GemCurrentSTDF", szStdfFile);

    if(szStdfWorkingFile)
        setVariable("GemCurrentWorkingSTDF", szStdfWorkingFile);

    logOpStatus(g_szSTDF_CLOSED);
}


// To adjust time 't' to just add the result
// Example:
// {
//    tm t = myTime;
//    tm t_Gem = t + GetGemTimeDifference();
// }
long long  cgemCommandProcessor::GetGemTimeDifference()
{
    // SECS_U8 = unsigned long long
    SECS_U8 localTimeWhenHostSetTime = 0;
    SECS_U8 hostTimeWhenHostSetTime = 0;

    if(getVariable("LocalTimeWhenHostSetTime", &localTimeWhenHostSetTime)
       &&   getVariable("HostTimeWhenHostSetTime", &hostTimeWhenHostSetTime))
    {
        return ((long long)hostTimeWhenHostSetTime - (long long)localTimeWhenHostSetTime);
    }

    return -1;
}


bool cgemCommandProcessor::isTIsupprted()
{
    SECS_U1 isTI_supported = 0;

    if(getVariable("GemSupportTI", &isTI_supported))
    {
        return (isTI_supported != 0);
    }

    return false;
}


void cgemCommandProcessor::EvtPP_UPDATE_Done(int state)
{
    if(m_bPP_SELECTfromIDLE) 
        OnPP_SELECT_Done(m_sTIrecipeID.c_str(), state, true);
    else
        OnPP_UPDATE_Done(state);
}


struct tm* cgemCommandProcessor::GetGemTime(struct tm& buffer, int* pMilliSeconds)
{
    auto now = std::chrono::system_clock::now();
    time_t time = std::chrono::system_clock::to_time_t(now);
    auto timeSinceEpoch = now.time_since_epoch();
    auto remaining = timeSinceEpoch - std::chrono::duration_cast<std::chrono::seconds>(timeSinceEpoch);
    unsigned short remainingMilliseconds = std::chrono::duration_cast<std::chrono::milliseconds>(remaining).count();

    // SECS_U8 = unsigned long long
    SECS_U8 localTimeWhenHostSetTime = 0;
    SECS_U8 hostTimeWhenHostSetTime = 0;

    if(getVariable("LocalTimeWhenHostSetTime", &localTimeWhenHostSetTime)
       &&   getVariable("HostTimeWhenHostSetTime", &hostTimeWhenHostSetTime))
    {
        time_t totalTime = (time_t)(hostTimeWhenHostSetTime + (time - localTimeWhenHostSetTime));
    
        buffer = *localtime(&totalTime);

        if(pMilliSeconds)
        {
            *pMilliSeconds = remainingMilliseconds;
        }

        return &buffer;
    }

    return NULL;
}

//////////////////////////////////////////////////////////////////////////
// =======================================================================
//   cgemEvxaEvent implementation
// =======================================================================


cgemEvxaEvent::cgemEvxaEvent(evtID id, const char* szText)
    : m_pNext(NULL)
    , m_ID(id)
    , m_intParam1(0)
    , m_intParam2(0)
    , m_szText(NULL)
    , m_ptrVal1(NULL)
    , m_ptrVal2(NULL)
{
    if(szText)
    {
        m_szText = (char*)malloc(1 + strlen(szText));
        strcpy(m_szText, szText);
    }
}


cgemEvxaEventCollector* cgemEvxaEventCollector::ms_pThis = NULL;

cgemEvxaEventCollector::cgemEvxaEventCollector()
   : m_pEvtStack(NULL)
{
    cgemASSERT(ms_pThis == NULL);

    ms_pThis = this;
}


cgemEvxaEventCollector::~cgemEvxaEventCollector() noexcept(false)
{
    ms_pThis = NULL;

    try
    {
        // Delete unprocessed events
        if(m_pEvtStack)
        {
            MutexLock lc(m_mutex);

            cgemEvxaEvent* pEvt = NULL;

            while(m_pEvtStack)
            {
                pEvt = m_pEvtStack->GetNext();
                delete m_pEvtStack;
                m_pEvtStack = pEvt;
            }
        }
    }
    catch(SyncErr& SErr)
    {
        throw CGEMErr(SErr.what());   
    }
}


cgemEvxaEvent* cgemEvxaEventCollector::Pop()
{
    cgemEvxaEvent* pEvt = NULL;

    try
    {
        MutexLock lc(m_mutex);

        pEvt = m_pEvtStack;
    
        if(pEvt)
        {
            m_pEvtStack = pEvt->GetNext();

            // Leaving ClearNext() version for reading convenience
            pEvt->ClearNext();
//            pEvt->SetNext(NULL);
        }
    }
    catch(SyncErr& SErr)
    {
        throw CGEMErr(SErr.what());   
    }

    return pEvt;
}


void cgemEvxaEventCollector::Push(cgemEvxaEvent* pEvent)
{
        cgemASSERT(pEvent   &&   NULL == pEvent->GetNext());

    try
    {
        MutexLock lc(m_mutex);

        if(m_pEvtStack == NULL)
        {
            m_pEvtStack = pEvent;
        }
        else
        {
            cgemEvxaEvent* pEvt = m_pEvtStack;
    
            while(pEvt->GetNext())
            {
                pEvt = pEvt->GetNext();
            }

            pEvt->SetNext(pEvent);
        }
    }
    catch(SyncErr& SErr)
    {
        throw CGEMErr(SErr.what());   
    }
}

