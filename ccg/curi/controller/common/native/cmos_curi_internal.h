#ifndef _CMOS_PHIF_INTERNAL_HEADER_INCLUDED_ // Picket fence

#include "cmos_curi_platform.h"
#include "cmos_PrecisionTimer.h"
#include "cmos_curi_types.h"
#include "cmos_curi_mutex.h"
#include "cmos_curi_ctrl.h"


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

// class cmos_curi : public commandEventManager {
class cmos_curi {
private:

	curi::settings::variableAccess m_curiVars;

	commandEventManager m_evtMgr;

	curi::settings::siteControl m_siteControl;
	curi::settings::masterSettings m_equipmentSettings;
	curi::plugins::equipment *m_equipmentController;
	curi::settings::alarmControl m_alarmControl;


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

	mutexCtrl       m_interfaceAccess;
	mutexCtrl       m_equipmentControllerMutex;
	commandSequence m_emptyCommandSequence;
	bool            m_isPausing;


public:
	cmos_curi();
	virtual ~cmos_curi() {}

private:
	bool useEquipment(const std::string& newEquip);
	bool startEquipment(void);
	bool closeEquipment(void);
	bool init(bool resetAll);
	void showAllGetSetVariables(std::ostream& output, const std::string& indentor);
	// void update_sitesSupported(void);

//	curi::settings::siteControl& getSiteControl(void) { return reinterpret_cast<curi::settings::siteControl& >(*this); } 



public: // Control function lists.
	inline mutexCtrl& interfaceAccess(void) { return m_interfaceAccess; }


	void                   set                 (const std::string& token, long value) throw (CMOS_CURI_exception &);
	void                   set                 (const std::string& token, long value, long site) throw (CMOS_CURI_exception &);
	void                   set                 (const std::string& token, long value, const i2iMap & siteMap) throw (CMOS_CURI_exception &);

	void                   set                 (const std::string& token, const std::string&  value) throw (CMOS_CURI_exception &);
	void                   set                 (const std::string& token, const std::string&  value, long site) throw (CMOS_CURI_exception &);
	void                   set                 (const std::string& token, const std::string&  value, const i2iMap & siteMap) throw (CMOS_CURI_exception &);

	const std::string&     get                 (const std::string& token) throw (CMOS_CURI_exception &);	
	const std::string&     get                 (const std::string& token, int site) throw (CMOS_CURI_exception &);
	const int2Str&         get                 (const std::string& token, const i2iMap & siteMap) throw (CMOS_CURI_exception &);	
	const int2Str&         get_allSites        (const std::string& token) throw (CMOS_CURI_exception &);

	const strArray&        getSarray           (const std::string& token) throw (CMOS_CURI_exception &);
	const strArray&        getSarray           (const std::string& token, long site) throw (CMOS_CURI_exception &);
	const strArrayMap&     getSarray           (const std::string& token, const i2iMap & siteMap) throw (CMOS_CURI_exception &);
	const strArrayMap&     getSarray_allSites  (const std::string& token) throw (CMOS_CURI_exception &);

	const commandSequence& invoke              (bool& status, const std::string& token) throw (CMOS_CURI_shutdown);
	const commandSequence& invoke              (bool& status, const std::string& token, long site) throw (CMOS_CURI_shutdown);
	const commandSequence& invoke              (bool& status, const std::string& token, const std::string& param) throw (CMOS_CURI_shutdown);
	const commandSequence& invoke              (bool& status, const std::string& token, const std::string& param, long site) throw (CMOS_CURI_shutdown);
	const commandSequence& invoke              (bool& status, const std::string& token, const i2iMap & siteMap) throw (CMOS_CURI_shutdown);
	const commandSequence& invoke              (bool& status, const std::string& token, const std::string& param, const i2iMap & siteMap) throw (CMOS_CURI_shutdown);

	const commandSequence& get_commandSequence (void);
	bool					prepSitesReady		(void);
	const i2iMap&			getSitesReadyForTest(void);

//	const commandSequence& getSitesReady       (i2iMap &DEPRICATED_PARAMETER) throw (CMOS_CURI_exception &);
	bool				   getSitesReady       (void);

	const i2iMap&          getSitesTesting     (void);

	const commandSequence& testingSites        (const i2iMap & siteMap);
	const commandSequence& testingSite         (long site, long serialNumber);
	const commandSequence& setEndTest          (const binInfoArray & bins);
	const commandSequence& setEndTest          (long site, endTestStatus status, long softBin, long hardBin, bool retest, const std::string& softBinID, const std::string& hardBinID);
	const commandSequence& endActiveTests      (const std::string &endType);

	const mapInfoArray&    getMapCoOrdinates   (const i2iMap & siteMap);
	bool                   getMapCoOrdinates   (long site, long &X, long &Y, long &Z);
	bool                   setTesterSiteInfo   (const siteInfoArray & info) { return m_siteControl.setTesterSiteInfo(info); }
	const siteInfoArray &  getTesterSiteInfo   (const i2iMap & siteMap) { return m_siteControl.getTesterSiteInfo(siteMap); }
	const siteInfoArray &  getTesterSiteInfo   (void) { return m_siteControl.getTesterSiteInfo(); }
	const siteInfoArray &  getSiteInfo         (void) { return m_siteControl.getSiteInfo(); }
	const siteInfoArray &  getSiteInfo         (const i2iMap & siteMap) { return m_siteControl.getSiteInfo(siteMap); }
	inline const bool      isMapping           (void) { return m_siteControl.isMapping(); }
	inline curi::settings::siteControl& siteControl(void) { return m_siteControl; }
	bool postCreateInit(void);

	bool indexToZ(long X, long Y, long Z, long site);

	// Only set if null, this allows the interface to call it as many times as it wants safly.
	inline void set_robotCondition_func(ROBOT_CONDITION_FUNCTION func, void *param) { if (!m_onRobotCondition) {m_onRobotCondition = func; m_RobotConditionFuncParam = param;} }

	inline long getEquipmentSitesSupported(void) { return m_siteControl.sitesSupported(); }

	inline bool DelayedStartSignal(void) { m_delayedStartSignal = true; return m_delayedStartSignal; }

	inline bool setNextCondition(robotCommSequenceCondition condition) { m_nextForcedCondition = condition; return true; }

	inline commandEventManager& getEvtMgr(void) { return m_evtMgr; }

	curi::plugins::equipment *currentEquipment(void);

	inline curi::settings::alarmControl& alarmControl(void) { return m_alarmControl; }

	void resetTopLevelTies(void);

	bool setDeviceNumber(long site, long value) { return m_siteControl.setDeviceNumber(site, value); }
	bool getDeviceNumber(long site, long& value) { return m_siteControl.getDeviceNumber(site, value); }

	bool setRetestFlag(long site, bool value) { return m_siteControl.setRetestFlag(site, value); }
	bool getRetestFlag(long site, bool& value) { return m_siteControl.getRetestFlag(site, value); }

	curi::settings::variableAccess& findVariableReference(const std::string& token, bool setIfMissing, bool& isNewToken);

};


class isgInterfaceEntryKey : public cmos_curi { // Temp class defination to allow compile, will be expanded later
public:
	typedef std::map<unsigned long, isgInterfaceEntryKey* > ul2EntryKey;
private:
	unsigned long m_keyVal;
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


	
#define _CMOS_PHIF_INTERNAL_HEADER_INCLUDED_ // Picket fence
#endif // _CMOS_PHIF_INTERNAL_HEADER_INCLUDED_ // Picket fence
