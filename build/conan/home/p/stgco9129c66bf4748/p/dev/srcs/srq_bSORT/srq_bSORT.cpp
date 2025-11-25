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

#include "curi_logging.h"
using namespace curi;

#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>
#include <cmos_curi_barcode.h>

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
                       const std::string& rev) : equipment(cCtrl, 0, createLogger(cCtrl)),
    m_useEnabledSites(false),
    m_singleSiteTranslation(false),
    m_singleSiteValue(0),
    m_useTranslatedSites(false),
    m_seralizeBinning(false),
    m_srmBinning(false),
    m_substratetype(SUBSTRATETYPE_TRAY),
    m_logger(createLogger(cCtrl))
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
    Tokens tokens;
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

    tokens.push_back("OUT:TRUE");
    m_logger->log(tokens);
    return true;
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
	tokens.push_back("OUT:FALSE");
	m_logger->log(tokens);	
	return false;
    }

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

    ctrl().mapSubstrateType(m_substratetype);

    // set the Robot ID if available.
    std::string l_reply("");
    std::string l_cmd("");
    if (ctrl().getS("RobotIDCommand", l_cmd)) {
	ctrl().curiQuery(l_cmd, l_reply);
	ctrl().setS("RobotID", l_reply);
        tokens.push_back("OUT:" + l_reply + ":" + l_cmd);
	m_logger->log(tokens);	
    }

    // Return the condition of the write command.
	bool l_as = false;
    ok = ctrl().getB("AutoStart", l_as);

    if (ok && l_as) { // Default to false.
        if (ok) ok = ctrl().curiWrite("eRUN"); // check for sites ready
        if (ok) ok = ctrl().curiWrite("tREADY"); // check for sites ready
    }

    tokens.push_back("OUT:" + (ok)?"TRUE":"FALSE");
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
	CURI_LONG l_spoll = 0;

	if (!ctrl().directCommand("SERIAL_POLL", l_spoll)) {
		tokens.push_back("OUT:FALSE");
		m_logger->log(tokens);	
		return false;
	}

	if ((l_spoll & SRQ_VALID) != SRQ_VALID) {
		tokens.push_back("OUT:FALSE");
		m_logger->log(tokens);	
		return false;
	}

	uint32_t l_sitesReady = 0;

	l_sitesReady = l_spoll & SRQ_SITE_MASK;


	if (!l_sitesReady) {
		tokens.push_back("OUT:FALSE");
		m_logger->log(tokens);	
		return false;
	}

	int32_t idx;
	uint32_t mask;
	bool l_haveSite = false;
        std::vector<uint32_t> l_allSites;

	if (m_singleSiteTranslation) {
		if (l_spoll & (0x01 << m_singleSiteValue)) {
			l_haveSite = true;
			activeDuts[0] = 1;
                        l_allSites.push_back(0);
		}
	}
	else {
		for (idx = 0, mask = 0x01; idx < ctrl().sitesSupported(); idx++, mask <<= 1) {
			if (l_spoll & mask) {
				l_haveSite = true;
				activeDuts[idx] = 1;
                                l_allSites.push_back(idx);
			}
		}
	}

	if (l_haveSite) {
            evt = START_DEVICE;
            getBarcodeHelper().process2DID(l_allSites);
        }
	tokens.push_back("OUT:" + (l_haveSite)?"TRUE":"FALSE");
	m_logger->log(tokens);	
	return l_haveSite;
}


//////////////////////////////////////////////////////////////////////////
//
// User Send Bin Info function
//

bool theHandler::BinOut(const binInfoArray& binMap)
{
    Tokens tokens;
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
        if (m_seralizeBinning) if (!ctrl().curiWrite(binOut)) { // Stop on comms error.
            tokens.push_back("OUT:FALSE");
            m_logger->log(tokens);	
            return false;
        }
    }
    if (!m_seralizeBinning) if (!ctrl().curiWrite(binOut)) { // Stop on comms error.
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);	
        return false;
    }

    tokens.push_back("OUT:TRUE");
    m_logger->log(tokens);	
    return true;
}

