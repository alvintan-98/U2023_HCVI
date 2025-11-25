// CMOS_CURI.cpp : Defines the entry point for the DLL application.
//
// for epee usage use the define: __USING_EPEE__
//
#include "cmos_curi_internal.h"
#include "cmos_curi_interface.h"
#include <iostream>


bool isgInterfaceEntryKey::m_firstInterface = true;
isgInterfaceEntryKey::ul2EntryKey isgInterfaceEntryKey::m_l2iKey;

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
cmos_curi::cmos_curi() : m_evtMgr(m_curiVars), m_equipmentSettings(m_siteControl, m_curiVars), m_alarmControl(m_evtMgr)
{
	m_gotSarrayStr.clear();
	m_sam.clear();
	memset(&m_myTimer, 0, sizeof(_TIMEVAL_));


	m_equipmentController = NULL;
	m_miar.clear();
	m_autoTestPaused = false;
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

}

bool cmos_curi::postCreateInit(void)
{
//	commandEventManager::postCreateInit();
	resetTopLevelTies();
	m_evtMgr.postCreateInit();

	// Will pass the real class reference later, once headers have been cleaned up.
	return m_equipmentSettings.scan_settings_file();
}

//-------------------------------------------------------------------


bool cmos_curi::useEquipment(const std::string& newEquip)
{

	bool returnStatus = false;
	// Need to rework this into a single class, this equipment references the sequencing logic and not the actual dll
	if (m_evtMgr.haveEquipment()) {
		bool unknownTok = false;
		std::string curEquip = m_curiVars.get("Current Equipment", unknownTok);
		if (curEquip.length() > 0) { // only check if set.
			if (newEquip.length() > 0) {
				if (curEquip.compare(newEquip) == 0) return true; // already using it.
			}
			else {
				if (curEquip.compare(m_equipmentSettings.defaultEquipmentName()) == 0) return true;
			}

		}
		m_evtMgr.shutdownEquipment(m_equipmentSettings.getEquipment()->getController(), m_interfaceAccess);
		m_equipmentSettings.unload_equipment();
		m_equipmentController = NULL;
	}


	m_evtMgr.autoTestStarted(false);

	resetTopLevelTies();

	std::string eName = newEquip;
	if (newEquip.length() < 1) returnStatus = m_equipmentSettings.load_equipment();
	else                       returnStatus = m_equipmentSettings.load_equipment(eName);
	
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

		tieStr = "Equipment Sets Map ID";
		linkStr = accessName + ":" + tieStr;
		m_curiVars.tie(linkStr, tieStr);

		tieStr = "Equipment Sets SubLot ID";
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

		tieStr = "Binning Mode";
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

		bool unknownToken = false;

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
			m_siteControl.getSoftBinModifier().setDefaults(sBin, sbMod, sbMin, sbMax, sbSkip);

			const std::string& hbMod = m_curiVars.get("Hard Bin Modifier", unknownToken);
			const std::string& hbMin = m_curiVars.get("Min Hard Bin", unknownToken);
			const std::string& hbMax = m_curiVars.get("Max Hard Bin", unknownToken);
			const std::string& hbSkip = m_curiVars.get("SkipHardBin", unknownToken);
			m_siteControl.getHardBinModifier().setDefaults(hBin, hbMod, hbMin, hbMax, hbSkip);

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

	return returnStatus;
}

bool cmos_curi::startEquipment(void)
{
	if (m_equipmentController == NULL) return false;
//    m_equipmentSettings.showInformation(std::cout, std::string("    ")); // GILGIL
	if (m_evtMgr.autoTestStarted()) return true; // Already setup for start test.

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
	m_isPausing = false;
	return m_evtMgr.autoTestStarted();
}

bool cmos_curi::closeEquipment(void)
{
	bool returnStatus = false;

	if (m_evtMgr.haveEquipment()) {
		m_evtMgr.shutdownEquipment(m_equipmentSettings.getEquipment()->getController(), m_interfaceAccess);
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

	m_siteControl.clearBins();

	if (resetAll) { // Change over to default equipment if reset all
		if (!m_equipmentSettings.unload_equipment()) m_evtMgr.clear(); // Clear stack if no equipment was there
	    resetTopLevelTies();
		m_evtMgr.postCreateInit();
		useEquipment(std::string("")); // Use the default if set.
	}
	else { // goto the end lot condition.
		curi::plugins::equipment *ctrl = NULL;
		try {
			ctrl = m_equipmentSettings.getEquipment()->getController();
		} catch (...) {}
		m_evtMgr.endLot(ctrl, m_interfaceAccess);
	}

	m_isPausing = false;
	m_autoTestPaused = false;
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


void cmos_curi::set(const std::string& token, long value) throw (CMOS_CURI_exception &)
{
//	Lock theInterface(m_interfaceAccess);

	static CMOS_CURI_exception e("void set(const std::string& token, long value)", __FILE__, __LINE__);


	// This now returns true/false, must pass back to main class.
	bool newToken = false, ignoreMe = false;
	findVariableReference(token, true, newToken).set(token, value, ignoreMe);

	// for the moment, just throwing based on newToken, later will and correctly redirect to evtMgr

	if (newToken) {
		e.errorType(false, NEW_TOKEN, token); throw e;
	}
}

void cmos_curi::set(const std::string& token, long value, long site) throw (CMOS_CURI_exception &)
{
//	Lock theInterface(m_interfaceAccess);

	static CMOS_CURI_exception e("void set(const std::string& token, long value, long site)", __FILE__, __LINE__);

	bool newToken = false, ignoreMe = false;
	findVariableReference(token, true, newToken).set(token, value, site, ignoreMe);

	// for the moment, just throwing based on newToken, later will and correctly redirect to evtMgr

	if (newToken) {
		e.errorType(false, NEW_TOKEN, token); throw e;
	}
}

void cmos_curi::set(const std::string& token, long value, const i2iMap & siteMap) throw (CMOS_CURI_exception &)
{
//	Lock theInterface(m_interfaceAccess);

	static CMOS_CURI_exception e("void set(const std::string& token, long value, i2iMap & siteMap)", __FILE__, __LINE__);

	bool newToken = false, ignoreMe = false;
	findVariableReference(token, true, newToken).set(token, value, siteMap, ignoreMe);

	// for the moment, just throwing based on newToken, later will and correctly redirect to evtMgr

	if (newToken) {
		e.errorType(false, NEW_TOKEN, token); throw e;
	}

}


void cmos_curi::set(const std::string& token, const std::string&  value) throw (CMOS_CURI_exception &)
{
//	Lock theInterface(m_interfaceAccess);

	static CMOS_CURI_exception e("void set(const std::string& token, const std::string&  value)", __FILE__, __LINE__);

	// This now returns true/false, must pass back to main class.
	bool newToken = false, ignoreMe = false;
	
	findVariableReference(token, true, newToken).set(token, value, ignoreMe);

	// for the moment, just throwing based on newToken, later will and correctly redirect to evtMgr

	if (newToken) {
		e.errorType(false, NEW_TOKEN, token); throw e;
	}

}

void cmos_curi::set(const std::string& token, const std::string&  value, long site) throw (CMOS_CURI_exception &)
{
//	Lock theInterface(m_interfaceAccess);

	static CMOS_CURI_exception e("set(const std::string& token, const std::string&  value, long site)", __FILE__, __LINE__);

	bool newToken = false, ignoreMe = false;
	findVariableReference(token, true, newToken).set(token, value, site, ignoreMe);

	// for the moment, just throwing based on newToken, later will and correctly redirect to evtMgr

	if (newToken) {
		e.errorType(false, NEW_TOKEN, token); throw e;
	}

}


void cmos_curi::set(const std::string& token, const std::string&  value, const i2iMap & siteMap) throw (CMOS_CURI_exception &)
{
//	Lock theInterface(m_interfaceAccess);

	static CMOS_CURI_exception e("void set(const std::string& token, const std::string&  value, i2iMap & siteMap)", __FILE__, __LINE__);

	bool newToken = false, ignoreMe = false;
	findVariableReference(token, true, newToken).set(token, value, siteMap, ignoreMe);

	// for the moment, just throwing based on newToken, later will and correctly redirect to evtMgr

	if (newToken) {
		e.errorType(false, NEW_TOKEN, token); throw e;
	}

}

const std::string& cmos_curi::get(const std::string& token) throw (CMOS_CURI_exception &)
{
//	Lock theInterface(m_interfaceAccess);

	static CMOS_CURI_exception e("const std::string& get(const std::string& token)", __FILE__, __LINE__);

	bool unknownToken = true;
	const std::string& retStr = m_curiVars.get(token, unknownToken);

	if (unknownToken) {
		e.errorType(false, UNKNOWN_TOKEN); throw e;
	}

	return retStr;

}

const std::string& cmos_curi::get(const std::string& token, int site) throw (CMOS_CURI_exception &)
{
//	Lock theInterface(m_interfaceAccess);

	static CMOS_CURI_exception e("const std::string& get(const std::string& token, int site)", __FILE__, __LINE__);

	bool unknownToken = true;
	const std::string& retStr = m_curiVars.get(token, site, unknownToken);

	if (unknownToken) {
		e.errorType(false, UNKNOWN_TOKEN); throw e;
	}

	return retStr;

}

const int2Str& cmos_curi::get(const std::string& token, const i2iMap & siteMap) throw (CMOS_CURI_exception &)
{
//	Lock theInterface(m_interfaceAccess);

	static CMOS_CURI_exception e("const int2Str& get_array(const std::string& token, const i2iMap & siteMap)", __FILE__, __LINE__);

	bool unknownToken = true;
	const int2Str& retStrs = m_curiVars.get(token, siteMap, unknownToken);

	if (unknownToken) {
		e.errorType(false, UNKNOWN_TOKEN); throw e;
	}

	return retStrs;

}

const int2Str& cmos_curi::get_allSites(const std::string& token) throw (CMOS_CURI_exception &)
{
//	Lock theInterface(m_interfaceAccess);

	static CMOS_CURI_exception e("const int2Str& get_array(const std::string& token)", __FILE__, __LINE__);

	bool unknownToken = true;
	const int2Str& retStrs = m_curiVars.getAllSites(token, unknownToken);

	if (unknownToken) {
		e.errorType(false, UNKNOWN_TOKEN); throw e;
	}

	return retStrs;

}

const strArray& cmos_curi::getSarray(const std::string& token) throw (CMOS_CURI_exception &)
{
//	Lock theInterface(m_interfaceAccess);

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

const strArray& cmos_curi::getSarray(const std::string& token, long site) throw (CMOS_CURI_exception &)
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

const commandSequence& cmos_curi::invoke(bool& status, const std::string& token) throw (CMOS_CURI_shutdown)
{
//	Lock theInterface(m_interfaceAccess);

	static CMOS_CURI_exception e("const commandSequence& invoke(const std::string& token)", __FILE__, __LINE__);
//	static CMOS_CURI_invoke ie("const commandSequence& invoke(const std::string& token)", __FILE__, __LINE__);


	if (_STRNICMP_("init", token.c_str()) == 0) {
		status = init(false);
	}
	else if (_STRNICMP_("Start Timer", token.c_str()) == 0) {
		m_curiTimer.start();
	}
	else if (_STRNICMP_("start", token.c_str()) == 0) {
		m_isPausing = false;
		m_autoTestPaused = false;
		status = startEquipment();
	}
	else if (_STRNICMP_("WaitForBins", token.c_str()) == 0) {
		m_siteControl.waitForBins();
	}
	else if (_STRNICMP_("suspend", token.c_str()) == 0) {
		if (m_evtMgr.autoTestStarted()) {
			if (m_siteControl.sitesTesting()) m_isPausing = true;
			else m_autoTestPaused = true;
		}
		else status = true; // If test is not started, then already suspended.
	}
	else if (_STRNICMP_("resume", token.c_str()) == 0) {
		if (m_evtMgr.autoTestStarted()) {
			m_isPausing = false;
			m_autoTestPaused = false;
		}
		else status = startEquipment(); // Just try starting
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
	else if (_STRNICMP_("Show All SetS/GetS Settings", token.c_str()) == 0) {
		showAllGetSetVariables(std::cout, "    ");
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
	

	else if (_STRNICMP_("quit", token.c_str()) == 0) {
	    if (m_siteControl.sitesTesting()) {
            endActiveTests(std::string("ErrorBin"));
        }

		curi::plugins::equipment *ctrl = NULL;
		try {
			ctrl = m_equipmentSettings.getEquipment()->getController();
		} catch (...) {status = false;}
		m_evtMgr.endLot(ctrl, m_interfaceAccess);

		status = closeEquipment();

//		try {
//			m_equipmentSettings.showInformation(std::cout, std::string(" ** ")); // GILGIL
//		} catch (...) {}

	}

	else if (_STRNICMP_("End Lot", token.c_str()) == 0) {
	    if (m_siteControl.sitesTesting()) {
            endActiveTests(std::string("ErrorBin"));
        }
		curi::plugins::equipment *ctrl = NULL;
		try {
			ctrl = m_equipmentSettings.getEquipment()->getController();
		} catch (...) {}
		m_evtMgr.endLot(ctrl, m_interfaceAccess);
	}
	

	else if (_STRNICMP_("Shutdown Server", token.c_str()) == 0) {
		status = closeEquipment();
//		CMOS_CURI_shutdown s;
//		throw s;

	}
	else if (m_equipmentSettings.isEquipment(token)) {
		status = useEquipment(token);
	}
	else { status = m_equipmentSettings.commInvoke(token, std::string("")); }


	// return getCommandSequence(); Process cmd stack is changed, make sure we do not get double entry here.
	return m_emptyCommandSequence;

}

const commandSequence& cmos_curi::invoke(bool& status, const std::string& token, long site) throw (CMOS_CURI_shutdown)
{
	char buf[256];
	sprintf(buf, "[SITE:%ld]", site);
	// Pass to the parameter list invoke.
	return invoke(status, token, std::string(buf));
}


const commandSequence& cmos_curi::invoke(bool& status, const std::string& token, const std::string& param) throw (CMOS_CURI_shutdown)
{
//	Lock theInterface(m_interfaceAccess);

    char buf[256];

	if (_STRNICMP_("init", token.c_str()) == 0) {
		status = init(((_STRNICMP_("reset", param.c_str()) == 0) ? true : false));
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
		delete buffer;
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
		if (_STRNICMP_("wait_end_DUT_test", param.c_str()) == 0) {
			invoke(status, "suspend");
			m_siteControl.waitForBins();
		}
		invoke(status, token); // Send the EndLot on.
	}
	else if (_STRNICMP_("Next Condition", token.c_str()) == 0) {
		if (_STRNICMP_("End Lot", param.c_str()) == 0) m_nextForcedCondition = END_LOT_CONDITION;
		else if (_STRNICMP_("End Map", param.c_str()) == 0) m_nextForcedCondition = END_MAP_CONDITION;
		else if (_STRNICMP_("Index Device", param.c_str()) == 0) m_nextForcedCondition = INDEX_DEVICE_CONDITION;
		else m_nextForcedCondition = NO_SPECIFIC_CONDITION;
	}
	else if (_STRNICMP_("DO FORCE SOT", token.c_str()) == 0) {
		status = m_siteControl.forceSiteStart(param);
	}
	else if (m_equipmentSettings.isEquipment(token)) {
		status = useEquipment(token);
	}
	else { status = m_equipmentSettings.commInvoke(token, param); }
	// Else pass token/parameter onto interface equipment for execution

	// return getCommandSequence(); Process cmd stack is changed, make sure we do not get double entry here.
	return m_emptyCommandSequence;
}


const commandSequence& cmos_curi::invoke(bool& status, const std::string& token, const std::string& param, long site) throw (CMOS_CURI_shutdown)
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
	if (m_siteControl.inModifySitesReady()) return true; // let the command stack process any data.

	getSitesReady();

// Returning true will cause the command stack to be processed.
	return true; 
}


const i2iMap& cmos_curi::getSitesReadyForTest(void)
{
	return m_siteControl.getSitesAvailableForTest();
}

//const commandSequence& cmos_curi::getSitesReady(i2iMap &DEPRICATED_PARAMETER) throw (CMOS_CURI_exception &)
bool cmos_curi::getSitesReady(void)
{
//	Lock theInterface(m_interfaceAccess);

	static CMOS_CURI_exception e("getSitesReady", __FILE__, __LINE__);
//	DEPRICATED_PARAMETER.clear(); // Just to be sure
	if (m_isPausing) return false; // m_emptyCommandSequence;

	if (m_evtMgr.autoTestStartCalled() && !m_evtMgr.autoTestStarted()) {
		try {
			LockIt commLock(m_interfaceAccess);
			bool b = m_equipmentController->StartAutoTest();
			if (b) m_evtMgr.autoTestStarted(true);
		}
		catch (...) {}
	}

	if (!m_evtMgr.haveEquipment() || m_autoTestPaused || !m_evtMgr.autoTestStarted() || 	m_delayedStartSignal ||
		(m_siteControl.sitesTesting())
		) { // Equipment must be started first, eh :)
//			if (getCommandSequence().size() > 0) return getCommandSequence();
//			else { e.errorType(false, NO_SITES_AVAILABLE); throw e; }
			// return getCommandSequence(); Process cmd stack is changed, make sure we do not get double entry here.
			return false; // m_emptyCommandSequence;
	}

	m_siteControl.clearEquipmentSitesAvailable();

	// Quick check for alarms first.

	if (!alarmControl().allowedToTest()) return false; // m_emptyCommandSequence;

	InterfaceControlEvent evt = NOT_SUPPORTED;

	bool haveDevices = false;
	if (m_nextForcedCondition == NO_SPECIFIC_CONDITION) {
		try {
			LockIt commLock(m_interfaceAccess);
			bool testSitesReady = true; // m_equipmentController->queryForEvent(evt);
			// if (testSitesReady) if ((evt == 
			if (testSitesReady) {
				haveDevices = m_equipmentController->GetSitesReady(m_siteControl.equipmentSitesAvailable(), evt);
				if (!haveDevices && (evt == NOT_SUPPORTED)) {
					if ((haveDevices = m_siteControl.activateForceSiteStart())) evt = START_DEVICE;
				} else m_siteControl.clearForceSiteStart();
			}
		}
		catch (...) {return false; } // m_emptyCommandSequence; } // Replaced getCommandSequence()
	}
	else {
		if (m_nextForcedCondition == END_MAP_CONDITION) evt = END_MAP;
		else if (m_nextForcedCondition == END_LOT_CONDITION) evt = END_LOT;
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
		m_siteControl.updateActiveSites(haveDevices, m_evtMgr, (*m_equipmentController), m_interfaceAccess);
	}

	// return getCommandSequence(); Process cmd stack is changed, make sure we do not get double entry here.
	return haveDevices;
//	return m_emptyCommandSequence;
}

const i2iMap& cmos_curi::getSitesTesting(void)
{
//	Lock theInterface(m_interfaceAccess);

    return m_siteControl.getSitesTesting();
}


const commandSequence& cmos_curi::testingSites(const i2iMap & siteMap)
{
//	Lock theInterface(m_interfaceAccess);
	if (!m_evtMgr.testingAllowed()) return  m_emptyCommandSequence; // Replaced getCommandSequence()

	bool ok = true;

	try {
		LockIt commLock(m_interfaceAccess);
		if (NULL != m_equipmentController) ok = m_equipmentController->onTestingSites(siteMap);
		else ok = false;
	} catch (...) { ok = false; }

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

const commandSequence& cmos_curi::testingSite(long site, long serialNumber)
{
//	Lock theInterface(m_interfaceAccess);
	if (!m_evtMgr.testingAllowed()) return m_emptyCommandSequence; // Replaced getCommandSequence()

	bool ok = true;

	try {
		LockIt commLock(m_interfaceAccess);
		i2iMap l_siteMap;
		l_siteMap[0] = site;
		if (NULL != m_equipmentController) ok = m_equipmentController->onTestingSites(l_siteMap);
		else ok = false;
	} catch (...) { ok = false; }

	if (ok) {
		m_siteControl.sitesTesting(m_evtMgr, site);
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
const commandSequence& cmos_curi::setEndTest(const binInfoArray & bins)
{
//	Lock theInterface(m_interfaceAccess);
//	if (!testingAllowed()) return getCommandSequence();


	bool allCompleted = m_siteControl.EndTest(m_evtMgr, bins);

	bool passIdx = true;
	if (allCompleted) {
		LockIt commLock(m_interfaceAccess);
		try { m_siteControl.BinOut((*m_equipmentController), passIdx); }
		catch (...) {}

		if (m_isPausing == true) {
			m_autoTestPaused = true; 
			m_isPausing = false;
		}
		bool doNormal = true;


		try {
			const std::string& lookup = get("AutoIndexDUT"); // This will throw if it does not exist.
			if (lookup.compare("false") == 0) {
			    doNormal = m_evtMgr.getInterface()->onRobotCondition("AutoIndexDUT");
			}
		} catch (...) {} // get failed, so do normal condition.

		if (doNormal) {
			try { m_equipmentController->index(passIdx); }
			catch (...) {}
		}
		// Reset retest Flag now, this is after the indexing so the user can check it as needed.
		m_siteControl.resetResetFlag();
	}

	// return getCommandSequence(); Process cmd stack is changed, make sure we do not get double entry here.
	return m_emptyCommandSequence;
}

// We have 2 setEndTest functions, these should be merged to prevent coding errors introduced by changes in one, but not the
// other.

const commandSequence& cmos_curi::setEndTest(long site, endTestStatus status, long softBin, long hardBin, bool retest, const std::string& softBinID, const std::string& hardBinID)
{
//	Lock theInterface(m_interfaceAccess);
//	if (!testingAllowed()) return getCommandSequence();


//	bool allCompleted = m_siteControl.EndTest(:commandEventManager, site, status, softBin, hardBin, retest, softBinID, hardBinID);
    bool allCompleted = m_siteControl.EndTest(m_evtMgr, site, status, softBin, hardBin, retest, softBinID, hardBinID);

	bool passIdx = true;
	if (allCompleted) {
		LockIt commLock(m_interfaceAccess);
		try { m_siteControl.BinOut((*m_equipmentController), passIdx); }
		catch (...) {}

		if (m_isPausing == true) {
			m_autoTestPaused = true; 
			m_isPausing = false;
		}
		bool doNormal = true;

		try {
			const std::string& lookup = get("AutoIndexDUT"); // This will throw if it does not exist.
			if (lookup.compare("false") == 0) {
			    doNormal = m_evtMgr.getInterface()->onRobotCondition("AutoIndexDUT");
			}
		} catch (...) {} // get failed, so do normal condition.

		if (doNormal) {
			try { m_equipmentController->index(passIdx); }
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
	// Get a local copy of the sites still testing before shutting down any sites.
	i2iMap tSites = getSitesTesting();

	int softbin = 0;
	int hardbin = 0;
	try {
		LockIt commLock(m_interfaceAccess);
		softbin = m_equipmentController->getSoftErrorBin();
		hardbin = m_equipmentController->getHardErrorBin();
	} catch (...) {}

	i2iMap::iterator iter;

	for (iter = tSites.begin(); iter != tSites.end(); iter++) {
		setEndTest(iter->second, TEST_FAIL, softbin, hardbin, false, "ErrorBin", "ErrorBin");
	}

	// return getCommandSequence(); Process cmd stack is changed, make sure we do not get double entry here.
	return m_emptyCommandSequence;
}


const mapInfoArray& cmos_curi::getMapCoOrdinates(const i2iMap & siteMap)
{
//	Lock theInterface(m_interfaceAccess);

	m_miar.clear();
	bool ok = true;
	if (siteMap.size() < 1) return m_miar; // Dont even try.

	i2iMap::const_iterator iter;
	long x, y, z;

	for (iter = siteMap.begin(); iter != siteMap.end(); iter++) {
		if (!ok) break;
		try {
			ok = m_siteControl.getSiteLocation(iter->second, x, y, z);
			m_miar.push_back(mapInfo(iter->second, x, y, z));
		} catch (...) { ok = false; }
	}

	if (!ok) m_miar.clear();
	return m_miar;
}

bool cmos_curi::getMapCoOrdinates(long site, long &X, long &Y, long &Z)
{
//	Lock theInterface(m_interfaceAccess);

	bool ok = true;
	try {
		ok = m_siteControl.getSiteLocation(site, X, Y, Z);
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

bool cmos_curi::indexToZ(long X, long Y, long Z, long site)
{
	//	Lock theInterface(m_interfaceAccess);
	static CMOS_CURI_exception e("indexToZ", __FILE__, __LINE__);

	if (!m_evtMgr.haveEquipment() || (m_siteControl.sitesTesting())|| (!m_siteControl.tranlateToSiteZero(site, X, Y, Z)) ) return false;


	bool ok = false;
	try { 
		LockIt commLock(m_interfaceAccess);
		ok = m_equipmentController->indexTo(X, Y, Z); 
	}
	catch (...) {}

	return ok;

}


curi::plugins::equipment *cmos_curi::currentEquipment(void)
{
	curi::plugins::equipment *eqCtrl = NULL;
	try {
		eqCtrl = m_equipmentSettings.getEquipment()->getController();
	} catch (...) {}
		
	return eqCtrl;
}
