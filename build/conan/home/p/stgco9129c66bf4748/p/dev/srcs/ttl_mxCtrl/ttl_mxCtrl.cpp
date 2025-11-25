// Copyright (c) 2008, Credence Systems Corporation, Integration Software Group
//
//   ttl_mxCtrl.cpp :
//
 /*!
 * \addtogroup ttl_mxCtrlDriver ttl_mxCtrl
 * \ingroup curiEquipModules
 *
 * This driver is used to implement the signals used with a TTL PCI card
 * for prober and handler control. For full information, see
 * \ref curiTTLProtocol.
 */

#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>
#include <cmos_PrecisionTimer.h>
#include <sstream>

enum TTL_clearSot {
	NO_CLEAR = 0,
	BEFORE_EOT,
	AFTER_EOT
};

class c_ttl_mxCtrl : public curi::plugins::equipment {
private:
    uint32_t m_maxSites;
    uint32_t m_activeSites;
	bool m_sendPassFailStatus;
	TTL_clearSot m_clearSOT;
	uint32_t m_wait_active_sites;
	cmos_PrecisionTimer m_waitForSitesTimer;
	std::map <int, bool> m_currentReviewSites;
    bool m_primeTimer;


public:
    c_ttl_mxCtrl(curi::plugins::equipment_controller& ctrl) : curi::plugins::equipment(ctrl)
    {
        driverID("TTL mxCtrl");
        driverRevision("2.1") ;
        m_maxSites = 8; 
		m_activeSites = 1;
        m_wait_active_sites = 0;
		m_sendPassFailStatus = false;
		m_clearSOT = NO_CLEAR;
		m_primeTimer = true;
		m_currentReviewSites.clear();
    }

    bool InitEquipment(void) {
        CURI_LONG value;
		m_primeTimer = true;
        m_wait_active_sites = 0;

		if (ctrl().getL("Wait For Active Sites", value)) {
            m_wait_active_sites = value;
        }

		m_currentReviewSites.clear();
        if (ctrl().getL("Sites Supported", value)) {
            m_maxSites = value;
        }
        ctrl().sitesSupported(m_maxSites);

		std::string strV("");
        m_clearSOT = NO_CLEAR;
		if (ctrl().getS("Clear SOT Latches", strV)) {
			if      (_STRNICMP_("Before EOT", strV.c_str()) == 0) m_clearSOT = BEFORE_EOT;
			else if (_STRNICMP_("After EOT",  strV.c_str()) == 0) m_clearSOT = AFTER_EOT;
		}

		bool b = false;
		if (ctrl().getB("Use Pass Fail Status Lines", b)) m_sendPassFailStatus = b;
        return true;
    }



    bool ShutdownEquipment(void) { return true;}


    bool StartAutoTest(void) {
		std::string l_ClearRead("START TEST");
		ctrl().directCommand("Clear Read" , l_ClearRead);    		
		// The active sites will be used for the inter-site timer, we must check against the tester sites also.
        m_activeSites = ctrl().testerAsyncGroupSize() * ctrl().testerSyncGroupSize();
		if (m_activeSites > (uint32_t) ctrl().sitesSupported()) m_activeSites = ctrl().sitesSupported();
		m_currentReviewSites.clear();
		m_primeTimer = true;
        return true;
    }

		bool waitForMoreSites(void) {
			if ((m_activeSites == 1) || (m_currentReviewSites.size() >= m_activeSites)) return false;
			if (!m_wait_active_sites) return false;
			if ((m_currentReviewSites.size() == 0) || m_primeTimer) { // No sites, or eot primed the timer, so reset the inter-site timer.
				m_waitForSitesTimer.reStart();
				m_primeTimer = false;
				return true;
			}
			m_waitForSitesTimer.mark();
			bool needWait = (m_wait_active_sites > ((uint32_t)((m_waitForSitesTimer.getRunTime().tv_sec * 1000) + (uint32_t)(m_waitForSitesTimer.getRunTime().tv_usec / 1000))));
			if (!needWait) m_primeTimer = true;
			return needWait;
		}


    bool GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt);
    bool BinOut(const binInfoArray& binMap);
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
    std::string readVal("START TEST");

    if (!ctrl().curiRead(readVal)) return false;

    uint32_t activeSites = (uint32_t) strtoul(readVal.c_str(), NULL, 16);

    if (!activeSites && (m_currentReviewSites.size() == 0)) return false;

    uint32_t numDuts = ctrl().sitesSupported();
    if (numDuts > m_maxSites) numDuts = m_maxSites; // Local numDuts modification, does not affect value outside this function.

    uint32_t i;
    for (i = 0; i < numDuts; i++) {
        if (activeSites & (0x01 << i)) {
            m_currentReviewSites[i] = true;
        }
    }

	if (waitForMoreSites()) return false;

	std::map <int, bool>::iterator iter;

	for (iter = m_currentReviewSites.begin(); iter != m_currentReviewSites.end(); iter++) {
		if (true == iter->second) {
           activeDuts[iter->first] = 1;
		   evt = START_DEVICE;
        }
	}

	if (activeDuts.size() > 0) {
        m_currentReviewSites.clear(); // just to be sure.
	}

    return (START_DEVICE == evt);
}

bool c_ttl_mxCtrl::BinOut(const binInfoArray& binMap)
{
	m_currentReviewSites.clear(); // just to be sure.
	m_primeTimer = true;
    if (binMap.size() < 1) return false;

    std::ostringstream writeBuffer;

    // Now sequence through the binning

    writeBuffer << "END TEST:";

    binInfoArray::const_iterator iter;

	uint32_t l_pass = 0x00;
	uint32_t l_fail = 0x00;

    uint32_t hBin = 0, curSite = 0;
    for (iter = binMap.begin(); iter != binMap.end(); iter++) {
        curSite = iter->second.siteNumber;
		if (TEST_PASS == iter->second.status) l_pass |= (0x01 << curSite);
		else                                  l_fail |= (0x01 << curSite);

        hBin = iter->second.hardBin;
        writeBuffer << " " << static_cast<unsigned int>(curSite) << ",0x" << std::hex << static_cast<unsigned int>(hBin) << std::dec;
    }

	bool ok = true;
	if (m_sendPassFailStatus) {
		char pfStatus[1024];
		sprintf(pfStatus, "PASS FAIL: 0x%X 0x%X", l_pass, l_fail);

		ok = ctrl().curiWrite(pfStatus);
	}

    std::string l_clearRead("START TEST");

	if (BEFORE_EOT == m_clearSOT) ctrl().directCommand("Clear Read" , l_clearRead);

    if (ok) ok = ctrl().curiWrite(writeBuffer.str());
	
	if (AFTER_EOT == m_clearSOT) ctrl().directCommand("Clear Read" , l_clearRead);

	return ok;
}

