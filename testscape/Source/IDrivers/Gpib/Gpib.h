/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//---------------------------------------------------------------------------
// Gpib api level for StepTech OEM system.
// 
// This modules essential function is to lookup and translate PinMap
// entries into a multisite list of slot/pin combinations.
//
// PinMaps are specified by name (CString&), index (int), and class (StiPinMap&).
// A straight pass through call is also provided.
//---------------------------------------------------------------------------

#ifndef Gpib_H
#define Gpib_H

#include "../GIDrivers.h"
#include "../IDriver.h"
#include "GpibDevice.h"

class StiInstrumentConfig;
class StiMessageList;
class StiPciDevice;
class IDRIVERS_API StiGpib : public StiIDriver
{
    public:
    StiGpib() {};
    ~StiGpib() {};

// Initialize GPIB card, obtain device descriptors
	STISTATUS Init(void);
// Set time out value for device at GPIB address
	STISTATUS SetTimeOut(UINT gpibAddress, double timeout);
// Set/Clear Remote Enable hardware line in GPIB, enable=={FALSE, TRUE}
	STISTATUS RemoteEnable(BOOL enable);
// Toggle UNTalk and UNListen hardware lines in GPIB
	STISTATUS SetUntalkUnlisten(void);
// Send a device trigger
	STISTATUS SendTrigger(UINT gpibAddress);
// Send DCL to device or GPIB card, allClear=={FALSE=gpibAddress, TRUE=All Devices and card}
	STISTATUS SendDeviceClear(BOOL allClear, UINT gpibAddress);
// Poll a device's status register
	STISTATUS PollStatusRegister(UINT gpibAddress, char *devStatus);
// Talk:  Send a command string to a GPIB device
// Default parameter numBytes = 0 tests for ASCII NULL as string terminator
	STISTATUS Talk(UINT gpibAddress, char *talkStr, UINT numBytes = 0);
	STISTATUS TalkNoEoi(UINT gpibAddress, char *talkStr, UINT numBytes = 0);
// Listen:  Receive a string from a GPIB device
	STISTATUS Listen(UINT gpibAddress, char *listenStr, int numBytes);
// Device Listening:  Determine if a device is connected to GPIB bus and is powered on
	STISTATUS DeviceListening(UINT gpibAddress, short *listening);
// Query the GPIB timeout flag state
	BOOL TimeOutFlagState(unsigned int gpibAddress);
	// Set End Of String termination character and mode for an instrument
	STISTATUS SetEosCharAndMode(unsigned int gpibAddress, int eosMode, int eosChar);

    // Required overrides.

// Box Init will initialize GPIB driver
    STISTATUS BoxInit (UINT slot);
    BOOL IsThis (UINT /*slot*/){return TRUE;};
    const char* GetTraceModule (void) {return "Gpib Driver API";}
    const char* GetTraceId     (void) {return "Gpib Driver";}
    //GpibHardwareStatus* GetHs (UINT slot);
private:
};
 
 
#endif
