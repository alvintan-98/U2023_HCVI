//
// Copyright (C) LTX Corporation, Westwood, MA 2004
//               ALL RIGHTS RESERVED
//
// Author: Todor Petrov
// Module: EVm_Delay.h
// Created: December 17, 2004
// Description: Just a delay function to suspend the execution for
//              the specified time in seconds.
//
// History:
//    12-17-2004  tkp   Initial version
//

#ifndef EVM_DELAY_H
#define EVM_DELAY_H

#ifdef WIN32

#include <Windows.h>
inline void EVm_Delay (float delay)
{	
    Sleep (DWORD(delay * 1000));
}

#else  

#include <time.h>
inline void EVm_Delay (float delay)
{	
    timespec rqtp;
	
    rqtp.tv_sec  = (time_t)delay;
    rqtp.tv_nsec = (time_t)((delay - rqtp.tv_sec) * 1e9);
    while (nanosleep (&rqtp, NULL));
}

#endif 
#endif
