//-----------------------------------------------------------------------------
//
//  Workfile:       amcl_time.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        10/10/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Date/Time functions.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           10/10/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------
#include "amcl_time.h"
#include <cassert>

using namespace amcl::sys;

void Time::getCurTime(timeval* pTVal, struct timezone* pTZone)
{
    struct timeb tNow;
    ftime(&tNow);

    if (pTVal)
    {
        pTVal->tv_sec = (long)tNow.time;
        pTVal->tv_usec = tNow.millitm * 1000;
    }
    if (pTZone)
    {
        pTZone->tz_minuteswest = tNow.timezone;
        pTZone->tz_dsttime = tNow.dstflag;
    }
}

const char* Time::getCurTimeStr()
{
    time_t ltime;
    struct tm* today;

    time(&ltime);
    today = localtime(&ltime);
    static char szBuf[33];
    strftime(szBuf, 32, "%m/%d/%Y %H:%M:%S", today);

    return szBuf;
}
