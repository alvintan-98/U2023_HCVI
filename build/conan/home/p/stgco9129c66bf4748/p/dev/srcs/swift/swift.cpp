/*!
 * \addtogroup swiftDriver swift
 * \ingroup curiEquipModules
 *
 * \section curiswiftDriver swift Module 
 *   -----------------------------------------------------------------
 *   Version: 2.11: Hex site value instead integer
 *   Version: 2.12: Autostart modified (?ID only) / BIN0 for inactive site / MapID as VisualATE LotID
 *                     variable "Site Code Mode" ->  HEX / BCD
 *   Version: 2.13: variable "Use Soft Bin" ->  true/false ; "Bin Code Mode" -> HEX / BCD
 *   Version: 2.14: variable "Site Code Mode" ->  MSB first or LSB first (4 sites: ,1 -> site 4 active (MSB_FIRST) or site 1 active (LSB_FIRST)
 *   Version: 2.15: Fix issue with multisite binning and multisite coords
 *   -----------------------------------------------------------------
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH>Communication Layer<TH>Mapping
 * <TR><TD>\ref curiSerialComms <TD>Yes
 * </TABLE><br>
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">swift Specific Settings
 * <TR><TH>Setting Token<th>Type</th><TH>Default Value<TH colspan="2">Description
 * <tr><td>ShowDebugInfo</td><td>bool</td><td>FALSE</td><td>Extra debug info is issued to stdout</td></tr>
 * </TABLE>
 *
 * \sa \ref curiAllEquipSettings
 *
 * \par Example Configuration File Entry
 *
 * \code
    <Equipment EquipmentName="Swift"  Library="swift"  MappingEquipment="TRUE">
        <CommunicationsList>
            <RS232_IF>
                <Settings>
                    <!-- stringSetting token="Port" value="COM2"/ -->
                    <stringSetting token="BAUD" value="19200"/>
                    <stringSetting token="Termination" value="\n"/>
                    <!-- boolSetting token="RTS CTS" value="TRUE"/ -->
                    <!-- boolSetting token="STX ETX" value="TRUE"/ -->
                    <!-- stringSetting token="Timeout" value="100"/ -->
                    <stringSetting token="Read Before Write" value=">"/>
                    <boolSetting token="Block First Write" value="FALSE"/>
                </Settings>
            </RS232_IF>
        </CommunicationsList>
        <Settings>
            <ErrorHardBin> 0</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <boolSetting token="Equipment Sets Lot ID" value="TRUE"/>
            <boolSetting token="Equipment Sets Map ID" value="TRUE"/>
        </Settings>
    </Equipment>
 * \endcode
 *
 */
/*!
 * \file swift.cpp
 *
 * \copyright 2008, LTX-Credence Corporation, ISG
 *
 */


#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>
#include <cmos_PrecisionTimer.h>
#include <sstream>
#include <iostream>
#include <cmos_curi_barcode.h>

#define SITE_BCD  1 //multi site indication as '15'
#define SITE_HEX  2 //multi site indication as 'F'
#define BIN_BCD  1 //multi site indication as '15'
#define BIN_HEX  2 //multi site indication as 'F'
#define LSB_FIRST 1 //multi site indication as '3' -> site 1 & site 2
#define MSB_FIRST 2 //multi site indication as '3' -> site 4 & site 3 (quad site)


class theHandler : public curi::plugins::equipment {
private:
	bool m_showDebugInfo;
	std::string m_lotID;
	std::string m_mapID;
	long m_lotNum;
	long m_mapNum;
	bool m_haveLotData;
	bool m_haveMapData;
//	bool m_useSoftBin;
	bool m_useFT;
	bool m_softBin;
	bool m_newWafer;
	long m_SiteCode;
	long m_SiteCodeOrder;
	long m_BinCode;
	SUBSTRATE_TYPE m_substratetype;

	std::vector<long> m_bins;
public:
    theHandler(curi::plugins::equipment_controller& cCtrl,
               const std::string& name,
               const std::string& rev);

    bool InitEquipment(void);
    bool ShutdownEquipment(void);
    bool StartAutoTest(void);
    bool GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt);
    bool BinOut(const binInfoArray& binMap);

    bool onLotStart(std::string& lotID, long& lotNumber) {

        if (m_showDebugInfo) std::cout << "In OnLotStart" << std::endl;
 /*       
		if (!m_haveLotData) {
			if (!ctrl().curiQuery("?BN", m_lotID)) return false;

			long l_scan = 0;
			if (sscanf(m_lotID.c_str(), "%ld", &l_scan) == 1) m_lotNum = l_scan;
			m_haveLotData = true;
		}
*/
 /*
		bool ok = true;
		ok = ctrl().curiWrite("?ID");		//ID?
		if (m_showDebugInfo) std::cout << "In LotSTART - Write - " << (ok ? "Success" : "Fail") << std::endl;

		lotID = m_lotID;
		lotNumber = m_lotNum;
*/

		return true;
	}

    bool onLotEnd(const std::string& lotID, long lotNumber) {
		m_lotNum = lotNumber+1; // Just for sanity
		m_haveLotData = false;
		return true;
	}

    bool onMapStart(std::string& mapID, long& mapNumber) {

		if (m_showDebugInfo) std::cout << "In OnMapStart" << std::endl;
/*
		if (!m_haveMapData) {
			if (!ctrl().curiQuery("?Wln", m_mapID)) return false;

			long l_scan = 0;
			std::string reply;
			if (ctrl().curiQuery("?W0", reply)) {
				if (sscanf(reply.c_str(), "%ld", &l_scan) == 1) m_mapNum = l_scan;
			}
			m_haveMapData = true;
		}
*/
		mapID = m_mapID;   //VisualATE LotID 
		mapNumber = m_mapNum;

		return true;
	}

    bool onMapEnd(const std::string& mapID, long mapNumber) {

		if (m_showDebugInfo) std::cout << "In OnMapEnd" << std::endl;

		m_mapNum = mapNumber+1;  // Just for sanity
		m_haveMapData = false;

		m_newWafer = true;  //run StartAutoTest() at next wafer

		return true;
	}
};

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& cCtrl)
{
    theHandler *handler = new theHandler(cCtrl, "Swift", "2.15");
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
    driverID(name);
    driverRevision(rev);
	if (m_showDebugInfo) std::cout << "Driver selected: " << name.c_str()
									<< "Rev: " << rev.c_str() << std::endl;

	m_showDebugInfo = false;
	m_lotID = "<No Lot ID>";
	m_mapID = "<No Map ID>";
	m_lotNum = 1;
	m_mapNum = 1;
	m_haveLotData = false;
	m_haveMapData = false;
//	m_useSoftBin = false;
    m_softBin = false;		
	m_bins.resize(1);
	m_bins[0] = 0;
	m_useFT = false;
	m_SiteCode = SITE_BCD;  //BCD or HEX
	m_BinCode = BIN_BCD;	//BCD or HEX
	m_SiteCodeOrder = MSB_FIRST; //or LSB_FIRST
	m_substratetype = SUBSTRATETYPE_WAFER;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool theHandler::InitEquipment(void)
{
    ctrl().getB("ShowDebugInfo", m_showDebugInfo);

    // Get the number of sites from the configuration
    // siteCheck will reset it as needed
    CURI_LONG l_nSites = 16;
    if (ctrl().getL("Sites Supported", l_nSites))
		ctrl().sitesSupported(l_nSites);

    std::string s_SiteCode= "";
	ctrl().getS("Site Code Mode", s_SiteCode);
	if (s_SiteCode.compare("HEX") == 0) {
		m_SiteCode = SITE_HEX;
		if (m_showDebugInfo) std::cout << "Site Code Mode: HEX" << std::endl;
	} else  //SITE_BCD;
        if (m_showDebugInfo) std::cout << "Site Code Mode: BCD" << std::endl;

    std::string s_SiteCodeOrder= "";
	ctrl().getS("Site Code Order", s_SiteCodeOrder);
	if (s_SiteCode.compare("LSB_FIRST") == 0) {
		m_SiteCodeOrder = LSB_FIRST;
		if (m_showDebugInfo) std::cout << "Site Code Order: LSB_FIRST" << std::endl;
	} else  //MSB_FIRST;
        if (m_showDebugInfo) std::cout << "Site Code Order: MSB_FIRST" << std::endl;

    std::string s_BinCode= "";
	ctrl().getS("Bin Code Mode", s_BinCode);
	if (s_BinCode.compare("HEX") == 0) {
		m_BinCode = BIN_HEX;	// BIN_HEX
		if (m_showDebugInfo) std::cout << "Bin Code Mode: HEX" << std::endl;
	} else						// BIN_BCD;
        if (m_showDebugInfo) std::cout << "Bin Code Mode: BCD" << std::endl;

//    m_softBin = false;		
    bool b_SoftBin;
	ctrl().getB("Use Soft Bin", b_SoftBin);
	if (b_SoftBin) {
		m_softBin = true;
		if (m_showDebugInfo) std::cout << "SW Bins used" << std::endl;
	} else  //HW BINS in use;
        if (m_showDebugInfo) std::cout << "HW Bins used" << std::endl;

	m_newWafer = false;  //run StartAutoTest() not at first wafer

    return true;
}

bool theHandler::ShutdownEquipment(void)
{
    return true;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool theHandler::StartAutoTest(void)
{
    if (m_showDebugInfo) std::cout << "In StartAutoTest" << std::endl;

	bool ok = true;
	ok = ctrl().curiWrite("?ID");		//ID?
	if (m_showDebugInfo) std::cout << "In START - Write - " << (ok ? "Success" : "Fail") << std::endl;

	ctrl().mapSubstrateType(m_substratetype);

	m_haveLotData = true;
	m_newWafer = false;  //run StartAutoTest() only once for first wafer

	return true;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool theHandler::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
{
//	if ((m_showDebugInfo) && (activeDuts.size() > 0))
//		std::cout << "Active Duts:" << activeDuts.size() << std::endl;
	std::string tmpStr("");

//    if (activeDuts.size() < 1) return false;
	activeDuts.clear();

//	if (m_showDebugInfo) std::cout << "In GetSitesReady\n" << std::endl;
	if (m_newWafer) StartAutoTest();

    std::string readVal("");
    if (!ctrl().curiRead(readVal)) return false;

//	if      (readVal.compare("BS") == 0) evt = START_LOT;
//	else if (readVal.compare("BC") == 0) evt = END_LOT;
//	else if (readVal.compare("BA") == 0) evt = START_MAP; // Not in doc, assuming from EG, not needed per say
//	else if (readVal.compare("PC") == 0) evt = END_MAP;

	else if (readVal[0] == 'P') { // 
		if (readVal[1] == 'F') { // PFM
			std::string PFMstationID("");						//PFM
			PFMstationID = readVal;
			if (m_showDebugInfo) std::cout << "PFMstationID: " << PFMstationID << std::endl;
		} else if (readVal[1] == 'N') { // PN
			std::string ProductName("");					
			ProductName = readVal;
			if (m_showDebugInfo) std::cout << "ProductName: " << ProductName << std::endl;
		} else if (readVal[1] == 'C') { // PC
			evt = END_MAP;
			if (m_showDebugInfo) std::cout << "PC received" << std::endl;
		}
	}
	else if (readVal[0] == 'E') { // EY
		std::string EstimateYield("");						//EY
		EstimateYield = readVal;
		if (m_showDebugInfo) std::cout << "EstimateYield: " << EstimateYield << std::endl;
	}
	else if (readVal[0] == 'B') { // BN
		tmpStr = readVal.substr(3,readVal.length()); //snip BN plus BLANK
		m_lotID = tmpStr.c_str();
		m_mapID = m_lotID;  // it's a prober
		if (m_showDebugInfo) std::cout << "LotID: " << m_lotID << std::endl;
	}
	else if (readVal[0] == 'W') { // WN
		tmpStr = readVal.substr(3,readVal.length()); //snip WN plus BLANK
		long l_scan = 0;
		if (sscanf(tmpStr.c_str(), "%ld", &l_scan) == 1) m_mapNum = l_scan;
		if (m_showDebugInfo) std::cout << "MapNum: " << m_mapNum << std::endl;
		m_mapID += "_";
		m_mapID += tmpStr.c_str();
		if (m_showDebugInfo) std::cout << "MapID: " << m_mapID << std::endl;
	}
	else if (readVal[0] == 'O') { // ON
		std::string OperatorName("");						//ON
		OperatorName = readVal;
		if (m_showDebugInfo) std::cout << "OperatorName: " << OperatorName << std::endl;
	}
	else if (readVal[0] == 'T') { // One of "TS", "TF", "TA", "TR", all have the same effect here.
		if (readVal[1] == 'D') m_useFT = true;
		else if (readVal[1] == 'S') m_useFT = false;
		// else leave in the mode it was already in.
		if (m_showDebugInfo) std::cout << "TS received" << std::endl;

		size_t xPos, yPos, dPos;
		long xVal, yVal;
		long dVal;
		unsigned int hexVal;
		std::string tmpStr("");
		try {

			xPos = readVal.find("X");
			yPos = readVal.find("Y");

			xPos++; // Go past X, check if we have ',', if so, go past that also.
			if (readVal[xPos] == ',') xPos++;
			tmpStr = readVal.substr(xPos, (yPos-xPos));
			sscanf(tmpStr.c_str(), "%ld", &xVal);
		
			yPos++; // Go past Y, check if we have ',', if so, go past that also.
			if (readVal[yPos] == ',') yPos++;
			tmpStr = readVal.substr(yPos);
			dPos = tmpStr.find(",")+yPos+1;  // position of SITE
			tmpStr = readVal.substr(yPos, (dPos-yPos));
			sscanf(tmpStr.c_str(), "%ld", &yVal);
		
			// after',', site info
			tmpStr = readVal.substr(dPos);
			if (m_SiteCode == SITE_BCD)		// SITE_BCD  
				sscanf(tmpStr.c_str(), "%ld", &dVal); //sites in binaer value : 249 means 11111001, LSB right, site 2 & 3 disabled
			else							// SITE_HEX  
				sscanf(tmpStr.c_str(), "%x", &hexVal);  //sites in hex value : F9 means 11111001, LSB lowest, site 2 & 3 disabled
		} catch (...) {} // Allows above string postions to throw errors if out of bounds.

		// Now check for active sites out of dVal.
		unsigned long mask = 0x01;
/*
		i2iMap::iterator dutIter;

		for (dutIter = activeDuts.begin(); dutIter != activeDuts.end(); dutIter++, mask <<= 1) {
				if (mask & dVal) {
					dutIter->second = 1; // Set active
					evt = START_DEVICE;
		if (m_showDebugInfo) std::cout << "TS received START DEVICE\n" << std::endl;
				}
			}
*/
		long nSites = ctrl().sitesSupported();

		//set multisite coordinates according the algorithm
		if (m_showDebugInfo) std::cout << "COORD Set: X" << xVal << " Y" << yVal << std::endl;
		if (nSites>0) ctrl().siteOffset(0, 0, 0,0);  //No Z - site1
		if (nSites>1) ctrl().siteOffset(1, 1, 0,0);  //No Z - site2
		if (nSites>2) ctrl().siteOffset(2, 2, 0,0);  //No Z - site3
		if (nSites>3) ctrl().siteOffset(3, 3, 0,0);  //No Z - site4
		ctrl().mapSiteCoOrds(0,xVal, yVal,0); // Set the co-ords for SITE1

		//show Test Start received
		if (m_showDebugInfo) {
			if (m_SiteCode == SITE_BCD) {
				std::cout << "TS received (SITES SUPPORTED=" << nSites << 
							" / SITES ACTIVE=" << tmpStr.c_str()<< " (" << 
							((m_SiteCodeOrder == LSB_FIRST) ? "LSB_FIRST" : "MSB_FIRST") << ")" 
							<< std::endl;
			}
			else {
				std::cout << "TS received (SITES SUPPORTED=" << nSites << 
						" / SITES ACTIVE=0x" << tmpStr.c_str()<< " (" << dVal << "), " <<
						((m_SiteCodeOrder == LSB_FIRST) ? "LSB_FIRST" : "MSB_FIRST")  
						<< std::endl;
			}
		}
		std::vector<uint32_t> l_allSites;	
		if (m_SiteCodeOrder == LSB_FIRST) {  // LSB_FIRST 	
			for (int32_t l_site = 0; l_site < nSites; l_site++, mask <<= 1) 
			{
				if (mask & dVal) {
					activeDuts[l_site] = 1; //active this site (activeDuts is ZERO based)
					l_allSites.push_back(l_site);
					evt = START_DEVICE;
					if (m_showDebugInfo) std::cout << "TS received START DEVICE (SITE" << l_site+1 << ")" << std::endl;
				}
			}
		} else // MSB_FIRST 			
		{
			for (uint32_t l_site = nSites-1; l_site >=0; l_site--, mask <<= 1) 
			{
				if (mask & dVal) {
					activeDuts[l_site] = 1; //active this site (activeDuts is ZERO based)
					l_allSites.push_back(l_site);
					evt = START_DEVICE;
					if (m_showDebugInfo) std::cout << "TS received START DEVICE (SITE" << l_site+1 << ")" << std::endl;
				}
			}
		}
        
		if (evt == START_DEVICE) getBarcodeHelper().process2DID(l_allSites);

		for (size_t idx = 0; idx < m_bins.size(); idx++) m_bins[idx] = 0;

		if (m_showDebugInfo) std::cout << "TS received END" << std::endl;
	}
	bool ok = ((START_DEVICE == evt) || (END_MAP == evt));

    return  ok;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool theHandler::BinOut(const binInfoArray& binMap)
{
   if (m_showDebugInfo) std::cout << "In BinOut" << std::endl;

  // if (binMap.size() < 1) return false;

   if (!ctrl().clearAllComms()) return false;		//Clear all Send

	bool ok = false;

	std::string l_writeBuffer("ET");

	long nSites = 1;  // binMap contains only active sites, nSites count all sites up to last active site
	binInfoArray::const_iterator binIter;
    for (binIter = binMap.begin(); binIter != binMap.end(); binIter++,nSites++) {
			long bin = (m_softBin ? binIter->second.softBin : binIter->second.hardBin);
			unsigned int hexbin = (m_softBin ? binIter->second.softBin : binIter->second.hardBin);
			long sn = binIter->second.siteNumber+1;
			if (nSites > 1) l_writeBuffer += ",";
			while (nSites != sn)  //any sites inactive? 
			{
				if (m_showDebugInfo) std::cout << "Site" << nSites << "- Inactive" << std::endl;
				l_writeBuffer += "0,"; //inactive set to "0"?
				nSites++;
			}
			char s_tmpStr[20];
//			std::string tmpStr("");

			if (m_BinCode == BIN_BCD)		// BIN_BCD  
				sprintf(s_tmpStr, "%ld", bin); //BIN in binaer value : 12 means 12
			else							// BIN_HEX  
				sprintf(s_tmpStr, "%x", hexbin);  //BIN in hex value : C means 12

			if (m_showDebugInfo) std::cout << "Site" << sn << "- BIN" <<  s_tmpStr << "(TEST - " <<
								(TEST_PASS ? "PASS)" : "FAIL)") << std::endl;					

//			l_writeBuffer += (char)(bin+48);  //BCD only
//			l_writeBuffer += tmpStr.c_str();
			l_writeBuffer += s_tmpStr;
	}

	//fix, in case only site 1 was active and site2,3,4 inactive (BinIter contains only active sites!)
	while (nSites <= ctrl().sitesSupported())
	{
		if (m_showDebugInfo) std::cout << "Site" << nSites << "- Inactive" << std::endl;
		l_writeBuffer += ",0"; //inactive set to "0" or keep blank
		nSites++;
	}


	if (m_showDebugInfo) std::cout << "In BinOut - Write:" << l_writeBuffer.c_str() << std::endl;
    ok = ctrl().curiWrite(l_writeBuffer.c_str());
	if (m_showDebugInfo) std::cout << "In BinOut - Write - " << (ok ? "Success" : "Fail") << std::endl;

	return ok;

}

