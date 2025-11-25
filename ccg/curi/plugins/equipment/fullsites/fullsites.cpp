// Copyright (c) 2009, LTX-Credence Corporation
// Copyright (c) 2001, Credence Systems Corporation, International Applications
// 
//  fullsites.cpp :
//  Supports the fullsites protocol
//
//	Version 1.0
//	Updated by: Andrew Gilligan
//	Last Update: 4/10/2009
//	Update Notes: Converted from the Epson driver
//

#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>

#define SRQ_VALID  0x40
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

class theHandler : public curi::plugins::equipment {
	bool m_autoStart;
	bool m_useFRcmd;
	bool m_firstTest;
	bool m_FullsitesSetsSiteCount;
	bool m_BinTypeIsHardBin;
	unsigned long m_FullsitesSiteCount;
	std::string m_binOnSep; // the MR 5500 uses space instead of colon.
	long m_binOnInactive; // the MR 5500 uses bin 10 instead of 0.
	std::string m_binStrTemplate;
	long m_binOutRetries;
	long m_readRetries;
public:
    theHandler(curi::plugins::equipment_controller& cCtrl,
               const std::string& name,
               const std::string& rev);

    bool InitEquipment(void);
    bool StartAutoTest(void);
	bool makeBinOnTemplate(const std::string& fullsitesStr);
    bool GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt);
    bool BinOut(const binInfoArray& binMap);
};

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& ctrl) 
{
	theHandler *handler = new theHandler(ctrl, "Fullsites", "1.0");
	return handler;
}

CMOS_CURI_CLEAR_EQUIPMENT curi_clear_equipment(curi::plugins::equipment* thisRobot)
{
    if (NULL == thisRobot) return false;
    delete (theHandler *) thisRobot;
    return true;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

theHandler::theHandler(curi::plugins::equipment_controller& cCtrl,
                       const std::string& name,
                       const std::string& rev) : equipment(cCtrl)
{
    driverID(name);
    driverRevision(rev);
	m_autoStart = false;
    m_useFRcmd = false;
	m_firstTest = false;
	m_BinTypeIsHardBin = true;
	m_FullsitesSiteCount = 0;
	m_FullsitesSetsSiteCount = false;
	m_binOnSep = ":";
	m_binOnInactive = 0;
	m_binStrTemplate = "";
	m_binOutRetries = 2;
	m_readRetries = 1;
}


//////////////////////////////////////////////////////////////////////////

bool theHandler::InitEquipment(void)
{

	if (!ctrl().getB("AutoStart", m_autoStart)) m_autoStart = false;
    if (!ctrl().getB("USE_FR_COMMAND", m_useFRcmd)) m_useFRcmd = false;

	std::string reply("");
	if (ctrl().getS("BIN_TYPE", reply)) {
		if (_STRNICMP_("SOFT", reply.c_str()) == 0) m_BinTypeIsHardBin = false;
	}

	if (!ctrl().getL("BINON Retry Count", m_binOutRetries)) m_binOutRetries = 2;
	if (!ctrl().getL("BINON Retry Read Count", m_readRetries)) m_readRetries = 2;
	if (!ctrl().getS("BINON Seperator", m_binOnSep)) m_binOnSep = ":";
	if (!ctrl().getL("BINON InactiveSite", m_binOnInactive)) m_binOnInactive = 0;

	if ((m_binOnInactive < 0) || (m_binOnInactive > 15)) m_binOnInactive = 0; // safty check for single hex char.

    if (!ctrl().getB("FULLSITES Sets Sites Supported", m_FullsitesSetsSiteCount)) m_FullsitesSetsSiteCount = false;

	if (!m_FullsitesSetsSiteCount) {
	    long l_nSites = 32;
	    if (!ctrl().getL("Sites Supported", l_nSites)) l_nSites = 32;
		ctrl().sitesSupported(l_nSites);
	}

	return true;
}
//////////////////////////////////////////////////////////////////////////

bool theHandler::makeBinOnTemplate(const std::string& fullsitesStr)
{
		if (_STRNICMP_("Fullsites ", fullsitesStr.c_str()) != 0) return false;
		m_FullsitesSiteCount = (fullsitesStr.length() - strlen("Fullsites ")) * 4;
		char buf[256];
		sprintf(buf, "%lX", m_binOnInactive);
		for (unsigned long idx = 0; idx < m_FullsitesSiteCount; idx++) {
			if (idx && !(idx%8)) m_binStrTemplate += ",";
			m_binStrTemplate += buf;
		}
		m_binStrTemplate += ";";
		return true;
}

bool theHandler::StartAutoTest(void)
{
	// This is called each time the start button on front panel is pressed.
    if (!ctrl().clearAllComms()) return false;

	std::string reply("");
	if (m_useFRcmd) {
		if (!ctrl().curiQuery("FR?", reply)) return false;

		if (_STRNICMP_("FR1", reply.c_str()) != 0) {
			if (m_autoStart) ctrl().curiWrite("START");
			return false;
		}
		else m_firstTest = true;

	}

	if (m_FullsitesSetsSiteCount) {
		std::string reply("");
		if (!ctrl().curiQuery("FULLSITES?", reply)) return false;
		if (!makeBinOnTemplate(reply)) return false;
		ctrl().sitesSupported(m_FullsitesSiteCount);
	}

	return true;
}


//////////////////////////////////////////////////////////////////////////

bool theHandler::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
{
	long l_spoll = 0;

	if (m_useFRcmd && m_autoStart && m_firstTest) { // We can go straight to FULLSITES if FR? returned FR1 on the first test.
		m_firstTest = false;
		bool ok = true;
		unsigned char l_rsp = 0;
		do {
			ok = ctrl().directCommand("DIRECT_RSP", l_rsp); // Non blocking poll, just to clear out buffer if there.
		} while (ok && (l_rsp & SRQ_VALID));
	}
	else { // Need Handler to let us know it is ready.
		if (!ctrl().directCommand("SERIAL_POLL", l_spoll)) return false;

		if ((l_spoll & SRQ_VALID) != SRQ_VALID) return false;
	}

	//
	// If we get this far, then should be ready to test.
	// 
	// Need to add Jam recovery that is part of the mirae.
	//
	// Check if devices in socket.
	//

    std::string reply("");
	// Get the sites to test.

	if (!ctrl().curiQuery("FULLSITES?", reply)) return false;
	if (_STRNICMP_("Fullsites ", reply.c_str()) != 0) return false;
	
	if (!m_FullsitesSiteCount) {
		if (!makeBinOnTemplate(reply)) return false;
	}

	std::vector<unsigned long> l_allSites;

	size_t l_fsLen = reply.length();
	size_t l_startPos = strlen("Fullsites ");

	while (l_startPos < l_fsLen) {
		std::string l_subSites = reply.substr(l_startPos, 8);
		unsigned long l_curSet = 0;
		if (1 != sscanf(l_subSites.c_str(), "%lX", &l_curSet)) return false;
		l_allSites.push_back(l_curSet);
		l_startPos += 8;
	}

	size_t l_test_size = ctrl().sitesSupported();
	if ((l_allSites.size() * 32) < l_test_size) l_test_size = l_allSites.size() * 32;

	size_t idx, arrayRef;
	for (idx=0, arrayRef = 0; idx < l_test_size; idx++, arrayRef = idx>>5) {
		activeDuts[idx] = ((l_allSites.rbegin()[arrayRef] & (0x01 << idx%32)) ? 1 : 0);
		if (1 == activeDuts[idx]) evt = START_DEVICE;
	}

	return ((evt == START_DEVICE) ? true : false);
}

//////////////////////////////////////////////////////////////////////////

bool theHandler::BinOut(const binInfoArray& binMap)
{
	std::string l_binning = m_binStrTemplate;

    binInfoArray::const_iterator binIter;

	size_t siteZeroPos = l_binning.length() - 2; // one for zero based references, one to remove the last ";"

    for (binIter = binMap.begin(); binIter != binMap.end(); binIter++) {
		long bin = (m_BinTypeIsHardBin ? binIter->second.hardBin : binIter->second.softBin);
		// now find where to put the bin in the string.
		size_t l_strPos = siteZeroPos - binIter->second.siteNumber - (binIter->second.siteNumber/8);
		unsigned char chBin = ((bin < 10) ? ('0' + (unsigned char )bin) : ('A' + (unsigned char )(bin-10)));
		l_binning[l_strPos] = chBin;
    }

	std::string reply("");

	std::string l_binStr("BINON");
	l_binStr += m_binOnSep + l_binning;

	
	for (long retryCount = 0; retryCount < m_binOutRetries; retryCount++) {
		if (!ctrl().curiWrite(l_binStr)) return false; // comms error
		for (long idx = 0; idx < m_readRetries; idx++) {
			if (!ctrl().curiRead(reply)) return false; 
			if (_STRNICMP_("ECHO", reply.c_str()) == 0) {
				idx = m_readRetries; // To be sure we break out on echo.
				size_t echoStart = reply.find_first_of("0123456789ABCDEabcde", strlen("echo"));
				if (_STRNICMP_(l_binning.c_str(), reply.substr(echoStart).c_str()) == 0) {
					ctrl().curiWrite("ECHOOK");
					return true;
				}
				else ctrl().curiWrite("ECHONG");
			}
		}
	}

    return false;
}
