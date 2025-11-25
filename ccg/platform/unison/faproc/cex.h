#ifndef _FAPROC_CEX_HEADER_INCLUDED_


class CcexSwitches : public utilities::args::argSwitches {
public:
	enum cexCommand {
		UNKNOWN_COMMAND,
		ADD_STREAM,
		CEX_HELP,
		CEX_VERSION,
		CLEAR_MEMORIES,
		CLOSE_OUTPUT,
		CDMF,
		DEL_STREAM,
		DLOG_TO_FILE,
		DLOG_TO_PRINTER,
		EVX_DFILTER,
		EVX_DLOG_AFTER_FAILCOUNT,
		EVX_DLOG_BEFORE_FAILCOUNT,
		EVX_DLOG_CLEAR_METHODS,
		EVX_DLOG_FAILCOUNT,
		EVX_DLOG_FILE_DESTINATION,
		EVX_DLOG_FILE_FREQ,
		EVX_DLOG_METHODS,
		EVX_DLOG_SAMPLE_RATE,
		EVX_DLOG_TESTID,
		EXC_SUMMARY,
		EXECUTE_FLOW,
		GET_EXP,
		GET_LOT_INFO,
		GET_HEAD,
		GET_NAME,
		GET_NIC_LTXHOME,
		GET_SKIP_PATTERN_LOAD,
		GET_STREAM,
		GET_TESTER_TYPE,
		GET_USERNAME,
		HALT_TC,
		HEAD_POWERED,
		LIST,
		LIST_ACTIVE_OBJECTS,
		LIST_BOARDS,
		LIST_CLIENTS,
		LIST_EIM_OBJECTS,
		LIST_FLOWS,
		LIST_MAPS,
		LIST_TRIGGERS,
		LIST_WAFERS,
		LOAD,
		LTXENV,
		NIC_BUILD_VERSION,
		OUTPUT_TO_FILE,
		OUTPUT_TO_PRINTER,
		OVERLAY,
		OVERRIDE,
		POWER_HDWR,
		PRINTER,
		PROGRAM_LOADED,
		PROGRAM_STATE,
		PROCESSES_HUNG,
		PROCESS_STATUS,
		RESET_PROGRAM,
		RESET_TESTER,
		RESTART,
		SAVE,
		SAVE_AS,
		SEND_CMD,
		SET_ACTIVE_OBJECT,
		SET_EIM_OBJECT,
		SET_EXP,
		SET_EXPR,
		SET_LOT_INFO,
		SET_SKIP_PATTERN_LOAD,
		SET_STREAM,
		START,
		STATUS,
		STOP_SESSION,
		STORED_STATE,
		TESTER_HEALTH_DUMP,
		TESTER_STATE,
		TIMEOUT,
		TOTAL_CRASHES,
		TRACE,
		UNLOAD,
		USER_INFO,
		END_OF_COMMANDS
	};
private:
	cexCommand m_whichCommand;

	void commonInit(void) {
		m_whichCommand = UNKNOWN_COMMAND;
	}
public:
	CcexSwitches() { commonInit(); }
	virtual ~CcexSwitches() {}

	bool useArgs(const std::string& cexCommand, int argc, char **argv) { return scanArgs(argc, argv, true, cexCommand); }

	inline cexCommand commandType(void) { return m_whichCommand; }

	bool initArgList(void) {

		addArg("-", "version", "Display the CEX version and exit"); // Hidden arg, duplicates cex_version
		addArg("v", "cex_version", "Display the CEX version and exit");
        addArg("-", "help", "Print these messages"); // Hidden arg, duplicates cex_help
        addArg("h", "cex_help", "Print these messages");

		std::string l_desc("");
		if (getCommand().compare("add_stream") == 0) {
			// Putting description in here for the moment, will extract out later.
			l_desc  = "The add_stream command adds a stream to the current list of ";
			l_desc += "streams to be directed to the given client. The client name ";
			l_desc += "must be currently active. To get a list of current clients, ";
			l_desc += "use the command list_clients.";
			addDescriptionHeader(l_desc);

			l_desc = "The stream name must be one of the following options:";
			addDescriptionHeader(l_desc);

			l_desc = "bootup, character, dlist, evdlog, hwtool, ocsout, stderr,";
			l_desc += "stdhdr, stdin, stdout, sum, trace, wmap, dluser0 ... dluser9.";
			addDescriptionHeader(l_desc);

			l_desc = "Detailed descriptions can be found in the users manual.";
			addDescriptionHeader(l_desc);
			m_whichCommand = ADD_STREAM;
			// add examples and descriptions here.

		}
		else if (getCommand().compare("cex_version") == 0) {
			addDescriptionHeader("TODO");
			m_whichCommand = CEX_VERSION;
			// add examples and descriptions here.
			addExample("example type", "Example description");
			addSeeAlso("ToDo");
		}
		else if (getCommand().compare("get_head") == 0) {
			addDescriptionHeader("The command get_head gets and prints the head number of the tester currently connect to.");
			m_whichCommand = GET_HEAD;
			// add examples and descriptions here.

		}
		else if (getCommand().compare("get_name") == 0) {
			addDescriptionHeader("The command get_name gets and prints the name of the tester currently connect to.");
			m_whichCommand = GET_NAME;
			// add examples and descriptions here.

		}
		else if (getCommand().compare("get_nic_ltxhome") == 0) {
			addDescriptionHeader("TODO");
			m_whichCommand = GET_NIC_LTXHOME;
			// add examples and descriptions here.
			addExample("example type", "Example description");
			addSeeAlso("ToDo");
			// add examples and descriptions here.

		}
		
		else if (getCommand().compare("get_tester_type") == 0) {
			addDescriptionHeader("The command get_tester_type prints the digital (VX250, VX4, FX1, etc.) in the tester. For testers with DDP digital, it prints \"CX\"");
			m_whichCommand = GET_TESTER_TYPE;
			// add examples and descriptions here.

		}
		else if (getCommand().compare("get_username") == 0) {
			addDescriptionHeader("The command get_username prints the current session owner identified by the login name.");
			m_whichCommand = GET_USERNAME;
			// add examples and descriptions here.
		}
		else if ((getCommand().compare("head_powered") == 0) || (getCommand().compare("hp") == 0)) {
			addDescriptionHeader("The head_powered command prints out whether or not the currently used head is powered or now.");
			m_whichCommand = HEAD_POWERED;
			// add examples and descriptions here.
		}
		else if (getCommand().compare("load") == 0) {
			addDescriptionHeader("The command load sends the indiciated fole to the tester to be loaded as a test program");
			m_whichCommand = LOAD;
			addArg("d", "display", "This option allows the program to be loaded with display");
			addExample("/ltx/customer/test_programs/BinChecker/BinChecker.eva", "Load the BinChecker program");
			addSeeAlso("unload");
			addSeeAlso("program_loaded");

		}
		else if (getCommand().compare("program_loaded") == 0) {
			addDescriptionHeader("The command program_loaded prints out whether or not a program is currently loaded. If a program is loaded, the name of the loaded program is also printed.");
			m_whichCommand = PROGRAM_LOADED;
			// add examples and descriptions here.
			addSeeAlso("load");
			addSeeAlso("unload");
		}
		else if (getCommand().compare("user_info") == 0) {
			addDescriptionHeader("TODO");
			m_whichCommand = USER_INFO;
			addArg("all", "", "Print all user Info");
			addArg("display", "", "Print the X Display value");
			addArg("program_name", "", "Print the program name");
			addArg("start_time", "", "Print the start time");
			addArg("user_id", "", "Print the user id, legacy, always 0");
			// add examples and descriptions here.
			addExample("example type", "Example description");
			addSeeAlso("ToDo");
		}


		return true;
	}
};

//! \todo Move processCex to it's own set of files once all the callbacks
//! are understood.
class CcexProcessor {
private:
	CfaTester m_neverUsed_tester;
	CfaprocCmdSwitches m_neverUsed_commandLine;

	CfaTester& m_tester;
	CfaprocCmdSwitches& m_commandLine;

	CcexSwitches m_cexSwitches;

	long m_returnStatus;
	bool m_checkSyntax;
	bool m_longResponse;
	bool m_haveFileStream;
	bool m_haveFileErrorStream;
	std::ofstream m_fileStream;
	std::ofstream m_fileErrorStream;

	void commonInit(void) {
		m_returnStatus = 0;
		m_checkSyntax = false;
		m_longResponse = true;
		m_haveFileStream = false;
		m_haveFileErrorStream = false;
	}

	CcexProcessor() : m_tester(m_neverUsed_tester), m_commandLine(m_neverUsed_commandLine) { commonInit();}
public:
	CcexProcessor(CfaTester& whichTester, CfaprocCmdSwitches& commandLine) : m_tester(whichTester), m_commandLine(commandLine) { commonInit();}
	virtual ~CcexProcessor() {}

	long processCommand(void);

private:

	std::ostream& cexOutput(void) {
		if (m_haveFileStream) return m_fileStream;
		return std::cout;
	}
	std::ostream& cexErrorOutput(void) {
		if (m_haveFileErrorStream) return m_fileErrorStream;
		return std::cerr;
	}


	void doAbort(void) { doStillToDo();}
	void doAddStream(void) { doStillToDo();}
	void doExecuteFlow(void) { doStillToDo();}
	void doStillToDo(void);
	void doFreeMem(void) { doStillToDo(); }

	void doList(void) { doStillToDo();}

	void doHaltTC(void) { doStillToDo();}
	void doPrinter(void) { doStillToDo();}
	void doRebootTC(void) { doStillToDo();}
	void doSendCmd(void) { doStillToDo();}
	void doStatus(void) { doStillToDo();}
	void doUnload(void) { doStillToDo();}
	void doVersion(void) { doStillToDo();}


	void doGetHead(void);
	void doGetName(void);
	void doGetNicLtxHome(void);
	void doGetTesterType(void);
	void doGetUserName(void);
	void doHeadPowered(void);
	void doLoad(void);
	void doProgramLoaded(void);
	void doUserInfo(void);
	void doCexVersion(void);



};

#define _FAPROC_CEX_HEADER_INCLUDED_
#endif // _FAPROC_CEX_HEADER_INCLUDED_

