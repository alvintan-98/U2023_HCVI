/*!
 * \addtogroup spea_h3580Driver spea_h3580
 * \ingroup curiEquipModules
 *
 * \section curispea_h3580Driver spea_h3580 Module
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH>Communication Layer<TH>Mapping
 * <TR><TD>\ref curiTCPIPComms <TD>No
 * </TABLE><br>
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">spea_h3580 Specific Settings
 * <TR><TH>Setting Token<th>Type</th><TH>Default Value<TH>Description
 * <tr><td>TARGET_FQN</td>                <td>string</td><td>""</td>       <td>This is the IP-Address or Host-Name of the SPEA-Handler</td></tr>
 * <tr><td>TestProgram_SiteCount</td>     <td>long</td>  <td>""</td>       <td>The site count of the Test Program</td></tr>
 * <tr><td>ShowDebugInfo</td>             <td>bool</td>  <td>FALSE</td>    <td>Extra debug info is sent to stdout and file /tmp<time-stamp>spea_H3580.log</td></tr>
 * <tr><td>RobotID</td>                   <td>string</td><td>"?"</td>      <td>Driver sets this token with the ID of the Handler by sending "HANDLER_ID" to the robot</td></tr>
 * <tr><td>HANDLER_SERIAL_NUMBER</td>     <td>string</td><td>"?"</td>      <td>Driver sets this token with its serial number by sending "HANDLER_SERIAL_NUMBER" to the robot</td></tr>
 * <tr><td>RECIPE_TEMPERATURE_OPTION</td> <td>bool</td>  <td>FALSE</td>    <td>Set this token to TRUE if the robot supports command "RECIPE_TEMPERATURE"</td></tr>
 * <tr><td>RECIPE_TEMPERATURE</td>        <td>string</td><td>"9999.9"</td> <td>Driver sets this token with RECIPE TEMPERATURE by sending "RECIPE_TEMPERATURE" to the robot</td></tr>
 * <tr><td>RECIPE_GET</td>                <td>string</td><td>"?"</td>      <td>Driver sets this token with the name of the RECIPE by sending "RECIPE_GET" to the robot</td></tr>
 * <tr><td>DEVICE_ID</td>                 <td>string</td><td>"?"</td>      <td>Driver sets this token with the device id of each site by sending "DEVICE_ID" to the robot</td></tr>
 * <tr><td>FORCE_END_LOT_ON_HANDLERSHUTDOWN</td> <td>bool</td>  <td>FALSE</td>    <td>If token is set TRUE and Handler sends "SHUTDOWN" message a LotEnd will be forced, this needs to reload Test Program and restart Handler</td></tr>
 * </TABLE>
 * 
 * \par The spea_h3580 driver is not available on any Windows platform
 *
 * \sa \ref curiAllEquipSettings
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">Settings Retrieved from Robot
 * <TR><TH>Setting Token<th>Type</th><TH>Description
 * <tr><td>Equipment Model</td><td>string</td><td>Equipment Model</td></tr>
 * <tr><td>Lot Load Status</td><td>string</td><td>lot message string</td></tr>
 * <tr><td>DirectLoad</td><td>string</td><td> </td></tr>
 * <tr><td>Error Status</td><td>string</td><td>Error message string</td></tr>
 * <tr><td>Device ID</td><td>string</td><td>Device ID</td></tr>
 * <tr><td>Sockets</td><td>string</td><td>This is a flag to indicate the test program to use the old temperature</td></tr>
 * <tr><td>Sites</td><td>string</td><td>Sites</td></tr>
 * <tr><td>Temperature</td><td>string</td><td>Temperature</td></tr>
 * <tr><td>HandlerID</td><td>string</td><td>Handler ID</td></tr>
 * <tr><td>Device Number</td><td>string</td><td>Device Number</td></tr>
 * <tr><td>Previous Bin</td><td>string</td><td>Previous Bin</td></tr>
 * <tr><td>Log Flag</td><td>string</td><td></td></tr>
 * <tr><td>Transfer Info</td><td>string</td><td></td></tr>
 * <tr><td>Lot Start Allowed</td><td>bool</td><td>Set TRUE by driver if Mode is "MASTER"</td></tr>
 * </TABLE>
 *
 * \par Example Configuration File Entry
 *
 * \code
    <Equipment EquipmentName="SPEA_H3580" Library="spea_h3580">
        <CommunicationsList>
            <TCPIP_IF AccessName="SPEA_TCPIP" Port="12345" Mode="CLIENT">
                <Settings>
                    <stringSetting token="TARGET_FQN" value="IP-Adr. or Handler Name"/>
                    <stringSetting token="Termination" value="\r\n"/>
                    <boolSetting   token="Log Communication" value="TRUE"/>
                </Settings>
            </TCPIP_IF>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin> 8</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <SkipHardBin> 11</SkipHardBin>
            <SkipSoftBin> 111</SkipSoftBin>
            <!-- The following booleans are default to false if not set! -->

            <!--boolSetting   token="Equipment Sets Lot ID"        value="TRUE"/-->
            <boolSetting   token="Stop On End Lot"              value="FALSE"/>

            <boolSetting   token="ShowDebugInfo"                value="FALSE"/>
            <stringSetting token="TestProgram_SiteCount"        value="49"/>
            <stringSetting token="RobotID"                      value="?"/>
            <stringSetting token="HANDLER_SERIAL_NUMBER"        value="?"/>
            <boolSetting   token="RECIPE_TEMPERATURE_OPTION"    value="FALSE"/>
            <stringSetting token="RECIPE_TEMPERATURE"           value="?"/>
            <stringSetting token="RECIPE_GET"                   value="?"/>
            <stringSetting token="DEVICE_ID"                    value="?"/>
            <boolSetting   token="FORCE_END_LOT_ON_HANDLERSHUTDOWN" value="FALSE"/>
        </Settings>
    </Equipment>

 * \endcode
 *
 */
// spea_h3580.cpp 
#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>
#include <cmos_PrecisionTimer.h>
#include <cmos_curi_barcode.h>

#include <iostream>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <math.h>
#include <algorithm> // for std::find

#include <bitset>
#include <locale>

using namespace std;

#define DEFAULT_SITES_SUPPORTED	32
#define MAX_SITE                64
#define DRIVER_VERSION         "1.b"
#define DEFAULT_DELAY           5

class theHandler : public curi::plugins::equipment {
    string       m_Driver1;
    string       m_Driver2;
    bool         m_Force_End_Lot_If_HandlerShutdown;
    bool         m_HandlerShutdownFlag;
    bool         m_debug;
    bool         m_debug_1;
    int          m_msg_line_cnt;
    ofstream     m_CURI_DebugFile;
    stringstream m_ss_message;
    string       m_previous_answer;
    int          m_answer_cnt;
    string       m_RobotID;
    bool         m_RECIPE_TEMPERATURE_OPTION;
    int          m_read_delay;

    string       m_EquipmentName;
    string       m_SpeaAccessName;
    string       m_SpeaChuckAccessName;

    bool         m_bLogAll;               // true....Logs every part.
    bool         m_bNewBinning;           // true....if new binning should be used, false...if older binning has to be used.
    bool         m_bFatalError;           // true....if tester loaded sites are unequal to the site count of the prober, other wise false
    bool         m_bLoadError;            // true....if a failure occurs during the load phase of the EIM.
    bool         m_bError;                // true....if a failure occurs somewhere in the code.
    bool         m_bErrorEnvision;        // true....if a failure occurs writing Envision.

    CURI_LONG    m_num_loaded_sites;   //From Test Program Loaded Sites
    int          m_max_handler_site;
    SUBSTRATE_TYPE m_substratetype;
           
public:
    theHandler(curi::plugins::equipment_controller& cCtrl,
               const std::string& name,
               const std::string& rev);

    bool InitEquipment(void);
    bool StartAutoTest(void);
    bool GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt);
    bool BinOut(const binInfoArray& binMap);
    bool onLotStart(std::string& lotID, CURI_LONG& lotNumber);
    bool onLotEnd(const std::string& ID, CURI_LONG num);
    
//protected:
private:
    unsigned int Tokenize(const string& SplitString, vector<string>& Tokens, const string& Delimiters = ";");
    bool   QueryHandler(const string &handler_command, const string &expected_answer, string &answer, int compare_mode = 0);
    bool   WriteHandler(const string &handler_command);
    bool   ReadHandler(string &answer);
    void   PrintQueryDebugMessage(const string &answer, string &previous_answer, const int query_cnt, bool status);
    void   PrintDebugMessage(const string &message, int &msg_line_cnt);
    void   ShutDownHandler(void);
    string getTimeStamp(void);
};

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& cCtrl)
{
    theHandler *handler = new theHandler(cCtrl, "SPEA H3580", "1.5");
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
    m_Driver1 = driverID(name);
    m_Driver2 = driverRevision(rev);
    m_Force_End_Lot_If_HandlerShutdown = false;
    m_HandlerShutdownFlag             = false;
    m_RECIPE_TEMPERATURE_OPTION       = false;       
    m_debug                           = false;
    m_previous_answer                    = "???";
    m_answer_cnt                      = 0;
    m_read_delay                      = DEFAULT_DELAY;
    m_debug_1                         = false;
    m_msg_line_cnt                    = 0;
    m_substratetype                   = SUBSTRATETYPE_TRAY;
    m_ss_message.flush();
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool theHandler::InitEquipment(void)
{
    m_ss_message << "sssssssssssssssssssssssssssssssssssssssssssssssssssss      theHandler::InitEquipment\n";
    m_ss_message << "************** Driver Version " << DRIVER_VERSION << " **************\n";

    PrintDebugMessage(m_ss_message.str(), m_msg_line_cnt);
    
    m_SpeaAccessName        = "SPEA_TCPIP";
    m_SpeaChuckAccessName   = "SPEA_CHUCK_TCPIP";

    if (!ctrl().getS( "Current Equipment",         m_EquipmentName            )) m_EquipmentName             = "";
    if( !ctrl().getB( "bLogAll",                   m_bLogAll                  )) m_bLogAll                   = true;
    if( !ctrl().getB( "bNewBinning",               m_bNewBinning              )) m_bNewBinning               = false;
    if( !ctrl().getB( "ShowDebugInfo",             m_debug                    )) m_debug                     = false;
    if( !ctrl().getB( "RECIPE_TEMPERATURE_OPTION", m_RECIPE_TEMPERATURE_OPTION)) m_RECIPE_TEMPERATURE_OPTION = false; 
    if( !ctrl().getB( "FORCE_END_LOT_ON_HANDLERSHUTDOWN", m_Force_End_Lot_If_HandlerShutdown)) m_Force_End_Lot_If_HandlerShutdown = false;

    m_ss_message << getTimeStamp() << "theHandler::InitEquipment : Token \"RECIPE_TEMPERATURE_OPTION\" " << m_RECIPE_TEMPERATURE_OPTION << "\n";
    PrintDebugMessage(m_ss_message.str(), m_msg_line_cnt);

    m_bLoadError           = false;
    m_bError               = false;
    m_bErrorEnvision       = false;

    CURI_LONG l_nSites = DEFAULT_SITES_SUPPORTED;
    // Get the number of sites from the configuration file if defined
    if (!ctrl().getL("TestProgram_SiteCount", l_nSites))
        l_nSites = DEFAULT_SITES_SUPPORTED;
    
    ctrl().sitesSupported(l_nSites);
   
    
    string msg("");
    msg = msg + "make sur Test Program is ready to start and Handler is ready to start\n";
    msg = msg + "1.) Start Test Program by hitting Start Handler button\n";
    msg = msg + "2.) Start Handler\n";
    msg = msg + "THIS ORDER IS MANDATORY\n";
    
    m_ss_message << getTimeStamp() << msg;
    PrintDebugMessage(m_ss_message.str(), m_msg_line_cnt);

    ctrl().sendCuriMessage("Info", msg);
    
    m_ss_message << getTimeStamp() << "theHandler::InitEquipment : sitesSupported = " << ctrl().sitesSupported() << "\n";
    PrintDebugMessage(m_ss_message.str(), m_msg_line_cnt);

    m_ss_message << "eeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeee      theHandler::InitEquipment\n";   
    PrintDebugMessage(m_ss_message.str(), m_msg_line_cnt);
    return true;
} // InitEquipment

//////////////////////////////////////////////////////////////////////////
bool theHandler::onLotStart(std::string& lotID, CURI_LONG& lotNumber){
    m_ss_message << "sssssssssssssssssssssssssssssssssssssssssssssssssssss      theHandler::onLotStart\n";
    PrintDebugMessage(m_ss_message.str(), m_msg_line_cnt);
    m_ss_message << "eeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeee      theHandler::onLotStart\n";
    PrintDebugMessage(m_ss_message.str(), m_msg_line_cnt);
    return true;
} // onLotStart

//////////////////////////////////////////////////////////////////////////
bool theHandler::onLotEnd(const std::string& ID, CURI_LONG num){
    m_ss_message << "sssssssssssssssssssssssssssssssssssssssssssssssssssss      theHandler::onLotEnd\n";
    PrintDebugMessage(m_ss_message.str(), m_msg_line_cnt);

    if (m_HandlerShutdownFlag){
        _SLEEP_MSEC_(300);
    }

    m_ss_message << "eeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeee      theHandler::onLotEnd\n";
    PrintDebugMessage(m_ss_message.str(), m_msg_line_cnt);
    return true;
} // onLotEnd
/////////////////////////////////////////////////////////////////////////
bool theHandler::StartAutoTest(void)
{
    m_ss_message << "sssssssssssssssssssssssssssssssssssssssssssssssssssss      theHandler::StartAutoTest\n";
    PrintDebugMessage(m_ss_message.str(), m_msg_line_cnt);
    
    ctrl().mapSubstrateType(m_substratetype);

    long ErrorHardBin = 8;
    long ErrorSoftBin = 9999;
    setErrorBins( ErrorSoftBin , ErrorHardBin );//Does not work in InitEquipment
    ctrl().setL("ErrorSoftBin" , ErrorSoftBin );
    ctrl().setL("ErrorHardBin" , ErrorHardBin );
    
    if (!ctrl().clearAllComms()) {
        m_ss_message << getTimeStamp() << "theHandler::StartAutoTest : clearAllComms failed\n";
        PrintDebugMessage(m_ss_message.str(), m_msg_line_cnt);
        _SLEEP_MSEC_(100);//wait 1ms needed
        return false;
    }
    
    string answer("");
    string handler_command; // stores the curiWrite command
    string expected_answer;
    
    // CFB just flush the pipe before sending a request.
    ctrl().clearComms(m_SpeaAccessName);
  
    handler_command = "QUERY";
    expected_answer = "NO ACTION";
    QueryHandler(handler_command, expected_answer, answer); // Default compare_mode 0 used

    // Get the number of loaded sites from the Test Program
    m_num_loaded_sites = 0;
    if (!ctrl().getL("num_loaded_sites" , m_num_loaded_sites)) { //from fa_module from Test Program
        m_num_loaded_sites = ctrl().sitesSupported();//DEFAULT_SITES_SUPPORTED or curi conf "TestProgram_SiteCount"
    }
    m_ss_message << getTimeStamp() << "theHandler::StartAutoTest : Server ERROR. TP Loaded Sites (" << m_num_loaded_sites << ") > Max Sites (" << ctrl().sitesSupported() << ")\n";
    PrintDebugMessage(m_ss_message.str(), m_msg_line_cnt);
    
    handler_command = "SITES_NUMBER";
    expected_answer = handler_command;    
    QueryHandler(handler_command, expected_answer, answer); // Default compare_mode 0 used

    int site_number;
    istringstream(answer.substr(handler_command.size()+1)) >> site_number;
    m_ss_message << getTimeStamp() << "theHandler::StartAutoTest : Handler SITES_NUMBER |" << site_number << "|, Tester|" << ctrl().sitesSupported()<< "|\n";
    PrintDebugMessage(m_ss_message.str(), m_msg_line_cnt);
    if (site_number != m_num_loaded_sites) {
        stringstream ss_error_msg;
        ss_error_msg << "Handler site count              = " << site_number <<"\n";
        ss_error_msg << "XML token: TestProgram_SiteCount = " << ctrl().sitesSupported()     <<"\n";
        ss_error_msg << "site count and TestProgram_SiteCount must match, please verify\n";
        ss_error_msg << "unload test program and try again\n";

        PrintDebugMessage(ss_error_msg.str(), m_msg_line_cnt);
        ctrl().sendCuriMessage("Error", ss_error_msg.str());
        return false;
    }
    
    handler_command = "HANDLER_ID";
    expected_answer = handler_command;
    QueryHandler(handler_command, expected_answer, answer); // Default compare_mode 0 used

    ctrl().setS("RobotID" , answer.substr(handler_command.size()+1) );
    m_ss_message << getTimeStamp() << "theHandler::StartAutoTest : RobotID (HANDLER_ID) |" << answer.substr(handler_command.size()+1) << "|\n";   
    PrintDebugMessage(m_ss_message.str(), m_msg_line_cnt);

    handler_command = "HANDLER_SERIAL_NUMBER";
    expected_answer = handler_command;
    QueryHandler(handler_command, expected_answer, answer); // Default compare_mode 0 used

    ctrl().setS("HANDLER_SERIAL_NUMBER" , answer.substr(handler_command.size()+1) );
    m_ss_message << getTimeStamp() << "theHandler::StartAutoTest : HANDLER_SERIAL_NUMBER |" << answer.substr(handler_command.size()+1) << "|\n";   
    PrintDebugMessage(m_ss_message.str(), m_msg_line_cnt);
            
    if (m_RECIPE_TEMPERATURE_OPTION) {
        handler_command   = "RECIPE_TEMPERATURE";
        expected_answer = handler_command;
        QueryHandler(handler_command, expected_answer, answer); // Default compare_mode 0 used

        ctrl().setS("RECIPE_TEMPERATURE" , answer.substr(handler_command.size()+1) );
        m_ss_message << getTimeStamp() << "theHandler::StartAutoTest : RECIPE_TEMPERATURE |" << answer.substr(handler_command.size()+1) << "|\n";                          
        PrintDebugMessage(m_ss_message.str(), m_msg_line_cnt);     
    } else {
        ctrl().setS("RECIPE_TEMPERATURE" , "9999.9");
    }
    
    handler_command = "RECIPE_GET";
    expected_answer = handler_command;
    QueryHandler(handler_command, expected_answer, answer); // Default compare_mode 0 used

    ctrl().setS("RECIPE_GET" , answer.substr(handler_command.size()+1) );
    m_ss_message << getTimeStamp() << "theHandler::StartAutoTest : RECIPE_GET |" << answer.substr(handler_command.size()+1) << "|\n";
    PrintDebugMessage(m_ss_message.str(), m_msg_line_cnt);
    
    //--------------------------------------------------------------------
    // Get the number of loaded sites from the Test Program
    if (!ctrl().getL("num_loaded_sites" , m_num_loaded_sites)) { //from fa_module from Test Program
        m_num_loaded_sites = ctrl().sitesSupported();//DEFAULT_SITES_SUPPORTED or curi conf "Sites Supported"
    }
    
    m_ss_message << getTimeStamp() << "theHandler::StartAutoTest : ERROR 1. TP Loaded Sites (" << m_num_loaded_sites << ") > Max Sites (" << ctrl().sitesSupported() << ")\n";
    PrintDebugMessage(m_ss_message.str(), m_msg_line_cnt);
    
    //--------------------------------------------------------------------
    if( m_num_loaded_sites <= ctrl().sitesSupported() ){
        m_ss_message << getTimeStamp() << "theHandler::StartAutoTest : TP Loaded Sites : " << m_num_loaded_sites << "\n";
        PrintDebugMessage(m_ss_message.str(), m_msg_line_cnt);
    } else {
        ctrl().sitesSupported(0);
        m_ss_message << getTimeStamp() << "theHandler::StartAutoTest : ERROR 2. TP Loaded Sites (" << m_num_loaded_sites << ") > Max Sites (" << ctrl().sitesSupported() << ")\n";
        PrintDebugMessage(m_ss_message.str(), m_msg_line_cnt);
        return false;
    }
    //--------------------------------------------------------------------
    ctrl().sitesSupported(m_num_loaded_sites);
    //--------------------------------------------------------------------
    m_max_handler_site = ctrl().sitesSupported();

    m_ss_message << getTimeStamp() << "theHandler::StartAutoTest : ErrorHardBin     = " << getHardErrorBin() << "\n";
    PrintDebugMessage(m_ss_message.str(), m_msg_line_cnt);
    m_ss_message << getTimeStamp() << "theHandler::StartAutoTest : ErrorSoftBin     = " << getSoftErrorBin() << "\n";
    PrintDebugMessage(m_ss_message.str(), m_msg_line_cnt);

    m_ss_message << "eeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeee      theHandler::StartAutoTest\n";
    PrintDebugMessage(m_ss_message.str(), m_msg_line_cnt);
    
    return true;   //DEV_START_OF_LOT Ready to start, return true
} // End StartAutoTest

//////////////////////////////////////////////////////////////////////////
bool theHandler::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
{
    m_ss_message << "sssssssssssssssssssssssssssssssssssssssssssssssssssss      theHandler::GetSitesReady\n";
    PrintDebugMessage(m_ss_message.str(), m_msg_line_cnt);

    if (m_HandlerShutdownFlag){
        if (m_Force_End_Lot_If_HandlerShutdown) {
            evt = END_LOT;
            return(evt == END_LOT);
        }
        else {
            m_HandlerShutdownFlag = false;
            return false;
        }
    }
    
    string previous_answer("");
    string answer("");
    string handler_command; // stores the curiWrite command
    string expected_answer;

    handler_command = "QUERY";
    expected_answer = "NO ACTION";
    QueryHandler(handler_command, expected_answer, answer); // Default compare_mode 0 used

    handler_command = "QUERY";
    expected_answer = "TEST";
    m_read_delay = 50;  // used in ReadHandler()
    QueryHandler(handler_command, expected_answer, answer, 1); // compare_mode 1 used
    m_read_delay = DEFAULT_DELAY;

    // Build the list of sites to test and push it to the tester
    vector <string> Sites_to_Test_Vector;
    Tokenize(answer.substr(5), Sites_to_Test_Vector, " ,");
    i2iMap::iterator dutIter = activeDuts.begin();
    //dutIter->first is the site number
    //dutIter->second is the site enable(1)/disable(0)
    m_ss_message << getTimeStamp() << "Sites_to_Test_Vector.size = |" << Sites_to_Test_Vector.size() << "|\n";
    PrintDebugMessage(m_ss_message.str(), m_msg_line_cnt);
    std::vector<uint32_t> l_allSites;
    for (; dutIter != activeDuts.end(); ++dutIter) {
        if(Sites_to_Test_Vector.at(dutIter->first) == "1") {
            l_allSites.push_back(dutIter->first);
            dutIter->second = 1; //enable site
        }
        else {
            dutIter->second = 0; //disable site
        }
        evt = START_DEVICE;
    }
    if (START_DEVICE == evt)  getBarcodeHelper().process2DID(l_allSites);
    
    handler_command = "TEST RUN";
    expected_answer = "ACK";
    QueryHandler(handler_command, expected_answer, answer); // Default compare_mode 0 used
    
    handler_command = "DEVICE_ID";
    expected_answer = handler_command;
    QueryHandler(handler_command, expected_answer, answer); // Default compare_mode 0 used

    ctrl().setS("DEVICE_ID" , answer.substr(handler_command.size()+1) );
    m_ss_message << getTimeStamp() << "theHandler::GetSitesReady : DEVICE_IDs |" << answer.substr(handler_command.size()+1) << "|\n";   
    PrintDebugMessage(m_ss_message.str(), m_msg_line_cnt);

    m_ss_message << "eeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeee       return(START_DEVICE == evt)  theHandler::GetSitesReady\n";
    PrintDebugMessage(m_ss_message.str(), m_msg_line_cnt);

    return(START_DEVICE == evt); 
} // GetSitesReady


//////////////////////////////////////////////////////////////////////////
bool theHandler::BinOut(const binInfoArray& binMap)
{
    m_ss_message << "sssssssssssssssssssssssssssssssssssssssssssssssssssss      theHandler::BinOut\n";
    PrintDebugMessage(m_ss_message.str(), m_msg_line_cnt);
        
    // Build a site ordered hardbin list
    std::vector < CURI_LONG > perSiteHBin(m_num_loaded_sites, 0);        
    binInfoArray::const_iterator binIter;
    for (binIter = binMap.begin(); binIter != binMap.end(); ++binIter) {
        perSiteHBin.at(binIter->second.siteNumber) = binIter->second.hardBin;
    }
    // Build the stream to send to the Handler
    std::ostringstream binStream;
    binStream << "RESULT ";
    vector < CURI_LONG >::const_iterator hbinItr;
    for( hbinItr = perSiteHBin.begin(); hbinItr != perSiteHBin.end(); ) {
        binStream << *hbinItr;
        ++hbinItr;
        if( hbinItr != perSiteHBin.end() ) {
            binStream << ",";
        }
    }
    
    m_ss_message << getTimeStamp() << "binStream = |" << binStream.str() << "|\n";
    PrintDebugMessage(m_ss_message.str(), m_msg_line_cnt);
    
    string answer("");
    string handler_command(binStream.str());
    string expected_answer("ACK");
    QueryHandler(handler_command, expected_answer, answer); // Default compare_mode 0 used

    m_ss_message << "eeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeee      return true   theHandler::BinOut\n";
    PrintDebugMessage(m_ss_message.str(), m_msg_line_cnt);
    return true;
} // BinOut
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

/**
 *  \brief writes a command to the handler and queries the handler until the expected answer has been received 
 * void theHandler::QueryHandler
 * this function is called from function QueryHandler only
 * The function compares the previous_answer with actual answer.
 * If it differs then is prints the new answer and the numbers of queries (query_cnt) until the answer from the handler changed 
 * \par[in]  handler_command string  The write command send to the handler string
 * \par[in]  expected_answer         The expected_answer from the handler string
 * \par[out] answer                  The current answer sent by the handler
 * \par[in]  compare_mode            Defaults to 0, depending what command is sent and which answer is expected it needs to be changed to 1 
 * \par Example for changing compare mode:
 * \code
 * use default compare_mode = 0 always if:
 * both, command and expected answer have a fixed string length e.g. handler_command "OUERY", expected answer "NO_ACTION"  
 * or the expected answer begins with the same string of the handler_command e.g. handler_command "DEVICE_ID", expected answer "DEVICE_ID I1,I2,I3, ..."
 * use compare_mode = 1 if:
 * the expected_answer begins with a different string than the handler_command and parameters appended to the expected_answer e.g. handler_command "QUERY", expected_answer "TEST 1,1,0, ..."
 * \endcode
 */
bool theHandler::QueryHandler(const string &handler_command, const string &expected_answer, string &answer, int compare_mode) {
    
    m_ss_message << "ssssssssssssssssssssssssssssssssssssssssssssssssssaaa      theHandler::QueryHandler\n";
    PrintDebugMessage(m_ss_message.str(), m_msg_line_cnt);
    
    m_previous_answer = "???";
    m_answer_cnt   = 0;
    
    m_ss_message << getTimeStamp() << "curiWrite(\"" << handler_command << "\")\n";    
    PrintDebugMessage(m_ss_message.str(), m_msg_line_cnt);
    WriteHandler(handler_command);
    ReadHandler(answer);
    if (compare_mode == 0) { // Default compare_mode 0 used
        if(handler_command != expected_answer) {
            while (answer != expected_answer) {
                _SLEEP_MSEC_(DEFAULT_DELAY);
                WriteHandler("QUERY");
                ReadHandler(answer);     
                if (m_HandlerShutdownFlag){
                    return false;
                }
            }
        } else { // compare_mode 1 used
            while (answer.substr(0,expected_answer.length()) != expected_answer) {
                _SLEEP_MSEC_(DEFAULT_DELAY);
                WriteHandler("QUERY");
                ReadHandler(answer);     
                if (m_HandlerShutdownFlag){
                    return false;
                }
            }
        }
    } else if (compare_mode == 1){
        while (answer.substr(0,expected_answer.length()) != expected_answer) {
            _SLEEP_MSEC_(DEFAULT_DELAY);
            WriteHandler("QUERY");
            ReadHandler(answer);     
            if (m_HandlerShutdownFlag){
                return false;
            }
        }
    }

    m_ss_message << getTimeStamp() << "|" << answer << "| " << m_answer_cnt << "\n";
    PrintDebugMessage(m_ss_message.str(), m_msg_line_cnt);

    m_ss_message << "eeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeee      theHandler::QueryHandler\n";
    PrintDebugMessage(m_ss_message.str(), m_msg_line_cnt);

    return true;
} // QueryHandler

bool theHandler::WriteHandler(const string &handler_command) {
    if (m_debug_1) cout << "sssssssssssssssssssssssssssssssssssssssssssssssssssss      theHandler::WriteHandler\n";
    bool status = true;
    if (m_debug_1) cout << getTimeStamp() << "curiWrite(\"" << handler_command << "\")\n";
    status = ctrl().curiWrite(handler_command, m_SpeaAccessName);
    if (!status) {
        m_ss_message << getTimeStamp() << "status write = " << status << "\n";
        PrintDebugMessage(m_ss_message.str(), m_msg_line_cnt);
    }
    _SLEEP_MSEC_(DEFAULT_DELAY);
    if (m_debug_1) cout << "eeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeee      theHandler::WriteHandler\n";
    return status;
} // WriteHandler

bool theHandler::ReadHandler(string &answer) {
    if (m_debug_1) cout << "sssssssssssssssssssssssssssssssssssssssssssssssssssss      theHandler::ReadHandler\n";
    
    bool   status;    
    answer = "";

    do {
        _SLEEP_MSEC_(m_read_delay);
        m_answer_cnt++;
        status = ctrl().curiRead(answer, m_SpeaAccessName);
        if (!status) {
            m_ss_message << getTimeStamp() << "status read  = " << status << ",  " << m_answer_cnt << "\n";
            PrintDebugMessage(m_ss_message.str(), m_msg_line_cnt);
            return false;
        }
        //_SLEEP_MSEC_(10);

        PrintQueryDebugMessage(answer, m_previous_answer, m_answer_cnt, status);
    } while (answer.empty());
    
    if (answer == "SHUTDOWN ") {
        m_HandlerShutdownFlag = true;
        m_ss_message << getTimeStamp() << "Handler Shutdown detected" << "\n";
        PrintDebugMessage(m_ss_message.str(), m_msg_line_cnt);
        ShutDownHandler();
    }
    
    if (m_debug_1) cout << getTimeStamp() << "|" << answer << "| " << m_answer_cnt << "\n";
    
    if (m_debug_1) cout << "eeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeee      theHandler::ReadHandler\n";
    return true;
} // ReadHandler

void theHandler::ShutDownHandler(void) {
    m_ss_message << "sssssssssssssssssssssssssssssssssssssssssssssssssssss      theHandler::ShutDownHandler\n";
    PrintDebugMessage(m_ss_message.str(), m_msg_line_cnt);
    
    string msg("");
    msg = msg + "Fatal Error occurred: unexpected 'SHUTDOWN' message received from handler\n";
    if (m_HandlerShutdownFlag){
        if (m_Force_End_Lot_If_HandlerShutdown) {  // token value
            msg = msg + "End of Lot will be forced\n";
            msg = msg + "'Unload' / 'Load' Test Program\n";
            msg = msg + "Setup the Handler ready to test\n";
        } else {
            msg = msg + "To recover do these steps:\n";
            msg = msg + "No action required on Tester.\n";
            msg = msg + "Fix any issues on handler and restart handler.\n";
            msg = msg + "Tester / Handler will be synchronized automatically.\n";
            msg = msg + "As soon as handler is ready, press handler 'START' Button\n";
            msg = msg + "It may take a while until the handler's 'START' Button is enabled\n";
        }
    }   
    
    m_ss_message << getTimeStamp() << msg;
    PrintDebugMessage(m_ss_message.str(), m_msg_line_cnt);

    ctrl().sendCuriMessage("Error", msg);
    
    m_ss_message << "eeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeee      theHandler::ShutDownHandler\n";
    PrintDebugMessage(m_ss_message.str(), m_msg_line_cnt);    
}

/**
 * \brief Prints the numbers of queries until the expected answer was received 
 * void theHandler::PrintQueryDebugMessage
 * this function is called from function QueryHandler only
 * The function compares the previous_answer with actual answer.
 * If it differs then is prints the new answer and the numbers of queries (query_cnt) until the answer from the handler changed 
 * \par[in] answer string     The answer fro the current command or query string
 * \par[in] previous_answer   The answer fro a previous write command string
 * \par[in] query_cnt         The numbers of queries int
 * \par[in] status            The read status bool of the TCP/IP IF,) should be 1 otherwise the reading failed 
 * \par Example:
 * \code
 * Debug Print example 
 * 2018-11-09-09:59:48:do|NO ACTION| 1  // after a writing a command the first answer came with first reading (NO ACTION)
 * 2018-11-09-09:59:49:do|ACK| 12       // query another 10 times we got "NO ACTION"
 * 2018-11-09-09:59:49:|ACK| 12         // with the 12th query we got the expected answer "ACK"
 * \endcode
 */
void theHandler::PrintQueryDebugMessage(const string &answer, string &previous_answer, const int query_cnt, bool status) {
    if (!m_debug) return;
    if (!status) return;
    
    if (answer != previous_answer) {
        stringstream ss_message("");
        ss_message << getTimeStamp() << "do|" << answer << "| " << query_cnt << "\n";
        PrintDebugMessage(ss_message.str(), m_msg_line_cnt);
    //    cout << getTimeStamp() << "do|" << answer << "| " << query_cnt << "\n";
        previous_answer = answer;
    } 
} // PrintQueryDebugMessage

void theHandler::PrintDebugMessage(const string &message, int &msg_line_cnt) {
    if (!m_debug) return;
    cout << message;
    if(msg_line_cnt == 0) {
        stringstream file_name("");
        file_name << "/tmp/" << getTimeStamp() << "spea_h3580.log";
        m_CURI_DebugFile.open(file_name.str().c_str(), ios::app);
    }

    m_CURI_DebugFile << message;
    msg_line_cnt++;
    if (msg_line_cnt == 50000) {
        msg_line_cnt = 0;
        m_CURI_DebugFile.close();
    }
    m_ss_message.str("");
} // PrintDebugMessage

/**
 * \brief Split a string in a vector of strings.
 *
 * This version splits the input string an ony of the delimiter characters.<br>
 * No character filtering takes place.
 * \param[in]   SplitString    The input string
 * \param[out]  Tokens         The output vector containing the split string
 * \param[in]   Delimiters     The list of charcaters to split the string
 * \retval      Size           The size of the output vector
 * \par   Example:
 * \code
 *
 * string line = "aaa,bbb;ccc";
 * vector<string> m_typeArray;
 * uSYSTEM.Tokenize(line, m_typeArray, ",;");
 *
 * \endcode
*/
unsigned int theHandler::Tokenize(const string& SplitString, vector<string>& Tokens, const string& Delimiters)
{
    char * split_str  = new char[SplitString.length()+1];
    char * delimiters = new char[Delimiters.length()+1];
    char * ptr;

    Tokens.clear();
    strcpy (split_str,  (string(SplitString).c_str()));
    strcpy (delimiters, (string(Delimiters).c_str()));

    ptr = strtok(split_str, delimiters);
    while (ptr != NULL) {
        Tokens.push_back(string(ptr));
        ptr = strtok(NULL, delimiters);
    }
   return(Tokens.size());
} // End Tokenize1()

string theHandler::getTimeStamp(void) {
    timeval curTime;
    _GETTIMEOFDAY_(&curTime, NULL);
    int milli = curTime.tv_usec / 1000;
    char buffer [80];
    strftime(buffer, 80, "%Y-%m-%d_%H.%M.%S", localtime(&curTime.tv_sec));
    char currentTime[84] = "";
    sprintf(currentTime, "%s.%03d", buffer, milli);
    string CurrentTime(currentTime);
    CurrentTime.append("_");
    return CurrentTime; 
} // getTimeStamp
