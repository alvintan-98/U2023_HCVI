/*!
 * \file simulator.cpp
 *
 * \copyright 2006, Credence Systems Corporation, ISG Applications
 *
 *
 */

// #define SHOW_DEBUG_BINNING

#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>
#include <cmos_PrecisionTimer.h>
#include <iostream>
#include <math.h>

#define CHUCK_DOWN 0
#define CHUCK_UP   1




class theHandler : public curi::plugins::equipment {
private:
    int m_chuck_stat;
	std::vector<unsigned long> m_waferNumbers;
	long m_wafersPerLot;
	bool m_randomWafers;
    long m_lotNumber;
	std::string m_lotName;


    double m_waferSize;

    int    m_curX;
    int    m_curY;
    int    m_xOffset;
    int    m_yOffset;
    int    m_xStep;
    int    m_yStep;
    double m_xSize;
    double m_ySize;

    int    m_nSites;
	int		m_deviceCountTested;
    bool m_showSiteInfo;
    bool m_showDebugInfo;
	int m_simulateTimeMS;
	int m_simulateEndOfLotCountLimit;
    cmos_PrecisionTimer m_endLotTestTimer;
    cmos_PrecisionTimer m_indexSimTimer;
	bool m_simulateDelayedEndLot;
	long m_simulateEndLotTime;
	long m_simSerialNumbers;
	long m_simSerialNumberInc;
	bool m_sitesSet;


public:
    theHandler(curi::plugins::equipment_controller& cCtrl,
               const std::string& name,
               const std::string& rev);

    bool InitEquipment(void);
    bool ShutdownEquipment(void);
    bool StartAutoTest(void);
    bool GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt);
    bool BinOut(const binInfoArray& binMap);
    bool indexTo(long X, long Y, long Z);
    bool index(bool passIndex);
    bool onLotStart(std::string& lotID, long& lotNumber);
    bool onMapStart(std::string& mapID, long& mapNumber);
    bool onLotEnd(const std::string& ID, long num);
    bool onMapEnd(const std::string& ID, long num);

private:
    bool sim_get_on_wafer(int xOff, int yOff);

};

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& cCtrl)
{
    theHandler *handler = new theHandler(cCtrl, "Simulator", "1.0");
    return handler;
}

CMOS_CURI_CLEAR_EQUIPMENT curi_clear_equipment(curi::plugins::equipment* thisRobot)
{
    if (NULL == thisRobot) return false;
    delete (theHandler *) thisRobot;
    return true;
}



#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
theHandler::theHandler(curi::plugins::equipment_controller& cCtrl,
                       const std::string& name,
                       const std::string& rev) : equipment(cCtrl)
{
    driverID(name);
    driverRevision(rev);

    m_chuck_stat = CHUCK_DOWN;

	m_wafersPerLot = 5;
	for (int idx = 0; idx < m_wafersPerLot; idx++) m_waferNumbers.push_back(idx+1);

	m_randomWafers = false; // Implement later.
    m_lotNumber = 1;
	m_lotName = "";

    m_waferSize = (8.0*2.54 * 1e4);

    m_curX = 0;
    m_curY = 0;
    m_xOffset = 0;
    m_yOffset = 0;
    m_xStep = 1;
    m_yStep = 1;
    m_xSize = 5193.0;
    m_ySize = 9377.0;

    m_nSites = 128;
    m_showSiteInfo = false;
    m_showDebugInfo = false;
	m_simulateTimeMS = -1;
	m_deviceCountTested=0;
	m_simulateEndOfLotCountLimit=0;
	m_simulateDelayedEndLot = false;
	m_simulateEndLotTime = 0;
	
	m_simSerialNumbers = 1;
	m_simSerialNumberInc = 1;
	m_sitesSet = false;

}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool theHandler::InitEquipment(void)
{
	std::string m_localIndexTimeStr;
	std::string m_countString;
	double valueIndexfFlt=0;
    m_chuck_stat = CHUCK_DOWN;


    m_curX = 0;
    m_curY = 0;
    m_xOffset = 0;
    m_yOffset = 0;

    m_xSize = 5193.0;
    m_ySize = 9377.0;




	long value = 1;
	if (ctrl().getL("Sites Supported", value)) {
		m_nSites = value;
		m_sitesSet = true;
	}
	ctrl().sitesSupported(m_nSites);

    ctrl().getB("ShowSiteInfo", m_showSiteInfo);
    ctrl().getB("ShowDebugInfo", m_showDebugInfo);

	ctrl().getS("Devices Per Lot",m_countString);
	if(m_countString != "FAIL")
	{
		sscanf(m_countString.c_str(),"%d",&m_simulateEndOfLotCountLimit);
	}

	ctrl().getS("Simulate Index Time",m_localIndexTimeStr);
	if(m_localIndexTimeStr != "FAIL")
	{
		sscanf(m_localIndexTimeStr.c_str(),"%lf",&valueIndexfFlt);
		m_simulateTimeMS = (int)(valueIndexfFlt*1000);
		m_indexSimTimer.reStart();
	}
	else m_simulateTimeMS = -1;

	if (m_showDebugInfo) std::cout << "Time Index Value:" << m_localIndexTimeStr << std::endl;

	// Simulate time between END MAP and END LOT, time is in miliseconds.
	if (!ctrl().getL("Simulate End Lot Time", m_simulateEndLotTime)) m_simulateEndLotTime = 0;


	if (!ctrl().getL("Wafers Per Lot", m_wafersPerLot)) m_wafersPerLot = 5;
	if (m_waferNumbers.size() > 0) m_waferNumbers.clear(); // We may have already created the array.
	for (int idx = 0; idx < m_wafersPerLot; idx++) m_waferNumbers.push_back(idx+1);
	m_randomWafers = false; // Implement later.

    setErrorBins(9999, 7);

	m_simSerialNumbers = 1;
	m_simSerialNumberInc = 3;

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

	if (m_showDebugInfo) std::cout << "Starting Auto Test..." << std::endl;

    m_curX = 0;
    m_curY = 0;

    ctrl().setMapSize_uM(m_waferSize);
    ctrl().mapDieSize(m_xSize, m_ySize);

    m_xOffset = 0; //11;
    m_yOffset = 0; //11;

    ctrl().mapOriginPosition(90.0); // rotation from std cartisian, this is TOP LEFT

    ctrl().mapFlatPosition(0.0); // rotation from std cartisian, this is BOTTOM

    m_xStep = ctrl().testerAsyncGroupSize();
    m_yStep = ctrl().testerSyncGroupSize();

	if (!m_sitesSet) {
    // We can set the sites supported here aswell. Only set if less than max sites supported.
// Changed logic, if not set in "Sites Supported", then always match the tester setttings.
// 		if ((m_xStep * m_yStep) < m_nSites) {
			m_nSites = m_xStep * m_yStep;
			ctrl().sitesSupported(m_nSites);
// 		}
	}

    if ((m_yStep == 1) && (m_xStep > 18)) {
        while ((m_xStep > 32) && !(m_xStep & 0x01)) {
            m_xStep >>= 1;
            m_yStep <<= 1;
        }
    }
    int s, m, d;

    for (s = 0, m = 0; m < m_xStep; m++ ) {
        for (d = 0; d < m_yStep; d++, s++) {
            ctrl().siteOffset(s, m, d, 0); // No Z
        }
    }

	m_indexSimTimer.reStart();


// USE TO TEST LATER	ctrl().curiWrite("Blocking Start");
    return true;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool theHandler::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
{

    if (m_showDebugInfo) std::cout << "Polling..." << std::endl;



	if (m_simulateTimeMS > 0) {
		m_indexSimTimer.mark();
		const _TIMEVAL_& tv = m_indexSimTimer.getRunTime();
		long val = (tv.tv_usec / 1000); // Go to miliSeconds
		val += (tv.tv_sec * 1000); // Add in any extra time.
		if (val < m_simulateTimeMS) return false; // Simulating index time.
	}

	if (m_simulateDelayedEndLot) {
		m_endLotTestTimer.mark();
		const _TIMEVAL_& tv = m_endLotTestTimer.getRunTime();
		// We are testing against the value in m_delayForSites which is miliSeconds
		// our timeval is in microseconds
		long val = (tv.tv_usec / 1000); // Go to miliSeconds
		val += (tv.tv_sec * 1000); // Add in any extra time.
		if (val >= m_simulateEndLotTime) {
			m_simulateDelayedEndLot = false;
			evt = END_LOT;
			return false;
		}
		else return false;

	}

    i2iMap::iterator dutIter;
	if(m_deviceCountTested > m_simulateEndOfLotCountLimit 
		&& m_simulateEndOfLotCountLimit > 1)
	{
        if (!m_simulateEndLotTime) evt = END_LOT;
        else {
            m_endLotTestTimer.reStart();
            m_simulateDelayedEndLot = true;
        }
		return false; // Get out now.
	}

    if (!ctrl().isMapping()) {
        for (dutIter = activeDuts.begin(); dutIter != activeDuts.end(); dutIter++) {
            dutIter->second = 1; // Set active
        }
        evt = START_DEVICE;
		m_deviceCountTested++;
//		m_simSerialNumbers += m_simSerialNumberInc;

        return true; // Get out now.
    }

    if ((m_curX*m_xSize) > m_waferSize) {
        m_curY += m_yStep;
        m_curX = 0;
        if ((m_curY*m_ySize) > m_waferSize) {
            m_curY = 0;
			if (m_waferNumbers.size() == 0) {
				if (!m_simulateEndLotTime) evt = END_LOT;
				else {
					m_endLotTestTimer.reStart();
					m_simulateDelayedEndLot = true;
					evt = END_MAP;
				}
			}
            else evt = END_MAP;
            return false; // No devices to test.
        }
    }

    ctrl().mapSiteCoOrds((m_curX + m_xOffset), (m_curY + m_yOffset));

    long x = 0, y = 0, z = 0;
    for (dutIter = activeDuts.begin(); dutIter != activeDuts.end(); dutIter++) {
        if (ctrl().getMapSiteCoOrds(dutIter->first, x, y, z)) {
            if (sim_get_on_wafer(x, y)) {
				dutIter->second = 1; // Set active
//				ctrl().setDeviceNumber(dutIter->first, m_simSerialNumbers);
				m_simSerialNumbers += m_simSerialNumberInc;

				if (evt != START_DEVICE) {
					evt = START_DEVICE;
				    if (m_showSiteInfo) std::cout << "Start Test on sites : ";
				}
			    if (m_showSiteInfo) std::cout << dutIter->first << " ";
				m_deviceCountTested++;
            }
        }
    }
    if ((START_DEVICE == evt) && m_showSiteInfo) std::cout << std::endl;

    m_curX += m_xStep; // Inc after the set so the next time can check circle.
	
    return (START_DEVICE == evt);
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool theHandler::onLotStart(std::string& lotID, long& lotNumber)
{

    char buf[128];
    sprintf(buf, "Lot_%ld", m_lotNumber);
    lotNumber = m_lotNumber;
    lotID = buf;

	if (m_showDebugInfo) std::cout << "Lot Start: " << lotID << std::endl;

    return true;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool theHandler::onMapStart(std::string& mapID, long& mapNumber)
{

	if (m_waferNumbers.size() < 1) {
		mapID = "Wafer_unknown";
		mapNumber = 0;
	}
	else {
		char buf[128];
		sprintf(buf, "Wafer_%ld", m_waferNumbers[0]);
		mapNumber = m_waferNumbers[0];
		mapID = buf;
		std::vector<unsigned long>::iterator fWaf = m_waferNumbers.begin();
		m_waferNumbers.erase(fWaf);
	}

	if (m_showDebugInfo) std::cout << "Map Start: " << mapID << " : " << mapNumber << std::endl;

    return true;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool theHandler::onMapEnd(const std::string& ID, long num)
{
    // This function should unload the wafer if directed test is being used.
	if (m_showDebugInfo) std::cout << "Map End: " << ID << " : " << num << std::endl;

	m_curX = 0;
    m_curY = 0;
	m_simSerialNumbers = 1;

    return true;

}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool theHandler::onLotEnd(const std::string& ID, long num)
{
    m_lotNumber++;
	m_simSerialNumbers = 1;
    m_deviceCountTested = 0;


	// Rebuild the map data if needed for next lot.
	if (m_waferNumbers.size() > 0) m_waferNumbers.clear(); // We may have already created the array.
	for (int idx = 0; idx < m_wafersPerLot; idx++) m_waferNumbers.push_back(idx+1);


	if (m_showDebugInfo) std::cout << "Lot End: " << ID << " : " << num << std::endl;
    
    return true;
}


//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool theHandler::sim_get_on_wafer(int xVal, int yVal)
{
    int x = xVal - m_xOffset;
    int y = yVal - m_yOffset;

    // check if inside circle, if not send DEV_NOT_READY
    const double rad = m_waferSize / 2.0;

    double a = (((x+0.5)*m_xSize) - rad); // Due to zero offset
    double b = (((y+0.5)*m_ySize) - rad); // Due to zero offset

    double c = sqrt((a*a) + (b*b));

    if (c < rad) return true;

    return false;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
bool theHandler::BinOut(const binInfoArray& binMap)
{
	if (m_showDebugInfo) std::cout << "Binning..." << std::endl;
    if (m_showSiteInfo) {
        binInfoArray::const_iterator binIter;

        for (binIter = binMap.begin(); binIter != binMap.end(); binIter++) {
             std::cout << "Binning site : " << binIter->second.siteNumber;
             std::cout << " Hard Bin : " << binIter->second.hardBin;
             std::cout << " Soft Bin : " << binIter->second.softBin;
             std::cout << std::endl;
        }

         std::cout << "----------------- END TESTING ------------" << std::endl;
    }

	m_indexSimTimer.reStart();
     return true;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool theHandler::index(bool passIndex)
{
    // If this function exists, then it should send the index command
    // to the robot. It is used along with indexTo() so CURI can do directed
    // test at end of dut.

    // passIndex will be true of ALL sites pass, otherwise it indicates some sites are fail DUT's.

    if (m_showDebugInfo) std::cout << "Normal Indexing..." << std::endl;
    return true;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool theHandler::indexTo(long X, long Y, long Z)
{ // This function is always called with reference to site 0

    // NOTE: REMEMEBER, on real equipment, the chuck status may need to be verified

    // Emulate index.
    m_curX = X;
    m_curY = Y;

	if (m_showDebugInfo) std::cout << "Goto Index: X=" << m_curX << ", Y=" << m_curY << std::endl;

    return true;
}
