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
#if !defined(GEMNOTIFY_H)
#define GEMNOTIFY_H

// Library includes

// Program includes
#include "fdstypes.h"
#include "gemtypes.h"

// forward decls
class GemNotifyImp;

/// A class to register for gem notifications 
class GemNotify
{
private:
	GemNotify& operator= (const GemNotify&);
	GemNotifyImp *		pImp;

public:

	///	Contructor. Will create connection to GEM.
	///
	/// \return		None
	GemNotify
	(
	    const char *szTester  ///< char ptr to tester name
	);

	///	Default destructor
	///
	/// \return		None
    virtual ~GemNotify();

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
	virtual void 
	NoteTerminalMessage
	(
		const char *			pcMessage			///< char ptr to c string
	);

	/// Notify link state change
	///
	/// \return		none
	virtual void
	NoteLinkState
	(
		const LinkState_T		linkState			///< new link state (0-2)
	);

	/// Notify control state change
	///
	/// \return		none
	virtual void
	NoteControlState
	(
		const ControlState_T	controlState		///< new control state (1-5)
	);

	/// Notify spool state change
	///
	/// \return		none
	virtual void
	NoteSpoolState
	(
		const SpoolState_T		spoolState			///< new spool state (0-1)
	);

	/// Notify program load request
	///
	/// \return		none
	virtual void
	NoteProgramLoad
	(
		const char *progName
	);

        /// Notify program load abort request
	///
	/// \return		none
	virtual void
	NoteProgramLoadAbort
	(
	);    
};

#endif /* GEMNOTIFY_H */

/**************************************************************************************************
 *
 *			T H E   E N D
 *
 **************************************************************************************************
 */
