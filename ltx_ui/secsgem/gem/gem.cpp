/** \file
**************************************************************************************************
*
* ABSTRACT:		
*
* FILE NAME:		$Workfile: log.h $
*
* FILE VERSION:	$Revision: 1.2 $  $Date: 2004/09/24 14:14:18 $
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
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <ctype.h>
#include <signal.h>
#include <fstream>
#include <strings.h>
#include <climits>
// Program includes
#include "trace.h"
#include "gem.h"
#include "ipc.h"
#include "fusion.h"
#include "fdset.h"

// defines
#define MAX_ALARM_TEXT  40

#ifdef __GNUC__
  //#define DEBUG
#endif

// global vars
char *						g_szPath		= NULL;

// local vars
static TesterConnection *	M_pTester		= NULL;
static TestheadConnection *	M_pTesthead		= NULL;
static ProgramControl *		M_pProgCtl		= NULL;
static CGem::evxaNotify *	M_pevxaNotify	= NULL;
static bool					M_blQuit		= false;

struct alarmTabEntry_t
{
	int				iLtxAlarm;
	int				iGemAlarm;
};

static const alarmTabEntry_t m_alarmTab [] = 
{
	{ UNDEFINED_TYPE,	0 },
	{ PWR_UP_ERROR,		PowerUpError },
	{ RUNTIME_ERROR,	RuntimeError },
	{ HARDWARE_FAILURE, HardwareFailure }
};

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
void
CGem::checkPP
(
	void
	)
{
	if( m_ppData.iHandle )
	{
		int iOk = GemPPClose( m_ppData.iHandle );
		
		m_ppData.iHandle = 0;
		
		if(iOk < 0)
		{
			trace(TRACEERR, "GemPPClose fail");
		}
	}
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
static
void
doLocal
(
	void
	)
{
	trace(TRACEEVT, "...");
	
	GemGoLocal();
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
static
GEMStatus
doLoad
(
	const char *		pcPath
	)
{
	trace(TRACEEVT, "%s",pcPath);
	
	if(M_pProgCtl->load( pcPath, EVXA::NO_WAIT) != EVXA::OK)
	{
		trace(TRACEERR, "%s",M_pProgCtl->getStatusBuffer());
		return GEM_APIERROR;
	}
	else
	{
		trace(TRACEFLW, "load ok");
		return GEM_GOOD;
	}
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
static
void
doUnload
(
	void
	)
{
	trace(TRACEEVT, "...");
	
	/** \todo	abort_load() if in setting_up, otherwise - unload()
	*/
	
	if(M_pProgCtl->unload( EVXA::NO_WAIT ) != EVXA::OK)
	{
		trace(TRACEERR, "%s", M_pProgCtl->getStatusBuffer());
	}
	else
	{
		trace(TRACEFLW, "unload ok");
	}
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
static
void
doStart
(
	void
	)
{
	trace(TRACEEVT, "...");
	if(M_pProgCtl->start( EVXA::NO_WAIT ) != EVXA::OK)
	{
		trace(TRACEERR, "%s", M_pProgCtl->getStatusBuffer());
	}
	else
	{
		trace(TRACEFLW, "start ok");
	}
}



//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
static
void
doAbort
(
	void
	)
{
	trace(TRACEEVT, "...");
	if(M_pProgCtl->abortLoad() != EVXA::OK)
	{
		trace(TRACEERR, "%s", M_pProgCtl->getStatusBuffer());
	}
	else
	{
		trace(TRACEFLW, "abortLoad ok");
	}
}


//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
static
void
doRestartTester
(
	char *options
	)
{
	trace(TRACEEVT, "...");
	if (!M_pTester)
		return;
	
	if(M_pTester->restartTester(options ? options : const_cast<char*>("")) != EVXA::OK)
	{
		trace(TRACEERR, "%s", M_pTester->getStatusBuffer());
	}
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
static
void
doStart_lot
(
	const char *lot_id
	)
{
	trace(TRACEEVT, "lot id = %s", lot_id ? lot_id : "");

	if(M_pProgCtl->setStartOfLot(lot_id) != EVXA::OK)
	{
		trace(TRACEERR, "%s", M_pProgCtl->getStatusBuffer());
	}
	else
	{
		trace(TRACEFLW, "setStartOfLot ok");
	}

	/** wait for start from other source */
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
static
void
doPause
(
	void
	)
{
	trace(TRACEEVT, ",,,");
	if(M_pProgCtl->pause() != EVXA::OK)
	{
		trace(TRACEERR, "%s", M_pProgCtl->getStatusBuffer());
	}
	else
	{
		trace(TRACEFLW, "pause ok");
	}
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
static
void
doResume
(
	void
	)
{
	trace(TRACEEVT, ",,,");
	if(M_pProgCtl->resume() != EVXA::OK)
	{
		trace(TRACEERR, "%s", M_pProgCtl->getStatusBuffer());
	}
	else
	{
		trace(TRACEFLW, "resume ok");
	}
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
static
void
doReset
(
	void
	)
{
	trace(TRACEEVT, ",,,");
	if(M_pProgCtl->reset() != EVXA::OK)
	{
		trace(TRACEERR, "%s", M_pProgCtl->getStatusBuffer());
	}
	else
	{
		trace(TRACEFLW, "reset ok");
	}
}

//////////////////////////////////////////////////////////////////////
// Abstract:	send gem event
//
// Return:
//
// Notes:
//////////////////////////////////////////////////////////////////////
static
bool 
RaiseGemEvent
(
	GemDID ceid
	)
{
	trace(TRACEFLW,"...");
	
	bool			blRet = false;
	
	if(GemNoteEvent(ceid, 0L ) != 0)
	{
		trace(TRACEERR, "GemNoteEvent fail");
		blRet = true;
	}
	
	return blRet;
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
static
GEMStatus
getGemVar
(
	GemDID			id,
	int				iType,
	void *			pData
	)
{
	trace(TRACEFLW,"...");
	
	int iStatus = GemGetVar(id, iType, pData, 1L);
	
	if(iStatus < 0) 
	{
		trace(TRACEERR, "GemGetVar fail");
		return GEM_APIERROR;
	} 
	else 
	{
		return GEM_GOOD;
	}
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
static
bool
getRecipeName
(
	const char *	pcPPID,						///< char ptr to ppid
	std::string&	strPath						///< string ref
	)
{
	trace(TRACEFLW,"...");
	
	char			cPPDir[GemSZPPID];
	char			cPPExt[GemSZPPID];
	int				iOk;
	
	iOk = GemGetVar(GemPPDir, S2_A, cPPDir, sizeof(cPPDir));
	if(iOk < 0)
	{
		trace(TRACEERR, "GemGetVar fail");
		return false;
	}
	else
	{
		strPath.assign( cPPDir, iOk );
		strPath += "/";
		strPath += pcPPID;
		strPath += ".";
	}
	
	iOk = GemGetVar(GemPPExt, S2_A, cPPExt, sizeof(cPPExt));
	if(iOk < 0)
	{
		trace(TRACEERR, "GemGetVar fail");
		return false;
	}
	else
	{
		strPath.append( cPPExt, iOk );
		trace(TRACEFLW, "path:%s",strPath.c_str() );
		return true;
	}
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
static
GEMStatus
writeRecipe
(
	const char *	pcPPID,						///< char ptr to ppid
	const char *	pcPPBody					///< char ptr to pp body
	)
{
	trace(TRACEFLW,"...");
	
	GEMStatus		status = GEM_APIERROR;
	std::string		strPath;
	
	
	if(getRecipeName( pcPPID, strPath ))
	{
		FILE *			fp;
		
		fp = fopen( strPath.c_str(), "w" );
		if( fp != NULL)
		{
			fprintf( fp, pcPPBody );
			fclose( fp );
			status = GEM_GOOD;
		}
	}
	
	return status;
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
static
GEMStatus
readRecipe
(
	const char *	pcPPID,						///< char ptr to ppid
	std::string&	strPPBody					///< char ptr to pp body
	)
{
	trace(TRACEFLW,"...");
	
	GEMStatus		status = GEM_APIERROR;
	std::string		strPath;
	
	if(getRecipeName( pcPPID, strPath ))
	{
		ifstream			ifs( strPath.c_str() );
		std::vector<char>	buf;
		char				cIn;
		
		while( ifs.get(cIn) )
		{
			//if( cIn != '\n' )
			//{
			buf.push_back( cIn );
			//}
		}
		
		strPPBody.assign( buf.begin(), buf.end() );
		status = GEM_GOOD;
	}
	
	return status;
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
static
GEMStatus
deleteRecipe
(
	const char *	pcPPID						///< char ptr to ppid
	)
{
	trace(TRACEFLW,"...");
	
	GEMStatus		status = GEM_APIERROR;
	std::string		strPath;
	
	if(getRecipeName( pcPPID, strPath ))
	{
		if(0 == remove( strPath.c_str() ))
		{
			status = GEM_GOOD;
		}
	}
	
	return status;
}

//////////////////////////////////////////////////////////////////////
///	Contructor. Will create connection to GEM.
///
/// \return		None
//////////////////////////////////////////////////////////////////////
CGem::CGem()
:
m_blSECSRunning(false)
{
	trace(TRACEFLW,"...");
	
	m_pExtIpc = new CExtIpc(CIpc::ipcServer, this);
	m_pMsgIpc = new CMsgIpc(CIpc::ipcServer, this);
	m_pControl = new GemControlImp(CIpc::ipcServer, NULL, this);
	m_pNotify = new GemNotifyImp(CIpc::ipcServer);
	m_tsem.setClient( this );
}

//////////////////////////////////////////////////////////////////////
///	Default destructor
///
/// \return		None
//////////////////////////////////////////////////////////////////////
CGem::~CGem()
{
	trace(TRACEFLW,"...");
	
	delete m_pExtIpc;
	delete m_pMsgIpc;
	delete m_pControl;
	delete m_pNotify;
}

//////////////////////////////////////////////////////////////////////
/// 
///
/// \return		bool true if ok, false otherwise
//////////////////////////////////////////////////////////////////////
bool
CGem::connect
(
	int					iCnt,
	int					iDly
	)
{
	trace(TRACEFLW,"...");
	
	bool			blRet = false;
	
	disconnect();
	
	while( iCnt )
	{
		trace(TRACEFLW, "try %d", iCnt);
		
		M_pTester = new TesterConnection( m_strTester.c_str() );
		
		if( M_pTester->getStatus() != EVXA::OK )
		{
			trace(TRACEERR, "Error %s", M_pTester->getStatusBuffer());
			disconnect();
			iCnt--;
			sleep(iDly);
			continue;
		}
		
		M_pTesthead = new TestheadConnection( m_strTester.c_str(), m_iHead);
		
		if( M_pTesthead->getStatus() != EVXA::OK )
		{
			trace(TRACEERR, "Error %s", M_pTesthead->getStatusBuffer());
			disconnect();
			iCnt--;
			sleep(iDly);
			continue;
		}
		
		M_pProgCtl = new ProgramControl(*M_pTesthead);
		
		if( M_pProgCtl->getStatus() != EVXA::OK )
		{
			trace(TRACEERR, "Error %s", M_pProgCtl->getStatusBuffer());
			disconnect();
			iCnt--;
			sleep(iDly);
			continue;
		}
		
		M_pevxaNotify = new evxaNotify( this, M_pTesthead );
		
		if( M_pevxaNotify->getStatus() != EVXA::OK )
		{
			trace(TRACEERR, "Error %s", M_pevxaNotify->getStatusBuffer());
			disconnect();
			iCnt--;
			sleep(iDly);
			continue;
		}
		else
		{
			blRet = true;
			break;
		}
	}
	
	return blRet;
}

//////////////////////////////////////////////////////////////////////
/// 
///
/// \return		none
//////////////////////////////////////////////////////////////////////
void
CGem::disconnect
(
	void
	)
{
	trace(TRACEFLW,"...");
	
	if(M_pTester != NULL)
	{
		delete M_pTester;
		M_pTester = NULL;
	}
	if(M_pTesthead != NULL)
	{
		delete M_pTesthead;
		M_pTesthead = NULL;
	}
	if(M_pProgCtl != NULL)
	{
		delete M_pProgCtl;
		M_pProgCtl = NULL;
	}
	if(M_pevxaNotify != NULL)
	{
		delete M_pevxaNotify;
		M_pevxaNotify = NULL;
	}
}



//////////////////////////////////////////////////////////////////////
/// initPPDir
///
/// \return		true if changed, false otherwise
//////////////////////////////////////////////////////////////////////
bool
CGem::initPPDir
(
 const char *pcPPDir
 )
{
	bool				blRet = false;
	int		       		iStatus;
	char				cPPDir[GemSZPPID];
	
	trace(TRACEFLW,"...");
	
	
	iStatus = GemGetVar(GemPPDir, S2_A, cPPDir, sizeof(cPPDir));
	
	if(iStatus <= 0)
	{
		trace(TRACEERR, "GemGetVar fail");
	}
	else
	{
		cPPDir[iStatus] = '\0';
		
		if( pcPPDir && strlen(pcPPDir) < GemSZPPID )
		{
			trace(TRACEFLW, "Requested PPDIR: %s", pcPPDir);
			
			if(strcmp(cPPDir, pcPPDir) != 0)
			{
				char cBuf[GemSZPPID];
				int iRet = 0;
				int iTarget = 0;
				int iFail = 0;
				
				iTarget = strlen(pcPPDir);
				iRet = GemSetVar(GemPPDir, S2_A, pcPPDir, (SDRLENGTH)iTarget);
				trace(TRACEFLW, "New GemPPDir:%s", pcPPDir);
				
				if(iRet != iTarget)
				{
					trace(TRACEERR, "GemSetVar fail");
					iFail = 1;
				}
				
				strcpy(cBuf, pcPPDir);
				strcat(cBuf, "/TMP_BODY");
				iTarget = strlen(cBuf);
				iRet = GemSetVar(GemPPTempFileName, S2_A, cBuf, (SDRLENGTH)iTarget);
				trace(TRACEFLW, "New GemPPTempFileName:%s", cBuf);
				
				if(iRet != iTarget)
				{
					trace(TRACEERR, "GemSetVar fail");
					iFail = 1;
				}
				
				strcpy(cBuf, pcPPDir);
				strcat(cBuf, "/PPTOC");
				iTarget = strlen(cBuf);
				iRet = GemSetVar(GemPPTocName, S2_A, cBuf, (SDRLENGTH)iTarget);
				trace(TRACEFLW, "New GemPPTocName:%s", cBuf);
				
				if(iRet != iTarget)
				{
					trace(TRACEERR, "GemSetVar fail");
					iFail = 1;
				}
				
				blRet = (iFail == 0);
			}
			else
				trace(TRACEFLW, "Same GemPPDir as before - ignore this setting");
		}
	}
	return blRet;
}


//////////////////////////////////////////////////////////////////////
///  getPPDir
///
/// \ return true on success, false on failure
bool 
CGem::getPPDir
(
 string &ppdir
 )
{
    trace(TRACEFLW,"...");
    const int MAX_BUF_SIZE = 1024;
    char buf[MAX_BUF_SIZE] = "";
    if (GemGetVar(GemPPDir, S2_A, buf, MAX_BUF_SIZE -1) < 0)
    {
		trace(TRACEERR, "GemGetVar() failed for GemPPDir");
		return false;
    }
	
    trace(TRACEFLW, "ppdir: %s",buf);
	
    ppdir = buf;
    return true;
}


//////////////////////////////////////////////////////////////////////
/// Initialise
///
/// \return		GEMStatus value set from previous api call
//////////////////////////////////////////////////////////////////////
bool
CGem::initialise
(
	const char *		pcConfig,
	const char *		pcTester,
	int					iHead
	
	)
{
	trace(TRACEFLW,"...");
	
	bool			blOk = true;
	
	m_strTester = pcTester;
	m_iHead	= iHead;
	
	if( !connect( 10, 1 ) )
	{
		blOk = false;
	}
	else if(m_pExtIpc->getState() != CIpc::ipcListen)
	{
		blOk = false;		
	}
	else if(m_pMsgIpc->getState() != CIpc::ipcListen)
	{
		blOk = false;		
	}
	else if(m_pControl->getState() != CIpc::ipcListen)
	{
		blOk = false;		
	}
	else
	{
		blOk = startGWGEM( pcConfig );
		
		if(blOk)
		{
			m_tsem.restartTester(); // OK, if GW Gem process starts up successfully, make transition 0 to INIT state
			// Check if the tester is ready. If yes, make transition 1.
			// If not, the tester is being powered up.  Wait until the tester says it's ready then make transition 1
			if (M_pTesthead->isTesterReady())
				m_tsem.initComplete(); 
		}
		
		if (blOk) // set the SOFTREV info
		{  
			char *val = (char *)M_pTesthead->getTesterRevision();
			if (val)
			{
				const int MAX_REV_LEN = 6;
				char soft_rev[MAX_REV_LEN+1];
				bzero(soft_rev, MAX_REV_LEN+1);
				
				// the revision id is the string of 6 characters containing the 2-7 chars 
				// of the enVision software release name.  Ex: for R11.2.3 release, SOFTREV
				// will be "11.2.3".
				strncpy(soft_rev, &val[1], MAX_REV_LEN);
				
				trace(TRACEFLW, "Setting SOFTREV to '%s'", soft_rev);
				if (GemSetVar(GemSOFTREV, S2_A, soft_rev, (SDRLENGTH)strlen(soft_rev)) < 0)
				{
					blOk = false;
					trace(TRACEERR, "GetSetVar() failed for GemSOFTREV");    	
				}
			}
			else
				trace(TRACEERR, "Failed to determine software revision");  
		}
		
		if (blOk) // set the DeviceName
		{
			char *device = getenv("LTX_TESTER");
			if (device)
			{
				trace(TRACEFLW, "Setting GemDeviceName to %s", device);
				if (GemSetVar(GemDeviceName, S2_A, device, (SDRLENGTH)strlen(device)) < 0)
				{
					blOk = false;
					trace(TRACEERR, "GetSetVar() failed for GemDeviceName");
				}
			}
		}
		
	}
	return blOk;
}

//////////////////////////////////////////////////////////////////////
/// shutdown
///
/// \return		true if ok, false otherwise
//////////////////////////////////////////////////////////////////////
bool
CGem::shutdown
(
	const char *	pcConfig
	)
{
	trace(TRACEFLW,"...");
	
	disconnect();
	
	return stopGWGEM( pcConfig );
}

//////////////////////////////////////////////////////////////////////
/// process
///
/// \return		true if retry fail, false otherwise
//////////////////////////////////////////////////////////////////////
bool
CGem::process
(
	void
	)
{
	trace(TRACEFLW,"...");
	
	bool			blRetry;
	
	do
	{
		blRetry = messageLoop();
	} while ( blRetry && connect( 10, 5 ) );
	
	return blRetry;
}

//////////////////////////////////////////////////////////////////////
/// Main message loop. Handle messages from ext,msg,ecs
///
/// \return		GEMStatus
//////////////////////////////////////////////////////////////////////
bool
CGem::messageLoop
(
	void
	)
{
	bool			blRet = false;
	int				ifdCount;
#ifdef DEBUG
	int				ifdStdin = fileno(stdin);
#endif
	CFdset			fdset;
	
	trace(TRACEFLW,"...");
	
	int ifdExt = m_pExtIpc->getFd();
	int ifdMsg = m_pMsgIpc->getFd();
	int ifdCtl = m_pControl->getFd();
	int ifdNfy = m_pNotify->getFd();
	int ifdSte = M_pevxaNotify->getSocketId();
	
#ifdef DEBUG
	fdset.add(ifdStdin);
#endif
	fdset.add(ifdExt);
	fdset.add(ifdMsg);
	fdset.add(ifdCtl);
	fdset.add(ifdNfy);
	fdset.add(ifdSte);
	
	while(!M_blQuit)
	{
		ifdCount = select(fdset.getmax() + 1, fdset.getptr(), NULL, NULL, NULL);
		
		if(ifdCount > 0)
		{
			
#ifdef DEBUG
			if( fdset.isSet(ifdStdin) )
			{
				if(handleStdin( ifdStdin ))
				{
					break;
				}
			}
#endif
			if( fdset.isSet(ifdExt) )
			{
				if(m_pExtIpc->getState() == CIpc::ipcListen)
				{
					fdset.remove(ifdExt);
					
					int ifd = m_pExtIpc->accept();
					
					if(ifd == -1)
					{
						trace(TRACEERR, "accept fail");
					}
					else
					{
						trace(TRACEEVT, "connection from ext");
						fdset.add(ifd);
						ifdExt = ifd;
					}
				}
				else
				{
					if( m_pExtIpc->process() == false)
					{
						m_pExtIpc->close();
						fdset.remove(ifdExt);
						trace(TRACEERR, "lost connection to ext");
					}
				}
			}
			
			if( fdset.isSet(ifdMsg) )
			{
				if(m_pMsgIpc->getState() == CIpc::ipcListen)
				{
					fdset.remove(ifdMsg);
					
					int ifd = m_pMsgIpc->accept();
					
					if(ifd == -1)
					{
						trace(TRACEERR, "accept fail");
					}
					else
					{
						trace(TRACEEVT, "connection from msg");
						fdset.add(ifd);
						ifdMsg = ifd;
					}
				}
				else
				{
					if( m_pMsgIpc->process() == false)
					{
						m_pMsgIpc->close();
						fdset.remove(ifdMsg);
						trace(TRACEERR, "lost connection to msg");
					}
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
						trace(TRACEERR, "accept fail");
					}
					else
					{
						trace(TRACEEVT, "connection from ctl");
						fdset.add(ifd);
						ifdCtl = ifd;
					}
				}
				else
				{
					if( m_pControl->process() == false)
					{
						trace(TRACEERR, "lost connection to ctl");
						m_pControl->close();
						fdset.remove(ifdCtl);
						
						int ifd = m_pControl->open();
						
						if( ifd > 0 )
						{
							trace(TRACEFLW, "listen for connection from ctl");
							fdset.add( ifd );
							ifdCtl = ifd;
						}
						else
						{
							trace(TRACEERR, "failed to listen for ctl");
						}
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
						trace(TRACEERR, "accept fail");
					}
					else
					{
						trace(TRACEEVT, "connection from nfy");
						fdset.add(ifd);
						ifdNfy = ifd;
					}
				}
				else
				{
					trace(TRACEERR, "lost connection to nfy");
					m_pNotify->close();
					fdset.remove(ifdNfy);
					
					int ifd = m_pNotify->open();
					
					if( ifd > 0 )
					{
						trace(TRACEFLW, "listen for connection from nfy");
						fdset.add( ifd );
						ifdNfy = ifd;
					}
					else
					{
						trace(TRACEERR, "failed to listen for nfy");
					}
				}
			}
			
			if( fdset.isSet(ifdSte) )
			{
				if(M_pevxaNotify->respond(ifdSte) != EVXA::OK)
				{
					trace(TRACEERR, "Error %s", M_pevxaNotify->getStatusBuffer());
					blRet = true;
					m_tsem.restartTester();
					break;
				}
			}
		}
		else if(ifdCount < 0)
		{
			if ( errno == EINTR )
			{
				trace(TRACEFLW, "EINTR");
				continue;
			}
			else
			{
				trace(TRACEFLW, "select failure");
			}
		}
	}
	
	return blRet;
}

//////////////////////////////////////////////////////////////////////
/// Handle api request
///
/// \return		
//////////////////////////////////////////////////////////////////////
bool
CGem::handleApi
(
	void
	)
{
	char			buf[80];
	int				iRx;
	
	trace(TRACEFLW,"...");
	iRx = m_pExtIpc->recv(buf, sizeof(buf));
	if(iRx > 0)
	{
		trace(TRACEFLW, "%s", buf);
		
		std::string	strTemp("hi there");
		m_pExtIpc->send(strTemp.c_str(), strTemp.size() +1);
		return false;
	}
	else
	{
		return true;
	}
}

//////////////////////////////////////////////////////////////////////
/// Handle stdin
///
/// \return		
//////////////////////////////////////////////////////////////////////
bool
CGem::handleStdin
(
	int				fd
	)
{
	trace(TRACEFLW,"...");
	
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
	
	M_pProgCtl->clearStatus();
	
	switch(cIn)
	{
		
	default:
		break;
		
	case '0':
		doRestartTester(const_cast<char*>("-verbose"));
		break;
		
	case '1':
	  char path_buffer[PATH_MAX] ;
	  snprintf(path_buffer, sizeof(path_buffer), "%s/../common/test_programs/C8086/C8086.eva", getenv("LTXHOME") ? getenv("LTXHOME") : "") ;
	  doLoad(path_buffer);
		break;
		
	case '2':
		doUnload();
		break;
		
	case '3':
		doStart();
		break;
		
	case '9':
		{
			ControlState_T	cs = equipOffline;
			m_pNotify->NoteControlState( cs );
		}
		break;
		
	case 'O': // online
		{
			OnlineState_T state = online;
			SetControlState( state );
		}
		
	case 'F': // offline
		{
			OnlineState_T state = offline;
			SetControlState( state );
		}
		break;
		
	case 'L': // local
		{
			OnlineSubState_T state = Sub_onlineLocal;
			SetControlState( state );
		}
		break;
		
	case 'R': // remote
		{
			OnlineSubState_T state = Sub_onlineRemote;
			SetControlState( state );
		}
		break;
		
	case 'Z':
		m_tsem.restartTester();
		m_tsem.initComplete();
	}
	
	
	return false;
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
void
CGem::noteSpoolState
(
	const CExtIpc::StateMsg_t &	newState
	)
{
	trace(TRACEFLW, "%d %d", newState.iOld, newState.iNew);
	
	m_pNotify->NoteSpoolState( static_cast<SpoolState_T> (newState.iNew) );
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
void 
CGem::noteLinkState
(
	const CExtIpc::StateMsg_t &	newState
	)
{
	trace(TRACEFLW, "%d %d", newState.iOld, newState.iNew);
	
	m_pNotify->NoteLinkState( static_cast<LinkState_T> (newState.iNew) );
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
void 
CGem::noteControlState
(
	const CExtIpc::StateMsg_t &	newState
	)
{
	trace(TRACEFLW, "%d %d", newState.iOld, newState.iNew);
	
	m_pNotify->NoteControlState( static_cast<ControlState_T> (newState.iNew) );
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
void 
CGem::noteProgramLoad
(
	const char *progName
	)
{
	trace(TRACEFLW, "Program name = '%s'",progName ? progName : "NULL");
	
	m_pNotify->NoteProgramLoad( progName );
}


//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
void 
CGem::noteProgramLoadAbort
(
	)
{
	trace(TRACEFLW, "...");
	
	m_pNotify->NoteProgramLoadAbort();
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
void 
CGem::noteECChange
(
	const int 		iVid
	)
{
	trace(TRACEFLW, "vid %d", iVid);
	
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
void 
CGem::noteTermService
(
	const std::string& strText
	)
{
	trace(TRACEFLW, "strText = '%s'", strText.c_str() ? strText.c_str() : "");
	
	m_pNotify->NoteTerminalMessage( strText.c_str() );
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
void 
CGem::noteRemoteCmd
(
	const CMsgIpc::RemoteCmd_e			cmd,			///< remote command enum
	const StringList_T&					slParams		///< vector list of string params
	)
{
	trace(TRACEFLW,"...");
	
	M_pProgCtl->clearStatus();
	
	std::string		strPath;
	
	switch(cmd)
	{
	case CMsgIpc::PPSelect:
                {
			GEMStatus status;
			std::string	strRecipe;
			
			status = readRecipe( slParams[1].c_str(), strRecipe );
			
			if(status == GEM_GOOD)
			{
				
				noteProgramLoad(strRecipe.c_str());
				status = doLoad( strRecipe.c_str() ); // call doLoad to do the actual program loading
				
				if (status == GEM_GOOD)
				{
					if(GemSetVar(GemPPExecName, S2_A, slParams[1].c_str(), (SDRLENGTH) slParams[1].size()) < 0)
					{	
						trace(TRACEERR, "GemSetVar(GemPPExecName...) fail");
						status = GEM_IPCERROR;
					}
				}
			}
		}
		break;
		
	case CMsgIpc::Unload:
		doUnload();
		break;
		
	case CMsgIpc::Start:
		doStart();
		break;
		
	case CMsgIpc::Abort_load:
                noteProgramLoadAbort();
		doAbort();
		break;
		
	case CMsgIpc::Local:
		doLocal();
		break;
		
	case CMsgIpc::RestartTester:
		doRestartTester(const_cast<char*>("-gemargs \"-n\""));
		break;
		
	case CMsgIpc::Shutdown:
		doRestartTester(const_cast<char*>("-k"));
		break;
		
	case CMsgIpc::Pause:
		doPause();
		m_tsem.pause();
		break;
		
	case CMsgIpc::Resume:
		doResume();
		break;
		
	case CMsgIpc::Start_lot:
		doStart_lot( slParams.empty() ? NULL : slParams[1].c_str() );
		break;
		
	case CMsgIpc::Reset:
		doReset();
		break;
		
	default:
		break;
	}
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
bool 
CGem::startGWGEM
(
	const char *		pcPath
	)
{
	int					iStatus;
	
	trace(TRACEFLW, "%s", pcPath);
	
	iStatus = GemStartSecs(const_cast <char *> (pcPath) );
	if(iStatus !=  SECS_NOERR)
	{
		trace(TRACEFTL,"GemStartSecs failure %d, %s", iStatus, pcPath);
		return false;
	}
	else
	{
		char cInitCommState;
		
		trace(TRACEFLW, "GEM started");
		
		m_blSECSRunning = true;
		
		iStatus = GemGetVar( GemInitCommState, S2_U1, &cInitCommState, 1 );
		
		if(iStatus < 0) 
		{
			trace(TRACEFTL,"GemGetVar failure %d", iStatus);
			return -1;
		} 
		else 
		{
			if(cInitCommState != 0) 
			{
				trace(TRACEFLW, "GemEnable");
				GemEnable();
			} 
			else
			{
				trace(TRACEFLW, "GemDisable");
				GemDisable();
			}
		}
	}
	
	return true;
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
bool 
CGem::stopGWGEM
(
	const char *		pcPath
	)
{
	trace(TRACEFLW,"...");
	bool blOk = true;
	if(GemStopSecs( const_cast <char *> (pcPath) ) != SECS_NOERR)
	{
		trace(TRACEFTL,"GemStopSecs failure");
		blOk = false;
	}
	m_blSECSRunning = false;
	
	return blOk;
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
GEMStatus
CGem::checkTesterName
(
	const char *	szTester					///< char ptr to tester name
	)
{
	trace(TRACEFLW,"...");
	
	if( std::string(szTester) == std::string(M_pTester->getName()) )
	{
		return GEM_GOOD;
	}
	else
	{
		return GEM_BADTESTER;
	}
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
GEMStatus
CGem::GetRecipeList
(
	StringList_T&	recipeList					///< reference to vector list of strings
	)
{
	trace(TRACEFLW,"...");
	
	int				iCnt;
	UTOC			utoc;
	
	iCnt = GemPPOpenDir( 'R', 0 );
	
	if(iCnt < 0)
	{
		trace(TRACEERR, "GemPPOpenDir failure");
		return GEM_APIERROR;
	}
	
	for(int ii = 0; ii < iCnt; ii++)
	{
		GemPPReadDir( &utoc );
		recipeList.push_back( std::string( reinterpret_cast<char *>(utoc.name) ) );
	}
	
	GemPPCloseDir();
	
	return GEM_GOOD;
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
GEMStatus 
CGem::UploadRecipe
(
	const char *	pcPPID						///< char ptr to ppid
	)
{
	trace(TRACEFLW, "%s", pcPPID);
	
	char 			cBuf[GemSZPPID];
	
	strcpy(cBuf, pcPPID);
	
	int iOk = GemUFPPSend(cBuf);
	
	if(iOk != S_GOOD)
	{
		trace(TRACEERR, "GemUFPPSend fail %d",iOk);
		return GEM_APIERROR;
	}
	else
	{
		const char * szCmd = "UploadRecipe";
		if(GemSetVar(GemPreviousCommand, S2_A, szCmd, (SDRLENGTH) strlen(szCmd)) < 0)
		{	
			trace(TRACEERR, "GemSetVar(GemPreviousCommand...) fail");
		}
		return GEM_GOOD;
	}
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
GEMStatus
CGem::DownloadRecipe
(
	const char *	pcPPID						///< char ptr to ppid
	)
{
	trace(TRACEFLW,"...");
	
	char 			cBuf[GemSZPPID];
	
	strcpy(cBuf, pcPPID);
	
	int iOk = GemUFPPLoad(cBuf);
	
	if(iOk != S_GOOD)
	{
		trace(TRACEERR, "GemUFPPLoad fail %d",iOk);
		return GEM_APIERROR;
	}
	else
	{
		const char * szCmd = "DownloadRecipe";
		if(GemSetVar(GemPreviousCommand, S2_A, szCmd, (SDRLENGTH) strlen(szCmd)) < 0)
		{	
			trace(TRACEERR, "GemSetVar(GemPreviousCommand...) fail");
		}
		return GEM_GOOD;
	}
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
GEMStatus
CGem::CreateRecipe
(
	const char *	pcPPID,						///< char ptr to ppid
	const char *	pcPPBody					///< char ptr to pp body
	)
{
	trace(TRACEFLW, "%s %s", pcPPID, pcPPBody);
	
	GEMStatus		status;
	int				iHandle;
	
	status = GEM_APIERROR;
	iHandle = GemPPCreate( 'R', const_cast <char *>(pcPPID) );
	
	if(iHandle < 0)
	{
		trace(TRACEERR, "GemPPCreate fail %d", iHandle);
	}
	else
	{
		int iNew = GemPPNew( iHandle );
		
		if(iNew < 0)
		{
			trace(TRACEERR, "GemPPNew fail %d", iNew);
			GemPPCancel( iHandle );
		}
		else if(iNew == 0)
		{
			trace(TRACEEVT, "%s Already exists", pcPPID);
			GemPPCancel( iHandle );
		}
		else
		{
			status = writeRecipe( pcPPID, pcPPBody );
			
			const char * szCmd = "CreateRecipe";
			if(GemSetVar(GemPreviousCommand, S2_A, szCmd, (SDRLENGTH) strlen(szCmd)) < 0)
			{	
				trace(TRACEERR, "GemSetVar(GemPreviousCommand...) fail");
			}
			
			if (status == GEM_GOOD)
			{
				if( GemNotePPChg( pcPPID, GemPPCREATE ) )
				{
					trace(TRACEERR, "GemNotePPChg fail");
				}
			}
			else
			{
				trace(TRACEFLW, "Failed to create PPID '%s'", pcPPID);
				
				// remove the PPID from the working TOC
				deleteRecipe(pcPPID);
			}
			
			if(GemPPClose( iHandle ) < 0)
			{
				trace(TRACEERR, "GemPPClose fail");   
			}
		}
	}
	
	return status;
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
GEMStatus
CGem::DeleteRecipe
(
	const char *	pcPPID						///< char ptr to ppid
	)
{
	trace(TRACEFLW, "%s", pcPPID);
	
	GEMStatus		status = GEM_APIERROR;
	
	int iHandle = GemPPProtect( 'R', const_cast <char *>(pcPPID) );
	
	if(iHandle < 0)
	{
		trace(TRACEERR, "GemPPProtect fail");
	}
	else
	{
		status = deleteRecipe( pcPPID ); // remove the recipe from PPDIR
		
		if (status == GEM_GOOD) // successful
		{
			if (GemPPPurge( iHandle ) < 0)  // remove the PPID from TOC
			{ // failed
				trace(TRACEERR, "GemPPPurge fail");
				status = GEM_APIERROR;
			}
			else
			{ // succeeded
				const char * szCmd = "DeleteRecipe";
				if(GemSetVar(GemPreviousCommand, S2_A, szCmd, (SDRLENGTH) strlen(szCmd)) < 0)
				{	
					trace(TRACEERR, "GemSetVar(GemPreviousCommand...) fail");
				}
				if( GemNotePPChg( pcPPID, GemPPDELETE ) )
				{
					trace(TRACEERR, "GemNotePPChg fail");
				}
			}
		}
		else
		{
			trace(TRACEERR, "deleteRecipe fail");
		}
		
		
		if(GemPPClose( iHandle ) < 0)
		{
			trace(TRACEERR, "GemPPClose fail");   
		}
	}
	
	return status;
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
GEMStatus
CGem::LoadRecipe
(
	const char *	pcPPID						///< char ptr to ppid
	)
{
	trace(TRACEFLW, "%s", pcPPID);
	
	GEMStatus		status;
	int				iHandle;
	
	status = GEM_APIERROR;
	iHandle = GemPPCreate( 'R', const_cast <char *>(pcPPID) );
	
	if(iHandle < 0)
	{
		trace(TRACEERR, "GemPPCreate fail %d", iHandle);
	}
	else
	{
		int iNew = GemPPNew( iHandle );
		
		if(iNew < 0)
		{
			trace(TRACEERR, "GemPPNew fail %d", iNew);
			GemPPCancel( iHandle );
		}
		else if(iNew == 0)
		{
			trace(TRACEEVT, "%s exists", pcPPID);
			
			/** \todo 
			* do evxa load here
			* will need to GemPPClose() when processing is complete
			*/
			std::string strRecipe;
			
			status = readRecipe( pcPPID, strRecipe );
			
			if(status == GEM_GOOD)
			{   
				
        			noteProgramLoad(strRecipe.c_str());
       				status = doLoad( strRecipe.c_str() ); 
				if (status != GEM_GOOD)
				{    			      
					trace(TRACEERR, "noteProgramLoad() failed");
				}
				else  // success
				{
					const char * szCmd = "PPSelect";
					if(GemSetVar(GemPreviousCommand, S2_A, szCmd, (SDRLENGTH) strlen(szCmd)) < 0)
					{	
						trace(TRACEERR, "GemSetVar(GemPreviousCommand...) fail");
					}
					if(GemSetVar(GemPPExecName, S2_A, pcPPID, (SDRLENGTH) strlen(pcPPID)) < 0)
					{	
						trace(TRACEERR, "GemSetVar(GemPPExecName...) fail");
						status = GEM_IPCERROR;
					}
				}
			}
			else
			{
				trace(TRACEERR, "readRecipe() failed");
			}
			
			if (GemPPClose( iHandle ) != 0)
			{
				trace(TRACEERR, "GemPPClose() failed");
			}	
		}
		else
		{
			trace(TRACEERR, "%s Does not exist", pcPPID);   
			GemPPCancel( iHandle );
		}  
	}
	
	return status;
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
GEMStatus
CGem::SelectRecipe
(
	const char *	pcPPID,			        ///< char ptr to ppid
	std::string&	strPath	               		///< ref to string for path
	)
{
	trace(TRACEFLW, "%s", pcPPID);
	
	GEMStatus		status;
	int	       		iHandle;
	
	status = GEM_APIERROR;
	iHandle = GemPPCreate( 'R', const_cast <char *>(pcPPID) );
	
	if(iHandle < 0)
	{
		trace(TRACEERR, "GemPPCreate fail %d", iHandle);
	}
	else
	{
		int iNew = GemPPNew( iHandle );
		
		if(iNew < 0)
		{
			trace(TRACEERR, "GemPPNew fail %d", iNew);
			GemPPCancel( iHandle );
		}
		else if(iNew == 0)
		{
			trace(TRACEEVT, "%s exists", pcPPID);
			
			status = readRecipe( pcPPID, strPath );
			const char * szCmd = "SelectRecipe";
			if(GemSetVar(GemPreviousCommand, S2_A, szCmd, (SDRLENGTH) strlen(szCmd)) < 0)
			{	
				trace(TRACEERR, "GemSetVar(GemPreviousCommand...) fail");
			}
			
			if (status != GEM_GOOD)
			{
				trace(TRACEERR, "readRecipe() failed");
			}
			
			if (GemPPClose( iHandle ) != 0)
			{
				trace(TRACEERR, "GemPPClose() failed");
			}
		}
		else
		{
			trace(TRACEERR, "%s Does not exist", pcPPID);
			GemPPCancel( iHandle );
		}
	}
	
	return status;
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
GEMStatus
CGem::OpenRecipe
(
	const char *	pcPPID,						///< char ptr to ppid
	std::string&	strPath						///< ref to string for path
	)
{
	trace(TRACEFLW, "%s", pcPPID);
	
	GEMStatus		status;
	int				iHandle;
	
	status = GEM_APIERROR;
	iHandle = GemPPCreate( 'R', const_cast <char *>(pcPPID) );
	
	if(iHandle < 0)
	{
		trace(TRACEERR, "GemPPCreate fail %d", iHandle);
	}
	else
	{
		int iNew = GemPPNew( iHandle );
		
		if(iNew < 0)
		{
			trace(TRACEERR, "GemPPNew fail %d", iNew);
			GemPPCancel( iHandle );
		}
		else if(iNew == 0)
		{
			trace(TRACEEVT, "%s exists", pcPPID);
			
			if( getRecipeName( pcPPID, strPath ) )
			{
				status = GEM_GOOD;
				const char * szCmd = "OpenRecipe";
				if(GemSetVar(GemPreviousCommand, S2_A, szCmd, (SDRLENGTH) strlen(szCmd)) < 0)
				{	
					trace(TRACEERR, "GemSetVar(GemPreviousCommand...) fail");
				}
				m_ppData.iHandle = iHandle;
				m_ppData.strPPID = pcPPID;
			}
		}
		else
		{
			trace(TRACEERR, "%s Does not exist", pcPPID);
			GemPPCancel( iHandle );
		}
	}
	
	return status;
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
GEMStatus
CGem::CloseRecipe
(
	const char *	pcPPID						///< char ptr to ppid
	)
{
	trace(TRACEFLW, "Attempting to close '%s'", pcPPID);
	
	GEMStatus		status = GEM_APIERROR;
	
	if( m_ppData.strPPID == std::string(pcPPID) )
	{
		int iOk = GemPPClose( m_ppData.iHandle );
		
		m_ppData.iHandle = 0;
		m_ppData.strPPID = "";
		
		if(iOk < 0)
		{
			trace(TRACEERR, "Failed: GemPPClose() fail");
		}
		else
		{
			status = GEM_GOOD;
			const char * szCmd = "CloseRecipe";
			if(GemSetVar(GemPreviousCommand, S2_A, szCmd, (SDRLENGTH) strlen(szCmd)) < 0)
			{	
				trace(TRACEERR, "GemSetVar(GemPreviousCommand...) fail");
			}
			trace(TRACEFLW, "Succeeded");
			// Notify PPChange event
			if( GemNotePPChg( pcPPID, GemPPCHANGE ) )
			{
				trace(TRACEERR, "GemNotePPChg fail");
			}
		}
	}
	else
		trace(TRACEERR, "Failed: Attempted to close unopened PPID");
	
	return status;
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
GEMStatus
CGem::SendMsgToHost	
(
	const char *	pcMessage					///< char * ptr to c string
	)
{
	trace(TRACEFLW, "%s", pcMessage);
	
	int iOk = GemTerminalReq( 0, const_cast <char *>(pcMessage), strlen(pcMessage));
	
	if(iOk != S_POLL)
	{
		trace(TRACEERR, "GemTerminalReq fail");
		return GEM_APIERROR;
	}
	else
	{
		return GEM_GOOD;
	}
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
GEMStatus
CGem::AckMsgReceived
(
	void
	)
{
	trace(TRACEFLW,"...");
	
	if( RaiseGemEvent(S10Ack) )
	{
		return GEM_APIERROR;
	}
	else
	{
		return GEM_GOOD;
	}
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
GEMStatus
CGem::GetLinkState
(
	int&				istate
	)
{
	trace(TRACEFLW,"...");
	
	GEMStatus			s;
	Uint8_T				u8State;
	
	s = getGemVar( GemLinkState, S2_U1, &u8State );
	istate = u8State;
	
	return s; 
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
GEMStatus
CGem::GetDefaultLinkState
(
	int&				istate
	)
{
	trace(TRACEFLW,"...");
	
	GEMStatus			s;
	Uint8_T				u8State;
	
	s = getGemVar( GemInitCommState, S2_U1, &u8State );
	istate = u8State;
	
	return s; 
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
GEMStatus
CGem::GetControlState
(
	int&				istate
	)
{
	trace(TRACEFLW,"...");
	
	GEMStatus			s;
	Uint8_T				u8State;
	
	s = getGemVar( GemControlState, S2_U1, &u8State );
	istate = u8State;
	
	return s; 
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
GEMStatus 
CGem::GetDefaultControlState
(
	int&				istate
	)
{
	trace(TRACEFLW,"...");
	
	GEMStatus			s;
	Uint8_T				u8State;
	
	
	s = getGemVar( GemInitControlState, S2_U1, &u8State );
	
	if( s == GEM_GOOD )
	{
		if(u8State == 1 )
		{
			s = getGemVar( GemOfflineSubstate, S2_U1, &u8State );
		}
		else
		{
			s = getGemVar( GemOnlineSubstate, S2_U1, &u8State );
		}
		
		istate = u8State;
	}
	
	return s; 
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
GEMStatus
CGem::GetSpoolState
(
	int&				istate
	)
{
	trace(TRACEFLW,"...");
	
	GEMStatus			s;
	Uint8_T				u8State;
	
	s = getGemVar( GemSpoolState, S2_U1, &u8State );
	istate = u8State;
	
	return s; 
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
GEMStatus
CGem::SetLinkState
(
	bool				blEnabled					///< bool true=enabled false=disabled
	)
{
	trace(TRACEFLW, "%d",blEnabled);
	
	int iOk;
	
	iOk = blEnabled ? GemEnable() : GemDisable() ;
	
	const char * szCmd = "SetLinkState";
	if(GemSetVar(GemPreviousCommand, S2_A, szCmd, (SDRLENGTH) strlen(szCmd)) < 0)
	{	
		trace(TRACEERR, "GemSetVar(GemPreviousCommand...) fail");
	}
	return iOk == 0 ? GEM_GOOD : GEM_APIERROR;
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
GEMStatus
CGem::SetDefaultLinkState
(
	bool				blEnabled					///< bool true=enabled false=disabled
	)
{
	trace(TRACEFLW, "%d",blEnabled);
	
	Uint8_T				u8State = blEnabled ? 1 : 0 ;
	
	if(GemSetVar(GemInitCommState, S2_U1, &u8State, (SDRLENGTH)1) == 0)
	{
		trace(TRACEERR, "GemSetVar fail");
		
		return GEM_APIERROR;
	}
	
	const char * szCmd = "SetDefaultLinkState";
	if(GemSetVar(GemPreviousCommand, S2_A, szCmd, (SDRLENGTH) strlen(szCmd)) < 0)
	{	
		trace(TRACEERR, "GemSetVar(GemPreviousCommand...) fail");
	}
	return GEM_GOOD;
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
GEMStatus
CGem::SetControlState
(
	OnlineState_T	state					///< set online or offline
	)
{
	trace(TRACEFLW, "%d",state);
	
	int iOk;
	
	iOk = state == online ? GemGoAOnline() : GemGoEOffline() ;
	
	const char * szCmd = "SetControlState";
	if(GemSetVar(GemPreviousCommand, S2_A, szCmd, (SDRLENGTH) strlen(szCmd)) < 0)
	{	
		trace(TRACEERR, "GemSetVar(GemPreviousCommand...) fail");
	}
	return iOk == 0 ? GEM_GOOD : GEM_APIERROR;
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
GEMStatus
CGem::SetControlState
(
	OnlineSubState_T state					///< set local or remote
	)
{
	trace(TRACEFLW, "%d",state);
	
	int iOk;
	
	iOk = state == Sub_onlineLocal ? GemGoLocal() : GemGoRemote();
	
	const char * szCmd = "SetControlState";
	if(GemSetVar(GemPreviousCommand, S2_A, szCmd, (SDRLENGTH) strlen(szCmd)) < 0)
	{	
		trace(TRACEERR, "GemSetVar(GemPreviousCommand...) fail");
	}
	return iOk == 0 ? GEM_GOOD : GEM_APIERROR;
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
GEMStatus
CGem::SetDefaultControlState	
(
	ControlState_T	state					///< set default state (1-5)
	)
{
	trace(TRACEFLW, "%d",state);
	
	GEMStatus		ret = GEM_GOOD;
	Uint8_T			u8State;
	
	if(state < onlineLocal)
	{
		u8State = 1;
		
		if(GemSetVar( GemInitControlState, S2_U1, &u8State, (SDRLENGTH)1) == 0)
		{
			trace(TRACEERR, "GemSetVar fail");
			ret = GEM_APIERROR;
		}
		else 
		{
			u8State = state;	
			
			if(GemSetVar( GemOfflineSubstate, S2_U1, &u8State, (SDRLENGTH)1) == 0)
			{
				trace(TRACEERR, "GemSetVar fail");
				ret = GEM_APIERROR;
			}
		}
		
		
	}
	else
	{
		u8State = 2;
		
		if(GemSetVar( GemInitControlState, S2_U1, &u8State, (SDRLENGTH)1) == 0)
		{
			trace(TRACEERR, "GemSetVar fail");
			ret = GEM_APIERROR;
		}
		else 
		{
			u8State = state;	
			
			if(GemSetVar( GemOnlineSubstate, S2_U1, &u8State, (SDRLENGTH)1) == 0)
			{
				trace(TRACEERR, "GemSetVar fail");
				ret = GEM_APIERROR;
			}
		}
	}
	
	const char * szCmd = "SetDefaultControlState";
	if(GemSetVar(GemPreviousCommand, S2_A, szCmd, (SDRLENGTH) strlen(szCmd)) < 0)
	{	
		trace(TRACEERR, "GemSetVar(GemPreviousCommand...) fail");
	}
	return ret;
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
void 
CGem::reportTSEMChange
(
	int					iOld,
	int					iNew,
	int					iEvent
	)
{
	trace(TRACEFLW,"...");
	
	Uint8_T				u8State;
	
	u8State = iOld;
	if(GemSetVar(GemPreviousProcessState, S2_U1, &u8State, (SDRLENGTH)1) == 0)
	{
		trace(TRACEERR, "GemSetVar fail");
	}
	
	u8State = iNew;
	if(GemSetVar(GemProcessState, S2_U1, &u8State, (SDRLENGTH)1) == 0)
	{
		trace(TRACEERR, "GemSetVar fail");
	}
	
	RaiseGemEvent(iEvent);
	RaiseGemEvent(ProcessStateChange);
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
void 
CGem::handleRestart
(
	void
	)
{
	trace(TRACEFLW,"...");
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
CGem::evxaNotify::evxaNotify
(
	CGem *					pGem,
	TestheadConnection *	pTesthead
	)
	: 
StateNotification(*pTesthead), 
m_pGem(pGem)
{
	
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
void 
CGem::evxaNotify::programChange
(
	const EVX_PROGRAM_STATE	state, 
	const char *   /* szMsg */
	)
{
	trace(TRACEFLW,"...");
	
	switch(state)
	{
	default: 
		trace(TRACEWNG, "unknown %d ",state);
		break; 
	case EVX_PROGRAM_LOADING: 
		trace(TRACEEVT, "EVX_PROGRAM_LOADING");
		m_pGem->m_tsem.PPSelect();
		break; 
	case EVX_PROGRAM_LOADED: 
		trace(TRACEEVT, "EVX_PROGRAM_LOADED");
		m_pGem->m_tsem.setupDone();
		break; 
	case EVX_PROGRAM_SAVING: 
		trace(TRACEEVT, "EVX_PROGRAM_SAVING");
		break; 
	case EVX_PROGRAM_SAVED: 
		trace(TRACEEVT, "EVX_PROGRAM_SAVED");
		break; 
	case EVX_PROGRAM_UNLOADING: 
		trace(TRACEEVT, "EVX_PROGRAM_UNLOADING");
                // If we're in LOT TEST mode and the program is unloaded,
                // we can safely assume that the lot test is now ended
                if( m_pGem->m_tsem.GetState().StateNum() == ltxTSEMState::tsemLotTest )
                {
                        trace(TRACEEVT, "detected program unload in lot context");
                        lotChange(EVX_LOT_END, ""); // should we call CGem::evxaNotify::lotChange() ?
                        //m_pGem->m_tsem.endLot("");
                }
		m_pGem->m_tsem.unload();
		break; 
	case EVX_PROGRAM_UNLOADED: 
		trace(TRACEEVT, "EVX_PROGRAM_UNLOADED");
		if(GemSetVar(GemPPExecName, S2_A, "", (SDRLENGTH) 0) < 0)
		{	
			trace(TRACEERR, "GemSetVar(GemPPExecName...) fail");
		}
		m_pGem->m_tsem.unloaded();
		break; 
	case EVX_PROGRAM_START:
		trace(TRACEEVT, "EVX_PROGRAM_START");
		
		if( m_pGem->m_tsem.GetState().StateNum() == ltxTSEMState::tsemLotTest )
		{
			trace(TRACEEVT, "detected start die in lot context");
		}
		else
		{
			trace(TRACEEVT, "detected start die");
			m_pGem->m_tsem.start();
		}
		
		if( RaiseGemEvent(StartOfDie) )
		{
			trace(TRACEERR, "RaiseGemEvent fail");
		}
		break; 
	case EVX_PROGRAM_RESET: 
		trace(TRACEEVT, "EVX_PROGRAM_RESET");
		m_pGem->m_tsem.reset();
		break; 
	case EVX_PROGRAM_RESET_DONE: 
		trace(TRACEEVT, "EVX_PROGRAM_RESET_DONE");
		if( m_pGem->m_tsem.GetState().StateNum() == ltxTSEMState::tsemResetting )
		{
			m_pGem->m_tsem.resetDone();
		}
		else
		{
			trace(TRACEEVT, "detected internal reset");
			m_pGem->m_tsem.reset();
			m_pGem->m_tsem.resetDone();
		}
		break; 
	case EVX_PROGRAM_PATLOADING:
		trace(TRACEEVT, "EVX_PROGRAM_PATLOADING");
		break;
	case EVX_PROGRAM_CALFILE_LOAD: 
		trace(TRACEEVT, "EVX_PROGRAM_CALFILE_LOAD");
		break; 
	case EVX_PROGRAM_RESOLVING:
		trace(TRACEEVT, "EVX_PROGRAM_RESOLVING");
		break; 
	case EVX_PROGRAM_READY:
		trace(TRACEEVT, "EVX_PROGRAM_READY");
		break; 
	case EVX_PROGRAM_RUNNING:
		trace(TRACEEVT, "EVX_PROGRAM_RUNNING");
		break; 
	case EVX_USER_DEFINED:
		trace(TRACEEVT, "EVX_USER_DEFINED");
		break; 
	case EVX_ENVISION_DLOG_CHANGE:
		trace(TRACEEVT, "EVX_ENVISION_DLOG_CHANGE");
		break; 
	case EVX_PROGRAM_LOAD_CONT:
		trace(TRACEEVT, "EVX_PROGRAM_LOAD_CONT");
		break;
	case EVX_PROGRAM_ON_DEMAND_CONT:
		trace(TRACEEVT, "EVX_PROGRAM_ON_DEMAND_CONT");
		break;
	case EVX_PROGRAM_ON_LOAD_CONT:
		trace(TRACEEVT, "EVX_PROGRAM_ON_LOAD_CONT");
		break;
	case EVX_PROGRAM_SAVE_CONT:
		trace(TRACEEVT, "EVX_PROGRAM_SAVE_CONT");
		break;
	case EVX_PROGRAM_OVERLAY_CONT:
		trace(TRACEEVT, "EVX_PROGRAM_OVERLAY_CONT");
		break;
	}
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
void 
CGem::evxaNotify::programRunDone
(
	const int				,
	int				      [],
	int				      [],
	int				      [],
	int				      [],
	int				      [],
	unsigned long  
	)
{
        bool valid_die_end = true;
	trace(TRACEFLW,"...");
	if( m_pGem->m_tsem.GetState().StateNum() == ltxTSEMState::tsemLotTest )
	{
		trace(TRACEEVT, "detected end die in lot context");
	}
	else if ( m_pGem->m_tsem.GetState().StateNum() == ltxTSEMState::tsemDieTest )
	{
		trace(TRACEEVT, "detected end die");
		m_pGem->m_tsem.diceDoneAck();
	}
        else
        {
                valid_die_end = false;
                trace(TRACEEVT, "dectected ProgramRunDone when not in Executing state");
        }
	
        if ( valid_die_end )
        {
                if( RaiseGemEvent(EndOfDie) )
                {       
                        trace(TRACEERR, "RaiseGemEvent fail");
                }
        }
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
void 
CGem::evxaNotify::dlogChange
(
	const EVX_DLOG_STATE	/*state*/
	)
{
	trace(TRACEFLW,"...");
	
}


//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
void 
CGem::evxaNotify::restartTester
(
	void
	)
{
	trace(TRACEFLW,"...");
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
void 
CGem::evxaNotify::tcBooting
(
	void
	)
{
	trace(TRACEFLW,"...");
	
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
void 
CGem::evxaNotify::testerReady
(
	void
	)
{
	trace(TRACEFLW,"...");
	
	//m_pGem->m_tsem.restartTester();
	m_pGem->m_tsem.initComplete();
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
void 
CGem::evxaNotify::waferChange
(
        const EVX_WAFER_STATE wafer_state,
	const char *wafer_id
	)
{
        switch (wafer_state)
        {
        case EVX_WAFER_START:
                {
                        trace(TRACEFLW, "Start of wafer: wafer id = %s", wafer_id ? wafer_id : "");
                        if( RaiseGemEvent(StartOfWafer) )
                        {
                                trace(TRACEERR, "RaiseGemEvent fail");
                        }
                        break;
                }
        case EVX_WAFER_END:
                {
                        trace(TRACEFLW, "End of wafer: wafer id = %s", wafer_id ? wafer_id : "");
                        if( RaiseGemEvent(EndOfWafer) )
                        {
                                trace(TRACEERR, "RaiseGemEvent fail");
                        }
                        break;
                }

        default:
                trace(TRACEERR, "Unknown wafer state: %d", wafer_state);
        }

} 


//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
void
CGem::evxaNotify::lotChange
(
        const EVX_LOT_STATE lot_state,
	const char *lot_id
	)
{
        switch (lot_state)
        {
        case EVX_LOT_START:
             {
                trace(TRACEFLW, "Start of lot: lot id = %s", lot_id ? lot_id : "");
                if( RaiseGemEvent(LotStart) )
                {
                        trace(TRACEERR, "RaiseGemEvent fail");
                }
                m_pGem->m_tsem.startLot();
                break;
             }
        case EVX_LOT_END:
             {	
                trace(TRACEFLW, "End of lot: lot id = %s", lot_id ? lot_id : "");
                if( RaiseGemEvent(LotComplete) )
                {
                        trace(TRACEERR, "RaiseGemEvent fail");
                }
                m_pGem->m_tsem.endLot();
                break;
             }
        default:
                trace(TRACEERR, "Unknown lot id: %d", lot_state);
        }
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
void 
CGem::evxaNotify::alarmChange
(
        const EVX_ALARM_STATE   eState,
	const ALARM_TYPE	eAlarm,		/* alarmType */
	const long		 /*lTime*/, 	/* timeOccurred */
	const char *		szDesc          /* description */
	)
{ 
       int iId;
       int iRet;
       char alarmDesc[MAX_ALARM_TEXT] = ""; // short description of the alarm

       switch (eState)
        {
        case EVX_ALARM_SET:
                {
                        trace(TRACEFLW,"Alarm set");
	
                        if( m_pGem->m_alarms.empty() )
                        {
                                m_pGem->m_tsem.alarm();
                        }
                        m_pGem->m_alarms.insert( eAlarm );
	
                        iId = m_alarmTab[eAlarm < MAX_TYPE ? eAlarm : 0].iGemAlarm;
	
                        if(iId)
                        {
                                if(szDesc)
                                        strncpy(alarmDesc, szDesc, (strlen(szDesc) > MAX_ALARM_TEXT) ? MAX_ALARM_TEXT-1 : strlen(szDesc));   
                                else
                                        sprintf(alarmDesc, "%s occurred", get_alarm_description(eAlarm));
		
                                if(GemSetVar(AlarmText, S2_A, alarmDesc, (SDRLENGTH) strlen(alarmDesc)) == 0)
                                {
                                        trace(TRACEERR, "GemSetVar fail:AlarmText");
                                }

                                iRet = GemNoteAlarm(iId, 1);
		
                                if(iRet)
                                {
                                        trace(TRACEERR, "GemNoteAlarm failure, %d", iRet);
                                }		
                        }
                }
                break;

        case EVX_ALARM_CLEAR:
                {
                        trace(TRACEFLW,"Alarm cleared");
	
                        m_pGem->m_alarms.erase( eAlarm );
                        if( m_pGem->m_alarms.empty() )
                        {
                                m_pGem->m_tsem.alarmsClear();
                        }
                        iId = m_alarmTab[eAlarm < MAX_TYPE ? eAlarm : 0].iGemAlarm;
	
                        if(iId)
                        {
                                if(szDesc)  
                                        strncpy(alarmDesc, szDesc, strlen(szDesc) > MAX_ALARM_TEXT ? MAX_ALARM_TEXT-1 : strlen(szDesc));   
                                else
                                        sprintf(alarmDesc, "%s cleared", get_alarm_description(eAlarm));
		
                                if(GemSetVar(AlarmText, S2_A, alarmDesc, (SDRLENGTH) strlen(alarmDesc)) == 0)
                                {
                                        trace(TRACEERR, "GemSetVar fail:AlarmText");
                                }
                
                                iRet = GemNoteAlarm(iId, 0);
		
                                if(iRet)
                                {
                                        trace(TRACEERR, "GemNoteAlarm failure, %d", iRet);
                                }
                        }
                }
                break;

        default:
                trace(TRACEERR, "Unknown alarm state: %d", eState);
        }
}


//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
void 
CGem::evxaNotify::testerStateChange
(
	const EVX_TESTER_STATE eState
	)
{
        switch (eState)
        {
        case EVX_TESTER_PAUSED:
             {
                trace(TRACEFLW,"Tester is paused");
                m_pGem->m_tsem.paused();
                break;
             }
        case EVX_TESTER_RESUMED:
             {
                trace(TRACEFLW,"Tester is resumed");
                m_pGem->m_tsem.resume();
                break;
             }
        default:
                trace(TRACEERR, "Unknown tester state: %d", eState);
        }
}

//////////////////////////////////////////////////////////////////////
//
//			T H E   E N D
//
//////////////////////////////////////////////////////////////////////
