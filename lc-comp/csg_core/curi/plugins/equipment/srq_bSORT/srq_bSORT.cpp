/*!
 * \addtogroup srq_bSORTDriver srq_bSORT
 * \ingroup curiEquipModules
 *
 * \section curisrq_bSORTDriver srq_bSORT Module
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH>Communication Layer<TH>Mapping
 * <TR><TD>\ref curiNiGpibComms <TD>No
 * </TABLE><br>
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">srq_bSORT Specific Settings
 * <TR><TH>Setting Token<th>Type</th><TH>Default Value<TH colspan="2">Description
 * <tr><td>Sites Supported</td><td>long</td><td>4</td><td>Number of sites supported.</td></tr>
 * <tr><td>sESITES Command Supported</td><td>bool</td><td>FALSE</td><td>True if Handler supports "sESITES" query to retrieve the sites supported.</td></tr>
 * <tr><td>Site Translation Supported</td><td>bool</td><td>FALSE</td><td>Allows for a single site operation translation, i.e., the first active site will be treated as site 0.</td></tr>
 * <tr><td>Serialize Binning</td><td>bool</td><td>FALSE</td><td>Send bins sequentially, some handlers cannot handle all bins in a single bin-out string.</td></tr>
 * </TABLE>
 *
 * \sa \ref curiAllEquipSettings
 *
 * \par Example Configuration File Entry
 *
 * \code
    <Equipment EquipmentName="aetrium V6" Library="srq_bSORT">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="10"/>
        </CommunicationsList>
        <Settings>
            <boolSetting token="AutoStart" value="TRUE"/>
            <boolSetting token="sESITES Command Supported" value="TRUE"/>
            <boolSetting token="Site Translation Supported" value="TRUE"/>
            <stringSetting token="Sites Supported" value="2"/>
            <stringSetting token="Min Hard Bin" value="1"/>
            <stringSetting token="Max Hard Bin" value="8"/>
        </Settings>
    </Equipment>

    <Equipment EquipmentName="aetrium 5050 QTS" Library="srq_bSORT">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="10"/>
        </CommunicationsList>
        <Settings>
            <boolSetting token="AutoStart" value="TRUE"/>
            <stringSetting token="Sites Supported" value="4"/>
            <stringSetting token="Min Hard Bin" value="1"/>
            <stringSetting token="Max Hard Bin" value="8"/>
        </Settings>
    </Equipment>
 * \endcode
 *
 */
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
	int32_t m_singleSiteValue;
	bool m_useTranslatedSites;
	bool m_seralizeBinning;
	bool m_srmBinning;	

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
	m_seralizeBinning = false;
	m_srmBinning = false;	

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

    // Get the number of sites from the configuration file as there
    // is no way to read it back from the handler.
    if (!ctrl().getL("Sites Supported", l_nSites)) l_nSites = 1;
    ctrl().sitesSupported(l_nSites);

	if (!ctrl().getB("sESITES Command Supported", m_useEnabledSites)) {
	    if (!ctrl().getL("Sites Supported", l_nSites)) l_nSites = 1;
	}

	ctrl().getB("Site Translation Supported", m_useTranslatedSites);

	ctrl().sitesSupported(l_nSites);

       
	ctrl().getB("Serialize Binning", m_seralizeBinning);
	
	ctrl().getB("Srm Binning", m_srmBinning);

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
			uint32_t l_enabledSites = 0;
			if (1 == sscanf(reply.c_str(), "%X", &l_enabledSites)) {
				int32_t l_siteCount = 0;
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

    // set the Robot ID if available.
    std::string l_reply("");
    std::string l_cmd("");
    if (ctrl().getS("RobotIDCommand", l_cmd)) {
	ctrl().curiQuery(l_cmd, l_reply);
	ctrl().setS("RobotID", l_reply);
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
	CURI_LONG l_spoll = 0;

	if (!ctrl().directCommand("SERIAL_POLL", l_spoll)) return false;

	if ((l_spoll & SRQ_VALID) != SRQ_VALID) return false;

	uint32_t l_sitesReady = 0;

	l_sitesReady = l_spoll & SRQ_SITE_MASK;


	if (!l_sitesReady) return false;

	int32_t idx;
	uint32_t mask;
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
    if(m_srmBinning) binOut = "";    
    for (binIter = binMap.begin(); binIter != binMap.end(); binIter++) {
        if (m_seralizeBinning) binOut = "bSORT";
	else if(m_srmBinning) binOut += "bSORT";
	int32_t sn = binIter->second.siteNumber;
	if (m_singleSiteTranslation) sn = m_singleSiteValue;
        binOut += ('A' + (char) sn); // Sites are 0 based.
        binOut += ('0' + (char) binIter->second.hardBin);
	if(m_srmBinning) binOut += ".";
        if (m_seralizeBinning) if (!ctrl().curiWrite(binOut)) return false; // Stop on comms error.
    }
    if (!m_seralizeBinning) if (!ctrl().curiWrite(binOut)) return false; // Stop on comms error.

    return true;
}

