// Output.cpp: implementation of the COutput class.
//
//////////////////////////////////////////////////////////////////////

#include "StdAfx.h"
#include "Output.h"
#include "TestExecApi.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////


const char COutput::m_strProgName[] = "APIServer";
const char COutput::m_strLogFormat[] = "%-81s";
char COutput::m_strBuf[128] = "\0";
unsigned int COutput::m_iVerbosity = COutput::vlError;


COutput::COutput()
{
}


void COutput::SetVerbosityLevel( unsigned int verbosity )
{
	m_iVerbosity = verbosity;
}


bool COutput::Log( int testINumber, const char *testName, const char *comment )
{
	#ifdef WIN32
	return tester->DLog( testINumber, testName, comment ) == TRUE;
	#else
	sprintf( m_strBuf, m_strLogFormat, testName );
	return tester->DLog( testINumber, m_strBuf, comment ) == TRUE;
	#endif
}

bool COutput::Log( const char *testName, const char *comment )
{
	#ifdef WIN32
	return tester->DLog( AUTONUM, testName, comment ) == TRUE;
	#else
	sprintf( m_strBuf, m_strLogFormat, testName );
	return tester->DLog( AUTONUM, m_strBuf, comment ) == TRUE;
	#endif
}


bool COutput::Log( const char *testName, double value, double min, double max, STI_UNITS units, const char *comment )
{
	#ifdef WIN32
	return tester->DLog( AUTONUM, testName, value, min, max, units, comment ) == TRUE;
	#else
	sprintf( m_strBuf, m_strLogFormat, testName );
	return tester->DLog( AUTONUM, m_strBuf, value, min, max, units, comment ) == TRUE;
	#endif
}


bool COutput::Log( const char *testName, double value, STI_UNITS units, const char *comment )
{
	#ifdef WIN32
	return tester->DLog( AUTONUM, testName, value, units, comment ) == TRUE;
	#else
	sprintf( m_strBuf, m_strLogFormat, testName );
	return tester->DLog( AUTONUM, m_strBuf, value, units, comment ) == TRUE;
	#endif
}


void COutput::LogFormatted( unsigned int verbosity, const char *format, ... )
{
	if ( verbosity <= m_iVerbosity )
	{
		va_list args;
		unsigned long sz = strlen(format) > 32 ? 8*strlen(format) : 256;
		char *str = new char[sz];

		va_start( args, format );
		vsprintf( str, format, args );
		va_end( args );

		DLog( AUTONUM, m_strProgName, str );
		delete[] str;
	}
}


void COutput::LogError( const char *format, ... )
{
	va_list args;
	unsigned long sz = strlen(format) > 32 ? 8*strlen(format) : 256;
	char *str = new char[sz];

	va_start( args, format );
	vsprintf( str, format, args );
	va_end( args );

	TraceMessage( str, MESSAGE_TYPE_ERROR, m_strProgName );
	delete[] str;
}
