#include "stdafx.h"
#include "curi_manager.h"
#include "production_manager_intern.h"
#include "production_manager.h"
#include <process.h>

#if (defined(WIN32) || defined(_WINDOWS))

#define USER_ENV_STR	"USERNAME"
#define _TEST_FILE_EXIST_(f, b) { DWORD dwAttrib = GetFileAttributes(f); b = (dwAttrib != INVALID_FILE_ATTRIBUTES ? true : false); }

#else

#include <dlfcn.h>
#include <sys/stat.h>
#define USER_ENV_STR	"USER"
#define _TEST_FILE_EXIST_(f, b) { struct stat lbuf;  b = (stat(f, &lbuf) ? false : true); } 

#endif


#ifdef _DEBUG
#define new DEBUG_NEW
#endif



const std::string g_badStrReturn("");

// Simple helper function.
bool convertPathsToVectorPaths(const std::string& paths, std::vector<std::string>& vecPaths, bool clearVector = true);
void strReplace(std::string& str, int fromCh, int toCh);



void strReplace(std::string& str, int fromCh, int toCh)
{
	std::string::iterator sIter;
	for (sIter = str.begin(); sIter != str.end(); sIter++) if (*sIter == fromCh) *sIter = toCh;
}


bool convertPathsToVectorPaths(const std::string& paths, std::vector<std::string>& vecPaths, bool clearVector)
{
	if (clearVector) vecPaths.clear();

	std::string::size_type curPos;

	if ((curPos = paths.find(";")) == std::string::npos) {
		if (paths.length() > 0) vecPaths.push_back(paths);
		return (vecPaths.size() > 0 ? true : false);
	}

	// otherwise, split and add.

	std::string subPath = paths.substr(0, curPos);
	if (subPath.size() > 0) vecPaths.push_back(subPath);

	if ((curPos+1) < paths.length()) {
		subPath = paths.substr(curPos+1, paths.length() -(curPos));
		return convertPathsToVectorPaths(subPath, vecPaths, false);
	}
	return true;
}

// The main class

production_manager_interface::production_manager_interface() : m_userName(getenv(USER_ENV_STR)), m_recipeFile(((getenv("XTOS_RECIPEFILE") == NULL) ? "" : getenv("XTOS_RECIPEFILE")))
{
	m_domain = "";
	m_tester = "localhost";
	m_port = 6620;
	m_loggedIn = false;

	m_sapphireBasePath = "";
	m_orionStarted = false;

	m_programLoaded = false;

	m_programXmlPaths.clear();
	m_programClassPaths.clear();
	m_patternPaths.clear();


	m_baseDatalogPath = "";
	m_dutFlow = "Begin";
	m_dutTestTimeout = -1.0;

    m_status = "";
	m_statusCode = 0;
	m_programState = "NotConnected";
	m_endAutoTest = false;

	m_hAutoTestThread = NULL;
	m_AutoTestThreadID = 0;

	m_pm = new production_manager(m_status, m_statusCode, m_programState);
    m_pm->OrbStart();

	m_cm = NULL;
}

production_manager_interface::~production_manager_interface()
{
	m_userName.clear();
	m_tester.clear();
	m_domain.clear();
	m_sapphireBasePath.clear();
	m_programXmlPaths.clear();
	m_programClassPaths.clear();
	m_patternPaths.clear();

}

bool production_manager_interface::validatePath(const std::string& whichPath, std::string& validatedPath)
{
	bool ok = false;
	_TEST_FILE_EXIST_(whichPath.c_str(), ok);

	// This is always windows. So we convert from "\" to "/", not that it makes any
	// real difference.

	if (!ok) {
		if (m_programXmlPaths.size() > 0) { // We try with the first program path
			std::string testStr = m_programXmlPaths[0] + std::string("\\") +  whichPath;
			_TEST_FILE_EXIST_(testStr.c_str(), ok);
			if (ok) validatedPath = testStr;
		}
	} else validatedPath = whichPath;

	if (ok) {
		strReplace(validatedPath, '/', '\\');
		size_t pos;
		do {
			pos = validatedPath.find("\\.\\");
			if (pos != std::string::npos) {
				std::string leftStr, rightStr;
				leftStr = validatedPath.substr(0, pos); // Should include first '\\'
				rightStr = validatedPath.substr(pos+2);
				validatedPath = leftStr+rightStr;
			}
		} while (pos != std::string::npos);
		std::string::reference lastCh = validatedPath.at((validatedPath.length()-1));
		if (lastCh == '\\') validatedPath = validatedPath.substr(0, (validatedPath.length()-2));
	}


	return ok;
}
// Passwd should not be const to indicate it is not safe to store
bool production_manager_interface::connect(bool startOrionIfNotRunning, char *passwd)
{
	if (!m_loggedIn) {
		if (!m_orionStarted) {
			m_orionStarted = m_pm->ConnectToOrion(m_tester, m_port, m_sapphireBasePath);

			// Second pass on trying to connect to Orion by starting the process this time
			if (!m_orionStarted) {
				// need to check startOrion flag here as the above statement tries to connect
				// to a running orion, if no orion is running, then try to start it.
				if (!startOrion()) return false;
			}

			// Add CURI here.
			if (!m_cm) { 
				m_cm = new curi_manager(*this, *m_pm, m_hAutoTestThread);
				if (!m_cm) {
					m_status = "ERROR: Unable to start CURI interface";
					m_statusCode = -1;
					return false;
				}
				if (!m_cm->invoke("init", "false", false)) {
					m_status = "ERROR: Unable to initialize CURI interface";
					m_statusCode = -1;
					return false;
				}
				else { // Create the basic tie maps for XTOS:
					m_cm->tie("Lot ID", "LotId");
					m_cm->tie("Map ID", "WaferId");
					m_cm->tie("Current Equipment", "HandlerType");
					m_cm->tie("Equipment Library Name", "HandlerId");
					m_cm->tie("Communications Interface", "ExtraEquiptType");
				} 
			}
		}

		m_loggedIn = m_pm->LogIn(m_userName, (passwd == NULL ? "" : passwd), m_domain);
		if (!m_loggedIn) return false;
	}

	// Now check if there is a program loaded, if so, connect and gather information for the class.
	
	std::string o_uName = "";
	m_programLoaded = m_pm->CheckExistingTestProgram(o_uName);

	if (m_programLoaded) {
		if (!m_pm->AttachTp(m_userName, "", m_domain)) return false;
		// Else, lets fill in some more info in the structure.
		std::string progPath = "";
		bool ok = m_pm->getTpInfo("Path", progPath);
		if (ok) {
			// Split the progPath into the vector.
			convertPathsToVectorPaths(progPath, m_programXmlPaths);
			ok = m_pm->getTpInfo("TpState", m_programState);
		}
		if (ok) { 
			if (m_pm->getTpEnv("XTOS_PATTERNPATH", progPath)) convertPathsToVectorPaths(progPath, m_patternPaths);
		    if (m_pm->getTpEnv("XTOS_CLASSPATH", progPath)) convertPathsToVectorPaths(progPath, m_programClassPaths);
		}

		if (!m_pm->createResultConsumer(m_cm, m_status, m_statusCode)) {
			m_status = "ERROR: Unable to start XTOS Result Consumer";
			m_statusCode = -1;
			return false;
		}
	}


	return true;
}

bool production_manager_interface::startOrion(void)
{
	long procID;
	if (m_sapphireBasePath.length() > 0) {
		std::string orionExe = m_sapphireBasePath;
		orionExe += std::string("\\bin\\orion.exe");
		if (!validatePath(orionExe)) return false;
		// Quote the name in case there are any spaces in the string.
		std::string quotedOrionExe = std::string("\"") + orionExe + std::string("\"");
		if (!m_pm->startApplication(quotedOrionExe, procID)) return false;
	}
	else if (!m_pm->startApplication("orion", procID)) return false;
	// OK, we started the process successfully, now we must wait for a bit
	// and see if we can connect.
	// We try 24 times with five second intervals (2 min), this allows faster processes
	// to return quicker.

	int repeatTryCount = 0;
	do {
		repeatTryCount++;
		m_status = "";
		m_statusCode = 0; // Only let the last fail go into status codes.
        m_orionStarted = m_pm->ConnectToOrion(m_tester, m_port, m_sapphireBasePath);
		if (!m_orionStarted) Sleep(5000);
	} while (!m_orionStarted && (repeatTryCount < 24));

	return m_orionStarted;
}

bool production_manager_interface::testProgram_IO_Window(bool enable)
{
	return m_pm->enable_IO_window(enable);
}

bool production_manager_interface::testProgram_IO_Window(void)
{
	return m_pm->enable_IO_window();
}

bool production_manager_interface::loadProgram(const std::string& progPath, const std::string& patPath)
{
	std::string lprogp, lpatp;
	if (!validatePath(progPath, lprogp) || !validatePath(patPath, lpatp)) return false;
	programPath(lprogp);
	patternPath(lpatp);
	return loadProgram();
}

bool production_manager_interface::loadProgram(const std::string& progPath)
{
	std::string lprogp;
	if (!validatePath(progPath, lprogp)) return false;
	programPath(lprogp);
	return loadProgram();
}

bool production_manager_interface::loadProgram(void)
{
	if (m_programLoaded) return false; // Already have a program loaded
	if (!m_pm->StartTp()) return false;

	if (!m_pm->createResultConsumer(m_cm, m_status, m_statusCode)) {
		m_status = "ERROR: Unable to start XTOS Result Consumer";
		m_statusCode = -1;
		return false;
	}

	size_t i;

	std::string l_patternPath("");
	for (i = 0; i < m_patternPaths.size(); i++) {
		if (i != 0) l_patternPath += std::string(";");
		l_patternPath += m_patternPaths[i];
	}
	if (l_patternPath.length() > 0) m_pm->setTpEnv("XTOS_PATTERNPATH", l_patternPath);

	std::string l_classPath("");
	for (i = 0; i < m_programClassPaths.size(); i++) {
		if (i != 0) l_classPath += std::string(";");
		l_classPath += m_programClassPaths[i];
	}
	if (l_classPath.length() > 0) m_pm->setTpEnv("XTOS_CLASSPATH", l_classPath);
//	if (l_classPath.length() > 0) m_pm->setTpEnv("CLASSPATH", l_classPath);

/*
	std::string l_programFiles("");
	for (i = 0; i < m_programXmlPaths.size(); i++) {
		if (i != 0) l_programFiles += std::string(";");

		std::string l_prog = m_programXmlPaths[i];
		std::string::reference lastCh = l_prog.at((l_prog.length()-1));
		if (!((lastCh == '\\') || (lastCh == '/'))) l_prog += std::string("\\");
		l_prog += std::string("*.xml");

		l_programFiles += l_prog;
	}
*/
	//m_pm->setTpEnv("NPT_CONVERT_DEBUG_TIMEOUT", "2");
	//m_pm->setTpEnv("XTOS_ENABLEPMMLARGERMEM", "1");

	return (m_programLoaded = m_pm->LoadXml(m_programXmlPaths));
}



bool production_manager_interface::runToReadyState(void)
{
	bool ok = true;

	if (!m_programLoaded) {
		m_status = "ERROR: No Program Loaded!";
		m_statusCode = -1;
		return false;
	}
	// If we are attached, then we start up CURI.
	// GIL, need to add production_manager for result consumer
	if (!m_cm) { 
		m_status = "ERROR: No CURI INTERFACE!";
		m_statusCode = -1;
		return false;
	}

	if (m_programState.compare("TpInitialState") == 0) ok = m_pm->RunFlow("Install");
	if (ok && (m_programState.compare("TpLoadboardSafeState") == 0)) ok = m_pm->RunFlow("Init");
	if (!(ok && (m_programState.compare("TpDutSafeState") == 0))) ok = false;

	// At this state, we can ask the test program for the number of sites the program supports.

	std::vector<long> l_testerSites;
	if (!m_pm->getTesterSites(l_testerSites)) return false;

	unsigned int i = 0;
    long lastSite = 0;
	// Really should populate siteInfo vector, but cheating for now and just setting the last site.
	for (i = 0; i < l_testerSites.size(); i++) if (l_testerSites[i] > lastSite) lastSite = l_testerSites[i];

	lastSite++;
	return m_cm->setNumTesterSites(lastSite);
}

bool g_pm_paused = false;

bool production_manager_interface::executeManualFlow(const std::string& whichFlow)
{
	bool ok = true;

	if (!m_programLoaded) {
		m_status = "ERROR: No Program Loaded!";
		m_statusCode = -1;
		return false;
	}

	if (m_hAutoTestThread != NULL) {
		// check the run status first. (When implemented in CURI!!!)
		// const std::string &runStatus = m_cm->get("Run Status");
		if ((!g_pm_paused) || (m_cm->getSitesTesting().size() > 0)) {
			m_status = "ERROR: Cannot run Manual flow while auto testing!";
			m_statusCode = -1;
			return false;
		}
	}

	return m_pm->RunManualFlow(whichFlow);
}

bool production_manager_interface::currentCuriEquipment(std::string& currentEquipment)
{
	if (m_cm == NULL) {
		m_status = "ERROR: Curi Interface not attached";
		m_statusCode = -1;
		currentEquipment = "";
		return false;
	}
	currentEquipment = m_cm->get("Current Equipment");
	return ((currentEquipment.size() > 0) ? true : false);
}

bool production_manager_interface::getCuriEquipmentList(std::vector<std::string>& equipmentList)
{
	if (m_cm == NULL) {
		m_status = "ERROR: Curi Interface not attached";
		m_statusCode = -1;
		return false;
	}
	equipmentList = m_cm->getSarray("EquipmentList");
	return ((equipmentList.size() > 0) ? true : false);
}

bool production_manager_interface::setCuriEquipment(const std::string& equipment)
{
	if (m_cm == NULL) {
		m_status = "ERROR: Curi Interface not attached";
		m_statusCode = -1;
		return false;
	}
	return m_cm->invoke("setEquipment", equipment, false);
}


bool production_manager_interface::endAutoTest(bool b)
{
	if (!programLoaded()) {
		m_endAutoTest = false;
		return true; // Why end if none exists....
	}

	if (m_cm == NULL) {
		m_endAutoTest = false;
		return true; // Why end if none exists....
	}

	m_endAutoTest = true;

	if (b) { // Wait for thread loop to terminate before returning.
		m_cm->accessAutoTest(); // When we get this mutex, the thread loop has terminated.
		m_cm->releaseAutoTest(); // Dont need it any more.
	}
	g_pm_paused = false;
	return m_endAutoTest;
}


bool production_manager_interface::unloadProgram(void)
{
	bool ok = false;
	if (!programLoaded()) return true; // Why unload if none exists....

	// Should make sure it is in a paused state first, but for now, just kill it

	endAutoTest(true); // This stops the threaded getSitesReady loop.
	if (!m_cm->invoke("End Lot", "wait_end_DUT_test", false)) return false;


	ok = m_pm->KillTp();

	m_dutFlow = "Begin";
	m_dutTestTimeout = -1.0;
	m_endAutoTest = false;
	if (m_patternPaths.size() > 0) m_patternPaths.clear();
	if (m_programClassPaths.size() > 0) m_programClassPaths.clear();
	if (m_programXmlPaths.size() > 0) m_programXmlPaths.clear();
	m_programState = "NotConnected";
	m_programLoaded = false;
	m_status = "";
	m_statusCode = 0;

	return ok;
}

bool production_manager_interface::setLotParam(const std::string& token, const std::string& value)
{
	// Check if CURI needs this also.
#if 0
	if (m_cm) {
		const std::string& curiValue = m_cm->get(token);
		if (curiValue.length() > 0) m_cm->set(token, value);
	}
#else // Just setting until I update CURI to check status.
	if (m_cm) m_cm->set(token, value);
#endif
	return setTestBlockParam("StartLot", token, value);
}

bool production_manager_interface::getLotParam(const std::string& token, std::string& value)
{
	return getTestBlockParam("StartLot", token, value);
}

bool production_manager_interface::setWaferParam(const std::string& token, const std::string& value)
{
	// Check if CURI needs this also.
#if 0
	if (m_cm) {
		const std::string& curiValue = m_cm->get(token);
		if (curiValue.length() > 0) m_cm->set(token, value);
	}
#else // Just setting until I update CURI to check status.
	if (m_cm) m_cm->set(token, value);
#endif
	return setTestBlockParam("StartWafer", token, value);
}

bool production_manager_interface::getWaferParam(const std::string& token, std::string& value)
{
	return getTestBlockParam("StartWafer", token, value);
}


bool production_manager_interface::setTestBlockParam(const std::string& block, const std::string& token, const std::string& value)
{
	if (!m_programLoaded) {
		m_status = "ERROR: No Program Loaded, cannot set test block token";
		m_statusCode = -1;
		return false;
	}

	return m_pm->setTestBlockParam(block, token, value);
}

bool production_manager_interface::getTestBlockParam(const std::string& block, const std::string& token, std::string& value)
{
	if (!m_programLoaded) {
		m_status = "ERROR: No Program Loaded, cannot get test block token";
		m_statusCode = -1;
		return false;
	}

	return m_pm->getTestBlockParam(block, token, value);
}


bool production_manager_interface::autoTest(bool background)
{
	if (m_hAutoTestThread != NULL) {
		m_status = "WARNING: Already in autotest mode";
		m_statusCode = -1;
		return true;
	}

	if (!m_programLoaded) {
		m_status = "ERROR: No program loaded for auto test";
		m_statusCode = -1;
		return false;
	}
	if (!runToReadyState()) {
		m_status = "ERROR: Cannot put program in ready state";
		m_statusCode = -1;
		return false;
	}

	if (m_cm == NULL) {
		m_status = "ERROR: Curi Interface not attached";
		m_statusCode = -1;
		return false;
	}

	g_pm_paused = false;
	m_endAutoTest = false; // Reset for new testing.
	if (background) {
	    m_hAutoTestThread = (HANDLE)_beginthreadex(NULL, 0, &curi_manager::autoTest, (void *)m_cm, 0, &m_AutoTestThreadID);
		return ((m_hAutoTestThread != NULL) ? true : false);
	}
	else {
		return m_cm->autoTestFunc(dutFlow(), m_status, m_statusCode);
	}

#if 0
    m_hAutoTestThread = (HANDLE)_beginthreadex(NULL, 0, &curi_manager::autoTest, (void *)m_cm, 0, &m_AutoTestThreadID);
	if (!background) {
		WaitForSingleObject( m_hAutoTestThread, INFINITE );
		CloseHandle( m_hAutoTestThread );
		m_hAutoTestThread = NULL;
		return m_cm->autoTestExitCondition();
	}
	else if (m_hAutoTestThread != NULL) return true;

	return false;
#endif
}

bool production_manager_interface::pause(void)
{
	if (!m_programLoaded) {
		m_status = "ERROR: No program loaded for auto test";
		m_statusCode = -1;
		return false;
	}
	if (m_cm == NULL) {
		m_status = "ERROR: Curi Interface not attached";
		m_statusCode = -1;
		return false;
	}

	// Lock(m_cm->curiLock());
	bool    ok = m_cm->invoke("suspend");
	if (ok) g_pm_paused = true;
//    if (ok) ok = m_cm->invoke("WaitForBins");
	return ok;
}

bool production_manager_interface::resume(void)
{
	if (!m_programLoaded) {
		m_status = "ERROR: No program loaded for auto test";
		m_statusCode = -1;
		return false;
	}
	if (m_cm == NULL) {
		m_status = "ERROR: Curi Interface not attached";
		m_statusCode = -1;
		return false;
	}

	// Lock(m_cm->curiLock());
	g_pm_paused = false;
	return m_cm->invoke("resume");
}
#if 1
bool production_manager_interface::endLot(void)
{
	if (!m_programLoaded) {
		m_status = "STATUS: No program loaded to End Lot";
		m_statusCode = -1;
		return false;
	}
	if (m_cm == NULL) {
		m_status = "ERROR: Curi Interface not attached";
		m_statusCode = -1;
		return false;
	}
	//hack!!!!
	if (!autoTest()) resume();

	if (m_AutoTestThreadID == NULL) return m_cm->invoke("End Lot", "wait_end_DUT_test", false);
	m_endAutoTest = true;
	m_cm->m_callEndLot = true;
	//endAutoTest(true);
//	return m_cm->invoke("End Lot", "wait_end_DUT_test", false);
	return true;
}
#endif


void production_manager_interface::showRuntime(std::ostream& output, const _TIMEVAL_& runTime) 
{
	 int hrs = runTime.tv_sec / 3600;
	 int mins = ((runTime.tv_sec % 3600) / 60);
	 int secs = runTime.tv_sec %60;

	 int msec = runTime.tv_usec / 1000;
		 
	 int usec = runTime.tv_usec % 1000;

	 if (hrs) output << hrs << " hours ";
	 if (mins) output << mins << " minutes ";
	 if (secs) output << secs << " seconds ";
	 if (msec) output << msec << " ms ";
	 if (usec) output << usec << " us ";
}

void production_manager_interface::showTime(std::string& outputStr, const _TIMEVAL_& whichTime, const std::string& dateFormat, const std::string& mSec, const std::string& uSec) 
{
	char buf[2048];
	if (dateFormat.length() < 1) {
		strftime(buf, 2048, "%d/%b/%Y %H:%M:%S", localtime(&whichTime.tv_sec));
		outputStr = std::string(buf);
	} else {
		strftime(buf, 2048, dateFormat.c_str(), localtime(&whichTime.tv_sec));
		outputStr = std::string(buf);

		bool haveMsec = false;
		if (mSec.length() > 0) {
			sprintf(buf, "%ld", (long)(whichTime.tv_usec/1000));
			haveMsec = true;
			outputStr += std::string(buf);
			if (mSec.compare("%%") != 0) outputStr += mSec;
		}
		if (uSec.length() > 0) {
			long l_uSec = 0;
			if (haveMsec) l_uSec = whichTime.tv_usec%1000;
			else l_uSec = whichTime.tv_usec;
			sprintf(buf, "%ld", l_uSec);
			outputStr += std::string(buf);
			if (uSec.compare("%") != 0) outputStr += uSec;
		}
	}
}

void production_manager_interface::showTime(std::ostream& output, const _TIMEVAL_& whichTime, const std::string& dateFormat, const std::string& mSec, const std::string& uSec) 
{
	std::string sStr("");

	showTime(sStr, whichTime, dateFormat, mSec, uSec);
	output << sStr;
}


bool production_manager_interface::start_datalog(const std::string& datalogID, const std::string& baseName, bool perSite)
{
	std::string fName(m_baseDatalogPath);
	if (fName.length() > 0) fName += std::string("\\");
	fName += baseName;

	return m_pm->start_datalog(datalogID, fName, perSite);
}
bool production_manager_interface::stop_datalog(const std::string& datalogID)
{
	return m_pm->stop_datalog(datalogID);
}

bool production_manager_interface::setDatalogSwitchEntry(const std::string& datalogID, const std::string& switchToken, const std::string& switchValue, const std::string& testID)
{
	return m_pm->setDatalogSwitchEntry(datalogID, switchToken, switchValue, testID);
}

bool production_manager_interface::setSwitchTableEntry(const std::string& switchTable, const std::string& switchToken, const std::string& switchValue, const std::string& testID)
{
	return m_pm->setSwitchTableEntry(switchTable, switchToken, switchValue, testID);
}

bool production_manager_interface::getDatalogSwitchEntry(const std::string& datalogID, const std::string& switchToken, std::string& switchValue, const std::string& testID)
{
	return m_pm->getDatalogSwitchEntry(datalogID, switchToken, switchValue, testID);
}

bool production_manager_interface::getSwitchTableEntry(const std::string& switchTable, const std::string& switchToken, std::string& switchValue, const std::string& testID)
{
	return m_pm->getSwitchTableEntry(switchTable, switchToken, switchValue, testID);
}

bool production_manager_interface::setDatalogSampling(const std::vector<sampleData>& dlogSampleData)
{
	return m_pm->setDatalogSampling(dlogSampleData);
}

bool production_manager_interface::getDatalogSampling(std::vector<sampleData>& dlogSampleData)
{
	return m_pm->getDatalogSampling(dlogSampleData);
}

bool production_manager_interface::getTestList(std::vector<std::string>& testList, const std::string& flowID)
{
	std::string searchFor = flowID;
	if (flowID.length() < 1) searchFor = m_dutFlow;
	return m_pm->getTestList(testList, searchFor);
}

bool production_manager_interface::getDatalogDestinationList(std::vector<std::string>& destList)
{
	if (!m_pm) return false;
	return m_pm->getDatalogDestinationList(destList);
}


bool production_manager_interface::autoUnloadWafer(bool b) { try { return m_cm->set("AutoUnloadMap", (b ? "true" : "false")); } catch (...) {} return false; }
bool production_manager_interface::autoEndLot(bool b)      { try { return m_cm->set("AutoEndLot", (b ? "true" : "false"));    } catch (...) {} return false; }
bool production_manager_interface::autoIndexDUT(bool b)    { try { return m_cm->set("AutoIndexDUT", (b ? "true" : "false"));  } catch (...) {} return false; }


bool production_manager_interface::indexTo(long x, long y, long site)
{
	return m_cm->indexTo(x, y, site);
}

bool production_manager_interface::robotInvoke(const std::string &token, const std::string &param)
{
	if (_STRNICMP_("End Lot", token.c_str()) == 0) endAutoTest(true);
	return m_cm->invoke(token, param);
}

bool production_manager_interface::robotInvoke(const std::string &token)
{
	if (_STRNICMP_("End Lot", token.c_str()) == 0) return endLot();
	return m_cm->invoke(token);
}

const std::string &production_manager_interface::robotGet(const std::string &token)
{
	if (!m_cm) return g_badStrReturn;
	return m_cm->get(token);
}

bool production_manager_interface::robotSet(const std::string& token, const std::string& param)
{
	if (!m_cm) return false;
	return m_cm->set(token, param);
}

bool production_manager_interface::getSiteInfo(long &testProgramSiteCount, long &robotSiteCount)
{
	bool ok = true;
	if (!m_programLoaded) {
		m_status = "ERROR: No program loaded for auto test";
		m_statusCode = -1;
		ok = false;
	}
	else {
		std::vector<long> siteList;
		ok = (ok && m_pm->getTesterSites(siteList));
		if (ok) {
			unsigned idx;
			testProgramSiteCount = 0;
			for (idx = 0; idx < siteList.size(); idx++) {
				if (siteList[idx] > testProgramSiteCount) testProgramSiteCount = siteList[idx];
			}
			testProgramSiteCount++;
		}
	}
	if (m_cm == NULL) {
		m_status = "ERROR: Curi Interface not attached";
		m_statusCode = -1;
		ok = false;
	}
	else {
		ok = (ok && (robotSiteCount = m_cm->getEquipmentSitesSupported()));
	}

	return ok;
}

bool production_manager_interface::setNextCondition(ROBOT_SEQUENCE_CONDITION condition)
{
	bool ok = true;

	if (m_cm == NULL) {
		m_status = "ERROR: Curi Interface not attached";
		m_statusCode = -1;
		ok = false;
	}

	switch (condition) {
		case END_MAP_CONDITION    : ok = m_cm->invoke("Next Condition", "End Map", false); 
			break;
		case END_LOT_CONDITION    : ok = m_cm->invoke("Next Condition", "End Lot", false); 
			break;
		default : ok = false;
	}

	return ok;
}

bool production_manager_interface::getMapInfo(std::string& units, double& mapSize, double& dieHeight, double& dieWidth, std::string& mapOrientation, long& centerX, long& centerY, bool& upPositive, bool& rightPositive)
{
	bool ok = true;

	if (m_cm == NULL) {
		m_status = "ERROR: Curi Interface not attached";
		m_statusCode = -1;
		ok = false;
	}

	if (ok) ok = m_cm->getMapInfo(units, mapSize, dieHeight, dieWidth, mapOrientation, centerX, centerY, upPositive, rightPositive);
	
	return ok;
}

bool production_manager_interface::startApplication(const std::string& theApp, long& processID)
{
	if (!m_orionStarted) {
		m_status = std::string("ERROR: Orion not started, ") + theApp + std::string(" cannot be started");
		m_statusCode = -1;
		return false;
	}

	return m_pm->startApplication(theApp, processID);
}

#ifdef _USE_XTOS_PLUGINS_

bool production_manager_interface::startPlugin(const std::string& thePlugin, void *theRuntimeClass)
// bool production_manager_interface::startPlugin(const std::string& thePlugin, void *theRuntimeClass, void *theChildFrame, void *theDockFrame)
{
	if (!m_orionStarted) {
		m_status = std::string("ERROR: Orion not started, ") + thePlugin + std::string(" cannot be started");
		m_statusCode = -1;
		return false;
	}

	return m_pm->startPlugin(thePlugin, (CRuntimeClass *) theRuntimeClass);
//	return m_pm->startPlugin(thePlugin, (CRuntimeClass *) theRuntimeClass, (CRuntimeClass *) theChildFrame, (CRuntimeClass *) theDockFrame);
}
#endif

bool production_manager_interface::equipmentStatusChange(const std::string &equipmentID, bool loadStatus, bool mappingEquipment, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{return true;}
bool production_manager_interface::lotStart(std::string &lotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{return true;}
bool production_manager_interface::subLotStart(std::string &subLotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{return true;}
bool production_manager_interface::mapStart(std::string &mapID, long &mapNumber, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{return true;}
bool production_manager_interface::mapEnd(const std::string &mapID, const long mapNumber, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{return true;}
bool production_manager_interface::subLotEnd(const std::string &subLotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{return true;}
bool production_manager_interface::lotEnd(const std::string &lotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{return true;}
bool production_manager_interface::datalogUpdate(const long site, const std::string &token, const std::string &value, bool newToken)
{return true;}

bool production_manager_interface::modifySitesReady(const std::vector<sitesReady> &siteReadyList)
{return true;}


bool production_manager_interface::deviceStart(long site, long &deviceNumber, bool isMap, long x, long y, long z, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{return true;}

bool production_manager_interface::deviceEnd(const sitesReady &siteInfo, long &status, long &softBin, long &hardBin, const std::string &softBinID, const std::string &hardBinID, bool isMap, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{return true;}

bool production_manager_interface::onRobotCondition(ROBOT_SEQUENCE_CONDITION condition)
{return true;}

