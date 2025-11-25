// ****************************** Unison ***************************************
// Time.cpp
// Source for delay and time functions
// ****************************** Unison ***************************************

#include <VarSupport.h> // This picks up Unison.h
#include "dev/UTLDelayManager.h"
#include <Profiler/ProfilerTimer.hxx>
#include <UTL_TracerExtensions.h>
#include <UTLWaitTimeCollector.h>
#include "vector"
#include "UnisonErrors.h"

using namespace UTL;

namespace UTL {
  UTL_TIME TIME; // useless since all methods are static be still define for completeness
}

namespace { UTL_DELAY_MANAGER* UTLDelayManager = NULL; }

static double UTL_TIME_save_timer;

// ***************************************************************************** 
#include <sys/time.h>

double ev_GetTime ()
    {
    struct timeval value;
    double Ret = 0.0;
    if (gettimeofday(&value, NULL) == 0)
        {
        Ret = ((double) value.tv_sec + ((double) value.tv_usec * 1e-6));
        }
    return Ret;
    }
// ***************************************************************************** 
UTL_TIME::UTL_TIME()
    {
	UTL_TIME_save_timer = 0;
    }

UTL_TIME::~UTL_TIME()
    {
    }
        
/*
void UTL_TIME::QueueDelay (const PinML& Pins, const FloatM1D& Delay)
    {
    UTL_TRACE_BIFS_MSITE();
    UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
    UTL_DELAY_MANAGER& myDM = *UTLDelayManager;
    const utl_IPinML ip1 = UTL_GetInternalPinML(Pins);
    myDM.QueueSystemPinDelay (ip1, Delay);
    }

void UTL_TIME::QueueDelay (const PinML& Pins, const FloatM& Delay)
    {
    UTL_TRACE_BIFS_SSITE();
    UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
    UTL_DELAY_MANAGER& myDM = *UTLDelayManager;
    const utl_IPinML ip1 = UTL_GetInternalPinML(Pins);
    FloatM1D delay_arr (Pins.GetNumPins(), Delay);
    myDM.QueueSystemPinDelay (ip1, delay_arr);
    }
*/

void UTL_TIME::QueueDelay (const StringS& Name, const FloatS& Delay)
    {
	UTL_TRACE_BIFS_SSITE();
    if (Delay >= 0.0)
	    {
    UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
    UTL_DELAY_MANAGER& myDM = *UTLDelayManager;
    myDM.QueueUserDelay (Name, Delay);
    }
    else
        {
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
            "Negative delay value",
            UTL_VOID, NO_SITES, "Delay value", Delay,  __FILE__, __LINE__ );
        }
    }

/* katie removed pin based waits 
void UTL_TIME::Wait (const PinML& Pins)
    {
    UTL_TRACE_BIFS_SSITE();
    // Waiting for code or stub for WaitForPins() 
    
//     ProfilerTimer rt("void UTL_TIME::Wait (const PinML& Pins)", __FILE__, __LINE__, 0); 
//     UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
//     UTL_DELAY_MANAGER& myDM = *UTLDelayManager;
//     const utl_IPinML ip1 = UTL_GetInternalPinML(Pins);
//     myDM.WaitForPins(ip1);
    }
*/

void UTL_TIME::Wait (const StringS& DelayName)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_UNSAFE();
    ProfilerTimer rt("void UTL_TIME::Wait (const StringS& DelayName)", __FILE__, __LINE__, 0); 
    UTL_MEASURE_WAIT_TIME();
    UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
    UTL_DELAY_MANAGER& myDM = *UTLDelayManager;
    myDM.WaitForUser(DelayName);
    }

void UTL_TIME::Wait (const FloatS& Delay)
    {
    UTL_TRACE_BIFS_SSITE_THREAD_UNSAFE();
    if (Delay >= 0.0)
        {
    ProfilerTimer rt("void UTL_TIME::Wait (const FloatS& Delay)", __FILE__, __LINE__, 0); 
    UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
    UTL_DELAY_MANAGER& myDM = *UTLDelayManager;
    myDM.Wait(Delay);
    }
    else
        {
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
            "Negative delay value",
            UTL_VOID, NO_SITES, "Delay value", Delay,  __FILE__, __LINE__ );
        }
    }

void UTL_TIME::WaitForAllDelays ()
    {
    UTL_TRACE_BIFS_SSITE_THREAD_UNSAFE();
    ProfilerTimer rt("void UTL_TIME::WaitForAllDelays ()", __FILE__, __LINE__, 0); 
    UTL_MEASURE_WAIT_TIME();
    UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
    UTL_DELAY_MANAGER& myDM = *UTLDelayManager;
    myDM.WaitForSystem();
    myDM.WaitForUser(); 
    }

void UTL_TIME::GetDate (UnsignedSRef Month, UnsignedSRef Day, UnsignedSRef Year )
    {
    UTL_TRACE_BIFS_SSITE();
    time_t cur_time = time(NULL);
    tm t;
    struct tm *cur_time_st = localtime_r(&cur_time, &t);
    Month = cur_time_st->tm_mon+1;
    Day = cur_time_st->tm_mday;
    Year = cur_time_st->tm_year + 1900;
    }

void UTL_TIME::GetTime (UnsignedSRef Hour, UnsignedSRef Minute, UnsignedSRef Second )
    {
    UTL_TRACE_BIFS_SSITE();
    time_t cur_time = time(NULL);
    tm t;
    struct tm *cur_time_st = localtime_r(&cur_time, &t);
    Hour = cur_time_st->tm_hour;
    Minute = cur_time_st->tm_min;
    Second = cur_time_st->tm_sec;
    }

void UTL_TIME::StartTimer ()
    {
    UTL_TRACE_BIFS_SSITE();
    UTL_TIME_save_timer = ev_GetTime();
    }

FloatS UTL_TIME::GetTimer ()
    {
    UTL_TRACE_BIFS_SSITE();
    FloatS result;
    result = (ev_GetTime() - UTL_TIME_save_timer);
    return result;
    }

FloatS UTL_TIME::StopTimer ()
    {
    UTL_TRACE_BIFS_SSITE();
    FloatS result;
    result = (ev_GetTime() - UTL_TIME_save_timer);
    return result;
    }

void UTL_TIME:: ProfilerMarker (const StringS& Comment)
    {
    UTL_TRACE_BIFS_SSITE();
    const char *profile_comment = Comment;
    ProfilerTimer rt(profile_comment, __FILE__, __LINE__, 0); 
    }

void UTL_TIME::DisableSystemDelays  ()
    {
    UTL_TRACE_BIFS_SSITE();
    UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
    UTL_DELAY_MANAGER& myDM = *UTLDelayManager;
    myDM.DisableAnonymousSystemDelays ();
    }

void UTL_TIME::EnableSystemDelays  ()
    {
    UTL_TRACE_BIFS_SSITE();
    UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
    UTL_DELAY_MANAGER& myDM = *UTLDelayManager;
    myDM.EnableAnonymousSystemDelays ();
    }

BoolS UTL_TIME::GetSystemDelaysState  ()
    {
    UTL_TRACE_BIFS_SSITE();
    UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
    UTL_DELAY_MANAGER& myDM = *UTLDelayManager;
    return myDM.GetAnonymousSystemDelays ();
    }
