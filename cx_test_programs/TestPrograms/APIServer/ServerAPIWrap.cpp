// ServerAPIWrap.cpp: implementation of the CServerAPIWrap class.
//
//////////////////////////////////////////////////////////////////////

#include "StdAfx.h"
#include "CAPIServer.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CServerAPIWrap::CServerAPIWrap()
{

}

CServerAPIWrap::~CServerAPIWrap()
{

}


void CServerAPIWrap::AddAPItoMap( CAPIMap &apimap )
{
	apimap.insert( FuncMap::value_type("QueueAdd",(FuncPointer)QueueAdd) );
	apimap.insert( FuncMap::value_type("QueueRun",(FuncPointer)QueueRun) );
	apimap.insert( FuncMap::value_type("QueueClr",(FuncPointer)QueueClr) );
	apimap.insert( FuncMap::value_type("Shutdown",(FuncPointer)Shutdown) );
	apimap.insert( FuncMap::value_type("CheckByteOrder",(FuncPointer)CheckByteOrder) );
}


bool CServerAPIWrap::QueueAdd( const char *buf, CAPIServer &APIServer )
{
	bool sts = APIServer.QueueAdd( const_cast<char*>(buf) );
	APIServer.SendStatus( sts );
	return sts;
}


bool CServerAPIWrap::QueueRun( const char *buf, CAPIServer &APIServer )
{
	return APIServer.QueueRun( const_cast<char*>(buf) );
}


bool CServerAPIWrap::QueueClr( const char *buf, CAPIServer &APIServer )
{
	bool sts = APIServer.QueueClr( const_cast<char*>(buf) );
	APIServer.SendStatus( sts );
	return sts;
}


bool CServerAPIWrap::Shutdown( const char *buf, CAPIServer &APIServer )
{
	CServer(APIServer).Shutdown();
	return true;
}


bool CServerAPIWrap::CheckByteOrder( const char *buf, CAPIServer &APIServer )
{
	long unit = 0x0001;
	return APIServer.SendValue( unit );
}
