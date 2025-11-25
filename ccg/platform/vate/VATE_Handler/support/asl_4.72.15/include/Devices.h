
// The following ifdef block is the standard way of creating macros which make exporting 
// from a DLL simpler. All files within this DLL are compiled with the DEVICES_EXPORTS
// symbol defined on the command line. this symbol should not be defined on any project
// that uses this DLL. This way any other project whose source files include this file see 
// DEVICES_API functions as being imported from a DLL, wheras this DLL sees symbols
// defined with this macro as being exported.
#ifdef DEVICES_EXPORTS
#define DEVICES_API __declspec(dllexport)
#else
#define DEVICES_API __declspec(dllimport)
#endif

#include "tcpip.h"
#include "serial.h"

// This class is exported from the Devices.dll
class DEVICES_API CDevices {
public:
	CDevices(void);
	// TODO: add your methods here.
};

extern DEVICES_API int nDevices;

DEVICES_API int fnDevices(void);

DEVICES_API Serial_comms *CreateSerialDevice();
DEVICES_API void DestroySerialDevice();
DEVICES_API void CreateGlobalDevices();
DEVICES_API void DestroyGlobalDevices();
DEVICES_API Tcp_ip *GetGlobalTcpip();