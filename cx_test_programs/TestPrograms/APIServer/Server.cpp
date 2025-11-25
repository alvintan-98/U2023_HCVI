// Server.cpp: implementation of the CServer class.
//
//////////////////////////////////////////////////////////////////////

#include <stdlib.h>
#include <netdb.h>
#include "StdAfx.h"
#include "Server.h"
#include "Output.h"
#include "APIWrap.h"
#include "TestExecApi.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

const unsigned int CServer::m_iBufLen = 65536;

CServer::CServer()
{
	m_strBuf = new char[m_iBufLen];
	m_bStayOnline = true;
	m_Socket = INVALID_SOCKET;
}

CServer::~CServer()
{
	if ( m_Socket != INVALID_SOCKET )
		platform_closesocket( m_Socket );

	delete[] m_strBuf;
}

bool CServer::Init()
{
	if ( m_Socket != INVALID_SOCKET )
		platform_closesocket( m_Socket );

	if ( !platform_socketsinit() )
		return false;

	unsigned long port = GetModeVarInt( "Port" );
	COutput::SetVerbosityLevel( GetModeVarInt("Verbosity") );

	char buf_prot[1024];
	int rc, err;
	struct protoent protoent;
	struct protoent *pProto;

	rc = getprotobyname_r("tcp", &protoent, buf_host, 1024, &pProto, &err);

	if (0 != rc || NULL == pProto)
	{
		perror("CServer::Init : getprotobyname_r");
		return false;
	}

	const unsigned long MAX_NODE_NAME_LEN = 64;
	char strMachineName[MAX_NODE_NAME_LEN] = {0};

	gethostname( strMachineName, MAX_NODE_NAME_LEN );

	char buf_host[1024];
	rc = 0, err = 0;
	struct hostent hbuf;
	struct hostent *host_ptr;

	rc = gethostbyname_r(strMachineName, &hbuf, buf_host, 1024, &host_ptr, &err);

	if (0 != rc || NULL == host_ptr)
	{
		perror("CServer::Init : gethostbyname_r");
		return false;
	}

	struct sockaddr_in socketname;
	socketname.sin_family = AF_INET;
	socketname.sin_port = htons( port );
	memcpy( (char*)&socketname.sin_addr, host_ptr->h_addr, host_ptr->h_length );
	memset( socketname.sin_zero, 0, 8 );

	m_Socket = socket( AF_INET, SOCK_STREAM, pProto->p_proto );

	if ( m_Socket < 0 )
	{
		COutput::LogError( "can't open socket" );
		return false;
	}

	if ( bind(m_Socket, (struct sockaddr*)&socketname, sizeof(socketname)) < 0 )
	{
		COutput::LogError( "can't bind to socket" );
		return false;
	}

	if ( listen(m_Socket, 1) )
	{
		COutput::LogError( "can't start listening socket" );
		return false;
	}

	struct sockaddr_in caller;
	int fromlen = sizeof(struct sockaddr_in);
	COutput::LogFormatted( COutput::vlDebug, "listening port %d", ntohs(socketname.sin_port) );
	SOCKET cnct = accept( m_Socket, (struct sockaddr*)&caller, &fromlen );
	COutput::LogFormatted( COutput::vlError, "accepted connection on port %d", ntohs(socketname.sin_port) );

	if ( cnct < 0 )
	{
		COutput::LogError( "can't accept connections on port %d", ntohs(socketname.sin_port) );
		return false;
	}

	platform_closesocket( m_Socket );
	m_Socket = cnct;

	return true;
}


bool CServer::Querry()
{
	long retval = recv( m_Socket, m_strBuf, m_iBufLen, 0 );

	if ( retval <= 0 )
	{
		COutput::Log( "connection closed" );
		return false;
	}

	m_strBuf[retval] = 0;

	return true;
}


void CServer::Shutdown()
{
	m_bStayOnline = false;
}


bool CServer::SendClient( const char *buf, const unsigned long sz ) const
{
	unsigned long n = send( m_Socket, buf, sz, 0 );

	if ( n != sz ) {
		COutput::LogError( "Sending error: sent %d bytes instead of %d\n", n, sz );
		return false;
	} else
		return true;
}


bool CServer::SendStr( const char *buf ) const
{
	return SendClient( buf, strlen(buf)+1 );
}


bool CServer::SendArray( const void *arr, const unsigned long typesize, const unsigned long n_elem ) const
{
	return SendClient( (const char*)arr, typesize*n_elem );
}


bool CServer:: SendArray( const float *arr, const unsigned long n_elem ) const
{
	return SendArray( arr, sizeof(float), n_elem );
}


bool CServer::SendArray( const long *arr, const unsigned long n_elem ) const
{
	return SendArray( arr, sizeof(long), n_elem );
}


bool CServer::SendValue( const long var ) const
{
	const unsigned long sz = 2*sizeof(long);
	char response[sz];
	((long*)response)[0] = sizeof(long);
	memcpy( &response[sizeof(long)], &var, sizeof(long) );

	return SendClient( response, sz );
}


bool CServer::SendValue( const float var ) const
{
	const unsigned long sz = sizeof(long)+sizeof(float);
	char response[sz];
	((long*)response)[0] = sizeof(float);
	memcpy( &response[sizeof(long)], &var, sizeof(float) );

	return SendClient( response, sz );
}


bool CServer::SendStatus( const bool sts ) const
{
	if ( sts )
		return SendValue( 1L );
	else
		return SendValue( 0L );
}
