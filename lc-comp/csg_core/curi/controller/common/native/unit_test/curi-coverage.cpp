#ifndef FRED
#include <iostream>
#include "cmos_curi_interface.h"

using namespace std;


class RobotInterface : public isg_interface
{
public:
	RobotInterface();
	~RobotInterface();

	bool isEndOfLot();
	void clearEndOfLot();
	int numDevicesTested();

	virtual bool equipmentStatusChange(const string &equipmentId,
	                                   bool loadStatus,
	                                   bool mappingEquipment,
	                                   const timeval &startTime,
	                                   const timeval &runTime);
	virtual bool lotStart(string &lotId,
	                      const timeval &startTime, const timeval &runTime);
	virtual bool lotEnd(const string &lotId,
	                    const timeval &endTime, const timeval &runTime);
	virtual bool subLotStart(string &subLotId,
	                         const timeval &endTime, const timeval &runTime);
	virtual bool subLotEnd(const string &subLotId,
	                       const timeval &endTime, const timeval &runTime);
	virtual bool mapStart(string &mapId, CURI_LONG &mapNumber,
	                      const timeval &startTime, const timeval &runTime);
	virtual bool mapEnd(const string &mapId, CURI_LONG mapNumber,
	                    const timeval &endTime, const timeval &runTime);
	virtual bool deviceStart(CURI_LONG site, CURI_LONG &deviceNumber, bool isMap,
	                         const mapInfo &currentMapInfo, bool &isRetest,
	                         const timeval &startTime, const timeval &runTime);
	virtual bool deviceEnd(CURI_LONG deviceNumber, binInfo &currentBinInfo,
	                       bool isMap, const mapInfo &currentMapInfo,
	                       const timeval &startTime, const timeval &runTime);
	virtual bool modifySitesReady(const vector<CURI_LONG> &siteReadyList,
	                              vector<bool> &testDut, vector<bool> &binDut);

private:
	int devicesTested;
	bool endOfLot;
};


RobotInterface::RobotInterface()
{
	devicesTested = 0;
	endOfLot = false;
}


RobotInterface::~RobotInterface()
{
}


bool RobotInterface::equipmentStatusChange(const string &equipmentId,
	                                   bool loadStatus,
	                                   bool mappingEquipment,
	                                   const timeval &startTime,
	                                   const timeval &runTime)
{
	cout << " - Equipment " << (loadStatus ? "loaded" : "unloaded") << endl;

	if (loadStatus)
		cout << " - Equipment supports " << getEquipmentSitesSupported() << " sites" << endl;

	return true;
}


bool RobotInterface::lotStart(string &lotId, const timeval &startTime, const timeval &runTime)
{
	cout << " - Lot " << lotId << " start" << endl;

#if 0
		simpleTesterException tryOut(true);

		throw tryOut;
#endif

	return true;
}


bool RobotInterface::lotEnd(const string &lotId,
	                        const timeval &endTime, const timeval &runTime)
{
	cout << " - Lot " << lotId << " end" << endl;

	endOfLot = true;

	return true;
}


bool RobotInterface::subLotStart(string &subLotId,
	                             const timeval &endTime, const timeval &runTime)
{
	std::cout << "   - SubLot " << subLotId << " start" << endl;

	return true;
}


bool RobotInterface::subLotEnd(const string &subLotId,
	                           const timeval &endTime, const timeval &runTime)
{
	std::cout << "   - SubLot " << subLotId << " end" << endl;

	return true;
}


bool RobotInterface::mapStart(string &mapId, CURI_LONG &mapNumber,
                              const timeval &startTime, const timeval &runTime)
{
	std::cout << "   - Map " << mapId << " start" << endl;

	return true;
}


bool RobotInterface::mapEnd(const string &mapId, CURI_LONG mapNumber,
                            const timeval &endTime, const timeval &runTime)
{
	std::cout << "   - Map " << mapId << " end" << endl;

	return true;
}


bool RobotInterface::deviceStart(CURI_LONG site, CURI_LONG &deviceNumber, bool isMap,
                                 const mapInfo &currentMapInfo, bool &isRetest,
                                 const timeval &startTime, const timeval &runTime)
{
	return true;
}


bool RobotInterface::deviceEnd(CURI_LONG deviceNumber, binInfo &currentBinInfo,
                               bool isMap, const mapInfo &currentMapInfo,
                               const timeval &startTime, const timeval &runTime)
{
	++devicesTested;

	return true;
}


bool RobotInterface::modifySitesReady(const vector<CURI_LONG> &siteReadyList,
	                                  vector<bool> &testDut, vector<bool> &binDut)
{
	return true;
}


bool RobotInterface::isEndOfLot()
{
	return endOfLot;
}


void RobotInterface::clearEndOfLot()
{
	devicesTested = 0;
	endOfLot = false;
}


int RobotInterface::numDevicesTested()
{
	return devicesTested;
}


static void loadEquipment(RobotInterface &robot)
{
	const strArray &list = robot.getSarray("EquipmentList");
	cout << "Found " << list.size() << " equipments" << endl;

	cout << "Setting equipment to 'Does Not Exist'" << endl;
	robot.invoke("setEquipment", "Does Not Exist");

	cout << "Setting equipment to '" << list[0] << "'" << endl;
	robot.invoke("setEquipment", list[0]);

	cout << "Setting equipment to blank" << endl;
	robot.invoke("setEquipment", "");

	cout << "Current Equipment is now " << robot.get("Current Equipment") << endl;
}


static void runLot(RobotInterface &robot)
{
	int totalDevicesTested = 0;

	// Tell the robot how many sites the tester can do.

	robot.setNumTesterSites(64);

	// Start the lot.

	cout << "Invoking start" << endl;

	robot.clearEndOfLot();
	robot.invoke("start");

	// Keep going until the end of lot has been received.

	while (!robot.isEndOfLot())
	{
		// Ask the handler if there are any sites ready to test.

		const i2iMap &sa = robot.getSitesReady();

		if (sa.size() == 0)
		{
			usleep(0);	// Yield the processor to avoid a busy loop.
			continue;
		}

		// There are some sites ready to test so tell the handler which
		// sites the tester is going to test. (All of them.)

		robot.testingSites(sa);

		// Here is where we would tell the tester to run the test flow.

		totalDevicesTested += sa.size();

		// When the tester has finished, we need to
		// tell the handler where to bin each site.

		i2iMap::const_iterator it;
		for (it = sa.begin(); it != sa.end(); ++it)
		{
			int curSite = it->second;

			robot.setEndTest(curSite, TEST_PASS, 1, 1, false, "Bin_1", "Bin_1");
		}

		// Wait for the binning to complete. Strictly
		// speaking, this may not be necessary.

		robot.invoke("WaitForBins");
	}

	cout << "Robot tested " << totalDevicesTested << " devices" << endl;
	cout << "Equipment tested " << robot.numDevicesTested() << " devices" << endl;
}


int main(int argc, char *argv[])
{
	cout << "\nTesting libcuri.so coverage" << endl;

	RobotInterface robot;

	loadEquipment(robot);

	for (int i = 0; i < 3; ++i)
		runLot(robot);
}

#else

#include <cmos_curi_platform.h>
#include <cmos_PrecisionTimer.h>
#include <cmos_curi_interface.h>
#include <curi_utils_thread.h>
#include <iostream>
#include <signal.h>
#define _TEST_START_LOCKS_	0

#if (defined(WIN32) || defined(_WINDOWS))
	#define TEST_FOR_ASL_TTL 1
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
	uint32_t m_cnt;
	bool m_stressStart;
public:
	testInterface() { 
		m_endAutoTest = false;
		m_loopCounter = false;
		m_cnt = 0;
		m_stressStart = false;
		invoke("enable event", "group");
	};
	~testInterface() {};

	CURI_ULONG loopCount(CURI_ULONG ul) { m_cnt = ul; m_loopCounter = true; return m_cnt;}
	inline bool endAutoTest(void)   { if (m_loopCounter) {
			if (!m_cnt)	m_endAutoTest = true;
			else m_cnt--;
		}return m_endAutoTest;}
	inline bool endAutoTest(bool b) { m_endAutoTest = b; return m_endAutoTest;}

    inline bool stressStart(bool doStress) {
		m_stressStart = doStress;
		return m_stressStart;
	}

    inline bool stressStart(void) {
		return m_stressStart;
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

		if (equipmentID.length() == 0) std::cout << "No equipment selected ";
		else std::cout << "Equipment : (" <<	equipmentID	<< ") "	<< (loadStatus ? "loaded " : "unloaded ");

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

    uint32_t l_minBin = 1;
    uint32_t l_maxBin = 8;
    if (1 != sscanf(robots.get("Min Hard Bin").c_str(), "%u", &l_minBin)) l_minBin = 1;
    if (1 != sscanf(robots.get("Max Hard Bin").c_str(), "%u", &l_maxBin)) l_maxBin = 8;
    uint32_t l_bin = l_minBin;
    size_t nSites = 0;
    int32_t l_devNum = 0;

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
                        int32_t curSite = iter->second;
                        char nBuf[64];
                        sprintf(nBuf, "Bin_%d", l_bin);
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

    uint32_t l_minBin = 1;
    uint32_t l_maxBin = 8;
    if (1 != sscanf(robots.get("Min Hard Bin").c_str(), "%u", &l_minBin)) l_minBin = 1;
    if (1 != sscanf(robots.get("Max Hard Bin").c_str(), "%u", &l_maxBin)) l_maxBin = 8;
    uint32_t l_bin = l_minBin;
    size_t nSites = 0;
    int32_t l_devNum = 0;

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
                        int32_t curSite = iter->second;
                        char nBuf[64];
                        sprintf(nBuf, "Bin_%d", l_bin);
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
	std::string l_Equipment("");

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

	robots.invoke("setEquipment", l_Equipment);

	std::cout << " runStatus: " << robots.get("runStatus") << std::endl;

	std::cout << "Current Equipment is : " << (curEq = robots.get("Current Equipment")) << endl;

		// Lets see what the equipment can do:
		if (curEq.length() > 0) {
			std::cout << "Equipment Sets Lot ID    : " << (curEq = robots.get("Current Equipment:Equipment Sets Lot ID")) << endl;
			std::cout << "Equipment Sets Map ID    : " << (curEq = robots.get("Equipment Sets Map ID")) << endl;
			std::cout << "Equipment Sets SubLot ID : " << (curEq = robots.get("Equipment Sets SubLot ID")) << endl;
		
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
	//size_t idx = 0;
	int curSite = 0;

	/*const strArray& equipmentList = robots.getSarray("EquipmentList");
	for (idx = 0; idx < equipmentList.size(); idx++) {
		std::string cmd;
		if (getVecElement(equipmentList, idx, cmd)) {
				std::cout << "Found equipment : " << cmd << endl;
		}
	}*/

	uint32_t l_minBin = 1;
	uint32_t l_maxBin = 8;
        if (1 != sscanf(robots.get("Min Hard Bin").c_str(), "%u", &l_minBin)) l_minBin = 1;
        if (1 != sscanf(robots.get("Max Hard Bin").c_str(), "%u", &l_maxBin)) l_maxBin = 8;
	uint32_t l_bin = l_minBin;

			std::cout << "About to start testing..." << endl;
			robots.invoke("start");
//	std::cout << " runStatus: " << robots.get("runStatus") << std::endl;
//
//			robots.invoke("suspend");
//	std::cout << " runStatus: " << robots.get("runStatus") << std::endl;
//			robots.invoke("resume");
//	std::cout << " runStatus: " << robots.get("runStatus") << std::endl;
			robots.invoke("Current Equipment:RS232:Query", std::string(""));

				while (!robots.endAutoTest()) {

				try {

					const i2iMap& sa = robots.getSitesReady();

					if ((nSites = sa.size()) > 0) { // using ping, causes test start to be ignored every other device, emulating SPR 150173

						// Lets just tell it to test the sites it gave.
						//??cout << "Calling robots.testingSites" << endl;
						robots.testingSites(sa);
						//??cout << "Done robots.testingSites" << endl;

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
								sprintf(nBuf, "Bin_%d", l_bin);
								std::string sBinName(nBuf), hBinName(nBuf);
								robots.setEndTest(curSite, (l_bin == 1 ? TEST_PASS : TEST_FAIL), l_bin, l_bin, false, sBinName, hBinName);
							}
						}

						l_bin++;
						if (l_bin > l_maxBin) l_bin = l_minBin;

						//??if (!robots.isMappingEquipment()) {
						//??}
					robots.invoke("WaitForBins");
					}
					else {
						// else	_SLEEP_USEC_(0); // Allow blocking on 20ms resolution
					}
				}
				catch (simpleTesterException&) {
					int i = 0;
					i++;
				}
			};
		robots.endAutoTest(false);

	std::cout << " runStatus: " << robots.get("runStatus") << std::endl;

	return(0);
}

#endif
#endif // FRED
