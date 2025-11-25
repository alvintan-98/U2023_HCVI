/*!
 * \addtogroup daymarcDriver daymarc
 * \ingroup curiEquipModules
 *
 * \section curidaymarcDriver daymarc Module
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH>Communication Layer<TH>Mapping
 * <TR><TD>\ref curiNiGpibComms <TD>No
 * </TABLE><br>
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">daymarc Specific Settings
 * <TR><TH>Setting Token<th>Type</th><TH>Default Value<TH>Description
 * <tr><td>AEM</td>                           <td>string</td><td>10,11,12,13,14,15,16,17,18,19,1,2,3,4,20,21</td><td>Handler Test Site Map.</td></tr>
 * <tr><td>AEC</td>                           <td>string</td><td>1,2,3,4</td><td>Handler Enabled Sites.</td></tr>
 * <tr><td>AED</td>                           <td>string</td><td>1,2,3,4,5,6,7,8</td><td>Handler Disabled Sites.</td></tr>
 * <tr><td>AET1</td>                          <td>string</td><td>1,1,1</td><td>Temperature set for Mode 1.</td></tr>
 * <tr><td>AET2</td>                          <td>string</td><td>1,1,1</td><td>Temperature set for Mode 2.</td></tr>
 * <tr><td>AEA1</td>                          <td>string</td><td>-40,03.0,03.0,01.7,0.3</td><td>Temperature Parameter Set 1.</td></tr>
 * <tr><td>AEA2</td>                          <td>string</td><td>-40,03.0,03.0,01.7,0.3</td><td>Temperature Parameter Set 2.</td></tr>
 * <tr><td>BIN_TYPE</td>                      <td>string</td><td>"HARD"</td><td>Hard bin is used if value is not "SOFT"</td></tr>
 * <tr><td>Sites Supported</td>               <td>long</td><td>32</td><td>Default maximum sites supported</td></tr>
 * </TABLE>
 *
 * \sa \ref curiAllEquipSettings
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">Settings Retrieved from Robot
 * <TR><TH>Setting Token<th>Type</th><TH>Description
 * <tr><td>Temperature Status</td><td>string</td><td>String to store temperature status retrieved from the handler.</td></tr>
 * </TABLE>
 *
 * \par Example Configuration File Entry
 *
 * \code
    <Equipment EquipmentName="DayMarc" Library="daymarc">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="10" Termination="\r\n">
                <Settings>
                    <boolSetting token="CURI Logging" value="TRUE"/>
                </Settings>
            </GPIB_IF>
        </CommunicationsList>
        <Settings>
            <stringSetting token="AEM" value="10,11,12,13,14,15,16,17,18,19,1,2,3,4,20,21"/>
            <stringSetting token="AED" value="1,2,3,4,5,6,7,8"/>
            <stringSetting token="AEC" value="1,2,3,4"/>
            <stringSetting token="AET1" value="1,1,1"/>
            <stringSetting token="AET2" value="1,1,1"/>
            <stringSetting token="AEA1" value="-40,03.0,03.0,01.7,0.3"/>
            <stringSetting token="AEA2" value="-40,03.0,03.0,01.7,0.3"/>
            <stringSetting token="Sites Supported" value="32"/>
            <!--stringSetting token="BIN_TYPE" value="SOFT"/-->
            <boolSetting token="CURI Logging" value="TRUE"/>
        </Settings>
    </Equipment>
 * \endcode
 *
 */
// Copyright (c) 2009, LTX-Credence Corporation
// Copyright (c) 2001, Credence Systems Corporation, International Applications
// 
//  daymarc.cpp :
//  Supports the daymarc protocol
//

#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>
#include <cmos_PrecisionTimer.h>
#include <iostream>     // std::stringstream
#include <sstream>      // std::stringstream
#include <map>

#include "curi_logging.h"
#include <cmos_curi_barcode.h>
using namespace curi;

#define SRQ_VALID       0x40
#define SRQ_SITE_READY  0x41
#define SRQ_NOT_READY   0x42
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

class theHandler : public curi::plugins::equipment {
private:
    bool m_BinTypeIsHardBin;
    std::string m_siteMap;
    std::string m_disabledSites;
    std::string m_enabledSites;
    std::string m_tempMode1;
    std::string m_tempMode2;
    std::string m_tempParam1;
    std::string m_tempParam2;

    SUBSTRATE_TYPE m_substratetype;
    Logger *m_logger;


public:
    theHandler(curi::plugins::equipment_controller& cCtrl,
               const std::string& name,
               const std::string& rev);

    ~theHandler() {
        if ( m_logger != NULL)
            delete m_logger;
    }
    
    bool InitEquipment(void);
    bool StartAutoTest(void);
    bool GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt);
    bool BinOut(const binInfoArray& binMap);};

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& ctrl) 
{
	theHandler *handler = new theHandler(ctrl, "DayMarc", "1.0");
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
    m_BinTypeIsHardBin(true),
    m_siteMap(""),
    m_disabledSites(""),
    m_enabledSites(""),
    m_tempMode1(""),
    m_tempMode2(""),
    m_tempParam1(""),
    m_tempParam2(""),
    m_substratetype(SUBSTRATETYPE_TRAY),
    m_logger(createLogger(cCtrl))
{
    driverID(name);
    driverRevision(rev);

}


//////////////////////////////////////////////////////////////////////////

bool theHandler::InitEquipment(void)
{
    Tokens tokens;
    CURI_LONG l_nSites = 4;

    if (!ctrl().getS("AEM", m_siteMap)) m_siteMap = "10,11,12,13,14,15,16,17,18,19,1,2,3,4,20,21";

    if (!ctrl().getS("AED", m_disabledSites)) m_disabledSites = "1,2,3,4,5,6,7,8";

    if (!ctrl().getS("AEC", m_enabledSites)) m_enabledSites = "1,2,3,4";

    if (!ctrl().getS("AET1", m_tempMode1)) m_tempMode1 ="1,1,1";

    if (!ctrl().getS("AET2", m_tempMode2)) m_tempMode2 ="1,1,1";

    if (!ctrl().getS("AEA1", m_tempParam1)) m_tempParam1 ="-40,03.0,03.0,01.7,0.3";

    if (!ctrl().getS("AEA2", m_tempParam2)) m_tempParam2 ="-40,03.0,03.0,01.7,0.3";

    std::string reply("");
    if (ctrl().getS("BIN_TYPE", reply)) {
        if (_STRNICMP_("SOFT", reply.c_str()) == 0) m_BinTypeIsHardBin = false;
    }

    if (!ctrl().getL("Sites Supported",l_nSites)) l_nSites = 32;
    ctrl().sitesSupported(l_nSites);

    tokens.push_back("OUT:TRUE");
    m_logger->log(tokens);
    return true;
}
//////////////////////////////////////////////////////////////////////////

bool theHandler::StartAutoTest(void)
{
    Tokens tokens;
    uint32_t l_siteCount = 0;
    // This is called each time the start button on front panel is pressed.

    std::string l_reply("");
    std::string l_cmd("");
    std::string l_robotID("");

    static bool l_UseRemoteSet = false;
    if(ctrl().getB("Use Remote Start", l_UseRemoteSet)){
        if(l_UseRemoteSet){
            std::string errStr("Use Remote Start is not supported by this driver.\n");
            errStr += "Disable the setting by making it a comment or set it to false.";
            ctrl().sendCuriMessage("ERROR",errStr);
        }
    }
    ctrl().mapSubstrateType(m_substratetype);

    ctrl().curiWrite("AEQ");

    size_t pos(0),last(0);
    if(ctrl().curiQuery("CD",l_reply)){
        pos = l_reply.find_first_of(";",last);
        sscanf(l_reply.substr(pos+2,2).c_str(),"%d",&l_siteCount);
        pos = l_reply.find("ID:",last);
        l_robotID = l_reply.substr(pos+3,(l_reply.length()-(pos+2)));

        if(l_siteCount > 0)
            ctrl().sitesSupported(l_siteCount);
        ctrl().setS("RobotID", l_robotID);
    }

    // set the Robot ID if available.
    if (ctrl().getS("RobotIDCommand", l_cmd)) {
        ctrl().curiQuery(l_cmd, l_reply);
        ctrl().setS("RobotID", l_reply);
    }
 
    l_cmd = std::string("AEM") + m_siteMap;
    ctrl().curiWrite(l_cmd);

    l_cmd = "";
    l_reply = m_disabledSites;
    l_reply += ",";
    pos = 0;
    last = 0;

    while(( pos = l_reply.find(",",last)) != std::string::npos ){
        l_cmd = std::string("AED")+l_reply.substr(last,(pos-last));
        ctrl().curiWrite(l_cmd);
        _SLEEP_MSEC_(100);
        last = pos + 1;
    }

    l_reply = m_enabledSites + ",";
    pos = 0;
    last = 0;
    while(( pos = l_reply.find(",",last)) != std::string::npos ){
        l_cmd = std::string("AEC")+l_reply.substr(last,(pos-last));
        ctrl().curiWrite(l_cmd);
        _SLEEP_MSEC_(100);
        last = pos + 1;
    }

    l_cmd = std::string("AET1") + m_tempMode1;
    ctrl().curiWrite(l_cmd);

    l_cmd = std::string("AET2") + m_tempMode2;
    ctrl().curiWrite(l_cmd);

    l_cmd = std::string("AEA1") + m_tempParam1;
    ctrl().curiWrite(l_cmd);

    l_cmd = std::string("AEA2") + m_tempParam2;
    ctrl().curiWrite(l_cmd);

    if( ctrl().curiQuery("CZT",l_reply) ){
        ctrl().setS("Temperature Status",l_reply);
    }

    tokens.push_back("OUT:TRUE");
    m_logger->log(tokens);
    return true;
}

//////////////////////////////////////////////////////////////////////////
bool theHandler::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
{
    Tokens tokens;
    CURI_LONG l_spoll = 0;

    if (!ctrl().directCommand("SERIAL_POLL", l_spoll)) {
        tokens.push_back("Serial poll failed");
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;
    }

    if ( (l_spoll & SRQ_VALID) != SRQ_VALID)
    {
        tokens.push_back("Invalid SRQ");
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);	
        return false;
    }

    std::string reply("");
    // Inhibit is set, check error and return 
    if(	( l_spoll & SRQ_NOT_READY ) == SRQ_NOT_READY ) {
        if (!ctrl().curiQuery("CA", reply)) {
            tokens.push_back("CA query failed");
            tokens.push_back("OUT:FALSE");
            m_logger->log(tokens);
            return false;
        }
        return false;
    }
    // Get the sites to test.
    if(	l_spoll == SRQ_SITE_READY ) {
        if (!ctrl().curiQuery("CE", reply)) {
            tokens.push_back("CE query failed");
            tokens.push_back("OUT:FALSE");
            m_logger->log(tokens);
            return false;
        }
        reply+=",";
        size_t pos(0), last(0);
        int32_t l_curSite;
        std::vector<uint32_t> l_allSites;
        while( (pos = reply.find(",",last)) != std::string::npos){
            sscanf( reply.substr(last,(pos-last)).c_str(),"%d",&l_curSite);
            activeDuts[l_curSite-1]=1;
            evt = START_DEVICE;
            last = pos + 1;
            l_allSites.push_back(l_curSite-1);
        }
        getBarcodeHelper().process2DID(l_allSites);
    }
    const bool returnValue(evt == START_DEVICE);
    tokens.push_back(std::string("OUT:") + (returnValue ? "TRUE":"FALSE"));
    m_logger->log(tokens);
    return returnValue;
}

//////////////////////////////////////////////////////////////////////////

bool theHandler::BinOut(const binInfoArray& binMap)
{
    Tokens tokens;
    std::string l_binning("BA");
    char buff[256];

    binInfoArray::const_iterator binIter;

    bool first = true;
    for (binIter = binMap.begin(); binIter != binMap.end(); binIter++) {
        int32_t bin = (m_BinTypeIsHardBin ? binIter->second.hardBin : binIter->second.softBin);
        int32_t sn = binIter->second.siteNumber;
        if(!first) l_binning +=";"; 
        sprintf(buff,"%d,0,%d",sn+1,bin);
        l_binning += std::string(buff);
        first=false;
    }

    if(!ctrl().curiWrite(l_binning)){
        tokens.push_back("Bin write failed");
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;
    }

    tokens.push_back("OUT:TRUE");
    m_logger->log(tokens);
    return true;   
}

