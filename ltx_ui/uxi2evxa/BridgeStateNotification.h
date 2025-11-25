#include "uipc/UipcLocalServer.h"
#include "uipc/ServerUpdateCallback.h"
#include "evxa/StateNotification.hxx"

#if UNISON_RELEASE >= 520
#include "evxa/CommandNotification.hxx"
#endif

#include <condition_variable>
#include <vector>
#include <atomic>

#ifndef CLASS_MEMBER_OVERRIDE
#if GCC_VERSION > 40600 || defined(__clang__)
//#define CLASS_MEMBER_OVERRIDE override
#else
#define CLASS_MEMBER_OVERRIDE
#endif
#endif

class BridgeStateNotification : public StateNotification
{
public:
    BridgeStateNotification(const TestheadConnection& testheadConnection);

    void clearProgramUnloaded();
    void clearProgramReady();
    void clearSummaryCompleted();
    void clearLotEnded();
    void clearWaferEnded();
    void clearOpVarSet();
    void clearProgramSaved();

    bool isProgramUnloaded();
    bool isProgramReady();
    bool isSummaryCompleted();
    bool isLotEnded();
    bool isWaferEnded();
    bool isOpVarSet();
    bool isProgramSaved();
    void waitFor(bool (BridgeStateNotification::*predicate)());
    void createProgramServer();
    void resetProgramServer();
    bool programServerUp();
    
    static void staticServerCallback(void* instance, const std::string& service, LTXC::Uipc::ServerChangeType changeType);

private:

    void evtcConnected() CLASS_MEMBER_OVERRIDE;
    void evtcDisconnected() CLASS_MEMBER_OVERRIDE;

    void dlogChange(const EVX_DLOG_STATE state) CLASS_MEMBER_OVERRIDE;
    void expressionChange(const char* expr_obj_name) CLASS_MEMBER_OVERRIDE;
    void expressionChange(const char* expr_obj_name, const char* expr_name, const char* expr_value, int site) CLASS_MEMBER_OVERRIDE;
    void objectChange(const XClientMessageEvent xmsg) CLASS_MEMBER_OVERRIDE;
    void programChange(const EVX_PROGRAM_STATE prog_state, const char* text_message) CLASS_MEMBER_OVERRIDE;
    void modVarChange(const int id, char* value) CLASS_MEMBER_OVERRIDE;
#if UNISON_RELEASE >= 1709
    void programRunDone(const int array_size, int site[], int serial[], int sw_bin[], int hw_bin[], int pass[], EVXA_ULONG dsp_status) CLASS_MEMBER_OVERRIDE;
#else
    void programRunDone(const int array_size, int site[], int serial[], int sw_bin[], int hw_bin[], int pass[], unsigned long dsp_status) CLASS_MEMBER_OVERRIDE;
#endif
    void restartTester(void) CLASS_MEMBER_OVERRIDE;
    void streamChange(void) CLASS_MEMBER_OVERRIDE;
    void tcBooting(void) CLASS_MEMBER_OVERRIDE;
    void testerReady(void) CLASS_MEMBER_OVERRIDE;
#if UNISON_RELEASE >= 1709
    void alarmChange(const EVX_ALARM_STATE alarm_state, const ALARM_TYPE alarm_type, const EVXA_LONG time_occurred, const char* description) CLASS_MEMBER_OVERRIDE;
#else
    void alarmChange(const EVX_ALARM_STATE alarm_state, const ALARM_TYPE alarm_type, const long time_occurred, const char* description) CLASS_MEMBER_OVERRIDE;
#endif
    void testerStateChange(const EVX_TESTER_STATE tester_state) CLASS_MEMBER_OVERRIDE;
    void waferChange(const EVX_WAFER_STATE wafer_state, const char* wafer_id) CLASS_MEMBER_OVERRIDE;
    void lotChange(const EVX_LOT_STATE lot_state, const char* lot_id) CLASS_MEMBER_OVERRIDE;
    void testerDisconnect() CLASS_MEMBER_OVERRIDE;
    void siteEnable(unsigned int siteNumber) CLASS_MEMBER_OVERRIDE;
    void siteDisable(unsigned int siteNumber) CLASS_MEMBER_OVERRIDE;
    void sitesReady(unsigned int numberOfSites, unsigned int* sites) CLASS_MEMBER_OVERRIDE;
    void deviceStart(unsigned int siteNumber) CLASS_MEMBER_OVERRIDE;
    void deviceEnd(const DmdDeviceResultRecord& deviceResult) CLASS_MEMBER_OVERRIDE;
    void selectedSitesChange(int overallMaxSite, std::vector<int> moduleSelectedSitesList) CLASS_MEMBER_OVERRIDE;
    void selectedSitesChangeWithModule(int overallMaxSite, std::vector<int> moduleSelectedSitesList, int iModule) CLASS_MEMBER_OVERRIDE;
    void loadedSitesChange(int overallMaxSite, std::vector<int> moduleLoadedSitesList) CLASS_MEMBER_OVERRIDE;
    void loadedSitesChangeWithModule(int overallMaxSite, std::vector<int> moduleLoadedSitesList, int iModule) CLASS_MEMBER_OVERRIDE;
#if UNISON_RELEASE >= 420
    void testerMessage(const EVX_TESTER_MESSAGE_TYPE msg_type, const char* msg_txt) CLASS_MEMBER_OVERRIDE;
#endif // ENVISION
    void datalogChange(const EVX_DATALOG_STATE state, const char* datalogType, const char* identifier, const char* interim) CLASS_MEMBER_OVERRIDE;

private:
    std::mutex              mtx;
    std::condition_variable cv;
    std::atomic<bool>       inReset;

    std::unique_ptr<LTXC::Uipc::LocalServer> programServer;
    bool                                     programUnloaded;
    bool                                     programReady;
    bool                                     summaryCompleted;
    bool                                     lotEnded;
    bool                                     waferEnded;
    bool                                     opvarSet;
    bool                                     programSaved;
};

