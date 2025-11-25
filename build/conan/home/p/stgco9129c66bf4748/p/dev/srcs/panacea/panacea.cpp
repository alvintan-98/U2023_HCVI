/*!
 * \addtogroup panaceaDriver panacea
 * \ingroup curiEquipModules
 *
 * \section curipanaceaDriver panacea Module
 *
 * \par The panacea driver is only available on Unison Platform.
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH>Communication Layer<TH>Mapping
 * <TR><TD>\ref curiNiGpibComms <TD>No
 * </TABLE><br>
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">sqb_protocol Specific Settings
 * <TR><TH>Setting Token<th>Type</th><TH>Default Value<TH colspan="2">Description
 * <tr><td>Sites Supported</td><td>long</td><td>32</td><td>Default sites supported.</td></tr>
 * </TABLE>
 *
 * \sa \ref curiAllEquipSettings
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">Settings Retrieved from Robot
 * <TR><TH>Setting Token<th>Type</th><TH>Description
 * <tr><td>Handler ID</td><td>string</td><td>Handler ID</td></tr>
 * </TABLE>
 *
 * \par Example Configuration File Entry
 *
 * \code
    <Equipment EquipmentName="Panacea" Library="panacea">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="1"/>
            <Settings>
                <!--boolSetting token="CURI Logging" value="TRUE" /-->
            </Settings>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin>0</ErrorHardBin>
            <ErrorSoftBin>9999</ErrorSoftBin>
            <!--stringSetting token="RobotIDCommand" value="*IDN?"/-->
            <stringSetting token="Min Hard Bin" value="1"/>
            <stringSetting token="Max Hard Bin" value="128"/>
            <boolSetting token="Sites Supported" value="32"/>
        </Settings>
    </Equipment>
 * \endcode
 *
 */

// platform must be first curi include for VS compilation
#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>

//////////////////////////////////////////////////////////////////////////

#include <cmos_PrecisionTimer.h>
#include "curi_logging.h"
#include <cmos_curi_barcode.h>

using namespace curi;

#include <stdarg.h>
#include <iostream>
#include <sstream>
#include <string>
#include <sys/stat.h>

#ifndef CURI_PLATFORM_USE_WINDOWS_H
#include <unistd.h>
#endif

using namespace std;

//////////////////////////////////////////////////////////////////////////

#define SRQ_VALID  0x40


//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

class theHandler : public curi::plugins::equipment {
private:
    bool m_BinTypeIsHardBin;
    Logger *m_logger;
    std::map<int,int> m_ActiveSites;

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
    theHandler *handler = new theHandler(cCtrl, "Panacea Handler", "1.0");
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
    m_BinTypeIsHardBin(true),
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
// supports. If the configuration file does not set teh "Sites Supported"
// setting, the default to single site mode.
//

bool theHandler::InitEquipment(void)
{
    Tokens tokens;
    CURI_LONG l_nSites = 1;
    std::string l_reply;

    setErrorBins(9999,8);//swBin hwBin

    // Get the number of sites from the configuration file as there
    // is no way to read it back from the handler.
    if (!ctrl().getL("Sites Supported", l_nSites)) l_nSites = 4;
    ctrl().sitesSupported(l_nSites);

    if (ctrl().getS("BIN_TYPE", l_reply)) {
        if (_STRNICMP_("SOFT", l_reply.c_str()) == 0) m_BinTypeIsHardBin = false;
    }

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
    CURI_LONG l_nSites = 1;

    static bool l_UseRemoteSet = false;
    if(ctrl().getB("Use Remote Start", l_UseRemoteSet)){
        if(l_UseRemoteSet){
            std::string errStr("Use Remote Start is not supported by this driver.\n");
            errStr += "Disable the setting by making it a comment or set it to false.";
            ctrl().sendCuriMessage("ERROR",errStr);
        }
    }

    ctrl().mapSubstrateType(SUBSTRATETYPE_TRAY);

    if (!ctrl().clearAllComms()){
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;
    }


    std::string l_reply("");
    bool ok = ctrl().curiQuery("*IDN?", l_reply);
 
    if (ok) ctrl().setS("Handler ID", l_reply); // No check on ok for this one.
 
    ok = ctrl().curiQuery("nts?", l_reply);

    if (ok) {
        sscanf(l_reply.c_str(), "%" _CURI_STRINGIFY_(_CURI_LONG_FS_) , &l_nSites);
        ctrl().sitesSupported(l_nSites);
    }

    // set the Robot ID if available.
    l_reply = "";
    std::string l_cmd("");
    if (ctrl().getS("RobotIDCommand", l_cmd)) {
        ctrl().curiQuery(l_cmd, l_reply);
        ctrl().setS("RobotID", l_reply);
        tokens.push_back("OUT:" + l_reply + ":" + l_cmd);
        m_logger->log(tokens);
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
    bool l_haveSite = false;
    std::string l_reply("");

    if (!ctrl().directCommand("SERIAL_POLL", l_spoll)) {
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;
    }

    if ((l_spoll & SRQ_VALID) != SRQ_VALID){
        ctrl().curiQuery("status?", l_reply);
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;
    }

    if (!ctrl().curiQuery("tpr?", l_reply)) {
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;
    }
    int idx = 0;
    int nSites = ctrl().sitesSupported();
    uint32_t mask       = 0x01;
    CURI_ULONG nSiteMask  = 0x00;
    std::vector<uint32_t> l_allSites;

    sscanf(l_reply.c_str(), "%" _CURI_STRINGIFY_(_CURI_ULONG_FS_) , &nSiteMask);
    for (idx = 0, mask = 0x01; idx < nSites; idx++, mask <<= 1) {
        if (nSiteMask & mask) {
            activeDuts[idx] = 1;
            l_allSites.push_back(idx);
            l_haveSite = true;
        }
    }
    m_ActiveSites = activeDuts;

    if (l_haveSite){
        getBarcodeHelper().process2DID(l_allSites);
        evt = START_DEVICE;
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

    int nSites = ctrl().sitesSupported();
    CURI_LONG bin;

    binOut = "trs ";
    char temp[25];
    binIter = binMap.begin();
    for (int32_t idx = 0 ; idx < nSites ; idx++) {
        temp[0]='\0';
        bin = (m_BinTypeIsHardBin ? binIter->second.hardBin : binIter->second.softBin);
        sprintf(temp, "%" _CURI_STRINGIFY_(_CURI_LONG_FS_), bin);
        if (m_ActiveSites[idx] == 1) {
            binOut += temp;
            binIter++;
        }
        if ( idx < (nSites - 1) )binOut += ",";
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
