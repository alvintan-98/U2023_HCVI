/*!
 * \addtogroup EG_40xxDriver EG_40xx
 * \ingroup curiEquipModules
 *
 * \section curiEG_40xxDriver EG_40xx Module
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH>Communication Layer<TH>Mapping
 * <TR><TD>\ref curiNiGpibComms and \ref curiSerialComms <TD>Yes
 * </TABLE><br>
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">EG_40xx Specific Settings
 * <TR><TH>Setting Token<th>Type</th><TH>Default Value<TH>Description
 * <TR><TD>EG_SW_MODE                     <td>string</td><TD>eg40<TD colspan="2">Select between eg20, eg30 & eg40
 * <TR><TD>EG_PROBECARD_VERIFY            <td>bool</td><TD>FALSE<TD colspan="2">Verify site/info before allowing test start.
 * <TR><TD>EG_PROBECARD_STR               <td>string</td><TD>User defined<TD>If Verify is true, compare user string with value returned by "?$PCOF"
 * <tr><td>Get LotID</td>                 <td>string</td><td>""</td><td>Command to send to the prober to read the lot ID.</td></tr>
 * <tr><td>Get MapID</td>                 <td>string</td><td>""</td><td>Command to send to the prober to read the map ID or wafer scribe. If the "?W0" map ID command is substituted here, then the "?W0" command is only sent once, and the Lot ID is set to the value read for the map ID.</td></tr>
 * <tr><td>Get MapNumber</td>             <td>string</td><td>""</td><td>Command to send to the prober to read the map number.</td></tr>
 * <tr><td>Check Runtime Code in Init</td><td>bool</td><td>FALSE</td><td>Process reply from query "?R" to determine current probe status</td></tr>
 * <tr><td>Use ?R9 for runtime check</td> <td>bool</td><td>FALSE</td><td>Use ?R9 instead of ?R for prober status</td></tr>
 * <tr><td>Use ?WP</td>                   <td>bool</td><td>FALSE</td><td>If true, retrieves the wafer data.</td></tr>
 * <tr><td>Use ?S</td>                    <td>bool</td><td>TRUE</td><td>If true, retrieves the Z status.</td></tr>
 * <tr><td>Scan Temperature</td>          <td>long</td><td>FALSE</td><td>Reads the chuck temperature, places result into "Equipment Temperature".</td></tr>
 * <tr><td>Scan Z OverDrive</td>          <td>bool</td><td>FALSE</td><td>Reads the overdrive value, puts the results into "Equipment Overdrive".   </td></tr>
 * <tr><td>SP2 is Center Die</td>         <td>bool</td><td>FALSE</td><td>If true, put the results of SP2 into xCenter and yCenter.  </td></tr>
 * <tr><td>PC_ENABLE</td>         	  <td>bool</td><td>TRUE</td><td>If false, Pattern Complete Bit is set to 0 when SM15 command is sent.  </td></tr>
 * <tr><td>UseDieSizeUnit</td>            <td>string</td><td>imp</td><td>Setting to determine the Prober's die size unit.<br>
 *                                        "cm" - centimetre. <br>
 *                                        "mm" - millimetre. <br>
 *                                        "um" - micrometre. <br>
 *                                        "imp" - imperial units. </td></tr>
 * <tr><td>ReverseWaferAxes</td>          <td>bool</td><td>FALSE</td><td>If false, the driver will set the WCR POS_X and POS_Y direction according to the prober manual. Set this to true if you want the driver to set the WCR POS_X and POS_Y direction according to the old behaviour. </td></tr>
 * </TABLE>
 *
 * By default, the "?W0" query is sent to retrieve the wafer scribe. The
 * lot ID and map ID are parsed from the wafer scribe if possible. If not,
 * then internal logic in the driver sends other query commands to get
 * the lot ID and map ID.
 *
 * \sa \ref curiAllEquipSettings
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">Settings Retrieved from Robot
 * <TR><TH>Setting Token<th>Type</th><TH>Description
 * <tr><td>Wafer Scribe</td><td>string</td><td>Wafer Scribe</td></tr>
 * <tr><td>Device ID</td><td>string</td><td></td></tr>
 * <tr><td>Equipment Temperature</td><td>string</td><td></td></tr>
 * <tr><td>Equipment Setpoint Temperature</td><td>string</td><td></td></tr>
 * <tr><td>Equipment Setpoint Reached</td><td>string</td><td></td></tr>
 * <tr><td>Equipment Z OverDrive</td><td>string</td><td></td></tr>
 * <tr><td>xCenter</td><td>string</td><td></td></tr>
 * <tr><td>yCenter</td><td>string</td><td></td></tr>
 * </TABLE>
 *
 * \par Example Configuration File Entries
 *
 * \code
    <Equipment EquipmentName="Electroglas Series"  Library="EG_40xx" MappingEquipment="TRUE">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="5">
                <Settings>
                    <boolSetting token="PollOnQuery" value="TRUE"/>
                </Settings>
            </GPIB_IF>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin> 7</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <boolSetting token="Equipment Sets Lot ID" value="TRUE"/>
            <boolSetting token="Equipment Sets Map ID" value="TRUE"/>
            <boolSetting token="Equipment Sets SubLot ID" value="TRUE"/>
        </Settings>
    </Equipment>

    <Equipment EquipmentName="EG40xx Serial"  Library="EG_40xx" MappingEquipment="TRUE">
        <CommunicationsList>
            <RS232_IF>
                <Settings>
                    <!-- stringSetting token="Port" value="COM2"/ -->
                    <stringSetting token="BAUD" value="9600"/>
                    <stringSetting token="DataSize" value="8"/>
                    <stringSetting token="Termination" value="\r\n"/>
                    <!-- boolSetting token="RTS CTS" value="TRUE"/ -->
                    <!-- boolSetting token="STX ETX" value="FALSE"/ -->
                    <stringSetting token="Timeout" value="5000"/>
                    <stringSetting token="Read Before Write" value=">"/>
                    <boolSetting token="Block First Write" value="FALSE"/>
                </Settings>
            </RS232_IF>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin> 7</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <boolSetting token="Equipment Sets Lot ID" value="TRUE"/>
            <boolSetting token="Equipment Sets Map ID" value="TRUE"/>
            <boolSetting token="Equipment Sets SubLot ID" value="TRUE"/>
        </Settings>
    </Equipment>

    <Equipment EquipmentName="EG20xx GPIB"  Library="EG_40xx" MappingEquipment="TRUE">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="5">
                <Settings>
                    <boolSetting token="PollOnQuery" value="TRUE"/>
                </Settings>
            </GPIB_IF>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin> 7</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <stringSetting token="EG_SW_MODE" value="eg20"/>
            <boolSetting token="Equipment Sets Lot ID" value="TRUE"/>
            <boolSetting token="Equipment Sets Map ID" value="TRUE"/>
            <boolSetting token="Equipment Sets SubLot ID" value="TRUE"/>
        </Settings>
    </Equipment>

    <Equipment EquipmentName="EG20xx Serial"  Library="EG_40xx" MappingEquipment="TRUE">
        <CommunicationsList>
            <RS232_IF>
                <Settings>
                    <!-- stringSetting token="Port" value="COM2"/ -->
                    <stringSetting token="BAUD" value="9600"/>
                    <stringSetting token="DataSize" value="8"/>
                    <stringSetting token="Termination" value="\r\n"/>
                    <!-- boolSetting token="RTS CTS" value="TRUE"/ -->
                    <!-- boolSetting token="STX ETX" value="TRUE"/ -->
                    <stringSetting token="Timeout" value="5000"/>
                    <stringSetting token="Read Before Write" value=">"/>
                    <boolSetting token="Block First Write" value="FALSE"/>
                </Settings>
            </RS232_IF>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin> 7</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <stringSetting token="EG_SW_MODE" value="eg20"/>
            <boolSetting token="Equipment Sets Lot ID" value="TRUE"/>
            <boolSetting token="Equipment Sets Map ID" value="TRUE"/>
            <boolSetting token="Equipment Sets SubLot ID" value="TRUE"/>
        </Settings>
    </Equipment>

    <Equipment EquipmentName="SE Probe"  Library="EG_40xx" MappingEquipment="TRUE">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="6">
                <Settings>
                    <boolSetting token="PollOnQuery" value="TRUE"/>
                    <boolSetting token="RSQ On Read" value="TRUE"/>
                    <boolSetting token="Require RSQ" value="TRUE"/>
                </Settings>
            </GPIB_IF>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin> 999</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <boolSetting token="Equipment Sets Lot ID" value="TRUE"/>
            <boolSetting token="Equipment Sets Map ID" value="TRUE"/>
            <boolSetting token="Equipment Sets SubLot ID" value="TRUE"/>
            <boolSetting token="Scan Temperature" value="FALSE"/>
            <boolSetting token="Check Runtime Code in Init" value="TRUE"/>
            <boolSetting token="Use ?R9 for runtime check" value="TRUE"/>
            <boolSetting token="Use ?WP" value="TRUE"/>
            <boolSetting token="Use ?S" value="FALSE"/>
        </Settings>
    </Equipment>

    <Equipment EquipmentName="SE Serial"  Library="EG_40xx" MappingEquipment="TRUE">
        <CommunicationsList>
            <RS232_IF>
                <Settings>
                    <!-- stringSetting token="Port" value="COM2"/ -->
                    <stringSetting token="BAUD" value="9600"/>
                    <stringSetting token="DataSize" value="8"/>
                    <stringSetting token="Termination" value="\r\n"/>
                    <!-- boolSetting token="RTS CTS" value="TRUE"/ -->
                    <!-- boolSetting token="STX ETX" value="TRUE"/ -->
                    <!-- stringSetting token="Timeout" value="100"/ -->
                    <stringSetting token="Read Before Write" value=">"/>
                    <boolSetting token="Block First Write" value="FALSE"/>
                </Settings>
            </RS232_IF>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin> 999</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <boolSetting token="Equipment Sets Lot ID" value="TRUE"/>
            <boolSetting token="Equipment Sets Map ID" value="TRUE"/>
            <boolSetting token="Equipment Sets SubLot ID" value="TRUE"/>
            <boolSetting token="Scan Temperature" value="FALSE"/>
            <boolSetting token="Check Runtime Code in Init" value="TRUE"/>
            <boolSetting token="Use ?R9 for runtime check" value="TRUE"/>
            <boolSetting token="Use ?WP" value="TRUE"/>
            <boolSetting token="Use ?S" value="FALSE"/>
        </Settings>
    </Equipment>

    <Equipment EquipmentName="EG2001 GPIB"  Library="EG_40xx" MappingEquipment="TRUE">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="1">
                <Settings>
                    <boolSetting token="PollOnQuery" value="TRUE"/>
                </Settings>
            </GPIB_IF>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin> 7</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <stringSetting token="EG_SW_MODE" value="eg20"/>
            <boolSetting token="Equipment Sets Lot ID" value="TRUE"/>
            <boolSetting token="Equipment Sets Map ID" value="TRUE"/>
            <boolSetting token="Equipment Sets SubLot ID" value="TRUE"/>
        </Settings>
    </Equipment>
    
    <Equipment EquipmentName="EG4080 GPIB"  Library="EG_40xx" MappingEquipment="TRUE">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="1">
                <Settings>
                    <boolSetting token="PollOnQuery" value="TRUE"/>
                </Settings>
            </GPIB_IF>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin> 7</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <boolSetting token="Equipment Sets Lot ID" value="TRUE"/>
            <boolSetting token="Equipment Sets Map ID" value="TRUE"/>
            <boolSetting token="Equipment Sets SubLot ID" value="TRUE"/>
        </Settings>
    </Equipment>
    
    <Equipment EquipmentName="EG4080 GPIB OCR"  Library="EG_40xx" MappingEquipment="TRUE">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="1">
                <Settings>
                    <boolSetting token="PollOnQuery" value="TRUE"/>
                </Settings>
            </GPIB_IF>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin> 7</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <boolSetting token="Equipment Sets Lot ID" value="TRUE"/>
            <boolSetting token="Equipment Sets Map ID" value="TRUE"/>
            <boolSetting token="Equipment Sets SubLot ID" value="TRUE"/>
        </Settings>
    </Equipment>    
     
    <Equipment EquipmentName="EG4080 GPIB OCR WAFERID"  Library="EG_40xx" MappingEquipment="TRUE">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="1">
                <Settings>
                    <boolSetting token="PollOnQuery" value="TRUE"/>
                </Settings>
            </GPIB_IF>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin> 7</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <boolSetting token="Equipment Sets Lot ID" value="TRUE"/>
            <boolSetting token="Equipment Sets Map ID" value="TRUE"/>
            <boolSetting token="Equipment Sets SubLot ID" value="TRUE"/>
        </Settings>
    </Equipment>    
     
    <Equipment EquipmentName="EG4080 SSP GPIB"  Library="EG_40xx" MappingEquipment="TRUE">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="1">
                <Settings>
                    <boolSetting token="PollOnQuery" value="TRUE"/>
                </Settings>
            </GPIB_IF>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin> 7</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <boolSetting token="Equipment Sets Lot ID" value="TRUE"/>
            <boolSetting token="Equipment Sets Map ID" value="TRUE"/>
            <boolSetting token="Equipment Sets SubLot ID" value="TRUE"/>
        </Settings>
    </Equipment>    
 * \endcode
 *
 */
 
// EG_40xx.cpp : Defines the initialization routines for the DLL.
//

#ifdef KALOS_KPH_MODE


#define _ENABLE_DIRECT_GPIB_SUPPORT_
#include <kph.h>
#define SRQ_VALID   0x40



DEV_EVENT eg_check_ts(int numDuts, int *activeDuts);

int eg_parse_position(char *xyStr);
int eg_parse_onWafer(int numDuts, int *activeSites, char *onWaf);

int eg_GetCurrentWafer(void);
char *eg_GetCurrentWaferID(char *buf);
void eg_clearGPIB_buffer(void);

int egRead(char *buf, int bufLen);
int egWrite(const char *cmd);
int egQuery(const char *cmd, char *reply, int len);

static bool checkAfterInit = false;
static bool eg2001Mode = false;
static bool m_needFullClear = true;
static bool m_useR9 = false;
static bool m_binHardBin = true;
std::string m_buffered_ts("");
std::string m_getLotIDCmd("");
std::string m_getMapIDCmd("");
std::string m_getMapNumCmd("");

#else // (!defined(CMOS_CURI_EXPORTS) && (defined(WIN32) || defined(_WINDOWS)))

#include <kph2curi_helper.h>
#include <iostream>
#include "curi_logging.h"
#include <cmos_curi_barcode.h>

using namespace curi;

#define kph_initialize    theHandler::kph_init
#define kph_start         theHandler::kph_go
#define kph_DevReady      theHandler::kph_isReady
#define kph_SendBinInfo   theHandler::kph_binOut

#define eg_check_ts       theHandler::h_parse_ts
#define eg_parse_position theHandler::h_parse_position
#define eg_parse_onWafer  theHandler::h_parse_onWafer

// Must add these to the callbacks.
#define eg_GetCurrentWafer    theHandler::GetCurrentWaferNumber
#define eg_GetCurrentWaferID    theHandler::GetCurrentWaferID
#define full_eg_clearGPIB_buffer    theHandler::h_clearBuf
#define eg_clearGPIB_buffer   theHandler::h_clearBuf2
#define egWrite			  theHandler::localWrite
#define egRead			  theHandler::localRead
#define egQuery			  theHandler::localQuery

// The following functions are made no-ops and will be handled in configuration settings.
#define  eg_configGpib    0

#define ia_set_if_config_func(a) {}
#define ia_set_GetCurrentWafer_func(a) {}
#define ia_set_GetCurrentWaferID_func(a) {}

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

class theHandler : public kph_helper {
	char m_idBuffer[1024];
	std::string m_lotID;
	int32_t m_waferNumber;
	bool m_haveWaferNumber;
	bool m_isEow;
	bool eg2001Mode;
	bool checkAfterInit;
	bool m_needFullClear;
	bool m_useR9;
	std::string m_buffered_ts;
	std::string m_getLotIDCmd;
	std::string m_getMapIDCmd;
	std::string m_getMapNumCmd;
	bool m_binHardBin;
	bool m_EnablePC;
	double m_conversion;
	bool m_ReverseAxes;
	bool m_spoll_only_reached;
	SUBSTRATE_TYPE m_substratetype;
        bool m_inWafer;
        bool m_needStartWaferWork;
	Logger *m_logger;
        bool m_useMapIDAsLotID;

	std::string& ph_set_lotName(char *lotID) { m_lotID = lotID; return m_lotID; }
	bool ph_EOW(void) {return m_isEow; }

	DEV_EVENT h_parse_ts(int numDuts, int *activeDuts);
	int h_parse_position(char *xyStr);
	int h_parse_onWafer(int numDuts, int *activeSites, char *onWaf);

public:
	theHandler(curi::plugins::equipment_controller& ctrl, const std::string& name, const std::string& rev) : kph_helper(ctrl, name, rev)
																										   ,  m_logger(createLogger(ctrl))
	{ 
		m_buffered_ts = "";
		m_idBuffer[0] = '\0'; 
		m_isEow = false;
		m_lotID = "UnknownLot";
		eg2001Mode = false;
		checkAfterInit = false;
		m_waferNumber = 0;
		m_haveWaferNumber = false;
		m_needFullClear = true;
		m_useR9 = false;
		m_binHardBin = true;
		m_getLotIDCmd = "";
		m_getMapIDCmd = "";
		m_getMapNumCmd = "";
		m_EnablePC = true;
		m_conversion = 25.4;
		m_ReverseAxes = false;
		m_spoll_only_reached = false;
		m_substratetype = SUBSTRATETYPE_WAFER;
                m_inWafer = false;
                m_needStartWaferWork = false; 

		std::string equipment_name("");
		bool enable_logging(false);
		ctrl.getB("CURI Logging", enable_logging);
		ctrl.getS("Validated Equipment Name", equipment_name);
		m_logger = new Logger(enable_logging, equipment_name);
                m_useMapIDAsLotID = false;
	}

	~theHandler() {
		if (m_logger != NULL)
			delete m_logger;
	}

	kph_return kph_init(void);
	kph_return kph_go(void);
	kph_DevEvent kph_isReady(int numDuts, int *activeDuts);
	kph_return kph_binOut(int nDuts, int *activeDuts, int *isPass, int *hardBin, int *softBin);

	int GetCurrentWaferNumber(void);
	char *GetCurrentWaferID(char *buf);

	//    int connectDevice(void);
	//    int disconnectDevice(void);

	void h_clearBuf(void);
	void h_clearBuf2(void);

	int localWrite(const char *cmd);
	int localRead(char *buf, int bufLen);
	int localQuery(const char *cmd, char *reply, int len);

	// bool getFirstSiteCoOrdinates(long& x, long& y, long& z);

        bool onLotStart(std::string& lotID, CURI_LONG& lotNumber) {
            Tokens tokens;
            std::string reply("");
            
            bool l_haveScribe = false;
            if (m_useMapIDAsLotID) {
                if (m_getMapIDCmd.length() > 0) {
                        ctrl().curiQuery(m_getMapIDCmd, lotID);
                        if (_STRNICMP_("?W0", m_getMapIDCmd.c_str()) == 0) {
                            ctrl().setS("Wafer Scribe", lotID); 
                            l_haveScribe = true;
                        }
                } else {
                    ctrl().curiQuery("?W0", lotID);
                    ctrl().setS("Wafer Scribe", lotID);
                    l_haveScribe = true; 
                }
            } 
            else {
                if (m_getLotIDCmd.length() > 0) { 
                    ctrl().curiQuery(m_getLotIDCmd, lotID); 
                    m_lotID = lotID;

                    if (_STRNICMP_("?W0", m_getLotIDCmd.c_str()) == 0) {
                        // This is the Wafer Scribe command, so set that variable.
                        ctrl().setS("Wafer Scribe", lotID);
                        l_haveScribe = true;
                    }
                } 
                else {
                    ctrl().curiQuery("?W2", m_lotID);
                    if (m_lotID.length() < 1) m_lotID = lotID;
                    else lotID = m_lotID;
                }
            }
            ctrl().curiQuery("?W3", reply);
            if (1 == sscanf(reply.c_str(), "%d", &m_waferNumber)) {
                lotNumber = m_waferNumber;
                m_haveWaferNumber = true;
            }
            else m_waferNumber = lotNumber;

            // Lets grab the device ID for the moment, will deal with the logic
            // later.
            reply = "";
            ctrl().curiQuery("?W1", reply);
            if (reply.length() > 0) ctrl().setS("Device ID", reply);
            if (!l_haveScribe) {
                reply = "";
                ctrl().curiQuery("?W0", reply);
                ctrl().setS("Wafer Scribe", reply);
            }

            // Lets ask for the temperature and see what happens.
            bool l_scanTemp = false;
            ctrl().getB("Scan Temperature", l_scanTemp);
            if (l_scanTemp) {
                char buffer[256];
                memset(buffer, 0, sizeof(buffer));
                reply = "";
                ctrl().curiQuery("?A0", reply);
                if (reply.length() > 0) {
                    ctrl().setS("Equipment Temperature", reply.substr(2, std::string::npos));
                }

                reply = "";
                ctrl().curiQuery("?A1", reply);
                std::string tStr("");
                if (reply.length() > 0) {
                    ctrl().setS("Equipment Setpoint Temperature", reply.substr(2, std::string::npos));
                }

                reply = "";
                ctrl().curiQuery("*?A", reply);
                if (reply.length() > 0) {
                    ctrl().setS("Equipment Setpoint Reached", reply.substr(2, std::string::npos));
                }

            }
            l_scanTemp = false;
            ctrl().getB("Scan Z OverDrive", l_scanTemp);
            if (l_scanTemp) {
                reply = "";
                ctrl().curiQuery("?SP5", reply);
                if (reply.length() > 0) {
                    ctrl().setS("Equipment Z OverDrive", reply.substr(4, std::string::npos));
                }
            }

            // Bypassing parsing functions on CURI driver and using
            // ?w[n] command instead.
            //		GetCurrentWaferID(m_idBuffer);
            //		lotNumber = GetCurrentWaferNumber();
            m_logger->log(tokens);
            return true;
        }

        bool onSubLotStart(std::string& subLotID, CURI_LONG& subLotNumber) {
			Tokens tokens;
            if (!m_haveWaferNumber) {
                std::string cmd("?W3");
				if (m_getMapNumCmd.length() > 0) cmd = m_getMapNumCmd;
				std::string reply("");
				ctrl().curiQuery(cmd, reply);
				if (1 == sscanf(reply.c_str(), "%d", &m_waferNumber)) {
					subLotNumber = m_waferNumber;
                    m_haveWaferNumber = true;
				}
                else {
					tokens.push_back("wafer number format not recognized");
					tokens.push_back("OUT:FALSE");
					m_logger->log(tokens);
					return false;
				}
            }
	    	else subLotNumber = m_waferNumber;
			
			char buf[256];
			sprintf(buf, "%02" _CURI_STRINGIFY_(_CURI_LONG_FS_) , subLotNumber);
			subLotID = buf;
			tokens.push_back(std::string("sub-lot ID:") + subLotID);
			tokens.push_back("OUT:TRUE");
			m_logger->log(tokens);
			return true;
        }


	bool onMapStart(std::string& mapID, CURI_LONG& mapNumber) {
		Tokens tokens;
		std::string l_scribe("");
                bool l_haveScribe = false;
		if (m_getMapIDCmd.length() > 0) {
			ctrl().curiQuery(m_getMapIDCmd, mapID);
			if (_STRNICMP_("?W0", m_getMapIDCmd.c_str()) == 0) {
                            l_scribe = mapID;
                            l_haveScribe = true;
                        }
		}

		if (!l_haveScribe) ctrl().curiQuery("?W0", l_scribe);
		ctrl().setS("Wafer Scribe", l_scribe);
                if (m_useMapIDAsLotID) {
                    ctrl().setS("equipLotID", l_scribe);
                    tokens.push_back("OUT:equipLotID:"+l_scribe);
                    m_logger->log(tokens);
                }

		if (m_getMapNumCmd.length() > 0) {
			std::string reply("");
			ctrl().curiQuery(m_getMapNumCmd, reply);
			if (1 == sscanf(reply.c_str(), "%d", &m_waferNumber)) {
				mapNumber = m_waferNumber;
			}
		}
		else {
			if (m_haveWaferNumber) {
				char buffer[256];
				memset(buffer, 0, sizeof(buffer));
				sprintf(buffer, "%d", m_waferNumber);
				m_haveWaferNumber = false; // Only set to true in lot start.
				mapNumber = m_waferNumber;
				if (m_getMapIDCmd.length() < 1) mapID = buffer;
			}
			else {
				std::string reply("");
				ctrl().curiQuery("?W3", reply);
				if (1 == sscanf(reply.c_str(), "%d", &m_waferNumber)) {
					mapNumber = m_waferNumber;
					if (m_getMapIDCmd.length() < 1) mapID = reply;
				}
				else {
					tokens.push_back("?W3 response not recognized");
					tokens.push_back("OUT:FALSE");
					m_logger->log(tokens);
					return false;
				}
			}
		}

		bool l_sp2IsCenter = false;
		ctrl().getB("SP2 is Center Die", l_sp2IsCenter);
		if (l_sp2IsCenter) {
			std::string reply("");
			if (ctrl().curiQuery("?SP2", reply)) {
				if (_STRNICMP_("SP2", reply.c_str()) == 0) {
					size_t xV = reply.find_first_of("X");
					size_t yV = reply.find_first_of("Y");
					if ((std::string::npos != xV) && (std::string::npos != yV)) {
						xV++; yV++;
						std::string l_cx = reply.substr(xV, yV-xV-1);
						std::string l_cy = reply.substr(yV);
						ctrl().mapXYCenter(atoi(l_cx.c_str()), atoi(l_cy.c_str()));
					}
				}
			}
		}

		//		mapID = GetCurrentWaferID(m_idBuffer);
		//		mapNumber = GetCurrentWaferNumber();
		m_isEow = false;
		tokens.push_back("OUT:TRUE");
		m_logger->log(tokens);
		return true;
	}

	static bool IsUnsolicitedCommand(const char* str)
	{
		const char* ptr = str;

		// starting with "TAXnYn", "TFXnYn", "TRXdYd", "TSXdYd" 
		// (also can be "TA", "TF", "TR", "TS", or "TA,n",  "TF,n", "TR,d", "TS,d", "TS,d,d...", etc.)
		if('T' == *ptr)
		{
			++ptr;

			if(!('S' == *ptr  ||  'F' == *ptr  ||  'A' == *ptr  ||  'R' == *ptr))
				return false;

			++ptr;

			if(0 == *ptr)
				return true;

			if('X' == *ptr  ||  ',' == *ptr)
			{
				++ptr;

				if(0 == *ptr  ||  (',' == *ptr  &&  isdigit(ptr[1])))
					return true;

				while(isdigit(*ptr)  ||  '.' == *ptr)
					++ptr;

				if(0 == *ptr) 
					return true;

				else if('Y' == *ptr   ||   ',' == *ptr)
					return (0 != isdigit(*(++ptr)));  
			}
		}
		else if(0 == _STRNICMP_("WBI", ptr))
		{
			// "WBIs" or WBI"s" Wafer Start
			return true;
		}
		else if(0 == _STRNICMP_("PC", ptr))
		{
			// 'PC' - pattern complete or 'PCPbLbSbRbWs' - Wafer Complete
			if(ptr[3] == 0   ||   ('P' == ptr[3]  &&  isdigit(ptr[4])))
			{
				return true;
			}
		}
		else if(0 == _STRNICMP_("BA", ptr))
		{
			// NOTE: 'BA' is not listed among EG40 commands. For EG20 acording documentation this looks like a command 
			// to a prober, rather than from a prober. Mistake?
			// However since CURI includes it in the list of commands it processes I included it here. (aararaty)
			return true;
		}

		// "MF" and "MC" commands are supposed to be handled by query caller. (?) 
//		else if(0 == _STRNICMP_("MF", ptr)  ||  0 == _STRNICMP_("MC", ptr))
//		{
//			// Messacge Failed (MF) or Message Complete (MF).  EG20 protocol.
//			return true;
//		}


		return false;
	}

	void adjust_filter(const DEV_EVENT initialized) {
		if (!m_spoll_only_reached) {
			bool spoll_state(initialized == DEV_READY);
			if (spoll_state) {
				m_spoll_only_reached = true;
				const std::string spoll_string(spoll_state?"true":"false");
				// send spoll only
				ctrl().setCommunicationSettings("GPIB_SPOLL_ONLY", spoll_string);
			}
		}
		return;
	}
};


CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& ctrl) 
{
	theHandler *handler = new theHandler(ctrl, "EG_Series", "5.1");
	return handler;
}

CMOS_CURI_CLEAR_EQUIPMENT curi_clear_equipment(curi::plugins::equipment* thisRobot)
{
	if (NULL == thisRobot) return false;
	delete (theHandler *) thisRobot;
	return true;
}



#endif

#define BUF_SIZE	2048


/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

void full_eg_clearGPIB_buffer(void)
{
	if (!m_needFullClear) return;

	char buf[1024];
	int bufLen = 1024;
	int len = 0;

	m_buffered_ts = "";
	// Not sure if this is due to EG20xx command set or Serial, review later.
	if (!eg2001Mode) egWrite("CE");

	do { len = phRead(buf, bufLen); } while (len > 0);

	eg_clearGPIB_buffer();

	m_needFullClear = false;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

void eg_clearGPIB_buffer(void)
{
#ifdef KALOS_KPH_MODE
	static int spoll;
	static char buf[BUF_SIZE];

	spoll = ph_directRSP();

	while ((spoll & SRQ_VALID) == SRQ_VALID) {
		phRead(buf, BUF_SIZE);
		spoll = ph_directRSP();
	}
#else
	ctrl().clearAllComms();
#endif
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/
int egWrite(const char *cmd)
{

	//    eg_clearGPIB_buffer();

	return (phWrite(cmd));
}
/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

int egQuery(const char *cmd, char *reply, int len)
{

	//    eg_clearGPIB_buffer();
	//
	return (phQuery(cmd, reply, len));
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

int egRead(char *buf, int bufLen)
{
#ifdef KALOS_KPH_MODE
	int len;

	// Need to make this check for timeouts better, here we are just returning

	if (ph_gpibReady() == FALSE) return -1;

	if ((ph_directRSP() & SRQ_VALID) == SRQ_VALID) {
		if ((len = phRead(buf, bufLen)) < 0) return -1;
	}
	else return -1;

	return len;
#else
	int len = phRead(buf, bufLen);
	return (len > 0 ? len : -1);
#endif
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/
#ifdef KALOS_KPH_MODE

int eg_configGpib(void)
{
	// Need to have these as kpi settings 
	ph_gpibConfig(IbcTMO, T10s);	  // timeout
	ph_gpibConfig(IbcSPollTime, T10s);	  // timeout
#if 0 // Should be all setup internally now.
	ph_gpibConfig(4, 1);	  // no EOT on writes
	ph_gpibConfig(6, 0);	  // no parallel poll
	ph_gpibConfig(12, 1);	  // EOS detection disabled
	ph_gpibConfig(13, 0);	  // no EOI with EOS
	ph_gpibConfig(15, 0xA);   // EOS char = LF
	ph_gpibConfig(19, 0);	  // gpibRead byte swapping disabled      
	ph_gpibConfig(20, 0);	  // ibwrt byte swapping disabled
	ph_gpibConfig(24, 4);	  // serial poll timeout 300 us
#endif


	return K_OKAY;
}

#endif

kph_return kph_initialize(void)
{
	Tokens tokens;
	m_buffered_ts = "";
	ia_set_if_config_func(eg_configGpib); // Should be taken care if by kph.dll now
	ia_set_GetCurrentWafer_func(eg_GetCurrentWafer);
	ia_set_GetCurrentWaferID_func(eg_GetCurrentWaferID);
	full_eg_clearGPIB_buffer();

	ctrl().setEquipCallback("EQUIP_CMDS_FILTER", (void*)IsUnsolicitedCommand);

	tokens.push_back(std::string("OUT:1"));
	m_logger->log(tokens);
	return 1;
}


kph_return kph_start(void)
{
	Tokens tokens;
	char buf[BUF_SIZE], *p1, *p2;
	int locCode;
	// Determine what type of EG we are talking to?
	//	Known responses from ID string:
	//	"2001X" EG2001 mode = true
	//	"3001X" EG2001 mode = true
	//	"4080x"	EG2001 mode = false
	//	"4090x"	EG2001 mode = false
	//	"----x"	(EG4200) EG2001 mode = false

        static bool l_UseRemoteSet = false;
        if(ctrl().getB("Use Remote Start", l_UseRemoteSet)){
            if(l_UseRemoteSet){
                std::string errStr("Use Remote Start is not supported by this driver.\n");
                errStr += "Disable the setting by making it a comment or set it to false.";
                ctrl().sendCuriMessage("ERROR",errStr);
           }
        }

	ph_set_subStrateType(m_substratetype);

	memset(buf, 0, (sizeof(char) * BUF_SIZE));
	if (ph_get_kpi_string("BIN_TYPE", buf)) {
		if (_STRNICMP_("SOFT", buf) == 0) m_binHardBin = false;
		else m_binHardBin = true;
	}
	if (ph_get_kpi_string("PC_ENABLE", buf)) {
		if (_STRNICMP_("FALSE", buf) == 0) m_EnablePC = false;
		else m_EnablePC = true;
	}
	
	memset(buf, 0, (sizeof(char) * BUF_SIZE));

	if (ph_get_kpi_string("Get LotID", buf)) {
		if (strlen(buf) > 0) m_getLotIDCmd = buf;
		else m_getLotIDCmd = "";
	}
	else m_getLotIDCmd = "";

	if (ph_get_kpi_string("Get MapID", buf)) {
		if (strlen(buf) > 0) m_getMapIDCmd = buf;
		else m_getMapIDCmd = "";
	}
	else m_getMapIDCmd = "";

	if (ph_get_kpi_string("Get MapNumber", buf)) {
		if (strlen(buf) > 0) m_getMapNumCmd = buf;
		else m_getMapNumCmd = "";
	}
	else m_getMapNumCmd = "";

	if (ph_get_kpi_string("EG_SW_MODE", buf)) {
		eg2001Mode = false;
		// Compare the first 3 characters, forget about the rest
		if (_STRNICMP_(buf, "eg20") == 0) eg2001Mode = true;
		if (_STRNICMP_(buf, "eg30") == 0) eg2001Mode = true;
	}
	else { // Backward compatability with old method.
		if (buf[0] == '2')      eg2001Mode = true;
		else if (buf[0] == '3') eg2001Mode = true;
		else        			eg2001Mode = false;
	}

	if (ph_get_kpi_string("UseDieSizeUnit",buf)) {
		if (_STRNICMP_(buf, "cm") == 0) m_conversion = 10000;
		if (_STRNICMP_(buf, "mm") == 0) m_conversion = 1000;
		if (_STRNICMP_(buf, "um") == 0) m_conversion = 1;
		if (_STRNICMP_(buf, "imp") == 0) m_conversion = 25.4;
	}

        if (ph_get_kpi_string("ReverseWaferAxes", buf)) {
                if (_STRNICMP_("FALSE", buf) == 0) m_ReverseAxes = false;
                else m_ReverseAxes = true;
        }

        if (ph_get_kpi_string("Use Map ID as Lot ID", buf)) {
                if (_STRNICMP_("FALSE", buf) == 0) m_useMapIDAsLotID = false;
                else m_useMapIDAsLotID = true;
        }

	//if (egWrite("CE") < 0) return false;

	// Do a read, this will allow us to check if something caused an "MF" responce or
	// if we have a TF/TS command (going from runtime 7 to 4 can cause the ?R9 responce to be lost.

	bool l_startAllowed = false;

	m_buffered_ts = "";
	int len = 0;
	do { 
		len = phRead(buf, BUF_SIZE);
		if (len) {
			if      (_STRNICMP_("MF", buf) == 0) return false; // come back around.
			else if (_STRNICMP_("PC", buf) == 0) return false; // come back around.
			else if (_STRNICMP_("BA", buf) == 0) {
				l_startAllowed = true;
				m_buffered_ts = ""; // TS must come after BA command.
			}
			else if (_STRNICMP_("T", buf) == 0) {
				l_startAllowed = true; // TF/TA/TS etc.
				m_buffered_ts = buf;
			}
		}
	} while (len > 0);


	if ((!l_startAllowed) && (!eg2001Mode && ph_get_kpi_string("Check Runtime Code in Init", buf))) {
		if ((_STRNICMP_("TRUE", buf) == 0) || (_STRNICMP_("YES", buf) == 0) || (_STRNICMP_("1", buf) == 0)) {
			m_useR9 = false;
			if (ph_get_kpi_string("Use ?R9 for runtime check", buf)) {
				if ((_STRNICMP_("TRUE", buf) == 0) || (_STRNICMP_("YES", buf) == 0) || (_STRNICMP_("1", buf) == 0)) m_useR9 = true;
			}
			int runCode = 0, subCode = 0, onWaf = 0;

			if (!m_useR9) {
				if (egQuery("?R", buf, BUF_SIZE) < 0) {
					tokens.push_back("?R query failed");
					tokens.push_back("OUT:FALSE");
					m_logger->log(tokens);
					return false;
				}
				if ((_STRNICMP_("MF", buf) == 0) || (_STRNICMP_("MC", buf) == 0)) {
					tokens.push_back("Unrecgonized response to ?R");
					tokens.push_back("OUT:FALSE");
					m_logger->log(tokens);
					return false;
				}
				if (3 == sscanf(buf, "C%dS%dF%*dR%*dW%dP%*dE%*dA%*d", &runCode, &subCode, &onWaf)) {
					if ((runCode != 4) && (runCode != 3)) {
						tokens.push_back("Not in auto-probe or single-wafer probe");
						tokens.push_back("OUT:FALSE");
						m_logger->log(tokens);
						return false; // Cancle init if not in aoto-probe or probe single wafer.
					}
				}
				else {
					tokens.push_back("Unrecgonized run code format");
					tokens.push_back("OUT:FALSE");
					m_logger->log(tokens);
					return false; // Need scan to work for this check.
				}
			}
			else { // ?R9
				if (egQuery("?R9", buf, BUF_SIZE) < 0) {
					tokens.push_back("?R9 query failed");
					tokens.push_back("OUT:FALSE");
					m_logger->log(tokens);
					return false;
				}
				if ((_STRNICMP_("MF", buf) == 0) || (_STRNICMP_("MC", buf) == 0)) {
					tokens.push_back(std::string("Unknown response to ?R9:") + buf);
					tokens.push_back("OUT:FALSE");
					m_logger->log(tokens);
					return false;
				}
				if (1 == sscanf(buf, "C%d", &runCode)) {
					if ((runCode != 4) && (runCode != 3)) {
						tokens.push_back(std::string("Invalid run code:") + buf);
						tokens.push_back("OUT:FALSE");
						m_logger->log(tokens);
						return false; // Cancle init if not in aoto-probe or probe single wafer.
					}
				}
				else {
					tokens.push_back(std::string("Unrecognized run code response") + buf);
					tokens.push_back("OUT:FALSE");
					m_logger->log(tokens);
					return false; // Need scan to work for this check.
				}
			}
		}
	}



	if (phQuery("ID", buf, BUF_SIZE) < 1) {
		tokens.push_back("ID query failed");
		tokens.push_back("OUT:FALSE");
		m_logger->log(tokens);
		return false;
	}
	// They do not honor the ID Command at all.
	// bool l_seCheck = false;
	// if (_STRNICMP_("<Unknown>", buf) == 0) l_seCheck = true; // SE Probe replies with this when not ready.

	ph_set_model(buf);
	ph_set_handler_id(buf);

	/* enable response messages:
	*  TEST START
	*  PATTERN COMPLETE
	*  ENHANCED TS
	*/

	/*
	* Adding Wafer Complete and Enhanced PC for compatibility with older EXIO software.
	*/
	if(m_EnablePC){
		if (eg2001Mode) {
			if (egWrite("SM15M0000101001010") < 0) {
				tokens.push_back("SM write failed");
				tokens.push_back("OUT:FALSE");
				m_logger->log(tokens);
				return false;
		 	}
		}
		else {
			if (egWrite("SM15M0000101001110") < 0) {
				tokens.push_back("SM write failed");
				tokens.push_back("OUT:FALSE");
				m_logger->log(tokens);
				return false;
			}
		}
	} else {
		if (eg2001Mode) {
			if (egWrite("SM15M0000100001010") < 0) {
				tokens.push_back("SM write failed");
				tokens.push_back("OUT:FALSE");
				m_logger->log(tokens);
				return false;
			}
		}
		else {
			if (egWrite("SM15M0000100001110") < 0) {
				tokens.push_back("SM write failed");
				tokens.push_back("OUT:FALSE");
				m_logger->log(tokens);
				return false;
			}
		}
	}

	/* setup to include XY coordinates with TEST START */
	bool ok = true;
	if (eg2001Mode) {
		if (egWrite("WM1") < 0) {
			tokens.push_back("no response to WM1");
			tokens.push_back("OUT:FALSE");
			m_logger->log(tokens);
			ok = false;
		}
	} 
	else {
		if (egWrite("WME1") < 0) {
			tokens.push_back("no response to WME1");
			tokens.push_back("OUT:FALSE");
			m_logger->log(tokens);
			ok = false;
		}
	}

	if (!ok) return false;



	/* Disable Untested Die Reporting */
	if (egWrite("SM57U0") < 0) {
		tokens.push_back("no response to SM57U0");
		tokens.push_back("OUT:FALSE");
		m_logger->log(tokens);
		return false;
	}
	/* Disable Cassette Begin/End Reporting */
	if (egWrite("SM67C0") < 0) {
		tokens.push_back("no response to SM67C0");
		tokens.push_back("OUT:FALSE");
		m_logger->log(tokens);
		return false;
	}

	/* Disable wafer begin Reporting */
	if (egWrite("SM78W0D0") < 0) {
		tokens.push_back("no response to SM78W0D0");
		tokens.push_back("OUT:FALSE");
		m_logger->log(tokens);
		return false;
	}



	int numDuts = 0;
	if (!eg2001Mode) {

		/* send out a request, wait for answer */
		memset(buf, 0, BUF_SIZE);
		if (egQuery("$?PCOF", buf, BUF_SIZE) < 0) { // If failed, set to single site, 
			// later code in using ?L command
			numDuts = 1; // Need to set this as it is a function parameter.
			ph_make_offset_table(numDuts); // Single site testing.
			std::cout << "ERROR READ" << std::endl;
		}
		else { // $?PCOF returned valid data, so parse.
			// Check if probecard configuration needs to be validated.
			char myStr[256];
			if (ph_get_kpi_string("EG_PROBECARD_VERIFY", myStr) == true) {
				if (_STRNICMP_("true", myStr) == 0) {
					if (ph_get_kpi_string("EG_PROBECARD_STR", myStr) != true) {
						// Error: should have been defined!!!
						// MessageBox(NULL, "EG_PROBECARD_STR not defined in kalos_production.ini file.", "EG", MB_OK);
						tokens.push_back("no EG_PROBECARD_STR");
						tokens.push_back("OUT:FALSE");
						m_logger->log(tokens);
						return false;
					} else if (_STRNICMP_(myStr, buf) != 0) {
						// Error: Configuration mismatch
						// MessageBox(NULL, "Probecard configuration mismatch.", "EG", MB_OK);
						tokens.push_back("probecard config. mismatch");
						tokens.push_back("OUT:FALSE");
						m_logger->log(tokens);
						return false;
					}
				}
			}

			//			if (l_seCheck && ((strlen(buf) == 0) || (_STRNICMP_("N0", buf) == 0))) return false;
			ph_init_offset_table(1);
			if (strlen(buf) < 2) {
				tokens.push_back("invalid PCOF response");
				tokens.push_back("OUT:FALSE");
				m_logger->log(tokens);
				return false;
			}
			p1 = buf;
			p2 = strchr(p1, 'X');
			if (p2 != NULL) {
				*p2 = '\0';


				sscanf(p1, "N%d", &numDuts);

				p1 = p2;
				p1++;
				p2 = strchr(p1, 'X');
				if (p2 != NULL) *p2 = '\0';

				ph_init_offset_table(numDuts);

				int i, x, y;

				for (i = 0; i < numDuts; i++) {
					sscanf(p1, "%dY%d", &x, &y);

					ph_set_xy_offset(i, x, y);

					if (p2 != NULL) {
						p1 = p2;
						p1++;
						p2 = strchr(p1, 'X');
					}
					if (p2 != NULL) *p2 = '\0';
				}
			}
		}
	} else {
		// Determine number of sites
		if (egQuery("?L", buf, BUF_SIZE) < 0) {
			tokens.push_back("no response to ?L");
			tokens.push_back("OUT:FALSE");
			m_logger->log(tokens);
			return false;
		}
		locCode = atoi(&buf[1]);
		if (locCode == 0) {
			// LocCode = 0 : single site
			numDuts = 1;
			ph_make_offset_table(1); // single site
		}
		else if (locCode < 9) {
			// LocCode 1 - 8 : dual site
			numDuts = 2;
			//ph_make_offset_table(2, 0, +1); // Vertical from left
			ph_make_offset_table(2, +1, 0); // Horizontal from left
		}
		else {
			// LocCode 9 - 10 : quad site
			numDuts = 4;
			//ph_make_offset_table(4, 0, +1, 0, +2, 0, +3); // Vertical from left
			ph_make_offset_table(4, +1, 0, +2, 0, +3, 0); // Horizontal from left
		}
		ph_set_origin(ORIGIN_BOTTOM_RIGHT);
		ph_set_waferFlat(FLAT_UNDEFINED);
		ph_set_waferSize(WAFER_SIZE_UNDEFINED);
	}

	int val = 0;

	if (!eg2001Mode) {
		if (egQuery("?SM11", buf, BUF_SIZE) < 0) {
			tokens.push_back("no response to ?SM11");
			tokens.push_back("OUT:FALSE");
			m_logger->log(tokens);
			return false;
		}
		DI_WAFER_ORIGIN l_origin;
		sscanf(buf, "SM11Q%d", &val);
		switch (val) {
                        case 3: l_origin = ORIGIN_BOTTOM_LEFT;
                                break;
                        case 2: l_origin = m_ReverseAxes? ORIGIN_BOTTOM_RIGHT : ORIGIN_TOP_LEFT;
                                break;
                        case 1: l_origin = m_ReverseAxes? ORIGIN_TOP_LEFT : ORIGIN_TOP_RIGHT;
                                break;
                        case 4: l_origin = m_ReverseAxes? ORIGIN_TOP_RIGHT : ORIGIN_BOTTOM_RIGHT;
                                break;
                        default: l_origin = ORIGIN_BOTTOM_RIGHT;
		}
		ph_set_origin(l_origin);
		if (egQuery("?SM3", buf, BUF_SIZE) < 0) {
			tokens.push_back("no response to ?SM3");
			tokens.push_back("OUT:FALSE");
			m_logger->log(tokens);
			return false;
		}

		sscanf(buf, "SM3F%d", &val);

		switch (val) {
                        case 0:   ph_set_waferFlat(FLAT_BOTTOM);
	                          break;
                        case 90:  ph_set_waferFlat(FLAT_LEFT);
	                          break;
                        case 180: ph_set_waferFlat(FLAT_TOP);
	                          break;
                        case 270: ph_set_waferFlat(FLAT_RIGHT);
                                  break;
                        default:  ph_set_waferFlat(FLAT_UNDEFINED);
		}

		bool l_useWPcmd = false;

		if (ph_get_kpi_string("Use ?WP", buf)) {
			if ((_STRNICMP_("TRUE", buf) == 0) || (_STRNICMP_("YES", buf) == 0) || (_STRNICMP_("1", buf) == 0)) l_useWPcmd = true;
		}

		if (l_useWPcmd) {
			ph_set_waferSize(WAFER_SIZE_UNDEFINED);
			if (egQuery("?WP", buf, BUF_SIZE) < 0) {
				tokens.push_back("no response to ?WP");
				tokens.push_back("OUT:FALSE");
				m_logger->log(tokens);
				return false;
			}

			int l_wafSize;
			int l_units;
			char l_height[256], l_width[256];
			char *ptr = strchr(buf, 'H');
			if (NULL != ptr) {
				*ptr = '\0';
				ptr++;
				if (2 == sscanf(buf, "WPD%dU%d", &l_wafSize, &l_units)) {
					char *p2 = strchr(ptr, 'W');
					if (NULL != p2) {
						*p2 = '\0'; p2++;
						strcpy(l_height, ptr);
						ptr = strchr(p2, 'F');
						if (NULL != ptr) {
							*ptr = '\0';
							strcpy(l_width, p2);
							switch (l_wafSize) {
                                                                case 4:  ph_set_waferSize(WAFER_SIZE_4);
                                                                         break;
                                                                case 5:  ph_set_waferSize(WAFER_SIZE_5);
                                                                         break;
                                                                case 6:  ph_set_waferSize(WAFER_SIZE_6);
                                                                         break;
                                                                case 8:  ph_set_waferSize(WAFER_SIZE_8);
                                                                         break;
                                                                case 9:  ph_set_waferSize(WAFER_SIZE_9);
                                                                         break;
                                                                case 10: ph_set_waferSize(WAFER_SIZE_10);
                                                                         break;
                                                                case 11: ph_set_waferSize(WAFER_SIZE_11);
                                                                         break;
                                                                case 12: ph_set_waferSize(WAFER_SIZE_12);
                                                                         break;
                                                                default:
                                                                         ph_set_waferSize(WAFER_SIZE_UNDEFINED);
							}

							// Now deal with the die size
							double lh = 0.0, lw = 0.0;
							ptr = strchr(l_height, ',');
							if (NULL != ptr) *ptr = '.';
							ptr = strchr(l_width, ',');
							if (NULL != ptr) *ptr = '.';
							if (1 == sscanf(l_height, "%lf", &lh)) {
								if (1 == sscanf(l_width, "%lf", &lw)) {
									if (1 == l_units) ph_setDieSize((int)(lw *1000), (int)(lh*1000)); // metric
									else ph_setDieSize((int)(lw *25.4), (int)(lh*25.4));// microns
								}
							}
						}
					}
				}
			}
		}
		else {
			if (egQuery("?SP4", buf, BUF_SIZE) < 0) {
				ph_set_waferSize(WAFER_SIZE_UNDEFINED);
			}
			else {


				sscanf(buf, "SP4D%d", &val);

				val = (int)(val / 2.5);


				if ((val > 125) || (val < 40)) ph_set_waferSize(WAFER_SIZE_UNDEFINED);
				else if (val > 119)            ph_set_waferSize(WAFER_SIZE_12);
				else if (val > 109)            ph_set_waferSize(WAFER_SIZE_11);
				else if (val >  99)            ph_set_waferSize(WAFER_SIZE_10);
				else if (val >  89)            ph_set_waferSize(WAFER_SIZE_9);
				else if (val >  79)            ph_set_waferSize(WAFER_SIZE_8);
				else if (val >  59)            ph_set_waferSize(WAFER_SIZE_6);
				else if (val >  49)            ph_set_waferSize(WAFER_SIZE_5);
				else if (val >  44)            ph_set_waferSize(WAFER_SIZE_4_5);
				else                           ph_set_waferSize(WAFER_SIZE_4);

			}
			//		egQuery("*?SP29", buf, BUF_SIZE);

			if (egQuery("*?SP29", buf, BUF_SIZE) > 0) {
				double xSize = 0, ySize = 0;
				char *b = strrchr(buf, 'X');
				sscanf(b, "X%lfY%lf", &xSize, &ySize); // Returns size in mm
				if ((xSize < 3) || (ySize < 3)) {
					double xX, yY;
					sscanf(b, "X%lfY%lf", &xX, &yY); // Returns size in mm
					xX *= m_conversion;
					yY *= m_conversion;
					if ((xX > 2) && (yY > 2)) ph_setDieSize((int) xX, (int) yY);
				}
				else ph_setDieSize((int)(xSize*m_conversion), (int)(ySize*m_conversion));
			}
		}
	}


	// egWrite("CE");

	// set the Robot ID if available.
	std::string l_reply("");
	std::string l_cmd("");
	if (ctrl().getS("RobotIDCommand", l_cmd)) {
	    ctrl().curiQuery(l_cmd, l_reply);
	    ctrl().setS("RobotID", l_reply);
	}

	checkAfterInit = true;

	tokens.push_back("OUT:TRUE");
	m_logger->log(tokens);
	return true;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/


kph_DevEvent kph_DevReady(int numDuts, int *activeDuts)
{
	Tokens tokens;
	char buf[BUF_SIZE], *p;
	DEV_EVENT ret = DEV_NOT_READY;


	buf[0] = '\0';

	if(m_needStartWaferWork){
                m_needStartWaferWork = false;
		if(m_buffered_ts.length() > 0 ) {
		    sprintf(buf,"%s",m_buffered_ts.c_str());
		    m_buffered_ts="";
        	    if ((p = strchr(buf, ',')) != NULL) {
                	*p = '\0';
 	                p++;
		    }
            	    eg_parse_position(buf+2);
 	            eg_parse_onWafer(numDuts, activeDuts, p);
		    m_inWafer = true;
		    ret = DEV_START_OF_WAFER;
		    return ret;	
		}
	}

	if (egRead(buf, BUF_SIZE) < 0) {
		if (checkAfterInit == true) {
			checkAfterInit = false;
			if (m_buffered_ts.length() > 0) {
				sprintf(buf, "%s", m_buffered_ts.c_str());
				m_buffered_ts = "";
			}
			else {
				ret = eg_check_ts(numDuts, activeDuts);
				adjust_filter(ret);
				tokens.push_back("no cached start");
				tokens.push_back("OUT:DEV_NOT_READY");
				m_logger->log(tokens);
				return ret;
			}
		}
		else {
			tokens.push_back("checkAfterInit:false");
			tokens.push_back("OUT:DEV_NOT_READY");
			m_logger->log(tokens);
			return DEV_NOT_READY;
		}
	}

	if (strncmp(buf, "BA", 2) == 0) {
		checkAfterInit = false; // The prober has sent begin autoprobe,
		// therefore disable the checkAfterInit
		// as the prober will send a test start
		// of it own accord and the query status
		// is no longer needed.
		tokens.push_back("begin autoprobe received");
		tokens.push_back("OUT:DEV_NOT_READY");
		m_logger->log(tokens);
		return DEV_NOT_READY;
	}


	if (strncmp(buf, "PC", 2) == 0) {
		if (strlen(buf) > 3) {
			int l_eol = 0;
			if (1 == sscanf(buf, "PCP%*dL%d", &l_eol)) {
				if (!l_eol) {
					tokens.push_back("OUT:DEV_END_OF_LOT");
					m_logger->log(tokens);
					return DEV_END_OF_LOT;
				}
			}
		}
		tokens.push_back("OUT:DEV_END_OF_WAFER");
		m_logger->log(tokens);
                m_inWafer = false;
		return DEV_END_OF_WAFER;

	}

	//	if ((*buf != 'T') || (strncmp("BA", buf, 2) != 0)) 
	if (*buf != 'T') {
		tokens.push_back("OUT:DEV_NOT_READY");
		m_logger->log(tokens);
		return DEV_NOT_READY;	/* Therefore it is an unsolicated
								* message that we are not
								* expecting, or a query was not
								* closed out correctly.
								*/
	}
	else {
		ret = DEV_READY;
		switch (*(buf+1)) {
                    case 'F' :
                            if(!m_inWafer){
                                    m_inWafer = true;
                                    ret = DEV_START_OF_WAFER;
                            }
                            else{
                                   m_buffered_ts = buf;
                                   m_needStartWaferWork = true;
                                   m_inWafer = false;
                                   ret = DEV_END_OF_WAFER;
                            }
                    case 'S' :
                    case 'A' :
                    case 'R' :
	                    if ((p = strchr(buf, ',')) != NULL) {
                                    *p = '\0';
                                    p++;
                            }
                            eg_parse_position(buf+2);
                            eg_parse_onWafer(numDuts, activeDuts, p);
                            break;
                    default : ret = DEV_NOT_READY;
                              break;
                }
        }

	adjust_filter(ret);

	/* If we get as far as here, then the message read has no meaning */

	if (ret == DEV_READY)
		tokens.push_back("OUT:DEV_READY");
	else if (ret == DEV_START_OF_WAFER)
		tokens.push_back("OUT:DEV_START_OF_WAFER");
	else if (ret == DEV_NOT_READY)
		tokens.push_back("OUT:DEV_NOT_READY");
	
	m_logger->log(tokens);
	return ret;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/


DEV_EVENT eg_check_ts(int numDuts, int *activeDuts)
{
	Tokens tokens;
	char buf[512];
	int v1 = 0, v2 = 0, v3 = 0;
	int onWaf = 0, runCode = 0, subCode = 0;
	char Zpos = '\0';

	if (ph_get_kpi_string("Use ?S", buf)) {
		if ((_STRNICMP_("FALSE", buf) == 0) || (_STRNICMP_("NO", buf) == 0) || (_STRNICMP_("0", buf) == 0)) {
			tokens.push_back("Use ?S enabled");
			tokens.push_back("OUT:DEV_NOT_READY");
			m_logger->log(tokens);
			return DEV_NOT_READY;
		} 
	}
#if 0
	if (m_useR9) { // we got here using R9 which means we must be in probe mode, we could read the co-ords, lets just send BA
		// Normally we would use the ?S command to see if we are on wafer and probing, however SE does not respond to that
		// so we use the blind Begin Autoprobe command.
		egWrite("BA");
		return DEV_NOT_READY; 
	}
#endif

	if (egQuery("?R", buf, 512) < 0) {
		tokens.push_back("No response to ?R");
		tokens.push_back("OUT:DEV_NOT_READY");
		m_logger->log(tokens);
		return DEV_NOT_READY;
	}
	if (strlen(buf) == 0) {
		tokens.push_back("Empty response to ?R");
		tokens.push_back("OUT:DEV_NOT_READY");
		m_logger->log(tokens);
		return DEV_NOT_READY;
	}

	sscanf(buf, "C%dS%dF%*dR%*dW%dP%*dE%*dA%*d", &runCode, &subCode, &onWaf);

	if (runCode < 0) { // Prober is being, or is Paused
		// egWrite("PA");
		tokens.push_back("Negative run code");
		tokens.push_back("OUT:DEV_NOT_READY");
		m_logger->log(tokens);
		return DEV_NOT_READY;
	}

	if ((runCode == 1) || // 1 = Prober is performing Find Target
		(runCode == 2) || // 2 = Prober is running Align Scan
		(runCode == 6) || // 6 = Prober is running Manual Test Start
		(runCode == 7)    // 7 = Prober is in initialization
		) {
			tokens.push_back("prober is finding target, running align scan, running maunal test, or initializing");
			tokens.push_back("OUT:DEV_NOT_READY");
			m_logger->log(tokens);
			return DEV_NOT_READY;
		}

	if ((subCode == 1) || // 1 = Prober is unloading a wafer
		(subCode == 2) || // 2 = Prober is loading a wafer
		(subCode == 3) || // 3 = Prober is auto aligning
		(subCode == 4) || // 4 = Prober is running Auto Align
		(subCode == 5) || // 5 = Prober is profiling
		(subCode == 6)    // 6 = System is prealigning (Only via the RP XIO command)
		) {
			tokens.push_back("OUT:DEV_NOT_READY");
			m_logger->log(tokens);
			return DEV_NOT_READY;
		}


	if (onWaf == 0) { // No wafer on the chuck, check if there are any
		// wafers anywhere in the prober.

		if (egQuery("?C", buf, 512) < 0) {
			tokens.push_back("Error sending ?C query");
			tokens.push_back("OUT:DEV_NOT_READY");
			m_logger->log(tokens);
			return DEV_NOT_READY;
		}
		if (strlen(buf) == 0) {
			tokens.push_back("Empty response to ?C");
			tokens.push_back("OUT:DEV_NOT_READY");
			m_logger->log(tokens);
			return DEV_NOT_READY;
		}

		sscanf(buf, "CP%dL%dS%dR%*dW%*s", &v1, &v2, &v3);

		// The three v values have the following meaning:
		// v1: Has the wafer on the chuck been probed
		// v2: Is there any wafer unprocessed in the handler
		// v3: Is there any wafer unprocessed in the cassette

		if ((v2 == 0) && (v3 == 0)) {
			tokens.push_back("No unproccessed wafers");
			tokens.push_back("OUT:DEV_NOT_READY");
			m_logger->log(tokens);
			return DEV_NOT_READY;
		}
	}

	if (egQuery("?S", buf, 512) < 0) {
		tokens.push_back("Error sending ?S query");
		tokens.push_back("OUT:DEV_NOT_READY");
		m_logger->log(tokens);
		return DEV_NOT_READY;
	}

	checkAfterInit = false; // If we get this far, then the system is either
	// already autoprobing or ready to auto probe,
	// therefor this function check is disabled.
	// As the prober will either be dev ready or
	// the begin autoprobe command is sent, so
	// no further checks are needed,

	if (strlen(buf) == 0) {
		tokens.push_back("Empty response to ?S query");
		tokens.push_back("OUT:DEV_NOT_READY");
		m_logger->log(tokens);
		return DEV_NOT_READY;
	}

	sscanf(buf, "SZ%cW%dC%*d", &Zpos, &onWaf);

	if ((Zpos == 'U') && (onWaf == 1)) {
		eg_parse_position(NULL);
		eg_parse_onWafer(numDuts, activeDuts, NULL);
		tokens.push_back("on-wafer and Z-up");
		tokens.push_back("OUT:DEV_READY");
		m_logger->log(tokens);
		return DEV_READY;
	}

	else egWrite("BA");

	tokens.push_back("OUT:DEV_NOT_READY");
	m_logger->log(tokens);
	return DEV_NOT_READY;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/


kph_return kph_SendBinInfo(int nDuts, int *activeDuts, int *isPass, int *hardBin, int *softBin)
{
	Tokens tokens;
	static char binOut[BUF_SIZE], bin[16];
	int i;
	int *whichBins = hardBin;
	if (!m_binHardBin) whichBins = softBin;

	if (nDuts < 2) {
		sprintf(binOut, "TC%d", (activeDuts[0] == 1 ? whichBins[0] : 0)); // ph_ErrorBin()));

	}
	else {
		sprintf(binOut, "ET%d", (activeDuts[0] == 1 ? whichBins[0] : 0)); // ph_ErrorBin()));
		for (i = 1; i < nDuts; i++) {
			sprintf(bin, ",%d", (activeDuts[i] > 0 ? whichBins[i] : 0)); // ph_ErrorBin()));
			strcat(binOut, bin);
		}
	}

	if (egWrite(binOut) < 0) {
		tokens.push_back(std::string("writing BinOut failed:") + binOut);
		tokens.push_back("OUT:K_DEV_COMM_ERR");
		m_logger->log(tokens);
		return K_DEV_COMM_ERR;
	}

	tokens.push_back("OUT:K_OKAY");
	m_logger->log(tokens);
	return K_OKAY;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

int eg_parse_position(char *xyStr)
{
	static char iBuf[128], *p;
	static int x, y;

	if ((xyStr == NULL) || (strlen(xyStr) < 3)) {
		// Query for the xy coords

		egQuery("?P", iBuf, 128);

		p = iBuf;

	}
	else p = xyStr;


	sscanf(p, "X%dY%d", &x, &y);

	ph_set_xy(x, y);

	return K_OKAY;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

int eg_parse_onWafer(int numDuts, int *activeSites, char *onWaf)
{

	static char iBuf[128], *p, *p2;
	unsigned int ow, owMask;
	int i, j, k, l;
        std::vector<uint32_t> l_allSites;

	if (numDuts == 1) {
		activeSites[0] = 1;
                l_allSites.push_back(0);                
                getBarcodeHelper().process2DID(l_allSites);
		return K_OKAY;
	}

	if ((onWaf == NULL) || (strlen(onWaf) < 1)) {

		// Query for the xy coords

		iBuf[0] = '\0';

		egQuery("?R1", iBuf, 128);


		p = iBuf;

	}
	else p = onWaf;


	k = ((int)(numDuts/32)) + 1; // Number of times to run the mask;

	if ((p2 = strchr(p, ',')) != NULL) {
		*p2 = '\0';
		p2++;
	}
	for (i = 0, j = 0; i < k; i++) {
		sscanf(p, "%ud", &ow);
		for (l = 0, owMask = 0x01; ((j < numDuts) && (l < 32)); l++, j++, owMask<<=1)                {
			if (ow & owMask)
                        {
                            activeSites[j] = 1;
                            l_allSites.push_back(j);
                        }
		}
		if (p2 == NULL) break;
		p = p2;
		if ((p2 = strchr(p, ',')) != NULL) {
			*p2 = '\0';
			p2++;
		}
	}

        getBarcodeHelper().process2DID(l_allSites);
	return K_OKAY;
}
/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

static int wafID = -1;

int eg_GetCurrentWafer(void)
{
	Tokens tokens;
	static char iBuf[128];
	int w3 = 0;

	//if (wafID == -1) {
	eg_GetCurrentWaferID(NULL); // Force the get from eg
	if (wafID >= 0) {
		char tempWafID[25] = {0};
		sprintf(tempWafID, "%d", wafID);
		tokens.push_back(std::string("OUT:") + tempWafID);
		return wafID;
	}
	// WafID must not have been found by eg_GetCurrentWaferID().
	// Try the ?W3 command. which is the sequence number of the wafer, better than nothing
	egQuery("?W3", iBuf, sizeof(iBuf));
	sscanf(iBuf, "%02d", &w3);
	tokens.push_back(std::string("OUT:") + iBuf);
	m_logger->log(tokens);
	return w3;
	//}

	return wafID;
}


/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/
char *eg_GetCurrentWaferID(char *buf)
{
	static char iBuf[128], *p, *pe;
	static char devID[128], lotID[128];
	int nM = 0, retID;

	// Query EG for the Wafer ID string.
	pe = iBuf;
	if (eg2001Mode) {
        egQuery("?W0", iBuf, sizeof(iBuf));
        ctrl().setS("Wafer Scribe", iBuf);
    } else egQuery("?W", iBuf, sizeof(iBuf));

	// Determine if string is in format:"DeviceType-LotNumber-WaferID"
	if (strlen(iBuf) > 0) {
		p = iBuf;

		while ((p = strchr(p, '-'))) { p++; nM++; }  // Gets the number of '-' in iBuf

		if (nM == 0) { // "wafer"
			wafID = atoi(iBuf);
			//	?W1: "DeviceType"
			egQuery("?W1", devID, sizeof(devID));
			//	?W2: "LotNumber"
			egQuery("?W2", lotID, sizeof(lotID));
		}

		else if (nM == 1) { // "lot-wafer"
			// sscanf(iBuf, "%s-%d", lotID, &wafID);
			strcpy(lotID, strtok(iBuf, "-"));
			sscanf(strtok(NULL,"-"), "%d", &wafID);
			//	?W1: "DeviceType"
			egQuery("?W1", devID, sizeof(devID));
		}

		else if (nM == 2) { // "device-lot-wafer"
			// sscanf(iBuf, "%s-%s-%d", devID, lotID, &wafID);
			strcpy(devID, strtok(iBuf, "-"));
			strcpy(lotID, strtok(NULL, "-"));	
			sscanf(strtok(NULL,"-"), "%d", &wafID);
		}

		else { // "unknown...-wafer"
			p = strrchr(iBuf, '-');
			p++;
			wafID = atoi(p);
			//	?W1: "DeviceType"
			egQuery("?W1", devID, sizeof(devID));
			//	?W2: "LotNumber"
			egQuery("?W2", lotID, sizeof(lotID));
		}
		if (strlen(devID) > 0)
			ph_set_device(devID);
		if (strlen(lotID) > 0)
			ph_set_lotName(lotID);
		retID = wafID;

	} else {

		//	?W1: "DeviceType"
		//	?W2: "LotNumber"
		//	?W3: "WaferID"
		// Set DeviceType
		egQuery("?W1", iBuf, sizeof(iBuf));
		if (pe != NULL) {
			ph_set_device(pe);
		} else {
			// ph_set_device("UNKNOWN");  // jla 10/4/02
		}

		// Set the Lot Number
		egQuery("?W2", iBuf, sizeof(iBuf));
		if (pe != NULL) {
			ph_set_lotName(pe);
		} else {
			// ph_set_lotName("UNKNOWN");  // jla 10/4/02
		}

		// Set the WaferID
		egQuery("?W3", iBuf, sizeof(iBuf));
		//		wafID = atoi(pe);
		retID = atoi(pe); // W3 is only a sequence number, not a wafer num, so don't put in wafID
	}

	// Return Wafer ID
	// Note: make sure valid buffer pointer was passed in, else return local buffer.
	if (buf == NULL) 
		p = iBuf;
	else 
		p = buf;

	// Format Wafer ID as two digit ID number
	sprintf(p,"%02d", retID);

	return p;
}


