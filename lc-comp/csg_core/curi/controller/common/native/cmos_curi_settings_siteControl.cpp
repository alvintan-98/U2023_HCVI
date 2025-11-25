#include "cmos_curi_internal.h"
#include <math.h>
#include <sstream>


using namespace curi::settings;


binModifier::binModifier() {
	m_errorBin = -1;
	m_minBin = 0;
	m_maxBin = -1;
	m_skipBin = -1;
	m_noTestBin = m_skipBin;
	m_simpleOffset = 0;
	m_complexModifier = false;
	std::string m_complex = "";
	m_binDataType = BIN_HEX;
}

binModifier::~binModifier() {
	// VS 6.0 does not have clear() in std::string
	#if (_MSC_VER > 1200)
	m_complex.clear();
	#endif
}

int32_t binModifier::validate(int32_t& bin) {
	if (m_complexModifier) {
		// Need math here.
	} else {
		bin += m_simpleOffset;
	}

	if (m_errorBin > -1) { // Only perform checks if the error bin is set, otherwise let the driver take care of it.
		if (bin < m_minBin) {bin = m_errorBin; return bin; } else if ((m_maxBin > 0) && (bin > m_maxBin)) {bin = m_errorBin; return 0; } // Using 0, as we must have at least one valid bin (system error)
	}

	switch (m_binDataType) {
	   case BIN_HEX: // Normal index, no need to change anything.
		   break;
	   case BIN_BCD:
		   {
			   static size_t bcdSize = sizeof(uint16_t) * 2; // Nibbles, not bytes.
			   if (bin > (pow(10.0, (int)bcdSize) - 1)) bin = m_errorBin;
			   else {
				   // Lets just use string manulipation to get the 4 chars.
				   char bcdBuf[32];
				   size_t i = 0, len = 0;
				   sprintf(bcdBuf, "%d", bin);
				   len = strlen(bcdBuf); // Should never be larger than bcdSize due to check above.
				   for (i = 0, bin = 0; i < len; i++) bin |= ((bcdBuf[(len - i - 1)] - '0') << (4 * i));
			   }
		   }
		   break;
	   case BIN_PARALLEL:
		   if (bin < static_cast<int32_t>(sizeof(bin) * 8)) bin = 0x01 << (bin - 1);
		   else bin = m_errorBin;
		   break;
	   case BIN_BINARY:
		   if (bin) bin = 0x01; // First line in hex mode.
		   else bin = 0x00;
		   break;
	}
	return bin;
}

bool binModifier::setDefaults(int32_t errorBin, const std::string& modifier, const std::string& minBin, const std::string& maxBin, const std::string& skipBin, const std::string& noTestBin, const std::string& binDataType) {

	bool ok = true;

	try {
		m_errorBin = errorBin;
		if ((minBin.length() > 0) && (_STRNICMP_("FAIL", minBin.c_str()) != 0)) sscanf(minBin.c_str(), "%d", &m_minBin);
		if ((maxBin.length() > 0) && (_STRNICMP_("FAIL", maxBin.c_str()) != 0)) sscanf(maxBin.c_str(), "%d", &m_maxBin);
		if ((skipBin.length() > 0) && (_STRNICMP_("FAIL", skipBin.c_str()) != 0)) sscanf(skipBin.c_str(), "%d", &m_skipBin);
		if ((noTestBin.length() > 0) && (_STRNICMP_("FAIL", noTestBin.c_str()) != 0)) sscanf(noTestBin.c_str(), "%d", &m_noTestBin);
		// Need to check for complex modifies also
		if ((modifier.length() > 0) && (_STRNICMP_("complex", modifier.c_str()) != 0)) {
			if (_STRNICMP_("FAIL", modifier.c_str()) != 0) sscanf(modifier.c_str(), "%d", &m_simpleOffset);
		}
		if (_STRNICMP_("Parallel", binDataType.c_str()) == 0) m_binDataType = BIN_PARALLEL;
		else if (_STRNICMP_("HEX", binDataType.c_str()) == 0) m_binDataType = BIN_HEX;
		else if (_STRNICMP_("BCD", binDataType.c_str()) == 0) m_binDataType = BIN_BCD;
		else if (_STRNICMP_("Binary", binDataType.c_str()) == 0) m_binDataType = BIN_BINARY;
		else m_binDataType = BIN_HEX; // Set the default

	}
	catch (...) {ok = false; }
	return ok;
}

siteControl::siteControl(curi::settings::variableAccess& allVars) : 
		m_crit(true),
		m_allVars(allVars),
		m_binnerSem(false), // unlocked, need SOT before binning is ready.
	    m_readyToTest(true),
		m_equipmentAvailableForPolling(true) // Locked, release when equipment is loaded
{
	m_isZeroBased = true;
	m_EquipmentSitesSupported = 0;
	m_allPass = true;
	m_equipmentSitesAvailable.clear();
	m_binsCollected.clear();

	m_evtMgr = NULL;
	m_nextDeviceNumber = 1;
	m_seedResetFlags = true;
	m_allSiteRetestFlag = false;
	m_anySiteRetestFlag = false;

	m_sitesAvailableForTest.clear();

	m_waitForBinsTimeout = 3 * 60 * 1000; // 3 hours
	m_numAsyncGroups = 1;
	m_maxSyncGroupSize = 1;

	m_asyncGroupTriggerProcessed.resize(m_numAsyncGroups, false);
	m_asyncGroupTimers.resize(m_numAsyncGroups + 1);
	m_asyncIndexTimers.resize(m_numAsyncGroups + 1);
	m_currentSyncGroups.resize(m_numAsyncGroups + 1);
	m_forceSot = false;

	m_maxTestTime = 0;
	m_userTestCtrl = false;
	m_doAllUserTestStart = false;
	m_releasePollingOnEnable = false;
	m_delayTestStart = false;

	m_crit.release();
}

siteControl::~siteControl() {
	curi::utilities::MutexEntryLock l(m_crit);
	for (size_t idx = 0; idx < m_currentSyncGroups.size(); idx++) {
		try { m_currentSyncGroups[idx].clear(); }
		catch (...) {}
	}

	try { m_equipmentSitesAvailable.clear(); }
	catch (...) {}
	try { m_asyncGroupTriggerProcessed.clear(); }
	catch (...) {}
	try { m_asyncGroupTimers.clear(); }
	catch (...) {}
	try { m_asyncIndexTimers.clear(); }
	catch (...) {}
	try { m_currentSyncGroups.clear(); }
	catch (...) {}

	try { m_binsCollected.clear(); }
	catch (...) {}
	try { m_allSites.clear(); }
	catch (...) {}
}

void siteControl::reset(void) {
	curi::utilities::MutexEntryLock l(m_crit);

	m_equipmentAvailableForPolling.accessIfNoLock();
	m_isZeroBased = true;
	m_EquipmentSitesSupported = 0;
	m_allPass = true;
	m_maxTestTime = 0;

	size_t idx = 0;

	for (idx = 0; idx < m_currentSyncGroups.size(); idx++) {
		try { m_currentSyncGroups[idx].clear(); }
		catch (...) {}
	}

	try { m_equipmentSitesAvailable.clear(); }
	catch (...) {}

	try { m_binsCollected.clear(); }
	catch (...) {}


	m_nextDeviceNumber = 1;
	m_seedResetFlags = true;
	m_allSiteRetestFlag = false;
	m_anySiteRetestFlag = false;

	m_sitesAvailableForTest.clear();

	m_readyToTest.accessIfNoLock();
	m_binnerSem.releaseIfLock();

	if (m_sitesTesting.size() > 0) m_sitesTesting.clear();
	if (m_sitesAvailableForTest.size() > 0) m_sitesAvailableForTest.clear();

	clearAllActiveTests();


	for (idx = 0; idx < m_asyncGroupTriggerProcessed.size(); idx++) m_asyncGroupTriggerProcessed[idx] = false;
	for (idx = 0; idx < m_asyncGroupTimers.size(); idx++) {
		m_asyncGroupTimers[idx].reStart();
		m_asyncIndexTimers[idx].reStart();
	}
	m_forceSot = false;
	m_doAllUserTestStart = false;
	m_releasePollingOnEnable = false;
	m_delayTestStart = false;
}

bool siteControl::triggerGroup(commandEventManager& evtMgr, bool startGroup) {
	curi::utilities::MutexEntryLock l(m_crit);

	std::vector<int32_t> l_groups;

	if (startGroup) {
		for (size_t idx = 0; idx < m_currentSyncGroups.size(); idx++) {
			if (m_currentSyncGroups[idx].size() && !m_asyncGroupTriggerProcessed[idx]) {
				l_groups.push_back(idx);
				m_asyncGroupTriggerProcessed[idx] = true;
				m_asyncGroupTimers[idx].mark();
			}
		}
	} else { // Just turn them all off for now, will add in async shortly.
		for (size_t idx = 0; idx < m_asyncGroupTriggerProcessed.size(); idx++) {
			if (m_asyncGroupTriggerProcessed[idx]) {
				l_groups.push_back(idx);
				m_asyncGroupTriggerProcessed[idx] = false;
				m_asyncGroupTimers[idx].mark();
			}
		}

	}

	if (l_groups.size() > 0) {
		for (size_t idx = 0; idx < l_groups.size(); idx++) {
			commandEventManager::stackElement *ivkRet = evtMgr.getCommandStack().getNextAvailable();
			ivkRet->cmd(startGroup ? "SYNC START GROUP" : "SYNC END GROUP");
			ivkRet->setEvent(startGroup ? START_SYNC_GROUP : END_SYNC_GROUP);
            int32_t rNum = l_groups[idx];
			ivkRet->referenceNumber(rNum);
            std::vector<CURI_LONG>& vec = ivkRet->referenceLongVec();
            if (vec.size() > 0) try { vec.clear(); } catch (...) {}
            SiteStatusPtrMap::iterator iter;
            for (iter = m_currentSyncGroups[rNum].begin(); iter != m_currentSyncGroups[rNum].end(); iter++) {
                vec.push_back(iter->first);
            }
			ivkRet->setTimeStamp(m_asyncGroupTimers[l_groups[idx]].getMarkTime());
			ivkRet->setRunTime(m_asyncGroupTimers[l_groups[idx]].getDiffTime());
			evtMgr.getCommandStack().push(ivkRet);
		}
	}

	return (l_groups.size() > 0);
}

bool siteControl::sitesTesting(commandEventManager& evtMgr, const i2iMap& siteMap) {
	curi::utilities::MutexEntryLock l(m_crit);

	bool startTest = false;
	i2iMap::const_iterator siteCheck;

	bool didGroupTrigger = false;

	for (siteCheck = siteMap.begin(); siteCheck != siteMap.end(); siteCheck++) {
		startTest |= sitesTesting(evtMgr, siteCheck->second, didGroupTrigger, true, l.locked());
	}


	return startTest;
}

bool siteControl::sitesTesting(commandEventManager& evtMgr, int32_t site, bool& didGroupTrigger, bool groupMember, bool haveLock) {
	curi::utilities::MutexEntryLock l(m_crit, 0, !haveLock);

	bool l_validSite = false;
	siteTestStatus& cSite = getSite(site, l_validSite, false, true);
	if (!l_validSite) return false;

	m_readyToTest.accessIfNoLock();

	if (cSite.inTest()) return false; // already in test, so not allowed.

	SiteStatusPtrMap::iterator sAvail = m_sitesAvailableForTest.find(site);
	if (m_sitesAvailableForTest.end() == sAvail) return false;

	siteTestStatus *stp = sAvail->second;
	m_sitesAvailableForTest.erase(sAvail);

	stp->deviceTimer().mark();

    m_binnerSem.accessIfNoLock();

	if (!cSite.inTest(true)) {
		binInfo bi;
		bi.siteNumber = cSite.equipmentSite(true);
		bi.status = TEST_NO_TEST;
		bi.hardBin = m_hardBinModifier.noTestBin();
		bi.softBin = m_softBinModifier.noTestBin();
		bi.retest = false;
		bi.hardBinID = "NoTestSoftBin";
		bi.softBinID = "NoTestHardBin";

		m_binsCollected[site] = bi;
		return false; // site may be marked as inactive.
	} else {
		m_sitesTesting[site] = stp;
		try { m_currentSyncGroups[cSite.asyncID()][site] = stp; }
		catch (...) {}
	}

	if (groupMember && !didGroupTrigger) { // So sequencing same in all.
		triggerGroup(evtMgr, true);
		didGroupTrigger = true;
	}
	if (!groupMember) triggerGroup(evtMgr, true);

	// This is the wrong place to populate these events,
	// they should happen after the modify sites ready event and
	// before getSitesReady returns the active sites.
	// This is to allow the retest and device number to be updated,
	// they cannot be updated from this location.
	// It is just here to allow a quick test of the logic.
	commandEventManager::stackElement *sot = evtMgr.getCommandStack().getNextAvailable();
	sot->cmd("Start Of Test");
	sot->setEvent(START_DEVICE);
	sot->setSite(stp->testerSite());
	sot->referenceCounter(stp->deviceNumber());
	sot->referenceBoolean(stp->retestFlag());
	sot->setTimeStamp(stp->deviceTimer().getMarkTime());
	// sot->setRunTime(stp->indexTimer().getDiffTime());
	sot->setRunTime(m_asyncIndexTimers[stp->asyncID()].getDiffTime());
	std::vector<CURI_LONG> & lEquip = sot->referenceLongVec();
	lEquip.push_back(stp->equipmentSite());
	if (isMapping()) {
		int32_t x, y, z;
		getSiteLocation(stp->equipmentSite(), x, y, z);
		lEquip.push_back(x);
		lEquip.push_back(y);
		lEquip.push_back(z);
	}

	evtMgr.getCommandStack().push(sot);

	return true;
}


int32_t siteControl::siteSerialNumber(int32_t site, int32_t serNum, bool equipmentSite, bool redirectSite) {
	bool l_validSite = false;
	siteTestStatus& cSite = getSite(site, l_validSite, equipmentSite, redirectSite);
	return cSite.deviceNumber();
}

bool siteControl::clearAllActiveTests(void) {
	curi::utilities::MutexEntryLock l(m_crit);

	m_sitesAvailableForTest.clear();
	m_sitesTesting.clear();

	i2iMap::iterator iter;
	for (iter = m_equipmentSitesAvailable.begin(); iter != m_equipmentSitesAvailable.end(); iter++) iter->second = 0;

	SiteStatusMap::iterator si;
	for (si = m_allSites.begin(); si != m_allSites.end(); si++) {
		si->second.inTest(false);
	}

	m_binsCollected.clear();

	size_t idx = 0;

	for (idx = 0; idx < m_asyncGroupTriggerProcessed.size(); idx++) {
		try { m_asyncGroupTriggerProcessed[idx] = false; }
		catch (...) {}
	}
	for (idx = 0; idx < m_currentSyncGroups.size(); idx++) {
		try { m_currentSyncGroups[idx].clear(); }
		catch (...) {}
	}

	m_readyToTest.accessIfNoLock();
	m_binnerSem.releaseIfLock();

	return true;

}

bool siteControl::removeUnsupportedEquipmentSites(void) {
	curi::utilities::MutexEntryLock l(m_crit);

	// Will remove any sites that are not declared by the equipment module with sitesSupported(), ie spurious noise triggering TTL lines of non existant sites.
	i2iMap::iterator testCheck, nextCheck;
	for (testCheck = m_equipmentSitesAvailable.begin(); testCheck != m_equipmentSitesAvailable.end(); testCheck = nextCheck) {
		nextCheck = testCheck; ++nextCheck;
		bool l_validSite = false;
		getSite(testCheck->first, l_validSite, true, true);
		if (!l_validSite) m_equipmentSitesAvailable.erase(testCheck);
	}
	return (m_equipmentSitesAvailable.size() > 0);
}

bool siteControl::updateActiveSites(bool haveActiveSites, commandEventManager& evtMgr, curi::plugins::equipment& eq, curi::utilities::CmutexCtrl& interfaceAccess) {
	curi::utilities::MutexEntryLock l(m_crit);

	if (!haveActiveSites) return false;

	bool haveValid = sitesAvailableForTest();
	bool processGroup = haveValid;
	int32_t site = 0;
	i2iMap::iterator testCheck;
	std::vector<bool> needIdx;
	needIdx.resize(m_asyncIndexTimers.size(), true);

	for (testCheck = m_equipmentSitesAvailable.begin(); testCheck != m_equipmentSitesAvailable.end(); testCheck++) {
		if (testCheck->second != 0) {
			site = testCheck->first;  // Physcial equipment site
			processGroup = true;
			bool l_validSite = false;
			siteTestStatus& cSite = getSite(site, l_validSite, true, true);

			if (cSite.asyncID() > -1) {
			    if (needIdx[cSite.asyncID()]) {
				    needIdx[cSite.asyncID()] = false;
				    m_asyncIndexTimers[cSite.asyncID()].mark();
			    }
			}
            cSite.indexTimer().mark();

			if (l_validSite && cSite.activeSite() && !cSite.inTest()) { // Tester has the site
				m_sitesAvailableForTest[cSite.testerSite()] = cSite.getPtr();
				bool isRetest = (testCheck->second > 1);
				haveValid = true;
				setGlobalRetestFlags(isRetest);
				if (isRetest) cSite.retestFlag(true);
				cSite.updateDeviceNumber(m_nextDeviceNumber);
				cSite.updateRetestFlag(m_allSiteRetestFlag);
			} else { // Bin to bad site.
				#if 1
				m_binnerSem.accessIfNoLock();
				testCheck->second = 0;
				binInfo bi;
				bi.siteNumber = site; // Physcial equipment site
				bi.status = TEST_NO_TEST;
				bi.hardBin = m_hardBinModifier.noTestBin();
				bi.softBin = m_softBinModifier.noTestBin();
				bi.retest = false;
				bi.hardBinID = "NoTestSoftBin";
				bi.softBinID = "NoTestHardBin";
				m_binsCollected[site] = bi;
				#endif
			}
			testCheck->second = 0; // Reset for next round.
		}
	}

	if (haveValid && isMapping()) {
		CURI_LONG x = 0, y = 0, z = 0; // Change this later
		try {
			LockIt ifLock(interfaceAccess);
			bool b = eq.getFirstSiteCoOrdinates(x, y, z);
			if (b) setSiteLocation(x, y, z);
		}
		catch (...) { }
	}

	if (processGroup){
		commandEventManager::stackElement *ivkRet = m_evtMgr->getCommandStack().getNextAvailable();
		if (ivkRet) {
			ivkRet->cmd("MODIFY SITES READY");
			ivkRet->setEvent(MODIFY_SITES_READY);
			m_evtMgr->getCommandStack().push(ivkRet);
		}
    }

	if (!haveValid && m_binsCollected.size() > 0) {
		//		triggerGroup(evtMgr, true);
		//		triggerGroup(evtMgr, false);
	}
	return haveValid;
}

bool siteControl::processModifiedSites(std::vector<CURI_LONG>& inVector, std::vector<bool>& testDut, std::vector<bool>& binOut, bool redoArrays) {
	curi::utilities::MutexEntryLock l(m_crit);

	if (m_sitesAvailableForTest.size() < 1) return true;
	bool ok = true;
	size_t i, j;
	for (i = 0, j = 0; i < inVector.size(); i++) {
		try {
			SiteStatusPtrMap::iterator sIter = m_sitesAvailableForTest.find(inVector[i]);

			if (m_sitesAvailableForTest.end() != sIter) {
				if (testDut[i]) {
					if (redoArrays) inVector[j] = inVector[i];
					j++;
				} else {
					m_binnerSem.accessIfNoLock();

					int32_t whichSite = sIter->second->testerSite();
					if (binOut[i]) {
						// Set testing and bin info.
						binInfo bi;
						bi.siteNumber = whichSite;
						bi.status = TEST_SKIP;
						bi.hardBin = m_hardBinModifier.skipBin();
						bi.softBin = m_softBinModifier.skipBin();
						bi.retest = false;
						bi.hardBinID = "SkipSoftBin";
						bi.softBinID = "SkipHardBin";

						m_binsCollected[whichSite] = bi;

						try { m_currentSyncGroups[sIter->second->asyncID()][whichSite] = sIter->second; }
						catch (...) {}


					} else {
						// Set Error testing and bin info.
						binInfo bi;
						bi.siteNumber = whichSite;
						bi.status = TEST_NO_TEST;
						bi.hardBin = m_hardBinModifier.noTestBin();
						bi.softBin = m_softBinModifier.noTestBin();
						bi.retest = false;
						bi.hardBinID = "NoTestSoftBin";
						bi.softBinID = "NoTestHardBin";

						m_binsCollected[whichSite] = bi;

					}
					m_sitesAvailableForTest.erase(sIter);
				}
			}
		}
		catch (...) {ok = false; }

	}
	if (redoArrays && (i != j)) {
		try {
			inVector.resize(j, 0);
			testDut.clear(); testDut.resize(j, true);
			binOut.clear(); testDut.resize(j, true);
		}
		catch (...) {ok = false; }
	}

	return ok;
}

bool siteControl::EndTest(commandEventManager& evtMgr, const binInfoArray& bins, bool endMissing) {
	curi::utilities::MutexEntryLock l(m_crit);

	if (!m_binsCollected.size() &&
		!m_sitesTesting.size() &&
		!m_sitesAvailableForTest.size() &&
		!m_binnerSem.lockStatus()) return false; // tester sent a site that is not testing, dual site program on single site handler etc.

	binInfoArray::const_iterator siteCheck;
	int32_t asyncGroup = 0;
	for (siteCheck = bins.begin(); siteCheck != bins.end(); siteCheck++) {
		int cs = siteCheck->second.siteNumber;
		bool l_validSite = false;
		siteTestStatus& cSite = getSite(cs, l_validSite, false, true);
		asyncGroup = cSite.asyncID();

		if (asyncGroup > -1) m_asyncIndexTimers[asyncGroup].reStart(); // will update till last site marked, need this to be in BinOut section, move when ready.

		if (l_validSite) {
			if (cSite.inTest()) {
				cSite.deviceTimer().mark();
				cSite.indexTimer().mark();
				SiteStatusPtrMap::iterator sIter = m_sitesTesting.find(cs);
				if (m_sitesTesting.end() != sIter) m_sitesTesting.erase(sIter);

				if (siteCheck->second.status != TEST_PASS) m_allPass = false;
				cSite.inTest(false);

				m_binsCollected[cSite.equipmentSite()] = siteCheck->second;
				setGlobalRetestFlags(siteCheck->second.retest);
				if (siteCheck->second.retest) cSite.retestFlag(siteCheck->second.retest);
                // moved this over to the event queue processor.
				// evtMgr.deviceTested(cSite.deviceNumber(), cs, cSite.retestFlag());
				commandEventManager::stackElement *eot = evtMgr.getCommandStack().getNextAvailable();
				eot->cmd("End Of Test");
				eot->setEvent(END_DEVICE);
				eot->setSite(cSite.testerSite());
				eot->referenceCounter(cSite.deviceNumber());
				eot->referenceBoolean(cSite.retestFlag());
				eot->setTimeStamp(cSite.deviceTimer().getMarkTime());
				eot->setRunTime(cSite.deviceTimer().getDiffTime());
				std::vector<CURI_LONG> & lEquip = eot->referenceLongVec();
				lEquip.push_back(cSite.equipmentSite());
				if (isMapping()) {
					int32_t x, y, z;
					getSiteLocation(cSite.equipmentSite(), x, y, z);
					lEquip.push_back(x);
					lEquip.push_back(y);
					lEquip.push_back(z);
				}
				evtMgr.getCommandStack().push(eot);
			}
		}
	}

	if (endMissing) {
		SiteStatusPtrMap::iterator sIter;
		for (sIter = m_sitesTesting.begin(); sIter != m_sitesTesting.end(); sIter++) {
			m_allPass = false; // if we get here, then a fail for sure.
			binInfo bi;
			bi.siteNumber = sIter->second->testerSite();
			bi.status = TEST_NO_TEST;
			bi.hardBin = m_hardBinModifier.noTestBin();
			bi.softBin = m_softBinModifier.noTestBin();
			bi.retest = false;
			bi.hardBinID = "NoTestSoftBin";
			bi.softBinID = "NoTestHardBin";
			m_binsCollected[bi.siteNumber] = bi;
		}
		try { m_sitesTesting.clear(); }
		catch (...) {} // it's a pointer map, values above set.
		try { m_sitesAvailableForTest.clear(); }
		catch (...) {} // Ending missing.
	}

	return ((0 == m_sitesTesting.size()) && (0 == m_sitesAvailableForTest.size()));
}

bool siteControl::EndTest(commandEventManager& evtMgr, int32_t site, endTestStatus status, int32_t softBin, int32_t hardBin, bool retest, const std::string& softBinID, const std::string& hardBinID) {
	binInfo bi;
	bi.siteNumber = site;
	bi.status = status;
	if (status != TEST_PASS) m_allPass = false;
	bi.hardBin = hardBin;
	bi.softBin = softBin;
	bi.retest = retest;
	bi.hardBinID = hardBinID;
	bi.softBinID = softBinID;

	binInfoArray l_bi;
	l_bi.clear();
	l_bi[site] = bi;

	return EndTest(evtMgr, l_bi);
}

bool siteControl::setTesterSiteInfo(const siteInfoArray& info) {
	curi::utilities::MutexEntryLock l(m_crit);

	// First check if we are testing any sites, if so, then
	// this function is not allowed at this time.

	for (size_t idx = 0; idx < m_currentSyncGroups.size(); idx++) if (m_currentSyncGroups[idx].size() > 0) return false;

	try { m_sitesAvailableForTest.clear(); }
	catch (...) {}
	try { m_sitesTesting.clear(); }
	catch (...) {}
	try { m_binsCollected.clear(); }
	catch (...) {}

	// Clear out any old tester info.
	SiteStatusMap::iterator sStat;
	for (sStat = m_allSites.begin(); sStat != m_allSites.end(); sStat++) {
		sStat->second.setTesterSite(-1);
	}

	siteInfoArray::const_iterator siteCheck;

	m_maxSyncGroupSize = 1;
	m_numAsyncGroups = 1;

	int32_t tSiteCount = 0;
	std::map<int32_t, bool> l_syncGroups, l_asyncGroups;
	for (siteCheck = info.begin(); siteCheck != info.end(); siteCheck++) {
		int cs = siteCheck->siteNumber;
		try {
			l_syncGroups[siteCheck->syncID] = true;
			l_asyncGroups[siteCheck->asyncID] = true;
			sStat = m_allSites.find(cs);

			if (m_allSites.end() == sStat) m_allSites[cs] = siteTestStatus(cs, siteCheck->syncID, siteCheck->asyncID);
			else sStat->second.setTesterSite(cs, siteCheck->syncID, siteCheck->asyncID);
			tSiteCount++;
		}
		catch (...) {}
	}

	int32_t l_aoff = 0;
	if (l_syncGroups.size()) {
		m_maxSyncGroupSize = l_syncGroups.rbegin()->first;
		if (0 == (l_syncGroups.begin()->first)) m_maxSyncGroupSize++;
	} else m_maxSyncGroupSize = 1;
	if (l_asyncGroups.size()) {
		m_numAsyncGroups = l_asyncGroups.rbegin()->first;
		l_aoff = (l_asyncGroups.begin()->first); // Allows for first async group to be non zero based.
		if (l_aoff < 0) l_aoff *= -1; // safty check for neg nums.
		if (!l_aoff) m_numAsyncGroups++; // allow for zero based groupings.
	} else {
		m_numAsyncGroups = 1;
	}

	m_asyncGroupTriggerProcessed.resize(m_numAsyncGroups + l_aoff + 1, false);
	m_asyncGroupTimers.resize(m_numAsyncGroups + l_aoff + 1);
	m_asyncIndexTimers.resize(m_numAsyncGroups + l_aoff + 1);
	m_currentSyncGroups.resize(m_numAsyncGroups + l_aoff + 1);


	rescanRedirectSites(true);

	return (tSiteCount > 0 ? true : false);
}

bool siteControl::sitesSupported(int32_t numberOfSites) {
	curi::utilities::MutexEntryLock l(m_crit);

	m_equipmentSitesAvailable.clear();
	m_EquipmentSitesSupported = 0;

	resetMappingSiteOffsets(numberOfSites, m_isZeroBased);

	int32_t idx = 0;
	if (!m_isZeroBased) {
		numberOfSites++; // Inc the local copy.
		idx++; // Start from 1
	}

	SiteStatusMap::iterator es;

	for (es = m_allSites.begin(); es != m_allSites.end(); es++) {
		es->second.setEquipmentSite(-1);
	}


	for (; idx < numberOfSites; idx++) {
		try {
			m_equipmentSitesAvailable[idx] = 0;
			es = m_allSites.find(idx);
			if (m_allSites.end() == es) m_allSites[idx] = siteTestStatus(idx); // Not active on tester, but create place holder.
			else es->second.setEquipmentSite(idx);
			m_EquipmentSitesSupported++;
		}
		catch (...) {}
	}

	rescanRedirectSites(false);
	return (m_EquipmentSitesSupported > 0);
}

bool siteControl::rescanRedirectSites(bool testerSide, bool lookupTranslation) {
	SiteStatusMap::iterator sStat;

	// brute force rebuild of redirection maps, this funtion is not called that often
	// , ie once per lot, to try optimziation tricks.
	try { m_allTesterSites.clear(); }
	catch (...) {}
	try { m_allTesterRedirectSites.clear(); }
	catch (...) {}
	try { m_allEquipSites.clear(); }
	catch (...) {}
	try { m_allEquipRedirectSites.clear(); }
	catch (...) {}

	int32_t s = -1;
	for (sStat = m_allSites.begin(); sStat != m_allSites.end(); sStat++) {
		if ((s = sStat->second.equipmentSite(false)) > -1) m_allEquipSites[s] = sStat->second.getPtr();
		if ((s = sStat->second.equipmentSite(true)) > -1) m_allEquipRedirectSites[s] = sStat->second.getPtr();
		if ((s = sStat->second.testerSite(false)) > -1) m_allTesterSites[s] = sStat->second.getPtr();
		if ((s = sStat->second.testerSite(true)) > -1) m_allTesterRedirectSites[s] = sStat->second.getPtr();
	}

	if (lookupTranslation) {
		std::string l_lookupTranslations("Tester Site Translation");
		if (!testerSide) l_lookupTranslations = "Equipment Site Translation";
		bool l_noTranslation = true;
		m_allVars.get(l_lookupTranslations, l_noTranslation);

		if (!l_noTranslation) {
			// going to scan translation.
			int32_t l_listSize = 0;
			std::vector<std::string> l_listHeaders;
			m_allVars.getListInfo(l_lookupTranslations, l_listSize, l_listHeaders);
			if (l_listSize > 0) { // not really using the info, could be bypassed, but allows testing of logic in a non critical timing function.
				std::vector<std::string> l_fromSites, l_toSites;
				m_allVars.getList(l_lookupTranslations, "from", l_fromSites);
				m_allVars.getList(l_lookupTranslations, "to", l_toSites);
				if (l_fromSites.size()) {
					for (sStat = m_allSites.begin(); sStat != m_allSites.end(); sStat++) {
						if (testerSide) sStat->second.redirectTesterSite(-1);
						else sStat->second.redirectEquipmentSite(-1);
					}
				}
				for (size_t idx = 0; idx < l_fromSites.size(); idx++) {
					int32_t fromSiteL = -1, toSiteL = -1;
					if ((1 == sscanf(l_fromSites[idx].c_str(), "%d" , &fromSiteL)) && (1 == sscanf(l_toSites[idx].c_str(), "%d", &toSiteL))) {
						SiteStatusPtrMap::iterator l_findSite;
						if (testerSide) {
							l_findSite = m_allTesterSites.find(fromSiteL);
							if ((l_findSite != m_allTesterSites.end()) && (NULL != l_findSite->second)) l_findSite->second->redirectTesterSite(toSiteL);
						} else {
							l_findSite = m_allEquipSites.find(toSiteL);
							if ((l_findSite != m_allEquipSites.end()) && (NULL != l_findSite->second)) l_findSite->second->redirectEquipmentSite(fromSiteL);
						}
					}
				}
			}
			// Simple 2 pass
			return rescanRedirectSites(testerSide, false);
		}
	}

	return true;
}

binInfoArray& siteControl::updateBins(binInfoArray& bins) {
	binInfoArray::iterator siteCheck;

	for (siteCheck = bins.begin(); siteCheck != bins.end(); siteCheck++) {
		try { siteCheck->second.siteNumber = siteCheck->first; }
		catch (...) {}

		// sync back numbers, was not done ealier to allow hook modification.
		if (siteCheck->second.status == TEST_SKIP) {
			// Need callback for skip updates.
		} else {
			int32_t tempHardBin, tempSoftBin;
			tempHardBin = siteCheck->second.hardBin;
			tempSoftBin = siteCheck->second.softBin;
			m_hardBinModifier.validate(tempHardBin);
			m_softBinModifier.validate(tempSoftBin);
			siteCheck->second.hardBin = tempHardBin;
			siteCheck->second.softBin = tempSoftBin;
		}
	}

	return bins;
}

bool siteControl::BinOut(commandEventManager& evtMgr, curi::plugins::equipment& eq, bool validEquip, bool& allPass, bool singleShot) {
	curi::utilities::MutexEntryLock l(m_crit);

	bool b = true;

	allPass = m_allPass;

	try {
		const binInfoArray& l_bins = updateBins(m_binsCollected);
		if (validEquip && (l_bins.size() > 0)) {
			if (!singleShot) b = eq.BinOut(l_bins);
		}
	}
	catch (...) {b = false; }

	triggerGroup(evtMgr, false);

	return b;
}

binInfo& siteControl::binCollected(int32_t site, binInfo& inBin) {
	curi::utilities::MutexEntryLock l(m_crit);

	inBin.siteNumber = -1;
	inBin.status = TEST_NO_TEST;

	binInfoArray::iterator binIter = m_binsCollected.find(site);

	if (m_binsCollected.end() != binIter) {
		memcpy(&inBin, &binIter->second, (sizeof(int32_t) * 3) + sizeof(endTestStatus) + sizeof(bool));
		inBin.hardBinID = binIter->second.hardBinID;
		inBin.softBinID = binIter->second.softBinID;
	}

	return inBin;
}

void siteControl::clearCollectedBins(void) {
	curi::utilities::MutexEntryLock l(m_crit);

	m_binsCollected.clear();

	if (m_binnerSem.lockStatus()) {
		for (size_t idx = 0; idx < m_currentSyncGroups.size(); idx++) m_currentSyncGroups[idx].clear();
		i2iMap::iterator iter;
		for (iter = m_equipmentSitesAvailable.begin(); iter != m_equipmentSitesAvailable.end(); iter++) iter->second = 0;

		try { m_sitesTesting.clear(); }
		catch (...) {}
		try { m_sitesAvailableForTest.clear(); }
		catch (...) {}
		m_binnerSem.release();
	}
}


void siteControl::clearCollectedBins(uint32_t reference) {
	curi::utilities::MutexEntryLock l(m_crit);
	if (reference > (m_currentSyncGroups.size() - 1)) {
		clearCollectedBins(); // Clear all and return.
		return;
	}

	if (m_binnerSem.lockStatus()) {
		SiteStatusPtrMap& refList = m_currentSyncGroups[reference];

		binInfoArray::iterator delBinIter = m_binsCollected.end();
		binInfoArray::iterator binIter = m_binsCollected.begin();
		SiteStatusPtrMap::iterator grpIter;

		while (binIter != m_binsCollected.end()) {
			SiteStatusPtrMap::iterator cs = m_allEquipRedirectSites.find(binIter->second.siteNumber);
			if ((cs != m_allEquipRedirectSites.end()) && (grpIter = refList.find(cs->second->testerSite())) != refList.end()) {
				delBinIter = binIter; // move reference for delete operation
				binIter++;
				try { m_binsCollected.erase(delBinIter); }
				catch (...) {}
				try { refList.erase(grpIter); }
				catch (...) {}

			} else binIter++;
		}

		std::vector<int> l_toDelete;
		if (m_binsCollected.size() > 0) { // check for skip and test no test
			for (binIter = m_binsCollected.begin(); binIter != m_binsCollected.end(); binIter++) {
				bool l_validSite = false;
				siteTestStatus& cSite = getSite(binIter->second.siteNumber, l_validSite, true, false);

				// Was in the list because of some other reason, such as handler indiciating a
				// site that the tester does not have was active.
				if (!l_validSite || !cSite.activeSite()) l_toDelete.push_back(binIter->first);
			}
		}
		for (size_t idx = 0; idx < l_toDelete.size(); idx++) {
			binIter = m_binsCollected.find(l_toDelete[idx]);
			if (m_binsCollected.end() != binIter) m_binsCollected.erase(binIter);
		}
	}

	if (m_binsCollected.size() < 1) {
		m_allPass = true; 
		m_binnerSem.releaseIfLock();
		if (!m_doAllUserTestStart) m_equipmentAvailableForPolling.releaseIfLock();
		else m_releasePollingOnEnable = true;
	}
}

bool siteControl::forceSiteStart(const std::string& siteList, commandEventManager& evtMgr, curi::plugins::equipment& eq, curi::utilities::CmutexCtrl& interfaceAccess) {
	curi::utilities::MutexEntryLock l(m_crit);

	bool ok = true;

	if ((m_sitesTesting.size() > 0) || (m_binsCollected.size() > 0)) return false;

	std::istringstream l_is(siteList);

	std::string l_chk;

	l_is >> l_chk;

	if (_STRNICMP_("Sites:", l_chk.c_str()) != 0) ok = false; // Failed start keyword.
	#if (defined(WINDOWS_CURI))
	int l_site = -1;
        #else
	int32_t l_site = -1;
	#endif
	if (ok) {
		while (!l_is.eof()) {
			l_is >> l_site;
			m_equipmentSitesAvailable[l_site] = 1;
			m_forceSot = true;
		}
	}

	return ok;
}
