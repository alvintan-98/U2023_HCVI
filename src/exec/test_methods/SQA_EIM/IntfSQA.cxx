/*******************************************************************************

	Module : IntfSQA.cxx
	Purpose: Source file for IntfSQA EIM

	Tabs: Set at 4 places

	History:
	0.00 - 2001.01.20 - Michael Holman (unreleased)
		-Original
	0.01 - 2001.05.18 - Michael Holman (unreleased)
		-Added entry point logging.
	0.02 - 2001.06.01 - Michael Holman  (unreleased)
		-Fixed false report of writeln failure after a ProgramControl failure.
		-Added option switch for entry point logging.
		-Changed default config file name from eisqa.cfg to intfsqa.cfg.
		-Added Error Alert Command.
		-Fixed up mid: added variables, removed reset of InstanceCount in destructor.
		-Made changes to support being the default EIM:
			-Added genenv LTX_TESTER for tester name since there will be no test head
			 connection for the usual tester name query.
			-Fixed the code around getTestheadConnection() so that the TestHeadConn
			 pointer is 0 if the function fails (when a program is not loaded).
			-Added message to indicate if it is the default EIM when program loads.
			-Added test for Comms pointer before using it in LogEvent, was causing
			 SIGSEGV with default EIM mode init failures.
			-Added check for TestProgramLoaded in LookupOpVar. This avoids errors.
		-Changed option code to use new get_option_bool function.
		-Added PrintStats function to do binning info.
		-Added ProgramControl failure recovery delay.
	0.03 - 2001.06.28 - Michael Holman  (unreleased)
		-Fixed up link detection.
		-Fixed SEGV in DoBinning. Was being passed NULL poiter for the pass array
		 when trying to complete interrupted binning. This array was not being
		 used in the past. Added the PassArray member and associated code as
		 part of the fix.
	1.00 - 2001.07.30 - Michael Holman
		-Fixed serial simulation and real communications.
		-Fixed corrupted bin/site data problem; an extra start was being generated.
		 Now an improved state variable mechanism eliminates this possibility.
		-Made AutoStart affect GPIB as well as serial. Also made the default TRUE.
		-Made GetOpVarStr trim single quotes.
	1.01 - 2001.08.27 - Michael Holman
		-Fix problem with auto response simulation in GPIB. Would quit after
		 first test.
		-Removed some variables.
		-Fixed bad index time for first test (now 0).
	1.02 - 2001.11.01 - Michael Holman
		-Next serial number fixup/print.
		-Converted to use LogEvent.
		-Add DebugDump in Resetting in DEBUG_VERBOSE build (note can force DebugDump
		 in any build at end of reset using option 'D').
		-Added %m for module name to PrintStats.
		-Added TIMERID_RETRY_BINNING was using BASE.
		-Renamed TIMERID_BASE... to BASE_TIMERID... to make sure that it is noticed
		 if the base ID is used instead of the one incorporating the head number.
		-Fixed wait-new-wafer processing for serial.
		-Moved NewWafer info message after the point where we know there is a wafer.
		-Removed unused "handler specific" config file section code.
	1.02 - 2001.11.12 - Michael Holman
		-Fixed RetryDelay; was looking for ms instead of s.
		-Moved config params from General to Communications.<type>: Polling_Interval_ms
		 Slow_Polling_Interval_ms.
		-Fixed bool config params that were not using CfgProfile::GetBool(..):
		 VerifyCommandAction, VerifyCommandString.
		-Organized reading of config file general section into logical groups
		 (no operational effect).
		-Improved serial mode recovery from timeouts. Loss of link during binning caused
		 problems as the retry binning interfered with the CheckLink operation.
	1.02 - 2001.12.02 - Michael Holman
		-Improved halt operation; some things would keep trying.
		-Changed "SHUTTING DOWN" message to "HALTING".
		-Fixed issues with some config file parameters.
	1.02 - 2001.12.06 - Michael Holman
		-Now halts on DeletingTestProg.
		-Moved ep_table_entry definition here from hxx to avoid needing it in the mid.
		-LogEvent now halts the EIM for severity >= SEV_FATAL.
		-CheckCommLink now tests for interface down condition.
		-Verified/fixed config file parameter actions.
	1.03 - 2001.12.06 - Michael Holman
	1.04 - 2004.07.06 - Michael Holman
		-Fixup for workshop 6.2 compiler.
			-extern "C" added to signal handler decl.
			-Modify GetOpVarStr to resolve const/non-const issue.
			-NewLot failed to return TRUE for good result (how did this compile before?)
	1.05 - 2005.03.29 - Michael Holman
		-get_option_bool now accepts null pointer (returns false)
		-Added 'C' option to turn on config logging (does not appear in options message)
		-Added error message if config comms section specified via opvar is not found.
		-Using symbolic constants for default severities.
	1.06 - 2008.02.12 - Michael Holman
		-Updates for Linux and recent library changes.
	1.06 - 2009.03.05 - Michael Holman
		-Updates to make the EIM SQA suite work in Linux.

	Notes:
		-Edits w/o revision number changes are for unreleased versions.

	Limitiations:
	-GPIB pure simulation (i.e. compiled for DEBUG_TEST_SIM) does not recover
	 from some simulated errors. This happens when the error is such that the
	 simulated SRQ is not generated. Could be fixed by using a timer to generate
	 the simulated SRQs. [may also be a problem for auto-response simulation].
	-Have not verified end-of-wafer processing for serial DEBUG_TEST_SIM.
	-Handler timeout is not implemented.
	-Exceed max error count "halting" message is not sent to critical streams.
	-Have not verified that it will clone from method tool. The StateEnum
	 definition exceeds that which can be entered from the method tool GUI.
	-Config file parameter issues:
		[General]
			Min_Site_Num			- Must be 1 for current simulation files
		[Wafer]
			EOW_Summary_Mode		- ProgramControl summary function fails if not 0 (no summary)
		[Communications.GPIB]
			Comms_Config			- config works but timeout ineffective (eVt_gpib issue?)
			Use_Polling 			- ineffective
			Message_Total_Timeout_s - ineffective and overridden by comms config
		[Communications.Serial]
			Use_Polling				- forced true for serial
			Message_Char_Timeout_s	- no noticeable effect? difficult to test
			Message_Total_Timeout_s - no noticeable effect? difficult to test
			Retry_On_Handshake_Fail - no noticeable effect? difficult to test
			Recv_Sleep_Time_us		- no noticeable effect? difficult to test
		[Simulation.I/O.model]
			rand_errno_min			- not currently applicable since errno lists are used (see sim_util.?xx)
			rand_errno_max			- not currently applicable since errno lists are used (see sim_util.?xx)
		[Simulation.I/O.open]		- this section ineffective because comms object already created
********************************************************************************

The following settings can be configured via op var string.
The operation is enabled if the letter appears anywhere in the string and is not
preceded by a '-'. If preceded with '-', then the specified option is disabled.
Option letters can be optionally preceded with a '+' to indicate
that the option is enabled..
	'I' - Log I/O
	'D' - Debug Dump
	'M' - Messages; operational info for the EIM
	'R' - Re-initialize EIM on each reset
	'U' - Serial loopback test




Probing Flow Chart
------------------

*******************************************************************************


                     -----------
                    ( START LOT )
                     -----------
                          |
                  -----------------  
                 ( ON LOAD PROGRAM )
                  -----------------
                          |
                  ------------------
                 |  WAIT FOR START  |<--------------------
                  ------------------                      |
                          |                               |
              -------------------------                   |
             |  START TEST FROM PROBER |                  |
              -------------------------                   |
                          |                               |
              -------------------------   NULL response   |
NewLot       |      REQUEST START      |>-----------------
              ------------------------- 
                          |
              ------------------------- 
             |     REQUEST LOT INFO    |
              ------------------------- 
                          |
              -------------------------
NewWafer     |   REQUEST WAFERID LOT   |<-----------------
              -------------------------       ^           |
                          |                   |           |
                          /\                  |           |
                         /  \         ----------------    |
                        /    \  yes  | Delay and retry |  |
                       /  NO  \----->|                 |  |
                       \ DATA /      |-----------------|  |
                        \ ?  /       |  Reset to QUIT  |  |
                         \  /         -----------------   |
                          \/                              |
                          | no                            |
              -------------------------            -----------------
             |   REQUEST DEVICE INFO   |          | New Wafer Delay |
              -------------------------            -----------------
                          |                               |
                          |                               |
                           -----------------              |
                                            |             |
                                            |             |
              -------------------------     |             |
NewTest      |  START TEST FROM PROBER |<-------          |
              -------------------------     |   |         |
                          |                 |   |         |
              -------------------------     |   |         |
             |     REQUEST DIE X,Y     |<---    |         |
              -------------------------         |         |
                          |                     |         |
              -------------------------         |         |
             |   EXECUTE TEST PROGRAM  |        |         |
              -------------------------         |         |
                          |                     |         |
              -------------------------         |         |
             |      SEND BIN DATA,     |        |         |
             |      TEST COMPLETE      |        |         |
              -------------------------         |         |
                          |                     |         |
                          /\                    |         |
                         /  \                   |         |
                        /    \  yes             |         |
                       / NEXT \------------------         |
                       \ DIE? /                           |
                        \    /                            |
                         \  /                             |
                          \/                              |
                          | no                            |
              -------------------------                   |
             | END OF WAFER FR PROBER  |------------------
              -------------------------


Note: not requesting multisite info for each test so we will be testing invalid die at edges etc.

*******************************************************************************/


// IMPORT LIBRARIES ************************************************************

#include <sys/stat.h>	// for chmod
#include <unistd.h> 	// for gethostname
#if !defined (NO_INCL_AUTO_RESPONSE)
#	include "auto_response.hxx" // include prior to io_util.hxx for full response sim
#endif
#include "debug_goodies.hxx"
#include "std_globs.hxx"
#include "zstr.hxx"
#include "cfg_profile.hxx"
#include "event_timeout.hxx"
#include "io_util.hxx"
#include "io_transport.hxx"
#include "EVX_StreamLookup.hxx"
#include "redirect_stream.hxx"
#include "IntfSQA.hxx"
#include "IntfSQA.mid"



// If DEBUG_TEST_SIM is defined the EIM simulates communications internally w/o an auto_response file.
// This simulation is less sophisticated than the auto_response type.
// SIM_GPIB_POLL sets the SRQ byte in the simulated GPIB object but does not generate an interrupt.
// SIM_EIM_GPIB_POLL sets the SRQ byte in the simulated GPIB object and generates a SIGUSR1(2) interrupt.
// SIGUSR1(2) causes foreman to call ExtIntfInput. SIGUSR1 is for head 1; SIGUSR2 is for head 2.
#if defined (DEBUG_TEST_SIM)
#	define SIM_GPIB_POLL(c)		if (Comms->IsGpib()) Comms->GetGpib()->sim()->sim_set_poll((c))
#	define SIM_EIM_GPIB_POLL(c)	if (Comms->IsGpib()) Comms->GetGpib()->sim()->sim_eim_input(program,(char)(c))
#	define SIM_SRQ_VALUE		SimSRQ
#	define SIM_COMMS_RECV(s)	Comms->SimSetRecvMsg((s))
#	define SIM_COMMS_ACK()		Comms->SimSetRecvMsg("\x05")
#	define SIM_WAFERS_PER_LOT	3
#	define SIM_IDX_TIME_MS		300
#	define SIM_MAX_SITES		4
#	define SIM_WAFER_X_MIN		1
#	define SIM_WAFER_Y_MIN		1
#	define SIM_WAFER_X_MAX		16
#	define SIM_WAFER_Y_MAX		16
#else
#	define SIM_GPIB_POLL(c)		if (Comms->Simulate() && Comms->IsGpib()) Comms->GetGpib()->sim()->sim_set_poll((c))
#	define SIM_EIM_GPIB_POLL(c)	if (Comms->Simulate() && Comms->IsGpib()) Comms->GetGpib()->sim()->sim_eim_input((char)(c))
#	define SIM_SRQ_VALUE		static_cast<char>(strtol(Comms->Sim()->sim_get_auto_response().get_response("SRQ?", "0x41"), NULL, 0))
#	define SIM_COMMS_RECV(s)
#	define SIM_COMMS_ACK()
#endif
#define SIM_STATE		Comms->Sim()->sim_get_auto_response().get_state()

#define ELAPSED(s)	DBG_MSG4((s), "=", OperationalTimer.elapsed_ms(), "ms")


// Module ID
const char	STR_MODULE_NM[] 				= "IntfSQA";
const char	STR_REV_NUM[] 					= "1.05";
const char	STR_REV_DATE[] 					= "2005.03.29";
const char	STR_OPVAR_NM_OPTIONS[]			= "IntfSQA_Options";
const char	STR_OPVAR_NM_CFG_FILE_NAME[]	= "IntfSQA_Cfg_File";
const char	STR_OPVAR_NM_LOG_FILE_NAME[]	= "IntfSQA_Log_File";
const char	STR_OPVAR_NM_COMM_CFG[]			= "IntfSQA_Comm_Cfg";

// Configuration
//  	Configuration file name & env var that will override the default name
const char	STR_DFLT_CFG_FILE_NAME[]		= "intfsqa.cfg";
const char	STR_DFLT_CFG_FILE_PATH__ss[]	= "/opt/ltx/testers/%s/user_data/%s";
const char	STR_DFLT_MSG_FILE_NAME[]		= "/tmp/intfsqa.msg";
const char	STR_CFG_FILE_ENVVAR_NAME[]		= "INTFSQA_CFG_FILE";
const char	STR_LOG_FILE_ENVVAR_NAME[]	    = "INTFSQA_LOG_FILE";
const char	STR_CUSTOMER_DIR_ENVVAR_NAME[]	= "CUSTOMER_DIR";
const char	STR_TESTER_ENVVAR_NAME[]		= "LTX_TESTER";
const char	STR_DFLT_AUTORESP_FILE[]		= "intfsqa.sim";

// General operational values
const char	STR_LOOPBACK_MSG[]			= "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 ";
const char	OPT_CHR_LOOPBACK			= 'U';
const char	OPT_CHR_CFG_VERBOSE			= 'C';
const long	LOOPBACK_CYCLE_TIME_MS 		= 3000;		// ms - loopback test cycle time between sends
const long	LOOPBACK_SLEEP_TIME_MS 		= 20;		// ms - loopback test loop sleep time
const size_t	DEFAULT_BUF_SIZE		= 256;
const size_t	ERROR_BUF_SIZE			= 2048;
const size_t	DATETIME_BUF_SIZE		= 256;
const int	MAX_TRIES_CMD_CHK			= 5;		// max number of tries looking for successful command verify
const long	RETRY_DELAY_CMD_CHK_MS		= 200;		// ms - base delay after a command check that returns an "unsuccessful" code
const int	MAX_HW_BIN 					= 99;
const char	STR_NO_SWBIN[]				= "<none>";
const int	NO_SWBIN					= -99;
const double	FIRST_RUN				= -1.0; 	// used to mark 1st test run in ProfileTestTime
const char	STR_SIMULATE[]				= "SIMULATE";
const char	STR_HARDWARE[]				= "HARDWARE";
// time-outs for program run failure monitoring timers
const long	START_TIMEOUT_MS 			= 15*1000;		// timeout in ms from ProgramControl::start() until StartTest
const long	ENDOFTEST_TIMEOUT_MS 		= 60*5*1000; 	// timeout in ms from StartTest until EndOfTest

enum
{
	TIMER_MIN_PERIODIC_MS = 10,
	// timer Ids must be unique for EIM and head
	MAX_HEAD = 2,
	BASE_TIMERID = 1050,
	BASE_TIMERID_NEWWAFER_POLL  	= BASE_TIMERID-1 + MAX_HEAD*0,
	BASE_TIMERID_NEWWAFER_DELAY 	= BASE_TIMERID-1 + MAX_HEAD*1,
	BASE_TIMERID_POSTBIN_DELAY  	= BASE_TIMERID-1 + MAX_HEAD*2,
	BASE_TIMERID_POLL           	= BASE_TIMERID-1 + MAX_HEAD*3,
	BASE_TIMERID_START_TIMEOUT 		= BASE_TIMERID-1 + MAX_HEAD*4,
	BASE_TIMERID_ENDOFTEST_TIMEOUT	= BASE_TIMERID-1 + MAX_HEAD*5,
	BASE_TIMERID_RETRY_BINNING		= BASE_TIMERID-1 + MAX_HEAD*6
};

#define	TIMERID_NEWWAFER_POLL       (BASE_TIMERID_NEWWAFER_POLL + Head)
#define	TIMERID_NEWWAFER_DELAY      (BASE_TIMERID_NEWWAFER_DELAY + Head)
#define	TIMERID_POSTBIN_DELAY       (BASE_TIMERID_POSTBIN_DELAY + Head)
#define	TIMERID_POLL		        (BASE_TIMERID_POLL + Head)
#define	TIMERID_START_TIMEOUT	    (BASE_TIMERID_START_TIMEOUT + Head)
#define	TIMERID_ENDOFTEST_TIMEOUT   (BASE_TIMERID_ENDOFTEST_TIMEOUT + Head)
#define	TIMERID_RETRY_BINNING       (BASE_TIMERID_RETRY_BINNING + Head)

// communications mode
enum
{
	NON_POLLING_MODE,
	POLLING_MODE,
	END_OF_COMMS_MODES
};


// End-of-wafer summary mode
enum
{
   SUMMARY_NONE 		= 0,
   SUMMARY_PARTIAL  	= 1,
   SUMMARY_FINAL		= 2
};


enum // Severity
{
	SEV_DEBUG,		// debugging
	SEV_INFO,		// informational messages
	SEV_NOTICE,		// unusual events
	SEV_WARN,		// intended operation may/did not happen correctly
	SEV_ERROR,		// an operation failed
	SEV_SEVERE,		// a critical operation failed
	SEV_FATAL,		// an operationally unrecoverable error
	SEV_INTERNAL	// bug in the C++ code
};

// NOTE: must correspond with Severity enum
const char * SeverityStr[] =
{
	"DEBUG",
	"",
	"Notice",
	"Warning",
	"ERROR",
	"SEVERE ERROR",
	"FATAL ERROR",
	"INTERNAL FATAL ERROR"
};


// ----- config file defaults by section -----
// General - Default values
const boolean 	DFLT_ENABLE_MESSAGES 		= TRUE;
const boolean 	DFLT_LOG_MESSAGES 			= TRUE;
const boolean 	DFLT_LOG_ENTRY_POINTS 		= IFDEBUGELSE(TRUE,FALSE);
const boolean 	DFLT_AUTO_START 			= TRUE;
const int		DLFT_MAX_BIN 				= MAX_HW_BIN;
const int		DFLT_DUMP_BIN				= DLFT_MAX_BIN;	// bin used to dump parts
const int		DFLT_EXCEED_BIN				= DLFT_MAX_BIN;	// bin used if max bin number is exceeded
const boolean 	DFLT_POP_ERROR_WINDOW 		= FALSE;
const boolean	DFLT_PRINT_STATISTICS		= FALSE;
const boolean	DFLT_INIT_ON_RESET			= FALSE;
const boolean	DFLT_HALT_ON_ERROR			= FALSE;
const char		DFLT_EVX_STREAMS_STR[]		= "STDOUT"; 	// comma separated list of streams to receive EIM messages
const int		DFLT_EVX_STREAMS			= STDOUT;		// initial value prior to config file load
const int		DFLT_MIN_SITE_NUM			= 1;
const boolean	DFLT_ENABLE_LOG_IO			= IFDEBUGELSE(TRUE,FALSE);
const char		DFLT_ERROR_ALERT_COMMAND[]	= "";		// command line to be executed when an error occurs
const char		DFLT_STATS_FORMAT_STR[] 	= "%m:%a: Site=%k; Serial=%5n; HwBin=%02h; SwBin=%S";
const char		DFLT_DATE_FORMAT_STR[]		= "%Y-%m-%d %T";
const double	DFLT_PROG_CNTL_FAIL_DELAY_S	= 10;		// s - sleep time following a ProgramControl failure
const double	DFLT_HNDLR_TIMEOUT_S		= 10;		// s - max time waiting for a part
const long		DFLT_POLLING_INTERVAL		= 20;		// ms - normal polling interval
const long		DFLT_SLOWPOLLING_INTERVAL	= 1000;		// ms - slow polling interval (after handler timeout)
const long		DFLT_POST_BIN_DELAY 		= 0;		// ms - delay after binning until next poll
const long		DFLT_CHECKLINK_INTERVAL 	= 1000; 	// ms - poll interval when waiting for connection
const long		DFLT_BINCOMMSERROR_INTERVAL	= 5000; 	// ms - recovery periodic delay after a comms error interrupts binning
const int		DFLT_MAX_ERROR_COUNT_PER_TEST	= 7;	// EIM gives up if more than this number of errors
const int		DFLT_PRINTING_SEV			= SEV_INFO;	// prints this level and above by default
const int		DFLT_CRITICAL_SEV			= SEV_SEVERE;	// this level and above to critical stream

// Wafer - Default values
const long		DFLT_NEW_WAFER_DELAY_S		= 120;		// s - time till we look for a new wafer after EOW
const long		DFLT_NEW_WAFER_POLL_MS 		= 15000; 	// ms - polling interval after new wafer delay
const boolean	DFLT_EOW_SUMMARY_MODE 		= SUMMARY_NONE;

// Comms - Default values
const char		DFLT_COMMS_BUS_STR[]		= "PH:1";
const char		DFLT_COMMS_CFG_STR[]		= "2,\\n,1";
const long		DFLT_HNDSHK_TIMEOUT_MS		= 2000; // ms - should really be 1s but getting timeouts
const long		DFLT_MSG_CHAR_TIMEOUT_MS	= 2000; // ms
const long		DFLT_MSG_TOTAL_TIMEOUT_MS	= 5000; // ms
const double	DFLT_RETRY_DELAY_S	 		= 0.01;	// secs
const long		DFLT_RECV_SLEEP_US 			= 1000;	// us - polling sleep while waiting for recv
const int		DFLT_MAX_RETRIES			= 3;
const int		MAX_NEWTEST_RETRIES 		= 3;

const double	DFLT_GPIB_TIMEOUT		= 1.0;	// seconds
// ----- end config file defaults -----

// Commands and queries
const char	CMD_BIN__dd[]						= "BIN %d,%d";
const char	CMD_SRQ[]							= "SRQ";
const char	QRY_SRQ[]							= "SRQ?";
const char	QRY_SITES[]							= "SITES?";
const char	QRY_SITES_RSP[]						= "1,2";
const char	QRY_SITES_RSP_NONE[]				= "";
const char	QRY_PH_READY[]						= "READY?";
const char	QRY_PH_WAIT_RSP[]					= "0";
const char	QRY_PH_READY_RSP[]					= "1";
const char	QRY_PH_EOW_RSP[]					= "2";
const char	QRY_PH_EOL_RSP[]					= "3";
const char	QRY_PH_ID[]							= "*IDN?";
const char	QRY_PH_ID_RSP[]						= "IntfSQA";
const char	QRY_CMD_STATUS[]					= "CMD?";
const char	QRY_CMD_STATUS_RSP[]				= "0";
const char	QRY_ECHO[]							= "ECHO?";
//const char	QRY_ECHO_RSP[]					= "";
const char	QRY_PH_SW_REV[]						= "REV?";
const char	QRY_PH_SW_REV_RSP[]					= "1.00";
const char	QRY_STATE[]							= "STATE?";
const char	QRY_STATE_RSP_END_OF_LOT[]			= "END_OF_LOT";
const char	QRY_STATE_RSP_NO_WAFERS[]			= "NO_WAFERS";
const char	QRY_STATE_RSP_PROBING[]				= "PROBING";
const char	QRY_XY_COORDS[]						= "COORD?";
const char	QRY_XY_COORDS_RSP__dd[]				= "%d,%d";
const char	QRY_XY_COORDS_RSP_NONE[]			= "";
const char	QRY_MSITE_INFO[]					= "SITEINFO?";
const char	QRY_MSITE_INFO_RSP_INTRO__d[]		= "%d";
const char	QRY_MSITE_INFO_RSP_SITE__dd[]		= ";%d:0,%d";
const char	QRY_MSITE_INFO_NOT_READY_RSP[]		= "0,0,0";
const char	QRY_WAFER_ID[]       				= "WAFER?"; 	// info for datalog
const char	QRY_WAFER_ID_RSP__d[]       		= "B-1234567-%02d-E6";
const char	QRY_LOT_INFO[]       				= "LOT?"; 	// info for datalog
const char	QRY_LOT_INFO_RSP__d[]       		= "B-1234567-%02d";
const char	QRY_DEV_INFO[]       				= "DEV?";	// for tester wafermapping
const char	QRY_DEV_INFO_RSP[]       			= "dh=200mil:dw=220mil:cx=10:cy=10:flat=D:px=R:py=D:dia=15cm";


// GPIB configuration
// GPIB SRQ bit definitions
enum
{
	START1 = 0x01,	// User 1
	START2 = 0x02,	// User 2
	START3 = 0x04,	// User 3
	START4 = 0x08,	// User 4
	MAV    = 0x10,	// 
	ESR    = 0x20,	// ESR summary - Set when any (ESR & ESE) bit set. Reset by *ESR? or *CLS
	RSV    = 0x40	// service request
};


// Error Codes and Message strings
const char	STR_ERROR_BANNER[] =
        "---------------------------------\n"
        "*****  ****   ****    ***   **** \n"
        "*      *   *  *   *  *   *  *   *\n"
        "*      *   *  *   *  *   *  *   *\n"
        "***    ****   ****   *   *  **** \n"
        "*      *  *   *  *   *   *  *  * \n"
        "*      *   *  *   *  *   *  *   *\n"
        "*****  *   *  *   *   ***   *   *\n"
        "---------------------------------\n";


// generic messages
const char MSG_INIT__sssds[]			= "%s - %s; Compiled: %s; Instance: %d%s";
const char MSG_EXPECT_ACTUAL__sss[]		= "%s - Expected: \"%s\"; Actual: \"%s\"";
const char MSG_EXPECT_ACTUAL__sdd[]		= "%s - Expected: %d; Actual: %d";
const char MSG_MIN_ACTUAL__sdd[]		= "%s - Min: %d; Actual: %d";
const char MSG_MAX_ACTUAL__sdd[]		= "%s - Max: %d; Actual: %d";
const char MSG_MIN_MAX_ACTUAL__sddd[]	= "%s - Min: %d; Max: %d; Actual: %d";
const char MSG_ERR_CODE__sd[]			= "%s - Error code: %d";
const char MSG_CMD_RESULT__sss[]		= "%s - Command: \"%s\"; Result: \"%s\"";
const char MSG_CMD_RESULT__ssd[]		= "%s - Command: \"%s\"; Result: %d";

// informational messages
const char MSG_CONFIG_DONE__s[]			= "Configuration complete for I/O type: %s";
const char MSG_TERMINATE__sdsd[]		= "EIM %sinstance %d terminating on host %s, head %d";
const char MSG_GPIB_HELP[]				= "Verify GPIB device is addressed correctly and powered.\n";
const char MSG_LOAD_CONFIG_FILE__s[]	= "Loading configuration file: \"%s\"";
const char MSG_NO_LOAD_CONFIG_FILE[]	= "No configuration file found; using defaults";
const char MSG_PROGCNTL_FAIL_DELAY__g[]	= "Waiting - ProgramControl failure recovery delay: %gsec.";
const char MSG_NEW_WAFER[]				= "----- New Wafer -----";
const char MSG_END_WAFER[]				= "----- End Wafer -----";
const char MSG_NEW_LOT[]				= "-----  New Lot  -----";
const char MSG_END_LOT[]				= "-----  End Lot  -----";
const char MSG_PH_DEVICE_ID__s[]		= "Prober/Handler Device ID: \"%s\"";
const char MSG_RETRYING[]				= "Retrying operation.";
const char MSG_MODE__s[]				= "EIM running mode: %s.";
const char MSG_NEXT_SERIAL__s[]			= "Next serial number = %s";
const char MSG_NO_CONFIG_SEC__s[]		= "Configuration section not found: [%s]";
const char MSG_NO_CONFIG_SEC__ss[]		= "Configuration section not found: [%s.%s]";

const char MSG_PH_ID_SW_REV__ss[]		= "PH ID: %s, SW Rev: %s";
const char MSG_WAFER_ID__s[]			= "Wafer ID   : \"%s\"";
const char MSG_LOT_INFO__s[]			= "Lot info   : \"%s\"";
const char MSG_DEV_INFO__s[]			= "Device info: \"%s\"";
const char MSG_SITE_INFO__s[]			= "Site info  : %s";
const char MSG_WAFER_XY__s[]			= "Wafer XY   : %s";
const char MSG_WAIT_WAFER[]				= "Waiting for wafer";
const char MSG_WAFER_DELAY__l[]			= "New wafer delay - waiting %ld seconds...";
const char MSG_OCC_SITE_NUM_DUP[]		= "Query sites: Occupied site number duplicated.";
const char MSG_SITE_NUM_TOO_BIG__dd[]	= "Query sites: Site number:%d > Max:%d.";
const char MSG_INPUT_IN_HALT_STATE[]	= "Input received while halted!";

// operational messages
const char MSG_START_WHILE_NOT_READY[]	= "Start signal received while not ready";
const char MSG_USER_START[]				= "User start issued while EIM is running.";
const char MSG_START_FAIL[]				= "start program failed; retrying...";
const char MSG_DUMPING_PART__dd[]		= "Dumping site %d into bin %d.";
const char MSG_EXCEED_BIN__ddd[]		= "Maximum bin (%d) exceeded in site %d; binning to bin %d";
const char MSG_NO_ENDOFTEST[]			= "Program failed to complete; resetting...";
const char MSG_BRK_NO_ENDOFTEST[]		= "Program failed to complete but breakpoint is enabled; waiting...";
const char MSG_COMPLETED_INTR_BINNING[]	= "Completed interrupted binning.";
const char MSG_OPVAR_READ__ss[] 		= "OpVar %s = \"%s\"";
const char MSG_OPVAR_NOT_FOUND__ss[] 	= "OpVar %s not found; default = \"%s\"";
const char MSG_COMMS_ERROR_BINNING[]	= "Communications error while binning.";
const char MSG_NO_DATA[]				= "Expected data is missing";
const char MSG_EOT_UNEXPECTED_STATE__s[]= "EndOfTest not in expected state; State=";
const char MSG_TEST_ALREADY_STARTED__s[]= "Test already started; State=";
const char MSG_COMPLETE[]				= "Operation complete";
const char MSG_MSITEINFO_COMPLETE__s[]	= "Get MultiSite Info complete; success=%s";
const char MSG_ENTRYPOINT_EXIT[]		= "Exiting entry point";

	//	test-site releated
const char MSG_TOO_MANY_SITES[]			= "More sites requested than are loaded in the program.";
const char MSG_PROG_SITE_NO_EIM_SITE__d[]= "Program indicates site occupied when EIM does not; site = %d";
const char MSG_NO_SITES_LOADED[]		= "No sites are loaded in the program";
const char MSG_NO_SITES_SELECTED[]		= "No sites are selected in the program";
const char MSG_INVALID_SITE__d[]		= "Invalid site number: %d";
const char MSG_NO_SITES_TO_SELECT__d[]	= "No sites to select; %d loaded site(s)";

// I/O related messages
const char MSG_INTERFACE_DOWN__s[]		= "Communications down; unrecoverable: %s";
const char MSG_COMMS_INIT_COMPLETE[]	= "Communications initialization complete";
const char MSG_COMMS_FAIL__s[]			= "Communications error: %s";
const char MSG_COMMS_FAIL__sss[]		= "Failure trying to %s %s device:\n\t%s";
const char MSG_BAD_COMMS_TYPE__s[]		= "Bad communications I/O type: \"%s\"";
const char MSG_COMMS_CREATE_FAIL__s[]	= "Failure creating communications object: %s.";
const char MSG_COMMS_CREATE_NO_HW__s[]	= "Failure creating communications object: %s. Missing hardware.";
const char MSG_COMMS_INVALID__s[]		= "Communications object is invalid: %s";
const char MSG_COMMS_CONFIG__s[]		= "Failure configuring communications object: %s";
const char MSG_NO_CONNECTION[]			= "Prober/Handler not detected. Waiting...";
const char MSG_CONNECTED[]				= "Connection established.";
const char MSG_PARSING_MSG__s[]			= "Parsing message: \"%s\"";
const char MSG_DATA_NOT_AVAIL__s[]		= "Required data not available for query: \"%s\"";
const char MSG_WRONG_DEVICE_EXPCT__ss[]	= "Incorrect device connected; expecting: \"%s\"; got: \"%s\"";
const char MSG_GPIB_CFG_FAIL_ESR__X[]	= "GPIB configuration failed ESR=0x%2.2X";
const char MSG_CMD_VERIFY_FAIL__ss[] 	= "Command verify failed: sent: \"%s\"; echo: \"%s\"";
const char MSG_CMD_FAIL__sd[] 			= "Command \"%s\" failed, code %d";

// device/function messages
const char MSG_DEV_NOT_READY[]			= "Device not ready";
const char MSG_PH_NOT_READY[]			= "Prober/Handler not ready!";
const char MSG_EVXA_FAIL__sds[]			= "Function failed: ProgramControl::%s; status=(%d) %s";
const char MSG_START_TIMER_FAIL__d[]	= "StartTimer function failed on id %d";
const char MSG_STOP_TIMER_FAIL__d[]		= "StopTimer function failed on id %d";

// debug messages
#ifdef DEBUG_TEST_SIM
const char MSG_DEBUG_TEST_SIM__s[]		=
	"\n"
	"<<<************************ NOTICE ************************>>>\n"
	"\tRunning %s in debug test simulation mode.\n"
	"<<<********************************************************>>>\n";
#endif

// messages used within LogEvent in calls to LogMsg
const char MSG_WARN_COMMS_LOST[] 		= "WARNING: Communications lost. Trying to re-establish link.";
const char MSG_EXCEED_MAX_ERR_TEST[]	= "Exceeded max error count per test. HALTING.";
const char MSG_HALT_ON_ERROR[]			= "Halt on error mode. HALTING.";

// misc
const char MSG_I_AM_DEFAULT_EIM[]		= " - Default EIM";
const char MSG_ERR_INST_SIG_HNDLR[]		= "error installing signal handler";

// context strings
const char STR_OPEN[]  			 		= "open";
const char STR_CLOSE[] 			 		= "close";
const char STR_READ[]  			 		= "read";
const char STR_WRITE[]  				= "write";
const char STR_IOCTL[]  			    = "ioctl";
const char STR_FLUSH[]  			    = "flush";
const char STR_CONFIG[]  			    = "configure";
const char STR_INIT[]  			    	= "initialize";
const char STR_TRANS[]  			    = "transact";
const char STR_COMMS[]  			    = "communications";
const char STR_EXCEED_MAX_RETRIES[]     = "Exceeded max retries";
const char STR_NO_RETRIES[] 		    = "Retries disabled";
const char STR_WILL_RETRY[] 		    = "Retrying";
const char STR_TRY_RECOVER[] 		    = "Trying to recover...";
const char STR_NO_RECOVER[] 		    = "CANNOT RECOVER. Need operator";
const char STR_GPIB[] 		    		= "GPIB";
const char STR_SERIAL[] 		    	= "Serial";
const char STR_PIPE[] 		    		= "Pipe";
const char STR_SOCKET[] 		    	= "Socket";
// end of messages


// Event causer codes (specify the system involved)
enum
{
	EVENT_NONE,		// Nothing specific/unknown
	EVENT_USER,		// Related to operator actions
	EVENT_DATA,		// Related to unacceptable data
	EVENT_GEN,		// General top level operations of the class
	EVENT_IO,		// Input/Output operation/device
	EVENT_OS,		// Operating system
	EVENT_DEV,   	// Some device other than I/O (prober/handler)
	EVENT_IPC,   	// Inter-Process Communication (aka RPC)
	EVENT_SUBMOD,	// A sub-module
	EVENT_PROGCTL,	// Program Control
	EVENT_MAX		// End-of-list marker (no values beyond this)
};

// Event causer codes (specify the system involved)
const char * EventTypeStr[] =
{
	"",
	"USER",
	"DATA",
	"GEN",
	"I/O",
	"OS",
	"DEV",
	"IPC",
	"SUBMOD",
	"PROGCTL",
	""
};

// Macros for LogEvent calls - these simplify calls by building an argument list.
//                                  	Line      Type Code 			  Format Text,...
// internal error messages
#define LMSG_UNDEF_CASE__d				__LINE__, EVENT_DATA,		  MSG_UNDEF_CASE__d

// fatal error messages
#define LMSG_INTERFACE_DOWN__s			__LINE__, EVENT_IO, 		  MSG_INTERFACE_DOWN__s

// severe errors
#define LMSG_BAD_COMMS_TYPE__s 			__LINE__, EVENT_IO, 		  MSG_BAD_COMMS_TYPE__s
#define LMSG_COMMS_CREATE_FAIL__s 		__LINE__, EVENT_IO, 		  MSG_COMMS_CREATE_FAIL__s
#define LMSG_COMMS_CREATE_NO_HW__s 		__LINE__, EVENT_IO, 		  MSG_COMMS_CREATE_NO_HW__s
#define LMSG_COMMS_INVALID__s 			__LINE__, EVENT_IO, 		  MSG_COMMS_INVALID__s
#define LMSG_COMMS_CONFIG__s 			__LINE__, EVENT_IO, 		  MSG_COMMS_FAIL__sss, STR_CONFIG, STR_COMMS
#define LMSG_GPIB_CFG_FAIL_ESR__X 		__LINE__, EVENT_IO, 		  MSG_GPIB_CFG_FAIL_ESR__X
#define LMSG_EVXA_FAIL__sds				__LINE__, EVENT_PROGCTL,	  MSG_EVXA_FAIL__sds
#define LMSG_START_TIMER_FAIL__d		__LINE__, EVENT_PROGCTL,	  MSG_START_TIMER_FAIL__d 
#define LMSG_NO_SITES_LOADED			__LINE__, EVENT_GEN,		  MSG_NO_SITES_LOADED
#define LMSG_NO_SITES_SELECTED			__LINE__, EVENT_GEN,		  MSG_NO_SITES_SELECTED__d, LoadedSitesCount
#define LMSG_NO_ENDOFTEST				__LINE__, EVENT_GEN,		  MSG_NO_ENDOFTEST, LoadedSitesCount
#define LMSG_NO_CONFIG_SEC__s			__LINE__, EVENT_GEN,		  MSG_NO_CONFIG_SEC__s
#define LMSG_NO_CONFIG_SEC__ss			__LINE__, EVENT_GEN,		  MSG_NO_CONFIG_SEC__ss

// errors
#define LMSG_COMMS__s					__LINE__, EVENT_IO, 		  MSG_COMMS_FAIL__s
#define LMSG_PARSING_MSG__s 			__LINE__, EVENT_DATA,		  MSG_PARSING_MSG__s
#define LMSG_TOO_MANY_SITES__dd 		__LINE__, EVENT_DATA,		  MSG_MAX_ACTUAL__sdd, MSG_TOO_MANY_SITES
#define LMSG_INVALID_SITE__d 			__LINE__, EVENT_DATA,		  MSG_INVALID_SITE__d
#define LMSG_DATA_NOT_AVAIL__s 			__LINE__, EVENT_IO, 		  MSG_DATA_NOT_AVAIL__s
#define LMSG_WRONG_DEVICE_EXPCT__ss 	__LINE__, EVENT_IO, 		  MSG_WRONG_DEVICE_EXPCT__ss
#define LMSG_PROG_SITE_NO_EIM_SITE__d	__LINE__, EVENT_GEN,		  MSG_PROG_SITE_NO_EIM_SITE__d
#define LMSG_CMD_VERIFY_FAIL__ss 		__LINE__, EVENT_IO, 		  MSG_CMD_VERIFY_FAIL__ss
#define LMSG_CMD_FAIL__sd 				__LINE__, EVENT_IO, 		  MSG_CMD_FAIL__sd
#define LMSG_NO_DATA 					__LINE__, EVENT_IO, 		  MSG_NO_DATA

// warnings
#define LMSG_DEV_NOT_READY				__LINE__, EVENT_DEV,		  MSG_DEV_NOT_READY
#define LMSG_PH_NOT_READY				__LINE__, EVENT_DEV,		  MSG_PH_NOT_READY
#define LMSG_START_WHILE_NOT_READY		__LINE__, EVENT_GEN,		  MSG_START_WHILE_NOT_READY
#define LMSG_STOP_TIMER_FAIL__d			__LINE__, EVENT_PROGCTL,	  MSG_STOP_TIMER_FAIL__d
#define LMSG_USER_START					__LINE__, EVENT_USER,		  MSG_USER_START
#define LMSG_DUMPING_PART__dd			__LINE__, EVENT_GEN,		  MSG_DUMPING_PART__dd
#define LMSG_EXCEED_BIN__ddd			__LINE__, EVENT_GEN,		  MSG_EXCEED_BIN__ddd
#define LMSG_START_FAIL					__LINE__, EVENT_PROGCTL,	  MSG_START_FAIL
#define LMSG_BRK_NO_ENDOFTEST			__LINE__, EVENT_PROGCTL,	  MSG_BRK_NO_ENDOFTEST
#define LMSG_OCC_SITE_NUM_DUP			__LINE__, EVENT_DATA,		  MSG_OCC_SITE_NUM_DUP
#define LMSG_SITE_NUM_TOO_BIG__dd		__LINE__, EVENT_DATA,		  MSG_SITE_NUM_TOO_BIG__dd
#define LMSG_COMMS_ERROR_BINNING		__LINE__, EVENT_DATA,		  MSG_COMMS_ERROR_BINNING

// notices
#define LMSG_TERMINATE__sdsd			__LINE__, EVENT_GEN,		  MSG_TERMINATE__sdsd
#define LMSG_NO_CONNECTION				__LINE__, EVENT_IO, 		  MSG_NO_CONNECTION
#define LMSG_CONNECTED					__LINE__, EVENT_IO, 		  MSG_CONNECTED
#define LMSG_COMPLETED_INTR_BINNING		__LINE__, EVENT_GEN,		  MSG_COMPLETED_INTR_BINNING
#define LMSG_INPUT_IN_HALT_STATE		__LINE__, EVENT_GEN,		  MSG_INPUT_IN_HALT_STATE
#define LMSG_NO_SITES_TO_SELECT__d		__LINE__, EVENT_GEN,		  MSG_NO_SITES_TO_SELECT__d
#define LMSG_INIT__sds					__LINE__, EVENT_GEN,		  MSG_INIT__sssds, STR_REV_NUM, STR_REV_DATE

// informational notices
#define LMSG_NEW_WAFER					__LINE__, EVENT_GEN,		  MSG_NEW_WAFER
#define LMSG_NEW_LOT					__LINE__, EVENT_GEN,		  MSG_NEW_LOT
#define LMSG_END_WAFER					__LINE__, EVENT_GEN,		  MSG_END_WAFER
#define LMSG_END_LOT					__LINE__, EVENT_GEN,		  MSG_END_LOT
#define LMSG_CONFIG_DONE__s				__LINE__, EVENT_GEN,		  MSG_CONFIG_DONE__s
#define LMSG_GPIB_HELP					__LINE__, EVENT_GEN,		  MSG_GPIB_HELP
#define LMSG_COMMS_INIT_COMPLETE		__LINE__, EVENT_GEN,		  MSG_COMMS_INIT_COMPLETE
#define LMSG_LOAD_CONFIG_FILE__s 		__LINE__, EVENT_GEN,		  MSG_LOAD_CONFIG_FILE__s
#define LMSG_NO_LOAD_CONFIG_FILE 		__LINE__, EVENT_GEN,		  MSG_NO_LOAD_CONFIG_FILE
#define LMSG_PROGCNTL_FAIL_DELAY__g		__LINE__, EVENT_GEN,		  MSG_PROGCNTL_FAIL_DELAY__g
#define LMSG_DEVICE_ID__s				__LINE__, EVENT_NONE,		  MSG_PH_DEVICE_ID__s
#define LMSG_RETRYING					__LINE__, EVENT_NONE,		  MSG_RETRYING
#define LMSG_MODE__s					__LINE__, EVENT_NONE,		  MSG_MODE__s
#define LMSG_NEXT_SERIAL__s				__LINE__, EVENT_NONE,		  MSG_NEXT_SERIAL__s
#define LMSG_OPVAR_READ__ss				__LINE__, EVENT_NONE,		  MSG_OPVAR_READ__ss
#define LMSG_OPVAR_NOT_FOUND__ss		__LINE__, EVENT_NONE,		  MSG_OPVAR_NOT_FOUND__ss
#define LMSG_PH_ID_SW_REV__ss			__LINE__, EVENT_NONE,		  MSG_PH_ID_SW_REV__ss
#define LMSG_WAFER_ID__s				__LINE__, EVENT_NONE,		  MSG_WAFER_ID__s
#define LMSG_LOT_INFO__s				__LINE__, EVENT_NONE,		  MSG_LOT_INFO__s
#define LMSG_DEV_INFO__s				__LINE__, EVENT_NONE,		  MSG_DEV_INFO__s
#define LMSG_SITE_INFO__s				__LINE__, EVENT_NONE,		  MSG_SITE_INFO__s
#define LMSG_WAFER_XY__s				__LINE__, EVENT_NONE,		  MSG_WAFER_XY__s
#define LMSG_WAIT_WAFER					__LINE__, EVENT_NONE,		  MSG_WAIT_WAFER
#define LMSG_WAFER_DELAY__l				__LINE__, EVENT_NONE,		  MSG_WAFER_DELAY__l

// debug messages
#define LMSG_EOT_UNEXPECTED_STATE		__LINE__, EVENT_NONE,		  MSG_EOT_UNEXPECTED_STATE__s, StateEnumStr[State]
#define LMSG_TEST_ALREADY_STARTED		__LINE__, EVENT_NONE,		  MSG_TEST_ALREADY_STARTED__s, StateEnumStr[State]
#define LMSG_COMPLETE					__LINE__, EVENT_NONE,		  MSG_COMPLETE
#define LMSG_MSITEINFO_COMPLETE__s		__LINE__, EVENT_NONE,		  MSG_MSITEINFO_COMPLETE__s
#define LMSG_ENTRYPOINT_EXIT			__LINE__, EVENT_NONE,		  LMSG_ENTRYPOINT_EXIT
#define LMSG_DUMMY__s					__LINE__, EVENT_NONE,		  "%s"

// NOTE: must correspond with State enum
const char * StateEnumStr[] =
{
	"HALT",
	"ERROR",
	"INIT",
	"READY",
	"RESET",
	"PROG_START",
	"PROG_START_USER",
	"PROG_RUNNING",
	"PROG_RUNNING_USER",
	"PROG_COMPLETE",
	"BINNING",
	"WAIT_NEW_WAFER",
	"NEW_WAFER_POLL",
	""
};

// this message cannot be sent via writeln since test head connection is req'd for that!
const char STR_TESTHDCONNFN_FAIL[]		= "Function failed: TestheadConnection::";


// static class variables
int 	IntfSQA::InstanceCount = 0;

// static debug simulation variables
#if defined (DEBUG_TEST_SIM)
int SimSRQ = RSV | START1;
#endif



/*****************************************************************************
* *** Code for handling GPIB simulation w/o hardware installed ***
*	Must fake the call to ExtIntfInput when SIGUSR1(2) occurs. Normally foreman
*	picks up the interrupt and makes the call. The interrupt is normally sent
*	when SRQ is set
*
*	This can also be simulated by calling the ExtIntfInput function directly
*	using Comms->GetGpib()->sim()->sim_eim_input(ProgramControl*, char).
*	The Comms->GetGpib()->sim()->sim_eim_input(char) function generates
*	SIGUSR1/2.
*****************************************************************************/
evm_BaseExtIntfMethod* eim_object;
ProgramControl* m_program; // module level pointer set by log_ep at each entry point

extern "C" void sig_handler(int sig)
{
	const char* signame;
	switch (sig)
	{
		case SIGUSR1:	signame = "SIGUSR1";
			eim_object->ExtIntfInput(m_program, 1, 0, 0); // head 1
			break;
		case SIGUSR2:	signame = "SIGUSR2";
			eim_object->ExtIntfInput(m_program, 2, 0, 0); // head 2
			break;
		default:		signame = "a";
			break;
	}
	DBGV_MSG5("Caught ", signame, " signal (", sig, ").");
}

void install_signal_handler()
{
	DBG_MSG("Registering signal handler");
	struct sigaction newact;
	newact.sa_handler = sig_handler;	// set handler
	sigemptyset(&newact.sa_mask);		// no additional signals blocked
	newact.sa_flags = SA_RESTART;		// no EINTR for this signal
	int               rval = sigaction(SIGUSR1, &newact, NULL);
	if (rval != -1) { rval = sigaction(SIGUSR2, &newact, NULL); }
	if (rval == -1)
	{	perror(MSG_ERR_INST_SIG_HNDLR);
	}
}



/*****************************************************************************
* *** Misc routines ***
*****************************************************************************/

// Scans optstr for optchr; if found and not preceded by '-' returns TRUE, else FALSE.
boolean get_option_bool(const char* optstr, char optchr);
boolean get_option_bool(const char* optstr, char optchr)
{
	boolean flag = FALSE;
	if (optstr)
	{
		const char *pch = strchr(optstr, optchr);
		if (pch)
		{	if (--pch >= optstr)
			{	if (*pch != '-') { flag = TRUE; }
			}
			else { flag = TRUE; }
		}
	}
	return flag;
}



// Entry Point logging
struct ep_table_entry
{
	int 		id;
	const char* name;
	int 		count;
	zstr*		pcommand;
};

ep_table_entry ep_table[] =
{	// id, name, count, pcommand
	{ evm_BaseExtIntfMethod::EXTINTF_INIT,				"ExtIntfInit",				0, 0 },
	{ evm_BaseExtIntfMethod::EXTINTF_INPUT,				"ExtIntfInput",				0, 0 },
	{ evm_BaseExtIntfMethod::EXTINTF_EXIT,				"ExtIntfExit",				0, 0 },
	{ evm_BaseExtIntfMethod::START_TEST, 				"StartTest",				0, 0 },
	{ evm_BaseExtIntfMethod::END_OF_TEST,				"EndOfTest",				0, 0 },
	{ evm_BaseExtIntfMethod::RESETTING,					"Resetting",				0, 0 },
	{ evm_BaseExtIntfMethod::END_OF_RESET,				"EndOfReset",				0, 0 },
	{ evm_BaseExtIntfMethod::TEST_PROG_STATE_CHANGE,	"ChangeState",				0, 0 },
	{ evm_BaseExtIntfMethod::LOADING_TEST_PROG,			"LoadTestProg",				0, 0 },
	{ evm_BaseExtIntfMethod::END_OF_LOAD_TEST_PROG,		"EndLoadTestProg",			0, 0 },
	{ evm_BaseExtIntfMethod::SAVING_TEST_PROG,			"SaveTestProg",				0, 0 },
	{ evm_BaseExtIntfMethod::END_OF_SAVE_TEST_PROG,		"EndSaveTestProg",			0, 0 },
	{ evm_BaseExtIntfMethod::DELETING_TEST_PROG, 		"DeletingTestProg",			0, 0 },
	{ evm_BaseExtIntfMethod::END_OF_DELETE_TEST_PROG,	"EndDeleteTestProg",		0, 0 },
	{ evm_BaseExtIntfMethod::ERROR_REPORT,				"ErrorReport",				0, 0 },
	{ evm_BaseExtIntfMethod::EVXIO_MESSAGE,				"EvxioMessage",				0, 0 },
	{ evm_BaseExtIntfMethod::EXTINTF_CHANGE_DLOG,		"ExtIntfChangeDlog",		0, 0 },
	{ evm_BaseExtIntfMethod::EXTINTF_SOCKET_CONNECT,	"ExtIntfSocketConnection",	0, 0 },
	{ evm_BaseExtIntfMethod::EXTINTF_SEND_COMMAND,		"ExtIntfSendCommand",		0, 0 },
	{ evm_BaseExtIntfMethod::EXTINTF_GET_DATA,			"ExtIntfGetData",			0, 0 },
	{ evm_BaseExtIntfMethod::EXTINTF_TIMER_EXPIRE,		"ExtIntfTimerExpire",		0, 0 },
    { 0, "Unlisted", 0, 0 } // end of table marker
};

ep_table_entry& lookup_ep(int id);
ep_table_entry& lookup_ep(int id)
{
	int i = 0;
	for (; ; ++i)
	{	if (ep_table[i].id == id || ep_table[i].id == 0) { break; }
	}
	return ep_table[i];
}

inline const char* get_ep_name(int id)
{
	return lookup_ep(id).name;
}

inline int& get_ep_count(int id)
{
	return lookup_ep(id).count;
}

// simple class to print when it goes out of context
class ep_exit
{
public:
	ep_exit(ostream& ost) { pouts = &ost; }
	~ep_exit() { *pouts << "\n<<<<<\n"; }
private:
	ostream *pouts;
};

void IntfSQA::log_ep(int id, ProgramControl* program, const char* arglist)
{
	m_program = program; // module level ProgramControl pointer for global routines etc.
	program->clearStatus();
	ep_table_entry& ep_data = lookup_ep(id);
	int count = ++ep_data.count;
	if (LogEntryPoints) { lout() << "\n>>>>> EP:" << count << "\t:" << ep_data.name << "(" << program << ", " << arglist << ")\n"; }
	if (ep_data.pcommand && !ep_data.pcommand->empty())
	{	system(ep_data.pcommand->c_str());
	}
}

void IntfSQA::PrintEPStats()
{
	zstr buf;
	buf << STR_MODULE_NM << " Entry Point Statistics:\n"
	    << "\tCalls\tName\n"
	    << "\t-----\t----\n";
	for (int i = 0; ; ++i)
	{	buf << '\t' << ep_table[i].count << '\t' << ep_table[i].name << "\n";
		if (ep_table[i].id == 0) { break; } // end of table
	}
	PutStr(buf);
}

#define LOG_EP1(id,a)			ep_exit __ep__(lout()); zstr args; args << (a); log_ep(id, program, args.c_str())
#define LOG_EP2(id,a,b)			ep_exit __ep__(lout()); zstr args; args << (a) << ", " << (b); log_ep(id, program, args.c_str())
#define LOG_EP3(id,a,b,c)		ep_exit __ep__(lout()); zstr args; args << (a) << ", " << (b) << ", " << (c); log_ep(id, program, args.c_str())
#define LOG_EP4(id,a,b,c,d)		ep_exit __ep__(lout()); zstr args; args << (a) << ", " << (b) << ", " << (c) << ", " << (d); log_ep(id, program, args.c_str())
#define LOG_EP5(id,a,b,c,d,e)	ep_exit __ep__(lout()); zstr args; args << (a) << ", " << (b) << ", " << (c) << ", " << (d) << ", " << (e); log_ep(id, program, args.c_str())
#define LOG_EP6(id,a,b,c,d,e,f)	ep_exit __ep__(lout()); zstr args; args << (a) << ", " << (b) << ", " << (c) << ", " << (d) << ", " << (e) << ", " << (f); log_ep(id, program, args.c_str())



/*****************************************************************************
* *** IntfSQA - constructor/destructor routines ***
*****************************************************************************/
// Called by constructor
void	IntfSQA::init_local_member_data()
{
	// check environment variable to set log file
	pLogStream = &cerr;
	pLogFileStream = 0;
	lout(getenv(STR_LOG_FILE_ENVVAR_NAME)); // 0 (NULL) will set the stream to cerr

	LOGENTRY("init_local_member_data");
	++InstanceCount;		// keep track of EIM instances
	AutoStart		= DFLT_AUTO_START;
	DefaultEim		= FALSE;
	DoRestart 		= FALSE;
	CommsOk 		= TRUE;
	LotInfoOk 		= FALSE;
	WaferInfoOk 	= FALSE;
	MultiSiteInfoOk = FALSE;
	EnableMessages  = TRUE;	// initially true so that we get the version message
	PrintStatistics = FALSE;
	LogMessages 	= IFDEBUGELSE(TRUE, FALSE);
	LogEntryPoints 	= TRUE;
	InitOnReset 	= FALSE;
	PopErrorWindow  = FALSE;
	Error 			= FALSE;
	HaltOnError 	= FALSE;
	ProgCntlFailRecoveryDelay_s = DFLT_PROG_CNTL_FAIL_DELAY_S;
	TestProgramLoaded = FALSE;
	ErrorCount = 0;
	LoadedSitesCount = 0;
	OccupiedSitesCount = 0;
	OccupiedSitesCountMax = 0;
	SelectedSitesCount = 0;
	MaxOccupiedSiteNum = 0;
	// offset=1 if 1st site=0, 0 if 1st site=1
	SiteNumOffset = (DFLT_MIN_SITE_NUM == 0) ? 1 : 0;
	LoadedSites = 0;
	OccupiedSites = new int[ev_MaxSite+1];
	SelectedSites = new int[ev_MaxSite+1];
	XCoordOffsets = new int[ev_MaxSite+1];
	YCoordOffsets = new int[ev_MaxSite+1];
	EndOfWafer = FALSE;
	EndOfProduct = FALSE;
	NewWaferDelay_s = DFLT_NEW_WAFER_DELAY_S;
	NewWaferPollInterval_ms = DFLT_NEW_WAFER_POLL_MS;
	EOWSummaryMode = DFLT_EOW_SUMMARY_MODE;
	SetState(READY);

	TestHeadConn = 0;
	EvxStreams = DFLT_EVX_STREAMS;
	EvxStreamsCritical = 0; // by default do not use
	PrintingSeverity  = DFLT_PRINTING_SEV;
	CriticalSeverity = DFLT_CRITICAL_SEV;

	VerifyCommandAction	= TRUE;
	VerifyCommandString	= FALSE;
	Polling	= FALSE;

	HandlerTimeout_s = 0.0;
	PollingInterval_ms = 0L;
	SlowPollingInterval_ms = 0L;
	CheckLinkInterval_ms = 0L;
	BinCommsErrorInterval_ms = 0L;
	PostBinDelay_ms = 0L;

	CommsMode = NON_POLLING_MODE;

	DumpBin = 0;
	MaxBin = 0;
	ExceedBin = 0;

	ProfileTestTime = FIRST_RUN;

#ifdef DEBUG_TEST_SIM
	InitOnReset = TRUE;
#endif
}



// Called by destructor
void	IntfSQA::free_local_member_data()
{
	LOGENTRY("free_local_member_data");
	if (LogEntryPoints) { PrintEPStats(); }

	LogEvent(SEV_NOTICE, LMSG_TERMINATE__sdsd, DefaultEim ? "default " : "", InstanceCount, HostName.c_str(), Head);
	if (OccupiedSites) { delete[] OccupiedSites; }
	if (SelectedSites) { delete[] SelectedSites; }
	if (XCoordOffsets) { delete[] XCoordOffsets; }
	if (YCoordOffsets) { delete[] YCoordOffsets; }
	if (Comms)         { delete Comms; }
	--InstanceCount;	// keep track of EIM instances
	lout(0);	// delete the log stream if allocated
}



//////////////////////////////////////////////////////////////////////////////
//		EIM Support Functions
//////////////////////////////////////////////////////////////////////////////



/*****************************************************************************
* *** EVXA_IsError ***
*
*  DESCRIPTION:
*	Checks EVXA return values & logs error if the EVXA status is not OK.
*	Returns TRUE if an error occured.
*****************************************************************************/
boolean IntfSQA::EVXA_IsError(ProgramControl* program, EVXAStatus status, const char* context)
{
	if (LogEntryPoints) { lout() << "ProgramControl::" << context << "()\n"; }
	if (status != EVXA::OK)
	{	LogEvent(SEV_SEVERE, LMSG_EVXA_FAIL__sds, context, status, EVXA::codeString(status));
		program->clearStatus();
		if (status == EVXA::NO_ENVIF)
		{	SetState(HALT);
		}
		else if (ProgCntlFailRecoveryDelay_s > 0.0)
		{	LogEvent(SEV_INFO, LMSG_PROGCNTL_FAIL_DELAY__g, ProgCntlFailRecoveryDelay_s);
			s_sleep(ProgCntlFailRecoveryDelay_s);
		}
		return TRUE;
	}
	return FALSE;
}

inline boolean IntfSQA::EVXA_IsError(ProgramControl* program, const char* context)
{
	return EVXA_IsError(program, program->getStatus(), context);
}



/*****************************************************************************
* *** LookupOpVar ***
*
*  DESCRIPTION:
*	This is used because getOpVar bug causes seg vio if called after reset.
*	Returns 0 if opvar is not found.
*****************************************************************************/
OpVarStruct* IntfSQA::LookupOpVar(ProgramControl* program, const char* name)
{
	if (!TestProgramLoaded) { return 0; }
	int num_opvars = program->getNumOpVars();
	if (EVXA_IsError(program, "getNumOpVars")) { return 0; }
	if (num_opvars > 0)
	{	OpVarStruct *pov = program->getOpVarList();
		if (EVXA_IsError(program, "getOpVarList")) { return 0; }
		for (int i = 0; i < num_opvars; i++, pov++)
		{	if (strcmp(pov->name, name) == 0)
			{	return pov;
			}
		}
	}
	return 0;
}


// Returns default_val if opvar is not found.
const char* IntfSQA::GetOpVarStr(ProgramControl* program, const char* name, const char* default_val)
{
	ASSERT(name != NULL);
#if defined (USE_GETOPVARLIST)
	OpVarStruct *pov = LookupOpVar(program, name);
	if (pov)
	{	char *str = pov->value_expression;
		if (*str == '\'')	// trim quotes
		{	++str;
			char *p = strchr(str, '\'');
			if (p) { *p = '\0'; }
		}
		LogEvent(SEV_INFO, LMSG_OPVAR_READ__ss, name, str);
		return str;
	}
	else
	{	LogEvent(SEV_INFO, LMSG_OPVAR_NOT_FOUND__ss, name, EV_NS(default_val));
		return default_val;
	}
#else
	if (!TestProgramLoaded) { return default_val; }
	const char* str = program->getExpression(name, EVX_SHOW_VALUE);
	if (EVXA_IsError(program, "getExpression") || !str || *str == '\0') { str = default_val; }
	return str;
#endif
}



/*****************************************************************************
* *** Timer cover functions ***
*****************************************************************************/
boolean IntfSQA::OneShotTimer_ms(int timerId, long timer_msec)
{
	DBG_FUNC2("OneShotTimer_ms", timerId, timer_msec);
	if (timer_msec <= 0) { return FALSE; }
	timespec ts = msec_to_timespec(timer_msec);
	if (!CreateTimer(timerId, Head, ts.tv_sec, ts.tv_nsec, FALSE))
	{	LogEvent(SEV_SEVERE, LMSG_START_TIMER_FAIL__d, timerId);
		evm_BaseExtIntfMethod::StopTimer(timerId); // stop in case its a dupicate timer
		return FALSE;
	}
	return TRUE;
}

boolean IntfSQA::PeriodicTimer_ms(int timerId, long timer_msec)
{
	DBG_FUNC2("PeriodicTimer_ms", timerId, timer_msec);
	if (timer_msec < TIMER_MIN_PERIODIC_MS) { timer_msec = TIMER_MIN_PERIODIC_MS; }
	timespec ts = msec_to_timespec(timer_msec);
	if (!CreateTimer(timerId, Head, ts.tv_sec, ts.tv_nsec, TRUE))
	{	LogEvent(SEV_SEVERE, LMSG_START_TIMER_FAIL__d, timerId);
		evm_BaseExtIntfMethod::StopTimer(timerId); // stop in case its a dupicate timer
		return FALSE;
	}
	return TRUE;
}

boolean IntfSQA::StopTimer(int timerId)
{
	DBG_FUNC1("StopTimer", timerId);
	if (!evm_BaseExtIntfMethod::StopTimer(timerId))
	{	LogEvent(SEV_WARN, LMSG_STOP_TIMER_FAIL__d, timerId);
		return FALSE;
	}
	return TRUE;
}



/*****************************************************************************
* *** ClrError ***
*
*  DESCRIPTION:
*	Clears error condition.
*****************************************************************************/
inline void IntfSQA::ClrError()
{	Error = FALSE;
	if (Comms) { Comms->ClrError(); }
}



/*****************************************************************************
* *** LogEvent ***
*
* DESCRIPTION:
* Logs error or informational events.
*****************************************************************************/
void IntfSQA::LogEvent(int sev, int line, int type, const char *format ...)
{
	LOGENTRY("LogEvent");
	ASSERT(sev >= SEV_DEBUG && sev <= SEV_INTERNAL);
	if (sev == SEV_DEBUG && sev < PrintingSeverity)
	{	return; // quick exit for debug messages when not debugging
	}
	if (sev >= SEV_ERROR)
	{	++ErrorCount;
		++ErrorCountPerTest;
		DBG_VAL(ErrorCountPerTest);
	}

	zstr MsgBuf(ERROR_BUF_SIZE);
	if (sev < SEV_NOTICE)
	{	MsgBuf << STR_MODULE_NM << ":" << Head << ": ";
		if (*SeverityStr[sev] != '\0') { MsgBuf << ": " << SeverityStr[sev] << ": "; }
	}
	else
	{	// add time stamp etc.
		char DateTime[DATETIME_BUF_SIZE];
		time_t tt = time(0);
        tm t;
		strftime(DateTime, DATETIME_BUF_SIZE-1, DateFormatStr, localtime_r(&tt, &t));
		MsgBuf << STR_MODULE_NM << ": line " << line << ": host " << HostName << ": head " << Head
	    	   << ": state " << StateEnumStr[State] << ": " << DateTime << "\n\t"
			   << SeverityStr[sev] << ':' << EventTypeStr[type] << ": ";
	}
	if (format)
	{
		va_list argp;
		va_start(argp, format);
		MsgBuf.vsprintf(format, argp);
		va_end(argp);
	}

	unsigned long stream_list = EvxStreams;
	if (sev >= CriticalSeverity)
	{	stream_list |= EvxStreamsCritical;
	}
	// do error processing & output the message to the evxio/log stream(s)
	if (sev >= SEV_ERROR)
	{
		// only includes the big ERROR banner if it is the 1st new error
		if (!Error)
		{	zstr ErrorMsg = STR_ERROR_BANNER + MsgBuf;
			PutStr(stream_list, ErrorMsg);
			// if so enabled & 1st occurance of error then pop the message window
			if (PopErrorWindow) { PopMessageWindow(MsgBuf); }
		}
		else
		{	PutStr(stream_list, MsgBuf);
		}
		// set the error flag so that we know we have already given the banner etc
		Error = TRUE;

		// perform the OS error alert command
		if (!ErrorAlertCommand.empty()) { system(ErrorAlertCommand); }

		// perform clean up operations
		if (Comms && Comms->IsError())
		{
			DBG_MSG("Comms error");
			Comms->ClrError();
			if (Comms->IsValid())
			{	Comms->FlushRecv();
				Comms->FlushSend();
			}
			if (LinkEstablished && !Comms->CheckLink())
			{	LogMsg(MSG_WARN_COMMS_LOST); // Use LogMsg; must not call self!
				LinkEstablished = FALSE;
				if (!HaltOnError)
				{	SetPollingTimer(CheckLinkInterval_ms);
				}
			}
		}

		if (sev >= SEV_FATAL)
		{	SetState(HALT);
		}
		else if (HaltOnError)
		{	LogMsg(MSG_HALT_ON_ERROR); // Use LogMsg; must not call self!
			SetState(HALT);
		}
		else if (ErrorCountPerTest >= MaxErrorCountPerTest)
		{	LogMsg(MSG_EXCEED_MAX_ERR_TEST); // Use LogMsg; must not call self!
			SetState(HALT);
		}
	} // if error
	else if (sev >= PrintingSeverity && EnableMessages)
	{	PutStr(stream_list, MsgBuf);
	}
} // LogEvent



/*****************************************************************************
* *** LogMsg ***
*
*  DESCRIPTION:
*	Logs informational message to EIM output.
*****************************************************************************/
void IntfSQA::LogMsg(const char* fmt, ...)
{
	if (!fmt || !EnableMessages) { return; }

	zstr MsgBuf(ERROR_BUF_SIZE);
	if (InstanceCount > 1 || Head > 1)	// print head number if more than one
	{	MsgBuf.sprintf("%s:%d: ", STR_MODULE_NM, Head);
	}
	else
	{	MsgBuf << STR_MODULE_NM << ": ";
	}
	va_list argp;
	va_start(argp, fmt);
	MsgBuf.vsprintf(fmt, argp);
	va_end(argp);
	PutStr(MsgBuf);
}



/*****************************************************************************
* *** PutStr ***
*
*  DESCRIPTION:
*	Prints out message in specified locations (EVX streams).
*****************************************************************************/
void IntfSQA::PutStr(const char* str)
{	PutStr(EvxStreams, str); // use default stream list
}

void IntfSQA::PutStr(unsigned long evx_streams, const char* str)
{
	if (LogMessages)
	{	lout() << str << endl;
	}
	if (evx_streams && TestHeadConn)
	{
		TestHeadConn->clearStatus(); // avoids reporting false writeln failure (bad ProgramControl status affects this status)
		EVXAStatus evxstat = TestHeadConn->writeln(evx_streams, "%s\n", str);
		if (evxstat != EVXA::OK)
		{	lout() << STR_ERROR_BANNER << "*** " << STR_MODULE_NM << ":" << Head << ": ERROR while trying to write message.\n\t"
			       << STR_TESTHDCONNFN_FAIL << "writeln; status=(" << evxstat << ") " << TestHeadConn->getStatusBuffer() << endl;
			TestHeadConn->clearStatus();
			// make sure message gets printed somewhere if it hasn't been
			if (!LogMessages) { lout() << str << endl; }
		}
	}
}



/*****************************************************************************
* *** lout ***
*
*  DESCRIPTION:
*	Sets the logging stream. If the file name parameter is 0 (NULL) then the
*	log stream is set to cerr (stderr).
*****************************************************************************/
ostream& IntfSQA::lout(const char* file_name)
{
	if (file_name && *file_name != '\0')
	{	if (pLogFileStream) { delete pLogFileStream; }
		pLogFileStream = new ofstream(file_name);
		if (pLogFileStream && pLogFileStream->rdbuf()->is_open())
		{	pLogStream = pLogFileStream;
			pLogStream->setf(ios::unitbuf); // unbuffered so that messages are written immediately
			// open up the file permissions
			while (chmod(file_name, S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH | S_IWOTH) != 0)
			{	if (errno != EINTR) { break; }
			}
			// redirect other streams to the file
			DBG_MSG("redirecting streams");
			redirect_stdout(*pLogFileStream);
			redirect_stderr(*pLogFileStream);
		}
		else
		{	if (pLogFileStream) { delete pLogFileStream; } // delete the object if it fails to open
			pLogFileStream = 0;
			pLogStream = &cerr;
			cerr << "IntfSQA::lout: Log file failed to open: " << file_name << endl;
		}
	}
	else	// if no log file specified then use stderr
	{
		if (pLogFileStream)
		{	restore_std_streams();
			DBG_MSG("streams restored");
			delete pLogFileStream;
		}
		pLogFileStream = 0;
		pLogStream = &cerr;
	}
	return *pLogStream;
}



/*****************************************************************************
* *** PopMessageWindow ***
*
*  DESCRIPTION:
*	Pops the xmsg and prints out message in it.
*****************************************************************************/
void IntfSQA::PopMessageWindow(const char* msg, const char* file)
{
	if (!file) { file = STR_DFLT_MSG_FILE_NAME; }
	ofstream out(file);
	out << msg;
	out.close();
	zstr	cmd;
	const char *path = getenv(STR_CUSTOMER_DIR_ENVVAR_NAME);
	if (path) { cmd << path << "/bin/"; }
	cmd << "xmsg -title " << STR_MODULE_NM << "_MESSAGE -file " << file;
	system(cmd);
}



/*****************************************************************************
* *** PrintStats ***
*
*  DESCRIPTION:
*	Prints statistical binning information. Format is set by StatsFormatStr.
*****************************************************************************/
void IntfSQA::PrintStats(ProgramControl* program, int site, int serial, int hwbin, int swbin, int pass)
{
	LOGENTRY("PrintStats");

	if (!PrintStatistics || !EnableMessages) { return; }

	zstr out_buf, fmt;
	char fmt_type, float_fmt = 'f';
	const char *premain = StatsFormatStr;
	for (;;)
	{
		const char* pch = strchr(premain, '%');
		if (!pch) { break; }
		out_buf.put(premain, pch);	// put in format string up to but not incl '%'
		fmt = '%';
		for (pch++; *pch != '\0'; pch++) // process a single format specifier
		{	// Parse the flags, width, precision and type
			if (isalpha(*pch))    { break; }		// quit loop if we get the format char
			else if (*pch == '%') { break; } 		// check for "%%" (indicates "%")
			else if (*pch == '*') { fmt << '0'; }	// disallow runtime width/precision
			else                  { fmt << *pch; }
		}
		fmt_type = *pch++;	// get the format specifier (replaced for sprintf below)
		premain = pch;		// point to remaining portion of format string
		switch (fmt_type)
		{
			case 'n':	// serial number
				fmt << 'd';
				out_buf.sprintf(fmt, serial);
				break;
			case 'h':	// hw bin number
				fmt << 'd';
				out_buf.sprintf(fmt, hwbin);
				break;
			case 's':	// sw bin number
				fmt << 'd';
				out_buf.sprintf(fmt, swbin);
				break;
			case 'S':	// sw bin name
				fmt << 's';
				out_buf.sprintf(fmt, (swbin != NO_SWBIN ? program->GetBinName(swbin) : STR_NO_SWBIN));
				EVXA_IsError(program, "GetBinName");
				break;
			case 'a':	// test head number
				fmt << 'd';
				out_buf.sprintf(fmt, Head);
				break;
			case 'k':	// test site number
				fmt << 'd';
				out_buf.sprintf(fmt, site);
				break;
			case 'm':	// module name string
				fmt << 's';
				out_buf.sprintf(fmt, STR_MODULE_NM);
				break;
			case 'p':	// pass/fail string
				fmt << 's';
				out_buf.sprintf(fmt, (pass ? "pass" : "fail"));
				break;
			case 't':	// instantaneous test time
				fmt << float_fmt;
				out_buf.sprintf(fmt, ProfileTestTime);
				break;
			case 'T':	// avg test time
				fmt << float_fmt;
				out_buf << "<%T not implemented!!!>";
				break;
			case 'B':	// avg test time per sw bin
				fmt << float_fmt;
				out_buf << "<%B not implemented!!!>";
				break;
			case 'i':	// instantaneous index time
				fmt << float_fmt;
				out_buf.sprintf(fmt, ProfileIndexTime);
				break;
			case 'I':	// avg index time
				fmt << float_fmt;
				out_buf << "<%I not implemented!!!>";
				//out_buf.sprintf(fmt, ProfileAvgIndexTime);
				break;
			case 'e':	// change float format
			case 'E':
			case 'f':
			case 'g':
			case 'G':
				float_fmt = fmt_type;
				break;
			case '%': out_buf << '%'; break;
			default: break; // ignore it if not defined
		} // switch
	} // for (;;)
	out_buf << premain;	// finish up with any chars after the last format specifier
	PutStr(out_buf);
} // PrintStats



/*****************************************************************************
* *** StatusReport ***
*
*  DESCRIPTION:
*	Prints a tester current-status report.
*****************************************************************************/
void IntfSQA::StatusReport(ProgramControl* program)
{
	// breakpoint mode
	const char* brkmode;
	switch (program->getBreak())
	{
		case EVX_FilterOn         : brkmode = "On"; break;
		case EVX_FilterOff        : brkmode = "Off"; break;
		case EVX_FilterFail       : brkmode = "Fail"; break;
		case EVX_FilterTrigger    : brkmode = "Trigger"; break;
		case EVX_FilterFailFunWave: brkmode = "FailFunWave"; break;
		case EVX_FilterFailFunPat : brkmode = "FailFunPat"; break;
		default                   : brkmode = "Unknown"; break;
	}
	LogMsg(
		"Tester Status:\n"
		"\tLoaded: Program=%c, Cadence=%c, enVision=%c, Tester=%c; Running=%c; Break=%s\n"
		"\tProgram Name = '%s'\n"
		"\tProgram Path = '%s'",
		program->isProgramLoaded()  ? 'Y' : 'N',
		program->isCadenceLoaded()  ? 'Y' : 'N',
		program->isEnvisionLoaded() ? 'Y' : 'N',
		program->isTesterLoaded()   ? 'Y' : 'N',
		program->isProgramRunning() ? 'Y' : 'N',
		brkmode,
		EV_NS(program->getProgramName()),
		EV_NS(program->getProgramPath())
		);
}



/*****************************************************************************
* *** IntfSQA::DoInit ***
*
* DESCRIPTION:
*	Reads the configuration file and set up serial and GPIB comms accordingly.
*****************************************************************************/
void IntfSQA::DoInit(ProgramControl* program)
{
	LOGENTRY("DoInit");
	eim_object = this;

	SetState(INIT);

	// log file setup
	// check OpVar, then environment variable, later cfg file if not set here
	const char *log_name = GetOpVarStr(program, STR_OPVAR_NM_LOG_FILE_NAME, getenv(STR_LOG_FILE_ENVVAR_NAME));
	lout(log_name); // 0 (NULL) will set the stream to cerr

#ifdef DEBUG_TEST_SIM
	LogMsg(MSG_DEBUG_TEST_SIM__s, __FILE__);
#endif

#ifdef DEBUG_VERBOSE
	// print bin information
	int number_of_bins = program->GetMaxBinObjects();
	if (!EVXA_IsError(program, "GetMaxBinObjects") && number_of_bins > 0)
	{
	    // get pointer to structure containing arrays of pointers to bin data
	    ProgramControlBinInfoStruct *bin_info;
		if (!EVXA_IsError(program, program->GetBinInfo(bin_info), "GetBinInfo"))
	    {	for (int i = 0; i < number_of_bins; ++i)
	    	{
	     	   LogMsg("bin name=%s, bin count=%d, hwbin=%d, swbin=%d, bin type=%s",
	    	        bin_info->d_bin_name[i], bin_info->d_bin_count[i],
					bin_info->d_hwbin[i], bin_info->d_swbin[i], bin_info->d_bin_type[i]);
	    	}
		}
	}
#endif

	LotInfoOk 	= FALSE;
	WaferInfoOk = FALSE;
	MultiSiteInfoOk  = FALSE;

	// load the configuration file. try to find the cfg file name...
	// check OpVar, then environment variable, if neither spec'd use default
	const char *fname;
	char fname_buf[PATH_MAX];
	fname = GetOpVarStr(program, STR_OPVAR_NM_CFG_FILE_NAME, getenv(STR_CFG_FILE_ENVVAR_NAME));
	if (!fname)
	{	// look in LTX user_data directory
		const char* tester_name = getenv(STR_TESTER_ENVVAR_NAME);
		if (TestHeadConn) { tester_name = TestHeadConn->getName(); }
		if (tester_name)
		{	int nPrinted = sprintf(fname_buf, STR_DFLT_CFG_FILE_PATH__ss, tester_name, STR_DFLT_CFG_FILE_NAME);
			ASSERT(nPrinted < PATH_MAX);
			fname = fname_buf;
			DBG_VAL(tester_name);
		}
		else
		{	// look in current directory
			fname = STR_DFLT_CFG_FILE_NAME;
		}
	}
	else if (*fname == '\'' || *fname == '\"')
	{	// strip enclosing quotes
		char delimeter = *fname++;
		ParseDelimitedStr(fname_buf, fname, delimeter, PATH_MAX);
		fname = fname_buf;
	}
	ASSERT(fname != NULL);
	CfgProfile 	cfg(fname);
	if (get_option_bool(GetOpVarStr(program, STR_OPVAR_NM_OPTIONS, ""), OPT_CHR_CFG_VERBOSE))
	{	cfg.Verbose(true);
	}

	if (cfg.IsOpen())
	{	LogEvent(SEV_INFO, LMSG_LOAD_CONFIG_FILE__s, fname);
	}
	else
	{	LogEvent(SEV_INFO, LMSG_NO_LOAD_CONFIG_FILE);
	}

	cfg.SetSection("Config");
	int PerHeadSec = (cfg.GetBool("Use_Per_Head_Config", FALSE) && Head > 0) ? Head : -1;

	cfg.SetSection("General", PerHeadSec);
	// log file setup: already checked OpVar/environment variable, now cfg file if not set
	if (!log_name)
	{	lout(cfg.GetStr("Log_File", 0)); // 0 (NULL) will set the stream to cerr
	}

	boolean DumpAfterInit = cfg.GetBool("Dump_After_Init", FALSE);
	AutoStart			= DefaultEim ? TRUE : cfg.GetBool("Auto_Start", DFLT_AUTO_START);
	// re-initialize on each reset
	InitOnReset 		= cfg.GetBool("Init_On_Reset",  	DFLT_INIT_ON_RESET);
	// operational logging for the EIM
	EnableMessages  	= cfg.GetBool("Enable_Messages", 	DFLT_ENABLE_MESSAGES);
	EvxStreams			= LookupEvxStreamSpecifier(cfg.Get("Output_Streams", DFLT_EVX_STREAMS_STR));
	EvxStreamsCritical	= LookupEvxStreamSpecifier(cfg.Get("Output_Streams_Critical", "")); // by default do not use
	PrintingSeverity 	= cfg.Get("Logging_Severity",  DFLT_PRINTING_SEV); // old name
	PrintingSeverity 	= cfg.Get("Printing_Severity", DFLT_PRINTING_SEV); // new name
	CriticalSeverity	= cfg.Get("Critical_Severity", DFLT_CRITICAL_SEV);
	PrintStatistics 	= cfg.GetBool("Print_Statistics", 	DFLT_PRINT_STATISTICS);
	// print messages to logging output stream
	LogMessages 		= cfg.GetBool("Log_Messages", 		DFLT_LOG_MESSAGES); // to log file
	LogEntryPoints 		= cfg.GetBool("Log_Entry_Points", 	DFLT_LOG_ENTRY_POINTS);
	// timing
	HandlerTimeout_s	= cfg.Get("Handler_Ready_Timeout_s", 	DFLT_HNDLR_TIMEOUT_S);
	PostBinDelay_ms		= cfg.Get("Post_Bin_Delay_ms", 			DFLT_POST_BIN_DELAY);
	CheckLinkInterval_ms	= cfg.Get("Check_Link_Interval_ms",		DFLT_CHECKLINK_INTERVAL);
	BinCommsErrorInterval_ms= cfg.Get("Bin_Comms_Error_Retry_Interval_ms",DFLT_BINCOMMSERROR_INTERVAL);
	ProgCntlFailRecoveryDelay_s = cfg.Get("ProgramControl_Fail_Recovery_Delay_s",  DFLT_PROG_CNTL_FAIL_DELAY_S);
	// errors
	//     pop up a xmsg window with error message when errors occur
	HaltOnError			= cfg.GetBool("Halt_On_Error",  	DFLT_HALT_ON_ERROR);
	PopErrorWindow		= cfg.GetBool("Pop_Error_Window", 	DFLT_POP_ERROR_WINDOW);
	ErrorAlertCommand 	= cfg.Get("Error_Alert_Command",DFLT_ERROR_ALERT_COMMAND);
	MaxErrorCountPerTest= cfg.Get("Max_Error_Count_Per_Test",	DFLT_MAX_ERROR_COUNT_PER_TEST);
	// format strings
	StatsFormatStr 		= cfg.Get("Stats_Format_Str",	DFLT_STATS_FORMAT_STR);
	DateFormatStr 		= cfg.Get("Date_Format_Str",	DFLT_DATE_FORMAT_STR);

	// bins
	MaxBin 				= cfg.Get("Max_Bin",			DLFT_MAX_BIN);
	DumpBin 			= cfg.Get("Dump_Bin",			DFLT_DUMP_BIN);
	ExceedBin 			= cfg.Get("Exceed_Bin", 		DFLT_EXCEED_BIN);
	// sanity check/correction on bin settings
	MaxBin  = MaxBin < MAX_HW_BIN ? MaxBin : MAX_HW_BIN;
	DumpBin = DumpBin < MaxBin ? DumpBin : ExceedBin;

	// sites: offset=1 if 1st site=0, 0 if 1st site=1
	SiteNumOffset = (cfg.GetInt("Min_Site_Num", DFLT_MIN_SITE_NUM) == 0) ? 1 : 0;

	// Look for entries called by entry point names in this section. If found the
	// string will be used in a system command when the entry point is entered.
	if (cfg.SetSection("Entry_Point_Commands", PerHeadSec))
	{
		for (int i = 0; ; ++i)
		{	if (ep_table[i].id == 0) { break; } // end of table
			const char* ep_cmd = cfg.GetStr(ep_table[i].name, 0);
			if (ep_cmd)
			{	ep_table[i].pcommand = new zstr(ep_cmd);
			}
		}
	}

	cfg.SetSection("Wafer");
	NewWaferDelay_s         = cfg.Get("New_Wafer_Delay_s", DFLT_NEW_WAFER_DELAY_S);
	NewWaferPollInterval_ms = cfg.Get("New_Wafer_Poll_Interval_ms", DFLT_NEW_WAFER_POLL_MS);
	EOWSummaryMode  	    = cfg.GetInt("EOW_Summary_Mode", DFLT_EOW_SUMMARY_MODE);

	// init commmunications
	// allow per-head or general settings
	cfg.SetSection("Communications", PerHeadSec);
	const char* str = GetOpVarStr(program, STR_OPVAR_NM_COMM_CFG, cfg.GetStr("Configuration", NULL));
	if (str)
	{	// switch to specified section for comms config
		if (!cfg.SetSection("Communications", str))
		{	LogEvent(SEV_SEVERE, LMSG_NO_CONFIG_SEC__ss, "Communications", str);
			return;
		}
	}
	// get the I/O interface type (GPIB, serial etc.)
	// can't use pointer since it is changed by next call to CfgProfile
	zstr type_str = cfg.Get("IO_Type", "");
	if (IO_Transport::LookupIOType(type_str) == IOTYPE_NONE)
	{	LogEvent(SEV_SEVERE, LMSG_BAD_COMMS_TYPE__s, type_str.c_str());
		return;
	}
	if (!Comms)
	{
		const char* bus_str = cfg.Get("Comms_Bus", DFLT_COMMS_BUS_STR);
		Comms = new IO_Transport(type_str.c_str(), bus_str, Head, this);
		ASSERT(Comms != NULL);
		if (Comms->IsError())
		{
			if (cfg.GetBool("Simulate", FALSE))
			{	// simulate mode
				if (Comms->IsHardwareAvailable())
				{	// it's not a missing hardware problem in simulate--can't ignore
					LogEvent(SEV_SEVERE, LMSG_COMMS_CREATE_FAIL__s, Comms->GetErrorText());
					return;
				}
				// it's safe to ignore missing hardware since we are simulating
				Comms->Simulate(TRUE);
				Comms->ClrError();
				install_signal_handler(); // must simulate foreman's handling of signals for GPIB
			}
			else
			{	// hardware mode
				if (Comms->IsHardwareAvailable())
				{	LogEvent(SEV_SEVERE, LMSG_COMMS_CREATE_FAIL__s, Comms->GetErrorText());
				}
				else
				{	LogEvent(SEV_SEVERE, LMSG_COMMS_CREATE_NO_HW__s, Comms->GetErrorText());
				}
				return;
			}
		}
	}
	if (!Comms->IsValid())
	{	LogEvent(SEV_SEVERE, LMSG_COMMS_INVALID__s, Comms->GetErrorText());
		return;
	}
	if (!Comms->Config(cfg))
	{	LogEvent(SEV_SEVERE, LMSG_COMMS_CONFIG__s, Comms->GetErrorText());
		return;
	}
	VerifyCommandAction = cfg.GetBool("Do_Verify_Cmd_Action", TRUE);
	VerifyCommandString = cfg.GetBool("Do_Verify_Cmd_String", FALSE);
	CommsMode =           cfg.GetBool("Use_Polling", Comms->IsSerial() ? TRUE : FALSE) ? POLLING_MODE : NON_POLLING_MODE;

	// Note: negative timeouts will result in 0ms timeouts.
	Comms->SetRetryDelay(         cfg.Get("Retry_Delay_s",  		DFLT_RETRY_DELAY_S));
	Comms->SetMaxRetries(         cfg.Get("Max_Retries",  		 	DFLT_MAX_RETRIES));
	Comms->EnableLogIO(       cfg.GetBool("Enable_Log_IO",			DFLT_ENABLE_LOG_IO));
	PollingInterval_ms	= cfg.Get("Polling_Interval_ms",			DFLT_POLLING_INTERVAL);
	SlowPollingInterval_ms	= cfg.Get("Slow_Polling_Interval_ms",	DFLT_SLOWPOLLING_INTERVAL);
	Comms->lout(lout());

	// simulation
	cfg.SetSection("Simulation", PerHeadSec);
	Comms->Sim()->sim_get_auto_response().out(lout()); // set the auto response output stream
	Comms->Sim()->sim_get_auto_response().verbose(cfg.GetBool("Auto_Response_Verbose", FALSE));
	zstr ar_file = cfg.Get("Auto_Response_File", STR_DFLT_AUTORESP_FILE);
	if (TestHeadConn)
	{	ar_file.replace("$LTX_TESTER", EV_NS(TestHeadConn->getName()));
	}
	DBG_STR(ar_file);
	Comms->Sim()->sim_get_auto_response().load_list(ar_file);
	Comms->SimConfig(cfg);
	Comms->Sim()->sim_get_auto_response().get_response("@STARTUP", "");
	LogEvent(SEV_INFO, LMSG_MODE__s, Comms->Simulate() ? STR_SIMULATE : STR_HARDWARE);

	// check and process user options
	UserOptions(program);

	// double check to make sure its OK
	if (!Comms->IsValid())
	{	LogEvent(SEV_SEVERE, LMSG_COMMS_INVALID__s, Comms->GetErrorText());
		return;
	}

	LogEvent(SEV_INFO, LMSG_CONFIG_DONE__s, type_str.c_str());
	SetState(READY);
	InitComms();

	if (DumpAfterInit)
	{	DebugDump();
		Comms->dump();
	}
	OperationalTimer.start();
} // IntfSQA::DoInit



/*****************************************************************************
* *** UserOptions ***
*
* DESCRIPTION:
*	Looks for and processes user options specified in OpVar.
*	These settings will override config file settings.
*****************************************************************************/
void IntfSQA::UserOptions(ProgramControl* program, const char* optstr)
{
	// get the option string & set flags according to whether specific chars are in str
	boolean DoLoopBackTest = FALSE, IOLog = FALSE;
	if (!optstr) { optstr = GetOpVarStr(program, STR_OPVAR_NM_OPTIONS, 0); }
	if (optstr)
	{	// re-initialize on each reset
		InitOnReset 	= get_option_bool(optstr, 'R');
		// operational messages for the EIM
		EnableMessages	= get_option_bool(optstr, 'M');
		// log messages for the EIM
		LogMessages	    = get_option_bool(optstr, 'L');
		// I/O logging
		IOLog			= get_option_bool(optstr, 'I');
		// AutoStart
		AutoStart		= get_option_bool(optstr, 'A');
		// debug dump
		if (get_option_bool(optstr, 'D'))
		{	DebugDump();
			if (Comms) { Comms->dump(); }
		}
		// serial loop back test
		DoLoopBackTest	= get_option_bool(optstr, OPT_CHR_LOOPBACK);
		// Entry point logging and statistics
		LogEntryPoints 	= get_option_bool(optstr, 'E');

		zstr msg;
		msg << "OpVar: " << STR_OPVAR_NM_OPTIONS << "=\"" << optstr << "\", parsing:\n"
		    << "\tNote: These settings override the configuration file:"
		    << "\n\tInit On Reset    = " << BooleanStr(InitOnReset)
		    << "\n\tMessages On      = " << BooleanStr(EnableMessages)
		    << "\n\tLog Messages     = " << BooleanStr(LogMessages)
		    << "\n\tI/O Log Enabled  = " << BooleanStr(IOLog)
		    << "\n\tAutoStart        = " << BooleanStr(AutoStart)
		    << "\n\tLoopback Test    = " << BooleanStr(DoLoopBackTest)
		    << "\n\tLog Entry Points = " << BooleanStr(LogEntryPoints);
			LogMsg(msg);

		Comms->EnableLogIO(IOLog);
		if (DoLoopBackTest) { LoopBackTest(program); }
	}
}



/*****************************************************************************
* *** InitComms ***
*
* DESCRIPTION:
*	Sets up the GPIB Interface.
*****************************************************************************/
void IntfSQA::InitComms()
{
	LOGENTRY("InitComms");

	CommsMode = (Comms && Comms->IsSerial()) ? POLLING_MODE : CommsMode; // force polling mode for serial (no other way!)
	if (CheckCommLink(FALSE))
	{
		if (AutoStart)
		{	SIM_GPIB_POLL(RSV | START1); // Sim pending SRQ. In sim, srq_reinterrupt casues SIGUSR1->ExtIntfInput
			EnableComms(TRUE);
		}
		else
		{	EnableComms(FALSE);
			if (Comms)
			{	Comms->FlushRecv();
			}
		}
	}
	LogEvent(SEV_INFO, LMSG_COMMS_INIT_COMPLETE);
}



/*****************************************************************************
* *** EnableComms ***
*
* DESCRIPTION:
*	Sets up the GPIB Interface.
*****************************************************************************/
void IntfSQA::EnableComms(boolean enable)
{
	LOGENTRY("EnableComms");

	long poll_interval = 0; // 0 disables polling timer
	if (CommsMode == POLLING_MODE && enable)
	{	poll_interval = LinkEstablished ? PollingInterval_ms : CheckLinkInterval_ms;
	}
	SetPollingTimer(poll_interval);
	if (Comms && Comms->IsGpib() && Comms->IsValid())
	{	// turn interrupts on/off.
		Comms->GetGpib()->srq_enable(enable);
		if (enable) { Comms->GetGpib()->srq_reinterrupt(); }
	}
}



/*****************************************************************************
* *** CheckCommLink ***
*
*  DESCRIPTION:
*	If the communications link is not flagged as being up, this routine
*	will test for a connection with the handler and set the LinkEstablished
*	flag accordingly.
*****************************************************************************/
boolean IntfSQA::CheckCommLink(boolean no_wait)
{
	LOGENTRY("CheckCommLink");

	if (!Comms)          { return FALSE; }
	if (LinkEstablished) { return TRUE; }

	LinkEstablished = no_wait ? Comms->CheckLinkNoWait() : Comms->CheckLink();

	DBG_VAL(LinkEstablished);
	if (Comms->GetState() == IO_TransportBase::DOWN)
	{	LogEvent(SEV_FATAL, LMSG_INTERFACE_DOWN__s, Comms->GetErrorText());
		return FALSE;
	}
	if (!LinkEstablished)
	{
		if (Comms->IsError() && !Error)
		{	// log only once avoids loads of error msgs while waiting for connection
			LogEvent(SEV_ERROR, LMSG_COMMS__s, Comms->GetErrorText());	// this indicates a port error
		}
		if (!Polling)
		{	if (State != INIT)
			{	LogEvent(SEV_NOTICE, LMSG_NO_CONNECTION);
			}
			SetPollingTimer(CheckLinkInterval_ms);
		}
		return FALSE;
	}
	LogEvent(SEV_NOTICE, LMSG_CONNECTED);
	ClrError();

	// Query current handler config ID string & verify.
	SIM_COMMS_RECV(QRY_PH_ID_RSP);
	if (!Comms->SendAndRecv(QRY_PH_ID) && !Error)
	{	LogEvent(SEV_ERROR, LMSG_COMMS__s, Comms->GetErrorText());
		return FALSE;
	}
	LogEvent(SEV_INFO, LMSG_DEVICE_ID__s, Comms->GetRecvMsg());
	if (!strequ(Comms->GetRecvMsg(), QRY_PH_ID_RSP))
	{	LogEvent(SEV_ERROR, LMSG_WRONG_DEVICE_EXPCT__ss, STR_MODULE_NM, Comms->GetRecvMsg());
		return FALSE;
	}

	return TRUE;
}



/*****************************************************************************
* *** LoopBackTest ***
*
* DESCRIPTION:
*	Sends a string, reads it back and compares. Loops for the number of times
*	specified in count or until a reset. If count is zero it countinues looping
*	for as long as the OpVar option is set or until a reset is detected.
*	Note: Detecting reset is not very reliable, it may take a few tries!
*****************************************************************************/
boolean IntfSQA::LoopBackTest(ProgramControl* program, int count)
{
	boolean ok = FALSE, infinite = ((count == 0) ? TRUE : FALSE);
	ms_timer LoopbackTimer;
	LoopbackTimer.set_ms(LOOPBACK_CYCLE_TIME_MS);
	for (;infinite || count > 0; --count)
	{
		// quit if reset detected
		if (program->checkReset()) { break; }
		// quit if infinite loop & user changes OpVar to remove loopback specifier
		if (infinite && !get_option_bool(GetOpVarStr(program, STR_OPVAR_NM_OPTIONS, ""), OPT_CHR_LOOPBACK)) { break; }
		if (LoopbackTimer.done())
		{	// do the test
			SIM_COMMS_RECV(STR_LOOPBACK_MSG);
			ok = Comms->LoopBackTest(STR_LOOPBACK_MSG);
			LogMsg("Loopback %s", (ok ? "passed" : "FAILED"));
			LoopbackTimer.start();
		}
		ms_sleep(LOOPBACK_SLEEP_TIME_MS);
	}
	return ok;
}



/*****************************************************************************
* *** IntfSQA::SetPollingTimer ***
*
*  DESCRIPTION:
*	Sets up periodic timer to poll at intervals. Specifying a polling interval
*	of 0 will disable the poll timer. If the timer is already running it will
*	be stopped and restarted with the new polling interval.
*
*   !!! A failure here is fatal for polling mode operation.
*****************************************************************************/
boolean IntfSQA::SetPollingTimer(long poll_interval)
{
	DBG_FUNC1("SetPollingTimer", poll_interval);
	if (Polling)
	{
		DBG_MSG("SetPollingTimer stopping timers");
		StopTimer(TIMERID_POLL);
		Polling = FALSE;
	}
	if (poll_interval <= 0)
	{	DBG_MSG("Polling timer disabled");
		return TRUE;
	}
	if (State == HALT) { return TRUE; }

	DBG_MSG("Starting polling");
	// start PERIODIC poll timer
	if (!PeriodicTimer_ms(TIMERID_POLL, poll_interval))
	{	return FALSE;
	}
	Polling = TRUE;
	return TRUE;
}



/*****************************************************************************
* *** IntfSQA::SetState ***
*
* DESCRIPTION:
*	Performs cleanup (stop timers) and goes to specified state. 
*****************************************************************************/
void IntfSQA::SetState(StateEnum new_state)
{
	DBG_FUNC1("SetState", new_state);

	// cleanup from the old state
	if (State != new_state)
	{
		if (State == NEW_WAFER_POLL)
		{	StopTimer(TIMERID_NEWWAFER_POLL);
		}
		else if (State == WAIT_NEW_WAFER)
		{	StopTimer(TIMERID_NEWWAFER_DELAY);
		}
	}

	// once halted only init or reset will get it going again
	if (State != HALT || (new_state == INIT || new_state == RESET))
	{
		// do cleanup to set the new state
		if (new_state == READY)
		{	ClrError();
		}
		else if (new_state == PROG_START || new_state == WAIT_NEW_WAFER)
		{	SetPollingTimer(0);
		}
		else if (new_state == HALT)
		{	LinkEstablished = FALSE;
			EnableComms(FALSE);
		}
		State = new_state;
	}
}



/*****************************************************************************
* *** NewLot ***
*
* DESCRIPTION:
*	Do the initial test start and info requests etc. when starting a testing
*	session.
*	Sets ev data:
*		EVX_LotProberHandlerID
*		EVX_LotStartTime
*****************************************************************************/
boolean IntfSQA::NewLot(ProgramControl* program)
{
    char tb[32];
	LogEvent(SEV_INFO, LMSG_NEW_LOT);
	LotInfoOk = FALSE;

	ProfileIndexTime = 0.0;
    EVXAStatus evxstat = program->resetAllLotInformation();
	if (EVXA_IsError(program, evxstat, "resetAllLotInformation")) { return FALSE; }

	if (IsError())
	{	return FALSE;
	}
	if (!VERIFY(Comms != NULL) || !Comms->IsValid())
	{	LogEvent(SEV_SEVERE, LMSG_COMMS_INVALID__s, Comms->GetErrorText());
	}

	DBG_VAL(SIM_STATE);
	SIM_COMMS_RECV(QRY_PH_READY_RSP);
	if (!Comms->SendAndRecv(QRY_PH_READY))
	{	LogEvent(SEV_ERROR, LMSG_COMMS__s, Comms->GetErrorText());
		return FALSE;
	}
	if (!strequ(Comms->GetRecvMsg(), QRY_PH_READY_RSP))	// check for ready message
	{	LogEvent(SEV_WARN, LMSG_PH_NOT_READY);
		return FALSE;
	}

	SIM_COMMS_RECV(QRY_PH_ID_RSP);
	if (!Comms->SendAndRecv(QRY_PH_ID))
	{	LogEvent(SEV_ERROR, LMSG_COMMS__s, Comms->GetErrorText());
		return FALSE;
	}
	zstr phid = Comms->GetRecvMsg();

	SIM_COMMS_RECV(QRY_PH_SW_REV_RSP);
	if (!Comms->SendAndRecv(QRY_PH_SW_REV))
	{	LogEvent(SEV_ERROR, LMSG_COMMS__s, Comms->GetErrorText());
		return FALSE;
	}

    evxstat = program->setLotInformation(EVX_LotProberHandlerID, phid);
	if (EVXA_IsError(program, evxstat, "setLotInformation:EVX_LotProberHandlerID")) { return FALSE; }
	LogEvent(SEV_INFO, LMSG_PH_ID_SW_REV__ss, phid.str(), Comms->GetRecvMsg());

	time_t	bintime;
	time(&bintime);
    evxstat = program->setLotInformation(EVX_LotStartTime, ctime_r(&bintime, tb));
	if (EVXA_IsError(program, evxstat, "setLotInformation:EVX_LotStartTime")) { return FALSE; }
	EndOfProduct = FALSE;
	LotInfoOk = TRUE;
	return TRUE;
}	// NewLot



/*****************************************************************************
* *** NewWafer ***
*
* DESCRIPTION:
*	Get new wafer/device information.
*	Sets ev data:
*		EVX_LotWaferID
*	Sets class data:
*		MultiSiteInfoOk
*****************************************************************************/
boolean IntfSQA::NewWafer(ProgramControl* program)
{
	EVXAStatus		evxstat;

	WaferInfoOk = FALSE;
	ProfileIndexTime = 0.0;

	// Do the status request to check for end of lot.
#	ifdef DEBUG_TEST_SIM
	SimSRQ = RSV | START1; // parts ready value
	static int SimWaferCount = 0;
	if (++SimWaferCount <= SIM_WAFERS_PER_LOT)
	{	SIM_COMMS_RECV(QRY_STATE_RSP_PROBING);
	}
	else
	{	SIM_COMMS_RECV(QRY_STATE_RSP_END_OF_LOT);
	}
#	endif
	if (!Comms->SendAndRecv(QRY_STATE))
	{	LogEvent(SEV_ERROR, LMSG_COMMS__s, Comms->GetErrorText());
		return FALSE;
	}
	if (strequ(Comms->GetRecvMsg(), QRY_STATE_RSP_END_OF_LOT) ||
	    strequ(Comms->GetRecvMsg(), QRY_STATE_RSP_NO_WAFERS))
	{
		EndLot(program);
		return FALSE;
	}
	else if (!strstr(Comms->GetRecvMsg(), QRY_STATE_RSP_PROBING))
	{
		// OK we don't have an end of lot (yet)
		if (State != NEW_WAFER_POLL)
		{	// start PERIODIC poll timer
			LogEvent(SEV_INFO, LMSG_WAIT_WAFER);
			SetState(NEW_WAFER_POLL);
			if (!PeriodicTimer_ms(TIMERID_NEWWAFER_POLL, NewWaferPollInterval_ms))
			{	return FALSE;
			}
		}
		return FALSE;
	}

	LogEvent(SEV_INFO, LMSG_NEW_WAFER);

	// do wafer ID processing
#	ifdef DEBUG_TEST_SIM
	char sim_buf[DEFAULT_BUF_SIZE];
	sprintf(sim_buf, QRY_WAFER_ID_RSP__d, SimWaferCount);
	SIM_COMMS_RECV(sim_buf); // note: this is a valid number/checksum only for first wafer (-01)
#	endif
	if (!Comms->SendAndRecv(QRY_WAFER_ID))
	{	LogEvent(SEV_ERROR, LMSG_COMMS__s, Comms->GetErrorText());
		return FALSE;
	}
	if (Comms->GetRecvLen() > 0)
	{	LogEvent(SEV_INFO, LMSG_WAFER_ID__s, Comms->GetRecvMsg());
	}
	else
	{	LogEvent(SEV_ERROR, LMSG_DATA_NOT_AVAIL__s, Comms->GetSendMsg());
		return FALSE;
	}
	if (State == NEW_WAFER_POLL)
	{	SetState(READY); // stops the timer
	}

	// Note: setStartOfWafer() calls setLotInformation(EVX_LotWaferID,...)
    evxstat = program->setStartOfWafer(Comms->GetRecvMsg());
	if (EVXA_IsError(program, evxstat, "setStartOfWafer")) { return FALSE; }
    evxstat = program->setLotInformation(EVX_LotSublotID, Comms->GetRecvMsg());
	if (EVXA_IsError(program, evxstat, "setLotInformation:EVX_LotSublotID")) { return FALSE; }

	// this is a subset of wafer ID
#	ifdef DEBUG_TEST_SIM
	sprintf(sim_buf, QRY_LOT_INFO_RSP__d, SimWaferCount);
	SIM_COMMS_RECV(sim_buf);
#	endif
	if (!Comms->SendAndRecv(QRY_LOT_INFO))
	{	LogEvent(SEV_ERROR, LMSG_COMMS__s, Comms->GetErrorText());
		return FALSE;
	}
	LogEvent(SEV_INFO, LMSG_LOT_INFO__s, Comms->GetRecvMsg());
    evxstat = program->setLotInformation(EVX_LotLotID, Comms->GetRecvMsg());
	if (EVXA_IsError(program, evxstat, "setLotInformation:EVX_LotLotId")) { return FALSE; }

	// device and wafermap information
	// dh=<die hieght>:dw=<die width>:cx=<wafer center x>:cy=<wafer center y>:
	// flat=<flat orient(UDLR)>:px=<pos x dir(LR)>:py=<pos y dir (UD)>:dia=<wafer diameter>
	SIM_COMMS_RECV(QRY_DEV_INFO_RSP);
	if (!Comms->SendAndRecv(QRY_DEV_INFO))
	{	LogEvent(SEV_ERROR, LMSG_COMMS__s, Comms->GetErrorText());
		return FALSE;
	}
	LogEvent(SEV_INFO, LMSG_DEV_INFO__s, Comms->GetRecvMsg());
	// !!! This information should be parsed and put into EVO_WaferDescriptor object.
    evxstat = program->setLotInformation(EVX_LotLotDescription, Comms->GetRecvMsg());
	if (EVXA_IsError(program, evxstat, "setLotInformation:EVX_LotLotDescription")) { return FALSE; }

	// Request wafer coords multisite info
	GetMultiSiteInfo(program);

	WaferInfoOk = TRUE;
	EndOfWafer = FALSE;

	LogEvent(SEV_DEBUG, LMSG_MSITEINFO_COMPLETE__s, bool_str(MultiSiteInfoOk));
	return MultiSiteInfoOk;
}	// NewWafer



/*****************************************************************************
* *** NewTest ***
*
* DESCRIPTION:
*	Invoked as a response Test Start or parts ready notification.
*	Request XY coordinates from prober. Run the test.
*****************************************************************************/
boolean IntfSQA::NewTest(ProgramControl* program)
{
	LOGENTRY("NewTest");

	if (State == PROG_START || State == PROG_RUNNING || State == PROG_RUNNING_USER)
	{	LogEvent(SEV_DEBUG, LMSG_TEST_ALREADY_STARTED);
		return TRUE;
	}
	EVXAStatus		evxstat;

	OperationalTimer.start();

	boolean is_success = FALSE;
	boolean do_start = State != PROG_START_USER ? TRUE : FALSE;

	for (int tries = 0; !is_success && tries <= MAX_NEWTEST_RETRIES; ++tries)
	{
		if (tries > 0)
		{	ClrError();
			LogEvent(SEV_INFO, LMSG_RETRYING);
		}

		if (!LotInfoOk       && !NewLot(program)) 	{ continue; }
		if (!WaferInfoOk     && !NewWafer(program)) { continue; }
		if (!MultiSiteInfoOk && !GetMultiSiteInfo(program)) { continue; }

		if (OccupiedSitesCount <= 0 && !QuerySites(program)) { continue; }

#		ifdef DEBUG_TEST_SIM
		char	sim_buf[DEFAULT_BUF_SIZE];
		static int SimX = SIM_WAFER_X_MIN;
		static int SimY = SIM_WAFER_Y_MIN;
		static int SimXIncr = 1;
		SimX += SimXIncr;
		if (SimX < SIM_WAFER_X_MIN || SimX > SIM_WAFER_X_MAX)	// advance x then y
		{
			SimXIncr = -SimXIncr; 
			SimX += SimXIncr;
			SimY += LoadedSitesCount;
			if (SimY > SIM_WAFER_Y_MAX)
			{
				SimXIncr = 1;
				SimX = SIM_WAFER_X_MIN;
				SimY = SIM_WAFER_Y_MIN;
				SimSRQ = RSV | START2;
			}
		}
		DBG_MSG4("SIM: X,Y ", SimX, ",", SimY);
		sprintf(sim_buf, QRY_XY_COORDS_RSP__dd, SimX, SimY);

		SIM_COMMS_RECV(sim_buf);
#		endif
		ELAPSED("just before requesting wafer coords");
		// request base die xy coords
		if (!Comms->SendAndRecv(QRY_XY_COORDS))
		{	LogEvent(SEV_ERROR, LMSG_COMMS__s, Comms->GetErrorText());
			continue;
		}
		LogEvent(SEV_INFO, LMSG_WAFER_XY__s, Comms->GetRecvMsg());
		// parse the returned message
		int XCoord, YCoord;
		const int NUM_XY_PARAMS = 2;
		int nParsed = sscanf(Comms->GetRecvMsg(), QRY_XY_COORDS_RSP__dd, &XCoord, &YCoord);
		if (strequ(Comms->GetRecvMsg(), QRY_XY_COORDS_RSP_NONE)) // if unavailable
		{	LogEvent(SEV_ERROR, LMSG_DATA_NOT_AVAIL__s, Comms->GetSendMsg());
			continue;
		}
		if (nParsed != NUM_XY_PARAMS)
		{	LogEvent(SEV_ERROR, LMSG_PARSING_MSG__s, Comms->GetRecvMsg());
			continue;
		}

		// Calculate die locations from reference+offset
		int x_coords[ev_MaxSite+1], y_coords[ev_MaxSite+1];
		for (ev_SiteNumber site = 1; site <= MaxOccupiedSiteNum; site++)
		{
			if (SelectedSites[site])
			{	// Create X/Y coordinate for the Occupied site
				x_coords[site] = XCoord + XCoordOffsets[site];
				y_coords[site] = YCoord + YCoordOffsets[site];
			}
			else
			{	x_coords[site] = 0;
				y_coords[site] = 0;
			}
		}

		DBG_ARRAY(SelectedSites, MaxOccupiedSiteNum+1);
		// set site information and wafer coords
		// Note: setWaferCoords() calls setSelectedSites()
		evxstat = program->setWaferCoords(MaxOccupiedSiteNum+1, SelectedSites, x_coords, y_coords);
		if (EVXA_IsError(program, evxstat, "setWaferCoords")) { continue; }

		// made it through all the operations
		is_success = TRUE;
	} // for retry loop

	if (is_success && do_start)
	{
		ELAPSED("just before program->start");
		// Set state & timer before the start since timer will do any retry because even a
		// fail status from the start function can actually result in a start! Aaaaarrrrgh!!
		SetState(PROG_START);
		PeriodicTimer_ms(TIMERID_START_TIMEOUT, START_TIMEOUT_MS);
		if (DoRestart)
		{	evxstat = program->restart(EVXA::NO_WAIT);
			if (EVXA_IsError(program, evxstat, "restart")) { is_success = FALSE; }
		}
		else
		{	evxstat = program->start(EVXA::NO_WAIT);
			if (EVXA_IsError(program, evxstat, "start")) { is_success = FALSE; }
		}
		ELAPSED("just after program->start");
	}
	return is_success;
}	// NewTest



/*****************************************************************************
* *** EndWafer ***
*
*  DESCRIPTION:
*	Do end of wafer processing. Called when an end of wafer is reported by
*	the prober.
*****************************************************************************/
void IntfSQA::EndWafer(ProgramControl* program)
{
	if (EndOfWafer)	{ return; } // ignore extra end of wafer signals

	LogEvent(SEV_INFO, LMSG_END_WAFER);
	EVXAStatus	evxstat;
	EndOfWafer = TRUE;
	WaferInfoOk = FALSE;
	evxstat = program->setEndOfWafer();
	EVXA_IsError(program, evxstat, "setEndOfWafer");
	switch (EOWSummaryMode)
	{
		case SUMMARY_PARTIAL:
			evxstat = program->outputPartialSummary();
			EVXA_IsError(program, evxstat, "outputPartialSummary");
			break;
		case SUMMARY_FINAL:
			evxstat = program->outputFinalSummary();
			EVXA_IsError(program, evxstat, "outputFinalSummary");
			break;
		default:
			break;
	}
	// start NewWafer delay timer; when it expires we will request new wafer info
	if (!EndOfProduct && State != WAIT_NEW_WAFER && State != NEW_WAFER_POLL)
	{	SetState(WAIT_NEW_WAFER);
		if (OneShotTimer_ms(TIMERID_NEWWAFER_DELAY, NewWaferDelay_s*THOUSAND))
		{	LogEvent(SEV_INFO, LMSG_WAFER_DELAY__l, NewWaferDelay_s);
		}
	}
}



/*****************************************************************************
* *** EndLot ***
*
*  DESCRIPTION:
*	Do end of lot processing. Called when an end of lot is reported by
*	the prober.
*****************************************************************************/
void IntfSQA::EndLot(ProgramControl* program)
{
	if (EndOfProduct) { return; }

	LogEvent(SEV_INFO, LMSG_END_LOT);
	SetState(READY); // stops the timer if it is running
	EndOfProduct = TRUE;
	LotInfoOk = FALSE;
	if (!EndOfWafer)
	{	EndWafer(program);
	}
	if (CommsMode == POLLING_MODE)
	{	SetPollingTimer(SlowPollingInterval_ms); // go slow until there is something to do
	}
}



/*****************************************************************************
* *** PollSites ***
*
*  DESCRIPTION:
*	If prober/handler is ready to test then it calls NewTest. If a "wait"
*	response is received the polling timer is started so that this function
*	is called at intervals until parts are ready.
*	Returns FALSE only if polling cannot continue due to an error.
*****************************************************************************/
boolean IntfSQA::PollSites(ProgramControl* program)
{
	LOGENTRY("PollSites");

	if (CommsMode != POLLING_MODE) { return TRUE; }

	if (!MultiSiteInfoOk && !GetMultiSiteInfo(program)) { return FALSE; }

	if (BinningIncomplete) { return FALSE; }

	if (Polling)
	{	if (QuerySites(program))
		{	SetPollingTimer(0); // stop polling since we know there are parts
			if (NewTest(program))
			{	if (IsError()) { ClrError(); }
				return TRUE;
			}
		}
		// if no parts, no error and already have polling timer running then return
		return TRUE;
	}

	// start PERIODIC poll timer
	return SetPollingTimer(PollingInterval_ms);
}



/*****************************************************************************
* *** QuerySites ***
*
*  DESCRIPTION:
*	Polls the handler. Runs the test program and returns true if site(s) are
*	ready, program is loaded & there was no error.
*****************************************************************************/
boolean IntfSQA::QuerySites(ProgramControl* program)
{
	LOGENTRY("QuerySites");

	DBG_VAL(SIM_STATE);
	SIM_COMMS_RECV(QRY_PH_READY_RSP);
	if (!Comms->SendAndRecv(QRY_PH_READY))
	{	LogEvent(SEV_ERROR, LMSG_COMMS__s, Comms->GetErrorText());
		return FALSE;
	}
	if (!strequ(Comms->GetRecvMsg(), QRY_PH_READY_RSP))		// check for ready message
	{
		if (strequ(Comms->GetRecvMsg(), QRY_PH_EOW_RSP))	// check for end of wafer
		{	EndWafer(program);
		}
		if (strequ(Comms->GetRecvMsg(), QRY_PH_EOL_RSP))	// check for end of lot
		{	EndLot(program);
		}
		return FALSE;
	}

	SIM_COMMS_RECV(QRY_SITES_RSP);
	if (!Comms->SendAndRecv(QRY_SITES))
	{	LogEvent(SEV_ERROR, LMSG_COMMS__s, Comms->GetErrorText());
	 	return FALSE;
	}
	// check for no sites ready (null message)
	if (strequ(Comms->GetRecvMsg(), QRY_SITES_RSP_NONE))
	{	return FALSE;
	}

	// we have parts so get the index time
	ProfileIndexTime = (ProfileTestTime != FIRST_RUN) ? BinningTimer.elapsed_s() : 0.0;
	DBGV_VAL(ProfileIndexTime);

	if (!TestProgramLoaded)
	{	return FALSE;
	}
	
	// Determine which sites are full (have parts loaded)
	// parse list of sites
	int SiteNum;
	for (SiteNum = 0; SiteNum <= MaxOccupiedSiteNum; SiteNum++)
	{	OccupiedSites[SiteNum] = FALSE;
	}
	OccupiedSitesCount = 0;

    char* l;
	char * pszSite = strtok_r(Comms->GetRecvMsg(), ",;", &l);
	while (pszSite)
	{	SiteNum = atoi(pszSite);
		// convert site numbering (enVision site numbers start at 1)
		SiteNum += SiteNumOffset;
		if (!ValidSite(SiteNum))
		{	LogEvent(SEV_ERROR, LMSG_INVALID_SITE__d, SiteNum);
			return FALSE;
		}
		if (SiteNum <= MaxOccupiedSiteNum)
		{	if (!OccupiedSites[SiteNum])
			{	OccupiedSites[SiteNum] = TRUE;
				++OccupiedSitesCount;
				DBGV_MSG3("Site ", SiteNum, " is occupied"); 
			}
			else
			{	LogEvent(SEV_WARN, LMSG_OCC_SITE_NUM_DUP);
			}
		}
		else
		{	LogEvent(SEV_WARN, LMSG_SITE_NUM_TOO_BIG__dd, SiteNum, MaxOccupiedSiteNum);
		}
		pszSite = strtok_r(0, ",;", &l);
	}
	DBG_VAL(OccupiedSitesCount);

	// Determine which sites to be selected based on loaded sites and full sites
	for (SelectedSitesCount = 0, SiteNum = 1; SiteNum <= LoadedSitesCount; ++SiteNum)
	{	// go through the loaded sites
		if (SiteNum <= MaxOccupiedSiteNum) // Make sure the device can support this site
	    {	SelectedSites[SiteNum] = (OccupiedSites[SiteNum] && LoadedSites[SiteNum]) ? TRUE : FALSE;
			if (SelectedSites[SiteNum])
			{	++SelectedSitesCount;
				DBG_MSG3("Site ", SiteNum, " is selected"); 
			}
		}
		else
		{	SelectedSites[SiteNum] = 0;
		}
	}
	DBG_VAL(SelectedSitesCount);
	if (SelectedSitesCount == 0)
	{	LogEvent(SEV_NOTICE, LMSG_NO_SITES_TO_SELECT__d, LoadedSitesCount);
		return FALSE;
	}
	return TRUE;
}	// QuerySites



/*****************************************************************************
* *** GetMultiSiteInfo ***
*
* DESCRIPTION:
*	Get multisite coordinate information.
*	Sets:
*		LoadedSites
*		LoadedSitesCount
*		OccupiedSitesCountMax
*		MaxOccupiedSiteNum
*		XCoordOffsets
*		YCoordOffsets
*****************************************************************************/
boolean IntfSQA::GetMultiSiteInfo(ProgramControl* program)
{
	LOGENTRY("GetMultiSiteInfo");
	DBG_ASSERT(OccupiedSites != NULL);
	DBG_ASSERT(SelectedSites != NULL);
	DBG_ASSERT(XCoordOffsets != NULL);
	DBG_ASSERT(YCoordOffsets != NULL);

	MultiSiteInfoOk = FALSE;

	if (LoadedSitesCount <= 0)
	{	// this can happen if eim_proc is killed and restarted
		LoadedSitesCount = program->getNumberOfLoadedSites() - 1;
		if (EVXA_IsError(program, "getNumberOfLoadedSites")) { return FALSE; }
		LoadedSites = program->getLoadedSites();
		if (EVXA_IsError(program, "getLoadedSites")) { return FALSE; }
		DBG_VAL(LoadedSitesCount);
		if (LoadedSitesCount <= 0)
		{	LogEvent(SEV_SEVERE, LMSG_NO_SITES_LOADED);
			return FALSE;
		}
	}
	ASSERT(LoadedSites != NULL);

#ifdef DEBUG_TEST_SIM
	if (LoadedSitesCount > SIM_MAX_SITES) // max for this simulation
	{	PutStr("SIM WARNING: LoadedSitesCount > SIM_MAX_SITES");
		LoadedSitesCount = SIM_MAX_SITES;
		MaxOccupiedSiteNum = LoadedSitesCount;
	}
	zstr d_buf;
	d_buf.sprintf(QRY_MSITE_INFO_RSP_INTRO__d, LoadedSitesCount);
	for (int yoffset = 0; yoffset < LoadedSitesCount; ++yoffset)
	{	int DevSiteNum = yoffset + 1 - SiteNumOffset;
		// simulate a vertical row for multisite
		d_buf.sprintf(QRY_MSITE_INFO_RSP_SITE__dd, DevSiteNum, yoffset);
	}
	SIM_COMMS_RECV(d_buf);
#endif
	// Request wafer coords multisite info
	if (!Comms->SendAndRecv(QRY_MSITE_INFO))
	{	LogEvent(SEV_ERROR, LMSG_COMMS__s, Comms->GetErrorText());
		return FALSE;
	}
	LogEvent(SEV_INFO, LMSG_SITE_INFO__s, Comms->GetRecvMsg());

	// check for wafer not ready response
	if (strequ(Comms->GetRecvMsg(), QRY_MSITE_INFO_NOT_READY_RSP))
	{
		LogEvent(SEV_WARN, LMSG_DEV_NOT_READY);
		return FALSE;	// not ready
	}
	// parse the returned message
	// format: "<#sites>;<site>:<xoff>,<yoff>[;...]"
	// where: xoff & yoff are the offsets from the base die
	// build the site offset array which is used to build the site array
	int 		nParsed, nchRead;
	nParsed = sscanf(Comms->GetRecvMsg(), "%d%n", &OccupiedSitesCountMax, &nchRead);
	if (nParsed != 1)
	{	LogEvent(SEV_ERROR, LMSG_PARSING_MSG__s, Comms->GetRecvMsg());
		DBG_VAL(nParsed);
		return FALSE;
	}
	if (OccupiedSitesCountMax < 0 || OccupiedSitesCountMax > LoadedSitesCount)
	{	LogEvent(SEV_ERROR, LMSG_TOO_MANY_SITES__dd, LoadedSitesCount, OccupiedSitesCountMax);
		return FALSE;
	}
	// Init the array (keep separate from next loop) This and the MaxOccupiedSiteNum being set by
	// the largest site number allows the site numbers to be larger than the number of sites.
	// For example 3 sites 1,2, and 4.
	//   LoadedSites    - What the test program can do
	//   OccupiedSites  - What the prober thinks it is about to test
	//   SelectedSites  - What the tester will test and bin (Loaded AND Occupied)
	if (OccupiedSitesCount <= 0)
	{	for (ev_SiteNumber i = 0; i <= ev_MaxSite; i++)
		{	OccupiedSites[i] = FALSE;
			SelectedSites[i] = FALSE;
		}
		OccupiedSitesCount = 0;
	}
	MaxOccupiedSiteNum = 0;
	for (int n = 0, Posn = 0; n < OccupiedSitesCountMax; n++)
	{
		int 	SiteNum, XOffset, YOffset;
		Posn += nchRead;
		nParsed = sscanf(Comms->GetRecvMsg()+Posn, ";%d:%d,%d%n", &SiteNum, &XOffset, &YOffset, &nchRead);
		if (nParsed != 3) // MAGIC!!
		{	LogEvent(SEV_ERROR, LMSG_PARSING_MSG__s, Comms->GetRecvMsg());
			DBG_VAL(nParsed);
			return FALSE;
		}
		// convert site numbering (enVision site numbers start at 1)
		SiteNum += SiteNumOffset;
		if (!ValidSite(SiteNum))
		{	LogEvent(SEV_ERROR, LMSG_INVALID_SITE__d, SiteNum);
			return FALSE;
		}
		XCoordOffsets[SiteNum] = XOffset;
		YCoordOffsets[SiteNum] = YOffset;
//!!! select here if select once rather than with each new test
//		OccupiedSites[SiteNum] = TRUE;
//		++OccupiedSitesCount;
//		// Select site if it is loaded in enVision program and test site is occupied
//		SelectedSites[SiteNum] = LoadedSites[SiteNum];
//		DBG_MSG4("SelectedSites[", SiteNum, "]=", SelectedSites[SiteNum]);
		if (SiteNum > MaxOccupiedSiteNum) { MaxOccupiedSiteNum = SiteNum; }
	}
	
	ASSERT(MaxOccupiedSiteNum > 0);
	if (MaxOccupiedSiteNum > OccupiedSitesCountMax)
	{	LogEvent(SEV_ERROR, LMSG_PARSING_MSG__s, Comms->GetRecvMsg());
		return FALSE;
	}

	MultiSiteInfoOk = TRUE;
	return TRUE;
}	// GetMultiSiteInfo



/*****************************************************************************
* *** HandlerSet ***
*
*  DESCRIPTION:
*	Sends a "set" type command to the handler. These are non-query commands.
*	Successful completion of the command is verified via HandlerVerify.
*****************************************************************************/
boolean IntfSQA::HandlerSet(const char* cmd)
{
	SIM_COMMS_ACK();
	if (!Comms->Send(cmd))
	{	LogEvent(SEV_ERROR, LMSG_COMMS__s, Comms->GetErrorText());
	 	return FALSE;
	}
	return HandlerVerify(cmd);
}



/*****************************************************************************
* *** HandlerQuery ***
*
*  DESCRIPTION:
*	Sends a query command to the handler and waits for the response. The process
*	will remain busy here until a response is received or a timeout occurs.
*****************************************************************************/
boolean IntfSQA::HandlerQuery(const char* cmd)
{
	if (!Comms->SendAndRecv(cmd))
	{	LogEvent(SEV_ERROR, LMSG_COMMS__s, Comms->GetErrorText());
	 	return FALSE;
	}
	return TRUE;
}



/*****************************************************************************
* *** HandlerVerify ***
*
*  DESCRIPTION:
*	Checks to see tha the last command (string should be passed in cmd)
*	executed properly. Verifies both that the last command was successful
*	and that the last command the handler received matches the one sent.
*	This routine also collects the handler communications time. If the
*	cmd status is a non-success code then the time will reflect the extra delay
*	required to wait for a good response.
*****************************************************************************/
boolean IntfSQA::HandlerVerify(const char* cmd)
{
	LOGENTRY("HandlerVerify");
	HandlerCommsTime = OperationalTimer.split_s();
	if (VerifyCommandAction)
	{
		int CmdStatus = 0;
		for (int count = 0; count < MAX_TRIES_CMD_CHK; count++)
		{	
			SIM_COMMS_RECV(QRY_CMD_STATUS_RSP);
			if (!Comms->SendAndRecv(QRY_CMD_STATUS))
			{	LogEvent(SEV_ERROR, LMSG_COMMS__s, Comms->GetErrorText());
			 	return FALSE;
			}
			CmdStatus = atoi(Comms->GetRecvMsg());
			if (CmdStatus == 0)
			{	break;
			}
			HandlerCommsTime = OperationalTimer.split_s();
			ms_sleep(RETRY_DELAY_CMD_CHK_MS * count);
		}
		// verify before reporting command failure in case it was badly communicated
		if (VerifyCommandString)
		{	SIM_COMMS_RECV(cmd);
			if (!Comms->SendAndRecv(QRY_ECHO))
			{	LogEvent(SEV_ERROR, LMSG_COMMS__s, Comms->GetErrorText());
		 		return FALSE;
			}
			if (strcmp(cmd, Comms->GetRecvMsg()) != 0)
			{	LogEvent(SEV_ERROR, LMSG_CMD_VERIFY_FAIL__ss, cmd, Comms->GetRecvMsg());
				return FALSE;
			}
		}
		if (CmdStatus != 0)
		{	LogEvent(SEV_ERROR, LMSG_CMD_FAIL__sd, cmd, CmdStatus);
			return FALSE;
		}
	}
	DBG_VAL(HandlerCommsTime);
	return TRUE;
}



/*****************************************************************************
* *** HandlerBin ***
*
*  DESCRIPTION:
*	Sends the bin command to the handler to bin one site.
*****************************************************************************/
boolean IntfSQA::HandlerBin(int site, int bin, int /*serial*/)
{
	LOGENTRY("HandlerBin");
	BinMessage.sprintf(CMD_BIN__dd, site, bin);
	boolean f = HandlerSet(BinMessage);
	BinningTimer.start();
	return f;
}



/*****************************************************************************
* *** DoBinning ***
*
*  DESCRIPTION:
*	Runs the binning process for multiple sites. Calls HandlerBin to format
*	and send the bin message. Handles recovery if a binning operation is
*	interrupted by a communications error.
*****************************************************************************/
void IntfSQA::DoBinning(ProgramControl* program, const int array_size,
			                     const int* site, const int* serial,
								 const int* hwbin, const int* swbin, const int* pass)
{
	LOGENTRY("DoBinning");
	ASSERT(array_size > 0);
	ASSERT(array_size <= ev_MaxSite+1);
	ASSERT(site != 0 && serial != 0 && hwbin != 0 && swbin != 0 && pass != 0);

    // Bin the selected sites
	int 	_serial, _hwbin, _swbin, _pass;
	BinningIncomplete = TRUE;

	DBG_VAL(array_size);
	DBG_VAL(MaxOccupiedSiteNum);
	DBG_VAL(OccupiedSitesCount);
	BinMessage.erase();
    for (int SiteNum = 1; SiteNum <= MaxOccupiedSiteNum; ++SiteNum)
	{	// try to bin each selected site
		DBGV_MSG4("OccupiedSites[", SiteNum, "]=", OccupiedSites[SiteNum]);
		if (OccupiedSites[SiteNum])
		{	// this site had a part, bin it - dump if untested
			if (SiteNum < array_size && site[SiteNum]) // NOTE short circuit eval prevents bounds error
			{	_hwbin  = hwbin[SiteNum];
				if (_hwbin > MaxBin)
				{	_hwbin = ExceedBin;
					LogEvent(SEV_WARN, LMSG_EXCEED_BIN__ddd, MaxBin, SiteNum, ExceedBin);
				}
				_serial = serial[SiteNum];
				_swbin  = swbin[SiteNum];
				_pass   = pass[SiteNum];
			}
	    	else
			{	_hwbin = DumpBin;
				_serial = 0;
				_swbin  = NO_SWBIN;
				_pass   = 0;
				LogEvent(SEV_WARN, LMSG_DUMPING_PART__dd, SiteNum, DumpBin);
			}

			if (!BinMessage.empty()) { BinMessage << "; "; } // append command separator
			BinMessage.sprintf(CMD_BIN__dd, SiteNum, _hwbin);
			PrintStats(program, SiteNum, _serial, _hwbin, _swbin, _pass);
			OccupiedSites[SiteNum] = 0; // mark site as no longer full
			--OccupiedSitesCount;
		}
		else if (SiteNum < array_size && site[SiteNum]) // NOTE short circuit eval prevents bounds error
		{	LogEvent((State != RESET ? SEV_ERROR : SEV_DEBUG), LMSG_PROG_SITE_NO_EIM_SITE__d, SiteNum);
		}
    }
	DBG_ASSERT(OccupiedSitesCount == 0);

	if (State == RESET)
	{	BinningIncomplete = FALSE;
	}
	else
	{
		SetState(BINNING);
		if (BinMessage.empty() || HandlerSet(BinMessage.c_str()))
		{	BinningIncomplete = FALSE;
		}
		else
		{	LogEvent(SEV_WARN, LMSG_COMMS_ERROR_BINNING);
			// start timer which will retry bin message at intervals
			PeriodicTimer_ms(TIMERID_RETRY_BINNING, BinCommsErrorInterval_ms);
		}
		BinningTimer.start();
	}
	DBG_VAL(SIM_STATE);
} // DoBinning



//////////////////////////////////////////////////////////////////////////////
//		EIM Event Entry Point Functions
//////////////////////////////////////////////////////////////////////////////



/*****************************************************************************
* *** IntfSQA::ExtIntfInit ***
*
* DESCRIPTION:
*	Each test program has an object EVO_ExtIntf which contains the names
*	of external interface methods. After the program is loaded, this
*	object is sent to Foreman, Foreman initializes each test method
*	by calling following routine. Remember, this routine could be called
*	more than once if multiple test programs contain this method.
*	The parameters tcid and progno shows the test program this method
*	belongs to. If they are 0, then this method belongs to Foreman
*	default external interface method. The default method's name is
*	configured in the database file controllers.dbm. When Foreman is
*	executed, it gets the name from ev_cm, then call this routine to
*	initialize the method. This default method will handle external
*	interfaces when there is no test program loaded.
*	It is suggested that you register the interrupt signal line
*	you are interested and set the test program selection choice
*	inside this routine. These two calls are available in
*	ev_extintf_lib.hxx. You can register more than one hardware
*	signals and software signals at a time.
*****************************************************************************/
void IntfSQA::ExtIntfInit(ProgramControl* program, const int head)
{
	LOG_EP1(EXTINTF_INIT, head);

	// store a local copy of test head
	// if we are a default EIM then the head value will be negative
	if (head < 0)
	{	Head = -head;
		DefaultEim = TRUE;
	}
	else
	{	Head = head;
	}

	TestProgramLoaded = program->isProgramLoaded();
	EVXA_IsError(program, "isProgramLoaded");

	gethostname(HostName.ptr(), HostName.capacity());
	HostName.adjust();

	if (TestProgramLoaded)
	{	// get the test head connection (for writeln that doesn't use program pointer)
		TestheadConnection *temp_thc = program->getTestheadConnection();
		if (!EVXA_IsError(program, "getTestheadConnection")) { TestHeadConn = temp_thc; }
	}

	// writeln test
	TestHeadConn->writeln(STDOUT, ""); // trivial case should write nothing
	PutStr("BEGIN writeln test");
	const char min_graph = ' ';
	char chr;
	const size_t max_writeln_test_len = 132;
	zstr str;
	for (size_t test_len = 1; test_len < max_writeln_test_len; ++test_len)
	{
		str.clear();
		for (size_t len = 0; len < test_len; ++len)
		{	
			while (!isgraph(chr)) { ++chr; if (chr == 0) { chr = min_graph; break; } }
			str << chr++;
		}
		PutStr(str.c_str());
	}
	str.clear();
	for (size_t len = 0; len < BUFSIZ-3; ++len) { str << ' '; }
	PutStr(str.c_str());
	PutStr("\nEND writeln test\n");

	LogEvent(SEV_NOTICE, LMSG_INIT__sds, CompileDate(), InstanceCount, DefaultEim ? MSG_I_AM_DEFAULT_EIM : "");

	DoInit(program);
} // IntfSQA::ExtIntfInit



/*****************************************************************************
* *** IntfSQA::ExtIntfInput ***
*
* DESCRIPTION:
*	Invoked when the interrupt daemon informs a signal about the incoming input.
*	Foreman delivers this input signal to test programs according to following
*	algorithm: 
*
*	0. If no registered test program, call default method.
*	1. If only one test program is registered, then call its method.
*	2. If more than one are registered, but one of them is the selected
*	   active test program, then its method is called.
*	3. If in the case of 2, none is the selected active, then Foreman
*	   will select one test program according to EV_SELECT_ACTIVE_TP
*	   selection. This selection will be default to EV_MOST_RECENT.
*
*	hwid is the hardware identifier.
*	event is an id for simulation to determine which event caused the entry.
*****************************************************************************/
void IntfSQA::ExtIntfInput(ProgramControl* program, int head, int hwid, int event)
{
	LOG_EP3(EXTINTF_INPUT, head, hwid, event);
	ASSERT(Comms != NULL);
	if (!Comms->IsGpib() || !Comms->IsValid()) { return; }

	char		sp_status;

	if (State == HALT)
	{	// skip processing if halted
		LogEvent(SEV_NOTICE, LMSG_INPUT_IN_HALT_STATE);
		Comms->GetGpib()->serial_poll(sp_status); // clear the SRQ
		Comms->GetGpib()->srq_reinterrupt(); // Cause new interrupt if more than one SRQ was active
		return;
	}
	if (IsError())
	{	ClrError(); // keep going
	}
   
	// SRQ Mask Bit definitions:
	//		0 (0x01) - Start 1. Reset by BIN command.
	//		1 (0x02) - Start 2. Reset by rstEDR command.
	//		2 (0x04) - Start 3. Reset by rstEDR command.
	//		3 (0x08) - Start 4. Reset by rstEDR command.
	//		4 (0x10) - MAV
	//		5 (0x20) - ESR summary - Set when any (ESR & ESE) bit set. Reset by *ESR? or *CLS
	//		6 (0x40) - RSV
	//		7 (0x80) - unused
	if (Comms->GetGpib()->serial_poll(sp_status))
	{	// handler needs service - the order of evaluation is important (EOW, START)
		// end-of-wafer from prober
		if (!LinkEstablished)
		{	LinkEstablished = TRUE; // prober/handler is there
			LogEvent(SEV_NOTICE, LMSG_CONNECTED);
			ClrError();
			SetPollingTimer(0); // stop polling for its presence
		}
		if (sp_status & START2)
		{	EndWafer(program);
		}
		if (sp_status & START1) // test-start from prober
		{
			BinningIncomplete = FALSE; // must restart binning if prober/handler says it is ready to test
			if (State == READY || State == WAIT_NEW_WAFER || State == NEW_WAFER_POLL)
			{	NewTest(program);
			}
			else
			{	LogEvent(SEV_WARN, LMSG_START_WHILE_NOT_READY);
			}
		}
		// GPIB Device reports an error
		if (sp_status & ESR)
		{
			SIM_COMMS_RECV("32");
			Comms->SendAndRecv("*ESR?");	// query for the error type
			LogEvent(SEV_SEVERE, LMSG_GPIB_CFG_FAIL_ESR__X, atoi(Comms->GetRecvMsg()));
		}
	} // handler needs service

	Comms->GetGpib()->srq_reinterrupt(); 	// Cause new interrupt if more than one SRQ was active
} // IntfSQA::ExtIntfInput



/*****************************************************************************
* *** IntfSQA::ExtIntfTimerExpire ***
*
* DESCRIPTION:
*	Invoked when one of the timers expires.
*****************************************************************************/
void IntfSQA::ExtIntfTimerExpire(ProgramControl* program, const int timerId)
{
	LOG_EP1(EXTINTF_TIMER_EXPIRE, timerId);

	// shutdown timers as they occur if halted
	if (State == HALT)
	{	StopTimer(timerId);
		return;
	}

	if (timerId == TIMERID_POLL)
	{	// check for connection
		if (!LinkEstablished)
		{	if (CheckCommLink())
			{	// talking again; stop the slow poll timer
				SetPollingTimer(0);
			}
			else
			{	return; // keep trying
			}
		}
		PollSites(program);
	}

	else if (timerId == TIMERID_POSTBIN_DELAY)
	{	// check for connection & poll for full sites
		StopTimer(timerId);	// required
		PollSites(program);
	}

	else if (timerId == TIMERID_NEWWAFER_POLL)
	{	if (NewWafer(program))
		{	SetState(READY); // stops the timer
			PollSites(program);
		}
	}

	else if (timerId == TIMERID_NEWWAFER_DELAY)
	{	SetState(READY); // stops the timer
		if (NewWafer(program))
		{	PollSites(program);
		}
		SIM_EIM_GPIB_POLL(SIM_SRQ_VALUE); // sim send parts ready SRQ
	}

	else if (timerId == TIMERID_START_TIMEOUT)
	{	// StartTest will stop the timer
		LogEvent(SEV_WARN, LMSG_START_FAIL);
		SetState(PROG_START);
		if (DoRestart)
		{	EVXA_IsError(program, program->restart(EVXA::NO_WAIT), "restart");
		}
		else
		{	EVXA_IsError(program, program->start(EVXA::NO_WAIT), "start");
		}
	}

	else if (timerId == TIMERID_ENDOFTEST_TIMEOUT)
	{	// EndOfTest will stop the timer
		if (program->getBreak() == EVX_FilterOff)
		{	LogEvent(SEV_SEVERE, LMSG_NO_ENDOFTEST);
			StatusReport(program);
			program->reset();
			EVXA_IsError(program, "reset");
		}
		else
		{	LogEvent(SEV_WARN, LMSG_BRK_NO_ENDOFTEST);
		}
	}

	else if (timerId == TIMERID_RETRY_BINNING)
	{	// if there was an error during the binning process; attempt to complete it now
		if (BinningIncomplete)
		{	if (LinkEstablished && HandlerSet(BinMessage))
			{	BinningIncomplete = FALSE;
				LogEvent(SEV_NOTICE, LMSG_COMPLETED_INTR_BINNING);
				StopTimer(timerId);
				PollSites(program);
			}
		}
		else
		{	StopTimer(timerId);
			PollSites(program);
		}
	}
} // ExtIntfTimerExpire



/*****************************************************************************
* *** IntfSQA::ExtIntfExit ***
*
* DESCRIPTION:
*	ExtIntfExit() is invoked when a test program is deleting, or
*	external interface methods are changed by a user from the
*	OperatorTool. In the later case, older methods are deleted,
*	new methods are created. You do not need to call any unregister
*	calls because system will do all unregister work for you. last
*	is TRUE when this method is the last one registered with fid.  
*	Tcid and progno are both 0 when this is a default extintf.
*****************************************************************************/
void IntfSQA::ExtIntfExit(ProgramControl* program, boolean last)
{
	LOG_EP1(EXTINTF_EXIT, last);
    program->clearStatus();
	if (TestProgramLoaded)
	{	const char *str = program->getLotInformation(EVX_LotNextSerial);
		EVXA_IsError(program, "getLotInformation:EVX_LotNextSerial");
		LogEvent(SEV_INFO, LMSG_NEXT_SERIAL__s, EV_NS(str));
	}

	SetPollingTimer(0); // stop polling timer if running
	SetState(HALT); // clean up other timers etc.

	if (last && Comms && Comms->IsSerial())
	{	// to avoid serial port hang remove fd from select loop on last instance destruct
		RemoveStreamFromServer(Comms->GetFd());
	}
} // IntfSQA::ExtIntfExit



/*****************************************************************************
* *** IntfSQA::StartTest ***
*
* DESCRIPTION:
*	StartTest() is invoked when a regular Ev_exec starts to execute a 
*	flow object. Tcid and progno identify which tcid and which program
*	number is executing, s_id indicates which process issued the execute
*	command, c_id is the command number of the originated process.
*
* APPLICATION DESCRIPTION:
*	Also tarts the lot if the prober was not ready at load time.
*****************************************************************************/
void IntfSQA::StartTest(ProgramControl* program, const char *text_msg)
{
	LOG_EP1(START_TEST, text_msg);
	ELAPSED("StartTest entry point");
    program->clearStatus();
	DBG_VAL(State);

	DoRestart = FALSE; // clear flag; would be true for restart
	ErrorCountPerTest = 0; // reset error count

	if (State == PROG_START)
	{	StopTimer(TIMERID_START_TIMEOUT);
		SetState(PROG_RUNNING);
		PeriodicTimer_ms(TIMERID_ENDOFTEST_TIMEOUT, ENDOFTEST_TIMEOUT_MS);
	}
	else if (State == HALT)
	{	return;
	}
	else
	{	// user pressed start button
		DBG_MSG("-------------------- User Start --------------------");
		if (AutoStart)
		{	// user start while handler already running automatically (AutoStart TRUE after initial start)
			LogEvent(SEV_WARN, LMSG_USER_START);
			// to keep things in sync, set flag to do restart instead of start when handler starts
			DoRestart = TRUE;
			// fix up serial numbers
    		const char *str = program->getLotInformation(EVX_LotNextSerial);
			DBG_VAL(EV_NS(str));
			if (str && !EVXA_IsError(program, "getLotInformation:EVX_LotNextSerial"))
    		{	int fixup_snum = atoi(str) - program->getNumberOfSelectedSites();
				if (!EVXA_IsError(program, "getNumberOfSelectedSites"))
				{	DBG_VAL(fixup_snum);
					zstr fixup_snum_str; fixup_snum_str << fixup_snum;
					EVXAStatus evxstat = program->setLotInformation(EVX_LotNextSerial, fixup_snum_str.c_str());
					EVXA_IsError(program, evxstat, "setLotInformation:EVX_LotNextSerial");
				}
			}
			return; // Do no more for extraneous user Start.
		}
		SetState(PROG_START_USER);
		NewTest(program); // select sites, lot/wafer info; does not issue a new start in PROG_START_USER state
		SetState(PROG_RUNNING_USER);
	}

	// Error condition?
	if (State == HALT) { return; }
	if (IsError()) { ClrError(); } // keep going

	if (EndOfProduct)	// try to start a new lot
	{	NewLot(program);
	}
} // IntfSQA::StartTest



/*****************************************************************************
* *** IntfSQA::EndOfTest ***
*
* DESCRIPTION:
*	EndOfTest() is invoked when the test is completed and after reset.
*	To turn on site info messages (data passed to EndOfTest):
*		% shmem +C 31 bits ghost 8
*****************************************************************************/
void IntfSQA::EndOfTest(ProgramControl* program, const int array_size, const int site[], const int serial[], const int hwbin[], const int swbin[], const int pass[])
{
	LOG_EP2(END_OF_TEST, array_size, "site, serial, hwbin, swbin, pass");
	ELAPSED("EndOfTest entry point");

	DBG_ARRAY(site, array_size);
	DBG_ARRAY(serial, array_size);
	DBG_ARRAY(hwbin, array_size);
	DBGV_ARRAY(swbin, array_size);
	DBGV_ARRAY(pass, array_size);

	switch (State)
	{
		case PROG_RUNNING_USER:
			if (!AutoStart)
			{	AutoStart = TRUE; // only do the following once
				EnableComms(TRUE);
			}
			// intentional fall-through!

		case PROG_RUNNING:
			ProfileTestTime = OperationalTimer.elapsed_s();
			StopTimer(TIMERID_ENDOFTEST_TIMEOUT);
			SetState(PROG_COMPLETE);
			break;
	
		case RESET:
			ProfileTestTime = 0.0;
			break;

		default:
			// user pressed start button
			LogEvent(SEV_DEBUG, LMSG_EOT_UNEXPECTED_STATE);
			return; // don't do binning on a user Start
	}

	// Skip if in error condition
	if (IsError()) { return; }

    // Bin the selected sites
	DoBinning(program, array_size, site, serial, hwbin, swbin, pass);

	if (State != RESET)
	{
		EnableComms(TRUE);
		SetState(READY); // prior to PollSites, since it can call NewTest which sets the state
#		ifdef DEBUG_TEST_SIM
		ms_sleep(SIM_IDX_TIME_MS);
#		endif
		if (CommsMode == POLLING_MODE)
		{	// Allow dead time after binning since handler may not do comms well when busy.
			if (PostBinDelay_ms > PollingInterval_ms)
			{	// start ONE-SHOT post bin poll delay; after the delay PollSites will be called
				SetPollingTimer(0); // give it a rest (some handlers can't handle polling while binning)
				DBG_MSG3("Post-bin delay of ", PostBinDelay_ms, " ms");
				OneShotTimer_ms(TIMERID_POSTBIN_DELAY, PostBinDelay_ms);
			}
			else
			{	PollSites(program);
			}
		}
		SIM_EIM_GPIB_POLL(SIM_SRQ_VALUE); // moved 2001-08-27
	}
	DBG( CERR << "\n\n\n" );
} // EndOfTest



/*****************************************************************************
* *** IntfSQA::Resetting ***
*
* DESCRIPTION:
*	Invoked when ev_central sends a reset command to Ev_exec. 
*****************************************************************************/
void IntfSQA::Resetting(ProgramControl* program, const char *text_msg)
{
	LOG_EP1(RESETTING, text_msg);

	DBGV( DebugDump() );
	ClrError();
	if (State == PROG_START)
	{	StopTimer(TIMERID_START_TIMEOUT);
	}
	else if (State == PROG_RUNNING)
	{	StopTimer(TIMERID_ENDOFTEST_TIMEOUT);
	}
	SetPollingTimer(0);
	SetState(RESET);
	ErrorCountPerTest = 0;	// reset error count (maybe try to recover)
} // IntfSQA::Resetting



/*****************************************************************************
* *** IntfSQA::EndOfReset ***
*
* DESCRIPTION:
*	Invoked when ev_central detects the Ev_exec() has finished resetting.
*	The reset sequence will generate an EndOfTest between the Resetting event
*	and this one.
*****************************************************************************/
void IntfSQA::EndOfReset(ProgramControl* program, const char *text_msg)
{
	LOG_EP1(END_OF_RESET, text_msg);

	// check and process user options
	UserOptions(program);

	if (InitOnReset)
	{	DoInit(program);
	}
	else
	{	SetState(READY);
	}
	PollSites(program);
	EnableComms(TRUE);
	SIM_EIM_GPIB_POLL(SIM_SRQ_VALUE); // added 2001-11-20
} // IntfSQA::EndOfReset



/*****************************************************************************
* *** IntfSQA::ChangeState ***
*
* DESCRIPTION:
*	ChangeState() is invoked when a test program is changing its state.
*	The state enum number and its string are passed to the method.
*	ChangeState is sent either from ev_central or Ev_exec.
EVX_PROGRAM_STATE values:
    EVX_PROGRAM_LOADING
    EVX_SESSION_STARTING
    EVX_CADENCE_LOADING
    EVX_ENVISION_LOADING
    EVX_CADENCE_LOADED
    EVX_ENVISION_LOADED
    EVX_PROGRAM_LOADED
    EVX_PROGRAM_UNLOADED
    EVX_PROGRAM_SAVING
    EVX_CADENCE_SAVING
    EVX_ENVISION_SAVING
    EVX_PROGRAM_SAVED
    EVX_PROGRAM_UNLOADING
    EVX_PROGRAM_LOAD_FAILED
    EVX_PROGRAM_NAME_CHANGED
    EVX_PROGRAM_PATHNAME_CHANGED
    EVX_PROGRAM_START
    EVX_PROGRAM_RESET
    EVX_PROGRAM_RESET_DONE
    EVX_PROGRAM_CALIBRATING
    EVX_PROGRAM_PATLOADING
    EVX_PROGRAM_CALFILE_LOAD
    EVX_PROGRAM_CALFILE_SAVE
    EVX_PROGRAM_TRANSLATING
    EVX_PROGRAM_RESOLVING
    EVX_PROGRAM_EIM_CHANGE
    EVX_ENVISION_DLOG_CHANGE
    EVX_PROGRAM_OVERRIDE_CHANGE
    EVX_PROGRAM_BREAK_CHANGE
    EVX_PROGRAM_TRACE_CHANGE
    EVX_PROGRAM_CALIBRATING_DONE
    EVX_PROGRAM_TRANSFER_PROFILE
    EVX_PROGRAM_READY
    EVX_PROGRAM_RUNNING
******************************************************************************/
void IntfSQA::ChangeState(ProgramControl* program, EVX_PROGRAM_STATE state, const char *text_msg)
{
	LOG_EP2(TEST_PROG_STATE_CHANGE, state, text_msg);
} // IntfSQA::ChangeState



/*****************************************************************************
* *** IntfSQA::LoadTestProg ***
*
* DESCRIPTION:
*	LoadTestProg() is invoked when ev_central is loading a test program.
*	Since the test program is loading, its program number is unknown.
*****************************************************************************/
void IntfSQA::LoadTestProg(ProgramControl* program, const char *text_msg)
{
	LOG_EP1(LOADING_TEST_PROG, text_msg);
} // IntfSQA::LoadTestProg



/*****************************************************************************
* *** IntfSQA::EndLoadTestProg ***
*
* DESCRIPTION:
*	EndLoadTestProg() is invoked when ev_central completes the loading 
*	operation. The new program number is passed and test program object
*	name is passed. If the new program has external interface methods, then
*	these methods will be initialized and receives the following routine call.
*	Otherwise, the default external interface method will receive this call.
*****************************************************************************/
void IntfSQA::EndLoadTestProg(ProgramControl* program, const char *text_msg)
{
	LOG_EP1(END_OF_LOAD_TEST_PROG, text_msg);
	TestProgramLoaded = TRUE;
	LotInfoOk 	= FALSE;
	WaferInfoOk = FALSE;
	MultiSiteInfoOk  = FALSE;
	DoRestart 	= FALSE;
	ClrError();

	if (VERIFYF(program == NULL)) { return; }
	LoadedSitesCount = program->getNumberOfLoadedSites() - 1;
	if (EVXA_IsError(program, "getNumberOfLoadedSites")) { return; }
	LoadedSites = program->getLoadedSites();
	if (EVXA_IsError(program, "getLoadedSites")) { return; }
	DBG_VAL(LoadedSitesCount);

	if (LoadedSitesCount > 0)
	{
		ASSERT(LoadedSites != NULL);
		// get info needed for probing
		if (NewLot(program))
		{	if (NewWafer(program))
			{	SetState(READY);
			}
		}
	}
	else
	{	LogEvent(SEV_SEVERE, LMSG_NO_SITES_LOADED);
	}
} // IntfSQA::EndLoadTestProg



/*****************************************************************************
* *** IntfSQA::SaveTestProg ***
*
* DESCRIPTION:
*	SaveTestProg() is invoked when ev_central is saving a test program.
*	s_id is the command originator, c_id is the command number.
*	progno is the program number that is saving. Proname is the path name
*	of the saving file.
*****************************************************************************/
void IntfSQA::SaveTestProg(ProgramControl* program, const char *text_msg)
{
	LOG_EP1(SAVING_TEST_PROG, text_msg);
} // IntfSQA::SaveTestProg



/*****************************************************************************
* *** IntfSQA::EndSaveTestProg ***
*
* DESCRIPTION:
*	EndSaveTestProg() is invoked when ev_central completes the saving
*	operation. s_id is the command originator, c_id is the command
*	number.
*****************************************************************************/
void IntfSQA::EndSaveTestProg(ProgramControl* program, const char *text_msg)
{
	LOG_EP1(END_OF_SAVE_TEST_PROG, text_msg);
} // IntfSQA::EndSaveTestProg



/*****************************************************************************
* *** IntfSQA::DeletingTestProg ***
*
* DESCRIPTION:
*	DeletingTestProg() is invoked when a test program is about to be 
*	deleted,  progno is the test program number being deleted .
*****************************************************************************/
void IntfSQA::DeletingTestProg(ProgramControl* program, const char *text_msg)
{
	LOG_EP1(DELETING_TEST_PROG, text_msg);
	TestProgramLoaded = FALSE;
	LoadedSitesCount = 0;
	SetState(HALT);
} // IntfSQA::DeletingTestProg



/*****************************************************************************
* *** IntfSQA::EndDeleteTestProg ***
*
* DESCRIPTION:
*	EndDeleteTestProg() is invoked when a test program is deleted. 
*	ev_central will automately switch to another test program. Curprog 
*	indicates the existing test program, not the one was deleted.
*	Only default external interface method receives this call.
*
*	Apparently only the default EIM will see this entry point since normal mode
*	EIM instances are deleted before this comes.
*****************************************************************************/
void IntfSQA::EndDeleteTestProg(ProgramControl* program, const char *text_msg)
{
	LOG_EP1(END_OF_DELETE_TEST_PROG, text_msg);
} // IntfSQA::EndDeleteTestProg



/*****************************************************************************
* *** IntfSQA::ExtIntfSendCommand ***
*
* DESCRIPTION:
*	Called when a client wants to send a command to a device.
*	This is the way commands other than the ones in the EIM can be called.
*	For example: setting/querying temperature.
*****************************************************************************/
void IntfSQA::ExtIntfSendCommand(ProgramControl* program, const ExtIntfPort port_type, const int address, const char *commandData, const int responseNeeded, const int fid)
{
	LOG_EP5(EXTINTF_SEND_COMMAND, port_type, address, commandData, responseNeeded, fid);
	ASSERT(program != NULL);
	ASSERT(commandData != NULL);

	if (port_type == EXTINTF_GPIB && Comms != NULL && Comms->IsValid() && address == Comms->GetGpib()->address() /* && *commandData != '\0' */)
	{
		Comms->Send(commandData);
		if (responseNeeded)
		{
			SIM_COMMS_RECV("DEBUG SAMPLE");
			Comms->Recv();
			if (Comms->GetRecvLen() != 0)
			{	StoreGpibResponse(Comms->GetRecvMsg(), fid); // StoreGpibResponse should have been defined to accept const char*
			}
			else
			{	LogEvent(SEV_ERROR, LMSG_NO_DATA);
			}
		}
	}
	else if (port_type == EXTINTF_SERIAL && Comms != NULL && Comms->IsValid() && address == Comms->GetNumber())
	{
		if (*commandData == '@')	// if 1st char is @ then its a local EIM command
		{
			++commandData;	// skip the intro character
			if (strcmp(commandData, "TL")==0)	// test-link
			{	ASSERT(responseNeeded);
				StoreGpibResponse(Comms->CheckLink() ? "1" : "0", fid);
			}
			if (strcmp(commandData, "IN")==0)	// init
			{	DoInit(program);
			}
		}
		else	// send the command to the handler
		{
			SIM_COMMS_RECV("SIM RESPONSE");
			if (Comms->SendAndRecv(commandData))
			{	if (responseNeeded)
				{	StoreGpibResponse(Comms->GetRecvMsg(), fid);
				}
			}
			else
			{	LogEvent(SEV_ERROR, LMSG_COMMS__s, Comms->GetErrorText());
			}
		}
	}
}



/*****************************************************************************
* *** IntfSQA::ExtIntfGetData ***
*
* DESCRIPTION:
*	Called when a client wants to get data from a device.
*****************************************************************************/
void IntfSQA::ExtIntfGetData(ProgramControl* program, const ExtIntfPort port_type, const int address, char *commandData, const int fid)
{
	LOG_EP4(EXTINTF_GET_DATA, port_type, address, commandData, fid);
	ASSERT(program != NULL);

	if (port_type == EXTINTF_GPIB && Comms && Comms->IsGpib() && Comms->IsValid() && Comms->GetGpib()->address() == address)
	{	ASSERT(commandData != NULL); 
		GetStoredGpibResponse(commandData, fid);
	}
	else if (port_type == EXTINTF_SERIAL && Comms && Comms->IsSerial() && Comms->IsValid() && Comms->GetNumber() == address)
	{	ASSERT(commandData != NULL); 
		GetStoredGpibResponse(commandData, fid);
	}
}



/*****************************************************************************
* *** IntfSQA::ErrorReport ***
*
* DESCRIPTION:
*	ErrorReport() is called when an error has occurred in Ev_exec.
*	This allows the EIM's to respond to error messages.
*****************************************************************************/
void IntfSQA::ErrorReport(ProgramControl* program, boolean response, const char *error_msg, int num_of_buttons, const char *button_labels, const char *severity, WORD destination)
{
	LOG_EP6(ERROR_REPORT, response, error_msg, num_of_buttons, button_labels, severity, destination);
}



/*****************************************************************************
* *** IntfSQA::EvxioMessage ***
*
* DESCRIPTION:
*	EvxioMessage() is called when data that is written to a stream that
*	EIM_Proc is interested in.  The message and what stream is sent.
*****************************************************************************/
void IntfSQA::EvxioMessage(ProgramControl* program, boolean responseNeeded, boolean responseAquired, const char* /*evxio_msg*/, DSP_HDR* /*rpl*/, SOCK_IPC* /*sipc*/)
{
	// not logging evxio_msg contents since they are already seen in dataview and/or log stream
	LOG_EP4(EVXIO_MESSAGE, responseNeeded, responseAquired, "<evxio_msg>", "DSP_HDR *rpl, SOCK_IPC *sipc");
}



/*****************************************************************************
* *** IntfSQA::CompileDate ***
*****************************************************************************/
const char* IntfSQA::CompileDate( void)
{
   return( __DATE__ " " __TIME__);
}
