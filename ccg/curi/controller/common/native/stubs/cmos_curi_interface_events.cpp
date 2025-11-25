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

bool isg::platform_interface::events::mapStart(std::string &mapID, long &mapNumber, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	return true;
}

bool isg::platform_interface::events::mapEnd(const std::string &mapID, const long mapNumber, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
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

bool isg::platform_interface::events::deviceStart(long site, long &deviceNumber, bool isMap, const mapInfo &currentMapInfo, bool &isRetest, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	return true;
}

bool isg::platform_interface::events::deviceEnd(long deviceNumber, binInfo &currentBinInfo, bool isMap, const mapInfo &currentMapInfo, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
	return true;
}


bool isg::platform_interface::events::modifySitesReady(const std::vector<long> &siteReadyList, std::vector<bool> &testDut, std::vector<bool> &binDut)
{
	return true;
}

bool isg::platform_interface::events::syncGroupStart(const std::vector<long> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime)
{
	return true;
}

bool isg::platform_interface::events::syncGroupEnd(const std::vector<long> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime)
{
	return true;
}

bool isg::platform_interface::events::onAlarm(bool system_alarm, bool critical_alarm, const std::string alarmReference, const std::string& alarmStr, long alarmID, std::string& alarmReply, const _TIMEVAL_ &alarmTime)
{
	return true;
}

bool isg::platform_interface::events::clearAlarm(const std::string& alarmReference)
{
	return true;
}

bool isg::platform_interface::events::datalogUpdate(const long site, const std::string &token, const std::string &value, bool newToken)
{
	return true;
}

bool isg::platform_interface::events::onRobotCondition(const std::string& condition)
{
	return true;
}
