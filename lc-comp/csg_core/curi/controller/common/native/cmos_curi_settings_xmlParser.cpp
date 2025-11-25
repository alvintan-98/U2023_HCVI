#include "cmos_curi_platform.h"
#include "cmos_curi_types.h"
#include "cmos_curi_settings_xmlParser.h"

#define _CMOS_LIBRARY_CHECKERS_ONLY_
#include "cmos_curi_settings_libraries.h"

#include <algorithm>
#include <cctype>

#define _USE_INTERNAL_XML_LOADER_

#ifdef _USE_INTERNAL_XML_LOADER_
#include <fstream>
#endif

// Helper functions

std::map<std::string, bool, std::less<std::string> >  g_boolStringList;


void strReplace(std::string& str, int fromCh, int toCh);
bool nextValidXml(xmlNodePtr& ptr);
bool nextValidXml(xmlAttrPtr& ptr);
void genGlobalBools(void);
bool strToBoolStr(std::string& boolStr, bool& isSetTrue);
bool updateXmlValue(xmlNodePtr p_xml, std::string& value, const std::string& lookup);
bool updateXmlBoolean(xmlNodePtr p_xml, const std::string& lookup, bool defaultReturn);
bool getXmlProperties(xmlNodePtr p_xml, std::map<std::string, std::string, std::less <std::string> >& properties);
bool updateXmlSettingsList(xmlNodePtr p_xml, curi::settings::xml::CMulitGroupSettings& settings, bool isRecurse = false);
bool updateXmlSettings(xmlNodePtr p_xml, curi::settings::xml::CMulitGroupSettings& settings, bool isGroup, const std::string& group, bool isRecurse);
bool getTokenAndValue(xmlNodePtr p_xml, std::string& token, std::string& value);

bool setDefaultEquipmentSettings(curi::settings::xml::CMulitGroupSettings& settings);
bool getEnvVar(const std::string& token, std::string& value);
bool replaceEnvs(std::string& value);


void strReplace(std::string& str, int fromCh, int toCh)
{
	std::string::iterator sIter;
	for (sIter = str.begin(); sIter != str.end(); sIter++) if (*sIter == fromCh) *sIter = toCh;
}


bool nextValidXml(xmlNodePtr& ptr)
{
	bool returnStatus = false;
	while (
		(ptr != NULL) && 
		(
		(!xmlStrcmp(ptr->name, (const xmlChar *)"text")) ||
		(!xmlStrcmp(ptr->name, (const xmlChar *)"comment"))
		)
		)
	{ ptr = ptr->next; }

	if (ptr != NULL) returnStatus = true;

	return returnStatus;
}

bool nextValidXml(xmlAttrPtr& ptr)
{
	bool returnStatus = false;
	while (
		(ptr != NULL) && 
		(
		(!xmlStrcmp(ptr->name, (const xmlChar *)"text")) ||
		(!xmlStrcmp(ptr->name, (const xmlChar *)"comment"))
		)
		)
	{ ptr = ptr->next; }

	if (ptr != NULL) returnStatus = true;

	return returnStatus;
}

bool updateXmlValue(xmlNodePtr p_xml, std::string& value, const std::string& lookup)
{
	xmlChar *p = xmlGetProp(p_xml, (const xmlChar *) lookup.c_str());

	if (!p) return false;
	value = (const char *)p;
	xmlFree(p);

	if (updateXmlBoolean(p_xml, "Use Environment", true)) replaceEnvs(value);

	return true;
}

void genGlobalBools(void)
{
		if (g_boolStringList.size() < 1) {
			g_boolStringList["yes"] = true;
			g_boolStringList["true"] = true;
			g_boolStringList["1"] = true;
			g_boolStringList["positive"] = true;
			g_boolStringList["no"] = false;
			g_boolStringList["false"] = false;
			g_boolStringList["0"] = false;
			g_boolStringList["negative"] = false;
	}
}


bool strToBoolStr(std::string& boolStr, bool& isSetTrue)
{
	genGlobalBools();

	std::transform(boolStr.begin(), boolStr.end(), boolStr.begin(), tolower);

	std::map<std::string, bool, std::less<std::string> >::iterator b = g_boolStringList.find(boolStr);
	if (b != g_boolStringList.end()) {
		isSetTrue = b->second;
		if (isSetTrue) boolStr = "true";
		else boolStr = "false";
	}

	return isSetTrue;
}

bool updateXmlBoolean(xmlNodePtr p_xml, const std::string& lookup, bool defaultReturn)
{// Will move this boolStr to another location later.

	genGlobalBools();

	std::string value;

	if (!updateXmlValue(p_xml, value, lookup)) return defaultReturn;

	return strToBoolStr(value, defaultReturn);
}

bool getXmlProperties(xmlNodePtr p_xml, std::map<std::string, std::string, std::less <std::string> >& properties)
{
	if (properties.size() > 0) try { properties.clear(); } catch (...) {}

	for(xmlAttrPtr attr = p_xml->properties; NULL != attr; attr = attr->next) {
		if (!xmlStrcmp(attr->name, (const xmlChar *)"text")) continue;
		else if (!xmlStrcmp(attr->name, (const xmlChar *)"comment")) continue;
		else {
			std::string value("");
			if (updateXmlValue(p_xml, value, (const char *)attr->name))	properties[(const char *)attr->name] = value;
		}
	}
	return (properties.size() > 0);
}




bool setDefaultEquipmentSettings(curi::settings::xml::CMulitGroupSettings& settings)
{
	bool ok = true;

	try {
		settings["ErrorHardBin"] = "7";
		settings["ErrorSoftBin"] = "9999";
		settings["SkipHardBin"] = "11";
		settings["SkipSoftBin"] = "111";
		settings["Equipment Sets Lot ID"] = "false";
		settings["Equipment Sets Map ID"] = "false";
		settings["Equipment Sets SubLot ID"] = "false";
		settings["Use Map ID as Lot ID"] = "false";
		settings["AutoStart"] = "true";
		settings["BIN_TYPE"] = "Hard";
		settings["Hard Bin Modifier"] = "0";
		settings["Soft Bin Modifier"] = "0";
		settings["Min Hard Bin"] = "0";
		settings["Max Hard Bin"] = "-1";
		settings["Min Soft Bin"] = "0";
		settings["Max Soft Bin"] = "-1";
		settings["AutoUnloadMap"] = "true";
		settings["AutoEndLot"] = "true";
		settings["AutoIndexDUT"] = "true";
		settings["Stop On End Lot"] = "true";
	} catch (...) { ok = false; }
	return ok;
}

bool updateXmlSettingsList(xmlNodePtr p_xml, curi::settings::xml::CMulitGroupSettings& settings, bool isRecurse)
{

//				else if ((!xmlStrcmp(cur->name, (const xmlChar *)"Settings"))) {
//
//					updateXmlValue(cur, l_accessID, "EquipmentName");

	std::string whichGroup("default");

	bool isGroup = updateXmlValue(p_xml, whichGroup, "Group");

	bool ok = updateXmlSettings(p_xml->xmlChildrenNode, settings, isGroup, whichGroup, isRecurse);
	return ok;
}

bool updateXmlSettings(xmlNodePtr p_xml, curi::settings::xml::CMulitGroupSettings& settings, bool isGroup, const std::string& group, bool isRecurse)
{
#if 1
	// Simple rewrite to support to/from in site remapping, need to rework this whole section for proper group data.
	// May just switch to using xml directly instead of scanning into classes later.
	bool found = false;
	
	std::map<std::string, std::string, std::less <std::string> > l_propMap;
	std::map<std::string, std::string, std::less<std::string> >& settingsList = settings.getList(group);
	
	while (nextValidXml(p_xml)) {
		if (getXmlProperties(p_xml, l_propMap)) {
			if (!xmlStrcmp(p_xml->name, (const xmlChar *)"Settings")) {
				if (!isRecurse) updateXmlSettingsList(p_xml, settings, true); // only allowing one nesting for now.
			}
			else if (!xmlStrcmp(p_xml->name, (const xmlChar *)"stringSetting")) {
	            std::map<std::string, std::string, std::less <std::string> >::iterator l_token = l_propMap.find("token");
	            std::map<std::string, std::string, std::less <std::string> >::iterator l_value = l_propMap.find("value");
				if ((l_propMap.end() != l_token) && (l_propMap.end() != l_value)) {
					settingsList[l_token->second] = l_value->second;
					found = true;
				}
			}
			else if (!xmlStrcmp(p_xml->name, (const xmlChar *)"boolSetting")) {
	            std::map<std::string, std::string, std::less <std::string> >::iterator l_token = l_propMap.find("token");
	            std::map<std::string, std::string, std::less <std::string> >::iterator l_value = l_propMap.find("value");
				if ((l_propMap.end() != l_token) && (l_propMap.end() != l_value)) {
					bool b = false;
					strToBoolStr(l_value->second, b);
					settingsList[l_token->second] = l_value->second;
					found = true;
				}
			}
			else {
				if (isGroup) { // blind try, fix quickly!
		            std::map<std::string, std::string, std::less <std::string> >::iterator l_token = l_propMap.find("from");
		            std::map<std::string, std::string, std::less <std::string> >::iterator l_value = l_propMap.find("to");
     				if ((l_propMap.end() != l_token) && (l_propMap.end() != l_value)) {
	    				settingsList[l_token->second] = l_value->second;
		    			found = true;
			    	}
				}
			}
		}
		else {
			std::string token((const char *)p_xml->name);
		    xmlNodePtr p_xml_value = p_xml->xmlChildrenNode;
		    if (p_xml_value) {
    			bool l_useEnv = updateXmlBoolean(p_xml, "Use Environment", true);
				std::string value = (const char *) p_xml_value->content;
				if (l_useEnv) replaceEnvs(value);
				settingsList[token] = value;
     			found = true;
		    }

		}

		p_xml = p_xml->next;
	};

	return found;


#else
	std::string token, value;
	bool found = false;

	bool bValue;
	while (nextValidXml(p_xml)) {

		if (!xmlStrcmp(p_xml->name, (const xmlChar *)"stringSetting")) {
			if (updateXmlValue(p_xml, token, "token") && updateXmlValue(p_xml, value, "value")) {
				settings["token"].push_back(token);
				settings["value"].push_back(value);
				found = true;
			}
		}
		else if (!xmlStrcmp(p_xml->name, (const xmlChar *)"boolSetting")) {
			if (updateXmlValue(p_xml, token, "token")) {
				bValue = updateXmlBoolean(p_xml, "value", false);
				settings["token"].push_back(token);
				settings["value"].push_back((bValue ? "true" : "false"));
				found = true;
			}
		}
		else {
#if 0
			token = (char *) p_xml->name;
			bool l_useEnv = updateXmlBoolean(p_xml, "Use Environment", true);
		    xmlNodePtr p_xml_value = p_xml->xmlChildrenNode;
		    if (p_xml_value) {
			    value = (const char *) p_xml_value->content;
				if (l_useEnv) replaceEnvs(value);
			    settings[token] = value;
		    }
#endif
		}
		p_xml = p_xml->next;
	}
	return found;
#endif
}

bool getTokenAndValue(xmlNodePtr p_xml, std::string& token, std::string& value) 
{
	if (!nextValidXml(p_xml)) return false;

	updateXmlValue(p_xml, token, "token");
	updateXmlValue(p_xml, value, "value");
	return true;
}


// end Helper functions

using namespace curi::settings::xml;

void curiConfiguration::commonInit(void)
{
	m_scanned_xml = false;
	m_error = 0;
	m_errorStr = "";
	m_defaultEquipment = "";
	m_doc_header = "CURI_CONF";
	m_equipmentList.clear();
	m_directAccessList.clear();
//	m_userInterfaceList.clear();
	m_defaultSettings.clear();

	strReplace(m_configFile, '\\', '/');

	m_defaultPath = m_configFile.substr(0, m_configFile.find_last_of("/"));

#if (defined(WIN32) || defined(_WINDOWS)) // Might move to header define
	m_default_lib_extension = ".dll";
#ifndef _DEBUG
	m_defaultPath = m_defaultPath.substr(0, m_configFile.find_last_of("/"));
	m_defaultPath += std::string("../bin");
#endif // _DEBUG

#else // (defined(WIN32) || defined(_WINDOWS))

	m_default_lib_extension = ".so";
#ifdef DEBUG
	m_defaultPath += std::string("/debug");
#else // DEBUG
#ifdef _64BITS_
	m_defaultPath += std::string("/bin64");
#else
	m_defaultPath += std::string("/bin");
#endif
#endif // DEBUG

#endif // (defined(WIN32) || defined(_WINDOWS))

}

void curiConfiguration::getDefaultConfigFile(void)
{
#if (defined(WIN32) || defined(_WINDOWS)) // Might move to header define

#if 1

	if (!getEnvVar("CURI_CONFIGURATION_FILE", m_configFile)) {
		std::string cVer("CURI"); // Default if env not set.
		if (getEnvVar("CURI_VERSION", cVer)) {
		    m_configFile = "c:/opt/ateTools/curi";
			getEnvVar("CURI_BASE", m_configFile); // In case it changed.
			m_configFile += "/CURI_";
		    m_configFile += cVer;
		    m_configFile += "/config/curi_conf.xml";
		}
		else m_configFile = "c:/opt/ateTools/curi/CURI/config/curi_conf.xml";
	}
#else // Old method.
	m_configFile = "c:/cred_apps/config/curi_conf.xml";

	TCHAR *curiConf;
	TCHAR smallBuf[8];
	DWORD dwLen = GetEnvironmentVariable("CURI_CONFIGURATION_FILE", smallBuf, 0);

	if (dwLen > 0) { // We have an environment variable, so get it
		if ((curiConf = new TCHAR [dwLen+2]) != NULL) {
			dwLen = GetEnvironmentVariable("CURI_CONFIGURATION_FILE", curiConf, (dwLen+2));
			if (dwLen > 0) m_configFile = curiConf;
			delete [] curiConf;
		}
	}
#endif
#else
//	m_configFile = "/usr/local/credence/CURI/config/curi_conf.xml";
	m_configFile = DEFAULT_CONFIG_FILE;
	char *ep = getenv("CURI_CONFIGURATION_FILE");

	if (ep) m_configFile = (const char *) ep;

#endif // _WIN32
}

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

bool replaceEnvs(std::string& value)
{
	bool l_didReplace = false;

	// We allow the following formats for the scan
	// Unix Forms:
	//   $<Env><whitespace>
	//   ${<Env>}
	// Windows Forms:
    //   %<Env>%

	// The "Use Environment" tag to the xml will disable this routine, however
	// it may be advisable to allow double tagging to disable also ie %%

	size_t startPos = 0, endPos = std::string::npos, envAt = 0;

    while (startPos != std::string::npos) {
		bool unixEndLineAllowed = false; // We could have a $<Env> terminating the the end of the line.
		startPos = value.find_first_of("%$", startPos);
		if (startPos != std::string::npos) {
			envAt = startPos +1;
			if ('$' == value[startPos]) { // Unix
				if ('{' == value[envAt]) {
					envAt++;
					endPos = value.find_first_of("}", envAt);
				}
				else {
					endPos = value.find_first_of(" \t\\/", envAt);
					if (endPos == std::string::npos) unixEndLineAllowed = true;
				}
			}
			else endPos = value.find_first_of("%", envAt);


			if (endPos != std::string::npos || unixEndLineAllowed) {
				std::string env("");
				size_t envLen = std::string::npos;
				if (endPos != std::string::npos) envLen = endPos - envAt;
				if (getEnvVar(value.substr(envAt, envLen), env)) {

					std::string tmpSave("");
					if (endPos != std::string::npos) tmpSave = value.substr(endPos+1, std::string::npos);

					value = value.substr(0, startPos) + env + tmpSave;
					l_didReplace = true;
				}
			}
			else startPos++;
		}
	}


	return l_didReplace;
}


curiConfiguration::curiConfiguration()
{
	getDefaultConfigFile();
	commonInit();
}

curiConfiguration::curiConfiguration(const std::string& configurationFile, const std::string& docHeader)
{
	if (configurationFile.size() < 1) getDefaultConfigFile();
	else m_configFile = configurationFile;
	commonInit();
	if (docHeader.size() > 0) m_doc_header = docHeader;
}

bool curiConfiguration::doScan(void)
{
	m_scanned_xml = false;
	m_equipmentList.clear();
	m_directAccessList.clear();

	if (!curi::settings::libraries::checker::testFileExist(m_configFile)) {
		m_error = -1;
		m_errorStr = std::string("ERROR: No configuration file found (") + m_configFile + std::string(")");
		return false;
	}


#ifdef _USE_INTERNAL_XML_LOADER_
        char *l_confInMemory = NULL;
        int l_confInMemorySize = 0;

	// Use binary do do memory dump and not worry about line terminations
	std::fstream l_confFile(m_configFile.c_str(), std::ios::in | std::ios::binary);
	if (!l_confFile.bad()) {
		l_confFile.seekg(0, std::ios::end);
		std::ios::pos_type len = l_confFile.tellg();
		l_confFile.seekg(0, std::ios::beg); // Go back to begining
		l_confInMemory = new char [(unsigned int) len];
		if (NULL != l_confInMemory) l_confInMemorySize = (int) len;
		l_confFile.read(l_confInMemory, l_confInMemorySize);
		l_confFile.close();
	} 
#endif

	LIBXML_TEST_VERSION

	xmlDocPtr doc;
	xmlNodePtr cur;

	xmlLineNumbersDefault(1);
#ifdef _USE_INTERNAL_XML_LOADER_
	if (NULL != l_confInMemory) doc = xmlParseMemory(l_confInMemory, l_confInMemorySize);
	delete [] l_confInMemory;
	l_confInMemorySize = 0;
#else
	doc = xmlParseFile(m_configFile.c_str());
#endif

	if (doc == NULL ) 
	{
		// Will parse here.
		m_error = -2;
		m_errorStr = std::string("ERROR: Parse configuration file (") + m_configFile + std::string(")");
		return false;
	}

	xmlValidCtxt cvp;
	memset((void *) &cvp, 0, sizeof(xmlValidCtxt));

	cvp.userData = (void *) NULL;
	cvp.error    = (xmlValidityErrorFunc) NULL;
	cvp.warning  = (xmlValidityWarningFunc) NULL;
	if (!xmlValidateDocument(&cvp, doc)) {
		m_error = -3;
		m_errorStr = std::string("ERROR: Parse configuration file, Not a valid XML file (") + m_configFile + std::string(")");
		xmlFreeDoc(doc);
		return false;
	}

	if ((cur = xmlDocGetRootElement(doc)) == NULL) {
		m_error = -4;
		m_errorStr = std::string("ERROR: Parse configuration file, No Root (") + m_doc_header + std::string(":") + m_configFile + std::string(")");
		xmlFreeDoc(doc);
		return false;
	}

	if (xmlStrcmp(cur->name, (const xmlChar *) m_doc_header.c_str())) 	{
		m_error = -5;
		m_errorStr = std::string("ERROR: Parse configuration file, Root Not found (") + m_doc_header + std::string(":") + m_configFile + std::string(")");
		xmlFreeDoc(doc);
		return false;
	}

	cur = cur->xmlChildrenNode;

	// We scan the file twice, once to get the defaults & configEnvs, and then to scan the settings.
	// We could do it in one pass, but it makes the code ugly.

	m_defaultEquipment = "";

	std::map<std::string, configEnv, std::less<std::string> > l_configEnvs;
	

	// GIL: TODO: Need to pass settings from the l_configEnvs back to the user runtime variables. 
	bool ok = scanConfigsAndDefaults(cur, l_configEnvs, m_defaultEquipment);

	// Now it is time to scan the Equipment and communication lists.

	std::string l_accessID;
	if (ok) {
		while (nextValidXml(cur)) 
		{
			if ((!xmlStrcmp(cur->name, (const xmlChar *)"Equipment"))) {
				updateXmlValue(cur, l_accessID, "EquipmentName");
				try {
				    m_equipmentList[l_accessID] = equipmentSettings(cur, l_configEnvs);

				} catch (...) {} // We throw an exception in the constructor if the lib is bad.
			}
			else if ((!xmlStrcmp(cur->name, (const xmlChar *)"CommunicationsAccess"))) {
				updateXmlValue(cur, l_accessID, "AccessName");
				try {
				    m_directAccessList[l_accessID] = directAccessSettings(cur, l_configEnvs);
				} catch (...) {} // We throw an exception in the constructor if the lib is bad.
			}
			else if ((!xmlStrcmp(cur->name, (const xmlChar *)"UserLibrary"))) {
				updateXmlValue(cur, l_accessID, "AccessName");
				try {
				    m_userLibraryList[l_accessID] = userInterface(cur, l_configEnvs);
				} catch (...) {} // We throw an exception in the constructor if the lib is bad.
			}
			else if ((!xmlStrcmp(cur->name, (const xmlChar *)"Settings"))) {
				updateXmlSettingsList(cur, m_defaultSettings);
			}
			cur = cur->next;
		}

	}

	// Shutdown the document
	xmlFreeDoc(doc);


	// Clean up arrays and lists that have been collected.

	// Convert the following over to templates later, they are all doing the same thing.

	std::vector<std::string> l_equipmentEraseList;
	std::vector<std::string> l_directAccessEraseList;
	std::vector<std::string> l_userLibraryEraseList;

	Str2EquipmentSettings::iterator l_equipIter;
	Str2DirectAccessSettings::iterator  l_daIter;
	Str2UserSettings::iterator  l_ulIter;

	for (l_equipIter = m_equipmentList.begin(); l_equipIter != m_equipmentList.end(); l_equipIter++) {
		if (!l_equipIter->second.validate(m_default_lib_extension)) l_equipmentEraseList.push_back(l_equipIter->first);
	}

	size_t i;
	for (i = 0; i < l_equipmentEraseList.size(); i++) {
		l_equipIter = m_equipmentList.find(l_equipmentEraseList[i]);
		if (l_equipIter != m_equipmentList.end()) { // Just to be sure
			m_equipmentList.erase(l_equipIter);
		}
	}
	l_equipmentEraseList.clear();

	for (l_daIter = m_directAccessList.begin(); l_daIter != m_directAccessList.end(); l_daIter++) {
		if (!l_daIter->second.validate(m_default_lib_extension))	l_directAccessEraseList.push_back(l_daIter->first);
	}

	for (i = 0; i < l_directAccessEraseList.size(); i++) {
		l_daIter = m_directAccessList.find(l_directAccessEraseList[i]);
		if (l_daIter != m_directAccessList.end()) { // Just to be sure
			m_directAccessList.erase(l_daIter);
		}
	}
	l_directAccessEraseList.clear();

	for (l_ulIter = m_userLibraryList.begin(); l_ulIter != m_userLibraryList.end(); l_ulIter++) {
		if (!l_ulIter->second.validate(m_default_lib_extension))	l_userLibraryEraseList.push_back(l_ulIter->first);
	}

	for (i = 0; i < l_userLibraryEraseList.size(); i++) {
		l_ulIter = m_userLibraryList.find(l_userLibraryEraseList[i]);
		if (l_ulIter != m_userLibraryList.end()) { // Just to be sure
			m_userLibraryList.erase(l_ulIter);
		}
	}
	l_userLibraryEraseList.clear();

	if (m_defaultEquipment.size() > 0) { // Check if we really have the default.
		if (m_equipmentList.find(m_defaultEquipment) == m_equipmentList.end()) m_defaultEquipment = "";
	}

	m_scanned_xml = true;
	return m_scanned_xml;
}

bool curiConfiguration::scanConfigsAndDefaults(xmlNodePtr p_xml, std::map<std::string, configEnv, std::less<std::string> >& configs, std::string& defaultEquipment)
{
	configs.clear();

	while (nextValidXml(p_xml)) 
	{
		if ((!xmlStrcmp(p_xml->name, (const xmlChar *)"Config"))) {
			std::string l_configName;
			updateXmlValue(p_xml, l_configName, "Configuration_ID");

			configs[l_configName] = configEnv(p_xml->xmlChildrenNode, m_defaultPath);
		}
		else if ((!xmlStrcmp(p_xml->name, (const xmlChar *)"DefaultEquipment"))) {
                        if (!getEnvVar("CURI_EQUIPMENT", defaultEquipment)) {
			    updateXmlValue(p_xml, defaultEquipment, "EquipmentName");
                        }
		}
		p_xml = p_xml->next;
	}

	return (configs.size() > 0 ? true : false);
}

bool curiConfiguration::showAll(std::ostream& output, const std::string& indentor)
{

	std::string indent = indentor; indent += indentor;

	output << "Default Equipment : " << m_defaultEquipment << std::endl << std::endl;

	output << indentor << "[Equipment List]" << std::endl << std::endl;

	std::map<std::string, equipmentSettings, std::less<std::string> >::iterator eIter;
	
	for (eIter = m_equipmentList.begin(); eIter != m_equipmentList.end(); eIter++) {
		output << indentor << "[" << eIter->first << "]" << std::endl;
		eIter->second.showAll(output, indent);
		output << std::endl;
	}


	output << std::endl << std::endl;
	output << indentor << "[Direct Access List]" << std::endl << std::endl;

	Str2DirectAccessSettings::iterator daIter;
	
	for (daIter = m_directAccessList.begin(); daIter != m_directAccessList.end(); daIter++) {
		output << indentor << "[" << daIter->first << "]" << std::endl;
		daIter->second.showAll(output, indent);
		output << std::endl;
	}

	output << std::endl << std::endl;

	output << indentor << "[User Library List]" << std::endl << std::endl;

	Str2UserSettings::iterator uaIter;
	
	for (uaIter = m_userLibraryList.begin(); uaIter != m_userLibraryList.end(); uaIter++) {
		output << indentor << "[" << uaIter->first << "]" << std::endl;
		uaIter->second.showAll(output, indent);
		output << std::endl;
	}

	output << std::endl << std::endl;

	return true;
}


configEnv::configEnv(xmlNodePtr p_xml, const std::string& defaultPath)
{
    m_comms_path = defaultPath;
	m_equipment_path = defaultPath;
	m_user_path = defaultPath;
	m_xml_settings_path = defaultPath;
	m_declaredCommsOnly = true;
	m_configSettings.clear();
	m_communicationInterfaceList.clear();

	std::string l_str;

	while (nextValidXml(p_xml)) {
		if ((!xmlStrcmp(p_xml->name, (const xmlChar *)"ConfigEnv"))) {
			updateXmlValue(p_xml, m_equipment_path, "Equipment_Path"); 	strReplace(m_equipment_path, '\\', '/');
#ifdef __x86_64__
			m_equipment_path += "64";
#endif			

			updateXmlValue(p_xml, m_comms_path, "Communications_Path"); 	strReplace(m_comms_path, '\\', '/');
#ifdef __x86_64__
			m_comms_path += "64";
#endif
			updateXmlValue(p_xml, m_xml_settings_path, "XML_Settings_Path"); 	strReplace(m_xml_settings_path, '\\', '/');
			updateXmlValue(p_xml, m_user_path, "User_Path"); 	strReplace(m_user_path, '\\', '/');
#ifdef __x86_64__
			m_user_path += "64";
#endif
			m_declaredCommsOnly = updateXmlBoolean(p_xml, "Declared_Communications_Only", true);

#if 0
			if (updateXmlBoolean(p_xml, "Use Environment", true)) {
				replaceEnvs(m_equipment_path);
				replaceEnvs(m_comms_path);
				replaceEnvs(m_xml_settings_path);
				replaceEnvs(m_user_path);
			}
#endif

			xmlNodePtr p_child = p_xml->xmlChildrenNode;
			while (nextValidXml(p_child)) {
				if ((!xmlStrcmp(p_child->name, (const xmlChar *)"Settings"))) {
					updateXmlSettingsList(p_child, m_configSettings);
				}
				p_child = p_child->next;
			}
		}


		else if ((!xmlStrcmp(p_xml->name, (const xmlChar *)"CommunicationsList"))) {
			xmlNodePtr comm_elem = p_xml->xmlChildrenNode;
			while (nextValidXml(comm_elem)) {
				std::string interfaceID;
				updateXmlValue(comm_elem, interfaceID, "AccessName");
    		    if (interfaceID.size() > 0) m_communicationInterfaceList[interfaceID] = communicationsSettings(comm_elem);
				comm_elem = comm_elem->next;
			}
		}
		p_xml = p_xml->next;
	}
}


communicationsSettings::communicationsSettings(xmlNodePtr p_xml)
{
	m_shortLibraryName = "";

	m_ifType = (const char *)p_xml->name;

	if (_STRNICMP_("GPIB_IF", m_ifType.c_str()) == 0) {
		m_settings["PrimaryAddress"] = "1";
		m_settings["Termination"] = "\r\n";
		m_settings["PollOnQuery"] = "false";
		m_settings["USE_IBCLR"] = "1";
		m_settings["USE_IBONL"] = "1";

#if 0 // Removing the Ibc defaults, letting the driver set them based on what is in the xml file
		m_settings["IbcTMO"] = "11";
		m_settings["IbcEOT"] = "1";
		m_settings["IbcREADDR"] = "0";

		m_settings["IbcEOSrd"] = "1";
		m_settings["IbcEOSwrt"] = "1";
		m_settings["IbcEOScmp"] = "1";
		m_settings["IbcEOSchar"] = "0xA";

		m_settings["IbcReadAdjust"] = "0";
		m_settings["IbcWriteAdjust"] = "0";
		m_settings["IbcSPollTime"] = "11";
		m_settings["IbcTIMING"] = "1";
		m_settings["IbcEndBitIsNormal"] = "1";
		m_settings["IbcAUTOPOLL"] = "0";
#endif
	}
	else if (_STRNICMP_("RS232_IF", m_ifType.c_str()) == 0) {
//		m_settings["Port"] = "1";
		m_settings["Termination"] = "\r\n";
	}
	else if (_STRNICMP_("TCPIP_IF", m_ifType.c_str()) == 0) {
		m_settings["TARGET_FQN"] = "localhost";
		m_settings["IP_ADDR"] = "127.0.0.1";
		m_settings["TargetLookup"] = "TARGET_FQN";
		m_settings["Mode"] = "CLIENT";
		m_settings["Port"] = "65535";
		m_settings["Termination"] = "";
	}
	else if (_STRNICMP_("TTL_IF", m_ifType.c_str()) == 0) {
	}
	else if (_STRNICMP_("USB_IF", m_ifType.c_str()) == 0) {
		m_settings["Port"] = "";
	}

	scanXml(p_xml);
}

communicationsSettings::communicationsSettings(const communicationsSettings& comm, xmlNodePtr p_xml)
{
	m_accessID = comm.m_accessID;
	m_driverID   = comm.m_driverID;
	m_ifType     = comm.m_ifType;
	m_isDefault  = comm.m_isDefault;
	m_library    = comm.m_library;

	m_shortLibraryName = "";

	std::map<std::string, std::string, std::less<std::string> >::const_iterator iter;

	for (iter = comm.settings().begin(); iter != comm.settings().end(); iter++) {
		m_settings[iter->first] = iter->second;
	}

	m_ifType = (const char *)p_xml->name;

	scanXml(p_xml);
}


bool communicationsSettings::scanXml(xmlNodePtr p_xml)
{
	updateXmlValue(p_xml, m_accessID, "AccessName");
	updateXmlValue(p_xml, m_driverID, "DriverID");
	updateXmlValue(p_xml, m_library,  "Library"); strReplace(m_library, '\\', '/');
	m_isDefault = updateXmlBoolean(p_xml, "Default", true);

	std::string token, value;

	// Scan the defaults first:

	Str2Str::iterator iter;
	Str2Str& l_defaultSettings = m_settings.defaultList();
	for (iter = l_defaultSettings.begin(); iter != l_defaultSettings.end(); iter++) {
		token = iter->first;
		if (updateXmlValue(p_xml, value, token)) iter->second = value; // Update.
	}
	// Now it is time to scan any other settings that the xml may have added.

	xmlAttrPtr props = p_xml->properties;

	while (nextValidXml(props)) {
		token = (const char *)props->name;
		if (settings().find(token) == settings().end()) {
			if ((_STRNICMP_("AccessName", token.c_str()) != 0) &&
				(_STRNICMP_("DriverID", token.c_str()) != 0) &&
				(_STRNICMP_("Library", token.c_str()) != 0) &&
				(_STRNICMP_("Default", token.c_str()) != 0)) {
			    updateXmlValue(p_xml, value, token);
			    m_settings[token] = value;
			}
		}
	    props = props->next;
	}

	xmlNodePtr p_child = p_xml->xmlChildrenNode;

	while (nextValidXml(p_child)) {
		if ((!xmlStrcmp(p_child->name, (const xmlChar *)"Settings"))) {
			updateXmlSettingsList(p_child, m_settings);
		}
		p_child = p_child->next;
	}


	return true;
}

bool communicationsSettings::validate(const std::string& defaultPath, const std::string& libExt)
{
	std::string validatedFile = "";
	if (!curi::settings::libraries::checker::validateFile(m_library, defaultPath, libExt, validatedFile))
		return false;

	m_library = validatedFile;
	m_shortLibraryName = m_library.substr(m_library.find_last_of("/")+1);
	m_shortLibraryName = m_shortLibraryName.substr(0, m_shortLibraryName.find_first_of('.'));


	return true;
}

bool communicationsSettings::showAll(std::ostream& output, const std::string& indentor)
{
	output << indentor << "Access Name    : " << m_accessID << std::endl;
	output << indentor << "Interface Type : " << m_ifType << std::endl;
	output << indentor << "Driver ID      : " << m_driverID << std::endl;
	output << indentor << "Is Default     : " << (m_isDefault ? "True" : "False") << std::endl;
	output << indentor << "Library        : " << m_library << std::endl;

	if (settings().size() > 0) {
		std::map<std::string, std::string, std::less<std::string> >::const_iterator iter;
		output << indentor << "[Settings]" << std::endl;
		for (iter = settings().begin(); iter != settings().end(); iter++) {
			output << indentor << "  " << iter->first << " : " << iter->second << std::endl;
		}
	}

	return true;
}

equipmentSettings::equipmentSettings(xmlNodePtr p_xml, const std::map<std::string, configEnv, std::less<std::string> >& configEnvs)
{
	m_communicationInterfaceList.clear();
	m_settings.clear();
	setDefaultEquipmentSettings(m_settings);
	m_shortLibraryName = "";

	updateXmlValue(p_xml, m_configuration, "ConfigRef");

	const std::map<std::string, configEnv, std::less<std::string> >::const_iterator l_configIter = configEnvs.find(m_configuration);

	if (l_configIter == configEnvs.end()) throw (0); // Come back to this.

	m_config = l_configIter->second;

	updateXmlValue(p_xml, m_equipmentName, "EquipmentName");
	updateXmlValue(p_xml, m_library, "Library"); strReplace(m_library, '\\', '/');
	updateXmlValue(p_xml, m_xmlSettings, "XML_SETTINGS"); strReplace(m_xmlSettings, '\\', '/');
	m_isMapping = updateXmlBoolean(p_xml, "MappingEquipment", false);

	xmlNodePtr p_child = p_xml->xmlChildrenNode;

	while (nextValidXml(p_child)) {
		if ((!xmlStrcmp(p_child->name, (const xmlChar *)"CommunicationsList"))) {
			xmlNodePtr comm_elem = p_child->xmlChildrenNode;
			while (nextValidXml(comm_elem)) {
				std::string interfaceID;
				updateXmlValue(comm_elem, interfaceID, "AccessName");
				if (interfaceID.size() > 0) {
					std::map<std::string, communicationsSettings, std::less<std::string> >::const_iterator ci = l_configIter->second.communicationInterfaceList().find(interfaceID);
					if (ci != l_configIter->second.communicationInterfaceList().end()) m_communicationInterfaceList[interfaceID] = communicationsSettings(ci->second, comm_elem);
					else m_communicationInterfaceList[interfaceID] = communicationsSettings(comm_elem);
				}
				comm_elem = comm_elem->next;
			}
		}
		else if ((!xmlStrcmp(p_child->name, (const xmlChar *)"Settings"))) {
			updateXmlSettingsList(p_child, m_settings);
		}
		p_child = p_child->next;
	}

	if (!l_configIter->second.declaredCommsOnly()) {
		// Then we copy all the configuration comms over.
		std::map<std::string, communicationsSettings, std::less<std::string> >::const_iterator ci;
		
		for (ci = l_configIter->second.communicationInterfaceList().begin(); ci != l_configIter->second.communicationInterfaceList().end(); ci++) {
			if (m_communicationInterfaceList.find(ci->first) == m_communicationInterfaceList.end()) {
				m_communicationInterfaceList[ci->first] = communicationsSettings(ci->second);
			}
		}
	}

	if (m_communicationInterfaceList.size() == 1) { // Set as the default.
		m_communicationInterfaceList.begin()->second.isDefault(true);
	}

}


bool equipmentSettings::validate(const std::string& libExt)
{
	std::string validatedFile = "";
	if (!curi::settings::libraries::checker::validateFile(m_library, m_config.equipmentPath(), libExt, validatedFile))
		return false;

	m_library = validatedFile;

	m_shortLibraryName = m_library.substr(m_library.find_last_of("/")+1);
	m_shortLibraryName = m_shortLibraryName.substr(0, m_shortLibraryName.find_first_of('.'));

	std::map<std::string, communicationsSettings, std::less<std::string> >::iterator iter;
	
	for (iter = m_communicationInterfaceList.begin(); iter != m_communicationInterfaceList.end(); iter++) {
		if (!iter->second.validate(m_config.communicationsPath(), libExt)) return false;
	}

	return true;
}

bool equipmentSettings::showAll(std::ostream& output, const std::string& indentor)
{
	output << indentor << "Equipment Name : " << m_equipmentName << std::endl;
	output << indentor << "Is Mapping     : " << (m_isMapping ? "True" : "False") << std::endl;
	output << indentor << "Library        : " << m_library << std::endl;
	output << indentor << "XML Settings   : " << m_xmlSettings << std::endl;

	if (settings().size() > 0) {
		std::map<std::string, std::string, std::less<std::string> >::const_iterator iter;
		output << indentor << "[Settings]" << std::endl;
		for (iter = settings().begin(); iter != settings().end(); iter++) {
			output << indentor << "  " << iter->first << " : " << iter->second << std::endl;
		}
	}

	if (m_communicationInterfaceList.size() > 0) {
		std::map<std::string, communicationsSettings, std::less<std::string> >::iterator iter;
		for (iter = m_communicationInterfaceList.begin(); iter != m_communicationInterfaceList.end(); iter++) {
			output << indentor << "[" << iter->first << "]" << std::endl;
			std::string indent = indentor; indent += std::string("  ");
			iter->second.showAll(output, indent);
		}
	}

	return true;
}

userInterface::userInterface(xmlNodePtr p_xml, const std::map<std::string, configEnv, std::less<std::string> >& configEnvs)
{
	m_shortLibraryName = "";
	m_commands.clear();

	m_communicationInterfaceList.clear();
	m_settings.clear();
// 	setDefaultEquipmentSettings(m_settings); // Find out what this does.

	updateXmlValue(p_xml, m_configuration, "ConfigRef");

	const std::map<std::string, configEnv, std::less<std::string> >::const_iterator l_configIter = configEnvs.find(m_configuration);

	if (l_configIter == configEnvs.end()) throw (0); // Come back to this.

	m_config = l_configIter->second;

	updateXmlValue(p_xml, m_accessID, "AccessName");
	updateXmlValue(p_xml, m_library, "Library"); strReplace(m_library, '\\', '/');
	m_ReferencesOnly = updateXmlBoolean(p_xml, "ReferencesOnly", true);
	updateXmlValue(p_xml, m_xmlSettings, "XML_SETTINGS"); strReplace(m_xmlSettings, '\\', '/');

	xmlNodePtr p_child = p_xml->xmlChildrenNode;

	while (nextValidXml(p_child)) {
		if ((!xmlStrcmp(p_child->name, (const xmlChar *)"CommunicationsList"))) {
			xmlNodePtr comm_elem = p_child->xmlChildrenNode;
			while (nextValidXml(comm_elem)) {
				std::string interfaceID;
				updateXmlValue(comm_elem, interfaceID, "AccessName");
				if (interfaceID.size() > 0) {
					std::map<std::string, communicationsSettings, std::less<std::string> >::const_iterator ci = l_configIter->second.communicationInterfaceList().find("AccessName");
					if (ci != l_configIter->second.communicationInterfaceList().end()) m_communicationInterfaceList[interfaceID] = communicationsSettings(ci->second, comm_elem);
					else m_communicationInterfaceList[interfaceID] = communicationsSettings(comm_elem);
				}
				comm_elem = comm_elem->next;
			}
		}
		else if ((!xmlStrcmp(p_child->name, (const xmlChar *)"InvokeCommand"))) {
			std::string l_cmd, l_tie, l_dirCmd;
			bool l_wait;
			updateXmlValue(p_child, l_cmd, "Command");
			updateXmlValue(p_child, l_tie, "tieTo");
			updateXmlValue(p_child, l_dirCmd, "useDirectCmd");
			l_wait = updateXmlBoolean(p_child, "MustWait", false);
			m_commands[l_cmd] = invokeCommand(l_cmd, l_tie, l_dirCmd, l_wait);
		}
		else if ((!xmlStrcmp(p_child->name, (const xmlChar *)"Settings"))) {
			updateXmlSettingsList(p_child, m_settings);
		}
		p_child = p_child->next;
	}

	if (!l_configIter->second.declaredCommsOnly()) {
		// Then we copy all the configuration comms over.
		std::map<std::string, communicationsSettings, std::less<std::string> >::const_iterator ci;
		
		for (ci = l_configIter->second.communicationInterfaceList().begin(); ci != l_configIter->second.communicationInterfaceList().end(); ci++) {
			if (m_communicationInterfaceList.find(ci->first) == m_communicationInterfaceList.end()) {
				m_communicationInterfaceList[ci->first] = communicationsSettings(ci->second);
			}
		}
	}

	if (m_communicationInterfaceList.size() == 1) { // Set as the default.
		m_communicationInterfaceList.begin()->second.isDefault(true);
	}
};

userInterface::~userInterface()
{
}

bool userInterface::validate(const std::string& libExt)
{
	std::string validatedFile = "";
	if (!curi::settings::libraries::checker::validateFile(m_library, m_config.userPath(), libExt, validatedFile))
		return false;

	m_library = validatedFile;

	m_shortLibraryName = m_library.substr(m_library.find_last_of("/")+1);
	m_shortLibraryName = m_shortLibraryName.substr(0, m_shortLibraryName.find_first_of('.'));

	std::map<std::string, communicationsSettings, std::less<std::string> >::iterator iter;
	
	for (iter = m_communicationInterfaceList.begin(); iter != m_communicationInterfaceList.end(); iter++) {
		if (!iter->second.validate(m_config.communicationsPath(), libExt)) return false;
	}

	return true;
}

bool userInterface::showAll(std::ostream& output, const std::string& indentor)
{
	output << indentor << "Access Name    : " << m_accessID << std::endl;
	output << indentor << "Library        : " << m_library << std::endl;
	output << indentor << "XML Settings   : " << m_xmlSettings << std::endl;

	if (m_commands.size() > 0) {
		Str2IvkCmdSettings::iterator iter;
		output << indentor << "[Invoke Commands]" << std::endl;
		for (iter = m_commands.begin(); iter != m_commands.end(); iter++) {
			output << indentor << "  " << iter->first << std::endl;
		}
	}

	if (settings().size() > 0) {
		std::map<std::string, std::string, std::less<std::string> >::const_iterator iter;
		output << indentor << "[Settings]" << std::endl;
		for (iter = settings().begin(); iter != settings().end(); iter++) {
			output << indentor << "  " << iter->first << " : " << iter->second << std::endl;
		}
	}

	if (m_communicationInterfaceList.size() > 0) {
		std::map<std::string, communicationsSettings, std::less<std::string> >::iterator iter;
		for (iter = m_communicationInterfaceList.begin(); iter != m_communicationInterfaceList.end(); iter++) {
			output << indentor << "[" << iter->first << "]" << std::endl;
			std::string indent = indentor; indent += std::string("  ");
			iter->second.showAll(output, indent);
		}
	}

	return true;
}



directAccessSettings::directAccessSettings(xmlNodePtr p_xml, const std::map<std::string, configEnv, std::less<std::string> >& configEnvs)
{
	m_settings.clear();
	m_commands.clear();
	m_communicationInterfaceList.clear();

	updateXmlValue(p_xml, m_configuration, "ConfigRef");

	const std::map<std::string, configEnv, std::less<std::string> >::const_iterator l_configIter = configEnvs.find(m_configuration);

	if (l_configIter == configEnvs.end()) throw (0); // Come back to this.

	m_config = l_configIter->second;

	updateXmlValue(p_xml, m_accessID, "AccessName");
	m_autoLoad = updateXmlBoolean(p_xml, "AutoLoad", true);

	xmlNodePtr p_child = p_xml->xmlChildrenNode;
	while (nextValidXml(p_child)) {
		if ((!xmlStrcmp(p_child->name, (const xmlChar *)"CommunicationsList"))) {
			xmlNodePtr comm_elem = p_child->xmlChildrenNode;
			while (nextValidXml(comm_elem)) {
				std::string interfaceID;
				updateXmlValue(comm_elem, interfaceID, "AccessName");
				if (interfaceID.size() > 0) {
					std::map<std::string, communicationsSettings, std::less<std::string> >::const_iterator ci = l_configIter->second.communicationInterfaceList().find("AccessName");
					if (ci != l_configIter->second.communicationInterfaceList().end()) m_communicationInterfaceList[interfaceID] = communicationsSettings(ci->second, comm_elem);
					else m_communicationInterfaceList[interfaceID] = communicationsSettings(comm_elem);
				}
				comm_elem = comm_elem->next;
			}
		}
		else if ((!xmlStrcmp(p_child->name, (const xmlChar *)"InvokeCommand"))) {
			std::string l_cmd, l_tie, l_dirCmd;
			bool l_wait;
			updateXmlValue(p_child, l_cmd, "Command");
			updateXmlValue(p_child, l_tie, "tieTo");
			updateXmlValue(p_child, l_dirCmd, "useDirectCmd");
			l_wait = updateXmlBoolean(p_child, "MustWait", false);
			m_commands[l_cmd] = invokeCommand(l_cmd, l_tie, l_dirCmd, l_wait);
		}

		else if ((!xmlStrcmp(p_child->name, (const xmlChar *)"Settings"))) {
			updateXmlSettingsList(p_child, m_settings);
		}
		p_child = p_child->next;
	}

	if (!l_configIter->second.declaredCommsOnly()) {
		// Then we copy all the configuration comms over.
		std::map<std::string, communicationsSettings, std::less<std::string> >::const_iterator ci;
		
		for (ci = l_configIter->second.communicationInterfaceList().begin(); ci != l_configIter->second.communicationInterfaceList().end(); ci++) {
			if (m_communicationInterfaceList.find(ci->first) == m_communicationInterfaceList.end()) {
				m_communicationInterfaceList[ci->first] = communicationsSettings(ci->second);
			}
		}
	}

	if (m_communicationInterfaceList.size() == 1) { // Set as the default.
		m_communicationInterfaceList.begin()->second.isDefault(true);
	}

}

bool directAccessSettings::validate(const std::string& libExt)
{
	std::map<std::string, communicationsSettings, std::less<std::string> >::iterator iter;
	
	for (iter = m_communicationInterfaceList.begin(); iter != m_communicationInterfaceList.end(); iter++) {
		if (!iter->second.validate(m_config.communicationsPath(), libExt)) return false;
	}

	return true;
}

bool directAccessSettings::showAll(std::ostream& output, const std::string& indentor)
{

	output << indentor << "Access Name    : " << m_accessID << std::endl;
	output << indentor << "Auto Load      : " << (m_autoLoad ? "True" : "False") << std::endl;

	if (m_commands.size() > 0) {
		Str2IvkCmdSettings::iterator iter;
		output << indentor << "[Invoke Commands]" << std::endl;
		for (iter = m_commands.begin(); iter != m_commands.end(); iter++) {
			output << indentor << "  " << iter->first << std::endl;
		}
	}

	if (settings().size() > 0) {
		std::map<std::string, std::string, std::less<std::string> >::const_iterator iter;
		output << indentor << "[Settings]" << std::endl;
		for (iter = settings().begin(); iter != settings().end(); iter++) {
			output << indentor << "  " << iter->first << " : " << iter->second << std::endl;
		}
	}

	if (m_communicationInterfaceList.size() > 0) {
		std::map<std::string, communicationsSettings, std::less<std::string> >::iterator iter;
		for (iter = m_communicationInterfaceList.begin(); iter != m_communicationInterfaceList.end(); iter++) {
			output << indentor << "[" << iter->first << "]" << std::endl;
			std::string indent = std::string("  ") + indentor;
			iter->second.showAll(output, indent);
		}
	}

	return true;
}

bool locationCodes::decodeLocation(const std::string& equipmentReference, const std::string& locationReference)
{
	m_errorCode = 0;
	m_errorStr = "";

	m_siteLocData.clearAll();
	std::string l_xml_equipRef;
	std::string l_xml_locRef;
	std::string l_equipRef("");
	std::string l_lookupRef = equipmentReference;
	std::string l_locRef = locationReference;
	std::transform(l_lookupRef.begin(), l_lookupRef.end(), l_lookupRef.begin(), tolower);
	std::transform(l_locRef.begin(), l_locRef.end(), l_locRef.begin(), tolower);

	bool foundCode = false;


#ifdef _USE_INTERNAL_XML_LOADER_
        char *l_confInMemory = NULL;
        int l_confInMemorySize = 0;

	// Use binary do do memory dump and not worry about line terminations
	std::fstream l_confFile(m_xmlFile.c_str(), std::ios::in | std::ios::binary);
	if (!l_confFile.bad()) {
		l_confFile.seekg(0, std::ios::end);
		std::ios::pos_type len = l_confFile.tellg();
		l_confFile.seekg(0, std::ios::beg); // Go back to begining
		l_confInMemory = new char [(unsigned int) len];
		if (NULL != l_confInMemory) l_confInMemorySize = (int) len;
		l_confFile.read(l_confInMemory, l_confInMemorySize);
		l_confFile.close();
	} 
#endif

	LIBXML_TEST_VERSION
	
	
	xmlLineNumbersDefault(1);

	xmlDocPtr doc;

#ifdef _USE_INTERNAL_XML_LOADER_
	if (NULL != l_confInMemory) doc = xmlParseMemory(l_confInMemory, l_confInMemorySize);
	delete [] l_confInMemory;
	l_confInMemorySize = 0;
#else
	doc = xmlParseFile(m_xmlFile.c_str());
#endif

	if (doc == NULL ) 
	{
		// Will parse here.
		m_errorCode = -1;
		m_errorStr = std::string("Unable to open xml file: ") + m_xmlFile;
		return false;
	}
	
	xmlValidCtxt cvp;
	
	cvp.userData = (void *) NULL;
	cvp.error    = (xmlValidityErrorFunc) NULL;
	cvp.warning  = (xmlValidityWarningFunc) NULL;
	if (!xmlValidateDocument(&cvp, doc)) {
		m_errorCode = -2;
		m_errorStr = std::string("XML file not valid: ") + m_xmlFile;
		xmlFreeDoc(doc);
		return false;
	}

	xmlNodePtr docRoot = NULL;
	if ((docRoot = xmlDocGetRootElement(doc)) == NULL) {
		m_errorCode = -3;
		m_errorStr = std::string("XML file has no root element: ") + m_xmlFile;
		xmlFreeDoc(doc);
		return false;
	}

	if (xmlStrcmp(docRoot->name, (const xmlChar *) "SITECONF")) 	{
		m_errorCode = -4;
		m_errorStr = std::string("XML file has no SITECONF element: ") + m_xmlFile;
		xmlFreeDoc(doc);
		return false;
	}

	xmlNodePtr cur = docRoot->xmlChildrenNode;


	while ((cur != NULL) && !foundCode) {
		if ((!xmlStrcmp(cur->name, (const xmlChar *)"Config"))) {

			std::string l_ref("");
			updateXmlValue(cur, l_ref, "equipID");
			// Get the EquipmentInfo now.
			xmlNodePtr eqInfo = cur->xmlChildrenNode;
			bool found = false;
			while ((eqInfo != NULL) && !found) {
				if ((!xmlStrcmp(eqInfo->name, (const xmlChar *)"EquipmentInfo"))) {
					std::string l_eq;
					updateXmlValue(eqInfo, l_eq, "EquipmentName");
					std::transform(l_eq.begin(), l_eq.end(), l_eq.begin(), tolower);
					if (l_lookupRef.compare(l_eq) == 0) { // Found our ref
						l_equipRef = l_ref;
						found = true; // Just terminate loop.
					}
				}
				eqInfo = eqInfo->next;
			}
		}
		else if ((!xmlStrcmp(cur->name, (const xmlChar *)"Map"))) {
			updateXmlValue(cur, l_xml_equipRef, "EquipRef");
			updateXmlValue(cur, l_xml_locRef, "MapReference");
			std::transform(l_xml_locRef.begin(), l_xml_locRef.end(), l_xml_locRef.begin(), tolower);

			if ((l_equipRef.compare(l_xml_equipRef) == 0) && 
				(l_locRef.compare(l_xml_locRef) == 0)) {
					std::string l_tmp;
					if (updateXmlValue(cur, l_tmp, "FirstSite")) {
						int32_t fs;
						sscanf(l_tmp.c_str(), "%d", &fs);
						m_siteLocData.firstSite(fs);
				}

				xmlNodePtr boxParam = cur->xmlChildrenNode;
				while (boxParam != NULL)
				{
					if ((!xmlStrcmp(boxParam->name, (const xmlChar *)"BoxParam"))) 
					{
						std::string l_s, l_x, l_y;
						updateXmlValue(boxParam, l_s, "Site");
						updateXmlValue(boxParam, l_x, "Xoffset");
						updateXmlValue(boxParam, l_y, "Yoffset");
						int32_t s, x, y;
						sscanf(l_s.c_str(), "%d", &s);
						sscanf(l_x.c_str(), "%d", &x);
						sscanf(l_y.c_str(), "%d", &y);
						m_siteLocData.addSite(s, x, y, 0);
					}
					boxParam = boxParam->next;
				}
				foundCode = true;
			}
		}
		cur = cur->next;
	}
	xmlFreeDoc(doc);
	return foundCode;
}
