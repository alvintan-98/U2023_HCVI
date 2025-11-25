// APIQueue.cpp: implementation of the CAPIQueue class.
//
//////////////////////////////////////////////////////////////////////

#include "StdAfx.h"
#include "APIQueue.h"
#include <assert.h>

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CAPIQueueItem::CAPIQueueItem()
{
	m_pAPI = 0;
}

CAPIQueueItem::CAPIQueueItem( FuncPointer fp, const char *par ) :
	m_pAPI(fp), m_strParams(par)
{
}

CAPIQueueItem::~CAPIQueueItem()
{
}

bool CAPIQueueItem::Run( CAPIServer &APIServer ) const
{
	return m_pAPI( m_strParams.GetBuf(), APIServer );
}


CAPIQueue::CAPIQueue()
{
}

CAPIQueue::~CAPIQueue()
{
}

bool CAPIQueue::Add( char *str, const CAPIMap &apimap )
{
	const char *cmdpar = CStr::NextWord( str );
	FuncPointer fp = apimap.FindAPI( str );

	if ( fp )
	{
		push_back( CAPIQueueItem(fp, cmdpar) );
		return true;
	} else
		return false;
}

bool CAPIQueue::Run( CAPIServer &APIServer ) const
{
	bool retval = true;

	for ( const_iterator i = begin();  i != end();  i++ )
	{
		retval = retval  &&  i->Run( APIServer );
	}

	return retval;
}



CAPIQueueMap::CAPIQueueMap()
{
}

CAPIQueueMap::~CAPIQueueMap()
{
}

bool CAPIQueueMap::Add( char *str, const CAPIMap &apimap )
{
	const char *apicmd = CStr::NextWord( str );

	if ( !apicmd )
		return false;

	iterator i = find( str );

	if ( i == end() )
	{
		std::pair<iterator, bool> retval = insert( value_type(str,CAPIQueue()) );
		assert( retval.second );
		i = retval.first;
	}

	i->second.Add( const_cast<char*>(apicmd), apimap );

	return true;
}


bool CAPIQueueMap::Run( char *str, CAPIServer &APIServer ) const
{
	const char *params = CStr::NextWord( str );
	const_iterator i = find( str );

	if ( i != end() )
		return i->second.Run( APIServer );
	else
		return false;
}


bool CAPIQueueMap::Clr( char *str )
{
	const char *params = CStr::NextWord( str );
	iterator i = find( str );

	if ( i != end() )
		erase( i );

	return true;
}
