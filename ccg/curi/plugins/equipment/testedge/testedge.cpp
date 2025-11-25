// Copyright (c) 2006, Credence Systems Corporation, ISG Applications
//
//  Simulator.cpp :
//

#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>
#include <iostream>

#define CHUCK_DOWN 0
#define CHUCK_UP   1




class theHandler : public curi::plugins::equipment {
private:
        long m_waferCount;

public:
    theHandler(curi::plugins::equipment_controller& ctrl, const std::string& name, const std::string& rev);

    bool InitEquipment(void);
    bool ShutdownEquipment(void);
    bool StartAutoTest(void);
    bool GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt);
    bool BinOut(const binInfoArray& binMap);
    bool getFirstSiteCoOrdinates(long& x, long& y, long& z);
    bool indexTo(long X, long Y, long Z);
    bool index(bool passIndex);
    bool onMapStart(std::string& mapID, long& mapNumber);
    bool onLotEnd(const std::string& ID, long num);
    bool onMapEnd(const std::string& ID, long num);
};

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& ctrl)
{
    theHandler *handler = new theHandler(ctrl, "TestEdge", "1.0");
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
theHandler::theHandler(curi::plugins::equipment_controller& ctrl, const std::string& name, const std::string& rev) : equipment(ctrl)
{
    driverID(name);
    driverRevision(rev);
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool theHandler::InitEquipment(void)
{
    ctrl().sitesSupported(1);
        m_waferCount = 0;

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
    ctrl().sitesSupported(1);
    return true;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool theHandler::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
{

  std::string reply;
  if (ctrl().curiRead(reply)) {
      if (reply.compare("START_TEST") == 0) {
          activeDuts.begin()->second = 1; // Access the first entry, not activeDuts[0]
          evt = START_DEVICE;
          return true;
      }
  }

  return false;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool theHandler::getFirstSiteCoOrdinates(long& x, long& y, long& z)
{
    // Really should do something like this...
    std::string reply;
    bool ok = ctrl().curiQuery("SITE_COORDS", reply);

    if (ok) sscanf(reply.c_str(), "%ld %ld", &x, &y); // Be careful, the above x, y, z is pass by reference, not address of!

    return ok;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool theHandler::onMapStart(std::string& mapID, long& mapNumber)
{

    char buf[128];
    sprintf(buf, "Wafer_%ld", m_waferCount);
    mapNumber = m_waferCount;
    mapID = buf;

    return true;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool theHandler::onMapEnd(const std::string& ID, long num)
{
    // This function should unload the wafer if directed test is being used.
    m_waferCount = num + 1; // Incase tester OS changed the number

    return true;

}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool theHandler::onLotEnd(const std::string& ID, long num)
{
    return true;
}


//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool theHandler::BinOut(const binInfoArray& binMap)
{
    char buffer[2048];
    // We are assuming that the first entry is the first site,
    // this should always be true as we set the number of sites = 1 above.
    // if we are testing multi site, then this is not a valid assumption.

    sprintf(buffer, "%ld %d %s",
            binMap.begin()->second.softBin,
            (binMap.begin()->second.status == TEST_PASS ? 1 : 0),
            binMap.begin()->second.softBinID.c_str());

    ctrl().curiWrite(buffer);
     return true;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool theHandler::index(bool passIndex)
{
    // If this function exists, then it should send the index command
    // to the robot. It is used along with indexTo() so CURI can do directed
    // test at end of dut.

    // passIndex will be true if ALL sites pass, otherwise it indicates some sites are fail DUT's.

    return true;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool theHandler::indexTo(long X, long Y, long Z)
{ // This function is always called with reference to site 0

    // NOTE: REMEMEBER, on real equipment, the chuck status may need to be verified

    return false;
}
