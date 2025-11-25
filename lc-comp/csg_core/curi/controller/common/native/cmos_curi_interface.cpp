#include "cmos_curi_internal.h"

#include "cmos_curi_interface.h"

#include "curi_utils_thread.h"

// Hooks are loaded on the tester side of the equation.
#include "curi_userHooks.h"

#ifndef USE_STACK_THREADING
#define USE_STACK_THREADING 1
#endif

#ifndef __FUNCTION__
#define __FUNCTION__ "Unknown"
#endif

// bool g_releaseValidation = false;
// #define SHOW_EXTRA_INFO
/////////////// Start hack ////////////////////////////////////
// Hack for the moment, will improve later by moving into settings_library
CURI_LIB_PTR g_hookLib = NULL;
isg::platform_interface::CUserHooks *g_userHooks = NULL;

isg::platform_interface::CUserHooks *getUserHooks(void) { return g_userHooks;}

class CstackProcessor : public curi::utilities::CThreadCallback {
private:

	curi::utilities::CThread m_stackThread;
	isg::platform_interface::events& m_events;
	isg::platform_interface::events *m_exitEvents;
	isgInterfaceEntryKey *l_key;
	bool m_processing;
	bool m_hardStop;
	bool m_altCheckDone;
	curi::utilities::CsemaphoreCtrl m_exitFunctionInUse;

	// CstackProcessor() {}
	// CstackProcessor() : m_events(isg::platform_interface::events())  {}

	void commonInit(void) {
		m_processing = false;
		m_hardStop = false;
		m_altCheckDone = false;
		m_exitEvents = NULL;
		m_stackThread.setCallback(this);
		m_stackThread.setUserData(0);
		if (USE_STACK_THREADING) {
			m_stackThread.start();
		}
	}

public:
	CstackProcessor(isg::platform_interface::events& ref, isgInterfaceEntryKey *key) : m_events(ref), m_exitFunctionInUse(false) {
		l_key = key;
		commonInit();
	}
	virtual ~CstackProcessor() {
		if (USE_STACK_THREADING) {
			m_hardStop = true;
			m_stackThread.stop();
		}
	}


	void checkForAltEvents(void) {
		//         if (!g_releaseValidation || m_altCheckDone) return;
		if (m_altCheckDone) return;
		if (NULL != l_key) { // sanity check
			if (l_key->getSupportedEventAPIinfo() & EVENTS_ON_EXIT_EVENTS) {
				if (!m_events.getAltEvents(m_exitEvents)) m_exitEvents = NULL;
			}
		}
		m_altCheckDone = true;
	}




	bool run(CURI_LONG userID, void *pUserData);
	bool processNextCommand(commandEventManager& evtMgr, commandEventManager::commandStack& cmdStack, commandEventManager::stackElement *stackElem, const CURI_LONG& eventAPIinfo, const CURI_LONG& userHookEventAPIinfo);

	bool stop(void) {
		if (USE_STACK_THREADING) {
			m_hardStop = true;
			return m_stackThread.stop();
		}
		return true;
	}
	bool stopped(CURI_LONG userID, void *pUserData) { m_processing = false; return true;}

	void startIfNeeded(void) {
		if (!m_altCheckDone) checkForAltEvents();
		if (USE_STACK_THREADING) {
			if (!m_hardStop) m_stackThread.start(); // Start can check the run status, so just call and use it's semaphore.
		}
	}

	void exitFunctionProcessor(void) {
		if (! USE_STACK_THREADING && (NULL != l_key)) { // process the stack in the same thread at the end of the function call.
			if (m_exitFunctionInUse.lockStatus()) return;
			if (!m_exitFunctionInUse.access(1)) return;
			commandEventManager& l_evtMgr = l_key->getEvtMgr();
			commandEventManager::commandStack& l_cmdStack = l_evtMgr.getCommandStack();

			commandEventManager::stackElement *l_nextCommand = NULL;
			bool l_haveCommand = true;

			const CURI_LONG& evtRef = l_key->getSupportedEventAPIinfo();
			const CURI_LONG& uhEvtRef = l_key->getSupportedUserHookEventAPIinfo();

			while (l_cmdStack.size() && l_haveCommand) {
				if (l_cmdStack.size()) l_haveCommand = l_cmdStack.peek(l_nextCommand, 100); // Timeout stack every 100ms to keep thread active.
                else l_haveCommand = false; // for single threading environments
				if (l_haveCommand && (NULL != l_nextCommand)) {
					processNextCommand(l_evtMgr, l_cmdStack, l_nextCommand, evtRef, uhEvtRef);
					l_cmdStack.pop();
				}
				l_nextCommand = NULL;
			};
		}
		if (m_exitFunctionInUse.lockStatus()) m_exitFunctionInUse.release();
	}
};

bool CstackProcessor::run(CURI_LONG userID, void *pUserData)
{

	// static char thisFunc[] = "bool isg_interface::run(void)";

	m_processing = true;

	commandEventManager& l_evtMgr = l_key->getEvtMgr();
	commandEventManager::commandStack& l_cmdStack = l_evtMgr.getCommandStack();

	commandEventManager::stackElement *l_nextCommand = NULL;
	bool l_haveCommand = false;

	// Only get the references once.
	const CURI_LONG& evtRef = l_key->getSupportedEventAPIinfo();
	const CURI_LONG& uhEvtRef = l_key->getSupportedUserHookEventAPIinfo();
	do {
		l_haveCommand = l_cmdStack.peek(l_nextCommand, 100); // Timeout stack every 100ms to keep thread active.
		if (l_haveCommand && (NULL != l_nextCommand)) {
			processNextCommand(l_evtMgr, l_cmdStack, l_nextCommand, evtRef, uhEvtRef);

			l_cmdStack.pop();
		}
		l_nextCommand = NULL;
		l_haveCommand = false;
	} while (!stopRequested());

	binInfoArray bi;
	l_key->setEndTest(bi, true);

	return true;
}

bool CstackProcessor::processNextCommand(commandEventManager& evtMgr, commandEventManager::commandStack& cmdStack, commandEventManager::stackElement *stackElem, const CURI_LONG& eventAPIinfo, const CURI_LONG& userHookEventAPIinfo)
{
	if (NULL == stackElem) return false;


	CURI_LONG mapNo = 0;
	std::string evtStr;

	try {
		switch (stackElem->evt()) {
case START_DEVICE :
	{
		CURI_LONG l_devNum = stackElem->referenceCounter();
		bool l_devRetest = stackElem->referenceBoolean();
		std::vector<CURI_LONG>& lEquip = stackElem->referenceLongVec();
		mapInfo l_eMap(lEquip[0], 0, 0, 0);
		if (lEquip.size() == 4) {
			l_eMap.x = lEquip[1];
			l_eMap.y = lEquip[2];
			l_eMap.z = lEquip[3];
		}
		try {

			if ( eventAPIinfo & EVENTS_DEVICE_CTRL )
				m_events.deviceStart(stackElem->site(), l_devNum, (lEquip.size() == 4), l_eMap, l_devRetest, stackElem->timeStamp(), stackElem->runTime());
		} catch (...) {
		}
		try {
			if (g_userHooks != NULL) {
				if ( userHookEventAPIinfo & EVENTS_DEVICE_CTRL )
					g_userHooks->deviceStart(stackElem->site(), l_devNum, (lEquip.size() == 4), l_eMap, l_devRetest, stackElem->timeStamp(), stackElem->runTime());
			}
		} catch (...) {
		}
		try {
			if (m_exitEvents != NULL) {
				if ( eventAPIinfo & EVENTS_DEVICE_CTRL )
					m_exitEvents->deviceStart(stackElem->site(), l_devNum, (lEquip.size() == 4), l_eMap, l_devRetest, stackElem->timeStamp(), stackElem->runTime());
			}
		} catch (...) {
		}
	}
	break;
case END_DEVICE :
	{
        // Mark the counters, this was in siteControl, however there is a deadlock
        // potential there, so moved here where we are not mutex locked.
		evtMgr.deviceTested(stackElem->referenceCounter(), stackElem->site(), stackElem->referenceBoolean());
        
        
		std::vector<CURI_LONG>& lEquip = stackElem->referenceLongVec();
		mapInfo l_eMap(lEquip[0], 0, 0, 0);
		if (lEquip.size() == 4) {
			l_eMap.x = lEquip[1];
			l_eMap.y = lEquip[2];
			l_eMap.z = lEquip[3];
		}
		binInfo l__eotBin;
		binInfo& l_eotBin = l_key->siteControl().binCollected(stackElem->site(), l__eotBin);
		try {

			if ( eventAPIinfo & EVENTS_DEVICE_CTRL )
				m_events.deviceEnd(stackElem->referenceCounter(), l_eotBin, (lEquip.size() == 4), l_eMap, stackElem->timeStamp(), stackElem->runTime());
		} catch (...) {
		}
		try {
			if (g_userHooks != NULL) {
				if ( userHookEventAPIinfo & EVENTS_DEVICE_CTRL )
					g_userHooks->deviceEnd(stackElem->referenceCounter(), l_eotBin, (lEquip.size() == 4), l_eMap, stackElem->timeStamp(), stackElem->runTime());
			}
		} catch (...) {
		}
		try {
			if (m_exitEvents != NULL) {
				if ( eventAPIinfo & EVENTS_DEVICE_CTRL )
					m_exitEvents->deviceEnd(stackElem->referenceCounter(), l_eotBin, (lEquip.size() == 4), l_eMap, stackElem->timeStamp(), stackElem->runTime());
			}
		} catch (...) {
		}
	}
	break;
case DATALOG_UPDATE :
	break;
case STARTUP_EQUIPMENT :
	try {
		m_events.equipmentStatusChange(stackElem->cmdResponse(), true, l_key->isMapping(), stackElem->timeStamp(), stackElem->runTime());
	} catch (...) {
	}
	try {
		if (g_userHooks != NULL) {
			g_userHooks->equipmentStatusChange(stackElem->cmdResponse(), true, l_key->isMapping(), stackElem->timeStamp(), stackElem->runTime());
		}
	} catch (...) {
	}
	try {
		if (m_exitEvents != NULL) {
			m_exitEvents->equipmentStatusChange(stackElem->cmdResponse(), true, l_key->isMapping(), stackElem->timeStamp(), stackElem->runTime());
		}
	} catch (...) {
	}
	try {  // At start so it can disable polling if needed
		l_key->siteControl().changeEquipmentStatus(true);
	} catch (...) {}
	break;
case SHUTDOWN_EQUIPMENT :
	try {  // At start so it can disable polling if needed
		l_key->siteControl().changeEquipmentStatus(false);
	} catch (...) {}
	try {
		m_events.equipmentStatusChange(stackElem->cmdResponse(), false, l_key->isMapping(), stackElem->timeStamp(), stackElem->runTime());
	} catch (...) {
	}
	try {
		if (g_userHooks != NULL) {
			g_userHooks->equipmentStatusChange(stackElem->cmdResponse(), false, l_key->isMapping(), stackElem->timeStamp(), stackElem->runTime());
		}
	} catch (...) {
	}
	try {
		if (m_exitEvents != NULL) {
			m_exitEvents->equipmentStatusChange(stackElem->cmdResponse(), false, l_key->isMapping(), stackElem->timeStamp(), stackElem->runTime());
		}
	} catch (...) {
	}
	break;
case START_LOT :
	evtStr = stackElem->cmdResponse();
	try { // Let the user hook have first try.
		if (g_userHooks != NULL) {
			bool b = g_userHooks->lotStart(evtStr, stackElem->timeStamp(), stackElem->runTime());
			// Need to check b to see if lotStart is aborted.
			if (!b) {
			}
		}
	} catch (...) {
	}

	try {
		m_events.lotStart(evtStr, stackElem->timeStamp(), stackElem->runTime());
	} catch (...) {
	}
	if (evtStr != stackElem->cmdResponse()) { // User changed it
		evtMgr.updateLotID(evtStr);
	}
	break;
case START_MAP : 
	evtStr = stackElem->cmdResponse();
	mapNo = stackElem->referenceNumber();
	try { // Let the user hook have first try.
		if (g_userHooks != NULL) {
			bool b = g_userHooks->mapStart(evtStr, mapNo, stackElem->timeStamp(), stackElem->runTime());
			// Need to check b to see if lotStart is aborted.
			if (!b) {
			}
		}
	} catch (...) {
	}
	try {
		m_events.mapStart(evtStr, mapNo, stackElem->timeStamp(), stackElem->runTime());
	} catch (...) {
	}
	if (evtStr != stackElem->cmdResponse()) { // User changed it
		evtMgr.updateMapID(evtStr);
	}
	if (mapNo != stackElem->referenceNumber()) { // User changed it
		evtMgr.updateMapNumber(mapNo);
	}
	break;
case START_SUB_LOT : 
	evtStr = stackElem->cmdResponse();
	try { // Let the user hook have first try.
		if (g_userHooks != NULL) {
			bool b = g_userHooks->subLotStart(evtStr, stackElem->timeStamp(), stackElem->runTime());
			// Need to check b to see if lotStart is aborted.
			if (!b) {
			}
		}
	} catch (...) {
	}
	try {
		m_events.subLotStart(evtStr, stackElem->timeStamp(), stackElem->runTime());
	} catch (...) {
	}
	if (evtStr != stackElem->cmdResponse()) { // User changed it
		evtMgr.updateSubLotID(evtStr);
	}
	break;
case END_SUB_LOT : 
	try {
		m_events.subLotEnd(stackElem->cmdResponse(), stackElem->timeStamp(), stackElem->runTime());
	} catch (...) {
	}
	try { // User hook gets this after the system
		if (g_userHooks != NULL) {
			bool b = g_userHooks->subLotEnd(stackElem->cmdResponse(), stackElem->timeStamp(), stackElem->runTime());
			// Need to check b to see if lotStart is aborted.
			if (!b) {
			}
		}
	} catch (...) {
	}
	try { // User hook gets this after the system
		if (m_exitEvents != NULL) {
			m_exitEvents->subLotEnd(stackElem->cmdResponse(), stackElem->timeStamp(), stackElem->runTime());
		}
	} catch (...) {
	}
	break;
case END_MAP : 
	try {
		m_events.mapEnd(stackElem->cmdResponse(), stackElem->referenceNumber(), stackElem->timeStamp(), stackElem->runTime());
	} catch (...) {
	}
	try { // User hook gets this after the system
		if (g_userHooks != NULL) {
			bool b = g_userHooks->mapEnd(stackElem->cmdResponse(), stackElem->referenceNumber(), stackElem->timeStamp(), stackElem->runTime());
			// Need to check b to see if lotStart is aborted.
			if (!b) {
			}
		}
	} catch (...) {
	}
	try { // User hook gets this after the system
		if (m_exitEvents != NULL) {
			m_exitEvents->mapEnd(stackElem->cmdResponse(), stackElem->referenceNumber(), stackElem->timeStamp(), stackElem->runTime());
		}
	} catch (...) {
	}
	break;
case END_LOT : 
	try {
		m_events.lotEnd(stackElem->cmdResponse(), stackElem->timeStamp(), stackElem->runTime());
	} catch (...) {
	}
	try { // User hook gets this after the system
		if (g_userHooks != NULL) {
			bool b = g_userHooks->lotEnd(stackElem->cmdResponse(), stackElem->timeStamp(), stackElem->runTime());
			// Need to check b to see if lotStart is aborted.
			if (!b) {
			}
		}
	} catch (...) {
	}
	try { // User hook gets this after the system
		if (m_exitEvents != NULL) {
			m_exitEvents->lotEnd(stackElem->cmdResponse(), stackElem->timeStamp(), stackElem->runTime());
		}
	} catch (...) {
	}
	break;
case NOT_SUPPORTED : 
	break;
case ALARM_ON : 
	{ // We must sub-function to allow reference variable to be used in a case statement.
		// Find the alarm:
		curi::settings::alarmEntry& ae = l_key->alarmControl().getAlarmEntry(stackElem->cmd());
		std::string lParam = ae.param();
		bool alarmHandled = false;
		if (userHookEventAPIinfo & EVENTS_ON_ALARM) {
			try {
				if (g_userHooks) g_userHooks->onAlarm(ae.systemAlarm(), ae.criticalAlarm(), stackElem->cmd(), ae.token(), ae.alarmID(), lParam, ae.alarmTimer().getStartTime());
			} catch (...) {
			}

			if (_STRNICMP_("clear", lParam.c_str()) == 0) {
				// do the clear alarm logic
				l_key->alarmControl().clearAlarm(stackElem->cmd());
				alarmHandled = true;
				try {
					l_key->set(stackElem->cmd(), "");
				} catch (...) {
				}
			} else {
				if (_STRNICMP_("ignore", lParam.c_str()) == 0) ae.criticalAlarm(false); // Let it switch over to a warning.
				// Now set the variable with the responce for future lookups.
				try {
					if (ae.systemAlarm()) ae.setEquipAlarm();
					l_key->set(stackElem->cmd(), lParam); 

				} catch (...) {
				}
			}
		}
		if (!alarmHandled) {

			try {
				m_events.onAlarm(ae.systemAlarm(), ae.criticalAlarm(), stackElem->cmd(), ae.token(), ae.alarmID(), lParam, ae.alarmTimer().getStartTime());
			} catch (...) {
			}

			if (_STRNICMP_("clear", lParam.c_str()) == 0) {
				// do the clear alarm logic
				l_key->alarmControl().clearAlarm(stackElem->cmd());
				try {
					l_key->set(stackElem->cmd(), "");
				} catch (...) {
				}
			} else {
				if (_STRNICMP_("ignore", lParam.c_str()) == 0) ae.criticalAlarm(false); // Let it switch over to a warning.
				// Now set the variable with the responce for future lookups.
				try {
					if (ae.systemAlarm()) ae.setEquipAlarm();
					l_key->set(stackElem->cmd(), lParam); 

				} catch (...) {
				}
			}
		}
	}
	break;
case ALARM_OFF : 
	{ // We must sub-function to allow reference variable to be used in a case statement.
		// Find the alarm:
		curi::settings::alarmEntry& ae = l_key->alarmControl().getAlarmEntry(stackElem->cmd());
		try {
			if (m_events.clearAlarm(stackElem->cmd())) {
				// Equip alarms are handled in a different location.
				if (ae.systemAlarm()) ae.clearEquipAlarm();
				l_key->alarmControl().deleteAlarm(stackElem->cmd());
			}
		} catch (...) {
		}
	}
	break;

case MODIFY_SITES_READY:
	// This can only call into user hooks at the moment, will update for calls into
	// tester OS once the tester OS has been verified to be safe to recieve this trigger.
	try { // User hook gets this after the system
		std::vector<CURI_LONG> l_validateSites;
		CURI_LONG vSize = l_key->siteControl().getModifiableSitesForTest(l_validateSites);
		std::vector<bool> l_testDut; l_testDut.resize(vSize, true);
		std::vector<bool> l_binDut; l_binDut.resize(vSize, true);

		if (g_userHooks != NULL) {

			// Just creating trigger point at the moment.
			bool b = g_userHooks->modifySitesReady(l_validateSites, l_testDut, l_binDut);
			if (b) l_key->siteControl().processModifiedSites(l_validateSites, l_testDut, l_binDut, true);

			//                      bool b = g_userHooks->modifySitesReady();
			// Need to check b to see if lotStart is aborted.
		}

		bool b = m_events.modifySitesReady(l_validateSites, l_testDut, l_binDut);
		if (b) l_key->siteControl().processModifiedSites(l_validateSites, l_testDut, l_binDut);

	} catch (...) {
	}
	try { // Outside the above so any errors still let this be called.
		l_key->siteControl().clearModifyFlag();
	} catch (...) {}
	break;
case START_SYNC_GROUP:

	try {
		std::vector<CURI_LONG> &l_syncSites = stackElem->referenceLongVec();
		if (eventAPIinfo & EVENTS_GROUP_CTRL) {
			// m_events.syncGroupStart(l_key->siteControl().getSyncGroup(stackElem->referenceNumber(), l_syncSites), stackElem->timeStamp(), stackElem->runTime());
			m_events.syncGroupStart(l_syncSites, stackElem->timeStamp(), stackElem->runTime());
		}
		if (g_userHooks != NULL) {
			if (userHookEventAPIinfo & EVENTS_GROUP_CTRL) {
				g_userHooks->syncGroupStart(l_syncSites, stackElem->timeStamp(), stackElem->runTime());
			}
		}
		if (m_exitEvents != NULL) {
			if (eventAPIinfo & EVENTS_GROUP_CTRL) {
				m_exitEvents->syncGroupStart(l_syncSites, stackElem->timeStamp(), stackElem->runTime());
			}
		}
	} catch (...) {}
	break;

case END_SYNC_GROUP:
	try {
		std::vector<CURI_LONG> &l_syncSites = stackElem->referenceLongVec();
		if (eventAPIinfo & EVENTS_GROUP_CTRL) {
			m_events.syncGroupEnd(l_syncSites, stackElem->timeStamp(), stackElem->runTime());
		}

		if (g_userHooks != NULL) {
			if (userHookEventAPIinfo & EVENTS_GROUP_CTRL) {
				g_userHooks->syncGroupEnd(l_syncSites, stackElem->timeStamp(), stackElem->runTime());
			}
		}

		if (m_exitEvents != NULL) {
			if (eventAPIinfo & EVENTS_GROUP_CTRL) {
				m_exitEvents->syncGroupEnd(l_syncSites, stackElem->timeStamp(), stackElem->runTime());
			}
		}
	} catch (...) {
	}
	try {
		// Moved this here, otherwise the bins would be cleared by binOut and not available to the endSync callback.
		l_key->siteControl().clearCollectedBins(stackElem->referenceNumber());
		evtMgr.singleShotTestComplete();

	} catch (...) {
	}
	break;

case CURRENT_STATE:
	try {
		if (eventAPIinfo & EVENTS_ON_STATE_CHANGE) {
			m_events.stateChange(stackElem->cmd(), stackElem->cmdResponse(), stackElem->referenceBoolean(), stackElem->referenceNumber(), stackElem->referenceCounter(), stackElem->timeStamp(), stackElem->runTime());
		}
		if (g_userHooks != NULL) {
			// There are some user hooks already releasedi, most notabily Diamond IMA,
			// that do not have the stateChange interface, so commenting out until the behaviour of these can be
			// verified to be safe.
			if (userHookEventAPIinfo & EVENTS_ON_STATE_CHANGE) {
				g_userHooks->stateChange(stackElem->cmd(), stackElem->cmdResponse(), stackElem->referenceBoolean(), stackElem->referenceNumber(), stackElem->referenceCounter(),  stackElem->timeStamp(), stackElem->runTime());
			}
		}
		if (m_exitEvents != NULL) {
			if (eventAPIinfo & EVENTS_ON_STATE_CHANGE) {
				m_exitEvents->stateChange(stackElem->cmd(), stackElem->cmdResponse(), stackElem->referenceBoolean(), stackElem->referenceNumber(), stackElem->referenceCounter(),  stackElem->timeStamp(), stackElem->runTime());
			}
		}
	} catch (...) {
	}
	break;
case COMMAND_INVOKED:
	try {
		if (eventAPIinfo & EVENTS_ON_COMMAND) {
			m_events.onCommand(stackElem->cmd(), stackElem->cmdResponse(), (CURI_ULONG) stackElem->referenceNumber(), stackElem->referenceBoolean(), stackElem->timeStamp(), stackElem->runTime());
		}
		if (g_userHooks != NULL) {
			if (userHookEventAPIinfo & EVENTS_ON_COMMAND) {
				size_t pos = stackElem->cmd().find_first_of(":");
				if (std::string::npos == pos) pos = 0;
				else pos++;
				std::string l_cmd = stackElem->cmd().substr(pos, std::string::npos);
				g_userHooks->onCommand(stackElem->cmd(), stackElem->cmdResponse(), (CURI_ULONG) stackElem->referenceNumber(), stackElem->referenceBoolean(), stackElem->timeStamp(), stackElem->runTime());
			}
		}
		if (m_exitEvents != NULL) {
			if (eventAPIinfo & EVENTS_ON_COMMAND) {
				m_exitEvents->onCommand(stackElem->cmd(), stackElem->cmdResponse(), (CURI_ULONG) stackElem->referenceNumber(), stackElem->referenceBoolean(), stackElem->timeStamp(), stackElem->runTime());
			}
		}
	} catch (...) {
	}
	break;

case USER_ERROR:
	try {
		std::vector<std::string> l_vector;
		if (eventAPIinfo & EVENTS_ON_USER_ERRORS) {
			if (!stackElem->referenceBoolean()) m_events.onUserError(-1, stackElem->cmd(), stackElem->referenceNumber(), stackElem->cmdResponse(), stackElem->referenceStrVec(), stackElem->timeStamp(), stackElem->runTime());
			else m_events.onUserErrorResponse(-1, stackElem->referenceLongVec(), stackElem->referenceStrVec(), stackElem->timeStamp(), stackElem->runTime());
		}
		if (g_userHooks != NULL) {
			if (userHookEventAPIinfo & EVENTS_ON_USER_ERRORS) {
				if (!stackElem->referenceBoolean()) g_userHooks->onUserError(-1, stackElem->cmd(), stackElem->referenceNumber(), stackElem->cmdResponse(), stackElem->referenceStrVec(), stackElem->timeStamp(), stackElem->runTime());
				else g_userHooks->onUserErrorResponse(-1, stackElem->referenceLongVec(), stackElem->referenceStrVec(), stackElem->timeStamp(), stackElem->runTime());
			}
		}
	} catch (...) {
	}
	break;

case STACK_COMMAND:
	try {
		if (!stackElem->referenceBoolean() &&(NULL == m_exitEvents)) m_altCheckDone = false;
	} catch (...) {
	}
	break;
case LOG_COMMUNICATIONS:
	try {
		if (eventAPIinfo & EVENTS_ON_LOG_COMMUNICATIONS) {
			m_events.onLogCommunications(
                            stackElem->referenceNumber(),
                            stackElem->referenceLongVec()[0],
                            stackElem->referenceStrVec(),
                            stackElem->timeStamp(),
                            stackElem->runTime());
		}
		if (g_userHooks != NULL) {
			if (userHookEventAPIinfo & EVENTS_ON_LOG_COMMUNICATIONS) {
			g_userHooks->onLogCommunications(
                            stackElem->referenceNumber(),
                            stackElem->referenceLongVec()[0],
                            stackElem->referenceStrVec(),
                            stackElem->timeStamp(),
                            stackElem->runTime());
			}
		}
		if (m_exitEvents != NULL) {
			if (eventAPIinfo & EVENTS_ON_LOG_COMMUNICATIONS) {
			m_exitEvents->onLogCommunications(
                            stackElem->referenceNumber(),
                            stackElem->referenceLongVec()[0],
                            stackElem->referenceStrVec(),
                            stackElem->timeStamp(),
                            stackElem->runTime());
			}
		}
	} catch (...) {
	}
	break;

case POLL_EVENT:
	{ // scoping for local variables
		if (userHookEventAPIinfo & EVENTS_ON_POLL) {
		    commandEventManager::pollEvents::pollElement *thePoll = evtMgr.getPollElement(stackElem->cmd(), 10);

			if (NULL != thePoll) {
		        try {
					bool retrigger = g_userHooks->onPoll(
						thePoll->pollReference(),
						thePoll->pollString(),
						thePoll->pollID(),
						thePoll->pollReply(),
						thePoll->startTime(),
						thePoll->runTime()
						);
					if (retrigger) thePoll->activate();
			    } catch (...) {}

			    evtMgr.releasePollElement(stackElem->cmd());
			}
		}
	}
	break;
default:
	break;
		}

	} catch (isg::platform_interface::eventContinueException& ) {
	} catch (...) {
	}

	try { if (l_key) l_key->commandEventProcessed(stackElem->evt(), stackElem); } catch (...) {}

	return true;
}


//----------------------------------------------------------------------------
//
// Internal class management set of commands.
//
//----------------------------------------------------------------------------
// As we cannot chage the class declaration for isg_interface as this would break backwards 
// compatibility, we must create a wrapper class
// that can be used to redirect calls back through the isg_interface.

std::map<std::string, isg::platform_interface::CModifyHooks *> g_hookLoaders;

bool isg::platform_interface::registerHooksModifier(const std::string& ID, isg::platform_interface::CModifyHooks *hm)
{
	std::map<std::string, CModifyHooks *>::iterator iter = g_hookLoaders.find(ID);

	if (iter != g_hookLoaders.end()) {
		if (NULL != hm) iter->second = hm;
		else g_hookLoaders.erase(iter);
	} else if (NULL == hm) return false;
	else g_hookLoaders[ID] = hm;

	return true;
}

class CInternalUserInterfaceWrapper : 
	public isg::platform_interface::CUserInterface,
	public isg::platform_interface::plugins::CPluginError,
	public isg::platform_interface::CModifyHooks {
private:
	isg_interface* m_theInterface;
	const std::string m_emptyString;
	const mapInfoArray m_emptyMapInfoArray;
	const siteInfoArray m_emptySiteInfoArray;        

public:
	CInternalUserInterfaceWrapper(isg_interface* ik) : m_emptyString("") {m_theInterface = ik;}
	virtual ~CInternalUserInterfaceWrapper() {}



	CURI_LONG& getErrorCodeRef(void)          { return getErrorCodeReference();}
	std::string& getErrorStringRef(void) { return getErrorStringReference();}
	void * getHookSystemRef(void) { return(void *) this;}
	isg::platform_interface::CUserInterface * getUserHookRef(void) { return this;}

	// These are the origional CURI interface names.
	bool invoke(const std::string& command) { 
		if (NULL == m_theInterface) return false;
		try {
			return m_theInterface->invoke(command, false);
		} catch (...) {
		}
		return false;
	}

	bool invoke(const std::string& command, CURI_ULONG site) { 
		if (NULL == m_theInterface) return false;
		try {
			return m_theInterface->invoke(command, site, false);
		} catch (...) {
		}
		return false;
	}

	bool invoke(const std::string& command, const std::string& param) { 
		if (NULL == m_theInterface) return false;
		try {
			return m_theInterface->invoke(command, param, false);
		} catch (...) {
		}
		return false;
	}

	bool invoke(const std::string& command, const std::string& param, CURI_ULONG site) { 
		if (NULL == m_theInterface) return false;
		try {
			return m_theInterface->invoke(command, param, site, false);
		} catch (...) {
		}
		return false;
	}


	bool set(const std::string& token, CURI_LONG value) { 
		if (NULL == m_theInterface) return false;
		try {
			return m_theInterface->set(token, value);
		} catch (...) {
		}
		return false;
	}

	bool set(const std::string& token, CURI_LONG value, CURI_ULONG site) { 
		if (NULL == m_theInterface) return false;
		try {
			return m_theInterface->set(token, value, site);
		} catch (...) {
		}
		return false;
	}

	bool set(const std::string& token, const std::string& value) { 
		if (NULL == m_theInterface) return false;
		try {
			return m_theInterface->set(token, value);
		} catch (...) {
		}
		return false;
	}

	bool set(const std::string& token, const std::string& value, CURI_ULONG site) { 
		if (NULL == m_theInterface) return false;
		try {
			return m_theInterface->set(token, value, site);
		} catch (...) {
		}
		return false;
	}


	const std::string& get(const std::string& token) { 
		if (NULL == m_theInterface) return m_emptyString;
		try {
			return m_theInterface->get(token);
		} catch (...) {
		}
		return m_emptyString;
	}

	const std::string& get(const std::string& token, CURI_ULONG site) { 
		if (NULL == m_theInterface) return m_emptyString;
		try {
			return m_theInterface->get(token, site);
		} catch (...) {
		}
		return m_emptyString;
	}

	bool get(const std::string& token, CURI_LONG& value) { 
		if (NULL == m_theInterface) return false;
		try {
			const std::string& l_tok = m_theInterface->get(token);
			if (1 == sscanf(l_tok.c_str(), "%" _CURI_STRINGIFY_(_CURI_LONG_FS_) , &value)) return true;
		} catch (...) {
		}
		return false;
	}

	bool get(const std::string& token, CURI_LONG& value, CURI_ULONG site) { 
		if (NULL == m_theInterface) return false;
		try {
			const std::string& l_tok = m_theInterface->get(token, site);
			if (1 == sscanf(l_tok.c_str(), "%" _CURI_STRINGIFY_(_CURI_LONG_FS_) , &value)) return true;
		} catch (...) {
		}
		return false;
	}


	// This function is not declared in the Diamond list, however csc_production_share.h has a function
	// set_xy() that can use it, so we are adding it to the Robot list of available functions.
	bool indexTo(CURI_LONG X, CURI_LONG Y, CURI_LONG site = 0) { return indexToZ(X, Y, 0, site);}

	bool indexToZ(CURI_LONG X, CURI_LONG Y, CURI_LONG Z, CURI_LONG site = 0) { 
		if (NULL == m_theInterface) return false;
		try {
			return m_theInterface->indexToZ(X, Y, Z, site);
		} catch (...) {
		}
		return false;
	}

	bool setDeviceNumber(CURI_LONG value, CURI_LONG site) {
		if (NULL == m_theInterface) return false;
		try {
			return m_theInterface->setDeviceNumber(value, site);
		} catch (...) {
		}
		return false;
	}

	bool getDeviceNumber(CURI_LONG& value, CURI_LONG site) {
		if (NULL == m_theInterface) return false;
		try {
			return m_theInterface->getDeviceNumber(value, site);
		} catch (...) {
		}
		return false;
	}

	const mapInfoArray& getMapCoOrdinates(const i2iMap &siteMap)
	{
		if (NULL == m_theInterface) return m_emptyMapInfoArray;
		try {
			return m_theInterface->getMapCoOrdinates(siteMap);
		} catch (...) {
		}
		return m_emptyMapInfoArray;
	}

	const mapInfoArray& getTestingMapCoOrdinates(void)
	{
		if (NULL == m_theInterface) return m_emptyMapInfoArray;
		try {
			return m_theInterface->getTestingMapCoOrdinates();
		} catch (...) {
		}
		return m_emptyMapInfoArray;
	}

	bool getMapCoOrdinates(CURI_LONG site, CURI_LONG &X, CURI_LONG &Y, CURI_LONG &Z)
	{
		if (NULL == m_theInterface) return false;
		try {
			return m_theInterface->getMapCoOrdinates(site, X, Y, Z);
		} catch (...) {
		}
		return false;
	}


	const siteInfoArray& getTesterSiteInfo(const i2iMap &siteMap)
	{
		if (NULL == m_theInterface) return m_emptySiteInfoArray;
		try {
			return m_theInterface->getTesterSiteInfo(siteMap);
		} catch (...) {
		}
		return m_emptySiteInfoArray;
	}


        const siteInfoArray& getSiteInfo(void);

	const siteInfoArray& getSiteInfo(const i2iMap &siteMap)
	{
		if (NULL == m_theInterface) return m_emptySiteInfoArray;
		try {
			return m_theInterface->getTesterSiteInfo(siteMap);
		} catch (...) {
		}
		return m_emptySiteInfoArray;
	}


	CURI_LONG getEquipmentSitesSupported(void)
	{
		if (NULL == m_theInterface) return 0;
		try {
			return m_theInterface->getEquipmentSitesSupported();
		} catch (...) {
		}
		return 0;
	}


	bool isMappingEquipment(void)
	{
		if (NULL == m_theInterface) return false;
		try {
			return m_theInterface->isMappingEquipment();
		} catch (...) {
		}
		return false;
	}

	bool getMapInfo(std::string& units, double& mapSize, double& dieHeight, double& dieWidth, std::string& mapOrientation, CURI_LONG& centerX, CURI_LONG& centerY, bool& upPositive, bool& rightPositive)
	{
		if (NULL == m_theInterface) return false;
		try {
			return m_theInterface->getMapInfo(units, mapSize, dieHeight, dieWidth, mapOrientation, centerX, centerY, upPositive, rightPositive);
		} catch (...) {
		}
		return false;
	}


	bool setSiteActiveState(CURI_LONG site, bool isActive)
	{
		if (NULL == m_theInterface) return false;
		try {
			// return m_theInterface->setSiteActiveState(isActive);
		} catch (...) {
		}
		return false;
	}
        const binInfoArray& binsCollected(void);

        bool createPoll(const std::string& pollReference, const std::string& pollStr, CURI_LONG pollID, std::string& pollReply, CURI_ULONG approxTime_ms) 
	{
		if (NULL == m_theInterface) return false;
		try {
			return m_theInterface->createPoll(pollReference, pollStr, pollID, pollReply, approxTime_ms);
		} catch (...) {
		}
		return false;
	}


        bool createPoll(const std::string& pollReference, const std::string& pollStr, CURI_LONG pollID, CURI_ULONG approxTime_ms = 20)
	{
		if (NULL == m_theInterface) return false;
		try {
			return m_theInterface->createPoll(pollReference, pollStr, pollID, approxTime_ms);
		} catch (...) {
		}
		return false;
	}

};

const siteInfoArray& CInternalUserInterfaceWrapper::getSiteInfo(void)
{
    static i2iMap l_map;
    if (NULL == m_theInterface) return m_emptySiteInfoArray;
    try {
	return m_theInterface->getTesterSiteInfo(l_map);
    } catch (...) {
    }
    return m_emptySiteInfoArray;
}

const binInfoArray& CInternalUserInterfaceWrapper::binsCollected(void)
{
    static const binInfoArray badArray;
    if (NULL == m_theInterface) return badArray;
    try {
	return m_theInterface->binsCollected();
    } catch (...) {
    }
    return badArray;
}



bool isg_interface::m_haveBasicInit = false;


class CinterfaceEntryExit {
private:
	isgInterfaceEntryKey* m_interface;
	CstackProcessor* m_stack;
	int m_line;
	const char *m_func;
public:
	CinterfaceEntryExit() {
		m_interface = NULL;
		m_stack = NULL;
		m_line = 0;
		m_func = "Unknown";
	}

	CinterfaceEntryExit(isgInterfaceEntryKey* key, int line, const char *func) {
		m_interface = key;
		m_stack = (CstackProcessor *) key->getVoidStackClass();
		m_line = line;
		if (NULL != func) m_func = func;
		else m_func = "Unknown";
		if (m_stack) {
			m_stack->startIfNeeded();
		}
	}

	virtual ~CinterfaceEntryExit() {
		// if (stk) stk->exitFunctionProcessor();
		if (m_stack) {
			m_stack->exitFunctionProcessor();
		}
	}
};




//  
//
#define VALIDATE_ISG_INTERFACE(onFailReturn) \
	if (NULL == interfaceKey) return onFailReturn; \
	if (!m_interfaceRegistered) { \
	prepForHooks(); \
	if (!m_interfaceRegistered) return onFailReturn; \
	} \
	CinterfaceEntryExit l_iee(interfaceKey, __LINE__, __FUNCTION__);


void userTrace(isg_interface& cif, const std::string &funcName, const std::string &fileName, CURI_LONG lineNo, const std::string &funcName2, const std::string &fileName2, CURI_LONG lineNo2);
bool handle_invoke_token(isg_interface& cif, CMOS_CURI_token &t, const std::string &funcName, const std::string &fileName, CURI_LONG lineNo);
bool handle_exception(isg_interface& cif, CMOS_CURI_exception &e, const std::string &funcName, const std::string &fileName, CURI_LONG lineNo);
bool handle_shutdown(isg_interface& cif, CMOS_CURI_shutdown &s, const std::string &funcName, const std::string &fileName, CURI_LONG lineNo);

//std::string g_errorStr("");
//long g_errorCode = 0;
//isg::platform_interface::CUserInterface g_userInterface;

// typedef isg::platform_interface::CUserHooks* (PLATFORM_CALLBACK *REGISTER_USER_HOOK_FUNC)(isg::platform_interface::CUserInterface&, std::string&, long&);
typedef isg::platform_interface::CUserHooks* (PLATFORM_CALLBACK *REGISTER_USER_HOOK_FUNC)(void *, std::string&, CURI_LONG&);
typedef bool (PLATFORM_CALLBACK *CLEAR_USER_HOOK_FUNC)(isg::platform_interface::CUserHooks*);

REGISTER_USER_HOOK_FUNC g_regHooks = NULL;
CLEAR_USER_HOOK_FUNC g_deregHooks = NULL;
#if (defined(WIN32) || defined(_WINDOWS)) // Might move to header define

#define _TEST_FILE_EXIST_(f, b) { DWORD dwAttrib = GetFileAttributes(f); b = (((dwAttrib != FILE_ATTRIBUTE_DIRECTORY) && (dwAttrib != 0xffffffff)) ? true : false); }

#define _LOAD_DYNAMIC_LIBRARY_      LoadLibrary
#define _GET_DYNAMIC_LIB_FUNCTION_  GetProcAddress
#define _UNLOAD_DYNAMIC_LIBRARY_    FreeLibrary

#else

#include <dlfcn.h>
#include <sys/stat.h>
#define _TEST_FILE_EXIST_(f, b) { struct stat lbuf;  b = (stat(f, &lbuf) ? false : true); } 

#define _LOAD_DYNAMIC_LIBRARY_(n)   dlopen(n, RTLD_LOCAL | RTLD_LAZY)
// #define _LOAD_DYNAMIC_LIBRARY_(n)    dlopen(n, RTLD_LOCAL | RTLD_NOW | RTLD_DEEPBIND)
#define _GET_DYNAMIC_LIB_FUNCTION_  dlsym
#define _UNLOAD_DYNAMIC_LIBRARY_    dlclose


#endif

/////////////// End hack ////////////////////////////////////

isg_interface::isg_interface()
{
	m_interfaceRegistered = false;
	// m_private was introduced to hold the stack processor,
	// however this introduced a big incompatibility with Diamond and
	// enVision, so it is be rev'ed back out. The place holder remains
	// to keep other models sane.
	m_private = NULL;
	// todo, add callbacks on events.
	try {
		interfaceKey = new isgInterfaceEntryKey();
	} catch (...) {
		interfaceKey = NULL;
		return;
	}

	// Post create is where the xml is scanned, lets move this into the
	// already existing prepForHooks function and keep the initializer clean.
}

void isg_interface::prepForHooks(void)
{
	if (m_interfaceRegistered) return;


	try {
		CstackProcessor *l_stackProcessor = new CstackProcessor(*this, interfaceKey);
		interfaceKey->setVoidStackClass((void *) l_stackProcessor);
	} catch (...) {
		delete interfaceKey; 
		interfaceKey = NULL;
		return;
	}

	m_interfaceRegistered = interfaceKey->getEvtMgr().registerInterfaceClass(this);
	if (!m_interfaceRegistered) return;

	try {
		interfaceKey->postCreateInit(); // this scans the xmlfile.
	} catch (...) {
		CstackProcessor *l_stackProcessor = (CstackProcessor *)interfaceKey->getVoidStackClass();
		delete interfaceKey;
		interfaceKey = NULL;
		if (NULL != l_stackProcessor) {
			delete l_stackProcessor;
		}
		m_interfaceRegistered = false;
		return;
	}

	if (NULL == interfaceKey) return;



	// Setup the user hooks subsystem. Very simple at the mooment as we just want to
	// solve the serial number issue.


	CInternalUserInterfaceWrapper *l_diamondHooks = new CInternalUserInterfaceWrapper(this);
	if (NULL != l_diamondHooks) isg::platform_interface::registerHooksModifier("Diamond Default Module", l_diamondHooks);

	if (g_hookLib == NULL) {
		g_deregHooks = NULL;
		g_userHooks = NULL;
		g_regHooks = NULL;
		std::string l_accessName = "Demo famodule";
		std::string l_accessLibrary = l_accessName + ":Library";
		std::string l_prodHookLib = isg_interface::get(l_accessLibrary);
		if ((l_prodHookLib.length() < 2) || (l_prodHookLib.compare("FAIL") == 0)) {
			l_accessName = "Diamond Production Hooks";
			l_accessLibrary = l_accessName + ":Library";
			l_prodHookLib = isg_interface::get(l_accessLibrary);
			if (isg_interface::get("Diamond Production Hooks:Priority").length() < 1) {
				set("Diamond Production Hooks:Priority", "1000");
			}
			if (isg_interface::get("Diamond Production Hooks:Module Type").length() < 1) {
				set("Diamond Production Hooks:Module Type", "Diamond Default Module");
			}
		}

		std::string l_accessLoadStatus = l_accessLibrary + ":Loaded";
		std::string l_modType = l_accessName + ":Module Type";

		if (l_prodHookLib.length() && isg_interface::get(l_accessLoadStatus).compare("true") != 0) {
			if (NULL != (g_hookLib = _LOAD_DYNAMIC_LIBRARY_(l_prodHookLib.c_str()))) {
				g_regHooks = (REGISTER_USER_HOOK_FUNC) _GET_DYNAMIC_LIB_FUNCTION_(g_hookLib, "register_user_hooks");
				bool l_libAttached = false;
				if (NULL != g_regHooks) {  // Found registry function, so do lookups.
					std::string l_mType = isg_interface::get(l_modType);
					if (_STRNICMP_("CURI Module", l_mType.c_str()) == 0) isg::platform_interface::registerHooksModifier(l_mType, new CInternalUserInterfaceWrapper(this));
					std::map<std::string, isg::platform_interface::CModifyHooks *>::iterator iter = g_hookLoaders.find(l_mType);
					if (iter != g_hookLoaders.end()) {
						isg::platform_interface::CModifyHooks *l_wrap = iter->second;
						g_userHooks = g_regHooks(
							l_wrap->getHookSystemRef(),
							l_wrap->getErrorStringRef(),
							l_wrap->getErrorCodeRef()
							);
						if (NULL == g_userHooks) {
							l_wrap->getErrorStringRef() = "Failed to load " +  l_prodHookLib + ", Function register_user_hooks() did not return a valid hook class";
							l_wrap->getErrorCodeRef() = 100; // Positives are warnings.
						} else {
							l_libAttached = true;
							g_deregHooks = (CLEAR_USER_HOOK_FUNC) _GET_DYNAMIC_LIB_FUNCTION_(g_hookLib, "deregister_user_hooks");
							if (NULL == g_deregHooks) {
								l_wrap->getErrorStringRef() = "Failed to load " +  l_prodHookLib + ", Function deregister_user_hooks(), this can cause memory leaks on exit/class destruction";
								l_wrap->getErrorCodeRef() = 101; // Positives are warnings.
							}
						}
					}
				}
				if (l_libAttached) {
					set(l_accessLoadStatus, "true");
				} else {
					_UNLOAD_DYNAMIC_LIBRARY_(g_hookLib);
					set(l_accessLoadStatus, "false");
				}
			}
		}


	}
	if (!m_haveBasicInit) m_haveBasicInit = isg_interface::invoke(std::string("init"), std::string("reset all"));
}



isg_interface::~isg_interface()
{
	// todo, add callbacks on events.

	CstackProcessor *l_stackProcessor = NULL;
	if (interfaceKey) {
		m_haveBasicInit = false;

		if ((g_hookLib) && (g_deregHooks != NULL) && (g_userHooks != NULL)) {
			try {
				g_deregHooks(g_userHooks);
			} catch (...) {
			}
			_UNLOAD_DYNAMIC_LIBRARY_(g_hookLib);
			g_hookLib = NULL;
			g_deregHooks = NULL;
			g_userHooks = NULL;
			g_regHooks = NULL;
		}
	}

	std::map<std::string, isg::platform_interface::CModifyHooks *>::iterator iter = g_hookLoaders.find("Diamond Production Hooks");
	if (iter !=  g_hookLoaders.end()) delete iter->second;
	g_hookLoaders.clear();

	// Stack is last to delete.
	if (interfaceKey != NULL) {
		l_stackProcessor = (CstackProcessor *)interfaceKey->getVoidStackClass();
		if (NULL != l_stackProcessor) {
			delete l_stackProcessor;
			l_stackProcessor = NULL;
		}

		delete interfaceKey;
		interfaceKey = NULL;
	}

	m_interfaceRegistered = false;
}



bool isg_interface::setSiteActiveState(bool isActive)
{// Indicate that it is not implemented yet.
	return false;
}

//-----------------------------------------------------------------------------------
//
// Internal helper set of commands.
//
//-----------------------------------------------------------------------------------

void userTrace(isg_interface& cif, const std::string &funcName, const std::string &fileName, CURI_LONG lineNo, const std::string &funcName2, const std::string &fileName2, CURI_LONG lineNo2)
{
	//  static char thisFunc[] = "void isg_interface::userTrace(const std::string& funcName, const std::string& fileName, long lineNo, const std::string& funcName2, const std::string& fileName2, long lineNo2)";
	// show data if enabled. Will change this to a stack operation later.

	//  std::cout << "    " << funcName << " : " << fileName << " : " << lineNo << std::endl;
	//  std::cout << "        " << funcName2 << " : " << fileName2 << " : " << lineNo2 << std::endl;
}

bool handle_invoke_token(isg_interface& cif, CMOS_CURI_token &t, const std::string &funcName, const std::string &fileName, CURI_LONG lineNo)
{
	//  static char thisFunc[] = "bool isg_interface::handle_invoke_token(CMOS_CURI_token &t, const std::string& funcName, const std::string& fileName, long lineNo)";
	userTrace(cif, "handle_invoke_token", __FILE__, __LINE__, funcName, fileName, lineNo);
	// todo, add callbacks on events.

	//  std::cout << "Have an invoke token..." << std::endl;

	return true;
}

bool handle_exception(isg_interface& cif, CMOS_CURI_exception &e, const std::string &funcName, const std::string &fileName, CURI_LONG lineNo)
{
	//  static char thisFunc[] = "bool isg_interface::handle_exception(CMOS_CURI_exception &e, const std::string& funcName, const std::string& fileName, long lineNo)";
	userTrace(cif, "handle_exception", __FILE__, __LINE__, funcName, fileName, lineNo);
	// todo, add callbacks on events.

	if (e.isFatal()) return false; // Get out of here, may want to print some data saying what went wrong

	if (e.type() == NEW_TOKEN) {
		cif.datalogUpdate(e.site(), e.usrMsg(), (e.site() < 0 ? cif.get(e.usrMsg()) : cif.get(e.usrMsg(), e.site())), true);
	}

	return true;
}

bool handle_shutdown(isg_interface& cif, CMOS_CURI_shutdown &s, const std::string &funcName, const std::string &fileName, CURI_LONG lineNo)
{
	//  static char thisFunc[] = "bool isg_interface::handle_shutdown(CMOS_CURI_shutdown &s, const std::string& funcName, const std::string& fileName, long lineNo)";
	userTrace(cif, "handle_shutdown", __FILE__, __LINE__, funcName, fileName, lineNo);
	// todo, add callbacks on events.

	return false;
}


//-----------------------------------------------------------------------------------
//
// private set of commands.
//
//-----------------------------------------------------------------------------------
bool isg_interface::processCommandStack(const std::string &funcName, const std::string &fileName, CURI_LONG lineNo)
{
	return true;
}



//-----------------------------------------------------------------------------------
//
// public Invoke set of commands.
//
//-----------------------------------------------------------------------------------



bool isg_interface::invoke(const std::string &token, bool background)
{
	VALIDATE_ISG_INTERFACE(false);

	static char thisFunc[] = "bool isg_interface::invoke(const std::string& token)";
	try {
		bool ivkStatus = false;
		interfaceKey->invoke(ivkStatus, token);
		return ivkStatus;
	} catch (CMOS_CURI_token &t) {
		return handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		return handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	//  catch (...) {return false; } // Should never get here... will review later.
	return false;
}


bool isg_interface::invoke(const std::string &token, CURI_LONG site, bool background)
{
	VALIDATE_ISG_INTERFACE(false);

	static char thisFunc[] = "bool isg_interface::invoke(const std::string& token, " _CURI_STRINGIFY_(_CURI_LONG_FS_) " site)";
	try {
		bool ivkStatus = false;
		interfaceKey->invoke(ivkStatus, token, site);
		return ivkStatus;
	} catch (CMOS_CURI_token &t) {
		return handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		return handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	//  catch (...) { return false; } // Should never get here... will review later.
	return false;
}

bool isg_interface::invoke(const std::string &token, const std::string &param, bool background)
{
	VALIDATE_ISG_INTERFACE(false);

	static char thisFunc[] = "bool isg_interface::invoke(const std::string& token, const std::string& param)";
	try {
		bool ivkStatus = false;
		interfaceKey->invoke(ivkStatus, token, param);
		return ivkStatus;
	} catch (CMOS_CURI_token &t) {
		return handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		return handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	//  catch (...) { return false; } // Should never get here... will review later.
	return false;
}

bool isg_interface::invoke(const std::string &token, const std::string &param, CURI_LONG site, bool background)
{
	VALIDATE_ISG_INTERFACE(false);

	static char thisFunc[] = "bool isg_interface::invoke(const std::string& token, const std::string& param, " _CURI_STRINGIFY_(_CURI_LONG_FS_) " site)";
	try {
		bool ivkStatus = false;
		interfaceKey->invoke(ivkStatus, token, param, site);
		return ivkStatus;
	} catch (CMOS_CURI_token &t) {
		return handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		return handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	//  catch (...) { return false; } // Should never get here... will review later.
	return false;
}

bool isg_interface::invoke(const std::string &token, const i2iMap & siteMap, bool background)
{
	VALIDATE_ISG_INTERFACE(false);

	static char thisFunc[] = "bool isg_interface::invoke(const std::string& token, const i2iMap & siteMap)";
	try {
		bool ivkStatus = false;
		interfaceKey->invoke(ivkStatus, token, siteMap);
		return ivkStatus;
	} catch (CMOS_CURI_token &t) {
		return handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		return handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	//  catch (...) { return false; } // Should never get here... will review later.
	return false;
}

bool isg_interface::invoke(const std::string &token, const std::string &param, const i2iMap & siteMap, bool background)
{
	VALIDATE_ISG_INTERFACE(false);

	static char thisFunc[] = "bool isg_interface::invoke(const std::string& token, const std::string& param, const i2iMap & siteMap)";
	try {
		bool ivkStatus = true;
		interfaceKey->invoke(ivkStatus, token, param, siteMap);
		return ivkStatus;
	} catch (CMOS_CURI_token &t) {
		return handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		return handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	//  catch (...) { return false; } // Should never get here... will review later.
	return false;
}

//-----------------------------------------------------------------------------------
//
// public device test loop set of commands.
//
//-----------------------------------------------------------------------------------


const i2iMap& isg_interface::getSitesReady(void)
{

	static i2iMap l_emptyArray;
	VALIDATE_ISG_INTERFACE(l_emptyArray);

	static char thisFunc[] = "const i2iMap& isg_interface::getSitesReady(void)";

	static i2iMap l_array;

	try {
		interfaceKey->prepSitesReady(); // Still using this to do polling as needed.
		if (!interfaceKey->getSitesReadyForTest(l_array)) return l_emptyArray;
		return l_array;
	} catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	//  catch (...) { return sitesReady; } // Should never get here... will review later.
	return l_emptyArray; // Always an empty list.
}

const i2iMap& isg_interface::getSitesTesting(void)
{
	static const i2iMap badArray;
	VALIDATE_ISG_INTERFACE(badArray);

	static char thisFunc[] = "const i2iMap& isg_interface::getSitesTesting(void)";

	static i2iMap l_array;
	try {
		l_array.clear();
	} catch (...) {
	}

	try {
		return interfaceKey->getSitesTesting(l_array);
	} catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	//  catch (...) { return badArray; } // Should never get here... will review later.
	return badArray;
}

bool isg_interface::testingSites(const i2iMap &siteMap)
{
	VALIDATE_ISG_INTERFACE(false);

	static char thisFunc[] = "bool isg_interface::testingSites(const i2iMap &siteMap)";
	try {
		interfaceKey->testingSites(siteMap);
		return true;
	} catch (CMOS_CURI_token &t) {
		return handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		return handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	//  catch (...) { return false; } // Should never get here... will review later.
	return false;
}

bool isg_interface::testingSite(CURI_LONG site, CURI_LONG serialNumber)
{
	VALIDATE_ISG_INTERFACE(false);

	static char thisFunc[] = "bool isg_interface::testingSite(" _CURI_STRINGIFY_(_CURI_LONG_FS_) " site, " _CURI_STRINGIFY_(_CURI_LONG_FS_) " serialNumber)";
	try {
		interfaceKey->testingSite(site, serialNumber);
		return true;
	} catch (CMOS_CURI_token &t) {
		return handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		return handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	//  catch (...) { return false; } // Should never get here... will review later.
	return false;
}

bool isg_interface::setEndTest(const binInfoArray &bins)
{
	VALIDATE_ISG_INTERFACE(false);

	static char thisFunc[] = "bool isg_interface::setEndTest(const binInfoArray &bins)";
	try {
		interfaceKey->setEndTest(bins);
		return true;
	} catch (CMOS_CURI_token &t) {
		return handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		return handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	//  catch (...) { return false; } // Should never get here... will review later.
	return false;
}


bool isg_interface::setEndTest(CURI_LONG site, endTestStatus status, CURI_LONG softBin, CURI_LONG hardBin, bool retest, const std::string &softBinID, const std::string &hardBinID)
{
	VALIDATE_ISG_INTERFACE(false);

	static char thisFunc[] = "bool isg_interface::setEndTest( " _CURI_STRINGIFY_(_CURI_LONG_FS_) " site, " _CURI_STRINGIFY_(_CURI_LONG_FS_) " status, "  _CURI_STRINGIFY_(_CURI_LONG_FS_) " softBin, " _CURI_STRINGIFY_(_CURI_LONG_FS_) " hardBin, bool retest, const std::string &softBinID, const std::string &hardBinID)";

	try {
		interfaceKey->setEndTest(site, status, softBin, hardBin, retest, softBinID, hardBinID);
		return true;
	} catch (CMOS_CURI_token &t) {
		return handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		return handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	//  catch (...) { return false; } // Should never get here... will review later.
	return false;
}

//-----------------------------------------------------------------------------------
//
// public device test loop mapping set of commands.
//
//-----------------------------------------------------------------------------------

const mapInfoArray& isg_interface::getMapCoOrdinates(const i2iMap &siteMap)
{
	static const mapInfoArray badArray;
	VALIDATE_ISG_INTERFACE(badArray);

	static mapInfoArray mia;
	try {
		mia.clear();
	} catch (...) {
	}

	static char thisFunc[] = "const mapInfoArray& isg_interface::getMapCoOrdinates(const i2iMap &siteMap)";
	try {
		return interfaceKey->getMapCoOrdinates(siteMap, mia);
	} catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	//  catch (...) { return badArray; } // Should never get here... will review later.

	return badArray;
}


const mapInfoArray& isg_interface::getTestingMapCoOrdinates(void)
{
	static const mapInfoArray badArray;
	VALIDATE_ISG_INTERFACE(badArray);

	static mapInfoArray mia;
	try {
		mia.clear();
	} catch (...) {
	}

	static char thisFunc[] = "const mapInfoArray& isg_interface::getTestingMapCoOrdinates(void)";
	try {
		return interfaceKey->getMapCoOrdinates(mia);
	} catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	//  catch (...) { return badArray; } // Should never get here... will review later.

	return badArray;
}


bool isg_interface::getMapCoOrdinates(CURI_LONG site, CURI_LONG &X, CURI_LONG &Y, CURI_LONG &Z)
{
	VALIDATE_ISG_INTERFACE(false);

	static char thisFunc[] = "bool isg_interface::getMapCoOrdinates("  _CURI_STRINGIFY_(_CURI_LONG_FS_) " site, " _CURI_STRINGIFY_(_CURI_LONG_FS_) " &X, "  _CURI_STRINGIFY_(_CURI_LONG_FS_) " &Y, " _CURI_STRINGIFY_(_CURI_LONG_FS_) " &Z)";
	try {
		return interfaceKey->getMapCoOrdinates(site, X, Y, Z);
	} catch (CMOS_CURI_token &t) {
		return handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		return handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	//  catch (...) { return false; } // Should never get here... will review later.
	return false;
}

//-----------------------------------------------------------------------------------
//
// public site information set of commands.
//
//-----------------------------------------------------------------------------------

bool isg_interface::setTesterSiteInfo(const siteInfoArray &info)
{
	VALIDATE_ISG_INTERFACE(false);

	static char thisFunc[] = "bool isg_interface::setTesterSiteInfo(const siteInfoArray &info)";
	try {
		return interfaceKey->setTesterSiteInfo(info);
	} catch (CMOS_CURI_token &t) {
		return handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		return handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	//  catch (...) { return false; } // Should never get here... will review later.
	return false;
}

bool isg_interface::setNumTesterSites(CURI_LONG numSites)
{
	VALIDATE_ISG_INTERFACE(false);

	static char thisFunc[] = "bool isg_interface::setNumTesterSites(" _CURI_STRINGIFY_(_CURI_LONG_FS_) " numSites)";

	siteInfoArray info;
	int i;

	for (i = 0; i < numSites; i++) {
		siteInfo si(i, 0, i, 0);
		info.push_back(si);
	}

	try {
		return interfaceKey->setTesterSiteInfo(info);
	} catch (CMOS_CURI_token &t) {
		return handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		return handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	} catch (...) {
		throw;
	}

	info.clear();

	return false;
}


const siteInfoArray& isg_interface::getTesterSiteInfo(const i2iMap &siteMap)
{
	static const siteInfoArray badArray;
	VALIDATE_ISG_INTERFACE(badArray);

	static char thisFunc[] = "const siteInfoArray& isg_interface::getTesterSiteInfo(const i2iMap &siteMap)";

	static siteInfoArray l_array;

	try {
		l_array.clear();
	} catch (...) {
	}

	try {
		return interfaceKey->getTesterSiteInfo(siteMap, l_array);

	} catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	//  catch (...) { return badArray; } // Should never get here... will review later.


	return badArray;
}


const siteInfoArray& isg_interface::getSiteInfo(void)
{
	static const siteInfoArray badArray;
	VALIDATE_ISG_INTERFACE(badArray);

	static char thisFunc[] = "const siteInfoArray& isg_interface::getSiteInfo(void)";

	static siteInfoArray l_array;

	try {
		l_array.clear();
	} catch (...) {
	}

	try {
		return interfaceKey->getTesterSiteInfo(l_array);
	} catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	//   catch (...) { return badArray; } // Should never get here... will review later.

	return badArray;
}


const siteInfoArray& isg_interface::getSiteInfo(const i2iMap &siteMap)
{
	static const siteInfoArray badArray;
	VALIDATE_ISG_INTERFACE(badArray);

	static char thisFunc[] = "const siteInfoArray& isg_interface::getSiteInfo(const i2iMap &siteMap)";

	static siteInfoArray l_array;

	try {
		l_array.clear();
	} catch (...) {
	}

	try {
		return interfaceKey->getTesterSiteInfo(siteMap, l_array);
	} catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	//  catch (...) { return badArray; } // Should never get here... will review later.

	return badArray;
}

CURI_LONG isg_interface::getEquipmentSitesSupported(void)
{
	VALIDATE_ISG_INTERFACE(0);

	static char thisFunc[] = _CURI_STRINGIFY_(_CURI_LONG_FS_) " isg_interface::getEquipmentSitesSupported(void)";

	try {
		return interfaceKey->getEquipmentSitesSupported();
	} catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	//  catch (...) { return 0; } // Should never get here... will review later.

	return 0;
}


//-----------------------------------------------------------------------------------
//
// public set token group of commands.
//
//-----------------------------------------------------------------------------------


bool isg_interface::set(const std::string &token, CURI_LONG value)
{
	VALIDATE_ISG_INTERFACE(false);

	static char thisFunc[] = "bool isg_interface::set(bool isg_interface::set(const std::string& token, " _CURI_STRINGIFY_(_CURI_LONG_FS_) " value)";
	try {
		interfaceKey->set(token, value);
		return true;
	} catch (CMOS_CURI_token &t) {
		return handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		return handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	//  catch (...) { return false; } // Should never get here... will review later.

	return false;
}

bool isg_interface::set(const std::string &token, CURI_LONG value, CURI_LONG site)
{
	VALIDATE_ISG_INTERFACE(false);

	static char thisFunc[] = "bool isg_interface::set(const std::string& token, " _CURI_STRINGIFY_(_CURI_LONG_FS_) " value, " _CURI_STRINGIFY_(_CURI_LONG_FS_) " site)";
	try {
		interfaceKey->set(token, value, site);
		return true;
	} catch (CMOS_CURI_token &t) {
		return handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		return handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	//  catch (...) { return false; } // Should never get here... will review later.

	return false;
}

bool isg_interface::set(const std::string &token, CURI_LONG value, const i2iMap & siteMap)
{
	VALIDATE_ISG_INTERFACE(false);

	static char thisFunc[] = "bool isg_interface::set(const std::string& token, " _CURI_STRINGIFY_(_CURI_LONG_FS_) " value, const i2iMap & siteMap)";
	try {
		interfaceKey->set(token, value, siteMap);
		return true;
	} catch (CMOS_CURI_token &t) {
		return handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		return handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	//  catch (...) { return false; } // Should never get here... will review later.

	return false;
}

bool isg_interface::set(const std::string &token, const std::string &value)
{
	VALIDATE_ISG_INTERFACE(false);

	static char thisFunc[] = "bool isg_interface::set(const std::string& token, const std::string&  value)";
	try {
		interfaceKey->set(token, value);
		return true;
	} catch (CMOS_CURI_token &t) {
		return handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		return handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	//  catch (...) { return false; } // Should never get here... will review later.

	return false;
}

bool isg_interface::set(const std::string &token, const std::string &value, CURI_LONG site)
{
	VALIDATE_ISG_INTERFACE(false);

	static char thisFunc[] = "bool isg_interface::set(const std::string& token, const std::string&  value, " _CURI_STRINGIFY_(_CURI_LONG_FS_) " site)";
	try {
		interfaceKey->set(token, value, site);
		return true;
	} catch (CMOS_CURI_token &t) {
		return handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		return handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	//  catch (...) { return false; } // Should never get here... will review later.

	return false;
}

bool isg_interface::set(const std::string &token, const std::string &value, const i2iMap & siteMap)
{
	VALIDATE_ISG_INTERFACE(false);

	static char thisFunc[] = "bool isg_interface::set(const std::string& token, const std::string&  value, const i2iMap & siteMap)";
	try {
		interfaceKey->set(token, value, siteMap);
		return true;
	} catch (CMOS_CURI_token &t) {
		return handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		return handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	//  catch (...) { return false; } // Should never get here... will review later.

	return false;
}


//-----------------------------------------------------------------------------------
//
// public get token group of commands. These return references to information to
// prevent string copys.
//
//-----------------------------------------------------------------------------------

const std::string& isg_interface::get(const std::string &token)
{
	static const std::string badString("");
	VALIDATE_ISG_INTERFACE(badString);

	static char thisFunc[] = "const std::string& isg_interface::get(const std::string& token)";

	try {
		return interfaceKey->get(token);
	} catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	//  catch (...) { return badString; } // Should never get here... will review later.

	return badString;
}

const std::string& isg_interface::get(const std::string &token, int site)
{
	static const std::string badString("");
	VALIDATE_ISG_INTERFACE(badString);

	static char thisFunc[] = "const std::string& isg_interface::get(const std::string& token, int site)";

	try {
		return interfaceKey->get(token, site);
	} catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	//  catch (...) { return badString; } // Should never get here... will review later.

	return badString;
}

const int2Str& isg_interface::get(const std::string &token, const i2iMap & siteMap)
{
	static const int2Str badArray;
	static int2Str returnArray;
	VALIDATE_ISG_INTERFACE(badArray);

	static char thisFunc[] = "const int2Str& isg_interface::get(const std::string& token, const i2iMap & siteMap)";

	if (returnArray.size() > 0) returnArray.clear();

	try {
		return interfaceKey->get(token, siteMap, returnArray);
	} catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	//  catch (...) { return badArray; } // Should never get here... will review later.

	return badArray;
}

const int2Str& isg_interface::get_allSites(const std::string &token)
{
	static const int2Str badArray;
	VALIDATE_ISG_INTERFACE(badArray);

	static char thisFunc[] = "const int2Str& isg_interface::get_allSites(const std::string& token)";

	try {
		return interfaceKey->get_allSites(token);
	} catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	//  catch (...) { return badArray; } // Should never get here... will review later.

	return badArray;
}

//-----------------------------------------------------------------------------------
//
// public get array list token group of commands. These return references to information to
// prevent string copys.
//
//-----------------------------------------------------------------------------------


const strArray& isg_interface::getSarray(const std::string &token)
{
	static const strArray badArray;
	VALIDATE_ISG_INTERFACE(badArray);

	static char thisFunc[] = "const strArray& isg_interface::getSarray(const std::string& token)";

	try {
		return interfaceKey->getSarray(token);
	} catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	//  catch (...) { return badArray; } // Should never get here... will review later.

	return badArray;
}


const strArray& isg_interface::getSarray(const std::string &token, CURI_LONG site)
{
	static const strArray badArray;
	VALIDATE_ISG_INTERFACE(badArray);

	static char thisFunc[] = "const strArray& isg_interface::getSarray(const std::string& token, " _CURI_STRINGIFY_(_CURI_LONG_FS_) " site)";

	try {
		return interfaceKey->getSarray(token, site);
	} catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	//  catch (...) { return badArray; } // Should never get here... will review later.

	return badArray;
}


const strArrayMap& isg_interface::getSarray(const std::string &token, const i2iMap & siteMap)
{
	static const strArrayMap badArray;
	VALIDATE_ISG_INTERFACE(badArray);

	static char thisFunc[] = "const strArrayMap& isg_interface::getSarray(const std::string& token, const i2iMap & siteMap)";

	try {
		return interfaceKey->getSarray(token, siteMap);
	} catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	//  catch (...) { return badArray; } // Should never get here... will review later.

	return badArray;
}


const strArrayMap& isg_interface::getSarray_allSites(const std::string &token)
{
	static const strArrayMap badArray;
	VALIDATE_ISG_INTERFACE(badArray);

	static char thisFunc[] = "const strArrayMap& isg_interface::getSarray_allSites(const std::string& token)";

	try {
		return interfaceKey->getSarray_allSites(token);
	} catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	//  catch (...) { return badArray; } // Should never get here... will review later.

	return badArray;
}

bool isg_interface::isMappingEquipment(void)
{
	VALIDATE_ISG_INTERFACE(false);

	static char thisFunc[] = "bool isg_interface::isMappingEquipment(void)";

	try {
		return interfaceKey->isMapping();
	} catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	//  catch (...) { return false; } // Should never get here... will review later.

	return false;
}

bool isg_interface::getMapInfo(std::string& units, double& mapSize, double& dieHeight, double& dieWidth, std::string& mapOrientation, CURI_LONG& centerX, CURI_LONG& centerY, bool& upPositive, bool& rightPositive)
{
	VALIDATE_ISG_INTERFACE(false);

	static char thisFunc[] = "bool isg_interface::getMapInfo(const std::string& units, double& mapSize, double& dieHeight, double& dieWidth, const std::string& mapOrientation, " _CURI_STRINGIFY_(_CURI_LONG_FS_) "& centerX, " _CURI_STRINGIFY_(_CURI_LONG_FS_) "& centerY, bool& upPositive, bool& rightPositive)";

	try {
		int32_t tempCenterX = centerX, tempCenterY = centerY;
		bool retVal = interfaceKey->siteControl().getMapInfo(units, mapSize, dieHeight, dieWidth, mapOrientation, tempCenterX, tempCenterY, upPositive, rightPositive);
		centerX = tempCenterX;
		centerY = tempCenterY;
		return retVal;
	} catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	//  catch (...) { return false; } // Should never get here... will review later.

	return false;
}


bool isg_interface::indexToZ(CURI_LONG X, CURI_LONG Y, CURI_LONG Z, CURI_LONG site)
{
	static char thisFunc[] = "bool isg_interface::indexToZ(" _CURI_STRINGIFY_(_CURI_LONG_FS_) " X, " _CURI_STRINGIFY_(_CURI_LONG_FS_) " Y, " _CURI_STRINGIFY_(_CURI_LONG_FS_) " Z, " _CURI_STRINGIFY_(_CURI_LONG_FS_) " site)";

	VALIDATE_ISG_INTERFACE(false);

	try {
		return interfaceKey->indexToZ(X, Y, Z, site);
	} catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	//  catch (...) { return false; } // Should never get here... will review later.

	return false;
}


bool isg_interface::setDeviceNumber(CURI_LONG value, CURI_LONG site)
{
	static char thisFunc[] = "bool isg_interface::setDeviceNumber(" _CURI_STRINGIFY_(_CURI_LONG_FS_) " value, " _CURI_STRINGIFY_(_CURI_LONG_FS_) " site)";

	VALIDATE_ISG_INTERFACE(false);

	try {
		// parameters swapped
		return interfaceKey->setDeviceNumber(site, value, false, true);
	} catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	//  catch (...) { return false; } // Should never get here... will review later.

	return false;
}

bool isg_interface::getDeviceNumber(CURI_LONG& value, CURI_LONG site)
{
	static char thisFunc[] = "bool isg_interface::getDeviceNumber(" _CURI_STRINGIFY_(_CURI_LONG_FS_) "& value, " _CURI_STRINGIFY_(_CURI_LONG_FS_) " site)";

	VALIDATE_ISG_INTERFACE(false);

	try {
		// parameters swapped
		return interfaceKey->getDeviceNumber(site, value, false, true);
	} catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	//  catch (...) { return false; } // Should never get here... will review later.

	return false;
}



bool isg_interface::setRetestFlag(bool value, CURI_LONG site)
{
	static char thisFunc[] = "bool isg_interface::setRetestFlag(bool value, " _CURI_STRINGIFY_(_CURI_LONG_FS_) " site)";

	VALIDATE_ISG_INTERFACE(false);

	try {
		// parameters swapped
		return interfaceKey->setRetestFlag(site, value, false, true);
	} catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	//  catch (...) { return false; } // Should never get here... will review later.

	return false;
}

bool isg_interface::getRetestFlag(bool& value, CURI_LONG site)
{
	static char thisFunc[] = "bool isg_interface::getRetestFlag(bool& value, " _CURI_STRINGIFY_(_CURI_LONG_FS_) " site)";

	VALIDATE_ISG_INTERFACE(false);

	try {
		// parameters swapped
		return interfaceKey->getRetestFlag(site, value, false, true);
	} catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	//  catch (...) { return false; } // Should never get here... will review later.

	return false;
}


const binInfoArray& isg_interface::binsCollected(void)
{
	static char thisFunc[] = "const binInfoArray& isg_interface::binsCollected(void)";

	static const binInfoArray badBinArray;

	VALIDATE_ISG_INTERFACE(badBinArray);


	try {
		// parameters swapped
		return interfaceKey->binsCollected();
	} catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	//      catch (...) { return false; } // Should never get here... will review later.

	return badBinArray;
}



bool isg_interface::hookCommand(const std::string& command, const std::string& param1, CURI_ULONG param2, bool param3)
{
	static char thisFunc[] = "bool isg_interface::hookCommand(const std::string& command, const std::string& param1, " _CURI_STRINGIFY_(_CURI_ULONG_FS_) " param2, bool param3)";

	VALIDATE_ISG_INTERFACE(false);

	try {
		// parameters swapped
		return interfaceKey->hookCommand(command, param1, param2, param3);
	} catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	//  catch (...) { return false; } // Should never get here... will review later.

	return false;
}


bool isg_interface::userState(const std::string& stateStr, const std::string& stateInfo, CURI_LONG stateMajorKey,CURI_LONG stateMinorKey)
{
	static char thisFunc[] = "bool userState(const std::string& stateStr, const std::string& stateInfo, " _CURI_STRINGIFY_(_CURI_LONG_FS_) " stateMajorKey," _CURI_STRINGIFY_(_CURI_LONG_FS_) " stateMinorKey)";

	VALIDATE_ISG_INTERFACE(false);

	try {
		// parameters swapped
		return interfaceKey->userState(stateStr, stateInfo, stateMajorKey, stateMinorKey);
	} catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	//  catch (...) { return false; } // Should never get here... will review later.

	return false;
}


bool isg_interface::createPoll(const std::string& pollReference, const std::string& pollStr, CURI_LONG pollID, std::string& pollReply, CURI_ULONG approxTime_ms)
{
	static char thisFunc[] = "bool isg_interface::createPoll(const std::string& pollReference, const std::string& pollStr, " _CURI_STRINGIFY_(_CURI_LONG_FS_) " pollID, std::string& pollReply, " _CURI_STRINGIFY_(_CURI_ULONG_FS_) " approxTime_ms)";

	VALIDATE_ISG_INTERFACE(false);

	try {
		// parameters swapped
		return interfaceKey->createPoll(pollReference, pollStr, pollID, pollReply, approxTime_ms);
	} catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	//  catch (...) { return false; } // Should never get here... will review later.

	return false;
}

bool isg_interface::createPoll(const std::string& pollReference, const std::string& pollStr, CURI_LONG pollID, CURI_ULONG approxTime_ms)
{
	static char thisFunc[] = "bool isg_interface::createPoll(const std::string& pollReference, const std::string& pollStr, " _CURI_STRINGIFY_(_CURI_LONG_FS_) " pollID, std::string& pollReply, " _CURI_STRINGIFY_(_CURI_ULONG_FS_) " approxTime_ms)";

	VALIDATE_ISG_INTERFACE(false);

	try {
		// parameters swapped
		return interfaceKey->createPoll(pollReference, pollStr, pollID, approxTime_ms);
	} catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	//  catch (...) { return false; } // Should never get here... will review later.

	return false;
}

bool isg_interface::userError(const std::string& errMsg, CURI_LONG code, const std::string& codeStr, const std::vector<std::string>& options, bool triggerAlarm)
{
	static char thisFunc[] = "bool isg_interface::userError(const std::string& errMsg, " _CURI_STRINGIFY_(_CURI_LONG_FS_) " code, const std::string& codeStr, const std::vector<std::string>& options, bool triggerAlarm)";

	VALIDATE_ISG_INTERFACE(false);

	try {
		// parameters swapped
		return interfaceKey->userError(errMsg, code, codeStr, options, triggerAlarm);
	} catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	//  catch (...) { return false; } // Should never get here... will review later.

	return false;
}

bool isg_interface::userErrorResponse(const std::vector<CURI_LONG>& vLong, const std::vector<std::string>& vString)
{
	static char thisFunc[] = "bool isg_interface::userErrorResponse(const std::vector<" _CURI_STRINGIFY_(_CURI_LONG_FS_) ">& vLong, const std::vector<std::string>& vString)";

	VALIDATE_ISG_INTERFACE(false);

	try {
		// parameters swapped
		return interfaceKey->userErrorResponse(vLong, vString);
	} catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_exception &e) {
		handle_exception(*this, e, thisFunc, __FILE__, __LINE__);
	} catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	//  catch (...) { return false; } // Should never get here... will review later.

	return false;
}
