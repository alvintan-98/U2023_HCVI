// Devices.cpp : Defines the entry point for the DLL application.
//

#include "stdafx.h"
#include <Devices.h>

BOOL APIENTRY DllMain( HANDLE hModule, 
                       DWORD  ul_reason_for_call, 
                       LPVOID lpReserved
					 )
{
    switch (ul_reason_for_call)
	{
		case DLL_PROCESS_ATTACH:
		case DLL_THREAD_ATTACH:
		case DLL_THREAD_DETACH:
		case DLL_PROCESS_DETACH:
			break;
    }
    return TRUE;
}


// This is an example of an exported variable
DEVICES_API int nDevices=0;

// This is an example of an exported function.
DEVICES_API int fnDevices(void)
{
	return 42;
}

// This is the constructor of a class that has been exported.
// see Devices.h for the class definition
CDevices::CDevices()
{ 
	return; 
}


// in the following routines create one time instances of a device
// global device data
Tcp_ip *global_tcpip = NULL;
Serial_comms *g_serial = NULL;

DEVICES_API Serial_comms *CreateSerialDevice()
{
	if (!g_serial)
		g_serial = new Serial_comms;
	return g_serial;
}

DEVICES_API void DestroySerialDevice()
{
	if (g_serial)
	{
		delete g_serial;
		g_serial = NULL;
	}
}

DEVICES_API void CreateGlobalDevices()
{
	if (!global_tcpip)
		global_tcpip = new Tcp_ip;
}

DEVICES_API void DestroyGlobalDevices()
{
	if (global_tcpip)
	{
		delete global_tcpip;
		global_tcpip = NULL;
	}
}

DEVICES_API Tcp_ip *GetGlobalTcpip()
{
	return(global_tcpip);
}