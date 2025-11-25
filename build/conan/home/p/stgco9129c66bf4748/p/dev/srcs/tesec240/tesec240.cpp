/*!
 * \addtogroup tesecDriver tesec
 * \ingroup curiEquipModules
 *
 * \section curitesecDriver tesec Module
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH>Communication Layer<TH>Mapping
 * <TR><TD>\ref curiNiGpibComms <TD>No
 * </TABLE><br>
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">tesec Specific Settings
 * <TR><TH>Setting Token<th>Type</th><TH>Default Value<TH colspan="2">Description
 * <tr><td>Enable 240 Para Protocol</td><td>bool</td><td>FALSE</td>
 *     <td>Use the parallel by 240 protocol, default is FALSE.<br>
 *         When TRUE, "Sites Supported" is ignored.</td></tr>
 * <tr><td>Map Panel XY To Wafer Map XY</td><td>bool</td><td>TRUE</td>
 *     <td>Use panel XY device coordinates as map coordinates, default is TRUE.<br>
 *         When FALSE, coordinates are pushed to "Panel X" and "Panel Y" settings only.</td></tr>
 * <tr><td>Check Active Versus XY Sites List</td><td>bool</td><td>FALSE</td>
 *     <td>Compare active sites list with XY coords sites list, default is FALSE.<br>
 *         When TRUE, tester will compare sites list, and if they do not match, SOT request is dropped and error is reported to handler</td></tr>
 * <tr><td>"Abort On Empty Panel ID"</td><td>bool</td><td>FALSE</td>
 *     <td>Stop tester and handler when handler <b>explicitely</b> gives an empty Panel ID (e.g. a zero length string), default is TRUE.<br>
 *         When FALSE or if the handler sends no Panel ID at all, tester will continue regardless of the Panel ID</td></tr>
 * <tr><td>"Abort On Missing Panel ID"</td><td>bool</td><td>FALSE</td>
 *     <td>Stop tester and handler when handler omits to send its Panel ID, default is FALSE.<br>
 *         When FALSE, tester will continue regardless the handler sends a the Panel ID or not</td></tr>
 * <tr><td>Max Sites Per Bin Block</td><td>long</td><td>32</td>
 *     <td>How many sites should contain a bin result block. Default is 32</td></tr>
 * <tr><td>Sites Supported</td><td>string</td><td>16</td><td>Will be queried from the prober, default 16</td></tr>
 * <tr><td>Use T handshake</td><td>bool</td><td>FALSE</td><td>Adds "T" query to SOT sequence</td></tr>
 * <tr><td>Panel ID</td><td>string</td><td></td><td>Get the panel identifier, as read by the handler.</td></tr>
 * </TABLE>
 *
 * \sa \ref curiAllEquipSettings
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">Settings Retrieved from Robot
 * <TR><TH>Setting Token<th>Type</th><TH>Description
 * <tr><td>Panel ID</td><td>string</td><td>Panel ID</td></tr>
 * <tr><td>Panel X</td><td>long</td><td>X coordinate</td></tr>
 * <tr><td>Panel Y</td><td>long</td><td>X coordinate</td></tr>
 * </TABLE>
 *
 * \par Example Configuration File Entry
 *
 * \code
    <Equipment EquipmentName="Tesec" Library="tesec">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="10"/>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin>0</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <stringSetting token="Min Hard Bin" value="0"/>
            <stringSetting token="Max Hard Bin" value="32"/>
        </Settings>
    </Equipment>

    <Equipment EquipmentName="TESEC 3270IH GPIB" Library="tesec">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="1"/>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin>0</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <stringSetting token="Min Hard Bin" value="1"/>
            <stringSetting token="Max Hard Bin" value="15"/>
        </Settings>
    </Equipment>

    <Equipment EquipmentName="TESEC 3270IH GPIB 9" Library="tesec">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="1"/>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin>0</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <stringSetting token="Min Hard Bin" value="1"/>
            <stringSetting token="Max Hard Bin" value="15"/>
        </Settings>
    </Equipment>

    <Equipment EquipmentName="TESEC 3270IH GPIB 9 SMH" Library="tesec">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="1"/>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin>0</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <stringSetting token="Min Hard Bin" value="1"/>
            <stringSetting token="Max Hard Bin" value="15"/>
        </Settings>
    </Equipment>

    <Equipment EquipmentName="TESEC 4170IH 240 Para" Library="tesec">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="1"/>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin>0</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <stringSetting token="Min Hard Bin" value="1"/>
            <stringSetting token="Max Hard Bin" value="31"/>
            <boolSetting token="Use 240 Para Protocol" value="TRUE"/>
            <boolSetting token="Check Active Versus XY Sites List" value="TRUE"/>
            <boolSetting token="Map Panel XY To Wafer Map XY" value="FALSE"/>
            <boolSetting token="Abort On Empty Panel ID" value="TRUE"/>
            <boolSetting token="Abort On Missing Panel ID" value="FALSE"/>
        </Settings>
    </Equipment>

 \endcode
 *
 */

#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>
#include <cmos_curi_barcode.h>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <vector>
#include <set>
#include <map>
#include <queue>

#include "curi_logging.h"
using namespace curi;

// Just in case the -DTOS_FIRST_SITE_NUM= is not specified on the command line
#ifndef TOS_FIRST_SITE_NUM
#define TOS_FIRST_SITE_NUM 0
#endif

#define CHUCK_DOWN 0
#define CHUCK_UP   1

#define SRQ_VALID      0x40
#define SRQ_L          0x4C

namespace tesec {
    class FrameCoord {
    public:
        int32_t x, y;
        FrameCoord(int32_t _x = -1, int32_t _y = -1) : x(_x), y(_y) {}
    };
}

namespace std {
template<> struct less< tesec::FrameCoord > {
    bool operator()(const tesec::FrameCoord& o1, const tesec::FrameCoord& o2) const {
        return    o1.x < o2.x
            || (!(o1.x < o2.x) && o1.y < o2.y);
    }
};

}

namespace utils {
namespace str {

// trim from start
std::string &trimLeft(std::string &s) {
    s.erase(s.begin(), std::find_if(s.begin(), s.end(),
            std::not1(std::ptr_fun<int, int>(std::isspace))));
    return s;
}

// trim from end
std::string &trimRight(std::string &s) {
    s.erase(std::find_if(s.rbegin(), s.rend(),
            std::not1(std::ptr_fun<int, int>(std::isspace))).base(), s.end());
    return s;
}

// trim from both ends
std::string &trim(std::string &s) {
    return trimLeft(trimRight(s));
}

} // namespace str
} // namespace utils


//////////////////////////////////////////////////////////////////////////

class theHandler : public curi::plugins::equipment {
private:
    std::string m_tVector;
    uint32_t m_sitesToBin;
    bool m_useT;
    bool m_siteCheckComplete;
    size_t m_dStrLen;
    int m_panelCount;
    CURI_LONG m_maxSitesPerBinBlock;
    bool m_use240ParaProtocol;
    bool m_mapPanelXyToWaferMapXy;
    bool m_checkActiveVsXySitesList;
    bool m_mapInProgress;
    bool m_enableMapLogic; // Equipment controlled mapping enable/disable
    bool m_sendWaferConfigInfo;
    bool m_abortOnEmptyPanelId;
    bool m_abortOnMissingPanelId;
    std::queue< std::pair< CURI_LONG, std::string > > m_srqFifo;  // to stack SRQ (and data) for correct map logic handling
    std::map< int32_t, tesec::FrameCoord > m_frameCoords;    // Needed for 240para mode, as we need to send X and Y with binning
    SUBSTRATE_TYPE m_substratetype;
    Logger *m_logger;

public:
    theHandler(curi::plugins::equipment_controller& cCtrl,
               const std::string& name,
               const std::string& rev);
    ~theHandler();

    bool InitEquipment(void);
    bool StartAutoTest(void);
    bool GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt);
    bool BinOut(const binInfoArray& binMap);

    bool onLotEnd(const std::string& ID, CURI_LONG lotNumber) {
        Tokens tokens;
        m_siteCheckComplete = false;
        m_panelCount = 1;
        tokens.push_back("OUT:TRUE");
        if(m_logger) m_logger->log(tokens);
        return true;
    }   

    bool onMapStart(std::string& mapID, CURI_LONG& mapNumber) {
        Tokens tokens;
        mapID = "";
        ctrl().getS("Panel ID", mapID);
        const size_t pos = mapID.find_last_not_of("0123456789");
        // No digit character found or found non-digit character is the last one
        if (std::string::npos == pos || mapID.length()-1 == pos) mapNumber = m_panelCount;
        else {
            std::istringstream iss(mapID.substr(pos+1));
            iss >> mapNumber;
        }
        if(mapID == "") {
            mapID = "NoRingIdFromRobot--1";
            mapNumber = -1;
        }
        tokens.push_back("OUT:TRUE");
        if(m_logger) m_logger->log(tokens);
        return true;
    }
    bool onMapEnd(const std::string& mapID, CURI_LONG mapNumber) {
        Tokens tokens;
        m_panelCount++;
        tokens.push_back("OUT:TRUE");
        if(m_logger) m_logger->log(tokens);
        return true;
    }

private:
    bool siteCheck(const std::string& dReply) {
        if (m_siteCheckComplete) return true; 

        size_t cPos = dReply.find_first_of(",");

        m_dStrLen = std::string::npos;

        if (std::string::npos != cPos)  {
            if (cPos > 12) { // "DnCsssxxxyyy" where n could be 1 to n chars for active duts
                if ('C' == dReply[(cPos-10)]) {
                    m_dStrLen = cPos - 11; // Remove "D" & "Csssxxxyyy"
                }
            }
        }

        int32_t nSites = ((dReply.length() -1) * 4);
        if (std::string::npos != m_dStrLen) nSites = m_dStrLen * 4;
        ctrl().sitesSupported(nSites);
        m_siteCheckComplete = true;
        return true;
    }
    bool originalSot(Tokens& tokens ,InterfaceControlEvent & evt,
            std::vector< std::string >& l_siteVector, std::vector< std::string >& l_activeSiteInfo);

    bool para240Sot(Tokens& tokens, InterfaceControlEvent & evt,
            std::vector< std::string >& l_siteVector, std::vector< std::string >& l_activeSiteInfo);

    bool originalBinOut(Tokens& tokens, const binInfoArray& binMap);
    bool para240BinOut(Tokens& tokens, const binInfoArray& binMap);
};

//////////////////////////////////////////////////////////////////////////

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& cCtrl)
{
    theHandler *handler = new theHandler(cCtrl, "Tesec", "1.1");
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
                       const std::string& rev) : curi::plugins::equipment(cCtrl)
{
    driverID(name);
    driverRevision(rev);
    m_sitesToBin = 0;
    m_useT = false;
    m_siteCheckComplete = false;
    m_substratetype = SUBSTRATETYPE_TRAY;
    m_panelCount = 1;
    m_maxSitesPerBinBlock = 32; // Default driver setup (covers 3260-IH and 4160-IH parallel by 16. // 64 block size is bigger)
    m_use240ParaProtocol = false;
    m_mapPanelXyToWaferMapXy = true;
    m_checkActiveVsXySitesList = false;
    m_mapInProgress = false;
    m_enableMapLogic = cCtrl.isMapping();
    m_sendWaferConfigInfo = false;
    m_abortOnEmptyPanelId = true;
    m_abortOnMissingPanelId = false;
    m_dStrLen = std::string::npos;
    std::string equipment_name("");
    bool logging_enable(false);
    cCtrl.getB("CURI Logging", logging_enable);
    cCtrl.getS("Validated Equipment Name", equipment_name);
    m_logger = new Logger(logging_enable, equipment_name);
}

theHandler::~theHandler() {
    if(m_logger) {
        delete m_logger;
        m_logger = NULL;
    }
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
    CURI_LONG l_nSites = 16;
    m_siteCheckComplete = false;

    if(!ctrl().getB("Use 240 Para Protocol", m_use240ParaProtocol)) {
        m_use240ParaProtocol = false;
    }
    // If request is to use this, then supported sites is 240, no matter
    // what the "Sites Supported" Equipment token says
    if(m_use240ParaProtocol) {
        ctrl().sitesSupported(240);
    }
    // Get the number of sites from the configuration
    // siteCheck will reset it as needed
    else {
        ctrl().getL("Sites Supported", l_nSites);
        ctrl().sitesSupported(l_nSites);
    }
    // When using "original" binning method, tells how many sites should contain each binning block.
    // Default is 32 sites per bin block to preserve original driver behavior
    if(!ctrl().getL("Max Sites Per Bin Block", m_maxSitesPerBinBlock)) {
        m_maxSitesPerBinBlock = 32;
    }
    // Should I push panel XY coords to the "standard" wafer map location or not?
    // Some customers may want it, some not, so give the ability to disengage this feature.
    // Default is true, to preserve original driver behavior.
    // Please note this parameter is ignored if Equipment is not declared as a mapping equipment.
    if(!ctrl().getB("Map Panel XY To Wafer Map XY", m_mapPanelXyToWaferMapXy)) {
        m_mapPanelXyToWaferMapXy = true;
    }
    m_mapPanelXyToWaferMapXy &= ctrl().isMapping();
    // Check active sites list matches with XY ones only if using 240 para protocol
    // Default is false, to preserve original driver behavior.
    if(!ctrl().getB("Check Active Versus XY Sites List", m_checkActiveVsXySitesList)) {
        m_checkActiveVsXySitesList = false;
    }
    // Send data used to fill the WCR (eventhough handler is unable to supply them).
    // Values come from the Parameters specified in the CURI config or from __ExtInterface parameters
    if(!ctrl().getB("Send Wafer Config", m_sendWaferConfigInfo)) {
        m_sendWaferConfigInfo = false;
    }
    // Abort testing if handler sends an empty panel ID
    // Default is true, as if the handler sends a panel ID it must contain a non-empty string
    if(!ctrl().getB("Abort On Empty Panel ID", m_abortOnEmptyPanelId)) {
        m_abortOnEmptyPanelId = true;
    }
    // Abort testing if handler does not send the panel ID at all
    // Default is false, as the handler can perfectly avoid sending a panel ID
    if(!ctrl().getB("Abort On Missing Panel ID", m_abortOnMissingPanelId)) {
        m_abortOnMissingPanelId = false;
    }
    tokens.push_back("OUT:TRUE");
    if(m_logger) m_logger->log(tokens);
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
    // As this is a start, lets clear the communications first.
    m_siteCheckComplete = false;

    if (!ctrl().clearAllComms()) return false;

    m_useT = false;
    if (!ctrl().getB("Use T handshake", m_useT)) m_useT = false;

    ctrl().mapSubstrateType(m_substratetype);
    
    // set the Robot ID if available.
    std::string l_reply("");
    std::string l_cmd("");
    if (ctrl().getS("RobotIDCommand", l_cmd)) {
        ctrl().curiQuery(l_cmd, l_reply);
        ctrl().setS("RobotID", l_reply);
    }
    tokens.push_back("OUT:TRUE");
    if(m_logger) m_logger->log(tokens);
    return true;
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

    // An SRQ was pushed in the pipeline just get it back, and let the
    // underlying processing happen. But do not pop it for now, as the
    // data is not processed here.
    // Otherwise, query the comm layer.
    if(!m_srqFifo.empty()) {
        l_spoll = m_srqFifo.front().first;
    }
    else if (!ctrl().directCommand("SERIAL_POLL", l_spoll)) {
        tokens.push_back("Serial poll failed");
        tokens.push_back("OUT:FALSE");
        if(m_logger) m_logger->log(tokens);
        return false;
    }

    if ((l_spoll & SRQ_VALID) != SRQ_VALID) {
        tokens.push_back("Invalid SRQ");
        tokens.push_back("OUT:FALSE");
        if(m_logger) m_logger->log(tokens);
        return false;
    }

    m_sitesToBin = 0;
    std::vector< std::string > l_siteVector;     // To handle the sites list
    std::vector< std::string > l_activeSiteInfo; // To handle site num, X and Y commands

    // Process SOT and handle processing errors if any
    const bool l_sotOk(m_use240ParaProtocol ?
            para240Sot (tokens, evt, l_siteVector, l_activeSiteInfo) :
            originalSot(tokens, evt, l_siteVector, l_activeSiteInfo));
    if(!l_sotOk) {
        tokens.push_back("OUT:FALSE");
        if(m_logger) m_logger->log(tokens);
        return false;
    }

    std::set< uint32_t > l_activeSitesList;
    bool l_haveDevices = false;

    // Build the active sites list
    int32_t l_groups = 0;
    uint32_t l_site = 0;
    for (l_groups = (l_siteVector.size() -1), l_site = 0; l_groups > -1; l_groups--) {
        m_sitesToBin += (l_siteVector[l_groups].length() * 4);
        for (int32_t charScan = (l_siteVector[l_groups].length() -1); charScan > -1; charScan--) {
            uint32_t n = 0, mask = 1;
            for (n = 0, mask = 0x01; n < 4; n++, l_site++, mask <<= 1) {
                if ((mask & l_siteVector[l_groups][charScan]) == mask) {
                    activeDuts[l_site] = 1;
                    l_activeSitesList.insert(l_site);
                    l_haveDevices = true;
                }
            }
        }
    }

    // Get the per-site XY frame coords
    std::set< uint32_t > l_xySitesList;
    m_frameCoords.clear(); // 240 Para protocol needs those when we send binning. So store site/X/Y data.
    if (l_activeSiteInfo.size()) {
        // Force reference site coordinates reset to 0,0 so the offset we set later is always
        // the handler site coordinates, whatever the TP sets in it X/Y coordinates.
        if(m_mapPanelXyToWaferMapXy) {
            ctrl().mapSiteCoOrds(0, 0);
        }
        // 9 chars, SSSXXXYYY
        for (size_t idx = 0; idx < l_activeSiteInfo.size(); idx++) {
            int32_t l_site=-1, l_x=-1, l_y=-1;
            bool ok = (l_activeSiteInfo[idx].size() == 9);
            if (ok) ok &= (1 == sscanf(l_activeSiteInfo[idx].substr(0, 3).c_str(), "%d", &l_site));
            if (ok) ok &= (1 == sscanf(l_activeSiteInfo[idx].substr(3, 3).c_str(), "%d", &l_x));
            if (ok) ok &= (1 == sscanf(l_activeSiteInfo[idx].substr(6, 3).c_str(), "%d", &l_y));
            // Bring site num to CURI reference => First site number is 0
            l_site -= 1;
            if (ok) {
                l_xySitesList.insert(l_site);
                m_frameCoords.insert(std::make_pair(l_site, tesec::FrameCoord(l_x, l_y)));
                // Export panel XY to wafer map XY when requested
                if(m_mapPanelXyToWaferMapXy) {
                    ctrl().siteOffset(l_site, l_x, l_y);
                }
                // For most of CURI APIs, the first site number is 0,
                // But depending on the os above it, it may be 0 or 1 (like for Unison)
                // So there is a bit of +1/-1 gym to handle here with the TOS_FIRST_SITE_NUM directive...
                ctrl().setL(l_site+TOS_FIRST_SITE_NUM, "Panel X", l_x);
                ctrl().setL(l_site+TOS_FIRST_SITE_NUM, "Panel Y", l_y);
            }
        }
    }
    // Ensure the active sites list matches with the sites we have coordinates on
    if(m_checkActiveVsXySitesList && l_activeSitesList != l_xySitesList) {
        ctrl().curiWrite("A"); // Send out alarm to handler in case of mismatch
                               // This will stop the handler
        ctrl().sendCuriMessage("error", "Active sites vs. XY coords sites list mismatch.\nAbort.");
        tokens.push_back("Active sites mismatch");
        tokens.push_back("OUT:FALSE");
        if(m_logger) m_logger->log(tokens);
        return false;
    }

    if (m_useT) m_tVector = "";
    if (m_useT) {
        m_tVector = "";
    std::string l_reply;
        if (ctrl().curiQuery("T", l_reply)) { // Simple T for the moment
            if ((l_reply[0] == 'T') && (l_reply[l_reply.length()-1] == 'Q')) {
                m_tVector = l_reply.substr(0, l_reply.length()-1);
            }
        }
    }

    std::vector<uint32_t> l_allSites;
    std::copy(l_activeSitesList.begin(), l_activeSitesList.end(), std::back_inserter(l_allSites));
    if (l_haveDevices && (START_MAP != evt)) {
        evt = START_DEVICE;
        getBarcodeHelper().process2DID(l_allSites);
    }
    tokens.push_back("End");
    tokens.push_back(std::string("OUT:") + (l_haveDevices ? "TRUE":"FALSE"));
    if(m_logger) m_logger->log(tokens);
    return l_haveDevices;
}


//////////////////////////////////////////////////////////////////////////
//
// Legacy SOT command support
//
//

bool theHandler::originalSot(Tokens& tokens, InterfaceControlEvent & evt,
        std::vector< std::string >& siteVector, std::vector< std::string >& activeSiteInfo)
{
    std::string l_reply("");
    // I have and SRQ and data in the fifo.
    // Pop and process it instead of querying the robot.
    if (m_enableMapLogic && !m_srqFifo.empty()) {
        l_reply = m_srqFifo.front().second;
        m_srqFifo.pop();
    }
    if (l_reply.length()==0 && !ctrl().curiQuery("D", l_reply)) {
        tokens.push_back("curiQuery(\"D\") failed");
        return false;
    }
    // If the robot replied with I, it means we have the panel ID, the effective "D"
    // command reply will come later.
    if ('I' == l_reply[0]) {
        std::string l_currentPanelId;
        if(!ctrl().getS("Panel ID", l_currentPanelId)) {
            l_currentPanelId = "";
        }
        const bool l_panelIdHasChanged(l_reply.substr(1) != l_currentPanelId);
        // Panel ID has chaged, so need to gr through the SRQ + Data cache and the mapping stuff
        if(l_panelIdHasChanged) {
            // A map is already in progress. So this is a new map.
            // So cache 'I' reply and 'D' reply to the fifo and return end map.
            if(m_enableMapLogic && m_mapInProgress) {
                m_srqFifo.push(std::make_pair(SRQ_VALID, l_reply));
                l_reply="";
                ctrl().curiRead(l_reply);
                m_srqFifo.push(std::make_pair(SRQ_VALID, l_reply));
                evt = END_MAP;
                m_mapInProgress = false;
                return false;
            }
            // Trim spaces from the "I<something>" string
            utils::str::trim(l_reply);
            // Handler returned an empty Panel ID => send abort to the handler
            if(m_abortOnEmptyPanelId && l_reply.length() == 1) {
                tokens.push_back("Invalid reply to \"D\"command: Ring ID is empty");
                ctrl().curiWrite("A");
                ctrl().sendCuriMessage("error", "Invalid reply to \"D\" command: Ring ID is empty.\nAbort.");
                return false;
            }
            ctrl().setS("Panel ID", l_reply.substr(1));
        }
        // Now we should get the "real" 'D' command reply. Get it and keep working.
        // And again, I have more data in the fifo. Pop and process it instead of querying the robot.
        if(m_enableMapLogic && !m_srqFifo.empty()) {
            l_reply = m_srqFifo.front().second;
            m_srqFifo.pop();
        }
        else if (!ctrl().curiRead(l_reply)) {
            tokens.push_back("Invalid reply to \"D\" command");
            return false; // Get the real D response now.
        }
    }
    // I received something else than "I"/panel ID and I asked it to be mandatory
    else if(m_abortOnMissingPanelId) {
        tokens.push_back("Invalid reply to \"D\" command. I did not receive a Ring ID while it is mandatory");
        ctrl().curiWrite("A");
        ctrl().sendCuriMessage("error", "Invalid reply to \"D\" command: I did not receive a Ring ID while it is mandatory.\nAbort.");
        return false;
    }

    if ('D' != l_reply[0]) {
        tokens.push_back("Invalid reply to \"D\"command");
        ctrl().curiWrite("A");
        ctrl().sendCuriMessage("error", "Invalid reply to \"D\" command: it does not start with 'D' or 'I'.\nAbort.");
        return false; // Did not get the D start string.
    }

    siteCheck(l_reply);

    std::string::iterator sIter;
    for (sIter = l_reply.begin(); sIter != l_reply.end(); sIter++) if (*sIter == ',') *sIter = ' ';

    std::string l_eachVal;

    // Get effective active sites list
    siteVector.clear();
    {
        std::istringstream l_is(l_reply.substr(1, m_dStrLen));
        do {
            l_is >> l_eachVal;
            siteVector.push_back(l_eachVal);
        } while (!l_is.eof());
    }

    if (siteVector.size() < 1) {
        tokens.push_back("Send Abort");
        ctrl().curiWrite("A"); // Send out Echo NG if we received no data from a D command
                               // This will stop the handler
        return false;
    }

    // Get per site X/Y coordinates if any
    activeSiteInfo.clear();
    if (std::string::npos != m_dStrLen) {
        std::istringstream l_is(l_reply.substr(m_dStrLen + 2)); // By pass 'D' & 'C'
        do {
            l_is >> l_eachVal;
            activeSiteInfo.push_back(l_eachVal);
        } while (!l_is.eof());
    }
    if(m_enableMapLogic && !m_mapInProgress) {
        m_mapInProgress = true;
        evt = START_MAP;
    }
    return true;
}


//////////////////////////////////////////////////////////////////////////
//
// Para240 SOT command support
//
//

bool theHandler::para240Sot(Tokens& tokens, InterfaceControlEvent & evt,
        std::vector< std::string >& siteVector, std::vector< std::string >& activeSiteInfo) {
    std::string l_reply("");
    // I have and SRQ and data in the fifo.
    // Pop and process it instead of querying the robot.
    if(m_enableMapLogic && !m_srqFifo.empty()) {
        l_reply = m_srqFifo.front().second;
        m_srqFifo.pop();
    }

    if (l_reply.length()==0 && !ctrl().curiQuery("D", l_reply)) {
        tokens.push_back("curiQuery(\"D\") failed");
        return false;
    }
    else if(l_reply.length() <= 0) {
        tokens.push_back("\"D\" command reply was empty");
        return false;
    }
    // If the robot replied with I, it means we have the panel ID, the effective "D"
    // command reply will come later.
    if ('I' == l_reply[0]) {
        std::string l_currentPanelId;
        if(!ctrl().getS("Panel ID", l_currentPanelId)) {
            l_currentPanelId = "";
        }
        const bool l_panelIdHasChanged(l_reply.substr(1) != l_currentPanelId);
        // Panel ID has chaged, so need to gr through the SRQ + Data cache and the mapping stuff
        if(l_panelIdHasChanged) {
            // A map is already in progress. So this is a new map.
            // So cache 'I' reply and 'D' reply to the fifo and return end map.
            if(m_enableMapLogic && m_mapInProgress) {
                m_srqFifo.push(std::make_pair(SRQ_VALID, l_reply));
                l_reply="";
                ctrl().curiRead(l_reply);
                m_srqFifo.push(std::make_pair(SRQ_VALID, l_reply));
                m_mapInProgress = false;
                evt = END_MAP;
                return false;
            }
            // Trim spaces from the "I<something>" string
            utils::str::trim(l_reply);
            // Handler returned an empty Panel ID => send abort to the handler
            if(m_abortOnEmptyPanelId && l_reply.length() == 1) {
                tokens.push_back("Invalid reply to \"D\"command: Ring ID is empty");
                ctrl().curiWrite("A");
                ctrl().sendCuriMessage("error", "Invalid reply to \"D\" command: Ring ID is empty.\nAbort.");
                return false;
            }
            ctrl().setS("Panel ID", l_reply.substr(1));
        }
        // Now we should get the "real" 'D' command reply. Get it and keep working.
        // And again, I have more data in the fifo. Pop and process it instead of querying the robot.
        if(m_enableMapLogic && !m_srqFifo.empty()) {
            l_reply = m_srqFifo.front().second;
            m_srqFifo.pop();
        }
        else if (!ctrl().curiRead(l_reply)) {
            tokens.push_back("Invalid reply to \"D\" command");
            return false;
        }
    }
    // I received something else than "I"/panel ID and I asked it to be mandatory
    else if(m_abortOnMissingPanelId) {
        tokens.push_back("Invalid reply to \"D\" command. I did not receive a Ring ID while it is mandatory");
        ctrl().curiWrite("A");
        ctrl().sendCuriMessage("error", "Invalid reply to \"D\" command: I did not receive a Ring ID while it is mandatory.\nAbort.");
        return false;
    }
    if ('S' != l_reply.at(0)) {
        tokens.push_back("Invalid reply to \"D\" command: it does not start with 'S' or 'I'");
        ctrl().curiWrite("A");
        ctrl().sendCuriMessage("error", "Invalid reply to \"D\" command: it does not start with 'S' or 'I'.\nAbort.");
        return false; // Did not get the S start string.
    }
    if ('Q' != l_reply.at(l_reply.length()-1)) {
        tokens.push_back("Invalid reply to \"D\" command: it does not end with 'Q'");
        ctrl().curiWrite("A");
        ctrl().sendCuriMessage("error", "Invalid reply to \"D\" command: it does not end with 'Q'.\nAbort.");
        return false; // Did not get the Q end string.
    }

    siteVector.clear(); activeSiteInfo.clear();
    std::istringstream iss(l_reply.substr(2));
    while(iss.good() && !iss.eof()) {
        std::string oneToken;
        std::getline(iss, oneToken, ',');
        // Just one ASCII character: we have site map if character is
        // between @ (no sites to test in that block) and 'O' (4 sites to test in that block)
        if(oneToken.length() == 1 && oneToken.at(0) >= '@' && oneToken.at(0) <= 'O' ) {
            siteVector.push_back(oneToken);
        }
        // SSSXXXYYY, SSS, XXX and YYY being digits
        else if(oneToken.length() == 9 && oneToken.find_first_not_of("0123456789") == std::string::npos) {
            activeSiteInfo.push_back(oneToken);
        }
        // else... well just drop the data...
    }

    // In legacy mode, this is done in siteCheck function
    if(!m_siteCheckComplete) {
        ctrl().sitesSupported(siteVector.size() * 4);
        m_siteCheckComplete = true;
    }

    // No data in SOT... This is unexpected
    if (siteVector.size() < 1) {
        tokens.push_back("Send Abort");
        ctrl().curiWrite("A"); // Send out Echo NG if we received no data from a A command
                               // This will stop the handler
        return false;
    }
    if(m_enableMapLogic && !m_mapInProgress) {
        m_mapInProgress = true;
        evt = START_MAP;
    }
    return true;
}


//////////////////////////////////////////////////////////////////////////
//
// User Send Bin Info function
//
//

bool theHandler::BinOut(const binInfoArray& binMap)
{
    Tokens tokens;

    const bool ok(m_use240ParaProtocol ? para240BinOut(tokens, binMap): originalBinOut(tokens, binMap));

    tokens.push_back(std::string("OUT:") + (ok ? "TRUE":"FALSE"));
    if(m_logger) m_logger->log(tokens);
    return ok;
}

bool theHandler::originalBinOut(Tokens& tokens, const binInfoArray& binMap) {
    std::string l_binBuf(m_sitesToBin, '@');

    binInfoArray::const_iterator binIter;
    for (binIter = binMap.begin(); binIter != binMap.end(); binIter++) {
    int l_siteLoc = (m_sitesToBin - binIter->second.siteNumber -1);
        if (l_siteLoc > -1) l_binBuf[l_siteLoc] += (((unsigned char)binIter->second.hardBin) & 0x3F);
    }


    std::string l_sBin("S");
    // need to cast to avoid signed vs. unsigned comparison on the coming if statement
    const uint32_t l_maxSitesPerTextBlock(static_cast< uint32_t >(m_maxSitesPerBinBlock & 0xFFFFFFFFUL));

   // need to make sure that the site count is supportable
   if (m_sitesToBin <= l_maxSitesPerTextBlock ) {
      l_sBin += (unsigned char )('@' + m_sitesToBin);
      l_sBin += l_binBuf;
      if (m_useT) l_sBin += m_tVector;
   }
   else { // Fragment binning reply in several blocks, with a maximum of l_maxSitesPerTextBlock sites per block
      size_t l_curPos = 0;
      uint32_t l_nSteps = (uint32_t) (m_sitesToBin / l_maxSitesPerTextBlock);
      for (uint32_t idx = 0; idx < l_nSteps; idx++, l_curPos += l_maxSitesPerTextBlock) {
         if (idx) l_sBin += ',';
         l_sBin += (unsigned char )('@' + l_maxSitesPerTextBlock);
         l_sBin += l_binBuf.substr(l_curPos, l_maxSitesPerTextBlock);
      }
      // Check if we have any remainders.
      if (l_curPos < m_sitesToBin) {
         l_sBin += ',';
         l_sBin += (unsigned char )('@' + (m_sitesToBin - l_curPos));
         l_sBin += l_binBuf.substr(l_curPos, std::string::npos);
      }
      if (m_useT) l_sBin += m_tVector;
   }

    l_sBin += "Q";

    bool ok = true;

    if (m_useT) {
        std::string reply("");
        ok = ctrl().curiQuery(l_sBin, reply);
        if (l_sBin.compare(reply) != 0) ctrl().curiWrite("A");
    }
    else ok = ctrl().curiWrite(l_sBin);

    return ok;
}

bool theHandler::para240BinOut(Tokens& tokens, const binInfoArray& binMap) {
    std::ostringstream oss;
    oss << "S,";

    // Tesec documentation does not mention it, but in 240 para mode, higher sites number
    // binning must be sent first.
    binInfoArray::const_reverse_iterator binIter;
    for (binIter = binMap.rbegin(); binIter != binMap.rend(); binIter++) {
        const int l_site = binIter->second.siteNumber;
        std::map< int32_t, tesec::FrameCoord >::const_iterator itr(m_frameCoords.find(l_site));
        // I have this site XY data, so I can build a reply for the handler
        // If there is no XY recorded from SOT, then send 999 as X and Y coordinates
        oss << std::setw(3) << std::setfill('0') << (l_site+TOS_FIRST_SITE_NUM);    // Site num (+1 as robot 1st site is #1, while CURI one is #0)
        oss << std::setw(3) << std::setfill('0') << (itr != m_frameCoords.end() ? itr->second.x : 999);    // X coordinate
        oss << std::setw(3) << std::setfill('0') << (itr != m_frameCoords.end() ? itr->second.y : 999);    // Y coordinate
        oss << std::setw(2) << std::setfill('0') << binIter->second.hardBin; // bin
        oss << ',';
        // Clear those tokens prior next run
        ctrl().setL(l_site+TOS_FIRST_SITE_NUM, "Panel X", -32768);
        ctrl().setL(l_site+TOS_FIRST_SITE_NUM, "Panel Y", -32768);
    }
    oss << 'Q';
    std::string l_sBin(oss.str());
    bool ok = true;
    if (m_useT) {
        std::string reply("");
        ok = ctrl().curiQuery(l_sBin, reply);
        if (l_sBin.compare(reply) != 0) ctrl().curiWrite("A");
    }
    else ok = ctrl().curiWrite(l_sBin);

    return ok;
}
