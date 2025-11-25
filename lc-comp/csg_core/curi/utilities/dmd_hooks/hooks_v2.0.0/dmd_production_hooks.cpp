#include "dmd_production_hooks.h"
#include <cmos_curi_types.h>
#include <iostream>

#define SHOW_DEBUG_INFO 0
// Even though these hooks are for Diamond linux only, there is still some debug options available on windows, so 
// check the platform to insure we are on Linux when trying to build for Diamond.

#if (!defined(WIN32) && !defined(_WINDOWS))
#define LOAD_DMD_SERIAL_NUM_FUNCTION 1
#include <CscDmd.h>
#endif



CUserModifiedHooks::CUserModifiedHooks(isg::platform_interface::CUserInterface& cCtrl, std::string& errStr, CURI_LONG& errCode,
                const std::string& name,
                const std::string& versionStr,
				CURI_LONG versionNum) : isg::platform_interface::CUserHooks(cCtrl, errStr, errCode, name, versionStr, versionNum)
{
}

CUserModifiedHooks::~CUserModifiedHooks()
{
}




bool CUserModifiedHooks::equipmentStatusChange(const std::string &equipmentID, bool loadStatus, bool mappingEquipment, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	if (SHOW_DEBUG_INFO) std::cout << "UserHooks: equipmentStatusChange" << std::endl;
	return true;
}

bool CUserModifiedHooks::lotStart(std::string &lotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	if (SHOW_DEBUG_INFO) std::cout << "UserHooks: lotStart" << std::endl;
	return true;
}

bool CUserModifiedHooks::subLotStart(std::string &subLotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	if (SHOW_DEBUG_INFO) std::cout << "UserHooks: subLotStart" << std::endl;
	return true;
}

bool CUserModifiedHooks::mapStart(std::string &mapID, CURI_LONG &mapNumber, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	if (SHOW_DEBUG_INFO) std::cout << "UserHooks: mapStart" << std::endl;
	return true;
}

bool CUserModifiedHooks::mapEnd(const std::string &mapID, const CURI_LONG mapNumber, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
	if (SHOW_DEBUG_INFO) std::cout << "UserHooks: mapEnd" << std::endl;
	return true;
}

bool CUserModifiedHooks::subLotEnd(const std::string &subLotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
	if (SHOW_DEBUG_INFO) std::cout << "UserHooks: subLotEnd" << std::endl;
	return true;
}

bool CUserModifiedHooks::lotEnd(const std::string &lotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
	if (SHOW_DEBUG_INFO) std::cout << "UserHooks: lotEnd" << std::endl;
	return true;
}

bool CUserModifiedHooks::deviceStart(CURI_LONG site, CURI_LONG &deviceNumber, bool isMap, const mapInfo &currentMapInfo, bool &isRetest, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	if (SHOW_DEBUG_INFO) std::cout << "UserHooks: deviceStart" << std::endl;
	return true;
}

bool CUserModifiedHooks::deviceEnd(CURI_LONG deviceNumber, binInfo &currentBinInfo, bool isMap, const mapInfo &currentMapInfo, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
	if (SHOW_DEBUG_INFO) std::cout << "UserHooks: deviceEnd" << std::endl;
	return true;
}


bool CUserModifiedHooks::modifySitesReady(const std::vector<CURI_LONG> &siteReadyList, std::vector<bool> &testDut, std::vector<bool> &binDut)
{
#ifdef LOAD_DMD_SERIAL_NUM_FUNCTION

	// On Diamond, we only have the option to set the serial number for the next device to be tested (so it seams),
	// so, just grab the device number for the first die in the set and use that.
	uint32_t lowestSite = (uint32_t) -1; // -1 gets the first site's device number, we could
												   // also scan the site ready list to find this if we wanted.

#if 0
	for (size_t idx = 0; idx < siteReadyList.size(); idx++) if ((unsigned long)siteReadyList[idx] < lowestSite) lowestSite = (unsigned long)siteReadyList[idx];
#endif

	int32_t val = -1;
	ctrl().getDeviceNumber(val, lowestSite);


	if (SHOW_DEBUG_INFO) {
	    std::cout << "UserHooks: Set Base Serial Number:       " << val << " (";
	    for (size_t idx = 0; idx < siteReadyList.size(); idx++) {
	        std::cout << siteReadyList[idx];
	        if (idx+1 == siteReadyList.size()) std::cout << ")";
	        else std::cout << ",";
	    }
            std::cout << std::endl;
	}
	cscExec->Datalog()->setSerialNumber(val);

#else
	std::cout << "UserHooks: modifySitesReady";
#if 1
	CURI_LONG val = -1;
	bool ok = ctrl().getDeviceNumber(val, -1);
	if (ok && SHOW_DEBUG_INFO) std::cout << ", First site device number: " << val << std::endl;
#else
	if (SHOW_DEBUG_INFO) {
	    for (size_t idx = 0; idx < siteReadyList.size(); idx++) {
		std::cout << " : " << siteReadyList[idx] << ",";
		int32_t val = -1;
		ctrl().getDeviceNumber(val, siteReadyList[idx]);
		std::cout << val;
	    }
	std::cout << std::endl;
        }
#endif
#endif

	return true;
}

bool CUserModifiedHooks::syncGroupStart(const std::vector<CURI_LONG> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime)
{
	if (SHOW_DEBUG_INFO) std::cout << "UserHooks: syncGroupStart" << std::endl;
	return true;
}

bool CUserModifiedHooks::syncGroupEnd(const std::vector<CURI_LONG> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime)
{
	if (SHOW_DEBUG_INFO) std::cout << "UserHooks: syncGroupEnd" << std::endl;
	return true;
}

bool CUserModifiedHooks::onAlarm(bool system_alarm, bool critical_alarm, const std::string alarmReference, const std::string& alarmStr, CURI_LONG alarmID, std::string& alarmReply, const _TIMEVAL_ &alarmTime)
{
	if (SHOW_DEBUG_INFO) std::cout << "UserHooks: onAlarm" << std::endl;
	return true;
}

bool CUserModifiedHooks::clearAlarm(const std::string& alarmReference)
{
	if (SHOW_DEBUG_INFO) std::cout << "UserHooks: clearAlarm" << std::endl;
	return true;
}

bool CUserModifiedHooks::datalogUpdate(const CURI_LONG site, const std::string &token, const std::string &value, bool newToken)
{
	if (SHOW_DEBUG_INFO) std::cout << "UserHooks: datalogUpdate" << std::endl;
	return true;
}

bool CUserModifiedHooks::onRobotCondition(const std::string& condition)
{
	if (SHOW_DEBUG_INFO) std::cout << "UserHooks: onRobotCondition" << std::endl;
	return true;
}
