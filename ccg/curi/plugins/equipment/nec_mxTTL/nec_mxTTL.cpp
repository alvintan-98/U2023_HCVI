// Copyright (c) 2006,2008 Credence Systems Corporation, Integration Software Group
// 
//   nec_ttl.cpp :
//

#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>
#include <cmos_PrecisionTimer.h>

class c_nec_ttl : public curi::plugins::equipment {
private:
    unsigned long m_maxSites;
public:
    c_nec_ttl(curi::plugins::equipment_controller& ctrl) : curi::plugins::equipment(ctrl)
        {
            driverID("NEC TTL");
            driverRevision("3.0") ;
            m_maxSites = 8;
		}

    bool InitEquipment(void) {
        long value;
        if (ctrl().getL("Sites Supported", value)) { // Take the value from the xml if it exists.
            m_maxSites = value;
        }
        ctrl().sitesSupported(m_maxSites);
        return true;
    }

	bool ShutdownEquipment(void) { return true; }

    bool StartAutoTest(void) { return true; }

    bool GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt);
    bool BinOut(const binInfoArray& binMap);
};


CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& ctrl)
{
    c_nec_ttl *theHandler = new c_nec_ttl(ctrl);
    return theHandler;
}


CMOS_CURI_CLEAR_EQUIPMENT curi_clear_equipment(curi::plugins::equipment* thisRobot)
{
    if (NULL == thisRobot) return false;
    delete (c_nec_ttl *) thisRobot;
    return true;
}
bool c_nec_ttl::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
{
	if (activeDuts.size() < 1) return false;

	std::string readVal("START TEST");

	if (!ctrl().curiRead(readVal)) return false;


	unsigned long activeSites = (unsigned int) strtoul(readVal.c_str(), NULL, 16);

	if (!activeSites) return false;

	unsigned long numDuts = activeDuts.size();
	if (numDuts > m_maxSites) numDuts = m_maxSites; // Local numDuts modification, does not affect value outside this function.

	unsigned long i;
	for (i = 0; i < numDuts; i++) {
		if (activeSites & (0x01 << i)) {
			activeDuts[i] = 1;
			evt = START_DEVICE;
		}
	}

	return true;
}

bool c_nec_ttl::BinOut(const binInfoArray& binMap)
{
    if (binMap.size() < 1) return false;




	unsigned long sitePassData = 0x00;
	unsigned long siteFailData = 0x00;

    unsigned long curSite = 0;
    binInfoArray::const_iterator iter;
    for (iter = binMap.begin(); iter != binMap.end(); iter++) {
        curSite = iter->second.siteNumber;
        if (iter->second.status == TEST_PASS) sitePassData |= (0x01 << curSite);
        else                                  siteFailData |= (0x01 << curSite);
    }

    char writeBuffer[256];
    sprintf(writeBuffer, "PASS FAIL: 0x%lX 0x%lX", sitePassData, siteFailData);
    if (!ctrl().curiWrite(writeBuffer)) return false;

    // Now sequence through the binning

	unsigned long hBin = 0;
    for (iter = binMap.begin(); iter != binMap.end(); iter++) {
		curSite = iter->second.siteNumber;
		hBin = iter->second.hardBin; 
		hBin = ((0x01 << hBin) & 0x0FF);
		sprintf(writeBuffer, "BinOut %ld: 0x%lX", curSite, hBin);
		if (!ctrl().curiWrite(writeBuffer)) return false;
	}

    return true;
}

