// CAPIServer.h: interface for the CAPIServer class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_CAPISERVER_H__CFCF5FA1_BC64_42F3_A319_BEDE805EAE9C__INCLUDED_)
#define AFX_CAPISERVER_H__CFCF5FA1_BC64_42F3_A319_BEDE805EAE9C__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "TesterAPIWrap.h"
#include "ServerAPIWrap.h"
#include "APIQueue.h"
#include "APIMap.h"
#include "Server.h"

class CAPIServer :
	public CServerAPIWrap, 
	public CTesterAPIWrap,
	public CServer
{
	CAPIMap			m_APIMap;
	CAPIQueueMap	m_QMap;

	void AddAPItoMap();

public:
	CAPIServer();
	virtual ~CAPIServer();

	void Run();
	bool QueueAdd( char *buf );
	bool QueueRun( char *buf );
	bool QueueClr( char *buf );
};

#endif // !defined(AFX_CAPISERVER_H__CFCF5FA1_BC64_42F3_A319_BEDE805EAE9C__INCLUDED_)
