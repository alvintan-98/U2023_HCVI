/*!
 * \addtogroup eg4090Driver eg4090
 * \ingroup curiEquipModules
 *
 * \section curieg4090Driver eg4090 Module
 *
 * This driver is a simplified subset of the \ref EG_40xxDriver focussed
 * for use on the EG4090 prober.
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH>Communication Layer<TH>Mapping
 * <TR><TD>\ref curiNiGpibComms <TD>Yes
 * </TABLE><br>
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">eg4090 Specific Settings
 * <TR><TH>Setting Token<th>Type</th><TH>Default Value<TH>Description
 * <tr><td>Get LotID</td>                 <td>string</td><td>""</td><td>Command to send to the prober to read the lot ID.</td></tr>
 * <tr><td>Get MapID</td>                 <td>string</td><td>""</td><td>Command to send to the prober to read the map ID or wafer scribe. If the "?W0" map ID command is substituted here, then the "?W0" command is only sent once, and the Lot ID is set to the value read for the map ID.</td></tr>
 * <tr><td>Get MapNumber</td>             <td>string</td><td>""</td><td>Command to send to the prober to read the map number.</td></tr>
 * <tr><td>SP2 is Center Die</td>         <td>bool</td><td>FALSE</td><td>If true, put the results of SP2 into xCenter and yCenter.  </td></tr>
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
 * <tr><td>xCenter</td><td>string</td><td></td></tr>
 * <tr><td>yCenter</td><td>string</td><td></td></tr>
 * </TABLE>
 *
 * \par Example Configuration File Entries
 *
 * \code
    <Equipment EquipmentName="EG4090 GPIB"  Library="eg4090" MappingEquipment="TRUE">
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
   \endcode
 *
 */
 
// Copyright (c) 2013, LTX-Credence Corporation
// Copyright (c) 2009, 2013 LTX-Credence Corporation
// 
//  eg4090.cpp :
//    Supports the eg4090 protocol
//
//

#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>
#include <cmos_curi_barcode.h>
#include <sstream>

#include "curi_logging.h"
using namespace curi;

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

class theHandler : public curi::plugins::equipment {
private:
	std::string m_mapID;
	bool m_spoll_only_reached;
	Logger *m_logger;
        bool m_useMapIDAsLotID;
public:
	theHandler(curi::plugins::equipment_controller& cCtrl,
		const std::string& name,
		const std::string& rev);

	~theHandler();

	bool InitEquipment(void);
	bool StartAutoTest(void);
	bool GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt);
	bool BinOut(const binInfoArray& binMap);


	bool onLotEnd(const std::string& lotID, CURI_LONG lotNumber) {
		m_mapID = "";
		return true;
	}

	bool onLotStart(std::string& lotID, CURI_LONG& lotNumber) {
		std::string reply("");
		std::string scribe("");

                if (m_useMapIDAsLotID){
                    if (m_mapID.length()) { // allow copying of WBI info
                        lotID = m_mapID;
                    } else {
                        std::string getMapIDCmd("?W0");
                        if (!ctrl().getS("Get MapID", getMapIDCmd)) getMapIDCmd="?W0";
                        ctrl().curiQuery(getMapIDCmd, lotID);
                    }
                } else {
                    std::string getLotIDCmd("?W2");
                    if (!ctrl().getS("Get LotID", getLotIDCmd)) getLotIDCmd = "?W2";
                    ctrl().curiQuery(getLotIDCmd, lotID); 
                }
		return true;
	}

	bool onMapEnd(const std::string& mapID, CURI_LONG mapNumber) {
		m_mapID = "";
		return true;
	}

	bool onMapStart(std::string& mapID, CURI_LONG& mapNumber) {
		std::string reply("");
		std::string scribe("");

		if (m_mapID.length()) { // allow copying of WBI info
			mapID = m_mapID;
			m_mapID = "";
		}
		else {
			std::string getMapIdCmd("?W0");
			if (!ctrl().getS("Get MapID", getMapIdCmd)) getMapIdCmd="?W0";
			ctrl().curiQuery(getMapIdCmd, mapID);
			if (_STRNICMP_("?W0", getMapIdCmd.c_str()) == 0) {
                            scribe = mapID;
                        }
		}

                if (m_useMapIDAsLotID){
                    ctrl().setS("equipLotID", mapID);
                }

		std::string getMapNumCmd("?W3");
		if (!ctrl().getS("Get MapNumber", getMapNumCmd)) getMapNumCmd="?W3";

		ctrl().curiQuery(getMapNumCmd, reply);
		int32_t tempMapNumber = 0;
		sscanf(reply.c_str(), "%d", &tempMapNumber);
		mapNumber = tempMapNumber;

		if (!scribe.length()) {
			ctrl().curiQuery("?W0", scribe);
		}

		ctrl().setS("Wafer Scribe", scribe);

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

private:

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

	void adjust_filter(const InterfaceControlEvent initialized) {
		if (!m_spoll_only_reached) {
			bool spoll_state(initialized == START_DEVICE);
			if (spoll_state) {
				m_spoll_only_reached = spoll_state;
				const std::string spoll_string(spoll_state?"true":"false");
				// send spoll only
				ctrl().setCommunicationSettings("GPIB_SPOLL_ONLY", spoll_string);
			}
		}
		return;
	}
};

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& ctrl) 
{
	theHandler *handler = new theHandler(ctrl, "eg4090", "1.01");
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
	m_mapID = "";
    m_spoll_only_reached = false;

	std::string equipment_name("");
	bool logging_enabled(false);
	cCtrl.getB("CURI Logging", logging_enabled);
	cCtrl.getS("Validated Equipment Name", equipment_name);
	m_logger = new Logger(logging_enabled, equipment_name);
        m_useMapIDAsLotID = false;

}

theHandler::~theHandler() {
	if (m_logger != NULL) {
		delete m_logger;
	}
}

//////////////////////////////////////////////////////////////////////////

bool theHandler::InitEquipment(void)
{
	Tokens tokens;
	CURI_LONG value = 1;
	ctrl().getL("Sites Supported", value);
	ctrl().sitesSupported(value);
	m_mapID = "";
	ctrl().setEquipCallback("EQUIP_CMDS_FILTER", (void*)IsUnsolicitedCommand);
        ctrl().getB("Use Map ID as Lot ID", m_useMapIDAsLotID);
	tokens.push_back("OUT:TRUE");
	m_logger->log(tokens);
	return true;
}
//////////////////////////////////////////////////////////////////////////


bool theHandler::StartAutoTest(void)
{
	// This is called each time the start button on front panel is pressed.
	Tokens tokens;

        static bool l_UseRemoteSet = false;
        if(ctrl().getB("Use Remote Start", l_UseRemoteSet)){
            if(l_UseRemoteSet){
                std::string errStr("Use Remote Start is not supported by this driver.\n");
                errStr += "Disable the setting by making it a comment or set it to false.";
                ctrl().sendCuriMessage("ERROR",errStr);
           }
        }

	bool ok = true;

	if(ok) 
		ok = ctrl().curiWrite("SM15M0000100001010");
	if(ok) 
		ok = ctrl().curiWrite("SM78W1D0");
	if(ok) 
		ok = ctrl().curiWrite("WME1");

	if(ok) {
		std::string reply("");
		ctrl().mapSubstrateType(SUBSTRATETYPE_WAFER);
		if ((ok = ctrl().curiQuery("$?PCOF", reply))) {
			std::istringstream pcofData(removeChars(reply));
			#if (defined(WINDOWS_CURI))
			int idx = 0, xOff = 0, yOff = 0, n = 0;
			#else
			int32_t idx = 0, xOff = 0, yOff = 0, n = 0;
			#endif
			pcofData >> n;
			ctrl().sitesSupported(n);
			for (idx = 0; idx < n; idx++) {
				pcofData >> xOff;
				pcofData >> yOff;
				int32_t tempXoff = xOff, tempYoff = yOff;	
				ctrl().siteOffset(idx, tempXoff, tempYoff);
			}
		}

		// Wafer Origin
		int val = 0;
		ctrl().mapOriginPosition(90.0);  // default  TOP_LEFT
		if ((ok = ctrl().curiQuery("?SM11", reply))) {
			sscanf(reply.c_str(), "SM11Q%d", &val);
			switch ( val ) {
				case 1: ctrl().mapOriginPosition(90.0);  // TOP_LEFT
					break;
				case 2: ctrl().mapOriginPosition(270.0); // BOTTOM_RIGHT
					break;
				case 3: ctrl().mapOriginPosition(0.0); // BOTTOM_LEFT
					break;
				case 4: ctrl().mapOriginPosition(180.0); // TOP_RIGHT
					break;
				default : ctrl().mapOriginPosition(90.0);  // TOP_LEFT
			}
		}
		// Wafer Orientation/flat
		if ((ok = ctrl().curiQuery("?SM3", reply))) {
			sscanf(reply.c_str(), "SM3F%d", &val);
			ctrl().mapFlatPosition(val);
		}

		// Wafer size
		double waferSize = 0;
		if (!(ok = ctrl().curiQuery("?SP4", reply))) {
			waferSize = 8; // default
		}
		else {
			sscanf(reply.c_str(), "SP4D%d", &val);
			val = (int)(val / 2.5);
			if ((val > 125) || (val < 40)) waferSize = 0;
			else if (val > 119)            waferSize = 12;
			else if (val > 109)            waferSize = 11;
			else if (val >  99)            waferSize = 10;
			else if (val >  89)            waferSize = 9;
			else if (val >  79)            waferSize = 8;
			else if (val >  59)            waferSize = 6;
			else if (val >  49)            waferSize = 5;
			else if (val >  44)            waferSize = 4.5;
			else                           waferSize = 4;
		}
		ctrl().setMapSize_uM(waferSize * 2.54 * 1e4 );

		// Waver die size X/Y
		if ((ok = ctrl().curiQuery("*?SP29", reply))) {
			int xSize = 0, ySize = 0;
			const char *b = strrchr(reply.c_str(), 'X');
			sscanf(b, "X%dY%d", &xSize, &ySize); // Returns size in microns
			if ((xSize < 3) || (ySize < 3)) {
				double xX, yY;
				sscanf(b, "X%lfY%lf", &xX, &yY); // Returns size in microns
				xX *= 25.4;
				yY *= 25.4;
				if ((xX > 2) && (yY > 2)) ctrl().mapDieSize((int) xX, (int) yY);
			}
			else ctrl().mapDieSize((int)(xSize*25.4), (int)(ySize*25.4));
		}
	}

	// set the Robot ID if available.
	std::string l_reply("");
	std::string l_cmd("");
	if (ctrl().getS("RobotIDCommand", l_cmd)) {
	    ctrl().curiQuery(l_cmd, l_reply);
	    ctrl().setS("RobotID", l_reply);
	}

	tokens.push_back(std::string("OUT:") + (ok ? "TRUE":"FALSE"));
	m_logger->log(tokens);
	return ok;
}


//////////////////////////////////////////////////////////////////////////

bool theHandler::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
{
	Tokens tokens;
	std::string proberData("");

	if (!ctrl().curiRead(proberData)) {
		tokens.push_back("read failed");
		tokens.push_back("OUT:FALSE");
		m_logger->log(tokens);
		return false;
	}

	bool haveDevices = false;
	int testActive = 0;
	if      (_STRNICMP_("T", proberData.c_str()) == 0) {
		bool testFirst = false;
		testActive = 1; // 1 - Test
		if (_STRNICMP_("TA", proberData.c_str()) == 0) {
			//  testActive = 2; // 2 - Retest
		}
		else if (_STRNICMP_("TF", proberData.c_str()) == 0) {  // Start of Wafer
			testFirst = true;
		}

		std::istringstream testData(removeChars(proberData));
		#if (defined(WINDOWS_CURI))
	        int firstX = 0, firstY = 0;
		#else
		int32_t firstX = 0, firstY = 0;
		#endif
		testData >> firstX;
		testData >> firstY;
		ctrl().mapSiteCoOrds(firstX, firstY);

		int idx = 0;
		int k = (ctrl().sitesSupported()/32)+1; // Number of times to run the mask
		#if (defined(WINDOWS_CURI))
		unsigned int currentBlock = 0;
		#else
		uint32_t currentBlock = 0;
		#endif
		uint32_t currentSite = 0, maskPosition = 0, mask = 0x01;
                std::vector<uint32_t> l_allSites;
		for (idx = 0, currentSite = 0; idx < k; idx++) {
			currentBlock = 0;
			testData >> currentBlock;
			for (maskPosition = 0, mask = 0x01; maskPosition < 32; mask <<=1, maskPosition++, currentSite++) {
				if (currentBlock & mask) {
					activeDuts[currentSite] = testActive;
					haveDevices = true;
                                        l_allSites.push_back(currentSite);
				}
			}
		}
		if (haveDevices) {
                        getBarcodeHelper().process2DID(l_allSites);
			evt = START_DEVICE;
			if (testFirst) evt = START_MAP;
		}
	}
	else if (_STRNICMP_("WBI", proberData.c_str()) == 0) {
		m_mapID = proberData.substr(3);
		// CFB - 20131025
		// On SW eng advise (and based on GPIB behavior observation), 
		// consider the WBI as a START_MAP event rather than a START_LOT event.
		// evt = START_LOT;  // CFB - 20131025 - Commented out
		evt = START_MAP;  // CFB - 20131025 - Changed this
		// CFB - 20131025 - END
	}
	else if (_STRNICMP_("PC", proberData.c_str()) == 0) {
		evt = END_MAP;
		if (proberData.length() > 2) {
			std::istringstream pcData(removeChars(proberData));
			#if (defined(WINDOWS_CURI))
			int eachData = 0;
			#else
			int32_t eachData = 0;
			#endif
			pcData >> eachData; // P<>
			pcData >> eachData; // L<>
			if (!eachData) evt = END_LOT;
		}
	}

	/* If we get as far as here, then the message read has no meaning */
	adjust_filter(evt);

	tokens.push_back(std::string("OUT:") + (haveDevices ? "TRUE":"FALSE"));
	m_logger->log(tokens);
	return (haveDevices);
}

//////////////////////////////////////////////////////////////////////////

bool theHandler::BinOut(const binInfoArray& binMap)
{
	Tokens tokens;

	binInfoArray::const_iterator iter;

	std::vector<int32_t> allSiteBins(ctrl().sitesSupported(), 0);

	for (iter = binMap.begin(); iter != binMap.end(); iter++) {
		allSiteBins[iter->second.siteNumber] = iter->second.softBin;
	}

	std::ostringstream writeBuffer;
	writeBuffer << "ET";

	for (size_t idx = 0; idx < allSiteBins.size(); idx++) {
		if (idx) writeBuffer << ",";
		writeBuffer << allSiteBins[idx];
	}

	const bool returnValue(ctrl().curiWrite(writeBuffer.str()));

	if (returnValue == false) tokens.push_back("write failed");
	tokens.push_back(std::string("OUT:") + (returnValue ? "TRUE":"FALSE"));
	m_logger->log(tokens);
	return returnValue;
}
