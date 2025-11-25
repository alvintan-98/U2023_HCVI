// CApi.cpp: implementation of the CApi class.
//
//////////////////////////////////////////////////////////////////////

// Library includes
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <unistd.h>
#include <ctype.h>

// Program includes
#include "trace.h"
#include "api.h"
#include "ipc.h"
#include "fusion.h"
#include "fdset.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CApi::CApi()
{
	m_pControl = new GemControlImp(CIpc::ipcServer, NULL, this);
	m_pNotify = new GemNotifyImp(CIpc::ipcServer);

}

CApi::~CApi()
{
	delete m_pControl;
	delete m_pNotify;

}


//////////////////////////////////////////////////////////////////////
/// Main message loop. Handle messages from ext,msg,ecs
///
/// \return		GEMStatus
//////////////////////////////////////////////////////////////////////
void
CApi::messageLoop
(
	void
)
{
	int				ifdCount;
	int				ifdStdin = fileno(stdin);
	CFdset			fdset;

	trace(CTrace::TRACE_FLOW, "...");

	int ifdCtl = m_pControl->getFd();
	int ifdNfy = m_pNotify->getFd();

	fdset.add(ifdStdin);
	fdset.add(ifdCtl);
	fdset.add(ifdNfy);
	
	for(;;)
	{
		ifdCount = select(fdset.getmax() + 1, fdset.getptr(), NULL, NULL, NULL);

		if(ifdCount > 0)
		{
			if( fdset.isSet(ifdStdin) )
			{
				if(handleStdin( ifdStdin ))
				{
					break;
				}
			}

			if( fdset.isSet(ifdCtl) )
			{
				if(m_pControl->getState() == CIpc::ipcListen)
				{
					fdset.remove(ifdCtl);

					int ifd = m_pControl->accept();

					if(ifd == -1)
					{
						trace(CTrace::TRACE_ERROR, "accept fail");
					}
					else
					{
						trace(CTrace::TRACE_FLOW, "connection from ctl");
						fdset.add(ifd);
						ifdCtl = ifd;
					}
				}
				else
				{
					if( m_pControl->process() == false)
					{
						m_pControl->close();
						fdset.remove(ifdCtl);
						trace(CTrace::TRACE_ERROR, "lost connection to ctl");
					}
				}
			}

			if( fdset.isSet(ifdNfy) )
			{
				if(m_pNotify->getState() == CIpc::ipcListen)
				{
					fdset.remove(ifdNfy);

					int ifd = m_pNotify->accept();

					if(ifd == -1)
					{
						trace(CTrace::TRACE_ERROR, "accept fail");
					}
					else
					{
						trace(CTrace::TRACE_FLOW, "connection from nfy");
						fdset.add(ifd);
						ifdNfy = ifd;
					}
				}
				else
				{
					m_pNotify->close();
					fdset.remove(ifdNfy);
					trace(CTrace::TRACE_ERROR, "lost connection to nfy");
				}
			}
		}
		else if(ifdCount < 0)
		{
			if ( errno == EINTR )
			{
				trace(CTrace::TRACE_FLOW, "EINTR");
				continue;
			}
			else
			{
				trace(CTrace::TRACE_FLOW, "select failure");
			}
		}
	}
}

//////////////////////////////////////////////////////////////////////
/// Handle stdin
///
/// \return		
//////////////////////////////////////////////////////////////////////
bool
CApi::handleStdin
(
	int				fd
)
{
	trace(CTrace::TRACE_FLOW, "...");

	char			buf[80];
	char			cIn;

	read(fd, buf, sizeof(buf));

	/* do 'stty -icanon' before running for unbuffered input
	 */
	cIn = toupper((int)buf[0]);

	if(cIn == 'Q')
	{
		return true;
	}

	ControlState_T	cs = equipOffline;
	m_pNotify->NoteControlState( cs );
	
	return false;
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
GEMStatus
CApi::GetRecipeList
(
	StringList_T&	recipeList					///< reference to vector list of strings
)
{
	trace(TRACEFLW, "...");
	recipeList.push_back( std::string("string") );
	recipeList.push_back( std::string("list") );
	return GEM_GOOD;
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
GEMStatus 
CApi::UploadRecipe
(
	const char *	pcPPID						///< char ptr to ppid
)
{
	trace(TRACEFLW, "%s", pcPPID);
	return GEM_GOOD;
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
GEMStatus
CApi::DownloadRecipe
(
	const char *	pcPPID						///< char ptr to ppid
)
{
	trace(TRACEFLW, "%s", pcPPID);
	return GEM_GOOD;
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
GEMStatus
CApi::CreateRecipe
(
	const char *	pcPPID,						///< char ptr to ppid
	const char *	pcPPBody					///< char ptr to pp body
)
{
	trace(TRACEFLW, "%s %s", pcPPID, pcPPBody);
	return GEM_GOOD;
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
GEMStatus
CApi::DeleteRecipe
(
	const char *	pcPPID						///< char ptr to ppid
)
{
	trace(TRACEFLW, "%s", pcPPID);
	return GEM_GOOD;
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
GEMStatus
CApi::LoadRecipe
(
	const char *	pcPPID						///< char ptr to ppid
)
{
	trace(TRACEFLW, "%s",  pcPPID);
	return GEM_GOOD;
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
GEMStatus
CApi::SelectRecipe
(
	const char *	pcPPID,						///< char ptr to ppid
	std::string&	strPath						///< ref to string for path
)
{
	trace(TRACEFLW, "%s", pcPPID);
	strPath = "somePathHere";
	return GEM_GOOD;
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
GEMStatus
CApi::OpenRecipe
(
	const char *	pcPPID,						///< char ptr to ppid
	std::string&	strPath						///< ref to string for path
)
{
	trace(TRACEFLW, "%s", pcPPID);
	strPath = "somePathHere";
	return GEM_GOOD;
}
				
//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
GEMStatus
CApi::CloseRecipe
(
	const char *	pcPPID						///< char ptr to ppid
)
{
	trace(TRACEFLW, "%s",  pcPPID);
	return GEM_GOOD;
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
GEMStatus
CApi::SendMsgToHost	
(
	const char *	pcMessage					///< char * ptr to c string
)
{
	trace(TRACEFLW, "%s", pcMessage);
	return GEM_GOOD;
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
GEMStatus
CApi::GetLinkState
(
	int&			istate
)
{
	trace(TRACEFLW, "...");
	istate = 1234;
	return GEM_GOOD;
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
GEMStatus
CApi::GetDefaultLinkState
(
	int&			istate
)
{
	trace(TRACEFLW, "...");
	istate = 1234;
	return GEM_GOOD;
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
GEMStatus
CApi::GetControlState
(
	int&			istate
)
{
	trace(TRACEFLW, "...");
	istate = 1234;
	return GEM_GOOD;
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
GEMStatus 
CApi::GetDefaultControlState
(
	int&			istate
)
{
	trace(TRACEFLW, "...");
	istate = 1234;
	return GEM_GOOD;
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
GEMStatus
CApi::GetSpoolState
(
	int&			istate
)
{
	trace(TRACEFLW, "...");
	istate = 1234;
	return GEM_GOOD;
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
GEMStatus
CApi::SetLinkState
(
	bool			blEnabled					///< bool true=enabled false=disabled
)
{
	trace(TRACEFLW, "%d", blEnabled);
	return GEM_GOOD;
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
GEMStatus
CApi::SetDefaultLinkState
(
	bool			blEnabled					///< bool true=enabled false=disabled
)
{
	trace(TRACEFLW, "%d", blEnabled);
	return GEM_GOOD;
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
GEMStatus
CApi::SetControlState
(
	OnlineState_T	state					///< set online or offline
)
{
	trace(TRACEFLW, "%d", state);
	return GEM_GOOD;
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
GEMStatus
CApi::SetControlState
(
	OnlineSubState_T state					///< set local or remote
)
{
	trace(TRACEFLW, "%d", state);
	return GEM_GOOD;
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
GEMStatus
CApi::SetDefaultControlState	
(
	ControlState_T	state					///< set default state (1-5)
)
{
	trace(TRACEFLW, "%d", state);
	return GEM_GOOD;
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
bool
processArgs
(
	int			iArgc,							/**< int arg count				*/
	char *		szArgv[],						/**< ptr to arg ptr array		*/
	char **		pszConfigFile,					/**< ptr to ptr to config file	*/
	int *		piLogLevel,						/**< ptr to int log level		*/
	char **		pszLogFile,						/**< ptr to ptr to log file		*/
	int *		piFileLevel						/**< ptr to int file level		*/
)
{
	int 	iArg;
	bool	blRetval = true;

	while ( 1 )
	{
		iArg = getopt( iArgc, szArgv, "a:c:F:f:" );

		if( iArg == -1 )
		{
			/* end of options */
			break;
		}

		switch ( iArg )
		{
			case 'a':			/* config file */
				*pszConfigFile = optarg;
				break;

			case 'c':			/* console logging + level */
				*piLogLevel = atoi(optarg);
				break;

			case 'F':			/* log file */
				*pszLogFile = optarg;
				break;

			case 'f':			/* file log level */
				*piFileLevel = atoi(optarg);
				break;

			default:
				fprintf( stderr, "unrecognised option %c\n", iArg );
				blRetval = false;
				break;
		}
		/* switch ( iArg ) */
	}
	/* while ( 1 ) */

	return blRetval;
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
int 
main
(
	int				argc, 
	char *			argv[]
)
{
	char *			szConfigFile	= NULL;
	char *			szLogFile		= NULL;
	int 			iConsLevel		= CTrace::TRACE_VERBOSE;
	int 			iFileLevel		= CTrace::TRACE_VERBOSE;
	char *			pcProgName;
	int				iRet			= 1;

	pcProgName = argv[0];

	if( processArgs(argc, argv, &szConfigFile, &iConsLevel, &szLogFile, &iFileLevel) )
	{
		CTrace::createTrace(stderr, szLogFile, CTrace::logopnNew, true, "api");

		GETTRC->setLevels(
			static_cast <CTrace::TraceLevel_E> (iConsLevel), 
			static_cast <CTrace::TraceLevel_E> (iFileLevel)
			);

		trace(CTrace::TRACE_FLOW, "...");

		CApi api;

		api.messageLoop();

		iRet = 0;
	}

	return iRet;
}

//////////////////////////////////////////////////////////////////////
//
//			T H E   E N D
//
//////////////////////////////////////////////////////////////////////
