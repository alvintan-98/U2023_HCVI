
#ifndef CSTrace_H
#define CSTrace_H

/*======================================================================*
 |                                                                      |
 | Copyright (C) 2004, Credence Systems Corp.                           |
 | 7899 Lexington Drive, Suite 201                                      |
 | Colorado Springs, CO 80920                                           |
 |                                                                      |
 | All rights reserved.                                                 |
 | The source code contained in this file is a proprietary trade secret |
 | of Credence Systems Corp. No part of this program may be copied,     |
 | transmitted, or duplicated by any means without prior written        |
 | approval of Credence Systems Corp.                                   |
 |                                                                      |
 *======================================================================*/

#include "RFToolsLibrary.h"
#include "CSSysClock.h"
#include "CSList.h"
#include "CSTypes.h"

#include <stdio.h>

INTERNAL_USE_FILE

#ifdef CS_DEBUG
    #define DO_CS_TRACE
#endif

class CSString;

static const CSUInt32 TRACE_SORT_BY_NAME = 0;
static const CSUInt32 TRACE_SORT_BY_AVERAGE_TIME = 1;
static const CSUInt32 TRACE_SORT_BY_TOTAL_TIME = 2;
static const CSUInt32 TRACE_SORT_BY_CALLS = 3;

/*======================================================================*
    A framework to do tracing of functions (quantifying).
    These are very low performance impact routines

    Example:

    void MyClass::Func()
    {
    #ifdef DO_CS_TRACE
        static CSTrace trace("MyClass::Func");
        CSScopeTrace scopeTrace(trace);
    #endif

        ... do stuff

    }

    To print trace statistics, call:

    CSTrace::WriteStats(fp);
 *======================================================================*/
class RFTOOLS_LINKSPEC CSTrace : public CSLinkT<CSTrace>
{

public:

/*======================================================================*
    Default Constructor
 *======================================================================*/
    CSTrace
    (
        const CSChar* name
    );

/*======================================================================*
    Destructor
 *======================================================================*/
   ~CSTrace();

/*======================================================================*
    Get the count of calls
 *======================================================================*/
    CSUInt32 GetCount() const;

/*======================================================================*
    Get the name
 *======================================================================*/
    const CSChar* GetName() const;

/*======================================================================*
    Get the list of trace objects
 *======================================================================*/
    static CSListT<CSTrace>* GetTraceList();

/*======================================================================*
    Compute the total time (for all items)
 *======================================================================*/
    static CSFloat64 GetTotalTime();

/*======================================================================*
    Get the total time (for this object)
 *======================================================================*/
    CSFloat64 GetTime() const;

/*======================================================================*
    Reset trace stats on all objects
 *======================================================================*/
    static void ResetAll();

/*======================================================================*
    Sort the list
 *======================================================================*/
    static void SortList
    (
        CSUInt32 sortMode = 0
    );

/*======================================================================*
    Write trace stats
 *======================================================================*/
    static void WriteStats
    (
        CSString& string
    );

/*======================================================================*
    Write trace stats
 *======================================================================*/
    static void WriteStats
    (
        FILE* fp
    );

/*======================================================================*
    Write trace stats to HTML
 *======================================================================*/
    static void WriteStatsHTML
    (
        const CSChar* filename,
        const CSChar* title="CSTrace statistics"
    );

    static FILE* traceFP;

protected:

    const CSChar* GetKey();

private:

    static CSUInt32     m_indentLevel;
    static CSTrace*     m_pCurrentTrace;
    static CSUInt32     m_doTrace;

    CSChar              m_name[80];
    CSChar              m_key[80];
    CSUInt32            m_count;
    CSFloat64           m_totalTime;
    CSFloat64           m_childTime;
    CSTrace*            m_pParent;

/*======================================================================*
    Enter a scope
 *======================================================================*/
    void Enter
    (
        CSFloat64 startTime
    );

/*======================================================================*
    Exit a scope
 *======================================================================*/
    void Exit
    (
        CSFloat64 startTime
    );

    friend class CSScopeTrace;
};



class RFTOOLS_LINKSPEC CSScopeTrace
{

public:

    CSScopeTrace
    (
        CSTrace& trace
    ) : m_trace(trace)
    {
        if (CSTrace::m_doTrace != 0)
        {
            m_startTime = GetTimeStamp();
            m_trace.Enter(m_startTime);
        }
    }

    ~CSScopeTrace()
    {
        if (CSTrace::m_doTrace != 0)
        {
            m_trace.Exit(m_startTime);
        }
    }

private:

    CSTrace&    m_trace;
    CSFloat64   m_startTime;
};

#endif   // ifndef CSTrace_H

