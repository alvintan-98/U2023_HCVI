#include "stdafx.h"
#include "curi_manager.h"
// #include "production_manager.h"
#include "production_manager_intern.h"
#include <process.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


bool curi_manager::equipmentStatusChange(const std::string &equipmentID, bool loadStatus, bool mappingEquipment, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	try {
		if (loadStatus) {
			std::string sbs = equipmentID + std::string(":SkipSoftBin");
			std::string shs = equipmentID + std::string(":SkipHardBin");
			const std::string& hBinStr = get("ErrorHardBin");
			const std::string& sBinStr = get("ErrorSoftBin");
			const std::string& sSkipBinStr = get(sbs);
			const std::string& hSkipBinStr = get(shs);
			long hBin = 0;
			long sBin = 0;
			if (hBinStr.length() > 0) { sscanf(hBinStr.c_str(), "%ld", &hBin); }
			if (sBinStr.length() > 0) { sscanf(sBinStr.c_str(), "%ld", &sBin); }

			if (sSkipBinStr.length() > 0) { sscanf(sSkipBinStr.c_str(), "%ld", &m_skipSoftBin); }
			if (hSkipBinStr.length() > 0) { sscanf(hSkipBinStr.c_str(), "%ld", &m_skipHardBin); }

			setErrorBins(hBin, sBin);
		}
		m_pmi.equipmentStatusChange(equipmentID, loadStatus, mappingEquipment, startTime, runTime);
	} catch (...) {}
	return true;
}


bool curi_manager::lotStart(std::string &lotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
//	std::cout << "Lot Start..." << std::endl;
	try {
		//std::string before(lotID);
		m_nextDevNum = 1;
		m_pmgr.inLot(true);
		// clear and reset dut timers.
		try { m_dutTimers.clear(); } catch (...) {}
		try {
			long testProgramSites = 0, refSites = 0;
			m_pmi.getSiteInfo(testProgramSites, refSites);
			if (testProgramSites > refSites) refSites = testProgramSites;
			long i;
			for (i = 0; i < refSites+1; i++) m_dutTimers[i] = cmos_PrecisionTimer();
		} catch (...) {}

		m_pmi.lotStart(lotID, startTime, runTime);
		//if (before.compare(lotID) != 0) {
			try {
				m_pmgr.setTestBlockParam("StartLot", "LotId", lotID);
				m_pmgr.setTestBlockParam("EndLot", "LotId", lotID);
			} catch (...) {}
		//}
		// We must now try to run the startLot flow.
		try {
			m_pmgr.RunFlow("StartOfLot");
		} catch (...) {}
	} catch (...) {}
	return true;
}

bool curi_manager::subLotStart(std::string &subLotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	std::string tState;

	try {
		m_pmi.subLotStart(subLotID, startTime, runTime);
			try {
				m_pmgr.setTestBlockParam("StartLot", "SublotId", subLotID);
			} catch (...) {}
	} catch (...) {}
	return true;
}

bool curi_manager::mapStart(std::string &mapID, long &mapNumber, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	try {
		//std::string before(mapID);
		std::map<long, cmos_PrecisionTimer>::iterator dtIter;
		for (dtIter = m_dutTimers.begin(); dtIter != m_dutTimers.end(); dtIter++) {
			dtIter->second.reStart();
		}

		m_pmi.mapStart(mapID, mapNumber, startTime, runTime);
		//if (before.compare(mapID) != 0) {
			try {
				m_pmgr.setTestBlockParam("StartWafer", "WaferId", mapID);
				m_pmgr.setTestBlockParam("EndWafer", "WaferId", mapID);
			} catch (...) {}
		//}
		// We must now try to run the startLot flow.
		try {
			m_pmgr.RunFlow("StartOfWafer");
		} catch (...) {}
	} catch (...) {}
	return true;
}

bool curi_manager::mapEnd(const std::string &mapID, const long mapNumber, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
	try {
		try {
			m_pmgr.RunFlow("EndOfWafer");
		} catch (...) {}
		m_pmi.mapEnd(mapID, mapNumber, endTime, runTime);
	} catch (...) {}
	return true;
}

bool curi_manager::subLotEnd(const std::string &subLotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
	try {
		m_pmi.subLotEnd(subLotID, endTime, runTime);
	} catch (...) {}
	return true;
}

bool curi_manager::lotEnd(const std::string &lotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
//	std::cout << "Lot end..." << std::endl;
	try {
		try {
			m_pmgr.RunFlow("EndOfLot");
//			std::cout << "Ran flow EndOfLot" << std::endl;
		} catch (...) {}
		m_pmi.lotEnd(lotID, endTime, runTime);
	} catch (...) {}
//	m_pmi.endAutoTest(true);
	m_pmgr.inLot(false);
	if (m_pmgr.unloadPending()) m_pmgr.KillTp();

	return true;
}

bool curi_manager::datalogUpdate(const long site, const std::string &token, const std::string &value, bool newToken)
{
	try {
		m_pmi.datalogUpdate(site, token, value, newToken);
	} catch (...) {}
	return true;
}


unsigned __stdcall curi_manager::autoTest(void *curiPtr)
{
	curi_manager *cPtr = (curi_manager *)curiPtr;
	std::string st("");
	long stc = 0;
	cPtr->accessAutoTest();
	cPtr->m_threadExitOK = cPtr->autoTestFunc(cPtr->m_pmi.dutFlow(), st, stc);
	cPtr->releaseAutoTest();
	_endthreadex( 0 );
	return 0;
}


bool curi_manager::autoTestFunc(const std::string& dutFlow, std::string& status, long& statusCode)
{ // status and statusCode are passed as they are private members of production_manager_interface
	if (!invoke("Start")) {
		status = "ERROR: Failed to start autoTest";
		statusCode = -1;
		return false;
	}

	m_callEndLot = false;
	activeSiteMap siteInfo; siteInfo.clear();

	

	while (!m_pmi.endAutoTest()) {
		const i2iMap& sa = getSitesReady();
		if (sa.size() > 0) {
			siteInfo.clear();
			i2iMap::const_iterator si_iter;
			bool isMap = isMappingEquipment();

			try { m_srl.clear(); } catch (...) {}
			try { m_srm.clear(); } catch (...) {}
			for (si_iter = sa.begin(); si_iter != sa.end(); si_iter++) {
				long x = 65535, y = 65535, z = 65535;
				long site = si_iter->second;
				if (isMap) this->getMapCoOrdinates(site, x, y, z);
				m_srl.push_back(production_manager_interface::sitesReady(site, x, y, z));
			}
			m_pmi.modifySitesReady(m_srl);
			unsigned idx;
			unsigned tDut = 0;

			for (idx = 0; idx < m_srl.size(); idx++) {
				if (m_srl[idx].testDut()) {
					tDut++;
					siteInfo[m_srl[idx].site()] = SiteInformation(m_srl[idx].x(), m_srl[idx].y(), m_srl[idx].z(), m_srl[idx].isRetest());
					 m_srm[m_srl[idx].site()] = idx;
				}
				else if (m_srl[idx].isBinDut()) testingSite(m_srl[idx].site());
			}

			
			if (tDut) {
				startWaitSequence();
				m_pmgr.executeFlow(dutFlow, m_pmi.dutTestTimeout(),  siteInfo, isMap);
				doWaitSequence();
			}
			else  { _SLEEP_MSEC_(2); } // Need to check for final test here which needs binning to index.
			// Now binout any duts that were marked inactive but needing binning.
			for (idx = 0; idx < m_srl.size(); idx++) {
				if (!m_srl[idx].testDut() && m_srl[idx].isBinDut()) {
					const std::string sBinID("SKIP_BIN");
					const std::string hBinID("SKIP_BIN");
					long sBin = skipTestSoftBin();
					long hBin = skipTestHardBin();
					long tStat = TEST_SKIP;
					_TIMEVAL_ ignoreTime;
					memset(&ignoreTime, 0, sizeof(_TIMEVAL_));
					m_pmi.deviceEnd(m_srl[idx], tStat, sBin, hBin, sBinID, hBinID, isMap, ignoreTime, ignoreTime);
					setEndTest(m_srl[idx].site(), (endTestStatus) tStat, sBin, hBin, m_srl[idx].isRetest(), sBinID, hBinID); 
				}
			}

		} else { _SLEEP_MSEC_(2); }
	}

	if (m_callEndLot) invoke("End Lot", "wait_end_DUT_test", false);
	m_callEndLot = false;

	m_autoTestThreadHdl = NULL;
	return true;
}


bool curi_manager::rcStartTest(long site)
{
	endWaitSequence();
	std::map<long, cmos_PrecisionTimer>::iterator dtIter = m_dutTimers.find(site);
	cmos_PrecisionTimer &l_cTimer = ((dtIter != m_dutTimers.end())? dtIter->second : m_badTimer);

	l_cTimer.mark();

	if (m_pmgr.manualExecuteFlow()) {
		long devNum = -1;
		return m_pmi.deviceStart(site, devNum, false, 0, 0, 0, l_cTimer.getMarkTime(), l_cTimer.getDiffTime());
	}

	std::map<long, unsigned>::iterator sInfo = m_srm.find(site);
	if (sInfo == m_srm.end()) return false;

	unsigned idx = sInfo->second;

	long devNum = m_srl[idx].deviceNumber();
	if (devNum < 0) { devNum = m_nextDevNum; m_nextDevNum++; }
	m_pmi.deviceStart(site, devNum, isMappingEquipment(), m_srl[idx].x(), m_srl[idx].y(), m_srl[idx].z(), l_cTimer.getMarkTime(), l_cTimer.getDiffTime());
	m_srl[idx].deviceNumber(devNum);
	testingSite(site, devNum);
	return true;
}

bool curi_manager::rcEndTest(long site, long status, long sBin, long hBin, bool retest, const std::string &sBinID, const std::string &hBinID)
{
	endWaitSequence(); // Not really needed here, but just to be sure.
	std::map<long, cmos_PrecisionTimer>::iterator dtIter = m_dutTimers.find(site);
	cmos_PrecisionTimer &l_cTimer = ((dtIter != m_dutTimers.end())? dtIter->second : m_badTimer);

	l_cTimer.mark();

	if (m_pmgr.manualExecuteFlow()) {
		long devNum = -1;
		production_manager_interface::sitesReady l_sr(site, 0, 0, 0);
		l_sr.deviceNumber(-1);
		if (retest) l_sr.markRetest();

		return m_pmi.deviceEnd(l_sr, status, sBin, hBin, sBinID, hBinID, false, l_cTimer.getMarkTime(), l_cTimer.getDiffTime());
	}

	std::map<long, unsigned>::iterator sInfo = m_srm.find(site);
	if (sInfo == m_srm.end()) return false;

	unsigned idx = sInfo->second;

	long l_status = status;
	long l_sBin = sBin;
	long l_hBin = hBin;

	if (retest) m_srl[idx].markRetest();

	m_pmi.deviceEnd(m_srl[idx], l_status, l_sBin, l_hBin, sBinID, hBinID, isMappingEquipment(), l_cTimer.getMarkTime(), l_cTimer.getDiffTime());

	setEndTest(site, (endTestStatus) l_status, l_sBin, l_hBin, m_srl[idx].isRetest(), sBinID, hBinID);

	return true;
}


bool curi_manager::onRobotCondition(const std::string& condition)
{
	bool ok = true;
	production_manager_interface::ROBOT_SEQUENCE_CONDITION pmiCond = production_manager_interface::NO_SPECIFIC_CONDITION;
	
	if      (condition.compare("AutoIndexDUT") == 0)  pmiCond = production_manager_interface::INDEX_DEVICE_CONDITION;
	else if (condition.compare("AutoUnloadMap") == 0) pmiCond = production_manager_interface::END_MAP_CONDITION;
	else if (condition.compare("AutoEndLot") == 0)    pmiCond = production_manager_interface::END_LOT_CONDITION;
	else return false;

	try {
		ok = m_pmi.onRobotCondition(pmiCond);
	} catch (...) {ok = false;}
	return ok;
}

