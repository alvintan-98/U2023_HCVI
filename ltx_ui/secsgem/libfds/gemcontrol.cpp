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

// Library includes
#include <stdio.h>
#include <stdlib.h>

// Program includes
#include "fdstypes.h"
#include "GemControlImp.h"
#include "gemcontrol.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

///	Contructor. Will create connection to GEM.
///
/// \return		None
GemControl::GemControl
(
	const char *		szTester			///< char ptr to tester name
)
{
	pImp = new GemControlImp( CIpc::ipcClient, szTester );
}

///	Default destructor
///
/// \return		None
GemControl::~GemControl()
{
	delete pImp;
}

/// Request last status code
///
/// \return		GEMStatus value set from previous api call
GEMStatus
GemControl::GetStatus
(
	void
)
{
	return pImp->GetStatus();
}

/// Get a list of ppids from gem librarian
///
/// \return		GEMStatus
GEMStatus
GemControl::GetRecipeList
(
	StringList_T&	recipeList				///< reference to vector list of strings
)
{
	return pImp->GetRecipeList(recipeList);
}

/// Request gem upload pp to host
///
/// \return		GEMStatus
GEMStatus
GemControl::UploadRecipe
(
	char *		pcPPID						///< char ptr to ppid
)
{
	return pImp->UploadRecipe(pcPPID);
}

/// Request gem download pp from host
///
/// \return		GEMStatus
GEMStatus
GemControl::DownloadRecipe
(
	char *		pcPPID						///< char ptr to ppid
)
{
	return pImp->DownloadRecipe(pcPPID);
}

/// Create pp using gem librarian using ppid and body supplied
///
/// \return		GEMStatus
GEMStatus
GemControl::CreateRecipe
(
	char *		pcPPID,						///< char ptr to ppid
	char *		pcPPBody					///< char ptr to pp body
)
{
	return pImp->CreateRecipe(pcPPID, pcPPBody);
}

/// Delete ppid from gem librarian
///
/// \return		GEMStatus
GEMStatus
GemControl::DeleteRecipe
(
	char *		pcPPID						///< char ptr to ppid
)
{
	return pImp->DeleteRecipe(pcPPID);
}

/// Select  ppid from gem librarian and do Load()
///
/// \return		GEMStatus
GEMStatus
GemControl::LoadRecipe
(
	char *		pcPPID						///< char ptr to ppid
)
{
	return pImp->LoadRecipe(pcPPID);
}

/// Read ppid from gem librarian
/// 
/// \return   GEMStatus
GEMStatus
GemControl::SelectRecipe 
(
    char *		pcPPID, 		      	///< char ptr to ppid 
    std::string&	strPath				///< ref to string for path
)
{
    return pImp->SelectRecipe(pcPPID, strPath);
}


/// Get a lock for update (GemPPCreate) on ppid from gem librarian
///
/// \return		GEMStatus
GEMStatus
GemControl::OpenRecipe
(
	char *			pcPPID,						///< char ptr to ppid
	std::string&	strPath						///< ref to string for path
)
{
	return pImp->OpenRecipe(pcPPID, strPath);
}
				
/// Clear a locked ppid (GemPPClose) from gem librarian
///
/// \return		GEMStatus
GEMStatus
GemControl::CloseRecipe
(
	char *		pcPPID						///< char ptr to ppid
)
{
	return pImp->CloseRecipe(pcPPID);
}

/// Request current link state enum from GEM
///
/// \return		LinkState_T
LinkState_T
GemControl::GetLinkState
(
	void
)
{
	return pImp->GetLinkState();
}

/// Request default link state enum from GEM
///
/// \return		LinkState_T
LinkState_T
GemControl::GetDefaultLinkState
(
	void
)
{
	return pImp->GetDefaultLinkState();
}

/// Request current control state enum from GEM
///
/// \return		ControlState_T
ControlState_T 
GemControl::GetControlState
(
	void
)
{
	return pImp->GetControlState();
}

/// Request default control state enum from GEM
///
/// \return		GEMStatus
ControlState_T 
GemControl::GetDefaultControlState
(
	void
)
{
	return pImp->GetDefaultControlState();
}

/// Request current spool state
///
/// \return		SpoolState_T
SpoolState_T
GemControl::GetSpoolState
(
	void
)
{
	return pImp->GetSpoolState();
}

/// Request new link state
///
/// \return		GEMStatus
GEMStatus
GemControl::SetLinkState
(
	bool		blEnabled						///< bool true=enabled false=disabled
)
{
	return pImp->SetLinkState(blEnabled);
}

/// Request new default link state
///
/// \return		GEMStatus
GEMStatus
GemControl::SetDefaultLinkState
(
	bool		blEnabled						///< bool true=enabled false=disabled
)
{
	return pImp->SetDefaultLinkState(blEnabled);
}

/// Request new online state
///
/// \return		GEMStatus
GEMStatus
GemControl::SetControlState
(
	OnlineState_T	newState					///< set online or offline
)
{
	return pImp->SetControlState(newState);
}

/// Request new online sub-state
///
/// \return		GEMStatus
GEMStatus
GemControl::SetControlState
(
	OnlineSubState_T newState					///< set local or remote
)
{
	return pImp->SetControlState(newState);
}

/// Request new default control state
///
/// \return		GEMStatus
GEMStatus
GemControl::SetDefaultControlState	
(
	ControlState_T		controlState			///< set default state (1-5)
)
{
	return pImp->SetDefaultControlState(controlState);
}

/// Send terminal message to host
///
/// \return		GEMStatus
GEMStatus
GemControl::SendMsgToHost	
(
	const char *		pcMessage				///< char * ptr to c string
)
{
	return pImp->SendMsgToHost(pcMessage);
}

/// Acknowledge received terminal service message
///
/// \return		GEMStatus
GEMStatus
GemControl::AckMsgReceived
(
	void
)
{
	return pImp->AckMsgReceived();
}

//////////////////////////////////////////////////////////////////////
//
//			T H E   E N D
//
//////////////////////////////////////////////////////////////////////
