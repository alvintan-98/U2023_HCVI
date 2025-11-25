// ServerAPIWrap.h: interface for the CServerAPIWrap class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SERVERAPIWRAP_H__9D31983C_44B5_415A_9590_989FCABD8D35__INCLUDED_)
#define AFX_SERVERAPIWRAP_H__9D31983C_44B5_415A_9590_989FCABD8D35__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "APIWrap.h"

class CAPIServer;

class CServerAPIWrap : protected CAPIWrap
{
	static bool QueueAdd( const char *buf, CAPIServer &APIServer );
	static bool QueueRun( const char *buf, CAPIServer &APIServer );
	static bool QueueClr( const char *buf, CAPIServer &APIServer );
	static bool Shutdown( const char *buf, CAPIServer &APIServer );
	static bool CheckByteOrder( const char *buf, CAPIServer &APIServer );

public:
	CServerAPIWrap();
	virtual ~CServerAPIWrap();

	void AddAPItoMap( CAPIMap &apimap );
};

#endif // !defined(AFX_SERVERAPIWRAP_H__9D31983C_44B5_415A_9590_989FCABD8D35__INCLUDED_)
