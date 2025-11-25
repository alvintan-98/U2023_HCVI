/*!
 * \addtogroup fullsitesDriver fullsites
 * \ingroup curiEquipModules
 *
 * \section curifullsitesDriver fullsites Module
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH>Communication Layer<TH>Mapping
 * <TR><TD>\ref curiNiGpibComms <TD>No
 * </TABLE><br>
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">fullsites Specific Settings
 * <TR><TH>Setting Token<th>Type</th><TH>Default Value<TH>Description
 * <tr><td>USE_FR_COMMAND</td>                <td>bool</td><td>FALSE</td><td>Send "FR?" before first device, "FR1" indicates handler ready to autotest.</td></tr>
 * <tr><td>BIN_TYPE</td>                      <td>string</td><td>"HARD"</td><td>Hard bin is used if value is not "SOFT"</td></tr>
 * <tr><td>BINON Retry Count</td>             <td>long</td><td>2</td><td>How many times to retry sending binning info before failure.</td></tr>
 * <tr><td>BINON Retry Read Count</td>        <td>long</td><td>2</td><td>How many times to retry to see if the handler echo is read correctly. </td></tr>
 * <tr><td>BINON Seperator</td>               <td>string</td><td>":"</td><td>Bin separation character</td></tr>
 * <tr><td>BINON InactiveSite</td>            <td>long</td><td>0</td><td>Bin to use for inactive sites</td></tr>
 * <tr><td>FULLSITES Sets Sites Supported</td><td>bool</td><td>FALSE</td><td>If set, use the FULLSITES response to calculate the sites supported by the equipment.</td></tr>
 * <tr><td>Sites Supported</td>               <td>long</td><td>32</td><td>Default maximum sites supported</td></tr>
 * <tr><td>Site Translation Supported</td>    <td>bool</td><td>FALSE</td><td>Allows for a single site operation translation, i.e., the first active site will be treated as site 0.</td></tr>
 * </TABLE>
 *
 * \sa \ref curiAllEquipSettings
 *
 * \par Example Configuration File Entry
 *
 * \code
    <Equipment EquipmentName="Epson Series" Library="fullsites">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="10"/>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin> 7</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <stringSetting token="Min Hard Bin" value="1"/>
            <stringSetting token="Max Hard Bin" value="15"/>
            <boolSetting token="USE_FR_COMMAND" value="TRUE"/>
            <boolSetting token="FULLSITES Sets Sites Supported" value="TRUE"/>
        </Settings>
    </Equipment>

    <Equipment EquipmentName="Epson NS Series" Library="fullsites">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="10"/>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin>0</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <stringSetting token="Min Hard Bin" value="1"/>
            <stringSetting token="Max Hard Bin" value="15"/>
            <boolSetting token="USE_FR_COMMAND" value="TRUE"/>
            <boolSetting token="FULLSITES Sets Sites Supported" value="TRUE"/>
        </Settings>
    </Equipment>

    <Equipment EquipmentName="HT8080" Library="fullsites">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="10"/>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin>0</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <stringSetting token="Min Hard Bin" value="1"/>
            <stringSetting token="Max Hard Bin" value="15"/>
            <boolSetting token="USE_FR_COMMAND" value="FALSE"/>
        </Settings>
    </Equipment>

    <Equipment EquipmentName="Ismeca NX32" Library="fullsites">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="10"/>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin>0</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <stringSetting token="Min Hard Bin" value="1"/>
            <stringSetting token="Max Hard Bin" value="15"/>
            <boolSetting token="USE_FR_COMMAND" value="FALSE"/>
            <boolSetting token="FULLSITES Sets Sites Supported" value="FALSE"/>
            <stringSetting token="Sites Supported" value="32"/>
        </Settings>
    </Equipment>

    <Equipment EquipmentName="MCT" Library="fullsites">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="10"/>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin>0</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <stringSetting token="Min Hard Bin" value="1"/>
            <stringSetting token="Max Hard Bin" value="15"/>
            <boolSetting token="USE_FR_COMMAND" value="TRUE"/>
            <boolSetting token="FULLSITES Sets Sites Supported" value="TRUE"/>
        </Settings>
    </Equipment>

    <Equipment EquipmentName="Mirae 5500" Library="fullsites">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="10"/>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin>0</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <stringSetting token="Min Hard Bin" value="1"/>
            <stringSetting token="Max Hard Bin" value="10"/>
            <boolSetting token="USE_FR_COMMAND" value="TRUE"/>
            <boolSetting token="FULLSITES Sets Sites Supported" value="TRUE"/>
            <stringSetting token="BINON Seperator" value=" "/>
            <stringSetting token="BINON InactiveSite" value="10"/>
            <boolSetting token="AutoStart" value="TRUE"/>
        </Settings>
    </Equipment>

    <Equipment EquipmentName="NorthWave" Library="fullsites">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="10"/>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin>0</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <stringSetting token="Min Hard Bin" value="1"/>
            <stringSetting token="Max Hard Bin" value="15"/>
            <boolSetting token="USE_FR_COMMAND" value="TRUE"/>
            <boolSetting token="FULLSITES Sets Sites Supported" value="TRUE"/>
        </Settings>
    </Equipment>

    <Equipment EquipmentName="Seiko" Library="fullsites">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="10"/>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin>0</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <stringSetting token="Min Hard Bin" value="1"/>
            <stringSetting token="Max Hard Bin" value="15"/>
            <boolSetting token="USE_FR_COMMAND" value="TRUE"/>
            <boolSetting token="FULLSITES Sets Sites Supported" value="TRUE"/>
        </Settings>
    </Equipment>

    <Equipment EquipmentName="Symtek" Library="fullsites">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="10"/>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin>0</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <stringSetting token="Min Hard Bin" value="1"/>
            <stringSetting token="Max Hard Bin" value="15"/>
            <boolSetting token="USE_FR_COMMAND" value="TRUE"/>
            <boolSetting token="FULLSITES Sets Sites Supported" value="TRUE"/>
        </Settings>
    </Equipment>

    <Equipment EquipmentName="Synax" Library="fullsites">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="10"/>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin>0</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <stringSetting token="Min Hard Bin" value="1"/>
            <stringSetting token="Max Hard Bin" value="15"/>
            <boolSetting token="USE_FR_COMMAND" value="TRUE"/>
            <boolSetting token="FULLSITES Sets Sites Supported" value="TRUE"/>
        </Settings>
    </Equipment>

    <Equipment EquipmentName="TechWing" Library="fullsites">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="10"/>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin>0</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <stringSetting token="Min Hard Bin" value="1"/>
            <stringSetting token="Max Hard Bin" value="15"/>
            <boolSetting token="USE_FR_COMMAND" value="FALSE"/>
            <boolSetting token="FULLSITES Sets Sites Supported" value="TRUE"/>
        </Settings>
    </Equipment>
    
    <Equipment EquipmentName="SEIKO EPSON GPIB" Library="fullsites">
	    <CommunicationsList>
            <GPIB_IF PrimaryAddress="1"/>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin> 7</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <stringSetting token="Min Hard Bin" value="1"/>
            <stringSetting token="Max Hard Bin" value="15"/>
            <stringSetting token="Sites Supported" value="32"/>
        </Settings>
    </Equipment>
    
    <Equipment EquipmentName="SEIKO EPSON GPIB RETEST" Library="fullsites">
	    <CommunicationsList>
            <GPIB_IF PrimaryAddress="1"/>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin> 7</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <stringSetting token="Min Hard Bin" value="1"/>
            <stringSetting token="Max Hard Bin" value="15"/>
            <stringSetting token="Sites Supported" value="32"/>
        </Settings>
    </Equipment>
    
    <Equipment EquipmentName="SEIKO EPSON GPIB SP" Library="fullsites">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="1"/>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin> 7</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <stringSetting token="Min Hard Bin" value="1"/>
            <stringSetting token="Max Hard Bin" value="15"/>
            <stringSetting token="Sites Supported" value="32"/>
        </Settings>
    </Equipment> 
	
    <Equipment EquipmentName="Synax 1701 GPIB" Library="fullsites">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="1"/>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin>0</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <stringSetting token="Sites Supported" value="32"/>
            <stringSetting token="Min Hard Bin" value="1"/>
            <stringSetting token="Max Hard Bin" value="15"/>
        </Settings>
    </Equipment>
 * \endcode
 *
 */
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
	uint32_t m_FullsitesSiteCount;
	std::string m_binOnSep; // the MR 5500 uses space instead of colon.
	int32_t m_binOnInactive; // the MR 5500 uses bin 10 instead of 0.
	std::string m_binStrTemplate;
	int32_t m_binOutRetries;
	int32_t m_readRetries;
        bool m_singleSiteTranslation;
        int32_t m_singleSiteValue;
        bool m_useTranslatedSites;
        bool m_onFirstTestForSingleSite;
	bool m_SRM206_bin;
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
    m_singleSiteTranslation = false;
    m_singleSiteValue = 0;
    m_useTranslatedSites = false;
    m_onFirstTestForSingleSite = false;
	m_SRM206_bin=false;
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
	CURI_LONG tempBinOutRetries = 0;
	if (!ctrl().getL("BINON Retry Count", tempBinOutRetries)) m_binOutRetries = 2;
	else m_binOutRetries = tempBinOutRetries;
	
	CURI_LONG tempReadRetries = 0;
	if (!ctrl().getL("BINON Retry Read Count", tempReadRetries)) m_readRetries = 2;
	else m_readRetries = tempReadRetries;

	if (!ctrl().getS("BINON Seperator", m_binOnSep)) m_binOnSep = ":";
	
	CURI_LONG tempBinOnInactive = 0;
	if (!ctrl().getL("BINON InactiveSite", tempBinOnInactive)) m_binOnInactive = 0;
	else m_binOnInactive = tempBinOnInactive;

    ctrl().getB("SRM206 bin", m_SRM206_bin);	
	if ((m_binOnInactive < 0) || (m_binOnInactive > 15)) m_binOnInactive = 0; // safety check for single hex char.

    if (!ctrl().getB("FULLSITES Sets Sites Supported", m_FullsitesSetsSiteCount)) m_FullsitesSetsSiteCount = false;

	if (!m_FullsitesSetsSiteCount) {
	    CURI_LONG l_nSites = 32;
	    if (!ctrl().getL("Sites Supported", l_nSites)) l_nSites = 32;
		ctrl().sitesSupported(l_nSites);
	}

    ctrl().getB("Site Translation Supported", m_useTranslatedSites);

    return true;
}
//////////////////////////////////////////////////////////////////////////

bool theHandler::makeBinOnTemplate(const std::string& fullsitesStr)
{
		if (_STRNICMP_("Fullsites ", fullsitesStr.c_str()) != 0) return false;
		m_binStrTemplate = "";
		if(!m_SRM206_bin)
			m_FullsitesSiteCount = (fullsitesStr.length() - strlen("Fullsites ")) * 4;
		else
			m_FullsitesSiteCount = fullsitesStr.length() - strlen("Fullsites ");	
		char buf[256];
		sprintf(buf, "%X", m_binOnInactive);
		for (uint32_t idx = 0; idx < m_FullsitesSiteCount; idx++) {
			if (idx && !(idx%8)) m_binStrTemplate += ",";
			m_binStrTemplate += buf;
		}
		m_binStrTemplate += ";";
		return true;
}

bool theHandler::StartAutoTest(void)
{
	// This is called each time the start button on front panel is pressed.

	std::string reply("");
	if (m_useFRcmd) {
		if (!ctrl().curiQuery("FR?", reply)) return false;

		if (_STRNICMP_("FR1", reply.c_str()) != 0) {
			if (m_autoStart) ctrl().curiWrite("START");
			return false;
		}
		else m_firstTest = true;

	}

    // set the Robot ID if available.
    std::string l_reply("");
    std::string l_cmd("");
    if (ctrl().getS("RobotIDCommand", l_cmd)) {
	ctrl().curiQuery(l_cmd, l_reply);
	ctrl().setS("RobotID", l_reply);
    }

	if (m_FullsitesSetsSiteCount) {
		std::string reply("");
		if (!ctrl().curiQuery("FULLSITES?", reply)) return false;
		if (!makeBinOnTemplate(reply)) return false;
		ctrl().sitesSupported(m_FullsitesSiteCount);
	}

    m_onFirstTestForSingleSite = m_useTranslatedSites;

    return true;
}


//////////////////////////////////////////////////////////////////////////

bool theHandler::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
{
	CURI_LONG l_spoll = 0;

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

	std::vector<uint32_t> l_allSites;

	size_t l_fsLen = reply.length();
	size_t l_startPos = strlen("Fullsites ");

        bool foundSites = false;

	while (l_startPos < l_fsLen) {
		std::string l_subSites = reply.substr(l_startPos, 8);
		uint32_t l_curSet = 0;
		if (1 != sscanf(l_subSites.c_str(), "%X", &l_curSet)) return false;
                foundSites |= (l_curSet != 0);
		l_allSites.push_back(l_curSet);
		l_startPos += 8;
	}

        if (!foundSites) return false;

        if (m_onFirstTestForSingleSite) {
            size_t vIdx, mIdx;
	    int32_t sCnt = 0;
            for (vIdx = 0; vIdx < l_allSites.size(); vIdx++) {
                if (l_allSites[vIdx]) {
                    uint32_t mask = 0x01;
                    for (mIdx = 0, mask = 0x01; mIdx < 32; mIdx++, mask <<= 1) {
                        if (l_allSites[vIdx] & mask) {
                            sCnt++;
                            m_singleSiteValue = (vIdx * 32) + mIdx;
                        }
                    }
                }
	    }
	    if (1 == sCnt) m_singleSiteTranslation = true;
            m_onFirstTestForSingleSite = false;
        }
        if (m_singleSiteTranslation) {
             uint32_t vec  = m_singleSiteValue / (sizeof(char)*sizeof(uint32_t));
             uint32_t data = m_singleSiteValue % (sizeof(char)*sizeof(uint32_t));
             if (vec < l_allSites.size()) {
                 if (l_allSites[vec] & (0x01 << data)) {
		    evt = START_DEVICE;
                    activeDuts[0] = 1;
                 }
             }
        }
        else {
	    size_t l_test_size = ctrl().sitesSupported();
	    if ((l_allSites.size() * 32) < l_test_size) l_test_size = l_allSites.size() * 32;

	    size_t idx, arrayRef;
	    for (idx=0, arrayRef = 0; idx < l_test_size; idx++, arrayRef = idx>>5) {
		activeDuts[idx] = ((l_allSites.rbegin()[arrayRef] & (0x01 << idx%32)) ? 1 : 0);
		if (1 == activeDuts[idx]) evt = START_DEVICE;
	    }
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
		int32_t bin = (m_BinTypeIsHardBin ? binIter->second.hardBin : binIter->second.softBin);
		// now find where to put the bin in the string.
		int32_t sn = binIter->second.siteNumber;
                if (m_singleSiteTranslation) sn = m_singleSiteValue;
		size_t l_strPos = siteZeroPos - sn - (sn/8);
		unsigned char chBin = ((bin < 10) ? ('0' + (unsigned char )bin) : ('A' + (unsigned char )(bin-10)));
		l_binning[l_strPos] = chBin;
    }

	std::string reply("");

	std::string l_binStr("BINON");
	l_binStr += m_binOnSep + l_binning;

	
	for (int32_t retryCount = 0; retryCount < m_binOutRetries; retryCount++) {
		if (!ctrl().curiWrite(l_binStr)) return false; // comms error
		if(m_SRM206_bin) return true;
		for (int32_t idx = 0; idx < m_readRetries; idx++) {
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

