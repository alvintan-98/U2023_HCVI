//-----------------------------------------------------------------------------
//
//  Workfile:       LogCollector.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        22/6/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Represents a storage for log messages.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           22/6/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------
#include "LogCollector.h"
#include <string.h>

using namespace cgem;
using namespace amcl::mt;

LogCollector::LogCollector(void)
{
}

LogCollector::~LogCollector(void)
{
    MutexLock lock(m_mutLog);
    if(!m_lstLog.empty())
    {
        std::list<LogItem*>::iterator iter;
        for(iter = m_lstLog.begin(); iter != m_lstLog.end(); ++iter)
        {
            m_poolLogItem.free((*iter));
        }
    }
}

void LogCollector::add(eLogType type, const char* pszFrom, 
                       const char* pszMsg)
{
    MutexLock lock(m_mutLog);

    LogItem* pLogItem = m_poolLogItem.alloc();
    memset(pLogItem, 0, sizeof(LogItem));
    
    pLogItem->type  = type;
    strncpy(pLogItem->szMsg, pszMsg, LogItem::MAX_MSG_FIELD);
    strncpy(pLogItem->szFrom, pszFrom, LogItem::MAX_FROM_FIELD);
            
    time_t ltime;
    struct tm* today;

    time(&ltime);
    today = localtime(&ltime);
    strftime(pLogItem->szTimeStamp, LogItem::MAX_TIMESTAMP_FIELD, 
        "%m/%d/%Y %H:%M:%S", today);
        
    m_lstLog.push_back(pLogItem);
}


void LogCollector::get(std::list<LogItem*>& lstLog)
{
    MutexLock lock(m_mutLog);
    if(!m_lstLog.empty())
    {
        lstLog.clear();
        lstLog.assign(m_lstLog.begin(), m_lstLog.end());
        m_lstLog.clear();
    }
}

void LogCollector::free(std::list<LogItem*>& lstLog)
{
    MutexLock lock(m_mutLog);
    if(!lstLog.empty())
    {   
        std::list<LogItem*>::iterator iter;
        for(iter = lstLog.begin(); iter != lstLog.end(); ++iter)
        {
            m_poolLogItem.free((*iter));
        }
        lstLog.clear();
    }
}

const char* LogCollector::getLogTypeDesc(eLogType type)
{
    if (type == Info)
        return "INFO";
    else if (type == Diag)
        return "DIAG";
    else if (type == Warn)
        return "WARN";
    else if (type == Errr)
        return "ERRR";
    else
        return "OTHR";
}


