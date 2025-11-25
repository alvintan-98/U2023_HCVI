/** \file
 **************************************************************************************************
 *
 * ABSTRACT:		
 *
 * FILE NAME:		$Workfile: log.h $
 *
 * FILE VERSION:	$Revision: 1.2 $  $Date: 2004/09/24 14:13:30 $
 *
 * PROJECT:			P030620 - LTX SECS GEM Integration
 *
 * REFERENCES:		
 *
 * NOTES:			None.
 *
 * MODIFICATION RECORD:
 *
 * $History: log.h $
 * 
 **************************************************************************************************
 */

// Library includes
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <sys/stat.h>
#include <sys/select.h>
#include <sys/types.h>
#include <errno.h>
#include <signal.h>
#include <unistd.h>
#include <string.h>
#include <iostream>
#include <strstream>
#include "mtplib/mtbf_log.hxx"
#include "util/ltx_trans_path.h"

// GW includes
#include "sdr.h"
#include "gwgem.h"

// Program includes
#include "trace.h"
#include "ExtIpc.h"

#define MAX_PATH_LEN 128

// module private data
static CExtIpc *		pIpc;

// gw externs
extern char *	GetVersionString();
extern char     GemUserFunctions[];

extern "C"
{
static void sigHandler ( int iSigNr )
{
    trace(TRACEFLW, "...");

    char *szTester = getenv("LTX_TESTER");
    if (szTester)
    { 
	if( iSigNr != SIGTERM)
	{	
	    STS			sts; 
	    std::string	strMsg("");
	    char		cBuf[15] = {""};
	    char		cMsg[1024]        = {""};
	    char            cPath[1024]       = ""; 
        
	    strcpy(cBuf, (char *)evx_signal_name(iSigNr));
        
	    strMsg += cBuf;

	    getcwd(cPath, sizeof(cPath)) ;
        
	    trace(TRACEERR, "caught %s. Generating report and exiting", strMsg.c_str() );
        
	    log_event( 
		const_cast<TEXT *>(szTester), 
		const_cast<TEXT *>("crash"), 
		const_cast<TEXT *>(strMsg.c_str()), 
		const_cast<TEXT *>("gemExt"), 
		cPath, 
		&sts);
        
	    if ( !sts.ok() )
	    {
		trace(TRACEERR, "%s",sts.msg());
	    }
        
	    sts.clear();
        
	    sprintf( cMsg, "gemExt received %s signal", strMsg.c_str() );
        
	    log_event_detail( 
		const_cast<TEXT *>(szTester), 
		const_cast<TEXT *>("gemExt"), 
		const_cast<TEXT *>("crash"), 
		NULL, 
		cMsg, 
		&sts); 
        
	    if ( !sts.ok() )
	    {
		trace(TRACEERR, "%s",sts.msg());
	    }
	}
	else
	{
	    trace(TRACEEVT, "Caught SIGTERM");
	}
    }
    else
    {
	std::string	strMsg("");
	char		cBuf[15] = {""};
	    
	strcpy(cBuf, (char *)evx_signal_name(iSigNr));        	
	strMsg += cBuf;
	trace(TRACEERR, "caught %s. Exiting", strMsg.c_str() );
    }
    if (pIpc)
	delete pIpc;

    exit(iSigNr);
}
} // extern "C"

extern "C"
{
	/**
	 * Abstract:	gwgem required
	 *
	 * Return:		must return 0
	 *
	 * Notes:		
	 */
	int ExtensionInit()
	{
		trace(TRACEFLW, "...");

		pIpc = new CExtIpc(CIpc::ipcClient);

		if(pIpc->getState() != CIpc::ipcConnected)
		{
			trace(TRACEERR, "ipc connection failure");
		}

		return 0;    
	}

	/**
	 * Abstract:	gwgem required
	 *
	 * Return:		must return 0
	 *
	 * Notes:		
	 */
	int ExtensionTerm()
	{
		trace(TRACEFLW, "...");
		
		delete pIpc;
		
		return 0;
	}

	/**
	 * Abstract:	note equipment constant change
	 *
	 * Return:		must return 0
	 *
	 * Notes:		
	 */
	int ECChange ( GemDID pvid[], int ctvid )
	{
		trace(TRACEFLW, "...");

		for (int ii = 0; ii < ctvid; ii++)
		{
			pIpc->noteECChange(pvid[ii]);
		}

		return( 0 );
	}

	/**
	 * Abstract:	enforce PPID name conv
	 *
	 * Return:		0 = ppid ok, G_ERPPN not ok
	 *
	 * Notes:		0x21 to 0x7E. size < GemSZPPID
	 */
	int EditPPID ( unsigned char ppid[] )
	{
		int ii, beginning, ending, status, ch;

		trace(TRACEFLW, "...");

		status = G_ERPPN;
		ppid[GemSZPPID - 1] = 0;
		for (ii = 0; ii < GemSZPPID - 1; ii++) 
		{
			if (ppid[ii] != ' ') break;
		}
		beginning = ending = ii;
		if (ppid[ii]) 
		{
			for (;;) 
			{
				ch = ppid[++ii];
				if (ch == 0) break;
				if (ii >= GemSZPPID - 1) break;
				if (ch != ' ') ending = ii;
			}
			ii = 0;
			for (;;) 
			{
				if (beginning > ending) 
				{
					ppid[ii] = 0;
					status = 0;
					trace(TRACEFLW, "ppid ok, %s", ppid);
					break;
				}
				ch = ppid[beginning++];
			if ((ch <= ' ') || (ch >= 0x7F)) break;
			if (ch >= 'a' && ch <= 'z') 
			{
				//ppid[ii] = (unsigned char)(ch & 0x5F);
			} 
			else {
				ppid[ii] = (unsigned char)ch;
			}
				ii++;
			}
		}
		trace(TRACEFLW, "return, %d", status);
		return( status );
	}
	/**
	 * Abstract:	not used. always verify as ok
	 *
	 * Return:		0 = fpp ok
	 *
	 * Notes:		
	 */
	int FPPVerify
	(
		unsigned char ppid[],     // Process Program ID
		unsigned char* szFilename  // Name of PPBody file to analyse
	)
	{
		trace(TRACEFLW, "...");
		trace(TRACEFLW, "Selected ok: %s, %s", ppid, szFilename);
		return 0;
	}

	/**
	 * Abstract:	always verify as ok
	 *
	 * Return:		0 = ufpp ok
	 *
	 * Notes:		
	 */
	int UFPPVerify
	(
		unsigned char ppid[],     // Process Program ID
		unsigned char* szFilename  // Name of PPBody file to analyse
	)
	{
		trace(TRACEFLW, "...");
		trace(TRACEFLW, "Selected ok: %s, %s", ppid, szFilename);
		return 0;
	}

	/**
	 * Abstract:	map pp name to file system name
	 *
	 * Return:		0 = ok
	 *
	 * Notes:		uses the default scheme - by returning the value "GemPPDefProc"
	 */
	int PPMapName( char *ppid )
	{
		trace(TRACEFLW, "ppid = %s", ppid ? ppid : "");
		return( GemPPDefProc );
	}

	/**
	 * Abstract:	Delete process programs from equipment
	 *
	 * Return:
	 *
	 * Notes:		uses the default scheme - by returning the value "GemPPDefProc"
	 */
	int PPDelete( char **ppid, SDRLENGTH /* count */ )
	{
		trace(TRACEFLW, "ppid = %s", (ppid && *ppid) ? *ppid : "");
		return( GemPPDefProc );
	}

	/**
	 * Abstract:	Track changes in control state - useful to ProcessS2F41
	 *
	 * Return:
	 *
	 * Notes:		
	 */
	int NoteControlState
	(
		int iOldState,
		int iNewState
	)
	{
		trace(TRACEFLW, "...");

		pIpc->noteControlState(iOldState, iNewState);

		return 0;
	}

	/*
	 * Abstract:	Note spool state message
	 *
	 * Return:
	 *
	 * Notes:		pass message to sgi
	 */
	int NoteSpoolState 
	(
		int iOldState,
		int iNewState
	)
	{
		trace(TRACEFLW, "...");

		pIpc->noteSpoolState(iOldState, iNewState);

		return 0;
	}

	/*
	 * Abstract:	Note link state
	 *
	 * Return:
	 *
	 * Notes:		pass message to sgi
	 */
	int NoteLinkState 
	(
		int iOldState,
		int iNewState
	)
	{
		trace(TRACEFLW, "...");

		pIpc->noteLinkState(iOldState, iNewState);

		return 0;
	}
}

/*
 * Abstract:	ext - extension task handler
 *
 * Return:
 *
 * Notes:		extends gwgem with equipment specific behaviour
 */
int main( int argc, char * argv[] )
{
	FILE *			fp                      = NULL;
	char *			szLogFile               = NULL; 
	int 			iConsLevel              = CTrace::TRACE_NOCHANGE;
	int 			iFileLevel              = CTrace::TRACE_NOCHANGE;
	char *			pcEnv;
	int			iStatus;
  
	signal(SIGTERM,	sigHandler);
        signal(SIGHUP,	sigHandler);
        signal(SIGINT,	sigHandler);
        signal(SIGBUS,	sigHandler);
        signal(SIGSEGV,	sigHandler);
        signal(SIGSYS,  sigHandler);
        signal(SIGPIPE,	sigHandler);

	pcEnv = getenv("GEMOPT");
	std::istrstream is(pcEnv);

	is >> iConsLevel >> iFileLevel;

	if(iConsLevel != CTrace::TRACE_NOCHANGE)
	{
		fp = stderr;
	}

        // Route log file to the tester's log dir
        char *szTester = getenv("LTX_TESTER");
        char logFile[MAX_PATH_LEN]; 
        if (szTester)
            sprintf(logFile, "%s/%s/log/gemExt.log", ltx_transform_path("/opt/ltx/ltx_os/testers"), szTester);
        else
            sprintf(logFile, "/tmp/gemExt.log");

        if (iFileLevel != CTrace::TRACE_NOCHANGE)
        {
            szLogFile = logFile;
        }
        
	CTrace::createTrace(fp, szLogFile, CTrace::logopnNew, true, "ext");

	GETTRC->setLevels(
		static_cast <CTrace::TraceLevel_E> (iConsLevel), 
		static_cast <CTrace::TraceLevel_E> (iFileLevel)
		);	

	trace(TRACEFLW, "...iConsLevel = %d, iFileLevel = %d",iConsLevel,iFileLevel);
        trace(TRACEFLW, "...log file = '%s'",szLogFile);

	if (argc < 2) 
	{
		trace(TRACEFTL, "Insufficient Arguments");
		exit(EXIT_FAILURE);
	} 
	else 
	{
		if (strcmp( argv[1], "-a" ) != 0) 
		{
			GemExtMain( GemUserFunctions, argv[1] );
			trace(TRACEFLW, "exit");
		} 
		else 
		{
			iStatus = GemExtStartSecs( GemUserFunctions, argv[2] );
			if (iStatus != 0) 
			{
				trace(TRACEFLW, "GemExtStartSecs failure");
			}
		}
	}
	trace(TRACEFLW, "~done~");

	return 0;
}
/*
 * T H E   E N D
 */
