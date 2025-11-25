#ifndef Logger_h_included
#define Logger_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       Logger.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           31/3/2004
//
//  Author:         Armen Margaryan
//
//  Description:    Logger class allows to output user defined messages
//					in log format
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           29/4/2005
//  Author:         Armen Margaryan
//  Comment:        Dbg enumerator is removed from LogType enumeration and 
//                  not supported.
//
//  Date:           31/3/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           12/11/2012         
//  Author:         Hakob Nalbandyan  
//  Comment:        Added addSML() function
//
//-----------------------------------------------------------------------------


#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifdef WIN32
    #ifdef CGEMAPI_EXPORTS
       #define CGEMAPI_API __declspec(dllexport)
    #else
       #define CGEMAPI_API __declspec(dllimport)
    #endif
#else
    #define CGEMAPI_API
#endif

#include "Threads.h"
#include "strMisc.h"
#include <deque>

/**
* Max length of buffer, used to store time/calendar value as string
*/
#define MAX_TIME_BUF_LEN    128

/**
* The maximum value of messages, stored in the temporary queue, 
* when the log output is paused
*/
#define MAX_QUEUE_MSG       2048

/**
* Predefined types of log messages
*/
enum LogType 
{
    Info, 
    Warning, 
    PrgError,
    OtherError,
    SysError,
    DiagL01,
    DiagL02,
    DiagL03,
    DiagL04,
    DiagL05,
    DiagL06,
    DiagL07,
    DiagL08,
    DiagL09,
    DiagL10,
    OtherLog
};

/**
* Logger class allows to output user defined messages
* in log format.
*/
class CGEMAPI_API Logger  
{
public:

    /**
    * Structure used for logger notifications.
    */
	struct prm
	{
		Logger* pLogger;
		LogType type;
		char szDateTime[MAX_TIME_BUF_LEN + 1];
		std::string sFrom;
		std::string sMsg;
	};
        
    /**
    * Constructor.
    */
	Logger();

    /**
    * Destructor.
    */
	virtual ~Logger();
	
    /**
    * Adds a user message to the log.
    *
    * @param    type LogType enumeration member represents the
    *           log message type.  
    *
    * @param    pszSource zero terminated string represents the 
    *           description of source that generates the log message.
    *
    * @param    pszFormat zero terminated string represents the
    *           format control string.
    *
    * @param    ... optional arguments.
    *
    * @return   true if user message is added to the log, 
    *           false otherwise.
    */
    bool add(LogType type, const char* pszSource, const char* pszFormat, ...);
	
    /**
    * Adds SML version of user message to the log.
    *
    * @param    type LogType enumeration member represents the
    *           log message type.  
    * @param    usrSMLMsg users message in SML format.
    *
    * @return   true if user message is added to the log, 
    *           false otherwise.
    */
    bool addSML(LogType type, std::string usrSMLMsg);

    /**
    * Adds a filter for the given log message type 
    * to the logger, so the future log messages will be filtered
    * (not added to the log).
    *
    * @param    type LogType enumeration member represents the
    *           log message type.
    *
    * @return   true if filter is added, false otherwise.
    */
    bool addFilter(LogType type);
    
    /**
    * Removes the filter for the given log message type 
    * from the logger, so the future log messages will not be filtered
    * (will be added to the log).
    *
    * @param    type LogType enumeration member represents the
    *           log message type. 
    *
    * @return    true if filter is removed, false otherwise.
    */
    bool removeFilter(LogType type);

    /**
    * Filters all log messages(no log message will be added to the log).
    */
    void addAllFilters()
    {
        m_uiFilter = 0xFFFFFFFF;
    }

    /**
    * Removes all previously set filters from the logger
    * (all log messages will be added to the log).
    */
    void removeAllFilters()
    {
        m_uiFilter = 0;
    }

    /**
    * Checks if the given type of log message is filtered or not.
    * 
    * @param    type LogType enumeration member represents the
    *           log message type. 
    *  
    * @return   true if filter is set, false otherwise.
    */
    bool isFiltered(LogType type);

    /**
    * Pauses the output of messages to the log.
    */
    void pauseOutput();
    
    /**
    * Resumes previously paused output of messages to the log.
    */
    void resumeOutput();
	
	/**
	* Gets the string, which represents the description of LogType 
	* predefined message log type
	*
	* @return   pointer to zero terminated string, which represents 
	*			the description of LogType message log type
	*/
	static const char* getLogTypeDesc(LogType type);

protected:

    virtual bool output(prm& logData)
    {
	    return true;
    }
    
    static void formatLogStr(std::string& sMsg, LogType type, 
		const char* pszSource);

    static LogType getLogTypeByDesc(const char* pszSource);

    void clearQueue(bool bOutputNeeded = false);

    unsigned int m_uiFilter;
    bool m_bIsOutputPaused;
    
	std::deque<prm*> m_queLog;
    Mutex m_mutLocker;
};

#endif //#ifndef Logger_h_included
