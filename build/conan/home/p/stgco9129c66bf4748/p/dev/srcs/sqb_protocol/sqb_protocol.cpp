/*!
 * \addtogroup sqb_protocolDriver sqb_protocol
 * \ingroup curiEquipModules
 *
 * \section curisqb_protocolDriver sqb_protocol Module
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH>Communication Layer<TH>Mapping
 * <TR><TD>\ref curiNiGpibComms <TD>No
 * </TABLE><br>
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">sqb_protocol Specific Settings
 * <TR><TH>Setting Token<th>Type</th><TH>Default Value<TH colspan="2">Description
 * <tr><td>Sites Supported</td><td>long</td><td>4</td><td>Default sites supported.</td></tr>
 * <tr><td>Query Sites Supported</td><td>string</td><td>""</td><td>Use this string as the command to ask how many sites it supports.</td></tr>
 * <tr><td>Serial Poll Sets Sites Ready</td><td>bool</td><td>TRUE if Sites Supported < 5</td><td>Use the faster poll byte to determine SOT, max 4 site support with this feature. If false, use the SQB? & SITES? commands.</td></tr>
 * <tr><td>Serial Poll For Start</td><td>bool</td><td>TRUE</td><td>Use the serial poll or go straight to the start command.</td></tr>
 * <tr><td>Site Translation Supported</td><td>bool</td><td>FALSE</td><td>Allows for a single site operation translation, i.e., the first active site will be treated as site 0.</td></tr>
 * <tr><td>binning_OK</td><td>bool</td><td>FALSE</td><td>For some handlers such as the  Aetrium 55V16, every time a BIN command is sent the handler sends the OK response. Set this variable true when the tester needs to query for that OK response after a BIN command before sending a SITES? query.</td></tr>
 * </TABLE>
 *
 * \sa \ref curiAllEquipSettings
 *
 * \par Example Configuration File Entry
 *
 * \code
    <Equipment EquipmentName="Aetrium 55V16" Library="sqb_protocol">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="4" IbcTMO="13"/>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin>0</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <stringSetting token="Min Hard Bin" value="1"/>
            <stringSetting token="Max Hard Bin" value="15"/>
            <stringSetting token="Sites Supported" value="1"/>
            <boolSetting token="Serial Poll Sets Sites Ready" value="FALSE"/>
        </Settings>
    </Equipment>

    <Equipment EquipmentName="MultiTest 9510" Library="sqb_protocol">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="10"/>
        </CommunicationsList>
        <Settings>
            <stringSetting token="Sites Supported" value="4"/>
            <boolSetting token="Serial Poll Sets Sites Ready" value="TRUE" />
            <boolSetting token="AutoStart" value="TRUE"/>
        </Settings>
    </Equipment>

    <Equipment EquipmentName="MT93XX" Library="sqb_protocol">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="10"/>
        </CommunicationsList>
        <Settings>
            <stringSetting token="Sites Supported" value="4"/>
            <boolSetting token="Serial Poll Sets Sites Ready" value="TRUE" />
            <boolSetting token="AutoStart" value="TRUE"/>
        </Settings>
    </Equipment>

    <Equipment EquipmentName="Rasco Series" Library="sqb_protocol">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="10"/>
        </CommunicationsList>
        <Settings>
            <stringSetting token="Sites Supported" value="4"/>
            <boolSetting token="Serial Poll Sets Sites Ready" value="TRUE" />
            <boolSetting token="AutoStart" value="TRUE"/>
        </Settings>
    </Equipment>

    <Equipment EquipmentName="Rasco SO3000" Library="sqb_protocol">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="10"/>
        </CommunicationsList>
        <Settings>
            <stringSetting token="Sites Supported" value="48"/> 
            <!-- The above is the default sites, if the query sites supported returns a different value, that will be used -->
            <stringSetting token="Query Sites Supported" value=":SITES:INSTALLED?"/>
            <boolSetting token="Serial Poll For Start" value="TRUE" />
            <boolSetting token="Serial Poll Sets Sites Ready" value="FALSE" />
            <boolSetting token="AutoStart" value="TRUE"/>
        </Settings>
    </Equipment>

    <Equipment EquipmentName="Tritas" Library="sqb_protocol">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="10"/>
        </CommunicationsList>
        <Settings>
            <stringSetting token="Sites Supported" value="1"/>
            <stringSetting token="Binning Mode" value="HEX"/>
            <boolSetting token="Serial Poll Sets Sites Ready" value="FALSE" />
            <boolSetting token="AutoStart" value="TRUE"/>
        </Settings>
    </Equipment>
    
    <Equipment EquipmentName="DeltaFlex GPIB" Library="sqb_protocol">
	    <CommunicationsList>
            <GPIB_IF PrimaryAddress="1"/>
        </CommunicationsList>
        <Settings>
            <stringSetting token="Sites Supported" value="4"/>
            <boolSetting token="Serial Poll Sets Sites Ready" value="TRUE" />
        </Settings>
    </Equipment>    

    <Equipment EquipmentName="MCE NHZ2655 GPIB" Library="sqb_protocol">
	    <CommunicationsList>
            <GPIB_IF PrimaryAddress="1"/>
        </CommunicationsList>
        <Settings>
            <stringSetting token="Sites Supported" value="4"/>
            <boolSetting token="Serial Poll Sets Sites Ready" value="TRUE" />
        </Settings>
    </Equipment>    
	
    <Equipment EquipmentName="MCE NHZ2855 GPIB" Library="sqb_protocol">
	    <CommunicationsList>
            <GPIB_IF PrimaryAddress="1"/>
        </CommunicationsList>
        <Settings>
            <stringSetting token="Sites Supported" value="4"/>
            <boolSetting token="Serial Poll Sets Sites Ready" value="TRUE" />
        </Settings>
    </Equipment>    
        
    <Equipment EquipmentName="MULTITEST 9308 GPIB" Library="sqb_protocol">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="1"/>
        </CommunicationsList>
        <Settings>
            <stringSetting token="Sites Supported" value="4"/>
            <boolSetting token="Serial Poll Sets Sites Ready" value="TRUE" />
        </Settings>
    </Equipment>  
 
    <Equipment EquipmentName="MULTITEST 9928 GPIB" Library="sqb_protocol">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="1"/>
        </CommunicationsList>
        <Settings>
            <stringSetting token="Sites Supported" value="4"/>
            <boolSetting token="Serial Poll Sets Sites Ready" value="TRUE" />
        </Settings>
    </Equipment>
 
    <Equipment EquipmentName="RASCO SO1000 GPIB" Library="sqb_protocol">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="1"/>
        </CommunicationsList>
        <Settings>
            <stringSetting token="Sites Supported" value="4"/>
            <boolSetting token="Serial Poll Sets Sites Ready" value="TRUE" />
        </Settings>
    </Equipment>    
	
    <Equipment EquipmentName="SYNAX1201 GPIB" Library="sqb_protocol">
	    <CommunicationsList>
            <GPIB_IF PrimaryAddress="1"/>
        </CommunicationsList>
        <Settings>
            <stringSetting token="Sites Supported" value="4"/>
            <boolSetting token="Serial Poll Sets Sites Ready" value="TRUE" />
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

#define SRQ_VALID	  0x40
#define SRQ_IS_OCTAL  0x20
#define SRQ_SITE_MASK 0x0F

#define DEFAULT_SITES_SUPPORTED	4
#define SANE_MAX_SITES	10000

//////////////////////////////////////////////////////////////////////////

class theHandler : public curi::plugins::equipment {
private:
	bool m_pollForStart;
	bool m_usePollForSitesReady;
	bool m_singleSiteTranslation;
	int32_t m_singleSiteValue;
	bool m_useTranslatedSites;
	bool m_onFirstTestForSingleSite;
	bool m_binning_OK;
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
char *toBinSite(char *buffer, int32_t site);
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
    m_logger(createLogger(cCtrl))
{
	driverID(name);
	driverRevision(rev);
	m_pollForStart = true;
	m_usePollForSitesReady = false;
	m_singleSiteTranslation = false;
	m_singleSiteValue = 0;
	m_useTranslatedSites = false;
	m_onFirstTestForSingleSite = false;
	m_binning_OK=false;
	m_substratetype = SUBSTRATETYPE_TRAY;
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
    Tokens tokens;

    tokens.push_back("OUT:TRUE");
    m_logger->log(tokens);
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
	Tokens tokens;
	// As this is a start, lets clear the communications first.

        static bool l_UseRemoteSet = false;
        if(ctrl().getB("Use Remote Start", l_UseRemoteSet)){
            if(l_UseRemoteSet){
                std::string errStr("Use Remote Start is not supported by this driver.\n");
                errStr += "Disable the setting by making it a comment or set it to false.";
                ctrl().sendCuriMessage("ERROR",errStr);
            }
        }

	CURI_LONG l_nSites = DEFAULT_SITES_SUPPORTED;

	ctrl().mapSubstrateType(m_substratetype);

	// Get the number of sites from the configuration file as there
	// is no way to read it back from the handler.
	if (!ctrl().getL("Sites Supported", l_nSites)) l_nSites = DEFAULT_SITES_SUPPORTED;

	std::string l_qss("");
	ctrl().getS("Query Sites Supported", l_qss);
	if (l_qss.length() > 0) {
		std::string l_reply("");
		if (ctrl().curiQuery(l_qss, l_reply)) {
			int32_t l_nSites = DEFAULT_SITES_SUPPORTED;
			if (1 == sscanf(l_reply.c_str(), "%d", &l_nSites)) {
				if (!((l_nSites > 0) && (l_nSites < SANE_MAX_SITES))) l_nSites = DEFAULT_SITES_SUPPORTED;
			}
		}
	}

	ctrl().sitesSupported(l_nSites);


	// We can use two methods for querying for sites ready, the first is using
	// the serial poll (only if sites supported is 4 or lower), the second is to
	// use the SQB? & SITES? commands.

	m_usePollForSitesReady = false;
	if (l_nSites < 5) {
		m_usePollForSitesReady = true; // Default other way.
		ctrl().getB("Serial Poll Sets Sites Ready", m_usePollForSitesReady);
	}

	bool l_pSot = false;
	m_pollForStart = true;
	if (ctrl().getB("Serial Poll For Start", l_pSot)) m_pollForStart = l_pSot;
	if (m_usePollForSitesReady) m_pollForStart = true;

	ctrl().getB("Site Translation Supported", m_useTranslatedSites);
	ctrl().getB("binning_OK", m_binning_OK);

	if (!ctrl().clearAllComms()) {
		tokens.push_back("OUT:FALSE");
		m_logger->log(tokens);
		return false;
	}

	// Return the condition of the write command.

	bool ok = true;

	// set the Robot ID if available.
	std::string l_reply("");
	std::string l_cmd("");
	if (ctrl().getS("RobotIDCommand", l_cmd)) {
	    ctrl().curiQuery(l_cmd, l_reply);
	    ctrl().setS("RobotID", l_reply);
	    tokens.push_back("OUT:" + l_reply);
	    m_logger->log(tokens);
	}

	bool l_autoStart = false;
	ctrl().getB("AutoStart", l_autoStart);
	if (l_autoStart) ok = ctrl().curiWrite("STA!");

	m_onFirstTestForSingleSite = m_useTranslatedSites;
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
	bool l_needSites = false;
	std::string l_sitesReady("");
	if (m_pollForStart) {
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
	}


	if (ctrl().sitesSupported() > 8) {
		l_needSites = true;
	}
	else {
		if (m_usePollForSitesReady) {
			if ((l_spoll & SRQ_IS_OCTAL) == SRQ_IS_OCTAL) l_needSites = true;
			else l_sitesReady = (char) l_spoll;
		}
		else { // Use Slower SQB method.
			std::string l_reply("");
			if (ctrl().sitesSupported() > 4) l_needSites = true;
			if (!ctrl().curiQuery("SQB?", l_reply)) {
				tokens.push_back("OUT:FALSE");
				m_logger->log(tokens);
				return false;
			}
			if (l_reply.length() < 1) return false;
			if (l_reply[0] == '@') return false; // No sites ready.
			l_sitesReady += l_reply[0];
			if ((l_sitesReady[0] - '0') > 0x0F) {
				l_sitesReady = "";
				l_needSites = true;
			}
            else l_sitesReady[0] -= '0';
		}
	}


	if (l_needSites) {
		std::string l_reply("");
 		if (!ctrl().curiQuery("SITES?", l_sitesReady)) {
			tokens.push_back("OUT:FALSE");
			m_logger->log(tokens);
			return false;
		}
		if (l_sitesReady.length() < 1) {
			tokens.push_back("OUT:FALSE");
			m_logger->log(tokens);
			return false;
		}
	}

	std::string::iterator iter;
	int l_actCnt = 0;
	int firstAct = 0;
	int sut = 0;
	int idx = 0;
	unsigned int mask = 0x01;
	bool l_haveSite = false;
        std::vector<uint32_t> l_allSites;
	if (m_singleSiteTranslation) {
		if (l_sitesReady[(unsigned)(m_singleSiteValue/4)] & ( 0x01 << (m_singleSiteValue%4))) {
			l_haveSite = true;
			activeDuts[0] = 1;
                        l_allSites.push_back(0);
		}
	}
	else {
		for (iter = l_sitesReady.begin(); iter != l_sitesReady.end(); iter++) {
			for (idx = 0, mask = 0x01; idx < 4; idx++, mask <<= 1, sut++) {
				if (*iter & mask) {
					activeDuts[sut] = 1;
                                        l_allSites.push_back(sut);
					if (!l_haveSite) firstAct = sut;
					l_haveSite = true;
					l_actCnt++;
				}
			}
		}
   
	}


	if (m_onFirstTestForSingleSite) { // only do this test of first device and m_useTranslatedSites is true.
		m_onFirstTestForSingleSite = false;
		if (1 == l_actCnt) {
			m_singleSiteTranslation = true;
			activeDuts[firstAct] = 0; // Must translate on first pass
			activeDuts[0] = 1;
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
// Build up the output buffer using the defined protocol.
//
// eg, site 1, bin 4
//     site 3, bin 2
//
// Output A BIN 4 C BIN 2
//
char *toBinSite(char *buffer, int32_t site)
{
	if (site < 26) {
		buffer[0] = (char)('A' + site);
		buffer[1] = '\0';
	}
	else sprintf(buffer, "%d", (site+1)); // 1 based

	return buffer;
}

bool theHandler::BinOut(const binInfoArray& binMap)
{
	Tokens tokens;
#if (__GNUC__ >= 10)
	std::string binBuffer;
#else
	char binBuffer[256];
#endif
	std::string binOut("");
	char l_spacer[2];
	memset(l_spacer, 0, sizeof(l_spacer));

	binInfoArray::const_iterator binIter;
	char siteChar[32];

	for (binIter = binMap.begin(); binIter != binMap.end(); binIter++) {
		
		if (m_singleSiteTranslation) {
#if (__GNUC__ >= 10)
			binBuffer = l_spacer;
			binBuffer += toBinSite(siteChar, m_singleSiteValue);
			binBuffer += " BIN ";
			binBuffer += std::to_string(binIter->second.hardBin);
#else
			sprintf(binBuffer, "%s%s BIN %" _CURI_STRINGIFY_(_CURI_LONG_FS_), l_spacer, toBinSite(siteChar, m_singleSiteValue), binIter->second.hardBin);
#endif
		}
		else {
#if (__GNUC__ >= 10)
			binBuffer = l_spacer;
			binBuffer += toBinSite(siteChar, binIter->second.siteNumber);
			binBuffer += " BIN ";
			binBuffer += std::to_string(binIter->second.hardBin);
#else
			sprintf(binBuffer, "%s%s BIN %" _CURI_STRINGIFY_(_CURI_LONG_FS_), l_spacer, toBinSite(siteChar, binIter->second.siteNumber), binIter->second.hardBin);
#endif
		}
		binOut += binBuffer;
		l_spacer[0] = ' ';
	}

	std::string reply("");
	
	bool bok = false;
	if(m_binning_OK)
	{ 
	     bok = ctrl().curiQuery(binOut,reply);
	}     
	else
	{
	     bok = ctrl().curiWrite(binOut);
	}

	tokens.push_back("OUT:" + (bok)?"TRUE":"FALSE");
	m_logger->log(tokens);
	return bok;
}

