// Copyright (c) 2008, Credence Systems Corporation, Integration Software Group
//
//   ttl_mxCtrl.cpp :
//

#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>
#include <cmos_PrecisionTimer.h>
#include <sstream>
#include <math.h>

enum TTL_BinType {
		BIN_HEX,
		BIN_BCD,
		BIN_PARALLEL,
		BIN_BINARY
};

class c_ttl_mxCtrl : public curi::plugins::equipment {
private:
    unsigned long m_maxSites;
    unsigned long m_minBin;
    unsigned long m_maxBin;
	bool m_sendPassFailStatus;
	TTL_BinType m_binType;
public:
    c_ttl_mxCtrl(curi::plugins::equipment_controller& ctrl) : curi::plugins::equipment(ctrl)
    {
        driverID("TTL mxCtrl");
        driverRevision("2.0") ;
        m_maxSites = 8;
        m_minBin = 0;
        m_maxBin = 255; // Binary mode 8 line support
		m_binType = BIN_PARALLEL;
		m_sendPassFailStatus = false;
    }

    bool InitEquipment(void) {
        long value;
        if (ctrl().getL("Sites Supported", value)) {
            m_maxSites = value;
        }
        ctrl().sitesSupported(m_maxSites);

		std::string strV("");
		if (ctrl().getS("Binning Mode", strV)) {
			if (_STRNICMP_("Parallel", strV.c_str()) == 0) m_binType = BIN_PARALLEL;
			else if (_STRNICMP_("HEX", strV.c_str()) == 0) m_binType = BIN_HEX;
			else if (_STRNICMP_("BCD", strV.c_str()) == 0) m_binType = BIN_BCD;
			else if (_STRNICMP_("Binary", strV.c_str()) == 0) m_binType = BIN_BINARY;
		}

		bool b = false;
		if (ctrl().getB("Use Pass Fail Status Lines", b)) m_sendPassFailStatus = b;
        return true;
    }

    bool ShutdownEquipment(void) { return true;}


    bool StartAutoTest(void) {
//	std::string c("ShowSettings");
//	ctrl().directCommand(c, c);
        return true;
    }

    bool GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt);
    bool BinOut(const binInfoArray& binMap);

    unsigned long convertBin(unsigned long& bin);
};


CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& ctrl)
{
    c_ttl_mxCtrl *theHandler = new c_ttl_mxCtrl(ctrl);
    return theHandler;
}


CMOS_CURI_CLEAR_EQUIPMENT curi_clear_equipment(curi::plugins::equipment* thisRobot)
{
    if (NULL == thisRobot) return false;
    delete (c_ttl_mxCtrl *) thisRobot;
    return true;
}

bool c_ttl_mxCtrl::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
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

    return (evt == START_DEVICE ? true : false);
}

bool c_ttl_mxCtrl::BinOut(const binInfoArray& binMap)
{
    if (binMap.size() < 1) return false;

    std::ostringstream writeBuffer;

    // Now sequence through the binning

    writeBuffer << "END TEST:";

    binInfoArray::const_iterator iter;

	unsigned long l_pass = 0x00;
	unsigned long l_fail = 0x00;

    unsigned long hBin = 0, curSite = 0;
    for (iter = binMap.begin(); iter != binMap.end(); iter++) {
        curSite = iter->second.siteNumber;
		if (TEST_PASS == iter->second.status) l_pass |= (0x01 << curSite);
		else                                  l_fail |= (0x01 << curSite);

        hBin = iter->second.hardBin;
        if ((hBin < m_minBin) || (hBin > m_maxBin)) {
            hBin = getHardErrorBin();
        }
        convertBin(hBin);
        writeBuffer << " " << curSite << ",0x" << std::hex << hBin << std::dec;
    }

	bool ok = true;
	if (m_sendPassFailStatus) {
		char pfStatus[1024];
		sprintf(pfStatus, "PASS FAIL: 0x%lX 0x%lX", l_pass, l_fail);

		ok = ctrl().curiWrite(pfStatus);
	}

    if (ok) ok = ctrl().curiWrite(writeBuffer.str());
	
	return ok;
}

unsigned long c_ttl_mxCtrl::convertBin(unsigned long& bin)
{
	bool ok = true;
	char bcdBuf[32];
	size_t i = 0, len = 0;
	static size_t bcdSize = sizeof(unsigned short) * 2; // Nibbles, not bytes.

	switch (m_binType) {
		case BIN_HEX: // Normal index, no need to change anything.
			break;
		case BIN_BCD:
			if (bin > (pow(10.0, (int)bcdSize)-1)) ok = false;
			else {
				// Lets just use string manulipation to get the 4 chars.
				sprintf(bcdBuf, "%ld", bin);
				len = strlen(bcdBuf); // Should never be larger than bcdSize due to check above.
				for (i = 0, bin = 0; i < len; i++) bin |= ((bcdBuf[(len - i - 1)] -'0') << (4*i));
			}
			break;
		case BIN_PARALLEL:
			if (bin < (sizeof(bin)*8)) bin = 0x01 << (bin - 1);
			break;
		case BIN_BINARY:
			if (bin) bin = 0x01; // First line in hex mode.
			else bin = 0;
			break;
	}

	return bin;
}

