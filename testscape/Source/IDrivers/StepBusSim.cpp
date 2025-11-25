#ifdef skipit
/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
//-----------------------------------------------------------------------------
// CX simulation bus.
//-----------------------------------------------------------------------------

#ifndef WIN32
#include <unistd.h>
/* Macro replacement for usleep() is MT-Safe */
#define USLEEP_TO_NANO(usecs) {struct timespec ndelay; ndelay.tv_sec=(usecs)/1000000;ndelay.tv_nsec=((usecs) % 1000000) *1000; nanosleep(&ndelay,NULL); } 
#endif


BOOL StiStepBusSim::InitializeIO (UINT device, BOOL configure)
{
    return TRUE;
}

BOOL StiStepBusSim::OemTesterPresent()
{
    return TRUE;
}

ULONG StiStepBusSim::WriteBoxRegister (UINT box,  UINT module, UINT offset, STEPREG data)
{
    return 0;
}

ULONG StiStepBusSim::ReadBoxRegister (UINT box,  UINT module, UINT offset, STEPREG *data)
{
    *data = 0;
    return 0;
}

ULONG StiStepBusSim::WriteRegister (UINT offset, STEPREG data)
{
    return 0;
}
//sboyajya: This function should be used in VATE for writing byte to registry.
ULONG StiStepBusSim::WriteRegisterByte (UINT offset, STEPREGBYTE data)
{
    return 0;
}

ULONG StiStepBusSim::ReadRegister (UINT offset, STEPREG *data, BOOL doPreRead)
{
    *data = 0;
    return 0;
}
//sboyajya: This function should be used in VATE for reading byte from registry.
ULONG StiStepBusSim::ReadRegisterByte (UINT offset, STEPREGBYTE *data, BOOL doPreRead)
{
    *data = 0;
    return 0;
}

ULONG StiStepBusSim::WriteBlock (UINT offset, UINT count, STEPREG *data, UINT inc)
{
    return 0;
}

ULONG StiStepBusSim::ReadBlock (UINT offset, UINT count, STEPREG *data)
{
    return 0;
}

ULONG StiStepBusSim::SequencerRegisterWrite (UINT offset, UINT data)
{
    return 0;
}

ULONG StiStepBusSim::SequencerRegisterRead (UINT offset, UINT *data)
{
    *data = 0;
    return 0;
}

#ifdef WIN32
#define USEC_OVERHEAD 10
#define GOTO_SLEEP_TIME 1000000
static LONGLONG g_timeCountFrequency = 0;
static void WaitXTime (UINT uSecs)
{
//---------------------------------------------------------------------------
// Wait for required number of microseconds by querying the performance counter.
//---------------------------------------------------------------------------
	if (g_timeCountFrequency == 0)
	{
		LARGE_INTEGER timeFrequency;
		QueryPerformanceFrequency(&timeFrequency);
		g_timeCountFrequency = timeFrequency.QuadPart;
	}
	if (uSecs >= USEC_OVERHEAD)
	{
		ULONGLONG uSecCount = uSecs - USEC_OVERHEAD;
		uSecCount *= g_timeCountFrequency;
		uSecCount /= 1000000;
		LARGE_INTEGER timeCount;
		QueryPerformanceCounter(&timeCount);
		ULONGLONG terminalTimeCount = timeCount.QuadPart + uSecCount;
		ULONGLONG currentTimeCount;
		do
		{
			QueryPerformanceCounter(&timeCount);
			currentTimeCount = timeCount.QuadPart;
		}
		while (currentTimeCount < terminalTimeCount);
	}
}
#else
static double _gethrtime()
{
#if defined Linux
 struct timespec ts;
 clock_gettime(CLOCK_REALTIME, &ts);
 return ((double)ts.tv_sec)*1000000000+ts.tv_nsec;
#else
 return gethrtime();
#endif 
}
static void WaitXTime (UINT us)
{   // Cloned from tc_us_delay()
    if (us > 1000000)
    {
        USLEEP_TO_NANO (us);
    }
    else
    {
        signed int ns = (signed int)( us * 1000.0 );
//        if ( us < 100000 )
        {
            double tStart = _gethrtime();
            double tEnd = tStart + ns;
            while ( _gethrtime() < tEnd )
                ;
        }
//        else
//        {
//            struct timespec delay;
//            delay.tv_sec  = us / 1000000;
//            delay.tv_nsec = ( us % 1000000 ) * 1000;
//            nanosleep( &delay, NULL );
//        }
    }
}
#endif

void StiStepBusSim::StiWait (unsigned int uSec)
{
//---------------------------------------------------------------------------
// Wait for required number of microseconds by querying the performance counter.
//---------------------------------------------------------------------------
    WaitXTime(uSec);
    return;
}

void StiStepBusSim::WaitWithBoxWrite (UINT uSec)
{
    WaitXTime(uSec);
}

void StiStepBusSim::WaitWithSlotWrite (UINT uSec, UINT /*slot*/)
{
    WaitXTime(uSec);
}

ULONG StiStepBusSim::WaitForSequencer (int timeout)
{
    return 0;
}

CX_BUS_TYPE StiStepBusSim::GetStepBusType(void)
{
    return STEPBUS_1; // Actually sim, but pretend it's STEPBUS_1
}

#endif // skipit
