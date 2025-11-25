#include "cmos_curi_internal.h"


commandEventManager::commandEventManager(void) : m_crit(true)
{
    m_equipment = false;

    m_sublotHasMap = false;
    m_mapHasSublot = false;
    m_mapIsSublot = false;
    m_isMappingPart = false;
    m_isSubLotPart = false;
    m_testingAllowed = false;
    m_autoTestStartCalled = false;
    m_autoTestStarted = false;

    m_singleShotTest = false;

    m_evtMgrVars.accessIdentifier("Event Manager Variables");


    m_siteControl = NULL;

	m_crit.release();
}

commandEventManager::commandEventManager(curi::settings::variableAccess& vars) : m_crit(true), m_evtMgrVars(vars, "Event Manager Variables")
{
    m_equipment = false;

    m_sublotHasMap = false;
    m_mapHasSublot = false;
    m_mapIsSublot = false;
    m_isMappingPart = false;
    m_isSubLotPart = false;
    m_testingAllowed = false;
    m_autoTestStartCalled = false;
    m_autoTestStarted = false;
    m_singleShotTest = false;

    m_siteControl = NULL;
	m_crit.release();
}


void commandEventManager::postCreateInit(void)
{
}


commandEventManager::~commandEventManager(void)
{
}

void commandEventManager::deviceTested(int devID, int site, bool retest)
{
	curi::utilities::MutexEntryLock l(m_crit);
    if (retest) return; // Ignore retest counts for the moment.
    if (m_lotEvent.m_inEvent) m_lotEvent.m_counter++;
    if (m_subLotEvent.m_inEvent) m_subLotEvent.m_counter++;
    if (m_mapEvent.m_inEvent) m_mapEvent.m_counter++;
    if (m_deviceEvent.m_inEvent) m_deviceEvent.m_counter++;
    if (m_commandEvent.m_inEvent) m_commandEvent.m_counter++;
    if (m_equipmentEvent.m_inEvent) m_equipmentEvent.m_counter++;


}

void commandEventManager::testToEvent(InterfaceControlEvent evt, curi::plugins::equipment *eq, curi::utilities::CmutexCtrl &interfaceMutex)
{
	curi::utilities::MutexEntryLock l(m_crit);

    switch (evt) {
    case START_DEVICE: 
        if (!m_lotEvent.m_inEvent) runToEvent(START_LOT, eq, interfaceMutex, false);
        if (m_isMappingPart && !m_mapEvent.m_inEvent) runToEvent(START_MAP, eq, interfaceMutex, false);
        else if (m_isSubLotPart && !m_subLotEvent.m_inEvent) runToEvent(START_SUB_LOT, eq, interfaceMutex, false);
        break;
    case START_MAP: 
        if (!m_mapEvent.m_inEvent) {
            runToEvent(START_MAP, eq, interfaceMutex, false);
            m_isMappingPart = true;
        }
        break;
    case START_SUB_LOT: 
        if (!m_subLotEvent.m_inEvent) {
            runToEvent(START_SUB_LOT, eq, interfaceMutex, false);
            m_isSubLotPart = true;
        }
        break;
    default: runToEvent(evt, eq, interfaceMutex, false); // Let the rest be handled by normal events.
    }

}

// This function currently uses recursion to implement the sequencing
// this is to be replaced with a more general stack in the future.

bool commandEventManager::runToEvent(InterfaceControlEvent evt, curi::plugins::equipment *eq, curi::utilities::CmutexCtrl &interfaceMutex, bool isContinue)
{
	curi::utilities::MutexEntryLock l(m_crit);

    bool ok = true;
    bool l_unknownToken = true;
    bool l_bValue = false;
    std::string l_sValue("");
    CURI_LONG l_lValue = 0;

    switch (evt) {
    case STARTUP_EQUIPMENT :
        if (m_equipmentEvent.m_inEvent == true) runToEvent(SHUTDOWN_EQUIPMENT, eq, interfaceMutex, isContinue);
        if (NULL != m_siteControl) {
            m_siteControl->resetDeviceSerialNumbers(1);
            m_siteControl->clearAllActiveTests();
        }

        m_isMappingPart = false;
        m_isSubLotPart = false;
        m_mapIsSublot = false;
        try {
            if (eq) eq->ctrl().getB("Map is SubLot", m_mapIsSublot);
        } catch (...) {}

        { // scoping for local variables.
            bool newToken = false;
            m_evtMgrVars.set("runStatus", "ready", newToken);
			bool ut = false;
			std::string curEquip("Current Equipment");
			curEquip = m_evtMgrVars.get("Current Equipment", ut);
			ok &= markCommandSequence(STARTUP_EQUIPMENT, curEquip, true, m_equipmentEvent, isContinue);
		}
        break;
    case SHUTDOWN_EQUIPMENT :
        if (m_equipmentEvent.m_inEvent == true) {
            if (m_lotEvent.m_inEvent == true) runToEvent(END_LOT, eq, interfaceMutex, isContinue);
            try {
                LockIt ifLock(interfaceMutex);
                if (eq) eq->ShutdownEquipment();
            }
            catch (...) {}
			{ // scoping for local variables.
				bool ut = false;
				std::string curEquip("Current Equipment");
				curEquip = m_evtMgrVars.get("Current Equipment", ut);
				ok &= markCommandSequence(SHUTDOWN_EQUIPMENT, curEquip, false, m_equipmentEvent, isContinue);
                bool newToken = false;
                m_evtMgrVars.set("runStatus", "init", newToken);
            }
            m_autoTestStartCalled = false;
            m_mapIsSublot = false;
        }
        break;

    case START_LOT :
        if (m_equipmentEvent.m_inEvent == false) return false; // Cannot start without equipment!
        if (!isContinue) {
            if (m_lotEvent.m_inEvent == true) runToEvent(END_LOT, eq, interfaceMutex, isContinue);
            try {
                if (eq) {
                    try {
                        l_sValue = m_evtMgrVars.get("Lot ID", l_unknownToken);
                        if (l_unknownToken) l_sValue = "";
                    }
                    catch (...) {}
                    LockIt ifLock(interfaceMutex);
                    std::string l_eqVal("");
                    m_lotEvent.m_evtRefsSet = eq->onLotStart(l_eqVal, l_lValue);
                    eq->ctrl().getB("Equipment Sets Lot ID", l_bValue);
                    if (l_bValue) {
			l_sValue = l_eqVal;
			eq->ctrl().setS("equipLotID", l_eqVal); // this token also set in the equipment driver
		    }
                }
            }
            catch (...) {
            }
            m_lotEvent.m_eventID = l_sValue;
            m_lotEvent.m_refVal = l_lValue;
            ok &= markCommandSequence(START_LOT, m_evtMgrVars.tieStr("Lot ID"), true, m_lotEvent, isContinue);
            m_mapEvent.m_timer.reStart();
            m_subLotEvent.m_timer.reStart();
        }
        m_testingAllowed = true;
        {
            bool newToken = false;
            m_evtMgrVars.set("runStatus", "autoTest", newToken);
        }

        break;
    case END_LOT :
        if (m_lotEvent.m_inEvent == true) {
			bool ut = false;
			std::string curEquip("Current Equipment");
			curEquip = m_evtMgrVars.get("Current Equipment", ut);
			std::string stopOnEndLot = m_evtMgrVars.get(curEquip + ":Stop On End Lot", ut);
			bool stopEndLot = !(stopOnEndLot.compare("false") == 0); // need this to be inverted so default is true.
			if (stopEndLot) {
				m_autoTestStartCalled = false;
				m_autoTestStarted = false;
			}
            m_testingAllowed = false;
            m_mapIsSublot = false;
            if ((m_mapEvent.m_inEvent == true) || (m_subLotEvent.m_inEvent == true)) {
                if (m_mapHasSublot) {
                    runToEvent(END_SUB_LOT, eq, interfaceMutex, isContinue);
                    runToEvent(END_MAP, eq, interfaceMutex, isContinue);
                }
                else {
                    runToEvent(END_MAP, eq, interfaceMutex, isContinue);
                    runToEvent(END_SUB_LOT, eq, interfaceMutex, isContinue);
                }
            }
            try {
                if (eq) {
                    LockIt ifLock(interfaceMutex);
                    eq->onLotEnd(m_lotEvent.m_eventID, m_lotEvent.m_refVal);
                }
            }
            catch (...) {
            }
            ok &= markCommandSequence(END_LOT, m_evtMgrVars.tieStr("Lot ID"), false, m_lotEvent, isContinue);
            if (NULL != m_siteControl) {
                m_siteControl->resetDeviceSerialNumbers(1);
                m_siteControl->clearAllActiveTests();
            }
            {
                bool newToken = false;
                m_evtMgrVars.set("runStatus", "idle", newToken);
            }
        }
        break;

    case START_MAP :
        if ((m_mapEvent.m_inEvent == true) && !isContinue) runToEvent(END_MAP, eq, interfaceMutex, isContinue);
        else if (m_lotEvent.m_inEvent == false) {
            runToEvent(START_LOT, eq, interfaceMutex, isContinue);
            if (m_sublotHasMap) runToEvent(START_SUB_LOT, eq, interfaceMutex, isContinue);
        }
        if (m_mapIsSublot) runToEvent(START_SUB_LOT, eq, interfaceMutex, isContinue);
        if (!isContinue) {
            try {
                if (eq) {
                    try {
                        l_sValue = m_evtMgrVars.get("Map ID", l_unknownToken);
                        if (l_unknownToken) l_sValue = "";
                    }
                    catch (...) {
                    }
                    LockIt ifLock(interfaceMutex);
                    std::string l_eqVal("");
                    m_mapEvent.m_evtRefsSet = eq->onMapStart(l_eqVal, l_lValue);
                    eq->ctrl().getB("Equipment Sets Map ID", l_bValue);
                    if (l_bValue) l_sValue = l_eqVal;
                }
            }
            catch (...) {
            }
            m_mapEvent.m_eventID = l_sValue;
            m_mapEvent.m_refVal = l_lValue;
            ok &= markCommandSequence(START_MAP, m_evtMgrVars.tieStr("Map ID"), true, m_mapEvent, isContinue);
        }
        {
            bool newToken = false;
            m_evtMgrVars.set("runStatus", "autoTest", newToken);
        }
        break;
    case END_MAP :
        if (m_mapEvent.m_inEvent == true) {
            if (m_mapHasSublot == true) runToEvent(END_SUB_LOT, eq, interfaceMutex, isContinue);
            try {
                if (eq) {
                    LockIt ifLock(interfaceMutex);
                    eq->onMapEnd(m_mapEvent.m_eventID, m_mapEvent.m_refVal);
                }
            }
            catch (...) {
            }
            ok &= markCommandSequence(END_MAP, m_evtMgrVars.tieStr("Map ID"), false, m_mapEvent, isContinue);
            if (NULL != m_siteControl) {
                m_siteControl->resetDeviceSerialNumbers(1);
                m_siteControl->clearAllActiveTests();
            }
            if (m_mapIsSublot) runToEvent(END_SUB_LOT, eq, interfaceMutex, isContinue);
            {
                bool newToken = false;
                m_evtMgrVars.set("runStatus", "autoTest index map", newToken);
            }
        }
        break;

    case START_SUB_LOT :
        if ((m_subLotEvent.m_inEvent == true) && !isContinue) runToEvent(END_SUB_LOT, eq, interfaceMutex, isContinue);
        else if (m_lotEvent.m_inEvent == false) {
            runToEvent(START_LOT, eq, interfaceMutex, isContinue);
            if (m_mapHasSublot) runToEvent(START_MAP, eq, interfaceMutex, isContinue);
        }
        if (!isContinue) {
            try {
                if (eq) {
                    std::string value(""), eqSubLotID("");
                    try {
                        l_sValue = m_evtMgrVars.get("SubLot ID", l_unknownToken);
                        if (l_unknownToken) l_sValue = "";
                    }
                    catch (...) {
                    }
                    LockIt ifLock(interfaceMutex);
                    std::string l_eqVal("");
                    m_subLotEvent.m_evtRefsSet = eq->onSubLotStart(l_eqVal, l_lValue);
                    eq->ctrl().getB("Equipment Sets SubLot ID", l_bValue);
                    if (l_bValue) l_sValue = l_eqVal;
                }
            }
            catch (...) {
            }
            m_subLotEvent.m_eventID = l_sValue;
            m_subLotEvent.m_refVal = l_lValue;
            ok &= markCommandSequence(START_SUB_LOT, m_evtMgrVars.tieStr("SubLot ID"), true, m_subLotEvent, isContinue);
        }
        {
            bool newToken = false;
            m_evtMgrVars.set("runStatus", "autoTest", newToken);
        }
        break;
    case END_SUB_LOT :
        if (m_subLotEvent.m_inEvent == true) {
            if (m_sublotHasMap == true) runToEvent(END_MAP, eq, interfaceMutex, isContinue);
            try {
                if (eq) {
                    LockIt ifLock(interfaceMutex);
                    eq->onSubLotEnd(m_subLotEvent.m_eventID, m_subLotEvent.m_refVal);
                }
            }
            catch (...) {
            }
            ok &= markCommandSequence(END_SUB_LOT, m_evtMgrVars.tieStr("SubLot ID"), false, m_subLotEvent, isContinue);
            {
                bool newToken = false;
                m_evtMgrVars.set("runStatus", "autoTest index sublot", newToken);
            }
        }
		break;
    case MANUAL_START_DEVICE:
        m_singleShotTest = true;
        break;
    default:
        break;

    }
	return ok;
}

bool  commandEventManager::markCommandSequence(InterfaceControlEvent evt, const std::string&  command, bool restart, command_element &elm, bool isContinue, int tokenID, bool processBeforeStartTest)
{
    if ((elm.m_inEvent == restart) || isContinue) return true; // Already in stated condition.

    stackElement *ivkRet = m_cs.getNextAvailable(processBeforeStartTest);

    if (NULL == ivkRet) return false;

    ivkRet->cmd(command);

    ivkRet->setEvent(evt);

    if (restart) {
        elm.m_timer.reStart();
        ivkRet->setTimeStamp(elm.m_timer.getStartTime());
        elm.m_counter = 0;
    }
    else {
        elm.m_timer.mark();
        ivkRet->setTimeStamp(elm.m_timer.getMarkTime());
    }


    if (!elm.m_evtRefsSet) {
        elm.m_eventID = "";
        bool unknownToken = false;
        elm.m_eventID = m_evtMgrVars.get(command, unknownToken);
    }

    ivkRet->setResponse(elm.m_eventID);

    ivkRet->referenceCounter(elm.m_counter);

    ivkRet->referenceNumber(elm.m_refVal);

    ivkRet->setRunTime(elm.m_timer.getRunTime());

    if (!restart) elm.m_evtRefsSet = false; // Turn off for next time.
    elm.m_inEvent = restart;

    m_cs.push(ivkRet);
	return true;
}

bool commandEventManager::notSupported(const std::string& refID)
{
    stackElement *ivkRet = m_cs.getNextAvailable();

    if (NULL == ivkRet) return false;

    ivkRet->cmd(refID);

    ivkRet->setEvent(NOT_SUPPORTED); // Why was this commented out?

    ivkRet->setResponse("FALSE");

    m_notSupportedEvent.m_counter++;
    ivkRet->referenceCounter(m_notSupportedEvent.m_counter);
    ivkRet->referenceNumber(0);

    m_notSupportedEvent.m_timer.mark();
    ivkRet->setTimeStamp(m_notSupportedEvent.m_timer.getMarkTime());
    ivkRet->setRunTime(m_notSupportedEvent.m_timer.getRunTime());

    m_cs.push(ivkRet);

    return true;
}


bool commandEventManager::startupEquipment(curi::plugins::equipment *eq, curi::utilities::CmutexCtrl &interfaceMutex)
{

    bool ok = runToEvent(SHUTDOWN_EQUIPMENT, eq, interfaceMutex, false);
    ok &= runToEvent(STARTUP_EQUIPMENT, eq, interfaceMutex, false);

    return ok;
}


bool commandEventManager::shutdownEquipment(curi::plugins::equipment *eq, curi::utilities::CmutexCtrl &interfaceMutex)
{
	return runToEvent(SHUTDOWN_EQUIPMENT, eq, interfaceMutex, false);
}

bool commandEventManager::endLot(curi::plugins::equipment *eq, curi::utilities::CmutexCtrl &interfaceMutex)
{
    return runToEvent(END_LOT, eq, interfaceMutex, false);
}

bool commandEventManager::currentStateChange(const std::string& changeStr, const std::string& param, bool changed, int32_t stateMajorKey, int32_t stateMinorKey)
{

    stackElement *ivkRet = m_cs.getNextAvailable();
    if (NULL == ivkRet) return false;

    try {


        ivkRet->cmd(changeStr);

        ivkRet->setEvent(CURRENT_STATE);
        ivkRet->setResponse(param);
        ivkRet->referenceBoolean(changed);
        ivkRet->referenceNumber(stateMajorKey);
        ivkRet->referenceCounter(stateMinorKey);
        m_changeStateEvent.m_timer.mark();
        ivkRet->setTimeStamp(m_changeStateEvent.m_timer.getMarkTime());
        ivkRet->setRunTime(m_changeStateEvent.m_timer.getRunTime());
    }
    catch (...) {
    }

    bool newToken = false;
	{
		curi::utilities::MutexEntryLock l(m_crit);
    	if (changed && _STRNICMP_("suspended", changeStr.c_str()) == 0) m_evtMgrVars.set("runStatus", "suspened", newToken);
    	else if (changed && _STRNICMP_("resumed", changeStr.c_str()) == 0) m_evtMgrVars.set("runStatus", "autoTest", newToken);
	}

    m_cs.push(ivkRet);

    return true; // m_cs.getCommandSequence();
}

bool commandEventManager::datalogUpdate(const std::string& token, const std::string& value)
{
	curi::utilities::MutexEntryLock l(m_crit);
    m_datalogEvent.m_eventID = value;

    return markCommandSequence(DATALOG_UPDATE, token, (m_datalogEvent.m_inEvent ? false : true), m_datalogEvent, false);
}

bool commandEventManager::popFromCommandStack(void)
{
    return true;
}
bool commandEventManager::hookCommand(const std::string& command, const std::string& param1, uint32_t param2, bool param3)
{
    stackElement *ivkRet = m_cs.getNextAvailable();
    if (NULL == ivkRet) return false;


    try {
        ivkRet->cmd(command);

        ivkRet->setEvent(COMMAND_INVOKED);
        ivkRet->setResponse(param1);
        ivkRet->referenceNumber(param2);
        ivkRet->referenceBoolean(param3);
        m_hookCommandEvent.m_timer.mark();
        ivkRet->setTimeStamp(m_hookCommandEvent.m_timer.getMarkTime());
        ivkRet->setRunTime(m_hookCommandEvent.m_timer.getRunTime());
    }
    catch (...) {
    }

    m_cs.push(ivkRet);

    return true;
}

bool commandEventManager::userErrorChange(const std::string& errMsg, int32_t code, const std::string& codeStr, const std::vector<std::string>& options, bool triggerAlarm)
{
    stackElement *ivkRet = m_cs.getNextAvailable();
    if (NULL == ivkRet) return false;


    try {
        ivkRet->cmd(errMsg);

        ivkRet->setEvent(USER_ERROR);
        ivkRet->setResponse(codeStr);
        ivkRet->referenceNumber(code);
        ivkRet->referenceBoolean(false);
        m_userErrorEvent.m_timer.mark();
        ivkRet->setTimeStamp(m_userErrorEvent.m_timer.getMarkTime());
        ivkRet->setRunTime(m_userErrorEvent.m_timer.getRunTime());
        if (options.size() > 0) {
            std::vector<std::string>& l_opts = ivkRet->referenceStrVec();
            l_opts.resize(options.size());
            for (size_t idx = 0; idx < options.size(); idx++) l_opts[idx] = options[idx];
        }

    }
    catch (...) {
    }

    m_cs.push(ivkRet);

    return true;
}

bool commandEventManager::userErrorResponseChange(const std::vector<CURI_LONG>& vLong, const std::vector<std::string>& vString)
{
    stackElement *ivkRet = m_cs.getNextAvailable();
    if (NULL == ivkRet) return false;


    try {
        ivkRet->setEvent(USER_ERROR);
        ivkRet->referenceBoolean(true);
        m_userErrorEvent.m_timer.mark();
        ivkRet->setTimeStamp(m_userErrorEvent.m_timer.getMarkTime());
        ivkRet->setRunTime(m_userErrorEvent.m_timer.getRunTime());
        if (vLong.size() > 0) {
            std::vector<CURI_LONG>& l_opts = ivkRet->referenceLongVec();
            l_opts.resize(vLong.size());
            for (size_t idx = 0; idx < vLong.size(); idx++) l_opts[idx] = vLong[idx];
        }
        if (vString.size() > 0) {
            std::vector<std::string>& l_opts = ivkRet->referenceStrVec();
            l_opts.resize(vString.size());
            for (size_t idx = 0; idx < vString.size(); idx++) l_opts[idx] = vString[idx];
        }
    }
    catch (...) {
    }

    m_cs.push(ivkRet);

    return true;
}

bool commandEventManager::continueLot(const std::string& data, curi::plugins::equipment *eq, curi::utilities::CmutexCtrl &interfaceMutex)
{
    if (inLot()) return false;
    if (data.length() > 0) updateLotID(data);
    return runToEvent(START_LOT, eq, interfaceMutex, true);
}

bool commandEventManager::continueSubLot(const std::string& data, curi::plugins::equipment *eq, curi::utilities::CmutexCtrl &interfaceMutex)
{
    if (inSubLot()) return false;
    if (data.length() > 0) updateSubLotID(data);
    return runToEvent(START_SUB_LOT, eq, interfaceMutex, true);
}

bool commandEventManager::continueMap(const std::string& data, curi::plugins::equipment *eq, curi::utilities::CmutexCtrl &interfaceMutex)
{
    if (inMap()) return false;
    if (data.length() > 0) {
        size_t l_pos = 0;
        if ((l_pos = data.find_first_not_of("1234567890")) != std::string::npos) {
            if ((';' == data[l_pos]) || (':' == data[l_pos]) || ('|' == data[l_pos])) {
                int32_t l_mn = 0;
                if (1 == sscanf(data.substr(0, l_pos).c_str(), "%d", &l_mn)) { updateMapNumber(l_mn); l_pos++; }
                else l_pos = 0;
            }
            else l_pos = 0;
        }
        if (data.substr(l_pos).length() > 0) updateMapID(data.substr(l_pos));
    }

    return runToEvent(START_MAP, eq, interfaceMutex, true);
}
