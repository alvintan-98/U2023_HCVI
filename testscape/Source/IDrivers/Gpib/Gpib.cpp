/*
 * Copyright (c) 2002 StepTech Inc.
 * All Rights Reserved
 */

//---------------------------------------------------------------------------
// Gpib api level for StepTech OEM system.
//---------------------------------------------------------------------------

#include "Gpib.h"
#include "GpibIDriver.h"


// Example API functions
// ========================================================================= 
// 

STISTATUS StiGpib::Init(void)
{
	STISTATUS status = Gpib0Init();
	return status;
}

STISTATUS StiGpib::SetTimeOut(UINT gpibAddress, double timeout)
{
	STISTATUS status = GpibSetTimeOut(gpibAddress,timeout);
	return status;
}

STISTATUS StiGpib::RemoteEnable(BOOL enable)
{
	STISTATUS status = GpibRemoteEnable(enable);
	return status;
}

STISTATUS StiGpib::SetUntalkUnlisten(void)
{
	STISTATUS status = GpibSetUntalkUnlisten();
	return status;
}

STISTATUS StiGpib::SendTrigger(UINT gpibAddress)
{
	STISTATUS status = GpibSendTrigger(gpibAddress);
	return status;
}

STISTATUS StiGpib::SendDeviceClear(BOOL allClear, UINT gpibAddress)
{
	STISTATUS status = GpibSendDeviceClear(allClear, gpibAddress);
	return status;
}

STISTATUS StiGpib::PollStatusRegister(UINT gpibAddress, char *devStatus)
{
	STISTATUS status = GpibPollStatusRegister(gpibAddress, devStatus);
	return status;
}

STISTATUS StiGpib::Talk(UINT gpibAddress, char *talkStr, UINT numBytes)
{
	STISTATUS	status;
	if (numBytes > 0)
		status = GpibTalkBinary(gpibAddress,talkStr,numBytes,FALSE);
	else
		status = GpibTalk(gpibAddress,talkStr);
	return status;
}


STISTATUS StiGpib::TalkNoEoi(UINT gpibAddress, char *talkStr, UINT numBytes)
{
	STISTATUS	status;
	if (numBytes > 0)
		status = GpibTalkBinary(gpibAddress,talkStr,numBytes,TRUE);
	else
		status = GpibTalkNoEoi(gpibAddress,talkStr);
	return status;
}



STISTATUS StiGpib::Listen(UINT gpibAddress, char *listenStr, int numBytes)
{
	STISTATUS status = GpibListen(gpibAddress, listenStr, numBytes);
	return status;
}

STISTATUS StiGpib::DeviceListening(UINT gpibAddress, short *listening)
{
	STISTATUS status = GpibDeviceListening(gpibAddress,listening);
	return status;
}


STISTATUS StiGpib::BoxInit(UINT slot)
{
	return StiGpib::Init();
}


// Enable/Disable Error return for timeout flag detected at GPIB device address
BOOL StiGpib::TimeOutFlagState(unsigned int gpibAddress)
{
	return GpibTimeOutFlagState(gpibAddress);
}


STISTATUS StiGpib::SetEosCharAndMode(unsigned int gpibAddress, int eosMode, int eosChar)
{
	return GpibSetEosCharAndMode(gpibAddress,eosMode,eosChar);
}
