/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#pragma once
#include "DcvMeter.h"
#include "Hvvi/HvviBoard.h"

#define METER_BOX 22
#define HVVIVRF_AUTONUM -10000

#define VRANGE_SPEC             0.001		// 0.1 percent
#define VVAL_SPEC               0.001		// 0.1 percent
#define IRANGE_SPEC             0.001		// 0.1 percent
#define IVAL_SPEC               0.001		// 0.1 percent
#define SMALL_IVAL_SPEC         0.003		// 0.3 percent
#define BIG_IVAL_SPEC           0.0015      // 0.15 percent
#define VERIFY_RESOLUTION       2           // Number of times to check each pole.
#define AVERAGE_MEASURE_TIME    1.0/600.0   // a line cycle. (actually only 1/10th line cycle)


extern bool g_passFlag;

extern bool InitializeVerify            (UINT slot);
extern bool VerifyForceVoltage          (UINT slot);
extern bool VerifyMeasureVoltage        (UINT slot);
extern bool VerifyForceCurrent          (UINT slot);
extern bool VerifySmallForceCurrent     (UINT slot);
extern bool VerifyMeasureCurrent        (UINT slot);
extern bool VerifySmallMeasureCurrent   (UINT slot);
extern bool VerifyDifferentialMeasure   (UINT slot);
extern bool VerifyTransientDetect       (UINT slot);
extern bool VerifyTransientDetectAC     (UINT slot);
extern bool VerifyForceRelaysResistance (UINT slot);
extern bool VerifyGateOff               (UINT slot);
extern bool VerifyCalTemperature        (UINT slot);
extern bool CleanupVerify               (UINT slot);
extern bool VerifyClamp                 (UINT slot);
extern bool VerifyAdcDeviation          (UINT slot);

// Utilities
extern double GetSpecMultiplier     (void);
extern int  GetChannelParameter     (UINT slot);
extern int  GetDiffChannelParameter (UINT slot, BOOL second);
extern int  GetVRangeParameter      (UINT slot);
extern int  GetMVRangeParameter     (UINT slot);
extern int  GetHIRangeParameter     (UINT slot);
extern int  GetSIRangeParameter     (UINT slot);
extern const char* GetRangeString   (HVVI_RANGES range);
extern const char* GetRailsString   (HVVI_POWER_RAIL rail);
extern void ConnectVCalRelayToMeter (UINT slot, UINT pin);
extern void ConnectLowForceToGround (UINT slot, UINT pin);
extern void DisconnectLowForceFromGround (UINT slot, UINT pin);
extern void ConnectICalRelayToMeter (UINT slot, UINT pin);
extern void OpenCalRelay            (UINT slot, UINT pin);
extern double MeterMeasureVoltage   (HVVI_RANGES range, double nplc = 0.0);
extern double MeterMeasureCurrent   (HVVI_RANGES range, double nplc = 0.0);
extern DcvMeter::Measure_Range getDmmRange (HVVI_RANGES hvviRange);
extern void ConfigMeterMeasureVoltage      (HVVI_RANGES range, double nplc = 0.0);
extern void ConfigMeterMeasureCurrent      (HVVI_RANGES range, double nplc = 0.0);
extern double MeterMeasure          ();
extern void MeterSetVoltageRange    (HVVI_RANGES range, double nplc = 0.0);
extern void hdwDelay    (unsigned delay);
