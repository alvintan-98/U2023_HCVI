// Copyright (c) 2006, Credence Systems Corporation, Integration Software Group
// 
//   nec_ttl.cpp :
//

#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>
#include <cmos_PrecisionTimer.h>

#define TTL_MAX_SITES  8

#define NEC_MIN_BIN    10
#define NEC_MAX_BIN    13
#define NEC_BIN_OFFSET 8

class c_nec_ttl : public curi::plugins::equipment {
private:
public:
    c_nec_ttl(curi::plugins::equipment_controller& ctrl) : curi::plugins::equipment(ctrl)
        {
            driverID("NEC TTL");
            driverRevision("1.0") ;
		}

    bool InitEquipment(void) {
		ctrl().sitesSupported(TTL_MAX_SITES);
        bool useDefaults = true;
        std::string value;
        if (ctrl().getS("Override Channel Definitions", value)) {
            if (value.compare("true") == 0) useDefaults = false;
        }
        if (useDefaults) {
            // ctrl().communicationsSetting("SOT",            "INPUT  port2/line2 [NEGATIVE PULSE]");
			//ctrl().communicationsSetting("ACTIVE SITES",   "INPUT  port1 [NEGATIVE]");
			ctrl().communicationsSetting("START TEST",   "INPUT_HANDSHAKE  port1 [NEGATIVE]");

			ctrl().communicationsSetting("DOUBLE CONTACT", "INPUT  port2/line7 [NEGATIVE LEVEL]");
            ctrl().communicationsSetting("PASS",           "OUTPUT port3 [NEGATIVE PULSE 1ms]");
            ctrl().communicationsSetting("FAIL",           "OUTPUT port4 [NEGATIVE PULSE 1ms]");
            ctrl().communicationsSetting("CAT",            "OUTPUT port0 [NEGATIVE PULSE 5ms]");
            ctrl().communicationsSetting("EOT 0",          "OUTPUT port5/line0 [NEGATIVE PULSE 1ms]");
            ctrl().communicationsSetting("EOT 1",          "OUTPUT port5/line1 [NEGATIVE PULSE 1ms]");
            ctrl().communicationsSetting("EOT 2",          "OUTPUT port5/line2 [NEGATIVE PULSE 1ms]");
            ctrl().communicationsSetting("EOT 3",          "OUTPUT port5/line3 [NEGATIVE PULSE 1ms]");
            ctrl().communicationsSetting("EOT 4",          "OUTPUT port5/line4 [NEGATIVE PULSE 1ms]");
            ctrl().communicationsSetting("EOT 5",          "OUTPUT port5/line5 [NEGATIVE PULSE 1ms]");
            ctrl().communicationsSetting("EOT 6",          "OUTPUT port5/line6 [NEGATIVE PULSE 1ms]");
            ctrl().communicationsSetting("EOT 7",          "OUTPUT port5/line7 [NEGATIVE PULSE 1ms]");
        }

        useDefaults = true;
        if (ctrl().getS("Override Sequence Definitions", value)) {
            if (value.compare("true") == 0) useDefaults = false;
        }
        if (useDefaults) {
            // ctrl().communicationsSetting("START TEST", "SEQUENCE: ON [SOT] READ [ACTIVE SITES]");
            ctrl().communicationsSetting("PASS FAIL",  "SEQUENCE: WRITE [PASS] AND WRITE [FAIL]");
            ctrl().communicationsSetting("BIN SITE 0", "SEQUENCE: WRITE [CAT] FOR 5ms AND ENABLE [EOT 0] AFTER 1ms");
            ctrl().communicationsSetting("BIN SITE 1", "SEQUENCE: WRITE [CAT] FOR 5ms AND ENABLE [EOT 1] AFTER 1ms");
            ctrl().communicationsSetting("BIN SITE 2", "SEQUENCE: WRITE [CAT] FOR 5ms AND ENABLE [EOT 2] AFTER 1ms");
            ctrl().communicationsSetting("BIN SITE 3", "SEQUENCE: WRITE [CAT] FOR 5ms AND ENABLE [EOT 3] AFTER 1ms");
            ctrl().communicationsSetting("BIN SITE 4", "SEQUENCE: WRITE [CAT] FOR 5ms AND ENABLE [EOT 4] AFTER 1ms");
            ctrl().communicationsSetting("BIN SITE 5", "SEQUENCE: WRITE [CAT] FOR 5ms AND ENABLE [EOT 5] AFTER 1ms");
            ctrl().communicationsSetting("BIN SITE 6", "SEQUENCE: WRITE [CAT] FOR 5ms AND ENABLE [EOT 6] AFTER 1ms");
            ctrl().communicationsSetting("BIN SITE 7", "SEQUENCE: WRITE [CAT] FOR 5ms AND ENABLE [EOT 7] AFTER 1ms");
        }

        value = "START TEST";
        if (!ctrl().directCommand("SET DEFAULT READ", value)) return false;
        return ctrl().directCommand("PROCESS CHANNEL SETTINGS", value);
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

	std::string readVal;

	if (!ctrl().curiRead(readVal)) return false;
    // If we did not set the default read activity above, we could
    // read the start test by querying the system
	// if (!ctrl().curiQuery("START TEST", readVal)) return false;

	unsigned long activeSites = (unsigned int) strtoul(readVal.c_str(), NULL, 16);

    if (!activeSites) return false;

	unsigned long numDuts = activeDuts.size();
	if (numDuts > TTL_MAX_SITES) numDuts = TTL_MAX_SITES; // Local numDuts modification, does not affect value outside this function.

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
		if ((hBin < NEC_MIN_BIN) || (hBin > NEC_MAX_BIN)) {
			hBin = getHardErrorBin();
		} else hBin -= NEC_BIN_OFFSET; // For offsets.
		hBin = ((0x01 << hBin) & 0x0FF);
        sprintf(writeBuffer, "BIN SITE %ld: 0x%lX", curSite, hBin);
        if (!ctrl().curiWrite(writeBuffer)) return false;
	}

    return true;
}

