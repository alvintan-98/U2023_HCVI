#ifndef _CURI_SITE_CONTROLLER_HEADER_INCLUDED_

namespace curi {
	namespace settings {

		class binModifier {
		private:
			long m_errorBin;
			long m_minBin;
			long m_maxBin;
			long m_skipBin;
			long m_simpleOffset;
			bool m_complexModifier;
			std::string m_complex;

		public:
			binModifier();
			virtual ~binModifier();
			long validate(long& bin);
			bool setDefaults(long errorBin, const std::string& modifier = "0", const std::string& minBin = "0", const std::string& maxBin = "-1", const std::string& skipBin = "-1");

		};

		class siteTestStatus {
		private:
			bool m_inTest;
			bool m_siteActive;
			bool m_validSite;

			long m_testerSite;
			long m_equipSite;
			long m_syncID;
			long m_asyncID;
			bool m_retest;
			long m_deviceNumber;
			bool m_manualDeviceNumber;
			bool m_manualRetestFlag;
		public:
			void common_init(void) {
				m_inTest = false;
				m_siteActive = false;
				m_validSite = false;
				m_testerSite = -1;
				m_equipSite = -1;
				m_syncID = -1;
				m_asyncID = -1;
				m_retest = false;
				m_deviceNumber = -1;
				m_manualDeviceNumber = false;
				m_manualRetestFlag = false;
			}

			siteTestStatus() {
				common_init(); 
			}
			siteTestStatus(bool b) {
				common_init(); 
				m_inTest = b;
			}

			siteTestStatus(long tSite, long sID, long asID) { 
				common_init(); 
				m_testerSite = tSite;
				m_syncID = sID;
				m_asyncID = asID;
			}

			siteTestStatus(long equipmentSite) { 
				common_init(); 
				m_equipSite = equipmentSite;
			}

			virtual ~siteTestStatus() {}

			inline siteTestStatus* getPtr(void) { return this; }
			inline bool inTest(void) { return m_inTest; }
			inline bool inTest(bool b) { if (!m_siteActive) return false; m_inTest = b; return m_inTest; }
			inline bool activeSite(void) { return m_siteActive; }
			inline bool activeSite(bool b) { m_siteActive = b; return m_siteActive; }

			inline long equipmentSite(void) { return m_equipSite; }
			inline long testerSite(void) { return m_testerSite; }
			inline long equipmentSite(long l) { 
				m_equipSite = l; 
				if ((m_equipSite > -1) && (m_testerSite > -1)) {
					m_siteActive = true; // The tester can disable and enable active sites, however valid sites remain constant after the scan
					m_validSite = true;
				}
				else {
					m_siteActive = false;
					m_validSite = false;
				}
				return m_equipSite;
			}
			inline long testerSite(long l, long syncID = -1, long asyncID = 0) { 
				m_testerSite = l;
				if (syncID == -1) m_syncID = l;
				else m_syncID = syncID;
				m_asyncID = asyncID;
				if ((m_equipSite > -1) && (m_testerSite > -1)) {
					m_siteActive = true; // The tester can disable and enable active sites, however valid sites remain constant after the scan
					m_validSite = true;
				}
				else {
					m_siteActive = false;
					m_validSite = false;
				}
				return m_testerSite;
			}
			inline long deviceNumber(long devNum) {
				if (m_validSite && m_siteActive) {
					m_deviceNumber = devNum;
					m_manualDeviceNumber = true;
				}
				return m_deviceNumber;
			}
			inline long deviceNumber(void) { return m_deviceNumber;}

			inline bool retestFlag(bool flag) { 
				if (m_validSite && m_siteActive) {
					m_retest = flag; 
					m_manualRetestFlag = true;
				}
				return m_retest;
			}

			inline bool retestFlag(void) { return m_retest;}

			inline long updateDeviceNumber(long& devNum) {
				if (m_validSite && m_siteActive) {
					if (m_manualDeviceNumber) {
						m_manualDeviceNumber = false;
					}
					else m_deviceNumber = devNum;
					devNum = m_deviceNumber + 1;
				}
				return m_deviceNumber;
			}

			inline long updateRetestFlag(bool flag) {
				if (m_validSite && m_siteActive) {
					if (m_manualRetestFlag) {
						m_manualRetestFlag = false;
					}
					else m_retest = flag;
				}
				return m_retest;
			}
		};

		typedef std::map<long, siteTestStatus > SiteStatusMap;

		class siteControl : public curi::settings::mapControl {
		private: // Will put async/sync control into this class later.
			i2iMap          m_testerSitesAvailable;
			SiteStatusMap   m_testingSites;
			i2iMap			m_compatSitesTesting;
			i2iMap			m_sitesAvailableForTestReturn;
			i2iMap			m_sitesAvailableForTest;
			bool			m_inModifySitesReady;
			long			m_nextDeviceNumber;
			bool			m_allSiteRetestFlag;
			i2iMap			m_emptySiteList;
			siteTestStatus	m_notValidSite;
			bool            m_isZeroBased;
			bool            m_haveEquipmentSites;
			i2iMap          m_equipmentSitesAvailable;
			long			m_syncSitesUnderTestCount;
			bool			m_groupTestStarted;
			bool			m_asyncGrouping;
			long			m_numAsyncGroups;
			std::vector<long>	m_asyncSitesUnderTestCount;
			std::vector<bool>	m_asyncGroupTestStarted;

			mutexCtrl       m_binnerMutex;
			bool            m_allPass;

			siteInfoArray   m_mySiA;
			siteInfoArray   m_equipmentSiA;
			binInfoArray    m_binsCollected; // This really does not belong in siteControl, but...
			i2iMap			m_forceSiteStart;
			binModifier		m_hardBinModifier;
			binModifier		m_softBinModifier;



		public:
			siteControl();
			virtual ~siteControl();

			bool clearBins(void);
			const i2iMap& testerSitesAvailable(void)    { return m_testerSitesAvailable; }
			i2iMap& equipmentSitesAvailable(void) { return m_equipmentSitesAvailable; }

			bool sitesTesting(commandEventManager& evtMgr, const i2iMap& siteMap);
			bool sitesTesting(commandEventManager& evtMgr, long site);
			long siteSerialNumber(long site, long serNum);
			bool sitesTesting(void)       { return m_groupTestStarted; }

			const i2iMap& getSitesTesting(void) {
				m_compatSitesTesting.clear();
				SiteStatusMap::iterator iter;
				for (iter = m_testingSites.begin(); iter != m_testingSites.end(); iter++) {
					if (iter->second.inTest()) m_compatSitesTesting[iter->second.testerSite()] = 1;
				}
				return m_compatSitesTesting;
			}

			bool          isZeroBased(void)             { return m_isZeroBased; }
			bool          haveEquipmentSites(void)      { return m_haveEquipmentSites; }

			void waitForBins(void) { m_binnerMutex.waitFor(); }

			bool clearEquipmentSitesAvailable(void);
			bool clearAllActiveTests(void);
			bool updateActiveSites(bool haveActiveSites, commandEventManager& evtMgr, curi::plugins::equipment& eq, mutexCtrl &interfaceAccess);

			bool  BinOut(curi::plugins::equipment& eq, bool& allPass);

			bool EndTest(commandEventManager& evtMgr, const binInfoArray & bins);
			bool EndTest(commandEventManager& evtMgr, long site, endTestStatus status, long softBin, long hardBin, bool retest, const std::string& softBinID, const std::string& hardBinID);
    
			const binInfoArray& binsCollected(void) { return m_binsCollected; }
			void clearCollectedBins(void) {	m_binsCollected.clear(); m_allPass = true; m_binnerMutex.release(); }

			bool setTesterSiteInfo(const siteInfoArray & info);
			bool sitesSupported(long numberOfSites);
			long sitesSupported(void) { return m_equipmentSitesAvailable.size(); }
			const siteInfoArray &  getSiteInfo(void);
			const siteInfoArray &  getSiteInfo(const i2iMap & siteMap);
			const siteInfoArray &  getTesterSiteInfo(const i2iMap & siteMap);
			const siteInfoArray &  getTesterSiteInfo(void);
			bool forceSiteStart(const std::string& siteList);
			bool activateForceSiteStart(void);
			inline bool clearForceSiteStart(void) { bool ok = true; try { m_forceSiteStart.clear(); } catch (...) {ok = false; } return ok; }
			binInfoArray& updateBins(binInfoArray& bins);
			binModifier& getSoftBinModifier(void) { return m_softBinModifier; }
			binModifier& getHardBinModifier(void) { return m_hardBinModifier; }
			bool groupComplete(void);

			bool inModifySitesReady(void) { return m_inModifySitesReady; }
			const i2iMap& getSitesAvailableForTest(void) { if (m_inModifySitesReady) return m_emptySiteList; m_sitesAvailableForTestReturn = m_sitesAvailableForTest; return m_sitesAvailableForTestReturn; }
			long getModifiableSitesForTest(std::vector<long>& inVector) {
				inVector.clear();
				inVector.resize(m_sitesAvailableForTest.size(), 0);
				i2iMap::iterator iter;
				long idx = 0;
				for (idx = 0, iter = m_sitesAvailableForTest.begin(); iter != m_sitesAvailableForTest.end(); idx++, iter++) {
					inVector[idx] = iter->second;
				}
				return idx;
			}

			inline void clearModifyFlag(void) { m_inModifySitesReady = false; }

			siteTestStatus& getSite(long site, bool& validSite) {
				SiteStatusMap::iterator si = m_testingSites.find(site);
				validSite = (si != m_testingSites.end());
				if (validSite) return si->second;
				else return m_notValidSite;
			}

			bool setDeviceNumber(long site, long value) {
				bool isValid = false;
				if (site < 0) {
					m_nextDeviceNumber = value;
					return true;
				}
				siteTestStatus& sInfo = getSite(site, isValid);
				if (isValid) sInfo.deviceNumber(value);
				return isValid;
			}

			bool getDeviceNumber(long site, long& value) {
				bool isValid = false;
				if (site < 0) { // may change this to "first site number"
					i2iMap::iterator iter = m_sitesAvailableForTest.begin();
					if (iter != m_sitesAvailableForTest.end()) site = iter->second;
					else return false;
				}
				siteTestStatus& sInfo = getSite(site, isValid);
				if (isValid) value = sInfo.deviceNumber();
				return isValid;
			}

			bool setRetestFlag(long site, bool value) {
				bool isValid = false;
				if (site < 0) {
					m_allSiteRetestFlag = value;
					return true;
				}
				siteTestStatus& sInfo = getSite(site, isValid);
				if (isValid) sInfo.retestFlag(value);
				return isValid;
			}

			bool getRetestFlag(long site, bool& value) {
				bool isValid = false;
				if (site < 0) { // may change this to "first site number"
					value = m_allSiteRetestFlag;
					return true;
				}
				siteTestStatus& sInfo = getSite(site, isValid);
				if (isValid) value = sInfo.retestFlag();
				return isValid;
			}

			long resetDeviceSerialNumbers(long baseNumber) { m_nextDeviceNumber = baseNumber; return m_nextDeviceNumber; }
			void resetResetFlag(void) { m_allSiteRetestFlag = false; }

			inline siteControl* getPtr(void) {return this; }



		}; // End class siteControl
	}; // End namespace settings
};  // End namespace curi


#define _CURI_SITE_CONTROLLER_HEADER_INCLUDED_
#endif // _CURI_SITE_CONTROLLER_HEADER_INCLUDED_
