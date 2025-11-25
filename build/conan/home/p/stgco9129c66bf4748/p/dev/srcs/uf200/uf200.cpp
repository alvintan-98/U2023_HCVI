/*!
 * \addtogroup uf200Driver uf200
 * \ingroup curiEquipModules
 *
 * \section curiuf200Driver uf200 Module
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH>Communication Layer<TH>Mapping
 * <TR><TD>\ref curiNiGpibComms <TD>Yes
 * </TABLE><br>
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">uf200 Specific Settings
 * <TR><TH>Setting Token<th>Type</th><TH>Default Value<TH colspan="2">Description
 * <tr><td>Integrator Mode</td><td>bool</td><td>FALSE</td><td>Enable reduced command set required to operate with the KLA Integrator</td></tr>
 * <tr><td>Use exQ</td><td>bool</td><td>FALSE</td><td>Enable extended coordinates</td></tr>
 * <tr><td>AUTOSPLIT_LOTID</td><td>bool</td><td>FALSE</td><td>If set, the Scribe is parsed for Lot/Wafer info. The token will be deprecated and replaced by "Scribe Auto Scan" as described. </td></tr>
 * <tr><td>BIN_WITH_CATEGORY</td><td>bool</td><td>TRUE</td><td>Send Binning info along with Pass/Fail status</td></tr>
 * <tr><td>CATEGORY_DATA</td><td>string</td><td>""</td><td>Set to
 *     "BINARY_MODE_0", "BINARY_MODE_1", "16_BIT", or "32_BIT".</td></tr>
 * <tr><td>MapNumber</td><td>string</td><td></td><td>Determines how the Map Number is set:
 *                                                   - "slot" - which slot in the tray
 *                                                   - "scan" - read the Map Number from the OCR</td></tr>
 * <tr><td>POS_XY_FROM_PROBER</td><td>bool</td><td>FALSE</td><td>If true, positive x and positive y direction comes from prober else positive x and positive y direction comes from ORIGIN. </td></tr>
 * <tr><td>ORIGIN</td><td>string</td><td>"ORIGIN_TOP_LEFT"</td><td>Set to  
 *      "ORIGIN_TOP_LEFT" (default), "ORIGIN_TOP_RIGHT", "ORIGIN_BOTTOM_LEFT", or
 *         "ORIGIN_BOTTOM_RIGHT".    </td></tr>
 * <tr><td>Step To Next Wafer</td><td>string</td><td>"L"</td><td>Command
 *       used to step to the next wafer.</td></tr>
 * <tr><td>Target Temperature</td><td>string</td><td></td><td>[double lower [double upper]]<br>
 *        The range of temperatures that the current per die temperature reading must be within for testing to continue.
 *         If only one value is given, then the current temperature must exactly match the "Target Temperature"
 *           </td></tr>
 * <tr><td>Verify Set To Only Temperature</td><td>bool</td><td>FALSE</td><td>Set true to make it so the UF200 does not loop waiting for the temperature to reach the target temperature.</td></tr>
 * <tr><td>Prober Sets Origin Translation</td><td>bool</td><td>FALSE</td><td>If set, the "orFlatAngle" reported by the prober in the "ku" query will set the origin</td></tr>
 * <tr><td>OCRWfrID</td><td>bool</td><td>FALSE</td><td>Use OCR for Wafer ID</td></tr>
 * <tr><td>Zup_on_RESTART</td><td>bool</td><td>TRUE</td><td>By default, a Z-up command is issued whenever the prober is resumed from a stop. The prober may issue an error if the chuck is already up. Setting this control false prevents the Z-up from being issued.</td></tr>
 * <tr><td>Use V For Lot ID</td><td>bool</td><td>FALSE</td><td>If TRUE, the LotId will come from sending the prober the "V" command. Else the LotID will come from sending the prober the "b" command.</td></tr>
 * <tr><td>Force No Wafer ID</td><td>bool</td><td>FALSE</td><td>If TRUE, the driver will continue when no result is returned from sending the prober the "b" command. Else the driver will halt when no result is returned from sending the prober the "b" command.</td></tr>
 * <tr><td>Wafer Scribe</td><td>string</td><td></td><td>String to hold the scribe data.</td></tr>
 * <tr><td>Scribe Template</td><td>string</td><td></td><td>String to determine how the scribe data will be parsed. Valid characters are '*' (ignore), 'W' (part of wafer ID), 'L' (part of lot ID), 
 *         'C' (part of the checksum).<br>
 *         The length of the template is how much of the scribe will be parsed.  The remainder of the scribe is ignored.<br>
 *         The use of this token will override "AUTOSPLIT_LOTID" and "MapNumber" tokens.</td></tr>
 * <tr><td>ProberStartBeforeTester</td><td>bool</td><td>FALSE</td><td>If TRUE,the driver will allow the prober to be started first and will not clear the gpib bus at the beginning of AutoTest.</td></tr>
 * <tr><td>Scribe Checksum</td><td>string</td><td></td><td>String to hold the part of the scribe data designated with the 'C' character in the Scribe Template.</td></tr>
 * <tr><td>Scribe Auto Scan</td><td>Group-generic-string</td><td></td><td> To support the multiple wafer OCR formats, a token named 'Scribe Auto Scan' allows the user to provide multiple patterns, each with a matching template. It is a table N rows long, like:<br>
 * Pattern Template<br>
 *  [0-9A-Z]{7}\-[0-9]{2}[A-H]{1}[0-9]{1} LLLLLLL*WWCC  <br>
 *  [0-9]{4}\-[0-9]{2}\-[A-H]{1}[0-9]{1} LLLL*WW*CC  <br>
 * Driver parses a pattern and returns lot ID(L), wafer ID(W) or number, and Checksum(C) information.
 * If user get another format from wafer OCR, add the format into the curi_conf.xml file as example. <br>
 * case 1 : C301832-02D2,  case 2 : 3664-12-B4 <br>
 *\code
    <Settings>
        <Settings Group="Scribe Auto Scan">
           <generic from="1" to="[0-9A-Z]{7}\-[0-9]{2}[A-H]{1}[0-9]{1} LLLLLLL*WWCC"/>
           <generic from="2" to="[0-9]{4}\-[0-9]{2}\-[A-H]{1}[0-9]{1} LLLL*WW*CC"/>
        </Settings>
    </Settings>\endcode
 * The use of this token will deprecate "AUTOSPLIT_LOTID" token in a future CURI release.</td></tr>
 * <tr><td>NoCoordsHalt</td><td>bool</td><td>FALSE</td><td>If TRUE,the driver will halt testing when there are no coords received.</td></tr>
 * <tr><td>SuppressEOWonSOW</td><td>bool</td><td>FALSE</td><td>If FALSE,the driver will try to recover from a prober hang that leads to a wafer load done event being sent while the driver is still waiting for an end of wafer. Set this to TRUE if you do not want to attempt to recover from the prober hang (the old behavior).</td></tr>
 * <tr><td>Zup_onFirstDie</td><td>bool</td><td>TRUE</td><td>If FALSE,the driver will not send a "Z" if it receives a "Zup Done SRQ (0x43) from the prober.. Set this to TRUE if you do want the driver to send "Z" after receiving Zup Done SRQ (the old behavior).</td></tr>
 * <tr><td>IgnoreZupDuringTest</td><td>bool</td><td>FALSE</td><td>If TRUE, the driver will ignore Zup Done STB 67 (0x43) during device test unitl the tester receives Test Complete STB 100 (0x64) 
 *         or Marking Complete STB 69 (0x45).  If FALSE then the driver will respond to all Zup Done SRQs (the old behavior).  
 *         If this setting is TRUE then the prober MUST be configured to send STB 100 or STB 69 after it receives the Marking command "M".</td></tr>
 * <tr><td>Use b for Wafer ID</td><td>bool</td><td>TRUE</td><td>If FALSE, the driver will not send a "b" to query the WaferId from the prober. If this setting is not used or set to TRUE the driver will send "b" to query the WaferId from the prober (the old behaviour).</td></tr>
 * <tr><td>Index Prober On Zero Sites</td><td>bool</td><td></td><td>Set to true to issue the J command when the O command returns zero sites to test.</td></tr>
 * </TABLE>
 *
 * \note This driver defaults the global settings 
 * - BIN_TYPE to "SOFT"
 * - AutoStart to "FALSE"
 *
 * \sa \ref curiAllEquipSettings
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">Settings Retrieved from Robot
 * <TR><TH>Setting Token<th>Type</th><TH>Description
 * <tr><td>Reference X</td><td>long</td><td>First site coordinates X</td></tr>
 * <tr><td>Reference Y</td><td>long</td><td>First site coordinates Y</td></tr>
 * <tr><td>Equipment Temperature</td><td>string</td><td>Chuck temperature</td></tr>
 * <tr><td>Set To Temperature</td><td>string</td><td>Used to read the current UF200 temperature setting programmed value.</td></tr>
 * <tr><td>Equipment Model</td><td>string</td><td>Equipment Model</td></tr>
 * <tr><td>LOC_CODE</td><td>string</td><td></td></tr>
 * <tr><td>Cassette Number</td><td>string</td><td></td></tr>
 * <tr><td>Cassette Slot</td><td>string</td><td></td></tr>
 * <tr><td>Wafer Scribe</td><td>string</td><td></td></tr>
 * </TABLE>
 *
 * \par Example Configuration File Entry
 *
 * \code
    <Equipment EquipmentName="TSK UF Series"  Library="uf200" MappingEquipment="TRUE"  XML_SETTINGS="__CURI_INSTALLER_REPLACE_PATH__/config/uf_series_maps.xml">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="5"/>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin> 7</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <boolSetting token="AutoStart" value="FALSE"/>
            <boolSetting token="OCRWfrID" value="TRUE"/>
            <stringSetting token="BIN_TYPE" value="Hard"/>
            <boolSetting token="BIN_WITH_CATEGORY" value="TRUE"/>
            <stringSetting token="CATEGORY_DATA" value="BINARY_MODE_0"/>
            <stringSetting token="ORIGIN" value="ORIGIN_TOP_LEFT"/>
            <boolSetting token="SuppressEOWonSOW" value ="FALSE"/>
            <boolSetting token="Index Prober On Zero Sites" value="FALSE" />
        </Settings>
    </Equipment>

    <Equipment EquipmentName="UF 2000 exQ"  Library="uf200" MappingEquipment="TRUE"  XML_SETTINGS="__CURI_INSTALLER_REPLACE_PATH__/config/uf_series_maps.xml">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="5"/>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin> 7</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <boolSetting token="AutoStart" value="FALSE"/>
            <boolSetting token="OCRWfrID" value="TRUE"/>
            <stringSetting token="BIN_TYPE" value="Hard"/>
            <boolSetting token="BIN_WITH_CATEGORY" value="TRUE"/>
            <stringSetting token="CATEGORY_DATA" value="BINARY_MODE_0"/>
            <stringSetting token="ORIGIN" value="ORIGIN_TOP_LEFT"/>
            <boolSetting token="Use exQ" value="TRUE"/>
            <boolSetting token="Index Prober On Zero Sites" value="FALSE" />
        </Settings>
    </Equipment>

    <Equipment EquipmentName="KLA Integrator"  Library="uf200" MappingEquipment="TRUE"  XML_SETTINGS="__CURI_INSTALLER_REPLACE_PATH__/config/uf_series_maps.xml">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="5"/>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin> 7</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <boolSetting token="AutoStart" value="FALSE"/>
            <boolSetting token="OCRWfrID" value="TRUE"/>
            <stringSetting token="BIN_TYPE" value="Hard"/>
            <boolSetting token="BIN_WITH_CATEGORY" value="TRUE"/>
            <boolSetting token="Integrator Mode" value="TRUE"/>
            <stringSetting token="CATEGORY_DATA" value="BINARY_MODE_0"/>
            <stringSetting token="ORIGIN" value="ORIGIN_TOP_LEFT"/>
            <boolSetting token="Index Prober On Zero Sites" value="FALSE" />
        </Settings>
    </Equipment>

    <Equipment EquipmentName="TSK UF200 GPIB"  Library="uf200" MappingEquipment="TRUE"  XML_SETTINGS="/opt/ateTools/curi/unison/config/uf_series_maps.xml">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="1"/>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin> 7</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <boolSetting token="Equipment Sets Lot ID" value="TRUE"/>
            <boolSetting token="Equipment Sets Map ID" value="TRUE"/>
            <boolSetting token="Equipment Sets SubLot ID" value="TRUE"/>
            <boolSetting token="Index Prober On Zero Sites" value="FALSE" />
        </Settings>
    </Equipment>

    <Equipment EquipmentName="TSKAPM90A GPIB"  Library="uf200" MappingEquipment="TRUE"  XML_SETTINGS="/opt/ateTools/curi/unison/config/uf_series_maps.xml">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="1"/>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin> 7</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <boolSetting token="Equipment Sets Lot ID" value="TRUE"/>
            <boolSetting token="Equipment Sets Map ID" value="TRUE"/>
            <boolSetting token="Equipment Sets SubLot ID" value="TRUE"/>
            <boolSetting token="Index Prober On Zero Sites" value="FALSE" />
        </Settings>
    </Equipment>
 * \endcode
 *
 * \note If the user creates a new EquipmentName in the curi_conf.xml file then the uf_series_map.xml file must be updated to add the same
 * EquipmentName in the EquipmentInfo settings.
 *
 */
//
// UF200.cpp : Defines the initialization routines for the DLL.
//
// 20120413: Removed kph support logic.
//
// 20190402: change command "b" to "W" based on token "Command W Gets Wafer ID"
//    <Equipment EquipmentName="TSK UF200 GPIB"  Library="uf200" MappingEquipment="TRUE"  XML_SETTINGS="/opt/ateTools/curi/unison/config/uf_series_maps.xml">
//       <CommunicationsList>
//            <GPIB_IF PrimaryAddress="1"/>
//        </CommunicationsList>
//        <Settings>
//            <ErrorHardBin> 7</ErrorHardBin>
//            <ErrorSoftBin> 9999</ErrorSoftBin>
//            <stringSetting token="Sites Supported" value="2"/>
//            <boolSetting token="AutoStart" value="FALSE"/>
//            <boolSetting token="OCRWfrID" value="TRUE"/>
//            <stringSetting token="BIN_TYPE" value="Hard"/>
//            <boolSetting token="BIN_WITH_CATEGORY" value="TRUE"/>
//            <stringSetting token="CATEGORY_DATA" value="BINARY_MODE_0"/>
//            <stringSetting token="ORIGIN" value="ORIGIN_TOP_LEFT"/>
//            <boolSetting token="Equipment Sets Lot ID" value="TRUE"/>
//            <boolSetting token="Equipment Sets Map ID" value="TRUE"/>
//            <boolSetting token="Equipment Sets SubLot ID" value="FALSE"/>
//            <boolSetting token="Command W Gets Wafer ID" value="TRUE"/>
//            <boolSetting token="Suppress Map Number" value="TRUE"/>
//            <boolSetting token="Use Map ID as Lot ID" value="TRUE"/>
//        </Settings>
//    </Equipment>
//

#include "curi_logging.h"

using namespace curi;

#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>
#include <curi_utils_lock.h>
#include <sstream>
#include "kuDecode.h"
#include <cmos_curi_barcode.h>

#ifdef SHOW_EXTRA_INFO
#include <iostream>
#else
#include <iostream>
#endif

#define SRQ_MASK    0x7F
#define SRQ_VALID   0x40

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


typedef enum _CAT_MODE_ {
    HEX_6_BIT,
    HEX_8_BIT,
    HEX_32_BIT,
    PARALLEL_16_BIT,
    PARALLEL_32_BIT
} categoryMode;

class theRobot : public curi::plugins::equipment {
private:
    curi::utilities::CmutexCtrl m_crit;
    int m_waferNumber;
    int m_lotNumber;
    std::string m_waferID;
    std::string m_lotID;
    bool m_waferInfoSet;
    bool m_use_W_toGetWaferID;
    bool m_autoSplitLotID;
    bool m_useSlotNum;
    bool m_isIntegrator;
    bool m_doCatWithBin;
    bool m_softBin;
    categoryMode m_catMode;
    bool m_autoStart;
    bool m_waitingOnTemperature;
    bool m_scanTemperatureVariables;
    std::vector<double> m_temperatureCheck;
    CkuDecode m_kuDataMap;
    std::string m_binTemplate;
    uint32_t m_groupSize;
    uint32_t m_bytesPerSite;
    std::string m_NextWaferCommand;
    bool m_inWafer;
    bool m_inLot;
    bool m_haveDeviceAvailable;
    bool m_makeTemplate;
    bool m_useExtendedCoOrds;
    bool m_needZup;
    bool m_Zup_on_RESTART;
    bool m_manual_restart;
    bool m_proberFirstStart;
    bool m_noCoordsHalt;
    bool m_needStartWaferWork;
    bool m_suppressEOWonSOW;
    bool m_Zup_onFirstDie;
    bool m_ignoreZupCompInTest;
    bool m_inTest;
    bool m_usebWaferID;
    bool m_mapStarted;
    SUBSTRATE_TYPE m_substratetype;
    bool m_receiveStopBeforeResume;
    Logger *m_logger;
    bool m_useMapIDAsLotID;
    bool m_showDebugInfo;
    bool m_indexProberOnZeroSites;

    void common_init(void) {
        m_autoStart = false;
        m_waferNumber = 1;
        m_lotNumber = 1;
        m_waferInfoSet = false;
        m_waferID = "TRIAL";
        m_lotID = "";
        m_autoSplitLotID = false;
        m_useSlotNum = false;
        m_isIntegrator = false;
        m_use_W_toGetWaferID  = false;
        m_doCatWithBin = true;
        m_softBin = true;
        m_catMode = HEX_6_BIT;
        m_useSlotNum = false;
        m_scanTemperatureVariables = true;
        m_waitingOnTemperature = false;
        if (m_temperatureCheck.size() > 0) try { m_temperatureCheck.clear(); } catch (...) {}
        m_binTemplate = "";
        m_NextWaferCommand = "L";
        m_inWafer = false;
        m_inLot = false;
        m_haveDeviceAvailable = false;
        m_makeTemplate = true;
        m_groupSize = 5;
        m_bytesPerSite = 1;
        m_useExtendedCoOrds = false;
        m_needZup = false;
        m_Zup_on_RESTART=true;
        m_manual_restart = false;
        m_proberFirstStart = false;
        m_noCoordsHalt = false;
        m_needStartWaferWork = false;
        m_suppressEOWonSOW = false;
        m_Zup_onFirstDie = true;
        m_ignoreZupCompInTest = false;
        m_inTest = false;
        m_usebWaferID = true;
        m_mapStarted = false;
        m_substratetype = SUBSTRATETYPE_WAFER;
        m_receiveStopBeforeResume = false;
        m_useMapIDAsLotID = false;
        m_showDebugInfo = false;
        m_indexProberOnZeroSites = false;
    }


public:
    theRobot(curi::plugins::equipment_controller& ctrl,
        const std::string& name,
        const std::string& rev) : curi::plugins::equipment(ctrl, 0, createLogger(ctrl)),
    m_logger(createLogger(ctrl)){
        common_init();

    }

    ~theRobot() {
	if ( m_logger != NULL ) 
		delete m_logger;
    }

    bool InitEquipment(void) {
	Tokens tokens;

        common_init();
        ctrl().getB("ShowDebugInfo", m_showDebugInfo);
        m_autoStart = false;
        ctrl().getB("AutoStart", m_autoStart);
        m_use_W_toGetWaferID = false;
        ctrl().getB("Command W Gets Wafer ID", m_use_W_toGetWaferID);
        m_isIntegrator = false;
        ctrl().getB("Integrator Mode", m_isIntegrator);
        m_useExtendedCoOrds = false;
        ctrl().getB("Use exQ", m_useExtendedCoOrds);

        m_Zup_on_RESTART= true;
        ctrl().getB("Zup_on_RESTART", m_Zup_on_RESTART);
        
        std::string l_value("");
        if (ctrl().getS("BIN_TYPE", l_value)) {
            if      (_STRNICMP_("hard", l_value.c_str()) == 0) m_softBin = false;
            else if (_STRNICMP_("1", l_value.c_str()) == 0) m_softBin = false;
        }

        ctrl().getB("AUTOSPLIT_LOTID", m_autoSplitLotID);
        ctrl().getB("BIN_WITH_CATEGORY", m_doCatWithBin);

        l_value = "";

        if (ctrl().getS("CATEGORY_DATA", l_value)) {
            if      (_STRNICMP_("BINARY_MODE_0", l_value.c_str()) == 0) m_catMode = HEX_6_BIT;
            else if (_STRNICMP_("BINARY_MODE_1", l_value.c_str()) == 0) m_catMode = HEX_8_BIT;
            else if (_STRNICMP_("BINARY_MODE_2", l_value.c_str()) == 0) m_catMode = HEX_32_BIT;
            else if (_STRNICMP_("16_BIT", l_value.c_str()) == 0)        m_catMode = PARALLEL_16_BIT;
            else if (_STRNICMP_("32_BIT", l_value.c_str()) == 0)        m_catMode = PARALLEL_32_BIT;
        }

        l_value = "";
        if (ctrl().getS("MapNumber", l_value)) {
            if      (_STRNICMP_("slot", l_value.c_str()) == 0) m_useSlotNum = true;
            else if (_STRNICMP_("scan", l_value.c_str()) == 0) m_useSlotNum = false;
        }


        if (ctrl().getS("Step To Next Wafer", l_value)) m_NextWaferCommand = l_value;

        m_noCoordsHalt = false;
        ctrl().getB("NoCoordsHalt", m_noCoordsHalt);
        ctrl().getB("SuppressEOWonSOW", m_suppressEOWonSOW);
        ctrl().getB("Zup_onFirstDie", m_Zup_onFirstDie);
        ctrl().getB("IgnoreZupDuringTest", m_ignoreZupCompInTest);
        ctrl().getB("Use Map ID as Lot ID", m_useMapIDAsLotID);
        ctrl().getB("Index Prober On Zero Sites", m_indexProberOnZeroSites);

	tokens.push_back("OUT:TRUE");
	m_logger->log(tokens);
        return true;
    }

    bool StartAutoTest(void);
    bool GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt);
    bool BinOut(const binInfoArray& binMap);

    bool indexTo(CURI_LONG X, CURI_LONG Y, CURI_LONG Z);
    bool connectDevice(void);
    bool disconnectDevice(void);
    bool deviceConnected(void);
    bool getFirstSiteCoOrdinates(CURI_LONG& x, CURI_LONG& y, CURI_LONG& z);
    bool getXYCoords(CURI_LONG& x, CURI_LONG& y, CURI_LONG& z);
    // Must fix these later.
    bool GetOnWaferInfo(i2iMap &activeDuts, InterfaceControlEvent & evt);
    bool loadWafer(void);
    bool unloadWafer(void);
    bool parseWaferAndLot(void);
    bool parsebCmd(bool l_haveWafNum);
    
    inline bool inWafer(void) { return m_inWafer; }
    inline bool inLot(void) { return m_inLot; }

    // Must only return true if temp control is active and a non re-entry was called first.
    bool testForTargetTemperature(bool reEntry = true) {
        Tokens tokens;
        bool tempEnabledAndReached = false;
        if (m_scanTemperatureVariables) {

            if (reEntry)  {
		tokens.push_back("OUT:FALSE");
		m_logger->log(tokens);
		return false;
	    }

            std::string l_value("");
            if (m_temperatureCheck.size() > 0) try { m_temperatureCheck.clear(); } catch (...) {}
            
            if (ctrl().getS("Target Temperature", l_value)) {
                std::istringstream l_tempList(l_value);

                while (!l_tempList.eof()) {
                    double l_currentValue = 0.0;
                    l_tempList >> l_currentValue;
                    if (!l_tempList.fail()) m_temperatureCheck.push_back(l_currentValue);
                    else {
                        l_tempList.clear();
                        std::string l_clearMe;
                        l_tempList >> l_clearMe;
                    }
                }
            }

            resetWaitOnTemperature();
            m_scanTemperatureVariables = false;
        }

        // Returns false when re-entry, and true when called the first time at Z UP DONE
        if (!m_waitingOnTemperature) return !reEntry;

        if (!reEntry) m_haveDeviceAvailable = true;

        if (m_waitingOnTemperature && m_haveDeviceAvailable) {
            std::string l_reply("");
            if (ctrl().curiQuery("f", l_reply)) {
                if (l_reply.length() > 5) {
                    double l_curTemp, l_setTo;
                    bool ok = true;
                    ok &= (1 == sscanf(l_reply.substr(1, 4).c_str(), "%lf", &l_curTemp)); l_curTemp /= 10.0;
                        if (ok) ctrl().setD("Equipment Temperature", l_curTemp);
                        else ctrl().setS("Equipment Temperature", "");
                    ok &= (1 == sscanf(l_reply.substr(5, 4).c_str(), "%lf", &l_setTo));   l_setTo   /= 10.0;
                        if (ok) ctrl().setD("Set To Temperature", l_setTo);
                        else ctrl().setS("Set To Temperature", "");
                    if (ok) {
                        bool l_b = false;
                        ctrl().getB("Verify Set To Only Temperature", l_b);
                        if (l_b) {
                            m_waitingOnTemperature = false;
                            tempEnabledAndReached = true;
                        }
                        else if (1 == m_temperatureCheck.size() && (m_temperatureCheck[0] == l_curTemp)) {
                            m_waitingOnTemperature = false;
                            tempEnabledAndReached = true;
                        }
                        else if (2 == m_temperatureCheck.size() &&
                            (l_curTemp >= m_temperatureCheck[0]) &&
                            (l_curTemp <= m_temperatureCheck[1])) {
                                m_waitingOnTemperature = false;
                                tempEnabledAndReached = true;
                        }
                    }
                }
            }
        }

        tokens.push_back("OUT:" + (tempEnabledAndReached)?"TRUE":"FALSE");
        m_logger->log(tokens);
        return tempEnabledAndReached;
    }

    inline bool resetWaitOnTemperature(void) {
        m_haveDeviceAvailable = false;
        return (m_waitingOnTemperature = (m_temperatureCheck.size() > 0));
    }

    bool onLotStart(std::string& lotID, CURI_LONG& lotNumber) {
    Tokens tokens;
    bool useVLotID = false;
    bool ok = ctrl().getB("Use V For Lot ID", useVLotID);
    if (false == ok)
        useVLotID = false;
    if (false == useVLotID) {
        if (!parseWaferAndLot()) {
	    tokens.push_back("OUT:FALSE");
	    m_logger->log(tokens);
	    return false;
	}
        lotID = m_lotID;
    }
    else {
        parseWaferAndLot();
        std::string reply("");
        ctrl().curiQuery("V", reply);
        lotID = reply.substr(1);
    }
    if (m_useMapIDAsLotID) lotID = m_waferID;
    lotNumber = m_lotNumber;
    m_inLot = true;
    m_makeTemplate = true;
    std::stringstream ss;
    ss << lotNumber;
    tokens.push_back("OUT:" + lotID + ":" + ss.str());
    m_logger->log(tokens);
    tokens.push_back("OUT:TRUE");
    m_logger->log(tokens);
    return true;
   }

    bool onSubLotStart(std::string& subLotID, CURI_LONG& subLotNumber) {
        Tokens tokens;
        if (!m_waferInfoSet && !parseWaferAndLot()) {
            tokens.push_back("OUT:FALSE");
            m_logger->log(tokens);
            return false;
        }
        if (!m_waferInfoSet) {
            tokens.push_back("OUT:FALSE");
            m_logger->log(tokens);
            return false;
        }
        subLotNumber = m_waferNumber;
        char buf[256];
        sprintf(buf, "%02d", static_cast<int32_t>(subLotNumber));
        subLotID = buf;

	tokens.push_back("OUT:" + subLotID + ":" + buf);
	m_logger->log(tokens);
	tokens.push_back("OUT:TRUE");
	m_logger->log(tokens);
        return true;
    }

    bool onMapStart(std::string& mapID, CURI_LONG& mapNumber) {
        Tokens tokens;
        if (!m_waferInfoSet && !parseWaferAndLot()) {
            tokens.push_back("OUT:FALSE");
            m_logger->log(tokens);
            return false;
        }
        if (!m_waferInfoSet) {
            tokens.push_back("OUT:FALSE");
            m_logger->log(tokens);
            return false;
        }
        mapID = m_waferID;
        mapNumber = m_waferNumber;
        if (m_useMapIDAsLotID) {
            ctrl().setS("equipLotID", mapID);
            tokens.push_back("OUT:equipLotID:"+mapID);
            m_logger->log(tokens);
        }
        std::stringstream ss;
        ss << mapNumber; 
	tokens.push_back("OUT:" + mapID + ":" + ss.str());
	m_logger->log(tokens);
        m_inWafer = true;
        m_makeTemplate = true;
        m_mapStarted = true;
        tokens.push_back("OUT:TRUE");
        m_logger->log(tokens);
        return true;
    }

    bool onMapEnd(const std::string& mapID, CURI_LONG mapNumber) {
        Tokens tokens;
        m_scanTemperatureVariables = true;
        m_inWafer = false;
        m_waferInfoSet = false;
        tokens.push_back("OUT:TRUE");
        m_logger->log(tokens);
        return true;
    }

    bool onLotEnd(const std::string& ID, CURI_LONG lotNumber) {
        Tokens tokens;
        m_scanTemperatureVariables = true;
        m_inWafer = false;
        m_inLot = false;
        m_waferInfoSet = false;
        tokens.push_back("OUT:TRUE");
        m_logger->log(tokens);
        return true;

    }


    

    bool makeBinTemplate(uint32_t nSites) {
        m_groupSize = 5;
        m_bytesPerSite = 1;
        m_binTemplate = "";
        if (m_doCatWithBin) {
            switch (m_catMode) {
                case HEX_8_BIT: // binary category data; bin > 64
                    // 8 sites: "MPS1AS1BS2AS2BS3AS3BS4AS4BPS5AS5BS6AS6BS7AS7BS8AS8B"
                    m_groupSize = 9; // P/F byte offset; 2-bytes per site
                    m_bytesPerSite = 2;
                    break;
                case HEX_32_BIT:
                    m_groupSize = 33;
                    m_bytesPerSite = 8;
                    break;
                case PARALLEL_16_BIT: // 16 bit category data
                    // 8 sites: "MPccccccccccccccccPcccccccccccccccc"
                    m_groupSize = 17; // P/F byte offset
                    m_bytesPerSite = 4; // 4 btyes per site
                    break;
                case PARALLEL_32_BIT: // 32 bit category data
                    // 8 sites: "MPccccccccccccccccccccccccccccccccPcccccccccccccccccccccccccccccccc"
                    m_groupSize = 33; // P/F byte offset
                    m_bytesPerSite = 8; // 8 bytes per site
                    break;
                case HEX_6_BIT: // 6_BIT_HEX, binary category data; bin <= 64
                default: // 8 sites: "MPS1S2S3S4PS5S6S7S8"
                    m_groupSize = 5; // P/F byte offset; 1-byte per site
                    m_bytesPerSite = 1;
                    break;
            }
        }
        else { // No category data, just pass fail flag data.
            m_groupSize = 1;
            m_bytesPerSite = 0;
        }

        int nGroups = (int)(nSites/4);
        int stripTrailing = nSites%4;
        if (stripTrailing) {
            stripTrailing = 4-stripTrailing; 
            nGroups++;
            stripTrailing *= m_bytesPerSite;
        }
        m_binTemplate.resize(((m_groupSize * nGroups) - stripTrailing), '@');
        m_makeTemplate = false;
        return (m_binTemplate.length() > 1);
    }

    const std::string& binTemplate(uint32_t& groupSize, uint32_t& bytesPerSite) {

        if (m_makeTemplate) makeBinTemplate(ctrl().sitesSupported()); // Should not happen, but to be safe.
        groupSize = m_groupSize;
        bytesPerSite = m_bytesPerSite;
        return m_binTemplate;
    }
};

// ***************************** Begin register functions ****************


CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& ctrl)
{
    theRobot *uf_series = new theRobot(ctrl, "TSK_Series", "5.0");
    return uf_series;
}

CMOS_CURI_CLEAR_EQUIPMENT curi_clear_equipment(curi::plugins::equipment* thisRobot)
{
    if (NULL == thisRobot) return false;
    delete (theRobot *) thisRobot;
    return true;
}

// ******************************* End register functions ****************

// ****************************************************************
//              Global Variables & functions used by this Interface
// ****************************************************************


#define SRQ_GPIB_INIT_DONE            0x40
#define SRQ_ABS_XY_TRAVEL_DONE        0x41
#define SRQ_COORD_TRAVEL_DONE         0x42
#define SRQ_Z_UP_DONE                 0x43
#define SRQ_Z_DOWN_DONE               0x44
#define SRQ_MARKING_DONE              0x45
#define SRQ_WAFER_LOAD_DONE           0x46
#define SRQ_WAFER_UNLOAD_DONE         0x47
#define SRQ_UNUSED1                   0x48
#define SRQ_UNUSED2                   0x49
#define SRQ_OUT_OF_PROBE_AREA         0x4A
#define SRQ_PROBE_INIT_DONE           0x4B
#define SRQ_ERROR                     0x4C
#define SRQ_INDEX_SETTING_DONE        0x4D
#define SRQ_PASS_COUNT_UP_DONE        0x4E
#define SRQ_FAIL_COUNT_UP_DONE        0x4F
#define SRQ_WAFER_COUNT               0x50
#define SRQ_MANUAL_UNLOAD             SRQ_WAFER_COUNT
#define SRQ_WAFER_END                 0x51
#define SRQ_CASSETTE_END              0x52
#define SRQ_UNUSED3                   0x53
#define SRQ_ALLIGN_REJECT_ERROR       0x54
#define SRQ_STOP_CMD_RCVD             0x55
#define SRQ_PRINT_CMD_RCVD            0x56
#define SRQ_WARNING_ERROR             0x57
#define SRQ_TEST_START                0x58
#define SRQ_NEEDLE_CLEAN_DONE         0x59
#define SRQ_PROBE_STOP                0x5A
#define SRQ_PROBE_START               0x5B
#define SRQ_Z_UP_DOWN_DONE            0x5C
#define SRQ_HOT_CHUCK_CMD_RCVD        0x5D
#define SRQ_LOT_DONE                  0x5E
#define SRQ_UNUSED4                   0x5F
#define SRQ_UNUSED5                   0x60
#define SRQ_UNUSED6                   0x61
#define SRQ_CMD_NORM_DONE             0x62
#define SRQ_CMD_ABNORM_DONE           0x63
#define SRQ_TEST_DONE_RCVD            0x64
#define SRQ_EM_RCVD                   0x65
#define SRQ_UNUSED7                   0x66
#define SRQ_MAP_DATA_DNLD_NORM        0x67
#define SRQ_MAP_DATA_DNLD_ABNORM      0x68
#define SRQ_NEEDLE_HIGHT_ADJUST       0x69
#define SRQ_UNUSED8                   0x6A
#define SRQ_BIN_UPLOAD_START          0x6B
#define SRQ_BIN_UPLOAD_END            0x6C
#define SRQ_J2_RCVD                   0x6D
#define SRQ_NEEDLE_MARK_OK            0x6E
#define SRQ_NEEDLE_MARK_NG            0x6F
#define SRQ_UNUSED9                   0x70
#define SRQ_REALIGN_DONE              0x71
#define SRQ_NDL_ALIGN_NORM_DONE       0x72
#define SRQ_NDL_ALIGN_ABNORM_DONE     0x73
#define SRQ_CHUCK_HIGHT_DONE          0x74
#define SRQ_CONT_FAIL_ERROR           0x75
#define SRQ_WAFER_LOAD2_DONE___       0x76
#define SRQ_ERROR_RECOVER_DONE        0x77
#define SRQ_START_NORM_DONE           0x78
#define SRQ_START_ABNORM_DONE         0x79
#define SRQ_PROB_MARK_INSP_DONE       0x7A
#define SRQ_FAIL_MARK_INSP_DONE       0x7B


// ****************************************************************
//              REQUIRED Device Library Exported Routines
// ****************************************************************

/******************************************************************************\
*
*   FUNCTION:   ia_init_ph
*
*   PURPOSE:    init the prober
*
*   INPUTS:
*
*   RETURNS:    K_OKAY
*
*   REMARKS:
*
*   EXAMPLE:
*
\******************************************************************************/


bool theRobot::StartAutoTest(void)
{
    Tokens tokens;

    m_needZup = false;

    static bool l_UseRemoteSet = false;
    if(ctrl().getB("Use Remote Start", l_UseRemoteSet)){
        if(l_UseRemoteSet){
            std::string errStr("Use Remote Start is not supported by this driver.\n");
            errStr += "Disable the setting by making it a comment or set it to false.";
            ctrl().sendCuriMessage("ERROR",errStr);
       } 
    }
    
    m_proberFirstStart = false;
    ctrl().getB("ProberStartBeforeTester", m_proberFirstStart);
    if (m_proberFirstStart == false) // if token is set then don't clear the gpib bus.
        if (!ctrl().clearAllComms()) {
            tokens.push_back("OUT:FALSE");
	    m_logger->log(tokens);
            return false;
        }

    m_usebWaferID = true;
    if(!ctrl().getB("Use b for Wafer ID",m_usebWaferID))
        m_usebWaferID = true;
    std::string reply("");
    std::string value(""); 

    ctrl().mapSubstrateType(m_substratetype);

    // request user defined prober ID
    if (!ctrl().curiQuery("B", reply)) {
        tokens.push_back("OUT:FALSE");
	m_logger->log(tokens);
	return false;
    }

    if (reply.length() < 2) reply = "BUF200"; // For older equipment

    ctrl().equipmentModel(reply.substr(1));

    ctrl().mapOriginPosition(90.0);
    bool l_posXYFromProber(false);

    if (ctrl().getB("POS_XY_FROM_PROBER", l_posXYFromProber)) {
        if (l_posXYFromProber == true) {
            std::string posX_reply("");
            std::string posY_reply("");
            int l_isLeft(0);
            int l_isDown(0);
            if (!ctrl().curiQuery("ur1224", posX_reply)) return false;
            if (posX_reply.length() >= 3) {
                if (posX_reply.substr(0, 2) == "ur") {
                    sscanf(posX_reply.substr(2).c_str(), "%d", &l_isLeft);
                }
            }

            if (!ctrl().curiQuery("ur1225", posY_reply)) return false;
            if (posY_reply.length() >= 3) {
                if (posX_reply.substr(0, 2) == "ur") {
                    sscanf(posY_reply.substr(2).c_str(), "%d", &l_isDown);
                }
            }

            if (l_isLeft) {
                if (l_isDown) ctrl().mapOriginPosition(180.0);
                else ctrl().mapOriginPosition(270.0);
            }
            else {
                if (l_isDown) ctrl().mapOriginPosition(90.0);
                else ctrl().mapOriginPosition(0.0);
            }
        }
    }

    std::string l_value("");
    if (l_posXYFromProber == false) {
        if (ctrl().getS("ORIGIN", l_value)) {
            if      (_STRNICMP_("ORIGIN_TOP_RIGHT", l_value.c_str()) == 0)    ctrl().mapOriginPosition(180.0);
            else if (_STRNICMP_("ORIGIN_BOTTOM_LEFT", l_value.c_str()) == 0)  ctrl().mapOriginPosition(0.0);
            else if (_STRNICMP_("ORIGIN_BOTTOM_RIGHT", l_value.c_str()) == 0) ctrl().mapOriginPosition(270.0);
            else    ctrl().mapOriginPosition(90.0); // Top Left.
        }
    }

    std::string kuReply("");

    std::string hCode("");
    if (!m_isIntegrator) {
        // the following parameters require reading back the settings on the prober
        if (!ctrl().curiQuery("ku", kuReply)) {
            tokens.push_back("OUT:FALSE");
            m_logger->log(tokens);
	    return false;
        }
        if (!ctrl().curiQuery("H", hCode)) hCode = "";

        if (!m_kuDataMap.scanKuData(ctrl(), kuReply.substr(2), hCode, "ku")) {
            tokens.push_back("OUT:FALSE");
            m_logger->log(tokens);
	    return false;
        }
    }
    else {
        // Handled by scanKuData, but not for integrator, so call now
        if (!ctrl().curiQuery("H", hCode)) {
            tokens.push_back("OUT:FALSE");
            m_logger->log(tokens);
            return false;
        }

        hCode = hCode.substr(1);

        ctrl().setS("LOC_CODE", hCode);

        ctrl().useXmlLocationCode(hCode);

    }

    // set the Robot ID if available.
    std::string l_reply("");
    std::string l_cmd("");
    if (ctrl().getS("RobotIDCommand", l_cmd)) {
        ctrl().curiQuery(l_cmd, l_reply);
        ctrl().setS("RobotID", l_reply);
    }
    bool bVal = false;
    ctrl().getB("AutoStart", bVal); 
    if (bVal) {
        if (!ctrl().curiQuery("ms", reply)) {
            tokens.push_back("OUT:FALSE");
            m_logger->log(tokens);
            return false;
        }

        if (reply[2] == 'R') {
            CURI_LONG spoll;
            if (!ctrl().curiWrite("st")) {
                tokens.push_back("OUT:FALSE");
                m_logger->log(tokens);
		return false;
            }

            if (!ctrl().directCommand("SERIAL_POLL", spoll)) {
                tokens.push_back("OUT:FALSE");
                m_logger->log(tokens);
		return false;
	    }
            spoll &= SRQ_MASK;
            if (spoll == SRQ_START_ABNORM_DONE) {
                if (!ctrl().curiWrite("D")) {
                    tokens.push_back("OUT:FALSE");
                    m_logger->log(tokens);
		    return false;
		}
            }
        }
    }

    tokens.push_back("OUT:TRUE");
    m_logger->log(tokens);
    return true;
}



/******************************************************************************\
*
*   FUNCTION:   ia_DevReady
*
*   PURPOSE:    Check for device to be ready for testing
*
*   INPUTS:     activeDuts
*               array of ints filled in by function indicating which probe sites
*               are ready to test
*
*   RETURNS:    DEV_EVENT code (eg, DEV_READY, DEV_START_OF_WAFER etc.
*
*   REMARKS:
*
*   EXAMPLE:
*
\******************************************************************************/

// kph_DevEvent kph_DevReady(int numDuts, int *activeDuts)
bool theRobot::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
{
    Tokens tokens;
    
    CURI_LONG spoll (0);
    bool startNextTest (false);
    bool haveTargetTemp (testForTargetTemperature());
    bool okToTest (false);

    if (m_needStartWaferWork) {
        m_needStartWaferWork = false;
        evt = START_MAP;
        m_needZup = true;
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;
    }

    if (m_mapStarted) {
        if (m_needZup) {
            ctrl().curiWrite("Z"); // Lets get a new SRQ for next time around.
            m_needZup = false;
        }
        m_mapStarted = false;
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;
    }
    // Not sure what this check is about, removing.

    if (!haveTargetTemp && m_waitingOnTemperature && m_haveDeviceAvailable) { 
        // we want an rsp so we can check for errors, but we do not want to slow down
        // due to timeouts.
        if (!ctrl().directCommand("DIRECT_RSP", spoll)) {
            tokens.push_back("OUT:FALSE");
            m_logger->log(tokens);
            return false;
        } 
    }
    else if (!ctrl().directCommand("SERIAL_POLL", spoll)) {
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;
    }

    spoll &= SRQ_MASK;
    // ignore SRQ 0x43 if testing.
    {
        // mutex lock this section so m_inTest is valid.
        curi::utilities::EntryLock<curi::utilities::CmutexCtrl> el(m_crit, 0);
        if (m_inTest && (spoll == SRQ_Z_UP_DONE)) {
            tokens.push_back("OUT:FALSE");
            m_logger->log(tokens);
            return false; 
        }
    }

    // reset m_inTest for TestComplete and some other SRQs.
    if ((spoll == SRQ_TEST_DONE_RCVD)    || (spoll == SRQ_MARKING_DONE) ||
        (spoll == SRQ_STOP_CMD_RCVD)     || (spoll == SRQ_CASSETTE_END) || 
        (spoll == SRQ_LOT_DONE)          || (spoll == SRQ_WAFER_END) || 
        (spoll == SRQ_MANUAL_UNLOAD)     || (spoll == SRQ_WAFER_LOAD_DONE) ||
        (spoll == SRQ_COORD_TRAVEL_DONE)
       )
    { 
        curi::utilities::EntryLock<curi::utilities::CmutexCtrl> el(m_crit, 0);
        m_inTest = false;
    }
    
    if (spoll == SRQ_MARKING_DONE) ctrl().curiWrite("J");

    else if ((spoll == SRQ_CASSETTE_END) || (spoll == SRQ_LOT_DONE)) evt = END_LOT;

    else if ((spoll == SRQ_WAFER_END) || (spoll == SRQ_MANUAL_UNLOAD)) {
        ctrl().curiWrite(m_NextWaferCommand);
        evt = END_MAP;
    }
    else if ((spoll == SRQ_WAFER_LOAD_DONE) || (spoll == SRQ_PROBE_START)) {
        if (inWafer()){
            if (!m_suppressEOWonSOW && (spoll == SRQ_WAFER_LOAD_DONE)) {
                m_needStartWaferWork = true;
                evt = END_MAP;
                tokens.push_back("OUT:FALSE");
                m_logger->log(tokens);
                return false;
            }
            if(((spoll == SRQ_PROBE_START) && m_Zup_on_RESTART) ||(spoll == SRQ_WAFER_LOAD_DONE)) //NO Z-up for SRQ_PROBE_START (-x5B) when token is false.
                ctrl().curiWrite("Z"); // Lets get a new SRQ for next time around.
        }
        else {
            evt = START_MAP;
            if (spoll == SRQ_PROBE_START) {    // manual restart done, no Z-up allowed  ( prober crash )
                // In the middle of wafer testing the prober may be paused and the program will be unloaded to run cal and after cal the program is reloaded.
                // It is expected to continue wafer testing from where the prober has paused. The variable m_receiveStopBeforeResume will be false if Resume
                // was sent from the Prober without a Stop from the prober after this equipment driver is loaded.
                if (!m_receiveStopBeforeResume) {
                    m_receiveStopBeforeResume = true;
                    tokens.push_back("OUT:FALSE");
                    m_logger->log(tokens);
                    return false;
                }
                m_needZup = false;
                m_manual_restart = true;
            }
            else {
                m_needZup = true;
            }
        }
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;
    }
    // else if (spoll == SRQ_PROBE_START) ctrl().curiWrite("Z");

//    else if ((spoll == SRQ_ERROR) || (spoll == SRQ_ALLIGN_REJECT_ERROR)) {
//        // do some error reporting
//    }

    else if ((spoll == SRQ_Z_UP_DONE)|| m_manual_restart )  {
        okToTest = true;
        m_needZup = false;
        if (!inWafer()) {
            evt = START_MAP;
            if(!m_manual_restart && m_Zup_onFirstDie) m_needZup = true;
            tokens.push_back("OUT:FALSE");
            m_logger->log(tokens);
            return false;
        }
        else {
            m_manual_restart = false;
            haveTargetTemp = testForTargetTemperature(false);
        }
    }

    else if (spoll == SRQ_PROBE_STOP) {
        m_receiveStopBeforeResume = true;
    }

    if (haveTargetTemp  && okToTest) startNextTest = GetOnWaferInfo(activeDuts, evt);

    if (m_ignoreZupCompInTest == true) {
        if (startNextTest == true) {
            // mutex lock this section so m_inTest is valid.
            curi::utilities::EntryLock<curi::utilities::CmutexCtrl> el(m_crit, 0);
            m_inTest = true;  // This is the start of testing.  Ignore SRQ 0x43 until binning is sent to the prober.
        }
    }
    tokens.push_back("OUT:" + (startNextTest)?"TRUE":"FALSE");
    m_logger->log(tokens);
    return startNextTest;
}
        

/******************************************************************************\
*
* FUNCTION:   getXYCoords
*
* PURPOSE:    Get the X-Y coordinates of current die
*
* INPUTS:     dut is which site
*
* RETURNS:    x and y coordinates of current die
*
* REMARKS:
*
* EXAMPLE:
*
\******************************************************************************/
bool theRobot::getXYCoords(CURI_LONG& x, CURI_LONG& y, CURI_LONG& z)
{
    std::string xyStr("");
    if (m_useExtendedCoOrds) {
        if (!ctrl().curiQuery("exQ", xyStr)) return false;
        xyStr = xyStr.substr(3); // bypass exQ, otherwhise "Xx" search
                                 // below will get wrong string.
    }
    else {
        if (!ctrl().curiQuery("Q", xyStr)) return false;
    }

    size_t x_pos, y_pos, x_len, y_len;
    x_pos = xyStr.find_first_of("Xx");
    x_len = xyStr.find_first_of("Yy", x_pos);
    if (std::string::npos != x_len) x_len -= x_pos;

    y_pos = xyStr.find_first_of("Yy");
    y_len = xyStr.find_first_of("Xx", y_pos);
    if (std::string::npos != y_len) y_len -= y_pos;

    int32_t tempX = 0, tempY = 0;
    sscanf(xyStr.substr(x_pos+1, x_len).c_str(), "%d", &tempX);
    sscanf(xyStr.substr(y_pos+1, y_len).c_str(), "%d", &tempY);
    x = tempX;
    y = tempY;
    ctrl().mapXYReference(x, y);
    z = 0;

    return true;
} // end uf200_GetXY

/******************************************************************************\
*
* FUNCTION:   getFirstSiteCoOrdinates
*
* PURPOSE:    Get the X-Y coordinates of current die
*
* INPUTS:     dut is which site
*
*
* REMARKS:
*
* EXAMPLE:
*
\******************************************************************************/
bool theRobot::getFirstSiteCoOrdinates(CURI_LONG& x, CURI_LONG& y, CURI_LONG& z)
{
    if(!m_noCoordsHalt) return getXYCoords(x,y,z);

    return false;
}
////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////

bool theRobot::GetOnWaferInfo(i2iMap &activeDuts, InterfaceControlEvent & evt)
{
    Tokens tokens;

    std::string reply;
    unsigned char quadSite = 0x0;

    if (!ctrl().curiQuery("O", reply)) {   // error sending on-wafer command
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;
    }

    if (reply[0] != 'O') {  // didn't get O returned
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
	return false;
    }

    std::string::size_type pos = 1, sLen = reply.length();
    std::vector<uint32_t> l_allSites;

    bool atLeastOneSiteIsActive(false);
    unsigned int n = 0, mask = 0x01;
    for (; pos < sLen; pos++) {
        quadSite = ((unsigned char)reply[pos] & 0x0F);
        if (quadSite) {
            for (n = 0, mask = 0x01; n < 4; n++, mask <<= 1) {
                if (quadSite & mask) activeDuts[(((pos-1)*4)+n)] = 1;
                l_allSites.push_back(((pos-1)*4)+n);
                atLeastOneSiteIsActive = true;
            }
        }
    }

    // The "O" command reported there are no active sites. It should never happen...
    // unless there is a SW bug on the prober side, as seen on OPUS3/TSK emulation mode.
    // So if we see no sites, request prober to index and return false.
    if(!atLeastOneSiteIsActive && m_indexProberOnZeroSites) {
        ctrl().curiWrite("J");  // Request index, prober will reply with STB/SRQ 0x43 and this will retrigger SOT when index completes
        tokens.push_back("OUT:FALSE");
        if(m_logger) m_logger->log(tokens);
        return false; // Return false, nothing should happen on prober side
    }

    if(m_noCoordsHalt){
        CURI_LONG firstX=0,firstY=0,firstZ=0;
        if(!getXYCoords(firstX,firstY,firstZ)) {
            tokens.push_back("OUT:FALSE");
            m_logger->log(tokens);
	    return false; // No coordinates received
        }
        ctrl().mapSiteCoOrds(firstX,firstY);
    }
    
    if (m_makeTemplate) {
        uint32_t checkSites = (reply.length() - 1) * 4;
        if ((checkSites - ctrl().sitesSupported()) < 4) checkSites = ctrl().sitesSupported(); // delta less that 4, so remove trailing sites in template
        
        makeBinTemplate(checkSites); 
    }
    getBarcodeHelper().process2DID(l_allSites);
    tokens.push_back("OUT:TRUE");
    m_logger->log(tokens);
    return true;

} // end GetOnwaferInfo



/******************************************************************************\
*
*   FUNCTION:   ia_SendBinInfo
*
*   PURPOSE:    Indicate Marking of die:  M p/f CR LF
*             p/f is the bit pattern 0100xxxx FAIL=1, PASS=0
*               bit positions 4 3 2 1 correspond to DUT locations 4 3 2 1
*
*   INPUTS:     pResult
*             result struct passed from target
*
*   RETURNS:    K_OKAY or knet error
*
*   REMARKS:
*
*   EXAMPLE:
*
\******************************************************************************/
bool theRobot::BinOut(const binInfoArray& binMap)
{
    Tokens tokens;

    uint32_t grp4sites, charPerSite;
    std::string l_binStr("M");


    // determine Marking command mode & set variables
    l_binStr += binTemplate(grp4sites, charPerSite);

    size_t l_binStrLen = l_binStr.length();
    binInfoArray::const_iterator binIter;


    for (binIter = binMap.begin(); binIter != binMap.end(); binIter++) {
        int32_t sn = binIter->second.siteNumber;
        int32_t gso = (sn%4);
        size_t l_pfPos = (((int)(sn/4))*grp4sites) + 1; // +1 for "M"
        if (l_pfPos > l_binStrLen) continue;
        if (binIter->second.status != TEST_PASS) l_binStr[l_pfPos] |= (1 << gso);

        if (m_doCatWithBin) {
            size_t l_binPos = l_pfPos + (charPerSite*gso) + 1; // +1 for Pass/Fail char.
            int32_t bin = (m_softBin ? binIter->second.softBin : binIter->second.hardBin);
            if (l_binPos >= l_binStrLen) continue;
            if (HEX_6_BIT == m_catMode) {
                l_binStr[l_binPos] |= (bin & 0x3F);
            }
            else if (HEX_8_BIT == m_catMode) {  // Hex Mode 8 acutally keeps the same format as mode 6, putting bits > 0x3F into the upper reg.
                l_binStr[l_binPos]   |= (((bin & 0xFFC0) >> 6) & 0x3F);
                if ((l_binPos+1) >= l_binStrLen) continue;
                l_binStr[l_binPos+1] |= (bin & 0x3F);
            }
            else if (HEX_32_BIT == m_catMode) { 
                for(unsigned int i=l_binPos; i<l_binPos+8; i++, bin >>= 4) {
                    l_binStr[i] = (0x40 | (bin & 0x0F)); //copied from tel p8 lib!
                }
            }
            else { // Parallel modes, we just need to make sure we are inside the site offset limit
                size_t offset = (int)(bin/4);
                if ((l_binPos+offset) >= l_binStrLen) continue;
                if (offset < charPerSite) {
                    l_binStr[l_binPos + offset] |= (bin%4);
                }
            }
        }
    }

    resetWaitOnTemperature(); // Reset before return, otherwise would get locked up here.

    bool result(false);
    result = ctrl().curiWrite(l_binStr);

    tokens.push_back("OUT:" + (result)?"TRUE":"FALSE");
    m_logger->log(tokens);
    return result;
} // SendBinInfo



// ****************************************************************
//                        OPTIONAL Device Library Exported Routines
// ****************************************************************


/******************************************************************************\
*
* FUNCTION:   uf200_ChuckUp
*
* PURPOSE:    Move the chuck to the up position
*
* INPUTS:     None
*
* RETURNS:    K_OKAY or knet error code
*
* REMARKS:
*
* EXAMPLE:
*
\******************************************************************************/
bool theRobot::connectDevice(void)
{
    Tokens tokens;
    CURI_LONG spoll = 0x0;

    if (!ctrl().curiWrite("Z")) {
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;
    }

    if (!ctrl().directCommand("SERIAL_POLL", spoll)) {
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
	return false;
    }

    spoll &= SRQ_MASK;

    // check if the prober is marking  or positioning die
    // when it is paused during auto mode
    if ((spoll == SRQ_MARKING_DONE) || (spoll == SRQ_COORD_TRAVEL_DONE))
    {
        curi::utilities::EntryLock<curi::utilities::CmutexCtrl> el(m_crit, 0);
        m_inTest = false;   // can receive this from "M" command
        if (!ctrl().directCommand("SERIAL_POLL", spoll)) {
            tokens.push_back("OUT:FALSE");
            m_logger->log(tokens);
            return false;
        }
        spoll &= SRQ_MASK;
    }

    // found that ibrsp gets x44 instead of x43 even though it executes fine
    if ((spoll != SRQ_Z_UP_DONE) && (spoll != SRQ_Z_UP_DOWN_DONE)) {
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;
    }

    tokens.push_back("OUT:TRUE");
    m_logger->log(tokens);
    return true;

} // end DLChuckUp


/******************************************************************************\
*
*   FUNCTION:   uf200_ChuckDown
*
*   PURPOSE:    Move the chuck to the down position
*
*   INPUTS:     None
*
*   RETURNS:    K_OKAY or knet error code
*
*   REMARKS:
*
*   EXAMPLE:
*
\******************************************************************************/
bool theRobot::disconnectDevice(void)
{
    Tokens tokens;
    CURI_LONG spoll = 0x0;

    if (!ctrl().curiWrite("D")) {   // error sending command
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;
    }

    if (!ctrl().directCommand("SERIAL_POLL", spoll)) {
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;
    }

    spoll &= SRQ_MASK;

    //check if the prober is marking or positioning die when it is stopped
    if ((spoll == SRQ_MARKING_DONE) || (spoll == SRQ_COORD_TRAVEL_DONE))
    {
        curi::utilities::EntryLock<curi::utilities::CmutexCtrl> el(m_crit, 0);
        m_inTest = false;  // can receive this from "M" command
        if (!ctrl().directCommand("SERIAL_POLL", spoll)) {
            tokens.push_back("OUT:FALSE");
            m_logger->log(tokens);
            return false;
	}
        spoll &= SRQ_MASK;
    }

    // found that ibrsp gets x43 instead of x44 even though it executes fine
    if ((spoll != SRQ_Z_DOWN_DONE) && (spoll != SRQ_Z_UP_DOWN_DONE)) {
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;
    }


    tokens.push_back("OUT:TRUE");
    m_logger->log(tokens);
    return true;

} // end DLChuckDown


/******************************************************************************\
*
*   FUNCTION:   uf200_LoadWafer
*
*   PURPOSE:    Load and align wafer
*
*   INPUTS:     None
*
*   RETURNS:    K_OKAY or knet error code
*
*   REMARKS:
*
*   EXAMPLE:
*
\******************************************************************************/
bool theRobot::loadWafer(void)
{
    Tokens tokens;
    CURI_LONG spoll = 0x0;

    if (!ctrl().curiWrite("L")) {   // error sending command
        tokens.push_back("OUT:FALSE");
	m_logger->log(tokens);
	return false;
    }

    curi::utilities::EntryLock<curi::utilities::CmutexCtrl> el(m_crit, 0);
    m_inTest = false;  // clear when starting new wafer.
    if (!ctrl().directCommand("SERIAL_POLL", spoll)) {
        tokens.push_back("OUT:FALSE");
	m_logger->log(tokens);
	return false;
    }

    if ((spoll & SRQ_MASK) != SRQ_WAFER_LOAD_DONE) {   // indicate error executing commmand
        tokens.push_back("OUT:FALSE");
	m_logger->log(tokens);
	return false;
    }

    tokens.push_back("OUT:TRUE");
    m_logger->log(tokens);
    return true;

} // end DLLoadWafer


/******************************************************************************\
*
*   FUNCTION:   uf200_SetXY
*
*   PURPOSE:    Move to X-Y position
*
*   INPUTS:     None
*
*   RETURNS:    K_OKAY or knet error code
*
*   REMARKS:
*
*   EXAMPLE:
*
\******************************************************************************/

bool theRobot::indexTo(CURI_LONG X, CURI_LONG Y, CURI_LONG Z)
{
    Tokens tokens;
    CURI_LONG spoll = 0x0;
    char buf[256];

    sprintf(buf,"JY%.3dX%.3d", static_cast<int32_t>(X), static_cast<int32_t>(Y));

    if (!ctrl().curiWrite(buf)) { // error sending command
        tokens.push_back("OUT:FALSE");
	m_logger->log(tokens);
	return false;
    }

    if (!ctrl().directCommand("SERIAL_POLL", spoll)) {
        tokens.push_back("OUT:FALSE");
	m_logger->log(tokens);
	return false;
    }

    spoll &= SRQ_MASK;

    {
        // mutex lock this section so m_inTest is valid.
        curi::utilities::EntryLock<curi::utilities::CmutexCtrl> el(m_crit, 0);
        m_inTest = false; 
    }
    if ((spoll == SRQ_Z_UP_DONE) ||
        (spoll == SRQ_COORD_TRAVEL_DONE) ||
        (spoll == SRQ_TEST_DONE_RCVD)
        )
    {
        ctrl().mapSiteCoOrds(X, Y); //added for interactive WMAP XY Update
        return true;
    }

    if (spoll == SRQ_WAFER_END) {   // gpib error
        tokens.push_back("OUT:FALSE");
	m_logger->log(tokens);
	return false;
    }
    if (spoll == SRQ_OUT_OF_PROBE_AREA) {   // gpib error
        tokens.push_back("OUT:FALSE");
	m_logger->log(tokens);
	return false;
    }

    tokens.push_back("OUT:FALSE");
    m_logger->log(tokens);
    return false;

} // end DLSetXY


/******************************************************************************\
*
*   FUNCTION:   uf200_UnloadWafer
*
*   PURPOSE:    Unload wafer from chuck
*
*   INPUTS:     None
*
*   RETURNS:    K_OKAY or knet error code
*
*   REMARKS:
*
*   EXAMPLE:
*
\******************************************************************************/
bool theRobot::unloadWafer(void)
{
    Tokens tokens;
    CURI_LONG spoll = 0x0;

    if (!ctrl().curiWrite("U")) {  // error sending command
        tokens.push_back("OUT:FALSE");
	m_logger->log(tokens);
	return false;
    }

    if (!ctrl().directCommand("SERIAL_POLL", spoll)) {
        tokens.push_back("OUT:FALSE");
	m_logger->log(tokens);
	return false;
    }

    if ((spoll & SRQ_MASK) == SRQ_WAFER_UNLOAD_DONE) return true;

    tokens.push_back("OUT:FALSE");
    m_logger->log(tokens);
    return false;

} // end DLUnloadWafer


/******************************************************************************\
*
*   FUNCTION:   uf200_GetCurrentWafer
*
*   PURPOSE:    get the next wafer number for sorting
*
*   INPUTS:     None
*
*   RETURNS:    K_OKAY or knet error code
*
*   REMARKS:
*
*   EXAMPLE:
*
\******************************************************************************/

bool theRobot::parseWaferAndLot(void)
{
    std::string reply("");
    // Need to convert waferID to std::string later.
    m_waferID = "TRIAL";
    m_lotID = "";
    m_waferInfoSet = false;
    m_waferNumber = 99;
    m_lotNumber = 99;

    bool l_haveWafNum = false;
    bool l_result = false;

    if (!ctrl().curiQuery("X", reply)) return false;
    if (reply.length() == 4) {
        if ('X' == reply[0]) {
            ctrl().setS("Cassette Number", reply.substr(3));
            std::string tmp = reply.substr(3);
            ctrl().setS("Cassette Slot", reply.substr(1, 2));
            tmp = reply.substr(1, 2);
            if (m_useSlotNum && ('*' != reply[1])) {
                if (1 == sscanf(reply.substr(1, 2).c_str(), "%d", &m_waferNumber)) l_haveWafNum = true;
                m_lotNumber = m_waferNumber;  // make them the same.because in lotStart it used mapNumber as lotNum.
            }
        }
    }
    
    if(!m_usebWaferID){
        m_waferInfoSet = true;
        return m_waferInfoSet;
    }
    l_result = parsebCmd(l_haveWafNum);
    return l_result;
}

/******************************************************************************\
*
*   FUNCTION:   parsebCmd 
*
*   PURPOSE:    Query the Prober for the wafer ID
*
*   INPUTS:     l_haveWafNum
*
*   RETURNS:    K_OKAY
*
*   REMARKS:
*
*   EXAMPLE:
*
\******************************************************************************/

bool theRobot::parsebCmd(bool l_haveWafNum)
{
    Tokens tokens;
    std::string reply("");

    if (m_use_W_toGetWaferID) {
        if (!ctrl().curiQuery("W", reply)) { //retrieve WaferID using "W"
            tokens.push_back("OUT:FALSE");
            m_logger->log(tokens);
            return false;
	}
    } else
        if (!ctrl().curiQuery("b", reply)) { //retrieve WaferID using "b"
            tokens.push_back("OUT:FALSE");
            m_logger->log(tokens);
            return false;
	}

    ctrl().setS("Wafer Scribe", reply.substr(1));

    if (reply.length() < 3) {
        bool forceNoWaferId = false;
        bool ok = ctrl().getB("Force No Wafer ID", forceNoWaferId);
        if (false == ok)
            forceNoWaferId = false;
        if (false == forceNoWaferId) {
            bool bVal = true;
            ctrl().getB("OCRWfrID", bVal);
            if (!bVal) {
                tokens.push_back("OUT:FALSE");
                m_logger->log(tokens);
                return false;
            }
            else m_waferInfoSet = l_haveWafNum;
            return l_haveWafNum;
        }
        else {
            m_waferInfoSet = true;
            m_waferID = "";
            return true;
        }
    }

    ctrl().setS("Scribe Checksum", ""); // clear this in case left over from previous equipment.
    std::string l_waferTemp("");;
    std::vector<std::string> listElements;
    std::string l_lotID, l_wafID, l_checkSum;
#if defined(_unison_) && defined(__x86_64__)
    if ( ctrl().getList("Scribe Auto Scan","to", listElements) ) {
      if ( ctrl().parseScribeAutoScan(listElements, reply, l_lotID, l_wafID, l_checkSum) ) {
        m_lotID = l_lotID;
        m_waferID = l_wafID;
        sscanf(l_wafID.c_str(), "%d", &m_waferNumber); // if the wafer id is numeric only then put it in the wafer number as well.
        sscanf(l_lotID.c_str(), "%d", &m_lotNumber);   // if the lot id is numeric only then put it in the lot number as well.
        ctrl().setS("Scribe Checksum", l_checkSum);
        if ( m_showDebugInfo ) 
            std::cout << "ParseScribeData, uf200 Driver, Scribe: " << reply << ", m_lotID: " << m_lotID << ", m_waferID: " << m_waferID << ", waferID Size: " << m_waferID.size() << ", m_mapNumer: " << m_waferNumber << ", CheckSum: " << l_checkSum << std::endl;
      }
      else {
          std::string errStr("Scribe Auto Scan - unable to find valid format.\n");
          ctrl().sendCuriMessage("ERROR", errStr);
          return false;
      }
    }
    else if (ctrl().getS("Scribe Template", l_waferTemp)) {
#else
    if (ctrl().getS("Scribe Template", l_waferTemp)) {
#endif
        std::string l_scribe = reply.substr(1);
        size_t num_temp = l_waferTemp.size();
        size_t num_scribe = l_scribe.size();
        std::string l_wafID("");
        std::string l_lotID("");
        std::string l_checksum("");
        for (size_t ii = 0; ii < num_temp; ii++) {
            if (ii < num_scribe) {
                switch (l_waferTemp[ii]) {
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
        sscanf(l_wafID.c_str(), "%d", &m_waferNumber); // if the wafer id is numeric only then put it in the wafer number as well.
        sscanf(l_lotID.c_str(), "%d", &m_lotNumber);   // if the lot id is numeric only then put it in the lot number as well.
        ctrl().setS("Scribe Checksum", l_checksum);
    }
    else {
        std::string::size_type startPos = 1, endPos = std::string::npos;
        std::vector<std::string> l_elems;
        do {
            endPos = reply.find_first_of(" ._-=/", startPos);
            if (std::string::npos != endPos) {
                l_elems.push_back(reply.substr(startPos, (endPos - startPos)));
                startPos = endPos + 1;
            }
            else l_elems.push_back(reply.substr(startPos));
        } while (std::string::npos != endPos);

        if (m_autoSplitLotID) m_waferID = l_elems[0]; // first element used for lotID and waferID
        else m_waferID = reply.substr(1);

        m_lotID = m_waferID;  // make them the same so lotStart will get the same data.

        if (!l_haveWafNum) {
            std::string l_wNum("");
            if (l_elems.size() == 1) {
                l_wNum = reply.substr(reply.length() - 2);
            }
            else l_wNum = l_elems[(l_elems.size()-1)]; // Last string.
            if (l_wNum.length() > 2) l_wNum = l_wNum.substr(0, 2); // Remove any checksum data.
            sscanf(l_wNum.c_str(), "%d", &m_waferNumber);
            m_lotNumber = m_waferNumber; // make them the same so lotStart will get the same data.
        }
    }
    ctrl().setS("equipLotID", m_lotID); // set the global lotID to this so it can be read at mapStart.
    std::stringstream ss;
    ss << m_lotNumber;
    tokens.push_back("OUT:" + m_lotID + ":" + ss.str());
    m_logger->log(tokens);
    m_waferInfoSet = true;
    tokens.push_back("OUT:TRUE");
    m_logger->log(tokens);
    return m_waferInfoSet;
}
