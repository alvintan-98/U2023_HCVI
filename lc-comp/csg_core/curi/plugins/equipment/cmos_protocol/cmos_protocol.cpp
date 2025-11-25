/*!
 * \file cmos_protocol.cpp
 *
 * \copyright 2006, Credence Systems Corporation, Integration Software Group
 *
 * A typical setup in the configuration file would be as follows:
 * \code
    <Equipment EquipmentName="MultiTest 9510" Library="cmos_protocol">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="10"/>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin> 7 </ErrorHardBin>
            <ErrorSoftBin> 9999 </ErrorSoftBin>
            <stringSetting token="Sites Supported" value="4"/>
        </Settings>
    </Equipment>
    \endcode
 *
 */

#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>
#include <sstream>


//////////////////////////////////////////////////////////////////////////

const std::string& binStatus(endTestStatus ets, std::string& rStr);


const std::string& binStatus(endTestStatus ets, std::string& rStr)
{
	switch (ets) {
		case TEST_ERROR : rStr = "TEST_ERROR"; break;
		case TEST_PASS  : rStr = "TEST_PASS"; break;
		case TEST_FAIL  : rStr = "TEST_FAIL"; break;
		case TEST_OVER  : rStr = "TEST_OVER"; break;
		case TEST_SKIP  : rStr = "TEST_SKIP"; break;
	}
	return rStr;
};

//////////////////////////////////////////////////////////////////////////

class theHandler : public curi::plugins::equipment {
private:
	bool m_useSiteNumber;
	bool m_useSoftBin;
	bool m_useHardBin;
	bool m_useDeviceNumber;
	bool m_useSoftBinID;
	bool m_useHardBinID;
	bool m_useRetest;
	bool m_useStatus;
	std::string m_infoSeperator;
	std::string m_groupSeperator;



public:
    theHandler(curi::plugins::equipment_controller& cCtrl,
               const std::string& name,
               const std::string& rev);

    bool InitEquipment(void);
    bool StartAutoTest(void);
    bool GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt);
    bool BinOut(const binInfoArray& binMap);
};

//////////////////////////////////////////////////////////////////////////

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& cCtrl)
{
    theHandler *handler = new theHandler(cCtrl, "CMOS Protocol", "1.0");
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

	m_useSoftBin = false;
	m_useHardBin = true;
	m_useDeviceNumber = false;
	m_useSiteNumber = true;
	m_useSoftBinID = false;
	m_useHardBinID = false;
	m_useRetest = false;
	m_useStatus = false;
	m_infoSeperator = " ";
	std::string m_groupSeperator = ", ";
}

//////////////////////////////////////////////////////////////////////////
//
// User Initialization function.
//
// Here we query the configuation file to see how many sites the equipment
// supports. If the configuration file does not set teh "Sites Supported"
// setting, the default to single site mode.
//

bool theHandler::InitEquipment(void)
{
    CURI_LONG l_nSites = 1;

	std::string l_reply("");
	if (!ctrl().curiQuery("Sites Supported?", l_reply)) {
		// As this is TTL, we allow the config file to set the
		// sites supported if the communications driver is not able to.
		if (!ctrl().getL("Sites Supported", l_nSites)) l_nSites = 1;
		else { // Vaidate that we can support this number of sites.
				std::ostringstream l_os;
				l_os << "Sites Supported " << l_nSites;
				if (!ctrl().curiQuery(l_os.str(), l_reply)) l_nSites = 1;
		}
	}
	else {
		if (l_reply.length() < 1) l_nSites = 1;
		else sscanf(l_reply.c_str(), "%ld", &l_nSites);
	}

	if (l_nSites < 1) l_nSites = 1; // just to be sure.

	ctrl().sitesSupported(l_nSites);

    return true;
}

//////////////////////////////////////////////////////////////////////////
//
// User Start Function
//

bool theHandler::StartAutoTest(void)
{
    // As this is a start, lets clear the communications first.

    if (!ctrl().clearAllComms()) return false;

    // set the Robot ID if available.
    std::string l_reply("");
    std::string l_cmd("");
    if (ctrl().getS("RobotIDCommand", l_cmd)) {
	ctrl().curiQuery(l_cmd, l_reply);
	ctrl().setS("RobotID", l_reply);
    }

    // Return the condition of the write command.

    return ctrl().curiWrite("Start Auto Test");
}

//////////////////////////////////////////////////////////////////////////
//
// Ready To Test? function.
//
//

bool theHandler::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
{
	bool l_haveSite = false;
	bool l_retest = false;

	std::string l_reply("");
	if (!ctrl().curiQuery("Status?", l_reply)) return false;



	// Later we will allow such feedback as Start of lot, start of wafer etc.

	if (l_reply.compare("End of Lot") != 0)    { evt = END_LOT; return false; }
	if (l_reply.compare("End of Wafer") != 0)  { evt = END_MAP; return false; }
	if (l_reply.compare("End of SubLot") != 0) { evt = END_SUB_LOT; return false; }

	if (
		(l_reply.compare("Active Sites") != 0) ||
		(l_retest = (l_reply.compare("Retest Sites") != 0))
		)return false;


	std::string l_query = l_reply + "?";
	if (!ctrl().curiQuery(l_query, l_reply)) return false;
	if (l_reply.length() < 1) return false;

	std::istringstream l_is(l_reply);

	int32_t l_currentSite = -1;
	bool l_breakout = false;
	while (!l_is.eof()) {
		l_is >> l_currentSite;
		if (l_currentSite > -1) {
			activeDuts[l_currentSite] = (l_retest ? 2 : 1);
			l_haveSite = true;
		}
		else l_breakout = true;
	};

	if (l_haveSite) evt = START_DEVICE;
	return l_haveSite;
}


//////////////////////////////////////////////////////////////////////////
//
// User Send Bin Info function
//
// Build up the output buffer using the defined protocol.
//
//

bool theHandler::BinOut(const binInfoArray& binMap)
{
    std::string binOut("");

    binInfoArray::const_iterator binIter;

	std::ostringstream l_os;

    binIter = binMap.begin();
	while (binIter != binMap.end()) {
		// if (m_useDeviceNumber) l_os << binIter->second.deviceNumber << m_infoSeperator;
		if (m_useSiteNumber) l_os << binIter->second.siteNumber;
		if (m_useSoftBin)    l_os << m_infoSeperator << binIter->second.softBin;
		if (m_useSoftBinID)  l_os << m_infoSeperator << binIter->second.softBinID;
		if (m_useHardBin)    l_os << m_infoSeperator << binIter->second.hardBin;
		if (m_useHardBinID)  l_os << m_infoSeperator << binIter->second.hardBinID;
		if (m_useRetest)     l_os << m_infoSeperator << (binIter->second.retest ? "retest" : "test");
		if (m_useStatus)     {
			std::string l_binStatus("UNKNOWN_STATUS");
			l_os << m_infoSeperator << binStatus(binIter->second.status, l_binStatus);
		}
		binIter++;
		if (binIter != binMap.end()) l_os << m_groupSeperator; 
    }

	return ctrl().curiWrite(l_os.str());
}

