#include <cmos_curi_platform.h>
#include <cmos_curi_interface.h>
#include <evxa/EVXA.hxx>
#include <evxa/EVX_Types.hxx>
#include "testerAccess.h"
#include "curiRobotIF.h"
#define STDF_ERROR_COORD ((unsigned short) -1)


// We could have just declared the return type in the CtesterAccess class,
// however as we want to distinguish that as an interface, we use this method instead,
class badAccess : public CtesterAccess {
public:
    bool clearAlarm(const std::string &alarmReference) {
        return false;
    }
    bool datalogUpdate(const long site, const std::string &token, const std::string &value, bool newToken) {
        return false;
    }
    bool deviceEnd(long deviceNumber, binInfo &currentBinInfo, bool isMap, const mapInfo &currentMapInfo, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime) {
        return false;
    }
    bool deviceStart(long site, long &deviceNumber, bool isMap, const mapInfo &currentMapInfo, bool &isRetest, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime) {
        return false;
    }
    bool equipmentStatusChange(const std::string &equipmentID, bool loadStatus, bool mappingEquipment, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime) {
        return false;
    }
    bool lotEnd(const std::string &lotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime) {
        return false;
    }
    bool lotStart(std::string &lotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime) {
        return false;
    }
    bool mapEnd(const std::string &mapID, const long mapNumber, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime) {
        return false;
    }
    bool mapStart(std::string &mapID, long &mapNumber, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime) {
        return false;
    }
    bool modifySitesReady(const std::vector<long> &siteReadyList, std::vector<bool> &testDut, std::vector<bool> &binDut) {
        return false;
    }
    bool onAlarm(bool system_alarm, bool critical_alarm, const std::string alarmReference, const std::string &alarmStr, long alarmID, std::string &alarmReply, const _TIMEVAL_ &alarmTime) {
        return false;
    }
    bool onRobotCondition(const std::string &condition) {
        return false;
    }
    bool startActiveSites(std::vector<START_ACTION> &startAction, const std::vector<int> &xCoOrd, const std::vector<int> &yCoOrd, const std::vector<int> &zCoOrd, std::vector<long> &deviceNumber, const i2iMap& sa) {
        return false;
    }
    bool subLotEnd(const std::string &subLotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime) {
        return false;
    }
    bool subLotStart(std::string &subLotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime) {
        return false;
    }
    bool syncGroupEnd(const std::vector<long> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime) {
        return false;
    }
    bool syncGroupStart(const std::vector<long> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime) {
        return false;
    }
} g_badAccess;


CcuriRobotIF::CcuriRobotIF() : m_testerAccess(g_badAccess)
{
}

CcuriRobotIF::CcuriRobotIF(CtesterAccess& ta) : m_testerAccess(ta)
{
}

CcuriRobotIF::~CcuriRobotIF()
{
}

bool CcuriRobotIF::poll(void)
{
// The timer is for the user to use, it was part of test_curi if -showTimer was set
// Do not set it here as it has no function for the polling.
//    set(std::string("Timer Result"), (long) 0);
//    invoke("Start Timer");

    std::vector<int> l_x, l_y, l_z;
    std::vector<long> ldevNum;
    std::vector<CtesterAccess::START_ACTION> l_sites;
    long l_tSiteCnt = getSiteInfo().size();
    bool ok = false;

    try {

            const i2iMap& sa = getSitesReady();
            unsigned long nSites = sa.size();
            if (nSites > 0) {
                i2iMap::const_iterator sa_iter;
                l_sites.resize(l_tSiteCnt+1, CtesterAccess::NO_ACTION);

                for (sa_iter = sa.begin(); sa_iter != sa.end(); sa_iter++) {
                    l_sites[sa_iter->second+1] = 1;
                }

                if (isMappingEquipment()) {
                    l_x.resize(l_tSiteCnt+1, STDF_ERROR_COORD);
                    l_y.resize(l_tSiteCnt+1, STDF_ERROR_COORD);
                    l_z.resize(l_tSiteCnt+1, STDF_ERROR_COORD);

                    const mapInfoArray& mapData = getMapCoOrdinates(sa);
                    for (size_t mIdx = 0; mIdx < mapData.size(); mIdx++) {
                        mapInfo curMap;
                        if (getVecElement(mapData, mIdx, curMap)) {
                            l_x[curMap.siteNumber+1] = curMap.x;
                            l_y[curMap.siteNumber+1] = curMap.y;
                        }
                    }


                }

		ok = true;
                // if (ok) ok = testingSites(sa);
                if (ok) ok = m_testerAccess.startActiveSites(l_sites, l_x, l_y, l_z, ldevNum, sa);

                // Need to check if start action and device number were changed, for now just go.
                if (ok) ok = invoke("WaitForBins");

            }

    }
    catch (...) {
	ok = false;
        _SLEEP_MSEC_(2);
    }

//    invoke("Stop Timer");
    return ok;
}


bool CcuriRobotIF::equipmentStatusChange(const std::string &equipmentID, bool loadStatus, bool mappingEquipment, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
    bool ok = m_testerAccess.equipmentStatusChange(equipmentID, loadStatus, mappingEquipment, startTime, runTime);
    if (!ok) ok = true; // prevent unused variable compiler warnings for the moment.
    return true;
}

bool CcuriRobotIF::lotStart(std::string &lotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
    bool ok = m_testerAccess.lotStart(lotID, startTime, runTime);
    if (!ok) ok = true;
    return true;
}

bool CcuriRobotIF::subLotStart(std::string &subLotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
    bool ok = m_testerAccess.subLotStart(subLotID, startTime, runTime);
    if (!ok) ok = true;
    return true;
}

bool CcuriRobotIF::mapStart(std::string &mapID, long &mapNumber, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
    bool ok = m_testerAccess.mapStart(mapID, mapNumber, startTime, runTime);
    if (!ok) ok = true;
    return true;
}

bool CcuriRobotIF::mapEnd(const std::string &mapID, const long mapNumber, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
    bool ok = m_testerAccess.mapEnd(mapID, mapNumber, endTime, runTime);
    if (!ok) ok = true;
    return true;
}

bool CcuriRobotIF::subLotEnd(const std::string &subLotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
    bool ok = m_testerAccess.subLotEnd(subLotID, endTime, runTime);
    if (!ok) ok = true;
    return true;
}

bool CcuriRobotIF::lotEnd(const std::string &lotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
    bool ok = m_testerAccess.lotEnd(lotID, endTime, runTime);
    if (!ok) ok = true;
    return true;
}

bool CcuriRobotIF::deviceStart(long site, long &deviceNumber, bool isMap, const mapInfo &currentMapInfo, bool &isRetest, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
    bool ok = m_testerAccess.deviceStart(site, deviceNumber, isMap, currentMapInfo, isRetest, startTime, runTime);
    if (!ok) ok = true;
    return true;
}

bool CcuriRobotIF::deviceEnd(long deviceNumber, binInfo &currentBinInfo, bool isMap, const mapInfo &currentMapInfo, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
    bool ok = m_testerAccess.deviceEnd(deviceNumber, currentBinInfo, isMap, currentMapInfo, endTime, runTime);
    if (!ok) ok = true;
    return true;
}

bool CcuriRobotIF::modifySitesReady(const std::vector<long> &siteReadyList, std::vector<bool> &testDut, std::vector<bool> &binDut)
{
    bool ok = m_testerAccess.modifySitesReady(siteReadyList, testDut, binDut);
    if (!ok) ok = true;
    return true;
}

bool CcuriRobotIF::syncGroupStart(const std::vector<long> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime)
{
    bool ok = m_testerAccess.syncGroupStart(syncSites, markTime, runTime);
    if (!ok) ok = true;
    return true;
}

bool CcuriRobotIF::syncGroupEnd(const std::vector<long> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime)
{
    bool ok = m_testerAccess.syncGroupEnd(syncSites, markTime, runTime);
    if (!ok) ok = true;
    return true;
}

bool CcuriRobotIF::onAlarm(bool system_alarm, bool critical_alarm, const std::string alarmReference, const std::string& alarmStr, long alarmID, std::string& alarmReply, const _TIMEVAL_ &alarmTime)
{
    bool ok = m_testerAccess.onAlarm(system_alarm, critical_alarm, alarmReference, alarmStr, alarmID, alarmReply, alarmTime);
    if (!ok) ok = true;
    return true;
}

bool CcuriRobotIF::clearAlarm(const std::string& alarmReference)
{
    bool ok = m_testerAccess.clearAlarm(alarmReference);
    if (!ok) ok = true;
    return true;
}

bool CcuriRobotIF::datalogUpdate(const long site, const std::string &token, const std::string &value, bool newToken)
{
    bool ok = m_testerAccess.datalogUpdate(site, token, value, newToken);
    if (!ok) ok = true;
    return true;
}

bool CcuriRobotIF::onRobotCondition(const std::string& condition)
{
    bool ok = m_testerAccess.onRobotCondition(condition);
    if (!ok) ok = true;
    return true;
}

