/*---------------------------------------------------------------------------------------------------
HISTORY
10/19/10 agilliga ERT 131837: Added get skip bin logic when equipment changes to update for new equipment.
10/19/10 agilliga ERT 131837: Changed atoi calls over to sscanf, while this is a windows only tool, atoi has cross platform issues.
10/19/10 agilliga ERT 131837: Merged changed from Ruben into legacy copy of file
10/06/10 rmkrtchy ERT 131837: VATE hangs up if user disabled any site in user program.
10/06/10 rmkrtchy ERT 131840: Unexpected End Lot message on run progam with CURI robots (under GEM control)
01/11/11 rmkrtchy ERT 133214: Synchronize VATE 7.0 with CURI changes.
01/14/11 rmkrtchy ERT 133214: addendum for ERT 133233
01/14/11 rmkrtchy ERT 133258: Problem with Lot ID name 
03/17/11 rmkrtchy ERT 134268: Remove incorrect pass_bins[] array usage.
07/07/11 rmkrtchy MERGE with CURI_Bridge for CURI version 1.10.1.91
09/28/11 rmkrtchy ERT 137897: Manual handlers allows using max 4 sites
12/02/11 rmkrtchy ERT 138475: Suppress adding _w001 to wafer ID
01/19/12 rmkrtchy Merge
02/03/12 rmkrtchy ERT 140068: STDF - missing CENTER_X CENTER Y (merge form Andrew)
02/03/12 rmkrtchy ERT 140778: STDF - missing prober SDR_HAND_ID (merge form Andrew && added for all subsequent wafers)
----------------------------------------------------------------------------------------------------*/

#define CURI_PLATFORM_USE_WINDOWS_H
#define JAR_DEBUG_FLAG 0
#include <cmos_curi_platform.h>
#include <sstream>

#define ASL2CURI_USE_MAPMEM
#include "asl_headers.h"
#undef ASL2CURI_USE_MAPMEM

#include <cmos_PrecisionTimer.h>

// Get the virutal interface
#include "vate_user_production_interface.h"

#include "aslCallbacks.h"

#define MAX_HANDLER_NAME_LEN 16

#include "vate_user_production_hooks.h"

#include "asl2Curi.h"
#include "asl2curiSetup.h"



#include <stdio.h>
#include <process.h>

#ifdef DEBUG
// #define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#if 0
#include <fstream>
#endif

unsigned long Casl2curi::aslHandInfo::s_coreIndex = 0;
unsigned long Casl2curi::aslHandInfo::s_customIndex = 0;

#ifdef _USE_LOCAL_LOOKUP_FUNCTION_ // Needed for VS 6.0 versions

bool l_getConstMapElement(const Str2Str& curMap, const std::string& key, std::string& ret);
bool l_getConstMapElement(const int2Str& curMap, long key, std::string& ret);
bool l_getConstMapElement(const Str2Int& curMap, const std::string& key, int& ret);

bool l_getConstMapElement(const Str2Str& curMap, const std::string& key, std::string& ret)
{
	sendToDebugStream("bool l_getConstMapElement(const Str2Str& curMap, const std::string& key, std::string& ret)", FUNCTION_TRACE);
	bool ok = true;

	Str2Str::const_iterator iter;
	if ((iter = curMap.find(key)) == curMap.end()) {
		ok = false; // did not find element.
	}
	else ret = iter->second;

	return ok;
}

bool l_getConstMapElement(const int2Str& curMap, long key, std::string& ret)
{
	sendToDebugStream("bool l_getConstMapElement(const int2Str& curMap, long key, std::string& ret)", FUNCTION_TRACE);
	bool ok = true;

	int2Str::const_iterator iter;
	if ((iter = curMap.find(key)) == curMap.end()) {
		ok = false; // did not find element.
	}
	else ret = iter->second;

	return ok;

}

bool l_getConstMapElement(const Str2Int& curMap, const std::string& key, int& ret)
{
	sendToDebugStream("bool l_getConstMapElement(const Str2Int& curMap, const std::string& key, int& ret)", FUNCTION_TRACE);
	bool ok = true;

	Str2Int::const_iterator iter;
	if ((iter = curMap.find(key)) == curMap.end()) {
		ok = false; // did not find element.
	}
	else ret = iter->second;

	return ok;

}

#define lookupConstMapElement l_getConstMapElement

#else

#define lookupConstMapElement getConstMapElement

#endif

// We seam to own these, but never create them, doh
__declspec(dllexport) Handler_actual	*our_handler = NULL;
__declspec(dllexport) void			*g_program = NULL;


void *Casl2curi::m_programPtr = NULL;

//Casl2curi *g_asl2curi = NULL;
//__declspec(dllexport) Casl2curi g_asl2curi;
__declspec(dllexport) Casl2curi *g_asl2curi = NULL;

// Casl2curi & getCtrl(void) { return g_asl2curi; }
Casl2curi & getCtrl(void) 
{
	try {
		if (NULL == g_asl2curi) {
			debugStreamActive(true, "c:\\vate_bridge_dump.log");
			g_asl2curi = new Casl2curi();
		}
	} catch (...) {}
	if (NULL == g_asl2curi) throw (0);
	sendToDebugStream("Casl2curi & getCtrl(void)", FUNCTION_TRACE);
	return *g_asl2curi;
}

isg::vate::production::CUserInterface &getProduction(void)
{
	sendToDebugStream("isg::vate::production::CUserInterface &getProduction(void)", FUNCTION_TRACE);
	return getCtrl().getVateProductionInterface();
}




bool startupAsl2Curi(bool isThread, HINSTANCE hInst)
{
	sendToDebugStream("bool startupAsl2Curi(bool isThread, HINSTANCE hInst)", FUNCTION_TRACE);
#if 0
	if(JAR_DEBUG_FLAG == 1) printf("startupAsl2Curi %d.\n",isThread);

	HANDLE m_simpleInitDLLMutex;
	if (!(m_simpleInitDLLMutex = CreateMutex(NULL, FALSE, "_CASL2CURI_SIMPLE_MUTEX_FOR_DLL_INIT_CHECKS")))
	{
		return false;
	}
	if (GetLastError() == ERROR_ALREADY_EXISTS) 
	{
		return false; // already running, dont need another instance of the program.
	}
	//	if (NULL == g_asl2curi) g_asl2curi = new Casl2curi;
	//	return ((NULL == g_asl2curi) ? false : true);


	if (isThread) return true;
#endif

	return true;
}

bool shutdownAsl2Curi(bool isThread, HINSTANCE hInst)
{
#if 0
	//	if (NULL == g_asl2curi) delete g_asl2curi;
	//	g_asl2curi = NULL;
	if(JAR_DEBUG_FLAG == 1) 
	{
		printf("shutdownAsl2Curi %d.\n",isThread);
	}
	if (isThread) return true;
#endif
	return true;
}

Casl2curi::Casl2curi() : Handler_virtual(NULL)
{
	sendToDebugStream("Casl2curi::Casl2curi() : Handler_virtual(NULL)", FUNCTION_TRACE);
	// Make the globals part of the class so everything can happen in one area.
	// our_handler = &(Casl2curi::m_actualHandler);

	m_currentCuriEquipment = "";
	Casl2curi::m_programPtr = g_program;

	if (m_allHandlers.size() > 0) {
		m_allHandlers.clear();
		aslHandInfo::resetStaticCounts();
	}
	if (m_coreHandlers.size() > 0) m_coreHandlers.clear();
	if (m_customHandlers.size() > 0) m_customHandlers.clear();
	if (m_shortAccessHandler.size() > 0) m_shortAccessHandler.clear();
	if (m_AccessHandler.size() > 0) m_AccessHandler.clear();

	m_indicesBuilt = false;
	m_p_aslUI = NULL;
	m_aslCB.resetAslPtr();
	std::string verS = m_vateVersionS = m_aslCB.VATE_Version();

	size_t loc = 0;

	while (std::string::npos != (loc = verS.find_first_of(".,;:", loc))) verS[loc] = ' ';

	std::istringstream l_is(verS);

	std::string rdBuf("");
	while (!l_is.eof()) {
		l_is >> rdBuf;
		if (std::string::npos != rdBuf.find_first_not_of("0123456789")) m_vateVersion.push_back(0); // for words like "internal"
		else {
			long val = 0;
			if (1 != sscanf(rdBuf.c_str(), "%ld", &val)) m_vateVersion.push_back(0); // buffer, even when unable to read correctly
			else m_vateVersion.push_back(val);
		}
	}

	m_watchdogWantsAbort = false;
	m_watchdogThreadHandle = NULL;
	m_watchdogThreadID = 0;
	m_watchDogActive = false;

	m_virtualHandlerInUse = false;

	m_doSingleShotEventCycle = false;
	m_singleShotEventComplete = false;

	m_manualMode = false;
	m_manCont = false;
	m_defaultToManual = "Manual";
	m_inLot = false;

	m_userLaser = NULL;
	m_userHooks = NULL;
	m_ruh = NULL;
	m_euh = NULL;
	m_localHooks = true;

	// Get the default values, this will need to be updated on each
	// equipment change as each robot may use different values.
	sscanf(get("SkipSoftBin").c_str(), "%ld", &m_SkipSoftBin);
	sscanf(get("SkipHardBin").c_str(), "%ld", &m_SkipHardBin);

	static unsigned long l_mutexCounter = 0;
	char buffer[2048];
	sprintf(buffer, "_CASL2CURI_WATCHDOG_TIMER_MUTEX_%ld_", l_mutexCounter);

	m_haveWatchdogMutex = ((m_watchDogMutex = CreateMutex(NULL, FALSE, buffer)) != NULL);

	buildEquipmentTable();

	setupUserHookSubsystem();

}

Casl2curi::~Casl2curi()
{
	sendToDebugStream("Casl2curi::~Casl2curi()", FUNCTION_TRACE);
	bool ok = true;
	if (NULL != m_userHooks) {
		try {
			if (m_localHooks) delete m_userHooks;
			else if (NULL != m_euh) ok = m_euh(m_userHooks);
		} catch (...) { ok = false; }
	}
	if (ok) m_userHooks = NULL;

	if (m_allHandlers.size() > 0) {
		m_allHandlers.clear();
		aslHandInfo::resetStaticCounts();
	}
	if (m_coreHandlers.size() > 0) m_coreHandlers.clear();
	if (m_customHandlers.size() > 0) m_customHandlers.clear();
	if (m_shortAccessHandler.size() > 0) m_shortAccessHandler.clear();
	if (m_AccessHandler.size() > 0) m_AccessHandler.clear();




	m_indicesBuilt = false;
	stopWatchdog(); // Just to be sure.

}


void Casl2curi::setupUserHookSubsystem(void)
{
	sendToDebugStream("void Casl2curi::setupUserHookSubsystem(void)", FUNCTION_TRACE);
	m_localHooks = true;
	const std::string& l_prodHookLib = isg_interface::get("Visual ATE Production Hooks:Library");

	if (l_prodHookLib.length() > 0) {
		// Just load without keeping track, in the future, we may want to keep track of this,
		// but really, it should only be loaded once.
		if (isg_interface::get("Visual ATE Production Hooks:Library:Loaded").compare("true") != 0) {
			HMODULE l_lib = NULL;
			if (NULL != (l_lib = LoadLibrary(l_prodHookLib.c_str()))) {
				m_ruh = (REGISTER_USER_HOOK_FUNC) GetProcAddress(l_lib, "register_user_hooks");
				bool l_libAttached = false;
				if (NULL != m_ruh) {  // Found registry function, so do lookups.
					m_userHooks = m_ruh(*this, getErrorStringReference(), getErrorCodeReference());
					if (NULL == m_userHooks) {
						getErrorStringReference() = "Failed to load " +  l_prodHookLib + ", Function register_user_hooks() did not return a valid hook class";
						errorCode(100); // Positives are warnings.
					}
					else {
						l_libAttached = true;
						m_euh = (CLEAR_USER_HOOK_FUNC) GetProcAddress(l_lib, "deregister_user_hooks");
						if (NULL == m_euh) {
							getErrorStringReference() = "Failed to load " +  l_prodHookLib + ", Function deregister_user_hooks(), this can cause memory leaks on exit/class destruction";
							errorCode(101); // Positives are warnings.
						}
					}
				}
				if (l_libAttached) {
					m_localHooks = false;
					isg_interface::set("Visual ATE Production Hooks:Library:Loaded", "true");
				}
				else {
					FreeLibrary(l_lib);
					isg_interface::set("Visual ATE Production Hooks:Library:Loaded", "false");
					// Need to replace version numbers here.
					m_userHooks = new isg::vate::production::CUserHooks(*this, "VATE Local Hooks", "1.0.0.1", 1);
					if (NULL != m_userHooks) m_localHooks = true;
					else throw (0); // This is bad, we use pass by reference, so if we cannot create there is a bad
					                // memory issue and stability is lost, therefore we throw.
				}
			}
		}
	}

	// The equipmentStatusChange() has already been called by accessing CURI, so we need to call the
	// laser checks if we have user hooks.
	if (!m_localHooks && (NULL != m_userHooks)) {
		// We may have just loaded some hooks, however, this event could have been missed.
		// This check will go away when user hooks are added to CURI directly.
		if (m_currentCuriEquipment.length() > 0) {
			cmos_PrecisionTimer l_timer;
			try {
				m_userHooks->equipmentStatusChange(m_currentCuriEquipment, true, isMappingEquipment(), l_timer.getStartTime(), l_timer.getRunTime());
			} catch (...) {}
			checkUserLaserSettings();
		}
	}

}


bool Casl2curi::checkUserLaserSettings(void)
{
	sendToDebugStream("bool Casl2curi::checkUserLaserSettings(void)", FUNCTION_TRACE);
	if (NULL == m_userHooks) return false;

	if (_STRNICMP_("TRUE", isg_interface::get("Visual ATE Production Hooks:Laser Allowed").c_str()) != 0) return false;

	if (m_currentCuriEquipment.length() < 1) { // Unloading the equipment
		if (NULL != m_userLaser) {
			try { m_userHooks->clearLaser(m_userLaser); } catch (...) {} // Always when going to user code.
			m_userLaser = NULL;
		}
	}
	else { // New equipment, lets see if it has a laser, and if so, try loading the laser class from the user hooks.
		std::string& l_str = m_currentCuriEquipment + std::string(":Laser Reference");
		const std::string& l_lRef = isg_interface::get(l_str);
		if (l_lRef.length() > 0) {
			std::string l_curiRef = m_currentCuriEquipment + std::string(":") + l_lRef;
			try { m_userLaser = m_userHooks->getLaser((*this), m_currentCuriEquipment, isg_interface::get("Driver ID"), l_curiRef); } catch (...) { m_userLaser = NULL; } // Always when going to user code.
		}
	}

	return (NULL != m_userLaser);
}

bool Casl2curi::buildEquipmentTable(void)
{
	sendToDebugStream("bool Casl2curi::buildEquipmentTable(void)", FUNCTION_TRACE);
	if(m_indicesBuilt) return true;

	try {
		if (m_allHandlers.size() > 0) {
			m_allHandlers.clear();
			aslHandInfo::resetStaticCounts();
		}
		if (m_coreHandlers.size() > 0) m_coreHandlers.clear();
		if (m_customHandlers.size() > 0) m_customHandlers.clear();
		if (m_shortAccessHandler.size() > 0) m_shortAccessHandler.clear();
		if (m_AccessHandler.size() > 0) m_AccessHandler.clear();


		aslHandInfo *hRef = NULL;

		m_allHandlers.push_back(aslHandInfo(true, "Manual", (MAX_HANDLER_NAME_LEN-1), *this));
		m_allHandlers.push_back(aslHandInfo(true, "Manual Cont.", (MAX_HANDLER_NAME_LEN-1), *this));

		const strArray& l_eList = getSarray("EquipmentList");

		std::map <std::string, bool> l_shortNameLookup;
		std::map <std::string, bool>::iterator l_findInLookup;

		for (size_t equipIndex = 0; equipIndex < l_eList.size(); equipIndex++) {
			if (_strIcmp_("Manual", l_eList[equipIndex].c_str()) == 0) continue;
			else if (_strIcmp_("Manual Cont.", l_eList[equipIndex].c_str()) == 0) continue;
			else {
				std::string l_sn = l_eList[equipIndex].substr(0, MAX_HANDLER_NAME_LEN);
				l_findInLookup = l_shortNameLookup.find(l_sn);
				if (l_shortNameLookup.end() == l_findInLookup) {
					l_shortNameLookup[l_sn] = true;
					m_allHandlers.push_back(aslHandInfo(true, l_eList[equipIndex], (MAX_HANDLER_NAME_LEN-1), *this));
				}
			}
		}

		// Must have the vector fully populated before grabbing the pointers in case the vector logic
		// changed/copied memory locs during push_back()
		for (size_t idx = 0; idx < m_allHandlers.size(); idx++) {
			if (m_allHandlers[idx].isValid()) {
				if (m_allHandlers[idx].isCore()) m_coreHandlers[m_allHandlers[idx].index()] = m_allHandlers[idx].getPtr();
				else m_customHandlers[m_allHandlers[idx].index()] = m_allHandlers[idx].getPtr();
				m_AccessHandler[m_allHandlers[idx].handlerName()] = m_allHandlers[idx].getPtr();
				m_shortAccessHandler[m_allHandlers[idx].handlerName(true)] = m_allHandlers[idx].getPtr();
			}
		}

		m_indicesBuilt = true;
	} catch (...) {}


	// Set the mapmem area now

	try {
#ifdef _HANDLER_PRE_50_HEADER_SWITCH_
		if (g_hardware_present && g_hw_memory_mapped) {
			char buffer[512];
			unsigned int bAddr = ((unsigned int) pVirtMemAddr) + 0x0328;
			sprintf(buffer, "0x%X", bAddr);
			set("TTL MAPMEM AREA", std::string(buffer));
			set("TTL ASL PCI CARD", std::string("false"));

		}
#else
		if (g_pHandlerArea) {
			char buffer[512];
			unsigned int bAddr = (unsigned int) g_pHandlerArea + 2;
			sprintf(buffer, "0x%X", bAddr);
			set("TTL MAPMEM AREA", std::string(buffer));
			set("TTL ASL PCI CARD", std::string("true"));

		}
		else if (!g_isPCICard) {
			char buffer[512];
			unsigned int bAddr = (unsigned int) g_pTestHead + 0x0328;
			sprintf(buffer, "0x%X", bAddr);
			set("TTL MAPMEM AREA", std::string(buffer));
			set("TTL ASL PCI CARD", std::string("false"));

		}
#endif

	} catch (...) {}


	return m_indicesBuilt;
}


Handler_virtual *Casl2curi::getVirtualHandler(void *p_aslUI, const std::string& handlerName)
{
	sendToDebugStream("Handler_virtual *Casl2curi::getVirtualHandler(void *p_aslUI, const std::string& handlerName)", FUNCTION_TRACE);
	m_p_aslUI = p_aslUI;

	if (m_virtualHandlerInUse) {
		if (handlerName.length() < 1) {
			// check if we are set as "Manual" or "Manual Cont.", if so, just let it slide.
			if (_STRNICMP_("Manual", hdlr_info.GetHandlerName()) != 0) {
				// Not a manual handler, so switch over to the manual handler.
				if (getSitesTesting().size() > 0) invoke("EndActiveTests", false);
				invoke("End Lot", false);
				initial_setup(NULL);
				m_virtualHandlerInUse = false;
			}
		}
		else if(handlerName.compare(hdlr_info.GetHandlerName()) != 0) { // Check if the same handler, if so do not load new handler.
			if (getSitesTesting().size() > 0) invoke("EndActiveTests", false);
			invoke("End Lot", false);
			initial_setup(NULL);
			m_virtualHandlerInUse = false;
		}
	}

	// Check if in use again, this time we will select a handler
	if (!m_virtualHandlerInUse) {

		if (handlerName.length() < 1) { // No name given, reset if inLot
			m_manualMode = true;
			m_manCont = false;
			hdlr_cat_index = setHandler("Manual");
			if (hdlr_cat_index < 0) hdlr_cat_index = 0; // No error checking here.
			hdlr_type = getHandlerType("Manual");
			hdlr_category = getHandlerCategory("Manual");
			hdlr_info.SetHandlerName("Manual");
			hdlr_info.SetWafer(FALSE);
			update_site_info(128);
			active_sites[0] = TRUE;
		}
		else {
			m_manualMode = false;
			m_manCont = false;

			if (_STRNICMP_("Manual", handlerName.c_str()) == 0) m_manualMode = true;
			if (_strIcmp_("Manual Cont.", handlerName.c_str()) == 0) m_manCont = true;
			hdlr_cat_index = setHandler(handlerName);
			if (hdlr_cat_index < 0) hdlr_cat_index = 0; // No error checking here.
			hdlr_type = getHandlerType(handlerName);
			hdlr_category = getHandlerCategory(handlerName);
			hdlr_info.SetHandlerName((char *) handlerName.c_str());
			if (m_manualMode) {
				hdlr_info.SetWafer(FALSE);
				update_site_info(128);
				active_sites[0] = TRUE;
			}
			else {
				update_site_info(getEquipmentSitesSupported());
				hdlr_info.SetWafer((isMappingEquipment() ? TRUE : FALSE));
			}
			// Set the engineering/production codes.
			m_aslCB.setupBaseParameters();

		} // otherwise, just return the pointer without any updating.

		first_test = FALSE; // This is set by test.exe when the user called an end lot.
		start_of_run = TRUE;
		m_virtualHandlerInUse = true;
	}

	return (Handler_virtual *) this;
}

bool Casl2curi::disableVirtualHandler(void) 
{
	sendToDebugStream("bool Casl2curi::disableVirtualHandler(void)", FUNCTION_TRACE);
	m_virtualHandlerInUse = false;
	if (!m_manualMode) {
		//ERT 131840 cleanup "eol" in CURI when End of Lot event appear on Program closing
		// invoke("End Lot", false);
		// invoke("setEquipment", std::string(""));
		invoke("quit"); // Seams cleaner internally in CURI.
	}
	initial_setup(NULL); // Clear out all settings for next run.

	return m_virtualHandlerInUse;
}

long Casl2curi::setHandler(const std::string& whichHandler)
{
	sendToDebugStream("long Casl2curi::setHandler(const std::string& whichHandler)", FUNCTION_TRACE);

	str2AslHandInfo::iterator l_findHandInfo = m_shortAccessHandler.find(whichHandler);
	if (l_findHandInfo == m_shortAccessHandler.end()) return -1;

	if (!m_manualMode) invoke("setEquipment", l_findHandInfo->second->handlerName());

	return l_findHandInfo->second->index();
} // Return the cat index of the handler.

bool Casl2curi::index2Name(long category, long index, char *handler_name, long sizeHandlerName)
{
	sendToDebugStream("bool Casl2curi::index2Name(long category, long index, char *handler_name, long sizeHandlerName)", FUNCTION_TRACE);
	bool ok = false;

	if (!handler_name) return false;

	ulong2AslHandInfo::iterator l_findHandInfo;

	if (CORE_HANDLER == category) {
		l_findHandInfo = m_coreHandlers.find(index);
		if (l_findHandInfo != m_coreHandlers.end()) ok = true;
	}
	else if (CUSTOM_HANDLER == category) {
		l_findHandInfo = m_customHandlers.find(index);
		if (l_findHandInfo != m_customHandlers.end()) ok = true;
	}

	if (ok) {
		memset(handler_name, 0, sizeHandlerName);
		try {
			strcpy(handler_name, l_findHandInfo->second->handlerName(true).c_str()); // Using the short name here.
		} catch (...) { ok = false; }
	}
	return ok;
}

const std::string& Casl2curi::index2Name(long category, long index)
{
	sendToDebugStream("const std::string& Casl2curi::index2Name(long category, long index)", FUNCTION_TRACE);
	
	ulong2AslHandInfo::iterator l_findHandInfo;

	if (CORE_HANDLER == category) {
		l_findHandInfo = m_coreHandlers.find(index);
		if (l_findHandInfo != m_coreHandlers.end()) return l_findHandInfo->second->handlerName();
	}
	else if (CUSTOM_HANDLER == category) {
		l_findHandInfo = m_customHandlers.find(index);
		if (l_findHandInfo != m_customHandlers.end()) return l_findHandInfo->second->handlerName();
	}

	m_manualMode = true; // force for next round

	return m_defaultToManual;
}

char Casl2curi::getHandlerType(const std::string& whichHandler)
{
	sendToDebugStream("char Casl2curi::getHandlerType(const std::string& whichHandler)", FUNCTION_TRACE);

	long retChar = 0;
	str2AslHandInfo::iterator findHandler = m_shortAccessHandler.find(whichHandler);

	if (findHandler != m_shortAccessHandler.end()) retChar = findHandler->second->type();

	if (retChar > 253) retChar = 254;
	return (char) (retChar & 0x0FF); 
}

long Casl2curi::getHandlerCategory(const std::string& whichHandler)
{
	sendToDebugStream("long Casl2curi::getHandlerCategory(const std::string& whichHandler)", FUNCTION_TRACE);

	str2AslHandInfo::iterator findHandler = m_shortAccessHandler.find(whichHandler);

	long handCat = NO_HANDLER_CATEGORY_ASSIGNED;

	if (findHandler != m_shortAccessHandler.end()) {
		if (findHandler->second->isValid()) {
			if (findHandler->second->isCore()) handCat = CORE_HANDLER;
			else handCat = CUSTOM_HANDLER;
		}
	}
	return handCat;
}

long Casl2curi::getHandlerCatIndex(const std::string& whichHandler)
{
	sendToDebugStream("long Casl2curi::getHandlerCatIndex(long category, const std::string& handler_name)", FUNCTION_TRACE);

	str2AslHandInfo::iterator findHandler = m_shortAccessHandler.find(whichHandler);

	long l_idx = -1;

	if (findHandler != m_shortAccessHandler.end()) {
		if (findHandler->second->isValid()) {
			l_idx = findHandler->second->index();
		}
	}

	return l_idx;
}

bool Casl2curi::equipmentStatusChange(const std::string &equipmentID, bool loadStatus, bool mappingEquipment, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	sendToDebugStream("bool Casl2curi::equipmentStatusChange(const std::string &equipmentID, bool loadStatus, bool mappingEquipment, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)", FUNCTION_TRACE);
	bool ok = true;


	if (loadStatus) {
		m_currentCuriEquipment = equipmentID;
		sscanf(get("SkipSoftBin").c_str(), "%ld", &m_SkipSoftBin);
		sscanf(get("SkipHardBin").c_str(), "%ld", &m_SkipHardBin);
	}
	else m_currentCuriEquipment = ""; // m_currentCuriEquipment.clear();

	try {
		if (NULL != m_userHooks) {
			ok = m_userHooks->equipmentStatusChange(equipmentID, loadStatus, mappingEquipment, startTime, runTime);
			// Check the master setting, currently we force the user to set this in the config file manually as
			// the laser functions are not tested, rather just provided as is.
			checkUserLaserSettings(); // Returns true when laser is active, false when inactive, so do not pass back to CURI.
		}
	} catch (...) { ok = false; }

	return ok;
}

bool Casl2curi::lotStart(std::string &lotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	sendToDebugStream("bool Casl2curi::lotStart(std::string &lotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)", FUNCTION_TRACE);
	if (first_test) return true; // Take no action if this is a reset
	eol = FALSE;

	// Get the ID set in the Operator Interface and pass to CURI.
#ifndef _IGNORE_SUPPRESS_LOT_ID_BOX_SWITCH_
	if (_STRNICMP_("TRUE", get("Equipment Sets Lot ID").c_str()) != 0  ||  !SuppressLotIDBox)
#else
	if (_STRNICMP_("TRUE", get("Equipment Sets Lot ID").c_str()) != 0)
#endif
		lotID = m_aslCB.LotID();

	if(!isMappingEquipment())
	{
		if (get("Current Equipment:Handler ID").length() > 0)
			m_aslCB.stdf().sdr().hand_id(get("Current Equipment:Handler ID"));
	}

	// Now call the user hook version as we have completed VATE housekeeping
	bool ok = true;

	try {
		if (NULL != m_userHooks) ok = m_userHooks->lotStart(lotID, startTime, runTime);
	} catch (...) {}

	// We finally set the lot ID after the user had a chance to modify it.
#ifndef _IGNORE_SUPPRESS_LOT_ID_BOX_SWITCH_
	m_aslCB.SetSuppressLotIDBox(SuppressLotIDBox ? true : false);
#endif
	m_aslCB.setupLot(lotID);
	m_inLot = true;
	wafer_no_passed = 0;

	return ok;
}

bool Casl2curi::subLotStart(std::string &subLotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	sendToDebugStream("bool Casl2curi::subLotStart(std::string &subLotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)", FUNCTION_TRACE);
	// Now call the user hook version as we have completed VATE housekeeping
	bool ok = true;

	try {
		if (NULL != m_userHooks) ok = m_userHooks->subLotStart(subLotID, startTime, runTime);
	} catch (...) {}

	return ok;
}

bool Casl2curi::mapStart(std::string &mapID, long &mapNumber, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	sendToDebugStream("bool Casl2curi::mapStart(std::string &mapID, long &mapNumber, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)", FUNCTION_TRACE);
	if (first_test) return true; // Take no action if this is a reset

	bool l_intProber = false;
#ifndef _IGNORE_SUPPRESS_LOT_ID_BOX_SWITCH_
	if((_STRNICMP_("true", get("Equipment Sets Map ID").c_str()) == 0) && SuppressLotIDBox)
#else
	if((_STRNICMP_("true", get("Equipment Sets Map ID").c_str()) == 0))
#endif
		l_intProber = true;

	eow = FALSE;
	step_to_next_die = TRUE;

	if (!l_intProber)
	{
		mapID = m_aslCB.WaferId();
		// Get the number for the ID, w<nnn>
		long num = 0;
		if (1 == sscanf(mapID.c_str(), "w%d", &num)) mapNumber = num;
		else mapNumber = wafer_no_passed + 1;
	}
	wafer_no = (short) mapNumber;

	std::string l_units(""), l_mapOrientation("");
	double l_mapSize = 0.0, l_dieHeight = 0.0, l_dieWidth = 0.0;
	long l_centerX = 0, l_centerY = 0;
	bool l_upPos = true, l_rightPos = true;

	if (getMapInfo(l_units, l_mapSize, l_dieHeight, l_dieWidth, l_mapOrientation, l_centerX, l_centerY, l_upPos, l_rightPos)) {
		unsigned char l_wf_units = 0x0;
		if      (l_units.compare("Inches") == 0) l_wf_units = 0x01;
		else if (l_units.compare("Centimeters") == 0) l_wf_units = 0x02;
		else if (l_units.compare("Millimeters") == 0) l_wf_units = 0x03;
		else if (l_units.compare("Mils") == 0) l_wf_units = 0x04;
		m_aslCB.stdf().wcr().wf_units(l_wf_units);

		char l_wf_flat = ' ';

		if      (l_mapOrientation.compare("Up") == 0) l_wf_flat = 'U';
		else if (l_mapOrientation.compare("Down") == 0) l_wf_flat = 'D';
		else if (l_mapOrientation.compare("Left") == 0) l_wf_flat = 'L';
		else if (l_mapOrientation.compare("Right") == 0) l_wf_flat = 'R';

		m_aslCB.stdf().wcr().wf_flat(l_wf_flat);

		m_aslCB.stdf().wcr().wafr_siz((float) l_mapSize);
		m_aslCB.stdf().wcr().die_ht((float) l_dieHeight);
		m_aslCB.stdf().wcr().die_wid((float) l_dieWidth);

		// getMapInfo is not returning these values, even when they are collected,
		// take directly from runtime value if set.
		if (get("Current Equipment:xCenter").length() > 0) {
			sscanf(get("Current Equipment:xCenter").c_str(), "%ld", &l_centerX);
		}
		if (get("Current Equipment:yCenter").length() > 0) {
			sscanf(get("Current Equipment:yCenter").c_str(), "%ld", &l_centerY);
		}

		m_aslCB.stdf().wcr().center_x((short) l_centerX);
		m_aslCB.stdf().wcr().center_y((short) l_centerY);
		m_aslCB.stdf().wcr().wf_pos_x(l_rightPos ? 'R' : 'L');
		m_aslCB.stdf().wcr().wf_pos_y(l_upPos ? 'U' : 'D');
	}

	if (get("Current Equipment:Handler ID").length() > 0)
		m_aslCB.stdf().sdr().hand_id(get("Current Equipment:Handler ID"));

	// Now call the user hook version as we have completed VATE housekeeping
	bool ok = true;

	try {
		if (NULL != m_userHooks) ok = m_userHooks->mapStart(mapID, mapNumber, startTime, runTime);
	} catch (...) {}

	// We finally set the map ID after the user had a chance to modify it.

	bool l_useMapID = false;

	//ERT 138475 get correct value of Suppress Map Number parameter to suppress adding _w001 to wafer ID
	std::string curEquip = get("Current Equipment");
	bool l_suppressMapNumber = (_STRNICMP_("true", get(curEquip + std::string(":Suppress Map Number")).c_str()) == 0);

	if (l_intProber)
		l_useMapID = (_STRNICMP_("true", get("Use Map ID as Lot ID").c_str()) == 0);

	m_aslCB.setupMap(mapID, mapNumber, get("Map ID String Format"), l_intProber, l_useMapID, l_suppressMapNumber);

	return ok;
}

bool Casl2curi::mapEnd(const std::string &mapID, const long mapNumber, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
	sendToDebugStream("bool Casl2curi::mapEnd(const std::string &mapID, const long mapNumber, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)", FUNCTION_TRACE);
	if (first_test) return true; // Take no action if this is a reset
	eow = TRUE;
	wafer_no_passed++;

	step_to_next_die = FALSE;
	m_aslCB.stdf().wrr().wafer_id(mapID);

	// Now call the user hook version as we have completed VATE housekeeping, user cannot modify any data at this point

	bool ok = true;

	try {
		if (NULL != m_userHooks) ok = m_userHooks->mapEnd(mapID, mapNumber, endTime, runTime);
	} catch (...) {}

	return ok;
}

bool Casl2curi::subLotEnd(const std::string &subLotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
	sendToDebugStream("bool Casl2curi::subLotEnd(const std::string &subLotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)", FUNCTION_TRACE);
	bool ok = true;

	try {
		if (NULL != m_userHooks) ok = m_userHooks->subLotEnd(subLotID, endTime, runTime);
	} catch (...) {}

	return ok;
}

bool Casl2curi::lotEnd(const std::string &lotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
	sendToDebugStream("bool Casl2curi::lotEnd(const std::string &lotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)", FUNCTION_TRACE);
	m_inLot = false;
	if (!first_test) { //  return true; // { first_test = FALSE; return true; } // Take no action if this is a reset
		eol = TRUE;
		step_to_next_die = FALSE;
		start_of_run = TRUE;
	}
	else
		first_test = FALSE;

	// Now call the user hook version as we have completed VATE housekeeping, user cannot modify any data at this point

	bool ok = true;

	try {
		if (NULL != m_userHooks) ok = m_userHooks->lotEnd(lotID, endTime, runTime);
	} catch (...) {}

	return ok;
}

bool Casl2curi::deviceStart(long site, long &deviceNumber, bool isMap, const mapInfo &currentMapInfo, bool &isRetest, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	sendToDebugStream("bool Casl2curi::deviceStart(long site, long &deviceNumber, bool isMap, const mapInfo &currentMapInfo, bool &isRetest, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)", FUNCTION_TRACE);
	bool ok = true;

#if 1 // Turning on per SPR 134391
	try {
		if (NULL != m_userHooks) ok = m_userHooks->deviceStart(site, deviceNumber, isMap, currentMapInfo, isRetest, startTime, runTime);
	} catch (...) {}
#endif

	return ok;
}

bool Casl2curi::deviceEnd(long deviceNumber, binInfo &currentBinInfo, bool isMap, const mapInfo &currentMapInfo, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
	sendToDebugStream("bool Casl2curi::deviceEnd(long deviceNumber, binInfo &currentBinInfo, bool isMap, const mapInfo &currentMapInfo, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)", FUNCTION_TRACE);
	bool ok = true;

#if 1 // Turning on per SPR 134391
	try {
		if (NULL != m_userHooks) ok = m_userHooks->deviceEnd(deviceNumber, currentBinInfo, isMap, currentMapInfo, endTime, runTime);
	} catch (...) {}
#endif

	return ok;
}

bool Casl2curi::modifySitesReady(const std::vector<long> &siteReadyList, std::vector<bool> &testDut, std::vector<bool> &binDut)
{
	sendToDebugStream("bool Casl2curi::modifySitesReady(const std::vector<long> &siteReadyList, std::vector<bool> &testDut, std::vector<bool> &binDut)", FUNCTION_TRACE);
	bool ok = true;

#if 1 // Turning on per SPR 134391
	try {
		if (NULL != m_userHooks) ok = m_userHooks->modifySitesReady(siteReadyList, testDut, binDut);
	} catch (...) {}
#endif

	return ok;
}

bool Casl2curi::syncGroupStart(const std::vector<long> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime)
{
	bool ok = true;

#if 1 // Turning on per SPR 134391
	try {
		if (NULL != m_userHooks) ok = m_userHooks->syncGroupStart(syncSites, markTime, runTime);
	} catch (...) {}
#endif

	return ok;
}

bool Casl2curi::syncGroupEnd(const std::vector<long> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime)
{
	bool ok = true;

#if 1 // Turning on per SPR 134391
	try {
		if (NULL != m_userHooks) ok = m_userHooks->syncGroupEnd(syncSites, markTime, runTime);
	} catch (...) {}
#endif

	return ok;
}

bool Casl2curi::onAlarm(bool system_alarm, bool critical_alarm, const std::string alarmFrom, const std::string& alarmStr, long alarmID, std::string& alarmReply, const _TIMEVAL_ &alarmTime)
{
	sendToDebugStream("bool Casl2curi::onAlarm(bool system_alarm, bool critical_alarm, const std::string alarmFrom, const std::string& alarmStr, long alarmID, std::string& alarmReply, const _TIMEVAL_ &alarmTime)", FUNCTION_TRACE);
	bool ok = true;

	try {
		if (NULL != m_userHooks) ok = m_userHooks->onAlarm(system_alarm, critical_alarm, alarmFrom, alarmStr, alarmID, alarmReply, alarmTime);
	} catch (...) {}

	return ok;
}

bool Casl2curi::clearAlarm(const std::string& alarmReference)
{
	sendToDebugStream("bool Casl2curi::clearAlarm(const std::string& alarmReference)", FUNCTION_TRACE);
	bool ok = true;

	try {
		if (NULL != m_userHooks) ok = m_userHooks->clearAlarm(alarmReference);
	} catch (...) {}

	return ok;
}

bool Casl2curi::datalogUpdate(const long site, const std::string &token, const std::string &value, bool newToken)
{
	sendToDebugStream("bool Casl2curi::datalogUpdate(const long site, const std::string &token, const std::string &value, bool newToken)", FUNCTION_TRACE);
	bool ok = true;

	try {
		if (NULL != m_userHooks) ok = m_userHooks->datalogUpdate(site, token, value, newToken);
	} catch (...) {}

	return ok;
}

bool Casl2curi::onRobotCondition(const std::string& condition)
{
	sendToDebugStream("bool Casl2curi::onRobotCondition(const std::string& condition)", FUNCTION_TRACE);
	bool ok = true;

	try {
		if (NULL != m_userHooks) ok = m_userHooks->onRobotCondition(condition);
	} catch (...) {}

	return ok;
}

// =========================================================================================

isg::vate::production::CRobotInterface& Casl2curi::robot(void)
{
	sendToDebugStream("isg::vate::production::CRobotInterface& Casl2curi::robot(void)", FUNCTION_TRACE);
	return (*this);
}

isg::vate::production::CProductionStdf& Casl2curi::stdf(void)
{
	sendToDebugStream("isg::vate::production::CProductionStdf& Casl2curi::stdf(void)", FUNCTION_TRACE);
	return getAslCB().stdf();
}


bool Casl2curi::process_user_message(char headerChar, const std::string& headerInfo, const std::string& message, bool showDialog, std::ostream& os, bool haltProduction)
{
	sendToDebugStream("bool Casl2curi::process_user_message(char headerChar, const std::string& headerInfo, const std::string& message, bool showDialog, std::ostream& os, bool haltProduction)", FUNCTION_TRACE);
#ifndef display_error
__declspec(dllimport) void display_error(char *error_str);
#endif
	if (message.length() < 1) return false; // No error to display.

	bool ok = true;

	char l_header[80];
	std::string verInfo = stdf().mir().exec_ver();

	memset(l_header, headerChar, sizeof(l_header));
	l_header[70] = '\0';

	// Send the data out to the output stream first.

	try {
		if (strlen(l_header) > 0) os << l_header << std::endl;
		os << message << " " << verInfo << std::endl;
		if (headerInfo.length() > 0) os << headerInfo << std::endl;
	} catch (...) {}


	if (haltProduction) {
	// We copy the error string just to have it in the class;
		errorStr(message);
		errorCode(-1000); // User defined error, clean this up later.
	}


	// Check if a dialog box is also requested.
	if (showDialog) {
		// display_error needs (char *), as I am not sure if this function tries to
		// modify the string, we do a safty copy.
		char *ptr = new char [message.length() +1];
		if (NULL != ptr) {

			memcpy(ptr, message.c_str(), message.length());
			ptr[message.length()] = '\0';
			display_error(ptr);


			delete [] ptr;
		}
		else ok = false;
	}

	if (haltProduction) ok = isg_interface::invoke("Alarm On", false);

	return ok;
}

isg::platform_interface::production::CLaser& Casl2curi::laser(void)
{
	sendToDebugStream("isg::platform_interface::production::CLaser& Casl2curi::laser(void)", FUNCTION_TRACE);
	return (*this);
}



// =========================================================================================


// Handler_virtual part of class

// --------------------------------------------------------
//
// Handler_virtual
#ifdef REVIEW_UPH_TIME
#include <iostream>
cmos_PrecisionTimer g_timeMe;
#endif


short Casl2curi::wait_sot (char query_new_wafer)
{
	sendToDebugStream("short Casl2curi::wait_sot (char query_new_wafer)", FUNCTION_TRACE);

#ifndef _HANDLER_PRE_50_HEADER_SWITCH_
	m_op_override = NO_OVERRIDE;
#else
	Operator_override m_op_override = NO_OVERRIDE;
#endif


	if (m_manualMode) return TRUE;

	if (first_test) { // If in a lot, then the user called end lot/new lot in the
		// Operator interface without handler.dll knowing
		// handle that condtion first.
		if (m_inLot) {
			if (getSitesTesting().size() > 0) invoke("EndActiveTests", false);
			invoke("End Lot", false); // tiggers user eol funcs if needed.
			// first test can be set if VATE ended a lot without telling CURI, in this case
			// start_of_run will be 0, this happens when the cancel button is pressed on a short lot.

			if (!start_of_run) invoke("start"); // restart short lots.
			// Clear the buffer
		}
		first_test = FALSE;
	}

	bool isTesting = false;
	if (getSitesTesting().size() > 0) isTesting = true;

	if(JAR_DEBUG_FLAG == 1) printf("wait_sot  %c.\n",query_new_wafer);
	if (start_of_run) {
		invoke("start");
		start_of_run = FALSE;
		//      AutoLoading = TRUE;
	}

#if 0 // wait_sot is only called once on single running man, not sure why this code is needed.... review further...
	if (m_singleShotEventComplete) {
		m_singleShotEventComplete = false;
		return true;
	}

	if (!m_doSingleShotEventCycle && m_aslCB.RunningSingleShot()) {
		m_doSingleShotEventCycle = true;
	}
#endif

	bool abortTesting = false;

	startWatchdog((double) ui_force_sot_timeout);
	while (!abortTesting && (eol == FALSE) && (eow == FALSE) && !isTesting) {
		const i2iMap& sa = getSitesReady();
		if (sa.size() > 0) {
#ifdef REVIEW_UPH_TIME
			g_timeMe.mark();
			std::cout << "S2S: " << g_timeMe.getTimeStr(true) << std::endl;
#endif
			testingSites(sa); // Need to fix active_sites_ui logic later.
			i2iMap::const_iterator sa_iter;
			for (sa_iter = sa.begin(); sa_iter != sa.end(); sa_iter++) {
				try {
					active_sites[sa_iter->second] = TRUE;
					bool l_retest = false;
					getRetestFlag(l_retest, sa_iter->second);
					retest_active[sa_iter->second] = l_retest;
					isTesting = true;
				} catch (...) {}
			}

			if (isMappingEquipment()) {
				long l_x, l_y, l_z;
				isg_interface::getMapCoOrdinates(0, l_x, l_y, l_z); // This is to get site zero, which may not be active
				// We use this site for the single x_pos, y_pos variables.
				x_pos = (short) l_x;
				y_pos = (short) l_y;
				const mapInfoArray& theMapArray = isg_interface::getMapCoOrdinates(sa);
				size_t mIdx;
				for (mIdx = 0; mIdx < theMapArray.size(); mIdx++) {
					mapInfo curMap;
					try {
						if (getVecElement(theMapArray, mIdx, curMap)) {
							x_coord[curMap.siteNumber] = (short) curMap.x;
							y_coord[curMap.siteNumber] = (short) curMap.y;
						}
					} catch (...) {}
				}
			}
		}
		else if (m_watchdogWantsAbort) {
			bool l_forceSot = false;
			unsigned char l_checkSites[1024];
			memset(l_checkSites, 0, sizeof(l_checkSites));
			//			abortTesting = !m_aslCB.ContinueTesting(l_forceSot, ui_force_sot_timeout, active_sites, hdlr_info.GetNumSites());
			abortTesting = !m_aslCB.ContinueTesting(l_forceSot, ui_force_sot_timeout, l_checkSites, hdlr_info.GetNumSites(), ui_force_sot_display_up, m_op_override);
				if (!abortTesting) {
				if (l_forceSot) {
					std::ostringstream l_os;
					l_os.clear();
					l_os << "Sites: ";
					for (size_t idx = 0; idx < (size_t)hdlr_info.GetNumSites(); idx++) {
						//						if (TRUE == active_sites[idx]) 
						if (TRUE == l_checkSites[idx]) 
						{
							l_os << idx << " ";
						}
					}
					invoke("DO FORCE SOT", l_os.str(), false);
				}
			}
		}
		if (!isTesting) Sleep(1);
	}
	stopWatchdog();

	return ((abortTesting || (TRUE == eol)) ? FALSE : TRUE);
}


short Casl2curi::bin_device (unsigned short bin_num)
{
	sendToDebugStream("short Casl2curi::bin_device (unsigned short bin_num)", FUNCTION_TRACE);
	if (m_manualMode) return TRUE;

	if (!active_sites[this_site]) {
		//ERT 131837 SKIP disable sites to avoid VATE's hang.
		setEndTest((long)this_site, TEST_SKIP, m_SkipSoftBin, m_SkipHardBin);
		return TRUE;
	}

// 	first_test = FALSE;

	active_sites[this_site] = FALSE;
	long l_hBin = 100;
	if (bin_num-1 < MAX_SW_BINS) l_hBin = (long) contents.translation[(bin_num-1)]; // Hard bin array is zero based, soft "bin_num" is 1 based.


	char sBinID[256];
	sprintf(sBinID, "BIN%02d", bin_num); // This is a kludge, should read the value from the bin table.

	char hBinID[256];
	sprintf(hBinID, "CAT%02d", l_hBin);
	endTestStatus eTest = ((bin_num < 5) ? TEST_PASS : TEST_FAIL);

	setEndTest((long)this_site, eTest, bin_num, l_hBin, ((TRUE == retest_active[this_site]) ? true : false), sBinID, hBinID);
	return TRUE;
}


short Casl2curi::stop(void)
{
	sendToDebugStream("short Casl2curi::stop(void)", FUNCTION_TRACE);
	return (getCtrl().invoke("suspend") ? TRUE : FALSE);
}

short Casl2curi::start(void)
{
	sendToDebugStream("short Casl2curi::start(void)", FUNCTION_TRACE);
	return (getCtrl().invoke("start") ? TRUE : FALSE);
}

void Casl2curi::watchdogThread(void *pasl2Curi)
{
	sendToDebugStream("void Casl2curi::watchdogThread(void *pasl2Curi)", FUNCTION_TRACE);
	Casl2curi *pc = (Casl2curi *) pasl2Curi;

	pc->monitorWatchdogForTimeout();
}

bool Casl2curi::monitorWatchdogForTimeout(void)
{
	sendToDebugStream("bool Casl2curi::monitorWatchdogForTimeout(void)", FUNCTION_TRACE);

	long time_in_ms = ui_force_sot_timeout * 1000;

	DWORD accessStatus = WaitForSingleObject(m_watchDogMutex, time_in_ms);

	if (accessStatus == WAIT_TIMEOUT) m_watchdogWantsAbort = true;
	else ReleaseMutex(m_watchDogMutex);

	return m_watchdogWantsAbort;
}

bool Casl2curi::startWatchdog(double timeout)
{
	sendToDebugStream("bool Casl2curi::startWatchdog(double timeout)", FUNCTION_TRACE);

	m_aslCB.clearForceSotFlag();

	m_watchdogWantsAbort = false;

	if (!m_haveWatchdogMutex) return false; // Can't do a watchdog timeout without the mutex.

	WaitForSingleObject(m_watchDogMutex, INFINITE);
	m_watchDogActive = true;

	m_watchdogThreadHandle = (HANDLE)_beginthread(Casl2curi::watchdogThread, 0, (void *)this);

	return ((m_watchdogThreadHandle != (HANDLE) -1L ) ? true : false);
}

bool Casl2curi::stopWatchdog(void)
{
	sendToDebugStream("bool Casl2curi::stopWatchdog(void)", FUNCTION_TRACE);
	if (NULL == m_watchdogThreadHandle) return true; // Already stopped.

	if (m_watchDogActive) {
		m_watchDogActive = false;
		ReleaseMutex(m_watchDogMutex);
	}
	m_watchdogWantsAbort = false;

	return true;
}

//////////////////////////////////////////////////////////////
// CLaser class implementation, see end of file for
// display functions.



bool Casl2curi::diePrep(const std::string& id, bool prepSwitch, double prepVal)
{
	sendToDebugStream("bool Casl2curi::diePrep(const std::string& id, bool prepSwitch, double prepVal)", FUNCTION_TRACE);
	if (NULL == m_userLaser) return displayLaserStop("diePrep()");

	bool ok = false;
	try {
		ok = m_userLaser->diePrep(id, prepSwitch, prepVal);
	} catch (...) {
		ok = displayLaserException("diePrep()");
	}
	return ok;
}

bool Casl2curi::align(const std::string& id, bool alignSwitch, double alignVal)
{
	sendToDebugStream("bool Casl2curi::align(const std::string& id, bool alignSwitch, double alignVal)", FUNCTION_TRACE);
	if (NULL == m_userLaser) return displayLaserStop("align()");

	bool ok = false;
	try {
		ok = m_userLaser->align(id, alignSwitch, alignVal);
	} catch (...) {
		ok = displayLaserException("align()");
	}
	return ok;
}

bool Casl2curi::checkComplete(const std::string& id, bool checkSwitch, double checkVal)
{
	sendToDebugStream("bool Casl2curi::checkComplete(const std::string& id, bool checkSwitch, double checkVal)", FUNCTION_TRACE);
	if (NULL == m_userLaser) return displayLaserStop("checkComplete()");

	bool ok = false;
	try {
		ok = m_userLaser->checkComplete(id, checkSwitch, checkVal);
	} catch (...) {
		ok = displayLaserException("checkComplete()");
	}
	return ok;
}

bool Casl2curi::focus(const std::string& id, bool focusSwitch, double focusVal)
{
	sendToDebugStream("bool Casl2curi::focus(const std::string& id, bool focusSwitch, double focusVal)", FUNCTION_TRACE);
	if (NULL == m_userLaser) return displayLaserStop("focus()");

	bool ok = false;
	try {
		ok = m_userLaser->focus(id, focusSwitch, focusVal);
	} catch (...) {
		ok = displayLaserException("focus()");
	}
	return ok;
}

bool Casl2curi::stop(const std::string& id, bool fast, double stopVal)
{
	sendToDebugStream("bool Casl2curi::stop(const std::string& id, bool fast, double stopVal)", FUNCTION_TRACE);
	if (NULL == m_userLaser) return displayLaserStop("stop()");

	bool ok = false;
	try {
		ok = m_userLaser->stop(id, fast, stopVal);
	} catch (...) {
		ok = displayLaserException("stop()");
	}
	return ok;
}

bool Casl2curi::power(const std::string& id, bool onOff, double powerVal)
{
	sendToDebugStream("bool Casl2curi::power(const std::string& id, bool onOff, double powerVal)", FUNCTION_TRACE);
	if (NULL == m_userLaser) return displayLaserStop("power()");

	bool ok = false;
	try {
		ok = m_userLaser->power(id, onOff, powerVal);
	} catch (...) {
		ok = displayLaserException("power()");
	}
	return ok;
}

bool Casl2curi::cut(isg::platform_interface::production::CTrimParameters& params)
{
	sendToDebugStream("bool Casl2curi::cut(isg::platform_interface::production::CTrimParameters& params)", FUNCTION_TRACE);
	if (NULL == m_userLaser) return displayLaserStop("cut()");

	bool ok = false;
	try {
		ok = m_userLaser->cut(params);
	} catch (...) {
		ok = displayLaserException("cut()");
	}
	return ok;
}
bool Casl2curi::link_trim(isg::platform_interface::production::CTrimParameters& params)
{
	sendToDebugStream("bool Casl2curi::link_trim(isg::platform_interface::production::CTrimParameters& params)", FUNCTION_TRACE);
	if (NULL == m_userLaser) return displayLaserStop("link_trim()");

	bool ok = false;
	try {
		ok = m_userLaser->link_trim(params);
	} catch (...) {
		ok = displayLaserException("link_trim()");
	}
	return ok;
}

bool Casl2curi::analog_trim(isg::platform_interface::production::CTrimParameters& params)
{
	sendToDebugStream("bool Casl2curi::analog_trim(isg::platform_interface::production::CTrimParameters& params)", FUNCTION_TRACE);
	if (NULL == m_userLaser) return displayLaserStop("analog_trim()");

	bool ok = false;
	try {
		ok = m_userLaser->analog_trim(params);
	} catch (...) {
		ok = displayLaserException("analog_trim()");
	}
	return ok;
}

bool Casl2curi::setup(isg::platform_interface::production::CTrimParameters& params)
{
	sendToDebugStream("bool Casl2curi::setup(isg::platform_interface::production::CTrimParameters& params)", FUNCTION_TRACE);
	if (NULL == m_userLaser) return displayLaserStop("setup()");

	bool ok = false;
	try {
		ok = m_userLaser->setup(params);
	} catch (...) {
		ok = displayLaserException("setup()");
	}
	return ok;
}

bool Casl2curi::user1(isg::platform_interface::production::CTrimParameters& params)
{
	sendToDebugStream("bool Casl2curi::user1(isg::platform_interface::production::CTrimParameters& params)", FUNCTION_TRACE);
	if (NULL == m_userLaser) return displayLaserStop("user1()");

	bool ok = false;
	try {
		ok = m_userLaser->user1(params);
	} catch (...) {
		ok = displayLaserException("user1()");
	}
	return ok;
}

bool Casl2curi::user2(isg::platform_interface::production::CTrimParameters& params)
{
	sendToDebugStream("bool Casl2curi::user2(isg::platform_interface::production::CTrimParameters& params)", FUNCTION_TRACE);
	if (NULL == m_userLaser) return displayLaserStop("user2()");

	bool ok = false;
	try {
		ok = m_userLaser->user2(params);
	} catch (...) {
		ok = displayLaserException("user2()");
	}
	return ok;
}
bool Casl2curi::user3(isg::platform_interface::production::CTrimParameters& params)
{
	sendToDebugStream("bool Casl2curi::user3(isg::platform_interface::production::CTrimParameters& params)", FUNCTION_TRACE);
	if (NULL == m_userLaser) return displayLaserStop("user3()");

	bool ok = false;
	try {
		ok = m_userLaser->user3(params);
	} catch (...) {
		ok = displayLaserException("user3()");
	}
	return ok;
}

bool Casl2curi::user4(isg::platform_interface::production::CTrimParameters& params)
{
	sendToDebugStream("bool Casl2curi::user4(isg::platform_interface::production::CTrimParameters& params)", FUNCTION_TRACE);
	if (NULL == m_userLaser) return displayLaserStop("user4()");

	bool ok = false;
	try {
		ok = m_userLaser->user4(params);
	} catch (...) {
		ok = displayLaserException("user4()");
	}
	return ok;
}


//////////////////////////////////////////////////////////////
// Default User Hook class implementation.



isg::vate::production::CUserHooks::~CUserHooks()
{
	sendToDebugStream("isg::vate::production::CUserHooks::~CUserHooks()", FUNCTION_TRACE);
}

bool isg::vate::production::CUserHooks::equipmentStatusChange(const std::string &equipmentID, bool loadStatus, bool mappingEquipment, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	sendToDebugStream("bool isg::vate::production::CUserHooks::equipmentStatusChange(const std::string &equipmentID, bool loadStatus, bool mappingEquipment, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)", FUNCTION_TRACE);
	return true;
}

bool isg::vate::production::CUserHooks::lotStart(std::string &lotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	sendToDebugStream("bool isg::vate::production::CUserHooks::lotStart(std::string &lotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)", FUNCTION_TRACE);
	return true;
}

bool isg::vate::production::CUserHooks::subLotStart(std::string &subLotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	sendToDebugStream("bool isg::vate::production::CUserHooks::subLotStart(std::string &subLotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)", FUNCTION_TRACE);
	return true;
}

bool isg::vate::production::CUserHooks::mapStart(std::string &mapID, long &mapNumber, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	sendToDebugStream("bool isg::vate::production::CUserHooks::mapStart(std::string &mapID, long &mapNumber, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)", FUNCTION_TRACE);
	return true;
}

bool isg::vate::production::CUserHooks::mapEnd(const std::string &mapID, const long mapNumber, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
	sendToDebugStream("bool isg::vate::production::CUserHooks::mapEnd(const std::string &mapID, const long mapNumber, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)", FUNCTION_TRACE);
	return true;
}

bool isg::vate::production::CUserHooks::subLotEnd(const std::string &subLotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
	sendToDebugStream("bool isg::vate::production::CUserHooks::subLotEnd(const std::string &subLotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)", FUNCTION_TRACE);
	return true;
}

bool isg::vate::production::CUserHooks::lotEnd(const std::string &lotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
	sendToDebugStream("bool isg::vate::production::CUserHooks::lotEnd(const std::string &lotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)", FUNCTION_TRACE);
	return true;
}

bool isg::vate::production::CUserHooks::deviceStart(long site, long &deviceNumber, bool isMap, const mapInfo &currentMapInfo, bool &isRetest, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	sendToDebugStream("bool isg::vate::production::CUserHooks::deviceStart(long site, long &deviceNumber, bool isMap, const mapInfo &currentMapInfo, bool &isRetest, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)", FUNCTION_TRACE);
	return true;
}

bool isg::vate::production::CUserHooks::deviceEnd(long deviceNumber, binInfo &currentBinInfo, bool isMap, const mapInfo &currentMapInfo, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
	sendToDebugStream("bool isg::vate::production::CUserHooks::deviceEnd(long deviceNumber, binInfo &currentBinInfo, bool isMap, const mapInfo &currentMapInfo, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)", FUNCTION_TRACE);
	return true;
}

bool isg::vate::production::CUserHooks::modifySitesReady(const std::vector<long> &siteReadyList, std::vector<bool> &testDut, std::vector<bool> &binDut)
{
	sendToDebugStream("bool isg::vate::production::CUserHooks::modifySitesReady(const std::vector<long> &siteReadyList, std::vector<bool> &testDut, std::vector<bool> &binDut)", FUNCTION_TRACE);
	return true;
}

bool isg::vate::production::CUserHooks::syncGroupStart(const std::vector<long> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime)
{
	sendToDebugStream("bool isg::vate::production::CUserHooks::syncGroupStart(const std::vector<long> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime)", FUNCTION_TRACE);
	return true;
}

bool isg::vate::production::CUserHooks::syncGroupEnd(const std::vector<long> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime)
{
	sendToDebugStream("bool isg::vate::production::CUserHooks::syncGroupEnd(const std::vector<long> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime)", FUNCTION_TRACE);
	return true;
}

bool isg::vate::production::CUserHooks::onAlarm(bool system_alarm, bool critical_alarm, const std::string alarmReference, const std::string& alarmStr, long alarmID, std::string& alarmReply, const _TIMEVAL_ &alarmTime)
{
	sendToDebugStream("bool isg::vate::production::CUserHooks::onAlarm(bool system_alarm, bool critical_alarm, const std::string alarmReference, const std::string& alarmStr, long alarmID, std::string& alarmReply, const _TIMEVAL_ &alarmTime)", FUNCTION_TRACE);
	return true;
}

bool isg::vate::production::CUserHooks::clearAlarm(const std::string& alarmReference)
{
	sendToDebugStream("bool isg::vate::production::CUserHooks::clearAlarm(const std::string& alarmReference)", FUNCTION_TRACE);
	return true;
}

bool isg::vate::production::CUserHooks::datalogUpdate(const long site, const std::string &token, const std::string &value, bool newToken)
{
	sendToDebugStream("bool isg::vate::production::CUserHooks::datalogUpdate(const long site, const std::string &token, const std::string &value, bool newToken)", FUNCTION_TRACE);
	return true;
}

bool isg::vate::production::CUserHooks::onRobotCondition(const std::string& condition)
{
	sendToDebugStream("bool isg::vate::production::CUserHooks::onRobotCondition(const std::string& condition)", FUNCTION_TRACE);
	return true;
}

/////////////////////////////////////////////
/// Default Laser trim callback functions.


isg::vate::production::CUserLaser *isg::vate::production::CUserHooks::getLaser(isg::vate::production::CUserInterface& cCtrl, const std::string& equipmentID, const std::string& driverID, const std::string& curiReference)
{
	sendToDebugStream("isg::vate::production::CUserLaser *isg::vate::production::CUserHooks::getLaser(isg::vate::production::CUserInterface& cCtrl, const std::string& equipmentID, const std::string& driverID, const std::string& curiReference)", FUNCTION_TRACE);
	return NULL;
}

bool isg::vate::production::CUserHooks::clearLaser(isg::vate::production::CUserLaser *whichLaser)
{
	sendToDebugStream("bool isg::vate::production::CUserHooks::clearLaser(isg::vate::production::CUserLaser *whichLaser)", FUNCTION_TRACE);
	return true;
}


//////////////////////////////////////////////////////////////
// CLaser class implementation
// Keep this here so iostream is only available to the display functions.

#include <iostream>
bool Casl2curi::displayLaserStop(const std::string& funcName)
{
	sendToDebugStream("bool Casl2curi::displayLaserStop(const std::string& funcName)", FUNCTION_TRACE);
	std::string l_msg = funcName + "  not suppoted in this release";
	process_user_message('!', "HALT!!! LASER TRIM FUNCTION NOT SUPPORTED", l_msg, true, std::cerr, true);
	return false;
}

bool Casl2curi::displayLaserException(const std::string& funcName)
{
	sendToDebugStream("bool Casl2curi::displayLaserException(const std::string& funcName)", FUNCTION_TRACE);
	std::string l_msg = funcName + "  Caused an exception in the user defined code";
	process_user_message('!', "HALT!!! LASER TRIM FUNCTION EXCEPTIONED", l_msg, true, std::cerr, true);
	return false;
}


