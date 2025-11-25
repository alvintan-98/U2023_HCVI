#include <cmos_curi_platform.h>
#include <cmos_PrecisionTimer.h>
#include <cmos_curi_interface.h>
#include <iostream>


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
	unsigned long m_cnt;
public:
	testInterface() { m_endAutoTest = false; m_loopCounter = false; m_cnt = 0;};
	~testInterface() {};

	unsigned long loopCount(unsigned long ul) { m_cnt = ul; m_loopCounter = true; return m_cnt;}
	inline bool endAutoTest(void)   { if (m_loopCounter) {
			if (!m_cnt)	m_endAutoTest = true;
			else m_cnt--;
		}return m_endAutoTest;}
	inline bool endAutoTest(bool b) { m_endAutoTest = b; return m_endAutoTest;}

#ifdef _USE_MY_TRIGGER_FUNCTIONS_ // set this to have callbacks for the following events.
public:
	void showRuntime( const _TIMEVAL_& runTime)
	{
		int hrs = runTime.tv_sec / 3600;
		int mins = ((runTime.tv_sec % 3600) / 60);
		int secs = runTime.tv_sec %60;

		int msec = runTime.tv_usec / 1000;

		int usec = runTime.tv_usec % 1000;

		cout << "\t\tRan For : ";
		if (hrs) cout << hrs << " hours ";
		if (mins) cout << mins << " minutes ";
		if (secs) cout << secs << " seconds ";
		if (msec) cout << msec << " ms ";
		if (usec) cout << usec << " us ";
		cout << endl;
	}


	virtual bool equipmentStatusChange(const std::string &equipmentID, bool loadStatus, bool mappingEquipment, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime) {
		char tBuf[256];
		strftime(tBuf, 256, "%d/%b/%Y %H:%M:%S", localtime(&startTime.tv_sec));

		if (equipmentID.length() == 0) cout << "No equipment selected ";
		else cout << "Equipment : (" <<	equipmentID	<< ") "	<< (loadStatus ? "loaded " : "unloaded ");

		if (loadStatus) {
			const std::string& lotSetting = get("Equipment Sets Lot ID");
			if (lotSetting.length() > 0) cout << "Equipment Sets Lot ID: " << lotSetting << endl;
		}


		cout << (mappingEquipment ? "Mapping " : "NOT mapping ");

		cout << "Started : " << tBuf << endl;

		showRuntime(runTime);

		if (loadStatus)	std::cout << "equipment Sites : " << getEquipmentSitesSupported() << std::endl;
		return true;
	}


	virtual bool lotStart(std::string &lotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime) {
		char tBuf[256];
		strftime(tBuf, 256, "%d/%b/%Y %H:%M:%S", localtime(&startTime.tv_sec));
		cout << "Lot: " << lotID << " Started : " <<  tBuf << endl;
		//		if (isMappingEquipment()) cout << "Curi Thinks it's mapping...." << endl;
		//               std::string u, mo;
		//                double si, dh, dw;
		//                long cx, cy;
		//                bool up, rp;
		//		if (getMapInfo(u, si, dh, dw, mo, cx, cy, up, rp)) cout << "Curi Thinks it's mapping...." << endl;

#if 0
		simpleTesterException tryOut(true);

		throw tryOut;
#endif

                set(std::string("Geringer Master:Lot Start Allowed"), std::string("true"));
		return true;
	}

	virtual bool subLotStart(std::string &subLotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime) {
		char tBuf[256];
		strftime(tBuf, 256, "%d/%b/%Y %H:%M:%S", localtime(&startTime.tv_sec));
		cout << "SubLot: " << subLotID << " Started : " <<  tBuf << endl;
		return true;
	}

	virtual bool mapStart(std::string &mapID, long &mapNumber, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime) {
		char tBuf[256];
		strftime(tBuf, 256, "%d/%b/%Y %H:%M:%S", localtime(&startTime.tv_sec));

#ifdef SHOW_MODIFY_INFO_EXAMPLE
		char modMap[256];
		mapNumber++; // Modding everything.
		sprintf(modMap, "KnownMap:%d", mapNumber);
		mapID = modMap;
#endif // SHOW_MODIFY_INFO_EXAMPLE

		cout << "Map: " << mapID << " mapNumber : " << mapNumber << " Started : " <<  tBuf << endl;
		return true;
	}

	virtual bool mapEnd(const std::string &mapID, const long mapNumber, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime) {

		char tBuf[256];
		strftime(tBuf, 256, "%d/%b/%Y %H:%M:%S", localtime(&endTime.tv_sec));
		cout << "Map: " << mapID << " mapNumber : " << mapNumber << " Finished : " <<  tBuf << endl;

		showRuntime(runTime);

		return true;
	}

	virtual bool subLotEnd(const std::string &subLotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime) {
		char tBuf[256];
		strftime(tBuf, 256, "%d/%b/%Y %H:%M:%S", localtime(&endTime.tv_sec));
		cout << "SubLot: " << subLotID << " Finished : " <<  tBuf << endl;

		showRuntime(runTime);

		return true;
	}

	virtual bool lotEnd(const std::string &lotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime) {

		if (isMappingEquipment()) m_endAutoTest = true;


		char tBuf[256];
		strftime(tBuf, 256, "%d/%b/%Y %H:%M:%S", localtime(&endTime.tv_sec));
		cout << "Lot: " << lotID << " Finished : " <<  tBuf << endl;

		showRuntime(runTime);

		return true;
	}

	virtual bool datalogUpdate(const long site, const std::string &token, const std::string &value, bool newToken) {
		if (site < 0) cout << "Global data : ";
		else		  cout << "Site " << site << " data : ";
		cout << endl;

		cout << "\t\tToken : " << token << endl;
		cout << "\t\tValue : " << value;

		if (newToken) cout << " : New Token";

		cout << endl;
		return true;
	}

	virtual bool onAlarm(   bool system_alarm, bool critical_alarm,
							const std::string alarmReference, const std::string& alarmStr, long alarmID,
							std::string& alarmReply, const _TIMEVAL_ &alarmTime)
	{
		std::cout << (system_alarm ? "System Alarm: " : "Equipment Alarm: ") << (critical_alarm ? "[Critical] " : "");
		std::cout << "Reference: [" << alarmReference << "] " << "Alarm: [" << alarmStr << "]:" << alarmID << " ";

		char tBuf[256];
		strftime(tBuf, 256, "%d/%b/%Y %H:%M:%S", localtime(&alarmTime.tv_sec));

		std::cout << "At: [" << tBuf << "]" << std::endl;

		// Let's put the time and alarm token into the reply. The reply is passed to the equipment onAlarm() function.

		alarmReply = std::string(tBuf) + std::string(" [") + alarmStr + std::string("]");
		return true;
	}

	virtual bool clearAlarm(const std::string& alarmReference)
	{
		std::cout << "Clearing Alarm: [" << alarmReference << "]" << std::endl;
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

	const std::string& abc = robots.get("Current Equipment");

	std::cout << abc << std::endl;

	return true;
}

#else

int main (int argc, char *argv[])
{
	testInterface robots;
	int nPass = 0;
	int m_NumLots = 1;
	bool l_showCuriSettings = false;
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
	std::string l_Equipment("");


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

	unsigned long l_mapMemTTL_Area = 0;
	bool l_isPci = true;
	bool l_haveArea = false;

//	if (l_exists && (NULL != (l_develLib = LoadLibrary(l_developStr.c_str())))) {
	if (NULL != (l_develLib = LoadLibrary(l_developStr.c_str()))) {
		f_mapMem = (ASL_MAP_MEMORY) GetProcAddress(l_develLib, "?HWMapMemory@@YAHXZ");
		f_unmapMem = (ASL_MAP_MEMORY) GetProcAddress(l_develLib, "?HWUnmapMemory@@YAHXZ");
		if ((mapMemStatus = f_mapMem())) {
			unsigned char ** l_handlerArea = (unsigned char **) GetProcAddress(l_develLib, "g_pHandlerArea");
			if (*l_handlerArea) {
				l_mapMemTTL_Area = (unsigned long) *l_handlerArea + 2;
				l_isPci = true;
				l_haveArea = true;
			}
			else {
				int *l_pci = (int *) GetProcAddress(l_develLib ,"g_isPCICard");
				if (*l_pci == 0) {
					unsigned char ** l_TestHeadArea = (unsigned char **) GetProcAddress(l_develLib, "g_pTestHead");
					l_mapMemTTL_Area = (unsigned long) *l_TestHeadArea + 0x0328;
					l_isPci = false;
					l_haveArea = true;
				}
			}
		}
		if (l_haveArea) {
			char buffer[1024];
			memset(buffer, 0, sizeof(buffer));
			sprintf(buffer, "0x%X", l_mapMemTTL_Area);
			robots.set("TTL MAPMEM AREA", std::string(buffer));
			sprintf(buffer, "%s", (l_isPci ? "true" : "false"));
			robots.set("TTL ASL PCI CARD", buffer);
		}
	}
#endif

	int arg_idx = 1;
	while (arg_idx < argc) {
		if (_STRNICMP_("-showCuriSettings", argv[arg_idx]) == 0) l_showCuriSettings = true;
		else if (_STRNICMP_("-showSiteInfo", argv[arg_idx]) == 0) l_showSiteInfo = true;
		else if (_STRNICMP_("-showTimer", argv[arg_idx]) == 0) l_showTimer = true;
		else if (_STRNICMP_("-showSerialPort", argv[arg_idx]) == 0)	l_julioTestingStuff = true;
		else if (_STRNICMP_("-showDirectComms", argv[arg_idx]) == 0) l_showDirectComms = true;
		else if (_STRNICMP_("-noTestLoop", argv[arg_idx]) == 0)	l_doTestLoop = false;
		else if (_STRNICMP_("-LoopCount", argv[arg_idx]) == 0) {
			arg_idx++;
			unsigned long nCnt = 1;
			if (argv[arg_idx] != NULL) {
				sscanf(argv[arg_idx], "%lu", &nCnt);
			}
			robots.loopCount(nCnt);
		}

		else if (_STRNICMP_("-noSleep", argv[arg_idx]) == 0) l_doSleeps = false;
		else if (_STRNICMP_("-equip", argv[arg_idx]) == 0) {
			arg_idx++;
			if (argv[arg_idx] != NULL) l_Equipment = std::string(argv[arg_idx]);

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
		arg_idx++;
	}

	// This makes [My Lot ID] the test programs token for lot id's
	// If there is a lot<start/end> virtual function declared in the class, the token [My Lot ID] will
	// be passed as the access token to [Lot ID]
	robots.invoke(std::string("tie"), std::string("[Lot ID] [My Lot ID]"));
	robots.invoke(std::string("tie"), std::string("[Current Equipment] [DeviceID]"));

	robots.set(std::string("My Lot ID"), std::string("My Lot"));
	robots.set(std::string("Lot ID"), std::string("My Lot 123"));
	robots.set(std::string("Operator"), std::string("Any Operator"));


	cout << "Lot ID : " << robots.get("Lot ID") << endl;
	cout << "Unknown : " << robots.get("") << endl;

	std::string curEq;
	if (l_julioTestingStuff) {
		cout << "SERIAL TEST BEGIN\n";
		robots.invoke("Serial Link:COMM:Query", std::string("*TST?\n"));
		cout << "Read Serial1  : " << robots.get("Serial Link:COMM:Query") << endl;
		robots.invoke("Serial Link:COMM:Query", std::string("*STB?\n"));
		cout << "Read Serial2  : " << robots.get("Serial Link:COMM:Query") << endl;
		cout << "SERIAL TEST RESULT TST? for Multi-Meter" << "\n";
		cout << "SERIAL TEST END\n";
	}

	if (l_showDirectComms) {

		cout << "Lets try accessing the Spea..." << endl;

		std::string v("");
		std::string t("");
//		char l_buf[256];
//		robots.invoke(t = "SPEA H3000:TCPIP:Query", v = "QUERY");
//		cout << "Query SPEA     : " << robots.get(t) << endl;
	
		robots.invoke(t = "SPEA:RTA:Direct", v = "Comms 1 open");
		cout << "Comms 1 open : " << robots.get(t) << endl;

		robots.invoke(t = "SPEA:RTA:Direct", v = "GetStatus");
		cout << "GetStatus : " << robots.get(t) << endl;

		robots.invoke(t = "SPEA:RTA:Direct", v = "RotateTilt 0 0.0");
		cout << "RotateTilt 0 0.0 : " << robots.get(t) << endl;

		robots.invoke(t = "SPEA:RTA:Direct", v = "WaitUntilReady 7500");
		cout << "WaitUntilReady 7500 : " << robots.get(t) << endl;

		robots.invoke(t = "SPEA:RTA:Direct", v = "RotateTilt 0 90");
		cout << "RotateTilt 0 90 : " << robots.get(t) << endl;

		robots.invoke(t = "SPEA:RTA:Direct", v = "WaitUntilReady 7500");
		cout << "WaitUntilReady 7500 : " << robots.get(t) << endl;

		robots.invoke(t = "SPEA:RTA:Direct", v = "RotateTilt 180 -90");
		cout << "RotateTilt 180 -90 : " << robots.get(t) << endl;

		robots.invoke(t = "SPEA:RTA:Direct", v = "WaitUntilReady 7500");
		cout << "WaitUntilReady 7500 : " << robots.get(t) << endl;

		robots.invoke(t = "SPEA:RTA:Direct", v = "Power On");
		cout << "Power On : " << robots.get(t) << endl;

		robots.invoke(t = "SPEA:RTA:Direct", v = "Power Off");
		cout << "Power Off : " << robots.get(t) << endl;

		robots.invoke(t = "SPEA:RTA:Direct", v = "Comms 1 Close");
		cout << "Comms 1 Close : " << robots.get(t) << endl;

		cout << "Comms 1 open : Start" << endl;
		robots.invoke(t = "SPEA:RTA:Direct", v = "Comms 1 open");
		cout << "Comms 1 open : " << robots.get(t) << endl;

	}

	if (l_Equipment.length() > 0) {
		robots.invoke("setEquipment", l_Equipment);
	}
#if 0
	if (l_showDirectComms) {
		cout << "Lets try accessing the TTL port..." << endl;

		std::string v("");
		std::string t("");
		robots.invoke(t = "TTL Simple:TTL:Write", v = "Set Switch: 0x00");
		cout << v << " Status  : " << robots.get(t) << endl;
		robots.invoke(t = "TTL Simple:TTL:Read", v = "Connect Status");
		cout << v << " Status  : " << robots.get(t) << endl;
	}
#endif
	if (l_showCuriSettings) {
		// Lets see what CURI thinks it has, it will be dumped to standard out
		robots.invoke("Show Configurations");
		// Lets look at all the variables that CURI is keeping track of.
		robots.invoke("Show All SetS/GetS Settings");
	}


	cout << "Current Equipment is : " << (curEq = robots.get("Current Equipment")) << endl;

	// Lets see what the equipment can do:
	if (curEq.length() > 0) {
		cout << "Equipment Sets Lot ID    : " << (curEq = robots.get("Equipment Sets Lot ID")) << endl;
		cout << "Equipment Sets Map ID    : " << (curEq = robots.get("Equipment Sets Map ID")) << endl;
		cout << "Equipment Sets SubLot ID : " << (curEq = robots.get("Equipment Sets SubLot ID")) << endl;
	}


	robots.setNumTesterSites(512); // Creates 512 syncronous sites.

	int nSites = 0, i = 0;
	size_t idx = 0;
	int curSite = 0;

	const strArray& equipmentList = robots.getSarray("EquipmentList");
	for (idx = 0; idx < equipmentList.size(); idx++) {
		std::string cmd;
		if (getVecElement(equipmentList, idx, cmd)) {
			cout << "Found equipment : " << cmd << endl;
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
			std::cerr << qStr << " (" << dblContact << ") : ";
			try {
				robots.invoke(qStr, std::string("DOUBLE CONTACT"), false);
				const std::string& reply = robots.get(qStr);
				std::cerr << reply;
			}
			catch (...) {
				std::cerr << " FAILED";
			}
			std::cerr << std::endl;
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
					cout << "Read : " << r << endl;
					l_cnt++;
				}
			}
		} while (l_cnt != 5);



	}
	unsigned long l_bin = 10;
	for (int lotIdx = 0; lotIdx < m_NumLots; lotIdx++) {
		if (l_doTestLoop) {
			cout << "About to start testing..." << endl;
			robots.invoke("start");

			while (!robots.endAutoTest()) {

				if (l_showTimer) {
					robots.set(std::string("Timer Result"), (long) 0);
					robots.invoke("Start Timer");
				}
				if (l_doTestAlarms) {
					static long counter = 0;
					if (counter > 100) counter = 0;

					if (counter == 10) robots.invoke(std::string("ALARM ON"), std::string("Simple Alarm"));
					if (counter == 20) robots.invoke(std::string("ALARM OFF"), std::string("Simple Alarm"));
					if (counter == 30) robots.invoke(std::string("WARNING ON"), std::string("Simple Warning"));
					if (counter == 40) robots.invoke(std::string("WARNING OFF"), std::string("Simple Warning"));
					char cntBuf[64];
					sprintf(cntBuf, "%-3ld: ", counter);
					std::cout << cntBuf;
					counter++;
				}


				try {
					const i2iMap& sa = robots.getSitesReady();
					if ((nSites = sa.size()) > 0) {
						if (l_doTestDblContact) {
							std::string qStr = robots.get("Current Equipment");
							qStr+= std::string(":TTL:Query");
							std::string dblContact = "DOUBLE CONTACT";
       	                         			robots.invoke(qStr, dblContact, false);
       	                         			const std::string& reply = robots.get(qStr);
                                			std::cerr << "Double Contact Status: " << reply << std::endl;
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
						long l_devNum = -1;
						if (l_showSiteInfo) {
							i2iMap::const_iterator sa_iter;
							std::cout << "Sites: ";
							for (sa_iter = sa.begin(); sa_iter != sa.end(); sa_iter++) {
								robots.getDeviceNumber(l_devNum, sa_iter->second);
								std::cout << sa_iter->second << "," << l_devNum << " ";
							}

							std::cout << std::endl;
						}
						if (robots.isMappingEquipment()) {

							if (l_showSiteInfo) {
								const mapInfoArray& theMapArray = robots.getMapCoOrdinates(sa);
								size_t mIdx;
								for (mIdx = 0; mIdx < theMapArray.size(); mIdx++) {
									mapInfo curMap;
									if (getVecElement(theMapArray, mIdx, curMap)) {
										cout << "  S" << curMap.siteNumber;
										cout << ":(X" << curMap.x;
										cout << ",Y" << curMap.y << ")";
									}
								}
								cout << endl;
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
								sprintf(nBuf, "Bin_%ld", l_bin);
								std::string sBinName(nBuf), hBinName(nBuf);
								robots.setEndTest(curSite, (l_bin == 1 ? TEST_PASS : TEST_FAIL), l_bin, l_bin, false, sBinName, hBinName);
							}
						}
						l_bin++;
						if (l_bin > 13) l_bin = 10;
						// else l_bin = 8;

						if (l_showTimer) {
							robots.invoke(std::string("Stop Timer"), std::string("Timer Result"));
							cerr << "\tTimed Result: " << robots.get("Timer Result") << endl;
						}

						if (!robots.isMappingEquipment()) {
							// nPass++;
							if (nPass > 99) {
								// robots.invoke(std::string("End Lot"));
								// robots.invoke(std::string("START"));
								nPass = 0;
							}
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


#if (TEST_FOR_ASL_TTL)
	if (f_unmapMem != NULL && mapMemStatus) mapMemStatus = f_unmapMem();
#endif

	return(0);
}

#endif
