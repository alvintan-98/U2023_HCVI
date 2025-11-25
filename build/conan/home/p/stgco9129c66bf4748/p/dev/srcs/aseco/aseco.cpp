/*!
 * \addtogroup asecoDriver aseco
 * \ingroup curiEquipModules
 *
 * \section curiasecoDriver aseco Module
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH>Communication Layer<TH>Mapping
 * <TR><TD>\ref curiNiGpibComms <TD>No
 * </TABLE><br>
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">aseco Specific Settings
 * <TR><TH>Setting Token<th>Type</th><TH>Default Value<TH colspan="2">Description
 * <tr><td>Sites Supported</td><td>long</td><td>1</td><td>Number of sites supported by handler.</td></tr>
 * </TABLE>
 *
 * \sa \ref curiAllEquipSettings
 *
 * \par Example Configuration File Entry
 *
 * \code
    <Equipment EquipmentName="Aseco" Library="aseco">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="10"/>
        </CommunicationsList>
    </Equipment>

    <Equipment EquipmentName="ASECO S200 GPIB" Library="aseco">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="1"/>
        </CommunicationsList>
    </Equipment>
 * \endcode
 *
 */
#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>
#include <sstream>
#include <cmos_curi_barcode.h>

#define SRQ_VALID  0x40
#define SRQ_SITE_MASK 0x0F


//////////////////////////////////////////////////////////////////////////

class theHandler : public curi::plugins::equipment {
private:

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
    theHandler *handler = new theHandler(cCtrl, "aseco GPIB protocol", "1.0");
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
}

//////////////////////////////////////////////////////////////////////////
//
// User Initialization function.
//
// Here we query the configuation file to see how many sites the equipment
// supports. If the configuration file does not set the "Sites Supported"
// setting, the default to single site mode.
//

bool theHandler::InitEquipment(void)
{
    CURI_LONG l_nSites = 1;

    // Get the number of sites from the configuration file if not
    // set (default), attempt to read from handler.
    if (!ctrl().getL("Sites Supported", l_nSites)) {
		std::string reply("");
		ctrl().curiQuery("NO$OF$SITES", reply);
		if (reply.length() > strlen("NO$OF$SITES = ")) {
			std::string nSites = reply.substr(strlen("NO$OF$SITES = "), std::string::npos);
			int32_t tempNumSites = 0;
			if (sscanf(nSites.c_str(), "%d", &tempNumSites) != 1) l_nSites = 1;
			else l_nSites = tempNumSites;
		}
		else l_nSites = 1;
	}
    ctrl().sitesSupported(l_nSites);

    return true;
}

//////////////////////////////////////////////////////////////////////////
//
// User Start Function
//
//

bool theHandler::StartAutoTest(void)
{
    // As this is a start, lets clear the communications first.

    ctrl().clearAllComms();

    ctrl().mapSubstrateType(SUBSTRATETYPE_TRAY);

    // set the Robot ID if available.
    std::string l_reply("");
    std::string l_cmd("");
    if (ctrl().getS("RobotIDCommand", l_cmd)) {
	ctrl().curiQuery(l_cmd, l_reply);
	ctrl().setS("RobotID", l_reply);
    }

    return true;
}

//////////////////////////////////////////////////////////////////////////
//
// Ready To Test? function.
//
//

bool theHandler::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
{
	CURI_LONG l_spoll = 0;

	if (!ctrl().directCommand("SERIAL_POLL", l_spoll)) return false;

	if ((l_spoll & SRQ_VALID) != SRQ_VALID) return false;

	std::string reply("");
	std::string activeSiteStr("");
	ctrl().curiQuery("SITES$ACTIVE", reply);

	if (reply.length() > strlen("SITES$ACTIVE = ")) {
		activeSiteStr = reply.substr(strlen("SITES$ACTIVE = "), std::string::npos);
		if ('N' == activeSiteStr[0]) return false; // Handler returned "NONE"
	}
	else return false;

	// sites are now in a string such as "1 0 1 0 1 1 1" etc.

	std::istringstream l_is(activeSiteStr);
        std::vector<uint32_t> l_allSites;
	bool l_haveSite = false;
	int l_site = 0;
	for (int32_t idx = 0; idx < ctrl().sitesSupported(); idx++) {
		if (!l_is.eof()) {
			l_is >> l_site;
			if (l_site > 0) {
				l_haveSite = true;
				activeDuts[idx] = 1;
                                l_allSites.push_back(idx);
			}
		}
	}

	if (l_haveSite) {
            getBarcodeHelper().process2DID(l_allSites);
            evt = START_DEVICE;
        }
	return l_haveSite;
}


//////////////////////////////////////////////////////////////////////////
//
// User Send Bin Info function
//

bool theHandler::BinOut(const binInfoArray& binMap)
{
    std::string binOut("");

    binInfoArray::const_iterator binIter;

	char buf[256];
	memset(buf, 0, sizeof(buf));
    for (binIter = binMap.begin(); binIter != binMap.end(); binIter++) {
		sprintf(buf, "%d", static_cast<int32_t>(binIter->second.siteNumber));
		if (binIter->second.retest) {
			binOut = "REPROBE ";
			binOut += buf;

		}
		else {
			binOut = "CATEGORY ";
			if (ctrl().sitesSupported() > 1) binOut += std::string(buf) + std::string(":");
			sprintf(buf, "%d", static_cast<int32_t>(binIter->second.hardBin));
			binOut += buf;
		}
		if (!ctrl().curiWrite(binOut)) return false; 
    }

    return true;
}

