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

#if !defined(AFX_MSGIPC_H__9B6E9E94_A2B2_4EB5_8FCF_EE320ED8371D__INCLUDED_)
#define AFX_MSGIPC_H__9B6E9E94_A2B2_4EB5_8FCF_EE320ED8371D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

// Library includes
#include <stdio.h>
#include <stdlib.h>
#include <string>

// Program includes
#include "fdstypes.h"
#include "ipc.h"
#include "sdr.h"
#include "gwgem.h"

class CMsgIpc : public CIpc
{
public:

	enum MsgTag_e
	{
		MsgTermService,
		MsgRemoteCmd
	};

	enum RemoteCmd_e
	{
		Start,
		Start_lot,
		Pause,
		Resume,
		Abort_load,
		PPSelect,
		Local,
		Unload,
		RestartTester,
		Shutdown,
		Reset,
		NoCommand
	};

	struct RemoteCmdMsg_t
	{
		RemoteCmd_e		cmd;
		int				iParams;
	};

	struct RemoteCmdTab_t
	{
		const char *			pcText;
		RemoteCmd_e		eType;
	};

	static RemoteCmdTab_t m_RemoteCmdTab[];

	class CClientIf
	{
	public:
		virtual ~CClientIf() {}

		virtual void 
		noteTermService
		(
			const std::string& strText
		) = 0;

		virtual void 
		noteRemoteCmd
		(
			const RemoteCmd_e		cmd,			///< remote command enum
			const StringList_T&		slParams		///< vector list of string params
		) = 0;
	};

	CMsgIpc(CIpc::IpcRole role, CClientIf * pClient= NULL );
	virtual ~CMsgIpc();

	//////////////////////////////////////////////////////////////////////
	/// decode remote command. 
	///
	/// \return		CMsgIpc::RemoteCmd_e enum
	//////////////////////////////////////////////////////////////////////
	static const RemoteCmd_e
	lookupRemoteCmd
	(
		char *			pcText
	);

	//////////////////////////////////////////////////////////////////////
	/// Send terminal message to gem
	///
	/// \return		none
	//////////////////////////////////////////////////////////////////////
	void
	noteTermService
	(
		const std::string& strText
	);

	//////////////////////////////////////////////////////////////////////
	/// Send terminal message to gem
	///
	/// \return		none
	//////////////////////////////////////////////////////////////////////
	void
	noteRemoteCmd
	(
		const RemoteCmd_e		cmd				///< remote command enum
	);

	void
	noteRemoteCmd
	(
		const RemoteCmd_e		cmd,			///< remote command enum
		StringList_T&			slParams		///< vector list of string params
	);

	//////////////////////////////////////////////////////////////////////
	/// Process incoming message
	///
	/// \return		true if message read ok, false otherwise
	//////////////////////////////////////////////////////////////////////
	bool 
	process
	(
		void
	);

private:
	CClientIf *			m_pClient;
};

#endif // !defined(AFX_MSGIPC_H__9B6E9E94_A2B2_4EB5_8FCF_EE320ED8371D__INCLUDED_)
