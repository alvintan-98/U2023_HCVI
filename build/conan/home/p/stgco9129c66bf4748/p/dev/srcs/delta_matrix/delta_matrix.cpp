/*!
 * \addtogroup delta_matrixDriver delta_matrix
 * \ingroup curiEquipModules
 *
 * \section curidelta_matrixDriver delta_matrix Module
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH>Communication Layer<TH>Mapping
 * <TR><TD>\ref curiNiGpibComms <TD>No
 * </TABLE><br>
 * The delta_matrix module does not react to any CURI settings, except \ref curiAllEquipSettings
 * It does not update any CURI settings.
 *
 * \par Example Configuration File Entry
 *
 * \code
    <Equipment EquipmentName="Delta MATRiX" Library="delta_matrix">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="1" Termination="\n"/>
        </CommunicationsList>
	<Settings>
            <ErrorHardBin> 8</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <SkipHardBin> 11</SkipHardBin>
            <SkipSoftBin> 111</SkipSoftBin>
	    <boolSetting token="AutoStart" value="FALSE"/>       <!-- Important /-->
            <boolSetting token="Serial Poll For Sites Ready" value="TRUE"/>
            <boolSetting token="Serial Poll For Start" value="TRUE"/>
            <!--stringSetting token="Error Hard Bin" value="13"/-->
            <!--stringSetting token="BarcodeEnable" value="ccd"/-->
            <!--boolSetting token="Remove Spaces From Barcode" value="FALSE"/-->
            <boolSetting token="Stop on Active Alarm" value="FALSE"/>
            <stringSetting token="SkipHardBin" value="4"/>
            <stringSetting token="noTest Hard Bin" value="4"/>
            <stringSetting token="SERIAL_POLL" value="1.0"/>
            <!--stringSetting token="Tester Timeout" value="3"/-->
            <boolSetting token="NUMSITES Sets Sites Supported" value="TRUE"/>
            <stringSetting token="Sites Supported" value="16"/>
            <!--stringSetting token="Set To Temperature" value="25"/>
            <stringSetting token="Equipment Temperature" value="83"/-->
        </Settings>
    </Equipment>
 * \endcode
 *
 */
// Copyright (c) 2019, Cohu, Inc.
// 
//  delta_matrix.cpp :
//  Supports the Delta matrix SQB + OCR stuff
//
//	Version 0.1.0
//	Updated by: Cedric Faure-Brac
//	Last Update: 03/08/2019
//  Update Notes: Moved to CURI v121 types (32 and 64 bit support)

//	Version 0.2.0
//	Updated by: Cedric Faure-Brac
//	Last Update: 04/10/2019
//  Update Notes: Updates following first trials against real handler

//	Version 0.2.1
//	Updated by: Cedric Faure-Brac
//	Last Update: 05/13/2019
//  Update Notes: Clear GPIB error status when SRQ polling timed out and sqb returns a decode_error


#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>
#include <cstring> // for memcpy and memset in cmos_PrecisionTimer.h
#include <algorithm> // for std::remove_if
#include <sstream>
#include <cmos_PrecisionTimer.h> // for _SLEEP_SEC_ macro
#include <limits>	// for numeric_limits

#include "curi_logging.h"
using namespace curi;

// SRQ bits decoding
#define SRQ_DEVICES_READY			(0x1 << 0) // 0x01
#define SRQ_SITE1_READY				(0x1 << 0)
#define SRQ_SITE2_READY				(0x1 << 1) // 0x02
#define SRQ_SITE3_READY				(0x1 << 2) // 0x04
#define SRQ_SITE4_READY				(0x1 << 3) // 0x08
#define SRQ_HANDLER_JAMMED			(0x1 << 4) // 0x10
#define SRQ_COMMAND_ERROR			(0x1 << 5) // 0x20
#define SRQ_VALID				(0x1 << 6) // 0x40
#define SRQ_HANDLER_ONLINE_READY		(0x1 << 7) // 0x80
#define SRQ_SITE_MASK 				(SRQ_SITE1_READY | SRQ_SITE2_READY | SRQ_SITE3_READY | SRQ_SITE4_READY)

// Status bit decoding
// Bits 0 and 1 are not used for Matrix
#define STATUS_HDL_EMPTY				(0x1U << 2)
#define STATUS_HDL_MAN_OR_DIAG_MODE			(0x1U << 3)
#define STATUS_DYN_CONTACTOR_CAL_ENABLED		(0x1U << 4)
// Bit 5 is not used for matrix
#define STATUS_AIR_PRESSURE_IS_LOW			(0x1U << 6)
#define STATUS_HDL_TEMP_IS_OUT_OF_GB			(0x1U << 7)
#define STATUS_ACTIVE_JAM				(0x1U << 8)
#define STATUS_HDL_STOPPED				(0x1U << 9)
#define STATUS_PARTS_ARE_SOAKING			(0x1U << 10)
#define STATUS_TRAY_ACCESS_DOOR_OPEN			(0x1U << 11)
#define STATUS_HDL_ACCESS_DOOR_OPEN			(0x1U << 12)
#define STATUS_GPIB_ERROR				(0x1U << 13)
#define STATUS_ACTIVE_JAM_BUT_STILL_ABLE_TO_TEST	(0x1U << 14)
#define STATUS_CONTACTOR_CLEANING_IN_PROGRESS		(0x1U << 15)
// Bit 16 is unused on Matrix for now, future implementation
//#define STATUS_AUTO_CONTACTOR_LEARNING_ERROR		(0x1U << 16)
#define STATUS_MACHINE_INITIALIZING			(0x1U << 17)
#define STATUS_PARTIAL_INPUT_TRAY_WARNING_ACTIVE	(0x1U << 18)
#define STATUS_TRAY_SERVICE_REQUIRED			(0x1U << 19)
// Bit 20 is unused on Matrix for now, future implementation
//#define STATUS_HANDLER_IDLE				(0x1U << 20)
// Bits 21 and 22 are not used on Matrix
#define STATUS_HDL_LOADING_DEVICES			(0x1U << 23)
#define STATUS_HDL_UNLOADING_DEVICES			(0x1U << 24)
#define STATUS_OUT_OF_SCD				(0x1U << 25)
#define STATUS_ACTIVE_WARNING				(0x1U << 26)

#define DEFAULT_SITES_SUPPORTED		32
#define SANE_MAX_SITES			32

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

class theHandler: public curi::plugins::equipment {
	bool m_autoStart;
	bool m_firstTest;
	bool m_numtestsitesSetsSiteCount;
	bool m_usePollForStart;
	bool m_usePollForSitesReady;
	CURI_LONG m_numsitesSiteCount;
	CURI_LONG m_errorHardBin;
	// Site mapping support
	bool m_useSiteMapping;
	std::vector< int > m_robot2testerSiteMap;
	std::vector< int > m_tester2robotSiteMap;
	// 2DCode control
	bool m_useBarcodes;
	bool m_removeSpacesFromOcr;
	std::string m_getBarcodesCommand;
	std::string m_ocrReplyHeader;
	bool m_barcodeUsesCcd;
	bool m_barcodeUsesScanString;
	// To track inactive sites
	CURI_LONG m_SkipHardBin;
	CURI_LONG m_NoTestHardBin;
	//i2iMap m_lastActiveDuts;
	bool m_stopOnActiveAlarm;
	Logger *m_logger;

	typedef enum e_light {
		RED_LIGHT = 0,
		YELLOW_LIGHT,
		GREEN_LIGHT,
		BLUE_LIGHT,
		ALARM_LIGHT
	} t_light;
	typedef enum e_lightCmd {
		LIGHT_OFF = 0,
		LIGHT_ON,
		LIGHT_BLINK
	} t_lightCmd;

public:
	theHandler(curi::plugins::equipment_controller& cCtrl,
			const std::string& name, const std::string& rev);
	~theHandler();
	bool InitEquipment(void);
	bool StartAutoTest(void);
//	bool makeBinOnTemplate(const std::string& fullsitesStr);
	bool GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt);
	bool BinOut(const binInfoArray& binMap);

private:
	void GetDeviceBarcodes(const i2iMap &p_activeDuts, std::vector< std::string >& p_ccds);
	// Error handling
	inline void clearGpibError(const bool sendErrorClear=true) {
		ctrl().clearAllComms();
		if(sendErrorClear) {
			ctrl().curiWrite("ecl");
			ctrl().clearAllComms();
		}
	}
	// Robot site num to tester site num translation
	inline int robot2tester(const int& p_robotSite) {
		if(!m_useSiteMapping || p_robotSite < 0 || p_robotSite>static_cast< int >(m_robot2testerSiteMap.size())) return p_robotSite;
		return m_robot2testerSiteMap.at(p_robotSite);
	}
	// Tester site num to robot site num translation
	inline int tester2robot(const int& p_testerSite) {
		if(!m_useSiteMapping || p_testerSite < 0 || p_testerSite>static_cast< int >(m_tester2robotSiteMap.size())) return p_testerSite;
		return m_tester2robotSiteMap.at(p_testerSite);
	}
	void SetLight(const t_light&, const t_lightCmd&);
};

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(
		curi::plugins::equipment_controller& ctrl) {

	theHandler *handler = new theHandler(ctrl,
			"Delta MATRiX", "0.2.1" );
	return handler;
}

CMOS_CURI_CLEAR_EQUIPMENT curi_clear_equipment(
		curi::plugins::equipment* thisRobot) {
	if (NULL == thisRobot)
		return false;
	delete (theHandler *) thisRobot;
	return true;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

theHandler::theHandler(curi::plugins::equipment_controller& cCtrl,
		const std::string& name, const std::string& rev) 
		: equipment(cCtrl)
		, m_logger(NULL) {
	driverID(name);
	driverRevision(rev);
	m_autoStart = false;
	m_firstTest = false;

	m_usePollForStart = true;
	m_usePollForSitesReady = false;

	m_numsitesSiteCount = 0;
	m_numtestsitesSetsSiteCount = false;
	m_errorHardBin = 13;

	m_useSiteMapping = false;
	m_robot2testerSiteMap.clear();
	m_tester2robotSiteMap.clear();

	m_useBarcodes = false;
	m_removeSpacesFromOcr = false;
	m_getBarcodesCommand = "";
	m_ocrReplyHeader = "";
	m_barcodeUsesCcd = false;
	m_barcodeUsesScanString = false;
	m_stopOnActiveAlarm = false;

	m_SkipHardBin = 0;
	m_NoTestHardBin = 0;

	std::string equipment_name("");
	bool enable_logging(false);
	cCtrl.getB("CURI Logging", enable_logging);
	cCtrl.getS("Validated Equipment Name", equipment_name);
	m_logger = new Logger(enable_logging, equipment_name);
}

theHandler::~theHandler() {
	if (m_logger != NULL)
		delete m_logger;
}

//////////////////////////////////////////////////////////////////////////

bool theHandler::InitEquipment(void) {
	Tokens tokens;

	if (!ctrl().getB("AutoStart", m_autoStart))
		m_autoStart = false;

	std::string reply("");
	// Poll SRQ or use sqb? command?
	m_usePollForSitesReady = false;
	ctrl().getB("Serial Poll For Sites Ready", m_usePollForSitesReady);
	m_usePollForStart = true;
	ctrl().getB("Serial Poll For Start", m_usePollForStart );
	// Force poll usage for start if used for sites ready
	if (m_usePollForSitesReady) {
		m_usePollForStart = true;
	}
	// Error hard bin
	m_errorHardBin = 13;
	if(!ctrl().getL("Error Hard Bin", m_errorHardBin)) {
		m_errorHardBin = 13;
	}
	// A way to customize OCR command and reply, just in case
	m_useBarcodes = false;
	m_getBarcodesCommand = "";
	if(!ctrl().getS("BarcodeEnable", m_getBarcodesCommand)) {
		m_getBarcodesCommand = "";
		m_useBarcodes = false;
	}
	if(m_getBarcodesCommand == "ccd?") {
		m_ocrReplyHeader = "ccd "; // Keep the space!
		m_barcodeUsesCcd = true;
		m_useBarcodes = true;
	}
	else if(m_getBarcodesCommand == "scanstring?" || m_getBarcodesCommand == "sn?") {
		m_ocrReplyHeader = ""; // No header on scanstring command
		m_barcodeUsesScanString = true;
		m_useBarcodes = true;
	}
	m_removeSpacesFromOcr = false;
	if(!ctrl().getB("Remove Spaces From Barcode", m_removeSpacesFromOcr)) {
		m_removeSpacesFromOcr = false;
	}
	m_stopOnActiveAlarm = false;
	if(!ctrl().getB("Stop On Active Alarm", m_stopOnActiveAlarm)) {
		m_stopOnActiveAlarm = false;
	}
	ctrl().getL("SkipHardBin", m_SkipHardBin);
	ctrl().getL("noTest Hard Bin", m_NoTestHardBin);

	tokens.push_back("OUT:TRUE");
	m_logger->log(tokens);
	return true;
}
//////////////////////////////////////////////////////////////////////////

bool theHandler::StartAutoTest(void) {
	Tokens tokens;
	// This is called each time the start button on front panel is pressed.

        static bool l_UseRemoteSet = false;
        if(ctrl().getB("Use Remote Start", l_UseRemoteSet)){
            if(l_UseRemoteSet){
                std::string errStr("Use Remote Start is not supported by this driver.\n");
                errStr += "Disable the setting by making it a comment or set it to false.";
                ctrl().sendCuriMessage("ERROR",errStr);
            }
        } 

	std::string reply("");
	static bool first_run = true;
	if(first_run) {
		// Set base to hexadecimal for sqb?/srqbyte?, status? and a few other queries.
		// Use this for comm test and get GPIB connection state
		if(!ctrl().curiQuery("base?", reply)) {
			_SLEEP_MSEC_(500);
			tokens.push_back("No response to base? query");
			tokens.push_back("OUT:FALSE");
			m_logger->log(tokens);
			return false;
		}
		int current_base;
		// Reply is not an integer! Abort comm and retry.
		if(!(std::istringstream(reply) >> std::dec >> current_base)) {
			_SLEEP_MSEC_(500);
			tokens.push_back(std::string("Response:") + reply + " is not in the correct format");
			tokens.push_back("OUT:FALSE");
			m_logger->log(tokens);
			return false;

		}
		// Not set to base 16. So set it and re-run the StartAutoTest, return false
		if(current_base != 16) {
			ctrl().curiWrite("base 16");
			tokens.push_back("setting to base 16 (hex)");
			tokens.push_back("OUT:FALSE");
			m_logger->log(tokens);
			return false;
		}
		// Check handler status
		ctrl().curiQuery("status?", reply);
		unsigned current_status = 0;
		std::istringstream(reply) >> std::hex >> current_status;
		// GPIB Error => Clear it and retry the start auto test
		if((current_status & STATUS_GPIB_ERROR) != 0x0) {
			clearGpibError();
			tokens.push_back("GPIB error");
			tokens.push_back("OUT:FALSE");
			m_logger->log(tokens);
			return false;
		}
		// Do not reply to non-query messages
		ctrl().curiWrite("cmdreply none"); // 0|off|space:" " - 1|on:"ok" - 2|none:no reply
		ctrl().curiQuery("cmdreply?", reply);
		// Use CRLF as terminator
		ctrl().curiWrite("trm -1"); // -1:crlf, 8:bs, 10:cr, 13:lf
		ctrl().curiQuery("trm?", reply);
		// Tester assigns categories. Need the handler to be inactive to do that...
		ctrl().curiWrite("tmd normal"); // 1|normal, 2|random, 3|bypass, 4|dcc, 5|offline
		ctrl().curiQuery("tmd?", reply);
		// Do not test as long as an alarm is active
		std::ostringstream stoaCmd;
		stoaCmd << "stoa " << (m_stopOnActiveAlarm ? "1" : "0");
		ctrl().curiWrite(stoaCmd.str()); // 0:disable, 1:enable
		ctrl().curiQuery("stoa?", reply);

		first_run = false;
	}
	// Wait for the handler to send an SOT before doing anything else.
	CURI_LONG l_spoll = 0;
	if(m_usePollForStart) {
		if (!ctrl().directCommand("SERIAL_POLL", l_spoll)) {
			tokens.push_back("serial poll failed");
			tokens.push_back("OUT:FALSE");
			m_logger->log(tokens);
			return false;
		}
	}
	else {
		if(!ctrl().curiQuery("sqb?", reply)) {
			clearGpibError(false);
			tokens.push_back("sqb? query failed");
			tokens.push_back("OUT:FALSE");
			m_logger->log(tokens);
			return false;
		}
		if(reply.length() < 1) { 
			tokens.push_back("response to sqb? query empty");
			tokens.push_back("OUT:FALSE");
			m_logger->log(tokens);	
			return false;
		}
		std::istringstream(reply) >> std::hex >> l_spoll;
		l_spoll &= 0xFF;
		// Force it to be valid if one of the bits is set
		if((l_spoll & SRQ_SITE_MASK) != 0) {
			l_spoll |= SRQ_VALID; 
		}
	}
	// SRQ reports an error state. Clear the error
	if ((l_spoll & SRQ_COMMAND_ERROR) == SRQ_COMMAND_ERROR) {
		clearGpibError();
		tokens.push_back("GPIB command error");
		tokens.push_back("OUT:FALSE");
		m_logger->log(tokens);
		return false;
	}
	// No SRQ asserted. Quit.
	if (((l_spoll & SRQ_VALID)          != SRQ_VALID) || // Not SRQ asserted
		((l_spoll & SRQ_HANDLER_JAMMED) != 0) ) {		 // Handler jammed bit is asserted
		tokens.push_back("No SRQ or handler jammed SRQ");
		tokens.push_back("OUT:FALSE");
		m_logger->log(tokens);
		return false;
	}
	// An SRQ was asserted. Bits 3 or 2 or 1 or 0 are set.
	// If not, abort as handler is not ready to test
	if ( (l_spoll & SRQ_SITE_MASK) == 0 ) {
		tokens.push_back("No valid sites");
		tokens.push_back("OUT:FALSE");
		m_logger->log(tokens);
		return false;
	}
	// Test timeout value specified. Push it to the handler
	CURI_LONG l_testerTimeout = -1;
	if (ctrl().getL("Tester Timeout", l_testerTimeout)) {
		if(l_testerTimeout >= 0 && l_testerTimeout < 100000) {
			std::ostringstream cmd;
			cmd << "ttld " << l_testerTimeout;
			ctrl().curiWrite(cmd.str());
		}
	}

	// We received a valid SRQ and there are some devices to test. So get the basic parameters.
	// Should I get site count from the handler itself?
	if (!ctrl().getB("NUMSITES Sets Sites Supported", m_numtestsitesSetsSiteCount))
		m_numtestsitesSetsSiteCount = false;
	m_numsitesSiteCount = DEFAULT_SITES_SUPPORTED;
	// Use nts? command to query sites count
	if (m_numtestsitesSetsSiteCount) {
		// Query handler on sites count if "NUMSITES Sets Sites Supported" == "TRUE"
		if(ctrl().curiQuery("nts?", reply)) {
			if (!(std::istringstream(reply) >> std::dec >> m_numsitesSiteCount)) m_numsitesSiteCount = DEFAULT_SITES_SUPPORTED;
		}
	}
	// Otherwise, get the parameter from the "Sites Supported" equipment token.
	else {
		if (!ctrl().getL("Sites Supported", m_numsitesSiteCount))
			m_numsitesSiteCount = DEFAULT_SITES_SUPPORTED;
	}
	ctrl().sitesSupported(m_numsitesSiteCount);
	ctrl().setL("SkipHardBin", (std::numeric_limits< CURI_LONG >::min)());

	// Query Robot ID
	ctrl().curiQuery("id?", reply);
	ctrl().setS("RobotID", reply);
	ctrl().setS("Handler ID", reply); // Need to standardize token names across all drivers...
	// Query temperature set point
	ctrl().curiQuery("sp?", reply);
	double l_setTo = 999.0;
	if (std::istringstream(reply) >> l_setTo) {
		ctrl().setD("Set To Temperature", l_setTo);
	}
	// Query contactor area temperature
	double l_contTemp = 999.0;
	ctrl().curiQuery("contactor zonetemp?", reply);
	if (std::istringstream(reply) >> l_contTemp) {
		ctrl().setD("Equipment Temperature", l_contTemp);
	}

	// Use site mapping?
	m_useSiteMapping = false;
	m_robot2testerSiteMap.clear();
	m_tester2robotSiteMap.clear();
	if(!ctrl().curiQuery("sm?", reply)) {
		tokens.push_back("No response to sm?");
		tokens.push_back("OUT:FALSE");
		m_logger->log(tokens);
		return false;
	}
	else if(reply == "1") {
		m_useSiteMapping = true;
	}
	// Site mapping is enabled on the handler. Do remap.
	if(m_useSiteMapping) {
		if(!ctrl().curiQuery("sitemap?", reply)) { return false; }
		m_robot2testerSiteMap.resize(m_numsitesSiteCount);
		m_tester2robotSiteMap.resize(m_numsitesSiteCount);
		std::stringstream tokenizer;
		std::string token;
		tokenizer << reply;
		int l_robotSiteNum = 0, l_testerSiteNum = 0;
		while(tokenizer >> l_testerSiteNum) {
			--l_testerSiteNum; // Matrix site nums are [1..n], but [0..n-1] in CURI
			if(l_robotSiteNum>0 && l_robotSiteNum < static_cast< int >(m_robot2testerSiteMap.size())) {
				m_robot2testerSiteMap.at(l_robotSiteNum) = l_testerSiteNum;
			}
			if(l_testerSiteNum>0 && l_testerSiteNum < static_cast< int >(m_tester2robotSiteMap.size())) {
				m_tester2robotSiteMap.at(l_testerSiteNum) = l_robotSiteNum;
			}
			++l_robotSiteNum;
		}
	}
	// Flag first test
	m_firstTest = false;
	if (m_autoStart) {
		ctrl().curiWrite("sta!");
		tokens.push_back("Auto-start enabled, sending \"sta!\"");
		tokens.push_back("OUT:FALSE");
		m_logger->log(tokens);
		return false;
	}
	else {
		m_firstTest = true;
	}
	// Autostart completed
	tokens.push_back("OUT:TRUE");
	m_logger->log(tokens);
	return true;
}

//////////////////////////////////////////////////////////////////////////

bool theHandler::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt) {
	Tokens tokens;
	CURI_LONG l_spoll = 0;
	std::string reply("");
	const CURI_LONG sitesSupported(ctrl().sitesSupported());

	if (m_autoStart && m_firstTest) {
		// We can go straight to TEST? here
		m_firstTest = false;
		bool ok = true;
		unsigned char l_rsp = 0;
		do {
			ok = ctrl().directCommand("DIRECT_RSP", l_rsp); // Non blocking poll, just to clear out buffer if there.
		} while (ok && (l_rsp & SRQ_VALID));
		l_spoll = l_rsp;
	}
	else {
		// Do not try to use srq polling here as the srq was chomped in StartAutoTest.
		// Just use sqb? to query current SRQ byte status
		if(m_usePollForSitesReady && !m_firstTest) {
			// SRQ timed out. Try with sqb?, just in case we missed the SRQ
			ctrl().directCommand("SERIAL_POLL", l_spoll);
			l_spoll &= 0xFF;
		}
		// No SRQ received or user wish to use "sqb?". So issue SQB query.
		if(l_spoll == 0) {
			if(!ctrl().curiQuery("sqb?", reply)) {
				clearGpibError(false);
				tokens.push_back("sqb? query failed");
				tokens.push_back("OUT:FALSE");
				m_logger->log(tokens);
				return false;
			}
			if(reply.length() < 1) { 
				tokens.push_back("Empty response to sqb? query");
				tokens.push_back("OUT:FALSE");
				m_logger->log(tokens);
				return false;
			}
			std::istringstream(reply) >> std::hex >> l_spoll;
			l_spoll &= 0xFF;
			// Force it to be valid if one of the bits is set
			if((l_spoll & SRQ_SITE_MASK) != 0) {
				l_spoll |= SRQ_VALID; 
			}
			m_firstTest = false;
		}
	}
	// SRQ not valid or handler jam bit is set => Re-poll
	if (((l_spoll & SRQ_VALID)          != SRQ_VALID) || // Not SRQ asserted
		((l_spoll & SRQ_HANDLER_JAMMED) != 0) ) {		 // Handler jammed bit is asserted
#if (__GNUC__ >= 10)
		std::string tempSpoll(std::to_string(l_spoll));
#else
		char tempSpoll[25] = {0};
		sprintf(tempSpoll, "%" _CURI_STRINGIFY_(_CURI_LONG_FS_), l_spoll);
#endif
		tokens.push_back(std::string("invalid SRQ:") + tempSpoll + ", or handler is jammed");
		tokens.push_back("OUT:FALSE");
		m_logger->log(tokens);
		return false;
	}
	// SRQ reports an error state. Clear the error
	if ((l_spoll & SRQ_COMMAND_ERROR) == SRQ_COMMAND_ERROR) {
		clearGpibError();
		tokens.push_back("SRQ command error bit is set");
		tokens.push_back("OUT:FALSE");
		m_logger->log(tokens);
		return false;
	}
	//
	// If we get this far, then should be ready to test.
	// Check if devices in socket.
	// Two possibilities here:
	unsigned int l_handlerSiteList = 0x0;
	// There are 4 sites or less, the SRQ contains enabled/disabled sites list in the SRQ bits [3-0].
	if (sitesSupported <= 4) {
		l_handlerSiteList = l_spoll & SRQ_SITE_MASK;
	}
	// There are more than 4 sites, use the TEST? command to get the site mask
	else {
		if(!ctrl().curiQuery("test?", reply)) {
			tokens.push_back("test? query failed");
			tokens.push_back("OUT:FALSE");
			m_logger->log(tokens);
			return false;
		}
		if (!(std::istringstream(reply) >> std::hex >> l_handlerSiteList)) {
			tokens.push_back(std::string("response:") + reply + " not in hex(base 16) format");
			tokens.push_back("OUT:FALSE");
			m_logger->log(tokens);
			return false;
		}
	}
	// Now, iterate over active sites.
	for(unsigned int l_siteNum=0, l_mask=0x1; l_siteNum < static_cast< unsigned int >(sitesSupported); ++l_siteNum, l_mask <<= 1) {
		if((l_handlerSiteList & l_mask) != 0) {
			activeDuts[l_siteNum] = 1;
			evt = START_DEVICE;
		}
	}
	// Use OCR?
	if(m_useBarcodes) {
		std::vector < std::string > ccds;
		std::ostringstream barcodeStrStream;
		GetDeviceBarcodes(activeDuts, ccds);
		// Push to test program. Here l_site
		for(unsigned int l_siteNum=0; l_siteNum < static_cast< unsigned int >(sitesSupported); ++l_siteNum) {
			// If site is active, push the token. Otherwise, clear it.
			std::string siteCcd("");
			if(activeDuts[l_siteNum] == 1 && l_siteNum < ccds.size()) {
				siteCcd = ccds.at(l_siteNum);
			}
			// Remove spaces if needed
			if(m_removeSpacesFromOcr) {
				siteCcd.erase(std::remove_if(siteCcd.begin(), siteCcd.end(),::isspace), siteCcd.end());
			}
			// Need l_siteNum+1 for Unison as site numbering starts at 1 in Unison.
			ctrl().setS(l_siteNum+1, "BarcodeStringsFromRobot", siteCcd);
			barcodeStrStream << l_siteNum+1 << "!" << siteCcd << "!";
		}
		ctrl().setS("BarcodeStringFromRobot", barcodeStrStream.str());
	}
	const bool returnValue(evt == START_DEVICE);
	tokens.push_back(std::string("OUT:") + (returnValue ? "TRUE":"FALSE"));
	m_logger->log(tokens);
	return returnValue;
}

void theHandler::GetDeviceBarcodes(const i2iMap& p_activeDuts, std::vector< std::string >& p_ccds) {
	if(m_barcodeUsesCcd) {
		std::string reply;
		// Query the handler for CCD info
		if(!ctrl().curiQuery(m_getBarcodesCommand, reply)) {
			// Well... we received a SOT and should have CCD info, but ccd? command failed.
			// CCD info will be cleared and SOT will be sent to the program.
			// Just expect the test program will handle it properly...
			reply = "";
		}
		if(m_ocrReplyHeader.length() > 0 && reply.length() > m_ocrReplyHeader.length()) {
			reply = reply.substr(m_ocrReplyHeader.length());
		}
		// CCD reply parsing
		std::stringstream tokenizer;
		std::string token;
		tokenizer << reply;
		std::vector < std::string > ccds;
		while (std::getline(tokenizer, token, ',')) {
			p_ccds.push_back(token);
		}
	}
	else if(m_barcodeUsesScanString) {
		p_ccds.resize(p_activeDuts.size());
		// Need to query per-active site:
		i2iMap::const_iterator activeDutsItr = p_activeDuts.begin();
		for(; activeDutsItr != p_activeDuts.end(); ++activeDutsItr) {
			const int l_siteNum(activeDutsItr->first);
			const bool l_siteEnabled(activeDutsItr->second == 1);

			// Site is inactive. Next one
			if(!l_siteEnabled) {
				p_ccds.at(l_siteNum) = "";
				continue;
			}
			std::ostringstream scanStringQuery;
			// Build command
			if(l_siteNum >= 26) {
				scanStringQuery << static_cast< char >('a'+(l_siteNum-26)/26);
			}
			scanStringQuery << static_cast< char >('a'+l_siteNum % 26) << " " << m_getBarcodesCommand;
			// Query the handler for 2DCode info
			std::string reply;
			if(!ctrl().curiQuery(scanStringQuery.str(), reply)) {
				// Well... we received a SOT and should have 2DCode info, but scanstring? command failed.
				// OCR info will be cleared and SOT will be sent to the program.
				// Just expect the test program will handle it properly...
				reply = "";
			}
			// Reply parsing. Remove any header if needed
			if(m_ocrReplyHeader.length() > 0 && reply.length() > m_ocrReplyHeader.length()) {
				reply = reply.substr(m_ocrReplyHeader.length());
			}
			p_ccds.at(l_siteNum) = reply;
		}
	}
}

//////////////////////////////////////////////////////////////////////////

bool theHandler::BinOut(const binInfoArray& binMap) {
	Tokens tokens;
	const CURI_LONG sitesSupported(ctrl().sitesSupported());

	// Store all sites binning (even disabled ones)
	std::vector < CURI_LONG > allSitesHardBins(sitesSupported, m_NoTestHardBin);
	binInfoArray::const_iterator hardBinIter;

	for(hardBinIter = binMap.begin(); hardBinIter != binMap.end(); ++hardBinIter) {
		const CURI_LONG l_siteNumber(hardBinIter->second.siteNumber);
		allSitesHardBins.at(l_siteNumber) = hardBinIter->second.hardBin;
		// Run completed clear the last run OCR data, just in case...
		if(m_useBarcodes) {
			ctrl().setS(hardBinIter->second.siteNumber+1, "BarcodeStringsFromRobot", ""); // +1 for Unison, first stie is site 1)
		}
		ctrl().setS("BarcodeStringFromRobot", "");
	}
	std::ostringstream binOut;
	binOut << "trs ";
	std::vector < CURI_LONG >::const_iterator hardBinNumIter = allSitesHardBins.begin();
	while(hardBinNumIter != allSitesHardBins.end()) {
		const CURI_LONG siteHardBin(*hardBinNumIter);
		if(siteHardBin == m_NoTestHardBin || siteHardBin == m_SkipHardBin) {
		}
		else if(siteHardBin >= 0 && siteHardBin <= 100) {
			binOut << std::dec << siteHardBin;
		}
		else {
			binOut << std::dec << m_errorHardBin;
		}
		hardBinNumIter++;
		if(hardBinNumIter != allSitesHardBins.end()) {
			binOut << ",";
		}
	}
	if(!ctrl().curiWrite(binOut.str())) {
		tokens.push_back(std::string("write of:") + binOut.str() + " failed");
		tokens.push_back("OUT:FALSE");
		m_logger->log(tokens);
		return false;
	}
	tokens.push_back("OUT:TRUE");
	m_logger->log(tokens);
	return true;
}

void theHandler::SetLight(const t_light& p_light, const t_lightCmd& p_command) {
	std::ostringstream cmd;
	switch(p_light) {
		case RED_LIGHT:		cmd << "red"; break;
		case YELLOW_LIGHT:	cmd << "yel"; break;
		case GREEN_LIGHT:	cmd << "grn"; break;
		case BLUE_LIGHT:	cmd << "blu"; break;
		case ALARM_LIGHT:	cmd << "alm"; break;
		default: return; break;
	}
	cmd << " mle "; // "manlightenable"
	switch(p_command) {
		case LIGHT_OFF: 	cmd << "off"; break;
		case LIGHT_ON: 		cmd << "on"; break;
		case LIGHT_BLINK: 	cmd << "blink"; break;
		default: return; break;
	}
	ctrl().curiWrite(cmd.str());
}
