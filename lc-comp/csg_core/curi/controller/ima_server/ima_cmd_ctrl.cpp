#include <cmos_curi_platform.h>
#include <cmos_PrecisionTimer.h>
#include <cmos_curi_interface.h>

// ,TEST_ASL_TTL,PSG

#ifdef TEST_ASL_TTL
	#include <mapmem.h>
#endif

#include <iostream>
#if (defined(WIN32) || defined(_WINDOWS))
	#define _SLEEP_(a) Sleep(a*1000)
#else
	#include <unistd.h>
	#define _SLEEP_(a) sleep(a)

#endif

#define DO_TEST_LOOP
// #define SHOW_EXAMPLE_DIRECT_COMMS

#define _USE_MY_TRIGGER_FUNCTIONS_ // set this to have callbacks for the following events.

using namespace std;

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


struct globalSiteInfo {
    int32_t	globalSite;
    int32_t 	testerNum;
    int32_t 	testerSite;
};

static int generateGlobalSites (struct globalSiteInfo *globalSites, const int numTesters, const int numSitesPerTester)
{
    const int numsites = numSitesPerTester;
    int currentsite = 0;
    for (int ii=0; ii<numTesters; ii++) {
	for (int jj=0; jj<numsites; jj++) {
	    currentsite = (ii*numsites)+jj;
	    globalSites[currentsite].globalSite = currentsite;
	    globalSites[currentsite].testerNum = ii;
	    globalSites[currentsite].testerSite = jj;
	    std::cout << "globSite: " << globalSites[currentsite].globalSite;
	    std::cout << " " << globalSites[currentsite].testerNum;
	    std::cout << " " << globalSites[currentsite].testerSite << std::endl;
	}
    }
    return currentsite + 1;
}

class curi_interface : public isg_interface {
private:
    bool m_endAutoTest;
    bool m_loopCounter;
    uint32_t m_cnt;    
    int m_numTesters;  		// number of testers in the IMA system.
    int *m_numSitesPerTester;  	// Array num sites per tester.
    std::string m_equipmentName;
    std::string *m_writerArray;
    std::string *m_commandArray;
    std::string *m_readerArray;

    curi_interface () {}; // don't allow constructor without num testers.

    bool initCuri ()
    {
	if (m_numTesters > 0) {
	    if (m_numSitesPerTester != NULL) {
		delete []m_numSitesPerTester;
	    }
	    m_numSitesPerTester = new int[m_numTesters];
	    
	    if (m_writerArray != NULL) {
		delete []m_writerArray;
	    }
	    m_writerArray = new std::string[m_numTesters];
	   
	    if (m_commandArray != NULL) {
		delete []m_commandArray;
	    }
	    m_commandArray = new std::string[m_numTesters];  
	    
	    if (m_readerArray != NULL) {
		delete []m_readerArray;
	    }
	    m_readerArray = new std::string[m_numTesters];  

	    // initialize all the arrays now
	    for (int ii=0; ii<m_numTesters; ii++) {
		m_numSitesPerTester[ii] = 0;
	    }
	}
		
	return true;
    }

    bool deepCopy (const curi_interface &p)
    {
	for (int idx = 0; idx < m_numTesters; idx++) {
	    m_numSitesPerTester[idx] = p.m_numSitesPerTester[idx];
	    m_writerArray[idx] = p.m_writerArray[idx];
	    m_commandArray[idx] = p.m_commandArray[idx];
	    m_readerArray[idx] = p.m_readerArray[idx];
	}
	return true;
    }

    bool getBinResults (int testerNum, binInfo &bi)
    {
	bool ret = false;
	string reply ("");
	bool got_response = false;
	while (got_response == false) {
	    invoke (m_readerArray[testerNum]);
	    reply = get(m_readerArray[testerNum]);
	    // How the data across the socket is read out and packaged is an 
	    // implementation detail to be worked out.
	    // std::cout << "getBinResults : " << reply << std::endl;
	    if (_STRNICMP_ ("BIN", reply.c_str()) == 0) {
		got_response = true;
	    }
	}
	std::cout << "getBinResults : " << reply << std::endl;
	if (_STRNICMP_ ("BIN", reply.c_str()) == 0) {
	    // if this is a bin command then fill in the binInfo for this result
	    // string is BIN [siteNum, result, softBin, hardBin, softName, hardName, retestFlag]
	    const char *bindata = reply.c_str();
	    char softName[256];
	    char hardName[256];
	    int bistatus = 0;
	    int biretest = 0;
	    sscanf (bindata, "BIN [%d,%d,%d,%d,%s,%s,%d]",
		    &bi.siteNumber, &bistatus, &bi.softBin, &bi.hardBin, 
		    softName, hardName, &biretest);
	    bi.softBinID = softName;
	    bi.hardBinID = hardName;
	    bi.status = (endTestStatus)bistatus;
	    bi.retest = biretest;
	    ret = true;
	} 
	return ret;
    }

    bool sendSimpleCommand (const char *cmd) 
    {
	// send command to the equipment and wait for response
	if (cmd == NULL) return false;
	
	std::cout << "sendSimpleCommand: " << cmd << std::endl;
	std::string newcmd (cmd);
	int idx = 0;
	for (idx=0; idx<m_numTesters; idx++) {
	    invoke (m_writerArray[idx], newcmd);
	}
	std::string response ("");
	for (idx=0; idx<m_numTesters; idx++) {
	    bool tester_ready = false;
	    while (tester_ready == false) {
		invoke (m_readerArray[idx]);
		response = get(m_readerArray[idx]);
		if (_STRNICMP_ ("CMD", response.c_str()) == 0)
		    tester_ready = true;
	    }
	}
	return true;
    }


public:
    curi_interface (int num_testers) :
	m_numTesters (num_testers),
	m_numSitesPerTester (NULL),
	m_writerArray (NULL),
	m_commandArray (NULL),
	m_readerArray (NULL)
    {
	m_equipmentName = "";
	m_endAutoTest = false; 
	m_loopCounter = false; 
	m_cnt = 0; 

	initCuri ();
    }

    curi_interface (const curi_interface &p)
    {
	m_numTesters =p.m_numTesters;
	m_equipmentName = p.m_equipmentName;
	m_endAutoTest = p.m_endAutoTest; 
	m_loopCounter = p.m_loopCounter; 
	m_cnt = p.m_cnt; 

	initCuri ();
	deepCopy (p);	
    }
  
    ~curi_interface () 
    {
	if (m_numTesters > 0) {
	    if (m_numSitesPerTester != NULL) {
		delete []m_numSitesPerTester;
		m_numSitesPerTester = NULL;
	    }
	    if (m_writerArray != NULL) {
		delete []m_writerArray;
		m_writerArray = NULL;
	    }
	    if (m_commandArray != NULL) {
		delete []m_commandArray;
		m_commandArray = NULL;
	    }
	    if (m_readerArray != NULL) {
		delete []m_readerArray;
		m_readerArray = NULL;
	    }
	    m_numTesters = 0;
	}
    }


    uint32_t loopCount(uint32_t ul) 
    { 
	m_cnt = ul; 
	m_loopCounter = true; 
	return m_cnt;
    }
    
    inline bool endAutoTest(void)   { if (m_loopCounter) {
	    if (!m_cnt)	m_endAutoTest = true;
	    else m_cnt--;
	}
	std::cout << "endAutoTest" << std::endl;
	return m_endAutoTest;}
    
    inline bool endAutoTest(bool b) { m_endAutoTest = b; return m_endAutoTest;
	std::cout << "endAutoTest" << std::endl;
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

	if (isMappingEquipment()) {
	    const siteInfoArray mySiteInfo = getSiteInfo ();
	    int32_t xc = 0, yc = 0, zc = 0;
	    getMapCoOrdinates(0, xc, yc, zc);
	    int2Str l_siteOffsets;
	    size_t idx = 0;
	    int32_t l_sitesPerHead = 0;
	    for (idx = 0; idx < mySiteInfo.size(); idx++) if (mySiteInfo[idx].syncID > l_sitesPerHead) l_sitesPerHead = mySiteInfo[idx].syncID;
	    // site numbers are zero based, so add on to get the actual count
	    l_sitesPerHead++;

	    for (idx = 0; idx < mySiteInfo.size(); idx++) {
		int32_t curSite = mySiteInfo[idx].siteNumber;
		int32_t xOff = 0, yOff = 0, zOff = 0;
		getMapCoOrdinates(curSite, xOff, yOff, zOff);
		xOff -= xc;
		yOff -= yc;
		zOff -= zc;

		int2Str::iterator testHeadIter = l_siteOffsets.find(mySiteInfo[idx].asyncID);
		if (testHeadIter == l_siteOffsets.end()) {
		    l_siteOffsets[mySiteInfo[idx].asyncID] = std::string("OFFSETS ");
		    testHeadIter = l_siteOffsets.find(mySiteInfo[idx].asyncID);
		    char nSitesBuf[256];
		    sprintf(nSitesBuf, "%d", l_sitesPerHead);
		    testHeadIter->second += std::string(nSitesBuf);
		}
		else testHeadIter->second += " ";

		char siteBuffer[256];
		sprintf(siteBuffer, "[%d,X%d,Y%d,Z%d]", mySiteInfo[idx].syncID, xOff, yOff, zOff);
		testHeadIter->second += std::string(siteBuffer);
	    }

	    int2Str::iterator l_headIter;
         
	    //send the offsets to the tester
	    for (l_headIter = l_siteOffsets.begin(); l_headIter != l_siteOffsets.end(); l_headIter++) {
		std::cout << "Head: " << l_headIter->first << " | " << l_headIter->second << std::endl;
		int idx = l_headIter->first;
		m_commandArray[idx] = l_headIter->second;
		invoke (m_writerArray[idx], m_commandArray[idx]);	    
		bool got_response = false;
		std::string reply("");
		while (got_response == false) {
		    invoke (m_readerArray[idx]);
		    reply = get (m_readerArray[idx]);
		    // std::cout << "REPLY: " << reply << std::endl;
		    if (_STRNICMP_ ("CMD", reply.c_str()) == 0)
			got_response = true;
		}	
		std::cout << "REPLY: " << reply << std::endl;
	    }
	}
	else {
	    // send NO MAP command if we're not sending offset down.
	    std::cout << "lotStart mappingEquipment is FALSE" << std::endl;
	    std::string nomap("NO MAP");
	    std::string reply("");
	    for (int idx = 0; idx < m_numTesters; idx++) 	{
		invoke (m_writerArray[idx], nomap);
		    bool got_response = false;
		    while (got_response == false) {
			invoke (m_readerArray[idx]);
			reply = get (m_readerArray[idx]);
			// std::cout << "REPLY: " << reply << std::endl;
			if (_STRNICMP_ ("CMD", reply.c_str()) == 0)
			    got_response = true;
		    }	
		    std::cout << "REPLY: " << reply << std::endl;
	    }

	}
	return true;
    }

    virtual bool subLotStart(std::string &subLotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime) {
	char tBuf[256];
	strftime(tBuf, 256, "%d/%b/%Y %H:%M:%S", localtime(&startTime.tv_sec));
	cout << "SubLot: " << subLotID << " Started : " <<  tBuf << endl;

	// send SOSL to the equipment
	sendSimpleCommand ("SOSL");
	
	return true;
    }

    virtual bool mapStart(std::string &mapID, CURI_LONG &mapNumber, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime) {
	char tBuf[256];
	strftime(tBuf, 256, "%d/%b/%Y %H:%M:%S", localtime(&startTime.tv_sec));
	
	// send SOW to the equipment
	sendSimpleCommand ("SOW");

#ifdef SHOW_MODIFY_INFO_EXAMPLE
	char modMap[256];
	mapNumber++; // Modding everything.
	sprintf(modMap, "KnownMap:%d", mapNumber);
	mapID = modMap;
#endif // SHOW_MODIFY_INFO_EXAMPLE

	cout << "Map: " << mapID << " mapNumber : " << mapNumber << " Started : " <<  tBuf << endl;
	return true;
    }

    virtual bool mapEnd(const std::string &mapID, const CURI_LONG mapNumber, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime) {

	char tBuf[256];
	strftime(tBuf, 256, "%d/%b/%Y %H:%M:%S", localtime(&endTime.tv_sec));
	cout << "Map: " << mapID << " mapNumber : " << mapNumber << " Finished : " <<  tBuf << endl;

	// send EOW to the equipment
	sendSimpleCommand ("EOW");

	showRuntime(runTime);

	return true;
    }

    virtual bool subLotEnd(const std::string &subLotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime) {
	char tBuf[256];
	strftime(tBuf, 256, "%d/%b/%Y %H:%M:%S", localtime(&endTime.tv_sec));
	cout << "SubLot: " << subLotID << " Finished : " <<  tBuf << endl;

	// send EOSL to the equipment
	sendSimpleCommand ("EOSL");

	showRuntime(runTime);

	return true;
    }

    virtual bool lotEnd(const std::string &lotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime) {

	if (isMappingEquipment()) m_endAutoTest = true;

	// send EOSL to the equipment
	sendSimpleCommand ("EOL");

	char tBuf[256];
	strftime(tBuf, 256, "%d/%b/%Y %H:%M:%S", localtime(&endTime.tv_sec));
	cout << "Lot: " << lotID << " Finished : " <<  tBuf << endl;

	showRuntime(runTime);

	return true;
    }

    virtual bool datalogUpdate(const CURI_LONG site, const std::string &token, const std::string &value, bool newToken) {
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
			    const std::string alarmReference, const std::string& alarmStr, CURI_LONG alarmID,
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


    bool initEquipment (std::string equipmentName)
    {
	std::cout << "initEquipment :" << equipmentName << std::endl;
	m_equipmentName = equipmentName;
	invoke ("setEquipment", m_equipmentName);	

	// wait for the slaves to send you there ready before you continue
	std::string response ("");
	for (int ii=0; ii<m_numTesters; ii++) {
	    bool tester_ready = false;
	    while (tester_ready == false) {
		invoke (m_readerArray[ii]);
		response = get(m_readerArray[ii]);
		if (_STRNICMP_ ("IMA", response.c_str()) == 0)
		    tester_ready = true;
	    }
	}

	return true;
    }

    bool storeSiteInformation (int numSites, struct globalSiteInfo *globalSites)
    {
	if (numSites <= 0) return false;

	siteInfoArray mySiteInfo;
	
	// push back into mySiteInfo the the data for this site..
	for (int idx = 0; idx < numSites; idx++) {
	    mySiteInfo.push_back(siteInfo(globalSites[idx].globalSite,globalSites[idx].testerNum,globalSites[idx].testerSite,0));
	}
	return setTesterSiteInfo(mySiteInfo);;
    }

    bool sendSitesToTest ()
    {
	const i2iMap &siteMap = getSitesReady();
	if (siteMap.size() > 0) {
	    testingSites (siteMap);  // Tell master CURI what sites are being tested so it knows to wait before binning.
	    const siteInfoArray mySiteInfo = getSiteInfo (siteMap);
	    char globCoords[128] = "";
	    if (isMappingEquipment()) {
		CURI_LONG xcoord = 0;
		CURI_LONG ycoord = 0;
		CURI_LONG zcoord = 0;		
		getMapCoOrdinates(0, xcoord, ycoord, zcoord);
		sprintf (globCoords, "[X%" _CURI_STRINGIFY_(_CURI_LONG_FS_) ",Y%" _CURI_STRINGIFY_(_CURI_LONG_FS_) ",Z%" _CURI_STRINGIFY_(_CURI_LONG_FS_) "]", xcoord, ycoord, zcoord);
	    }
	    for (int testerNum = 0; testerNum < m_numTesters; testerNum++) {
		std::string testCommand(globCoords);  // add coords if there were any.
		int numSites = 0;
		siteInfoArray::const_iterator siteCheck;
		for (siteCheck = mySiteInfo.begin(); siteCheck != mySiteInfo.end(); siteCheck++) {
		    if (testerNum == (*siteCheck).asyncID) {
			// matching tester so build up TEST SITE string
			// string for each tester should look like:
			// "TEST_SITES numSites [XYZ] [siteNum1, DeviceNum1],[siteNum2, deviceNum2]"
			CURI_LONG siteNum = (*siteCheck).syncID;
			CURI_LONG deviceNum = (*siteCheck).deviceNumber;
			int retestFlag = 0; 
			numSites++;
		    
			// Generate string for each site and concatonate.
			char sitedata[128] = "";
			sprintf (sitedata, "[%" _CURI_STRINGIFY_(_CURI_LONG_FS_) ",%d,%" _CURI_STRINGIFY_(_CURI_LONG_FS_) "]", siteNum, retestFlag, deviceNum);
			testCommand += sitedata;
			
		    }
		}
		// Need to cache numSites per tester so getTestresults() can use it.
		m_numSitesPerTester[testerNum] = numSites;
		m_commandArray[testerNum] = "TEST SITES ";
		char sitesString[8];
		sprintf (sitesString, "%d ", numSites);
		m_commandArray[testerNum] += sitesString;
		m_commandArray[testerNum] += testCommand;
		std::cout << "command: " << m_commandArray[testerNum] <<std::endl;
	    }	
       
	    // How the data is prepared to be sent across the socket is an implementation detail.
	    std::string reply("");
	    for (int idx = 0; idx < m_numTesters; idx++) {
		if ((m_commandArray[idx].size() > 4) && (m_numSitesPerTester[idx] > 0)) {
		    invoke (m_writerArray[idx], m_commandArray[idx]);
		    bool got_response = false;
		    while (got_response == false) {
			invoke (m_readerArray[idx]);
			reply = get (m_readerArray[idx]);
			// std::cout << "REPLY: " << reply << std::endl;
			if (_STRNICMP_ ("CMD", reply.c_str()) == 0)
			    got_response = true;
		    }
		    std::cout << "REPLY: " << reply << std::endl;
		}
	    }
	}
	return true;

    }

    bool getTesterResults ()
    {
	// loop thru all testers and get all the site results then send them to the robot.
	bool result = false;
	int testerNum = 0;
	const siteInfoArray mySiteInfo = getSiteInfo ();
	for (testerNum = 0; testerNum < m_numTesters; testerNum++) {
	    int numTestedSites = m_numSitesPerTester[testerNum];
	    if (numTestedSites > 0) {
		// Get the bin results from each site tested
		int numResults = 0;
		while (numResults < numTestedSites) {
		    binInfo bi;
		    bool isBin = getBinResults (testerNum, bi);
		    if (isBin == true) {
			siteInfoArray::const_iterator siteCheck;
			for (siteCheck = mySiteInfo.begin(); siteCheck != mySiteInfo.end(); siteCheck++) {
			    if ((((*siteCheck).asyncID)== testerNum) && (((*siteCheck).syncID) == bi.siteNumber)) {
				// send the bin information to the robot
				std::cout << "robot bin: " << (*siteCheck).siteNumber << " " << bi.softBin << std::endl;
				setEndTest ((*siteCheck).siteNumber, bi.status, bi.softBin, bi.hardBin, bi.retest, bi.softBinID, bi.hardBinID);
				break;
			    }
			}
			numResults++;
		    }
		    else {
			// not a BIN Command and we don't handle it here
			break;
		    }
		}
		if (numResults == numTestedSites) {
		    m_numSitesPerTester[testerNum] = 0;
		    result = true;
		}
	    }		
	}
	return result;
    }

    bool createCommandStrings ()
    {
	// Query and Read strings are based off of the number of testers.
	char cmdstr[128] = "";
	for (int idx = 0; idx < m_numTesters; idx++) {
	    sprintf (cmdstr, "IMA Link:HEAD%d:Write", idx+1);
	    m_writerArray[idx] = cmdstr;
	    sprintf (cmdstr, "IMA Link:HEAD%d:Read", idx+1);
	    m_readerArray[idx] = cmdstr;
	}
	return true;
    }
    
};  // class curi_helper

int main (int argc, char *argv[])
{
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

	static const int numTesters = 1;
	static const int numSitesPerTester = 16;
	static const int maxGlobalSites = 16;
	curi_interface robots(numTesters);

	// Fill in the structure that holds the global sites to tester sites translation.
	struct globalSiteInfo globalSites[maxGlobalSites];
	int numGlobalSites = generateGlobalSites (globalSites, numTesters, numSitesPerTester);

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

#ifdef TEST_ASL_TTL

	int status = HWMapMemory();	// Lets see what happens next...

	if (status) {
		if (g_pHandlerArea) {
			char buffer[512];
			unsigned int bAddr = (unsigned int) g_pHandlerArea + 2;
			sprintf(buffer, "0x%X", bAddr);
			robots.set("TTL MAPMEM AREA", std::string(buffer));
			robots.set("TTL ASL PCI CARD", std::string("true"));
		}
		else if (!g_isPCICard) {
			char buffer[512];
			unsigned int bAddr = (unsigned int) g_pTestHead + 0x0328;
			sprintf(buffer, "0x%X", bAddr);
			robots.set("TTL MAPMEM AREA", std::string(buffer));
			robots.set("TTL ASL PCI CARD", std::string("false"));
		}
	}


#endif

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
	robots.createCommandStrings ();
	std::cout << "Equipment used is " << l_Equipment << std::endl;
	robots.initEquipment (l_Equipment);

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
	
	
	robots.storeSiteInformation (numGlobalSites, globalSites);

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
	//unsigned int l_bin = 10;
	for (int lotIdx = 0; lotIdx < m_NumLots; lotIdx++) {
		if (l_doTestLoop) {
			cout << "About to start testing..." << endl;
			robots.invoke("start");

			while (!robots.endAutoTest()) {

				if (l_showTimer) {
					robots.set(std::string("Timer Result"), (CURI_LONG) 0);
					robots.invoke("Start Timer");
				}
				if (l_doTestAlarms) {
					static CURI_LONG counter = 0;
					if (counter > 100) counter = 0;

					if (counter == 10) robots.invoke(std::string("ALARM ON"), std::string("Simple Alarm"));
					if (counter == 20) robots.invoke(std::string("ALARM OFF"), std::string("Simple Alarm"));
					if (counter == 30) robots.invoke(std::string("WARNING ON"), std::string("Simple Warning"));
					if (counter == 40) robots.invoke(std::string("WARNING OFF"), std::string("Simple Warning"));
					char cntBuf[64];
					sprintf(cntBuf, "%-3" _CURI_STRINGIFY_(_CURI_LONG_FS_) ": ", counter);
					std::cout << cntBuf;
					counter++;
				}


				try {
				         robots.sendSitesToTest ();
					 robots.getTesterResults ();
#ifdef PRE33
				}
				catch (...) {
					if (l_doSleeps)	_SLEEP_MSEC_(100);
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


#ifdef TEST_ASL_TTL
	status = HWUnmapMemory();
#endif

	return(0);
}
