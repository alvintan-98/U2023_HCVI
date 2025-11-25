#include "StateNotification.h"
#include <iostream>
#include <thread>
#include "string.h"


using namespace std;

std::map<StateCallbackFlag, std::string> BasicStateNotification::StateCallbackFlagToString = {
    {StateCallbackFlag::dlogChange, "dlogChange"},
    {StateCallbackFlag::expressionChange, "expressionChange"},
    {StateCallbackFlag::objectChange, "objectChange"},
    {StateCallbackFlag::programChange, "programChange"},
    {StateCallbackFlag::modVarChange, "modVarChange"},
    {StateCallbackFlag::programRunDone, "programRunDone"},
    {StateCallbackFlag::restartTester, "restartTester"},
    {StateCallbackFlag::evtcDisconnected, "evtcDisconnected"},
    {StateCallbackFlag::evtcConnected, "evtcConnected"},
    {StateCallbackFlag::streamChange, "streamChange"},
    {StateCallbackFlag::tcBooting, "tcBooting"},
    {StateCallbackFlag::testerReady, "testerReady"},
    {StateCallbackFlag::gemRunning, "gemRunning"},
    {StateCallbackFlag::alarmChange, "alarmChange"},
    {StateCallbackFlag::testerStateChange, "testerStateChange"},
    {StateCallbackFlag::waferChange, "waferChange"},
    {StateCallbackFlag::lotChange, "lotChange"},
    {StateCallbackFlag::testerDisconnect, "testerDisconnect"},
    {StateCallbackFlag::siteEnable, "siteEnable"},
    {StateCallbackFlag::siteDisable, "siteDisable"},
    {StateCallbackFlag::sitesReady, "sitesReady"},
    {StateCallbackFlag::deviceStart, "deviceStart"},
    {StateCallbackFlag::deviceEnd, "deviceEnd"},
    {StateCallbackFlag::gemControlModeChange, "gemControlModeChange"},
    {StateCallbackFlag::selectedSitesChange, "selectedSitesChange"},
    {StateCallbackFlag::selectedSitesChangeWithModule, "selectedSitesChangeWithModule"},
    {StateCallbackFlag::loadedSitesChange, "loadedSitesChange"},
    {StateCallbackFlag::loadedSitesChangeWithModule, "loadedSitesChangeWithModule"},
    {StateCallbackFlag::testerMessage, "testerMessage"},
    {StateCallbackFlag::gemStateChange, "gemStateChange"},
    {StateCallbackFlag::gemTerminalMessage, "gemTerminalMessage"},
    {StateCallbackFlag::recipeDecode, "recipeDecode"},
    {StateCallbackFlag::decodedRecipe, "decodedRecipe"},
    {StateCallbackFlag::recipeStatus, "recipeStatus"},
    {StateCallbackFlag::datalogChange, "datalogChange"}};

std::map<EVX_PROGRAM_STATE, std::string> BasicStateNotification::ProgStateToString = {
    {EVX_PROGRAM_LOADING, "EVX_PROGRAM_LOADING"},
    {EVX_SESSION_STARTING, "EVX_SESSION_STARTING"},
    {EVX_CADENCE_LOADING, "EVX_CADENCE_LOADING"},
    {EVX_ENVISION_LOADING, "EVX_ENVISION_LOADING"},
    {EVX_CADENCE_LOADED, "EVX_CADENCE_LOADED"},
    {EVX_ENVISION_LOADED, "EVX_ENVISION_LOADED"},
    {EVX_PROGRAM_LOADED, "EVX_PROGRAM_LOADED"},
    {EVX_PROGRAM_UNLOADED, "EVX_PROGRAM_UNLOADED"},
    {EVX_PROGRAM_SAVING, "EVX_PROGRAM_SAVING"},
    {EVX_CADENCE_SAVING, "EVX_CADENCE_SAVING"},
    {EVX_ENVISION_SAVING, "EVX_ENVISION_SAVING"},
    {EVX_PROGRAM_SAVED, "EVX_PROGRAM_SAVED"},
    {EVX_PROGRAM_UNLOADING, "EVX_PROGRAM_UNLOADING"},
    {EVX_PROGRAM_LOAD_FAILED, "EVX_PROGRAM_LOAD_FAILED"},
    {EVX_PROGRAM_NAME_CHANGED, "EVX_PROGRAM_NAME_CHANGED"},
    {EVX_PROGRAM_PATHNAME_CHANGED, "EVX_PROGRAM_PATHNAME_CHANGED"},
    {EVX_PROGRAM_START, "EVX_PROGRAM_START"},
    {EVX_PROGRAM_RESET, "EVX_PROGRAM_RESET"},
    {EVX_PROGRAM_RESET_DONE, "EVX_PROGRAM_RESET_DONE"},
    {EVX_PROGRAM_CALIBRATING, "EVX_PROGRAM_CALIBRATING"},
    {EVX_PROGRAM_PATLOADING, "EVX_PROGRAM_PATLOADING"},
    {EVX_PROGRAM_CALFILE_LOAD, "EVX_PROGRAM_CALFILE_LOAD"},
    {EVX_PROGRAM_CALFILE_SAVE, "EVX_PROGRAM_CALFILE_SAVE"},
    {EVX_PROGRAM_TRANSLATING, "EVX_PROGRAM_TRANSLATING"},
    {EVX_PROGRAM_RESOLVING, "EVX_PROGRAM_RESOLVING"},
    {EVX_PROGRAM_EIM_CHANGE, "EVX_PROGRAM_EIM_CHANGE"},
    {EVX_ENVISION_DLOG_CHANGE, "EVX_ENVISION_DLOG_CHANGE"},
    {EVX_PROGRAM_OVERRIDE_CHANGE, "EVX_PROGRAM_OVERRIDE_CHANGE"},
    {EVX_PROGRAM_BREAK_CHANGE, "EVX_PROGRAM_BREAK_CHANGE"},
    {EVX_PROGRAM_TRACE_CHANGE, "EVX_PROGRAM_TRACE_CHANGE"},
    {EVX_PROGRAM_CALIBRATING_DONE, "EVX_PROGRAM_CALIBRATING_DONE"},
    {EVX_PROGRAM_TRANSFER_PROFILE, "EVX_PROGRAM_TRANSFER_PROFILE"},
    {EVX_PROGRAM_READY, "EVX_PROGRAM_READY"},
    {EVX_PROGRAM_RUNNING, "EVX_PROGRAM_RUNNING"},
    {EVX_USER_DEFINED, "EVX_USER_DEFINED"},
    {EVX_PROGRAM_LOAD_CONT, "EVX_PROGRAM_LOAD_CONT"},
    {EVX_PROGRAM_VALIDATING, "EVX_PROGRAM_VALIDATING"},
    {EVX_PROGRAM_ON_DEMAND_CONT, "EVX_PROGRAM_ON_DEMAND_CONT"},
    {EVX_PROGRAM_ON_LOAD_CONT, "EVX_PROGRAM_ON_LOAD_CONT"},
    {EVX_PROGRAM_SAVE_CONT, "EVX_PROGRAM_SAVE_CONT"},
    {EVX_PROGRAM_OVERLAY_CONT, "EVX_PROGRAM_OVERLAY_CONT"},
    {EVX_AT_CADENCE_BREAKPOINT, "EVX_AT_CADENCE_BREAKPOINT"},
    {EVX_AT_EVX_BREAKPOINT, "EVX_AT_EVX_BREAKPOINT"},
    {EVX_SUMMARY_COMPLETE, "EVX_SUMMARY_COMPLETE"},
    {EVX_ENVISION_UNLOADED, "EVX_ENVISION_UNLOADED"},
    {EVX_PROGRAM_OPERATOR_CHANGE, "EVX_PROGRAM_OPERATOR_CHANGE"},
    {EVX_PROGRAM_LOT_ID_CHANGE, "EVX_PROGRAM_LOT_ID_CHANGE"},
    {EVX_PROGRAM_SUBLOT_ID_CHANGE, "EVX_PROGRAM_SUBLOT_ID_CHANGE"},
    {EVX_PROGRAM_WAIT_DATA, "EVX_PROGRAM_WAIT_DATA"},
    {EVX_PROGRAM_BEGIN_CALIBRATION, "EVX_PROGRAM_BEGIN_CALIBRATION"},
    {EVX_POWER_FAULT, "EVX_POWER_FAULT"},
    {EVX_PROGRAM_CAD, "EVX_PROGRAM_CAD"},
    {EVX_PROGRAM_UTL, "EVX_PROGRAM_UTL"},
    {EVX_PROGRAM_LIBCOMPILING, "EVX_PROGRAM_LIBCOMPILING"},
    {EVX_PROGRAM_LIBCOMPILED, "EVX_PROGRAM_LIBCOMPILED"},
    {EVX_PROGRAM_ROBOT_CHANGE, "EVX_PROGRAM_ROBOT_CHANGE"},
    {EVX_PROGRAM_NONE, "EVX_PROGRAM_NONE"},
    {DMD_PROGRAM_RUN_STOPPING, "DMD_PROGRAM_RUN_STOPPING"},
    {DMD_PROGRAM_RUN_STOPPED, "DMD_PROGRAM_RUN_STOPPED"},
    {DMD_PROGRAM_RUN_PAUSING, "DMD_PROGRAM_RUN_PAUSING"},
    {DMD_PROGRAM_RUN_ERROR, "DMD_PROGRAM_RUN_ERROR"},
    {EVX_PROGRAM_SET_OPVAR_DONE, "EVX_PROGRAM_SET_OPVAR_DONE"},
    {EVX_PROGRAM_PATCOMPILING, "EVX_PROGRAM_PATCOMPILING"},
    {EVX_PROGRAM_PATCOMPILED, "EVX_PROGRAM_PATCOMPILED"},
    {EVX_PROGRAM_WAFER_START, "EVX_PROGRAM_WAFER_START"},
    {EVX_PROGRAM_WAFER_END, "EVX_PROGRAM_WAFER_END"},
    {EVX_PROGRAM_LOT_START, "EVX_PROGRAM_LOT_START"},
    {EVX_PROGRAM_LOT_END, "EVX_PROGRAM_LOT_END"},
    {EVX_PROGRAM_ABORT_LOAD, "EVX_PROGRAM_ABORT_LOAD"},
    {MAX_EVX_PROGRAM_STATE, "MAX_EVX_PROGRAM_STATE"},
};

BasicStateNotification::BasicStateNotification(const TestheadConnection& thc)
    : StateNotification(thc)
{
    // start server loop in another thread
    stateNotificationThread = std::shared_ptr<std::thread>(new std::thread(&BasicStateNotification::stateNotificationMainLoop, this));
    isConnected = true;
}

BasicStateNotification::~BasicStateNotification()
{
    BasicStateNotification::stateNotificationSignalStop();
    stateNotificationThread->join();
}

bool BasicStateNotification::Connect()
{
    bool rval = true;
    if (reconnectNotification(2, 3) != EVXA::OK)
    {
        cout << "ERROR Connecting to StateNotification: " << getStatusBuffer() << endl;
        rval = false;
    }
    else
    {
        isConnected = true;
        cout << "Successfully connected to StateNotification" << endl;
    }
    return rval;
}

void BasicStateNotification::stateNotificationMainLoop()
{
    exitLoop = false;
    reconnect = true;
    while (!exitLoop)
    {
        fd_set read_fd;
        int    stateSockId = getSocketId();
        FD_ZERO(&read_fd);
        FD_SET(stateSockId, &read_fd);   //add state notifications to select

        int num_fds = stateSockId + 1;

        int num_ready;
        struct timeval timeout;
        timeout.tv_sec = 1;
        timeout.tv_usec = 0;
        if ((num_ready = select(num_fds, &read_fd, NULL, NULL, &timeout)) < 0)
        {
            perror("main_serverLoop select failed ");
        }
        if (num_ready < 0)
            cout << "ERROR: " << strerror(errno) << endl;

        if (isConnected && FD_ISSET(stateSockId, &read_fd))
        {
            if (respond(stateSockId) != EVXA::OK)
            {
                isConnected = false;
                cout << "Error in StateNotification::respond: " << getStatusBuffer() << endl;
                sleep(5); // wait a bit after we lose connection before trying to reconnect
            }
        }
        if (!isConnected && reconnect)
            Connect();
    }
}

void BasicStateNotification::stateNotificationSignalStop()
{
    exitLoop = true;
}

void BasicStateNotification::stopReconnect()
{
    reconnect = false;
}
