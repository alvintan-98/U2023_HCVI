// CAPIServer.cpp: implementation of the CAPIServer class.
//
//////////////////////////////////////////////////////////////////////

#include "StdAfx.h"
#include "CAPIServer.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CAPIServer::CAPIServer()
{
	AddAPItoMap();
}

CAPIServer::~CAPIServer()
{
}


void CAPIServer::AddAPItoMap()
{
	// Should call this function for all base classes for them to add their APIs to common map
	CTesterAPIWrap::AddAPItoMap( m_APIMap );
	CServerAPIWrap::AddAPItoMap( m_APIMap );
}


void CAPIServer::Run()
{
	while ( IsOnline() )
	{
		if ( !Init() )
			return;

		while ( IsOnline() && Querry() )
			m_APIMap.Execute( m_strBuf, *this );
	}
}


bool CAPIServer::QueueAdd( char *buf )
{
	return m_QMap.Add( buf, m_APIMap );
}


bool CAPIServer::QueueRun( char *buf )
{
	return m_QMap.Run( buf, *this );
}


bool CAPIServer::QueueClr( char *buf )
{
	return m_QMap.Clr( buf );
}
