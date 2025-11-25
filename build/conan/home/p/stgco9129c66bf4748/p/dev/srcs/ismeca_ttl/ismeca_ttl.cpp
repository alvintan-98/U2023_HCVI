// Copyright (c) 2006, Credence Systems Corporation, Integration Software Group
//
//   ismeca_ttl.cpp :
//

#define TTL_MAX_SITES   4
#define TTL_MAX_BINS    8

#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>
#include <cmos_PrecisionTimer.h>

#include <iostream>

class c_ismeca_ttl : public curi::plugins::equipment {
private:
public:
    c_ismeca_ttl(curi::plugins::equipment_controller& ctrl) : curi::plugins::equipment(ctrl)
        {
            driverID("Ismeca TTL");
            driverRevision("1.0") ;
        }

    bool InitEquipment(void)     {
        ctrl().sitesSupported(TTL_MAX_SITES);
        ctrl().communicationsSetting("READ_MODE", "STROBE_READ");
        return true; }

    bool ShutdownEquipment(void) { return true; }


    bool StartAutoTest(void) { 
        ctrl().mapSubstrateType(SUBSTRATETYPE_TRAY);
        return true; }

    bool GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt);
    bool BinOut(const binInfoArray& binMap);
};


CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& ctrl)
{
    c_ismeca_ttl *theHandler = new c_ismeca_ttl(ctrl);
    return theHandler;
}

CMOS_CURI_CLEAR_EQUIPMENT curi_clear_equipment(curi::plugins::equipment* thisRobot)
{
    if (NULL == thisRobot) return false;
    delete (c_ismeca_ttl *) thisRobot;
    return true;
}

bool c_ismeca_ttl::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
{
    if (activeDuts.size() < 1) return false;

    std::string readVal;

    if (!ctrl().curiRead(readVal)) return false;


    uint32_t l_portData;
    if (sscanf(readVal.c_str(), "%x", &l_portData) != 1) return false;

    uint32_t numDuts = activeDuts.size();

    // Local numDuts modification, test against fixed boundaries.
    if (numDuts > TTL_MAX_SITES) numDuts = TTL_MAX_SITES;

    uint32_t i;
    for (i = 0; i < numDuts; i++) {
        if (l_portData & (0x01 << i)) {
            activeDuts[i] = 1;
            evt = START_DEVICE;
        }
    }

    return true;
}

bool c_ismeca_ttl::BinOut(const binInfoArray& binMap)
{
    if (binMap.size() < 1) return false;

    uint32_t binTo = 0;
    uint32_t hiNibble = 0;
    int32_t hBin = 0;
    int32_t curSite = 0;
    binInfoArray::const_iterator iter;
    for (iter = binMap.begin(); iter != binMap.end(); iter++) {
        curSite = iter->second.siteNumber;
        hBin = iter->second.hardBin;
        if (hBin > TTL_MAX_BINS) {
            hBin = getHardErrorBin();
        } else hBin--; // For offsets.
        hBin = (0x01 << hBin);
        hiNibble = ((hBin & 0x0F0) << 16);
        hBin &= 0x0F;
        hBin |= hiNibble;
        binTo |= (hBin << (curSite * 4));
    }


    char buf[32];
    sprintf(buf, "0x%X", binTo);
    std::string binStr = buf;
    unsigned char chReply;

    ctrl().curiWrite(binStr);
    ctrl().directCommand("EOT_CTRL 0x01", chReply);
    _SLEEP_MSEC_(5);

    ctrl().directCommand("EOT_CTRL 0x00", chReply);
    // Clear all lines
    ctrl().curiWrite("0x00");
    return true;
}

