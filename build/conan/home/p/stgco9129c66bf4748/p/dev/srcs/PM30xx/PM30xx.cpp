/*!
 * \addtogroup PM30xxDriver PM30xx
 * \ingroup curiEquipModules
 *
 * \section curiPM30xxDriver PM30xx Module
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH>Communication Layer<TH>Mapping
 * <TR><TD>\ref curiNiGpibComms <TD>No
 * </TABLE><br>
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">PM30xx Specific Settings
 * <TR><TH>Setting Token<th>Type</th><TH>Default Value<TH colspan="2">Description
 * <tr><td>Sites Supported</td><td>long</td><td>2</td><td>Default sites supported.</td></tr>
 * </TABLE>
 *
 * \sa \ref curiAllEquipSettings
 *
 * \par Example Configuration File Entry
 *
 * \code  
    <Equipment EquipmentName="PM3050 2" Library="PM30xx">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="1"/>
        </CommunicationsList>
        <Settings>
            <stringSetting token="Sites Supported" value="2"/>
        </Settings>
    </Equipment>
 * \endcode
 *
 */

#include "curi_logging.h"

using namespace curi;
 
#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>
#include <cmos_curi_barcode.h>

#define SRQ_VALID  0x40
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

class theHandler : public curi::plugins::equipment {
	bool m_autoStart;
	bool m_BinTypeIsHardBin;
	int32_t m_HandlerMaxSites;
	std::string m_binStrTemplate;
	SUBSTRATE_TYPE m_substratetype;
	Logger *m_logger;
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
//////////////////////////////////////////////////////////////////////////

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& ctrl) 
{
	theHandler *handler = new theHandler(ctrl, "PM30xx", "1.0");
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
    m_logger(createLogger(cCtrl))
{
    driverID(name);
    driverRevision(rev);
    m_autoStart = false; 

    m_BinTypeIsHardBin = true; 
    m_HandlerMaxSites = 8;
    m_binStrTemplate = "EOT/Bins=";
    m_substratetype = SUBSTRATETYPE_TRAY;
}

//////////////////////////////////////////////////////////////////////////

bool theHandler::InitEquipment(void)
{
    Tokens tokens;
    std::string reply("");	
    if (!ctrl().getB("AutoStart", m_autoStart)) 
        m_autoStart = false;  //manual did not specify How to AutoStart.

    if (ctrl().getS("BIN_TYPE", reply)) {
        if (_STRNICMP_("SOFT", reply.c_str()) == 0) m_BinTypeIsHardBin = false;
    }
    CURI_LONG tempHandlerMaxSites = m_HandlerMaxSites;
    if (!ctrl().getL("Sites Supported", tempHandlerMaxSites))
        m_HandlerMaxSites = 8;
    else m_HandlerMaxSites = tempHandlerMaxSites;

    ctrl().sitesSupported(m_HandlerMaxSites);

    tokens.push_back("OUT:TRUE");
    m_logger->log(tokens);
    return true;
}
//////////////////////////////////////////////////////////////////////////

bool theHandler::StartAutoTest(void)
{
    Tokens tokens;

    static bool l_UseRemoteSet = false;
    if(ctrl().getB("Use Remote Start", l_UseRemoteSet)){
        if(l_UseRemoteSet){
            std::string errStr("Use Remote Start is not supported by this driver.\n");
            errStr += "Disable the setting by making it a comment or set it to false.";
            ctrl().sendCuriMessage("ERROR",errStr);
       }
    }

	// This is called each time the start button on front panel is pressed.
    std::string reply("");
    if (!ctrl().curiQuery("*IDN?", reply)) {
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;
    }

    ctrl().mapSubstrateType(m_substratetype);
    
    // set the Robot ID if available.
    std::string l_reply("");
    std::string l_cmd("");
    if (ctrl().getS("RobotIDCommand", l_cmd)) {
	ctrl().curiQuery(l_cmd, l_reply);
	ctrl().setS("RobotID", l_reply);
	tokens.push_back("OUT:" + l_reply + ":" + l_cmd);
	m_logger->log(tokens);
    }

    tokens.push_back("OUT:TRUE");
    m_logger->log(tokens);
    return true;
}


//////////////////////////////////////////////////////////////////////////

bool theHandler::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
{
    Tokens tokens;
/*
	long l_spoll = 0;

	if (!ctrl().directCommand("SERIAL_POLL", l_spoll)) return false;
	if ((l_spoll & SRQ_VALID) != SRQ_VALID) return false;
*/
    std::string SOT_reply("");
	std::string SOT_seperator(",");
	std::string SOT_token("");	
	
	std::string key1("Sites=");
	std::string key2("Heads=");	
	
    if (!ctrl().curiRead(SOT_reply)) {
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;
    }
	
    if (_STRNICMP_("SOT", SOT_reply.c_str()) != 0) {
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;
    }

	// Example 1: SOT/Sites=1,2,4/Heads=11,15<CR><LF>	
	// This command will NOT be sent until parts are physically plunged into the test sockets.  
	// so if sent, there definitely have some number(s) behind "Sites="

    size_t found1 = SOT_reply.find(key1);
    size_t found2 = SOT_reply.find(key2);
	
    if (found1==std::string::npos || found2==std::string::npos ) {
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;
    }
	
	//if can come here, definitely got valid SOT signal
	
	std::string SOT_reply_sub = SOT_reply.substr (found1+ key1.length(), found2-found1-key1.length()-1); 
	//extract "1,2,4" from above example, -1 to skip the '/' before "Heads=".

    size_t prev_pos = 0;
    size_t pos = 0;

    pos = SOT_reply_sub.find_first_of(SOT_seperator, pos);
    std::vector<uint32_t> l_allSites;
 
	while (pos != std::string::npos)
    {
        SOT_token = SOT_reply_sub.substr(prev_pos, pos - prev_pos); 
        activeDuts[atoi(SOT_token.c_str())-1]=1;  //handler 1 based, tester 0-based
        l_allSites.push_back(atoi(SOT_token.c_str())-1);
        pos++;
        prev_pos = pos;
        pos = SOT_reply_sub.find_first_of(SOT_seperator, pos);
    }
        
	SOT_token = SOT_reply_sub.substr(prev_pos); //could be last site; or the whole SOT info only got one site;
	activeDuts[atoi(SOT_token.c_str())-1]=1;
        l_allSites.push_back(atoi(SOT_token.c_str())-1);
	evt = START_DEVICE;
        getBarcodeHelper().process2DID(l_allSites);
        tokens.push_back("OUT:TRUE");
        m_logger->log(tokens);
	return true;	
}

//////////////////////////////////////////////////////////////////////////

bool theHandler::BinOut(const binInfoArray& binMap)
{
	Tokens tokens;
	std::string l_binning = m_binStrTemplate;
    binInfoArray::const_iterator binIter;
	
	int32_t bin;
	int32_t sn;
	int32_t pre_sn=0;
	int32_t tmp_sn=0;
	char binBuffer[8];
    
	for (binIter = binMap.begin(); binIter != binMap.end(); binIter++) {
        bin = (m_BinTypeIsHardBin ? binIter->second.hardBin : binIter->second.softBin);
        sn = binIter->second.siteNumber;
        sprintf(binBuffer,"%d,",bin);

        for (tmp_sn=pre_sn+1;tmp_sn<sn;tmp_sn++){ //fill up not-adjacent active sites with "0,"
            l_binning += "0,";
        }
	    
        l_binning += binBuffer; //take note, "+ =" not same "+=", former one give error
        pre_sn=sn;
    }

    for (tmp_sn=pre_sn+1;tmp_sn<m_HandlerMaxSites;tmp_sn++){ //fill up not-adjacent 'active/tested" sites with "0,"
        l_binning += "0,";
    } 
	
    l_binning.erase(l_binning.end()-1); //erase the last ',' , not required as per manual.
    if (!ctrl().curiWrite(l_binning)) {
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
	return false; 
    }
 
    tokens.push_back("OUT:TRUE");
    m_logger->log(tokens);
    return true;
}
