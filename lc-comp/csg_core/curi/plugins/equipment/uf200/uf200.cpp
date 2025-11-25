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
 * <tr><td>AUTOSPLIT_LOTID</td><td>bool</td><td>FALSE</td><td>If set, the Scribe is parsed for Lot/Wafer info</td></tr>
 * <tr><td>BIN_WITH_CATEGORY</td><td>bool</td><td>TRUE</td><td>Send Binning info along with Pass/Fail status</td></tr>
 * <tr><td>CATEGORY_DATA</td><td>string</td><td>""</td><td>Set to
 *     "BINARY_MODE_0", "BINARY_MODE_1", "16_BIT", or "32_BIT".</td></tr>
 * <tr><td>MapNumber</td><td>string</td><td></td><td>Determines how the Map Number is set:
 *                                                   - "slot" - which slot in the tray
 *                                                   - "scan" - read the Map Number from the OCR</td></tr>
 * <tr><td>ORIGIN</td><td>string</td><td>"ORIGIN_TOP_LEFT"</td><td>Set to  
 *      "ORIGIN_TOP_LEFT" (default), "ORIGIN_TOP_RIGHT", "ORIGIN_BOTTOM_LEFT", or
 *         "ORIGIN_BOTTOM_RIGHT".	</td></tr>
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
 * <tr><td>NoCoordsHalt</td><td>bool</td><td>FALSE</td><td>If TRUE,the driver will halt testing when there are no coords received.</td></tr>
 * <tr><td>SuppressEOWonSOW</td><td>bool</td><td>FALSE</td><td>If FALSE,the driver will try to recover from a prober hang that leads to a wafer load done event being sent while the driver is still waiting for an end of wafer. Set this to TRUE if you do not want to attempt to recover from the prober hang (the old behavior).</td></tr>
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

#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>
#include <sstream>
#include "kuDecode.h"

#ifdef SHOW_EXTRA_INFO
#include <iostream>
#endif

#define SRQ_MASK    0x7F
#define SRQ_VALID   0x40


typedef enum _CAT_MODE_ {
	HEX_6_BIT,
    HEX_8_BIT,
    HEX_32_BIT,
    PARALLEL_16_BIT,
    PARALLEL_32_BIT
} categoryMode;

class theRobot : public curi::plugins::equipment {
private:
    int m_waferNumber;
    int m_lotNumber;
    std::string m_waferID;
    std::string m_lotID;
    bool m_waferInfoSet;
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
	}


public:
    theRobot(curi::plugins::equipment_controller& ctrl,
		const std::string& name,
		const std::string& rev) : curi::plugins::equipment(ctrl) {
	    common_init();
	}

	bool InitEquipment(void) {
	    common_init();
                m_autoStart = false;
		ctrl().getB("AutoStart", m_autoStart);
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

		l_value = "";
		ctrl().mapOriginPosition(90.0); // Default: Top Left. This parameter cannot be read from the prober
		if (ctrl().getS("ORIGIN", l_value)) { // See if config file overrides.
            if      (_STRNICMP_("ORIGIN_TOP_RIGHT", l_value.c_str()) == 0)    ctrl().mapOriginPosition(180.0);
            else if (_STRNICMP_("ORIGIN_BOTTOM_LEFT", l_value.c_str()) == 0)  ctrl().mapOriginPosition(0.0);
            else if (_STRNICMP_("ORIGIN_BOTTOM_RIGHT", l_value.c_str()) == 0) ctrl().mapOriginPosition(270.0);
		    else    ctrl().mapOriginPosition(90.0); // Top Left.
		}

		if (ctrl().getS("Step To Next Wafer", l_value)) m_NextWaferCommand = l_value;

        	m_noCoordsHalt = false;
		ctrl().getB("NoCoordsHalt", m_noCoordsHalt);

		ctrl().getB("SuppressEOWonSOW", m_suppressEOWonSOW);
		
		ctrl().getB("Zup_onFirstDie", m_Zup_onFirstDie);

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
	
	inline bool inWafer(void) { return m_inWafer; }
	inline bool inLot(void) { return m_inLot; }

	// Must only return true if temp control is active and a non re-entry was called first.
	bool testForTargetTemperature(bool reEntry = true) {
		bool tempEnabledAndReached = false;
		if (m_scanTemperatureVariables) {

			if (reEntry) return false;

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

		return tempEnabledAndReached;
	}

	inline bool resetWaitOnTemperature(void) {
		m_haveDeviceAvailable = false;
		return (m_waitingOnTemperature = (m_temperatureCheck.size() > 0));
	}

    bool onLotStart(std::string& lotID, CURI_LONG& lotNumber) {
	bool useVLotID = false;
	bool ok = ctrl().getB("Use V For Lot ID", useVLotID);
	if (false == ok)
	    useVLotID = false;
	if (false == useVLotID) {
	    if (!parseWaferAndLot()) return false;
	    lotID = m_lotID;
	}
	else {
	    parseWaferAndLot();
	    std::string reply("");
	    ctrl().curiQuery("V", reply);
	    lotID = reply.substr(1);
	}
	lotNumber = m_lotNumber;
	m_inLot = true;
	m_makeTemplate = true;
	return true;
   }

    bool onSubLotStart(std::string& subLotID, CURI_LONG& subLotNumber) {
        if (!m_waferInfoSet && !parseWaferAndLot()) return false;
        if (!m_waferInfoSet) return false;
	subLotNumber = m_waferNumber;
        char buf[256];
        sprintf(buf, "%02d", static_cast<int32_t>(subLotNumber));
        subLotID = buf;
        return true;
    }

    bool onMapStart(std::string& mapID, CURI_LONG& mapNumber) {
        if (!m_waferInfoSet && !parseWaferAndLot()) return false;
        if (!m_waferInfoSet) return false;
        mapID = m_waferID;
        mapNumber = m_waferNumber;
	m_inWafer = true;
	m_makeTemplate = true;
        if (m_needZup) ctrl().curiWrite("Z"); // Lets get a new SRQ for next time around.
        m_needZup = false;
        return true;
    }

	bool onMapEnd(const std::string& mapID, CURI_LONG mapNumber) {
		m_scanTemperatureVariables = true;
		m_inWafer = false;
		m_waferInfoSet = false;
		return true;
	}

	bool onLotEnd(const std::string& ID, CURI_LONG lotNumber) {
		m_scanTemperatureVariables = true;
		m_inWafer = false;
	    m_inLot = false;
		m_waferInfoSet = false;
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
        m_needZup = false;
    
        m_proberFirstStart = false;
	ctrl().getB("ProberStartBeforeTester", m_proberFirstStart);
        if (m_proberFirstStart == false) // if token is set then don't clear the gpib bus.
	     if (!ctrl().clearAllComms()) return false;

	std::string reply("");
	std::string value(""); 

    // request user defined prober ID
    if (!ctrl().curiQuery("B", reply)) return false;

	if (reply.length() < 2) reply = "BUF200"; // For older equipment

	ctrl().setS("Equipment Model", reply.substr(1));

	std::string kuReply("");

                std::string hCode("");
    if (!m_isIntegrator) {
		// the following parameters require reading back the settings on the prober
		if (!ctrl().curiQuery("ku", kuReply)) return false;
                if (!ctrl().curiQuery("H", hCode)) hCode = "";

				if (!m_kuDataMap.scanKuData(ctrl(), kuReply.substr(2), hCode, "ku")) return false;
    }
    else {
      // Handled by scanKuData, but not for integrator, so call now
      if (!ctrl().curiQuery("H", hCode)) return false;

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
        if (!ctrl().curiQuery("ms", reply)) return false;

        if (reply[2] == 'R') {
            CURI_LONG spoll;
			if (!ctrl().curiWrite("st")) return false;

            if (!ctrl().directCommand("SERIAL_POLL", spoll)) return false;
            spoll &= SRQ_MASK;
			if (spoll == SRQ_START_ABNORM_DONE) {
			    if (!ctrl().curiWrite("D")) return false;
			}
        }
    }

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
	CURI_LONG spoll = 0;

	bool startNextTest = false;

	bool haveTargetTemp = testForTargetTemperature();

	if (m_needStartWaferWork) {
		m_needStartWaferWork = false;
		evt = START_MAP;
		m_needZup = true;
		return false;
	}
	
	// Not sure what this check is about, removing.

	if (!haveTargetTemp && m_waitingOnTemperature && m_haveDeviceAvailable) { 
		// we want an rsp so we can check for errors, but we do not want to slow down
		// due to timeouts.
		if (!ctrl().directCommand("DIRECT_RSP", spoll)) return false;
	}
	else if (!ctrl().directCommand("SERIAL_POLL", spoll)) return false;

	spoll &= SRQ_MASK;


    if (spoll == SRQ_MARKING_DONE) ctrl().curiWrite("J");

	else if ((spoll == SRQ_CASSETTE_END) || (spoll == SRQ_LOT_DONE)) evt = END_LOT;

	else if ((spoll == SRQ_WAFER_END) || (spoll == SRQ_MANUAL_UNLOAD)) {
		ctrl().curiWrite(m_NextWaferCommand);
		evt = END_MAP;
	}
	else if ((spoll == SRQ_WAFER_LOAD_DONE) || (spoll == SRQ_PROBE_START)) {
            if (inWafer()){
		    if (!m_suppressEOWonSOW && (spoll == SRQ_WAFER_LOAD_DONE)){
			m_needStartWaferWork = true;
			evt = END_MAP;
			return false;
		    }
	    	    if(((spoll == SRQ_PROBE_START) && m_Zup_on_RESTART) ||(spoll == SRQ_WAFER_LOAD_DONE)) //NO Z-up for SRQ_PROBE_START (-x5B) when token is false.
	     	    	ctrl().curiWrite("Z"); // Lets get a new SRQ for next time around.
            }
	    else {
                evt = START_MAP;
		if (spoll == SRQ_PROBE_START) {    // manual restart done, no Z-up allowed  ( prober crash )
			m_needZup = false;
			m_manual_restart = true;
		}
		else {
			m_needZup = true;
		}
            }
	    	    
            return false;
        }
	// else if (spoll == SRQ_PROBE_START) ctrl().curiWrite("Z");

//	else if ((spoll == SRQ_ERROR) || (spoll == SRQ_ALLIGN_REJECT_ERROR)) {
//		// do some error reporting
//	}

	else if ((spoll == SRQ_Z_UP_DONE)|| m_manual_restart )  {
                m_needZup = false;
		if (!inWafer()) {
			evt = START_MAP;
                        if(!m_manual_restart && m_Zup_onFirstDie) m_needZup = true;
                        return false;
		}
		else {
			m_manual_restart = false;
			haveTargetTemp = testForTargetTemperature(false);
		}
	}

	if (haveTargetTemp) startNextTest = GetOnWaferInfo(activeDuts, evt);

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
        ctrl().setL("Reference X", x);
        ctrl().setL("Reference Y", y);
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
* RETURNS:    x and y coordinates of current die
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

	std::string reply;
    	unsigned char quadSite = 0x0;

	if (!ctrl().curiQuery("O", reply)) return false;   // error sending on-wafer command

    	if (reply[0] != 'O') return false;  // didn't get O returned

	std::string::size_type pos = 1, sLen = reply.length();

	unsigned int n = 0, mask = 0x01;
	for (; pos < sLen; pos++) {
		quadSite = ((unsigned char)reply[pos] & 0x0F);
		if (quadSite) {
			for (n = 0, mask = 0x01; n < 4; n++, mask <<= 1) {
				if (quadSite & mask) activeDuts[(((pos-1)*4)+n)] = 1;
			}
		}
	}
	
	if(m_noCoordsHalt){
		CURI_LONG firstX=0,firstY=0,firstZ=0;
		if(!getXYCoords(firstX,firstY,firstZ)) return false; // No coordinates received
		ctrl().mapSiteCoOrds(firstX,firstY);
	}
	
	if (m_makeTemplate) {
		uint32_t checkSites = (reply.length() - 1) * 4;
		if ((checkSites - ctrl().sitesSupported()) < 4) checkSites = ctrl().sitesSupported(); // delta less that 4, so remove trailing sites in template
		
		makeBinTemplate(checkSites); 
	}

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

    return ctrl().curiWrite(l_binStr);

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
    CURI_LONG spoll = 0x0;

    if (!ctrl().curiWrite("Z")) return false;

    if (!ctrl().directCommand("SERIAL_POLL", spoll)) return false;

    spoll &= SRQ_MASK;

    // check if the prober is marking  or positioning die
    // when it is paused during auto mode
    if ((spoll == SRQ_MARKING_DONE) || (spoll == SRQ_COORD_TRAVEL_DONE))
    {
        if (!ctrl().directCommand("SERIAL_POLL", spoll)) return false;
        spoll &= SRQ_MASK;
    }

    // found that ibrsp gets x44 instead of x43 even though it executes fine
    if ((spoll != SRQ_Z_UP_DONE) && (spoll != SRQ_Z_UP_DOWN_DONE)) return false;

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
    CURI_LONG spoll = 0x0;

    if (!ctrl().curiWrite("D")) return false;   // error sending command

    if (!ctrl().directCommand("SERIAL_POLL", spoll)) return false;

    spoll &= SRQ_MASK;

    //check if the prober is marking or positioning die when it is stopped
    if ((spoll == SRQ_MARKING_DONE) || (spoll == SRQ_COORD_TRAVEL_DONE))
    {
		if (!ctrl().directCommand("SERIAL_POLL", spoll)) return false;
        spoll &= SRQ_MASK;
    }

    // found that ibrsp gets x43 instead of x44 even though it executes fine
    if ((spoll != SRQ_Z_DOWN_DONE) && (spoll != SRQ_Z_UP_DOWN_DONE)) return false;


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
    CURI_LONG spoll = 0x0;

    if (!ctrl().curiWrite("L")) return false;   // error sending command

	if (!ctrl().directCommand("SERIAL_POLL", spoll)) return false;

    if ((spoll & SRQ_MASK) != SRQ_WAFER_LOAD_DONE) return false;   // indicate error executing commmand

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
    CURI_LONG spoll = 0x0;
    char buf[256];

    sprintf(buf,"JY%.3dX%.3d", static_cast<int32_t>(X), static_cast<int32_t>(Y));

    if (!ctrl().curiWrite(buf)) return false;   // error sending command

    if (!ctrl().directCommand("SERIAL_POLL", spoll)) return false;

    spoll &= SRQ_MASK;

    if ((spoll == SRQ_Z_UP_DONE) ||
        (spoll == SRQ_COORD_TRAVEL_DONE) ||
        (spoll == SRQ_TEST_DONE_RCVD)
        )
    {
        ctrl().mapSiteCoOrds(X, Y); //added for interactive WMAP XY Update
        return true;
    }

    if (spoll == SRQ_WAFER_END) return false;   // gpib error
    if (spoll == SRQ_OUT_OF_PROBE_AREA) return false;   // gpib error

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
    CURI_LONG spoll = 0x0;

    if (!ctrl().curiWrite("U")) return false;   // error sending command

	if (!ctrl().directCommand("SERIAL_POLL", spoll)) return false;

    if ((spoll & SRQ_MASK) == SRQ_WAFER_UNLOAD_DONE) return true;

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
    
    if (!ctrl().curiQuery("b", reply)) return false;

    ctrl().setS("Wafer Scribe", reply.substr(1));
    
    if (reply.length() < 3) {
	bool forceNoWaferId = false;
	bool ok = ctrl().getB("Force No Wafer ID", forceNoWaferId);
	if (false == ok) 
	    forceNoWaferId = false;
	if (false == forceNoWaferId) {
	    bool bVal = true;
	    ctrl().getB("OCRWfrID", bVal);
	    if (!bVal) return false;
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
    if (ctrl().getS("Scribe Template", l_waferTemp)) {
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
    m_waferInfoSet = true;
    return m_waferInfoSet;
}



