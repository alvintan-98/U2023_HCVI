/*!
 * \file sqb_protocol.cpp
 *
 * \copyright 2006, Credence Systems Corporation, Integration Software Group
 *
 * A typical setup in the configuration file would be as follows:
 *
    <Equipment EquipmentName="MultiTest 9510" Library="sqb_protocol">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="10"/>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin> 7 </ErrorHardBin>
            <ErrorSoftBin> 9999 </ErrorSoftBin>
            <stringSetting token="Sites Supported" value="4"/>
            <boolSetting token="Serial Poll Sets Sites Ready" value="true"/>
        </Settings>
    </Equipment>
 *
 */

#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>

#define CHUCK_DOWN 0
#define CHUCK_UP   1

#define SRQ_VALID	  0x40
#define SRQ_SITE_MASK 0x0F


//////////////////////////////////////////////////////////////////////////

class theHandler : public curi::plugins::equipment {
private:
    bool m_usePollForSitesReady;
	bool m_autoStart;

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
    theHandler *handler = new theHandler(cCtrl, "SQB Protocol", "1.0");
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
    m_usePollForSitesReady = false;
	m_autoStart = false;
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
    if (!ctrl().getL("Sites Supported", l_nSites)) l_nSites = 1;
    ctrl().sitesSupported(l_nSites);

    // We can use two methods for querying for sites ready, the first is using
    // the serial poll (only if sites supported is 4 or lower), the second is to
    // use the SQB? & SITES? commands.

	if (!ctrl().getB("AutoStart", m_autoStart)) m_autoStart = false;
    m_usePollForSitesReady = false;
    if (l_nSites < 5) ctrl().getB("Serial Poll Sets Sites Ready", m_usePollForSitesReady);

    return true;
}

//////////////////////////////////////////////////////////////////////////
//
// User Start Function
//
// As per the sqb protocol, on a start condtion we can issue the "STA!"
// Command.
//

bool theHandler::StartAutoTest(void)
{
    // As this is a start, lets clear the communications first.

    if (!ctrl().clearAllComms()) return false;

    // Return the condition of the write command.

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
	long l_spoll = 0;

	if (!ctrl().directCommand("SERIAL_POLL", l_spoll)) return false;

	if ((l_spoll & SRQ_VALID) != SRQ_VALID) return false;

	unsigned long l_sitesReady = 0;

	if (m_usePollForSitesReady) l_sitesReady = l_spoll & SRQ_SITE_MASK;

	else { // Use Slower SQB method.
		std::string l_reply("");
		if (!ctrl().curiQuery("SQB?", l_reply)) return false;
		if (l_reply.length() < 1) return false;
		if (1 != sscanf(l_reply.c_str(), "%lX", &l_sitesReady)) return false;
		l_sitesReady &= SRQ_SITE_MASK;
	}

	if (!l_sitesReady) return false;

	long idx;
	unsigned long mask;
	bool l_haveSite = false;
	for (idx = 0, mask = 0x01; idx < ctrl().sitesSupported(); idx++, mask <<= 1) {
		if (l_spoll & mask) {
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
// Build up the output buffer using the defined protocol.
//
// eg, site 1, bin 4
//     site 3, bin 2
//
// Output A BIN 4 C BIN 2
//

bool theHandler::BinOut(const binInfoArray& binMap)
{
    char binBuffer[256];
    std::string binOut("");
	char l_spacer[2];
	memset(l_spacer, 0, sizeof(l_spacer));

    binInfoArray::const_iterator binIter;

    for (binIter = binMap.begin(); binIter != binMap.end(); binIter++) {
        sprintf(binBuffer, "%s%c BIN %ld", l_spacer, (char)('A' + binIter->second.siteNumber), binIter->second.hardBin);
        binOut += binBuffer;
        l_spacer[0] = ' ';
    }

    return ctrl().curiWrite(binOut);
}

