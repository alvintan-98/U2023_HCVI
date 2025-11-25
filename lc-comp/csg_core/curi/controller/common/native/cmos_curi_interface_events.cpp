#include "cmos_curi_platform.h"
#include "cmos_PrecisionTimer.h"
#include "cmos_curi_types.h"
#include "cmos_curi_interface_events.h"


isg::platform_interface::events::events()
{
}

isg::platform_interface::events::~events()
{
}


//-----------------------------------------------------------------------------------
//
// Public Callback events.
//
//-----------------------------------------------------------------------------------



bool isg::platform_interface::events::equipmentStatusChange(const std::string &equipmentID, bool loadStatus, bool mappingEquipment, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	return true;
}

bool isg::platform_interface::events::lotStart(std::string &lotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	return true;
}

bool isg::platform_interface::events::subLotStart(std::string &subLotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	return true;
}

bool isg::platform_interface::events::mapStart(std::string &mapID, CURI_LONG &mapNumber, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	return true;
}

bool isg::platform_interface::events::mapEnd(const std::string &mapID, const CURI_LONG mapNumber, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
	return true;
}

bool isg::platform_interface::events::subLotEnd(const std::string &subLotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
	return true;
}

bool isg::platform_interface::events::lotEnd(const std::string &lotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
	return true;
}

bool isg::platform_interface::events::deviceStart(CURI_LONG site, CURI_LONG &deviceNumber, bool isMap, const mapInfo &currentMapInfo, bool &isRetest, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	return true;
}

bool isg::platform_interface::events::deviceEnd(CURI_LONG deviceNumber, binInfo &currentBinInfo, bool isMap, const mapInfo &currentMapInfo, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
	return true;
}


bool isg::platform_interface::events::modifySitesReady(const std::vector<CURI_LONG> &siteReadyList, std::vector<bool> &testDut, std::vector<bool> &binDut)
{
	return false;
}

bool isg::platform_interface::events::syncGroupStart(const std::vector<CURI_LONG> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime)
{
	return true;
}

bool isg::platform_interface::events::syncGroupEnd(const std::vector<CURI_LONG> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime)
{
	return true;
}

bool isg::platform_interface::events::onAlarm(bool system_alarm, bool critical_alarm, const std::string alarmReference, const std::string& alarmStr, CURI_LONG alarmID, std::string& alarmReply, const _TIMEVAL_ &alarmTime)
{
	return true;
}

bool isg::platform_interface::events::clearAlarm(const std::string& alarmReference)
{
	return true;
}

bool isg::platform_interface::events::datalogUpdate(const CURI_LONG site, const std::string &token, const std::string &value, bool newToken)
{
	return true;
}

bool isg::platform_interface::events::onRobotCondition(const std::string& condition)
{
	return true;
}

bool isg::platform_interface::events::stateChange(const std::string& stateStr, const std::string& stateInfo, bool stateChanged, CURI_LONG stateMajorKey, CURI_LONG stateMinorKey, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime)
{
	return true;
}

bool isg::platform_interface::events::onPoll(const std::string& pollReference, const std::string& pollStr, CURI_LONG pollID, std::string& pollReply, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime)
{
	return true;
}

bool isg::platform_interface::events::onCommand(const std::string& command, const std::string& param1, CURI_ULONG param2, bool param3, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime)
{
	return true;
}

bool isg::platform_interface::events::onUserError(CURI_LONG errorKey, const std::string& errMsg, CURI_LONG code, const std::string& codeStr, const std::vector<std::string>& options, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime)
{
	return true;
}

bool isg::platform_interface::events::onUserErrorResponse(CURI_LONG errorKey, const std::vector<CURI_LONG>& vVals, const std::vector<std::string>& vStrs, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime)
{
	return true;
}

bool isg::platform_interface::events::validateEquipmentName(std::string& equipmentName,  const _TIMEVAL_& markTime, const _TIMEVAL_& runTime)
{
          // call the mispelled function for existing user modules.
          return validateEqupmentName(equipmentName,  markTime, runTime);
}

// This version is mispelled but kept for existing customers until marketing wants to remove it.
bool isg::platform_interface::events::validateEqupmentName(std::string& equipmentName,  const _TIMEVAL_& markTime, const _TIMEVAL_& runTime)
{
	return true;
}

bool isg::platform_interface::events::getAltEvents(isg::platform_interface::events* &altEvents)
{
       altEvents = NULL;
       return false;
}

bool isg::platform_interface::events::onLogCommunications(CURI_LONG cmdType, CURI_LONG errorCode, std::vector<std::string>& logData, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime)
{
	return true;
}



// From cmos_PrecisionTimer.h
const char* cmos_PrecisionTimer::getTimeStr(bool useDiff) 
{
    static char buf[128];
    if (useDiff) sprintf(buf, "%u:%06u", static_cast<uint32_t>(m_diffTime.tv_sec), static_cast<uint32_t>(m_diffTime.tv_usec));
    else  sprintf(buf, "%u:%06u", static_cast<uint32_t>(m_runTime.tv_sec), static_cast<uint32_t>(m_runTime.tv_usec));
    return (const char *) buf;
}
