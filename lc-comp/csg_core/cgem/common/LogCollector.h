#ifndef LogCollector_h_included
#define LogCollector_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       LogCollector.h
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

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "amcl_threads.h"
#include <string>
#include <list>
#include "MemPool.h"

namespace cgem
{

/**
* Predefined types of log messages
*/
enum eLogType 
{
    Info,
    Diag, 
    Warn, 
    Errr
};

struct LogItem
{
    enum 
    {
        MAX_FROM_FIELD = 10, 
        MAX_TIMESTAMP_FIELD = 32, 
        MAX_MSG_FIELD = 256
    };

    eLogType type;
    char szFrom[MAX_FROM_FIELD + 1];
    char szTimeStamp[MAX_TIMESTAMP_FIELD + 1];
    char szMsg[MAX_MSG_FIELD + 1];
};

class LogCollector
{
public:
    LogCollector(void);
    virtual ~LogCollector(void);

    void add(eLogType type, const char* pszFrom, const char* pszMsg);
    void get(std::list<LogItem*>& lstLog);
    void free(std::list<LogItem*>& lstLog);
    
    static const char* getLogTypeDesc(eLogType type);

protected:
    std::list<LogItem*> m_lstLog;
    amcl::mt::Mutex m_mutLog;
    MemPoolFixed<LogItem> m_poolLogItem;
};

};//namespace cgem

#endif // #ifndef LogCollector_h_included
