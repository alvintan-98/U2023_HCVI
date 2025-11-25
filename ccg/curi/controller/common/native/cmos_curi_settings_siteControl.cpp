#include "cmos_curi_internal.h"
#include <sstream>


using namespace curi::settings;


binModifier::binModifier()
{
	m_errorBin = -1;
	m_minBin = 0;
	m_maxBin = -1;
	m_skipBin = -1;
	m_simpleOffset = true;
	m_complexModifier = false;
	std::string m_complex = "";
}

binModifier::~binModifier()
{
	// VS 6.0 does not have clear() in std::string
#if (_MSC_VER > 1200)
	m_complex.clear();
#endif
}

long binModifier::validate(long& bin)
{
	if (m_complexModifier) {
		// Need math here.
	}
	else {
		bin += m_simpleOffset;
	}

	if (m_errorBin > -1) { // Only perform checks if the error bin is set, otherwise let the driver take care of it.
		if (bin < m_minBin) bin = m_errorBin;
		else if ((m_maxBin > 0) && (bin > m_maxBin)) bin = m_errorBin; // Using 0, as we must have at least one valid bin (system error)
	}

	return bin;
}

bool binModifier::setDefaults(long errorBin, const std::string& modifier, const std::string& minBin, const std::string& maxBin, const std::string& skipBin)
{
	bool ok = true;

	try {
		m_errorBin = errorBin;
		std::stringstream l_io;
		l_io << minBin; l_io >> m_minBin; l_io.clear();
		l_io << maxBin; l_io >> m_maxBin; l_io.clear();
		l_io << skipBin; l_io >> m_skipBin; l_io.clear();
		// Need to check for complex modifies also
		if (_STRNICMP_("complex", modifier.c_str()) != 0) {
			l_io << modifier; l_io >> m_simpleOffset; l_io.clear();
		}
	} catch (...) { ok = false; }
	return ok;
}

siteControl::siteControl()
{
	m_testerSitesAvailable.clear();
	m_testingSites.clear();
	m_isZeroBased = true;
	m_haveEquipmentSites = false;
	m_allPass = true;
	m_equipmentSitesAvailable.clear();
	m_mySiA.clear();
	m_equipmentSiA.clear();
	m_binsCollected.clear();
	m_forceSiteStart.clear();

	m_nextDeviceNumber = 1;
	m_allSiteRetestFlag = false;

	
	m_inModifySitesReady = false;
	m_emptySiteList.clear();
	m_sitesAvailableForTest.clear();
	m_sitesAvailableForTestReturn.clear();


	m_compatSitesTesting.clear();
	m_syncSitesUnderTestCount = 0;
	m_groupTestStarted = false;
	m_asyncGrouping = false;
	m_numAsyncGroups = 1;
	m_asyncSitesUnderTestCount.resize(m_numAsyncGroups);
	m_asyncGroupTestStarted.resize(m_numAsyncGroups);
	for (long idx = 0; idx < m_numAsyncGroups; idx++) {
		m_asyncSitesUnderTestCount[idx] = 0;
		m_asyncGroupTestStarted[idx] = false;
	}

}

siteControl::~siteControl()
{
	m_testerSitesAvailable.clear();
	m_testingSites.clear();
	m_equipmentSitesAvailable.clear();
	m_mySiA.clear();
	m_equipmentSiA.clear();
	m_binsCollected.clear();
	m_forceSiteStart.clear();
}


bool siteControl::clearBins(void)
{
	m_binsCollected.clear();
	return true;
}


bool siteControl::sitesTesting(commandEventManager& evtMgr, const i2iMap& siteMap)
{
	bool startTest = false;

	i2iMap::const_iterator siteCheck;

	for (siteCheck = siteMap.begin(); siteCheck != siteMap.end(); siteCheck++) {
		startTest |= sitesTesting(evtMgr, siteCheck->second);
	}

	return startTest;
}

bool siteControl::sitesTesting(commandEventManager& evtMgr, long site)
{
	bool l_validSite = false;
	siteTestStatus& cSite = getSite(site, l_validSite);
	if (!l_validSite) return false;

	if (cSite.inTest()) return false; // already in test, so not allowed.

	// Verify that the site is in m_sitesAvailableForTest and remove it if it is.

	// Second is site, not first :( Re-work this later.
#if 0
	i2iMap::iterator sAvail = m_sitesAvailableForTest.find(site);
	if (sAvail == m_sitesAvailableForTest.end()) return false; // Site did not exist from equipment or force sites, return.
	// Now remove it from the list as we are about to test that site.
	m_sitesAvailableForTest.erase(sAvail);
#endif

	i2iMap::iterator sAvail = m_sitesAvailableForTest.begin();
	bool breakout = false;
	while (!breakout) {
		if (sAvail == m_sitesAvailableForTest.end()) breakout = true;
		else if (site == sAvail->second) {
			breakout = true;
			m_sitesAvailableForTest.erase(sAvail);
		}
		else sAvail++;
	}

	if (!cSite.inTest(true)) return false; // site may be marked as incactive.

	m_syncSitesUnderTestCount++;
	m_groupTestStarted = true;
	if (m_asyncGrouping) {
		// Get the async group number and update counters.
	}
	if (!m_binnerMutex.locked()) m_binnerMutex.access();

	return true;
}


long siteControl::siteSerialNumber(long site, long serNum)
{
	bool l_validSite = false;
	siteTestStatus& cSite = getSite(site, l_validSite);
	return cSite.deviceNumber();

//	return serNum;
}


bool siteControl::clearEquipmentSitesAvailable(void)
{
	i2iMap::iterator testCheck;

	for (testCheck = m_equipmentSitesAvailable.begin(); testCheck != m_equipmentSitesAvailable.end(); testCheck++) {
		testCheck->second = 0;
	}

	return true;
}

bool siteControl::clearAllActiveTests(void)
{
	clearEquipmentSitesAvailable();
	m_sitesAvailableForTest.clear();

	SiteStatusMap::iterator si;
	for (si = m_testingSites.begin(); si != m_testingSites.end(); si++) {
		si->second.inTest(false);
	}

	clearCollectedBins();

	return true;

}

bool siteControl::updateActiveSites(bool haveActiveSites, commandEventManager& evtMgr, curi::plugins::equipment& eq, mutexCtrl &interfaceAccess)
{
	// The haveActiveSites can be used if correctly filled by the equipment
	// driver.
	// m_sitesAvailableForTest.clear();
	if (!haveActiveSites) return false;

	int idx = 0, site = 0;
	i2iMap::iterator testCheck;

	for (testCheck = m_equipmentSitesAvailable.begin(); testCheck != m_equipmentSitesAvailable.end(); testCheck++) {
		if (testCheck->second != 0) {
			site = testCheck->first;
			bool l_validSite = false;
			siteTestStatus& cSite = getSite(site, l_validSite);

			if (l_validSite) { // Tester has the site
				if (cSite.activeSite()) {
					if (!cSite.inTest()) {
						m_sitesAvailableForTest[idx] = site;
						idx++;
						if (testCheck->second > 1) cSite.retestFlag(true);
						cSite.updateDeviceNumber(m_nextDeviceNumber);
						cSite.updateRetestFlag(m_allSiteRetestFlag);
					}
					else { // Handle missing sites for binning here. ie, single site test program, but equipment said site n is active
					}
				}
			}
		}
	}

	// We put this here as later when we add async sites back in, we
	// will want to decide if an async site needs the first site co-ords
	// updated.

	bool forceFail = false;
	if ((idx > 0) && isMapping()) {
		long x = 0, y = 0, z = 0; // Change this later
		try {
			LockIt ifLock(interfaceAccess);
		    bool b = eq.getFirstSiteCoOrdinates(x, y, z);
		    if (b) setSiteLocation(x, y, z);
			else forceFail = true;

		} catch (...) {forceFail = true;}
	}

#if 0
	if (forceFail) {
		sitesAvailable.clear();
		//m_equipmentSitesAvailable.clear();
		return false;
	}
#endif

	if (m_sitesAvailableForTest.size() > 0)	{
		bool b = false;
		commandEventManager::commandStack& cs = evtMgr.getCommandStack(b);
		if (!b) {
			m_inModifySitesReady = true;
			invokeReturn& ivkRet = cs.push_back(invokeReturn("MODIFY SITES READY"));
			ivkRet.setEvent(MODIFY_SITES_READY);
			evtMgr.releaseCommandStack();
		}
		// need to check if the stack would block, it never should, but....

	}



	return (idx == 0 ? false : true);
}


bool siteControl::groupComplete(void)
{
	// Later this will also check for async.
	if (m_groupTestStarted && (m_syncSitesUnderTestCount == 0)) {
		m_groupTestStarted = false;
		return true;
	}
	return false;
}

bool siteControl::EndTest(commandEventManager& evtMgr, const binInfoArray & bins)
{

	binInfoArray::const_iterator siteCheck;
	for (siteCheck = bins.begin(); siteCheck != bins.end(); siteCheck++) {
		int cs = siteCheck->second.siteNumber;
		if (siteCheck->second.status != TEST_PASS) m_allPass = false;
		bool l_validSite = false;
		siteTestStatus& cSite = getSite(cs, l_validSite);

		if (l_validSite) {
			if (cSite.inTest()) {
				cSite.inTest(false);
				m_syncSitesUnderTestCount--;
				if (m_asyncGrouping) {
					try {
//						m_asyncSitesUnderTestCount[inSite->second.asyncID()]--;
					} catch (...) {}
				}
				m_binsCollected[cs] = siteCheck->second;
				if (siteCheck->second.retest) cSite.retestFlag(siteCheck->second.retest);
				evtMgr.deviceTested(cSite.deviceNumber(), cs, cSite.retestFlag());
			}
		}
	}
	return groupComplete();
}

bool siteControl::EndTest(commandEventManager& evtMgr, long site, endTestStatus status, long softBin, long hardBin, bool retest, const std::string& softBinID, const std::string& hardBinID)
{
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

bool siteControl::setTesterSiteInfo(const siteInfoArray & info)
{
        // First check if we are testing any sites, if so, then
        // this function is not allowed at this time.

	if (m_syncSitesUnderTestCount > 0) return false;

	m_mySiA.clear();
	m_testerSitesAvailable.clear();
//	m_testingSites.clear();
	m_mySiA = info;

	// Clear out any old tester info.
	SiteStatusMap::iterator sStat;
	for (sStat = m_testingSites.begin(); sStat != m_testingSites.end(); sStat++) {
		sStat->second.testerSite(-1);
	}

	siteInfoArray::const_iterator siteCheck;

	for (siteCheck = info.begin(); siteCheck != info.end(); siteCheck++) {
		int cs = siteCheck->siteNumber;
		if (m_testerSitesAvailable.find(cs) == m_testerSitesAvailable.end()) {
			m_testerSitesAvailable[cs] = 1;
			sStat = m_testingSites.find(cs);
			if (sStat == m_testingSites.end()) m_testingSites[cs] = siteTestStatus(cs, siteCheck->syncID, siteCheck->asyncID);
			else sStat->second.testerSite(cs, siteCheck->syncID, siteCheck->asyncID);
		}
	}

	return (m_testerSitesAvailable.size() > 0 ? true : false);
}

bool siteControl::sitesSupported(long numberOfSites)
{
	if (numberOfSites < 1) return false;
	m_equipmentSitesAvailable.clear();
	// bool updateMapAlso = isMapping();
	resetMappingSiteOffsets(numberOfSites, m_isZeroBased);

	int idx = 0;
	if (!m_isZeroBased) {
		numberOfSites++; // Inc the local copy.
		idx++; // Start from 1
	}

	SiteStatusMap::iterator es;

	for (es = m_testingSites.begin(); es != m_testingSites.end(); es++) {
		es->second.equipmentSite(-1);
	}

	for(;idx < numberOfSites; idx++) {
		m_equipmentSitesAvailable[idx] = 0;
		es = m_testingSites.find(idx);
		if (es == m_testingSites.end()) m_testingSites[idx] = siteTestStatus((long) idx); // Not active on tester, but create place holder.
		else es->second.equipmentSite((long) idx);

	}
	if (m_equipmentSitesAvailable.size() > 0) {
		m_haveEquipmentSites = true;
		return true;
	}
	return false;
}


const siteInfoArray &  siteControl::getSiteInfo(void)
{
	return m_mySiA;
}

const siteInfoArray &  siteControl::getSiteInfo(const i2iMap & siteMap)
{
    m_equipmentSiA.clear();
    i2iMap::const_iterator siteMapCheck;
    for (siteMapCheck = siteMap.begin(); siteMapCheck != siteMap.end(); siteMapCheck++) {
	for (size_t idx = 0; idx < m_mySiA.size(); idx++) {
	    if ((*siteMapCheck).second == m_mySiA[idx].siteNumber) {
		long devNum = -1;
		if (getDeviceNumber(m_mySiA[idx].siteNumber, devNum)) m_mySiA[idx].deviceNumber = devNum;
		m_equipmentSiA.push_back(m_mySiA[idx]);
		break; // break from SiteInfoCheck loop
	    }
	}
    }
  
    return m_equipmentSiA;
}

const siteInfoArray &  siteControl::getTesterSiteInfo(const i2iMap & siteMap)
{
	return m_mySiA;
}

const siteInfoArray &  siteControl::getTesterSiteInfo(void)
{
	return m_mySiA;
}

binInfoArray& siteControl::updateBins(binInfoArray& bins)
{
	binInfoArray::iterator siteCheck;

	for (siteCheck = bins.begin(); siteCheck != bins.end(); siteCheck++) {
		if (siteCheck->second.status == TEST_SKIP) {
			// Need callback for skip updates.
		}
		else {
			m_hardBinModifier.validate(siteCheck->second.hardBin);
			m_softBinModifier.validate(siteCheck->second.softBin);
		}
	}

	return bins;
}

bool  siteControl::BinOut(curi::plugins::equipment& eq, bool& allPass)
{
	bool b = true;

	allPass = m_allPass;

	try {
	    b = eq.BinOut(updateBins(m_binsCollected));
	} catch (...) { b = false; }
	clearCollectedBins();
	
	return b;
}

bool siteControl::forceSiteStart(const std::string& siteList)
{
	bool ok = true;

	m_forceSiteStart.clear();
	m_inModifySitesReady = false;

	std::istringstream l_is(siteList);

	std::string l_chk;

	l_is >> l_chk;

	if (_STRNICMP_("Sites:", l_chk.c_str()) != 0) ok = false; // Failed start keyword.

	long l_site = -1;

	if (ok) {
		while (!l_is.eof()) {
			l_is >> l_site;
			m_forceSiteStart[l_site] = 1;
		}
	}

	return ok;
}

bool siteControl::activateForceSiteStart(void)
{
	bool l_forcingSites = false;
	m_inModifySitesReady = false;

	if (m_forceSiteStart.size() > 0) {
		i2iMap::iterator l_eachSite, l_equipSite;
		int s = 0;
		for (l_eachSite = m_forceSiteStart.begin(); l_eachSite != m_forceSiteStart.end(); l_eachSite++) {
			// We do not do the check on second as this array will be cleared and second logic is not being used yet.
			s = l_eachSite->first;
			if ((l_equipSite = m_equipmentSitesAvailable.find(s)) != m_equipmentSitesAvailable.end()) {
				l_equipSite->second = 1;
				l_forcingSites = true;
			}
		}
	}

	try { m_forceSiteStart.clear(); } catch (...) {}
	return l_forcingSites;
}
