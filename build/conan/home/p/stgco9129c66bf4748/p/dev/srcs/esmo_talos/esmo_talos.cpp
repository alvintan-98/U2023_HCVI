/*!
 * \addtogroup esmo_talosDriver esmo_talos 
 * \ingroup curiEquipModules
 *
 * \section curiesmo_talosDriver esmo_talos Module
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH>Communication Layer<TH>Mapping
 * <TR><TD>\ref curiNiGpibComms <TD>No
 * </TABLE><br>
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">atom Specific Settings
 * <TR><TH>Setting Token<th>Type</th><TH>Default Value<TH>Description
 * <tr><td>TMPM</td><td>string</td><td>""</td><td>Set to "amb" or "tmp".</td></tr>
 * <tr><td>TADJ 1</td><td>string</td><td></td><td>Temperature setting of the Handler(snnn.n).</td></tr>
 * <tr><td>ST!</td><td>long</td><td></td><td>Soak time setting of the Handler. Each value of 1 equals 6 seconds.</td></tr>
 * <tr><td>UpperTemperature</td><td>bool</td><td>TRUE</td><td>If true, you want the temperature to be greater than the set temperature. If false, you want the temperature to be lower than the set temperature.</td></tr>
 * <tr><td>BIN_TYPE</td><td>string</td><td>"HARD"</td><td>Hard bin is used if value is not "SOFT"</td></tr>
 * </TABLE>
 *
 * \sa \ref curiAllEquipSettings
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">Settings Retrieved from Robot
 * <TR><TH>Setting Token<th>Type</th><TH>Description
 * <tr><td>Robot ID</td><td>string</td><td>Robot ID of the handler.</td></tr>
 * </TABLE>
 *
 * \par Example Configuration File Entry
 *
 * \code
    <Equipment EquipmentName="Esmo Talos" Library="esmo_talos">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="10">
                <Settings>
                    <boolSetting token="CURI Logging" value="TRUE"/>
                </Settings>
            </GPIB_IF>
        </CommunicationsList>
        <Settings>
            <stringSetting token="TMPM" value="tmp"/>
            <stringSetting token="TADJ 1" value="123.1"/>
            <stringSetting token="ST!" value="1"/>
            <!--stringSetting token="BIN_TYPE" value="SOFT"/-->
            <boolSetting token="UpperTemperature" value="TRUE"/>
            <stringSetting token="Sites Supported" value="8"/>
            <boolSetting token="CURI Logging" value="TRUE"/>
        </Settings>
    </Equipment>
 * \endcode
 *
 */
// Copyright (c) 2009, LTX-Credence Corporation
// Copyright (c) 2001, Credence Systems Corporation, International Applications
// 
//  esmo_talos.cpp :
//  Supports the esmo talos protocol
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
    bool BinOut(const binInfoArray& binMap);
    bool setTemperature(void);
};

//////////////////////////////////////////////////////////////////////////
char *toBinSite(char *buffer, int32_t site);
//////////////////////////////////////////////////////////////////////////


CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& ctrl) 
{
    theHandler *handler = new theHandler(ctrl, "Esmo_Talos", "1.0");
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
    
    std::string reply("");
    if (ctrl().getS("BIN_TYPE", reply)) {
        if (_STRNICMP_("SOFT", reply.c_str()) == 0) m_BinTypeIsHardBin = false;
    }
    CURI_LONG l_nSites;
    if (!ctrl().getL("Sites Supported",l_nSites)) l_nSites = 8;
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
    static bool l_UseRemoteSet = false;
    if(ctrl().getB("Use Remote Start", l_UseRemoteSet)){
        if(l_UseRemoteSet){
            std::string errStr("Use Remote Start is not supported by this driver.\n");
            errStr += "Disable the setting by making it a comment or set it to false.";
            ctrl().sendCuriMessage("ERROR",errStr);
        }
    }
    ctrl().mapSubstrateType(m_substratetype);

    std::string l_reply("");
    if(ctrl().curiQuery("IDN?",l_reply)){
        ctrl().setS("Handler ID",l_reply);
    }
    _SLEEP_MSEC_(100);

    // set the Robot ID if available.
    std::string l_cmd("");
    if (ctrl().getS("RobotIDCommand", l_cmd)) {
        ctrl().curiQuery(l_cmd, l_reply);
        ctrl().setS("RobotID", l_reply);
        _SLEEP_MSEC_(100);
    }
    
    tokens.push_back("OUT:TRUE");
    m_logger->log(tokens);
    return true;
}

//////////////////////////////////////////////////////////////////////////
bool theHandler::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
{
    Tokens tokens;     
 
    setTemperature();

    std::string reply("");
    int idx = 0;
    int sut = 0;
    unsigned int mask = 0x01;
    std::string::iterator iter;
    
    if (!ctrl().curiQuery("SQB?", reply)) {
        tokens.push_back("SQB query failed");
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;
    }
    _SLEEP_MSEC_(100);
    if( reply.length() > 1 )
        return false;
  
    std::vector<uint32_t> l_allSites;

    if( (_STRNICMP_("0",reply.c_str()) == 0) || (_STRNICMP_("@",reply.c_str()) == 0) ){
        return false;
    }
    else
    {
        evt = START_DEVICE;
        if(_STRNICMP_("'",reply.c_str()) == 0) {
            if (!ctrl().curiQuery("SITES?", reply)) {
                tokens.push_back("SITES query failed");
                tokens.push_back("OUT:FALSE");
                m_logger->log(tokens);
                return false;
            }
            _SLEEP_MSEC_(100);
            if ( (reply.length() < 1) || (_STRNICMP_("@@",reply.c_str()) == 0 ) ) return false;
            for (iter = reply.begin(); iter != reply.end(); iter++) {
                for (idx = 0, mask = 0x01; idx < 4; idx++, mask <<= 1, sut++) {
                    if (*iter & mask) {
                        activeDuts[sut] = 1;
                        l_allSites.push_back(sut);
                    }
                } 
            }
        }
        else
        {    
            for (idx = 0; idx < 4; idx++, mask <<= 1, sut++){
                if( reply[0] & mask){
                    activeDuts[sut]=1;
                    l_allSites.push_back(sut);
                }
            }
        }
    }

    getBarcodeHelper().process2DID(l_allSites);

    const bool returnValue(evt == START_DEVICE);
    tokens.push_back(std::string("OUT:") + (returnValue ? "TRUE":"FALSE"));
    m_logger->log(tokens);
    return returnValue;
}

//////////////////////////////////////////////////////////////////////////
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
        CURI_LONG bin = (m_BinTypeIsHardBin ? binIter->second.hardBin : binIter->second.softBin);
        CURI_LONG sn = binIter->second.siteNumber;
#if (__GNUC__ >= 10)
        binBuffer = l_spacer;
        binBuffer += toBinSite(siteChar, sn);
        binBuffer += " BIN ";
        binBuffer += std::to_string(bin);
#else
        sprintf(binBuffer, "%s%s BIN %" _CURI_STRINGIFY_(_CURI_LONG_FS_), l_spacer, toBinSite(siteChar, sn), bin);
#endif
        binOut += binBuffer;
        l_spacer[0] = ' ';
    }
	
    bool bok = false;
    bok = ctrl().curiWrite(binOut);
    _SLEEP_MSEC_(100);
    std::string reply;
    if (!ctrl().curiQuery("TPS?", reply)) {
        tokens.push_back("TPS query failed");
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
    }
    _SLEEP_MSEC_(100); // Waiting 10ms as the SQB command has to be 10ms after the BinOut
    tokens.push_back("OUT:" + (bok)?"TRUE":"FALSE");
    m_logger->log(tokens);
    return bok;
}


bool theHandler::setTemperature()
{
    bool result = true;
    double setTemp = 0.0 , readTemp = 0.0;
    bool upperTempMode(false);
    static double setTempCahe(0.0);
    static bool upperTempModeCache(false);
    std::string l_reply, tempstr, l_cmd("");
    if (ctrl().getS("TMPM", l_reply)) {
        if(ctrl().getS("TADJ 1",l_reply)) {
            tempstr = l_reply;
            sscanf(l_reply.c_str(),"%lf",&setTemp);
        }
        if(ctrl().getS("UpperTemperature",l_reply)) {
            if (_STRNICMP_("TRUE", l_reply.c_str()) == 0) {
                upperTempMode = true;
            }
        }

        if ((setTempCahe == setTemp) && (upperTempModeCache == upperTempMode)) {
            return result;
        }
        else {
            setTempCahe = setTemp;
            upperTempModeCache = upperTempMode;
            l_cmd = std::string("TADJ 1,") + tempstr;
            ctrl().curiQuery(l_cmd,l_reply);
            _SLEEP_MSEC_(100);
            
            if(ctrl().getS("ST!",l_reply)) {
                l_cmd = std::string("ST!") + l_reply;
                ctrl().curiQuery(l_cmd,l_reply);
                _SLEEP_MSEC_(100);
            }
            
            if (upperTempMode == true) {
                readTemp = -200.0;
                while (readTemp < setTemp){
                    l_cmd = std::string("TMP?");
                    ctrl().curiQuery(l_cmd,l_reply);
                    sscanf(l_reply.c_str(),"%lf",&readTemp);
                    _SLEEP_MSEC_(100);
                }
            }
            else {
                readTemp = 200.0;
                while (readTemp > setTemp){
                    l_cmd = std::string("TMP?");
                    ctrl().curiQuery(l_cmd,l_reply);
                    sscanf(l_reply.c_str(),"%lf",&readTemp);
		    _SLEEP_MSEC_(100);
                }
            }
        } 
    } 
    return(result);
}


