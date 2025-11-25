/*****************************************************************************************

  Module : DeltaFlex_Serial.cxx
  Purpose: ExternalInterface file DeltaFlex_Serial
  History:
	Modified from DeltaFlex_GPIB

 *****************************************************************************************/
#include <stdio.h>
#include <iostream.h>
#include <string.h>
//#include <pthread.h>


#include "tm_globals.hxx"
#include "P849_Serial.hxx"
#include "event_timeout.hxx"
#include "cfg_profile.hxx"
#include "debug_goodies.hxx"
#include "DeltaFlex_Serial.hxx"
#include "DeltaFlex_Serial.mid"


#ifdef DEBUG_TEST_SIM
#define P849_SIM_RECV(s)	P849.SetRecvMsg((s))
#define _MAX_SIM_COUNT		10
#else
#define P849_SIM_RECV(s)
#endif


const char	STR_MODULE_NM[]	= "DeltaFlex_Serial";
const char	STR_EVXA_FAIL[]	= "ProgramControl function failed";
const int	MAX_HANDLER_BIN = 99;

ERRLOGINSTANCE("DeltaFlex_Serial.log");


// Configuration file name & env var that will override the default name
const char	STR_DFLT_CFG_FILE_NAME[]	= "ti_asp_handler.cfg";
const char	STR_CFG_FILE_ENVVAR_NAME[]	= "TI_ASP_HANDLER_CFG_FILE";

// General defaults
const long	DFLT_HNDLR_RDY_TIMEOUT		= 60000;	// ms
const long	DFLT_POLLING_DELAY			= 100;		// ms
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
#ifdef DEBUG
	const boolean	DFLT_ENABLELOGIO	= TRUE;
#else
	const boolean	DFLT_ENABLELOGIO	= FALSE;
#endif

const size_t	DFLT_BUF_SIZE 			= 256;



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
}



/*****************************************************************************
* *** free_local_member_data ***
*
*  DESCRIPTION:
*****************************************************************************/
void DeltaFlex_Serial::free_local_member_data( void )
{
	LOGENTRY("free_local_member_data");
	if( full_sites )	 delete[] full_sites;
	if( selected_sites ) delete[] selected_sites;

	user_reset  	 = FALSE;
	full_sites  	 = NULL;
	selected_sites   = NULL;
	num_loaded_sites = 0;
	AutoStart = FALSE;
	Running = FALSE;
	StopPoll = FALSE;
	Error = FALSE;
//	pthread_kill(tid, SIGKILL);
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
	{	CERR << STR_MODULE_NM << ": " << STR_EVXA_FAIL
		     << " - " << context << ": " << status << endl;
		program->clearStatus();
		Error = TRUE;
		return TRUE;
	}
	return FALSE;
}

boolean DeltaFlex_Serial::EVXA_ChkError(ProgramControl *program, const char* context)
{
	return EVXA_ChkError(program, program->getStatus(), context);
}



#ifdef NEVER
/*****************************************************************************
* *** Ticker ***
*
*  DESCRIPTION:
*	Calls PollSites at intervals.
*****************************************************************************/
void* DeltaFlex_Serial::Ticker(void *arg)
{
	DBG_MSG("Ticker thread lives");

	ProgramControl*	program = static_cast<ProgramControl*>(arg);
	// polling loop w/ timeout
	DBG_VAL(HandlerReadyTimeout);
	simple_timer  ReadyTimeout(HandlerReadyTimeout);
	while (!StopPoll)
	{
		DBG_VAL(ReadyTimeout.elapsed());
		if (ReadyTimeout.done())
		{	CERR << STR_MODULE_NM << ": Timeout waiting for handler ready\n";
			Error = TRUE;
		}
		if (!Error && !user_reset)
		{	if (PollSites(program))
			{	ReadyTimeout.restart();
			}
		}
		else
		{	ReadyTimeout.restart(); // restart if error so its ready to go on recovery
		}
		
		ms_sleep(PollingDelay);
	}
	CERR << STR_MODULE_NM << ": Ticker thread terminated\n";
	return arg;
}
#endif



/*****************************************************************************
* *** Ticker ***
*
*  DESCRIPTION:
*	Calls PollSites at intervals.
*****************************************************************************/
void DeltaFlex_Serial::Ticker(ProgramControl* program)
{
	// polling loop w/ timeout
	DBG_VAL(HandlerReadyTimeout);
	simple_timer  ReadyTimeout(HandlerReadyTimeout);
	while (!StopPoll)
	{
		DBG_VAL(ReadyTimeout.elapsed());
		if (ReadyTimeout.done())
		{	CERR << STR_MODULE_NM << ": Timeout waiting for handler ready\n";
			Error = TRUE;
			return;
		}
		if (Error || user_reset)
		{	return;
		}
		if (PollSites(program))
		{	return;
		}
		ms_sleep(PollingDelay);
	}
	CERR << STR_MODULE_NM << ": Polling terminated\n";
}



/*****************************************************************************
* *** PollSites ***
*
*  DESCRIPTION:
*	Polls the handler until it responds with that parts are ready or a
*	timeout occurs. Returns true if site(s) are ready & there was no error.
*****************************************************************************/
boolean DeltaFlex_Serial::PollSites(ProgramControl *program)
{
	EVXAStatus		evxstat;
	DBG_MSG("Polling...");

	P849_SIM_RECV("1,2");
	if (!P849.SendAndRecv("CE"))
	{	CERR << STR_MODULE_NM << ": " << P849.GetErrorMsg() << endl;
		Error = TRUE;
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
		if (!VERIFY(site >= 0)) { Error = TRUE; return FALSE; }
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

	evxstat = program->setSelectedSites(max_handler_site+1, selected_sites);
	if (EVXA_ChkError(program, evxstat, "setSelectedSites")) { return FALSE; }

	DBG_MSG("********* Starting Test *********");
	evxstat = program->start(EVXA::NO_WAIT);
	if (EVXA_ChkError(program, evxstat, "start")) { return FALSE; }

	return TRUE;
}



/*****************************************************************************
* *** ExtIntfInit ***
*
*  DESCRIPTION:
*****************************************************************************/
void DeltaFlex_Serial::ExtIntfInit(ProgramControl *program, const int head) 
{
	LOGENTRY("ExtIntfInit");
#ifdef DEBUG_TEST_SIM
	CERR << "<<<************************ NOTICE ************************>>>\n"
	        "\tRunning " << __FILE__ << " in debug test simulation mode.\n"
	        "<<<********************************************************>>>\n";
#endif

	// load the configuration file
	const char *fname = getenv(STR_CFG_FILE_ENVVAR_NAME);
	fname = (fname ? fname : STR_DFLT_CFG_FILE_NAME);
	CfgProfile 	cfg(fname);
	CERR << STR_MODULE_NM << ": Configuration file: \"" << fname << "\""
	     << (cfg.IsOpen() ? "\n" : " NOT FOUND. Using defaults.\n");

	// general settings
	cfg.SetSection("General");
	AutoStart			= cfg.GetBool("Auto_Start", FALSE);
	HandlerReadyTimeout = cfg.Get("Handler_Ready_Timeout", DFLT_HNDLR_RDY_TIMEOUT);
	PollingDelay		= cfg.Get("Polling_Delay",	DFLT_POLLING_DELAY);
	MaxBin 				= cfg.Get("Max_Bin",		MAX_HANDLER_BIN);
	DumpBin 			= cfg.Get("Dump_Bin",		DFLT_DUMP_BIN);
	ExceedBin 			= cfg.Get("Exceed_Bin", 	DFLT_EXCEED_BIN);
	// sanity check/correction on bin settings
	MaxBin  = MaxBin < MAX_HANDLER_BIN ? MaxBin : MAX_HANDLER_BIN;
	DumpBin = DumpBin < MaxBin ? DumpBin : ExceedBin;

	// serial
	cfg.SetSection("P849_Serial");
	
	// configure the serial comms
	char strbuf[DFLT_BUF_SIZE];	// beffer because the next Get() will wipe out the previous
	cfg.GetStr(strbuf, sizeof(strbuf), "Comms_Bus", STR_DFLT_COMMS_BUS);
	if (!P849.ConfigComm(cfg.Get("Comms_Config", STR_DFLT_COMMS_CFG), strbuf, head))
	{	CERR << STR_MODULE_NM << ": Error configuring P849 - " << P849.GetErrorMsg() << endl;
		Error = TRUE;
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
	P849.EnableLogIO(           cfg.GetBool("Enable_Log_IO",     DFLT_ENABLELOGIO));
	DBG_VAL(P849.IsEnableLogIO());

	// double check to make sure its OK
	if (!P849.IsValid())
	{	CERR << STR_MODULE_NM << ": P849 invalid\n";
		Error = TRUE;
		return;
	}

	num_loaded_sites = program->getNumberOfLoadedSites();
	if (EVXA_ChkError(program, "getNumberOfLoadedSites")) { return; }
	loaded_sites = program->getLoadedSites();
	if (EVXA_ChkError(program, "getLoadedSites")) { return; }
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

	if (full_sites != NULL)
	{	delete []full_sites;
		full_sites = NULL;
	}

	if (selected_sites != NULL)
	{	delete []selected_sites;
		selected_sites = NULL;
	}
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
	StopPoll = FALSE;

	// After the inital start this entry point is invoked by EndOfTest
	// which runs the polling routine prior which in turn does a start.
	if (!Running)
	{
#ifdef NEVER
		if (pthread_create(&tid, NULL, Ticker, program) == 0)
		{	Running = TRUE;
		}
		else
		{	CERR << STR_MODULE_NM << ": Unable to create polling thread\n";
			Error = TRUE;
		}
#endif
		Running = PollSites(program);
		if (!Running)
		{	CERR << STR_MODULE_NM << ": No parts ready to test\n";
		}
	}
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
	    	if (!P849.Send(bin_message))
			{	CERR << STR_MODULE_NM << ": " << P849.GetErrorMsg() << endl;
				Error = TRUE;
	    		return;
			}
			full_sites[site_num] = 0; // mark site as no longer full
		}
    }
	Ticker(program);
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
	StopPoll = TRUE;
	Running = FALSE;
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
	
	// wait for a handler
	if (!P849.WaitLinkAck(HandlerReadyTimeout))
	{	CERR << STR_MODULE_NM << ": " << "Handler not responding!" << endl;
		Error = TRUE;
	 	return;
	}

	// see if any parts are ready at the test site
	if (!P849.SendAndRecv("CZ sqb"))
	{	CERR << STR_MODULE_NM << ": " << P849.GetErrorMsg() << endl;
		Error = TRUE;
	 	return;
	}
	int ready_bits = atoi(P849.GetRecvMsg());		 // convert to integer

	// Dump all sites that have parts to bin 00
	char bin_message[DFLT_BUF_SIZE];
	for (int dump_site = 1; !AutoStart && dump_site <= max_handler_site; dump_site++)
	{	// dump any site that has a part
		if ((ready_bits & (1 << (dump_site - 1))) != 0)
		{	// this site had a part, dump it
			int len = sprintf (bin_message, "%c BIN %02d", ('A' + (dump_site - 1)), DumpBin); // dump to bin 00
			ASSERT(len < DFLT_BUF_SIZE);
			if (!P849.Send(bin_message))
			{	CERR << STR_MODULE_NM << ": " << P849.GetErrorMsg() << endl;
				Error = TRUE;
			 	return;
			}
		} // this site had a part, dump it
	} // dump any site that has a part

	if (AutoStart && !Running)
	{	// wait for handler to get parts ready then run the test
#ifdef NEVER
		if (pthread_create(&tid, NULL, Ticker, program) == 0)
		{	Running = TRUE;
		}
		else
		{	CERR << STR_MODULE_NM << ": Unable to create polling thread\n";
			Error = TRUE;
		}
#endif
		Ticker(program);
		if (!Error) { Running = TRUE; }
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


