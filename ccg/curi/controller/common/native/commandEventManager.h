#ifndef _COMMAND_EVENT_MANAGER_HEADER_INCLUDED_ // Picket fence


class command_element {
public:
	std::string m_eventID;
	cmos_PrecisionTimer m_timer;
	bool m_evtRefsSet;
	bool m_inEvent;
	long m_counter;
	long m_refVal;

	command_element() {
		m_eventID = "Unknown";
		m_evtRefsSet = false;
		m_inEvent = false;
		m_counter = 0;
		m_refVal = 0;
	}
	virtual ~command_element() {}
};

typedef std::map<std::string, cmos_PrecisionTimer *, std::less<std::string> > Str2Timer;
typedef std::map<InterfaceControlEvent, command_element *> Evt2Element;

namespace curi {
	namespace settings {
		class siteControl; // Placeholder for compiling as it is included later in the header chain.
	};
};

class commandEventManager {
public:
	class commandStack {
	private:
		commandSequence m_commandStack;
		mutexCtrl m_mutex;
		mutexCtrl m_GetStackMutex;
		isg::platform_interface::events *m_interfaceClass;

	public:
		commandStack(void) { m_interfaceClass = NULL; try { m_commandStack.clear(); } catch (...) {} }
		virtual ~commandStack() {}
		inline invokeReturn& push_back(invokeReturn val) { m_mutex.access(); m_commandStack.push_back(val); m_mutex.release(); return m_commandStack[(m_commandStack.size() -1)]; }
		inline invokeReturn& push_front(invokeReturn val) { m_mutex.access(); m_commandStack.insert(m_commandStack.begin(), val); m_mutex.release(); return m_commandStack[0]; }
		inline void pop_back(void) { m_mutex.access(); m_commandStack.pop_back(); m_mutex.release(); }
		inline void pop_front(void) { m_mutex.access(); m_commandStack.erase(m_commandStack.begin()); m_mutex.release(); }
		inline invokeReturn& peek_front(void) { return m_commandStack[0]; }
		inline void clear(void) { m_mutex.access(); try {  m_commandStack.clear(); } catch (...) {};  m_mutex.release(); }
		// const commandSequence& operator = (const commandStack& ob) { return ob.m_commandStack; }
		inline const commandSequence& getCommandSequence(void) { return m_commandStack; }
		inline bool isEmpty(void) { return (m_commandStack.size() == 0 ? true : false); }
		inline bool registerInterfaceClass(isg::platform_interface::events *interfaceClass) {if ((interfaceClass == NULL) || (m_interfaceClass != NULL)) return false; m_interfaceClass = interfaceClass; return true; }
		inline isg::platform_interface::events *getInterface(void) { return m_interfaceClass; }
		inline bool getPlatformStackAccess(void) { if (m_GetStackMutex.locked()) return true; m_GetStackMutex.access(); return false; }
		inline bool releasePlatformStackAccess(void) { if (!m_GetStackMutex.locked()) return false; m_GetStackMutex.release(); return true; }
	} m_cs;

private:

	curi::settings::variableAccess m_evtMgrVars;
	bool m_equipment;
	bool m_sublotHasMap;
	bool m_mapHasSublot;
	bool m_isMappingPart;
	bool m_isSubLotPart;
	bool m_testingAllowed;
	bool m_autoTestStarted;
	bool m_autoTestStartCalled;

	// These three are for some workarounds to be cleaned up later.
	bool m_eqValSet;
	std::string m_eqValue;
	long m_eqLvalue;


	Str2Timer m_timers;
	Evt2Element m_events;
	command_element m_lotEvent;
	command_element m_subLotEvent;
	command_element m_mapEvent;
	command_element m_deviceEvent;
	command_element m_commandEvent;
//	command_element m_interfaceEvent;
	command_element m_equipmentEvent;
	command_element m_datalogEvent;
	command_element m_notSupportedEvent;
	curi::settings::siteControl *m_siteControl;

	void runToEvent(InterfaceControlEvent evt, curi::plugins::equipment *eq, mutexCtrl &interfaceMutex);
    void markCommandSequence(InterfaceControlEvent evt, const std::string& command, bool restart, command_element &elm, int tokenID = -1);
//    bool setTokenValue(const std::string& token, const std::string& value);

public:
	commandEventManager();
	commandEventManager(curi::settings::variableAccess& vars);
	virtual ~commandEventManager();

	void postCreateInit(void);


	inline void clear(void) { m_cs.clear(); }
	bool popFromCommandStack(void);

	inline curi::settings::variableAccess& evtMgrVars(void) { return m_evtMgrVars; }

	void testToEvent(InterfaceControlEvent evt, curi::plugins::equipment *eq, mutexCtrl &interfaceMutex);
	void deviceTested(int devID, int site, bool retest);
	inline bool haveEquipment(void) { return m_equipmentEvent.m_inEvent; }
	inline bool evtMappingStatus(bool b) { m_isMappingPart = b; return m_isMappingPart; }

	inline bool testingAllowed(void) { return m_testingAllowed; }
	inline bool autoTestStarted(void) { return m_autoTestStarted; }
	inline bool autoTestStarted(bool b) { m_autoTestStarted = b; if (!b) m_autoTestStartCalled = false; return m_autoTestStarted; }
	inline bool autoTestStartCalled(void) { return m_autoTestStartCalled; }
	inline bool autoTestStartCalled(bool b) { m_autoTestStartCalled = b; return m_autoTestStartCalled; }

    const commandSequence & getCommandSequence(void) { return m_cs.getCommandSequence(); }
	inline commandStack& getCommandStack(bool& wouldBlock) { wouldBlock = m_cs.getPlatformStackAccess(); return m_cs; }
	inline bool releaseCommandStack(void) { return m_cs.releasePlatformStackAccess(); }

	const commandSequence & startupEquipment(curi::plugins::equipment *eq, mutexCtrl &interfaceMutex);
	const commandSequence & shutdownEquipment(curi::plugins::equipment *eq, mutexCtrl &interfaceMutex);
	const commandSequence & endLot(curi::plugins::equipment *eq, mutexCtrl &interfaceMutex);
	const commandSequence & notSupported(std::string refID);
	const commandSequence & datalogUpdate(const std::string& token, const std::string& value);

	bool  updateLotID(const std::string& ID) { m_lotEvent.m_eventID = ID; try {bool b; m_evtMgrVars.set("Lot ID", ID, b);} catch(...) {}; return true; }
	bool  updateMapID(const std::string& ID) { m_mapEvent.m_eventID = ID; try {bool b; m_evtMgrVars.set("Map ID", ID, b);} catch(...) {}; return true; }
	bool  updateMapNumber(long num) { m_mapEvent.m_refVal = num; return true; }
	bool  updateSubLotID(const std::string& ID) { m_subLotEvent.m_eventID = ID; try {bool b; m_evtMgrVars.set("SubLot ID", ID, b);} catch(...) {}; return true; }

	inline bool registerInterfaceClass(isg::platform_interface::events *interfaceClass) { return m_cs.registerInterfaceClass(interfaceClass); }
	inline isg::platform_interface::events *getInterface(void) { return m_cs.getInterface(); }

	bool markAlarm(const std::string& alarmRef, bool alarmState);
	bool setSiteController(curi::settings::siteControl *sc) { m_siteControl = sc; return ((NULL == m_siteControl) ? false : true); }
};
	
#define _COMMAND_EVENT_MANAGER_HEADER_INCLUDED_ // Picket fence
#endif // _COMMAND_EVENT_MANAGER_HEADER_INCLUDED_ // Picket fence
