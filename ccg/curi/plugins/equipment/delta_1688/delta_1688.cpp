/*!
 * \file delta_1688.cpp
 *
 * \copyright 2009, LTX-Credence Corporation, ISG
 *
 */


#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>
#include <sstream>



class theHandler : public curi::plugins::equipment {
private:

public:
    theHandler(curi::plugins::equipment_controller& cCtrl,
               const std::string& name,
               const std::string& rev);

    bool InitEquipment(void);
    bool ShutdownEquipment(void);
    bool StartAutoTest(void);
    bool GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt);
    bool BinOut(const binInfoArray& binMap);
};

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& cCtrl)
{
    theHandler *handler = new theHandler(cCtrl, "Delta 1688", "1.0");
    return handler;
}

CMOS_CURI_CLEAR_EQUIPMENT curi_clear_equipment(curi::plugins::equipment* thisRobot)
{
    if (NULL == thisRobot) return false;
    delete (theHandler *) thisRobot;
    return true;
}


//////////////////////////////////////////////////////////////////////////
theHandler::theHandler(curi::plugins::equipment_controller& cCtrl,
                       const std::string& name,
                       const std::string& rev) : equipment(cCtrl)
{
    driverID(name);
    driverRevision(rev);
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool theHandler::InitEquipment(void)
{
    long value = 8, l_nSites = 8; // Default to 8 site if not set
    if (ctrl().getL("Sites Supported", value)) {
        l_nSites = value;
    }
    ctrl().sitesSupported(l_nSites);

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

    if (ctrl().curiQuery("CD", reply)) {
        if (reply.length() > 0) ctrl().setS("Handler ID", reply);
    }

    return true;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool theHandler::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
{
    std::string reply("");

    if (ctrl().curiQuery("CE", reply)) {
        if (reply.length() < 1) return false;
    } else return false;


    // Lets read the sites that are ready.
    std::string::size_type l_startSite = 0, l_endSite = std::string::npos; 

    do {
        l_endSite = reply.find_first_of(";", l_startSite); // was " ,;"
        long l_site = 0;
        if (1 == sscanf(reply.substr(l_startSite, l_endSite).c_str(), "%ld", & l_site)) {
            activeDuts[l_site-1] = 1;
            evt = START_DEVICE;
        }
        l_startSite = l_endSite+1;
    }while (l_endSite != std::string::npos);


    return(START_DEVICE == evt);
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool theHandler::BinOut(const binInfoArray& binMap)
{ // Switched binning to direct "BA" command instead of indirect "AE " GPIB command.
    binInfoArray::const_iterator binIter;

    bool ok = true;
    std::string l_bin("BA");

    char binBuf[256];
    memset(binBuf, 0, sizeof(binBuf));
    bool sep = false;

    for (binIter = binMap.begin(), sep = false; binIter != binMap.end(); binIter++, sep = true) {
        binBuf[0] = '\0';
        sprintf(binBuf,  "%ld,%ld,%ld",binIter->second.siteNumber+1, binIter->second.siteNumber+1 , binIter->second.hardBin);

        if (sep) l_bin += ";";

        l_bin += binBuf;
    }

    if (ok) ok = ctrl().curiWrite(l_bin);

    return ok;
}
