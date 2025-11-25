/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#ifndef MeterManIDriver_H
#define MeterManIDriver_H

#include <GOemTester.h>
#include "../GIDrivers.h"
#include "UnitConvert.h" // for INVALID_FLOAT

//-----------------------------------------------------------------------------
// MeterMan primative level function.
//-----------------------------------------------------------------------------

C_DRIVER_API IDRIVERS_API STISTATUS MeterManBoxInit(UINT slot);
C_DRIVER_API IDRIVERS_API STISTATUS MeterManBoxClear(UINT box);
C_DRIVER_API IDRIVERS_API STISTATUS MeterManWrite   (UINT box, const char* gpibCommand);
C_DRIVER_API IDRIVERS_API STISTATUS MeterManRead    (UINT box, char* gpibCommand, int length);
C_DRIVER_API IDRIVERS_API STISTATUS MeterManFindDevice(UINT box);
C_DRIVER_API IDRIVERS_API double    MeterManMeasureVoltage(UINT box, int meterRange);
C_DRIVER_API IDRIVERS_API double    MeterManMeasureCurrent(UINT box, int meterRange);
C_DRIVER_API IDRIVERS_API double    MeterManMeasureCurrentDC34401A(UINT box, double range, double resolution);
C_DRIVER_API IDRIVERS_API double    MeterManMeasureVoltageDC34401A(UINT box, double range, double resolution);
C_DRIVER_API IDRIVERS_API BOOL      MeterManRearTerminalsConnected34401A(UINT box);
C_DRIVER_API IDRIVERS_API BOOL      MeterManIsDevice(UINT box);
C_DRIVER_API IDRIVERS_API BOOL      MeterManIsURV5(UINT box);
C_DRIVER_API IDRIVERS_API BOOL      MeterManIsNrp(UINT box);
C_DRIVER_API IDRIVERS_API double    MeterManMeasureDbmURV5(UINT box, double freq = -1.0, double level = -30.0);
C_DRIVER_API IDRIVERS_API double    MeterManMeasureDbm(UINT box, double freq = -1.0, double level = -30.0);
C_DRIVER_API IDRIVERS_API void      MeterManInitiateMeasureDbm2(unsigned int box, const char* sn, double freq = -1.0, double level = -30.0) ;
C_DRIVER_API IDRIVERS_API STISTATUS MeterManZeroPowerMeter(UINT box, const char* sn);
C_DRIVER_API IDRIVERS_API double    MeterManReadMeasureDbm2(unsigned int box, const char* sn);

C_DRIVER_API IDRIVERS_API BOOL      MeterManSetCalibrationStr3458A(UINT box, const char* calStr);
C_DRIVER_API IDRIVERS_API double    MeterManGetInternalTemperature3458A(UINT box);
C_DRIVER_API IDRIVERS_API BOOL      MeterManIs3458A(UINT box);
C_DRIVER_API IDRIVERS_API BOOL      MeterManIsDC34401A(UINT box);
C_DRIVER_API IDRIVERS_API BOOL      MeterManRearTerminalsConnected3458A(UINT box);
C_DRIVER_API IDRIVERS_API BOOL      MeterManRearTerminalsConnected(UINT box);
// Any changes to the default values will need to be updated in MeterMan.h as well!
C_DRIVER_API IDRIVERS_API BOOL      MeterManConfigure3458AVoltageDC(UINT box, double rngV = INVALID_FLOAT,
                                    BOOL doReset = FALSE, double nplc = 100.0, int displayDigits = 8);
C_DRIVER_API IDRIVERS_API BOOL      MeterManConfigure3458ACurrentDC(UINT box , double rngI = INVALID_FLOAT, 
                                    BOOL doReset = FALSE, double nplc = 100.0, int displayDigits = 8);
C_DRIVER_API IDRIVERS_API double    MeterManMeasure3458A(UINT box);
#endif
