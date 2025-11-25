/*!
 * \addtogroup MT_InStripDriver MT_InStrip
 * \ingroup curiEquipModules
 *
 * \section curiMT_InStripDriver MT_InStrip Module
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH>Communication Layer<TH>Mapping
 * <TR><TD>\ref curiNiGpibComms <TD>Yes
 * </TABLE><br>
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">MT_InStrip Specific Settings
 * <TR><TH>Setting Token<th>Type</th><TH>Default Value<TH colspan="2">Description
 * <tr><td>Sites Supported</td><td>long</td><td>216</td><td>Default sites supported.</td></tr>
 * <tr><td>Check_Flip_Angle</td><td>bool</td><td>FALSE</td><td>Set to False</td></tr>
 * <tr><td>Tester_Start_Lot</td><td>bool</td><td>FALSE</td><td>Tester Start Lot</td></tr>
 * <tr><td>Work_With_Host</td><td>bool</td><td>FALSE</td><td>Work With Host</td></tr>
 * <tr><td>DisableGAA</td><td>bool</td><td>FALSE</td><td>When set to TRUE, the "GAA?" will not be sent to the handler.</td></tr>
 * <tr><td>CO?</td><td>string</td><td>""</td><td>Multi sites Coordinates</td></tr>
 * <tr><td>Send GAA</td><td>string</td><td>""</td><td>Command from Test Program to query the robot. The return value of the command is not used.</td></tr>
 * <tr><td>GAA</td><td>string</td><td>""</td><td>String that will contain the reply of the "GAA?" command.</td></tr>
 * </TABLE>
 *
 * \sa \ref curiAllEquipSettings
 *
 * \par Example Configuration File Entry
 *
 * \code
    <Equipment EquipmentName="MT InStrip 3672 216" Library="MT_InStrip" MappingEquipment="TRUE">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="3" Default="True">
                <Settings>
                    <boolSetting token="PollOnQuery" value="FALSE"/>
                </Settings>
            </GPIB_IF>
         </CommunicationsList>
        <Settings>
            <stringSetting token="CO?" value="1,0,0;2,-1,0;3,-2,0;4,-3,0;5,-4,0;6,-5,0;7,-6,0;8,-7,0;9,-8,0;10,-9,0;11,-10,0;12,-11,0;13,-12,0;14,-13,0;15,-14,0;16,-15,0;17,-16,0;18,-17,0;19,-18,0;20,-19,0;21,-20,0;22,-21,0;23,-22,0;24,-23,0;25,-24,0;26,-25,0;27,-26,0;28,-27,0;29,-28,0;30,-29,0;31,-30,0;32,-31,0;33,-32,0;34,-33,0;35,-34,0;36,-35,0;37,0,-1;38,-1,-1;39,-2,-1;40,-3,-1;41,-4,-1;42,-5,-1;43,-6,-1;44,-7,-1;45,-8,-1;46,-9,-1;47,-10,-1;48,-11,-1;49,-12,-1;50,-13,-1;51,-14,-1;52,-15,-1;53,-16,-1;54,-17,-1;55,-18,-1;56,-19,-1;57,-20,-1;58,-21,-1;59,-22,-1;60,-23,-1;61,-24,-1;62,-25,-1;63,-26,-1;64,-27,-1;65,-28,-1;66,-29,-1;67,-30,-1;68,-31,-1;69,-32,-1;70,-33,-1;71,-34,-1;72,-35,-1;73,0,-2;74,-1,-2;75,-2,-2;76,-3,-2;77,-4,-2;78,-5,-2;79,-6,-2;80,-7,-2;81,-8,-2;82,-9,-2;83,-10,-2;84,-11,-2;85,-12,-2;86,-13,-2;87,-14,-2;88,-15,-2;89,-16,-2;90,-17,-2;91,-18,-2;92,-19,-2;93,-20,-2;94,-21,-2;95,-22,-2;96,-23,-2;97,-24,-2;98,-25,-2;99,-26,-2;100,-27,-2;101,-28,-2;102,-29,-2;103,-30,-2;104,-31,-2;105,-32,-2;106,-33,-2;107,-34,-2;108,-35,-2;109,0,-51;110,-1,-51;111,-2,-51;112,-3,-51;113,-4,-51;114,-5,-51;115,-6,-51;116,-7,-51;117,-8,-51;118,-9,-51;119,-10,-51;120,-11,-51;121,-12,-51;122,-13,-51;123,-14,-51;124,-15,-51;125,-16,-51;126,-17,-51;127,-18,-51;128,-19,-51;129,-20,-51;130,-21,-51;131,-22,-51;132,-23,-51;133,-24,-51;134,-25,-51;135,-26,-51;136,-27,-51;137,-28,-51;138,-29,-51;139,-30,-51;140,-31,-51;141,-32,-51;142,-33,-51;143,-34,-51;144,-35,-51;145,0,-52;146,-1,-52;147,-2,-52;148,-3,-52;149,-4,-52;150,-5,-52;151,-6,-52;152,-7,-52;153,-8,-52;154,-9,-52;155,-10,-52;156,-11,-52;157,-12,-52;158,-13,-52;159,-14,-52;160,-15,-52;161,-16,-52;162,-17,-52;163,-18,-52;164,-19,-52;165,-20,-52;166,-21,-52;167,-22,-52;168,-23,-52;169,-24,-52;170,-25,-52;171,-26,-52;172,-27,-52;173,-28,-52;174,-29,-52;175,-30,-52;176,-31,-52;177,-32,-52;178,-33,-52;179,-34,-52;180,-35,-52;181,0,-53;182,-1,-53;183,-2,-53;184,-3,-53;185,-4,-53;186,-5,-53;187,-6,-53;188,-7,-53;189,-8,-53;190,-9,-53;191,-10,-53;192,-11,-53;193,-12,-53;194,-13,-53;195,-14,-53;196,-15,-53;197,-16,-53;198,-17,-53;199,-18,-53;200,-19,-53;201,-20,-53;202,-21,-53;203,-22,-53;204,-23,-53;205,-24,-53;206,-25,-53;207,-26,-53;208,-27,-53;209,-28,-53;210,-29,-53;211,-30,-53;212,-31,-53;213,-32,-53;214,-33,-53;215,-34,-53;216,-35,-53"/>
            <stringSetting token="Sites Supported" value="216"/>
            <!--boolSetting token="Check_Flip_Angle" value="FALSE"/-->
            <boolSetting token="Tester_Start_Lot" value="FALSE"/> 
            <boolSetting token="Equipment Sets Lot ID" value="TRUE"/>
            <boolSetting token="Alpha Numeric Map ID" value="TRUE"/>
            <boolSetting token="Equipment Sets Map ID" value="TRUE"/>
            <boolSetting token="Work_With_Host" value="FALSE"/> 	    
            <boolSetting token="DisableGAA" value="FALSE"/> 	    
        </Settings>
    </Equipment>

    <Equipment EquipmentName="MT InStrip 3468 204" Library="MT_InStrip" MappingEquipment="TRUE">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="3" Default="True">
                <Settings>
                    <boolSetting token="PollOnQuery" value="FALSE"/>
                </Settings>
            </GPIB_IF>
         </CommunicationsList>
        <Settings>
            <stringSetting token="CO?" value="1,0,0;2,1,0;3,2,0;4,3,0;5,4,0;6,5,0;7,6,0;8,7,0;9,8,0;10,9,0;11,10,0;12,11,0;13,12,0;14,13,0;15,14,0;16,15,0;17,16,0;18,17,0;19,18,0;20,19,0;21,20,0;22,21,0;23,22,0;24,23,0;25,24,0;26,25,0;27,26,0;28,27,0;29,28,0;30,29,0;31,30,0;32,31,0;33,32,0;34,33,0;35,0,17;36,1,17;37,2,17;38,3,17;39,4,17;40,5,17;41,6,17;42,7,17;43,8,17;44,9,17;45,10,17;46,11,17;47,12,17;48,13,17;49,14,17;50,15,17;51,16,17;52,17,17;53,18,17;54,19,17;55,20,17;56,21,17;57,22,17;58,23,17;59,24,17;60,25,17;61,26,17;62,27,17;63,28,17;64,29,17;65,30,17;66,31,17;67,32,17;68,33,17;69,0,34;70,1,34;71,2,34;72,3,34;73,4,34;74,5,34;75,6,34;76,7,34;77,8,34;78,9,34;79,10,34;80,11,34;81,12,34;82,13,34;83,14,34;84,15,34;85,16,34;86,17,34;87,18,34;88,19,34;89,20,34;90,21,34;91,22,34;92,23,34;93,24,34;94,25,34;95,26,34;96,27,34;97,28,34;98,29,34;99,30,34;100,31,34;101,32,34;102,33,34;103,0,51;104,1,51;105,2,51;106,3,51;107,4,51;108,5,51;109,6,51;110,7,51;111,8,51;112,9,51;113,10,51;114,11,51;115,12,51;116,13,51;117,14,51;118,15,51;119,16,51;120,17,51;121,18,51;122,19,51;123,20,51;124,21,51;125,22,51;126,23,51;127,24,51;128,25,51;129,26,51;130,27,51;131,28,51;132,29,51;133,30,51;134,31,51;135,32,51;136,33,51;137,0,68;138,1,68;139,2,68;140,3,68;141,4,68;142,5,68;143,6,68;144,7,68;145,8,68;146,9,68;147,10,68;148,11,68;149,12,68;150,13,68;151,14,68;152,15,68;153,16,68;154,17,68;155,18,68;156,19,68;157,20,68;158,21,68;159,22,68;160,23,68;161,24,68;162,25,68;163,26,68;164,27,68;165,28,68;166,29,68;167,30,68;168,31,68;169,32,68;170,33,68;171,0,85;172,1,85;173,2,85;174,3,85;175,4,85;176,5,85;177,6,85;178,7,85;179,8,85;180,9,85;181,10,85;182,11,85;183,12,85;184,13,85;185,14,85;186,15,85;187,16,85;188,17,85;189,18,85;190,19,85;191,20,85;192,21,85;193,22,85;194,23,85;195,24,85;196,25,85;197,26,85;198,27,85;199,28,85;200,29,85;201,30,85;202,31,85;203,32,85;204,33,85"/>
            <stringSetting token="Sites Supported" value="204"/>
            <!--boolSetting token="Check_Flip_Angle" value="FALSE"/-->
            <boolSetting token="Tester_Start_Lot" value="FALSE"/> 
            <boolSetting token="Equipment Sets Lot ID" value="TRUE"/>
            <boolSetting token="Alpha Numeric Map ID" value="TRUE"/>
            <boolSetting token="Equipment Sets Map ID" value="TRUE"/>
            <boolSetting token="Work_With_Host" value="FALSE"/> 	    
            <boolSetting token="DisableGAA" value="FALSE"/> 	    
        </Settings>
    </Equipment>
 * \endcode
 *
 */

// platform must be first header for VS compilation to work
#include "cmos_curi_platform.h"
#include "cmos_curi_types.h"
#include "cmos_curi_equipment.h"
#include "cmos_PrecisionTimer.h"
#include <sstream>
#include <iostream>
#include <string>
#include <cmath>

#include "curi_logging.h"
#include <cmos_curi_barcode.h>

using namespace curi;
using namespace std;

#define SRQ_NEW_STRIP  0x01
#define SRQ_END_OF_LOT  0x02
#define SRQ_OFFLINE  0x04
#define SRQ_JAM  0x08
#define SRQ_REACH_TARGET_ANGEL  0x10
#define SRQ_VALID  0x40
#define SRQ_READY  0x80

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

class theHandler : public curi::plugins::equipment {
    bool m_autoStart;
    bool m_BinTypeIsHardBin;
    int32_t m_HandlerMaxSites;
    bool m_CheckFlipAngle;
    bool m_TestStartLot;  
    bool m_WorkWithHost; 
    bool m_DisableGAA;
    std::string m_binStrTemplate;
    std::string m_lotID_Unison;
    SUBSTRATE_TYPE m_substratetype;
    Logger *m_logger;
    bool m_useMapIDAsLotID;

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

        bool changeLot(std::string& lotID_Unison) {
            Tokens tokens;
            std::string reply("");	

    	    if(m_TestStartLot){

    		std::string l_mode="0";
    		if(!m_WorkWithHost) l_mode="1";
    		if (!ctrl().curiQuery("HOST?", reply)) { //get HOST?
                    tokens.push_back("OUT:FALSE");
                    m_logger->log(tokens);
		    return false;
		}
    		if( _STRNICMP_(l_mode.c_str(),reply.c_str())!=0){
    		    if (!ctrl().curiQuery("SETHOST "+l_mode, reply)) { //SETHOST if not as required
                        tokens.push_back("OUT:FALSE");
                        m_logger->log(tokens);
		        return false;
		    }
    		    if (_STRNICMP_("OK", reply.c_str()) != 0) {
                        tokens.push_back("OUT:FALSE");
                        m_logger->log(tokens);
		        return false;
		    }
    		}

    		std::string STARTLOT_cmd="STARTLOT "+lotID_Unison+",MY_DEVIC_ID,MY_BADGE_ID,2,1000,0";
    		if (m_WorkWithHost) STARTLOT_cmd = STARTLOT_cmd + ",PDE5X5"; //need "pde" if with host  

    		if (!ctrl().curiQuery("LOTID?", reply)) {
                    tokens.push_back("OUT:FALSE");
                    m_logger->log(tokens);
		    return false;
		}
    		if( lotID_Unison.compare(reply)== 0){ //Handler LOTID valid
    		    //std::cout << reply.c_str() << "==" << lotID_Unison.c_str() << std::endl;
    		}
    		else {
    		    //std::cout << reply << "!=" << lotID_Unison << std::endl;
    		    if( reply.compare("EOL")==0){	//Handler is waiting for LOTID
    			if (!ctrl().curiQuery(STARTLOT_cmd, reply)) {
                            tokens.push_back("OUT:FALSE");
                            m_logger->log(tokens);
		            return false;
		        }
    			if (_STRNICMP_("OK", reply.c_str()) != 0) {
                            tokens.push_back("OUT:FALSE");
                            m_logger->log(tokens);
		            return false;
		        }
    		    }
    		    else {					//Operator needs to unload current LOT
    			if (!ctrl().curiQuery("ENDLOT", reply)) {
                            tokens.push_back("OUT:FALSE");
                            m_logger->log(tokens);
		            return false;
		        }
    			if (_STRNICMP_("OK", reply.c_str()) != 0) {
                            tokens.push_back("OUT:FALSE");
                            m_logger->log(tokens);
		            return false;
		        }
    		    }
    		    
    		}//handler LOTID invalid

    	    }//m_TestStartLot

            tokens.push_back("OUT:TRUE");
            m_logger->log(tokens);
            return true;
        }


        bool onLotStart(std::string& lotID, CURI_LONG& lotNumber) {
            Tokens tokens;
            std::string reply("");	

            if (m_useMapIDAsLotID){
                if (!ctrl().curiQuery("CS?", reply)) {
                    tokens.push_back("OUT:FALSE");
                    m_logger->log(tokens);
                    return false;
                }
                reply=reply.substr(0,reply.find_first_of(","));
                lotID = reply;
            }
            else {
                if (!ctrl().curiQuery("LOTID?", reply)) {
                    tokens.push_back("OUT:FALSE");
                    m_logger->log(tokens);
	            return false;
	        }
                lotID = reply;
            }
	    std::stringstream ss;
	    ss << lotNumber;
            tokens.push_back("OUT:" + lotID + ":" + ss.str());
            m_logger->log(tokens);
            tokens.push_back("OUT:TRUE");
            m_logger->log(tokens);
            return true;
        }


        bool onMapStart(std::string& mapID, CURI_LONG& mapNumber) {
            Tokens tokens;
            std::string reply("CURI_DUMMY_MAPID");
            if (!ctrl().curiQuery("CS?", reply)) {
                tokens.push_back("OUT:FALSE");
                m_logger->log(tokens);
                return false;       
	    }
	    	
    	    reply=reply.substr(0,reply.find_first_of(","));	       
            mapID = reply;

            if (m_useMapIDAsLotID){
                ctrl().setS("equipLotID",mapID);
                tokens.push_back("OUT:equipLotID:"+mapID);
                m_logger->log(tokens);
            }

	    std::stringstream ss;
	    ss << mapNumber;
            tokens.push_back("OUT:" + mapID + ":" + ss.str());
            m_logger->log(tokens);
            tokens.push_back("OUT:TRUE");
            m_logger->log(tokens);
            return true;
        }

        bool onMapEnd(const std::string& mapID, CURI_LONG mapNumber) {    
            Tokens tokens;
            tokens.push_back("OUT:TRUE");
            m_logger->log(tokens);
            return true;
        }

        bool onLotEnd(const std::string& ID, CURI_LONG lotNumber) {
            Tokens tokens;
            tokens.push_back("OUT:TRUE");
            m_logger->log(tokens);
            return true;
        }

        std::string &removeChars(std::string &str) {
             size_t loc;
             for (loc = 0; loc < str.length(); loc++) {
                 bool clearChar = false;
                 if ((str[loc] < '0') || (str[loc] > '9')) clearChar = true;
                 if (('+' == str[loc]) || ('-' == str[loc])) clearChar = false;
                 if (clearChar) str[loc] = ' '; // remove chars
            }     
	    return str;
       }
	
};

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& ctrl) 
{
    theHandler *handler = new theHandler(ctrl, "MT_InStrip", "1.0");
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
    m_logger(createLogger(cCtrl))
{
    driverID(name);
    driverRevision(rev);
    m_autoStart = false; 
    m_BinTypeIsHardBin = true;
    m_HandlerMaxSites = 32;
    m_CheckFlipAngle=false;
    m_TestStartLot=false;
    m_WorkWithHost=true;
    m_DisableGAA = false;
    m_binStrTemplate="BINX ";
    m_substratetype = SUBSTRATETYPE_STRIP;
    m_useMapIDAsLotID = false;
}

//////////////////////////////////////////////////////////////////////////

bool theHandler::InitEquipment(void)
{
    Tokens tokens;
    std::string reply("");
    
    if (!ctrl().getB("AutoStart", m_autoStart)) 
        m_autoStart = false;

    if (!ctrl().getB("Check_Flip_Angle", m_CheckFlipAngle))
        m_CheckFlipAngle = false;

    if (!ctrl().getB("Tester_Start_Lot", m_TestStartLot))
        m_TestStartLot= false;
	
    if (!ctrl().getB("Work_With_Host",m_WorkWithHost ))
        m_WorkWithHost = true;	
    
    if (!ctrl().getB("DisableGAA",m_DisableGAA ))
        m_DisableGAA = false;	
    
    if (ctrl().getS("BIN_TYPE", reply)) {
        if (_STRNICMP_("SOFT", reply.c_str()) == 0) 
            m_BinTypeIsHardBin = false;
    }

    if (!ctrl().getB("Use Map ID as Lot ID",m_useMapIDAsLotID))
        m_useMapIDAsLotID = false;

    tokens.push_back("OUT:TRUE");
    m_logger->log(tokens);
    return true;
}
//////////////////////////////////////////////////////////////////////////

bool theHandler::StartAutoTest(void) 
{
    Tokens tokens;
	ctrl().setS("STATUS", "StartAutoTest");

    std::string reply("");
    std::string curiCO("");
    std::string handlerCO("");
    bool   bCuriCO  	= true;
    bool   bHandlerCO 	= true;

    static bool l_UseRemoteSet = false;
    if(ctrl().getB("Use Remote Start", l_UseRemoteSet)){
        if(l_UseRemoteSet){
            std::string errStr("Use Remote Start is not supported by this driver.\n");
            errStr += "Disable the setting by making it a comment or set it to false.";
            ctrl().sendCuriMessage("ERROR",errStr);
       }
    }

    ctrl().mapSubstrateType(m_substratetype);

    if (!ctrl().curiQuery("*IDN?", reply)) {
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;
    }
        
    if (!ctrl().curiQuery("VER_GPIB?", reply)) {
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;
    }
        
    if (!ctrl().curiQuery("STRIPDEF?", reply)) {
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;
    }

	ctrl().setS("GAA"	, "GAA from StartAutoTest");
		
    std::string STRIPDEF_maxsites="";
    size_t found1=reply.find(",",0);
    found1=found1+1;
    size_t found2=reply.find(",",found1);

    STRIPDEF_maxsites=reply.substr(found1,found2-found1);
    m_HandlerMaxSites=atoi(STRIPDEF_maxsites.c_str());
    ctrl().sitesSupported(m_HandlerMaxSites);

    ctrl().getS("lotID Unison OpTool",m_lotID_Unison);
    changeLot(m_lotID_Unison);
    
    if (!ctrl().getS("CO?", curiCO))
        bCuriCO = false;

    if (!ctrl().curiQuery("CO?", handlerCO))
    	bHandlerCO = false;

    if ( handlerCO.compare("COMMAND_NOT_DEFINED") == 0 )
    	bHandlerCO = false;

    if (bCuriCO && bHandlerCO){     	    	    	    	//if both found
        if ( curiCO.compare(handlerCO) == 0 ){
	    reply = bCuriCO;
	}
	else{
    	    ctrl().setAlarm("theHandler::StartAutoTest","Site Offset missmatch",0,true);
        }
    }
    
	if      (bCuriCO)	    reply = curiCO;
    else if (bHandlerCO)    reply = handlerCO;
    else{
    	ctrl().setAlarm("theHandler::StartAutoTest","Site Offset not defined",0,true);
    	_SLEEP_MSEC_(1);//wait 1ms
        tokens.push_back("OUT:TRUE");
        m_logger->log(tokens);
       	return true;
    }

    std::istringstream l_CoReplySs(removeChars(reply));
    #if (defined(WINDOWS_CURI))
    int idx = 0, xOff = 0, yOff = 0, zOff = 0;
    #else
    int32_t idx = 0, xOff = 0, yOff = 0, zOff = 0; 
    #endif
    while (idx <=  m_HandlerMaxSites && !l_CoReplySs.eof() ){
        l_CoReplySs >> idx;
        l_CoReplySs >> yOff;
        l_CoReplySs >> xOff;
	int32_t tempIdx = idx, tempYoff = yOff, tempXoff = xOff;
        ctrl().siteOffset(tempIdx -1, tempXoff, tempYoff, zOff);
    }
    #if (defined(WINDOWS_CURI))
    int xNumDie = abs(xOff)+1, yNumDie = abs(yOff)+1;
    #else
    int32_t xNumDie = abs(xOff)+1, yNumDie = abs(yOff)+1;
    #endif
    ctrl().mapNumDie(xNumDie, yNumDie);
	
    // set the Robot ID if available.
    std::string l_reply("");
    std::string l_cmd("");
    if (ctrl().getS("RobotIDCommand", l_cmd)) {
	ctrl().curiQuery(l_cmd, l_reply);
	ctrl().setS("RobotID", l_reply);
        tokens.push_back("OUT:" + l_reply);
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
	ctrl().setS("STATUS", "GetSitesReady");
    std::string reply("");
    CURI_LONG l_spoll = 0;


    if(m_TestStartLot){
    	std::string lotID_Unison="getS_lotID_Unison";
    	ctrl().getS("lotID Unison OpTool",lotID_Unison);
    	if( lotID_Unison.compare(m_lotID_Unison)!= 0){//Check if the unison LotID has changed
    	    m_lotID_Unison = lotID_Unison;
    	    changeLot(m_lotID_Unison);
    	}
    }

    if (!ctrl().directCommand("SERIAL_POLL", l_spoll)) {//wait for SRQ
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;
    }

    if ( !(l_spoll & SRQ_VALID) ){
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;//No devices to test
    }

    if ( (l_spoll & SRQ_OFFLINE) ){ 	    //Handler is STOPPED
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;//No devices to test
    }

    if ( (l_spoll & SRQ_JAM) ){     	    //Handler is in ERROR
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;//No devices to test
    }

    if (l_spoll & SRQ_END_OF_LOT){ //for normal production, handler will send SRQ when lot end x1xx xx1x
        evt = END_LOT;
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;//No devices to test
    }
    
    if ( !(l_spoll & SRQ_NEW_STRIP)){	    // END OF STRIP
        evt = END_MAP; 
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;//No devices to test
    }

    if ( !(l_spoll & SRQ_READY) ) { //Contact site is ready for test
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;//No devices to test
    }

    if (m_CheckFlipAngle && !(l_spoll & SRQ_REACH_TARGET_ANGEL)) {
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;//No devices to test
    }

    if (!ctrl().curiQuery("CS1?", reply)) {
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;//No devices to test
    }


    if (_STRNICMP_("NO STRIP",reply.c_str())==0|| reply.find(",0")!=std::string::npos) {
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;//No devices to test
    }

    if (m_DisableGAA == false) {
	std::string gaa_reply("");
	if (!ctrl().curiQuery("GAA?", gaa_reply)) {
            tokens.push_back("OUT:FALSE");
            m_logger->log(tokens);
	    return false;
	}
	ctrl().setS("GAA", gaa_reply);
    }

    reply=reply.substr(reply.find_first_of(";"));
    std::istringstream l_Cs1ReplySs(removeChars(reply));
    #if (defined(WINDOWS_CURI))
    int idx = 0, xcoord = 0, ycoord  = 0, firstX = 0, firstY = 0;
    #else
    int32_t idx = 0, xcoord = 0, ycoord  = 0, firstX = 0, firstY = 0;
    #endif
        
    std::vector<uint32_t> l_allSites;
    while(!l_Cs1ReplySs.eof()){
        l_Cs1ReplySs >> idx;
        l_Cs1ReplySs >> ycoord; 
        l_Cs1ReplySs >> xcoord;
        activeDuts[idx-1]=1;
        l_allSites.push_back(idx-1);
    }
    CURI_LONG temp0_x = 0, temp0_y = 0, temp0_z = 0;
    ctrl().getMapSiteCoOrds(0,temp0_x, temp0_y,temp0_z);
    CURI_LONG temp_x = 0, temp_y = 0, temp_z = 0;    
    ctrl().getMapSiteCoOrds(idx-1,temp_x, temp_y,temp_z);

    firstX = xcoord - (temp_x-temp0_x);
    firstY = ycoord - (temp_y-temp0_y);

    ctrl().mapSiteCoOrds(firstX, firstY);     

    //Double check the XY coords from CURI and HANDLER
    #if (defined(WINDOWS_CURI))
    int hdlr_x = 0, hdlr_y = 0;
    #else
    int32_t hdlr_x = 0, hdlr_y = 0;
    #endif
    CURI_LONG curi_x = 0, curi_y = 0, curi_z = 0;    
    std::istringstream l_Cs1CheckSs(reply);
    while(!l_Cs1CheckSs.eof()){
        l_Cs1CheckSs >> idx;
        l_Cs1CheckSs >> hdlr_y;
        l_Cs1CheckSs >> hdlr_x;
        ctrl().getMapSiteCoOrds(idx-1,curi_x, curi_y,curi_z);
	if ( (hdlr_x != curi_x) || (hdlr_y != curi_y) ){
            cout << "HDLR S:" << idx << " X:" << hdlr_x << " Y:" << hdlr_y << endl;
    	    cout << "CURI S:" << idx << " X:" << curi_x << " Y:" << curi_y << endl;
    	    char msgBuffer[256];
            sprintf(msgBuffer,"XY MISSMATCH: Site:%d HDLR:%d,%d CURI:%d,%d",idx,hdlr_x,hdlr_y,static_cast<int32_t>(curi_x),static_cast<int32_t>(curi_y));
	    string msgAlarm(msgBuffer);
	    ctrl().setAlarm("theHandler::getSitesRead",msgAlarm,0,true);
            tokens.push_back("OUT:FALSE");
            m_logger->log(tokens);
            return false;//No devices to test
	}
    }

	ctrl().setS("STATUS", "START_DEVICE");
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
	ctrl().setS("STATUS", "BinOut");

    std::string reply("");
    std::string l_binning = m_binStrTemplate;
    binInfoArray::const_iterator binIter;

    std::string send_bin_token = "";
    if (ctrl().getS("Send BIN or BINX", send_bin_token)) {
        if ( send_bin_token == "" ) {
			l_binning = "BINX ";
		}else{
			l_binning = "BIN ";
		}
    }
	ctrl().setS("Send BIN or BINX", "");

    int32_t bin;
    int32_t sn;
    int32_t pre_sn=-1;
    int32_t tmp_sn=0;
    char binBuffer[8];
    
    for (binIter = binMap.begin(); binIter != binMap.end(); binIter++) {
        bin = (m_BinTypeIsHardBin ? binIter->second.hardBin : binIter->second.softBin);
        sn = binIter->second.siteNumber;
        sprintf(binBuffer,"%d,",bin);
		
        for (tmp_sn=pre_sn+1;tmp_sn<sn;tmp_sn++){
            l_binning += "A,";
        }
        l_binning += binBuffer;
        pre_sn=sn;
    }

    for (tmp_sn=pre_sn+1;tmp_sn<m_HandlerMaxSites;tmp_sn++){
        l_binning += "A,";
    } 

    l_binning.erase(l_binning.end()-1);

    if (!ctrl().curiQuery(l_binning,reply)) {
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false; 
    }


    if (m_DisableGAA == false) {
	std::string send_gaa_token = "";
	if (ctrl().getS("Send GAA", send_gaa_token)) {
	    if ( send_gaa_token != "") {
		if (!ctrl().curiQuery(send_gaa_token,reply)) {
                    tokens.push_back("OUT:FALSE");
                    m_logger->log(tokens);
		    return false; 
		}
	    }
	}
	ctrl().setS("Send GAA", "");
    }

    tokens.push_back("OUT:TRUE");
    m_logger->log(tokens);
    return true;
}
