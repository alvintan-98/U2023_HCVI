#include <faproc.h>
#include <iostream>
#include <fstream>

#include "cmdLineSwitches.h"
#include "testerInterface.h"
#include "cex.h"


/*!
 * \internal
 *
 * \brief Process a set of command line exchanges.
 *
 * processCex full description
 *
 * \param whichTester
 *  Pass by reference tester.
 * \param CfaprocCmdSwitches
 *  Pass by reference access to all command line switches.
 *
 * \note
 * Move to seperate cpp/h files once all the callbacks a fully understood.
 * Changing over from function to class.
 *
 * \returns
 * long Status to return calling process/shell
 *
 * \see
 * \n engDoc
 * \n CfaTester
 * \n CfaprocCmdSwitches
 *
 */

long CcexProcessor::processCommand(void)
{
	// The unused/unscanned args are expected to be the cex command options, lets go from there.

	// -command puts the value into a known arg, so we use getArg() to get
	// the cex command.

	const std::string& l_cexCmd = m_commandLine.getArg("command");

	if (m_commandLine.isSet("syntax_check")) m_checkSyntax = true;
	if (m_commandLine.isSet("sr", false)) m_longResponse = false;

	m_cexSwitches.useArgs(l_cexCmd, m_commandLine.argc(), m_commandLine.argv());

	if (m_cexSwitches.commandType() == CcexSwitches::UNKNOWN_COMMAND) {
		doStillToDo();
		return false;
	}

	if (m_cexSwitches.isSet("help") || m_cexSwitches.isSet("cex_help")) {
		m_cexSwitches.displayHelp(cexOutput());
		return 0;
	}


	switch (m_cexSwitches.commandType()) {
	case CcexSwitches::UNKNOWN_COMMAND :
		cexErrorOutput() << "CEX Error: Unknown or unspecified command" << l_cexCmd << std::endl;
		break;
	case CcexSwitches::END_OF_COMMANDS :
		cexErrorOutput() << "CEX Error: Unknown Command" << l_cexCmd << std::endl;
		break;
	case CcexSwitches::CEX_VERSION :
		doCexVersion();
		break;
	case CcexSwitches::GET_HEAD :
		doGetHead();
		break;
	case CcexSwitches::GET_NAME :
		doGetName();
		break;
	case CcexSwitches::GET_NIC_LTXHOME :
		doGetNicLtxHome();
		break;
	case CcexSwitches::GET_TESTER_TYPE :
		doGetTesterType();
		break;
	case CcexSwitches::GET_USERNAME :
		doGetUserName();
		break;
	case CcexSwitches::HEAD_POWERED :
		doHeadPowered();
		break;
	case CcexSwitches::LOAD :
		doLoad();
		break;
	case CcexSwitches::PROGRAM_LOADED :
		doProgramLoaded();
		break;
	case CcexSwitches::USER_INFO :
		doUserInfo();
		break;
	default:
		doStillToDo();
	}

	return m_returnStatus;
}

#if 0
	// The following queries do not need a connect to the tester,
	// so do them first.
	if (_STRNICMP_("get_tester_type", l_cexCmd.c_str()) == 0) doGetTesterType();
	else if (_STRNICMP_("timeout", l_cexCmd.c_str()) == 0) doStillToDo();

	else {
		if (!m_tester.connectToTester()) {
			cexErrorOutput() << m_tester.errorStatus();
			return m_tester.exitStatus();
		}
	
		if (_STRNICMP_("abort", l_cexCmd.c_str()) == 0)	doAbort();
		else if (_STRNICMP_("add_stream", l_cexCmd.c_str()) == 0) doAddStream();
	
		else if (_STRNICMP_("clear_memories", l_cexCmd.c_str()) == 0) doStillToDo();
		else if (_STRNICMP_("close_output", l_cexCmd.c_str()) == 0)	doStillToDo();
		else if (_STRNICMP_("cmdf", l_cexCmd.c_str()) == 0)	doStillToDo();
	
		else if (_STRNICMP_("del_stream", l_cexCmd.c_str()) == 0) doStillToDo();
		else if (_STRNICMP_("dlog_to_file", l_cexCmd.c_str()) == 0)	doStillToDo();
		else if (_STRNICMP_("dlog_to_printer", l_cexCmd.c_str()) == 0) doStillToDo();
	
		else if (_STRNICMP_("evx_dfilter", l_cexCmd.c_str()) == 0) doStillToDo();
		else if (_STRNICMP_("evx_dlog_after_failcount", l_cexCmd.c_str()) == 0)	doStillToDo();
		else if (_STRNICMP_("evx_dlog_before_failcount", l_cexCmd.c_str()) == 0) doStillToDo();
		else if (_STRNICMP_("evx_dlog_clear_methods", l_cexCmd.c_str()) == 0) doStillToDo();
		else if (_STRNICMP_("evx_dlog_failcount", l_cexCmd.c_str()) == 0) doStillToDo();
		else if (_STRNICMP_("evx_dlog_file_destination", l_cexCmd.c_str()) == 0) doStillToDo();
		else if (_STRNICMP_("evx_dlog_file_freq", l_cexCmd.c_str()) == 0) doStillToDo();
		else if (_STRNICMP_("evx_dlog_methods", l_cexCmd.c_str()) == 0)	doStillToDo();
		else if (_STRNICMP_("evx_dlog_sample_rate", l_cexCmd.c_str()) == 0)	doStillToDo();
		else if (_STRNICMP_("evx_dlog_testID", l_cexCmd.c_str()) == 0) doStillToDo();
		else if (_STRNICMP_("evx_summary", l_cexCmd.c_str()) == 0) doStillToDo();
		else if (_STRNICMP_("execute_flow", l_cexCmd.c_str()) == 0)	doExecuteFlow();
	
		else if (_STRNICMP_("fault_tc", l_cexCmd.c_str()) == 0)	doStillToDo();
	
		else if (_STRNICMP_("freemem", l_cexCmd.c_str()) == 0)	doFreeMem();
		else if (_STRNICMP_("fm", l_cexCmd.c_str()) == 0)	doFreeMem();
	
	
	
		else if (_STRNICMP_("get_exp", l_cexCmd.c_str()) == 0) doStillToDo();
		else if (_STRNICMP_("get_head", l_cexCmd.c_str()) == 0)	doGetHead();
		else if (_STRNICMP_("gh", l_cexCmd.c_str()) == 0) doGetHead();
		else if (_STRNICMP_("get_lot_info", l_cexCmd.c_str()) == 0)	doStillToDo();
		else if (_STRNICMP_("get_name", l_cexCmd.c_str()) == 0)	doGetName();
		else if (_STRNICMP_("gn", l_cexCmd.c_str()) == 0) doGetName();
		else if (_STRNICMP_("get_nic_ltxhome", l_cexCmd.c_str()) == 0) doGetNicHome();
		else if (_STRNICMP_("get_skip_pattern_load", l_cexCmd.c_str()) == 0) doStillToDo();
		else if (_STRNICMP_("get_stream", l_cexCmd.c_str()) == 0) doStillToDo();
		else if (_STRNICMP_("get_username", l_cexCmd.c_str()) == 0)	doGetUserName();
	
		else if (_STRNICMP_("head_powered", l_cexCmd.c_str()) == 0)	doHeadPowered();
		else if (_STRNICMP_("hp", l_cexCmd.c_str()) == 0) doHeadPowered();
	
		else if (_STRNICMP_("halt_tc", l_cexCmd.c_str()) == 0) doHaltTC();
		else if (_STRNICMP_("h", l_cexCmd.c_str()) == 0) doHaltTC();
	//    else if ( tkn_found_id ( "help" ) || tkn_found_id ( "cex_help" ) )
	
		else if (_STRNICMP_("list", l_cexCmd.c_str()) == 0)	doList();
	
	
		else if (_STRNICMP_("list_active_objects", l_cexCmd.c_str()) == 0) doStillToDo();
		else if (_STRNICMP_("list_boards", l_cexCmd.c_str()) == 0) doStillToDo();
		else if (_STRNICMP_("list_clients", l_cexCmd.c_str()) == 0)	doStillToDo();
		else if (_STRNICMP_("list_eim_objects", l_cexCmd.c_str()) == 0)	doStillToDo();
		else if (_STRNICMP_("list_flows", l_cexCmd.c_str()) == 0) doStillToDo();
		else if (_STRNICMP_("list_maps", l_cexCmd.c_str()) == 0) doStillToDo();
		else if (_STRNICMP_("list_triggers", l_cexCmd.c_str()) == 0) doStillToDo();
		else if (_STRNICMP_("list_wafers", l_cexCmd.c_str()) == 0) doStillToDo();
		else if (_STRNICMP_("ltxenv", l_cexCmd.c_str()) == 0) doStillToDo();

		else if (_STRNICMP_("l", l_cexCmd.c_str()) == 0) doList();

		else if (_STRNICMP_("envdebug", l_cexCmd.c_str()) == 0)	doStillToDo();
		else if (_STRNICMP_("execute_flow", l_cexCmd.c_str()) == 0)	doStillToDo();
		else if (_STRNICMP_("msg_info", l_cexCmd.c_str()) == 0)	doStillToDo();
		else if (_STRNICMP_("nic_build_version", l_cexCmd.c_str()) == 0) doStillToDo();
		else if (_STRNICMP_("output_to_file", l_cexCmd.c_str()) == 0) doStillToDo();
		else if (_STRNICMP_("output_to_printer", l_cexCmd.c_str()) == 0) doStillToDo();
		else if (_STRNICMP_("overlay", l_cexCmd.c_str()) == 0) doStillToDo();
		else if (_STRNICMP_("override", l_cexCmd.c_str()) == 0)	doStillToDo();
		else if (_STRNICMP_("partial_powerup", l_cexCmd.c_str()) == 0) doStillToDo();
		else if (_STRNICMP_("power_hdwr", l_cexCmd.c_str()) == 0) doStillToDo();
		else if (_STRNICMP_("printer", l_cexCmd.c_str()) == 0) doPrinter();
		else if (_STRNICMP_("proc_info", l_cexCmd.c_str()) == 0) doStillToDo();
		else if (_STRNICMP_("program_loaded", l_cexCmd.c_str()) == 0) doProgramLoaded();
		else if (_STRNICMP_("program_state", l_cexCmd.c_str()) == 0) doStillToDo();
		else if (_STRNICMP_("process_status", l_cexCmd.c_str()) == 0) doStillToDo();
		else if (_STRNICMP_("processes_hung", l_cexCmd.c_str()) == 0) doStillToDo();
		else if (_STRNICMP_("pr", l_cexCmd.c_str()) == 0) doPrinter(); // Must be after all other "pr<>" commands.
		else if (_STRNICMP_("reboot_tc", l_cexCmd.c_str()) == 0) doRebootTC();
		else if (_STRNICMP_("rb", l_cexCmd.c_str()) == 0) doRebootTC();
		else if (_STRNICMP_("reset_program", l_cexCmd.c_str()) == 0) doStillToDo();
		else if (_STRNICMP_("reset_tester", l_cexCmd.c_str()) == 0)	doStillToDo();
		else if (_STRNICMP_("restart", l_cexCmd.c_str()) == 0) doStillToDo();
		else if (_STRNICMP_("save", l_cexCmd.c_str()) == 0)	doStillToDo();
		else if (_STRNICMP_("save_as", l_cexCmd.c_str()) == 0) doStillToDo();
		else if (_STRNICMP_("send_cmd", l_cexCmd.c_str()) == 0) doSendCmd();
		else if (_STRNICMP_("sc", l_cexCmd.c_str()) == 0) doSendCmd();
		else if (_STRNICMP_("set_active_object", l_cexCmd.c_str()) == 0) doStillToDo();
		else if (_STRNICMP_("set_eim_object", l_cexCmd.c_str()) == 0) doStillToDo();
		else if (_STRNICMP_("set_exp", l_cexCmd.c_str()) == 0) doStillToDo();
		else if (_STRNICMP_("set_expr", l_cexCmd.c_str()) == 0)	doStillToDo();
		else if (_STRNICMP_("set_lot_info", l_cexCmd.c_str()) == 0)	doStillToDo();
		else if (_STRNICMP_("set_skip_pattern_load", l_cexCmd.c_str()) == 0) doStillToDo();
		else if (_STRNICMP_("set_stream", l_cexCmd.c_str()) == 0) doStillToDo();
		else if (_STRNICMP_("start", l_cexCmd.c_str()) == 0) doStillToDo();
		else if (_STRNICMP_("start_profiler", l_cexCmd.c_str()) == 0) doStillToDo();
		else if (_STRNICMP_("status", l_cexCmd.c_str()) == 0) doStatus();
		else if (_STRNICMP_("sts", l_cexCmd.c_str()) == 0) doStatus();
		else if (_STRNICMP_("stop", l_cexCmd.c_str()) == 0)	doStillToDo();
		else if (_STRNICMP_("stop_session", l_cexCmd.c_str()) == 0)	doStillToDo();
		else if (_STRNICMP_("stored_state", l_cexCmd.c_str()) == 0)	doStillToDo();
		else if (_STRNICMP_("sys_p", l_cexCmd.c_str()) == 0) doStillToDo();
		else if (_STRNICMP_("tester_health_dump", l_cexCmd.c_str()) == 0)	doStillToDo();
		else if (_STRNICMP_("tester_state", l_cexCmd.c_str()) == 0)	doStillToDo();
		else if (_STRNICMP_("total_crashes", l_cexCmd.c_str()) == 0)	doStillToDo();
		else if (_STRNICMP_("trace", l_cexCmd.c_str()) == 0) doStillToDo();
		else if (_STRNICMP_("unload", l_cexCmd.c_str()) == 0) doUnload();
		else if (_STRNICMP_("ul", l_cexCmd.c_str()) == 0) doUnload();
		else if (_STRNICMP_("user_info", l_cexCmd.c_str()) == 0) doStillToDo();
		else if (_STRNICMP_("user_p", l_cexCmd.c_str()) == 0) doStillToDo();
		else if (_STRNICMP_("version", l_cexCmd.c_str()) == 0) doVersion();
		else if (_STRNICMP_("cex_version", l_cexCmd.c_str()) == 0) doVersion();
		else std::cerr << "Unknown CEX command: " << l_cexCmd << std::endl;
	}

	return m_returnStatus;
}
#endif

void CcexProcessor::doStillToDo(void)
{
	std::cout << "==> Still need to implement callback for : " << this->m_commandLine.getArg("command") << std::endl;
}


/*!
 * \internal
 *
 * \brief Get the name of the tester currnetly connected.
 *
 * doGetName full description
 *
 *
 * \note
 * Move to seperate cpp/h files once all the callbacks a fully understood.
 * Changing over from function to class.
 *
 * \see
 * \n e * \n CfaTester
 * \n CfaprocCmdSwitches
 * \engDoc
 *
 */



void CcexProcessor::doGetName(void)
{
	std::string l_testerName("");
	m_tester.getName(l_testerName);

	if (m_longResponse) std::cout << "CEX: Name of Tester : ";
	std::cout << l_testerName << std::endl;
}

/*!
 * \internal
 *
 * \brief Get the name of the tester currnetly connected.
 *
 * doGetHead full description
 *
 *
 * \note
 * Move to seperate cpp/h files once all the callbacks a fully understood.
 * Changing over from function to class.
 *
 * \see
 * \n e * \n CfaTester
 * \n CfaprocCmdSwitches
 * \engDoc
 *
 */



void CcexProcessor::doGetHead(void)
{
	if (m_longResponse) cexOutput() << "CEX: Head number ";
	cexOutput() << m_tester.getHead() << std::endl;
}

/*!
 * \internal
 *
 * \brief Get the name of the tester currnetly connected.
 *
 * doGetTesterType full description
 *
 *
 * \note
 * Move to seperate cpp/h files once all the callbacks a fully understood.
 * Changing over from function to class.
 *
 * \see
 * \n e * \n CfaTester
 * \n CfaprocCmdSwitches
 * \engDoc
 *
 */


void CcexProcessor::doGetTesterType(void)
{
	std::string l_testerType("");
	if (m_tester.getTesterType(l_testerType)) {
	}

	if (m_longResponse) cexOutput() << "CEX: Tester type: ";
	cexOutput() << l_testerType << std::endl;
}

/*!
 * \internal
 *
 * \brief Get the name of the tester currnetly connected.
 *
 * doGetUserName full description
 *
 *
 * \note
 * Move to seperate cpp/h files once all the callbacks a fully understood.
 * Changing over from function to class.
 *
 * \see
 * \n e * \n CfaTester
 * \n CfaprocCmdSwitches
 * \engDoc
 *
 */


void CcexProcessor::doGetUserName(void)
{
	std::string l_userName("");
	if (m_tester.getUserName(l_userName)) {
	
		if (m_longResponse) {
			cexOutput() << "CEX: Current session owner";
			if (l_userName.length() < 1) {
				cexOutput() << " unknown: ";
				if (!m_tester.isProgramLoaded()) cexOutput() << "(No program is loaded).";
			}
			else cexOutput() << ": " << l_userName;
			cexOutput() << std::endl;
		}
		else cexOutput() << l_userName << std::endl;
	}
}

void CcexProcessor::doUserInfo(void)
{
	std::string l_progName("");
	std::string l_progPath("");
	std::string l_timeStarted("");
	std::string l_userName("");
	std::string l_display("");
	std::string l_userID("");
	bool l_showAll = false;

	if ((m_cexSwitches.scannedOptions() < 2) || m_cexSwitches.isSet("all", false)) {
		l_showAll = true;
	}

	if (l_showAll || m_cexSwitches.isSet("program_name", false)) {
		m_tester.getProgramName(l_progName);
	}
	if (l_showAll) {
		m_tester.getProgramPath(l_progPath);
	}
	if (l_showAll || m_cexSwitches.isSet("start_time", false)) {
		m_tester.getStartTime(l_timeStarted);
	}
	if (l_showAll) {
		m_tester.getUserName(l_userName);
	}
	if (l_showAll || m_cexSwitches.isSet("display", false)) {
		m_tester.getDisplay(l_display);
	}
	if (m_cexSwitches.isSet("user_id", false)) {
		l_userID = "0";
	}

	if (l_showAll) {
		cexOutput() << std::endl;
		cexOutput() << "Program Name:   " << l_progName << std::endl;
		cexOutput() << "Program Path:   " << l_progPath << std::endl;
		cexOutput() << "Time Started:   " << l_timeStarted << std::endl;
		cexOutput() << "Username:       " << l_userName << std::endl;
		cexOutput() << "Display:        " << l_display << std::endl;
		cexOutput() << std::endl;
	}

	if (m_cexSwitches.isSet("display", false)) cexOutput() << "Display : " << l_display << std::endl;
	if (m_cexSwitches.isSet("program_name", false)) {
		cexOutput() << "Program Name : ";
		cexOutput() << (l_progName.length() == 0 ? "None." : l_progName);
	    cexOutput() << std::endl;
	}
	if (m_cexSwitches.isSet("start_time", false)) cexOutput() << "Start time : " << l_timeStarted << std::endl;
	if (m_cexSwitches.isSet("user_id", false)) cexOutput() << "User id : " << l_userID << std::endl;
}

void CcexProcessor::doHeadPowered(void)
{
	bool retStat = m_tester.isHeadPowered();
	if (m_longResponse) {
		if (retStat) cexOutput() << "CEX: Head " << m_tester.getHead() << " has power.";
		else         cexOutput() << "CEX: Head " << m_tester.getHead() << " does not have power.";
	}
	else cexOutput() << (retStat ? "yes" : "no");

	cexOutput() << std::endl;
}


void CcexProcessor::doProgramLoaded(void)
{
	bool progStat = m_tester.isProgramLoaded();
	bool progNameStat = false;
	std::string l_str("");
	if (progStat) progNameStat = m_tester.getProgramName(l_str);

	if (progStat && progNameStat) {
		// It seams that the cex is actualling getting the program name.
		if (m_longResponse) cexOutput() << "CEX: Program ";
		cexOutput() << l_str;
		if (m_longResponse) cexOutput() << " is currently loaded.";
		cexOutput() << std::endl;

	}
	else {
		if (m_longResponse) cexOutput() << "CEX: There is currently no program loaded.";
		cexOutput() << std::endl;
	}
}


void CcexProcessor::doGetNicLtxHome(void)
{
	std::string l_nic("");
	if (m_tester.getNicLtxHome(l_nic)) {

		if (m_longResponse) cexOutput() << "CEX: LTXHOME is set to ";
		cexOutput() << l_nic;
		cexOutput() << std::endl;
	}
}


void CcexProcessor::doLoad(void)
{
	if (m_cexSwitches.argc() < 2) { // No program specified.
		if (m_longResponse) cexOutput() << "CEX Error: load: Missing test program name (ltx/cex)";
		cexOutput() << std::endl;
		return;
	}


	if (m_tester.isProgramLoaded()) {
		std::string l_str("<unknown>");
		m_tester.getProgramName(l_str);
		cexErrorOutput() << "CEX Error: Another program \'" << l_str << "\' is already loaded." << std::endl;
		return;
	}

	std::string l_pathAndProg = m_cexSwitches.argv()[1];
	bool l_display = m_cexSwitches.isSet("display");

	std::string l_progName("");
	if (m_tester.load(l_pathAndProg, l_display, l_progName)) {

		if (m_longResponse) cexOutput() << "CEX: Loaded program ";
		cexOutput() << l_progName;
		if (m_longResponse) cexOutput() << ".";

	}
	else {
		cexErrorOutput() << "CEX Error: Unknown" << std::endl;
	}
	cexOutput() << std::endl;
}


void CcexProcessor::doCexVersion(void)
{
	static bool s_versionPrinted = false; // Need to understand why...

	std::string str("");
	m_tester.getTesterRevision(str);
	cexOutput() << std::endl;
	cexOutput().width(28); cexOutput() << "LTXC ENVISION SOFTWARE: " << str << std::endl << std::endl;


	cexOutput().width(28); cexOutput() << "BUILD_DATE: " << getBuildDate() << std::endl;
	cexOutput().width(28); cexOutput() << "BUILT_AS: " << getBuiltAs() << std::endl;
	cexOutput().width(28); cexOutput() << "BUILD HOST: " << getBuildHost() << std::endl;
	cexOutput().width(28); cexOutput() << "BUILD_OS: " << getBuildOS() << std::endl;
	cexOutput() << std::endl;


	m_tester.getEnvisionRevision(str = "");
	std::cout << "Envision Rev: " << str << std::endl;

	if (s_versionPrinted) return;
}
