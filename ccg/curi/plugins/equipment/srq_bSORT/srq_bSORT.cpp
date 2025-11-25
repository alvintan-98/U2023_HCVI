#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>

#define SRQ_VALID  0x40
#define SRQ_SITE_MASK 0x0F


//////////////////////////////////////////////////////////////////////////

class theHandler : public curi::plugins::equipment {
private:
	bool m_useEnabledSites;
	bool m_singleSiteTranslation;
	long m_singleSiteValue;
	bool m_useTranslatedSites;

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
    theHandler *handler = new theHandler(cCtrl, "SRQ/bSORT protocol", "1.0");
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
	m_useEnabledSites = false;
	m_singleSiteTranslation = false;
	m_singleSiteValue = 0;
	m_useTranslatedSites = false;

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

    // Get the number of sites from the configuration file as there
    // is no way to read it back from the handler.
    if (!ctrl().getL("Sites Supported", l_nSites)) l_nSites = 1;
    ctrl().sitesSupported(l_nSites);

	if (!ctrl().getB("sESITES Command Supported", m_useEnabledSites)) {
	    if (!ctrl().getL("Sites Supported", l_nSites)) l_nSites = 1;
	}

	ctrl().getB("Site Translation Supported", m_useTranslatedSites);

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

    if (!ctrl().clearAllComms()) return false;

	bool ok = true;

	if (m_useEnabledSites) {
		std::string reply("");
		if (ctrl().curiQuery("sESITES,", reply)) {
			unsigned long l_enabledSites = 0;
			if (1 == sscanf(reply.c_str(), "%lX", &l_enabledSites)) {
				long l_siteCount = 0;
				for (int idx = 0; idx < 4; idx++) {
					if ((0x01 << idx) & l_enabledSites) {
						l_siteCount++;
						m_singleSiteValue = idx;
					}
				}
				if (m_useTranslatedSites && (l_siteCount == 1) && (m_singleSiteValue != 0)) m_singleSiteTranslation = true;
				ctrl().sitesSupported(l_siteCount);
			}
		}

	}
    // Return the condition of the write command.
	bool l_as = false;
    ok = ctrl().getB("AutoStart", l_as);

    if (ok && l_as) { // Default to false.
        if (ok) ok = ctrl().curiWrite("eRUN"); // check for sites ready
        if (ok) ok = ctrl().curiWrite("tREADY"); // check for sites ready
    }

    return ok;
}

//////////////////////////////////////////////////////////////////////////
//
// Ready To Test? function.
//
//

bool theHandler::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
{
	long l_spoll = 0;

	if (!ctrl().directCommand("SERIAL_POLL", l_spoll)) return false;

	if ((l_spoll & SRQ_VALID) != SRQ_VALID) return false;

	unsigned long l_sitesReady = 0;

	l_sitesReady = l_spoll & SRQ_SITE_MASK;


	if (!l_sitesReady) return false;

	long idx;
	unsigned long mask;
	bool l_haveSite = false;

	if (m_singleSiteTranslation) {
		if (l_spoll & (0x01 << m_singleSiteValue)) {
			l_haveSite = true;
			activeDuts[0] = 1;
		}
	}
	else {
		for (idx = 0, mask = 0x01; idx < ctrl().sitesSupported(); idx++, mask <<= 1) {
			if (l_spoll & mask) {
				l_haveSite = true;
				activeDuts[idx] = 1;
			}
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
    std::string binOut("");

    binInfoArray::const_iterator binIter;

    binOut = "bSORT";
    for (binIter = binMap.begin(); binIter != binMap.end(); binIter++) {
		long sn = binIter->second.siteNumber;
		if (m_singleSiteTranslation) sn = m_singleSiteValue;
        binOut += ('A' + (char) sn); // Sites are 0 based.
        binOut += ('0' + (char) binIter->second.hardBin);
    }
    if (!ctrl().curiWrite(binOut)) return false; // Stop on comms error.

    return true;
}

