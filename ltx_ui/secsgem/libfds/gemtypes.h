/** \file
 **************************************************************************************************
 *
 * ABSTRACT:		
 *
 * FILE NAME:		$Workfile: log.h $
 *
 * FILE VERSION:	$Revision: 1.1 $  $Date: 2004/08/23 09:04:04 $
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
#if !defined(GEMTYPES_H)
#define GEMTYPES_H

// Library includes
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <vector>

typedef std::vector<std::string> StringList_T;

///  GEM Control states
enum ControlState_T
{
	equipOffline = 1,
	attemptOnline,
	hostOffline,
	onlineLocal,
	onlineRemote
} ;

///  GEM Link state
enum LinkState_T
{
	disabled = 0,
	notCommunicating,
	communicating
} ;

///  GEM Spooling state
enum SpoolState_T
{
	spoolInactive = 1,
	spoolActive
} ;

/// GEM Online state
enum OnlineState_T
{
	online,
	offline
} ;

/// GEM Online substate
enum OnlineSubState_T
{
	Sub_onlineLocal,
	Sub_onlineRemote
} ;
	
/// GEM status return type
enum GEMStatus
{
	GEM_GOOD,
	GEM_IPCERROR,
	GEM_APIERROR,
	GEM_BADTESTER
};

#endif // GEMTYPES_H

//////////////////////////////////////////////////////////////////////
//
//			T H E   E N D
//
//////////////////////////////////////////////////////////////////////
