#include "comdevice.h"
// File:        MICROTIM.H
// Revision:    NT 3.01a (New File)
//
// This is a C++ class to provide a microsecond timer that
// has a resolution of 20 microseconds.
// 
// NOTE: This will only compile under MSVC++ because of the use
//       of large integers. 
////////////////////////////////////////////////////////////////////////////////
#ifndef MICROTIMER_H
#define MICROTIMER_H

#ifndef MC_PLUGIN
    #include <windows.h>
#endif

// largeint.h and largeint.lib are NOT present in VS 2005
// #include <largeint.h>

#ifdef DEVICES_DLL
#define DEVICES_CLASS	__declspec(dllexport)
#else
#define DEVICES_CLASS	__declspec(dllimport)
#endif

class DEVICES_CLASS CMicroTimer : public  CommDevice
{
public:
    CMicroTimer();
    BOOL Start();
    DWORD GetElapsedTime ();     // return units are microseconds
//	BOOL GetCurrentCounter (LARGE_INTEGER *current_time);		// return current performance counter
//	BOOL GetFrequency (LARGE_INTEGER *frequency);

private:
    LARGE_INTEGER StartTime;
    LARGE_INTEGER Frequency;
};

#endif MICROTIMER_H