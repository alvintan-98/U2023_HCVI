/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#ifndef GpibIDriver_H
#define GpibIDriver_H

#include "GOemTester.h"
#include "../GIDrivers.h"

C_DRIVER_API IDRIVERS_API STISTATUS Gpib0Init (void);
C_DRIVER_API IDRIVERS_API STISTATUS GpibSetTimeOut(unsigned int gpibAddress, double timeout);
C_DRIVER_API IDRIVERS_API STISTATUS GpibRemoteEnable(BOOL enable);
C_DRIVER_API IDRIVERS_API STISTATUS GpibSetUntalkUnlisten(void);
C_DRIVER_API IDRIVERS_API STISTATUS GpibSendTrigger(unsigned int gpibAddress);
C_DRIVER_API IDRIVERS_API STISTATUS GpibSendDeviceClear(BOOL allClear, unsigned int gpibAddress);
C_DRIVER_API IDRIVERS_API STISTATUS GpibPollStatusRegister(unsigned int gpibAddress, char *devStatus);
C_DRIVER_API IDRIVERS_API STISTATUS GpibTalkNoEoi(unsigned int gpibAddress, char *talkStr);
C_DRIVER_API IDRIVERS_API STISTATUS GpibTalk(unsigned int gpibAddress, const char *talkStr);
C_DRIVER_API IDRIVERS_API STISTATUS GpibTalkBinary(unsigned int gpibAddress, void *image, UINT numBytes, BOOL noEoi);
C_DRIVER_API IDRIVERS_API STISTATUS GpibListen(unsigned int gpibAddress, char *listenStr, int numBytes);
C_DRIVER_API IDRIVERS_API STISTATUS GpibDeviceListening(unsigned int gpibAddress, short *listening);
C_DRIVER_API IDRIVERS_API STISTATUS GpibGoToLocal(unsigned int gpibAddress);
C_DRIVER_API IDRIVERS_API BOOL		GpibTimeOutFlagState(unsigned int gpibAddress);
C_DRIVER_API IDRIVERS_API BOOL		Gpib0Present(void);
C_DRIVER_API IDRIVERS_API STISTATUS GpibSetEosCharAndMode(unsigned int gpibAddress,int eosMode,int eosChar);

#endif
