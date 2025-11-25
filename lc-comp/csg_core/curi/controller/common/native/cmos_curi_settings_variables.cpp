#include "cmos_curi_platform.h"
#include "cmos_curi_types.h"
#include "cmos_curi_settings_variables.h"


curi::settings::variableAccess::variableAccess() : m_globalTable(m_masterGlobalTable)
{
    m_ownGlobalLookup = true;

	m_lookupTable.clear();
	m_globalTable.clear();
	m_failStr = ""; // This is causing unforseen errors, review "FAIL";
	m_failStrMap.clear();
	m_tieMap.clear();
	m_accessIdentifier = "";
	m_localIgnoreList.clear();
}

curi::settings::variableAccess::variableAccess(variableAccess& ref) : m_globalTable(ref.m_globalTable)
{
    m_ownGlobalLookup = false;
	m_lookupTable.clear();
	m_failStr = ""; // This is causing unforseen errors, review "FAIL";
	m_failStrMap.clear();
	m_tieMap.clear();
	m_accessIdentifier = "";
	m_localIgnoreList.clear();
}

curi::settings::variableAccess::variableAccess(variableAccess& ref, const std::string& accessIdentifier) : m_globalTable(ref.m_globalTable)
{
    m_ownGlobalLookup = false;
	m_lookupTable.clear();
	m_failStr = ""; // This is causing unforseen errors, review "FAIL";
	m_failStrMap.clear();
	m_tieMap.clear();
	m_accessIdentifier = accessIdentifier;
	m_localIgnoreList.clear();
}

curi::settings::variableAccess::~variableAccess()
{
	ClearAll();
}

void curi::settings::variableAccess::ClearAll(void)
{
	Str2Str::iterator tieIter;
	for (tieIter = m_tieMap.begin(); tieIter != m_tieMap.end(); tieIter++) {
		pStr2SiteString::iterator lIter = m_lookupTable.find(tieIter->first);
		if (lIter != m_lookupTable.end()) m_lookupTable.erase(lIter);
	}

	m_tieMap.clear();

	m_localIgnoreList.clear();

	// Now actually delete all the entries.
	if (m_lookupTable.size() > 0) {
		pStr2SiteString::iterator lIter;
		for (lIter = m_lookupTable.begin(); lIter != m_lookupTable.end(); lIter++) {
		    pStr2SiteString::iterator gIter = m_globalTable.find(lIter->first);
			if (gIter != m_globalTable.end()) {
				delete gIter->second;
				m_globalTable.erase(gIter);
			}
		}
		m_lookupTable.clear();
	}

	if (m_ownGlobalLookup) {
		pStr2SiteString::iterator gIter;
		for (gIter = m_globalTable.begin(); gIter != m_globalTable.end(); gIter++) {
			delete gIter->second;
		}
		m_globalTable.clear();
	}
}

void curi::settings::variableAccess::clearTies(void)
{
	Str2Str::iterator tieIter;
	for (tieIter = m_tieMap.begin(); tieIter != m_tieMap.end(); tieIter++) {
		pStr2SiteString::iterator lIter = m_lookupTable.find(tieIter->first);
		if (lIter != m_lookupTable.end()) m_lookupTable.erase(lIter);
	}

	m_tieMap.clear();
}


siteStrings* curi::settings::variableAccess::getSiteStrings(const std::string& token, bool createIfNotFound, bool& newToken)
{
	pStr2SiteString::iterator findIt = m_lookupTable.find(token);

	if (findIt == m_lookupTable.end()) {
		if ((findIt = m_globalTable.find(token)) != m_globalTable.end()) {
			m_lookupTable[token] = findIt->second; // Put it in the local table as is.
		}
		else if (createIfNotFound) { // Add new entry
			newToken = true;
			try {
				m_globalTable[token] = new siteStrings();
				findIt = m_globalTable.find(token);
				if (findIt == m_globalTable.end()) return NULL; // Something strange happened
			    m_lookupTable[token] = findIt->second; // Put it in the local table as is.
			} catch (...) { return NULL; } // Something strange here.
		}
		else {
			newToken = false;
			return NULL;
		}
	}

	return findIt->second;
}

bool curi::settings::variableAccess::tie(const std::string& tieFrom, const std::string& tieTo)
{
	pStr2SiteString::iterator findIt = m_lookupTable.find(tieFrom);

	if (findIt == m_lookupTable.end()) {
		if ((findIt = m_globalTable.find(tieFrom)) != m_globalTable.end()) {
			m_lookupTable[tieTo] = findIt->second; // Put it in the local table as is.
		}
		else {
		    try {
			    m_globalTable[tieFrom] = new siteStrings();
		    	findIt = m_globalTable.find(tieFrom);
			    if (findIt == m_globalTable.end()) return false; // Something strange happened
		        m_lookupTable[tieTo] = findIt->second; // Put it in the local table as is.
	        } catch (...) { return false; } // Something strange here.
		}
	}
	else { // Must tie reference to global table.
		try {
			pStr2SiteString::iterator findItGlobal = m_globalTable.find(tieFrom);
			if (findItGlobal == m_globalTable.end()) {
				m_globalTable[tieFrom] = new siteStrings();
				findItGlobal = m_globalTable.find(tieFrom);
				if (findItGlobal == m_globalTable.end()) return false; // Something strange happened
			}
			m_lookupTable[tieTo] = findItGlobal->second;
		} catch (...) { return false; }
	}
	
	m_tieMap[tieFrom] = tieTo;

	m_localIgnoreList[tieFrom] = true; // Ignore ties when getting the local variables.

	return true;
}

bool curi::settings::variableAccess::set(const std::string& token, int32_t value)
{
	// If we get here, we have found the value and need to set it.
	bool newToken = false;
	siteStrings *findIt = getSiteStrings(token, false, newToken);

	if (!findIt) return false;

	try {
		findIt->set(value, newToken);
	}
	catch (...) { return false; }

	return true;
}

bool curi::settings::variableAccess::set(const std::string& token, int32_t value, bool& newToken)
{
	// If we get here, we have found the value and need to set it.
	siteStrings *findIt = getSiteStrings(token, true, newToken);

	if (!findIt) return false;

	try {
		findIt->set(value, newToken);
	}
	catch (...) { return false; }

	return true;
}

bool curi::settings::variableAccess::set(const std::string& token, int32_t value, int32_t site)
{
	bool newToken = false;
	siteStrings *findIt = getSiteStrings(token, false, newToken);

	if (!findIt) return false;

	try {
		findIt->set(site, value, newToken);
	}
	catch (...) { return false; }

	return true;
}

bool curi::settings::variableAccess::set(const std::string& token, int32_t value, int32_t site, bool& newToken)
{
	siteStrings *findIt = getSiteStrings(token, true, newToken);

	if (!findIt) return false;

	try {
		findIt->set(site, value, newToken);
	}
	catch (...) { return false; }

	return true;
}


bool curi::settings::variableAccess::set(const std::string& token, int32_t value, const std::map<int, int>& siteMap)
{
	bool newToken = false;
	siteStrings *findIt =getSiteStrings(token, false, newToken);

	if (!findIt) return false;

	try {
		findIt->set(siteMap, value, newToken);
	}
	catch (...) { return false; }

	return true;
}

bool curi::settings::variableAccess::set(const std::string& token, int32_t value, const std::map<int, int>& siteMap, bool& newToken)
{
	siteStrings *findIt =getSiteStrings(token, true, newToken);

	if (!findIt) return false;

	try {
		findIt->set(siteMap, value, newToken);
	}
	catch (...) { return false; }

	return true;
}


bool curi::settings::variableAccess::set(const std::string& token, const std::string& value)
{
	bool newToken = false;
	siteStrings *findIt =getSiteStrings(token, false, newToken);

	if (!findIt) return false;

	try {
		findIt->set(value, newToken);
	}
	catch (...) { return false; }

	return true;
}

bool curi::settings::variableAccess::set(const std::string& token, const std::string& value, bool& newToken)
{
	siteStrings *findIt =getSiteStrings(token, true, newToken);

	if (!findIt) return false;

	try {
		findIt->set(value, newToken);
	}
	catch (...) { return false; }

	return true;
}


bool curi::settings::variableAccess::set(const std::string& token, const std::string& value, int32_t site)
{
	bool newToken = false;
	siteStrings *findIt =getSiteStrings(token, false, newToken);

	if (!findIt) return false;

	try {
		findIt->set(site, value, newToken);
	}
	catch (...) { return false; }

	return true;
}

bool curi::settings::variableAccess::set(const std::string& token, const std::string& value, int32_t site, bool& newToken)
{
	siteStrings *findIt =getSiteStrings(token, true, newToken);

	if (!findIt) return false;

	try {
		findIt->set(site, value, newToken);
	}
	catch (...) { return false; }

	return true;
}


bool curi::settings::variableAccess::set(const std::string& token, const std::string& value, const std::map<int, int>& siteMap)
{
	bool newToken = false;
	siteStrings *findIt =getSiteStrings(token, false, newToken);

	if (!findIt) return false;

	try {
		findIt->set(siteMap, value, newToken);
	}
	catch (...) { return false; }

	return true;
}

bool curi::settings::variableAccess::set(const std::string& token, const std::string& value, const std::map<int, int>& siteMap, bool& newToken)
{
	siteStrings *findIt =getSiteStrings(token, true, newToken);

	if (!findIt) return false;

	try {
		findIt->set(siteMap, value, newToken);
	}
	catch (...) { return false; }

	return true;
}



const std::string& curi::settings::variableAccess::get(const std::string& token, bool& unknownToken)
{
	siteStrings *findIt = getSiteStrings(token, false, unknownToken);

	if (!findIt) { unknownToken = true; return m_failStr; }

	unknownToken = false; // Exception was for some other reason

	try {
		return findIt->get(m_failStr, unknownToken);
	}
	catch (...) {}

	return m_failStr;
}


const std::string& curi::settings::variableAccess::get(const std::string& token, int32_t site, bool& unknownToken)
{
	siteStrings *findIt = getSiteStrings(token, false, unknownToken);

	if (!findIt) { unknownToken = true; return m_failStr; }

	unknownToken = false; // Exception was for some other reason

	try {
		return findIt->get(site, m_failStr, unknownToken);
	}
	catch (...) {}

	return m_failStr;
}


const std::map<int, std::string>& curi::settings::variableAccess::get(const std::string& token, const std::map<int, int>& siteMap, int2Str& outStrs, bool& unknownToken)
{
	siteStrings *findIt = getSiteStrings(token, false, unknownToken);

	if (!findIt) { unknownToken = true; return m_failStrMap; }

	unknownToken = false; // Exception was for some other reason

	try {
		return findIt->get(siteMap, outStrs, m_failStr, unknownToken);
	}
	catch (...) {}

	return m_failStrMap;
}


const std::map<int, std::string>& curi::settings::variableAccess::getAllSites(const std::string& token, bool& unknownToken)
{
	siteStrings *findIt = getSiteStrings(token, false, unknownToken);

	if (!findIt) { unknownToken = true; return m_failStrMap; }

	unknownToken = false; // Exception was for some other reason

	try {
		return findIt->getAllSites(m_failStr, unknownToken);
	}
	catch (...) {}

	return m_failStrMap;
}



bool curi::settings::variableAccess::getVariableList(std::vector<std::string>& localVariables)
{
	localVariables.clear();

	pStr2SiteString::iterator  lookIter;
	std::map<std::string, bool, std::less<std::string> >::iterator igIter;

		for (lookIter = m_lookupTable.begin(); lookIter != m_lookupTable.end(); lookIter++) {
			// Check ignore table
			if ((igIter = m_localIgnoreList.find(lookIter->first)) != m_localIgnoreList.end()) {
				if (igIter->second == false) localVariables.push_back(lookIter->first);
			}
			else localVariables.push_back(lookIter->first);
		}

	return false;
}

bool curi::settings::variableAccess::ignoreInLocal(const std::string& ignoreVariable)
{
	if (m_lookupTable.find(ignoreVariable) == m_lookupTable.end()) return false;

	m_localIgnoreList[ignoreVariable] = true;
	return true;
}


bool curi::settings::variableAccess::showLocalVariables(std::ostream& output, const std::string& indentor)
{
   if (m_lookupTable.size() == 0) return true;

	try {
		output << indentor << "[" << m_accessIdentifier << "]" << std::endl;
		pStr2SiteString::iterator varsIter;
		int2Str::const_iterator siteIter;
		bool uTok = false;
		for (varsIter = m_lookupTable.begin(); varsIter != m_lookupTable.end(); varsIter++) {
			output <<  indentor << varsIter->first;
			const int2Str& strs = varsIter->second->getAllSites("", uTok);
			if      (strs.size() == 0) output << " : <No Value Set>" << std::endl;
			else if (strs.size() == 1) output << " : " << strs.begin()->second << std::endl;
			else {
				output << std::endl;
				for (siteIter = strs.begin(); siteIter != strs.end(); siteIter++) {
					output << indentor << "  Site (" << siteIter->first << ") : " << siteIter->second << std::endl;
				}
			}
		}
		output <<  std::endl << std::endl;
	} catch (...) { return false; }
	return true;
}

bool curi::settings::variableAccess::showGlobalVariables(std::ostream& output, const std::string& indentor)
{
	try {
		output << indentor << "[Global Table]" << std::endl << std::endl;

		pStr2SiteString::iterator varsIter;
		int2Str::const_iterator siteIter;
		bool uTok = false;
		for (varsIter = m_globalTable.begin(); varsIter != m_globalTable.end(); varsIter++) {
			output << indentor << varsIter->first;
			const int2Str& strs = varsIter->second->getAllSites("", uTok);
			if      (strs.size() == 0) output << " : <No Value Set>" << std::endl;
			else if (strs.size() == 1) output << " : " << strs.begin()->second << std::endl;
			else {
				output << std::endl;
				for (siteIter = strs.begin(); siteIter != strs.end(); siteIter++) {
					output << indentor << "  Site (" << siteIter->first << ") : " << siteIter->second << std::endl;
				}
			}
		}
//		output << std::endl << indentor<< "[End Global Table]" << std::endl << std::endl;
		output << std::endl << std::endl;

	} catch (...) { return false; }
	return true;
}

bool curi::settings::variableAccess::showVariables(std::ostream& output, const std::string& indentor)
{
	bool ok = true;
	if (m_ownGlobalLookup) ok = showGlobalVariables(output, indentor);
	if (!ok) return false;

	ok = showLocalVariables(output, indentor);

	if (ok) {
		try {
		    if (m_tieMap.size() > 0) {
				std::string indent = indentor + std::string("  ");
				output << indent << "[Tie Maps]" << std::endl;
				Str2Str::iterator tieIter;
				for (tieIter = m_tieMap.begin(); tieIter != m_tieMap.end(); tieIter++) {
					output << indent << tieIter->second << " -> " << tieIter->first << std::endl;
				}
				output << std::endl << std::endl;
		    }
		} catch (...) { ok = false; }
	}
	return ok;
}

bool curi::settings::variableAccess::addListItem(const std::string& token, const std::string& header, const std::string& item)
{
	bool unknownToken = false;
	siteStrings *findIt = getSiteStrings(token, false, unknownToken);
	if (unknownToken || (NULL == findIt)) return false;

	try {
		return findIt->addListItem(header, item);
	}
	catch (...) {}
	return false;
}

bool curi::settings::variableAccess::addListItems(const std::string& token, const std::string& header, const std::vector<std::string>& items)
{
	bool unknownToken = false;
	siteStrings *findIt = getSiteStrings(token, false, unknownToken);
	if (unknownToken || (NULL == findIt)) return false;

	try {
		return findIt->addListItems(header, items);
	}
	catch (...) {}
	return false;
}

bool curi::settings::variableAccess::getListInfo(const std::string& token, int32_t& listSize, std::vector<std::string>& listHeaders)
{
	if (listHeaders.size() > 0) try { listHeaders.clear(); } catch (...) {}
	listSize = 0;

	bool unknownToken = false;
	siteStrings *findIt = getSiteStrings(token, false, unknownToken);
	if (unknownToken || (NULL == findIt)) return false;

	try {
		return findIt->getListInfo(listSize, listHeaders);
	}
	catch (...) {}

	return false;
}

bool curi::settings::variableAccess::getList(const std::string& token, const std::string& whichList, std::vector<std::string>& listElements)
{
	if (listElements.size() > 0) try { listElements.clear(); } catch (...) {}

	bool unknownToken = false;
	siteStrings *findIt = getSiteStrings(token, false, unknownToken);
	if ((NULL == findIt) || unknownToken) return false;

	bool ok = true;
	
	try { findIt->getList(whichList, listElements); }
	catch (...) { ok = false; }

	return ok;
}

