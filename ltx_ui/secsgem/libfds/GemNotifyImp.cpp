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
#include "trace.h"
#include "fdstypes.h"
#include "gemtypes.h"
#include "GemNotifyImp.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

GemNotifyImp::GemNotifyImp( CIpc::IpcRole role, GemNotify * pClient )
:
	CIpc("fusionNfy", role),
	m_pClient(pClient)
{
    if (role == ipcClient)
	m_status = (CIpc::getState() == ipcConnected) ? GEM_GOOD :GEM_IPCERROR;
    else // role == ipcServer
	m_status = (CIpc::getState() == ipcListen) ? GEM_GOOD :GEM_IPCERROR;
}

GemNotifyImp::~GemNotifyImp()
{

}

///	Request socket file desc. Use in select() call.
///
/// \return		file descriptor for socket
int 
GemNotifyImp::GetSocketId
(
)
{
	trace(TRACEFLW, "...");
	return getFd();
}

///	Handle notification request from GEM. Will process socket and callback
/// on appropriate Note member function.
///
/// \return		GEMStatus
GEMStatus
GemNotifyImp::Respond
(
	int	iSocketId							///< int file descriptor
)
{
	trace(TRACEFLW, "...");

	IpcMsg			ipcMsg;
	bool			blOk;

	blOk = recvMsg(ipcMsg);
	if( blOk )
	{
		switch ( ipcMsg.getTag() )
		{
			case NfyTerminalMsg:
				{
				    int msgLen;
				    char *data = (char *)ipcMsg.getDataPtr();
				    memcpy( &msgLen, data, sizeof(int));
				    data += sizeof(int);    
				    data[msgLen] = '\0'; // null terminate the string
				    trace(TRACEFLW, "NfyTerminalMsg: size = %d, message = '%s'", msgLen, data);
				    m_pClient->NoteTerminalMessage( data );
				    //m_pClient->NoteTerminalMessage( ipcMsg.getDataPtr() + sizeof(int) );
				    break;
				}

			case NfyControlState:
				{
					ControlState_T state;

					memcpy( &state, ipcMsg.getDataPtr(), sizeof(state) );
					trace(TRACEFLW, "NfyControlState: state = %d", state);
					m_pClient->NoteControlState( state );
				}
				break;

			case NfyLinkState:
				{
					LinkState_T state;

					memcpy( &state, ipcMsg.getDataPtr(), sizeof(state) );
		        		trace(TRACEFLW, "NfyLinkState: state = %d", state);
					m_pClient->NoteLinkState( state );
				}
				break;

			case NfySpoolState:
				{
					SpoolState_T state;

					memcpy( &state, ipcMsg.getDataPtr(), sizeof(state) );
					trace(TRACEFLW, "NfySpoolState: state = %d", state);
					m_pClient->NoteSpoolState( state );
				}
				break;

		        case NfyProgramLoad:
			        {
				    int msgLen;
				    char *data = (char *)ipcMsg.getDataPtr();
				    memcpy( &msgLen, data, sizeof(int));
				    data += sizeof(int);    
				    data[msgLen] = '\0'; // null terminate the string
				    trace(TRACEFLW, "NfyProgramLoad: program = '%s'", data);
				    m_pClient->NoteProgramLoad( data );
				}
				break;

                        
		        case NfyProgramLoadAbort:
			        {
				    trace(TRACEFLW, "NfyProgramLoadAbort");
				    m_pClient->NoteProgramLoadAbort( );
				}
				break;

			default:
    			        trace(TRACEERR, "Unknown command (%d)", ipcMsg.getTag());
				break;
		}
	}

	m_status = blOk ? GEM_GOOD : GEM_IPCERROR;
	
	return GetStatus();
}

/// Request last status code
///
/// \return		GEMStatus value set from previous api call
GEMStatus
GemNotifyImp::GetStatus
(
)
{
	trace(TRACEFLW, "...");
	return m_status;
}

/// Notify terminal message from host.
///
/// \return		none
void 
GemNotifyImp::NoteTerminalMessage
(
	const char *		pcMessage			///< char ptr to c string
)
{
        trace(TRACEFLW, "message = '%s'", pcMessage ? pcMessage : "NULL");
	if (!pcMessage)
	    return;

	IpcMsg ipcMsg( NfyTerminalMsg );
	int iLen = strlen( pcMessage );

	ipcMsg.append( reinterpret_cast<const char *>(&iLen), sizeof(iLen) );
	ipcMsg.append( pcMessage, iLen );

	sendMsg( ipcMsg );
}

/// Notify link state change
///
/// \return		none
void
GemNotifyImp::NoteLinkState
(
	const LinkState_T	linkState			///< new link state (0-2)
)
{
	trace(TRACEFLW, "...");

	IpcMsg			ipcMsg( NfyLinkState );
		
	ipcMsg.append( reinterpret_cast<const char *>(&linkState), sizeof(linkState) );
	sendMsg( ipcMsg );
}

/// Notify control state change
///
/// \return		none
void
GemNotifyImp::NoteControlState
(
	const ControlState_T controlState		///< new control state (1-5)
)
{
	trace(TRACEFLW, "...");

	IpcMsg			ipcMsg( NfyControlState );
		
	ipcMsg.append( reinterpret_cast<const char *>(&controlState), sizeof(controlState) );
	sendMsg( ipcMsg );
}

/// Notify spool state change
///
/// \return		none
void
GemNotifyImp::NoteSpoolState
(
	const SpoolState_T spoolState			///< new spool state (0-1)
)
{
	trace(TRACEFLW, "...");

	IpcMsg			ipcMsg( NfySpoolState );
		
	ipcMsg.append( reinterpret_cast<const char *>(&spoolState), sizeof(spoolState) );
	sendMsg( ipcMsg );
}

/// Notify program load event
///
/// \return		none
void
GemNotifyImp::NoteProgramLoad
(
	const char *progName
)
{
        trace(TRACEFLW, "program name = '%s'", progName ? progName : "NULL");

        if(!progName)
	    return;

	IpcMsg ipcMsg( NfyProgramLoad );
	int iLen = strlen( progName );

	ipcMsg.append( reinterpret_cast<const char *>(&iLen), sizeof(iLen) );
	ipcMsg.append( progName, iLen ); 
	sendMsg( ipcMsg );
}

/// Notify program load abort request
///
/// \return		none
void
GemNotifyImp::NoteProgramLoadAbort
(
)
{
        trace(TRACEFLW, "...");

	IpcMsg ipcMsg( NfyProgramLoadAbort );
	sendMsg( ipcMsg );
}

//////////////////////////////////////////////////////////////////////
//
//			T H E   E N D
//
//////////////////////////////////////////////////////////////////////
