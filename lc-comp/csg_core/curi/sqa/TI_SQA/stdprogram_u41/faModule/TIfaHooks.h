#ifndef __FA_TI_USER_HOOKS_INCLUDED__

#include <evxa/faModule.h>
#include <curi_utils_stack.h>
#include <curi_utils_thread.h>
#include <TITypes.hxx>
#include <event_timeout.hxx>
#include <zstr.hxx>

#define UH_NAME "Unison FAPROC User Hooks"
#define UH_VERSION_NUMBER 1

// #include <TIHandler.hxx>

// #define LARGE_SITE_COUNT MAX_SITES	
#define LARGE_SITE_COUNT	256

// DEFINE STRUCTURES ************************************************************

const boolean WAIT = 1;
const boolean NOWAIT = 0;


class CTIProfiler {
private:
    class CProfileElement {
    private:
        bool m_inUse;
        bool m_timeActive;
        long m_count;
        long m_goodCount;
        double m_lastTime;
        double m_totalTime;
        double m_totalGoodTime;
        double m_avgTime;
        double m_minTime;
        double m_maxTime;
	_TIMEVAL_ m_eventTime;
    public:
        CProfileElement() { reset(); }
        virtual ~CProfileElement() {}

        bool reset(void) {
            m_inUse = false;
            m_timeActive = false;
            m_count = 0;
            m_goodCount = 0;
            m_lastTime = 0.0;
            m_totalTime = 0.0;
            m_totalGoodTime = 0.0;
            m_avgTime = 0.0;
            m_minTime = 0.0;
            m_maxTime = 0.0;
	    memset(&m_eventTime, 0, sizeof(_TIMEVAL_));

            return true;
        }
        bool inc(bool isGood) {
            m_count++;
            if (isGood) m_goodCount++;
            m_inUse = true;
            return true;
        }

        bool inc(bool isGood, double pTime) {
            bool ok = inc(isGood);
            m_lastTime = pTime;
            m_totalTime += pTime;
            if (isGood) m_totalGoodTime += pTime;
            if (ok) {
                if (!m_timeActive) {
                    m_avgTime = m_minTime = m_maxTime = pTime;
                    m_timeActive = true;
                } else {
                    if (pTime < m_minTime) m_minTime = pTime;
                    if (pTime > m_maxTime) m_maxTime = pTime;
                    m_avgTime += (pTime-m_avgTime)/m_count;
                }
            }
            return ok;
        }

        inline bool inUse(void) { return m_inUse; }
        inline bool timeActive(void) { return m_timeActive; }
        inline long count(void) { return m_count; }
        inline long goodCount(void) { return m_goodCount; }
        inline double lastTime(void) { return m_lastTime; }
        inline double totalTime(void) { return m_totalTime; }
        inline double totalGoodTime(void) { return m_totalGoodTime; }
        inline double avgTime(void) { return m_avgTime; }
        inline double minTime(void) { return m_minTime; }
        inline double maxTime(void) { return m_maxTime; }
        inline const _TIMEVAL_ &eventTime(void) { return m_eventTime; }
        inline const _TIMEVAL_ &setEventTime(const _TIMEVAL_ & eTime) { memcpy(&m_eventTime, &eTime, sizeof(_TIMEVAL_)); return m_eventTime; }
    };

    typedef std::map<long, CProfileElement *> Long2ProfileElement;

public:

    class CProfileGroup : public CProfileElement {
    private:
        bool m__active;
        bool& m_active;
		bool m__queryStepGroupInfo;
		bool& m_queryStepGroupInfo;

		CProfileElement m_stepGroup;
        Long2ProfileElement m_perSite;
		double m_stepGroupTime;
		bool m_stepGroupStarted;


		void commonInit(void) {
			m_stepGroupTime = 0.0;
			m_stepGroupStarted = false;
			m_queryStepGroupInfo = false;
		}

        CProfileGroup() : m_active(m__active), m_queryStepGroupInfo(m__queryStepGroupInfo) {
			commonInit();
		}
    public:
        CProfileGroup(bool& act) : m_active(act), m_queryStepGroupInfo(m__queryStepGroupInfo) {
			commonInit();
		}

		CProfileGroup(bool& act, bool& qs) : m_active(act), m_queryStepGroupInfo(qs) {
			commonInit();
		}

		
		virtual ~CProfileGroup() {
			m_active = false;
            reset();
        }

     public:

		void armStepGroup(void) {
			m_stepGroupTime = -1.0;
			m_stepGroupStarted = false;
		}

		void triggerStepGroup(void) {
			if (!m_stepGroupStarted) return;

			if (m_stepGroupTime > -1.0) m_stepGroup.inc(true, m_stepGroupTime);
			else m_stepGroup.inc(true);
			m_stepGroupTime = -1.0;
			m_stepGroupStarted = false;
		}

		void queryStepGroup(void) { m_queryStepGroupInfo = true; }
		void queryTotalsGroup(void) { m_queryStepGroupInfo = false; }

		bool stepGroupStarted(void) { return m_stepGroupStarted; }

		bool active(void) { return m_active; }
        bool reset(void) {
            bool ok = CProfileElement::reset();
			ok &= m_stepGroup.reset();
			m_stepGroupTime = -1.0;
			m_stepGroupStarted = false;
            try {
                Long2ProfileElement::iterator iter;
                for (iter = m_perSite.begin(); iter != m_perSite.end(); iter++) {
                    if (NULL != iter->second) delete iter->second;
                }
                m_perSite.clear();
            } catch (...) { ok = false; }
            return false;
        }

        bool inc(bool isGood, double runTime, long site = -1) {
            if (!m_active) return false;
            bool ok = true;
            try {
				m_stepGroupStarted = true;
				if (runTime > m_stepGroupTime) m_stepGroupTime = runTime;
                 CProfileElement::inc(isGood, runTime);
                 if (site > -1) {
                    Long2ProfileElement::iterator iter = m_perSite.find(site);
                    if (m_perSite.end() == iter) m_perSite[site] = new CProfileElement();
                    iter = m_perSite.find(site);
                    if (m_perSite.end() == iter) ok = false;
                    else iter->second->inc(isGood, runTime);
                }
            } catch (...) { ok = false; }
            return ok;
        }

        bool inc(bool isGood, _TIMEVAL_ runTime, long site = -1) {
            if (!m_active) return false;
			double rTime = (double)(runTime.tv_sec) + ((double)(runTime.tv_usec * 1.0e-6));
			return inc(isGood, rTime, site);
        }

        bool inc(bool isGood, long site = -1) {
            bool ok = true;
            if (!m_active) return false;
			m_stepGroupStarted = true;
            try {
                 CProfileElement::inc(isGood);
                 if (site > -1) {
                    Long2ProfileElement::iterator iter = m_perSite.find(site);
                    if (m_perSite.end() == iter) m_perSite[site] = new CProfileElement();
                    iter = m_perSite.find(site);
                    if (m_perSite.end() == iter) ok = false;
                    else iter->second->inc(isGood);
                }
            } catch (...) { ok = false; }
            return ok;
        }

        long count(long missingValue = 0, bool stepGroup = true, long site = -1) {
            try {
                if (site < 0) {
                    if (inUse()) {
						if (stepGroup) return m_stepGroup.count();
						return CProfileElement::count();
					}
                } else {
                    Long2ProfileElement::iterator iter = m_perSite.find(site);
                    if ((m_perSite.end() != iter) && (NULL != iter->second)) {
                        if (iter->second->inUse()) return iter->second->count();
                    }
                }
            } catch (...) {}
            return missingValue;
        }

        long goodCount(long missingValue = 0, bool stepGroup = true, long site = -1) {
            try {
                if (site < 0) {
                    if (inUse()) {
						if (stepGroup) return m_stepGroup.goodCount();
						return CProfileElement::goodCount();
					}
                } else {
                    Long2ProfileElement::iterator iter = m_perSite.find(site);
                    if ((m_perSite.end() != iter) && (NULL != iter->second)) {
                        if (iter->second->inUse()) return iter->second->goodCount();
                    }
                }
            } catch (...) {}
            return missingValue;
        }

        double lastTime(double missingValue = 0.0, long site = -1) {
            try {
                if (site < 0) {
                    if (inUse()) {
						if (m_queryStepGroupInfo) return m_stepGroup.lastTime();
						return CProfileElement::lastTime();
					}
                } else {
                    Long2ProfileElement::iterator iter = m_perSite.find(site);
                    if ((m_perSite.end() != iter) && (NULL != iter->second)) {
                        if (iter->second->inUse()) return iter->second->lastTime();
                    }
                }
            } catch (...) {}
            return missingValue;
        }

        double totalTime(double missingValue = 0.0, long site = -1) {
            try {
                if (site < 0) {
                    if (inUse()) {
						if (m_queryStepGroupInfo) return m_stepGroup.totalTime();
						return CProfileElement::totalTime();
					}
                } else {
                    Long2ProfileElement::iterator iter = m_perSite.find(site);
                    if ((m_perSite.end() != iter) && (NULL != iter->second)) {
                        if (iter->second->inUse()) return iter->second->totalTime();
                    }
                }
            } catch (...) {}
            return missingValue;
        }

        double totalGoodTime(double missingValue = 0.0, long site = -1) {
            try {
                if (site < 0) {
                    if (inUse()) {
						if (m_queryStepGroupInfo) return m_stepGroup.totalGoodTime();
						return CProfileElement::totalGoodTime();
					}
                } else {
                    Long2ProfileElement::iterator iter = m_perSite.find(site);
                    if ((m_perSite.end() != iter) && (NULL != iter->second)) {
                        if (iter->second->inUse()) return iter->second->totalGoodTime();
                    }
                }
            } catch (...) {}
            return missingValue;
        }

        double avgTime(double missingValue = 0.0, long site = -1) {
            try {
                if (site < 0) {
                    if (inUse()) {
						if (m_queryStepGroupInfo) return m_stepGroup.avgTime();
						return CProfileElement::avgTime();
					}
                } else {
                    Long2ProfileElement::iterator iter = m_perSite.find(site);
                    if ((m_perSite.end() != iter) && (NULL != iter->second)) {
                        if (iter->second->inUse()) return iter->second->avgTime();
                    }
                }
            } catch (...) {}
            return missingValue;
        }

        double minTime(double missingValue = 0.0, long site = -1) {
            try {
                if (site < 0) {
                    if (inUse()) {
						if (m_queryStepGroupInfo) return m_stepGroup.minTime();
						return CProfileElement::minTime();
					}
                } else {
                    Long2ProfileElement::iterator iter = m_perSite.find(site);
                    if ((m_perSite.end() != iter) && (NULL != iter->second)) {
                        if (iter->second->inUse()) return iter->second->minTime();
                    }
                }
            } catch (...) {}
            return missingValue;
        }

        double maxTime(double missingValue = 0.0, long site = -1) {
            try {
                if (site < 0) {
                    if (inUse()) {
						if (m_queryStepGroupInfo) return m_stepGroup.maxTime();
						return CProfileElement::maxTime();
					}
                } else {
                    Long2ProfileElement::iterator iter = m_perSite.find(site);
                    if ((m_perSite.end() != iter) && (NULL != iter->second)) {
                        if (iter->second->inUse()) return iter->second->maxTime();
                    }
                }
            } catch (...) {}
            return missingValue;
        }

        const _TIMEVAL_& eventTime(long site = -1) {
	    static _TIMEVAL_ missingValue;
	    memset (&missingValue, 0, sizeof(_TIMEVAL_));
            try {
                if (site < 0) {
                    if (inUse()) {
						if (m_queryStepGroupInfo) return m_stepGroup.eventTime();
						return CProfileElement::eventTime();
					}
                } else {
                    Long2ProfileElement::iterator iter = m_perSite.find(site);
                    if ((m_perSite.end() != iter) && (NULL != iter->second)) {
                        return iter->second->eventTime();
                    }
                }
            } catch (...) {}
            return missingValue;
        }

        const _TIMEVAL_ &setEventTime(const _TIMEVAL_ & eTime, long site = -1) {
	    static _TIMEVAL_ missingValue;
	    memset (&missingValue, 0, sizeof(_TIMEVAL_));
            try {
                if (site < 0) {
                    if (inUse()) {
						m_stepGroup.setEventTime(eTime);
						return CProfileElement::setEventTime(eTime);
					}
                } else {
                    Long2ProfileElement::iterator iter = m_perSite.find(site);
                    if (m_perSite.end() == iter) m_perSite[site] = new CProfileElement();
                    iter = m_perSite.find(site);
                    if ((m_perSite.end() != iter) && (NULL != iter->second)) {
                        return iter->second->setEventTime(eTime);
                    }
                }
            } catch (...) {}
            return missingValue;
        }
    };

private: // Mark location of CTIProfiler class start.
    bool m_isActive;
    bool m_stepGroup;
    bool m_Group;
    CProfileGroup m_index;
    CProfileGroup m_retestIndex;
    CProfileGroup m_test;
    CProfileGroup m_retest;
    CProfileGroup m_comms;
    CProfileGroup m_stopped;
    CProfileGroup m_datalog;
    CProfileGroup m_overhead;
    cmos_PrecisionTimer m_stoppedTimer;
    cmos_PrecisionTimer m_dlTimer;
    cmos_PrecisionTimer m_overheadTimer;
public:
    CTIProfiler() :
        m_index(m_isActive, m_stepGroup),
        m_retestIndex(m_isActive, m_stepGroup),
        m_test(m_isActive, m_stepGroup),
        m_retest(m_isActive, m_stepGroup),
        m_comms(m_isActive),
        m_stopped(m_isActive),
        m_datalog(m_isActive),
        m_overhead(m_isActive)
        { m_isActive = false; m_stepGroup = true; }
    virtual ~CTIProfiler() {}

    bool active(bool a) { m_isActive = a; return m_isActive; }
    bool active(void) { return m_isActive; }

    bool reset(void) { 
        bool ok = true;
        try { 
            ok &= m_index.reset();
            ok &= m_retestIndex.reset();
            ok &= m_test.reset();
            ok &= m_retest.reset();
            ok &= m_comms.reset();
            ok &= m_stopped.reset();
            ok &= m_datalog.reset(); 
            ok &= m_overhead.reset();
//            m_dlTimer.reStart();
//            m_stoppedTimer.reStart();
        }
        catch (...) { ok = false; }
        return ok;
    }


    CProfileGroup& index(void) { return m_index; }
    CProfileGroup& retestIndex(void) { return m_retestIndex; }

    CProfileGroup& test(void) { return m_test; }
    CProfileGroup& retest(void) { return m_retest; }

    CProfileGroup& comms(void) { return m_comms; }
    CProfileGroup& stopped(void) { return m_stopped; }
    CProfileGroup& datalog(void) { return m_datalog; }
    CProfileGroup& overhead(void) { return m_overhead; }

    cmos_PrecisionTimer& stoppedTimer(void) { return m_stoppedTimer; }
    cmos_PrecisionTimer& dlTimer(void) { return m_dlTimer; }
    cmos_PrecisionTimer& overheadTimer(void) { return m_overheadTimer; }

};





class TWAC;  // forward declaration
class ms_timer; // forward declaration
class numtoa;  // forward declaration

// class CFaTIHooks : public CFaModule, public TIHandler
class CFaTIHooks : public CFaModule , public curi::utilities::CThreadCallback {
private:

    enum
    {
	MSEC_TO_SEC_DENOM = 1000, MSEC_TO_NSEC_MULT = 1000000,
	TIMER_MIN_PERIODIC_MS = 10,
	TIMERID_BASE = 1100,
	TIMERID_POLL = TIMERID_BASE-1,
	TIMERID_TESTSTART = TIMERID_BASE+1,
	DATA_REC_BUF_SIZE = 1024,
	DATETIME_BUF_SIZE = 128,
	HOSTNAME_BUF_SIZE = 256,
	OEE19_BUF_SIZE = 900,
	ERROR_BUF_SIZE = 8192
    };

    enum HandlerCommand
    {
	HandlerCheckDUTReady, HandlerCheckError, HandlerEchoCmd, HandlerChuckID, HandlerDeviceID, HandlerClearError,
	HandlerDisableContactor, HandlerEnableContactor, HandlerRetractAll, HandlerInsertAll, HandlerReprobeDUT, 
	HandlerRedLightOn, HandlerRedLightOff, HandlerXY, HandlerXYoffset, HandlerRowsCols, HandlerRotation, HandlerOrLoc,
	HandlerStripID
    };

    enum TestWareState
    {	
	NoMessage,
	QMessage,
	OMessage,
	SMessage,
	DMessage,
	PMessage,
	EMessage,
	LMessage,
	BADState
    };

    enum TdcodeStatus
    {
	TDCODE_COMMERR,
	TDCODE_UNKNOWN,
	ACK3,
	NAK3,
	ACK0,
	ACK1,
	NAK2,
	ACK4
    };

    enum HandlerCommunicationClass
    {
	UNSUPPORTEDHandler, 
	DUMBPARALLELHandler, 
	RS232Handler,
	RS232Prober, 
	TWACHandler,
	HandTestHandler
    };
    
    enum VerifyHandlerMessage
    {
	NoVerify,
	Verify
    };
    
    enum {
	DFLT_VERIFY_WAIT = 5             // Default wait in ms for HandlerVerify
    };
    

    curi::utilities::CDataStack m_oeeData;
    curi::utilities::CDataStack m_eouPerSite;
    std::map<int, std::string> m_eous_PerSite;
    curi::utilities::CDataStack m_twBinData;
    curi::utilities::CDataStack m_twBinPerSite;
    CTIProfiler m_profileData;

    bool m_firstIndex;
    bool m_started_DL_timer;
    bool m_started_stopped_timer;
    bool m_started_oh_timer;
    bool m_needStoppedTime;
    bool m_units_ready;
    unsigned long m_maxSites;
    unsigned long m_maxSiteTested;
    float m_avgSites;
    long m_groupStartCount; // sync starts in multi site.
    bool m_eou;
    bool m_manualStart;
    bool m_twHeaderDone;
    bool m_userReset;
    bool m_time_for_heartbeat;
    bool m_needGroupIdx;
    double m_groupTestTime;
    const std::string STR_EVXA_FAIL;
    std::string m_ProgramName;
    std::string m_DeviceProgram;
    std::string m_TITestType;
    std::string m_TISMS370Lot;
    std::string m_TWNumCardSites;
    std::string m_TWCurrentSMS370Lot;
    std::string m_TWProg;
    std::string m_handlerType;
    std::string m_handlerID;
    std::string m_handlerSwRev;
    std::string m_sharedString;
    std::string m_lastCEresponse;
    // TWAC Interface additions
    const char* TWACValidRequests[8];
    bool (CFaTIHooks::*TWACRespFunctions[8])(const char *);
    int 	Head;
    int 	NumLoadedSites;
    int 	NumSitesTested;
    int	TimerIdPoll;
    int 	TimerIdTestStart;
    int 	StartOfStrip;
    int	EndOfStrip;
    int	orloc;
    int 	max_handler_site;
    int	DumpBin;
    int	MaxBin;
    int	ExceedBin;
    int  current_insertion;
    int TWNumCardSitesVal;
    int* full_sites;
    int*	reinsert_sites;
    int*	loaded_sites;
    int*	tested_sites;
    int*	selected_sites;
    int* xcoords;
    int* ycoords;
    int* TWxoffset_from_site1;
    int* TWyoffset_from_site1;
    int* SaveReprobeBin;
    long 	TestStartTimeout_ms;
    long 	HandlerTimeout_ms;
    long	PollingInterval_ms;
    long	SlowPollingInterval_ms;
    long	PostBinDelay_ms;
    float* xoffset_from_site1;
    float* yoffset_from_site1;
    char EndOfUnitString[DATA_REC_BUF_SIZE];
    char EndOfUnitBuffer[DATA_REC_BUF_SIZE];
    char TWMaxX[10];
    char TWMaxY[10];
    char TWXRef[10];
    char TWYRef[10];
    char TWWafDiam[10];
    char DieOffset[80];
    char TWCurrentSMS370Lot[80];
    char StripID[20];
    char Xcoordinate[10];
    char Ycoordinate[10];
    char TWXcoordinate[10];
    char TWYcoordinate[10];
    char** TIChuckID;
    char***ZHtArray;
    std::string TesterName;
    std::string HandlerTypeStr;
    std::string TWACInFile;
    std::string TWACOutFile;
    TWAC*	 TestWareIO;
    // TWAC* TWACProber; // Moved down into twacProbe equipment model
    bool 	TestWareInitialized;
    bool 	WaitingResponse;
    bool 	VerifyCommandAction;
    bool 	VerifyCommandString;
    bool 	TestProgramLoaded;
    bool 	LinkEstablished;
    bool	BinningIncomplete;
    bool 	IsStripHandler; 
    bool	HandlerTimeoutEvent;
    bool	DataProcessingEvent;
    bool 	ProgramLoadComplete;
    bool 	ProductionMenuEvent;
    bool 	UnitWaitAfterMenu;
    bool 	WaitingTestStart;
    bool 	Polling;
    bool TestWareDMessageState;
    bool EndOfUnitStringReady;
    bool ReprobeInhibitedList[BINSIZE];
    bool ProgramInitiatedStart;
    bool Error;
//	bool PollingEnabled;
    numtoa*   IntToAscii;
//    ms_timer  HeartBeatTimer;
//    ms_timer  HandlerTimer;
//    ms_timer  OperationalTimer;
//    ms_timer  BinningTimer;
//    ms_timer  CommTimer;
//    ms_timer  ReprobeTimer;
//    ms_timer  DatalogTimer;
//    time_t   UnitStartTime;
//    TITesterProfileRecord ProfileTest;
//    TITesterProfileRecord ProfileReprobeTest;
//    TITesterProfileRecord ProfileIndex;
//    TITesterProfileRecord ProfileReprobeIndex;
//    TITesterProfileRecord ProfileComm;
//    TITesterProfileRecord ProfileStopped;
//    TITesterProfileRecord ProfileDatalog;
    HandlerCommunicationClass HandlerCommClass;
    TestWareState CurrentTestWareState;
    TIHandlerType HandlerType;
    TestheadConnection* TestHeadConn;
    bool m_overrideStatus;
    bool m_needOverrideFlag;
    bool m_binMsgDone;
    curi::utilities::CThread m_thread;

    //end TWAC Interface additions
public:
	CFaTIHooks(
		CfaModuleInterface& cCtrl,
		std::string& errStr,
		long& errCode,
		const std::string& name,
		const std::string& versionStr,
		long versionNum);

	virtual ~CFaTIHooks();



        // Overloaded User Hook functions.

        bool validateEqupmentName(std::string& equipmentName,  const _TIMEVAL_& markTime, const _TIMEVAL_& runTime);
	bool equipmentStatusChange(const std::string &equipmentID, bool loadStatus, bool mappingEquipment, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
	bool lotStart(std::string &lotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
	bool subLotStart(std::string &subLotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
	bool mapStart(std::string &mapID, long &mapNumber, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
	bool mapEnd(const std::string &mapID, const long mapNumber, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime);
	bool subLotEnd(const std::string &subLotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime);
	bool lotEnd(const std::string &lotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime);
	bool deviceStart(long site, long &deviceNumber, bool isMap, const mapInfo &currentMapInfo, bool &isRetest, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
	bool deviceEnd(long deviceNumber, binInfo &currentBinInfo, bool isMap, const mapInfo &currentMapInfo, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime);
	bool modifySitesReady(const std::vector<long> &siteReadyList, std::vector<bool> &testDut, std::vector<bool> &binDut);
	bool syncGroupStart(const std::vector<long> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime);
	bool syncGroupEnd(const std::vector<long> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime);
	bool onAlarm(bool system_alarm, bool critical_alarm, const std::string alarmReference, const std::string& alarmStr, long alarmID, std::string& alarmReply, const _TIMEVAL_ &alarmTime);
	bool clearAlarm(const std::string& alarmReference);
	bool datalogUpdate(const long site, const std::string &token, const std::string &value, bool newToken);
	bool onRobotCondition(const std::string& condition);

	bool stateChange(const std::string& stateStr, const std::string& stateInfo, bool stateChanged, long stateMajorKey,long stateMinorKey, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime);
	bool onPoll(const std::string& pollReference, const std::string& pollStr, long pollID, std::string& pollReply, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime);
	bool onCommand(const std::string& command, const std::string& param1, unsigned long param2, bool param3, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime);

	bool onUserError(long errorKey, const std::string& errMsg, long code, const std::string& codeStr, const std::vector<std::string>& options, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime);
	bool onUserErrorResponse(long errorKey, const std::vector<long>& vVals, const std::vector<std::string>& vStrs, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime);
        bool evxioMessage(bool responseNeeded, bool responseAquired, const std::string& evxio_msg);
        bool onLogCommunications(long cmdType, long errorCode, std::vector<std::string>& logData, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime);

        // Inline functions, after overloaded functions.

        inline float tvToFloat(const _TIMEVAL_& inVal) { float val = (float)inVal.tv_sec + ((float)inVal.tv_usec*1.0e-6); return val; }
        inline double tvToDouble(const _TIMEVAL_& inVal) { double val = (double)inVal.tv_sec + ((double)inVal.tv_usec*1.0e-6); return val; }


        inline const std::string& DateTimeString(const _TIMEVAL_& markTime, std::string& ioStr, bool use_ms = false) {
            char tBuf[2048];
//sprintf (tBuf, " (%ld, %ld) ", markTime.tv_sec, markTime.tv_usec);
//ioStr = tBuf;
            strftime(tBuf, 2048, " %d %b %y   %H:%M:%S", localtime(&markTime.tv_sec));
            
             //ioStr += tBuf;
            ioStr = tBuf;
            if (use_ms) { sprintf(tBuf, ".%03ld", markTime.tv_usec/1000); ioStr += tBuf; }
            // Note, the origional BuildDateTimeString had an extra " " (space) at the end, removed here.

            return ioStr;
        }

        inline const std::string& DateTimeString(std::string& ioStr, bool use_ms = false) {
            _TIMEVAL_ lTime;
            _GETTIMEOFDAY_(&lTime, NULL);
            return DateTimeString(lTime, ioStr, use_ms);
        }

        void TesterProfileClearAll(void) { // Reset local counters. May need semaphore here, check later
            m_profileData.reset();
            m_firstIndex = true;
            m_maxSites = 1;
            m_avgSites = 0.0;
            ctrl().invoke("Start Timer", "index");
        }

        void GetTesterSublot(ProgramControl* program, char *tsublot) {
            const char *d = NULL;
            strcpy(tsublot, (d = program->getLotInformation(EVX_LotSublotID)) ? d : "");
            if (EVXA_ChkError("getLotInformation")) {
    	        _SLEEP_MSEC_(10);
                strcpy(tsublot, (d = program->getLotInformation(EVX_LotSublotID)) ? d : "");
                if (EVXA_ChkError("FAILED 2nd try for SublotID"))
                    strcpy(tsublot, "0000000");
            }
        }
        const char *GetTestProgramExpression(ProgramControl* program, const std::string& token, EVX_EXPR_DISPLAY_MODE vtype) {
            if (GetTestProgramExpression(token, m_sharedString, vtype)) return m_sharedString.c_str();
            return "";
        }

        void strcpyupper(char *outStr, const char *inStr) {
            if (NULL == outStr) return;
            if (NULL == inStr) { outStr[0] = '\0'; return; }
	    size_t len = strlen(inStr);
	    if (len > 250) len = 250;
            for (size_t idx = 0; idx < len; idx++) outStr[idx] = toupper(inStr[idx]);
	    outStr[len] = '\0';
        }
        bool IsBlankStr(const char *testStr) {
            if (NULL == testStr) return true;
            return (std::string::npos == std::string(testStr).find_first_not_of(" \t\r\n"));
        }

        void AddTWProgramExpression(ProgramControl *program, const char* exprtag, const char* exprstr,
                                       char* deststr, BOOL allcaps,  EVX_EXPR_DISPLAY_MODE vtype)
        {
          const char *tempstr;
          tempstr = GetTestProgramExpression(program, exprstr, vtype);
          char valstr[256];
	  memset(valstr, 0, 256);
          if (allcaps)
            strcpyupper(valstr, tempstr);
          else
            strcpy(valstr, tempstr);
          if ((strlen(valstr) > 0) && !IsBlankStr(valstr))
            {  strcat(deststr, exprtag);
               strcat(deststr, valstr);
            }

        }

        bool setCuriVarIfMissing(const std::string& token, const std::string& value) {
            if (value.length() == 0) return false; // Not setting empty strings.
            if (ctrl().get(token).length() > 0) return false;
            return ctrl().set(token, value);
        }
        bool buildDefaultCommandsIfMissing(void);

	// State Notification Functions
	void handleProgramLoaded();
	void handleBeforeCalibration();
	void handleAfterCalibration();
	void handleRobotChange();
	void handleProgramReset(const std::string &stateInfo);


        // TI Functions
        bool GetTestProgramExpression(const std::string& token, std::string& value, EVX_EXPR_DISPLAY_MODE vtype);
        bool InitTestWareVariables(void);
        bool EVXA_ChkError(EVXAStatus status, const std::string& context);
        inline bool EVXA_ChkError(const std::string& context) {
            return EVXA_ChkError(ctrl().getEvxaStatus(), context);
        }

        void LogMsg(const char *fmt, ...);
        void LogError(const char *fmt, ...) {}

        // bool WriteTIFile(const std::string& fileName, const std::string& mode, const std::string& data, int something) { return false; }

        bool AddOEECode(const int event, const std::string& comment, const _TIMEVAL_& markTime);
        bool AddOEECode19(const _TIMEVAL_& markTime);

        bool TesterProfile(const int event, const std::string& comment, const int ignore1, const int ignore2[]) {
            _TIMEVAL_ lTime;
	    _GETTIMEOFDAY_(&lTime, NULL);
	    return TesterProfile(event, comment, lTime);
	}

        void TestTimeProfile(double testtime, int hardbin);
        bool TesterProfile(const int event, const std::string& comment, const _TIMEVAL_& markTime);

	bool HandlerSet(const char* cmd, VerifyHandlerMessage verify = Verify);
	bool HandlerQuery(const char* cmd, char* response, int responseNeeded = 1);
	bool HandlerVerify(const char* cmd, int mswait=DFLT_VERIFY_WAIT);
        void LogHandlerComm(int tofrom, const char* commstr);
        void HandleP849Error();
        void HandlerErrorClear();
	bool CheckHandlerLink();
        int  GetMaxSiteCount();
	bool SetPollingTimer(long poll_interval);
	bool SetTestStartTimer(long poll_interval);
	bool PeriodicTimer_ms(const std::string &timerName, const std::string &pollStr, const long timerId, const long timer_msec);
        bool TestingHeartBeat();
        void ClearStopReasons();
        bool CheckForHandlerMessage();
        void TIStartTest();
        void TIStripHandlerStartTest();
        void HandlerGetDeviceID();
	bool PollSites();
        void SetProgramXYVariables(int* selected_sites, int* xcoords, int* ycoords);
        bool CheckValidSites(const int *handler_selected_sites, const char* hstr);

	// TWAC Interface Addtions
	void TestWareBinDeviceString(std::string &TWStr, const long &deviceNumber, const binInfo &currentBinInfo);
        int TWACProcessRequest(char *);
#if 0
        bool TWACSendInfo (const char *);
        bool TWACTestStart (const char *);
        bool TWACStartOfWafer (const char *);
        bool TWACEndOfWafer (const char *);
#endif
        bool TWACZSetup (void);
        bool TWACZTest (const std::string& height);
        bool TWACZPins (void);
        bool TWACZDone (const std::string& seed);
        bool TWACZListACK(char* sendstr);
        void TestWareBinAllUnits(const int *fullsites, const int *reinsertsites, const int *hwbin, 
                                                            const int *swbin, const int *serial);
        bool TestWareEndUnit(const int site, const int bin, char* softbinname, 
                                                        const int swbin, const int passunit, const int serial, const int currentinsert, 
                                                        const double indextime, boolean dlogstart);
        void TestWareEndLot();
	bool TestWareCheck(bool init=false);
	bool TestWareCheckState(const char* sendstr, TestWareState &nextstate);
	bool TestWareClearPipe();
	bool TestWareComm(const char* sendstr, char *recvstr, const bool wait=WAIT);
	int  CheckDataCheckTestSPCRules();
	int  CheckTdcodeStatus();
	bool TestWareRead(const char* sendstr, char* recvstr);
        void HandlerRedLight(boolean onoff);
        bool EnvironmentCompare(const char* envvar, const char* comparestr);
        void HandlerRetractAllDevices();
        void HandlerInsertAllDevices();
        bool HandlerReprobe(int site);
        bool HandlerSetIntocontactor(bool disable, VerifyHandlerMessage verify);
	void NotifyUser(const char* fmt, ...);
	void LogTestWareError(const char* errstr, const char* sendstr, int status);
        void TestWareAddPMessage(const char* pmessage);
        void SendPendingTestWarePMessages(zstr pmessages);
        void TestWareNewSegment(void);
        void TestWareEndSegment(const char*, const char*, boolean EMsgOnly=FALSE);
        void HandlerNewLot();
        void HandlerGetRowsCols();
        void HandlerGetMediaOrientation();
        void HandlerGetOriginLocation();
        void HandlerGetSiteOffsets();
        void HandlerGetXY();
        int  AutoZTest(const char* zheightstr, char* sendstr);
	bool HandlerAutoZWaitForUnits();        
        void TWACAutoZLog();
	void HandlerGetStripID(char * s_StripID);
	void AddStripGTRData(const char *StripID, int site_num, int unit_num, int bin_num);
        void InitStripGTRDataFile();
        void InitSiteVariables();
	void GetReprobeInhibitList();

        void PutTWData(const char *, const boolean wait=WAIT);
        bool IsTWDataLogTimerNeeded();
        void SerializeTWEndOfUnitHeader(char *datastr, int site, int serial);
        void MakeTWEndOfUnitHeader(char*, int, int);
	void MakeTWEndOfUnitData(std::string &twStr, const long &deviceNumber, const binInfo &currentBinInfo);
        // void MakeTWEndOfUnitData(char *, int, int, const char*, int, int, int, int, const double);
        void MakeTWEndOfSegmentData(char *, const char *,const char*,  bool EMsgOnly);
	void SendTWNewLotData();
       void MakeTWEndOfLotData(char* datastr);
        void MakeTWEndOfLotLMessage(char* datastr);
        bool SendTWPDLUnitData(int, int);
        void SendTWEndOfSegmentPMessage();
	void MakeTWSegmentData(char *datastr);
	void CalculateTWOffsets(int site);
        bool CheckForUnitsP849();
        char* ConvertUMCChar(char inchr);
        char* ConvertCharteredYear(const char year);
        char* ConvertUMCWaferNumber(const char* wafid);
	void ConvertWaferID(char* wafid, char* newwafid);
        int  GetWaferSoakTime();
	char* FindNumberInResponse(char* respstr);
	
	// Handler specific functions
        char* GetHandlerCommandStrings(TIHandlerType htype, HandlerCommand hcmd);
	void BuildChuckIDList(TIHandlerType htype, char* hstr);
	bool CheckForReprobe(int swbin, int hwbin, int pass, int site, int currinsert);
	bool HandlerReprobeCapability();
        bool ReprobeInhibited(int hwbin);
        bool HandlerManageReprobeSites();
	// NOT NEEDED void DoTestwareBinning(const int array_size,
	//	       const int* site, const int* serial,
	//	       const int* hwbin, const int* swbin, const int* pass, int currinsert);
	void DoTestwareBinning();
	void CheckAndMarkForRetest(const long &deviceNumber, binInfo &currentBinInfo);
        void GetSoftBinName(int, char* );
        void SetUpHandler();
 	void GetHandlerCommClass();
        void GetMaxBinNumbers(ProgramControlBinInfoStruct *binptr, int totalbins, int &hbin, int &sbin);
	
	bool run(void);
	curi::utilities::CThreadCallback *getThreadCB(void) { return this; }
        

};



#define __FA_TI_USER_HOOKS_INCLUDED__
#endif // __FA_TI_USER_HOOKS_INCLUDED__
