/** \file
 **************************************************************************************************
 *
 * ABSTRACT:		Logging and trace module.
 *
 * FILE NAME:		$Workfile: log.h $
 *
 * FILE VERSION:	$Revision: 1.2 $  $Date: 2004/09/24 14:14:39 $
 *
 * PROJECT:			P030620 - LTX SECS GEM Integration
 *
 * REFERENCES:		
 *
 * NOTES:			None.
 *
 * MODIFICATION RECORD:
 *
 * $History: log.h $
 * 
 **************************************************************************************************
 */

/* Library includes
 */
#include <errno.h>
#include <fcntl.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

/* Program includes
 */
#include "fdstypes.h"
#include "common.h"
#include "utils.h"
#include "trace.h"

using namespace std;

CTrace*		CTrace::s_pMe		= NULL;

/** level description
 */
const char *	CTrace::TraceLevelTxt[] = 
{
	"F ",
	"X ",
	"R ",
	"W ",
	"E ",
	"  ",
	"  ",
	"~~"
};

//-----------------------------------------------------------------------------
// Default constructor
//-----------------------------------------------------------------------------
CTrace::CTrace() throw()
{
}

//-----------------------------------------------------------------------------
// normal constructor
//-----------------------------------------------------------------------------
CTrace::CTrace
( 
	FILE *			fpConsole,					/**< log console fp						*/
	const char *	szFile,						/**< log file path						*/
	LogOpenMode_E	Mode,						/**< log file open mode					*/
	bool			tTimeStamp,					/**< time stamp messages or not			*/
	const char *	szIdent						/**< ident string to prefix messages	*/
) throw () : 
m_fpConsole(NULL), m_fpLogFile(NULL), m_tTimeStamp(false)
{
	open(fpConsole,szFile,Mode,tTimeStamp,szIdent);
}

//-----------------------------------------------------------------------------
// Default destructor
//-----------------------------------------------------------------------------
CTrace::~CTrace() throw()
{
}


//-----------------------------------------------------------------------------
// 
//-----------------------------------------------------------------------------
CTrace * 
CTrace::getTrace() 
throw()
{
	return CTrace::s_pMe;
}

//-----------------------------------------------------------------------------
// 
//-----------------------------------------------------------------------------
CTrace *
CTrace::createTrace
( 
	FILE *			fpConsole,					/**< log console fp						*/
	const char *	szFile,						/**< log file path						*/
	LogOpenMode_E	Mode,						/**< log file open mode					*/
	bool			tTimeStamp,					/**< time stamp messages or not			*/
	const char *	szIdent						/**< ident string to prefix messages	*/
)
throw()
{
	if(s_pMe == NULL)
	{
		s_pMe = new CTrace(fpConsole,szFile,Mode,tTimeStamp,szIdent);
	}

	return CTrace::s_pMe;
}

//-----------------------------------------------------------------------------
// 
//-----------------------------------------------------------------------------
bool
CTrace::fileExists
(
	const char *	szPath						/**< ptr to path string			*/
)
throw()
{
	FILE *	fpTest;
	bool	tExists	= false;

	fpTest = fopen( szPath, "r" );
	if ( fpTest != NULL )
	{
		fclose( fpTest );
		tExists = true;
	}

	return tExists;
}

//-----------------------------------------------------------------------------
// 
//-----------------------------------------------------------------------------
bool
CTrace::backupFile
(
	const char *	szPath						/**< ptr to path string			*/
)
throw()
{
	char	szBakPath [ FDS_MAX_PATH ];
	int		iCnt;
	bool	tRetval					= false;

	iCnt = 0;
	while ( iCnt < 10000 )
	{
		sprintf( szBakPath, "%s.%d", szPath, iCnt );
		if ( ! fileExists(szBakPath) )
		{
			break;
		}
	}

	if ( iCnt < 10000 )
	{
		tRetval = ( rename(szPath, szBakPath) == 0 );
	}

	return tRetval;
}
/* backupFile */

//-----------------------------------------------------------------------------
// 
//-----------------------------------------------------------------------------
bool
CTrace::open
(
	FILE *			fpConsole,					/**< log console fp						*/
	const char *	szFile,						/**< log file path						*/
	LogOpenMode_E	Mode,						/**< log file open mode					*/
	bool			tTimeStamp,					/**< time stamp messages or not			*/
	const char *	szIdent						/**< ident string to prefix messages	*/
)
throw() 
{
	int		ii;

	safeStrcpy( m_szIdent, 8, szIdent );
	
	for(ii = strlen(szIdent); ii < 8; ii++)
	{
		m_szIdent[ii] = ' ';
	}
	m_szIdent[8] = '\0';

	if ( fpConsole )
	{
		m_fpConsole = fpConsole;
		m_ConsoleLevel = s_traceDefault;
	}

	m_tTimeStamp = tTimeStamp;

	if ( szFile != NULL)
	{
        char szError[1024];
		const char *	szFopenMode	= NULL;

		switch ( Mode )
		{
			default			  :							break;
			case logopnNew	  :		szFopenMode = "w";	break;
			case logopnAppend :		szFopenMode = "a";	break;
			case logopnBackup :
			{
				if ( !fileExists(szFile) || backupFile(szFile) )
				{
					szFopenMode = "w";
				}
				else
				{
					msgn( TRACE_ERROR, "failed to backup log file %s", szFile, strerror_r(errno, szError, 1024) );
				}
			}
			break;
		}
		/* switch ( Mode ) */

		if ( szFopenMode )
		{
			m_fpLogFile = fopen( szFile, szFopenMode );
			if ( m_fpLogFile != NULL )
			{
				m_LogFileLevel = s_traceDefault;
			}
			else
			{
				msgn( TRACE_ERROR, "failed to open log file %s", szFile, strerror_r(errno, szError, 1024) );
			}
		}
	}

	return (szFile == NULL || m_fpLogFile != NULL);
}
/* logOpen */

//-----------------------------------------------------------------------------
// 
//-----------------------------------------------------------------------------
void
CTrace::close
(
	void
)
throw() 
{
	m_fpConsole = NULL;
	if ( m_fpLogFile )
	{
		fclose( m_fpLogFile );
		m_fpLogFile = NULL;
	}
}
/* logClose */

//-----------------------------------------------------------------------------
// 
//-----------------------------------------------------------------------------
void
CTrace::setLevels
(
	TraceLevel_E	Console,					/**< new console trace level	*/
	TraceLevel_E	LogFile						/**< new log file trace level	*/
)
throw() 
{
	if ( Console != TRACE_NOCHANGE && Console >= s_traceMin && Console <= s_traceMax )
	{
		m_ConsoleLevel = Console;
	}
	if ( LogFile != TRACE_NOCHANGE && LogFile >= s_traceMin && LogFile <= s_traceMax )
	{
		m_LogFileLevel = LogFile;
	}
}
/* logSetLevels */

//-----------------------------------------------------------------------------
// 
//-----------------------------------------------------------------------------
void
CTrace::getLevels
(
	TraceLevel_E *	pConsole,
	TraceLevel_E *	pLogFile
)
throw() 
{
	if ( pConsole )
	{
		*pConsole = m_ConsoleLevel;
	}
	if ( pLogFile )
	{
		*pLogFile = m_LogFileLevel;
	}
}
/* logGetLevels */

//-----------------------------------------------------------------------------
// 
//-----------------------------------------------------------------------------
bool
CTrace::textOut
(
	TraceLevel_E	Level,						/**< trace level	*/
	const char *	szText						/**< text to write	*/
)
throw() 
{
	int		iRetC	= 0;
	int		iRetF	= 0;

	/*  Write to console, if enabled */
	if ( Level <= m_ConsoleLevel  &&  m_fpConsole )
	{
		fprintf( m_fpConsole, szText );
		iRetC = fflush( m_fpConsole );
	}

	/*  Write to log file, if enabled */
	if ( Level <= m_LogFileLevel  &&  m_fpLogFile )
	{
		fprintf( m_fpLogFile, szText );
		iRetF = fflush( m_fpLogFile );
	}

	return (iRetC >= 0 && iRetF >= 0 );
}
/* textOut */

bool
CTrace::outputMsg
(
	TraceLevel_E	Level,						/**< trace level	*/
	const char *	szFormat,					/**< ptr to format string	*/
	...								/**< va args				*/
)
throw() 
{
	va_list		ArgPtr;
	bool		tRetval	= false;

	va_start( ArgPtr, szFormat );
	vsprintf( m_szLogBuf, szFormat, ArgPtr );
	tRetval = textOut( Level, m_szLogBuf); 
	va_end( ArgPtr );

	return ( tRetval );
}
/* textOut */

//-----------------------------------------------------------------------------
// 
//-----------------------------------------------------------------------------
bool
CTrace::outputMsg
(
	TraceLevel_E	Level,						/**< trace level			*/
	const char *	szFormat,					/**< ptr to format string	*/
	va_list		vaArgPtr,					/**< ptr to arg list		*/
	bool		tNl						/**< newline flag			*/
)
throw() 
{
	int				iTxtLen;
	char *			pcBuf;
	time_t			Now;
	struct tm *		ptmLocal;
	bool			tRetval	= false;

	if ( Level <= m_ConsoleLevel || Level <= m_LogFileLevel )
	{
		iTxtLen = 0;
		pcBuf = m_szLogBuf;

		if ( m_szIdent[0] )
		{
			iTxtLen = sprintf( m_szLogBuf, "(%s) ", m_szIdent );
			pcBuf += iTxtLen;
		}

		if ( m_tTimeStamp )
		{
			time( &Now );
            tm t;
			ptmLocal = localtime_r( &Now, &t );
			iTxtLen = strftime( pcBuf, s_logBufSize - iTxtLen, "%d %b %Y %T", ptmLocal );
			pcBuf += iTxtLen;
		}

		if(s_blIndent)
		{
			iTxtLen = sprintf( pcBuf, ":%*c", s_levelIndent * (TRACE_FLOW - Level), ' ' );
		}
		else
		{
			iTxtLen = sprintf( pcBuf, ":%s", TraceLevelTxt[Level] );
		}
		pcBuf += iTxtLen;
		iTxtLen = vsprintf( pcBuf, szFormat, vaArgPtr );
		pcBuf += iTxtLen;

		if ( tNl && iTxtLen < s_logBufSize - 1 )
		{
			*pcBuf = '\n';
			*(pcBuf+1) = '\0';
		}

		tRetval = textOut( Level, m_szLogBuf );
	}
	else
	{
		/* this isn't an error, even though nothing is output */
		tRetval = true;
	}

	return tRetval;
}
/* outputMsg */


//-----------------------------------------------------------------------------
// 
//-----------------------------------------------------------------------------
bool
CTrace::msg
(
	TraceLevel_E	Level,						/**< trace level			*/
	char *			szFormat,					/**< ptr to format string	*/
	...											/**< va args				*/
)
throw() 
{
	va_list		ArgPtr;
	bool		tRetval	= false;


	va_start( ArgPtr, szFormat );
	tRetval = outputMsg( Level, szFormat, ArgPtr, false );
	va_end( ArgPtr );

	return tRetval;
}
/* logMsg */


//-----------------------------------------------------------------------------
// 
//-----------------------------------------------------------------------------
bool
CTrace::msgn
(
	TraceLevel_E	Level,						/**< trace level			*/
	const char *	szFormat,					/**< ptr to format string	*/
	...								/**< va args				*/
)
throw() 
{
	va_list		ArgPtr;
	bool		tRetval	= false;


	va_start( ArgPtr, szFormat );
	tRetval = outputMsg( Level, szFormat, ArgPtr, true );
	va_end( ArgPtr );

	return tRetval;
}
/* logMsgn */


//-----------------------------------------------------------------------------
// 
//-----------------------------------------------------------------------------
bool
CTrace::msgVa
(
	TraceLevel_E	Level,						/**< trace level			*/
	char *			szFormat,					/**< ptr to format string	*/
	va_list			ArgPtr						/**< va args				*/
)
throw() 
{
	return outputMsg( Level, szFormat, ArgPtr, false );
}
/* logMsgVa */


//-----------------------------------------------------------------------------
// 
//-----------------------------------------------------------------------------
bool
CTrace::msgnVa
(
	TraceLevel_E	Level,						/**< trace level			*/
	char *			szFormat,					/**< ptr to format string	*/
	va_list			ArgPtr						/**< va args				*/
)
throw() 
{
	return outputMsg( Level, szFormat, ArgPtr, true );
}
/* logMsgnVa */


//-----------------------------------------------------------------------------
// 
//-----------------------------------------------------------------------------
void
CTrace::dumpBytes
(
	TraceLevel_E	Level,						/**< trace level			*/
	Byte_T *		pbData,						/**< ptr to byte array		*/
	int				iNrBytes					/**< nr of bytes to dump	*/
)
throw() 
{
	int		ii;

	outputMsg(Level, "dumpBytes>>>");
	for ( ii = 0; ii < iNrBytes; ++ii )
	{
		outputMsg( Level, "%c%02x", (ii % 16 ? ' ' : '\n'), pbData[ii] );
	}
	outputMsg(Level, "\ndumpBytes<<<\n");
}
/* dumpBytes */


bool
CTrace::doTrace
(
    TraceLevel_E	Level,			/**< trace level		*/
    char *	       	szFormat,       /**< ptr to format string	*/
    ...		   						/**< va args			*/
)
throw()
{
    va_list		ArgPtr;
    bool		tRetval	= false;

    if (s_pMe)
    {
        va_start( ArgPtr, szFormat );
        tRetval = s_pMe->outputMsg( Level, szFormat, ArgPtr, true );
        va_end( ArgPtr );
    }
    return tRetval;
}

bool
CTrace::doTraceFileFunc
(
	const char *			pcFile,
	const char *			pcFunc,
    	TraceLevel_E			Level,		/**< trace level		*/
    	const char *			szFormat,       /**< ptr to format string	*/
	...
)
{
    va_list		ArgPtr;
    bool		tRetval	= false;
	char 		pcNewFormat[FDS_MAX_PATH];

    if (s_pMe)
    {
		sprintf(pcNewFormat, "%s::%s:%s",pcFile,pcFunc,szFormat);
		va_start(ArgPtr,szFormat);
		tRetval = s_pMe->outputMsg( Level, pcNewFormat, ArgPtr, true );
        va_end( ArgPtr );
	}
    return tRetval;
}

bool
CTrace::doTraceFileLine
(
	const char *			pcFile,
	const int				iLine,
    TraceLevel_E			Level,			/**< trace level		*/
    char *					szFormat,       /**< ptr to format string	*/
	...
)
{
    va_list		ArgPtr;
    bool		tRetval	= false;
	char 		pcNewFormat[FDS_MAX_PATH];

    if (s_pMe)
    {
		sprintf(pcNewFormat, "%s::%d:%s",pcFile,iLine,szFormat);
		va_start(ArgPtr,szFormat);
		tRetval = s_pMe->outputMsg( Level, pcNewFormat, ArgPtr, true );
        va_end( ArgPtr );
	}
    return tRetval;
}

/**************************************************************************************************
 *
 *			T H E   E N D
 *
 **************************************************************************************************
 */
