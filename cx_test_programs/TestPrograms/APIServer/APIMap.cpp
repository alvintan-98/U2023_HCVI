// APIMap.cpp: implementation of the CAPIMap class.
//
//////////////////////////////////////////////////////////////////////

#include "StdAfx.h"
#include "APIMap.h"
#include "APIWrap.h"
#include "Output.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CAPIMap::CAPIMap()
{
}

CAPIMap::~CAPIMap()
{
}

// Expected format: command [param1] [param2] ... [paramN]
FuncPointer CAPIMap::FindAPI( const char *str ) const
{
	const_iterator icmd = find( str );

	if ( icmd != end() )
		return icmd->second;	// return pointer to function associated with the command

	COutput::LogError( "Unrecognized command: %s\n", str );

	return 0;
}

bool CAPIMap::Execute( char *str, CAPIServer &APIServer ) const
{
	const char *cmdpar = CStr::NextWord( str );
	FuncPointer fp = FindAPI( str );

	if ( fp )
		return fp( cmdpar, APIServer );	// execute function associated with the command

	return false;
}
