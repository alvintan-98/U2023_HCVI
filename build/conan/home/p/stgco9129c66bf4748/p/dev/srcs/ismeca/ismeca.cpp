/*!
 * \addtogroup ismecaDriver ismeca
 * \ingroup curiEquipModules
 *
 * \section curiismecaDriver ismeca Module
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH>Communication Layer<TH>Mapping
 * <TR><TD>\ref curiNiGpibComms and \ref curiSerialComms <TD>No
 * </TABLE><br>
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">ismeca Specific Settings
 * <TR><TH>Setting Token<th>Type</th><TH>Default Value<TH colspan="2">Description
 * <tr><td>Sites Supported</td><td>long</td><td>1</td><td>Number of sites supported.</td></tr>
 * <tr><td>Check SRQ on Test Start</td><td>bool</td><td>TRUE</td><td>Require a valid serial poll before querying for active sites</td></tr>
 * </TABLE>
 *
 * \sa \ref curiAllEquipSettings
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">Settings Retrieved from Robot
 * <TR><TH>Setting Token<th>Type</th><TH>Description
 * <tr><td>Equipment Model</td><td>string</td><td>Equipment Model</td></tr>
 * </TABLE>
 *
 * \par Example Configuration File Entry
 *
 * \code
    <Equipment EquipmentName="Ismeca GPIB"  Library="ismeca">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="10"/>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin> 0</ErrorHardBin>
            <ErrorSoftBin> 0</ErrorSoftBin>
            <stringSetting token="Min Hard Bin" value="1"/>
            <stringSetting token="Max Hard Bin" value="10"/>
            <boolSetting token="AutoStart" value="TRUE"/>
            <boolSetting token="Check SRQ on Test Start" value="TRUE"/>
        </Settings>
    </Equipment>

    <Equipment EquipmentName="Ismeca Serial"  Library="ismeca">
        <CommunicationsList>
            <RS232_IF>
                <Settings>
                    <!-- stringSetting token="Port" value="COM2"/ -->
                    <stringSetting token="BAUD" value="9600"/>
                    <stringSetting token="DataSize" value="7"/>
                    <stringSetting token="Termination" value="\n"/>
                </Settings>
            </RS232_IF>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin> 0</ErrorHardBin>
            <ErrorSoftBin> 0</ErrorSoftBin>
            <stringSetting token="Min Hard Bin" value="1"/>
            <stringSetting token="Max Hard Bin" value="10"/>
            <boolSetting token="AutoStart" value="TRUE"/>
            <boolSetting token="Check SRQ on Test Start" value="FALSE"/>
        </Settings>
    </Equipment>

    <Equipment EquipmentName="Simeca"  Library="ismeca">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="10"/>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin> 0</ErrorHardBin>
            <ErrorSoftBin> 0</ErrorSoftBin>
            <stringSetting token="Min Hard Bin" value="1"/>
            <stringSetting token="Max Hard Bin" value="10"/>
            <boolSetting token="AutoStart" value="TRUE"/>
            <boolSetting token="Check SRQ on Test Start" value="TRUE"/>
        </Settings>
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
	bool m_autoStart;
	bool m_checkSrq;
	SUBSTRATE_TYPE m_substratetype;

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
	m_substratetype = SUBSTRATETYPE_TRAY;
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

	ctrl().mapSubstrateType(m_substratetype);

	if (!ctrl().curiQuery("SITES?", reply)) return false;

	if (reply.length() > strlen("SITES ")) {
		std::string nSites = reply.substr(strlen("SITES "), std::string::npos);
		int32_t val = 1;
		if (sscanf(nSites.c_str(), "%d", &val) == 1) ctrl().sitesSupported(val);
	}

	if (!ctrl().curiQuery("*IDN?", reply)) return false; // Not sure if 488.2 commands use the responses also.

	ctrl().setS("Equipment Model", reply);

	// set the Robot ID if available.
	std::string l_reply("");
	std::string l_cmd("");
	if (ctrl().getS("RobotIDCommand", l_cmd)) {
	    ctrl().curiQuery(l_cmd, l_reply);
	    ctrl().setS("RobotID", l_reply);
	}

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
		CURI_LONG l_spoll = 0;
		if (!ctrl().directCommand("SERIAL_POLL", l_spoll)) return false;

		if ((l_spoll & SRQ_VALID) != SRQ_VALID) return false;
	}

	std::string reply("");
	ctrl().curiRead(reply);

	int32_t sitesReady = 0;
	if (reply.length() > strlen("TS,")) {
		if (1 != sscanf(reply.c_str(), "%d", &sitesReady)) return false;
		
	}
	else return false;
        std::vector<uint32_t> l_allSites;
	int32_t idx;
	uint32_t mask;
	bool l_haveSite = false;
	for (idx = 0, mask = 0x01; idx < ctrl().sitesSupported(); idx++, mask <<= 1) {
		if (sitesReady & mask) {
			l_haveSite = true;
			activeDuts[idx] = 1;
                        l_allSites.push_back(idx);
		}
	}

	if (l_haveSite){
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
	std::ostringstream binOut;
	binOut << "EC";

    binInfoArray::const_iterator binIter;

    for (binIter = binMap.begin(); binIter != binMap.end(); binIter++) {
		binOut << "," << binIter->second.hardBin;

    }

	return ctrl().curiWrite(binOut.str());
}

