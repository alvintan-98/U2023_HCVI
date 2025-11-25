/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#pragma once
#include "Hcovi/HcoviBoard.h"

#define METER_BOX 22

#define HCOVICAL_AUTONUM       -10000

extern bool g_passFlag;

extern bool InitializeCal                 (UINT slot);
extern CCV_STATE CalCMR                   (UINT slot);
extern CCV_STATE CalForceVoltage          (UINT slot);
extern CCV_STATE CalMeasureVoltage        (UINT slot);
extern CCV_STATE CalForceCurrent          (UINT slot);
extern CCV_STATE CalSmallForceCurrent     (UINT slot);
extern CCV_STATE CalMeasureCurrent        (UINT slot);
extern CCV_STATE CalMeasureParallelCurrent(UINT slot);
extern CCV_STATE CalSmallMeasureCurrent   (UINT slot);
extern CCV_STATE CalZCurrentOffset        (UINT slot);
extern CCV_STATE CleanupCal               (UINT slot);
// Utilities
extern double CalculateGain         (double range, double averageDiff);
extern const char* GetRangeString   (HCOVI_RANGES range);
extern void ConnectVCalRelayToMeter (UINT slot, UINT pin);
extern void ConnectICalRelayToMeter (UINT slot, UINT pin);
extern void OpenCalRelay            (UINT slot, UINT pin);
extern void Set_Meter_Config_HCOVI(HCOVI_RANGES range_enum);
extern void microSecDly(int slotNum, int waitMicroSec);
extern void milliSecDly(int slotNum, double waitMilliSec);

typedef struct
{
    double offest_gain_array[HCOVI_PINS];
} OFFEST_GAIN_ARRAY;

