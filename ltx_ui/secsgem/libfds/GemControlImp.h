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

#if !defined(AFX_GEMCONTROLIMP_H__AC16AE6B_14FB_402D_94CF_5A7C22B3ACFC__INCLUDED_)
#define AFX_GEMCONTROLIMP_H__AC16AE6B_14FB_402D_94CF_5A7C22B3ACFC__INCLUDED_

// Library includes
#include <stdio.h>
#include <stdlib.h>

// Program includes
#include "gemtypes.h"
#include "ipc.h"

class GemControlImp : public CIpc
{
public:
	class CClientIf
	{
	public:
		virtual ~CClientIf() {}

		virtual GEMStatus
		checkTesterName
		(
			const char *	szTester					///< char ptr to tester name
		) = 0;

		virtual GEMStatus
		GetRecipeList
		(
			StringList_T&	recipeList					///< reference to vector list of strings
		) = 0;

		virtual GEMStatus 
		UploadRecipe
		(
			const char *	pcPPID						///< char ptr to ppid
		) = 0;

		virtual GEMStatus
		DownloadRecipe
		(
			const char *	pcPPID						///< char ptr to ppid
		) = 0;

		virtual GEMStatus
		CreateRecipe
		(
			const char *	pcPPID,						///< char ptr to ppid
			const char *	pcPPBody					///< char ptr to pp body
		) = 0;

		virtual GEMStatus
		DeleteRecipe
		(
			const char *	pcPPID						///< char ptr to ppid
		) = 0;

		virtual GEMStatus
		LoadRecipe
		(
			const char *	pcPPID						///< char ptr to ppid
		) = 0;

		virtual GEMStatus
		SelectRecipe
		(
			const char *	pcPPID,						///< char ptr to ppid
			std::string&	strPath						///< ref to string for path
		) = 0;

		virtual GEMStatus
		OpenRecipe
		(
			const char *	pcPPID,						///< char ptr to ppid
			std::string&	strPath						///< ref to string for path
		) = 0;
						
		virtual GEMStatus
		CloseRecipe
		(
			const char *	pcPPID						///< char ptr to ppid
		) = 0;
		
		virtual GEMStatus
		SendMsgToHost	
		(
			const char *	pcMessage					///< char * ptr to c string
		) = 0;

		virtual GEMStatus
		AckMsgReceived
		(
			void
		) = 0;

		virtual GEMStatus
		GetLinkState
		(
			int&			istate
		) = 0;

		virtual GEMStatus
		GetDefaultLinkState
		(
			int&			istate
		) = 0;
		
		virtual GEMStatus
		GetControlState
		(
			int&			istate
		) = 0;

		virtual GEMStatus 
		GetDefaultControlState
		(
			int&			istate
		) = 0;
		
		virtual GEMStatus
		GetSpoolState
		(
			int&			istate
		) = 0;

		virtual GEMStatus
		SetLinkState
		(
			bool			blEnabled					///< bool true=enabled false=disabled
		) = 0;
		
		virtual GEMStatus
		SetDefaultLinkState
		(
			bool			blEnabled					///< bool true=enabled false=disabled
		) = 0;

		virtual GEMStatus
		SetControlState
		(
			OnlineState_T	state					///< set online or offline
		) = 0;

		virtual GEMStatus
		SetControlState
		(
			OnlineSubState_T state					///< set local or remote
		) = 0;

		virtual GEMStatus
		SetDefaultControlState	
		(
			ControlState_T	state					///< set default state (1-5)
		) = 0;

	};

	enum MsgTag_e
	{
		CtlConnect,
		CtlResponse,
		CtlGetRecipeList,
		CtlUploadRecipe,
		CtlDownloadRecipe,
		CtlCreateRecipe,
		CtlDeleteRecipe,
		CtlLoadRecipe,
    		CtlSelectRecipe,
		CtlOpenRecipe,
		CtlCloseRecipe,
		CtlGetLinkState,
		CtlSetLinkState,
		CtlGetDefaultLinkState,
		CtlSetDefaultLinkState,
		CtlGetControlState,
		CtlSetControlState,
		CtlGetDefaultControlState,
		CtlSetDefaultControlState,
		CtlGetSpoolState,
		CtlSendMsgToHost,
		CtlAckMsgReceived,
		CtlOnlineSubState
	};

	struct intRespMsg_t
	{
		GEMStatus			status;
		int					iData;
	};

	//////////////////////////////////////////////////////////////////////
	///	Contructor. Will create connection to GEM.
	//////////////////////////////////////////////////////////////////////
	GemControlImp
	(
		CIpc::IpcRole		role, 
		const char *		szTester = NULL,
		CClientIf *			pClient = NULL 
	);

	//////////////////////////////////////////////////////////////////////
	///	Default destructor
	//////////////////////////////////////////////////////////////////////
	virtual ~GemControlImp();

	//////////////////////////////////////////////////////////////////////
	/// Get a list of ppids from gem librarian
	///
	/// \return		GEMStatus
	//////////////////////////////////////////////////////////////////////
	bool 
	process
	(
		void
	);

	//////////////////////////////////////////////////////////////////////
	/// Request last status code
	///
	/// \return		GEMStatus value set from previous api call
	//////////////////////////////////////////////////////////////////////
	GEMStatus
	GetStatus
	(
		void
	);

	//////////////////////////////////////////////////////////////////////
	/// check that requested tester matches actual
	///
	/// \return		GEMStatus
	//////////////////////////////////////////////////////////////////////
	GEMStatus
	checkTesterName
	(
		const char *			szTester				///< char ptr tester name
	);

	//////////////////////////////////////////////////////////////////////
	/// Get a list of ppids from gem librarian
	///
	/// \return		GEMStatus
	//////////////////////////////////////////////////////////////////////
	GEMStatus
	GetRecipeList
	(
		StringList_T&	recipeList				///< reference to vector list of strings
	);

	//////////////////////////////////////////////////////////////////////
	/// Request gem upload pp to host
	///
	/// \return		GEMStatus
	//////////////////////////////////////////////////////////////////////
	GEMStatus
	UploadRecipe
	(
		const char *	pcPPID						///< char ptr to ppid
	);

	//////////////////////////////////////////////////////////////////////
	/// Request gem download pp from host
	///
	/// \return		GEMStatus
	//////////////////////////////////////////////////////////////////////
	GEMStatus
	DownloadRecipe
	(
		const char *	pcPPID						///< char ptr to ppid
	);

	//////////////////////////////////////////////////////////////////////
	/// Create pp using gem librarian using ppid and body supplied
	///
	/// \return		GEMStatus
	//////////////////////////////////////////////////////////////////////
	GEMStatus
	CreateRecipe
	(
		char *			pcPPID,						///< char ptr to ppid
		char *			pcPPBody					///< char ptr to pp body
	);

	//////////////////////////////////////////////////////////////////////
	/// Delete ppid from gem librarian
	///
	/// \return		GEMStatus
	//////////////////////////////////////////////////////////////////////
	GEMStatus
	DeleteRecipe
	(
		char *			pcPPID						///< char ptr to ppid
	);

	//////////////////////////////////////////////////////////////////////
	/// Select  ppid from gem librarian and do Load()
	///
	/// \return		GEMStatus
	//////////////////////////////////////////////////////////////////////
	GEMStatus
	LoadRecipe
	(
		char *			pcPPID						///< char ptr to ppid
	);

	//////////////////////////////////////////////////////////////////////
	/// Select  ppid from gem librarian
	///
	/// \return		GEMStatus
	//////////////////////////////////////////////////////////////////////
	GEMStatus
	SelectRecipe
	(
		char *			pcPPID,			       		///< char ptr to ppid
		std::string&	strPath						///< ref to string for path
        );

	//////////////////////////////////////////////////////////////////////
	/// Get a lock for update (GemPPCreate) on ppid from gem librarian
	///
	/// \return		GEMStatus
	//////////////////////////////////////////////////////////////////////
	GEMStatus
	OpenRecipe
	(
		char *			pcPPID,						///< char ptr to ppid
		std::string&	strPath						///< ref to string for path
	);
					
	//////////////////////////////////////////////////////////////////////
	/// Clear a locked ppid (GemPPClose) from gem librarian
	///
	/// \return		GEMStatus
	//////////////////////////////////////////////////////////////////////
	GEMStatus
	CloseRecipe
	(
		char *			pcPPID						///< char ptr to ppid
	);
	
	//////////////////////////////////////////////////////////////////////
	/// Request current link state enum from GEM
	///
	/// \return		LinkState_T
	//////////////////////////////////////////////////////////////////////
	LinkState_T
	GetLinkState
	(
		void
	);

	//////////////////////////////////////////////////////////////////////
	/// Request default link state enum from GEM
	///
	/// \return		LinkState_T
	//////////////////////////////////////////////////////////////////////
	LinkState_T
	GetDefaultLinkState
	(
		void
	);
	
	//////////////////////////////////////////////////////////////////////
	/// Request current control state enum from GEM
	///
	/// \return		ControlState_T
	//////////////////////////////////////////////////////////////////////
	ControlState_T 
	GetControlState
	(
		void
	);

	//////////////////////////////////////////////////////////////////////
	/// Request default control state enum from GEM
	///
	/// \return		GEMStatus
	//////////////////////////////////////////////////////////////////////
	ControlState_T 
	GetDefaultControlState
	(
		void
	);
	
	//////////////////////////////////////////////////////////////////////
	/// Request current spool state
	///
	/// \return		SpoolState_T
	//////////////////////////////////////////////////////////////////////
	SpoolState_T
	GetSpoolState
	(
		void
	);

	//////////////////////////////////////////////////////////////////////
	/// Request new link state
	///
	/// \return		GEMStatus
	//////////////////////////////////////////////////////////////////////
	GEMStatus
	SetLinkState
	(
		bool			blEnabled					///< bool true=enabled false=disabled
	);
	
	//////////////////////////////////////////////////////////////////////
	/// Request new default link state
	///
	/// \return		GEMStatus
	//////////////////////////////////////////////////////////////////////
	GEMStatus
	SetDefaultLinkState
	(
		bool			blEnabled					///< bool true=enabled false=disabled
	);

	//////////////////////////////////////////////////////////////////////
	/// Request new online state
	///
	/// \return		GEMStatus
	//////////////////////////////////////////////////////////////////////
	GEMStatus
	SetControlState
	(
		OnlineState_T	newState					///< set online or offline
	);

	//////////////////////////////////////////////////////////////////////
	/// Request new online sub-state
	///
	/// \return		GEMStatus
	//////////////////////////////////////////////////////////////////////
	GEMStatus
	SetControlState
	(
		OnlineSubState_T newState					///< set local or remote
	);

	//////////////////////////////////////////////////////////////////////
	/// Request new default control state
	///
	/// \return		GEMStatus
	//////////////////////////////////////////////////////////////////////
	GEMStatus
	SetDefaultControlState	
	(
		ControlState_T	controlState				///< set default state (1-5)
	);

	//////////////////////////////////////////////////////////////////////
	/// Send terminal message to host
	///
	/// \return		GEMStatus
	//////////////////////////////////////////////////////////////////////
	GEMStatus
	SendMsgToHost	
	(
		const char *	pcMessage					///< char * ptr to c string
	);

	/// Acknowledge received terminal service message
	///
	/// \return		GEMStatus
	GEMStatus
	AckMsgReceived
	(
		void
	);

private:
	//////////////////////////////////////////////////////////////////////
	/// Send command to get int and GEMStatus reply
	///
	/// \return		none
	//////////////////////////////////////////////////////////////////////
	int
	getInt
	(
		const char			cTag					///< command
	);

	//////////////////////////////////////////////////////////////////////
	/// Send command w/ c string list, expect GEMStatus reply
	///
	/// \return		none
	//////////////////////////////////////////////////////////////////////
	void
	getStringList
	(
		const char			cTag,					///< command
		StringList_T&	stringList				///< reference to vector list of strings
	);

	//////////////////////////////////////////////////////////////////////
	/// Send command w/ c string param, expect GEMStatus reply
	///
	/// \return		none
	//////////////////////////////////////////////////////////////////////
	void
	sendResp
	(
		GEMStatus			status
	);

	//////////////////////////////////////////////////////////////////////
	/// Send resp w/ c string param
	///
	/// \return		none
	//////////////////////////////////////////////////////////////////////
	void
	sendRespStringList
	(
		GEMStatus			status,
		StringList_T&		stringList				///< reference to vector list of strings
	);

	//////////////////////////////////////////////////////////////////////
	/// Send resp w/ c string param
	///
	/// \return		none
	//////////////////////////////////////////////////////////////////////
	void
	sendRespString
	(
		GEMStatus			status,
		std::string &		strData					///< string
	);

	//////////////////////////////////////////////////////////////////////
	/// Send resp w/ c string param
	///
	/// \return		none
	//////////////////////////////////////////////////////////////////////
	void
	sendRespInt
	(
		GEMStatus			status,
		int					iResp
	);

	//////////////////////////////////////////////////////////////////////
	/// get standard response
	///
	/// \return		none
	//////////////////////////////////////////////////////////////////////
	void
	getBasicResp
	(
		void
	);

	CClientIf *			m_pClient;
	GEMStatus			m_status;

};

#endif // !defined(AFX_GEMCONTROLIMP_H__AC16AE6B_14FB_402D_94CF_5A7C22B3ACFC__INCLUDED_)
//////////////////////////////////////////////////////////////////////
//
//			T H E   E N D
//
//////////////////////////////////////////////////////////////////////
