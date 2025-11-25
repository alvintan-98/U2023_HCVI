#ifndef amcl_logger_h_included
#define amcl_logger_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       amcl_logger.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        6/1/2007 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Logger class.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           6/1/2007
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "amcl.h"
#include "amcl_threads.h"

namespace amcl
{
namespace util
{

class AMCL_API Logger
{
public:
    enum eLogType
    {
        ERRR,
        INFO,
        DIAG
    };

    enum eLogVerb
    {
        VERB_NO_OUTPUT,
        VERB_ERR,
        VERB_ERR_WARN,
        VERB_ALL
    };

    static Logger* getInst();
    void freeInst();

    static void setLogFileName(const std::string& sFileName);
    static const char* getLogTypeStr(eLogType lt);

    static void setLogVerb(eLogVerb verb);
    static eLogVerb getLogVerb();

    virtual void out(eLogType lt, const char* pszFrom, const char* pszText);
    
protected:

    Logger()
    {
    };

    virtual ~Logger()
    {
    };

    static std::string m_sFileName;
    static Logger* m_self;
    static int m_nRefCount; 
    static amcl::mt::Mutex m_mutLog;

    static eLogVerb m_verb;
};

}; //namespace util
}; //namespace amcl


#endif // #ifndef amcl_logger_h_included
