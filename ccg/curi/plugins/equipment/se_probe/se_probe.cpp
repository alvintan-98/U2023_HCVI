/*!
 * \file se_probe.cpp
 *
 * \copyright 2009, LTX-Credence Corporation, ISG
 *
 * This file is now only a place holder in case a dedicated
 * driver is required in the future. The EG driver functions
 * correctly with the SE probe station.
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
		return true;
	}

    bool onLotEnd(const std::string& lotID, long lotNumber) {
		return true;
	}

    bool onMapStart(std::string& mapID, long& mapNumber) {
		return true;
	}

    bool onMapEnd(const std::string& mapID, long mapNumber) {
		return true;
	}
};

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& cCtrl)
{
    theHandler *handler = new theHandler(cCtrl, "se_probe", "1.1");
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
    return true;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool theHandler::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
{
    return (START_DEVICE == evt);
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool theHandler::BinOut(const binInfoArray& binMap)
{
    return true;
}