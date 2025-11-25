#ifndef amcl_time_h_included
#define amcl_time_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       amcl_time.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        10/10/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Date/time functions.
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

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "amcl.h"

#ifdef WIN32

    //#define _WINSOCK2API_
    //WARNING: DO NOT uncomment the previous line,
    //structures packing problem will arise
    #include <windows.h>
#else
    #include <sys/time.h>
#endif

#include <sys/timeb.h>
#include <time.h>

#ifdef WIN32
    struct timezone
    {
        long tz_minuteswest;
        long tz_dsttime;
    };
#endif

namespace amcl
{

namespace sys
{

class AMCL_API Time
{
public:
    static void getCurTime(timeval* pTVal, struct timezone* pTZone);
    static const char* getCurTimeStr();
};
    
}; //namespace time

}; //namespace amcl

#endif // #ifndef amcl_time_h_included
