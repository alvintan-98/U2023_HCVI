#ifndef _CMOS_PHIF_INTERNAL_HEADER_INCLUDED_ // Picket fence
#define _CMOS_PHIF_INTERNAL_HEADER_INCLUDED_ // Picket fence

#include "cmos_curi_platform.h"
#include "cmos_PrecisionTimer.h"
#include "cmos_curi_types.h"
#include "curi_utils_lock.h"
#include "cmos_curi_ctrl.h"

#ifndef _USE_LEGACY_LOCK_SYSTEM_
typedef curi::utilities::EntryLock<curi::utilities::CmutexCtrl> LockIt;
typedef curi::utilities::EntryLock<curi::utilities::CsemaphoreCtrl> CSemLock;
#endif

#include "cmos_curi_communications.h"
#include "cmos_curi_equipment.h"
#include "cmos_curi_settings_variables.h"
#include "cmos_curi_interface_events.h"
#include "commandEventManager.h"

#include "cmos_curi_settings_mapControl.h"
#include "cmos_curi_settings_siteControl.h"
#include "cmos_curi_settings_controller.h"
#include "cmos_curi_settings_alarmControl.h"

typedef bool (*ROBOT_CONDITION_FUNCTION)(void *, robotCommSequenceCondition);

// NOTE: NEVER expose these event defines, they are purly internal and may change around
//       from one CURI version to another.
//
// NOTE: NEVER expose these event defines
//
// All events lotStart through robot condition
#define BASE_EVENTS_API             (0x01 << 0)
// Events that have come online since the origional class.
#define EVENTS_DEVICE_CTRL          (0x01 << 1)
#define EVENTS_GROUP_CTRL           (0x01 << 2)
#define EVENTS_ON_STATE_CHANGE      (0x01 << 3)
#define EVENTS_ON_POLL              (0x01 << 4)
#define EVENTS_ON_COMMAND           (0x01 << 5)

#define EVENTS_ON_USER_ERRORS       (0x01 << 6)
#define EVENTS_ON_VALIDATE          (0x01 << 7)
#define EVENTS_ON_EXIT_EVENTS       (0x01 << 8)
#define EVENTS_ON_ALARM             (0x01 << 9)
#define EVENTS_ON_LOG_COMMUNICATIONS (0x01 << 10)


// The following are used to extend event masks in the future.
#define EVENTS_EXTENDED_EVENTS_1    (0x01 << 28)
#define EVENTS_EXTENDED_EVENTS_2    (0x01 << 29)
#define EVENTS_EXTENDED_EVENTS_3    (0x01 << 30)
#define EVENTS_EXTENDED_EVENTS_4    (0x01 << 31)

// class cmos_curi : public commandEventManager {

class cmos_curi {
private:
	class CcuriBridgeApi : public curi::settings::CBridgeClassesApi {
		cmos_curi *m_curi;

	public:
		CcuriBridgeApi() {
			m_curi = NULL;
		}
		virtual ~CcuriBridgeApi() {}

		cmos_curi *getCuri(void) { if (NULL == m_curi) throw (0); return m_curi; }
		commandEventManager *getEventManager(void) { if (NULL == m_curi) throw (0); return &(m_curi->m_evtMgr); }
		curi::settings::alarmControl *getAlarmControl(void) { if (NULL == m_curi) throw (0); return &(m_curi->m_alarmControl); }

		void setCuriPointer(cmos_curi *curi) { m_curi = curi; }
	};

	friend class CcuriBridgeApi;

private:

	curi::settings::variableAccess m_curiVars;

	commandEventManager m_evtMgr;

	curi::settings::siteControl m_siteControl;
	curi::settings::masterSettings m_equipmentSettings;
	curi::plugins::equipment *m_equipmentController;
	curi::settings::alarmControl m_alarmControl;
	CcuriBridgeApi m_bridges;


	strArray        m_gotSarrayStr;
	strArrayMap     m_sam;
	_TIMEVAL_       m_myTimer;
	mapInfoArray    m_miar;


	bool            m_autoTestPaused;
	bool            m_showBinning;
	bool            m_showArrayParameters;
	bool            m_isSimulator;

	ROBOT_CONDITION_FUNCTION m_onRobotCondition;
	void *m_RobotConditionFuncParam;

	bool m_delayedStartSignal;
	robotCommSequenceCondition m_nextForcedCondition;

	cmos_PrecisionTimer m_curiTimer;

	unsigned int    m_rotateActiveSites;

	curi::utilities::CmutexCtrl       m_interfaceAccess;
	curi::utilities::CsemaphoreCtrl   m_equipmentAccess;
	commandSequence m_emptyCommandSequence;
	bool            m_isPausing;
	bool            m_isResuming;
	std::vector<int32_t> m_manualSites;
	CURI_LONG m_supportedEventApi;
	CURI_LONG m_supportedUserHookEventApi;
	void *m_voidStackClassPtr;


public:
	cmos_curi();
	virtual ~cmos_curi();

private:
	bool useEquipment(const std::string& newEquip, bool needLock = true);
	bool startEquipment(void);
	bool closeEquipment(void);
	bool init(bool resetAll);
	void showAllGetSetVariables(std::ostream& output, const std::string& indentor);
	// void update_sitesSupported(void);

	//	curi::settings::siteControl& getSiteControl(void) { return reinterpret_cast<curi::settings::siteControl& >(*this); } 



public: // Control function lists.
	inline curi::utilities::CmutexCtrl& interfaceAccess(void) { return m_interfaceAccess; }

	const std::string& redirectToken(const std::string& token, std::vector<std::string>& updateTo, bool toVector = false, const std::string& key = "Current Equipment", const std::string& badEquip = "Unknown Equipment Selected");

	void                   set                 (const std::string& token, CURI_LONG value) throw (CMOS_CURI_exception &);
	void                   set                 (const std::string& token, CURI_LONG value, CURI_LONG site) throw (CMOS_CURI_exception &);
	void                   set                 (const std::string& token, CURI_LONG value, const i2iMap & siteMap) throw (CMOS_CURI_exception &);

	void                   set                 (const std::string& token, const std::string&  value) throw (CMOS_CURI_exception &);
	void                   set                 (const std::string& token, const std::string&  value, CURI_LONG site) throw (CMOS_CURI_exception &);
	void                   set                 (const std::string& token, const std::string&  value, const i2iMap & siteMap) throw (CMOS_CURI_exception &);

	const std::string&     get                 (const std::string& token) throw (CMOS_CURI_exception &);
	const std::string&     get                 (const std::string& token, int site) throw (CMOS_CURI_exception &);
	const int2Str&         get                 (const std::string& token, const i2iMap & siteMap, int2Str& retStrs) throw (CMOS_CURI_exception &);
	const int2Str&         get_allSites        (const std::string& token) throw (CMOS_CURI_exception &);

	const strArray&        getSarray           (const std::string& token) throw (CMOS_CURI_exception &);
	const strArray&        getSarray           (const std::string& token, CURI_LONG site) throw (CMOS_CURI_exception &);
	const strArrayMap&     getSarray           (const std::string& token, const i2iMap & siteMap) throw (CMOS_CURI_exception &);
	const strArrayMap&     getSarray_allSites  (const std::string& token) throw (CMOS_CURI_exception &);

	const commandSequence& invoke              (bool& status, const std::string& token) throw (CMOS_CURI_shutdown);
	const commandSequence& invoke              (bool& status, const std::string& token, CURI_LONG site) throw (CMOS_CURI_shutdown);
	const commandSequence& invoke              (bool& status, const std::string& token, const std::string& param) throw (CMOS_CURI_shutdown);
	const commandSequence& invoke              (bool& status, const std::string& token, const std::string& param, CURI_LONG site) throw (CMOS_CURI_shutdown);
	const commandSequence& invoke              (bool& status, const std::string& token, const i2iMap & siteMap) throw (CMOS_CURI_shutdown);
	const commandSequence& invoke              (bool& status, const std::string& token, const std::string& param, const i2iMap & siteMap) throw (CMOS_CURI_shutdown);

	const commandSequence& get_commandSequence (void);
	bool					prepSitesReady		(void);
	bool 			        getSitesReadyForTest(i2iMap& sitesReady);

	//	const commandSequence& getSitesReady       (i2iMap &DEPRICATED_PARAMETER) throw (CMOS_CURI_exception &);
	bool				   getSitesReady       (bool pollingAllowed);

	const i2iMap&          getSitesTesting     (i2iMap& testingSites);

	const commandSequence& testingSites        (const i2iMap & siteMap);
	const commandSequence& testingSite         (CURI_LONG site, CURI_LONG serialNumber);
	const commandSequence& setEndTest          (const binInfoArray & bins, bool endMissing = false);
	const commandSequence& setEndTest          (CURI_LONG site, endTestStatus status, CURI_LONG softBin, CURI_LONG hardBin, bool retest, const std::string& softBinID, const std::string& hardBinID);
	const commandSequence& endActiveTests      (const std::string &endType);

	const mapInfoArray&    getMapCoOrdinates   (mapInfoArray& mi);
	const mapInfoArray&    getMapCoOrdinates   (const i2iMap & siteMap, mapInfoArray& mi);
	bool                   getMapCoOrdinates   (CURI_LONG site, CURI_LONG &X, CURI_LONG &Y, CURI_LONG &Z);

	bool                   setTesterSiteInfo   (const siteInfoArray & info) { return m_siteControl.setTesterSiteInfo(info); }
	const siteInfoArray &  getTesterSiteInfo   (const i2iMap & siteMap, siteInfoArray& sInfo) { return m_siteControl.getTesterSiteInfo(siteMap, sInfo); }
	const siteInfoArray &  getTesterSiteInfo   (siteInfoArray& sInfo) { return m_siteControl.getTesterSiteInfo(sInfo); }
	const siteInfoArray &  getSiteInfo         (siteInfoArray& sInfo) { return m_siteControl.getSiteInfo(sInfo); }
	const siteInfoArray &  getSiteInfo         (const i2iMap & siteMap, siteInfoArray& sInfo) { return m_siteControl.getSiteInfo(siteMap, sInfo); }
	inline const bool      isMapping           (void) { return m_siteControl.isMapping(); }
	inline curi::settings::siteControl& siteControl(void) { return m_siteControl; }
	bool postCreateInit(void);

	bool indexToZ(CURI_LONG X, CURI_LONG Y, CURI_LONG Z, CURI_LONG site);

	// Only set if null, this allows the interface to call it as many times as it wants safly.
	inline void set_robotCondition_func(ROBOT_CONDITION_FUNCTION func, void *param) { if (!m_onRobotCondition) {m_onRobotCondition = func; m_RobotConditionFuncParam = param;} }

	inline CURI_LONG getEquipmentSitesSupported(void) { return m_siteControl.sitesSupported(); }

	inline bool DelayedStartSignal(void) { m_delayedStartSignal = true; return m_delayedStartSignal; }

	inline bool setNextCondition(robotCommSequenceCondition condition) { m_nextForcedCondition = condition; return true; }

	inline commandEventManager& getEvtMgr(void) { return m_evtMgr; }

	curi::plugins::equipment *currentEquipment(void);

	inline curi::settings::alarmControl& alarmControl(void) { return m_alarmControl; }

	void resetTopLevelTies(void);

	bool setDeviceNumber(CURI_LONG site, CURI_LONG value, bool equipmentSite, bool redirectSite) { return m_siteControl.setDeviceNumber(site, value, equipmentSite, redirectSite); }
	bool getDeviceNumber(CURI_LONG site, CURI_LONG & value, bool equipmentSite, bool redirectSite) { return m_siteControl.getDeviceNumber(site, value, equipmentSite, redirectSite); }

	bool setRetestFlag(CURI_LONG site, bool value, bool equipmentSite, bool redirectSite) { return m_siteControl.setRetestFlag(site, value, equipmentSite, redirectSite); }
	bool getRetestFlag(CURI_LONG site, bool& value, bool equipmentSite, bool redirectSite) { return m_siteControl.getRetestFlag(site, value, equipmentSite, redirectSite); }

	curi::settings::variableAccess& findVariableReference(const std::string& token, bool setIfMissing, bool& isNewToken);

	const binInfoArray& binsCollected(void) { return m_siteControl.binsCollected(); }
	bool hookCommand(const std::string& command, const std::string& param1, CURI_ULONG param2, bool param3);
	bool userState(const std::string& stateStr, const std::string& stateInfo, CURI_LONG stateMajorKey,CURI_LONG stateMinorKey);
	bool createPoll(const std::string& pollReference, const std::string& pollStr, CURI_LONG pollID, std::string& pollReply, CURI_ULONG approxTime_ms);
	bool createPoll(const std::string& pollReference, const std::string& pollStr, CURI_LONG pollID, CURI_ULONG approxTime_ms);
	bool userError(const std::string& errMsg, CURI_LONG code, const std::string& codeStr, const std::vector<std::string>& options, bool triggerAlarm);
	bool userErrorResponse(const std::vector<CURI_LONG>& vLong, const std::vector<std::string>& vString);

	const CURI_LONG& getSupportedEventAPIinfo(void) const { return m_supportedEventApi; }
	const CURI_LONG& getSupportedUserHookEventAPIinfo(void) const { return m_supportedUserHookEventApi; }
	bool isSupportedEventAPI(CURI_LONG eventMask) { return (0 != ((m_supportedEventApi | m_supportedUserHookEventApi) & eventMask)); }

	void *setVoidStackClass(void * ptr) { m_voidStackClassPtr = ptr; return ptr; }
	inline void *getVoidStackClass(void) { return m_voidStackClassPtr; }
	bool enableEvents(const std::string& eventStr, CURI_LONG &eventData, bool userEvent);

	bool commandEventProcessed(InterfaceControlEvent whichEvent, commandEventManager::stackElement *stackElem);

};



class isgInterfaceEntryKey : public cmos_curi { // Temp class defination to allow compile, will be expanded later
public:
	typedef std::map<CURI_ULONG, isgInterfaceEntryKey* > ul2EntryKey;
private:
	uint32_t m_keyVal;
	static bool m_firstInterface;
	static ul2EntryKey  m_l2iKey;

	// This will have all the other components in it.
	// This includes the event manager, the equipment interfaces, the protocol interfaces et al.
	// In fact, this will become full the wrapper to cmos_curi.cpp
public:
	isgInterfaceEntryKey();
	virtual ~isgInterfaceEntryKey();

};
//CMOS_PHIF_exception e("class siteStrings");



#endif // _CMOS_PHIF_INTERNAL_HEADER_INCLUDED_ // Picket fence
