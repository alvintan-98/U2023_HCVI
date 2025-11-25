#ifndef _CMD_LINE_SWITCHES_HEADER_INCLUDED_

#include <cmos_curi_platform.h>
#include <argSwitches.h>

class CfaprocCmdSwitches : public utilities::args::argSwitches {
private:
	bool m_cexMode;

	void commonInit(void) {
		m_cexMode = false;
	}
public:
	CfaprocCmdSwitches() { commonInit(); }
	CfaprocCmdSwitches(int argc, char **argv) { commonInit(); scanArgs(argc, argv); }
	virtual ~CfaprocCmdSwitches() {}

	bool useArgs(int argc, char **argv) { return scanArgs(argc, argv); }

	bool initArgList(void) {
		if (getCommand().compare("cex") == 0) m_cexMode = true;

		addArg("t", "tester", "Specifies the target tester, if not set, the environment variable LTX_TESTER will be checked, followed by <username>_sim", true, "tester name");
		addArg("hd", "head", "Specifies the target test head, if not set, default to 1", true, "test head");
		addArg("d", "debug", "Enable debug logic", false, "debug");
		addArg("dm", "", "Enable debug logic", false, "dm");
		addArg("v", "version", "Display the version and exit", false, "version");
        addArg("c", "continue", "Continue to monitor after tester goes down for next time tester comes up (no exit)");
		addArg("h", "help", "Print these messages");

		if (m_cexMode) {
			setLastScanArg("command"); // Any arg seen after --command or -cmd will be passed onto the cex/other parser.
		    addArg("cmd", "command", "Execute a specified command", true, "command");
		    addArg("sc", "syntax_check", "Verify syntax of a specified command", false, "syntax");
		    addArg("sr", "short_response", "Only reply with the answer or carrage return to cex queries, The default behavour is long response, ie \"CEX: Name of Tester\" <tester>");
		}
		return true;
	}

	bool cexMode(void) { return m_cexMode; }

	bool haveTesterName(void) { return isSet("tester"); }
	const std::string& testerName(const std::string& tName) { return setArg("tester", tName); }
	const std::string& testerName(void) { return getArg("tester"); }

	bool haveTestHead(void) { return isSet("head"); }
//	const std::string& testHead(void) { return getArg("head"); }
	unsigned long testHead(void) { unsigned long ul = 1; if (1 != sscanf(getArg("head").c_str(), "%lud", &ul)) ul = 1; return ul; }
//	const std::string& testHead(const std::string& tHead) { return setArg("head", tHead); }

	bool debug(void) { return isSet("debug"); }
	bool debug(bool b) { return setArg("debug"); }
	bool showVersion(void) { return isSet("version"); }
	bool showVersion(bool b) { return setArg("version"); }


};

#define _CMD_LINE_SWITCHES_HEADER_INCLUDED_
#endif // _CMD_LINE_SWITCHES_HEADER_INCLUDED_
