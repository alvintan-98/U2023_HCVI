#include "demo_hooks.h"


CDemoHooks::CDemoHooks(isg::platform_interface::CUserInterface& cCtrl, std::string& errStr, CURI_LONG& errCode,
                const std::string& name,
                const std::string& versionStr,
				CURI_LONG versionNum) : isg::platform_interface::CUserHooks(cCtrl, errStr, errCode, name, versionStr, versionNum)
{
}

CDemoHooks::~CDemoHooks()
{
}

bool CDemoHooks::equipmentStatusChange(const std::string &equipmentID, bool loadStatus, bool mappingEquipment, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	debugOut("UserHooks: equipmentStatusChange", true);
	return true;
}

bool CDemoHooks::lotStart(std::string &lotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	debugOut("UserHooks: lotStart", true);
	return true;
}

bool CDemoHooks::subLotStart(std::string &subLotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	debugOut("UserHooks: subLotStart", true);
	return true;
}

bool CDemoHooks::mapStart(std::string &mapID, CURI_LONG &mapNumber, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	debugOut("UserHooks: mapStart", true);
	return true;
}

bool CDemoHooks::mapEnd(const std::string &mapID, const CURI_LONG mapNumber, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
	debugOut("UserHooks: mapEnd", true);
	return true;
}

bool CDemoHooks::subLotEnd(const std::string &subLotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
	debugOut("UserHooks: subLotEnd", true);
	return true;
}

bool CDemoHooks::lotEnd(const std::string &lotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
	debugOut("UserHooks: lotEnd", true);
	return true;
}

bool CDemoHooks::deviceStart(CURI_LONG site, CURI_LONG &deviceNumber, bool isMap, const mapInfo &currentMapInfo, bool &isRetest, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	debugOut("UserHooks: deviceStart", true);
	return true;
}

bool CDemoHooks::deviceEnd(CURI_LONG deviceNumber, binInfo &currentBinInfo, bool isMap, const mapInfo &currentMapInfo, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
	debugOut("UserHooks: deviceEnd", true);
	return true;
}


bool CDemoHooks::modifySitesReady(const std::vector<CURI_LONG> &siteReadyList, std::vector<bool> &testDut, std::vector<bool> &binDut)
{
	debugOut("UserHooks: modifySitesReady", true);
	return true;
}

bool CDemoHooks::syncGroupStart(const std::vector<CURI_LONG> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime)
{
	debugOut("UserHooks: syncGroupStart", true);
	return true;
}

bool CDemoHooks::syncGroupEnd(const std::vector<CURI_LONG> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime)
{
	debugOut("UserHooks: syncGroupEnd", true);
	return true;
}

bool CDemoHooks::onAlarm(bool system_alarm, bool critical_alarm, const std::string alarmReference, const std::string& alarmStr, CURI_LONG alarmID, std::string& alarmReply, const _TIMEVAL_ &alarmTime)
{
	debugOut("UserHooks: onAlarm", true);
	return true;
}

bool CDemoHooks::clearAlarm(const std::string& alarmReference)
{
	debugOut("UserHooks: clearAlarm", true);
	return true;
}

bool CDemoHooks::datalogUpdate(const CURI_LONG site, const std::string &token, const std::string &value, bool newToken)
{
	debugOut("UserHooks: datalogUpdate", true);
	return true;
}

bool CDemoHooks::onRobotCondition(const std::string& condition)
{
	debugOut("UserHooks: onRobotCondition", true);
	return true;
}

bool CDemoHooks::stateChange(const std::string& stateStr, const std::string& stateInfo, bool stateChanged, CURI_LONG stateMajorKey,CURI_LONG stateMinorKey, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime)
{
	debugOut("UserHooks: stateChange", true);
	return true;
}

bool CDemoHooks::onPoll(const std::string& pollReference, const std::string& pollStr, CURI_LONG pollID, std::string& pollReply, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime)
{
	debugOut("UserHooks: onPoll", true);
	return true;
}

bool CDemoHooks::onCommand(const std::string& command, const std::string& param1, CURI_ULONG param2, bool param3, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime)
{
	debugOut("UserHooks: onCommand: ") << command;
	debugOut(" : ") << param1;
	debugOut(" : ") << param2;
	debugOut((param3 ? " : TRUE" : " : false"), true);
	return true;
}


bool CDemoHooks::onUserError(CURI_LONG errorKey, const std::string& errMsg, CURI_LONG code, const std::string& codeStr, const std::vector<std::string>& options, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime)
{
	debugOut("UserHooks: onUserError ") << errMsg << std::endl;
	for (size_t idx = 0; idx < options.size(); idx++) {
	    debugOut("                ") << idx << ". " <<options[idx] << std::endl;
	}
	return true;
}

bool CDemoHooks::onUserErrorResponse(CURI_LONG errorKey, const std::vector<CURI_LONG>& vVals, const std::vector<std::string>& vStrs, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime)
{
	debugOut("UserHooks: onUserErrorResponse ") << vVals[0] << std::endl;
	return true;
}

