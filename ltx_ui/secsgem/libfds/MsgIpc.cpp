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
#include "trace.h"
#include "MsgIpc.h"


CMsgIpc::RemoteCmdTab_t CMsgIpc::m_RemoteCmdTab[] = 
{
	{"START",			CMsgIpc::Start},
	{"ABORT_LOAD",		CMsgIpc::Abort_load},
	{"LOCAL",			CMsgIpc::Local},
	{"PP_SELECT",		CMsgIpc::PPSelect},
	{"UNLOAD",			CMsgIpc::Unload},
	{"RESTART_TESTER",	CMsgIpc::RestartTester},
	{"SHUTDOWN",		CMsgIpc::Shutdown},
	{"PAUSE",			CMsgIpc::Pause},
	{"RESUME",			CMsgIpc::Resume},
	{"START_LOT",		CMsgIpc::Start_lot},
	{"RESET",			CMsgIpc::Reset},
	{"NONE",			CMsgIpc::NoCommand}
};

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CMsgIpc::CMsgIpc(CIpc::IpcRole role, CClientIf * pClient)
:
	CIpc("fusionMsg", role),
	m_pClient(pClient)
{
	trace(TRACEFLW, "...");
}

CMsgIpc::~CMsgIpc()
{
	trace(TRACEFLW, "...");
}

//////////////////////////////////////////////////////////////////////
/// decode remote command. 
///
/// \return		CMsgIpc::RemoteCmd_e enum
//////////////////////////////////////////////////////////////////////
const CMsgIpc::RemoteCmd_e
CMsgIpc::lookupRemoteCmd
(
	char *			pcText
)
{
	trace(TRACEFLW, "...");

	for (int ii = 0; m_RemoteCmdTab[ii].eType != NoCommand; ii++)
	{
		if(strcmp(m_RemoteCmdTab[ii].pcText, pcText) == 0)
		{
			return m_RemoteCmdTab[ii].eType;
		}
	}
	return NoCommand;
}

//////////////////////////////////////////////////////////////////////
/// Send terminal message to gem
///
/// \return		none
//////////////////////////////////////////////////////////////////////
void
CMsgIpc::noteRemoteCmd
(
	const RemoteCmd_e		cmd				///< remote command enum
)
{
	trace(TRACEFLW, "...");

	StringList_T			slEmpty;

	noteRemoteCmd( cmd, slEmpty );
}

//////////////////////////////////////////////////////////////////////
/// Send terminal message to gem
///
/// \return		none
//////////////////////////////////////////////////////////////////////
void
CMsgIpc::noteRemoteCmd
(
	const RemoteCmd_e		cmd,			///< remote command enum
	StringList_T&			slParams		///< vector list of string params
)
{
	trace(TRACEFLW, "...");

	sendStringList( MsgRemoteCmd, slParams, cmd );
}

//////////////////////////////////////////////////////////////////////
/// Send terminal message to gem
///
/// \return		none
//////////////////////////////////////////////////////////////////////
void
CMsgIpc::noteTermService
(
	const std::string& strText
)
{
	trace(TRACEFLW, "message = '%s'", strText.c_str() ? strText.c_str() : "");

	sendString( MsgTermService, strText );
}

//////////////////////////////////////////////////////////////////////
/// Process incoming message
///
/// \return		true if message read ok, false otherwise
//////////////////////////////////////////////////////////////////////
bool 
CMsgIpc::process
(
	void
)
{
	trace(TRACEFLW, "...");

	IpcMsg			ipcMsg;
	bool			blOk;
	std::string		s;
	StringList_T	sl;
	int				ii;

	blOk = recvMsg(ipcMsg);
	if( blOk )
	{
		switch ( ipcMsg.getTag() )
		{
			case MsgTermService:
				getStringParam( ipcMsg, s );
				m_pClient->noteTermService( s );
				break;

			case MsgRemoteCmd:
				ii = getStringListParam( ipcMsg, sl);
				m_pClient->noteRemoteCmd( static_cast<RemoteCmd_e>(ii), sl );
				break;

			default:
				break;

		}
	}
	return blOk;
}

//////////////////////////////////////////////////////////////////////
//
//			T H E   E N D
//
//////////////////////////////////////////////////////////////////////
