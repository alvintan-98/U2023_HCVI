// Str.cpp: implementation of the CStr class.
//
//////////////////////////////////////////////////////////////////////

#include "StdAfx.h"
#include "String.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CStr::CStr()
{
	m_str = 0;
}

CStr::CStr( const char *str )
{
	m_str = new char[strlen(str) + 1];
	strcpy( m_str, str );
}

CStr::CStr( const CStr& str )
{
	m_str = new char[strlen(str.m_str) + 1];
	strcpy( m_str, str.m_str );
}

CStr::~CStr()
{
	if ( m_str )
		delete[] m_str;
}

CStr& CStr::operator=( const CStr& str )
{
	m_str = new char[strlen(str.m_str) + 1];
	strcpy( m_str, str.m_str );
	return *this;
}

bool CStr::operator<( const CStr& str ) const
{
	return strcmp( m_str, str.m_str ) < 0;
}


// NOTE: changes first found token character to '\0', thus dividing initial string into two
const char *CStr::NextWord( char *str )
{
        char* l;
	const char tokens[] = " \t\r\n";
	str = strtok_r( str, tokens, &l );		// find first word
	str = strtok_r( 0, "\0", &l );			// find next token

	if ( str )
		str = &(str[strspn(str, tokens)]);	// omit leading blanks before next word
	
	return str;
}
