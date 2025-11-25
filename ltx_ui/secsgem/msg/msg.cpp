/** \file
 **************************************************************************************************
 *
 * ABSTRACT:		
 *
 * FILE NAME:		$Workfile: log.h $
 *
 * FILE VERSION:	$Revision: 1.2 $  $Date: 2004/09/24 14:14:57 $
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
#include <signal.h>
#include <errno.h>
#include <unistd.h>
#include <string>
#include <iostream>
#include <strstream>

// GW includes
#include "sdr.h"
#include "gwgem.h"

// Program includes
#include "common.h"
#include "trace.h"
#include "ltxTSEM.h"
#include "MsgIpc.h"
#include "e5defs.h"
#include "mtplib/mtbf_log.hxx"
#include "util/ltx_trans_path.h"


// typedefs, defines
#define MAX_PATH_LEN 128

// module private data
static CMsgIpc *		m_pIpc;

#define MAX_PARAMS 2
typedef struct RCMDBadParam_tag
{
	int				iCount;
	char *			pcName[MAX_PARAMS];
	unsigned char	ucCPAck[MAX_PARAMS];
} RCMDBadParam_t;

// gw externs
extern char * GetVersionString();
extern char GemUserFunctions[];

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
	    char                cPath[1024]       = ""; 
        
	    strcpy(cBuf, (char *)evx_signal_name(iSigNr));
        
	    strMsg += cBuf;

	    getcwd(cPath, sizeof(cPath));
        
	    trace(TRACEERR, "caught %s. Generating report and exiting", strMsg.c_str() );
        
	    log_event( 
			reinterpret_cast<TEXT *>( const_cast<char *>(szTester)), 
			reinterpret_cast<TEXT *>( const_cast<char *>("crash")), 
			reinterpret_cast<TEXT *>( const_cast<char *>(strMsg.c_str())), 
			reinterpret_cast<TEXT *>( const_cast<char *>("gemMsg")), 
			reinterpret_cast<TEXT *>( cPath ), 
			&sts);
        
	    if ( !sts.ok() )
	    {
		trace(TRACEERR, "%s",sts.msg());
	    }
        
	    sts.clear();
        
	    sprintf( cMsg, "gemMsg received %s signal", strMsg.c_str() );
        
	    log_event_detail( 
			reinterpret_cast<TEXT *>( const_cast<char *>(szTester)), 
			reinterpret_cast<TEXT *>( const_cast<char *>("gemMsg")), 
			reinterpret_cast<TEXT *>( const_cast<char *>("crash")), 
			NULL, 
			reinterpret_cast<TEXT *>( cMsg ), 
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
    if (m_pIpc)
	delete m_pIpc;

    exit(iSigNr);
}
} // extern "C"

extern "C"
{
	/**
	 * Abstract:	Message handler initialisation procedure
	 *
	 * Return:		must be 0
	 *
	 * Notes:
	 */
	int MessageInit()
	{
		trace(TRACEFLW, "...");

		m_pIpc = new CMsgIpc(CIpc::ipcClient);

		if(m_pIpc->getState() != CIpc::ipcConnected)
		{
			trace(TRACEERR, "ipc connection failure");
		}

		return 0;    
	}

	/**
	 * Abstract:	Message handler termination procedure
	 *
	 * Return:		must be 0
	 *
	 * Notes:
	 */
	int MessageTerm()
	{
		trace(TRACEFLW, "...");
		
		delete m_pIpc;
		
		return 0;
	}

	/**
	 * Abstract:	Terminal message handler
	 *
	 * Return:
	 *
	 * Notes:		pass terminal message to sgi
	 */
	int TerminalDisplay
	(
		int             iMode,  // Display format code
		GemDID          /*aTid*/,   // Terminal ID
		unsigned char*  pText,  // Message text
		int             iSize   // Message size
	)
	{
 		static std::string		strText;

		switch( iMode )
		{
		case 0:	// new intermediate line
                        {
			trace(TRACEFLW, "multiline - new line");       	
			strText.append( "\n" );
			strText.append( reinterpret_cast<char *>(pText), iSize );
			break;
                        }

		case 1:	// start new multiline
                        {
			trace(TRACEFLW, "multiline - start");       	
			strText.erase();
			strText.append( reinterpret_cast<char *>(pText), iSize );
			break;
                        }

		case 2:	// end of multiline
                        {
			trace(TRACEFLW, "multiline - end");       	
			strText.append( "\n" );
			strText.append( reinterpret_cast<char *>(pText), iSize );
			m_pIpc->noteTermService(strText);
			break;
                        }

		case 3:	// single line
                        { }
		case 7:	// single line broadcast
                        {
			trace(TRACEFLW, "singleline");
                        strText.erase();      	
			strText.append( reinterpret_cast<char *>(pText), iSize );
			m_pIpc->noteTermService(strText);
			break;
                        }
		default:
			break;

         	}

		return 0;
	}

	/**
	 * Abstract:	decode remote command
	 *
	 * Return:		remote command enum
	 *
	 * Notes:
	 * Decode incoming command
	 *  <L [2]
	 *      <A 'RCMD'>
	 *       ...
	 */
	static
	CMsgIpc::RemoteCmd_e DecodeCommand(PSDRMSG pMsg)
	{
		SDRLENGTH       aLeng    = 0;
		char			cCommand[FDS_MAX_PATH];

		trace(TRACEFLW, "...");
		// Decode incoming remote command S2F41
		aLeng = SdrItemInitI(pMsg);
		aLeng = (aLeng < 0) ? aLeng : SdrItemInput(pMsg, S2_L, NULL, (SDRLENGTH)2);
		aLeng = (aLeng < 0) ? aLeng : SdrItemInput(pMsg, S2_STRING, cCommand, (SDRLENGTH) FDS_MAX_PATH);

		if(aLeng)
		{
			trace(TRACEEVT, "%s", cCommand);
			return CMsgIpc::lookupRemoteCmd(cCommand);
		}
		return CMsgIpc::NoCommand;
	}

	/**
	 * Abstract:	decode ppsel - 
	 *
	 * Return:		0 = fail,1 = ok
	 *
	 * Notes:
	 *  
	 *       <L [1]
	 *           <L [2]
	 *               <A "PPID">		CPNAME
	 *               <A "RECIPE">	CPVAL
	 *           >
	 *       >
	 */
	int DecodeNamedParam(PSDRMSG pMsg, char *pcParams[])
	{
		SDRLENGTH       aLeng           = 0;

		trace(TRACEFLW, "...");
		aLeng = SdrItemInput(pMsg, S2_L, NULL, 1);
		aLeng = (aLeng < 0) ? aLeng : SdrItemInput(pMsg, S2_L, NULL, 2);
		aLeng = (aLeng < 0) ? aLeng : SdrItemInput(pMsg, S2_STRING, pcParams[0], (SDRLENGTH) FDS_MAX_PATH);
		aLeng = (aLeng < 0) ? aLeng : SdrItemInput(pMsg, S2_STRING, pcParams[1], (SDRLENGTH) FDS_MAX_PATH);

		return aLeng < 0 ? 0 : 1;
	}

	/**
	 * Abstract:	check for valid ppsel
	 *
	 * Return:		0 = ok, 1 = fail
	 *
	 * Notes:
	 */
	int ValidatePPSEL(char *pcParams[], RCMDBadParam_t * pBad)
	{
		int iRet = 1;

                trace(TRACEFLW, "...");
		if(strcmp("PPID", pcParams[0]) == 0)
		{
			if(strlen(pcParams[1]) <= 80)
			{
				int iHandle;

				iHandle = GemPPCreate('R', pcParams[1]);
				if(iHandle < 0)
				{
					trace(TRACEWNG, "GemPPCreate fail");
				}
				else
				{
					int iStatus;

					iStatus = GemPPNew(iHandle);
					if(iStatus == 0)
					{
						iRet = 0;
					}
					else
					{
						trace(TRACEWNG, "PP %s does not exist", pcParams[1]);
					}
					GemPPCancel(iHandle);
				}
			}
			else
			{
				pBad->pcName[pBad->iCount] = pcParams[1];
				pBad->ucCPAck[pBad->iCount] = CPACK_ILLEGAL_FORMAT;
				pBad->iCount++;
			}
		}
		else
		{
			pBad->pcName[pBad->iCount] = pcParams[0];
			pBad->ucCPAck[pBad->iCount] = CPACK_NAME_NOT_EXIST;
			pBad->iCount++;
		}
		return iRet;
	}


	/**
	 * Abstract:	check that a remote command is valid and appropriate
	 *
	 * Return:		0 = invalid, 1 = ok
	 *
	 * Notes:
	 */
	int ValidateRCMD(CMsgIpc::RemoteCmd_e eRCmd)
	{
		int				iRet = 0;
		int				iStatus;
		unsigned char	ucState;

		trace(TRACEFLW, "...");
		iStatus = GemGetVar(GemProcessState, S2_U1, &ucState, (SDRLENGTH)1);

		if(iStatus < 0) 
		{
			trace(TRACEFTL, "GemGetVar failure %d", iStatus);
		}
		else
		{
			switch(eRCmd)
			{
				case CMsgIpc::PPSelect:
					trace(TRACEEVT, "RCMD_PP_SELECT");
					iRet = ( 
						ucState == ltxTSEMState::tsemIdle
						);
					break;
        
				case CMsgIpc::Unload:
					trace(TRACEEVT, "RCMD_UNLOAD");
					iRet = ( 
						//ucState == ltxTSEMState::tsemPaused		||
						//ucState == ltxTSEMState::tsemLotTest	||
						ucState == ltxTSEMState::tsemReady
						);
					break;

				case CMsgIpc::Start_lot:
				case CMsgIpc::Start:
					trace(TRACEEVT, "RCMD_START|RCMD_START_LOT");
					iRet = (ucState == ltxTSEMState::tsemReady);
					break;

				case CMsgIpc::Abort_load:
					trace(TRACEEVT, "RCMD_ABORT");
					//iRet = (ucState == ltxTSEMState::tsemAlarmPaused); 
					iRet = (
						//ltxTSEMState::InTsemProcess( static_cast<ltxTSEMState::TsemState_e>(ucState)) ||
						//ltxTSEMState::InTsemPause( static_cast<ltxTSEMState::TsemState_e>(ucState))
						ucState == ltxTSEMState::tsemSettingUp
						);
					break;
				
				case CMsgIpc::Local:
					trace(TRACEEVT, "RCMD_LOCAL");
					iRet = 1;
					break;

				/** \todo	check design for these 2 */
				case CMsgIpc::RestartTester:
				case CMsgIpc::Shutdown:
					trace(TRACEEVT, "RCMD_RESTART_TESTER|RCMD_SHUT_DOWN");
					iRet = 1;
					break;

				case CMsgIpc::Pause:
					trace(TRACEEVT, "RCMD_PAUSE");
					iRet = (ucState == ltxTSEMState::tsemLotTest);
					break;

				case CMsgIpc::Resume:
					trace(TRACEEVT, "RCMD_PAUSE");
					iRet = (ucState == ltxTSEMState::tsemPaused);
					break;

				case CMsgIpc::Reset:
					iRet = (
						ltxTSEMState::InTsemExec( static_cast<ltxTSEMState::TsemState_e>(ucState)) ||
						ltxTSEMState::InTsemPause( static_cast<ltxTSEMState::TsemState_e>(ucState))
						);
					break;

				default:
					break;
			}
		}
		return iRet;
	}

	/**
	 * Abstract:	Send remote command acknowledge message
	 *
	 * Return:
	 *
	 * Notes:
	 */
	void SendS2F42(SDRTKT aTkt, PSDRMSG pMsg, unsigned char HCACK, RCMDBadParam_t * pParams)
	{
		unsigned char   S2F42buffer[FDS_MAX_PATH];

		trace(TRACEFLW, "...");
		//  If W bit is set, then send reply
		if (pMsg->wbit != 0)
		{
			pMsg->buffer = S2F42buffer;
			pMsg->length = sizeof( S2F42buffer );
			pMsg->function++;
			pMsg->wbit = 0;

			SdrItemInitO(pMsg);
			SdrItemOutput(pMsg, S2_L, NULL, (SDRLENGTH)2);
			SdrItemOutput(pMsg, S2_B, &HCACK, (SDRLENGTH)1);

			if (HCACK == HCACK_PARAMETER_INVALID && pParams->iCount) 
			{
				int ii;

				trace(TRACEFLW, "BadParams");
				SdrItemOutput(pMsg, S2_L, NULL, (SDRLENGTH)pParams->iCount);

				for(ii = 0; ii < pParams->iCount; ii++)
				{
					SdrItemOutput(pMsg, S2_L, NULL, (SDRLENGTH)2);
					SdrItemOutput(pMsg, S2_STRING, pParams->pcName[ii], (SDRLENGTH)strlen(pParams->pcName[ii]));
					SdrItemOutput(pMsg, S2_B, &pParams->ucCPAck[ii], (SDRLENGTH)1);
				}
			} 
			else 
			{
				SdrItemOutput(pMsg, S2_L, NULL, (SDRLENGTH)0);
			}
        
			trace(TRACEFLW, "GemSendReply");
			GemSendReply(aTkt, pMsg);
		} 
		else 
		{
			trace(TRACEWNG, "GemDropTicket");
			GemDropTicket(aTkt);
		}
	}

	/**
	 * Abstract:	Remote command message handler
	 *
	 * Return:		HCACK see HIS opr E5
	 *
	 * Notes:		handle remote command S2F41 from host
	 */
	int ProcessS2F41
	(
		SDRTKT  aTicket,
		PSDRMSG pMsg        //  Contains the message to process
	)
	{
		int				iStatus;
		char			cControlState = 0;
		unsigned char	HCACK;
		RCMDBadParam_t	BadParams = {0, {NULL}, ""};
		
		trace(TRACEFLW, "...");

		iStatus = GemGetVar(GemControlState, S2_U1, &cControlState, 1);
		if(iStatus < 0) 
		{
			trace(TRACEFTL, "GemGetVar failure %d", iStatus);
			return 0;
		} 
		else 
		{
			if(cControlState == GemONLINEREMOTE)
			{
				CMsgIpc::RemoteCmd_e eRCmd;

				eRCmd = DecodeCommand(pMsg);

				switch(eRCmd)
				{
					default:
					case CMsgIpc::NoCommand:
						HCACK = HCACK_CMD_NOT_EXIST;
						trace(TRACEWNG, "Unknown remote command");
						break;

					case CMsgIpc::PPSelect:
                                                if(ValidateRCMD(eRCmd))
						{
                                                        char				cParams[2][FDS_MAX_PATH];
                                                        char *				pcParams[] = { cParams[0], cParams[1] };

                                                        trace(TRACEFLW, "PPSELECT");
                                                        if(DecodeNamedParam(pMsg, pcParams) == 0)
                                                        {
                                                                trace(TRACEWNG, "PPSEL - bad format");
                                                                HCACK = HCACK_PARAMETER_INVALID;
                                                        }
                                                        else
                                                        {
                                                                int			iVal;

                                                                iVal = ValidatePPSEL(pcParams, &BadParams);
                                                                if( iVal == 0)
                                                                {
                                                                        HCACK = HCACK_WILL_BE_PERFORMED;

                                                                        StringList_T		sl;
                                                                        std::string		strParams;

                                                                        strParams.append(pcParams[0]);
                                                                        strParams.append(pcParams[1]);

                                                                        sl.push_back( std::string(pcParams[0]) );
                                                                        sl.push_back( std::string(pcParams[1]) );

                                                                        m_pIpc->noteRemoteCmd(eRCmd, sl);

                                                                }
                                                                else
                                                                {
                                                                        trace(TRACEWNG, "PPSEL - bad params");
                                                                        HCACK = HCACK_PARAMETER_INVALID;
                                                                }
                                                        }
                                                }
                                                else
						{
							trace(TRACEWNG, "HCACK_CANNOT_PERFORM_NOW");
							HCACK = HCACK_CANNOT_PERFORM_NOW;
						}
						break;

					case CMsgIpc::Start_lot:
						if(ValidateRCMD(eRCmd))
						{
							char				cParams[2][FDS_MAX_PATH];
							char *				pcParams[] = { cParams[0], cParams[1] };
							StringList_T		sl;

							trace(TRACEFLW, "Start_lot");

							if( DecodeNamedParam(pMsg, pcParams) == 0)
							{
								trace(TRACEWNG, "Start_lot - no parameter");
								HCACK = HCACK_WILL_BE_PERFORMED;
								m_pIpc->noteRemoteCmd( eRCmd, sl );
							}
							else
							{
								HCACK = HCACK_WILL_BE_PERFORMED;

								std::string			strParams;

								strParams.append(pcParams[0]);
								strParams.append(pcParams[1]);

								sl.push_back( std::string(pcParams[0]) );
								sl.push_back( std::string(pcParams[1]) );

								m_pIpc->noteRemoteCmd(eRCmd, sl);
							}

						}
						else
						{
							trace(TRACEWNG, "HCACK_CANNOT_PERFORM_NOW");
							HCACK = HCACK_CANNOT_PERFORM_NOW;
						}
						break;
					
					case CMsgIpc::Start:
					case CMsgIpc::Pause:
					case CMsgIpc::Resume:
					case CMsgIpc::Abort_load:
					case CMsgIpc::Local:
					case CMsgIpc::Unload:
					case CMsgIpc::RestartTester:
					case CMsgIpc::Shutdown:
					case CMsgIpc::Reset:
						if(ValidateRCMD(eRCmd))
						{
							trace(TRACEEVT, "Validated");
							HCACK = HCACK_WILL_BE_PERFORMED;

							m_pIpc->noteRemoteCmd( eRCmd );

						}
						else
						{
							trace(TRACEWNG, "HCACK_CANNOT_PERFORM_NOW");
							HCACK = HCACK_CANNOT_PERFORM_NOW;
						}
						break;
				}
			}
			else
			{
				HCACK = HCACK_CANNOT_PERFORM_NOW;
				trace(TRACEWNG, "Equipment not GemONLINEREMOTE, %d", cControlState);
			}
		}

		SendS2F42(aTicket, pMsg, HCACK, &BadParams);

		return 0;
	}
}

/**
 * Abstract:	msg handler
 *
 * Return:
 *
 * Notes:		handle messages from gwgem
 */
int main ( int argc, char * argv[] )
{
	FILE *			fp				= NULL;
	char *			szLogFile		= NULL;
	int 			iConsLevel		= CTrace::TRACE_NOCHANGE;
	int 			iFileLevel		= CTrace::TRACE_NOCHANGE;
	char *			pcEnv;
        int		      	iStatus;

        // Add signal handling 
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
            sprintf(logFile, "%s/%s/log/gemMsg.log", ltx_transform_path("/opt/ltx/ltx_os/testers"), szTester);
        else
            sprintf(logFile, "/tmp/gemMsg.log");

        if (iFileLevel != CTrace::TRACE_NOCHANGE)
        {
            szLogFile = logFile;
        }

	CTrace::createTrace(fp, szLogFile, CTrace::logopnNew, true, "msg");

	GETTRC->setLevels(
		static_cast <CTrace::TraceLevel_E> (iConsLevel), 
		static_cast <CTrace::TraceLevel_E> (iFileLevel)
		);

        trace(TRACEFLW, "...iConsLevel = %d, iFileLevel = %d",iConsLevel,iFileLevel);
        trace(TRACEFLW, "...log file is '%s'",szLogFile);
        
	if (argc < 2) 
	{
		trace(TRACEFTL, "- Insufficient Arguments");
		exit(EXIT_FAILURE);
	} 
	else 
	{
		if (strcmp( argv[1], "-a" ) != 0) 
		{
			GemMsgMain( GemUserFunctions, argv[1] );
			trace(TRACEFLW, "exit");
		} 
		else 
		{
			iStatus = GemMsgStartSecs( GemUserFunctions, argv[2] );
			if (iStatus != 0) 
			{
				trace(TRACEFLW, "GemMsgStartSecs failure");
			}
		}
	}
	trace(TRACEFLW, "~~~");

	return 0;
}

/*
 * T H E   E N D
 */
