#include "cmos_curi_internal.h"
#include <sstream>


using namespace curi::settings;


alarmCounters::alarmCounters()
{
	m_alarmID = 0;
	m_sysAlarmCnt = 0;
	m_equipAlarmCnt = 0;

	m_critAlarmCnt = 0;
	m_warnAlarmCnt = 0;
}

alarmCounters::~alarmCounters()
{
}


/*-----------------------------------------------*/


alarmEntry::alarmEntry(alarmCounters& alCtrs, const std::string& alarmFrom, const std::string& token, const std::string& param, curi::plugins::equipment *equip, int32_t alarmID)
: m_alarmCounters(alCtrs)
{
	m_alarmReference = false;
	m_alarmFrom = alarmFrom;
	m_token = token;
	m_param = param;
	m_alarmEquip = equip;

	m_criticalAlarm = true;
	m_alarmCounters.critAlarmCnt()++;
	m_systemAlarm = true;
	m_alarmCounters.sysAlarmCnt()++;

	m_alarmTimer.start();
	if (alarmID < 1) {
		m_alarmID = m_alarmCounters.alarmID();
		m_alarmCounters.alarmID()++;
	}
	else m_alarmID = alarmID;
}


alarmEntry::alarmEntry(alarmCounters& alCtrs) : m_alarmCounters(alCtrs)
{
	m_alarmReference = true;
	m_alarmFrom = "";
	m_token = "";
	m_param = "";

	m_criticalAlarm = false;
	m_systemAlarm = false;


	m_alarmTimer.start();
	m_alarmID = 0;
}

alarmEntry::~alarmEntry()
{
	if (!m_alarmReference) {
		if (m_systemAlarm) m_alarmCounters.sysAlarmCnt()--;
		else m_alarmCounters.equipAlarmCnt()--;

		if (m_criticalAlarm) m_alarmCounters.critAlarmCnt()--;
		else m_alarmCounters.warnAlarmCnt()--;
	}
}

bool alarmEntry::setEquipAlarm(void)
{
	if (m_alarmEquip == NULL) return true; // No equipment, so just return.

	bool ok = true;
	try {
		ok = m_alarmEquip->onAlarm(m_token, m_param, m_alarmID, m_criticalAlarm);
	} catch (...) { ok = false; }

	return ok;
}
bool alarmEntry::clearEquipAlarm(void)
{
	if (m_alarmEquip == NULL) return true; // No equipment, so just return.

	bool ok = true;
	try {
		ok = m_alarmEquip->clearAlarm(m_token);
	} catch (...) { ok = false; }

	return ok;
}


/*-----------------------------------------------*/

alarmControl::alarmControl(commandEventManager& mgr) : m_evtMgr(mgr), m_refAlarm(m_alarmCounters)
{
}

alarmControl::~alarmControl()
{
}

bool alarmControl::setAlarm(bool system_alarm, bool critical_alarm, const std::string& alarmFrom, const std::string& token, const std::string& param, curi::plugins::equipment *equip, int32_t alarmID)
{
	bool ok = true;

	std::string lookupStr = alarmFrom + std::string(":") + token;
	Str2AlarmEntry::iterator l_iter = m_Alarms.find(lookupStr);

	if (l_iter != m_Alarms.end()) ok = false; // Alarm already exists

	if (ok) m_Alarms[lookupStr] = new alarmEntry(m_alarmCounters, alarmFrom, token, param, equip, alarmID);

	if (ok) ok = ((l_iter = m_Alarms.find(lookupStr)) != m_Alarms.end());

	if (ok) {
		try {
		l_iter->second->systemAlarm(system_alarm);
		l_iter->second->criticalAlarm(critical_alarm);
		} catch (...) { m_Alarms.erase(l_iter); ok = false; }
	}
	
	m_evtMgr.markAlarm(lookupStr, true);

	return ok;
}

bool alarmControl::clearAlarm(const std::string& alarmFrom, const std::string& token)
{
	std::string lookupStr = alarmFrom + std::string(":") + token;
    return clearAlarm(lookupStr);
}

bool alarmControl::clearAlarm(const std::string& alarmReference)
{
	bool ok = true;

	Str2AlarmEntry::iterator l_iter = m_Alarms.find(alarmReference);

	if (l_iter == m_Alarms.end()) {
		ok = false; // Alarm not found
		bool b;
		try { m_evtMgr.evtMgrVars().set("STATUS", "Alarm/Warning not found", b); } catch (...) {} // Ignore new token throws.
	}

	if (ok) ok = m_evtMgr.markAlarm(alarmReference, false);

	return ok;
}

bool alarmControl::deleteAlarm(const std::string& alarmReference)
{
	bool ok = true, b = true;

	Str2AlarmEntry::iterator l_iter = m_Alarms.find(alarmReference);

	if (l_iter == m_Alarms.end()) {
		try { m_evtMgr.evtMgrVars().set("STATUS", "Alarm/Warning not found", b); } catch (...) {} // Ignore new token throws.
		ok = false;
	}

	try { delete l_iter->second; } catch (...) { 
		ok = false; 
		try { m_evtMgr.evtMgrVars().set("STATUS", "Alarm/Warning memory error in deleteAlarm", b); } catch (...) {} // Ignore new token throws.
	}
	m_Alarms.erase(l_iter);

	return ok;
}


alarmEntry& alarmControl::getAlarmEntry(const std::string& alarmFrom, std::string& token)
{
	std::string lookupStr = alarmFrom + std::string(":") + token;

	return getAlarmEntry(lookupStr);
}

alarmEntry& alarmControl::getAlarmEntry(const std::string& alarmReference)
{
	Str2AlarmEntry::iterator l_iter = m_Alarms.find(alarmReference);

	if (l_iter == m_Alarms.end()) {
		isg::platform_interface::eventContinueException e(false); // Will force the alarm to be ignored and continue processing.
		throw e;
	}

	return *(l_iter->second);
}


bool alarmControl::allowedToTest(void)
{
	// first and simplest test
	if (!haveCriticalAlarm()) return true;

	// Ok, we have a critical alarm, is it due to equipment...
	if (!haveEquipmentAlarm()) return false; // Due to the system, stop now.

	// It may be a system or equipment alarm now, so lets look a little further.

	Str2AlarmEntry::iterator l_iter;

	for (l_iter = m_Alarms.begin(); l_iter != m_Alarms.end(); l_iter++) {
		if (l_iter->second->criticalAlarm() && !l_iter->second->systemAlarm()) {
			try {
				if (l_iter->second->clearEquipAlarm()) this->m_evtMgr.markAlarm(l_iter->first, false);
			} catch (...) {}
		}
	}

	return false; // With a critical alarm, we always return to allow the command stack to be processed.
}


/*----------------------------------*/

bool commandEventManager::markAlarm(const std::string& alarmRef, bool alarmState)
{
	bool ok = true;
	stackElement *ivkRet = m_cs.getNextAvailable();
	if (NULL == ivkRet) return false;


	try {
		ivkRet->cmd(alarmRef);

		ivkRet->setEvent((alarmState ? ALARM_ON : ALARM_OFF));
		ivkRet->setResponse("");
		ivkRet->referenceBoolean(alarmState);
		ivkRet->setTimeStamp(m_alarmEvent.m_timer.getMarkTime());
		ivkRet->setRunTime(m_alarmEvent.m_timer.getRunTime());
	} catch (...) {
		ok = false;
	}

	m_cs.push(ivkRet);

	return ok;
}

