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
#include "ExtIpc.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CExtIpc::CExtIpc(CIpc::IpcRole role, CClientIf * pClient)
:
	CIpc("fusionExt", role),
	m_pClient(pClient)
{
	trace(TRACEFLW, "...");
}

CExtIpc::~CExtIpc()
{
	trace(TRACEFLW, "...");
}

void 
CExtIpc::noteSpoolState
(
	int iOld,
	int iNew
)
{
	trace(TRACEFLW, "...");

	StateMsg_t		newState(iOld, iNew);
	IpcMsg			ipcMsg( MsgSpool );
		
	ipcMsg.append( reinterpret_cast<char *>(&newState), sizeof(newState) );
	sendMsg(ipcMsg);
}

void 
CExtIpc::noteControlState
(
	int iOld,
	int iNew
)
{
	trace(TRACEFLW, "...");

	StateMsg_t		newState(iOld, iNew);
	IpcMsg			ipcMsg( MsgControl );
		
	ipcMsg.append( reinterpret_cast<char *>(&newState), sizeof(newState) );
	sendMsg(ipcMsg);
}

void 
CExtIpc::noteLinkState
(
	int iOld,
	int iNew
)
{
	trace(TRACEFLW, "...");

	StateMsg_t		newState(iOld, iNew);
	IpcMsg			ipcMsg( MsgLink );
		
	ipcMsg.append( reinterpret_cast<char *>(&newState), sizeof(newState) );
	sendMsg(ipcMsg);
}

void 
CExtIpc::noteECChange
(
	int iVid
)
{
	trace(TRACEFLW, "...");

	IpcMsg			ipcMsg( MsgEC );

	ipcMsg.append( reinterpret_cast<char *>(&iVid), sizeof(iVid) );
	sendMsg(ipcMsg);
}

bool 
CExtIpc::process
(
	void
)
{
	trace(TRACEFLW, "...");

	IpcMsg			ipcMsg;
	bool			blOk;
	StateMsg_t		state;
	int				ii;

	blOk = recvMsg( ipcMsg );
	if( blOk )
	{
		switch ( ipcMsg.getTag() )
		{
			case MsgControl:
				memcpy( &state, ipcMsg.getDataPtr(), sizeof(state) );
				m_pClient->noteControlState( state );
				break;

			case MsgLink:
				memcpy( &state, ipcMsg.getDataPtr(), sizeof(state) );
				m_pClient->noteLinkState( state );
				break;

			case MsgSpool:
				memcpy( &state, ipcMsg.getDataPtr(), sizeof(state) );
				m_pClient->noteSpoolState( state );
				break;

			case MsgEC:
				memcpy( &ii, ipcMsg.getDataPtr(), sizeof(ii) );
				m_pClient->noteECChange( ii );
				break;

			default:
				break;
		}
	}
	return blOk;
}

///////////////////////////////////////////////////////////////////////////////
//
//			T H E   E N D
//
///////////////////////////////////////////////////////////////////////////////
