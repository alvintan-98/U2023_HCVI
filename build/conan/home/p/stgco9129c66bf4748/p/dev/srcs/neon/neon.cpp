/*!
 * \addtogroup neonDriver neon 
 * \ingroup curiEquipModules
 *
 * \section curineonDriver neon Module
 *
 * \par The neon driver is only available on Unison platform.
 * 
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH>Communication Layer<TH>Mapping
 * <TR><TD>\ref curiSerialComms <TD>Yes
 * </TABLE><br>
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">neon Specific Settings
 * <TR><TH>Setting Token<th>Type</th><TH>Default Value<TH colspan="2">Description
 * <tr><td>Site Supported</td><td>long</td><td>8</td><td>Max number of supported sites.</td></tr>
 * <tr><td>Use ReelID as WaferID</td><td>bool</td><td>FALSE</td><td>If set to "TRUE", the ReelID will be used in the STDF.</td></tr>
 * </TABLE>
 *
 * \sa \ref curiAllEquipSettings
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">Settings Retrieved from Robot
 * <TR><TH>Setting Token<th>Type</th><TH>Description
 * <tr><td>Robot ID</td><td>string</td><td>Robot ID</td></tr>
 * <tr><td>IndexData</td><td>string</td><td>Contains the the entire index data given by the handler. The format of the string is siteNo,column,row,tool;</td></tr>
 * </TABLE>
 *
 * \par Example Configuration File Entry
 *
 * \code
     <Equipment EquipmentName="Neon" Library="neon">
        <CommunicationsList>
            <RS232_IF>
                <Settings>
                    <stringSetting token="BAUD" value="9600"/>
                    <stringSetting token="Parity" value="NONE"/>
                    <stringSetting token="StopBit" value="ONE"/>
                    <stringSetting token="DataSize" value="8"/>
                    <stringSetting token="Timeout" value="500"/>
                    <boolSetting token="STX ETX" value="TRUE"/>
                    <stringSetting token="Port" value="/dev/ttyS0"/>
                    <!--boolSetting token="CURI Logging" value="TRUE" /-->
                </Settings>
            </RS232_IF>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin>0</ErrorHardBin>
            <ErrorSoftBin>9999</ErrorSoftBin>
            <!--stringSetting token="RobotIDCommand" value="*IDN?"/-->
            <boolSetting token="Equipment Sets Lot ID" value="TRUE"/>
            <boolSetting token="Equipment Sets Map ID" value="TRUE"/>
            <!--boolSetting token="Use ReelID as WaferID" value="TRUE"/-->
            <stringSetting token="Min Hard Bin" value="0"/>
            <stringSetting token="Max Hard Bin" value="63"/>
        </Settings>
    </Equipment>
 * \endcode
 *
 */

#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>

#include "curi_logging.h"
#include <cmos_curi_barcode.h>

using namespace curi;


//////////////////////////////////////////////////////////////////////////

class theHandler : public curi::plugins::equipment {
private:
    std::string m_lotID;
    std::string m_mapID;
    std::string m_reelID;
    bool m_BinTypeIsHardBin;
    bool m_isWafer;
    bool m_isReel;
    SUBSTRATE_TYPE m_substratetype;
    bool m_useReelID;
    std::map<int,int> m_ActiveSites;
    Logger *m_logger;

public:
    theHandler(curi::plugins::equipment_controller& cCtrl,
               const std::string& name,
               const std::string& rev);

    bool InitEquipment(void);
    bool StartAutoTest(void);
    bool GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt);
    bool BinOut(const binInfoArray& binMap);    

    bool onLotStart(std::string& lotID, CURI_LONG& lotNumber) {
        if(m_lotID.empty()){
            ctrl().curiQuery("LotID?",m_lotID);
        }
        lotID = m_lotID;
        return true;
    }

    bool onMapStart(std::string& mapID, CURI_LONG& mapNumber) {
        if(m_mapID.empty()){
            ctrl().curiQuery("WaferID?",m_mapID);
        }
        mapID = m_mapID;
        if( m_isReel && m_useReelID ) {
            if(m_reelID.empty()){
                ctrl().curiQuery("ReelID?",m_mapID);
            }
            mapID = m_reelID;
        }
        return true;
    }

};

//////////////////////////////////////////////////////////////////////////

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& cCtrl)
{
    theHandler *handler = new theHandler(cCtrl, "Neon", "1.0");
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
                       const std::string& rev) : equipment(cCtrl,0,createLogger(cCtrl)),
    m_lotID(""),
    m_mapID(""),
    m_BinTypeIsHardBin(true),
    m_isWafer(false),
    m_isReel(false),
    m_substratetype(SUBSTRATETYPE_WAFER),
    m_useReelID(false),
    m_logger(createLogger(cCtrl))
{
    driverID(name);
    driverRevision(rev);
}

//////////////////////////////////////////////////////////////////////////
//
// User Initialization function.
//
//

bool theHandler::InitEquipment(void)
{
    CURI_LONG l_nSites = 4;
    std::string l_value("");

    // Get the number of sites from the configuration
    ctrl().getL("Sites Supported", l_nSites);

    ctrl().sitesSupported(l_nSites);
    if (ctrl().getS("BIN_TYPE", l_value)) {
	if (_STRNICMP_("soft", l_value.c_str()) == 0) m_BinTypeIsHardBin = false;
    }
    
    if (ctrl().getS("Use ReelID as WaferID", l_value)) {
        if (_STRNICMP_("TRUE", l_value.c_str()) == 0) m_useReelID = true;
    }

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
//////////////////////////////////////////////////////////////////////////

bool theHandler::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
{
    Tokens tokens;
    std::string reply="";
    size_t pos,len;

    bool l_haveSite = false;

    if(ctrl().curiRead(reply)){
        if(strncmp(reply.c_str(),"SOL",3)==0){
            pos=reply.find_last_of(',');
            len=reply.length();
            m_lotID=reply.substr((pos+1),(len-pos));
            evt=START_LOT;
        }
        else if(strncmp(reply.c_str(),"EOL",3)==0){
            evt=END_LOT;
        }
        else if(strncmp(reply.c_str(),"SOW",3)==0){
            m_isWafer=true;
            pos=reply.find_last_of(',');
	    len=reply.length();
	    m_mapID=reply.substr((pos+1),(len-pos));
	    evt=START_MAP;
	}
	else if( (strncmp(reply.c_str(),"EOW",3)==0)||(strncmp(reply.c_str(),"EOR",3)==0) ){
	    evt=END_MAP;
	}
	else if(strncmp(reply.c_str(),"SOI",3)==0){
            pos=reply.find_first_of(',');
            len=reply.length();
            std::string temp=reply.substr((pos+1),(len-pos));
            ctrl().setS("IndexData",temp);
        }	
        else if(strncmp(reply.c_str(),"SOR",3)==0){
            m_isReel=true;
            pos=reply.find_last_of(',');
            len=reply.length();
            m_reelID=reply.substr((pos+1),(len-pos));
            evt=START_MAP;
        }
        else if(strncmp(reply.c_str(),"SOT",3)==0){
            unsigned int l_Sites = 0;
            int idx = 0;
            int nSites = ctrl().sitesSupported();
            uint32_t mask = 0x01;
            std::vector<uint32_t> l_allSites;
            sscanf(reply.c_str(),"SOT,%d",&l_Sites);
            for (idx = 0, mask = 0x01; idx < nSites; idx++, mask <<= 1) {
                if (l_Sites & mask) {
                    activeDuts[idx] = 1;
                    l_allSites.push_back(idx);
                    l_haveSite = true;
                }
            }
            m_ActiveSites = activeDuts;
            if(l_haveSite) {
                evt=START_DEVICE;
                getBarcodeHelper().process2DID(l_allSites);
            }
        }
    }
    tokens.push_back("OUT:" + l_haveSite?"TRUE":"FALSE"); 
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

    int nSites = ctrl().sitesSupported();
    CURI_LONG bin;
    CURI_LONG siteNo;

    binOut = "EOT,";
    char temp[24],tempBin[24];

    binIter = binMap.begin();
    for (int32_t idx = 0 ; idx < nSites ; idx++) {
        temp[0]='\0';
        siteNo = binIter->second.siteNumber;
        bin = (m_BinTypeIsHardBin ? binIter->second.hardBin : binIter->second.softBin);
        sprintf(temp, "%02" _CURI_STRINGIFY_(_CURI_LONG_FS_),siteNo + 1);
        sprintf(tempBin, ",%" _CURI_STRINGIFY_(_CURI_LONG_FS_),bin);
        if (m_ActiveSites[idx] == 1) {
            binOut += temp;
            binOut += tempBin;
            binIter++;
        }
        if ( m_ActiveSites[idx+1] == 1 ) binOut += ";";
    }

    if (!ctrl().curiWrite(binOut)) { // Stop on comms error.
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;
    }

    tokens.push_back("OUT:TRUE");
    m_logger->log(tokens);
    return true;
}


