#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>
#include <cmos_PrecisionTimer.h>

#define SRQ_VALID  0x40
#define SRQ_SITE_MASK 0x0F
#define MASTER_SOT 0x10


//////////////////////////////////////////////////////////////////////////

class theHandler : public curi::plugins::equipment {
private:
    long m_delayForSites;
	long m_delayForNewSOT;
    cmos_PrecisionTimer m_syncPollTimer;
	bool m_needPort4Select;
	unsigned long m_checkTransition;
	unsigned long m_dutTestingSites;
	unsigned long m_portData[5];
	unsigned long m_siteMask;
	bool m_restartTimerOnFirstSite;
	bool m_useMasterSot;

public:
    theHandler(curi::plugins::equipment_controller& cCtrl,
               const std::string& name,
               const std::string& rev);

    bool InitEquipment(void);
    bool StartAutoTest(void);
    bool GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt);
    bool onTestingSites_local(const i2iMap &testingDuts);
    bool BinOut(const binInfoArray& binMap);

	bool writeToAetrium(unsigned long port, unsigned long data);
	bool readFromAetrium(unsigned long port, unsigned long& data, bool selectPort = false);
	void initPortData(void) {
		m_portData[0] = 0x00; // Unused
		m_portData[1] = 0xFF; // Output, Sort A & B
		m_portData[2] = 0xFF; // Output, Sort C & D
		m_portData[3] = 0x00; // Output, EOT A, B, C & D
		m_portData[4] = 0x00; // Input,  MASTER SOT, SOT A, B, C & D
	}
};

//////////////////////////////////////////////////////////////////////////

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& cCtrl)
{
    theHandler *handler = new theHandler(cCtrl, "Aetrium 55v8 Handler", "1.0");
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
    m_delayForSites = 0;
	m_needPort4Select = true;
	m_checkTransition = 0;
	m_dutTestingSites = 0;
	m_restartTimerOnFirstSite = true;
	m_delayForNewSOT = 2; // Wait upto 2 seconds for missing EOT to SOT transition.
	m_useMasterSot = true;
	m_siteMask = 0x0F;
	initPortData();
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
    long l_nSites = 1;

    // Get the number of sites from the configuration file as there
    // is no way to read it back from the handler.
    if (!ctrl().getL("Sites Supported", l_nSites)) l_nSites = 4;
    ctrl().sitesSupported(l_nSites);

    m_siteMask = 0;
    unsigned long l_mask = 0x01;
    for (int idx = 0; ((idx < l_nSites) && (idx < 32)); idx++, l_mask <<= 1) m_siteMask |= l_mask;

    if (l_nSites > 1) { // Only check for polling timer if more than one site active.
        // This variable is used to allow extra polling for all sites to
        // become available for testing. This value is in miliSeconds, if
        // set to zero, the first poll with active sites will start testing.
        // To use this feature, it is
        // important that the IbcTMO is set to a very low value to insure
        // the tester does not wait too long for sites to become active.
        // a value of 5 (1ms) -> 7 (10ms) is recommended.
        if (!ctrl().getL("Delay For Active Sites", m_delayForSites)) m_delayForSites = 0;
        if (!ctrl().getB("Use Master SOT", m_useMasterSot)) m_useMasterSot = true;
    }

    if (!ctrl().getL("Max Wait for New SOT", m_delayForNewSOT)) m_delayForNewSOT = 2;

	initPortData();

	return true;
}

bool theHandler::writeToAetrium(unsigned long port, unsigned long data)
{
	bool ok = true;

	try {
		char buffer[16];
		memset(buffer, 0, sizeof(buffer));
		sprintf(buffer, "P%ldX", port);
		ok = ctrl().curiWrite(buffer);
		if (ok) {
			memset(buffer, 0, sizeof(buffer));
			sprintf(buffer, "D%02lXZX", data);
			ok = ctrl().curiWrite(buffer);
			m_portData[port] = data;
		}
	} catch (...) { ok = false; }
	return ok;
}

bool theHandler::readFromAetrium(unsigned long port, unsigned long& data, bool selectPort)
{
	bool ok = true;
	try {
		if (selectPort) {
			char buffer[16];
			memset(buffer, 0, sizeof(buffer));
			sprintf(buffer, "P%ldX", port);
			ok = ctrl().curiWrite(buffer);
		}
		std::string reply("");
		if (ok) ok = ctrl().curiQuery("R0X", reply);
		if (ok) {
			if (1 != sscanf(reply.c_str(), "%lX", &data)) ok = false;
			if (4 == port) m_portData[port] = data; // Buffer 
		}
	} catch (...) { ok = false; }
	return ok;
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

    // Return the condition of the write command.

    bool ok = true;

    if (ok) ok = ctrl().curiWrite("C3G1X");
    if (ok) ok = ctrl().curiWrite("F0X");
	writeToAetrium(1, 0xFF);
	writeToAetrium(2, 0xFF);
	writeToAetrium(3, 0x00);

	m_needPort4Select = true;
	m_restartTimerOnFirstSite = true;
	m_syncPollTimer.reStart(); // Used to check if timeout waiting for sot high to low was missed.

    return ok;
}

//////////////////////////////////////////////////////////////////////////
//
// Ready To Test? function.
//
//

bool theHandler::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
{
	unsigned long l_data = 0;

	readFromAetrium(4, l_data, m_needPort4Select);
	m_needPort4Select = false;
	m_syncPollTimer.mark();

	// Check SOT go low.
	if (m_checkTransition) {
		m_checkTransition &= l_data;
		// m_syncPollTimer.mark();
		//if (!(m_checkTransition & m_dutTestingSites)) m_checkTransition = 0; // All sites from last run are low again.
//		else if (m_syncPollTimer.getRunTime().tv_sec >= m_delayForNewSOT) {
		if ((m_checkTransition) && (m_syncPollTimer.getRunTime().tv_sec >= m_delayForNewSOT)) {
			// Must release binning first.
			initPortData();
			writeToAetrium(1, 0xFF);
			writeToAetrium(2, 0xFF);
			writeToAetrium(3, 0x00);
			m_checkTransition = 0;
			m_needPort4Select = true; // force select port 4 again.
		}
		return false; // We always go back for one more round, makes the logic easier below.

	}

	if (!l_data) return false;

	if (m_restartTimerOnFirstSite)	{
		m_syncPollTimer.reStart();
		m_restartTimerOnFirstSite = false;
	}

	bool l_haveEnough = false;
	if (m_useMasterSot) {
		if (l_data & MASTER_SOT) l_haveEnough = true; // Handler set sync SOT line, so go.
	}
	else if (m_delayForSites == 0) l_haveEnough = true; // We have sites and we are not waiting
	else if ((l_data & m_siteMask) == m_siteMask) l_haveEnough = true;
	else {
		m_syncPollTimer.mark();
		const _TIMEVAL_& tv = m_syncPollTimer.getRunTime();
		// We are testing against the value in m_delayForSites which is miliSeconds
		// our timeval is in microseconds
		long val = (tv.tv_usec / 1000); // Go to miliSeconds
		val += (tv.tv_sec * 1000); // Add in any extra time.
		if (val >= m_delayForSites) l_haveEnough = true; // Wait for extra sites complete.
	}

	if (!l_haveEnough) return false;

	bool l_haveSite = false;
	long idx;
	unsigned long mask = 0x00;
	for (idx = 0, mask = 0x01; idx < ctrl().sitesSupported(); idx++, mask <<= 1) {
		if (mask & l_data) {
			l_haveSite = true;
			activeDuts[idx] = 1;
		}
	}

	m_checkTransition = l_data & 0x0F;
	if (m_useMasterSot) m_checkTransition |= MASTER_SOT; // Putting it back in 

	if (l_haveSite) {
		evt = START_DEVICE;
		onTestingSites_local(activeDuts);
	}
	else _SLEEP_MSEC_(5);
	return l_haveSite;
}
// The map passed here is different to the one from getSitesReady, it only includes the active sites,
// the size is the number of sites ready, the ->second is the site.
bool theHandler::onTestingSites_local(const i2iMap &testingDuts)
{
	m_dutTestingSites = 0;
    i2iMap::const_iterator iter;
	bool l_port1 = false;
	bool l_port2 = false;

	for (iter = testingDuts.begin(); iter != testingDuts.end(); iter++) {
		// int site = iter->second; // First is index, second is the site number, zero based.
		if (iter->second > 0) {
		int site = iter->first; // calling from getSitesReady to see if Diamond is serializing this...

		m_dutTestingSites |= (0x01 << site);
		switch (site) { 
			case 0:
				m_portData[1] |= 0x0F;
				l_port1 = true;
				break;
			case 1:
				m_portData[1] |= 0xF0;
				l_port1 = true;
				break;
			case 2:
				m_portData[2] |= 0x0F;
				l_port2 = true;
				break;
			case 3:
				m_portData[2] |= 0xF0;
				l_port2 = true;
				break;
		}
		}
	}

	if (l_port1) writeToAetrium(1, m_portData[1]);
	if (l_port2) writeToAetrium(2, m_portData[2]);

	if (m_dutTestingSites) writeToAetrium(3, m_dutTestingSites);
	// writeToAetrium(3, 0x0F);

    return true; // We always return true, false would generate an alarm.
}
//////////////////////////////////////////////////////////////////////////
//
// User Send Bin Info function
//

bool theHandler::BinOut(const binInfoArray& binMap)
{
    std::string binOut("");
	bool l_port1 = false, l_port2 = false;
	unsigned long l_eotBits = m_portData[3];

//	readFromAetrium(4, m_checkTransition, true); // We need this to see that the port transitioned low.
//	m_checkTransition &= 0x0F; // There is no way to check if master is set as we cannot query if in sync/async mode. 

    binInfoArray::const_iterator binIter;

	unsigned long si = 0;
	unsigned long bin = 0;
    for (binIter = binMap.begin(); binIter != binMap.end(); binIter++) {
        si = binIter->second.siteNumber; // Sites are 0 based.
		bin = ((unsigned long)binIter->second.hardBin & 0x0F);
		switch (si) {
			case 0:
				l_port1 = true;
				m_portData[1] &= 0xF0;
				m_portData[1] |= bin;
				l_eotBits &= 0xFE;
				break;
			case 1:
				l_port1 = true;
				m_portData[1] &= 0x0F;
				m_portData[1] |= (bin << 4);
				l_eotBits &= 0xFD;
				break;
			case 2:
				l_port2 = true;
				m_portData[2] &= 0xF0;
				m_portData[2] |= bin;
				l_eotBits &= 0xFB;
				break;
			case 3:
				l_port2 = true;
				m_portData[2] &= 0x0F;
				m_portData[2] |= (bin << 4);
				l_eotBits &= 0xF7;
				break;
			default:
				break;
		}
    }

	if (l_port1) writeToAetrium(1, m_portData[1]); 
	if (l_port2) writeToAetrium(2, m_portData[2]);

	writeToAetrium(3, l_eotBits); // Set EOT for active sites.


	m_needPort4Select = true;
	m_restartTimerOnFirstSite = true;
	m_syncPollTimer.reStart(); // Used to check if wait sot takes too long.

    return true;
}

