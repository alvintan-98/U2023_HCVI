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

// Program includes
#include "trace.h"
#include "fdstypes.h"
#include "GemNotifyImp.h"
#include "gemnotify.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

///	Contructor. Will create connection to GEM.
///
/// \return		None
GemNotify::GemNotify
(
    const char *szTester ///< char ptr to tester name - tester check not enforced for now
)
{
    if (szTester)
    {  
	static char env[128];
	sprintf(env, "LTX_TESTER=%s", szTester);
	putenv(env);
    }
	
    pImp = new GemNotifyImp(CIpc::ipcClient, this);
}

///	Default destructor
///
/// \return		None
GemNotify::~GemNotify()
{
    if (pImp)
	delete pImp;
}

///	Request socket file desc. Use in select() call.
///
/// \return		file descriptor for socket
int 
GemNotify::GetSocketId
(
	void
)
{
	trace(TRACEFLW, "...");
	return pImp->GetSocketId();
}

///	Handle notification request from GEM. Will process socket and callback
/// on appropriate Note member function.
///
/// \return		GEMStatus
GEMStatus
GemNotify::Respond
(
	int	iSocketId							///< int file descriptor
)
{
	trace(TRACEFLW, "...");
	pImp->Respond(iSocketId);
	return GetStatus();
}

/// Request last status code
///
/// \return		GEMStatus value set from previous api call
GEMStatus
GemNotify::GetStatus
(
	void
)
{
	trace(TRACEFLW, "...");

	return pImp->GetStatus();
}

/// Notify terminal message from host.
///
/// \return		none
void 
GemNotify::NoteTerminalMessage
(
	const char *			pcMessage			///< char ptr to c string
)
{
	trace(TRACEERR, "Must Override");
	trace(TRACEFLW, "%s", pcMessage);
}

/// Notify link state change
///
/// \return		none
void
GemNotify::NoteLinkState
(
	const LinkState_T		linkState			///< new link state (0-2)
)
{
	trace(TRACEERR, "Must Override");
	trace(TRACEFLW, "%d", linkState);
}

/// Notify control state change
///
/// \return		none
void
GemNotify::NoteControlState
(
	const ControlState_T	controlState		///< new control state (1-5)
)
{
	trace(TRACEERR, "Must Override");
	trace(TRACEFLW, "%d", controlState);
}

/// Notify spool state change
///
/// \return		none
void
GemNotify::NoteSpoolState
(
	const SpoolState_T		spoolState			///< new spool state (1-2)
)
{
	trace(TRACEERR, "Must Override");
	trace(TRACEFLW, "%d", spoolState);
}


/// Notify program load request   
///
/// \return		none
void
GemNotify::NoteProgramLoad
(
    const char *progName 
)
{
	trace(TRACEERR, "Must Override");
	trace(TRACEFLW, "Program name = '%s'",progName ? progName : "");
}


/// Notify program load abort request  
///
/// \return		none
void
GemNotify::NoteProgramLoadAbort
(
)
{
	trace(TRACEERR, "Must Override");
}

//////////////////////////////////////////////////////////////////////
//
//			T H E   E N D
//
//////////////////////////////////////////////////////////////////////
