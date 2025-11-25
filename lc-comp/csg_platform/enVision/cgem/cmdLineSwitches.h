#ifndef _CMD_LINE_SWITCHES_HEADER_INCLUDED_

#include <argSwitches.h>
#include "cmos_curi_platform.h"
#include "curi_utils_lock.h"

class CcgemEvxaCmdSwitches : public utilities::args::argSwitches {
private:
        curi::utilities::CmutexCtrl m_crit; // CGEM singletons are accessing this on init,
                                            // need to protect.

	void commonInit(void) {
	}
public:
	CcgemEvxaCmdSwitches() { 
            curi::utilities::EntryLock<curi::utilities::CmutexCtrl> lockCrit(m_crit);
            commonInit();
        }
	CcgemEvxaCmdSwitches(int argc, char **argv) {
            curi::utilities::EntryLock<curi::utilities::CmutexCtrl> lockCrit(m_crit);
            commonInit();
            scanArgs(argc, argv);
        }
	virtual ~CcgemEvxaCmdSwitches() {}

	bool useArgs(int argc, char **argv) { 
            curi::utilities::EntryLock<curi::utilities::CmutexCtrl> lockCrit(m_crit);
            return scanArgs(argc, argv);
        }

private:

	bool initArgList(void) {
		addArg("t", "tester", "Specifies the target tester, if not set, the environment variable LTX_TESTER will be checked, followed by <username>_sim", true, "tester name");
		addArg("hd", "head", "Specifies the target test head, if not set, default to 1", true, "test head");
		addArg("d", "debug", "Enable debug logic", false, "debug");
		addArg("dm", "", "Enable debug logic", false, "dm");
		addArg("s", "start", "Start the tester if not started", false, "start");
		addArg("v", "version", "Display the version and exit", false, "version");
        addArg("c", "continue", "Continue to monitor after tester goes down for next time tester comes up (no exit)");
		addArg("h", "help", "Print these messages");

		return true;
	}

public:


	bool haveTesterName(void) {
            curi::utilities::EntryLock<curi::utilities::CmutexCtrl> lockCrit(m_crit);
            return isSet("tester");
        }
	const std::string& testerName(const std::string& tName) {
            curi::utilities::EntryLock<curi::utilities::CmutexCtrl> lockCrit(m_crit);
            return setArg("tester", tName);
        }

	const std::string& testerName(void) {
            curi::utilities::EntryLock<curi::utilities::CmutexCtrl> lockCrit(m_crit);
             return getArg("tester");
        }

	bool haveTestHead(void) {
            curi::utilities::EntryLock<curi::utilities::CmutexCtrl> lockCrit(m_crit);
             return isSet("head");
        }

	unsigned int testHead(void) { 
            curi::utilities::EntryLock<curi::utilities::CmutexCtrl> lockCrit(m_crit);
            unsigned int ul = 1;
            if (1 != sscanf(getArg("head").c_str(), "%ud", &ul)) ul = 1;
            return ul;
        }

	bool debug(void) {
            curi::utilities::EntryLock<curi::utilities::CmutexCtrl> lockCrit(m_crit);
            return isSet("debug");
        }

	bool debug(bool b) {
            curi::utilities::EntryLock<curi::utilities::CmutexCtrl> lockCrit(m_crit);
            return setArg("debug");
        }

	bool showVersion(void) {
            curi::utilities::EntryLock<curi::utilities::CmutexCtrl> lockCrit(m_crit);
            return isSet("version");
        }

	bool startTester(void) {
            curi::utilities::EntryLock<curi::utilities::CmutexCtrl> lockCrit(m_crit);
            return isSet("start");
        }

	bool showVersion(bool b) {
            curi::utilities::EntryLock<curi::utilities::CmutexCtrl> lockCrit(m_crit);
            return setArg("version");
        }
};

#define _CMD_LINE_SWITCHES_HEADER_INCLUDED_
#endif // _CMD_LINE_SWITCHES_HEADER_INCLUDED_
