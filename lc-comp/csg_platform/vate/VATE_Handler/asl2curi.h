/*---------------------------------------------------------------------------------------------------
HISTORY
09/28/11 rmkrtchy ERT 137897: Manual handlers allows using max 4 sites
01/19/12 rmkrtchy MERGE
----------------------------------------------------------------------------------------------------*/

#ifndef __ASL2CURI_H_INCLUDED__

// This header file is only seen by handler.dll, it should not be viewed
// by test.exe

#include <cmos_curi_interface.h>

//#ifdef _ASL2CURI_H_MASTER_

#ifdef _VATE_BRIDGE_API_MASTER_
#define EXTERN_REF extern __declspec(dllexport)
#define EXTERN_CLASS __declspec(dllexport)
#else
#define EXTERN_REF extern __declspec(dllimport) 
#define EXTERN_CLASS __declspec(dllimport) 
#endif

// The ASL group added this to aslhandler.h in 6.3.0, only define if not set.
#ifndef UNUSED_COORDINATE
#define UNUSED_COORDINATE	-32768
#endif

class CAslCallbacks;

namespace isg {
	namespace vate {
		namespace production {
			class CUserLaser;
			class CUserHooks;
		};
	};
};


typedef isg::vate::production::CUserHooks* (PLATFORM_CALLBACK *REGISTER_USER_HOOK_FUNC)(isg::vate::production::CUserInterface&, std::string&, long&);
typedef bool (PLATFORM_CALLBACK *CLEAR_USER_HOOK_FUNC)(isg::vate::production::CUserHooks*);


class EXTERN_CLASS Casl2curi : 
	public Handler_virtual,
	public isg_interface,
	public isg::platform_interface::plugins::CPluginError,
	public isg::vate::production::CUserInterface,
	public isg::vate::production::CRobotInterface,
    public isg::platform_interface::production::CLaser {
public:
	class aslHandInfo {
	private:
		static unsigned long s_coreIndex;
		static unsigned long s_customIndex;

		std::string m_longHandlerName;
		std::string m_shortHandlerName;
		bool m_isCore;
		bool m_isValid;
		unsigned long m_index;
		unsigned long m_type;
		unsigned long m_sitesSupported;
	public:
		aslHandInfo() {
			m_longHandlerName = "";
			m_shortHandlerName = "";
			m_isCore = true;
			m_isValid = false;
			m_index = 0;
			m_type = 0;
			m_sitesSupported = 1;
		}

		aslHandInfo(bool isCore, const std::string& handlerName, size_t shortHandLen, Casl2curi& ctrl) {
			m_longHandlerName = handlerName;
			if (handlerName.length() < shortHandLen) m_shortHandlerName = handlerName;
			else m_shortHandlerName = handlerName.substr(0, shortHandLen);
			m_isCore = isCore;
			if (m_isCore) {
				m_index = s_coreIndex;
				s_coreIndex++;
			}
			else {
				m_index = s_customIndex;
				s_customIndex++;
			}
			m_isValid = true;
			if (_strIcmp_("Manual", handlerName.c_str()) == 0) {
				m_type = MANUAL;
				m_sitesSupported = 128;
			}
			else if (_strIcmp_("Manual Cont.", handlerName.c_str()) == 0) {
				m_type = MANUAL_CONTINUOUS;
				m_sitesSupported = 128;
			}
			else { // need to look up info from ctrl.
				//for now, set to 1 & type to INTERFACE_CARD + index
				std::string l_settingToken = m_longHandlerName + std::string(":Communications Interface");
				const std::string& l_value = ctrl.get(l_settingToken);
				if (_STRNICMP_("TTL", l_value.c_str()) == 0) m_type = INTERFACE_CARD;
				else if (_STRNICMP_("GPIB", l_value.c_str()) == 0) m_type = INTERFACE_CARD + 1;
				else if (_STRNICMP_("RS232", l_value.c_str()) == 0) m_type = INTERFACE_CARD + 2;
				else if (_STRNICMP_("TCPIP", l_value.c_str()) == 0) m_type = INTERFACE_CARD + 3;
				else m_type = INTERFACE_CARD + 4;
			}
		}

		const std::string& handlerName(bool shortVersion = false) { return (shortVersion ? m_shortHandlerName : m_longHandlerName); }
		bool isValid(void) { return m_isValid; }
		bool isCore(void) { return m_isCore; }
		unsigned long index(void) { return m_index; }
		unsigned long type(void) { return m_type; }
		unsigned long sitesSupported(void) { return m_sitesSupported; }


		aslHandInfo* getPtr(void) { return this; }

		static void resetStaticCounts(void) { s_coreIndex = 0; s_customIndex = 0; }
		static unsigned long tableSize(bool core = true) { return (core ? s_coreIndex : s_customIndex);	}
	};

private:
	typedef std::map<std::string, aslHandInfo *, std::less<std::string> > str2AslHandInfo;
	typedef std::map<unsigned long, aslHandInfo * > ulong2AslHandInfo;
	std::vector<aslHandInfo> m_allHandlers;
	ulong2AslHandInfo m_coreHandlers;
	ulong2AslHandInfo m_customHandlers;
	str2AslHandInfo m_shortAccessHandler;
	str2AslHandInfo m_AccessHandler;

	bool m_virtualHandlerInUse;
	void *m_p_aslUI;
	static void *m_programPtr;
	bool m_indicesBuilt;
	CAslCallbacks m_aslCB;
	bool m_watchdogWantsAbort;
	HANDLE m_watchdogThreadHandle;
	unsigned m_watchdogThreadID;
	HANDLE m_watchDogMutex;
	bool m_haveWatchdogMutex;
	bool m_watchDogActive;
	bool m_doSingleShotEventCycle;
    bool m_singleShotEventComplete;
	bool m_manualMode;
    bool m_manCont;
	std::string m_defaultToManual;
	bool m_inLot;
	isg::vate::production::CUserLaser *m_userLaser;
	isg::vate::production::CUserHooks *m_userHooks;
	REGISTER_USER_HOOK_FUNC m_ruh;
	CLEAR_USER_HOOK_FUNC m_euh;
	bool m_localHooks;
	std::string m_currentCuriEquipment;
	long m_SkipSoftBin;
	long m_SkipHardBin;
	std::string m_vateVersionS;
	std::vector<long> m_vateVersion;

	static void watchdogThread(void *pasl2Curi);
	bool monitorWatchdogForTimeout(void);
public:
	Casl2curi();
	virtual ~Casl2curi();

	// Handler_virtual overloaded functions

	short wait_sot (char query_new_wafer);
	short bin_device (unsigned short bin_num);
	short stop(void);
	short start(void);

	// isg_interface overloaded functions

	bool equipmentStatusChange(const std::string &equipmentID, bool loadStatus, bool mappingEquipment, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
	bool lotStart(std::string &lotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
	bool subLotStart(std::string &subLotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
	bool mapStart(std::string &mapID, long &mapNumber, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
	bool mapEnd(const std::string &mapID, const long mapNumber, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime); // cannot reset name at end, only before end of map.
	bool subLotEnd(const std::string &subLotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime); // cannot reset name at end, only before end of subLot.
	bool lotEnd(const std::string &lotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime); // cannot reset name at end, only before end of Lot.
	bool deviceStart(long site, long &deviceNumber, bool isMap, const mapInfo &currentMapInfo, bool &isRetest, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
	bool deviceEnd(long deviceNumber, binInfo &currentBinInfo, bool isMap, const mapInfo &currentMapInfo, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime);
	bool modifySitesReady(const std::vector<long> &siteReadyList, std::vector<bool> &testDut, std::vector<bool> &binDut);
	bool syncGroupStart(const std::vector<long> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime);
	bool syncGroupEnd(const std::vector<long> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime);
	bool onAlarm(bool system_alarm, bool critical_alarm, const std::string alarmFrom, const std::string& alarmStr, long alarmID, std::string& alarmReply, const _TIMEVAL_ &alarmTime);
	bool clearAlarm(const std::string& alarmReference);
	bool datalogUpdate(const long site, const std::string &token, const std::string &value, bool newToken = false);
	bool onRobotCondition(const std::string& condition);

    // Get abstract interface references.
	isg::vate::production::CUserInterface& getVateProductionInterface(void) { return (*this); }
	isg::vate::production::CRobotInterface& robot(void);
	isg::vate::production::CProductionStdf& stdf(void);

    // CUserInterface functions.
	inline const std::string& errorStr(const std::string& e) { return CPluginError::errorStr(e); }
	inline const std::string& errorStr(void) { return CPluginError::errorStr(); }

	inline long errorCode(long e) { return CPluginError::errorCode(e); }
	inline long errorCode(void) { return CPluginError::errorCode(); }

	inline bool error(void) { return CPluginError::error(); }
	inline bool error(std::string& eStr, long& eL) { return CPluginError::error(eStr, eL); }

	bool process_user_message(char headerChar, const std::string& headerInfo, const std::string& message, bool showDialog, std::ostream& os, bool haltProduction);

	isg::platform_interface::production::CLaser& laser(void);

	// Casl2curi functions

	Handler_virtual *getVirtualHandler(void *p_aslUI, const std::string& handlerName);
	bool disableVirtualHandler(void);
	long setHandler(const std::string& whichHandler);
	char getHandlerType(const std::string& whichHandler);
	long getHandlerCategory(const std::string& whichHandler);
	bool manualMode(void) { sendToDebugStream("bool Casl2curi::manualMode(void)", FUNCTION_TRACE); return m_manualMode; }
	bool manualCont(void) { sendToDebugStream("bool Casl2curi::manualCont(void)", FUNCTION_TRACE); return m_manCont; }

	// CRobotInterface, This is a reduced set of the isg_interface that the user can access,
	inline bool invoke(const std::string& command) { sendToDebugStream("bool Casl2curi::invoke(const std::string& command)", FUNCTION_TRACE); return isg_interface::invoke(command, false); }
	inline bool invoke(const std::string& command, unsigned long site) { sendToDebugStream("bool Casl2curi::invoke(const std::string& command, unsigned long site)", FUNCTION_TRACE); return isg_interface::invoke(command, site, false); }
	inline bool invoke(const std::string& command, const std::string& param) { sendToDebugStream("bool Casl2curi::invoke(const std::string& command, const std::string& param)", FUNCTION_TRACE); return isg_interface::invoke(command, param, false); }
	inline bool invoke(const std::string& command, const std::string& param, unsigned long site) { sendToDebugStream("bool Casl2curi::invoke(const std::string& command, const std::string& param, unsigned long site)", FUNCTION_TRACE); return isg_interface::invoke(command, param, site,  false); }

	inline bool set(const std::string& token, long value) { sendToDebugStream("bool Casl2curi::set(const std::string& token, long value)", FUNCTION_TRACE); return isg_interface::set(token, value); }
	inline bool set(const std::string& token, long value, unsigned long site) { sendToDebugStream("bool Casl2curi::set(const std::string& token, long value, unsigned long site)", FUNCTION_TRACE); return isg_interface::set(token, value, site); }
	inline bool set(const std::string& token, const std::string& value) { sendToDebugStream("bool Casl2curi::set(const std::string& token, const std::string& value)", FUNCTION_TRACE); return isg_interface::set(token, value); }
	inline bool set(const std::string& token, const std::string& value, unsigned long site) { sendToDebugStream("bool Casl2curi::set(const std::string& token, const std::string& value, unsigned long site)", FUNCTION_TRACE); return isg_interface::set(token, value, site); }

	inline const std::string& get(const std::string& token) { sendToDebugStream("const std::string& Casl2curi::get(const std::string& token)", FUNCTION_TRACE); return isg_interface::get(token); }
	inline const std::string& get(const std::string& token, unsigned long site) { sendToDebugStream("const std::string& Casl2curi::get(const std::string& token, unsigned long site)", FUNCTION_TRACE); return isg_interface::get(token, site); }
	inline bool               get(const std::string& token, long& value) { 
		sendToDebugStream("bool Casl2curi::get(const std::string& token, long& value)", FUNCTION_TRACE); 
		const std::string& l_str = isg_interface::get(token);
		if (l_str.length() == 0) return false;
		if (sscanf(l_str.c_str(), "%ld", &value) == 1) return true;
		return false;
	}
	inline bool               get(const std::string& token, unsigned long site, long& value) {
		sendToDebugStream("bool Casl2curi::get(const std::string& token, unsigned long site, long& value)", FUNCTION_TRACE); 
		const std::string& l_str = isg_interface::get(token, site);
		if (l_str.length() == 0) return false;
		if (sscanf(l_str.c_str(), "%ld", &value) == 1) return true;
		return false;
	}

	bool indexTo(long X, long Y, long site) { sendToDebugStream("bool Casl2curi::bool indexTo(long X, long Y, long site)", FUNCTION_TRACE); return isg_interface::indexToZ(X, Y, 0, site); }
	bool indexToZ(long X, long Y, long Z, long site) { sendToDebugStream("bool Casl2curi::indexToZ(long X, long Y, long Z, long site)", FUNCTION_TRACE); return isg_interface::indexToZ(X, Y, Z, site); }

	bool setDeviceNumber(long value, long site) { sendToDebugStream("bool setDeviceNumber(long value, long site)", FUNCTION_TRACE); return isg_interface::setDeviceNumber(value, site); }
	bool getDeviceNumber(long& value, long site) { sendToDebugStream("getDeviceNumber(long& value, long site)", FUNCTION_TRACE); return isg_interface::getDeviceNumber(value, site); }

	const mapInfoArray& getTestingMapCoOrdinates(void) { sendToDebugStream("const mapInfoArray& getTestingMapCoOrdinates(void)", FUNCTION_TRACE); return isg_interface::getTestingMapCoOrdinates(); }

	bool getMapCoOrdinates(long site, long &X, long &Y, long &Z) { sendToDebugStream("", FUNCTION_TRACE); return isg_interface::getMapCoOrdinates(site, X, Y, Z); }

	const siteInfoArray& getSiteInfo(void) { sendToDebugStream("const siteInfoArray& getSiteInfo(void)", FUNCTION_TRACE); return isg_interface::getSiteInfo(); }

	long getEquipmentSitesSupported(void) { sendToDebugStream("long getEquipmentSitesSupported(void)", FUNCTION_TRACE); return isg_interface::getEquipmentSitesSupported(); }

	bool isMappingEquipment(void) { sendToDebugStream("bool isMappingEquipment(void)", FUNCTION_TRACE); return isg_interface::isMappingEquipment(); }
	bool getMapInfo(std::string& units, double& mapSize, double& dieHeight, double& dieWidth, std::string& mapOrientation, long& centerX, long& centerY, bool& upPositive, bool& rightPositive)
	{
		sendToDebugStream("bool getMapInfo(std::string& units, double& mapSize, double& dieHeight, double& dieWidth, std::string& mapOrientation, long& centerX, long& centerY, bool& upPositive, bool& rightPositive)", FUNCTION_TRACE);
		return isg_interface::getMapInfo(units, mapSize, dieHeight, dieWidth, mapOrientation, centerX, centerY, upPositive, rightPositive); 
	}

	bool setSiteActiveState(long site, bool isActive)
	{
		sendToDebugStream("bool setSiteActiveState(long site, bool isActive)", FUNCTION_TRACE);
		return false; // isg_interface::setSiteActiveState(site, isActive);
	}
	const binInfoArray& binsCollected(void) { sendToDebugStream("const binInfoArray& binsCollected(void)", FUNCTION_TRACE); return isg_interface::binsCollected(); }

	// CLaser function declarations
	bool displayLaserStop(const std::string& funcName);
	bool displayLaserException(const std::string& funcName);
	bool diePrep(const std::string& id = "", bool prepSwitch = false, double prepVal = 0.0);
	bool align(const std::string& id = "", bool alignSwitch = false, double alignVal = 0.0);
	bool checkComplete(const std::string& id = "", bool checkSwitch = false, double checkVal = 0.0);
	bool focus(const std::string& id = "", bool focusSwitch = false, double focusVal = 0.0);
	bool stop(const std::string& id = "", bool fast = false, double stopVal = 0.0);
	bool power(const std::string& id = "", bool onOff = false, double powerVal = 0.0);
	bool cut(isg::platform_interface::production::CTrimParameters& params);
	bool link_trim(isg::platform_interface::production::CTrimParameters& params);
	bool analog_trim(isg::platform_interface::production::CTrimParameters& params);
	bool setup(isg::platform_interface::production::CTrimParameters& params);
	bool user1(isg::platform_interface::production::CTrimParameters& params);
	bool user2(isg::platform_interface::production::CTrimParameters& params);
	bool user3(isg::platform_interface::production::CTrimParameters& params);
	bool user4(isg::platform_interface::production::CTrimParameters& params);

	///////////////////////////////////

	inline long getEquipmentCount(void) { sendToDebugStream("long Casl2curi::getEquipmentCount(void)", FUNCTION_TRACE); try {	return getSarray("EquipmentList").size();} catch (...) {}	return 0; }
	bool index2Name(long category, long index, char *handler_name, long sizeHandlerName);
	const std::string& index2Name(long category, long index);

//	const Str2Int& Equipment2Index(void) { return m_Equipment2Index; }
//	const Str2Str& hID2Equipment(void) { return m_hID2Equipment; }
	long getHandlerCatIndex(const std::string& handler_name);
//	long getHandlerCatIndex(void) { sendToDebugStream("long Casl2curi::getHandlerCatIndex(void)", FUNCTION_TRACE); return m_categoryIndex; }
	long getEquipmentTableSize(long category) { sendToDebugStream("long Casl2curi::getEquipmentTableSize(long category)", FUNCTION_TRACE); return aslHandInfo::tableSize((CUSTOM_HANDLER != category)); }

	CAslCallbacks& getAslCB(void) { sendToDebugStream("CAslCallbacks& Casl2curi::getAslCB(void)", FUNCTION_TRACE); return m_aslCB; }

	const std::vector<long>& getVersionInfo(void) { return m_vateVersion; }
	const std::string& getVersionString(void) { return m_vateVersionS; }

private:
	bool buildEquipmentTable(void);
	bool startWatchdog(double timeout);
	bool watchdogWantsAbort(void) { sendToDebugStream("bool Casl2curi::watchdogWantsAbort(void)", FUNCTION_TRACE); return m_watchdogWantsAbort; }
	bool stopWatchdog(void);
	void setupUserHookSubsystem(void);
	bool checkUserLaserSettings(void);


};

Casl2curi &getCtrl(void);

#define __ASL2CURI_H_INCLUDED__
#endif // __ASL2CURI_H_INCLUDED__
