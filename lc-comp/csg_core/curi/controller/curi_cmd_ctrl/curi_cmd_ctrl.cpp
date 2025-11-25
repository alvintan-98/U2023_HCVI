#include <cmos_curi_platform.h>
#include <cmos_PrecisionTimer.h>
#include <cmos_curi_interface.h>
#include <curi_utils_thread.h>
#include <iostream>
#include <signal.h>
#define _TEST_START_LOCKS_	0

#if (defined(WIN32) || defined(_WINDOWS))
	#define TEST_FOR_ASL_TTL 0
	#define _TEST_FILE_EXIST_(f, b) { DWORD dwAttrib = GetFileAttributes(f); b = (((dwAttrib != FILE_ATTRIBUTE_DIRECTORY) && (dwAttrib != 0xffffffff)) ? true : false); }

#else
	#define TEST_FOR_ASL_TTL 0
#endif

#if (TEST_FOR_ASL_TTL)
typedef int (PLATFORM_CALLBACK *ASL_MAP_MEMORY)();
typedef int (PLATFORM_CALLBACK *ASL_UNMAP_MEMORY)();
#endif

bool getEnvVar(const std::string& token, std::string& value);

#define DO_TEST_LOOP
// #define SHOW_EXAMPLE_DIRECT_COMMS

#define _USE_MY_TRIGGER_FUNCTIONS_ // set this to have callbacks for the following events.

using namespace std;

bool getEnvVar(const std::string& token, std::string& value)
{
    bool foundEnv = false;
#if (defined(WIN32) || defined(_WINDOWS)) // Might move to header define
    TCHAR *ev;
    TCHAR smallBuf[8];
    DWORD dwLen = GetEnvironmentVariable(token.c_str(), smallBuf, 0);

    if (dwLen > 0) { // We have an environment variable, so get it
	if ((ev = new TCHAR [dwLen+2]) != NULL) {
		dwLen = GetEnvironmentVariable(token.c_str(), ev, (dwLen+2));
		if (dwLen > 0) {
                    value = ev;
                    foundEnv = true;
                }
		delete [] ev;
	}
    }
#else
    char *ev = getenv(token.c_str());
    if (ev) {
        value = (const char *) ev;
        foundEnv = true;
    }
#endif
    return foundEnv;
}



#ifndef PRE33

class simpleTesterException : public isg::platform_interface::eventContinueException {
private:
	bool m_myThrow;
public:
	simpleTesterException() : m_myThrow(false) {}
	simpleTesterException(bool myThrow) : m_myThrow(myThrow) {}

	inline bool myThrow(void) const { return m_myThrow;}
};

#endif

class testInterface : public isg_interface {
private:
	bool m_endAutoTest;
	bool m_loopCounter;
	CURI_ULONG m_cnt;
	bool m_stressStart;
public:
    testInterface() { 
		m_endAutoTest = false;
		m_loopCounter = false;
		m_cnt = 0;
		m_stressStart = false;
		invoke(std::string("enable event"), std::string("group"));
	};
	~testInterface() {};

	CURI_ULONG loopCount(CURI_ULONG ul) { m_cnt = ul; m_loopCounter = true; return m_cnt;}
	inline bool endAutoTest(void)   { 
	    if (m_loopCounter) {
		if (!m_cnt)	
		    m_endAutoTest = true;
		// else m_cnt--;
		} return m_endAutoTest;}
	inline bool endAutoTest(bool b) { m_endAutoTest = b; return m_endAutoTest;}

    inline bool stressStart(bool doStress) {
		m_stressStart = doStress;
		return m_stressStart;
	}

    inline bool stressStart(void) {
		return m_stressStart;
	}

    inline bool decrementLoopCnt() {
	if (m_loopCounter) {
	    if (m_cnt > 0)
		m_cnt--;
	}
	return true;
    }

#ifdef _USE_MY_TRIGGER_FUNCTIONS_ // set this to have callbacks for the following events.
public:
	void showRuntime( const _TIMEVAL_& runTime)
	{
		int hrs = runTime.tv_sec / 3600;
		int mins = ((runTime.tv_sec % 3600) / 60);
		int secs = runTime.tv_sec %60;

		int msec = runTime.tv_usec / 1000;

		int usec = runTime.tv_usec % 1000;

		std::cout << "\t\tRan For : ";
		if (hrs) std::cout << hrs << " hours ";
		if (mins) std::cout << mins << " minutes ";
		if (secs) std::cout << secs << " seconds ";
		if (msec) std::cout << msec << " ms ";
		if (usec) std::cout << usec << " us ";
		std::cout << endl;
	}


	virtual bool equipmentStatusChange(const std::string &equipmentID, bool loadStatus, bool mappingEquipment, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime) {
		char tBuf[256];
		strftime(tBuf, 256, "%d/%b/%Y %H:%M:%S", localtime(&startTime.tv_sec));

		if (equipmentID.length() == 0) std::cout << "No equipment selected " << endl;
		else std::cout << "Equipment : (" <<	equipmentID	<< ") "	<< (loadStatus ? "loaded " : "unloaded ") << endl;

		if (loadStatus) {
			const std::string& lotSetting = get("Equipment Sets Lot ID");
			if (lotSetting.length() > 0) std::cout << "Equipment Sets Lot ID: " << lotSetting << endl;
		}


		std::cout << (mappingEquipment ? "Mapping " : "NOT mapping ");

		std::cout << "Started : " << tBuf << endl;

		showRuntime(runTime);

		if (loadStatus)	std::cout << "equipment Sites : " << getEquipmentSitesSupported() << std::endl;
		return true;
	}


	virtual bool lotStart(std::string &lotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime) {
		if (m_stressStart) std::cout << "*** lot start in ***" << std::endl;
		char tBuf[256];
		strftime(tBuf, 256, "%d/%b/%Y %H:%M:%S", localtime(&startTime.tv_sec));
		std::cout << "Lot: " << lotID << " Started : " <<  tBuf << endl;
		//		if (isMappingEquipment()) std::cout << "Curi Thinks it's mapping...." << endl;
		//               std::string u, mo;
		//                double si, dh, dw;
		//                long cx, cy;
		//                bool up, rp;
		//		if (getMapInfo(u, si, dh, dw, mo, cx, cy, up, rp)) std::cout << "Curi Thinks it's mapping...." << endl;

#if 0
		simpleTesterException tryOut(true);

		throw tryOut;
#endif

                set(std::string("Geringer Master:Lot Start Allowed"), std::string("true"));
        if (m_stressStart) {
			_SLEEP_MSEC_(5000); // Stresses the cross thread sequencing for getSitesReady as described in SPR 150340
			std::cout << "*** lot start out ***" << std::endl;
		}
		return true;
	}

	virtual bool subLotStart(std::string &subLotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime) {
		char tBuf[256];
		strftime(tBuf, 256, "%d/%b/%Y %H:%M:%S", localtime(&startTime.tv_sec));
		std::cout << "SubLot: " << subLotID << " Started : " <<  tBuf << endl;
		return true;
	}

	virtual bool mapStart(std::string &mapID, CURI_LONG &mapNumber, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime) {
		if (m_stressStart) std::cout << "*** map start in ***" << std::endl;
		char tBuf[256];
		strftime(tBuf, 256, "%d/%b/%Y %H:%M:%S", localtime(&startTime.tv_sec));

#ifdef SHOW_MODIFY_INFO_EXAMPLE
		char modMap[256];
		mapNumber++; // Modding everything.
		sprintf(modMap, "KnownMap:%" _CURI_STRINGIFY_(_CURI_LONG_FS_) , mapNumber);
		mapID = modMap;
#endif // SHOW_MODIFY_INFO_EXAMPLE

		std::cout << "Map: " << mapID << " mapNumber : " << mapNumber << " Started : " <<  tBuf << endl;
        if (m_stressStart) {
			_SLEEP_MSEC_(1000);  // Stresses the cross thread sequencing for getSitesReady as described in SPR 150340
			std::cout << "*** map start out ***" << std::endl;
		}
		return true;
	}

	virtual bool mapEnd(const std::string &mapID, const CURI_LONG mapNumber, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime) {
		if (m_stressStart) std::cout << "*** map end in ***" << std::endl;

		char tBuf[256];
		strftime(tBuf, 256, "%d/%b/%Y %H:%M:%S", localtime(&endTime.tv_sec));
		std::cout << "Map: " << mapID << " mapNumber : " << mapNumber << " Finished : " <<  tBuf << endl;

		showRuntime(runTime);
		std::cout << " runStatus: " << get("runStatus") << std::endl;

        if (m_stressStart) {
			_SLEEP_MSEC_(1000);  // Stresses the cross thread sequencing for getSitesReady as described in SPR 150340
			std::cout << "*** map end out ***" << std::endl;
		}
		return true;
	}

	virtual bool subLotEnd(const std::string &subLotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime) {
		char tBuf[256];
		strftime(tBuf, 256, "%d/%b/%Y %H:%M:%S", localtime(&endTime.tv_sec));
		std::cout << "SubLot: " << subLotID << " Finished : " <<  tBuf << endl;

		showRuntime(runTime);

		return true;
	}

	virtual bool lotEnd(const std::string &lotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime) {

		if (m_stressStart) std::cout << "*** lot end in ***" << std::endl;
//		if (isMappingEquipment()) m_endAutoTest = true;
		m_endAutoTest = true;


		char tBuf[256];
		strftime(tBuf, 256, "%d/%b/%Y %H:%M:%S", localtime(&endTime.tv_sec));
		std::cout << "Lot: " << lotID << " Finished : " <<  tBuf << endl;

		showRuntime(runTime);

        if (m_stressStart) {
			_SLEEP_MSEC_(5000); // Stresses the cross thread sequencing for getSitesReady as described in SPR 150340
			std::cout << "*** lot end out ***" << std::endl;
		}
		return true;
	}

	virtual bool modifySitesReady(const std::vector<CURI_LONG> &siteReadyList, std::vector<bool> &testDut, std::vector<bool> &binDut)
	{
		bool isChanged = false;
#if _TEST_START_LOCKS_
		std::cout << "In modifySitesReady: " << siteReadyList.size() << std::endl;
#endif

		// for (size_t idx = 0; idx < testDut.size(); idx++) { testDut[idx] = false; isChanged = true; }
		return isChanged;
	}

	virtual bool datalogUpdate(const CURI_LONG site, const std::string &token, const std::string &value, bool newToken) {
		if (site < 0) std::cout << "Global data : ";
		else		  std::cout << "Site " << site << " data : ";
		std::cout << endl;

		std::cout << "\t\tToken : " << token << endl;
		std::cout << "\t\tValue : " << value;

		if (newToken) std::cout << " : New Token";

		std::cout << endl;
		return true;
	}

	virtual bool onAlarm(   bool system_alarm, bool critical_alarm,
							const std::string alarmReference, const std::string& alarmStr, CURI_LONG alarmID,
							std::string& alarmReply, const _TIMEVAL_ &alarmTime)
	{
		std::cout << (system_alarm ? "System Alarm: " : "Equipment Alarm: ") << (critical_alarm ? "[Critical] " : "");
		std::cout << "Reference: [" << alarmReference << "] " << "Alarm: [" << alarmStr << "|" << alarmID << "] " << alarmReply << " ";

		char tBuf[256];
		strftime(tBuf, 256, "%d/%b/%Y %H:%M:%S", localtime(&alarmTime.tv_sec));

		std::cout << "At: [" << tBuf << "]" << std::endl;

		// Let's put the time and alarm token into the reply. The reply is passed to the equipment onAlarm() function.

		alarmReply = std::string(tBuf) + std::string(" [") + alarmStr + std::string("]");

		if (system_alarm || critical_alarm) m_endAutoTest = true;
		return true;
	}

	virtual bool clearAlarm(const std::string& alarmReference)
	{
		std::cout << "Clearing Alarm: [" << alarmReference << "]" << std::endl;
		return true;
	}

        virtual bool stateChange(const std::string& stateStr, const std::string& stateInfo, bool stateChanged, CURI_LONG stateKey, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime)
{
        std::cout << "State [" << stateStr << "] " << stateInfo << (stateChanged ? " " : " NOT ") << "changed ";

        char tBuf[256];
        strftime(tBuf, 256, "%d/%b/%Y %H:%M:%S", localtime(&markTime.tv_sec));

        std::cout << ": [" << tBuf << "]" << std::endl;

	showRuntime(runTime);


        return true;
}

	virtual bool syncGroupStart(const std::vector<CURI_LONG> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime)
	{
#if 0
		char tBuf[256];
		strftime(tBuf, 256, "%d/%b/%Y %H:%M:%S", localtime(&markTime.tv_sec));
		std::cout << "Sync Group Started: " <<  tBuf << endl;
		showRuntime(runTime);

#endif
		return true;
	}

	virtual bool syncGroupEnd(const std::vector<CURI_LONG> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime)
	{
#if 0
		char tBuf[256];
		strftime(tBuf, 256, "%d/%b/%Y %H:%M:%S", localtime(&markTime.tv_sec));
		std::cout << "Sync Group Ended: " <<  tBuf << endl;

		showRuntime(runTime);
#endif

#if _TEST_START_LOCKS_
		static bool flip = true;
		if (flip) invoke("Test Start", "Disable", false); // Disable start to tester, but allow polling for start, eg for real index time calculations
		else invoke("Test Start", "Disable All", false); // Disable all polling for start on the robot, eg when auto Z routine in operation
        flip = !flip;
#endif
		return true;
	}

	virtual bool onRobotCondition(const std::string& condition) {
		return true;
	}
	virtual bool stateChange(const std::string& stateStr, const std::string& stateInfo, bool stateChanged, CURI_LONG stateMajorKey,CURI_LONG stateMinorKey, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime) {
		return true;
	}
	virtual bool onPoll(const std::string& pollReference, const std::string& pollStr, CURI_LONG pollID, std::string& pollReply, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime) {
		std::cout << "Time to get polling working: " << pollReference << std::endl;
		if (pollReference.compare("The first Poll") == 0) return true;
		return false;
	}
	virtual bool onCommand(const std::string& command, const std::string& param1, CURI_ULONG param2, bool param3, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime) {
		return true;
	}
	virtual bool onUserError(CURI_LONG errorKey, const std::string& errMsg, CURI_LONG code, const std::string& codeStr, const std::vector<std::string>& options, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime) {
		return true;
	}
	virtual bool onUserErrorResponse(CURI_LONG errorKey, const std::vector<CURI_LONG>& vVals, const std::vector<std::string>& vStrs, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime) {
		return true;
	}
          // Called before the equipment is set, allows the user to translate the equipment name if needed.
        virtual bool validateEquipmentName(std::string& equipmentName,  const _TIMEVAL_& markTime, const _TIMEVAL_& runTime) {
		return true;
	}
        // This version is mispelled but kept for existing customers until marketing wants to remove it.
        virtual bool validateEqupmentName(std::string& equipmentName,  const _TIMEVAL_& markTime, const _TIMEVAL_& runTime) {
		return true;
	}
	virtual bool getAltEvents(isg::platform_interface::events* &altEvents) {
		return true;
	}
	virtual bool onLogCommunications(CURI_LONG cmdType, CURI_LONG errorCode, std::vector<std::string>& logData, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime) {
		return true;
	}



#endif // _USE_MY_TRIGGER_FUNCTIONS_ // set this to have callbacks for the following events.
};

#if 0

bool testRobotMemory(void);

int main (int argc, char *argv[])
{
	bool b = true;

	b = testRobotMemory();

	return 0;
}

bool testRobotMemory(void)
{

	testInterface robots;
	std::string l_Equipment("Simulate Probe");

	if (l_Equipment.length() > 0) {
		robots.invoke("setEquipment", l_Equipment);
	}

	const std::string& abc = robots.get("Current Equipment");

	std::cout << abc << std::endl;

	return true;
}

#endif

#if _TEST_START_LOCKS_

class CotherThread : public curi::utilities::CThreadCallback {
private:
	curi::utilities::CThread m_thread;
	testInterface *m_curi;
public:
	CotherThread() : m_curi (NULL) {}
	virtual ~CotherThread() { m_thread.stop(); }

	void go(testInterface *cif) {
		if (!cif) return;
		m_thread.stop();

		m_curi = cif;
		m_thread.setCallback(this);
		m_thread.start();
	}

private:
	bool run(CURI_LONG userID, void *pUserData) {

/*
		fd_set l_trigIn;
		struct timespec tv;
		int l_stdIn = 0;
*/

		while (!stopRequested()) {
/*
			FD_ZERO(&l_trigIn);
			FX_SET(l_stdIn, &l_trigIn);
		    tv.tv_sec = 1;
		    tv.tv_nsec = 0;

			if (pselect((1 + m_evxaBindSocket->sid()), &l_watchFd, NULL, NULL, &tv, NULL) > 0) {
				if (FD_ISSET(l_stdIn, &l_watchFd)) {
*/
					char stopOrGo = '\0';
					std::cin.read(&stopOrGo, 1);
					if ((stopOrGo | 0x20) == 's') {
						m_curi->invoke("Test Start", "Disable", false);
					}
					else if ((stopOrGo | 0x20) == 'a') {
						m_curi->invoke("Test Start", "Enable", false);
					}
					else if ((stopOrGo | 0x20) == 'b') {
						m_curi->invoke("Test Start", "Enable All", false);
					}
					else if ((stopOrGo | 0x20) == 'l') {
						m_curi->invoke("End Lot", "wait_end_DUT_test", false);
					}
/*
				}
			}
*/
		}

		return true;
	}
};

int runRobot(testInterface &robots, const std::string& equipName, bool doAutoTest = true, CURI_LONG nTesterSites = 512);
int runRobot2(testInterface &robots, const std::string& equipName, bool doAutoTest = true, CURI_LONG nTesterSites = 512);

int main (int argc, char *argv[], char *envp[])
{
    testInterface *robots = new testInterface;
    std::string l_Equipment("Simulate Probe");
//    std::string l_Equipment("DeltaCastleRS232");
//    std::string l_Equipment("Epson NS Series");



	CotherThread l_listen;
	l_listen.go(robots);
/*
	std::string myPollString("");


	robots->createPoll("The first Poll", "Some data for the poll", 1);
	robots->createPoll("The Second Poll", "Some other data for the poll", 2, myPollString, 200);

	robots->createPoll("The Second Poll", "And More other data for the poll", 2, myPollString, 200);

	std::string anotherString("");
	robots->createPoll("The Second Poll", "And More other data for the poll", 2, anotherString, 200);
	// Need second thread to change the allow test flag

    robots->invoke("start poll", "The first Poll", false);
    robots->invoke("start poll", "The Second Poll", false);
*/
    int ret = runRobot2(*robots, l_Equipment);

    delete robots;

    return ret;
}

int runRobot(testInterface &robots, const std::string& equipName, bool doAutoTest, CURI_LONG nTesterSites)
{


    robots.setNumTesterSites(nTesterSites);

    if (equipName.length() > 0) {
        robots.invoke("setEquipment", equipName);
    }

    const std::string& abc = robots.get("Current Equipment");

    std::cout << abc << std::endl;

    robots.invoke("Show Configurations");
    robots.invoke("Show All SetS/GetS Settings");

    std::cout << "Comms Interface: " << robots.get("Communications Interface") << std::endl;
    std::cout << "Comms Interface: " << robots.get(equipName + ":Communications Interface") << std::endl;

    std::string ca = "Current Equipment:" + robots.get("Communications Interface");
    std::string t("");
    std::string v("");
    robots.invoke(t = ca + ":Query", v = "");
    std::cout << t << " := " << robots.get(t) << std::endl;



    robots.invoke("oneshot", std::string("all sites"));

    if (!doAutoTest) return 0;

    CURI_ULONG l_minBin = 1;
    CURI_ULONG l_maxBin = 8;
    if (1 != sscanf(robots.get("Min Hard Bin").c_str(), "%" _CURI_STRINGIFY_(_CURI_ULONG_FS_) , &l_minBin)) l_minBin = 1;
    if (1 != sscanf(robots.get("Max Hard Bin").c_str(), "%" _CURI_STRINGIFY_(_CURI_ULONG_FS_) , &l_maxBin)) l_maxBin = 8;
    CURI_ULONG l_bin = l_minBin;
    size_t nSites = 0;
    CURI_LONG l_devNum = 0;

    // robots.invoke("start");

    while (!robots.endAutoTest()) {
        try {
            const i2iMap& sa = robots.getSitesReady();
            if ((nSites = sa.size()) > 0) {
                robots.testingSites(sa);

                if (robots.isMappingEquipment()) {

                    const mapInfoArray& theMapArray = robots.getMapCoOrdinates(sa);
                    size_t mIdx;
                    for (mIdx = 0; mIdx < theMapArray.size(); mIdx++) {
                        mapInfo curMap;
                        if (getVecElement(theMapArray, mIdx, curMap)) {
                            std::cout << "  S" << curMap.siteNumber;
                            std::cout << ":(X" << curMap.x;
                            std::cout << ",Y" << curMap.y << ")";
                        }
                    }
                    std::cout << std::endl;
                } else {
                    i2iMap::const_iterator sa_iter;
                    std::cout << "Sites: ";
                    for (sa_iter = sa.begin(); sa_iter != sa.end(); sa_iter++) {
                        robots.getDeviceNumber(l_devNum, sa_iter->second);
                        std::cout << sa_iter->second << "," << l_devNum << " ";
                    }

                    std::cout << std::endl;
                }
                for (size_t i = 0; i < nSites; i++) {
                    i2iMap::const_iterator iter = sa.find(i);
                    if (iter != sa.end()) {
                        CURI_LONG curSite = iter->second;
                        char nBuf[64];
                        sprintf(nBuf, "Bin_%" _CURI_STRINGIFY_(_CURI_LONG_FS_) , l_bin);
                        std::string sBinName(nBuf), hBinName(nBuf);
                        robots.setEndTest(curSite, (l_bin == 1 ? TEST_PASS : TEST_FAIL), l_bin, l_bin, false, sBinName, hBinName);
                    }
                }

                l_bin++;
                if (l_bin > l_maxBin) l_bin = l_minBin;

                // robots.invoke("WaitForBins");


robots.endAutoTest(false);
            }
        } catch (simpleTesterException&) {
            int i = 0;
            i++;
            _SLEEP_MSEC_(100);
        }
    }

    return 0;

}



int runRobot2(testInterface &robots, const std::string& equipName, bool doAutoTest, CURI_LONG nTesterSites)
{


    robots.setNumTesterSites(nTesterSites);

    if (equipName.length() > 0) {
        robots.invoke("setEquipment", equipName);
    }
	robots.invoke("Current Equipment:RS232:Direct", "Enable Wait On Write", false);

    const std::string& abc = robots.get("Current Equipment");

    std::cout << abc << std::endl;

    std::cout << "Comms Interface: " << robots.get("Communications Interface") << std::endl;
    std::cout << "Comms Interface: " << robots.get(equipName + ":Communications Interface") << std::endl;

    if (!doAutoTest) return 0;

    CURI_ULONG l_minBin = 1;
    CURI_ULONG l_maxBin = 8;
    if (1 != sscanf(robots.get("Min Hard Bin").c_str(), "%" _CURI_STRINGIFY_(_CURI_ULONG_FS_) , &l_minBin)) l_minBin = 1;
    if (1 != sscanf(robots.get("Max Hard Bin").c_str(), "%" _CURI_STRINGIFY_(_CURI_ULONG_FS_) , &l_maxBin)) l_maxBin = 8;
    CURI_ULONG l_bin = l_minBin;
    size_t nSites = 0;
    CURI_ULONG l_devNum = 0;

    robots.invoke("start");

    while (!robots.endAutoTest()) {
        try {
            const i2iMap& sa = robots.getSitesReady();
            if ((nSites = sa.size()) > 0) {
                robots.testingSites(sa);

#if 1
                if (robots.isMappingEquipment()) {
                    const mapInfoArray& theMapArray = robots.getMapCoOrdinates(sa);
                    size_t mIdx;
                    for (mIdx = 0; mIdx < theMapArray.size(); mIdx++) {
                        mapInfo curMap;
						if (getVecElement(theMapArray, mIdx, curMap)) {
                            std::cout << "  S" << curMap.siteNumber;
                            std::cout << ":(X" << curMap.x;
                            std::cout << ",Y" << curMap.y << ")";
                        }
                    }
                    std::cout << std::endl;
                } else {
                    i2iMap::const_iterator sa_iter;
                    std::cout << "Sites: ";
                    for (sa_iter = sa.begin(); sa_iter != sa.end(); sa_iter++) {
                        robots.getDeviceNumber(l_devNum, sa_iter->second);
                        std::cout << sa_iter->second << "," << l_devNum << " ";
                    }

                    std::cout << std::endl;
                }
#endif
                for (size_t i = 0; i < nSites; i++) {
                    i2iMap::const_iterator iter = sa.find(i);
                    if (iter != sa.end()) {
                        CURI_LONG curSite = iter->second;
                        char nBuf[64];
                        sprintf(nBuf, "Bin_%" _CURI_STRINGIFY_(_CURI_LONG_FS_) , l_bin);
                        std::string sBinName(nBuf), hBinName(nBuf);
                        robots.setEndTest(curSite, (l_bin == 1 ? TEST_PASS : TEST_FAIL), l_bin, l_bin, false, sBinName, hBinName);
                    }
                }

                l_bin++;
                if (l_bin > l_maxBin) l_bin = l_minBin;

                robots.invoke("WaitForBins");
            }
        } catch (simpleTesterException&) {
            int i = 0;
            i++;
            _SLEEP_MSEC_(100);
        }
    }

    return 0;

}


#else

int main (int argc, char *argv[])
{
	testInterface robots;
	int nPass = 0;
	int m_NumLots = 1;
	bool l_showCuriSettings = false;
	bool l_whichConfigFile=false;
	bool l_showCuriSettingsWithEquip = false;
	bool l_showSiteInfo = false;
	bool l_doTestLoop = true;
	bool l_showTimer = false;
	bool l_showDirectComms = false;
	bool l_doSleeps = true;
	bool l_doForceSite = false;
	bool l_julioTestingStuff = false;
	bool l_doTestAlarms = false;
	bool l_doTestDblContact = false;
	bool l_doTestSerial = false;
	bool l_useDefault = false;
	std::string l_Equipment("");
	bool l_showTurretShiftLogic = true;


#if (TEST_FOR_ASL_TTL)

	ASL_MAP_MEMORY f_mapMem = NULL;
	ASL_UNMAP_MEMORY f_unmapMem = NULL;
	int mapMemStatus = 0;


	HMODULE l_develLib = NULL;
	// bool l_exists = false;
	// Unless the user has set the paths (launcher etc), then we will not use mapmem
	std::string l_developStr("develop.dll");
	//if (!getEnvVar("CSC_VATE_BASE", l_developStr)) l_developStr = "C:\\ASL_NT";
	//l_developStr += "\\System\\bin\\develop.dll";
//	l_developStr = "C:\\DATA\\src tests\\TestLibLoads\\loadMe\\Debug\\loadMe.dll";


	//_TEST_FILE_EXIST_(l_developStr.c_str(), l_exists);

	CURI_ULONG l_mapMemTTL_Area = 0;
	bool l_isPci = true;
	bool l_haveArea = false;

//	if (l_exists && (NULL != (l_develLib = LoadLibrary(l_developStr.c_str())))) {
	if (NULL != (l_develLib = LoadLibrary(l_developStr.c_str()))) {
		f_mapMem = (ASL_MAP_MEMORY) GetProcAddress(l_develLib, "?HWMapMemory@@YAHXZ");
		f_unmapMem = (ASL_MAP_MEMORY) GetProcAddress(l_develLib, "?HWUnmapMemory@@YAHXZ");
		if ((mapMemStatus = f_mapMem())) {
			unsigned char ** l_handlerArea = (unsigned char **) GetProcAddress(l_develLib, "g_pHandlerArea");
			if (*l_handlerArea) {
				l_mapMemTTL_Area = (CURI_ULONG) *l_handlerArea + 2;
				l_isPci = true;
				l_haveArea = true;
			}
			else {
				int *l_pci = (int *) GetProcAddress(l_develLib ,"g_isPCICard");
				if (*l_pci == 0) {
					unsigned char ** l_TestHeadArea = (unsigned char **) GetProcAddress(l_develLib, "g_pTestHead");
					l_mapMemTTL_Area = (CURI_ULONG) *l_TestHeadArea + 0x0328;
					l_isPci = false;
					l_haveArea = true;
				}
			}
		}
		if (l_haveArea) {
			char buffer[1024];
			memset(buffer, 0, sizeof(buffer));
			sprintf(buffer, "0x%" _CURI_STRINGIFY_(_CURI_LONG_X_FS_) , l_mapMemTTL_Area);
			robots.set("TTL MAPMEM AREA", std::string(buffer));
			sprintf(buffer, "%s", (l_isPci ? "true" : "false"));
			robots.set("TTL ASL PCI CARD", buffer);
		}
	}
#endif

	int arg_idx = 1;
	while (arg_idx < argc) {
		if (_STRNICMP_("-showCuriSettings", argv[arg_idx]) == 0) l_showCuriSettings = true;
		else if (_STRNICMP_("-whichConfigFile", argv[arg_idx]) == 0) l_whichConfigFile=true;
		else if (_STRNICMP_("-showSiteInfo", argv[arg_idx]) == 0) l_showSiteInfo = true;
		else if (_STRNICMP_("-showTimer", argv[arg_idx]) == 0) l_showTimer = true;
		else if (_STRNICMP_("-showSerialPort", argv[arg_idx]) == 0)	l_julioTestingStuff = true;
		else if (_STRNICMP_("-showDirectComms", argv[arg_idx]) == 0) l_showDirectComms = true;
		else if (_STRNICMP_("-noTestLoop", argv[arg_idx]) == 0)	l_doTestLoop = false;
		else if (_STRNICMP_("-LoopCount", argv[arg_idx]) == 0) {
			arg_idx++;
			CURI_ULONG nCnt = 1;
			if (argv[arg_idx] != NULL) {
				sscanf(argv[arg_idx], "%" _CURI_STRINGIFY_(_CURI_ULONG_FS_) , &nCnt);
			}
			robots.loopCount(nCnt);
		}

		else if (_STRNICMP_("-noSleep", argv[arg_idx]) == 0) l_doSleeps = false;
		else if (_STRNICMP_("-equip", argv[arg_idx]) == 0) {
			arg_idx++;
			if (argv[arg_idx] != NULL) l_Equipment = std::string(argv[arg_idx]);
			l_showCuriSettingsWithEquip = true;

		}
		else if (_STRNICMP_("-doForceSite", argv[arg_idx]) == 0) l_doForceSite = true;
		else if (_STRNICMP_("-doTestSerial", argv[arg_idx]) == 0) l_doTestSerial = true;
		else if (_STRNICMP_("-doTestAlarms", argv[arg_idx]) == 0) l_doTestAlarms = true;
		else if (_STRNICMP_("-doTestDblContact", argv[arg_idx]) == 0) l_doTestDblContact = true;
		else if (_STRNICMP_("-doMultipleLots", argv[arg_idx]) == 0) {
			arg_idx++;
			if (argv[arg_idx] != NULL) {
				if (1 != sscanf(argv[arg_idx], "%d", &m_NumLots)) m_NumLots = 1;
			}
		}
		else if (_STRNICMP_("-useDefault", argv[arg_idx]) == 0)	l_useDefault = true;
		else if (_STRNICMP_("-stressStart", argv[arg_idx]) == 0) robots.stressStart(true);
		arg_idx++;
	}
	
	if (l_whichConfigFile) {
		robots.invoke("Show whichConfigFile");
		return 0;
	}
	
	
	robots.invoke("enable system event", std::string("Group|Poll;On Command"));

	std::cout << " runStatus: " << robots.get("runStatus") << std::endl;
	// This makes [My Lot ID] the test programs token for lot id's
	// If there is a lot<start/end> virtual function declared in the class, the token [My Lot ID] will
	// be passed as the access token to [Lot ID]
	robots.invoke(std::string("tie"), std::string("[Lot ID] [My Lot ID]"));

	robots.set(std::string("My Lot ID"), std::string("My Lot"));
	robots.set(std::string("Lot ID"), std::string("My Lot 123"));
	robots.set(std::string("Operator"), std::string("Any Operator"));


	std::cout << "Lot ID : " << robots.get("Lot ID") << endl;
	std::cout << "Unknown : " << robots.get("") << endl;

	std::string curEq;
	if (l_julioTestingStuff) {
		std::cout << "SERIAL TEST BEGIN\n";
		robots.invoke("Serial Link:COMM:Query", std::string("*TST?\n"));
		std::cout << "Read Serial1  : " << robots.get("Serial Link:COMM:Query") << endl;
		robots.invoke("Serial Link:COMM:Query", std::string("*STB?\n"));
		std::cout << "Read Serial2  : " << robots.get("Serial Link:COMM:Query") << endl;
		std::cout << "SERIAL TEST RESULT TST? for Multi-Meter" << "\n";
		std::cout << "SERIAL TEST END\n";
	}

	if (l_showDirectComms) {

		std::cout << "Lets try accessing the Spea..." << endl;

		std::string v("");
		std::string t("");
//		char l_buf[256];
//		robots.invoke(t = "SPEA H3000:TCPIP:Query", v = "QUERY");
//		std::cout << "Query SPEA     : " << robots.get(t) << endl;
	
		robots.invoke(t = "SPEA:RTA:Direct", v = "Comms 1 open");
		std::cout << "Comms 1 open : " << robots.get(t) << endl;

		robots.invoke(t = "SPEA:RTA:Direct", v = "GetStatus");
		std::cout << "GetStatus : " << robots.get(t) << endl;

		robots.invoke(t = "SPEA:RTA:Direct", v = "RotateTilt 0 0.0");
		std::cout << "RotateTilt 0 0.0 : " << robots.get(t) << endl;

		robots.invoke(t = "SPEA:RTA:Direct", v = "WaitUntilReady 7500");
		std::cout << "WaitUntilReady 7500 : " << robots.get(t) << endl;

		robots.invoke(t = "SPEA:RTA:Direct", v = "RotateTilt 0 90");
		std::cout << "RotateTilt 0 90 : " << robots.get(t) << endl;

		robots.invoke(t = "SPEA:RTA:Direct", v = "WaitUntilReady 7500");
		std::cout << "WaitUntilReady 7500 : " << robots.get(t) << endl;

		robots.invoke(t = "SPEA:RTA:Direct", v = "RotateTilt 180 -90");
		std::cout << "RotateTilt 180 -90 : " << robots.get(t) << endl;

		robots.invoke(t = "SPEA:RTA:Direct", v = "WaitUntilReady 7500");
		std::cout << "WaitUntilReady 7500 : " << robots.get(t) << endl;

		robots.invoke(t = "SPEA:RTA:Direct", v = "Power On");
		std::cout << "Power On : " << robots.get(t) << endl;

		robots.invoke(t = "SPEA:RTA:Direct", v = "Power Off");
		std::cout << "Power Off : " << robots.get(t) << endl;

		robots.invoke(t = "SPEA:RTA:Direct", v = "Comms 1 Close");
		std::cout << "Comms 1 Close : " << robots.get(t) << endl;

		std::cout << "Comms 1 open : Start" << endl;
		robots.invoke(t = "SPEA:RTA:Direct", v = "Comms 1 open");
		std::cout << "Comms 1 open : " << robots.get(t) << endl;

	}

	if (!l_useDefault) {
		robots.invoke("setEquipment", l_Equipment);
	}
	else
		l_Equipment=robots.get("Default Equipment");

	std::cout << " runStatus: " << robots.get("runStatus") << std::endl;

#if 0
	if (l_showDirectComms) {
		std::cout << "Lets try accessing the TTL port..." << endl;

		std::string v("");
		std::string t("");
		robots.invoke(t = "TTL Simple:TTL:Write", v = "Set Switch: 0x00");
		std::cout << v << " Status  : " << robots.get(t) << endl;
		robots.invoke(t = "TTL Simple:TTL:Read", v = "Connect Status");
		std::cout << v << " Status  : " << robots.get(t) << endl;
	}
#endif
	if (l_showCuriSettings) {
	        if(l_showCuriSettingsWithEquip||l_useDefault){
			robots.invoke("Show Single Configuration",l_Equipment);
		}
		else{
			// Lets see what CURI thinks it has, it will be dumped to standard out
			robots.invoke("Show Configurations");
			
			// Lets look at all the variables that CURI is keeping track of.
			robots.invoke("Show All SetS/GetS Settings");
		}
	}

	std::cout << "Current Equipment is : " << (curEq = robots.get("Current Equipment")) << endl;

	if(l_showCuriSettingsWithEquip||l_useDefault){
	
	}
	else{ 	
		// Lets see what the equipment can do:
		if (curEq.length() > 0) {
			std::cout << "Equipment Sets Lot ID    : " << (curEq = robots.get("Current Equipment:Equipment Sets Lot ID")) << endl;
			std::cout << "Equipment Sets Map ID    : " << (curEq = robots.get("Equipment Sets Map ID")) << endl;
			std::cout << "Equipment Sets SubLot ID : " << (curEq = robots.get("Equipment Sets SubLot ID")) << endl;
		}
		
		std::string v("");
		std::string t("");
		robots.invoke(t = "Current Equipment:Equipment Command:command1", v = "param1");
		std::cout << t << ": " << robots.get(t) << endl;
		robots.invoke(t = "Equipment Command:command2", v = "param2");
		std::cout << t << ": " << robots.get(t) << endl;
		robots.invoke(t = "Equipment Command:command3", v = "");
		std::cout << t << ": " << robots.get(t) << endl;
		robots.invoke(t = "Current Equipment:Equipment Command:command4", v = "");
		std::cout << t << ": " << robots.get(t) << endl;
	}


	// robots.setNumTesterSites(512); // Creates 512 syncronous sites.
	robots.setNumTesterSites(5000); // Creates 5000 syncronous sites.
	// robots.setNumTesterSites(32); // Creates 512 syncronous sites.
	// robots.setNumTesterSites(1); // Creates 512 syncronous sites.

	int nSites = 0, i = 0;
	size_t idx = 0;
	int curSite = 0;

	const strArray& equipmentList = robots.getSarray("EquipmentList");
	for (idx = 0; idx < equipmentList.size(); idx++) {
		std::string cmd;
		if (getVecElement(equipmentList, idx, cmd)) {
			if(l_showCuriSettingsWithEquip||l_useDefault){
					
			}
			else{ 				
				std::cout << "Found equipment : " << cmd << endl;
			}
		}
	}

	if (l_doTestAlarms) {
		bool ok = robots.invoke(std::string("ALARM ON"), std::string("Show User System Alarm"));
		// Look at what the callback gave as a reply.
		if (ok) {
			std::cout << "Alarm Response: " << robots.get("SYSTEM:Show User System Alarm") << std::endl;
		}
		if (ok)	robots.invoke(std::string("ALARM OFF"), std::string("Show User System Alarm"));

		ok = robots.invoke(std::string("WARNING ON"), std::string("Show User System Warning (non-critical alarm)"));
		if (ok) {
			std::cout << "Warning Response: " << robots.get("SYSTEM:Show User System Warning (non-critical alarm)") << std::endl;
		}
		if (ok)	robots.invoke(std::string("WARNING OFF"), std::string("Show User System Warning (non-critical alarm)"));
	}

#if 0
	if (l_doTestDblContact) {
		unsigned int idx = 0;
		std::string qStr = robots.get("Current Equipment");
		qStr+= std::string(":TTL:Query");
		for (idx = 0; idx < 50; idx++) {
			std::string dblContact = "DOUBLE CONTACT";
			std::cout << qStr << " (" << dblContact << ") : ";
			try {
				robots.invoke(qStr, std::string("DOUBLE CONTACT"), false);
				const std::string& reply = robots.get(qStr);
				std::cout << reply;
			}
			catch (...) {
				std::cout << " FAILED";
			}
			std::cout << std::endl;
		}
	}
#endif

	if (l_doTestSerial) {
		std::string v("");
		std::string t("");

//		robots.invoke(t = "Serial Link:RS232:Write", v = "Hello out there");
		int l_cnt = 0;

		do {
			robots.invoke(t = "Serial Link:RS232:Read", v = "");
			const std::string& r = robots.get(t);
			if (r.length() != 0) {
				if (r.compare("FAIL") != 0) {
					std::cout << "Read : " << r << endl;
					l_cnt++;
				}
			}
		} while (l_cnt != 5);



	}
	CURI_ULONG l_minBin = 1;
	CURI_ULONG l_maxBin = 8;
        if (1 != sscanf(robots.get("Min Hard Bin").c_str(), "%" _CURI_STRINGIFY_(_CURI_ULONG_FS_) , &l_minBin)) l_minBin = 1;
        if (1 != sscanf(robots.get("Max Hard Bin").c_str(), "%" _CURI_STRINGIFY_(_CURI_ULONG_FS_) , &l_maxBin)) l_maxBin = 8;
	CURI_ULONG l_bin = l_minBin;
	CURI_ULONG zeroPass = 0;
	for (int lotIdx = 0; lotIdx < m_NumLots; lotIdx++) {
		if (l_doTestLoop) {
			std::cout << "About to start testing..." << endl;
			robots.invoke("start");
//	std::cout << " runStatus: " << robots.get("runStatus") << std::endl;
//
//			robots.invoke("suspend");
//	std::cout << " runStatus: " << robots.get("runStatus") << std::endl;
//			robots.invoke("resume");
//	std::cout << " runStatus: " << robots.get("runStatus") << std::endl;
			robots.invoke("Current Equipment:RS232:Query", std::string(""));

				if (l_showTimer) {
					robots.set(std::string("Timer Result"), (CURI_LONG) 0);
					robots.invoke("Start Timer");
				}

#ifdef REVIEW_UPH_TIME
				cmos_PrecisionTimer g_timeMe;
#endif

				while (!robots.endAutoTest()) {

				if (l_doTestAlarms) {
					static CURI_LONG counter = 0;
					if (counter > 100) counter = 0;

					if (counter == 10) robots.invoke(std::string("ALARM ON"), std::string("Simple Alarm"));
					if (counter == 20) robots.invoke(std::string("ALARM OFF"), std::string("Simple Alarm"));
					if (counter == 30) robots.invoke(std::string("WARNING ON"), std::string("Simple Warning"));
					if (counter == 40) robots.invoke(std::string("WARNING OFF"), std::string("Simple Warning"));
					char cntBuf[64];
					sprintf(cntBuf, "%-3" _CURI_STRINGIFY_(_CURI_LONG_FS_)  ": ", counter);
					std::cout << cntBuf;
					counter++;
				}


				try {

						zeroPass++;
					const i2iMap& sa = robots.getSitesReady();

                    static bool ping = true;
                    if (robots.stressStart() && (sa.size() > 0)) { std::cout << (ping ? "ping" : "pong") << std::endl; ping = !ping; }
					if (ping && ((nSites = sa.size()) > 0)) { // using ping, causes test start to be ignored every other device, emulating SPR 150173
						if (robots.stressStart()) std::cout << " SITES "; // Show when sites get sites ready returned for SPR 150340
						zeroPass = 0;
#ifdef REVIEW_UPH_TIME
			g_timeMe.mark();
			std::cout << "S2S: " << g_timeMe.getTimeStr(true) << std::endl;
#endif
						if (l_showTimer) {
							robots.invoke(std::string("Stop Timer"), std::string("Timer Result"));
							cout << "\tIndex Checker: " << (sa.size() ? "* " : "  " ) << robots.get("Timer Result") << endl;
							robots.invoke("Start Timer");
						}

						if (l_doTestDblContact) {
							std::string qStr = robots.get("Current Equipment");
							qStr+= std::string(":TTL:Query");
							std::string dblContact = "DOUBLE CONTACT";
       	                         			robots.invoke(qStr, dblContact, false);
       	                         			const std::string& reply = robots.get(qStr);
                                			std::cout << "Double Contact Status: " << reply << std::endl;
						}
						// Lets just tell it to test the sites it gave.
						robots.testingSites(sa);
						/*
						size_t mIdx;
						int mSite;
						for (mIdx = 0; mIdx < sa.size(); mIdx++) {
						if (getConstMapElement(sa, mIdx, mSite)) {
						robots.testingSite(mSite);
						}
						}
						*/
						CURI_LONG l_devNum = -1;
						if (l_showSiteInfo) {
							i2iMap::const_iterator sa_iter;
							std::cout << "Sites: ";
							for (sa_iter = sa.begin(); sa_iter != sa.end(); sa_iter++) {
                                                                bool l_retest = false;
                                                                robots.getRetestFlag(l_retest, sa_iter->second);
								robots.getDeviceNumber(l_devNum, sa_iter->second);
								std::cout << sa_iter->second << (l_retest ? " (R)" : "") << "," << l_devNum << " ";
							}

							std::cout << std::endl;

							if(l_showTurretShiftLogic)
							{
								const std::string sNames[4] = { "NA", "FT", "RT", "QA" };

								std::string sEqpName = robots.get("Current Equipment");
								if(!sEqpName.empty())
								{
									std::string sSiteToken = sEqpName + ":SiteTestType";
									std::string sAllSitesToken = sEqpName + ":TestType";
									//std::string sType = robots.get("Current Equipment:TestType");

									for (sa_iter = sa.begin(); sa_iter != sa.end(); sa_iter++)
									{
										const std::string& s = robots.get(sSiteToken, sa_iter->second);
										if(!s.empty())
										{
											int n = *s.c_str() - '0';

											std::cout << sa_iter->second << "  type = '" << sNames[n] << "' ( " << s << " )" << ";" << std::endl;
										}
									}

									const std::string& sAll = robots.get(sAllSitesToken);
									if(!sAll.empty())
										std::cout << "All sites type = ' " << sAll << " '" << std::endl;
								}
							}
						}
						if (robots.isMappingEquipment()) {

							if (l_showSiteInfo) {
								const mapInfoArray& theMapArray = robots.getMapCoOrdinates(sa);
								size_t mIdx;
								for (mIdx = 0; mIdx < theMapArray.size(); mIdx++) {
									mapInfo curMap;
									if (getVecElement(theMapArray, mIdx, curMap)) {
										std::cout << "  S" << curMap.siteNumber;
										std::cout << ":(X" << curMap.x;
										std::cout << ",Y" << curMap.y << ")";
									}
								}
								std::cout << endl;
							}
						}


						if (l_doSleeps)	_SLEEP_MSEC_(500);
						// else _SLEEP_USEC_(0);

						for (i = 0; i < nSites; i++) {
							i2iMap::const_iterator iter = sa.find(i);
							if (iter != sa.end()) {
								curSite = iter->second;
								char nBuf[64];
								// long l_bin = 0; // force to long, ignoring main value.
								// robots.getDeviceNumber(l_bin, curSite);
								// l_bin &= 0x0FF;
								// l_bin = (curSite%4)+10;
								sprintf(nBuf, "Bin_%" _CURI_STRINGIFY_(_CURI_LONG_FS_) , l_bin);
								std::string sBinName(nBuf), hBinName(nBuf);
								robots.setEndTest(curSite, (l_bin == 1 ? TEST_PASS : TEST_FAIL), l_bin, l_bin, false, sBinName, hBinName);
							}
						}

						// decrement loop count if enabled.						// 
						robots.decrementLoopCnt();

						l_bin++;
						if (l_bin > l_maxBin) l_bin = l_minBin;

						if (!robots.isMappingEquipment()) {
							// nPass++;
							if (nPass > 99) {
								// robots.invoke(std::string("End Lot"));
								// robots.invoke(std::string("START"));
								nPass = 0;
							}
						}
					robots.invoke("WaitForBins");
					if (l_showTimer) {
						robots.invoke(std::string("Stop Timer"), std::string("Timer Result"));
						cout << "\tTimed Result: " << robots.get("Timer Result") << endl;
						robots.invoke("Start Timer");
					}
					}
					else if (l_doForceSite) {
						robots.invoke(std::string("DO FORCE SOT"), std::string("Sites: 2 4 6 8"));
						_SLEEP_USEC_(10); // Just because...
					}
					else {
						if (l_doSleeps)	_SLEEP_MSEC_(100);
						// else	_SLEEP_USEC_(0); // Allow blocking on 20ms resolution
					}
#ifdef PRE33
				}
				catch (...) {
					if (l_doSleeps)	_SLEEP_MSEC_(100);
					// else	_SLEEP_USEC_(0);
				}
#else
				}
				catch (simpleTesterException&) {
					int i = 0;
					i++;
					if (l_doSleeps)	_SLEEP_MSEC_(100);
				}
#endif


			};
		}
		robots.endAutoTest(false);
	}

	std::cout << " runStatus: " << robots.get("runStatus") << std::endl;

#if (TEST_FOR_ASL_TTL)
	if (f_unmapMem != NULL && mapMemStatus) mapMemStatus = f_unmapMem();
#endif


	return(0);
}

#endif

