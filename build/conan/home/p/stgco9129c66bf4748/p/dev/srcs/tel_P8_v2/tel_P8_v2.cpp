/*!
 * \addtogroup tel_P8_v2Driver tel_P8_v2
 * \ingroup curiEquipModules
 *
 * \section curitel_P8_v2Driver tel_P8_v2 Module
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH>Communication Layer<TH>Mapping
 * <TR><TD>\ref curiGpibComms <TD>Yes
 * </TABLE>
 * 
 * This driver allows the tester or prober to be ready for test first.   
 * The driver uses the "S1" command to query the state of the prober. 
 * The response to this command will tell the tester when the prober is ready for testing.<br><br>
 * The OCR values for mapID and lotID have the following rules:<br>
 * 1) If "Scribe Template" is defined that will be used to determine lotID and mapID.<br>
 * 2) If "Scribe Template" is not defined then the following is used:<br>
 *    a) The response of the "n" command is used for the lotID and waferID.<br>
 *    b) If the setting "Use g" is enabled then the lotID will come from the 
 *       response of the "g" command.<br>
 *    c) The mapNumber will be the slot number of the current wafer from the current cassette.<br>
 *
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">tel_P8P12_enhanced Specific Settings
 * <TR><TH>Setting Token<th>Type</th><TH>Default Value<TH colspan="2">Description
 * <tr><td>MAP_ORIGIN</td><td>string</td><td>"ORIGIN_TOP_LEFT"</td><td>Set to  
 *  "ORIGIN_TOP_LEFT", "ORIGIN_TOP_RIGHT", "ORIGIN_BOTTOM_LEFT", or
 *  "ORIGIN_BOTTOM_RIGHT".</td></tr>
 * <tr><td>GetProberData</td><td>bool</td><td>FALSE</td><td>Allows collection of Prober Data described below</td></tr>
 * <tr><td>Use g</td><td>bool</td><td>FALSE</td><td>Use "g" command to get lot ID, otherwise the lotID comes from the "n" command.</td></tr>
 * <tr><td>Use f2</td><td>bool</td><td>FALSE</td><td>Use "f2" command to retrieve the "Set To Temperature".</td></tr>
 * <tr><td>Use RC</td><td>bool</td><td>FALSE</td><td>Use "RC" command to retrieve the "RC" setting.</td></tr>
 * <tr><td>Use WI</td><td>bool</td><td>FALSE</td><td>Use "WI" command to retrieve value for "Wafers Remaining"</td></tr>
 * <tr><td>Use IDR</td><td>bool</td><td>FALSE</td><td>Use "IDR" command to retrieve the "IDR" setting.</td></tr>
 * <tr><td>SortTempPerDie</td><td>bool</td><td>FALSE</td><td>When TRUE, the driver will query the temperature using the "f1" command for each touchdown.</td></tr>
 * <tr><td>Scribe Template</td><td>string</td><td></td><td>String to determine how the scribe data will be parsed. Valid characters are '*' (ignore), 'W' (part of wafer ID), 'L' (part of lot ID), 
 *         'C' (part of the checksum).<br>
 *         The length of the template is how much of the scribe will be parsed.  The remainder of the scribe is ignored.<br>
 *         The use of this token will override other tokens that are used to get Lot and Wafer ID.</td></tr>
 * <tr><td>Scribe Checksum</td><td>string</td><td></td><td>String to hold the part of the scribe data designated with the 'C' character in the Scribe Template.</td></tr>
 * <tr><td>Scribe Auto Scan</td><td>Group-generic-string</td><td></td><td> To support the multiple wafer OCR formats, a token named 'Scribe Auto Scan' allows the user to provide multiple patterns, each with a matching template. It is a table N rows long, like:<br>
 * Pattern Template<br>
 *  [0-9A-Z]{7}\-[0-9]{2}[A-H]{1}[0-9]{1} LLLLLLL*WWCC  <br>
 *  [0-9]{4}\-[0-9]{2}\-[A-H]{1}[0-9]{1} LLLL*WW*CC  <br>
 * Driver parses a pattern and returns lot ID(L), wafer ID(W) or number, and Checksum(C) information.
 * If user get another format from wafer OCR, add the format into the curi_conf.xml file as example. <br>
 * case 1 : C301832-02D2,  case 2 : 3664-12-B4 <br>
 * \code
    <Settings>
        <Settings Group="Scribe Auto Scan">
           <generic from="1" to="[0-9A-Z]{7}\-[0-9]{2}[A-H]{1}[0-9]{1} LLLLLLL*WWCC"/>
           <generic from="2" to="[0-9]{4}\-[0-9]{2}\-[A-H]{1}[0-9]{1} LLLL*WW*CC"/>
        </Settings>
    </Settings>\endcode
 * <tr><td>INVERT X_COORD</td><td>bool</td><td>FALSE</td><td>Invert the site offset in the X Direction.<br>
 *         This will flip the x offset for each site from the reference die.</td></tr>
 * <tr><td>INVERT Y_COORD</td><td>bool</td><td>FALSE</td><td>Invert the site offset in the Y Direction.<br>
 *         This will flip the y offset for each site from the reference die.</td></tr>
 * <tr><td>Initial wafer SRQ</td><td>string</td><td></td><td>This setting must be set according to the Prober's "Initial Wafer SRQ" setting.
 *         It can be found under [GPIB PARAMETER SETTING] of the prober to determine if first wafer of lot is indicated with SRQ0x4A and SRQ0x46 or just SRQ0x46.<br>
 *         Valid choices are "46" or "46+4A". "4A" by itself is not supported.</td></tr>
 * <tr><td>PVT_TIME_PERIODE</td><td>CURI_LONG</td><td>1</td><td>Used with "PVTxx" command. Valid inputs are 1 thru 96. Only valid if High-Precision Chuck is detected.</td></tr>
 * <tr><td>EnableDebug</td><td>bool</td><td>FALSE</td><td>When TRUE, debug messages will be enabled.</td></tr>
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
 * <tr><td>Wafers Remaining</td><td>CURI_LONG</td><td>Requires "Use WI" TRUE.</td></tr>
 * <tr><td>RC</td><td>string</td><td>Requires "Use RC" TRUE.</td></tr>
 * <tr><td>IDR</td><td>string</td><td>equires "Use IDR" TRUE.</td></tr>
 * <tr><td>xCenter</td><td>string</td><td>Requires GetProberData TRUE and prober rev 12.11 or greater. From "CD" query.</td></tr>
 * <tr><td>yCenter</td><td>string</td><td>Requires GetProberData TRUE and prober rev 12.11 or greater. From "CD" query.</td></tr>
 * <tr><td>CENTER_DIE_OFFSET_X</td><td>string</td><td>Requires GetProberData TRUE and prober rev 12.11 or greater. From "CO" query.</td></tr>
 * <tr><td>CENTER_DIE_OFFSET_Y</td><td>string</td><td>Requires GetProberData TRUE and prober rev 12.11 or greater. From "CO" query.</td></tr>
 * <tr><td>CARD_TYPE</td><td>string</td><td>Requires GetProberData TRUE and prober rev 12.11 or greater. From "pt" query.</td></tr>
 * <tr><td>card_id</td><td>string</td><td>Requires GetProberData TRUE and prober rev 12.11 or greater. From "pc" query.</td></tr>
 * <tr><td>Handler ID</td><td>string</td><td>Requires GetProberData TRUE and prober rev 12.11 or greater. From "F1" query</td></tr>
 * <tr><td>HANDLER_TYPE</td><td>string</td><td>Requires GetProberData TRUE and prober rev 12.11 or greater. From "Ft" query.</td></tr>
 * <tr><td>Over Drive</td><td>string</td><td>Die Overdrive value.</td></tr>
 * <tr><td>Equipment Temperature</td><td>string</td><td>Response from "f1" command.</td></tr>
 * <tr><td>Wafer Scribe</td><td>string</td><td>Response from "n" command.</td></tr>
 * <tr><td>Machine Number</td><td>string</td><td>Machine Number from "F" command.</td></tr>
 * <tr><td>SettingTemperature</td><td>string</td><td>Target Temperature from "f2" command.</td></tr>
 * <tr><td>TEST_CONDITIONS</td><td>string</td><td>Response from "?aTC" command.</td></tr>
 * <tr><td>TESTING_MODE</td><td>string</td><td>Character[0] from "?aTC" command.</td></tr>
 * <tr><td>RE_TESTING_CONDITIONS</td><td>string</td><td>Character[1] from "?aTC" command.</td></tr>
 * <tr><td>DESIGNATED_BIN_DATA</td><td>string</td><td>Substr(2) from "?aTC" command.</td></tr>
 * <tr><td>LOT_PARAMETER</td><td>string</td><td>Response from "g" command with spaces removed.</td></tr>
 * <tr><td>LotName</td><td>string</td><td>Substr(3) from "g" command.</td></tr>
 * <tr><td>WaferDie_Orientation</td><td>string</td><td>Response from "?aAD005" command</td></tr> 
 * <tr><td>WAFER_PARAMETERS</td><td>string</td><td>Response from "G" command.</td></tr>
 * <tr><td>SetupName</td><td>string</td><td>Substr(0, 20) from "G" command.</td></tr>
 * <tr><td>FlatOrientation</td><td>string</td><td>Character[21] from "G" command.</td></tr>
 * <tr><td>MULTI_CHANNEL_PARAMETERS</td><td>string</td><td>Response from "G#003" or "ML" command for each touchdown.</td></tr>
 * <tr><td>PROBER_INFO</td><td>string</td><td>Response from RobotIDCommand (typically ?V2)</td></tr>
 * <tr><td>PROBER_INFO_MachineNo</td><td>string</td><td>Substr(0, 19) from RobotIDCommand (typically ?V2)</td></tr>
 * <tr><td>PROBER_INFO_SoftwareVer</td><td>string</td><td>Substr(21, 40) from RobotIDCommand (typically ?V2)</td></tr>
 * <tr><td>PROBER_INFO_ProberType</td><td>string</td><td>Substr(42, 61) from RobotIDCommand (typically ?V2)</td></tr>
 * <tr><td>OVERTRAVEL</td><td>string</td><td>Response from "?aAD003" command.</td></tr>
 * <tr><td>POWER_ON_TIME</td><td>string</td><td>Response from "POT" command. Only valid if High-Precision Chuck is detected.</td></tr>
 * <tr><td>PVT_HT_LT</td><td>string</td><td>Response from "PVTxx" command. Only valid if High-Precision Chuck is detected.</td></tr>
 * </TABLE>
 *
 * \par Example Configuration File Entry
 *
 * \code
    <Equipment EquipmentName="TEL Series V2"  Library="tel_P8_v2" MappingEquipment="TRUE">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="5">
                <!-- boolSetting token="USE_IBCLR" value="FALSE"/ -->
                <!-- boolSetting token="Log Communications" value="TRUE"/ -->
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
 * \par TEL Prober GPIB Settings
 * The following table shows TEL Prober GPIB Settings that are needed to work with the tel_P8_v2 driver..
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
 * <tr><td>Output SRQ of Command/Parameter error</td><td>Yes</td><td>Error SRQ is not output.</td></tr>
 * <tr><td>Auto unload with alignment error signal or with the u,U command</td><td>Auto</td><td>
 * Unload without waiting for the u or U command.</td></tr>
 * <tr><td>Output SRQ4E(H) at lot end</td><td>Yes</td><td>Choose whether to output Assist SRQ4E(H) when lot-end assist is generated.</td></tr>
 * <tr><td>SRQ4D(H) Output count at consecutive failures</td><td>Not output</td><td>SRQ4D(H) is not output.</td></tr>
 * <tr><td>Correspond to p1,p2 command</td><td>No</td><td>Do not support "p1" or "p2" command.</td></tr>
 * <tr><td>Output SRQ4E(H) of Assist During PMI</td><td>No</td><td>Do not output SRQ4E(H) for assist during PMI.</td></tr>
 * <tr><td>Output SRQ4E(H) of Assist During IDI</td><td>No</td><td>Do not output SRQ4E(H) for assist during IDI.</td></tr>
 * <tr><td>Z Position at Initial Die</td><td>Separate</td><td>Z axis when it moved to the Initial Die will be separate position. 
 * Prober needs Z command to contact.</td></tr>
 * <tr><td>Output SRQ62(H) at the StopSW make testing stop</td><td>Yes</td><td>Output SRQ62(H) when the prober stopped the 
 * movement of X/Y stage transfer command by Stop switch.</td></tr>
 * <tr><td>Output SRQ4C(H) at auto-unload on alignment error</td><td>Yes</td><td>Output SRQ4C(H) on error.</td></tr>
 * <tr><td>Unload Wafer Command Delay</td><td>0.0</td><td>Delay to wait (in seconds) before sending the wafer Unload/U command to the prober.</td></tr>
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
 *
 */
// tel_P8_v2.cpp : Defines the initialization routines for the DLL.
//

#include "curi_logging.h"

using namespace curi;


#include <kph2curi_helper.h>
#include <cmos_PrecisionTimer.h>
#include <queue>

#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>
#include <cmos_curi_barcode.h>

#include <stdarg.h>
#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <sys/stat.h>
#include <bitset>


using namespace std;

class theHandler : public kph_helper {
private:
    std::string bin_to_str(int bin); //char *bin_to_str(int bin, char *str);
    bool GetWaferSetup(void);
    bool GetCurrentLotWaferID(void);
    bool MachineNumberRequest_F(void);
    bool ParseScribeData();
    bool ParseLotAndWaferID();
    bool TestProberIdle_S1(unsigned int& proberIdle);
    bool GetTestCondition__aTC(void); // run GPIB command '?aTC'
    bool GetOvertravel__aAD003(void);
    bool GetProberTemperature_f1(void);
    bool GetProberSettingTemperature_f2(void);
    bool GetPotValue_POT(void);
    bool GetPVT_HT_LT_Value(void);
    bool ReadCuriXMLTokens(void);
    bool TestCuriXML_SS_Token(string token_name); // string  token value expected
    bool TestCuriXML_S_Token(string token_name, string& token_value); // string  token value expected
    bool TestCuriXML_B_Token(string token_name, bool& token_value); // boolean token value expected
    bool TestCuriXML_L_Token(string token_name, CURI_LONG& token_value); // CURI_LONG    token value expected
    bool GetRobotID(void);
    bool GetWaferID_n(void);
    bool LotParameterRequest_g(void);
    bool CassetteStatusRequest_S(void);
    bool WaferNumberRequest_w(void);
    bool WaferDie_Orientation__aAD005(void);
    void removeNonPrintChar(string& str);
    void removeChar(string& str, char garbage);
    int  string_to_int(const string &s);
    double string_to_double(const string &s);
    bool test_Commands_Version(void);
    void HandleStartOfWafer(void);     
    void GPIB_BasicComands_FirstWaferDie(void);
    bool tellProberToIndex();
    bool initRSTAT();
    bool finishRSTAT();



    char m_idBuffer[1024];
    std::string m_lotID;  // lotID taken from the "n" command.
    std::string m_waferID; // used in scribe template.
    
    DI_WAFER_ORIGIN m_origin;
    SUBSTRATE_TYPE  m_substratetype;
    CURI_LONG       m_xTrans, m_yTrans;

    bool m_firstTestAfterInit;
    bool m_binaryBinning;
    bool m_binHardBin;
    bool m_passFailOnly;
    int  m_lotNumber; // used in scribe template.
    int  m_mapNumber;
    bool m_lotWaferInfoSet; // used in scribe template
    std::string m_dieIndex;
    std::string m_overDrivePerDevice;
    std::string m_scribeTemplate; // used in scribe template
    std::string m_scribeAutoScan; // used in scribe auto scan
    bool m_useRC;
    bool m_useWI;
    bool m_useIDR;
    bool m_useg;
    float m_revF;
    bool m_proberData;
    bool m_InvertXCoord;
    bool m_InvertYCoord;
    bool m_need46;
    bool m_need4a;

    bool   m_ReadCuriXMLTokens;
    string m_RobotIDCommand; // from token RobotIDCommand
    string m_RobotID; // response from RobotIDCommand sets token RobotID

    string m_Machine_Number; // TEL Command "F"
    string m_Temperature; // TEL Command "f1"
    string m_SettingTemperature; // TEL Command "f2"
    string m_TEST_CONDITIONS; // TEL Command "?aTC"

    string m_TESTING_MODE; // comes with TEL Command "?aTC"
    string m_RE_TESTING_CONDITIONS; // comes with TEL Command "?aTC"
    string m_DESIGNATED_BIN_DATA; // comes with TEL Command "?aTC"
    bool   m_SortTempPerDie;
    string m_LOT_PARAMETER;
    string m_LotName_g;  // Will hold the LotID taken from the "g" command.
    string m_WaferNumber_w; // get by "w" command
    string m_WaferID;       // get by "n" command
    string m_RawWaferID_n;    // get by "n" command
    string m_PROBER_INFO;   // comes with TEL Command "?V2"
    string m_PROBER_INFO_MachineNo; // subset of TEL Command "?V2"
    string m_PROBER_INFO_SoftwareVer; // subset of TEL Command "?V2"
    string m_PROBER_INFO_ProberType; // subset of TEL Command "?V2"

    string m_OVERTRAVEL; // stores result of GPIB Command "?aAD003"
    bool   m_SRQ_STOP_STATUS_flag;

    string m_POWER_ON_TIME; // stores result of GPIB Command "POT", only used if High-Precision-Chuck is detected
    string m_PVT_Cmd;
    CURI_LONG m_PVT_TIME_PERIODE;
    string m_PVT_HT_LT;

    bool   m_xmlTokenNotReadable; // Hans Lauer true if a token in the curi_config.xml file was not found
    string m_curi_xml_error_string;
    bool   m_bErrorGpibCom; // Hans Lauer true....if a communication failure occurs with the GPIB.
    // bool   m_bBin8; // true if Hard Bin 8 error was set in the Test Program.

    bool   m_high_precision_chuck_detected;
    string m_WaferDie_Orientation;
    bool   m_first_wafer;
    bool   m_wafer_started;
    string m_CassetteStatus;
    bool   m_debug;
    Logger *m_logger;
    bool m_useRSTAT;
    bool m_isRemoteStarted;    
    string m_ProberVersion;
    string m_S1MinVersion;
    string m_aTCMinVersion;

    int m_unloadWaferDelayMs; // delay in ms
    std::queue< std::pair< std::string, int > > m_delayedWrite;

    inline int runDelayedWrite() {
        int retCode = 0;
        // If there are commands in the queue, then get *only* the first
        // delay, apply it (if any) and run the command when the delay has expired.
        // And of course, pop the command from the queue
        if(!m_delayedWrite.empty()) {
            // auto should be std::pair< std::string, int >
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

    theHandler(curi::plugins::equipment_controller& ctrl, const std::string& name, const std::string& rev) : kph_helper(ctrl, name, rev), m_logger(NULL)  {
        
	m_origin = ORIGIN_TOP_LEFT;
        m_substratetype = SUBSTRATETYPE_WAFER;
        m_xTrans = 1, m_yTrans = 1;        
        m_idBuffer[0] = '\0';
        m_lotID = "UnknownLot";
        m_waferID = "";
        m_WaferNumber_w = "";
        m_firstTestAfterInit = false;
        m_lotNumber = 0;
        m_binaryBinning = true;
        m_binHardBin = true;
        m_passFailOnly = false;
        m_mapNumber = 0;
	m_lotWaferInfoSet = false;
        m_dieIndex = "";
        m_overDrivePerDevice = "";
        m_scribeTemplate = "";
        m_scribeAutoScan = "";
        m_useRC = false;
        m_useWI = false;
        m_useIDR = false;
        m_useg = false;
	m_proberData = false;
	m_InvertXCoord = false;
	m_InvertYCoord = false;
	m_need46 = false;
	m_need4a = false;
	m_unloadWaferDelayMs = 0;


        m_ReadCuriXMLTokens = false;
        m_RobotID = "?";
        m_RobotIDCommand = "?";

        m_Machine_Number = "?";
        m_Temperature = "?";
        m_SettingTemperature = "?";
        m_TEST_CONDITIONS = "?";
        m_TESTING_MODE = "?"; // comes with m_TEST_CONDITIONS
        m_RE_TESTING_CONDITIONS = "?"; // comes with m_TEST_CONDITIONS
        m_DESIGNATED_BIN_DATA = "?"; // comes with m_TEST_CONDITIONS
        m_LOT_PARAMETER = "?";
        m_LotName_g    = "?";
        m_WaferID    = "?";
        m_RawWaferID_n = "";

        m_SortTempPerDie = false;
        m_PROBER_INFO = "?"; // comes with TEL Command "?V2"
        m_PROBER_INFO_MachineNo = "?"; // subset of TEL Command "?V2"
        m_PROBER_INFO_SoftwareVer = "?"; // subset of TEL Command "?V2"
        m_PROBER_INFO_ProberType = "?"; // subset of TEL Command "?V2"
        m_OVERTRAVEL = "?";
        m_SRQ_STOP_STATUS_flag = false;
        m_POWER_ON_TIME = "?";
        m_PVT_Cmd = "";
        m_PVT_TIME_PERIODE = 1;
        m_PVT_HT_LT = "?";


        m_xmlTokenNotReadable = false;
        m_curi_xml_error_string = "";
        m_bErrorGpibCom = false;
        // m_bBin8 = false;

        m_high_precision_chuck_detected = false;
        m_WaferDie_Orientation = "";
        m_first_wafer    = true;
        m_wafer_started  = false;
        m_CassetteStatus = "";
	m_debug          = false;
	std::string equipment_name("");
	ctrl.getS("Validated Equipment Name", equipment_name);
	bool logging_enable(false);
	m_logger = new Logger(ctrl.getB("CURI Logging", logging_enable), equipment_name);
        m_useRSTAT = false;
        m_ProberVersion = "";
        m_S1MinVersion = "Xby00-R015.01-x";
        m_aTCMinVersion = "Jby00-R015.00-b";
        m_isRemoteStarted = false;
    }

    ~theHandler() {
        if ( m_logger !=NULL )
            delete m_logger;
    }

    kph_return   kph_init(void);
    kph_return   kph_go(void);
    kph_DevEvent kph_isReady(int numDuts, int *activeDuts);
    kph_return   kph_binOut(int nDuts, int *activeDuts, int *isPass, int *hardBin, int *softBin);

    int connectDevice(void);
    int disconnectDevice(void);
    int noop_unload(void);
    int noop_SetAlarm(void);
    int noop_ClearAlarm(void);
    
    bool onLotStart(std::string& lotID, CURI_LONG& lotNumber) 
    {  // must run after prober setup is completed
	Tokens tokens;
        if (m_debug) cout <<  "ssssssssssssssssssssssssssssssssssssssssssssssssssssss onLotStart\n";
	
	bool result = GetCurrentLotWaferID();
	if (result) {
	    lotID = m_lotID;
	    lotNumber = m_lotNumber;
	}

        // Tempurature stuff
        bool b = false; 
        ctrl().getB("Use f2", b);
	if (b && GetProberSettingTemperature_f2()) {
            double l_setTo = 0.0;
            if (1 == sscanf(m_SettingTemperature.c_str(), "%lf", &l_setTo)) 
		ctrl().setD("Set To Temperature", l_setTo);
	}

	m_wafer_started = false;

        if (m_debug) cout <<  "eeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeee onLotStart\n";

	std::stringstream ss;
	ss << lotNumber;
	tokens.push_back("OUT:" + lotID + ":" + ss.str());
	m_logger->log(tokens);
	tokens.push_back("OUT:TRUE");
	m_logger->log(tokens);
        return true;
    } // onLotStart

    bool onSubLotStart(std::string& subLotID, CURI_LONG& subLotNumber) 
    {
	Tokens tokens;
        if (m_debug) cout << "ssssssssssssssssssssssssssssssssssssssssssssssssssssss onSubLotStart" << endl;

	bool result = GetCurrentLotWaferID();
	if (result) {
	    subLotNumber = m_mapNumber;
	    char buf[8];
            sprintf(buf, "%02d", static_cast<int32_t>(subLotNumber));
            subLotID = buf;
	}
	
        if (m_debug) cout << "eeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeee onSubLotStart" << endl;
	std::stringstream ss;
	ss << subLotNumber;
	tokens.push_back("OUT:" + subLotID + ":" + ss.str());
	m_logger->log(tokens);
	tokens.push_back("OUT:TRUE");
	m_logger->log(tokens);
	return true;
    }  // onSubLotStart

    bool onMapStart(std::string& mapID, CURI_LONG& mapNumber) 
    {
        Tokens tokens;
        if (m_debug) cout << "ssssssssssssssssssssssssssssssssssssssssssssssssssssss onMapStart" << endl;
        
	bool result = GetCurrentLotWaferID();
	if (result) {
	    if (m_debug) cout <<  "                        onMapStart, m_mapNumber = |" << m_mapNumber << "|\n";
	    if (m_debug) cout <<  "                        onMapStart, m_waferID   = |" << m_waferID << "|\n";
	    mapNumber = m_mapNumber;
            mapID = m_waferID;
	}

        if (m_useRC) {
	    if (m_debug) cout <<  "                                                      onMapStart m_useRC\n";
	    std::string reply("");
	    if (ctrl().curiQuery("RC", reply)) {
		ctrl().setS("RC", reply);
	    }
        }

        if (m_useWI) {
	    if (m_debug) cout <<  "                                                      onMapStart m_useWI\n";
	    std::string reply("");
	    if (ctrl().curiQuery("WI", reply)) {
		int32_t wafLeft = -1;
		if (1 != sscanf(reply.substr(0, 2).c_str(), "%d", &wafLeft)) wafLeft = -1;
		ctrl().setL("Wafers Remaining", wafLeft);
	    }
        }

        if (m_useIDR) {
	    if (m_debug) cout <<  "                                                      onMapStart m_useIDR\n";
	    std::string reply("");
	    if (ctrl().curiQuery("IDR", reply)) {
		ctrl().setS("IDR", reply);
	    }
        }

	std::stringstream ss;
	ss << mapNumber;
	tokens.push_back("OUT:" + mapID + ":" + ss.str());
	m_logger->log(tokens);
        if (m_debug) {
	    cout << "Map ID: " << mapID << ", Map number: " << mapNumber << endl;                 
	    cout << "eeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeee onMapStart" << endl;
	}
	tokens.push_back("OUT:TRUE");
	m_logger->log(tokens);
        return true;
    }

    bool onMapEnd(const std::string& mapID,CURI_LONG mapNumber) 
    {
	Tokens tokens;
        if (m_debug) cout << "ssssssssssssssssssssssssssssssssssssssssssssssssssssss onMapEnd" << endl;
        m_lotWaferInfoSet = false;
	m_wafer_started = false;
        if (m_debug) cout << "eeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeee onMapEnd" << endl;
	tokens.push_back("OUT:TRUE");
	m_logger->log(tokens);
        return true;
    }
    
    bool onLotEnd(const std::string& ID, CURI_LONG lotNumber) 
    {
	Tokens tokens;
	m_lotWaferInfoSet = false;
	m_wafer_started = false;
	tokens.push_back("OUT:TRUE");
	m_logger->log(tokens);
	return true;
    }
};

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& ctrl) {
    theHandler *handler = new theHandler(ctrl, "TEL_Series_V2", "1.05");
    return handler;
}

CMOS_CURI_CLEAR_EQUIPMENT curi_clear_equipment(curi::plugins::equipment* thisRobot) {
    if (NULL == thisRobot) return false;
    delete (theHandler *) thisRobot;
    return true;
}


bool scan_xy_string(char *xyStr, int *x, int *y);

#define SRQ_X_DRIVE_COMPLETE            0x41
#define SRQ_Y_DRIVE_COMPLETE            0x42
#define SRQ_Z_UP_COMPLETE               0x43
#define SRQ_Z_DOWN_COMPLETE             0x44
#define SRQ_MARKING_COMPLETE            0x45
#define SRQ_TEST_FIRST_DIE              0x46
#define SRQ_INDEX_COMPLETE              0x47
#define SRQ_LOT_END                     0x48
#define SRQ_TEST_PREP_COMPLETE          0x49
#define SRQ_FIRST_WAFER                 0x4a
#define SRQ_END_WAFER                   0x4b
#define SRQ_ALIGNMENT_ERROR             0x4c
#define SRQ_CONT_FAIL_ERROR             0x4d
#define SRQ_PROBER_ASSIST               0x4e
#define SRQ_OFF_WAFER                   0x4f
#define SRQ_PROBER_ERROR                0x50
#define SRQ_TEST_PREP_NOT_COMPLETE      0x51
#define SRQ_PARM_RECV_COMPLETE          0x52
#define SRQ_Z_LIMIT                     0x53
#define SRQ_RECEIVED_PASS               0x58
//#define SRQ_RECEIVED_FAIL               0x59
#define SRQ_PROCESS_COMPLETE            0x59 //ok
#define SRQ_STOP_STATUS                 0x62
#define SRQ_FAILMORE                    0x63
#define SRQ_MANUAL_TEST                 0x68



/******************************************************************************/
int ML2INT(char *s) {
    int retVal = 0;
    char c1, c2;

    c1 = s[0];
    c1 &= 0x1F;
    c2 = s[1];
    c2 &= 0x0F;

    retVal |= c1;
    retVal <<= 4;
    retVal |= c2;

    if (s[0] & 0x020) retVal |= ~(0x01FF);

    return retVal;
}

/******************************************************************************/
int tel_configGpib(void) {

#if 0
    gpibConfig(ph_GPIB_dev(), 3, T10s); // timeout
    gpibConfig(ph_GPIB_dev(), 4, 1); // no EOT on writes
    gpibConfig(ph_GPIB_dev(), 6, 0); // no parallel poll
    gpibConfig(ph_GPIB_dev(), 12, 1); // EOS detection disabled
    gpibConfig(ph_GPIB_dev(), 13, 0); // no EOI with EOS
    gpibConfig(ph_GPIB_dev(), 15, 0xA); // EOS char = LF
    gpibConfig(ph_GPIB_dev(), 19, 0); // gpibRead byte swapping disabled      
    gpibConfig(ph_GPIB_dev(), 20, 0); // ibwrt byte swapping disabled
    gpibConfig(ph_GPIB_dev(), 24, 4); // serial poll timeout 300 us
#endif
    //    gpibConfig(ph_GPIB_dev(), 13, 1);	  // no EOI with EOS

    return K_OKAY;
}

/******************************************************************************/
kph_return theHandler::kph_init(void) 
{
    Tokens tokens;
    // Keep this here so it can go off immediately.
    // No other token stuff should go here.
    ctrl().getB("EnableDebug", m_debug);
    // fprintf(stderr, "m_debug: %d\n", m_debug);

    m_logger->log(tokens);
    return 1;
}


/******************************************************************************/
kph_return theHandler::kph_go(void) { // This function is called when the start button is pressed on Front Panel
    Tokens tokens;
    char buf[50], *p, rev[50];

    if (m_debug) cout << "ssssssssssssssssssssssssssssssssssssssssssssssssssssssss kph_start / go" << endl;

    static bool setupFail(false);
    if (setupFail == true) {
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
	return false;
    }

    if (m_ReadCuriXMLTokens == false) {
        if (!ReadCuriXMLTokens()) {
	    cout << "ReadCuriXMLTokens Error > " <<  m_curi_xml_error_string << endl;
	    tokens.push_back("OUT:FALSE");
	    m_logger->log(tokens);
            return false;
        }
    }

    m_ReadCuriXMLTokens = true;

    ph_set_subStrateType(m_substratetype);

    // Get the Scribe Template if it exists
    m_scribeTemplate = "";
    ph_get_kpi_string("Scribe Template", m_scribeTemplate);

    m_scribeAutoScan = "";
#if defined(_unison_) && defined(__x86_64__)
    ph_get_kpi_string("Scribe Auto Scan", m_scribeAutoScan);
#else
    // m_scribeAutoScan is always empty.
#endif

    //  char res[512], *p; //buf[512];
    // p = res;

    string strBuf("");
    m_origin = ORIGIN_TOP_LEFT;
    
    if (ph_get_kpi_string("MAP_ORIGIN", strBuf)) {
        if      (_STRNICMP_("ORIGIN_TOP_LEFT", strBuf.c_str()) == 0) m_origin = ORIGIN_TOP_LEFT;
        else if (_STRNICMP_("ORIGIN_TOP_RIGHT", strBuf.c_str()) == 0) m_origin = ORIGIN_TOP_RIGHT;
        else if (_STRNICMP_("ORIGIN_BOTTOM_LEFT", strBuf.c_str()) == 0) m_origin = ORIGIN_BOTTOM_LEFT;
        else if (_STRNICMP_("ORIGIN_BOTTOM_RIGHT", strBuf.c_str()) == 0) m_origin = ORIGIN_BOTTOM_RIGHT;
    }
    
    ph_set_origin(m_origin);

    switch (m_origin) {
    case ORIGIN_TOP_LEFT:
        if (m_debug) cout << "Function:kph_start: ORIGIN_TOP_LEFT\n";
        m_xTrans =  1;
        m_yTrans = -1;
        break;
    case ORIGIN_TOP_RIGHT:
        if (m_debug) cout << "Function:kph_start: ORIGIN_TOP_RIGHT\n";
        m_xTrans = -1;
        m_yTrans = -1;
        break;
    case ORIGIN_BOTTOM_LEFT:
        if (m_debug) cout << "Function:kph_start: ORIGIN_BOTTOM_LEFT\n";
        m_xTrans =  1;
        m_yTrans =  1;
        break;
    case ORIGIN_BOTTOM_RIGHT:
        if (m_debug) cout << "Function:kph_start: ORIGIN_BOTTOM_RIGHT\n";
        m_xTrans = -1;
        m_yTrans =  1;
        break;
    case ORIGIN_UNDEFINED:
        if (m_debug) cout << "Function:kph_start: ORIGIN_UNDEFINED\n";
        break;
    }

    clearGPIB_buffer();


    
    // The default Binning Mode is "Hex" So if it is not defined in curi_conf.xml 
    // the value will be "Hex"
    strBuf = "Hex";
    if (ph_get_kpi_string("Binning Mode", strBuf)) {
        if (_STRNICMP_("Parallel", strBuf.c_str()) == 0)
            m_binaryBinning = false;
        else if (_STRNICMP_("Pass Fail", strBuf.c_str()) == 0)
            m_passFailOnly = true;
    }

    if (ph_get_kpi_string("BIN_TYPE", strBuf)) {
        if (_STRNICMP_("SOFT", strBuf.c_str()) == 0) m_binHardBin = false;
    }
    

    m_dieIndex = "";
    ph_get_kpi_string("Die Index", m_dieIndex);
    m_overDrivePerDevice = "";
    ph_get_kpi_string("Per Die OverDrive", m_overDrivePerDevice);

    m_useRC = false;
    m_useWI = false;
    m_useIDR = false;
    m_useg = false;

    ctrl().getB("Use RC", m_useRC);
    ctrl().getB("Use WI", m_useWI);
    ctrl().getB("Use IDR", m_useIDR);
    ctrl().getB("Use g", m_useg);

    double delay(0.0);
    if(ctrl().getD("Unload Wafer Command Delay", delay)) {
        m_unloadWaferDelayMs = static_cast< int >(delay * 1000);
    }
    else {
        m_unloadWaferDelayMs = 0;
    }

    ctrl().getB("GetProberData", m_proberData);

    m_InvertXCoord = false;
    m_InvertYCoord = false;
    ctrl().getB("INVERT X_COORD", m_InvertXCoord);
    ctrl().getB("INVERT Y_COORD", m_InvertYCoord);
        
    std::string initialSRQ("");
    ctrl().getS("Initial wafer SRQ", initialSRQ);
    if (!initialSRQ.empty()) {
	m_need46 = initialSRQ.find("46") != std::string::npos;
	m_need4a = (initialSRQ.find("4a") != std::string::npos) || (initialSRQ.find("4A") != std::string::npos);
	if (m_need4a && !m_need46) {
	    // Error condition.  Not supported in this driver using the "S1" command.
	    std::string errmsg("Initial wafer SRQ set to 4A is not supported\n");
	    errmsg += "The prober setting needs to be 46 or 46+4A.\n";
	    errmsg += "Change the Initial wafer SRQ setting in curi_conf.xml to match.";
	    ctrl().sendCuriMessage("Error", errmsg);
	    setupFail = true;
	    tokens.push_back("OUT:FALSE");
	    m_logger->log(tokens);
	    return false;
	}
    }

    if (!(phQuery(m_RobotIDCommand.c_str(), buf, sizeof (buf)) < 0)) {
        p = strchr( buf, ',');
        if(p){
            *p = '\0'; p++;
            char *p2 = p;
            p = strchr( p2, ',' );
            if(p){
                *p = 0;
                strcpy(rev,p2);
                p2 += 7;
                strcpy(buf,p2);
                sscanf(buf, "%f", &m_revF);
                if (m_debug) cout << "Prober Software Version : "<< m_revF <<endl;
            }
        }

        std::string refS("Xyy00-P014.08-Tx");
        std::string newS(rev);
        m_ProberVersion = newS;
        if ( refS.compare(newS) <= 0  )  m_useRSTAT = true;

        // When the RSTAT command has been integrated on a prober then this comment can be deleted
        // as well as m_useRSTAT = false below. But until then keep the RSTAT command disabled
        // and only allow it enabled thru the use of the "Use Remote Start" token set to true.
        m_useRSTAT = false;

        if (ph_get_kpi_string("Use Remote Start", buf)) {
            if (_STRNICMP_("FALSE", buf) == 0) m_useRSTAT = false;
            else if (_STRNICMP_("TRUE", buf) == 0) m_useRSTAT = true;
        }
        m_isRemoteStarted = false;
        if (m_useRSTAT){
            m_isRemoteStarted = initRSTAT();
            if(!m_isRemoteStarted) {
                tokens.push_back("OUT:FALSE");
                m_logger->log(tokens);
                return false;
            }
        }
    }
 
    m_SRQ_STOP_STATUS_flag = true;
   
    if (m_debug) cout << "eeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeee kph_start / go" << endl;
    tokens.push_back("OUT:TRUE");
    m_logger->log(tokens);
    return true;
} // kph_start 


/******************************************************************************/
kph_DevEvent theHandler::kph_isReady(int numDuts, int *activeDuts) {

    Tokens tokens;
    if (m_debug) cout << "ssssssssssssssssssssssssssssssssssssssssssssssssssssssss kph_DevReady" << endl;
    //     if (m_bBin8 == true)
    //        return DEV_NOT_READY;

    int spoll;
    static char buf[512], *p;
    static int l_cacheSRQ = -1;

    int l_isRetest = 0;
    std::vector<uint32_t> l_allSites;

    runDelayedWrite(); // send commands after long waits for the prober before the next start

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
	if (m_debug) cout << "1 >>>>>>>>>>>>>>>>>>>>>>>>> SRQ sent from Prober1   '0x" << hex << spoll << dec << "'\n";
    
	if ((spoll & SRQ_VALID) != SRQ_VALID) {
	    // This ph_serial_poll() does an ibwait, which is helpful to
	    // insure the device waits CURI_LONG enough for an answer from
	    // the prober.
	    spoll = ph_serial_poll();
	    if (m_debug) cout << "2 >>>>>>>>>>>>>>>>>>>>>>>>> SRQ sent from Prober1   '0x" << hex << spoll << dec << "'\n";
	}
    }
        
    if (m_debug) cout << "3 >>>>>>>>>>>>>>>>>>>>>>>>> SRQ accepted from CURI  '0x" << hex << spoll << dec << "'\n";
    
    switch (spoll) {
        case SRQ_CONT_FAIL_ERROR:
        case SRQ_MARKING_COMPLETE:
        case SRQ_Z_DOWN_COMPLETE:
        case SRQ_Y_DRIVE_COMPLETE:
        case SRQ_X_DRIVE_COMPLETE:
        case SRQ_OFF_WAFER:
        case SRQ_PROBER_ERROR:
        case SRQ_PARM_RECV_COMPLETE:
        case SRQ_Z_LIMIT:
        case SRQ_ALIGNMENT_ERROR:
        case SRQ_PROBER_ASSIST:
            if (m_debug) cout << "SRQ_PROBER_ASSIST received.\n";
	    tokens.push_back("OUT:DEV_NOT_READY");
	    m_logger->log(tokens);
            return DEV_NOT_READY;
            break;
        case SRQ_LOT_END:                   // SRQ 48
            if (m_debug) cout << "SRQ_LOT_END received.\n";
	    tokens.push_back("OUT:DEV_END_OF_LOT");
	    m_logger->log(tokens);
            return DEV_END_OF_LOT;
            break;
        case SRQ_MANUAL_TEST:
            if (m_debug) cout << "SRQ_MANUAL_TEST received.\n";
            // TEL does not allow any communications after SRQ_MANUAL_TEST. The procedure supposed by TEL developers is that the prober
            // sends SRQ_MANUAL_TEST to the tester signalling it to start manual test. It is expecting no results back. It is supposed that 
            // operator works on manual test from tehbeginning and till the end on tester terminal. The only thing the prober
            // accepts is "t" to signal that the manual test is finished. This signal is optional and the only thing it does is 
            // closing manual test window on prober's GUI. 
            // phWrite("t");      // Send 't' to release manual test <-- Will be decided later for Skyworks if they decide to ask TEL for modifications.
            // However CURI does not have API to tell tester to do manual test.
            // So we just ignore SRQ_MANUAL_TEST, supposing that the operator will move to tester terminal, conduct the manual test, then resume prober.
	    tokens.push_back("OUT:DEV_NOT_READY");
	    m_logger->log(tokens);
            return DEV_NOT_READY;
        case SRQ_Z_UP_COMPLETE:             // SRQ 43
            if (m_debug) cout << "SRQ_Z_UP_COMPLETE received.\n";
            //return DEV_NOT_READY;
        case SRQ_INDEX_COMPLETE:            // SRQ 47
            if (m_debug) cout << "SRQ_INDEX_COMPLETE received.\n";
            // phWrite("T");
            // return DEV_NOT_READY;
            // break; // if break is uncommented "SortTempPerDie" never works
        case SRQ_TEST_PREP_COMPLETE:        // SRQ 49
	    {
		if (m_debug) cout << "SRQ_TEST_PREP_COMPLETE received.\n";
		if (m_SortTempPerDie) {
		    if (!GetProberTemperature_f1()) {
			tokens.push_back("OUT:DEV_NOT_READY");
			m_logger->log(tokens);
			return DEV_NOT_READY;
                    }
		    if (m_debug) cout << "m_SortTempPerDie = true, GetProberTemperature_f1 executed\n";
		}
	    }
            break;
        case SRQ_FAILMORE:                  // SRQ 63
            if (m_debug) cout << "SRQ_FAILMORE received.\n";
            l_isRetest = 1;
            break;
        case SRQ_TEST_PREP_NOT_COMPLETE:    // SRQ 51
            if (m_debug) cout << "SRQ_TEST_PREP_NOT_COMPLETE received.\n";
            // T command returned 51 => Z seperate, so send Z command
            phWrite("Z");
            tokens.push_back("OUT:DEV_NOT_READY");
            m_logger->log(tokens);
            return DEV_NOT_READY;
            break;
        case SRQ_FIRST_WAFER:               // SRQ 4A  First wafer of LOT
            if (m_debug) cout << "SRQ_FIRST_WAFER received.\n";
	    if (m_need4a && m_need46) {
		l_cacheSRQ = ph_serial_poll(); // need to cache 46 before calling onLotStart 
	    }
            m_first_wafer = true;
            tokens.push_back("OUT:DEV_START_OF_LOT");
            m_logger->log(tokens);
	    return DEV_START_OF_LOT;
            // return DEV_NOT_READY;
            break;
        case SRQ_TEST_FIRST_DIE:            // SRQ 46
            if (m_debug) cout << "SRQ_TEST_FIRST_DIE received.\n";
            HandleStartOfWafer();         // sends "Z"
	    //phWrite("T"); // Send 'T' for Test Start. Next pass through will check for contact.
            tokens.push_back("OUT:DEV_NOT_READY");
            m_logger->log(tokens);
	    return DEV_NOT_READY;
            break;
        case SRQ_END_WAFER:                 // SRQ 4B
            if (m_debug) cout << "SRQ_END_WAFER received.\n";
            pushDelayedWrite("U", m_unloadWaferDelayMs);
            tokens.push_back("OUT:DEV_END_OF_WAFER");
            m_logger->log(tokens);
            return DEV_END_OF_WAFER;
            break;
        case SRQ_RECEIVED_PASS:             // SRQ 58
        case SRQ_PROCESS_COMPLETE:          // SRQ 59
	    // This should occur in sendBinInfo function 
	    // but keep it here in case the srq doesn't come in time.
	    tellProberToIndex();
	    tokens.push_back("OUT:DEV_NOT_READY");
	    m_logger->log(tokens);
            return DEV_NOT_READY;
            break;

            //		case SRQ_PROCESS_COMPLETE :
            //			break;
        case SRQ_STOP_STATUS:               // SRQ 62
            if (m_debug) cout << "SRQ_STOP_STATUS received.\n";
            m_SRQ_STOP_STATUS_flag = true;
            tokens.push_back("OUT:DEV_NOT_READY");
            m_logger->log(tokens);
            return DEV_NOT_READY;
            break;
        case 0x6A:
        case 0x69:
        case 0x6C:
            tokens.push_back("OUT:DEV_NOT_READY");
            m_logger->log(tokens);
            return DEV_NOT_READY;
            break;
        default:
            if (m_first_wafer) {
                unsigned int proberIdle;
                TestProberIdle_S1(proberIdle);
                if (proberIdle == 0 || proberIdle == 0x100 ) {
                    if (m_debug) cout <<  "theHandler::kph_DevReady :                                      Swtch: default: proberIdle = 0 or 0x100'\n";
		    GetProberTemperature_f1();
                    GPIB_BasicComands_FirstWaferDie();

                    /* Not Sure this code belongs here or in kph_start */
                    /* Should be okay to come after S1 command */
                    if(m_isRemoteStarted){
                        if( finishRSTAT() == true ){
                            tokens.push_back("OUT:DEV_NOT_READY");
                            m_logger->log(tokens);
                            return DEV_NOT_READY;
                        }
                    }
                    CassetteStatusRequest_S();
		    WaferNumberRequest_w();
                    GetWaferID_n();
                    m_first_wafer = false;
		    m_wafer_started = true;  // doing the same as StartOfWafer except "T" or "Z"
                    if (proberIdle == 0x0)
                        phWrite("T"); //0x0   Send test start signal.
                    else
                        phWrite("Z"); //0x100 Z-Axis Up  
                }
            }
            tokens.push_back("OUT:DEV_NOT_READY");
            m_logger->log(tokens);
            return DEV_NOT_READY;
            break;
    }

    //
    // If we get this far, then should be ready to test.
    //
    if (m_overDrivePerDevice.length()) {
        std::string reply("");
        ctrl().curiQuery(m_overDrivePerDevice, reply);
        ctrl().setS("Over Drive", reply);
    }
    // Get the on-wafer codes.
    //
    if (phQuery("O", buf, sizeof (buf)) < 0) {
        tokens.push_back("OUT:DEV_COMM_ERROR");
        m_logger->log(tokens);
        return DEV_COMM_ERROR;
    }

    int i;
    char mask;

    p = buf;

    int activeDutsCount = 0;
    for (i = 0, mask = 0x01; i < numDuts; i++, mask <<= 1) {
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

    // If there's no duts to test then index again and return.
    if(activeDutsCount == 0) {
	phWrite("Q"); // Index
	tokens.push_back("OUT:DEV_NOT_READY");
	m_logger->log(tokens);
	return DEV_NOT_READY;
    }

    if (phQuery("A", buf, sizeof (buf)) < 0) {
        tokens.push_back("OUT:DEV_COMM_ERROR");
        m_logger->log(tokens);
        return DEV_COMM_ERROR;
    }

    int curX = 0, curY = 0;

    if (scan_xy_string(buf, &curX, &curY)) {
        ph_set_xy(curX, curY);
    } else {
        tokens.push_back("OUT:DEV_NOT_READY");
        m_logger->log(tokens);
        return DEV_NOT_READY;
    }

    if (m_SRQ_STOP_STATUS_flag == true) {
        
        if (!GetProberSettingTemperature_f2()) { // get it at the beginning of a new wafer
            tokens.push_back("OUT:DEV_NOT_READY");
            m_logger->log(tokens);
            return DEV_NOT_READY;
        }
        
        if (!GetProberTemperature_f1()) { // get it at the beginning of a new wafer
            tokens.push_back("OUT:DEV_NOT_READY");
            m_logger->log(tokens);
            return DEV_NOT_READY;
        }

        if (!GetOvertravel__aAD003()) { // sets the OVERTRAVEL Token
            tokens.push_back("OUT:DEV_NOT_READY");
            m_logger->log(tokens);
            return DEV_NOT_READY;
        }

        if (!GetPotValue_POT()) {
            tokens.push_back("OUT:DEV_NOT_READY");
            m_logger->log(tokens);
            return DEV_NOT_READY;
        }
        if (!GetPVT_HT_LT_Value()) {
            tokens.push_back("OUT:DEV_NOT_READY");
            m_logger->log(tokens);
            return DEV_NOT_READY;
        }

        m_SRQ_STOP_STATUS_flag = false; // is set true again if SRQ 0x62 occurs
    }
    
    if (m_debug) cout << "eeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeee kph_DevReady" << endl;
    tokens.push_back("OUT:DEV_READY");
    m_logger->log(tokens);
    getBarcodeHelper().process2DID(l_allSites);
    return DEV_READY;
} // kph_DevReady


// 257 (0x101) comes to replace previously set value 256, because while being ok for binary binning mode
// in parallel mode 256 (0x100) is a legal value for bin #8. Not fit to use for "not set bin".
// The value 257 is greater than max bin number supported by format in binary binning mode, and (0x101) is not legal 
// bin number in parallel binning mode. Si, it is safe to use it as an indication of "not set bin". (aararaty)
static const int BIN_NOT_SET = 257;


/******************************************************************************/
std::string theHandler::bin_to_str(int bin) {
    std::string binStr = "@@@@@@@@";
    unsigned int sendBin = 0;

    if (m_binaryBinning) {
        sendBin = bin;
    } else {
        //as per andeew, the non-binary binning,the core/native processed already, eg, hbin30 from Unison.
        //the bin will be 536870912, ie, 0010 0000 0000 0000 0000 0000 0000 0000; need to shift left by one,then can use the binnary algo below!!
        sendBin = bin << 1;
    }

    for (unsigned int i = 0; i < 8; i++, sendBin >>= 4) {
        binStr[i] = (0x40 | (sendBin & 0x0F));
    }

    if (bin == 256) {
        binStr = "";
    }
    return binStr;
} //tel_bin_to_str


/****************   Binning structure of TEL *****************************************
    Single site or 4 site:
    "C"p/f[BBBBBBBB][BBBBBBBB][BBBBBBBB][BBBBBBBB]crlf

    More than 4 site:
    "C"p/f[BBBBBBBB][BBBBBBBB][BBBBBBBB][BBBBBBBB]p/f[BBBBBBBB][BBBBBBBB][BBBBBBBB][BBBBBBBB] ... cr lf
             site 1    site 2    site 3   site 4       site 5    site 6    site 7    site 8
    where B = 01000000  only using 4 lsb to show the hardware binning, therefore, one site uses up 8 byte.
              ----
    TEL prober starts counting site[1] as site1, site[2] as site2 and so on ......
 **************************************************************************************/
kph_return theHandler::kph_binOut(int nDuts, int *activeDuts, int *isPass, int *hardBin, int *softBin) 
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
	    new_buf = new_buf + "@" + bin_to_str((m_binHardBin ? hardBin[0] : softBin[0]));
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
	// The srq will either be SRQ_RECEIVED_PASS, SRQ_RECEIVED_FAIL or SRQ_PROBER_ERROR.

	int spoll = ph_directRSP();
	if ((spoll & SRQ_VALID) != SRQ_VALID) {
	    // This ph_serial_poll() does an ibwait, which is helpful to
	    // insure the device waits long enough for an answer from
	    // the prober.
	    spoll = ph_serial_poll();
	}

    if ((spoll == SRQ_RECEIVED_PASS) || (spoll == SRQ_PROCESS_COMPLETE)) {
	tellProberToIndex();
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
   
    for (i = 0; i < j; i++) {  // LINE 1061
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
	    new_buf = new_buf + bin_to_str(bins[0]) + bin_to_str(bins[1]) + bin_to_str(bins[2]) + bin_to_str(bins[3]);
	}
    }

    phWrite(const_cast<char*>(new_buf.c_str()));

    // The tel will send a srq after it receives the "C" command (binning)
    // handle the srq here and then tell the prober to move before leaving this function.
    // The srq will either be SRQ_RECEIVED_PASS, SRQ_RECEIVED_FAIL or SRQ_PROBER_ERROR.

    int spoll = ph_directRSP();
    if ((spoll & SRQ_VALID) != SRQ_VALID) {
	// This ph_serial_poll() does an ibwait, which is helpful to
	// insure the device waits long enough for an answer from
	// the prober.
	spoll = ph_serial_poll();
    }

    if ((spoll == SRQ_RECEIVED_PASS) || (spoll == SRQ_PROCESS_COMPLETE)) {
	tellProberToIndex();
    }

    tokens.push_back("OUT:K_OKAY");
    m_logger->log(tokens);
    return K_OKAY;

} // kph_SendBinInfo


/******************************************************************************/
int theHandler::connectDevice(void) {
    if (phWrite("Z") < 0) {
        return K_DEV_COMM_ERR;
    }
    return K_OKAY;

} // end tel_ChuckUp


/******************************************************************************/
int theHandler::disconnectDevice(void) {
    if (phWrite("D") < 0) {
        return K_DEV_COMM_ERR;
    }
    return K_OKAY;
} // end tel_ChuckDown


/******************************************************************************/
int theHandler::noop_unload(void) {    
    if (phWrite("U") < 0) return K_DEV_COMM_ERR;

    return K_OKAY;

} // end tel_UnloadWafer

/******************************************************************************/
bool theHandler::GetCurrentLotWaferID() {
    if (m_debug) {
	cout <<  "ssssssssssssssssssssssssssssssssssssssssssssssss       GetCurrentWaferID\n";
	cout << "This Function should be called when first wafer/die is indicated because there the n command is sent\n";
	cout << "and the response of n is used in here !!!\n";
    }


    // If not using ScribeTemplate then
    // Put the response to the "n" command into m_lotID and m_waferID
    // Put Cassette Slot number into m_mapNumber
    // If "Use g" is set then put response to "g" command in m_lotID.

    bool result = true;

#if defined(_unison_) && defined(__x86_64__)
    if (m_scribeTemplate.empty() && m_scribeAutoScan.empty() ) {
#else
    if (m_scribeTemplate.empty() ) {  // Not support Scribe Auto Scan
#endif
	result = ParseLotAndWaferID();

    }
    else {
	result = ParseScribeData();	
    }
    
    m_lotWaferInfoSet = result;

    return result;

} // end GetCurrentWaferID


/******************************************************************************/
bool scan_xy_string(char *xyStr, int *x, int *y) {
    if (!xyStr) return false;

    int len = strlen(xyStr);

    if (len < 6) return false;

    char xS[32], yS[32], *p;

    strcpy(xS, xyStr);
    p = xS;

    if ((*p == '-') || (*p == '+')) p++;

    p += 3;

    strcpy(yS, p);
    *p = '\0';

    *x = atoi(xS);
    *y = atoi(yS);

    return true;
}


/******************************************************************************/
int theHandler::noop_SetAlarm(void) {
    if (phWrite("e") < 0) {
        return K_DEV_COMM_ERR;
    }

    return K_OKAY;

} // end tel_SetAlarm


/******************************************************************************/
int theHandler::noop_ClearAlarm(void) {
    clearGPIB_buffer();
    if (phWrite("T") < 0) {
        return K_DEV_COMM_ERR;
    }

    return K_OKAY;
}


/******************************************************************************/
bool theHandler::GetWaferSetup(void) {
    Tokens tokens;
    if (m_debug) cout << "********** GetWaferSetup ************\n";
    // Get the wafer parameters
    
    char res[512], *p, buf[512];
    p = res;
    int xr, yr;
    //int multi_sites = 0;

    string TelSetupName("");
    string TelFlatOrientation("");
    string G003_not_used("");

    // m_origin is set during kph_go at load time.
    ph_set_origin(m_origin); 

    // Check for translation requirements on location code settings, this is
    // not needed for ML codes as they are already translated by the prober.    

    // G-Command Beginn
    if (phQuery("G", res, sizeof (res)) < 0) { // Wafer Parameter Request
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;
    }

    string G_response(res); // stores Wafer Parameter        
    if (m_debug) {
	fprintf(stderr, "G_response length %zu , size %zu\n", G_response.length(), G_response.size());
	fprintf(stderr, "G_response |0         1         2         3         4         5         6         7\n");
	fprintf(stderr, "G_response |01234567890123456789012345678901234567890123456789012345678901234567890\n");
	fprintf(stderr, "G_response |%s\n\n", G_response.c_str());
    }

    TelSetupName.append(G_response, 0, 20);
    removeNonPrintChar(TelSetupName);
    TelFlatOrientation = G_response[21];
    
    ctrl().setS("WAFER_PARAMETERS", G_response);
    ctrl().setS("SetupName", TelSetupName);
    ctrl().setS("FlatOrientation", TelFlatOrientation);

    p = res;

    strncpy(buf, p, 20);

    buf[20] = '\0';

    ph_set_waferName(buf);
    // This string can also be a TEL device setup, so pass as hidden
    // string to datalogger.

    kph_dlog_key_value("WAFER_SETUP_NAME", buf);

    p += 20; // Wafer Parameter G : ;

    switch (*p) { // Wafer Parameter G : Wafer Size 1 Byte
    case '4': ph_set_waferSize(WAFER_SIZE_4);
	break;
    case '5': ph_set_waferSize(WAFER_SIZE_5);
	break;
    case '6': ph_set_waferSize(WAFER_SIZE_6);
	break;
    case '8': ph_set_waferSize(WAFER_SIZE_8);
	break;
    case '9': ph_set_waferSize(WAFER_SIZE_9);
	break;
    case 'A': ph_set_waferSize(WAFER_SIZE_10);
	break;
    case 'B': ph_set_waferSize(WAFER_SIZE_11);
	break;
    case 'C': ph_set_waferSize(WAFER_SIZE_12);
	break;
    default: ph_set_waferSize(WAFER_SIZE_UNDEFINED);
    }

    p++;

    switch (*p) { // Wafer Parameter G : Orientation Flat direction 1 Byte
    case '0': ph_set_waferFlat(FLAT_TOP);
	break;
    case '3': ph_set_waferFlat(FLAT_RIGHT);
	break;
    case '5': ph_set_waferFlat(FLAT_BOTTOM);
	break;
    case '7': ph_set_waferFlat(FLAT_LEFT);
	break;
    default: ph_set_waferFlat(FLAT_UNDEFINED);
    }

    p++; // Wafer Parameter G : X index size

    int val;

    strncpy(buf, p, 5);
    buf[5] = '\0';
    xr = atoi(buf); // Was looking at atoi(p), should be buf

    p += 5; // Wafer Parameter G : Y index size
    strncpy(buf, p, 5);
    buf[5] = '\0';
    yr = atoi(buf); // Was looking at atoi(p), should be buf

    ph_setDieSize(xr, yr);

    p += 5; // Wafer Parameter G : Over drive
    strncpy(buf, p, 3);
    buf[3] = '\0';
    val = atoi(buf); // Was looking at atoi(p), should be buf

    ph_setOverDrive(val);

    p += 3; // Wafer Parameter G : Edge correct
    strncpy(buf, p, 2);
    buf[2] = '\0';
    ph_set_edgeCorrection(buf);

    p += 2; // Wafer Parameter G : Mode
    strncpy(buf, p, 1);
    buf[1] = '\0';
    ph_set_consecFailMode(buf);
    p++;

    strncpy(buf, p, 2); // Wafer Parameter G : Count
    buf[2] = '\0';
    val = atoi(buf);
    ph_set_consecFailCount(val);


    p += 2; // Wafer Parameter G : Skip

    ph_set_consecFailSkip((int) (*p));

    p++;

    strncpy(buf, p, 3); // Wafer Parameter G : X Pre-set
    buf[3] = '\0';
    xr = atoi(buf);
    p += 3;

    strncpy(buf, p, 3); // Wafer Parameter G : Y Pre-set
    buf[3] = '\0';
    yr = atoi(buf);
    p += 3;
    //
    // The preset is over-riding the center co-ords for wafermap
    // offseting! Remove reference to this.
    //
    //    ph_set_presetXY(xr, yr);

    p += 15; // Wafer Parameter G : Skip Dummy "0"'s

    //
    // Wafer Parameter G :  Now Check the multi-die portion of the string.
    // Byte 62 can be 0/1/F/L/M/N only 0/1 are checked
    if (*p == '0') { // Wafer Parameter G :  Single die. (Yes/No = 0)
        if (m_debug) cout << "GetWaferSetup: G_response : Single Site detected, Byte62 = " << G_response[62] << endl;
        ph_make_offset_table(1);
    }// Single Site end;
    else if (*p == '1') { // Wafer Parameter G : standard multiDie with location code. (Yes/No = 1)
        if (m_debug) cout << "GetWaferSetup: G_response : Standard multi testing (multi test mode = 2,3,4 or8) detected, Byte62 = " << G_response[62] << ", Byte63 = " << G_response[63] << endl;
        int mode, loc, ch2loc;

        p++; // Wafer Parameter G : Mode G-Byte63
        mode = (int) ((*p) - '0');
        p++; // Wafer Parameter G : Location G-Byte64 & 65

        strncpy(buf, p, 2);
        buf[2] = '\0';
        loc = atoi(buf);
        p += 2; // Wafer Parameter G : Multiple die G-Byte66

        if (*p == '0')ch2loc = 0;
        else ch2loc = 1;

        if (m_debug) cout << "GetWaferSetup: G_response : mode = " << mode << ", loc = " << loc << ", ch2loc = " << ch2loc << endl;

        switch (mode) { // G-Byte63
	case 2:
	    if (ch2loc) loc += 4;

	    if (m_debug) cout << "GetWaferSetup: G_response :case mode = " << mode << ",case loc = " << loc << ", ch2loc = " << ch2loc << endl;

	    switch (loc) { // Wafer Parameter G : Location G-Byte64 & 65, integer value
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
	    default:
		break;
	    }
	    break; // case 2

	case 3: 
	    {
		// SPR 162546:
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
	    default:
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
	default:
	    break; // switch mode
        }

        ph_set_xy_translation(m_xTrans, m_yTrans);
    }// G command Byte 63 1, STD multiDie end
    else { // Free form multiDie, need to check command "G#003"
        int i, nX, nY, xSign = 1, ySign = 1, cX, cY, nSites, xInvert = 1, yInvert = 1;
        char tmpCoord[32];
        bool horz = true;

        if (*p == 'M') { // G-Command Byte 62

            if (m_debug) cout << "GetWaferSetup: G_response : Special Multi Testing <256 DUT's detected, Byte62 = |" << G_response[62] << "|\n";

            char mlBuf[2048]; // Plenty of space for 256 sites.

            if (phQuery("ML", mlBuf, sizeof (mlBuf)) < 0) {
		tokens.push_back("OUT:FALSE");
		m_logger->log(tokens);	
		return false;
            }
	    if (m_debug) cout << "GetWaferSetup: ML response : |" << mlBuf << "|\n";
	    std::string ml_resp(mlBuf);
            ctrl().setS("MULTI_CHANNEL_PARAMETERS", ml_resp);


            p = mlBuf;
            nSites = ML2INT(p);
            p += 2;
            //sites count should NOT use same ML2INT func as below coordinate, because it does not has +/-;
            //issue will pop up if test >512 (2^9).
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
                cX = ML2INT(p);
                p += 2;
                cY = ML2INT(p);
                p += 2;
#if 0
                sprintf(msgHdr, "ML SITE %d", i);
                sprintf(msgBdy, "X Offset = %d\r\nY Offset = %d", cX, cY);
                MessageBox(GetFocus(), msgBdy, msgHdr, MB_OK | MB_TOPMOST);
#endif

		ph_set_xy_offset(i, cX*xSign*xInvert, cY*ySign*yInvert);
            }
        }// G-Command Byte 62 = 'M' end
        else {
            if (phQuery("G#003", res, sizeof (res)) < 0) {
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

            string G003_response(res);
	    if (m_debug) cout << "GetWaferSetup: MULTI_CHANNEL_PARAMETERS (G#003): |" << G003_response << "|\n";

            ctrl().setS("MULTI_CHANNEL_PARAMETERS", G003_response);

            p++;
            strncpy(tmpCoord, p, 2);
            tmpCoord[2] = '\0'; // Never terminated before.
            nX = atoi(tmpCoord);
            if (!nX) nX = 1; // Insure never 0
            p += 2;
            strncpy(tmpCoord, p, 2);
            tmpCoord[2] = '\0'; // Never terminated before.
            nY = atoi(tmpCoord);
            if (!nY) nY = 1; // Insure never 0
            p += 2;

            if (nX > 1) {
                if (*p == 'R') xSign = -1;
            }

            p++;
            if (nY > 1) {
                if (*p == 'D') ySign = -1;
            }

            p++;
            if (*p == 'Y') horz = false;

            nSites = nX * nY;

            ph_init_offset_table(nSites);
            ph_set_xy_offset(0, 0, 0);
            
            if(m_InvertXCoord) xInvert = -1;
            if(m_InvertYCoord) yInvert = -1;

	    for (i = 1; i < nSites; i++) {
                if (horz == true) {
                    cX = i % nX;
                    cY = (int) (i / nX);
                } else {
                    cX = (int) (i / nY);
                    cY = i % nY;
                }

		ph_set_xy_offset(i, (cX*xSign*xInvert), (cY*ySign*yInvert));
            }
        }
    }

    //
    // GIL UPDATE 28 Jan 2003 : Added code to retrieve the center x and y
    //

    //JR 5/22/06  - Only do if ProberData is TRUE

    if (m_proberData == true) {
        // CD, CO, pt, pc commands are described in Opus TEL documentation at
        // /vobs/lc-comp/csg_core/curi/documentation/external_equipment/opus_eg_tel

	//only query if sw rev supports the commands.
        if (m_revF > 12.11) {
            if (!(phQuery("CD", res, sizeof (res)) < 0)) {
                int xo, yo;
                p = res;
                p++; // Go past X
                strncpy(buf, p, 3);
                buf[3] = '\0';
                xo = atoi(buf);

                p += 4;
                strncpy(buf, p, 3);
                buf[3] = '\0';
                yo = atoi(buf); // To be sure
                ph_set_XYcenter(xo, yo);
            }
            if (!(phQuery("CO", res, sizeof (res)) < 0)) {
                p = strchr(res, 'Y');
                if (!p) p = strchr(res, 'y');
                if (p) {
                    *p = '\0';
                    p++;
                    kph_dlog_key_value("CENTER_DIE_OFFSET_Y", p);
                } else {
                    kph_dlog_key_value("CENTER_DIE_OFFSET_Y", "");
                }
                p = res;
                p++;
                kph_dlog_key_value("CENTER_DIE_OFFSET_X", p);

            }
            if (!(phQuery("pt", res, sizeof (res)) < 0)) {
                kph_dlog_key_value("CARD_TYPE", res);
            }
            if (!(phQuery("pc", res, sizeof (res)) < 0)) {
                kph_dlog_key_value("card_id", res);
            }
            if (!(phQuery("F1", res, sizeof (res)) < 0)) {
                kph_dlog_key_value("Handler ID", res); 
            }
            if (!(phQuery("Ft", res, sizeof (res)) < 0)) {
                kph_dlog_key_value("HANDLER_TYPE", res); 
            }
        }
    }
        
    tokens.push_back("OUT:TRUE");
    m_logger->log(tokens);	
    return true;
} // GetWaferSetup


/******************************************************************************/
bool theHandler::TestProberIdle_S1(unsigned int& proberIdle) {
    if ( m_ProberVersion.compare(m_S1MinVersion) < 0 )  {
        proberIdle = 0x0;
        std::string errmsg = "Current prober version " +m_ProberVersion + " doesn't support 'S1' command.\nRequired minimum version is " + m_S1MinVersion + ".\nPlease use the tel_P8 equipment driver instead of the tel_P8_v2 equipment driver.\n";
        ctrl().sendCuriMessage("Error", errmsg);
        return false;
    }

    if (m_debug) cout <<  "ssssssssssssssssssssssssssssssssssssssssssssssss       TestProberIdle_S1\n";
    string ProberState("");
    ctrl().curiQuery("S1", ProberState);
//    ctrl().curiWrite("S1");
//    int i = 1;
//    for (i = 1; i < 101; i++) {
//        cout << i << "+++++++++++++++++\n";
//        ctrl().curiRead(ProberState);
//        if(ProberState.size() > 0)
//            break;
//    }
    
    if (m_debug) cout << "+++++++++++++++++++++++++++++++++++++++++++++++++       Status S1 = |" << ProberState << "|\n";
    
    if(ProberState.at(ProberState.length()-1) > '1') {  // change last byte (represents Setup date can be 0,1,2 or 3 to 1 to have binary numbers on each position
        ProberState.at(ProberState.length()-1) = '1';
    }
    
    bitset<9> bin_str(ProberState);
    unsigned int ulProberState = bin_str.to_ulong();
    unsigned int MaskNumber    = ulProberState & 0x1FF;
    proberIdle = MaskNumber;

    if(MaskNumber != 0) {
        cout <<  "eeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeee       TestProberIdle_S1 return false\n";
        if (MaskNumber == 0x180) { // comes when wafer changes
            // m_bErrorGpibCom = true;
            cout << "Tel Prober Warning: Wafer is in unstable state, Reload Wafer and Test program, Command \"S1\" status = |" << ProberState << "|\n"; 
            // Error("Tel Prober Error: Wafer is in unstable state, Reload Wafer and Test program, Command \"S1\" status = |%s|\n", ProberState.c_str()); 
        }
        return false;
    }
    if (m_debug) cout <<  "eeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeee       TestProberIdle_S1 return true\n";
    return true;
} // TestProberIdle_S1


//******************************************************************************
//  <EIM>::GetTestCondition runs GPIB command '?aTC'
//
//  Description:
//      Reads the test condition from the prober and logs it.
//******************************************************************************
bool theHandler::GetTestCondition__aTC(void) {
    if ( m_ProberVersion.compare(m_aTCMinVersion) < 0 )  {
        m_bErrorGpibCom = false;
        std::string errmsg = "Current prober Version " +m_ProberVersion + " doesn't support '?aTC' command.\nRequired minimum version is " + m_aTCMinVersion + ".\nPlease use the tel_P8 equipment driver instead of the tel_P8_v2 equipment driver.\n";
        ctrl().sendCuriMessage("Error", errmsg);
        return false;
    }

    m_TEST_CONDITIONS           = "command failed";
    m_TESTING_MODE              = "?";        // comes with m_TEST_CONDITIONS
    m_RE_TESTING_CONDITIONS     = "?";        // comes with m_TEST_CONDITIONS
    m_DESIGNATED_BIN_DATA       = "?";        // comes with m_TEST_CONDITIONS
    
    if ( !ctrl().curiQuery("?aTC", m_TEST_CONDITIONS ) ){ // Probing test condition parameters

        cerr << "GetTestCondition__aTC:Probing Test Condition Request Command \"?aTC\", Check GPIB Cable\n";

        m_bErrorGpibCom = true;
        return false;
    }
    
    // Format of the data received
    //         XYZ
    //         X...Testing Mode 1 Character: 1,2 or 3 allowed. (1=T1,2=T2,3=T3)
    //         Y...Re-Testing Conditions 1 Charachter: 1,2,3 or 4 allwowed (1=All Die, 2=PASS Die, 3=FAIL Die, 4=Designated BIN)
    //         Z...Designated BIN Data up to 64 Charachetr but typicaly only 1 charachter. e.g. 'V'
    // important, only if the 2nd character is 4 (Designated BIN) then a 3rd or more character can be ssen        
    // For Example 11   only 2 charachters
    //             12   only 2 charachters
    //             14V  more than 2 charachters
    //
    if (m_TEST_CONDITIONS.size()<2) {

    	cerr << "Length of 'Test Condition' Message is smaller than 2.\n";

        ctrl().setS("TEST_CONDITIONS", "ERROR");
        return false;
    }
    m_TESTING_MODE.at(0)          = m_TEST_CONDITIONS.at(0);
    m_RE_TESTING_CONDITIONS.at(0) = m_TEST_CONDITIONS.at(1);
    if (m_TEST_CONDITIONS.size() == 2)
        m_DESIGNATED_BIN_DATA = "Condition not set";
    else
        m_DESIGNATED_BIN_DATA = m_TEST_CONDITIONS.substr(2);
    ctrl().setS( "TEST_CONDITIONS"      , m_TEST_CONDITIONS);
    ctrl().setS( "TESTING_MODE"         , m_TESTING_MODE );
    ctrl().setS( "RE_TESTING_CONDITIONS", m_RE_TESTING_CONDITIONS );
    ctrl().setS( "DESIGNATED_BIN_DATA"  , m_DESIGNATED_BIN_DATA );
    return true;
} // GetTestCondition__aTC


/******************************************************************************/
bool theHandler::GetOvertravel__aAD003(void) {
    m_OVERTRAVEL = "command failed";
    if (!ctrl().curiQuery("?aAD003", m_OVERTRAVEL)) {
        cerr << "GPIB-Error: OVERTRAVEL Request \"?aAD003\" " << m_OVERTRAVEL << "\n";
        return false;
    }
    ctrl().setS("OVERTRAVEL", m_OVERTRAVEL);

    return true;
}

/******************************************************************************/
bool theHandler::GetRobotID(void) {
    m_PROBER_INFO = "command failed";
    if (!ctrl().curiQuery(m_RobotIDCommand, m_PROBER_INFO)) { // should be "?V"(old) or "?V2" (new))
        return false;
    }

    int info_size = m_PROBER_INFO.size();
    ctrl().setS("PROBER_INFO", m_PROBER_INFO);

    m_PROBER_INFO_MachineNo = m_PROBER_INFO.substr(0, 20);
    removeChar(m_PROBER_INFO_MachineNo, ' ');
    ctrl().setS("PROBER_INFO_MachineNo", m_PROBER_INFO_MachineNo);

    if (info_size >= 21) {
	m_PROBER_INFO_SoftwareVer = m_PROBER_INFO.substr(21, 20);
	removeChar(m_PROBER_INFO_SoftwareVer, ' ');
	ctrl().setS("PROBER_INFO_SoftwareVer", m_PROBER_INFO_SoftwareVer);
    }
    if (info_size >= 42) {
	m_PROBER_INFO_ProberType = m_PROBER_INFO.substr(42, 20);
	removeChar(m_PROBER_INFO_ProberType, ' ');
	ctrl().setS("PROBER_INFO_ProberType", m_PROBER_INFO_ProberType);
    }

    ctrl().setS("RobotID", m_PROBER_INFO_MachineNo);
    return true;
} //GetRobotID


//******************************************************************************
//  <EIM>::GetGetProberTemperature_f1
//
//  Description:
//      Reads the Current and the Setting Temperature of the Prober.
//      Stores the Current Temp. to the operator 'User_var1' 
//      Stores the Setting Temp. to the operator 'User_var2' 
//      Returns 0 if ok.
//******************************************************************************
bool theHandler::GetProberTemperature_f1(void) {

    m_Temperature = "command failed";
    if (!ctrl().curiQuery("f1", m_Temperature)) { // Probing Temperatur Request
        return false;
    }

    m_high_precision_chuck_detected = false;
    if (m_Temperature.size() == 6) {
        m_high_precision_chuck_detected = true;
    }

    ctrl().setS("Equipment Temperature", m_Temperature);
    return true;

} // GetProberTemperature_f1


/******************************************************************************/
bool theHandler::GetProberSettingTemperature_f2(void) {

    m_SettingTemperature = "command failed";
    if (!ctrl().curiQuery("f2", m_SettingTemperature)) { // Setting Temperatur Request
        return false;
    }
    ctrl().setS("SettingTemperature", m_SettingTemperature);

    return true;
} // GetProberSettingTemperature_f2


/******************************************************************************/
bool theHandler::GetPotValue_POT(void) {
    if(m_high_precision_chuck_detected == false)
        return true;

    m_POWER_ON_TIME = "command failed";
    ctrl().curiQuery("POT", m_POWER_ON_TIME);
    if (m_POWER_ON_TIME.length() > 0) {
        ctrl().setS("POWER_ON_TIME", m_POWER_ON_TIME.c_str());
    } else {
        ctrl().setS("POWER_ON_TIME", "?");
        m_bErrorGpibCom = true;
        return false;
    }
    return true;
} // GetPotValue


/******************************************************************************/
bool theHandler::GetPVT_HT_LT_Value(void) {
    if(m_high_precision_chuck_detected == false)
        return true;
    m_PVT_HT_LT = "command failed";
    ctrl().curiQuery(m_PVT_Cmd, m_PVT_HT_LT);
    if (m_PVT_HT_LT.length() > 0) {
        ctrl().setS("PVT_HT_LT", m_PVT_HT_LT.c_str());
    } else {
        ctrl().setS("PVT_HT_LT", "?");
        m_bErrorGpibCom = true;
        return false;
    }
    return true;
    
} // GetPVT_HT_LT_Value


/******************************************************************************/
bool theHandler::ReadCuriXMLTokens(void) {
    if (m_debug) cout << "ssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssss  theHandler::ReadCuriXMLTokens\n";

    string token_value("");
    bool token_B_value;
    
    TestCuriXML_S_Token("MAP_ORIGIN", token_value = "?");
    TestCuriXML_S_Token("BIN_TYPE", token_value = "?");
    TestCuriXML_S_Token("Binning Mode", token_value = "?");

    TestCuriXML_B_Token("Alpha Numeric Map ID", token_B_value = true);
    TestCuriXML_B_Token("Use g", token_B_value = false);
    
    TestCuriXML_S_Token("RobotIDCommand", m_RobotIDCommand);
    TestCuriXML_S_Token("RobotID", token_value = "?");
    TestCuriXML_S_Token("Machine Number", token_value = "?");    if (m_debug) cout << "3 " << m_xmlTokenNotReadable << "\n";
    TestCuriXML_S_Token("SettingTemperature", token_value = "?");
    TestCuriXML_S_Token("TEST_CONDITIONS", token_value = "?");
    TestCuriXML_S_Token("TESTING_MODE", token_value = "?");
    TestCuriXML_S_Token("RE_TESTING_CONDITIONS", token_value = "?");
    TestCuriXML_S_Token("DESIGNATED_BIN_DATA", token_value = "?");
    TestCuriXML_B_Token("SortTempPerDie", m_SortTempPerDie);
    TestCuriXML_S_Token("LOT_PARAMETER", token_value = "?");
    TestCuriXML_S_Token("LotName", token_value = "?");
    TestCuriXML_S_Token("WaferDie_Orientation", token_value = "?");
    TestCuriXML_S_Token("WaferID", token_value = "?");
    TestCuriXML_S_Token("WAFER_PARAMETERS", token_value = "?");
    TestCuriXML_S_Token("SetupName", token_value = "?");
    TestCuriXML_S_Token("FlatOrientation", token_value = "?");
    TestCuriXML_S_Token("MULTI_CHANNEL_PARAMETERS", token_value = "?");
    TestCuriXML_S_Token("PROBER_INFO", token_value = "?");
    TestCuriXML_S_Token("PROBER_INFO_MachineNo", token_value = "?");
    TestCuriXML_S_Token("PROBER_INFO_SoftwareVer", token_value = "?");
    TestCuriXML_S_Token("PROBER_INFO_ProberType", token_value = "?");
    TestCuriXML_S_Token("OVERTRAVEL", token_value = "?");
    TestCuriXML_S_Token("POWER_ON_TIME", token_value = "?");
    TestCuriXML_S_Token("PVT_HT_LT", token_value = "?");

    TestCuriXML_L_Token("PVT_TIME_PERIODE", m_PVT_TIME_PERIODE);

    if (m_PVT_TIME_PERIODE < 1 || m_PVT_TIME_PERIODE > 96) {
        m_xmlTokenNotReadable = true;
        m_curi_xml_error_string += "theHandler::ReadCuriXMLTokens : Error in curi_config.xml, Token \"PVT_TIME_PERIODE\" value must >=1 and <= 96\n";
    } else {
        stringstream ss_PVTCode("");
        ss_PVTCode << "PVT" << setfill('0') << setw(2) << m_PVT_TIME_PERIODE;
        m_PVT_Cmd = ss_PVTCode.str();
    }

    return true;
} // ReadCuriXMLTokens


/******************************************************************************/
bool theHandler::TestCuriXML_S_Token(string token_name, string& token_value) {
    if (!ctrl().getS(token_name, token_value)) {
        m_xmlTokenNotReadable = true;
        m_curi_xml_error_string += "theHandler::ReadCuriXMLTokens : Error in curi_config.xml, Token \"" + token_name + "\" not found\n";
        if (m_debug) cout << "TestCuriXML_S_Token " << token_name << "not found\n";
        return false;
    }
    return true;
} // TestCuriXML_S_Tokens


/******************************************************************************/
bool theHandler::TestCuriXML_B_Token(string token_name, bool& token_value) {
    if (!ctrl().getB(token_name, token_value)) {
        m_xmlTokenNotReadable = true;
        m_curi_xml_error_string += "theHandler::ReadCuriXMLTokens : Error in curi_config.xml, Token \"" + token_name + "\" not found\n";
        if (m_debug) cout << "TestCuriXML_S_Token " << token_name << "not found\n";
        return false;
    }
    return true;
} // TestCuriXML_B_Tokens


/******************************************************************************/
bool theHandler::TestCuriXML_L_Token(string token_name, CURI_LONG& token_value) {
    if (!ctrl().getL(token_name, token_value)) {
        m_xmlTokenNotReadable = true;
        m_curi_xml_error_string += "theHandler::ReadCuriXMLTokens : Error in curi_config.xml, Token \"" + token_name + "\" not found\n";
        if (m_debug) cout << "TestCuriXML_S_Token " << token_name << "not found\n";
        return false;
    }
    return true;
} // TestCuriXML_B_Tokens


/*****************************************************************************
 * *** removeNonPrintChar: ***
 *
 * DESCRIPTION:
 *  Remove all non 0-1 and a-Z characters but keeps '-' and '_' in a C++ String.
 *****************************************************************************/
void theHandler::removeNonPrintChar(string& str) {
    string new_str("");
    for (unsigned int i = 0; i < str.length(); i++) {
        if (isalnum(str[i]) || (str[i] == '-') || (str[i] == '_'))
            new_str.append(str, i, 1);
    }
    str = new_str;
}


/*****************************************************************************
 * *** removeChar: ***
 *
 * DESCRIPTION:
 *	Remove a character in a string.
 *****************************************************************************/
void theHandler::removeChar(string & str, char garbage) {

    string new_str("");
    for (unsigned int i = 0; i < str.length(); i++) {
        if (str[i] != garbage)
            new_str += str[i];
    }
    str = new_str;
}

/******************************************************************************/
int theHandler::string_to_int(const string &s) {
    stringstream i(s);
    int value;
    i >> value;
    return value;
}


/******************************************************************************/
double theHandler::string_to_double(const string &s) {
    istringstream i(s);
    double value;
    if (!(i >> value))
        return 0;
    return value;
}

/******************************************************************************\
 *
 *    FUNCTION:	ParseScribeData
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
bool theHandler::ParseScribeData() {
    Tokens tokens;
    m_waferID = "";
    m_lotID = "";
    m_mapNumber = 0;
    m_lotNumber = 0;
#if defined(_unison_) && defined(__x86_64__)
    if (m_scribeTemplate.empty() && m_scribeAutoScan.empty()) {
#else
    if (m_scribeTemplate.empty()) {
#endif
	tokens.push_back("no scribe template");
	m_logger->log(tokens);
	return false;
    }

    ctrl().setS("Wafer Scribe", m_RawWaferID_n);

    std::string l_scribe(m_RawWaferID_n);
#if defined(_unison_) && defined(__x86_64__)
    std::vector<std::string> listElements;
    std::string l_lotID, l_wafID, l_checkSum;
    if (  ctrl().getList("Scribe Auto Scan","to", listElements) && !m_scribeAutoScan.empty() ) {
        if ( ctrl().parseScribeAutoScan(listElements, l_scribe, l_lotID, l_wafID, l_checkSum) ) {
            m_lotID = l_lotID;
            m_waferID = l_wafID;
            sscanf(l_wafID.c_str(), "%d", &m_mapNumber);
            sscanf(l_lotID.c_str(), "%d", &m_lotNumber);
            ctrl().setS("Scribe Checksum", l_checkSum);
            if ( m_debug )
                std::cout << "ParseScribeData, tel_P8_v2 Driver, Scribe: " << l_scribe << ", m_lotID: " << m_lotID << ", m_waferID: " << m_waferID << ", waferID Size: " << m_waferID.size() << ", m_mapNumer: " << m_mapNumber << ", CheckSum: " << l_checkSum << std::endl;
        }
        else {
            std::string errStr("Scribe Auto Scan - unable to find valid format.\n");
            ctrl().sendCuriMessage("ERROR", errStr);
            return false;
        }
    }
    else if ( ( l_scribe.size() > 0 ) && !m_scribeTemplate.empty() ) { 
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
                        break; // ignore character
                };
            } else {
                break; // done parsing so get out of for loop
            }
        }
        m_lotID = l_lotID;
        m_waferID = l_wafID;
        sscanf(l_wafID.c_str(), "%d", &m_mapNumber); // if the wafer id is numeric only then put it in the wafer number as well.
        sscanf(l_lotID.c_str(), "%d", &m_lotNumber); // if the lot id is numeric only then put it in the lot number as well.
        ctrl().setS("Scribe Checksum", l_checksum);
    }
    tokens.push_back("OUT:" + m_waferID + ":" + m_lotID);
    m_logger->log(tokens);
    return true;
}


/******************************************************************************/
bool theHandler::ParseLotAndWaferID()
{
    Tokens tokens;
    // Put the response to the "n" command into m_lotID and m_waferID
    // Put Cassette Slot number into m_mapNumber
    // If "Use g" is set then put response to "g" command in m_lotID.

    m_waferID = m_RawWaferID_n;
    ctrl().setS("Wafer Scribe", m_RawWaferID_n);
    // ctrl().setS("WaferID", m_WaferID); // Not used.  Use Wafer Scribe it has same data.

    if (m_useg) {
	m_lotID = m_LotName_g;
    }
    else {
	m_lotID = m_RawWaferID_n;
    }
    
    char slotNoStr[8];
    strncpy(slotNoStr, m_CassetteStatus.substr(0,2).c_str(), 2); // first 2 characters is slot number
    int slotNo = atoi(slotNoStr);

    m_mapNumber = slotNo;
    sscanf(m_lotID.c_str(), "%d", &m_lotNumber); // if the lot id is numeric only then put it in the lot number as well.
    std::stringstream ss;
    ss << m_mapNumber;
    tokens.push_back("OUT:" + m_lotID + ":" + ss.str());
    m_logger->log(tokens);
    tokens.push_back("OUT:TRUE");
    m_logger->log(tokens);
    return true;
}


/******************************************************************************/
bool theHandler::MachineNumberRequest_F(void) {
    Tokens tokens;
    m_Machine_Number = "";
    ctrl().curiQuery("F", m_Machine_Number);
    if (m_Machine_Number.size() == 0) {
        m_bErrorGpibCom = true;
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;
    }
    ctrl().setS("Machine Number", m_Machine_Number);
    tokens.push_back("OUT:TRUE");
    m_logger->log(tokens);
    return true;
} // MachineNumberRequest


/******************************************************************************/
bool theHandler::test_Commands_Version(void) {
    Tokens tokens;
    char res[512];
    char *p;
    p = res;

    std::string strBuf("TRUE");
    
    char mName[32], rev[32], mType[32];
    std::string model("");


    memset(mName, 0, 32);
    memset(rev,   0, 32);
    memset(mType, 0, 32);

    m_revF  = 0.0;
    
    if (ph_get_kpi_string("Commands Version", strBuf)) {
        strcpy(mName, res);
        strcpy(mType, "FixedVersion");
        strcpy(rev, strBuf.c_str());
    } else {
        if (phQuery("?V", res, sizeof (res)) < 0) {
            tokens.push_back("OUT:FALSE");
            m_logger->log(tokens);
            return false;
        }

        if (!GetRobotID()) {
	    tokens.push_back("OUT:FALSE");
	    m_logger->log(tokens);
            return false;
        }
        
        //            m_RobotID = res;
        //            ctrl().setS("RobotID", m_RobotID.c_str());

        p = strchr(res, ',');
        if (p) {
            *p = '\0';
            p++;
            strcpy(mName, res);

            char *p2 = p;
            p = strchr(p2, ',');

            if (p) {
                *p = 0;
                p++;
                strcpy(rev, p2);

                char *p2 = p;
                p = strchr(p2, ',');

                if (p) {
                    *p = 0;
                    p++;
                    strcpy(mType, p2);
                }
            }
        }

        int sl = strlen(mName);

        if ((sl > 0) && (sl < 32)) {
            p = mName;
            p += sl;
            p--;
            while (sl && ((*p == ' ') || (*p == '\t'))) {
                *p = '\0';
                p--;
                sl--;
            }
        }
    }

    p = rev;
    p += 7;
    char *p2 = strchr(p, '-');
    if (p2) *p2 = '\0';

    sscanf(p, "%f", &m_revF);

    model = mName;
    model += " (";
    model += mType;
    model += ") ";
    model += rev;
    //sprintf(model, "%s (%s) %s", mName, mType, rev);

    if(m_debug) cout << "theHandler::test_Commands_Version : model = |" << model << "|, mName = |" << mName << "|, mType = |" << mType << "|, rev = |" << rev << "|, m_revF = |" << m_revF << "|\n";

    ph_set_model(model.c_str());
    kph_dlog_key_value("LONG_MODEL_NAME", model.c_str());

    int xr, yr;
    //
    // Get the reference die co-ords
    //
    if (phQuery("a", res, sizeof (res)) < 0) {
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

    // Get the chuck temperature.

    int ctemp = 25;

    if (!GetProberTemperature_f1()) {
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;
    }

    strcpy(res, m_Temperature.c_str());

    p = res;

    if (res[3] == '.') {
        res[3] = '\0';
        ctemp = atoi(res);
    } else {
        res[5] = '\0';
        p++;
        ctemp = atoi(p);
        if (res[0] == '-') ctemp *= -1;
    }

    ph_set_chuckTemp(ctemp);

tokens.push_back("OUT:TRUE");
m_logger->log(tokens);
return true;    
} // test_Commands_Version


/******************************************************************************/
bool theHandler::GetWaferID_n(void) {
    Tokens tokens;
    if (m_debug) cout <<  "ssssssssssssssssssssssssssssssssssssssssssssssss       GetWaferID_n\n";

    std::string reply("");
     if ( !ctrl().curiQuery("n", reply ) ){ // Request Wafer ID
        m_bErrorGpibCom = true;
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;
    }

     if(reply.empty() || reply.at(0) == ' '){
      m_RawWaferID_n = "WaferID_not_set";
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;
    }

    m_RawWaferID_n =reply;

    if (m_debug) cout <<  "eeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeee       GetWaferID_n\n";
    tokens.push_back("OUT:TRUE");
    m_logger->log(tokens);
    return true;
} // GetWaferID_n


/******************************************************************************/
bool theHandler::LotParameterRequest_g(void){
    Tokens tokens;
    if (m_debug) cout <<  "ssssssssssssssssssssssssssssssssssssssssssssssss       LotParameterRequest_g\n";

    std::string reply("");
    if ( !ctrl().curiQuery("g", reply ) ) { // Request Wafer ID
        m_bErrorGpibCom = true;
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;
    }

    m_LOT_PARAMETER.assign(reply);
    removeChar(m_LOT_PARAMETER, ' ');
    m_LotName_g = reply.substr(3);

    ctrl().setS("LOT_PARAMETER" , m_LOT_PARAMETER);
    ctrl().setS("LotName"       , m_LotName_g);
    
    if (m_debug) cout <<  "eeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeee       LotParameterRequest_g\n";
    tokens.push_back("OUT:TRUE");
    m_logger->log(tokens);
    return true;
} // LotParameterRequest_g


/******************************************************************************/
bool theHandler::CassetteStatusRequest_S(void){
    Tokens tokens;
    if (m_debug) cout <<  "ssssssssssssssssssssssssssssssssssssssssssssssss       CassetteStatusRequest_S\n";

     if ( !ctrl().curiQuery("S", m_CassetteStatus ) ){ // Request Wafer ID
        m_bErrorGpibCom = true;
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;
    }
    if (m_debug) cout <<  "eeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeee       CassetteStatusRequest_S\n";
    tokens.push_back("OUT:TRUE");
    m_logger->log(tokens);
    return true;
} // CassetteStatusRequest_S


/******************************************************************************/
bool theHandler::WaferNumberRequest_w(void){
    Tokens tokens;
    if (m_debug) cout <<  "ssssssssssssssssssssssssssssssssssssssssssssssss       WaferNumberRequest_w\n";
    
     if ( !ctrl().curiQuery("w", m_WaferNumber_w ) ){ // Request Wafer ID
        m_bErrorGpibCom = true;
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;
    }

    if (m_debug) cout <<  "eeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeee       WaferNumberRequest_w\n";
    tokens.push_back("OUT:TRUE");
    m_logger->log(tokens);
    return true;
} // WaferNumberRequest_w


/******************************************************************************/
bool theHandler::WaferDie_Orientation__aAD005(void){
    Tokens tokens;
    if (m_debug) cout <<  "ssssssssssssssssssssssssssssssssssssssssssssssss       WaferDie_Orientation__aAD005\n";

    m_WaferDie_Orientation = "";
    
    ctrl().curiQuery("?aAD005", m_WaferDie_Orientation);
    if (m_WaferDie_Orientation.size() == 0) {
        m_bErrorGpibCom = true;
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;
    }
    ctrl().setS("WaferDie_Orientation", m_WaferDie_Orientation);

    if (m_debug) cout <<  "eeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeee       WaferDie_Orientation__aAD005\n";
    tokens.push_back("OUT:TRUE");
    m_logger->log(tokens);
    return true;
} // WaferDie_Orientation__aAD005


/******************************************************************************/
void theHandler::HandleStartOfWafer(void){
    if (m_debug) cout <<  "ssssssssssssssssssssssssssssssssssssssssssssssss       HandleStartOfWafer\n";
    if (m_wafer_started == true)
    {   // already processed start of wafer; some prober configs cause multiple STBs
	// when the wafer ID is set and before the first part is tested wafer_started will be true; 
	// after the wafer starts and until the next wafer it is false
        if (m_debug) cout <<  "eeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeee       HandleStartOfWafer, m_wafer_started =get= true\n";
        return;
    }
    m_wafer_started = true;
    
    GetProberTemperature_f1();

    if (m_first_wafer) {    
        GPIB_BasicComands_FirstWaferDie();
        m_first_wafer = false;
    }
    
    CassetteStatusRequest_S();  //talk("S"); // this was used as wafer ID in prior versions of the EIM (SPR 120471)
    WaferNumberRequest_w();     //talk("w"); // sublot ID (SPR 120471)
    GetWaferID_n(); //talk("n"); // previously "S" was used, but that is cassette status (SPR 120471)
    
    m_first_wafer = false;
    
    phWrite("Z");               //talk("Z"); // Z axis up; reponse: SRQ_Z_UP_COMPLETE, SRQ_Z_LIMIT
    if (m_debug) cout <<  "eeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeee       HandleStartOfWafer\n";
}


/******************************************************************************/
void theHandler::GPIB_BasicComands_FirstWaferDie(void){
    MachineNumberRequest_F();
    test_Commands_Version();     // runs "?V", "?V2", "a", "f1"
    GetTestCondition__aTC();     // ?aTC
    LotParameterRequest_g();
    GetWaferSetup();         // "G" "G#003"
    WaferDie_Orientation__aAD005();
}


/******************************************************************************/
bool theHandler::tellProberToIndex()
{
    bool result = true;
    // m_inProbeWaitPhase =false;
    if (m_dieIndex.length()) ctrl().curiWrite(m_dieIndex);
    else {
	if (ph_sitesFailed() == true) phWrite("r");
	else phWrite("Q");
    }
    
    return result;

}


/******************************************************************************/
bool theHandler::initRSTAT()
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



/******************************************************************************/
bool theHandler::finishRSTAT()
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

