#pragma once
#include <evxa/StateNotification.hxx>
#include <thread>
#include <atomic>
#include <mutex>
#include <map>
#include <set>
#include <condition_variable>
#include <iostream>
#include <chrono>
#include "unistd.h"
#include <algorithm>

enum class StateCallbackFlag
{
    NoFlag = -1,
    dlogChange,
    expressionChange,
    objectChange,
    programChange,
    modVarChange,
    programRunDone,
    restartTester,
    evtcDisconnected,
    evtcConnected,
    streamChange,
    tcBooting,
    testerReady,
    gemRunning,
    alarmChange,
    testerStateChange,
    waferChange,
    lotChange,
    testerDisconnect,
    siteEnable,
    siteDisable,
    sitesReady,
    deviceStart,
    deviceEnd,
    gemControlModeChange,
    selectedSitesChange,
    selectedSitesChangeWithModule,
    loadedSitesChange,
    loadedSitesChangeWithModule,
    testerMessage,
    gemStateChange,
    gemTerminalMessage,
    recipeDecode,
    decodedRecipe,
    recipeStatus,
    datalogChange
};

//---- State Notification Class --------------------------------
class BasicStateNotification : public StateNotification
{
public:
    BasicStateNotification(const TestheadConnection& thc);
    virtual ~BasicStateNotification();

    void clear()
    {
        std::lock_guard<std::mutex> lock(mtx);
        flagsReceived.clear();
        progStates.clear();
    }
    bool haveFlag(StateCallbackFlag flag)
    {
        std::lock_guard<std::mutex> lock(mtx);
        return (flagsReceived.count(flag) != 0);
    }
    // Wait for flag and optional message.
    bool waitFor(StateCallbackFlag flag, std::string message = "", int timeout = 5000) // timeout in milliseconds
    {
        std::unique_lock<std::mutex> lock(mtx);

        int timeoutCount = timeout / 100;
        // Continue while conditions have not been met and timeout is not reached.
        while (((flagsReceived.count(flag) == 0) ||                     // flag has not been received
                (!message.empty() && lastMessage[flag] != message))
               &&              // message is not empty and doesn't match last message
                --timeoutCount)                                        // timeout has not been met
                {
            condVar.wait_for(lock, std::chrono::milliseconds(100), [] { return false; });
                }
        return (flagsReceived.count(flag) != 0 && (message.empty() || lastMessage[flag] == message));
    }

    std::string getLastMessage(StateCallbackFlag flag)
    {
        std::lock_guard<std::mutex> lock(mtx);
        return lastMessage[flag];
    }

    void printFlags()
    {
        std::cout << "Flags: ";
        for (auto flag : flagsReceived)
        {
            std::cout << StateCallbackFlagToString[flag];
            if (!lastMessage[flag].empty())
                std::cout << " (" << lastMessage[flag] << ")";
            std::cout << ", ";
        }
        std::cout << std::endl;
    }

    bool waitFor(const EVX_PROGRAM_STATE state, int timeout = 5000) // timeout in milliseconds
    {
        std::unique_lock<std::mutex> lock(mtx);

        int timeoutCount = timeout / 100;
        while ((flagsReceived.count(StateCallbackFlag::programChange) == 0 || std::find(progStates.begin(), progStates.end(), state) == progStates.end()) && --timeoutCount)
            condVar.wait_for(lock, std::chrono::milliseconds(100), [] { return false; });
        return (timeoutCount > 0);
    }

    void printProgStates()
    {
        std::cout << "ProgStates: " << std::endl;
        for (auto state : progStates)
            std::cout << ProgStateToString[state] << std::endl;
    }

    //The following function dlogChange()  is called when an EVX_DLOG_CHANGE
    //notification is generated.
    virtual void dlogChange(const EVX_DLOG_STATE state) override { messageReceived(StateCallbackFlag::dlogChange); }

    //the following function expressionChange() is called when an
    //EVX_EXPRESSION_CHANGE notification is generated. expr_obj_name
    //provides the name of the exression object that changed. the
    //optool and other processes can use the default value if
    //only concerned with the optool's production panel system variables
    virtual void expressionChange(const char* expr_obj_name = NULL) override { messageReceived(StateCallbackFlag::expressionChange); }
    // Like the above function except that in addition to the expression
    // object name, the expression's name, value in string format and site
    // number are also provided.  Note: expr_obj_name, expr_name and expr_value
    // could be a NULL pointer.  The application must validate these inputs
    // before use!
    virtual void expressionChange(const char* expr_obj_name, const char* expr_name,
                                  const char* expr_value, int site) override { messageReceived(StateCallbackFlag::expressionChange, expr_name ?: ""); }

    //The following function objectChange()  is called when an EVX_OBJECT_CHANGE
    //notification is generated. The structure 	XClientMessageEvent is to be used
    //only by the LTX Envision++ internal software. This structure is not useful
    //to the customers. When this notification is generated, customers' programs
    //need to update all of the registered objects and expresions using the  Access
    //Library APIs.
    virtual void objectChange(const XClientMessageEvent xmsg) override { messageReceived(StateCallbackFlag::objectChange); }

    //The following function programChange() is called when an EVX_PROGRAM_CHANGE state notification
    //is generated. Argument prog_state defines the exact nature of the change, argument
    //text_message is some useful text message passed along by the process that
    //generated the notification, possibly the name of the test program
    virtual void programChange(const EVX_PROGRAM_STATE prog_state, const char* text_message) override { messageReceived(StateCallbackFlag::programChange, prog_state, text_message ?: ""); }

    //This function implements update mode variables which are also operator
    //variables, these include Operator, LofId, SublotId
    virtual void modVarChange(const int id, char* value) override { messageReceived(StateCallbackFlag::modVarChange); }

    //The following function programRunDone() is called when an EVX_PROGRAM_RUN_DONE
    //notification is generated. Argument array_size defines the size of the int array
    //data that are also passed along. The data site contains the array of site numbers,
    //serial is the array of serial numbers, sw_bin is the array of software bins, hw_bin is the
    //array of the hardware bins and the argument pass is an array containing pass/fail
    //information, 0=FAIL, 1=PASS.
    virtual void programRunDone(const int array_size, int site[], int serial[], int sw_bin[],
                                int hw_bin[], int pass[], EVXA_ULONG dsp_status = 0) override { messageReceived(StateCallbackFlag::programRunDone); }

    //The following function restartTester() is called when the tester is restarted
    //and is sent to all processes registered for at least one notification
    virtual void restartTester(void) override { messageReceived(StateCallbackFlag::restartTester); }

    // The following function evtcDisconnected() is called when the evtc process gets
    // disconnected from the tester for whatever reason (Eg. crashed, killed, or exited)
    virtual void evtcDisconnected(void) override { messageReceived(StateCallbackFlag::evtcDisconnected); }

    // The following function evtcConnected() is called when the evtc process gets
    // connected to the tester (usually after a disconnect).
    virtual void evtcConnected(void) override { messageReceived(StateCallbackFlag::evtcConnected); }

    //The following function streamChange()  is called when an EVX_STREAM_CHANGE
    //notification is generated.
    virtual void streamChange(void) override { messageReceived(StateCallbackFlag::streamChange); }

    //The following function tcBooting()  is called when an EVX_TC_BOOTING
    //notification is generated.
    virtual void tcBooting(void) override { messageReceived(StateCallbackFlag::tcBooting); }

    //The following function testerReady()  is called when an EVX_TESTER_READY
    //notification is generated.
    virtual void testerReady(void) override { messageReceived(StateCallbackFlag::testerReady); }

    //The following function gemRunning() is called when an EVX_GEM_RUNNING
    //notification is generated.
    virtual void gemRunning(void) override { messageReceived(StateCallbackFlag::gemRunning); }

    //The following function alarmChange() is called when an EVX_ALARM_CHANGE
    //notification is generated.
    virtual void alarmChange(const EVX_ALARM_STATE alarm_state, const ALARM_TYPE alarm_type,
                             EVXA_LONG time_occurred, const char* description = NULL) override { messageReceived(StateCallbackFlag::alarmChange, description ?: ""); }

    //The following fuction testerStateChange() is called when an EVX_TESTER_STATE_CHANGE
    //notification is generated.
    virtual void testerStateChange(const EVX_TESTER_STATE tester_state) override { messageReceived(StateCallbackFlag::testerStateChange); }

    //The following function waferChange() is called when an EVX_WAFER_CHANGE
    //notification is generated.
    virtual void waferChange(const EVX_WAFER_STATE wafer_state, const char* wafer_id) override { messageReceived(StateCallbackFlag::waferChange, wafer_id ?: ""); }

    //The following function lotChange() is called when an EVX_LOT_CHANGE
    //notification is generated.
    virtual void lotChange(const EVX_LOT_STATE lot_state, const char* lot_id) override { messageReceived(StateCallbackFlag::lotChange, lot_id ?: ""); }

    //The following function testerDisconnect() is called when .....
    //notification is generated.
    virtual void testerDisconnect() override { messageReceived(StateCallbackFlag::testerDisconnect); }

    virtual void siteEnable(unsigned int siteNumber) override { messageReceived(StateCallbackFlag::siteEnable); }
    virtual void siteDisable(unsigned int siteNumber) override { messageReceived(StateCallbackFlag::siteDisable); }

    virtual void sitesReady(unsigned int numberOfSites, unsigned int* sites) override { messageReceived(StateCallbackFlag::sitesReady); }

    virtual void deviceStart(unsigned int siteNumber) override { messageReceived(StateCallbackFlag::deviceStart); }
    virtual void deviceEnd(const DmdDeviceResultRecord& deviceResult) override { messageReceived(StateCallbackFlag::deviceEnd); }

    virtual void gemControlModeChange(GemControlMode newMode) override { messageReceived(StateCallbackFlag::gemControlModeChange); }

    // selectedSitesChange() is called when an EVX_SELECTED_SITES_CHANGE
    // notification is generated.
    virtual void selectedSitesChange(int overallMaxSite, std::vector<int> moduleSelectedSitesList) override { messageReceived(StateCallbackFlag::selectedSitesChange); }
    virtual void selectedSitesChangeWithModule(int overallMaxSite, std::vector<int> moduleSelectedSitesList, int iModule) override { messageReceived(StateCallbackFlag::selectedSitesChangeWithModule); }
    // loadedSitesChange() is called when an EVX_LOADED_SITES_CHANGE
    // notification is generated.
    virtual void loadedSitesChange(int overallMaxSite, std::vector<int> moduleLoadedSitesList) override { messageReceived(StateCallbackFlag::loadedSitesChange); }
    virtual void loadedSitesChangeWithModule(int overallMaxSite, std::vector<int> moduleLoadedSitesList, int iModule) override { messageReceived(StateCallbackFlag::loadedSitesChangeWithModule); }

    virtual void testerMessage(const EVX_TESTER_MESSAGE_TYPE msg_type, const char* text_msg) override { messageReceived(StateCallbackFlag::testerMessage); }

    //The following function gemStateChange() is called when an EVX_GEM_STATE_CHANGE
    //notification is generated.
    virtual void gemStateChange(const bool linkState, const bool controlState, const bool spoolState, const char* text_msg) override { messageReceived(StateCallbackFlag::gemStateChange, text_msg ?: ""); }

    //The following function gemStateChange() is called when an EVX_GEM_TERMINAL_MESSAGE
    //notification is generated.
    virtual void gemTerminalMessage(const char* pcMessage) override { messageReceived(StateCallbackFlag::gemTerminalMessage, pcMessage ?: ""); }

    //The following function recipeDecode() is called when an EVX_RECIPE_DECODE
    //notification is generated.
    // Depricated DO NOT USE
    virtual void recipeDecode(const char* ext_text, const char* recipe_text) override { messageReceived(StateCallbackFlag::recipeDecode); } // Depricated DO NOT USE

    //The following function decodedRecipe() is called when an EVX_DECODED_RECIPE
    //notification is generated.
    // Depricated DO NOT USE
    virtual void decodedRecipe(const char* prog_name) override { messageReceived(StateCallbackFlag::decodedRecipe); } // Depricated DO NOT USE

    //The following function recipeStatus() is called when an EVX_RECIPE_STATUS
    //notification is generated.
    // Depricated DO NOT USE
    virtual void recipeStatus(const char* status_text) override { messageReceived(StateCallbackFlag::recipeStatus); } // Depricated DO NOT USE

    //The following function datalogChange() is called when an EVX_DATALOG_CHANGE
    //notification is generated.
    // datalogType is a string "STDF"
    // identifier is the name of the file.
    // interim is the name of the file while it is open such as name.std.open.
    virtual void datalogChange(const EVX_DATALOG_STATE state, const char* datalogType, const char* identifier, const char* interim) override { messageReceived(StateCallbackFlag::datalogChange); }

    bool Connect();

    void stopReconnect();

    bool connected() { return isConnected; }

private:
    std::shared_ptr<std::thread>             stateNotificationThread;
    std::atomic<bool>                        exitLoop;
    std::atomic<bool>                        reconnect;
    void                                     stateNotificationMainLoop();
    void                                     stateNotificationSignalStop();
    std::mutex                               mtx;
    std::condition_variable                  condVar;
    std::set<StateCallbackFlag>              flagsReceived;
    std::map<StateCallbackFlag, std::string> lastMessage;
    std::atomic<bool>                               isConnected;
    static std::map<StateCallbackFlag, std::string> StateCallbackFlagToString;
    static std::map<EVX_PROGRAM_STATE, std::string> ProgStateToString;
    std::vector<EVX_PROGRAM_STATE>                  progStates; // program states from progrmChanged()

    void messageReceived(StateCallbackFlag flag, std::string&& Message = "")
    {
        std::lock_guard<std::mutex> lck(mtx);
        flagsReceived.insert(flag);
        lastMessage[flag] = Message;
        condVar.notify_one();
    }

    void messageReceived(StateCallbackFlag flag, const EVX_PROGRAM_STATE prog_state, std::string&& Message)
    {
        std::lock_guard<std::mutex> lck(mtx);
        flagsReceived.insert(flag);
        lastMessage[flag] = Message;
        progStates.push_back(prog_state);
        condVar.notify_one();
    }
};