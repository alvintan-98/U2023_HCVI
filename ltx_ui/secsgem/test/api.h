// CApi.h: interface for the CApi class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_CApi_H__40B25E8B_A8B3_4ADC_86C4_5E5C4440E1AA__INCLUDED_)
#define AFX_CApi_H__40B25E8B_A8B3_4ADC_86C4_5E5C4440E1AA__INCLUDED_

// Library includes
#include <stdio.h>
#include <stdlib.h>
#include <string>

// Program includes
#include "fdstypes.h"
#include "gemtypes.h"
#include "GemControlImp.h"
#include "GemNotifyImp.h"

class CApi : GemControlImp::CClientIf
{
private:
	GemControlImp *		m_pControl;
	GemNotifyImp *		m_pNotify;

public:
	CApi();
	virtual ~CApi();

	virtual GEMStatus
	checkTesterName
	(
		const char *	szTester					///< char ptr to tester name
	)
	{
		return GEM_GOOD;
	}
	virtual GEMStatus
	AckMsgReceived
	(
		void
	)
	{
		return GEM_GOOD;
	}

	virtual GEMStatus
	GetRecipeList
	(
		StringList_T&	recipeList					///< reference to vector list of strings
	);

	virtual GEMStatus 
	UploadRecipe
	(
		const char *	pcPPID						///< char ptr to ppid
	);

	virtual GEMStatus
	DownloadRecipe
	(
		const char *	pcPPID						///< char ptr to ppid
	);

	virtual GEMStatus
	CreateRecipe
	(
		const char *	pcPPID,						///< char ptr to ppid
		const char *	pcPPBody					///< char ptr to pp body
	);

	virtual GEMStatus
	DeleteRecipe
	(
		const char *	pcPPID						///< char ptr to ppid
	);

	virtual GEMStatus
	LoadRecipe
	(
		const char *	pcPPID						///< char ptr to ppid
	);

        virtual GEMStatus
	SelectRecipe
	(
		const char *	pcPPID,						///< char ptr to ppid
		std::string&	strPath						///< ref to string for path
        );
    
	virtual GEMStatus
	OpenRecipe
	(
		const char *	pcPPID,						///< char ptr to ppid
		std::string&	strPath						///< ref to string for path
	);
					
	virtual GEMStatus
	CloseRecipe
	(
		const char *	pcPPID						///< char ptr to ppid
	);
	
	virtual GEMStatus
	SendMsgToHost	
	(
		const char *	pcMessage					///< char * ptr to c string
	);

	virtual GEMStatus
	GetLinkState
	(
		int&			istate
	);

	virtual GEMStatus
	GetDefaultLinkState
	(
		int&			istate
	);
	
	virtual GEMStatus
	GetControlState
	(
		int&			istate
	);

	virtual GEMStatus 
	GetDefaultControlState
	(
		int&			istate
	);
	
	virtual GEMStatus
	GetSpoolState
	(
		int&			istate
	);

	virtual GEMStatus
	SetLinkState
	(
		bool			blEnabled					///< bool true=enabled false=disabled
	);
	
	virtual GEMStatus
	SetDefaultLinkState
	(
		bool			blEnabled					///< bool true=enabled false=disabled
	);

	virtual GEMStatus
	SetControlState
	(
		OnlineState_T	state					///< set online or offline
	);

	virtual GEMStatus
	SetControlState
	(
		OnlineSubState_T state					///< set local or remote
	);

	virtual GEMStatus
	SetDefaultControlState	
	(
		ControlState_T	state					///< set default state (1-5)
	);

	void
	messageLoop
	(
		void
	);

	bool
	handleStdin
	(
		int					fd
	);
};

#endif // !defined(AFX_API_H__40B25E8B_A8B3_4ADC_86C4_5E5C4440E1AA__INCLUDED_)
