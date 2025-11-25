#include "cmos_curi_internal.h"


commandEventManager::commandEventManager(void)// : m_evtMgrVars(std::string("Global Variable List")
{
	m_cs.clear();
	m_equipment = false;
	m_timers.clear();
	m_events.clear();

	m_sublotHasMap = false;
	m_mapHasSublot = false;
	m_isMappingPart = false;
	m_isSubLotPart = false;
	m_testingAllowed = false;
	m_autoTestStarted = false;

	m_eqValSet = false;
	m_eqValue = "";
	m_eqLvalue = 0;
	m_evtMgrVars.accessIdentifier("Event Manager Variables");

//	m_timers["INTERFACE TIMER"] = &(m_interfaceEvent.m_timer);
	m_timers["EQUIPMENT TIMER"] = &(m_equipmentEvent.m_timer);
	m_timers["LOT TIMER"]       = &(m_lotEvent.m_timer);
	m_timers["SUBLOT TIMER"]    = &(m_subLotEvent.m_timer);
	m_timers["MAP TIMER"]       = &(m_mapEvent.m_timer);
	m_timers["DEVICE TIMER"]    = &(m_deviceEvent.m_timer);
	m_timers["COMMAND TIMER"]   = &(m_commandEvent.m_timer);
	m_timers["DATALOG TIMER"]   = &(m_datalogEvent.m_timer);

	m_siteControl = NULL;
//	postCreateInit();
}

commandEventManager::commandEventManager(curi::settings::variableAccess& vars) : m_evtMgrVars(vars, "Event Manager Variables")
{
	m_cs.clear();
	m_equipment = false;
	m_timers.clear();
	m_events.clear();

	m_sublotHasMap = false;
	m_mapHasSublot = false;
	m_isMappingPart = false;
	m_isSubLotPart = false;
	m_testingAllowed = false;
	m_autoTestStarted = false;

	m_eqValSet = false;
	m_eqValue = "";
	m_eqLvalue = 0;
//	m_evtMgrVars.accessIdentifier("Event Manager Variables");

//	m_timers["INTERFACE TIMER"] = &(m_interfaceEvent.m_timer);
	m_timers["EQUIPMENT TIMER"] = &(m_equipmentEvent.m_timer);
	m_timers["LOT TIMER"]       = &(m_lotEvent.m_timer);
	m_timers["SUBLOT TIMER"]    = &(m_subLotEvent.m_timer);
	m_timers["MAP TIMER"]       = &(m_mapEvent.m_timer);
	m_timers["DEVICE TIMER"]    = &(m_deviceEvent.m_timer);
	m_timers["COMMAND TIMER"]   = &(m_commandEvent.m_timer);
	m_timers["DATALOG TIMER"]   = &(m_datalogEvent.m_timer);
	m_siteControl = NULL;

//	postCreateInit();
}


void commandEventManager::postCreateInit(void)
{
	// We setup the vars that we want to be notified on when tie'ing.
	//bool newToken = false;
//	m_evtMgrVars.set("Lot ID", "", newToken);
//	m_evtMgrVars.set("Map ID", "", newToken);
//	m_evtMgrVars.set("Current Equipment", "", newToken);
}


commandEventManager::~commandEventManager(void)
{
	m_cs.clear();

	m_timers.clear();
	m_events.clear();
}

// Real simple counter to get by on first attempt.
void commandEventManager::deviceTested(int devID, int site, bool retest)
{
	if (retest) return; // Ignore retest counts for the moment.
	if (m_lotEvent.m_inEvent) m_lotEvent.m_counter++;
	if (m_subLotEvent.m_inEvent) m_subLotEvent.m_counter++;
	if (m_mapEvent.m_inEvent) m_mapEvent.m_counter++;
	if (m_deviceEvent.m_inEvent) m_deviceEvent.m_counter++;
	if (m_commandEvent.m_inEvent) m_commandEvent.m_counter++;
	if (m_equipmentEvent.m_inEvent) m_equipmentEvent.m_counter++;


}

#if 0
bool commandEventManager::setTokenValue(const std::string& token, const std::string& value)
{
	Str2SiteString::iterator iter = m_infoVariables.find(token);
	bool newToken = (iter == m_infoVariables.end());

	if (newToken) {
		m_infoVariables[token] = siteStrings(value);
	}
	else (*iter).second.set(value);

	return newToken;
}
#endif

void commandEventManager::testToEvent(InterfaceControlEvent evt, curi::plugins::equipment *eq, mutexCtrl &interfaceMutex)
{

	switch (evt) {
	case START_DEVICE: 
		if (!m_lotEvent.m_inEvent) runToEvent(START_LOT, eq, interfaceMutex);
		if (m_isMappingPart && !m_mapEvent.m_inEvent) runToEvent(START_MAP, eq, interfaceMutex);
		else if (m_isSubLotPart && !m_subLotEvent.m_inEvent) runToEvent(START_SUB_LOT, eq, interfaceMutex);
		break;
	case START_MAP: 
		if (!m_mapEvent.m_inEvent) {
			runToEvent(START_MAP, eq, interfaceMutex);
			m_isMappingPart = true;
		}
		break;
	case START_SUB_LOT: 
		if (!m_subLotEvent.m_inEvent) {
			runToEvent(START_SUB_LOT, eq, interfaceMutex);
			m_isSubLotPart = true;
		}
		break;
	default: runToEvent(evt, eq, interfaceMutex); // Let the rest be handled by normal events.
	}

}

// This function currently uses recursion to implement the sequencing
// this is to be replaced with a more general stack in the future.

void commandEventManager::runToEvent(InterfaceControlEvent evt, curi::plugins::equipment *eq, mutexCtrl &interfaceMutex)
{
	m_eqValSet = false;

	switch (evt) {
	case STARTUP_EQUIPMENT :
		if (m_equipmentEvent.m_inEvent == true) runToEvent(SHUTDOWN_EQUIPMENT, eq, interfaceMutex);
//		try { // This one we do not call as it is embedded too much currently, will call later
//			if (eq) eq->InitEquipment();
//		} catch (...) {}
		markCommandSequence(STARTUP_EQUIPMENT, m_evtMgrVars.tieStr("Current Equipment"), true, m_equipmentEvent);
		if (NULL != m_siteControl) {
			m_siteControl->resetDeviceSerialNumbers(1);
			m_siteControl->clearAllActiveTests();
		}

		m_isMappingPart = false;
		m_isSubLotPart = false;
		break;
	case SHUTDOWN_EQUIPMENT :
		if (m_equipmentEvent.m_inEvent == true) {
			if (m_lotEvent.m_inEvent == true) runToEvent(END_LOT, eq, interfaceMutex);
			try {
				LockIt ifLock(interfaceMutex);
				if (eq) eq->ShutdownEquipment();
			} catch (...) {}
			markCommandSequence(SHUTDOWN_EQUIPMENT, m_evtMgrVars.tieStr("Current Equipment"), false, m_equipmentEvent);
		}
		break;

	case START_LOT :
		if (m_equipmentEvent.m_inEvent == false) return; // Cannot start without equipment!
		if (m_lotEvent.m_inEvent == true) runToEvent(END_LOT, eq, interfaceMutex);
		try {
		    if (eq) {
                std::string value(""), eqLotID("");
				try {
					bool unknownToken;

					m_eqValue = m_evtMgrVars.get("Lot ID", unknownToken);
					eqLotID = m_eqValue;
				} catch (...) {}
				LockIt ifLock(interfaceMutex);
                m_lotEvent.m_evtRefsSet = eq->onLotStart(eqLotID, m_eqLvalue);
		        if (eq->ctrl().getS("Equipment Sets Lot ID", value)) {
                    if (_STRNICMP_("true", value.c_str()) == 0) {
						m_eqValue = eqLotID;
                    }
                }
            }
		} catch (...) {}
		if (m_lotEvent.m_evtRefsSet) { // long way around, need to streamline later
			m_lotEvent.m_eventID = m_eqValue;
			m_lotEvent.m_refVal = m_eqLvalue;
		}
	    markCommandSequence(START_LOT, m_evtMgrVars.tieStr("Lot ID"), true, m_lotEvent);
		m_mapEvent.m_timer.reStart();
		m_subLotEvent.m_timer.reStart();
		m_sublotHasMap = false; // Resync on lot start
		m_mapHasSublot = false;
		m_testingAllowed = true;

		break;
	case END_LOT :
		m_testingAllowed = false;
		m_autoTestStarted = false;
		if (m_lotEvent.m_inEvent == true) {
			if ((m_mapEvent.m_inEvent == true) || (m_subLotEvent.m_inEvent == true)) {
				if (m_mapHasSublot) {
					runToEvent(END_SUB_LOT, eq, interfaceMutex);
					runToEvent(END_MAP, eq, interfaceMutex);
				}
				else {
					runToEvent(END_MAP, eq, interfaceMutex);
					runToEvent(END_SUB_LOT, eq, interfaceMutex);
				}
			}
			try {
				if (eq) {
					LockIt ifLock(interfaceMutex);
					eq->onLotEnd(m_lotEvent.m_eventID, m_lotEvent.m_refVal);
				}
			} catch (...) {}
			markCommandSequence(END_LOT, m_evtMgrVars.tieStr("Lot ID"), false, m_lotEvent);
			if (NULL != m_siteControl) {
				m_siteControl->resetDeviceSerialNumbers(1);
				m_siteControl->clearAllActiveTests();
			}
		}
		break;

	case START_MAP :
		if (m_mapEvent.m_inEvent == true) runToEvent(END_MAP, eq, interfaceMutex);
		else if (m_lotEvent.m_inEvent == false) {
			runToEvent(START_LOT, eq, interfaceMutex);
			if (m_sublotHasMap) runToEvent(START_SUB_LOT, eq, interfaceMutex);
		}
		try {
		    if (eq) {
                std::string value(""), eqMapID("");
				try {
					bool unknownToken;

					m_eqValue = m_evtMgrVars.get("Map ID", unknownToken);
					eqMapID = m_eqValue;
				} catch (...) {}
				LockIt ifLock(interfaceMutex);
                m_mapEvent.m_evtRefsSet = eq->onMapStart(eqMapID, m_eqLvalue);
		        if (eq->ctrl().getS("Equipment Sets Map ID", value)) {
                    if (_STRNICMP_("true", value.c_str()) == 0) {
						m_eqValue = eqMapID;
                    }
                }
			}
		} catch (...) {}
		if (m_mapEvent.m_evtRefsSet) { // long way around, need to streamline later
			m_mapEvent.m_eventID = m_eqValue;
			m_mapEvent.m_refVal = m_eqLvalue;
		}
		markCommandSequence(START_MAP, m_evtMgrVars.tieStr("Map ID"), true, m_mapEvent);
		break;
	case END_MAP :
		if (m_mapEvent.m_inEvent == true) {
			if (m_mapHasSublot == true) runToEvent(END_SUB_LOT, eq, interfaceMutex);
			try {
				if (eq) {
					LockIt ifLock(interfaceMutex);
					eq->onMapEnd(m_mapEvent.m_eventID, m_mapEvent.m_refVal);
				}
			} catch (...) {}
			markCommandSequence(END_MAP, m_evtMgrVars.tieStr("Map ID"), false, m_mapEvent);
			if (NULL != m_siteControl) {
				m_siteControl->resetDeviceSerialNumbers(1);
				m_siteControl->clearAllActiveTests();
			}
		}
		break;

	case START_SUB_LOT :
		if (m_subLotEvent.m_inEvent == true) runToEvent(END_SUB_LOT, eq, interfaceMutex);
		else if (m_lotEvent.m_inEvent == false) {
			runToEvent(START_LOT, eq, interfaceMutex);
			if (m_mapHasSublot) runToEvent(START_MAP, eq, interfaceMutex);
		}
		try {
		    if (eq) {
                std::string value(""), eqSubLotID("");
				try {
					bool unknownToken;

					m_eqValue = m_evtMgrVars.get("SubLot ID", unknownToken);
					eqSubLotID = m_eqValue;
				} catch (...) {}
				LockIt ifLock(interfaceMutex);
                m_subLotEvent.m_evtRefsSet = eq->onSubLotStart(eqSubLotID, m_eqLvalue);
		        if (eq->ctrl().getS("Equipment Sets SubLot ID", value)) {
                    if (_STRNICMP_("true", value.c_str()) == 0) {
						m_eqValue = eqSubLotID;
                    }
                }
			}
		} catch (...) {}
		if (m_subLotEvent.m_evtRefsSet) { // long way around, need to streamline later
			m_subLotEvent.m_eventID = m_eqValue;
			m_subLotEvent.m_refVal = m_eqLvalue;
		}
		markCommandSequence(START_SUB_LOT, m_evtMgrVars.tieStr("SubLot ID"), true, m_subLotEvent);
		break;
	case END_SUB_LOT :
		if (m_subLotEvent.m_inEvent == true) {
			if (m_sublotHasMap == true) runToEvent(END_MAP, eq, interfaceMutex);
			try {
				if (eq) {
					LockIt ifLock(interfaceMutex);
					eq->onSubLotEnd(m_subLotEvent.m_eventID, m_subLotEvent.m_refVal);
				}
			} catch (...) {}
			markCommandSequence(END_SUB_LOT, m_evtMgrVars.tieStr("SubLot ID"), false, m_subLotEvent);
		}
		break;
    default:
        break;

	}
}

void  commandEventManager::markCommandSequence(InterfaceControlEvent evt, const std::string&  command, bool restart, command_element &elm, int tokenID)
{

	if (elm.m_inEvent == restart) return; // Already in stated condition.

	invokeReturn& ivkRet = m_cs.push_back(invokeReturn(command));

	ivkRet.setEvent(evt);

	if (restart) {
		elm.m_timer.reStart();
		ivkRet.setTimeStamp(elm.m_timer.getStartTime());
		elm.m_counter = 0;
	}
	else {
		elm.m_timer.mark();
		ivkRet.setTimeStamp(elm.m_timer.getMarkTime());
	}


	if (!elm.m_evtRefsSet) {
    	elm.m_eventID = "";
		bool unknownToken = false;
		elm.m_eventID = m_evtMgrVars.get(command, unknownToken);
#if 0
		Str2SiteString::iterator fCmd = m_infoVariables.find(command);
    	try {
	    	if (fCmd != m_infoVariables.end()) {
		    	elm.m_eventID = std::string(fCmd->second.get());
		    }
	    } catch (...) {}
#endif
	}

	ivkRet.setResponse(elm.m_eventID);

	ivkRet.referenceCounter(elm.m_counter);

	ivkRet.referenceNumber(elm.m_refVal);

	ivkRet.setRunTime(elm.m_timer.getRunTime());

	if (!restart) elm.m_evtRefsSet = false; // Turn off for next time.
	elm.m_inEvent = restart;
}

const commandSequence & commandEventManager::notSupported(std::string refID)
{

	invokeReturn& ivkRet = m_cs.push_back(invokeReturn(refID));

	ivkRet.setEvent(NOT_SUPPORTED);
	ivkRet.setResponse("FALSE");

	m_notSupportedEvent.m_counter++;
	ivkRet.referenceCounter(m_notSupportedEvent.m_counter);
	ivkRet.referenceNumber(0);

	m_notSupportedEvent.m_timer.mark();
	ivkRet.setTimeStamp(m_notSupportedEvent.m_timer.getMarkTime());
	ivkRet.setRunTime(m_notSupportedEvent.m_timer.getRunTime());


	return m_cs.getCommandSequence();
}


const commandSequence &  commandEventManager::startupEquipment(curi::plugins::equipment *eq, mutexCtrl &interfaceMutex)
{

	runToEvent(SHUTDOWN_EQUIPMENT, eq, interfaceMutex);
	runToEvent(STARTUP_EQUIPMENT, eq, interfaceMutex);

	return m_cs.getCommandSequence();
}


const commandSequence &  commandEventManager::shutdownEquipment(curi::plugins::equipment *eq, mutexCtrl &interfaceMutex)
{
//	m_cs.clear();


	runToEvent(SHUTDOWN_EQUIPMENT, eq, interfaceMutex);

	return m_cs.getCommandSequence();
}

const commandSequence &  commandEventManager::endLot(curi::plugins::equipment *eq, mutexCtrl &interfaceMutex)
{
//	m_cs.clear();

	runToEvent(END_LOT, eq, interfaceMutex);

	return m_cs.getCommandSequence();
}

const commandSequence &commandEventManager::datalogUpdate(const std::string& token, const std::string& value)
{
	m_datalogEvent.m_eventID = value;
	
	markCommandSequence(DATALOG_UPDATE, token, (m_datalogEvent.m_inEvent ? false : true), m_datalogEvent);
//	markCommandSequence(DATALOG_UPDATE, token, true, m_datalogEvent);

	return m_cs.getCommandSequence();
}

bool commandEventManager::popFromCommandStack(void)
{
	if (m_cs.getCommandSequence().size() == 0) return false;
	m_cs.pop_front();
	return true;
}
