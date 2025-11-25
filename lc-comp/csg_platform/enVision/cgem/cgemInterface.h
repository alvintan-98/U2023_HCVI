#ifndef _CGEM_EVXA_HEADER_INCLUDED_

//#include <cmos_curi_platform.h>
#include <evxaTester.h> // Set of helper classes that address tester side access/threading
#include <evxaServer.h> // Set of helper classes that address being an EVXA server tool
//#ifdef _TEST_CGEM_BASE_INCLUDES_
#include "EquipCtrl.h"
//#endif
#include <list>
#include <iostream>
#include <fstream>
#include <stdf.h>
#include <mutex>
#include <condition_variable>
#include <atomic>

void writeToCgemLog(const char *format,...);  // defined in cgemEvxa.cpp

#define VID int


#define CGEM_EVXA_VERSION "0.01"

////////////////////////////////////////

// class CcgemInterface : public evxaTester::ConChangeAPI, public CevxaServer, public curi::utilities::CThreadCallback 
class CcgemInterface : public evxaTester::ConChangeAPI, public CevxaServer {
public:
    class TSEMdataCollector {
        private:
            curi::utilities::CmutexCtrl m_crit;
            std::map<int, unsigned int> m_activeSite;
            std::map<int, unsigned int> m_dutTTime_ms;
            std::map<int, float> m_dutTTime;
            std::map<int, unsigned int> m_serial;
            std::map<int, unsigned int> m_numTests;
            std::map<int, unsigned int> m_status;
            std::map<int, unsigned int> m_hardBin;
            std::map<int, unsigned int> m_softBin;
            std::map<int, bool> m_pass;
            std::map<int, unsigned int> m_retest;
            std::map<int, std::string> m_hardBinName;
            std::map<int, std::string> m_softBinName;
            std::map<int, int> m_xCoOrds;
            std::map<int, int> m_yCoOrds;
            std::map<int, unsigned int> m_lastFailNum;
            std::map<int, std::string> m_lastFailName;
            int m_dutCnt;
            bool m_wafer;
            std::map<int, std::string> m_hBinNames;
            std::map<int, std::string> m_sBinNames;
            bool m_startTriggered;
            bool m_stopTriggered;
            std::list<std::string> m_startTimes;
            std::list<std::string> m_stopTimes;
            int m_nTotalSites;
            int m_nSitesSelected;
            int m_nSelectedSitesCache;
            int m_cntSitesRecordsProcessed;
	    bool m_inTest;

            // if true use I4 instead of U4 for the following variables
            // LastFailTestNumber (DVID Id 2200), NumberOfTests (DVID 2205), HardBinID (DVID 105), SOftBinID (DVID 106)
            // (ST request, SPR 161068)
            bool m_bUseI4forSet1;
            std::map<int, int> m_hardBinI4;
            std::map<int, int> m_softBinI4;
            std::map<int, int> m_numTestsI4;
            std::map<int, int> m_lastFailNumI4;
            
        public:
            TSEMdataCollector() {
            m_dutCnt = 0;
            m_wafer = false;
            m_startTriggered = false;
            m_stopTriggered = false;
            m_nTotalSites = 0;
            m_nSitesSelected = -1;
            m_nSelectedSitesCache = 0;
            m_cntSitesRecordsProcessed = 0;
	    m_inTest = false;
        }
            virtual ~TSEMdataCollector() { clearAll();}

            bool setBinNames(const std::map<int, std::string>& hwBins, const std::map<int, std::string>& swBins);

            bool activateSite(unsigned int site);

            bool setPrr(prr4_data& data);
            bool setBinning(int site, int serialNumber, int hardBin, int softBin, bool pass);

            bool startEvent(bool lot, bool map, bool device);
            bool endEvent(bool lot, bool map, bool device);

            bool inWafer(bool b) {
                curi::utilities::EntryLock<curi::utilities::CmutexCtrl> lockCrit(m_crit);
                m_wafer = b;
                return m_wafer;
            }

            bool lastFail(unsigned int site, unsigned int testNum, const std::string& testTxt);

            void setTotalSitesNumber(int numSites) {  m_nTotalSites = numSites; }
            void setSelectedSitesNumber(int numSites) {  m_nSitesSelected = numSites; }
            void resetDutTestResultValues();
            void InitDutResultsGemVariables();
            void setNumSelectedSitesCache(int numSites) {  curi::utilities::EntryLock<curi::utilities::CmutexCtrl> lockCrit(m_crit); m_nSelectedSitesCache = numSites; }

            void initSet1Type(bool I4orU4) { m_bUseI4forSet1 = I4orU4; }
	    void inTest(bool val) { m_inTest = val; }

        private:
            bool setTime(std::list<std::string>& storeIt);
            bool clearAll(void);
            bool testEot(void);
            bool clear(void);
            bool testUutStart(void);
            bool testUutStop(void);
    };

private:
    class CStdfListener : public evxaTester::Cmonitor {
    private:
        int m_dlogIdx;
        bool  m_running;
        CcgemInterface *m_interface;
        std::string m_fifo;
#ifdef STDF_USE_FD_IN
        int m_tsemStream;
#else
        std::fstream m_tsemStream;
#endif

    private:
        void commonInit(void);
    public:
        CStdfListener() { commonInit(); }
        CStdfListener(CcgemInterface *cb) { commonInit(); m_interface = cb; }
        virtual ~CStdfListener() {
            stop();
            m_interface = NULL;
        }

        bool start(void);
        bool start(CcgemInterface *cb);
        bool stop(void);
        bool running(void) { return m_running; }
        bool run(signed int userID, void *pUserData);
        bool processStdfRecord(rec_header& rh);
    };

    evxaTester::CevxaTester *m_tester;
    std::map<std::string, evo_flow_entry_point>  m_str2flow;
    curi::utilities::CsemaphoreCtrl m_testerAccess;
    CStdfListener m_tsem122;
    TSEMdataCollector m_tsemData;
    bool m_testerRestart;

    // A pointer to get pointer to the (singleton) object
    static CcgemInterface* m_pThis;

    void commonInit();

public:

    CcgemInterface(void) /*: cgem::EquipCtrl(NULL)*/ { commonInit(); }
    CcgemInterface(const std::string& testerName, int headNumber, bool start = false) /*: cgem::EquipCtrl(NULL)*/  { 
        commonInit();
        connectToTester(testerName, headNumber, start);
    }


    virtual ~CcgemInterface() {
        m_tsem122.stop();
        shutdownTester();
        m_pThis = NULL;
    }

    static CcgemInterface* GetInstancePtr() {  return m_pThis; }

    evxaTester::CevxaTester* GetTesterClass(long wait_ms = 100) {  CSemLock l(m_testerAccess, wait_ms); return (l.locked() ? m_tester : NULL); }

    bool startServerServices(const std::string& testerName);
    bool connectToTester(const std::string& testerName, int headNumber = 1, bool start = false);


    bool activeTester(void) {
        if (NULL != GetTesterClass(10000)) {
	    bool result = m_tester->haveTestHeadConnection();
	    if (false == result) {
		writeToCgemLog("activeTester: haveTestHeadConnection() = FALSE\n");
	    }
	    return result;
	}
	writeToCgemLog("activeTester: GetTesterClass() = NULL\n");
	return false;
    }

    void shutdownTester(void) {
        CSemLock l(m_testerAccess, 5000);
	writeToCgemLog("shutdownTester delete m_tester %s\n", (NULL == m_tester ? "NULL" : "NOTNULL"));
        if (NULL != m_tester) {
            delete m_tester;
	    m_tester = NULL;
        }
	writeToCgemLog("shutdownTester Complete\n");
    }

    bool isTesterRestart();
    bool isServerReady(const std::string &testerName);
    void shutdownTsem122();
    bool registerCommandNotification(const int arr_size, const EVX_NOTIFY_COMMANDS evx_cmd[]);

    bool updateBinIDs(void);

    TSEMdataCollector& tsemData(void) { return m_tsemData; }

    ///////////////// Overloaded ConChangeAPI functions  //////////////
   ///
   ///

    void dlogChange(const EVX_DLOG_STATE state);
    void expressionChange(const char *expr_obj_name);
    void expressionChange(const char *expr_obj_name, const char *expr_name,
                                  const char *expr_value, int site);
    void objectChange(const XClientMessageEvent xmsg);
    void selectedSitesChange(int overallMaxSite, std::vector<int> moduleSelectedSitesList);
    void programChange(const EVX_PROGRAM_STATE state, const char *text_msg);
    void modVarChange(const int id, char *value);
    void programRunDone(const int array_size,
                            int site[],
                            int serial[],
                            int swbin[],
                            int hwbin[],
                            int pass[],
                            LWORD dsp_status
                            );
    void restartTester(void);
    void evtcDisconnected(void);
    void evtcConnected(void);
    void streamChange(void);
    void tcBooting(void);
    void testerReady(void);
    void gemRunning(void);
    void alarmChange(const EVX_ALARM_STATE alarm_state, const ALARM_TYPE alarm_type,
                             const signed int time_occurred, const char *description);
    void testerStateChange(const EVX_TESTER_STATE tester_state);
    void waferChange(const EVX_WAFER_STATE wafer_state, const char *wafer_id);
    void lotChange(const EVX_LOT_STATE lot_state, const char *lot_id);
    void datalogChange(const EVX_DATALOG_STATE state, const char *datalogType, const char *identifier, const char *interim); 
    void EvxioMessage(int responseNeeded, int responseAquired, char *evxio_msg);

    void RecipeStatus(const EVX_RECIPE_PARSE_STATUS recipe_status);

    //////////////////////// Server Interface, allows other evxa clients access
    //
    //
    bool processEvxaCommand(SOCK_IPC *socketId);

    bool getFlow(const char* pszFLOW, evo_flow_entry_point& l_evoFlow);
    void CacheSelectedSites();
    void CacheSelectedSites(const int overallMaxSite, const std::vector<int> moduleSelectedSitesList);
};

// CGSNWaitObject - CGemStateNotificationWait class
// This is a singleton class that is used to synchronize the StateNotification thread 
// with the main thread.
// This takes the place of calling ProgramControl functions with the EVXA::WAIT parameter.
class CGSNWaitObject
{
private:
    std::mutex m_condMutex;
    std::condition_variable m_wakeUp;
    std::atomic<bool> m_taskComplete;
    int m_currentState;
    int m_currentMinorState;
    std::vector<EVX_PROGRAM_STATE> m_currentProgramStateArray;
    
    CGSNWaitObject();
    CGSNWaitObject(CGSNWaitObject const &) = delete;
    CGSNWaitObject(CGSNWaitObject &&) = delete;

 public:
    static CGSNWaitObject & GetInstance();
    void ExitNotificationEarly();
    
    /* setupProgramNotification will setup a condition variable
       and wait for the StateNotification to occur before continuing.
       This version will take an arry of EVX_PROGRAM_STATE so we can 
       wait for 1 of several different states.
       The array must end with MAX_EVX_PROGRAM_STATE
    */ 
    void setupProgramNotification(std::vector<EVX_PROGRAM_STATE> const & wait_program_states);

    /* waitForNotification will wait for the condition variable to be set 
       from the StateNotification.
    */ 
    void waitForNotification();

    /* senNotificationComplete will set the condtion variable to contiue 
       if the given wait_state and wait_program_wait state match
       what was given from setup.
    */ 
    void sendNotificationComplete(int wait_state, int wait_minor_state);

};


#define _CGEM_EVXA_HEADER_INCLUDED_
#endif // _CGEM_EVXA_HEADER_INCLUDED_
