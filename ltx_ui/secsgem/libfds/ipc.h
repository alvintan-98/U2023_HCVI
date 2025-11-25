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
#if !defined(CIPC_H)
#define CIPC_H

// Library includes
#include <stdio.h>
#include <stdlib.h>
#include <string>

// Program includes
#include "fdstypes.h"
#include "gemtypes.h"
#include "IpcMsg.h"

/// A class to register for gem notifications 
class CIpc
{
public:

	/// connection states
	enum IpcState
	{
		ipcNone,
		ipcListen,
		ipcConnected,
		ipcFailed
	};

	///	defines which end of ipc connection.
	enum IpcRole
	{
		ipcClient,
		ipcServer
	};

	///	defines what socket type to use.
	enum IpcType
	{
		local,
		internet
	};

private:
	CIpc& operator= (const CIpc&);

	int					m_ifd;			///< file desc for socket connection
	int					m_ifdClient;	///< file desc for socket connection

	std::string			m_strName;
	IpcRole				m_eRole;
	IpcState			m_eState;

public:

	struct dataMsg_t
	{
		int					iStatus;
		int					iData;
	};

	///	Contructor. Will create an IPC connection endpoint
	///
	/// \return		None
	CIpc
	(
		std::string		&strName,
		IpcRole			eRole
	);

	///	Contructor. Will create an IPC connection endpoint
	///
	/// \return		None
	CIpc
	(
		const char *			pcName,
		IpcRole			eRole
	);

	///	Default destructor
	///
	/// \return		None
    virtual ~CIpc();

	/// Send message
	///
	/// \return		number of chars sent
	int
	send
	(
		const char *	pcMsg,
		int				iLen
	);

	/// Receive message
	///
	/// \return		number of chars received
	int
	recv
	(
		char *			pcMsg,
		int				iLen
	);

	/// Send message
	///
	/// \return		true if msg sent, false otherwise
	bool
	sendMsg
	(
		IpcMsg&			ipcMsg
	);

	/// Send message
	///
	/// \return		true if msg received, false otherwise
	bool
	recvMsg
	(
		IpcMsg&			ipcMsg
	);

	/// Get file desc. Use in select() call
	///
	/// \return		int fd
	int
	getFd
	(
		void
	);

	/// Open connection.
	///
	/// \return		int fd
	int
	open
	(
		void
	);

	/// Close connection.
	///
	/// \return		none
	void
	close
	(
		void
	);

	/// Accept
	///
	/// \return		int fd
	int
	accept
	(
		void
	);

	/// Get state
	///
	/// \return		IpcState
	int
	getState
	(
		void
	);
	
protected:
	//////////////////////////////////////////////////////////////////////
	/// Send command w/ c string param, expect GEMStatus reply
	///
	/// \return		none
	//////////////////////////////////////////////////////////////////////
	void
	sendCString
	(
		const char			cTag,					///< command
		const char *		pcString,				///< char ptr to c string
		int					iStatus = 0				///< status value
	);

	//////////////////////////////////////////////////////////////////////
	/// Send command string param, expect GEMStatus reply
	///
	/// \return		none
	//////////////////////////////////////////////////////////////////////
	void
	sendString
	(
		const char			cTag,					///< command
		const std::string&	strData,				///< string
		int					iStatus = 0				///< status value
	);

	//////////////////////////////////////////////////////////////////////
	/// Send command w/ int param, expect GEMStatus reply
	///
	/// \return		none
	//////////////////////////////////////////////////////////////////////
	void
	sendInt
	(
		const char			cTag,					///< command
		const int			iData,					///< int param
		int					iStatus = 0				///< status value
	);

	//////////////////////////////////////////////////////////////////////
	/// Send command w/ c string list, expect GEMStatus reply
	///
	/// \return		none
	//////////////////////////////////////////////////////////////////////
	void
	sendStringList
	(
		const char			cTag,					///< command
		StringList_T&		stringList,				///< reference to vector list of strings
		int					iStatus = 0				///< status value
	);

	//////////////////////////////////////////////////////////////////////
	/// get standard response
	///
	/// \return		none
	//////////////////////////////////////////////////////////////////////
	void
	sendTag
	(
		const char			cTag					///< command
	);

	//////////////////////////////////////////////////////////////////////
	/// Send command w/ c string param, expect GEMStatus reply
	///
	/// \return		none
	//////////////////////////////////////////////////////////////////////
	int
	getStringListParam
	(
		IpcMsg &			msg,
		StringList_T&		stringList				///< reference to vector list of strings
	);

	//////////////////////////////////////////////////////////////////////
	/// Send command w/ c string param, expect GEMStatus reply
	///
	/// \return		none
	//////////////////////////////////////////////////////////////////////
	int
	getStringParam
	(
		IpcMsg &			msg,
		std::string &		strData					///< string
	);

	//////////////////////////////////////////////////////////////////////
	/// Send command w/ c string param, expect GEMStatus reply
	///
	/// \return		none
	//////////////////////////////////////////////////////////////////////
	int
	getIntParam
	(
		IpcMsg &			msg
	);
};

#endif /* CIPC_H */

/**************************************************************************************************
 *
 *			T H E   E N D
 *
 **************************************************************************************************
 */
