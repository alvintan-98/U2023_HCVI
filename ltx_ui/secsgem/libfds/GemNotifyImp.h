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

#if !defined(AFX_GEMNOTIFYIMP_H__5F133547_DABE_484C_B4D4_2E5BCAA3FDE4__INCLUDED_)
#define AFX_GEMNOTIFYIMP_H__5F133547_DABE_484C_B4D4_2E5BCAA3FDE4__INCLUDED_

// Library includes

// Program includes
#include "gemtypes.h"
#include "ipc.h"
#include "gemnotify.h"

class GemNotifyImp : public CIpc
{
public:

	enum MsgTag_e
	{
		NfyControlState,
		NfyLinkState,
		NfySpoolState,
		NfyTerminalMsg,
    		NfyProgramLoad,
                NfyProgramLoadAbort
	};

	GemNotifyImp( CIpc::IpcRole role, GemNotify * pClient = NULL );
	virtual ~GemNotifyImp();

	///	Request socket file desc. Use in select() call.
	///
	/// \return		file descriptor for socket
	int 
	GetSocketId
	(
		void
	);

	///	Handle notification request from GEM. Will process socket and callback
	/// on appropriate Note member function.
	///
	/// \return		GEMStatus
	GEMStatus
	Respond
	(
		int	iSocketId							///< int file descriptor
	);

	/// Request last status code
	///
	/// \return		GEMStatus value set from previous api call
	GEMStatus
	GetStatus
	(
		void
	);

	/// Notify terminal message from host.
	///
	/// \return		none
	void 
	NoteTerminalMessage
	(
		const char *		pcMessage			///< char ptr to c string
	);

	/// Notify link state change
	///
	/// \return		none
	void
	NoteLinkState
	(
		const LinkState_T	linkState			///< new link state (0-2)
	);

	/// Notify control state change
	///
	/// \return		none
	void
	NoteControlState
	(
		const ControlState_T controlState		///< new control state (1-5)
	);

	/// Notify spool state change
	///
	/// \return		none
	void
	NoteSpoolState
	(
		const SpoolState_T spoolState			///< new spool state (0-1)
	);

        /// Notify program load request
        ///
        /// \return		none
        void
        NoteProgramLoad
        (
                const char *progName
        );

        /// Notify program load abort request
        ///
        /// \return		none
        void
        NoteProgramLoadAbort
        (
        );
            
	//////////////////////////////////////////////////////////////////////
	/// check that requested tester matches actual
	///
	/// \return		GEMStatus
	//////////////////////////////////////////////////////////////////////
	GEMStatus
        checkTesterName
	(
		const char * szTester				///< char ptr tester name
	);

private:
	GemNotify *			m_pClient;
	GEMStatus			m_status;
};

#endif // !defined(AFX_GEMNOTIFYIMP_H__5F133547_DABE_484C_B4D4_2E5BCAA3FDE4__INCLUDED_)
//////////////////////////////////////////////////////////////////////
//
//			T H E   E N D
//
//////////////////////////////////////////////////////////////////////
