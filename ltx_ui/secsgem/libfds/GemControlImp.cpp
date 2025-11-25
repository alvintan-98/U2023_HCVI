/** \file
 **************************************************************************************************
 *
 * ABSTRACT:		
 *
 * FILE NAME:		$Workfile: log.h $
 *
 * FILE VERSION:	$Revision: 1.2 $  $Date: 2004/09/24 14:14:39 $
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

// Program includes
#include "fdstypes.h"
#include "gemtypes.h"
#include "trace.h"
#include "GemControlImp.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

GemControlImp::GemControlImp
( 
	CIpc::IpcRole		role, 
	const char *		szTester,
	CClientIf *	        pClient 
)
:
	CIpc("fusionCtl", role),
	m_pClient(pClient)
{
    if (role == ipcClient)
	m_status = (CIpc::getState() == ipcConnected) ? GEM_GOOD : GEM_IPCERROR;
    else // role == ipcServer
	m_status = (CIpc::getState() == ipcListen) ? GEM_GOOD : GEM_IPCERROR;
	
    if(m_status == GEM_GOOD && szTester)
    {
	checkTesterName( szTester );
    }
}

GemControlImp::~GemControlImp()
{

}

//////////////////////////////////////////////////////////////////////
/// Process received message stream
///
/// \return		GEMStatus
//////////////////////////////////////////////////////////////////////
bool 
GemControlImp::process
(
	void
)
{
	trace(TRACEFLW, "...");

	int				ii;
	GEMStatus		status;
	std::string		sIn;
	std::string		sOut;
	StringList_T	sl;
	IpcMsg			ipcMsg;
	bool			blOk;

	blOk = recvMsg(ipcMsg);
	if( blOk )
	{
		switch ( ipcMsg.getTag() )
		{
			case CtlConnect:
				trace(TRACEEVT, "CtlConnect");
				getStringParam( ipcMsg, sIn );
				sendResp( m_pClient->checkTesterName( sIn.c_str() ) );
				break;

			case CtlResponse:
				trace(TRACEERR, "not expecting msg CtlResponse");
				break;

			case CtlGetRecipeList:
				trace(TRACEEVT, "CtlGetRecipeList");
				status = m_pClient->GetRecipeList( sl );
				sendRespStringList( status, sl );
				break;

			case CtlUploadRecipe:
				trace(TRACEEVT, "CtlUploadRecipe");
				getStringParam( ipcMsg, sIn );
				sendResp( m_pClient->UploadRecipe( sIn.c_str() ) );
				break;

			case CtlDownloadRecipe:
				trace(TRACEEVT, "CtlDownloadRecipe");
				getStringParam( ipcMsg, sIn );
				sendResp( m_pClient->DownloadRecipe( sIn.c_str() ) );
				break;

			case CtlCreateRecipe:
				trace(TRACEEVT, "CtlCreateRecipe");
				getStringListParam( ipcMsg, sl );
				sendResp( m_pClient->CreateRecipe( sl[0].c_str(), sl[1].c_str() ) );
				break;

			case CtlDeleteRecipe:
				trace(TRACEEVT, "CtlDeleteRecipe");
				getStringParam( ipcMsg, sIn );
				sendResp( m_pClient->DeleteRecipe( sIn.c_str() ) );
				break;

			case CtlLoadRecipe:
				trace(TRACEEVT, "CtlLoadRecipe");
				getStringParam( ipcMsg, sIn );
				sendResp( m_pClient->LoadRecipe( sIn.c_str() ) );
				break;

		        case CtlSelectRecipe:
				trace(TRACEEVT, "CtlSelectRecipe");
				getStringParam( ipcMsg, sIn );
				status = m_pClient->SelectRecipe( sIn.c_str(), sOut );
				sendRespString( status, sOut );
				break;

			case CtlOpenRecipe:
				trace(TRACEEVT, "CtlOpenRecipe");
				getStringParam( ipcMsg, sIn );
				status = m_pClient->OpenRecipe( sIn.c_str(), sOut );
				sendRespString( status, sOut );
				break;

			case CtlCloseRecipe:
				trace(TRACEEVT, "CtlCloseRecipe");
				getStringParam( ipcMsg, sIn );
				sendResp( m_pClient->CloseRecipe( sIn.c_str() ) );
				break;

			case CtlSendMsgToHost:
				trace(TRACEEVT, "CtlSendMsgToHost");
				getStringParam( ipcMsg, sIn );
				sendResp( m_pClient->SendMsgToHost( sIn.c_str() ) );
				break;

			case CtlAckMsgReceived:
				trace(TRACEEVT, "CtlAckMsgReceived");
				sendResp( m_pClient->AckMsgReceived() );
				break;

			case CtlGetLinkState:
				trace(TRACEEVT, "CtlGetLinkState");
				status = m_pClient->GetLinkState( ii );
				sendInt( CtlResponse, ii, status );
				break;

			case CtlSetLinkState:
				trace(TRACEEVT, "CtlSetLinkState");
				sendResp( m_pClient->SetLinkState( getIntParam( ipcMsg ) ) );
				break;

			case CtlGetDefaultLinkState:
				trace(TRACEEVT, "CtlGetDefaultLinkState");
				status = m_pClient->GetDefaultLinkState( ii );
				sendInt( CtlResponse, ii, status );
				break;

			case CtlSetDefaultLinkState:
				trace(TRACEEVT, "CtlSetDefaultLinkState");
				sendResp( m_pClient->SetDefaultLinkState( getIntParam( ipcMsg ) ) );
				break;

			case CtlGetControlState:
				trace(TRACEEVT, "CtlGetControlState");
				status = m_pClient->GetControlState( ii );
				sendInt( CtlResponse, ii, status );
				break;

			case CtlSetControlState:
				trace(TRACEEVT, "CtlSetControlState");
				sendResp( m_pClient->SetControlState( static_cast<OnlineState_T>(getIntParam( ipcMsg )) ) );
				break;

			case CtlGetDefaultControlState:
				trace(TRACEEVT, "CtlGetDefaultControlState");
				status = m_pClient->GetDefaultControlState( ii );
				sendInt( CtlResponse, ii, status );
				break;

			case CtlSetDefaultControlState:
				trace(TRACEEVT, "CtlSetDefaultControlState");
				sendResp( m_pClient->SetDefaultControlState( static_cast<ControlState_T> (getIntParam( ipcMsg )) ) );
				break;

			case CtlGetSpoolState:
				trace(TRACEEVT, "CtlGetSpoolState");
				status = m_pClient->GetSpoolState( ii );
				sendInt( CtlResponse, ii, status );
				break;

			case CtlOnlineSubState:
				trace(TRACEEVT, "CtlOnlineSubState");
				sendResp( m_pClient->SetControlState( static_cast<OnlineSubState_T> (getIntParam( ipcMsg )) ) );
				break;

			default:
				trace(TRACEERR, "unexpected msg %s",ipcMsg.getTag());
				break;
		}
	}
	return blOk;
}

//////////////////////////////////////////////////////////////////////
/// Request last status code
///
/// \return		GEMStatus value set from previous api call
//////////////////////////////////////////////////////////////////////
GEMStatus
GemControlImp::GetStatus
(
	void
)
{
	trace(TRACEFLW, "...");
	return m_status;
}

//////////////////////////////////////////////////////////////////////
/// Get a list of ppids from gem librarian
///
/// \return		GEMStatus
//////////////////////////////////////////////////////////////////////
GEMStatus
GemControlImp::GetRecipeList
(
	StringList_T&	recipeList				///< reference to vector list of strings
)
{
	trace(TRACEFLW, "...");

	getStringList( CtlGetRecipeList, recipeList);

	return GetStatus();
}

//////////////////////////////////////////////////////////////////////
/// Request gem upload pp to host
///
/// \return		GEMStatus
//////////////////////////////////////////////////////////////////////
GEMStatus
GemControlImp::UploadRecipe
(
	const char *	pcPPID					///< char ptr to ppid
)
{
	trace(TRACEFLW, "...");

	sendCString( CtlUploadRecipe, pcPPID);
	getBasicResp();
	
	return GetStatus();
}

//////////////////////////////////////////////////////////////////////
/// Request gem download pp from host
///
/// \return		GEMStatus
//////////////////////////////////////////////////////////////////////
GEMStatus
GemControlImp::DownloadRecipe
(
	const char *	pcPPID					///< char ptr to ppid
)
{
	trace(TRACEFLW, "...");

	sendCString( CtlDownloadRecipe, pcPPID);
	getBasicResp();
	
	return GetStatus();
}

//////////////////////////////////////////////////////////////////////
/// Create pp using gem librarian using ppid and body supplied
///
/// \return		GEMStatus
//////////////////////////////////////////////////////////////////////
GEMStatus
GemControlImp::CreateRecipe
(
	char *			pcPPID,					///< char ptr to ppid
	char *			pcPPBody				///< char ptr to pp body
)
{
	trace(TRACEFLW, "...");

	StringList_T	sl;
	
	sl.push_back( std::string(pcPPID) );
	sl.push_back( std::string(pcPPBody) );
	
	sendStringList( CtlCreateRecipe, sl );
	getBasicResp();
	
	return GetStatus();
}

//////////////////////////////////////////////////////////////////////
/// Delete ppid from gem librarian
///
/// \return		GEMStatus
//////////////////////////////////////////////////////////////////////
GEMStatus
GemControlImp::DeleteRecipe
(
	char *		pcPPID						///< char ptr to ppid
)
{
	trace(TRACEFLW, "...");

	sendCString( CtlDeleteRecipe, pcPPID);
	getBasicResp();
	
	return GetStatus();
}

//////////////////////////////////////////////////////////////////////
/// Select  ppid from gem librarian and do Load()
///
/// \return		GEMStatus
//////////////////////////////////////////////////////////////////////
GEMStatus
GemControlImp::LoadRecipe
(
	char *		pcPPID						///< char ptr to ppid
)
{
	trace(TRACEFLW, "...");

	sendCString( CtlLoadRecipe, pcPPID);
	getBasicResp();
	
	return GetStatus();
}

//////////////////////////////////////////////////////////////////////
/// Read a recipe identified ppid from gem librarian
///
/// \return		GEMStatus
//////////////////////////////////////////////////////////////////////
GEMStatus
GemControlImp::SelectRecipe
(
	char *		pcPPID,						///< char ptr to ppid
	std::string&	strPath						///< ref to string for path
)
{
	trace(TRACEFLW, "...");

	sendCString( CtlSelectRecipe, pcPPID );
	bool			blOk;
	IpcMsg			ipcMsg;

	blOk = recvMsg(ipcMsg);
	if( blOk && ipcMsg.getTag() == CtlResponse)
	{
		m_status = static_cast<GEMStatus>(getStringParam( ipcMsg, strPath ));
	}
	else
	{
		m_status = GEM_IPCERROR;
	}

	return GetStatus();
}

//////////////////////////////////////////////////////////////////////
/// Get a lock for update (GemPPCreate) on ppid from gem librarian
///
/// \return		GEMStatus
//////////////////////////////////////////////////////////////////////
GEMStatus
GemControlImp::OpenRecipe
(
	char *		pcPPID,						///< char ptr to ppid
	std::string&	strPath						///< ref to string for path
)
{
	trace(TRACEFLW, "...");

	sendCString( CtlOpenRecipe, pcPPID );

	bool			blOk;
	IpcMsg			ipcMsg;

	blOk = recvMsg(ipcMsg);
	if( blOk && ipcMsg.getTag() == CtlResponse)
	{
		m_status = static_cast<GEMStatus>(getStringParam( ipcMsg, strPath ));
	}
	else
	{
		m_status = GEM_IPCERROR;
	}

	return GetStatus();
}
				
//////////////////////////////////////////////////////////////////////
/// Clear a locked ppid (GemPPClose) from gem librarian
///
/// \return		GEMStatus
//////////////////////////////////////////////////////////////////////
GEMStatus
GemControlImp::CloseRecipe
(
	char *			pcPPID						///< char ptr to ppid
)
{
	trace(TRACEFLW, "...");

	sendCString( CtlCloseRecipe, pcPPID);
	getBasicResp();
	
	return GetStatus();
}

//////////////////////////////////////////////////////////////////////
/// Request current link state enum from GEM
///
/// \return		LinkState_T
//////////////////////////////////////////////////////////////////////
LinkState_T
GemControlImp::GetLinkState
(
	void
)
{
	trace(TRACEFLW, "...");

	return static_cast<LinkState_T> (getInt(CtlGetLinkState));
}

//////////////////////////////////////////////////////////////////////
/// Request default link state enum from GEM
///
/// \return		LinkState_T
//////////////////////////////////////////////////////////////////////
LinkState_T
GemControlImp::GetDefaultLinkState
(
	void
)
{
	trace(TRACEFLW, "...");

	return static_cast<LinkState_T> (getInt(CtlGetDefaultLinkState));
}

//////////////////////////////////////////////////////////////////////
/// Request current control state enum from GEM
///
/// \return		ControlState_T
//////////////////////////////////////////////////////////////////////
ControlState_T 
GemControlImp::GetControlState
(
	void
)
{
	trace(TRACEFLW, "...");

	return static_cast<ControlState_T> (getInt(CtlGetControlState));
}

//////////////////////////////////////////////////////////////////////
/// Request default control state enum from GEM
///
/// \return		GEMStatus
//////////////////////////////////////////////////////////////////////
ControlState_T 
GemControlImp::GetDefaultControlState
(
	void
)
{

	trace(TRACEFLW, "...");

	return static_cast<ControlState_T> (getInt(CtlGetDefaultControlState));
}

//////////////////////////////////////////////////////////////////////
/// Request current spool state
///
/// \return		SpoolState_T
//////////////////////////////////////////////////////////////////////
SpoolState_T
GemControlImp::GetSpoolState
(
	void
)
{
	trace(TRACEFLW, "...");

	return static_cast<SpoolState_T> (getInt(CtlGetSpoolState));
}

//////////////////////////////////////////////////////////////////////
/// Request new link state
///
/// \return		GEMStatus
//////////////////////////////////////////////////////////////////////
GEMStatus
GemControlImp::SetLinkState
(
	bool		blEnabled						///< bool true=enabled false=disabled
)
{
	trace(TRACEFLW, "...");

	sendInt( CtlSetLinkState, blEnabled);
	getBasicResp();
	
	return GetStatus();
}

//////////////////////////////////////////////////////////////////////
/// Request new default link state
///
/// \return		GEMStatus
//////////////////////////////////////////////////////////////////////
GEMStatus
GemControlImp::SetDefaultLinkState
(
	bool		blEnabled						///< bool true=enabled false=disabled
)
{
	trace(TRACEFLW, "...");

	sendInt( CtlSetDefaultLinkState, blEnabled);
	getBasicResp();

	return GetStatus();
}

//////////////////////////////////////////////////////////////////////
/// Request new online state
///
/// \return		GEMStatus
//////////////////////////////////////////////////////////////////////
GEMStatus
GemControlImp::SetControlState
(
	OnlineState_T	newState					///< set online or offline
)
{
	trace(TRACEFLW, "...");

	sendInt( CtlSetControlState, newState);
	getBasicResp();

	return GetStatus();
}

//////////////////////////////////////////////////////////////////////
/// Request new online sub-state
///
/// \return		GEMStatus
//////////////////////////////////////////////////////////////////////
GEMStatus
GemControlImp::SetControlState
(
	OnlineSubState_T newState					///< set local or remote
)
{
	trace(TRACEFLW, "...");

	sendInt( CtlOnlineSubState, newState);
	
	getBasicResp();

	return GetStatus();
}

//////////////////////////////////////////////////////////////////////
/// Request new default control state
///
/// \return		GEMStatus
//////////////////////////////////////////////////////////////////////
GEMStatus
GemControlImp::SetDefaultControlState	
(
	ControlState_T		newState			///< set default state (1-5)
)
{
	trace(TRACEFLW, "...");

	sendInt( CtlSetDefaultControlState, newState);
	
	getBasicResp();

	return GetStatus();
}

//////////////////////////////////////////////////////////////////////
/// Send terminal message to host
///
/// \return		GEMStatus
//////////////////////////////////////////////////////////////////////
GEMStatus
GemControlImp::SendMsgToHost	
(
	const char *		pcMessage				///< char * ptr to c string
)
{
	trace(TRACEFLW, "...");

	sendCString( CtlSendMsgToHost, pcMessage);
	
	getBasicResp();
	
	return GetStatus();
}

/// Acknowledge received terminal service message
///
/// \return		GEMStatus
GEMStatus
GemControlImp::AckMsgReceived
(
	void
)
{
	IpcMsg			ipcMsg( CtlAckMsgReceived );

	sendMsg( ipcMsg );

	getBasicResp();
	
	return GetStatus();
}

//////////////////////////////////////////////////////////////////////
/// Send command to get int and GEMStatus reply
///
/// \return		none
//////////////////////////////////////////////////////////////////////
int
GemControlImp::getInt
(
	const char			cTag					///< command
)
{
	trace(TRACEFLW, "...");

	int				iRet = -1;
	IpcMsg			ipcMsg( cTag );

	sendMsg( ipcMsg );

	bool			blOk;

	blOk = recvMsg(ipcMsg);
	if( blOk && ipcMsg.getTag() == CtlResponse)
	{
		intRespMsg_t 		resp;

		memcpy( &resp, ipcMsg.getDataPtr(), sizeof(resp) );
		m_status = resp.status;
		iRet = resp.iData;
	}
	else
	{
		m_status = GEM_IPCERROR;
	}

	return iRet;
}

//////////////////////////////////////////////////////////////////////
/// Send command w/ c string list, expect GEMStatus reply
///
/// \return		none
//////////////////////////////////////////////////////////////////////
void
GemControlImp::getStringList
(
	const char			cTag,					///< command
	StringList_T&		stringList				///< reference to vector list of strings
)
{
	trace(TRACEFLW, "...");

	IpcMsg			ipcMsg( cTag );

	sendMsg( ipcMsg );

	bool			blOk;

	blOk = recvMsg( ipcMsg );
	if( blOk && ipcMsg.getTag() == CtlResponse)
	{
		intRespMsg_t 		resp;

		memcpy( &resp, ipcMsg.getDataPtr(), sizeof(resp) );
		m_status = resp.status;

		if( GetStatus() == GEM_GOOD )
		{
			const char *	pData;
			pData = reinterpret_cast<const char *> ( ipcMsg.getDataPtr() + sizeof(resp) );

			stringList.clear();

			for (int ii = 0; ii < resp.iData; ii++)
			{
				int				iLen;

				memcpy( &iLen, pData, sizeof(iLen) );
				stringList.push_back( std::string(pData + sizeof(iLen), iLen) );
				pData += iLen + sizeof(iLen);
			}
		}
	}	
	else
	{
		m_status = GEM_IPCERROR;
	}
}

//////////////////////////////////////////////////////////////////////
/// Send resp
///
/// \return		none
//////////////////////////////////////////////////////////////////////
void
GemControlImp::sendResp
(
	GEMStatus			status
)
{
	IpcMsg			ipcMsg( CtlResponse );

	ipcMsg.append( reinterpret_cast<const char *>(&status), sizeof(status) );
	sendMsg( ipcMsg );
}

//////////////////////////////////////////////////////////////////////
/// Send resp w/ c string param
///
/// \return		none
//////////////////////////////////////////////////////////////////////
void
GemControlImp::sendRespStringList
(
	GEMStatus			status,
	StringList_T&		stringList				///< reference to vector list of strings
)
{
	IpcMsg			ipcMsg( CtlResponse );

	intRespMsg_t		resp;

	resp.status = status;
	resp.iData = stringList.size();

	ipcMsg.append( reinterpret_cast<const char *>(&resp), sizeof(resp) );

	if( status == GEM_GOOD )
	{
		for (StringList_T::iterator it = stringList.begin(); it != stringList.end(); it++)
		{
			int				iSize = it->size();
			ipcMsg.append( reinterpret_cast<const char *>(&iSize), sizeof(iSize) );
			ipcMsg.append( it->c_str(), iSize );
		}
	}

	sendMsg( ipcMsg );
}

//////////////////////////////////////////////////////////////////////
/// Send resp w/ c string param
///
/// \return		none
//////////////////////////////////////////////////////////////////////
void
GemControlImp::sendRespString
(
	GEMStatus			status,
	std::string &		strData					///< string
)
{
	IpcMsg			ipcMsg( CtlResponse );

	intRespMsg_t	 	resp;

	resp.status = status;
	resp.iData = strData.size();

	ipcMsg.append( reinterpret_cast<const char *>(&resp), sizeof(resp) );

	if( status == GEM_GOOD )
	{
		ipcMsg.append( strData.c_str(), resp.iData );
	}

	sendMsg( ipcMsg );
}

//////////////////////////////////////////////////////////////////////
/// Send resp w/ c string param
///
/// \return		none
//////////////////////////////////////////////////////////////////////
void
GemControlImp::sendRespInt
(
	GEMStatus			status,
	int					iResp
)
{
	IpcMsg			ipcMsg( CtlResponse );

	intRespMsg_t	 	resp;

	resp.status = status;
	resp.iData = iResp;

	ipcMsg.append( reinterpret_cast<const char *>(&resp), sizeof(resp) );

	sendMsg( ipcMsg );
}

//////////////////////////////////////////////////////////////////////
/// get standard response
///
/// \return		none
//////////////////////////////////////////////////////////////////////
void
GemControlImp::getBasicResp
(
	void
)
{
	IpcMsg				ipcMsg;
	bool				blOk;

	blOk = recvMsg(ipcMsg);
	if( blOk && ipcMsg.getTag() == CtlResponse)
	{
		memcpy( &m_status, ipcMsg.getDataPtr(), sizeof(m_status) );
	}
	else
	{
		m_status = GEM_IPCERROR;
	}
}

//////////////////////////////////////////////////////////////////////
/// check that requested tester matches actual
///
/// \return		GEMStatus
//////////////////////////////////////////////////////////////////////
GEMStatus
GemControlImp::checkTesterName
(
	const char *	szTester					///< char ptr tester name
)
{
	trace(TRACEFLW, "...");

	if (!szTester) 
	    return (m_status = GEM_APIERROR);
	      
	sendCString( CtlConnect, szTester);
	getBasicResp();
	
	return GetStatus();
}

//////////////////////////////////////////////////////////////////////
//
//			T H E   E N D
//
//////////////////////////////////////////////////////////////////////
