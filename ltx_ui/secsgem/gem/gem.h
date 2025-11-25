/** \file
 **************************************************************************************************
 *
 * ABSTRACT:		
 *
 * FILE NAME:		$Workfile: log.h $
 *
 * FILE VERSION:	$Revision: 1.2 $  $Date: 2004/09/24 14:14:18 $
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
#if !defined(CGEM_H)
#define CGEM_H

// Library includes
#include <stdio.h>
#include <stdlib.h>
#include <string>

using namespace std;

// Program includes
#include "fdstypes.h"
#include "gemtypes.h"
#include "ipc.h"
#include "ExtIpc.h"
#include "MsgIpc.h"
#include "GemControlImp.h"
#include "GemNotifyImp.h"
#include "ltxTSEM.h"

// EVX includes
#include "evxa/EVXA.hxx"
#include "evxa/TesterConnection.hxx"
#include "evxa/TestheadConnection.hxx"
#include "evxa/ProgramControl.hxx"
#include "evxa/StateNotification.hxx" 
#include "evxa/EVX_Types.hxx"
#include "evxa/EVX_Streams.hxx"
#include "evxa/EVXA_Structs.hxx"
#include "evxa/alarms_def.hxx"

// forward decls

// local scope vars
extern char *				g_szPath;


/// A class to register for gem notifications 
class CGem : CExtIpc::CClientIf,  CMsgIpc::CClientIf, GemControlImp::CClientIf, ltxTSEM::CClientIf
{
private:

	CGem& operator= (const CGem&);

	CExtIpc *			m_pExtIpc;
	CMsgIpc *			m_pMsgIpc;
	GemControlImp *		m_pControl;
	GemNotifyImp *		m_pNotify;
	bool				m_blSECSRunning;
	ltxTSEM				m_tsem;

	struct
	{
		std::string			strPPID;
		int					iHandle;
	} m_ppData;

	std::set<ALARM_TYPE>m_alarms;
	std::string			m_strTester;
	int					m_iHead;

public:
#ifndef LINUX_TARGET
        friend
#else
        // Make the GCC 4.x compiler happy, friends no longer work as
        // declarations.
        friend class evxaNotify;
#endif
	class evxaNotify : public StateNotification
	{
	private:
		CGem *					m_pGem;

	public:
		evxaNotify
		(
			CGem *					pGem,
			TestheadConnection *	pTesthead
		);
		virtual ~evxaNotify() {}

		void 
		programChange
		(
			const EVX_PROGRAM_STATE	state, 
			const char *			szMsg
		);

		void 
		programRunDone
		(
			const int				iSize,
			int						aiSite	[],
			int						aiSerial[],
			int						aiSWbin	[],
			int						aiHWbin	[],
			int						aiPass	[],
			unsigned long			ulDspStatus
		);

		void 
		dlogChange
		(
			const EVX_DLOG_STATE	state
		);

		void 
		restartTester
	        (
		        void
	        );

		void 
		tcBooting
		(
			void
		);

		void 
		testerReady
		(
			void
		);

		void 
		waferChange
		(
                        const EVX_WAFER_STATE wafer_state,
                        const char *wafer_id
		);

		void
		lotChange
		(
                        const EVX_LOT_STATE lot_state,
			const char *lot_id
		);

		void
		alarmChange
		(
                        const EVX_ALARM_STATE alarm_state,
			const ALARM_TYPE		/* alarmType */, 
			const long			/* timeOccurred */, 
			const char *			/* description */
		);

		void 
		testerStateChange
		(
			const EVX_TESTER_STATE tester_state
		);

	};


	virtual GEMStatus
	checkTesterName
	(
		const char *	szTester					///< char ptr to tester name
	);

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
	AckMsgReceived
	(
		void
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
	noteTermService
	(
		const std::string& strText
	);
	
	void 
	noteRemoteCmd
	(
		const CMsgIpc::RemoteCmd_e		cmd,			///< remote command enum
		const StringList_T&				slParams		///< vector list of string params
	);

	void
	noteSpoolState
	(
		const CExtIpc::StateMsg_t &	pnewState
	);

	void 
	noteLinkState
	(
		const CExtIpc::StateMsg_t &	pnewState
	);

	void 
	noteControlState
	(
		const CExtIpc::StateMsg_t &	pnewState
	);

	void 
	noteProgramLoad
	(
		const char *progName
	);

        void 
	noteProgramLoadAbort
	(
	);
	
	void 
	noteECChange
	(
		const int 					iVid
	);
	
	///	Contructor. Will create connection to GEM.
	///
	/// \return		None
	CGem
	(
	);

	///	Default destructor
	///
	/// \return		None
    virtual ~CGem();

	/// Initialise
	///
	/// \return		
	bool
	initialise
	(
		const char *		pcConfig,
		const char *		pcTester,
		int					iHead
	);

	bool
	shutdown
	(
		const char *		pcConfig
	);

	bool 
	startGWGEM
	(
		const char *		pcPath
	);

	bool 
	stopGWGEM
	(
		const char *		pcPath
	);

	bool
	process
	(
		void
	);

	/// Main message loop. Handle messages from ext,msg,ecs
	///
	/// \return		GEMStatus
	bool
	messageLoop
	(
		void
	);

	/// Handle api request
	///
	/// \return		true if connection closed / false otherwise
	bool
	handleApi
	(
		void
	);

	/// Handle stdin
	///
	/// \return		
	bool
	handleStdin
	(
		int					fd
	);

	virtual void 
	handleResume
	(
		void
	){}

	virtual void 
	handleRestart
	(
		void
	);

	virtual void 
	reportTSEMChange
	(
		int					iOld,
		int					iNew,
		int					iEvent
	);

	bool
	connect
	(
		int					iCnt,
		int					iDly
	);

	void
	disconnect
	(
		void
	);

	void
	checkPP
	(
		void
        );

        bool
	initPPDir
	(
	        const char *pcPPDir
	);

	bool
	getPPDir
	(
    		std::string &ppdir
	);
};

#endif /* CGEM_H */

/**************************************************************************************************
 *
 *			T H E   E N D
 *
 **************************************************************************************************
 */
