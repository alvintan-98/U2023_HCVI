#include <cmos_curi_interface.h>

#include <pthread.h>
#include <iostream>
#include <vector>
#include <set>
#include <stdio.h>

#include "ima_curi_server.h"
#include "IMAFileRW.h"

#if (defined(WIN32) || defined(_WINDOWS))
	#define _SLEEP_(a) Sleep(a*1000)
#else
	#include <unistd.h>
	#define _SLEEP_(a) sleep(a)

#endif

#if __x86_64__
typedef int32_t FA_LONG;
typedef uint32_t FA_ULONG;
#else
typedef long FA_LONG;
typedef unsigned long FA_ULONG;
#endif

#define DO_TEST_LOOP
// #define SHOW_EXAMPLE_DIRECT_COMMS

#define _USE_MY_TRIGGER_FUNCTIONS_ // set this to have callbacks for the following events.

using namespace std;

#ifndef PRE33

bool g_showDebugInfo = false;
#ifdef DEBUG_LOG
    g_showDebugInfo = true;
#endif
bool g_showDebugInfoComm = false;


class simpleTesterException : public isg::platform_interface::eventContinueException {
private:
	bool m_myThrow;
public:
	simpleTesterException() : m_myThrow(false) {}
	simpleTesterException(bool myThrow) : m_myThrow(myThrow) {}

	inline bool myThrow(void) const { return m_myThrow;}
};

#endif

i2iMap g_currentSiteMap;


pthread_t g_thread_id = 0;
bool g_thread_exit = false;
bool g_new_handshake_recieved = false;
bool g_need_reload_site_info = false;

class curi_interface;
curi_interface* g_probot = 0;

int g_numTesters = 0;
int g_numSites = 0;

int g_nextSerialNumber = -1;

bool thread_flag = false;
bool start_stop_flag = false;
pthread_cond_t thread_flag_cv;
pthread_mutex_t thread_flag_mutex;
pthread_mutex_t data_mutex;

string g_jobFilePath = "test.job";
string g_equipment = "Manual";

std::vector<std::set<FA_ULONG> > g_disabledSites;

FuncLogOutAPI* g_ptrLogOutput = 0;

void initialize_flag()
{
    g_showDebugInfoComm = getenv("IMA_CURI_COMM_DEBUG_LOG") ? true : false;
    if(g_showDebugInfoComm)
        g_showDebugInfo = true;
    if (!g_showDebugInfo) g_showDebugInfo = getenv("IMA_CURI_DEBUG_LOG") ? true : false;

	pthread_mutex_init( &data_mutex, NULL );
	pthread_mutex_init( &thread_flag_mutex, NULL );
	pthread_cond_init( &thread_flag_cv, NULL );

	thread_flag = false;
	start_stop_flag = false;

	g_numTesters = 0;
	g_numSites = 0;
	g_jobFilePath = "";
	g_nextSerialNumber = -1;
}


void logOutput(const char* szText)
{
    cerr << szText << endl;

    if( g_ptrLogOutput )
        ( *g_ptrLogOutput )( szText );
}

void set_thread_flag( bool thread_value, bool start_stop_value )
{
	pthread_mutex_lock( &thread_flag_mutex );

	start_stop_flag = start_stop_value;
	thread_flag = thread_value;
    if( thread_flag )
	    pthread_cond_signal( &thread_flag_cv );

	pthread_mutex_unlock( &thread_flag_mutex );
}

bool getThreadRunning()
{
    pthread_mutex_lock( &thread_flag_mutex );

    bool threadRun = thread_flag || !start_stop_flag;

    pthread_mutex_unlock( &thread_flag_mutex );

    return threadRun;
}

void setThreadExit( bool val )
{
	pthread_mutex_lock( &data_mutex );

	g_thread_exit = val;

	pthread_mutex_unlock( &data_mutex );
}

bool getThreadExit()
{
	pthread_mutex_lock( &data_mutex );

	bool val = g_thread_exit;

	pthread_mutex_unlock( &data_mutex );

	return val;
}

void setNumTesters( int num )
{
	pthread_mutex_lock( &data_mutex );

	g_numTesters = num;
    g_disabledSites.resize( g_numTesters );

	pthread_mutex_unlock( &data_mutex );
}

int getNumTesters()
{
	pthread_mutex_lock( &data_mutex );

	int num = g_numTesters;

	pthread_mutex_unlock( &data_mutex );

	return num;
}

void setNumSites( int num )
{
	pthread_mutex_lock( &data_mutex );

	g_numSites = num;

	pthread_mutex_unlock( &data_mutex );
}

int getNumSites()
{
	pthread_mutex_lock( &data_mutex );

	int num = g_numSites;

	pthread_mutex_unlock( &data_mutex );

	return num;
}

void setNewHandshakeRecieved( bool new_handshake_recieved )
{
	pthread_mutex_lock( &data_mutex );

	g_new_handshake_recieved = new_handshake_recieved;

	pthread_mutex_unlock( &data_mutex );
}

bool getNewHandshakeRecieved()
{
	pthread_mutex_lock( &data_mutex );

	bool retval = g_new_handshake_recieved;

	pthread_mutex_unlock( &data_mutex );

	return retval;
}

void setNeedReloadSiteInfo( bool need_reload_site_info )
{
	pthread_mutex_lock( &data_mutex );

	g_need_reload_site_info = need_reload_site_info;

	pthread_mutex_unlock( &data_mutex );
}

bool getNeedReloadSiteInfo()
{
	pthread_mutex_lock( &data_mutex );

	bool retval = g_need_reload_site_info;

	pthread_mutex_unlock( &data_mutex );

	return retval;
}

void setNextSerialNumber( int nextSerialNumber )
{
	pthread_mutex_lock( &data_mutex );

	g_nextSerialNumber = nextSerialNumber;

	pthread_mutex_unlock( &data_mutex );
}

int getNextSerialNumber()
{
	pthread_mutex_lock( &data_mutex );

	int retval = g_nextSerialNumber;

	pthread_mutex_unlock( &data_mutex );

	return retval;
}

void setJobFile( string jobFilePath )
{
	pthread_mutex_lock( &data_mutex );

    if( g_jobFilePath != jobFilePath )
    {
        g_jobFilePath = jobFilePath;

        for(size_t i = 0; i < g_disabledSites.size(); ++i)
            g_disabledSites[i].clear();
    }

	pthread_mutex_unlock( &data_mutex );
}

string getJobFile()
{
	pthread_mutex_lock( &data_mutex );

	string retval = g_jobFilePath;

	pthread_mutex_unlock( &data_mutex );

	return retval;
}

void setEquipment( string equipment )
{
	pthread_mutex_lock( &data_mutex );

	g_equipment = equipment;

	pthread_mutex_unlock( &data_mutex );
}

string getEquipment()
{
	pthread_mutex_lock( &data_mutex );

	string retval = g_equipment;

	pthread_mutex_unlock( &data_mutex );

	return retval;
}

bool isNonCuriMode()
{
	pthread_mutex_lock( &data_mutex );

	bool retval = g_equipment == "Manual" || g_equipment == "Manual Continuous";

	pthread_mutex_unlock( &data_mutex );

	return retval;
}

void adjustDisabledSites( const std::vector<FA_ULONG>& siteNumbers, bool enable )
{
    FA_ULONG numSitesPerTH = getNumSites();
    FA_ULONG numOfTestHeads = getNumTesters();

    if (numSitesPerTH == 0)
    {
        logOutput("Can not perform IMA site number adjustment,"
            " it has to be after Load");
        return;
    }

    g_disabledSites.resize( numOfTestHeads );
    FA_ULONG thSiteNum = 0;
    FA_ULONG thNum = 0;

    for(size_t i = 0; i < siteNumbers.size(); ++i)
    {
        thNum = siteNumbers[i] / numSitesPerTH;
        thSiteNum = siteNumbers[i] % numSitesPerTH;

        if (thNum >= numOfTestHeads || thSiteNum >= numSitesPerTH)
        {
            logOutput("Can not perform IMA site number adjustment,");
            return;
        }

        pthread_mutex_lock( &data_mutex );

        if( enable )
        {
            g_disabledSites[thNum].erase(thSiteNum);
            if (g_showDebugInfo) cout << "enabled..TH " << thNum << " site " << thSiteNum << endl;
            if (g_showDebugInfo) cout << "total disabled on TH " << thNum << " number " << g_disabledSites[thNum].size() << endl;
        }
        else
        {
            g_disabledSites[thNum].insert(thSiteNum);
            if (g_showDebugInfo) cout << "disabled..TH " << thNum << " site " << thSiteNum << endl;
            if (g_showDebugInfo) cout << "total disabled on TH " << thNum << " number " << g_disabledSites[thNum].size() << endl;
        }

        pthread_mutex_unlock( &data_mutex );
    }
}

bool isSiteDisabled( FA_ULONG testhead, FA_ULONG site )
{
	pthread_mutex_lock( &data_mutex );

	bool retval = ( g_disabledSites[testhead].count(site) != 0 );

	pthread_mutex_unlock( &data_mutex );

	return retval;
}

void getSiteMap( std::vector<globalSiteInfo>& siteMap )
{
    siteMap.clear();

    string fileName( getJobFile() );
    if( fileName.length() > 4 )
    {
        string ext = fileName.substr( fileName.length()-4, 4 );
        if( ext == ".job" )
            fileName.replace( fileName.length()-4, 4, ".ima" );
        else
            return;
    }
    else
        return;


    globalSiteInfo siteInfo;
    int numTesters = getNumTesters();

    IMAFileRW imaFileRW( fileName );
    if( imaFileRW.isOpened() )
    {
        if (g_showDebugInfo) cout << "Loading sitemap from: " << fileName << endl;

        siteInfo.globalSite = 0;
        while( imaFileRW.getSiteInfo( siteInfo.globalSite, siteInfo.testerNum, siteInfo.testerSite ) )
        {
            if( siteInfo.testerNum < numTesters )
                siteMap.push_back( siteInfo );
            siteInfo.globalSite++;
        }
    }
    else
    {
        if (g_showDebugInfo) cout << "Using default sitemap" << endl;

        int numSites = getNumSites();
        siteInfo.globalSite = 0;
        for(int tester=0; tester<numTesters; tester++)
        {
            for(int site=0; site<numSites; site++)
            {
                siteInfo.testerNum = tester;
                siteInfo.testerSite = site;
                siteMap.push_back( siteInfo );
                siteInfo.globalSite++;
            }
        }
    }
}

int stuffSiteInfo( siteInfoArray &mySiteInfo )
{
    mySiteInfo.clear();

    int numTesters = 0;
    std::vector<globalSiteInfo> siteMap;
    getSiteMap( siteMap );

    for( FA_ULONG i=0; i<siteMap.size(); i++ )
    {
        if( !isSiteDisabled( siteMap[i].testerNum, siteMap[i].testerSite) )
        {
           mySiteInfo.push_back( siteInfo( siteMap[i].globalSite, siteMap[i].testerNum, siteMap[i].testerSite, 0) );
           if (g_showDebugInfo) cout << "GlobalSite " << siteMap[i].globalSite
                 << " Testhead " << siteMap[i].testerNum
                << " Site " << siteMap[i].testerSite << endl;
        }
        else
        {
            if (g_showDebugInfo) cout << "Testhead " << siteMap[i].testerNum
                                << " Site " << siteMap[i].testerSite <<  " is disabled" << endl;
        }

        if( numTesters < (siteMap[i].testerNum + 1) )
            numTesters = siteMap[i].testerNum + 1;
    }

    if (g_showDebugInfo) cout << "Number of testers in the sitemap: " << numTesters << endl;
    return numTesters;
}


class curi_interface : public isg_interface {
private:
    bool m_endAutoTest;
    bool m_loopCounter;
    FA_ULONG m_cnt;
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
	    string reply_got = get(m_readerArray[testerNum]);
	    // How the data across the socket is read out and packaged is an
	    // implementation detail to be worked out.
        if (g_showDebugInfoComm) std::cout << "getBinResults reply_got: " << "\""<<  reply_got << "\"" << std::endl;
        if (_STRNICMP_ ("FAIL", reply.c_str()) != 0)
            reply += reply_got;
        if (reply.size() >= 3 && _STRNICMP_ ("BIN", reply.c_str()) != 0 && _STRNICMP_ ("IMA", reply.c_str()) != 0)
            reply = "";

        if (g_showDebugInfoComm) std::cout << "getBinResults reply: " << "\"" << reply << "\"" << std::endl;

        if (_STRNICMP_ ("BIN", reply.c_str()) == 0 && string::npos != reply.find(']'))
        {
            got_response = true;
        }
        if (_STRNICMP_ ("IMA", reply.c_str()) == 0)
        {
            setNewHandshakeRecieved( true );
            return false;
        }
	}

	if (g_showDebugInfo) std::cout << "getBinResults : " << reply << std::endl;
	if (_STRNICMP_ ("BIN", reply.c_str()) == 0) {
	    // if this is a bin command then fill in the binInfo for this result
	    // string is BIN [siteNum, result, softBin, hardBin, softName, hardName, retestFlag]
	    const char *bindata = reply.c_str();
	    char softName[256];
	    char hardName[256];
	    int bistatus = 0;
	    int biretest = 0;
	    sscanf (bindata, "BIN [%d,%d,%d,%d,%255s,%255s,%d]",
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

	if (g_showDebugInfo) std::cout << "sendSimpleCommand: " << cmd << std::endl;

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


    FA_ULONG loopCount(FA_ULONG ul)
    { 
	m_cnt = ul;
	m_loopCounter = true;
	return m_cnt;
    }
    
    inline bool endAutoTest(void)   { if (m_loopCounter) {
	    if (!m_cnt)	m_endAutoTest = true;
	    else m_cnt--;
	}

	if (g_showDebugInfo) std::cout << "endAutoTest" << std::endl;

	return m_endAutoTest;}

    inline bool endAutoTest(bool b) { m_endAutoTest = b; return m_endAutoTest;

	if (g_showDebugInfo) std::cout << "endAutoTest" << std::endl;
    }

#ifdef _USE_MY_TRIGGER_FUNCTIONS_ // set this to have callbacks for the following events.
public:

	void showRuntime( const _TIMEVAL_& runTime)
	{
	if (!g_showDebugInfo)
		return;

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

	if (!g_showDebugInfo)
		return true;
	char tBuf[256];
	tm t;
	strftime(tBuf, 256, "%d/%b/%Y %H:%M:%S", localtime_r(&startTime.tv_sec, &t));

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
        tm t;
	strftime(tBuf, 256, "%d/%b/%Y %H:%M:%S", localtime_r(&startTime.tv_sec, &t));
	if (g_showDebugInfo) cout << "Lot: " << lotID << " Started : " <<  tBuf << endl;
	//		if (isMappingEquipment()) cout << "Curi Thinks it's mapping...." << endl;
	//               std::string u, mo;
	//                double si, dh, dw;
	//                long cx, cy;
	//                bool up, rp;
	//		if (getMapInfo(u, si, dh, dw, mo, cx, cy, up, rp)) cout << "Curi Thinks it's mapping...." << endl;

	if( getNewHandshakeRecieved() )
		makeHandshake();

	if (isMappingEquipment()) {
	    if (g_showDebugInfo) std::cout << "lotStart mappingEquipment is TRUE" << std::endl;
	    const siteInfoArray mySiteInfo = getSiteInfo ();
	    CURI_LONG xc = 0, yc = 0, zc = 0;
	    getMapCoOrdinates(0, xc, yc, zc);
	    int2Str l_siteOffsets;
	    size_t idx = 0;
	    FA_LONG l_sitesPerHead = 0;
	    for (idx = 0; idx < mySiteInfo.size(); idx++) if (mySiteInfo[idx].syncID > l_sitesPerHead) l_sitesPerHead = mySiteInfo[idx].syncID;
	    // site numbers are zero based, so add on to get the actual count
	    l_sitesPerHead++;

	    for (idx = 0; idx < mySiteInfo.size(); idx++) {
		CURI_LONG curSite = mySiteInfo[idx].siteNumber;
		CURI_LONG xOff = 0, yOff = 0, zOff = 0;
		getMapCoOrdinates(curSite, xOff, yOff, zOff);
		xOff -= xc;
		yOff -= yc;
		zOff -= zc;

		int2Str::iterator testHeadIter = l_siteOffsets.find(mySiteInfo[idx].asyncID);
		if (testHeadIter == l_siteOffsets.end()) {
		    l_siteOffsets[mySiteInfo[idx].asyncID] = std::string("OFFSETS ");
		    testHeadIter = l_siteOffsets.find(mySiteInfo[idx].asyncID);
		    char nSitesBuf[256];
		    sprintf(nSitesBuf, "%d ", l_sitesPerHead);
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
		if (g_showDebugInfo) std::cout << "Head: " << l_headIter->first << " | " << l_headIter->second << std::endl;
		int idx = l_headIter->first;
		m_commandArray[idx] = l_headIter->second;
		invoke (m_writerArray[idx], m_commandArray[idx]);
		bool got_response = false;
		std::string reply("");
		while (got_response == false) {
		    invoke (m_readerArray[idx]);
		    reply = get (m_readerArray[idx]);
		    if (g_showDebugInfoComm) std::cout << "REPLY: " << reply << std::endl;
		    if (_STRNICMP_ ("CMD", reply.c_str()) == 0)
			got_response = true;
		}
		if (g_showDebugInfo) std::cout << "REPLY: " << reply << std::endl;
	    }
	}
	else {
	    // send NO MAP command if we're not sending offset down.
	    if (g_showDebugInfo) std::cout << "lotStart mappingEquipment is FALSE" << std::endl;
	    std::string nomap("NO MAP");
	    std::string reply("");
	    for (int idx = 0; idx < m_numTesters; idx++) 	{
		invoke (m_writerArray[idx], nomap);
		    bool got_response = false;
		    while (got_response == false) {
			invoke (m_readerArray[idx]);
			reply = get (m_readerArray[idx]);
			if (g_showDebugInfoComm) std::cout << "REPLY: " << reply << std::endl;
			if (_STRNICMP_ ("CMD", reply.c_str()) == 0)
			    got_response = true;
		    }
		    if (g_showDebugInfo) std::cout << "REPLY: " << reply << std::endl;
	    }

	}
	return true;
    }

    virtual bool subLotStart(std::string &subLotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime) {
	char tBuf[256];
        tm t;
	strftime(tBuf, 256, "%d/%b/%Y %H:%M:%S", localtime_r(&startTime.tv_sec, &t));
	if (g_showDebugInfo) cout << "SubLot: " << subLotID << " Started : " <<  tBuf << endl;

	// send SOSL to the equipment
	sendSimpleCommand ("SOSL");

	return true;
    }

    virtual bool mapStart(std::string &mapID, FA_LONG &mapNumber, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime) {
	char tBuf[256];
        tm t;
	strftime(tBuf, 256, "%d/%b/%Y %H:%M:%S", localtime_r(&startTime.tv_sec, &t));

	// send SOW to the equipment
	sendSimpleCommand ("SOW");

#ifdef SHOW_MODIFY_INFO_EXAMPLE
	char modMap[256];
	mapNumber++; // Modding everything.
	sprintf(modMap, "KnownMap:%d", mapNumber);
	mapID = modMap;
#endif // SHOW_MODIFY_INFO_EXAMPLE

	if (g_showDebugInfo) cout << "Map: " << mapID << " mapNumber : " << mapNumber << " Started : " <<  tBuf << endl;
	return true;
    }

    virtual bool mapEnd(const std::string &mapID, const FA_LONG mapNumber, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime) {

	char tBuf[256];
        tm t;
	strftime(tBuf, 256, "%d/%b/%Y %H:%M:%S", localtime_r(&endTime.tv_sec, &t));
	if (g_showDebugInfo) cout << "Map: " << mapID << " mapNumber : " << mapNumber << " Finished : " <<  tBuf << endl;

	// send EOW to the equipment
	sendSimpleCommand ("EOW");

	if (g_showDebugInfo) showRuntime(runTime);

	return true;
    }

    virtual bool subLotEnd(const std::string &subLotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime) {
	char tBuf[256];
        tm t;
	strftime(tBuf, 256, "%d/%b/%Y %H:%M:%S", localtime_r(&endTime.tv_sec, &t));
	if (g_showDebugInfo) cout << "SubLot: " << subLotID << " Finished : " <<  tBuf << endl;

	// send EOSL to the equipment
	sendSimpleCommand ("EOSL");

	if (g_showDebugInfo) showRuntime(runTime);

	return true;
    }

    virtual bool lotEnd(const std::string &lotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime) {

	if (isMappingEquipment()) m_endAutoTest = true;

	// send EOSL to the equipment
	sendSimpleCommand ("EOL");

	char tBuf[256];
        tm t;
	strftime(tBuf, 256, "%d/%b/%Y %H:%M:%S", localtime_r(&endTime.tv_sec, &t));
	if (g_showDebugInfo) cout << "Lot: " << lotID << " Finished : " <<  tBuf << endl;

	if (g_showDebugInfo) showRuntime(runTime);

    setNewHandshakeRecieved( true );

	return true;
    }

	virtual bool datalogUpdate(const FA_LONG site, const std::string &token, const std::string &value, bool newToken) {
	if (!g_showDebugInfo)
		return true;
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
			    const std::string alarmReference, const std::string& alarmStr, FA_LONG alarmID,
			    std::string& alarmReply, const _TIMEVAL_ &alarmTime)
    {
	//std::cerr << (system_alarm ? "System Alarm: " : "Equipment Alarm: ") << (critical_alarm ? "[Critical] " : "");
	//std::cerr << "Reference: [" << alarmReference << "] " << "Alarm: [" << alarmStr << "]:" << alarmID << " ";
    string msg = (system_alarm ? "System Alarm: " : "Equipment Alarm: ");
    msg += (critical_alarm ? "[Critical] " : "");
    msg += "Reference: [" + alarmReference + "] ";
    msg += "Alarm: [";
    msg += alarmStr;
    msg += "]:";
    msg += alarmID;
    msg += " ";

	char tBuf[256];
        tm t;
	strftime(tBuf, 256, "%d/%b/%Y %H:%M:%S", localtime_r(&alarmTime.tv_sec, &t));

	//std::cerr << "At: [" << tBuf << "]" << std::endl;
    msg += "At: [";
    msg += tBuf;
    msg += "]";
    logOutput( msg.c_str() );

	// Let's put the time and alarm token into the reply. The reply is passed to the equipment onAlarm() function.

	alarmReply = std::string(tBuf) + std::string(" [") + alarmStr + std::string("]");
	return true;
    }

    virtual bool clearAlarm(const std::string& alarmReference)
    {
	//std::cerr << "Clearing Alarm: [" << alarmReference << "]" << std::endl;
    string msg = "Clearing Alarm: [";
    msg += alarmReference;
    msg += "]";
    logOutput( msg.c_str() );
	return true;
    }

#endif // _USE_MY_TRIGGER_FUNCTIONS_ // set this to have callbacks for the following events.


    bool initEquipment (std::string equipmentName)
    {
        if (g_showDebugInfo) std::cout << "initEquipment :" << equipmentName << std::endl;
        m_equipmentName = equipmentName;
        invoke ("setEquipment", m_equipmentName);

        // wait for the slaves to send you there ready before you continue
        return makeHandshake();
    }

    bool makeHandshake()
    {
        setNewHandshakeRecieved( false );

	    createCommandStrings ();

        std::string response ("");
        for (int ii=0; ii<m_numTesters; ii++)
        {
            bool got_handshake = false;
            if (g_showDebugInfo) std::cout << "Server try to get handshake: " << std::endl;
            while (got_handshake == false)
            {
                //_SLEEP_MSEC_(200);

                invoke (m_readerArray[ii]);
                response = get(m_readerArray[ii]);

                if (_STRNICMP_ ("IMA", response.c_str()) == 0)
                {
                    got_handshake = true;
                    if (g_showDebugInfo) std::cout << "Server got handshake: " << response << std::endl;
                }
            }

            if (g_showDebugInfo) std::cout << "Server try to send handshake: " << m_readerArray[ii] << std::endl;
            invoke (m_writerArray[ii], m_readerArray[ii]);
            if (g_showDebugInfo) std::cout << "Server sent handshake: "  << std::endl;

            got_handshake = false;
            while (got_handshake == false)
            {
                invoke (m_readerArray[ii]);
                response = get(m_readerArray[ii]);

                if (_STRNICMP_ ("CMD OK", response.c_str()) == 0)
                {
                    got_handshake = true;
                    if (g_showDebugInfo) std::cout << "Server got handshake confirmation: " << response << std::endl;
                }
            }

        }

        return true;
    }

    /*bool storeSiteInformation (int numSites, struct globalSiteInfo *globalSites)
    {
	if (numSites <= 0) return false;

	siteInfoArray mySiteInfo;

	// push back into mySiteInfo the the data for this site..
	for (int idx = 0; idx < numSites; idx++) {
	    mySiteInfo.push_back(siteInfo(globalSites[idx].globalSite,globalSites[idx].testerNum,globalSites[idx].testerSite,0));
	}


	return setTesterSiteInfo(mySiteInfo);;
    }*/

	// Need this function for not standard sitemap
	void fixScrambledSerialNumbers( siteInfoArray& mySiteInfo )
	{
		FA_LONG lowestSN = -1;
		siteInfoArray::iterator siteCheck;
		// Get lowest serial number
		for( siteCheck = mySiteInfo.begin(); siteCheck != mySiteInfo.end(); ++siteCheck )
		{
			if( lowestSN == -1 || lowestSN > (*siteCheck).deviceNumber )
			{
				lowestSN = (*siteCheck).deviceNumber;
			}
		}


		FA_LONG testerFirstSite = 0;
		size_t totalSites = getNumSites();
		// Site enable array must contain enabled site sequence number on each position and -1 for disabled sites
		FA_LONG* siteEnableArray = new FA_LONG[totalSites];
		// Process per testhead
		for(int testerNum = 0; testerNum < m_numTesters; testerNum++ )
		{
			// Init site enable array
			for( size_t i=0; i<totalSites; i++ )
				siteEnableArray[i] = -1;

			// Fill site enable array with only enabled site numbers in their number position
			for( siteCheck = mySiteInfo.begin(); siteCheck != mySiteInfo.end(); ++siteCheck )
			{
				if( testerNum == (*siteCheck).asyncID )
				{
					siteEnableArray[(*siteCheck).syncID] = (*siteCheck).syncID;
				}
			}

			// Reduce site enable array values by number of desabled sites before that site
			FA_LONG enabledSites = 0;
			FA_LONG disabledSites = 0;
			for( size_t i=0; i<totalSites; i++ )
			{
				if( siteEnableArray[i] == -1 )
					disabledSites++;
				else
				{
					enabledSites++;
					siteEnableArray[i] -= disabledSites;
				}
			}

			// Replace initial serial numbers with calculated numbers
			for( siteCheck = mySiteInfo.begin(); siteCheck != mySiteInfo.end(); ++siteCheck )
			{
				if( testerNum == (*siteCheck).asyncID )
				{
					FA_LONG siteNum = (*siteCheck).syncID;
					(*siteCheck).deviceNumber = lowestSN + testerFirstSite + siteEnableArray[siteNum];
				}
			}

			testerFirstSite += enabledSites;
		}

		delete[] siteEnableArray;
	}

    bool sendSitesToTest ()
    {
	if( getNextSerialNumber() != -1 )
	{
		setDeviceNumber( getNextSerialNumber(), -1 );
		setNextSerialNumber( -1 );
	}

	if( g_currentSiteMap.size() == 0 )
		g_currentSiteMap = getSitesReady();
	if (g_currentSiteMap.size() > 0) {
	    //testingSites (siteMap);  // Tell master CURI what sites are being tested so it knows to wait before binning.
	    siteInfoArray mySiteInfo = getSiteInfo (g_currentSiteMap);
		fixScrambledSerialNumbers( mySiteInfo );
	    char globCoords[128] = "";
	    if (isMappingEquipment()) {
		CURI_LONG xcoord = 0;
		CURI_LONG ycoord = 0;
		CURI_LONG zcoord = 0;
		getMapCoOrdinates(0, xcoord, ycoord, zcoord);
		sprintf (globCoords, "[X%d,Y%d,Z%d]", xcoord, ycoord, zcoord);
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
			FA_LONG siteNum = (*siteCheck).syncID;
			FA_LONG deviceNum = (*siteCheck).deviceNumber;
			int retestFlag = 0;
			numSites++;

			// Generate string for each site and concatonate.
			char sitedata[128] = "";
			sprintf (sitedata, "[%d,%d,%d]", siteNum, retestFlag, deviceNum);
			testCommand += sitedata;

		    }
		}
		// Need to cache numSites per tester so getTestresults() can use it.
		m_numSitesPerTester[testerNum] = numSites;
		m_commandArray[testerNum] = "TEST SITES ";
		char sitesString[12];
		snprintf (sitesString, sizeof(sitesString), "%d ", numSites);
		m_commandArray[testerNum] += sitesString;
		m_commandArray[testerNum] += testCommand;
		if (g_showDebugInfo) std::cout << "command: " << m_commandArray[testerNum] <<std::endl;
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
			if (g_showDebugInfoComm) std::cout << "REPLY: " << reply << std::endl;
			if (_STRNICMP_ ("CMD", reply.c_str()) == 0)
			    got_response = true;
            else if(!getThreadRunning())
                break;
		    }
		    if (g_showDebugInfo) std::cout << "REPLY: " << reply << std::endl;
		}
	    }
        
        if( getThreadRunning() )
        {
            testingSites (g_currentSiteMap);  // Tell master CURI what sites are being tested so it knows to wait before binning.
            g_currentSiteMap.clear();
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
            if(getNewHandshakeRecieved())
                return false;
		    if (isBin == true) {
			siteInfoArray::const_iterator siteCheck;
			for (siteCheck = mySiteInfo.begin(); siteCheck != mySiteInfo.end(); siteCheck++) {
			    if ((((*siteCheck).asyncID)== testerNum) && (((*siteCheck).syncID) == bi.siteNumber)) {
				// send the bin information to the robot
				if (g_showDebugInfo) std::cout << "robot bin: " << (*siteCheck).siteNumber << " " << bi.softBin << std::endl;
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


void* runLot( void* equipment )
{
	string l_Equipment( (const char*)equipment );
	if (g_showDebugInfo) cout << "CURI loop thread run. Equipment: \"" << l_Equipment << "\"" << endl;

	siteInfoArray mySiteInfo;
	if( stuffSiteInfo( mySiteInfo ) == 0 )
	{
	    //cerr << "No sitemap exists! CURI will not work!" << endl;
        logOutput("No sitemap exists! CURI will not work!");
	    return 0;
	}

	curi_interface robots( getNumTesters() );
    g_probot = &robots;



	// This makes [My Lot ID] the test programs token for lot id's
	// If there is a lot<start/end> virtual function declared in the class, the token [My Lot ID] will
	// be passed as the access token to [Lot ID]
	robots.invoke(std::string("tie"), std::string("[Lot ID] [My Lot ID]"));
	robots.invoke(std::string("tie"), std::string("[Current Equipment] [DeviceID]"));

	robots.set(std::string("My Lot ID"), std::string("My Lot"));
	robots.set(std::string("Lot ID"), std::string("My Lot 123"));
	robots.set(std::string("Operator"), std::string("Any Operator"));


	if (g_showDebugInfo) cout << "Lot ID : " << robots.get("Lot ID") << endl;
	if (g_showDebugInfo) cout << "Unknown : " << robots.get("") << endl;


	if (g_showDebugInfo) std::cout << "Equipment used is " << l_Equipment << std::endl;

	robots.initEquipment (l_Equipment);



	std::string curEq;
	curEq = robots.get("Current Equipment");
	if (g_showDebugInfo) cout << "Current Equipment is : \"" << curEq << "\"" << endl;
	if( curEq == "")
	{
	    //cerr << "Wrong equipment name!" << endl;
        logOutput("Wrong equipment name!");
		return 0;
	}

	// Lets see what the equipment can do:
	if (g_showDebugInfo && curEq.length() > 0) {
		cout << "Equipment Sets Lot ID    : " << (curEq = robots.get("Equipment Sets Lot ID")) << endl;
		cout << "Equipment Sets Map ID    : " << (curEq = robots.get("Equipment Sets Map ID")) << endl;
		cout << "Equipment Sets SubLot ID : " << (curEq = robots.get("Equipment Sets SubLot ID")) << endl;
	}


	robots.setTesterSiteInfo( mySiteInfo );

	if (g_showDebugInfo) cout << "About to start testing..." << endl;

    robots.setNumTesterSites( 256 );
	robots.invoke("start");

    //pthread_mutex_lock( &thread_flag_mutex );

    while( /*!robots.endAutoTest()*/true )
    {
        pthread_mutex_lock( &thread_flag_mutex );
        while( !thread_flag )
        {
            pthread_cond_wait( &thread_flag_cv, &thread_flag_mutex );
            if( start_stop_flag )
                setNewHandshakeRecieved( true );
        }

        pthread_mutex_unlock( &thread_flag_mutex );

        try
        {
            if( getThreadExit() )
                break;

            if( getNeedReloadSiteInfo() )
            {
                stuffSiteInfo( mySiteInfo );
                robots.setTesterSiteInfo( mySiteInfo );
                g_currentSiteMap.clear();
                setNeedReloadSiteInfo( false );
            }


            if( getNewHandshakeRecieved() )
                robots.makeHandshake();

            robots.sendSitesToTest ();

            if( getThreadRunning() )
                robots.getTesterResults ();

#ifdef PRE33
		}
		catch (...)
		{
			_SLEEP_MSEC_(100);
			//cerr << "Exception" << endl;
            logOutput("Exception");
		}
#else
		}
		catch (simpleTesterException&)
		{
			_SLEEP_MSEC_(100);
			//cerr << "Exception" << endl;
            logOutput("Exception");
		}

#endif
	}
	robots.endAutoTest(false);

	if (g_showDebugInfo) cout << "CURI loop thread exit...." << endl;
    g_probot = 0;
	g_thread_id = 0;
	return 0;
}

ImaCuriServer::ImaCuriServer(FuncLogOutAPI* ptrLogOutput)
{
    initialize_flag();
    g_ptrLogOutput = ptrLogOutput;
}

ImaCuriServer::~ImaCuriServer()
{
    ;
}

void ImaCuriServer::icsSetEquipment( const char* equipment )
{
    if (g_showDebugInfo) cout << "icsSetEquipment.... " << equipment << endl;

    if( equipment != getEquipment() )
    {
        if (g_showDebugInfo) cout << "Exit server thread to restart with new equipment...." << equipment << endl;
        if( g_thread_id )
        {
            setThreadExit( true );
            icsStart();
            pthread_join( g_thread_id, NULL );
        }
        setThreadExit( false );
    }

    setEquipment( equipment );
    if( isNonCuriMode() )
        return;

    // Run server thread
    if( !g_thread_id )
        pthread_create( &g_thread_id, NULL, &runLot, (void*)getEquipment().c_str() );
}

void ImaCuriServer::icsStart()
{
    if (g_showDebugInfo) cout << "icsStart...." << endl;

    if( isNonCuriMode() )
        return;

    set_thread_flag( true, true );
}

void ImaCuriServer::icsStop()
{
    if (g_showDebugInfo) cout << "icsStop...." << endl;

    if( isNonCuriMode() )
        return;

    set_thread_flag( false, true );
}

void ImaCuriServer::icsPause()
{
    if (g_showDebugInfo) cout << "icsPause...." << endl;

    if( isNonCuriMode() )
        return;

    set_thread_flag( false, false );
    
    _SLEEP_MSEC_(500);
    
    if (g_showDebugInfo) cout << "icsPause....EXIT" << endl;
}

void ImaCuriServer::icsResume(bool stop)
{
    if (g_showDebugInfo) cout << "icsResume.... " << stop << endl;

    if( isNonCuriMode() )
        return;

    if(!stop)
        set_thread_flag( true, false );
}

void ImaCuriServer::icsReset()
{
    if (g_showDebugInfo) cout << "icsReset...." << endl;

    //set_thread_flag( false, true );
}

void ImaCuriServer::icsGetSiteMap( std::vector<globalSiteInfo>& siteMap )
{
    if (g_showDebugInfo) cout << "icsGetSiteMap...." << endl;

    siteMap.clear();

    if( g_probot )
    {
        siteInfoArray loadedSiteInfo = g_probot->getSiteInfo();
        globalSiteInfo siteInfo;
        for( FA_ULONG i=0; i<loadedSiteInfo.size(); i++ )
        {
            siteInfo.globalSite = loadedSiteInfo[i].siteNumber;
            siteInfo.testerNum = loadedSiteInfo[i].asyncID;
            siteInfo.testerSite = loadedSiteInfo[i].syncID;
            siteMap.push_back( siteInfo );
        }        
    }
}

void ImaCuriServer::setActiveTestheadNum( int numTesthead )
{
    if (g_showDebugInfo) cout << "setActiveTestheadNum...." << numTesthead << endl;

    setNumTesters( numTesthead );
}

void ImaCuriServer::setJobFilePath( const char* jobFilePath )
{
    if (g_showDebugInfo) cout << "setJobFilePath...." << jobFilePath << endl;

    setJobFile( jobFilePath );
    
    if( g_probot )
    {
        g_probot->setNumTesterSites( 256 );
    }    

    setNeedReloadSiteInfo( true );
}

void ImaCuriServer::setTPSiteNum( int sites )
{
    if (g_showDebugInfo) cout << "setTPSiteNum...." << sites << endl;

    setNumSites( sites );
}

void ImaCuriServer::setSerialNumber( FA_ULONG nextSerialNumber )
{
    if (g_showDebugInfo) cout << "setSerialNumber...." << nextSerialNumber << endl;

    setNextSerialNumber( nextSerialNumber );
}

void ImaCuriServer::oicDisableSites(const std::vector<FA_ULONG>& siteNumbers)
{
    if (g_showDebugInfo)
    {
        cout << "oicDisableSites....";

        for( size_t i = 0; i < siteNumbers.size(); ++i )
            cout << " " << siteNumbers[i];

        cout << endl;
    }

    adjustDisabledSites( siteNumbers, false );

    setNeedReloadSiteInfo( true );
}

void ImaCuriServer::oicEnableSites(const std::vector<FA_ULONG>& siteNumbers)
{
    if (g_showDebugInfo)
    {
        cout << "oicEnableSites....";

        for( size_t i = 0; i < siteNumbers.size(); ++i )
            cout << " " << siteNumbers[i];

        cout << endl;
    }

    adjustDisabledSites( siteNumbers, true );

    setNeedReloadSiteInfo( true );
}
