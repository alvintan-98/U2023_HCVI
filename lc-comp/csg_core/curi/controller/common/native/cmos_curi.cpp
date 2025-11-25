// CMOS_CURI.cpp : Defines the entry point for the DLL application.
//
// for epee usage use the define: __USING_EPEE__
//
#include "cmos_curi_internal.h"
#include "cmos_curi_interface.h"
#include <iostream>
#include <sstream>

bool isgInterfaceEntryKey::m_firstInterface = true;
isgInterfaceEntryKey::ul2EntryKey isgInterfaceEntryKey::m_l2iKey;


#include "curi_userHooks.h"
isg::platform_interface::CUserHooks *getUserHooks(void);

isgInterfaceEntryKey::isgInterfaceEntryKey()
{
	if (m_firstInterface) {
		m_l2iKey.clear();
		m_keyVal = 0;
		m_firstInterface = false;
		//		m_equipmentSettings = NULL;
		//		return;
	}
	else {
		ul2EntryKey::iterator iter = m_l2iKey.end();
		iter--;

		m_keyVal = iter->first + 1;
		while (m_l2iKey.find(m_keyVal) != m_l2iKey.end()) m_keyVal++;
	}

	m_l2iKey[m_keyVal] = this;

}

isgInterfaceEntryKey::~isgInterfaceEntryKey()
{
	//	m_l2iKey.clear();
	ul2EntryKey::iterator iter = m_l2iKey.find(m_keyVal);
	if (iter !=  m_l2iKey.end()) m_l2iKey.erase(iter);
	if (m_l2iKey.size() == 0) m_firstInterface = true;
}



//-------------------------------------------------------------------
//-------------------------------------------------------------------
//-------------------------------------------------------------------
//-------------------------------------------------------------------
//-------------------------------------------------------------------

// cmos_curi::cmos_curi() : m_equipmentSettings(m_siteControl, m_evtMgr.evtMgrVars()), m_curiVars(m_evtMgr.evtMgrVars(), "CURI Variables"), m_alarmControl(m_evtMgr)
cmos_curi::cmos_curi() : m_evtMgr(m_curiVars), m_siteControl(m_curiVars), m_equipmentSettings(m_siteControl, m_curiVars, m_bridges), m_alarmControl(m_evtMgr), m_equipmentAccess(false)
{
	m_gotSarrayStr.clear();
	m_sam.clear();
	memset(&m_myTimer, 0, sizeof(_TIMEVAL_));


	m_siteControl.setEvtMgr(&m_evtMgr);
	m_equipmentController = NULL;
	m_miar.clear();
	m_autoTestPaused = false;
	m_isResuming = false;
	m_showBinning = false;
	m_showArrayParameters = true;
	m_isSimulator = true;
	m_curiVars.accessIdentifier("CURI Variables"); 
	m_rotateActiveSites = 0;

	m_delayedStartSignal = false;
	m_nextForcedCondition = NO_SPECIFIC_CONDITION;
	m_onRobotCondition = NULL;
	m_RobotConditionFuncParam = NULL;
	m_emptyCommandSequence.clear();
	m_isPausing = false;

	m_evtMgr.setSiteController(m_siteControl.getPtr());

	m_supportedEventApi = BASE_EVENTS_API;
	m_supportedUserHookEventApi = BASE_EVENTS_API;
	//#if (!defined(_Diamond_))
	m_supportedEventApi |= EVENTS_DEVICE_CTRL;
	m_supportedUserHookEventApi |= EVENTS_DEVICE_CTRL;
	//#endif
#if (defined(_unison_) || defined(WINDOWS_CURI))
	m_supportedEventApi |= EVENTS_GROUP_CTRL;
	m_supportedUserHookEventApi |= EVENTS_GROUP_CTRL;
#endif


}

cmos_curi::~cmos_curi()
{
	closeEquipment();
	// Add more cleanups here later.

}

bool cmos_curi::postCreateInit(void)
{
	m_bridges.setCuriPointer(this);
	//	commandEventManager::postCreateInit();
	resetTopLevelTies();
	m_evtMgr.postCreateInit();

	// Will pass the real class reference later, once headers have been cleaned up.
	bool ok = m_equipmentSettings.scan_settings_file();
	set("Default Equipment",m_equipmentSettings.defaultEquipmentName());
	
        return ok;	
}

//-------------------------------------------------------------------

cmos_PrecisionTimer g_valEquip; 

bool cmos_curi::useEquipment(const std::string& newEquip, bool needLock)
{
	// std::cerr << "Switching equipment to: " << newEquip << std::endl;
	m_siteControl.allowEquipmentPolling(false);

	curi::utilities::EntryLock<curi::utilities::CsemaphoreCtrl> inOutLock(m_equipmentAccess, 25000, needLock); // 25 second access for switching equipment.
	if (!inOutLock.locked()) return false;


	bool returnStatus = true;
	std::string eName = newEquip;
	bool newToken = false;

	try { m_curiVars.set("Validated Equipment Name", eName, newToken); } catch (...) {}
	// Hack call for now, must fix once multi-module support is added.
	//
	//

	if (getSupportedUserHookEventAPIinfo() & EVENTS_ON_VALIDATE) {
		if (NULL != getUserHooks()) {
			try {
				g_valEquip.mark(); 
				returnStatus = getUserHooks()->validateEquipmentName(eName,  g_valEquip.getMarkTime(), g_valEquip.getRunTime());
				if (returnStatus) try { m_curiVars.set("Validated Equipment Name", eName, newToken); } catch (...) {}
				else try { m_curiVars.set("Validated Equipment Name", std::string("NO_") + newEquip, newToken); } catch (...) {}
			}
			catch (...) { returnStatus = false; }
		}
	}

	m_evtMgr.autoTestStarted(false);

	m_autoTestPaused = false;
	m_isPausing = false;
	m_isResuming = false;

	// std::cerr << "Reset site control" << std::endl;
	m_siteControl.reset();
	// Need to rework this into a single class, this equipment references the sequencing logic and not the actual dll
	if (m_evtMgr.haveEquipment()) {
		bool unknownTok = false;
		std::string curEquip = m_curiVars.get("Current Equipment", unknownTok);
#if 0 // hard switch for debug
		if (curEquip.length() > 0) { // only check if set.
			if (eName.length() > 0) {
				if (curEquip.compare(eName) == 0) return true; // already using it.
			}
			else {
				if (curEquip.compare(m_equipmentSettings.defaultEquipmentName()) == 0) return true;
			}

		}
#endif
		m_evtMgr.shutdownEquipment(m_equipmentSettings.getEquipment()->getController(), m_interfaceAccess);
		m_equipmentSettings.unload_equipment();
		m_equipmentController = NULL;
	}


	resetTopLevelTies();
	if (returnStatus) {
		if (eName.length() < 1) returnStatus = m_equipmentSettings.load_equipment();
		else                       returnStatus = m_equipmentSettings.load_equipment(eName);
	}

	curi::settings::equipmentEntry *ce;

	if (returnStatus) {
		if ((ce = m_equipmentSettings.getEquipment()) == NULL) {
			m_equipmentSettings.unload_equipment();
			returnStatus = false;
		}
	}

	if (returnStatus) {
		if ((m_equipmentController = ce->getController()) == NULL) {
			LockIt commLock(m_interfaceAccess);
			m_equipmentSettings.unload_equipment();
			returnStatus = false;
		}
	}

	if (returnStatus) {
		const std::string& accessName = ce->accessName();
		bool newToken = false;
		try { m_curiVars.set("Current Equipment", accessName, newToken); } catch (...) {}
		try { 
			LockIt commLock(m_interfaceAccess);
			m_curiVars.set("Driver ID", m_equipmentController->driverID(), newToken); 
		} catch (...) {}
		try {
			LockIt commLock(m_interfaceAccess);
			m_curiVars.set("Driver Revision", m_equipmentController->driverRevision(), newToken);
		} catch (...) {}
		try { m_curiVars.set("Equipment Library Name", ce->libraryName(), newToken); } catch (...) {}

		std::string tieStr = "Equipment Sets Lot ID";
		std::string linkStr = accessName + ":" + tieStr;
		m_curiVars.tie(linkStr, tieStr);

		bool unknownToken = false;

		tieStr = "Equipment Sets Map ID";
		linkStr = accessName + ":" + tieStr;
		m_curiVars.tie(linkStr, tieStr);

		tieStr = "Equipment Clears Lot ID";
		linkStr = accessName + ":" + tieStr;
		m_curiVars.tie(linkStr, tieStr);

		tieStr = "Equipment Clears Map ID";
		linkStr = accessName + ":" + tieStr;
		m_curiVars.tie(linkStr, tieStr);

		tieStr = "EquipLotID";
		linkStr = accessName + ":" + tieStr;
		m_curiVars.tie(linkStr, tieStr);

		tieStr = "Equipment Sets SubLot ID";
		linkStr = accessName + ":" + tieStr;
		m_curiVars.tie(linkStr, tieStr);

		tieStr = "Use Map ID as Lot ID";
		linkStr = accessName + ":" + tieStr;
		m_curiVars.tie(linkStr, tieStr);

		tieStr = "ErrorHardBin";
		linkStr = accessName + ":" + tieStr;
		m_curiVars.tie(linkStr, tieStr);

		tieStr = "ErrorSoftBin";
		linkStr = accessName + ":" + tieStr;
		m_curiVars.tie(linkStr, tieStr);

		tieStr = "SkipHardBin";
		linkStr = accessName + ":" + tieStr;
		m_curiVars.tie(linkStr, tieStr);

		tieStr = "SkipSoftBin";
		linkStr = accessName + ":" + tieStr;
		m_curiVars.tie(linkStr, tieStr);

		tieStr = "noTest Soft Bin";
		linkStr = accessName + ":" + tieStr;
		m_curiVars.get(linkStr, unknownToken);
		if (!unknownToken) m_curiVars.tie(linkStr, tieStr);

		tieStr = "noTest Hard Bin";
		linkStr = accessName + ":" + tieStr;
		m_curiVars.get(linkStr, unknownToken);
		if (!unknownToken) m_curiVars.tie(linkStr, tieStr);

		tieStr = "Min Soft Bin";
		linkStr = accessName + ":" + tieStr;
		m_curiVars.tie(linkStr, tieStr);

		tieStr = "Max Soft Bin";
		linkStr = accessName + ":" + tieStr;
		m_curiVars.tie(linkStr, tieStr);

		tieStr = "Min Hard Bin";
		linkStr = accessName + ":" + tieStr;
		m_curiVars.tie(linkStr, tieStr);

		tieStr = "Max Hard Bin";
		linkStr = accessName + ":" + tieStr;
		m_curiVars.tie(linkStr, tieStr);

		tieStr = "AutoStart";
		linkStr = accessName + ":" + tieStr;
		m_curiVars.tie(linkStr, tieStr);

		tieStr = "BIN_TYPE";
		linkStr = accessName + ":" + tieStr;
		m_curiVars.tie(linkStr, tieStr);

		// tieStr = "Binning Mode";
		tieStr = "Soft Bin Mode";
		linkStr = accessName + ":" + tieStr;
		m_curiVars.tie(linkStr, tieStr);

		tieStr = "Hard Bin Mode";
		linkStr = accessName + ":" + tieStr;
		m_curiVars.tie(linkStr, tieStr);

		tieStr = "Hard Bin Modifier";
		linkStr = accessName + ":" + tieStr;
		m_curiVars.tie(linkStr, tieStr);

		tieStr = "Soft Bin Modifier";
		linkStr = accessName + ":" + tieStr;
		m_curiVars.tie(linkStr, tieStr);

		tieStr = "Communications Interface";
		linkStr = accessName + ":" + tieStr;
		m_curiVars.tie(linkStr, tieStr);

		tieStr = "AutoUnloadMap";
		linkStr = accessName + ":" + tieStr;
		m_curiVars.tie(linkStr, tieStr);

		tieStr = "AutoEndLot";
		linkStr = accessName + ":" + tieStr;
		m_curiVars.tie(linkStr, tieStr);

		tieStr = "AutoIndexDUT";
		linkStr = accessName + ":" + tieStr;
		m_curiVars.tie(linkStr, tieStr);

		tieStr = "Equipment Command";
		linkStr = accessName + ":" + tieStr;
		m_curiVars.tie(linkStr, tieStr);

		tieStr = "Tester Site Translation";
		linkStr = accessName + ":" + tieStr;
		m_curiVars.get(linkStr, unknownToken);
		if (!unknownToken) m_curiVars.tie(linkStr, tieStr);

		tieStr = "Equipment Site Translation";
		linkStr = accessName + ":" + tieStr;
		m_curiVars.get(linkStr, unknownToken);
		if (!unknownToken) m_curiVars.tie(linkStr, tieStr);

		tieStr = "Stop On End Lot";
		linkStr = accessName + ":" + tieStr;
		m_curiVars.get(linkStr, unknownToken);
		if (!unknownToken) m_curiVars.tie(linkStr, tieStr);


		m_nextForcedCondition = NO_SPECIFIC_CONDITION;


#if 0

		tieStr = "Communications Address";

		std::string commIF = m_curiVars.get("Communications Interface", unknownToken);
		if (!unknownToken && (commIF.size() > 0)) {
			tieStr = "Communications Address";
			//linkStr = accessName + ":" + tieStr;
			// This is broken at the moment, hard coding to gpib primary
			linkStr = accessName + std::string(":") + commIF + std::string(":PrimaryAddress");
			m_curiVars.tie(linkStr, tieStr);
		}
#endif

		try { 
			LockIt commLock(m_interfaceAccess);
			m_equipmentController->InitEquipment();

			std::string eBin;
			int sBin = m_equipmentController->getSoftErrorBin();
			int hBin = m_equipmentController->getHardErrorBin();
			try {
				if (ce->getEquipmentSetting("ErrorSoftBin", eBin))
					sscanf(eBin.c_str(), "%d", &sBin);
			}
			catch (...) {}

			try {
				if (ce->getEquipmentSetting("ErrorHardBin", eBin))
					sscanf(eBin.c_str(), "%d", &hBin);
			}
			catch (...) {}

			m_equipmentController->setErrorBins(sBin, hBin);

			const std::string& sbMod = m_curiVars.get("Soft Bin Modifier", unknownToken);
			const std::string& sbMin = m_curiVars.get("Min Soft Bin", unknownToken);
			const std::string& sbMax = m_curiVars.get("Max Soft Bin", unknownToken);
			const std::string& sbSkip = m_curiVars.get("SkipSoftBin", unknownToken);

			tieStr = "Soft Bin Mode";
			linkStr = accessName + ":" + tieStr;
			std::string sbBinMode = m_curiVars.get(linkStr, unknownToken);
			if (unknownToken || (sbBinMode.length() == 0)) {
				sbBinMode = "HEX";
				m_curiVars.set(linkStr, sbBinMode, unknownToken); 
			}
			std::string sbNoTest = m_curiVars.get("noTest Soft Bin", unknownToken);
			if ((sbNoTest.length() < 1) || (sbNoTest.compare("FAIL") == 0)) sbNoTest = sbSkip;
			m_siteControl.getSoftBinModifier().setDefaults(sBin, sbMod, sbMin, sbMax, sbSkip, sbNoTest, sbBinMode);

			const std::string& hbMod = m_curiVars.get("Hard Bin Modifier", unknownToken);
			const std::string& hbMin = m_curiVars.get("Min Hard Bin", unknownToken);
			const std::string& hbMax = m_curiVars.get("Max Hard Bin", unknownToken);
			const std::string& hbSkip = m_curiVars.get("SkipHardBin", unknownToken);
			tieStr = "Hard Bin Mode";
			linkStr = accessName + ":" + tieStr;
			std::string hbBinMode = m_curiVars.get(linkStr, unknownToken);
			if (unknownToken || (hbBinMode.length() == 0)) {
				tieStr = "Binning Mode";
				linkStr = accessName + ":" + tieStr;
				hbBinMode = m_curiVars.get(linkStr, unknownToken);
				if (!unknownToken) {
					m_curiVars.tie(linkStr, "Hard Bin Mode");
					hbBinMode = m_curiVars.get("Hard Bin Mode", unknownToken);
				}
				if (hbBinMode.length() == 0) {
					hbBinMode = "HEX";
					m_curiVars.set("Hard Bin Mode", hbBinMode, unknownToken); 
				}
			}
			std::string hbNoTest = m_curiVars.get("noTest Hard Bin", unknownToken);
			if ((hbNoTest.length() < 1) || (hbNoTest.compare("FAIL") == 0)) hbNoTest = hbSkip;
			m_siteControl.getHardBinModifier().setDefaults(hBin, hbMod, hbMin, hbMax, hbSkip, hbNoTest, hbBinMode);

			m_evtMgr.startupEquipment(ce->getController(), m_interfaceAccess);

			m_evtMgr.evtMappingStatus(m_siteControl.isMapping(ce->isMapping()));

			returnStatus = true;
		} 
		catch (...) {returnStatus = false; }
	}
	else {
		m_equipmentController = NULL;
		m_evtMgr.notSupported(eName);
	}

	if (!returnStatus) {
		// this is an equipment alarm, so first bool is false to indicate not system
		// The alarm must be cleared with invoke("ALARM OFF");
		m_alarmControl.setAlarm(true, false, "SYSTEM", "USE EQUIPMENT", "Unable to load selected equipment", currentEquipment());
		try { m_curiVars.set("runStatus", "alarm", newToken); } catch (...) {}
	}
	else try { m_curiVars.set("runStatus", "idle", newToken); } catch (...) {}

	// bool newToken = true;

	return returnStatus;
}

bool cmos_curi::startEquipment(void)
{
	curi::utilities::EntryLock<curi::utilities::CsemaphoreCtrl> inOutLock(m_equipmentAccess, 25000); // 25 second access for switching equipment.
	if (!inOutLock.locked()) return false;

	if (m_equipmentController == NULL) {
		useEquipment("", false); // set to the default and try starting.
		if (m_equipmentController == NULL) return false; // Really get out now.
	}
	if (m_evtMgr.autoTestStarted()) return true; // Already setup for start test.

	if (m_evtMgr.singleShotTest()) return true;

	m_nextForcedCondition = NO_SPECIFIC_CONDITION;


	try {
		//		update_sitesSupported(); // GIL MUST FIX WITH SITE CONTROLLER
		LockIt commLock(m_interfaceAccess);
		m_evtMgr.autoTestStarted(m_equipmentController->StartAutoTest());
		m_evtMgr.autoTestStartCalled(true); // We use this to see if it needs to be recalled on fail
	}
	catch (...) { 
		m_evtMgr.autoTestStarted(false); 
	}

	m_autoTestPaused = false; // We are starting, so reset this flag.
	m_isResuming = false;
	m_isPausing = false;

	m_siteControl.allowEquipmentPolling(true);

	return m_evtMgr.autoTestStarted();
}

bool cmos_curi::closeEquipment(void)
{
	bool returnStatus = false;

	if (m_evtMgr.haveEquipment()) {
		if (NULL != m_equipmentSettings.getEquipment()) {
			m_evtMgr.shutdownEquipment(m_equipmentSettings.getEquipment()->getController(), m_interfaceAccess);
		}
		returnStatus = m_equipmentSettings.unload_equipment();
		m_equipmentController = NULL;
	}

	m_evtMgr.autoTestStarted(false);


	return returnStatus;

}

//-------------------------------------------------------------------

// initializer helper class

bool cmos_curi::init(bool resetAll)
{

	m_siteControl.clearAllActiveTests();

	if (resetAll) { // Change over to default equipment if reset all
		if (!m_equipmentSettings.unload_equipment()) m_evtMgr.clear(); // Clear stack if no equipment was there
		resetTopLevelTies();
		m_evtMgr.postCreateInit();
		// useEquipment(std::string("")); // Use the default if set.
	}
	else { // goto the end lot condition.
		if (NULL != m_equipmentSettings.getEquipment()) {
			curi::plugins::equipment *ctrl = NULL;
			try {
				ctrl = m_equipmentSettings.getEquipment()->getController();
			} catch (...) {}
			m_evtMgr.endLot(ctrl, m_interfaceAccess);
		}
	}

	m_isPausing = false;
	m_autoTestPaused = false;
	m_isResuming = false;
	m_evtMgr.autoTestStarted(false);


	return true;
};
//-------------------------------------------------------------------

curi::settings::variableAccess& cmos_curi::findVariableReference(const std::string& token, bool setIfMissing, bool& isNewToken)
{
	if (setIfMissing) {
		if (!m_curiVars.hasVariable(token)) {
			if (std::string::npos != token.find(":")) {
				size_t l_sep = std::string::npos;
				std::string l_remain(token);
				std::vector<std::string> l_search;
				while (std::string::npos != (l_sep = l_remain.find(":"))) {
					// OK, now we start looking, we have a string with "<txt>:<txt>..." so can look down.
					l_search.push_back(l_remain.substr(0, l_sep));
					l_remain = l_remain.substr(l_sep+1, std::string::npos);
				}
				// if the user just creates a series of "a:b:c:d" that does not reference any
				// real equipment or comms, it belongs in the master table which will be used below.
				if (l_search.size() && l_search.size() < 3) {
					return m_equipmentSettings.getVariableReference(m_curiVars, token, l_search, l_remain, isNewToken);
				}
			}
		}
	}
	return m_curiVars;
}

const std::string& cmos_curi::redirectToken(const std::string& token, std::vector<std::string>& updateTo, bool toVector, const std::string& key, const std::string& badEquip)
{
	if (toVector) {
		if (updateTo.size() > 0) try { updateTo.clear(); } catch (...) {}
		if (token.length() < 1) return token;

		size_t startPos = 0; 
		size_t endPos = token.find(":");

		while (startPos != std::string::npos) {
			updateTo.push_back(token.substr(startPos, (endPos == std::string::npos ? endPos : endPos-startPos)));
			startPos = endPos;
			if (startPos != std::string::npos) {
				startPos++;
				endPos = token.find(":", startPos);
			}
		}
		if (_STRNICMP_(key.c_str(), updateTo[0].c_str()) == 0) {
			if (!m_equipmentSettings.equipment_loaded()) updateTo[0] = badEquip; // must redirect away from our key.
			else updateTo[0] = m_equipmentSettings.accessName();
		}
		return token;

	}

	if (token.length() < 1) return token;

	if (_STRNICMP_(key.c_str(), token.c_str()) != 0) return token;
	size_t sPos =  std::string::npos;
	if ((sPos = token.find_first_of(":")) == std::string::npos) return token; // top level, do not scan.

	if (updateTo.size() > 0) try { updateTo.clear(); } catch (...) {}
	updateTo.resize(1);
	if (!m_equipmentSettings.equipment_loaded()) updateTo[0] = badEquip; // must redirect away from our key.
	else updateTo[0] = m_equipmentSettings.accessName();

	updateTo[0] += token.substr(sPos, std::string::npos);

	return updateTo[0];
}

void cmos_curi::set(const std::string& token, CURI_LONG value) throw (CMOS_CURI_exception &)
{
	//	Lock theInterface(m_interfaceAccess);

	static CMOS_CURI_exception e("void set(const std::string& token, " _CURI_STRINGIFY_(_CURI_LONG_FS_) " value)", __FILE__, __LINE__);


	// This now returns true/false, must pass back to main class.
	bool newToken = false, ignoreMe = false;
	std::vector<std::string> rToken;
	const std::string& l_tok = redirectToken(token, rToken);
	findVariableReference(l_tok, true, newToken).set(l_tok, value, ignoreMe);

	// for the moment, just throwing based on newToken, later will and correctly redirect to evtMgr

	if (newToken) {
		e.errorType(false, NEW_TOKEN, l_tok); throw e;
	}
}

void cmos_curi::set(const std::string& token, CURI_LONG value, CURI_LONG site) throw (CMOS_CURI_exception &)
{
	//	Lock theInterface(m_interfaceAccess);

	static CMOS_CURI_exception e("void set(const std::string& token, " _CURI_STRINGIFY_(_CURI_LONG_FS_) " value, " _CURI_STRINGIFY_(_CURI_LONG_FS_) " site)", __FILE__, __LINE__);

	bool newToken = false, ignoreMe = false;
	std::vector<std::string> rToken;
	const std::string& l_tok = redirectToken(token, rToken);
	findVariableReference(l_tok, true, newToken).set(l_tok, value, site, ignoreMe);
}

void cmos_curi::set(const std::string& token, CURI_LONG value, const i2iMap & siteMap) throw (CMOS_CURI_exception &)
{
	//	Lock theInterface(m_interfaceAccess);

	static CMOS_CURI_exception e("void set(const std::string& token, " _CURI_STRINGIFY_(_CURI_LONG_FS_) " value, i2iMap & siteMap)", __FILE__, __LINE__);

	bool newToken = false, ignoreMe = false;
	std::vector<std::string> rToken;
	const std::string& l_tok = redirectToken(token, rToken);
	findVariableReference(l_tok, true, newToken).set(l_tok, value, siteMap, ignoreMe);
}


void cmos_curi::set(const std::string& token, const std::string&  value) throw (CMOS_CURI_exception &)
{
	//	Lock theInterface(m_interfaceAccess);

	static CMOS_CURI_exception e("void set(const std::string& token, const std::string&  value)", __FILE__, __LINE__);

	// This now returns true/false, must pass back to main class.
	bool newToken = false, ignoreMe = false;

	std::vector<std::string> rToken;
	const std::string& l_tok = redirectToken(token, rToken);
	findVariableReference(l_tok, true, newToken).set(l_tok, value, ignoreMe);
}

void cmos_curi::set(const std::string& token, const std::string&  value, CURI_LONG site) throw (CMOS_CURI_exception &)
{
	//	Lock theInterface(m_interfaceAccess);

	static CMOS_CURI_exception e("set(const std::string& token, const std::string&  value, " _CURI_STRINGIFY_(_CURI_LONG_FS_) " site)", __FILE__, __LINE__);

	bool newToken = false, ignoreMe = false;
	std::vector<std::string> rToken;
	const std::string& l_tok = redirectToken(token, rToken);
	findVariableReference(l_tok, true, newToken).set(l_tok, value, site, ignoreMe);
}


void cmos_curi::set(const std::string& token, const std::string&  value, const i2iMap & siteMap) throw (CMOS_CURI_exception &)
{
	//	Lock theInterface(m_interfaceAccess);

	static CMOS_CURI_exception e("void set(const std::string& token, const std::string&  value, i2iMap & siteMap)", __FILE__, __LINE__);

	bool newToken = false, ignoreMe = false;
	std::vector<std::string> rToken;
	const std::string& l_tok = redirectToken(token, rToken);
	findVariableReference(l_tok, true, newToken).set(l_tok, value, siteMap, ignoreMe);
}

const std::string& cmos_curi::get(const std::string& token) throw (CMOS_CURI_exception &)
{
	//	Lock theInterface(m_interfaceAccess);

	static CMOS_CURI_exception e("const std::string& get(const std::string& token)", __FILE__, __LINE__);

	bool unknownToken = true;
	std::vector<std::string> rToken;
	const std::string& retStr = m_curiVars.get(redirectToken(token, rToken), unknownToken);

	return retStr;
}

const std::string& cmos_curi::get(const std::string& token, int site) throw (CMOS_CURI_exception &)
{
	//	Lock theInterface(m_interfaceAccess);

	static CMOS_CURI_exception e("const std::string& get(const std::string& token, int site)", __FILE__, __LINE__);

	bool unknownToken = true;
	std::vector<std::string> rToken;
	const std::string& retStr = m_curiVars.get(redirectToken(token, rToken), site, unknownToken);

	return retStr;
}

const int2Str& cmos_curi::get(const std::string& token, const i2iMap & siteMap, int2Str& retStrs) throw (CMOS_CURI_exception &)
{
	//	Lock theInterface(m_interfaceAccess);

	static CMOS_CURI_exception e("const int2Str& get_array(const std::string& token, const i2iMap & siteMap)", __FILE__, __LINE__);

	bool unknownToken = true;
	std::vector<std::string> rToken;
	m_curiVars.get(redirectToken(token, rToken), siteMap, retStrs, unknownToken);

	return retStrs;
}

const int2Str& cmos_curi::get_allSites(const std::string& token) throw (CMOS_CURI_exception &)
{
	//	Lock theInterface(m_interfaceAccess);

	static CMOS_CURI_exception e("const int2Str& get_array(const std::string& token)", __FILE__, __LINE__);

	bool unknownToken = true;
	std::vector<std::string> rToken;
	const int2Str& retStrs = m_curiVars.getAllSites(redirectToken(token, rToken), unknownToken);

	return retStrs;
}

const strArray& cmos_curi::getSarray(const std::string& inToken) throw (CMOS_CURI_exception &)
{
	//	Lock theInterface(m_interfaceAccess);

	std::vector<std::string> rToken;
	const std::string& token = redirectToken(inToken, rToken);

	m_gotSarrayStr.clear();

	// Hard coding for example test case, this needs to be enhanced later.

	if (_STRNICMP_("EquipmentList", token.c_str()) == 0) {
		m_equipmentSettings.get_equipment_list(m_gotSarrayStr);
	}
	else if (_STRNICMP_("DefaultButtons", token.c_str()) == 0) {
		m_gotSarrayStr.push_back("End Lot");
	} 
	else if (_STRNICMP_("Actions", token.c_str()) == 0) {
		if (m_showArrayParameters) {
			m_gotSarrayStr.push_back(std::string("setEquipment:variable <tie:Current Equipment>"));
			m_gotSarrayStr.push_back(std::string("Start"));
			m_gotSarrayStr.push_back(std::string("Stop"));
			m_gotSarrayStr.push_back(std::string("Pause:fixed [on|off|true|false|1|0]"));
			m_gotSarrayStr.push_back(std::string("Abort:fixed [now|normal] now"));
			m_gotSarrayStr.push_back(std::string("tie:variable <token:tie_to> <token:access_to>"));
		}
		else {
			m_gotSarrayStr.push_back(std::string("setEquipment"));
			m_gotSarrayStr.push_back(std::string("Start"));
			m_gotSarrayStr.push_back(std::string("Stop"));
			m_gotSarrayStr.push_back(std::string("Pause"));
			m_gotSarrayStr.push_back(std::string("Abort"));
			m_gotSarrayStr.push_back(std::string("tie"));
		}
	}
	else if (_STRNICMP_("CustomActions", token.c_str()) == 0) {
		if (m_showArrayParameters) {
			m_gotSarrayStr.push_back(std::string("Start:variable:site <int:site>")); // example of overRide start for asyncronous.
			m_gotSarrayStr.push_back(std::string("Start:variable:site <list:int:sites>")); // example of overRide start for asyncronous.
			m_gotSarrayStr.push_back(std::string("example_site_function:variable:site")); // show how to delcare site resolution functions
			m_gotSarrayStr.push_back(std::string("set temperature:variable")); // send complete parameter string directly to handler
			m_gotSarrayStr.push_back(std::string("set temperature:variable <temp>")); // send single word string directly to handler
			m_gotSarrayStr.push_back(std::string("set temperature:variable <float:temperature>")); // preDecode before sending to handler dll
			// This function will use the tie, if the tie variable is updated with a set command or called via
			// this invoke, the infomation to the handler will be updated. It is custom as many handlers do not
			// have a set lot ID function, in which case the lot ID would only be a datalogging function.
			m_gotSarrayStr.push_back(std::string("set lotID:variable <tie:Lot ID>"));
		}
		/*
		else { // Lets just return the equipment list for the moment.
		t_equipmentMap::iterator equipList;
		for (equipList = equipment_map.begin(); equipList != equipment_map.end(); equipList++) {
		gotSarrayStr.push_back(equipList->first);
		}
		}
		*/
	}
	else if (_STRNICMP_("Parameters", token.c_str()) == 0) {
		m_evtMgr.evtMgrVars().getVariableList(m_gotSarrayStr);
	}
	else if (_STRNICMP_("EquipmentParameters", token.c_str()) == 0) {
		// gotSarrayStr.push_back(std::string("SubLot ID")); // Implies tie_to token "SubLot ID"
		// gotSarrayStr.push_back((std::string{"Map ID"); if this was a mapping robot, it would use this
		// gotSarrayStr.push_back(std::string("temp:tie_to <token:temperature>"));
	}

	return m_gotSarrayStr;
}

const strArray& cmos_curi::getSarray(const std::string& token, CURI_LONG site) throw (CMOS_CURI_exception &)
{
	return getSarray(token); // just wrapping until I have the whole interface coded.
}


const strArrayMap& cmos_curi::getSarray(const std::string& token, const i2iMap & siteMap) throw (CMOS_CURI_exception &)
{
	m_sam.clear();
	return m_sam;
}

const strArrayMap& cmos_curi::getSarray_allSites(const std::string& token) throw (CMOS_CURI_exception &)
{
	m_sam.clear();
	return m_sam;
}

const commandSequence& cmos_curi::get_commandSequence(void)
{
	return m_evtMgr.getCommandSequence();
}

const commandSequence& cmos_curi::invoke(bool& status, const std::string& inToken) throw (CMOS_CURI_shutdown)
{
	static CMOS_CURI_exception e("const commandSequence& invoke(const std::string& token)", __FILE__, __LINE__);

	std::vector<std::string> tokenVec;
	const std::string& token = redirectToken(inToken, tokenVec, true);


	if (_STRNICMP_("init", token.c_str()) == 0) {
		status = init(false);
	}
	else if (_STRNICMP_("Start Timer", token.c_str()) == 0) {
		m_curiTimer.start();
	}
	else if (_STRNICMP_("start poll", token.c_str()) == 0) {
		status = false;  // need a parameter, have check here so does not trigger a "start"
	}
	else if (_STRNICMP_("start", token.c_str()) == 0) {
	    if (m_evtMgr.autoTestStarted()) {
		invoke(status, "resume");
	    }
	    else { 
		// Send the stateChange that the robot polling has started.
		m_evtMgr.currentStateChange("startRobotPolling");
	    }
		status = startEquipment();
	}
	else if (_STRNICMP_("WaitForBins", token.c_str()) == 0) {
		m_siteControl.waitForBins();
	}

	else if (_STRNICMP_("suspend", token.c_str()) == 0) {
		if (m_evtMgr.autoTestStarted()) {
			m_isResuming = false;
			if (m_siteControl.sitesTesting()) {
				m_autoTestPaused = false;
				m_isPausing = true;
				m_evtMgr.currentStateChange("Suspending");
			}
			else {
				m_evtMgr.currentStateChange("Suspended", "", (!m_autoTestPaused));
				m_isPausing = false;
				m_autoTestPaused = true;
			}
		}
		else {
			status = true; // If test is not started, then already suspended.
			m_evtMgr.currentStateChange("No Change", "suspend", false);
		}
	}
	else if (_STRNICMP_("resume", token.c_str()) == 0) {
		if (m_evtMgr.autoTestStarted()) {
			if (m_isPausing || m_autoTestPaused) {
				if (!m_isResuming) m_evtMgr.currentStateChange("Resuming");
				if (!m_autoTestPaused) m_evtMgr.currentStateChange("Resumed");
				else m_isResuming = true;
			}
			else {
				if (!m_isResuming) m_evtMgr.currentStateChange("Resumed", "", false);
			}
			m_isPausing = false;
			m_autoTestPaused = false;
		}
		else {
			m_evtMgr.currentStateChange("No Change", "resume", false);
			status = true;
		}
	}

	else if (_STRNICMP_("alarm on", token.c_str()) == 0) {
		m_alarmControl.setAlarm(true, true, "SYSTEM", "ALARM", "", currentEquipment());
	}

	else if (_STRNICMP_("alarm off", token.c_str()) == 0) {
		m_alarmControl.clearAlarm("SYSTEM", "ALARM");
	}

	else if (_STRNICMP_("warning on", token.c_str()) == 0) {
		m_alarmControl.setAlarm(true, false, "SYSTEM", "WARNING", "", currentEquipment());
	}

	else if (_STRNICMP_("warning off", token.c_str()) == 0) {
		m_alarmControl.clearAlarm("SYSTEM", "WARNING");
	}

	else if (_STRNICMP_("Show Configurations", token.c_str()) == 0) {
		try {
			m_equipmentSettings.showInformation(std::cout, std::string("    "));
		} catch (...) { status = false; }
	}
	else if (_STRNICMP_("Show whichConfigFile", token.c_str()) == 0) {
		try {
			m_equipmentSettings.showWhichCuriFile(std::cout);
		} catch (...) { status = false; }
	}

	else if (_STRNICMP_("Show All SetS/GetS Settings", token.c_str()) == 0) {
		showAllGetSetVariables(std::cout, "    ");
	}
	else if (_STRNICMP_("Test Start", token.c_str()) == 0) {
		m_siteControl.userTestStart(true, true);
	}
#if 0
	else if (_STRNICMP_("internal use only!!!test changing settings", token.c_str()) == 0) {
		try {
			bool newToken;
			m_evtMgrVars.set("Operator", "Change to Andrew", newToken);
			m_evtMgrVars.showVariables(std::cout, "    ");
			m_curiVars.set("Operator", "Change to Gilligan", newToken);
			m_evtMgrVars.showVariables(std::cout, "    ");
		} catch (...) { status = false; }
	}
#endif


	else if (_STRNICMP_("setEquipment", token.c_str()) == 0) {
		status = useEquipment("");
	}
	else if (_STRNICMP_("quit", token.c_str()) == 0) {
		if (m_siteControl.sitesTesting()) {
			endActiveTests(std::string("ErrorBin"));
		}

		curi::plugins::equipment *ctrl = NULL;
		try {
			if (NULL != m_equipmentSettings.getEquipment()) {
				ctrl = m_equipmentSettings.getEquipment()->getController();
			}
		} catch (...) {status = false;}
		if (NULL != ctrl) {
			m_evtMgr.endLot(ctrl, m_interfaceAccess);
			status = closeEquipment();
		}

		//		try {
		//			m_equipmentSettings.showInformation(std::cout, std::string(" ** ")); // GILGIL
		//		} catch (...) {}

	}

	else if (_STRNICMP_("End Lot", token.c_str()) == 0) {
#ifndef _Diamond_
		invoke(status, "End Lot", "Bin To ErrorBin");

#else
		if (m_siteControl.sitesTesting()) {
			endActiveTests(std::string("ErrorBin"));
		}
		curi::plugins::equipment *ctrl = NULL;
		try {
			if (NULL != m_equipmentSettings.getEquipment()) {
				ctrl = m_equipmentSettings.getEquipment()->getController();
			}
		} catch (...) {}
		if (NULL != ctrl) m_evtMgr.endLot(ctrl, m_interfaceAccess);
#endif
		m_evtMgr.autoTestStartCalled(false);
	}
	else if (_STRNICMP_("continue lot", token.c_str()) == 0) {
		status = m_evtMgr.continueLot("", m_equipmentController, m_interfaceAccess);
	}
	else if (_STRNICMP_("continue sublot", token.c_str()) == 0) {
		status = m_evtMgr.continueSubLot("", m_equipmentController, m_interfaceAccess);
	}
	else if (_STRNICMP_("continue map", token.c_str()) == 0) {
		status = m_evtMgr.continueMap("", m_equipmentController, m_interfaceAccess);
	}


	else if (_STRNICMP_("Shutdown Server", token.c_str()) == 0) {
		status = closeEquipment();
		//		CMOS_CURI_shutdown s;
		//		throw s;

	}
	else if (_STRNICMP_("Equipment Command", token.c_str()) == 0) {
		status = m_equipmentSettings.equipInvoke(tokenVec, "", true);
	}
#if 0
	else if (tokenVec.size() > 1) { // This will be moved up later.
		if (_STRNICMP_("Equipment Command", tokenVec[1].c_str()) == 0) {
			status = m_equipmentSettings.equipInvoke(tokenVec, ""); 
		}
		else status = m_equipmentSettings.commInvoke(tokenVec, "");
	}
	else if (m_equipmentSettings.isEquipment(token)) {
		status = useEquipment(token);
	}
#endif
	else { status = m_equipmentSettings.commInvoke(tokenVec, std::string("")); }


	// return getCommandSequence(); Process cmd stack is changed, make sure we do not get double entry here.
	return m_emptyCommandSequence;

}

const commandSequence& cmos_curi::invoke(bool& status, const std::string& token, CURI_LONG site) throw (CMOS_CURI_shutdown)
{
	char buf[256];
	sprintf(buf, "[SITE:%" _CURI_STRINGIFY_(_CURI_LONG_FS_) "]", site);
	// Pass to the parameter list invoke.
	return invoke(status, token, std::string(buf));
}


const commandSequence& cmos_curi::invoke(bool& status, const std::string& inToken, const std::string& param) throw (CMOS_CURI_shutdown)
{
	std::vector<std::string> tokenVec;
	const std::string& token = redirectToken(inToken, tokenVec, true);

	char buf[256];

	if (_STRNICMP_("init", token.c_str()) == 0) {
		status = init(((_STRNICMP_("reset", param.c_str()) == 0) ? true : false));
	}
	else if (_STRNICMP_("Start Timer", token.c_str()) == 0) {
		if (_STRNICMP_("Index", param.c_str()) == 0) {
			m_siteControl.startIndexTimer();
		}
		else m_curiTimer.start();
	}
	else if (_STRNICMP_("Stop Timer", token.c_str()) == 0) {

		m_curiTimer.mark();
		sprintf(buf, "%s", m_curiTimer.getTimeStr(false));

		try {
			bool newToken = false;
			m_curiVars.set(param, (const char*)buf, newToken);
			//_set(param, (const char*)buf);
		}
		// catch (CMOS_CURI_exception& e) {} // Ignore new token flags.
		catch (...) {} // Ignore new token flags.

		try {
			bool newToken = false;
			m_curiVars.set("Timer Diff", m_curiTimer.getTimeStr(true), newToken);
			// _set("Timer Diff", m_curiTimer.getTimeStr(true));
		}
		// catch (CMOS_CURI_exception& e) {} // Ignore new token flags.
		catch (...) {} // Ignore new token flags.

	}
	else if (_STRNICMP_("WaitForBins", token.c_str()) == 0) {
		m_siteControl.waitForBins();
	}
	else if (_STRNICMP_("EndActiveTests", token.c_str()) == 0) {
		endActiveTests(param);
	}
	else if (_STRNICMP_("alarm on", token.c_str()) == 0) {
		m_alarmControl.setAlarm(true, true, "SYSTEM", param, "", currentEquipment());
	}

	else if (_STRNICMP_("alarm off", token.c_str()) == 0) {
		m_alarmControl.clearAlarm("SYSTEM", param);
	}

	else if (_STRNICMP_("warning on", token.c_str()) == 0) {
		m_alarmControl.setAlarm(true, false, "SYSTEM", param, "", currentEquipment());
	}

	else if (_STRNICMP_("warning off", token.c_str()) == 0) {
		m_alarmControl.clearAlarm("SYSTEM", param);
	}

	else if (_STRNICMP_("Show Binning", token.c_str()) == 0) {
		if (_STRNICMP_("True", param.c_str()) == 0) m_showBinning = true;
		else m_showBinning = false;
	}
	else if (_STRNICMP_("paramInfo", token.c_str()) == 0) {
		if (_STRNICMP_("True", param.c_str()) == 0) m_showArrayParameters = true;
		else m_showArrayParameters = false;
	}
	else if (_STRNICMP_("setEquipment", token.c_str()) == 0) {
		status = useEquipment(param);
	}
	else if (_STRNICMP_("Show Single Configuration", token.c_str()) == 0) {
		try {
			m_equipmentSettings.showInformation(std::cout, std::string("    "), param);
		} catch (...) { status = false; }
	}
	else if (_STRNICMP_("tie", token.c_str()) == 0) {
		char *buffer = new char [param.length()+2];
		strcpy(buffer, param.c_str());
		char *p, *s1 = strchr(buffer, '[');
		status = false;
		if (s1) {
			s1++;
			p = strchr(s1, ']');
			if (p) {
				*p = '\0';
				p++;
				char *s2 = strchr(p, '[');
				if (s2) {
					s2++;
					p = strchr(s2, ']');
					if (p) {
						*p = '\0';
						// do tie now
						if (m_evtMgr.evtMgrVars().hasVariable(s1)) m_evtMgr.evtMgrVars().tie(std::string(s1), std::string(s2));
						m_curiVars.tie(std::string(s1), std::string(s2));
						status = true;
					}
				}
			}
		}
		delete [] buffer;
	}
	else if (_STRNICMP_("Show Configurations", token.c_str()) == 0) {
		try {
			if      (_STRNICMP_("std::cout", param.c_str()) == 0) m_equipmentSettings.showInformation(std::cout, std::string("    "));
			else if (_STRNICMP_("std::cerr", param.c_str()) == 0) m_equipmentSettings.showInformation(std::cerr, std::string("    "));
			else {
				//				Put file stream in here later.
			}
		} catch (...) {status = false;}
	}
	else if (_STRNICMP_("Show All SetS/GetS Settings", token.c_str()) == 0) {
		try { // m_curiVars
			if      (_STRNICMP_("std::cout", param.c_str()) == 0) showAllGetSetVariables(std::cout, "    ");
			else if (_STRNICMP_("std::cerr", param.c_str()) == 0) showAllGetSetVariables(std::cerr,  "    ");
			else {
				//				Put file stream in here later.
			}
		} catch (...) {status = false;}
	}

	else if (_STRNICMP_("End Lot", token.c_str()) == 0) {
		if (m_evtMgr.inLot()) m_nextForcedCondition = END_LOT_CONDITION;
		// invoke(status, "suspend");
		if (_STRNICMP_("wait_end_DUT_test", param.c_str()) != 0) {
			//			endActiveTests(std::string("ErrorBin"));
			//		}
			//		else if (_STRNICMP_("Bin To ErrorBin", param.c_str()) != 0) {
			if (m_siteControl.sitesTesting()) {
				endActiveTests(std::string("ErrorBin"));
			}
			curi::plugins::equipment *ctrl = NULL;
			try {
				if (NULL != m_equipmentSettings.getEquipment()) {
					ctrl = m_equipmentSettings.getEquipment()->getController();
				}
			} catch (...) {}
			if (ctrl) m_evtMgr.endLot(ctrl, m_interfaceAccess);
			m_nextForcedCondition = NO_SPECIFIC_CONDITION;
		}
		m_evtMgr.autoTestStartCalled(false);
	}
	else if (_STRNICMP_("Next Condition", token.c_str()) == 0) {
		if (_STRNICMP_("End Lot", param.c_str()) == 0) {
			if (m_evtMgr.inLot()) m_nextForcedCondition = END_LOT_CONDITION;
		}
		else if (_STRNICMP_("End Map", param.c_str()) == 0) {
			if (m_evtMgr.inMap()) m_nextForcedCondition = END_MAP_CONDITION;
		}
		else if (_STRNICMP_("Index Device", param.c_str()) == 0) m_nextForcedCondition = INDEX_DEVICE_CONDITION;
		else m_nextForcedCondition = NO_SPECIFIC_CONDITION;
	}
	else if (_STRNICMP_("DO FORCE SOT", token.c_str()) == 0) {
		status = m_siteControl.forceSiteStart(param, m_evtMgr, (*m_equipmentController), m_interfaceAccess);
	}
	else if (_STRNICMP_("continue lot", token.c_str()) == 0) {
		status = m_evtMgr.continueLot(param, m_equipmentController, m_interfaceAccess);
	}
	else if (_STRNICMP_("continue sublot", token.c_str()) == 0) {
		status = m_evtMgr.continueSubLot(param, m_equipmentController, m_interfaceAccess);
	}
	else if (_STRNICMP_("continue map", token.c_str()) == 0) {
		status = m_evtMgr.continueMap(param, m_equipmentController, m_interfaceAccess);
	}
	else if (_STRNICMP_("oneshot", token.c_str()) == 0) {
		status = true;
		if ( m_siteControl.sitesTesting()) status = false;
		if (m_manualSites.size() > 0) m_manualSites.clear();
		if ((param.length() > 1) && (_STRNICMP_("all sites", param.c_str()) != 0)) {
			std::string str(param);
			std::string::iterator sIter;
			for (sIter = str.begin(); sIter != str.end(); sIter++) {
				if (*sIter == ':') *sIter = ' ';
				else if (*sIter == ',') *sIter = ' ';
				else if (*sIter == ';') *sIter = ' ';
			}
			std::istringstream l_is(str);
			#if (defined(WINDOWS_CURI))
			int l_mSite = -1;
			#else
			int32_t l_mSite = -1;
			#endif
			while (!l_is.eof()) {
				l_is >> l_mSite;
				if (!l_is.fail()) m_manualSites.push_back(l_mSite);
			}
			if (m_manualSites.size() == 0) status = false;
		}
		if (status) m_evtMgr.singleShotTestStart();
	}
	else if (_STRNICMP_("enable system event", token.c_str()) == 0) {
		if (param.length() > 1) {
			enableEvents(param, m_supportedEventApi, false);
		}
	}
	else if (_STRNICMP_("enable event", token.c_str()) == 0) {
		if (param.length() > 1) {
			enableEvents(param, m_supportedUserHookEventApi, true);
		}
	}
	else if (_STRNICMP_("start poll", token.c_str()) == 0) {
		if (param.length() > 1) {
			status = m_evtMgr.startPoll(param);
		}
		else status = false;
	}
	else if (_STRNICMP_("clear poll", token.c_str()) == 0) {
		if (param.length() > 1) {
			status = m_evtMgr.clearPoll(param);
		}
		else status = false;
	}
	else if (_STRNICMP_("delete poll", token.c_str()) == 0) {
		if (param.length() > 1) {
			status = m_evtMgr.deletePoll(param);
		}
		else status = false;
	}
	else if (_STRNICMP_("Test Start", token.c_str()) == 0) {
		bool enable = true;
		bool doAll = false;
		if (param.length() > 1) {
			if (_STRNICMP_("Enable All", param.c_str()) == 0) { enable = true; doAll = true; }
			else if (_STRNICMP_("Enable", param.c_str()) == 0) enable = true;
			else if (_STRNICMP_("Disable All", param.c_str()) == 0) { enable = false; doAll = true; }
			else if (_STRNICMP_("Disable", param.c_str()) == 0) enable = false;
		}
		m_siteControl.userTestStart(enable, doAll);
	}

	else if (_STRNICMP_("Equipment Command", token.c_str()) == 0) {
		status = m_equipmentSettings.equipInvoke(tokenVec, param, true);
	}
#if 0
	else if (tokenVec.size() > 1) { // This will be moved up later.
		if (_STRNICMP_("Equipment Command", tokenVec[1].c_str()) == 0) {
			status = m_equipmentSettings.equipInvoke(tokenVec, param); 
		}
		else status = m_equipmentSettings.commInvoke(tokenVec, param);
	}
	else if (m_equipmentSettings.isEquipment(token)) {
		status = useEquipment(token);
	}
#endif
	else { status = m_equipmentSettings.commInvoke(tokenVec, param); }
	// Else pass token/parameter onto interface equipment for execution

	// return getCommandSequence(); Process cmd stack is changed, make sure we do not get double entry here.
	return m_emptyCommandSequence;
}


const commandSequence& cmos_curi::invoke(bool& status, const std::string& token, const std::string& param, CURI_LONG site) throw (CMOS_CURI_shutdown)
{
	return invoke(status, token, param);
}

const commandSequence& cmos_curi::invoke(bool& status, const std::string& token, const i2iMap & siteMap) throw (CMOS_CURI_shutdown)
{
	return invoke(status, token);
}

const commandSequence& cmos_curi::invoke(bool& status, const std::string& token, const std::string& param, const i2iMap & siteMap) throw (CMOS_CURI_shutdown)
{
	return invoke(status, token, param);
}


bool cmos_curi::prepSitesReady(void)
{
    // let getSitesReady decide if to call into the robot based on the lockForPoll flag
    // instead of lockForPoll blocking/allowing getSitesReady.
    if (m_siteControl.waitingForBins()) return false;
	m_siteControl.allowEquipmentPolling(!getSitesReady(m_siteControl.lockForPoll()));

	return m_siteControl.checkForStart();
}

bool cmos_curi::hookCommand(const std::string& command, const std::string& param1, CURI_ULONG param2, bool param3)
{
	return m_evtMgr.hookCommand(command, param1, param2, param3);
}

bool cmos_curi::userState(const std::string& stateStr, const std::string& stateInfo, CURI_LONG stateMajorKey,CURI_LONG stateMinorKey)
{
	return m_evtMgr.currentStateChange(stateStr, stateInfo, true, stateMajorKey, stateMinorKey);
}

bool cmos_curi::createPoll(const std::string& pollReference, const std::string& pollStr, CURI_LONG pollID, std::string& pollReply, CURI_ULONG approxTime_ms)
{

	return m_evtMgr.createPoll(pollReference, pollStr, pollID, pollReply, approxTime_ms);
}

bool cmos_curi::createPoll(const std::string& pollReference, const std::string& pollStr, CURI_LONG pollID, CURI_ULONG approxTime_ms)
{

	return m_evtMgr.createPoll(pollReference, pollStr, pollID, approxTime_ms);
}

bool cmos_curi::userError(const std::string& errMsg, CURI_LONG code, const std::string& codeStr, const std::vector<std::string>& options, bool triggerAlarm)
{
	return m_evtMgr.userErrorChange(errMsg, code, codeStr, options, triggerAlarm);
}

bool cmos_curi::userErrorResponse(const std::vector<CURI_LONG>& vLong, const std::vector<std::string>& vString)
{
	return m_evtMgr.userErrorResponseChange(vLong,vString);
}

bool cmos_curi::getSitesReadyForTest(i2iMap& sitesReady)
{
    if ((m_isPausing || m_autoTestPaused) && (m_siteControl.sitesAvailableForTest() == false)) { // this check needs to go gatekeeper, quick hack to verify logic
		_SLEEP_MSEC_(1); // prevent cpu hog
		return false;
	}
	return m_siteControl.getSitesAvailableForTest(sitesReady);
}

//const commandSequence& cmos_curi::getSitesReady(i2iMap &DEPRICATED_PARAMETER) throw (CMOS_CURI_exception &)
bool cmos_curi::getSitesReady(bool pollingAllowed)
{
	//	Lock theInterface(m_interfaceAccess);

	static CMOS_CURI_exception e("getSitesReady", __FILE__, __LINE__);
	//	DEPRICATED_PARAMETER.clear(); // Just to be sure
	if (m_isPausing) return false; // m_emptyCommandSequence;


	if (m_evtMgr.autoTestStartCalled() && !m_evtMgr.autoTestStarted()) {
        if (!pollingAllowed) return false;
		try {
			LockIt commLock(m_interfaceAccess);
			bool b = m_equipmentController->StartAutoTest();
			if (b) m_evtMgr.autoTestStarted(true);
			else return false;
		}
		catch (...) {}
	}

	bool haveDevices = false;
	InterfaceControlEvent evt = NOT_SUPPORTED;

	if (!m_evtMgr.singleShotTest()) {
		if (!m_evtMgr.haveEquipment() || !m_evtMgr.autoTestStarted() ||	m_delayedStartSignal ||
			(m_siteControl.sitesTesting())
			) { // Equipment must be started first, eh :)
				//			if (getCommandSequence().size() > 0) return getCommandSequence();
				//			else { e.errorType(false, NO_SITES_AVAILABLE); throw e; }
				// return getCommandSequence(); Process cmd stack is changed, make sure we do not get double entry here.
				return false; // m_emptyCommandSequence;
		}

		// Quick check for alarms first.

		if (!alarmControl().allowedToTest()) return false; // m_emptyCommandSequence;

		if (m_isResuming) {
			m_evtMgr.currentStateChange("Resumed", "", m_isResuming);
			m_isResuming = false;
            haveDevices = m_siteControl.sitesAvailableForTest();
            if (haveDevices) {
                pollingAllowed = false;
                evt = START_DEVICE;
            }
		}
	}

	if (!m_autoTestPaused && !m_evtMgr.singleShotTest() && (m_nextForcedCondition == NO_SPECIFIC_CONDITION)) {
		try {
			LockIt commLock(m_interfaceAccess);
			if (m_siteControl.isForceSot(true)) { haveDevices = true; evt = START_DEVICE; }
			else {
				bool testSitesReady = (pollingAllowed && !m_evtMgr.getCommandStack().blockStart());
				if (testSitesReady) {
					haveDevices = m_equipmentController->GetSitesReady(m_siteControl.equipmentSitesAvailable(), evt);
					if (haveDevices) { 
						haveDevices = m_siteControl.removeUnsupportedEquipmentSites();
					}
				}
			}
		}
		catch (...) {return false; }
	}
	else {
		if (m_evtMgr.singleShotTest()) {
			if (m_manualSites.size() > 0) {
				for (size_t mSites = 0; mSites < m_manualSites.size(); mSites++) {
					m_siteControl.equipmentSitesAvailable()[m_manualSites[mSites]] = 1;
				}
			}
			else { // all sites
				CURI_LONG eSites = m_siteControl.sitesSupported();
				for (CURI_LONG mSites = 0; mSites < eSites; mSites++) {
					m_siteControl.equipmentSitesAvailable()[mSites] = 1;
				}
			}
			evt = MANUAL_START_DEVICE;
			haveDevices = true;
			m_manualSites.clear();

		}
		else if (m_nextForcedCondition == END_MAP_CONDITION) evt = END_MAP;
		else if (m_nextForcedCondition == END_LOT_CONDITION) {
			if (m_autoTestPaused) {
				m_evtMgr.currentStateChange("Resumed", "", true);
			}
			m_isPausing = false;
			m_isResuming = false;
			m_autoTestPaused = false;
			evt = END_LOT;
		}
		else if (m_nextForcedCondition == INDEX_DEVICE_CONDITION) {
			bool doNormal = true;
			try {
				const std::string& lookup = get("AutoIndexDUT"); // This will throw if it does not exist.
				if (lookup.compare("false") == 0) {
					doNormal = m_evtMgr.getInterface()->onRobotCondition("AutoIndexDUT");
				}
			} catch (...) {} // get failed, so do normal condition.

			if (doNormal) {	try { m_equipmentController->index(true); }	catch (...) {}	}
		}		
		m_nextForcedCondition = NO_SPECIFIC_CONDITION;
	}

	// GIL neet to check for lot/wafer/sublot start before going to process stack.

	if (evt == END_MAP) {
		bool doNormal = true;

		try {
			const std::string& lookup = get("AutoUnloadMap"); // This will throw if it does not exist.
			if (lookup.compare("false") == 0) {
				doNormal = m_evtMgr.getInterface()->onRobotCondition("AutoUnloadMap");
			}
			if (!doNormal) evt = NOT_SUPPORTED; // Stops the testToEvent function generating callbacks
		} catch (...) {} // get failed, so do normal condition.
	}
	else if (evt == END_LOT) {
		bool doNormal = true;

		try {
			const std::string& lookup = get("AutoEndLot"); // This will throw if it does not exist.
			if (lookup.compare("false") == 0) {
				doNormal = m_evtMgr.getInterface()->onRobotCondition("AutoEndLot");
			}
			if (!doNormal) evt = NOT_SUPPORTED; // Stops the testToEvent function generating callbacks
		} catch (...) {} // get failed, so do normal condition.
	}


	m_evtMgr.testToEvent(evt, m_equipmentController, m_interfaceAccess);

	if (m_evtMgr.testingAllowed()) {
		bool doTest = m_siteControl.updateActiveSites(haveDevices, m_evtMgr, (*m_equipmentController), m_interfaceAccess);
		if (doTest) {
		    set("TestStartFromRobot", 1);  // set token so test program can tell if start came from CURI.
		}
		if (haveDevices && !doTest) { // all devices went to the binner?
			binInfoArray bi;
			setEndTest(bi, false);
			m_siteControl.clearCollectedBins();
			haveDevices = false;
		}
	}

	// return getCommandSequence(); Process cmd stack is changed, make sure we do not get double entry here.
	return haveDevices;
	//	return m_emptyCommandSequence;
}

const i2iMap& cmos_curi::getSitesTesting(i2iMap& testingSites)
{
	//	Lock theInterface(m_interfaceAccess);

	static i2iMap l_badArray;
	if (!m_siteControl.getSitesTesting(testingSites)) return l_badArray;
	return testingSites;
}


const commandSequence& cmos_curi::testingSites(const i2iMap & siteMap)
{
	//	Lock theInterface(m_interfaceAccess);
	if (!m_evtMgr.testingAllowed()) return  m_emptyCommandSequence; // Replaced getCommandSequence()

	bool ok = true;

	if (!m_evtMgr.singleShotTest()) {
		try {
			LockIt commLock(m_interfaceAccess);
			i2iMap l_siteMap;
			i2iMap::const_iterator iter;
			for (iter = siteMap.begin(); iter != siteMap.end(); iter++) {
				l_siteMap[iter->first] = (int) m_siteControl.getEquipmentSite((CURI_LONG)iter->second);
			}

			if (NULL != m_equipmentController) ok = m_equipmentController->onTestingSites(l_siteMap);
			else ok = false;
		} catch (...) { ok = false; }
	}

	if (ok) {
		m_siteControl.sitesTesting(m_evtMgr, siteMap);
		m_delayedStartSignal = false;
	}
	else { // Alarm because the equipment reported that it could not start testing.
		m_alarmControl.setAlarm(true, false, "SYSTEM", "START TEST", "Equipment Unable to Start Testing", currentEquipment());
	}
	// return getCommandSequence(); Process cmd stack is changed, make sure we do not get double entry here.
	return m_emptyCommandSequence;
}

const commandSequence& cmos_curi::testingSite(CURI_LONG site, CURI_LONG serialNumber)
{
	//	Lock theInterface(m_interfaceAccess);
	if (!m_evtMgr.testingAllowed()) return m_emptyCommandSequence; // Replaced getCommandSequence()

	bool ok = true;

	if (!m_evtMgr.singleShotTest()) {
		try {
			LockIt commLock(m_interfaceAccess);
			i2iMap l_siteMap;
			l_siteMap[0] = m_siteControl.getEquipmentSite(site);
			if (NULL != m_equipmentController) ok = m_equipmentController->onTestingSites(l_siteMap);
			else ok = false;
		} catch (...) { ok = false; }
	}

	if (ok) {
		bool b = false;
		m_siteControl.sitesTesting(m_evtMgr, site, b);
		// GIL CHECK THIS		m_siteControl.siteSerialNumber(site, serialNumber);
		m_delayedStartSignal = false;
	}
	else { // Alarm because the equipment reported that it could not start testing.
		m_alarmControl.setAlarm(true, false, "SYSTEM", "START TEST", "Equipment Unable to Start Testing", currentEquipment());
	}

	// return getCommandSequence(); Process cmd stack is changed, make sure we do not get double entry here.
	return m_emptyCommandSequence;
}

// We have 2 setEndTest functions, these should be merged to prevent coding errors introduced by changes in one, but not the
// other.
const commandSequence& cmos_curi::setEndTest(const binInfoArray & bins, bool endMissing)
{
	// std::cerr << "EndTest: info array size" << bins.size();
	//	Lock theInterface(m_interfaceAccess);
	//	if (!testingAllowed()) return getCommandSequence();


	bool allCompleted = m_siteControl.EndTest(m_evtMgr, bins, endMissing);

	bool passIdx = true;
	if (allCompleted) {
		LockIt commLock(m_interfaceAccess);
		set("TestStartFromRobot", 0);  // reset token so test program can tell if start came from CURI.
		try { m_siteControl.BinOut(m_evtMgr, (*m_equipmentController), (NULL != m_equipmentController), passIdx, m_evtMgr.singleShotTest()); }
		catch (...) {}

		if (m_isPausing == true) {
			m_autoTestPaused = true; 
			m_isPausing = false;
			m_isResuming = false;
			m_evtMgr.currentStateChange("Suspended");
		}
		bool doNormal = true;


		if (NULL != m_equipmentController) {
			try {
				const std::string& lookup = get("AutoIndexDUT"); // This will throw if it does not exist.
				if (lookup.compare("false") == 0) {
					doNormal = m_evtMgr.getInterface()->onRobotCondition("AutoIndexDUT");
				}
			} catch (...) {} // get failed, so do normal condition.

			if (doNormal) {
				try { if (NULL != m_equipmentController) m_equipmentController->index(passIdx); }
				catch (...) {}
			}
		}
		// Reset retest Flag now, this is after the indexing so the user can check it as needed.
		m_siteControl.resetResetFlag();
	}

	// return getCommandSequence(); Process cmd stack is changed, make sure we do not get double entry here.
	return m_emptyCommandSequence;
}

// We have 2 setEndTest functions, these should be merged to prevent coding errors introduced by changes in one, but not the
// other.

const commandSequence& cmos_curi::setEndTest(CURI_LONG site, endTestStatus status, CURI_LONG softBin, CURI_LONG hardBin, bool retest, const std::string& softBinID, const std::string& hardBinID)
{
	//	Lock theInterface(m_interfaceAccess);
	//	if (!testingAllowed()) return getCommandSequence();


	//	bool allCompleted = m_siteControl.EndTest(:commandEventManager, site, status, softBin, hardBin, retest, softBinID, hardBinID);
	bool allCompleted = m_siteControl.EndTest(m_evtMgr, site, status, softBin, hardBin, retest, softBinID, hardBinID);

	// std::cerr << "EndTest: " << site;
	// std::cerr << ", Hard Bin: " << hardBin;
	// std::cerr << ", Soft Bin: " << softBin;
	// std::cerr << ", All Completed: " << (allCompleted ? " Yes" : " No");
	// std::cerr << std::endl;

	bool passIdx = true;
	if (allCompleted) {
		LockIt commLock(m_interfaceAccess);
		set("TestStartFromRobot", 0);  // reset token so test program can tell if start came from CURI.
		try { m_siteControl.BinOut(m_evtMgr, (*m_equipmentController), (NULL != m_equipmentController), passIdx, m_evtMgr.singleShotTest()); }
		catch (...) {}

		if (m_isPausing == true) {
			m_autoTestPaused = true; 
			m_isPausing = false;
			m_isResuming = false;
			m_evtMgr.currentStateChange("Suspended");
		}
		bool doNormal = true;

		try {
			const std::string& lookup = get("AutoIndexDUT"); // This will throw if it does not exist.
			if (lookup.compare("false") == 0) {
				doNormal = m_evtMgr.getInterface()->onRobotCondition("AutoIndexDUT");
			}
		} catch (...) {} // get failed, so do normal condition.

		if (doNormal) {
			try { if (NULL != m_equipmentController) m_equipmentController->index(passIdx); }
			catch (...) {}
		}
		// Reset retest Flag now, this is after the indexing so the user can check it as needed.
		m_siteControl.resetResetFlag();
	}

	// return getCommandSequence(); Process cmd stack is changed, make sure we do not get double entry here.
	return m_emptyCommandSequence;
}

const commandSequence& cmos_curi::endActiveTests(const std::string &endType)
{
	binInfoArray bi;
	setEndTest(bi, true);

	return m_emptyCommandSequence;
}


const mapInfoArray& cmos_curi::getMapCoOrdinates(mapInfoArray& mia)
{
	static i2iMap l_array;
	try {l_array.clear(); } catch (...) {}

	if (!m_siteControl.getSitesTesting(l_array) || (l_array.size() == 0 )) return mia;

	return getMapCoOrdinates(l_array, mia);
}

const mapInfoArray& cmos_curi::getMapCoOrdinates(const i2iMap & siteMap, mapInfoArray& mia)
{
	//	Lock theInterface(m_interfaceAccess);

	mia.clear();
	if (siteMap.size() < 1) return mia; // Dont even try.

	i2iMap::const_iterator iter;
	int32_t x, y, z;

	bool ok = true;
	for (iter = siteMap.begin(); iter != siteMap.end(); iter++) {
		if (!ok) break;
		try {
			if (ok) ok = m_siteControl.getSiteLocation(static_cast<int32_t>(iter->second), x, y, z);
			if (ok) mia.push_back(mapInfo(static_cast<int32_t>(iter->second), x, y, z));
		} catch (...) { ok = false; }
	}

	return mia;
}

bool cmos_curi::getMapCoOrdinates(CURI_LONG site, CURI_LONG &X, CURI_LONG &Y, CURI_LONG &Z)
{
	//	Lock theInterface(m_interfaceAccess);

	bool ok = true;
	try {
		int32_t tempX = 0, tempY = 0, tempZ = 0;
		ok = m_siteControl.getSiteLocation(static_cast<int32_t>(site), tempX, tempY, tempZ);
		X = tempX;
		Y = tempY;
		Z = tempZ;
	} catch (...) { ok = false; }

	return ok;
}

void cmos_curi::showAllGetSetVariables(std::ostream& output, const std::string& indentor)
{
	//	Lock theInterface(m_interfaceAccess);

	try {
		m_evtMgr.evtMgrVars().showVariables(output, indentor);
		m_curiVars.showVariables(output, indentor);
		m_equipmentSettings.showAllVariables(output, indentor);
	} catch (...) {}
}

bool cmos_curi::indexToZ(CURI_LONG X, CURI_LONG Y, CURI_LONG Z, CURI_LONG site)
{
	//	Lock theInterface(m_interfaceAccess);
	static CMOS_CURI_exception e("indexToZ", __FILE__, __LINE__);

	if (!m_evtMgr.haveEquipment() || (m_siteControl.sitesTesting()))
		return false;

	int32_t tempX = X, tempY = Y, tempZ = Z;
	bool leaveEarly = !m_siteControl.tranlateToSiteZero(static_cast<int32_t>(site), tempX, tempY, tempZ);
	X = tempX;
	Y = tempY;
	Z = tempZ;
	if (leaveEarly) return false;
	if (NULL == m_equipmentController) return false;

	bool ok = false;
	try { 
		LockIt commLock(m_interfaceAccess);
		ok = m_equipmentController->indexTo(X, Y, Z); 
	}
	catch (...) {}

	return ok;

}

bool cmos_curi::enableEvents(const std::string& eventStr, CURI_LONG &eventData, bool userEvent)
{ // Will need per user module distinguisher later.
	size_t l_startPos = 0, l_endPos = std::string::npos;
	CURI_LONG beforeData = eventData;
	do {
		l_endPos = eventStr.find_first_of(",;:|", l_startPos);
		size_t len = l_endPos;
		if (len != std::string::npos) len -= l_startPos;
		std::string reviewMe = eventStr.substr(l_startPos, len);
		if      (_STRNICMP_("DEVICE",                  eventStr.substr(l_startPos, len).c_str()) ==0) eventData |= EVENTS_DEVICE_CTRL;
		else if (_STRNICMP_("GROUP",                   eventStr.substr(l_startPos, len).c_str()) ==0) eventData |= EVENTS_GROUP_CTRL;
		else if (_STRNICMP_("STATE CHANGE",            eventStr.substr(l_startPos, len).c_str()) ==0) eventData |= EVENTS_ON_STATE_CHANGE;
		else if (_STRNICMP_("POLL",                    eventStr.substr(l_startPos, len).c_str()) ==0) eventData |= EVENTS_ON_POLL;
		else if (_STRNICMP_("ON_COMMAND",              eventStr.substr(l_startPos, len).c_str()) ==0) eventData |= EVENTS_ON_COMMAND;
		else if (_STRNICMP_("USER_ERRORS",             eventStr.substr(l_startPos, len).c_str()) ==0) eventData |= EVENTS_ON_USER_ERRORS;
		else if (_STRNICMP_("VALIDATE EQUIPMENT NAME", eventStr.substr(l_startPos, len).c_str()) ==0) eventData |= EVENTS_ON_VALIDATE;
		else if (_STRNICMP_("ALARMS",                  eventStr.substr(l_startPos, len).c_str()) ==0) eventData |= EVENTS_ON_ALARM;
		else if (_STRNICMP_("EXIT EVENTS",             eventStr.substr(l_startPos, len).c_str()) ==0) eventData |= EVENTS_ON_EXIT_EVENTS;
		else if (_STRNICMP_("LOG COMMUNICATIONS",       eventStr.substr(l_startPos, len).c_str()) ==0) eventData |= EVENTS_ON_LOG_COMMUNICATIONS;


		l_startPos = l_endPos;
		if (std::string::npos != l_startPos) l_startPos++;
	} while (std::string::npos != l_startPos);

	if (beforeData != eventData) {
		commandEventManager::stackElement *ivkRet = m_evtMgr.getCommandStack().getNextAvailable();
		ivkRet->cmd("STACK COMMAND");
		ivkRet->setEvent(STACK_COMMAND);
		ivkRet->referenceNumber(eventData);
		ivkRet->referenceBoolean(userEvent);
		m_evtMgr.getCommandStack().push(ivkRet);
	}
	return true;
}


curi::plugins::equipment *cmos_curi::currentEquipment(void)
{
	curi::plugins::equipment *eqCtrl = NULL;
	try {
		curi::settings::equipmentEntry *ce = m_equipmentSettings.getEquipment();
		if (NULL != ce) eqCtrl = ce->getController();
	} catch (...) {}

	return eqCtrl;
}



bool cmos_curi::commandEventProcessed(InterfaceControlEvent whichEvent, commandEventManager::stackElement *stackElem)
{

	switch (whichEvent) {
		case MODIFY_SITES_READY:
			if (m_siteControl.startIsOnlyBinning()) {
				m_siteControl.triggerGroup(m_evtMgr, true);
			}
			break;
		case START_SYNC_GROUP:
			if (m_siteControl.startIsOnlyBinning()) {
				binInfoArray emptyBinsForceCheck;
				setEndTest(emptyBinsForceCheck, false);
			}
			break;
			//        case END_SYNC_GROUP:
			//			break;
		default:;
	}
	return true;
}
