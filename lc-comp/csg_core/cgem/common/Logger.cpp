//-----------------------------------------------------------------------------
//
//  Workfile:       Logger.cpp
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
//					in special log format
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

#include "Logger.h"
#include <stdarg.h>
#include <time.h>
#include <string.h> // for strcmp()

Logger::Logger()
{
    m_uiFilter = 0;
    m_bIsOutputPaused = false;
}

Logger::~Logger()
{
	clearQueue();
}

bool Logger::add(LogType type, const char* pszSource, 
                 const char* pszFormat, ...)
{
    bool bRet = false;
    
    //we use m_uiFilter variable to store filters(bits)
    //if m_uiFilter[bit_number] is set, it means the appropriate 
    //filter is set.
    //When we output the log message, filters are examined and if 
    //for some LogType the filter is set, the message will not be 
    //outputed by logger. Note, that we use a 32 bit value to store 
    //filters, so maximum 32 filters allowed. 
    if (isFiltered(type))
    {
        return false;
    }

    m_mutLocker.lock();
        
    prm logData;

	//set logger
	logData.pLogger = NULL; //will be asigned in inherited classes
    
	//set date/time
	time_t ltime;
    struct tm* today;
         
    time(&ltime);
    today = localtime(&ltime);
    strftime(logData.szDateTime, MAX_TIME_BUF_LEN, "%m/%d/%Y %H:%M:%S", today);

	//set source
	if(pszSource)
	{
		logData.sFrom = pszSource;
	}
	
	//set message
    va_list ellipsis;
    va_start(ellipsis, pszFormat);
	
    vformat(logData.sMsg, pszFormat, ellipsis);

	//set type

	logData.type = type;
	

    if (!m_bIsOutputPaused)
    {
        //output the message directly to the log

        bRet = output(logData);
    }
    else
    {
        //store the message in the FIFO queue
        //we will output this message later when the 
        //m_bIsOutputPaused flag will be reseted
       
        if (m_queLog.size() > MAX_QUEUE_MSG)
        {
            //in order to avoid memory usage unlimited grow,
            //we store only MAX_QUEUE_MSG last messages in the 
            //queue
            prm* pPrm = m_queLog.front();
            delete pPrm;
			pPrm = NULL;
            
            m_queLog.pop_front();
        }
        prm* pPrm = new prm;
		*pPrm = logData;

        m_queLog.push_back(pPrm);
    }
    
    
    m_mutLocker.unlock();

    return bRet;
}

bool Logger::addSML(LogType type, std::string usrSMLMsg)
{
	bool bRet = false;
    
    //we use m_uiFilter variable to store filters(bits)
    //if m_uiFilter[bit_number] is set, it means the appropriate 
    //filter is set.
    //When we output the log message, filters are examined and if 
    //for some LogType the filter is set, the message will not be 
    //outputed by logger. Note, that we use a 32 bit value to store 
    //filters, so maximum 32 filters allowed. 
    if (isFiltered(type))
    {
        return false;
    }

    m_mutLocker.lock();

	prm logData; 

	//set logger
	logData.pLogger = NULL; //will be asigned in inherited classes

	//set type
	logData.type = type;

	//set time - do not need in SML log.
	logData.szDateTime[0] = '\0'; 

	//set source - do not need in SML log. 
	logData.sFrom = "";

	//set user message
	logData.sMsg = usrSMLMsg;

    if (!m_bIsOutputPaused)
    {
        //output the message directly to the log

        bRet = output(logData);
    }
    else
    {
        //store the message in the FIFO queue
        //we will output this message later when the 
        //m_bIsOutputPaused flag will be reseted
       
        if (m_queLog.size() > MAX_QUEUE_MSG)
        {
            //in order to avoid memory usage unlimited grow,
            //we store only MAX_QUEUE_MSG last messages in the 
            //queue
            prm* pPrm = m_queLog.front();
            delete pPrm;
			pPrm = NULL;
            
            m_queLog.pop_front();
        }
        prm* pPrm = new prm;
		*pPrm = logData;

        m_queLog.push_back(pPrm);
    }

	m_mutLocker.unlock();

    return bRet;
}

void Logger::pauseOutput()
{
    m_bIsOutputPaused = true;
}
    
void Logger::resumeOutput()
{
    m_bIsOutputPaused = false;

    //we are going to check if there are messages in the queue
    //we will output them
    clearQueue(true);
}

void Logger::clearQueue(bool bOutputNeeded)
{
    if (m_queLog.size() != 0)
    {
        m_mutLocker.lock();
        
        while(m_queLog.size() != 0)
        {
            prm* pPrm = m_queLog.front();

            if(bOutputNeeded)
            {
                output(*pPrm);
            }
        
            delete pPrm;
			pPrm = NULL;

            m_queLog.pop_front();
        }

        m_mutLocker.unlock();
    }   
}

void Logger::formatLogStr(std::string& sMsg, LogType type, 
						  const char* pszSource)
{
	char timebuf[MAX_TIME_BUF_LEN + 1] = {0};

    time_t ltime;
    struct tm* today;
     
    //print time and description
    time(&ltime);
    today = localtime(&ltime);
    strftime(timebuf, MAX_TIME_BUF_LEN, "%m/%d/%Y %H:%M:%S", today);
    
    if (pszSource)
        format(sMsg, "%s %s ", timebuf, pszSource);
    else
        format(sMsg, "%s ", timebuf);

    sMsg += (std::string)getLogTypeDesc(type) + " ";
}

bool Logger::addFilter(LogType type)
{
    bool bRet = false;
    if (!isFiltered(type) && type != OtherLog)
    {
        m_uiFilter |= (1 << (int)type);
        bRet = true;
    }
    return bRet;
}

bool Logger::removeFilter(LogType type)
{
    bool bRet = false;
    if (isFiltered(type) && type != OtherLog)
    {
        m_uiFilter &= ~ (1 << (int)type);
        bRet = true;
    }
    return bRet;
}

bool Logger::isFiltered(LogType type)
{
    bool bRet = false;
    if (m_uiFilter & (1 << (int)type))
        bRet = true;

    return bRet;
}

LogType Logger::getLogTypeByDesc(const char* pszSource)
{
    LogType ret = OtherLog;
    
    if (strcmp(pszSource, "INFO") == 0)
        ret = Info;
    else if (strcmp(pszSource, "WARN") == 0)
        ret = Warning;
    else if (strcmp(pszSource, "PERR") == 0)
        ret = PrgError;
    else if (strcmp(pszSource, "SERR") == 0)
        ret = SysError;
    else if (strcmp(pszSource, "OERR") == 0)
        ret = OtherError;
    else if (strcmp(pszSource, "DI01") == 0)
        ret = DiagL01;
    else if (strcmp(pszSource, "DI02") == 0)
        ret = DiagL02;
    else if (strcmp(pszSource, "DI03") == 0)
        ret = DiagL03;
    else if (strcmp(pszSource, "DI04") == 0)
        ret = DiagL04;
    else if (strcmp(pszSource, "DI05") == 0)
        ret = DiagL05;
    else if (strcmp(pszSource, "DI06") == 0)
        ret = DiagL06;
    else if (strcmp(pszSource, "DI07") == 0)
        ret = DiagL07;
    else if (strcmp(pszSource, "DI08") == 0)
        ret = DiagL08;
    else if (strcmp(pszSource, "DI09") == 0)
        ret = DiagL09;
    else if (strcmp(pszSource, "DI10") == 0)
        ret = DiagL10;
    else
        ret = OtherLog;
        
    return ret;
}

const char* Logger::getLogTypeDesc(LogType type)
{
    if (type == Info)
        return "INFO";
    else if (type == Warning)
        return "WARN";
	else if (type == PrgError)
        return "PERR";
    else if (type == SysError)
        return "SERR";
    else if (type == OtherError)
        return "OERR";
    else if (type == DiagL01)
        return "DI01";
    else if (type == DiagL02)
        return "DI02";
    else if (type == DiagL03)
        return "DI03";
    else if (type == DiagL04)
        return "DI04";
    else if (type == DiagL05)
        return "DI05";
    else if (type == DiagL06)
        return "DI06";
    else if (type == DiagL07)
        return "DI07";
    else if (type == DiagL08)
        return "DI08";
    else if (type == DiagL09)
        return "DI09";
    else if (type == DiagL10)
        return "DI10";
    else
        return "OTHR";
}
