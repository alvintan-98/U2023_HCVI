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



class theHandler : public curi::plugins::equipment {
private:
	bool m_showDebugInfo;
	std::string m_lotID;
	std::string m_mapID;
	long m_lotNum;
	long m_mapNum;
	bool m_haveLotData;
	bool m_haveMapData;
	bool m_useSoftBin;
	bool m_useFT;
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
		if (!m_haveLotData) {
			if (!ctrl().curiQuery("?BN", m_lotID)) return false;

			long l_scan = 0;
			if (sscanf(m_lotID.c_str(), "%ld", &l_scan) == 1) m_lotNum = l_scan;
			m_haveLotData = true;
		}
		lotID = m_lotID;
		lotNumber = m_lotNum;
		return true;
	}

    bool onLotEnd(const std::string& lotID, long lotNumber) {
		m_lotNum = lotNumber+1; // Just for sanity
		m_haveLotData = false;
		return true;
	}

    bool onMapStart(std::string& mapID, long& mapNumber) {
		if (!m_haveMapData) {
			if (!ctrl().curiQuery("?Wln", m_mapID)) return false;

			long l_scan = 0;
			std::string reply;
			if (ctrl().curiQuery("?W0", reply)) {
				if (sscanf(reply.c_str(), "%ld", &l_scan) == 1) m_mapNum = l_scan;
			}
			m_haveMapData = true;
		}
		mapID = m_mapID;
		mapNumber = m_mapNum;
		return true;
	}

    bool onMapEnd(const std::string& mapID, long mapNumber) {
		m_mapNum = mapNumber+1;  // Just for sanity
		m_haveMapData = false;
		return true;
	}
};

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& cCtrl)
{
    theHandler *handler = new theHandler(cCtrl, "Swift", "1.1");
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
	m_showDebugInfo = false;
	m_lotID = "<No Lot ID>";
	m_mapID = "<No Map ID>";
	m_lotNum = 1;
	m_mapNum = 1;
	m_haveLotData = false;
	m_haveMapData = false;
	m_useSoftBin = false;
	m_bins.resize(1);
	m_bins[0] = 0;
	m_useFT = false;

}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool theHandler::InitEquipment(void)
{
    ctrl().getB("ShowDebugInfo", m_showDebugInfo);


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
	std::string reply("");
	if (!ctrl().curiQuery("?$PCOF", reply)) return false; // maybe we should default to single site....

	size_t l_pos = 0;
	while ((l_pos = reply.find_first_of("NXY", l_pos)) != std::string::npos) reply[l_pos] = ' ';


	std::istringstream l_pcof(reply);

	long idx;
	long nDuts = 1;
	l_pcof >> nDuts;
	if (!nDuts) nDuts = 1;
	long lXoff, lYoff;
	nDuts = ctrl().sitesSupported(nDuts); // sanity check.
	for (idx = 1; idx < nDuts; idx++) {
		if (l_pcof.eof()) return false; // bad pcof string.
		l_pcof >> lXoff;
		if (l_pcof.eof()) return false; // bad pcof string.
		l_pcof >> lYoff;
		ctrl().siteOffset(idx, lXoff, lYoff, 0); // No Z

	}

	m_bins.resize(nDuts);
	for (idx = 0; idx < nDuts; idx++) m_bins[idx] = 0;


	if (ctrl().curiQuery("WS", reply)) { // Set if found, otherwise non fatal.
		
		int l_waferInch = 8;
		if (sscanf(reply.c_str(), "%d", &l_waferInch) == 1) {
			double l_waferSize = ((double) l_waferInch)*(2.54 * 1e4);
			ctrl().setMapSize_uM(l_waferSize);
		}

	}

	if (ctrl().curiQuery("DS", reply)) { // Set if found, otherwise non fatal.
		bool isMetric = true;
		if (reply[0] == 'I') isMetric = false;
		while ((l_pos = reply.find_first_of("XY", l_pos)) != std::string::npos) reply[l_pos] = ' ';

		double l_xSize = 0.0, l_ySize = 0.0;
		if (sscanf(reply.c_str(), "%*c %lf %lf", &l_xSize, &l_ySize) == 2) {
			if (!isMetric) {
				l_xSize *= 25.4; // convert microns? to metric.
				l_ySize *= 25.4; // convert microns? to metric.
			}
			ctrl().mapDieSize(l_xSize, l_ySize);
		}

	}

	// Don't have any doc on how to read wafer flat or origon, so leave as defaults.

    return true;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool theHandler::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
{
    if (activeDuts.size() < 1) return false;

    std::string readVal("");

    if (!ctrl().curiRead(readVal)) return false;

	if      (readVal.compare("BS") == 0) evt = START_LOT;
	else if (readVal.compare("BC") == 0) evt = END_LOT;
	else if (readVal.compare("BA") == 0) evt = START_MAP; // Not in doc, assuming from EG, not needed per say
	else if (readVal.compare("PC") == 0) evt = END_MAP;
	else if (readVal[0] == 'T') { // One of "TS", "TF", "TA", "TR", all have the same effect here.
		if (readVal[1] == 'D') m_useFT = true;
		else if (readVal[1] == 'S') m_useFT = false;
		// else leave in the mode it was already in.
		size_t xPos, yPos, dPos;
		long xVal, yVal;
		unsigned long dVal;
		std::string tmpStr("");
		try {

			xPos = readVal.find("X");
			yPos = readVal.find("Y");
			dPos = readVal.find("D");

			xPos++; // Go past X, check if we have ',', if so, go past that also.
			if (readVal[xPos] == ',') xPos++;
			tmpStr = readVal.substr(xPos, (yPos-xPos));
			sscanf(tmpStr.c_str(), "%ld", &xVal);
		
			xPos++; // Go past Y, check if we have ',', if so, go past that also.
			if (readVal[yPos] == ',') yPos++;
			tmpStr = readVal.substr(yPos, (dPos-yPos));
			sscanf(tmpStr.c_str(), "%ld", &yVal);
		
			dPos++; // Go past D, check if we have ',', if so, go past that also.
			if (readVal[dPos] == ',') dPos++;
			tmpStr = readVal.substr(dPos);
			sscanf(tmpStr.c_str(), "%ld", &dVal);
		

			ctrl().mapSiteCoOrds(xVal, yVal); // Set the co-ords
			// Now check for active sites out of dVal.

			i2iMap::iterator dutIter;
			unsigned long mask = 0x01;
		    for (dutIter = activeDuts.begin(); dutIter != activeDuts.end(); dutIter++, mask <<= 1) {
				if (mask & dVal) {
					dutIter->second = 1; // Set active
					evt = START_DEVICE;
				}
			}
			for (size_t idx = 0; idx < m_bins.size(); idx++) m_bins[idx] = 0;

		} catch (...) {} // Allows above string postions to throw errors if out of bounds.

	}
	
    return (START_DEVICE == evt);
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool theHandler::BinOut(const binInfoArray& binMap)
{
   if (binMap.size() < 1) return false;

	bool ok = false;

    binInfoArray::const_iterator iter;
    for (iter = binMap.begin(); iter != binMap.end(); iter++) {
        try {
			m_bins[iter->second.siteNumber] = (m_useSoftBin ? iter->second.softBin: iter->second.hardBin);
		} catch (...) { ok = false; }
	}

    std::ostringstream l_writeBuffer;
    if (m_useFT) l_writeBuffer << "FT";
    else l_writeBuffer << "ET";

    for (long idx = 0; idx < ctrl().sitesSupported(); idx++) {
		if (idx) l_writeBuffer << ",";
		l_writeBuffer << m_bins[idx];
	}


    return ctrl().curiWrite(l_writeBuffer.str());
}

