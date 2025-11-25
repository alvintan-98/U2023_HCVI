#include "cmos_curi_internal.h"

#include "cmos_curi_interface.h"

// Hooks are loaded on the tester side of the equation.
#include "curi_userHooks.h"

// #define _SHOW_ALL_STACK_

#ifdef _SHOW_ALL_STACK_
#include <iostream>
#endif
#include <iostream>
// #define SHOW_EXTRA_INFO
//----------------------------------------------------------------------------
//
// Internal class management set of commands.
//
//----------------------------------------------------------------------------
// As we cannot chage the class declaration for isg_interface as this would break backwards 
// compatibility, we must create a wrapper class
// that can be used to redirect calls back through the isg_interface.

class CMOS_CURI_API CInternalUserInterfaceWrapper : 
	public isg::platform_interface::CUserInterface,
	public isg::platform_interface::plugins::CPluginError {
		private:
			isg_interface* m_theInterface;
			const std::string m_emptyString;

        public:
			CInternalUserInterfaceWrapper(isg_interface* ik) : m_emptyString("") {m_theInterface = ik; }
			virtual ~CInternalUserInterfaceWrapper() {}


			inline isg::platform_interface::CUserInterface& getUserCtrlRef(void) { return *this; }

			inline std::string& getErrorStringRef(void) { return getErrorStringReference(); }
			inline long& getErrorCodeRef(void)          { return getErrorCodeReference();   }

			// These are the origional CURI interface names.
			bool invoke(const std::string& command) { 
				if (NULL == m_theInterface) return false;
				try {
					return m_theInterface->invoke(command, false);
				} catch (...) {}
				return false;
			}

			bool invoke(const std::string& command, unsigned long site) { 
				if (NULL == m_theInterface) return false;
				try {
					return m_theInterface->invoke(command, site, false);
				} catch (...) {}
				return false;
			}

			bool invoke(const std::string& command, const std::string& param) { 
				if (NULL == m_theInterface) return false;
				try {
					return m_theInterface->invoke(command, param, false);
				} catch (...) {}
				return false;
			}

			bool invoke(const std::string& command, const std::string& param, unsigned long site) { 
				if (NULL == m_theInterface) return false;
				try {
					return m_theInterface->invoke(command, param, site, false);
				} catch (...) {}
				return false;
			}


			bool set(const std::string& token, long value) { 
				if (NULL == m_theInterface) return false;
				try {
					return m_theInterface->set(token, value);
				} catch (...) {}
				return false;
			}

			bool set(const std::string& token, long value, unsigned long site) { 
				if (NULL == m_theInterface) return false;
				try {
					return m_theInterface->set(token, value, site);
				} catch (...) {}
				return false;
			}

			bool set(const std::string& token, const std::string& value) { 
				if (NULL == m_theInterface) return false;
				try {
					return m_theInterface->set(token, value);
				} catch (...) {}
				return false;
			}

			bool set(const std::string& token, const std::string& value, unsigned long site) { 
				if (NULL == m_theInterface) return false;
				try {
					return m_theInterface->set(token, value, site);
				} catch (...) {}
				return false;
			}


			const std::string& get(const std::string& token) { 
				if (NULL == m_theInterface) return m_emptyString;
				try {
					return m_theInterface->get(token);
				} catch (...) {}
				return m_emptyString;
			}

			const std::string& get(const std::string& token, unsigned long site) { 
				if (NULL == m_theInterface) return m_emptyString;
				try {
					return m_theInterface->get(token, site);
				} catch (...) {}
				return m_emptyString;
			}

			bool get(const std::string& token, long& value) { 
				if (NULL == m_theInterface) return false;
				try {
					const std::string& l_tok = m_theInterface->get(token);
					if (1 == sscanf(l_tok.c_str(), "%ld", &value)) return true;
				} catch (...) {}
				return false;
			}

			bool get(const std::string& token, unsigned long site, long& value) { 
				if (NULL == m_theInterface) return false;
				try {
					const std::string& l_tok = m_theInterface->get(token, site);
					if (1 == sscanf(l_tok.c_str(), "%ld", &value)) return true;
				} catch (...) {}
				return false;
			}


			// This function is not declared in the Diamond list, however csc_production_share.h has a function
			// set_xy() that can use it, so we are adding it to the Robot list of available functions.
			bool indexTo(long X, long Y, long site = 0) { return indexToZ(X, Y, 0, site); }

			bool indexToZ(long X, long Y, long Z, long site = 0) { 
				if (NULL == m_theInterface) return false;
				try {
					return m_theInterface->indexToZ(X, Y, Z, site);
				} catch (...) {}
				return false;
			}
			
			bool setDeviceNumber(long value, long site) {
				if (NULL == m_theInterface) return false;
				try {
					return m_theInterface->setDeviceNumber(value, site);
				} catch (...) {}
				return false;
			}

			bool getDeviceNumber(long& value, long site) {
				try {
					return m_theInterface->getDeviceNumber(value, site);
				} catch (...) {}
				return false;
			}


        };



bool isg_interface::m_haveBasicInit = false;

#define VALIDATE_ISG_INTERFACE(onFailReturn) {\
	if (!m_interfaceRegistered) { \
		if (!interfaceKey) return onFailReturn; \
		m_interfaceRegistered = interfaceKey->getEvtMgr().registerInterfaceClass(this); \
		if (!m_interfaceRegistered) return onFailReturn; \
	} \
}

void userTrace(isg_interface& cif, const std::string &funcName, const std::string &fileName, long lineNo, const std::string &funcName2, const std::string &fileName2, long lineNo2);
bool handle_invoke_token(isg_interface& cif, CMOS_CURI_token &t, const std::string &funcName, const std::string &fileName, long lineNo);
bool handle_exception(isg_interface& cif, CMOS_CURI_exception &e, const std::string &funcName, const std::string &fileName, long lineNo);
bool handle_shutdown(isg_interface& cif, CMOS_CURI_shutdown &s, const std::string &funcName, const std::string &fileName, long lineNo);

/////////////// Start hack ////////////////////////////////////
// Hack for the moment, will improve later by moving into settings_library
CURI_LIB_PTR g_hookLib = NULL;
isg::platform_interface::CUserHooks *g_userHooks = NULL;
//std::string g_errorStr("");
//long g_errorCode = 0;
//isg::platform_interface::CUserInterface g_userInterface;

typedef isg::platform_interface::CUserHooks* (PLATFORM_CALLBACK *REGISTER_USER_HOOK_FUNC)(isg::platform_interface::CUserInterface&, std::string&, long&);
typedef bool (PLATFORM_CALLBACK *CLEAR_USER_HOOK_FUNC)(isg::platform_interface::CUserHooks*);

REGISTER_USER_HOOK_FUNC g_regHooks = NULL;
CLEAR_USER_HOOK_FUNC g_deregHooks = NULL;
#if (defined(WIN32) || defined(_WINDOWS)) // Might move to header define

#define _TEST_FILE_EXIST_(f, b) { DWORD dwAttrib = GetFileAttributes(f); b = (((dwAttrib != FILE_ATTRIBUTE_DIRECTORY) && (dwAttrib != 0xffffffff)) ? true : false); }

#define _LOAD_DYNAMIC_LIBRARY_		LoadLibrary
#define _GET_DYNAMIC_LIB_FUNCTION_	GetProcAddress
#define _UNLOAD_DYNAMIC_LIBRARY_	FreeLibrary

#else

#include <dlfcn.h>
#include <sys/stat.h>
#define _TEST_FILE_EXIST_(f, b) { struct stat lbuf;  b = (stat(f, &lbuf) ? false : true); } 

#define _LOAD_DYNAMIC_LIBRARY_(n)	dlopen(n, RTLD_LOCAL | RTLD_LAZY)
#define _GET_DYNAMIC_LIB_FUNCTION_	dlsym
#define _UNLOAD_DYNAMIC_LIBRARY_	dlclose


#endif

/////////////// End hack ////////////////////////////////////

isg_interface::isg_interface()
{
	m_interfaceRegistered = false;
	// todo, add callbacks on events.
	try {
		interfaceKey = new isgInterfaceEntryKey();
	}
	catch (...) {
		interfaceKey = NULL;
                return;
	}
	try { // Turn off loading of default here, we will add one more step after.
		interfaceKey->postCreateInit();
	} catch (...) { delete interfaceKey; interfaceKey = NULL; return; }

	try {
		prepForHooks();
	} catch (...) {}

	if (!m_haveBasicInit) m_haveBasicInit = invoke(std::string("init"), std::string("reset all"));
}

void isg_interface::prepForHooks(void)
{
	// Setup the user hooks subsystem. Very simple at the mooment as we just want to
	// solve the serial number issue.


	// May move m_private down into curi to allow for non-void declarations.
	m_private = (void *) new CInternalUserInterfaceWrapper(this);
	if (NULL == m_private) return;

	if (g_hookLib == NULL) {
			g_deregHooks = NULL;
			g_userHooks = NULL;
			g_regHooks = NULL;
			const std::string& l_prodHookLib = isg_interface::get("Diamond Production Hooks:Library");
		
			if (isg_interface::get("Diamond Production Hooks:Library:Loaded").compare("true") != 0) {
			if (NULL != (g_hookLib = _LOAD_DYNAMIC_LIBRARY_(l_prodHookLib.c_str()))) {
				g_regHooks = (REGISTER_USER_HOOK_FUNC) _GET_DYNAMIC_LIB_FUNCTION_(g_hookLib, "register_user_hooks");
				bool l_libAttached = false;
				if (NULL != g_regHooks) {  // Found registry function, so do lookups.
					CInternalUserInterfaceWrapper *l_wrap = (CInternalUserInterfaceWrapper *)(m_private);
					g_userHooks = g_regHooks(
										l_wrap->getUserCtrlRef(),
										l_wrap->getErrorStringRef(),
										l_wrap->getErrorCodeRef()
										);
					if (NULL == g_userHooks) {
						l_wrap->getErrorStringRef() = "Failed to load " +  l_prodHookLib + ", Function register_user_hooks() did not return a valid hook class";
						l_wrap->getErrorCodeRef() = 100; // Positives are warnings.
					}
					else {
						l_libAttached = true;
						g_deregHooks = (CLEAR_USER_HOOK_FUNC) _GET_DYNAMIC_LIB_FUNCTION_(g_hookLib, "deregister_user_hooks");
						if (NULL == g_deregHooks) {
							l_wrap->getErrorStringRef() = "Failed to load " +  l_prodHookLib + ", Function deregister_user_hooks(), this can cause memory leaks on exit/class destruction";
							l_wrap->getErrorCodeRef() = 101; // Positives are warnings.
						}
					}
				}
				if (l_libAttached) {
					set("Diamond Production Hooks:Library:Loaded", "true");
				}
				else {
					_UNLOAD_DYNAMIC_LIBRARY_(g_hookLib);
					set("Diamond Production Hooks:Library:Loaded", "false");
				}
			}
// else std::cerr << "Library load failed because: " << dlerror() << std::endl;
		}


	}

}



isg_interface::~isg_interface()
{
	// todo, add callbacks on events.
	if (interfaceKey) {
		delete interfaceKey;
		interfaceKey = NULL;
		m_haveBasicInit = false;
		m_interfaceRegistered = false;

		if ((g_hookLib) && (g_deregHooks != NULL) && (g_userHooks != NULL)) { 
			try { 
				g_deregHooks(g_userHooks);
			} catch (...) {}
			_UNLOAD_DYNAMIC_LIBRARY_(g_hookLib);
			g_hookLib = NULL;
			g_deregHooks = NULL;
			g_userHooks = NULL;
			g_regHooks = NULL;
		}
	}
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

void userTrace(isg_interface& cif, const std::string &funcName, const std::string &fileName, long lineNo, const std::string &funcName2, const std::string &fileName2, long lineNo2)
{
//	static char thisFunc[] = "void isg_interface::userTrace(const std::string& funcName, const std::string& fileName, long lineNo, const std::string& funcName2, const std::string& fileName2, long lineNo2)";
	// show data if enabled. Will change this to a stack operation later.

//	std::cout << "    " << funcName << " : " << fileName << " : " << lineNo << std::endl;
//	std::cout << "        " << funcName2 << " : " << fileName2 << " : " << lineNo2 << std::endl;
}

bool handle_invoke_token(isg_interface& cif, CMOS_CURI_token &t, const std::string &funcName, const std::string &fileName, long lineNo)
{
//	static char thisFunc[] = "bool isg_interface::handle_invoke_token(CMOS_CURI_token &t, const std::string& funcName, const std::string& fileName, long lineNo)";
	userTrace(cif, "handle_invoke_token", __FILE__, __LINE__, funcName, fileName, lineNo);
	// todo, add callbacks on events.

//	std::cout << "Have an invoke token..." << std::endl;

	return true;
}

bool handle_exception(isg_interface& cif, CMOS_CURI_exception &e, const std::string &funcName, const std::string &fileName, long lineNo)
{
//	static char thisFunc[] = "bool isg_interface::handle_exception(CMOS_CURI_exception &e, const std::string& funcName, const std::string& fileName, long lineNo)";
	userTrace(cif, "handle_exception", __FILE__, __LINE__, funcName, fileName, lineNo);
	// todo, add callbacks on events.

	if (e.isFatal()) return false; // Get out of here, may want to print some data saying what went wrong

	if (e.type() == NEW_TOKEN) {
		cif.datalogUpdate(e.site(), e.usrMsg(), (e.site() < 0 ? cif.get(e.usrMsg()) : cif.get(e.usrMsg(), e.site())), true);
	}

	return true;
}

bool handle_shutdown(isg_interface& cif, CMOS_CURI_shutdown &s, const std::string &funcName, const std::string &fileName, long lineNo)
{
//	static char thisFunc[] = "bool isg_interface::handle_shutdown(CMOS_CURI_shutdown &s, const std::string& funcName, const std::string& fileName, long lineNo)";
	userTrace(cif, "handle_shutdown", __FILE__, __LINE__, funcName, fileName, lineNo);
	// todo, add callbacks on events.

	return false;
}


//-----------------------------------------------------------------------------------
//
// private set of commands.
//
//-----------------------------------------------------------------------------------


bool isg_interface::processCommandStack(const std::string &funcName, const std::string &fileName, long lineNo)
{

	userTrace(*this, "processCommandStack", __FILE__, __LINE__, funcName, fileName, lineNo);

	if (!m_haveBasicInit) return true; 

//	if (!interfaceKey->accessCommandStack()) return true; // we are already accessing the stack
//	commandEventManager::commandStack& l_cmdStack = interfaceKey->getCommandStack();
	bool wouldBlock = false;

	commandEventManager& l_evtMgr = interfaceKey->getEvtMgr();
	commandEventManager::commandStack& l_cmdStack = l_evtMgr.getCommandStack(wouldBlock);

	if (wouldBlock) return true;

	long mapNo = 0;
	std::string evtStr;
	bool retVal = true;

	try {
		while (!l_cmdStack.isEmpty()) {
			invokeReturn& ivkRet = l_cmdStack.peek_front();
			switch (ivkRet.evt()) {
			case DATALOG_UPDATE :
#ifdef _SHOW_ALL_STACK_
std::cout << "STACK: datalog update" << std::endl;
#endif
	// GIL MUST IMPLEMENT!!!			// evtStr = iter->cmdResponse();
				// lotStart(evtStr, iter->timeStamp(), iter->runTime());
				break;
			case STARTUP_EQUIPMENT :
#ifdef _SHOW_ALL_STACK_
std::cout << "STACK: Startup Equipment" << std::endl;
#endif
				try {
					std::string tmpFix(ivkRet.cmdResponse());
					equipmentStatusChange(tmpFix, true, interfaceKey->isMapping(), ivkRet.timeStamp(), ivkRet.runTime());
				} catch (...) {}
				// Now try the user hook interface.
				try {
					if (g_userHooks != NULL) {
						std::string tmpFix(ivkRet.cmdResponse());
						g_userHooks->equipmentStatusChange(tmpFix, true, interfaceKey->isMapping(), ivkRet.timeStamp(), ivkRet.runTime());
					}
				} catch (...) {}
				break;
			case SHUTDOWN_EQUIPMENT :
#ifdef _SHOW_ALL_STACK_
std::cout << "STACK: Shutdown Equipment" << std::endl;
#endif
				try {
					std::string tmpFix(ivkRet.cmdResponse());
					equipmentStatusChange(tmpFix, false, interfaceKey->isMapping(), ivkRet.timeStamp(), ivkRet.runTime());
				} catch (...) {}
				try {
					if (g_userHooks != NULL) {
						std::string tmpFix(ivkRet.cmdResponse());
						g_userHooks->equipmentStatusChange(tmpFix, false, interfaceKey->isMapping(), ivkRet.timeStamp(), ivkRet.runTime());
					}
				} catch (...) {}
				break;
			case START_LOT :
#ifdef _SHOW_ALL_STACK_
std::cout << "STACK: Start Lot" << std::endl;
#endif
				evtStr = ivkRet.cmdResponse();
				try { // Let the user hook have first try.
					if (g_userHooks != NULL) {
						std::string tmpFix(ivkRet.cmdResponse());
						bool b = g_userHooks->lotStart(evtStr, ivkRet.timeStamp(), ivkRet.runTime());
						// Need to check b to see if lotStart is aborted.
						if (!b) {}
					}
				} catch (...) {}

				try {
					lotStart(evtStr, ivkRet.timeStamp(), ivkRet.runTime());
				} catch (...) {}
				if (evtStr != ivkRet.cmdResponse()) { // User changed it
					l_evtMgr.updateLotID(evtStr);
//					interfaceKey->updateLotID(evtStr);
				}
				break;
			case START_MAP : 
#ifdef _SHOW_ALL_STACK_
std::cout << "STACK: Start Map" << std::endl;
#endif
				evtStr = ivkRet.cmdResponse();
				mapNo = ivkRet.referenceNumber();
				try { // Let the user hook have first try.
					if (g_userHooks != NULL) {
						std::string tmpFix(ivkRet.cmdResponse());
						bool b = g_userHooks->mapStart(evtStr, mapNo, ivkRet.timeStamp(), ivkRet.runTime());
						// Need to check b to see if lotStart is aborted.
						if (!b) {}
					}
				} catch (...) {}
				try {
					mapStart(evtStr, mapNo, ivkRet.timeStamp(), ivkRet.runTime());
				} catch (...) {}
				if (evtStr != ivkRet.cmdResponse()) { // User changed it
					l_evtMgr.updateMapID(evtStr);
//					interfaceKey->updateMapID(evtStr);
				}
				if (mapNo != ivkRet.referenceNumber()) { // User changed it
					l_evtMgr.updateMapNumber(mapNo);
//					interfaceKey->updateMapNumber(mapNo);
				}
				break;
			case START_SUB_LOT : 
#ifdef _SHOW_ALL_STACK_
std::cout << "STACK: Start sub lot" << std::endl;
#endif
				evtStr = ivkRet.cmdResponse();
				try { // Let the user hook have first try.
					if (g_userHooks != NULL) {
						std::string tmpFix(ivkRet.cmdResponse());
						bool b = g_userHooks->subLotStart(evtStr, ivkRet.timeStamp(), ivkRet.runTime());
						// Need to check b to see if lotStart is aborted.
						if (!b) {}
					}
				} catch (...) {}
				try {
					subLotStart(evtStr, ivkRet.timeStamp(), ivkRet.runTime());
				} catch (...) {}
				if (evtStr != ivkRet.cmdResponse()) { // User changed it
					l_evtMgr.updateSubLotID(evtStr);
//					interfaceKey->updateSubLotID(evtStr);
				}
				break;
			case END_SUB_LOT : 
#ifdef _SHOW_ALL_STACK_
std::cout << "STACK: End sub lot" << std::endl;
#endif
				try {
					subLotEnd(ivkRet.cmdResponse(), ivkRet.timeStamp(), ivkRet.runTime());
				} catch (...) {}
				try { // User hook gets this after the system
					if (g_userHooks != NULL) {
						bool b = g_userHooks->subLotEnd(ivkRet.cmdResponse(), ivkRet.timeStamp(), ivkRet.runTime());
						// Need to check b to see if lotStart is aborted.
						if (!b) {}
					}
				} catch (...) {}
				break;
			case END_MAP : 
#ifdef _SHOW_ALL_STACK_
std::cout << "STACK: End map" << std::endl;
#endif
				try {
					mapEnd(ivkRet.cmdResponse(), ivkRet.referenceNumber(), ivkRet.timeStamp(), ivkRet.runTime());
				} catch (...) {}
				try { // User hook gets this after the system
					if (g_userHooks != NULL) {
						bool b = g_userHooks->mapEnd(ivkRet.cmdResponse(), ivkRet.referenceNumber(), ivkRet.timeStamp(), ivkRet.runTime());
						// Need to check b to see if lotStart is aborted.
						if (!b) {}
					}
				} catch (...) {}
				break;
			case END_LOT : 
#ifdef _SHOW_ALL_STACK_
std::cout << "STACK: end lot" << std::endl;
#endif
				try {
					lotEnd(ivkRet.cmdResponse(), ivkRet.timeStamp(), ivkRet.runTime());
				} catch (...) {}
				try { // User hook gets this after the system
					if (g_userHooks != NULL) {
						bool b = g_userHooks->lotEnd(ivkRet.cmdResponse(), ivkRet.timeStamp(), ivkRet.runTime());
						// Need to check b to see if lotStart is aborted.
						if (!b) {}
					}
				} catch (...) {}
				break;
			case NOT_SUPPORTED : 
#ifdef _SHOW_ALL_STACK_
std::cout << "STACK: not supported" << std::endl;
#endif
				retVal = false; 
				break;
			case ALARM_ON : 
				{ // We must sub-function to allow reference variable to be used in a case statement.
					// Find the alarm:
					curi::settings::alarmEntry& ae = interfaceKey->alarmControl().getAlarmEntry(ivkRet.cmd());
					try {
						onAlarm(ae.systemAlarm(), ae.criticalAlarm(), ivkRet.cmd(), ae.token(), ae.alarmID(), ae.param(), ae.alarmTimer().getStartTime());
					} catch (...) {}

					if (_STRNICMP_("clear", ae.param().c_str()) == 0) {
						// do the clear alarm logic
						interfaceKey->alarmControl().clearAlarm(ivkRet.cmd());
						try { interfaceKey->set(ivkRet.cmd(), ""); } catch (...) {}
					}
					else {
						if (_STRNICMP_("ignore", ae.param().c_str()) == 0) ae.criticalAlarm(false); // Let it switch over to a warning.
						// Now set the variable with the responce for future lookups.
						try { 
							if (ae.systemAlarm()) ae.setEquipAlarm();
							interfaceKey->set(ivkRet.cmd(), ae.param()); 

						} catch (...) {}
					}


				}

				break;
			case ALARM_OFF : 
				{ // We must sub-function to allow reference variable to be used in a case statement.
					// Find the alarm:
					curi::settings::alarmEntry& ae = interfaceKey->alarmControl().getAlarmEntry(ivkRet.cmd());
					try {
						if (clearAlarm(ivkRet.cmd())) {
							// Equip alarms are handled in a different location.
							if (ae.systemAlarm()) ae.clearEquipAlarm();
							interfaceKey->alarmControl().deleteAlarm(ivkRet.cmd());
						}
					} catch (...) {}
				}
				break;

			case MODIFY_SITES_READY:
				// This can only call into user hooks at the moment, will update for calls into
				// tester OS once the tester OS has been verified to be safe to recieve this trigger.
				try { // User hook gets this after the system
					if (g_userHooks != NULL) {
#if 0
						const std::vector<long>& l_validateSites = interfaceKey->siteControl().getSitesAvailableForTestVector();
						std::vector<bool>& l_testDut = interfaceKey->siteControl().getSitesAvailableForTestVector();
						std::vector<bool>& l_binDut = interfaceKey->siteControl().getSitesAvailableForTestVector();
#else
						// Just creating trigger point at the moment.
						std::vector<long> l_validateSites;
						long vSize = interfaceKey->siteControl().getModifiableSitesForTest(l_validateSites);
						std::vector<bool> l_testDut; l_testDut.resize(vSize, true);
						std::vector<bool> l_binDut; l_binDut.resize(vSize, true);
#endif
						g_userHooks->modifySitesReady(l_validateSites, l_testDut, l_binDut);
						
//						bool b = g_userHooks->modifySitesReady();
						// Need to check b to see if lotStart is aborted.
					}
				} catch (...) {}
				try { // Outside the above so any errors still let this be called.
					interfaceKey->siteControl().clearModifyFlag();
				} catch (...) {}
//				bool modifySitesReady(const std::vector<long> &siteReadyList, std::vector<bool> &testDut, std::vector<bool> &binDut);
				break;
			default:
#ifdef _SHOW_ALL_STACK_
std::cout << "STACK: default" << std::endl;
#endif
				break;
			}
			l_cmdStack.pop_front();
		}

	}
	catch (isg::platform_interface::eventContinueException& e) {
		if (!e.critical()) l_cmdStack.pop_front();
#ifdef _SHOW_ALL_STACK_
std::cout << "STACK : Tester threw inherited exception" << std::endl;
#endif
		l_evtMgr.releaseCommandStack();
//		interfaceKey->releaseCommandStack();
		throw;
	}
	catch (...) {
#ifdef _SHOW_ALL_STACK_
std::cout << "STACK : Tester threw unknown exception" << std::endl;
#endif
// just pop as diamond is throwing legal exceptions....
		l_cmdStack.pop_front();
		l_evtMgr.releaseCommandStack();
//		interfaceKey->releaseCommandStack();
		throw;
	}

	l_evtMgr.releaseCommandStack();
//	interfaceKey->releaseCommandStack();
	return retVal;
}


//-----------------------------------------------------------------------------------
//
// public Invoke set of commands.
//
//-----------------------------------------------------------------------------------



bool isg_interface::invoke(const std::string &token, bool background)
{
	VALIDATE_ISG_INTERFACE(false);
	Lock theInterface(interfaceKey->interfaceAccess());

	static char thisFunc[] = "bool isg_interface::invoke(const std::string& token)";
	try {
		bool ivkStatus = true;
		interfaceKey->invoke(ivkStatus, token);
		bool ok = processCommandStack(thisFunc, __FILE__, __LINE__);
		if (ok) return ivkStatus;
		else return false;
	}
	catch (CMOS_CURI_token &t) {
		return handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception &e) {
		if (handle_exception(*this, e, thisFunc, __FILE__, __LINE__)) processCommandStack(thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown &s) {
		return handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
//	catch (...) {return false; } // Should never get here... will review later.
	return false;
}


bool isg_interface::invoke(const std::string &token, long site, bool background)
{
	VALIDATE_ISG_INTERFACE(false);
	Lock theInterface(interfaceKey->interfaceAccess());

	static char thisFunc[] = "bool isg_interface::invoke(const std::string& token, long site)";
	try {
		bool ivkStatus = true;
		interfaceKey->invoke(ivkStatus, token, site);
		bool ok = processCommandStack(thisFunc, __FILE__, __LINE__);
		if (ok) return ivkStatus;
		else return false;
	}
	catch (CMOS_CURI_token &t) {
		return handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception &e) {
		if (handle_exception(*this, e, thisFunc, __FILE__, __LINE__)) processCommandStack(thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown &s) {
		return handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
//	catch (...) { return false; } // Should never get here... will review later.
	return false;
}

bool isg_interface::invoke(const std::string &token, const std::string &param, bool background)
{
	VALIDATE_ISG_INTERFACE(false);
	Lock theInterface(interfaceKey->interfaceAccess());

	static char thisFunc[] = "bool isg_interface::invoke(const std::string& token, const std::string& param)";
	try {
		bool ivkStatus = true;
		interfaceKey->invoke(ivkStatus, token, param);
		bool ok = processCommandStack(thisFunc, __FILE__, __LINE__);
		if (ok) return ivkStatus;
		else return false;
	}
	catch (CMOS_CURI_token &t) {
		return handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception &e) {
		if (handle_exception(*this, e, thisFunc, __FILE__, __LINE__)) processCommandStack(thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown &s) {
		return handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
//	catch (...) { return false; } // Should never get here... will review later.
	return false;
}

bool isg_interface::invoke(const std::string &token, const std::string &param, long site, bool background)
{
	VALIDATE_ISG_INTERFACE(false);
	Lock theInterface(interfaceKey->interfaceAccess());

	static char thisFunc[] = "bool isg_interface::invoke(const std::string& token, const std::string& param, long site)";
	try {
		bool ivkStatus = true;
		interfaceKey->invoke(ivkStatus, token, param, site);
		bool ok = processCommandStack(thisFunc, __FILE__, __LINE__);
		if (ok) return ivkStatus;
		else return false;
	}
	catch (CMOS_CURI_token &t) {
		return handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception &e) {
		if (handle_exception(*this, e, thisFunc, __FILE__, __LINE__)) processCommandStack(thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown &s) {
		return handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
//	catch (...) { return false; } // Should never get here... will review later.
	return false;
}

bool isg_interface::invoke(const std::string &token, const i2iMap & siteMap, bool background)
{
	VALIDATE_ISG_INTERFACE(false);
	Lock theInterface(interfaceKey->interfaceAccess());

	static char thisFunc[] = "bool isg_interface::invoke(const std::string& token, const i2iMap & siteMap)";
	try {
		bool ivkStatus = true;
		interfaceKey->invoke(ivkStatus, token, siteMap);
		bool ok = processCommandStack(thisFunc, __FILE__, __LINE__);
		if (ok) return ivkStatus;
		else return false;
	}
	catch (CMOS_CURI_token &t) {
		return handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception &e) {
		if (handle_exception(*this, e, thisFunc, __FILE__, __LINE__)) processCommandStack(thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown &s) {
		return handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
//	catch (...) { return false; } // Should never get here... will review later.
	return false;
}

bool isg_interface::invoke(const std::string &token, const std::string &param, const i2iMap & siteMap, bool background)
{
	VALIDATE_ISG_INTERFACE(false);
	Lock theInterface(interfaceKey->interfaceAccess());

	static char thisFunc[] = "bool isg_interface::invoke(const std::string& token, const std::string& param, const i2iMap & siteMap)";
	try {
		bool ivkStatus = true;
		interfaceKey->invoke(ivkStatus, token, param, siteMap);
		bool ok = processCommandStack(thisFunc, __FILE__, __LINE__);
		if (ok) return ivkStatus;
		else return false;
	}
	catch (CMOS_CURI_token &t) {
		return handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception &e) {
		if (handle_exception(*this, e, thisFunc, __FILE__, __LINE__)) processCommandStack(thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown &s) {
		return handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
//	catch (...) { return false; } // Should never get here... will review later.
	return false;
}

//-----------------------------------------------------------------------------------
//
// public device test loop set of commands.
//
//-----------------------------------------------------------------------------------

i2iMap sitesReady;

const i2iMap& isg_interface::getSitesReady(void)
{
	sitesReady.clear();
	VALIDATE_ISG_INTERFACE(sitesReady);
	Lock theInterface(interfaceKey->interfaceAccess());

	static char thisFunc[] = "const i2iMap& isg_interface::getSitesReady(void)";


	try {
		bool b = interfaceKey->prepSitesReady();
		processCommandStack(thisFunc, __FILE__, __LINE__);
		// The above command stack processing may modify the sites ready list.
		if (b) return interfaceKey->getSitesReadyForTest();
	}
	catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception &e) {
		if (handle_exception(*this, e, thisFunc, __FILE__, __LINE__)) processCommandStack(thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
//	catch (...) { return sitesReady; } // Should never get here... will review later.
	return sitesReady; // Always an empty list.
}

const i2iMap& isg_interface::getSitesTesting(void)
{
	sitesReady.clear();
	VALIDATE_ISG_INTERFACE(sitesReady);
	Lock theInterface(interfaceKey->interfaceAccess());

	static char thisFunc[] = "const i2iMap& isg_interface::getSitesTesting(void)";
	static const i2iMap badArray;

	try {
		const i2iMap& st = interfaceKey->getSitesTesting();
		processCommandStack(thisFunc, __FILE__, __LINE__);
		return st;
	}
	catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception &e) {
		if (handle_exception(*this, e, thisFunc, __FILE__, __LINE__)) processCommandStack(thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
//	catch (...) { return badArray; } // Should never get here... will review later.
	return badArray;
}

bool isg_interface::testingSites(const i2iMap &siteMap)
{
	VALIDATE_ISG_INTERFACE(false);
	Lock theInterface(interfaceKey->interfaceAccess());

	static char thisFunc[] = "bool isg_interface::testingSites(const i2iMap &siteMap)";
	try {
		interfaceKey->testingSites(siteMap);
		bool ok = processCommandStack(thisFunc, __FILE__, __LINE__);
		return ok;
	}
	catch (CMOS_CURI_token &t) {
		return handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception &e) {
		if (handle_exception(*this, e, thisFunc, __FILE__, __LINE__)) processCommandStack(thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown &s) {
		return handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
//	catch (...) { return false; } // Should never get here... will review later.
	return false;
}

bool isg_interface::testingSite(long site, long serialNumber)
{
	VALIDATE_ISG_INTERFACE(false);
	Lock theInterface(interfaceKey->interfaceAccess());

	static char thisFunc[] = "bool isg_interface::testingSite(long site, long serialNumber)";
	try {
		interfaceKey->testingSite(site, serialNumber);
		bool ok = processCommandStack(thisFunc, __FILE__, __LINE__);
		return ok;
	}
	catch (CMOS_CURI_token &t) {
		return handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception &e) {
		if (handle_exception(*this, e, thisFunc, __FILE__, __LINE__)) processCommandStack(thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown &s) {
		return handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
//	catch (...) { return false; } // Should never get here... will review later.
	return false;
}

bool isg_interface::setEndTest(const binInfoArray &bins)
{
	VALIDATE_ISG_INTERFACE(false);
	Lock theInterface(interfaceKey->interfaceAccess());

	static char thisFunc[] = "bool isg_interface::setEndTest(const binInfoArray &bins)";
	try {
		interfaceKey->setEndTest(bins);
		bool ok = processCommandStack(thisFunc, __FILE__, __LINE__);
		return ok;
	}
	catch (CMOS_CURI_token &t) {
		return handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception &e) {
		if (handle_exception(*this, e, thisFunc, __FILE__, __LINE__)) processCommandStack(thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown &s) {
		return handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
//	catch (...) { return false; } // Should never get here... will review later.
	return false;
}


bool isg_interface::setEndTest(long site, endTestStatus status, long softBin, long hardBin, bool retest, const std::string &softBinID, const std::string &hardBinID)
{
	VALIDATE_ISG_INTERFACE(false);
	Lock theInterface(interfaceKey->interfaceAccess());

	static char thisFunc[] = "bool isg_interface::setEndTest(long site, long status, long softBin, long hardBin, bool retest, const std::string &softBinID, const std::string &hardBinID)";

	try {
		interfaceKey->setEndTest(site, status, softBin, hardBin, retest, softBinID, hardBinID);
		bool ok = processCommandStack(thisFunc, __FILE__, __LINE__);
		return ok;
	}
	catch (CMOS_CURI_token &t) {
		return handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception &e) {
		if (handle_exception(*this, e, thisFunc, __FILE__, __LINE__)) processCommandStack(thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown &s) {
		return handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
//	catch (...) { return false; } // Should never get here... will review later.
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
	Lock theInterface(interfaceKey->interfaceAccess());

	static char thisFunc[] = "const mapInfoArray& isg_interface::getMapCoOrdinates(const i2iMap &siteMap)";
	try {
		const mapInfoArray& mia = interfaceKey->getMapCoOrdinates(siteMap);
		processCommandStack(thisFunc, __FILE__, __LINE__);
		return mia;
	}
	catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception &e) {
		if (handle_exception(*this, e, thisFunc, __FILE__, __LINE__)) processCommandStack(thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
//	catch (...) { return badArray; } // Should never get here... will review later.

	return badArray;
}


const mapInfoArray& isg_interface::getTestingMapCoOrdinates(void)
{
	static const mapInfoArray badArray;
	VALIDATE_ISG_INTERFACE(badArray);
	Lock theInterface(interfaceKey->interfaceAccess());

	static char thisFunc[] = "const mapInfoArray& isg_interface::getTestingMapCoOrdinates(void)";
	try {
		const mapInfoArray& mia = interfaceKey->getMapCoOrdinates(interfaceKey->getSitesTesting());
		processCommandStack(thisFunc, __FILE__, __LINE__);
		return mia;
	}
	catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception &e) {
		if (handle_exception(*this, e, thisFunc, __FILE__, __LINE__)) processCommandStack(thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
//	catch (...) { return badArray; } // Should never get here... will review later.

	return badArray;
}


bool isg_interface::getMapCoOrdinates(long site, long &X, long &Y, long &Z)
{
	VALIDATE_ISG_INTERFACE(false);
	Lock theInterface(interfaceKey->interfaceAccess());

	static char thisFunc[] = "bool isg_interface::getMapCoOrdinates(long site, long &X, long &Y, long &Z)";
	try {
		bool ret = interfaceKey->getMapCoOrdinates(site, X, Y, Z);
		bool ok = processCommandStack(thisFunc, __FILE__, __LINE__);
		return (ret && ok);
	}
	catch (CMOS_CURI_token &t) {
		return handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception &e) {
		if (handle_exception(*this, e, thisFunc, __FILE__, __LINE__)) processCommandStack(thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown &s) {
		return handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
//	catch (...) { return false; } // Should never get here... will review later.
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
	Lock theInterface(interfaceKey->interfaceAccess());

	static char thisFunc[] = "bool isg_interface::setTesterSiteInfo(const siteInfoArray &info)";
	try {
		bool ret = interfaceKey->setTesterSiteInfo(info);
		bool ok = processCommandStack(thisFunc, __FILE__, __LINE__);
		return (ret && ok);
	}
	catch (CMOS_CURI_token &t) {
		return handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception &e) {
		if (handle_exception(*this, e, thisFunc, __FILE__, __LINE__)) processCommandStack(thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown &s) {
		return handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
//	catch (...) { return false; } // Should never get here... will review later.
	return true;
}

bool isg_interface::setNumTesterSites(long numSites)
{
	VALIDATE_ISG_INTERFACE(false);
	Lock theInterface(interfaceKey->interfaceAccess());

	static char thisFunc[] = "bool isg_interface::setNumTesterSites(long numSites)";

	siteInfoArray info;
	int i;

	for (i = 0; i < numSites; i++) {
		siteInfo si(i, 0, i, 0);
		info.push_back(si);
	}

	try {
		bool ret = interfaceKey->setTesterSiteInfo(info);
		bool ok = processCommandStack(thisFunc, __FILE__, __LINE__);
		return (ret && ok);
	}
	catch (CMOS_CURI_token &t) {
		return handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception &e) {
		if (handle_exception(*this, e, thisFunc, __FILE__, __LINE__)) processCommandStack(thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown &s) {
		return handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
	catch (...) {throw;}

	info.clear();

	return false;
}


const siteInfoArray& isg_interface::getTesterSiteInfo(const i2iMap &siteMap)
{
	static const siteInfoArray badArray;
	VALIDATE_ISG_INTERFACE(badArray);
	Lock theInterface(interfaceKey->interfaceAccess());

	static char thisFunc[] = "const siteInfoArray& isg_interface::getTesterSiteInfo(const i2iMap &siteMap)";

	try {
		const siteInfoArray& sia = interfaceKey->getTesterSiteInfo(siteMap);
		bool ok = processCommandStack(thisFunc, __FILE__, __LINE__);
		if (ok) return sia;
                return badArray;
	}
	catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception &e) {
		if (handle_exception(*this, e, thisFunc, __FILE__, __LINE__)) processCommandStack(thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
//	catch (...) { return badArray; } // Should never get here... will review later.


	return badArray;
}


const siteInfoArray& isg_interface::getSiteInfo(void)
{
	static const siteInfoArray badArray;
	VALIDATE_ISG_INTERFACE(badArray);
	Lock theInterface(interfaceKey->interfaceAccess());

	static char thisFunc[] = "const siteInfoArray& isg_interface::getSiteInfo(void)";

	try {
		const siteInfoArray& sia = interfaceKey->getSiteInfo();
		bool ok = processCommandStack(thisFunc, __FILE__, __LINE__);
		if (ok) return sia;
                return badArray;
	}
	catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception &e) {
		if (handle_exception(*this, e, thisFunc, __FILE__, __LINE__)) processCommandStack(thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
 //   catch (...) { return badArray; } // Should never get here... will review later.

	return badArray;
}


const siteInfoArray& isg_interface::getSiteInfo(const i2iMap &siteMap)
{
	static const siteInfoArray badArray;
	VALIDATE_ISG_INTERFACE(badArray);
	Lock theInterface(interfaceKey->interfaceAccess());

	static char thisFunc[] = "const siteInfoArray& isg_interface::getSiteInfo(const i2iMap &siteMap)";

	try {
		const siteInfoArray& sia = interfaceKey->getSiteInfo(siteMap);
		bool ok = processCommandStack(thisFunc, __FILE__, __LINE__);
		if (ok) return sia;
                return badArray;
	}
	catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception &e) {
		if (handle_exception(*this, e, thisFunc, __FILE__, __LINE__)) processCommandStack(thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
//	catch (...) { return badArray; } // Should never get here... will review later.

	return badArray;
}

long isg_interface::getEquipmentSitesSupported(void)
{
	VALIDATE_ISG_INTERFACE(0);
	Lock theInterface(interfaceKey->interfaceAccess());

	static char thisFunc[] = "long isg_interface::getEquipmentSitesSupported(void)";

	try {
		long equipSites = interfaceKey->getEquipmentSitesSupported();
		bool ok = processCommandStack(thisFunc, __FILE__, __LINE__);
		if (!ok) return 0;
		return equipSites;
	}
	catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception &e) {
		if (handle_exception(*this, e, thisFunc, __FILE__, __LINE__)) processCommandStack(thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
//	catch (...) { return 0; } // Should never get here... will review later.

	return 0;
}


//-----------------------------------------------------------------------------------
//
// public set token group of commands.
//
//-----------------------------------------------------------------------------------


bool isg_interface::set(const std::string &token, long value)
{
	VALIDATE_ISG_INTERFACE(false);
	Lock theInterface(interfaceKey->interfaceAccess());

	static char thisFunc[] = "bool isg_interface::set(bool isg_interface::set(const std::string& token, long value)";
	try {
		interfaceKey->set(token, value);
		bool ok = processCommandStack(thisFunc, __FILE__, __LINE__);
		return ok;
	}
	catch (CMOS_CURI_token &t) {
		return handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception &e) {
		if (handle_exception(*this, e, thisFunc, __FILE__, __LINE__)) return processCommandStack(thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown &s) {
		return handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
//	catch (...) { return false; } // Should never get here... will review later.

	return false;
}

bool isg_interface::set(const std::string &token, long value, long site)
{
	VALIDATE_ISG_INTERFACE(false);
	Lock theInterface(interfaceKey->interfaceAccess());

	static char thisFunc[] = "bool isg_interface::set(const std::string& token, long value, long site)";
	try {
		interfaceKey->set(token, value, site);
		bool ok = processCommandStack(thisFunc, __FILE__, __LINE__);
		return ok;
	}
	catch (CMOS_CURI_token &t) {
		return handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception &e) {
		if (handle_exception(*this, e, thisFunc, __FILE__, __LINE__)) return processCommandStack(thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown &s) {
		return handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
//	catch (...) { return false; } // Should never get here... will review later.

	return true;
}

bool isg_interface::set(const std::string &token, long value, const i2iMap & siteMap)
{
	VALIDATE_ISG_INTERFACE(false);
	Lock theInterface(interfaceKey->interfaceAccess());

	static char thisFunc[] = "bool isg_interface::set(const std::string& token, long value, const i2iMap & siteMap)";
	try {
		interfaceKey->set(token, value, siteMap);
		bool ok = processCommandStack(thisFunc, __FILE__, __LINE__);
		return ok;
	}
	catch (CMOS_CURI_token &t) {
		return handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception &e) {
		if (handle_exception(*this, e, thisFunc, __FILE__, __LINE__)) return processCommandStack(thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown &s) {
		return handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
//	catch (...) { return false; } // Should never get here... will review later.

	return true;
}

bool isg_interface::set(const std::string &token, const std::string &value)
{
	VALIDATE_ISG_INTERFACE(false);
	Lock theInterface(interfaceKey->interfaceAccess());

	static char thisFunc[] = "bool isg_interface::set(const std::string& token, const std::string&  value)";
	try {
		interfaceKey->set(token, value);
		bool ok = processCommandStack(thisFunc, __FILE__, __LINE__);
		return ok;
	}
	catch (CMOS_CURI_token &t) {
		return handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception &e) {
		if (handle_exception(*this, e, thisFunc, __FILE__, __LINE__)) return processCommandStack(thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown &s) {
		return handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
//	catch (...) { return false; } // Should never get here... will review later.

	return true;
}

bool isg_interface::set(const std::string &token, const std::string &value, long site)
{
	VALIDATE_ISG_INTERFACE(false);
	Lock theInterface(interfaceKey->interfaceAccess());

	static char thisFunc[] = "bool isg_interface::set(const std::string& token, const std::string&  value, long site)";
	try {
		interfaceKey->set(token, value, site);
		bool ok = processCommandStack(thisFunc, __FILE__, __LINE__);
		return ok;
	}
	catch (CMOS_CURI_token &t) {
		return handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception &e) {
		if (handle_exception(*this, e, thisFunc, __FILE__, __LINE__)) return processCommandStack(thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown &s) {
		return handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
//	catch (...) { return false; } // Should never get here... will review later.

	return true;
}

bool isg_interface::set(const std::string &token, const std::string &value, const i2iMap & siteMap)
{
	VALIDATE_ISG_INTERFACE(false);
	Lock theInterface(interfaceKey->interfaceAccess());

	static char thisFunc[] = "bool isg_interface::set(const std::string& token, const std::string&  value, const i2iMap & siteMap)";
	try {
		interfaceKey->set(token, value, siteMap);
		bool ok = processCommandStack(thisFunc, __FILE__, __LINE__);
		return ok;
	}
	catch (CMOS_CURI_token &t) {
		return handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception &e) {
		if (handle_exception(*this, e, thisFunc, __FILE__, __LINE__)) return processCommandStack(thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown &s) {
		return handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
//	catch (...) { return false; } // Should never get here... will review later.

	return true;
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
	Lock theInterface(interfaceKey->interfaceAccess());

	static char thisFunc[] = "const std::string& isg_interface::get(const std::string& token)";

	try {
		const std::string& gVal = interfaceKey->get(token);
		bool ok = processCommandStack(thisFunc, __FILE__, __LINE__);
		if (ok) return gVal;
		return badString;
	}
	catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception &e) {
		if (handle_exception(*this, e, thisFunc, __FILE__, __LINE__)) processCommandStack(thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
//	catch (...) { return badString; } // Should never get here... will review later.

	return badString;
}

const std::string& isg_interface::get(const std::string &token, int site)
{
	static const std::string badString("");
	VALIDATE_ISG_INTERFACE(badString);
	Lock theInterface(interfaceKey->interfaceAccess());

	static char thisFunc[] = "const std::string& isg_interface::get(const std::string& token, int site)";

	try {
		const std::string& gVal = interfaceKey->get(token, site);
		bool ok = processCommandStack(thisFunc, __FILE__, __LINE__);
		if (ok) return gVal;
		return badString;
	}
	catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception &e) {
		if (handle_exception(*this, e, thisFunc, __FILE__, __LINE__)) processCommandStack(thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
//	catch (...) { return badString; } // Should never get here... will review later.

	return badString;
}

const int2Str& isg_interface::get(const std::string &token, const i2iMap & siteMap)
{
	static const int2Str badArray;
	VALIDATE_ISG_INTERFACE(badArray);
	Lock theInterface(interfaceKey->interfaceAccess());

	static char thisFunc[] = "const int2Str& isg_interface::get(const std::string& token, const i2iMap & siteMap)";

	try {
		const int2Str& gVal = interfaceKey->get(token, siteMap);
		bool ok = processCommandStack(thisFunc, __FILE__, __LINE__);
		if (ok) return gVal;
		return badArray;
	}
	catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception &e) {
		if (handle_exception(*this, e, thisFunc, __FILE__, __LINE__)) processCommandStack(thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
//	catch (...) { return badArray; } // Should never get here... will review later.

	return badArray;
}

const int2Str& isg_interface::get_allSites(const std::string &token)
{
	static const int2Str badArray;
	VALIDATE_ISG_INTERFACE(badArray);
	Lock theInterface(interfaceKey->interfaceAccess());

	static char thisFunc[] = "const int2Str& isg_interface::get_allSites(const std::string& token)";

	try {
		const int2Str& gVal = interfaceKey->get_allSites(token);
		bool ok = processCommandStack(thisFunc, __FILE__, __LINE__);
		if (ok) return gVal;
		return badArray;
	}
	catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception &e) {
		if (handle_exception(*this, e, thisFunc, __FILE__, __LINE__)) processCommandStack(thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
//	catch (...) { return badArray; } // Should never get here... will review later.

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
	Lock theInterface(interfaceKey->interfaceAccess());

	static char thisFunc[] = "const strArray& isg_interface::getSarray(const std::string& token)";

	try {
		const strArray& gVal = interfaceKey->getSarray(token);
		bool ok = processCommandStack(thisFunc, __FILE__, __LINE__);
		if (ok) return gVal;
		return badArray;
	}
	catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception &e) {
		if (handle_exception(*this, e, thisFunc, __FILE__, __LINE__)) processCommandStack(thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
//	catch (...) { return badArray; } // Should never get here... will review later.

	return badArray;
}


const strArray& isg_interface::getSarray(const std::string &token, long site)
{
	static const strArray badArray;
	VALIDATE_ISG_INTERFACE(badArray);
	Lock theInterface(interfaceKey->interfaceAccess());

	static char thisFunc[] = "const strArray& isg_interface::getSarray(const std::string& token, long site)";

	try {
		const strArray& gVal = interfaceKey->getSarray(token, site);
		bool ok = processCommandStack(thisFunc, __FILE__, __LINE__);
		if (ok) return gVal;
		return badArray;
	}
	catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception &e) {
		if (handle_exception(*this, e, thisFunc, __FILE__, __LINE__)) processCommandStack(thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
//	catch (...) { return badArray; } // Should never get here... will review later.

	return badArray;
}


const strArrayMap& isg_interface::getSarray(const std::string &token, const i2iMap & siteMap)
{
	static const strArrayMap badArray;
	VALIDATE_ISG_INTERFACE(badArray);
	Lock theInterface(interfaceKey->interfaceAccess());

	static char thisFunc[] = "const strArrayMap& isg_interface::getSarray(const std::string& token, const i2iMap & siteMap)";

	try {
		const strArrayMap& gVal = interfaceKey->getSarray(token, siteMap);
		bool ok = processCommandStack(thisFunc, __FILE__, __LINE__);
		if (ok) return gVal;
		return badArray;
	}
	catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception &e) {
		if (handle_exception(*this, e, thisFunc, __FILE__, __LINE__)) processCommandStack(thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
//	catch (...) { return badArray; } // Should never get here... will review later.

	return badArray;
}


const strArrayMap& isg_interface::getSarray_allSites(const std::string &token)
{
	static const strArrayMap badArray;
	VALIDATE_ISG_INTERFACE(badArray);
	Lock theInterface(interfaceKey->interfaceAccess());

	static char thisFunc[] = "const strArrayMap& isg_interface::getSarray_allSites(const std::string& token)";

	try {
		const strArrayMap& gVal = interfaceKey->getSarray_allSites(token);
		bool ok = processCommandStack(thisFunc, __FILE__, __LINE__);
		if (ok) return gVal;
		return badArray;
	}
	catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception &e) {
		if (handle_exception(*this, e, thisFunc, __FILE__, __LINE__)) processCommandStack(thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
//	catch (...) { return badArray; } // Should never get here... will review later.

	return badArray;
}

bool isg_interface::isMappingEquipment(void)
{
	VALIDATE_ISG_INTERFACE(false);
	Lock theInterface(interfaceKey->interfaceAccess());

	static char thisFunc[] = "bool isg_interface::isMappingEquipment(void)";

	try {
		bool ret = interfaceKey->isMapping();
		bool ok = processCommandStack(thisFunc, __FILE__, __LINE__);
		return (ret && ok);
	}
	catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception &e) {
		if (handle_exception(*this, e, thisFunc, __FILE__, __LINE__)) processCommandStack(thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
//	catch (...) { return false; } // Should never get here... will review later.

	return false;
}

bool isg_interface::getMapInfo(std::string& units, double& mapSize, double& dieHeight, double& dieWidth, std::string& mapOrientation, long& centerX, long& centerY, bool& upPositive, bool& rightPositive)
{
	VALIDATE_ISG_INTERFACE(false);
	Lock theInterface(interfaceKey->interfaceAccess());

	static char thisFunc[] = "bool isg_interface::getMapInfo(const std::string& units, double& mapSize, double& dieHeight, double& dieWidth, const std::string& mapOrientation, long& centerX, long& centerY, bool& upPositive, bool& rightPositive)";

	try {
		bool ret = interfaceKey->siteControl().getMapInfo(units, mapSize, dieHeight, dieWidth, mapOrientation, centerX, centerY, upPositive, rightPositive);
		bool ok = processCommandStack(thisFunc, __FILE__, __LINE__);
		return (ret && ok);
	}
	catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception &e) {
		if (handle_exception(*this, e, thisFunc, __FILE__, __LINE__)) processCommandStack(thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
//	catch (...) { return false; } // Should never get here... will review later.

	return false;
}


bool isg_interface::indexToZ(long X, long Y, long Z, long site)
{
	static char thisFunc[] = "bool isg_interface::indexToZ(long X, long Y, long Z, long site)";

	VALIDATE_ISG_INTERFACE(false);
	Lock theInterface(interfaceKey->interfaceAccess());

	try {
		bool ret = interfaceKey->indexToZ(X, Y, Z, site);
		bool ok = processCommandStack(thisFunc, __FILE__, __LINE__);
		return (ret && ok);
	}
	catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception &e) {
		if (handle_exception(*this, e, thisFunc, __FILE__, __LINE__)) processCommandStack(thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
//	catch (...) { return false; } // Should never get here... will review later.

	return false;
}


bool isg_interface::setDeviceNumber(long value, long site)
{
	static char thisFunc[] = "bool isg_interface::setDeviceNumber(long value, long site)";

	VALIDATE_ISG_INTERFACE(false);
	Lock theInterface(interfaceKey->interfaceAccess());

	try {
		// parameters swapped
		bool ret = interfaceKey->setDeviceNumber(site, value);
		bool ok = processCommandStack(thisFunc, __FILE__, __LINE__);
		return (ret && ok);
	}
	catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception &e) {
		if (handle_exception(*this, e, thisFunc, __FILE__, __LINE__)) processCommandStack(thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
//	catch (...) { return false; } // Should never get here... will review later.

	return false;
}

bool isg_interface::getDeviceNumber(long& value, long site)
{
	static char thisFunc[] = "bool isg_interface::getDeviceNumber(long& value, long site)";

	VALIDATE_ISG_INTERFACE(false);
	Lock theInterface(interfaceKey->interfaceAccess());

	try {
		// parameters swapped
		bool ret = interfaceKey->getDeviceNumber(site, value);
		bool ok = processCommandStack(thisFunc, __FILE__, __LINE__);
		return (ret && ok);
	}
	catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception &e) {
		if (handle_exception(*this, e, thisFunc, __FILE__, __LINE__)) processCommandStack(thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
//	catch (...) { return false; } // Should never get here... will review later.

	return false;
}



bool isg_interface::setRetestFlag(bool value, long site)
{
	static char thisFunc[] = "bool isg_interface::setRetestFlag(bool value, long site)";

	VALIDATE_ISG_INTERFACE(false);
	Lock theInterface(interfaceKey->interfaceAccess());

	try {
		// parameters swapped
		bool ret = interfaceKey->setRetestFlag(site, value);
		bool ok = processCommandStack(thisFunc, __FILE__, __LINE__);
		return (ret && ok);
	}
	catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception &e) {
		if (handle_exception(*this, e, thisFunc, __FILE__, __LINE__)) processCommandStack(thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
//	catch (...) { return false; } // Should never get here... will review later.

	return false;
}

bool isg_interface::getRetestFlag(bool& value, long site)
{
	static char thisFunc[] = "bool isg_interface::getRetestFlag(bool& value, long site)";

	VALIDATE_ISG_INTERFACE(false);
	Lock theInterface(interfaceKey->interfaceAccess());

	try {
		// parameters swapped
		bool ret = interfaceKey->getRetestFlag(site, value);
		bool ok = processCommandStack(thisFunc, __FILE__, __LINE__);
		return (ret && ok);
	}
	catch (CMOS_CURI_token &t) {
		handle_invoke_token(*this, t, thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_exception &e) {
		if (handle_exception(*this, e, thisFunc, __FILE__, __LINE__)) processCommandStack(thisFunc, __FILE__, __LINE__);
	}
	catch (CMOS_CURI_shutdown &s) {
		handle_shutdown(*this, s, thisFunc, __FILE__, __LINE__);
	}
//	catch (...) { return false; } // Should never get here... will review later.

	return false;
}

