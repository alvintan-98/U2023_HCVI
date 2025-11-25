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
#if !defined(GEMCONTROL_H)
#define GEMCONTROL_H

// Library includes

// Program includes
#include "gemtypes.h"

// forward decls
class GemControlImp;

/// A class to control the gem view of the tester
class GemControl
{
private:
    GemControl& operator= (const GemControl&);
	GemControlImp *	pImp;	

public:

	///	Contructor. Will create connection to GEM.
	///
	/// \return		None
    GemControl
	(
		const char *		szTester			///< char ptr to tester name
	);

	///	Default destructor
	///
	/// \return		None
    virtual ~GemControl();

	/// Request last status code
	///
	/// \return		GEMStatus value set from previous api call
	GEMStatus
	GetStatus
	(
		void
	);

	/// Get a list of ppids from gem librarian
	///
	/// \return		GEMStatus
	GEMStatus
	GetRecipeList
	(
		StringList_T&	recipeList				///< reference to vector list of strings
	);

	/// Request gem upload pp to host
	///
	/// \return		GEMStatus
	GEMStatus
	UploadRecipe
	(
		char *		pcPPID						///< char ptr to ppid
	);

	/// Request gem download pp from host
	///
	/// \return		GEMStatus
	GEMStatus
	DownloadRecipe
	(
		char *	pcPPID							///< char ptr to ppid
	);

	/// Create pp using gem librarian using ppid and body supplied
	///
	/// \return		GEMStatus
	GEMStatus
	CreateRecipe
	(
		char *		pcPPID,						///< char ptr to ppid
		char *		pcPPBody					///< char ptr to pp body
	);

	/// Delete ppid from gem librarian
	///
	/// \return		GEMStatus
	GEMStatus
	DeleteRecipe
	(
		char *		pcPPID						///< char ptr to ppid
	);

	/// Select  ppid from gem librarian and do Load()
	///
	/// \return		GEMStatus
	GEMStatus
	LoadRecipe
	(
		char *		pcPPID						///< char ptr to ppid
	);

	/// Select ppid from gem librarian
	///
	/// \return		GEMStatus
	GEMStatus
	SelectRecipe
	(
		char *		pcPPID,			      	///< char ptr to ppid 
		std::string&	strPath				///< ref to string for path
        );

	/// Get a lock for update (GemPPCreate) on ppid from gem librarian
	///
	/// \return		GEMStatus
	GEMStatus
	OpenRecipe
	(
		char *	        pcPPID,						///< char ptr to ppid
		std::string&	strPath						///< ref to string for path
	);
					
	/// Clear a locked ppid (GemPPClose) from gem librarian
	///
	/// \return		GEMStatus
	GEMStatus
	CloseRecipe
	(
		char *		pcPPID						///< char ptr to ppid
	);
	
	/// Request current link state enum from GEM
	///
	/// \return		LinkState_T
	LinkState_T
	GetLinkState
	(
		void
	);

	/// Request default link state enum from GEM
	///
	/// \return		LinkState_T
	LinkState_T
	GetDefaultLinkState
	(
		void
	);
	
	/// Request current control state enum from GEM
	///
	/// \return		ControlState_T
	ControlState_T 
	GetControlState
	(
		void
	);

	/// Request default control state enum from GEM
	///
	/// \return		GEMStatus
	ControlState_T 
	GetDefaultControlState
	(
		void
	);
	
	/// Request current spool state
	///
	/// \return		SpoolState_T
	SpoolState_T
	GetSpoolState
	(
		void
	);

	/// Request new link state
	///
	/// \return		GEMStatus
	GEMStatus
	SetLinkState
	(
		bool		blEnabled						///< bool true=enabled false=disabled
	);
	
	/// Request new default link state
	///
	/// \return		GEMStatus
	GEMStatus
	SetDefaultLinkState
	(
		bool		blEnabled						///< bool true=enabled false=disabled
	);

	/// Request new online state
	///
	/// \return		GEMStatus
	GEMStatus
	SetControlState
	(
		OnlineState_T	newState					///< set online or offline
	);

	/// Request new online sub-state
	///
	/// \return		GEMStatus
	GEMStatus
	SetControlState
	(
		OnlineSubState_T newState					///< set local or remote
	);

	/// Request new default control state
	///
	/// \return		GEMStatus
	GEMStatus
	SetDefaultControlState	
	(
		ControlState_T		controlState			///< set default state (1-5)
	);

	/// Send terminal message to host
	///
	/// \return		GEMStatus
	GEMStatus
	SendMsgToHost	
	(
		const char *		pcMessage				///< char * ptr to c string
	);

	/// Acknowledge received terminal service message
	///
	/// \return		GEMStatus
	GEMStatus
	AckMsgReceived
	(
		void
	);
};

#endif // GEMCONTROL_H

//////////////////////////////////////////////////////////////////////
//
//			T H E   E N D
//
//////////////////////////////////////////////////////////////////////
