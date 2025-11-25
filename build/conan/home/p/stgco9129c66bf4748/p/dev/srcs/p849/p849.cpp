/*!
 * \addtogroup p849Driver p849
 * \ingroup curiEquipModules
 *
 * \section curip849Driver p849 Module
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH>Communication Layer<TH>Mapping
 * <TR><TD>\ref curiSerialComms <TD>No
 * </TABLE><br>
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">p849 Specific Settings
 * <TR><TH>Setting Token<th>Type</th><TH>Default Value<TH colspan="2">Description
 * <tr><td>Sites Supported</td><td>long</td><td>4</td><td>Max number of supported sites.</td></tr>
 * <tr><td>Poll For Parts</td><td>string</td><td>"CE"</td><td>Command to use to poll for devices to test.</td></tr>
 * <tr><td>Binning Method</td><td>string</td><td>"BA"</td><td>Set value to "AE" for alt binning</td></tr>
 * <tr><td>Bin with serial</td><td>bool</td><td>FALSE</td><td>If true, the device serial number is sent with the bin info.</td></tr>
 * <tr><td>Bin Seperator</td><td>string</td><td>",", or " " for alt binning</td><td>Bin separation string.</td></tr>
 * </TABLE>
 *
 * \sa \ref curiAllEquipSettings
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">Settings Retrieved from Robot
 * <TR><TH>Setting Token<th>Type</th><TH>Description
 * <tr><td>Handler ID</td><td>string</td><td>Handler ID</td></tr>
 * <tr><td>Handler Type</td><td>string</td><td>Handler Type</td></tr>
 * </TABLE>
 *
 * \par Example Configuration File Entry
 *
 * \code
    <Equipment EquipmentName="P849 Protocol" Library="p849">
        <CommunicationsList>
            <RS232_IF>
                <Settings>
                    <!-- stringSetting token="Port" value="COM2"/ -->
                    <stringSetting token="BAUD" value="9600"/>
                    <stringSetting token="DataSize" value="8"/>
                    <stringSetting token="Termination" value=""/>
                    <!-- boolSetting token="RTS CTS" value="TRUE"/ -->
                    <boolSetting token="STX ETX" value="TRUE"/>
                    <!-- stringSetting token="Timeout" value="100"/ -->
                    <!-- stringSetting token="Read Before Write" value=">"/ -->
                    <!-- boolSetting token="Block First Write" value="FALSE"/ -->
                </Settings>
            </RS232_IF>
        </CommunicationsList>
        <Settings>
            <stringSetting token="Sites Supported" value="4"/>
            <boolSetting token="AutoStart" value="TRUE"/>
        </Settings>
    </Equipment>
 * \endcode
 * \skip <Equipment
 * \skip Library="p849"
 * \until /Equipment
 *
 */
/*!
 * \file p849.cpp
 *
 * \copyright 2011, LTX-Credence Corporation
 *
 * A typical setup in the configuration file would be as follows:
 * \code
    <Equipment EquipmentName="Handler1" Library="p849">
        <CommunicationsList>
            <RS232_IF/>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin> 7 </ErrorHardBin>
            <ErrorSoftBin> 9999 </ErrorSoftBin>
            <stringSetting token="Sites Supported" value="4"/>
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

#define FALLBACK_SITES_SUPPORTED 4
//////////////////////////////////////////////////////////////////////////

class theHandler : public curi::plugins::equipment {
private:
    bool m_usePollForSitesReady;
	bool m_autoStart;
	bool m_binWithSerial;
	std::string m_binParts;
	std::string m_pollParts;
	bool m_altBinning;
	std::string m_binningSeperator;
        std::string m_multiSiteSeperator;
        int32_t m_insertionCount;
        bool m_testing;
	SUBSTRATE_TYPE m_substratetype;

public:
    theHandler(curi::plugins::equipment_controller& cCtrl,
               const std::string& name,
               const std::string& rev);

    bool InitEquipment(void);
    bool StartAutoTest(void);
    bool GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt);
    bool BinOut(const binInfoArray& binMap);

	inline bool sendLookupCommand(const std::string& cmd, bool defaultReturnIfMissing = false) {
		std::string l_lookup("");
		if (!ctrl().getS(cmd, l_lookup)) return defaultReturnIfMissing;
		if (!l_lookup.length()) return defaultReturnIfMissing;

		return ctrl().curiWrite(l_lookup);
	}

	inline bool queryLookupCommand(const std::string& cmd, std::string& reply, bool defaultReturnIfMissing = false) {
		std::string l_lookup("");
		if (!ctrl().getS(cmd, l_lookup)) return defaultReturnIfMissing;
		if (!l_lookup.length()) return defaultReturnIfMissing;

		return ctrl().curiQuery(l_lookup, reply);
	}
};

//////////////////////////////////////////////////////////////////////////

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& cCtrl)
{
    theHandler *handler = new theHandler(cCtrl, "P849", "1.0");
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
	m_pollParts = "CE";
	m_binParts = "BA";
	m_binWithSerial = false;
	m_altBinning = false;
	m_binningSeperator = ",";
    m_multiSiteSeperator = ";";
    m_insertionCount = 1;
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
    CURI_LONG l_nSites = FALLBACK_SITES_SUPPORTED;
    m_insertionCount = 1;

    // Get the number of sites from the configuration file as there
    // is no way to read it back from the handler.
    if (!ctrl().getL("Sites Supported", l_nSites)) l_nSites = FALLBACK_SITES_SUPPORTED;
    ctrl().sitesSupported(l_nSites);

    if (!ctrl().getB("AutoStart", m_autoStart)) m_autoStart = false;

	if (!ctrl().getS("Poll For Parts", m_pollParts)) m_pollParts = "CE";
	std::string l_bm;
	if (ctrl().getS("Binning Method", l_bm)) {
		if (_STRNICMP_("AE", l_bm.c_str()) == 0) {
			m_binParts = "AE";
			m_altBinning = true;
		}
	}
	if (!ctrl().getB("Bin with serial", m_binWithSerial)) m_binWithSerial = false;

	if (!ctrl().getS("Bin Seperator", m_binningSeperator)) {
		if (m_altBinning) m_binningSeperator = " ";
		else              m_binningSeperator = ",";
	}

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

	ctrl().mapSubstrateType(m_substratetype);

	std::string l_strBuf;
	if (queryLookupCommand("Number of Sites", l_strBuf)) {
		int l_sites = 0;
                size_t l_lastC = l_strBuf.find_last_of(",;:");
                if (std::string::npos == l_lastC) l_lastC = 0;
                else l_lastC++;
		if (1 == sscanf(l_strBuf.substr(l_lastC).c_str(), "%d", &l_sites)) ctrl().sitesSupported(l_sites);
	}

    // Return the condition of the write command.

	bool ok = true;

	if (queryLookupCommand("Handler ID", l_strBuf)) ctrl().setS("Handler ID", l_strBuf);
	if (queryLookupCommand("Type", l_strBuf)) ctrl().setS("Handler Type", l_strBuf);

	if (m_autoStart) ok = sendLookupCommand("Start Handler", true);

        m_insertionCount = 1;
    
        m_testing = false;
	return ok;
}

//////////////////////////////////////////////////////////////////////////
//
// Ready To Test? function.
//
//

bool theHandler::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
{
	std::string l_reply("");
	if (!ctrl().curiQuery(m_pollParts, l_reply)) return false;

        // if (l_reply.length() ==  0) return false;
	size_t loc = 0;
	while ((loc = l_reply.find_first_of(",:;", loc)) != std::string::npos) l_reply[loc] = ' ';

	std::istringstream l_is(l_reply);

        std::vector<uint32_t> l_allSites;
	int l_site = 0;
	while (l_is >> l_site) {
            activeDuts[l_site-1] = m_insertionCount;
            l_allSites.push_back(l_site-1);
            evt = START_DEVICE;
            m_testing = true;
        }
        if (START_DEVICE == evt) getBarcodeHelper().process2DID(l_allSites);


	return (START_DEVICE == evt);
}


//////////////////////////////////////////////////////////////////////////
//
// User Send Bin Info function
//
// Build up the output buffer using the defined protocol.
//

bool theHandler::BinOut(const binInfoArray& binMap)
{

   if (!m_testing) return true;

   m_testing = false;
   binInfoArray::const_iterator binIter;
   // Check for retest first:
   bool noBin = false;
   bool reInsert = false;

   for (binIter = binMap.begin(); binIter != binMap.end(); binIter++) {
       if ((TEST_REINSERT == binIter->second.status) || (TEST_REINSERT_NOBIN == binIter->second.status)) {
           reInsert = true;
           if (TEST_REINSERT_NOBIN == binIter->second.status) noBin = true;
       }
   }
  
   if (reInsert) m_insertionCount++;
   else m_insertionCount = 1;

   if (noBin) return true;

	std::ostringstream l_os;

	l_os << m_binParts;


	bool first = true;
	int32_t l_devNum = 0;
	std::string l_sepChar(" ");
    for (binIter = binMap.begin(); binIter != binMap.end(); binIter++) {
		l_os << l_sepChar;
		if (m_altBinning) {
			l_os << (unsigned char) ('A' + binIter->second.siteNumber) << " BIN ";
		}
		else {
			if (first) { l_sepChar = m_multiSiteSeperator; first = false; }
			l_os << binIter->second.siteNumber+1 << m_binningSeperator;
			l_devNum = 0;
			CURI_LONG tempDevNum = l_devNum;
			if (m_binWithSerial) ctrl().getDeviceNumber(binIter->second.siteNumber, tempDevNum);
			l_devNum = tempDevNum;
			l_os << l_devNum << ",";
		}
		l_os.width(2);
		l_os.fill('0');
		l_os << binIter->second.hardBin;
	}

	return 	ctrl().curiWrite(l_os.str());
}

