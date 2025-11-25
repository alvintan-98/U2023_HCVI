/*******************************************************************************

	Module : TI_Prober.cxx
	Purpose: Source file for TI_Prober EIM

	History:
		Original - Michael Holman 1999.05.20
********************************************************************************

The following settings can be configured via op var string.
The function is enabled if the letter appears anywhere in the string.
	// 'R' - re-initialize on each reset
	// 'L' - operational logging for the EIM
	// 's' - I/O logging for serial P849 protocol
	// 'g' - I/O logging for GPIB (ICS/parallel port)


Probing Flow Chart
------------------
All serial transactions are initiated by the tester.
Any bad responses to serial requests will go through a retry/recovery
process handled by the P849_Serial class. If recovery is not possible
an error is generated and the process halts until user action. This applies
to each of the serial blocks in the diagram and so is not shown.

Note:
If any errors occur the program must be reset to clear them.

*******************************************************************************/
#ifdef NEVER // chart looks better as non-comment in NEdit

                     -----------
                    ( START LOT )
                     -----------
                          |
                  -----------------      -----------------  
                 ( ON LOAD PROGRAM )    (  ON START TEST  )<---
                  -----------------      -----------------     |
                          |                      |             |
                          |<---------------------          ----
                          |                               |
                          |                    -------------------------
                          |                   |  WAIT FOR START BUTTON  |
                          |                    ------------------------- 
                          |                               A
              -------------------------   NULL response   |
NewLot       |      REQUEST START      |>-----------------
             |      (serial: CF)       |
              ------------------------- 
                          |
              ------------------------- 
             |   REQUEST MAPPER INFO   |
             |   (serial: CD, CDA)     |
              ------------------------- 
                          |
              -------------------------
NewWafer     |   REQUEST WAFERID LOT   |<-----------------
             |    (serial: CZ, CU)     |      ^           |
              -------------------------       |           |
                          |                   |           |
                          /\                  |           |
                         /  \         ----------------    |
                        /    \  yes  | Delay and retry |  |
                       / NULL \----->|    up to Max    |  |
                       \ MSG? /      |  Retries then   |  |
                        \    /       |-----------------|  |
                         \  /        |  	QUIT	   |  |
                          \/          -----------------   |
                          | no                            |
              -------------------------                   |
             |   REQUEST DEVICE INFO   |                  |
             |   (serial: SWA, SWB)    |                  |
              -------------------------                   |
                          |                               |
              -------------------------                   |
NewTest      |  START TEST FROM PROBER |<-------          |
             |  (parallel: prb->ate)   |        |         |
              -------------------------         |         |
                          |                     |         |
              -------------------------         |         |
             |     REQUEST DIE X,Y     |        |         |
             |      (serial: CG)       |        |         |
              -------------------------         |         |
                          |                     |         |
              -------------------------         |         |
             |   EXECUTE TEST PROGRAM  |        |         |
              -------------------------         |         |
                          |                     |         |
              -------------------------         |         |
             |      SEND BIN DATA,     |        |         |
             |      TEST COMPLETE      |        |         |
             |  (parallel: ate->wmc)   |        |         |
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
             |  (parallel: prb->ate)   |
              -------------------------


// Note: not requesting multisite info for each test so we will be testing invalid die at edges etc.
// Dean Mahoney of TI says that this is handled by OS test and wafer map SW.

#endif // NEVER



// IMPORT LIBRARIES ************************************************************

#include "TI_Prober.hxx"
#include "TI_Prober.mid"
#include "debug_goodies.hxx"


#ifdef DEBUG_TEST_SIM
#define P849_SIM_RECV(s)	P849.SetRecvMsg((s))
#define GPIB_SIM_RECV(s)	gpib_port->set_sim_listen((s))
#define GPIB_SIM_POLL(c)	gpib_port->set_sim_poll((c))
#define _MAX_SIM_COUNT		10
#else
#define P849_SIM_RECV(s)
#define GPIB_SIM_RECV(s)
#define GPIB_SIM_POLL(c)
#endif


// General
const char	STR_MODULE_NM[] 			= "TI_Prober";
const char	STR_ICS_MIN_REV_DATE[]		= "1999.08.18"; // YYYY.MM.DD format
const char	STR_ICS_TBL_DATE[]			= "19990818";   // YYYYMMDD format
const char	STR_ICS_HND_NUM[]			= "15";		 	// HID? response (set by config jumpers)
const char	STR_ICS_CFG_ID[]			= "TI_Prober";
const char	STR_OPVAR_NM_OPTIONS[]		= "TI_Prober_Options";

const int	ICS_GPIB_ADDR_BASE			= 4;
const int	LONG_LONG_STR_BUF_SIZE		= 30;	// 64bit int range = +/-1.8E19 so [21] is ok for decimal
const long	DFLT_NEW_WAFER_DELAY_MS 	= 1000;	// ms
const int	DFLT_NEW_WAFER_MAX_RETRIES	= 2;

// Wafermap Computer commads
const char	WMCMSG_REQ_TS[]             = "CF"; 	// checks that WMC is ready
const char	WMCMSG_REQ_WMC_ID[]         = "CD"; 	// info for datalog
const char	WMCMSG_REQ_WMC_SW_REV[]     = "CDA";	// info for datalog
const char	WMCMSG_REQ_WAFER_ID[]       = "CZ"; 	// info for datalog
const char	WMCMSG_REQ_LOT_INFO[]       = "CU"; 	// info for datalog (stripped down CZ)
const char	WMCMSG_REQ_MSITE_INFO[]     = "SWA";	// for tester wafermapping
const char	WMCMSG_REQ_DEV_INFO[]       = "SWB";	// for tester wafermapping
const char	WMCMSG_REQ_XY[]             = "CG"; 	// base die coordinates

// Configuration file name & env var that will override the default name
const char	STR_DFLT_CFG_FILE_NAME[]	= "ti_prober.cfg";
const char	STR_CFG_FILE_ENVVAR_NAME[]	= "TI_PROBER_CFG_FILE";

// Parallel - Default values
const long	DFLT_BIN_SETUP_TIME_US 		= 3000;
const long	DFLT_EOS_SETUP_TIME_US 		= 0;
const long	DFLT_MULT_EOS_SETUP_TIME_US	= 10000;
const long	DFLT_BIN_PULSE_WIDTH_US		= 6000;
const long	DFLT_EOS_PULSE_WIDTH_US		= 5000;
const long	DFLT_PAR_HNDSHK_TIMEOUT_MS 	= 100;	// ms
const int	DFLT_PAR_MAX_RETRIES		= 1;
const int	DFLT_PAR_SITE_OFFSET		= 0;
const boolean	DFLT_PAR_NEG_LOGIC		= TRUE;
const double	DFLT_GPIB_TIMEOUT		= 1.0;	// seconds

// Parallel - Max Retry/Handshake Fail Action strings
const char	STR_RETEST[] = "RETEST";
const char	STR_RETRY[]  = "RETRY";
const char	STR_HALT[]	 = "HALT";
const char* DFLT_PAR_MAX_RETRY_ACTION = STR_RETEST;
const char* DFLT_PAR_HNDSHK_FAIL_ACTION = STR_RETRY;

// GPIB ICS SRQ bit definitions
enum
{
	START1 = 0x01,	// Start 1. Reset by BIN command.
	START2 = 0x02,	// Start 2. Reset by BIN command.
	START3 = 0x04,	// Start 3. Reset by BIN command.
	START4 = 0x08,	// Start 4. Reset by BIN command.
	MAV    = 0x10,	// 
	ESR    = 0x20,	// ESR summary - Set when any (ESR & ESE) bit set. Reset by *ESR? or *CLS
	RSV    = 0x40	// service request
};


// Serial - Default values
const char	STR_DFLT_COMMS_BUS[]		= "PH";
const char	STR_DFLT_COMMS_CFG[]		= "9600,8,N,1";
const long	DFLT_SER_HNDSHK_TIMEOUT		= 1000; // ms
const long	DFLT_SER_MSG_CHAR_TIMEOUT	= 1000; // ms
const long	DFLT_SER_MSG_TOTAL_TIMEOUT	= 5000; // ms
const int	DFLT_SER_RETRY_DELAY 		= 10;	// ms
const int	DFLT_SER_MAX_RETRIES		= 3;
const int	DFLT_SER_MAX_RECOVERIES 	= 1;


// Error Codes and Message strings
// Message text strings (must coincide with MsgCode enum)
const char *TI_Prober::Text[] =
{
	// system messages
	"",
	"\"%s\"",
	"0x%X",
	"Expected: \"%s\", Actual: \"%s\"",
	"Expected: %d, Actual: %d",
	"Min: %d, Actual: %d",
	"Max: %d, Actual: %d",
	"Min: %d, Max: %d, Actual: %d",
	"Error code: %d",
	"Command: \"%s\", Result: \"%s\"",
	"Command: \"%s\", Result: %d",
	"Invalid site (%d)",
	"",	// end of system messages

	// informational messages
	"", // info introducer
	"Verify ICS Box is addressed correctly and powered.\n",
	"", // end of informational messages

	// warning messages
	"WARNING: ", // warning introducer
	"WMC not ready",
	"", // end of warning messages

	// error messages
	"ERROR: ", // error introducer
	"Configuring serial communications",
	"Invalid P849 protocol object",
	"Bad parallel interface timing",
	"Program start",
	"Program restart",
	"Serial communications",
	"Parsing message: ",
	"WMC transaction: ",
	"WMC data not available: ",
	"WMC binning failed (handshake failure)",
	"WMC missing handshake edge",
	"Too many sites requested. More than are loaded in the program: ",
	"No sites are loaded in the program",
	"ProgramControl function failed",
	"Initializing GPIB controller",
	"Unexpected GPIB serial poll data: ",
	"ICS firmware revision does not support required features",
	"ICS response data not found",
	"ICS using wrong configuration jumper setting",
	"ICS error",
	"" // end of error messages
};



/*****************************************************************************
* *** TI_Prober - constructor/destructor routines ***
*****************************************************************************/
// Called by constructor
void	TI_Prober::init_local_member_data()
{
	LOGENTRY("init_local_member_data");
	gpib_port = 0;
	Started = FALSE;
	DoRestart = FALSE;
	ResetInProgress = FALSE;
	CommsOk = TRUE;
	MultiSiteInfoOk = FALSE;
	LogEnabled = FALSE;
	InitOnReset = FALSE;
	Error = FALSE;
	ErrMsgBuf = new char[DEFAULT_BUF_SIZE];
	FinalErrorCode = SYS_NONE;
	InitialErrorCode = SYS_NONE;
	TotalErrorCount = 0;
	LoadedSitesCount = 0;
	OccupiedSitesCount = 0;
	MaxOccupiedSiteNum = 0;
	LoadedSites = 0;
	OccupiedSites = new int[ev_MaxSite+1];
	SelectedSites = new int[ev_MaxSite+1];
	XCoordOffsets = new int[ev_MaxSite+1];
	YCoordOffsets = new int[ev_MaxSite+1];
	EndOfWafer = 0;
	EndOfProduct = 0;
	NewWaferDelay = DFLT_NEW_WAFER_DELAY_MS;
	NewWaferMaxRetries = DFLT_NEW_WAFER_MAX_RETRIES;
	GPIBTimeout = DFLT_GPIB_TIMEOUT;
	ParHsTimeout = DFLT_PAR_HNDSHK_TIMEOUT_MS;
	ParHsMaxRetries = DFLT_PAR_MAX_RETRIES;
	ParHsFailAction     = TI_Prober::HALT;
	ParHsMaxRetryAction = TI_Prober::HALT;
	ParSiteOffset = DFLT_PAR_SITE_OFFSET;
	ParNegLogic = DFLT_PAR_NEG_LOGIC;
	TdBin  = DFLT_BIN_SETUP_TIME_US;
	TdEos  = DFLT_EOS_SETUP_TIME_US;
	TdMEos = DFLT_MULT_EOS_SETUP_TIME_US;
	TpwBin = DFLT_BIN_PULSE_WIDTH_US;
	TpwEos = DFLT_EOS_PULSE_WIDTH_US;
	ParHsEdge = 0;
#ifdef DEBUG_TEST_SIM
	SimCount = 0;	// debug device count (0 means starting point)
	InitOnReset = TRUE;
	LogEnabled	= TRUE;
	P849.EnableLogIO(TRUE);
#endif
}



// Called by destructor
void	TI_Prober::free_local_member_data()
{
	LOGENTRY("free_local_member_data");
	if (ErrMsgBuf)     { delete[] ErrMsgBuf; }
	if (OccupiedSites) { delete[] OccupiedSites; }
	if (SelectedSites) { delete[] SelectedSites; }
	if (XCoordOffsets) { delete[] XCoordOffsets; }
	if (YCoordOffsets) { delete[] YCoordOffsets; }
}



//////////////////////////////////////////////////////////////////////////////
//		EIM Support Functions
//////////////////////////////////////////////////////////////////////////////



// this is used because getOpVar bug causes seg vio if called after reset
OpVarStruct* TI_Prober::LookupOpVar(ProgramControl *program, const char* name)
{
	int num_opvars = program->getNumOpVars();
	if (EVXA_LogError(program, "getNumOpVars")) { return 0; }
	if (num_opvars > 0)
	{	OpVarStruct *pov = program->getOpVarList();
		if (EVXA_LogError(program, "getOpVarList")) { return 0; }
		for (int i = 0; i < num_opvars; i++, pov++)
		{	if (strcmp(pov->name, name) == 0)
			{	return pov;
			}
		}
	}
	return 0;
}



/*****************************************************************************
* *** TI_Prober::DoInit ***
*
* DESCRIPTION:
*	Reads the configuration file and set up serial and GPIB comms accordingly.
*****************************************************************************/
void TI_Prober::DoInit(ProgramControl *program, int head)
{
	const char		*str;

#ifdef DEBUG_TEST_SIM
	cerr << "<<<************************ NOTICE ************************>>>\n"
	        "\tRunning " << __FILE__ << " in debug test simulation mode.\n"
	        "<<<********************************************************>>>\n";
#endif

	Started = FALSE;

	// get the option string & set flags according to whether specific chars are in str
	OpVarStruct *pov = LookupOpVar(program, STR_OPVAR_NM_OPTIONS);
	if (pov)
	{	// re-initialize on each reset
		InitOnReset = strchr(pov->value_value, 'R') ? TRUE : FALSE;
		// operational logging for the EIM
		LogEnabled	= strchr(pov->value_value, 'L') ? TRUE : FALSE;
		// I/O logging for serial P849 protocol
		P849.EnableLogIO(strchr(pov->value_value, 's') ? TRUE : FALSE);
	}

	// init serial
	const char *fname = getenv(STR_CFG_FILE_ENVVAR_NAME);
	fname = (fname ? fname : STR_DFLT_CFG_FILE_NAME);
	CfgProfile 	cfg(fname);

	if (LogEnabled)
	{	cerr << STR_MODULE_NM << ": Configuration file: \"" << fname << "\""
		     << (cfg.IsOpen() ? "\n" : " NOT FOUND. Using defaults.\n");
	}

	cfg.SetSection("General");
	// re-initialize on each reset (opvar overrides)
	InitOnReset = pov ? InitOnReset : cfg.GetBool("Init_On_Reset", FALSE);
	// operational logging for the EIM (opvar overrides)
	LogEnabled = pov ? LogEnabled : cfg.GetBool("Enable_Log", FALSE);
	boolean PerHeadCfg = cfg.GetBool("Use_Per_Head_Config", FALSE);

	cfg.SetSection("Wafer");
	NewWaferDelay      = cfg.Get("New_Wafer_Delay",  DFLT_NEW_WAFER_DELAY_MS);
	NewWaferMaxRetries = cfg.Get("Max_Retries",      DFLT_NEW_WAFER_MAX_RETRIES);

	// allow per-head or general settings
	cfg.SetSection("P849_Serial", (PerHeadCfg && head > 0 ? head : -1));
	
	char strbuf[DFLT_BUF_SIZE];
	const char* busstr = strbuf; // for debug code
	cfg.GetStr(strbuf, sizeof(strbuf), "Comms_Bus", STR_DFLT_COMMS_BUS);
#ifdef DEBUG_TEST_SIM
	busstr = "PORTA";
#endif
	if (!P849.ConfigComm(cfg.Get("Comms_Config", STR_DFLT_COMMS_CFG), busstr, head))
	{	LogError(ERR_SERIAL_CONFIG, P849.GetErrorMsg());
		return;
	}

	// Note: negative timeouts will result in 0ms timeouts.
	P849.SetHandshakeTimeout(   cfg.Get("Handshake_Timeout",	 DFLT_SER_HNDSHK_TIMEOUT));
	P849.SetMessageCharTimeout( cfg.Get("Message_Char_Timeout",  DFLT_SER_MSG_CHAR_TIMEOUT));
	P849.SetMessageTotalTimeout(cfg.Get("Message_Total_Timeout", DFLT_SER_MSG_TOTAL_TIMEOUT));
	P849.SetRetryDelay(         cfg.Get("Retry_Delay",  		 DFLT_SER_RETRY_DELAY));
	P849.SetMaxRetries(         cfg.Get("Max_Retries",  		 DFLT_SER_MAX_RETRIES));
	P849.SetMaxRecoveries(      cfg.Get("Max_Recoveries",		 DFLT_SER_MAX_RECOVERIES));
	// opvar overrides config file setting
	P849.EnableLogIO(pov ? P849.IsEnableLogIO() : cfg.GetBool("Enable_Log_IO", FALSE));
	// double check to make sure its OK
	if (!P849.IsValid())
	{	LogError(ERR_P849_INVALID);
		return;
	}

	// init parallel
	cfg.SetSection("Parallel", (PerHeadCfg && head > 0 ? head : -1));

	TdBin           = cfg.Get("Bin_Start",		    DFLT_BIN_SETUP_TIME_US);
	TdEos           = cfg.Get("EOS_Start",		    DFLT_EOS_SETUP_TIME_US);
	TdMEos          = cfg.Get("Multiple_EOS_Start", DFLT_MULT_EOS_SETUP_TIME_US);
	TpwBin          = cfg.Get("Bin_Length",  	    DFLT_BIN_PULSE_WIDTH_US);
	TpwEos          = cfg.Get("EOS_Length",  	    DFLT_EOS_PULSE_WIDTH_US);
	ParHsTimeout    = cfg.Get("Handshake_Timeout",  DFLT_PAR_HNDSHK_TIMEOUT_MS);
	ParHsMaxRetries = cfg.Get("Max_Retries",        DFLT_PAR_MAX_RETRIES);

	// verify that timing makes sense
	if ( !(	TdEos < TdMEos &&
			(TdEos + TpwEos) < TdMEos &&
			(TdBin + TpwBin) < TdMEos &&
			TdBin >= 0 && TdEos >= 0 && TdMEos >= 0 && TpwBin >= 0 && TpwEos >= 0 &&
			ParHsTimeout >= 0 && ParHsMaxRetries >= 0 && GPIBTimeout >= 0) )
	{	LogError(ERR_BAD_PARALLEL_TIMING);
		return;
	}
	HndShkTimer.timeout(ParHsTimeout);
	if (LogEnabled && ParHsTimeout == 0) { cerr << STR_MODULE_NM << ": Handshaking is disabled\n"; }

	str = cfg.Get("Handshake_Fail_Action", DFLT_PAR_HNDSHK_FAIL_ACTION);
	if      (strcasecmp(str, STR_RETRY) == 0)  { ParHsFailAction = TI_Prober::RETRY; }
	else if (strcasecmp(str, STR_RETEST) == 0) { ParHsFailAction = TI_Prober::RETEST; }
	else                                       { ParHsFailAction = TI_Prober::HALT; }

	str = cfg.Get("Handshake_Max_Retry_Action", DFLT_PAR_MAX_RETRY_ACTION);
	if (strcasecmp(str, STR_RETEST) == 0)      { ParHsMaxRetryAction = TI_Prober::RETEST; }
	else                                       { ParHsMaxRetryAction = TI_Prober::HALT; }

	ParSiteOffset   = cfg.Get("Site_Offset",        DFLT_PAR_SITE_OFFSET);
	ParNegLogic     = cfg.Get("Neg_Logic",          DFLT_PAR_NEG_LOGIC);
	GPIBTimeout = static_cast<eVt_time>(cfg.Get("GPIB_Timeout", DFLT_GPIB_TIMEOUT));

	InitParallel(head);
	if (gpib_port)
	{	// I/O logging for GPIB (ICS/parallel port)
		if (pov)
		{	gpib_port->enable_log(strchr(pov->value_value, 'g') ? TRUE : FALSE);
		}
		else
		{	gpib_port->enable_log(cfg.GetBool("Enable_Log_IO", FALSE));
		}
	}

	DBG_MSG("\tDoInit complete\n");
}



/*****************************************************************************
* *** InitParallel ***
*
* DESCRIPTION:
*	Sets up the ICS box.
*****************************************************************************/
void TI_Prober::InitParallel(int head)
{
	zstr	gpib_string;
	char	listen_data[MAX_LISTEN_LEN+1];
	int 	data_len;
	
	// Create/configure the GPIB object.
	// GPIB address is base (4) + head #.
	// This is because the ICS box is permanently installed in the tester
	if (!gpib_port)
	{	 gpib_port = new eVt_gpib_log(eV_gpib_ph_bus, ICS_GPIB_ADDR_BASE+head, head, this);
 		if (!gpib_port->initialize())	// possible args: my_address, eos_char, time
		{	int 	code;
			char	err_msg_buf[DEFAULT_BUF_SIZE];
			gpib_port->error(code, err_msg_buf, TRUE);
			ASSERT(strlen(err_msg_buf) < DEFAULT_BUF_SIZE);
			LogError(ERR_GPIB_INIT, EV_NS(err_msg_buf));
			return;
		}
	}
#ifdef DEBUG_TEST_SIM
	gpib_port->enable_log(TRUE);
#endif
	gpib_port->timeout(GPIBTimeout);
	gpib_port->remote_enable();

	// get the ICS version string
	gpib_port->talk("*IDN?");
	GPIB_SIM_RECV("Ver 2010.12.31");
	gpib_port->listen(listen_data, data_len, MAX_LISTEN_LEN);
	cout << STR_MODULE_NM << "ICS Version: " << EV_NS(listen_data) << endl;

	// parse out revision number for comparision
	const char * REV_INTRO_STR = "Ver";
	char *RevDateStr = strstr(listen_data, REV_INTRO_STR);
	if (!RevDateStr)
	{	LogError(ERR_ICS_NO_DATA);
		return;
	}
	RevDateStr += strlen(REV_INTRO_STR);	// skip past intro
	while (isspace(*RevDateStr)) { RevDateStr++; }	// skip white

	// handle 2 or 4 digit year dates from 1980-2079 (YY.MM.DD or YYYY.MM.DD formats)
	zstr	date;
	if (atoi(RevDateStr) < 1900)	// convert YY to YYYY
	{	if (atoi(RevDateStr) > 80) { date = "19"; } // prepend century
		else                       { date = "20"; }
	}
	date += RevDateStr;
	if (strcmp(date, STR_ICS_MIN_REV_DATE) < 0)
	{	LogError(ERR_ICS_OLD_REV);
		return;
	}

	// Query/verify configuration lines setup. These are four TTL inputs with
	// pull-ups that are read by the ICS box. For this EIM, only a specific config
	// setting is allowed.
	gpib_port->talk("HID?");
	GPIB_SIM_RECV(STR_ICS_HND_NUM);
	gpib_port->listen(listen_data, data_len, MAX_LISTEN_LEN);
	cout << STR_MODULE_NM << ": ICS Configuration number: " << EV_NS(listen_data) << endl;
	if (!strstr(listen_data, STR_ICS_HND_NUM))
	{	LogError(ERR_ICS_BAD_CFG, Text[SYS_EXPECT_ACTUAL__ss], STR_ICS_HND_NUM, listen_data);
		return;
	}

	// Query current handler config ID string & verify.
	gpib_port->talk("ID?");
	GPIB_SIM_RECV(STR_ICS_CFG_ID);
	gpib_port->listen(listen_data, data_len, MAX_LISTEN_LEN);
	cout << STR_MODULE_NM << ": ICS Configuration ID: " << EV_NS(listen_data) << endl;
	if (!strstr(listen_data, STR_ICS_CFG_ID))
	{	LogError(ERR_ICS_BAD_CFG, Text[SYS_EXPECT_ACTUAL__ss], STR_ICS_CFG_ID, listen_data);
		return;
	}

	// Query table download date & check if the interface has the current table.
	// If not then download the current table.
	gpib_port->talk("CAL:DATE?");
	GPIB_SIM_RECV(STR_ICS_TBL_DATE);
	gpib_port->listen(listen_data, data_len, MAX_LISTEN_LEN);
	cout << STR_MODULE_NM << ": Lookup Table Revision is " << EV_NS(listen_data) << endl;  
	if (listen_data[0] == '\0')
	{	LogError(ERR_ICS_NO_DATA);
		return;
	}
	if (strstr(listen_data, STR_ICS_TBL_DATE))
	{	// If this point is reached then the ICS revision is OK and the correct Handler
		// number is selected but the table is not correct; so download config.
		// Note: This EIM only loads one configuration.

		// Set the ESE, SRQMask
		// SRQ Bit definitions:
		//		0 - Start 1. Reset by BIN command.
		//		1 - Start 2. Reset by BIN command.
		//		2 - Start 3. Reset by BIN command.
		//		3 - Start 4. Reset by BIN command.
		//		4 - MAV
		//		5 - ESR summary - Set when any (ESR & ESE) bit set. Reset by *ESR? or *CLS
		//		6 - RSV
		//		7 - unused
		// IEEE-488.2 ESR (Event Status Register) bit definitions:
		//	These can be masked by ESE (Event Status Enable register)
		//		0 - Operation Complete
		//		1 - Request Control
		//		2 - Query Error
		//		3 - Device Dependent Error
		//		4 - Execution Error
		//		5 - Command Error
		//		6 - User request
		//		7 - Power On
		gpib_port->talk("*ESE 3C"); 	// allow errors
		gpib_port->talk("SRQmask 24");	// allow start1-4 and ESR

		// Set up configuration for 4 sites:
		//  	#1 is bins and test-start from prober
		//		#2 is for site lines and leading (falling) edge of handshake
		//		#3 is for trailing (rising) edge of handshake (start3)
		//		#4 is for end-of-wafer from prober (start4)
		//		Note: Requires cable to connect WMC handshake to both start 2 & 3,
		//		prober test-start to start 1, and prober end-of-wafer to start 4.
		// Using handler 15 requires no pull down jumpers on the config lines.
		// Config byte:
		//		0 - start pulse/enable inputs (0=enables; 1=mult start pulses)
		//		1 - multiple end-of-test outputs (0=single, 1=mult)
		//		2 - bin output coding (0=one of x; 1=binary)
		//		3 - start pulse & enable polarity (0=active low; 1=active high)
		//		4 - end pulse polarity (0=active low; 1=active high)
		//		5 - bin output polarity (0=active low; 1=active high)
		//		6 - bin output multiplexed on 1st set of bin lines (bin11-18)
		//		7 - 8/16 line mode (0=8; 1=16)
		gpib_string.reset() << "Handler " << STR_ICS_HND_NUM << ",4,#00100101," << STR_ICS_CFG_ID;
		gpib_port->talk(gpib_string);
		// change site 3 start polarity to positive to catch rising edge of handshake
		gpib_port->talk("EDRpol 3,1");

		// Set the EOT timing
		// Format: "Timing <handler-num>,<setup-delay>,<EOT-width>,<hold-time>"
		char	llbuf[LONG_LONG_STR_BUF_SIZE];
		gpib_string.reset() << "Timing " << STR_ICS_HND_NUM  << "," \
			<< lltostr(static_cast<long long>(TdEos), llbuf)  << "," \
			<< lltostr(static_cast<long long>(TpwEos), llbuf) << "," \
			<< lltostr(static_cast<long long>(TpwBin), llbuf);
		gpib_port->talk(gpib_string);

		// set the table revision date
		gpib_string.reset() << "CAL:DATE " << STR_ICS_TBL_DATE;
		gpib_port->talk(gpib_string);

		// save the srqmask
		gpib_port->talk("*PSC 0");

		// save parameter data in flash in the interface
		gpib_port->talk("*SAV 0");
		sleep(1);
   } // download table
 
   //clear status
   gpib_port->talk("*CLS");

   //Reset the interface box so it reads current configuration
   gpib_port->talk("*RST");
}



/*****************************************************************************
* *** ParallelBin ***
*
* DESCRIPTION:
*	Send Test Complete & bin data to wafermap computer via parallel.
*****************************************************************************/
boolean TI_Prober::ParallelBin(ProgramControl *program, const int array_size, const int site[], const int hwbin[])
{
	ASSERT(array_size <= ev_MaxSite);

	for (int site_num = 1; site_num < array_size; site_num++)
	{
		if (!site[site_num]) { continue; }	// skip if site not tested

		// convert site and bin values as req'd
		int site_val = site_num + ParSiteOffset;
		int bin_val  = hwbin[site_num];
		if (ParNegLogic)
		{
			site_val = (~site_val) & 0xFF;
			bin_val  = (~bin_val ) & 0xFF;
		}

		for (int retries = 0; ; retries++) // start retry loop
		{
			// enable timer post prior to causing events
			if (ParHsTimeout != 0) // skip handshake if timeout is zero
			{	HndShkTimer.allow_post();
			}

			// set site lines, set bin lines and do EOS pulse
			// Note: Testsite2 on the ICS is not really a test site; its bin lines are used to
			// tell the WMC the binary site number.
			char	buf[DEFAULT_BUF_SIZE];
			int nchr = sprintf(buf, "Testsite 2; SetBin %d; Testsite 1; Bin %d", site_val, bin_val);
			ASSERT(nchr < DEFAULT_BUF_SIZE);
			gpib_port->talk(buf);
#ifdef DEBUG_TEST_SIM
			ExtIntfInput(program, 1, 0, RSV | START2);	// send start 2 (handshake low)
			ExtIntfInput(program, 1, 0, RSV | START3);	// send start 3 (handshake high)
#endif
			if (ParHsTimeout == 0) { break; } // skip handshake if timeout is zero

			// wait for the handshake
			// blocks until either the handshake event or a timeout occurs.
			int event = HndShkTimer.wait();
			if (event == event_timeout::TIMEOUT)
			{
				if (LogEnabled) { cerr << STR_MODULE_NM << ": Handshake timeout\n"; }
				if (ParHsFailAction == TI_Prober::RETRY && retries < ParHsMaxRetries)
				{	continue;
				}
				else if (ParHsFailAction == TI_Prober::RETEST ||
				   (ParHsMaxRetryAction == TI_Prober::RETEST && retries >= ParHsMaxRetries))
				{
					LogError(ERR_WMC_BIN);
					ClrError(); // allow it to continue
					DoRestart = TRUE;
					return FALSE;
				}
				else // HALT
				{	LogError(ERR_WMC_BIN);
					return FALSE;
				}
			} // if timeout
			else if (event == event_timeout::ERROR)
			{	LogError(ERR_WMC_BIN, "event_timeout::ERROR");
				return FALSE;
			}
			// the part was succesfully binned
			OccupiedSites[site_num] = FALSE;
			break;	// done - don't retry
		} // end of retry loop
	} // for site_num
	return TRUE;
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
boolean TI_Prober::NewLot(ProgramControl *program)
{
	EVXAStatus		evxstat;

	if (LogEnabled) { cerr << STR_MODULE_NM << ": New Lot" << endl; }

	if (IsError())
	{	return FALSE;
	}
	if (!P849.IsValid())
	{	LogError(ERR_P849_INVALID, P849.GetErrorMsg());
	}

	P849_SIM_RECV("1");
	if (!P849.SendAndRecv(WMCMSG_REQ_TS))
	{	LogError(ERR_WMC_TRANSACT, P849.GetErrorMsg());
		return FALSE;
	}
	if (P849.GetRecvLen() == 0)	// check for NULL message
	{	if (LogEnabled) { cerr << STR_MODULE_NM << ": WMC not ready!\n"; }
		return FALSE;
	}

	P849_SIM_RECV("wprb561");
	if (!P849.SendAndRecv(WMCMSG_REQ_WMC_ID))
	{	LogError(ERR_WMC_TRANSACT, P849.GetErrorMsg());
		return FALSE;
	}
	zstr str;
	str << P849.GetRecvMsg() << ", SW Rev:";

	P849_SIM_RECV("4.002");
	if (!P849.SendAndRecv(WMCMSG_REQ_WMC_SW_REV))
	{	LogError(ERR_WMC_TRANSACT, P849.GetErrorMsg());
		return FALSE;
	}
	str << P849.GetRecvMsg();

    evxstat = program->setLotInformation(EVX_LotProberHandlerID, str.str());
	if (EVXA_LogError(program, evxstat, "setLotInformation:EVX_LotProberHandlerID")) { return FALSE; }

	if (LogEnabled) { cerr << STR_MODULE_NM << ": WMC ID: " << str.str() << endl; }

	time_t	bintime;
	time(&bintime);
    evxstat = program->setLotInformation(EVX_LotStartTime, ctime(&bintime));
	if (EVXA_LogError(program, evxstat, "setLotInformation:EVX_LotStartTime")) { return FALSE; }
	EndOfProduct = 0;
	Started = TRUE;
}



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
boolean TI_Prober::NewWafer(ProgramControl *program)
{
	EVXAStatus		evxstat;

	EndOfWafer = 0;

	// do wafer ID processing
	P849_SIM_RECV("B-1234567-12");
	// retry loop in case system is busy loading a wafer
	for (int retries = 0; ; retries++)
	{	if (!P849.SendAndRecv(WMCMSG_REQ_WAFER_ID))
		{	LogError(ERR_WMC_TRANSACT, P849.GetErrorMsg());
			return FALSE;
		}
		if (LogEnabled) { cerr << STR_MODULE_NM << ": Wafer ID   : \"" << P849.GetRecvMsg() << "\"\n"; }
		if (*P849.GetRecvMsg() != '\0') { break; } // if not a null message then OK
		if (retries > NewWaferMaxRetries)
		{	LogError(ERR_WMC_DATA_NOT_AVAIL, P849.GetSendMsg());
			return FALSE;
		}
		DBG_MSG("NewWafer: Null response..waiting..retrying");
		ms_sleep(NewWaferDelay);
	}
    evxstat = program->setStartOfWafer(P849.GetRecvMsg());
	if (EVXA_LogError(program, evxstat, "setStartOfWafer")) { return FALSE; }
    evxstat = program->setLotInformation(EVX_LotWaferID, P849.GetRecvMsg());
	if (EVXA_LogError(program, evxstat, "setLotInformation:EVX_LotWaferID")) { return FALSE; }
//!!!?check if only one of the above is needed

	// this is a subset of wafer ID
	P849_SIM_RECV("1234567-12");
	if (!P849.SendAndRecv(WMCMSG_REQ_LOT_INFO))
	{	LogError(ERR_WMC_TRANSACT, P849.GetErrorMsg());
		return FALSE;
	}
	if (LogEnabled) { cerr << STR_MODULE_NM << ": Lot info   : \"" << P849.GetRecvMsg() << "\"\n"; }

	// device and wafermap information
	// dh=<die hieght>:dw=<die width>:cx=<wafer center x>:cy=<wafer center y>:
	// flat=<flat orient(UDLR)>:px=<pos x dir(LR)>:py=<pos y dir (UD)>:dia=<wafer diameter>
	P849_SIM_RECV("dh=200mil:dw=220mil:cx=10:cy=10:flat=D:px=R:py=D:dia=15cm");
	if (!P849.SendAndRecv(WMCMSG_REQ_DEV_INFO))
	{	LogError(ERR_WMC_TRANSACT, P849.GetErrorMsg());
		return FALSE;
	}
	if (LogEnabled) { cerr << STR_MODULE_NM << ": Device info: \"" << P849.GetRecvMsg() << "\"\n"; }

	// !!!? parse do something with data
	cerr << "Do something with lot info!!!\n";
    evxstat = program->setLotInformation(EVX_LotLotDescription, P849.GetRecvMsg());
	if (EVXA_LogError(program, evxstat, "setLotInformation:EVX_LotLotDescription")) { return FALSE; }

	// Request wafer coords multisite info
	MultiSiteInfoOk = GetMultiSiteInfo(program);

	return MultiSiteInfoOk;
}



/*****************************************************************************
* *** NewTest ***
*
* DESCRIPTION:
*	Invoked as a response to prober Test Start signal.
*	Request XY coordinates from wafermap computer. Run the test.
*****************************************************************************/
boolean TI_Prober::NewTest(ProgramControl *program)
{
	EVXAStatus		evxstat;

	if (!MultiSiteInfoOk)
	{	MultiSiteInfoOk = GetMultiSiteInfo(program);
		if (!MultiSiteInfoOk)
		{	return FALSE;
		}
	}

#ifdef DEBUG_TEST_SIM
	char	d_buf[DEFAULT_BUF_SIZE]; // MAGIC!! numbers in debug code
	sprintf(d_buf, "0,0,%d,%d", SimX, SimY);
	P849_SIM_RECV(d_buf);
	SimCount++;
	if (++SimX > 10)	// advance x then y
	{	SimX = 1;
		if (++SimY > 10)
		{	SimY = 1; SimY = 1; SimCount = 0;
			cerr << "***** Debug Test Simulation - Max XY *****\n";
		}
	}
#endif
	// request base die xy coords
	if (!P849.SendAndRecv(WMCMSG_REQ_XY))
	{	LogError(ERR_WMC_TRANSACT, P849.GetErrorMsg());
		return FALSE;
	}
	if (LogEnabled) { cerr << STR_MODULE_NM << ": Wafer XY   : " << P849.GetRecvMsg() << endl; }
	// parse the returned message
	// format: "<b1>,<b2>,<x>,<y>"
	// where: b1=End of Wafer flag (0|1); b2=End of Product flag (0|1); x,y are coords
	// The flags are set after the last valid die so that if the flags are non-zero the coords
	// are invalid. End of Product means end of lot. "0,0,0,0" means not available.
	// Currently neither flag is used; End of Wafer signal comes via parallel from the prober.
	int XCoord, YCoord;
	int nParsed = sscanf(P849.GetRecvMsg(), "%d,%d,%d,%d", &EndOfWafer, &EndOfProduct, &XCoord, &YCoord);
	if (nParsed != 4)	// an acceptable magic number
	{	LogError(ERR_PARSING_MSG, P849.GetRecvMsg());
		return FALSE;
	}

	if (!EndOfWafer && !EndOfProduct && XCoord == 0 && YCoord == 0) // 0,0,0,0 if unavailable
	{	LogError(ERR_WMC_DATA_NOT_AVAIL, P849.GetSendMsg());
		return FALSE;
	}
	if (EndOfWafer) // not implemented on WMC (signal comes from prober)
	{	cerr << "Unimplemented operation: WMC sent End-Of-Wafer!\n";
		//NewWafer();
	}
	if (EndOfProduct)	// end of lot
	{	if (LogEnabled) { cerr << STR_MODULE_NM << ": End of Product" << endl; }
		return FALSE;
	}

	// Calculate die locations from reference+offset
	int x_coords[ev_MaxSite], y_coords[ev_MaxSite];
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

	//set site information and wafer coords
	evxstat = program->setWaferCoords(MaxOccupiedSiteNum, SelectedSites, x_coords, y_coords);
	if (EVXA_LogError(program, evxstat, "setWaferCoords")) { return FALSE; }

	if (DoRestart)
	{	evxstat = program->restart(EVXA::NO_WAIT);
		if (EVXA_LogError(program, evxstat, "restart")) { return FALSE; }
		DoRestart = FALSE;
	}
	else
	{	evxstat = program->start(EVXA::NO_WAIT);
		if (EVXA_LogError(program, evxstat, "start")) { return FALSE; }
	}
	return TRUE;
}



/*****************************************************************************
* *** GetMultiSiteInfo ***
*
* DESCRIPTION:
*	Get multisite coordinate information.
*	Sets:
*		OccupiedSitesCount
*		MaxOccupiedSiteNum
*		OccupiedSites
*		SelectedSites
*		XCoordOffsets
*		YCoordOffsets
*****************************************************************************/
boolean TI_Prober::GetMultiSiteInfo(ProgramControl *program)
{
	EVXAStatus		evxstat;

	if (LoadedSitesCount <= 0)
	{	// this can happen if eim_proc is killed and restarted
		LoadedSitesCount = program->getNumberOfLoadedSites();
		if (EVXA_LogError(program, "getNumberOfLoadedSites")) { return FALSE; }
		LoadedSites = program->getLoadedSites();
		if (EVXA_LogError(program, "getLoadedSites")) { return FALSE; }
		DBG_VAL(LoadedSitesCount);
		if (LoadedSitesCount <= 0)
		{	LogError(ERR_NO_SITES);
			return FALSE;
		}
	}
	ASSERT(LoadedSites != NULL);

#ifdef DEBUG_TEST_SIM
	char	d_buf[DEFAULT_BUF_SIZE]; // MAGIC!! numbers in debug code
	ASSERT(LoadedSitesCount <= 4);	// max for this simulation
	sprintf(d_buf, "sites=%d:loc=1,0,0:loc=2,0,1:loc=3,1,0:loc=4,4,1", LoadedSitesCount); 
	P849_SIM_RECV(d_buf);
#endif
	// Request wafer coords multisite info
	if (!P849.SendAndRecv(WMCMSG_REQ_MSITE_INFO))
	{	LogError(ERR_WMC_TRANSACT, P849.GetErrorMsg());
		return FALSE;
	}
	if (LogEnabled) { cerr << STR_MODULE_NM << ": MSite info: " << P849.GetRecvMsg() << endl; }

	// check for wafer not ready response
	// "Not Ready" behavior per Mukul Shirvaikar of TI.
	// set flag if not received and get at next opportunity
	if (*P849.GetRecvMsg() == '?')
	{
		cerr << Text[WRN_INTRO] << Text[WRN_WMC_NOT_READY] << endl;
		return FALSE;	// not ready
	}
	// parse the returned message
	// format: "sites=<#sites>:loc=<site>,<xoff><yoff>[:loc=...]"
	// where: xoff & yoff are the offsets from the base die
	// build the site offset array which is used to build the site array
	int 		nParsed, nchRead;
	nParsed = sscanf(P849.GetRecvMsg(), "sites=%d%n", &OccupiedSitesCount, &nchRead);
	if (nParsed != 1)
	{	LogError(ERR_PARSING_MSG, P849.GetRecvMsg());
		return FALSE;
	}
	if (OccupiedSitesCount < 0 || OccupiedSitesCount > LoadedSitesCount)
	{	LogError(ERR_TOO_MANY_SITES, Text[SYS_MAX_ACTUAL__dd], LoadedSitesCount, OccupiedSitesCount);
		return FALSE;
	}
	// Init the array (keep separate from next loop) This and the MaxOccupiedSiteNum being set by
	// the largest site number allows the site numbers to be larger than the number of sites.
	// For example 3 sites 1,2, and 4.
	//   LoadedSites    - What the test program can do
	//   OccupiedSites  - What the prober thinks it is about to test
	//   SelectedSites  - What the tester will test and bin (Loaded AND Occupied)
	for (ev_SiteNumber i = 0; i < ev_MaxSite; i++)
	{	OccupiedSites[i] = FALSE;
	}
	MaxOccupiedSiteNum = 0;
	for (int n = 0, Posn = 0; n < OccupiedSitesCount; n++)
	{
		int 	SiteNum, XOffset, YOffset;
		Posn += nchRead;
		nParsed = sscanf(P849.GetRecvMsg()+Posn, ":loc=%d,%d,%d%n", &SiteNum, &XOffset, &YOffset, &nchRead);
		if (nParsed != 3)
		{	LogError(ERR_PARSING_MSG, P849.GetRecvMsg());
			return FALSE;
		}
		if (!ValidSite(SiteNum))
		{	LogError(ERR_PARSING_MSG, Text[SYS_INVALID_SITE__d], SiteNum);
			return FALSE;
		}
		OccupiedSites[SiteNum] = TRUE;
		XCoordOffsets[SiteNum] = XOffset;
		YCoordOffsets[SiteNum] = YOffset;
		// Select site if it is loaded in enVision program and test site is occupied
		if (LoadedSites[SiteNum])
		{	SelectedSites[SiteNum] = TRUE;
		}
		MaxOccupiedSiteNum = SiteNum > MaxOccupiedSiteNum ? SiteNum : MaxOccupiedSiteNum;
	}
	ASSERT(MaxOccupiedSiteNum > 0);

	evxstat = program->setSelectedSites(MaxOccupiedSiteNum, SelectedSites);
	if (EVXA_LogError(program, evxstat, "setSelectedSites")) { return FALSE; }
	return TRUE;
}



/*****************************************************************************
* *** EVXA_LogError ***
*
*  DESCRIPTION:
*	Checks EVXA return values & logs error if the EVXA status is not OK.
*	Returns TRUE if an error occured.
*****************************************************************************/
boolean TI_Prober::EVXA_LogError(ProgramControl *program, EVXAStatus status, const char* context)
{
	if (status != EVXA::OK)
	{	LogError(ERR_EVXA_FAIL, "%s: %d", context, status);
		program->clearStatus();
		return TRUE;
	}
	return FALSE;
}

boolean TI_Prober::EVXA_LogError(ProgramControl *program, const char* context)
{
	return EVXA_LogError(program, program->getStatus(), context);
}



/*****************************************************************************
* *** LogError ***
*
*  DESCRIPTION:
*	Logs error message; sets error flag.
*****************************************************************************/
void TI_Prober::LogError(TI_Prober::MsgCode code, const char * fmt, ...)
{
	FinalErrorCode = code;
	if (Error) { return; }	// avoid confusing multiple error msgs
	InitialErrorCode = code;
	Error = TRUE;
	TotalErrorCount++;

	int nPrinted = sprintf(ErrMsgBuf, "*** %s: %s%s\n\t", STR_MODULE_NM, Text[ERR_INTRO], Text[code]);
	if (fmt)
	{
		va_list argp;
		va_start(argp, fmt);
		nPrinted += vsprintf(&ErrMsgBuf[nPrinted], fmt, argp);
		va_end(argp);
	}
	ASSERT(nPrinted < ERROR_BUF_SIZE);
	cerr << ErrMsgBuf << endl;
}



//////////////////////////////////////////////////////////////////////////////
//		EIM Event Functions
//////////////////////////////////////////////////////////////////////////////



/*****************************************************************************
* *** TI_Prober::ExtIntfInit ***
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
void TI_Prober::ExtIntfInit( ProgramControl *program, const int head )
{
	LOGENTRY("ExtIntfInit");
	// head is negative in Init if it is the default EIM (which it should not be)
	if (head < 0)
	{	return;
	}

	DoInit(program, head);
} // TI_Prober::ExtIntfInit



/*****************************************************************************
* *** TI_Prober::ExtIntfInput ***
*
* DESCRIPTION:
*	ExtIntfInput() is invoked when the interrupt daemon informs a signal
*	about the incoming input. Foreman delivers this input signal to  
*	test programs according to following algorithm: 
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
void TI_Prober::ExtIntfInput( ProgramControl *program, int head, int hwid, int event )
{
	LOGENTRY("ExtIntfInput");
	if (IsError())
	{	// skip processing if in error state
		if (LogEnabled) { cerr << STR_MODULE_NM << ": Input while in error state!\n"; }
		gpib_port->srq_reinterrupt(); // Cause new interrupt if more than one SRQ was active
		gpib_port->srq_enable(TRUE);  // turn interrupts on.
		return;  
	}

	EVXAStatus	evxstat;
	char		sp_status;
	char		listen_data[MAX_LISTEN_LEN+1];
	int 		data_len;
   
	// SRQ Bit definitions:
	//		0 - Start 1. Reset by BIN command.
	//		1 - Start 2. Reset by BIN command.
	//		2 - Start 3. Reset by BIN command.
	//		3 - Start 4. Reset by BIN command.
	//		4 - MAV
	//		5 - ESR summary - Set when any (ESR & ESE) bit set. Reset by *ESR? or *CLS
	//		6 - RSV
	//		7 - unused
	GPIB_SIM_POLL(static_cast<char>(event));
	if (gpib_port->serial_poll(sp_status))
	{ // handler needs service
		if (sp_status & START1) // test-start from prober
		{
			// ensure that start 2-3 (handshake low/high) are not active
			if (sp_status & START2 & START3)
			{	LogError(ERR_GPIB_BAD_SRQ, Text[SYS_HEX__X], static_cast<unsigned>(sp_status));
			}
			else
			{	NewTest(program);
			}
		}
		// check for handshake signal - allows for case of both flags set
		else if (ParHsTimeout != 0)
		{
			if (sp_status & START2)	// handshake low from WMC
			{	ParHsEdge++;		// set flag to indicate edge found
			}
			if (sp_status & START3)	// handshake high from WMC
			{
				if (--ParHsEdge == 0)	// test/reset flag
				{	DBG_MSG("Got handshake - posting\n");
					HndShkTimer.post();
				}
				else
				{	LogError(ERR_WMC_MISSING_HS_EDGE);
					ParHsEdge = 0;
				}
			}
		}
		// end-of-wafer from prober
		if (sp_status & START4)
		{
			if (LogEnabled) { cerr << STR_MODULE_NM << ":End of wafer" << endl; }
			EndOfWafer = 1;
    		evxstat = program->setEndOfWafer();
			EVXA_LogError(program, evxstat, "setEndOfWafer");
		}
		// ICS reports an error
		if (sp_status & ESR)
		{
			gpib_port->talk("*ESR?");	// query for the error type
			GPIB_SIM_RECV("FF");
			gpib_port->listen(listen_data, data_len, MAX_LISTEN_LEN);
			LogError(ERR_ICS_ERROR, "ESR=%s", EV_NS(listen_data));
		}
	} // handler needs service

	gpib_port->srq_reinterrupt(); // Cause new interrupt if more than one SRQ was active
	gpib_port->srq_enable(TRUE);  // turn interrupts on.

	if (EndOfWafer && !IsError())
	{	NewWafer(program);
	}	
} // TI_Prober::ExtIntfInput



/*****************************************************************************
* *** TI_Prober::ExtIntfExit ***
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
void TI_Prober::ExtIntfExit( ProgramControl *program, boolean last )
{
	LOGENTRY("ExtIntfExit");
	if (gpib_port)
	{	delete gpib_port;
		gpib_port = 0;
    }
} // TI_Prober::ExtIntfExit



/*****************************************************************************
* *** TI_Prober::StartTest ***
*
* DESCRIPTION:
*	StartTest() is invoked when a regular Ev_exec starts to execute a 
*	flow object. Tcid and progno identify which tcid and which program
*	number is executing, s_id indicates which process issued the execute
*	command, c_id is the command number of the originated process.
*
* APPLICATION DESCRIPTION:
*	Starts the lot manually if the prober/WMC was not ready at load time.
*****************************************************************************/
void TI_Prober::StartTest( ProgramControl *program, const char *text_msg )
{
	LOGENTRY("StartTest");
	ResetInProgress = FALSE;
	// Skip if user does reset or if in error state
	if (ResetInProgress || IsError()) { return; }

	if (!Started) // Start lot if the prober/WMC was not ready at load time
	{	if (NewLot(program))
		{	NewWafer(program);
		}
	}
	else
	{
		if (EndOfProduct)	// try to start a new lot
		{	NewLot(program);
		}
	}
#ifdef DEBUG_TEST_SIM
	// press start to initiate testing sequence, after that SimCount is > 0
	if (SimCount == 0)
	{
		cerr << "***** Debug Test Simulation - Start *****\n";
		SimX = 1;
		SimY = 1;
		ExtIntfInput(program, 1, 0, RSV | START1);	// send start 1 (start test)
	}
#endif
} // TI_Prober::StartTest



/*****************************************************************************
* *** TI_Prober::EndOfTest ***
*
* DESCRIPTION:
*	EndOfTest() is invoked when the test is completed.
*****************************************************************************/
void TI_Prober::EndOfTest( ProgramControl *program, const int array_size, const int site[], const int serial[], const int hwbin[], const int swbin[], const int pass[])
{
	LOGENTRY("EndOfTest");
	// Skip if user does reset or if in error state
	if (ResetInProgress || IsError()) { return; }

	gpib_port->srq_enable(FALSE); // interrupts off

	if (LogEnabled)
	{	cerr << STR_MODULE_NM << ": EndOfTest:\n";
		for (ev_SiteNumber i = 1; i < array_size; i++)
		{	cerr << "\tSite: " << i  << "\t";
			if (site[i])
			{	cerr << (pass[i] ? "PASS" : "FAIL") << "\tSerial: " << serial[i]
				     << "\tHWBin: " << hwbin[i] << "\tSWBin: " << swbin[i] << endl;
			}
			else
			{	cerr << "UNSELECTED\n";
			}	
		}
	}
	// Send Test Complete & bin data to wafermap computer via parallel
	ParallelBin(program, array_size, site, hwbin);

	gpib_port->srq_enable(TRUE); // interrupts on

#ifdef DEBUG_TEST_SIM
	sleep(3);
	ExtIntfInput(program, 1, 0, RSV | START2);	// send start 2 (handshake low)
	ExtIntfInput(program, 1, 0, RSV | START3);	// send start 3 (handshake high)
	if (SimCount > 0)
	{
		if (SimCount > _MAX_SIM_COUNT)
		{	SimCount = 0;
			cerr << "***** Debug Test Simulation - EOW *****\n";
			ExtIntfInput(program, 1, 0, RSV | START4);	// send start 4 (end-of-wafer)
		}
		else
		{	sleep(1);
			ExtIntfInput(program, 1, 0, RSV | START1);	// send start 1 (test-start)
		}
	}
#endif
} // TI_Prober::EndOfTest



/*****************************************************************************
* *** TI_Prober::Resetting ***
*
* DESCRIPTION:
*	Invoked when ev_central sends a reset command to Ev_exec. 
*****************************************************************************/
void TI_Prober::Resetting( ProgramControl *program, const char *text_msg )
{
	LOGENTRY("Resetting");
	ResetInProgress = TRUE;
	ClrError();
	P849.ClrError();
	Error = FALSE;

#ifdef DEBUG_TEST_SIM
	SimCount = 0;	// debug device count (0 means starting point)
#endif
} // TI_Prober::Resetting



/*****************************************************************************
* *** TI_Prober::EndOfReset ***
*
* DESCRIPTION:
*	Invoked when ev_central detects the Ev_exec() has finished resetting.
*****************************************************************************/
void TI_Prober::EndOfReset( ProgramControl *program, const char *text_msg )
{
	LOGENTRY("EndOfReset");
	// note that InitOnReset cannot be changed to TRUE once it is FALSE
	if (InitOnReset) { DoInit(program); }
} // TI_Prober::EndOfReset



/*****************************************************************************
* *** TI_Prober::ChangeState ***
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
void TI_Prober::ChangeState( ProgramControl *program, EVX_PROGRAM_STATE state, const char *text_msg )
{
} // TI_Prober::ChangeState



/*****************************************************************************
* *** TI_Prober::LoadTestProg ***
*
* DESCRIPTION:
*	LoadTestProg() is invoked when ev_central is loading a test program.
*	Since the test program is loading, its program number is unknown.
*****************************************************************************/
void TI_Prober::LoadTestProg( ProgramControl *program, const char *text_msg )
{
} // TI_Prober::LoadTestProg



/*****************************************************************************
* *** TI_Prober::EndLoadTestProg ***
*
* DESCRIPTION:
*	EndLoadTestProg() is invoked when ev_central completes the loading 
*	operation. The new program number is passed and test program object
*	name is passed. If the new program has external interface methods, then
*	these methods will be initialized and receives the following routine call.
*	Otherwise, the default external interface method will receive this call.
*****************************************************************************/
void TI_Prober::EndLoadTestProg( ProgramControl *program, const char *text_msg )
{
	LOGENTRY("EndLoadTestProg");
	Started = FALSE;
	DoRestart = FALSE;

	if (VERIFYF(program == NULL)) { LogError(ERR_EVXA_FAIL); return; }
	LoadedSitesCount = program->getNumberOfLoadedSites();
	if (EVXA_LogError(program, "getNumberOfLoadedSites")) { return; }
	LoadedSites = program->getLoadedSites();
	if (EVXA_LogError(program, "getLoadedSites")) { return; }
	DBG_VAL(LoadedSitesCount);

	if (LoadedSitesCount > 0)
	{
		ASSERT(LoadedSites != NULL);
		if (NewLot(program))
		{	NewWafer(program);
		}
	}
	else
	{	LogError(ERR_NO_SITES);
	}
} // TI_Prober::EndLoadTestProg



/*****************************************************************************
* *** TI_Prober::SaveTestProg ***
*
* DESCRIPTION:
*	SaveTestProg() is invoked when ev_central is saving a test program.
*	s_id is the command originator, c_id is the command number.
*	progno is the program number that is saving. Proname is the path name
*	of the saving file.
*****************************************************************************/
void TI_Prober::SaveTestProg( ProgramControl *program, const char *text_msg )
{
} // TI_Prober::SaveTestProg



/*****************************************************************************
* *** TI_Prober::EndSaveTestProg ***
*
* DESCRIPTION:
*	EndSaveTestProg() is invoked when ev_central completes the saving
*	operation. s_id is the command originator, c_id is the command
*	number.
*****************************************************************************/
void TI_Prober::EndSaveTestProg( ProgramControl *program, const char *text_msg )
{
} // TI_Prober::EndSaveTestProg



/*****************************************************************************
* *** TI_Prober::DeletingTestProg ***
*
* DESCRIPTION:
*	DeletingTestProg() is invoked when a test program is about to be 
*	deleted,  progno is the test program number being deleted .
*****************************************************************************/
void TI_Prober::DeletingTestProg( ProgramControl *program, const char *text_msg )
{
} // TI_Prober::DeletingTestProg



/*****************************************************************************
* *** TI_Prober::EndDeleteTestProg ***
*
* DESCRIPTION:
*	EndDeleteTestProg() is invoked when a test program is deleted. 
*	ev_central will automately switch to another test program. Curprog 
*	indicates the existing test program, not the one was deleted.
*	Only default external interface method receives this call.
*****************************************************************************/
void TI_Prober::EndDeleteTestProg( ProgramControl *program, const char *text_msg )
{
} // TI_Prober::EndDeleteTestProg



/*****************************************************************************
* *** TI_Prober::ExtIntfSendCommand ***
*
* DESCRIPTION:
*	Called when a client wants to send a command to a device.
*	This is the way commands other than the ones in the EIM can be called.
*	For example: setting/querying temperature.
*****************************************************************************/
void TI_Prober::ExtIntfSendCommand( ProgramControl *program, const ExtIntfPort port_type, const int address, const char *commandData, const int responseNeeded, const int fid )
{
	LOGENTRY("ExtIntfSendCommand");
	ASSERT(program != NULL);
	ASSERT(commandData != NULL);

	gpib_port->srq_enable(0);

	if (port_type == EXTINTF_GPIB && gpib_port != NULL && address == gpib_port->address() && !IsError() /* && *commandData != '\0' */)
	{
		gpib_port->talk(commandData);
		if (responseNeeded)
		{
			zstr ResponseData;
			int msg_len = 0;
			GPIB_SIM_RECV("DEBUG SAMPLE");
			gpib_port->listen(ResponseData.ptr(), msg_len);
			if (msg_len != 0)
			{	StoreGpibResponse(ResponseData.ptr(), fid); // StoreGpibResponse should have been defined to accept const char*
			}
			else
			{	LogError(ERR_ICS_NO_DATA);
			}
		}
	}
	else if (port_type == EXTINTF_SERIAL && address == P849.GetNumber())
	{
		if (*commandData == '\0')	// if a null message do test-link
		{	ASSERT(responseNeeded);
			StoreGpibResponse(P849.TestLink() ? "OK" : "BAD", fid);
		}
		else
		{
			if (P849.SendAndRecv(commandData))
			{	if (responseNeeded)
				{	StoreGpibResponse(P849.GetRecvMsg(), fid);
				}
			}
			else
			{	LogError(ERR_WMC_TRANSACT, P849.GetErrorMsg());
			}
		}
	}

	gpib_port->srq_enable(1);
}



/*****************************************************************************
* *** TI_Prober::ExtIntfGetData ***
*
* DESCRIPTION:
*	Called when a client wants to get data from a device.
*****************************************************************************/
void TI_Prober::ExtIntfGetData( ProgramControl *program, const ExtIntfPort port_type, const int address, char *commandData, const int fid )
{
	LOGENTRY("ExtIntfGetData");
	ASSERT(program != NULL);

	gpib_port->srq_enable(0);

	if (port_type == EXTINTF_GPIB && gpib_port != NULL && gpib_port->address() == address && !IsError())
	{	ASSERT(commandData != NULL); 
		GetStoredGpibResponse(commandData, fid);
	}
	gpib_port->srq_enable(1);
}



/*****************************************************************************
* *** TI_Prober::ErrorReport ***
*
* DESCRIPTION:
*	ErrorReport() is called when an error has occurred in Ev_exec.
*	This allows the EIM's to respond to error messages.
*****************************************************************************/
void TI_Prober::ErrorReport( ProgramControl *program, boolean response, char *error_msg, int num_of_buttons, char *button_labels, WORD destination )
{
} // TI_Prober::ErrorReport



/*****************************************************************************
* *** TI_Prober::EvxioMessage ***
*
* DESCRIPTION:
*	EvxioMessage() is called when data that is written to a stream that
*	EIM_Proc is interested in.  The message and what stream is sent.
*****************************************************************************/
void TI_Prober::EvxioMessage( ProgramControl *program, boolean responseNeeded, boolean responseAquired, char *evxio_msg, DSP_HDR *rpl, SOCK_IPC *sipc )
{
} // TI_Prober::EvxioMessage



/*****************************************************************************
* *** TI_Prober::CompileDate ***
*****************************************************************************/
const char* TI_Prober::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TI_Prober::CompileDate
