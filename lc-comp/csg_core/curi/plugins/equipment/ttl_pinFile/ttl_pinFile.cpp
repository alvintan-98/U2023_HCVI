// Copyright (c) 2008, Credence Systems Corporation, Integration Software Group
// 
//   ttl_pinFile.cpp :
//

#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>
#include <cmos_PrecisionTimer.h>
#include <sstream>


class c_ttl_pinFile : public curi::plugins::equipment {
private:
	uint32_t m_maxSites;
	uint32_t m_minBin;
	uint32_t m_maxBin;
	uint32_t m_binOffset;
	bool m_binParallel;
public:
	c_ttl_pinFile(curi::plugins::equipment_controller& ctrl) : curi::plugins::equipment(ctrl)
	{
		driverID("TTL pinFile");
		driverRevision("1.0") ;
		m_maxSites = 8;
		m_minBin = 0;
		m_maxBin = 255; // Binary mode 8 line support
		m_binOffset = 0;
		m_binParallel = false;
	}

	bool InitEquipment(void) {
		CURI_LONG value;
		if (ctrl().getL("Sites Supported", value)) {
			m_maxSites = value;
		}
		ctrl().sitesSupported(m_maxSites);

		std::string sValue("");
		if (ctrl().getS("Parallel Binning", sValue)) {
			if      (_STRNICMP_("true", sValue.c_str()) == 0) m_binParallel = true;
			else if (_STRNICMP_("yes", sValue.c_str()) == 0) m_binParallel = true;
			else if (_STRNICMP_("positive", sValue.c_str()) == 0) m_binParallel = true;
			else if (_STRNICMP_("1", sValue.c_str()) == 0) m_binParallel = true;
		}

		return true;
	}

	bool ShutdownEquipment(void) { return true; }


	bool StartAutoTest(void) { 
		//	std::string c("ShowSettings");
		//	ctrl().directCommand(c, c);
		return true;
	}

	bool GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt);
	bool BinOut(const binInfoArray& binMap);
};


CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& ctrl)
{
	c_ttl_pinFile *theHandler = new c_ttl_pinFile(ctrl);
	return theHandler;
}


CMOS_CURI_CLEAR_EQUIPMENT curi_clear_equipment(curi::plugins::equipment* thisRobot)
{
	if (NULL == thisRobot) return false;
	delete (c_ttl_pinFile *) thisRobot;
	return true;
}

bool c_ttl_pinFile::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
{
	bool haveSites = false;
	if (activeDuts.size() < 1) return haveSites;

	std::string readVal("START TEST");

	if (!ctrl().curiRead(readVal)) return haveSites;


	uint32_t l_sites = 0, l_retest = 0, l_eow = 0;

	sscanf(readVal.c_str(), "%lx %lx %lx", &l_sites, &l_retest, &l_eow);


	if (l_sites | l_retest) {
		uint32_t numDuts = activeDuts.size();
		if (numDuts > m_maxSites) numDuts = m_maxSites; // Local numDuts modification, does not affect value outside this function.

		uint32_t i;
		for (i = 0; i < numDuts; i++) {
			if (l_sites & (0x01 << i)) {
				activeDuts[i] = 1;
				evt = START_DEVICE;
				haveSites = true;
			}
			if (l_retest & (0x01 << i)) {
				activeDuts[i] = 2;
				ctrl().setRetestFlag(i, true);
				evt = START_DEVICE;
				haveSites = true;
			}
		}
	}

	if (l_eow) evt = END_MAP;

	if (!haveSites) _SLEEP_MSEC_(0);

	return haveSites;
}

bool c_ttl_pinFile::BinOut(const binInfoArray& binMap)
{
	if (binMap.size() < 1) return false;

	bool ok = false;
	binInfoArray::const_iterator iter;
	uint32_t hBin = 0, curSite = 0;

	if (m_binParallel) {
		std::ostringstream writeBuffer;

		// Now sequence through the binning

		writeBuffer << "END TEST LATCH:";


		for (iter = binMap.begin(); iter != binMap.end(); iter++) {
			curSite = iter->second.siteNumber;
			hBin = iter->second.hardBin; 
			if ((hBin < m_minBin) || (hBin > m_maxBin)) {
				hBin = getHardErrorBin();
			} else hBin -= m_binOffset; // For offsets.
			writeBuffer << " " << static_cast<unsigned int>(curSite) << ",0x" << std::hex << static_cast<unsigned int>(hBin) << std::dec;
		}

		ok = ctrl().curiWrite(writeBuffer.str());
	}
	else {
		ok = true;
		size_t idx;
		std::string wBuf("END TEST FIRST: ");
		if (binMap.size() == 1) wBuf = "END TEST LATCH: ";

		for (idx = 1, iter = binMap.begin(); iter != binMap.end(); idx++, iter++) {
			if (idx > 1) {
				if (idx == binMap.size()) wBuf = "END TEST LAST: ";
				else                       wBuf = "END TEST: ";
			}

			curSite = iter->second.siteNumber;
			hBin = iter->second.hardBin; 
			if ((hBin < m_minBin) || (hBin > m_maxBin)) {
				hBin = getHardErrorBin();
			} else hBin -= m_binOffset; // For offsets.

			char buffer[256];
			sprintf(buffer, "%d,0x%x", curSite, hBin);
			wBuf += std::string(buffer);
			if (ok) ok = ctrl().curiWrite(wBuf.c_str());
		}
	}

	return ok;
}

