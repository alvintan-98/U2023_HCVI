#include <cmos_curi_platform.h>
#include <cmos_PrecisionTimer.h>
#include <cmos_curi_types.h>
#include <cmos_curi_interface_events.h>
#include <curi_userHooks.h>

class CUserModifiedHooks : public isg::platform_interface::CUserHooks {
private:
public:
	CUserModifiedHooks(
		isg::platform_interface::CUserInterface& cCtrl,
		std::string& errStr,
		long& errCode,
		const std::string& name,
		const std::string& versionStr,
		long versionNum);

	virtual ~CUserModifiedHooks();


	bool equipmentStatusChange(const std::string &equipmentID, bool loadStatus, bool mappingEquipment, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
	bool lotStart(std::string &lotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
	bool subLotStart(std::string &subLotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
	bool mapStart(std::string &mapID, long &mapNumber, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
	bool mapEnd(const std::string &mapID, const long mapNumber, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime);
	bool subLotEnd(const std::string &subLotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime);
	bool lotEnd(const std::string &lotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime);
	bool deviceStart(long site, long &deviceNumber, bool isMap, const mapInfo &currentMapInfo, bool &isRetest, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
	bool deviceEnd(long deviceNumber, binInfo &currentBinInfo, bool isMap, const mapInfo &currentMapInfo, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime);
	bool modifySitesReady(const std::vector<long> &siteReadyList, std::vector<bool> &testDut, std::vector<bool> &binDut);
	bool syncGroupStart(const std::vector<long> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime);
	bool syncGroupEnd(const std::vector<long> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime);
	bool onAlarm(bool system_alarm, bool critical_alarm, const std::string alarmReference, const std::string& alarmStr, long alarmID, std::string& alarmReply, const _TIMEVAL_ &alarmTime);
	bool clearAlarm(const std::string& alarmReference);
	bool datalogUpdate(const long site, const std::string &token, const std::string &value, bool newToken);
	bool onRobotCondition(const std::string& condition);


};

ISG_REGISTER_USER_HOOKS register_user_hooks(isg::platform_interface::CUserInterface& cCtrl, std::string& errStr, long& errCode);

ISG_DEREGISTER_USER_HOOKS deregister_user_hooks(isg::platform_interface::CUserHooks *theseHooks);

