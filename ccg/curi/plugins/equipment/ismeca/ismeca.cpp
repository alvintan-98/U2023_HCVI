#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>
#include <sstream>

#define SRQ_VALID  0x40
#define SRQ_SITE_MASK 0x0F


//////////////////////////////////////////////////////////////////////////

class theHandler : public curi::plugins::equipment {
private:
	bool m_autoStart;
	bool m_checkSrq;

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
    theHandler *handler = new theHandler(cCtrl, "ismeca protocol", "1.0");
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
	m_checkSrq = true;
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
    long l_nSites = 1;

    // Get the number of sites from the configuration file if not
    // set (default), attempt to read from handler.
    if (!ctrl().getL("Sites Supported", l_nSites)) l_nSites = 1;

	ctrl().sitesSupported(l_nSites);

	if (!ctrl().getB("AutoStart", m_autoStart)) m_autoStart = false;
	if (!ctrl().getB("Check SRQ on Test Start", m_checkSrq)) m_checkSrq = true;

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

    return ctrl().clearAllComms();

	std::string reply("");
	if (!ctrl().curiQuery("SITES?", reply)) return false;

	if (reply.length() > strlen("SITES ")) {
		std::string nSites = reply.substr(strlen("SITES "), std::string::npos);
		long val = 1;
		if (sscanf(nSites.c_str(), "%ld", &val) == 1) ctrl().sitesSupported(val);
	}

	if (!ctrl().curiQuery("*IDN?", reply)) return false; // Not sure if 488.2 commands use the responses also.

	ctrl().setS("Equipment Model", reply);

	bool ok = true; 

	if (m_autoStart) ok = ctrl().curiWrite("STA!");

	return ok;

}

//////////////////////////////////////////////////////////////////////////
//
// Ready To Test? function.
//
//

bool theHandler::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
{

	if (m_checkSrq) {
		long l_spoll = 0;
		if (!ctrl().directCommand("SERIAL_POLL", l_spoll)) return false;

		if ((l_spoll & SRQ_VALID) != SRQ_VALID) return false;
	}

	std::string reply("");
	ctrl().curiRead(reply);

	long sitesReady = 0;
	if (reply.length() > strlen("TS,")) {
		if (1 != sscanf(reply.c_str(), "%ld", &sitesReady)) return false;
		
	}
	else return false;

	long idx;
	unsigned long mask;
	bool l_haveSite = false;
	for (idx = 0, mask = 0x01; idx < ctrl().sitesSupported(); idx++, mask <<= 1) {
		if (sitesReady & mask) {
			l_haveSite = true;
			activeDuts[idx] = 1;
		}
	}

	if (l_haveSite) evt = START_DEVICE;
	return l_haveSite;
}


//////////////////////////////////////////////////////////////////////////
//
// User Send Bin Info function
//

bool theHandler::BinOut(const binInfoArray& binMap)
{
	std::ostringstream binOut;
	binOut << "EC";

    binInfoArray::const_iterator binIter;

    for (binIter = binMap.begin(); binIter != binMap.end(); binIter++) {
		binOut << "," << binIter->second.hardBin;

    }

	return ctrl().curiWrite(binOut.str());
}

