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

#if !defined(AFX_EXTIPC_H__18525FBF_E9D4_40E3_AEE3_B5F5151693A2__INCLUDED_)
#define AFX_EXTIPC_H__18525FBF_E9D4_40E3_AEE3_B5F5151693A2__INCLUDED_

// Library includes
#include <stdio.h>
#include <stdlib.h>

// Program includes
#include "fdstypes.h"
#include "ipc.h"

class CExtIpc : public CIpc
{
public:
	struct StateMsg_t
	{
		int				iOld;
		int				iNew;

		StateMsg_t
		(
			int i1, 
			int i2
		)
		:
			iOld(i1),
			iNew(i2)
		{
		};
		StateMsg_t
		(
		)
		:
			iOld(-1),
			iNew(-1)
		{
		};
	};

	enum MsgTag_e
	{
		MsgLink,
		MsgControl,
		MsgSpool,
		MsgEC
	};

	class CClientIf
	{
	public:
		virtual ~CClientIf() {}

		virtual void 
		noteSpoolState
		(
			const StateMsg_t &	pnewState
		) = 0;

		virtual void 
		noteLinkState
		(
			const StateMsg_t &	pnewState
		) = 0;

		virtual void 
		noteControlState
		(
			const StateMsg_t &	pnewState
		) = 0;

		virtual void 
		noteECChange
		(
			const int 			iVid
		) = 0;
	};

	CExtIpc(CIpc::IpcRole role, CClientIf * pClient= NULL );
	virtual ~CExtIpc();

	bool 
	process
	(
		void
	);

	void 
	noteSpoolState
	(
		int iOld,
		int iNew
	);

	void 
	noteControlState
	(
		int iOld,
		int iNew
	);

	void 
	noteLinkState
	(
		int iOld,
		int iNew
	);

	void 
	noteECChange
	(
		int iVid
	);

private:
	CClientIf *			m_pClient;
};

#endif // !defined(AFX_EXTIPC_H__18525FBF_E9D4_40E3_AEE3_B5F5151693A2__INCLUDED_)

//////////////////////////////////////////////////////////////////////
//
//			T H E   E N D
//
//////////////////////////////////////////////////////////////////////
