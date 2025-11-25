/*!
 * \addtogroup mct_tapestryDriver mct_tapestry
 * \ingroup curiEquipModules
 *
 * \section curimct_tapestryDriver mct_tapestry Module
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH>Communication Layer<TH>Mapping
 * <TR><TD>\ref curiTCPIPComms and \ref curiNiGpibComms <TD>Yes
 * </TABLE><br>
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">mct_tapestry Specific Settings
 * <TR><TH>Setting Token<th>Type</th><TH>Default Value<TH>Description
 * <tr> <td>Sites Supported</td>                <td>long</td><td>48</td><td>Max number of supported sites</td></tr>
 * <tr> <td>Use IBCLR in Handshake</td>         <td>bool</td><td>FALSE</td><td>If true, "IBCLR" is sent without reading the bus.</td></tr>
 * <tr> <td>ShowDebugInfo</td>                  <td>bool</td><td>FALSE</td><td>Strip ID & binning will be output to the screen</td></tr>
 * <tr> <td>Query Sites Supported</td>          <td>string</td><td>""</td><td>Use this command to query how many sites are supported.</td></tr>
 * <tr> <td>Strip ID</td>                       <td>string</td><td>""</td><td> "panel_id device_id of SOT signal ..." ("Set StartTest panel_id device_id, device_id..."). device_id is an alpha for column and a numeric for row, The token will be used by Test Program as coordinates.</td></tr>
 * <tr> <td>Panel ID</td>                       <td>string</td><td>""</td><td> the panel_id of SOT signal ("Set StartTest panel_id device_id, device_id..."), the token will be used by Test Program.</td></tr>
 * <tr> <td>Bin With QA Data</td>               <td>bool</td><td>FALSE</td><td>TRUE|FALSE One or two bins can be sent per site.</td></tr>
 * <tr> <td>Bin FT</td>                         <td>bool</td><td>TRUE</td><td>TRUE|FALSE</td></tr>
 * <tr> <td>Bin QA</td>                         <td>bool</td><td>TRUE</td><td>TRUE|FALSE</td></tr>
 * <tr> <td>Bin QA Offset</td>                  <td>long</td><td>999</td><td>If the bin is greater than this value, mark as QA bin</td></tr>
 * <tr> <td>Check QC Site Status</td>           <td>string</td><td>""</td><td>If set, test program can set this variable per site to indicate the QA binning</td></tr>
 * <tr> <td>FT Bin when QA</td>                 <td>long</td><td>-l</td><td>If QA, send this bin number as the FT bin</td></tr>
 * <tr> <td>External Temperature Validation</td><td>bool</td><td>FALSE</td><td>If set true, a routine outside of the driver must validate the settings. The driver will not send a test start to the system until the settings are validated.</td></tr>
 * <tr> <td>External Panel ID Validation</td>   <td>bool</td><td>FALSE</td><td>If set true, a routine outside of the driver must validate the settings. The driver will not send a test start to the system until the settings are validated.</td></tr>
 * <tr> <td>MAP_ORIGIN</td><td>string</td>      <td>"ORIGIN_TOP_LEFT"</td><td>Set to "ORIGIN_TOP_LEFT" (default), "ORIGIN_TOP_RIGHT", "ORIGIN_BOTTOM_LEFT", or "ORIGIN_BOTTOM_RIGHT".</td></tr>
 * <tr> <td>STRIP_SIZE</td>                     <td>string</td><td>""</td><td>Define the size of the strip as the largest Tapestry position string, eg J5 means 10 columns, 5 rows.</td></tr>
 * <tr> <td>Map StartStrip to WaferStart</td>   <td>bool</td><td>FALSE</td><td>If set true, a WaferStart and WaferEnd will be generated for every strip.</td></tr>
 * </TABLE>
 *
 * \sa \ref curiAllEquipSettings
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">Settings Retrieved from Robot
 * <TR><TH>Setting Token<th>Type</th><TH>Description
 * <tr><td>Panel ID</td><td>string</td><td>Panel ID</td></tr>
 * </TABLE>
 *
 * \par Example Configuration File Entry
 *
 * \code
    <Equipment EquipmentName="MCT Tapestry FT" Library="mct_tapestry" MappingEquipment="TRUE">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="10">
                <Settings>
                    <stringSetting token="IbcUnAddr" value="1"/>
                </Settings>
            </GPIB_IF>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin>0</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <stringSetting token="Min Hard Bin" value="1"/>
            <stringSetting token="Max Hard Bin" value="15"/>
            <boolSetting token="Equipment Sets Lot ID" value="TRUE"/>
            <stringSetting token="Sites Supported" value="256"/>
            <boolSetting token="Bin FT" value="TRUE"/>
            <boolSetting token="Bin QA" value="FALSE"/>
            <boolSetting token="Bin With QA Data" value="TRUE"/>
            <boolSetting token="Equipment Sets Map ID" value="TRUE"/>
            <boolSetting token="Map StartStrip to WaferStart" value="TRUE"/>
        </Settings>
    </Equipment>

    <Equipment EquipmentName="MCT Tapestry QA" Library="mct_tapestry" MappingEquipment="TRUE">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="10">
                <Settings>
                    <stringSetting token="IbcUnAddr" value="1"/>
                </Settings>
            </GPIB_IF>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin>0</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <stringSetting token="Min Hard Bin" value="1"/>
            <stringSetting token="Max Hard Bin" value="15"/>
            <boolSetting token="Equipment Sets Lot ID" value="TRUE"/>
            <stringSetting token="Sites Supported" value="256"/>
            <boolSetting token="Bin FT" value="FALSE"/>
            <boolSetting token="Bin QA" value="TRUE"/>
            <boolSetting token="Bin With QA Data" value="TRUE"/>
            <boolSetting token="Equipment Sets Map ID" value="TRUE"/>
            <boolSetting token="Map StartStrip to WaferStart" value="TRUE"/>
        </Settings>
    </Equipment>

    <Equipment EquipmentName="MCT Tapestry FT and QA" Library="mct_tapestry" MappingEquipment="TRUE">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="10">
                <Settings>
                    <stringSetting token="IbcUnAddr" value="1"/>
                </Settings>
            </GPIB_IF>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin>0</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <stringSetting token="Min Hard Bin" value="1"/>
            <stringSetting token="Max Hard Bin" value="15"/>
            <boolSetting token="Equipment Sets Lot ID" value="TRUE"/>
            <stringSetting token="Sites Supported" value="256"/>
            <boolSetting token="Bin FT" value="TRUE"/>
            <boolSetting token="Bin QA" value="TRUE"/>
            <boolSetting token="Bin With QA Data" value="TRUE"/>
            <stringSetting token="Check QC Site Status" value="QCExecutedPerSite"/>
            <stringSetting token="FT Bin when QA" value="2"/>
            <boolSetting token="Equipment Sets Map ID" value="TRUE"/>
            <boolSetting token="Map StartStrip to WaferStart" value="TRUE"/>
        </Settings>
    </Equipment>

    <Equipment EquipmentName="MCT IP Tapestry" Library="mct_tapestry" MappingEquipment="TRUE">
        <CommunicationsList>
            <TCPIP_IF TARGET_FQN="localhost" Port="12345" Termination="\r\n"/>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin>0</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <stringSetting token="Min Hard Bin" value="1"/>
            <stringSetting token="Max Hard Bin" value="15"/>
            <boolSetting token="Equipment Sets Lot ID" value="TRUE"/>
            <stringSetting token="Sites Supported" value="256"/>
            <boolSetting token="Bin With QA Data" value="TRUE"/>
            <boolSetting token="Equipment Sets Map ID" value="TRUE"/>
            <boolSetting token="Map StartStrip to WaferStart" value="TRUE"/>
        </Settings>
    </Equipment>
    
    <Equipment EquipmentName="MCTTapestry GPIB" Library="mct_tapestry" MappingEquipment="TRUE">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="1">
                <Settings>
                    <stringSetting token="IbcUnAddr" value="1"/>
                </Settings>
            </GPIB_IF>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin>0</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <stringSetting token="Min Hard Bin" value="1"/>
            <stringSetting token="Max Hard Bin" value="15"/>
            <boolSetting token="Equipment Sets Lot ID" value="TRUE"/>
            <stringSetting token="Sites Supported" value="32"/>
            <boolSetting token="Bin FT" value="TRUE"/>
            <boolSetting token="Bin QA" value="TRUE"/>
            <boolSetting token="Bin With QA Data" value="TRUE"/>
            <stringSetting token="Check QC Site Status" value="QCExecutedPerSite"/>
            <stringSetting token="FT Bin when QA" value="2"/>
            <boolSetting token="Equipment Sets Map ID" value="TRUE"/>
            <boolSetting token="Map StartStrip to WaferStart" value="TRUE"/>
        </Settings>
    </Equipment>
 * \endcode
 *
 */

// #define SHOW_DEBUG_BINNING

#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>
#include <sstream>
#include <iostream>
#include <iterator>
#include <algorithm>//std::transform
//#include <functional>
#include <ctype.h> //isAlpha is digit
#include <cmos_PrecisionTimer.h>
#include <cmos_curi_barcode.h>
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

#define SRQ_VALID  0x40
#define DEFAULT_SITES_SUPPORTED 48
#define SANE_MAX_SITES 10000
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

#ifndef WINDOWS_CURI
#define LOG_TO_FILE
#ifdef LOG_TO_FILE
#include <fstream>
#define DEBUG_MSG(NR,MSG) \
if ( m_showDebugInfo )\
{\
    std::ostringstream logString;\
    logString << "[" << (NR) << "] " << __FUNCTION__ << ">\t  ";\
    do\
    {\
        logString << MSG;\
    } while( false );\
    logString << std::endl;\
    std::cout << logString.str();\
    char FileName[1024];\
    sprintf(FileName, "%s/mct_tapestry.log", getenv("HOME"));\
    std::ofstream logFile ( FileName, std::ios::app );\
    logFile << logString.str();\
    logFile.close();\
}
#else
#define DEBUG_MSG(NR,MSG)
#endif // LOG_TO_FILE
#else
#define DEBUG_MSG(NR,MSG)
#endif // WINDOWS_CURI

class theHandler : public curi::plugins::equipment {
private:
    std::string m_lotID;
    int32_t m_lotNumber;
    int32_t m_stripNumber;
    std::vector <std::string> m_sitesToBin;
    std::string m_panelID;
    std::string m_equipmentName;
    std::string m_equipmentRev;
    bool m_and_QA_Data;
    int32_t m_QA_offset;
    bool m_ibclr_handshake;
    bool m_showDebugInfo;
    bool m_binFT;
    bool m_binQA;
    std::string m_checkPerSiteQC;
    int32_t m_FTonQA;
    int32_t m_RowNum;
    int32_t m_ColNum;
    bool x_flip;
    bool y_flip;
    std::string m_stripID;
    bool m_startStrip;
    SUBSTRATE_TYPE m_substratetype;

public:
    theHandler(curi::plugins::equipment_controller& cCtrl,
               const std::string& name,
               const std::string& rev);

    bool InitEquipment(void);
    bool ShutdownEquipment(void);
    bool StartAutoTest(void);
    bool GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt);
    bool BinOut(const binInfoArray& binMap);

    void AlphaNum2RowCol(std::string& DeviceID, int32_t& Row_Num, int32_t& Col_Num);
    void RowCol2AbsCoord(int32_t& abs_y_coord, int32_t& abs_x_coord, int32_t Row_Num, int32_t Col_Num);

    bool onLotStart(std::string& lotID, CURI_LONG& lotNumber) {
        DEBUG_MSG ( __LINE__ , "lotID= " << lotID << "  lotNumber=" << lotNumber )
        lotID = m_lotID;
        m_lotNumber = lotNumber;
        m_stripNumber = 0;
        return true;
    }

    bool onLotEnd(const std::string& lotID, CURI_LONG lotNumber) {
        DEBUG_MSG ( __LINE__ , "lotID= " << lotID << "  lotNumber=" << lotNumber )
        return  true; // Not sure we need this overload.
    }
    
    bool onMapStart(std::string& mapID, CURI_LONG& mapNumber) {
        std::string msg = "Set StartStrip OK";

        ctrl().curiWrite(msg);
        DEBUG_MSG ( __LINE__ , "TX= " << msg )

        mapID = m_panelID;
        m_stripNumber++;
        mapNumber = m_stripNumber;

        DEBUG_MSG ( __LINE__ , "mapID= " << mapID << "  mapNumber=" << mapNumber )

        return true;
    }

    bool onMapEnd(const std::string& ID, CURI_LONG num) {
        DEBUG_MSG ( __LINE__ , "ID= " << ID << "  num=" << num )

        return true;
    }


private:
};

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& cCtrl)
{
    theHandler *handler = new theHandler(cCtrl, "MCT Tapestry", "1.0");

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

#ifdef WINDOWS_CURI

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#endif

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

theHandler::theHandler(curi::plugins::equipment_controller& cCtrl,
                       const std::string& name,
                       const std::string& rev) : equipment(cCtrl)
{
    m_equipmentName = name;
    m_equipmentRev = rev;
    driverID(name);
    driverRevision(rev);

    m_lotID = "Unknown Lot";
    m_lotNumber = 1;
    m_stripNumber = 0;
    try { m_sitesToBin.clear(); } catch (...) {}
    m_panelID = "";
    m_and_QA_Data = false;
    m_QA_offset = 999;
    m_ibclr_handshake = false;
    m_showDebugInfo = false;
    m_binFT = true;
    m_binQA = true;
    m_checkPerSiteQC = "";
    m_FTonQA = -1;
    m_stripID = "";
    m_RowNum = 0;
    m_ColNum = 0;
    x_flip=false;
    y_flip=false;
    m_startStrip = false;
    m_substratetype = SUBSTRATETYPE_STRIP;

}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool theHandler::InitEquipment(void)
{
    ctrl().getB("ShowDebugInfo", m_showDebugInfo);
    DEBUG_MSG ( __LINE__ , m_equipmentName << ", rev " << m_equipmentRev )

    CURI_LONG l_nSites = DEFAULT_SITES_SUPPORTED;
    ctrl().getL("Sites Supported", l_nSites);
    DEBUG_MSG ( __LINE__ , "Sites Supported= " << l_nSites )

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

    // This should not be needed, kept here in case of lessons learned in the field.
    // Basically the GPIB config setting "IbcUnAddr" correctly unlistens the handler.
    ctrl().getB("Use IBCLR in Handshake", m_ibclr_handshake);
    DEBUG_MSG ( __LINE__ , "Use IBCLR in Handshake= " << (m_ibclr_handshake?"TRUE":"FALSE") )
    ctrl().getB("Bin With QA Data", m_and_QA_Data);
    DEBUG_MSG ( __LINE__ , "Bin With QA Data= " << (m_and_QA_Data?"TRUE":"FALSE") )
    ctrl().getB("Bin FT", m_binFT);
    DEBUG_MSG ( __LINE__ , "Bin FT= " << (m_binFT?"TRUE":"FALSE") )
    ctrl().getB("Bin QA", m_binQA);
    DEBUG_MSG ( __LINE__ , "Bin QA= " << (m_binQA?"TRUE":"FALSE") )
    CURI_LONG tempQAoffSet = 0;
    ctrl().getL("Bin QA Offset", tempQAoffSet);
    m_QA_offset = tempQAoffSet;
    DEBUG_MSG ( __LINE__ , "Bin QA Offset= " << m_QA_offset )
    ctrl().getS("Check QC Site Status", m_checkPerSiteQC);
    DEBUG_MSG ( __LINE__ , "Check QC Site Status= " << m_checkPerSiteQC )
    ctrl().getB("Map StartStrip to WaferStart", m_startStrip);
    DEBUG_MSG ( __LINE__ , "Map StartStrip to WaferStart= " << m_startStrip )
    
    m_FTonQA = -1;
    CURI_LONG tempFTonQA = m_FTonQA;
    ctrl().getL("FT Bin when QA", tempFTonQA);
    m_FTonQA = tempFTonQA;
    DEBUG_MSG ( __LINE__ , "FT Bin when QA= " << m_FTonQA )


    std::string l_value = "";
    if (ctrl().getS("STRIP_SIZE", l_value)) {
        DEBUG_MSG ( __LINE__ , "STRIP_SIZE= " << l_value )
        AlphaNum2RowCol(l_value, m_RowNum, m_ColNum);
        l_nSites=m_RowNum*m_ColNum;
    }
    ctrl().mapNumDie(m_RowNum, m_ColNum);

    ctrl().sitesSupported(l_nSites);

    if(ctrl().isMapping()) 	{
        for (int i=0; i< m_RowNum*m_ColNum;i++){
            ctrl().siteOffset(i,0,0,0);
        }
    }
    if (ctrl().getS("MAP_ORIGIN", l_value)) {
        DEBUG_MSG ( __LINE__ , "MAP_ORIGIN= " << l_value )
        std::transform(l_value.begin(), l_value.end(), l_value.begin(), toupper);
        if(l_value=="ORIGIN_TOP_LEFT"){
            x_flip=false;
            y_flip=false;
        }
        if (l_value=="ORIGIN_TOP_RIGHT"){
            x_flip=true;
            y_flip=false;
        }
        if (l_value=="ORIGIN_BOTTOM_LEFT"){
            x_flip=false;
            y_flip=true;
        }
        if(l_value=="ORIGIN_BOTTOM_RIGHT"){
            x_flip=true;
            y_flip=true;
        }
    }
    return true;
}

bool theHandler::ShutdownEquipment(void)
{
    return true;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool theHandler::StartAutoTest(void)
{
    try { m_sitesToBin.clear(); } catch (...) {}
    m_panelID = "";
    m_stripID = "";
    if (!InitEquipment()) return false;

    ctrl().mapSubstrateType(m_substratetype);

    // set the Robot ID if available.
    std::string l_reply("");
    std::string l_cmd("");
    if (ctrl().getS("RobotIDCommand", l_cmd)) {
        ctrl().curiQuery(l_cmd, l_reply);
        ctrl().setS("RobotID", l_reply);
        DEBUG_MSG ( __LINE__ , "RobotID= " << l_reply )
    }
    return true;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool theHandler::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
{
    CURI_LONG l_spoll = 0;

    if (!ctrl().directCommand("SERIAL_POLL", l_spoll)) return false;

    if ((l_spoll & SRQ_VALID) != SRQ_VALID) return false;

    std::string reply("");

    if (!ctrl().curiRead(reply)) return false;

    if (reply.length() == 0) return false;

    DEBUG_MSG ( __LINE__ , "RX= " << reply )

    if (_STRNICMP_("Set StartStrip", reply.c_str()) == 0) {
        if ( m_startStrip ) {
            size_t l_startStripID = reply.find_first_of('\"');
            size_t l_endStripID = reply.find_last_of('\"');
            m_panelID = reply.substr(l_startStripID+1, (l_endStripID - l_startStripID - 1));
            evt = START_MAP;
        }
        return false;
    }
    if (_STRNICMP_("Set PanelComplete", reply.c_str()) == 0) {
        m_panelID = "";
        m_stripID = "";
        if ( m_startStrip ) {
            evt = END_MAP;
        }
        return false;
    }
    if (_STRNICMP_("Set StartTest", reply.c_str()) != 0) return false;

    size_t l_startStripID = reply.find_first_of('\"');
    size_t l_endStripID = reply.find_last_of('\"');
    size_t l_sizeStripID = reply.size();

    // Check for badly formatted lot ID strings, can cause parsing to go out later.
    if ((std::string::npos == l_startStripID) || (std::string::npos == l_endStripID)) return false;

    m_panelID = reply.substr(l_startStripID+1, (l_endStripID - l_startStripID - 1));
    ctrl().setS("Panel ID", m_panelID);
    m_stripID = m_panelID + reply.substr(l_endStripID+1, (l_sizeStripID - l_endStripID - 1));
    ctrl().setS("Strip ID", m_stripID);
    if (m_sitesToBin.size()) m_sitesToBin.clear(); // Prevent excetptions from vector

    // The tapestry takes care of the tester site translation, the first entry will
    // always be site 1, 2nd site 2 etc.
    // If a site is being tested, it will contain the Reference co-ordinate of the device under test, ie A1, C7 etc.

    // Make sure we remove any white space from the start, the spec says there will
    // be no white space in teh sites ready string.
    // 
    size_t l_haveExtraText = reply.find(" GPIB_OK");
    if (std::string::npos != l_haveExtraText) reply = reply.substr(0, l_haveExtraText);
    size_t l_startSitesReady = reply.find_first_not_of(" \t", l_endStripID+1);
    std::istringstream l_siteData(reply.substr(l_startSitesReady, std::string::npos));

    int32_t dev_row_num=0;
    int32_t dev_col_num=0;
    int32_t abs_x_coord=0;
    int32_t abs_y_coord=0;
    std::vector<uint32_t> l_allSites;
    while (!l_siteData.eof()) {
        std::string l_curSite("");
        std::getline(l_siteData, l_curSite, ',');
        if (l_curSite.length() > 0) {
            int32_t tmp_site_num=m_sitesToBin.size();
            activeDuts[tmp_site_num] = 1;
            l_allSites.push_back(tmp_site_num);
            if(ctrl().isMapping()) {
                AlphaNum2RowCol(l_curSite, dev_row_num, dev_col_num);
                RowCol2AbsCoord(abs_y_coord, abs_x_coord, dev_row_num, dev_col_num);
                ctrl().siteOffset(tmp_site_num,abs_x_coord,abs_y_coord,0);
            }
            evt = START_DEVICE;
        }
        m_sitesToBin.push_back(l_curSite);
    }
    getBarcodeHelper().process2DID(l_allSites);
    if(ctrl().isMapping()) {
        ctrl().mapSiteCoOrds(0,0);
    }

    if (m_ibclr_handshake) {
        CURI_LONG l_ignore = 0;
        ctrl().directCommand("IBCLR", l_ignore); // Just send the ibclr, do not spin on reads.
    }

#ifndef LOG_TO_FILE
    if (m_showDebugInfo) {
        std::cout << "Strip ID: " << m_panelID << std::endl;
        for (size_t idx = 0; idx < m_sitesToBin.size(); idx++) {
            std::cout << "Site " << idx+1 << ": " << m_sitesToBin[idx] << std::endl;
        }
    }
#endif

    return (START_DEVICE == evt);
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool theHandler::BinOut(const binInfoArray& binMap)
{
    bool ok = true;

    binInfoArray::const_iterator binIter;

    for (binIter = binMap.begin(); binIter != binMap.end(); binIter++) {

        try {
            if (m_sitesToBin[binIter->second.siteNumber].length() > 0) { // Don't bin an unmarked site
                int32_t l_ftBin = -1;
                int32_t l_qaBin = -1;

                if (m_binFT) {
                    l_ftBin = binIter->second.hardBin;
                    if (m_binQA) {
                        if (m_checkPerSiteQC.length() > 0) {
                          CURI_LONG l_isQC = 0;
                          if (ctrl().getL((binIter->second.siteNumber+1), m_checkPerSiteQC, l_isQC)) {
                              if (l_isQC) {
                                  l_qaBin = binIter->second.softBin;
                                  if (m_FTonQA > -1) l_ftBin = m_FTonQA;
                              }
                          }
                        }
                        else if (binIter->second.softBin > m_QA_offset) l_qaBin = binIter->second.softBin;
                    }
                }
                else if (m_binQA) l_qaBin = binIter->second.softBin;


                char buffer[128];
                if (m_and_QA_Data) sprintf(buffer, ",%d,%d", l_ftBin, l_qaBin);
                else               sprintf(buffer, ",%d", l_ftBin);

                m_sitesToBin[binIter->second.siteNumber] += buffer;
            }
        } catch (...) {} // Array out of bounds, should not happen, but easier to catch than check.
    }

    std::string l_binning("Set Bin ");

    if (m_and_QA_Data) l_binning += "And QA Data ";
    l_binning+= "\"" + m_panelID + "\" ";

    bool l_binnedOne = false;
    for (size_t idx = 0; idx < m_sitesToBin.size(); idx++) {
        if (m_sitesToBin[idx].length() > 0 ) {
            if (l_binnedOne) l_binning += ",";
            else l_binnedOne = true;
            l_binning += m_sitesToBin[idx];
        }
    }

#ifndef LOG_TO_FILE
    if (m_showDebugInfo) std::cout << "Bin String: " << l_binning << std::endl;
#endif

    DEBUG_MSG ( __LINE__ , "TX= " << l_binning )

    ok = ctrl().curiWrite(l_binning);

    try { m_sitesToBin.clear(); } catch (...) {}
    m_panelID = "";
    m_stripID = "";

    if (m_ibclr_handshake) {
        _SLEEP_MSEC_(30);
        CURI_LONG l_ignore = 0;
        ctrl().directCommand("IBCLR", l_ignore); // Just send the ibclr, do not spin on reads, the handler really needs this... strange.
    }

    return ok;
}

void theHandler::AlphaNum2RowCol(std::string& DeviceID, int32_t& Row_Num, int32_t& Col_Num){
    Row_Num=0; //init to 0 to be sure
    Col_Num=0; //init to 0 to be sure
    int32_t row_x=1; //multiplier
    int32_t col_x=1; //multiplier

    std::string::reverse_iterator r_itr;

    std::transform(DeviceID.begin(), DeviceID.end(), DeviceID.begin(), toupper);

    for(r_itr=DeviceID.rbegin();r_itr!=DeviceID.rend();r_itr++) {

        if(isalpha(*r_itr)) {
            Col_Num = Col_Num + col_x * ( *r_itr - 64); // 64, decimal value of ascii char '@', 'A'follows
            col_x = col_x * 26;
        }

        if(isdigit(*r_itr)) {
            Row_Num = Row_Num + row_x * ( *r_itr - 48); // 48 , decimal value of ascii char '0', '1' follows
            row_x = row_x * 10;
        }
    }
}

void theHandler::RowCol2AbsCoord(int32_t& abs_y_coord, int32_t& abs_x_coord, int32_t Row_Num, int32_t Col_Num){
    if (x_flip) {
        abs_x_coord=m_ColNum-Col_Num;
    } else {
        abs_x_coord=Col_Num-1;
    }

    if (y_flip) {
        abs_y_coord=m_RowNum-Row_Num;
    } else {
        abs_y_coord=Row_Num-1;
    }
}
