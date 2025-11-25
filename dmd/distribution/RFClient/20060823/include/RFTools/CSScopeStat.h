
#ifndef ScopeStat_H
#define ScopeStat_H

#include "RFToolsLibrary.h"     // Place before all other Credence header files!

/*=======================================================*
 |                                                       |
 |  Copyright (C) 2000, Modulation Instruments, Inc.     |
 |  7606 N Union Blvd                                    |
 |  Colorado Springs, CO 80920                           |
 |                                                       |
 |  All rights reserved.                                 |
 |  The source code contained in this file is a          |
 |  proprietary trade secret of Modulation Instruments   |
 |  No part of this program may be copied,               |
 |  transmitted, or duplicated by any means without      |
 |  prior written approval of Modulation Instruments     |
 |                                                       |
 *=======================================================*/

/*=======================================================*
    Record statistics for time in a block scope

    Constructor takes a ptr to a location that
    stores the total time.  The total time is incremented
    by the amount of time the the object is in scope.
    The counter is increment once when the object is created
    The doStats flag is used to deterCSne whether
    time should be recorded.

    This works regardless of how the block is exited.
    TotalTime and CallCounter may be NULL pointers

    Usage:

        void MyFunc()
        {
            ScopeStat stat(totalTimeInRoutine, statsOn);

            ...
        }

 *=======================================================*/

#include "RFToolsLibrary.h"     // Place before all other Credence header files!
#include "CSTypes.h"
#include "CSSysClock.h"
#include "CSError.h"

INTERNAL_USE_FILE

class CSScopeStat
{

public:

/*=======================================================*
    Constructor
 *=======================================================*/

    CSScopeStat(
        CSFloat64* totalTime,           // (Input) ptr to total storage
        CSInt32*   callCounter,         // (Input) ptr to counter storage
        CSUInt32   doStats=1,           // (Input) true if we should do stats
        const char* instanceName="",    // (Input) name of this instance
        const char* functionName="",    // (Input) name of the function
        CSUInt32   doLog=1              // (Input) true if logging
    );

/*=======================================================*
    Destructor
 *=======================================================*/

    ~CSScopeStat();

/*=======================================================*
    Get the start time
 *=======================================================*/

    CSFloat64  GetStartTime() const {return m_startTime;}
 
    CSFloat64  GetDeltaTime() const {return (GetTimeStamp() - m_startTime);}

private:

    CSFloat64   m_startTime;
    CSFloat64*  m_totalTime;
    CSUInt32    m_doStats;

    const char* m_instanceName;
    const char* m_functionName;
    CSUInt32    m_doLog;

};



/*=======================================================*
    Constructor
  -------------------------------------------------------
    Revised: 2000.10.25 hewett - original version
 *=======================================================*/

inline CSScopeStat::CSScopeStat(
    CSFloat64*  totalTime,          // (Input) ref to total storage
    CSInt32*    callCounter,        // (Input) ptr to counter storage
    CSUInt32    doStats,            // (Input) true if we should do stats
    const char* instanceName,       // (Input) name of this instance
    const char* functionName,       // (Input) name of the function
    CSUInt32    doLog               // (Input) true if logging
) : m_totalTime(totalTime),
    m_doStats(doStats),
    m_instanceName(instanceName),
    m_functionName(functionName),
    m_doLog(doLog)
{
    if (doStats)
    {
        if (totalTime != NULL)
        {
            m_startTime = GetTimeStamp();
        }
        if (callCounter != NULL)
        {
            (*callCounter)++;
        }
    }

    if (m_doLog)
    {
        CSError::Log(m_instanceName, "Enter %s", m_functionName);
        CSError::Indent();
    }

}



/*=======================================================*
    Destructor
  -------------------------------------------------------
    Revised: 2000.10.25 hewett - original version
 *=======================================================*/

inline CSScopeStat::~CSScopeStat()
{
    if (m_doStats && (m_totalTime != NULL))
    {
        *m_totalTime += (GetTimeStamp() - m_startTime);
    }

    if (m_doLog)
    {
        CSError::Exdent();
        CSError::Log(m_instanceName, "Exit %s", m_functionName);
        CSError::Delta();
    }
}


#endif

