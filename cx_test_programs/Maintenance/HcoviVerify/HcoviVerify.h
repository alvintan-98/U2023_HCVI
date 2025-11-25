/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#pragma once
#include "GOemTester.h"
#include "Hcovi/HcoviBoardEnums.h"

#define METER_BOX 22


#define VRANGE_SPEC             0.001		// 0.1 percent
#define VVAL_SPEC               0.001		// 0.1 percent
#define IRANGE_SPEC             0.001		// 0.1 percent
#define IVAL_SPEC               0.001		// 0.1 percent
#define SMALL_IVAL_SPEC         0.003		// 0.3 percent
#define BIG_IVAL_SPEC           0.0015      // 0.15 percent
#define VERIFY_RESOLUTION       2           // Number of times to check each pole.
#define AVERAGE_MEASURE_TIME    1.0/600.0   // a line cycle. (actually only 1/10th line cycle)

#define HCOVIVFY_AUTONUM       -10000

extern bool g_passFlag;

extern CCV_STATE InitializeVerify       (UINT slot);
extern bool VerifyForceVoltage          (UINT slot);
extern bool VerifyMeasureVoltage        (UINT slot);
extern bool VerifyForceCurrent          (UINT slot);
extern bool VerifySmallForceCurrent     (UINT slot);
extern bool VerifyMeasureCurrent        (UINT slot);
extern bool VerifyMeasureParallelCurrent(UINT slot);
extern bool VerifySmallMeasureCurrent   (UINT slot);
extern bool VerifyDifferentialMeasure   (UINT slot);
extern bool VerifyVoltageClamps         (UINT slot);
extern bool VerifyCurrentClamps         (UINT slot);
extern bool VerifyCalTemperature        (UINT slot);
extern bool Test_ParallelBus            (UINT slot);
extern bool CleanupVerify               (UINT slot);

// Utilities
extern double GetSpecMultiplier     (void);
extern int  GetChannelParameter     (UINT slot);
extern int  GetDiffChannelParameter (UINT slot, BOOL second);
extern int  GetVRangeParameter      (UINT slot);
extern int  GetMVRangeParameter     (UINT slot);
extern int  GetHIRangeParameter     (UINT slot);
extern int  GetSIRangeParameter     (UINT slot);
extern const char* GetRangeString   (HCOVI_RANGES range);
extern void ConnectVCalRelayToMeter (UINT slot, UINT pin);
extern void ConnectICalRelayToMeter (UINT slot, UINT pin);
extern void OpenCalRelay            (UINT slot, UINT pin);
extern void Set_Meter_Config_HCOVI(HCOVI_RANGES range_enum);
extern void microSecDly(int slotNum, int waitMicroSec);
extern void milliSecDly(int slotNum, double waitMilliSec);
