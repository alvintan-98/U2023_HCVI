#include "cmos_curi_internal.h"

#include "cmos_curi_settings_xmlParser.h"
#include "cmos_curi_settings_libraries.h"

#include <algorithm>
#include <cctype>
#include <sstream>

using namespace curi::settings;

// -------------- GLOBALS -----------------------------


// -------------- END GLOBALS -------------------------



///////////////////////////////////////////////////////////////////////////////////////


// -------------- Master Settings Class ---------------

masterSettings::masterSettings(curi::settings::siteControl& ctrl,  curi::settings::variableAccess& variables, curi::settings::CBridgeClassesApi& bApi)
//	: m_siteControl(ctrl), m_variables(variables, "Equipment Settings"), m_EmptyStr("")
	: m_siteControl(ctrl), m_variables(variables, "Master Settings Variables"), m_bridge(bApi), m_EmptyStr("")
{

	m_configFile = "";
	m_docHeader = "";
	m_scanned_xml = false;

	m_curiEquipmentList.clear();
	m_curiDirectAccessList.clear();
	// m_curiUserLibraryList.clear();
	m_curiInvokeAccessList.clear();


	m_defaultEquipment = NULL;
	m_currentEquipment = NULL;

	m_error    = 0;
	m_errorStr = "";

//	m_EmptyStr = "";

	m_StrID2Settings.clear();
}

masterSettings::~masterSettings()
{
	Str2CuriEquipment::iterator iter;
	for(iter = m_curiEquipmentList.begin(); iter != m_curiEquipmentList.end(); iter++) {
		delete (*iter).second;
	}

	Str2CuriDirectAccess::iterator iter1;
	for(iter1 = m_curiDirectAccessList.begin(); iter1 != m_curiDirectAccessList.end(); iter1++) {
		delete (*iter1).second;
	}

	Str2CuriInvokeAccess::iterator iter2;
	for(iter2 = m_curiInvokeAccessList.begin(); iter2 != m_curiInvokeAccessList.end(); iter2++) {
		delete (*iter2).second;
	}
}
bool masterSettings::scan_settings_file(void)
{
	unload_equipment(); // To be sure

	m_scanned_xml = false;
	curi::settings::xml::curiConfiguration l_curiConfiguration(m_configFile, m_docHeader);

	m_scanned_xml = l_curiConfiguration.scan();

	if (!m_scanned_xml) {
		// Put in error code and status here.
		m_error = l_curiConfiguration.errorCode(m_errorStr);
		return false;
	}
	const Str2Str& l_defSettings = l_curiConfiguration.defaultSettings();
	if (l_defSettings.size() > 0) {
		Str2Str::const_iterator iter;
		for (iter = l_defSettings.begin(); iter != l_defSettings.end(); iter++) {
			try {
				bool ignore = false;
				m_variables.set(iter->first, iter->second, ignore);
			} catch (...) {}
		}
	}

	m_configFile = l_curiConfiguration.configFile();
	m_docHeader  = l_curiConfiguration.docHeader();
	m_curiEquipmentList.clear();

	if (l_curiConfiguration.equipmentList().size() > 0) {
		xml::Str2EquipmentSettings::const_iterator iter;
		for (iter = l_curiConfiguration.equipmentList().begin(); iter != l_curiConfiguration.equipmentList().end(); iter++) {
			if (m_curiEquipmentList.find(iter->first) == m_curiEquipmentList.end()) {
			    equipmentEntry *eqPtr = NULL;
			    eqPtr = new equipmentEntry(m_siteControl, m_variables, iter->second, m_bridge);

				if (eqPtr != NULL) {
					m_curiEquipmentList[iter->first] = eqPtr;

				    directCommAccess *commsEnt = NULL;
				    if (m_curiDirectAccessList.find(iter->first) == m_curiDirectAccessList.end()) {
				        commsEnt = new directCommAccess(eqPtr->variables(), m_curiInvokeAccessList, iter->second, m_bridge);
				        m_curiDirectAccessList[iter->first] = commsEnt;
				    }
				    if (commsEnt != NULL) {
				    	eqPtr->addComms(commsEnt);
				    }
				}
			}
		}
	}

	Str2CuriEquipment::iterator defEq = m_curiEquipmentList.find(l_curiConfiguration.defaultEquipment());
    if (defEq != m_curiEquipmentList.end()) m_defaultEquipment = defEq->second;

	// Now add in direct communications.

	if (l_curiConfiguration.directAccessList().size() > 0) {
		xml::Str2DirectAccessSettings::const_iterator iter;
		for (iter = l_curiConfiguration.directAccessList().begin() ; iter != l_curiConfiguration.directAccessList().end(); iter++) {
			m_curiDirectAccessList[iter->first] = new directCommAccess(m_variables, m_curiInvokeAccessList, iter->second, m_bridge);
		}
	}

	if (l_curiConfiguration.userLibraryList().size() > 0) {
		xml::Str2UserSettings::const_iterator iter;
		for (iter = l_curiConfiguration.userLibraryList().begin() ; iter != l_curiConfiguration.userLibraryList().end(); iter++) {
			if (iter->second.ReferencesOnly()) {
				// Here we just step through the major settings and add them as variables to be accessed
				// by the Tester OS environment.
				bool newToken = false;
				m_variables.set(std::string(iter->first + std::string(":Library")), iter->second.library(), newToken);
				m_variables.set(std::string(iter->first + std::string(":Short Library Name")), iter->second.shortLibraryName(), newToken);
				m_variables.set(std::string(iter->first + std::string(":References Only")), "TRUE", newToken);
				m_variables.set(std::string(iter->first + std::string(":XML Settings")), iter->second.xmlSettings(), newToken);
				
				Str2Str::const_iterator cIter;
				for (cIter = iter->second.settings().begin(); cIter != iter->second.settings().end(); cIter++) {
					std::string token = iter->first + std::string(":") + cIter->first;
					m_variables.set(token, cIter->second, newToken);
				}
			}
			else {
				// CURRENTLY DO NOT SUPPORT CURI SIDE User Libraries, to be added.
			}
		}
	}

	return true;
}

const std::string& masterSettings::accessName(void)
{
	if (m_currentEquipment) return m_currentEquipment->accessName();
	return m_EmptyStr;
}


bool masterSettings::get_equipment_list( std::vector<std::string>& equipList, bool rescan)
{
	if (rescan || (!m_scanned_xml)) {
		scan_settings_file();
	}
	equipList.clear();

	Str2CuriEquipment::iterator iter;
	for (iter = m_curiEquipmentList.begin(); iter != m_curiEquipmentList.end(); iter++) {
		const std::string& val = iter->first;
		equipList.push_back(val);
	}
	return (equipList.size() > 0 ? true : false);
}


bool masterSettings::unload_equipment(void)
{ 
	if (!m_currentEquipment) return true; // No equuipment loaded.

	bool retVal = m_currentEquipment->unload_equipment();

	// Just remove it from this pointer, not the master list, therefore no delete needed.
	m_currentEquipment = NULL; 

	return retVal;
}

bool masterSettings::load_equipment(void)
{
	unload_equipment(); // To be sure
	if (!m_defaultEquipment) return false;

	return load_equipment(m_defaultEquipment->accessName());
}

bool masterSettings::load_equipment(const std::string& equipID)
{
	unload_equipment(); // To be sure

	Str2CuriEquipment::iterator eqItem = m_curiEquipmentList.find(equipID);

	if (eqItem == m_curiEquipmentList.end()) return false;

	bool retVal = false;

	try { 
		retVal = eqItem->second->load_equipment();
	}
	catch (...) { return false; }

	if (retVal) m_currentEquipment = eqItem->second;

	return retVal;
}

bool masterSettings::commInvoke(const std::vector<std::string>& command, const std::string& param)
{
	if (command.size() < 2) return false;

	if (_STRNICMP_("onEquipment", command[1].c_str()) == 0) return equipInvoke(command, param);

	// hack for compatibility. under development as part of "Equipment Command" logic.
	std::string cmd("");
	for (size_t idx = 0; idx < command.size(); idx++) {
		if (idx) cmd += ":";
		cmd += command[idx];
	}
	std::transform(cmd.begin(), cmd.end(), cmd.begin(), tolower);

	Str2CuriInvokeAccess::iterator iter;
	if ((iter = m_curiInvokeAccessList.find(cmd)) == m_curiInvokeAccessList.end()) return equipInvoke(command, param);

	return iter->second->doCommand(param);
}

bool masterSettings::equipInvoke(const std::vector<std::string>& command, const std::string& param, bool onCurrentEquip)
{

	// Error logic missing from class?

	m_error = 0; // Clear the error.
	m_errorStr.erase(); // clear();
	size_t cmdLoc = (onCurrentEquip ? 1 : 2);
	bool newToken;

	std::string l_result("");
	if (!equipment_loaded()) {
		l_result = "Unknown Equipment Selected:Equipment Command";
		if (command.size() >cmdLoc) l_result += ":" + command[cmdLoc];

		m_errorStr = "FAILED: No equipment loaded";
		m_error = -1;

		m_variables.set(l_result, m_errorStr, newToken);
		return false;
	}

	if (!onCurrentEquip) { // check the command vector for the equipment to use then.
		l_result = command[0] + ":" + command[1];
		if (command.size() >cmdLoc) l_result += ":" + command[cmdLoc];
		if (_STRNICMP_(accessName().c_str(), command[0].c_str()) != 0) {
			m_errorStr = "FAILED: Equipment specified does not match loaded equipment (";
			m_errorStr += command[0] + ", " + accessName() += ")";
			m_error = -2;

			m_variables.set(l_result, m_errorStr, newToken);
			return false; // Must be on current equipment.
		}
	}
	else {
		l_result = accessName() + ":" + command[0];
		if (command.size() >cmdLoc) l_result += ":" + command[cmdLoc];
	}

	bool ok = false;

	try {
		if (NULL == getEquipment()) {
			m_errorStr = "FAILED: Equipment not accessable";
			m_error = -10;
			m_variables.set(l_result, m_errorStr, newToken);
		}
		else {
			if (NULL == getEquipment()->getController()) {
				m_errorStr = "FAILED: Equipment controller not accessable";
				m_error = -20;
				m_variables.set(l_result, m_errorStr, newToken);
			}
			else {
				std::string reply;
				ok = getEquipment()->getController()->onEquipment(((command.size() >cmdLoc) ? command[cmdLoc] : ""), param, reply);
				m_variables.set(l_result, reply, newToken);
			}
		}
	} catch (...) {}

	return ok;
}

bool masterSettings::showInformation(std::ostream& output, const std::string& indentor)
{
	try {
		output << indentor << "Configuration file         : " << m_configFile << std::endl;
		output << indentor << "XML DOCUMENT HEADER        : " << m_docHeader << std::endl;
//		output << indentor << "Default Library Extension  : " << m_default_lib_extension << std::endl;
		output << indentor << "Configuration file scanned : " << (m_scanned_xml ? "TRUE" : "FALSE") << std::endl;
		output << indentor << "Error Status               : (" << m_error << ") " << m_errorStr << std::endl;
		output << indentor << "Default Equipment          : " << (m_defaultEquipment == NULL ? "None" : m_defaultEquipment->accessName()) << std::endl;
		output << indentor << "Current Equipment          : " << (m_currentEquipment == NULL ? "None" : m_currentEquipment->accessName()) << std::endl;
		output << indentor << std::endl << std::endl;
		output << indentor << "Equipment Available        : " << m_curiEquipmentList.size() << " Configuration" << (m_curiEquipmentList.size() == 1 ? "" : "s") << std::endl;

		std::string eqIndentor = indentor + std::string("    ");
		Str2CuriEquipment::iterator iter;
		for (iter = m_curiEquipmentList.begin(); iter != m_curiEquipmentList.end(); iter++) {
			output << std::endl << eqIndentor << "----- " << iter->first << " -----" << std::endl;
			iter->second->showInformation(output, eqIndentor);
		}
	}
	catch (...) { return false; }
	return true;
}

bool masterSettings::showWhichCuriFile(std::ostream& output)
{
	try {
		output << m_configFile << std::endl;
	}
	catch (...) { return false; }
	return true;
}

bool masterSettings::showInformation(std::ostream& output, const std::string& indentor, const std::string& Equipment)
{
	try {
		output << indentor << "Configuration file         : " << m_configFile << std::endl;
		output << indentor << "XML DOCUMENT HEADER        : " << m_docHeader << std::endl;
//		output << indentor << "Default Library Extension  : " << m_default_lib_extension << std::endl;
		output << indentor << "Configuration file scanned : " << (m_scanned_xml ? "TRUE" : "FALSE") << std::endl;
		output << indentor << "Error Status               : (" << m_error << ") " << m_errorStr << std::endl;
		output << indentor << "Default Equipment          : " << (m_defaultEquipment == NULL ? "None" : m_defaultEquipment->accessName()) << std::endl;
		output << indentor << "Current Equipment          : " << (m_currentEquipment == NULL ? "None" : m_currentEquipment->accessName()) << std::endl;
		output << indentor << std::endl << std::endl;
		output << indentor << "Equipment Available        : " << m_curiEquipmentList.size() << " Configuration" << (m_curiEquipmentList.size() == 1 ? "" : "s") << std::endl;

		std::string eqIndentor = indentor + std::string("    ");
		Str2CuriEquipment::iterator iter;
		bool find_equiment=false;

		for (iter = m_curiEquipmentList.begin(); iter != m_curiEquipmentList.end(); iter++) {
			if (Equipment == iter->first) {
				output << std::endl << eqIndentor << "----- " << iter->first << " -----" << std::endl;
				iter->second->showInformation(output, eqIndentor);
				find_equiment=true;
			}
				
		}
		if(!find_equiment)
			output << std::endl << eqIndentor << "----- Warning: Invalid/missing Equipment name after -equip -----" << std::endl;	
	}
	catch (...) { return false; }
	return true;
}

bool masterSettings::showAllVariables(std::ostream& output, const std::string& indentor)
{
	try {
		std::map<std::string, curi::settings::variableAccess* , std::less<std::string> >::iterator iter;

		for (iter = m_StrID2Settings.begin(); iter != m_StrID2Settings.end(); iter++) {
			if (iter->second != NULL) {
				iter->second->showVariables(output, indentor);
			}
		}
	}
	catch (...) { return false; }
	return true;
}

const std::string& masterSettings::defaultEquipmentName(void)
{
	if (m_defaultEquipment == NULL) return m_EmptyStr;

	try {
		return m_defaultEquipment->accessName();
	} catch (...) {}

	return m_EmptyStr;
}


curi::settings::variableAccess& masterSettings::getVariableReference(curi::settings::variableAccess& defaultVars, const std::string& token, const std::vector<std::string>& searchTree, const std::string& subToken, bool &isNewToken)
{
	//			Str2CuriEquipment m_curiEquipmentList;
	// 		Str2CuriDirectAccess m_curiDirectAccessList;

	if (1 == searchTree.size()) {
		// Current implemetation of CURI ensures this will always be an equipment variable,
		// if this rule ever changes, then this function needs to be smarter.
		Str2CuriEquipment::iterator l_eq = m_curiEquipmentList.find(searchTree[0]);
		if (m_curiEquipmentList.end() != l_eq) { // If not found, let the default be used.
			if (NULL != l_eq->second) { // Lets be real sure.
				curi::settings::variableAccess& l_vars = l_eq->second->variables();
				if (!l_vars.hasVariable(token)) {
					l_vars.set(token, "", isNewToken);
					l_vars.tie(token, subToken);
				}
				else isNewToken = false;
				return l_vars;
			}

		}
	}
	else if (2 == searchTree.size()) {
		// Current implemetation of CURI ensures this will always be a comms variable,
		// if this rule ever changes, then this function needs to be smarter.
		// All comms, whether part of an equipment config or direct can be accessed
		// through the m_curiDirectAccessList.
		Str2CuriDirectAccess::iterator l_da = m_curiDirectAccessList.find(searchTree[0]);
		if (m_curiDirectAccessList.end() != l_da) { // If not found, let the default be used.
			if (NULL != l_da->second) { // Lets be real sure.
				Str2directCommAccessEnrty::iterator l_comms = l_da->second->getList().find(searchTree[1]);
				if (l_da->second->getList().end() != l_comms) {
					if (NULL != l_comms->second) {
						curi::settings::variableAccess& l_vars = l_comms->second->variables();
						if (!l_vars.hasVariable(token)) {
							l_vars.set(token, "", isNewToken);
							l_vars.tie(token, subToken);
						}
						else isNewToken = false;
						return l_vars;
					}
				}
			}
		}
	}

								
	return defaultVars;
}

// ---------- End Master Settings Class ---------------


// ------- Begin communicationsHelper Class -----------
//
communicationsHelper::~communicationsHelper(void)
{
	Str2Communications::iterator iter;

	for (iter = m_commsList.begin(); iter != m_commsList.end(); iter++) {
		iter->second->unload_communications();
		delete iter->second;
	}
	m_commsList.clear();

	m_defaultComms = NULL;
}

bool communicationsHelper::updateDefaultComms(void)
{
	m_defaultComms = NULL;
	if (m_commsList.size() == 0) return false;

	m_defaultComms = m_commsList.begin()->second;

	if (m_commsList.size() > 1) { // Scan to see if any have the default flag set and use the first
		Str2Communications::iterator iter;
		for (iter = m_commsList.begin(); iter != m_commsList.end(); iter++) {
			if (iter->second->isDefault()) {
				m_defaultComms = iter->second;
				return true;
			}
		}
	}

	return (m_defaultComms ? true : false);
}

bool communicationsHelper::loadCommLibraries(void)
{
	Str2Communications::iterator iter;
	for (iter = m_commsList.begin(); iter != m_commsList.end(); iter++) {
		if (!iter->second->load_communications(iter->first)) {
			unloadCommLibraries();
			return false;
		}
	}
	return true;
}

bool communicationsHelper::unloadCommLibraries(void)
{
	bool ok = true;
	Str2Communications::iterator iter;
	for (iter = m_commsList.begin(); iter != m_commsList.end(); iter++) {
		if (!iter->second->unload_communications()) ok = false;
	}
	return ok;
}

bool communicationsHelper::showCommInformation(std::ostream& output, const std::string& indentor)
{
	if (m_commsList.size() < 1) return false;
	Str2Communications::iterator iter;
	for (iter = m_commsList.begin(); iter != m_commsList.end(); iter++) {
		output << indentor << "----- " << iter->first << " -----" << std::endl;
		iter->second->showInformation(output, indentor);
	}

	return true;
}


//
// -------- End communicationsHelper Class ------------

// ------- Begin communicationsEntry Class ------------
//

bool communicationsEntry::logAndLock::logEvents(bool commStatus, bool lockStatus, curi::plugins::types::commsCommand cmd, const std::string& dataIn, const std::string& dataOut)
{
    // if (!m_logIt || !m_bridge.getCuri() || !m_bridge.getEventManager()) return true;
    if (!m_bridge.getCuri() || !m_bridge.getEventManager()) return true;
	if (!m_bridge.getCuri()->isSupportedEventAPI(EVENTS_ON_LOG_COMMUNICATIONS)) return true;
	commandEventManager::stackElement *se = m_bridge.getEventManager()->getCommandStack().getNextAvailable(false);

	se->setEvent(LOG_COMMUNICATIONS);
	se->referenceStrVec().resize(5, std::string(""));
	se->referenceStrVec()[0] = m_containerID;
	se->referenceStrVec()[1] = m_accessID;
	se->referenceStrVec()[2] = dataIn;
	se->referenceStrVec()[3] = dataOut;
	se->referenceNumber((int32_t)cmd);

	se->referenceLongVec().resize(1, 0);
	se->setTimeStamp(m_timer.getStartTime());
	se->setRunTime(m_timer.getDiffTime());
	
	if (!commStatus) {
	    if (NULL == m_comms) {
                se->referenceLongVec()[0] = (int32_t) curi::plugins::types::NO_COMM_LINK;
                se->referenceStrVec()[4] = "Communications library failed to load";
            }
            else {
                se->referenceLongVec()[0] = -1;
                se->referenceStrVec()[4] = "decode errors";
            }
}

        m_bridge.getEventManager()->getCommandStack().push(se);
	return true;
}




communicationsEntry::communicationsEntry(curi::settings::variableAccess& variables, const std::string& eqAccessName, const std::string& configRef, const curi::settings::xml::communicationsSettings& commSettings, curi::settings::CBridgeClassesApi& bridgeApi)
	: m_variables(variables), m_bridge(bridgeApi)
{
	m_currentComms = NULL;

	m_accessID      = commSettings.accessID();
	m_driverID      = commSettings.driverID();
	m_configuration = configRef;
	m_commsType     = commSettings.ifType();
	m_FullLibName   = commSettings.library();
	m_libraryName   = commSettings.shortLibraryName();
	m_isDefault     = commSettings.isDefault();

    m_error = 0;
    m_errorStr = "";

    m_logComms = false;

    std::string vAcc = eqAccessName;
	vAcc += std::string(":") + m_accessID;
	m_variables.accessIdentifier(vAcc);

	// need to add the settings here.
	Str2Str::const_iterator cIter;


    if ((cIter = commSettings.settings().find("Log Communications")) != commSettings.settings().end()) {
        if (_STRNICMP_("true", cIter->second.c_str()) == 0) {
            m_logComms = true;
        }
    }



	bool newToken = false;
	for (cIter = commSettings.settings().begin(); cIter != commSettings.settings().end(); cIter++) {
		std::string token = vAcc + std::string(":") + cIter->first;
		m_variables.set(token, cIter->second, newToken);
		m_variables.tie(token, cIter->first);
	}
}

communicationsEntry::~communicationsEntry()
{
	if(m_currentComms) unload_communications();

	m_accessID.erase(); // clear();
	m_driverID.erase(); // clear();
	m_configuration.erase(); // clear();
	m_commsType.erase(); // clear();
	m_FullLibName.erase(); // clear();
	m_libraryName.erase(); // clear();
	m_isDefault = false;
}

bool communicationsEntry::unload_communications(void)
{
	bool ok = (NULL != m_currentComms);
	
	if (ok) ok = detach(m_currentComms->getCommsPtr());

	m_currentComms = NULL; // Still unhook, even on fail.
	
	return ok;
}

bool communicationsEntry::load_communications(const std::string& containerID)
{
	if (!m_currentComms) { // return true; // Dont reload
		
		m_currentComms = new communicationsEntry::logAndLock(m_bridge, containerID, m_accessID, attach(m_FullLibName, *this), m_logComms);

        if (m_currentComms) {
            if (!m_currentComms->haveCommsPtr()) {
                delete m_currentComms;
                m_currentComms = NULL;
            }
        }

        if (m_currentComms) {
			m_currentComms->initComms();
		}	
	}

	return (m_currentComms ? true : false);
}

bool communicationsEntry::showInformation(std::ostream& output, const std::string& indentor)
{
	try {
		output << indentor << "Access Name                : " << m_accessID << std::endl;
		output << indentor << "Driver Information         : " << m_driverID << std::endl;
		output << indentor << "Configuration ID           : " << m_configuration << std::endl;
		output << indentor << "Interface Type             : " << m_commsType << std::endl;
		output << indentor << "Library Name               : " << m_libraryName << std::endl;
		output << indentor << "Full Library Name          : " << m_FullLibName << std::endl;
		output << indentor << "Default Communications     : " << (m_isDefault ? "TRUE" : "FALSE") << std::endl;
		output << indentor << "Communications Loaded      : " << (commsLoaded() ? "TRUE" : "FALSE") << std::endl;

		output <<  std::endl;

		std::string indent = indentor + std::string("    ");
		m_variables.showVariables(output, indent);

	}
	catch (...) { return false; }
	return true;
}


bool communicationsEntry::getS(const std::string& token, std::string& value)
{
	bool notValid = true;
	std::string tmpStr = m_variables.get(token, notValid);
        if (!notValid) value = tmpStr;
	return !notValid;
}

bool communicationsEntry::setS(const std::string& token, const std::string& value)
{
	bool notUsed = false;
	return m_variables.set(token, value, notUsed);
}

CURI_LONG communicationsEntry::getValue(const std::string& token, CURI_LONG value)
{
	bool notValid = true;
	std::string strVal = m_variables.get(token, notValid);

	if (notValid) {
		char buffer[256];
		sprintf(buffer, "%d", static_cast<int32_t>(value));
		strVal = buffer;
		std::string nToken = m_variables.accessIdentifier() + std::string(":") + token;
		m_variables.set(nToken, strVal, notValid);
		m_variables.tie(nToken, token);
		return value;
	}

	int32_t newValue = value;
	std::string scanType("%d");
	if      (strVal.find_first_of("xX") != std::string::npos) scanType = "%x";
	else if (strVal.find_first_of("oO") != std::string::npos) scanType = "%o";

	sscanf(strVal.c_str(), scanType.c_str(), &newValue);
	

	return newValue;
}

std::string& communicationsEntry::getValue(const std::string& token, std::string& value)
{
	bool notValid = true;
	std::string strVal = m_variables.get(token, notValid);

	if (notValid) {
		// std::string eqToken = m_variables.accessIdentifier()
		std::string nToken = m_variables.accessIdentifier() + std::string(":") + token;
		m_variables.set(nToken, value, notValid);
		m_variables.tie(nToken, token);
		return value;
	}
	value = strVal;
	return value;
}


bool communicationsEntry::getList(const std::string& token, const std::string& whichList, std::vector<std::string>& listElements)
{
	return m_variables.getList(token, whichList, listElements);
}


//
// -------- End communicationsEntry Class -------------

directCommAccess::directCommAccess(curi::settings::variableAccess& variables, Str2CuriInvokeAccess& ivkList, const curi::settings::xml::equipmentSettings& eqSettings, curi::settings::CBridgeClassesApi& bridgeApi)
: m_bridge(bridgeApi)
{
	m_accessID = eqSettings.accessID();
    m_str2AccessEntry.clear();
//	m_variables.accessIdentifier(m_accessID);
/*
	Str2Str::const_iterator cIter;
	bool newToken = false;
	for (cIter = daSettings.settings().begin(); cIter != daSettings.settings().end(); cIter++) {
		std::string token = m_accessID + std::string(":") + cIter->first;
		m_variables.set(token, cIter->second, newToken);
		m_variables.tie(token, cIter->first);
	}
*/

    curi::settings::xml::directAccessSettings l_daSettings(m_accessID);
	l_daSettings.addInvokeCommand(curi::settings::xml::invokeCommand("Read",     "commsRead", "",                false));
	l_daSettings.addInvokeCommand(curi::settings::xml::invokeCommand("Write",    "commsWrite", "",               false));
	l_daSettings.addInvokeCommand(curi::settings::xml::invokeCommand("Query",    "commsQuery", "",               false));
	l_daSettings.addInvokeCommand(curi::settings::xml::invokeCommand("Direct",   "directCommand", "USER_DIRECT", false));
	l_daSettings.addInvokeCommand(curi::settings::xml::invokeCommand("Purge",    "clearComms", "",               false));
	l_daSettings.addInvokeCommand(curi::settings::xml::invokeCommand("Wait For", "commsWaitEvent", "",           true));
	l_daSettings.addInvokeCommand(curi::settings::xml::invokeCommand("Status",   "commsStatus", "",              true));
	l_daSettings.addInvokeCommand(curi::settings::xml::invokeCommand("Init",     "initComms", "",                false));


	if (eqSettings.communicationsInterfaceList().size() > 0) {
		xml::Str2CommSettings::const_iterator iter;
		for (iter = eqSettings.communicationsInterfaceList().begin(); iter != eqSettings.communicationsInterfaceList().end(); iter++) {

			directCommAccessEntry * l_entry = NULL;
			if (m_str2AccessEntry.find(iter->first) == m_str2AccessEntry.end()) {
			    m_str2AccessEntry[iter->first] = (l_entry = new directCommAccessEntry(variables, m_accessID, eqSettings.configuration(), iter->second, m_bridge));
			    l_entry->updateCommands(ivkList, (*l_entry), l_daSettings);
			}
		}
	}

}



directCommAccess::directCommAccess(curi::settings::variableAccess& variables, Str2CuriInvokeAccess& ivkList, const curi::settings::xml::directAccessSettings& daSettings, curi::settings::CBridgeClassesApi& bridgeApi)
 : m_bridge(bridgeApi)
{
	m_accessID = daSettings.accessID();
    m_str2AccessEntry.clear();

#if 0
	Str2Str::const_iterator cIter;
	bool newToken = false;
	for (cIter = daSettings.settings().begin(); cIter != daSettings.settings().end(); cIter++) {
		std::string token = m_accessID + std::string(":") + cIter->first;
//		m_variables.set(token, cIter->second, newToken);
//		m_variables.tie(token, cIter->first);
	}
#endif


	if (daSettings.communicationsInterfaceList().size() > 0) {
		xml::Str2CommSettings::const_iterator iter;
		for (iter = daSettings.communicationsInterfaceList().begin(); iter != daSettings.communicationsInterfaceList().end(); iter++) {

			directCommAccessEntry * l_entry = NULL;
			m_str2AccessEntry[iter->first] = (l_entry = new directCommAccessEntry(variables, m_accessID, daSettings.configuration(), iter->second, m_bridge));
			l_entry->updateCommands(ivkList, (*l_entry), daSettings);
			if (daSettings.autoLoad()) l_entry->load_communications(m_accessID);
		}
	}
}

directCommAccess::~directCommAccess()
{
	try {
	Str2directCommAccessEnrty::iterator iter;
	for (iter = m_str2AccessEntry.begin(); iter != m_str2AccessEntry.end(); ++iter) {
		if (iter->second->commsLoaded()) iter->second->unload_communications();
		delete (*iter).second;
	}
		m_str2AccessEntry.clear();
	} catch (...) {}
}

directCommAccessEntry::~directCommAccessEntry()
{
}

bool directCommAccessEntry::updateCommands(Str2CuriInvokeAccess& ivkList, communicationsEntry& commEntry, const curi::settings::xml::directAccessSettings& daSettings)
{
	m_ivkCmds.clear();

	xml::Str2IvkCmdSettings::const_iterator iter;
	for (iter = daSettings.invokeCommands().begin(); iter != daSettings.invokeCommands().end(); iter++) {
		const std::string& tie = iter->second.tieTo();
		const std::string& cmd = iter->second.command();
		const std::string& dirCmd = iter->second.directCommand();
		bool mWait = iter->second.mustWait();
		std::string l_variableLink = variables().accessIdentifier() + std::string(":") + iter->second.command();
		try {
			std::string iCmd = l_variableLink;
			std::transform(iCmd.begin(), iCmd.end(), iCmd.begin(), tolower);

			invokeCommandEntry *icePtr = new invokeCommandEntry(variables().accessIdentifier(), commEntry, variables(), commEntry.error(), commEntry.errorStr(), tie, cmd, dirCmd, mWait);
			if (icePtr) {
				m_ivkCmds[cmd] = icePtr;
				bool newToken = false;
				variables().set(l_variableLink, "", newToken);
				variables().tie(l_variableLink, iter->second.command());
				variables().ignoreInLocal(iter->second.tieTo());

				ivkList[iCmd] = m_ivkCmds.find(cmd)->second;
			}
		} catch (...) {}
	}
	// ivkCommands
	return true;
}

invokeCommandEntry::invokeCommandEntry(const std::string& cid, communicationsEntry& commEntry, curi::settings::variableAccess& variables, CURI_LONG& errStat, std::string& errStr, const std::string& tie, const std::string& cmd, const std::string &dirCmd, bool mWait)
: m_commEntry(commEntry), m_variables(variables), m_error(errStat), m_errorStr(errStr)
{
//	m_error = 0;
//	m_errorStr = "";

	m_containerID = cid;

	m_waitFor = mWait;
	m_replyTo = cmd; // We change this for all commands.

	if      (_STRNICMP_("initComms", tie.c_str()) == 0) {
		m_commType = curi::plugins::types::COMM_INIT_COMMAND;
		
	}
	else if (_STRNICMP_("clearComms", tie.c_str()) == 0) {
		m_commType = curi::plugins::types::COMM_CLEAR_COMMAND;
	}
	else if (_STRNICMP_("commsRead", tie.c_str()) == 0) {
		m_commType = curi::plugins::types::COMM_READ_COMMAND;
	}
	else if (_STRNICMP_("commsWrite", tie.c_str()) == 0) {
		m_commType = curi::plugins::types::COMM_WRITE_COMMAND;
	}
	else if (_STRNICMP_("commsQuery", tie.c_str()) == 0) {
		m_commType = curi::plugins::types::COMM_QUERY_COMMAND;
	}
	else if (_STRNICMP_("directCommand", tie.c_str()) == 0) {
		m_commType = curi::plugins::types::COMM_DIRECT_COMMAND;
		m_replyTo = cmd;
		m_directCmd = dirCmd;
	}
	else if (_STRNICMP_("commsStatus", tie.c_str()) == 0) {
		m_commType = curi::plugins::types::COMM_STATUS_COMMAND;
	}
	else if (_STRNICMP_("commsWaitEvent", tie.c_str()) == 0) {
		m_commType = curi::plugins::types::COMM_WAIT_EVENT_COMMAND;
	}
	else throw (0);
}

invokeCommandEntry::~invokeCommandEntry()
{
}

bool invokeCommandEntry::doCommand(const std::string& param)
{
	std::string reply = "";
	bool ok = false, newToken = false;

	if ((m_error < 0) && (m_commType == curi::plugins::types::COMM_STATUS_COMMAND)) { // Pass on class errors before comm errors.
			m_variables.set(m_replyTo, m_errorStr, newToken);
			m_error = 0; // Clear the error.
			m_errorStr.erase(); // clear();
			return true;
	}


	if (m_commEntry.currentComms() == NULL) {
		ok = m_commEntry.load_communications(m_containerID);
		if (!ok) {
			m_error = -1;
			m_errorStr = std::string("FAIL : Could not load library : ");
			m_errorStr += m_commEntry.libraryName() + std::string(" (") + m_commEntry.fullLibraryName() + std::string(")");
		    return false;
		}
	}
	switch (m_commType) {
	case curi::plugins::types::COMM_DIRECT_COMMAND:
		try {
		    if (m_directCmd.compare("USER_DIRECT") == 0) {
				ok = m_commEntry.currentComms()->directCommand(param, reply);
			}
			else {
				reply = param;
				ok = m_commEntry.currentComms()->directCommand(m_directCmd, reply);
			}
		} catch (...) {}
		break;
	case curi::plugins::types::COMM_READ_COMMAND:
		try {
			reply = param;
		    ok = m_commEntry.currentComms()->commsRead(reply);
		} catch (...) {}
		break;
	case curi::plugins::types::COMM_WRITE_COMMAND:
		try {
		    ok = m_commEntry.currentComms()->commsWrite(param);
		} catch (...) {}
		break;
	case curi::plugins::types::COMM_CLEAR_COMMAND:
		try {
		    ok = m_commEntry.currentComms()->clearComms();
		} catch (...) {}
		break;
	case curi::plugins::types::COMM_QUERY_COMMAND:
		try {
		    ok = m_commEntry.currentComms()->commsQuery(param, reply);
		} catch (...) {}
		break;
	case curi::plugins::types::COMM_STATUS_COMMAND:
		try {
		    ok = m_commEntry.currentComms()->commsStatus(param, reply);
		} catch (...) {}
		break;
	case curi::plugins::types::COMM_INIT_COMMAND:
		try {
		    ok = m_commEntry.currentComms()->initComms();
		} catch (...) {}
		break;

        default: break;
	}

	if (ok) m_variables.set(m_replyTo, reply, newToken);
	else {
		std::string failStr("FAIL");
		if (m_error != 0) {
			if (m_error < 0) failStr += " ERROR ";
			else failStr += " WARNING ";
			char buf[1024];
			sprintf(buf, "%d" , static_cast<int32_t>(m_error));
			failStr += std::string(buf) + m_errorStr;
			// Need to come back to this and add in critical errors,
			// if this returns false, diamond sw will throw an error.
			// that is not what we want to happen for normal handled errors.
			// if (!m_handledError) ok = true; // Was not a basic comm error that requires re-init.
			ok = true; // passed on the error.
		}
		m_variables.set(m_replyTo, failStr, newToken);
	}

	return ok;
}


// ---------- Begin equipmentEntry Class --------------
//
void equipmentEntry::commonInit(const curi::settings::xml::equipmentSettings& eqSettings) 
{

	m_currentEquipment = NULL;

	m_accessID      = eqSettings.accessID();
	m_configuration = eqSettings.configuration();
	m_xmlSettings   = eqSettings.xmlSettings();
	m_FullLibName   = eqSettings.library();
	m_libraryName   = eqSettings.shortLibraryName();
	m_isMapping     = eqSettings.isMapping();

	m_variables.accessIdentifier(m_accessID);
	// need to add the settings here.
	Str2Str::const_iterator cIter;

	// Set some defaults here
	Str2Str defaultSettings;
	defaultSettings["AutoUnloadMap"] = "true";
	defaultSettings["AutoEndLot"] = "true";
	defaultSettings["AutoIndexDUT"] = "true";

	bool newToken = false;
	for (cIter = defaultSettings.begin(); cIter != defaultSettings.end(); cIter++) {
		std::string token = m_accessID + std::string(":") + cIter->first;
		m_variables.set(token, cIter->second, newToken);
		m_variables.tie(token, cIter->first);
	}

	for (cIter = eqSettings.settings().begin(); cIter != eqSettings.settings().end(); cIter++) {
		std::string token = m_accessID + std::string(":") + cIter->first;
		m_variables.set(token, cIter->second, newToken);
		if (newToken) m_variables.tie(token, cIter->first); // otherwise it was already added as a default
	}

	// HACK - FIX WHEN GROUPING LOGIC IS UPDATED, names should not be hard-coded.

	std::string siteTrans = "Equipment Site Translation";
	bool haveList = false;
	for (cIter = eqSettings.settings(siteTrans).begin(); cIter != eqSettings.settings(siteTrans).end(); cIter++) {
		if (!haveList) {
			std::string token = m_accessID + std::string(":") + siteTrans;
			char buf[1024];
			sprintf(buf, "%zu", eqSettings.settings(siteTrans).size());
			m_variables.set(token, buf, newToken); // Set the list value to the size of the list.
			if (newToken) m_variables.tie(token, siteTrans); // otherwise it was already added as a default
			haveList = true;
		}
		m_variables.addListItem(siteTrans, "from", cIter->first);
		m_variables.addListItem(siteTrans, "to", cIter->second);
	}

	siteTrans = "Tester Site Translation";
	haveList = false;
	for (cIter = eqSettings.settings(siteTrans).begin(); cIter != eqSettings.settings(siteTrans).end(); cIter++) {
		if (!haveList) {
			std::string token = m_accessID + std::string(":") + siteTrans;
			char buf[1024];
			sprintf(buf, "%zu", eqSettings.settings(siteTrans).size());
			m_variables.set(token, buf, newToken); // Set the list value to the size of the list.
			if (newToken) m_variables.tie(token, siteTrans); // otherwise it was already added as a default
			haveList = true;
		}
		m_variables.addListItem(siteTrans, "from", cIter->first);
		m_variables.addListItem(siteTrans, "to", cIter->second);
	}


	bool isUnknown = true;
	m_variables.get("MappingEquipment", isUnknown);
	if (isUnknown) {
		std::string token = m_accessID + std::string(":MappingEquipment");
		m_variables.set(token, (m_isMapping ? "true" : "false"), newToken);
		m_variables.tie(token, "MappingEquipment");
	}

}

equipmentEntry::equipmentEntry(curi::settings::siteControl& ctrl, curi::settings::variableAccess& variables, const curi::settings::xml::equipmentSettings& eqSettings, curi::settings::CBridgeClassesApi& bridgeApi) 
	: m_siteControl(ctrl), m_variables(variables), m_bridge(bridgeApi), m_EmptyStr("")
{
	commonInit(eqSettings);

	// now add the comms lists

	Str2Communications& cList = commsList();
	cList.clear();

	updateDefaultComms();
}

equipmentEntry::equipmentEntry(curi::settings::siteControl& ctrl, curi::settings::variableAccess& variables, const xml::equipmentSettings& eqSettings, directCommAccess* dCommsList, curi::settings::CBridgeClassesApi& bridgeApi)
	: m_siteControl(ctrl), m_variables(variables), m_bridge(bridgeApi), m_EmptyStr("")
{
	commonInit(eqSettings);

	// now add the comms lists

	Str2Communications& cList = commsList();
	cList.clear();

	Str2directCommAccessEnrty& l_commsList = dCommsList->getList();

	Str2directCommAccessEnrty::iterator iter;

	for (iter = l_commsList.begin(); iter != l_commsList.end(); iter++) {
		cList[iter->first] = iter->second->commsEntry();
	}
	updateDefaultComms();
}

bool equipmentEntry::addComms(directCommAccess* dCommsList)
{
	bool ok = true;

	try {
		Str2directCommAccessEnrty& l_commsList = dCommsList->getList();

		Str2directCommAccessEnrty::iterator iter;

		Str2Communications& cList = commsList();

		for (iter = l_commsList.begin(); iter != l_commsList.end(); iter++) {
			cList[iter->first] = iter->second->commsEntry();
		}
		updateDefaultComms();

		if (commEntry() != NULL) {
			std::string token = m_accessID + std::string(":Communications Interface");
			try {
				bool newToken = true;
				m_variables.set(token, commEntry()->accessID(), newToken);
				m_variables.tie(token, "Communications Interface");
			} catch (...) {}
		}

	} catch (...) { ok = false; }

	return ok;
}



equipmentEntry::~equipmentEntry()
{
	if(m_currentEquipment) unload_equipment();

	if (commEntry()) unloadCommLibraries();

	commsList().clear(); // Do not let this destructor delete the CommunicationsEntries, 
						// this will be completed by the direct Comms class.

	m_accessID.erase(); // clear();
	m_configuration.erase(); // clear();
	m_xmlSettings.erase(); // clear();
	m_libraryName.erase(); // clear();
	m_FullLibName.erase(); // clear();
}




bool equipmentEntry::unload_equipment(void)
{
	bool ok = unloadCommLibraries();

	if (!detach(m_currentEquipment)) ok = false;

	m_currentEquipment = NULL; // Still unhook, even on fail.
	
	return ok;
}

bool equipmentEntry::load_equipment(void)
{
	if (m_currentEquipment) return true; // Dont reload

	bool ok = loadCommLibraries();

	if (ok) {
		m_currentEquipment = attach(m_FullLibName, *this);
		if (!m_currentEquipment) {
			ok = false;
			unloadCommLibraries();
		}
	}

	return ok;
}

bool equipmentEntry::getEquipmentSetting(const std::string& token, std::string& value)
{
	bool unknownToken = false;
	value = m_variables.get(token, unknownToken);

	return !unknownToken;
}


bool equipmentEntry::showInformation(std::ostream& output, const std::string& indentor)
{
	bool ignore = false;
	try {
		output << indentor << "Equipment Name             : " << m_accessID << std::endl;
		output << indentor << "Configuration ID           : " << m_configuration << std::endl;
		output << indentor << "Library Name               : " << m_libraryName << std::endl;
		output << indentor << "Full Library Name          : " << m_FullLibName << std::endl;
		output << indentor << "XML Settings File          : " << m_xmlSettings << std::endl;
		output << indentor << "Mapping Equipment          : " << m_variables.get("MappingEquipment", ignore) << std::endl;
		output << indentor << "Equipment Loaded           : " << (equipmentLoaded() ? "TRUE" : "FALSE") << std::endl;
		output << indentor << "Default Communications     : " << (commEntry() == NULL ? "None" : commEntry()->accessID()) << std::endl;
		output << indentor << "Communications Available   : " << commsList().size() << std::endl;
		output << indentor << std::endl;

		std::string indent = indentor + std::string("    ");
		m_variables.showVariables(output, indent);

		indent += std::string("    ");
		showCommInformation(output, indent);

	}
	catch (...) { return false; }
	return true;
}

bool equipmentEntry::clearAllComms(void)
{
	if (commsList().size() < 1) return true;

	Str2Communications::iterator ci;

	for (ci = commsList().begin(); ci != commsList().end(); ci++) {
		try {
			ci->second->currentComms()->clearComms(true);
		} catch (...) {}
	}

	return true;
}

bool equipmentEntry::clearComms(const std::string& commsAccessName)
{
	try {
		return comms(commsAccessName)->clearComms();
	} catch (...) {}
	return false;
}

bool equipmentEntry::sitesSupported(CURI_LONG numberOfSites)
{
	return m_siteControl.sitesSupported(numberOfSites);
}

CURI_LONG equipmentEntry::sitesSupported(void)
{
	return m_siteControl.sitesSupported();
}

bool equipmentEntry::setDeviceNumber(CURI_LONG site, CURI_LONG value)
{
	return m_siteControl.setDeviceNumber(site, value, true, false);
}

bool equipmentEntry::getDeviceNumber(CURI_LONG site, CURI_LONG& value)
{
	return m_siteControl.getDeviceNumber(site, value, true, false);
}

bool equipmentEntry::setRetestFlag(CURI_LONG site, bool value)
{
	return m_siteControl.setRetestFlag(site, value, true, false);
}

bool equipmentEntry::getRetestFlag(CURI_LONG site, bool& value)
{
	return m_siteControl.getRetestFlag(site, value, true, false);
}

CURI_LONG equipmentEntry::testerAsyncGroupSize(void)
{
	// Quick fix until async/sync control is added.
	return m_siteControl.numberAsyncGroups();
	return 1;
}

CURI_LONG equipmentEntry::testerSyncGroupSize(void)
{
	// Quick fix until async/sync control is added.
//	return m_siteControl.testerSyncGroup().size();

	return m_siteControl.maxSyncGroupSize();
}


bool equipmentEntry::curiRead(std::string& curiReply)
{
	try {
		return comms()->commsRead(curiReply);
	} catch (...) {}
	return false;
}

bool equipmentEntry::curiRead(std::string& curiReply, std::string& commsAccessName)
{
	try {
		return comms(commsAccessName)->commsRead(curiReply);
	} catch (...) {}
	return false;
}

bool equipmentEntry::curiWrite(const std::string& curiCmd)
{
	try {
		return comms()->commsWrite(curiCmd);
	} catch (...) {}
	return false;
}

bool equipmentEntry::curiWrite(const std::string& curiCmd, const std::string& commsAccessName)
{
	try {
		return comms(commsAccessName)->commsWrite(curiCmd);


	} catch (...) {}
	return false;
}

bool equipmentEntry::curiQuery(const std::string& curiCmd, std::string& curiReply)
{
	try {
		return comms()->commsQuery(curiCmd, curiReply);
	} catch (...) {}
	return false;
}

bool equipmentEntry::curiQuery(const std::string& curiCmd, std::string& curiReply, std::string& commsAccessName)
{
	try {
		return comms(commsAccessName)->commsQuery(curiCmd, curiReply);
	} catch (...) {}
	return false;
}


bool equipmentEntry::directCommand(const std::string& command, CURI_LONG& curiReply)
{
	try { 
		return comms()->directCommand(command, curiReply);
	} catch (...) {}
	return false;
}

bool equipmentEntry::directCommand(const std::string& command, CURI_LONG& curiReply, std::string& commsAccessName)
{
	try {
		return comms(commsAccessName)->directCommand(command, curiReply);
	} catch (...) {}
	return false;
}

bool equipmentEntry::directCommand(const std::string& command, unsigned char& curiReply)
{
	try { 
		return comms()->directCommand(command, curiReply);
	} catch (...) {}
	return false;
}

bool equipmentEntry::directCommand(const std::string& command, unsigned char& curiReply, std::string& commsAccessName)
{
	try {
		return comms(commsAccessName)->directCommand(command, curiReply);
	} catch (...) {}
	return false;
}


bool equipmentEntry::directCommand(const std::string& command, std::string& curiReply)
{
	try { 
		return comms()->directCommand(command, curiReply);
	} catch (...) {}
	return false;
}

bool equipmentEntry::directCommand(const std::string& command, std::string& curiReply, std::string& commsAccessName)
{
	try {
		return comms(commsAccessName)->directCommand(command, curiReply);
	} catch (...) {}
	return false;
}


const std::string& equipmentEntry::communicationsSetting(const std::string& whichSetting, const std::string& setTo)
{
	try {
		if (commEntry()->setS(whichSetting, setTo)) {
			if (comms()->settingUpdated(whichSetting)) return setTo;
			else return m_EmptyStr;
		}
		else return m_EmptyStr;
	}
	catch (...) {}
	return m_EmptyStr;
}

const std::string& equipmentEntry::communicationsSetting(const std::string& whichSetting, const std::string& setTo, std::string& commsAccessName)
{
	try {
		if (commEntry(commsAccessName)->setS(whichSetting, setTo)) {
			if (comms(commsAccessName)->settingUpdated(whichSetting)) return setTo;
			else return m_EmptyStr;
		}
		else return m_EmptyStr;
	}
	catch (...) {}
	return m_EmptyStr;
}

bool equipmentEntry::setMapSize_uM(double waferSize)
{
	return m_siteControl.mapSize(waferSize);
}
bool equipmentEntry::mapDieSize(double xSize, double ySize, double zSize)
{
	return m_siteControl.dieSize(xSize, ySize, zSize);
}
bool equipmentEntry::mapOriginPosition(double originPosition)
{
	return m_siteControl.mapOriginPosition(originPosition);
}

bool equipmentEntry::mapFlatPosition(double rotation)
{
	return m_siteControl.mapFlatPosition(rotation);
}

bool equipmentEntry::siteOffset(CURI_LONG site, CURI_LONG x, CURI_LONG y, CURI_LONG z)
{
	return m_siteControl.siteOffset(site, x, y, z);
}

bool equipmentEntry::mapSiteOffsetTranslation(CURI_LONG x, CURI_LONG y, CURI_LONG z)
{
	return m_siteControl.mapSiteOffsetTranslation(x, y, z);
}

bool equipmentEntry::mapSiteCoOrds(CURI_LONG x, CURI_LONG y, CURI_LONG z)
{
	return m_siteControl.setSiteLocation(x, y, z);
}
bool equipmentEntry::mapSiteCoOrds(CURI_LONG site, CURI_LONG x, CURI_LONG y, CURI_LONG z)
{
	return m_siteControl.setSiteLocation(site, x, y, z);
}
bool equipmentEntry::getMapSiteCoOrds(CURI_LONG site, CURI_LONG& x, CURI_LONG& y, CURI_LONG& z)
{
	int32_t tempX = 0, tempY = 0, tempZ = 0;
	bool retVal = m_siteControl.getSiteLocation(static_cast<int32_t>(site), tempX, tempY, tempZ);
	x = tempX;
	y = tempY;
	z = tempZ;
	return retVal;
}

#if 0 // Need to figure out black box to do this later.
bool equipmentEntry::inLot(void)
{
    return m_siteControl.inLot();
}

bool equipmentEntry::inSubLot(void)
{
    return m_siteControl.inSubLot();
}

bool equipmentEntry::inMap(void)
{
    return m_siteControl.inMap();
}

bool equipmentEntry::inDevice(void)
{
    return m_siteControl.inDevice();
}

bool equipmentEntry::inDevice(long site)
{
    return m_siteControl.inDevice(site);
}
#endif


bool equipmentEntry::isMapping(void)
{
//	return m_siteControl.isMapping();
	return m_isMapping;
}

bool equipmentEntry::isMapping(bool b)
{
//	return m_siteControl.isMapping((m_isMapping = b));
        bool newToken = false;
	this->m_variables.set("MappingEquipment", (b ? "true" : "false"), newToken);
        m_siteControl.isMapping(b);  // pass this down to map control.  
	return (m_isMapping = b);
}

bool equipmentEntry::addVariable(const std::string& token, const std::string& value)
{
    bool ok = true;

    try {
        std::string nToken = m_variables.accessIdentifier() + std::string(":") + token;
        bool notValid = false;
        m_variables.set(nToken, value, notValid);
        m_variables.tie(nToken, token); 
    } catch (...) {ok = false; }

    return ok;
}

bool equipmentEntry::getS(const std::string& token, std::string& value)
{
	bool notValid = true;
	std::string tmpStr = m_variables.get(token, notValid);
        if (!notValid) value = tmpStr;
	return !notValid;
}

bool equipmentEntry::getS(CURI_LONG site, const std::string& token, std::string& value)
{
	bool notValid = true;
	std::string tmpStr = m_variables.get(token, site, notValid);
        if (!notValid) value = tmpStr;
	return !notValid;
}

bool equipmentEntry::setS(const std::string& token, const std::string& value)
{
	try {
		if (!m_variables.set(token, value)) return addVariable(token, value);
		return true;
	} catch (...) {
		return addVariable(token, value);
	}
        return false;
}

bool equipmentEntry::setS(CURI_LONG site, const std::string& token, const std::string& value)
{
	try {
		if (!m_variables.set(token, value, site)) {
			addVariable(token, "");
			return m_variables.set(token, value, site);
		}
		return true;
	} catch (...) {
		addVariable(token, "");
		return m_variables.set(token, value, site);
	}
        return false;
}


bool equipmentEntry::setL(const std::string& token, CURI_LONG value)
{
	try {
		if (!m_variables.set(token, value)) {
			addVariable(token, "");
			return m_variables.set(token, value);
		}
    	return true;
	} catch (...) {
		addVariable(token, "");
		return m_variables.set(token, value);
	}
	return false;
}

bool equipmentEntry::setL(CURI_LONG site, const std::string& token, CURI_LONG value)
{
	try {
		if (!m_variables.set(token, value, site)) {
			addVariable(token, "");
			return m_variables.set(token, value, site);
		}
		return true;
	} catch (...) {
		addVariable(token, "");
		return m_variables.set(token, value, site);
	}
	return false;
}

bool equipmentEntry::getL(const std::string& token, CURI_LONG& value)
{
	bool unknownToken = false;
	std::string sVal("");
	sVal = m_variables.get(token, unknownToken);
	if (unknownToken) return false;
	int32_t tempValue = 0;
	int nScan = sscanf(sVal.c_str(), "%d", &tempValue);
	value = tempValue;
	if (1 == nScan) return true;
	return false;
}

bool equipmentEntry::getL(CURI_LONG site, const std::string& token, CURI_LONG& value)
{
        std::string reply("");
        if (!getS(site, token, reply)) return false;
	int32_t tempValue = 0;
	int nScan = sscanf(reply.c_str(), "%d", &tempValue);
	value = tempValue;
	if (1 == nScan) return true;
	return false;
}


bool equipmentEntry::setD(const std::string& token, double value)
{
	char s[256];
	sprintf(s, "%lf", value);

	try {
		if (!m_variables.set(token, s)) return addVariable(token, s);
	} catch (...) {
		return addVariable(token, s);
	}
        return false;
}

bool equipmentEntry::setD(CURI_LONG site, const std::string& token, double value)
{
	char s[256];
	sprintf(s, "%lf", value);
        return setS(site, token, s);
}

bool equipmentEntry::getD(const std::string& token, double& value)
{
	bool unknownToken = false;
	std::string sVal("");
	sVal = m_variables.get(token, unknownToken);
	if (unknownToken) return false;
	int nScan = sscanf(sVal.c_str(), "%lf", &value);
	if (1 == nScan) return true;
	return false;
}

bool equipmentEntry::getD(CURI_LONG site, const std::string& token, double& value)
{
        std::string reply("");
        if (!getS(site, token, reply)) return false;
	int nScan = sscanf(reply.c_str(), "%lf", &value);
	if (1 == nScan) return true;
	return false;
}

bool equipmentEntry::setB(const std::string& token, bool value)
{
	try {
		if (!m_variables.set(token, (value ? "true" : "false"))) return addVariable(token, (value ? "true" : "false"));
		return true;
	} catch (...) {
		return addVariable(token, (value ? "true" : "false"));
	}
        return false;
}

bool equipmentEntry::setB(CURI_LONG site, const std::string& token, bool value)
{
        return setS(site, token, (value ? "true" : "false"));
}

bool equipmentEntry::getB(const std::string& token, bool& value)
{
	bool unknownToken = false;
	std::string sVal("");
	sVal = m_variables.get(token, unknownToken);
	if (unknownToken) return false; // Leave value at default vaule if not set if file.


	if (_STRNICMP_("true", sVal.c_str()) == 0) value = true;
	else if (_STRNICMP_("yes", sVal.c_str()) == 0) value = true;
	else if (_STRNICMP_("1", sVal.c_str()) == 0) value = true;
	else value = false;

	return true; // Value in xml and updated.
}

bool equipmentEntry::getB(CURI_LONG site, const std::string& token, bool& value)
{
        std::string reply("");
        if (!getS(site, token, reply)) return false;

	if (_STRNICMP_("true", reply.c_str()) == 0) value = true;
	else if (_STRNICMP_("yes", reply.c_str()) == 0) value = true;
	else if (_STRNICMP_("1", reply.c_str()) == 0) value = true;
	else value = false;

	return true; // Value in xml and updated.
}

bool equipmentEntry::useXmlLocationCode(const std::string& code)
{
	curi::settings::xml::locationCodes loc(m_xmlSettings);
	if (!loc.decodeLocation(this->m_accessID, code)) {
		// We default to single site if this fails.
		m_siteControl.resetMappingSiteOffsets(m_siteControl.sitesSupported(1), true);
		return false;
	}
	m_siteControl.resetMappingSiteOffsets(m_siteControl.sitesSupported(loc.numberOfSites()), true);
	int32_t site, x, y, z;
	if (loc.getFirst(site, x, y, z)) {
		m_siteControl.siteOffset(site, x, y, z);
		int first_site = loc.firstSite();
		while (loc.getNext(site, x, y, z)) m_siteControl.siteOffset(site-first_site, x, y, z);
	}
	return true;
}

bool equipmentEntry::setAlarm(const std::string& alarmToken, const std::string& alarmValue, CURI_LONG alarmCode,  bool criticalAlarm)
{
	curi::settings::alarmControl *l_alarms =  m_bridge.getAlarmControl();

	bool ret = false;
	if (NULL != l_alarms) ret = l_alarms->setAlarm(false, criticalAlarm, accessName(), alarmToken, alarmValue, getController(), alarmCode);

	return ret;
}

bool equipmentEntry::clearAlarm(const std::string& alarmToken)
{
	curi::settings::alarmControl *l_alarms =  m_bridge.getAlarmControl();

	bool ret = false;
	if (NULL != l_alarms) ret = l_alarms->clearAlarm(accessName(), alarmToken);

	return ret;
}


bool equipmentEntry::triggerCommand(const std::string& command, const std::string& s_param1, const CURI_LONG l_param2, const bool b_param3)
{

	if (NULL == m_bridge.getEventManager()) return false;

	return m_bridge.getEventManager()->hookCommand(command, s_param1, l_param2, b_param3);
}
			

bool equipmentEntry::getList(const std::string& token, const std::string& whichList, std::vector<std::string>& listElements)
{
	return m_variables.getList(token, whichList, listElements);
}


bool equipmentEntry::setEquipCallback(const std::string& what, void* funcPtr)
{
	try
	{
		return comms()->setEquipCallback(what, funcPtr);
	} 
	catch (...)
	{
	}
	
	return false;
}
//
// ----------- End equipmentEntry Class ---------------
