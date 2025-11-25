// Output.h: interface for the COutput class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_OUTPUT_H__6ECCE10F_4906_4E8E_BD81_6F4186D7FAA1__INCLUDED_)
#define AFX_OUTPUT_H__6ECCE10F_4906_4E8E_BD81_6F4186D7FAA1__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "UnitConvert.h"


class COutput  
{
	const static char m_strProgName[];
	const static char m_strLogFormat[];
	static char m_strBuf[128];
	static unsigned int m_iVerbosity;

public:
	COutput();

	enum eVerbosityLevel { vlSilent, vlError, vlWarning, vlCommand, vlResult, vlDebug };

	static void SetVerbosityLevel( unsigned int verbosity );

	static bool Log( int testINumber, const char *testName, const char *comment = "" );
	static bool Log( const char *testName, const char *comment = "" );
	static bool Log( const char *testName, double value, double min, double max, STI_UNITS units, const char *comment = "" );
	static bool Log( const char *testName, double value, STI_UNITS units, const char *comment = "" );
	static void LogFormatted( unsigned int verbosity, const char *format, ... );
	static void LogError( const char *format, ... );
};

#endif // !defined(AFX_OUTPUT_H__6ECCE10F_4906_4E8E_BD81_6F4186D7FAA1__INCLUDED_)
