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
	/**
	 * Abstract		
	 *
	 * \return		
	 *
	 * NOTES:		
	 *				
	 */

#if !defined(CTRACE_H)
#define CTRACE_H

/* Library includes
 */
#include <stdarg.h>
#include <stdio.h>

/* Program includes
 */
#include "fdstypes.h"

#define GETTRC CTrace::getTrace()

#define TRACEFTL CTrace::TRACE_FATAL
#define TRACEEXC CTrace::TRACE_EXCEPTION
#define TRACEERR CTrace::TRACE_ERROR
#define TRACEWNG CTrace::TRACE_WARNING
#define TRACEEVT CTrace::TRACE_EVENT
#define TRACEFLW CTrace::TRACE_FLOW
#define TRACEVBS CTrace::TRACE_VERBOSE

#ifdef __GNUC__
 #define trace(level, format, args...) CTrace::doTraceFileFunc(__FILE__,__FUNCTION__, level, format, ## args)
#endif

//using namespace std;

class CTrace
{
public:
	/** log trace level.
	 */
	typedef enum
	{
		TRACE_FATAL,								/**< Trace unrecoverable errors					*/
		TRACE_EXCEPTION,    						/**< Trace exceptions							*/
		TRACE_ERROR,	    						/**< Trace errors								*/
		TRACE_WARNING,      						/**< Trace suspect data values, operator entry.	*/
		TRACE_EVENT,        						/**< Significant events & functions				*/
		TRACE_FLOW,         						/**< Very low level, function entry exit etc.	*/
		TRACE_VERBOSE,								/**< very very low level						*/
		TRACE_NOCHANGE								/**< don't change existing value (logSetLevels)	*/
	} TraceLevel_E;

	/** log file open modes.
	 */
	typedef enum
	{
		logopnNew,									/**< create new file							*/
		logopnAppend,								/**< append to existing 						*/
		logopnBackup								/**< backup existing, create new				*/
	}
	LogOpenMode_E;

	/** level description
	 */
	static const char * TraceLevelTxt[];

//private:

    CTrace
    (
    )   
    throw();
	
	/**
	 * Abstract:	constructor
	 *
	 * \return		None
	 *
	 * Notes:		There can be up to two log destinations: an already open stream (denoted console as
	 *				this is what it will usually be) and/or a file. To only select one, specify NULL
	 *				for the other.
	 */
    CTrace
	( 
		FILE *			fpConsole,					/**< log console fp						*/
		const char *	szFile,						/**< log file path						*/
		LogOpenMode_E	Mode,						/**< log file open mode					*/
		bool			tTimeStamp,					/**< time stamp messages or not			*/
		const char *	szIdent						/**< ident string to prefix messages	*/
	)
	throw();

public:

	/**
	 * Abstract:	default destructor
	 *
	 * \return		None
	 *
	 */
    virtual ~CTrace() throw();

	/**
	 * Abstract:	get singleton CTrace object
	 *
	 * \return		Pointer to trace object - may be NULL
	 *
	 */
	static CTrace* getTrace() throw();

	/**
	 * Abstract:	create singleton CTrace object
	 *
	 * \return		None
	 *
	 */
	static CTrace * 
	createTrace
	( 
		FILE *			fpConsole,					/**< log console fp						*/
		const char *	szFile,						/**< log file path						*/
		LogOpenMode_E	Mode,						/**< log file open mode					*/
		bool			tTimeStamp,					/**< time stamp messages or not			*/
		const char *	szIdent						/**< ident string to prefix messages	*/
	)
	throw();

    static bool
    doTrace
    (
       	TraceLevel_E	Level,		/**< trace level		*/
		char *	       	szFormat,       /**< ptr to format string	*/
		...		   	        /**< va args			*/
	)
    throw();
    
	/**
	 * Abstract		Set log (trace) levels.
	 *
	 * \return		void
	 *
	 * Notes:		Log level will not be changed if invalid level is specified.
	 *
	 */
	void
	setLevels
	( 
		TraceLevel_E	Console,					/**< new console trace level	*/
		TraceLevel_E	LogFile						/**< new log file trace level	*/
	)
	throw();
	
	/**
	 * Abstract		Get current log (trace) levels.
	 *
	 * \return		void
	 *
	 */
	void
	getLevels	
	( 
		TraceLevel_E *	pConsole,					/**< ptr to console trace level	*/
		TraceLevel_E *	pLogFile					/**< ptr to log file trace level*/
	)
	throw();

	/**
	 * Abstract		Log a message
	 *
	 * \return		True if message logged ok, False otherwise
	 *
	 * NOTES:		Variable argument list.
	 *
	 */
	bool
	msg
	(
		TraceLevel_E	Level,						/**< trace level			*/
		char *			szFormat,					/**< ptr to format string	*/
		...											/**< va args				*/
	)
	throw();

	/**
	 * Abstract		Log a message with newline
	 *
	 * \return		True if message logged ok, False otherwise
	 *
	 * NOTES:		Variable argument list.
	 *
	 */
	bool
	msgn
	(
		TraceLevel_E	Level,						/**< trace level			*/
		const char *	szFormat,					/**< ptr to format string	*/
		...								/**< va args				*/
	)
	throw();


	/**
	 * Abstract		Log a message with ptr to argument list.
	 *
	 * \return		True if message logged ok, False otherwise
	 *
	 * NOTES:		Var arg list passed as va_list, i.e. pointer to 1st arg.
	 *				Used when caller has vararg list.
	 */
	bool
	msgVa
	(
		TraceLevel_E	Level,						/**< trace level			*/
		char *			szFormat,					/**< ptr to format string	*/
		va_list			ArgPtr						/**< va args				*/
	)
	throw();

	/**
	 * Abstract		Log a message with ptr to argument list, append newline
	 *
	 * \return		True if message logged ok, False otherwise
	 *
	 * NOTES:		Var arg list passed as va_list, i.e. pointer to 1st arg.
	 *				Used when caller has vararg list.
	 */
	bool
	msgnVa
	(
		TraceLevel_E	Level,						/**< trace level			*/
		char *			szFormat,					/**< ptr to format string	*/
		va_list			ArgPtr						/**< va args				*/
	)
	throw();

	/**
	 * Abstract		Output byte array to log as hex pairs.
	 *
	 * \return		void
	 *
	 * NOTES:		none
	 *				
	 */
	void
	dumpBytes
	(
		TraceLevel_E	Level,						/**< trace level			*/
		Byte_T *		pbData,						/**< ptr to byte array		*/
		int				iNrBytes					/**< nr of bytes to dump	*/
	)
	throw();

	/**
	 * Abstract		Open log stream and/or file.
	 *
	 * \return		True if function opens the channel(s) specified, False otherwise.
	 *
	 * NOTES:		none
	 *				
	 */
	bool
	open
	(
		FILE *			fpConsole,					/**< log console fp						*/
		const char *	szFile,						/**< log file path						*/
		LogOpenMode_E	Mode,						/**< log file open mode					*/
		bool			tTimeStamp,					/**< time stamp messages or not			*/
		const char *	szIdent						/**< ident string to prefix messages	*/
	)
	throw();

	/**
	 * Abstract		close log
	 *
	 * \return		void
	 *
	 * NOTES:		none
	 *				
	 */
	void
	close
	(
		void
	)
	throw(); 

	/**
	 * Abstract		Test for existence of a file.
	 *
	 * \return		True if file exists, False otherwise.
	 *
	 * NOTES:		Test for existence by attempting to open for read.
	 *				
	 */
	bool
	fileExists
	(
		const char *	szPath						/**< ptr to path string			*/
	)
	throw();

	/**
	 * Abstract		Move a file to a backup name.
	 *
	 * \return		True if backup created ok, False otherwise.
	 *
	 * Notes:		Renames file to <name>.<i>, where i is a +ve integer.
	 *				Starting at 0, looks for first number not already present, up to max of 9999.
	 */
	bool
	backupFile
	(
		const char *	szPath						/**< ptr to path string			*/
	)
	throw();

	/**
	 * Abstract		
	 *
	 * \return		
	 *
	 * NOTES:		none
	 *				
	 */
	bool
	textOut
	(
		TraceLevel_E	Level,						/**< trace level	*/
		const char *	szText						/**< text to write	*/
	)
	throw(); 

	/**
	 * Abstract		
	 *
	 * \return		
	 *
	 * NOTES:		none
	 *				
	 */
	bool
	outputMsg
	(
		TraceLevel_E	Level,						/**< trace level			*/
		const char *	szFormat,					/**< ptr to format string	*/
		va_list		vaArgPtr,					/**< ptr to arg list		*/
		bool		tNl						/**< newline flag			*/
	)
	throw();

	/**
	 * Abstract		
	 *
	 * \return		
	 *
	 * NOTES:		none
	 *				
	 */
	bool
	outputMsg
	(
		TraceLevel_E	Level,						/**< trace level	*/
		const char *	szFormat,					/**< ptr to format string	*/
		...								/**< va args				*/
	)
	throw();

	static bool
	doTraceFileFunc
	(
		const char *			pcFile,
		const char *			pcFunc,
		TraceLevel_E			Level,			/**< trace level		*/
		const char *			szFormat,       /**< ptr to format string	*/
		...
	);

	static bool
	doTraceFileLine
	(
		const char *			pcFile,
		const int				iLine,
		TraceLevel_E			Level,			/**< trace level		*/
		char *					szFormat,       /**< ptr to format string	*/
		...
	);

private:
	CTrace(CTrace&);								//  No implementation
	CTrace& operator=(CTrace);						//  No implementation

	/* constants
	 */
	static const int			s_levelIndent	= 4;
	static const int			s_identSize    	= 32;
	static const int			s_logBufSize	= 512;

	static const TraceLevel_E	s_traceDefault	= TRACE_ERROR;
	static const TraceLevel_E	s_traceMin		= TRACE_FATAL;
	static const TraceLevel_E	s_traceMax		= TRACE_VERBOSE;
	static const TraceLevel_E	s_traceAlways	= TRACE_FATAL;

	static const bool			s_blIndent		= true;		///< indent log

	/* member vars
	 */
	static CTrace *				s_pMe;				//  My singleton pointer

	bool						blLogToFile;		//  My file logging state
	bool						blLogToConsole;		//  My console logging state
	TraceLevel_E				m_ConsoleLevel;		//			= TRACE_DEFAULT;	/**< console trace level		*/
	TraceLevel_E				m_LogFileLevel;		//			= TRACE_DEFAULT;	/**< log file trace level		*/
	FILE *						m_fpConsole;		//				= NULL;				/**< file ptr for log to console*/
	FILE *						m_fpLogFile;		//				= NULL;				/**< file ptr for log to file	*/
	bool						m_tTimeStamp;		//			= True;				/**< add time stamp switch		*/

	char						m_szLogBuf	[s_logBufSize];
	char						m_szIdent	[s_identSize];		/**< identification string		*/

};

#endif /* CTRACE_H */

/**************************************************************************************************
 *
 *			T H E   E N D
 *
 **************************************************************************************************
 */
