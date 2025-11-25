/*!
 * \addtogroup tel_P8Driver tel_P8
 * \ingroup curiEquipModules
 *
 * \section curitel_P8Driver tel_P8 Module
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH>Communication Layer<TH>Mapping
 * <TR><TD>\ref curiNiGpibComms <TD>Yes
 * </TABLE><br>
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">tel_P8 Specific Settings
 * <TR><TH>Setting Token<th>Type</th><TH>Default Value<TH colspan="2">Description
 * <tr><td>Attempt Restart During Test</td><td>bool</td><td>TRUE</td><td>
 * During test, if the prober pauses for a long period of time, the tester
 * will try to recover by sending the "T" command again. Use "FALSE" to disable
 * this behavior.</td></tr>
 * <tr><td>POS_XY_FROM_PROBER</td><td>bool</td><td>FALSE</td><td>If true, positive x and positive y direction comes from prober else positive x and positive y direction comes from MAP_ORIGIN. </td></tr>
 * <tr><td>MAP_ORIGIN</td><td>string</td><td>"ORIGIN_TOP_LEFT"</td><td>Set to  
 *  "ORIGIN_TOP_LEFT", "ORIGIN_TOP_RIGHT", "ORIGIN_BOTTOM_LEFT", or
 *  "ORIGIN_BOTTOM_RIGHT".</td></tr>
 * <tr><td>USE_ML</td><td>bool</td><td>Defaults to true if
 *  model revision &gt;= 14.05</td><td>Needed to determine settings described below.</td></tr>
 * <tr><td>Use g</td><td>bool</td><td>FALSE</td><td>Use "g" command to get lot ID, otherwise the lotID comes from the tester.</td></tr>
 * <tr><td>Use f2</td><td>bool</td><td>FALSE</td><td>Use "f2" command to retrieve the "Set To Temperature".</td></tr>
 * <tr><td>EnableOnLotStartTemperature</td><td>bool</td><td>FALSE</td><td>Use "EnableOnLotStartTemperature" to measure the temp at the start of each lot using the query specified in "Per Die Temperature".</td></tr>
 * <tr><td>Per Die Temperature</td><td>string</td><td></td><td>Set to the query used in the sim file to see the temperature at the start of each lot.</td></tr>
 * <tr><td>Use RC</td><td>bool</td><td>FALSE</td><td>Use "RC" command to retrieve the "RC" setting.</td></tr>
 * <tr><td>Use WI</td><td>bool</td><td>FALSE</td><td>Use "WI" command to retrieve value for "Wafers Remaining"</td></tr>
 * <tr><td>Use IDR</td><td>bool</td><td>FALSE</td><td>Use "IDR" command to retrieve the "IDR" setting.</td></tr>
 * <tr><td>Get STDF Info</td><td>bool</td><td>FALSE</td><td>Allows collection of other values, requires USE_ML true.</td></tr>
 * <tr><td>Center Die</td><td>string</td><td></td><td>Requires USE_ML true.</td></tr>
 * <tr><td>Center Die Offset</td><td>string</td><td></td><td>Requires USE_ML true.</td></tr>
 * <tr><td>Card Type</td><td>string</td><td></td><td>Requires USE_ML true.</td></tr>
 * <tr><td>Card ID</td><td>string</td><td></td><td>Requires USE_ML true.</td></tr>
 * <tr><td>Handler ID</td><td>string</td><td></td><td>Requires USE_ML true.</td></tr>
 * <tr><td>Handler Type</td><td>string</td><td></td><td>Requires USE_ML true.</td></tr>
 * <tr><td>Scribe Template</td><td>string</td><td></td><td>String to determine how the scribe data will be parsed. Valid characters are '*' (ignore), 'W' (part of wafer ID), 'L' (part of lot ID), 
 *         'C' (part of the checksum).<br>
 *         The length of the template is how much of the scribe will be parsed.  The remainder of the scribe is ignored.<br>
 *         The use of this token will override other tokens that are used to get Lot and Wafer ID.</td></tr>
 * <tr><td>Scribe Checksum</td><td>string</td><td></td><td>String to hold the part of the scribe data designated with the 'C' character in the Scribe Template.</td></tr>
 * <tr><td>Scribe Auto Scan</td><td>Group-generic-string</td><td></td><td> To support the multiple wafer OCR formats, a token named 'Scribe Auto Scan' allows the user to provide multiple patterns, each with a matching template. It is a table N rows long, like:<br>
 * Pattern Template<br>
 *  [0-9A-Z]{7}\-[0-9]{2}[A-H]{1}[0-9]{1} LLLLLLL*WWCC  <br>
 *  [0-9]{4}\-[0-9]{2}\-[A-H]{1}[0-9]{1} LLLL*WW*CC  <br>
 * Driver parses a pattern and returns lot ID, wafer ID or number, and Checksum information.
 * If user get another format from wafer OCR, add the format into the curi_conf.xml file as example. <br>
 * case 1 : C301832-02D2,  case 2 : 3664-12-B4 <br>
 * \code
    <Settings>
        <Settings Group="Scribe Auto Scan">
           <generic from="1" to="[0-9A-Z]{7}\-[0-9]{2}[A-H]{1}[0-9]{1} LLLLLLL*WWCC"/>
           <generic from="2" to="[0-9]{4}\-[0-9]{2}\-[A-H]{1}[0-9]{1} LLLL*WW*CC"/>
        </Settings>
    </Settings>\endcode
 * <tr><td>INVERT ML X_COORD</td><td>bool</td><td>FALSE</td><td>Invert the ML Codes site offset in the X Direction.<br>
 *         This will flip the x offset for each site from the reference die.</td></tr>
 * <tr><td>INVERT ML Y_COORD</td><td>bool</td><td>FALSE</td><td>Invert the ML Codes site offset in the Y Direction.<br>
 *         This will flip the y offset for each site from the reference die.</td></tr>
 * <tr><td>Initial wafer SRQ</td><td>string</td><td></td><td>This setting must be set according to the Prober's "Initial Wafer SRQ" setting.
 *         It can be found under [GPIB PARAMETER SETTING] of the prober to determine if first wafer of lot is indicated with SRQ4a and SRQ46 or just SRQ46.<br>
 *         Valid choices are "46+4A", "46", or "4A".</td></tr>
 * <tr><td>SuppressEOWonSOW</td><td>bool</td><td>FALSE</td><td>If FALSE,the driver will try to recover from a prober hang that leads to a wafer load done event being sent while the driver is still waiting for an end of wafer. Set this to TRUE if you do not want to attempt to recover from the prober hang (the old behavior).</td></tr> 
 * <tr><td>Unload Wafer Command Delay</td><td>string</td><td>0.0</td><td>Delay to wait (in seconds) before sending the wafer Unload/U command to the prober.</td></tr>
 * </TABLE>
 *
 * \note This driver defaults the "Binning Mode" global setting to "Hex".
 *       The other setting to use for Binning Mode is "Parallel" or "Pass Fail".
 *
 * \sa \ref curiAllEquipSettings
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">Settings Retrieved from Robot
 * <TR><TH>Setting Token<th>Type</th><TH>Description
 * <tr><td>Wafers Remaining</td><td>long</td><td>Requires "Use WI" true.</td></tr>
 * <tr><td>RC</td><td>string</td><td>Requires "Use RC" true.</td></tr>
 * <tr><td>IDR</td><td>string</td><td>Requires "Use IDR" true.</td></tr>
 * <tr><td>Over Drive</td><td>string</td><td>Die Overdrive value</td></tr>
 * <tr><td>Equipment Temperature</td><td>string</td><td>Equipment temperature</td></tr>
 * <tr><td>Wafer Scribe</td><td>string</td><td>Wafer Scribe</td></tr>
 * </TABLE>
 *
 * \par Example Configuration File Entry
 *
 * \code
    <Equipment EquipmentName="TEL Series"  Library="tel_P8" MappingEquipment="TRUE">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="5">
                <!-- boolSetting token="USE_IBCLR" value="FALSE"/ -->
            </GPIB_IF>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin> 7</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <boolSetting token="Equipment Sets Lot ID" value="TRUE"/>
            <boolSetting token="Equipment Sets Map ID" value="TRUE"/>
            <boolSetting token="Equipment Sets SubLot ID" value="TRUE"/>
            <!-- When the start button is pressed, the "T" at the end of the sequence, 
                  use the following to disable this first "T" command -->
            <!-- boolSetting token="AutoStart" value="FALSE"/ -->

            <!-- During test, if the prober pauses for a long period of time, the tester
                 will try to recover by sending the "T" command again, this can be disabled
                 with the following setting -->
            <!-- boolSetting token="Attempt Restart During Test" value="FALSE"/-->

            <!-- The default value is "Hex" -->
            <!-- stringSetting token="Binning Mode" value="Parallel"/ -->

        </Settings>
    </Equipment>
 * \endcode
 *
 * \par TEL Prober GPIB Settings
 * The following table shows TEL Prober GPIB Settings known to work with the default "TEL Series" Equipment.
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">TEL Prober GPIB Parameter Settings
 * <TR><TH>Parameter<th>Setting</th><TH>Description
 * <tr><td>GPIB Address</td><td>5</td><td>GPIB Address must match the curi_conf.xml file for that equipment.</td></tr>
 * <tr><td>Terminator</td><td>CRLF-EOI</td><td>CR and LF are added at the end of the command. 
 * EIO status is set when the last byte (LF) is output.</td></tr>
 * <tr><td>Coordinate Update Method (I,J command)</td><td>Do Not Update</td><td>Do not update coordinates under any condition.</td></tr>
 * <tr><td>Z Position After XY Stage</td><td>Down Position</td><td>Stop in the down position regardless of the position before drive.</td></tr>
 * <tr><td>Drive Off Wafer With X,Y,I,J,b</td><td>No</td><td>Do not drive if transfer destination is off wafer.</td></tr>
 * <tr><td>Count Pass/Fail With the r,Q Command</td><td>Yes</td><td>r command counts fail; Q command counts pass.</td></tr>
 * <tr><td>Output T-START Signal with the Q,r command</td><td>Yes</td><td>The TTL tester interface test start signal will be output.</td></tr>
 * <tr><td>Process Q and r the same way after T-COMP signal is inupt</td><td>No</td><td>This function is not supported.</td></tr>
 * <tr><td>Use SRQ43(H) or C3(H) after Z when using profiler</td><td>43(H)</td><td>This function is not supported.</td></tr>
 * <tr><td>Output SRQ48(H) at carrier end</td><td>Yes</td><td>Select whether to output SRQ48(H) or not when probing 
 * has finished for all wafers in the cassette.</td></tr>
 * <tr><td>Initial wafer SRQ</td><td>46(H)+4A(H)</td><td>Select whether or not the start of the initial wafer is indicated with SRQ4a and SRQ46 or just SRQ46.</td></tr>
 * <tr><td>Output SRQ of Command/Parameter error</td><td>No</td><td>Error SRQ is not output.</td></tr>
 * <tr><td>Auto unload with alignment error signal or with the u,U command</td><td>Auto</td><td>
 * Unload without waiting for the u or U command.</td></tr>
 * <tr><td>Output SRQ4E(H) at lot end</td><td>No</td><td>Choose whether to output Assist SRQ4E(H) when lot-end assist is generated.</td></tr>
 * <tr><td>SRQ4D(H) Output count at consecutive failures</td><td>Not output</td><td>SRQ4D(H) is not output.</td></tr>
 * <tr><td>Correspond to p1,p2 command</td><td>No</td><td>Do not support "p1" or "p2" command.</td></tr>
 * <tr><td>Output SRQ4E(H) of Assist During PMI</td><td>No</td><td>Do not output SRQ4E(H) for assist during PMI.</td></tr>
 * <tr><td>Output SRQ4E(H) of Assist During IDI</td><td>No</td><td>Do not output SRQ4E(H) for assist during IDI.</td></tr>
 * <tr><td>Z Position at Initial Die</td><td>Separate</td><td>Z axis when it moved to the Initial Die will be separate position. 
 * Prober needs Z command to contact.</td></tr>
 * <tr><td>Output SRQ62(H) at the StopSW make testing stop</td><td>Yes</td><td>Output SRQ62(H) when the prober stopped the 
 * movement of X/Y stage transfer command by Stop switch.</td></tr>
 * </TABLE>
 *
 * There are cases in which the parameters below are not supported depending on the prober software revision. 
 * Refer to the GPIB manual for the TEL Prober for details. (*) in Setting is the operation when the software 
 * revision doesn't support the parameter.
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">TEL Equipment GPIB Parameter Settings (cont)
 * <TR><TH>Parameter<th>Setting</th><TH>Description
 * <tr><td>Adapt to the IG Version 2.4 or higher</td><td>No</td><td>No Description..</td></tr>
 * <tr><td>Output SRQ47(H) at the Off Wafer With X,Y,I,J,b</td><td>(*)No</td><td>Reply with SRQ4F(H).</td></tr>
 * <tr><td>Output SRQ5D(H) before execute PMI</td><td>(*)No</td><td>Not outputting SRQ5D(H) before PMI executing.</td></tr>
 * <tr><td>Issue TTL T-Start with 'T' command</td><td>(*)No</td><td>Not outputting the T-START signal.</td></tr>
 * <tr><td>Issue SRQ69(H) or SRQ48(H) when lot finished</td><td>(*)SRQ48(H)</td><td>SRQ48(H) is output.</td></tr>
 * <tr><td>Reply to the 'A' command</td><td>With sign</td><td>Always outputs with a sign regardless of the X/Y coordinate values.</td></tr>
 * <tr><td>Output SRQ41(H), 42(H) at the Off Wafer with I,J</td><td>(*)No</td><td>Output SRQ4F(H).</td></tr>
 * <tr><td>Output SRQ4E(H) at alignment error</td><td>(*)No</td><td>Not outputting SRQ4E(H).</td></tr>
 * <tr><td>Output SRQ4C(H) at auto-unload on alignment error</td><td>No</td><td>Not outputting SRQ4C(H).</td></tr>
 * <tr><td>Output SRQ5D(H) before execute alignment in the Z command</td><td>(*)No</td><td>Not outputting SRQ5D(H) 
 * before alignment is executing.</td></tr>
 * <tr><td>SDC command</td><td>(*)Effective</td><td>Initializes GPIB device when SDC is received from teh controller.</td></tr>
 * <tr><td>Output SRQ5D(H) before execute alignment in the index command</td><td>(*)No</td><td>Not outputting SRQ5D(H) 
 * before execution of alignment or preheating.</td></tr>
 * <tr><td>Output SRQ4E(H) during Assist/Error</td><td>Yes</td><td>No Description.</td></tr>
 * <tr><td>GPIB Enhanced Log</td><td>Standard</td><td>No Description.</td></tr>
 * <tr><td>Output SRQ4F(H) at out of stage limit for X,Y,I,J,b</td><td>No</td><td>No Description.</td></tr>
 * <tr><td>Move Z down to separate pos. before SRQ4B(H)</td><td>No</td><td>No Description.</td></tr>
 * <tr><td>Direction after receiving 'b' command</td><td>Right</td><td>No Description.</td></tr>
 * </TABLE>

 *
 */
// tel_P8.cpp : Defines the initialization routines for the DLL.

// platform must be first header for VS compilation to work
#include "cmos_curi_platform.h"
#include "cmos_PrecisionTimer.h"
#include "curi_logging.h"
#include <algorithm>
#include <cmos_curi_barcode.h>

using namespace curi;

#ifdef KALOS_KPH_MODE

#include <kph.h>

int tel_GetCurrentWafer(void);
char *tel_GetCurrentWaferID(char *wafID);
std::string tel_bin_to_str(int bin);//char *tel_bin_to_str(int bin, char *str);
int tel_SetAlarm(void);
int tel_ClearAlarm(void);
int ML2INT(char *s);
int tel_ChuckUp(void);
int tel_ChuckDown(void);
int tel_UnloadWafer(void);
bool m_firstTestAfterInit = false;
bool m_binaryBinning = false;
bool m_binHardBin = true;
bool m_passFailOnly =false;
bool m_inProbeWaitPhase =false;
bool m_AutoRestartAttempt = true; 

#else // (!defined(KALOS_KPH_MODE) && (defined(WIN32) || defined(_WINDOWS)))

#include <kph2curi_helper.h>
#include <cmos_PrecisionTimer.h>
#include <queue>

#define kph_initialize    theHandler::kph_init
#define kph_start         theHandler::kph_go
#define kph_DevReady      theHandler::kph_isReady
#define kph_SendBinInfo   theHandler::kph_binOut
#define tel_bin_to_str	  theHandler::bin_to_str

#define tel_ChuckUp       theHandler::connectDevice
#define tel_ChuckDown     theHandler::disconnectDevice
#define tel_UnloadWafer   theHandler::noop_unload
#define tel_SetAlarm      theHandler::noop_SetAlarm
#define tel_ClearAlarm    theHandler::noop_ClearAlarm
#define tel_GetWaferSetup theHandler::tel_GetWfrSetup
#define tel_ParseScribeData  theHandler::ParseScribeData
#define tel_tellProberToIndex  theHandler::tellProberToIndex
#define tel_initRSTAT         theHandler::initRSTAT
#define tel_finishRSTAT       theHandler::finishRSTAT

// Must add these to the callbacks.
#define tel_GetCurrentWafer    theHandler::GetCurrentWaferNumber
#define tel_GetCurrentWaferID    theHandler::GetCurrentWaferID

#define ia_set_GetCurrentWafer_func(a) {}
#define ia_set_GetCurrentWaferID_func(a) {}
#define ia_set_SetAlarm_func(a) {}
#define ia_set_ClearAlarm_func(a) {}



class theHandler : public kph_helper {
    char m_idBuffer[1024]; 
	std::string m_lotID;
        std::string m_waferID;  // used in scribe template.
	bool m_isEow;
	bool m_firstTestAfterInit;
	bool m_binaryBinning;
	bool m_binHardBin;
	bool m_passFailOnly;
	bool m_inProbeWaitPhase;
	bool m_AutoRestartAttempt;
	int m_mapNumber;
        int m_lotNumber;  // used in scribe template.
	bool m_needMapNumber;
        bool m_scribeInfoSet;  // used in scribe template
	std::string m_dieIndex;
	std::string m_overDrivePerDevice;
	std::string m_chuckTempPerDevice;
        std::string m_scribeTemplate;  // used in scribe template
        std::string m_scribeAutoScan;  // used in scribe auto scan
	bool m_useRC;
	bool m_useWI;
	bool m_useIDR;
	bool m_useg;

	DI_WAFER_ORIGIN m_l_origin;
	SUBSTRATE_TYPE m_substratetype;
	float m_revF;
	bool  m_useML;
	bool m_InvertXCoord;
	bool m_InvertYCoord;
        bool m_needStartWaferWork;
        bool m_suppressEOWonSOW;
	
	std::string& ph_set_lotName(char *lotID) 
        {
	    m_lotID = lotID;
	    ctrl().setS("equipLotID", m_lotID); // set the global lotID to this so it can be read at mapStart.
	    return m_lotID; 
	}
	bool ph_EOW(void) {return m_isEow; }
	std::string bin_to_str(int bin);	//char *bin_to_str(int bin, char *str);
        bool m_need46;
        bool m_need4a;
        Logger *m_logger;
        bool m_useRSTAT;
        bool m_useMapIDAsLotID;
	bool m_showDebugInfo;
        int m_unloadWaferDelayMs; // delay in ms
        std::queue< std::pair< std::string, int > > m_delayedWrite;

        inline int runDelayedWrite() {
            int retCode = 0;
            // If there are commands in the queue, then get *only* the first
            // delay, apply it (if any) and run the command when the delay has expired.
            // And of course, pop the command from the queue
            if(!m_delayedWrite.empty()) {
                const std::pair< std::string, int > delayed_write(m_delayedWrite.front());
                if(delayed_write.second > 0) {
                    _SLEEP_MSEC_(delayed_write.second);
                }
                retCode = ctrl().curiWrite(delayed_write.first);
                m_delayedWrite.pop();
            }
            return retCode;
        }

        inline int pushDelayedWrite(const std::string& cmd, const int delayMs=0) {
            m_delayedWrite.push(std::make_pair(cmd, delayMs));
            return m_delayedWrite.size();
        }
        
public:
	theHandler(curi::plugins::equipment_controller& ctrl, const std::string& name, const std::string& rev) : kph_helper(ctrl, name, rev), m_logger(NULL) { 
        m_idBuffer[0] = '\0'; 
        m_isEow = false; 
        m_lotID = "UnknownLot"; m_waferID = ""; m_firstTestAfterInit = false;
	m_binaryBinning = true; m_binHardBin = true; m_passFailOnly = false; m_inProbeWaitPhase = false;
	m_AutoRestartAttempt = true;
	m_mapNumber = 0;
        m_lotNumber = 0;
	m_needMapNumber = true;
	m_scribeInfoSet = false;
	m_dieIndex = "";
	m_overDrivePerDevice = "";
	m_chuckTempPerDevice = "";
	m_scribeTemplate = "";
	m_scribeAutoScan = "";
	m_useRC = false;
	m_useWI = false;
	m_useIDR = false;
	m_useg = false;
	m_useML = false;
	m_InvertXCoord = false;
	m_InvertYCoord = false;
	m_need46 = false;
	m_need4a = false;
	m_substratetype = SUBSTRATETYPE_WAFER;
        m_needStartWaferWork = false;
        m_suppressEOWonSOW = false;
        m_useRSTAT = false;
        m_useMapIDAsLotID = false;
	m_showDebugInfo = false;
	std::string equipment_name("");
	ctrl.getS("Validated Equipment Name", equipment_name);
	bool enable_logging(false);
	m_logger = new Logger(ctrl.getB("CURI Logging", enable_logging), equipment_name);
	m_unloadWaferDelayMs = 0;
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

	int connectDevice(void);
	int disconnectDevice(void);
	int noop_unload(void);
	int noop_SetAlarm(void);
	int noop_ClearAlarm(void);
	kph_return tel_GetWfrSetup();
        bool ParseScribeData();
        bool tellProberToIndex();
        bool initRSTAT();
        bool finishRSTAT();

	bool onLotStart(std::string& lotID, CURI_LONG& lotNumber) {

	    std::string reply("");
            std::string l_mapID("");
	    // If there isn't a scribe template then get the data the original way.

#if defined(_unison_) && defined(__x86_64__)
	    if (m_scribeTemplate.empty() && m_scribeAutoScan.empty() ) {
#else
	    if (m_scribeTemplate.empty()) {
#endif
		l_mapID = GetCurrentWaferID(m_idBuffer);
		lotID = m_useMapIDAsLotID ? l_mapID : m_lotID;
		lotNumber = GetCurrentWaferNumber();
		m_needMapNumber = true;
		if (m_useg) {
			reply = lotID;
			if (ctrl().curiQuery("g", reply)) {
				lotID = reply.substr(3);
                                lotID.erase(std::remove_if(lotID.begin(), lotID.end(), ::isspace), lotID.end());
			}
		}
	    }
	    else {
		if (!tel_ParseScribeData()) return false;
		lotID = m_lotID;
		lotNumber = m_lotNumber;		
	    }

	    // Temperature stuff
	    bool b = false; 
	    ctrl().getB("Use f2", b);
	    reply = "";
	    if (b && ctrl().curiQuery("f2", reply)) {
		double l_setTo = 0.0;
		if (1 == sscanf(reply.c_str(), "%lf", &l_setTo)) ctrl().setD("Set To Temperature", l_setTo);
	    }

	    bool onLotStartEnabledTemperature = false;
	    ctrl().getB("EnableOnLotStartTemperature", onLotStartEnabledTemperature);
	    if (onLotStartEnabledTemperature && (m_chuckTempPerDevice.length() > 0) && ctrl().curiQuery(m_chuckTempPerDevice, reply)) {
		double l_chuckTemp = 0.0;
		if (1 == sscanf(reply.c_str(), "%lf", &l_chuckTemp)) ctrl().setD("Equipment Temperature", l_chuckTemp);
	    }

	    return true;
	}

	bool onSubLotStart(std::string& subLotID, CURI_LONG& subLotNumber) {
	    Tokens tokens;
	    tokens.push_back("LEVEL:NOTE");
#if defined(_unison_) && defined(__x86_64__)
	    if (m_scribeTemplate.empty() && m_scribeAutoScan.empty()) {
#else
	    if (m_scribeTemplate.empty()) {
#endif
		subLotNumber = m_mapNumber = GetCurrentWaferNumber();
		m_needMapNumber = false;
		char buf[256];
		sprintf(buf, "%02d", m_mapNumber);
		subLotID = buf;
		tokens.push_back("no scribe template");

	    }
	    else {
		if (!m_scribeInfoSet && !tel_ParseScribeData()) {
			tokens.push_back("OUT:FALSE");
			m_logger->log(tokens);	
			return false;
		}
		if (!m_scribeInfoSet) {
			tokens.push_back("OUT:FALSE");
			m_logger->log(tokens);
			return false;
		}
		subLotNumber = m_mapNumber;
		char buf[256];
		sprintf(buf, "%02d", static_cast<int32_t>(subLotNumber));
		subLotID = buf;
	    }
		char tempSubLotNumber[25] = {0};
		sprintf(tempSubLotNumber, "%" _CURI_STRINGIFY_(_CURI_LONG_FS_), subLotNumber);
		tokens.push_back("OUT:" + subLotID + ":" + tempSubLotNumber);

	    m_logger->log(tokens);
	    return true;
	}

	bool onMapStart(std::string& mapID, CURI_LONG& mapNumber) {
	    Tokens tokens;
	    tokens.push_back("LEVEL:NOTE");
#if defined(_unison_) && defined(__x86_64__)
	    if (m_scribeTemplate.empty() && m_scribeAutoScan.empty()) {
#else
	    if (m_scribeTemplate.empty()) {
#endif
		if (m_needMapNumber) { mapNumber = m_mapNumber = GetCurrentWaferNumber(); }
		else mapNumber = m_mapNumber;
		m_needMapNumber = true; // Sub lot would have triggered this.
		sprintf(m_idBuffer, "%d", static_cast<int32_t>(mapNumber));
		mapID = GetCurrentWaferID(m_idBuffer);

	    }
	    else {
		if (!m_scribeInfoSet && !tel_ParseScribeData()) {
	            tokens.push_back("OUT:FALSE");
	            m_logger->log(tokens);
	            return false;
	        }
	    if (!m_scribeInfoSet) {
            tokens.push_back("OUT:FALSE");
            m_logger->log(tokens);
            return false;
        }
        mapID = m_waferID;
        mapNumber = m_mapNumber;
    }
    if (m_useMapIDAsLotID)
        ctrl().setS("equipLotID",mapID);

    if (m_useRC) {
        std::string reply("");
        if (ctrl().curiQuery("RC", reply)) {
            ctrl().setS("RC", reply);
        }
    }

		if (m_useWI) {
			std::string reply("");
			if (ctrl().curiQuery("WI", reply)) {
				int32_t wafLeft = -1;
				if (1 != sscanf(reply.substr(0, 2).c_str(), "%d", &wafLeft)) wafLeft = -1;
				ctrl().setL("Wafers Remaining", wafLeft);
			}
		}

		if (m_useIDR) {
			std::string reply("");
			if (ctrl().curiQuery("IDR", reply)) {
				ctrl().setS("IDR", reply);
			}
		}

		char tempMapNumber[25] = {0};
		sprintf(tempMapNumber, "%" _CURI_STRINGIFY_(_CURI_LONG_FS_), mapNumber);
	        tokens.push_back("OUT:" + mapID + ":" +tempMapNumber);
	        m_logger->log(tokens);
		m_isEow = false;
		return true;
	}

        bool onMapEnd(const std::string& mapID, CURI_LONG mapNumber) {
	    Tokens tokens;
	    m_logger->log(tokens);
            m_scribeInfoSet = false;
	    return true;
	}

    	bool onLotEnd(const std::string& ID, CURI_LONG lotNumber) {
	    Tokens tokens;
	    m_logger->log(tokens);
	    m_scribeInfoSet = false;
	    return true;
	}

};

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& ctrl) 
{
	theHandler *handler = new theHandler(ctrl, "TEL_Series", "1.4");
	return handler;
}

CMOS_CURI_CLEAR_EQUIPMENT curi_clear_equipment(curi::plugins::equipment* thisRobot)
{
    if (NULL == thisRobot) return false;
    delete (theHandler *) thisRobot;
    return true;
}

#endif

bool scan_xy_string(char *xyStr, int *x, int *y);



#define SRQ_X_DRIVE_COMPLETE	0x41
#define SRQ_Y_DRIVE_COMPLETE	0x42
#define SRQ_Z_UP_COMPLETE		0x43
#define SRQ_Z_DOWN_COMPLETE		0x44
#define SRQ_MARKING_COMPLETE	0x45
#define SRQ_TEST_FIRST_DIE		0x46
#define SRQ_INDEX_COMPLETE		0x47
#define SRQ_LOT_END				0x48
#define SRQ_TEST_PREP_COMPLETE	0x49
#define SRQ_FIRST_WAFER			0x4a
#define SRQ_END_WAFER			0x4b
#define SRQ_ALIGNMENT_ERROR		0x4c
#define SRQ_CONT_FAIL_ERROR		0x4d
#define SRQ_PROBER_ASSIST		0x4e
#define SRQ_OFF_WAFER			0x4f
#define SRQ_PROBER_ERROR		0x50
#define SRQ_TEST_PREP_ERROR		0x51
#define SRQ_PARM_RECV_COMPLETE	0x52
#define SRQ_Z_LIMIT				0x53
#define SRQ_RECEIVED_PASS		0x58
#define SRQ_PROCESS_COMPLETE		0x59
#define SRQ_PROBER_PAUSED		0x62
#define SRQ_FAILMORE			0x63
#define SRQ_MANUAL_TEST			0x68

static int	maxSpollCount = 20;	// wait for maxSpollCount * timeout(T3s).


int ML2INT(char *s)
{
	int retVal = 0;
	char c1, c2;

	c1 = s[0]; c1 &= 0x1F;
	c2 = s[1]; c2 &= 0x0F;

	retVal |= c1; retVal <<= 4;
	retVal |= c2;

	if (s[0] & 0x020) retVal |= ~(0x01FF);

	return retVal;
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

int tel_configGpib(void)
{

#if 0
	gpibConfig(ph_GPIB_dev(), 3, T10s);	  // timeout
	gpibConfig(ph_GPIB_dev(), 4, 1);	  // no EOT on writes
	gpibConfig(ph_GPIB_dev(), 6, 0);	  // no parallel poll
	gpibConfig(ph_GPIB_dev(), 12, 1);	  // EOS detection disabled
	gpibConfig(ph_GPIB_dev(), 13, 0);	  // no EOI with EOS
	gpibConfig(ph_GPIB_dev(), 15, 0xA);   // EOS char = LF
	gpibConfig(ph_GPIB_dev(), 19, 0);	  // gpibRead byte swapping disabled      
	gpibConfig(ph_GPIB_dev(), 20, 0);	  // ibwrt byte swapping disabled
	gpibConfig(ph_GPIB_dev(), 24, 4);	  // serial poll timeout 300 us
#endif
	//    gpibConfig(ph_GPIB_dev(), 13, 1);	  // no EOI with EOS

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

kph_return kph_initialize(void)
{
	Tokens tokens;
	ctrl().getB("ShowDebugInfo", m_showDebugInfo);
	//	ia_set_if_config_func(tel_configGpib); // Should be taken care if by kph.dll now
	ia_set_GetCurrentWafer_func(tel_GetCurrentWafer);
	ia_set_GetCurrentWaferID_func(tel_GetCurrentWaferID);

	ia_set_SetAlarm_func(tel_SetAlarm);// added for alarm, May 25,2004
	ia_set_ClearAlarm_func(tel_ClearAlarm);// added for alarm, Aug 26,2004

	std::string initialSRQ("");
	ctrl().getS("Initial wafer SRQ", initialSRQ);
	if (!initialSRQ.empty()) {
		m_need46 = initialSRQ.find("46") != std::string::npos;
		m_need4a = (initialSRQ.find("4a") != std::string::npos) || (initialSRQ.find("4A") != std::string::npos);
	}
        ctrl().getB("SuppressEOWonSOW", m_suppressEOWonSOW);
	m_logger->log(tokens);
	return 1;
}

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
unsigned int Tokenize(const std::string& SplitString, std::vector<std::string>& Tokens, const std::string& Delimiters) {
    char * split_str  = new char[SplitString.length()+1];
    char * delimiters = new char[Delimiters.length()+1];
    char * ptr;

    Tokens.clear();
    strcpy (split_str,  (std::string(SplitString).c_str()));
    strcpy (delimiters, (std::string(Delimiters).c_str()));

    ptr = strtok(split_str, delimiters);
    while (ptr != NULL) {
        Tokens.push_back(std::string(ptr));
        ptr = strtok(NULL, delimiters);
    }
    return(Tokens.size());
} // End Tokenize()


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

kph_return kph_start(void) { // This function is called when the start button is pressed on Front Panel
	Tokens tokens;
	char res[512], *p, buf[512];
	p = res;

	clearGPIB_buffer();

	_SLEEP_SEC_(1); // need to wait for ibclr in clearGPIB_buffer

	ph_set_subStrateType(m_substratetype);

	std::string strBuf("TRUE");

	if (ph_get_kpi_string("INVERT ML X_COORD", strBuf)) {
		if (_STRNICMP_("TRUE", strBuf.c_str()) == 0) m_InvertXCoord = true;
	}
	
	if (ph_get_kpi_string("INVERT ML Y_COORD", strBuf)) {
		if (_STRNICMP_("TRUE", strBuf.c_str()) == 0) m_InvertYCoord = true;
	}

	if (ph_get_kpi_string("Attempt Restart During Test", strBuf)) {
		if (_STRNICMP_("FALSE", strBuf.c_str()) == 0) m_AutoRestartAttempt = false;
	}

	// The default Binning Mode is "Hex" So if it is not defined in curi_conf.xml 
	// the value will be "Hex"
	strBuf = "Hex";
	if (ph_get_kpi_string("Binning Mode", strBuf)) {
		if (_STRNICMP_("Parallel", strBuf.c_str()) == 0) m_binaryBinning = false;  // Checks "Parallel" and "Parallel with bin 0"
		else if (_STRNICMP_("Pass Fail", strBuf.c_str()) == 0) m_passFailOnly = true;
	}

	if (ph_get_kpi_string("BIN_TYPE", strBuf)) {
		if (_STRNICMP_("SOFT", strBuf.c_str()) == 0) m_binHardBin = false;
	}

	// Get the Scribe Template if it exists
	m_scribeTemplate = "";
	ph_get_kpi_string("Scribe Template", m_scribeTemplate);
	m_scribeAutoScan = "";
#if defined(_unison_) && defined(__x86_64__)
	ph_get_kpi_string("Scribe Auto Scan", m_scribeAutoScan);
#endif

    m_dieIndex = "";
    ph_get_kpi_string("Die Index", m_dieIndex);
    m_overDrivePerDevice = "";
    ph_get_kpi_string("Per Die OverDrive", m_overDrivePerDevice);

    m_chuckTempPerDevice = "";
    ctrl().getS("Per Die Temperature", m_chuckTempPerDevice);

    m_useRC = false;
    m_useWI = false;
    m_useIDR = false;
    m_useg = false;

    ctrl().getB("Use RC", m_useRC);
    ctrl().getB("Use WI", m_useWI);
    ctrl().getB("Use IDR", m_useIDR);
    ctrl().getB("Use g", m_useg);
    ctrl().getB("Use Map ID as Lot ID", m_useMapIDAsLotID);

    double delay(0.0);
    if(ctrl().getD("Unload Wafer Command Delay", delay)) {
        m_unloadWaferDelayMs = static_cast< int >(delay * 1000);
    }
    else {
        m_unloadWaferDelayMs = 0;
    }

    //
    // Get the Machine ID.
    //

    if (phQuery("F", res, sizeof(res)) < 0) {
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;
    }


    ph_set_machineNumber(res);

    char mName[32], rev[32], mType[32], revh[32];
    std::string model("");

    m_revF = 0.0;
    m_useML = false;

    memset(mName, 0, 32);
    memset(rev, 0, 32);
    memset(mType, 0, 32);


    if (ph_get_kpi_string("Commands Version", strBuf)) {
	strcpy(mName, res);
	strcpy(mType, "FixedVersion");
	strcpy(rev, strBuf.c_str());
    }
    else {
        if (phQuery("?V2", res, sizeof(res)) == 0) {
            memset(res, 0, sizeof(res));
            // NOTE : "?V" is deprecated and usage of ?V2 is encouraged
            if (phQuery("?V", res, sizeof(res)) == 0) {
                tokens.push_back("OUT:FALSE");
                m_logger->log(tokens);
                return false;
            }
        }
        p = strchr(res, ',');
        if (p) {
            *p = '\0'; p++;
            strcpy(mName, res);

            char *p2 = p;
            p = strchr(p2, ',');

            if (p) {
                *p = 0; p++;
                strcpy(rev, p2);
                strcpy(revh, p2);
                char *p2 = p;
                p = strchr(p2, ',');

                if (p) {
                    *p = 0; p++;
                    strcpy(mType, p2);
                }
            }
        }


        int sl = strlen(mName);

        if ((sl > 0) && (sl < 32)) {
            p = mName; p += sl;
            p--;
            while (sl && ((*p == ' ') || (*p == '\t'))) {*p = '\0'; p--; sl--; }
        }
    }

    p = rev; p += 7;
    char *p2 = strchr(p, '-');
    if (p2) *p2 = '\0';


    sscanf(p, "%f", &m_revF);

    model = mName;
    model += " (";
    model += mType;
    model += ") ";
    model += rev;
    //sprintf(model, "%s (%s) %s", mName, mType, rev);

    ph_set_model(model.c_str());
    kph_dlog_key_value("LONG_MODEL_NAME", model);

    if (m_revF >= 14.05) m_useML = true;

    if (ph_get_kpi_string("USE_ML", buf)) {
        if (_STRNICMP_("FALSE", buf) == 0) m_useML = false;
        else if (_STRNICMP_("0", buf) == 0) m_useML = false;
        else if (_STRNICMP_("TRUE", buf) == 0) m_useML = true;
    }

    std::string refS("Xyy00-P014.08-Tx");
    std::string newS(revh);
    if ( refS.compare(newS) <= 0  )  m_useRSTAT = true;

    // When the RSTAT command has been integrated on a prober then this comment can be deleted
    // as well as m_useRSTAT = false below. But until then keep the RSTAT command disabled
    // and only allow it enabled thru the use of the "Use Remote Start" token set to true.
    m_useRSTAT = false;

    if (ph_get_kpi_string("Use Remote Start", buf)) {
        if (_STRNICMP_("FALSE", buf) == 0) m_useRSTAT = false;
        else if (_STRNICMP_("TRUE", buf) == 0) m_useRSTAT = true;
    }

    bool remoteStarted = false;
    if (m_useRSTAT){
        remoteStarted = tel_initRSTAT();
        if(!remoteStarted) {
            tokens.push_back("OUT:FALSE");
            m_logger->log(tokens);
            return false;
        }
    }

	
	if(tel_GetWaferSetup() == false) {// Micronas
		tokens.push_back("OUT:FALSE");
		m_logger->log(tokens);
		return false;
	}

	// set the Robot ID if available.
	std::string l_reply("");
	std::string l_cmd("");
	if (ctrl().getS("RobotIDCommand", l_cmd)) {
        // if RobotID command is ?V or ?V2 the id is part of the value from the phQuery above
        std::string robotIDCommand("?V");
        std::string specializedReply("");
        if ((l_cmd.compare(0, robotIDCommand.length(), robotIDCommand) == 0) && (((((l_cmd.compare(0, 3, "?V ") == 0)) && (l_cmd.length() > 3)) || 
                                                                                  (((l_cmd.compare(0, 4, "?V2 ") == 0)) && l_cmd.length() > 4)))) {
            std::string new_cmd(l_cmd);
            std::string param(l_cmd);
            size_t found = l_cmd.find_first_of(" ");
            if ((found != std::string::npos)) {
                new_cmd.assign(l_cmd, 0, found);
                param.assign(l_cmd, found+1, l_cmd.size());
            }

            ctrl().curiQuery(new_cmd, l_reply);
            std::vector<std::string> vectorOfReplies;
            Tokenize(l_reply, vectorOfReplies, ",;");

            std::vector<int> desiredTokens;
            for (std::string::iterator it = param.begin(); it != param.end(); ++it) {
                char l_num[4];
                sprintf(l_num, "%c", *it);
                desiredTokens.push_back(atoi(l_num));
            }

            size_t currentToken = 0;
            while (currentToken < desiredTokens.size()) {
                specializedReply.append(vectorOfReplies[desiredTokens[currentToken++]]);
                if (currentToken != desiredTokens.size()) {
                    specializedReply.append(",");
                }
            }
            ctrl().setS("RobotID", specializedReply);
        }
        else {
            ctrl().curiQuery(l_cmd, l_reply);
            ctrl().setS("RobotID", l_reply);
        }
	}

        if (remoteStarted) {
            if( tel_finishRSTAT() == true ) {
                tokens.push_back("OUT:TRUE");
                m_logger->log(tokens);
                return true;
            }
        }

	//JR 5/22/06  


	//
	// END GIL UPDATE 28 Jan 2003
	// 
	//
	// Send Test Start signal to indicate Start button has been pressed.
	//
	if (ph_autoStart()) phWrite("T"); // Send 'T' for Test Start. kph_DevReady() will check for this.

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
	int spoll;
	static char buf[512], *p;
	static int spollCount = 0;
        static int l_cacheSRQ = -1;
	int l_isRetest = 0;
        std::vector<uint32_t> l_allSites;

        runDelayedWrite(); // send commands after long waits for the prober before the next start

        if(m_needStartWaferWork){
            m_needStartWaferWork = false;
            tel_GetWaferSetup(); // this makes sure that "G"-command is done after SRQ 0x4A & 0x46 
            phWrite("T"); // Send 'T' for Test Start. Next pass through will check for contact.
            return DEV_NOT_READY;
        }

        /* SPR169699 for probers that are set to output a 0x4a and 0x46
         * on first wafer of lot, need to cache the 0x46 when handling 0x4a
         * so onLotStart can be called from SRQ_FIRST_WAFER (0x4a) */
        if (l_cacheSRQ != -1)
        {
            spoll = l_cacheSRQ;
            l_cacheSRQ = -1;
        }
        else
        {
            spoll = ph_directRSP();
	    if ((spoll & SRQ_VALID) != SRQ_VALID) {
		// This ph_serial_poll() does an ibwait, which is helpful to
		// insure the device waits long enough for an answer from
		// the prober.
		spoll = ph_serial_poll();
	    }
        }

	if ((spoll & SRQ_VALID) != SRQ_VALID) {
		if (!m_AutoRestartAttempt) {
			tokens.push_back("OUT:FALSE");
			m_logger->log(tokens);
			return DEV_NOT_READY;
		}
		spollCount++;
		// If the number of attempts to communcate with the prober results
		// in no responce more than masxSpollCount times, then send the "T" command
		// to start testing. This command responds with the Z status
		// of the prober over serial poll, and thus should allow for the
		// prober and tester to sync up if the tester misses the LOT START
		// or WAFER START serial poll from the prober.
		//
		if ((spollCount > maxSpollCount) && (ph_EOW() == false)) {
			spollCount = 0;
			if (!m_inProbeWaitPhase) {
				clearGPIB_buffer(); // clear all info before SRQ 49/51
				phWrite("T"); // Send test start signal.
			}
		}
		tokens.push_back("OUT:FALSE");
		m_logger->log(tokens);
		return DEV_NOT_READY;
	}

	spollCount = 0; // Reset here as we have a serial poll.

	switch (spoll) {

case SRQ_CONT_FAIL_ERROR :
	m_inProbeWaitPhase =true;
	tokens.push_back("CONT_FAIL_ERROR");
	tokens.push_back("OUT:FAIL");
	m_logger->log(tokens);
	return DEV_NOT_READY;
	break;
case SRQ_MARKING_COMPLETE :
	tokens.push_back("MARKING_COMPLETE");
	tokens.push_back("OUT:FAIL");
	m_logger->log(tokens);
	return DEV_NOT_READY;
	break;
case SRQ_Z_DOWN_COMPLETE :
	tokens.push_back("Z_DOWN_COMPLETE");
	tokens.push_back("OUT:FAIL");
	m_logger->log(tokens);
	return DEV_NOT_READY;
	break;
case SRQ_Y_DRIVE_COMPLETE :
	tokens.push_back("Y_DRIVE_COMPLETE");
	tokens.push_back("OUT:FAIL");
	m_logger->log(tokens);
	return DEV_NOT_READY;
	break;
case SRQ_X_DRIVE_COMPLETE :
	tokens.push_back("X_DRIVE_COMPLETE");
	tokens.push_back("OUT:FAIL");
	m_logger->log(tokens);
	return DEV_NOT_READY;
	break;
case SRQ_OFF_WAFER :
	tokens.push_back("OFF_WAFER");
	tokens.push_back("OUT:FAIL");
	m_logger->log(tokens);
	return DEV_NOT_READY;
	break;
case SRQ_PROBER_ERROR :
	tokens.push_back("PROBER_ERROR");
	tokens.push_back("OUT:FAIL");
	m_logger->log(tokens);
	return DEV_NOT_READY;
	break;
case SRQ_PARM_RECV_COMPLETE :
	tokens.push_back("RECV_COMPLETE");
	tokens.push_back("OUT:FAIL");
	m_logger->log(tokens);
	return DEV_NOT_READY;
	break;
case SRQ_Z_LIMIT :
	tokens.push_back("Z_LIMIT");
	tokens.push_back("OUT:FAIL");
	m_logger->log(tokens);
	return DEV_NOT_READY;
	break;
case SRQ_ALIGNMENT_ERROR :
	tokens.push_back("ALIGNMENT_ERROR");
	tokens.push_back("OUT:FAIL");
	m_logger->log(tokens);
	return DEV_NOT_READY;
	break;
case SRQ_PROBER_ASSIST :
	tokens.push_back("OUT:FAIL");
	m_logger->log(tokens);
	return DEV_NOT_READY;
	break;

case SRQ_FIRST_WAFER : //4a
	m_inProbeWaitPhase =false;
        if (m_need4a && m_need46) {
	    l_cacheSRQ = ph_serial_poll(); // need to cache 46 before calling onLotStart 
        }
	tokens.push_back("FIRST_WAFER");
	tokens.push_back("OUT:DEV_START_OF_LOT");
	m_logger->log(tokens);
	return DEV_START_OF_LOT;
	break;

case SRQ_LOT_END :
	m_inProbeWaitPhase =false;
	tokens.push_back("OUT:DEV_END_OF_LOT");
	m_logger->log(tokens);
	return DEV_END_OF_LOT;
	break;

case SRQ_MANUAL_TEST :
	// TEL does not allow any communications after SRQ_MANUAL_TEST. The procedure supposed by TEL developers is that the prober
	// sends SRQ_MANUAL_TEST to the tester signalling it to start manual test. It is expecting no results back. It is supposed that 
	// operator works on manual test from tehbeginning and till the end on tester terminal. The only thing the prober
	// accepts is "t" to signal that the manual test is finished. This signal is optional and the only thing it does is 
	// closing manual test window on prober's GUI. 
	// phWrite("t");      // Send 't' to release manual test <-- Will be decided later for Skyworks if they decide to ask TEL for modifications.
	// However CURI does not have API to tell tester to do manual test.
	// So we just ignore SRQ_MANUAL_TEST, supposing that the operator will move to tester terminal, conduct the manual test, then resume prober.
	tokens.push_back("MANUAL_TEST");
	tokens.push_back("OUT:DEV_NOT_READY");
	m_logger->log(tokens);
	return DEV_NOT_READY;

case SRQ_Z_UP_COMPLETE :
	tokens.push_back("Z_UP_COMPLETE");
	m_logger->log(tokens);
	break;
case SRQ_INDEX_COMPLETE :
	tokens.push_back("INDEX_COMPLETE");
	m_logger->log(tokens);
	break;
case SRQ_TEST_PREP_COMPLETE :
	tokens.push_back("TEST_PREP_COMPLETE");
	m_logger->log(tokens);
	break;
case SRQ_FAILMORE :
	l_isRetest = 1;
	tokens.push_back("FAILURE");
	m_logger->log(tokens);
	break;

case SRQ_TEST_FIRST_DIE :             // SRQ 46
	m_inProbeWaitPhase =false;
        if(!m_suppressEOWonSOW&&(!ph_EOW())){
            m_needStartWaferWork = true;
            m_isEow = true;
            return DEV_END_OF_WAFER;
        }
        tel_GetWaferSetup(); // this makes sure that "G"-command is done after SRQ 0x4A & 0x46 
        phWrite("T"); // Send 'T' for Test Start. Next pass through will check for contact.
	tokens.push_back("TEST_FIRST_DIE");	
	tokens.push_back("OUT:DEV_NOT_READY");
	m_logger->log(tokens);
	return DEV_NOT_READY;
	// return DEV_START_OF_WAFER;
	break;

case SRQ_END_WAFER :
	m_inProbeWaitPhase =false;
	pushDelayedWrite("U", m_unloadWaferDelayMs);
#ifndef KALOS_KPH_MODE
	m_isEow = true;
#endif
	tokens.push_back("END_WAFER");
	tokens.push_back("OUT:DEV_END_OF_WAFER");
	m_logger->log(tokens);
	return DEV_END_OF_WAFER;
	break;

case SRQ_TEST_PREP_ERROR :
	m_inProbeWaitPhase =false;
	// T command returned 51 => Z seperate, so send Z command
	phWrite("Z");
	tokens.push_back("TEST_PREP_ERROR");
	tokens.push_back("OUT:DEV_NOT_READY");
	m_logger->log(tokens);
	return DEV_NOT_READY;
	break;

case SRQ_RECEIVED_PASS :
	tel_tellProberToIndex();
	tokens.push_back("RECEIVED_PASS");
	tokens.push_back("OUT:DEV_NOT_READY");
	m_logger->log(tokens);
	return DEV_NOT_READY;
	break;
case SRQ_PROCESS_COMPLETE:
	// This should occur in the sendBinInfo function
	// but keep it here in case the srq doesn't come in time.
    tel_tellProberToIndex();
	tokens.push_back("PROCESS_COMPLETE");
	tokens.push_back("OUT:DEV_NOT_READY");
	m_logger->log(tokens);
	return DEV_NOT_READY;
	break;

case 0x6A:
case 0x69:
case 0x6C:
	ctrl().triggerCommand("EVOF_USR_DEF_0", "", spoll, false);
	tokens.push_back("Triggered EVOF_USR_DEF_0");
	tokens.push_back("OUT:DEV_NOT_READY");
	m_logger->log(tokens);
	return DEV_NOT_READY;
	break;

case SRQ_PROBER_PAUSED:
    m_inProbeWaitPhase = true;
	tokens.push_back("PROBER_PAUSED");
	tokens.push_back("OUT:DEV_NOT_READY");
	m_logger->log(tokens);
	return DEV_NOT_READY;
	break;

default:
	tokens.push_back("Unknown SRQ");
	tokens.push_back("OUT:DEV_NOT_READY");
	m_logger->log(tokens);
	return DEV_NOT_READY;
	break;
}


	m_inProbeWaitPhase =false;
	//
	// If we get this far, then should be ready to test.
	//

	if (m_overDrivePerDevice.length()) {
		std::string reply("");
		ctrl().curiQuery(m_overDrivePerDevice, reply);
		ctrl().setS("Over Drive", reply);
		tokens.push_back(std::string("Setting \"Over Drive\" to: ") + reply);
	}
	// Get the on-wafer codes.
	//

	if (phQuery("O", buf, sizeof(buf)) < 0) {
		tokens.push_back("No response to \"O\"");
		tokens.push_back("OUT:DEV_COMM_ERROR");
		m_logger->log(tokens);
		return DEV_COMM_ERROR;
	}

        if( (_STRNICMP_(buf,"")==0)){
                tokens.push_back("Empty response to \"O\"");
                tokens.push_back("OUT:DEV_NOT_READY");
                m_logger->log(tokens);
                return DEV_NOT_READY;
        }

	int i;
	char mask;

	p = buf;
	
	int activeDutsCount = 0;
	for (i = 0, mask=0x01; i < numDuts; i++, mask<<=1) {
		if (mask & 0x10) {
			mask = 0x01;
			p++;
		}

		if (*p & mask) {
			++activeDutsCount;
			activeDuts[i] = 1 + l_isRetest;
                        l_allSites.push_back(i);
		}
	}

 	if(activeDutsCount == 0) {
 		phWrite("Q"); // Index
		tokens.push_back("No active DUTs");
		tokens.push_back("OUT:DEV_NOT_READY");
		m_logger->log(tokens);
 		return DEV_NOT_READY;
 	}

	if (phQuery("A", buf, sizeof(buf)) < 0) {
		tokens.push_back("No response to \"A\"");
		tokens.push_back("OUT:DEV_COMM_ERROR");
		m_logger->log(tokens);
		return DEV_COMM_ERROR;
	}

	int curX = 0, curY = 0;

	if (scan_xy_string(buf, &curX, &curY)) {
		ph_set_xy(curX, curY);
		if (m_chuckTempPerDevice.length()) {
			std::string reply("");
			ctrl().curiQuery(m_chuckTempPerDevice, reply);
			ctrl().setS("Equipment Temperature", reply);
		}
	}
	else {
		tokens.push_back("OUT:DEV_NOT_READY");
		m_logger->log(tokens);
		return DEV_NOT_READY;
	}
        getBarcodeHelper().process2DID(l_allSites);
	tokens.push_back("OUT:DEV_READY");
	m_logger->log(tokens);
	return DEV_READY;

}


// 257 (0x101) comes to replace previously set value 256, because while being ok for binary binning mmode
// in parellel mode 256 (0x100) is a legal value for bin #8. Not fit to use for "not set bin".
// The value 257 is greater than max bin number supported by format in binary binning mode, and (0x101) is not legal 
// bin number in parallel binning mode. Si, it is safe to use it as an indication of "not set bin". (aararaty)
static const int BIN_NOT_SET = 257;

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

std::string tel_bin_to_str(int bin){
	std::string binStr="@@@@@@@@";
	unsigned int sendBin=bin;

#if 0  // Shifting left is being done in binModifier (cmos_curi_settings_siteControl.cpp) by setting "Hard Bin Modifier" to 1 in curi_conf.xml.
	   // Otherwise it causes bin #0 to be lost in parallel (non-binary) mode.
	if (m_binaryBinning) {
		sendBin = bin;
	} 
	
	else {
		//as per andrew, the non-binary binning,the core/native processed already, eg, hbin30 from Unison.
		//the bin will be 536870912, ie, 0010 0000 0000 0000 0000 0000 0000 0000; need to shift left by one,then can use the binnary algo below!!
		sendBin = bin << 1;
	}
#endif

	for(unsigned int i=0; i<8; i++, sendBin >>= 4) {
		binStr[i] = (0x40 | (sendBin & 0x0F));
	}	
			
	
	if (bin == BIN_NOT_SET){
		binStr="";
	}
	return binStr;	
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
    int i;
    std::string new_buf = "";
	
    if (!m_passFailOnly) {
	new_buf = "C";
    }
    else{                 
	new_buf = "c";	
    }
	
    if (nDuts == 1) {
	if (!m_passFailOnly) {
	    new_buf = new_buf + "@" + tel_bin_to_str((m_binHardBin ? hardBin[0] : softBin[0]));
	}
	else {
	    new_buf = new_buf + "@";
	}
		
	if ((activeDuts[0] < 1) || (isPass[0] < 1)) {
	    new_buf.at(1)|= 0x01; //at will be same as vector access, start from 0 index
	}
	phWrite(const_cast<char*>(new_buf.c_str()));

	// The tel will send a srq after it receives the "C" command (binning)
	// handle the srq here and then tell the prober to move before leaving this function.
	// The srq will either be SRQ_RECEIVED_PASS, SRQ_PROCESS_COMPLETE or SRQ_PROBER_ERROR.

	int spoll = ph_directRSP();
	if ((spoll & SRQ_VALID) != SRQ_VALID) {
	    // This ph_serial_poll() does an ibwait, which is helpful to
	    // insure the device waits long enough for an answer from
	    // the prober.
	    spoll = ph_serial_poll();
	}

	if ((spoll == SRQ_RECEIVED_PASS) || (spoll == SRQ_PROCESS_COMPLETE)) {
	    tel_tellProberToIndex();
	}

	tokens.push_back("OUT:K_OKAY");
	m_logger->log(tokens);
	return K_OKAY;
    }

    // From here on it is for multi-site.
    int probeSite = 0;
    int bins[4], ii;
	
    int j = nDuts/4;
    if(nDuts % 4){
	j++;
    }

    for (i = 0; i < j; i++) {
	new_buf = new_buf + "@";// pass/fail Byte. init, 0100 0000 4LSB all 0, means all pass. 
		
	for (ii = 0; ii < 4; ii++, probeSite++) {
			
	    bins[ii]=0; //init all the 4 sites to bin 0 first.
			
	    if (probeSite >= nDuts) {
		bins[ii] = BIN_NOT_SET; //updated to BIN_NOT_SET if they are NOT active sites
	    }
	    else {
		if (isPass[probeSite] < 1){  //<1 means they are failed 
		    new_buf.at(new_buf.length()-1) |= (0x01 << ii); //failed suppose to be 1;
		}
		bins[ii] = (m_binHardBin ? hardBin[probeSite] : softBin[probeSite]); //update to 0 (unison) if they are NOT tested sites.
	    }
	}

	if (!m_passFailOnly) {
	    new_buf = new_buf +tel_bin_to_str(bins[0])+tel_bin_to_str(bins[1])+tel_bin_to_str(bins[2])+tel_bin_to_str(bins[3]);
	}
    }

    phWrite(const_cast<char*>(new_buf.c_str()));

    // The tel will send a srq after it receives the "C" command (binning)
    // handle the srq here and then tell the prober to move before leaving this function.
    // The srq will either be SRQ_RECEIVED_PASS, SRQ_PROCESS_COMPLETE or SRQ_PROBER_ERROR.

    int spoll = ph_directRSP();
    if ((spoll & SRQ_VALID) != SRQ_VALID) {
	// This ph_serial_poll() does an ibwait, which is helpful to
	// insure the device waits long enough for an answer from
	// the prober.
	spoll = ph_serial_poll();
    }

    if ((spoll == SRQ_RECEIVED_PASS) || (spoll == SRQ_PROCESS_COMPLETE)) {
	tel_tellProberToIndex();
    }

    tokens.push_back("OUT:K_OKAY");
    m_logger->log(tokens);
    return K_OKAY;

} // SendBinInfo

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


int tel_ChuckUp(void)
{
	Tokens tokens;
	if (phWrite("Z") < 0) {
		tokens.push_back("\"Z\" command failed");
		tokens.push_back("OUT:FALSE");
		m_logger->log(tokens);
		return K_DEV_COMM_ERR;
	}
	tokens.push_back("OUT:TRUE");
	m_logger->log(tokens);
	return K_OKAY;

} // end tel_ChuckUp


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

int tel_ChuckDown(void)
{
	if (phWrite("D") < 0) {
		return K_DEV_COMM_ERR;
	}
	return K_OKAY;

} // end tel_ChuckDown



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
int tel_UnloadWafer(void)
{

	if (phWrite("U") < 0) return K_DEV_COMM_ERR;

	return K_OKAY;

} // end tel_UnloadWafer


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
int tel_GetCurrentWafer(void)
{
	char buf[256], *p;
	int i, waf = 0;  //len was defined in orginal code
	bool waf_sl_val = false;  //JR 5/22/06  return slot number if no ECR

	// The following wafer lot strings can be used to extract wafer number
	// 5038035-03E7:
	// lllllll-wwpp
	// where:
	// lllllll-  lot name
	// ww        wafer number
	// pp        parity chech
	// The second format:
	// F614901402E7
	// llllllllwwpp
	// where:
	// llllllll  lot name (in particular m is the manufacturer idenfifier)
	// ww        wafer number
	// pp        parity chech
	//

	if (phQuery("n", buf, sizeof(buf)) < 0) {
		return K_DEV_COMM_ERR; // Use OCR
	}

	ctrl().setS("Wafer Scribe", buf);

	//JR 5/22/06	
	// **** Need to make sure name is not all spaces ****
	// default TelP8 lot name is 20 spaces which indicates no OCR.
	// NOTE: Setting ph_set_lotName() with spaces will over write operator input.

	if(strncmp(buf, "                    ",20) !=0)  //if not a string with 20 spaces
	{
		waf_sl_val = false; //dont assign the slot# to the waf#

		//look for '-' to find the lllllll-wwpp otherwise use llllllllwwpp
		//JR 5/22/06		
		if ((p = strchr(buf, '-')) != NULL) {
			*p = '\0';
			p++;
			p[2] = '\0'; // Need to remove checksum at end.
			waf = atoi(p);
		}
		else
		{ 
			i = strlen(buf);
			if (i > 0) {
				p = &buf[i];
				p-=2; *p ='\0'; // Terminate the parity.
				p-=2; // go to the waf number
				waf = atoi(p);
			}
		}

		//JR 5/22/06		
	}
	else
	{
		waf_sl_val = true;//assign the slot# to the waf#
	}
	//JR 5/22/06

	// Get the cassette slot number now.
#if 1
	if (phQuery("S", buf, sizeof(buf)) < 0) return K_DEV_COMM_ERR;
	char slotBuf[8], wafRem[8], cas1, cas2;
	slotBuf[0] = buf[0]; slotBuf[1] = buf[1]; slotBuf[2] = '\0';
	wafRem[0] = buf[2]; wafRem[1] = buf[3]; wafRem[2] = '\0';
	cas1 = buf[4];
	cas2 = buf[5];

	int cas = 0;
	if (cas1 == '2') cas = 1;
	else if (cas2 == '2') cas = 2;

	int sl = atoi(slotBuf);
	ph_set_cassette_slot(cas, sl);

	int wr = atoi(wafRem);

	ph_set_numWafers(wr);

	//JR 5/22/06
	if(waf_sl_val) { waf = sl; }  	//if no waf# read in OCR use slot num  
	//JR 5/22/06
#else
	if (phQuery("d", buf, sizeof(buf)) < 0) return K_DEV_COMM_ERR;

	int len = strlen(buf);
	int nCass = (int) len/26;
	int j;
	p = buf;
	p++;

	for (j = 0; j < nCass; j++) {
		i = 0;
		while ((i < 25) && (*p != '2')) { i++; p++; }
		if (*p == '2') {
			ph_set_cassette_slot(j, i);
		}
		else p++; // Go past cassette number
	}
#endif

	return waf;
} // end DLGetCurrentWafer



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
char *tel_GetCurrentWaferID(char *buf)
{
	static char lotNameBuffer[32];
	static char wafFailed[] = "Unknown Wafer";
	char *lotName, *p;

	memset(lotNameBuffer, 0, sizeof(lotNameBuffer));

	// Query Tel for Wafer ID.
	if (phQuery("n", lotNameBuffer, (sizeof(lotNameBuffer)-1)) < 0) {
		return wafFailed;
	}
	ctrl().setS("Wafer Scribe", lotNameBuffer);
	lotName = lotNameBuffer;
	while ((*lotName == ' ') || (*lotName == '\t')) lotName++;

	// Dont read lot, use what is passed in.
	if (strlen(lotName) < 1) return buf;

	strcpy(buf, lotName); // Copy the origional first.

	// Determine if response is in format "waferID-waferNum" or "waferID".
	//	This can be determined by checking for '-'.
	p = strchr(lotName, '-');
	if (p != NULL) {
		// found a valid lotname.
		*p = '\0';
		ph_set_lotName(lotName);
	} else {

		// **** Need to make sure name is not all spaces ****
		// default TelP8 lot name is 20 spaces which indicates no OCR.
		// NOTE: Setting ph_set_lotName() with spaces will over write operator input.
		int i;
		for (i = 0; i < (int) strlen(lotName); i++) {
			if (lotName[i] != ' ') {
				// found a valid lotname.

				//***  modified by JR for STM 8/2/04
				//*** if no "-" in lot name terminate parity and waf#

				i = strlen(lotName);
				p = &lotName[i];
				p-=2; 
				*p ='\0'; // Terminate the parity.
				p-=2; // go to the waf number
				*p ='\0'; // Terminate the wafernum.

				//*** 

				ph_set_lotName(lotName);
				break;
			}
		}
	}

	return buf;
} // end DLGetCurrentWaferID



bool scan_xy_string(char *xyStr, int *x, int *y)
{
	if (!xyStr) return false;

	int len = strlen(xyStr);

	if (len < 6) return false;

	char xS[32], yS[32], *p;

	strcpy(xS, xyStr);
	p = xS;

	if ((*p == '-') || (*p == '+')) p++;

	p+= 3;

	strcpy(yS, p);
	*p = '\0';

	*x = atoi(xS);
	*y = atoi(yS);

	return true;
}


/******************************************************************************\
*
*    FUNCTION:	tel_SetAlarm
*
*    PURPOSE:	Set Alarm on Prober	
*    
*    INPUTS:	None
*
*    RETURNS:	K_OKAY, K_ERROR
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

// added for alarm, May 25,2004

int tel_SetAlarm(void)
{
	if (phWrite("e") < 0) {
		return K_DEV_COMM_ERR;
	}

	return K_OKAY;

} // end tel_SetAlarm

int tel_ClearAlarm(void)
{
	clearGPIB_buffer();
	if (phWrite("T") < 0) {
		return K_DEV_COMM_ERR;
	}

	return K_OKAY;
}

/******************************************************************************\
*
*    FUNCTION:	tel_GetWaferSetup
*
*    PURPOSE:	Get Machine ID, softeare version and wafer setup information	
*    
*    INPUTS:	None
*
*    RETURNS:	true
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/
kph_return tel_GetWaferSetup(void)
{
    Tokens tokens;
    char res[512], *p, buf[512];
    int xr, yr;

    p = res;
    //
    // Get the reference die co-ords
    //
    if (phQuery("a", res, sizeof(res)) < 0) {
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;
    }


    res[6] = '\0';
    p = &(res[3]);
    yr = atoi(p);
    res[3] = '\0';
    xr = atoi(res);

    ph_set_refCoords(xr, yr);


	// Request Set Temperature if "Use f2" is "true"
	bool b = false; 
	ctrl().getB("Use f2", b);
	std::string reply = "";
	if (b && ctrl().curiQuery("f2", reply)) 
	{
		double l_setTo = 0.0;
		if (1 == sscanf(reply.c_str(), "%lf", &l_setTo)) 
			ctrl().setD("Set To Temperature", l_setTo);
	}


	// Get the chuck temperature.

    int ctemp=25;

    if (phQuery("f1", res, sizeof(res)) < 0) {
        tokens.push_back("OUT:FALSE");
         m_logger->log(tokens);
        return false;
    }

    p = res;

    if (res[3] == '.') {
	res[3] = '\0';
	ctemp = atoi(res);
    }
    else {
	res[5] = '\0';
	p++;
	ctemp = atoi(p);
	if (res[0] == '-') ctemp *= -1;
    }

    ph_set_chuckTemp(ctemp);


    //
    // Get the wafer parameters
    //

    if (phQuery("G", res, sizeof(res)) < 0) {
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;
    }

    p = res;

    strncpy(buf, p, 20);

    buf[20] = '\0';

    ph_set_waferName(buf);
    // This string can also be a TEL device setup, so pass as hidden
    // string to datalogger.

    kph_dlog_key_value("WAFER_SETUP_NAME", buf);

    p+= 20;


    switch (*p) {
    case '4' : ph_set_waferSize(WAFER_SIZE_4); break;
    case '5' : ph_set_waferSize(WAFER_SIZE_5); break;
    case '6' : ph_set_waferSize(WAFER_SIZE_6); break;
    case '8' : ph_set_waferSize(WAFER_SIZE_8); break;
    case '9' : ph_set_waferSize(WAFER_SIZE_9); break;
    case 'A' : ph_set_waferSize(WAFER_SIZE_10); break;
    case 'B' : ph_set_waferSize(WAFER_SIZE_11); break;
    case 'C' : ph_set_waferSize(WAFER_SIZE_12); break;
    default  : ph_set_waferSize(WAFER_SIZE_UNDEFINED);
    }

    p++;

    switch (*p) {
    case '0' : ph_set_waferFlat(FLAT_TOP);      break;
    case '3' : ph_set_waferFlat(FLAT_RIGHT);    break;
    case '5' : ph_set_waferFlat(FLAT_BOTTOM);   break;
    case '7' : ph_set_waferFlat(FLAT_LEFT);     break;
    default  : ph_set_waferFlat(FLAT_UNDEFINED);
    }

    p++;

    int val;

    strncpy(buf, p, 5);
    buf[5] = '\0';
    xr = atoi(buf); // Was looking at atoi(p), should be buf

    p+= 5;
    strncpy(buf, p, 5);
    buf[5] = '\0';
    yr = atoi(buf); // Was looking at atoi(p), should be buf

    ph_setDieSize(xr, yr);


    p+= 5;
    strncpy(buf, p, 3);
    buf[3] = '\0';
    val = atoi(buf); // Was looking at atoi(p), should be buf

    ph_setOverDrive(val);

    p+= 3;
    strncpy(buf, p, 2);
    buf[2] = '\0';
    ph_set_edgeCorrection(buf);

    p+= 2;
    strncpy(buf, p, 1);
    buf[1] = '\0';
    ph_set_consecFailMode(buf);
    p++;

    strncpy(buf, p, 2);
    buf[2] = '\0';
    val = atoi(buf);
    ph_set_consecFailCount(val);


    p+= 2;

    ph_set_consecFailSkip((int)(*p));

    p++;

    strncpy(buf, p, 3);
    buf[3] = '\0';
    xr = atoi(buf);
    p+= 3;

    strncpy(buf, p, 3);
    buf[3] = '\0';
    yr = atoi(buf);
    p+= 3;
    //
    // The preset is over-riding the center co-ords for wafermap
    // offseting! Remove reference to this.
    //
    //    ph_set_presetXY(xr, yr);

    p+=15; // Skip Dummy "0"'s

    //
    // Now Check the multi-die portion of the string.
    //
    if (*p == '0') { // Single die.
	ph_make_offset_table(1);
    }
    else if (*p == '1') { // standard multiDie with location code.
	int mode, loc, ch2loc;

	p++;
	mode = (int)((*p) - '0');
	p++;

	strncpy(buf, p, 2);
	buf[2] = '\0';
	loc = atoi(buf);
	p+= 2;

	if (*p == '0') ch2loc = 0;
	else ch2loc = 1;


	switch (mode) {
	case 2 : 
	    if (ch2loc) loc += 4;
	    switch (loc) {
	    case 1: 
		ph_set_dieConfig(DI_2_DIAG_TL); 
		ph_make_offset_table(2, 1, -1);
		break;
	    case 2: 
		ph_set_dieConfig(DI_2_VERT_T);  
		ph_make_offset_table(2, 0, -1);
		break;
	    case 3: 
		ph_set_dieConfig(DI_2_DIAG_TR); 
		ph_make_offset_table(2, -1, -1);
		break;
	    case 4: 
		ph_set_dieConfig(DI_2_HORZ_R); 
		ph_make_offset_table(2, -1, 0);
		break;
	    case 5: 
		ph_set_dieConfig(DI_2_DIAG_BR); 
		ph_make_offset_table(2, -1, 1);
		break;
	    case 6:
		ph_set_dieConfig(DI_2_VERT_B); 
		ph_make_offset_table(2, 0, 1);
		break;
	    case 7: 
		ph_set_dieConfig(DI_2_DIAG_BL); 
		ph_make_offset_table(2, 1, 1);
		break;
	    case 8: 
		ph_set_dieConfig(DI_2_HORZ_L); 
		ph_make_offset_table(2, 1, 0);
		break;
	    case 11:
		ph_make_offset_table(2, -2, -1);
		break;
	    case 12:
		ph_make_offset_table(2, -2, 1);
		break;
	    case 13:
		ph_make_offset_table(2, 2, 1);
		break;
	    case 14:
		ph_make_offset_table(2, 2, -1);
		break;
	    case 15:
		ph_make_offset_table(2, 1, -2);
		break;
	    case 16:
		ph_make_offset_table(2, -1, -2);
		break;
	    case 17:
		ph_make_offset_table(2, -1, 2);
		break;
	    case 18:
		ph_make_offset_table(2, 1, 2);
		break;
	    default :
		break;
	    }
	    break; // case 2

	case 3:	{   // SPR 162546:
				// "G" command does not tell if we have "Left CH1" or "Right CH1" configuration
				// So, call additionally "?aAD005" command to find it our. Tel guys say it is supported by all TEL probers.
				// Return values: 9 comma separated values, like "1,3,1,2,0,3,1,6,1"
				// Values are:
				// #1: Multi probing model (1 byte): 0=Single probing, 1=Standard multi, 2=Arbitrary multi
				// #2: Multi probing die count (2 bytes max): 2, 3, 4, 8
				// #3: Loccation (2 bytes max): for 3 multi it is: 1=X(horizontal), 2=Y(vertical)
				// #4: CH1 position: 0=Upper left, 1=Lower left, 2=Upper right, 3=Lower right
				// #5: CH2 position: 0=horizontal, 1=vertical (???)
				// #6: Dies in X direction: 1-32
				// #7: Dies in Y direction: 1-32
				// #8: Optimum probing: 0=ineffective, 1=standard, 2=Optimum1, 3=Optimum2, 4=Optimum3
				// #9: Registered channels: 1-64
				//
				// Here the only parameter we need is #4
				char ares[30];
				int CH1_Position = 0;  // default LeftCH1  or  UpperCH1
			    if (0 <= phQuery("?aAD005", ares, sizeof(ares)))
				{
					char* ptr = ares;
					// Find third comma
					int nCommas = 0;
					while(*ptr   &&   nCommas < 3)
					{
						if(*ptr  &&  *ptr == ',')
							++nCommas;

						++ptr;
					}

					if(nCommas == 3)
					{
						CH1_Position = (*ptr - '0');
					}
				}

				switch (loc)
				{
					case 9:  if(CH1_Position == 0   ||   CH1_Position == 1)
							     ph_make_offset_table(3, 1, 0, 2, 0);      // Left  CH1
							 else
							     ph_make_offset_table(3, -1, 0, -2, 0);    // Right CH1
							 break;

					case 10: if(CH1_Position == 0   ||   CH1_Position == 2)
							     ph_make_offset_table(3, 0, 1, 0, 2);      // Upper CH1
							 else
							     ph_make_offset_table(3, 0, -1, 0, -2);    // Lower CH1
							 break;
					default: ;
				}
			}

	    break; // case 3

	case 4:
	    switch (loc) {
	    case 9: 
		ph_set_dieConfig(DI_4_HORZ_L); 
		ph_make_offset_table(4, 1, 0, 2, 0, 3, 0);
		break;
	    case 10: 
		ph_set_dieConfig(DI_4_VERT_B); 
		ph_make_offset_table(4, 0, 1, 0, 2, 0, 3);
		break;
	    case 16: 
		ph_set_dieConfig(DI_4_VERT_T); 
		ph_make_offset_table(4, 0, -1, 0, -2, 0, -3);
		break;
	    case 18: 
		ph_set_dieConfig(DI_4_HORZ_R); 
		ph_make_offset_table(4, -1, 0, -2, 0, -3, 0);
		break;
		// The following are taken from GPIB manual Ref: 3297-420003-28, Dec 15 2005, pg 20, 21
	    case 25: 
		ph_make_offset_table(4, 1, 0, 0, -1, 1, -1);
		break;
	    case 26: 
		ph_make_offset_table(4, 0, -1, 1, 0, 1, -1);
		break;
	    case 27: 
		ph_make_offset_table(4, 1, 0, 0, 1, 1, 1);
		break;
	    case 28: 
		ph_make_offset_table(4, 0, 1, 1, 0, 1, 1);
		break;
	    case 29: 
		ph_make_offset_table(4, -1, 0, 0, -1, -1, -1);
		break;
	    case 30: 
		ph_make_offset_table(4, 0, -1, -1, 0, -1, -1);
		break;
	    case 31: 
		ph_make_offset_table(4, -1, 0, 0, 1, -1, 1);
		break;
	    case 32: 
		ph_make_offset_table(4, 0, 1, -1, 0, -1, 1);
		break;
	    case 33: 
		ph_make_offset_table(4, 1, -1, 2, -2, 3, -3);
		break;
	    case 34: 
		ph_make_offset_table(4, 1, 1, 2, 2, 3, 3);
		break;
	    case 35: 
		ph_make_offset_table(4, -1, -1, -2, -2, -3, -3);
		break;
	    case 36: 
		ph_make_offset_table(4, -1, 1, -2, 2, -3, 3);
		break;
	    default :
		break;
	    }

	    break; // case 4

	case 8:
	    switch (loc) {
	    case 15: 
		ph_set_dieConfig(DI_8_VERT_B); 
		ph_make_offset_table(8, 0, 1, 0, 2, 0, 3, 0, 4, 0, 5, 0, 6, 0, 7);
		break;
	    case 17: 
		ph_set_dieConfig(DI_8_HORZ_L); 
		ph_make_offset_table(8, 1, 0, 2, 0, 3, 0, 4, 0, 5, 0, 6, 0, 7, 0);
		break;
	    case 19: 
		ph_set_dieConfig(DI_8_HORZ_R); 
		ph_make_offset_table(8, -1, 0, -2, 0, -3, 0, -4, 0, -5, 0, -6, 0, -7, 0);
		break;
	    case 20: 
		ph_set_dieConfig(DI_8_VERT_T); 
		ph_make_offset_table(8, 0, -1, 0, -2, 0, -3, 0, -4, 0, -5, 0, -6, 0, -7);
		break;
	    case 33: 
		ph_make_offset_table(8, 1, -1, 2, -2, 3, -3, 4, -4, 5, -5, 6, -6, 7, -7);
		break;
	    case 34: 
		ph_make_offset_table(8, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7);
		break;
	    case 35: 
		ph_make_offset_table(8, -1, -1, -2, -2, -3, -3, -4, -4, -5, -5, -6, -6, -7, -7);
		break;
	    case 36: 
		ph_make_offset_table(8, -1, 1, -2, 2, -3, 3, -4, 4, -5, 5, -6, 6, -7, 7);
		break;
	    case 41: 
		ph_make_offset_table(8, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7);
		break;		
	    default :
		break;
	    }
	    break; // case 8
	default :
	    break; // switch mode

	}

    // SPR191988: get posXY from prober
	m_l_origin = ORIGIN_TOP_LEFT;
    std::string strBuf("FALSE");
    if (ph_get_kpi_string("POS_XY_FROM_PROBER", strBuf)) {
        if (_STRNICMP_("TRUE", strBuf.c_str()) == 0) {
            char buf[32];
            if (phQuery("WD", buf, sizeof(buf)) < 0) {
                tokens.push_back("OUT:FALSE");
                m_logger->log(tokens);
                return false;
            }

            if      (_STRNICMP_("1", buf) == 0) { m_l_origin = ORIGIN_BOTTOM_LEFT; }
            else if (_STRNICMP_("2", buf) == 0) { m_l_origin = ORIGIN_BOTTOM_RIGHT; }
            else if (_STRNICMP_("3", buf) == 0) { m_l_origin = ORIGIN_TOP_RIGHT; }
            else if (_STRNICMP_("4", buf) == 0) { m_l_origin = ORIGIN_TOP_LEFT; }
        }
    }

    if (_STRNICMP_("FALSE", strBuf.c_str()) == 0) {
        if (ph_get_kpi_string("MAP_ORIGIN", strBuf)) {
	        if      (_STRNICMP_("ORIGIN_TOP_LEFT", strBuf.c_str()) == 0) m_l_origin = ORIGIN_TOP_LEFT;
	        else if (_STRNICMP_("ORIGIN_TOP_RIGHT", strBuf.c_str()) == 0) m_l_origin = ORIGIN_TOP_RIGHT;
	        else if (_STRNICMP_("ORIGIN_BOTTOM_LEFT", strBuf.c_str()) == 0) m_l_origin = ORIGIN_BOTTOM_LEFT;
	        else if (_STRNICMP_("ORIGIN_BOTTOM_RIGHT", strBuf.c_str()) == 0) m_l_origin = ORIGIN_BOTTOM_RIGHT;
        }
    }

    ph_set_origin(m_l_origin);

	// Check for translation requirements on location code settings, this is
	// not needed for ML codes as they are already translated by the prober.

	int32_t l_xTrans = 1, l_yTrans = 1;
	switch (m_l_origin) {
	case ORIGIN_TOP_LEFT:
	    l_xTrans = 1;
	    l_yTrans = -1;
	    break;
	case ORIGIN_TOP_RIGHT:
	    l_xTrans = -1;
	    l_yTrans = -1;
	    break;
	case ORIGIN_BOTTOM_LEFT:
	    l_xTrans = 1;
	    l_yTrans = 1;
	    break;
	case ORIGIN_BOTTOM_RIGHT:
	    l_xTrans = -1;
	    l_yTrans = 1;
	    break;
	case ORIGIN_UNDEFINED:
	    break;
	}
	ph_set_xy_translation(l_xTrans, l_yTrans);

    }  // end else if *p == '1'
    else { // Free form multiDie, need to check command "G#003"
	int i, nX, nY, xSign = 1, ySign = 1, cX, cY, nSites, xInvert = 1, yInvert = 1;
	char tmpCoord[32];
	bool horz=true;

	if (*p == 'M') {
	    char mlBuf[2048]; // Plenty of space for 256 sites.

	    if (phQuery("ML", mlBuf, sizeof(mlBuf)) < 0) {
                tokens.push_back("OUT:FALSE");
                m_logger->log(tokens);
                return false;
            }

	    p = mlBuf;
	    nSites = ML2INT(p); p+= 2;

#if 0
	    char msgHdr[256], msgBdy[256];
	    sprintf(msgHdr, "ML SITE COUNT");
	    sprintf(msgBdy, "Sites = %d", nSites);
	    MessageBox(GetFocus(), msgBdy, msgHdr, MB_OK | MB_TOPMOST);
#endif

	    ph_init_offset_table(nSites);

	    if(m_InvertXCoord) xInvert = -1;
	    if(m_InvertYCoord) yInvert = -1;

	    for (i = 0; i < nSites; i++) {
		cX = ML2INT(p); p += 2;
		cY = ML2INT(p); p += 2;
#if 0
		sprintf(msgHdr, "ML SITE %d", i);
		sprintf(msgBdy, "X Offset = %d\r\nY Offset = %d", cX, cY);
		MessageBox(GetFocus(), msgBdy, msgHdr, MB_OK | MB_TOPMOST);
#endif

		ph_set_xy_offset(i, cX*xSign*xInvert, cY*ySign*yInvert);
	    }


	}
	else {

	    if (phQuery("G#003", res, sizeof(res)) < 0) {
                tokens.push_back("OUT:FALSE");
                m_logger->log(tokens);
                return false;
            }
	    p = res;

	    if (*p != 'F') {
                tokens.push_back("OUT:FALSE");
                m_logger->log(tokens);
                return false; // Somehow we got to free form and are wrong.
            }

	    p++;
	    strncpy(tmpCoord, p, 2);
	    tmpCoord[2] = '\0'; // Never terminated before.
	    nX = atoi(tmpCoord);
	    if (!nX) nX = 1; // Insure never 0
	    p+=2;
	    strncpy(tmpCoord, p, 2);
	    tmpCoord[2] = '\0'; // Never terminated before.
	    nY = atoi(tmpCoord);
	    if (!nY) nY = 1; // Insure never 0
	    p+=2;

	    if (nX > 1) {
		if (*p == 'R') xSign = -1;
	    }

	    p++;
	    if (nY > 1) {
		if (*p == 'D') ySign = -1;
	    }

	    p++;
	    if (*p == 'Y') horz=false;

	    nSites = nX * nY;

	    ph_init_offset_table(nSites);
	    ph_set_xy_offset(0, 0, 0);

            if(m_InvertXCoord) xInvert = -1;
            if(m_InvertYCoord) yInvert = -1;

	    for (i=1; i<nSites; i++) {
		if (horz == true) {
		    cX = i%nX;
		    cY = (int)(i/nX);
		}
		else {
		    cX = (int)(i/nY);
		    cY = i%nY;
		}

		ph_set_xy_offset(i, (cX*xSign*xInvert), (cY*ySign*yInvert));
	    }
	}



    }

    //
    // GIL UPDATE 28 Jan 2003 : Added code to retrieve the center x and y
    //

    //JR 5/22/06  - Only do if USE_ML is TRUE
    if(m_useML == true)
    {
	// CD, CO, pt, pc commands are described in Opus TEL documentation at
	// /vobs/lc-comp/csg_core/curi/documentation/external_equipment/opus_eg_tel
	bool l_getSetupInfo = false;
	std::string l_centerDie("CD");
	std::string l_centerDieOffset("CO");
	std::string l_cardType("pt");
	std::string l_cardID("pc");
	std::string l_handlerID("F1");
	std::string l_handlerType("Ft");

	bool l_have = ctrl().getB("Get STDF Info", l_getSetupInfo);
	if (ctrl().getS("Center Die", l_centerDie)) if (!l_have) l_getSetupInfo = true;
	if (ctrl().getS("Center Die Offset", l_centerDieOffset)) if (!l_have) l_getSetupInfo = true;
	if (ctrl().getS("Card Type", l_cardType)) if (!l_have) l_getSetupInfo = true;
	if (ctrl().getS("Card ID", l_cardID)) if (!l_have) l_getSetupInfo = true;
	if (ctrl().getS("Handler ID", l_handlerID)) if (!l_have) l_getSetupInfo = true;
	if (ctrl().getS("Handler Type", l_handlerType)) if (!l_have) l_getSetupInfo = true;

	if ((m_revF > 12.11) || l_getSetupInfo) {
	    if (!(phQuery("CD", res, sizeof(res)) < 0)) {
		int xo, yo;
		p = res;
		p++; // Go past X
		strncpy(buf, p, 3);
		buf[3] = '\0';
		xo = atoi(buf);

		p+=4;
		strncpy(buf, p, 3);
		buf[3] = '\0';
		yo = atoi(buf); // To be sure
		ph_set_XYcenter(xo, yo);
	    }
	    if (!(phQuery("CO", res, sizeof(res)) < 0)) {
		p = strchr(res, 'Y');
		if (!p) p = strchr(res, 'y');
		if (p) {
		    *p = '\0';
		    p++;
		    kph_dlog_key_value("CENTER_DIE_OFFSET_Y", p);
		}
		else {
		    kph_dlog_key_value("CENTER_DIE_OFFSET_Y", "");
		}
		p = res; p++;
		kph_dlog_key_value("CENTER_DIE_OFFSET_X", p);

	    }
	    if (!(phQuery("pt", res, sizeof(res)) < 0)) {
		kph_dlog_key_value("CARD_TYPE", res);
	    }
	    if (!(phQuery("pc", res, sizeof(res)) < 0)) {
		kph_dlog_key_value("card_id", res);
	    }
	    if (!(phQuery("F1", res, sizeof(res)) < 0)) {
		kph_dlog_key_value("Handler ID", res);  // same as ph_set_handler_id(res);  Changed to kph_dlog_key_value() for consistency
	    }
	    if (!(phQuery("Ft", res, sizeof(res)) < 0)) {
		kph_dlog_key_value("HANDLER_TYPE", res);
	    }
	}
    }

    tokens.push_back("OUT:TRUE");
    m_logger->log(tokens);
    return true;
}

/******************************************************************************\
*
*    FUNCTION:	tel_ParseScribeData
*
*    PURPOSE:	Get lotID and waferID from the scribe data.
*    
*    INPUTS:	None
*
*    RETURNS:	true
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/
bool tel_ParseScribeData()
{
    m_waferID = "";
    m_lotID = "";
    m_mapNumber = 0;
    m_lotNumber = 0;   
    m_scribeInfoSet = false;
#if defined(_unison_) && defined(__x86_64__)
    if (m_scribeTemplate.empty() && m_scribeAutoScan.empty()) {
#else
    if (m_scribeTemplate.empty()) {
#endif
        return false;
    }

    char buf[32];
    if (phQuery("n", buf, sizeof(buf)) < 0) {
	return false;
    }

    ctrl().setS("Wafer Scribe", buf);

    std::string l_scribe(buf);
    // Scribe Auto Scan
#if defined(_unison_) && defined(__x86_64__)
    //debug std::cout << "1-6 tel - l_scribe =" << l_scribe << ", buf =" << buf << std::endl;
    std::vector<std::string> listElements;
    std::string l_lotID, l_wafID, l_checkSum;
    if (  ctrl().getList("Scribe Auto Scan","to", listElements) ) {
        if ( ctrl().parseScribeAutoScan(listElements, l_scribe, l_lotID, l_wafID, l_checkSum) ) {
            m_lotID = l_lotID;
            m_waferID = l_wafID;
            sscanf(l_wafID.c_str(), "%d", &m_mapNumber);
            sscanf(l_lotID.c_str(), "%d", &m_lotNumber);
            ctrl().setS("Scribe Checksum", l_checkSum);
            m_scribeInfoSet = true;
	    if ( m_showDebugInfo ) {
                std::cout << "ParseScribeData, tel_P8 Driver, Scribe: " << l_scribe << ", m_lotID: " << m_lotID << ", m_waferID: " << m_waferID << ", waferID Size: " << m_waferID.size() << ", m_mapNumer: " << m_mapNumber << ", CheckSum: " << l_checkSum << std::endl;
            }
        }
        else {
            std::string errStr("Scribe Auto Scan - unable to find valid format.\n");
            ctrl().sendCuriMessage("ERROR", errStr);
            return false;
        }
    }
    else if ( l_scribe.size() > 0 ) { 
#else   // No unison and C6/C7
    if (1) { 
#endif
        size_t num_temp = m_scribeTemplate.size();
        size_t num_scribe = l_scribe.size();
        std::string l_wafID("");
        std::string l_lotID("");
        std::string l_checksum("");
        for (size_t ii = 0; ii < num_temp; ii++) {
            if (ii < num_scribe) {
                switch (m_scribeTemplate[ii]) {
	            case 'W':
	            case 'w':
                        l_wafID += l_scribe[ii];
                        break;
                    case 'L':
                    case 'l':
                        l_lotID += l_scribe[ii];
                        break;
                    case 'C':
                    case 'c':
                        l_checksum += l_scribe[ii];
                        break;
                    default:
                        break;  // ignore character
                };
            }
            else {
                break; // done parsing so get out of for loop
            }
        }
        m_lotID = l_lotID;
        m_waferID = l_wafID;
        sscanf(l_wafID.c_str(), "%d", &m_mapNumber); // if the wafer id is numeric only then put it in the wafer number as well.
        sscanf(l_lotID.c_str(), "%d", &m_lotNumber);   // if the lot id is numeric only then put it in the lot number as well.
        ctrl().setS("Scribe Checksum", l_checksum);
        m_scribeInfoSet = true;
    }
    return true;
}

/******************************************************************************\
*
*    FUNCTION:	tel_tellProberToIndex
*
*    PURPOSE:	send cmd to prober to index.
*    
*    INPUTS:	None
*
*    RETURNS:	true
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/
bool tel_tellProberToIndex()
{
    bool result = true;
    m_inProbeWaitPhase =false;
    if (m_dieIndex.length()) ctrl().curiWrite(m_dieIndex);
    else {
	if (ph_sitesFailed() == true) phWrite("r");
	else phWrite("Q");
    }
    
    return result;
}

/******************************************************************************\
*
*    FUNCTION:  tel_initRSTAT 
*
*    PURPOSE:   send cmd to prober to initialize remote start.
*    
*    INPUTS:    None
*
*    RETURNS:   true if prober returns SRQ 0x52, 
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/
bool tel_initRSTAT()
{
    CURI_LONG spoll (0);
    Tokens tokens;
    bool result = true;
    phWrite("RSTAT");
    spoll = ph_directRSP();
    if(spoll == SRQ_PARM_RECV_COMPLETE){
        tokens.push_back("OUT:TRUE");
        m_logger->log(tokens);
        result = true;
    }
    else
    {
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        result = false;
        std::string errStr("Did not receive correct response from the prober.\n");
        errStr += "Please make sure the prober's remote start has been enabled and is in online mode.";
        ctrl().sendCuriMessage("ERROR", errStr);
    }
    return result;
}

/******************************************************************************\
*
*    FUNCTION:  tel_finishRSTAT 
*
*    PURPOSE:   Perform the second part of the RSTA commmand.
*    
*    INPUTS:    None
*
*    RETURNS:   true if prober returns SRQ 0x59. 
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/
bool tel_finishRSTAT()
{
    bool result = false;
    Tokens tokens;
    CURI_LONG spoll (0);
    phWrite("aNS");
    spoll = ph_directRSP();
    if(spoll == SRQ_PROCESS_COMPLETE){
        tokens.push_back("OUT:TRUE");
        m_logger->log(tokens);
        result = true;
    }
    else
    {
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        result = false;
    }
    return result;
}
