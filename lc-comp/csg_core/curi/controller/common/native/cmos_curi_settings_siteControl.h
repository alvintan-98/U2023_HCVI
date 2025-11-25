#ifndef _CURI_SITE_CONTROLLER_HEADER_INCLUDED_
#define _CURI_SITE_CONTROLLER_HEADER_INCLUDED_

#ifndef USE_STACK_THREADING
#define USE_STACK_THREADING 1
#endif

namespace curi {
	namespace settings {

		enum BinDataType {
			BIN_HEX = 1,
			BIN_BCD,
			BIN_PARALLEL,
			BIN_BINARY
		};

		class binModifier {
		private:
			int32_t m_errorBin;
			int32_t m_noTestBin;
			int32_t m_minBin;
			int32_t m_maxBin;
			int32_t m_skipBin;
			int32_t m_simpleOffset;
			bool m_complexModifier;
			std::string m_complex;
			int32_t m_binDataType; // Will change to enum later.

		public:
			binModifier();
			virtual ~binModifier();
			int32_t validate(int32_t& bin);
			bool setDefaults(int32_t errorBin, const std::string& modifier = "0", const std::string& minBin = "0", const std::string& maxBin = "-1", const std::string& skipBin = "-1", const std::string& noTestBin = "-1", const std::string& binDataType = "HEX");
			int32_t errorBin(void) { return m_errorBin; }
			int32_t noTestBin(void) { return m_noTestBin; }
			int32_t minBin(void) { return m_minBin; }
			int32_t maxBin(void) { return m_maxBin; }
			int32_t skipBin(void) { return m_skipBin; }
			int32_t simpleOffset(void) { return m_simpleOffset; }
			bool complexModifier(void) { return m_complexModifier; }
			const std::string& complex(void) { return m_complex; }

		};

		class siteTestStatus {
		private:
			bool m_inTest;
			bool m_siteActive;
			bool m_validSite;

			int32_t m_testerSite;
			int32_t m_redirectTesterSite;
			int32_t m_equipSite;
			int32_t m_redirectEquipSite;
			int32_t m_syncID;
			int32_t m_asyncID;
			bool m_retest;
			int32_t m_deviceNumber;
			bool m_manualDeviceNumber;
			bool m_manualRetestFlag;
			cmos_PrecisionTimer m_deviceTimer;
			cmos_PrecisionTimer m_indexTimer;
		public:
			void common_init(void) {
				m_inTest = false;
				m_siteActive = false;
				m_validSite = false;
				m_testerSite = -1;
				m_redirectTesterSite = -1;
				m_equipSite = -1;
				m_redirectEquipSite = -1;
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

			siteTestStatus(int32_t tSite, int32_t sID, int32_t asID) {
				common_init();
				m_redirectTesterSite = m_testerSite = tSite;
				m_syncID = sID;
				m_asyncID = asID;
			}

			siteTestStatus(int32_t equipmentSite) {
				common_init();
				m_redirectEquipSite = m_equipSite = equipmentSite;
			}

			virtual ~siteTestStatus() { }


			inline siteTestStatus* getPtr(void) { return this; }
			inline bool inTest(void) { return m_inTest; }
			inline bool inTest(bool b) { if (!m_siteActive) return false; m_inTest = b; return m_inTest; }
			inline bool activeSite(void) { return m_siteActive; }
			inline bool activeSite(bool b) { m_siteActive = b; return m_siteActive; }

			inline int32_t equipmentSite(bool getRedirect = true) { return (getRedirect ? m_redirectEquipSite : m_equipSite); }
			inline int32_t testerSite(bool getRedirect = true) { return (getRedirect ? m_redirectTesterSite : m_testerSite); }
			inline int32_t asyncID(void) { return m_asyncID; }
			inline int32_t syncID(void) { return m_syncID; }

			inline int32_t setEquipmentSite(int32_t l) {
				m_redirectEquipSite = m_equipSite = l;
				if ((m_equipSite > -1) && (m_testerSite > -1)) {
					m_siteActive = true; // The tester can disable and enable active sites, however valid sites remain constant after the scan
					m_validSite = true;
				} else {
					m_siteActive = false;
					m_validSite = false;
				}
				return m_equipSite;
			}

			inline int32_t redirectEquipmentSite(int32_t redirectSite) {

				if (m_equipSite > -1) m_redirectEquipSite = redirectSite;
				return m_redirectEquipSite;
			}

			inline int32_t setTesterSite(int32_t l, int32_t syncID = -1, int32_t asyncID = 0) {
				m_redirectTesterSite = m_testerSite = l;
				if (syncID == -1) m_syncID = l;
				else m_syncID = syncID;
				m_asyncID = asyncID;
				if ((m_equipSite > -1) && (m_testerSite > -1)) {
					m_siteActive = true; // The tester can disable and enable active sites, however valid sites remain constant after the scan
					m_validSite = true;
				} else {
					m_siteActive = false;
					m_validSite = false;
				}
				return m_testerSite;
			}

			inline int32_t redirectTesterSite(int32_t redirectSite) {

				if (m_testerSite > -1) m_redirectTesterSite = redirectSite;
				return m_redirectTesterSite;
			}

			inline int32_t deviceNumber(int32_t devNum) {
				if (m_validSite && m_siteActive) {
					m_deviceNumber = devNum;
					m_manualDeviceNumber = true;
				}
				return m_deviceNumber;
			}
			inline int32_t deviceNumber(void) { return m_deviceNumber;}

			inline bool retestFlag(bool flag) {
				if (m_validSite && m_siteActive) {
					m_retest = flag;
					m_manualRetestFlag = true;
				}
				return m_retest;
			}

			inline bool retestFlag(void) { return m_retest;}

			inline int32_t updateDeviceNumber(int32_t& devNum) {
				if (m_validSite && m_siteActive) {
					if (m_manualDeviceNumber) {
						m_manualDeviceNumber = false;
					} else m_deviceNumber = devNum;
					devNum = m_deviceNumber + 1;
				}
				return m_deviceNumber;
			}

			inline int32_t updateRetestFlag(bool flag) {
				if (m_validSite && m_siteActive) {
					if (m_manualRetestFlag) {
						m_manualRetestFlag = false;
					} else m_retest = flag;
				}
				return m_retest;
			}

			inline cmos_PrecisionTimer& deviceTimer(void) { return m_deviceTimer; }
			inline cmos_PrecisionTimer& indexTimer(void) { return m_indexTimer; }
		};

		typedef std::map<int32_t, siteTestStatus> SiteStatusMap;
		typedef std::map<int32_t, siteTestStatus *> SiteStatusPtrMap;

		class siteControl : public curi::settings::mapControl {
		private:
			curi::utilities::CmutexCtrl m_crit;
			curi::settings::variableAccess& m_allVars; // we want access, we should not modify, time to review runtime variables.
			commandEventManager *m_evtMgr;


			SiteStatusMap m_allSites;
			SiteStatusPtrMap m_allEquipSites;
			SiteStatusPtrMap m_allEquipRedirectSites;
			SiteStatusPtrMap m_allTesterSites;
			SiteStatusPtrMap m_allTesterRedirectSites;

			siteTestStatus m_notValidSite;


			SiteStatusPtrMap m_sitesAvailableForTest;
			SiteStatusPtrMap m_sitesTesting;

			int32_t m_EquipmentSitesSupported;
			i2iMap m_equipmentSitesAvailable; // Passed to getSitesReady() in the equipment module to fill in.

			int32_t m_nextDeviceNumber;
			bool m_seedResetFlags;
			bool m_allSiteRetestFlag;
			bool m_anySiteRetestFlag;
			bool m_isZeroBased;
			bool m_allPass;

			int32_t m_numAsyncGroups;
			int32_t m_maxSyncGroupSize;
			std::vector<bool> m_asyncGroupTriggerProcessed;
			std::vector<SiteStatusPtrMap> m_currentSyncGroups;
			std::vector<cmos_PrecisionTimer> m_asyncGroupTimers;
			std::vector<cmos_PrecisionTimer> m_asyncIndexTimers;

			int32_t m_waitForBinsTimeout; // Used to timeout on wait for bins at some high value, can be configured.
			curi::utilities::CsemaphoreCtrl m_binnerSem;
#if (USE_STACK_THREADING > 0)
			curi::utilities::CsemaphoreCtrl m_readyToTest;
			curi::utilities::CsemaphoreCtrl m_equipmentAvailableForPolling; // this is used to block getSitesReady as soon as any sites become available until modify/triggerGroups can determin if there are async groups still available that can get sites ready.

			#define _LOCKING_ curi::utilities::CsemaphoreCtrl
#else
// If not multithreaded, using a semaphore on these variables will act like a sleep, switch variable over to simple bool logic.
			curi::utilities::CboolCtrl m_readyToTest;
			curi::utilities::CboolCtrl m_equipmentAvailableForPolling;

			#define _LOCKING_ curi::utilities::CboolCtrl
#endif
			binInfoArray m_binsCollected;
			binModifier m_hardBinModifier;
			binModifier m_softBinModifier;
			bool m_forceSot;
			uint32_t m_maxTestTime;

			bool m_userTestCtrl;
			bool m_doAllUserTestStart;
			bool m_delayTestStart;
			bool m_releasePollingOnEnable;

		private:
			siteControl();

		public:
			siteControl(curi::settings::variableAccess& allVars);
			virtual ~siteControl();

//========================================================================================

			void reset(void);

			bool setTesterSiteInfo(const siteInfoArray& info);
			inline const siteInfoArray& getTesterSiteInfo(const i2iMap& siteMap, siteInfoArray& sInfo) {
				curi::utilities::MutexEntryLock l(m_crit);
				return getSiteInformation(true, siteMap, sInfo);
			}

			inline const siteInfoArray& getTesterSiteInfo(siteInfoArray& sInfo) {
				curi::utilities::MutexEntryLock l(m_crit);
				return getSiteInformation(true, sInfo);
			}

			inline const siteInfoArray& getSiteInfo(siteInfoArray& sInfo) {
				curi::utilities::MutexEntryLock l(m_crit);
				return getSiteInformation(false, sInfo);
			}

			inline const siteInfoArray& getSiteInfo(const i2iMap& siteMap, siteInfoArray& sInfo) {
				curi::utilities::MutexEntryLock l(m_crit);
				return getSiteInformation(false, siteMap, sInfo);
			}

			// These are really equipment sites supported.
			bool sitesSupported(int32_t numberOfSites);
			int32_t sitesSupported(void) {
				curi::utilities::MutexEntryLock l(m_crit);
				return m_EquipmentSitesSupported;
			}

			int32_t numberAsyncGroups(void) {
				curi::utilities::MutexEntryLock l(m_crit);
				return m_numAsyncGroups;
			}

			int32_t maxSyncGroupSize(void) {
				curi::utilities::MutexEntryLock l(m_crit);
				return m_maxSyncGroupSize;
			}

			bool setDeviceNumber(int32_t site, int32_t value, bool equipmentSite, bool redirectSite) {
				curi::utilities::MutexEntryLock l(m_crit);

				bool isValid = false;
				if (site < 0) {
					m_nextDeviceNumber = value;
					isValid = true;
				} else {
					siteTestStatus& sInfo = getSite(site, isValid, equipmentSite, redirectSite);
					if (isValid) sInfo.deviceNumber(value);
				}
				return isValid;
			}

			bool getDeviceNumber(CURI_LONG site, CURI_LONG& value, bool equipmentSite, bool redirectSite) {
				curi::utilities::MutexEntryLock l(m_crit);
				bool isValid = false;
				if (site < 0) { // may change this to "first site number"

					if (m_sitesAvailableForTest.size() < 1) return false;
					site = m_sitesAvailableForTest.begin()->second->testerSite();
				}
				siteTestStatus& sInfo = getSite(site, isValid, equipmentSite, redirectSite);
				if (isValid) value = sInfo.deviceNumber();
				return isValid;
			}

			int32_t resetDeviceSerialNumbers(int32_t baseNumber) {
				curi::utilities::MutexEntryLock l(m_crit);
				m_nextDeviceNumber = baseNumber;
				return m_nextDeviceNumber;
			}

			bool setRetestFlag(int32_t site, bool value, bool equipmentSite, bool redirectSite) {
				curi::utilities::MutexEntryLock l(m_crit);
				bool isValid = false;
				setGlobalRetestFlags(value);
				if (site < 0) return true;

				siteTestStatus& sInfo = getSite(site, isValid, equipmentSite, redirectSite);
				if (isValid) {sInfo.retestFlag(value); m_anySiteRetestFlag |= value; }
				return isValid;
			}

			bool getRetestFlag(int32_t site, bool& value, bool equipmentSite, bool redirectSite) {
				curi::utilities::MutexEntryLock l(m_crit);
				bool isValid = false;
				if (site < 0) { // may change this to "first site number"
					if (site < -1) value = m_anySiteRetestFlag;
					else value = m_allSiteRetestFlag;
					return true;
				}
				siteTestStatus& sInfo = getSite(site, isValid, equipmentSite, redirectSite);
				if (isValid) value = sInfo.retestFlag();
				return isValid;
			}

			CURI_LONG getModifiableSitesForTest(std::vector<CURI_LONG>& inVector) {
				curi::utilities::MutexEntryLock l(m_crit);
				if (m_sitesAvailableForTest.size() == 0) return false;

				try { inVector.resize(m_sitesAvailableForTest.size()); }
				catch (...) {return 0; }
				SiteStatusPtrMap::iterator sIter;
				int idx = 0;
				for (sIter = m_sitesAvailableForTest.begin(); sIter != m_sitesAvailableForTest.end(); sIter++, idx++) inVector[idx] = sIter->first;
				return inVector.size();
			}

			bool processModifiedSites(std::vector<CURI_LONG>& inVector, std::vector<bool>& testDut, std::vector<bool>& binOut, bool redoArrays = false);

			inline void clearModifyFlag(void) {
				curi::utilities::MutexEntryLock l(m_crit);
				if (m_sitesAvailableForTest.size() == 0) return;

				if (!m_userTestCtrl) m_readyToTest.releaseIfLock();
				else m_delayTestStart = true;
			}

/*
			const std::vector<long>& getSyncGroup(unsigned long reference, std::vector<long>& inVec) {
				curi::utilities::MutexEntryLock l(m_crit);
				if (inVec.size() > 0) try { inVec.clear(); }
				catch (...) {} // vectors throw a lot.
				if (reference < m_currentSyncGroups.size()) {
					try {
						SiteStatusPtrMap::iterator iter;
						for (iter = m_currentSyncGroups[reference].begin(); iter != m_currentSyncGroups[reference].end(); iter++) {
							inVec.push_back(iter->first); // we could lookup second to get site, however iter->first is also site, so just use that.
						}
					}
					catch (...) {}
				}
				return inVec;
			}
*/

			const binInfoArray& binsCollected(void) {
				curi::utilities::MutexEntryLock l(m_crit);
				return m_binsCollected;
			}

			binInfo& binCollected(int32_t site, binInfo& inBin);
			void clearCollectedBins(uint32_t reference);

			bool clearAllActiveTests(void);

			// cmos_curi.cpp uses:

			void setEvtMgr(commandEventManager *evtMgr) {
				curi::utilities::MutexEntryLock l(m_crit);
				m_evtMgr = evtMgr;
			}

			inline siteControl* getPtr(void) {
				curi::utilities::MutexEntryLock l(m_crit);
				return this;
			}

			void startIndexTimer(void) {
				curi::utilities::MutexEntryLock l(m_crit);
				for (size_t idx = 0; idx < m_asyncIndexTimers.size(); idx++) m_asyncIndexTimers[idx].reStart();
			}

			i2iMap& equipmentSitesAvailable(void) {
				curi::utilities::MutexEntryLock l(m_crit);
				return m_equipmentSitesAvailable;
			}

			bool changeEquipmentStatus(bool loaded) {
				m_readyToTest.accessIfNoLock();
				m_delayTestStart = false;
				m_binnerSem.releaseIfLock();

				allowEquipmentPolling(loaded);

				return true;
			}

			bool checkForStart(void) {
				return true;
			}

            bool waitingForBins(void) { 
				curi::utilities::MutexEntryLock l(m_crit);
				if (m_userTestCtrl && m_doAllUserTestStart) return true;
                return m_binnerSem.lockStatus();
            }

			bool lockForPoll(void) { // Make this async aware later
				return (!sitesAvailableForTest() &&  m_readyToTest.lockStatus() && !m_equipmentAvailableForPolling.lockStatus());
			}

			bool allowEquipmentPolling(bool allow) {
				bool ok = false;
				if (allow) ok = m_equipmentAvailableForPolling.releaseIfLock();
				else       ok = m_equipmentAvailableForPolling.accessIfNoLock();
				return ok;
			}

            private:
			bool _wrap_getSitesAvailableForTest(i2iMap& sitesAvail) {
				if (m_sitesAvailableForTest.size() == 0) return false;

				try { if (sitesAvail.size()) sitesAvail.clear(); }
				catch (...) {return false; }
				SiteStatusPtrMap::iterator sIter;
				int idx = 0;
				for (sIter = m_sitesAvailableForTest.begin(); sIter != m_sitesAvailableForTest.end(); sIter++, idx++) sitesAvail[idx] = sIter->first;
				return (sitesAvail.size() > 0);
			}

            public:
			bool getSitesAvailableForTest(i2iMap& sitesAvail) {
				curi::utilities::EntryLock<_LOCKING_> l_sem(m_readyToTest, 2); // release ready to test after complete, this will allow testingSites to lock it.
                if (!l_sem.locked()) return false;
				curi::utilities::MutexEntryLock l(m_crit);
				bool l_populatedSites = _wrap_getSitesAvailableForTest(sitesAvail);
				if (!l_populatedSites && !m_doAllUserTestStart) allowEquipmentPolling(true);
                return l_populatedSites;
            }

            bool sitesAvailableForTest(void) {
				curi::utilities::MutexEntryLock l(m_crit);
                return (m_sitesAvailableForTest.size() > 0);
            }

			bool removeUnsupportedEquipmentSites();
			bool updateActiveSites(bool haveActiveSites, commandEventManager& evtMgr, curi::plugins::equipment& eq, curi::utilities::CmutexCtrl& interfaceAccess);

			bool triggerGroup(commandEventManager& evtMgr, bool startGroup);

			bool sitesTesting(void) {
                bool haveSites = false;
                { // scope access to crit so only affects data.
				    curi::utilities::MutexEntryLock l(m_crit);
				    haveSites = (m_sitesTesting.size() > 0);
                }
				if (haveSites) m_readyToTest.accessIfNoLock();
				return haveSites;
			}

			bool sitesTesting(commandEventManager& evtMgr, const i2iMap& siteMap);
			bool sitesTesting(commandEventManager& evtMgr, int32_t site, bool& didGroupTrigger, bool groupMember = false, bool haveLock = false);

			bool userTestStart(bool enable, bool doAll) {
				curi::utilities::MutexEntryLock l(m_crit);
				if (enable == !m_userTestCtrl) return true; // in the state already.
				
				m_userTestCtrl = !enable;

				if (m_userTestCtrl) { // we are locking out normal polling
					if (doAll) {
						allowEquipmentPolling(false);
						m_doAllUserTestStart = true;
					}
					else m_doAllUserTestStart = false;
				} else {
					if (m_delayTestStart) m_readyToTest.releaseIfLock();
					if (m_doAllUserTestStart) {
						m_doAllUserTestStart = false;
						if (m_releasePollingOnEnable) allowEquipmentPolling(true);
						m_releasePollingOnEnable = false;
					}
				}
				return true;
			}

			bool isForceSot(bool reset = false) {
				bool b = m_forceSot;
				if (reset) m_forceSot = false;
				return b;
			}
			bool forceSiteStart(const std::string& siteList, commandEventManager& evtMgr, curi::plugins::equipment& eq, curi::utilities::CmutexCtrl& interfaceAccess);

			bool getSitesTesting(i2iMap& tSites) {
				curi::utilities::MutexEntryLock l(m_crit);
				try { tSites.clear(); }
				catch (...) {}
				SiteStatusPtrMap::iterator sIter;
				int idx = 0;
				for (idx = 0, sIter = m_sitesTesting.begin(); sIter != m_sitesTesting.end(); sIter++, idx++) tSites[idx] = sIter->second->testerSite();
				return (tSites.size() > 0);
			}

			inline bool startIsOnlyBinning(void) {
				curi::utilities::MutexEntryLock l(m_crit);
				return ((m_sitesTesting.size() == 0) && (m_binnerSem.lockStatus()) && (m_binsCollected.size() > 0));
			}

			int32_t getEquipmentSite(int32_t testerSite, bool redirectSite = true) {
				curi::utilities::MutexEntryLock l(m_crit);
				bool isVal = false;
				siteTestStatus& sStat = getSite(testerSite, isVal, false, true);
				if (isVal) return sStat.equipmentSite(redirectSite);
				return -1;
			}

			binModifier& getSoftBinModifier(void) {
				curi::utilities::MutexEntryLock l(m_crit);
				return m_softBinModifier;
			}

			binModifier& getHardBinModifier(void) {
				curi::utilities::MutexEntryLock l(m_crit);
				return m_hardBinModifier;
			}

			bool EndTest(commandEventManager& evtMgr, const binInfoArray& bins, bool endMissing = false);
			bool EndTest(commandEventManager& evtMgr, int32_t site, endTestStatus status, int32_t softBin, int32_t hardBin, bool retest, const std::string& softBinID, const std::string& hardBinID);

			bool BinOut(commandEventManager& evtMgr, curi::plugins::equipment& eq, bool validEquip, bool& allPass, bool singleShot);

			bool waitForBins(void) {
				curi::utilities::SemEntryLock l(m_binnerSem, m_waitForBinsTimeout);
				return l.locked();
			}

			void clearCollectedBins(void);

			void resetResetFlag(void) {
				curi::utilities::MutexEntryLock l(m_crit);
				m_seedResetFlags = true;
				m_allSiteRetestFlag = false;
				m_anySiteRetestFlag = false;
			}


//========================================================================================

		private: // private functions do not need to worry about the lock.
			int32_t siteSerialNumber(int32_t site, int32_t serNum, bool equipmentSite, bool redirectSite);

			bool isZeroBased(void) { return m_isZeroBased; }
			bool haveEquipmentSites(void) { return (m_EquipmentSitesSupported > 0); }

			const siteInfoArray& getSiteInformation(bool isTesterInfo, const i2iMap& siteMap, siteInfoArray& sInfo) {
				if (sInfo.size() != siteMap.size()) try { sInfo.resize(siteMap.size()); }
				catch (...) {return sInfo; }

				i2iMap::const_iterator iter;
				size_t idx = 0;
				for (iter = siteMap.begin(); iter != siteMap.end(); iter++, idx++) {
					siteTestStatus *cs = NULL;
					if (isTesterInfo) {
						SiteStatusPtrMap::iterator cp = m_allTesterRedirectSites.find(iter->second);
						if (m_allTesterRedirectSites.end() != cp) cs = cp->second;
					} else {
						SiteStatusPtrMap::iterator cp = m_allEquipRedirectSites.find(iter->second);
						if (m_allEquipRedirectSites.end() != cp) cs = cp->second;
					}
					if (NULL != cs) {
						sInfo[idx].siteNumber = (isTesterInfo ? cs->testerSite() : cs->equipmentSite());
						sInfo[idx].asyncID = cs->asyncID();
						sInfo[idx].syncID = cs->syncID();
						sInfo[idx].deviceNumber = cs->deviceNumber();
					} else {
						sInfo[idx].siteNumber = -1;
						sInfo[idx].asyncID = -1;
						sInfo[idx].syncID = -1;
						sInfo[idx].deviceNumber = -1;
					}
				}

				return sInfo;

			}

			const siteInfoArray& getSiteInformation(bool isTesterInfo, siteInfoArray& sInfo) {
				SiteStatusPtrMap::iterator iter, start, end;
				size_t sMapSize = 0;

				if (isTesterInfo) {
					if ((sMapSize = m_allTesterRedirectSites.size()) > 0) {
						start = m_allTesterRedirectSites.begin();
						end = m_allTesterRedirectSites.end();
					}
				} else {
					if ((sMapSize = m_allEquipRedirectSites.size()) > 0) {
						start = m_allEquipRedirectSites.begin();
						end = m_allEquipRedirectSites.end();
					}
				}

				if (!sMapSize) {
					try { sInfo.clear(); }
					catch (...) {}
					return sInfo;
				}

				if (sInfo.size() != sMapSize) try { sInfo.resize(sMapSize); }
				catch (...) {return sInfo; }

				size_t idx = 0;
				for (iter = start; iter != end; iter++, idx++) {
					siteTestStatus *cs = iter->second;
					if (NULL != cs) {
						sInfo[idx].siteNumber = (isTesterInfo ? cs->testerSite() : cs->equipmentSite());
						sInfo[idx].asyncID = cs->asyncID();
						sInfo[idx].syncID = cs->syncID();
						sInfo[idx].deviceNumber = cs->deviceNumber();
					} else {
						sInfo[idx].siteNumber = -1;
						sInfo[idx].asyncID = -1;
						sInfo[idx].syncID = -1;
						sInfo[idx].deviceNumber = -1;
					}
				}
				return sInfo;
			}

			inline binInfoArray& updateBins(binInfoArray& bins);

			siteTestStatus& getSite(int32_t site, bool& validSite, bool equipmentSite, bool redirectSite) {
				if (equipmentSite) {
					if (redirectSite) return getRequestedSite(m_allEquipRedirectSites, site, validSite);
					else return getRequestedSite(m_allEquipSites, site, validSite);
				} else {
					if (redirectSite) return getRequestedSite(m_allTesterRedirectSites, site, validSite);
					else return getRequestedSite(m_allTesterSites, site, validSite);
				}

				validSite = false;
				return m_notValidSite;
			}

			siteTestStatus& getRequestedSite(SiteStatusPtrMap& whichMap, int32_t site, bool& validSite) {
				SiteStatusPtrMap::iterator si = whichMap.find(site);
				validSite = (whichMap.end() != si);

				if (validSite && (NULL == si->second)) validSite = false;

				if (validSite) return *si->second;
				else return m_notValidSite;
			}

			bool setGlobalRetestFlags(bool isRetest) {
				if (m_seedResetFlags) {
					m_seedResetFlags = false;
					m_allSiteRetestFlag = isRetest;
					m_anySiteRetestFlag = isRetest;
				} else {
					m_allSiteRetestFlag &= isRetest;
					m_anySiteRetestFlag |= isRetest;
				}
				return true;
			}

			bool rescanRedirectSites(bool testerSide, bool lookupTranslation = true);
		}; // End class siteControl
	}; // End namespace settings
};  // End namespace curi


#endif // _CURI_SITE_CONTROLLER_HEADER_INCLUDED_
