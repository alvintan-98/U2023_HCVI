/*!
 * \addtogroup atomDriver atom
 * \ingroup curiEquipModules
 *
 * \section curiatomDriver atom Module
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH>Communication Layer<TH>Mapping
 * <TR><TD>\ref curiNiGpibComms <TD>No
 * </TABLE><br>
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">atom Specific Settings
 * <TR><TH>Setting Token<th>Type</th><TH>Default Value<TH>Description
 * <tr><td>EnableErrorCheck</td>              <td>bool</td><td>FALSE</td><td>If true, ERROR? command is sent to query handler's error status.</td></tr>
 * <tr><td>NumErrorRetries</td>               <td>long</td><td>2</td><td>Number of times to resend ERROR? query until "No Error" message.</td></tr>
 * <tr><td>BIN_TYPE</td>                      <td>string</td><td>"HARD"</td><td>Hard bin is used if value is not "SOFT"</td></tr>
 * </TABLE>
 *
 * \sa \ref curiAllEquipSettings
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">Settings Retrieved from Robot
 * <TR><TH>Setting Token<th>Type</th><TH>Description
 * <tr><td>Firmware Version</td><td>string</td><td>String to store firmware version retrieved from the handler.</td></tr>
 * </TABLE>
 *
 * \par Example Configuration File Entry
 *
 * \code
    <Equipment EquipmentName="Atom" Library="atom">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="10">
                <Settings>
                    <boolSetting token="CURI Logging" value="TRUE"/>
                </Settings>
            </GPIB_IF>
        </CommunicationsList>
        <Settings>
            <!--boolSetting token="EnableErrorCheck" value="TRUE"/>
            <stringSetting token="NumErrorRetries" value="2"/>
            <stringSetting token="BIN_TYPE" value="SOFT"/>
            <boolSetting token="CURI Logging" value="TRUE"/-->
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

#include "curi_logging.h"
#include <cmos_curi_barcode.h>
using namespace curi;

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

class theHandler : public curi::plugins::equipment {
private:
    bool m_BinTypeIsHardBin;
    bool m_errorCheck;
    int32_t m_errorRetries;
    cmos_PrecisionTimer m_rftDelayTimer;
    int32_t m_delayForNewRFT_ms;
    bool m_firstDevice;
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
    m_errorCheck(false),
    m_errorRetries(0),
    m_delayForNewRFT_ms(5000),
    m_firstDevice(true),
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
    
    if (!ctrl().getB("EnableErrorCheck", m_errorCheck)) m_errorCheck = false;
    CURI_LONG tempErrorRetries;
    if (!ctrl().getL("NumErrorRetries", tempErrorRetries)) m_errorRetries = 2;
    else m_errorRetries = tempErrorRetries;

    std::string reply("");
    if (ctrl().getS("BIN_TYPE", reply)) {
        if (_STRNICMP_("SOFT", reply.c_str()) == 0) m_BinTypeIsHardBin = false;
    }
    CURI_LONG l_nSites;
    if (!ctrl().getL("Sites Supported",l_nSites)) l_nSites = 1;
    ctrl().sitesSupported(l_nSites);

    tokens.push_back("OUT:TRUE");
    m_logger->log(tokens);
    return true;
}
//////////////////////////////////////////////////////////////////////////

bool theHandler::StartAutoTest(void)
{
    Tokens tokens;
    // This is called each time the start button on front panel is pressed.

    /*static bool l_UseRemoteSet = false;
    if(ctrl().getB("Use Remote Start", l_UseRemoteSet)){
        if(l_UseRemoteSet){
            std::string errStr("Use Remote Start is not supported by this driver.\n");
            errStr += "Disable the setting by making it a comment or set it to false.";
            ctrl().sendCuriMessage("ERROR",errStr);
        }
    }*/
    ctrl().mapSubstrateType(m_substratetype);

    std::string l_reply("");
    if(ctrl().curiQuery("*IDN?",l_reply)){
        ctrl().setS("Handler ID",l_reply);
    }

    // set the Robot ID if available.
    std::string l_cmd("");
    if (ctrl().getS("RobotIDCommand", l_cmd)) {
        ctrl().curiQuery(l_cmd, l_reply);
        ctrl().setS("RobotID", l_reply);
    }

    tokens.push_back("OUT:TRUE");
    m_logger->log(tokens);
    return true;
}

//////////////////////////////////////////////////////////////////////////
bool theHandler::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
{
    Tokens tokens;

    std::string reply("");
    bool curiQueryReturn = true;
    
    //As per handler support recommendation: 5 seconds has to expire between the two RFT? commands
    // make sure that the time 5 seconds has gone by. sleep for 200ms until 5 sec has expired
    // Get the sites to test.
    
    if (!m_firstDevice) {
        m_rftDelayTimer.mark();
	const _TIMEVAL_& tv = m_rftDelayTimer.getRunTime();    
	int32_t val = (tv.tv_usec / 1000); // Go to milliseconds
	val += (tv.tv_sec * 1000); // Add in any extra time.	
        while (val <= m_delayForNewRFT_ms) {	  
            _SLEEP_MSEC_(200); 
	    m_rftDelayTimer.mark();  
	    const _TIMEVAL_& tv2 = m_rftDelayTimer.getRunTime();
	    val = (tv2.tv_usec / 1000); // Go to milliseconds
	    val += (tv2.tv_sec * 1000); // Add in any extra time  
	    //std::cout << "val: " << val << std::endl;
        }
    }
    
    if (!ctrl().curiQuery("RFT?", reply)) {
        tokens.push_back("RFT query failed");
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        curiQueryReturn = false;
    }
    
    if(m_errorCheck){
       std::string errReply("");
       bool noError=false;
       int count=0;
       while( (count < m_errorRetries) && (!noError) ){
           if(!ctrl().curiQuery("ERROR?",errReply)){
               tokens.push_back("ERROR? query failed");
               tokens.push_back("OUT:FALSE");
               m_logger->log(tokens);
               return false;
           }
           if(_STRNICMP_("NO ERROR",errReply.c_str())==0) noError=true;
           if(!noError){
               if (!ctrl().curiQuery("RFT?", reply)) {
                   tokens.push_back("RFT query failed");
                   tokens.push_back("OUT:FALSE");
                   m_logger->log(tokens);
                   return false;
               }
           }
           ++count;
       }
       if(!noError) return false;
    }    
    if(curiQueryReturn==false){
       return false;
    }

    std::vector<uint32_t> l_allSites;

    if(_STRNICMP_("0",reply.c_str()) == 0 ){
        activeDuts[0]=1;
        l_allSites.push_back(0);
        evt = START_DEVICE;
        // Restart the timer
        m_rftDelayTimer.reStart();
        m_firstDevice = false;
    }

    getBarcodeHelper().process2DID(l_allSites);

    const bool returnValue(evt == START_DEVICE);
    tokens.push_back(std::string("OUT:") + (returnValue ? "TRUE":"FALSE"));
    m_logger->log(tokens);
    return returnValue;
}

//////////////////////////////////////////////////////////////////////////

bool theHandler::BinOut(const binInfoArray& binMap)
{
    Tokens tokens;
    std::string l_binning("BIN");
    char buff[256];
    binInfoArray::const_iterator binIter;

    for (binIter = binMap.begin(); binIter != binMap.end(); binIter++) {
        int32_t bin = (m_BinTypeIsHardBin ? binIter->second.hardBin : binIter->second.softBin);
        sprintf(buff,"%d",bin);
        l_binning += std::string(buff);
    }

    if(!ctrl().curiWrite(l_binning)){
        tokens.push_back("Bin write failed");
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;
    }
 	_SLEEP_MSEC_(5000);

    if(m_errorCheck){
       std::string errReply("");
       bool noError=false;
       int count=0;
       while( (count < m_errorRetries) && (!noError) ){
           if(!ctrl().curiQuery("ERROR?",errReply)){
               tokens.push_back("ERROR? query failed");
               tokens.push_back("OUT:FALSE");
               m_logger->log(tokens);
               return false;
           }
           if(_STRNICMP_("NO ERROR",errReply.c_str())==0) noError=true;
           if(!noError){
               if (!ctrl().curiWrite(l_binning)) {
                   tokens.push_back("Bin write failed");
                   tokens.push_back("OUT:FALSE");
                   m_logger->log(tokens);
                   return false;
               }
           }
           ++count;
       }
    }    

    tokens.push_back("OUT:TRUE");
    m_logger->log(tokens);
    return true;   
}

