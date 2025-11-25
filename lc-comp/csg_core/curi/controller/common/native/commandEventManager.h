#ifndef _COMMAND_EVENT_MANAGER_HEADER_INCLUDED_ // Picket fence
#define _COMMAND_EVENT_MANAGER_HEADER_INCLUDED_ // Picket fence

    #include "cmos_curi_platform.h"
    #include "cmos_PrecisionTimer.h"
    #include "curi_utils_stack.h"
    #include "curi_utils_thread.h"
#include <deque>


class command_element {
public:
    std::string m_eventID;
    cmos_PrecisionTimer m_timer;
    bool m_evtRefsSet;
    bool m_inEvent;
    int32_t m_counter;
    int32_t m_refVal;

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


    class stackElement : public invokeReturn {
    private:
        bool m_blocksStart;
    public:
        stackElement() { 
	    m_blocksStart = false;
	}
        stackElement(const std::string& cmd) : invokeReturn(cmd) { 
	    m_blocksStart = false;
	}
        virtual ~stackElement() {
	}

        void clearAll(void) {
            invokeReturn::clearAll();
            m_blocksStart = false;
        }

        bool blocksStart(bool b) { m_blocksStart = b; return m_blocksStart;}
        bool blocksStart()       { return m_blocksStart;}
    };

    class commandStack : public curi::utilities::CStack<stackElement * > {
    private:
        curi::utilities::CmutexCtrl m_poolLock;
        std::deque<stackElement *> m_ivkPool;
        size_t m_avgSize;
        int m_blockCount;

        void clearPool(void) {
            for (size_t idx = 0; idx < m_ivkPool.size(); idx++) delete m_ivkPool[idx];
            try {
                m_ivkPool.clear();
            }
            catch (...) {
            }
            m_blockCount = 0;
        }

        void resetPoolSize(size_t newSize) {
            clearPool();
            m_ivkPool.resize(newSize);
            for (size_t idx = 0; idx < m_ivkPool.size(); idx++) m_ivkPool[idx] = new stackElement();
        }

    public:
        commandStack() : m_poolLock(true) {
            m_blockCount = 0;
            m_interfaceClass = NULL;
            resetPoolSize(10); // Start out with 10 entries.
            m_avgSize = 500; // May use this in the future to dynamically adjust the stack size for optimal performance.
			m_poolLock.release();
        }

        virtual ~commandStack() {
            curi::utilities::MutexEntryLock l(m_poolLock, 0);
            m_blockCount = 0;
            clearPool();
        }

        stackElement *getNextAvailable(bool blockBeforeStart = true) { // Need to find something that would not block it..
            curi::utilities::MutexEntryLock l(m_poolLock, 0);
            stackElement *l_next = NULL;
            if (m_ivkPool.size() == 0) {
                l_next = new stackElement();
            }
            else {
                l_next = m_ivkPool.back();
                m_ivkPool.pop_back();
            }
            if (l_next) {
                l_next->clearAll();
                if (blockBeforeStart) m_blockCount++;
                l_next->blocksStart(blockBeforeStart);
            }
            return l_next;
        }

        bool blockStart(void) {
            curi::utilities::MutexEntryLock l(m_poolLock, 0);
			return(m_blockCount > 0);
		}

    protected:
        // This is part of the curi::utilities::CStack::pop(T& d) function.
        bool cleanup(stackElement * &d) { 
            curi::utilities::MutexEntryLock l(m_poolLock, 0);
            if (d->blocksStart() && (m_blockCount > 0)) m_blockCount--;
            m_ivkPool.push_back(d);
            if (m_ivkPool.size() > (m_avgSize<<1)) resetPoolSize(m_avgSize);
            return true; 
        }

        // Review these, they may no longer be required.
    private:
        isg::platform_interface::events *m_interfaceClass;
        commandSequence m_commandStack;


    public: 
        inline bool registerInterfaceClass(isg::platform_interface::events *interfaceClass) {
            curi::utilities::MutexEntryLock l(m_poolLock, 0);
            if ((interfaceClass == NULL) || (m_interfaceClass != NULL)) return false;
            m_interfaceClass = interfaceClass; return true;
        }

        inline isg::platform_interface::events *getInterface(void) {
            curi::utilities::MutexEntryLock l(m_poolLock, 0);
			return m_interfaceClass;
		}

        inline const commandSequence& getCommandSequence(void) {
            curi::utilities::MutexEntryLock l(m_poolLock, 0);
			return m_commandStack;
		}

    } m_cs;

    class pollEvents : public curi::utilities::CThreadCallback {
    public:
        class pollElement {
        private:
            curi::utilities::CmutexCtrl m_dataAccess;
            std::string _m_reply;
            std::string& m_reply;
            std::string m_pollReference;
            std::string m_fromModule;
            std::string m_pollStr;
            int32_t m_pollID;
            uint32_t m_pollTime_ms;
            bool m_activePoll;
            bool m_processOnStack;
            cmos_PrecisionTimer m_timer;

            void commonInit(void) {
                m_pollReference = "";
                m_pollStr = "";
				m_fromModule = ""; // need to implement this.
                m_pollID = 0;
				m_pollTime_ms = 0;
				m_activePoll = false;
				m_processOnStack = false;
            }

        public:
            pollElement() : m_dataAccess(true), _m_reply(""), m_reply(_m_reply) {
                commonInit();
                m_dataAccess.release();
            }

            pollElement(std::string& r) : m_dataAccess(true), _m_reply(""), m_reply(r) {
                commonInit();
                m_dataAccess.release();
            }


			bool sameReference(std::string& pReply) {
                curi::utilities::MutexEntryLock l(m_dataAccess, 0);
				return (((void *)(&pReply)) == ((void *)(&m_reply)));
			}

			const std::string& pollReference(const std::string& pRef) { 
                curi::utilities::MutexEntryLock l(m_dataAccess, 0);
                m_pollReference = pRef;
                return m_pollReference;
            }

			const std::string& pollString(const std::string& pStr) {
                curi::utilities::MutexEntryLock l(m_dataAccess, 0);
                m_pollStr = pStr;
                return m_pollStr;
            }

			int32_t pollID(int32_t pID) {
                curi::utilities::MutexEntryLock l(m_dataAccess, 0);
                m_pollID = pID;
                return m_pollID;
            }

			uint32_t pollTime(unsigned pTime_ms) {
                curi::utilities::MutexEntryLock l(m_dataAccess, 0);
                m_pollTime_ms = pTime_ms;
                return m_pollTime_ms;
            }

			bool processOnStack(bool b) {
                curi::utilities::MutexEntryLock l(m_dataAccess, 0);
                m_processOnStack = b;
                return m_processOnStack;
            }

			const std::string& pollReference(void) {
				curi::utilities::MutexEntryLock l(m_dataAccess, 0);
				return m_pollReference;
			}
			const std::string& pollString(void)    {
				curi::utilities::MutexEntryLock l(m_dataAccess, 0);
				return m_pollStr;
			}
			int32_t pollID(void)                      {
				curi::utilities::MutexEntryLock l(m_dataAccess, 0);
				return m_pollID;
			}
			uint32_t pollTime(void)           {
				curi::utilities::MutexEntryLock l(m_dataAccess, 0);
				return m_pollTime_ms;
			}
			bool processOnStack(void)              {
				curi::utilities::MutexEntryLock l(m_dataAccess, 0);
				return m_processOnStack;
			}
			std::string& pollReply(void)           {
				curi::utilities::MutexEntryLock l(m_dataAccess, 0);
				return m_reply;
			}
			const _TIMEVAL_ & startTime(void)      {
				curi::utilities::MutexEntryLock l(m_dataAccess, 0);
				return m_timer.getStartTime();
			}
			const _TIMEVAL_ & runTime(void)        {
				curi::utilities::MutexEntryLock l(m_dataAccess, 0);
				return m_timer.getRunTime();
			}

			bool activate(bool needLock = true) {
				curi::utilities::MutexEntryLock lockMe(m_dataAccess, 0, needLock);
				if (!m_pollTime_ms) {
					m_activePoll = false;
				}
				else {
				    m_processOnStack = false;
					m_activePoll = true;
					m_timer.reStart();
				}
				return m_activePoll;
			}


			bool activate(uint32_t pTime_ms) {
                curi::utilities::MutexEntryLock l(m_dataAccess, 0);
				m_pollTime_ms = pTime_ms;
				return activate(false);
			}

			bool deactivate(void) {
                curi::utilities::MutexEntryLock l(m_dataAccess, 0);
				m_processOnStack = false;
				m_activePoll = false;
				return true;
			}

			bool triggered(bool clearTrigger = true) {
                curi::utilities::MutexEntryLock l(m_dataAccess, 0);
				bool trig = false;
				if (m_activePoll) {
					m_timer.mark();
					uint32_t tms = (m_timer.getRunTime().tv_sec * 1000) + (uint32_t)(m_timer.getRunTime().tv_usec / 1000);
					if (tms >= m_pollTime_ms) {
						trig = true;
						if (clearTrigger) m_activePoll = false;
					}
				}
				return trig;
			}

			virtual ~pollElement() {}
        };

    private:
        curi::utilities::CsemaphoreCtrl m_threadSem;
        curi::utilities::CsemaphoreCtrl m_polling; // Always left locked, form of sleep
        curi::utilities::CThread m_pollThread;

        std::map<std::string, pollElement *> m_str2poll;
        commandStack *m_cmdStack;

    public:
        pollEvents() : m_threadSem(true), m_polling(true) {
            m_cmdStack = NULL;
            m_pollThread.setCallback(this);
            m_pollThread.setUserData(0);
			m_threadSem.release();
        }

        virtual ~pollEvents() {
            stopAndClear();
        }


		bool clearPoll(const std::string& pRef) {
			curi::utilities::SemEntryLock lockMe(m_threadSem, 5000);
			if (!lockMe.locked()) return false;

			std::map<std::string, pollElement *>::iterator iter = m_str2poll.find(pRef);
			if (m_str2poll.end() != iter) {
				delete iter->second;
				m_str2poll.erase(iter);
			}

			if (m_str2poll.size() < 1) m_pollThread.stop();

			return true;
		}

		bool startPoll(const std::string& pRef) {
			curi::utilities::SemEntryLock lockMe(m_threadSem, 2000);
			if (!lockMe.locked()) {
                            return false;
                        }
			std::map<std::string, pollElement *>::iterator iter = m_str2poll.find(pRef);
			if (m_str2poll.end() != iter) {
                            iter->second->activate();
                        }
                        else {
                            return false;
                        }

			return true;
		}

		bool stopPoll(const std::string& pRef) {
			curi::utilities::SemEntryLock lockMe(m_threadSem, 25000);
			if (!lockMe.locked()) return false;
			std::map<std::string, pollElement *>::iterator iter = m_str2poll.find(pRef);
			if (m_str2poll.end() != iter) iter->second->deactivate();

			return true;
		}

		bool setPoll(commandStack *cs, const std::string& pRef, const std::string& pStr, int32_t pID, bool havePollReply, std::string& pReply, uint32_t pTime_ms) {
			curi::utilities::SemEntryLock lockMe(m_threadSem, 20000);
			if (!lockMe.locked()) return false;

			if (!m_cmdStack) m_cmdStack = cs;
			bool l_addPoll = false;

			std::map<std::string, pollElement *>::iterator iter = m_str2poll.find(pRef);
			if (m_str2poll.end() == iter) l_addPoll = true; 
			else {
				// This has the pollReply, so check address space to see if it needs to be deleted.
				if (havePollReply && !iter->second->sameReference(pReply)) {
					delete iter->second;
					m_str2poll.erase(iter);
					l_addPoll = true;
				}
			}

			if (l_addPoll) {
				if (havePollReply) m_str2poll[pRef] = new pollElement(pReply);
				else m_str2poll[pRef] = new pollElement();
				iter = m_str2poll.find(pRef);
			}

			iter->second->pollReference(pRef);
			iter->second->pollString(pStr);
			iter->second->pollID(pID);
			iter->second->pollTime(pTime_ms);

			m_pollThread.start(); // Will bypass if already started.

			return true;
		}

		pollElement *lockedAccess(const std::string& pRef, uint32_t wait_ms) {
			if (!m_threadSem.access(wait_ms)) return NULL;

			std::map<std::string, pollElement *>::iterator iter = m_str2poll.find(pRef);
			if (m_str2poll.end() != iter) {
				if (iter->second->processOnStack()) { // Was not cleared while waiting for turn on stack.
					iter->second->processOnStack(false); // we are processing
					return iter->second; // lock still in effect.
				}
			}
			
			m_threadSem.release();
			return NULL;
		}

		void releaseAccess(const std::string& pRef) {
			if (m_threadSem.lockStatus()) m_threadSem.release();
		}

    private:

		bool run(int32_t userID, void *pUserData) {

			commandEventManager::stackElement *nextElem = NULL;
			do {
				if (NULL != m_cmdStack) {
					curi::utilities::SemEntryLock lockMe(m_threadSem, 200);
					if (lockMe.locked()) {
						std::map<std::string, pollElement *>::iterator iter;
						for (iter = m_str2poll.begin(); iter != m_str2poll.end(); iter++) {
							if (iter->second->triggered()) {
								nextElem = m_cmdStack->getNextAvailable();
								if (NULL != nextElem) {
									nextElem->setEvent(POLL_EVENT);
									nextElem->cmd(iter->first);
									iter->second->processOnStack(true); // Used in case a clear is triggered before the stack processes the event.
									m_cmdStack->push(nextElem);
									nextElem = NULL;
								}
							}
						}
					}
				}
				m_polling.access(1); // 1 millisecond wait.
		    } while (!stopRequested(userID));

			return true;
		}



        bool stopAndClear(void) {
            bool ok = true;
            m_pollThread.stop();
			curi::utilities::SemEntryLock lockMe(m_threadSem, 5000);
			if (lockMe.locked()) {
                if (m_str2poll.size() > 0) {
                    std::map<std::string, pollElement *>::iterator iter;
                    for (iter = m_str2poll.begin(); iter != m_str2poll.end(); iter++) {
                        if (NULL != iter->second) {
                            delete iter->second; iter->second = NULL;
                        }
                    }
                    try {
                        m_str2poll.clear();
                    }
                    catch (...) {
                        ok = false;
                    }
                }
            }

            return ok;
        }
    };



private:

	curi::utilities::CmutexCtrl m_crit;
    curi::settings::variableAccess m_evtMgrVars;
    bool m_equipment;
    bool m_sublotHasMap;
    bool m_mapHasSublot;
    bool m_mapIsSublot;
    bool m_isMappingPart;
    bool m_isSubLotPart;
    bool m_testingAllowed;
    bool m_autoTestStarted;
    bool m_autoTestStartCalled;
    bool m_singleShotTest;

    command_element m_lotEvent;
    command_element m_subLotEvent;
    command_element m_mapEvent;
    command_element m_deviceEvent;
    command_element m_commandEvent;
//	command_element m_interfaceEvent;
    command_element m_equipmentEvent;
    command_element m_datalogEvent;
    command_element m_changeStateEvent;
    command_element m_hookCommandEvent;
    command_element m_notSupportedEvent;
    command_element m_alarmEvent;
    command_element m_userErrorEvent;
    curi::settings::siteControl *m_siteControl;
    commandSequence m_emptyCommandSequence;
    pollEvents m_userPolls;


    bool runToEvent(InterfaceControlEvent evt, curi::plugins::equipment *eq, curi::utilities::CmutexCtrl &interfaceMutex, bool isContinue);
    bool markCommandSequence(InterfaceControlEvent evt, const std::string& command, bool restart, command_element &elm, bool isContinue, int tokenID = -1, bool processBeforeStartTest = true);

public:
    commandEventManager();
    commandEventManager(curi::settings::variableAccess& vars);
    virtual ~commandEventManager();

    void postCreateInit(void);


    inline void clear(void) { curi::utilities::MutexEntryLock l(m_crit); m_cs.clear();}
    bool popFromCommandStack(void);

    inline curi::settings::variableAccess& evtMgrVars(void) { curi::utilities::MutexEntryLock l(m_crit); return m_evtMgrVars;}

    void testToEvent(InterfaceControlEvent evt, curi::plugins::equipment *eq, curi::utilities::CmutexCtrl &interfaceMutex);
    void deviceTested(int devID, int site, bool retest);
    inline bool haveEquipment(void) { curi::utilities::MutexEntryLock l(m_crit); return m_equipmentEvent.m_inEvent;}
    inline bool evtMappingStatus(bool b) { curi::utilities::MutexEntryLock l(m_crit); m_isMappingPart = b; return m_isMappingPart;}

    inline bool testingAllowed(void) { curi::utilities::MutexEntryLock l(m_crit); return(m_testingAllowed || m_singleShotTest);}
    inline bool singleShotTestStart(void) { curi::utilities::MutexEntryLock l(m_crit); m_singleShotTest = true; return m_singleShotTest;}
    inline bool singleShotTest(void) { curi::utilities::MutexEntryLock l(m_crit); return m_singleShotTest;}
    inline bool singleShotTestComplete(void) { curi::utilities::MutexEntryLock l(m_crit); m_singleShotTest = false; return m_singleShotTest;}
    inline bool autoTestStarted(void) { curi::utilities::MutexEntryLock l(m_crit); return m_autoTestStarted;}
    inline bool autoTestStarted(bool b) { curi::utilities::MutexEntryLock l(m_crit); m_autoTestStarted = b; if (!b) m_autoTestStartCalled = false;return m_autoTestStarted;}
    inline bool autoTestStartCalled(void) { curi::utilities::MutexEntryLock l(m_crit); return m_autoTestStartCalled;}
    inline bool autoTestStartCalled(bool b) { curi::utilities::MutexEntryLock l(m_crit); m_autoTestStartCalled = b; return m_autoTestStartCalled;}

    const commandSequence & getCommandSequence(void) { curi::utilities::MutexEntryLock l(m_crit); return m_emptyCommandSequence;}
    inline commandStack& getCommandStack(void) { return m_cs;}

    bool startupEquipment(curi::plugins::equipment *eq, curi::utilities::CmutexCtrl &interfaceMutex);
    bool shutdownEquipment(curi::plugins::equipment *eq, curi::utilities::CmutexCtrl &interfaceMutex);
    bool endLot(curi::plugins::equipment *eq, curi::utilities::CmutexCtrl &interfaceMutex);
    bool notSupported(const std::string& refID);
    bool datalogUpdate(const std::string& token, const std::string& value);

    bool  updateLotID(const std::string& ID) {
		curi::utilities::MutexEntryLock l(m_crit);
		m_lotEvent.m_eventID = ID;
		try {
            bool b; m_evtMgrVars.set("Lot ID", ID, b);
        }
        catch (...) {};
		return true;
	}

    bool  updateMapID(const std::string& ID) {
		curi::utilities::MutexEntryLock l(m_crit);
		m_mapEvent.m_eventID = ID;
		try {
        	bool b; m_evtMgrVars.set("Map ID", ID, b);
        }
        catch (...) {}
		return true;
	}

    bool  updateMapNumber(int32_t num) {
		curi::utilities::MutexEntryLock l(m_crit);
		m_mapEvent.m_refVal = num;
		return true;
	}

    bool  updateSubLotID(const std::string& ID) {
		curi::utilities::MutexEntryLock l(m_crit);
		m_subLotEvent.m_eventID = ID;
		try {
            bool b; m_evtMgrVars.set("SubLot ID", ID, b);
        }
        catch (...) {};
		return true;
	}

    inline bool registerInterfaceClass(isg::platform_interface::events *interfaceClass) {
		curi::utilities::MutexEntryLock l(m_crit);
		return m_cs.registerInterfaceClass(interfaceClass);
	}

    inline isg::platform_interface::events *getInterface(void) {
		curi::utilities::MutexEntryLock l(m_crit);
		return m_cs.getInterface();
	}

    bool markAlarm(const std::string& alarmRef, bool alarmState);

    bool setSiteController(curi::settings::siteControl *sc) {
		curi::utilities::MutexEntryLock l(m_crit);
		m_siteControl = sc;
		return((NULL == m_siteControl) ? false : true);
	}

    bool currentStateChange(const std::string& changeStr, const std::string& param = std::string(""), bool changed = true, int32_t stateMajorKey = -1, int32_t stateMinorKey = -1);
    bool hookCommand(const std::string& command, const std::string& param1, uint32_t param2, bool param3);

    bool inLot(void) { curi::utilities::MutexEntryLock l(m_crit); return m_lotEvent.m_inEvent;}
    bool inSubLot(void) { curi::utilities::MutexEntryLock l(m_crit); return m_subLotEvent.m_inEvent;}
    bool inMap(void) { curi::utilities::MutexEntryLock l(m_crit); return m_mapEvent.m_inEvent;}
    bool userErrorChange(const std::string& errMsg, int32_t code, const std::string& codeStr, const std::vector<std::string>& options, bool triggerAlarm);
    bool userErrorResponseChange(const std::vector<CURI_LONG>& vLong, const std::vector<std::string>& vString);

	bool createPoll(const std::string& pollReference, const std::string& pollStr, int32_t pollID, std::string& pollReply, uint32_t approxTime_ms) {
		curi::utilities::MutexEntryLock l(m_crit);
		return m_userPolls.setPoll(&m_cs, pollReference, pollStr, pollID, true, pollReply, approxTime_ms);
	}

	bool createPoll(const std::string& pollReference, const std::string& pollStr, int32_t pollID, uint32_t approxTime_ms) {
		curi::utilities::MutexEntryLock l(m_crit);
		std::string ignoreMe("");
		return m_userPolls.setPoll(&m_cs, pollReference, pollStr, pollID, false, ignoreMe, approxTime_ms);
	}

    bool continueLot(const std::string& data, curi::plugins::equipment *eq, curi::utilities::CmutexCtrl &interfaceMutex);
    bool continueSubLot(const std::string& data, curi::plugins::equipment *eq, curi::utilities::CmutexCtrl &interfaceMutex);
    bool continueMap(const std::string& data, curi::plugins::equipment *eq, curi::utilities::CmutexCtrl &interfaceMutex);


	// These 5 have internal mutex's. not using local mutex, can change if needed.
	bool startPoll(const std::string& whichPoll) {
		return m_userPolls.startPoll(whichPoll);
	}

	bool clearPoll(const std::string& whichPoll) {
		return m_userPolls.stopPoll(whichPoll);
	}

	bool deletePoll(const std::string& whichPoll) {
		return m_userPolls.clearPoll(whichPoll);
	}

	pollEvents::pollElement *getPollElement(const std::string& whichPoll, uint32_t wait_ms) {
		return m_userPolls.lockedAccess(whichPoll, wait_ms);
	}

	void releasePollElement(const std::string& whichPoll) {
		m_userPolls.releaseAccess(whichPoll);
	}
};

#endif // _COMMAND_EVENT_MANAGER_HEADER_INCLUDED_ // Picket fence
