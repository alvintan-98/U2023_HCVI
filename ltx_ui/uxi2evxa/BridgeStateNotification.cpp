#include "common.h"
#include "BridgeStateNotification.h"
#include "DatalogManagerImpl.h"
#include "ExternalEquipmentManagerImpl.h"
#include "ObjectsImpl.h"
#include "ProductionImpl.h"
#include "ProgramSessionImpl.h"
#include "ProfilerImpl.h"
#include "StatePublisherImpl.h"
#include "ErrorPublisherImpl.h"
#include "ProgramEventsPublisherImpl.h"
#include "uipc/ServerUpdateCallback.h"
#include <iostream>

using namespace std;
using namespace LTXC;


extern StatePublisherImpl* statePublisher;
extern ErrorPublisherImpl* errorPublisher;


const char* programStateNames[MAX_EVX_PROGRAM_STATE] = {
    "EVX_PROGRAM_LOADING",
    "EVX_SESSION_STARTING",
    "EVX_CADENCE_LOADING",
    "EVX_ENVISION_LOADING",
    "EVX_CADENCE_LOADED",
    "EVX_ENVISION_LOADED",
    "EVX_PROGRAM_LOADED",
    "EVX_PROGRAM_UNLOADED",
    "EVX_PROGRAM_SAVING",
    "EVX_CADENCE_SAVING",
    "EVX_ENVISION_SAVING",
    "EVX_PROGRAM_SAVED",
    "EVX_PROGRAM_UNLOADING",
    "EVX_PROGRAM_LOAD_FAILED",
    "EVX_PROGRAM_NAME_CHANGED",
    "EVX_PROGRAM_PATHNAME_CHANGED",
    "EVX_PROGRAM_START",
    "EVX_PROGRAM_RESET",
    "EVX_PROGRAM_RESET_DONE",
    "EVX_PROGRAM_CALIBRATING",
    "EVX_PROGRAM_PATLOADING",
    "EVX_PROGRAM_CALFILE_LOAD",
    "EVX_PROGRAM_CALFILE_SAVE",
    "EVX_PROGRAM_TRANSLATING",
    "EVX_PROGRAM_RESOLVING",
    "EVX_PROGRAM_EIM_CHANGE",
    "EVX_ENVISION_DLOG_CHANGE",
    "EVX_PROGRAM_OVERRIDE_CHANGE",
    "EVX_PROGRAM_BREAK_CHANGE",
    "EVX_PROGRAM_TRACE_CHANGE",
    "EVX_PROGRAM_CALIBRATING_DONE",
    "EVX_PROGRAM_TRANSFER_PROFILE",
    "EVX_PROGRAM_READY",
    "EVX_PROGRAM_RUNNING",
    "EVX_USER_DEFINED",
    "EVX_PROGRAM_LOAD_CONT",
    "EVX_PROGRAM_VALIDATING",
    "EVX_PROGRAM_ON_DEMAND_CONT",
    "EVX_PROGRAM_ON_LOAD_CONT",
    "EVX_PROGRAM_SAVE_CONT",
    "EVX_PROGRAM_OVERLAY_CONT",
    "EVX_AT_CADENCE_BREAKPOINT",
    "EVX_AT_EVX_BREAKPOINT",
    "EVX_SUMMARY_COMPLETE",
    "EVX_ENVISION_UNLOADED",
    "EVX_PROGRAM_OPERATOR_CHANGE",
    "EVX_PROGRAM_LOT_ID_CHANGE",
    "EVX_PROGRAM_SUBLOT_ID_CHANGE",
    "EVX_PROGRAM_WAIT_DATA	",
    "EVX_PROGRAM_BEGIN_CALIBRATION",
    "EVX_POWER_FAULT",
#if UNISON_RELEASE >= 420
    "EVX_PROGRAM_CAD",
    "EVX_PROGRAM_UTL",
    "EVX_PROGRAM_LIBCOMPILING",
    "EVX_PROGRAM_LIBCOMPILED",
    "EVX_PROGRAM_ROBOT_CHANGE",
    "EVX_PROGRAM_NONE",
    "DMD_PROGRAM_RUN_STOPPING",
    "DMD_PROGRAM_RUN_STOPPED",
    "DMD_PROGRAM_RUN_PAUSING",
    "DMD_PROGRAM_RUN_ERROR",
    "EVX_PROGRAM_SET_OPVAR_DONE",
#if UNISON_RELEASE >= 510
    "EVX_PROGRAM_PATCOMPILING",
    "EVX_PROGRAM_PATCOMPILED",
#if UNISON_RELEASE >= 520
    "EVX_PROGRAM_WAFER_START",
    "EVX_PROGRAM_WAFER_END",
    "EVX_PROGRAM_LOT_START",
    "EVX_PROGRAM_LOT_END",
#endif //
#endif //
#endif //

#if UNISON_RELEASE >= 520
    "EVX_PROGRAM_ABORT_LOAD"
#endif // 520
};

// This will be called if utlrt goes away so that we can unpublish the UxiProgramServer
void BridgeStateNotification::staticServerCallback(void* instance, const string& service, LTXC::Uipc::ServerChangeType changeType)
{
    if ((service == "UbiServer" || service == "TcsProgramServer") && changeType == Uipc::ServerChangeType::Destroyed)
        static_cast<BridgeStateNotification*>(instance)->resetProgramServer();
}

BridgeStateNotification::BridgeStateNotification(const TestheadConnection& testheadConnection)
    : StateNotification(testheadConnection)
    , programUnloaded(false)
    , programReady(false)
    , summaryCompleted(false)
    , lotEnded(false)
    , waferEnded(false)
    , opvarSet(false)
    , programSaved(false)
    , inReset(false)
{
}


void BridgeStateNotification::clearProgramUnloaded()
{
    lock_guard<mutex> lck(mtx);
    programUnloaded = false;
}


void BridgeStateNotification::clearProgramReady()
{
    lock_guard<mutex> lck(mtx);
    programReady = false;
}


void BridgeStateNotification::clearSummaryCompleted()
{
    lock_guard<mutex> lck(mtx);
    summaryCompleted = false;
}


void BridgeStateNotification::clearLotEnded()
{
    lock_guard<mutex> lck(mtx);
    lotEnded = false;
}


void BridgeStateNotification::clearWaferEnded()
{
    lock_guard<mutex> lck(mtx);
    waferEnded = false;
}

void BridgeStateNotification::clearOpVarSet()
{
    lock_guard<mutex> lck(mtx);
    opvarSet = false;
}

void BridgeStateNotification::clearProgramSaved()
{
    lock_guard<mutex> lck(mtx);
    programSaved = false;
}


bool BridgeStateNotification::isProgramUnloaded()
{
    return programUnloaded;
}


bool BridgeStateNotification::isProgramReady()
{
    return programReady;
}

bool BridgeStateNotification::isSummaryCompleted()
{
    return summaryCompleted;
}

bool BridgeStateNotification::isLotEnded()
{
    return lotEnded;
}

bool BridgeStateNotification::isWaferEnded()
{
    return waferEnded;
}

bool BridgeStateNotification::isOpVarSet()
{
    return opvarSet;
}

bool BridgeStateNotification::isProgramSaved()
{
    return programSaved;
}

void BridgeStateNotification::waitFor(bool (BridgeStateNotification::*predicate)())
{
    unique_lock<mutex> lock(mtx);

    while (!(this->*predicate)())
        cv.wait(lock);
}


void BridgeStateNotification::createProgramServer()
{
    unique_lock<mutex> lock(mtx);
    if (programServer)
        return;

    programServer.reset(new Uipc::LocalServer);

    programServer->serve(new DatalogManagerImpl, "DatalogManager");
    programServer->serve(new ExternalEquipmentManagerImpl, "ExternalEquipmentManager");
    programServer->serve(new ProductionImpl, "Production");
    programServer->serve(new ProfilerImpl, "Profiler");
    programServer->serve(new ProgramSessionImpl, "ProgramSession");
    programServer->serve(new ObjectsImpl, "Objects");

    if (ProgramEventsRemoteServerConnection::instance()->haveConnection())
    {
        ProgramEventsPublisherImpl* publisher = new ProgramEventsPublisherImpl();
        ProgramEventsRemoteServerConnection::instance()->getCallback().setPublisher(publisher);
        programServer->serve(publisher, "Uxi::ProgramEventsPublisher");
    }
    programServer->publishService("UxiProgramSession");
}

void BridgeStateNotification::resetProgramServer()
{
    if (!inReset)
    {
        unique_lock<mutex> lock(mtx);
        inReset = true;
        programServer.reset();
        inReset = false;
    }
}

bool BridgeStateNotification::programServerUp()
{
    unique_lock<mutex> lock(mtx);
    return (bool)programServer;
}

void BridgeStateNotification::evtcConnected()
{
}


void BridgeStateNotification::evtcDisconnected()
{
}

void BridgeStateNotification::dlogChange(const EVX_DLOG_STATE state)
{
}

void BridgeStateNotification::expressionChange(const char* expr_obj_name)
{
    //statePublisher->objectChanged(expr_obj_name);
}

void BridgeStateNotification::expressionChange(const char* expr_obj_name, const char* expr_name, const char* expr_value, int site)
{
    string ObjectName      = safeString(expr_obj_name);
    string ExpressionName  = safeString(expr_name);
    string ExpressionValue = safeString(expr_value);

    statePublisher->expressionChanged(ObjectName, ExpressionName, ExpressionValue, site);
}

void BridgeStateNotification::objectChange(const XClientMessageEvent xmsg)
{
}

void BridgeStateNotification::programChange(const EVX_PROGRAM_STATE state,
                                            const char*             text)
{
    switch (state)
    {
    case EVX_PROGRAM_LOADING:
        //???
        // If AbortLoad is starting just after EVX_PROGRAM_LOADING
        // then  EVX_PROGRAM_UNLOADED does not genereated
        //
        //        statePublisher->programLoading(text);
        break;
    case EVX_SESSION_STARTING:
        break;
    case EVX_CADENCE_LOADING:
        break;
    case EVX_ENVISION_LOADING:
        statePublisher->programLoading(text);
        createProgramServer();
        break;
    case EVX_CADENCE_LOADED:
        break;
    case EVX_ENVISION_LOADED:
        break;
    case EVX_PROGRAM_LOADED:
        registerObject("TestProgData");
        statePublisher->programLoaded(text);
        break;
    case EVX_PROGRAM_UNLOADED: {
        lock_guard<std::mutex> lck(mtx);
        programUnloaded = true;
        statePublisher->programUnloaded();
    } // Can deadlock on shutdown if we hold the lock when calling reset. The reset waits on join and other thread needs the lock.
        resetProgramServer();
        break;
    case EVX_PROGRAM_SAVING:
        statePublisher->programSaving();
        break;
    case EVX_CADENCE_SAVING:
        break;
    case EVX_ENVISION_SAVING:
        break;
    case EVX_PROGRAM_SAVED: {
        lock_guard<std::mutex> lck(mtx);
        statePublisher->programSaved(text);
        programSaved = true;
    }
    break;
    case EVX_PROGRAM_UNLOADING:
        statePublisher->programUnloading();
        break;
    case EVX_PROGRAM_LOAD_FAILED:
        statePublisher->programLoadFailed(text);
        break;
    case EVX_PROGRAM_NAME_CHANGED:
        break;
    case EVX_PROGRAM_PATHNAME_CHANGED:
        break;
    case EVX_PROGRAM_START:
        statePublisher->programStarting(text);
        break;
    case EVX_PROGRAM_RESET:
        statePublisher->programResetting();
        break;
    case EVX_PROGRAM_RESET_DONE:
        statePublisher->programResetDone();
        break;
    case EVX_PROGRAM_CALIBRATING:
        statePublisher->focusCalibrating();
        break;
    case EVX_PROGRAM_PATLOADING:
        statePublisher->patternLoading();
        break;
    case EVX_PROGRAM_CALFILE_LOAD:
        break;
    case EVX_PROGRAM_CALFILE_SAVE:
        break;
    case EVX_PROGRAM_TRANSLATING:
        break;
    case EVX_PROGRAM_RESOLVING:
        statePublisher->resolvingTiming();
        break;
    case EVX_PROGRAM_EIM_CHANGE:
        break;
    case EVX_ENVISION_DLOG_CHANGE:
        {
            LTXC::Uxi::DatalogFilter filter = LTXC::Uxi::DatalogFilter::Clear; // default state, means we don't know
            if (text)
            {
                if (strcmp(text, "FilterOn") == 0)
                    filter = LTXC::Uxi::DatalogFilter::On;
                else if (strcmp(text, "FilterOff") == 0)
                    filter = LTXC::Uxi::DatalogFilter::Off;
                else if (strcmp(text, "FailOnly") == 0)
                    filter = LTXC::Uxi::DatalogFilter::Fail;
                else if (strcmp(text, "AsTriggered") == 0)
                    filter = LTXC::Uxi::DatalogFilter::Trigger;
                else if (strcmp(text, "FuncPattern") == 0)
                    filter = LTXC::Uxi::DatalogFilter::FailFunPat;
                else if (strcmp(text, "FuncWaveform") == 0)
                    filter = LTXC::Uxi::DatalogFilter::FailFunWave;
            }
            statePublisher->datalogFilterChanged(filter);
        }
        break;
    case EVX_PROGRAM_OVERRIDE_CHANGE:
        statePublisher->datalogFailOverrideFilterChanged();
        break;
    case EVX_PROGRAM_BREAK_CHANGE:
        statePublisher->breakpointChanged();
        break;
    case EVX_PROGRAM_CALIBRATING_DONE:
        statePublisher->focusCalibrationDone();
        break;
    case EVX_PROGRAM_TRANSFER_PROFILE:
        statePublisher->transferProfile();
        break;
    case EVX_PROGRAM_READY: {
        lock_guard<std::mutex> lck(mtx);
        programReady = true;
    }
        statePublisher->programReady();
        break;
    case EVX_PROGRAM_RUNNING:
        statePublisher->programRunning();
        break;
    case EVX_USER_DEFINED:
        break;
    case EVX_PROGRAM_LOAD_CONT:
        statePublisher->programLoadContinuing(text);
        break;
    case EVX_PROGRAM_VALIDATING:
        statePublisher->programValidating();
        break;
    case EVX_PROGRAM_ON_DEMAND_CONT:
        statePublisher->patternLoadingOnDemand(text); //???
        break;
    case EVX_PROGRAM_ON_LOAD_CONT:
        statePublisher->patternLoadContinuing(text); //???
        break;
    case EVX_PROGRAM_SAVE_CONT:
        statePublisher->programSaveContinuing(text);
        break;
    case EVX_PROGRAM_OVERLAY_CONT:
        statePublisher->programOverlayContinuing(text);
        break;
    case EVX_AT_CADENCE_BREAKPOINT:
        break;
    case EVX_AT_EVX_BREAKPOINT:
        statePublisher->atBreakpoint(text);
        break;
    case EVX_SUMMARY_COMPLETE: {
        lock_guard<std::mutex> lck(mtx);
        summaryCompleted = true;
    }
        statePublisher->summaryCompleted();
        break;
    case EVX_ENVISION_UNLOADED:
        break;
    case EVX_PROGRAM_OPERATOR_CHANGE:
        statePublisher->operatorChanged(text);
        break;
    case EVX_PROGRAM_LOT_ID_CHANGE:
        statePublisher->lotIdChanged(text);
        break;
    case EVX_PROGRAM_SUBLOT_ID_CHANGE:
        statePublisher->sublotIdChanged(text);
        break;
    case EVX_PROGRAM_WAIT_DATA:
        statePublisher->waitData();
        break;
    case EVX_PROGRAM_BEGIN_CALIBRATION:
        statePublisher->focusCalibrationBeginning();
        break;
    case EVX_POWER_FAULT:
        statePublisher->powerFault(text);
        break;
#if UNISON_RELEASE >= 420
    case EVX_PROGRAM_CAD:
        break;
    case EVX_PROGRAM_UTL:
        break;
    case EVX_PROGRAM_LIBCOMPILING:
        statePublisher->libraryCompiling();
        break;
    case EVX_PROGRAM_LIBCOMPILED:
        statePublisher->libraryCompiled();
        break;
    case EVX_PROGRAM_ROBOT_CHANGE:
        statePublisher->robotChanged(text);
        break;
    case EVX_PROGRAM_NONE:
        break;
    case EVX_PROGRAM_SET_OPVAR_DONE: {
        lock_guard<std::mutex> lck(mtx);
        opvarSet = true;
    }
        statePublisher->opVarSet();
        break;
#if UNISON_RELEASE >= 510
    case EVX_PROGRAM_PATCOMPILING:
        statePublisher->patternCompiling();
        break;
    case EVX_PROGRAM_PATCOMPILED:
        statePublisher->patternCompiled();
        break;
#if UNISON_RELEASE >= 520
    case EVX_PROGRAM_WAFER_START:
        break;
    case EVX_PROGRAM_WAFER_END:
        break;
    case EVX_PROGRAM_LOT_START:
        break;
    case EVX_PROGRAM_LOT_END:
        break;
#endif // 520
#endif // 430
#endif // 420cgmake executable -f Makefile.u4.3.0.mk

#if UNISON_RELEASE >= 520
    case EVX_PROGRAM_ABORT_LOAD:
        statePublisher->programLoadAborted(text);
        break;
#endif // !!defined(UNISON_4_2_0) && !defined(UNISON_4_3_0) && !defined(UNISON_5_1)

    default:
        // Ignore other notifications.
        break;
    }
    lock_guard<std::mutex> lck(mtx);
    cv.notify_one();
}

void BridgeStateNotification::modVarChange(const int id, char* value)
{
}

void BridgeStateNotification::programRunDone(const int array_size,
                                             int site[], int serial[],
                                             int swbin[], int hwbin[],
                                             int pass[], LWORD dsp_status)
{
    vector<LTXC::Uxi::SiteResult> sites(array_size);
    for (int i = 0; i < array_size; ++i)
    {
        sites[i].site    = site[i];
        sites[i].serial  = serial[i];
        sites[i].softBin = swbin[i];
        sites[i].hardBin = hwbin[i];
        switch(pass[i]) {
        case -1: sites[i].pass = LTXC::Uxi::SitePass::Untested; break;
        case 0: sites[i].pass = LTXC::Uxi::SitePass::Fail; break;
        case 1: sites[i].pass = LTXC::Uxi::SitePass::Pass; break;
        default: sites[i].pass = LTXC::Uxi::SitePass::Untested;
        }

    }

    statePublisher->programRunDone(sites);

    delete[] site;
    delete[] serial;
    delete[] swbin;
    delete[] hwbin;
    delete[] pass;
}

void BridgeStateNotification::restartTester()
{
    statePublisher->testerRestarted();
}

void BridgeStateNotification::streamChange(void)
{
    statePublisher->streamChange();
}

void BridgeStateNotification::tcBooting(void)
{
}

void BridgeStateNotification::testerReady()
{
    statePublisher->testerReady();
}

#if UNISON_RELEASE >= 1709
void BridgeStateNotification::alarmChange(const EVX_ALARM_STATE alarm_state, const ALARM_TYPE alarm_type, const EVXA_LONG time_occurred, const char* description)
#else
void BridgeStateNotification::alarmChange(const EVX_ALARM_STATE alarm_state, const ALARM_TYPE alarm_type, const long time_occurred, const char* description)
#endif
{
    if (alarm_state == EVX_ALARM_SET)
        statePublisher->alarmSet(time_occurred, description);
    else // EVX_ALARM_CLEAR or other value
        statePublisher->alarmCleared(time_occurred, description);
}

void BridgeStateNotification::testerStateChange(const EVX_TESTER_STATE state)
{
    LTXC::Uxi::TesterState uxiState = LTXC::Uxi::TesterState::Resumed;
    switch (state)
    {
    case EVX_TESTER_PAUSED: uxiState = LTXC::Uxi::TesterState::Paused; break;
    case EVX_TESTER_RESUMED: uxiState = LTXC::Uxi::TesterState::Resumed; break;
#if UNISON_RELEASE >= 520
    case EVX_TESTER_POLLING_STARTED: uxiState = LTXC::Uxi::TesterState::PollingStarted; break;
    case EVX_TESTER_POLLING_STOPPED: uxiState = LTXC::Uxi::TesterState::PollingStopped; break;
#endif
    default: break;
    }

    statePublisher->testerStateChanged(uxiState);
}

void BridgeStateNotification::waferChange(const EVX_WAFER_STATE wafer_state, const char* wafer_id)
{
    if (wafer_state == EVX_WAFER_START)
        statePublisher->waferStart(wafer_id);
    else // EVX_WAFER_END or other value
    {
        lock_guard<std::mutex> lck(mtx);
        waferEnded = true;
        statePublisher->waferEnd(wafer_id);
    }
}

void BridgeStateNotification::lotChange(const EVX_LOT_STATE lot_state, const char* lot_id)
{
    if (lot_state == EVX_LOT_START)
        statePublisher->lotStart(lot_id);
    else // EVX_LOT_END or other value
    {
        lock_guard<mutex> lck(mtx);
        lotEnded = true;
        statePublisher->lotEnd(lot_id);
    }
}


void BridgeStateNotification::testerDisconnect()
{
}

void BridgeStateNotification::siteEnable(unsigned int siteNumber)
{
}

void BridgeStateNotification::siteDisable(unsigned int siteNumber)
{
}

void BridgeStateNotification::sitesReady(unsigned int numberOfSites, unsigned int* sites)
{
}

void BridgeStateNotification::deviceStart(unsigned int siteNumber)
{
}

void BridgeStateNotification::deviceEnd(const DmdDeviceResultRecord& deviceResult)
{
}

void BridgeStateNotification::selectedSitesChange(int overallMaxSite, vector<int> moduleSelectedSitesList)
{
    statePublisher->selectedSitesChange(overallMaxSite, moduleSelectedSitesList);
}

void BridgeStateNotification::selectedSitesChangeWithModule(int overallMaxSite, vector<int> moduleSelectedSitesList, int iModule)
{
    statePublisher->selectedSitesChangeWithModule(overallMaxSite, moduleSelectedSitesList, iModule);
}

void BridgeStateNotification::loadedSitesChange(int overallMaxSite, vector<int> moduleLoadedSitesList)
{
    statePublisher->loadedSitesChange(overallMaxSite, moduleLoadedSitesList);
}

void BridgeStateNotification::loadedSitesChangeWithModule(int overallMaxSite, vector<int> moduleLoadedSitesList, int iModule)
{
    statePublisher->loadedSitesChangeWithModule(overallMaxSite, moduleLoadedSitesList, iModule);
}

#if UNISON_RELEASE >= 420
void BridgeStateNotification::testerMessage(const EVX_TESTER_MESSAGE_TYPE msg_type, const char* text)
{
    statePublisher->testerMessage(text);
}
#endif // ENVISION

void BridgeStateNotification::datalogChange(const EVX_DATALOG_STATE state, const char* datalogType, const char* identifier, const char* interim)
{
    switch (state)
    {
    case EVX_DATALOG_OPEN:
        statePublisher->datalogFileOpened(datalogType, identifier, interim);
        break;
    case EVX_DATALOG_CLOSE:
        statePublisher->datalogFileClosed(datalogType, identifier, interim);
        break;
    default:
        break;
    }
}

/////////////////////////////////////////////////////////////////////////////
