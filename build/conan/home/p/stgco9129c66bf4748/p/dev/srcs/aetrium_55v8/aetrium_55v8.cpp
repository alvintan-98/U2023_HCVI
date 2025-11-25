/*!
 * \addtogroup aetrium_55v8Driver aetrium_55v8
 * \ingroup curiEquipModules
 *
 * \section curiaetrium_55v8Driver aetrium_55v8 Module
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH>Communication Layer<TH>Mapping
 * <TR><TD>\ref curiNiGpibComms <TD>No
 * </TABLE><br>
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">aetrium_55v8 Specific Settings
 * <TR><TH>Setting Token<th>Type</th><TH>Default Value<TH>Description
 * <tr><td>Sites Supported</td><td>long</td><td>4</td><td>Number of sites supported by handler.</td></tr>
 * <tr><td>Delay For Active Sites</td><td>long</td><td>10</td><td>The delay is the time to allow from the first SOT signal for a site until
 *  All sites are considered ready to test, generally used for async test allowing
 *  slower sites to catch up. This value is in milliseconds. If set then the IbcTMO value
 *  should be reduced to a value of  5 (1ms) -> 7 (10ms)  to allow better polling for remaining
 *  SOT signals to become active. </td></tr>
 * <tr><td>Use Master SOT</td><td>bool</td><td>true</td><td>If Master SOT is enabled on the handler, use this signal for synchronous read SOT.</td></tr>
 * <tr><td>Max Wait for New SOT</td><td>long</td><td>2</td><td>The Max wait is the time given in seconds to register active SOT signals after an EOT or at the
 *  beginning of the first test. The 55v8 pulses the SOT line from High to low, and back to High again
 *  after the eot signal is transmitted. This max delay allows the tester to recover if the pulse was
 *  missed for some reason. After this time (2sec for example), the tester will recognize SOT signals.
 * </TABLE>
 *
 * \sa \ref curiAllEquipSettings
 *
 * \par Example Configuration File Entry
 *
 * \code
    <Equipment EquipmentName="Aetrium 55v8" Library="aetrium_55v8">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="18">
                <Settings>
                    <boolSetting token="Read On Clear" value="FALSE"/>
                </Settings>
            </GPIB_IF>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin> 15</ErrorHardBin>
            <stringSetting token="Min Hard Bin" value="0"/>
            <stringSetting token="Max Hard Bin" value="15"/>
            <!-- The delay is the time to allow from the first SOT signal for a site until
                  All sites are considered ready to test, generally used for async test allowing
                  slower sites to catch up, This value is in milliseconds. If set then the IbcTMO value
                  should be reduced to a value of  5 (1ms) -> 7 (10ms)  to allow better polling for remaining
                  SOT signals to become active -->
            <stringSetting token="Delay For Active Sites" value="10"/>
            <!-- The Max wait is the time given in seconds to register active SOT signals afer an EOT or at the
                  beginning of the first test. The 55v8 pulses the SOT line from High to low, and back to High again
                  after the eot signal is transmitted. This max delay allows the tester to recover if the pulse was
                  missed for some reason. After this time (2sec for example), the tester will recognize SOT signals
                  as active without needing to see the (missed) pulse on the line after EOT.
            -->
            <stringSetting token="Max Wait for New SOT" value="2"/>
        </Settings>
    </Equipment>

    <Equipment EquipmentName="Aetrium 55v8 GPIB" Library="aetrium_55v8">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="1">
                <Settings>
                    <boolSetting token="Read On Clear" value="FALSE"/>
                </Settings>
            </GPIB_IF>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin> 15</ErrorHardBin>
            <stringSetting token="Min Hard Bin" value="1"/>
            <stringSetting token="Max Hard Bin" value="15"/>
            <stringSetting token="Delay For Active Sites" value="10"/>
            <stringSetting token="Max Wait for New SOT" value="2"/>
        </Settings>
    </Equipment>
 * \endcode
 *
 */
#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>
#include <cmos_PrecisionTimer.h>
#include <cmos_curi_barcode.h>

#include "curi_logging.h"

using namespace curi;

#define SRQ_VALID  0x40
#define SRQ_SITE_MASK 0x0F
#define MASTER_SOT 0x10


//////////////////////////////////////////////////////////////////////////

class theHandler : public curi::plugins::equipment {
private:
    int32_t m_delayForSites;
	int32_t m_delayForNewSOT;
    cmos_PrecisionTimer m_syncPollTimer;
	bool m_needPort4Select;
	uint32_t m_checkTransition;
	uint32_t m_dutTestingSites;
	uint32_t m_portData[5];
	uint32_t m_siteMask;
	bool m_restartTimerOnFirstSite;
	bool m_useMasterSot;
	SUBSTRATE_TYPE m_substratetype;
	Logger *m_logger;

public:
    theHandler(curi::plugins::equipment_controller& cCtrl,
               const std::string& name,
               const std::string& rev);

    ~theHandler() {
        if (m_logger != NULL)
            delete m_logger;
    }

    bool InitEquipment(void);
    bool StartAutoTest(void);
    bool GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt);
    bool onTestingSites_local(const i2iMap &testingDuts);
    bool BinOut(const binInfoArray& binMap);

	bool writeToAetrium(uint32_t port, uint32_t data);
	bool readFromAetrium(uint32_t port, uint32_t& data, bool selectPort = false);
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

curi::Logger *createLogger(curi::plugins::equipment_controller &ctrl)
{
    static Logger *logger(NULL);
    if (!logger)
    {
        std::string equipment_name("");
        bool logging_enable(false);
        ctrl.getB("CURI Logging", logging_enable);
        ctrl.getS("Validated Equipment Name", equipment_name);
        logger = new Logger(logging_enable, equipment_name);
    }
	return logger;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

theHandler::theHandler(curi::plugins::equipment_controller& cCtrl,
                       const std::string& name,
                       const std::string& rev) :
    equipment(cCtrl, 0, createLogger(cCtrl)),
    m_delayForSites(0),
    m_needPort4Select(true),
    m_checkTransition(0),
    m_dutTestingSites(0),
    m_substratetype(SUBSTRATETYPE_TRAY),
    m_logger(createLogger(cCtrl))
{
    driverID(name);
    driverRevision(rev);
    m_restartTimerOnFirstSite=true;
    m_delayForNewSOT=2;
    m_useMasterSot=true;
    m_siteMask=0x0F;
    initPortData();
}

//////////////////////////////////////////////////////////////////////////
//
// User Initialization function.
//
// Here we query the configuration file to see how many sites the equipment
// supports. If the configuration file does not set the "Sites Supported"
// setting, the default to single site mode.
//

bool theHandler::InitEquipment(void)
{
    Tokens tokens;
    CURI_LONG l_nSites = 1;

    // Get the number of sites from the configuration file as there
    // is no way to read it back from the handler.
    if (!ctrl().getL("Sites Supported", l_nSites)) l_nSites = 4;
    ctrl().sitesSupported(l_nSites);

    m_siteMask = 0;
    uint32_t l_mask = 0x01;
    for (int idx = 0; ((idx < l_nSites) && (idx < 32)); idx++, l_mask <<= 1) m_siteMask |= l_mask;

    if (l_nSites > 1) { // Only check for polling timer if more than one site active.
        // This variable is used to allow extra polling for all sites to
        // become available for testing. This value is in milliseconds, if
        // set to zero, the first poll with active sites will start testing.
        // To use this feature, it is
        // important that the IbcTMO is set to a very low value to insure
        // the tester does not wait too long for sites to become active.
        // a value of 5 (1ms) -> 7 (10ms) is recommended.
       CURI_LONG tempDelay = m_delayForSites; 
	if (!ctrl().getL("Delay For Active Sites", tempDelay)) m_delayForSites = 0;
	else m_delayForSites = tempDelay;
        if (!ctrl().getB("Use Master SOT", m_useMasterSot)) m_useMasterSot = true;
    }
    CURI_LONG tempNewSOT = m_delayForNewSOT;
    if (!ctrl().getL("Max Wait for New SOT", tempNewSOT)) m_delayForNewSOT = 2;
    else m_delayForNewSOT = tempNewSOT;

	initPortData();

    char temp_nSites[25] = {0};
    sprintf(temp_nSites, "%" _CURI_STRINGIFY_(_CURI_LONG_FS_), l_nSites);
    tokens.push_back(std::string("Sites:") + temp_nSites);
    tokens.push_back("OUT:TRUE");
    m_logger->log(tokens);

    return true;
}

bool theHandler::writeToAetrium(uint32_t port, uint32_t data)
{
	bool ok = true;

	try {
		char buffer[16];
		memset(buffer, 0, sizeof(buffer));
		sprintf(buffer, "P%dX", port);
		ok = ctrl().curiWrite(buffer);
		if (ok) {
			memset(buffer, 0, sizeof(buffer));
			sprintf(buffer, "D%02XZX", data);
			ok = ctrl().curiWrite(buffer);
			m_portData[port] = data;
		}
	} catch (...) { ok = false; }
	return ok;
}

bool theHandler::readFromAetrium(uint32_t port, uint32_t& data, bool selectPort)
{
	bool ok = true;
	try {
		if (selectPort) {
			char buffer[16];
			memset(buffer, 0, sizeof(buffer));
			sprintf(buffer, "P%dX", port);
			ok = ctrl().curiWrite(buffer);
		}
		std::string reply("");
		if (ok) ok = ctrl().curiQuery("R0X", reply);
		if (ok) {
			if (1 != sscanf(reply.c_str(), "%X", &data)) ok = false;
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
    Tokens tokens;

    static bool l_UseRemoteSet = false;
    if(ctrl().getB("Use Remote Start", l_UseRemoteSet)){
        if(l_UseRemoteSet){
            std::string errStr("Use Remote Start is not supported by this driver.\n");
            errStr += "Disable the setting by making it a comment or set it to false.";
            ctrl().sendCuriMessage("ERROR",errStr);
       }
    }

    // As this is a start, lets clear the communications first.
    if (!ctrl().clearAllComms()) {
	return false;
    }
    
    _SLEEP_MSEC_(400);

    // Return the condition of the write command.
    bool ok = true;

    ctrl().mapSubstrateType(m_substratetype);

    // set the Robot ID if available.
    std::string l_reply("");
    std::string l_cmd("");
    if (ctrl().getS("RobotIDCommand", l_cmd)) {
	ctrl().curiQuery(l_cmd, l_reply);
	ctrl().setS("RobotID", l_reply);
    }

    if (ok) ok = ctrl().curiWrite("C3G1X");
    if (ok) ok = ctrl().curiWrite("F0X"); // Select ASCII hex format
    writeToAetrium(1, 0xFF);
    writeToAetrium(2, 0xFF);
    writeToAetrium(3, 0x00);

    m_needPort4Select = true;
    m_restartTimerOnFirstSite = true;
    m_syncPollTimer.reStart(); // Used to check if timeout waiting for sot high to low was missed.

	tokens.push_back(std::string("OUT:") + (ok ? "TRUE":"FALSE"));

	m_logger->log(tokens);

    return ok;
}

//////////////////////////////////////////////////////////////////////////
//
// Ready To Test? function.
//
//

bool theHandler::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
{
	Tokens tokens;
	uint32_t l_data = 0;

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
		tokens.push_back("OUT:FALSE");
		tokens.push_back("m_checkTransition enabled");
		m_logger->log(tokens);
		return false; // We always go back for one more round, makes the logic easier below.

	}

	if (!l_data) {
		tokens.push_back("no response for port 4");
		tokens.push_back("OUT:FALSE");
		m_logger->log(tokens);	
		return false;
	}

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
		// We are testing against the value in m_delayForSites which is milliseconds
		// our timeval is in microseconds
		int32_t val = (tv.tv_usec / 1000); // Go to milliseconds
		val += (tv.tv_sec * 1000); // Add in any extra time.
		if (val >= m_delayForSites) l_haveEnough = true; // Wait for extra sites complete.
	}

	if (!l_haveEnough) {
		tokens.push_back("l_haveEnough:FALSE");
		tokens.push_back("OUT:FALSE");
		m_logger->log(tokens);
		return false;
	}

        std::vector<uint32_t> l_allSites;
	bool l_haveSite = false;
	int32_t idx;
	uint32_t mask = 0x00;
	for (idx = 0, mask = 0x01; idx < ctrl().sitesSupported(); idx++, mask <<= 1) {
		if (mask & l_data) {
			l_haveSite = true;
			activeDuts[idx] = 1;
                        l_allSites.push_back(idx);
		}
	}

        getBarcodeHelper().process2DID(l_allSites);

	m_checkTransition = l_data & 0x0F;
	if (m_useMasterSot) m_checkTransition |= MASTER_SOT; // Putting it back in 

	if (l_haveSite) {
		evt = START_DEVICE;
		onTestingSites_local(activeDuts);
	}
	else _SLEEP_MSEC_(5);

	tokens.push_back(std::string("OUT:") + (l_haveSite ? "TRUE":"FALSE"));
	m_logger->log(tokens);
	return l_haveSite;
}
// The map passed here is different to the one from getSitesReady, it only includes the active sites,
// the size is the number of sites ready, the ->second is the site.
bool theHandler::onTestingSites_local(const i2iMap &testingDuts)
{
	Tokens tokens;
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

	if (l_port1) {
		writeToAetrium(1, m_portData[1]);
		tokens.push_back("Wrote for Port 1");
	}
	if (l_port2) {
		writeToAetrium(2, m_portData[2]);
		tokens.push_back("Wrote for Port 2");
	}

	if (m_dutTestingSites) {
		writeToAetrium(3, m_dutTestingSites);
		tokens.push_back("m_dutTestingSites:TRUE");
	}
	// writeToAetrium(3, 0x0F);

	tokens.push_back("OUT:TRUE");
	m_logger->log(tokens);
    return true; // We always return true, false would generate an alarm.
}
//////////////////////////////////////////////////////////////////////////
//
// User Send Bin Info function
//

bool theHandler::BinOut(const binInfoArray& binMap)
{
	Tokens tokens;
    std::string binOut("");
	bool l_port1 = false, l_port2 = false;
	uint32_t l_eotBits = m_portData[3];

//	readFromAetrium(4, m_checkTransition, true); // We need this to see that the port transitioned low.
//	m_checkTransition &= 0x0F; // There is no way to check if master is set as we cannot query if in sync/async mode. 

    binInfoArray::const_iterator binIter;

	uint32_t si = 0;
	uint32_t bin = 0;
    for (binIter = binMap.begin(); binIter != binMap.end(); binIter++) {
        si = binIter->second.siteNumber; // Sites are 0 based.
		bin = ((uint32_t)binIter->second.hardBin & 0x0F);
		switch (si) {
			case 0:
				l_port1 = true;
				m_portData[1] &= 0xF0;
				m_portData[1] |= bin;
				l_eotBits &= 0xFE;
				tokens.push_back("Site 0(1)");
				break;
			case 1:
				l_port1 = true;
				m_portData[1] &= 0x0F;
				m_portData[1] |= (bin << 4);
				l_eotBits &= 0xFD;
				tokens.push_back("Site 1(2)");
				break;
			case 2:
				l_port2 = true;
				m_portData[2] &= 0xF0;
				m_portData[2] |= bin;
				l_eotBits &= 0xFB;
				tokens.push_back("Site 2(3)");
				break;
			case 3:
				l_port2 = true;
				m_portData[2] &= 0x0F;
				m_portData[2] |= (bin << 4);
				l_eotBits &= 0xF7;
				tokens.push_back("Site 3(4)");
				break;
			default:
				tokens.push_back("Other Site");
				break;
		}
    }

	if (l_port1) writeToAetrium(1, m_portData[1]); 
	if (l_port2) writeToAetrium(2, m_portData[2]);

	writeToAetrium(3, l_eotBits); // Set EOT for active sites.


	m_needPort4Select = true;
	m_restartTimerOnFirstSite = true;
	m_syncPollTimer.reStart(); // Used to check if wait sot takes too long.

	tokens.push_back("OUT:TRUE");
	m_logger->log(tokens);
    return true;
}

