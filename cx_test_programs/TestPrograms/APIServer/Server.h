// Server.h: interface for the CServer class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SERVER_H__7777C3F3_78CB_46F6_9B33_4E9AB3A35B76__INCLUDED_)
#define AFX_SERVER_H__7777C3F3_78CB_46F6_9B33_4E9AB3A35B76__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "platform_sockets.h"

class CServer
{
	bool	m_bStayOnline;
	SOCKET	m_Socket;

	bool SendArray( const void *arr, const unsigned long typesize, const unsigned long n_elem ) const;

protected:
	static const unsigned int m_iBufLen;
	char	*m_strBuf;

public:
	CServer();
	virtual ~CServer();

	bool Init();
	bool Querry();
	bool IsOnline() const {return m_bStayOnline;}
	void Shutdown();

	bool SendClient( const char *buf, const unsigned long sz ) const;
	bool SendStr( const char *buf ) const;
	bool SendArray( const float *arr, const unsigned long n_elem ) const;
	bool SendArray( const long *arr, const unsigned long n_elem ) const;
	bool SendValue( const long var ) const;
	bool SendValue( const float var ) const;
	bool SendStatus( const bool sts ) const;
};

#endif // !defined(AFX_SERVER_H__7777C3F3_78CB_46F6_9B33_4E9AB3A35B76__INCLUDED_)
