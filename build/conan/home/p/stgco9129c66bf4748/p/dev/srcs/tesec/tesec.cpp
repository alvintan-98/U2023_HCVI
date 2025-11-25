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
 * \endcode
 *
 */

#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>
#include <sstream>
#include <algorithm>
#include <vector>
#include <cmos_curi_barcode.h>

#define CHUCK_DOWN 0
#define CHUCK_UP   1

#define SRQ_VALID	  0x40
#define SRQ_L		  0x4C

#define DISABLE_MAP_LOGIC 1
#define MAX_SITES_PER_TEXT_BLOCK 32

//////////////////////////////////////////////////////////////////////////

class theHandler : public curi::plugins::equipment {
private:
	std::string m_tVector;
	uint32_t m_sitesToBin;
	bool m_useT;
        bool m_siteCheckComplete;
        size_t m_dStrLen;
        int m_panelCount;
	SUBSTRATE_TYPE m_substratetype;

public:
    theHandler(curi::plugins::equipment_controller& cCtrl,
               const std::string& name,
               const std::string& rev);

    bool InitEquipment(void);
    bool StartAutoTest(void);
    bool GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt);
    bool BinOut(const binInfoArray& binMap);

    bool onLotEnd(const std::string& ID, CURI_LONG lotNumber) {
        m_siteCheckComplete = false;
        m_panelCount = 1;
        return true;
    }   

    bool onMapStart(std::string& mapID, CURI_LONG& mapNumber) {
        mapID = "";
        ctrl().getS("Panel ID", mapID);
        size_t pos = mapID.find_first_of("0123456789");
        if (std::string::npos == pos) mapNumber = m_panelCount;
        else {
	    int32_t tempMapNumber = 0;
            if (1 != sscanf(mapID.substr(pos).c_str(), "%d", &tempMapNumber)) mapNumber = m_panelCount;
	    else mapNumber = tempMapNumber;
        }
        return true;
    }
    bool onMapEnd(const std::string& mapID, CURI_LONG mapNumber) {
        m_panelCount++;
        return true;
    }

    bool siteCheck(const std::string& dReply) {
        if (m_siteCheckComplete) return true; 

        size_t cPos = dReply.find_first_of(",");

        m_dStrLen = std::string::npos;

        if (!DISABLE_MAP_LOGIC) ctrl().isMapping(false);

        if (std::string::npos != cPos)  {
            if (cPos > 12) { // "DnCsssxxxyyy" where n could be 1 to n chars for active duts
                if ('C' == dReply[(cPos-10)]) {
                    m_dStrLen = cPos - 11; // Remove "D" & "Csssxxxyyy"
                    if (!DISABLE_MAP_LOGIC) ctrl().isMapping(true);
                }
            }
        }

        int32_t nSites = ((dReply.length() -1) * 4);
        if (std::string::npos != m_dStrLen) nSites = m_dStrLen * 4;
        ctrl().sitesSupported(nSites);
        m_siteCheckComplete = true;
        return true;
    }
};

//////////////////////////////////////////////////////////////////////////

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& cCtrl)
{
    theHandler *handler = new theHandler(cCtrl, "Tesec", "1.0");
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
    m_sitesToBin = 0;
    m_useT = false;
    m_siteCheckComplete = false;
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
    CURI_LONG l_nSites = 16;
    m_siteCheckComplete = false;

    // Get the number of sites from the configuration
    // siteCheck will reset it as needed
    ctrl().getL("Sites Supported", l_nSites);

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

    return true;
}

//////////////////////////////////////////////////////////////////////////
//
// Ready To Test? function.
//
//

bool theHandler::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
{
	CURI_LONG l_spoll = 0;
        std::vector<uint32_t> l_allSites;
	if (!ctrl().directCommand("SERIAL_POLL", l_spoll)) return false;

	if ((l_spoll & SRQ_VALID) != SRQ_VALID) return false;

	m_sitesToBin = 0;

	std::string l_reply("");
	if (!ctrl().curiQuery("D", l_reply)) return false;

        if ('I' == l_reply[0]) {
            ctrl().setS("Panel ID", l_reply.substr(1));
            if (!DISABLE_MAP_LOGIC) evt = END_MAP;
	    if (!ctrl().curiRead(l_reply)) return false; // Get the real D response now.
        }

        if ('D' != l_reply[0]) return false; // Did not get the D start string.

        siteCheck(l_reply);

	std::string::iterator sIter;
	for (sIter = l_reply.begin(); sIter != l_reply.end(); sIter++) if (*sIter == ',') *sIter = ' ';

	std::string l_eachVal;

        std::vector<std::string> l_siteVector;
	{
            std::istringstream l_is(l_reply.substr(1, m_dStrLen));
            do {
	        l_is >> l_eachVal;
                l_siteVector.push_back(l_eachVal);
            } while (!l_is.eof());
        }

        
	if (l_siteVector.size() < 1) {
		ctrl().curiWrite("A"); // Send out Echo NG if we recieved no data from a D command
                                       // This will stop the handler
		return false;
	}


        std::vector<std::string> l_activeSiteInfo;
	if (std::string::npos != m_dStrLen) {
            std::istringstream l_is(l_reply.substr(m_dStrLen + 2)); // By pass 'D' & 'C'
            do {
	        l_is >> l_eachVal;
                l_activeSiteInfo.push_back(l_eachVal);
            } while (!l_is.eof());
        }

       bool l_haveDevices = false;

	int32_t l_groups = 0;
	uint32_t l_site = 0;
        
	for (l_groups = (l_siteVector.size() -1), l_site = 0; l_groups > -1; l_groups--) {
		m_sitesToBin += (l_siteVector[l_groups].length() * 4);
		for (int32_t charScan = (l_siteVector[l_groups].length() -1); charScan > -1; charScan--) {
			uint32_t n = 0, mask = 1;
			for (n = 0, mask = 0x01; n < 4; n++, l_site++, mask <<= 1) {
				if ((mask & l_siteVector[l_groups][charScan]) == mask) {
					activeDuts[l_site] = 1;
                                        l_allSites.push_back(l_site);
                                        l_haveDevices = true;
				}
			}
		}
	}


        if (l_activeSiteInfo.size()) {
            // 9 chars, SSSXXXXYYYY
            int32_t l_site, l_x, l_y;
            for (size_t idx = 0; idx < l_activeSiteInfo.size(); idx++) {
                bool ok = (l_activeSiteInfo[idx].size() == 9);
                if (ok) ok &= (1 == sscanf(l_activeSiteInfo[idx].substr(0, 3).c_str(), "%d", &l_site));
                if (ok) ok &= (1 == sscanf(l_activeSiteInfo[idx].substr(3, 3).c_str(), "%d", &l_x));
                if (ok) ok &= (1 == sscanf(l_activeSiteInfo[idx].substr(6, 3).c_str(), "%d", &l_y));
                if (ok) {
                    ctrl().mapSiteCoOrds((l_site-1), l_x, l_y, 0);
                    ctrl().setL(l_site-1, "Panel X", l_x);
                    ctrl().setL(l_site-1, "Panel Y", l_y);
                }
            }
        }

	if (m_useT) m_tVector = "";
	if (m_useT) {
	    m_tVector = "";
            if (ctrl().curiQuery("T", l_reply)) { // Simple T for the moment
                if ((l_reply[0] == 'T') && (l_reply[l_reply.length()-1] == 'Q')) {
                    m_tVector = l_reply.substr(0, l_reply.length()-1);
                }
            }
        }

	if (l_haveDevices && (START_MAP != evt)){
            evt = START_DEVICE;
            getBarcodeHelper().process2DID(l_allSites);
        }
	return l_haveDevices;
}


//////////////////////////////////////////////////////////////////////////
//
// User Send Bin Info function
//
//

bool theHandler::BinOut(const binInfoArray& binMap)
{

    std::string l_binBuf(m_sitesToBin, '@');

    binInfoArray::const_iterator binIter;
    for (binIter = binMap.begin(); binIter != binMap.end(); binIter++) {
	int l_siteLoc = (m_sitesToBin - binIter->second.siteNumber -1);
        if (l_siteLoc > -1) l_binBuf[l_siteLoc] += (((unsigned char)binIter->second.hardBin) & 0x3F);
    }


    std::string l_sBin("S");

   // need to make sure that the site count is supportable
   if (m_sitesToBin <= MAX_SITES_PER_TEXT_BLOCK ) {
      l_sBin += (unsigned char )('@' + m_sitesToBin);
      l_sBin += l_binBuf;
      if (m_useT) l_sBin += m_tVector;
   }
   else { // Split into by MAX_SITES_PER_TEXT_BLOCK slots...?
      size_t l_curPos = 0;
      uint32_t l_nSteps = (uint32_t) (m_sitesToBin / MAX_SITES_PER_TEXT_BLOCK);
      for (uint32_t idx = 0; idx < l_nSteps; idx++, l_curPos += MAX_SITES_PER_TEXT_BLOCK) {
         if (idx) l_sBin += ',';
         l_sBin += (unsigned char )('@' + MAX_SITES_PER_TEXT_BLOCK);
         l_sBin += l_binBuf.substr(l_curPos, MAX_SITES_PER_TEXT_BLOCK);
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

