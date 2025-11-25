/*****************************************************************************************

  Module : DeltaFlex_Serial.cxx
  Purpose: ExternalInterface file DeltaFlex_Serial

  Tabs set to 4

  History:
	Modified from DeltaFlex_GPIB

	1.00 - MSH
		Original
	1.10 - 1999.11.18 - MSH
		Added version message to init. Added EIM timers for polling and timeouts.
		Added xterm error message pop-up.
 *****************************************************************************************/
#pragma disable_warn

#include <stdio.h>
#include <iostream.h>
#include <string.h>

#ifndef NO_EXT_INTF_TIMERS
#define EXT_INTF_TIMERS
#endif

#include "tm_globals.hxx"
#include "P849_Serial.hxx"
#include "event_timeout.hxx"
#include "cfg_profile.hxx"
//#define USE_ERROR_LOG_FILE
#include "debug_goodies.hxx"
#include "DeltaFlex_Serial.hxx"
#include "DeltaFlex_Serial.mid"
#include "zstr.hxx"


#ifdef DEBUG_TEST_SIM
#define P849_SIM_RECV(s)	P849.SetRecvMsg((s))
#define P849_SIM_ACK()		P849.SetRecvAck()
#define P849_SIM_NAK()		P849.SetRecvNak()
#define _MAX_SIM_COUNT		10
#else
#define P849_SIM_RECV(s)
#define P849_SIM_ACK()
#define P849_SIM_NAK()
#endif


const char	STR_MODULE_NM[]	= "DeltaFlex_Serial";
const char	STR_REV_NUM[] 	= "1.10";
const char	STR_REV_DATE[] 	= "1999.11.23";
const char	STR_EVXA_FAIL[]	= "ProgramControl function failed";
const int	MAX_HANDLER_BIN = 99;

//ERRLOGINSTANCE("DeltaFlex_Serial.log");


// Configuration file name & env var that will override the default name
const char	STR_DFLT_CFG_FILE_NAME[]	   = "handler.cfg";
const char	STR_DFLT_MSG_FILE_NAME[]       = "/tmp/ev_eim.msg";
const char	STR_CFG_FILE_ENVVAR_NAME_OLD[] = "TI_ASP_HANDLER_CFG_FILE"; // STOP USING THIS ONE
const char	STR_CFG_FILE_ENVVAR_NAME[]	   = "HANDLER_CFG_FILE";
const char	STR_OPVAR_NM_OPTIONS[]		   = "Handler_Options";

// General defaults
#ifdef EXT_INTF_TIMERS
const long	DFLT_HNDLR_RDY_TIMEOUT		= 0;		// ms
#else
const long	DFLT_HNDLR_RDY_TIMEOUT		= 300000;	// ms
#endif
const long	DFLT_POLLING_DELAY			= 200;		// ms
const int	DFLT_DUMP_BIN				= 0;
const int	DFLT_EXCEED_BIN				= 99;

// Serial - Default values
const char	STR_DFLT_COMMS_BUS[]		= "PH";
const char	STR_DFLT_COMMS_CFG[]		= "9600,8,N,1";
const long	DFLT_SER_HNDSHK_TIMEOUT		= 1000;		// ms
const long	DFLT_SER_MSG_CHAR_TIMEOUT	= 1000;		// ms
const long	DFLT_SER_MSG_TOTAL_TIMEOUT	= 5000;		// ms
const int	DFLT_SER_RETRY_DELAY 		= 10;		// ms
const int	DFLT_SER_MAX_RETRIES		= 10;
const int	DFLT_SER_MAX_RECOVERIES 	= 3;

// misc
#ifdef DEBUG
	const boolean	DFLT_ENABLELOGIO	= TRUE;
#else
	const boolean	DFLT_ENABLELOGIO	= FALSE;
#endif
const int	LOOPBACK_CYCLE_TIME 		= 3000;	// ms
const int	LOOPBACK_SLEEP_TIME 		= 20;	// ms
const size_t	DFLT_BUF_SIZE 			= 256;

const char	STR_BIG_ERROR[] =
		"\t---------------------------------\n"
		"\t*****  ****   ****    ***   **** \n"
		"\t*      *   *  *   *  *   *  *   *\n"
		"\t*      *   *  *   *  *   *  *   *\n"
		"\t***    ****   ****   *   *  **** \n"
		"\t*      *  *   *  *   *   *  *  * \n"
		"\t*      *   *  *   *  *   *  *   *\n"
		"\t*****  *   *  *   *   ***   *   *\n"
		"\t---------------------------------\n\n";



//////////////////////////////////////////////////////////////////////////////
//		EIM Support Functions
//////////////////////////////////////////////////////////////////////////////



// This is used because getOpVar bug causes seg vio if called after reset.
// Returns 0 if opvar is not found.
OpVarStruct* DeltaFlex_Serial::LookupOpVar(ProgramControl *program, const char* name)
{
	int num_opvars = program->getNumOpVars();
	if (EVXA_ChkError(program, "getNumOpVars")) { return 0; }
	if (num_opvars > 0)
	{	OpVarStruct *pov = program->getOpVarList();
		if (EVXA_ChkError(program, "getOpVarList")) { return 0; }
		for (int i = 0; i < num_opvars; i++, pov++)
		{	if (strcmp(pov->name, name) == 0)
			{	return pov;
			}
		}
	}
	return 0;
}


// Returns default_val if opvar is not found.
const char* DeltaFlex_Serial::GetOpVarStr(ProgramControl *program, const char* name, const char* default_val)
{
	OpVarStruct *pov = LookupOpVar(program, name);
	return (pov) ? pov->value_expression : default_val;
}



/*****************************************************************************
* *** init_local_member_data ***
*
*  DESCRIPTION:
*****************************************************************************/
void DeltaFlex_Serial::init_local_member_data()
{
	LOGENTRY("init_local_member_data");
	full_sites = new int[ev_MaxSite + 1];
	selected_sites = new int[ev_MaxSite + 1];

	for (int i=0; i <= ev_MaxSite; i++)
	{	full_sites[i] = 0;
		selected_sites[i] = 0;
	}

	HandlerReadyTimeout = 0;
	user_reset  	 = FALSE;
	num_loaded_sites = 0;
	AutoStart        = FALSE;
	Polling          = FALSE;
	Error            = FALSE;
	PopErrorWindow   = FALSE;
	LinkEstablished  = FALSE;
	LogEnabled       = FALSE;
	ProgramInitiatedStart = FALSE;
}



/*****************************************************************************
* *** free_local_member_data ***
*
*  DESCRIPTION:
*****************************************************************************/
void DeltaFlex_Serial::free_local_member_data( void )
{
	LOGENTRY("free_local_member_data");

	if (full_sites)
	{	delete[] full_sites;
		full_sites = 0;
	}
	if (selected_sites)
	{	delete[] selected_sites;
		selected_sites = 0;
	}
}



/*****************************************************************************
* *** EVXA_ChkError ***
*
*  DESCRIPTION:
*	Checks EVXA return values & logs error if the EVXA status is not OK.
*	Returns TRUE if an error occured.
*****************************************************************************/
boolean DeltaFlex_Serial::EVXA_ChkError(ProgramControl *program, EVXAStatus status, const char* context)
{
	if (status != EVXA::OK)
	{	LogError("%s - %s: code=&d\n", STR_EVXA_FAIL, context, status);
		program->clearStatus();
		return TRUE;
	}
	return FALSE;
}

boolean DeltaFlex_Serial::EVXA_ChkError(ProgramControl *program, const char* context)
{
	return EVXA_ChkError(program, program->getStatus(), context);
}



/*****************************************************************************
* *** LogError ***
*
*  DESCRIPTION:
*	Logs error message; sets error flag.
*****************************************************************************/
void DeltaFlex_Serial::LogError(const char * fmt, ...)
{
	if (Error) { return; }	// avoid confusing multiple error msgs
	Error = TRUE;

	char MsgBuf[ERROR_BUF_SIZE];
	int nPrinted = sprintf(MsgBuf, "%s*** %s: ERROR\n", STR_BIG_ERROR, STR_MODULE_NM);
	if (fmt)
	{
		va_list argp;
		va_start(argp, fmt);
		nPrinted += vsprintf(&MsgBuf[nPrinted], fmt, argp);
		va_end(argp);
	}
	ASSERT(nPrinted < ERROR_BUF_SIZE);
	CERR << MsgBuf << endl;
	if (PopErrorWindow) { PopMessageWindow(MsgBuf); }
}



/*****************************************************************************
* *** LogMsg ***
*
*  DESCRIPTION:
*	Logs informational message to EIM output.
*****************************************************************************/
void DeltaFlex_Serial::LogMsg(const char * fmt, ...)
{
	if (!fmt || !LogEnabled) { return; }
	char MsgBuf[ERROR_BUF_SIZE];
	va_list argp;
	va_start(argp, fmt);
	int nPrinted = vsprintf(MsgBuf, fmt, argp);
	va_end(argp);
	ASSERT(nPrinted < ERROR_BUF_SIZE);
	CERR << STR_MODULE_NM << ": " << MsgBuf << endl;
}



/*****************************************************************************
* *** PopMessageWindow ***
*
*  DESCRIPTION:
*	Pops the messageTool and prints out message in it.
*****************************************************************************/
void DeltaFlex_Serial::PopMessageWindow(const char* msg, const char* file)
{
	if (!file) { file = STR_DFLT_MSG_FILE_NAME; }
	ofstream out(file);
	out << msg;
	out.close();
	zstr	cmd;
	cmd << "messageTool -title MESSAGE -file " << file;
	system(cmd);
}



/*****************************************************************************
* *** DumpParts ***
*
*  DESCRIPTION:
*****************************************************************************/
void DeltaFlex_Serial::DumpParts()
{
	LOGENTRY("DumpParts");
	
	// see if any parts are ready at the test site
	P849_SIM_RECV("1");
	if (!P849.SendAndRecv("CZ sqb"))
	{	LogError(P849.GetErrorMsg());
	 	return;
	}
	int ready_bits = atoi(P849.GetRecvMsg());		 // convert to integer

	// Dump all sites that have parts to bin 00
	char bin_message[DFLT_BUF_SIZE];
	for (int dump_site = 1; !AutoStart && dump_site <= max_handler_site; dump_site++)
	{	// dump any site that has a part
		if ((ready_bits & (1 << (dump_site - 1))) != 0)
		{	// this site had a part, dump it
			int len = sprintf(bin_message, "%c BIN %02d", ('A' + (dump_site - 1)), DumpBin); // dump to DumpBin
			ASSERT(len < DFLT_BUF_SIZE);
			if (!P849.Send(bin_message))
			{	LogError(P849.GetErrorMsg());
			 	return;
			}
		} // this site had a part, dump it
	} // dump any site that has a part
}



/*****************************************************************************
* *** PollSites ***
*
*  DESCRIPTION:
*	Calls QuerySites(). If no sites are ready the polling timer is started so
*	that QuerySites() is called at intervals until the handler responds
*	with message that parts are ready or a timeout occurs. If parts are ready
*	then QuerySites() will start the test program.
*	Returns true if there was no error.
*****************************************************************************/
boolean DeltaFlex_Serial::PollSites(ProgramControl *program)
{
	LOGENTRY("PollSites");
	if (QuerySites(program)) { return TRUE; }

#ifdef EXT_INTF_TIMERS
	if (Polling) { return TRUE; }

	if (!LinkEstablished)
	{	LogMsg("Testing for connection to handler");
	}

	DBG_MSG("Starting polling");
	// start PERIODIC poll timer
	ldiv_t rslt = ldiv(PollingDelay, MSEC_TO_SEC_DENOM);
	if (!CreateTimer(TIMERID_POLL, Head, rslt.quot, rslt.rem * MSEC_TO_NSEC_MULT, TRUE))
	{	LogError("CreateTimer error.\n");
		return FALSE;
	}
	// start ONE-SHOT handler ready timer
	if (HandlerReadyTimeout)
	{	rslt = ldiv(HandlerReadyTimeout, MSEC_TO_SEC_DENOM);
		if (!CreateTimer(TIMERID_READY, Head, rslt.quot, rslt.rem * MSEC_TO_NSEC_MULT))
		{	LogError("CreateTimer error.\n");
			StopTimer(TIMERID_POLL);
			return FALSE;
		}
	}
	Polling = TRUE;
	//LogMsg("Polling...");
	return TRUE;
#else
	// polling loop w/ timeout
	simple_timer  ReadyTimeout(HandlerReadyTimeout);
	while (!(user_reset = program->checkReset()))
	{
		DBG_VAL(ReadyTimeout.elapsed());
		if (HandlerReadyTimeout && ReadyTimeout.done())
		{	LogMsg("Handler ready timeout: Polling terminated");
			break;
		}
		if (QuerySites(program))
		{	return TRUE;
		}
		if (Error) { break; }
		ms_sleep(PollingDelay);
	}
	LogMsg("Polling terminated");
	return FALSE;
#endif
}



/*****************************************************************************
* *** QuerySites ***
*
*  DESCRIPTION:
*	Polls the handler. Runs the test program and returns true if site(s) are
*	ready & there was no error.
*****************************************************************************/
boolean DeltaFlex_Serial::QuerySites(ProgramControl *program)
{
	LOGENTRY("QuerySites");
	EVXAStatus		evxstat;

	// wait for the handler to be connected etc.
	if (!LinkEstablished)
	{
		P849_SIM_ACK();
		if (!P849.CheckLink()) { return FALSE; }
		LinkEstablished = TRUE;
		LogMsg("Connection established");
	}

#ifdef DEBUG_TEST_SIM
	static simpollcount;
	const char* simmsg = "";
	if (++simpollcount > 5)
	{	simmsg = "1,2";
		simpollcount = 0;
	}
	P849_SIM_RECV(simmsg);
#endif
	if (!P849.SendAndRecv("CE"))
	{	LogError(P849.GetErrorMsg());
		LinkEstablished = FALSE;
	 	return FALSE;
	}
	// check for no sites ready
	if (P849.GetRecvLen() == 0)
	{	return FALSE;
	}

	// Determine which sites are full (have parts loaded)
	// parse a comma separated list of sites
	int site;
	for (site = 0; site <= max_handler_site; site++)
	{	full_sites[site] = 0;
	}
	char * pszSite = strtok(P849.GetRecvMsg(), ",");
	while (pszSite)
	{	site = atoi(pszSite);
		if (!VERIFY(site >= 0)) { LogError("Negative site number!\n"); return FALSE; }
		if (site <= max_handler_site)
		{	full_sites[site] = 1;
			DBG_MSG3("Site ", site, " is full"); 
		}
		pszSite = strtok(0, ",");
	}

	// Determine which sites to be selected based on loaded sites and full sites
	for (site=1; site <= num_loaded_sites; site++)
	{	// go through the loaded sites
		if (site <= max_handler_site) // Make sure the handler can support this site
	    {	selected_sites[site] = (full_sites[site] && loaded_sites[site]) ? 1 : 0;
		}
		else
		{	selected_sites[site] = 0;
		}
	}

#ifdef EXT_INTF_TIMERS
	if (Polling)
	{
		if (!StopTimer(TIMERID_POLL))
		{	LogMsg("WARNING: StopTimer failure - timerID=%d", TIMERID_POLL);
		}
		if (HandlerReadyTimeout && !StopTimer(TIMERID_READY))
		{	LogMsg("WARNING: StopTimer failure - timerID=%d", TIMERID_READY);
		}
		Polling = FALSE;
	}
#endif

	evxstat = program->setSelectedSites(max_handler_site+1, selected_sites);
	if (EVXA_ChkError(program, evxstat, "setSelectedSites")) { return FALSE; }

	DBG_MSG("********* Starting Test *********");
	evxstat = program->start(EVXA::NO_WAIT);
	if (EVXA_ChkError(program, evxstat, "start")) { return FALSE; }
	ProgramInitiatedStart = TRUE;
	
	return TRUE;
}



//////////////////////////////////////////////////////////////////////////////
//		EIM Event Functions
//////////////////////////////////////////////////////////////////////////////



#ifdef EXT_INTF_TIMERS
/*****************************************************************************
* *** ExtIntfTimerExpire ***
*
* DESCRIPTION:
*	Invoked when one of the timers expires.
*****************************************************************************/
void DeltaFlex_Serial::ExtIntfTimerExpire(ProgramControl *program, const int timerId)
{
	LOGENTRY("TimerExpire");
	if (timerId == TIMERID_POLL)
	{	// check for connection & poll for full sites
		QuerySites(program);
	}
	else if (timerId == TIMERID_READY && Polling)
	{
		if (!StopTimer(TIMERID_READY))	// required
		{	LogMsg("WARNING: StopTimer failure - timerID=%d", TIMERID_READY);
		}
		if (!StopTimer(TIMERID_POLL))
		{	LogMsg("WARNING: StopTimer failure - timerID=%d", TIMERID_POLL);
		}
		Polling = FALSE;
		LogMsg("Handler ready timeout: Polling terminated");
	}
}
#endif



/*****************************************************************************
* *** ExtIntfInit ***
*
*  DESCRIPTION:
*****************************************************************************/
void DeltaFlex_Serial::ExtIntfInit(ProgramControl *program, const int head) 
{
	LOGENTRY("ExtIntfInit");

	LogMsg("%s: %s", STR_REV_NUM, STR_REV_DATE);

#ifdef DEBUG_TEST_SIM
	CERR << "<<<************************ NOTICE ************************>>>\n"
	        "\tRunning " << __FILE__ << " in debug test simulation mode.\n"
	        "<<<********************************************************>>>\n";
#endif
	Head = head;

	// get the option string & set flags according to whether specific chars are in str
	boolean DoLoopBackTest = FALSE;
	const char *ovstr = GetOpVarStr(program, STR_OPVAR_NM_OPTIONS, 0);
	if (ovstr)
	{	// re-initialize on each reset
//		InitOnReset = strchr(ovstr, 'R') ? TRUE : FALSE;
		// operational logging for the EIM
		LogEnabled = strchr(ovstr, 'L') ? TRUE : FALSE;
		// I/O logging for serial P849 protocol
		P849.EnableLogIO(strchr(ovstr, 'S') ? TRUE : FALSE);
		// serial loop back test
		DoLoopBackTest = strchr(ovstr, 'U') ? TRUE : FALSE;

		LogMsg("Read OpVar: %s=\"%s\"", STR_OPVAR_NM_OPTIONS, ovstr);
	}

	// load the configuration file
	const char *fname = getenv(STR_CFG_FILE_ENVVAR_NAME);
	fname = (fname ? fname : getenv(STR_CFG_FILE_ENVVAR_NAME_OLD));
	fname = (fname ? fname : STR_DFLT_CFG_FILE_NAME);
	CfgProfile 	cfg(fname);
	CERR << STR_MODULE_NM << ": Configuration file: \"" << fname << "\""
	     << (cfg.IsOpen() ? "\n" : " NOT FOUND. Using defaults.\n");
	if (!cfg.IsOpen())
	{	CERR << "\tSpecify configuration file with envronment variable.\n"
			 << "\t\tusage: % setenv " << STR_CFG_FILE_ENVVAR_NAME << " <path/file>\n";
	}

	// general settings
	cfg.SetSection("General");
	// operational logging for the EIM (opvar overrides)
	LogEnabled = ovstr ? LogEnabled : cfg.GetBool("Enable_Messages", TRUE);
	AutoStart			= cfg.GetBool("Auto_Start", TRUE);
	HandlerReadyTimeout = cfg.Get("Handler_Ready_Timeout", DFLT_HNDLR_RDY_TIMEOUT);
	PollingDelay		= cfg.Get("Polling_Delay",	DFLT_POLLING_DELAY);
	MaxBin 				= cfg.Get("Max_Bin",		MAX_HANDLER_BIN);
	DumpBin 			= cfg.Get("Dump_Bin",		DFLT_DUMP_BIN);
	ExceedBin 			= cfg.Get("Exceed_Bin", 	DFLT_EXCEED_BIN);
	PopErrorWindow 		= cfg.Get("Pop_Error_Window", 	FALSE);
	// sanity check/correction on bin settings
	MaxBin  = MaxBin < MAX_HANDLER_BIN ? MaxBin : MAX_HANDLER_BIN;
	DumpBin = DumpBin < MaxBin ? DumpBin : ExceedBin;

	// serial
	cfg.SetSection("P849_Serial");
	
	// configure the serial comms
	char strbuf[DFLT_BUF_SIZE];	// beffer because the next Get() will wipe out the previous
	cfg.GetStr(strbuf, sizeof(strbuf), "Comms_Bus", STR_DFLT_COMMS_BUS);
	if (!P849.ConfigComm(cfg.Get("Comms_Config", STR_DFLT_COMMS_CFG), strbuf, head))
	{	LogError("Error configuring P849 - %s\n", P849.GetErrorMsg());
		return;
	}

	// Note: negative timeouts will result in 0ms timeouts.
	P849.SetHandshakeTimeout(   cfg.Get("Handshake_Timeout",	 DFLT_SER_HNDSHK_TIMEOUT));
	P849.SetMessageCharTimeout( cfg.Get("Message_Char_Timeout",  DFLT_SER_MSG_CHAR_TIMEOUT));
	P849.SetMessageTotalTimeout(cfg.Get("Message_Total_Timeout", DFLT_SER_MSG_TOTAL_TIMEOUT));
	P849.SetRetryDelay(         cfg.Get("Retry_Delay",  		 DFLT_SER_RETRY_DELAY));
	P849.SetMaxRetries(         cfg.Get("Max_Retries",  		 DFLT_SER_MAX_RETRIES));
	P849.SetMaxRecoveries(      cfg.Get("Max_Recoveries",		 DFLT_SER_MAX_RECOVERIES));
	P849.DoRetryOnHandshakeFail(cfg.GetBool("Retry_On_Handshake_Fail", TRUE));
	// opvar overrides config file setting
	if (!ovstr)
	{	P849.EnableLogIO(cfg.GetBool("Enable_IO_Messages", DFLT_ENABLELOGIO));
	}

	// double check to make sure its OK
	if (!P849.IsValid())
	{	LogError("P849 invalid\n");
		return;
	}

	for (simple_timer LoopbackTimer(LOOPBACK_CYCLE_TIME); DoLoopBackTest && !program->checkReset();)
	{
		if (LoopbackTimer.done())
		{	boolean ok = P849.LoopBackTest("ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 ");
			CERR << STR_MODULE_NM << ": Loopback " << (ok ? "passed" : "FAILED") << endl;
			LoopbackTimer.restart();
		}
		ms_sleep(LOOPBACK_SLEEP_TIME);
		DoLoopBackTest = strchr(GetOpVarStr(program, STR_OPVAR_NM_OPTIONS, 0), 'U') ? TRUE : FALSE;
	}

	num_loaded_sites = program->getNumberOfLoadedSites();
	if (EVXA_ChkError(program, "getNumberOfLoadedSites")) { return; }
	loaded_sites = program->getLoadedSites();
	if (EVXA_ChkError(program, "getLoadedSites")) { return; }

	if (AutoStart && !Polling)
	{	// wait for handler to get parts ready then run the test
		PollSites(program);
	}
} // DeltaFlex_Serial::ExtIntfInit



/*****************************************************************************
* *** ExtIntfInput ***
*
*  DESCRIPTION:
*****************************************************************************/
void DeltaFlex_Serial::ExtIntfInput(ProgramControl *program, int head, int hwid, int event)
{
	LOGENTRY("ExtIntfInput");
	if (Error) { return; }
} // DeltaFlex_Serial::ExtIntfInput



/*****************************************************************************
* *** ExtIntfExit ***
*
*  DESCRIPTION:
*****************************************************************************/
void DeltaFlex_Serial::ExtIntfExit(ProgramControl *program, boolean last) 
{
	LOGENTRY("ExtIntfExit");
} // DeltaFlex_Serial::ExtIntfExit



/*****************************************************************************
* *** StartTest ***
*
*  DESCRIPTION:
*****************************************************************************/
void DeltaFlex_Serial::StartTest(ProgramControl *program, const char *text_msg)
{
	LOGENTRY("StartTest");
	if (Error) { return; }

	user_reset = FALSE;

	// After the inital start this entry point is invoked by EndOfTest (via
	// PollSites via QuerySites via program->start())
	if (!ProgramInitiatedStart)
	{	// user caused Start manually
		if (!QuerySites(program))
		{	LogMsg("No parts ready to test");
		}
	}
	ProgramInitiatedStart = FALSE;
} // DeltaFlex_Serial::StartTest



/*****************************************************************************
* *** EndOfTest ***
*
*  DESCRIPTION:
*	Called at the end of the test flow. Also called after a reset.
*	Does the binning.
*****************************************************************************/
void DeltaFlex_Serial::EndOfTest(ProgramControl *program, const int array_size,
			     const int site[], const int serial[], const int hwbin[],
			     const int swbin[], const int pass[]) 
{
    LOGENTRY("EndOfTest");
    if (Error || user_reset) { return; } // Don't bin if user does reset or if error

    //---- Bin the selected sites:
    char 	bin_message[DFLT_BUF_SIZE];
	int 	len, bin;

	DBG_VAL(array_size);
    for (int site_num=1; site_num <= max_handler_site; site_num++)
	{	// try to bin each selected site
		DBG_MSG4("full_sites[", site_num, "]=", full_sites[site_num]);
		if (full_sites[site_num])
		{	// this site had a part, bin it - dump if untested
			if (site_num > array_size || !site[site_num]) // NOTE short circuit eval prevents bounds error
			{	bin = DumpBin;
			}
	    	else
			{	bin = (hwbin[site_num] <= MaxBin) ? hwbin[site_num] : ExceedBin;
			}
	    	len = sprintf(bin_message, "AE %c BIN %02d", ('A' + (site_num - 1)), bin);
			ASSERT(len < DFLT_BUF_SIZE);
			P849_SIM_ACK();
	    	if (!P849.Send(bin_message))
			{	LogError(P849.GetErrorMsg());
	    		return;
			}
			full_sites[site_num] = 0; // mark site as no longer full
		}
    }
	PollSites(program);
} // DeltaFlex_Serial::EndOfTest



/*****************************************************************************
* *** Resetting ***
*
*  DESCRIPTION:
*****************************************************************************/
void DeltaFlex_Serial::Resetting(ProgramControl *program, const char *text_msg)
{
	LOGENTRY("Resetting");

	user_reset = TRUE;
#	ifndef NO_EXT_INTF_TIMERS
	if (Polling)
	{	LogMsg("Polling terminated by reset");
		StopTimer(TIMERID_POLL);
		if (HandlerReadyTimeout) { StopTimer(TIMERID_READY); }
		Polling = FALSE;
	}
#	endif
	ProgramInitiatedStart = FALSE;
	Error = FALSE;
	P849.ClrError();
} // DeltaFlex_Serial::Resetting



/*****************************************************************************
* *** EndOfReset ***
*
*  DESCRIPTION:
*****************************************************************************/
void DeltaFlex_Serial::EndOfReset(ProgramControl *program, const char *text_msg) 
{
}



/*****************************************************************************
* *** LoadTestProg ***
*
*  DESCRIPTION:
*****************************************************************************/
void DeltaFlex_Serial::LoadTestProg(ProgramControl *program, const char *text_msg) 
{
}



/*****************************************************************************
* *** EndLoadTestProg ***
*
*  DESCRIPTION:
*****************************************************************************/
void DeltaFlex_Serial::EndLoadTestProg(ProgramControl *program, const char *text_msg)
{
	LOGENTRY("EndLoadTestProg");
	ASSERT(max_handler_site <= ev_MaxSite);
	
#	ifdef NO_EXT_INTF_TIMERS
	// wait for a handler
	if (!P849.WaitLinkAck(HandlerReadyTimeout))
	{	LogError("Handler not responding!");
	 	return;
	}
#	endif
	//DumpParts();

	if (AutoStart && !Polling)
	{	// wait for handler to get parts ready then run the test
		PollSites(program);
	}
} // DeltaFlex_Serial::EndLoadTestProg



/*****************************************************************************
* *** CompileDate ***
*
*  DESCRIPTION:
*****************************************************************************/
const char* DeltaFlex_Serial::CompileDate ()
{
	return __DATE__ " " __TIME__;
} // DeltaFlex_Serial::CompileDate


